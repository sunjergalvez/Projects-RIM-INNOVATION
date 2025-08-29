#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include <LiquidCrystal_I2C.h>

// MLX90614 object
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

// LCD object (0x27 or 0x3F are common I2C addresses, adjust if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  Serial.println("MLX90614 with LCD on ESP8266");

  if (!mlx.begin()) {
    Serial.println("Error connecting to MLX90614. Check wiring!");
    while (1);
  }

  lcd.init();       // initialize the LCD
  lcd.backlight();  // turn on the backlight
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(" MLX90614 Ready ");
  delay(2000);
}

void loop() {
  double ambientTemp = mlx.readAmbientTempC();
  double objectTemp  = mlx.readObjectTempC();

  // Serial output
  Serial.print("Ambient = "); 
  Serial.print(ambientTemp);
  Serial.print(" °C\tObject = "); 
  Serial.print(objectTemp);
  Serial.println(" °C");

  // LCD output
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Amb: ");
  lcd.print(ambientTemp, 1); // one decimal
  lcd.print((char)223);      // degree symbol
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Obj: ");
  lcd.print(objectTemp, 1);
  lcd.print((char)223);
  lcd.print("C");

  delay(1000);
}
