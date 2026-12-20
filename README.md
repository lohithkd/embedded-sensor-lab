# Embedded sensor lab

How much energy should a meter count when readings disappear for six seconds? Should a robot report a clear path after one good echo? These two C++ examples let you change the input data and see the answers without connecting hardware.

| Project | Input | Output | Files |
| --- | --- | --- | --- |
| Battery energy tracker | Time, voltage and signed current | Net watt-hours and sample status | [Sketch](battery/battery.ino) · [Logic](battery/battery.h) |
| Ultrasonic obstacle monitor | Time and distance in cm | STOP, CLEAR or UNKNOWN | [Sketch](obstacle/obstacle.ino) · [Logic](obstacle/obstacle.h) |

## Run both demos and the tests

On Linux, macOS or WSL with a C++17 compiler and Git, run

```sh
git clone https://github.com/lohithkd/embedded-sensor-lab.git
cd embedded-sensor-lab
sh run.sh
```

The script builds into a temporary folder and removes the binaries on exit. The final line should read `PASS: energy and obstacle checks`. See [tests.cpp](tests.cpp) for the boundary cases.

**ESP32 replay** — Open either sketch in Arduino IDE with the ESP32 board package installed. Select the board and port, upload, open Serial Monitor at 115200 baud and press reset. The example prints one sequence of synthetic readings. It does not access sensors or drive motors. Only the desktop path has been tested.

## Battery energy tracker

The meter samples power in watts and averages each pair of neighbouring readings. It multiplies that average by elapsed time in hours. Positive current represents discharge. Negative current represents charging.

```text
1000 ms  integrated  0.003333 Wh
2000 ms  integrated  0.008333 Wh
8000 ms  gap         0.008333 Wh
```

At 2 seconds the power has risen from 12 W to 24 W. The average of 18 W over one second adds 0.005 Wh. The next interval exceeds five seconds, so the meter flags a gap and starts a new interval without inventing energy for the missing time.

- Pass calibrated volts and amps to `meter.sample(millis(), volts, amps)` in time order. Duplicate timestamps are ignored for valid readings.
- Negative voltage and non-finite inputs break the interval. The running total survives.
- This total measures net energy over observed intervals. It cannot tell you battery health or remaining capacity.

**Try it** — Change the 8000 ms timestamp to 7000 ms. The interval now meets the five-second limit. Watch how the total changes.

## Ultrasonic obstacle monitor

A reading of 20 cm or less immediately sets STOP. Returning to CLEAR requires three consecutive readings at least 25 cm away at distinct timestamps. The 21–24 cm band preserves the current decision and resets the count.

| Distance sequence (100 ms apart) | Output sequence |
| --- | --- |
| 30, 30, 28 | STOP, STOP, CLEAR |
| 22, 19 | CLEAR, STOP |
| 26, 27, 0 | STOP, STOP, UNKNOWN |
| 32, 33, 34 | STOP, STOP, CLEAR |

Pass each new reading to `monitor.sample(millis(), cm)`. Poll `monitor.state(millis())` between readings. Values outside 2–400 cm or a delay over 300 ms produce UNKNOWN. Recovery requires three fresh clear readings. These example thresholds are for simulation only.

**Try it** — Replace the zero in the sketch with 29. The monitor now gets its third clear reading instead of losing the echo.

## Contributing

Include the smallest sequence that reproduces the issue, the expected output and the actual output. Add a regression case in [tests.cpp](tests.cpp) and run both demos. Label hardware observations separately from simulation results.

[MIT licence](LICENSE)
