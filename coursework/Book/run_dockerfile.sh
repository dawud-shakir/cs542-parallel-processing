#!/bin/bash
# Run (on Mac):
# sh ./run_dockerfile.sh 
#         or
# sh ./run_dockerfile.sh <path-to-work-dir>


open -a "Docker"
open -a XQuartz
xhost +localhost

docker build -t valgrind-mpi:ubuntu24 .




if [ -n "$1" ]; then
  # If an argument is given
  echo "Starting Dockerfile in directory: $1"
  # Run command with argument
  docker run --rm -it --privileged \
  -v "$1":/work \
  -w /work \
  valgrind-mpi:ubuntu24 bash
else
  # If no argument is given
  echo "No argument provided. Starting Dockerfile in current directory."
  # Run default command
  docker run --rm -it --privileged -v "$PWD":/work -w /work valgrind-mpi:ubuntu24 bash
fi

