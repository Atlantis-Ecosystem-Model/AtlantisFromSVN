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
	int ij, index, s, r, count;
	double *scaledBoxContributions = (double *)malloc(sizeof(double)*bm->nbox);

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

			if(bm->reportCard->measures[index].samplingLocation == SAMPLE_EPI){
				sum = 0;
				count = 0;
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {
						if(bm->reportCard->measures[index].yearlyBoxAverage[ij] > 0 && bm->reportCard->regions[r].boxContributions[ij] > 0){
							sum = sum + bm->reportCard->regions[r].boxContributions[ij];
							count++;
						}
					}
				}
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {
						if(bm->reportCard->measures[index].yearlyBoxAverage[ij] > 0 && bm->reportCard->regions[r].boxContributions[ij] > 0){
							scaledBoxContributions[ij] =  bm->reportCard->regions[r].boxContributions[ij]/sum;
							//scaledBoxContributions[ij] =  1.0/count;


						}else{
							scaledBoxContributions[ij] =  0;
						}

					}
				}


			}

			for (ij = 0; ij < bm->nbox; ij++) {
				if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

					if(bm->reportCard->measures[index].samplingLocation == SAMPLE_EPI){
						if(bm->reportCard->measures[index].yearlyBoxAverage[ij] > 0){
							sum= sum + bm->reportCard->measures[index].yearlyBoxAverage[ij];
						}

						//if(bm->boxes[ij].reef > 0){
							bm->reportCard->measures[index].yearlyRegionAverage[r] += bm->reportCard->measures[index].yearlyBoxAverage[ij] * scaledBoxContributions[ij];

//							if(scaledBoxContributions[ij] > 0){
//								fprintf(bm->logFile, "box = %d, region = %d, bm->reportCard->measures[index].yearlyRegionAverage[r] = %e, bm->reportCard->measures[index].yearlyBoxAverage[ij= %e, scaledBoxContributions[ij]= %e\n",
//										ij, r, bm->reportCard->measures[index].yearlyRegionAverage[r], bm->reportCard->measures[index].yearlyBoxAverage[ij], scaledBoxContributions[ij]);
//							}
						//}
					}else{

						bm->reportCard->measures[index].yearlyRegionAverage[r] += bm->reportCard->measures[index].yearlyBoxAverage[ij] * bm->reportCard->regions[r].boxContributions[ij];
					}
				}
			}
		}
	}
	free(scaledBoxContributions);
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


	if (measureValue == 0)
		return 0;

	logValue = log2(measureValue/guideline);

	if(logValue > 1)
		logValue = 1;

	if(logValue < -1)
		logValue = -1;

	returnValue = (logValue + 1)/2;

	return returnValue;

}

/**
 * Calculate the actual value based on its guideline.
 *
 * This functionality us a bit different to the other method. Here the indicies calculated are not the same on either side
 * of the guideline - it depends on the distance from the min and max values.
 *
 * These are used in the calculations of the coral indicators. See the Coral report card documentation on the wiki for more information.
 *
 */
static double Calculate_MinMax_Indices(MSEBoxModel *bm, double guideline, double minDistance, double maxDistance, double measureValue){
	double distance, value, returnValue;

	if (measureValue == 0)
		return 0;

	if (measureValue <= guideline)
		distance = minDistance;
	else
		distance = maxDistance;

	value = (guideline - measureValue)/distance;

	returnValue = 1 - (value + 1)/2;

	if(returnValue > 1)
		returnValue = 1;

	if(returnValue < 0)
		returnValue = 0;

	return returnValue;
}

/**
 * Calculate the actual value based on its guideline.
 *
 * This functionality us a bit different to the other method. Here the indicies calculated are not the same on either side
 * of the guideline - it depends on the distance from the min and max values.
 *
 */
static double Calculate_MinMaxReverse_Indices(MSEBoxModel *bm, double guideline, double minDistance, double maxDistance, double measureValue){
	double distance, value, returnValue;

	if (measureValue == 0)
		return 0;

	if (measureValue <= guideline)
		distance = maxDistance;
	else
		distance = minDistance;

	value = (guideline - measureValue)/distance;

	returnValue = (value + 1)/2;

	if(returnValue > 1)
		returnValue = 1;

	if(returnValue < 0)
		returnValue = 0;

	return returnValue;
}

