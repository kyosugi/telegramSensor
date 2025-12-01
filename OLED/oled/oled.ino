#include <U8g2lib.h>
//#include <U8x8lib.h>

// Cute Weighing Display for ESP32
// - HX711 load cell (DT -> 4, SCK -> 15)
// - SPI OLED SSD1306 128x64 (SCK 18, MOSI 23, CS 5, DC 16, RST 17)
// Refreshes display every 1 second and prints to Serial.
//
// Requires: U8g2 library and HX711 library

#include <U8g2lib.h>
#include "HX711.h"

// --- Pins (match wiring above) ---
const int HX711_DOUT = 21;
const int HX711_SCK  = 22;

const int OLED_CS   = 5;
const int OLED_DC   = 18;
const int OLED_RST  = 19;

// --- Objects ---
HX711 scale;

// U8g2 constructor for HW SPI (rotation 0).
// Format: U8G2_<display>_<buffering>_HW_SPI(rotation, cs, dc, reset)
U8G2_SSD1306_128X64_NONAME_F_HW_SPI u8g2(U8G2_R0, /* cs=*/ OLED_CS, /* dc=*/ OLED_DC, /* reset=*/ OLED_RST);

// --- Calibration ---
float calibration_factor = 2280.0; // <-- CHANGE this to calibrate to your scale (see notes)
float offset = 0;                  // optional tare offset (grams)

// --- Timing ---
unsigned long lastMillis = 0;
const unsigned long intervalMs = 1000; // update every 1s

void setup() {
  Serial.begin(115200);
  delay(50);

  // init display
  u8g2.begin();

  // init HX711
  scale.begin(HX711_DOUT, HX711_SCK);
  scale.set_scale(calibration_factor);
  scale.tare(); // set current reading as zero

  // optionally read a few raw values to stabilise
  for (int i=0; i<10; ++i) {
    scale.wait_ready_timeout(1000);
    delay(50);
  }

  // show startup splash
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB10_tr); // a friendly readable font for splash
  u8g2.drawStr(8, 24, "CuteScale");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(8, 48, "Starting...");
  u8g2.sendBuffer();
  delay(800);
}

void loop() {
  unsigned long now = millis();
  if (now - lastMillis >= intervalMs) {
    lastMillis = now;

    // Read weight (averaging for stability)
    const int samples = 10;
    long sum = 0;
    int valid = 0;
    for (int i = 0; i < samples; ++i) {
      if (scale.wait_ready_timeout(500)) {
        float val = scale.get_units(1); // get one measurement
        sum += (long) (val * 100.0); // keep two decimals in integer math
        valid++;
      }
      delay(10);
    }

    float weight = 0.0;
    if (valid > 0) {
      weight = (sum / (float)valid) / 100.0; // grams (with two decimals)
      weight -= offset; // apply tare
    }

    // Serial output
    Serial.print("Weight: ");
    Serial.print(weight, 2);
    Serial.println(" g");

    // Draw on OLED: big rounded widget + cute face
    drawCuteWeight(weight);
  }
}

// --- Draw function creates a cute UI and large digits ---
void drawCuteWeight(float w) {
  char buf[16];
  // show grams with 1 decimal if <1000 else integer
  if (w < 1000.0) {
    snprintf(buf, sizeof(buf), "%.1f g", w);
  } else {
    snprintf(buf, sizeof(buf), "%.0f g", w);
  }

  u8g2.clearBuffer();

  // big rounded rectangle background (like a cute badge)
  u8g2.drawRBox(2, 2, 124, 60, 10);

  // inner "paper" panel (lighter - achieved by inverting drawing)
  u8g2.setDrawColor(0); // draw in background color to make inner shape
  u8g2.drawBox(8, 8, 108, 44);
  u8g2.setDrawColor(1); // reset to foreground

  // Left: large digits area
  // Use a large font for digits (u8g2 has several built-in fonts)
  u8g2.setFont(u8g2_font_fub30_tr); // large rounded font (friendly)
  // If your chosen font is not present in your u8g2 version, replace with: u8g2_font_courB24_tr
  // Draw the weight number (we draw only the numeric part bigger)
  char numberOnly[12];
  // extract numeric part from buf (remove trailing " g")
  snprintf(numberOnly, sizeof(numberOnly), "%.1f", w);
  // crop if too long
  if (strlen(numberOnly) > 5) numberOnly[5] = '\0';

  // center large numeric left side
  u8g2.setFontMode(1);
  u8g2.setFontPosTop();
  u8g2.setFont(u8g2_font_fub30_tr);
  u8g2.drawStr(10, 6, numberOnly);

  // Right side: small unit and cute face under it
  // Unit text
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(80, 28, "g");

  // Cute face: two eyes and smiling mouth
  int faceX = 96;
  int faceY = 44;
  int eyeR = 3;
  // eyes
  u8g2.drawDisc(faceX - 8, faceY - 4, eyeR); // left eye
  u8g2.drawDisc(faceX + 8, faceY - 4, eyeR); // right eye
  // blush (small circles)
  u8g2.drawCircle(faceX - 14, faceY + 0, 2);
  u8g2.drawCircle(faceX + 14, faceY + 0, 2);
  // mouth (arc using lines)
  u8g2.drawBezier( // draws a cute smiling curve (approx)
    faceX-10, faceY+2,
    faceX-5, faceY+10,
    faceX+5, faceY+10,
    faceX+10, faceY+2
  );

  // If you prefer a simpler mouth, use:
  // u8g2.drawCircle(faceX, faceY+4, 6);
  // u8g2.setDrawColor(0);
  // u8g2.drawBox(faceX-5, faceY+6, 10, 4);
  // u8g2.setDrawColor(1);

  // bottom small text (label)
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(10, 56, "Place item gently");

  u8g2.sendBuffer();
}
