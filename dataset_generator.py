#!/usr/bin/env python3
import os
import sys
import math
import random
import time
import subprocess
from multiprocessing import Pool
from functools import partial
import json

ROOT = os.path.dirname(__file__)
BIN_DIR = os.path.join(ROOT, 'bin')
if not os.path.exists(BIN_DIR): os.makedirs(BIN_DIR, exist_ok=True)
DATASETS_DIR = os.path.join(ROOT, 'datasets')
GRAPHS_DIR = os.path.join(DATASETS_DIR, 'graphs')
AGG_DIR = os.path.join(DATASETS_DIR, 'aggregated')
os.makedirs(GRAPHS_DIR, exist_ok=True)
os.makedirs(AGG_DIR, exist_ok=True)

def exe_name(name):
    if sys.platform.startswith('win'):
        return os.path.join(BIN_DIR, name + '.exe')
    return os.path.join(BIN_DIR, name)

def run_dinic_and_mincut(tmp_path, timeout=None):
    # tmp_path: path to temporary input graph file
    dinic = exe_name('dinic')
    extractor = exe_name('mincut_extractor')
    if not os.path.exists(dinic):
        raise RuntimeError(f"Dinic executable not found at {dinic}. Compile C++ sources first.")
    if not os.path.exists(extractor):
        raise RuntimeError(f"mincut_extractor not found at {extractor}.")
    # run dinic
    try:
        p = subprocess.run([dinic], input=open(tmp_path,'rb').read(), stdout=subprocess.PIPE, timeout=timeout)
    except subprocess.TimeoutExpired:
        raise RuntimeError('dinic timed out')
    out = p.stdout.decode()
    maxflow = None
    residual_lines = []
    mode = None
    for line in out.splitlines():
        if line.startswith('MAXFLOW'):
            maxflow = int(line.split()[1])
        elif line.strip()=='RESIDUAL':
            mode='res'
        elif mode=='res' and line.strip():
            residual_lines.append(line.strip())
    # write residual to temp file for extractor
    res_tmp = tmp_path + '.res'
    try:
        # need to give extractor format: n\ns t\nk\nlist
        with open(res_tmp, 'w') as f:
            with open(tmp_path, 'r') as g:
                header = [next(g).strip(), next(g).strip()]
            n = header[0].split()[0]
            st = header[1]
            f.write(n + '\n')
            f.write(st + '\n')
            f.write(str(len(residual_lines)) + '\n')
            for l in residual_lines:
                f.write(l + '\n')

        # run extractor
        try:
            p2 = subprocess.run([extractor], input=open(res_tmp, 'rb').read(), stdout=subprocess.PIPE, timeout=timeout)
        except subprocess.TimeoutExpired:
            raise RuntimeError('mincut_extractor timed out')
        out2 = p2.stdout.decode()
    finally:
        # cleanup residual temp file if it was created
        try:
            if os.path.exists(res_tmp):
                os.remove(res_tmp)
        except Exception:
            pass
    # parse mincut value and edges
    mincut = None
    cut_edges = []
    for line in out2.splitlines():
        if line.startswith('MINCUT_VALUE'):
            mincut = int(line.split()[1])
        if line and line[0].isdigit():
            parts = line.strip().split()
            if len(parts)==2:
                cut_edges.append((int(parts[0]), int(parts[1])))
    return maxflow, mincut, cut_edges

def write_dataset(outpath, graphs):
    # graphs is list of dicts with fields matching desired format
    with open(outpath, 'w') as f:
        f.write(str(len(graphs)) + '\n')
        for g in graphs:
            f.write(f"{g['n']} {g['m']}\n")
            f.write(f"{g['graph_type']}\n")
            f.write(f"{g['capacity_type']}\n")
            f.write(f"{g['size_class']}\n")
            f.write(f"{g['s']} {g['t']}\n")
            for (u,v,c) in g['edges']:
                f.write(f"{u} {v} {c}\n")
            f.write(f"MAXFLOW {g['maxflow']}\n")
            f.write(f"MINCUT {g['mincut']}\n")
            f.write("MINCUT_EDGES\n")
            for (u,v) in g['mincut_edges']:
                f.write(f"{u} {v}\n")

