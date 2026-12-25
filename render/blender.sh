#!/usr/bin/env bash
# Renders a pedal, an amp or a cabinet in a background Blender: blender.sh NAME OUTPUT_DIR [more arguments]
# Set BLENDER to choose another installation.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
native() { case "$BLENDER" in *.exe) wslpath -w "$1" ;; *) echo "$1" ;; esac; }
BLENDER="${BLENDER:-$(command -v blender || ls -d "/mnt/c/Program Files/Blender Foundation/"*/blender.exe | tail -1)}"
name="$1" out="$2"; shift 2
mkdir -p "$out"
for kind in pedals amps cabs; do
    if [ -f "$here/$kind/$name.json" ]; then spec="$here/$kind/$name.json"; break; fi
done
script=amp.py
# The pedals of our own look come from scene.py, those that look like a real one from amp.py.
[ "$kind" != pedals ] || grep -q '"shape"' "$spec" || script=scene.py
"$BLENDER" -b --factory-startup --python-exit-code 1 -P "$(native "$here/$script")" -- \
    --pedal "$(native "$spec")" --out "$(native "$(realpath "$out")")" "$@"
