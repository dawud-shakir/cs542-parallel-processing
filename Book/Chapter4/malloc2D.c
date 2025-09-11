// malloc2d.c

#include <stdlib.h>
#include "malloc2D.h"

double **malloc2d(int jmax, int imax)
{
    /*
        // Allocate a 2D array. The pointer array is not contiguous.

    double **x = (double **)malloc(jmax * sizeof(double *));

    for (int j = 0; j < jmax; ++j) {
        x[j] = (double *)malloc(imax * sizeof(double));
    }
    */

    // Allocate a block of memory for the row pointers and the 2D array (the data)
    double **x = (double **)malloc(jmax*sizeof(double *) + jmax*imax*sizeof(double));

    // Assign the start of the memory block for (the data) the 2D array after the row pointers
    x[0] = (double *)x + jmax;

    // Assign the memory location to the data block for each row pointer
    for (int j = 1; j < jmax; ++j) {
        x[j] = x[j-1] + imax;
    }

    return (x);
}