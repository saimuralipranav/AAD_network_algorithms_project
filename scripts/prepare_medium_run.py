#!/usr/bin/env python3
"""
Prepare a sampled manifest for a quicker medium run and split into parts.

Usage:
  python3 scripts/prepare_medium_run.py --in datasets/graphs/manifest.json \
      --out datasets/graphs/manifest_medium_custom.json --total 40 --parts 4

The script prefers entries with `size_class=="medium"`. If not enough
medium entries exist it falls back to sampling from all entries.
"""
import argparse
import json
import os
import random
from math import ceil


def load_manifest(path):
    with open(path) as f:
        return json.load(f)


def write_manifest(manifest, path):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w') as f:
        json.dump(manifest, f, indent=2)


def sample_entries(manifest, total, prefer_size='medium'):
    items = list(manifest.items())
    # Prefer entries with the requested size_class
    preferred = [(k,v) for k,v in items if v.get('size_class')==prefer_size]
    if len(preferred) >= total:
        chosen = random.sample(preferred, total)
    else:
        remaining = [iv for iv in items if iv not in preferred]
        need = total - len(preferred)
        if need > len(remaining):
            # cannot satisfy: take as many as possible
            chosen = preferred + remaining
        else:
            chosen = preferred + random.sample(remaining, need)
    return {k:v for k,v in chosen}


def split_manifest(manifest, parts_dir, parts):
    os.makedirs(parts_dir, exist_ok=True)
    keys = list(manifest.keys())
    for i in range(parts):
        part_keys = keys[i::parts]
        part = {k: manifest[k] for k in part_keys}
        write_manifest(part, os.path.join(parts_dir, f'manifest_part_{i}.json'))


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--in', dest='in_path', required=True)
    p.add_argument('--out', dest='out_path', required=True)
    p.add_argument('--total', dest='total', type=int, default=40,
                   help='Total number of graphs to sample')
    p.add_argument('--parts', dest='parts', type=int, default=4,
                   help='Number of parts to split the manifest into')
    p.add_argument('--parts-dir', dest='parts_dir', default='datasets/graphs/parts',
                   help='Directory to write manifest parts')
    p.add_argument('--seed', dest='seed', type=int, default=42)
    args = p.parse_args()

    random.seed(args.seed)
    if not os.path.exists(args.in_path):
        raise SystemExit('Input manifest not found: %s' % args.in_path)

    manifest = load_manifest(args.in_path)
    sampled = sample_entries(manifest, args.total, prefer_size='medium')
    write_manifest(sampled, args.out_path)
    split_manifest(sampled, args.parts_dir, args.parts)
    print(f'Wrote sampled manifest {args.out_path} ({len(sampled)} graphs)')
    print(f'Wrote {args.parts} parts to {args.parts_dir}')


if __name__ == '__main__':
    main()
