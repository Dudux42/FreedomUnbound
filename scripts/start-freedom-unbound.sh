#!/bin/sh
# Linux starter for the packaged Freedom Unbound release. Distributed at the
# package root as start-freedom-unbound.sh. Mirrors the Windows launcher
# (host/launcher_entry.cpp and Start-Freedom-Unbound.ps1): package check,
# portable.txt, session logs, then FreedomUniteNative.
#
#   start-freedom-unbound.sh [-SmokeTest|--smoke-test]
#                            [-DataDirectory|--data-directory DIR]
#                            [-LogDirectory|--log-directory DIR]
set -u

script_path="$(readlink -f -- "$0" 2>/dev/null || printf '%s' "$0")"
folder="$(dirname -- "$script_path")"
executable="$folder/FreedomUniteNative"

smoke=0
data_directory=""
log_directory=""
fail() {
    printf 'Freedom Unbound: %s\n' "$1" >&2
    exit 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        -SmokeTest|--smoke-test) smoke=1 ;;
        -DataDirectory|--data-directory|-LogDirectory|--log-directory)
            [ $# -ge 2 ] || fail "Missing value for $1."
            case "$1" in
                -LogDirectory|--log-directory) log_directory="$2" ;;
                *) data_directory="$2" ;;
            esac
            shift ;;
        --data-directory=*) data_directory="${1#*=}" ;;
        --log-directory=*) log_directory="${1#*=}" ;;
        *) fail "Unknown launcher argument: $1" ;;
    esac
    shift
done

if [ ! -f "$executable" ] || [ ! -x "$executable" ]; then
    fail "Extract the complete Freedom Unbound package before starting it. Keep the executable, start script and libraries together."
fi

absolute() {
    case "$1" in
        /*) printf '%s' "$1" ;;
        *) printf '%s' "$PWD/$1" ;;
    esac
}

if [ "$smoke" -eq 1 ] && { [ -z "$data_directory" ] || [ -z "$log_directory" ]; }; then
    fail "SmokeTest requires explicit isolated DataDirectory and LogDirectory paths."
fi

# Portable mode: the same <exe dir>/data that user_data_directory() uses.
log_root=""
if [ -z "$log_directory" ] && [ -f "$folder/portable.txt" ]; then
    log_root="$folder/data/logs"
fi
if [ -n "$log_directory" ]; then
    log_root="$(absolute "$log_directory")"
elif [ -z "$log_root" ]; then
    if [ -n "${XDG_DATA_HOME:-}" ]; then
        log_root="${XDG_DATA_HOME:-}/FreedomUnbound/logs"
    elif [ -n "${HOME:-}" ]; then
        log_root="$HOME/.local/share/FreedomUnbound/logs"
    else
        fail "Could not locate the session log folder."
    fi
fi

# Playtest switches must not leak into this session; the user's environment is otherwise unchanged.
for name in $(env | sed -n 's/^\(MHFU_[A-Za-z0-9_]*\|PSPRECOMP_[A-Za-z0-9_]*\)=.*/\1/p'); do
    unset "$name"
done
MHFU_HOME_SCREEN=1
MHFU_GPU_DECODE=0
PSPRECOMP_NO_INTERPRETER=1
export MHFU_HOME_SCREEN MHFU_GPU_DECODE PSPRECOMP_NO_INTERPRETER
if [ -n "$data_directory" ]; then
    MHFU_DATA_DIR="$(absolute "$data_directory")"
    export MHFU_DATA_DIR
fi

millis="$(date +%N 2>/dev/null | sed 's/^0*//')"
case "$millis" in ''|*[!0-9]*) millis=0 ;; esac
stamp="$(date +%Y%m%d-%H%M%S)-$(printf '%03d' $(( millis / 1000000 )))"
run="$log_root/$stamp-$$"
mkdir -p -- "$run" || fail "Could not create the session log folder: $run"

# Keep only the newest 10 session folders so logs do not pile up.
ls -1d -- "$log_root"/[0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]-[0-9][0-9][0-9][0-9][0-9][0-9]-[0-9][0-9][0-9]-[0-9]* 2>/dev/null |
    sort -r | tail -n +11 | while IFS= read -r old; do
        [ -d "$old" ] && rm -rf -- "$old"
    done

if [ "$smoke" -eq 1 ]; then
    MHFU_INPUT_SCRIPT='60:shot launcher;120:quit'
    MHFU_SCREENSHOT_DIR="$run/captures"
    export MHFU_INPUT_SCRIPT MHFU_SCREENSHOT_DIR
    mkdir -p -- "$MHFU_SCREENSHOT_DIR" || fail "Could not create the smoke test capture folder."
fi

printf 'Freedom Unbound alpha. Logs: %s\n' "$run"
cd -- "$folder" || fail "Could not enter the package folder."
start_time="$(date +%s)"

# Run the game as a child so the exit code and logs can be recorded.
"$executable" > "$run/stdout.log" 2> "$run/stderr.log" < /dev/null &
child=$!
trap 'kill -TERM "$child" 2>/dev/null' TERM INT HUP
wait "$child"
code=$?
while kill -0 "$child" 2>/dev/null; do wait "$child"; code=$?; done
elapsed=$(( $(date +%s) - start_time ))

reason="$(grep '^Runtime stopped:' "$run/stdout.log" 2>/dev/null | tail -n 1 | sed 's/\\/\\\\/g; s/"/\\"/g')"
hash="$(sha256sum -- "$executable" 2>/dev/null | cut -d' ' -f1 | tr 'a-f' 'A-F')"
{
    printf '{\n'
    printf '    "exit_code": %s,\n' "$code"
    printf '    "elapsed_seconds": %s,\n' "$elapsed"
    if [ -n "$reason" ]; then printf '    "reason": "%s",\n' "$reason"; else printf '    "reason": null,\n'; fi
    printf '    "executable_sha256": "%s"\n' "$hash"
    printf '}\n'
} > "$run/session.json"
printf 'Logs saved: %s\n' "$run"
# The runtime reports a normal game-window close as 4; launcher Quit returns 0.
if [ "$code" -ne 0 ] && [ "$code" -ne 4 ]; then
    printf 'Game stopped with exit code %s. Include this session'"'"'s logs in your report.\n' "$code"
    exit 1
fi
exit 0
