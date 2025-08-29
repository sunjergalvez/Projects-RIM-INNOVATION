#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// Create ADXL345 object
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

float thresholdWeak = 1.5;    // m/s^2
float thresholdModerate = 3.0; 
float thresholdStrong = 6.0;

void setup(void) {
  Serial.begin(115200);
  Serial.println("ADXL345 Earthquake Intensity Simulation");

  if(!accel.begin()) {
    Serial.println("Could not find ADXL345. Check wiring!");
    while(1);
  }

  accel.setRange(ADXL345_RANGE_16_G); // allow wide range
  Serial.println("ADXL345 Initialized!");
}

void loop(void) {
  sensors_event_t event; 
  accel.getEvent(&event);

  // Calculate acceleration magnitude (ignoring gravity)
  float ax = event.acceleration.x;
  float ay = event.acceleration.y;
  float az = event.acceleration.z - 9.8;  // remove gravity (approx.)

  float magnitude = sqrt(ax*ax + ay*ay + az*az);

  Serial.print("Magnitude of Motion: ");
  Serial.print(magnitude, 2);
  Serial.print(" m/s^2  ->  ");

  // Earthquake-like intensity classification
  if (magnitude < thresholdWeak) {
    Serial.println("No significant movement.");
  } else if (magnitude < thresholdModerate) {
    Serial.println("🌎 Weak Tremor Detected!");
  } else if (magnitude < thresholdStrong) {
    Serial.println("🌍 Moderate Quake Simulation!");
  } else {
    Serial.println("🌏 Strong Quake Simulation!!!");
  }

  delay(300);
}
