#include <Arduino.h>
#include "WeightSensor.h"

// DEFAULT PINS (change to match your wiring)
constexpr uint8_t HX711_DOUT = 21; // change as needed
constexpr uint8_t HX711_SCK  = 22; // change as needed

WeightSensor scale(HX711_DOUT, HX711_SCK, 128);

// Timing for periodic printing
unsigned long lastPrintMs = 0;
const unsigned long printIntervalMs = 1000;
bool periodicPrint = true;

String inputBuffer;

void printHelp() {
  Serial.println(F("HX711 Weight Sensor Demo"));
  Serial.println(F("Commands via Serial:"));
  Serial.println(F("  t          -> tare (zero)"));
  Serial.println(F("  tare       -> same as 't'"));
  Serial.println(F("  c <factor> -> set calibration factor (raw units per gram). Example: c 800.0"));
  Serial.println(F("  w          -> print one immediate weight reading"));
  Serial.println(F("  p          -> toggle periodic printing on/off"));
  Serial.println();
  Serial.println(F("Note: You must calibrate 'calibration factor' for your load cell."));
  Serial.println(F("To calibrate: place a known mass (e.g. 1000 g) and compute factor:\n  factor = (raw_reading - offset) / mass_grams"));
}

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);

  Serial.println();
  Serial.println(F("Starting HX711 demo..."));

  scale.begin();
  // optional: set a default calibration factor (you should calibrate this)
  // Example placeholder: setCalibrationFactor(1000.0f);
  scale.setCalibrationFactor(1.0f); // MUST update with real calibration
  delay(100);

  // initial tare
  Serial.println(F("Taring..."));
  scale.tare(15);
  Serial.println(F("Ready."));
  printHelp();
}

void handleSerialInput(String &cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "t" || cmd == "tare") {
    Serial.println(F("Taring..."));
    scale.tare(15);
    Serial.println(F("Tare done."));
  } else if (cmd == "w" || cmd == "weigh") {
    float grams = scale.getUnits(10);
    Serial.printf("Weight: %.3f g\n", grams);
  } else if (cmd[0] == 'c') {
    // format: c <factor>
    // split by space
    int spaceIdx = cmd.indexOf(' ');
    if (spaceIdx > 0) {
      String val = cmd.substring(spaceIdx + 1);
      val.trim();
      float f = val.toFloat();
      if (f > 0.0f) {
        scale.setCalibrationFactor(f);
        Serial.printf("Calibration factor set to: %.6f (raw units per gram)\n", f);
      } else {
        Serial.println(F("Invalid calibration factor. Use: c 800.0"));
      }
    } else {
      Serial.println(F("Usage: c <factor>"));
    }
  } else if (cmd == "p") {
    periodicPrint = !periodicPrint;
    Serial.printf("Periodic printing: %s\n", periodicPrint ? "ON" : "OFF");
  } else if (cmd == "help") {
    printHelp();
  } else {
    Serial.println(F("Unknown command. Type 'help'"));
  }
}

void loop() {
  // Serial parse
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      handleSerialInput(inputBuffer);
      inputBuffer = "";
    } else {
      inputBuffer += c;
    }
  }

  // periodic print
  unsigned long now = millis();
  if (periodicPrint && (now - lastPrintMs >= printIntervalMs)) {
    lastPrintMs = now;
    float grams = scale.getUnits(5); // average 5 readings for stability
    Serial.printf("Periodic Weight: %.3f g\n", grams);
  }

  // small yield to let background tasks run
  delay(10);
}
