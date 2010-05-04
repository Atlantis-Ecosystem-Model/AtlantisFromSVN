/**************************************************************************//**
\file
\brief The code to interface with the CLAM model.
\ingroup atCLAMLink

    File:		atCLAMLink.c
	Created:	4/9/2008
	Author:		Bec Gorton,   CSIRO Marine Laboratories,  2009
	Purpose:	The code to link to the CLAM model.
    Note:

    Revisions:

*************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include <atlink.h>
#include "atCLAMLinkPrivate.h"

static void Calculate_Max_Output_States(MSEBoxModel *bm);

/**
 * \brief Initialise the CLAM-Atlantis linkage module.
 *
 * This function will read in the linkage parameters from the bm->CLAMLinkageprmIfname file.
 * The necessary arrays will be allocated, the CLAM ini file will be generated (this only needs to happen at the start
 * of the model run) and the maximum number of output states will be calculated.
 *
 */
int CLAM_Init(MSEBoxModel *bm){

	int i, index;

	for(i = 0; i < numClamIndicators; i++){
		for(index= 0; index < CLAMOutputOptions[i].numStates; index++){
			fprintf(bm->logFile, "CLAMOutputOptions[%d].OutputStates[index] = %e\n", i, CLAMOutputOptions[i].OutputStates[index]);
		}
	}


    Read_CLAM_Link_Params(bm, bm->CLAMLinkageprmIfname);

	Allocate_CLAM_Arrays(bm);

    /* Create the CLAM ini file */
    //Create_CLAM_Ini_File(bm);

    /*Find the maximum number of output states */
    Calculate_Max_Output_States(bm);

    return TRUE;
}


/**
 * \brief Allocate the arrays used in the code that determines the 'best' management scenario to implement
 * within Atlantis.
 */
void Allocate_CLAM_Arrays(MSEBoxModel *bm){

    outcomeValueArray = AllocInit4DArrayDouble(MAXNUMOUTPUTSTATES, maxStrategyOptions, numScenarioOptions, numClamIndicators, 0.0);
    expectedValue = AllocInit3DArrayDouble(numClamIndicators, maxStrategyOptions, numScenarioOptions, 0.0);
    variance = AllocInit3DArrayDouble(numClamIndicators, maxStrategyOptions, numScenarioOptions, 0.0);
    distance = AllocInit3DArrayDouble(numClamIndicators, maxStrategyOptions, numScenarioOptions, 0.0);
    euclidDistance = AllocInit2DArrayDouble(maxStrategyOptions, numScenarioOptions, 0.0);
    indicatorWeightings = AllocInit1DArrayDouble(numClamIndicators, 0.0);
}
/**
 * \brief Free the arrays used in the code that determines the 'best' management scenario to implement
 * within Atlantis.
 */
void Free_CLAM_Arrays(MSEBoxModel *bm){

    d_free4d(outcomeValueArray);
    d_free3d(expectedValue);
    d_free3d(variance);
    d_free3d(distance);
    d_free2d(euclidDistance);
    d_free1d(indicatorWeightings);
    free(indicators);
    free(CLAMScenarioOptions);
}

void CLAM_Free(MSEBoxModel *bm){
	Free_CLAM_Arrays(bm);
}
/*
 * \brief Find the max number of output states from the CLAMOutputOptions array.
 */
static void Calculate_Max_Output_States(MSEBoxModel *bm){

    int i;
    int count = 0;
    int maxCount = 0;

    /* Find the max number of output states. */
    for(i = 0; i < numClamIndicators; i++){
        count = CLAMOutputOptions[i].numStates;
        maxCount = max(maxCount, count);
    }
    maxNumOutputStates = maxCount;
}
