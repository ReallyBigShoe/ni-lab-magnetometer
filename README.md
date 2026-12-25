# Ni Lab Magnetometer

ESP32 Dev Module firmware for an LSM303AGR sensor, with both hardware identifiers confirmed by David. The sketch polls the magnetometer through the Adafruit LIS2MDL library and prints X, Y, Z, and the vector magnitude in microtesla, plus total field in millitesla. The accelerometer is not used. Adafruit documents this magnetometer driver for its LSM303AGR and LIS2MDL breakouts.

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
- A warning is emitted when any axis reaches ±4500 μT. ST specifies the LSM303AGR magnetic dynamic range as ±50 gauss (±5000 μT); the sketch's threshold is an early warning, not a sensor-fault or calibration check.
- This snapshot does not perform offset, scale, or hard/soft-iron calibration.

## Open the sketch

Open `Ni_lab_Magnetometer.ino` in Arduino IDE. If prompted, allow the IDE to move it into a matching `Ni_lab_Magnetometer/` sketch folder. Select the actual connected board and port, install the listed libraries, and verify the GPIO map and attached electronics before uploading.

This sketch is based on David John's supplied code, with a readout cleanup: the 500 ms interval uses its named constant, the wiring diagnostic uses the actual pin constants, and the misleading CSV header is replaced with a description of the readable output. Sensor configuration, field calculations, warning thresholds, and the active reporting interval are unchanged. The target is confirmed as ESP32 Dev Module. Compilation and hardware testing of these edits have not been completed.

## Verification status

- Local dependencies observed: Adafruit LIS2MDL 2.1.9 and Adafruit Unified Sensor 1.1.15.
- Arduino CLI 1.6.0 was used to attempt an `esp32:esp32:esp32` build. The attempt stopped during environment initialization because the installed board/tool package location is reached through a protected link. The compiler did not run, so this is not a successful build check.
- The cleanup has been statically reviewed; confirm compilation and sensor readings on the actual ESP32 Dev Module before replacing the working bench sketch.

## Project resources

- [CAD in Onshape](https://cad.onshape.com/documents/f15b2290f28ca2f5883e28c3/w/69f005d5376e738f41e3dbf3/e/e110aa18a7d2a8064f27ee54)
- [Engineering portfolio repository](https://github.com/ReallyBigShoe/engineering-portfolio)
- [ST LSM303AGR specifications](https://www.st.com/en/mems-and-sensors/lsm303agr.html)
- [Adafruit LIS2MDL / LSM303AGR driver documentation](https://adafruit.github.io/Adafruit_LIS2MDL/html/index.html)

## License

No license has been selected for this snapshot. Public visibility does not itself grant a reuse license.
