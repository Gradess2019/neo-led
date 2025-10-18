#include <Arduino.h>
#include "NeoLED.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3

// Create NeoController and NeoLoop
NeoController controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop neoLoop;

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
    JsonDocument waveData;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    
    // Add control parameters via JSON
    waveData[JsonKeys::Animation::Controls::PLAY_RATE] = 0.25f;  // Half speed
    waveData[JsonKeys::Animation::Controls::LOOP] = true;      // Loop the animation
    waveData[JsonKeys::Animation::Controls::REVERSE] = true;   // Normal direction
    waveData[JsonKeys::Animation::Controls::BLEND_MODE] = "additive"; // Additive blending

    JsonDocument waveData2;
    waveData2[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 255;
    waveData2[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 0;
    waveData2[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
    waveData2[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    
    // Add control parameters via JSON
    waveData2[JsonKeys::Animation::Controls::PLAY_RATE] = 0.25f;  // Half speed
    waveData2[JsonKeys::Animation::Controls::LOOP] = true;      // Loop the animation
    waveData2[JsonKeys::Animation::Controls::REVERSE] = false;   // Normal direction
    waveData2[JsonKeys::Animation::Controls::BLEND_MODE] = "additive"; // Additive blending

    // create waveData3
    JsonDocument waveData3;
    waveData3[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    waveData3[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 0;
    waveData3[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 255;
    waveData3[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    
    // Add control parameters via JSON
    waveData3[JsonKeys::Animation::Controls::PLAY_RATE] = 0.75f;  // Half speed
    waveData3[JsonKeys::Animation::Controls::LOOP] = true;      // Loop the animation
    waveData3[JsonKeys::Animation::Controls::REVERSE] = true;   // Normal direction
    waveData3[JsonKeys::Animation::Controls::BLEND_MODE] = "additive"; // Additive blending

    // Play wave animation
    NeoAnimationHandle waveHandle = controller.play(AnimationType::Wave, waveData);
    NeoAnimationHandle waveHandle2 = controller.play(AnimationType::Wave, waveData2);
    NeoAnimationHandle waveHandle3 = controller.play(AnimationType::Wave, waveData3);
    // JsonDocument colorTransitionData;
    // colorTransitionData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
    // colorTransitionData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
    // colorTransitionData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;

    // colorTransitionData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 0;
    // colorTransitionData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 0;
    // colorTransitionData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 255;

    // // Add control parameters for color transition
    // colorTransitionData[JsonKeys::Animation::Controls::PLAY_RATE] = 0.1f;   // Double speed
    // colorTransitionData[JsonKeys::Animation::Controls::LOOP] = true;        // Loop the animation
    // colorTransitionData[JsonKeys::Animation::Controls::REVERSE] = true;     // Reverse direction
    // colorTransitionData[JsonKeys::Animation::Controls::BLEND_MODE] = "additive"; // Multiply blending

    // NeoAnimationHandle colorTransitionHandle = controller.play(AnimationType::ColorTransitionAnimation, colorTransitionData);
    
    // Demonstrate runtime control changes
    Serial.println("Animation controls can be changed at runtime:");
    Serial.println("- Use controller.setPlayRate(handle, rate) to change speed");
    Serial.println("- Use controller.setLoop(handle, loop) to toggle looping");
    Serial.println("- Use controller.setReverse(handle, reverse) to toggle direction");
    Serial.println("- Use controller.setBlendMode(handle, mode) to change blending");
}

void loop() {
    neoLoop.update();
    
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