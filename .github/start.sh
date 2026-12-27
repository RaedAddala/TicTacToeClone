#!/usr/bin/env bash
# Starts the game and checks that it stays open. Usage: .github/start.sh <command that starts the game>
set -euo pipefail

"$@" &
game=$!
sleep 5
kill "$game" 2>/dev/null || { echo "The game stopped on its own." >&2; exit 1; }
echo "The game started and stayed open."
