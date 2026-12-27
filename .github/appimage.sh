#!/usr/bin/env bash
# Turns a Linux package into an AppImage next to it. Usage: .github/appimage.sh <package.tar.gz>
set -euo pipefail

arch=$(uname -m)
tool=https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-$arch.AppImage
runtime=https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-$arch
case $arch in
    x86_64)
        tool_hash=ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0
        runtime_hash=2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d
        ;;
    aarch64)
        tool_hash=f0837e7448a0c1e4e650a93bb3e85802546e60654ef287576f46c71c126a9158
        runtime_hash=00cbdfcf917cc6c0ff6d3347d59e0ca1f7f45a6df1a428a0d6d8a78664d87444
        ;;
esac

work=$(mktemp -d)
curl -fsSL --retry 3 -o "$work/tool" "$tool" -o "$work/runtime" "$runtime"
sha256sum --check --quiet <<< "$tool_hash  $work/tool"$'\n'"$runtime_hash  $work/runtime"
chmod +x "$work/tool"

mkdir -p "$work/app/usr"
tar xf "$1" -C "$work/app/usr" --strip-components=1
ln -s usr/bin/TicTacToe "$work/app/AppRun"
cp "$work"/app/usr/share/applications/*.desktop "$work"/app/usr/share/icons/hicolor/256x256/apps/*.png "$work/app/"
ARCH=$arch "$work/tool" --appimage-extract-and-run --no-appstream --runtime-file "$work/runtime" \
    "$work/app" "${1%.tar.gz}.AppImage"
