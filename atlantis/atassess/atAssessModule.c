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

void allocateAssessStruct(MSEBoxModel *bm){

	bm->atAssessModule = (atAssessStructure *)malloc(sizeof(atAssessStructure));


	/* The diet out files */
	bm->atAssessModule->indfp = NULL;
	bm->atAssessModule->offdfp = NULL;
	bm->atAssessModule->oofp = NULL;


	bm->atAssessModule->indietfp = NULL;
	bm->atAssessModule->offdietfp = NULL;
	bm->atAssessModule->oifp = NULL;


	/* The sample output files */
	bm->atAssessModule->stocknumfp = NULL;
	bm->atAssessModule->stockepfp = NULL;
	bm->atAssessModule->stockszfp = NULL;
	bm->atAssessModule->stockffp = NULL;
	bm->atAssessModule->individfp = NULL;
	bm->atAssessModule->agefp = NULL;
	bm->atAssessModule->physfp = NULL;
	bm->atAssessModule->biomfp = NULL;
	bm->atAssessModule->catchfp = NULL;
	bm->atAssessModule->prodfp = NULL;
	bm->atAssessModule->eatfp = NULL;
	bm->atAssessModule->discardfp = NULL;
	bm->atAssessModule->pbrfp = NULL;
	bm->atAssessModule->binbiomfp = NULL;
	bm->atAssessModule->binabundfp = NULL;
	bm->atAssessModule->abcfp = NULL;
	bm->atAssessModule->cvtfp = NULL;
	bm->atAssessModule->divfp = NULL;
	bm->atAssessModule->habfp = NULL;
	bm->atAssessModule->fledgefp = NULL;
	bm->atAssessModule->monbetfp = NULL;
	bm->atAssessModule->pdfp = NULL;
	bm->atAssessModule->nppbfp = NULL;
	bm->atAssessModule->avgtlfp = NULL;
	bm->atAssessModule->trophspectfp = NULL;
	bm->atAssessModule->popfractfp = NULL;
	bm->atAssessModule->nifp = NULL;
	bm->atAssessModule->TLfp = NULL;
	bm->atAssessModule->soifp = NULL;
	bm->atAssessModule->mortfp = NULL;
	bm->atAssessModule->totbiomfp = NULL;
	bm->atAssessModule->maxlfp = NULL;


	/* The random number output file */
	bm->atAssessModule->randoutfp = NULL;

	bm->atAssessModule->assessfp = NULL;


}

void freeAssessStruct(MSEBoxModel *bm){


	/* close the diet out files */
	closeAtlantisOutputFile(bm->atAssessModule->indfp);
	closeAtlantisOutputFile(bm->atAssessModule->offdfp);
	closeAtlantisOutputFile(bm->atAssessModule->oofp);

	closeAtlantisOutputFile(bm->atAssessModule->indietfp);
	closeAtlantisOutputFile(bm->atAssessModule->offdietfp);
	closeAtlantisOutputFile(bm->atAssessModule->oifp);

	/* The sample output files */
	closeAtlantisOutputFile(bm->atAssessModule->stocknumfp);
	closeAtlantisOutputFile(bm->atAssessModule->stockepfp);
	closeAtlantisOutputFile(bm->atAssessModule->stockszfp);
	closeAtlantisOutputFile(bm->atAssessModule->stockffp);
	closeAtlantisOutputFile(bm->atAssessModule->individfp);
	closeAtlantisOutputFile(bm->atAssessModule->agefp);
	closeAtlantisOutputFile(bm->atAssessModule->physfp);
	closeAtlantisOutputFile(bm->atAssessModule->biomfp);
	closeAtlantisOutputFile(bm->atAssessModule->catchfp);
	closeAtlantisOutputFile(bm->atAssessModule->prodfp);
	closeAtlantisOutputFile(bm->atAssessModule->eatfp);
	closeAtlantisOutputFile(bm->atAssessModule->discardfp);
	closeAtlantisOutputFile(bm->atAssessModule->pbrfp);
	closeAtlantisOutputFile(bm->atAssessModule->binbiomfp);
	closeAtlantisOutputFile(bm->atAssessModule->binabundfp);
	closeAtlantisOutputFile(bm->atAssessModule->abcfp);
	closeAtlantisOutputFile(bm->atAssessModule->cvtfp);
	closeAtlantisOutputFile(bm->atAssessModule->divfp);
	closeAtlantisOutputFile(bm->atAssessModule->habfp);
	closeAtlantisOutputFile(bm->atAssessModule->fledgefp);
	closeAtlantisOutputFile(bm->atAssessModule->monbetfp);
	closeAtlantisOutputFile(bm->atAssessModule->pdfp);
	closeAtlantisOutputFile(bm->atAssessModule->nppbfp);
	closeAtlantisOutputFile(bm->atAssessModule->avgtlfp);
	closeAtlantisOutputFile(bm->atAssessModule->trophspectfp);
	closeAtlantisOutputFile(bm->atAssessModule->popfractfp);
	closeAtlantisOutputFile(bm->atAssessModule->nifp);
	closeAtlantisOutputFile(bm->atAssessModule->TLfp);
	closeAtlantisOutputFile(bm->atAssessModule->soifp);
	closeAtlantisOutputFile(bm->atAssessModule->mortfp);
	closeAtlantisOutputFile(bm->atAssessModule->totbiomfp);
	closeAtlantisOutputFile(bm->atAssessModule->maxlfp);


	closeAtlantisOutputFile(bm->atAssessModule->randoutfp);

	closeAtlantisOutputFile(bm->atAssessModule->assessfp);


	free(bm->atAssessModule);
}
