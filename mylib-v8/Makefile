CC=gcc
DEBUG_CFLAGS=-g
CFLAGS=-Wall -I./include $(DEBUG_CFLAGS)
LDFLAGS=

# MAIN TARGET
all: optimizations

#optimizations:  bin/dg-blk-01-O3.out bin/dg-blk-02-O2.out bin/dg-blk-02-O3.out
optimizations:  bin/dg-select-O1.out bin/dg-select-O2.out bin/dg-select-O3.out bin/dg-select-O3avx.out

#all: lib/mylib.a bin/test-001.out bin/test-002.out bin/perftest-001.out

####################################################################
# LIBRARY BUILD DEFAULT (-O0)
####################################################################
lib/mylib.a: build/common.o build/ddot.o build/dgemm.o
	ar -qc $@ $^
build/common.o: src/common.c include/common.h
	$(CC) $(CFLAGS) $< -c -o $@
build/ddot.o: src/ddot.c include/ddot.h
	$(CC) $(CFLAGS) $< -c -o $@
build/dgemm.o: src/dgemm.c include/dgemm.h
	$(CC) $(CFLAGS) $< -c -o $@

####################################################################
# LIBRARY BUILD -O1
####################################################################
lib/mylib-O1.a: build/common-O1.o build/ddot-O1.o build/dgemm-O1.o
	ar -qc $@ $^
build/common-O1.o: src/common.c include/common.h
	$(CC) $(CFLAGS) -O1 $< -c -o $@
build/ddot-O1.o: src/ddot.c include/ddot.h
	$(CC) $(CFLAGS) -O1 $< -c -o $@
build/dgemm-O1.o: src/dgemm.c include/dgemm.h
	$(CC) $(CFLAGS) -O1 $< -c -o $@

####################################################################
# LIBRARY BUILD -O2
####################################################################
lib/mylib-O2.a: build/common-O2.o build/ddot-O2.o build/dgemm-O2.o
	ar -qc $@ $^
build/common-O2.o: src/common.c include/common.h
	$(CC) $(CFLAGS) -O2 $< -c -o $@
build/ddot-O2.o: src/ddot.c include/ddot.h
	$(CC) $(CFLAGS) -O2 $< -c -o $@
build/dgemm-O2.o: src/dgemm.c include/dgemm.h
	$(CC) $(CFLAGS) -O2 $< -c -o $@

####################################################################
# LIBRARY BUILD -O3
####################################################################
lib/mylib-O3.a: build/common-O3.o build/ddot-O3.o build/dgemm-O3.o
	ar -qc $@ $^
build/common-O3.o: src/common.c include/common.h
	$(CC) $(CFLAGS) -O3 $< -c -o $@
build/ddot-O3.o: src/ddot.c include/ddot.h
	$(CC) $(CFLAGS) -O3 $< -c -o $@
build/dgemm-O3.o: src/dgemm.c include/dgemm.h
	$(CC) $(CFLAGS) -O3 $< -c -o $@

####################################################################
# LIBRARY BUILD -O3
####################################################################
lib/mylib-O3avx.a: build/common-O3avx.o build/ddot-O3avx.o build/dgemm-O3avx.o
	ar -qc $@ $^
build/common-O3avx.o: src/common.c include/common.h
	$(CC) $(CFLAGS) -O3 -mavx $< -c -o $@
build/ddot-O3avx.o: src/ddot.c include/ddot.h
	$(CC) $(CFLAGS) -O3 -mavx $< -c -o $@
build/dgemm-O3avx.o: src/dgemm.c include/dgemm.h
	$(CC) $(CFLAGS) -O3 -mavx $< -c -o $@

####################################################################
# PERF TEST BUILD -O0
####################################################################
# PERFTEST 001
bin/dg-select-O0.out: build/dg-select-O0.o lib/mylib.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-select-O0.o: src/dg-select.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O0 $< -c -o $@
####################################################################
# PERF TEST BUILD -O1
####################################################################
# PERFTEST 001
bin/dg-select-O1.out: build/dg-select-O1.o lib/mylib-O1.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-select-O1.o: src/dg-select.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O1 $< -c -o $@
####################################################################
# PERF TEST BUILD -O2
####################################################################
# PERFTEST 001
bin/dg-select-O2.out: build/dg-select-O2.o lib/mylib-O2.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-select-O2.o: src/dg-select.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O2 $< -c -o $@
####################################################################
# PERF TEST BUILD -O3
####################################################################
# PERFTEST 001
bin/dg-select-O3.out: build/dg-select-O3.o lib/mylib-O3.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-select-O3.o: src/dg-select.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O3 $< -c -o $@

