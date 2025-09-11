/*
    Valgrind test for C programs.

    Use Docker for MacOS without valgrind support. 
    
    Run from command line:
        docker run --rm -it -v "$PWD":/work -w /work valgrind-mpi:24.04 bash
    Then compile and run:
        gcc -g -o test test.c
        valgrind --leak-check=full ./test 2
*/

#include <stdlib.h>

int main(int argc, char *argv[]) {
    int ipos, ival; // ipos is not given a value

    /* ==valgrind== Address 0x4a74068 is 0 bytes after a block of size 40 alloc'd */
    /* ==valgrind== 40 bytes in 1 blocks are definitely lost in loss record 1 of 1 */
    int *iarray = (int *) malloc(10*sizeof(int));
    
    if (argc == 2) 
        /* ==valgrind== Conditional jump or move depends on uninitialised value(s) */
        ival = atoi(argv[1]);

    // Load uninitialized memory from ipos into iarray
    for (int i = 0; i <= 10; i++) {
        /* ==valgrind== Invalid write of size 4 */
        iarray[i] = ipos;   
    }

    for (int i = 0; i < 10; i++) {
        if (ival == iarray[i]) {
            // Flag uninitialized memory
            ipos = i; 
        }
    }

    // Forgot to free iarray memory (40 bytes lost)
}