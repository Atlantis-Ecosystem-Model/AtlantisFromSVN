/*
 * atReportCardIO.c
 *
 *  Created on: 24/02/2016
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



static FILE *reportCardfp;
static FILE *boxGuidelinesfp;


static FILE *measuresfp;
static FILE *yearlyMeasuresfp;
static FILE *regionMeasurefp;



static FILE *wholeOHMeasuresfp;
static FILE *wholeOHSubIndicatorsfp;
static FILE *wholeOHIndicatorsfp;



static int Read_Report_Card_Parameters(MSEBoxModel *bm, char *fileName);


/**
 * Read in the report card parameters.
 *
 *
 */
int Read_Report_Card_XML(MSEBoxModel *bm, char *fileName) {

	char reportCardFile[120];
	char *convertedXMLFileName = (char *)malloc(sizeof(char) * strlen(fileName) + 1);

	strcpy(reportCardFile, bm->reportprmIfname);

	/* Check to see if we are reading in an XML file or a prm file */
	if (strstr(reportCardFile, ".xml") == NULL) {
		/* Build the converted filename */
		sprintf(convertedXMLFileName, "%s", reportCardFile);
		*(strstr(convertedXMLFileName, ".prm")) = '\0';
		strcat(convertedXMLFileName, ".xml");

		printf("convertedXMLFileName = %s\n", convertedXMLFileName);

		/* Convert the input file to XML */
		Convert_ReportCard_To_XML(bm, reportCardFile, convertedXMLFileName);
	} else {
		sprintf(convertedXMLFileName, "%s", reportCardFile);
	}

	Read_Report_Card_Parameters(bm, convertedXMLFileName);

	free(convertedXMLFileName);
	return TRUE;
}

/**
 *
 * Read the information about the report card regions including names and the mappings from boxes to regions etc.
 *
 *
 */
static int Read_Region_Info(MSEBoxModel *bm, xmlNodePtr groupingNode, char *fileName){
	char **values;
	double *doubleValues;
	int index, box;
	char errorString[STRLEN];
	char paramString[STRLEN];

	xmlNodePtr childGroupingNode;

	/* Read in the names */
	if(Util_XML_Read_Array_String(ATLANTIS_ATTRIBUTE, fileName, "region_names", groupingNode, "region_names", &values, bm->reportCard->numRegions) == FALSE){
		quit("Error: Unable to read parameter 'region_names' from input file %s\n", fileName);
	}

	for(index = 0; index < bm->reportCard->numRegions ; index ++){
		strcpy(bm->reportCard->regions[index].regionName, values[index]);

		printf("name = %s, value = %s\n", values[index], bm->reportCard->regions[index].regionName);
	}
	c_free2d(values);


	childGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "BoxRegionContrib");
	if (childGroupingNode == NULL)
		quit("RegionBoxContrib attribute group not found in input file %s.\n", fileName);


	for(index = 0; index < bm->reportCard->numRegions ; index ++){

		bm->reportCard->regions[index].boxContributions = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
		sprintf(errorString, "%s/%s", "RegionBoxContrib", bm->reportCard->regions[index].regionName);

		if (Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, errorString, childGroupingNode, probability_check,
				bm->reportCard->regions[index].regionName, &doubleValues, bm->nbox) == FALSE) {
			quit("Error: Unable to read parameter BoxRegionContrib/%s from input file %s\n", bm->reportCard->regions[index].regionName, fileName);
		}

		for (box = 0; box < bm->nbox; box++) {
			bm->reportCard->regions[index].boxContributions[box] = doubleValues[box];
		}
		free(doubleValues);
	}

	childGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "RegionBoxContrib");
	if (childGroupingNode == NULL)
		quit("RegionBoxContrib attribute group not found in input file %s.\n", fileName);


	for (box = 0; box < bm->nbox; box++) {

		if (bm->boxes[box].type != LAND && bm->boxes[box].type != BOUNDARY) {

			sprintf(paramString, "box_%d", box);

			sprintf(errorString, "%s/%s", "RegionBoxContrib", paramString);


			if (Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, errorString, childGroupingNode, no_checking,
					paramString, &doubleValues, bm->reportCard->numRegions) == FALSE) {
				quit("Error: Unable to read parameter RegionBoxContrib/%s from input file %s\n", paramString, fileName);
			}

			for(index = 0; index < bm->reportCard->numRegions ; index ++){
				bm->reportCard->regionBoxContributions[box][index] = doubleValues[index];
			}
			free(doubleValues);
		}
	}


	return 0;
}


