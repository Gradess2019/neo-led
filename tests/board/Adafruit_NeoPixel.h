// Stands in for the LED driver: keeps what would be sent to each LED, as 0xRRGGBB.
#pragma once

#include <cmath>
#include <cstdint>
#include <vector>

using neoPixelType = uint16_t;
#define NEO_GRB 0
#define NEO_RGB 0
#define NEO_KHZ800 0

class Adafruit_NeoPixel {
 public:
  Adafruit_NeoPixel(uint16_t n, int16_t, neoPixelType) : leds_(n) {}
  void begin() {}
  void show() { shown_ = leds_; }
  void setPin(int16_t) {}
  void updateType(neoPixelType) {}
  void updateLength(uint16_t n) { leds_.assign(n, 0); }
  void setPixelColor(uint16_t n, uint32_t color) { leds_.at(n) = color; }
  uint32_t shown(uint16_t n) const { return shown_.at(n); }

  static uint32_t Color(uint8_t r, uint8_t g, uint8_t b) { return uint32_t(r) << 16 | uint32_t(g) << 8 | b; }
  // The same formula the real driver's table was made with.
  static uint8_t gamma8(uint8_t x) { return uint8_t(std::pow(x / 255.0, 2.6) * 255.0 + 0.5); }
  static uint32_t gamma32(uint32_t c) { return Color(gamma8(c >> 16), gamma8(c >> 8), gamma8(c)); }

 private:
  std::vector<uint32_t> leds_, shown_;
};
