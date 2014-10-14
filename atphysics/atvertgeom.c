/*********************************************************************

    File:           atvertgeom.c

    Created:        Wed Jun 14 12:40:34 EST 1995

    Author:         Stephen Walker
                    CSIRO Division of Oceanography

    Purpose:        This file contains routines which
					calculate various values associated
					with the model vertical geometry

    Arguments:      See below

    Returns:        void

    Revisions:      8/8/2004 EA Fulton
					Ported across the code from the southeast (sephys) model

					17/11/2004 EA Fulton
					Converted original routine definitions from
					void
					routine_name(blah,blahblah)
					int blah;
					double blahblah;

					to

					void routine_name(int blah, double blahblah)


					17-06-2009 Bec Gorton
					Uncommented a check to see if the number of layers calculated makes sense.

					27-08-2009 Bec Gorton
					Added code to set the numLayers value after the nz has been calculated. This means that from then
					on in the numLayers values should be correct and the numlayers value written to the output netcdf file
					will be correct. This is important as cdfDistiller (which can be used to create a new input netcdf file from
					an output file) will use the numLayers value that is read in to slide the nz values.


*********************************************************************/

#include <stdio.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>

/* Local prototypes */
void check_wc_dz(MSEBoxModel *bm, FILE *llogfp);
void check_sed_dz(MSEBoxModel *bm, FILE *llogfp);
void insert_sed_layer(SedModel *sm, int k);
void delete_sed_layer(SedModel *sm, int k);
void copy_sed_layer(SedModel *sm, int src_k, int dst_k);
void clear_sed_layer(SedModel *sm, int k);


void vertgeom(MSEBoxModel *bm, FILE *llogfp)
{
    /* Check water column dz values and reset if necessary */
    check_wc_dz(bm, llogfp);
    /* Check sediment dz values and re-grid if necessary */
    check_sed_dz(bm, llogfp);
    /* Adjust layer coordinates to reflect changes in cell thicknesses */
    layer_coords(bm, llogfp);
    /* Re-calculate cell volumes */
    volume_from_dz(bm);
}

/* Routine to calculate layer thicknesses from layer volumes */
void dz_from_volume(MSEBoxModel *bm)
{
    int b = 0;
    int k = 0;

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
	Box *bp = &bm->boxes[b];
	SedModel *sm = &bm->boxes[b].sm;
	double a = bp->area;

	/* Loop over each water column layer */
	for( k=0; k<bp->nz; k++)
	    bp->dz[k] = bp->volume[k]/a;

	/* Loop over each sediment layer */
	for( k=sm->topk; k<sm->nz; k++)
	    sm->dz[k] = sm->volume[k]/a;
    }
}

/* Routine to calculate the number of water column layers in
 * each box. This is done by adding up the nominal_dz values
 * until we reach a thickness of 0-botz.
 */
