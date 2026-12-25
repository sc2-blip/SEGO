#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <cctype>
#include <cstdint>

#include "SG_Shared.h"

#define	MAX_PRINT_MSG	4096

#define MAX_CMD_ARGS	16
#define MAX_CMD_LINE	1024
#define MAX_CMD_BUFFER  16384
#define MAX_CMDS		64

#define MAX_OSPATH			256

// System
void	            S_InitSignals( void );
int		            S_SignalCaught( void );
void               *S_LoadLibrary( const char *name );
void               *S_GetProcAddress( void *lib, const char *symbol );
void	            S_UnloadLibrary( void *lib );
void                S_GetExeDir( char *out, size_t outSize );

// Memory
void                S_MemInit( void );
void               *S_Malloc( size_t size );
void	            S_Free( void *ptr );
void	            S_MemInfo( void );
void	            S_MemShutdown ( void );
void               *S_ReAlloc( void *ptr, size_t size );

// Client
void                CL_InitUI( void );
void                CL_ShutdownUI( void );
void                CL_UIRegisterCommands( void );

// Console
[[noreturn]] void	Com_Error( const char *fmt, ... );
const char		   *S_ConsoleInput( void );
void				Com_Printf( const char *fmt, ... );
void				Com_Frame ( void );
void		        Con_Init( void );
void 				Con_Shutdown( void );	

// Common
[[noreturn]] void	Com_Quit( void );
void				Com_StartupArgs( int argc, char **argv );
void				Com_Init( int argc, char **argv );

// Commands
void		        Cmd_Init( void );
void		        Cmd_Create( const char *name, cmdFunction_t func);
void		        Cmd_Execute( const char *text );
void		        Cmd_TokenizeString( const char *text );
int			        Cmd_Argc( void );
const char         *Cmd_Argv( int index );

// C-Var
void		        Cvar_Init( void );
cvar_t	           *Cvar_Create( const char *name, const char *value, int flags );
cvar_t	           *Cvar_Find( const char *name );
void		        Cvar_Set( const char *name, const char *value);
const char         *Cvar_GetString( const char *name );
float		        Cvar_GetValue ( const char *name );
int			        Cvar_GetInteger( const char * name );
bool		        Cvar_Command( void );

// Filesystem
void                FS_Init( void );
void                FS_Shutdown( void );
void                FS_AddSearchPath( const char *path );
long                FS_ReadFile( const char *virtualPath, void **buffer );
void                FS_FreeFile( void *buffer );
int                 FS_FileExists( const char *virtualPath );

// util
const char         *Com_FormatDuration( float sec );
bool		        S_StringCopyTrunc( char *dest, const char *src, size_t size );
int			        S_StringCompare( const char *s1, const char *s2 );
bool                S_StringConcat( char *dest, const char *src, size_t size );
void		        S_SystemInit( void );
int			        S_AnsiEnabled( void );
void		        S_InitConsoleAnsi( void );

// Math helper functions
extern uint32_t     com_seed;
int		            Com_HexDigit( char c );
bool	            Com_ParseHexColor( const char *hex, byte_t *r, byte_t *g, byte_t *b );
uint32_t			Com_Rand( uint32_t *seed );
int					Com_RandInt( uint32_t *seed, int min, int max );
float				Com_RandFloat( uint32_t *seed, float min, float max );

// Audio
int			        Snd_RegisterSound( const char *name );
void	            Snd_Init( void );
void	            Snd_Shutdown( void );
void	            Snd_DecodeInit( void );