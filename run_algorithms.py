#!/usr/bin/env python3
"""Run all maxflow algorithms on generated graphs and record runtimes.

Reads `datasets/graphs/manifest.json` which maps per-graph relative paths (under datasets/graphs)
to metadata. For each graph, runs the C++ executables in `bin/` and records runtime and result.

Usage:
  python3 run_algorithms.py --graphs-dir datasets/graphs --manifest datasets/graphs/manifest.json --out results.csv
"""
import os
import sys
import time
import json
import argparse
import subprocess
import csv

ROOT = os.path.dirname(__file__)
BIN_DIR = os.path.join(ROOT, 'bin')

ALGS = [
    ('ford_fulkerson', 'ford_fulkerson'),
    ('edmonds_karp', 'edmonds_karp'),
    ('dinic', 'dinic'),
    ('push_relabel', 'push_relabel'),
]


def exe(name):
    """Return path to executable in `bin/`, adding .exe on Windows."""
    if sys.platform.startswith('win'):
        return os.path.join(BIN_DIR, name + '.exe')
    return os.path.join(BIN_DIR, name)


def run_one(exepath, input_bytes, timeout=None):
    start = time.perf_counter()
    p = subprocess.run([exepath], input=input_bytes, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=timeout)
    end = time.perf_counter()
    ms = (end - start) * 1000.0
    out = p.stdout.decode(errors='ignore')
    # parse MAXFLOW
    maxflow = None
    for line in out.splitlines():
        if line.startswith('MAXFLOW'):
            try:
                maxflow = int(line.split()[1])
            except Exception:
                maxflow = None
            break
    return ms, maxflow, out


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--graphs-dir', default=os.path.join(ROOT, 'datasets', 'graphs'))
    parser.add_argument('--manifest', default=os.path.join(ROOT, 'datasets', 'graphs', 'manifest.json'))
    parser.add_argument('--out', default=os.path.join(ROOT, 'results.csv'))
    parser.add_argument('--timeout', type=int, default=300, help='per-run timeout seconds')
    args = parser.parse_args()

    if not os.path.exists(args.manifest):
        print('Manifest not found at', args.manifest)
        sys.exit(1)

    with open(args.manifest, 'r') as f:
        manifest = json.load(f)

    header = [ 'graph_id', 'graph_type', 'capacity_type', 'size_class', 'algorithm_name', 'runtime_ms', 'computed_maxflow', 'correct']
    rows = []

    for relpath, meta in manifest.items():
        # relpath is typically relative under datasets/graphs (generator wrote 'graphs/...')
        relsub = relpath
        if relsub.startswith('graphs' + os.sep):
            relsub = relsub[len('graphs' + os.sep):]
        abs_graph = os.path.join(args.graphs_dir, relsub)
        if not os.path.exists(abs_graph):
            print('Graph file missing:', abs_graph, '— skipping')
            continue
        with open(abs_graph, 'rb') as gf:
            data = gf.read()

        true_max = meta.get('maxflow', None)
        graph_id = meta.get('id', None)

        for algname, exename in ALGS:
            exepath = exe(exename)
            if not os.path.exists(exepath):
                print('Executable not found:', exepath)
                continue
            try:
                runtime_ms, computed, out = run_one(exepath, data, timeout=args.timeout)
            except subprocess.TimeoutExpired:
                print(f'Algorithm {algname} timed out on {abs_graph}')
                runtime_ms = ''
                computed = ''
            correct = 0
            if true_max is not None and computed != '' and computed is not None:
                try:
                    correct = 1 if int(computed) == int(true_max) else 0
                except Exception:
                    correct = 0
            rows.append([ graph_id, meta.get('graph_type'), meta.get('capacity_type'), meta.get('size_class'), algname, runtime_ms, computed if computed is not None else '', correct])

    with open(args.out, 'w', newline='') as outf:
        w = csv.writer(outf)
        w.writerow(header)
        w.writerows(rows)

    print('Wrote results to', args.out)


if __name__ == '__main__':
    main()
