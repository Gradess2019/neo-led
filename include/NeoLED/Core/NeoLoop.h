#ifndef NEOLOOP_H
#define NEOLOOP_H

#include <Arduino.h>

// Forward declaration
class NeoController;

class NeoLoop {
public:
    NeoLoop();
    virtual ~NeoLoop();
    
    virtual void begin();
    virtual void update();
    
    virtual void registerController(NeoController* controller);
    virtual void unregisterController(NeoController* controller);
    
    float getDeltaTime() const { return deltaTime; }
    virtual float getFPS() const;
    bool isReady() const { return isInitialized; }

protected:
    unsigned long lastUpdateTime;
    float deltaTime;
    bool isInitialized;
    
    // Simple array to store controller pointers
    static const int MAX_CONTROLLERS = 8;
    NeoController* controllers[MAX_CONTROLLERS];
    int controllerCount;
};

#endif // NEOLOOP_H
