# Embedded C Peripheral Toolkit

Small C99 modules for SPI transactions, signed temperature decoding, and ADC sample processing. Each module can be used on its own. The hardware-facing SPI interface takes callbacks, and the other modules work on values supplied by the caller.

| Module | What it demonstrates |
| --- | --- |
| [SPI transaction layer](modules/spi/README.md) | Keep chip select asserted across command and data segments. Handle dummy clocks and release the bus on errors. |
| [Temperature decoder](modules/temperature/README.md) | Extract a signed fixed-point field and convert it to integer microdegrees Celsius. |
| [ADC sample window](modules/adc/README.md) | Accumulate sample statistics and convert the unrounded mean to microvolts with integer arithmetic. |

## Build and run

Use a C99 compiler and CMake 3.16 or newer:

```sh
cmake -S . -B build
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
```

The `peripheral_demo` executable is in the build directory, or its `Release` subdirectory with multi-config generators. On Windows it has an `.exe` suffix.

The demo supplies a simulated two-byte SPI reply and independent ADC samples. It should print a temperature of `25000000` microdegrees Celsius and an average ADC voltage of `1000488` microvolts. The tests use simulated inputs and require no board.

To embed one module in a project, add its `.c` file to the build and its directory to the include path. Clock mode, chip-select polarity, timing, sample capture, and any device-specific commands belong in the caller.
