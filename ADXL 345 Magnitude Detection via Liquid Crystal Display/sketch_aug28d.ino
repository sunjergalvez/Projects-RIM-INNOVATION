#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <LiquidCrystal_I2C.h>

// Create ADXL345 object
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

// Create LCD object (0x27 or 0x3F are common addresses for I2C LCDs)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Thresholds for motion intensity
float thresholdWeak = 1.5;    
float thresholdModerate = 3.0; 
float thresholdStrong = 6.0;

void setup(void) {
  Serial.begin(115200);
  Serial.println("ADXL345 Earthquake Intensity with LCD");

  if(!accel.begin()) {
    Serial.println("Could not find ADXL345. Check wiring!");
    while(1);
  }

  accel.setRange(ADXL345_RANGE_16_G);

  // LCD Init
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Earthquake Meter");
  delay(2000);
  lcd.clear();
}

void loop(void) {
  sensors_event_t event; 
  accel.getEvent(&event);

  // Remove gravity (~9.8 m/s^2 on Z-axis)
  float ax = event.acceleration.x;
  float ay = event.acceleration.y;
  float az = event.acceleration.z - 9.8;

  // Compute magnitude
  float magnitude = sqrt(ax*ax + ay*ay + az*az);

  // Serial output
  Serial.print("Magnitude: ");
  Serial.print(magnitude, 2);
  Serial.print(" m/s^2  ->  ");

  // LCD + Serial classification
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Mag:");
  lcd.print(magnitude, 2);

  lcd.setCursor(0,1);
  if (magnitude < thresholdWeak) {
    Serial.println("No significant movement.");
    lcd.print("Stable");
  } else if (magnitude < thresholdModerate) {
    Serial.println("🌎 Weak Tremor Detected!");
    lcd.print("Weak Tremor");
  } else if (magnitude < thresholdStrong) {
    Serial.println("🌍 Moderate Quake!");
    lcd.print("Moderate Quake");
  } else {
    Serial.println("🌏 Strong Quake!!!");
    lcd.print("Strong Quake!");
  }

  delay(10);
}
