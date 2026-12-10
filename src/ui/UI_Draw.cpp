//UI_Draw

#include "UI_Local.h"

static const byte_t ui_white[4] = { 255, 255, 255, 255 };

// Internal
static uiDrawCmd_t *UI_AllocCmd( uiDrawList_t *out )
{
	// out null: return null, UI_Out already warns
	// list full: warn once, return null
	if ( out == NULL ) 
	{
		return NULL;
	}

	if ( out->numCmds >= UI_MAX_DRAWCMDS )
	{
		// say which command couldn't draw ? maybe in a debug mode ?
		ui.Printf( "Could not add Draw Command, list full" );
		return NULL;
	}

	// take the slot at numCmds and count up from there
	// the engine only resets the counts so the slot still holds
	//	last frame's command: clear the whole slot before returning it

	return NULL;
}

static void UI_SetRectDimensions( uiDrawCmd_t *cmd, float x, float y, float w, float h )
{ // w = clipW if adding text
	cmd->x = x;
	cmd->y = y;
	cmd->w = w;
	cmd->h = h;
}

static void UI_SetColor( uiDrawCmd_t *cmd, const byte_t *color )
{ // Exists basically so we can set anything without a COLOR to white
  // Should prevent undefined behavior if color is ever set NULL on a drawcmd
  memcpy( cmd->color, color ? color : ui_white, sizeof( cmd->color ));
}

// UI Append Helpers

/*
struct alignas( 64 ) uiDrawList_t
{
	uiDrawCmd_t		cmds[UI_MAX_DRAWCMDS];		// 64 KB
	char			textPool[UI_MAX_DRAWTEXT];	// 16 KB
	int				numCmds;					// 4 bytes
	int				textUsed;					// 4 bytes = 80 KB
};
*/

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

void UI_AddPic( uiDrawList_t *out, float x, float y, float w, float h, const byte_t *color )
{
	// same as UI_AddRect, plus the shader handle in data
	uiDrawCmd_t *cmd = UI_AllocCmd( out );
	if ( !cmd )
	{
		return;
	}

	cmd->type = UIDRAW_PIC;
	UI_SetRectDimensions( cmd, x, y, w, h );
	UI_SetColor( cmd, color );
}

void UI_AddText( uiDrawList_t *out, float x, float y, float h, float clipW, const char *text, const byte_t *color )
{
	// NULL text: nothing to draw, return

	// measure the text, count it's terminator (/0) too
	// pool too small for it: warn once & return
	//	check the pool before taking a slot

	// get a slot, NULL means drop
	// data is where the text startrs in textPool
	// copy the text and it's /0 into the pool, move textUsed past it
	// w carries clipW, h is glyph height
}