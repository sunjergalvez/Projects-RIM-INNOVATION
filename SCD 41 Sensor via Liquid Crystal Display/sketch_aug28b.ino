#include <Wire.h>
#include <SensirionI2cScd4x.h>
#include <LiquidCrystal_I2C.h>

// SCD41 object
SensirionI2cScd4x scd4x;

// LCD object (default I2C address 0x27, adjust to 0x3F if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  // Start I2C on NodeMCU pins (D2 = SDA, D1 = SCL)
  Wire.begin(4, 5);

  // Init LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SCD41 Initializing");

  // Init SCD41 with Wire and default I2C address (0x62)
  scd4x.begin(Wire, 0x62);

  uint16_t error;

  // Stop any previous measurement
  error = scd4x.stopPeriodicMeasurement();
  delay(100);

  // Start new periodic measurement
  error = scd4x.startPeriodicMeasurement();
  if (error) {
    Serial.print("Error starting SCD41: ");
    Serial.println(error);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
  } else {
    Serial.println("SCD41 started!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SCD41 Ready!");
  }
}

void loop() {
  uint16_t co2;
  float temperature;
  float humidity;

  bool dataReady = false;
  uint16_t error = scd4x.getDataReadyStatus(dataReady);

  if (error) {
    Serial.print("Error getting status: ");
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
    Serial.print("Error reading data: ");
    Serial.println(error);
    return;
  }

  if (co2 != 0) {
    // Print to Serial
    Serial.print("CO2: ");
    Serial.print(co2);
    Serial.print(" ppm | Temp: ");
    Serial.print(temperature);
    Serial.print(" °C | Hum: ");
    Serial.print(humidity);
    Serial.println(" %");

    // Print to LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("CO2:");
    lcd.print(co2);
    lcd.print("ppm");

    lcd.setCursor(0, 1);
    lcd.print((int)temperature);
    lcd.print((char)223); // degree symbol
    lcd.print("C ");
    lcd.print((int)humidity);
    lcd.print("%");
  }

  delay(2000);
}
