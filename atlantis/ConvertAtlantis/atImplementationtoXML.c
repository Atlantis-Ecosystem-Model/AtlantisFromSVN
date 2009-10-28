/**

 \file
 \brief This file contains functions to convert the harvest prm file to the implemention.XML file. Only the management implementation parameters will be pulled
	 into the new XML file.

 Changes:


 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <assert.h>
#include <netcdf.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atlantisutil.h>
#include <atImplementationLib.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>


extern int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);


void ManagementImplementationChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, selGroupNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Management_implementation_Change", "Changes in catchability through time", "", "");

	/* TAC changes */
	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Catchability_Change", "Mumber of changes of catchability", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, TAC_num_changes_id, "TACChange", "^_TAC_changes", "Number of changes of fishing catchability.", "", INTEGERARRAY);

	createFishedGroupsChangeXML(bm, fp, doc, selGroupNode, "TACchange", "catchability");
}

void convertImplementationToXML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL) {
		quit("Cannot open implementation input file. \n");
	}

	doc = xmlNewDoc((unsigned char *)"1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisManagementImplementation", NULL);
	xmlDocSetRootElement(doc, rootnode);

	ManagementImplementationChangeXML(bm, fp, doc, rootnode);

	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();
	// quit("");

	return;
}

