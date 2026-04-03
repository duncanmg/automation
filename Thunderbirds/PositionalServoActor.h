#pragma once
#include "Servo.h"
#include "Actor.h"
#include "Timer.h"
#include "Thunderbirds.h"

// *********************************************************************
// Class to move the arm of a positional servo in steps to a new position.
// *********************************************************************
class PositionalServoActor : public Actor {
  public:
    PositionalServoActor();
    void attach(int pin);
  
   /* addStep */
    void addStep(unsigned long whenMs, int target, int step);

   /* monitor */
    void monitor();

   bool running;

   private:
       Servo* servo;

   struct details { unsigned long whenMs; int target; int step; };
   int numSteps;
   int target = 0;
   int step;
   int position = 0;

   Timer *timer;
   static const int MAX_STEPS = 10;
   details stepDetails[MAX_STEPS] = {};
   unsigned long stopAtMs;
   bool direction;

   void startServo();
   void moveServo();
 
}; // End of PositionalServoActor

