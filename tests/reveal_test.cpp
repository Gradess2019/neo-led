#include <gtest/gtest.h>

#include <memory>

#include "NeoLED/Core/NeoController.h"

namespace {

constexpr uint16_t ledCount = 65;
constexpr uint32_t white = 0xFFFFFF, blue = 0x0000FF;

struct Strip : NeoController {
  Strip() : NeoController(ledCount, 3) { begin(); }
  uint32_t led(uint16_t i) const { return strip.shown(i); }
};

void put(JsonVariant out, uint32_t color) {
  out[JsonKeys::Color::RED] = color >> 16;
  out[JsonKeys::Color::GREEN] = color >> 8 & 0xFF;
  out[JsonKeys::Color::BLUE] = color & 0xFF;
}

NeoAnimationHandle steady(NeoController& strip, uint32_t color) {
  JsonDocument data;
  put(data[JsonKeys::Animation::ColorFill::COLORS].add<JsonObject>(), color);
  return strip.playAt(0, AnimationType::ColorFill, data);
}

JsonDocument reveal(const char* blend, uint32_t end = white) {
  JsonDocument data;
  data[JsonKeys::Animation::Controls::BLEND_MODE] = blend;
  put(data[JsonKeys::Animation::SunriseReveal::END_COLOR].to<JsonObject>(), end);
  return data;
}

int sum(uint32_t c) { return (c >> 16) + (c >> 8 & 0xFF) + (c & 0xFF); }

struct Reveals : testing::Test {
  std::unique_ptr<Strip> strip = std::make_unique<Strip>();  // too big for the stack
};

}  // namespace

TEST_F(Reveals, StartDarkAndEndWhiteWithoutAGap) {
  for (const auto type : {AnimationType::SweepReveal, AnimationType::TilesReveal, AnimationType::SunriseReveal}) {
    steady(*strip, white);
    JsonDocument data = reveal(BlendModeStrings::MULTIPLY);
    strip->playAt(1, type, data);
    strip->update(5);
    for (int i = 0; i < ledCount; ++i) EXPECT_EQ(strip->led(i), 0u);
    std::vector<int> before(ledCount);
    for (int ms = 5; ms < 3000; ms += 5) {
      strip->update(5);
      for (int i = 0; i < ledCount; ++i) {
        EXPECT_GE(sum(strip->led(i)), before[i]) << "LED " << i << " at " << ms;
        before[i] = sum(strip->led(i));
      }
    }
    for (int i = 0; i < ledCount; ++i) EXPECT_EQ(strip->led(i), white);
  }
}

// An ended animation waits one frame before its place is free again.
TEST_F(Reveals, CanBeReplayedForever) {
  steady(*strip, white);
  for (int i = 0; i < 100; ++i) {
    JsonDocument data = reveal(BlendModeStrings::MULTIPLY);
    ASSERT_TRUE(strip->playAt(1, AnimationType::SweepReveal, data).isValid()) << i;
    strip->update(i % 2 ? 10 : 2500);  // in the middle, or just ended
  }
  for (int i = 0; i < 100; ++i) {
    JsonDocument data = reveal(BlendModeStrings::MULTIPLY);
    ASSERT_TRUE(strip->play(AnimationType::TilesReveal, data).isValid()) << i;
    strip->update(2500);
  }
  for (int i = 0; i < 100; ++i) {
    JsonDocument data = reveal(BlendModeStrings::MULTIPLY);
    ASSERT_TRUE(strip->playAt(1, AnimationType::SunriseReveal, data).isValid()) << i;
    strip->update(2500);
    strip->stopAll();
  }
}
