#ifndef OBJECTS_H
#define OBJECTS_H

#include "INCLUDE.h"
#include "TYPES.h"
#include "BUTTONS.h"
#include "RESOURCE.h"
#include "INPUT.h"
#include "VIDEO.h"

#define OBJECT_NAME_SIZE 128 //How many characters long an object's Name can be.

typedef struct Object { //Use for handling untyped objects. All objects have this header.
	bool IsUsed; //Is it alive?
	id ID; //Unique and >0.
	handle ReferenceIndex; //Index into the References pool.
	char Name[OBJECT_NAME_SIZE];
} Object;

typedef struct Window {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	uint32 EventID; //ID used by SDL for events belonging to certain windows.
	char WindowIconPath[STRING_BUFFER_SIZE]; //Path to the image file used for the icon.
	SDL_Window* Window;
	SDL_Renderer* Renderer;
	uint16 RendererFlags; //SDL_RENDERPRESENT flags ORed together.
	uint16 WindowFlags; //SDL_WINDOW flags ORed together
	Vector2 Position;
	Vector2 Dimensions; //Pysical Dimensions
	Vector2 RendererDimensions; //Logical dimensions
	bool FixedRendererDimensions; //If set, the renderer will not resize.
	bool IsFocused;

	Pool Textures;
	Pool TextureReferences;
	Pool Sprites;
	Pool SpriteReferences;
} Window;

typedef struct Actor {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	FVector2 Position;
	Vector2 Dimensions;
	void (*Routine)(struct Actor*, Engine*); //Blindly run by the Engine once per tick. Not run if NULL.
	void* CustomData; //User handled. Passed to ActorFreeFunction upon Actor death.
} Actor;

typedef struct SpriteRenderParameters { //Parameters used directly by the renderer.
	SDL_Texture* Texture;
	Vector3 Position; //Destination position.
	Vector4 Origin; //Source rectangle inside the texture.
	Vector2 Dimensions; //Destination size.
	uint8 Transparency; //0-255 Alpha modulation.
	double Angle; //0-360 rotation.
	uint8 Flip; //See flip enums in VIDEO.h.
	Color Tint; //0-255 color modulation for each channel.
	uint8 PaletteIndex; //Index of the desired palette if paletting is used.
	bool Visible; //If not set, rendering is skipped.
} SpriteRenderParameters;

typedef struct Sprite {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	handle WindowReference;
	id WindowID;
	handle TextureReference;
	id TextureID;
	SpriteRenderParameters RenderParameters;
} Sprite;

typedef struct Timer { //See CLOCK.h.
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	uint8 TimerType;
	uint8 UnitType;
	uint64 Counter; //Counts. In UnitTypes.
	uint64 StopAt; //Stop timing if counter is equal to StopAt.
	bool Expired; //The timer is done if set.
} Timer;

typedef struct Gamepad { //See BUTTONS.h.
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	SDL_GameController* Gamepad;
	uint8 PreviousState[NUM_GAMEPAD_BUTTONS]; //Internal
	double PreviousTriggersState[NUM_GAMEPAD_TRIGGERS]; //Internal
	bool ButtonsUp[NUM_GAMEPAD_BUTTONS];
	bool ButtonsDown[NUM_GAMEPAD_BUTTONS];
	double Triggers[NUM_GAMEPAD_TRIGGERS]; //0.00 - 1.00
	bool TriggersUp[NUM_GAMEPAD_TRIGGERS];
	double Sticks[NUM_GAMEPAD_AXES]; //-1.00 - 1.00.
} Gamepad;

typedef struct Texture {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	bool IsPaletted; //If set, texture paletting will be used.
	uint8 NumberOfPalettes;
	SDL_Texture* Texture; //Original non-paletted source texture.
	SDL_Texture* TextureVariants[MAX_PALS]; //Paletted variants of the source texture.
	char File[STRING_BUFFER_SIZE]; //Path to the file from which the source texture was derived.
} Texture;

typedef struct Sound {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name [OBJECT_NAME_SIZE];

	Mix_Chunk* Sound;
	char File[STRING_BUFFER_SIZE]; //Path to the file from which the sound was derived.
} Sound;

typedef struct Music {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name [OBJECT_NAME_SIZE];

	Mix_Music* Music;
	char File[STRING_BUFFER_SIZE]; //Path to the file from which the music was derived.
} Music;

#endif