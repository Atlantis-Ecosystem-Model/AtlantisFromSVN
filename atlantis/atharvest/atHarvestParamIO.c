
/**
 *	\file
 *	\brief Functions to load the harvest parameters from the harvest.xml input document.
 *	Created: 30-06-2009 Bec Gorton CSIRO 2009
 *
 *
 *	14-07-2009 Bec Gorton
 *	Added the readFishingFlagValues, readFisheryCatchTimeXML and readFisheryScenarioFlags functions.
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

#define numFisheryParams 35
#define numGroupFisheryParams 34

SpeciesParamStruct FisheryParamsArray[numFisheryParams] = {

		/** Fishery Flags */
		{"FisheryActive", fisheriesflagactive_id, integer_check, 1.0},
		{"FisheryDemersal", flagdempelfishery_id, binary_check, 1.0}, // TODO: Read this is from the fishery definition file.
		{"FisheryEffortModel", flageffortmodel_id, integer_check, 1.0},
		{"ExploratoryFishingDone", flagexplore_id, integer_check, 1.0},
		{"EffortDrop", flagdropEFF_id, integer_check, 1.0},
		{"SelectivityCurve", selcurve_id, integer_check, 1.0},

		{"FisheryStart", tStart_id, no_checking, 1.0},
		{"FisheryEnd", tEnd_id, no_checking, 1.0},
		{"FisheryDemersal", flagdempelfishery_id, binary_check, 1.0},
		{"FisheryEffortModel", flageffortmodel_id, integer_check, 1.0},
		{"ExploratoryFishingDone", flagexplore_id, binary_check, 1.0},
		{"EffortDrop", flagdropEFF_id, binary_check, 1.0},
		{"EffortCaps", cap_id, no_checking, 86400.0},

		{"SelectivityChangeFlag", flagchangeSEL_id, binary_check, 1.0},
		{"CoverageChangeFlag", flagchangeP_id, binary_check, 1.0},
		{"SweptAreaChangeFlag", flagchangeSWEPT_id, binary_check, 1.0},
		{"MaxSeaFloorDepth", maxFCdepth_id, no_checking, 1.0},

		{"LogisticSelCurveB", sel_b_id, no_checking, 1.0},
		{"LogisticSelCurveInflectionPoint", sel_lsm_id, no_checking, 1.0},

		{"CurveSpread", sel_normsigma_id, no_checking, 1.0},
		{"ModalLength", sel_normlsm_id, no_checking, 1.0},
		{"LognormalCurveSpread", sel_lognormsigma_id, no_checking, 1.0},

		{"LognormalCurveModalLength", sel_lognormlsm_id, no_checking, 1.0},
		{"GammaCurveSpread", sel_gammasigma_id, no_checking, 1.0},
		{"GammaCurveModalLength", sel_gammasigma_id, no_checking, 1.0},
		{"sel_gammasigma_id", sel_gammalsm_id, no_checking, 1.0},
		{"sel_bisigma_id", sel_bisigma_id, no_checking, 1.0},
		{"BimodalCurveLeftModalLength", sel_bilsm1_id, no_checking, 1.0},
		{"BimodalCurveRightModalLength", sel_bilsm2_id, no_checking, 1.0}


		//	createHarvestParamXML(bm, fp, selGroupNode, sel_b_id, "LogisticSelCurveB", "sel_b$", "Logistic selectivity curve parameters - the b parameter", "", FLOAT, "0.0 - 0.2");
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_lsm_id, "LogisticSelCurveInflectionPoint", "sel_lsm$", "Inflexion point of the logistic selectivity curve", "", FLOAT, "0.0 - 40.0");
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_normsigma_id, "CurveSpread", "sel_normsigma$", "Measure of spread of normal selectivity curve", "", FLOAT, "0.0 - 70.0");
		//
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_normlsm_id, "ModalLength", "sel_normlsm$", "Modal length of the normal selectivity curve", "", FLOAT, "0.0 - 100.0");
		//
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_lognormsigma_id, "LognormalCurveSpread", "sel_lognormsigma$", "Measure of spread of lognormal selectivity curve", "", FLOAT, "0.0");
		//
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_lognormlsm_id, "LognormalCurveModalLength", "sel_lognormlsm$", "Modal length of the lognormal selectivity curve", "", FLOAT, "0.0");
		//
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_gammasigma_id, "GammaCurveSpread", "sel_gammasigma$", "Measure of spread of gamma selectivity curve", "", FLOAT, "0.0 - 400.0");
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_gammalsm_id, "GammaCurveModalLength", "sel_gammalsm$", "Modal length of the gamma selectivity curvee", "", FLOAT, "0.0 - 120.0");
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_bisigma_id, "biModalCurveSpread", "sel_bisigma$", "Measure of spread of bi-modal 'normal' selectivity curve", "", FLOAT, "0.0");
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_bilsm1_id, "BimodalCurveLeftModalLength", "sel_bilsm1$", "Leftside modal length of the bimodal 'normal' selectivity curve", "", FLOAT, "0.0");
		//	createHarvestParamXML(bm, fp, selGroupNode, sel_bilsm2_id, "BimodalCurveRightModalLength", "sel_bilsm2$", "Rightside modal length of the bimodal 'normal' selectivity curve", "", FLOAT, "0.0");



};