/**
 * Read in the information about the measures that make up the indicators.
 *
 *
 */

static int Read_Measure_Info(MSEBoxModel *bm, xmlNodePtr groupingNode, char *fileName){
	char **values;
	int index, tracerIndex, regionIndex, boxIndex, classIndex;
	char paramString[100];
	double *doubleValues;
	//int *intValues;

	xmlNodePtr subGroupingNode, measureGroupingNode;

	subGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Measurement Information");
	if (subGroupingNode == NULL)
		quit("'Measurement Information' attribute group not found in input file %s.\n", fileName);


	bm->reportCard->numMeasures = (double) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, subGroupingNode, integer_check, "num_measures");

	bm->reportCard->measures = (ReportMeasure *)malloc(sizeof(ReportMeasure) * bm->reportCard->numMeasures);


	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* Allocate memory now where possible */
		bm->reportCard->measures[index].regionGuidelines = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);


		sprintf(paramString, "measure.%d", index);
		measureGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, subGroupingNode, paramString);
		if (measureGroupingNode == NULL)
			quit("%s\\%s attribute group not found in input file %s.\n", "Measurement Information", paramString, fileName);

		sprintf(paramString, "measure.%d.name", index);
		Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, FALSE, measureGroupingNode, paramString, bm->reportCard->measures[index].measureName);

		sprintf(paramString, "measure.%d.num_tracers", index);
		bm->reportCard->measures[index].numTracers = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);

		/* read in the names of the tracers - allow for sum values */
		bm->reportCard->measures[index].tracerNames = (char **) c_alloc2d(100, bm->reportCard->measures[index].numTracers);
		bm->reportCard->measures[index].tracerIndicies = Util_Alloc_Init_1D_Int(bm->reportCard->measures[index].numTracers, 0.0);

		sprintf(paramString, "measure.%d.tracer_names", index);

		if(Util_XML_Read_Array_String(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, paramString, &values, bm->reportCard->measures[index].numTracers) == FALSE){
			quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
		}

		/* now copy the across */
		for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[index].numTracers  ; tracerIndex ++){
			strcpy(bm->reportCard->measures[index].tracerNames[tracerIndex], values[tracerIndex]);
		}

		c_free2d(values);

		/* Read in the sampling type - surface etc */
		sprintf(paramString, "measure.%d.sampling_type", index);
		bm->reportCard->measures[index].samplingLocation = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);


		sprintf(paramString, "measure.%d.guideline_type", index);
		bm->reportCard->measures[index].guidelineType = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);


		switch(bm->reportCard->measures[index].guidelineType){

		case SEASONAL_GUIDELINES:

			bm->reportCard->measures[index].regionGuidelines_Season1 = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);
			bm->reportCard->measures[index].regionGuidelines_Season2 = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);

			/* Read in the guideline values */
			sprintf(paramString, "measure.%d.region_guidelines_season1", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->numRegions) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(regionIndex = 0; regionIndex < bm->reportCard->numRegions  ; regionIndex ++){
				bm->reportCard->measures[index].regionGuidelines_Season1[regionIndex] = doubleValues[regionIndex];
			}
			free(doubleValues);

			/* Read in the guideline values */
			sprintf(paramString, "measure.%d.region_guidelines_season2", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->numRegions) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(regionIndex = 0; regionIndex < bm->reportCard->numRegions  ; regionIndex ++){
				bm->reportCard->measures[index].regionGuidelines_Season2[regionIndex] = doubleValues[regionIndex];
			}
			free(doubleValues);

			break;


		case NON_EVEN_GUIDELINES:	/* Intentional follow though */
		case NON_EVEN_GUIDELINES_REVERSED:

			bm->reportCard->measures[index].regionMinDistance = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);
			bm->reportCard->measures[index].regionMaxDistance = Util_Alloc_Init_1D_Double(bm->reportCard->numRegions, 0.0);

			bm->reportCard->measures[index].boxMinDistance = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
			bm->reportCard->measures[index].boxMaxDistance = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);

			/* Read in the guideline values */
			sprintf(paramString, "measure.%d.region_guidelines", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->numRegions) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(regionIndex = 0; regionIndex < bm->reportCard->numRegions  ; regionIndex ++){
				bm->reportCard->measures[index].regionGuidelines[regionIndex] = doubleValues[regionIndex];
			}
			free(doubleValues);

			/* Read in the min distance values */
			sprintf(paramString, "measure.%d.region_min_distance", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->numRegions) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(regionIndex = 0; regionIndex < bm->reportCard->numRegions  ; regionIndex ++){
				bm->reportCard->measures[index].regionMinDistance[regionIndex] = doubleValues[regionIndex];
			}
			free(doubleValues);

			/* Read in the min distance values */
			sprintf(paramString, "measure.%d.region_max_distance", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->numRegions) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(regionIndex = 0; regionIndex < bm->reportCard->numRegions  ; regionIndex ++){
				bm->reportCard->measures[index].regionMaxDistance[regionIndex] = doubleValues[regionIndex];
			}
			free(doubleValues);
			break;

		case SEAGRASS_GUIDELINES:		/* Intentional follow though */
		case SEAGRASS_COMP_GUIDELINES:

			bm->reportCard->measures[index].boxBaselines = Util_Alloc_Init_1D_Double(bm->nbox, 0.0);
			bm->reportCard->measures[index].boxClassifications = Util_Alloc_Init_1D_Int(bm->nbox, 0);


			bm->reportCard->measures[index].numBaselineSamples = round(bm->reportCard->burnInPeriod/bm->reportCard->baselineSampleFreq);
			bm->reportCard->measures[index].baselineSamples = Util_Alloc_Init_2D_Double(bm->nbox, bm->reportCard->measures[index].numBaselineSamples, 0.0);
			bm->reportCard->measures[index].baselineSampleIndex = 0;

			sprintf(paramString, "measure.%d.num_classifications", index);
			bm->reportCard->measures[index].num_classifications = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);

			if(bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){
				bm->reportCard->measures[index].numCVClassifications = (bm->reportCard->measures[index].num_classifications/2) - 1;
			}else{
				bm->reportCard->measures[index].numCVClassifications = bm->reportCard->measures[index].num_classifications  - 1;
			}
			bm->reportCard->measures[index].cvClassifications = Util_Alloc_Init_1D_Double(bm->reportCard->measures[index].numCVClassifications, 0.0);

			sprintf(paramString, "measure.%d.cv_classifications", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->measures[index].numCVClassifications) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(boxIndex = 0; boxIndex < bm->reportCard->measures[index].numCVClassifications ; boxIndex ++){
				bm->reportCard->measures[index].cvClassifications[boxIndex] = doubleValues[boxIndex];
			}
			free(doubleValues);


			bm->reportCard->measures[index].classificationRanges = Util_Alloc_Init_2D_Double(5, bm->reportCard->measures[index].num_classifications, 0.0);


			for(classIndex = 0; classIndex < bm->reportCard->measures[index].num_classifications; classIndex++){
				/* Read in the min distance values */
				sprintf(paramString, "measure.%d.classification%d_range", index, classIndex);
				if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, 5) == FALSE){
					quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
				}
				/* now copy the across */
				for(boxIndex = 0; boxIndex < 5 ; boxIndex ++){
					bm->reportCard->measures[index].classificationRanges[classIndex][boxIndex] = doubleValues[boxIndex];
				}
				free(doubleValues);
			}


			/* Read in the score range */
			sprintf(paramString, "measure.%d.score_range", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, 5) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(boxIndex = 0; boxIndex < 5; boxIndex ++){
				bm->reportCard->measures[index].scoreRange[boxIndex] = doubleValues[boxIndex];
			}
			free(doubleValues);

			/* Read in the score lower bound */
			sprintf(paramString, "measure.%d.score_lower_bound", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, 5 ) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(boxIndex = 0; boxIndex < 5; boxIndex ++){
				bm->reportCard->measures[index].scoreLowerBound[boxIndex] = doubleValues[boxIndex];
			}
			free(doubleValues);

			if(bm->reportCard->measures[index].guidelineType == SEAGRASS_COMP_GUIDELINES){

				bm->reportCard->measures[index].baselineSpeciesCompSamples = Util_Alloc_Init_3D_Double(bm->nbox, bm->reportCard->measures[index].numBaselineSamples, 2, 0.0);

				sprintf(paramString, "measure.%d.species1_num_tracers", index);
				bm->reportCard->measures[index].numSpecies1 = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);

				sprintf(paramString, "measure.%d.species2_num_tracers", index);
				bm->reportCard->measures[index].numSpecies2 = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);

				bm->reportCard->measures[index].species1Names = (char **) c_alloc2d(100, bm->reportCard->measures[index].numSpecies1);
				bm->reportCard->measures[index].species2Names = (char **) c_alloc2d(100, bm->reportCard->measures[index].numSpecies2);

				/* allocate memory for the tracer indicies */
				bm->reportCard->measures[index].speciesTracers = Util_Alloc_Init_2D_Int(max(bm->reportCard->measures[index].numSpecies1, bm->reportCard->measures[index].numSpecies2), 2, 0);


				sprintf(paramString, "measure.%d.species1_names", index);
				if(Util_XML_Read_Array_String(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, paramString, &values, bm->reportCard->measures[index].numSpecies1) == FALSE){
					quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
				}
				/* now copy the across */
				for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[index].numSpecies1 ; tracerIndex ++){
					strcpy(bm->reportCard->measures[index].species1Names[tracerIndex], values[tracerIndex]);
				}
				c_free2d(values);

				sprintf(paramString, "measure.%d.species2_names", index);
				if(Util_XML_Read_Array_String(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, paramString, &values, bm->reportCard->measures[index].numSpecies2) == FALSE){
					quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
				}
				/* now copy the across */
				for(tracerIndex = 0; tracerIndex < bm->reportCard->measures[index].numSpecies2 ; tracerIndex ++){
					strcpy(bm->reportCard->measures[index].species2Names[tracerIndex], values[tracerIndex]);
				}
				c_free2d(values);
			}

			break;
		default:
			/* Read in the guideline values */
			sprintf(paramString, "measure.%d.region_guidelines", index);
			if(Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, paramString, measureGroupingNode, no_checking, paramString, &doubleValues, bm->reportCard->numRegions) == FALSE){
				quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
			}
			/* now copy the across */
			for(regionIndex = 0; regionIndex < bm->reportCard->numRegions  ; regionIndex ++){
				bm->reportCard->measures[index].regionGuidelines[regionIndex] = doubleValues[regionIndex];
			}
			free(doubleValues);
		}

	}
	return 0;
}



