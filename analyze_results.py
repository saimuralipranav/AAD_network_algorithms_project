#!/usr/bin/env python3
import os, sys
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

ROOT = os.path.dirname(__file__)

def main():
    path = os.path.join(ROOT,'results.csv')
    if not os.path.exists(path):
        print('results.csv not found; run run_algorithms.py first')
        return
    df = pd.read_csv(path)
    df['runtime_ms'] = df['runtime_ms'].astype(float)
    # avg runtime per (graph_type, capacity_type, size_class, algorithm)
    avg = df.groupby(['graph_type','capacity_type','size_class','algorithm_name'])['runtime_ms'].mean().reset_index()
    avg.to_csv(os.path.join(ROOT,'avg_runtimes.csv'), index=False)
    # best algorithm per graph_type
    best_per_type = avg.groupby(['graph_type','algorithm_name'])['runtime_ms'].mean().reset_index()
    best = best_per_type.loc[best_per_type.groupby('graph_type')['runtime_ms'].idxmin()]
    best.to_csv(os.path.join(ROOT,'best_algorithms_per_type.csv'), index=False)
    # best per capacity type
    best_ct = avg.groupby(['capacity_type','algorithm_name'])['runtime_ms'].mean().reset_index()
    best_ct = best_ct.loc[best_ct.groupby('capacity_type')['runtime_ms'].idxmin()]
    best_ct.to_csv(os.path.join(ROOT,'best_algorithms_per_capacity.csv'), index=False)
    # correctness table per graph
    corr = df.groupby(['graph_type','capacity_type','size_class','algorithm_name'])['correct'].mean().reset_index()
    corr.to_csv(os.path.join(ROOT,'correctness_summary.csv'), index=False)
    # plots
    outdir = os.path.join(ROOT,'scalability_plots')
    os.makedirs(outdir, exist_ok=True)
    sns.set(style='whitegrid')
    for (gt, ct, sc), group in df.groupby(['graph_type','capacity_type','size_class']):
        plt.figure(figsize=(8,5))
        sns.barplot(x='algorithm_name', y='runtime_ms', data=group)
        plt.title(f"{gt} {ct} {sc}")
        plt.xticks(rotation=30)
        plt.tight_layout()
        plt.savefig(os.path.join(outdir, f"bar_{gt}_{ct}_{sc}.png"))
        plt.close()
    # heatmap: algorithms vs graph types average
    pivot = avg.pivot_table(index='algorithm_name', columns='graph_type', values='runtime_ms')
    plt.figure(figsize=(10,4))
    sns.heatmap(pivot, annot=True, fmt='.1f')
    plt.tight_layout()
    plt.savefig(os.path.join(outdir,'heatmap_alg_vs_graphtype.png'))
    print('Analysis saved to', outdir)

if __name__=='__main__':
    main()
