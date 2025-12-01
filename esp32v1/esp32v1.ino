#include <WiFi.h>
#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include "pins.h"
#include "wifi_config.h"
#include "telegram_config.h"
#include "telegram_handler.h"
#include "scale.h"

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

unsigned long lastTimeBotRan = 0;
const unsigned long BOT_INTERVAL = 1000;
float alertThreshold = 200.0;
bool alertSent = false;

void setup() {
  Serial.begin(115200);

  // WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nConnected!");

  // Telegram HTTPS
  secured_client.setInsecure();

  // Scale
  // scale_init();
  // scale_tare();

  // bot.sendMessage(CHAT_ID, "ESP32C3 Scale Bot Online.", "");
  Serial.println("\nShould be sending to to Tele");
}


void loop() {
  if (millis() - lastTimeBotRan > BOT_INTERVAL) {
    handleTelegramUpdates();
    lastTimeBotRan = millis();
  }
  Serial.println("\nLooping");


  // handleTelegram();

  // if (millis() - lastCheck > checkInterval) {
  //   lastCheck = millis();
  //   float weight = scale_read();
  //   Serial.println(weight);

  //   if (weight > alertThreshold && !alertSent) {
  //     bot.sendMessage(TELEGRAM_CHAT_ID,
  //                     "⚠️ Alert! Weight exceeded: " + String(weight) + " g", "");
  //     alertSent = true;
  //   }

  //   if (weight < alertThreshold) {
  //     alertSent = false;
  //   }
  // }
}
