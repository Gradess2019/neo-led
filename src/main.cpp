#include <Arduino.h>
#include "NeoLED.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 8

// Create NeoController and NeoLoop
NeoController controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop neoLoop;

JsonDocument waveData;
NeoAnimationHandle animationHandle;

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("NeoLED Test Program");
    
    neoLoop.registerController(&controller);
    neoLoop.begin();
    
    Serial.println("NeoController initialized!");
    Serial.print("Pin: ");
    Serial.println(LED_PIN);
    Serial.print("LEDs: ");
    Serial.println(LED_COUNT);
    
    // Create animation data with control parameters
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 0;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 255;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 3; // Wave length with smooth ease-in-out
    
    // Add control parameters via JSON
    waveData[JsonKeys::Animation::Controls::PLAY_RATE] = 0.5f;  // Half speed
    waveData[JsonKeys::Animation::Controls::LOOP] = true;      // Loop the animation
    waveData[JsonKeys::Animation::Controls::REVERSE] = false;   // Normal direction
    waveData[JsonKeys::Animation::Controls::BLEND_MODE] = "additive"; // Additive blending
    
    // Start a looping animation
    animationHandle = controller.play(AnimationType::Wave, waveData);
    if (animationHandle.isValid()) {
        Serial.println("Looping animation started successfully!");
    } else {
        Serial.println("Error: Failed to start animation");
    }
    
    // Demonstrate runtime control changes
    Serial.println("Animation controls can be changed at runtime:");
    Serial.println("- Use controller.updateData(handle, data) to update colors/properties");
    Serial.println("- Use controller.setPlayRate(handle, rate) to change speed");
    Serial.println("- Use controller.setLoop(handle, loop) to toggle looping");
    Serial.println("- Use controller.setReverse(handle, reverse) to toggle direction");
    Serial.println("- Use controller.setBlendMode(handle, mode) to change blending");
}

void loop() {
    neoLoop.update();

    // Update animation color every second without restarting
    static unsigned long lastColorUpdateTime = 0;
    if (millis() - lastColorUpdateTime > 1000) {
        // Randomize color
        waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = random(0, 255);
        waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = random(0, 255);
        waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = random(0, 255);
        
        // Update the animation data without interrupting it
        controller.updateData(animationHandle, waveData);
        lastColorUpdateTime = millis();
    }
    
    static unsigned long lastLog = 0;
    if (millis() - lastLog > 200000) {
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