/*
 * Util_Fishety_XML.c
 *
 *  Created on: 01/02/2010
 *      Author: bec
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <assert.h>
#include <atlantisboxmodel.h>
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpathInternals.h>
#include <libxml/xpath.h>
#include <atXMLUtil.h>
#include <atlantisutil.h>
#include <atFisheryXMLUtil.h>




SpeciesParamStruct FisheryParamsArray[numFisheryParams] =
	{

	/** Fishery Flags */
		{ "Set_Fishery_Active", fisheriesflagactive_id, integer_check, 1.0 },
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
		{ "MinSeaFloorDepth", minFCdepth_id, no_checking, 1.0 },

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
		{ "NumTACChanges", TAC_num_changes_id, integer_check, 1.0 },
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

void readFishedGroupParamXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int check_type, double **targetArray, int size) {
	int guild;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int b;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeGroup == NULL)
		quit("readFishedGroupParamXML - %s/%s attribute group not found.\n", parent->name, paramName);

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
		quit("readFishedGroupFisheryParamXML - %s/%s attribute group not found.\n", parent->name, FisheryGroupParamsArray[index].tag);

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