void nz_from_nomdz(MSEBoxModel *bm)
{
    int b = 0;
    double diff;

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
		Box *bp = &bm->boxes[b];
		double z = bp->botz;
		int k = 0;
		double totdz = 0.0;
		double totnomdz = 0.0;

		/* Check if bottom depth greater than allowed */
		if(z < bm->maxwcbotz){
			warn("Box %d has a depth %e greater than the maxwcbotz. Please adjust your bgm file and try again\n", b, z);
			z = bm->maxwcbotz;
		}

		/* Loop over the nominal_dz values until we reach the surface */
		while( z < -0.001 && k < bm->wcnz ) {
			z += bm->nom_dz[b][k];
			k++;
		}
		bp->nz = k;

		if(z < -0.001){
			fprintf(stderr, "Box %d botz is %e\n", b, bp->botz);
			for(k = 0; k < bp->nz; k++){
				fprintf(stderr, "Nominal_dz for layer %d is %e\n", k, bm->nom_dz[b][k]);
			}
			quit("box %d doesn't have enough layers. The sum of your nominal_dz values should be greater than botz. Check your initial conditions netcdf file.\n", b);
		}

		totdz = 0.0;
		totnomdz = 0.0;

		/* Check whether sum of dz > maxwcbotz */
		for(k=0; k<bp->nz; k++){
			totdz += bp->dz[k];
			totnomdz += bm->nom_dz[b][k];
            
            fprintf(bm->logFile, "box%d-%d now has nomdz: %e\n", b, k, bm->nom_dz[b][k]);

		}
		if(fabs(totdz - (- 1.0 * bp->botz)) > buffer_rounding){
			diff = totdz - (- 1.0 * bp->botz);

			warn("Sum of dz (%e) in box %d is greater than botz (%e) for that box in bgm file. Difference = %e - correct and retry\n", totdz, b, - 1.0 * bp->botz, diff);
			fprintf(bm->logFile, "WARNING - Sum of dz (%e) in box %d is greater than botz (%e) for that box in bgm file. Difference = %e - correct and retry\n", totdz, b, - 1.0 * bp->botz, diff);

		}
		if(fabs(totnomdz - (- 1.0 * bp->botz)) > buffer_rounding){
			warn("Sum of nominal_dz (%e) in box %d is greater than botz (%e) for that box in bgm file - this will impact number of layers calculated for the box - correct and retry\n", totnomdz, b, - 1.0 * bp->botz);
			fprintf(bm->logFile, "WARNING - Sum of nominal_dz (%e) in box %d is greater than botz (%e) for that box in bgm file - this will impact number of layers calculated for the box - correct and retry\n", totnomdz, b, - 1.0 * bp->botz);
		}

		if(bp->nz != bp->numlayers){
			warn("The numLayers value for box %d is %d but the number of layers calculated based on nominal_dz is %d - check and retry.\n", b, bp->numlayers, bp->nz);
			fprintf(bm->logFile, "WARNING - The numLayers value for box %d is %d but the number of layers calculated based on nominal_dz is %d - check and retry.\n", b, bp->numlayers, bp->nz);
		}
		bp->numlayers = bp->nz;

		/* Check whether sum of dz > maxwcbotz */
		/*for(k=0; k<bp->nz; k++){
			totdz += bp->dz[k];
			totnomdz += bm->nom_dz[b][k];
		}
		if(totdz > (- 1.0 * bp->botz))
			quit("Sum of dz in box %d is greater than botz for that box in bgm file - correct and retry\n", b);

		if(totnomdz > (- 1.0 * bp->botz))
			quit("Sum of nominal_dz in box %d is greater than botz for that box in bgm file - this will impact number of layers calculated for the box - correct and retry\n", b);

		*/
    }

//    for(b=0; b<bm->nbox; b++) {
//    	Box *bp = &bm->boxes[b];
//    	fprintf(bm->logFile, "%d ", bp->numlayers );
//    }
//    fprintf(bm->logFile, "\n");
//    abort();
}

/* Routine to calculate layer volumes from layer thicknesses */
void volume_from_dz(MSEBoxModel *bm)
{
    int b = 0;
    int k = 0;

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
		Box *bp = &bm->boxes[b];
		SedModel *sm = &bm->boxes[b].sm;
		double a = bp->area;

		/* Loop over each water column layer */
		for( k=0; k<bp->nz; k++){
			bp->volume[k] = bp->dz[k]*a;
         }

		/* Loop over each sediment layer */
		for( k=sm->topk; k<sm->nz; k++){
			sm->volume[k] = sm->dz[k]*a;
        }
    }
}

/* Routine to calculate layer coordinates */
void layer_coords(MSEBoxModel *bm, FILE *llogfp)
{
    int b = 0;
    int k = 0;

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
		Box *bp = &bm->boxes[b];
		SedModel *sm = &bm->boxes[b].sm;

		/* Water column values */
		bp->gridz[0] = bp->botz;
		for(k=0; k<bp->nz; k++) {
			bp->gridz[k+1] = bp->gridz[k] + bp->dz[k];
			bp->cellz[k] = (bp->gridz[k] + bp->gridz[k+1])/2.0;
		}

		/* Sediment values */
		sed_layer_coords(sm);
    }
}

void sed_layer_coords(SedModel *sm)
{
    int k = 0;
    for(k=0; k<sm->topk; k++) {
    	sm->gridz[k] = 0.0;
    	sm->dz[k] = 0.0;
    }
    sm->gridz[sm->topk] = 0.0;
    for(k=sm->topk; k<sm->nz; k++) {
    	sm->gridz[k+1] = sm->gridz[k] - sm->dz[k];
    	sm->cellz[k] = (sm->gridz[k] + sm->gridz[k+1])/2.0;
    }
}

/* Routine to check water column dz values and reset
 * to nominal values if outside tolerance
 */
