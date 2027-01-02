// The code of README.md's Sunrise and output level sections. Keep both the same.
#include <gtest/gtest.h>

#include "NeoLED.h"

TEST(Readme, SunriseOverBlueAndOutputLevel) {
  struct : NeoController {
    using NeoController::NeoController;
    uint32_t led(uint16_t i) const { return strip.shown(i); }
  } controller(5, 3);
  controller.begin();
  JsonDocument reveal;

  reveal[JsonKeys::Animation::Controls::BLEND_MODE] = BlendModeStrings::REPLACE;
  JsonObject end = reveal[JsonKeys::Animation::SunriseReveal::END_COLOR].to<JsonObject>();
  end[JsonKeys::Color::RED] = 0; end[JsonKeys::Color::GREEN] = 0; end[JsonKeys::Color::BLUE] = 255;
  controller.playAt(1, AnimationType::SunriseReveal, reveal);

  for (int ms = 0; ms < 2495; ms += 5) controller.update(5);
  EXPECT_GT(controller.led(0) & 0xFF, 240u);

  controller.setOutputLevel(0.5);
  controller.update(1);
  EXPECT_NEAR(controller.led(0) & 0xFF, 127, 4);
}
