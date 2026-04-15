#!/bin/bash
set -euo pipefail

mkdir -p results
OUTPUT_FILE="results/benchmark_results.csv"
SEED=12345
THRESHOLD=1000
SIZES=(100000 500000 1000000 5000000)
THREADS=(1 2 4 8)

echo "mode,n,threads,threshold,seed,seconds,sorted" > "$OUTPUT_FILE"

for n in "${SIZES[@]}"; do
    ./bin/mergesort_seq "$n" "$SEED" | sed 's/,/\n/g' | paste -sd, - >> /dev/null
    ./bin/mergesort_seq "$n" "$SEED" | sed 's/mode=//; s/n=//; s/threads=//; s/threshold=//; s/seed=//; s/seconds=//; s/sorted=//' >> "$OUTPUT_FILE"

    for t in "${THREADS[@]}"; do
        ./bin/mergesort_par "$n" "$t" "$THRESHOLD" "$SEED" | sed 's/mode=//; s/n=//; s/threads=//; s/threshold=//; s/seed=//; s/seconds=//; s/sorted=//' >> "$OUTPUT_FILE"
    done
done

echo "Benchmark data written to $OUTPUT_FILE"
