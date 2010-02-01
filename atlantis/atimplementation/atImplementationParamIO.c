/**
 * 	\ingroup atImplementationLib
 *	\file atImplementationParamIO.c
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
#include <atImplementation.h>
#include "convertXML.h"
#include "atFisheryXMLUtil.h"
#include <atManageLib.h>


void readManagementImplementationChangeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, selGroupNode;
	int TAC_max_num_changes;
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
	TAC_max_num_changes = Manage_Get_Max_Fishery_Param(bm, TAC_num_changes_id ) + 1;


	/** Allocate the storage to hold the information on the TAC change */
	TACchange = AllocInit4DArrayDouble ( 3, TAC_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );

	/* Now load the data */
	readChangeFishedGroupsXML(bm, selGroupNode, "TACchange", TAC_num_changes_id, TACchange);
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
