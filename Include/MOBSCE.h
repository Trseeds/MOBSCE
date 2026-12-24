/*
MOBSCE
Modular
Object
Based
SDL
C
Engine
*/

#ifndef MOBSCE_H
#define MOBSCE_H

/*
If set, memory allocation will be done with calloc/free.
If not set, memory allocation will be done with the operating system's page aligned memory allocation, however that is implemented.
USE_HEAP == 1 typically degrades performance significantly for large numbers of objects or busy loops.
Should only be used if a page allocation implementation is not available. 
*/
#define USE_HEAP 0

#include "INCLUDE.h"

typedef struct Engine Engine;

#include "TYPES.h"
#include "OBJECTS.h"
#include "AUDIO.h"
#include "VIDEO.h"
#include "INPUT.h"
#include "RESOURCE.h"
#include "CLOCK.h"

#define MOBSCE_VERSION_MAJOR 0
#define MOBSCE_VERSION_MINOR 37
#define MOBSCE_VERSION_PATCH 1
#define MOBSCE_VERSION "0.37.1"

enum Warnings {
	WARNING_SDL_FAILURE = 21,
	WARNING_INVALID_PARAMETER = 22,
	WARNING_INIH_FAILURE = 23,
	WARNING_IGNORABLE_FAILURE = 24,
};

enum Errors {
	ERROR_INVALID_ENGINE = -1,
	ERROR_SDL_FAILURE = 11,
	ERROR_MEMORY = 12,
	ERROR_INVALID_PARAMETER = 13,
	ERROR_TIME_FAILURE = 14,
	ERROR_ID_OVERFLOW = 15,
};

#define ERROR_SHOW_ALL 2 		//Show all of the error.
#define ERROR_SHOW_MESSAGE 1 	//Show the message of the error.
#define ERROR_SHOW 0 			//Show a generic error message.
#define ERROR_DISABLE -1 		//Don't show any error.
#define WARNING_SHOW_ALL 2 		//Show all of the warning.
#define WARNING_SHOW_MESSAGE 1 	//Show the message of the warning.
#define WARNING_DISABLE 0 		//Don't show any warning.

#define RETURN_SUCCESS 0
#define SENTINEL_HANDLE (handle)UNSIGNED_TYPE_MAX_VAL //A handle with this value indicates an error or invalidity. Assume anything that returns a handle will return this on failure.
#define SENTINEL_ID 0 //0 is not a valid id.

#define EVENT_QUEUE_SIZE 512 //How many events are stored in Engine.Events.

typedef struct Engine Engine;

typedef struct Error {
	int8 Code;
	char Thrower[STRING_BUFFER_SIZE];
	char Message[STRING_BUFFER_SIZE];
	char Description[STRING_BUFFER_SIZE];
	char Parameters[STRING_BUFFER_SIZE];
} Error;

typedef struct Engine {
	char BasePath[STRING_BUFFER_SIZE]; //Path to the root directory of the executable currently running.
	Audio Audio;
	Video Video;
	Input Input;
	Clock Clock;
	Pool Actors; //Array of actors. Access is unsafe.
	Pool ActorReferences; //Handles of all actors.
	SDL_Event Events[EVENT_QUEUE_SIZE]; //Array of cached SDL_Events for the current tick.
	id IDCounter; //Increments with every new id generated.
	uint8 SpriteZResortNeeded; //Sprites will be sorted by positional z value if set.
	int8 ERROR_LEVEL; //Controls how much of an error is shown when one is thrown.
	int8 WARNING_LEVEL; //Controls how much of a warning is shown when one is thrown.
	bool Running;
} Engine;


//Internal
//Displays a dialogue window containing the contents of Error and calls CleanupEngine.
void ThrowError(Error* Error, Engine* Engine);

//Internal
//Prints the contents of Error and does not call CleanupEngine.
void ThrowWarning(Error* Warning, Engine* Engine);

//Internal
//Returns a new unique ID. Will never return 0 short of a catastrophe.
id GetNewObjectID(Engine* Engine);

//Public
//Maps the value of Domain to a value in Range.
int64 LinearMap(int64 Number, int64 DomainMin, int64 DomainMax, int64 RangeMin, int64 RangeMax);

//Internal
//Seeds the RNG. Should only be called once.
void SeedRNG(Engine* Engine);

//Public
//Returns a random number from Min to Max inclusive.
int64 GetRandomNumber(int64 Min, int64 Max);

//Internal
//Initializes SDL and its satellites.
int8 InitSDL(Engine* Engine);

//Internal
//Shuts down SDL and its satellites.
void CleanupSDL();

//Internal
//Fills Engine.Events with SDL_Events.
int8 GetSDLEvents(Engine* Engine);

//Internal
//Fills Engine.BasePath with the path to the root directory of the executable.
int8 GetBasePath(Engine* Engine);

//Public
//Fills Output with the full path to Asset. Returns Output or NULL on failure.
char* GetAssetPath(char* Asset, char* Output, Engine* Engine);

//Public
//Initializes the Engine. Allocation is handled for you. ERROR_LEVEL and WARNING_LEVEL control how much of the errors and warnings thrown are shown. Render and Audiate control if the Engine will initialize rendering or sound.
Engine* InitEngine(int8 ERROR_LEVEL, int8 WARNING_LEVEL, bool Render, bool Audiate);

//Internal
//Runs the routine of every Actor.
void TickActors(Engine* Engine);

//Public
//Runs the Engine. One call = one tick.
int8 RunEngine(Engine* Engine);

//Public
//Frees all of the pools and frees Engine.
int8 CleanupEngine(Engine* Engine);

//Public
//Blindly returns the Window with handle ReferenceIndex. Unsafe.
static inline Window* GetMWindow(handle ReferenceIndex, Engine* Engine){return(((Window**)(Engine->Video.WindowReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Sound with handle ReferenceIndex. Unsafe.
static inline Sound* GetSound(handle ReferenceIndex, Engine* Engine){return(((Sound**)(Engine->Audio.SoundReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Music with handle ReferenceIndex. Unsafe.
static inline Music* GetMusic(handle ReferenceIndex, Engine* Engine){return(((Music**)(Engine->Audio.MusicReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Texture with handle ReferenceIndex. Unsafe.
static inline Texture* GetTexture(handle ReferenceIndex, Window* Window, Engine* Engine){return(((Texture**)(Window->TextureReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Sprite with handle ReferenceIndex. Unsafe.
static inline Sprite* GetSprite(handle ReferenceIndex, Window* Window, Engine* Engine){return(((Sprite**)(Window->SpriteReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Actor with handle ReferenceIndex. Unsafe.
static inline Actor* GetActor(handle ReferenceIndex, Engine* Engine){return(((Actor**)(Engine->ActorReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Timer with handle ReferenceIndex. Unsafe.
static inline Timer* GetTimer(handle ReferenceIndex, Engine* Engine){return(((Timer**)(Engine->Clock.TimerReferences.BasePointer))[ReferenceIndex]);}

//Public
//Blindly returns the Gamepad with handle ReferenceIndex. Unsafe.
static inline Gamepad* GetGamepad(handle ReferenceIndex, Engine* Engine){return(((Gamepad**)(Engine->Input.GamepadReferences.BasePointer))[ReferenceIndex]);}

#endif