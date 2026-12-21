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

handle CreateMWindow(char* WindowTitle, char* WindowIconPath, Vector2 Dimensions, Vector2 Position, uint16 WindowFlags, uint16 RendererFlags, Engine* Engine);
void DestroyMWindow(Window* Window, Engine* Engine);
int8 DrawSprite(Sprite* Sprite, Engine* Engine);
int8 RenderMWindow(Window* Window, Engine* Engine);
void ResizeRenderer(Window* Window, int W, int H);
void ResizeMWindow(Window* Window, int W, int H);
void MoveMWindow(Window* Window, int X, int Y);

#endif