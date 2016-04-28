/*
 * atReportCard.c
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

void Map_Report_Card_Tracers(MSEBoxModel *bm);
void Map_Report_Card_Measures(MSEBoxModel *bm);
void Map_Report_Card_Sub_Indicators(MSEBoxModel *bm);

void Calculate_Box_Guildlines(MSEBoxModel *bm);

/**
 * Initialise the report card data structures.
 *
 */
void Report_Card_Init(MSEBoxModel *bm, char *fileName) {

	int index, maxNumYearlySamples;
	char netcdfFileName[2000];


	bm->reportCard = (ReportCard *)malloc(sizeof(ReportCard));

	bm->reportCard->yearlyOutput = FALSE;

	if(Read_Report_Card_XML(bm, bm->reportprmIfname) == FALSE){
		quit("setupMSEBoxModel: Failed to load the model report card parameter file %s\n", bm->reportprmIfname);
	}


	if(bm->reportCard->yearlyOutput == TRUE){
		maxNumYearlySamples = ceil(365/(bm->reportCard->samplingFrequency/86400));
	}else{
		maxNumYearlySamples = ceil(31/(bm->reportCard->samplingFrequency/86400));
	}
	//


	for(index = 0; index < bm->reportCard->numMeasures; index++){
		bm->reportCard->measures[index].boxSamples = Util_Alloc_Init_2D_Double(bm->nbox, maxNumYearlySamples, 0.0);
		bm->reportCard->measures[index].yearlyBoxAverage = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->measures[index].boxIndices = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->measures[index].boxGuidelines =  Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->measures[index].regionIndices = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);
		bm->reportCard->measures[index].yearlyRegionAverage = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);
	}

	for(index = 0; index < bm->reportCard->numSubIndicators; index++){
		bm->reportCard->subIndicators[index].boxIndices = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->subIndicators[index].regionIndices = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);
	}


	for(index = 0; index < bm->reportCard->numIndicators; index++){
		bm->reportCard->indicators[index].boxIndices = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->indicators[index].regionIndices = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);
	}


	/* Map the report card measure to atlantis tracers */
	Map_Report_Card_Tracers(bm);

	/* Map the sub-indicators to measures */
	Map_Report_Card_Measures(bm);

	/* Map the indicators to sub-indicators */
	Map_Report_Card_Sub_Indicators(bm);

	/* Calculate the guidline values to use for each box */
	Calculate_Box_Guildlines(bm);

	bm->reportCard->nextSampleTime = 0;
	bm->reportCard->numSamples = 0;
	bm->reportCard->burnInComplete = FALSE;
	bm->reportCard->nextBaselineSampleTime = 0;

	Init_Write_Report_Card(bm);

	strcpy(netcdfFileName, bm->ncOSumfname);
	netcdfFileName[strlen(netcdfFileName) - 6] = '\0';

	sprintf(bm->reportCard->boxReportCardCDFFileName, "%sReportCardBox.nc", netcdfFileName);
	bm->reportCard->boxReportCardCDFFile = Create_Box_Report_Card_DataFile(bm->destFolder, bm->reportCard->boxReportCardCDFFileName, bm);


	sprintf(bm->reportCard->regionReportCardCDFFileName, "%sReportCardRegion.nc", netcdfFileName);
	bm->reportCard->regionReportCardCDFFile = Create_Region_Report_Card_DataFile(bm->destFolder, bm->reportCard->regionReportCardCDFFileName, bm);

}

/**
 * Free up allocated memory. This is called upon model shutdown. *
 *
 */

