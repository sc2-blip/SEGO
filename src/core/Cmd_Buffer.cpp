#include "Local.h"

#define CBUF_LOG "^3[CBUF]^7 "

static char     cbuf_text[MAX_CMD_BUFFER];
static int      cbuf_size;
static int      cbuf_warned;

void Cbuf_AddText( const char *text )
{
    int     len;

    if ( !text )
    {
        return;
    }

    len = strlen( text );

    if ( cbuf_size + len + 1 > MAX_CMD_BUFFER )
    {
        if ( !cbuf_warned )
        {
            Com_Printf( CBUF_LOG "overflow, dropped: %s\n", text );
            cbuf_warned = 1;
        }

        return;
    }

    memcpy( cbuf_text + cbuf_size, text, len );
    cbuf_size += len;
    cbuf_text[cbuf_size++] = '\n';
}

void Cbuf_Execute()
{
    char line[MAX_CMD_LINE];
    int  i;
    int  len;

    while ( cbuf_size > 0 )
    {
        i = 0;
        while ( i < cbuf_size && cbuf_text[i] != '\n' && cbuf_text[i] != '\r' )
        {
            i++;
        }

        len = i; 
        if ( len > MAX_CMD_LINE - 1 )
        {
            len = MAX_CMD_LINE - 1;
        }

        memcpy( line, cbuf_text, len );
        line[len] = '\0';

        // remove the line before running it, the command may add text
        if ( i < cbuf_size )
        {
            i++;
        }

        // void *memmove( void *dest, const void *src, size_t count );
        // void * a pointer to bytes of any type 
        cbuf_size -= i;
        memmove( cbuf_text, cbuf_text + i, cbuf_size );

        Cmd_Execute( line );
    }

    cbuf_warned = 0;
}