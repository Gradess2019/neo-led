#ifndef WAVEANIMATION_H
#define WAVEANIMATION_H

#include "NeoLED/Animations/BaseAnimation.h"

class WaveAnimation : public BaseAnimation {
public:
    WaveAnimation();
    virtual ~WaveAnimation();

    virtual void begin() override;
    virtual void update(Adafruit_NeoPixel& strip, float currentTime) override;
    virtual void finish(Adafruit_NeoPixel& strip) override;
    virtual void setData(JsonDocument& data) override;

    void setColor(uint32_t color) { waveColor = color; }
    void setLength(uint8_t length) { waveLength = length; }
    uint32_t getColor() const { return waveColor; }
    uint8_t getWaveLength() const { return waveLength; }

private:
    uint32_t waveColor;
    uint8_t waveLength;
};

#endif // WAVEANIMATION_H
