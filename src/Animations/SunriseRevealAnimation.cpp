#include "NeoLED/Animations/SunriseRevealAnimation.h"
#include "NeoLED/NeoTypes.h"

namespace {

uint32_t lerpColor(uint32_t a, uint32_t b, float t) {
    if (t <= 0.0f) return a;
    if (t >= 1.0f) return b;
    uint32_t out = 0;
    for (int shift = 16; shift >= 0; shift -= 8) {
        float ca = (a >> shift) & 0xFF;
        float cb = (b >> shift) & 0xFF;
        out |= (uint32_t)(ca + (cb - ca) * t + 0.5f) << shift;
    }
    return out;
}

uint32_t readColor(JsonDocument& data, const char* key, uint32_t fallback) {
    if (!data.containsKey(key)) return fallback;
    JsonObject c = data[key];
    if (!c.containsKey(JsonKeys::Color::RED) || !c.containsKey(JsonKeys::Color::GREEN) ||
        !c.containsKey(JsonKeys::Color::BLUE)) {
        return fallback;
    }
    return ((uint32_t)c[JsonKeys::Color::RED].as<uint8_t>() << 16) |
           ((uint32_t)c[JsonKeys::Color::GREEN].as<uint8_t>() << 8) |
           c[JsonKeys::Color::BLUE].as<uint8_t>();
}

}  // namespace

SunriseRevealAnimation::SunriseRevealAnimation()
    : startColor(DEFAULT_START_COLOR), midColor(DEFAULT_MID_COLOR), endColor(DEFAULT_END_COLOR) {
}

SunriseRevealAnimation::~SunriseRevealAnimation() {
}

uint32_t SunriseRevealAnimation::colorAt(float lvl) const {
    if (lvl < FADE_IN_PART) return lerpColor(0, startColor, lvl / FADE_IN_PART);
    float p = (lvl - FADE_IN_PART) / (1.0f - FADE_IN_PART);
    if (p < 0.5f) return lerpColor(startColor, midColor, p * 2.0f);
    return lerpColor(midColor, endColor, (p - 0.5f) * 2.0f);
}

void SunriseRevealAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!isInitialized) return;
    uint32_t color = colorAt(ease(currentTime / duration));
    for (uint16_t i = 0; i < pixelCount; i++) {
        outBuffer.setPixel(i, color);  // all LEDs share one color
    }
}

void SunriseRevealAnimation::finish(NeoBuffer& outBuffer) {
    if (!isInitialized) return;
    for (uint16_t i = 0; i < pixelCount; i++) {
        outBuffer.setPixel(i, endColor);
    }
}

void SunriseRevealAnimation::setData(JsonDocument& data) {
    RevealAnimation::setData(data);
    using namespace JsonKeys::Animation;
    startColor = readColor(data, SunriseReveal::START_COLOR, DEFAULT_START_COLOR);
    midColor   = readColor(data, SunriseReveal::MID_COLOR, DEFAULT_MID_COLOR);
    endColor   = readColor(data, SunriseReveal::END_COLOR, DEFAULT_END_COLOR);
}