def make_graph(graph_type, n, capacity_sampler):
    edges = []
    if graph_type=='sparse_er' or graph_type=='dense_er':
        p = 3.0/n if graph_type=='sparse_er' else None
        if graph_type=='dense_er':
            # caller will set p
            p = None
        for u in range(n):
            for v in range(n):
                if u==v: continue
                if p is None:
                    # caller will provide p via closure by setting density param captured
                    pass
        # To keep code simple, we'll build edges randomly with a probability provided by capacity_sampler as tuple
    # For brevity and practicality in this generator, implement representative generators only
    # Sparse ER
    edges = []
    if graph_type=='sparse_er':
        p = 3.0/n
        for u in range(n):
            for v in range(n):
                if u==v: continue
                if random.random() < p:
                    edges.append((u,v, capacity_sampler()))
    elif graph_type.startswith('dense_er'):
        # graph_type is like dense_er_0.1
        p = float(graph_type.split('_')[-1])
        for u in range(n):
            for v in range(n):
                if u==v: continue
                if random.random() < p:
                    edges.append((u,v, capacity_sampler()))
    elif graph_type=='grid':
        # n may be passed as total nodes (int) or as (rows,cols)
        if isinstance(n, int):
            # choose near-square grid
            rows = int(math.sqrt(n))
            if rows <= 0: rows = 1
            cols = max(1, n // rows)
            # if product too small, increase cols
            while rows * cols < n:
                cols += 1
        else:
            rows, cols = n
        N = rows * cols
        def id(r, c):
            return r * cols + c
        for r in range(rows):
            for c in range(cols):
                u = id(r, c)
                if r + 1 < rows:
                    edges.append((u, id(r + 1, c), capacity_sampler()))
                if c + 1 < cols:
                    edges.append((u, id(r, c + 1), capacity_sampler()))
    elif graph_type=='layered':
        # n may be an int (total nodes) or a tuple (layers, per_layer)
        if isinstance(n, int):
            # choose a reasonable default layering: 5 layers if possible
            layers = 5 if n >= 5 else 2
            per = max(1, n // layers)
            # adjust if product too small
            while layers * per < n:
                per += 1
        else:
            layers, per = n
        N = layers * per
        def id(layer, idx):
            return layer * per + idx
        for layer in range(layers - 1):
            for i in range(per):
                for j in range(per):
                    if random.random() < 0.5:
                        edges.append((id(layer, i), id(layer + 1, j), capacity_sampler()))
    elif graph_type=='path':
        N = n
        for u in range(N-1):
            edges.append((u,u+1,capacity_sampler()))
    else:
        raise RuntimeError('unknown graph type')
    # determine n and m
    if graph_type=='grid':
        nn = rows * cols
    elif graph_type=='layered':
        nn = layers * per
    else:
        nn = n
    return nn, edges

def capacity_sampler_factory(cap_type):
    if cap_type=='A':
        return lambda: random.randint(1,10)
    if cap_type=='B':
        return lambda: random.randint(10**5,10**6)
    if cap_type=='C':
        return lambda: random.randint(1,10**6)
    if cap_type=='D':
        def samp():
            if random.random()<0.8: return random.randint(1,5)
            return random.randint(100,1000)
        return samp
    if cap_type=='E':
        Cmax = 10**6
        return lambda: random.choice([1, Cmax])
    raise RuntimeError('unknown cap type')

def worker_task(spec):
    # spec contains graph_type, capacity_type, size_class, size_param, id
    gid = spec['id']
    gtype = spec['graph_type']
    ctype = spec['capacity_type']
    size_class = spec['size_class']
    size_param = spec['size_param']
    cap_sampler = capacity_sampler_factory(ctype)
    # allow per-graph timeout passed in spec
    timeout = spec.get('timeout', None)
    if gtype=='sparse_er': n = size_param
    elif gtype.startswith('dense_er'): n = size_param
    else: n = size_param
    nn, edges = make_graph(gtype, n, cap_sampler)
    s = 0; t = nn-1
    # write tmp graph
    tmp = os.path.join(ROOT, f"tmp_graph_{gid}.txt")
    with open(tmp,'w') as f:
        f.write(f"{nn} {len(edges)}\n")
        f.write(f"{s} {t}\n")
        for (u,v,c) in edges:
            f.write(f"{u} {v} {c}\n")

    # also save the generated graph in unified input format into datasets/graphs/<graph_type>/
    safe_gtype = gtype.replace('/', '_')
    per_dir = os.path.join(GRAPHS_DIR, safe_gtype)
    os.makedirs(per_dir, exist_ok=True)
    per_graph_path = os.path.join(per_dir, f"graph_{gid}.in")
    with open(per_graph_path, 'w') as pg:
        pg.write(f"{nn} {len(edges)}\n")
        pg.write(f"{s} {t}\n")
        for (u,v,c) in edges:
            pg.write(f"{u} {v} {c}\n")

    # attempt dinic/mincut with retries and timeout
    attempts = 3
    backoff = 1.0
    maxflow = None
    mincut = None
    cut_edges = []

    try:
        for attempt in range(1, attempts+1):
            try:
                maxflow, mincut, cut_edges = run_dinic_and_mincut(tmp, timeout=timeout)
                break
            except Exception as e:
                print(f"Attempt {attempt} failed for graph {gid}: {e}")
                if attempt == attempts:
                    print(f"All {attempts} attempts failed for graph {gid}, skipping this graph.")
                    return None
                time.sleep(backoff)
                backoff *= 2
        return {'id':gid,'n':nn,'m':len(edges),'graph_type':gtype,'capacity_type':ctype,'size_class':size_class,'s':s,'t':t,'edges':edges,'maxflow':maxflow,'mincut':mincut,'mincut_edges':cut_edges}
    finally:
        # ensure temporary graph file is removed
        try:
            if os.path.exists(tmp):
                os.remove(tmp)
        except Exception:
            pass

def main():
    random.seed(12345)
    import argparse
    parser = argparse.ArgumentParser(description='Dataset generator for maxflow benchmarking')
    parser.add_argument('--mode', choices=['demo','quick','medium','large','full'], default='quick', help='demo: 35; quick: 70; medium: 140; large: 210; full: 700 graphs')
    parser.add_argument('--workers', type=int, default=4, help='number of worker processes')
    parser.add_argument('--timeout', type=int, default=120, help='per-subprocess timeout (seconds)')
    args = parser.parse_args()

    cap_types = ['A','B','C','D','E']

    # ============ SIZE POOLS (full mode) ============
    # These are the original large node counts for full exhaustive runs
    size_pools_full = {
        'sparse_er': {
            'small': [100,150,200],
            'medium': [400,600,800],
            'large': [1000,1500,2000]
        },
        'dense_er_0.1': {
            'small': [100,150],
            'medium':[300,400],
            'large':[600,800,1000]
        },
        'dense_er_0.2': {
            'small': [100,150],
            'medium':[300,400],
            'large':[600,800,1000]
        },
        'dense_er_0.3': {
            'small': [100,150],
            'medium':[300,400],
            'large':[600,800,1000]
        },
        'grid': {
            'small': [(10,10),(15,15)],
            'medium': [(20,20),(30,30)],
            'large': [(40,40),(50,50)]
        },
        'layered': {
            'small': [(5,20),(5,40)],
            'medium': [(10,40),(10,80)],
            'large': [(20,50),(20,100)]
        },
        'path': {
            'small': [100,200],
            'medium': [1000,2000],
            'large': [10000,20000,50000]
        }
    }

    # ============ SIZE POOLS (quick mode) ============
    # Smaller node counts to ensure algorithms finish quickly
    # Target: all 4 algorithms run on each graph in < 30s average
    size_pools_quick = {
        'sparse_er': {
            'small': [50, 75],
            'medium': [150, 200],
        },
        'dense_er_0.1': {
            'small': [50, 75],
            'medium': [100, 150],
        },
        'dense_er_0.2': {
            'small': [40, 60],
            'medium': [80, 100],
        },
        'dense_er_0.3': {
            'small': [30, 50],
            'medium': [60, 80],
        },
        'grid': {
            'small': [(8,8), (10,10)],
            'medium': [(12,12), (15,15)],
        },
        'layered': {
            'small': [(4,15), (5,20)],
            'medium': [(6,25), (8,30)],
        },
        'path': {
            'small': [50, 100],
            'medium': [200, 500],
        }
    }

    specs = []
    gid = 0

    if args.mode == 'demo':
        # Tiny demo: 1 graph per (graph_type, capacity_type) = 7 × 5 = 35 graphs
        for g in ['sparse_er','dense_er_0.1','dense_er_0.2','dense_er_0.3','grid','layered','path']:
            for c in cap_types:
                specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'demo','size_param':50,'timeout':args.timeout})
                gid += 1

    elif args.mode == 'quick':
        # Quick mode: 70 graphs total, fast run (~15-20 min)
        # For each graph type × capacity type: 1 small + 1 medium = 2 graphs
        # 7 graph types × 5 capacity types × 2 = 70 graphs
        graph_types = ['sparse_er','dense_er_0.1','dense_er_0.2','dense_er_0.3','grid','layered','path']
        for g in graph_types:
            pools = size_pools_quick[g]
            for c in cap_types:
                # 1 small graph
                size_param = random.choice(pools['small'])
                specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'small','size_param':size_param,'timeout':args.timeout})
                gid += 1
                # 1 medium graph
                size_param = random.choice(pools['medium'])
                specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'medium','size_param':size_param,'timeout':args.timeout})
                gid += 1

    elif args.mode == 'medium':
        # Medium mode: 140 graphs total, better for analysis (~25-35 min)
        # For each graph type × capacity type: 2 small + 2 medium = 4 graphs
        # 7 graph types × 5 capacity types × 4 = 140 graphs
        graph_types = ['sparse_er','dense_er_0.1','dense_er_0.2','dense_er_0.3','grid','layered','path']
        for g in graph_types:
            pools = size_pools_quick[g]
            for c in cap_types:
                # 2 small graphs
                for _ in range(2):
                    size_param = random.choice(pools['small'])
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'small','size_param':size_param,'timeout':args.timeout})
                    gid += 1
                # 2 medium graphs
                for _ in range(2):
                    size_param = random.choice(pools['medium'])
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'medium','size_param':size_param,'timeout':args.timeout})
                    gid += 1

    elif args.mode == 'large':
        # Large mode: 210 graphs total (~40-50 min)
        # For each graph type × capacity type: 2 small + 2 medium + 2 large = 6 graphs
        # 7 graph types × 5 capacity types × 6 = 210 graphs
        graph_types = ['sparse_er','dense_er_0.1','dense_er_0.2','dense_er_0.3','grid','layered','path']
        for g in graph_types:
            pools = size_pools_quick[g]
            for c in cap_types:
                # 2 small graphs
                for _ in range(2):
                    size_param = random.choice(pools['small'])
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'small','size_param':size_param,'timeout':args.timeout})
                    gid += 1
                # 2 medium graphs
                for _ in range(2):
                    size_param = random.choice(pools['medium'])
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'medium','size_param':size_param,'timeout':args.timeout})
                    gid += 1
                # 2 large graphs (use medium pools with larger sizes)
                for _ in range(2):
                    size_param = random.choice(pools['medium'])
                    # Increase size for large class
                    if isinstance(size_param, tuple):
                        size_param = (int(size_param[0] * 1.5), int(size_param[1] * 1.5))
                    else:
                        size_param = int(size_param * 1.5)
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'large','size_param':size_param,'timeout':args.timeout})
                    gid += 1

    else:
        # Full mode: original exhaustive generation
        # 7 graph types × 5 cap types × 20 graphs = 700 graphs
        graph_types = ['sparse_er','dense_er_0.1','dense_er_0.2','dense_er_0.3','grid','layered','path']
        size_pools = size_pools_full
        for g in graph_types:
            for c in cap_types:
                # small: 6 graphs
                small_choices = size_pools[g]['small']
                for i in range(6):
                    size_param = random.choice(small_choices)
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'small','size_param':size_param,'timeout':args.timeout})
                    gid += 1
                # medium: 7 graphs
                med_choices = size_pools[g]['medium']
                for i in range(7):
                    size_param = random.choice(med_choices)
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'medium','size_param':size_param,'timeout':args.timeout})
                    gid += 1
                # large: 7 graphs
                large_choices = size_pools[g]['large']
                for i in range(7):
                    size_param = random.choice(large_choices)
                    specs.append({'id':gid,'graph_type':g,'capacity_type':c,'size_class':'large','size_param':size_param,'timeout':args.timeout})
                    gid += 1

    print(f"Generating {len(specs)} graph specs with {args.workers} workers (mode={args.mode})")
    with Pool(args.workers) as P:
        results = list(P.imap_unordered(worker_task, specs))
    results = [r for r in results if r]

    # write aggregated output
    outname = f'datasets_{args.mode}.txt'
    outpath = os.path.join(ROOT, outname)
    write_dataset(outpath, results)
    print('Wrote dataset to', outpath)

    # write manifest mapping per-graph files to metadata for downstream tools
    manifest = {}
    for r in results:
        gid = r['id']
        gtype = r['graph_type']
        safe_gtype = gtype.replace('/', '_')
        relpath = os.path.join('graphs', safe_gtype, f"graph_{gid}.in")
        manifest[relpath] = {
            'id': gid,
            'graph_type': r['graph_type'],
            'capacity_type': r['capacity_type'],
            'size_class': r['size_class'],
            'n': r['n'],
            'm': r['m'],
            's': r['s'],
            't': r['t'],
            'maxflow': r['maxflow'],
            'mincut': r['mincut']
        }
    manifest_path = os.path.join(GRAPHS_DIR, 'manifest.json')
    with open(manifest_path, 'w') as mf:
        json.dump(manifest, mf, indent=2)
    print('Wrote manifest to', manifest_path)

if __name__=='__main__':
    main()
