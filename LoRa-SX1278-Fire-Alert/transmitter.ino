#include <SPI.h>
#include <LoRa.h>

#define SS 2           // D4 (Change to 15 if your LoRa NSS is on D8)
#define RST 16         // D0
#define DIO0 5         // D1
#define FLAME_PIN 4    // D2 (Connect Flame Sensor D0 here)

unsigned long lastSafeUpdate = 0;
bool wasFireDetected = false;

void sendAlert(String status) {
  LoRa.beginPacket();
  LoRa.print(status);
  LoRa.endPacket();
  Serial.println("Sent via LoRa: " + status);
}

void setup() {
  Serial.begin(115200);
  pinMode(FLAME_PIN, INPUT);

  LoRa.setPins(SS, RST, DIO0);
  LoRa.setSPIFrequency(1E6);
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  LoRa.setSyncWord(0xF3);
  Serial.println("LoRa Flame Sensor Node Ready!");
  sendAlert("SAFE");
}

void loop() {
  // Standard IR flame sensors are Active-LOW (LOW = Fire detected)
  bool fireDetected = (digitalRead(FLAME_PIN) == LOW);

  if (fireDetected) {
    if (!wasFireDetected) {
      Serial.println("FLAME DETECTED! Sending immediate alert...");
      wasFireDetected = true;
    }
    sendAlert("FIRE");
    delay(1000); // Repeat alert every 1 second while fire is present
  } else {
    if (wasFireDetected) {
      Serial.println("Area clear again.");
      sendAlert("SAFE");
      wasFireDetected = false;
      lastSafeUpdate = millis();
    }
    // Send periodic "SAFE" heartbeat every 5 seconds
    if (millis() - lastSafeUpdate > 5000) {
      lastSafeUpdate = millis();
      sendAlert("SAFE");
    }
  }
}