/**
 * Calculate the seagrass indicator values. In the GHHP these are done at the meadow level - here we have to deal with the box level.
 *
 *
 *	I have checked these calculations match the outcomes in the report.
 *
 */
static double Calculate_Seagrass_Indicies(MSEBoxModel *bm, int measureIndex, int boxIndex, double baseline, int classification, double measureValue){

	int gradeIndex, measureGrade;
	double gradeLowerBounds[5]; /* just 5 values - just need the boundaries */
	double areaDiff, areaRange, areaProp, score;

	/* Step 1: Calculate the lower threshold bounds based on classification and baseline */

	for(gradeIndex = 0; gradeIndex <=IND_VERY_POOR; gradeIndex++){
		gradeLowerBounds[gradeIndex] = baseline + (bm->reportCard->measures[measureIndex].classificationRanges[classification][gradeIndex] * baseline);
	}

	/* Step 2 - find appropriate grade */

	measureGrade = -1;
	for(gradeIndex = IND_VERY_POOR; gradeIndex >= IND_VERY_GOOD; gradeIndex--){
		fprintf(bm->logFile, "gradeLowerBounds[gradeIndex = %d] = %e\n", gradeIndex, gradeLowerBounds[gradeIndex]);
		if(measureValue >= gradeLowerBounds[gradeIndex]){
			measureGrade = gradeIndex;
			//break;
		}
	}

//	for(gradeIndex = 0; gradeIndex <=IND_VERY_POOR; gradeIndex++){
//		fprintf(bm->logFile, "gradeLowerBounds[gradeIndex = %d] = %e\n", gradeIndex, gradeLowerBounds[gradeIndex]);
//	}
	///fprintf(bm->logFile, "\n\nmeasure name = %s, baseline = %e, classification = %d, measureValue = %e, measureGrade = %d\n", bm->reportCard->measures[measureIndex].measureName, baseline,classification,  measureValue, measureGrade);

	if( measureGrade == -1){
		for(gradeIndex = 0; gradeIndex <=IND_VERY_POOR; gradeIndex++){
			printf("gradeLowerBounds[gradeIndex = %d] = %e\n", gradeIndex, gradeLowerBounds[gradeIndex]);
		}
		quit("matching grade not found for measure %s in box %d, baseline= %e, measureValue= %e\n", bm->reportCard->measures[measureIndex].measureName, boxIndex, baseline, measureValue);
	}

	fprintf(bm->logFile, "measureIndex = %d,boxIndex= %d, baseline= %e, classification= %d, measureValue= %e\n", measureIndex, boxIndex, baseline, classification, measureValue);

	/* Step 3 Calculate difference between area for this year and lower threshold for the area condition grade this year falls in */
	areaDiff = measureValue - gradeLowerBounds[measureGrade];

	fprintf(bm->logFile, "measureGrade = %d, areaDiff = %e\n", measureGrade, areaDiff);

	/* Step 4: Define range for "satisfactory" area condition for meadow of interest*/
	if(measureGrade == 0){
		/* If the measure grade is VG then we neen an upper bound */
		areaRange = (baseline * 2.0) - gradeLowerBounds[measureGrade];
	}else{
		areaRange = gradeLowerBounds[measureGrade - 1] - gradeLowerBounds[measureGrade];
	}

	fprintf(bm->logFile, "areaRange = %e\n", areaRange);

	/* Step5: Calculate the proportion of the "satisfactory" category that this years value is taking up */
	areaProp = areaDiff/areaRange;

	fprintf(bm->logFile, "areaProp = %e\n", areaProp);

	fprintf(bm->logFile, "bm->reportCard->measures[measureIndex].scoreLowerBound[measureGrade] = %e\n",  bm->reportCard->measures[measureIndex].scoreLowerBound[measureGrade]);

	fprintf(bm->logFile, "bm->reportCard->measures[measureIndex].scoreRange[measureGrade] = %e\n",  bm->reportCard->measures[measureIndex].scoreRange[measureGrade]);

	/* Step 6: determine the final score */

	score = bm->reportCard->measures[measureIndex].scoreLowerBound[measureGrade] + areaProp * bm->reportCard->measures[measureIndex].scoreRange[measureGrade];

	if(score > 1.0){
		score = 1.0;
	}

	if(score <  0.0){
		score = 0.0;
	}

//	if(score > 1.0){
//		printf("measureIndex = %d,boxIndex= %d, baseline= %e, classification= %d, measureValue= %e\n", measureIndex, boxIndex, baseline, classification, measureValue);
//		quit("");
//	}

	//fprintf(bm->logFile, "score = %e, areaDiff = %e, areaRange = %e, areaProp= %e\n", score, areaDiff, areaRange, areaProp);
	return score;
}

