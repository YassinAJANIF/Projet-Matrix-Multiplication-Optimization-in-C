#include <stdlib.h>
#include <stdio.h>
#include "dgemm.h"

double **create_mat(size_t size)
{
  double **m=(double **)malloc(sizeof(double*)*size);
  for (int i=0; i<size; i++)
    m[i]=(double *)malloc(sizeof(double)*size);
  return m;
}

void init_mat(double **m, double val, size_t size)
{
  for (int i=0; i<size; i++)
    {
      for (int j=0; j<size; j++)
	{
	  m[i][j]=val; 
	}
    }
}

void reset_mat(double **m, size_t size)
{
  for (int i=0; i<size; i++)
    {
      for (int j=0; j<size; j++)
	{
	  m[i][j]=0.0; 
	}
    }
  
}

void dump_mat(double **m, size_t size)
{
  for (int i=0; i<size; i++)
    {
      for (int j=0; j<size; j++)
	{
	  printf("%lf ",m[i][j]);
	}
      printf("\n");
    }
}

int check_mat(double **m1, double **m2, size_t size)
{
  for (int i=0; i<size; i++)
    {
      for (int j=0; j<size; j++)
        if (m1[i][j]!=m2[i][j]) return 0;
    }
  return 1;
}

// Matrix multiplication
void dgemm(double **c, double **a, double **b, size_t size)
{
  for (int i=0; i<size; i++)
    {
      for (int j=0; j<size; j++)
      {
        for (int k=0; k<size; k++)
        {
          c[i][j]=c[i][j] + a[i][k] * b[k][j];
        }
      }
    }
}

#define MIN(a,b) ((a)<(b)?(a):(b))

