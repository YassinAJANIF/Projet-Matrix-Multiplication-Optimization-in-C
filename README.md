# Matrix Multiplication Optimization in C

A hands-on scientific computing project focused on **CPU performance optimization**: starting from a straightforward matrix multiplication (DGEMM), exploring cache blocking and loop unrolling, and comparing compiler optimization settings using hardware performance counters.

**Tech:** C · GCC · Make · CPU optimization · Cache blocking · Loop unrolling · AVX compiler flags · Linux perf

## What this project explores

The code implements the matrix product

```math
C_{ij} = \sum_{k=0}^{N-1} A_{ik}B_{kj}
```

and compares multiple implementations:

| Implementation | Focus |
| --- | --- |
| `dgemm` | Basic triple-loop matrix multiplication |
| `blk01tk32`, `blk01tk64`, `blk01tk128`, `blk01tk256` | Cache blocking using different tile sizes |
| `blk02tk32` | Blocking with additional register reuse / 2×2 unrolling |
| `blk03tk32` | Larger register tiles and unrolling |

Each variant is implemented in [`mylib-v8/src/dgemm.c`](mylib-v8/src/dgemm.c). This is an **educational DGEMM implementation**, not an optimized replacement for BLAS libraries.

## Optimization workflow

```mermaid
flowchart LR
  A["Baseline DGEMM"] --> B["Cache blocking"]
  B --> C["Loop unrolling and register reuse"]
  C --> D["Compile: O1 / O2 / O3 / AVX"]
  D --> E["Benchmark cycles and perf counters"]
  E --> F["Compare implementations"]
```

The flowchart describes the experiments available in the code, rather than measured performance gains.

## Getting started

Requires a Linux or compatible x86-64 environment, GCC and Make. `perf` and `gnuplot` are optional for hardware measurements and plots.

```bash
git clone https://github.com/YassinAJANIF/Projet-Etudiant-2023-Master2.git
cd Projet-Etudiant-2023-Master2/mylib-v8
mkdir -p build bin lib data perf
make
```

Run the baseline and a blocked implementation:

```bash
./bin/dg-select-O3.out 800 dgemm
./bin/dg-select-O3.out 800 blk01tk32
./bin/dg-select-O3.out 800 blk02tk32
```

The program prints **matrix size and elapsed RDTSC tick difference**. This output is **not automatically a time in seconds**. The RDTSC timing method can be influenced by CPU state and needs care for rigorous comparisons.

Check the blocked implementations against the baseline using the existing Make targets:

```bash
make tu-blk01tk32-O1
make tu-blk02tk32-O1
```

> **Note:** The original project contains experimental code. Tests and complete builds have not been independently verified as part of this documentation update; see [known limitations](docs/benchmarking.md).

## Code layout

```text
.
├── README.md
├── docs/
│   └── benchmarking.md
└── mylib-v8/
    ├── Makefile                 # Build modes, tests and benchmark targets
    ├── include/                 # C headers
    │   ├── common.h
    │   ├── ddot.h
    │   └── dgemm.h
    └── src/
        ├── common.c            # Vector allocation utilities
        ├── ddot.c              # Dot product
        ├── dgemm.c             # DGEMM and blocked variants
        ├── dg-select.c         # Benchmark/algorithm selector
        ├── test-001.c          # DDOT test
        └── test-002.c          # DGEMM test
```

The repository also includes small stand-alone experiments and performance-test programs in `mylib-v8/src/`.

## Performance analysis

The Makefile contains targets to:
- compare GCC `-O0`, `-O1`, `-O2`, and `-O3` configurations;
- explore blocked algorithms and tile sizes;
- record CPU events via `perf stat` (including cycles, instructions, cache references, cache misses and selected floating-point arithmetic counters);
- generate measurement data and gnuplot recipes.

Example command, subject to Linux hardware-counter availability:

```bash
perf stat -r 10 -e cycles,instructions,cache-references,cache-misses \
  ./bin/dg-select-O3.out 800 blk01tk32
```

**Why blocking matters:** accessing a small working tile repeatedly can improve cache reuse. Keeping several partial sums in registers can also reduce repeated loads/stores and expose instruction-level parallelism. Actual speedups depend on CPU architecture, matrix size, compiler, layout, and implementation correctness.

For a reproducible measurement protocol and caveats, read [Benchmarking and limitations](docs/benchmarking.md).

## Project scope

This repository reflects a student project on code optimization. Existing source files and Makefile targets are kept unchanged by this documentation update. Performance plots and numeric results are not supplied in the repository, so no speedup is claimed here.
