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

void Map_Report_Card_Tracers(MSEBoxModel *bm);
void Calculate_Box_Guildlines(MSEBoxModel *bm);

/**
 * Initialise the report card data structures.
 *
 */
void Report_Card_Init(MSEBoxModel *bm, char *fileName) {

	int index, maxNumYearlySamples;




	bm->reportCard = (ReportCard *)malloc(sizeof(ReportCard));

	if(Read_Report_Card_XML(bm, bm->reportprmIfname) == FALSE){
		quit("setupMSEBoxModel: Failed to load the model report card parameter file %s\n", bm->reportprmIfname);
	}


	//maxNumYearlySamples = ceil(365/(bm->reportCard->samplingFrequency/86400));
	maxNumYearlySamples = ceil(30/(bm->reportCard->samplingFrequency/86400));


	for(index = 0; index < bm->reportCard->numMeasures; index++){
		bm->reportCard->measures[index].boxSamples = Util_Alloc_Init_2D_Double(bm->nbox, maxNumYearlySamples, 0.0);
		bm->reportCard->measures[index].yearlyBoxAverage= Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->measures[index].boxIndices = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		bm->reportCard->measures[index].boxGuidelines =  Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
	}

	Map_Report_Card_Tracers(bm);
	Calculate_Box_Guildlines(bm);

	bm->reportCard->nextSampleTime = 0;
	bm->reportCard->numSamples = 0;

	Init_Write_Report_Card(bm);
}


void Report_Card_Free(MSEBoxModel *bm) {

	int index;

	/* free up the measures */
	for(index = 0; index < bm->reportCard->numMeasures; index++){
		c_free2d(bm->reportCard->measures[index].tracerNames);
		free2d(bm->reportCard->measures[index].boxSamples);
		free(bm->reportCard->measures[index].regionGuidelines);
		free(bm->reportCard->measures[index].boxGuidelines);
		free(bm->reportCard->measures[index].tracerIndicies);
		free(bm->reportCard->measures[index].boxIndices);
	}

	for(index = 0; index < bm->reportCard->numRegions ; index ++){

		free1d(bm->reportCard->regions[index].boxContributions);
	}

	free2d(bm->reportCard->regionBoxContributions);

	free(bm->reportCard->regions);
	free(bm->reportCard->measures);
	free(bm->reportCard);
}


void Map_Report_Card_Tracers(MSEBoxModel *bm){
	int index, tracerIndex, t;

	for(index = 0; index < bm->reportCard->numMeasures; index++){
		for( t = 0; t < bm->reportCard->measures[index].numTracers; t++){

			tracerIndex = Util_Get_Tracer_ID(bm, bm->reportCard->measures[index].tracerNames[t]);

			if(tracerIndex == -1){
				fprintf(stderr, "ERROR: Map_Report_Card_Tracers Tracer %s not found. \nThis tracer has been mapped to the Report Card measure %s.",
						bm->reportCard->measures[index].tracerNames[t], bm->reportCard->measures[index].measureName);
				quit("");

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
void Calculate_Box_Guildlines(MSEBoxModel *bm){
	int ij, index, region;

	for(index = 0; index < bm->reportCard->numMeasures; index++){


		for (ij = 0; ij < bm->nbox; ij++) {

			if (bm->boxes[ij].type != LAND && bm->boxes[ij].type != BOUNDARY) {

				bm->reportCard->measures[index].boxGuidelines[ij] = 0;
				for(region = 0; region < bm->reportCard->numRegions; region++){

					bm->reportCard->measures[index].boxGuidelines[ij] +=
							(bm->reportCard->regionBoxContributions[ij][region] * bm->reportCard->measures[index].regionGuidelines[region]);

					fprintf(bm->logFile, "bm->reportCard->measures[index].boxGuidelines[ij = %d] = %e\n", ij, bm->reportCard->measures[index].boxGuidelines[ij]);

				}
			}
		}
	}
	//abort();
}
