#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 3

// Create NeoPixel object with ESP32-C3 compatible settings
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);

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
}

void loop() {
  // Color flow animation
  static unsigned long lastUpdate = 0;
  static int hue = 0;
  
  // Update every 33ms for 30 FPS
  if (millis() - lastUpdate > 33) {
    // Calculate RGB values from hue (0-360)
    int r, g, b;
    
    if (hue < 60) {
      // Red to Yellow
      r = 255;
      g = (hue * 255) / 60;
      b = 0;
    } else if (hue < 120) {
      // Yellow to Green
      r = 255 - ((hue - 60) * 255) / 60;
      g = 255;
      b = 0;
    } else if (hue < 180) {
      // Green to Cyan
      r = 0;
      g = 255;
      b = ((hue - 120) * 255) / 60;
    } else if (hue < 240) {
      // Cyan to Blue
      r = 0;
      g = 255 - ((hue - 180) * 255) / 60;
      b = 255;
    } else if (hue < 300) {
      // Blue to Magenta
      r = ((hue - 240) * 255) / 60;
      g = 0;
      b = 255;
    } else {
      // Magenta to Red
      r = 255;
      g = 0;
      b = 255 - ((hue - 300) * 255) / 60;
    }
    
    // Set all LEDs to the same color
    for (int i = 0; i < LED_COUNT; i++) {
      strip.setPixelColor(i, strip.Color(r, g, b));
    }
    
    // Update the strip
    strip.show();
    
    // Increment hue and wrap around
    hue = (hue + 2) % 360;
    lastUpdate = millis();
  }
  
  // Print status every 2 seconds
  static unsigned long lastLog = 0;
  if (millis() - lastLog > 2000) {
    Serial.print("Color flow running - LEDs: ");
    Serial.print(LED_COUNT);
    Serial.print(", Pin: ");
    Serial.print(LED_PIN);
    Serial.print(", Hue: ");
    Serial.print(hue);
    Serial.print("°, Time: ");
    Serial.println(millis());
    lastLog = millis();
  }
  
  // Small delay to prevent CPU overload
  delay(5);
}
