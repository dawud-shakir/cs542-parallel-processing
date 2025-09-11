#include <stdlib.h>
#include "malloc2D.h"


int main(int argc, char *argv[])
{
    int jmax = 100;
    int imax = 100;

    double **x = (double **)malloc2d(jmax, imax);

    // 1D access of the continguous 2D array
    double *x1d = x[0];
    for (int i = 0; i < imax*jmax; ++i) {
        x1d[i] = 0.0;
    }

    // 2D access of the contiguous 2D array
    for (int j = 0; j < jmax; ++j) {
        for (int i = 0; i < imax; ++i) {
            x[j][i] = 0.0;
        }
    }

    // Manual 2D index calculation for a 1D array
    for (int j = 0; j < jmax; ++j) {
        for (int i = 0; i < imax; ++i) {
            x1d[i + imax * j] = 0.0;
        }
    }

    /*
    // Needed for a conventional noncontiguous 2D array allocation
    for (int j = 0; j < jmax; ++j) {
         free(x[j]);
    }
    */

    // Free the single block of memory (pointers and data) for the contiguous 2D array
    free(x);

    return 0;
}