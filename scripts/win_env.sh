# Shared settings for the WSL-to-Windows scripts. Source this file.
set -euo pipefail

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
win_user="$(cd /mnt/c && cmd.exe /c 'echo %USERPROFILE%' 2>/dev/null | tr -d '\r')"
win_root="$win_user\\barulheira-build"                 # build area on the Windows disk
root="$(wslpath -u "$win_root")"
vst3="/mnt/c/Program Files/Common Files/VST3/Barulheira"  # where every build is tested
win_vst3='C:\Program Files\Common Files\VST3\Barulheira'
build_tools='C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools'

die() { echo "error: $*" >&2; exit 1; }
