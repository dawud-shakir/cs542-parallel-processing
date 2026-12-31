#include <stdio.h>
#include <stdlib.h>

#define N 1000000

int main() {
    double *a = (double*)malloc(N * sizeof(double));
    double *b = (double*)malloc(N * sizeof(double));
    double *c = (double*)malloc(N * sizeof(double));

    // initialize
    for (int i = 0; i < N; i++) {
        a[i] = i * 0.5;
        b[i] = i * 2.0;
    }

    // vectorizable loop
    for (int i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }

    printf("c[12345] = %f\n", c[12345]);

    free(a);
    free(b);
    free(c);
    return 0;
}