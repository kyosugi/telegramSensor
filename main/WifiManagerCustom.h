#ifndef WIFI_MANAGER_CUSTOM_H
#define WIFI_MANAGER_CUSTOM_H

#include <Arduino.h>

class WiFiManagerCustom {
public:
    WiFiManagerCustom(uint8_t resetPin);
    void begin();

private:
    void startConfigPortal();
    bool tryConnectStored();
    uint8_t RESET_PIN;
};

#endif
