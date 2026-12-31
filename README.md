# CS 542 — Introduction to Parallel Processing

Coursework and examples for [UNM CS 442/542](https://www.cs.unm.edu/programs-and-degrees/courses.html),
covering shared-memory, distributed-memory, and GPU programming.

| Directory | Contents |
| --- | --- |
| [MPI neural network](mpi-neural-network/) | A distributed MNIST classifier in Python and MPI, with [performance plots](mpi-neural-network/project/plots/Results/). |
| [CUDA examples](cuda-examples/) | Examples for GPU memory, streams, matrix multiplication, and least-squares methods. |
| [Coursework](coursework/) | CMake and OpenMP projects, MPI tutorials, and performance exercises. |
| [Programming Massively Parallel Processors examples](pmpp-examples/) | CUDA chapter examples and benchmarks from the [upstream PMPP repository](https://github.com/R100001/Programming-Massively-Parallel-Processors). |

The coursework snapshot includes Git links to several assignments and benchmark
repositories whose remote URLs were absent from the source. To initialize the
configured PMPP benchmark submodule, run:

```sh
git submodule update --init -- pmpp-examples/Performance-Tests-NvBench/PMPP-nvbench
```
