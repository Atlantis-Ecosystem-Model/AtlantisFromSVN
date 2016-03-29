/*******************************************************************//**
 \file
 \brief Functions to load parameters from the industry input XML file.
 \ingroup atIndustry

 File:			atindustryXMLParamIO.c

 Purpose:        Functions to load parameters from the industry input XML file.

 Revisions:

 
                                                                      
 *********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atIndustry.h>
#include "convertXML.h"

/**
 * \brief Read in the parameters from the input file.
 *
 *
 */
int Read_Industry_Parameters(MSEBoxModel *bm, char *fileName) {
    
    /*
	xmlDocPtr inputDoc;
	xmlNodePtr attributeGroupNode, parent;
	inputDoc = xmlReadFileDestFolder(bm->destFolder, fileName, NULL, XML_PARSE_PEDANTIC);

	parent = inputDoc->children;

	if (verbose)
		printf("Reading the Reproduction values\n");

	attributeGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Reproduction");
	if (attributeGroupNode == NULL)
		quit("Reproduction attribute group not found in input file %s.\n", fileName);

	if (readin_popratio) {
		Read_Popratio_Stock_XML(bm, fileName, attributeGroupNode);
	}

	Read_KDENR_XML(bm, fileName, attributeGroupNode);
	Read_RecSTOCK_XML(bm, fileName, attributeGroupNode);

	if (verbose)
		printf("Reading the Diet values\n");

	attributeGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Diet");
	if (attributeGroupNode == NULL)
		quit("Diet attribute group not found in input file %s.\n", fileName);

	Read_PStock_XML(bm, fileName, attributeGroupNode);
	xmlFreeDoc(inputDoc);

	// Shutdown libxml
	xmlCleanupParser();
     
    */
    
	return 1;
}

