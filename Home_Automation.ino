/*
  ESP8266 IoT Home Automation
  Controller : NodeMCU ESP8266
  Platform   : Blynk IoT
  Relay      : 4-channel, active LOW

  SECURITY:
  1. Copy Secrets.example.h to Secrets.h.
  2. Enter your own Blynk template ID/name, auth token, Wi-Fi SSID and password
     in Secrets.h.
  3. Never commit Secrets.h. It is excluded by .gitignore.

  Relay outputs:
    D1 -> Blynk V1
    D2 -> Blynk V2
    D3 -> Blynk V3
    D4 -> Blynk V4

  Note: D3 (GPIO0) and D4 (GPIO2) are ESP8266 boot-configuration pins.
  Confirm your relay board does not pull these pins to an invalid level
  during reset/boot. If boot problems occur, move outputs to suitable pins
  and update this mapping after testing.
*/

#include "Secrets.h"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

const uint8_t relay1 = D1;
const uint8_t relay2 = D2;
const uint8_t relay3 = D3;
const uint8_t relay4 = D4;

void allRelaysOff() {
  // Active-LOW relay board: HIGH means relay OFF.
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
  digitalWrite(relay3, HIGH);
  digitalWrite(relay4, HIGH);
}

void setup() {
  Serial.begin(9600);

  // Set safe output levels before starting the network connection.
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(relay3, OUTPUT);
  pinMode(relay4, OUTPUT);
  allRelaysOff();

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);
}

BLYNK_WRITE(V1) {
  digitalWrite(relay1, param.asInt() ? LOW : HIGH);
}

BLYNK_WRITE(V2) {
  digitalWrite(relay2, param.asInt() ? LOW : HIGH);
}

BLYNK_WRITE(V3) {
  digitalWrite(relay3, param.asInt() ? LOW : HIGH);
}

BLYNK_WRITE(V4) {
  digitalWrite(relay4, param.asInt() ? LOW : HIGH);
}

void loop() {
  Blynk.run();
}
