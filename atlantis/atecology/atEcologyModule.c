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


	/* Set-up debugging arrays */
	totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
	totfluxout = bm->K_num_tot_sp + num_nut_flux_id; // Extra entries for nutrient fluxes

	if (totfluxout != not_tracking_flux)
		quit("Need to recode so that the defined value of not_tracking_flux (%d) equals K_num_tot_sp (%d) + num_nut_flux_id (%d)\n",
				not_tracking_flux, bm->K_num_tot_sp, num_nut_flux_id);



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



	/* Free debugging arrays */
	printf("Freeing calibration arrays\n");




	free(bm->atEcologyModule);
}