/**
 * Read in the information about the sub-indicators that make up the indicators.
 *
 *
 */

static int Read_Sub_Indicator_Info(MSEBoxModel *bm, xmlNodePtr groupingNode, char *fileName){
	char **values;
	int index, tracerIndex;
	char paramString[100];
	xmlNodePtr subGroupingNode, indicatorGroupingNode;

	subGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Sub-Indicator Information");
	if (subGroupingNode == NULL)
		quit("'Sub-Indicator Information' attribute group not found in input file %s.\n", fileName);


	bm->reportCard->numSubIndicators = (double) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, subGroupingNode, integer_check, "num_sub_indicators");

	bm->reportCard->subIndicators = (ReportSubIndicator *)malloc(sizeof(ReportSubIndicator) * bm->reportCard->numSubIndicators);


	for(index = 0; index < bm->reportCard->numSubIndicators; index++){

		sprintf(paramString, "sub_indicator.%d", index);
		indicatorGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, subGroupingNode, paramString);
		if (indicatorGroupingNode == NULL)
			quit("%s\\%s attribute group not found in input file %s.\n", "Sub-Indicator Information", paramString, fileName);

		sprintf(paramString, "sub_indicator.%d.name", index);
		Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, FALSE, indicatorGroupingNode, paramString, bm->reportCard->subIndicators[index].name);

		sprintf(paramString, "sub_indicator.%d.num_measures", index);
		bm->reportCard->subIndicators[index].numMeasures = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, indicatorGroupingNode, no_checking, paramString);

		sprintf(paramString, "sub_indicator.%d.aggregation_type", index);
		bm->reportCard->subIndicators[index].aggregationType = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, indicatorGroupingNode, no_checking, paramString);

		/* read in the names of the tracers - allow for sum values */
		bm->reportCard->subIndicators[index].measureNames = (char **) c_alloc2d(100, bm->reportCard->subIndicators[index].numMeasures);
		bm->reportCard->subIndicators[index].measureIndicies = Util_Alloc_Init_1D_Int(bm->reportCard->subIndicators[index].numMeasures, 0.0);

		sprintf(paramString, "sub_indicator.%d.measure_names", index);

		if(Util_XML_Read_Array_String(ATLANTIS_ATTRIBUTE, fileName, paramString, indicatorGroupingNode, paramString, &values, bm->reportCard->subIndicators[index].numMeasures) == FALSE){
			quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
		}

		/* now copy the across */
		for(tracerIndex = 0; tracerIndex < bm->reportCard->subIndicators[index].numMeasures  ; tracerIndex ++){
			strcpy(bm->reportCard->subIndicators[index].measureNames[tracerIndex], values[tracerIndex]);
		}

		c_free2d(values);

	}
	return 0;
}



