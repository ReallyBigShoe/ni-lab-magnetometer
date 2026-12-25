#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_LIS2MDL.h>
#include <math.h>

constexpr int SDA_PIN  = 27;
constexpr int SCL_PIN  = 14;
constexpr int INTM_PIN = 26;

constexpr uint32_t PRINT_INTERVAL_MS = 500;

Adafruit_LIS2MDL magnetometer(12345);
uint32_t lastPrint = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(INTM_PIN, INPUT);  // Interrupt not enabled; polling instead

  // ESP32 argument order: SDA, SCL
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  Serial.println("\nLSM303AGR magnetometer test");

  if (!magnetometer.begin(0x1E, &Wire)) {
    Serial.println("Sensor not detected at address 0x1E.");
    Serial.print("Check power, ground, SDA=");
    Serial.print(SDA_PIN);
    Serial.print(", and SCL=");
    Serial.print(SCL_PIN);
    Serial.println(".");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("Sensor detected.");
  Serial.println("Fields are in microtesla (uT).");
  Serial.println("Readout: X, Y, Z and total field (uT); total also in mT.");
}

void loop() {
  const uint32_t now = millis();

  if (now - lastPrint < PRINT_INTERVAL_MS) {
    return;
  }
  lastPrint = now;

  sensors_event_t event;

  if (!magnetometer.getEvent(&event)) {
    Serial.println("ERROR: Could not read magnetometer.");
    return;
  }
  //field directional magnitudes
  const float bx = event.magnetic.x;
  const float by = event.magnetic.y;
  const float bz = event.magnetic.z;
  const float total = sqrtf(bx * bx + by * by + bz * bz);

  Serial.println("----------------------------------------");

  Serial.print("X: ");
  Serial.print(bx, 1);
  Serial.print(" uT   |   Y: ");
  Serial.print(by, 1);
  Serial.print(" uT   |   Z: ");
  Serial.print(bz, 1);
  Serial.println(" uT");

  Serial.print("TOTAL FIELD: ");
  Serial.print(total, 1);
  Serial.print(" uT  =  ");
  Serial.print(total / 1000.0f, 3);
  Serial.println(" mT");

  // A conservative warning near the +/-5000 uT axis range.
  if (fabsf(bx) >= 4500.0f ||
      fabsf(by) >= 4500.0f ||
      fabsf(bz) >= 4500.0f) {
    Serial.println("WARNING: Near/outside sensor range.");
    Serial.println("Move farther from the magnets.");
  }

  Serial.println();
}