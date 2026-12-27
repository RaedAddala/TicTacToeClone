#!/usr/bin/env bash
# Makes the Linux package and tries it. Runs in a Debian 12 container, like debian-build.sh.
# Usage: .github/debian-package.sh <amd64|arm64|i386|armhf> <name of the system, for example linux-x64>
set -euo pipefail

.github/debian-build.sh "$1" "-DPACKAGE_SYSTEM=$2"
cmake --build "build-$1" --target package

DEBIAN_FRONTEND=noninteractive apt-get -qq install -y --no-install-recommends binutils xvfb xauth xdotool procps \
    qemu-user > /dev/null
.github/check-package.sh "build-$1"/TicTacToe-*.tar.gz "unpacked-$1"
game=$(echo "unpacked-$1"/*/bin/TicTacToe)
if [ "$1" = armhf ]; then
    SDL_VIDEO_DRIVER=dummy .github/start.sh qemu-arm "$game" # emulated: too slow to play
else
    xvfb-run -a -s "-screen 0 1600x1200x24" .github/play.sh "$game"
fi