/**
 * Read in the information about the sub-indicators that make up the indicators.
 *
 *
 */

static int Read_Indicator_Info(MSEBoxModel *bm, xmlNodePtr groupingNode, char *fileName){
	char **values;
	int index, tracerIndex;
	char paramString[100];
	xmlNodePtr subGroupingNode, indicatorGroupingNode;

	subGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Indicator Information");
	if (subGroupingNode == NULL)
		quit("'Indicator Information' attribute group not found in input file %s.\n", fileName);


	bm->reportCard->numIndicators = (double) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, subGroupingNode, integer_check, "num_indicators");

	bm->reportCard->indicators = (ReportIndicator *)malloc(sizeof(ReportIndicator) * bm->reportCard->numIndicators);


	for(index = 0; index < bm->reportCard->numIndicators; index++){

		sprintf(paramString, "indicator.%d", index);
		indicatorGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, subGroupingNode, paramString);
		if (indicatorGroupingNode == NULL)
			quit("%s\\%s attribute group not found in input file %s.\n", "Sub-Indicator Information", paramString, fileName);

		sprintf(paramString, "indicator.%d.name", index);
		Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, FALSE, indicatorGroupingNode, paramString, bm->reportCard->indicators[index].name);

		sprintf(paramString, "indicator.%d.num_sub_indicators", index);
		bm->reportCard->indicators[index].numSubIndicators = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, indicatorGroupingNode, no_checking, paramString);

		sprintf(paramString, "indicator.%d.aggregation_type", index);
		bm->reportCard->indicators[index].aggregationType = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, indicatorGroupingNode, no_checking, paramString);

		/* read in the names of the tracers - allow for sum values */
		bm->reportCard->indicators[index].subIndicatorNames = (char **) c_alloc2d(100, bm->reportCard->indicators[index].numSubIndicators);
		bm->reportCard->indicators[index].subIndicatorIndicies = Util_Alloc_Init_1D_Int(bm->reportCard->indicators[index].numSubIndicators, 0.0);

		sprintf(paramString, "indicator.%d.sub_indicator_names", index);

		if(Util_XML_Read_Array_String(ATLANTIS_ATTRIBUTE, fileName, paramString, indicatorGroupingNode, paramString, &values, bm->reportCard->indicators[index].numSubIndicators) == FALSE){
			quit("Error: Unable to read parameter %s from input file %s\n", paramString, fileName);
		}

		printf("bm->reportCard->subIndicators[index].numMeasures  = %d\n", bm->reportCard->indicators[index].numSubIndicators );

		/* now copy the across */
		for(tracerIndex = 0; tracerIndex < bm->reportCard->indicators[index].numSubIndicators  ; tracerIndex ++){
			strcpy(bm->reportCard->indicators[index].subIndicatorNames[tracerIndex], values[tracerIndex]);

			printf("bm->reportCard->indicators[index].subIndicatorNames[tracerIndex] = %s\n", bm->reportCard->indicators[index].subIndicatorNames[tracerIndex]);
		}

		c_free2d(values);

	}
	return 0;
}


