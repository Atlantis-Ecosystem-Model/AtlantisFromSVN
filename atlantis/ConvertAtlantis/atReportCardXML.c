/*
 * atRunXML.c
 *
 *  Created on: 06/05/2011
 *      Author: Bec Gorton
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#include <ctype.h>
#include <assert.h>
#include <netcdf.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include "convertXML.h"


void BoxRegionContribXMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {

	char *strPtr;
	xmlNodePtr groupNode;

	strPtr = strstr(str, "_box_contrib");
	*(strPtr) = '\0';

	groupNode = Util_XML_Get_Or_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "BoxRegionContrib");
	Util_XML_Set_Node_Value(ATLANTIS_ATTRIBUTE, groupNode, str, valueStr);
}

void RegionBoxContribXMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {

	xmlNodePtr groupNode;
	int boxIndex ;
	char boxString[STRLEN];

	str = str + strlen("region_box_contrib_");
	boxIndex = atoi(str);
	sprintf(boxString, "box_%d", boxIndex);

	groupNode = Util_XML_Get_Or_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "RegionBoxContrib");
	Util_XML_Set_Node_Value(ATLANTIS_ATTRIBUTE, groupNode, boxString, valueStr);
}


void createMeasureXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	int num_measures, measureIndex, guideline_type, num_classifications, class;
	xmlNodePtr groupingNode, subGroupingNode;
	char paramString[STRLEN], groupString[STRLEN];

	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Measurement Information", "Measurement Information", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "num_measures", "Number of measures.", "", XML_TYPE_INTEGER,"0");
	num_measures = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_measures");

	for (measureIndex = 0; measureIndex < num_measures; measureIndex++){

		sprintf(groupString, "measure.%d", measureIndex);
		subGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, groupString, "Measure Information", "", "");

		sprintf(paramString, "measure.%d.name", measureIndex);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Measure Name", "", XML_TYPE_STRING,"");

		sprintf(paramString, "measure.%d.num_tracers", measureIndex);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Number of tracers", "", XML_TYPE_INTEGER,"");

		sprintf(paramString, "measure.%d.tracer_names", measureIndex);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The names tracers.",
					"", XML_TYPE_STRINGARRAY, -1, FALSE, NULL, NULL);

		sprintf(paramString, "measure.%d.sampling_type", measureIndex);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Sampling type", "", XML_TYPE_INTEGER,"");

		sprintf(paramString, "measure.%d.guideline_type", measureIndex);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Guideline type", "", XML_TYPE_INTEGER,"");

		guideline_type = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, subGroupingNode, integer_check, paramString);

		sprintf(paramString, "measure.%d.region_guidelines", measureIndex);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The region guideline values",
					"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);


		sprintf(paramString, "measure.%d.region_min_distance", measureIndex);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The region min distance value - the distance in measure value between 0 and 0.5",
					"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);

		sprintf(paramString, "measure.%d.region_max_distance", measureIndex);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The region max distance value - the distance in measure value between 0.5 and 1.0",
					"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);


		sprintf(paramString, "measure.%d.guideline_units", measureIndex);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Measure Units", "", XML_TYPE_STRING,"");

		if(guideline_type == SEAGRASS_GUIDELINES || guideline_type ==  SEAGRASS_COMP_GUIDELINES){

			sprintf(paramString, "measure.%d.num_classifications", measureIndex);
			Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Number of classifications", "", XML_TYPE_INTEGER,"");

			num_classifications = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, subGroupingNode, integer_check, paramString);


			sprintf(paramString, "measure.%d.cv_classifications", measureIndex);
			Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
						"The CV classifications for this measures ",
						"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);

			for(class = 0; class < num_classifications; class++){
				sprintf(paramString, "measure.%d.classification%d_range", measureIndex, class);
				Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
							"The threshold levels for this classfication.. ",
							"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);
			}

			sprintf(paramString, "measure.%d.score_range", measureIndex);
			Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
						"The score range. See table 7 of the seagrass report.  ",
						"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);

			sprintf(paramString, "measure.%d.score_lower_bound", measureIndex);
			Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
						"The score lower bound.  See table 7 of the seagrass report. ",
						"", XML_TYPE_FLOATARRAY, -1, FALSE, NULL, NULL);
		}

		if(guideline_type == SEAGRASS_COMP_GUIDELINES){
			sprintf(paramString, "measure.%d.species1_num_tracers", measureIndex);
			Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Number of tracers", "", XML_TYPE_INTEGER,"");


			sprintf(paramString, "measure.%d.species2_num_tracers", measureIndex);
			Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Number of tracers", "", XML_TYPE_INTEGER,"");

			sprintf(paramString, "measure.%d.species1_names", measureIndex);
			Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
						"The names tracers.",
						"", XML_TYPE_STRINGARRAY, -1, FALSE, NULL, NULL);
		}

		sprintf(paramString, "measure.%d.species2_names", measureIndex);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The names tracers.",
					"", XML_TYPE_STRINGARRAY, -1, FALSE, NULL, NULL);

	}
}

void createSubIndicatorXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	int num_sub_indicators, index;
	xmlNodePtr groupingNode, subGroupingNode;
	char paramString[STRLEN], groupString[STRLEN];

	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Sub-Indicator Information", "Sub-Indicator Information", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "num_sub_indicators", "Number of sub-indicators.", "", XML_TYPE_INTEGER,"0");
	num_sub_indicators = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_sub_indicators");

	for (index = 0; index < num_sub_indicators; index++){

		sprintf(groupString, "sub_indicator.%d", index);
		subGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, groupString, "Sub-indicator Information", "", "");

		sprintf(paramString, "sub_indicator.%d.name", index);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Sub-Indicator Name", "", XML_TYPE_STRING,"");

		sprintf(paramString, "sub_indicator.%d.num_measures", index);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Number of Measures", "", XML_TYPE_INTEGER,"");

		sprintf(paramString, "sub_indicator.%d.aggregation_type", index);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Aggregation Type", "", XML_TYPE_INTEGER,"");


		sprintf(paramString, "sub_indicator.%d.measure_names", index);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The names measures.",
					"", XML_TYPE_STRINGARRAY, -1, FALSE, NULL, NULL);
	}
}

void createIndicatorXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	int num_sub_indicators, index;
	xmlNodePtr groupingNode, subGroupingNode;
	char paramString[STRLEN], groupString[STRLEN];

	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Indicator Information", "Indicator Information", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "num_indicators", "Number of indicators.", "", XML_TYPE_INTEGER,"0");
	num_sub_indicators = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_indicators");

	for (index = 0; index < num_sub_indicators; index++){

		sprintf(groupString, "indicator.%d", index);
		subGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, groupString, "Sub-indicator Information", "", "");

		sprintf(paramString, "indicator.%d.name", index);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Indicator Name", "", XML_TYPE_STRING,"");

		sprintf(paramString, "indicator.%d.num_sub_indicators", index);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Number of Sub-Indicators", "", XML_TYPE_INTEGER,"");

		sprintf(paramString, "indicator.%d.aggregation_type", index);
		Util_XML_Parse_Create_Node(fp, fileName, subGroupingNode, paramString, "Aggregation Type", "", XML_TYPE_INTEGER,"");


		sprintf(paramString, "indicator.%d.sub_indicator_names", index);
		Parse_File( bm, fp, fileName, subGroupingNode, paramString, paramString,
					"The names Sub-Indicators.",
					"", XML_TYPE_STRINGARRAY, -1, FALSE, NULL, NULL);
	}
}


/**
 * Create the setup XML code.
 *
 *
 */

