#!/bin/bash
# Clean old build directory
rm -rf build/

# Clean configure (tell CMake which mpicc to use)
cmake -S . -B build \
  -DMPI_C_COMPILER=$(which mpicc) \
  -DMPIEXEC_EXECUTABLE=$(which srun) \
  -DMPIEXEC_NUMPROC_FLAG=-n \
  # -DMPIEXEC_PREFLAGS="--quiet"    # (optional) quiet Slurm chatter
# If needed: export SLURM_ACCOUNT=<YOUR_ACCOUNT>

# Build
cmake --build build -j

# Run tests (CTest will use srun)
(cd build && ctest --output-on-failure)
# (cd build && ctest -V)
