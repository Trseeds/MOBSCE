#ifndef INPUT_H
#define INPUT_H

#include "INCLUDE.h"
#include "TYPES.h"
#include "BUTTONS.h"
#include "OBJECTS.h"

typedef struct Input { //See BUTTONS.h.
	uint8* SDL_Keystate;
	uint8 SDL_PreviousKeystate[NUM_KEYS];
	uint32 SDL_MouseState;
	uint32 SDL_PreviousMouseState;
	bool KeysDown[NUM_KEYS];
	bool KeysUp[NUM_KEYS];
	Vector2 MousePosition;
	bool MouseDown[NUM_MOUSE_KEYS];
	bool MouseUp[NUM_MOUSE_KEYS];
	int8 VerticalMouseScroll;
	int8 HorizontalMouseScroll;
	Pool Gamepads;
	Pool GamepadReferences;
} Input;

//Internal
//Fills Engine.Input with the keyboard input state.
int8 GetKeyboardInput(Engine* Engine);

//Internal
//Fills Engine.Input with the mouse input state.
int8 GetMouseInput(Engine* Engine);

//Internal
//Fills Engine.Input.Gamepads with the gamepad input state.
int8 GetGamepadInput(Engine* Engine);

//Internal
//Runs the above three and manages input state..
int8 GetInput(Engine* Engine);

//Public
//Rumbles Gamepad with Strength (0 - 100) for Duration milliseconds.
int8 RumbleGamepad(Gamepad* Gamepad, uint8 Strength, uint32 Duration, Engine* Engine);

#endif