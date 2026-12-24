#ifndef VIDEO_H
#define VIDEO_H

#include "INCLUDE.h"
#include "TYPES.h"
#include "OBJECTS.h"
#include "RESOURCE.h"

#define TINT_NOCHANGE 255 //Colors will appear as normal with a tint of 255.
#define TRANS_NOCHANGE 255 //Transparency will not change with a tint of 255.
#define ANGLE_NOCHANGE 0 //Textures will appear as normal with an angle of zero.
#define MAX_PALS (uint8)UNSIGNED_TYPE_MAX_VAL //Maximum number of palettes per Texture.
#define MAX_PAL_COLORS (uint8)UNSIGNED_TYPE_MAX_VAL //Maximum number of colors per Palette.
#define MAX_DISPLAYMODES (uint8)UNSIGNED_TYPE_MAX_VAL //Maximum number of DisplayModes per DisplayInfo.

typedef struct Palette {
	uint8 NumberOfColors;
	Color Colors[MAX_PAL_COLORS];
} Palette;

typedef struct DisplayInfo {
	char Name[STRING_BUFFER_SIZE];
	uint8 Index;
	Vector2 Position; //SDL arranges displays in a virtual space relative to the primary display. In pixels.
	Vector2 Dimensions; //In pixels.
	uint16 RefreshRate; //In Hz.
	uint32 ColorDepth; //In BPP.
	FVector3 DPI; //X = Horizontal, Y = Vertical, Z = Diagonal.
	SDL_DisplayMode CurrentMode;
	uint8 NumberOfModes;
	SDL_DisplayMode Modes[MAX_DISPLAYMODES];
} DisplayInfo;

enum SpriteFlip {
	FLIP_H = SDL_FLIP_HORIZONTAL, 	//Texture is reflected across the Y axis.
	FLIP_V = SDL_FLIP_VERTICAL, 	//Texture is reflected across the X axis.
	FLIP_NONE = SDL_FLIP_NONE, 		//Texture will appear as normal.
	FLIP_BOTH = FLIP_H | FLIP_V 	//Texture is reflected across both axes.
};

typedef struct Video {
	Pool Windows;
	Pool WindowReferences;
	uint32 ImageFormats; //IMG_INIT flags.
	bool Render; //If not set, video will not be initialized.
} Video;

//Public
//Returns the number of displays connected to the host machine or 0 on error.
uint8 GetNumberOfDisplays(Engine* Engine);

//Public
//Fills DisplayInfo with information from the display with index DisplayIndex.
void GetDisplayInfo(DisplayInfo* DisplayInfo, uint8 DisplayIndex, Engine* Engine);

//Public
//Creates a Window object. WindowFlags are SDL_WINDOW flags ORed together. RendererFlags are SDL_RENDERPRESENT flags ORed together.
handle CreateMWindow(char* WindowTitle, char* WindowIconPath, Vector2 Dimensions, Vector2 Position, uint16 WindowFlags, uint16 RendererFlags, Engine* Engine);

//Public
//Destroys Window.
void DestroyMWindow(Window* Window, Engine* Engine);

//Internal
//Draws Sprite and updates its properties if needed.
int8 DrawSprite(Sprite* Sprite, Engine* Engine);

//Public
//Renders Window and updates its properties if needed.
int8 RenderMWindow(Window* Window, Engine* Engine);

//Public
//Resizes the renderer of Window to size W,H, but not Window.
void ResizeRenderer(Window* Window, int W, int H);

//Public
//Resizes Window to size W,H.
void ResizeMWindow(Window* Window, int W, int H);

//Public
//Moves Window to position X,Y. 
void MoveMWindow(Window* Window, int X, int Y);

#endif