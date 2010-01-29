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

/**
 * \brief Allocate the ManagementImplementation structure.
 */
void allocateImplementationStruct(MSEBoxModel *bm){

	bm->atImplementationModule = (atImplementationStructure *)malloc(sizeof(atImplementationStructure));
}

/**
 * \brief Free up the ManagementImplementation structure.
 */
void freeImplementationStruct(MSEBoxModel *bm){


	/* Free the arrays */
    free4d ( bm->atImplementationModule->TACchange);

    /* And finally free the entire structure */
	free(bm->atImplementationModule);
}
