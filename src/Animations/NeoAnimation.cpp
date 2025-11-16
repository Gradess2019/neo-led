#include "NeoLED/Animations/NeoAnimation.h"
#include "NeoLED/NeoUtils.h"

NeoAnimation::NeoAnimation() : length(1.0f) {
    isInitialized = false;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    loopEnabled = false;
    reverseEnabled = false;
    blendMode = NeoBlendMode::ADDITIVE;
    pixelCount = 0;
}

NeoAnimation::NeoAnimation(float length) : length(length) {
    isInitialized = false;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    loopEnabled = false;
    reverseEnabled = false;
    blendMode = NeoBlendMode::ADDITIVE;
    pixelCount = 0;
}

NeoAnimation::~NeoAnimation() {
    // Nothing to clean up
}

void NeoAnimation::begin() {
    isInitialized = true;
}

void NeoAnimation::render(float deltaTime, NeoBuffer& outBuffer) {
    if (!isInitialized || !isActive) {
        return;
    }

    // Calculate time delta with playrate (convert deltaTime from ms to seconds)
    float timeDelta = (deltaTime / 1000.0f) * playRate;
    
    // Apply reverse direction if enabled
    if (reverseEnabled) {
        currentTime -= timeDelta;
        
        // Check if animation has gone before the start
        if (currentTime <= 0.0f) {
            currentTime = 0.0f;
            // Call finish to ensure first frame is applied
            finish(outBuffer);
            
            if (loopEnabled) {
                // Restart animation from end
                currentTime = length;
            } else {
                reset();
            }
            return;
        }
    } else {
        currentTime += timeDelta;
        
        // Check if animation has exceeded its length
        if (currentTime >= length) {
            // Call finish to ensure last frame is applied
            finish(outBuffer);
            
            if (loopEnabled) {
                // Restart animation from beginning
                currentTime = 0.0f;
            } else {
                reset();
            }
            return;
        }
    }

    // Update the animation - derived classes should override this
    updateAnimation(outBuffer);
}

void NeoAnimation::finish(NeoBuffer& outBuffer) {
    // Base implementation - does nothing
    // Derived classes should override this method to ensure final frame is applied
}

void NeoAnimation::play(uint16_t pixelCount, JsonDocument& data) {
    reset();

    this->pixelCount = pixelCount;
    this->setData(data);
    
    isActive = true;
}

void NeoAnimation::setData(JsonDocument& data) {
    // Parse control parameters from JSON (common to all animations)
    // This allows updateData to also update control parameters
    
    if (data.containsKey(JsonKeys::Animation::Controls::PLAY_RATE)) {
        setPlayRate(data[JsonKeys::Animation::Controls::PLAY_RATE].as<float>());
    }
    
    if (data.containsKey(JsonKeys::Animation::Controls::LOOP)) {
        setLoop(data[JsonKeys::Animation::Controls::LOOP].as<bool>());
    }
    
    if (data.containsKey(JsonKeys::Animation::Controls::REVERSE)) {
        setReverse(data[JsonKeys::Animation::Controls::REVERSE].as<bool>());
    }
    
    if (data.containsKey(JsonKeys::Animation::Controls::BLEND_MODE)) {
        const char* blendModeStr = data[JsonKeys::Animation::Controls::BLEND_MODE].as<const char*>();
        setBlendMode(NeoUtils::parseBlendMode(blendModeStr));
    }
    
    // Derived classes should override this method to handle their specific data
    // and call the base class setData to parse control parameters
}

void NeoAnimation::setPlayRate(float rate) {
    playRate = rate;
}

void NeoAnimation::setLoop(bool loop) {
    loopEnabled = loop;
}

void NeoAnimation::setReverse(bool reverse) {
    reverseEnabled = reverse;
    
    // If switching to reverse and not currently playing, start from the end
    if (reverse && !isActive) {
        currentTime = length;
    }
}

void NeoAnimation::setBlendMode(NeoBlendMode mode) {
    blendMode = mode;
}

void NeoAnimation::pause() {
    isActive = false;
}

void NeoAnimation::stop() {
    isActive = false;
    currentTime = 0.0f;
}

void NeoAnimation::reset() {
    isActive = false;
    currentTime = 0.0f;
}