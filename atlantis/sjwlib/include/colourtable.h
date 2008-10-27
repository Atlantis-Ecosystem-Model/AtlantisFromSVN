/*********************************************************************

    File:           colourtable.h
    
    Created:        Mon May 16 15:24:46 EST 1994
    
    Author:         Stephen Walker
                    CSIRO Division of Oceanography
    
    Purpose:        Include file for colourtable data structures
    
    Revisions:      none

    $Id$

*********************************************************************/

typedef struct
{
	int n;
	FPTYPE *v;
	FPTYPE *r;
	FPTYPE *g;
	FPTYPE *b;
} colourtable;

/* Prototypes */
colourtable	*readCT(char *fname);
void		valcolour(FPTYPE v, colourtable ct,
			  FPTYPE *r, FPTYPE *g, FPTYPE *b);
