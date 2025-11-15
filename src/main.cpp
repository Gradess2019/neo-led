#include <Arduino.h>
#include "NeoLED.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3

// Create NeoController and NeoLoop
NeoController controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop neoLoop;

JsonDocument waveData;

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
    waveData[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    
    // Add control parameters via JSON
    waveData[JsonKeys::Animation::Controls::PLAY_RATE] = 0.5f;  // Half speed
    waveData[JsonKeys::Animation::Controls::LOOP] = false;      // Loop the animation
    waveData[JsonKeys::Animation::Controls::REVERSE] = false;   // Normal direction
    waveData[JsonKeys::Animation::Controls::BLEND_MODE] = "additive"; // Additive blending
    
    // Demonstrate runtime control changes
    Serial.println("Animation controls can be changed at runtime:");
    Serial.println("- Use controller.setPlayRate(handle, rate) to change speed");
    Serial.println("- Use controller.setLoop(handle, loop) to toggle looping");
    Serial.println("- Use controller.setReverse(handle, reverse) to toggle direction");
    Serial.println("- Use controller.setBlendMode(handle, mode) to change blending");
}

void loop() {
    neoLoop.update();

    // every 500 ms +- 250ms (random)
    static unsigned long lastAnimationPlayTime = 0;
    if (millis() - lastAnimationPlayTime > 1000) {
        // randomize playrate, random doesnt accept floats
        waveData[JsonKeys::Animation::Controls::PLAY_RATE] = random(1, 10) / 10.0f;  // Half speed
        waveData[JsonKeys::Animation::Controls::REVERSE] = random(0, 2) == 0;   // Normal direction
        // randomize color
        waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = random(0, 255);
        waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = random(0, 255);
        waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = random(0, 255);
        controller.play(AnimationType::Wave, waveData);
        lastAnimationPlayTime = millis();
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