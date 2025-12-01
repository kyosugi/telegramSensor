#ifndef WEB_CONFIG_H
#define WEB_CONFIG_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

class WebConfig {
public:
    WebConfig(const char* apName);
    void startAP();
    void handle();
    bool credentialsSubmitted = false;

    String newSSID;
    String newPASS;

private:
    WebServer server;
    const char* AP_NAME;

    void handleRoot();
    void handleSubmit();
};

#endif
