/*********************************************************************

    File:           athdiff.c
    
    Created:        Tue Jan 16 11:23:32 EST 2006
    
    Author:         Beth Fulton
                    CSIRO Division of Marine and Atmospheric Research
    
    Purpose:        This file contains routines which perform horizontal diffusion.
    
    Arguments:      See below

    Returns:        void
    
    Revisions:      
*********************************************************************/

#include <stdio.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>

/* Vertical mixing in the water column */
void hdiffBMwc(MSEBoxModel *bm, double ***newval)
{
    int b = 0;
	int nb = 0;
	int bb = 0;
    int k = 0;
    int n = 0;
	int nnconn = 0;
    double dt = bm->dt;

	if( verbose )
		fprintf(stderr,"Entering vdiffBMwc\n");

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
        Box *bp = &bm->boxes[b];

	if( bp->type != BOUNDARY ) {
	    /* Loop over each tracer */
	    for(n=0; n<bm->ntracer; n++) {
		/* Skip tracers not in water column */
		if( !bm->tinfo[n].inwc )
		    continue;

		/* Don't mix water variable! */
		if( n==bm->waterid )
		    continue;

		/* Collect tracer values for do diffusion for each layer in each adjoining box */
		for(k=0; k<bp->nz; k++){
			nnconn = bm->boxes[b].nconn-1;
			for(nb=0; nb<bm->boxes[b].nconn; nb++){
				bb = bm->boxes[b].ibox[nb];
			    bm->hc[nb] = newval[bb][k][n];
				bm->hx[nb] = bm->boxes[bb].inside.x;
			}

			/* Calculate diffusion */
			diffusion1d(nnconn,bm->hc,bm->hx,bm->hk,bm->hx,dt,bm->a_wc);

			/* Store new values */
			for(nb=0; nb<bm->boxes[b].nconn; nb++){
				bb = bm->boxes[b].ibox[nb];
				newval[bb][k][n] = bm->hc[nb];
			}
		}
		}
    }
	}
}
