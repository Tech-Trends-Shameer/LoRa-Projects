#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS 5
#define RST 14
#define DIO0 2

// Set LCD address to 0x27 (if blank, try 0x3F) for a 16x2 display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  // Initialize I2C LCD
  lcd.init();
  lcd.backlight();

  // Brand Splash Screen
  lcd.setCursor(2, 0);
  lcd.print("Tech Trends");
  lcd.setCursor(4, 1);
  lcd.print("Shameer");
  delay(2500); // Show for 2.5 seconds

  // Ready Screen
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LoRa Weather Rx");
  lcd.setCursor(0, 1);
  lcd.print("Waiting signal..");

  // Initialize LoRa
  LoRa.setPins(SS, RST, DIO0);
  LoRa.setSPIFrequency(1E6);
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    lcd.clear();
    lcd.print("LoRa Init Failed");
    while (1);
  }
  LoRa.setSyncWord(0xF3);
  Serial.println("ESP32 LCD Receiver Ready!");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    int rssi = LoRa.packetRssi();
    String temperature = "--";
    String humidity = "--";

    // Parse "29.4,72.0"
    int commaIndex = incoming.indexOf(',');
    if (commaIndex > 0) {
      temperature = incoming.substring(0, commaIndex);
      humidity = incoming.substring(commaIndex + 1);
    }

    Serial.println("Temp: " + temperature + "C | Hum: " + humidity + "% | RSSI: " + String(rssi));

    // Update LCD Screen (Clean layout)
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print((char)223); // Degree symbol
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Hum:  ");
    lcd.print(humidity);
    lcd.print("%");
  }
}