SpeciesParamStruct FisheryGroupParamsArray[numGroupFisheryParams] = {

		/** Fishery Flags */
		{"GroupHabitat", flaghabitat_id, binary_check, 1.0},
		{"GroupDiscard", flagdiscard_id, integer_check, 1.0},
		{"GroupEscapement", flagescapement_id, integer_check, 1.0},

		{"GroupImposeCatch", flagimposecatch_id, integer_check, 1.0},
		{"GroupCatchTimeSeries", flagF_id, integer_check, 1.0},
		{"GroupSelectivity", sel_id, proportion_check, 1.0},
		{"GroupCatchabilityChangesFlag", flagQchange_id, binary_check, 1.0},
		{"GroupMortalityChangesFlag", flagFchange_id, binary_check, 1.0},
		{"GroupDiscardingChangesFlag", flagchangeDISCRD_id, binary_check, 1.0},
		{"GroupCatchability", q_id, no_checking, 1.0},
		{"GroupFisheryStartDay", imposecatchstart_id, integer_check, 1.0},
		{"GroupFisheryEndDay", imposecatchend_id, integer_check, 1.0},


		{"CatchReportingScale", FC_reportscale_id ,no_checking, 1.0},
		{"ForcedFishingMortality", mFC_id, no_checking, 1.0},
		{"ForcedFishingAgeClass", mFC_start_age_id, integer_check, 1.0},
		{"GroupSelectivity", sel_id, no_checking, 1.0},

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
		printf("array[index].paramID = %d, array[index].tag = %s\n", array[index].paramID, array[index].tag);
		if(array[index].paramID == paramID)
			return index;
	}

	quit("getFisheryParamIndex - paramID %d is not recognised\n", paramID);
	return -1;
}

void readFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID){
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	int index;

	index = getFisheryParamIndex(FisheryParamsArray, numFisheryParams, paramID);
	printf("Read fisheries parameters '%s'\n", FisheryParamsArray[index].tag);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, FisheryParamsArray[index].tag);

	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
		 bm->FISHERYprms[fisheryIndex][paramID] = getFisheriesNodeValue(attributeGroup, index, fisheryIndex, FisheryParamsArray);
	}
}


void readGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID){
	int guild;
	xmlNodePtr attributeGroup;
	int index;
	FPTYPE *values = 0;
	int b;

	index = getFisheryParamIndex(FisheryGroupParamsArray, numGroupFisheryParams, paramID);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryGroupParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("readGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, FisheryGroupParamsArray[index].tag);

	printf("Read fisheries groups parameters %s\n", FisheryGroupParamsArray[index].tag);

	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isImpacted == TRUE){

			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_GROUP_ATTRIBUTE,
					attributeGroup,
					FisheryGroupParamsArray[index].checkType,
					FunctGroupArray[guild].groupCode, &values, bm->K_num_fisheries);

			for (b = 0; b < bm->K_num_fisheries; b++) {
				bm->SP_FISHERYprms[guild][b][paramID] = values[b];
			}
			free(values);
		}
	}
}

/**
 * will only read in values for the impacted and age structured groups.
 *
 *
 */
void readAgeStructuredGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID){
	int guild;
	xmlNodePtr attributeGroup;
	int index;
	FPTYPE *values = 0;
	int b;

	index = getFisheryParamIndex(FisheryGroupParamsArray, numGroupFisheryParams, paramID);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryGroupParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("readGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, FisheryGroupParamsArray[index].tag);

	printf("Read fisheries groups parameters %s\n", FisheryGroupParamsArray[index].tag);

	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isImpacted == TRUE &&
				(FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)){

			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_GROUP_ATTRIBUTE,
					attributeGroup,
					FisheryGroupParamsArray[index].checkType,
					FunctGroupArray[guild].groupCode, &values, bm->K_num_fisheries);

			for (b = 0; b < bm->K_num_fisheries; b++) {
				bm->SP_FISHERYprms[guild][b][paramID] = values[b];
			}
			free(values);
		}
	}
}


