#!/usr/bin/env bash
# Usage: xvfb-run -a -s "-screen 0 1600x1200x24" .github/play.sh <path to TicTacToe>
set -euo pipefail

timeout 90 "$1" &
game=$!
window=$(timeout 30 xdotool search --sync --onlyvisible --name '^TicTacToe$' | head -n 1)

click() {
    xdotool mousemove --window "$window" "$1" "$2" sleep 0.1 mousedown 1 sleep 0.05 mouseup 1 sleep 0.3
}
press() {
    for key in "$@"; do xdotool key "$key" sleep 0.15; done
}
cpu() {
    awk '{print $14 + $15}' "/proc/$(pgrep -P "$game")/stat" # in hundredths of a second
}
asleep() {
    local before used
    before=$(cpu)
    sleep 3
    used=$(($(cpu) - before))
    [ "$used" -le 15 ] || { echo "The game used $used/100 s of processor time in 3 s while idle: $1" >&2; exit 1; }
}
running() {
    kill -0 "$game" 2>/dev/null || { echo "The game stopped before: $1" >&2; wait "$game"; exit 1; }
}

sleep 1
asleep "on the menu"
click 360 505 # First move: from alternate to X
click 360 557 # Animations: off, then on
click 360 557
click 360 413 # Two players

# X wins on the top row
click 173 269; click 173 456; click 360 269; click 360 456; click 547 269
sleep 0.6
click 360 456

# A draw, with the keyboard
press r Up Left Up space Right space Right space Down Left space Left space Down space Up Right Right space \
    Down space Left space
sleep 0.6
asleep "after a round"
press Return

xdotool windowsize "$window" 1280 720
sleep 0.5
click 665 157; click 868 360
click 346 656 # Play again
xdotool windowsize "$window" 720 840
sleep 0.5

running "going back to the menu" # Escape on the menu would have quit
press Escape
press Return Escape # Continue, then the menu again
running "quitting from the menu"
click 204 678 # Quit, lower now that the menu has a Continue button
wait "$game"
echo "The game was played and closed normally."
