// CL_UI.cpp

#include "Local.h"
#include "UI_Public.h"

static void        *cl_uiLib;
static uiExport_t   cl_ui;
static int          cl_uiLoaded;

// Import Stubs

static int CL_UI_RegisterShader( const char *name )
{ // oops no render yet haha, every shader is handle 0
    (void) name;
    return 0;
}

static void CL_UI_SndPlay( int handle )
{ // no local sound playback yet
    (void) handle;
}

// Client UI Loading

static int CL_UI_ExportsValid( const uiExport_t *exports )
{
    // 1 if every member of exports is non-NULL, else 0
    return 0;
}

void CL_InitUI( void )
{
    // load library "ui", NULL means no UI, print that the console still works, return

    // find UI_GETAPI_NAME: NULL means unload and return

    // build a uiImport_t on the stack, clear it ,fill every memeber
    //  the stack is fine: the DLL copies the table during the handshake

    // call UI_GetAPI with UI_API_VERSION, &imports, &cl_ui
    // result NOT UI_API_VERSION: print engine & dll versions, unload & return
    //  0 means the DLL refused arguments

    // exports not all valid; print unload & return

    // mark loaded & call Init
}

void CL_ShutdownUI( void )
{
    // not loaded: return
    // Shutdown first, its code lives in DLL
    // unload, clear CL_UI, clear the loaded flag
}