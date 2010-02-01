/**
 * \ingroup atHarvestLib
 *	\file
 *	\brief Functions to load the harvest parameters from the harvest.xml input document.
 *	Created: 30-06-2009 Bec Gorton CSIRO 2009
 *
 *
 *	<b>Revisions</b>
 *	14-07-2009 Bec Gorton
 *	Added the readFishingFlagValues, readFisheryCatchTimeXML and readFisheryScenarioFlags functions.
 *
 *	28-10-2009 Bec Gorton
 *	Finished the code to read in the harvest parameters from the new XML file. Will need to streamline code
 *	once i have finsihed updating the other modules. There might be a number of functions that are only used a single time.
 *
 */

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <atHarvest.h>
#include <atManageLib.h>
#include "convertXML.h"
#include "atFisheryXMLUtil.h"



/**
 * Variables that are global to the atHarvest Lib. See atHarvest.h for the full list.
 */
FPTYPE KDEP_fishery;	/* Depth fishery gear penetrates into sediment */

/**
 * Private variables.
 *
 */
static int  knife_curve;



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

void readVertebrateGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
	int guild;
	xmlNodePtr attributeGroup;
	int index;
	FPTYPE *values = 0;
	int b;

	index = getFisheryParamIndex(FisheryGroupParamsArray, numGroupFisheryParams, paramID);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryGroupParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("readVertebrateGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, FisheryGroupParamsArray[index].tag);

	printf("Read vertebrate groups parameters %s\n", FisheryGroupParamsArray[index].tag);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FisheryGroupParamsArray[index].checkType,
					FunctGroupArray[guild].groupCode,
					&values, bm->K_num_fisheries);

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
void readAgeStructuredGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
	int guild;
	xmlNodePtr attributeGroup;
	int index;
	FPTYPE *values = 0;
	int b;

	index = getFisheryParamIndex(FisheryGroupParamsArray, numGroupFisheryParams, paramID);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryGroupParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("readImpactedGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, FisheryGroupParamsArray[index].tag);

	printf("Read fisheries groups parameters %s\n", FisheryGroupParamsArray[index].tag);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isImpacted == TRUE && FunctGroupArray[guild].groupType == AGE_STRUCTURED){

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FisheryGroupParamsArray[index].checkType, FunctGroupArray[guild].groupCode,
					&values, bm->K_num_fisheries);

			for (b = 0; b < bm->K_num_fisheries; b++) {
				bm->SP_FISHERYprms[guild][b][paramID] = values[b];
			}
			free(values);
		}
	}
}


void readFisheryAgeDistrubutionXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, FPTYPE ***arrayPtr) {
	int guild, fisheryIndex, cohort;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFisheryAgeDistrubutionXML - %s/%s attribute group not found.\n", parent->name, paramName);

	printf("Read fisheries groups parameters %s\n", paramName);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == AGE_STRUCTURED) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, checkType, FunctGroupArray[guild].groupCode, &values, bm->K_num_fisheries);

			for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++)
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++)
					arrayPtr[fisheryIndex][guild][cohort] = values[cohort];

			free(values);
		}
	}
}

void readGroupAgeGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int checkType, char *paramName, double ***targetArray) {
	int guild;
	xmlNodePtr attributeGroup, speciesNode;
	FPTYPE *values = 0;
	int b, cohort;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readImpactedGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	if (verbose > 1)
		printf("Read fisheries groups parameters %s\n", paramName);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			speciesNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FunctGroupArray[guild].groupCode);
			if (speciesNode == NULL)
				quit("readGroupAgeGroupFisheryParamXML - %s/%s attribute group not found.\n", paramName, FunctGroupArray[guild].groupCode);

			for (cohort = 0; cohort < 2; cohort++) {
				readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, checkType, cohortStrings[cohort], &values, bm->K_num_fisheries);

				for (b = 0; b < bm->K_num_fisheries; b++) {
					targetArray[guild][b][cohort] = values[b];
				}
				free(values);
			}
		}
	}
}

void readAgeGroupConstantDiscardingXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName) {
	int guild;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b, cohort;
	int isA = strcmp(paramName, "AgeGroupConstantDiscardingA");

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readAgeGroupConstantDiscardingXML - %s/%s attribute group not found.\n", parent->name, paramName);

	if (verbose > 1)
		printf("Read fisheries groups parameters %s\n", paramName);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, no_checking, FunctGroupArray[guild].groupCode, &values,
					FunctGroupArray[guild].numCohorts);

			for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
				for (b = 0; b < bm->K_num_fisheries; b++) {

					if (bm->SP_FISHERYprms[guild][b][FC_case_id] == 0 && isA == 0) {
						FFCDR[guild][b][cohort] = values[cohort];
					}
					if (bm->SP_FISHERYprms[guild][b][FC_case_id] == 1 && isA > 0) {
						FFCDR[guild][b][cohort] = values[cohort];
					}
				}
			}

			free(values);
		} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			/* Only bother trying to read in data if this is group A. */
			if (isA == 0) {
				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, no_checking, FunctGroupArray[guild].groupCode, &values,
						FunctGroupArray[guild].numCohorts);

				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					for (b = 0; b < bm->K_num_fisheries; b++) {
						FFCDR[guild][b][cohort] = values[cohort];
					}
				}
				free(values);
			}
		}
	}
}

void readImpactedGroupParamXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int check_type, double **targetArray) {
	int guild;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readImpactedGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	if (verbose > 1)
		printf("Read fisheries groups parameters %s\n", paramName);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isImpacted == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, check_type, FunctGroupArray[guild].groupCode, &values, bm->K_num_tot_sp);

			for (b = 0; b < bm->K_num_tot_sp; b++) {
				targetArray[guild][b] = values[b];
			}
			free(values);
		}
	}
}


void readMPAXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, FPTYPE **targetArray) {
	xmlNodePtr attributeGroup;
	int fisheryIndex, b, flagF, index;
	FPTYPE *values = 0;
	int check_type = proportion_check;
	int isMPA = FALSE;

	if (strcmp(paramName, "CellMPAStatus") == 0)
		isMPA = TRUE;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	;
	if (attributeGroup == NULL)
		quit("readImpactedGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	if (verbose > 1)
		printf("Read fisheries groups parameters %s\n", paramName);

	/* Load simple fisheries specific MPA info */
	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		if (isMPA == TRUE) {

			/* Work out what sort of checking we should be using */
			flagF = 0;
			for (index = 0; index < bm->K_num_tot_sp; index++) {
				if(FunctGroupArray[index].isImpacted == TRUE){
					flagF += (int) (bm->SP_FISHERYprms[index][fisheryIndex][flagF_id]);
				}
			}
			if (flagF > 0)
				check_type = no_checking;
			else
				check_type = proportion_check;
		}

		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE, attributeGroup, check_type, FisheryArray[fisheryIndex].fisheryCode, &values, bm->nbox);

		for (b = 0; b < bm->nbox; b++) {
			/* Zoning for each box per fishery */
			targetArray[b][fisheryIndex] = values[b];
			if (isMPA == TRUE) {
				if (values[b] > 1.0)
					warn("MPA value for %s in box %d > 1.0 (this is ok if *fishing the line*, but otherwise may want to reset <= 1.0)\n",
							FisheryArray[fisheryIndex].fisheryCode, b);
			}
		}
		free(values);
	}
}

void readSelChangeXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int paramID) {

	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int fisheryIndex = -1;
	int counter, b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readSelChangeXML - %s/%s attribute group not found.\n", parent->name, paramName);


	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		counter = (int) bm->FISHERYprms[fisheryIndex][SEL_num_changes_id];

		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE, attributeGroup, no_checking, FisheryArray[fisheryIndex].fisheryCode, &values, counter);

		for (b = 0; b < counter; b++) {
			SELchange[fisheryIndex][b][paramID] = values[b];
		}
		free(values);
	}
}


