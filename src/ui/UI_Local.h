#pragma once

#include <cassert>
#include <cstring>
#include "UI_Public.h"

#define UI_LOG			"^3[UI]^7 "

#define UI_MAX_KEYS		16

extern uiImport_t		ui;

uiDrawList_t		*UI_Out( void );
const uiFrame_t		*UI_Frame( void );

// Keystrokes
int					UI_ConsumeKey( int key );

// File management
long				UI_ReadFile( const char *path, void **buffer );
void				UI_FreeFile( void *buffer );