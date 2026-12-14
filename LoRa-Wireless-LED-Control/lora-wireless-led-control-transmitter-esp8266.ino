#include <SPI.h>
#include <LoRa.h>

#define SS 2          // D4
#define RST 16        // D0
#define DIO0 5        // D1
#define BUTTON_PIN 4  // D2

bool ledState = false;
bool lastButtonState = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  LoRa.setPins(SS, RST, DIO0);
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  LoRa.setSyncWord(0xF3);
  Serial.println("ESP8266 Transmitter Ready. Press the button!");
}

void loop() {
  bool currentButtonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && currentButtonState == LOW) {
    ledState = !ledState;

    LoRa.beginPacket();
    LoRa.print(ledState ? "ON" : "OFF");
    LoRa.endPacket();

    Serial.println(ledState ? "Sent: ON" : "Sent: OFF");
    delay(250);
  }
  lastButtonState = currentButtonState;
}
