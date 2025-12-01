#ifndef WEIGHT_SENSOR_H
#define WEIGHT_SENSOR_H

#include <Arduino.h>

class WeightSensor {
public:
  WeightSensor(uint8_t doutPin, uint8_t sckPin, uint8_t gain = 128);

  void begin();

  // Low-level
  bool isReady();
  long readRaw();               // single raw 24-bit signed reading
  long readAverage(uint8_t times = 10);

  // Calibration & units
  void tare(uint8_t times = 10);    // set offset by averaging
  void setCalibrationFactor(float factor); // how many raw units per gram (user-defined)
  float getCalibrationFactor() const;
  float getUnits(uint8_t times = 10); // returns weight in grams by default

  // Convenience
  void powerDown();
  void powerUp();

private:
  uint8_t _doutPin;
  uint8_t _sckPin;
  uint8_t _gain; // 128, 64 or 32 accepted by HX711 (gain=128 typical)
  long _offset = 0L;       // tare offset
  float _calibration = 1.0f; // raw units per gram (you must set via calibration)
  void setGain(uint8_t gain);
  void pulseClock();
};

#endif // WEIGHT_SENSOR_H
