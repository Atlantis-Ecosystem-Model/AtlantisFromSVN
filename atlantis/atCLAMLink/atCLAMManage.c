/**************************************************************************//**
\file
\brief The code to interface with the CLAM model.
\ingroup atCLAMLink

    File:       atCLAMLink.c
    Created:    20/11/2009
    Author:     Bec Gorton,   CSIRO Marine Laboratories,  2009
    Purpose:    The code to link to the CLAM model.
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

double getRequiredChange(MSEBoxModel *bm, int indicatorID, double indicatorValue){

    double change = 0;
    double minValue;
    double maxValue;

    minValue = bm->atCLAMLinkModule->indicators[indicatorID].minValue;
    maxValue = bm->atCLAMLinkModule->indicators[indicatorID].maxValue;

    change = ((maxValue - minValue)/2 - indicatorValue)/indicatorValue;

    if(bm->debug == clam_debug)
        fprintf(bm->logFile, "getRequiredChange - indicatorID = %d, indicatorValue = %e, minValue = %e, maxValue = %e, change = %e\n",
                indicatorID, indicatorValue, minValue, maxValue, change);
    return change;
}

/* Allocate the values in the impact array based on the required change and the number of output options for the given scenario */
void allocatedImpactWeightings(MSEBoxModel *bm, int indicatorID, double requiredChange){

}

/**
 * \brief Get the value of the indicator.
 *
 * We might want to change the way this is done.
 * Depends on if we want an average over the water column, a sediment value
 * or an epi value.
 *
 * We also might want to allow monitoring of indicators in each layer. If this is the case then
 * we would want to use the currentBox and currentLayer value.
 *
 */
double getBoxIndicatorValue(MSEBoxModel *bm, int indicatorIndex, int b){

    int i, count = 0;
    double sum = 0;
    double value = 0;


    count = 0;
    /* average though the water column if this is a wc tracer and/or sediment if sediment indicator */
    if(bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation  & 1){
        /* Sum over the water column correcting for volume*/
        for(i = 0; i < bm->boxes[b].nz; i++){
            sum += (bm->wctr[b][i][bm->atCLAMLinkModule->indicators[indicatorIndex].tracerID] * bm->boxes[b].area * bm->boxes[b].dz[i]);
        }
        count += bm->boxes[b].nz;
    }else if (bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation & 2){
        /* Sum over the water column */
        for(i = 0; i < bm->boxes[b].sm.nz; i++){
            sum += (bm->sedtr[b][i][bm->atCLAMLinkModule->indicators[indicatorIndex].tracerID] * bm->boxes[b].area * bm->boxes[b].sm.dz[i]);
        }
        count += bm->boxes[b].sm.nz;
    }
    else{
        /* include the epibenthid value*/
        sum += (bm->epi[b][bm->atCLAMLinkModule->indicators[indicatorIndex].tracerID] * bm->boxes[b].area);
        count++;
    }

    /* Now divide total volume of the box to give an area corrected average */
    value = sum/(bm->boxes[b].area * bm->boxes[b].botz);

    if(bm->debug == clam_debug){
        fprintf(bm->logFile, "getIndicatorValue - indicatorIndex = %d, return value = %e\n", indicatorIndex, value);
    }
    return value;

}

void checkIndicators(MSEBoxModel *bm){
    int i, j, b;
    double indicatorValue, change, requiredChange;

    for(i = 0; i < bm->atCLAMLinkModule->numIndicators; i++){

        /* Assign 'no change' weightings for this indicator */
        for(j = 0; j < bm->atCLAMLinkModule->indicators[i].numOutputLevels; j++){
            bm->atCLAMLinkModule->impact[i][j] = 0.0;
        }
        requiredChange = -MAXDOUBLE;
        /* For each site of interest - get the max required change*/
        for(b = 0; b < bm->nbox; b++){

            indicatorValue = getBoxIndicatorValue(bm, i, b);

            /* Check that the indicator is inside the allowed range */
            if(indicatorValue < bm->atCLAMLinkModule->indicators[i].minValue || indicatorValue < bm->atCLAMLinkModule->indicators[i].maxValue){

                /* get the required change */
                change = getRequiredChange(bm, i, indicatorValue);

                /* Save if its the max required change - might need other ways of doing this - might want to do weighted average over sites */
                requiredChange = max(change, requiredChange);
           }
        }
        /* Assign the impact values for this indicator */
        allocatedImpactWeightings(bm, i, requiredChange);
    }

    /* how do we select the scenario options to run - thats the big question */
    /* for each scenario we are going to try */
        /* try the scenario */

        /* Parse back the values from the CLAM */

        /* Calculate the value for this scenario */


        /* if this is the best scenario then save the 'scenario index' */

    /* implement the best strategy */
}
