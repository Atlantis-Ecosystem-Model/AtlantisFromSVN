/**
 *	\file The C file containing the functions that allocation and free the atAssessStructure.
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
#include "atmanage.h"

void allocateManageStruct(MSEBoxModel *bm){

	bm->atManageModule = (atManageStructure *)malloc(sizeof(atManageStructure));

	bm->atManageModule->anncatchfp = NULL;
	bm->atManageModule->annreccatchfp = NULL;
	bm->atManageModule->anncpffp = NULL;
	bm->atManageModule->anndpffp = NULL;
	bm->atManageModule->anndiscardfp = NULL;
	bm->atManageModule->anneffortfp = NULL;

	bm->atManageModule->anntacfp = NULL;

	bm->atManageModule->annhmindxfp = NULL;
	bm->atManageModule->annBrokenStickfp = NULL;

}

void closeManageFile(FILE *fp)
{
	if(fp != NULL)
		fclose(fp);

}
void freeManageStruct(MSEBoxModel *bm){

	closeManageFile(bm->atManageModule->anncatchfp);
	closeManageFile(bm->atManageModule->annreccatchfp);
	closeManageFile(bm->atManageModule->anncpffp);
	closeManageFile(bm->atManageModule->anndpffp);
	closeManageFile(bm->atManageModule->anndiscardfp);
	closeManageFile(bm->atManageModule->anneffortfp);
	closeManageFile(bm->atManageModule->annBrokenStickfp);

	/* Close the annual TAC reporting file */
	closeManageFile(bm->atManageModule->anntacfp);

	/* Close the management and fisheries reporting file */
	closeManageFile(bm->atManageModule->annhmindxfp);

	free(bm->atManageModule);
}
