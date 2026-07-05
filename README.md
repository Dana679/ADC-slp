# ADC Sensor Log Processor

UFMFGT-15-1 Programming for Engineers — Resit Coursework
Author: Danah Alhajji (24051832)

A command-line C99 program that reads a binary ADC sensor log
(`adc_sensor_log.bin`), validates it, converts raw 12-bit readings to
voltages, computes per-channel statistics, detects fault conditions, checks
sequence integrity, and writes a structured report to `results.txt`.

## File structure

| File            | Responsibility                                             |
|-----------------|------------------------------------------------------------|
| `main.c`        | Entry point only: argument parsing, calls, cleanup.        |
| `adc.c/.h`      | Analysis: voltage conversion, per-channel stats, faults, integrity. |
| `io.c/.h`       | File I/O: read + validate binary header, read records, write results. |
| `stats.c/.h`    | Standalone statistics: mean, min, max, standard deviation. |
| `CMakeLists.txt`| Build configuration (C99).                                 |

## Build and run — command line (gcc)

```sh
gcc -std=c99 -Wall -Wextra -o adc_analyser main.c adc.c io.c stats.c -lm
./adc_analyser adc_sensor_log.bin
```

## Build and run — CLion / CMake

1. Open the project folder in CLion (it detects `CMakeLists.txt`).
2. Build the `adc_analyser` target (Build > Build Project).
3. Edit the run configuration so the program argument is the path to
   `adc_sensor_log.bin`.
4. Run. `results.txt` is written to the working directory.

Equivalent command-line CMake:

```sh
cmake -S . -B build
cmake --build build
./build/adc_analyser adc_sensor_log.bin
```

## Output

The program prints a summary to the console and writes `results.txt`
containing the file header, per-channel voltage statistics (mean, min, max,
standard deviation), fault counts, and sequence-integrity findings.

## GitHub

Repository: https://github.com/Dana679/ADC-slp.git