void Report_Card_Free(MSEBoxModel *bm) {

	int index;

	ncclose(bm->reportCard->boxReportCardCDFFile);
	ncclose(bm->reportCard->regionReportCardCDFFile);

	Close_Report_Card_Files(bm);


	/* free up the measures */
	for(index = 0; index < bm->reportCard->numMeasures; index++){
		c_free2d(bm->reportCard->measures[index].tracerNames);
		free(bm->reportCard->measures[index].tracerIndicies);

		free(bm->reportCard->measures[index].regionGuidelines);


		switch(bm->reportCard->measures[index].guidelineType){

			case NORMAL_GUIDELINES:
				/* Do nothing - no special memory allocated */
				break;

			case SEASONAL_GUIDELINES:
				free(bm->reportCard->measures[index].regionGuidelines_Season1);
				free(bm->reportCard->measures[index].regionGuidelines_Season2);
				break;
			case NON_EVEN_GUIDELINES:	/* Intentional follow though */
			case NON_EVEN_GUIDELINES_REVERSED:
				free(bm->reportCard->measures[index].regionMinDistance);
				free(bm->reportCard->measures[index].regionMaxDistance);

				free(bm->reportCard->measures[index].boxMinDistance);
				free(bm->reportCard->measures[index].boxMaxDistance);
				break;

			case SEAGRASS_COMP_GUIDELINES:

				c_free2d(bm->reportCard->measures[index].species1Names);
				c_free2d(bm->reportCard->measures[index].species2Names);

				i_free2d(bm->reportCard->measures[index].speciesTracers);
				free3d(bm->reportCard->measures[index].baselineSpeciesCompSamples);

				/* Intentional follow-through */
			case SEAGRASS_GUIDELINES:

				free(bm->reportCard->measures[index].boxBaselines);
				free(bm->reportCard->measures[index].boxClassifications);



				free2d(bm->reportCard->measures[index].baselineSamples);

				free(bm->reportCard->measures[index].cvClassifications);
				free2d(bm->reportCard->measures[index].classificationRanges);

				break;
		}


		free(bm->reportCard->measures[index].boxGuidelines);

		free2d(bm->reportCard->measures[index].boxSamples);
		free(bm->reportCard->measures[index].yearlyBoxAverage);
		free(bm->reportCard->measures[index].yearlyRegionAverage);

		free(bm->reportCard->measures[index].boxIndices);
		free(bm->reportCard->measures[index].regionIndices);



	}


	/* free up the sub-indicators */
	for(index = 0; index < bm->reportCard->numSubIndicators; index++){
		c_free2d(bm->reportCard->subIndicators[index].measureNames);
		free(bm->reportCard->subIndicators[index].measureIndicies);
		free(bm->reportCard->subIndicators[index].boxIndices);
		free(bm->reportCard->subIndicators[index].regionIndices);
	}

	/* free up the indicators */
	for(index = 0; index < bm->reportCard->numIndicators; index++){
		c_free2d(bm->reportCard->indicators[index].subIndicatorNames);
		free(bm->reportCard->indicators[index].subIndicatorIndicies);
		free(bm->reportCard->indicators[index].boxIndices);
		free(bm->reportCard->indicators[index].regionIndices);
	}

	for(index = 0; index < bm->reportCard->numRegions ; index ++){

		free1d(bm->reportCard->regions[index].boxContributions);
	}

	free2d(bm->reportCard->regionBoxContributions);
	free(bm->reportCard->includeBox);
	free(bm->reportCard->regions);
	free(bm->reportCard->measures);
	free(bm->reportCard->subIndicators);
	free(bm->reportCard->indicators);
	free(bm->reportCard);
}

/**
 * Map the report card measures to Atlantis tracers.
 *
 *
 *
 */
