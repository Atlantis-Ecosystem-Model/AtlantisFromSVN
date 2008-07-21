#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"
#include "atecologyModule.h"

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
 *	Get initial values for vertebrate vectors
 *
 *
 */
void setInitalVertVectors(MSEBoxModel *bm, double *Pool)
{
	int fgIndex, cohort;

	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
	{
		if(FunctGroupArray[fgIndex].isVertebrate == TRUE)
		{
			for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
			{
				VERTinfo[fgIndex][cohort][SN_id] = Pool[FunctGroupArray[fgIndex].structNTracers[cohort]];
				VERTinfo[fgIndex][cohort][RN_id] = Pool[FunctGroupArray[fgIndex].resNTracers[cohort]];
				VERTinfo[fgIndex][cohort][DEN_id] = Pool[FunctGroupArray[fgIndex].NumsTracers[cohort]];
			}
		}
	}
}



/** 
 *  Get initial values for vertebrate vectors
 *
 *
 */
void setInitalVertVectorsNew(MSEBoxModel *bm)
{
    int fgIndex, cohort;

    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
    {
        if(FunctGroupArray[fgIndex].isVertebrate == TRUE)
        {
            for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
            {
                VERTinfo[fgIndex][cohort][SN_id] = em->localTracer[FunctGroupArray[fgIndex].structNTracers[cohort]];
                VERTinfo[fgIndex][cohort][RN_id] = em->localTracer[FunctGroupArray[fgIndex].resNTracers[cohort]];
                VERTinfo[fgIndex][cohort][DEN_id] = em->localTracer[FunctGroupArray[fgIndex].NumsTracers[cohort]];
            }
        }
    }
}
