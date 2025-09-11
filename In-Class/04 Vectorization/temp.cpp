/* matrix_multiply.cpp */

// To compile with and without vectorization (in gcc):
// gcc -o <executable_name> <file_name> -O1     <--- no vectorization
// Flag to vectorize : -ftree-vectorize  
// Flag needed for vectorization of X86 processors : -msse -msse2
// Flag needed for vectorization of PowerPC platforms : -maltivec
// Other optional flags (floating point reductions) : -ffast-math -fassociative-math
//
// To see what the compiler vectorizes : -fopt-info-vec (or -fopt-info-vec-optimized)
// To see what the compiler is not able to vectorize : -fopt-info-vec-missed


#include <stdlib.h>
#include <stdio.h>
#include <cmath>
#include <cstring>
#include "../timer.h"

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void matmat1(int n, double* A, double*  B, double* C)
{
    memset(C, 0, n * n * sizeof(double));
    
    
        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < n; j++) 
            {
                for (int k = 0; k < n; k++)
                {
                    // C[j][k] += A[j][i] * B[i][k]
                    C[j*n + k] += A[j*n + i] * B[i*n + k];
                }
            }
        }
}

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void matmat2(int n, double* A, double*  B, double* C)
{
    memset(C, 0, n * n * sizeof(double));
    
    
        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < n; j++) 
            {
                for (int k = 0; k < n; k++)
                {
                    // C[k][i] += A[k][j] * B[j][i]
                    C[k*n + i] += A[k*n + j] * B[j*n + i];
                }
            }
        }
    
}

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void matmat3(int n, double* A, double*  B, double* C)
{
    memset(C, 0, n * n * sizeof(double));
    

        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < n; j++) 
            {
                for (int k = 0; k < n; k++)
                {
                    // C[k][j] += A[k][i] * B[i][j]
                    C[k*n + j] += A[k*n + i] * B[i*n + j];
                }
            }
        }
    
}

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void matmat4(int n, double* A, double*  B, double* C)
{
    memset(C, 0, n * n * sizeof(double));
    

        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < n; j++) 
            {
                for (int k = 0; k < n; k++)
                {
                    // C[i][j] += A[i][k] * B[k][j]
                    C[i*n + j] += A[i*n + k] * B[k*n + j];
                }
            }
        }
    
}

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void matmat5(int n, double* A, double*  B, double* C)
{
    memset(C, 0, n * n * sizeof(double));
    

        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < n; j++) 
            {
                for (int k = 0; k < n; k++)
                {
                    // C[i][k] += A[i][j] * B[j][k]
                    C[i*n + k] += A[i*n + j] * B[j*n + k];
                }
            }
        }
    
}


__attribute__((noinline, optimize("no-tree-vectorize")))
static void set_matrix(int n, double* A, double* B)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            A[i*n+j] = 1.0/(i+1);
            B[i*n+j] = 1.0;
        }
    }
}
int main(int argc, char* argv[])
{

    double start, end;
    int n_access = 1000000000;

    if (argc <= 1)
    {
        printf("Need Matrix Dimemsion n passed as Command Line Arguments (e.g. ./matmat 8)\n");
        return 0;
    }

    int n = atoi(argv[1]);

    int n_iter = (n_access / (n*n*n)) + 1;

    double* A = (double*)malloc(n*n*sizeof(double));
    double* B = (double*)malloc(n*n*sizeof(double));
    double* C = (double*)malloc(n*n*sizeof(double));
    double* C_new = (double*)malloc(n*n*sizeof(double));

    set_matrix(n, A, B);

    matmat1(n, A, B, C);
    matmat2(n, A, B, C);
    matmat3(n, A, B, C);
    matmat4(n, A, B, C);
    matmat5(n, A, B, C);

    free(A);
    free(B);
    free(C);
        
    return 0;
}
