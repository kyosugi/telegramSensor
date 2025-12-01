#ifndef PINS_H
#define PINS_H

//=========================================================================//
// HX711 pinconfig
constexpr uint8_t HX711_DOUT = 21;
constexpr uint8_t HX711_SCK  = 22;

WeightSensor scale(HX711_DOUT, HX711_SCK, 128);

// Timing for periodic printing
unsigned long lastPrintMs = 0;
const unsigned long printIntervalMs = 1000;
bool periodicPrint = true;

String inputBuffer;

//=========================================================================//
// Safe pins for ESP32-C3 SuperMini
// const int PIN_LED     = 4;
// const int PIN_LED2    = 3;
// const int PIN_WAKE    = 6; 


//=========================================================================//
// Safe pins for ESP32-V1
const int PIN_LED     = 2;
const int PIN_LED2    = 7;
const int PIN_WAKE    = 18;

//=========================================================================//
String BOT_TOKEN = "8556905754:AAFQ6re-_m2OwXAGAQg0LcfvnDi0cqaSqG8";
// String SSID      = 'ssid';
// String PASSWORD  = 'pass';

// BotHandler bot(BOT_TOKEN, SSID, PASSWORD, PIN_LED);
BotHandler bot(BOT_TOKEN);

//=========================================================================//


#endif