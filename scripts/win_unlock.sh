#!/usr/bin/env bash
# One-time setup: creates VST3\Barulheira and lets the current user write to that folder only.
# Windows shows one administrator prompt.
source "$(dirname "$0")/win_env.sh"

account="$(cd /mnt/c && whoami.exe | tr -d '\r')"
(cd /mnt/c && powershell.exe -NoProfile -Command "
  \$c = 'mkdir \"$win_vst3\" 2>nul & icacls \"$win_vst3\" /grant \"${account}:(OI)(CI)M\"'
  Start-Process cmd.exe -Verb RunAs -Wait -WindowStyle Hidden -ArgumentList '/c', \$c")

touch "$vst3/.write-test" 2>/dev/null && rm "$vst3/.write-test" || die "still not writable. Was the prompt accepted?"
echo "unlocked: $win_vst3"
