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

#define MOBSCE_VERSION_RELEASE 0
#define MOBSCE_VERSION_FEATURE 35
#define MOBSCE_VERSION_PATCH 0
#define MOBSCE_VERSION "0.35.0"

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
};

#define ERROR_SHOW_ALL 2
#define ERROR_SHOW_MESSAGE 1
#define ERROR_SHOW 0
#define ERROR_DISABLE -1
#define WARNING_SHOW_ALL 2
#define WARNING_SHOW_MESSAGE 1
#define WARNING_DISABLE 0

#define RETURN_SUCCESS 0
#define SENTINEL_HANDLE (handle)UNSIGNED_TYPE_MAX_VAL
#define SENTINEL_ID 0

#define EVENT_QUEUE_SIZE 512

typedef struct Engine Engine;

typedef struct Error {
	int8 Code;
	char Thrower[STRING_BUFFER_SIZE];
	char Message[STRING_BUFFER_SIZE];
	char Description[STRING_BUFFER_SIZE];
	char Parameters[STRING_BUFFER_SIZE];
} Error;

typedef struct Engine {
	char BasePath[STRING_BUFFER_SIZE];
	char ConfigPath[STRING_BUFFER_SIZE];
	Audio Audio;
	Video Video;
	Input Input;
	Clock Clock;
	Pool Actors;
	Pool ActorReferences;
	SDL_Event Events[EVENT_QUEUE_SIZE];
	id IDCounter;
	uint8 SpriteZResortNeeded;
	int8 ERROR_LEVEL;
	int8 WARNING_LEVEL;
	bool Running;
} Engine;

void ThrowError(Error* Error, Engine* Engine);
void ThrowWarning(Error* Warning, Engine* Engine);
id GetNewObjectID(Engine* Engine);
int64 LinearMap(int64 Number, int64 DomainMin, int64 DomainMax, int64 RangeMin, int64 RangeMax);
void SeedRNG(Engine* Engine);
int64 GetRandomNumber(int64 Min, int64 Max);
int8 InitSDL(Engine* Engine);
void CleanupSDL();
int8 GetSDLEvents(Engine* Engine);
int8 GetBasePath(Engine* Engine);
char* GetAssetPath(char* Asset, char* Output, Engine* Engine);
Engine* InitEngine(int8 ERROR_LEVEL, int8 WARNING_LEVEL, bool Render, bool Audiate);
void TickActors(Engine* Engine);
int8 RunEngine(Engine* Engine);
int8 CleanupEngine(Engine* Engine);

static inline Window* GetMWindow(handle ReferenceIndex, Engine* Engine){return(((Window**)(Engine->Video.WindowReferences.BasePointer))[ReferenceIndex]);}
static inline Sound* GetSound(handle ReferenceIndex, Engine* Engine){return(((Sound**)(Engine->Audio.SoundReferences.BasePointer))[ReferenceIndex]);}
static inline Music* GetMusic(handle ReferenceIndex, Engine* Engine){return(((Music**)(Engine->Audio.MusicReferences.BasePointer))[ReferenceIndex]);}
static inline Texture* GetTexture(handle ReferenceIndex, Window* Window, Engine* Engine){return(((Texture**)(Window->TextureReferences.BasePointer))[ReferenceIndex]);}
static inline Sprite* GetSprite(handle ReferenceIndex, Window* Window, Engine* Engine){return(((Sprite**)(Window->SpriteReferences.BasePointer))[ReferenceIndex]);}
static inline Actor* GetActor(handle ReferenceIndex, Engine* Engine){return(((Actor**)(Engine->ActorReferences.BasePointer))[ReferenceIndex]);}
static inline Timer* GetTimer(handle ReferenceIndex, Engine* Engine){return(((Timer**)(Engine->Clock.TimerReferences.BasePointer))[ReferenceIndex]);}
static inline Gamepad* GetGamepad(handle ReferenceIndex, Engine* Engine){return(((Gamepad**)(Engine->Input.GamepadReferences.BasePointer))[ReferenceIndex]);}

#endif