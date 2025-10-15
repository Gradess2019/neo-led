#include <Arduino.h>
#include "NeoLED/Core/NeoController.h"
#include "NeoLED/Core/NeoLoop.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3

// Create NeoController and NeoLoop
NeoController controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop neoLoop;

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    delay(2000); // Give time for serial to initialize
    Serial.println("NeoLED Test Program");
    
    // Register controller with NeoLoop
    neoLoop.registerController(&controller);
    
    // Initialize NeoLoop (will also initialize registered controllers)
    neoLoop.begin();
    
    Serial.println("NeoController initialized!");
    Serial.print("Pin: ");
    Serial.println(LED_PIN);
    Serial.print("LEDs: ");
    Serial.println(LED_COUNT);
    
    // Set up wave animation
    controller.setAnimation(AnimationType::Wave);
    
    // Set wave properties using JSON
    JsonDocument doc;
    doc[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
    doc[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 255;
    doc[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 0;
    doc[JsonKeys::Animation::Wave::LENGTH] = 1; // Wave length with smooth ease-in-out
    controller.setAnimationData(doc);
    
    // Set playrate and start the animation
    controller.setPlayRate(0.5f);
    controller.setLoop(true);
    controller.setReverse(false);
    controller.play();
    
    Serial.println("Wave animation started!");
    Serial.println("Animation should create a green wave effect across the LEDs");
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
        Serial.print(", Playing: ");
        Serial.print(controller.isPlaying());
        Serial.print(", Current Time: ");
        Serial.print(controller.getCurrentTime());
        Serial.print(", Animation Type: ");
        Serial.println((int)controller.getCurrentAnimationType());
        lastLog = millis();
    }
    
    // Small delay to prevent CPU overload
    delay(5);
}