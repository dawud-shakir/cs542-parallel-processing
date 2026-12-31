# Dockerfile to create an environment with Valgrind and MPI on Ubuntu 20.04

# To run this Dockerfile:
# docker build -t valgrind-mpi:ubuntu24 .
# docker run --rm -it -v "$PWD":/work -w /work valgrind-mpi:ubuntu24 bash

# To use KCachegrind with XQuartz on macOS, run:
# On macOS, start XQuartz and allow connections from network clients:
# open -a XQuartz
# xhost + localhost
# Then run the Docker container with X11 forwarding:
# docker run --rm -it \
#   -e DISPLAY=host.docker.internal:0 \
#   -v /tmp/.X11-unix:/tmp/.X11-unix \
#   -v "$PWD":/work -w /work valgrind-mpi:ubuntu24 bash

# Use the official Ubuntu base image
FROM ubuntu:20.04

# Install required packages
RUN apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y \
      build-essential cmake gdb valgrind \
      openmpi-bin libopenmpi-dev \
      kcachegrind libxkbcommon-x11-0 libgl1 xauth x11-apps \
      dbus \
      nano vim

      

# Remove cached package lists to reduce image size
# and prevent outdated package information.
RUN rm -rf /var/lib/apt/lists/*

# Set the working directory
WORKDIR /work
