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


static FILE *reportCardfp;
static FILE *yearlyMeasuresfp;
static FILE *measuresfp;
static FILE *boxGuidelinesfp;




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

		if (Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, errorString, childGroupingNode, no_checking,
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


	return 0;
}


/**
 * Read in the information about the measures that make up the indicators.
 *
 *
 */

static int Read_Measure_Info(MSEBoxModel *bm, xmlNodePtr groupingNode, char *fileName){
	char **values;
	int index, tracerIndex, regionIndex;
	char paramString[100];
	double *doubleValues;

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
		bm->reportCard->measures[index].samplingType = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, measureGroupingNode, no_checking, paramString);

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
	bm->reportCard->numRegions = (double) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_regions");

	bm->reportCard->regions = (ReportCardRegions *)malloc(sizeof(ReportCardRegions) * bm->reportCard->numRegions);

	bm->reportCard->regionBoxContributions = Util_Alloc_Init_2D_Double(bm->reportCard->numRegions, bm->nbox, 0.0);


	Read_Region_Info(bm, groupingNode, fileName);
	Read_Measure_Info(bm, inputDoc->children, fileName);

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
static FILE * Init_Report_Yearly_Measure_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int index;

	/** Create filename **/
	sprintf(fname, "%sReportCard_YearlyMeasures.txt", bm->startfname);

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
void Write_Out_Report_Yearly_Measures(MSEBoxModel *bm, FILE *fid){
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

void Init_Write_Report_Card(MSEBoxModel *bm){
	reportCardfp = Init_Report_Card_File(bm);
	yearlyMeasuresfp = Init_Report_Yearly_Measure_File(bm);
	measuresfp = Init_Report_Measure_File(bm);

	boxGuidelinesfp = Init_Report_Box_Guidelines_File(bm);

}


void Write_Report_Card(MSEBoxModel *bm){

	if ((bm->DofM == 0) && bm->first_timestep_day && bm->dayt > 0){

	//if ((bm->TofY == 0) && bm->first_timestep_day && bm->dayt > 0){

		Write_Out_Report_Card(bm, reportCardfp);
		Write_Out_Report_Yearly_Measures(bm, yearlyMeasuresfp);
	}
	Write_Out_Report_Measures(bm, measuresfp);

	if(bm->dayt == 0)
		Write_Out_Box_Guidelines_Card(bm, boxGuidelinesfp);


}
