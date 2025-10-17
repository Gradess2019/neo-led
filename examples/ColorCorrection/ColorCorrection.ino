#include <Arduino.h>
#include "NeoLED.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3

// Create NeoController and NeoLoop
NeoController controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop neoLoop;

// Create custom color correction instances
NeoSimpleColorCorrection redBoost(255, 200, 255);  // Reduce green by ~22%
NeoSimpleColorCorrection blueBoost(255, 255, 200); // Reduce blue by ~22%

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("NeoLED Color Correction Example");
    
    neoLoop.registerController(&controller);
    neoLoop.begin();
    
    Serial.println("NeoController initialized!");
    Serial.print("Pin: ");
    Serial.println(LED_PIN);
    Serial.print("LEDs: ");
    Serial.println(LED_COUNT);
    
    // Set up wave animation data with white color
    JsonDocument waveData;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 255;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 1;
    
    // Play wave animation
    NeoAnimationHandle waveHandle = controller.play(AnimationType::Wave, waveData);
    
    if (waveHandle.isValid()) {
        Serial.println("Wave animation started!");
        Serial.println("Animation should create a white wave effect across the LEDs");
    } else {
        Serial.println("Failed to start wave animation!");
    }
}

void loop() {
    neoLoop.update();
    
    static unsigned long lastLog = 0;
    static unsigned long lastCorrectionChange = 0;
    static bool useRedBoost = false;
    
    // Change color correction every 5 seconds
    if (millis() - lastCorrectionChange > 5000) {
        if (useRedBoost) {
            controller.setColorCorrection(&redBoost);
            Serial.println("Applied red boost correction (reduced green)");
        } else {
            controller.setColorCorrection(&blueBoost);
            Serial.println("Applied blue boost correction (reduced blue)");
        }
        useRedBoost = !useRedBoost;
        lastCorrectionChange = millis();
    }
    
    // Reset to default correction every 10 seconds
    if (millis() - lastCorrectionChange > 10000) {
        controller.resetColorCorrection();
        Serial.println("Reset to default color correction (no correction)");
        lastCorrectionChange = millis();
    }
    
    if (millis() - lastLog > 2000) {
        Serial.print("NeoController running - LEDs: ");
        Serial.print(LED_COUNT);
        Serial.print(", Pin: ");
        Serial.print(LED_PIN);
        Serial.print(", FPS: ");
        Serial.print(neoLoop.getFPS());
        Serial.println();
        lastLog = millis();
    }
    delay(5);
}