void readChangeFishedGroupsXML(MSEBoxModel *bm, xmlNodePtr attributeGroup, char *paramName, int paramID, FPTYPE ****array) {
	xmlNodePtr groupNode;
	FPTYPE *values = 0;
	int counter, b, index, speciesIndex, i;
	int check = no_checking;
	char *paramStr[] =
		{ "ChangeStart", "ChangePeriod", "ChangeMult" };

	for (index = 0; index < 3; index++) {

		if (index == 0)
			check = integer_check;
		groupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroup, paramStr[index]);

		for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

			if(FunctGroupArray[speciesIndex].isImpacted == TRUE){
				counter = 1;
				for (i = 0; i < bm->K_num_fisheries; i++)
					counter = max ( counter,(int) bm->SP_FISHERYprms[speciesIndex][i][paramID] );

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, groupNode, no_checking, FunctGroupArray[speciesIndex].groupCode, &values, counter);

				for (i = 0; i < bm->K_num_fisheries; i++)
					for (b = 0; b < bm->SP_FISHERYprms[speciesIndex][i][Q_num_changes_id]; b++)
						array[speciesIndex][i][b][index] = values[b];

				free(values);
			}
		}
	}
}

void readDiscardChangeXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int paramID) {

	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int counter, b;
	int check = no_checking;
	int speciesIndex, i;

	if (paramID == start_id)
		check = integer_check;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readDiscardChangeXML - %s/%s attribute group not found.\n", parent->name, paramName);

	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

		if (FunctGroupArray[speciesIndex].isFished == TRUE) {
			// Get the speciesIndex
			counter = 1;
			for (i = 0; i < bm->K_num_fisheries; i++) {
				counter = max ( counter, (int)bm->SP_FISHERYprms[speciesIndex][i][DISCRD_num_changes_id] );
			}

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, check, FunctGroupArray[speciesIndex].groupCode, &values, counter);

			for (i = 0; i < bm->K_num_fisheries; i++)
				for (b = 0; b < bm->SP_FISHERYprms[speciesIndex][i][DISCRD_num_changes_id]; b++)
					DISCRDchange[speciesIndex][i][b][paramID] = values[b];
			free(values);
		}
	}
}

/**
 * \brief Read in the fishery flag paremeters from the input file.
 *
 */
void readFishingFlagValues(MSEBoxModel *bm, xmlNodePtr rootnode) {

	int i;
	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Flags");
	if (attributeGroupNode == NULL)
		quit("Fishing_Flags attribute group not found.\n");

	readFisheryParamXML(bm, attributeGroupNode, fisheriesflagactive_id);
	readFisheryParamXML(bm, attributeGroupNode, tStart_id);
	readFisheryParamXML(bm, attributeGroupNode, tEnd_id);
	readFisheryParamXML(bm, attributeGroupNode, start_manage_id);
	readFisheryParamXML(bm, attributeGroupNode, end_manage_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagfish_id);
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flaghabitat_id);

	readFisheryParamXML(bm, attributeGroupNode, flagdempelfishery_id);
	readFisheryParamXML(bm, attributeGroupNode, flageffortmodel_id);

	bm->dynanyway = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "dynanyway");

	readFisheryParamXML(bm, attributeGroupNode, flagexplore_id);
	readFisheryParamXML(bm, attributeGroupNode, flagdropEFF_id);
	readFisheryParamXML(bm, attributeGroupNode, selcurve_id);


	/* Get the knife curve value = this changes the type of checking done
	 * on the sel values
	 */
    knife_curve = 0;
    for ( i=0; i<bm->K_num_fisheries; i++ ){
        if ( bm->FISHERYprms[i][selcurve_id] == q_knife_id ){
            knife_curve++;
            break;
        }
    }


	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagdiscard_id);
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagescapement_id);

	readSpeciesParamValues(bm, attributeGroupNode, access_thru_wc_id);
}

/**
 * \brief Read in the physical limitation input parameters.
 *
 */
void readFisheryCatchTimeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Catch_Time");
	if (attributeGroupNode == NULL)
		quit("Catch_Time attribute group not found.\n");

	//flagimposeglobal =  (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagimposeglobal");
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagimposecatch_id);
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagF_id);

}

