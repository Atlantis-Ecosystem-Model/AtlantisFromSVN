/**
 \file The C file containing the functions that allocation and free the atAssessStructure.



 @author Bec Gorton 28/Nov/2008

 Revisions:

 28-10-2009 Bec Gorton
 Added the following arrays to the structure.:
 bm->atManageModule->gear_conflict = AllocInit2DArrayDouble ( bm->K_num_fisheries, bm->K_num_fisheries, 0.0 );
 bm->atManageModule->MPAendangeredlist = AllocInit3DArrayDouble(bm->K_num_fisheries, bm->nbox, 365, 1.0);
 bm->atManageModule->MPAoverfishedlist = AllocInit2DArrayDouble(bm->K_num_tot_sp, bm->nbox, 1.0);
 bm->atManageModule->mEff = AllocInit2DArrayDouble ( 4, bm->K_num_fisheries, 0.0 );
 bm->atManageModule->origEffort_vdistrib = AllocInit2DArrayDouble ( bm->wcnz, bm->K_num_fisheries,0.0 );


 02-11-2009 Bec Gorton
 Removed the closeManageFile and replaced it with the generic closeAtlantisOutputFile function.

 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atmanage.h"

/**
 * \bried Allocate the management structure.
 */
void allocateManageStruct(MSEBoxModel *bm) {

	bm->atManageModule
			= (atManageStructure *) malloc(sizeof(atManageStructure));

	bm->atManageModule->anntacfp = NULL;
	bm->atManageModule->annhmindxfp = NULL;

	bm->atManageModule->gear_conflict = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->K_num_fisheries, 0.0);
	bm->atManageModule->MPAendangeredlist = AllocInit3DArrayDouble(bm->K_num_fisheries, bm->nbox, 365, 1.0);
	bm->atManageModule->MPAoverfishedlist = AllocInit2DArrayDouble(bm->K_num_tot_sp, bm->nbox, 1.0);
	bm->atManageModule->mEff = AllocInit2DArrayDouble(4, bm->K_num_fisheries,0.0);
	if (bm->flag_fisheries_on == TRUE) {
		bm->atManageModule->origEffort_vdistrib = AllocInit2DArrayDouble(bm->wcnz,bm->K_num_fisheries, 0.0);
	}

}
/**
 * \brief Free up the atManageStructure and any arrays contained in the structure.
 */
void freeManageStruct(MSEBoxModel *bm) {

	/* Close the annual TAC reporting file */
	closeAtlantisOutputFile(bm->atManageModule->anntacfp);

	/* Close the management and fisheries reporting file */
	closeAtlantisOutputFile(bm->atManageModule->annhmindxfp);

	free2d(bm->atManageModule->gear_conflict);
	free3d(bm->atManageModule->MPAendangeredlist);
	free2d(bm->atManageModule->MPAoverfishedlist);
	free2d(bm->atManageModule->mEff);


	if (bm->flag_fisheries_on == TRUE) {
		free3d(bm->atManageModule->CAPchange);
		free3d(bm->atManageModule->EFFORTchange);
	}
	if(bm->atManageModule->LeverQueue)
		d_free3d(bm->atManageModule->LeverQueue);

	free(bm->atManageModule);
}
