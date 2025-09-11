// TimeIt.c
#include <unistd.h>
#include <stdio.h>
#include <time.h>

int main(int argc, char *argv[]) {
    struct timespec tstart, tstop, tresult;

    clock_gettime(CLOCK_MONOTONIC, &tstart);    // start timer
    sleep(10);                                  // sleep
    clock_gettime(CLOCK_MONOTONIC, &tstop);     // stop timer

    // Timer has two values for resolution (seconds and nanoseconds)
    // and to prevent overflows
    tresult.tv_sec = tstop.tv_sec - tstart.tv_sec;
    tresult.tv_nsec = tstop.tv_nsec - tstart.tv_nsec;

    // Print calculated time
    printf("Elapsed time is %f secs\n",
           (double)tresult.tv_sec + (double)tresult.tv_nsec * 1.0e-9);
}
