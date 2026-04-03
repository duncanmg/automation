#include "Thunderbirds.h"
unsigned long millis();

// *********************************************************************
// Timer class used by the positional servos.
// *********************************************************************
	Timer::Timer() {}
	void Timer::start(unsigned long d) {
		startMillis = millis();
		duration = d;
		running = true;
	}
	bool Timer::done() {
		bool done = running == true && millis() > startMillis + duration ? true : false;
		if (running && done) running = false;
		return done;
	}

