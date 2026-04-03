#include "Thunderbirds.h"
#include "Servo.h"
// *********************************************************************
// Class to move the arm of a positional servo in steps to a new position.
// *********************************************************************

    PositionalServoActor::PositionalServoActor()
        : servo(nullptr), numSteps(0), running(false) {
    }
    void PositionalServoActor::attach(int pin) {
        servo->attach(pin);
        servo->write(0);
        position = 0;
    }

    /* addStep */
    void PositionalServoActor::addStep(unsigned long whenMs, int target, int step) {
        details d = { whenMs, target, step };
        DEBUG_LOG("In addStep d.whenMs=" + String(d.whenMs));
        stepDetails[nextStep] = d;
        numSteps++;
    }

    /* monitor */
    void PositionalServoActor::monitor() {
        DEBUG_LOG("Monitor positional servo nextStep=" + String(nextStep));
        if (nextStep >= numSteps) return;
        DEBUG_LOG("Monitor positional servo running=" + String(running));
        if (!running) startServo();
        else {
            moveServo();
        }
    }

    Timer* timer = new Timer();

	// Starts the servo if it's time to start it.
    void PositionalServoActor::startServo() {
        struct details d = stepDetails[nextStep];
        DEBUG_LOG("Positional servo startServo currentMillis=" + String(currentMillis()) + " d.whenMs=" + String(d.whenMs));
        if (currentMillis() > d.whenMs) {
            running = true;
            direction = d.target >= position ? true : false;
            DEBUG_LOG("Started positional servo target=" + String(d.target));
            monitor();

        }
    }

	// Moves the servo one step if it's time to move it. If the target is reached, stops the servo.
    void PositionalServoActor::moveServo() {
        struct details d = stepDetails[nextStep];
        DEBUG_LOG("stopServo positional servo target=" + String(d.target) + " running " + String(running));
        
        if (!running) return;
        if (!timer->done()) return;
        
        DEBUG_LOG("stopServo positional servo. It's running and timer is done");
        if (direction == true) {
            if (position < target) {
                position = position + step;
                servo->write(position);
            }
            else {
                servo->write(target);
                running = false;
                DEBUG_LOG("Stop positional servo");
            }
        }
        else if (direction == false) {
            if (position > target) {
                position = position - step;
                servo->write(position);
            }
            else {
                servo->write(target);
                running = false;
                DEBUG_LOG("Stop positional servo");
            }
        }
        if (running) timer->start(100);
        return;
    }


