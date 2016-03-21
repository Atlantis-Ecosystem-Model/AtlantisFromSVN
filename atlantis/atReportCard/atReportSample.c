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


void Calculate_Report_Card_Indices(MSEBoxModel *bm);
void Yearly_Sub_Indicator_Calculations(MSEBoxModel *bm);
void Yearly_Indicator_Calculations(MSEBoxModel *bm);


/**
 *
 *
 * Calculate the yearly average measure values for both boxes and regions.
 *
 * The region values are based on the box values are the prop that each box contributes to each region
 */

void Yearly_Measure_Calculations(MSEBoxModel *bm){

	double sum;
	int ij, index, s, r;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* First calculate the box averages */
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

		/* Now do the region values based on the yearly box values and the box contributions to each region */
		for(r = 0; r < bm->reportCard->numRegions; r++){

			bm->reportCard->measures[index].yearlyRegionAverage[r] = 0;

			for (ij = 0; ij < bm->nbox; ij++) {
				if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

					if(bm->reportCard->measures[index].samplingLocation == SAMPLE_EPI){

						if(bm->boxes[ij].reef > 0){
							bm->reportCard->measures[index].yearlyRegionAverage[r] += bm->reportCard->measures[index].yearlyBoxAverage[ij] * bm->reportCard->regions[r].boxContributions[ij];
						}
					}else{

						bm->reportCard->measures[index].yearlyRegionAverage[r] += bm->reportCard->measures[index].yearlyBoxAverage[ij] * bm->reportCard->regions[r].boxContributions[ij];
					}
				}
			}
		}
	}
}

/**
 *
 *
 * Calculate the yearly average measure values for both boxes and regions.
 *
 * The region values are based on the box values are the prop that each box contributes to each region
 */

void Yearly_Report_Card_Calculations(MSEBoxModel *bm){

	/* Calculate the yearly average box and region measures */
	Yearly_Measure_Calculations(bm);


	/* reset the number of samples back to 0 so we average over the correct number of samples next year */

	bm->reportCard->numSamples = 0;


	/* Now calculate the report card indices - these are the values per measure eg Total Nitrogen - they are aggregated into indicator later */
	/* Values are calculated per box and region to assist with debugging */
	Calculate_Report_Card_Indices(bm);

	/* Write out the yearly data */
	Write_Annual_Report_Card_Data(bm);

}


/**
 * Calculate the actual value based on its guideline.
 *
 * Functionality is based on page 20 of the 2015 Report Card Technical report from the GHHP web site:
 *
 * measureValue = Annual mean measure value per site
 *
 * logValue = Log2 (annual mean measure divided by guideline)
 *
 * Cap the amplitude to be bound within -1 and +1 corresponding to minimum and maximums of half and twice the guideline values
 *
 * Scale the indices to range between 0 and 1
 *
 */
static double Calculate_Indices(MSEBoxModel *bm, double guideline, double measureValue){
	double logValue, returnValue;


	logValue = log2(measureValue/guideline);

	if(logValue > 1)
		logValue = 1;

	if(logValue < -1)
		logValue = -1;

	returnValue = (logValue + 1)/2;

	return returnValue;

}

/**
 * Calculate the indices for boxes and regions.
 *
 *	Land and boundary boxes are ignored.
 *
 *	Region values are based on box values and the box-region contribution values from input prm file.
 *
 */
void Calculate_Report_Card_Indices(MSEBoxModel *bm){
	int index, ij;
	double wohSum = 0;


	Set_Region_Guildlines(bm);

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		wohSum = 0;
		/* Do the box values first */
		for (ij = 0; ij < bm->nbox; ij++) {

			if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

				bm->reportCard->measures[index].boxIndices[ij] = Calculate_Indices(bm,
						bm->reportCard->measures[index].boxGuidelines[ij],
						bm->reportCard->measures[index].yearlyBoxAverage[ij]);

			}
		}

		/* Do the region values next */
		for (ij = 0; ij < bm->reportCard->numRegions; ij++) {

			bm->reportCard->measures[index].regionIndices[ij] = Calculate_Indices(bm,
					bm->reportCard->measures[index].regionGuidelines[ij],
					bm->reportCard->measures[index].yearlyRegionAverage[ij]);

			wohSum = wohSum + bm->reportCard->measures[index].regionIndices[ij];

		}
		bm->reportCard->measures[index].wOHIndex = wohSum/bm->reportCard->numRegions;
	}



	Yearly_Sub_Indicator_Calculations(bm);
	Yearly_Indicator_Calculations(bm);
}

