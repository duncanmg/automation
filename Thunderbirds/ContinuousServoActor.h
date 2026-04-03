#pragma once
#include "Servo.h"
#include "Actor.h"
#include "Thunderbirds.h"

// ******************

// *********************************************************************
// Class to start a continuous servo and run it for a given number of ms.
// *********************************************************************
class ContinuousServoActor : public Actor {
public:
    ContinuousServoActor();
    void attach(int pin);
    void addStep(unsigned long whenMs, int vector, unsigned long durationMs);
    void monitor();
    bool running;

private:
    Servo* servo;
    struct details {
        unsigned long whenMs;
        int vector;
        unsigned long durationMs;
    };
    int numSteps;
    static const int MAX_STEPS = 10;
    details stepDetails[MAX_STEPS] = {};
    unsigned long stopAtMs;

    void startServo();

    void stopServo();
}; // End of ContinuousServoActor

