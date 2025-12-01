# MaxFlow Benchmarking Suite

Benchmarking suite for max-flow algorithms with varied graph topologies and capacity distributions.

## Algorithms
- **Edmonds-Karp** (BFS-based)
- **Dinic's Algorithm** (Level graph + blocking flow)
- **Push-Relabel** (Preflow-push)

## Project Structure
```
src/                    # C++ algorithm implementations
bin/                    # Compiled executables
datasets/graphs/        # Generated graph files
results.csv             # Benchmark results
scalability_plots/      # Generated analysis plots
python_analysis/        # Jupyter notebook for analysis
```

## Quick Start

```bash
# 1. Build executables
make

# 2. Setup Python environment (one-time setup)
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt

# 3. Run full pipeline (generate + benchmark + analyze)
source venv/bin/activate && python3 dataset_generator.py --mode large && python3 run_algorithms_clean.py --manifest datasets/graphs/manifest.json --out results.csv --timeout 120 && python3 analyze_results.py
```

## Generation Modes

| Mode | Graphs | Est. Time | Command |
|------|--------|-----------|---------|
| demo | 35 | ~5 min | `python3 dataset_generator.py --mode demo` |
| quick | 70 | ~15-20 min | `python3 dataset_generator.py --mode quick` |
| medium | 140 | ~25-35 min | `python3 dataset_generator.py --mode medium` |
| large | 210 | ~40-50 min | `python3 dataset_generator.py --mode large` |
| full | 700 | 2-4 hours | `python3 dataset_generator.py --mode full` |

## Commands

### Build
```bash
make                    # Build all executables
make clean              # Remove compiled binaries
```

### Generate Datasets
```bash
source venv/bin/activate
python3 dataset_generator.py --mode large
```

### Run Benchmarks
```bash
source venv/bin/activate
python3 run_algorithms_clean.py --manifest datasets/graphs/manifest.json --out results.csv --timeout 120
```

### Analyze Results
```bash
source venv/bin/activate
python3 analyze_results.py
```

### Clean Commands
```bash
make clean                                                                      # Remove binaries
make clean-data                                                                 # Remove generated graphs
make clean-results                                                              # Remove CSVs and plots
make clean-all                                                                  # Remove all generated data
```

### Full Pipeline (Single Command)
```bash
# Activate venv first
source venv/bin/activate

# Quick run (~15-20 min)
make && python3 dataset_generator.py --mode quick && python3 run_algorithms_clean.py --manifest datasets/graphs/manifest.json --out results.csv --timeout 60 && python3 analyze_results.py

# Large run (~40-50 min, recommended)
make && python3 dataset_generator.py --mode large && python3 run_algorithms_clean.py --manifest datasets/graphs/manifest.json --out results.csv --timeout 120 && python3 analyze_results.py
```

## Graph Types
- **sparse_er**: Sparse Erdős–Rényi (p = 3/n)
- **dense_er_0.1/0.2/0.3**: Dense Erdős–Rényi (p = 0.1, 0.2, 0.3)
- **grid**: 2D directed grid
- **layered**: Layered DAG
- **path**: Simple directed path

## Capacity Types
- **A**: Uniform small [1, 10]
- **B**: Uniform large [10⁵, 10⁶]
- **C**: Wide range [1, 10⁶]
- **D**: Heavy-tailed (80% small, 20% large)
- **E**: Binary (1 or 10⁶)

## Input/Output Format

### Graph Input (stdin)
```
n m
s t
u v capacity
...
```

### Algorithm Output (stdout)
```
MAXFLOW <value>
RESIDUAL
u v residual_capacity
...
```

## Output Files
- `results.csv` - Timing and correctness for each (graph, algorithm)
- `avg_runtimes.csv` - Average runtime per algorithm
- `best_algorithms_per_type.csv` - Best algorithm per graph type
- `best_algorithms_per_capacity.csv` - Best algorithm per capacity type
- `correctness_summary.csv` - Correctness verification
- `scalability_plots/` - Bar charts and heatmaps

## Requirements
- g++ (C++17)
- Python 3.8+
- pandas, matplotlib, seaborn (installed via `pip install -r requirements.txt`)
- `correctness_summary.csv` - Correctness verification
- `scalability_plots/` - Visualization plots
- `python_analysis/plots` - Bar graphs and Heatmaps for diff algos and diff types 
