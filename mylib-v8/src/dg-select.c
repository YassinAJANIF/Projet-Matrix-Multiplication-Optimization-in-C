#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#include "common.h"
#include "dgemm.h"

extern __inline__ uint64_t rdtsc(void)
{
  uint64_t a, d;
  __asm__ volatile ("rdtsc" : "=a" (a), "=d" (d));
  return (d<<32) | a;
}


int main(int argc, char **argv)
{
  int Size=0;
  char *Algo=NULL;
  if (argc>1)
    {
      Size=atoi(argv[1]);
      Algo=argv[2];
    }
  else
    {
      printf("Usage: %s <size> <algo>\n",argv[0]);
    }




  // Creer m1, m2, m3
  double **m1=create_mat(Size);
  init_mat(m1,1.0,Size);

  double **m2=create_mat(Size);
  init_mat(m2,0.5,Size);

  double **m3=create_mat(Size);
  init_mat(m3,0.0,Size);

  double **m4=create_mat(Size);
  init_mat(m4,0.0,Size);

  // TEST UNITAIRE
  if (strcmp(Algo,"tu-dgemm")==0)
  {
    uint64_t start = rdtsc();
    printf("M1:\n");
    dump_mat(m1,Size);
    printf("M2:\n");
    dump_mat(m2,Size);
    // Applicaquer la fonction ddot
    dgemm(m3, m1, m2, Size);

    uint64_t stop = rdtsc();
    printf("M3:\n");
    dump_mat(m3,Size);
    // Afficher le résultat
    printf("%d\t%ld\n",Size,stop-start);
  }
  // BASE
  // TEST UNITAIRE
  if (strcmp(Algo,"tu-blk01tk32")==0)
  {
    /*
    uint64_t start = rdtsc();
    printf("M1:\n");
    dump_mat(m1,Size);
    printf("M2:\n");
    dump_mat(m2,Size);
    */
    // Applicaquer la fonction ddot
    dgemm(m3, m1, m2, Size);
    /*
      uint64_t stop = rdtsc();
      printf("M3:\n");
      dump_mat(m3,Size);
      // Afficher le résultat
      printf("%d\t%ld\n",Size,stop-start);
    */
    dg_blk01tk32(m4, m1, m2, Size);
    if (!check_mat(m3,m4,Size))
    {
      printf("Test BLK01TK32 failed!!!\n");
    }
    else {
      printf("Test BLK01TK32 OK...\n");
    }
  }
  // TEST UNITAIRE
  if (strcmp(Algo,"tu-blk02tk32")==0)
  {
    uint64_t start = rdtsc();

    printf("M1:\n");
    dump_mat(m1,Size);
    printf("M2:\n");
    dump_mat(m2,Size);

    // Applicaquer la fonction ddot
    dgemm(m3, m1, m2, Size);

    uint64_t stop = rdtsc();
    printf("M3:\n");
    dump_mat(m3,Size);
    // Afficher le résultat
    printf("%d\t%ld\n",Size,stop-start);

      dg_blk02tk32(m4, m1, m2, Size);

      printf("M4:\n");
      dump_mat(m4,Size);

      if (!check_mat(m3,m4,Size))
      {
        printf("Test BLK02TK32 failed!!!\n");
      }
      else {
        printf("Test BLK02TK32 OK...\n");
      }
  }
  // BASE
  if (strcmp(Algo,"dgemm")==0)
  {
    uint64_t start = rdtsc();
    /*
      printf("M1:\n");
      dump_mat(m1,Size);
      printf("M2:\n");
      dump_mat(m2,Size);
    */
    // Applicaquer la fonction ddot
    dgemm(m3, m1, m2, Size);

    uint64_t stop = rdtsc();
    /*
      printf("M3:\n");
      dump_mat(m3,Size);
      // Afficher le résultat
      */
    printf("%d\t%ld\n",Size,stop-start);
  }
  // BLK 01 Tk=32
  if (strcmp(Algo,"blk01tk32")==0)
  {
    uint64_t start = rdtsc();
    // Applicaquer la fonction ddot
    dg_blk01tk32(m3, m1, m2, Size);
    uint64_t stop = rdtsc();
    printf("%d\t%ld\n",Size,stop-start);
  }
  // BLK 01 Tk=32
  if (strcmp(Algo,"blk01tk64")==0)
  {
    uint64_t start = rdtsc();
    // Applicaquer la fonction ddot
    dg_blk01tk64(m3, m1, m2, Size);
    uint64_t stop = rdtsc();
    printf("%d\t%ld\n",Size,stop-start);
  }
  // BLK 01 Tk=32
  if (strcmp(Algo,"blk01tk128")==0)
  {
    uint64_t start = rdtsc();
    // Applicaquer la fonction ddot
    dg_blk01tk128(m3, m1, m2, Size);
    uint64_t stop = rdtsc();
    printf("%d\t%ld\n",Size,stop-start);
  }
  // BLK 01 Tk=32
  if (strcmp(Algo,"blk01tk256")==0)
  {
    uint64_t start = rdtsc();
    // Applicaquer la fonction ddot
    dg_blk01tk256(m3, m1, m2, Size);
    uint64_t stop = rdtsc();
    printf("%d\t%ld\n",Size,stop-start);
  }

  if (strcmp(Algo,"blk02tk32")==0)
  {
    uint64_t start = rdtsc();
    // Applicaquer la fonction ddot
    dg_blk02tk32(m3, m1, m2, Size);
    uint64_t stop = rdtsc();
    printf("%d\t%ld\n",Size,stop-start);
  }

  if (strcmp(Algo,"blk03tk32")==0)
  {
    uint64_t start = rdtsc();
    // Applicaquer la fonction ddot
    dg_blk03tk32(m3, m1, m2, Size);
    uint64_t stop = rdtsc();
    printf("%d\t%ld\n",Size,stop-start);
  }

  return 0;
}