void readFisheryScenarioFlags(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Scenario_Flags");

	readFisheryParamXML(bm, attributeGroupNode, flagchangeSEL_id);
	readFisheryParamXML(bm, attributeGroupNode, flagchangeP_id);
	readFisheryParamXML(bm, attributeGroupNode, flagchangeSWEPT_id);

	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagQchange_id);
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagFchange_id);
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, flagchangeDISCRD_id);


	/* Reduction in effectiveness of gear due to mismatch in watercolumn of
	    gear and vertebrates */
	k_mismatch = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_mismatch");

	readFisheryParamXMLInt(bm, attributeGroupNode, "FisheryTargetSpecies", binary_check, bm->FISHERYtarget, bm->K_num_tot_sp);
	readFisheryParamXMLInt(bm, attributeGroupNode, "FisheryTargetSpecies", binary_check, bm->FISHERYtarget, bm->K_num_tot_sp);

	readFisheryAgeDistrubutionXML(bm, attributeGroupNode, "CatchAgeDistributions", proportion_check, bm->CatchTS_agedistrib);

	  /* Depth restrictions */
	bm->highgrade_thresh = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "highgrade_thresh");
	readImpactedGroupFisheryParamXML(bm, attributeGroupNode, q_id);
}

/**
 * General Vessel Characteristics
 *
 */
void readGeneralVesselCharateristics(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "General_Vessel_Characteristics");
	if (attributeGroupNode == NULL)
		quit("General_Vessel_Characteristics attribute group not found.\n");

	bm->Speed_boat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Speed_boat");
	bm->Speed_recboat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Speed_recboat");
	KDEP_fishery = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KDEP_fishery");
}

/*
 * Fisheries habitat association.
 */
void readFisheryHabitat(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr childGroupingNode;
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishery_Habitat");
	if (attributeGroupNode == NULL)
		quit("Fishery_Habitat attribute group not found.\n");

	readFisheryParamXMLInt(bm, attributeGroupNode, "FisheryHabitats", binary_check, bm->FC_HABITATlike, bm->K_num_cover_types);

	//TODO possibly should be in management */
	readFisheryParamXML(bm, attributeGroupNode, maxFCdepth_id);

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Habitat_Patchiness");
	if (childGroupingNode == NULL)
		quit("Habitat_Patchiness attribute group not found.\n");

	/* Habitat patchiness parameters for trawl mortality */
	k_pattern = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "k_pattern");
	k_patches = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "k_patches");
	readFisheryParamXMLFloat(bm, childGroupingNode, "BoxHabitatProportion", no_checking, k_cover, bm->nbox);
}

/*
 * Fisheries time values.
 */
void readFisheryTimeValues(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishery_Times");
	if (groupingNode == NULL)
		quit("Fishery_Times attribute group not found.\n");

	readImpactedGroupFisheryParamXML(bm, groupingNode, imposecatchstart_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, imposecatchend_id);
}

/*
 * Fisheries reporting
 */
void readCatchReportingValues(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Catch_Reporting");
	if (groupingNode == NULL)
		quit("Catch_Reporting attribute group not found.\n");

	readImpactedGroupFisheryParamXML(bm, groupingNode, FC_reportscale_id);
}

/*
 * Fishing mortality
 */
void readFishingMortalityXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Mortality");
	if (groupingNode == NULL)
		quit("Fishing_Mortality attribute group not found.\n");

	readImpactedGroupFisheryParamXML(bm, groupingNode, mFC_id);
	readAgeStructuredGroupFisheryParamXML(bm, groupingNode, mFC_start_age_id);

}

/*
 * Fishing selectivity
 */
void readFishingSelectivityXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr selGroupNode;
	xmlNodePtr groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Selectivity");
	if (groupingNode == NULL)
		quit("Fishing_Selectivity attribute group not found.\n");

	readImpactedGroupFisheryParamXML(bm, groupingNode, sel_id);

	/* The type of checking depends on the curve_knife value */
	if(knife_curve )
		readGroupAgeGroupFisheryParamXML(bm, groupingNode, no_checking, "ConstantAgeGroupSelectivity", selectivity);
	else
		readGroupAgeGroupFisheryParamXML(bm, groupingNode, proportion_check, "ConstantAgeGroupSelectivity", selectivity);

	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Selectivity_Curve");
	if (selGroupNode == NULL)
		quit("Selectivity_Curve attribute group not found.\n");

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

/*
 * Fishing Escapement
 */
void readFishingEscapmentXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Escapment");
	if (groupingNode == NULL)
		quit("Fishing_Escapment attribute group not found.\n");

	readImpactedGroupFisheryParamXML(bm, groupingNode, p_escape_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, Ka_escape_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, Kb_escape_id);
}