static int Read_Report_Card_Parameters(MSEBoxModel *bm, char *fileName){

	xmlDocPtr inputDoc = NULL;
	xmlNodePtr groupingNode;

	inputDoc = xmlReadFileDestFolder(bm->destFolder, fileName, NULL, 0);

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "ReportCardParams");
	if (groupingNode == NULL)
		quit("Setup attribute group not found in input file %s.\n", fileName);

	//Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tburnday", &bm->tburnday);


	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "sampling_freq", &bm->reportCard->samplingFrequency);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "burn_in_period", &bm->reportCard->burnInPeriod);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "baseline_sample_freq", &bm->reportCard->baselineSampleFreq);

	bm->reportCard->numRegions = (double) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_regions");

	bm->reportCard->regions = (ReportCardRegions *)malloc(sizeof(ReportCardRegions) * bm->reportCard->numRegions);

	bm->reportCard->regionBoxContributions = Util_Alloc_Init_2D_Double(bm->reportCard->numRegions, bm->nbox, 0.0);
	bm->reportCard->includeBox  = Util_Alloc_Init_1D_Int(bm->nbox, 0);


	Read_Region_Info(bm, groupingNode, fileName);
	Read_Measure_Info(bm, inputDoc->children, fileName);
	Read_Sub_Indicator_Info(bm, inputDoc->children, fileName);
	Read_Indicator_Info(bm, inputDoc->children, fileName);



	fprintf(bm->logFile, "bm->reportCard->samplingFrequency = %e\n", bm->reportCard->samplingFrequency);

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;

	return 0;

}
/*************************************************************************************************************************************************************************/

