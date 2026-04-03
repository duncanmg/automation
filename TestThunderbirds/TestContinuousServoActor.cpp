#include <thread>
#include "Thunderbirds.h"

bool ok(bool res, String msg);

ContinuousServoActor* servo;

void testCreateContinuousServoActor()
{
    std::cout << "Test: ContinuousServoActor can be created...\n";

try {
    servo = new ContinuousServoActor();
}
catch (...) {
        ok(false, "ContinuousServoActor creation failed.");
        return;
}
ok(true, "ContinuousServoActor created successfully.");
   
}

void testContinuousServoActorAttach()
{
    std::cout << "Test: A ContinuousServoActor can be attached to a pin...\n";

    try {
        servo = new ContinuousServoActor();
        servo->attach(3);
    }
    catch (...) {
        ok(false, "Could not attach ContinuousServoActor to pin.");
        return;
    }
    ok(true, "ContinuousServoActor attached to pin.");

}

void testContinuousServoActorAddStep()
{
    std::cout << "Test: A step can be added to a ContinuousServoActor ...\n";

    try {
        servo = new ContinuousServoActor();
        servo->addStep((unsigned long)5000, 3, (unsigned long)3000);
        ok(true, "Step added.");
    }
    catch (...) {
        ok(false, "A step could not be added to a ContinuousServoActor.");
        return;
    }

}

bool testUntil(bool res, unsigned long delay, int count) {
    for (int i = 0; i < count; i++) {
        servo->monitor();
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }
    return ok(servo->running == res, "running=" + String(servo->running) + " after " + String(count) + " delays of " + String(delay));
}

void testTransitions() {
	testUntil(false, 1000, 1); // After 1 second, the servo should not be running.
	testUntil(true, 1000, 4); // After 5 seconds, the servo should be running.
	testUntil(false, 1000, 4); // After 8 seconds, the servo should have stopped (it was supposed to run for 3 seconds).
}

void testAllContinuousServoActor()
{
    testCreateContinuousServoActor();
    testContinuousServoActorAttach();
	testContinuousServoActorAddStep();
    testTransitions();
}
