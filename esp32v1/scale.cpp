#include <Arduino.h>
#include <HX711.h>
#include "pins.h"

HX711 scale;

void scale_init() {
  scale.begin(PIN_HX_DOUT, PIN_HX_SCK);
  scale.set_scale(2280.f); // adjust after calibration
}

void scale_tare() {
  scale.tare();
}

float scale_read() {
  return scale.get_units(5);
}
