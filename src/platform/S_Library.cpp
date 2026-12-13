// S_Library.cpp

#include "Local.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#define LIB_LOG     "^3[Library]^7 "

#if defined( _WIN32 )
#define LIB_EXT     ".dll"
#elif defined( __APPLE__ )
#define LIB_EXT     ".dylib"
#else
#define LIB_EXT     ".so"
#endif

void *S_LoadLibrary( const char *name )
{
    char exeDir[MAX_OSPATH];
    char path[MAX_OSPATH];
    S_GetExeDir( exeDir, sizeof( exeDir ) );

    // build <exe dir>/<name><lib_ext> in a MAX_OSPATH gated buffer
    // GCC likes to note that exeDir can fill 256 bytes, and as such
    // the path can be cut short. so length check + snprintf in one go
    int len = snprintf( path, sizeof( path ), "%s/%s%s", exeDir, name, LIB_EXT );
    if ( len < 0 || len >= (int)sizeof( path ) ) 
    {
        Com_Printf( LIB_LOG "lib path too long:\n" LIB_LOG "%s\n", path );
        return NULL;
    }

#ifdef _WIN32
    HMODULE library = LoadLibraryA( path );
    if ( !library )
    {
        Com_Printf( LIB_LOG "couldn't load %s, error %lu\n", path, GetLastError() );
		return NULL;
    }

    Com_Printf( LIB_LOG "loaded %s\n", path );
    return (void *)library;
#else
    void *library = dlopen( path, RTLD_NOW | RTLD_LOCAL );
    if ( !library )
    {
        Com_Printf( LIB_LOG "couldn't load %s, error %s\n", path, dlerror() );
        return NULL;
    }

    Com_Printf( LIB_LOG "loaded %s\n", path );
    return library;
#endif
}

void *S_GetProcAddress( void *lib, const char *symbol )
{
    // NULL lib: return NULL
    // Win32: GetProcAddress; POSIX: dlsym
    if ( !lib )
    {
        return NULL;
    }

#ifdef _WIN32
    FARPROC proc = GetProcAddress( (HMODULE)lib, symbol );
    if ( !proc )
    {
        Com_Printf( LIB_LOG "couldn't retrieve address of %s, error %lu\n", symbol, GetLastError() );
        return NULL;
    }

    return (void *) proc;
#else
    void *proc = dlsym( lib, symbol );
    if ( !proc )
    {
        Com_Printf( LIB_LOG "could not retrieve address of %s, error %s\n", symbol, dlerror() );
        return NULL;
    }

    return proc;
#endif 
}

void S_UnloadLibrary( void *lib )
{
    // NULL Lib: nothing to do, return
    // Win32: FreeLibrary ; POSIX: dlclose
    if ( !lib )
    {
        return;
    }

#ifdef _WIN32
    BOOL status = FreeLibrary( (HMODULE)lib );
    if ( !status ) 
    {
        Com_Printf( LIB_LOG "library not freed, error %lu\n", GetLastError() );
        return;
    }
#else
    int status = dlclose( lib );
    if ( status != 0 ) 
    {
        Com_Printf( LIB_LOG "library not freed, error %s\n", dlerror() );
        return;
    }
#endif
}