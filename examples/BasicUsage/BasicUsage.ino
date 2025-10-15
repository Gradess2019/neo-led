/*
  NeoLED Basic Usage Example
  
  This example demonstrates how to use the NeoLED library to control
  LED strips with various animations and JSON configuration.
  
  Features demonstrated:
  - Color transition animations with JSON configuration
  - Wave animations with JSON configuration
  - Automatic animation switching every 5 seconds
  - Reverse direction toggling every 10 seconds
  
  Hardware Requirements:
  - Arduino-compatible board (ESP32, Arduino Uno, etc.)
  - WS2812B LED strip connected to a digital pin
  
  Wiring:
  - LED strip VCC to 5V (or 3.3V for some boards)
  - LED strip GND to GND
  - LED strip DIN to digital pin (change LED_PIN below)
  
  This example is part of the NeoLED library.
  https://github.com/gradess/NeoLED
*/

#include <NeoLED.h>

// Configuration
#define LED_PIN 2        // Digital pin connected to LED strip
#define LED_COUNT 30     // Number of LEDs in the strip
#define LED_TYPE NEO_GRB + NEO_KHZ800  // LED strip type

// Create NeoController instance
NeoController ledController(LED_COUNT, LED_PIN, LED_TYPE);

// Create NeoLoop for automatic updates
NeoLoop ledLoop;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("NeoLED Basic Usage Example");
  
  // Register controller with the loop
  ledLoop.registerController(&ledController);
  
  // Initialize the loop (this will also initialize the controller)
  ledLoop.begin();
  
  // Configure animation settings
  ledController.setPlayRate(1.0f);  // Normal speed
  ledController.setLoop(true);      // Loop the animation
  
  // Set up a color transition animation with JSON data
  ledController.setAnimation(AnimationType::ColorTransitionAnimation);
  
  // Configure color transition using JSON
  JsonDocument doc;
  doc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 255;
  doc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 0;
  doc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;
  
  doc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 0;
  doc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 255;
  doc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 0;
  
  ledController.setAnimationData(doc);
  
  // Start the animation
  ledController.play();
  
  Serial.println("Color transition animation started (Red to Green)!");
}

void loop() {
  // Update the LED loop (handles all registered controllers)
  ledLoop.update();
  
  // Print FPS every 5 seconds
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 5000) {
	Serial.print("FPS: ");
	Serial.println(ledLoop.getFPS());
	lastPrint = millis();
  }
  
  // Example: Change animation every 5 seconds
  static unsigned long lastAnimationChange = 0;
  static bool isColorTransition = true;
  
  if (millis() - lastAnimationChange > 5000) {
	if (isColorTransition) {
	  // Switch to wave animation with JSON configuration
	  Serial.println("Switching to wave animation...");
	  ledController.setAnimation(AnimationType::Wave);
	  
      // Configure wave animation using JSON
      JsonDocument waveDoc;
      waveDoc[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::RED] = 0;
      waveDoc[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::GREEN] = 0;
      waveDoc[JsonKeys::Animation::Wave::COLOR][JsonKeys::Color::BLUE] = 255;
      waveDoc[JsonKeys::Animation::Wave::LENGTH] = 3;  // Wave length of 3 pixels
	  
	  ledController.setAnimationData(waveDoc);
	  ledController.play();
	  Serial.println("Wave animation started (Blue wave, length 3)!");
	} else {
	  // Switch back to color transition with different colors
	  Serial.println("Switching to color transition animation...");
	  ledController.setAnimation(AnimationType::ColorTransitionAnimation);
	  
      // Configure different color transition using JSON
      JsonDocument colorDoc;
      colorDoc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::RED] = 0;
      colorDoc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::GREEN] = 255;
      colorDoc[JsonKeys::Animation::ColorTransition::START_COLOR][JsonKeys::Color::BLUE] = 0;
      
      colorDoc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::RED] = 255;
      colorDoc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::GREEN] = 0;
      colorDoc[JsonKeys::Animation::ColorTransition::END_COLOR][JsonKeys::Color::BLUE] = 255;
	  
	  ledController.setAnimationData(colorDoc);
	  ledController.play();
	  Serial.println("Color transition animation started (Green to Purple)!");
	}
	
	isColorTransition = !isColorTransition;
	lastAnimationChange = millis();
  }
  
  // Example: Toggle reverse direction every 10 seconds
  static unsigned long lastToggle = 0;
  if (millis() - lastToggle > 10000) {
	ledController.setReverse(!ledController.isReversed());
	Serial.print("Reverse mode: ");
	Serial.println(ledController.isReversed() ? "ON" : "OFF");
	lastToggle = millis();
  }
}