void Map_Report_Card_Tracers(MSEBoxModel *bm){
	int index, tracerIndex, t;

	for(index = 0; index < bm->reportCard->numMeasures; index++){
		for( t = 0; t < bm->reportCard->measures[index].numTracers; t++){

			if( bm->reportCard->measures[index].samplingLocation == SAMPLE_EPI || bm->reportCard->measures[index].samplingLocation == SAMPLE_EPI_FIRST){

				tracerIndex = Util_Get_EPI_Index(bm, bm->einfo, bm->nepi, bm->reportCard->measures[index].tracerNames[t]);

				if(tracerIndex == -1){
					fprintf(stderr, "ERROR: Map_Report_Card_Tracers Tracer %s not found. \nThis tracer has been mapped to the Report Card measure %s.",
							bm->reportCard->measures[index].tracerNames[t], bm->reportCard->measures[index].measureName);
					quit("");

				}


			}else{
				tracerIndex = Util_Get_Tracer_ID(bm, bm->reportCard->measures[index].tracerNames[t]);

				if(tracerIndex == -1){
					fprintf(stderr, "ERROR: Map_Report_Card_Tracers Tracer %s not found. \nThis tracer has been mapped to the Report Card measure %s.",
							bm->reportCard->measures[index].tracerNames[t], bm->reportCard->measures[index].measureName);
					quit("");

				}

			}
			fprintf(bm->logFile, "Map_Report_Card_Tracers Tracer %s found, index %d\n",
									bm->reportCard->measures[index].tracerNames[t], tracerIndex);

			bm->reportCard->measures[index].tracerIndicies[t] = tracerIndex;
		}

		if(bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){
			for( t = 0; t < bm->reportCard->measures[index].numSpecies1; t++){

				tracerIndex = Util_Get_EPI_Index(bm, bm->einfo, bm->nepi, bm->reportCard->measures[index].species1Names[t]);

				if(tracerIndex == -1){
					fprintf(stderr, "ERROR: Map_Report_Card_Tracers Tracer %s not found. \nThis tracer has been mapped to the Report Card measure %s.",
							bm->reportCard->measures[index].species1Names[t], bm->reportCard->measures[index].measureName);
					quit("");

				}
				bm->reportCard->measures[index].speciesTracers[0][t] = tracerIndex;
			}

			/* now do the second list of tracers */
			for( t = 0; t < bm->reportCard->measures[index].numSpecies2; t++){

				tracerIndex = Util_Get_EPI_Index(bm, bm->einfo, bm->nepi, bm->reportCard->measures[index].species2Names[t]);
				if(tracerIndex == -1){
					fprintf(stderr, "ERROR: Map_Report_Card_Tracers Tracer %s not found. \nThis tracer has been mapped to the Report Card measure %s.",
							bm->reportCard->measures[index].species2Names[t], bm->reportCard->measures[index].measureName);
					quit("");

				}
				bm->reportCard->measures[index].speciesTracers[1][t] = tracerIndex;
			}

		}
	}
}

/**
 * Map the report card sub-indicators to measures.
 *
 *
 *
 */
void Map_Report_Card_Measures(MSEBoxModel *bm){
	int index, t, i, measureIndex;

	for(index = 0; index < bm->reportCard->numSubIndicators; index++){
		for( t = 0; t < bm->reportCard->subIndicators[index].numMeasures; t++){

			measureIndex = -1;

			for(i = 0; i < bm->reportCard->numMeasures; i++){
				if(strcmp(bm->reportCard->subIndicators[index].measureNames[t], bm->reportCard->measures[i].measureName) == 0){
					measureIndex = i;
					break;
				}
			}

			if(measureIndex == -1){
				fprintf(stderr, "ERROR: Map_Report_Card_Measures Measure %s not found. \nThis measure has been mapped to the Report Card sub-indicator %s.",
						bm->reportCard->subIndicators[index].measureNames[t], bm->reportCard->subIndicators[index].name);
				quit("");

			}
			bm->reportCard->subIndicators[index].measureIndicies[t] = measureIndex;
		}
	}
}
/**
 * Map the report card indicators to sub-indicators.
 *
 *
 *
 */
void Map_Report_Card_Sub_Indicators(MSEBoxModel *bm){
	int index, t, i, measureIndex;

	for(index = 0; index < bm->reportCard->numIndicators; index++){
		for( t = 0; t < bm->reportCard->indicators[index].numSubIndicators; t++){

			measureIndex = -1;

			printf("bm->reportCard->indicators[index].subIndicatorNames[t = %d] = %s\n", t, bm->reportCard->indicators[index].subIndicatorNames[t]);


			for(i = 0; i < bm->reportCard->numSubIndicators; i++){
				if(strcmp(bm->reportCard->indicators[index].subIndicatorNames[t], bm->reportCard->subIndicators[i].name) == 0){
					measureIndex = i;
					break;
				}
			}

			if(measureIndex == -1){
				fprintf(stderr, "ERROR: Map_Report_Card_Sub_Indicators Measure %d, '%s' not found. \nThis measure has been mapped to the Report Card sub-indicator %s.",
						t, bm->reportCard->indicators[index].subIndicatorNames[t], bm->reportCard->indicators[index].name);
				quit("");

			}
			bm->reportCard->indicators[index].subIndicatorIndicies[t] = measureIndex;
		}
	}
}




