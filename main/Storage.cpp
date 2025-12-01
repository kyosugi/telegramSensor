#include "Storage.h"
#include <Preferences.h>

Preferences prefs;

void Storage::begin() {
    prefs.begin("wifi", false);
}

String Storage::readSSID() {
    return prefs.getString("ssid", "");
}

String Storage::readPASS() {
    return prefs.getString("pass", "");
}

void Storage::saveCredentials(const String& ssid, const String& pass) {
    prefs.putString("ssid", ssid);
    prefs.putString("pass", pass);
}

void Storage::clearCredentials() {
    prefs.clear();
}
