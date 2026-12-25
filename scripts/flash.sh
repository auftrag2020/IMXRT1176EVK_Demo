#!/usr/bin/env bash
# Write the firmware to the EVK's QSPI flash, then reset and run.
# Usage: ./scripts/flash.sh [-p debug|release] [-t jlink|pyocd]
#   jlink  SEGGER J-Link/J-Trace on the board's debug header (needs the J-Link software)
#   pyocd  the board's own USB debugger (needs pyOCD)
# Without -t it takes whichever tool is installed, J-Link first.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
preset=debug tool=''
while getopts "p:t:h" o; do
    case $o in
        p) preset=$OPTARG ;; t) tool=$OPTARG ;;
        *) sed -n '2,6s/^# \{0,1\}//p' "$0"; [[ $o == h ]] && exit 0; exit 1 ;;
    esac
done
source "$root/scripts/env.sh"
hex="$root/build/$preset/imxrt1176_blinky.hex"
[[ -f $hex ]] || { echo "No firmware at $hex. Run ./scripts/build.sh first." >&2; exit 1; }
if [[ -z $tool ]]; then
    if command -v JLinkExe >/dev/null; then tool=jlink
    elif command -v pyocd >/dev/null; then tool=pyocd
    else echo "No flash tool found: install the SEGGER J-Link software or pyOCD (see README)." >&2; exit 1; fi
fi
case $tool in
    jlink)
        cmds="$(mktemp --suffix=.jlink)"
        trap 'rm -f "$cmds"' EXIT
        printf '%s\n' r h "loadfile \"$hex\"" r g qc > "$cmds"
        JLinkExe -NoGui 1 -ExitOnError 1 -AutoConnect 1 -Device MIMXRT1176xxxA_M7 -If SWD -Speed 4000 -CommandFile "$cmds" ;;
    pyocd) pyocd flash -t mimxrt1170_cm7 "$hex" ;;
    *) echo "Unknown tool '$tool' (jlink or pyocd)." >&2; exit 1 ;;
esac
