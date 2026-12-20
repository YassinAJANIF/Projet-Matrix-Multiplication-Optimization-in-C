# Benchmarking and known limitations

## Reproducing comparisons

Run all commands from `mylib-v8/`. Create build/output folders first:

```bash
mkdir -p build bin lib data perf
make
make tu-blk01tk32-O1
make tu-blk02tk32-O1
```

Compare equal matrix sizes, use the same hardware and compiler, and repeat runs. For example:

```bash
./bin/dg-select-O3.out 800 dgemm
./bin/dg-select-O3.out 800 blk01tk32
perf stat -r 10 ./bin/dg-select-O3.out 800 blk01tk32
```

The baseline and variants can be selected in `src/dg-select.c`; implementation details live in `src/dgemm.c`. The Makefile defines additional runs and plots.

## What the counters mean

| Metric | Interpretation |
| --- | --- |
| `cycles` | Total CPU cycles counted for the measured process |
| `instructions` | Retired instructions |
| `cache-misses` | Cache-miss events (specific meaning depends on hardware) |
| `cache-references` | Counted cache accesses |
| `task-clock` | CPU time accumulated by the process |
| `fp_arith_inst_retired.*` | Some x86 floating-point operations, available only on supported CPUs |

RDTSC cycles from the program are not elapsed seconds and are not directly interchangeable with perf's task clock. Report the processor, compiler version, compilation flags, matrix size, number of repeats, and measurement variance.

## Limitations visible in the source

- `src/dg-select.c` uses RDTSC without explicit serialization; timing may be affected by instruction reordering or scheduling.
- The program does not enforce a non-zero valid matrix size or a mandatory algorithm argument in all paths.
- Tests use exact floating-point comparisons. Different evaluation orders can produce small rounding differences.
- `dg_blk03tk32` has indexing that deserves careful review in its unrolled remainder paths. Do not treat this implementation as validated without checking against the baseline.
- Several performance-counter events are hardware-specific and may be unsupported, unavailable in virtualized environments, or blocked by permissions.
- The `-O3avx` executable rule in the original Makefile does not apply `-mavx` at its compile step (despite the target name), so confirm the actual compiler flags before interpreting it as an AVX comparison.
- `make` and benchmark scripts expect output directories which are not version-controlled. Create them before building.
- This is C code, not a C++ or GPU implementation; no GPU or multi-node benchmark is included.

No runtime tests were performed as part of this README revision, and no experimental speedup figures have been invented.
