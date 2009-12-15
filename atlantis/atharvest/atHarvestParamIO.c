/**
 *	\file
 *	\brief Functions to load the harvest parameters from the harvest.xml input document.
 *	Created: 30-06-2009 Bec Gorton CSIRO 2009
 *
 *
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

#define numFisheryParams 73
#define numGroupFisheryParams 42

/**
 * Variables that are local to this file.
 *
 */
int  knife_curve;


SpeciesParamStruct FisheryParamsArray[numFisheryParams] =
	{

	/** Fishery Flags */
		{ "FisheryActive", fisheriesflagactive_id, integer_check, 1.0 },
		{ "FisheryDemersal", flagdempelfishery_id, binary_check, 1.0 }, // TODO: Read this is from the fishery definition file.
		{ "FisheryEffortModel", flageffortmodel_id, integer_check, 1.0 },
		{ "ExploratoryFishingDone", flagexplore_id, integer_check, 1.0 },
		{ "EffortDrop", flagdropEFF_id, integer_check, 1.0 },
		{ "SelectivityCurve", selcurve_id, integer_check, 1.0 },

		{ "FisheryStart", tStart_id, no_checking, 1.0 },
		{ "FisheryEnd", tEnd_id, no_checking, 1.0 },
		{ "FisheryManageStart", start_manage_id, no_checking, 1.0 },
		{ "FisheryManageEnd", end_manage_id, no_checking, 1.0 },
		{ "EffortCaps", cap_id, no_checking, 86400.0 },

		{ "SelectivityChangeFlag", flagchangeSEL_id, binary_check, 1.0 },
		{ "CoverageChangeFlag", flagchangeP_id, binary_check, 1.0 },
		{ "SweptAreaChangeFlag", flagchangeSWEPT_id, binary_check, 1.0 },
		{ "MaxSeaFloorDepth", maxFCdepth_id, no_checking, 1.0 },

		{ "LogisticSelCurveB", sel_b_id, no_checking, 1.0 },
		{ "LogisticSelCurveInflectionPoint", sel_lsm_id, no_checking, 1.0 },

		{ "CurveSpread", sel_normsigma_id, no_checking, 1.0 },
		{ "ModalLength", sel_normlsm_id, no_checking, 1.0 },
		{ "LognormalCurveSpread", sel_lognormsigma_id, no_checking, 1.0 },

		{ "LognormalCurveModalLength", sel_lognormlsm_id, no_checking, 1.0 },
		{ "GammaCurveSpread", sel_gammasigma_id, no_checking, 1.0 },
		{ "GammaCurveModalLength", sel_gammasigma_id, no_checking, 1.0 },
		{ "GammaCurveSpread", sel_gammalsm_id, no_checking, 1.0 },
		{ "biModalCurveSpread", sel_bisigma_id, no_checking, 1.0 },
		{ "BimodalCurveLeftModalLength", sel_bilsm1_id, no_checking, 1.0 },
		{ "BimodalCurveRightModalLength", sel_bilsm2_id, no_checking, 1.0 },

		{ "MaxSalePrice", maxsaleprice_id, no_checking, 1.0 },
		{ "FishingGearSweptArea", swept_area_id, no_checking, 1.0 },

		{ "ProportionInfringement", infringe_id, no_checking, 1.0 },
		{ "SelectivityChange", SEL_num_changes_id, integer_check, 1.0 },
		{ "NumCoverageChanges", P_num_changes_id, integer_check, 1.0 },
		{ "NumSweptAreaChanges", SWEPT_num_changes_id, integer_check, 1.0 },
		/* Not sure that these checking types are correct */
		{ "FlagUseAll", flaguseall_id, integer_check, 1.0 },
		{ "UseMinLever", use_min_lever_id, integer_check, 1.0 },
		{ "FlagDV", flagDV_id, integer_check, 1.0 },
		{ "DeemedValue", deemedvalue_id, integer_check, 1.0 },


		/* Management values - these are read in from the management input file */
		{ "AdaptionManagementOption", flagmanage_id, integer_check, 1.0 },
		{ "TACParticipationFlag", flagTACpartipcate_id, binary_check, 1.0 },
		{ "EffortCapFlag", flagcap_id, binary_check, 1.0 },


		{ "EffortCapPeakFlag", flagcap_peak_id, binary_check, 1.0 },
		{ "SeasonalFlag", flagseasonal_id, binary_check, 1.0 },
		{ "FisherySpatialManagementOption", flagmpa_id, integer_check, 1.0 },

		{ "EffortChange", flagchangeEFF_id, binary_check, 1.0 },
		{ "SeasonLengthChange", flagchangeseason_id, binary_check, 1.0 },
		{ "TACChange", TACchange_id, binary_check, 1.0 },

		{ "MaximumEffortlevel", mEff_max_id, no_checking, 1.0 },
		{ "EffortCoefficient", mEff_a_id, no_checking, 1.0 },
		{ "EffortOffset", mEff_offset_id, no_checking, 1.0 },
		{ "ExploratoryEffort", mEff_testfish_id, no_checking, 1.0 },

		{ "EffortThreshold", mEff_thresh_id, no_checking, 1.0 },
		{ "EffortTopThreshold", mEff_thresh_top_id, no_checking, 1.0 },
		{ "EffortShift", mEff_shift_id, no_checking, 1.0 },
		{ "DistanceScaler", mFCscale_id, no_checking, 1.0 },
		{ "EffortLevel", EffortLevel_id, no_checking, 1.0 },

		{ "CPUEThresh", CPUE_effort_thresh_id, no_checking, 1.0 },
		{ "CPUEscale", CPUE_effort_scale_id, no_checking, 1.0 },
		{ "EffortCaps", cap_id, integer_check, 1.0 },

		{ "LandCatch", landallTAC_sp_id, binary_check, 1.0 },
		{ "MaxNumGroups", max_num_sp_id, integer_check, 1.0 },

		/* Seasonal fishery params */
		{ "SeasonOpenDay", seasonopen_id, integer_check, 1.0 },
		{ "SeasonCloseDay", seasonclose_id, integer_check, 1.0 },


		{ "RestrictedEffortProportion", FC_restrict_id, no_checking, 1.0 },
		{ "RestrictionPeriod", FC_period_id, integer_check, 1.0 },
		{ "RestrictedCheckDelay", FC_period2_id, integer_check, 1.0 },

		{ "EndangeredRestrictedEffortProportion", FC_restrict_endangered_id, no_checking, 1.0 },
		{ "EndangeredRestrictionPeriod", FC_endanger_period_id, integer_check, 1.0 },
		{ "mFCPeak", mFCpeak_id, no_checking, 1.0 },

		{ "NumEffortChanges", EFF_num_changes_id, integer_check, 1.0 },
		{ "NumChangesEffortCap", CAP_num_changes_id, integer_check, 1.0 },

		/* Assessment parameters */
		{ "Population_Half_Length", q_lsm_id, no_checking, 1.0 },
		{ "Selectivity_Spread", q_sigma_id, no_checking, 1.0 },
		{ "Selectivity_Option", assess_selcurve_id, integer_check, 1.0 }

		};

