#include "Local.h"

// Hex Color Code Functions

int Com_HexDigit( char c )
{
	if ( c >= '0' && c <= '9' ) return c - '0';
	if ( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
	if ( c >= 'A' && c <= 'F' ) return c - 'A' + 10;

	return -1;
}

bool Com_ParseHexColor( const char *hex, byte_t *r, byte_t *g, byte_t *b )
{
	int i;

	for ( i = 0; i < 6; i++ ) {
		if ( Com_HexDigit( hex[i] ) < 0 ) {
			return false;
		}
	}

	*r = ( Com_HexDigit( hex[0] ) << 4 ) | Com_HexDigit( hex[1] );
	*g = ( Com_HexDigit( hex[2] ) << 4 ) | Com_HexDigit( hex[3] );
	*b = ( Com_HexDigit( hex[4] ) << 4 ) | Com_HexDigit( hex[5] );

	return true;
}

// Random Number "Generation" Functions

// Global com_seed for rand calls that don't GAF about a seed...
// Gets set in Common.cpp -> Com_Init() at runtime
uint32_t	com_seed;

uint32_t Com_Rand( uint32_t *seed )
{ // PCG random: every bit usable
	uint32_t x = *seed;

	*seed = x * 747796405u + 2891336453u;

	x ^= x >> ( ( x >> 28 ) + 4 );
	x *= 277803737u;

	return x ^ ( x >> 22 );
}

int Com_RandInt( uint32_t *seed, int min, int max )
{ // Returns min <= x <= max
	// assert that max is not below min
	assert( max >= min );

	uint64_t range = (uint64_t)( (int64_t)max - min + 1 );
	
	range *= Com_Rand( seed );
	range = range >> 32;
	
	range += min;
	return (int)range;
}

float Com_RandFloat( uint32_t *seed, float min, float max )
{ // Returns min <= x <= max; 0 to 1 never returns just 1
	float x = (float)( Com_Rand( seed ) >> 8 );

	x /= 16777216.0f;

	x *= ( max - min );
	x += min;

	return x;
}


