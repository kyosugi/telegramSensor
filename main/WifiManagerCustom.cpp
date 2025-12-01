#include "WiFiManagerCustom.h"
#include "Storage.h"
#include "WebConfig.h"
#include <WiFi.h>
#include <Arduino.h>

WebConfig *wifiPortal;
WiFiManagerCustom::WiFiManagerCustom(uint8_t resetPin)
: RESET_PIN(resetPin) {}

void WiFiManagerCustom::begin() {
    Serial.println("WifiManagerBegin");

    Storage::begin();

    pinMode(RESET_PIN, INPUT_PULLUP);

    // If RESET held low during boot → clear
    Serial.println(digitalRead(RESET_PIN));
    if (digitalRead(RESET_PIN) == LOW) {
        Storage::clearCredentials();
        delay(500);
    }

    if (!tryConnectStored()) {
        startConfigPortal();
    }
}

bool WiFiManagerCustom::tryConnectStored() {
    String ssid = Storage::readSSID();
    String pass = Storage::readPASS();

    if (ssid.length() == 0) return false;

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid.c_str(), pass.c_str());

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
        delay(300);
    }
    return WiFi.status() == WL_CONNECTED;
}

void WiFiManagerCustom::startConfigPortal() {

    wifiPortal = new WebConfig("Pawlevel-Setup");
    wifiPortal->startAP();

    while (!wifiPortal->credentialsSubmitted) {
        wifiPortal->handle();
        delay(10);
    }

    Storage::saveCredentials(wifiPortal->newSSID, wifiPortal->newPASS);
    delay(1000);
    ESP.restart();
}
