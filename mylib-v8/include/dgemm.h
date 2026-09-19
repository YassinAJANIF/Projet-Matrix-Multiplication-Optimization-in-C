#pragma once

double **create_mat(size_t size);

void init_mat(double **m, double val, size_t size);

void reset_mat(double **m, size_t size);

int check_mat(double **m1, double**m2, size_t size);
void dump_mat(double **m, size_t size);

// Matrix multiplication
void dgemm(double **c, double **a, double **b, size_t size);

// Matrix multiplication
void dg_blk01tk32(double **c, double **a, double **b, size_t size);
void dg_blk01tk64(double **c, double **a, double **b, size_t size);
void dg_blk01tk128(double **c, double **a, double **b, size_t size);
void dg_blk01tk256(double **c, double **a, double **b, size_t size);

// Blocked (for Cache) Matrix multiplication
void dg_blk_01(double **c, double **a, double **b, size_t size);

// Blocked (for Cache and registers) Matrix multiplication
void dg_blk02tk32(double **c, double **a, double **b, size_t size);

// Blocked (for Cache and registers) Matrix multiplication
void dg_blk03tk32(double **c, double **a, double **b, size_t size);
