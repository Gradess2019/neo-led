# NeoLED Animation Blending System

A powerful Arduino library for creating and blending multiple LED animations on NeoPixel strips with real-time composition and no dynamic memory allocation.

## Features

- **Multi-Animation Blending**: Run up to 4 simultaneous animations with real-time blending
- **No Dynamic Memory**: Fixed-size pools and template-based buffers for embedded systems
- **Multiple Blend Modes**: Additive and multiply blending for different visual effects
- **Animation Handles**: Lightweight handles for managing individual animations
- **Template-Based**: Compile-time pixel count configuration for memory efficiency
- **Real-Time Performance**: Optimized for microcontrollers with integer-only math

## Architecture

### Core Components

- **NeoController**: Manages LED strip and animation pool
- **NeoLoop**: Handles delta time calculation and controller updates
- **NeoMixer**: Blends multiple animation outputs in real-time
- **NeoBuffer**: Fixed-size color buffer for animation rendering
- **NeoAnimationHandle**: Lightweight identifier for active animations

### Animation System

- **NeoAnimation**: Base class for all animations
- **ColorTransitionAnimation**: Smooth color transitions
- **WaveAnimation**: Moving wave effects with customizable length

## Quick Start

```cpp
#include "NeoLED.h"

#define LED_PIN 3
#define LED_COUNT 8
#define MAX_PIXELS 256

// Create controller and loop
NeoController<MAX_PIXELS> controller(LED_COUNT, LED_PIN);
NeoLoop<MAX_PIXELS> neoLoop;

void setup() {
    neoLoop.registerController(&controller);
    neoLoop.begin();
    
    // Create animation data
    JsonDocument waveData;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 2;
    
    // Play animation
    NeoAnimationHandle handle = controller.play(AnimationType::Wave, waveData);
}

void loop() {
    neoLoop.update();
    delay(5);
}
```

## API Reference

### NeoController

```cpp
template<uint16_t MAX_PIXELS = 256>
class NeoController {
public:
    NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type = NEO_GRB + NEO_KHZ800);
    
    void begin();
    void update(float deltaTime);
    
    // Animation management
    NeoAnimationHandle play(AnimationType type, JsonDocument& data);
    void stop(NeoAnimationHandle handle);
    void stopAll();
    
    // Strip configuration
    void setPin(uint8_t pin);
    void updateType(neoPixelType type);
    void updateLength(uint16_t numPixels);
};
```

### NeoLoop

```cpp
template<uint16_t MAX_PIXELS = 256>
class NeoLoop {
public:
    void begin();
    void update();
    
    void registerController(NeoController<MAX_PIXELS>* controller);
    void unregisterController(NeoController<MAX_PIXELS>* controller);
    
    float getDeltaTime() const;
    float getFPS() const;
};
```

### Animation Types

#### ColorTransitionAnimation

Smoothly transitions between two colors.

```cpp
JsonDocument data;
data[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
data[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
data[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;
data[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 0;
data[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 255;
data[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 0;

NeoAnimationHandle handle = controller.play(AnimationType::ColorTransitionAnimation, data);
```

#### WaveAnimation

Creates a moving wave effect across the LED strip.

```cpp
JsonDocument data;
data[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
data[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
data[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
data[JsonKeys::Animation::Wave::LENGTH] = 3; // Wave length in pixels

NeoAnimationHandle handle = controller.play(AnimationType::Wave, data);
```

## Blend Modes

### Additive Blending
Colors are added together and clamped to maximum values. Great for bright, energetic effects.

### Multiply Blending
Colors are multiplied per channel using 8-bit integer math. Creates darker, more subtle blending effects.

## Memory Management

The library uses a fixed-size pool architecture:

- **Animation Pool**: 4 simultaneous animations maximum
- **Buffer Templates**: Compile-time pixel count configuration
- **No Dynamic Allocation**: All memory allocated at compile time
- **Generation Tracking**: Prevents stale handle reuse

## Performance Considerations

- **Integer Math Only**: All blending uses 8-bit integer arithmetic
- **Template-Based**: Compile-time optimizations for specific pixel counts
- **Fixed Pools**: Predictable memory usage and performance
- **Real-Time Updates**: Optimized for 60+ FPS on microcontrollers

## Examples

See the `examples/` directory for complete working examples:

- **BasicUsage**: Simple single animation demonstration
- **CustomController**: Advanced multi-animation blending

## Requirements

- Arduino IDE 1.8.0 or later
- Adafruit NeoPixel library
- ArduinoJson library
- ESP32 or compatible microcontroller

## License

This library is released under the MIT License. See LICENSE file for details.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.