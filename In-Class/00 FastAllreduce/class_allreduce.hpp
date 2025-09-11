#ifndef CLASS_ALLREDUCE
#define CLASS_ALLREDUCE

#include "allreduce_class.hpp"
#include <cstring> 

class ClassAllreduce : public Allreduce{
  public:

    // Initialize resources or state for allreduce
    ClassAllreduce(const float *_sendbuf, float *_recvbuf, int _count, MPI_Datatype _datatype,
            MPI_Op _op, MPI_Comm _comm) :
            Allreduce(_sendbuf, _recvbuf, _count, _datatype, _op, _comm){

    }

    // Start the allreduce operation
    void start()
    {
        MPI_Allreduce(sendbuf, recvbuf, count, datatype, op, MPI_COMM_WORLD);
    }

    // Wait for the allreduce operation to complete
    void wait()
    {

    }

    ~ClassAllreduce()
    {

    }

  private:

};

#endif