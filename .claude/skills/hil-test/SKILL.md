---
name: hil-test
description: Run the hardware-in-the-loop gate for a spec - flash the EVK, capture its RTT output and check it against specs/<spec>.hil.json. Use to verify a spec on real hardware, and before calling any spec done.
---

# HIL gate

`./scripts/hil_test.sh -s specs/SPEC-NNN-<slug>.hil.json -b`

- `-b` incremental build first; `-n` no flash, test what is on the board; `-r <capture.txt>`
  re-check a saved capture with no hardware.
- Needs the SEGGER J-Link software and a J-Link/J-Trace that is on the EVK (the same J-Trace
  is also used for the STM32 board, so check first).
- Flow: (build) -> flash -> record RTT for `capture_s` seconds -> evaluate every check.
- Exit code: **0 PASS**, **1 FAIL**, **2 setup error** (no probe, flash failed, bad check file).
- Files: `build/hil/<spec>.rtt.txt` (raw capture), `build/hil/<spec>.report.txt` (result).

On FAIL, quote the relevant lines of the capture in your report.

## Writing checks (specs/<spec>.hil.json)

Start from `specs/_TEMPLATE.hil.json`.

| type | passes when |
|------|-------------|
| `contains` | at least one RTT line matches `pattern` |
| `absent` | no line matches (faults, asserts) |
| `count` | number of matching lines in `[min, max]` |
| `period` | consecutive samples (`n`, `n+1`) are `expected_ms +- tolerance_ms` apart; regex needs named groups `n` and `t` |
| `max` | every captured value (named group `v`) is `<= max` |

Patterns are matched per line; named groups are written `(?<n>...)`. Escape backslashes in
JSON (`\\d`).

## Rules

- Never edit a `.hil.json` to make a failing check pass unless the spec itself changed.
- Exit 2 is not a firmware bug: report it and stop.
- RTT drops data while no host reads (e.g. right after reset). A missing banner line can be
  such a drop: rerun once before treating it as a real failure.
