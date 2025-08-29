#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD at I2C address 0x27 (sometimes 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SHOCK_PIN 14   // GPIO14 = D5 on NodeMCU

void setup() {
  Serial.begin(115200);

  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Shock Sensor");
  lcd.setCursor(0,1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  // Shock sensor pin
  pinMode(SHOCK_PIN, INPUT);
}

void loop() {
  int shockState = digitalRead(SHOCK_PIN);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Shock Sensor:");

  if (shockState == HIGH) {
    Serial.println("⚡ Shock Detected!");
    lcd.setCursor(0,1);
    lcd.print("⚡ Shock Detected!");
  } else {
    Serial.println("Stable...");
    lcd.setCursor(0,1);
    lcd.print("Stable...");
  }

  delay(100);
}
