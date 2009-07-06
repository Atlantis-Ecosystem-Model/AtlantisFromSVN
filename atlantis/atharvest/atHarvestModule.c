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

void allocateManageStruct(MSEBoxModel *bm){

	bm->atHarvestModule = (atHavestStructure *)malloc(sizeof(atHarvestStructure));

	bm->atHarvestModule->anncatchfp = NULL;
	bm->atHarvestModule->annreccatchfp = NULL;
	bm->atHarvestModule->anncpffp = NULL;
	bm->atHarvestModule->anndiscardfp = NULL;
	bm->atHarvestModule->anneffortfp = NULL;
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

	free(bm->atHarvestModule);
}
