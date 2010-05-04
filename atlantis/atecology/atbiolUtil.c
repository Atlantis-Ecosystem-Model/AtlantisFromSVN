/**
 * \brief The biology util functions.
 * \ingroup atecology
 *
 *
 *	Revisions:
 *
 *		06-04-2009 Bec Gorton
 *		Added a line in the InitInvertProperties that will set the dead value to 0.
 *
 *		04-05-2010 Bec Gorton
 *		Added the new Ecology_Get_Species_LMort function that will return a species scaled linear mortality value.
 *
 *
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"


/**
 * \brief Initialise the invertProps and processProps
 * for the given functional group.
 *
 * This is called for each invertebrate in the model
 * at the start of WaterColumnBox, SedimentBox and EpibenthicBox.
 *
 *
 *
 */
void InitInvertProperties(MSEBoxModel *bm, int guild){

	int cohort;

    /* Primary Production Properties */
	FunctGroupArray[guild].invertProps->chl = 0.0;
	FunctGroupArray[guild].invertProps->hN = 0.0;
	FunctGroupArray[guild].invertProps->maxPhagotrophy = 0.0;

	FunctGroupArray[guild].invertProps->uptakeFe = 0.0;
	FunctGroupArray[guild].invertProps->uptakeNH = 0.0;
    FunctGroupArray[guild].invertProps->releaseNH = 0.0;
	FunctGroupArray[guild].invertProps->uptakeNO = 0.0;
	FunctGroupArray[guild].invertProps->uptakeSi = 0.0;
	FunctGroupArray[guild].invertProps->grazeTot = 0.0;
	FunctGroupArray[guild].invertProps->nitrif = 0.0;

    /* Eat properties */
    for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
    	FunctGroupArray[guild].processProps[cohort].CLEAR = 0.0;
    	FunctGroupArray[guild].processProps[cohort].GrazeLive= 0.0;
        FunctGroupArray[guild].processProps[cohort].growth= 0.0;
        FunctGroupArray[guild].processProps[cohort].mortality= 0.0;
        FunctGroupArray[guild].processProps[cohort].grazing= 0.0;
        FunctGroupArray[guild].processProps[cohort].lysis = 0.0;
        FunctGroupArray[guild].processProps[cohort].dead = 0.0;
    }

    /* Invert Activities properties */
    FunctGroupArray[guild].invertProps->releaseNH = 0.0;
    FunctGroupArray[guild].invertProps->prodnDL = 0.0;
    FunctGroupArray[guild].invertProps->prodnDR  = 0.0;
	FunctGroupArray[guild].invertProps->transDR = 0.0;
}

int getCurrentStockID(MSEBoxModel *bm, int sp, int boxNumber, int relk)
{
	int sp_stock_type;
	int stock_id = 0;

	sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
	switch(sp_stock_type){
	case horiz_only:
		stock_id = bm->stock_struct[boxNumber][sp] - 1;
		break;
	case vert_only:
		stock_id = bm->v_stock_struct[relk][sp] - 1;
		break;
	case mixed_stock:
		stock_id = (bm->stock_struct[boxNumber][sp] - 1) +
			(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
		break;
	default:
		quit("No such stock structure case (%d) defined. Recode\n");
		break;
	}
	return stock_id;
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
		mL = bm->SP_prms[speciesIndex][jmL_id];
	else
		mL = bm->SP_prms[speciesIndex][mL_id];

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
 *  \brief Get initial values for vertebrate vectors
 *
 */
void setInitalVertVectors(MSEBoxModel *bm, FILE *llogfp)
{
    int fgIndex, cohort;

    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
            for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                VERTinfo[fgIndex][cohort][SN_id] = bm->atEcologyModule->localTracer[FunctGroupArray[fgIndex].structNTracers[cohort]];
                VERTinfo[fgIndex][cohort][RN_id] = bm->atEcologyModule->localTracer[FunctGroupArray[fgIndex].resNTracers[cohort]];
                VERTinfo[fgIndex][cohort][DEN_id] = bm->atEcologyModule->localTracer[FunctGroupArray[fgIndex].NumsTracers[cohort]];

				if(it_count == 1 && bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
					fprintf(llogfp, "VERTinfo[%d][%d][SN_id] = %.20e\n", fgIndex, cohort, VERTinfo[fgIndex][cohort][SN_id]);
	                fprintf(llogfp, "VERTinfo[%d][%d][RN_id] = %.20e\n", fgIndex, cohort, VERTinfo[fgIndex][cohort][RN_id]);
    	            fprintf(llogfp, "VERTinfo[%d][%d][DEN_id] = %.20e\n", fgIndex, cohort, VERTinfo[fgIndex][cohort][DEN_id]);
				}
            }
        }
    }
}
