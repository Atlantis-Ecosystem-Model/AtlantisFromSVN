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
	double *v;
	double *r;
	double *g;
	double *b;
} colourtable;

/* Prototypes */
colourtable	*readCT(char *fname);
void		valcolour(double v, colourtable ct,
			  double *r, double *g, double *b);
