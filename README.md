# NeoLED (WORK IN PROGRESS)

A powerful and easy-to-use Arduino library for controlling WS2812B (NeoPixel) LED strips with smooth animations and effects.

## Features

- **Easy-to-use API** - Simple interface for controlling LED strips
- **Multiple Animation Types** - Color transitions, wave effects, and more
- **JSON Configuration** - Configure animations using JSON data
- **Loop Management** - Automatic update loop for multiple controllers
- **Performance Optimized** - Efficient memory usage and smooth animations
- **Cross-Platform** - Works with Arduino Uno, ESP32, and other compatible boards

## Supported Hardware

- WS2812B LED strips (NeoPixels)
- Arduino Uno/Nano
- ESP32/ESP32-C3
- Other Arduino-compatible boards

## Installation

### Using Arduino IDE Library Manager
1. Open Arduino IDE
2. Go to Tools → Manage Libraries
3. Search for "NeoLED"
4. Click Install

### Manual Installation
1. Download the latest release from GitHub
2. Extract the ZIP file
3. Copy the NeoLED folder to your Arduino libraries directory
4. Restart Arduino IDE

### Using PlatformIO
Add to your `platformio.ini`:
```ini
lib_deps = 
    gradess/NeoLED
```

## Dependencies

- [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel) ^1.15.1
- [ArduinoJson](https://github.com/bblanchon/ArduinoJson) ^7.4.2

## Quick Start

```cpp
#include <NeoLED.h>

// Create controller for 30 LEDs on pin 2
NeoController ledController(30, 2, NEO_GRB + NEO_KHZ800);

// Create loop for automatic updates
NeoLoop ledLoop;

void setup() {
  // Register controller with loop
  ledLoop.registerController(&ledController);
  ledLoop.begin();
  
  // Set animation and start
  ledController.setAnimation(AnimationType::ColorTransitionAnimation);
  ledController.play();
}

void loop() {
  // Update all registered controllers
  ledLoop.update();
}
```

## API Reference

### NeoController

Main class for controlling LED strips.

#### Constructor
```cpp
NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type = NEO_GRB + NEO_KHZ800)
```

#### Methods
- `void begin()` - Initialize the LED strip
- `void update(float deltaTime)` - Update animation (called automatically by NeoLoop)
- `void setAnimation(AnimationType type)` - Set the current animation
- `void setPlayRate(float rate)` - Set animation speed (1.0 = normal)
- `void setLoop(bool loop)` - Enable/disable looping
- `void setReverse(bool reverse)` - Enable/disable reverse playback
- `void play()` - Start animation
- `void pause()` - Pause animation
- `void stop()` - Stop and clear animation
- `void finish()` - Complete current animation

### NeoLoop

Manages multiple controllers and provides automatic updates.

#### Methods
- `void begin()` - Initialize the loop
- `void update()` - Update all registered controllers
- `void registerController(NeoController* controller)` - Add a controller
- `void unregisterController(NeoController* controller)` - Remove a controller
- `float getFPS()` - Get current update rate

## Animation Types

### ColorTransitionAnimation
Smoothly transitions between two colors across all LEDs.

```cpp
// Set start and end colors
ledController.setAnimation(AnimationType::ColorTransitionAnimation);
// Configure via JSON (see JSON Configuration section)
```

### WaveAnimation
Creates a traveling wave effect across the LED strip.

```cpp
ledController.setAnimation(AnimationType::Wave);
// Configure wave color and length via JSON
```

## JSON Configuration

Configure animations using JSON data:

```cpp
#include <ArduinoJson.h>

JsonDocument doc;

// Color transition configuration
doc["startColor"]["r"] = 255;
doc["startColor"]["g"] = 0;
doc["startColor"]["b"] = 0;

doc["endColor"]["r"] = 0;
doc["endColor"]["g"] = 255;
doc["endColor"]["b"] = 0;

ledController.setAnimationData(doc);
```

### Wave Animation JSON
```cpp
JsonDocument doc;

// Wave configuration
doc["color"]["r"] = 0;
doc["color"]["g"] = 0;
doc["color"]["b"] = 255;
doc["length"] = 5;  // Wave length in pixels
```

## Examples

See the `examples/` directory for complete examples:

- **BasicUsage** - Simple color transition and wave animations with JSON configuration
- **CustomController** - Demonstrates extending NeoController and NeoLoop classes
- More examples coming soon!

## Extensibility

The NeoLED library is designed for maximum extensibility:

### **Extending Animations**
Create custom animations by extending `BaseAnimation`:

```cpp
class MyCustomAnimation : public BaseAnimation {
public:
    MyCustomAnimation() : BaseAnimation(2.0f) {} // 2 second duration
    
    virtual void update(Adafruit_NeoPixel& strip, float currentTime) override {
        // Your custom animation logic here
    }
    
    virtual void setData(JsonDocument& data) override {
        // Handle custom JSON configuration
    }
};
```

### **Extending Controllers**
Create custom controllers by extending `NeoController`:

```cpp
class MyCustomController : public NeoController {
public:
    MyCustomController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
        : NeoController(numPixels, pin, type) {}
    
    virtual void update(float deltaTime) override {
        // Add custom behavior before/after parent update
        NeoController::update(deltaTime);
    }
    
    // Add custom methods and properties
    void setCustomProperty(int value) { /* ... */ }
};
```

### **Extending Loops**
Create custom loops by extending `NeoLoop`:

```cpp
class MyCustomLoop : public NeoLoop {
public:
    virtual void update() override {
        // Add custom behavior before/after parent update
        NeoLoop::update();
    }
    
    // Add custom monitoring, logging, etc.
};
```

## Performance Tips

1. **Use NeoLoop** - Automatic updates are more efficient than manual calls
2. **Limit Controllers** - NeoLoop supports up to 8 controllers by default
3. **Optimize Update Rate** - Higher FPS = smoother animations but more CPU usage
4. **Memory Management** - The library uses static allocation for better performance

## Troubleshooting

### Common Issues

**LEDs not lighting up:**
- Check wiring (VCC, GND, DIN)
- Verify pin number in constructor
- Ensure power supply can handle LED current

**Flickering or incorrect colors:**
- Check LED type parameter (NEO_GRB vs NEO_RGB)
- Verify power supply stability
- Try different pin (some pins have restrictions)

**Low performance:**
- Reduce number of LEDs
- Lower update frequency
- Use more powerful microcontroller

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## License

This library is licensed under the MIT License. See LICENSE file for details.

## Changelog

### Version 1.0.0
- Initial release
- ColorTransitionAnimation
- WaveAnimation
- NeoLoop management system
- JSON configuration support

## Support

For support, please open an issue on GitHub or contact the maintainer.

---

**Made with ❤️ for the Arduino community**
