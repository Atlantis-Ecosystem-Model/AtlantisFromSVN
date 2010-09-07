/**
 *	\file The C file containing the functions that allocation and free the atAssessStructure.
 *
 *
 *
 *	@author Bec Gorton 28/Nov/2008
 *
 *
 *	Revisions:
 *	Removed the closeAttributeFile function. The generic closeAtlantisOutputFile function is now used.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

void Allocate_Assess_Structure(MSEBoxModel *bm){

	bm->atAssessModule = (atAssessStructure *)malloc(sizeof(atAssessStructure));


	/* The random number output file */
	bm->atAssessModule->randoutfp = NULL;

	bm->atAssessModule->assessfp = NULL;


}

void Free_Assess_Structure(MSEBoxModel *bm){

	closeAtlantisOutputFile(bm->atAssessModule->randoutfp);
	closeAtlantisOutputFile(bm->atAssessModule->assessfp);

	free(bm->atAssessModule);
}
