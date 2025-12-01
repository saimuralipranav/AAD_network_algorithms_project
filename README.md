# MaxFlow Benchmarking Suite
This repository contains a self-contained benchmarking suite for max-flow algorithms. It includes C++ implementations of multiple max-flow algorithms, a Python dataset generator that creates a wide variety of graph instances, a runner to execute algorithms on datasets and collect timings, and basic analysis tooling.

**What this project does**
- **Purpose:** Generate many graph instances with varied topologies and capacity distributions, run four max-flow algorithms on each, collect runtimes and correctness, and produce summary data for analysis.
- **Algorithms included:** `ford_fulkerson`, `edmonds_karp`, `dinic`, `push_relabel` (C++ executables in `bin/`).
- **Mincut extractor:** `mincut_extractor` (C++ executable) consumes a residual graph and outputs the mincut, S/T sets and cut edges.

**Project Layout**
- `src/` : C++ sources for algorithms and extractor.
- `bin/` : compiled executables (created by `make` or build steps).
- `dataset_generator.py` : Python script to generate graphs and compute true maxflow/mincut (uses Dinic).
- `datasets/graphs/` : Per-graph files saved by the generator, organized by graph type.
- `datasets/graphs/manifest.json` : Manifest mapping graph file paths to metadata (id, type, sizes, true maxflow/mincut).
- `run_algorithms_clean.py` : Runner that executes each algorithm on every graph from the manifest and writes `results.csv`.
- `results.csv` : Output table of timings and correctness for each (graph, algorithm).
- `analyze_results.py` (planned) : Analysis and plots (matplotlib) producing aggregated CSVs and figures.

**Unified Input Format (for all maxflow executables)**
All maxflow C++ programs read from stdin (or file redirection) with EXACTLY this format:

```
n m
s t
u v capacity
u v capacity
...
(m lines)
```

- `n` : number of nodes, nodes are labeled `0 .. n-1`.
- `m` : number of directed edges.
- `s t` : source and sink node indices (both integers). In generated datasets `s = 0` and `t = n-1`.
- Edge lines: one per directed edge `u v capacity`.

Each maxflow executable prints EXACTLY the following to stdout:

```
MAXFLOW <value>
RESIDUAL
u v residual_capacity
...
```

- `RESIDUAL` is a literal marker; following lines enumerate all residual edges (both forward and backward) and their residual capacities. This canonical output allows the `mincut_extractor` to be run uniformly on the residual produced by any solver.

**Mincut Extractor Input/Output**
- Input (from `mincut_extractor` stdin):

```
n
s t
k
u v residual_capacity
...
(k lines)
```

- Output (exact):

```
MINCUT_VALUE <value>
S_SET <list of nodes>
T_SET <list of nodes>
EDGES
u v
...
```

- The extractor reconstructs original capacities by summing residuals of forward/backward edges and computes reachable set `S` (BFS/DFS over residual capacities > 0). Cut edges are original edges `u->v` with `u in S` and `v in T`.

**Graph Types (implemented in `dataset_generator.py`)**
The generator supports five main topologies (as specified):

- **Sparse ER**: Erdős–Rényi directed random graph with probability `p = 3/n` (expected ~3 outgoing edges per node).
- **Dense ER**: Directed ER graphs with densities `p ∈ {0.1, 0.2, 0.3}`. The generator uses graph types named `dense_er_0.1`, etc.
- **Grid (2D)**: 2D directed grid graphs where each node connects right and down (rows × cols).
- **Layered DAG**: `L` layers with `k` nodes per layer; directed edges only go from layer `i` to layer `i+1` with random sparsity.
- **Path-like**: Simple directed path of `n` nodes (useful for worst-case chains).

Each graph file produced is saved to `datasets/graphs/<graph_type>/graph_<id>.in` in the unified input format.

**Generation Modes**

The generator supports five modes with different graph counts:

| Mode | Graphs | Algorithm Runs | Est. Time | Command |
|------|--------|----------------|-----------|---------|
| `demo` | 35 | 140 | ~5 min | `--mode demo` |
| `quick` | 70 | 280 | ~15-20 min | `--mode quick` |
| `medium` | 140 | 560 | ~25-35 min | `--mode medium` |
| `large` | 210 | 840 | ~40-50 min | `--mode large` |
| `full` | 700 | 2800 | 2-4 hours | `--mode full` |

### Large Mode (`--mode large`) — Recommended for comprehensive analysis
**210 graphs total** with the following breakdown:

**By Graph Type (30 each):**
| Graph Type | Count |
|------------|-------|
| sparse_er | 30 |
| dense_er_0.1 | 30 |
| dense_er_0.2 | 30 |
| dense_er_0.3 | 30 |
| grid | 30 |
| layered | 30 |
| path | 30 |

**By Size Class (70 each):**
| Size Class | Count |
|------------|-------|
| small | 70 |
| medium | 70 |
| large | 70 |

