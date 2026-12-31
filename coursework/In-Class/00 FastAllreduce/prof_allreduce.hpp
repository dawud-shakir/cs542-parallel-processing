#ifndef PROFS_ALLREDUCE
#define PROFS_ALLREDUCE

#include "allreduce_class.hpp"
#include <rccl/rccl.h>

class ProfsAllreduce : public Allreduce{
  public:

    // Initialize resources or state for allreduce
    ProfsAllreduce(const void *_sendbuf, void *_recvbuf, int _count, MPI_Datatype _datatype, 
            MPI_Op _op, MPI_Comm _comm) : 
            Allreduce(_sendbuf, _recvbuf, _count, _datatype, _op, _comm){

        MPI_Type_size(datatype, &type_size);

        hipSetDevice(0);
        hipMalloc((void**)&sendbuf_d, count*type_size);
        hipMalloc((void**)&recvbuf_d, count*type_size);
    }

    // Start the allreduce operation
    void start()
    {
        hipMemcpy(sendbuf_d, sendbuf, count*type_size, hipMemcpyHostToDevice);
	    MPI_Allreduce(sendbuf_d, recvbuf_d, count, datatype, op, MPI_COMM_WORLD);
        hipMemcpy(recvbuf, recvbuf_d, count*type_size, hipMemcpyDeviceToHost);
    }

    // Wait for the allreduce operation to complete
    void wait()
    {
    }

    ~ProfsAllreduce()

    {
        hipFree(sendbuf_d);
        hipFree(recvbuf_d);
    }

  private:
    float* sendbuf_d;
    float* recvbuf_d;
    int type_size;

};

#endif