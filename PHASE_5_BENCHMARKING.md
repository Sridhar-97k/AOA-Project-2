# Phase 5: Testing and Benchmarking

## Benchmark Harness

`src/benchmark.cpp` generates deterministic random instances for both algorithms and records average execution time using `std::chrono::steady_clock`.

The benchmark uses:

- Sizes: 100, 200, 400, 800, and 1200
- Five repetitions per size
- Fixed random seed: `20261124`
- CSV output: `benchmark_results.csv`

## Run the Benchmark

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/benchmark.cpp -o benchmark
benchmark
```

The output CSV has the columns:

```text
algorithm,size,average_ms,result
```

## Correctness Checks

The benchmark records the result returned by each algorithm for every generated instance. The standalone sample programs provide manual sanity checks:

- Maximum flow never assigns more students than the number of students or total course capacity.
- Greedy Set Cover never selects more facilities than the budget and reports the number of covered neighborhoods.

## Expected Trend

As the instance size increases, execution time should increase for both algorithms. The report should use the measured CSV data rather than assuming an exact curve, because hardware, compiler, and input density affect the observed timings.

## Phase 5 Deliverable

The project now includes deterministic test generation and a reproducible C++17 benchmarking program. The remaining work is to run the benchmark, create graphs from `benchmark_results.csv`, and incorporate the results into the LaTeX report.