**By Capacity Type (42 each):**
| Capacity Type | Count |
|---------------|-------|
| A (Uniform small) | 42 |
| B (Uniform large) | 42 |
| C (Wide range) | 42 |
| D (Heavy-tailed) | 42 |
| E (Binary) | 42 |

**Node Sizes for Large Mode:**
| Graph Type | Small | Medium | Large |
|------------|-------|--------|-------|
| Sparse ER | n = 50, 75 | n = 150, 200 | n = 225, 300 |
| Dense ER 0.1 | n = 50, 75 | n = 100, 150 | n = 150, 225 |
| Dense ER 0.2 | n = 40, 60 | n = 80, 100 | n = 120, 150 |
| Dense ER 0.3 | n = 30, 50 | n = 60, 80 | n = 90, 120 |
| Grid | 8×8, 10×10 | 12×12, 15×15 | 18×18, 22×22 |
| Layered DAG | 4×15, 5×20 | 6×25, 8×30 | 9×37, 12×45 |
| Path | n = 50, 100 | n = 200, 500 | n = 300, 750 |

### Quick Mode (`--mode quick`) — Fast runs
70 graphs total (7 graph types × 5 capacity types × 2 sizes = 70)

| Graph Type | Small | Medium |
|------------|-------|--------|
| Sparse ER | n = 50, 75 | n = 150, 200 |
| Dense ER 0.1 | n = 50, 75 | n = 100, 150 |
| Dense ER 0.2 | n = 40, 60 | n = 80, 100 |
| Dense ER 0.3 | n = 30, 50 | n = 60, 80 |
| Grid | 8×8, 10×10 | 12×12, 15×15 |
| Layered DAG | 4×15, 5×20 | 6×25, 8×30 |
| Path | n = 50, 100 | n = 200, 500 |

### Medium Mode (`--mode medium`)
140 graphs total (7 graph types × 5 capacity types × 4 sizes = 140)
- 2 small + 2 medium graphs per (graph_type, capacity_type) combination

### Full Mode (`--mode full`) — Exhaustive benchmarking
700 graphs total (7 graph types × 5 capacity types × 20 graphs)

| Graph Type | Small | Medium | Large |
|------------|-------|--------|-------|
| Sparse ER | n = 100, 150, 200 | n = 400, 600, 800 | n = 1000, 1500, 2000 |
| Dense ER (0.1/0.2/0.3) | n = 100, 150 | n = 300, 400 | n = 600, 800, 1000 |
| Grid | 10×10, 15×15 | 20×20, 30×30 | 40×40, 50×50 |
| Layered DAG | 5×20, 5×40 | 10×40, 10×80 | 20×50, 20×100 |
| Path | n = 100, 200 | n = 1000, 2000 | n = 10000, 20000, 50000 |

**Capacity Types (exact distributions)**
Each graph is annotated with one of five capacity types. These are encoded in the generator as types `A`, `B`, `C`, `D`, `E`.

- **A — Uniform small:** integer capacities sampled uniformly from `[1, 10]`.
- **B — Uniform large:** integer capacities sampled uniformly from `[10^5, 10^6]`.
- **C — Wide range:** integer capacities sampled uniformly from `[1, 10^6]`.
- **D — Heavy-tailed:** `80%` of edges sampled uniformly from `[1,5]`, `20%` sampled uniformly from `[100,1000]` (simulates many small capacities with some large ones).
- **E — Binary:** capacities are either `1` or `Cmax` (where `Cmax = 10^6` in the generator), chosen uniformly per edge.

These capacity schemes are intentionally diverse to test algorithm robustness to different numeric ranges and distributions.

**Dataset Files and Manifest**
- Per-graph files: `datasets/graphs/<graph_type>/graph_<id>.in` (unified input format). Example: `datasets/graphs/sparse_er/graph_12.in`.
- Manifest: `datasets/graphs/manifest.json` — a JSON object keyed by relative graph paths (the generator writes keys like `graphs/<graph_type>/graph_<id>.in`) with values containing metadata:
	- `id, graph_type, capacity_type, size_class, n, m, s, t, maxflow, mincut`.

This manifest is used by the runner to enumerate graphs and know the expected (true) maxflow for correctness checks.

**How to build (C++)**
- A `Makefile` is included. From repository root run:

```bash
make
```

This produces executables in `bin/`: `dinic`, `edmonds_karp`, `ford_fulkerson`, `push_relabel`, `mincut_extractor`.

If you prefer manual compilation, example (Linux):

```bash
g++ -O2 -std=c++17 src/dinic.cpp -o bin/dinic
g++ -O2 -std=c++17 src/edmonds_karp.cpp -o bin/edmonds_karp
g++ -O2 -std=c++17 src/ford_fulkerson.cpp -o bin/ford_fulkerson
g++ -O2 -std=c++17 src/push_relabel.cpp -o bin/push_relabel
g++ -O2 -std=c++17 src/mincut_extractor.cpp -o bin/mincut_extractor
```

