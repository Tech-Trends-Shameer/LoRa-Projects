//Tech Trends Shameer
//Long-Range Fire Detection using LoRa, ESP8266 & ESP32

#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS 5
#define RST 14
#define DIO0 2

const int buzzerPin = 4; // GPIO 4

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Buzzer OFF at startup

  lcd.init();
  lcd.backlight();

  // Brand Splash Screen
  lcd.setCursor(2, 0);
  lcd.print("Tech Trends");
  lcd.setCursor(4, 1);
  lcd.print("Shameer");
  delay(2500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LoRa Fire Guard");
  lcd.setCursor(0, 1);
  lcd.print("Status: SAFE");

  LoRa.setPins(SS, RST, DIO0);
  LoRa.setSPIFrequency(1E6);
  if (!LoRa.begin(433E6)) {
    lcd.clear();
    lcd.print("LoRa Init Failed");
    while (1);
  }
  LoRa.setSyncWord(0xF3);
  Serial.println("ESP32 Fire Alert Receiver Ready!");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }
    Serial.println("Received: " + incoming);

    lcd.clear();
    if (incoming == "FIRE") {
      digitalWrite(buzzerPin, HIGH); // Buzzer ON

      lcd.setCursor(0, 0);
      lcd.print("!! FIRE ALERT !!");
      lcd.setCursor(0, 1);
      lcd.print("Check Remote Area");
    } else {
      digitalWrite(buzzerPin, LOW); // Buzzer OFF

      lcd.setCursor(0, 0);
      lcd.print("Status: SAFE");
      lcd.setCursor(0, 1);
      lcd.print("No Fire Detected");
    }
  }
}
