#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Fingerprint pins
#define RX_PIN 12  // D6 -> R558 TX
#define TX_PIN 13  // D7 -> R558 RX
SoftwareSerial mySerial(RX_PIN, TX_PIN);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

// LCD setup (0x27 or 0x3F depending on module)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Built-in LED
#define LED_PIN 2  // D4 = GPIO2

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Off (LOW=ON)

  Serial.begin(115200);
  Serial.println("Fingerprint System with LCD");

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Fingerprint Sys");
  lcd.setCursor(0,1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("Fingerprint sensor ready.");
    lcd.setCursor(0,0); lcd.print("Sensor Ready!");
  } else {
    Serial.println("Sensor not found!");
    lcd.setCursor(0,0); lcd.print("Sensor Error!");
    while (1) { delay(1); }
  }

  delay(2000);
  lcd.clear();
}

void loop() {
  lcd.setCursor(0,0);
  lcd.print("Press 'e' to Enr");
  lcd.setCursor(0,1);
  lcd.print("Place Finger...");

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'e') {
      enrollFingerprint();
    }
  }

  getFingerprintID();
  delay(100);
}

// -------- ENROLL FINGERPRINT ----------
void enrollFingerprint() {
  int id;
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Enter ID (1-127)");
  Serial.println("Enter ID # (1-127):");
  
  while (!Serial.available());
  id = Serial.parseInt();
  Serial.print("Enrolling ID "); Serial.println(id);

  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Enrolling ID:");
  lcd.setCursor(0,1); lcd.print(id);

  int p = -1;
  Serial.println("Place finger...");
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }
  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) { lcd.clear(); lcd.print("Failed!"); return; }

  Serial.println("Remove finger...");
  lcd.clear(); lcd.print("Remove Finger");
  delay(2000);
  while (finger.getImage() != FINGERPRINT_NOFINGER);

  Serial.println("Place same finger again...");
  lcd.clear(); lcd.print("Place Again...");
  p = -1;
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }
  p = finger.image2Tz(2);
  if (p != FINGERPRINT_OK) { lcd.clear(); lcd.print("Failed!"); return; }

  p = finger.createModel();
  if (p != FINGERPRINT_OK) { lcd.clear(); lcd.print("Model Fail"); return; }

  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.println("Stored!");
    lcd.clear();
    lcd.print("ID Stored: ");
    lcd.print(id);
  } else {
    lcd.clear(); lcd.print("Store Failed");
  }

  delay(2000);
  lcd.clear();
}

// -------- MATCH FINGERPRINT ----------
int getFingerprintID() {
  int p = finger.getImage();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.fingerSearch();
  if (p != FINGERPRINT_OK) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Access Denied");
    Serial.println("No match");
    digitalWrite(LED_PIN, HIGH); // LED off
    delay(1000);
    return -1;
  }

  // Found a fingerprint
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Access Granted!");
  lcd.setCursor(0,1); lcd.print("ID:");
  lcd.print(finger.fingerID);

  Serial.print("Found ID #"); 
  Serial.print(finger.fingerID); 
  Serial.print(" Confidence "); 
  Serial.println(finger.confidence);

  digitalWrite(LED_PIN, LOW);  // LED ON
  delay(2000);
  digitalWrite(LED_PIN, HIGH); // LED OFF
  lcd.clear();

  return finger.fingerID;
}