SpeciesParamStruct FisheryGroupParamsArray[numGroupFisheryParams] =
	{

	/** Fishery Flags */
		{ "GroupHabitat", flaghabitat_id, binary_check, 1.0 },
		{ "GroupDiscard", flagdiscard_id, integer_check, 1.0 },
		{ "GroupEscapement", flagescapement_id, integer_check, 1.0 },

		{ "GroupImposeCatch", flagimposecatch_id, integer_check, 1.0 },
		{ "GroupCatchTimeSeries", flagF_id, integer_check, 1.0 },
		{ "GroupSelectivity", sel_id, proportion_check, 1.0 },
		{ "GroupCatchabilityChangesFlag", flagQchange_id, binary_check, 1.0 },
		{ "GroupMortalityChangesFlag", flagFchange_id, binary_check, 1.0 },
		{ "GroupDiscardingChangesFlag", flagchangeDISCRD_id, binary_check, 1.0 },
		{ "GroupCatchability", q_id, no_checking, 1.0 },
		{ "GroupFisheryStartDay", imposecatchstart_id, integer_check, 1.0 },
		{ "GroupFisheryEndDay", imposecatchend_id, integer_check, 1.0 },

		{ "CatchReportingScale", FC_reportscale_id, no_checking, 1.0 },
		{ "ForcedFishingMortality", mFC_id, no_checking, 1.0 },
		{ "ForcedFishingAgeClass", mFC_start_age_id, integer_check, 1.0 },
		//{ "GroupSelectivity", sel_id, no_checking, 1.0 },

		{ "EscapeProportion", p_escape_id, no_checking, 1.0 },
		{ "EscapeCoefficient", Ka_escape_id, proportion_check, 1.0 },
		{ "EscapeExponent", Kb_escape_id, proportion_check, 1.0 },

		{ "FixedDiscardProportion", FFCDR_id, proportion_check, 1.0 },
		{ "AgeDependantDiscarding", FC_case_id, binary_check, 1.0 },
		{ "SizeBasedDiscarding", FCthreshli_id, no_checking, 1.0 },
		{ "IncidentalMortality", incidmort_id, no_checking, 1.0 },
		{ "ProportionRetained", k_retain_id, no_checking, 1.0 },
		{ "ProportionDiscardedWaste", k_waste_id, no_checking, 1.0 },

		{ "DiscardingChanges", DISCRD_num_changes_id, integer_check, 1.0 },
		{ "CatchabilityChanges", Q_num_changes_id, integer_check, 1.0 },
		{ "FishingMortalityChanges", mFC_num_changes_id, integer_check, 1.0 },

		/* Management Implementation parameters */
		{ "TACChange", TAC_num_changes_id, integer_check, 1.0 },
		{ "TripLimits", trip_lim_id, no_checking, 1.0 },
		{ "TotalAllowableCatch", TAC_id, no_checking, 1.0 },


		/* TAC_Parameters */
		{"CompanionSpeciesRatio", co_sp_catch_id, no_checking, 1.0},
		{"SecondCompanionSpeciesRatio", co_sp_catch2_id, no_checking, 1.0},
		{"ProportionSpawningClosed", prop_spawn_close_id, no_checking, 1.0},

		/* Population threshold values */
		{"ProportionEffortRestricted", FC_thresh_id, proportion_check, 1.0},
		{"FCHighThreshold", FC_high_thresh_id, proportion_check, 1.0},


		/* Assessment parameters */
		{"StockAvailability", avail_id, proportion_check, 1.0}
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

int getFisheryParamIndex(SpeciesParamStruct array[], int size, int paramID) {
	int index;

	for (index = 0; index < size; index++) {
		printf("array[index].paramID = %d, array[index].tag = %s\n", array[index].paramID, array[index].tag);
		if (array[index].paramID == paramID)
			return index;
	}

	quit("getFisheryParamIndex - paramID %d is not recognised\n", paramID);
	return -1;
}

void readFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	int index;

	index = getFisheryParamIndex(FisheryParamsArray, numFisheryParams, paramID);
	printf("Read fisheries parameters '%s'\n", FisheryParamsArray[index].tag);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, FisheryParamsArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, FisheryParamsArray[index].tag);

	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
		bm->FISHERYprms[fisheryIndex][paramID] = getFisheriesNodeValue(attributeGroup, index, fisheryIndex, FisheryParamsArray);
	}
}

void readImpactedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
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
		if (FunctGroupArray[guild].isImpacted == TRUE) {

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

void readFishedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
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
		if (FunctGroupArray[guild].isFished == TRUE) {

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

/**
 * Read integer data into the given array.
 *
 */
void readFisheryParamXMLInt(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, int **targetArray, int size) {
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFisheryGroupParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	printf("Read fisheries groups parameters %s\n", paramName);

	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE, attributeGroup, checkType, FisheryArray[fisheryIndex].fisheryCode, &values, size);

		for (b = 0; b < size; b++) {
			targetArray[fisheryIndex][b] = (int) values[b];
		}
		free(values);
	}
}

/**
 * Read integer data into the given array.
 *
 */
void readFisheryParamXMLFloat(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, FPTYPE **targetArray, int size) {
	int fisheryIndex;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFisheryGroupParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

	printf("Read fisheries groups parameters %s\n", paramName);

	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE, attributeGroup, checkType, FisheryArray[fisheryIndex].fisheryCode, &values, size);

		for (b = 0; b < size; b++) {
			targetArray[fisheryIndex][b] = values[b];
		}
		free(values);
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
						bm->atHarvestModule->FFCDR[guild][b][cohort] = values[cohort];
					}
					if (bm->SP_FISHERYprms[guild][b][FC_case_id] == 1 && isA > 0) {
						bm->atHarvestModule->FFCDR[guild][b][cohort] = values[cohort];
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
						bm->atHarvestModule->FFCDR[guild][b][cohort] = values[cohort];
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


void readFishedGroupParamXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int check_type, double **targetArray, int size) {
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
		if (FunctGroupArray[guild].isFished == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, check_type, FunctGroupArray[guild].groupCode, &values, size);

			for (b = 0; b <size; b++) {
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
			bm->atHarvestModule->SELchange[fisheryIndex][b][paramID] = values[b];
		}
		free(values);
	}
}

