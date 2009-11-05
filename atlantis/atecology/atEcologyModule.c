/**
 *	\file The C file containing the functions that allocation and free the atEcologyStructure.
 *
 *
 *	Revision History:
 *
 *	20-01-2009 Bec Gorton
 *
 *	Added the DIET_check array and dietCheck output file to the atEcologyModule. The array is now allocated in
 *	allocatEcologyStruct and freed in freeEcologyStruct. The diet check output file is closed at the end of the
 *	model run in freeEcologyStruct.
 *
 *	02-11-2009 Bec Gorton
 *	Removed the closeEcologyFile function and replaced it with the generic closeAtlantisOutputFile function.
 *
 *
 * 	05-11-2009 Bec Gorton
 	Trunk Merge 1131 - Added code to allocate and free the linkage arrays. These are used to store mortality values returned
 *	from the linked EwE model.
 *
 *
 *	@author Bec Gorton 28/Nov/2008
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"

/**
 * \brief Allocate the arrays in the Ecology Structure.
 *
 *
 *
 */
void allocateEcologyStruct(MSEBoxModel *bm){

	int totout, totfluxout;

	bm->atEcologyModule = (atEcologyStructure *)malloc(sizeof(atEcologyStructure));

	bm->atEcologyModule->vbiomfp = NULL;
	bm->atEcologyModule->vbiomRfp = NULL;
	bm->atEcologyModule->SSBfp = NULL;
	bm->atEcologyModule->yoyfp = NULL;

	bm->atEcologyModule->mortfp = NULL;
	bm->atEcologyModule->mortppfp = NULL;
	bm->atEcologyModule->dietCheckfp = NULL;


	bm->atEcologyModule->localTracer = (double *)d_alloc1d(2*numwcvar+numepivar);
	bm->atEcologyModule->tracerFlux = AllocInit1DArrayDouble(2*numwcvar+numepivar, 0.0);

	bm->atEcologyModule->localSed = (double *)d_alloc1d(numwcvar);
	bm->atEcologyModule->sedFlux = (double *)d_alloc1d(numwcvar);

	bm->atEcologyModule->localEpi = (double *)d_alloc1d(numwcvar);
	bm->atEcologyModule->epiFlux = (double *)d_alloc1d(numwcvar);

	bm->atEcologyModule->localDiag = AllocInit1DArrayDouble(numdiagvar, 0.0);
	bm->atEcologyModule->diagFlux = (double *)d_alloc1d(numdiagvar);

	bm->atEcologyModule->localFish = (double *)d_alloc1d(numfstatvar);
	bm->atEcologyModule->fishFlux = (double *)d_alloc1d(numfstatvar);

	bm->atEcologyModule->deadGlobal = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	bm->atEcologyModule->preyamt = AllocInit3DArrayDouble(2, bm->nbox, bm->K_num_tot_sp, 0.0);

	bm->atEcologyModule->DIET_check = AllocInit3DArrayInt(3, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->atEcologyModule->spPreyAvail = AllocInit4DArrayDouble(3, bm->K_num_tot_sp, bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);

	/* Set-up debugging arrays */
	totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
	totfluxout = bm->K_num_tot_sp + num_nut_flux_id; // Extra entries for nutrient fluxes

	if (totfluxout != not_tracking_flux)
		quit("Need to recode so that the defined value of not_tracking_flux (%d) equals K_num_tot_sp (%d) + num_nut_flux_id (%d)\n",
				not_tracking_flux, bm->K_num_tot_sp, num_nut_flux_id);

	/* Initialise debug arrays */
	bm->atEcologyModule->DebugInfo = AllocInit3DArrayDouble(Diagnostnlevel_id, nlevel_id, totout, 0.0);
	bm->atEcologyModule->DebugFluxInfo = AllocInit3DArrayDouble(2, 3, totfluxout, 0.0);

	bm->atEcologyModule->linkageWCDetritusFlux = AllocInit3DArrayDouble(bm->K_num_tot_sp, bm->wcnz, bm->nbox, 0.0);
	bm->atEcologyModule->linkageSEDDetritusFlux = AllocInit3DArrayDouble(bm->K_num_tot_sp, bm->sednz, bm->nbox, 0.0);


	bm->atEcologyModule->linkageWCMortality = AllocInit4DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, bm->wcnz, bm->nbox, 0.0);
	bm->atEcologyModule->linkageSEDMortality = AllocInit4DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, bm->sednz, bm->nbox, 0.0);
	bm->atEcologyModule->linkageEPIMortality = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, bm->nbox, 0.0);
}


/**
 * \brief Free any arrays associated with the Ecology Structure and close any output files.
 *
 * This function is called at the end of the model run.
 *
 *
 *
 *
 */
void freeEcologyStruct(MSEBoxModel *bm){

	if(verbose > 1)
		printf("freeing Ecology struct\n");
	closeAtlantisOutputFile(bm->atEcologyModule->vbiomfp);
	closeAtlantisOutputFile(bm->atEcologyModule->vbiomRfp);
	closeAtlantisOutputFile(bm->atEcologyModule->SSBfp);
	closeAtlantisOutputFile(bm->atEcologyModule->yoyfp);
	closeAtlantisOutputFile(bm->atEcologyModule->mortfp);
	closeAtlantisOutputFile(bm->atEcologyModule->mortppfp);
	closeAtlantisOutputFile(bm->atEcologyModule->dietCheckfp);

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
	free3d(bm->atEcologyModule->preyamt);
	i_free3d(bm->atEcologyModule->DIET_check);
	free4d(bm->atEcologyModule->spPreyAvail);

	/* Free debugging arrays */
	printf("Freeing calibration arrays\n");
	d_free3d(bm->atEcologyModule->DebugInfo);
	d_free3d(bm->atEcologyModule->DebugFluxInfo);

	/* Free the linkage arrays */
	d_free3d(bm->atEcologyModule->linkageWCDetritusFlux);
	d_free3d(bm->atEcologyModule->linkageSEDDetritusFlux);
    d_free4d(bm->atEcologyModule->linkageWCMortality);
    d_free4d(bm->atEcologyModule->linkageSEDMortality);
    d_free3d(bm->atEcologyModule->linkageEPIMortality);


	free(bm->atEcologyModule);
}
