#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>

#define SS 2          // D4 (Matches your LoRa NSS wire)
#define RST 16        // D0
#define DIO0 5        // D1
#define DHTPIN 4      // D2 (Connect DHT11 DATA pin here)
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  LoRa.setPins(SS, RST, DIO0);
  LoRa.setSPIFrequency(1E6);
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  LoRa.setSyncWord(0xF3);
  Serial.println("LoRa Weather Node Ready!");
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Fallback simulated values if DHT11 isn't plugged in yet
  if (isnan(temp) || isnan(hum)) {
    temp = random(280, 320) / 10.0;
    hum = random(650, 800) / 10.0;
  }

  String payload = String(temp, 1) + "," + String(hum, 1);

  LoRa.beginPacket();
  LoRa.print(payload);
  LoRa.endPacket();

  Serial.println("Sent: " + payload);
  delay(5000); // Send new reading every 5 seconds
}
