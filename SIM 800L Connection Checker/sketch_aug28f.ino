#include <SoftwareSerial.h>

// Define GPIOs for SIM800L
#define SIM800_TX 13   // GPIO13 (D7 on NodeMCU) -> SIM800L TX
#define SIM800_RX 15   // GPIO15 (D8 on NodeMCU) -> SIM800L RX

SoftwareSerial sim800(SIM800_TX, SIM800_RX);

void setup() {
  Serial.begin(9600);       // Serial monitor
  sim800.begin(9600);       // SIM800L default baud rate

  Serial.println("Checking SIM800L communication...");
  delay(1000);

  // Send AT command
  sim800.println("AT");
}

void loop() {
  // Forward SIM800L responses to Serial Monitor
  if (sim800.available()) {
    Serial.write(sim800.read());
  }

  // Forward user input from Serial Monitor to SIM800L
  if (Serial.available()) {
    sim800.write(Serial.read());
  }
}
