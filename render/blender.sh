#!/usr/bin/env bash
# Runs render/scene.py in a background Blender. Extra arguments are passed on.
# Set BLENDER to choose another installation.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
native() { case "$BLENDER" in *.exe) wslpath -w "$1" ;; *) echo "$1" ;; esac; }
BLENDER="${BLENDER:-$(command -v blender || ls -d "/mnt/c/Program Files/Blender Foundation/"*/blender.exe | tail -1)}"
pedal="$1" out="$2"; shift 2
mkdir -p "$out"
"$BLENDER" -b --factory-startup --python-exit-code 1 -P "$(native "$here/scene.py")" -- \
    --pedal "$(native "$here/pedals/$pedal.json")" --out "$(native "$(realpath "$out")")" "$@"