####################################################################
# PERF TEST BUILD -O3AVX
####################################################################
# PERFTEST 001
bin/dg-select-O3avx.out: build/dg-select-O3avx.o lib/mylib-O3avx.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-select-O3avx.o: src/dg-select.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O3 $< -c -o $@

####################################################################
# DG BLK 01 TK=32 --- RUNS
####################################################################
dg-blk01tk32-O3-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 blk01tk32
	@./bin/dg-select-O3.out 200 blk01tk32
	@./bin/dg-select-O3.out 400 blk01tk32
	@./bin/dg-select-O3.out 800 blk01tk32
	@./bin/dg-select-O3.out 1000 blk01tk32
	@./bin/dg-select-O3.out 1200 blk01tk32
data/dg-blk01tk32-O3.dat:
	make --no-print-directory -s dg-blk01tk32-O3-run > $@

####################################################################
# DG BLK 01 TK=64 --- RUNS
####################################################################
dg-blk01tk64-O3-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 blk01tk64
	@./bin/dg-select-O3.out 200 blk01tk64
	@./bin/dg-select-O3.out 400 blk01tk64
	@./bin/dg-select-O3.out 800 blk01tk64
data/dg-blk01tk64-O3.dat:
	make --no-print-directory -s dg-blk01tk64-O3-run > $@

####################################################################
# DG BLK 01 TK=128 --- RUNS
####################################################################
dg-blk01tk128-O3-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 blk01tk128
	@./bin/dg-select-O3.out 200 blk01tk128
	@./bin/dg-select-O3.out 400 blk01tk128
	@./bin/dg-select-O3.out 800 blk01tk128
data/dg-blk01tk128-O3.dat:
	make --no-print-directory -s dg-blk01tk128-O3-run > $@

####################################################################
# DG BLK 01 TK=256 --- RUNS
####################################################################
dg-blk01tk256-O3-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 blk01tk256
	@./bin/dg-select-O3.out 200 blk01tk256
	@./bin/dg-select-O3.out 400 blk01tk256
	@./bin/dg-select-O3.out 800 blk01tk256
data/dg-blk01tk256-O3.dat:
	make --no-print-directory -s dg-blk01tk256-O3-run > $@

####################################################################
# DG BLK 02 TK=32 --- RUNS
####################################################################
dg-blk02tk32-O3-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 blk02tk32
	@./bin/dg-select-O3.out 200 blk02tk32
	@./bin/dg-select-O3.out 400 blk02tk32
	@./bin/dg-select-O3.out 800 blk02tk32
	@./bin/dg-select-O3.out 1000 blk02tk32
	@./bin/dg-select-O3.out 1200 blk02tk32
data/dg-blk02tk32-O3.dat:
	make --no-print-directory -s dg-blk02tk32-O3-run > $@

####################################################################
# DG BLK 02 TK=32 --- RUNS
####################################################################
dg-blk03tk32-O3avx-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 blk03tk32
	@./bin/dg-select-O3.out 200 blk03tk32
	@./bin/dg-select-O3.out 400 blk03tk32
	@./bin/dg-select-O3.out 800 blk03tk32
	@./bin/dg-select-O3.out 1000 blk03tk32
	@./bin/dg-select-O3.out 1200 blk03tk32
data/dg-blk03tk32-O3avx.dat:
	make --no-print-directory -s dg-blk03tk32-O3avx-run > $@


####################################################################
# DG BLK 02 --- BUILD -O2
####################################################################
# PERFTEST BLK 02
bin/dg-blk-02-O2.out: build/dg-blk-02-O2.o lib/mylib-O2.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-blk-02-O2.o: src/dg-blk-02.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O2 $< -c -o $@
####################################################################
# DG BLK 01 --- RUNS
####################################################################
dg-blk-02-O2-run: bin/dg-blk-02-O2.out
	@ echo "Size	Cycles"
	@./bin/dg-blk-02-O2.out 100
	@./bin/dg-blk-02-O2.out 200
	@./bin/dg-blk-02-O2.out 400
	@./bin/dg-blk-02-O2.out 800
data/dg-blk-02-O2.dat: dg-blk-02-O2-run
	make --no-print-directory -s dg-blk-02-O2-run > $@

####################################################################
# DG BLK 02 --- BUILD -O3
####################################################################
# PERFTEST BLK 02
bin/dg-blk-02-O3.out: build/dg-blk-02-O3.o lib/mylib-O3.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
build/dg-blk-02-O3.o: src/dg-blk-02.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) -O3 $< -c -o $@
####################################################################
# DG BLK 01 --- RUNS
####################################################################
dg-blk-02-O3-run: bin/dg-blk-02-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-blk-02-O3.out 100
	@./bin/dg-blk-02-O3.out 200
	@./bin/dg-blk-02-O3.out 400
	@./bin/dg-blk-02-O3.out 800
