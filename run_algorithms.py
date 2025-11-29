#!/usr/bin/env python3
"""Run all maxflow algorithms on generated graphs and record runtimes.

Reads `datasets/graphs/manifest.json` which maps per-graph relative paths (under datasets/graphs)
to metadata. For each graph, runs the four C++ executables in `bin/` and records runtime and result.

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
    ('ford_fulkerson','ford_fulkerson'),
    ('edmonds_karp','edmonds_karp'),
    ('dinic','dinic'),
    ('push_relabel','push_relabel')
]

def exe(name):
    if sys.platform.startswith('win'):
        #!/usr/bin/env python3
        """Run all maxflow algorithms on generated graphs and record runtimes.

        Reads `datasets/graphs/manifest.json` which maps per-graph relative paths (under datasets/graphs)
        to metadata. For each graph, runs the four C++ executables in `bin/` and records runtime and result.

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
            ('ford_fulkerson','ford_fulkerson'),
            ('edmonds_karp','edmonds_karp'),
            ('dinic','dinic'),
            ('push_relabel','push_relabel')
        ]

        def exe(name):
            if sys.platform.startswith('win'):
                return os.path.join(BIN_DIR, name + '.exe')
            return os.path.join(BIN_DIR, name)

        def run_one(exepath, input_bytes, timeout=None):
            start = time.perf_counter()
            p = subprocess.run([exepath], input=input_bytes, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=timeout)
            end = time.perf_counter()
            ms = (end-start)*1000.0
            out = p.stdout.decode(errors='ignore')
            # parse MAXFLOW
            maxflow = None
            for line in out.splitlines():
                if line.startswith('MAXFLOW'):
                    try:
                        maxflow = int(line.split()[1])
                    except:
                        maxflow = None
            return ms, maxflow, out

        def main():
            parser = argparse.ArgumentParser()
            parser.add_argument('--graphs-dir', default=os.path.join(ROOT,'datasets','graphs'))
            parser.add_argument('--manifest', default=os.path.join(ROOT,'datasets','graphs','manifest.json'))
            parser.add_argument('--out', default=os.path.join(ROOT,'results.csv'))
            parser.add_argument('--timeout', type=int, default=300, help='per-run timeout seconds')
            args = parser.parse_args()

            if not os.path.exists(args.manifest):
                print('Manifest not found at', args.manifest)
                sys.exit(1)

            with open(args.manifest,'r') as f:
                manifest = json.load(f)

            header = ['graph_path','graph_id','graph_type','capacity_type','size_class','algorithm_name','runtime_ms','computed_maxflow','correct']
            rows = []

            for relpath, meta in manifest.items():
                # relpath is like 'graphs/<graph_type>/graph_<id>.in' (as written by generator)
                relsub = relpath
                if relsub.startswith('graphs' + os.sep):
                    relsub = relsub[len('graphs'+os.sep):]
                abs_graph = os.path.join(args.graphs_dir, relsub)
                if not os.path.exists(abs_graph):
                    print('Graph file missing:', abs_graph, '— skipping')
                    continue
                with open(abs_graph,'rb') as gf:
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
                            correct = 1 if int(computed)==int(true_max) else 0
                        except:
                            correct = 0
                    rows.append([abs_graph, graph_id, meta.get('graph_type'), meta.get('capacity_type'), meta.get('size_class'), algname, runtime_ms, computed if computed is not None else '', correct])

            with open(args.out,'w',newline='') as outf:
                w = csv.writer(outf)
                w.writerow(header)
                w.writerows(rows)

            print('Wrote results to', args.out)

        if __name__=='__main__':
            main()
    p = subprocess.run([exepath], input=input_bytes, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=timeout)
    end = time.perf_counter()
    ms = (end-start)*1000.0
    out = p.stdout.decode(errors='ignore')
    # parse MAXFLOW
    maxflow = None
    for line in out.splitlines():
        if line.startswith('MAXFLOW'):
            try:

            line = next(f).strip(); n,m = map(int, line.split())
            graph_type = next(f).strip()
            capacity_type = next(f).strip()
            size_class = next(f).strip()
            s,t = map(int, next(f).strip().split())
            edges = []
            for _ in range(m):
                u,v,c = next(f).strip().split(); edges.append((int(u),int(v),int(c)))
            maxflow = int(next(f).strip().split()[1])
            mincut = int(next(f).strip().split()[1])
            # skip MINCUT_EDGES
            l = next(f).strip()
            cut_edges = []
            while True:
                pos = f.tell()
                nxt = f.readline()
                if not nxt or nxt.strip()=='' or nxt.strip().startswith('%'):
                    break
                # assume next graph starts with n m (two ints)
                parts = nxt.strip().split()
                if len(parts)==2 and parts[0].isdigit() and parts[1].isdigit():
                    # rewind
                    f.seek(pos)
                    break
                else:
                    a,b = parts; cut_edges.append((int(a),int(b)))
            graphs.append({'n':n,'m':m,'graph_type':graph_type,'capacity_type':capacity_type,'size_class':size_class,'s':s,'t':t,'edges':edges,'maxflow':maxflow,'mincut':mincut,'cut_edges':cut_edges})
    return graphs

def run_alg_on_graph(exe, graph):
    s = graph['s']; t = graph['t']; n = graph['n']; m = graph['m']; edges = graph['edges']
    inp = str(n) + ' ' + str(m) + '\n' + str(s) + ' ' + str(t) + '\n'
    for (u,v,c) in edges: inp += f"{u} {v} {c}\n"
    start = time.perf_counter()
    p = subprocess.run([exe], input=inp.encode(), stdout=subprocess.PIPE)
    dt = (time.perf_counter()-start)*1000.0
    out = p.stdout.decode()
    # parse MAXFLOW
    mf=None
    for line in out.splitlines():
        if line.startswith('MAXFLOW'):
            mf=int(line.split()[1]); break
    return dt, mf

def main():
    if len(sys.argv)<2:
        print('usage: run_algorithms.py <dataset_file>')
        return
    ds = sys.argv[1]
    graphs = parse_dataset(ds)
    outcsv = os.path.join(ROOT,'results.csv')
    with open(outcsv,'w',newline='') as csvf:
        writer = csv.writer(csvf)
        writer.writerow(['graph_id','graph_type','capacity_type','size_class','algorithm_name','runtime_ms','computed_maxflow','correct'])
        for gid, g in enumerate(graphs):
            for exe, name in ALGS:
                path = exe_name(exe)
                if not os.path.exists(path):
                    print('Missing exe', path); continue
                runtime, mf = run_alg_on_graph(path, g)
                correct = 1 if mf==g['maxflow'] else 0
                writer.writerow([gid, g['graph_type'], g['capacity_type'], g['size_class'], name, f"{runtime:.3f}", mf, correct])
                print('Wrote result for', gid, name, 'time', runtime)
    print('Results saved to', outcsv)

if __name__=='__main__':
    main()
