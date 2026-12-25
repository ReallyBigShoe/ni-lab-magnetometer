# Ni Lab Magnetometer

This snapshot polls a magnetometer through the Adafruit LIS2MDL library and prints X, Y, Z, and the vector magnitude in microtesla, plus total field in millitesla. The startup message names an LSM303AGR; confirm the exact installed sensor module before selecting dependencies or interpreting its range.

## Hardware and dependencies

- ESP32 Dev Module (confirmed by David), using the GPIOs below. Arduino board target: `esp32:esp32:esp32`. The tested board-package version remains to be confirmed.
- Adafruit LIS2MDL and Adafruit Unified Sensor libraries, plus their Library Manager dependencies.
- I2C sensor at address `0x1E`, using `Wire` at 100 kHz.

| Connection | GPIO |
| --- | --- |
| SDA | 27 |
| SCL | 14 |
| INTM (input configured; polling is used) | 26 |

## Readout behavior

- Serial baud rate: 115200. The active loop reports approximately every 500 ms.
- `PRINT_INTERVAL_MS` controls the 500 ms reporting interval.
- The sensor-detection message prints the configured SDA and SCL constants, so its wiring guidance matches the GPIO assignments.
- Output is human-readable rather than CSV; the startup description matches the printed readings.
- A warning is emitted when any axis reaches ±4500 μT. This is a threshold in the supplied code, not a verified specification for the installed module.
- This snapshot does not perform offset, scale, or hard/soft-iron calibration.

## Open the sketch

Open `Ni_lab_Magnetometer.ino` in Arduino IDE. If prompted, allow the IDE to move it into a matching `Ni_lab_Magnetometer/` sketch folder. Select the actual connected board and port, install the listed libraries, and verify the GPIO map and attached electronics before uploading.

This sketch is based on David John's supplied code, with a readout cleanup: the 500 ms interval uses its named constant, the wiring diagnostic uses the actual pin constants, and the misleading CSV header is replaced with a description of the readable output. Sensor configuration, field calculations, warning thresholds, and the active reporting interval are unchanged. The target is confirmed as ESP32 Dev Module. Compilation and hardware testing of these edits have not been completed.

## Project resources

- [CAD in Onshape](https://cad.onshape.com/documents/f15b2290f28ca2f5883e28c3/w/69f005d5376e738f41e3dbf3/e/e110aa18a7d2a8064f27ee54)
- [Engineering portfolio repository](https://github.com/ReallyBigShoe/engineering-portfolio)

## License

No license has been selected for this snapshot. Public visibility does not itself grant a reuse license.
