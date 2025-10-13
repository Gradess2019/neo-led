#include <Arduino.h>
#include "Core/NeoController.h"
#include "Core/NeoLoop.h"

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
    
    // Set up color transition animation
    controller.setAnimation(AnimationType::ColorTransitionAnimation);
    
    // Set colors for the animation using JSON
    JsonDocument doc;
    doc[AnimationJsonKeys::ColorTransitionAnimation::START_COLOR][AnimationJsonKeys::ColorKeys::RED] = 255;
    doc[AnimationJsonKeys::ColorTransitionAnimation::START_COLOR][AnimationJsonKeys::ColorKeys::GREEN] = 0;
    doc[AnimationJsonKeys::ColorTransitionAnimation::START_COLOR][AnimationJsonKeys::ColorKeys::BLUE] = 0;
    doc[AnimationJsonKeys::ColorTransitionAnimation::END_COLOR][AnimationJsonKeys::ColorKeys::RED] = 0;
    doc[AnimationJsonKeys::ColorTransitionAnimation::END_COLOR][AnimationJsonKeys::ColorKeys::GREEN] = 0;
    doc[AnimationJsonKeys::ColorTransitionAnimation::END_COLOR][AnimationJsonKeys::ColorKeys::BLUE] = 255;
    controller.setAnimationData(doc);
    
    // Set playrate and start the animation
    controller.setPlayRate(0.5f);  // Normal speed
    controller.setLoop(true);
    controller.play();
    
    Serial.println("Color transition animation started!");
    Serial.println("Animation should transition from Red to Blue over 1 second");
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