// Blocked Matrix multiplication
void dg_blk_01(double **c, double **a, double **b, size_t size)
{
  const int Ti=32;
  const int Tj=32;
  const int Tk=32;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        for (int i=ii; i<MIN(ii+Ti,size); i+=1)
        {
          for (int j=jj; j<MIN(jj+Tj,size); j+=1)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}
void dg_blk01tk32(double **c, double **a, double **b, size_t size)
{
  const int Ti=32;
  const int Tj=32;
  const int Tk=32;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        for (int i=ii; i<MIN(ii+Ti,size); i+=1)
        {
          for (int j=jj; j<MIN(jj+Tj,size); j+=1)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}
void dg_blk01tk64(double **c, double **a, double **b, size_t size)
{
  const int Ti=16;
  const int Tj=32;
  const int Tk=64;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        for (int i=ii; i<MIN(ii+Ti,size); i+=1)
        {
          for (int j=jj; j<MIN(jj+Tj,size); j+=1)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}
void dg_blk01tk128(double **c, double **a, double **b, size_t size)
{
  const int Ti=8;
  const int Tj=16;
  const int Tk=128;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        for (int i=ii; i<MIN(ii+Ti,size); i+=1)
        {
          for (int j=jj; j<MIN(jj+Tj,size); j+=1)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}
void dg_blk01tk256(double **c, double **a, double **b, size_t size)
{
  const int Ti=4;
  const int Tj=16;
  const int Tk=256;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        for (int i=ii; i<MIN(ii+Ti,size); i+=1)
        {
          for (int j=jj; j<MIN(jj+Tj,size); j+=1)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}
// Blocked Matrix multiplication
void dg_blk02tk32(double **restrict c,double **restrict  a,double **restrict  b, size_t size)
{
  const int Ti=32;
  const int Tj=32;
  const int Tk=32;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        int i;
        for (i=ii; i<MIN(ii+Ti,size-1); i+=2)
        {
          int j;
          for (j=jj; j<MIN(jj+Tj,size-1); j+=2)
          {
            double ci0j0 = c[i+0][j+0];
            double ci0j1 = c[i+0][j+1];
            double ci1j0 = c[i+1][j+0];
            double ci1j1 = c[i+1][j+1];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double ai1k = a[i+1][k];
              double bkj0 = b[k][j+0];
              double bkj1 = b[k][j+1];

              ci0j0 = ci0j0 + ai0k * bkj0;
              ci0j1 = ci0j1 + ai0k * bkj1;

              ci1j0 = ci1j0 + ai1k * bkj0;
              ci1j1 = ci1j1 + ai1k * bkj1;

            }
            c[i+0][j+0]=ci0j0;
            c[i+0][j+1]=ci0j1;
            c[i+1][j+0]=ci1j0;
            c[i+1][j+1]=ci1j1;
          }
          for (;j<MIN(jj+Tj,size); j++)
          {
            double ci0j0 = c[i+0][j+0];
            double ci1j0 = c[i+1][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double ai1k = a[i+1][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
              ci1j0 = ci1j0 + ai1k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
            c[i+1][j+0]=ci1j0;
          }
        }
        for (;i<MIN(ii+Ti,size); i++)
        {
          int j;
          for (j=jj; j<MIN(jj+Tj,size-1); j+=2)
          {
            double ci0j0 = c[i+0][j+0];
            double ci0j1 = c[i+0][j+1];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              double bkj1 = b[k][j+1];

              ci0j0 = ci0j0 + ai0k * bkj0;
              ci0j1 = ci0j1 + ai0k * bkj1;

            }
            c[i+0][j+0]=ci0j0;
            c[i+0][j+1]=ci0j1;
          }
          for (;j<MIN(jj+Tj,size); j++)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}

// Blocked Matrix multiplication
void dg_blk03tk32(double **restrict c,double **restrict  a,double **restrict  b, size_t size)
{
  const int Ti=32;
  const int Tj=32;
  const int Tk=32;

  for (int ii=0; ii<size; ii=ii+Ti)
  {
    for (int jj=0; jj<size; jj=jj+Tj)
    {
      for (int kk=0; kk<size; kk=kk+Tk)
      {
        int i;
        for (i=ii; i<MIN(ii+Ti,size-3); i+=4)
        {
          int j;
          for (j=jj; j<MIN(jj+Tj,size-7); j+=8)
          {
            double ci0j0 = c[i+0][j+0];
            double ci0j1 = c[i+0][j+1];
            double ci0j2 = c[i+0][j+2];
            double ci0j3 = c[i+0][j+3];
            double ci0j4 = c[i+0][j+4];
            double ci0j5 = c[i+0][j+5];
            double ci0j6 = c[i+0][j+6];
            double ci0j7 = c[i+0][j+7];

            double ci1j0 = c[i+1][j+0];
            double ci1j1 = c[i+1][j+1];
            double ci1j2 = c[i+1][j+2];
            double ci1j3 = c[i+1][j+3];
            double ci1j4 = c[i+1][j+4];
            double ci1j5 = c[i+1][j+5];
            double ci1j6 = c[i+1][j+6];
            double ci1j7 = c[i+1][j+7];

            double ci2j0 = c[i+2][j+0];
            double ci2j1 = c[i+2][j+1];
            double ci2j2 = c[i+2][j+2];
            double ci2j3 = c[i+2][j+3];
            double ci2j4 = c[i+2][j+4];
            double ci2j5 = c[i+2][j+5];
            double ci2j6 = c[i+2][j+6];
            double ci2j7 = c[i+2][j+7];

            double ci3j0 = c[i+3][j+0];
            double ci3j1 = c[i+3][j+1];
            double ci3j2 = c[i+3][j+2];
            double ci3j3 = c[i+3][j+3];
            double ci3j4 = c[i+3][j+4];
            double ci3j5 = c[i+3][j+5];
            double ci3j6 = c[i+3][j+6];
            double ci3j7 = c[i+3][j+7];

            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double ai1k = a[i+1][k];
              double ai2k = a[i+2][k];
              double ai3k = a[i+3][k];

              double bkj0 = b[k][j+0];
              double bkj1 = b[k][j+1];
              double bkj2 = b[k][j+2];
              double bkj3 = b[k][j+3];
              double bkj4 = b[k][j+4];
              double bkj5 = b[k][j+5];
              double bkj6 = b[k][j+6];
              double bkj7 = b[k][j+7];

              ci0j0 = ci0j0 + ai0k * bkj0;
              ci0j1 = ci0j1 + ai0k * bkj1;
              ci0j2 = ci0j2 + ai0k * bkj2;
              ci0j3 = ci0j3 + ai0k * bkj3;
              ci0j4 = ci0j4 + ai0k * bkj4;
              ci0j5 = ci0j5 + ai0k * bkj5;
              ci0j6 = ci0j6 + ai0k * bkj6;
              ci0j7 = ci0j7 + ai0k * bkj7;

              ci1j0 = ci1j0 + ai1k * bkj0;
              ci1j1 = ci1j1 + ai1k * bkj1;
              ci1j2 = ci1j2 + ai1k * bkj2;
              ci1j3 = ci1j3 + ai1k * bkj3;
              ci1j4 = ci1j4 + ai1k * bkj4;
              ci1j5 = ci1j5 + ai1k * bkj5;
              ci1j6 = ci1j6 + ai1k * bkj6;
              ci1j7 = ci1j7 + ai1k * bkj7;

              ci2j0 = ci2j0 + ai2k * bkj0;
              ci2j1 = ci2j1 + ai2k * bkj1;
              ci2j2 = ci2j2 + ai2k * bkj2;
              ci2j3 = ci2j3 + ai2k * bkj3;
              ci2j4 = ci2j4 + ai2k * bkj4;
              ci2j5 = ci2j5 + ai2k * bkj5;
              ci2j6 = ci2j6 + ai2k * bkj6;
              ci2j7 = ci2j7 + ai2k * bkj7;

              ci3j0 = ci3j0 + ai3k * bkj0;
              ci3j1 = ci3j1 + ai3k * bkj1;
              ci3j2 = ci3j2 + ai3k * bkj2;
              ci3j3 = ci3j3 + ai3k * bkj3;
              ci3j4 = ci3j4 + ai3k * bkj4;
              ci3j5 = ci3j5 + ai3k * bkj5;
              ci3j6 = ci3j6 + ai3k * bkj6;
              ci3j7 = ci3j7 + ai3k * bkj7;

            }
            c[i+0][j+0]=ci0j0;
            c[i+0][j+1]=ci0j1;
            c[i+0][j+2]=ci0j2;
            c[i+0][j+3]=ci0j3;
            c[i+0][j+4]=ci0j4;
            c[i+0][j+5]=ci0j5;
            c[i+0][j+6]=ci0j6;
            c[i+0][j+7]=ci0j7;

            c[i+1][j+0]=ci1j0;
            c[i+1][j+1]=ci1j1;
            c[i+1][j+2]=ci1j2;
            c[i+1][j+3]=ci1j3;
            c[i+1][j+4]=ci1j4;
            c[i+1][j+5]=ci1j5;
            c[i+1][j+6]=ci1j6;
            c[i+1][j+7]=ci1j7;

            c[i+2][j+0]=ci2j0;
            c[i+2][j+1]=ci2j1;
            c[i+2][j+2]=ci2j2;
            c[i+2][j+3]=ci2j3;
            c[i+2][j+4]=ci2j4;
            c[i+2][j+5]=ci2j5;
            c[i+2][j+6]=ci2j6;
            c[i+2][j+7]=ci2j7;

            c[i+3][j+0]=ci3j0;
            c[i+3][j+1]=ci3j1;
            c[i+3][j+2]=ci3j2;
            c[i+3][j+3]=ci3j3;
            c[i+3][j+4]=ci3j4;
            c[i+3][j+5]=ci3j5;
            c[i+3][j+6]=ci3j6;
            c[i+3][j+7]=ci3j7;
          }
          for (;j<MIN(jj+Tj,size); j++)
          {
            double ci0j0 = c[i+0][j+0];
            double ci1j0 = c[i+2][j+0];
            double ci2j0 = c[i+3][j+0];
            double ci3j0 = c[i+4][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double ai1k = a[i+1][k];
              double ai2k = a[i+2][k];
              double ai3k = a[i+3][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
              ci1j0 = ci1j0 + ai1k * bkj0;
              ci2j0 = ci2j0 + ai2k * bkj0;
              ci3j0 = ci3j0 + ai3k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
            c[i+1][j+0]=ci1j0;
            c[i+2][j+0]=ci2j0;
            c[i+3][j+0]=ci3j0;
          }
        }
        for (;i<MIN(ii+Ti,size); i++)
        {
          int j;
          for (j=jj; j<MIN(jj+Tj,size-7); j+=8)
          {
            double ci0j0 = c[i+0][j+0];
            double ci0j1 = c[i+0][j+1];
            double ci0j2 = c[i+0][j+2];
            double ci0j3 = c[i+0][j+3];
            double ci0j4 = c[i+0][j+4];
            double ci0j5 = c[i+0][j+5];
            double ci0j6 = c[i+0][j+6];
            double ci0j7 = c[i+0][j+7];

            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              double bkj1 = b[k][j+1];
              double bkj2 = b[k][j+2];
              double bkj3 = b[k][j+3];
              double bkj4 = b[k][j+4];
              double bkj5 = b[k][j+5];
              double bkj6 = b[k][j+6];
              double bkj7 = b[k][j+7];

              ci0j0 = ci0j0 + ai0k * bkj0;
              ci0j1 = ci0j1 + ai0k * bkj1;
              ci0j2 = ci0j2 + ai0k * bkj2;
              ci0j3 = ci0j3 + ai0k * bkj3;
              ci0j4 = ci0j4 + ai0k * bkj4;
              ci0j5 = ci0j5 + ai0k * bkj5;
              ci0j6 = ci0j6 + ai0k * bkj6;
              ci0j7 = ci0j7 + ai0k * bkj7;
            }
            c[i+0][j+0]=ci0j0;
            c[i+0][j+1]=ci0j1;
            c[i+0][j+2]=ci0j2;
            c[i+0][j+3]=ci0j3;
            c[i+0][j+4]=ci0j4;
            c[i+0][j+5]=ci0j5;
            c[i+0][j+6]=ci0j6;
            c[i+0][j+7]=ci0j7;
          }
          for (;j<MIN(jj+Tj,size); j++)
          {
            double ci0j0 = c[i+0][j+0];
            for (int k=kk; k<MIN(kk+Tk,size); k++)
            {
              double ai0k = a[i+0][k];
              double bkj0 = b[k][j+0];
              ci0j0 = ci0j0 + ai0k * bkj0;
            }
            c[i+0][j+0]=ci0j0;
          }
        }
      }
    }
  }
}
