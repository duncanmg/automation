#include <iostream>
#include <thread>
// #include "Timer.h"
#include "Thunderbirds.h"


bool ok(bool res, String msg) {
    if (res) {
        std::cout << "  ok: " + msg + "\n";
        return true;
    }
    else {
        std::cout << "not ok: " + msg + "\n";
        return false;
    }
}

void testTimerExpires()
{
    std::cout << "Test: Timer expires after duration...\n";

    Timer *t = new Timer();
	t->start(1000); // 1 second 

    unsigned long startTime = millis();
    while (!t->done()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        //if (i > 1000) break;
        //i++;
    }
	unsigned long endTime = millis();
	unsigned long elapsed = endTime - startTime;
	unsigned long margin = elapsed / (unsigned long) 100; // 1% margin
    ok(elapsed > 1000 - margin && elapsed < 1000 + margin, "Timer finished as expected. elapsed=" + String(elapsed));
}
