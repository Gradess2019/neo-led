#include <Arduino.h>

// Default Arduino program
// Blink the built-in LED

void setup() {
  // Initialize digital pin 8 as an output
  pinMode(8, OUTPUT);
  
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("Arduino program started!");
  Serial.print("8 pin: ");
  Serial.println(8);
}

void loop() {
  // Turn the LED on
  digitalWrite(8, HIGH);
  Serial.print("LED ON (pin ");
  Serial.print(8);
  Serial.println(")");
  delay(1000);
  
  // Turn the LED off
  digitalWrite(8, LOW);
  Serial.print("LED OFF (pin ");
  Serial.print(8);
  Serial.println(")");
  delay(1000);
}
