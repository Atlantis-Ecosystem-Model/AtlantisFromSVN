/**
 *	\file The C file containing the functions that allocation and free the atHarvestStructure.
 *
 *
 *
 *	@author Bec Gorton 28/Nov/2008
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atHarvest.h"

void allocateHarvestStruct(MSEBoxModel *bm){

	bm->atHarvestModule = (atHarvestStructure *)malloc(sizeof(atHarvestStructure));

	bm->atHarvestModule->anncatchfp = NULL;
	bm->atHarvestModule->annreccatchfp = NULL;
	bm->atHarvestModule->anncpffp = NULL;
	bm->atHarvestModule->anndiscardfp = NULL;
	bm->atHarvestModule->anneffortfp = NULL;

	/* Allocate the arrays*/
	bm->atHarvestModule->k_cover = AllocInit2DArrayDouble(bm->nbox, bm->K_num_fisheries, 0.0 );
	bm->atHarvestModule->selectivity = AllocInit3DArrayDouble ( 2, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );
}

void closeHarvestFile(FILE *fp){
	if(fp != NULL)
		fclose(fp);

}
void freeHarvestStruct(MSEBoxModel *bm){

	closeHarvestFile(bm->atHarvestModule->anncatchfp);
	closeHarvestFile(bm->atHarvestModule->annreccatchfp);
	closeHarvestFile(bm->atHarvestModule->anncpffp);
	closeHarvestFile(bm->atHarvestModule->anndiscardfp);
	closeHarvestFile(bm->atHarvestModule->anneffortfp);

	/* Free the arrays */

	free2d ( bm->atHarvestModule->k_cover );

	free(bm->atHarvestModule);
}
