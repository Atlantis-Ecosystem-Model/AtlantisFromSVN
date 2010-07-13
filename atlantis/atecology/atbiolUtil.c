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
	if(ageClass == juv_id)
		mL = FunctGroupArray[speciesIndex].cohortSpeciesParams[juv_id][mL_id];
	else
		mL = FunctGroupArray[speciesIndex].cohortSpeciesParams[adult_id][mL_id];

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
