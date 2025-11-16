#ifndef COLORFILLANIMATION_H
#define COLORFILLANIMATION_H

#include "NeoLED/Animations/NeoAnimation.h"
#include <cfloat>

class ColorFillAnimation : public NeoAnimation {
public:
    ColorFillAnimation();
    virtual ~ColorFillAnimation();

    virtual void begin() override;
    virtual void updateAnimation(NeoBuffer& outBuffer) override;
    virtual void finish(NeoBuffer& outBuffer) override;
    virtual void setData(JsonDocument& data) override;

protected:
    static constexpr uint8_t MAX_COLORS = 32;
    static constexpr uint8_t DEFAULT_COLOR_COUNT = 5;
    
    uint32_t colors[MAX_COLORS];
    uint8_t colorCount;
    
    void initializeDefaultPalette();
    uint32_t getPixelColor(uint16_t pixelIndex) const;
};

#endif // COLORFILLANIMATION_H

