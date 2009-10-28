/**
 *	\file
 *	\brief Functions to load the management parameters from the manage.xml input document.
 *	Created: 12-08-06-2009 Bec Gorton CSIRO 2009
 *
 *
 *
 */

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

/* These functions are defined in the harvest input files */
void readFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readImpactedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readChangeFishedGroupsXML(MSEBoxModel *bm, xmlNodePtr attributeGroup, char *paramName, int paramID, FPTYPE ****array);

void readManagementImplementationChangeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, selGroupNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Management_implementation_Change");
	if(groupingNode == NULL){
		quit("readManagementImplementationChangeXML node 'Management_implementation_Change' not found.\n");
	}

	/* TAC changes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Catchability_Change");

	if(selGroupNode == NULL){
		quit("readManagementImplementationChangeXML node 'Fishing_Catchability_Change' not found.\n");
	}
	readImpactedGroupFisheryParamXML(bm, selGroupNode, TAC_num_changes_id);
}


/**************************************************************************//**
 *	This routine reads all parameters of the management implementation model
 *
 *  Input:  char *filename: The name of the management implementation xml input file.
 *
 *****************************************************************************/
int readModelManageImplParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;
	xmlNodePtr rootnode;
	inputDoc = xmlReadFile(filename, NULL, 0);

	rootnode = inputDoc->children;

	readManagementImplementationChangeXML(bm, inputDoc->children);
	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	quit("");
	return TRUE;
}



/**************************************************************************//**
 *	This routine reads all parameters of the management implementation model
 *
 *  Input:  char *filename: The name of the management implementation xml input file.
 *
 *****************************************************************************/
int readSecondModelManageImplParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;
	xmlNodePtr groupingNode, selGroupNode;
	xmlNodePtr rootnode;
	inputDoc = xmlReadFile(filename, NULL, 0);

	rootnode = inputDoc->children;


	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Management_implementation_Change");
	if(groupingNode == NULL){
		quit("readManagementImplementationChangeXML node 'Management_implementation_Change' not found.\n");
	}

	/* TAC changes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Catchability_Change");

	if(selGroupNode == NULL){
		quit("readManagementImplementationChangeXML node 'Fishing_Catchability_Change' not found.\n");
	}

	readChangeFishedGroupsXML(bm, selGroupNode, "TACchange", TAC_num_changes_id, bm->atImplementationModule->TACchange);

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	quit("");
	return TRUE;
}
