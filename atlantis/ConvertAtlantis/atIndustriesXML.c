/*
 * atIndustriesXML.c
 *
 *  Created on: March 29, 2016
 *      Author: Beth Fulton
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

/* Based on Convert_Fisheries_To_XML */
void Convert_Industries_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	xmlNodePtr groupNode;
	FILE *inputFP;
	int numExpectedTokens = 18;
	int buflen = 2000;
	char ch, buf[2000], seps[] = ",";
	char *varStr;
	int count = 0;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((inputFP = Open_Input_File(bm->inputFolder,fileName, "rt")) == NULL) {
		quit("Cannot open Atlantis inudstries definition input file %s%s\n", bm->inputFolder, fileName);
	}

	doc = xmlNewDoc((unsigned char *) "1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP], NULL);
	Util_XML_Add_Node_Property(rootnode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP][ATTRIBUTE_NAME], "AtlantisIndustries");

	xmlDocSetRootElement(doc, rootnode);

	/* Now parse each group and create the XML */

	fseek(inputFP, 0L, 0);

	/* Get the first line */
	fgets(buf, buflen, inputFP);

	/* First we need to check that the number of tokens is correct */
	varStr = strtok(buf, seps);
	while (varStr != NULL) {
		varStr = strtok(NULL, seps);
		count++;
	}

	if (count != numExpectedTokens) {
		quit("\n\nERROR: The industries input file does not have the correct number of columns %d it has %d columns\n\n", numExpectedTokens, count);

	}

	count = 0;
	while (fgets(buf, buflen, inputFP) != NULL) {

		/* Ignore the first line */
		if (strstr(buf, "Code") != NULL)
			continue;

		ch = buf[0];

		if (ch != '\t' && ch != '\n' && ch != '#') {

			/* Create the node for the group */
			groupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Industry", "The definition of a industry", "", "");

			/* Group Code value. */
			varStr = strtok(buf, seps);
			Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "Code", "", "", varStr);

			/* Get the index. - ignore this value */
			varStr = strtok(NULL, seps);
			Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "Index", "", "", varStr);

			/* Fishery Name */
			varStr = strtok(NULL, seps);
			Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "Name", "", "", varStr);

			/* NumHitClass */
			varStr = strtok(NULL, seps);
			Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "NumHitClass", "", "", varStr);

			/* isTourism */
			varStr = strtok(NULL, seps);
			Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isTourism", "", "", varStr);

            /* isFishery */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isFishery", "", "", varStr);

            /* isFarm */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isFarm", "", "", varStr);

            /* isAquaculture */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isAquaculture", "", "", varStr);

            /* isForestry */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isForestry", "", "", varStr);

            /* isPlantation */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isPlantation", "", "", varStr);

            /* isMine */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isMine", "", "", varStr);

            /* isOilnGas */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isOilnGas", "", "", varStr);

            /* isEnergy */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isEnergy", "", "", varStr);

            /* isHeavyIndustry */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isHeavyIndustry", "", "", varStr);

            /* isShipping */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isShipping", "", "", varStr);

            /* isService */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isService", "", "", varStr);

            /* isGovernment */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isGovernment", "", "", varStr);

            /* isCommunity */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isCommunity", "", "", varStr);

			count++;

		}
	}
	/* Save to the output file */
	xmlSaveFormatFileDestFolder(bm->destFolder, outputFileName, doc, 1);
	xmlFreeDoc(doc);
	fclose(inputFP);

	/* Shutdown libxml */
	xmlCleanupParser();

	return;
}

void Convert_Settlements_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
    xmlDocPtr doc;
    xmlNodePtr rootnode;
    xmlNodePtr groupNode;
    FILE *inputFP;
    int numExpectedTokens = 6;
    int buflen = 2000;
    char ch, buf[2000], seps[] = ",";
    char *varStr;
    int count = 0;
    
    /* Init libxml */
    xmlInitParser();
    LIBXML_TEST_VERSION
    
    if ((inputFP = Open_Input_File(bm->inputFolder,fileName, "rt")) == NULL) {
        quit("Cannot open Atlantis settlements definition input file %s%s\n", bm->inputFolder, fileName);
    }
    
    doc = xmlNewDoc((unsigned char *) "1.0");
    
    if (doc == NULL) {
        fprintf(stderr, "Document not created successfully. \n");
        return;
    }
    
    rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP], NULL);
    Util_XML_Add_Node_Property(rootnode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP][ATTRIBUTE_NAME], "AtlantisSettlements");
    
    xmlDocSetRootElement(doc, rootnode);
    
    /* Now parse each group and create the XML */
    
    fseek(inputFP, 0L, 0);
    
    /* Get the first line */
    fgets(buf, buflen, inputFP);
    
    /* First we need to check that the number of tokens is correct */
    varStr = strtok(buf, seps);
    while (varStr != NULL) {
        varStr = strtok(NULL, seps);
        count++;
    }
    
    if (count != numExpectedTokens) {
        quit("\n\nERROR: The settlements input file does not have the correct number of columns %d it has %d columns\n\n", numExpectedTokens, count);
        
    }
    
    count = 0;
    while (fgets(buf, buflen, inputFP) != NULL) {
        
        /* Ignore the first line */
        if (strstr(buf, "Code") != NULL)
            continue;
        
        ch = buf[0];
        
        if (ch != '\t' && ch != '\n' && ch != '#') {
            
            /* Create the node for the group */
            groupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Settlement", "The definition of a settlement", "", "");
            
            /* Group Code value. */
            varStr = strtok(buf, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "Code", "", "", varStr);
            
            /* Get the index. - ignore this value */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "Index", "", "", varStr);
            
            /* Fishery Name */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "Name", "", "", varStr);
            
            /* BoxLocation */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "BoxLocation", "", "", varStr);
            
            /* isMineTown */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isMineTown", "", "", varStr);
            
            /* isFishingTown */
            varStr = strtok(NULL, seps);
            Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, groupNode, "isFishingTown", "", "", varStr);
            
            count++;
            
        }
    }
    /* Save to the output file */
    xmlSaveFormatFileDestFolder(bm->destFolder, outputFileName, doc, 1);
    xmlFreeDoc(doc);
    fclose(inputFP);
    
    /* Shutdown libxml */
    xmlCleanupParser();
    
    return;
}