/**
 * Initialise the output file that contains the report card values.
 *
 */
static FILE * Init_Report_Card_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sReportCard.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_Report_Card_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	fprintf(fid, " Measure");

	for(index = 0; index < bm->nbox; index++){
		fprintf(fid, " %d", index);
	}

	fprintf(fid, "\n");


	/* Return file pointer */
	return (fid);
}


/**
 * Write out the actual report card values the output file.
 *
 */
void Write_Out_Report_Card(MSEBoxModel *bm, FILE *fid){
	int index, b;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* Write time */
		fprintf(fid, "%e", bm->dayt);

		fprintf(fid, " %s", bm->reportCard->measures[index].measureName);

		for(b = 0; b < bm->nbox; b++){
			fprintf(fid, " %e", bm->reportCard->measures[index].boxIndices[b]);
		}
		fprintf(fid, "\n");

	}

}

static FILE * Init_Report_Box_Guidelines_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sReportCard_boxGuidelines.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_Report_Card_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	fprintf(fid, " Measure");

	for(index = 0; index < bm->nbox; index++){
		fprintf(fid, " %d", index);
	}

	fprintf(fid, "\n");


	/* Return file pointer */
	return (fid);
}


/**
 * Write out the actual report card values the output file.
 *
 */
void Write_Out_Box_Guidelines_Card(MSEBoxModel *bm, FILE *fid){
	int index, b;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* Write time */
		fprintf(fid, "%e", bm->dayt);

		fprintf(fid, " %s", bm->reportCard->measures[index].measureName);

		for(b = 0; b < bm->nbox; b++){
			fprintf(fid, " %e", bm->reportCard->measures[index].boxGuidelines[b]);
		}
		fprintf(fid, "\n");

	}

}

/**
 * Initialise the output file that contains the report card values.
 *
 */
