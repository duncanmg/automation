#include "Actor.h"
#include "Servo.h"

extern unsigned long startMillis;
extern unsigned long millis();


// *********************************************************************
// Base class for all actors.
// *********************************************************************
Actor::Actor() {}

void Actor::start() {}
void Actor::monitor() {}
bool Actor::running() { return false; }
void Actor::attach(Servo& s) {}
unsigned long Actor::currentMillis() {
    return millis() - startMillis;
}
Actor::~Actor()
{
}
bool Actor::frozen = false;
int Actor::nextStep = 0;
void Actor::freeze() {
    if (!frozen) {
        frozen = true;
        nextStep = 0;
    }
}

