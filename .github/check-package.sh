#!/usr/bin/env bash
# Usage: .github/check-package.sh <package> <empty folder>
set -euo pipefail

package=$(realpath "$1")
mkdir -p "$2"
case $package in
    *.zip)
        cmake -E chdir "$2" cmake -E tar xf "$package"
        documents=$(echo "$2"/*)
        licenses=$documents/licenses
        game=$documents/TicTacToe.exe
        libraries=$(PATH="$PATH:/c/Program Files/LLVM/bin" llvm-objdump -p "$game" | awk '/DLL Name:/ {print $NF}' | tr -d '\r')
        system='(kernel32|user32|gdi32|winmm|imm32|ole32|oleaut32|version|advapi32|setupapi|shell32|msvcrt|ucrtbase|api-ms-win-crt-[a-z0-9-]+)\.dll'
        ;;
    *.tar.gz)
        cmake -E chdir "$2" cmake -E tar xf "$package"
        root=$(echo "$2"/*)
        documents=$root/share/doc/TicTacToe
        licenses=$root/share/licenses/TicTacToe
        game=$root/bin/TicTacToe
        libraries=$(readelf -d "$game" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p')
        system='lib[cm]\.so\.6|ld-linux[a-z0-9-]*\.so\.[0-9]'
        ;;
    *.dmg)
        hdiutil attach -nobrowse -readonly -mountpoint "$2/mount" "$package"
        cp -R "$2/mount/TicTacToe.app" "$2/"
        hdiutil detach "$2/mount"
        documents=$2/TicTacToe.app/Contents/Resources
        licenses=$documents/licenses
        game=$2/TicTacToe.app/Contents/MacOS/TicTacToe
        codesign --verify --deep --strict "$2/TicTacToe.app"
        lipo "$game" -verify_arch arm64 x86_64
        libraries=$(otool -L "$game" | awk '/^\t/ {print $1}' | sort -u)
        system='/(usr/lib|System/Library)/.*'
        ;;
esac

for file in "$game" "$documents/README.md" "$licenses"/{LICENSE,Oxanium-OFL.txt,SDL3.txt,FreeType-FTL.txt}; do
    [ -s "$file" ] || { echo "Missing from the package: $file" >&2; exit 1; }
done

[ -n "$libraries" ] || { echo "Could not read the libraries of $game" >&2; exit 1; }
if echo "$libraries" | grep -vixE "$system"; then
    echo "The game needs the libraries above, which are not part of the system." >&2
    exit 1
fi
echo "$1 is complete and needs only: $(echo "$libraries" | paste -sd " " -)"
