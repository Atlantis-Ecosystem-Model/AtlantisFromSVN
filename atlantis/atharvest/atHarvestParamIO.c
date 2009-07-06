
/**
 *	\file
 *	\brief Functions to load the harvest parameters from the harvest.xml input document.
 *	Created: 30-06-2009 Bec Gorton CSIRO 2009
 *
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
#include <atHarvest.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#define numFisheryParams 6
#define numGroupFisheryParams 34

SpeciesParamStruct FisheryParamsArray[numFisheryParams] = {

		/** Fishery Flags */
		{"FisheryActive", fisheriesflagactive_id, integer_check, 1.0},
		{"FisheryDemersal", flagdempelfishery_id, binary_check, 1.0}, // TODO: Read this is from the fishery definition file.
		{"FisheryEffortModel", flageffortmodel_id, integer_check, 1.0},
		{"ExploratoryFishingDone", flagexplore_id, integer_check, 1.0},
		{"EffortDrop", flagdropEFF_id, integer_check, 1.0},
		{"SelectivityCurve", selcurve_id, integer_check, 1.0}
};


SpeciesParamStruct FisheryGroupParamsArray[numFisheryParams] = {

		/** Fishery Flags */
		{"GroupHabitat", flaghabitat_id, binary_check, 1.0},
		{"GroupDiscard", flagdiscard_id, integer_check, 1.0},
		{"GroupEscapement", flagescapement_id, integer_check, 1.0},

		{"GroupImposeCatch", flagimposecatch_id, integer_check, 1.0},
		{"GroupCatchTimeSeries", flagF_id, integer_check, 1.0},

};


