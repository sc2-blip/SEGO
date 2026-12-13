#include "UI_Local.h"

uiImport_t			ui;

struct uiState_t
{
	uiFrame_t		frame;
	int				active;
	int				whiteShader;
	int				numFiles;			// read and not yet freed

	int				keys[UI_MAX_KEYS];	// pressed this frame, K_NONE once used
	int				numKeys;

	cvar_t			*ui_debug;

	uiDrawList_t	*out;
};

static uiState_t	ui_state;

// UI Core

// ReadFile/FreeFile wrappers

long UI_ReadFile( const char *path, void **buffer )
{
	long			len;
	
	len = ui.FS_ReadFile( path, buffer );
	if ( len >= 0 )
	{
		ui_state.numFiles++;
	}

	return len;
}

void UI_FreeFile( void *buffer )
{
	ui.FS_FreeFile( buffer );
	ui_state.numFiles--;
}

// UI Out

uiDrawList_t *UI_Out( void )
{
	static int warned;

	if ( !ui_state.out )
	{
		if ( warned < 1 )
		{
			ui.Printf( UI_LOG "^3WARN: a widget has run outside of a UI_Refresh\n");
			warned = 1;
		}
	}

	return ui_state.out;
}

const uiFrame_t *UI_Frame( void )
{
	return &ui_state.frame;
}

static void UI_QueueKey( int key )
{
	if ( ui_state.numKeys >= UI_MAX_KEYS )
	{
		if ( ui_state.ui_debug && ui_state.ui_debug->integer )
		{
			ui.Printf( UI_LOG "^3WARN: Key queue is full, key dropped\n" );
		}

		return;
	}

	ui_state.keys[ui_state.numKeys++] = key;
}

int UI_ConsumeKey( int key )
{
	for ( int i = 0; i < ui_state.numKeys; i++ )
	{
		if ( ui_state.keys[i] == key )
		{
			ui_state.keys[i] = K_NONE;
			return 1;
		}
	}

	return 0;
}

// UI Menus

static const byte_t rect_red[4] = { 255, 0, 0, 255 };
static void UI_TestMenu( void )
{
	// widgets go here once they exist
	const uiFrame_t *frame = UI_Frame();
	UI_AddPic( UI_Out(), ( frame->width - 600 ) / 2, ( frame->height - 400 ) / 2, 600, 400, ui_state.whiteShader, rect_red );
	UI_AddRect( UI_Out(), ( frame->width - 600 ) / 2, ( frame->height - 400 ) / 2, 600, 400, rect_red );
	UI_AddText( UI_Out(), ( frame->width - 600 ) / 2, ( frame->height - 400 ) / 2, 32, 0, "fejiewfjifewijfewijfwejhfuowehfuewhu0feh0fehin0fhun0qeiphnfpbinqebhipfnuqehipnfinphqebnuofqebuhofihnpeqnfboqeuofhipqenufugh	eijpflbkveqaghipfhlbuqegohqfipabjugoeqhifpebuqihaefoeahbuofeauhobg", rect_red );
}

// End UI Core

// UI Exports

static void UI_Init( void )
{
	memset( &ui_state, 0, sizeof( ui_state ) );
	ui_state.ui_debug = ui.Cvar_Create( "ui_debug", "0", CVAR_ARCHIVE );
	ui_state.whiteShader = ui.RegisterShader( "white" );

	ui.Printf( UI_LOG "initialized.\n" );
}

static void UI_Shutdown( void )
{
	// The UI frees every file in the function that read it.
	if ( ui_state.numFiles )
	{
		ui.Printf( UI_LOG "^3WARN: %i file buffers still held at shutdown\n", ui_state.numFiles );
	}

	memset( &ui_state, 0, sizeof( ui_state ) );

	ui.Printf( UI_LOG "Shutting down...\n");
}

static void UI_KeyEvent( int key, int down )
{
	if ( ui_state.ui_debug && ui_state.ui_debug->integer )
	{
		ui.Printf( UI_LOG "%d, %d\n", key, down );
	}

	if ( !down )
	{
		return;
	}

	if ( key == K_ESCAPE )
	{
		ui_state.active = !ui_state.active;
		return;
	}

	if ( !ui_state.active )
	{
		return;
	}

	UI_QueueKey( key );
}

static void UI_Refresh( const uiFrame_t *frame, uiDrawList_t *out ) 
{
	assert( frame && out );

	ui_state.frame = *frame;

	if ( ui_state.active )
	{
		ui_state.out = out;
		UI_TestMenu();
		ui_state.out = NULL;
	}

	ui_state.numKeys = 0;
}

static int UI_IsFullScreen( void )
{
	// 1 when the active menu covers the whole screen
	// for now, return 0;
	return 0;
}

// UI Entry Point

UI_EXPORT int UI_GetAPI( int apiVersion, const uiImport_t *imports, uiExport_t *exports )
{
	if ( apiVersion != UI_API_VERSION )
	{
		return UI_API_VERSION;
	}

	if ( !imports || !exports )
	{
		return 0;
	}

	ui = *imports;

	memset( exports, 0, sizeof( *exports ) );

	exports->Init = UI_Init;
	exports->Shutdown = UI_Shutdown;

	exports->KeyEvent = UI_KeyEvent;
	exports->Refresh = UI_Refresh;

	exports->IsFullScreen = UI_IsFullScreen;


	return UI_API_VERSION;
}