data/dg-blk-02-O3.dat: dg-blk-02-O3-run
	make --no-print-directory -s dg-blk-02-O3-run > $@




####################################################################
# CLEAN
####################################################################
clean:
	rm -f ./build/*.o ./lib/*.a ./bin/*.out src/*~ include/*~

####################################################################
# TESTS UNITAIRES
####################################################################
tu-dgemm-O1-8: bin/dg-select-O1.out
	./bin/dg-select-O1.out 8 tu-dgemm

tu-dgemm-O1-32: bin/dg-select-O1.out
	./bin/dg-select-O1.out 32 tu-dgemm

tu-blk01tk32-O1: bin/dg-select-O1.out
	./bin/dg-select-O1.out 8 tu-blk01tk32
	./bin/dg-select-O1.out 32 tu-blk01tk32
	./bin/dg-select-O1.out 35 tu-blk01tk32

tu-blk02tk32-O1: bin/dg-select-O1.out
	./bin/dg-select-O1.out 8 tu-blk02tk32
	./bin/dg-select-O1.out 9 tu-blk02tk32
	./bin/dg-select-O1.out 32 tu-blk02tk32
	./bin/dg-select-O1.out 35 tu-blk02tk32


####################################################################
# PERFORMANCE TEST RUNS
####################################################################
dg-select-O0-run: bin/dg-select-O0.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O0.out 100 dgemm
	@./bin/dg-select-O0.out 200 dgemm
	@./bin/dg-select-O0.out 400 dgemm
	@./bin/dg-select-O0.out 800 dgemm
	@./bin/dg-select-O0.out 1000 dgemm
	@./bin/dg-select-O0.out 1200 dgemm

dg-select-O1-run: bin/dg-select-O1.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O1.out 100 dgemm
	@./bin/dg-select-O1.out 200 dgemm
	@./bin/dg-select-O1.out 400 dgemm
	@./bin/dg-select-O1.out 800 dgemm
	@./bin/dg-select-O1.out 1000 dgemm
	@./bin/dg-select-O1.out 1200 dgemm

dg-select-O2-run: bin/dg-select-O2.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O2.out 100 dgemm
	@./bin/dg-select-O2.out 200 dgemm
	@./bin/dg-select-O2.out 400 dgemm
	@./bin/dg-select-O2.out 800 dgemm
	@./bin/dg-select-O2.out 1000 dgemm
	@./bin/dg-select-O2.out 1200 dgemm

dg-select-O3-run: bin/dg-select-O3.out
	@ echo "Size	Cycles"
	@./bin/dg-select-O3.out 100 dgemm
	@./bin/dg-select-O3.out 200 dgemm
	@./bin/dg-select-O3.out 400 dgemm
	@./bin/dg-select-O3.out 800 dgemm
	@./bin/dg-select-O3.out 1000 dgemm
	@./bin/dg-select-O3.out 1200 dgemm



data/dg-select-O0.dat: dg-select-O0-run
	make --no-print-directory -s dg-select-O0-run > $@

data/dg-select-O1.dat: dg-select-O1-run
	make --no-print-directory -s dg-select-O1-run > $@

data/dg-select-O2.dat: dg-select-O2-run
	make --no-print-directory -s dg-select-O2-run > $@

data/dg-select-O3.dat: dg-select-O3-run
	make --no-print-directory -s dg-select-O3-run > $@



####################################################################
# PERFORMANCE PLOTS
####################################################################
data/gp-001.plt: data/dg-select-O0.dat data/dg-select-O1.dat data/dg-select-O2.dat data/dg-select-O3.dat data/dg-blk-01-O3.dat
	echo "set multiplot" > $@
	echo "plot 'data/dg-select-O0.dat' u 1:2 w lines, 'data/dg-select-O1.dat' u 1:2 w lines, 'data/dg-select-O2.dat' u 1:2 w lines, 'data/dg-select-O3.dat' u 1:2 w lines, 'data/dg-blk-01-O3.dat' u 1:2 w lines" >> $@
	@echo "pause -1" >> $@

run-gp-001.plot: data/gp-001.plt data/dg-select-O0.dat data/dg-select-O1.dat data/dg-select-O2.dat data/dg-select-O3.dat
	gnuplot $<

####################################################################
# PERFORMANCE OPTIMIZATIONS PLOTS
####################################################################
data/gp-opt.plt: data/dg-select-O3.dat data/dg-blk01tk32-O3.dat data/dg-blk02tk32-O3.dat data/dg-blk03tk32-O3avx.dat
	echo "set multiplot" > $@
	echo "plot 'data/dg-select-O3.dat' u 1:2 w lines, 'data/dg-blk01tk32-O3.dat' u 1:2 w lines, 'data/dg-blk02tk32-O3.dat' u 1:2 w lines, 'data/dg-blk03tk32-O3avx.dat' u 1:2 w lines" >> $@
	@echo "pause -1" >> $@

run-gp-opt.plot: data/gp-opt.plt data/dg-select-O3.dat data/dg-blk01tk32-O3.dat data/dg-blk02tk32-O3.dat  data/dg-blk03tk32-O3avx.dat
	gnuplot $<

####################################################################
# PERFORMANCE OPTIMIZATIONS PLOTS
####################################################################
data/gp-opt-tk.plt: data/dg-select-O3.dat data/dg-blk01tk32-O3.dat data/dg-blk01tk64-O3.dat data/dg-blk01tk128-O3.dat data/dg-blk01tk256-O3.dat
	echo "set multiplot" > $@
	echo "plot 'data/dg-select-O3.dat' u 1:2 w lines, 'data/dg-blk01tk32-O3.dat' u 1:2 w lines, 'data/dg-blk01tk64-O3.dat' u 1:2 w lines, 'data/dg-blk01tk128-O3.dat' u 1:2 w lines, 'data/dg-blk01tk256-O3.dat' u 1:2 w lines" >> $@
	@echo "pause -1" >> $@

run-gp-opt-tk.plot: data/gp-opt-tk.plt data/dg-select-O3.dat data/dg-blk01tk32-O3.dat  data/dg-blk01tk64-O3.dat  data/dg-blk01tk128-O3.dat  data/dg-blk01tk256-O3.dat
	gnuplot $<

cleandata:
	rm -Rf data/* perf/*

# ####################################################################
# # PERF STAT RUNS
# ####################################################################
# perfstat-opt: perf/perfstat-dg-001-O3.data perf/perfstat-dg-blk-01-O3.data perf/perfstat-dg-blk-02-O2.data perf/perfstat-dg-blk-02-O3.data

# perf/perfstat-dg-001-O3.data:
# 	perf_5.15 stat -o $@ -e cycles,instructions,cache-references,cache-misses ./bin/dg-select-O3.out 800

# perf/perfstat-dg-blk-01-O3.data:
# 	perf_5.15 stat -o $@ -e cycles,instructions,cache-references,cache-misses ./bin/dg-blk-01-O3.out 800

# perf/perfstat-dg-blk-02-O2.data:
# 	perf_5.15 stat -o $@ -e cycles,instructions,cache-references,cache-misses ./bin/dg-blk-02-O2.out 800

# perf/perfstat-dg-blk-02-O3.data:
# 	perf_5.15 stat -o $@ -e cycles,instructions,cache-references,cache-misses ./bin/dg-blk-02-O3.out 800


EVENTS=cycles,instructions,cache-references,cache-misses
#EVENTS=cycles,instructions,dTLB-loads,dTLB-misses
#EVENTS=dTLB-loads,dTLB-load-misses,dTLB-stores,dTLB-store-misses

####################################################################
# PERF STAT RUNS
####################################################################
# perfstat-opt-tk: perf/perfstat-dg-blk01tk32-O3.data perf/perfstat-dg-blk01tk64-O3.data perf/perfstat-dg-blk01tk128-O3.data perf/perfstat-dg-blk01tk256-O3.data

# perf/perfstat-dg-blk01tk32-O3.data:
# 	perf stat -o $@ -e $(EVENTS) ./bin/dg-select-O3.out 800 blk01tk32

# perf/perfstat-dg-blk01tk64-O3.data:
# 	perf stat -o $@ -e $(EVENTS) ./bin/dg-select-O3.out 800 blk01tk64

# perf/perfstat-dg-blk01tk128-O3.data:
# 	perf stat -o $@ -e $(EVENTS) ./bin/dg-select-O3.out 800 blk01tk128

# perf/perfstat-dg-blk01tk256-O3.data:
# 	perf stat -o $@ -e $(EVENTS) ./bin/dg-select-O3.out 800 blk01tk256

EVENTS_BASE=cycles,instructions,cache-references,cache-misses
####################################################################
# PERF STAT RUNS
####################################################################
perf/perfstat-dgemm-blk01tk32-blk02tk32.base: perf/perfstat-dg-dgemm-O3.data perf/perfstat-dg-blk01tk32-O3.data perf/perfstat-dg-blk02tk32-O3.data perf/perfstat-dg-blk03tk32-O3.data
	cat perf/perfstat-dg-dgemm-O3.data perf/perfstat-dg-blk01tk32-O3.data perf/perfstat-dg-blk02tk32-O3.data perf/perfstat-dg-blk03tk32-O3.data > $@

perf/perfstat-dg-dgemm-O3.data:
	perf stat -o $@ -e $(EVENTS_BASE) ./bin/dg-select-O3.out 800 dgemm

perf/perfstat-dg-blk01tk32-O3.data:
	perf stat -o $@ -e $(EVENTS_BASE) ./bin/dg-select-O3.out 800 blk01tk32

perf/perfstat-dg-blk02tk32-O3.data:
	perf stat -o $@ -e $(EVENTS) ./bin/dg-select-O3.out 800 blk02tk32

perf/perfstat-dg-blk03tk32-O3.data:
	perf stat -o $@ -e $(EVENTS) ./bin/dg-select-O3.out 800 blk03tk32


EVENTS_FPARITH=fp_arith_inst_retired.scalar_double,fp_arith_inst_retired.128b_packed_double,fp_arith_inst_retired.256b_packed_double
####################################################################
# PERF STAT RUNS
####################################################################
perf/perfstat-dgemm-blk01tk32-blk02tk32.fparith: perf/perfstat-dg-dgemm-O3-fparith.data perf/perfstat-dg-blk01tk32-O3-fparith.data perf/perfstat-dg-blk02tk32-O3-fparith.data perf/perfstat-dg-blk02tk32-O3avx-fparith.data perf/perfstat-dg-blk03tk32-O3avx-fparith.data
	cat perf/perfstat-dg-dgemm-O3-fparith.data perf/perfstat-dg-blk01tk32-O3-fparith.data perf/perfstat-dg-blk02tk32-O3-fparith.data  perf/perfstat-dg-blk02tk32-O3avx-fparith.data perf/perfstat-dg-blk03tk32-O3avx-fparith.data > $@

perf/perfstat-dg-dgemm-O3-fparith.data:
	perf stat -o $@ -e $(EVENTS_FPARITH) ./bin/dg-select-O3.out 800 dgemm

perf/perfstat-dg-blk01tk32-O3-fparith.data:
	perf stat -o $@ -e $(EVENTS_FPARITH) ./bin/dg-select-O3.out 800 blk01tk32

perf/perfstat-dg-blk02tk32-O3-fparith.data:
	perf stat -o $@ -e $(EVENTS_FPARITH) ./bin/dg-select-O3.out 800 blk02tk32

perf/perfstat-dg-blk02tk32-O3avx-fparith.data:
	perf stat -o $@ -e $(EVENTS_FPARITH) ./bin/dg-select-O3avx.out 800 blk02tk32

perf/perfstat-dg-blk03tk32-O3avx-fparith.data:
	perf stat -o $@ -e $(EVENTS_FPARITH) ./bin/dg-select-O3avx.out 800 blk03tk32























####################################################################
# PERF STAT RUNS
####################################################################

perfstat-001:
	perf stat -e $(EVENTS) ./bin/perftest-001.out 700

#	perf stat -e instructions ./bin/perftest-001.out 700

#	perf stat -e cycles,instructions,cache-references,cache-misses ./bin/perftest-001.out 700

perfstat-002:
	perf stat -e $(EVENTS) ./bin/perftest-001.out 700

perfrecord-001:
	perf record -e $(EVENTS) -o perf.data -- ./bin/perftest-001.out 700

perfrecord-cg-001:
	perf record --call-graph dwarf -e cycles,instructions,cache-references,cache-misses -o perf.data -- ./bin/perftest-001.out 700
#perf record -e cycles,instructions,cache-references,cache-misses -a -- ./bin/perftest-001.out 700


####################################################################
# TEST BUILD
####################################################################
# TEST 001
bin/test-001.out: build/test-001.o lib/mylib.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

build/test-001.o: src/test-001.c include/common.h include/ddot.h
	$(CC) $(CFLAGS) $< -c -o $@

# TEST 002
bin/test-002.out: build/test-002.o lib/mylib.a
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

build/test-002.o: src/test-002.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) $< -c -o $@

####################################################################
# TEST RUNS
####################################################################
runtests: test-001 test-002
	@echo "[END of TESTS]..."

test-001:
	./bin/test-001.out
	@echo "[Test-001-END]"

test-002:
	./bin/test-002.out
	@echo "[Test-002-END]"
build/perftest-001.o: src/perftest-001.c include/common.h include/dgemm.h
	$(CC) $(CFLAGS) $< -c -o $@
