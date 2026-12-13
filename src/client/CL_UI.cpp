// CL_UI.cpp

#include "Local.h"
#include "UI_Public.h"

#define CL_UI_LOG "^3[Client UI]^7 "

static void        *cl_uiLib;
static uiExport_t   cl_ui;
static int          cl_uiLoaded;

// ADD A DEFERRED COMMAND BUFFER SOON AFTER THIS...

// Import Stubs

static int CL_UI_RegisterShader( const char *name )
{ // every shader is handle 0
    (void) name;
    return 0;
}

static void CL_UI_SndPlay( int handle )
{ // no local sound playback yet
    (void) handle;
}

// Client UI Loading

// update CL_UI_ExportsValid when this changes
static_assert( sizeof( uiExport_t ) == 5 * sizeof( void * ), "uiExport_t changed, update CL_UI_ExportsValid" );
static int CL_UI_ExportsValid( const uiExport_t *exports )
{
    // 1 if every member of exports is non-NULL, else 0
    if ( !exports )
    {
        Com_Printf( CL_UI_LOG "UI exports are not valid\n");
        return 0;
    }

    return exports->Init != NULL 
        && exports->Shutdown != NULL 
        && exports->KeyEvent != NULL 
        && exports->Refresh != NULL 
        && exports->IsFullScreen != NULL; 
}

void CL_InitUI( void )
{
    // load library "ui", NULL means no UI, print that the console still works, return
    cl_uiLib = S_LoadLibrary( "ui" );
    if ( !cl_uiLib )
    {
        Com_Printf( CL_UI_LOG "No UI successfully loaded.\n" );
        return;
    }

    // build a uiImport_t on the stack, clear it ,fill every memeber
    //  the stack is fine: the DLL copies the table during the handshake
    uiImport_t imports;
    memset( &imports, 0, sizeof( imports ) );

    static_assert( sizeof( uiImport_t ) == 10 * sizeof( void * ), "uiImport_t changed, update CL_InitUI" );

    imports.Printf = Com_Printf;
    imports.Error = Com_Error;

    imports.Cvar_Create = Cvar_Create;
    imports.Cvar_Set = Cvar_Set;
    imports.Cmd_Execute = Cmd_Execute;

    imports.FS_ReadFile = FS_ReadFile;
    imports.FS_FreeFile = FS_FreeFile;

    imports.RegisterShader = CL_UI_RegisterShader;
    imports.Snd_Register = Snd_RegisterSound;
    imports.Snd_Play = CL_UI_SndPlay;

    UI_GetAPI_t getAPI = (UI_GetAPI_t)S_GetProcAddress( cl_uiLib, UI_GETAPI_NAME );
    if ( !getAPI )
    {
        Com_Printf( CL_UI_LOG "UI API not found, unloading\n" );

        S_UnloadLibrary( cl_uiLib );
        cl_uiLib = NULL;

        return;
    }

    int version = getAPI( UI_API_VERSION, &imports, &cl_ui );    
    if ( version != UI_API_VERSION )
    {
        Com_Printf( CL_UI_LOG "Engine expected UI_API_VERSION %d, got %d\n", UI_API_VERSION, version );
        // 0 means the dll refused its arguments

        S_UnloadLibrary( cl_uiLib );
        cl_uiLib = NULL;

        return;
    }

    // exports not all valid
    if ( !CL_UI_ExportsValid( &cl_ui ) )
    {
        Com_Printf( CL_UI_LOG "UI exports not all valid. Unloading...\n");

        memset( &cl_ui, 0, sizeof( cl_ui ) );

        S_UnloadLibrary( cl_uiLib );
        cl_uiLib = NULL;

        return;
    }

    // mark loaded & call Init
    cl_uiLoaded = 1;
    cl_ui.Init();
}

void CL_ShutdownUI( void )
{
    if ( !cl_uiLoaded )
    {
        return;
    }

    cl_ui.Shutdown();

    S_UnloadLibrary( cl_uiLib );
    cl_uiLib = NULL;

    memset( &cl_ui, 0, sizeof( cl_ui ) );

    cl_uiLoaded = 0;
}