/**
 * Read integer data into the given array.
 *
 */
void readFisheryParamXMLInt(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, int **targetArray, int size){
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFisheryGroupParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	printf("Read fisheries groups parameters %s\n", paramName);

	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE,
				attributeGroup,
				checkType,
				FisheryArray[fisheryIndex].fisheryCode, &values, size);

		for (b = 0; b < size; b++){
			targetArray[fisheryIndex][b] = (int)values[b];
		}
		free(values);
	}
}



/**
 * Read integer data into the given array.
 *
 */
void readFisheryParamXMLFloat(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, FPTYPE **targetArray, int size){
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFisheryGroupParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	printf("Read fisheries groups parameters %s\n", paramName);

	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE,
				attributeGroup,
				checkType,
				FisheryArray[fisheryIndex].fisheryCode, &values, size);

		for (b = 0; b < size; b++){
			targetArray[fisheryIndex][b] = values[b];
		}
		free(values);
	}
}


void readFisheryAgeDistrubutionXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, FPTYPE ***arrayPtr){
	int guild, fisheryIndex, cohort;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFisheryAgeDistrubutionXML - %s/%s attribute group not found.\n", parent->name, paramName);

	printf("Read fisheries groups parameters %s\n", paramName);

	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == AGE_STRUCTURED){

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE,
				attributeGroup,
				checkType,
				FunctGroupArray[guild].groupCode, &values, bm->K_num_fisheries);

		   for ( fisheryIndex=0; fisheryIndex<bm->K_num_fisheries; fisheryIndex++ )
				for ( cohort=0; cohort < FunctGroupArray[guild].numCohorts; cohort++ )
					arrayPtr[fisheryIndex][guild][cohort] = values[cohort];
		}
	}
}


void readGroupCohortFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, double ***targetArray){
	int guild;
	xmlNodePtr attributeGroup, speciesNode;
	FPTYPE *values = 0;
	int b, cohort;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	if(verbose > 1)
		printf("Read fisheries groups parameters %s\n", paramName);

	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isImpacted == TRUE){
			speciesNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FunctGroupArray[guild].groupCode);
			if (speciesNode == NULL)
					quit("readGroupCohortFisheryParamXML - %s/%s attribute group not found.\n", paramName, FunctGroupArray[guild].groupCode);

			for(cohort = 0; cohort < 2; cohort++){
				readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE,
						speciesNode,
						no_checking,
						cohortStrings[cohort], &values, bm->K_num_fisheries);

				for (b = 0; b < bm->K_num_fisheries; b++) {
					targetArray[guild][b][cohort] = values[b];
				}
				free(values);
			}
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
	readFisheryParamXML(bm, attributeGroupNode, tStart_id);
	readFisheryParamXML(bm, attributeGroupNode, tEnd_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagfish_id);
	readGroupFisheryParamXML(bm, attributeGroupNode, flaghabitat_id);

	readFisheryParamXML(bm, attributeGroupNode, flagdempelfishery_id);
	readFisheryParamXML(bm, attributeGroupNode, flageffortmodel_id);

	bm->dynanyway = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "dynanyway");

	readFisheryParamXML(bm, attributeGroupNode, flagexplore_id);
	readFisheryParamXML(bm, attributeGroupNode, flagdropEFF_id);
	readFisheryParamXML(bm, attributeGroupNode, selcurve_id);

	readGroupFisheryParamXML(bm, attributeGroupNode, flagdiscard_id);
	readGroupFisheryParamXML(bm, attributeGroupNode, flagescapement_id);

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
	readGroupFisheryParamXML(bm, attributeGroupNode, flagimposecatch_id);
	readGroupFisheryParamXML(bm, attributeGroupNode, flagF_id);

}