/**
 * Calculate the sub_indicator values.
 *
 * These are generally the average of the measures but in some cases they are the max or min value.
 *
 * Values are calculated for boxes, regions, and whole of harbour.
 *
 */
void Yearly_Sub_Indicator_Calculations(MSEBoxModel *bm){
	double sum, measureMax, measureMin, value;
	int ij, index, m;
	double wohSum;

	for(index = 0; index < bm->reportCard->numSubIndicators; index++){

		/* Do the box values first */
		for (ij = 0; ij < bm->nbox; ij++) {

			switch(bm->reportCard->subIndicators[index].aggregationType){
				case AGGREGATION_MIN:

					measureMin = 1000;
					for(m = 0; m < bm->reportCard->subIndicators[index].numMeasures; m++){
						value = bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].boxIndices[ij];
						if(value < measureMin)
							measureMin = value;
					}

					bm->reportCard->subIndicators[index].boxIndices[ij] = measureMin;
					break;

				case AGGREGATION_MAX:

					measureMax = 0;
					for(m = 0; m < bm->reportCard->subIndicators[index].numMeasures; m++){
						value = bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].boxIndices[ij];
						if(value > measureMax)
							measureMax = value;
					}

					bm->reportCard->subIndicators[index].boxIndices[ij] = measureMax;
					break;


				case AGGREGATION_AVERAGE:

					sum = 0;
					for(m = 0; m < bm->reportCard->subIndicators[index].numMeasures; m++){
						sum = sum + bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].boxIndices[ij];
					}
					bm->reportCard->subIndicators[index].boxIndices[ij] = sum/bm->reportCard->subIndicators[index].numMeasures;
					break;
			}
		}

		wohSum = 0;
		/* Do the region values next */
		for (ij = 0; ij < bm->reportCard->numRegions; ij++) {

			switch(bm->reportCard->subIndicators[index].aggregationType){
				case AGGREGATION_MIN:

					measureMin = 1000;
					for(m = 0; m < bm->reportCard->subIndicators[index].numMeasures; m++){
						value = bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].regionIndices[ij];
						if(value < measureMin)
							measureMin = value;
					}

					bm->reportCard->subIndicators[index].regionIndices[ij] = measureMin;
					break;

				case AGGREGATION_MAX:

					measureMax = 0;
					for(m = 0; m < bm->reportCard->subIndicators[index].numMeasures; m++){
						value = bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].regionIndices[ij];
						if(value > measureMax)
							measureMax = value;
					}

					bm->reportCard->subIndicators[index].regionIndices[ij] = measureMax;
					break;


				case AGGREGATION_AVERAGE:

					sum= 0;
					for(m = 0; m < bm->reportCard->subIndicators[index].numMeasures; m++){
						sum = sum + bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].regionIndices[ij];
					}
					bm->reportCard->subIndicators[index].regionIndices[ij] = sum/bm->reportCard->subIndicators[index].numMeasures;
					break;
			}
			wohSum = wohSum + bm->reportCard->subIndicators[index].regionIndices[ij];

		}
		bm->reportCard->subIndicators[index].wOHIndex = wohSum/bm->reportCard->numRegions;
	}
}

/**
 * Calculate the indicator values.
 *
 * These are generally the average of the measures but in some cases they are the max or min value.
 *
 * Values are calculated for boxes, regions, and whole of harbour.
 *
 */
