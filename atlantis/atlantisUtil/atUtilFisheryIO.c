/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the fishery information.
 *	\brief \ingroup atUtil
 *
 * Revisions:
 29-06-2009 Bec Gorton
 Created the fisheries input file.

 28-10-2009 Bec Gorton
 Added code to close the fishery input file.

 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>

///**
// * /brief This function reads in the fishery definition input file.
// *
// *	The data from the functional group definition file is read in the Fishery array.
// *	This is an array of bm->K_num_fisheries length of FisheryStruct structures. *
// *
// */
//int Util_Read_Fishery_Defs(MSEBoxModel *bm, char *fileName, FILE *llogfp) {
//	int buflen = 2000, i = 0;
//	char ch, buf[2000], seps[] = ",";
//	char *varStr;
//	FILE *inputFP;
//	int debug = FALSE;
//	int numExpectedTokens = 4;
//	int count = 0;
//
//	FisheryArray = (FisheryStruct *) malloc(sizeof(FisheryStruct) * (bm->K_num_fisheries + 1));
//
//	// Open the file.
//	if ((inputFP = fopen(fileName, "rt")) == NULL) {
//		fprintf(stderr, "Cannot open fishery input file. \n");
//		return FALSE;
//	}
//
//	fseek(inputFP, 0L, 0);
//
//	/* Get the first line */
//	fgets(buf, buflen, inputFP);
//
//	/* First we need to check that the number of tokens is correct */
//	varStr = strtok(buf, seps);
//	while (varStr != NULL) {
//		varStr = strtok(NULL, seps);
//		count++;
//	}
//
//	if (count != numExpectedTokens) {
//		fprintf(stderr, "%s", buf);
//		quit("\n\nERROR: The Fishery input file does not have the correct number of columns %d it has %d columns\n\n", numExpectedTokens, count);
//	}
//
//	while (fgets(buf, buflen, inputFP) != NULL) {
//
//		if (strstr(buf, "Code") != NULL)
//			continue;
//
//		ch = buf[0];
//
//		if (ch != '\t' && ch != '\n' && ch != '#') {
//			if (debug)
//				printf("buf = %s\n", buf);
//			// Get the group code.
//			// Get the first token in the line.
//			varStr = strtok(buf, seps);
//			strcpy(FisheryArray[i].fisheryCode, varStr);
//			//printf("FunctGroupArray: %s, varStr: %s\n", FunctGroupArray[i].groupCode, varStr);
//
//			if (debug)
//				fprintf(llogfp, "FisheryArray[%d].fisheryCode = '%s'\n", i, FisheryArray[i].fisheryCode);
//
//			// Get the index.
//			varStr = strtok(NULL, seps);
//			FisheryArray[i].index = atoi(varStr);
//			if (debug)
//				fprintf(llogfp, "FisheryArray[%d].index = %d\n", i, FisheryArray[i].index);
//
//			// Check that this value is within the expected range.
//			if (FisheryArray[i].index < 0 || FisheryArray[i].index > bm->K_num_fisheries) {
//				quit("Index %d of %s is outside the allowed range of %d - %d\n", FisheryArray[i].index, FisheryArray[i].fisheryCode, 0, bm->K_num_fisheries);
//			}
//
//			// Get the name
//			varStr = strtok(NULL, seps);
//			if (strcmp(varStr, "-1") == 0)
//				strcpy(FisheryArray[i].name, "");
//			else
//				strcpy(FisheryArray[i].name, varStr);
//
//			if (debug)
//				fprintf(llogfp, "FisheryArray[%d].name = '%s'\n", i, FisheryArray[i].name);
//
//			/* Get the isRec flag */
//			varStr = strtok(NULL, seps);
//			FisheryArray[i].isRec = atoi(varStr);
//			if (debug)
//				fprintf(llogfp, "FisheryArray[%d].isRec = %d\n", i, FisheryArray[i].isRec);
//
//			i++;
//		}
//	}
//
//	if (debug)
//		quit("");
//
//	fclose(inputFP);
//	return TRUE;
//}

int Util_Read_Fisheries_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp) {

	xmlDocPtr inputDoc;
	xmlXPathObjectPtr fisheryList;
	int fisheryIndex, numFisheries;
	xmlNodePtr fisheryNode;

	if (strstr(fileName, ".csv") != NULL) {
		fprintf(
				stderr,
				"\n\nERROR. Util_Read_Fisheries_XML: Trying to read in the fishery information from a csv file. This should now be read in from an XML input file\n\n");
		Util_Usage();
		exit(-1);
	}

	inputDoc = xmlReadFile(fileName, NULL, 0);
	if (!inputDoc) {
		fprintf(
				stderr,
				"\n\nERROR. Util_Read_Fisheries_XML: Failed to open fishery input file %s\nThis may be because the file does not exist or it may not be valid XML.\n",
				fileName);
		exit(-1);

	}
	bm->K_max_num_subfleet= 5; // -1;

	/* Read in each of the functional groups */
	fisheryList = Util_XML_Get_Node_List(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "Fishery");

	if (fisheryList && fisheryList->nodesetval->nodeNr > 0) {

		/* Check the number of groups match the values in the run input file*/
		numFisheries = fisheryList->nodesetval->nodeNr;
		if (numFisheries != bm->K_num_fisheries) {
			quit(
					"Util_Read_Fisheries_XML: Number of fisheries specified (%d) in your fishery defintion file %s does not match the K_num_fisheries value in your run file\n",
					numFisheries, fileName, bm->K_num_fisheries);
		}

		FisheryArray = (FisheryStruct *) malloc(sizeof(FisheryStruct) * (bm->K_num_fisheries + 1));


		/* Now read in the groups. */
		for (fisheryIndex = 0; fisheryIndex < numFisheries; fisheryIndex++) {

			fisheryNode = fisheryList->nodesetval->nodeTab[fisheryIndex];

			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, fisheryNode, "Code", FisheryArray[fisheryIndex].fisheryCode);
			if (verbose > 0)
				printf("Reading in definition of %s\n",  FisheryArray[fisheryIndex].fisheryCode);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, fisheryNode, integer_check, "Index", &FisheryArray[fisheryIndex].index);
			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, fisheryNode, "Name", FisheryArray[fisheryIndex].name);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, fisheryNode, integer_check, "IsRec", &FisheryArray[fisheryIndex].isRec);
			Util_XML_Get_Value_Double(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, fisheryNode, integer_check, "NumSubFleets", &bm->FISHERYprms[fisheryIndex][nsubfleets_id]);

			if( bm->FISHERYprms[fisheryIndex][nsubfleets_id] > bm->K_max_num_subfleet)
				bm->K_max_num_subfleet = bm->FISHERYprms[fisheryIndex][nsubfleets_id];
		}
		xmlXPathFreeObject(fisheryList);
	}else{
		quit("ERROR: Error in the fishery XML input file %s\n", fileName);
	}

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;
}

/**
 *\brief Free up the FisheryArray memory.
 *
 *	Frees up each of the tracer arrays and then the FisheryArray array.
 */
void Free_Fishery_Def_Memory(MSEBoxModel *bm) {
	free(FisheryArray);
}

