#pragma once

// SEGO key codes
//
// a key code names a physical key position, not the character it types.
// K_A is the key right of caps lock on every layout, QWERTY or AZERTY.
// typed characters will arrive through a separate char event.
//
// values follow the USB HID keyboard usage page (0x07), the numbers the
// keyboard itself sends. mouse buttons start at 0x200, above every SDL scancode.


enum keyNum_t : int
{
	K_NONE			= 0,

	K_A				= 0x04, K_B, K_C, K_D, K_E, K_F, K_G, K_H, K_I, K_J, K_K, K_L, K_M,
	K_N, K_O, K_P, K_Q, K_R, K_S, K_T, K_U, K_V, K_W, K_X, K_Y, K_Z,

	K_1				= 0x1E, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9, K_0,

	K_ENTER			= 0x28,
	K_ESCAPE,
	K_BACKSPACE,
	K_TAB,
	K_SPACE,
	K_MINUS,
	K_EQUALS,
	K_LEFTBRACKET,
	K_RIGHTBRACKET,
	K_BACKSLASH,

	K_SEMICOLON		= 0x33,
	K_APOSTROPHE,
	K_GRAVE,		// below escape, the console key
	K_COMMA,
	K_PERIOD,
	K_SLASH,
	K_CAPSLOCK,

	K_F1			= 0x3A, K_F2, K_F3, K_F4, K_F5, K_F6, K_F7, K_F8, K_F9, K_F10, K_F11, K_F12,

	K_PRINTSCREEN	= 0x46,
	K_SCROLLLOCK,
	K_PAUSE,
	K_INSERT,
	K_HOME,
	K_PAGEUP,
	K_DELETE,
	K_END,
	K_PAGEDOWN,
	K_RIGHTARROW,
	K_LEFTARROW,
	K_DOWNARROW,
	K_UPARROW,

	K_LCTRL			= 0xE0,
	K_LSHIFT,
	K_LALT,
	K_LSUPER,
	K_RCTRL,
	K_RSHIFT,
	K_RALT,
	K_RSUPER,

	K_MOUSE1		= 0x200,
	K_MOUSE2,
	K_MOUSE3,
	K_MOUSE4,
	K_MOUSE5,
	K_MWHEELUP,
	K_MWHEELDOWN,

	K_MAX			= 0x300
};