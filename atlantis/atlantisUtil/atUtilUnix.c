/*
 * \ingroup atUtil
 Stuff possibly needed for atlantis conversion to unix.
 RAS 10/5/2006
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atlantisMem.h>


void _spawnlp( int mode, char *fname, char *arg0 )
{
	fprintf( stderr, "_spawnlp unimplemented\n" );
	abort();
}

int _isnan( FPTYPE v ) { return isnan( v ); }
inline int _finite( FPTYPE v ) { return isfinite( v ); }

//#define _finite isfinite



