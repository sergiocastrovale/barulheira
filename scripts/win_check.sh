#!/usr/bin/env bash
# Checks the plugin that is installed in VST3\Barulheira, from the outside:
#   pluginval   Tracktion's plugin validator at its strictest level
#   REAPER      scans, loads, renders, changes the board, saves, opens the project again and renders
#               again. Both renders are compared with our own code
# REAPER runs with its own temporary settings folder. Your REAPER setup is not read or changed.
source "$(dirname "$0")/win_env.sh"

plugin=Barulheira
bundle="$vst3/$plugin.vst3"
[ -d "$bundle" ] || die "$bundle is not installed. Run scripts/win_build.sh first."
tests="$root/build/tests/BarulheiraTests_artefacts/Release/BarulheiraTests.exe"
pluginval_version=v1.0.4
check="$root/check"
rm -rf "$check"
mkdir -p "$check" "$root/reaper"

run_pluginval() {
    local dir="$root/pluginval-$pluginval_version"
    if [ ! -f "$dir/pluginval.exe" ]; then
        mkdir -p "$dir"
        curl -sfL -o "$dir/pluginval.zip" "https://github.com/Tracktion/pluginval/releases/download/$pluginval_version/pluginval_Windows.zip"
        python3 -I -m zipfile -e "$dir/pluginval.zip" "$dir"
    fi
    (cd "$dir" && timeout 180 ./pluginval.exe --strictness-level 10 --validate "$win_vst3\\$plugin.vst3") > "$check/pluginval.log" 2>&1
}

# Only ever closes the REAPER started here, recognised by its settings folder.
stop_test_reaper() {
    (cd /mnt/c && powershell.exe -NoProfile -Command "Get-CimInstance Win32_Process -Filter \"Name='reaper.exe'\" |
        Where-Object { \$_.CommandLine -like '*barulheira-build\\reaper\\reaper.ini*' } |
        ForEach-Object { Stop-Process -Id \$_.ProcessId -Force }")
}

run_reaper() {
    python3 -I "$repo/scripts/make_test_wav.py" "$check/in.wav"
    local win_check="$win_root\\check" config="$root/reaper"
    # REAPER scans the whole VST3 folder, whatever path it is given. So keep its plugin list
    # between runs and forget only our own entry: that one is scanned again, the rest are not.
    local list="$config/reaper-vstplugins64.ini"
    [ ! -f "$list" ] || sed -i "/^$plugin\.vst3/d" "$list"
    printf '[REAPER]\r\nvstpath64=%s\r\nsplash=0\r\nverchk=0\r\n[audioconfig]\r\nmode=4\r\n' "$win_vst3" > "$config/reaper.ini"
    sed -e "s|@PLUGIN@|$plugin|g" -e "s|@DIR@|${win_check//\\/\/}|g" "$repo/scripts/reaper_check.lua" > "$check/check.lua"
    cp "$repo/scripts/win_capture.ps1" "$check/"
    # Written under another name first, so REAPER never sees a half-finished result.
    (cd "$check" && powershell.exe -NoProfile -ExecutionPolicy Bypass -File win_capture.ps1 -Title "VST3: $plugin" -Out "$win_check\\window.png" > window.tmp || true; mv window.tmp window.txt) &
    local capture=$!
    (cd "$check" && timeout 110 "/mnt/c/Program Files/REAPER (x64)/reaper.exe" -newinst -nosplash -new -cfgfile "$win_root\\reaper\\reaper.ini" "$win_check\\check.lua") || true
    stop_test_reaper
    wait $capture
    cat "$check/reaper.txt" "$check/window.txt"
    grep -q "^done" "$check/reaper.txt"
    grep -q "^$plugin\.vst3" "$list" || die "REAPER did not scan $plugin again"
    (cd "$check" && "$tests" --compare in.wav new.wav amps && "$tests" --compare in.wav reopened.wav feitio,neblina,saudade,espiral,turbina,amps,enxame,dezena,pelo,bruto,ferrugem,fado,quimera,crista,abismo,aperto pelo_on=1 pelo_sustain=80 fado_on=1 crista_on=1 crista_clipping=1 saudade_on=1 neblina_on=1 neblina_mod=0)
}

run_pluginval & validator=$!
run_reaper > "$check/reaper.log" 2>&1 & daw=$!

status=0
wait $validator && echo "PASS  pluginval strictness 10" || { status=1; echo "FAIL  pluginval"; tail -40 "$check/pluginval.log"; }
wait $daw && echo "PASS  REAPER scan, load, render, reopen" || { status=1; echo "FAIL  REAPER"; }
tr -d '\r' < "$check/reaper.log"
exit $status
