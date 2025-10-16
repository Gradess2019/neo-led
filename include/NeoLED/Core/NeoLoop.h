#ifndef NEOLOOP_H
#define NEOLOOP_H

#include <Arduino.h>

// Forward declaration
template<uint16_t MAX_PIXELS> class NeoController;

template<uint16_t MAX_PIXELS = 256>
class NeoLoop {
public:
    NeoLoop();
    virtual ~NeoLoop();
    
    virtual void begin();
    virtual void update();
    
    virtual void registerController(NeoController<MAX_PIXELS>* controller);
    virtual void unregisterController(NeoController<MAX_PIXELS>* controller);
    
    float getDeltaTime() const { return deltaTime; }
    virtual float getFPS() const;
    bool isReady() const { return isInitialized; }

protected:
    unsigned long lastUpdateTime;
    float deltaTime;
    bool isInitialized;
    
    // Simple array to store controller pointers
    static const int MAX_CONTROLLERS = 8;
    NeoController<MAX_PIXELS>* controllers[MAX_CONTROLLERS];
    int controllerCount;
};

#endif // NEOLOOP_H
