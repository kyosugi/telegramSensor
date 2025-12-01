#include "WeightSensor.h"



WeightSensor::WeightSensor(uint8_t doutPin, uint8_t sckPin, uint8_t gain)
: _doutPin(doutPin), _sckPin(sckPin), _gain(gain)
{}

void WeightSensor::begin() {
  Serial.println("scaleInit");
  pinMode(_sckPin, OUTPUT);
  pinMode(_doutPin, INPUT);
  digitalWrite(_sckPin, LOW);
  setGain(_gain);
}

/* HX711 ready when DOUT is LOW */
bool WeightSensor::isReady() {
  return digitalRead(_doutPin) == LOW;
}

/* Pulse SCK high then low once (helper) */
void WeightSensor::pulseClock() {
  digitalWrite(_sckPin, HIGH);
  // short delay for ESP32: a few microseconds is fine
  delayMicroseconds(1);
  digitalWrite(_sckPin, LOW);
  delayMicroseconds(1);
}

void WeightSensor::setGain(uint8_t gain) {
  // After a read, set the gain by issuing extra pulses:
  // 128 -> 1 extra pulse (default)
  // 64  -> 3 extra pulses
  // 32  -> 2 extra pulses (some libs differ; this is standard convention)
  _gain = gain;
  // The next readRaw will send the correct number of pulses after reading data.
}

/* Read raw 24-bit signed value from HX711 */
long WeightSensor::readRaw() {
  // Wait until ready (maximum blocking)
  unsigned long start = millis();
  while (!isReady()) {
    // small timeout? we let it wait; you can add timeout logic if desired
    // yield to let ESP32 do background tasks
    yield();
  }

  unsigned long value = 0;
  // read 24 bits MSB first
  for (uint8_t i = 0; i < 24; ++i) {
    digitalWrite(_sckPin, HIGH);
    delayMicroseconds(1);
    value = (value << 1) | digitalRead(_doutPin);
    digitalWrite(_sckPin, LOW);
    delayMicroseconds(1);
  }

  // set gain for next reading by issuing extra pulses
  if (_gain == 128) {
    // one extra pulse
    digitalWrite(_sckPin, HIGH);
    delayMicroseconds(1);
    digitalWrite(_sckPin, LOW);
    delayMicroseconds(1);
  } else if (_gain == 64) {
    // three pulses
    for (int i = 0; i < 3; ++i) pulseClock();
  } else if (_gain == 32) {
    // two pulses
    for (int i = 0; i < 2; ++i) pulseClock();
  } else {
    // default to 128
    digitalWrite(_sckPin, HIGH);
    delayMicroseconds(1);
    digitalWrite(_sckPin, LOW);
    delayMicroseconds(1);
  }

  // Convert from unsigned to signed 24-bit
  if (value & 0x800000) {
    // negative number
    value |= 0xFF000000; // sign extend to 32-bit signed
  }
  return static_cast<long>(value);
}

long WeightSensor::readAverage(uint8_t times) {
  long sum = 0;
  for (uint8_t i = 0; i < times; ++i) {
    sum += readRaw();
  }
  return sum / times;
}

void WeightSensor::tare(uint8_t times) {
  long avg = readAverage(times);
  _offset = avg;
}

void WeightSensor::setCalibrationFactor(float factor) {
  // factor = raw_units_per_gram; e.g. if raw change for 1000 g is 800000, factor = 800.0 per gram
  _calibration = 950; //hardcode
  //_calibration = factor;
}

float WeightSensor::getCalibrationFactor() const {
  return _calibration;
}

/* Return weight in grams; (raw - offset) / calibration */
float WeightSensor::getUnits(uint8_t times) {
  long raw = readAverage(times);
  long value = raw - _offset;
  if (_calibration == 0.0f) return 0.0f;
  return (float)value / _calibration;
}

void WeightSensor::powerDown() {
  digitalWrite(_sckPin, HIGH);
  delayMicroseconds(60);
}

void WeightSensor::powerUp() {
  digitalWrite(_sckPin, LOW);
  delayMicroseconds(60);
}
