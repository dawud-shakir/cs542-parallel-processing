// This include is required for tutorial to pass tests
#include "src.hpp"

int tutorial_main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);
    printf("Hello, World! I am process %d of %d.\n", MPI::COMM_WORLD.Get_rank(), MPI::COMM_WORLD.Get_size());
    MPI_Finalize();
    return 0;

}
