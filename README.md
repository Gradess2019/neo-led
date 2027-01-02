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

#### Reveal animations (SweepReveal, TilesReveal, SunriseReveal)

One-shot startup effects. A reveal draws a **brightness mask** (black = hidden, white = fully
shown); play it with blend mode `multiply` on top of a steady base layer. When the reveal
ends its mask is all white and its slot is freed, so the base alone stays, with no gap frame.
Loop and reverse are ignored. Fades use a cubic ease-in-out curve.

```cpp
// Base: steady white in slot 0 (ColorFill never ends)
JsonDocument base;
JsonObject white = base[JsonKeys::Animation::ColorFill::COLORS].to<JsonArray>().add<JsonObject>();
white[JsonKeys::Color::RED] = 255; white[JsonKeys::Color::GREEN] = 255; white[JsonKeys::Color::BLUE] = 255;
controller.playAt(0, AnimationType::ColorFill, base);

// Reveal mask in slot 1
JsonDocument reveal;
reveal[JsonKeys::Animation::Controls::BLEND_MODE] = BlendModeStrings::MULTIPLY;
reveal[JsonKeys::Animation::Reveal::DURATION] = 2.5;
reveal[JsonKeys::Animation::TilesReveal::TILE_SIZE] = 5;
controller.playAt(1, AnimationType::TilesReveal, reveal);
```

| Type | Key | Meaning | Default |
|---|---|---|---|
| all | `duration` | seconds until fully revealed | 2.5 |
| `SweepReveal` | `fade` | seconds one LED takes to fade in; LEDs start one after another, first to last | 0.8 |
| `TilesReveal` | `fade` | seconds one tile takes to fade in | 0.9 |
| `TilesReveal` | `tileSize` | LEDs per tile (consecutive) | 5 |
| `TilesReveal` | `jitter` | 0..1, how far tile starts stray from an even spread | 0.5 |
| `TilesReveal` | `seed` | tile order seed; 0 = hardware RNG (new order each boot) | 0 |
| `SunriseReveal` | `startColor` | `{r, g, b}` at the start (dim amber) | 40, 12, 0 |
| `SunriseReveal` | `midColor` | `{r, g, b}` halfway (warm white) | 255, 150, 60 |
| `SunriseReveal` | `endColor` | `{r, g, b}` at the end; the base's color | 255, 255, 255 |

`SunriseReveal` has colors of its own. Over a base that isn't white, play it with blend mode `replace` and
give it the base's color as `endColor`; as a `multiply` mask its amber would turn black on a blue base:

```cpp
reveal[JsonKeys::Animation::Controls::BLEND_MODE] = BlendModeStrings::REPLACE;
JsonObject end = reveal[JsonKeys::Animation::SunriseReveal::END_COLOR].to<JsonObject>();
end[JsonKeys::Color::RED] = 0; end[JsonKeys::Color::GREEN] = 0; end[JsonKeys::Color::BLUE] = 255;
controller.playAt(1, AnimationType::SunriseReveal, reveal);
```

RAM: each type has a pool of `NEO_POOL_SIZE_PER_TYPE` instances; `TilesReveal` keeps a
`uint16_t[NEO_MAX_PIXELS]` start table per instance.

#### Leaving animations out

Build flags leave out animations you don't use, to save flash and RAM (about 7 KB of flash for all three):
`-D NEO_COLOR_TRANSITION=0`, `-D NEO_WAVE=0`, `-D NEO_TWINKLE=0`. Playing one that is left out does nothing and
returns an invalid handle.

## Blend Modes

### Additive Blending
Colors are added together and clamped to maximum values. Great for bright, energetic effects.

### Multiply Blending
Colors are multiplied per channel using 8-bit integer math. Creates darker, more subtle blending effects.

### Replace Blending
The layer covers everything below it while it plays. When it ends, the layers below show again.

## Output Level

`controller.setOutputLevel(0.5)` dims the whole strip to half its power, whatever is playing; 1 is full power
and the default. It is applied after the gamma correction and rounded once, so even `1 / 255.0` still
lights white LEDs. The level is the LEDs' real power: for a brightness slider, convert it to what the eye sees.

## Tests

`tests/run.sh` runs the animations on a computer with a pretend strip, without a board. It needs `g++` and
GoogleTest (`libgtest-dev` on Debian). The first run downloads ArduinoJson.
Extra build flags go in `FLAGS`, such as `FLAGS=-DNEO_WAVE=0 tests/run.sh`.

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