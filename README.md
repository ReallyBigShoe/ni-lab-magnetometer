# Ni Lab Magnetometer

This snapshot polls a magnetometer through the Adafruit LIS2MDL library and prints X, Y, Z, and the vector magnitude in microtesla, plus total field in millitesla. The startup message names an LSM303AGR; confirm the exact installed sensor module before selecting dependencies or interpreting its range.

## Hardware and dependencies

- ESP32-compatible board with the GPIOs below; exact board model and tested library versions remain to be confirmed.
- Adafruit LIS2MDL and Adafruit Unified Sensor libraries, plus their Library Manager dependencies.
- I2C sensor at address `0x1E`, using `Wire` at 100 kHz.

| Connection | GPIO |
| --- | --- |
| SDA | 27 |
| SCL | 14 |
| INTM (input configured; polling is used) | 26 |

## Behavior and known inconsistencies

- Serial baud rate: 115200. The active loop reports approximately every 500 ms.
- `PRINT_INTERVAL_MS` is declared as 100 but is unused; the loop uses the literal 500.
- The sensor-detection error message says SCL=12, while the actual configured SCL pin is 14.
- A CSV-style header is printed, but the readings themselves use a human-readable format rather than CSV rows.
- A warning is emitted when any axis reaches ±4500 μT. This is a threshold in the supplied code, not a verified specification for the installed module.
- This snapshot does not perform offset, scale, or hard/soft-iron calibration.

## Open the sketch

Open `Ni_lab_Magnetometer.ino` in Arduino IDE. If prompted, allow the IDE to move it into a matching `Ni_lab_Magnetometer/` sketch folder. Select the actual connected board and port, install the listed libraries, and verify the GPIO map and attached electronics before uploading.

The `.ino` file is preserved byte-for-byte from David John's supplied sketch. It has been read and statically reviewed for this repository, but this snapshot has not been compiled or hardware-tested during repository preparation. Exact board and dependency versions are not pinned because they were not supplied.

## Project resources

- [CAD in Onshape](https://cad.onshape.com/documents/f15b2290f28ca2f5883e28c3/w/69f005d5376e738f41e3dbf3/e/e110aa18a7d2a8064f27ee54)
- [Engineering portfolio repository](https://github.com/ReallyBigShoe/engineering-portfolio)

## License

No license has been selected for this snapshot. Public visibility does not itself grant a reuse license.
