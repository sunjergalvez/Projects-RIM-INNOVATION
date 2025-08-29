#define DIGITAL_SENSOR_PIN 12   // D6 = GPIO12 on NodeMCU

void setup() {
  Serial.begin(115200);
  pinMode(DIGITAL_SENSOR_PIN, INPUT);
  Serial.println("Photodiode Digital Sensor Test");
}

void loop() {
  int sensorState = digitalRead(DIGITAL_SENSOR_PIN);

  if (sensorState == HIGH) {
    Serial.println("Digital Sensor Trigerred");
  } else {
    Serial.println("Digital Sensor Trigerred");
  }

  delay(500);
}