void readChangeXML(MSEBoxModel *bm, xmlNodePtr attributeGroup, char *paramName, int paramID, FPTYPE ***array) {
	xmlNodePtr groupNode;
	FPTYPE *values = 0;
	int fisheryIndex = -1;
	int counter, b, index;
	char *paramStr[] =
		{ "ChangeStart", "ChangePeriod", "ChangeMult" };

	for (index = 0; index < 3; index++) {

		groupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroup, paramStr[index]);
		if(groupNode == NULL){
			quit("readChangeXML attributeNode not found %s\n", paramStr[index]);
		}
		for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

			counter = (int) bm->FISHERYprms[fisheryIndex][paramID];

			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE, groupNode, no_checking, FisheryArray[fisheryIndex].fisheryCode, &values, counter);

			for (b = 0; b < counter; b++) {
				array[fisheryIndex][b][index] = values[b];
			}
			free(values);
		}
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
					bm->atHarvestModule->DISCRDchange[speciesIndex][i][b][paramID] = values[b];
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
	bm->atHarvestModule->k_mismatch = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_mismatch");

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
	bm->KDEP_fishery = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KDEP_fishery");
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
	bm->atHarvestModule->k_pattern = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "k_pattern");
	bm->atHarvestModule->k_patches = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "k_patches");
	readFisheryParamXMLFloat(bm, childGroupingNode, "BoxHabitatProportion", no_checking, bm->atHarvestModule->k_cover, bm->nbox);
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
		readGroupAgeGroupFisheryParamXML(bm, groupingNode, no_checking, "ConstantAgeGroupSelectivity", bm->atHarvestModule->selectivity);
	else
		readGroupAgeGroupFisheryParamXML(bm, groupingNode, proportion_check, "ConstantAgeGroupSelectivity", bm->atHarvestModule->selectivity);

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
		SEL_max_num_changes = getMaxFISHERYParmValue(bm, SEL_num_changes_id ) + 1;

	bm->atHarvestModule->SELchange = AllocInit3DArrayDouble ( 4, SEL_max_num_changes, bm->K_num_fisheries, 0.0 );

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
		P_max_num_changes = getMaxFISHERYParmValue(bm, P_num_changes_id ) + 1;

	bm->atHarvestModule->Pchange = AllocInit3DArrayDouble ( 4, P_max_num_changes, bm->K_num_fisheries, 0.0 );

	readChangeXML(bm, selGroupNode, "Pchange", P_num_changes_id, bm->atHarvestModule->Pchange);

	//readChangeXML(bm, selGroupNode, "Pchange", P_num_changes_id, bm->atHarvestModule->Pchange);

	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Swept_change");

	readFisheryParamXML(bm, selGroupNode, SWEPT_num_changes_id);

	SWEPT_max_num_changes = 1;
	if ( bm->flagchangeswept )
		SWEPT_max_num_changes = getMaxFISHERYParmValue(bm, SWEPT_num_changes_id ) + 1;

	bm->atHarvestModule->SWEPTchange =AllocInit3DArrayDouble( 4, SWEPT_max_num_changes, bm->K_num_fisheries, 0.0);

	readChangeXML(bm, selGroupNode, "SWEPTchange", SWEPT_num_changes_id, bm->atHarvestModule->SWEPTchange);


	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Discard_Changes");

	readImpactedGroupFisheryParamXML(bm, selGroupNode, DISCRD_num_changes_id);

	/* Get the max number of discard changes so we can allocate the array */
	DISCRD_max_num_changes = 1;
	if ( bm->flagchangediscard )
		DISCRD_max_num_changes = getMaxSP_FISHERYParmValue(bm,DISCRD_num_changes_id)  + 1;

	bm->atHarvestModule->DISCRDchange = AllocInit4DArrayDouble ( 4, DISCRD_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );


	readDiscardChangeXML(bm, selGroupNode, "Start", start_id);
	readDiscardChangeXML(bm, selGroupNode, "ChangeThreshMult", thresh_mult_id);
	readDiscardChangeXML(bm, selGroupNode, "RetainMult", retain_mult_id);
	readDiscardChangeXML(bm, selGroupNode, "DiscardMult", discard_mult_id);

	/* not sure about the grouping of these nodes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Catchability_Change");

	readImpactedGroupFisheryParamXML(bm, selGroupNode, Q_num_changes_id);
	readChangeFishedGroupsXML(bm, selGroupNode, "Qchange", Q_num_changes_id, bm->atHarvestModule->Qchange);

	Q_max_num_changes = 1;
	if ( bm->flagchangeq )
		Q_max_num_changes = getMaxSP_FISHERYParmValue(bm, Q_num_changes_id) + 1;
	bm->atHarvestModule->Qchange = AllocInit4DArrayDouble ( 3, Q_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );

	readChangeFishedGroupsXML(bm, selGroupNode, "Qchange", Q_num_changes_id, bm->atHarvestModule->Qchange);

	/* not sure about the grouping of these nodes */
	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Mortality_Change");
	readImpactedGroupFisheryParamXML(bm, selGroupNode, mFC_num_changes_id);

	/* Get the max number of mFC changes so we can allocate the array and load the values */
	mFC_max_num_changes = getMaxSP_FISHERYParmValue(bm, mFC_num_changes_id) + 1;
	bm->atHarvestModule->mFCchange =  AllocInit4DArrayDouble ( 3, mFC_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );


	selGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Mortality_Change");
	readChangeFishedGroupsXML(bm, selGroupNode, "mFCchange", mFC_num_changes_id, bm->atHarvestModule->mFCchange);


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
	readFishingEscapmentXML(bm, inputDoc->children);
	readFishingDiscardingXML(bm, inputDoc->children);
	readFishingGearXML(bm, inputDoc->children);

	readFisheryChangeXML(bm, inputDoc->children);

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;
}



