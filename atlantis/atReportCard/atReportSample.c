/*
 * atReportSample.c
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


void Report_Card_Indices(MSEBoxModel *bm);
/**
 *
 *
 * Calculate the yearly averge measure values.
 */

void Yearly_Report_Card_Calculations(MSEBoxModel *bm){

	double sum;
	int ij, index, s;

	for(index = 0; index < bm->reportCard->numMeasures; index++){
		for (ij = 0; ij < bm->nbox; ij++) {

			if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

				sum = 0;
				for(s = 0; s < bm->reportCard->numSamples; s++){
					sum = sum + bm->reportCard->measures[index].boxSamples[s][ij];
				}
				bm->reportCard->measures[index].yearlyBoxAverage[ij] = sum/bm->reportCard->numSamples;
			}else{
				bm->reportCard->measures[index].yearlyBoxAverage[ij]  = 0;
			}
		}
	}

	bm->reportCard->numSamples = 0;

	Report_Card_Indices(bm);

}

void Report_Card_Indices(MSEBoxModel *bm){
	int index, ij;
	double guideline, logValue;

	for(index = 0; index < bm->reportCard->numMeasures; index++){
		for (ij = 0; ij < bm->nbox; ij++) {

			if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

				guideline = bm->reportCard->measures[index].boxGuidelines[ij];



				logValue = log2(bm->reportCard->measures[index].yearlyBoxAverage[ij]/guideline);


				if(logValue > 1)
					logValue = 1;

				if(logValue < -1)
					logValue = -1;


				if(ij == 8){
					fprintf(bm->logFile, "guideline = %e, logValue= %e\n", guideline, logValue);
				}
				bm->reportCard->measures[index].boxIndices[ij] = (logValue + 1)/2;
			}
		}
	}
}
/**
 *
 * Assuming at present if there is more than one tracer then the measure is the sum of the tracers.
 *
 *
 *
 *
 */

void Sample_Measure(MSEBoxModel *bm, int measureIndex){

	int ij, tracerIndex;
	double sum;

	/* ignore boundary and land boxes */
	for (ij = 0; ij < bm->nbox; ij++) {

		if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

			switch(bm->reportCard->measures[measureIndex].samplingLocation){
				case SURFACE:
					sum = 0;
					for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[measureIndex].numTracers; tracerIndex++){
						sum = sum + bm->wctr[ij][bm->boxes[ij].nz - 1][bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]];
					}
					bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = sum;

					fprintf(bm->logFile, "bm->reportCard->measures[measureIndex].boxSamples[ij] = %e\n", bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij]);
					break;

				case SEDIMENT:
					break;

				case WC_AVERAGE:
					break;

				case SAMPLE_EPI:
					break;

			}

		}else{
			bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = 0;
		}

	}

	Write_Report_Card(bm);

}

/**
 * Do the actual report card sampling.
 *
 * Will loop over the measures are do the sampling.
 *
 * Aggregation of measures into indicators happens elsewhere.
 *
 *
 */
void Report_Card_Sample(MSEBoxModel *bm){

	int index;



	fprintf(bm->logFile, "bm->reportCard->nextSampleTime = %e, bm->t = %e\n", bm->reportCard->nextSampleTime, bm->t);
	if(bm->t >= bm->reportCard->nextSampleTime){

		fprintf(bm->logFile, "in here\n");

		for(index = 0; index < bm->reportCard->numMeasures; index++){
			Sample_Measure(bm, index);
		}
		bm->reportCard->numSamples = bm->reportCard->numSamples + 1;

		bm->reportCard->nextSampleTime = bm->reportCard->nextSampleTime + bm->reportCard->samplingFrequency;
	}
}

