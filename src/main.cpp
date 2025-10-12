#include <Arduino.h>
#include "NeoLoop.h"

// Create NeoLoop component
NeoLoop neoLoop;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("NeoLED Basic Demo");
  
  // Initialize the NeoLoop
  neoLoop.begin();
  
  Serial.println("NeoLoop initialized!");
}

void loop() {
  // Update the NeoLoop (calculates delta time)
  neoLoop.update();
  
  // Print FPS every 5 seconds
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    Serial.print("FPS: ");
    Serial.println(neoLoop.getFPS());
    Serial.print("Delta Time: ");
    Serial.println(neoLoop.getDeltaTime());
    lastPrint = millis();
  }
  
  // Small delay to prevent overwhelming the system
  delay(30);
}