void Yearly_Indicator_Calculations(MSEBoxModel *bm){
	double sum, measureMin, measureMax, value;
	int ij, index, m;
	double wohSum;


	for(index = 0; index < bm->reportCard->numIndicators; index++){

		/* Do the box values first */
		for (ij = 0; ij < bm->nbox; ij++) {

			switch(bm->reportCard->subIndicators[index].aggregationType){
				case AGGREGATION_MIN:

					measureMin = 1000;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->measures[bm->reportCard->indicators[index].subIndicatorIndicies[m]].boxIndices[ij];
						if(value < measureMin)
							measureMin = value;
					}

					bm->reportCard->indicators[index].boxIndices[ij] = measureMin;
					break;

				case AGGREGATION_MAX:

					measureMax = 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->measures[bm->reportCard->indicators[index].subIndicatorIndicies[m]].boxIndices[ij];
						if(value > measureMax)
							measureMax = value;
					}

					bm->reportCard->indicators[index].boxIndices[ij] = measureMax;
					break;


				case AGGREGATION_AVERAGE:

					sum= 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						sum = sum + bm->reportCard->measures[bm->reportCard->indicators[index].subIndicatorIndicies[m]].boxIndices[ij];
					}
					bm->reportCard->indicators[index].boxIndices[ij] = sum/bm->reportCard->indicators[index].numSubIndicators;
					break;
			}
		}

		wohSum = 0;

		/* Do the region values next */
		for (ij = 0; ij < bm->reportCard->numRegions; ij++) {

			switch(bm->reportCard->subIndicators[index].aggregationType){
				case AGGREGATION_MIN:

					measureMin = 1000;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->measures[bm->reportCard->indicators[index].subIndicatorIndicies[m]].regionIndices[ij];
						if(value < measureMin)
							measureMin = value;
					}

					bm->reportCard->indicators[index].regionIndices[ij] = measureMin;
					break;

				case AGGREGATION_MAX:

					measureMax = 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->measures[bm->reportCard->indicators[index].subIndicatorIndicies[m]].regionIndices[ij];
						if(value > measureMax)
							measureMax = value;
					}

					bm->reportCard->indicators[index].regionIndices[ij] = measureMax;
					break;


				case AGGREGATION_AVERAGE:

					sum= 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						sum = sum + bm->reportCard->measures[bm->reportCard->indicators[index].subIndicatorIndicies[m]].regionIndices[ij];
					}
					bm->reportCard->indicators[index].regionIndices[ij] = sum/bm->reportCard->indicators[index].numSubIndicators;
					break;
			}

			wohSum = wohSum + bm->reportCard->indicators[index].regionIndices[ij];

		}
		bm->reportCard->indicators[index].wOHIndex = wohSum/bm->reportCard->numRegions;

	}
}


/**
 * Average the data down the water column.
 * Samples are taken every 0.5m.
 *
 *
 */
double Get_WC_Average_Sample(MSEBoxModel *bm, int measureIndex, int boxIndex){

	int layerIndex, sampleCount, tracerIndex;
	double botZ, layerSum, z;
	double sum;


	layerIndex = bm->boxes[boxIndex].nz - 1;
	layerSum = bm->boxes[boxIndex].dz[layerIndex];
	botZ = (-1.0 * bm->boxes[boxIndex].botz);

	if(boxIndex == 204)
		fprintf(bm->logFile ,"botZ = %e\n", botZ);

	sum = 0;
	sampleCount = 0;

	z = 0;
	while (z < botZ){
		if(boxIndex == 204)
			fprintf(bm->logFile, "mesaure Name %s, box %d, sampleCount = %d, layerIndex = %d, z = %f\n",
				bm->reportCard->measures[measureIndex].measureName, boxIndex, sampleCount, layerIndex, z);

		if (z > layerSum){
			layerIndex = layerIndex - 1;
			layerSum = layerSum + bm->boxes[boxIndex].dz[layerIndex];
		}

		sampleCount++;
		for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[measureIndex].numTracers; tracerIndex++){
			sum = sum + bm->wctr[boxIndex][layerIndex][bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]];
			if(boxIndex == 204)
				fprintf(bm->logFile, "Tracer value = %e, tracer Index = %d\n", bm->wctr[boxIndex][layerIndex][bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]],
						bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]);
		}
		z = z + 0.5;
	}

	sum = sum / sampleCount;

	return sum;

}
/**
 *
 *	Do the actual sample measuring. No sampling error is assumed at this stage. Will incorporate this later (using assessment functions ) if required.
 *
 *  Assuming at present if there is more than one tracer then the measure is the sum of the tracers.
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


					//fprintf(bm->logFile, "MeasureName %s, bm->reportCard->measures[measureIndex].boxSamples[ij] = %e\n", bm->reportCard->measures[measureIndex].measureName, bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij]);
					break;

				case SEDIMENT:
					break;

				case WC_AVERAGE:
					bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = Get_WC_Average_Sample(bm, measureIndex, ij);
					//fprintf(bm->logFile, "MeasureName %s, bm->reportCard->measures[measureIndex].boxSamples[ij] = %e\n",  bm->reportCard->measures[measureIndex].measureName, bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij]);

					break;

				case SAMPLE_EPI:

					sum = 0;
					for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[measureIndex].numTracers; tracerIndex++){
						sum = sum + bm->epi[ij][bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]];
					}
					if(bm->boxes[ij].reef > 0 && sum > bm->min_pool){
						fprintf(bm->logFile, "bm->boxes[ij = %d].reef = %e, sum = %e\n", ij,  bm->boxes[ij].reef, sum);

						bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = bm->boxes[ij].reef/sum;
					}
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

