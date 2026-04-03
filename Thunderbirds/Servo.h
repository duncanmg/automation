#pragma once
// *********************************************************************
// Class to emulate Arduino's Servo() class
// *********************************************************************
class Servo {
public:
	Servo();
	void attach(int pin);
	bool write(int pos);
};