/**
 *
 * Calculate the guideline values for each measure in each box.
 *
 * The regionBoxContributions values (proportion of each region in each box) and the region guidelines are
 * used.
 */
void Calculate_Box_Guildlines(MSEBoxModel *bm){
	int ij, index, region;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		for (ij = 0; ij < bm->nbox; ij++) {

			bm->reportCard->includeBox[ij] = 0;
			if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

				bm->reportCard->measures[index].boxGuidelines[ij] = 0;
				for(region = 0; region < bm->reportCard->numRegions; region++){

					bm->reportCard->measures[index].boxGuidelines[ij] +=
							(bm->reportCard->regionBoxContributions[ij][region] * bm->reportCard->measures[index].regionGuidelines[region]);

					if(bm->reportCard->regionBoxContributions[ij][region] > 0)
						bm->reportCard->includeBox[ij] = 1;
					//fprintf(bm->logFile, "bm->reportCard->measures[index].boxGuidelines[ij = %d] = %e\n", ij, bm->reportCard->measures[index].boxGuidelines[ij]);

					if(bm->reportCard->measures[index].guidelineType == NON_EVEN_GUIDELINES || bm->reportCard->measures[index].guidelineType == NON_EVEN_GUIDELINES_REVERSED){

						bm->reportCard->measures[index].boxMinDistance[ij] +=
								(bm->reportCard->regionBoxContributions[ij][region] * bm->reportCard->measures[index].regionMinDistance[region]);

						bm->reportCard->measures[index].boxMaxDistance[ij] +=
								(bm->reportCard->regionBoxContributions[ij][region] * bm->reportCard->measures[index].regionMaxDistance[region]);
					}
				}

			}
		}
	}
}


/**
 *
 * Calculate the guideline values for each measure in each box.
 *
 * The regionBoxContributions values (proportion of each region in each box) and the region guidelines are
 * used.
 */
void Set_Region_Guildlines(MSEBoxModel *bm){
	int ij, index, region;


	for(index = 0; index < bm->reportCard->numMeasures; index++){

		if(bm->reportCard->measures[index].guidelineType == SEASONAL_GUIDELINES){

			for(region = 0; region < bm->reportCard->numRegions; region++){

				if (bm->DayInYear > 153 && bm->DayInYear < 306){
					bm->reportCard->measures[index].regionGuidelines[region] = bm->reportCard->measures[index].regionGuidelines_Season1[region];

				}else{
					bm->reportCard->measures[index].regionGuidelines[region] = bm->reportCard->measures[index].regionGuidelines_Season2[region];
				}

				//fprintf(bm->logFile, "bm->reportCard->measures[index].regionGuidelines[region = %d] = %e\n", region, bm->reportCard->measures[index].regionGuidelines[region]);
			}

			for (ij = 0; ij < bm->nbox; ij++) {

				if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

					bm->reportCard->measures[index].boxGuidelines[ij] = 0;
					for(region = 0; region < bm->reportCard->numRegions; region++){

						bm->reportCard->measures[index].boxGuidelines[ij] +=
								(bm->reportCard->regionBoxContributions[ij][region] * bm->reportCard->measures[index].regionGuidelines[region]);

						//fprintf(bm->logFile, "bm->reportCard->measures[index].boxGuidelines[ij = %d] = %e\n", ij, bm->reportCard->measures[index].boxGuidelines[ij]);

					}
				}
			}
		}
	}
}

