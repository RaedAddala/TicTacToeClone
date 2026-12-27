#!/usr/bin/env bash
# Builds in Debian 12, whose older C library lets the game run on more systems.
# Usage: docker run --rm -v "$PWD:/game" -w /game debian:12 .github/debian-build.sh <amd64|arm64|i386|armhf> [cmake options]
set -euo pipefail
export DEBIAN_FRONTEND=noninteractive

arch=$1
shift
case $arch in
    amd64) target=x86_64-linux-gnu processor=x86_64 ;;
    arm64) target=aarch64-linux-gnu processor=aarch64 ;;
    i386) target=i686-linux-gnu processor=i686 ;;
    armhf) target=arm-linux-gnueabihf processor=armv7l ;;
    *) echo "Unknown architecture: $arch" >&2; exit 1 ;;
esac

echo 'deb http://deb.debian.org/debian bookworm-backports main' > /etc/apt/sources.list.d/backports.list
dpkg --add-architecture "$arch"
apt-get -qq update
compiler=gcc
[ "$arch" = "$(dpkg --print-architecture)" ] || compiler=gcc-${target/_/-}
libraries=$(printf "%s:$arch " libc6-dev libx11-dev libxext-dev libxcursor-dev libxi-dev libxrandr-dev libxfixes-dev \
    libxss-dev libgl1-mesa-dev libegl1-mesa-dev libwayland-dev libxkbcommon-dev \
    libasound2-dev libpulse-dev libpipewire-0.3-dev)
# shellcheck disable=SC2086
apt-get -qq install -y --no-install-recommends "$compiler" ninja-build git ca-certificates pkg-config \
    libwayland-bin $libraries > /dev/null
apt-get -qq install -y --no-install-recommends -t bookworm-backports cmake > /dev/null

export PKG_CONFIG_LIBDIR=/usr/lib/${target/i686/i386}/pkgconfig:/usr/share/pkgconfig
cmake --preset default -G Ninja -B "build-$arch" -DCMAKE_SYSTEM_NAME=Linux "-DCMAKE_SYSTEM_PROCESSOR=$processor" \
    "-DCMAKE_C_COMPILER=$target-gcc" "$@"
cmake --build "build-$arch"
