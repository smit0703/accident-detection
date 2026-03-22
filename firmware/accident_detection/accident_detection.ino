/*
 * Accident Detection System — IoT Based
 * Arduino + MPU6050 + SIM800L GSM + Neo-6M GPS
 * B.E. Project | Computer Engineering | MBIT, CVM University
 *
 * Detects vehicular accidents via accelerometer and sends
 * emergency SMS with GPS location to pre-configured contacts.
 */

#include <Wire.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// ── Serial Ports ─────────────────────────────────────────────────────
SoftwareSerial gsmSerial(2, 3);   // GSM: TX=D2, RX=D3
SoftwareSerial gpsSerial(4, 5);   // GPS: TX=D4, RX=D5

// ── Objects ───────────────────────────────────────────────────────────
MPU6050  mpu;
TinyGPSPlus gps;

// ── Pin Definitions ──────────────────────────────────────────────────
#define BUZZER_PIN    7
#define SOS_BTN_PIN   8

// ── Configuration ────────────────────────────────────────────────────
String emergencyNumber = "+91XXXXXXXXXX";  // ← Change to your number
const float IMPACT_THRESHOLD = 2.5;        // g-force threshold
const int   ALERT_DELAY_MS   = 3000;       // ms before SMS sent

// ── State ─────────────────────────────────────────────────────────────
bool accidentDetected = false;
double latitude  = 0.0;
double longitude = 0.0;

// ── Setup ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  gsmSerial.begin(9600);
  gpsSerial.begin(9600);

  Wire.begin();
  mpu.initialize();

  pinMode(BUZZER_PIN,  OUTPUT);
  pinMode(SOS_BTN_PIN, INPUT_PULLUP);

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection FAILED!");
    while (true);
  }
  Serial.println("✅ Accident Detection System Ready");
  Serial.println("Monitoring for impacts...");
}

// ── Main Loop ─────────────────────────────────────────────────────────
void loop() {
  updateGPS();

  // Manual SOS button
  if (digitalRead(SOS_BTN_PIN) == LOW) {
    Serial.println("Manual SOS triggered!");
    triggerAlert("MANUAL SOS BUTTON PRESSED");
    delay(5000);
    return;
  }

  // Read accelerometer
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Convert to g-force
  float gx = ax / 16384.0;
  float gy = ay / 16384.0;
  float gz = az / 16384.0;
  float totalG = sqrt(gx*gx + gy*gy + gz*gz);

  if (totalG > IMPACT_THRESHOLD && !accidentDetected) {
    Serial.printf("⚠️  IMPACT DETECTED! G-force: %.2f\n", totalG);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(ALERT_DELAY_MS);  // Brief pause before sending alert

    triggerAlert("VEHICLE ACCIDENT DETECTED");
    accidentDetected = true;
  }

  // Reset after 30 seconds
  if (accidentDetected) {
    delay(30000);
    accidentDetected = false;
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("System reset — monitoring resumed.");
  }

  delay(100);
}

// ── Functions ─────────────────────────────────────────────────────────

void updateGPS() {
  while (gpsSerial.available()) {
    if (gps.encode(gpsSerial.read())) {
      if (gps.location.isValid()) {
        latitude  = gps.location.lat();
        longitude = gps.location.lng();
      }
    }
  }
}

void triggerAlert(String reason) {
  Serial.println("Sending emergency SMS...");

  String message = "🚨 EMERGENCY ALERT!\n";
  message += reason + "\n";
  message += "Location: ";

  if (latitude != 0.0 && longitude != 0.0) {
    message += "https://maps.google.com/?q=";
    message += String(latitude, 6) + "," + String(longitude, 6);
  } else {
    message += "GPS signal not available";
  }

  sendSMS(emergencyNumber, message);
}

void sendSMS(String number, String text) {
  gsmSerial.println("AT");
  delay(500);
  gsmSerial.println("AT+CMGF=1");  // Text mode
  delay(500);
  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(number);
  gsmSerial.println("\"");
  delay(500);
  gsmSerial.print(text);
  delay(500);
  gsmSerial.write(26);  // Ctrl+Z to send
  delay(2000);
  Serial.println("✅ SMS sent to " + number);
}
