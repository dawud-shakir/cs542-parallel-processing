#ifndef ALLREDUCE_CLASS
#define ALLREDUCE_CLASS

#include "mpi.h"

class Allreduce {
  public:

    // Initialize resources or state for allreduce
    Allreduce(const void *_sendbuf, void *_recvbuf, int _count, MPI_Datatype _datatype,
            MPI_Op _op, MPI_Comm _comm) {
        // Store sendbuf and recvbuf
        sendbuf = _sendbuf;
        recvbuf = _recvbuf;
        count = _count;
        datatype = _datatype;
        op = _op;
        comm = _comm;
    }

    // Start the allreduce operation
    virtual void start()
    {
    }

    // Wait for the allreduce operation to complete
    virtual void wait()
    {
    }

    double time_iters(int n_iters)
    {
        double t0, tfinal;
        MPI_Barrier(MPI_COMM_WORLD);
        t0 = MPI_Wtime();
        for (int i = 0; i < n_iters; i++)
        {
            start();
            wait();
        }
        tfinal = (MPI_Wtime() - t0) / n_iters;
        MPI_Allreduce(&tfinal, &t0, 1, MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
        return t0;
    }

    int estimate_iters()
    {
        double time;
        int n_iters = 100;

        time = time_iters(1);
        if (time > 0.1)
            return 1;

        if (time > 0.01) n_iters = 10;
        time = time_iters(n_iters);
        n_iters = 0.1 / time;
        if (n_iters < 1) n_iters = 1;

        return n_iters;
    }

    double time_it()
    {
        double time;
        int n_iters;

        // Warm-Up
        time = time_iters(1);

        // Estimate Iteration Count
        n_iters = estimate_iters();

        // Time Iterations
        time = time_iters(n_iters);

        return time;
    }

    ~Allreduce()
    {
    }

  protected:
    const void* sendbuf;
    void* recvbuf;
    int count;
    MPI_Datatype datatype;
    MPI_Op op;
    MPI_Comm comm;
};

#endif