#!/usr/bin/env bash
# Usage: .github/check-package.sh <package.zip> <empty folder>
set -euo pipefail

package=$(realpath "$1")
mkdir -p "$2"
cmake -E chdir "$2" cmake -E tar xf "$package"
root=$(echo "$2"/*)
game=$root/bin/TicTacToe
system='libc\.so\.6|libm\.so\.6|ld-linux-x86-64\.so\.2'
if [ -f "$game.exe" ]; then
    game=$game.exe
    system='(kernel32|user32|gdi32|winmm|imm32|ole32|oleaut32|version|advapi32|setupapi|shell32|msvcrt|ucrtbase|api-ms-win-crt-[a-z0-9-]+)\.dll'
fi

for file in "$game" "$root"/share/doc/TicTacToe/README.md \
    "$root"/share/licenses/TicTacToe/{LICENSE,Oxanium-OFL.txt,SDL3.txt,FreeType-FTL.txt}; do
    [ -s "$file" ] || { echo "Missing from the package: $file" >&2; exit 1; }
done

libraries=$(objdump -p "$game" | awk '/DLL Name:|NEEDED/ {print $NF}' | tr -d '\r')
[ -n "$libraries" ] || { echo "Could not read the libraries of $game" >&2; exit 1; }
if echo "$libraries" | grep -vixE "$system"; then
    echo "The game needs the libraries above, which are not part of the system." >&2
    exit 1
fi
echo "$1 is complete and needs only: $(echo "$libraries" | paste -sd " " -)"
