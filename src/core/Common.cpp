#include <ctime>

#include "Local.h"

void Com_Frame( void )
{
	if ( S_SignalCaught() )
	{
		Com_Quit();
	}

	const char *line = S_ConsoleInput();

	if ( line )
	{
		Cmd_Execute( line );
	}
}

void Com_Init( int argc, char **argv )
{
	S_InitSignals();
	S_InitConsoleAnsi();

	com_seed = (uint32_t)time( NULL );
	Com_Printf( "^3[SEED]^7 %u\n", com_seed );
	Com_Rand( &com_seed );

	S_MemInit();
	Cmd_Init();
	Cvar_Init();

	Cvar_Create( "name", "Player", CVAR_ARCHIVE );
	Cvar_Create( "version", "SEGO 0.0.1", CVAR_ROM );

	S_SystemInit();
	FS_Init();

	Snd_Init();
	Snd_DecodeInit();

	CL_UIRegisterCommands();
	CL_InitUI();

	Com_StartupArgs( argc, argv );

	Com_Printf( "^2SEGO initialized^7\n^g use \"cmdlist\" for a list of commands\n" );
}

void Com_Quit( void )
{
	CL_ShutdownUI();
	Con_Shutdown();
	Snd_Shutdown();
	FS_Shutdown();
	S_MemShutdown(); // audits what no one freed
	exit( 0 );
}
