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

/* Horizontal mixing in the water column */
void hdiffBMwc(MSEBoxModel *bm, double ***newval, FILE *llogfp)
{
    int b = 0;
	int nb = 0;
	int bb = 0;
    int k = 0;
    int n = 0;
	int nnconn = 0;
    double dt = bm->dt;

	if( verbose )
		fprintf(stderr,"Entering hdiffBMwc\n");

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

		/* Collect tracer values for doing diffusion for each layer in each adjoining box */
        nnconn = bm->boxes[b].nconn;
		for(k=0; k<bp->nz; k++){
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

/* Horizontal mixing in the water column done as simple weighted averaging */
void filler_hdiffBMwc(MSEBoxModel *bm, double ***newval, FILE *llogfp)
{
    int b = 0;
	int nb = 0;
	int bb = 0;
    int k = 0;
    int n = 0;
	int nnconn = 0;
    double dt = bm->dt;
    double flushin_days, flushout_days, totvol, tot_exvol, new_vol, new_avg_val, added_tr, removed_tr, part_ex;
    
	if( verbose )
		fprintf(stderr,"Entering filler_hdiffBMwc\n");
    
    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
        Box *bp = &bm->boxes[b];
        
        if( bp->type != BOUNDARY ) {
            /* Loop over each tracer */
            
            for(n=0; n<bm->ntracer; n++) {
                /* Skip tracers not in water column */
                if( !bm->tinfo[n].inwc )
                    continue;
                
                if ((bm->do_availflag && !bm->tinfo[n].flagid) || (bm->tinfo[n].partic && !bm->tinfo[n].passive)) {
                    // Can do these so let the code flow
                } else
                    continue;  // As not allow to move it
                
                /* Don't mix water variable! */
                if( n==bm->waterid )
                    continue;
                
                /* Collect tracer values for doing diffusion for each layer in each adjoining box */
                for(k=0; k<bp->nz; k++){
                    for(nb=0; nb<bm->max_nconn; nb++){
                        bm->hc[nb] = 0.0;
                    }
                    for(nb=0; nb<bm->nbox; nb++){
                        bm->hdone[nb] = 0;
                    }
                    
                    flushin_days = bm->dayt - bp->flush_in[k];
                    flushout_days = bm->dayt - bp->flush_out[k];
                    if (bm->fill_zero_exchange && ((flushin_days < bm->flush_threshold) && (flushout_days < bm->flush_threshold)))
                        continue;  // Don't do it if flushing frequent enough using the transport model
                    
                    /* Calculate exchanges */
                    nnconn = 0;
                    totvol = 0.0;
                    tot_exvol = 0.0;
                    for(nb=0; nb<bm->boxes[b].nconn; nb++){
                        bb = bm->boxes[b].ibox[nb];
                        if (!bm->hdone[bb] && (bm->boxes[bb].nz > k)) {
                            bm->hc[nnconn] = newval[bb][k][n] * bm->boxes[bb].volume[k] * bm->wc_kz * bm->boxes[bb].horizmix * dt;
                            bm->hx[nnconn] = bm->boxes[bb].volume[k] * bm->wc_kz * bm->boxes[bb].horizmix * dt;
                            totvol += bm->boxes[bb].volume[k] * bm->boxes[bb].volume[k] * bm->wc_kz * dt;
                            tot_exvol += bm->boxes[bb].volume[k] * bm->boxes[bb].volume[k] * bm->wc_kz * dt;
                            nnconn++;
                        }
                        bm->hdone[bb] = 1;
                    }
                    // Add on local box
                    bm->hc[nnconn] = newval[b][k][n] * bm->boxes[b].volume[k] * bm->wc_kz * bm->boxes[b].horizmix * dt;
                    bm->hx[nnconn] = bm->boxes[b].volume[k] * bm->wc_kz * bm->boxes[b].horizmix * dt;
                    totvol += bm->boxes[b].volume[k] * bm->boxes[b].horizmix * bm->wc_kz * dt;
                    nnconn++;
                    
                    // Get weight flow rates
                    for(nb=0; nb<nnconn; nb++){
                        bm->hc[nb] /= totvol;
                    }
                    
                    /* Calculate diffusion */
                    added_tr = 0.0;
                    for(nb=0; nb<nnconn - 1; nb++){  // Flows into system
                        added_tr += bm->hc[nb];
                    }
                    removed_tr = bm->hc[nb];  // Final flow is out of the system
                    
                    /* Store new values */
                    for(nb=0; nb<bm->nbox; nb++){
                        bm->hdone[nb] = 0;
                    }
                    nnconn = 0;
                    for(nb=0; nb<bm->boxes[b].nconn; nb++){
                        bb = bm->boxes[b].ibox[nb];
                        if (!bm->hdone[bb] && (bm->boxes[bb].nz > k)) {
                            part_ex = dt * bm->boxes[b].volume[k] * (bm->hx[nnconn] / tot_exvol);
                            new_vol = bm->boxes[bb].volume[k] - bm->hx[nnconn] + part_ex;
                            
                            //fprintf(llogfp,"Time: %e %d-%d (with recieving box %d, nz: %d) tracer %d has starting value %e ", bm->dayt, b, k, bb, bm->boxes[bb].nz, n, newval[bb][k][n]);
                            
                            newval[bb][k][n] = (newval[bb][k][n] * bm->boxes[bb].volume[k] + bm->hc[nnconn] * bm->hx[nnconn] + part_ex * newval[b][k][n]) / new_vol;
                            nnconn++;
                            
                            //fprintf(llogfp,"ending value %e as new_vol: %e, tot_exvol: %e, localvol: %e, hx: %e, bbvol: %e, partex: %e\n", newval[bb][k][n], new_vol, tot_exvol, bm->boxes[b].volume[k], bm->hx[nnconn], bm->boxes[bb].volume[k], part_ex);
                            
                        }
                        bm->hdone[bb] = 1;
                    }
                    new_vol = bm->boxes[b].volume[k] + tot_exvol - bm->hx[nnconn-1];
                    new_avg_val = (newval[b][k][n] * bm->boxes[b].volume[k] + added_tr * tot_exvol - removed_tr * bm->hx[nnconn-1]) / new_vol;
                    newval[b][k][n] = new_avg_val;  // Store local value
                }
            }
        }
	}
}
