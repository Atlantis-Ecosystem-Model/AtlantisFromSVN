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
#include "atImplementation.h"

void allocateImplementationStruct(MSEBoxModel *bm){

	bm->atHarvestModule = (atHarvestStructure *)malloc(sizeof(atHarvestStructure));
}


void freeImplementationStruct(MSEBoxModel *bm){

	/* Close any files */

	/* Free the arrays */
    free4d ( bm->atImplementationModule->TACchange);

    /* And finally free the entire structure */
	free(bm->atImplementationModule);
}
