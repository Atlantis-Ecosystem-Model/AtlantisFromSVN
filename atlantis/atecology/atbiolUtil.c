/**
 * \file
 * \brief The biology util functions.
 * \ingroup atEcology
 *
 *
 *	Changes:
 *
 *	01-04-2009 Bec Gorton
 *
 *	Added code to intialise the FunctGroupArray[guild].processProps[cohort].dead value in InitInvertProperties.
 *	Also added code to set FunctGroupArray[guild].processProps[cohort].deadGlobal to 0 if it_count ==1. valgrind
 *	was spitting the dummy as these values were not intialised if fishing is not turned on.
 *
 *
 *	06-04-2009 Bec Gorton
 *	Added a line in the InitInvertProperties that will set the dead value to 0.
 *
 *	04-05-2010 Bec Gorton
 *	Added the new Ecology_Get_Species_LMort function that will return a species scaled linear mortality value.
 *
 *
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"


/**
 * \brief Initialise the invertProps and processProps
 * for the given functional group.
 *
 * This is called for each invertebrate in the model
 * at the start of Water_Column_Box, Sediment_Box and Epibenthic_Box.
 *
 *
 *
 */
void Init_Invert_Properties(MSEBoxModel *bm){

	int guild;
	int cohort;

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE){
			/* Primary Production Properties */
			FunctGroupArray[guild].invertProps->chl = 0.0;
			FunctGroupArray[guild].invertProps->hN = 0.0;
			FunctGroupArray[guild].invertProps->maxPhagotrophy = 0.0;

			FunctGroupArray[guild].invertProps->uptakeFe = 0.0;
			FunctGroupArray[guild].invertProps->uptakeNH = 0.0;
			FunctGroupArray[guild].invertProps->uptakeDR = 0.0;
			FunctGroupArray[guild].invertProps->uptakeDL = 0.0;

			FunctGroupArray[guild].invertProps->uptakeNO = 0.0;
			FunctGroupArray[guild].invertProps->uptakeSi = 0.0;
			FunctGroupArray[guild].invertProps->grazeTot = 0.0;
			FunctGroupArray[guild].invertProps->nitrif = 0.0;
			FunctGroupArray[guild].invertProps->remin = 0.0;
			FunctGroupArray[guild].invertProps->brokenDown = 0.0;
			FunctGroupArray[guild].invertProps->solDON = 0.0;
		   // FunctGroupArray[guild].invertProps->SP_IRR = 0;

			/* Cohort dependant properties */
			for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
				FunctGroupArray[guild].processProps[cohort].CLEAR = 0.0;
				FunctGroupArray[guild].processProps[cohort].dead = 0.0;
				FunctGroupArray[guild].processProps[cohort].GrazeLive= 0.0;
				FunctGroupArray[guild].processProps[cohort].growth= 0.0;
				FunctGroupArray[guild].processProps[cohort].mortality= 0.0;
				FunctGroupArray[guild].processProps[cohort].grazing= 0.0;
				FunctGroupArray[guild].processProps[cohort].lysis = 0.0;
				FunctGroupArray[guild].processProps[cohort].prodnDR  = 0.0;
				FunctGroupArray[guild].processProps[cohort].prodnDL  = 0.0;
				FunctGroupArray[guild].processProps[cohort].releaseNH = 0.0;

				if(it_count == 1){
					FunctGroupArray[guild].processProps[cohort].deadGlobal = 0.0;
				}
			}

			/* Invert Activities properties */
			FunctGroupArray[guild].invertProps->transDR = 0.0;
		}
	}
}

/**
 *  \brief Get initial values for vertebrate vectors.
 *
 *
 */
void Set_VERTinfo(MSEBoxModel *bm, FPTYPE *localWCTracers, FILE *llogfp)
{
    int fgIndex, cohort;

    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
            for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                VERTinfo[fgIndex][cohort][SN_id] = localWCTracers[FunctGroupArray[fgIndex].structNTracers[cohort]];
                VERTinfo[fgIndex][cohort][RN_id] = localWCTracers[FunctGroupArray[fgIndex].resNTracers[cohort]];
                VERTinfo[fgIndex][cohort][DEN_id] = localWCTracers[FunctGroupArray[fgIndex].NumsTracers[cohort]];
				if(it_count == 1 && bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
               	 	fprintf(llogfp, "VERTinfo[%d][%d][SN_id] = %.20e\n", fgIndex, cohort, VERTinfo[fgIndex][cohort][SN_id]);
	                fprintf(llogfp, "VERTinfo[%d][%d][RN_id] = %.20e\n", fgIndex, cohort, VERTinfo[fgIndex][cohort][RN_id]);
                	fprintf(llogfp, "VERTinfo[%d][%d][DEN_id] = %.20e\n", fgIndex, cohort, VERTinfo[fgIndex][cohort][DEN_id]);
				}
            }
        }
    }
}


/**
 * \brief Return the scaled linear mortality for the given group.
 */
double Ecology_Get_Species_LMort(MSEBoxModel *bm, FILE *llogfp, int speciesIndex, int ageClass, int box){
	double mL, scalingFactor;
	double scaledmL;

	/* Get the original linear mortality value. This has been scaled to take into account
	 * environment factors such as temperature etc in ParameterQ10().
	 */
	mL = FunctGroupArray[speciesIndex].cohortSpeciesParams[ageClass][mL_id];


	/* Now get the scaling factor to apply */
	if(numMortChanges[speciesIndex][ageClass][box] > 0){
		scalingFactor = Get_Accumulative_Change_Scale(bm, numMortChanges[speciesIndex][ageClass][box], LinearMortChange[speciesIndex][ageClass][box]);

		scaledmL = mL * scalingFactor;
		if(bm->debug == clam_debug){
			fprintf(llogfp, "Scaling %s:%d in box %d linear Mort. Original value = %e, scaling factor = %e, scaled ml = %e\n",
				FunctGroupArray[speciesIndex].groupCode, ageClass, box, mL, scalingFactor, scaledmL);
		}
		return scaledmL;
	}
	return mL;
}


