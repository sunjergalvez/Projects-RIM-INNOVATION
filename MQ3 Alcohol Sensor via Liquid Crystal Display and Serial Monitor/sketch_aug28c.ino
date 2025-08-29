#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD object (0x27 address, 16x2 display)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// MQ-3 analog pin
#define MQ3_PIN A0  

void setup() {
  Serial.begin(115200);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("MQ3 Initializing");
  delay(2000);
  lcd.clear();
}

void loop() {
  int sensorValue = analogRead(MQ3_PIN); // Read from A0 (0-1023 on ESP8266)

  // Print to Serial
  Serial.print("MQ3 Value: ");
  Serial.println(sensorValue);

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Alcohol Level:");

  lcd.setCursor(0, 1);
  lcd.print(sensorValue);
  lcd.print("   "); // Clear trailing digits

  // Add threshold detection (example: >500 means alcohol detected)
  if (sensorValue > 500) {
    Serial.println("Alcohol Detected!");
  }

  delay(1000);
}
