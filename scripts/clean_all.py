#!/usr/bin/env python3
"""Clean generated plots, CSV summaries, and datasets.

Usage examples:
  # show what would be removed (dry-run)
  python3 scripts/clean_all.py

  # remove only generated outputs (plots + CSVs)
  python3 scripts/clean_all.py --outputs --yes

  # remove outputs and dataset graph files (keeps manifest by default)
  python3 scripts/clean_all.py --outputs --datasets --yes

  # remove everything including manifest
  python3 scripts/clean_all.py --all --yes --remove-manifest

This script is conservative by default (dry-run). To actually delete files
pass `--yes` (and the flags selecting what to remove).
"""
from __future__ import annotations
import argparse
import os
import shutil
import glob
import sys

ROOT = os.path.dirname(os.path.dirname(__file__)) if os.path.basename(__file__)==os.path.basename(__file__) else os.getcwd()


def rm_path(path: str, dry_run: bool):
    if not os.path.exists(path):
        print(f" skip (missing): {path}")
        return
    if dry_run:
        print(f"DRY-RUN remove: {path}")
        return
    if os.path.isdir(path):
        print(f"Removing directory: {path}")
        shutil.rmtree(path)
    else:
        print(f"Removing file: {path}")
        os.remove(path)


def list_dataset_graphs(manifest_dir: str):
    # list .in files under datasets/graphs recursively
    pattern = os.path.join(manifest_dir, '**', '*.in')
    return sorted(glob.glob(pattern, recursive=True))


def confirm(prompt: str) -> bool:
    try:
        return input(prompt).strip().lower() in ('y','yes')
    except KeyboardInterrupt:
        return False


def main(argv=None):
    parser = argparse.ArgumentParser(description='Clean generated outputs and datasets')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--outputs', action='store_true', help='Remove generated outputs (plots and CSV summaries)')
    group.add_argument('--datasets', action='store_true', help='Remove dataset graph files (.in) (keeps manifest unless --remove-manifest)')
    group.add_argument('--all', action='store_true', help='Remove both outputs and dataset files')
    parser.add_argument('--remove-manifest', action='store_true', help='Also remove datasets/graphs/manifest.json (only with --datasets or --all)')
    parser.add_argument('--yes', action='store_true', help='Actually perform deletions (otherwise dry-run)')
    args = parser.parse_args(argv)

    do_outputs = args.outputs or args.all
    do_datasets = args.datasets or args.all
    dry_run = not args.yes

    outputs = [
        os.path.join(ROOT, 'scalability_plots'),
        os.path.join(ROOT, 'avg_runtimes.csv'),
        os.path.join(ROOT, 'best_algorithms_per_type.csv'),
        os.path.join(ROOT, 'best_algorithms_per_capacity.csv'),
        os.path.join(ROOT, 'correctness_summary.csv'),
        os.path.join(ROOT, 'results.csv'),
        os.path.join(ROOT, 'python_analysis','plots'),
    ]

    datasets_graphs_dir = os.path.join(ROOT, 'datasets', 'graphs')
    manifest = os.path.join(datasets_graphs_dir, 'manifest.json')

    if not (do_outputs or do_datasets):
        print('Nothing selected for removal. Use --outputs and/or --datasets (or --all). This is a dry-run by default. Use --yes to delete.')
        print('\nSuggested quick checks:')
        print('  python3 scripts/clean_all.py --outputs        # dry-run')
        print('  python3 scripts/clean_all.py --outputs --yes  # delete outputs')
        return 0

    print('Root:', ROOT)
    if do_outputs:
        print('\nPlanned output removals:')
        for p in outputs:
            print(' -', p)

    if do_datasets:
        print('\nPlanned dataset removals:')
        files = list_dataset_graphs(datasets_graphs_dir)
        if files:
            for f in files:
                print(' -', f)
        else:
            print(' - (no .in dataset files found under', datasets_graphs_dir, ')')
        if args.remove_manifest:
            print(' -', manifest)

    if dry_run:
        print('\nDry-run mode: no files will be deleted. Pass --yes to perform deletions.')
        return 0

    # final confirmation
    if not confirm('Proceed and permanently delete the listed files/directories? [y/N]: '):
        print('Aborted by user.')
        return 1

    # perform deletions
    if do_outputs:
        for p in outputs:
            rm_path(p, dry_run=False)

    if do_datasets:
        files = list_dataset_graphs(datasets_graphs_dir)
        for f in files:
            rm_path(f, dry_run=False)
        # attempt to remove empty directories under datasets/graphs
        for root, dirs, _ in os.walk(datasets_graphs_dir, topdown=False):
            for d in dirs:
                dpath = os.path.join(root, d)
                try:
                    if not os.listdir(dpath):
                        print('Removing empty dataset directory:', dpath)
                        os.rmdir(dpath)
                except Exception:
                    pass
        if args.remove_manifest:
            rm_path(manifest, dry_run=False)

    print('Cleanup complete.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
