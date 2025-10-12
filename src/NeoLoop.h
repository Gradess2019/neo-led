#ifndef NEOLOOP_H
#define NEOLOOP_H

#include <Arduino.h>

class NeoLoop {
private:
    unsigned long lastUpdateTime;
    float deltaTime;
    bool isInitialized;
    
public:
    NeoLoop();
    ~NeoLoop();
    
    void begin();
    void update();
    
    float getDeltaTime() const { return deltaTime; }
    float getFPS() const;
    bool isReady() const { return isInitialized; }
};

#endif // NEOLOOP_H
