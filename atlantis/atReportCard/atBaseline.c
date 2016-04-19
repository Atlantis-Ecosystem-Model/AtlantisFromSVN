/*
 * atBaseline.c
 *
 *  Created on: 23/02/2016
 *      Author: bec
 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <convertXML.h>
#include <atReportCard.h>
#include <netcdf.h>

/**
 * Do the baseline sampling. This will be used to calculate the baseline value per box.
 *
 *
 */
void Report_Card_Baseline_Sample(MSEBoxModel *bm) {
	double sum;
	int index, ij, tracerIndex;


	for(index = 0; index < bm->reportCard->numMeasures; index++){

		if(bm->reportCard->measures[index].guidelineType == SEAGRASS_GUIDELINES || bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){

			/* Loop over all active boxes.*/
			for (ij = 0; ij < bm->nbox; ij++) {

				if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

					/* we know these are epi tracers so hard code this in for now - might want to expand in the future */
					sum = 0;
					for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[index].numTracers; tracerIndex++){
						sum = sum + bm->epi[ij][bm->reportCard->measures[index].tracerIndicies[tracerIndex]];

						/*if(ij == 15 && index == 7){
							fprintf(bm->logFile, "tracer %s (%d), sample index = %d, box %d, value = %e, sum = %e\n",
									bm->reportCard->measures[index].tracerNames[tracerIndex], bm->reportCard->measures[index].tracerIndicies[tracerIndex],
									bm->reportCard->measures[index].baselineSampleIndex, ij,
									bm->epi[ij][bm->reportCard->measures[index].tracerIndicies[tracerIndex]], sum );
						}*/
					}

					bm->reportCard->measures[index].baselineSamples[bm->reportCard->measures[index].baselineSampleIndex][ij] = sum;
				}
			}
		}

		/* Do the species composition */
		if(bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){

			/* Loop over all active boxes.*/
			for (ij = 0; ij < bm->nbox; ij++) {

				if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

					/* we know these are epi tracers so hard code this in for now - might want to expand in the future */
					sum = 0;
					for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[index].numSpecies1; tracerIndex++){
						sum = sum + bm->epi[ij][bm->reportCard->measures[index].speciesTracers[0][tracerIndex]];

						/*if(ij == 15 && index == 7){
							fprintf(bm->logFile, "tracer %s (%d), sample index = %d, box %d, value = %e, sum = %e\n",
									bm->reportCard->measures[index].species1Names[tracerIndex], bm->reportCard->measures[index].speciesTracers[0][tracerIndex],
									bm->reportCard->measures[index].baselineSampleIndex, ij,
									bm->epi[ij][bm->reportCard->measures[index].speciesTracers[0][tracerIndex]], sum );
						}*/


					}

					bm->reportCard->measures[index].baselineSpeciesCompSamples[0][bm->reportCard->measures[index].baselineSampleIndex][ij] = sum;

					sum = 0;
					for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[index].numSpecies2; tracerIndex++){
						sum = sum + bm->epi[ij][bm->reportCard->measures[index].speciesTracers[1][tracerIndex]];

						/*if(ij == 15 && index == 7){
							fprintf(bm->logFile, "tracer %s (%d), sample index = %d, box %d, value = %e, sum = %e\n",
									bm->reportCard->measures[index].species2Names[tracerIndex], bm->reportCard->measures[index].speciesTracers[1][tracerIndex],
									bm->reportCard->measures[index].baselineSampleIndex, ij,
									bm->epi[ij][bm->reportCard->measures[index].speciesTracers[0][tracerIndex]], sum );
						}*/


					}

					bm->reportCard->measures[index].baselineSpeciesCompSamples[1][bm->reportCard->measures[index].baselineSampleIndex][ij] = sum;
				}
			}
		}
		bm->reportCard->measures[index].baselineSampleIndex++;
	}

	bm->reportCard->nextBaselineSampleTime = bm->reportCard->nextBaselineSampleTime + bm->reportCard->baselineSampleFreq;

	printf("bm->reportCard->nextBaselineSampleTime = %e\n", bm->reportCard->nextBaselineSampleTime);
}

/**
 * Calculate the box baseline value.
 *
 *
 */
void Report_Card_Calculate_Baseline(MSEBoxModel *bm) {
	double sum, sd, cv, sum1, sum2,  comp, mixed;
	int index, ij, s, i;


	for(index = 0; index < bm->reportCard->numMeasures; index++){

		if(bm->reportCard->measures[index].guidelineType == SEAGRASS_GUIDELINES || bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){

			/* Loop over all active boxes.*/
			for (ij = 0; ij < bm->nbox; ij++) {

				if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

					sum = 0;

					for(s = 0; s < bm->reportCard->measures[index].numBaselineSamples; s++){
						sum = sum + bm->reportCard->measures[index].baselineSamples[s][ij];
					}
					bm->reportCard->measures[index].boxBaselines[ij] = sum/bm->reportCard->measures[index].numBaselineSamples;

					/* Now we have the mean we can also calculate the CV */
					sum = 0;

					for(s = 0; s < bm->reportCard->measures[index].numBaselineSamples; s++){
						sum = sum + pow(bm->reportCard->measures[index].baselineSamples[s][ij] - bm->reportCard->measures[index].boxBaselines[ij], 2);
					}

					sd = sqrt(sum / (bm->reportCard->measures[index].numBaselineSamples - 1));
					cv = sd/bm->reportCard->measures[index].boxBaselines[ij];

					/* Set to -1 in case we can't classify */
					bm->reportCard->measures[index].boxClassifications[ij] = bm->reportCard->measures[index].numCVClassifications;

					/* Simple classification */
					for(i = 0; i < bm->reportCard->measures[index].numCVClassifications; i++){
						if(cv < bm->reportCard->measures[index].cvClassifications[i]){
							bm->reportCard->measures[index].boxClassifications[ij] = i;
						}
					}

					if(bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){

						/* also need to take into account the species composition */
						sum1 = 0;
						for(s = 0; s < bm->reportCard->measures[index].numBaselineSamples; s++){
							sum1 = sum1 + bm->reportCard->measures[index].baselineSpeciesCompSamples[0][s][ij];
						}

						sum2 = 0;
						for(s = 0; s < bm->reportCard->measures[index].numBaselineSamples; s++){
							sum2 = sum2 + bm->reportCard->measures[index].baselineSpeciesCompSamples[1][s][ij];
						}

						if(sum1 < sum2){
							comp = sum1/sum2;
						}else{
							comp = sum2/sum1;
						}

						if(comp < 0.8){
							mixed = 0;
						}else{
							/* mixed species */
							mixed = 1;
						}

						bm->reportCard->measures[index].boxClassifications[ij] = bm->reportCard->measures[index].boxClassifications[ij] * 2 + mixed;
					}

					if(bm->reportCard->measures[index].boxClassifications[ij] == -1){
						quit("Unable to classiify the measure %s in box %d, cv= %e, baseline = %e\n", bm->reportCard->measures[index].measureName, ij, cv, bm->reportCard->measures[index].boxBaselines[ij]);
					}

				}
			}
		}
	}
}

