#pragma once

// #include "Thunderbirds.h"

class Servo; // Forward declaration

// *********************************************************************
// Base class for all actors.
// *********************************************************************
class Actor {
public:
	Actor();
    virtual void start();
    virtual void monitor();      // optional, called every loop
    virtual bool running();
    virtual void attach(Servo& s);
    unsigned long currentMillis();
    virtual ~Actor();
    void freeze();
    static bool frozen;
    static int nextStep;
}; // End Actor

//bool Actor::frozen;
//int Actor::nextStep;

