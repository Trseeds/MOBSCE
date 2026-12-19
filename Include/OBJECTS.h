#ifndef OBJECTS_H
#define OBJECTS_H

#include "INCLUDE.h"
#include "TYPES.h"
#include "BUTTONS.h"
#include "RESOURCE.h"
#include "INPUT.h"
#include "VIDEO.h"

#define OBJECT_NAME_SIZE 128

typedef struct Window {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	uint32 EventID;
	char WindowIconPath[STRING_BUFFER_SIZE];
	SDL_Window* Window;
	SDL_Renderer* Renderer;
	uint16 RendererFlags;
	uint16 WindowFlags;
	Vector2 Position;
	Vector2 Dimensions;
	Vector2 RendererDimensions;
	bool FixedRendererDimensions;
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
	int32 Voice;
	void (*Routine)(struct Actor*, Engine*);
	void* CustomData;
} Actor;

typedef struct SpriteRenderParameters {
	SDL_Texture* Texture; //this can be a raw SDL_Texture* because SDL handles it and they don't move.
	Vector3 Position;
	Vector4 Origin;
	Vector2 Dimensions;
	uint8 Transparency;
	double Angle;
	uint8 Flip;
	Color Tint;
	uint8 PaletteIndex;
	bool Visible;
} SpriteRenderParameters;

typedef struct Sprite {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	handle WindowReference;
	id WindowID;
	handle TextureReference; //this cannot be a Texture* because I handle it and I'm clumsy
	id TextureID;
	SpriteRenderParameters RenderParameters;
} Sprite;

typedef struct Timer {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	uint8 TimerType;
	uint8 UnitType;
	bool Expired;
	uint64 Counter;
	uint64 StopAt;
} Timer;

typedef struct Gamepad {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	SDL_GameController* Gamepad;
	uint8 PreviousState[NUM_GAMEPAD_BUTTONS];
	double PreviousTriggersState[NUM_GAMEPAD_TRIGGERS];
	bool ButtonsUp[NUM_GAMEPAD_BUTTONS];
	bool ButtonsDown[NUM_GAMEPAD_BUTTONS];
	double Triggers[NUM_GAMEPAD_TRIGGERS];
	bool TriggersUp[NUM_GAMEPAD_TRIGGERS];
	double Sticks[NUM_GAMEPAD_AXES];
} Gamepad;

typedef struct Texture {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];

	bool IsPaletted;
	uint8 NumberOfPalettes;
	SDL_Texture* Texture; //non paletted
	SDL_Texture* TextureVariants[MAX_PALS]; //pre-rendered paletted
	char File[STRING_BUFFER_SIZE];
} Texture;

typedef struct Sound {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name [OBJECT_NAME_SIZE];

	Mix_Chunk* Sound;
	char File[STRING_BUFFER_SIZE];
} Sound;

typedef struct Music {
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name [OBJECT_NAME_SIZE];

	Mix_Music* Music;
	char File[STRING_BUFFER_SIZE];
} Music;

typedef struct Object { //use for handling void* structs generically
	bool IsUsed;
	id ID;
	handle ReferenceIndex;
	char Name[OBJECT_NAME_SIZE];
} Object;

#endif