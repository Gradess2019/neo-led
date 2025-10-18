#ifndef NEOBUFFER_H
#define NEOBUFFER_H

#include <Arduino.h>
#include "NeoLED/NeoConstants.h"

class NeoBuffer {
public:
    NeoBuffer();
    virtual ~NeoBuffer();

    void begin(uint16_t pixelCount);
    void setSize(uint16_t pixelCount);
    void clear();
    void setPixel(uint16_t index, uint32_t color);
    uint32_t getPixel(uint16_t index) const;
    void copyFrom(const NeoBuffer& other);
    
    uint16_t getPixelCount() const { return pixelCount; }
    uint32_t* getBuffer() { return colorBuffer; }
    const uint32_t* getBuffer() const { return colorBuffer; }

private:
    uint32_t colorBuffer[NEO_MAX_PIXELS];
    uint16_t pixelCount;
    bool isInitialized;
};

#endif // NEOBUFFER_H
