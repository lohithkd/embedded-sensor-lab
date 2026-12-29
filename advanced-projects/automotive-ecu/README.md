# Automotive ECU safety supervisor

**Status: educational starter prototype; hardware and build not verified. AI-assisted original example.**

Portable C11 state-machine prototype for simulated CAN telemetry. No physical CAN driver or vehicle validation.

## Build and run

```sh
cc -std=c11 -Wall -Wextra -Werror main.c -lm -o demo
./demo
```

Assertions describe expected behavior; no execution results are claimed.

## Architecture

Input samples -> processing/policy -> output decision -> assertion checks.

## Further work

Extend with CAN receive queue, periodic FreeRTOS task, watchdog and latched fault recovery. Thresholds are illustrative, not automotive safety requirements.
