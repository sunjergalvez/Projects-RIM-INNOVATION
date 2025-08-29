#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// Create ADXL345 object
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

// Variables for movement detection
float prevX = 0, prevY = 0, prevZ = 0;
float threshold = 1.0;  // Adjust sensitivity (m/s^2)

void setup(void) {
  Serial.begin(115200);
  Serial.println("ADXL345 test with NodeMCU");

  // Initialize sensor
  if(!accel.begin()) {
    Serial.println("Could not find ADXL345. Check wiring!");
    while(1);
  }

  accel.setRange(ADXL345_RANGE_2_G);
  Serial.println("ADXL345 Initialized!");
}

void loop(void) {
  sensors_event_t event; 
  accel.getEvent(&event);

  // Print raw values
  Serial.print("X: "); Serial.print(event.acceleration.x);
  Serial.print("  Y: "); Serial.print(event.acceleration.y);
  Serial.print("  Z: "); Serial.println(event.acceleration.z);

  // Calculate change in values
  float deltaX = abs(event.acceleration.x - prevX);
  float deltaY = abs(event.acceleration.y - prevY);
  float deltaZ = abs(event.acceleration.z - prevZ);

  if (deltaX > threshold || deltaY > threshold || deltaZ > threshold) {
    Serial.println("🚨 Movement Detected!");
  }

  // Update previous values
  prevX = event.acceleration.x;
  prevY = event.acceleration.y;
  prevZ = event.acceleration.z;

  delay(300);
}
