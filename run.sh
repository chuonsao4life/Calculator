#!/usr/bin/env bash
set -euo pipefail

if [ -z "${DISPLAY:-}" ]; then
  echo "Error: DISPLAY is not set. Please run this script inside an X11 desktop session." >&2
  exit 1
fi

cleanup() {
  xhost -local:docker >/dev/null 2>&1 || true
}
trap cleanup EXIT INT TERM

echo "Granting local Docker access to X11 display (${DISPLAY})..."
xhost +local:docker >/dev/null

docker compose up --build --abort-on-container-exit calculator
