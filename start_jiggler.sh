#!/bin/bash
# start_jiggler.sh
# Starts the mouse jiggler daemon and records its PID.

JUGGLER_BIN="/usr/local/bin/mouse_jiggler_daemon"   # <-- adjust path if different
PID_FILE="/tmp/mouse_jiggler.pid"
LOG_FILE="/tmp/mouse_jiggler.log"

# Check if already running
if [ -f "$PID_FILE" ] && ps -p "$(cat "$PID_FILE")" > /dev/null 2>&1; then
  echo "Mouse jiggler already running with PID $(cat "$PID_FILE")."
  exit 0
fi

# Start in background
nohup "$JIGGLER_BIN" > "$LOG_FILE" 2>&1 &

# Save PID
echo $! > "$PID_FILE"
echo "Mouse jiggler started with PID $! (log: $LOG_FILE)
