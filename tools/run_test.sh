#!/bin/bash
# tools/run_test.sh <name> <seconds> <shot every> "<clicks>" "<keys>" "<window actions>"   (Git Bash)
# Runs the game (game/ with the DLL just built) on a hidden desktop, contained, muted and below normal priority, so
# several runs can go in parallel. Clicks and keys: see wrapper/src/present.c and input.c; window actions: see
# tools/deskrun.c. The game's own frames go to scratch/run/<name>/shots, its log is scratch/run/<name>/ddraw_log.txt,
# captures of its windows and the list of them go to scratch/shots/<name>.
# INI="[Debug]\nCheatsOn=1\n": lines added to the settings. KEEP=1: keep settings and scores of the last run.
# SET="mode=window": changes one of our own settings.
# SHOTS=<ms>: how often the game's frames are saved (default: 1000 x <shot every>).
cd "$(dirname "$0")/.." || exit 1
root="$(pwd -W)"; root="${root//\//\\}"; run="scratch/run/$1"; wrun="scratch\\run\\$1"; out="scratch/shots/$1"
b=wrapper/build
if [ "$KEEP" != 1 ]; then
    # ScenesIT is a junction to the game folder: take the link away before deleting anything
    [ -e "$run/ScenesIT" ] && cmd //c rmdir "$wrun\\ScenesIT"
    [ -e "$run/ScenesIT" ] && { echo "$run/ScenesIT is still there"; exit 1; }
    rm -rf "$run"
fi
mkdir -p "$run/temp" "$out"; rm -rf "${out:?}"/* "$run/shots"
cp game/{SPAGIT.exe,Mss32.dll,Smackw32.dll} $b/ddraw/Release/ddraw.dll "$run/"
[ -e "$run/ScenesIT" ] || cmd //c mklink //J "$wrun\\ScenesIT" "game\\ScenesIT" >/dev/null
[ "$KEEP" = 1 ] || { cp wrapper/ReLeone2Revived.ini "$run/"; printf "$INI" >> "$run/ReLeone2Revived.ini"; }
[ -n "$SET" ] && sed -i "s/^${SET%%=*}=.*/$SET/" "$run/ReLeone2Revived.ini"
export TEMP="$root\\$wrun\\temp" DESKRUN_ACTIONS="$6"; export TMP="$TEMP"
export DESKRUN_MEDIUM=1   # DirectInput does not start at low integrity (nor from a folder labelled low)
export LK2_LOG_LEVEL=${LOG:-2} LK2_MUTE=1 LK2_TEST_INPUT=1 LK2_SHOTS="${SHOTS:-$(($3 * 1000))}" LK2_TEST_CLICKS="$4" LK2_TEST_KEYS="$5"
powershell -NoProfile -Command '(Get-Process -Id $PID).PriorityClass="BelowNormal"; & "wrapper\build\tools\Release\deskrun.exe" '"$2 $3 '$root\\scratch\\shots\\$1' '$root\\$wrun\\SPAGIT.exe'" > "$out/log.txt" 2>&1
grep 'exited\|still running' "$out/log.txt"
