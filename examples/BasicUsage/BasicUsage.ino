#include <Arduino.h>
#include <ArduinoJson.h>
#include "NeoLED.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3
#define MAX_PIXELS 256

// Create NeoController and NeoLoop with template parameters
NeoController<MAX_PIXELS> controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop<MAX_PIXELS> neoLoop;

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    delay(2000); // Give time for serial to initialize
    Serial.println("NeoLED Animation Blending Demo");
    
    // Register controller with NeoLoop
    neoLoop.registerController(&controller);
    
    // Initialize NeoLoop (will also initialize registered controllers)
    neoLoop.begin();
    
    Serial.println("NeoController initialized!");
    Serial.print("Pin: ");
    Serial.println(LED_PIN);
    Serial.print("LEDs: ");
    Serial.println(LED_COUNT);
    
    // Create animation data
    JsonDocument waveData;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    
    // Play wave animation
    NeoAnimationHandle waveHandle = controller.play(AnimationType::Wave, waveData);
    
    if (waveHandle.isValid()) {
        Serial.println("Wave animation started!");
        Serial.println("Animation should create a green wave effect across the LEDs");
    } else {
        Serial.println("Failed to start wave animation!");
    }
    
    // Wait a bit, then add a color transition animation
    delay(3000);
    
    JsonDocument colorData;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 0;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 0;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 255;
    
    NeoAnimationHandle colorHandle = controller.play(AnimationType::ColorTransitionAnimation, colorData);
    
    if (colorHandle.isValid()) {
        Serial.println("Color transition animation added!");
        Serial.println("Now you should see both animations blending together");
    } else {
        Serial.println("Failed to start color transition animation!");
    }
}

void loop() {
    // Update NeoLoop (automatically updates all registered controllers)
    neoLoop.update();
    
    // Print status every 2 seconds
    static unsigned long lastLog = 0;
    if (millis() - lastLog > 2000) {
        Serial.print("NeoController running - LEDs: ");
        Serial.print(LED_COUNT);
        Serial.print(", Pin: ");
        Serial.print(LED_PIN);
        Serial.print(", FPS: ");
        Serial.print(neoLoop.getFPS());
        Serial.print(", Controller Initialized: ");
        Serial.println(controller.isInitialized());
        lastLog = millis();
    }
    
    // Small delay to prevent CPU overload
    delay(5);
}