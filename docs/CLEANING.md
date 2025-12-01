# Cleaning Generated Data

When you want to return the repository to a clean state (no generated plots, results, or dataset files), use the provided cleanup utility `scripts/clean_all.py`.

- **Dry-run (show what would be removed):**

```bash
python3 scripts/clean_all.py --outputs    # lists generated plots + CSVs (no deletion)
python3 scripts/clean_all.py --datasets   # lists dataset .in files (no deletion)
python3 scripts/clean_all.py --all        # lists both outputs and datasets (no deletion)
```

- **Delete generated outputs (plots + CSVs):**

```bash
python3 scripts/clean_all.py --outputs --yes
```

- **Delete dataset files (.in) under `datasets/graphs/` (keeps manifest by default):**

```bash
python3 scripts/clean_all.py --datasets --yes
```

- **Also remove the manifest (`datasets/graphs/manifest.json`)**

```bash
python3 scripts/clean_all.py --datasets --yes --remove-manifest
```

- **Delete everything (outputs + datasets + manifest):**

```bash
python3 scripts/clean_all.py --all --yes --remove-manifest
```

Notes:
- The script is conservative by default and performs a dry-run unless `--yes` is passed.
- It will remove `scalability_plots/`, `results.csv`, and the analysis CSVs when `--outputs` is used.
- When removing datasets, it deletes `*.in` files recursively under `datasets/graphs/` and will attempt to remove empty directories.
- `datasets_demo.txt` is a top-level demo file and may need to be removed manually if present:

```bash
rm -v datasets_demo.txt
```

Use these commands when you want the repository to be in a pristine state before re-running generation, benchmarks, or analysis.
