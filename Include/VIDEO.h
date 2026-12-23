#ifndef VIDEO_H
#define VIDEO_H

#include "INCLUDE.h"
#include "TYPES.h"
#include "OBJECTS.h"
#include "RESOURCE.h"

#define TINT_NOCHANGE 255
#define TRANS_NOCHANGE 255
#define ANGLE_NOCHANGE 0
#define MAX_PALS (uint8)UNSIGNED_TYPE_MAX_VAL
#define MAX_PAL_COLORS (uint8)UNSIGNED_TYPE_MAX_VAL
#define MAX_DISPLAYMODES (uint8)UNSIGNED_TYPE_MAX_VAL

typedef struct Palette {
	uint8 NumberOfColors;
	Color Colors[MAX_PAL_COLORS];
} Palette;

typedef struct DisplayInfo {
	char Name[STRING_BUFFER_SIZE];
	uint8 Index;
	Vector2 Position; //SDL arranges displays in a virtual space relative to the primary display. 
	Vector2 Dimensions;
	uint16 RefreshRate;
	uint32 ColorDepth;
	FVector3 DPI;
	SDL_DisplayMode CurrentMode;
	uint8 NumberOfModes;
	SDL_DisplayMode Modes[MAX_DISPLAYMODES];
} DisplayInfo;

enum SpriteFlip {
	FLIP_H = SDL_FLIP_HORIZONTAL,
	FLIP_V = SDL_FLIP_VERTICAL,
	FLIP_NONE = SDL_FLIP_NONE,
	FLIP_BOTH = FLIP_H | FLIP_V
};

typedef struct Video {
	Pool Windows;
	Pool WindowReferences;
	uint32 ImageFormats;
	bool Render;
} Video;

uint8 GetNumberOfDisplays(Engine* Engine);
void GetDisplayInfo(DisplayInfo* DisplayInfo, uint8 DisplayNumber, Engine* Engine);
handle CreateMWindow(char* WindowTitle, char* WindowIconPath, Vector2 Dimensions, Vector2 Position, uint16 WindowFlags, uint16 RendererFlags, Engine* Engine);
void DestroyMWindow(Window* Window, Engine* Engine);
int8 DrawSprite(Sprite* Sprite, Engine* Engine);
int8 RenderMWindow(Window* Window, Engine* Engine);
void ResizeRenderer(Window* Window, int W, int H);
void ResizeMWindow(Window* Window, int W, int H);
void MoveMWindow(Window* Window, int X, int Y);

#endif