void readFisheryScenarioFlags(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fishing_Scenario_Flags");

	readFisheryParamXML(bm, attributeGroupNode, flagchangeSEL_id);
	readFisheryParamXML(bm, attributeGroupNode, flagchangeP_id);
	readFisheryParamXML(bm, attributeGroupNode, flagchangeSWEPT_id);

	readGroupFisheryParamXML(bm, attributeGroupNode, flagQchange_id);
	readGroupFisheryParamXML(bm, attributeGroupNode, flagFchange_id);
	readGroupFisheryParamXML(bm, attributeGroupNode, flagchangeDISCRD_id);

	bm->atHarvestModule->k_mismatch = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_mismatch");

	readFisheryParamXMLInt(bm, attributeGroupNode, "FisheryTargetSpecies", binary_check, bm->FISHERYtarget, bm->K_num_tot_sp);
	readFisheryParamXMLInt(bm, attributeGroupNode, "FisheryTargetSpecies", binary_check, bm->FISHERYtarget, bm->K_num_tot_sp);

	readFisheryAgeDistrubutionXML(bm, attributeGroupNode, "CatchAgeDistributions", proportion_check, bm->CatchTS_agedistrib);

	bm->highgrade_thresh = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "highgrade_thresh");
	readGroupFisheryParamXML(bm, attributeGroupNode, q_id);
}


/**
 * General Vessel Characteristics
 *
 */
void readGeneralVesselCharateristics(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "General_Vessel_Characteristics");

	bm->Speed_boat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Speed_boat");
	bm->Speed_recboat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Speed_recboat");
	bm->KDEP_fishery = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KDEP_fishery");
}


/*
 * Fisheries habitat association.
 */
void readFisheryHabitat(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr childGroupingNode;
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fishery_Habitat");
	readFisheryParamXMLInt(bm, attributeGroupNode, "FisheryHabitats", binary_check, bm->FC_HABITATlike, bm->K_num_cover_types);

	//TODO possibly should be in management */
	readFisheryParamXML(bm, attributeGroupNode, maxFCdepth_id);

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Habitat_Patchiness");
	bm->atHarvestModule->k_pattern = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "k_pattern");
	bm->atHarvestModule->k_patches = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "k_patches");
	readFisheryParamXMLFloat(bm, childGroupingNode, "BoxHabitatProportion", no_checking, bm->atHarvestModule->k_cover, bm->nbox);
}


/*
 * Fisheries time values.
 */
void readFisheryTimeValues(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fishery_Times");

	readGroupFisheryParamXML(bm, groupingNode, imposecatchstart_id);
	readGroupFisheryParamXML(bm, groupingNode, imposecatchend_id);
}

/*
 * Fisheries reporting
 */
void readCatchReportingValues(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Catch_Reporting");
	readGroupFisheryParamXML(bm, groupingNode, FC_reportscale_id);
}


/*
 * Fishing mortality
 */
void readFishingMortalityXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fishing_Mortality");
	readGroupFisheryParamXML(bm, groupingNode, mFC_id);
	readAgeStructuredGroupFisheryParamXML(bm, groupingNode, mFC_start_age_id);

}

/*
 * Fishing selectivity
 */
void readFishingSelectivityXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr selGroupNode;
	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fishing_Selectivity");

	readGroupFisheryParamXML(bm, groupingNode, sel_id);
	readGroupCohortFisheryParamXML(bm, groupingNode, "ConstantAgeGroupSelectivity", bm->atHarvestModule->selectivity);

	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Selectivity_Curve");

	readFisheryParamXML(bm, selGroupNode, sel_b_id);
	readFisheryParamXML(bm, selGroupNode, sel_lsm_id);
	readFisheryParamXML(bm, selGroupNode, sel_normsigma_id);
	readFisheryParamXML(bm, selGroupNode, sel_normlsm_id);
	readFisheryParamXML(bm, selGroupNode, sel_lognormsigma_id);
	readFisheryParamXML(bm, selGroupNode, sel_lognormlsm_id);
	readFisheryParamXML(bm, selGroupNode, sel_gammasigma_id);
	readFisheryParamXML(bm, selGroupNode, sel_gammalsm_id);
	readFisheryParamXML(bm, selGroupNode, sel_bisigma_id);
	readFisheryParamXML(bm, selGroupNode, sel_bilsm1_id);
	readFisheryParamXML(bm, selGroupNode, sel_bilsm2_id);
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
	readFisheryScenarioFlags(bm, inputDoc->children);
	readGeneralVesselCharateristics(bm, inputDoc->children);
	readFisheryHabitat(bm, inputDoc->children);
	readFisheryTimeValues(bm, inputDoc->children);
	readCatchReportingValues(bm, inputDoc->children);
	readFishingMortalityXML(bm, inputDoc->children);
	readFishingSelectivityXML(bm, inputDoc->children);


	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	quit("");
	return TRUE;
}

