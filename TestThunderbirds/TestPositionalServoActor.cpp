#include <thread>
#include "Thunderbirds.h"

bool ok(bool res, String msg);

PositionalServoActor* servo;

void testCreatePositionalServoActor()
{
    std::cout << "Test: PositionalServoActor can be created...\n";

    try {
        servo = new PositionalServoActor();
    }
    catch (...) {
        ok(false, "PositionalServoActor creation failed.");
        return;
    }
    ok(true, "PositionalServoActor created successfully.");

}

void testPositionalServoActorAttach()
{
    std::cout << "Test: A PositionalServoActor can be attached to a pin...\n";

    try {
        servo = new PositionalServoActor();
        servo->attach(3);
    }
    catch (...) {
        ok(false, "Could not attach PositionalServoActor to pin.");
        return;
    }
    ok(true, "PositionalServoActor attached to pin.");

}

void testPositionalServoActorAddStep()
{
    std::cout << "Test: A step can be added to a PositionalServoActor ...\n";

    try {
        servo = new PositionalServoActor();
		// After 5 seconds, move to position 3 in steps of 1.
        servo->addStep((unsigned long)5000, 3, 1);
        ok(true, "Step added.");
    }
    catch (...) {
        ok(false, "A step could not be added to a PositionalServoActor.");
        return;
    }

}

bool testPSUntil(bool res, unsigned long delay, int count) {
    for (int i = 0; i < count; i++) {
        servo->monitor();
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }
    return ok(servo->running == res, "running=" + String(servo->running) + " after " + String(count) + " delays of " + String(delay));
}

void testPSTransitions() {
    testPSUntil(false, 1000, 1);
    testPSUntil(true, 1000, 4);
    testPSUntil(false, 1000, 4);
}

void testAllPositionalServoActor()
{
    testCreatePositionalServoActor();
    testPositionalServoActorAttach();
    testPositionalServoActorAddStep();
    testPSTransitions();
}
