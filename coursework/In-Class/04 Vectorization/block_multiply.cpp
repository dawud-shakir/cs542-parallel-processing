/* block_multiply.cpp */
// Matrix-Matrix Multiplication with Blocking
// (Not from class)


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
#include <algorithm>

using namespace std;

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void matmat(int n, double* A, double*  B, double* C, int n_iter)
{
    memset(C, 0, n * n * sizeof(double));
    
    for (int iter = 0; iter < n_iter; iter++) {
        for (int i = 0; i < n; i++) 
        {
            for (int j = 0; j < n; j++) 
            {
                for (int k = 0; k < n; k++)
                {
                    C[i*n + k] += A[i*n + j] * B[j*n + k];
                }
            }
        }
    }
}

#define BLOCK_SIZE 64

// Matrix-Matrix Multiplication of Doubles (Double Pointer)
void block_matmat(int M, int K, int N, double* A, double*  B, double* C, int n_iter)
{
    memset(C, 0, M * N * sizeof(double));
    
    for (int iter = 0; iter < n_iter; iter++) {

        for (int ii = 0; ii < M; ii += BLOCK_SIZE) {
            for (int jj = 0; jj < N; jj += BLOCK_SIZE) {
                int i_max = min(ii + BLOCK_SIZE, M);                    // Don't overshoot BLOCK_SIZE
                int j_max = min(jj + BLOCK_SIZE, N);                    // Don't overshoot BLOCK_SIZE

                for (int kk = 0; kk < K; kk += BLOCK_SIZE) {
                    int k_max = min(kk + BLOCK_SIZE, K);                // Don't overshoot BLOCK_SIZE 

                    for (int i = ii; i < i_max; ++i) {
                        for (int k = kk; k < k_max; ++k) {
                            //a_ik = A[i*K + k]; // A[i*K + k] can be precalculated here
                            for (int j = jj; j < j_max; ++j) {       
                                C[i*N + j] += A[i*K + k] * B[k*N + j];
                                // C[i*N + j] += A[i*K + k] * B[k*N + j];
                            }
                        }
                    }
                }
            }
        }

    }
}

#define PRINT_MAT 0

void print_matrix(int m, int n, double* R, const char* name)
{
#if PRINT_MAT == 0
    return;
#endif
    printf("%s:\n", name);
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%.5f ", R[i*n+j]);
        }
        printf("\n");
    }
    printf("\n");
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

    // Use square matrices for now
    int m = atoi(argv[1]);
    int n = m;
    int k = m;

    int n_iter;
    if (argc > 2) {
        n_iter = atoi(argv[2]);
    } else {
        n_iter = (n_access / (m*n*k)) + 1;
    }

    double* C_unblocked = (double*)malloc(n*n*sizeof(double));
    double* C_blocked = (double*)malloc(n*n*sizeof(double));

    // Time Unblocked Version
    {
        double* A = (double*)malloc(n*n*sizeof(double));
        double* B = (double*)malloc(n*n*sizeof(double));


        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i*n+j] = 1.0/(i+1);
                B[i*n+j] = 1.0;
            }
        }

        print_matrix(m, k, A, "A");
        print_matrix(k, n, B, "B");

        // Warm-Up cache
        //matmat(n, A, B, C_unblocked, 1);

        start = get_time();
        matmat(n, A, B, C_unblocked, n_iter);
        end = get_time();


        print_matrix(m, n, C_unblocked, "C_unblocked");

        printf("N %d, Time Per Unblocked MatMat %e\n", n, (end - start)/n_iter);

        free(A);
        free(B);
    }
    
    // Time Blocked Version
    {
        double* A = (double*)malloc(n*n*sizeof(double));
        double* B = (double*)malloc(n*n*sizeof(double));

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i*n+j] = 1.0/(i+1);
                B[i*n+j] = 1.0;
            }
        }

        print_matrix(m, k, A, "A");
        print_matrix(k, n, B, "B");
        
        // Warm-Up cache
        //block_matmat(m, k, n, A, B, C_blocked, 1);

        start = get_time();
        matmat(n, A, B, C_blocked, n_iter);
        end = get_time();
 

        print_matrix(m, n, C_blocked, "C_blocked");

        printf("N %d, Time Per Blocked MatMat %e\n", n, (end - start)/n_iter);

        free(A);
        free(B);
    }

    memcmp(C_unblocked, C_blocked, m*n*sizeof(double)) == 0 ? 
        printf("Results Matched!\n") : printf("Results Mismatched!\n");


    free(C_unblocked);
    free(C_blocked);
    return 0;
}
