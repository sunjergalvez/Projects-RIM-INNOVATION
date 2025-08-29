#include <Servo.h>  // Use this library for ESP8266

Servo servo;

void setup() {
  servo.attach(14);   // Servo data pin to D5 (GPIO14)    // Full speed clockwise
}

void loop() {
  servo.write(180);
}