static void createReportCardSetupXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	int num_regions;
	xmlNodePtr groupingNode;

	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "ReportCardParams", "Report Card setup parameters", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "sampling_freq", "Report card sampling freq.", "", XML_TYPE_FLOAT,"0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "num_regions", "Report card sampling freq.", "", XML_TYPE_INTEGER,"0");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "burn_in_period", "Burn in period", "", XML_TYPE_FLOAT,"");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "baseline_sample_freq", "baseline sampling frequency", "", XML_TYPE_FLOAT,"");


	num_regions = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_regions");

	Parse_File( bm, fp, fileName, groupingNode, "region_names", "^region_names",
				"The names of the regions.",
				"", XML_TYPE_STRINGARRAY, -1, FALSE, NULL, NULL);

	Parse_File(bm, fp, fileName, groupingNode, "BoxRegionContrib", "_box_contrib$", "Box regional contribution", "", XML_TYPE_FLOATARRAY, bm->nbox,
			TRUE, NULL, BoxRegionContribXMLFunction);

	Parse_File(bm, fp, fileName, groupingNode, "RegionBoxContrib", "^region_box_contrib_", "Regional box contribution", "", XML_TYPE_FLOATARRAY, num_regions,
			TRUE, NULL, RegionBoxContribXMLFunction);

}


/**
 * Create the report card XML document.
 *
 *
 */
void Convert_ReportCard_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = Open_Input_File(bm->inputFolder, fileName, "rt")) == NULL) {
		quit("Cannot open run input file %s%s\n", bm->inputFolder, fileName);
	}

	doc = xmlNewDoc((unsigned char *) "1.0");
	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP], NULL);
	Util_XML_Add_Node_Property(rootnode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP][ATTRIBUTE_NAME], "AtlantisReportCardParameters");

	xmlDocSetRootElement(doc, rootnode);

	createReportCardSetupXML(bm, fp, fileName, doc, rootnode);
	createMeasureXML(bm, fp, fileName, doc, rootnode);
	createSubIndicatorXML(bm, fp, fileName, doc, rootnode);
	createIndicatorXML(bm, fp, fileName, doc, rootnode);



	/* Save to the output file */
	xmlSaveFormatFileDestFolder(bm->destFolder, outputFileName, doc, 1);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();

	return;
}
