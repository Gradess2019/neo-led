/*
  NeoLED Custom Controller Example
  
  This example demonstrates how to extend NeoController and NeoLoop classes
  to create custom functionality.
  
  Features demonstrated:
  - Extending NeoController with custom behavior
  - Extending NeoLoop with custom update logic
  - Overriding virtual methods for custom functionality
  - Adding custom properties and methods
  
  Hardware Requirements:
  - Arduino-compatible board (ESP32, Arduino Uno, etc.)
  - WS2812B LED strip connected to a digital pin
  
  Wiring:
  - LED strip VCC to 5V (or 3.3V for some boards)
  - LED strip GND to GND
  - LED strip DIN to digital pin (change LED_PIN below)
  
  This example is part of the NeoLED library.
  https://github.com/gradess/NeoLED
*/

#include <NeoLED.h>

// Configuration
#define LED_PIN 2
#define LED_COUNT 30
#define LED_TYPE NEO_GRB + NEO_KHZ800

// Custom NeoController with additional functionality
class CustomNeoController : public NeoController {
public:
    CustomNeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
        : NeoController(numPixels, pin, type), brightness(255), autoBrightness(false) {
    }
    
    // Override begin() to add custom initialization
    virtual void begin() override {
        NeoController::begin(); // Call parent implementation
        Serial.println("Custom controller initialized with enhanced features!");
    }
    
    // Override update() to add custom behavior
    virtual void update(float deltaTime) override {
        // Custom brightness control
        if (autoBrightness) {
            adjustBrightness();
        }
        
        // Call parent update
        NeoController::update(deltaTime);
    }
    
    // Override play() to add custom logging
    virtual void play() override {
        NeoController::play();
        Serial.print("Custom controller started animation: ");
        Serial.println((int)getCurrentAnimationType());
    }
    
    // Custom methods
    void setBrightness(uint8_t brightness) {
        this->brightness = brightness;
        // Apply brightness to the strip
        for (int i = 0; i < strip.numPixels(); i++) {
            uint32_t color = strip.getPixelColor(i);
            uint8_t r = (color >> 16) & 0xFF;
            uint8_t g = (color >> 8) & 0xFF;
            uint8_t b = color & 0xFF;
            
            r = (r * brightness) / 255;
            g = (g * brightness) / 255;
            b = (b * brightness) / 255;
            
            strip.setPixelColor(i, strip.Color(r, g, b));
        }
        strip.show();
    }
    
    void enableAutoBrightness(bool enable) {
        autoBrightness = enable;
    }
    
    uint8_t getBrightness() const { return brightness; }
    bool isAutoBrightnessEnabled() const { return autoBrightness; }

protected:
    uint8_t brightness;
    bool autoBrightness;
    
    void adjustBrightness() {
        // Simple auto-brightness based on time of day simulation
        static unsigned long lastAdjust = 0;
        if (millis() - lastAdjust > 1000) { // Adjust every second
            // Simulate day/night cycle
            float timeOfDay = (millis() / 10000.0f) % 24.0f; // 10 seconds = 1 hour
            uint8_t newBrightness;
            
            if (timeOfDay < 6.0f || timeOfDay > 18.0f) {
                newBrightness = 50; // Night time - dim
            } else if (timeOfDay < 8.0f || timeOfDay > 16.0f) {
                newBrightness = 150; // Dawn/dusk - medium
            } else {
                newBrightness = 255; // Day time - bright
            }
            
            if (newBrightness != brightness) {
                setBrightness(newBrightness);
                Serial.print("Auto-brightness adjusted to: ");
                Serial.println(brightness);
            }
            lastAdjust = millis();
        }
    }
};

// Custom NeoLoop with enhanced functionality
class CustomNeoLoop : public NeoLoop {
public:
    CustomNeoLoop() : NeoLoop(), frameCount(0), lastStatsTime(0) {
    }
    
    // Override begin() to add custom initialization
    virtual void begin() override {
        NeoLoop::begin();
        Serial.println("Custom loop initialized with enhanced monitoring!");
    }
    
    // Override update() to add custom behavior
    virtual void update() override {
        frameCount++;
        
        // Call parent update
        NeoLoop::update();
        
        // Custom statistics every 5 seconds
        if (millis() - lastStatsTime > 5000) {
            printStatistics();
            lastStatsTime = millis();
        }
    }
    
    // Override registerController to add custom logging
    virtual void registerController(NeoController* controller) override {
        NeoLoop::registerController(controller);
        Serial.print("Custom loop registered controller. Total: ");
        Serial.println(controllerCount);
    }
    
    // Custom methods
    unsigned long getFrameCount() const { return frameCount; }
    float getAverageFPS() const {
        if (frameCount > 0) {
            return frameCount / (millis() / 1000.0f);
        }
        return 0.0f;
    }

protected:
    unsigned long frameCount;
    unsigned long lastStatsTime;
    
    void printStatistics() {
        Serial.println("=== Custom Loop Statistics ===");
        Serial.print("Frame Count: ");
        Serial.println(frameCount);
        Serial.print("Average FPS: ");
        Serial.println(getAverageFPS());
        Serial.print("Current FPS: ");
        Serial.println(getFPS());
        Serial.print("Controllers: ");
        Serial.println(controllerCount);
        Serial.println("=============================");
    }
};

// Create custom instances
CustomNeoController customController(LED_COUNT, LED_PIN, LED_TYPE);
CustomNeoLoop customLoop;

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("NeoLED Custom Controller Example");
    Serial.println("Demonstrating class extension capabilities");
    
    // Register controller with custom loop
    customLoop.registerController(&customController);
    
    // Initialize custom loop
    customLoop.begin();
    
    // Configure custom controller
    customController.setAnimation(AnimationType::ColorTransitionAnimation);
    customController.setPlayRate(0.5f);
    customController.setLoop(true);
    customController.enableAutoBrightness(true);
    
    // Configure animation with JSON
    JsonDocument doc;
    doc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
    doc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
    doc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;
    
    doc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 0;
    doc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 255;
    doc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 0;
    
    customController.setAnimationData(doc);
    customController.play();
    
    Serial.println("Custom controller setup complete!");
}

void loop() {
    // Update custom loop (handles all registered controllers)
    customLoop.update();
    
    // Example: Toggle auto-brightness every 10 seconds
    static unsigned long lastToggle = 0;
    if (millis() - lastToggle > 10000) {
        bool currentState = customController.isAutoBrightnessEnabled();
        customController.enableAutoBrightness(!currentState);
        Serial.print("Auto-brightness ");
        Serial.println(currentState ? "disabled" : "enabled");
        lastToggle = millis();
    }
    
    // Small delay to prevent CPU overload
    delay(5);
}
