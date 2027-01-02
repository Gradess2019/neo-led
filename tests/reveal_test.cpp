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

// The biggest difference in one channel.
int step(uint32_t a, uint32_t b) {
  int most = 0;
  for (int shift = 0; shift <= 16; shift += 8)
    most = std::max(most, std::abs(int(a >> shift & 0xFF) - int(b >> shift & 0xFF)));
  return most;
}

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

TEST_F(Reveals, SunriseInRealColors) {
  for (const uint32_t end : {white, blue, 0x404000u}) {
    steady(*strip, end);
    JsonDocument data = reveal(BlendModeStrings::REPLACE, end);
    strip->playAt(1, AnimationType::SunriseReveal, data);
    uint32_t before = 0;
    bool amber = false, warm = false;
    for (int ms = 0; ms < 3000; ms += 5) {
      strip->update(5);
      const uint32_t now = strip->led(0);
      for (int i = 1; i < ledCount; ++i) ASSERT_EQ(strip->led(i), now);
      EXPECT_LE(step(before, now), 8) << std::hex << end << " at " << std::dec << ms;
      amber |= ms < 1000 && (now >> 16) > 0 && (now & 0xFF) == 0;
      warm |= (now >> 16) > 200 && (now >> 8 & 0xFF) > 40;
      if (ms >= 2500) { EXPECT_EQ(now, Adafruit_NeoPixel::gamma32(end)); }
      before = now;
    }
    EXPECT_TRUE(amber);
    EXPECT_TRUE(warm);
  }
}

TEST_F(Reveals, SunriseEndsInAColorChangedOnTheWay) {
  const auto base = steady(*strip, white);
  JsonDocument data = reveal(BlendModeStrings::REPLACE);
  const auto sunrise = strip->playAt(1, AnimationType::SunriseReveal, data);
  strip->update(1250);
  const uint32_t halfway = strip->led(0);
  JsonDocument color;
  put(color[JsonKeys::Animation::ColorFill::COLORS].add<JsonObject>(), blue);
  strip->updateData(base, color);
  data = reveal(BlendModeStrings::REPLACE, blue);
  strip->updateData(sunrise, data);
  strip->update(5);
  EXPECT_LE(step(halfway, strip->led(0)), 4);  // the animation goes on
  strip->update(2000);
  EXPECT_EQ(strip->led(0), blue);
  strip->update(5);
  EXPECT_EQ(strip->led(0), blue);
}

struct OutputLevel : Reveals {};

TEST_F(OutputLevel, FullLevelChangesNothing) {
  for (uint32_t c = 0; c < 256; ++c) {
    steady(*strip, c << 16 | c << 8 | c);
    strip->setOutputLevel(1);
    strip->update(5);
    EXPECT_EQ(strip->led(0), Adafruit_NeoPixel::gamma32(c << 16 | c << 8 | c));
    strip->setOutputLevel(0.99999f);  // the other way to calculate it
    strip->update(5);
    EXPECT_LE(step(strip->led(0), Adafruit_NeoPixel::gamma32(c << 16 | c << 8 | c)), 1);
  }
}

TEST_F(OutputLevel, MoreLevelIsNeverLessLight) {
  for (const uint32_t color : {white, 0xFF7800u, 0x202020u}) {
    steady(*strip, color);
    uint32_t before = 0;
    for (int i = 0; i <= 1000; ++i) {
      strip->setOutputLevel(i / 1000.f);
      strip->update(5);
      const uint32_t now = strip->led(0);
      if (!i) { EXPECT_EQ(now, 0u); }
      for (int shift = 0; shift <= 16; shift += 8) EXPECT_GE(now >> shift & 0xFF, before >> shift & 0xFF);
      before = now;
    }
  }
}

TEST_F(OutputLevel, LowLevelsStayVisible) {
  steady(*strip, white);
  strip->setOutputLevel(1 / 255.f);
  strip->update(5);
  EXPECT_EQ(strip->led(0), 0x010101u);
  strip->setOutputLevel(0.5f);
  strip->update(5);
  EXPECT_EQ(strip->led(0), 0x7F7F7Fu);
  strip->setOutputLevel(-1);
  EXPECT_EQ(strip->getOutputLevel(), 0);
  strip->setOutputLevel(NAN);
  EXPECT_EQ(strip->getOutputLevel(), 0);
}

// A correction that only knows the old function is dimmed too.
TEST_F(OutputLevel, OwnCorrection) {
  struct Plain : NeoColorCorrection {
    using NeoColorCorrection::correctColor;
    uint32_t correctColor(uint32_t color) override { return color; }
  } plain;
  steady(*strip, 0xFF8040);
  strip->setColorCorrection(&plain);
  strip->setOutputLevel(0.5f);
  strip->update(5);
  EXPECT_EQ(strip->led(0), 0x804020u);
}
