#!/bin/bash
#SBATCH --job-name=merge-bench
#SBATCH --output=slurm/merge-bench-%j.out
#SBATCH --error=slurm/merge-bench-%j.err
#SBATCH --partition=Centaurus
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --time=00:15:00

set -euo pipefail

mkdir -p slurm results bin

make clean
make
bash scripts/benchmark_local.sh

printf '\nFinished benchmark job. Results file:\n'
ls -lh results/benchmark_results.csv
