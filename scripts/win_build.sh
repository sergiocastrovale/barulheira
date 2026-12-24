#!/usr/bin/env bash
# Builds on Windows from WSL, runs the tests there and installs into VST3\Barulheira.
# --no-install stops after the tests.
source "$(dirname "$0")/win_env.sh"

[ -w "$vst3" ] || die "$win_vst3 is missing or read-only. Run scripts/win_unlock.sh once."

mkdir -p "$root/src"
rsync -a --delete --exclude .git --exclude 'build*' "$repo/" "$root/src/"

cat > "$root/build.bat" <<BAT
@echo off
call "$build_tools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "PATH=$build_tools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;$build_tools\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja;%PATH%"
cd /d "$win_root"
if not exist build\build.ninja cmake -S src -B build -G Ninja -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build --parallel 20 || exit /b 1
ctest --test-dir build -j 12 -V > tests.log || (type tests.log & exit /b 1)
BAT
sed -i 's/$/\r/' "$root/build.bat"
(cd "$root" && cmd.exe /c build.bat)

[ "${1:-}" != --no-install ] || exit 0

name=Barulheira.vst3
bundle="$root/build/Barulheira_artefacts/Release/VST3/$name"
# Windows refuses to overwrite a plugin that a DAW has loaded.
rsync -r --delete --inplace "$bundle" "$vst3/" || die "cannot replace $name. Close your DAW and run this again."
cmp "$bundle/Contents/x86_64-win/$name" "$vst3/$name/Contents/x86_64-win/$name" || die "$name was not copied correctly"
echo "installed: $win_vst3\\$name"
echo "app:       $win_root\\build\\Barulheira_artefacts\\Release\\Standalone\\Barulheira.exe"
