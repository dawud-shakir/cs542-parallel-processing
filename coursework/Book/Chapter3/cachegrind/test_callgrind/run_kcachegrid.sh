# Run (on Mac):
open -a XQuartz
xhost +localhost


# Install kcachegrind + Qt XCB deps (Debian/Ubuntu base):
apt-get update
apt-get install -y \
  kcachegrind x11-apps \
  libxkbcommon-x11-0 libxrender1 libx11-xcb1 libglu1-mesa \
  libxcb-xinerama0 libxcb-icccm4 libxcb-image0 libxcb-keysyms1 \
  libxcb-render-util0 libxcb-util1

# Export the right env vars in the container (you can stick these in ~/.bashrc too):
export DISPLAY=host.docker.internal:0
export QT_QPA_PLATFORM=xcb
export QT_X11_NO_MITSHM=1

# 1) Install dbus for X11
apt-get update
apt-get install -y dbus-x11

# 2) Set up a runtime dir (Qt whines if it's missing)
export XDG_RUNTIME_DIR=/tmp/runtime-$(id -u)
mkdir -p "$XDG_RUNTIME_DIR"
chmod 700 "$XDG_RUNTIME_DIR"

# 3) Start a session bus and export its env vars
eval "$(dbus-launch --sh-syntax)"

# 4) (Still good to have these for XQuartz)
export QT_QPA_PLATFORM=xcb
export QT_X11_NO_MITSHM=1
export DISPLAY=host.docker.internal:0

# 5) Test
#xclock

# 6) Run
kcachegrind
