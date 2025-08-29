#include <Wire.h>
#include <Adafruit_MLX90614.h>

// Create MLX90614 object
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

void setup() {
  Serial.begin(115200);
  Serial.println("MLX90614 test on ESP8266");

  if (!mlx.begin()) {
    Serial.println("Error connecting to MLX90614 sensor. Check wiring!");
    while (1);
  }
}

void loop() {
  // Object temperature (measured target)
  double objectTemp = mlx.readObjectTempC();
  
  // Ambient temperature (sensor body / environment)
  double ambientTemp = mlx.readAmbientTempC();

  Serial.print("Ambient = "); 
  Serial.print(ambientTemp);
  Serial.print(" °C\tObject = "); 
  Serial.print(objectTemp);
  Serial.println(" °C");

  delay(1000);
}
