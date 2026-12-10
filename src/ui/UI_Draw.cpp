//UI_Draw

#include "UI_Local.h"

static const byte_t ui_white[4] = { 255, 255, 255, 255 };

// ---- Internal ----

// Returns a cleared slot in uiDrawList_t out. Returns NULL if there is none.
static uiDrawCmd_t *UI_AllocCmd( uiDrawList_t *out )
{
	static int warned = 0;

	if ( out == NULL ) 
	{ // UI_Out will warn
		return NULL;
	}

	if ( out->numCmds >= UI_MAX_DRAWCMDS )
	{
		if ( !warned )
		{
			warned = 1;
			ui.Printf( UI_LOG "WARN: draw list full, command dropped\n" );
		}

		return NULL;
	}

	uiDrawCmd_t *cmd = &out->cmds[out->numCmds++];

	// Engine only resets counts. Slot still holds last frame's command
	memset( cmd, 0, sizeof( *cmd ) );

	return cmd;
}

// For text, W is the clip width (clipW)
static void UI_SetRectDimensions( uiDrawCmd_t *cmd, float x, float y, float w, float h )
{
	cmd->x = x;
	cmd->y = y;
	cmd->w = w;
	cmd->h = h;
}

// Prevent potential undefined behavior by making NULL mean (ui_)white
static void UI_SetColor( uiDrawCmd_t *cmd, const byte_t *color )
{ 
  memcpy( cmd->color, color ? color : ui_white, sizeof( cmd->color ));
}

// ---- UI Append Helpers ----
void UI_AddRect( uiDrawList_t *out, float x, float y, float w, float h, const byte_t *color ) 
{
	uiDrawCmd_t *cmd = UI_AllocCmd( out );
	if ( !cmd )
	{
		return;
	}

	cmd->type = UIDRAW_RECT;
	UI_SetRectDimensions( cmd, x, y, w, h );
	UI_SetColor( cmd, color );
}

void UI_AddPic( uiDrawList_t *out, float x, float y, float w, float h, int shader, const byte_t *color )
{
	uiDrawCmd_t *cmd = UI_AllocCmd( out );
	if ( !cmd )
	{
		return;
	}

	cmd->type = UIDRAW_PIC;
	cmd->data = shader;
	UI_SetRectDimensions( cmd, x, y, w, h );
	UI_SetColor( cmd, color );
}

// Copies Text into the pool. Data is its offset.
void UI_AddText( uiDrawList_t *out, float x, float y, float h, float clipW, const char *text, const byte_t *color )
{
	static int warned = 0;
	if ( !out || !text )
	{
		return;
	}

	// **Issue**: Visible text width needs to share color-code parser with 
	// Com_Console via a shared source file compiled into both targets rather
	// than copying it.

	// This is the length of the text this function is adding right now.
	int textSize = (int)strlen( text );

	// Pool + new text can't go over 16384
	if ( out->textUsed + ( textSize + 1 ) > UI_MAX_DRAWTEXT )
	{ 
		if ( !warned ) {
			warned = 1;
			ui.Printf( UI_LOG "WARN: AddText text is too long, new text dropped");
		}

		return;
	}

	uiDrawCmd_t *cmd = UI_AllocCmd( out );
	if ( !cmd )
	{
		return;
	}

	cmd->type = UIDRAW_TEXT;
	cmd->data = out->textUsed;

	// Keeps the null terminator (textsize + 1), strings remain separated this way
	memcpy( &out->textPool[out->textUsed], text, textSize + 1 );
	out->textUsed += textSize + 1;

	UI_SetRectDimensions( cmd, x, y, clipW, h );
	UI_SetColor( cmd, color );
}