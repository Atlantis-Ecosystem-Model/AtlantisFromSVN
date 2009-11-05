/**
 *	\file The C file containing the functions that allocation and free the atHarvestStructure.
 *
 *
 *
 *	@author Bec Gorton 28/Nov/2008
 *
 *	Revisions:
 *
 *
 *	28-10-2009 Bec Gorton
 *	Added the new arrays that have been moved into this module.
 *
 *	02-11-2009 Bec Gorton
 *	Removed references to closeHarvestFile - this has been replaced with the generic closeAtlantisOutputFile function.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atHarvest.h"

/**
 * \brief Allocate the harvest structure.
 *
 */
void allocateHarvestStruct(MSEBoxModel *bm) {

	bm->atHarvestModule = (atHarvestStructure *) malloc(sizeof(atHarvestStructure));

	bm->atHarvestModule->anncatchfp = NULL;
	bm->atHarvestModule->annreccatchfp = NULL;
	bm->atHarvestModule->anncpffp = NULL;
	bm->atHarvestModule->anndpffp = NULL;
	bm->atHarvestModule->anndiscardfp = NULL;
	bm->atHarvestModule->anneffortfp = NULL;

	/* Allocate the arrays*/
	bm->atHarvestModule->k_cover = AllocInit2DArrayDouble(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->atHarvestModule->selectivity = AllocInit3DArrayDouble(2, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->atHarvestModule->FFCDR = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->atHarvestModule->CatchSum = AllocInit2DArrayDouble(3, bm->K_num_tot_sp, 0.0);
	bm->atHarvestModule->checkedbox = ( int * ) i_alloc1d ( bm->nbox );

}

void freeHarvestStruct(MSEBoxModel *bm) {

	closeAtlantisOutputFile(bm->atHarvestModule->anncatchfp);
	closeAtlantisOutputFile(bm->atHarvestModule->annreccatchfp);
	closeAtlantisOutputFile(bm->atHarvestModule->anncpffp);
	closeAtlantisOutputFile(bm->atHarvestModule->anndpffp);
	closeAtlantisOutputFile(bm->atHarvestModule->anndiscardfp);
	closeAtlantisOutputFile(bm->atHarvestModule->anneffortfp);

	/* Free the arrays */
	free3d(bm->atHarvestModule->selectivity);
	free2d(bm->atHarvestModule->k_cover);
	free3d(bm->atHarvestModule->FFCDR);
	free2d(bm->atHarvestModule->CatchSum);
	i_free1d(bm->atHarvestModule->checkedbox);



	free3d(bm->atHarvestModule->SELchange);
	free3d(bm->atHarvestModule->Pchange);
	free3d(bm->atHarvestModule->SWEPTchange);
	free4d(bm->atHarvestModule->Qchange);
	free4d(bm->atHarvestModule->mFCchange);
	free4d(bm->atHarvestModule->DISCRDchange);


	free(bm->atHarvestModule);
}
