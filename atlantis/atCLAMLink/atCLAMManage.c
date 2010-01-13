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
#include <atCLAMLink.h>
#include <atCLAMLinkPrivate.h>

double calculateStandardDeviation(double *valueArray, int size) {

    int i;
    double mean, sum;
    double step1, returnValue;

    sum = 0;
    for (i = 0; i < size; i++) {
        sum = sum + valueArray[i];
    }
    mean = sum / size;
    printf("size = %d\n", size);
    printf("mean = %e\n", mean);

    step1 = 0;
    for (i = 0; i < size; i++) {
        step1 += pow((valueArray[i] - mean), 2);
    }
    returnValue = step1 / size;
    return returnValue;

}

/* Returns the required change in the tracer - note this is not a percentage Value */

double getRequiredChange(MSEBoxModel *bm, int indicatorID, double indicatorValue) {

    double change = 0;
    double minValue;
    double maxValue;

    minValue = bm->atCLAMLinkModule->indicators[indicatorID].minValue;
    maxValue = bm->atCLAMLinkModule->indicators[indicatorID].maxValue;

    change = (maxValue + minValue) / 2 - indicatorValue;

    if (bm->debug == clam_debug)
        fprintf(bm->logFile, "getRequiredChange - indicatorID = %d, indicatorValue = %e, minValue = %e, maxValue = %e, change = %e\n", indicatorID,
                indicatorValue, minValue, maxValue, change);
    return change;
}
double calculateSD(MSEBoxModel *bm, int indicatorID) {

    /* Find the mean value */
    int b;
    int i, count = 0;
    double value = 0;
    double *valueList;
    int size;

    count = 0;
    printf("bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation = %d\n",
            bm->atCLAMLinkModule->indicators[indicatorID].indicatorLocation);
    /* average though the water column if this is a wc tracer and/or sediment if sediment indicator */
    if (bm->atCLAMLinkModule->indicators[indicatorID].indicatorLocation & 1) {
        size = (bm->nbox - bm->nboundary) * bm->wcnz;
        valueList = AllocInit1DArrayDouble(size, 0.0);

        for (b = 0; b < bm->nbox; b++) {
            if (bm->boxes[b].type != BOUNDARY) {
                /* Sum over the water column correcting for volume*/
                printf("bm->boxes[b].nz= %d\n", bm->boxes[b].nz);
                for (i = 0; i < bm->boxes[b].nz; i++) {
                    valueList[count] = (bm->wctr[b][i][bm->atCLAMLinkModule->indicators[indicatorID].tracerID]);// * bm->boxes[b].dz[i]);
                    printf("box%d:%dvalueList[%d] = %e\n", b, i, count, valueList[count]);
                    count++;
                }
            }
        }

    } else if (bm->atCLAMLinkModule->indicators[indicatorID].indicatorLocation & 2) {
        size = (bm->nbox - bm->nboundary) * bm->sednz;
        valueList = AllocInit1DArrayDouble(size, 0.0);

        for (b = 0; b < bm->nbox; b++) {
            if (bm->boxes[b].type != BOUNDARY) {
                /* Sum over the sediment correcting for volume*/
                for (i = 0; i < bm->boxes[b].sm.nz; i++) {
                    valueList[count] = (bm->sedtr[b][i][bm->atCLAMLinkModule->indicators[indicatorID].tracerID]);//* bm->boxes[b].sm.dz[i]);
                    count++;
                }

            }
        }
    } else {
        /* include the epibenthid value*/
        size = (bm->nbox - bm->nboundary);
        valueList = AllocInit1DArrayDouble(size, 0.0);

        for (b = 0; b < bm->nbox; b++) {
            if (bm->boxes[b].type != BOUNDARY) {
                /* Sum over the sediment correcting for volume*/
                valueList[b] = (bm->epi[b][bm->atCLAMLinkModule->indicators[indicatorID].tracerID]);
                count++;
            }
        }
    }

    /* Now we have populated the list we can call the SD function */
    value = calculateStandardDeviation(valueList, count);
    d_free1d(valueList);
    return value;

}
/* Allocate the values in the impact array based on the required change and the number of output options for the given scenario */
void allocatedImpactWeightings(MSEBoxModel *bm, int indicatorID, double requiredChange) {
    int i, maxIndex;
    double sd;
    int numOutputStates = CLAMOutputOptions[bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputIndex].numStates;

    printf("bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputNam = %s\n", bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputName);
    printf("numOutputStates = %d\n", numOutputStates);
    /* loop through each of the possible output states */
    if (strcmp(bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputName, "Lake Temperature") == 0) {
        /* Calculate the SD */
        sd = calculateSD(bm, indicatorID);

        if (requiredChange > 1 / 2 * sd)
            maxIndex = 3;
        else if (requiredChange > 1 / 5 * sd)
            maxIndex = 2;
        else if (requiredChange < -1 / 3 * sd)
            maxIndex = 0;
        else
            maxIndex = 1;

    } else if (strcmp(bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputName, "Lake Salinity") == 0) {
        /* Calculate the SD */
        sd = calculateSD(bm, indicatorID);

        if (requiredChange > 1 / 3 * sd)
            maxIndex = 2;
        else if (requiredChange < -1 / 3 * sd)
            maxIndex = 0;
        else
            maxIndex = 1;
    }

    for (i = 0; i < numOutputStates; i++) {
        bm->atCLAMLinkModule->impact[indicatorID][i] = numOutputStates - abs(i - maxIndex);
        printf("bm->atCLAMLinkModule->impact[indicatorID][%d] = %e\n", i, bm->atCLAMLinkModule->impact[indicatorID][i]);
    }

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
double getBoxIndicatorValue(MSEBoxModel *bm, int indicatorIndex, int b) {

    int i, count = 0;
    double sum = 0;
    double value = 0;

    count = 0;
    printf("bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation = %d\n",
            bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation);
    /* average though the water column if this is a wc tracer and/or sediment if sediment indicator */
    if (bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation & 1) {
        /* Sum over the water column correcting for volume*/
        for (i = 0; i < bm->boxes[b].nz; i++) {
            sum += (bm->wctr[b][i][bm->atCLAMLinkModule->indicators[indicatorIndex].tracerID] * bm->boxes[b].dz[i]);
        }
        count += bm->boxes[b].nz;
    } else if (bm->atCLAMLinkModule->indicators[indicatorIndex].indicatorLocation & 2) {
        /* Sum over the water column */
        for (i = 0; i < bm->boxes[b].sm.nz; i++) {
            sum += (bm->sedtr[b][i][bm->atCLAMLinkModule->indicators[indicatorIndex].tracerID] * bm->boxes[b].sm.dz[i]);
        }
        count += bm->boxes[b].sm.nz;
    } else {
        /* include the epibenthid value*/
        sum += (bm->epi[b][bm->atCLAMLinkModule->indicators[indicatorIndex].tracerID]);
        count++;
    }

    /* Now divide total volume of the box to give an area corrected average */
    value = sum / (-1 * bm->boxes[b].botz);

    if (bm->debug == clam_debug) {
        fprintf(bm->logFile, "getIndicatorValue - indicatorIndex = %d, return value = %e\n", indicatorIndex, value);
    }
    return value;

}

double getScenarioImpact(MSEBoxModel *bm) {
    int indicatorIndex, i;
    double sum = 0;

    /* for each indicator */
    for (indicatorIndex = 0; indicatorIndex < bm->atCLAMLinkModule->numIndicators; indicatorIndex++) {
        for (i = 0; i < MAXNUMOUTPUTSTATES; i++)
            sum += bm->atCLAMLinkModule->outcomeValueArray[i] * bm->atCLAMLinkModule->impact[indicatorIndex][i];
    }
    return sum;
}
/**
 *
 * \brief Check the CLAM indicators.
 *
 * If any of the indicators is outside of the allowed range the we need to call the CLAM
 * for assistance in making a decision about which course of action to take to remedy the problem.
 */
void checkCLAMIndicators(MSEBoxModel *bm) {
    int i, j, b, numOutputStates;
    double indicatorValue, change, requiredChange;
    double tempIndicatorValue, scenarioImpact, maxScenarioImpact;
    int scenarioIndex, strategyIndex;
    int maxStrategyIndex = -1, maxScenarioIndex = -1;

    maxScenarioImpact = -1;
    for (i = 0; i < bm->atCLAMLinkModule->numIndicators; i++) {

        /* By default we are not running the scenarios attached to this indicator */
        bm->atCLAMLinkModule->indicators[i].runScenarios = FALSE;
        numOutputStates = CLAMOutputOptions[bm->atCLAMLinkModule->indicators[i].CLAMOutputIndex].numStates;
        requiredChange = 0;
        /* For each site of interest - get the max required change*/
        for (b = 0; b < bm->nbox; b++) {

            if (bm->boxes[b].type != BOUNDARY) {
                tempIndicatorValue = getBoxIndicatorValue(bm, i, b);

                /* Check that the indicator is inside the allowed range */
                if (tempIndicatorValue < bm->atCLAMLinkModule->indicators[i].minValue || tempIndicatorValue
                        > bm->atCLAMLinkModule->indicators[i].maxValue) {

                    /* get the required change */
                    change = getRequiredChange(bm, i, tempIndicatorValue);

                    /* Save if its the max required change - might need other ways of doing this - might want to do weighted average over sites */
                    if (change > requiredChange || requiredChange == 0) {
                        requiredChange = change;
                        indicatorValue = tempIndicatorValue;
                    }
                }
            }
        }
        if (requiredChange != 0) {
            /* Assign the impact values for this indicator */
            allocatedImpactWeightings(bm, i, requiredChange);

            /* Add the scenarios for this indicator to the list of scenarios to run */
            bm->atCLAMLinkModule->indicators[i].runScenarios = TRUE;
        } else {
            /* Assign 'no change' weightings for this indicator */
            for (j = 0; j < numOutputStates; j++) {
                bm->atCLAMLinkModule->impact[i][j] = 0.0;
            }
        }
    }

    /* initialise the scenario strategies to 0*/
    for (scenarioIndex = 0; scenarioIndex < numScenarioOptions; scenarioIndex++) {
        CLAMScenarioOptions[scenarioIndex].optionSelected = 0;
    }
    /* Not sure what to do about the fact that we can run more than one scenario at once */
    /* For each scenario */
    for (i = 0; i < bm->atCLAMLinkModule->numIndicators; i++) {
        if (bm->atCLAMLinkModule->indicators[i].runScenarios == TRUE) {
            for (scenarioIndex = 0; scenarioIndex < bm->atCLAMLinkModule->indicators[i].numScenarioLinks; scenarioIndex++) {

                /* Set all the scenarios to 0 */

                /* for each strategy in this scenario */
                for (strategyIndex = 0; strategyIndex < CLAMScenarioOptions[scenarioIndex].maxOptionValue; strategyIndex++) {
                    /* Select this strategy - this is done so its flagged in the CLAM input file */
                    CLAMScenarioOptions[scenarioIndex].optionSelected = strategyIndex;

                    /* Write out the CLAM input file*/
                    createCLAMInputFile(bm);
                    /* run the CLAM */

                    /* Read in the CLAM output file*/
                    /* Right - its should be all good now - so read in the data file */
                    printf("atCLAMLink: Reading in the CLAM output data.\n");
                    parseCLAMOutputFile(bm);

                    /* Calculate the scenarioImpact value */
                    scenarioImpact = getScenarioImpact(bm);
                    printf("scenarioImpact = %e\n", scenarioImpact);
                    /* If best save this scenario info for later implementation */
                    if (scenarioImpact > maxScenarioImpact) {
                        maxScenarioImpact = scenarioImpact;
                        maxStrategyIndex = strategyIndex;
                        maxScenarioIndex = scenarioIndex;
                    }
                }

                /* unselect this scenario */
                CLAMScenarioOptions[scenarioIndex].optionSelected = 0;
            }
        }
    }
    /* implement the 'best' strategy */
    printf("maxScenarioImpact = %e\n", maxScenarioImpact);
    printf("maxStrategyIndex = %d\n", maxStrategyIndex);
    printf("maxScenarioImpact = %e\n", maxScenarioImpact);

}