void check_wc_dz(MSEBoxModel *bm, FILE *llogfp)
{
    int b = 0;
    int k = 0;

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
		Box *bp = &bm->boxes[b];
		for(k=0; k<bp->nz; k++) {
			if( bp->dz[k] > bm->nom_dz[b][k]*(1.0+bm->wc_dz_tol) || bp->dz[k] < bm->nom_dz[b][k]*(1.0-bm->wc_dz_tol) ) {
				if( verbose > 1 )
					fprintf(stderr,"check_wc_dz: Resetting dz in box %d, layer %d from %g to %g\n",b,k,bp->dz[k],bm->nom_dz[b][k]);
				fprintf(bm->logFile,"check_wc_dz: Resetting dz in box %d, layer %d from %g to %g\n",b,k,bp->dz[k],bm->nom_dz[b][k]);
				bp->dz[k] = bm->nom_dz[b][k];
			}
		}
    }
}

/* Routine to check sediment dz values.
 * Sediment layers will be re-distributed if necessary
 */
void check_sed_dz(MSEBoxModel *bm, FILE *llogfp)
{
    int b = 0;
    int k = 0;

    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
	SedModel *sm = &bm->boxes[b].sm;

	/* Check for very thin layers (except surface layer) */
	for(k=sm->topk+1; k<sm->nz; k++) {
	    if( sm->dz[k] < sm->mindz ) {
		/* Merge with next layer down or up */
	    	fprintf(bm->logFile,"check_sed_dz: Merge with next layer down or up\n");

		if( k < sm->nz-1 )
		    transfer_sed(sm,k,k+1,sm->dz[k]);
		else
		    transfer_sed(sm,k,k-1,sm->dz[k]);
	    }
	}

	/* Check for surface layer becoming too thick */
	if( sm->nz > 1 ) {
	    while( sm->dz[sm->topk] > sm->maxdz ) {
		/* Are any empty layers available */
		if( sm->topk > 0 ) {
		    /* Use up an empty layer, inserting an empty layer
		     * below the current top layer, and then transferring
		     * sediment into it
		     */
			fprintf(bm->logFile,"check_sed_dz: Use up empty layer\n");
		    insert_sed_layer(sm,sm->topk);
		    transfer_sed(sm,sm->topk,sm->topk+1,sm->maxdz-sm->mindz);
		}
		else {
			fprintf(bm->logFile,"check_sed_dz: Create extra layer\n");
		    /* Special case for 2 layers */
		    if( sm->nz == 2 ) {
			transfer_sed(sm,sm->topk,sm->topk+1,sm->dz[0]-sm->mindz);
		    }
		    else {
			/* No empty layers - merge the bottom two layers */
			transfer_sed(sm,sm->nz-2,sm->nz-1,sm->dz[sm->nz-2]);
			/* Now insert an empty layer below the current top layer,
			 * and then transfer sediment into it
			 */
			insert_sed_layer(sm,sm->topk);
			transfer_sed(sm,sm->topk,sm->topk+1,sm->maxdz-sm->mindz);
		    }
		}
	    }
	}
    }
}

/* This subroutine transfers sediment from one
 * layer to another layer. The source layer must be non-empty.
 * The destination layer may be empty, but must be adjacent
 * to a non-empty layer. If the entire contents of the source
 * layer are transferred, it is deleted.
 */
void transfer_sed(SedModel *sm, int src_k, int dst_k, double a)
/* SedModel *sm   pointer to sdiment model
   src_k          index of source layer
   dst_k          index of destination layer
   a              thickness of material to transfer */
{
    int n = 0;
    double ddz = sm->dz[dst_k];

    if( src_k < sm->topk || src_k >= sm->nz )
	quit("transfer_sed: Invalid source index (%d)\n",src_k);
    if( a > sm->dz[src_k] )
	quit("transfer_sed: Too much material to transfer\n");
    if( dst_k < 0 || dst_k >= sm->nz )
	quit("transfer_sed: Invalid destination index (%d)\n",dst_k);

    sm->dz[src_k] -= a;
    sm->dz[dst_k] += a;
    for(n=0; n<sm->ntr; n++)
	sm->tr[dst_k][n] = (sm->tr[src_k][n]*a+sm->tr[dst_k][n]*ddz)/(a+ddz);

    /* In general, we don't need to worry about other
     * variables here - they get re-calculated elsewhere.
     * However, if the destination cell is initially
     * empty, we might as well transfer sensible values
     * across.
     */
    if( ddz == 0.0 ) {
	sm->filltime[dst_k] = sm->filltime[src_k];
	sm->css[dst_k] = sm->css[src_k];
	sm->porosity[dst_k] = sm->porosity[src_k];
	sm->dissol_kz[dst_k] = sm->dissol_kz[src_k];
	sm->partic_kz[dst_k] = sm->partic_kz[src_k];
    }

    /* If we transferred the entire contents of the source layer,
     * delete it
     */
    if( sm->dz[src_k] <= 0.0 )
	delete_sed_layer(sm,src_k);
}