static FILE * Init_Report_Yearly_Box_Measure_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sReportCard_YearlyBoxMeasures.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_Report_Card_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	fprintf(fid, " Measure");

	for(index = 0; index < bm->nbox; index++){
		fprintf(fid, " %d", index);

	}

	fprintf(fid, "\n");


	/* Return file pointer */
	return (fid);
}


/**
 * Write out the actual report card values the output file.
 *
 */
void Write_Out_Report_Yearly_Box_Measures(MSEBoxModel *bm, FILE *fid){
	int index, b;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* Write time */
		fprintf(fid, "%e", bm->dayt);

		fprintf(fid, " %s", bm->reportCard->measures[index].measureName);

		for(b = 0; b < bm->nbox; b++){

			fprintf(fid, " %e", bm->reportCard->measures[index].yearlyBoxAverage[b]);
		}
		fprintf(fid, "\n");
	}
}


/**
 * Initialise the output file that contains the report card values.
 *
 */
static FILE * Init_Report_Yearly_Region_Measure_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sReportCard_YearlyRegionMeasures.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_Report_Card_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	fprintf(fid, " Measure");

	for(index = 0; index < bm->reportCard->numRegions; index++){
		fprintf(fid, " %d", index);

	}

	fprintf(fid, "\n");


	/* Return file pointer */
	return (fid);
}


/**
 * Write out the actual report card values the output file.
 *
 */
void Write_Out_Report_Yearly_Region_Measures(MSEBoxModel *bm, FILE *fid){
	int index, r;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* Write time */
		fprintf(fid, "%e", bm->dayt);

		fprintf(fid, " %s", bm->reportCard->measures[index].measureName);

		for(r = 0; r < bm->reportCard->numRegions; r++){

			fprintf(fid, " %e", bm->reportCard->measures[index].yearlyRegionAverage[r]);
		}
		fprintf(fid, "\n");
	}
}



/**
 * Initialise the output file that contains the report card values.
 *
 */
static FILE * Init_Report_Measure_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sReportCard_Measures.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_Report_Card_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	fprintf(fid, " Measure");

	for(index = 0; index < bm->nbox; index++){
		fprintf(fid, " %d", index);

	}

	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}


/**
 * Write out the actual report card values the output file.
 *
 */
void Write_Out_Report_Measures(MSEBoxModel *bm, FILE *fid){
	int index, b;

	for(index = 0; index < bm->reportCard->numMeasures; index++){

		/* Write time */
		fprintf(fid, "%e", bm->dayt);

		fprintf(fid, " %s", bm->reportCard->measures[index].measureName);

		for(b = 0; b < bm->nbox; b++){

			fprintf(fid, " %e", bm->reportCard->measures[index].boxSamples[bm->reportCard->numSamples][b]);
		}
		fprintf(fid, "\n");
	}
}


/**
 * Initialise the output file that contains the whole of harbour measures.
 *
 */
static FILE * Init_WOH_Measures_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sWOWMeasures.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_WOH_Measures_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	for(index = 0; index < bm->reportCard->numMeasures; index++){
		fprintf(fid, " %s", bm->reportCard->measures[index].measureName);
	}

	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}

/**
 * Write out the actual report card values the output file.
 *
 */
void Write_WOH_Measures_File(MSEBoxModel *bm, FILE *fid){
	int index;

	/* Write time */
	fprintf(fid, "%e", bm->dayt);

	for(index = 0; index < bm->reportCard->numMeasures; index++){
		fprintf(fid, " %e", bm->reportCard->measures[index].wOHIndex);
	}
	fprintf(fid, "\n");
}

/**
 * Initialise the output file that contains the whole of harbour sub-indicators.
 *
 */
static FILE * Init_WOH_Sub_Indicators_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sWOWSubIndicators.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_WOH_Sub_Indicators_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	for(index = 0; index < bm->reportCard->numSubIndicators; index++){
		fprintf(fid, " %s", bm->reportCard->subIndicators[index].name);
	}

	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}

/**
 * Write out the actual report card values the output file.
 *
 */
