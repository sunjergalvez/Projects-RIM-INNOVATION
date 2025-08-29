#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// Create ADXL345 object
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

void setup(void) {
  Serial.begin(115200);
  Serial.println("ADXL345 test with NodeMCU");

  // Initialize sensor
  if(!accel.begin()) {
    Serial.println("Could not find ADXL345. Check wiring!");
    while(1);
  }

  // Set range (±2g, ±4g, ±8g, ±16g)
  accel.setRange(ADXL345_RANGE_2_G);

  Serial.println("ADXL345 Initialized!");
}

void loop(void) {
  sensors_event_t event; 
  accel.getEvent(&event);

  // Print values
  Serial.print("X: "); Serial.print(event.acceleration.x); Serial.print(" m/s^2, ");
  Serial.print("Y: "); Serial.print(event.acceleration.y); Serial.print(" m/s^2, ");
  Serial.print("Z: "); Serial.print(event.acceleration.z); Serial.println(" m/s^2");

  delay(500);
}
