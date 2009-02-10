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
#include "atsample.h"

void allocateAssessStruct(MSEBoxModel *bm){

	bm->atAssessModule = (atAssessStructure *)malloc(sizeof(atAssessStructure));

	bm->atAssessModule->stnumsfp = NULL;
	bm->atAssessModule->stepfp = NULL;
	bm->atAssessModule->stszfp = NULL;
	bm->atAssessModule->stffp = NULL;
	bm->atAssessModule->ifp = NULL;
	bm->atAssessModule->bfp = NULL;
	bm->atAssessModule->cfp = NULL;
	bm->atAssessModule->pfp = NULL;
	bm->atAssessModule->efp = NULL;
	bm->atAssessModule->bbfp = NULL;
	bm->atAssessModule->bafp = NULL;
	bm->atAssessModule->dfp = NULL;
	bm->atAssessModule->atlfp = NULL;
	bm->atAssessModule->tlsfp = NULL;
	bm->atAssessModule->TL2fp = NULL;
	bm->atAssessModule->sofp = NULL;
	bm->atAssessModule->phfp = NULL;
	bm->atAssessModule->popfp = NULL;
	bm->atAssessModule->netfp = NULL;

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

void closeAttributeFile(FILE *fp)
{
	if(fp != NULL)
		fclose(fp);

}
void freeAssessStruct(MSEBoxModel *bm){

	closeAttributeFile(bm->atAssessModule->stnumsfp);
	closeAttributeFile(bm->atAssessModule->stepfp);
	closeAttributeFile(bm->atAssessModule->stszfp);
	closeAttributeFile(bm->atAssessModule->stffp);
	closeAttributeFile(bm->atAssessModule->ifp);
	closeAttributeFile(bm->atAssessModule->bfp);
	closeAttributeFile(bm->atAssessModule->cfp);
	closeAttributeFile(bm->atAssessModule->pfp);
	closeAttributeFile(bm->atAssessModule->efp);
	closeAttributeFile(bm->atAssessModule->bbfp);
	closeAttributeFile(bm->atAssessModule->bafp);
	closeAttributeFile(bm->atAssessModule->dfp);
	closeAttributeFile(bm->atAssessModule->atlfp);
	closeAttributeFile(bm->atAssessModule->tlsfp);
	closeAttributeFile(bm->atAssessModule->TL2fp);
	closeAttributeFile(bm->atAssessModule->sofp);
	closeAttributeFile(bm->atAssessModule->phfp);
	closeAttributeFile(bm->atAssessModule->popfp);
	closeAttributeFile(bm->atAssessModule->netfp);

	/* close the diet out files */
	closeAttributeFile(bm->atAssessModule->indfp);
	closeAttributeFile(bm->atAssessModule->offdfp);
	closeAttributeFile(bm->atAssessModule->oofp);

	closeAttributeFile(bm->atAssessModule->indietfp);
	closeAttributeFile(bm->atAssessModule->offdietfp);
	closeAttributeFile(bm->atAssessModule->oifp);

	/* The sample output files */
	closeAttributeFile(bm->atAssessModule->stocknumfp);
	closeAttributeFile(bm->atAssessModule->stockepfp);
	closeAttributeFile(bm->atAssessModule->stockszfp);
	closeAttributeFile(bm->atAssessModule->stockffp);
	closeAttributeFile(bm->atAssessModule->individfp);
	closeAttributeFile(bm->atAssessModule->agefp);
	closeAttributeFile(bm->atAssessModule->physfp);
	closeAttributeFile(bm->atAssessModule->biomfp);
	closeAttributeFile(bm->atAssessModule->catchfp);
	closeAttributeFile(bm->atAssessModule->prodfp);
	closeAttributeFile(bm->atAssessModule->eatfp);
	closeAttributeFile(bm->atAssessModule->discardfp);
	closeAttributeFile(bm->atAssessModule->pbrfp);
	closeAttributeFile(bm->atAssessModule->binbiomfp);
	closeAttributeFile(bm->atAssessModule->binabundfp);
	closeAttributeFile(bm->atAssessModule->abcfp);
	closeAttributeFile(bm->atAssessModule->cvtfp);
	closeAttributeFile(bm->atAssessModule->divfp);
	closeAttributeFile(bm->atAssessModule->habfp);
	closeAttributeFile(bm->atAssessModule->fledgefp);
	closeAttributeFile(bm->atAssessModule->monbetfp);
	closeAttributeFile(bm->atAssessModule->pdfp);
	closeAttributeFile(bm->atAssessModule->nppbfp);
	closeAttributeFile(bm->atAssessModule->avgtlfp);
	closeAttributeFile(bm->atAssessModule->trophspectfp);
	closeAttributeFile(bm->atAssessModule->popfractfp);
	closeAttributeFile(bm->atAssessModule->nifp);
	closeAttributeFile(bm->atAssessModule->TLfp);
	closeAttributeFile(bm->atAssessModule->soifp);
	closeAttributeFile(bm->atAssessModule->mortfp);
	closeAttributeFile(bm->atAssessModule->totbiomfp);
	closeAttributeFile(bm->atAssessModule->maxlfp);


	closeAttributeFile(bm->atAssessModule->randoutfp);

	closeAttributeFile(bm->atAssessModule->assessfp);


	free(bm->atAssessModule);
}