/*
 * Fishing Discarding
 */
void readFishingDiscardingXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, selGroupNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Discarding");
	if (groupingNode == NULL)
		quit("Fishing_Discarding attribute group not found.\n");

	/* Discarding parameters */
	bm->prop_within = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_within");
	bm->salethresh = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "salethresh");

	readFisheryParamXML(bm, groupingNode, maxsaleprice_id);

	readFisheryAgeDistrubutionXML(bm, groupingNode, "DiscardAgeDistributions", proportion_check, bm->DiscardTS_agedistrib);
	readImpactedGroupParamXML(bm, groupingNode, "ProportionDiscarding", proportion_check, bm->FCcocatch);

	readImpactedGroupFisheryParamXML(bm, groupingNode, FFCDR_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, FC_case_id);

	readAgeGroupConstantDiscardingXML(bm, groupingNode, "AgeGroupConstantDiscardingA");
	readAgeGroupConstantDiscardingXML(bm, groupingNode, "AgeGroupConstantDiscardingB");

	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Size_Based_Discarding");
	if (selGroupNode == NULL)
		quit("Fishing_Discarding/Size_Based_Discarding attribute group not found.\n");

	readAgeStructuredGroupFisheryParamXML(bm, selGroupNode, FCthreshli_id);
	readImpactedGroupFisheryParamXML(bm, selGroupNode, incidmort_id);
	readAgeStructuredGroupFisheryParamXML(bm, selGroupNode, k_retain_id);
	readAgeStructuredGroupFisheryParamXML(bm, selGroupNode, k_waste_id);

}

/*
 * Fishing gear
 */
void readFishingGearXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Gear");
	if (groupingNode == NULL)
		quit("Fishing_Gear attribute group not found.\n");

	readFisheryParamXML(bm, groupingNode, swept_area_id);

}

//
///*
// * Fishing Spatial Management
// */
//void readSpatialManagementXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
//	xmlNodePtr groupingNode;
//	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Spatial_Management");
//
//
//	readFisheryParamXML(bm, groupingNode, infringe_id);
//
//	readMPAXML(bm, groupingNode, "CellMPAStatus", bm->MPA);
//
//	readMPAXML(bm, groupingNode, "MPAEndangered", MPAendangered);
//	readMPAXML(bm, groupingNode, "MPAOverFished", bm->MPAoverfishedlist);
//
////	parseFile(
////		bm,	fp,
////		groupingNode,
////		"MPAEndangered",
////		"^MPAendangered",
////		"MPA's imposed when threatened groups trigger spatial management for the fishery. 1.0=fishing allowed, 0.0=no fishing allowed, fractions represent some fishing allowed.",
////		"",
////		FLOATARRAY, bm->nbox,
////		createFisheryXMLNodes,	MPAEndangeredXML);
////
////	parseFile(
////		bm,	fp,
////		groupingNode,
////		"MPAOverFished",
////		"^MPAoverfished",
////		"MPA imposed if a fished judged as overfished has TAC exceeded (like in US style management)",
////		"",
////		FLOATARRAY, bm->nbox,
////		createFishedSpeciesXMLNodes, MPAoverfishedXML);
//
//}


/*
 * Changes in fisheries over time.
 */
void readFisheryChangeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	int SEL_max_num_changes, Q_max_num_changes, SWEPT_max_num_changes, DISCRD_max_num_changes,
	P_max_num_changes, mFC_max_num_changes = 0;
	xmlNodePtr groupingNode, selGroupNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishery_Change");

	/* not sure about the grouping of these nodes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Selectivity_Change");

	readFisheryParamXML(bm, selGroupNode, SEL_num_changes_id);

	/* Get the max number of changes, allocate a big enough array and load the values */

	SEL_max_num_changes = 1;
	if ( bm->flagchangesel )
		SEL_max_num_changes = Manage_Get_Max_Fishery_Param(bm, SEL_num_changes_id ) + 1;

	SELchange = AllocInit3DArrayDouble ( 4, SEL_max_num_changes, bm->K_num_fisheries, 0.0 );

	/* not sure about the grouping of these nodes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Selectivity_Change");

	readSelChangeXML(bm, selGroupNode, "Start", start_id);
	readSelChangeXML(bm, selGroupNode, "NewCurve", selcurvechange_id);
	readSelChangeXML(bm, selGroupNode, "ConstantValueAddition", addlsm_id);
	readSelChangeXML(bm, selGroupNode, "SigmaValueAddition", addsigma_id);

	/* */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Coverage_Change");

	readFisheryParamXML(bm, selGroupNode, P_num_changes_id);

	P_max_num_changes = 1;
	if ( bm->flagchangep )
		P_max_num_changes = Manage_Get_Max_Fishery_Param(bm, P_num_changes_id ) + 1;

	Pchange = AllocInit3DArrayDouble ( 4, P_max_num_changes, bm->K_num_fisheries, 0.0 );

	readChangeXML(bm, selGroupNode, "Pchange", P_num_changes_id, Pchange);

	//readChangeXML(bm, selGroupNode, "Pchange", P_num_changes_id, Pchange);

	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Swept_change");

	readFisheryParamXML(bm, selGroupNode, SWEPT_num_changes_id);

	SWEPT_max_num_changes = 1;
	if ( bm->flagchangeswept )
		SWEPT_max_num_changes = Manage_Get_Max_Fishery_Param(bm, SWEPT_num_changes_id ) + 1;

	SWEPTchange =AllocInit3DArrayDouble( 4, SWEPT_max_num_changes, bm->K_num_fisheries, 0.0);

	readChangeXML(bm, selGroupNode, "SWEPTchange", SWEPT_num_changes_id, SWEPTchange);


	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Discard_Changes");

	readImpactedGroupFisheryParamXML(bm, selGroupNode, DISCRD_num_changes_id);

	/* Get the max number of discard changes so we can allocate the array */
	DISCRD_max_num_changes = 1;
	if ( bm->flagchangediscard )
		DISCRD_max_num_changes = Manage_Get_Max_Species_Fishery_Param(bm,DISCRD_num_changes_id)  + 1;

	DISCRDchange = AllocInit4DArrayDouble ( 4, DISCRD_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );


	readDiscardChangeXML(bm, selGroupNode, "Start", start_id);
	readDiscardChangeXML(bm, selGroupNode, "ChangeThreshMult", thresh_mult_id);
	readDiscardChangeXML(bm, selGroupNode, "RetainMult", retain_mult_id);
	readDiscardChangeXML(bm, selGroupNode, "DiscardMult", discard_mult_id);

	/* not sure about the grouping of these nodes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Catchability_Change");

	readImpactedGroupFisheryParamXML(bm, selGroupNode, Q_num_changes_id);
	readChangeFishedGroupsXML(bm, selGroupNode, "Qchange", Q_num_changes_id, Qchange);

	Q_max_num_changes = 1;
	if ( bm->flagchangeq )
		Q_max_num_changes = Manage_Get_Max_Species_Fishery_Param(bm, Q_num_changes_id) + 1;
	Qchange = AllocInit4DArrayDouble ( 3, Q_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );

	readChangeFishedGroupsXML(bm, selGroupNode, "Qchange", Q_num_changes_id, Qchange);

	/* not sure about the grouping of these nodes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Mortality_Change");
	readImpactedGroupFisheryParamXML(bm, selGroupNode, mFC_num_changes_id);

	/* Get the max number of mFC changes so we can allocate the array and load the values */
	mFC_max_num_changes = Manage_Get_Max_Species_Fishery_Param(bm, mFC_num_changes_id) + 1;
	mFCchange =  AllocInit4DArrayDouble ( 3, mFC_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );


	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Mortality_Change");
	readChangeFishedGroupsXML(bm, selGroupNode, "mFCchange", mFC_num_changes_id, mFCchange);


}

/**************************************************************************//**
 *	This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to biology input XML file.
 *
 *****************************************************************************/
int Read_Harvest_Parameters(MSEBoxModel *bm, char *filename) {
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
	readFishingEscapmentXML(bm, inputDoc->children);
	readFishingDiscardingXML(bm, inputDoc->children);
	readFishingGearXML(bm, inputDoc->children);

	readFisheryChangeXML(bm, inputDoc->children);

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;
}



