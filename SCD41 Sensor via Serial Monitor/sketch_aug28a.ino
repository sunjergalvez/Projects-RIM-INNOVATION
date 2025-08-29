#include <Wire.h>
#include <SensirionI2cScd4x.h>

SensirionI2cScd4x scd4x;

void setup() {
  Serial.begin(115200);

  // Start I2C on NodeMCU pins (D2 = SDA, D1 = SCL)
  Wire.begin(4, 5);

  // Initialize sensor with Wire and default I2C address (0x62)
  scd4x.begin(Wire, 0x62);

  uint16_t error;

  // Make sure sensor is not already measuring
  error = scd4x.stopPeriodicMeasurement();
  delay(100);

  // Start measurement
  error = scd4x.startPeriodicMeasurement();
  if (error) {
    Serial.print("Error starting periodic measurement: ");
    Serial.println(error);
  } else {
    Serial.println("SCD41 sensor started!");
  }
}

void loop() {
  uint16_t co2;
  float temperature;
  float humidity;

  bool dataReady = false;
  uint16_t error = scd4x.getDataReadyStatus(dataReady);

  if (error) {
    Serial.print("Error getting data ready status: ");
    Serial.println(error);
    delay(200);
    return;
  }

  if (!dataReady) {
    delay(200);
    return;
  }

  error = scd4x.readMeasurement(co2, temperature, humidity);
  if (error) {
    Serial.print("Error reading measurement: ");
    Serial.println(error);
    return;
  }

  // Valid reading
  if (co2 != 0) {
    Serial.print("CO2: ");
    Serial.print(co2);
    Serial.print(" ppm | Temp: ");
    Serial.print(temperature);
    Serial.print(" °C | Hum: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  delay(2000);
}
