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
    
    // Create animation data
    JsonDocument waveData;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    waveData[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 255;
    waveData[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    
    // Play wave animation
    NeoAnimationHandle waveHandle = controller.play(AnimationType::Wave, waveData);
    
    JsonDocument colorTransitionData;
    colorTransitionData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
    colorTransitionData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
    colorTransitionData[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;

    colorTransitionData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 255;
    colorTransitionData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 0;
    colorTransitionData[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 0;

    NeoAnimationHandle colorTransitionHandle = controller.play(AnimationType::ColorTransitionAnimation, colorTransitionData);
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