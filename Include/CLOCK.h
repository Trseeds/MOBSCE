#ifndef CLOCK_H
#define CLOCK_H

#include "TYPES.h"
#include "OBJECTS.h"

typedef struct Clock {
	Pool Timers;
	Pool TimerReferences;
	double DeltaTime; //Milliseconds between start of frame and end of frame.
	uint64 PerfTime; //Performance clock. Not useful for real time at all.
	uint64 PrevPerfTime; //Perftime from the last tick.
	uint64 TotalTicks; //Increments every with tick.
	int64 RealTime; //In seconds since the epoch.
	int64 RealTimeMS; //In milliseconds since the epoch.
	double FrameRate; //In frames per second.
} Clock;

enum TimerType {
	TMR_T_COUNT_TO, //Count up until-
	TMR_T_WAIT_UNTIL, //Wait until-
	TMR_T_LOOP //Count up until- Then reset to 0.
};

enum TimerUnitType {
	TMR_UT_FRAMES,
	TMR_UT_SECONDS,
	TMR_UT_MILLISECONDS
};

//Internal
//Returns the time in seconds since the epoch.
int64 OSGetRealTime();

//Internal
//Returns the time in milliseconds since the epoch.
int64 OSGetRealTimeMS();

//Internal
//Runs all timers.
int8 TickTimers(Engine* Engine);

//Internal
//Calls the above and manages state.
int8 KeepTime(Engine* Engine);

#endif