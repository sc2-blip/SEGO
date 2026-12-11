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
    // build <exe dir>/<name><lib_ext> in a MAX_OSPATH gated buffer
    //  a bare name makes dlopen search sys folders & not ours

    // Win32: LoadLibraryA; POSIX: dlopen with RTLD_NOW | RTLD_LOCAL
    // failures: print the full path and the Os reason, return NULL
    //  Win32 reason: GetLastError(); POSIX Reason: dlerror()
    // return handle

    return NULL;
}

void *S_GetProcAddress( void *lib, const char *symbol )
{
    // NULL lib: return NULL
    // Win32: GetProcAddress; POSIX: dlsym
    if ( !lib )
    {
        return NULL;
    }

    return NULL;
}

void S_UnloadLibrary( void *lib )
{
    // NULL Lib: nothing to do, return
    // Win32: FreeLibrary ; POSIX: dlclose
}