/**
 *    Name:        joystick_map.h
 *    Description: generic USB joysticks that SDL has no game controller mapping for, as a game controller's
 *                 buttons and sticks (DragonRise "Generic USB Joystick" and most arcade sticks of its kind)
 *    Version:     0.1.0
 *    Created:     28-12-2026
 *    Modified:    28-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *
 *    A mapped game controller (SDL_IsGamepad) keeps its SDL_Gamepad, its mapping and its controls.ini bindings. A
 *    joystick without a mapping is opened raw with SDL_Joystick and its buttons and hat stand for the game
 *    controller's: buttons 0-3 A, B, X, Y; 4-5 the shoulders; 6-7 the triggers (also button 6 is a second Coin);
 *    8 Back (Coin); 9 Start; 10-11 the stick clicks; hat 0 the D-pad (axes 0-1 the left stick besides).
 */
#ifndef TMNT_PORT_JOYSTICK_MAP_H
#define TMNT_PORT_JOYSTICK_MAP_H

#include "port_sdl.h"

#include <stdbool.h>

/* The same pseudo buttons controls.h calls CONTROL_LEFT_TRIGGER and CONTROL_RIGHT_TRIGGER */
#define JOYSTICK_LEFT_TRIGGER   ((SDL_GamepadButton)SDL_GAMEPAD_BUTTON_COUNT)
#define JOYSTICK_RIGHT_TRIGGER  ((SDL_GamepadButton)(SDL_GAMEPAD_BUTTON_COUNT + 1))

static inline bool joystick_has_button(SDL_Joystick *joystick, int button)
{
	return joystick && button >= 0 && button < SDL_GetNumJoystickButtons(joystick)
		&& SDL_GetJoystickButton(joystick, button);
}

static inline bool joystick_has_hat(SDL_Joystick *joystick, Uint8 mask)
{
	return joystick && SDL_GetNumJoystickHats(joystick) > 0 && (SDL_GetJoystickHat(joystick, 0) & mask) != 0;
}

/* The game controller button a raw joystick's button stands for (SDL_GAMEPAD_BUTTON_INVALID: none) */
static inline SDL_GamepadButton joystick_to_gamepad_button(int button)
{
	switch (button)
	{
		case 0: return SDL_GAMEPAD_BUTTON_SOUTH;
		case 1: return SDL_GAMEPAD_BUTTON_EAST;
		case 2: return SDL_GAMEPAD_BUTTON_WEST;
		case 3: return SDL_GAMEPAD_BUTTON_NORTH;
		case 4: return SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;
		case 5: return SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;
		case 6: return JOYSTICK_LEFT_TRIGGER;
		case 7: return JOYSTICK_RIGHT_TRIGGER;
		case 8: return SDL_GAMEPAD_BUTTON_BACK;
		case 9: return SDL_GAMEPAD_BUTTON_START;
		case 10: return SDL_GAMEPAD_BUTTON_LEFT_STICK;
		case 11: return SDL_GAMEPAD_BUTTON_RIGHT_STICK;
		default: return SDL_GAMEPAD_BUTTON_INVALID;
	}
}

/* True while the game controller button (or trigger) is held on the raw joystick */
static inline bool joystick_button_held(SDL_Joystick *joystick, SDL_GamepadButton button)
{
	switch (button)
	{
		case SDL_GAMEPAD_BUTTON_SOUTH: return joystick_has_button(joystick, 0);
		case SDL_GAMEPAD_BUTTON_EAST: return joystick_has_button(joystick, 1);
		case SDL_GAMEPAD_BUTTON_WEST: return joystick_has_button(joystick, 2);
		case SDL_GAMEPAD_BUTTON_NORTH: return joystick_has_button(joystick, 3);
		case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return joystick_has_button(joystick, 4);
		case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return joystick_has_button(joystick, 5);
		case SDL_GAMEPAD_BUTTON_BACK: return joystick_has_button(joystick, 8) || joystick_has_button(joystick, 6);
		case SDL_GAMEPAD_BUTTON_START: return joystick_has_button(joystick, 9);
		case SDL_GAMEPAD_BUTTON_LEFT_STICK: return joystick_has_button(joystick, 10);
		case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return joystick_has_button(joystick, 11);
		case SDL_GAMEPAD_BUTTON_DPAD_UP: return joystick_has_hat(joystick, SDL_HAT_UP);
		case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return joystick_has_hat(joystick, SDL_HAT_DOWN);
		case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return joystick_has_hat(joystick, SDL_HAT_LEFT);
		case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return joystick_has_hat(joystick, SDL_HAT_RIGHT);
		case JOYSTICK_LEFT_TRIGGER: return joystick_has_button(joystick, 6);
		case JOYSTICK_RIGHT_TRIGGER: return joystick_has_button(joystick, 7);
		case SDL_GAMEPAD_BUTTON_INVALID: default: return false;
	}
}

#endif
