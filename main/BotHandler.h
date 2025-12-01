#ifndef B_H
#define B_H

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

class BotHandler {
public:
    BotHandler(const String& token);
    // BotHandler(const String& token, const String& ssid, const String& pass, uint8_t ledPin);

    void init();
    void run();

private:
    void handleNewMessage(int index);

    String BOT_TOKEN;
    String WIFI_SSID;
    String WIFI_PASS;

    uint8_t PIN_LED;

    WiFiClientSecure client;
    UniversalTelegramBot* bot;

    unsigned long lastTimeCheck;
    const unsigned long checkInterval = 1500;
};

#endif
