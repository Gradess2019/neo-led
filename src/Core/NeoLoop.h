#ifndef NEOLOOP_H
#define NEOLOOP_H

#include <Arduino.h>

// Forward declaration
class NeoController;

class NeoLoop {
private:
    unsigned long lastUpdateTime;
    float deltaTime;
    bool isInitialized;
    
    // Simple array to store controller pointers
    static const int MAX_CONTROLLERS = 8;
    NeoController* controllers[MAX_CONTROLLERS];
    int controllerCount;
    
public:
    NeoLoop();
    ~NeoLoop();
    
    void begin();
    void update();
    
    void registerController(NeoController* controller);
    void unregisterController(NeoController* controller);
    
    float getDeltaTime() const { return deltaTime; }
    float getFPS() const;
    bool isReady() const { return isInitialized; }
};

#endif // NEOLOOP_H
