#include <cstring>
#include "Local.h"

// Safe string copy
void S_strncpyz( char *dest, const char *src, size_t size ) 
{ 
	if ( !size ) return;

	strncpy( dest, src, size ); // Eventually we'll have to stop using this
	dest[size - 1] = '\0';
}

// String Concat
void S_strcat( char *dest, size_t size, const char* src )
{
	int end = strlen( dest );

	if ( end >= size )
	{
		Com_Error("^1FATAL: S_strcat experienced overflow, check dest input\n");
	}

	S_strncpyz( dest + end, src, size - end );
}

static int S_ToLower( int c )
{
	if ( c >= 'A' && c <= 'Z' )
	{
		c += ( 'a' - 'A' );
	}

	return c;
}

// Safe string compare
// Case insensitive, 0 means a match. Negative result means s1 comes first
int S_stricmp( const char *s1, const char *s2 )
{
	// loop forever:
	//	read one character from each string as unsigned char, lower both
	//	if they differ, return the first minus the second
	//	if the first is 0, both strings ended, return 0
	//	move both pointers forward

	for ( ;; )
	{
		int c1 = S_ToLower( (unsigned char)* s1 );
		int c2 = S_ToLower( (unsigned char)* s2 );

		if ( c1 != c2 )
		{ // different
			return c1 - c2;
		}

		if ( c1 == '\0' )
		{ // ended
			return 0;
		}

		s1++;
		s2++;
	}
}

const char *Com_FormatDuration( float sec )
{
	static char buf[32];
	int s = (int)sec;
	int h = s / 3600;
	int m = ( s - h * 3600 ) / 60;
	s = s - h * 3600 - m * 60;

	if ( h > 0 )
	{
		snprintf( buf, sizeof( buf ), "%dh %dm %ds", h, m, s );
	}
	else if ( m > 0 )
	{
		snprintf( buf, sizeof( buf ), "%dm %ds", m, s );
	}
	else
	{
		snprintf( buf, sizeof( buf ), "%ds", s );
	}

	return buf;
}