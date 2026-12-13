// CL_UI.cpp

#include "Local.h"
#include "UI_Public.h"

#define CL_UI_LOG "^3[Client UI]^7 "

static void        *cl_uiLib;
static uiExport_t   cl_ui;
static int          cl_uiLoaded;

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

    // call UI_GetAPI with UI_API_VERSION, &imports, &cl_ui
    // result NOT UI_API_VERSION: print engine & dll versions, unload & return
    //  0 means the DLL refused arguments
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

    // exports not all valid; print unload & return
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
    // not loaded: return
    // Shutdown first, its code lives in DLL
    // unload, clear CL_UI, clear the loaded flag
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