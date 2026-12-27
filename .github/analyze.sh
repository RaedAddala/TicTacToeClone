#!/usr/bin/env bash
# Usage: .github/analyze.sh <configured build folder>
set -euo pipefail

deps=$1/_deps
mapfile -t files < <(find src -name '*.c')

printf '%s\n' "${files[@]}" | xargs -P 4 -n 3 clang-tidy -p "$1" --quiet
echo "clang-tidy found nothing."

# Without optimisation: the compiler then removes less code before it is analysed.
printf '%s\n' "${files[@]}" | xargs -P 4 -I{} gcc -std=c11 -O0 -Wall -Wextra -fanalyzer -Werror -Isrc \
    '-DAPP_ID=""' '-DAPP_VERSION=""' \
    -isystem "$deps/sdl3-src/include" -isystem "$deps/sdl3_ttf-src/include" -c {} -o /dev/null
echo "GCC's analyzer found nothing."
