#pragma once

#undef WOKWI
#define DEBUG
#define VSTUDIO

#ifndef VSTUDIO
	#ifdef DEBUG
		#define DEBUG_LOG(x) do { Serial.println(x); } while (0)
	#else
		#define DEBUG_LOG(x) do {} while (0)
	#endif
#endif

// *********************************************************************
// Only on WOKWI
// *********************************************************************

#ifdef WOKWI
#define DFPLAYER_NOP(x) do {} while(0)
#else
#define DFPLAYER_NOP(x) x
#endif

// *********************************************************************
// Only on VSTUDIO
//  ********************************************************************
#ifdef VSTUDIO
	#include "String.h"
	#include <iostream>
	unsigned long millis();
	#ifdef DEBUG
		#define DEBUG_LOG(x) do { std::cout << x << std::endl; } while (0)
	#else
		#define DEBUG_LOG(x) do {} while (0)
	#endif
#else
	#define VSTUDIO_NOP(x) do {} while(0)
#endif

// *********************************************************************
// Always
// *********************************************************************

// Make it easier to remember the servo numbers.
#define POOL  1
#define TB1   2
#define CAVE  3
#define TREE1 4
#define TREE2 5
#define TB2   6
#define RAMP  7

#include "Actor.h"
#include "ContinuousServoActor.h"
#include "PositionalServoActor.h"
#include "Servo.h"
#include "Timer.h"

// Three helper functions for the continuous servos. cw and ccw take a positive integer
extern int cw(int s);
extern int ccw(int s);
extern int stop();

extern unsigned long startMillis;