/**
 * Add code to scale linear mortality for each group in each box.
 *
 *	Max_Num_Mort_Changes
 * MortScale[sp][ageclass][b][index][start_id]
 * MortScale[sp][ageclass][b][index][period_id]
 * MortScale[sp][ageclass][b][index][end_id]
 */
void Scale_Linear_Mortality(MSEBoxModel *bm, int speciesIndex, int cohort, int box, double start, double period, double mult, FILE *llogfp) {

	double *****tempArray;
	double *****tempArrayPointer;
	int i;

	fprintf(llogfp, "Scale_Linear_Mortality: Scaling %s:%d in box %d by mult %e from %e over %e\n", FunctGroupArray[speciesIndex].groupCode, cohort, box, mult,
			start, period);
	/* Increase the number of scaling events */
	numMortChanges[speciesIndex][cohort][box]++;

	printf("maxMortChange = %d\n", maxMortChange);
	if (((int) numMortChanges[speciesIndex][cohort][box]) > maxMortChange) {
		maxMortChange = numMortChanges[speciesIndex][cohort][box];
	}
	/* Allocate a new array */
	tempArray = AllocInit5DArrayDouble(3, maxMortChange, bm->nbox, 2, bm->K_num_tot_sp, 0);

	/* Copy all existing values across */
//	memcpy(tempArray, LinearMortChange, sizeof(LinearMortChange));

	/* Now insert the new value in the correct place */
	Copy_Change_Values(bm, LinearMortChange[speciesIndex][cohort][box],
			tempArray[speciesIndex][cohort][box],
			numMortChanges[speciesIndex][cohort][box],
			start, period, mult);

	/* Now do some pointer magic and free up the 'old' array*/
	tempArrayPointer = LinearMortChange;
	LinearMortChange = tempArray;
	d_free5d(tempArrayPointer);

	for(i = 0; i < ((int) numMortChanges[speciesIndex][cohort][box]); i++){
		fprintf(llogfp, "LinearMortChange[speciesIndex][cohort][box][%d][start_id = %e\n", i, LinearMortChange[speciesIndex][cohort][box][i][start_id]);
		fprintf(llogfp, "LinearMortChange[speciesIndex][cohort][box][%d][period_id] = %e\n", i, LinearMortChange[speciesIndex][cohort][box][i][period_id]);
		fprintf(llogfp, "LinearMortChange[speciesIndex][cohort][box][%d][mult_id] = %e\n", i, LinearMortChange[speciesIndex][cohort][box][i][mult_id]);
	}

}



/**
 * \brief Scale the specified habitat.
 */
void Scale_Habitat(MSEBoxModel *bm, char *name, int box, double start, double period, double mult, FILE *llogfp) {

	int habitatIndex;
	double ***tempArray;
	double ***tempArrayPointer;
	int i;

	fprintf(llogfp, "Scale_Habitat: Scaling %s\n", name);

	/* First - work out which habitat we are changing */
	if (strcmp(name, "REEF") == 0) {
		habitatIndex = reef_id;
	} else if (strcmp(name, "FLAT") == 0) {
		habitatIndex = flat_id;
	} else if (strcmp(name, "SOFT") == 0) {
		habitatIndex = soft_id;
	} else {
		quit("Scale_Habitat: Habitat %s is not recognised. Must be either REEF, FLAT or SOFT\n");
	}

	/* Turn on habitat degradation in this box */
	Box_degradedi[box] = TRUE;
	bm->flagdegrade = TRUE;

	/* Check to see if there is just a single dummy value in the array - if so just overwrite it */
	if(BEDchange_max_num == 1 && BEDchange[habitatIndex][0][start_id] == 0){
		BEDchange[habitatIndex][0][start_id] = start + bm->dayt;
		BEDchange[habitatIndex][0][period_id] = period;
		BEDchange[habitatIndex][0][mult_id] = mult;
		return;
	}
	/* Otherwise increase the size and insert it into the correct location */
	BEDchange_max_num++;

	fprintf(llogfp, "Scale_Habitat: Scaling %s:%d in box %d by mult %e from %e over %e\n", name, habitatIndex, box, mult,
				start, period);

	/* Now allocate a temp array to store the updated values */
	tempArray = AllocInit3DArrayDouble(3, BEDchange_max_num, K_num_sed_type, 0);

	/* Now copy the values across inserting the new value in the correct place.*/
	Copy_Change_Values(bm, BEDchange[habitatIndex], tempArray[habitatIndex],
			BEDchange_max_num, start, period, mult);

	/* Now do some pointer magic and free up the 'old' array*/
	tempArrayPointer = BEDchange;
	BEDchange = tempArray;
	d_free3d(tempArrayPointer);

	for(i = 0; i < BEDchange_max_num; i++){
		fprintf(llogfp, "BEDchange[habitatIndex][%d][start_id = %e\n", i, BEDchange[habitatIndex][i][start_id]);
		fprintf(llogfp, "BEDchange[habitatIndex][%d][period_id] = %e\n", i, BEDchange[habitatIndex][i][period_id]);
		fprintf(llogfp, "BEDchange[habitatIndex][%d][mult_id] = %e\n", i, BEDchange[habitatIndex][i][mult_id]);
	}

}
