#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>

class Storage {
public:
    static void begin();
    static String readSSID();
    static String readPASS();
    static void saveCredentials(const String& ssid, const String& pass);
    static void clearCredentials();
};

#endif
