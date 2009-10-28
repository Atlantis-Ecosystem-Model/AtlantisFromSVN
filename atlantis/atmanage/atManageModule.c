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
void allocateManageStruct(MSEBoxModel *bm){

	bm->atManageModule = (atManageStructure *)malloc(sizeof(atManageStructure));


	bm->atManageModule->anntacfp = NULL;
	bm->atManageModule->annhmindxfp = NULL;

	bm->atManageModule->gear_conflict = AllocInit2DArrayDouble ( bm->K_num_fisheries, bm->K_num_fisheries, 0.0 );
	bm->atManageModule->MPAendangeredlist = AllocInit3DArrayDouble(bm->K_num_fisheries, bm->nbox, 365, 1.0);
	bm->atManageModule->MPAoverfishedlist = AllocInit2DArrayDouble(bm->K_num_tot_sp, bm->nbox, 1.0);
	bm->atManageModule->mEff = AllocInit2DArrayDouble ( 4, bm->K_num_fisheries, 0.0 );
	bm->atManageModule->origEffort_vdistrib = AllocInit2DArrayDouble ( bm->wcnz, bm->K_num_fisheries,0.0 );

}
/**
 * \brief Close the given file.
 *
 */
void closeManageFile(FILE *fp)
{
	if(fp != NULL)
		fclose(fp);
}

/**
 * \brief Free up the atManageStructure and any arrays contained in the structure.
 */
void freeManageStruct(MSEBoxModel *bm){

	/* Close the annual TAC reporting file */
	closeManageFile(bm->atManageModule->anntacfp);

	/* Close the management and fisheries reporting file */
	closeManageFile(bm->atManageModule->annhmindxfp);

	d_free3d (bm->atManageModule->CAPchange);
	free3d ( bm->atManageModule->EFFORTchange );
	free2d ( bm->atManageModule->gear_conflict );
	free3d(bm->atManageModule->MPAendangeredlist);
	free2d(bm->atManageModule->MPAoverfishedlist);
	free2d(bm->atManageModule->mEff);
	free(bm->atManageModule);
}
