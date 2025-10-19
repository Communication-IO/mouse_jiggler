#!/bin/bash

# stop_jiggler.sh
# Stops the running mouse jiggler daemon gracefully.

PID_FILE="/tmp/mouse_juggler.pid"

if [ ! -f "$PID_FILE" ]; then
  echo "No PID file found. Mouse jiggler not running?"
  exit 0
fi

PID=$(cat "$PID_FILE")

if ps -p "$PID" > /dev/null 2>&1; then
  echo "Stopping mouse jiggler (PID $PID)..."
  kill "$PID"
  sleep 1
  if ps -p "$PID" > /dev/null 2>&1; then
    echo "Process still alive, forcing termination..."
    kill -9 "$PID"
  fi
  echo "Stopped."
else
  echo "No process found with PID $PID."
fi

rm -f "$PID_FILE"
