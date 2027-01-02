// Animations can be left out with build flags: FLAGS="-DNEO_WAVE=0" tests/run.sh
#include <gtest/gtest.h>

#include "NeoLED.h"

TEST(Switches, OnlyIncludedAnimationsPlay) {
  NeoController controller(5, 3);
  controller.begin();
  const auto plays = [&](AnimationType type) {
    JsonDocument data;
    const bool started = controller.playAt(0, type, data).isValid();
    controller.update(5);
    return started;
  };
  for (int i = 0; i < 40; ++i) {  // more often than a pool is big
    EXPECT_EQ(plays(AnimationType::ColorTransitionAnimation), NEO_COLOR_TRANSITION);
    EXPECT_EQ(plays(AnimationType::Wave), NEO_WAVE);
    EXPECT_EQ(plays(AnimationType::Twinkle), NEO_TWINKLE);
    EXPECT_TRUE(plays(AnimationType::ColorFill));
  }
}