static double Calculate_Seagrass_Region_Indicies(MSEBoxModel *bm, int measureIndex, int regionIndex){
	int ij, count = 0;
	double sum = 0;

	for(ij = 0; ij < bm->nbox; ij++){
		if(bm->reportCard->measures[measureIndex].boxClassifications[ij] > -1 && bm->reportCard->regions[regionIndex].boxContributions[ij] > 0){
			count = count + 1;
			sum = sum + bm->reportCard->measures[measureIndex].boxIndices[ij];
		}
	}

	if(count > 0)
		return sum/count;

	return 0;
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

				if(bm->reportCard->includeBox[ij] == 1){
					switch(bm->reportCard->measures[index].guidelineType){

					case NORMAL_GUIDELINES:	/* Intentional follow through */
					case SEASONAL_GUIDELINES:
						bm->reportCard->measures[index].boxIndices[ij] = Calculate_Indices(bm,
													bm->reportCard->measures[index].boxGuidelines[ij],
													bm->reportCard->measures[index].yearlyBoxAverage[ij]);
						break;

					case NON_EVEN_GUIDELINES:
						bm->reportCard->measures[index].boxIndices[ij] = Calculate_MinMax_Indices(bm,
													bm->reportCard->measures[index].boxGuidelines[ij],
													bm->reportCard->measures[index].boxMinDistance[ij],
													bm->reportCard->measures[index].boxMaxDistance[ij],
													bm->reportCard->measures[index].yearlyBoxAverage[ij]);
						break;
					case NON_EVEN_GUIDELINES_REVERSED:

						bm->reportCard->measures[index].boxIndices[ij] = Calculate_MinMaxReverse_Indices(bm,
													bm->reportCard->measures[index].boxGuidelines[ij],
													bm->reportCard->measures[index].boxMinDistance[ij],
													bm->reportCard->measures[index].boxMaxDistance[ij],
													bm->reportCard->measures[index].yearlyBoxAverage[ij]);
						break;

					case SEAGRASS_GUIDELINES:	/* Intentional follow through */
					case SEAGRASS_COMP_GUIDELINES:

						if (bm->reportCard->measures[index].boxClassifications[ij] > -1){
							bm->reportCard->measures[index].boxIndices[ij] = Calculate_Seagrass_Indicies(bm,
									index, ij,
									bm->reportCard->measures[index].boxBaselines[ij],
									bm->reportCard->measures[index].boxClassifications[ij],
									bm->reportCard->measures[index].yearlyBoxAverage[ij]);
						}else{
							bm->reportCard->measures[index].boxIndices[ij] =0.0;
						}


						break;
					}

				}else{
					bm->reportCard->measures[index].boxIndices[ij]  = 0;
				}

//				if(ij == 6){
//					fprintf(bm->logFile, "bm->reportCard->measures[index].boxIndices[ij]= %e\n", bm->reportCard->measures[index].boxIndices[ij]);
//					fprintf(bm->logFile, "bm->reportCard->measures[index].boxGuidelines[ij] = %e\n", bm->reportCard->measures[index].boxGuidelines[ij]);
//					fprintf(bm->logFile, "bm->reportCard->measures[index].yearlyBoxAverage[ij] = %e\n",bm->reportCard->measures[index].yearlyBoxAverage[ij]);
//
//				}

			}
		}

		/* Do the region values next */
		for (ij = 0; ij < bm->reportCard->numRegions; ij++) {
			switch(bm->reportCard->measures[index].guidelineType){

				case NORMAL_GUIDELINES:	/* Intentional follow through */
				case SEASONAL_GUIDELINES:
					bm->reportCard->measures[index].regionIndices[ij] = Calculate_Indices(bm,
							bm->reportCard->measures[index].regionGuidelines[ij],
							bm->reportCard->measures[index].yearlyRegionAverage[ij]);
					break;
				case NON_EVEN_GUIDELINES:
					bm->reportCard->measures[index].regionIndices[ij] = Calculate_MinMax_Indices(bm,
							bm->reportCard->measures[index].regionGuidelines[ij],
							bm->reportCard->measures[index].regionMinDistance[ij],
							bm->reportCard->measures[index].regionMaxDistance[ij],
							bm->reportCard->measures[index].yearlyRegionAverage[ij]);
					break;
				case NON_EVEN_GUIDELINES_REVERSED:
					bm->reportCard->measures[index].regionIndices[ij] = Calculate_MinMaxReverse_Indices(bm,
							bm->reportCard->measures[index].regionGuidelines[ij],
							bm->reportCard->measures[index].regionMinDistance[ij],
							bm->reportCard->measures[index].regionMaxDistance[ij],
							bm->reportCard->measures[index].yearlyRegionAverage[ij]);
					break;
				case SEAGRASS_GUIDELINES:		/* Intentional follow through */
				case SEAGRASS_COMP_GUIDELINES:

					bm->reportCard->measures[index].regionIndices[ij] = Calculate_Seagrass_Region_Indicies(bm, index, ij);
					break;
			}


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

						//fprintf(bm->logFile, "bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].regionIndices[ij] = %e\n", bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].regionIndices[ij]);

						value = bm->reportCard->measures[bm->reportCard->subIndicators[index].measureIndicies[m]].regionIndices[ij];
						if(value < measureMin)
							measureMin = value;
					}

					bm->reportCard->subIndicators[index].regionIndices[ij] = measureMin;

					//fprintf(bm->logFile, "bm->reportCard->subIndicators[index = %d].regionIndices[ij = %d] = %e\n", index, ij, bm->reportCard->subIndicators[index].regionIndices[ij]);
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

			switch(bm->reportCard->indicators[index].aggregationType){
				case AGGREGATION_MIN:

					measureMin = 1000;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->subIndicators[bm->reportCard->indicators[index].subIndicatorIndicies[m]].boxIndices[ij];
						if(value < measureMin)
							measureMin = value;
					}

					bm->reportCard->indicators[index].boxIndices[ij] = measureMin;
					break;

				case AGGREGATION_MAX:

					measureMax = 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->subIndicators[bm->reportCard->indicators[index].subIndicatorIndicies[m]].boxIndices[ij];
						if(value > measureMax)
							measureMax = value;
					}

					bm->reportCard->indicators[index].boxIndices[ij] = measureMax;
					break;


				case AGGREGATION_AVERAGE:

					sum= 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						sum = sum + bm->reportCard->subIndicators[bm->reportCard->indicators[index].subIndicatorIndicies[m]].boxIndices[ij];
					}
					bm->reportCard->indicators[index].boxIndices[ij] = sum/bm->reportCard->indicators[index].numSubIndicators;
					break;
			}
		}

		wohSum = 0;

		/* Do the region values next */
		for (ij = 0; ij < bm->reportCard->numRegions; ij++) {

			switch(bm->reportCard->indicators[index].aggregationType){
				case AGGREGATION_MIN:


					//fprintf(bm->logFile, "bm->reportCard->indicators[index = %d].numSubIndicators = %d\n", index, bm->reportCard->indicators[index].numSubIndicators);
					measureMin = 1000;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->subIndicators[bm->reportCard->indicators[index].subIndicatorIndicies[m]].regionIndices[ij];


						if(value < measureMin)
							measureMin = value;


						//fprintf(bm->logFile, "value = %e, index = %d,  measureMin= %e\n", value, bm->reportCard->indicators[index].subIndicatorIndicies[m], measureMin);
					}

					bm->reportCard->indicators[index].regionIndices[ij] = measureMin;
					break;

				case AGGREGATION_MAX:

					measureMax = 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						value = bm->reportCard->subIndicators[bm->reportCard->indicators[index].subIndicatorIndicies[m]].regionIndices[ij];
						if(value > measureMax)
							measureMax = value;
					}

					bm->reportCard->indicators[index].regionIndices[ij] = measureMax;
					break;


				case AGGREGATION_AVERAGE:

					sum= 0;
					for(m = 0; m < bm->reportCard->indicators[index].numSubIndicators; m++){
						sum = sum + bm->reportCard->subIndicators[bm->reportCard->indicators[index].subIndicatorIndicies[m]].regionIndices[ij];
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
 * Samples are taken every 0.5m. This is fixed for now to match the GHHP report card calculations.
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

	/*if(boxIndex == 24)
		fprintf(bm->logFile ,"botZ = %e\n", botZ);*/

	sum = 0;
	sampleCount = 0;

	z = 0;
	while (z < botZ){
		/*if(boxIndex == 24)
			fprintf(bm->logFile, "mesaure Name %s, box %d, sampleCount = %d, layerIndex = %d, z = %f\n",
				bm->reportCard->measures[measureIndex].measureName, boxIndex, sampleCount, layerIndex, z);*/

		if (z > layerSum){
			layerIndex = layerIndex - 1;
			layerSum = layerSum + bm->boxes[boxIndex].dz[layerIndex];
		}

		sampleCount++;
		for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[measureIndex].numTracers; tracerIndex++){
			sum = sum + bm->wctr[boxIndex][layerIndex][bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]];
			/*if(boxIndex == 24)
				fprintf(bm->logFile, "Tracer value = %e, tracer Index = %d, sum = %e\n", bm->wctr[boxIndex][layerIndex][bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex]],
						bm->reportCard->measures[measureIndex].tracerIndicies[tracerIndex], sum);*/
		}
		z = z + 0.5;
	}

	sum = sum / sampleCount;

	/*if(boxIndex == 24)
		fprintf(bm->logFile, "final value = %e\n",sum);*/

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
					if(sum > bm->min_pool){
						//fprintf(bm->logFile, "bm->boxes[ij = %d].reef = %e, sum = %e\n", ij,  bm->boxes[ij].reef, sum);

						bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = bm->boxes[ij].reef/sum;
						bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = sum;

					}
					break;

				case SAMPLE_EPI_FIRST:

					sum = 0;
					for(tracerIndex = 0; tracerIndex < 3; tracerIndex++){
						sum = bm->epi[ij][bm->reportCard->measures[measureIndex].tracerIndicies[0]];
					}

					if(sum > bm->min_pool){
						///fprintf(bm->logFile, "bm->boxes[ij = %d].reef = %e, sum = %e\n", ij,  bm->boxes[ij].reef, sum);

						bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = bm->boxes[ij].reef/sum;
						bm->reportCard->measures[measureIndex].boxSamples[bm->reportCard->numSamples][ij] = sum;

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

	//fprintf(bm->logFile, "bm->reportCard->nextSampleTime = %e, bm->t = %e\n", bm->reportCard->nextSampleTime, bm->t);
	if(bm->t >= bm->reportCard->nextSampleTime){

		for(index = 0; index < bm->reportCard->numMeasures; index++){
			Sample_Measure(bm, index);
		}
		bm->reportCard->numSamples = bm->reportCard->numSamples + 1;

		bm->reportCard->nextSampleTime = bm->reportCard->nextSampleTime + bm->reportCard->samplingFrequency;
	}

	if(bm->t >= bm->reportCard->nextBaselineSampleTime && bm->t < bm->reportCard->burnInPeriod){
		Report_Card_Baseline_Sample(bm);
	}

	if(bm->t >= bm->reportCard->burnInPeriod && bm->reportCard->burnInComplete == FALSE){
		Report_Card_Calculate_Baseline(bm);
		bm->reportCard->burnInComplete = TRUE;

	}
}

