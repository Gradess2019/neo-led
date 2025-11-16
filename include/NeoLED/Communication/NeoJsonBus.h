#ifndef NEOJSONBUS_H
#define NEOJSONBUS_H

#include <Arduino.h>
#include <ArduinoJson.h>

// Forward declaration
class NeoController;

/**
 * @brief Transport-agnostic JSON bus for NeoController integration
 * 
 * This class receives JSON messages from transport layers (BLE, WiFi, Serial, etc.)
 * and forwards them to a registered NeoController. Transport layers handle their own
 * buffering and parsing, then call onMessage() with complete parsed JSON documents.
 */
class NeoJsonBus {
public:
    NeoJsonBus();
    ~NeoJsonBus() = default;

    /**
     * @brief Register a NeoController to receive JSON updates
     * @param controller Pointer to the NeoController instance
     */
    void start(NeoController* controller);

    /**
     * @brief Called by transport layers when a complete JSON message is ready
     * @param doc Parsed JsonDocument containing the message
     * @return true if message was processed, false if no controller registered
     */
    bool onMessage(JsonDocument& doc);

private:
    NeoController* controller;
};

#endif // NEOJSONBUS_H

