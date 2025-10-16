#ifndef WAVEANIMATION_H
#define WAVEANIMATION_H

#include "NeoLED/Animations/NeoAnimation.h"

template<uint16_t MAX_PIXELS>
class WaveAnimation : public NeoAnimation<MAX_PIXELS> {
public:
    WaveAnimation();
    virtual ~WaveAnimation();

    virtual void begin() override;
    virtual void updateAnimation(NeoBuffer<MAX_PIXELS>& outBuffer) override;
    virtual void finish(NeoBuffer<MAX_PIXELS>& outBuffer) override;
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
