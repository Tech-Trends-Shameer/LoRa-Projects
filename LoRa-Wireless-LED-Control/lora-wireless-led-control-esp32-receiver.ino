#include <SPI.h>
#include <LoRa.h>

#define SS 5        // GPIO 5
#define RST 14      // GPIO 14
#define DIO0 2      // GPIO 2
#define LED_PIN 4   // GPIO 4

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  LoRa.setPins(SS, RST, DIO0);
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  LoRa.setSyncWord(0xF3);
  Serial.println("ESP32 Receiver Ready. Waiting for signal...");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }
    Serial.print("Received: " + incoming);
    Serial.print(" | RSSI: ");
    Serial.println(LoRa.packetRssi());

    if (incoming == "ON") {
      digitalWrite(LED_PIN, HIGH);
    } else if (incoming == "OFF") {
      digitalWrite(LED_PIN, LOW);
    }
  }
}
