# Parallel Merge Sort with Tasking Abstraction

This project implements:
- a sequential merge sort baseline
- a parallel merge sort using the required tasking abstraction in `omp_tasking.hpp`
- a benchmark workflow for comparing sequential and parallel performance

## Repository structure

```text
parallel-merge-sort/
├── Makefile
├── README.md
├── include/
│   ├── mergesort_common.hpp
│   └── omp_tasking.hpp
├── src/
│   ├── mergesort_par.cpp
│   └── mergesort_seq.cpp
├── scripts/
│   └── benchmark_local.sh
├── slurm/
│   └── run_bench.sbatch
└── results/
```

## Build

```bash
make
```

## Run

Sequential:

```bash
./bin/mergesort_seq <n> [seed]
```

Example:

```bash
./bin/mergesort_seq 1000000 12345
```

Parallel:

```bash
./bin/mergesort_par <n> <threads> <threshold> [seed]
```

Example:

```bash
./bin/mergesort_par 1000000 4 1000 12345
```

## Output format

Each run prints one CSV-like line such as:

```text
mode=par,n=1000000,threads=4,threshold=1000,seed=12345,seconds=0.0321,sorted=true
```

## Benchmark script

```bash
bash scripts/benchmark_local.sh
```

This creates:

```text
results/benchmark_results.csv
```

## Slurm submission

```bash
sbatch slurm/run_bench.sbatch
```

Then check status with:

```bash
squeue -u $USER
```

View output with:

```bash
cat slurm/merge-bench-<jobid>.out
cat slurm/merge-bench-<jobid>.err
```

## Notes

- The parallel version only creates tasks when the subarray size is greater than the threshold.
- `taskwait()` is called before merging so both halves are guaranteed to be sorted.
- The temporary array is shared safely because each recursive call writes only within its own index range.
