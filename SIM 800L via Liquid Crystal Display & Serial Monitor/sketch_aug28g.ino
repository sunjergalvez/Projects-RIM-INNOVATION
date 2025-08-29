#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define GPIOs for SIM800L
#define SIM800_TX 13   // GPIO13 (D7 on NodeMCU) -> SIM800L TX
#define SIM800_RX 15   // GPIO15 (D8 on NodeMCU) -> SIM800L RX

SoftwareSerial sim800(SIM800_TX, SIM800_RX);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 to 0x3F if your LCD uses that address

String phoneNumber = "+639852715503";  // <-- Change to your phone number
String messageBuffer = "";

void setup() {
  Serial.begin(9600);
  sim800.begin(9600);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SIM800L Tester");
  lcd.setCursor(0, 1);
  lcd.print("Ready...");
  delay(2000);

  Serial.println("Type a message in Serial Monitor and press Enter to send SMS.");
}

void loop() {
  // Read user input from Serial Monitor
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (messageBuffer.length() > 0) {
        sendSMS(messageBuffer);
        messageBuffer = "";  // Clear buffer after sending
      }
    } else {
      messageBuffer += c;
    }
  }

  // Forward SIM800L responses to Serial Monitor
  while (sim800.available()) {
    Serial.write(sim800.read());
  }
}

void sendSMS(String text) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sending SMS...");
  Serial.println("Sending SMS: " + text);

  sim800.println("AT+CMGF=1");   // Set SMS to text mode
  delay(100);
  sim800.print("AT+CMGS=\"");
  sim800.print(phoneNumber);
  sim800.println("\"");
  delay(200);

  sim800.print(text);   // Message body
  delay(200);

  sim800.write(26);  // CTRL+Z to send SMS
  delay(5000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Message Sent!");
  Serial.println("Message Sent!");
}
