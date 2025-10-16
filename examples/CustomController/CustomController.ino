#include <Arduino.h>
#include <ArduinoJson.h>
#include "NeoLED.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 8
#define MAX_PIXELS 256

// Create NeoController and NeoLoop with template parameters
NeoController<MAX_PIXELS> controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop<MAX_PIXELS> neoLoop;

// Animation handles for management
NeoAnimationHandle waveHandle;
NeoAnimationHandle colorHandle1;
NeoAnimationHandle colorHandle2;

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    delay(2000); // Give time for serial to initialize
    Serial.println("NeoLED Advanced Animation Blending Demo");
    
    // Register controller with NeoLoop
    neoLoop.registerController(&controller);
    
    // Initialize NeoLoop (will also initialize registered controllers)
    neoLoop.begin();
    
    Serial.println("NeoController initialized!");
    Serial.print("Pin: ");
    Serial.println(LED_PIN);
    Serial.print("LEDs: ");
    Serial.println(LED_COUNT);
    
    // Start with a wave animation
    startWaveAnimation();
    
    delay(2000);
    
    // Add first color transition
    startColorTransition1();
    
    delay(3000);
    
    // Add second color transition
    startColorTransition2();
}

void startWaveAnimation() {
    JsonDocument waveData;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 2; // Longer wave
    
    waveHandle = controller.play(AnimationType::Wave, waveData);
    
    if (waveHandle.isValid()) {
        Serial.println("Wave animation started!");
    } else {
        Serial.println("Failed to start wave animation!");
    }
}

void startColorTransition1() {
    JsonDocument colorData;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 0;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 0;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 255;
    
    colorHandle1 = controller.play(AnimationType::ColorTransitionAnimation, colorData);
    
    if (colorHandle1.isValid()) {
        Serial.println("First color transition animation added!");
    } else {
        Serial.println("Failed to start first color transition animation!");
    }
}

void startColorTransition2() {
    JsonDocument colorData;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 0;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 255;
    colorData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 255;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 255;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 255;
    colorData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 0;
    
    colorHandle2 = controller.play(AnimationType::ColorTransitionAnimation, colorData);
    
    if (colorHandle2.isValid()) {
        Serial.println("Second color transition animation added!");
        Serial.println("Now you should see all three animations blending together!");
    } else {
        Serial.println("Failed to start second color transition animation!");
    }
}

void loop() {
    // Update NeoLoop (automatically updates all registered controllers)
    neoLoop.update();
    
    // Print status every 3 seconds
    static unsigned long lastLog = 0;
    if (millis() - lastLog > 3000) {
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
    
    // Demo: Stop and restart animations periodically
    static unsigned long lastDemo = 0;
    static bool demoPhase = false;
    if (millis() - lastDemo > 10000) { // Every 10 seconds
        if (!demoPhase) {
            // Stop the first color transition
            controller.stop(colorHandle1);
            Serial.println("Stopped first color transition animation");
            demoPhase = true;
        } else {
            // Restart the first color transition
            startColorTransition1();
            Serial.println("Restarted first color transition animation");
            demoPhase = false;
        }
        lastDemo = millis();
    }
    
    // Small delay to prevent CPU overload
    delay(5);
}