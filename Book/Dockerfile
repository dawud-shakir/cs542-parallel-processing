
# To start Docker container:
# docker build -t valgrind-mpi:ubuntu24 .
# docker run --rm -it -v "$PWD":/work -w /work valgrind-mpi:ubuntu24 bash

# To start GUI applications (e.g., kcachegrind):



# xhost +local:docker


#open -a XQuartz

# docker run --rm -it \
#   -e DISPLAY=$DISPLAY \
#   -v /tmp/.X11-unix:/tmp/.X11-unix \
#   -v "$PWD":/work -w /work valgrind-mpi:ubuntu24 bash
# xhost -local:docker

# Use the official Ubuntu base image
FROM ubuntu:20.04

# Install required packages
RUN apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y \
      build-essential cmake gdb valgrind \
      openmpi-bin libopenmpi-dev \
      kcachegrind libxkbcommon-x11-0 libgl1 xauth x11-apps \
      nano vim \
      dbus-x11 breeze-icon-theme \
      gfortran kmod
      #libgl1-mesa-glx libgl1-mesa-dri

# Remove cached package lists to reduce image size
# and prevent outdated package information.
RUN rm -rf /var/lib/apt/lists/*

# Ensure entrypoint.sh exists in the build context (same directory as Dockerfile)
COPY dockerfile_entrypoint.sh /dockerfile_entrypoint.sh
RUN chmod +x /dockerfile_entrypoint.sh
ENTRYPOINT ["/dockerfile_entrypoint.sh"]


# Set the working directory
WORKDIR /work