//
//
//{"FLAG_GROUP_SEL",				"sel_",				"^sel_.*[^dv]$",		sel_id,					proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_FLAGQCHANGE",		"flagQchange_",		"^flagQchange_",		flagQchange_id,			binary_check,		END,	TRUE},
//   {"FLAG_GROUP_Q_CHANGES",		"_q_changes",		"_q_changes$",			Q_num_changes_id,		no_checking,		START,	TRUE},
//   {"FLAG_GROUP_Q",				"q_",				"^q_",					q_id,					proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_MFC_STARTAGE",		"_mFC_startage",	"_mFC_startage$",		mFC_start_age_id,		no_checking,		START,	FALSE},
//   {"FLAG_GROUP_MFC_CHANGES",		"_mFC_changes",		"_mFC_changes$",		mFC_num_changes_id,		no_checking,		START,	TRUE},
//   {"FLAG_GROUP_MFC",				"mFC_",				"^mFC_",				mFC_id,					proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_FLAGFCHANGE",		"flagFchange_",		"^flagFchange_",		flagFchange_id,			binary_check,		END,	TRUE},
//   {"FLAG_GROUP_FLAGHABITAT",		"flaghabitat_",		"^flaghabitat_",		flaghabitat_id,			binary_check,		END,	TRUE},
//   {"FLAG_GROUP_FLAGESCAPEMENT",	"flagescapement_",	"^flagescapement_",		flagescapement_id,		integer_check,		END,	TRUE},
//   {"FLAG_GROUP_FLAGF",			"flagF_",			"^flagF_",				flagF_id,				integer_check,		END,	TRUE},
//   {"FLAG_GROUP_KA_ESCAPE",		"Ka_escape_",		"^Ka_escape_",			Ka_escape_id,			proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_KB_ESCAPE",		"Kb_escape_",		"^Kb_escape_",			Kb_escape_id,			proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_FLAGDISCARD",		"flagdiscard_",		"^flagdiscard_",		flagdiscard_id,			integer_check,		END,	TRUE},
//   {"FLAG_GROUP_FLAGCHANGEDISCRD",	"flagchangeDISCRD_","^flagchangeDISCRD_",	flagchangeDISCRD_id,	binary_check,		END,	TRUE},
//   {"FLAG_GROUP_DISCARD_CHANGES",	"_discard_changes",	"_discard_changes$",	DISCRD_num_changes_id,	no_checking,		START,	TRUE},
//   {"FLAG_GROUP_FFCDR",			"FFCDR_",			"^FFCDR_[A-Z]{2,3}$",	FFCDR_id,				proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_FC_THRESH",		"FC_thresh_",		"^FC_thresh_",			FC_thresh_id,			no_checking,		END,	TRUE},
//   {"FLAG_GROUP_FC_HIGH_THRESH",	"FC_high_thresh_",	"^FC_high_thresh_",		FC_high_thresh_id,		no_checking,		END,	TRUE},
//   {"FLAG_GROUP_FCTHRESHLI",		"FCthreshli_",		"^FCthreshli_",			FCthreshli_id,			no_checking,		END,	FALSE},
//   {"FLAG_GROUP_K_RETAIN",			"k_retain_",		"^k_retain_",			k_retain_id,			no_checking,		END,	FALSE},
//   {"FLAG_GROUP_INCIDMORT",		"incidmort_",		"^incidmort_",			incidmort_id,			no_checking,		END,	FALSE},
//   {"FLAG_GROUP_K_WASTE",			"k_waste_",			"^k_waste_",			k_waste_id,				no_checking,		END,	FALSE},
//   {"FLAG_GROUP_P_ESCAPE",			"p_escape_",		"^p_escape_",			p_escape_id,			proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_TAC_CHANGES",		"_TAC_changes",		"_TAC_changes$",		TAC_num_changes_id,		no_checking,		START,	TRUE},
//   {"FLAG_GROUP_FLAGIMPOSECATCH",	"flagimposecatch_",	"^flagimposecatch_",	flagimposecatch_id,		integer_check,		END,	TRUE},
//   {"FLAG_GROUP_IMPOSECATCHSTART",	"imposecatchstart_","^imposecatchstart_",	imposecatchstart_id,	integer_check,		END,	TRUE},
//   {"FLAG_GROUP_IMPOSECATCHEND",	"imposecatchend_",	"^imposecatchend_",		imposecatchend_id,		integer_check,		END,	TRUE},
//   {"FLAG_GROUP_REPORTSCALE",		"reportscale_",		"^reportscale_",		FC_reportscale_id,		no_checking,		END,	TRUE},
//   {"FLAG_GROUP_TRIPLIMIT",		"TripLimit_",		"^TripLimit_",			trip_lim_id,			no_checking,		END,	TRUE},
//   {"FLAG_GROUP_CO_SP_CATCH",		"co_sp_catch_",		"^co_sp_catch_",		co_sp_catch_id,			no_checking,		END,	TRUE},
//   {"FLAG_GROUP_CO_SP_CATCH2",		"co_sp_catch2_",	"^co_sp_catch2_",		co_sp_catch2_id,		no_checking,		END,	TRUE},
//   {"FLAG_GROUP_PROP_SPAWN_CLOSE",	"prop_spawn_close_","^prop_spawn_close_",	prop_spawn_close_id,	proportion_check,	END,	TRUE},
//   {"FLAG_GROUP_TAC",				"TAC_",				"^TAC_[A-Z]{2,3}$",		TAC_id,					no_checking,		END,	TRUE}
//

double getFisheriesNodeValue(xmlNodePtr parent, int paramID, int fisheryIndex, SpeciesParamStruct *paramStruct) {

	double value;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[fisheryIndex].fisheryCode);

	if (attributeNode == NULL)
		quit("Error: Cannot find fishery parameter %s/%s.\n", paramStruct[paramID].tag, FisheryArray[fisheryIndex].fisheryCode);

	/* Sucessfully found parameter - convert to FPTYPE, check and return.*/
	value = getAtlantisNodeValueDouble(ATLANTIS_ATTRIBUTE, attributeNode) / paramStruct[paramID].divider;

	if (verbose > 1)
		printf("Fishery parameter: %s = %e\n", FisheryArray[fisheryIndex].fisheryCode, value);

	valueCheck(FisheryArray[fisheryIndex].fisheryCode, value, paramStruct[paramID].checkType);

	return value;
}

int getFisheryParamIndex(SpeciesParamStruct array[], int size, int paramID){
	int index;

	for(index = 0; index < size; index++){
		if(array[index].paramID == paramID)
			return index;
	}
	return -1;
}

void readFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID){
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	int index;

	index = getFisheryParamIndex(FisheryParamsArray, numFisheryParams, paramID);
	printf("Read fisheries parameters %s\n", FisheryParamsArray[index].tag);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, FisheryParamsArray[index].tag);



	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
		 bm->FISHERYprms[fisheryIndex][paramID] = getFisheriesNodeValue(attributeGroup, index, fisheryIndex, FisheryParamsArray);
	}
}


void readFisheryGroupParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID){
	int guild;
	xmlNodePtr attributeGroup;
	int index;
	FPTYPE *values = 0;
	int b;

	index = getFisheryParamIndex(FisheryGroupParamsArray, numGroupFisheryParams, paramID);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryGroupParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("readFisheryGroupParamXML - %s/%s attribute group not found.\n", parent->name, FisheryGroupParamsArray[index].tag);

	printf("Read fisheries groups parameters %s\n", FisheryGroupParamsArray[index].tag);

	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isImpacted == TRUE){

			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_GROUP_ATTRIBUTE,
					attributeGroup,
					FisheryGroupParamsArray[index].checkType,
					FunctGroupArray[guild].groupCode, &values, bm->K_num_fisheries);

			for (b = 0; b < bm->K_num_fisheries; b++) {
				bm->SP_FISHERYprms[guild][b][paramID] = values[b];
				//printf("bm->SP_FISHERYprms[%d][%d][paramID] = %e\n", guild, b, bm->SP_FISHERYprms[guild][b][paramID]);
			}
			free(values);
		}
	}


}

/**
 * \brief Read in the fishery flag paremeters from the input file.
 *
 */
void readFishingFlagValues(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fishing_Flags");
	if (attributeGroupNode == NULL)
		quit("Fishing_Flags attribute group not found.\n");

	readFisheryParamXML(bm, attributeGroupNode, fisheriesflagactive_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagfish_id);
	readFisheryGroupParamXML(bm, attributeGroupNode, flaghabitat_id);

	readFisheryParamXML(bm, attributeGroupNode, flagdempelfishery_id);
	readFisheryParamXML(bm, attributeGroupNode, flageffortmodel_id);

	bm->dynanyway = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "dynanyway");

	readFisheryParamXML(bm, attributeGroupNode, flagexplore_id);
	readFisheryParamXML(bm, attributeGroupNode, flagdropEFF_id);
	readFisheryParamXML(bm, attributeGroupNode, selcurve_id);


	readFisheryGroupParamXML(bm, attributeGroupNode, flagdiscard_id);
	readFisheryGroupParamXML(bm, attributeGroupNode, flagescapement_id);

	readSpeciesParamValues(bm, attributeGroupNode, access_thru_wc_id);

}


/**
 * \brief Read in the physical limitation input parameters.
 *
 */
void readFisheryCatchTimeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Catch_Time");
	if (attributeGroupNode == NULL)
		quit("Catch_Time attribute group not found.\n");

	//flagimposeglobal =  (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagimposeglobal");
	//createNode(fp, groupingNode, "flagimposeglobal", "Fisheries catch time series used. This flag indicates whether generally there is:\n 0 = no imposed catch,\n 1 = imposed catch matches global biomass distribution,\n 2 = imposed catch is spatially explicit,\n 3 = imposed catch is spatially explicit but will 'steal' from the stock if can't fill local catch,\n 4 = imposed catch is spatially explicit but will from adjacent cells only if cant'y fill local catch time series", "");
	readFisheryGroupParamXML(bm, attributeGroupNode, flagimposecatch_id);
	readFisheryGroupParamXML(bm, attributeGroupNode, flagF_id);

}

/**************************************************************************//**
 *	This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to biology input XML file.
 *
 *****************************************************************************/
int readModelHarvestParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;

	inputDoc = xmlReadFile(filename, NULL, 0);

	readFishingFlagValues(bm, inputDoc->children);
	readFisheryCatchTimeXML(bm, inputDoc->children);

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();

	//quit("");
	return TRUE;
}

