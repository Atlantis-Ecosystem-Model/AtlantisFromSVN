/*
 * \ingroup atUtil
 Stuff possibly needed for atlantis conversion to unix.
 RAS 10/5/2006
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <atlantisMem.h>


void _spawnlp( int mode, char *fname, char *arg0 )
{
	fprintf( stderr, "_spawnlp unimplemented\n" );
	abort();
}

int _isnan( double v ) { return isnan( v ); }
int _finite( double v ) { return isfinite( v ); }
