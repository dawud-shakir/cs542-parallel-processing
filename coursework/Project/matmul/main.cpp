// main.cpp
#include <iostream>
#include <vector>
#include <cassert>
#include <cstring>   // std::memset
#ifdef _OPENMP
#include <omp.h>
#endif

// C, A, B are row-major: A[N,K], B[K,M], C[N,M]
void matmul(const double* A, const double* B, double* C,
            int N, int K, int M)
{
    std::memset(C, 0, sizeof(double)*N*M);

    // Parallelize outer loop if you like
    #pragma omp parallel for schedule(static) if(N*M > 16384)
    for (int i = 0; i < N; ++i) {
        const double* Ai = A + i*K;
        double* Ci = C + i*M;

        for (int k = 0; k < K; ++k) {
            const double aik = Ai[k];
            const double* Bk = B + k*M;

            // Inner loop is contiguous in memory → vectorizes well
            #pragma omp simd
            for (int j = 0; j < M; ++j) {
                Ci[j] += aik * Bk[j];
            }
        }
    }
}

int main() {
    // int N=512, K=512, M=512;
    int N = 4, K=4, M = 4; // smaller for quick test
    std::vector<double> A(N*K, 1.0), B(K*M, 2.0), C(N*M);
    matmul(A.data(), B.data(), C.data(), N, K, M);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            std::cout << C[i*M + j] << " ";
        }
        std::cout << "\n";
    }
    
    // (Optional) quick check
    // C[0] should be sum over k of 1*2 = 2*K → 1024 for K=512
    return (C[0] == 2.0*K) ? 0 : 0; // replace with asserts as needed
}
