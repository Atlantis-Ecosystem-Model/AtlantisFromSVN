/**
 * \brief The biology util functions.
 * \ingroup atecology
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
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atecology.h"
#include "atecologyModule.h"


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
/**
 * \brief Get the current stock id for this species in the given box and depth.
 *
 *
 *
 *
 */
int getCurrentStockID(MSEBoxModel *bm, int sp, int boxNumber, int relk)
{
	int sp_stock_type;
	int stock_id = 0;


	sp_stock_type = (int)(FunctGroupArray[sp].speciesParams[stockstruct_type_id]);
	switch(sp_stock_type){
	case horiz_only:
		stock_id = bm->stock_struct[boxNumber][sp] - 1;
		break;
	case vert_only:
		stock_id = bm->v_stock_struct[relk][sp] - 1;
		break;
	case mixed_stock:
		stock_id = (bm->stock_struct[boxNumber][sp] - 1) +
			(bm->v_stock_struct[relk][sp] - 1) * ((int)(FunctGroupArray[sp].speciesParams[hstockstruct_id]));

		break;
	default:
		quit("No such stock structure case (%d) defined. Recode\n");
		break;
	}

	return stock_id;
}

/**
 *  \brief Get initial values for vertebrate vectors.
 *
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

