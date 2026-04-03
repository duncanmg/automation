
// *********************************************************************
// Class to emulate Arduino's Servo() class
// *********************************************************************
#include "Servo.h"
#include "Thunderbirds.h"

Servo::Servo() {
}

void Servo::attach(int pin) {
		// Do nothing for now
	}
bool Servo::write(int pos) {
		DEBUG_LOG("Servo write position: " + String(pos));
		return true;
	}