void Write_WOH_Sub_Indicators_File(MSEBoxModel *bm, FILE *fid){
	int index;

	/* Write time */
	fprintf(fid, "%e", bm->dayt);

	for(index = 0; index < bm->reportCard->numSubIndicators; index++){
		fprintf(fid, " %e", bm->reportCard->subIndicators[index].wOHIndex);
	}
	fprintf(fid, "\n");
}


/**
 * Initialise the output file that contains the whole of harbour indicators.
 *
 */
static FILE * Init_WOH_Indicators_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sWOWIndicators.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_WOH_Indicators_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time");

	for(index = 0; index < bm->reportCard->numIndicators; index++){
		fprintf(fid, " %s", bm->reportCard->indicators[index].name);
	}

	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}

/**
 * Write out the actual report card values the output file.
 *
 */
void Write_WOH_Indicators_File(MSEBoxModel *bm, FILE *fid){
	int index;

	/* Write time */
	fprintf(fid, "%e", bm->dayt);

	for(index = 0; index < bm->reportCard->numIndicators; index++){
		fprintf(fid, " %e", bm->reportCard->indicators[index].wOHIndex);
	}
	fprintf(fid, "\n");
}



void Init_Write_Report_Card(MSEBoxModel *bm){
	reportCardfp = Init_Report_Card_File(bm);
	yearlyMeasuresfp = Init_Report_Yearly_Box_Measure_File(bm);
	measuresfp = Init_Report_Measure_File(bm);

	regionMeasurefp = Init_Report_Yearly_Region_Measure_File(bm);

	boxGuidelinesfp = Init_Report_Box_Guidelines_File(bm);

	/* The whole of harbour files */
	wholeOHMeasuresfp = Init_WOH_Measures_File(bm);
	wholeOHSubIndicatorsfp = Init_WOH_Sub_Indicators_File(bm);
	wholeOHIndicatorsfp = Init_WOH_Indicators_File(bm);

}


/**
 * Close all of the report card output files.
 *
 *
 */
void Close_Report_Card_Files(MSEBoxModel *bm){
	Util_Close_Output_File(reportCardfp);
	Util_Close_Output_File(yearlyMeasuresfp);
	Util_Close_Output_File(measuresfp);
	Util_Close_Output_File(regionMeasurefp);
	Util_Close_Output_File(boxGuidelinesfp);

	Util_Close_Output_File(wholeOHMeasuresfp);
	Util_Close_Output_File(wholeOHSubIndicatorsfp);
	Util_Close_Output_File(wholeOHIndicatorsfp);
}

void Write_Annual_Report_Card_Data(MSEBoxModel *bm){
	Write_Out_Report_Card(bm, reportCardfp);
	Write_Out_Report_Yearly_Box_Measures(bm, yearlyMeasuresfp);
	Write_Out_Report_Yearly_Region_Measures(bm, regionMeasurefp);


	Write_WOH_Measures_File(bm, wholeOHMeasuresfp);
	Write_WOH_Sub_Indicators_File(bm, wholeOHSubIndicatorsfp);
	Write_WOH_Indicators_File(bm, wholeOHIndicatorsfp);

	/* Write out the netcdf files */
	Write_Box_Report_Card_Data(bm->reportCard->boxReportCardCDFFile,  bm->reportCard->boxReportCardCDFDump, bm);
	bm->reportCard->boxReportCardCDFDump++;

	Write_Region_Report_Card_Data(bm->reportCard->regionReportCardCDFFile,  bm->reportCard->regionReportCardCDFDump, bm);
	bm->reportCard->regionReportCardCDFDump++;
}

void Write_Report_Card(MSEBoxModel *bm){

	if(bm->reportCard->yearlyOutput == TRUE){
		if ((bm->TofY == 0) && bm->first_timestep_day && bm->dayt > 0){
			Write_Out_Report_Measures(bm, measuresfp);
		}
	}else{
		/* this is in to help with debugging - will generate output after 30 days instead of 365. Makes debugging much faster */
		if ((bm->DofM == 0) && bm->first_timestep_day && bm->dayt > 0){
			Write_Out_Report_Measures(bm, measuresfp);
		}
	}

	if(bm->dayt == 0)
		Write_Out_Box_Guidelines_Card(bm, boxGuidelinesfp);
}
