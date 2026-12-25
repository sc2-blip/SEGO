#include <cstring>
#include "Local.h"

// Safe string copy
bool S_StringCopyTrunc( char *dest, const char *src, size_t size ) 
{ 
	size_t i;

	if ( !dest || !src || size == 0 )
	{
		return false;
	}

	for ( i = 0; i < size - 1 && src[i] != '\0'; i++ )
	{
		dest[i] = src[i];
	}

	dest[i] = '\0';
	return src[i] == '\0';
}

// String Concat
bool S_StringConcat( char *dest, const char *src, size_t size )
{
	size_t end = 0;
	size_t i = 0;

	if ( !dest || !src || size == 0 )
	{
		return false;
	}

	while ( end < size && dest[end] != '\0' )
	{
		end++;
	}

	if ( end == size )
	{
		return false;
	}

	while ( end < size - 1 && src[i] != '\0' )
	{
		dest[end] = src[i];
		end++;
		i++;
	}

	dest[end] = '\0';
	return src[i] == '\0';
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
// Soon: S_StringCompareExact = case sensitive.
int S_StringCompare( const char *s1, const char *s2 )
{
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