#include <Arduino.h>
#include <ArduinoJson.h>
#include "NeoLED.h"
#include "BluetoothModule/BleJsonBus.h"

// LED strip configuration
#define LED_PIN 3
#define LED_COUNT 8

// Create NeoController and NeoLoop
NeoController controller(LED_COUNT, LED_PIN, NEO_BGR + NEO_KHZ800);
NeoLoop neoLoop;

// Create BLE JSON Bus for Bluetooth communication
BleJsonBus bleBus("NeoLED");

// Create NeoJsonBus to handle JSON messages for NeoController
NeoJsonBus neoJsonBus;

// BLE JSON receive callback - forwards messages to NeoJsonBus
void onBleJsonReceive(JsonDocument& doc) {
    Serial.println("Received JSON over BLE, forwarding to NeoJsonBus");
    
    // Forward the message to NeoJsonBus
    bool processed = neoJsonBus.onMessage(doc);
    
    if (processed) {
        Serial.println("Message processed successfully by NeoJsonBus");
    } else {
        Serial.println("Warning: Message not processed (no controller registered?)");
    }
}

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("NeoLED Bluetooth Test Program");
    Serial.println("=============================");
    
    // Initialize NeoController
    neoLoop.registerController(&controller);
    neoLoop.begin();
    
    Serial.println("NeoController initialized!");
    Serial.print("Pin: ");
    Serial.println(LED_PIN);
    Serial.print("LEDs: ");
    Serial.println(LED_COUNT);
    
    // Register NeoController with NeoJsonBus
    neoJsonBus.start(&controller);
    Serial.println("NeoJsonBus connected to NeoController");
    
    // Initialize BLE JSON Bus
    delay(1000);
    Serial.println("Initializing BLE JSON Bus...");
    bleBus.start();
    
    // Register callback to forward BLE messages to NeoJsonBus
    bleBus.onReceive(onBleJsonReceive);
    Serial.println("BLE JSON Bus initialized and connected to NeoJsonBus");
    Serial.println("Device name: NeoLED (with unique suffix)");
    Serial.println("Ready to receive JSON commands over Bluetooth!");
    Serial.println();
    
    // Test ColorFillAnimation with default palette
    StaticJsonDocument<256> testData;
    NeoAnimationHandle colorFillHandle = controller.play(AnimationType::ColorFill, testData);
    if (colorFillHandle.isValid()) {
        Serial.println("ColorFillAnimation started successfully with default palette!");
    } else {
        Serial.println("Warning: Failed to start ColorFillAnimation");
    }
}

void loop() {
    neoLoop.update();
    
    static unsigned long lastLog = 0;
    if (millis() - lastLog > 10000) {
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