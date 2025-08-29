#define RELAY_PIN 5

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  digitalWrite(RELAY_PIN, LOW);   // Try ON
  delay(1000);
  digitalWrite(RELAY_PIN, HIGH);  // Try OFF
  delay(1000);
}
