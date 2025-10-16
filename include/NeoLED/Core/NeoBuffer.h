#ifndef NEOBUFFER_H
#define NEOBUFFER_H

#include <Arduino.h>

template<uint16_t MAX_PIXELS>
class NeoBuffer {
public:
    NeoBuffer();
    virtual ~NeoBuffer();

    void begin(uint16_t pixelCount);
    void setSize(uint16_t pixelCount);
    void clear();
    void setPixel(uint16_t index, uint32_t color);
    uint32_t getPixel(uint16_t index) const;
    void copyFrom(const NeoBuffer<MAX_PIXELS>& other);
    
    uint16_t getPixelCount() const { return pixelCount; }
    uint32_t* getBuffer() { return colorBuffer; }
    const uint32_t* getBuffer() const { return colorBuffer; }

private:
    uint32_t colorBuffer[MAX_PIXELS];
    uint16_t pixelCount;
    bool isInitialized;
};

// Template implementation
template<uint16_t MAX_PIXELS>
NeoBuffer<MAX_PIXELS>::NeoBuffer() : pixelCount(0), isInitialized(false) {
    // Initialize buffer to black
    for (uint16_t i = 0; i < MAX_PIXELS; i++) {
        colorBuffer[i] = 0;
    }
}

template<uint16_t MAX_PIXELS>
NeoBuffer<MAX_PIXELS>::~NeoBuffer() {
    // Nothing to clean up
}

template<uint16_t MAX_PIXELS>
void NeoBuffer<MAX_PIXELS>::begin(uint16_t pixelCount) {
    if (pixelCount > MAX_PIXELS) {
        pixelCount = MAX_PIXELS;
    }
    this->pixelCount = pixelCount;
    isInitialized = true;
    clear();
}

template<uint16_t MAX_PIXELS>
void NeoBuffer<MAX_PIXELS>::setSize(uint16_t pixelCount) {
    if (pixelCount > MAX_PIXELS) {
        pixelCount = MAX_PIXELS;
    }
    this->pixelCount = pixelCount;
}

template<uint16_t MAX_PIXELS>
void NeoBuffer<MAX_PIXELS>::clear() {
    for (uint16_t i = 0; i < pixelCount; i++) {
        colorBuffer[i] = 0;
    }
}

template<uint16_t MAX_PIXELS>
void NeoBuffer<MAX_PIXELS>::setPixel(uint16_t index, uint32_t color) {
    if (index < pixelCount && isInitialized) {
        colorBuffer[index] = color;
    }
}

template<uint16_t MAX_PIXELS>
uint32_t NeoBuffer<MAX_PIXELS>::getPixel(uint16_t index) const {
    if (index < pixelCount && isInitialized) {
        return colorBuffer[index];
    }
    return 0;
}

template<uint16_t MAX_PIXELS>
void NeoBuffer<MAX_PIXELS>::copyFrom(const NeoBuffer<MAX_PIXELS>& other) {
    if (!isInitialized || !other.isInitialized) {
        return;
    }
    
    uint16_t copyCount = (pixelCount < other.pixelCount) ? pixelCount : other.pixelCount;
    for (uint16_t i = 0; i < copyCount; i++) {
        colorBuffer[i] = other.colorBuffer[i];
    }
}

#endif // NEOBUFFER_H
