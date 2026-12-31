#include "allreduce_class.hpp"
#include <stdio.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    // Your code to use the Allreduce class goes here

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    printf("Hello from rank %d out of %d processes\n", rank, size);


    MPI_Finalize();
    return 0;
}