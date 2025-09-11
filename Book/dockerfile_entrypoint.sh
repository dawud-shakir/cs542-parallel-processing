#!/bin/bash

# This is the entrypoint script for the Docker container to set up X11 forwarding
# and D-Bus for GUI applications like kcachegrind.

# It should be set as the ENTRYPOINT in the Dockerfile.


# Export the right env vars in the container (you can stick these in ~/.bashrc too):
export DISPLAY=host.docker.internal:0
export QT_QPA_PLATFORM=xcb
export QT_X11_NO_MITSHM=1

# Set up a runtime dir (Qt whines if it's missing)
export XDG_RUNTIME_DIR=/tmp/runtime-$(id -u)
mkdir -p "$XDG_RUNTIME_DIR"
chmod 700 "$XDG_RUNTIME_DIR"

# Start a session bus and export its env vars
eval "$(dbus-launch --sh-syntax)"

# (Good to have these for XQuartz)
export QT_QPA_PLATFORM=xcb
export QT_X11_NO_MITSHM=1
export DISPLAY=host.docker.internal:0

echo "Loaded script entrypoint script (dockerfile_entrypoint.sh)."
exec "$@"