/* This subroutine inserts an empty sediment layer
 * making the new layer the kth layer. You cannot insert
 * a layer above the current surface layer
 * or if the maximum number of layers are already present.
 * After a new layer is inserted, you should immediately
 * transfer some sediment into it. Zero thickness layers
 * in the middle of the sediment are very undesirable!
 */
void insert_sed_layer(SedModel *sm, int k)
/* SedModel *sm   pointer to sediment model
   k              index  of layer to be created */
{
    int kk = 0;

    if( k < sm->topk || k >= sm->nz )
	quit("insert_sed_layer: invalid layer number (%d)\n",k);
    if( sm->topk == 0 )
	quit("insert_sed_layer: too many layers\n");

    /* Move overlying layers up */
    for(kk=sm->topk; kk<=k; kk++)
	copy_sed_layer(sm,kk,kk-1);

    /* Clear new layer */
    clear_sed_layer(sm,k);
    /* Adjust top index */
    sm->topk -= 1;
}

/* This subroutine deletes the kth sediment layer. It will
 * not allow you to delete the surface layer,
 * or a layer with non-zero thickness. Thus,
 * to delete an intermediate layer, it is first necessary
 * to transfer its contents to some other layer,
 * leaving it empty (zero dz).
 */
void delete_sed_layer(SedModel *sm, int k)
/* SedModel *sm    pointer to sediment model
   k               index  of layer to be deleted */
{
    int kk = 0;

    if( k <= sm->topk || k >= sm->nz )
	quit("delete_sed_layer: invalid layer number (%d)\n",k);
    if( sm->dz[k] > 0.0 )
	quit("delete_sed_layer: Cannot delete non-empty layer (%d)\n",k);

    /* Layer is empty, so all we need to do is
     * shift overlying layers down
     */
    for(kk=k-1; kk>=sm->topk; kk--)
	copy_sed_layer(sm,kk,kk+1);

    /* Clear old top layer, and point to new one */
    clear_sed_layer(sm,sm->topk);
    sm->topk += 1;
}

/* This routine copys the contents of one sediment layer
 * to another
 */
void copy_sed_layer(SedModel *sm, int src_k, int dst_k)
{
    int n = 0;

    if( src_k < 0 || src_k >= sm->nz ||
	dst_k < 0 || dst_k >= sm->nz )
	quit("copy_sed_layer: Invalid index (src=%d, dst=%d)\n",src_k,dst_k);

    for(n=0; n<sm->ntr; n++)
	sm->tr[dst_k][n] = sm->tr[src_k][n];
    sm->volume[dst_k] = sm->volume[src_k];
    sm->dz[dst_k] = sm->dz[src_k];
    sm->gridz[dst_k] = sm->gridz[src_k];
    sm->cellz[dst_k] = sm->cellz[src_k];
    sm->filltime[dst_k] = sm->filltime[src_k];
    sm->css[dst_k] = sm->css[src_k];
    sm->porosity[dst_k] = sm->porosity[src_k];
    sm->dissol_kz[dst_k] = sm->dissol_kz[src_k];
    sm->partic_kz[dst_k] = sm->partic_kz[src_k];
    /*sm->partic_kz[dst_k] = sm->partic_kz[src_k]; - duplicate, remove ?*/
}


/* This routine clears the contents of one sediment layer */
void clear_sed_layer(SedModel *sm, int k)
{
    int n = 0;

    if( k < 0 || k >= sm->nz )
	quit("clear_sed_layer: Invalid index (%d)\n",k);

    for(n=0; n<sm->ntr; n++)
	sm->tr[k][n] = 0.0;
    sm->volume[k] = 0.0;
    sm->dz[k] = 0.0;
    sm->gridz[k] = 0.0;
    sm->cellz[k] = 0.0;
    sm->filltime[k] = 0.0;
    sm->css[k] = 0.0;
    sm->porosity[k] = 0.0;
    sm->dissol_kz[k] = 0.0;
    sm->partic_kz[k] = 0.0;
    /* sm->partic_kz[k] = 0.0;	- duplicate, remove ? */
}
