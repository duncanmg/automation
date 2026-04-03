#pragma once
// *********************************************************************
// Timer class used by the positional servos.
// *********************************************************************
class Timer {
public:
	Timer();
	void start(unsigned long d);
	bool done();
private:
	unsigned long startMillis = 0;
	unsigned long duration = 0;
	bool running = false;
};

