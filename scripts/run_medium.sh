#!/usr/bin/env bash
# Helper to run a sampled medium workload in parallel, wait, merge results and analyze.
# Usage: bash scripts/run_medium.sh --manifest datasets/graphs/manifest.json --total 40 --workers 4 --timeout 600

set -euo pipefail

MANIFEST="datasets/graphs/manifest.json"
TOTAL=40
WORKERS=4
TIMEOUT=600
OUT_PREFIX="results_part_"
LOGDIR="logs"

usage(){
  echo "Usage: $0 --manifest MANIFEST --total N --workers W --timeout SECS"
  exit 1
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --manifest) MANIFEST="$2"; shift 2;;
    --total) TOTAL="$2"; shift 2;;
    --workers) WORKERS="$2"; shift 2;;
    --timeout) TIMEOUT="$2"; shift 2;;
    -h|--help) usage;;
    *) echo "Unknown arg: $1"; usage;;
  esac
done

if [[ ! -f "$MANIFEST" ]]; then
  echo "Manifest not found: $MANIFEST" >&2
  exit 2
fi

mkdir -p "$LOGDIR"

SAMPLED_MANIFEST="datasets/graphs/manifest_medium_custom.json"
PARTS_DIR="datasets/graphs/parts"

echo "Preparing sampled manifest ($TOTAL graphs, prefer medium-size entries)..."
python3 scripts/prepare_medium_run.py --in "$MANIFEST" --out "$SAMPLED_MANIFEST" --total "$TOTAL" --parts "$WORKERS"

PIDS=()
for i in $(seq 0 $((WORKERS-1))); do
  OUT="${OUT_PREFIX}${i}.csv"
  LOG="$LOGDIR/part_${i}.log"
  MAN="$PARTS_DIR/manifest_part_${i}.json"
  echo "Starting worker $i -> $OUT (log: $LOG)"
  python3 run_algorithms_clean.py --manifest "$MAN" --out "$OUT" --timeout "$TIMEOUT" > "$LOG" 2>&1 &
  PIDS+=("$!")
  echo "$!" > run_part_${i}.pid
done

echo "Workers started: ${PIDS[*]}"

echo "Waiting for workers to finish..."
for pid in "${PIDS[@]}"; do
  wait "$pid" || echo "Worker $pid exited with non-zero status"
done

echo "Merging results..."
python3 - <<PY
import glob, pandas as pd
files=sorted(glob.glob('${OUT_PREFIX}*.csv'))
dfs=[pd.read_csv(f) for f in files]
if dfs:
    pd.concat(dfs,ignore_index=True).to_csv('results_medium.csv',index=False)
    print('Wrote results_medium.csv')
else:
    print('No result files found')
PY

echo "Running analysis..."
python3 analyze_results.py --in results_medium.csv || python3 analyze_results.py results_medium.csv

echo "Done. Analysis outputs and plots saved (if any)."