// UI Commands
static uiDrawList_t cl_uiDrawList;

static const char *CL_UI_DrawTypeName ( int type )
{
    switch( type )
    {
        case UIDRAW_RECT:
            return "RECT";
        case UIDRAW_PIC:
            return "PIC";
        case UIDRAW_TEXT:
            return "TEXT";
    }

    return "???";
}

static void CL_UI_PrintCmd( int index, const uiDrawCmd_t *cmd, const uiDrawList_t *list )
{
	// common part: [index] TYPE  x y w h  rgba
    const char *part = "[%i] %s X(%.1f) Y(%.1f) W(%.1f) H(%.1f) RGBA(%d %d %d %d)";

    Com_Printf( 
        part, 
        index, 
        CL_UI_DrawTypeName( cmd->type ), 
        cmd->x, cmd->y, cmd->w, cmd->h,
	    cmd->color[0], cmd->color[1], 
        cmd->color[2], cmd->color[3] 
    );

    switch( cmd->type )
    {
        case UIDRAW_PIC:
            Com_Printf( "   shader %d", cmd->data );
            break;
        case UIDRAW_TEXT:
            if ( cmd->data >= 0 && cmd->data < list->textUsed )
            {
                Com_Printf( "  \"%s\"", &list->textPool[cmd->data] );
            } else {
                Com_Printf( "   <bad offset>" );
            }
            break;
        default:
            break;
    }

    Com_Printf( "\n" );
}

static void Cmd_UIRestart( void )
{ // synchronous; the UI itself must never run ui_restart (no deferred commands yet)
    CL_ShutdownUI(); 
    CL_InitUI(); 
}

static void Cmd_UIKey( void )
{
    if ( Cmd_Argc() < 2 )
    {
        Com_Printf( CL_UI_LOG "usage: ui_key <keycode>\n");
        return;
    }

    if ( !cl_uiLoaded )
    {
        Com_Printf( CL_UI_LOG "ui_key: UI is not loaded\n" );
        return;
    }

    int key = atoi( Cmd_Argv( 1 ) );
    cl_ui.KeyEvent( key, 1 );
    cl_ui.KeyEvent( key, 0 );
}

static void Cmd_UIDumpDraw( void )
{
    if ( Cmd_Argc() < 3 )
    {
        Com_Printf( CL_UI_LOG "usage: ui_dumpdraw [width, height]\n... no arguments provided, starting ui_dumpdraw with 1920x1080:^3\n" );
    }

    if ( !cl_uiLoaded )
    {
        Com_Printf( CL_UI_LOG "ui_dumpdraw: UI is not loaded\n" );
        return;
    }

    uiFrame_t frame;
    frame.width  = Cmd_Argv( 1 )[0] ? atoi( Cmd_Argv( 1 ) ) : 1920;
    frame.height = Cmd_Argv( 2 )[0] ? atoi( Cmd_Argv( 2 ) ) : 1080;
    frame.time   = 0;

    if ( frame.width <= 0 || frame.height <= 0 )
    {
        Com_Printf( CL_UI_LOG "ui_dumpdraw: width or height is out of bounds or invalid\n");
        return;
    }

    cl_uiDrawList.numCmds = 0;
    cl_uiDrawList.textUsed = 0;

    cl_ui.Refresh( &frame, &cl_uiDrawList );

    Com_Printf(
        "ui_dumpdraw %d %d:\n",
        frame.width, frame.height
    );

    for ( int i = 0; i < cl_uiDrawList.numCmds; i++ )
    {
        CL_UI_PrintCmd( i, &cl_uiDrawList.cmds[i], &cl_uiDrawList );
    }

    Com_Printf(
        "UI Command Count: %d\n"
        "UI Text Bytes Used: %d\n"
        "--- ui_dumpdraw finished ---\n",
        cl_uiDrawList.numCmds,
        cl_uiDrawList.textUsed
    );
}

void CL_UIRegisterCommands( void )
{
    Cmd_Create( "ui_restart", Cmd_UIRestart );
    Cmd_Create( "ui_key", Cmd_UIKey );
    Cmd_Create( "ui_dumpdraw", Cmd_UIDumpDraw );
}