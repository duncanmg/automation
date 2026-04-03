#include "Servo.h"
#include "Actor.h"
#include "Thunderbirds.h"
#include "ContinuousServoActor.h"

// ******************

// *********************************************************************
// Class to start a continuous servo and run it for a given number of ms.
// *********************************************************************
ContinuousServoActor::ContinuousServoActor()
        : servo(nullptr), numSteps(0), stopAtMs(0), running(false) {
    }

    void ContinuousServoActor::attach(int pin) {
        servo->attach(pin);
        servo->write(stop());
    }

    /* addStep */
    void ContinuousServoActor::addStep(unsigned long whenMs, int vector, unsigned long durationMs) {
        details d = { whenMs, vector, durationMs };
        stepDetails[nextStep] = d;
        numSteps++;
    }

    /* monitor */
    void ContinuousServoActor::monitor() {
		// DEBUG_LOG("Monitor continuous servo nextStep=" + String(nextStep) + " numSteps=" + String(numSteps));
        if (nextStep >= numSteps) return;

        if (!running) startServo();
        else {
            stopServo();
        }
    }

	// Starts the servo if it's time to start it.
    void ContinuousServoActor::startServo() {
        struct details d = stepDetails[nextStep];
        // DEBUG_LOG("startServo currentMillis()=" + String(currentMillis()) + " d.whenMs=" + String(d.whenMs)); 
        if (currentMillis() > d.whenMs) {
            servo->write(d.vector);
            stopAtMs = currentMillis() + d.durationMs;
            running = true;
            DEBUG_LOG("Start continuous servo vector=" + String(d.vector));
        }
    }

	// Stops the servo if it's time to stop it.
    void ContinuousServoActor::stopServo() {
        struct details d = stepDetails[nextStep];
        if (currentMillis() > stopAtMs) {
            servo->write(stop());
            running = false;
            DEBUG_LOG("Stop continuous servo");
            nextStep++;
        }
    }
 // End of ContinuousServoActor