**How to generate datasets**

- **Large mode (recommended, 210 graphs, ~40-50 min):**

```bash
python3 dataset_generator.py --mode large --workers 4 --timeout 120
```

- Medium mode (140 graphs, ~25-35 min):

```bash
python3 dataset_generator.py --mode medium --workers 4 --timeout 120
```

- Quick mode (70 graphs, ~15-20 min):

```bash
python3 dataset_generator.py --mode quick --workers 4 --timeout 120
```

- Demo (tiny, 35 graphs, ~5 min):

```bash
python3 dataset_generator.py --mode demo --workers 4 --timeout 60
```

- Full dataset (700 graphs, 2-4 hours):

```bash
python3 dataset_generator.py --mode full --workers 8 --timeout 300
```

- Output: per-graph files in `datasets/graphs/<graph_type>/`, aggregated dataset file `datasets_<mode>.txt` and `datasets/graphs/manifest.json`.

**How to run algorithms (benchmark runner)**
- Use the runner that reads the manifest and runs all algorithms for each graph:

```bash
python3 run_algorithms_clean.py --manifest datasets/graphs/manifest.json --out results.csv --timeout 60
```

- `results.csv` columns: `graph_path, graph_id, graph_type, capacity_type, size_class, algorithm_name, runtime_ms, computed_maxflow, correct`.

**Analysis (planned)**
- The analysis script `analyze_results.py` will:
	- Compute average runtime per algorithm for each `(graph_type, capacity_type, size_class)` and write `avg_runtimes.csv`.
	- Identify the best algorithm per graph type and per capacity type (write `best_algorithms_per_type.csv`).
	- Produce heatmaps and bar charts (matplotlib) saved under `scalability_plots/`.

**Reproducibility & Tips**
- Use `--timeout` to limit runtime per algorithm and avoid long hangs on very large graphs.
- For machine-limited environments, lower `--workers` or run `--mode full` in batches (per graph-type) to estimate runtime before committing to full generation.
- The generator uses a fixed seed by default for reproducibility (`random.seed(12345)`), but you can modify the script if you need different seeds.

If you want, I can (a) overwrite `run_algorithms.py` with the clean runner so file names match your original request, and (b) implement `analyze_results.py` and example plots next. Let me know which you prefer.

Contents:
- `src/` - C++ implementations: `ford_fulkerson.cpp`, `edmonds_karp.cpp`, `dinic.cpp`, `push_relabel.cpp`, `mincut_extractor.cpp`
- `dataset_generator.py` - generate datasets and precompute MAXFLOW/MINCUT (demo mode)
- `run_algorithms.py` - run all algorithms on datasets and record `results.csv`
- `analyze_results.py` - compute averages and generate plots

Compilation (Linux / Windows with MSYS/MinGW):

Compile all C++ sources into `bin/`:

```powershell
mkdir bin; g++ -O2 -std=c++17 src/dinic.cpp -o bin/dinic
g++ -O2 -std=c++17 src/edmonds_karp.cpp -o bin/edmonds_karp
g++ -O2 -std=c++17 src/ford_fulkerson.cpp -o bin/ford_fulkerson
g++ -O2 -std=c++17 src/push_relabel.cpp -o bin/push_relabel
g++ -O2 -std=c++17 src/mincut_extractor.cpp -o bin/mincut_extractor
```

On Windows, add `.exe` extension if needed.

Quick demo run:

```powershell
python dataset_generator.py
python run_algorithms.py datasets_demo.txt
python analyze_results.py
```

Notes:
- The full requested 500-graph dataset generator is large; `dataset_generator.py` contains a demo configuration that generates a smaller set quickly. You can expand the `specs` generation in `dataset_generator.py` to match the exact counts and sizes required.
- Ensure `bin/dinic` and `bin/mincut_extractor` are present before running dataset generation.
 
Makefile (recommended)
----------------------
I included a `Makefile` to simplify common tasks. From the project root (`c:\Users\HP\OneDrive\Desktop\Sem\SEM 3\AAD`) you can run:

Build all C++ executables (creates `bin/`):
```powershell
make
```

Run the demo pipeline (build, generate demo dataset, run benchmarks, analyze):
```powershell
make run-demo
```

Clean compiled binaries:
```powershell
make clean
```

If you prefer to compile manually with `g++`, the commands are shown earlier in this file. On Windows PowerShell you can also run those `g++` commands directly.

Notes about environments:
- `make` is available on most Unix-like environments. On Windows install `make` through MSYS2, Git Bash, or use the Windows Subsystem for Linux (WSL). The `Makefile` contains fallbacks for creating the `bin` directory, but running `make` in a POSIX shell is easiest.
- If you don't have `make` and don't want to install it, run the `g++` commands from the earlier section in PowerShell to compile the executables into `bin\`.

If you want, I can also add a PowerShell script (`build.ps1`) that runs the same steps using native PowerShell commands—say the word and I'll add it.
