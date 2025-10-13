#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "Animations/ColorTransitionAnimation.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3

// Create NeoPixel object with ESP32-C3 compatible settings
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);

// Create color transition animation
ColorTransitionAnimation* colorAnim;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(2000); // Give time for serial to initialize
  Serial.println("NeoLED Test Program");
  
  // Initialize the LED strip
  strip.begin();
  strip.clear();
  strip.show();
  
  Serial.println("LED strip initialized!");
  Serial.print("Pin: ");
  Serial.println(LED_PIN);
  Serial.print("LEDs: ");
  Serial.println(LED_COUNT);
  
  // Initialize color transition animation
  colorAnim = new ColorTransitionAnimation();
  colorAnim->setStartColor(strip.Color(255, 0, 0));  // Red
  colorAnim->setEndColor(strip.Color(0, 0, 255));    // Blue
  colorAnim->begin();
  
  Serial.println("Color transition animation initialized!");
}

void loop() {
  // Update animation every 33ms for 30 FPS
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 33) {
    // Get current time in seconds with playrate adjustment
    float playRate = 0.05f;  // Play 4 times slower
    float currentTime = (millis() / 1000.0f) * playRate;
    
    // Update the color transition animation
    colorAnim->update(strip, currentTime);
    
    // Show the updated strip
    strip.show();
    
    lastUpdate = millis();
  }
  
  // Print status every 2 seconds
  static unsigned long lastLog = 0;
  if (millis() - lastLog > 2000) {
    Serial.print("Color transition running - LEDs: ");
    Serial.print(LED_COUNT);
    Serial.print(", Pin: ");
    Serial.print(LED_PIN);
    Serial.print(", Time: ");
    Serial.println(millis());
    lastLog = millis();
  }
  
  // Small delay to prevent CPU overload
  delay(5);
}
