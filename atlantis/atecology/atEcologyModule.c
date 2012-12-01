/**
 *	\file The C file containing the functions that allocation and free the atEcologyStructure.
 *
 *
 *
 *	@author Bec Gorton 28/Nov/2008
 *
 *
 *	Changes:
 *
 *	Added code to allocate and free the linkage arrays. These are used to store mortality values returned
 *	from the linked EwE model.
 *
 *
 *
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atbiology.h"

/**
 * \brief Allocate the ecology structure.
 *
 *
 * This structure is used to store the ecology arrays and file pointers.
 *
 *
 */
void allocateEcologyStruct(MSEBoxModel *bm){

	bm->atEcologyModule = (atEcologyStructure *)malloc(sizeof(atEcologyStructure));

	bm->atEcologyModule->vbiomfp = NULL;
	bm->atEcologyModule->vbiomRfp = NULL;
	bm->atEcologyModule->SSBfp = NULL;
	bm->atEcologyModule->yoyfp = NULL;
	bm->atEcologyModule->mortfp = NULL;
	bm->atEcologyModule->specificmortfp = NULL;
	bm->atEcologyModule->specificpredmortfp = NULL;
	bm->atEcologyModule->mortppfp = NULL;
	bm->atEcologyModule->migrationfp = NULL;
	bm->atEcologyModule->sizeDataFP = NULL;
	bm->atEcologyModule->vbiomSfp = NULL;
	bm->atEcologyModule->vbiomAgefp = NULL;
	bm->atEcologyModule->avgTcorrfp = NULL;

	bm->atEcologyModule->localTracer = (double *)d_alloc1d(2*numwcvar+numepivar);
	bm->atEcologyModule->tracerFlux = (double *)d_alloc1d(2*numwcvar+numepivar);

	bm->atEcologyModule->localSed = (double *)d_alloc1d(numwcvar);
	bm->atEcologyModule->sedFlux = (double *)d_alloc1d(numwcvar);

	bm->atEcologyModule->localEpi = (double *)d_alloc1d(numwcvar);
	bm->atEcologyModule->epiFlux = (double *)d_alloc1d(numwcvar);

	bm->atEcologyModule->localDiag = (double *)d_alloc1d(numdiagvar);
	bm->atEcologyModule->diagFlux = (double *)d_alloc1d(numdiagvar);

	bm->atEcologyModule->localFish = (double *)d_alloc1d(numfstatvar);
	bm->atEcologyModule->fishFlux = (double *)d_alloc1d(numfstatvar);

	bm->atEcologyModule->deadGlobal = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);

	bm->atEcologyModule->linkageWCDetritusFlux = AllocInit3DArrayDouble(bm->K_num_tot_sp, bm->wcnz, bm->nbox, 0.0);
	bm->atEcologyModule->linkageSEDDetritusFlux = AllocInit3DArrayDouble(bm->K_num_tot_sp, bm->sednz, bm->nbox, 0.0);

	bm->atEcologyModule->linkageWCMortality = AllocInit4DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, bm->wcnz, bm->nbox, 0.0);
	bm->atEcologyModule->linkageSEDMortality = AllocInit4DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, bm->sednz, bm->nbox, 0.0);
	bm->atEcologyModule->linkageEPIMortality = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, bm->nbox, 0.0);
}

void closeEcologyFile(FILE *fp)
{
	if(fp != NULL)
		fclose(fp);

}


/**
 * \brief Free the ecology structure arrays and close any files that might be left open.
 *
 *
 */
void freeEcologyStruct(MSEBoxModel *bm){

	closeEcologyFile(bm->atEcologyModule->vbiomfp);
	closeEcologyFile(bm->atEcologyModule->vbiomRfp);
	closeEcologyFile(bm->atEcologyModule->SSBfp);
	closeEcologyFile(bm->atEcologyModule->yoyfp);
	closeEcologyFile(bm->atEcologyModule->mortfp);
	closeEcologyFile(bm->atEcologyModule->specificmortfp);
	closeEcologyFile(bm->atEcologyModule->specificpredmortfp);
	closeEcologyFile(bm->atEcologyModule->mortppfp);
	closeEcologyFile(bm->atEcologyModule->migrationfp);
	closeEcologyFile(bm->atEcologyModule->sizeDataFP);
	closeEcologyFile(bm->atEcologyModule->vbiomSfp);
	closeEcologyFile(bm->atEcologyModule->vbiomAgefp);
	closeEcologyFile(bm->atEcologyModule->avgTcorrfp);

	d_free1d(bm->atEcologyModule->localTracer);
	d_free1d(bm->atEcologyModule->tracerFlux);
	d_free1d(bm->atEcologyModule->localSed);
	d_free1d(bm->atEcologyModule->sedFlux);
	d_free1d(bm->atEcologyModule->localEpi);
	d_free1d(bm->atEcologyModule->epiFlux);
	d_free1d(bm->atEcologyModule->localDiag);
	d_free1d(bm->atEcologyModule->diagFlux);
	d_free1d(bm->atEcologyModule->localFish);
	d_free1d(bm->atEcologyModule->fishFlux);
	d_free2d(bm->atEcologyModule->deadGlobal);


	/* Free the linkage arrays */
	d_free3d(bm->atEcologyModule->linkageWCDetritusFlux);
	d_free3d(bm->atEcologyModule->linkageSEDDetritusFlux);
    d_free4d(bm->atEcologyModule->linkageWCMortality);
    d_free4d(bm->atEcologyModule->linkageSEDMortality);
    d_free3d(bm->atEcologyModule->linkageEPIMortality);

	free(bm->atEcologyModule);
}
