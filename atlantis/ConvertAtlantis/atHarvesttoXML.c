/**

 \file
 \brief This file contains functions to convert the harvest prm file to the harvest.XML file. Only the harvest paremeters will be pulled
 into the new XML file.



 There are a number of different types of input data:

 1. Flags for each fishery - these are stored in bm->FISHERYprms
 2. Flags for species - these are stored in the FunctGroupArray speciesParams arrays.
 3. Flags for species in each fishery - these are stored in bm->SP_FISHERYprms.

 Changes:




 */
/*  Open library routines */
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
#include <atlantisutil.h>
#include <atHarvestLib.h>
#include "convertXML.h"
#include "atXMLUtil.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

static regmatch_t pmatch[32];

extern int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);
//char *cohortStrings[] = { "juv", "adult" };

/**
 */
void FisheryLastXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *fisheryStr;
	int fisheryIndex;

	fisheryStr = strchr(str, '_');
	fisheryStr++;
	while (strchr(fisheryStr, '_') != NULL) {
		fisheryStr = strchr(fisheryStr, '_');
		fisheryStr++;
	}
	fisheryIndex = getFisheryIndex(bm, fisheryStr);
	setAtlantisXMLNodeValue(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[fisheryIndex].fisheryCode, valueStr);
}

/**
 * \brief Create a node for each fishery.
 */
void createFisheryXMLNodes(MSEBoxModel *bm, xmlNodePtr parent) {
	int index;

	/* Create a node for each functional group*/
	for (index = 0; index < bm->K_num_fisheries; index++)
		createAtlantisXMLNode(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[index].fisheryCode, "", "", "");
}

/**
 *	\brief Create an XML node for each fished species.
 */
void createFishedSpeciesXMLNodes(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isFished == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
		}
	}
}

/**
 *	\brief Create an XML node for each impacted species.
 */
void createImpactedSpeciesXMLNodes(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isImpacted == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
		}
	}
}

void padFishedSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr) {

	char seps[] = " ";
	char *varstr;
	int guild;
	int flag = TRUE;

	strcpy(newValueStr, "");

	/* OK for now there should be bm->K_num_fished_sp values */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isFished) {
			/* Pull the next token off the list and insert into the new array */
			if (flag) {
				varstr = strtok(valueStr, seps);
			} else {
				varstr = strtok(NULL, seps);
				strcat(newValueStr, " ");
			}
			flag = FALSE;

			strcat(newValueStr, varstr);
		} else {
			strcat(newValueStr, " 0");
		}
	}
}
/**
 *
 * \brief Pad the given valueStr with '0' values for the groups that are not impacted.
 * The returned value will then be an array of K_num_tot_sp length.
 *
 */
void padImpactedSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr) {

	char seps[] = " ";
	char *varstr;
	int guild;
	int flag = TRUE;

	strcpy(newValueStr, "");

	/* OK for now there should be bm->K_num_fished_sp values */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isImpacted) {
			/* Pull the next token off the list and insert into the new array */
			if (flag) {
				varstr = strtok(valueStr, seps);
			} else {
				varstr = strtok(NULL, seps);
				strcat(newValueStr, " ");
			}
			flag = FALSE;

			strcat(newValueStr, varstr);
		} else {
			strcat(newValueStr, " 0");
		}
	}
}

void padVertebrateSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr) {

	char seps[] = " ";
	char *varstr;
	int guild;
	int flag = TRUE;

	strcpy(newValueStr, "");

	/* OK for now there should be bm->K_num_fished_sp values */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isVertebrate) {
			/* Pull the next token off the list and insert into the new array */
			if (flag) {
				varstr = strtok(valueStr, seps);
			} else {
				varstr = strtok(NULL, seps);
				strcat(newValueStr, " ");
			}
			flag = FALSE;

			strcat(newValueStr, varstr);
		} else {
			strcat(newValueStr, " 0");
		}
	}
}

void padVertebrateSpeciesNode(MSEBoxModel *bm, FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units, int type) {
	char seps[] = " ";
	char *varstr, *valueStr;
	int guild;
	int flag = TRUE;
	xmlNodePtr newNode;
	char newValueStr[5000] = "";

	newNode = createNodeValueNextLine(infile, cur, valueName, comment, units, type);

	varstr = NULL;
	/* Get the current value */
	valueStr = getNodeProperty(newNode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE][ATTRIBUTE_VALUE]);

	/* OK for now there should be bm->K_num_fished_sp values */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isVertebrate) {
			/* Pull the next token off the list and insert into the new array */
			if (flag) {
				varstr = strtok(valueStr, seps);
			} else {
				varstr = strtok(NULL, seps);
				strcat(newValueStr, " ");
			}
			flag = FALSE;

			strcat(newValueStr, varstr);
		} else {
			strcat(newValueStr, " 0");
		}
	}

	if (strchr(newValueStr, '\n') != NULL)
		*strchr(newValueStr, '\n') = '\0';

	setNodeProperty(newNode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE][ATTRIBUTE_VALUE], newValueStr);
}

void TargetSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char newValueStr[5000]; /* the value string once it has been padded with 0 values for the non fished groups */
	int fisheryIndex;
	char *fisheryStr;

	/* Pad the valueStr*/
	padFishedSpeciesValues(bm, valueStr, newValueStr);

	/* Get the fishery index based on the str value */
	fisheryStr = str + strlen("target_");
	fisheryIndex = getFisheryIndex(bm, fisheryStr);

	setAtlantisXMLNodeValue(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[fisheryIndex].fisheryCode, newValueStr);

}

void ProportionalBiomassDiscardingXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char newValueStr[5000]; /* the value string once it has been padded with 0 values for the non impacted groups */
	int speciesIndex;
	char *speciesStr;

	printf("str - %s\n", str);

	/* Pad the valueStr*/
	padImpactedSpeciesValues(bm, valueStr, newValueStr);

	/* Get the fishery index based on the str value */
	speciesStr = str + strlen("FCcocatch");
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, newValueStr);

}

void AgeCatchDistributionXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	SpeciesNodeXML(bm, parent, str, valueStr, "CatchTS_agedistrib");
}

void AgeDiscardDistributionXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	SpeciesNodeXML(bm, parent, str, valueStr, "DiscardTS_agedistrib");
}

void AgeGroupConstantDiscardsXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	*(strstr(str, "chrt")) = '\0';
	SpeciesNodeXML(bm, parent, str, valueStr, "FFCDR_");
}

void IncidentalMortalityXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	int guild;
	char newValueStr[5000];
	int fisheryIndex;

	strcpy(newValueStr, "");

	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
		strcat(newValueStr, " ");
		strcat(newValueStr, valueStr);
	}

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isImpacted == TRUE) {
			//setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, newValueStr);
			setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "0.0");
		}
	}
}
void FisheriesNodeXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr, char *paramStr) {

	int fisheryIndex;
	char *fisheryStr;

	/* Get the fishery index based on the str value */
	fisheryStr = str + strlen(paramStr);

	if (fisheryStr == NULL) {
		quit("FisheriesNodeXML - str not of the correct format %s", str);
	}
	fisheryIndex = getFisheryIndex(bm, fisheryStr);

	setAtlantisXMLNodeValue(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[fisheryIndex].fisheryCode, valueStr);
}

void SpeciesNodeXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr, char *paramStr) {

	int speciesIndex;
	char *speciesStr;

	/* Get the species index based on the str value */
	speciesStr = str + strlen(paramStr);

	if (speciesStr == NULL) {
		quit("SpeciesNodeXML - str not of the correct format %s", str);
	}
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr);
}

void FisheriesHabitatXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	FisheriesNodeXML(bm, parent, str, valueStr, "habitat_");
}

void FisheriesKCoverXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	FisheriesNodeXML(bm, parent, str, valueStr, "k_cover");
}

//void FisheriesgearConflictXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	FisheriesNodeXML(bm, parent, str, valueStr,"gear_conflict_");
//}
//
//void CellMPAProportionXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	if((strstr(str, "endangered") == NULL) && (strstr(str, "overfished") == NULL))
//		FisheriesNodeXML(bm, parent, str, valueStr,"MPA");
//}
//void MPAEndangeredXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	FisheriesNodeXML(bm, parent, str, valueStr,"MPAendangered");
//}
//void MPAoverfishedXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	SpeciesNodeXML(bm, parent, str, valueStr,"MPAoverfished");
//}


/**
 */
void GroupCatchSelectivityXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char tempStr[50];
	char *strPtr;
	int speciesIndex, cohort = juv_id;
	xmlNodePtr speciesNode;

	//	fprintf(bm->logFile, "str = %s\n", str);
	strcpy(tempStr, str);

	// Get the speciesIndex
	strPtr = tempStr + strlen("sel_");

	if (strstr(strPtr, "juv") != NULL) {
		*(strstr(strPtr, "juv")) = '\0';
	} else {
		*(strstr(strPtr, "ad")) = '\0';
		cohort = adult_id;
	}

	printf("strPtr = %s\n", strPtr);
	speciesIndex = getSpeciesIndex(bm, strPtr);
	if (speciesIndex == -1)
		quit("GroupCatchSelectivityXMLFunction - species is not found %s\n", strPtr);

	/* Get the species node and set the cohort value */
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);

	setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[cohort], valueStr);
}

/**
 */
xmlNodePtr createHarvestParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment, char *units, int type,
		char *recommendedValue) {

	char *fisheryStr = NULL;
	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[500];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int index;

	at_compileRegExpression(&regBuffer, regEx);
	printf("Reading in %s values\n", tag);

	fseek(inputFP, 0L, 0);

	/* Check to see if the parent node already exists
	 * If not create the new node.
	 * This allows for cases when we want to pre fill have values in the tree.
	 * */

	newNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag);
	if (newNode == NULL)
		newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	while (fgets(buf, buflen, inputFP) != NULL) {

		strcpy(tempBuf, buf);
		ch = tempBuf[0];

		if (ch == '#') {
			continue;
		}

		if (!isalpha(ch)) {
			continue;
		}

		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */

			//printf("buf = %s\n", tempBuf);
			// Get the first token in the line.
			varStr = strtok(tempBuf, seps);

			//printf("varStr  = %s\n", varStr);
			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {

				/* Get the speciesName. */
				switch (paramID) {

				case fisheriesflagactive_id: //Period of activity for fisheries
					strcpy(strPtr, varStr);
					fisheryStr = strPtr + strlen(bm->fisheryParamNAME[paramID]);
					(*strstr(fisheryStr, "day")) = '\0';
					break;
				case flagTACpartipcate_id:

					strcpy(strPtr, varStr);
					fisheryStr = strPtr + strlen(bm->fisheryParamNAME[paramID]);
					break;
				case tStart_id: //Start of fishery (e.g. if reproducing history and sequential start of some fisheries)
				case tEnd_id: //End of fishery (e.g. if closing an international fishery)
				case start_manage_id: //Start of fishery management (so things won't necessarily change immediately)
				case end_manage_id: //End of fishery management (so have complete control)
				case FC_restrict_id:
				case FC_restrict_endangered_id:
				case seasonopen_id: //Seasonal fishery parameter
				case seasonclose_id:
				case infringe_id: //Spatial management
				case cap_id: //Effort caps
				case CPUE_effort_thresh_id: //CPUE threshold for effort shifts
				case CPUE_effort_scale_id: //CPUE scalar for effort shifts
				case flagdempelfishery_id:
				case flageffortmodel_id:
				case flagexplore_id:
				case flagdropEFF_id:
				case selcurve_id:
				case flagmanage_id:
				case flagcap_id:
				case flagcap_peak_id:
				case flaguseall_id:
				case flagseasonal_id:
				case flagmpa_id:
				case flagchangeSEL_id: //Scenario specification flags
				case flagchangeP_id:
				case flagchangeSWEPT_id:
				case flagchangeEFF_id:
				case flagchangeseason_id:
				case TACchange_id:
				case maxFCdepth_id: //Depth restrictions
				case minFCdepth_id:			//Depth restrictions
				case landallTAC_sp_id:
				case max_num_sp_id:
				case FC_period_id:
				case FC_period2_id:
				case FC_endanger_period_id:
				case EFF_num_changes_id: //Changes in fishing pressure
				case CAP_num_changes_id: //Fishing effort cap changes
				case SEL_num_changes_id: //Selectivity curve changes
				case P_num_changes_id: //Fishing coverage changes
				case swept_area_id: //Swept area parameters
				case SWEPT_num_changes_id:
				case sel_b_id: //Selectivity curve parameters
				case sel_lsm_id:
				case sel_normsigma_id:
				case sel_normlsm_id:
				case sel_lognormsigma_id:
				case sel_lognormlsm_id:
				case sel_gammasigma_id:
				case sel_gammalsm_id:
				case sel_bisigma_id:
				case sel_bilsm1_id:
				case sel_bilsm2_id:
				case maxsaleprice_id: //Initialising max prices per fishery
				case mEff_max_id: //Simple effort model
				case mEff_a_id:
				case mEff_offset_id:
				case mEff_testfish_id: //Exploratory fishing effort
				case mEff_thresh_id: //Effort threshold for reducing effort
				case mEff_thresh_top_id: //Effort threshold for increasing effort
				case mEff_shift_id: //Effort shift once outside CPUE band
				case mFCscale_id: //Fuel cost penalty
				case EffortLevel_id: //Starting effort levels to go with effort spatial vectors
				case use_min_lever_id:
					strcpy(strPtr, varStr);
					(*strstr(strPtr, bm->fisheryParamNAME[paramID])) = '\0';
					fisheryStr = strPtr;
					break;
				default:
					quit("createHarvestParamXML fishery param %d not recognised. Tag = %s.\n", paramID, tag);

				}

				if (fisheryStr == NULL) {
					printf("bm->fisheryParamNAME[paramID] = %s\n", bm->fisheryParamNAME[paramID]);
					printf("fisheryStr = %s\n", fisheryStr);
					quit("createHarvestParamXML - fisheryStr = NULL");
				}
				/* Get the fisheryCode */
				index = getFisheryIndex(bm, fisheryStr);
				if (index != -1) {

					/* Get the next token. */
					valuestr = strtok(NULL, seps);
					/* Set the group attribute - if the node does not already exist it will be created */
					setAtlantisXMLNodeValue(ATLANTIS_FISHERY_ATTRIBUTE, newNode, FisheryArray[index].fisheryCode, valuestr);
				} else {
					//					printf("varStr = %s\n", varStr);
					//					printf("bm->fisheryParamNAME[paramID] = %s\n", bm->fisheryParamNAME[paramID]);
					quit("Fishery string not recognised %s\n", fisheryStr);
				}
			}
		}
	}
	regfree(&(regBuffer));
	addNodeProperty(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	addNodeProperty(newNode, "AttributeRecommendedValue", recommendedValue);
	return newNode;
}

/**
 */
xmlNodePtr createHarvestGroupParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment, char *units,
		int type, char *recommendedValue) {
	char *speciesStr = NULL;
	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char tempBuf[500];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int guild;

	at_compileRegExpression(&regBuffer, regEx);
	printf("Reading in %s values\n", tag);

	fseek(inputFP, 0L, 0);

	/* Check to see if the parent node already exists
	 * If not create the new node.
	 * This allows for cases when we want to pre fill have values in the tree.
	 * */

	newNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag);
	if (newNode == NULL)
		newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	while (fgets(buf, buflen, inputFP) != NULL) {

		strcpy(tempBuf, buf);
		ch = tempBuf[0];

		if (ch == '#') {
			continue;
		}

		if (!isalpha(ch)) {
			continue;
		}

		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */

			//printf("buf = %s\n", tempBuf);
			// Get the first token in the line.
			varStr = strtok(tempBuf, seps);

			//printf("varStr  = %s\n", varStr);
			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {

				/* Get the speciesName. */
				switch (paramID) {
				case flagfish_id:
				case access_thru_wc_id:
				case tier_id:
				case regionalSP_id:
				case basketSP_id:
				case basket_size_id:
				case coType_id:
					speciesStr = varStr + strlen(paramStrings[paramID]);
					break;

				default:
					quit("createHarvestGroupParamXML: paramID not found = %d\n", paramID);

				}

				/* Get the groupCode */
				guild = getFunctionalGroupIndex(bm, speciesStr);
				if (guild != -1) {

					/* Get the next token. */
					valuestr = strtok(NULL, seps);
					/* Set the group attribute - if the node does not already exist it will be created */
					setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, valuestr);
				} else {
					printf("paramStrings[%d] = %s\n", paramID, paramStrings[paramID]);
					quit("createHarvestGroupParamXML: SpeciesString not recognised '%s'.\n varStr = %s\n", speciesStr, varStr);
				}
			}
		}
	}
	regfree(&(regBuffer));
	addNodeProperty(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	addNodeProperty(newNode, "AttributeRecommendedValue", recommendedValue);
	return newNode;
}

/**
 */
xmlNodePtr createHarvestFisheryGroupParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment,
		char *units, int type) {
	char *speciesStr = NULL;
	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr;
	char strPtr[50];
	char tempBuf[500];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int guild;
	char lengthStr[200];

	sprintf(lengthStr, "%d", bm->K_num_fisheries);

	at_compileRegExpression(&regBuffer, regEx);
	printf("Reading in %s values\n", tag);
	printf("bm->SP_FISHERYprmsName[%d] = %s\n", paramID, bm->SP_FISHERYprmsName[paramID]);

	fseek(inputFP, 0L, 0);

	/* Check to see if the parent node already exists
	 * If not create the new node.
	 * This allows for cases when we want to pre fill have values in the tree.
	 * */

	newNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag);
	if (newNode == NULL)
		newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	while (fgets(buf, buflen, inputFP) != NULL) {

		strcpy(tempBuf, buf);
		ch = tempBuf[0];

		if (ch == '#') {
			continue;
		}

		if (!isalpha(ch)) {
			continue;
		}

		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */

			//printf("buf = %s\n", tempBuf);
			// Get the first token in the line.
			varStr = strtok(tempBuf, seps);

			//printf("varStr  = %s\n", varStr);
			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {

				/* Get the speciesName. */
				switch (paramID) {

				case sel_id:
				case flagQchange_id:
				case q_id:
				case mFC_id:
				case flagFchange_id:
				case flaghabitat_id:
				case flagescapement_id:
				case flagF_id:
				case Ka_escape_id:
				case Kb_escape_id:
				case flagdiscard_id:
				case flagchangeDISCRD_id:
				case FFCDR_id:
				case FC_thresh_id:
				case FC_high_thresh_id:
				case FCthreshli_id:
				case k_retain_id:
				case incidmort_id:
				case k_waste_id:
				case p_escape_id:
				case flagimposecatch_id:
				case imposecatchstart_id:
				case imposecatchend_id:
				case FC_reportscale_id:
				case trip_lim_id:
				case co_sp_catch_id:
				case co_sp_catch2_id:
				case prop_spawn_close_id:
				case TAC_id:
				case FC_case_id:
				case avail_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen(bm->SP_FISHERYprmsName[paramID]);
					break;

				case Q_num_changes_id:
				case mFC_start_age_id:
				case mFC_num_changes_id:
				case DISCRD_num_changes_id:
				case TAC_num_changes_id:
					strcpy(strPtr, varStr);
					(*strstr(strPtr, bm->SP_FISHERYprmsName[paramID])) = '\0';
					speciesStr = strPtr;
					break;
				default:
					quit("createHarvestFisheryGroupParamXML: paramID not found = %d\n", paramID);

				}

				/* Get the groupCode */
				guild = getFunctionalGroupIndex(bm, speciesStr);
				if (guild != -1) {

					// Get the next line.
					fgets(buf, buflen, inputFP);
					/* Set the group attribute - if the node does not already exist it will be created */
					//setAtlantisXMLNodeValue(ATLANTIS_FISHERY_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, buf);
					setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, buf);
				} else {
					printf("bm->SP_FISHERYprmsName[%d] = %s\n", paramID, bm->SP_FISHERYprmsName[paramID]);
					quit("createHarvestFisheryGroupParamXML: SpeciesString not recognised '%s'.\n varStr = %s\n", speciesStr, varStr);
				}
			}
		}
	}
	regfree(&(regBuffer));
	setNodeProperty(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	setNodeProperty(newNode, "ArrayLength", lengthStr);
	return newNode;
}

void createFishedGroupsChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr parent, char *paramName, char *comment) {

	char commentStr[MAX_XML_COMMENT_LENGTH];
	char parameterName[200];

	sprintf(parameterName, "^%s_start", paramName);
	sprintf(
			commentStr,
			"Arrays to indicate when each change in %s begins (days from run start).\nThere must be as many entries in this array as the MAXIMUM number of changes in %s across all groups (e.g. if the highest number of changes for a single fishery by a single group is 6 then there must be 6 entries etc).",
			comment, comment);

	parseFile(bm, fp, parent, "ChangeStart", parameterName, commentStr, "d", INTEGERARRAY, -1, TRUE, createImpactedSpeciesXMLNodes, SpeciesLastXMLFunction);

	sprintf(parameterName, "^%s_period", paramName);
	sprintf(
			commentStr,
			"Arrays to indicate period over which change in %s occurs (days). \nThere must be as many entries in this array as the MAXIMUM number of changes in %s across all groups.",
			comment, comment);

	parseFile(bm, fp, parent, "ChangePeriod", parameterName, commentStr, "d", INTEGERARRAY, -1, TRUE, createImpactedSpeciesXMLNodes, SpeciesLastXMLFunction);

	sprintf(parameterName, "^%s_mult", paramName);
	sprintf(
			commentStr,
			"Arrays to indicate new level of %s for that group. \nIt a a multiplication factor relative to the original level of %s. There must be as many entries in this array as the MAXIMUM number of changes in %s across all groups.",
			comment, comment, comment);
	parseFile(bm, fp, parent, "ChangeMult", parameterName, commentStr, "", FLOATARRAY, -1, TRUE, createImpactedSpeciesXMLNodes, SpeciesLastXMLFunction);

}

void createFisheryChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr parent, char *paramName, char *comment, char *multParam) {

	char commentStr[MAX_XML_COMMENT_LENGTH];
	char parameterName[200];

	sprintf(parameterName, "^%s_start", paramName);
	sprintf(
			commentStr,
			"Arrays to indicate when each change in %s begins (days from run start).\n There must be as many entries in this array as there are number of changes in %s for that fishery.",
			comment, comment);

	parseFile(bm, fp, parent, "ChangeStart", parameterName, commentStr, "d", INTEGERARRAY, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	sprintf(parameterName, "^%s_period", paramName);
	sprintf(
			commentStr,
			"Arrays to indicate time period over which change in %s occurs (days). \nThere must be as many entries in this array as there are number of changes in %s for that fishery.",
			comment, comment);
	parseFile(bm, fp, parent, "ChangePeriod", parameterName, commentStr, "d", INTEGERARRAY, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	sprintf(parameterName, "^%s_mult", paramName);
	sprintf(
			commentStr,
			"Arrays to indicate proportional change in %s (relative to %s entered above). \nThere must be as many entries in this array as there are number of changes in %s for that fishery.",
			comment, multParam, comment);
	parseFile(bm, fp, parent, "ChangeMult", parameterName, commentStr, "", FLOATARRAY, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

}

void FisheryFlagXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Flags", "Fishing Flags", "", "");

	node = createHarvestParamXML(bm, fp, groupingNode, fisheriesflagactive_id, "Set_Fishery_Active", "^flag.*day$",
			"Period of activity for fisheries.  Active: 2 = no preference, 1 = day, 0 = night", "", LOOKUP, "2");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Night");
	createAtlantisLookupValueXML(lookupNode, "1", "Day");
	createAtlantisLookupValueXML(lookupNode, "2", "No preference");

	createHarvestParamXML(bm, fp, groupingNode, tStart_id, "FisheryStart", "_tStart$",
			"This sets the start date of a fishery in days after the start of the run", "d", INTEGER, "0");
	createHarvestParamXML(bm, fp, groupingNode, tEnd_id, "FisheryEnd", "_tEnd$", "This sets the end date of a fishery in days after the start of the run", "d",
			INTEGER, "1000000000");
	createHarvestParamXML(bm, fp, groupingNode, start_manage_id, "FisheryManageStart", "_start_manage$",
			"This sets the start date for fishery managment in days after the start of the run", "d", INTEGER, "0");
	createHarvestParamXML(bm, fp, groupingNode, end_manage_id, "FisheryManageEnd", "_end_manage$",
			"This sets the end date for fishery management in days after the start of the run", "d", INTEGER, "1000000000");

	createHarvestGroupParamXML(bm, fp, groupingNode, flagfish_id, "GroupTargettingOptions", "^flagfish",
			"Fisheries targeting options - If true then the group is fished.", "", BOOLEAN, "");
	node
			= createHarvestFisheryGroupParamXML(
					bm,
					fp,
					groupingNode,
					flaghabitat_id,
					"GroupHabitat",
					"^flaghabitat_",
					"Fisheries habitat related - the vectors indicate which habitat patchiness equation to use when applying fishing mortality related mortality. 0=standard % overlap, 1=Ellis and Pantus based subgrid scale model",
					"", LOOKUP);
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "standard % overlap");
	createAtlantisLookupValueXML(lookupNode, "1", "Ellis and Pantus based subgrid scale model");

	createHarvestParamXML(bm, fp, groupingNode, flagdempelfishery_id, "FisheryDemersal", "_flagdempelfishery$",
			"This sets the flag for each group and fishery to show whether it is benthic or pelagic. 0 = pelagic, 1 = demersal", "", BOOLEAN, "");
	node
			= createHarvestParamXML(
					bm,
					fp,
					groupingNode,
					flageffortmodel_id,
					"FisheryEffortModel",
					"_effortmodel$",
					"Flag indicating effort dynamics model to use. \n0=Constant fishing pressure per quarter per cell (evenly distributed across cells), \n1=Constant fishing pressure per quarter per cell (adjusted by relative area of the cell), \n2=Constant effort with spatial distribution based on location of previous day's cpue, \n3=Prescribed spatial effort matrices, \n4=Effort based on cpue of previous day, \n5=full fleet dynamics model using ports, \n6=human population-based recreational fishing,\n 7=alternative full fleet dynamics model using ports, \n8=alternative fleet model but weighted by prescribed effort matrices, \n9=ideal distribution of effort (perfect knowledge of biomass distribution), \n10=dynamic cpue based effort distribution, \n11=read effort timeseries, \n12=recreational economic model, \n13=dynamic economic commercial fleet model",
					"", LOOKUP, "0");

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Constant fishing pressure per quarter per cell (evenly distributed across cells)");
	createAtlantisLookupValueXML(lookupNode, "1", "Constant fishing pressure per quarter per cell (adjusted by relative area of the cell)");
	createAtlantisLookupValueXML(lookupNode, "2", "Constant effort with spatial distribution based on location of previous day's cpue.");
	createAtlantisLookupValueXML(lookupNode, "3", "Prescribed spatial effort matrices, ");
	createAtlantisLookupValueXML(lookupNode, "4", "Effort based on cpue of previous day,");
	createAtlantisLookupValueXML(lookupNode, "5", "Full fleet dynamics model using ports");
	createAtlantisLookupValueXML(lookupNode, "6", "human population-based recreational fishing");
	createAtlantisLookupValueXML(lookupNode, "7", "alternative full fleet dynamics model using ports");
	createAtlantisLookupValueXML(lookupNode, "8", "alternative fleet model but weighted by prescribed effort matrices");
	createAtlantisLookupValueXML(lookupNode, "9", "ideal distribution of effort (perfect knowledge of biomass distribution)");
	createAtlantisLookupValueXML(lookupNode, "10", "dynamic cpue based effort distribution");
	createAtlantisLookupValueXML(lookupNode, "11", "read effort timeseries");
	createAtlantisLookupValueXML(lookupNode, "12", "recreational economic model");
	createAtlantisLookupValueXML(lookupNode, "13", "dynamic economic commercial fleet model");

	createNode(fp, groupingNode, "dynanyway",
			"Flag to indicate whether want dynamic (=1) or pseudo (=0) movement if using pseudo assemssments and effortmodel = 8", "", BOOLEAN, "0");

	createHarvestParamXML(bm, fp, groupingNode, flagexplore_id, "ExploratoryFishingDone", "_explore$",
			"Flag indicating whether fisheries will do exploratory fishing to expand their grounds (0=no, 1=yes)", "", BOOLEAN, "0");
	createHarvestParamXML(bm, fp, groupingNode, flagdropEFF_id, "EffortDrop", "_effortdrop$",
			"Flag indicating whether total effort can drop dynamically (without management) as stocks are depleted.(0=no, 1=yes)", "", BOOLEAN, "0");
	node
			= createHarvestParamXML(
					bm,
					fp,
					groupingNode,
					selcurve_id,
					"SelectivityCurve",
					"_selcurve$",
					"Flag indicating what form of selectivity a fishery starts with (this can change through time if the appropriate changeSEL is set to 1 below). \n0=groups specific constant, \n1=cohort specific constant for each group, \n2=size based logistic curve, \n3=size based normal curve, \n4=size based lognormal curve, \n5=size based gamma curve, \n6=knife edged",
					"", BOOLEAN, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Groups specific constant");
	createAtlantisLookupValueXML(lookupNode, "1", "Cohort specific constant for each group");
	createAtlantisLookupValueXML(lookupNode, "2", "Size based logistic curve");
	createAtlantisLookupValueXML(lookupNode, "3", "Size based normal curve");
	createAtlantisLookupValueXML(lookupNode, "4", "Size based lognormal curve");
	createAtlantisLookupValueXML(lookupNode, "5", "Size based gamma curve");
	createAtlantisLookupValueXML(lookupNode, "6", "Knife edged");

	node
			= createHarvestFisheryGroupParamXML(
					bm,
					fp,
					groupingNode,
					flagdiscard_id,
					"GroupDiscard",
					"^flagdiscard_",
					"Flag indicating which discarding formulation is used. \n0=constant %, \n1=constant % per cohort, \n2=size based, \n3=loaded from timeseries file, \n4 = conditional on catch of other species.",
					"", LOOKUPARRAY);
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Constant %");
	createAtlantisLookupValueXML(lookupNode, "1", "Constant % per cohort");
	createAtlantisLookupValueXML(lookupNode, "2", "Size based");
	createAtlantisLookupValueXML(lookupNode, "3", "Loaded from timeseries file");
	createAtlantisLookupValueXML(lookupNode, "2", "Conditional on catch of other species");

	node = createHarvestFisheryGroupParamXML(bm, fp, groupingNode, flagescapement_id, "GroupEscapement", "^flagescapement_",
			"Flag indicating which escapement formulation is used. 0=no escapement, 1=fixed proportion escape, 2=size based", "", LOOKUPARRAY);
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "No escapement");
	createAtlantisLookupValueXML(lookupNode, "1", "Fixed proportion escape");
	createAtlantisLookupValueXML(lookupNode, "2", "size based");

	createHarvestGroupParamXML(
			bm,
			fp,
			groupingNode,
			access_thru_wc_id,
			"GroupWCAccess",
			"^flag_access_thru_wc_",
			"Access identifier - whether a species can be accessed throughout the water column regardless of respective vertical distributions of fishery and group (1=yes, 0=no) ",
			"", BOOLEAN, "0");

}

//createHarvestFisheryGroupParamXML(bm, fp, groupingNode, flagimposecatch_id, "GroupImposeCatch", "^flagimposecatch_", "", "");

void FisheryCatchTimeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Catch_Time", "Catch Time", "", "");

	node
			= createNode(
					fp,
					groupingNode,
					"flagimposeglobal",
					"Fisheries catch time series used. This flag indicates whether generally there is:\n 0 = no imposed catch,\n 1 = imposed catch matches global biomass distribution,\n 2 = imposed catch is spatially explicit,\n 3 = imposed catch is spatially explicit but will 'steal' from the stock if can't fill local catch,\n 4 = imposed catch is spatially explicit but will from adjacent cells only if cant'y fill local catch time series",
					"", LOOKUP, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "No imposed catch");
	createAtlantisLookupValueXML(lookupNode, "1", "Imposed catch matches global biomass distribution");
	createAtlantisLookupValueXML(lookupNode, "2", "Imposed catch is spatially explicit");
	createAtlantisLookupValueXML(lookupNode, "3", "Imposed catch is spatially explicit but will 'steal' from the stock if can't fill local catch");
	createAtlantisLookupValueXML(lookupNode, "4",
			"Imposed catch is spatially explicit but will from adjacent cells only if cant'y fill local catch time series");

	node
			= createHarvestFisheryGroupParamXML(
					bm,
					fp,
					groupingNode,
					flagimposecatch_id,
					"GroupImposeCatch",
					"^flagimposecatch_",
					"Fisheries catch time series used - the vectors indicate which of the 5 options listed above \n(no imposed catch, global, spatially explicit, stock associated or adjacent cells) is \nused for each fishery for each group",
					"", LOOKUPARRAY);
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "No imposed catch");
	createAtlantisLookupValueXML(lookupNode, "1", "Imposed catch matches global biomass distribution");
	createAtlantisLookupValueXML(lookupNode, "2", "Imposed catch is spatially explicit");
	createAtlantisLookupValueXML(lookupNode, "3", "Imposed catch is spatially explicit but will 'steal' from the stock if can't fill local catch");
	createAtlantisLookupValueXML(lookupNode, "4",
			"Imposed catch is spatially explicit but will from adjacent cells only if cant'y fill local catch time series");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, flagF_id, "GroupCatchTimeSeries", "^flagF_",
			"The vectors indicate whether a catch time series is used for catch rather than fleet dynamics model (0=no, 1=yes)", "", BOOLEANARRAY);
}

/**
 * bm->FISHERYtarget = AllocInit2DArrayInt(bm->K_num_fished_sp, bm->K_num_fisheries, 0);
 */
void createFisheryXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int index;

	/* Create a node for each functional group*/
	for (index = 0; index < bm->K_num_fisheries; index++)
		groupNode = createAtlantisXMLNode(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[index].fisheryCode, "", "", "");
}
/**
 * \brief Creates the fishing scenario xml.
 *
 *
 */
void FisheryScenarioFlags(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Scenario_Flags", "Scenario specification flags", "", "");

	createHarvestParamXML(
			bm,
			fp,
			groupingNode,
			flagchangeSEL_id,
			"SelectivityChangeFlag",
			"_changeSEL$",
			"Flag indicating whether the selectivity for the specific fishery changes through time. 0=no, 1=yes. If any of these are set flagchangesel to 1 then set to 1 too",
			"", BOOLEAN, "0");
	createHarvestParamXML(
			bm,
			fp,
			groupingNode,
			flagchangeP_id,
			"CoverageChangeFlag",
			"_changeP$",
			" Flag indicating whether the coverage of a specific fishery changes through time. 0=no, 1=yes If any of these are set flagchangep to 1 then set to 1 too",
			"", BOOLEAN, "0");
	createHarvestParamXML(
			bm,
			fp,
			groupingNode,
			flagchangeSWEPT_id,
			"SweptAreaChangeFlag",
			"_changeSWEPT$",
			"Flag indicating whether the swept area of the gear used by a specific fishery changes through time. 0=no, 1=yes. If any of these are set to 1 then set flagchangeswept to 1 too",
			"", BOOLEAN, "0");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, flagQchange_id, "GroupCatchabilityChangesFlag", "^flagQchange_",
			"Flag indicating whether catchabiity of a group to a fishery changes through time. 0=no, 1=yes,", "", BOOLEAN);
	createHarvestFisheryGroupParamXML(
			bm,
			fp,
			groupingNode,
			flagFchange_id,
			"GroupMortalityChangesFlag",
			"^flagFchange_",
			"Flag indicating whether fishing mortality value of a group (if being used to force the model) changes for a fishery changes through time. 0=no, 1=yes",
			"", BOOLEAN);
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, flagchangeDISCRD_id, "GroupDiscardingChangesFlag", "^flagchangeDISCRD_",
			"Flag indicating whether discarding of a group by a fishery changes through time. 0=no, 1=yes", "", BOOLEAN);

	createNode(fp, groupingNode, "k_mismatch", "Reduction in effectiveness of gear due to mismatch in watercolumn of gear and vertebrates", "", BOOLEAN, "0.25");

	/* Might need a new sub-group here */

	parseFile(
			bm,
			fp,
			groupingNode,
			"FisheryTargetSpecies",
			"^target_",
			" Identify chief target species for each fishery - when determining effort allocation, the expected CPUE of these species is used to select (or weight) potential fishing sites",
			"", BOOLEANARRAY, bm->K_num_tot_sp, TRUE, createFisheryXMLNodes, TargetSpeciesXML);

	parseFile(bm, fp, groupingNode, "CatchAgeDistributions", "^CatchTS_agedistrib",
			"Catch by age distribution for conditioning time series of catch (if used)", "", FLOATARRAY, bm->K_num_max_cohort, TRUE,
			InitAgeStructuredSpeciesXML, AgeCatchDistributionXML);

	createNode(fp, groupingNode, "highgrade_thresh",
			"Proportion of catch which defines perferred target size (so if CatchTS value > highgrade_thresh this is preferred cohort)", "", FLOAT, "0.1");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, q_id, "GroupCatchability", "^q_", "Catchability per fished group per fishery", "", FLOATARRAY);
}

/**
 * General Vessel Characteristics
 *
 */
void GeneralVesselCharateristics(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "General_Vessel_Characteristics",
			"General vessel characteristics (specific characteristics are in the economics parameter file )", "", "");

	createNode(fp, groupingNode, "Speed_boat", "Speed of average fishing vessel", "m.hr-1 ", FLOAT, "9260");
	createNode(fp, groupingNode, "Speed_recboat", "Speed of average recreational fishing vessel ", "m.hr-1 ", FLOAT, "9260");
	createNode(fp, groupingNode, "KDEP_fishery", "Sediment penetration depth of fishing gear", "m", FLOAT, "0.1");
}

/*
 * Fisheries habitat association.
 */
void FisheryHabitat(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishery_Habitat", "Fisheries habitat association", "", "");

	parseFile(
			bm,
			fp,
			groupingNode,
			"FisheryHabitats",
			"^habitat_",
			"Vectors indicating which habitats each fishery can operate in. \n1 = in the habitat, 0 = excluded from the habitat. \nThe list of habitats are BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon",
			"", BOOLEAN, bm->K_num_cover_types, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	//TODO possibly should be in management */
	createHarvestParamXML(bm, fp, groupingNode, maxFCdepth_id, "MaxSeaFloorDepth", "_maxdepth$",
			"Maximum seafloor depths fishery will act over (so if won't fish deeper than 1500m put 1500 here)", "m", FLOAT, "1 - 1805");

	createHarvestParamXML(bm, fp, groupingNode, minFCdepth_id, "MinSeaFloorDepth", "_mindepth$",
				"Min seafloor depths fishery will act over", "m", FLOAT, "1 - 1805");

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Habitat_Patchiness", "Habitat patchiness parameters for fishing",
			"", "");
	createNode(fp, childGroupingNode, "k_pattern", "", "", FLOAT, "0.0");
	createNode(fp, childGroupingNode, "k_patches", "", "", FLOAT, "2.0");

	parseFile(bm, fp, childGroupingNode, "BoxHabitatProportion", "^k_cover", "", "", FLOATARRAY, bm->nbox, TRUE, createFisheryXMLNodes, FisheriesKCoverXML);
}

/*
 * Fisheries time values.
 */
void FisheryTimeValues(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishery_Times", "Fisheries time values", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, imposecatchstart_id, "GroupFisheryStartDay", "^imposecatchstart_",
			"Catch time series start dates (day from run start)", "", INTEGER);
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, imposecatchend_id, "GroupFisheryEndDay", "^imposecatchend_",
			"Catch time series end dates (day from run start)", "", INTEGER);
}

/*
 * Fisheries reporting
 */
void CatchReportingValues(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Catch_Reporting", "Catch reporting", "", "");

	createHarvestFisheryGroupParamXML(
			bm,
			fp,
			groupingNode,
			FC_reportscale_id,
			"CatchReportingScale",
			"^reportscale_",
			" Scalar for imposed catches to scale from reported catches to total catches (including misreporting) \nFor example if there was an additional 25% of the catch that was not reported, so that total catch was equal to 125% of official reported catch then the scalar should be set to 1.25 here.",
			"", FLOATARRAY);
}

/*
 * Fishing mortality
 */
void FishingMortalityXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Mortality", "Fishing mortality values.", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, mFC_id, "ForcedFishingMortality", "^mFC_",
			"Forced fishing mortality rates - one entry per fishery", "", FLOATARRAY);
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, mFC_start_age_id, "ForcedFishingAgeClass", "_mFC_startage$",
			"Age class forced fishing mortality rates begin being imposed - one entry per fishery", "", INTEGERARRAY);
}

/*
 * Fishing selectivity
 */
void FishingSelectivityXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, selGroupNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Selectivity", "Fishing selectivity values.", "", "");

	createHarvestFisheryGroupParamXML(
			bm,
			fp,
			groupingNode,
			sel_id,
			"GroupSelectivity",
			"^sel_.*[^dv]$",
			"Selectivity parameters per fishery per group. \nFor the invertebrate functional groups take into account the range of possible sizes of those animals and adjust the selectivity accordingly (e.g. BFS represents many of shallow filter feeders not just scallops so the selectivity is set below what it would be for scallops alone)",
			"", FLOATARRAY);
	parseFile(
			bm,
			fp,
			groupingNode,
			"ConstantAgeGroupSelectivity",
			"^sel_.*[dv]$",
			"Constant selectivity per cohort or stage for each group (for the invertebrates it is identical to the entries above for constant selectivity regardless of size. \nThe following vectors are the selectivities per maturity level for each species for each fishery it is captured in.",
			"", FLOATARRAY, bm->K_num_fisheries, TRUE, InitAgeStructuredSpeciesXML, GroupCatchSelectivityXMLFunction);

	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Selectivity_Curve", "Selectivity curve parameters", "", "");
	createHarvestParamXML(bm, fp, selGroupNode, sel_b_id, "LogisticSelCurveB", "sel_b$", "Logistic selectivity curve parameters - the b parameter", "", FLOAT,
			"0.0 - 0.2");
	createHarvestParamXML(bm, fp, selGroupNode, sel_lsm_id, "LogisticSelCurveInflectionPoint", "sel_lsm$", "Inflexion point of the logistic selectivity curve",
			"", FLOAT, "0.0 - 40.0");
	createHarvestParamXML(bm, fp, selGroupNode, sel_normsigma_id, "CurveSpread", "sel_normsigma$", "Measure of spread of normal selectivity curve", "", FLOAT,
			"0.0 - 70.0");

	createHarvestParamXML(bm, fp, selGroupNode, sel_normlsm_id, "ModalLength", "sel_normlsm$", "Modal length of the normal selectivity curve", "", FLOAT,
			"0.0 - 100.0");

	createHarvestParamXML(bm, fp, selGroupNode, sel_lognormsigma_id, "LognormalCurveSpread", "sel_lognormsigma$",
			"Measure of spread of lognormal selectivity curve", "", FLOAT, "0.0");

	createHarvestParamXML(bm, fp, selGroupNode, sel_lognormlsm_id, "LognormalCurveModalLength", "sel_lognormlsm$",
			"Modal length of the lognormal selectivity curve", "", FLOAT, "0.0");

	createHarvestParamXML(bm, fp, selGroupNode, sel_gammasigma_id, "GammaCurveSpread", "sel_gammasigma$", "Measure of spread of gamma selectivity curve", "",
			FLOAT, "0.0 - 400.0");
	createHarvestParamXML(bm, fp, selGroupNode, sel_gammalsm_id, "GammaCurveModalLength", "sel_gammalsm$", "Modal length of the gamma selectivity curvee", "",
			FLOAT, "0.0 - 120.0");
	createHarvestParamXML(bm, fp, selGroupNode, sel_bisigma_id, "biModalCurveSpread", "sel_bisigma$",
			"Measure of spread of bi-modal 'normal' selectivity curve", "", FLOAT, "0.0");
	createHarvestParamXML(bm, fp, selGroupNode, sel_bilsm1_id, "BimodalCurveLeftModalLength", "sel_bilsm1$",
			"Leftside modal length of the bimodal 'normal' selectivity curve", "", FLOAT, "0.0");
	createHarvestParamXML(bm, fp, selGroupNode, sel_bilsm2_id, "BimodalCurveRightModalLength", "sel_bilsm2$",
			"Rightside modal length of the bimodal 'normal' selectivity curve", "", FLOAT, "0.0");

}
/*
 * Fishing Escapement
 */
void FishingEscapmentXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Escapment", "Fishing escapement values.", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, p_escape_id, "EscapeProportion", "^p_escape_", "Proportion that escape per fishery per group", "",
			FLOATARRAY);
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, Ka_escape_id, "EscapeCoefficient", "^Ka_escape_",
			"Coefficient of escape for size based escapement", "", FLOATARRAY);
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, Kb_escape_id, "EscapeExponent", "^Kb_escape_", "Exponent of escape for size based escapement", "",
			FLOATARRAY);
}

/*
 * Fishing Discarding
 */
void FishingDiscardingXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, node, selGroupNode, lookupNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Discarding", "Fishing Discarding Parameters.", "", "");

	createNode(fp, groupingNode, "prop_within", "Proportion of quota which when exceeded will see fisheries begin high grading", "", FLOAT, "0.9");
	createNode(fp, groupingNode, "salethresh", "Proportion of maximum market value below which fishery will begin market-based discarding", "", FLOAT, "0.1");

	createHarvestParamXML(bm, fp, groupingNode, maxsaleprice_id, "MaxSalePrice", "_maxsaleprice$", "Maximum Sale Price", "Monetary unit ($) per kilo", FLOAT,
			"1.0 - 100.0");

	parseFile(
			bm,
			fp,
			groupingNode,
			"DiscardAgeDistributions",
			"^DiscardTS_agedistrib",
			"Discard by age distribution for conditioning time series of discard (if used). \nNote that for CEP and PWN only the first 2 entries are effective.",
			"", FLOATARRAY, bm->K_num_max_cohort, TRUE, InitAgeStructuredSpeciesXML, AgeDiscardDistributionXML);

	parseFile(bm, fp, groupingNode, "ProportionDiscarding", "^FCcocatch",
			"Proportional discarding of biomass of a species based on catch of another species (e.g. ratio of kg of FPS discarded for each kg of PWN landed",
			"", FLOATARRAY, bm->K_num_tot_sp, TRUE, createImpactedSpeciesXMLNodes, ProportionalBiomassDiscardingXML);

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, FFCDR_id, "FixedDiscardProportion", "^FFCDR_[A-Z]{2,3}$",
			"Fixed proportion of the catch discarded for each group.", "", FLOATARRAY);
	node = createHarvestFisheryGroupParamXML(bm, fp, groupingNode, FC_case_id, "AgeDependantDiscarding", "^FC_case",
			"Which version of the age-dependent discarding distribution to use for which fishery (currently only two options A=0 and B=1)", "", LOOKUPARRAY);

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Use the values in AgeGroupConstantDiscardingA");
	createAtlantisLookupValueXML(lookupNode, "1", "Use the values in AgeGroupConstantDiscardingB");

	parseFile(bm, fp, groupingNode, "AgeGroupConstantDiscardingA", "^FFCDR_.*chrt$",
			"Constant discards per cohort per group. Note that for CEP only the first 2 entries are effective.", "", FLOATARRAY, bm->K_num_max_cohort, TRUE,
			InitAgeStructuredSpeciesXML, AgeGroupConstantDiscardsXML);

	parseFile(bm, fp, groupingNode, "AgeGroupConstantDiscardingB", "^FFCDR_.*chrtB$",
			"Constant discards per cohort per group. Note that this is entry 1 for the purposes of FC_case above (for the vertebrates only)", "", FLOATARRAY,
			bm->K_num_max_cohort, TRUE, InitVertSpeciesZeroValuesXML, AgeGroupConstantDiscardsXML);

	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Size_Based_Discarding", "Size based discarding parameters.", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, FCthreshli_id, "SizeBasedDiscarding", "^FCthreshli_",
			"Size based discarding. Threshold length below which the group is disarded for each fishery.", "cm", FLOATARRAY);

	parseFileSingleLine(bm, fp, selGroupNode, "IncidentalMortality", "invert_incidmort",
			"Proportion of the discarded undersize animals that survive discarding", "", FLOAT, "", TRUE, createImpactedSpeciesXMLNodes, IncidentalMortalityXML);

	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, incidmort_id, "IncidentalMortality", "^incidmort_",
			"Proportion of the discarded undersize animals that survive discarding", "", FLOATARRAY);
	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, k_retain_id, "ProportionRetained", "^k_retain_",
			"Proportion of the undersize that are retained (illegally)", "", FLOATARRAY);
	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, k_waste_id, "ProportionDiscardedWaste", "^k_waste_",
			"Proportion of catch of that is discarded as waste (guts, skin etc).", "", FLOATARRAY);
}

/*
 * Fishing gear
 */
void FishingGearXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Gear", "Fishing gear parameters..", "", "");

	createHarvestParamXML(bm, fp, groupingNode, swept_area_id, "FishingGearSweptArea", "_sweptarea$",
			"Swept area of each piece of fishing gear or shot (in m3) in an average day", "m^3", FLOAT, "0 - 1080000000000");

	//
	//	parseFile(
	//			bm,
	//			fp,
	//			groupingNode,
	//			"GearConflictBetweenFisheries",
	//			"^gear_conflict_",
	//			"Vectors indicating which gears conflict",
	//			"",
	//			BOOLEANARRAY, bm->K_num_fisheries,
	//			createFisheryXMLNodes,
	//			FisheriesgearConflictXML);

}

//
///*
// * Fishing Spatial Management
// */
//void SpatialManagementXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
//	xmlNodePtr groupingNode;
//	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Spatial_Management", "Fisheries Spatial Management", "", "");
//
//	createHarvestParamXML(bm, fp, groupingNode, infringe_id, "ProportionInfringement", "_infringe", "Infringement (as proportion of uncontrolled effort)", "", FLOAT, "0.0");
//
//	parseFile(
//		bm,
//		fp,
//		groupingNode,
//		"CellMPAStatus",
//		"^MPA",
//		"General MPA status of the cell with regard to the specific fishery (proportion of cell open to fishing). 1.0=fishing allowed, 0.0=no fishing allowed, fractions represent some fishing allowed.",
//		"",
//		FLOATARRAY, bm->nbox,
//		createFisheryXMLNodes, CellMPAProportionXML);
//	parseFile(
//		bm,	fp,
//		groupingNode,
//		"MPAEndangered",
//		"^MPAendangered",
//		"MPA's imposed when threatened groups trigger spatial management for the fishery. 1.0=fishing allowed, 0.0=no fishing allowed, fractions represent some fishing allowed.",
//		"",
//		FLOATARRAY, bm->nbox,
//		createFisheryXMLNodes,	MPAEndangeredXML);
//
//	parseFile(
//		bm,	fp,
//		groupingNode,
//		"MPAOverFished",
//		"^MPAoverfished",
//		"MPA imposed if a fished judged as overfished has TAC exceeded (like in US style management)",
//		"",
//		FLOATARRAY, bm->nbox,
//		createFishedSpeciesXMLNodes, MPAoverfishedXML);
//
//}
/*
 * Changes in fisheries over time.
 */
void FisheryChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, selGroupNode, node, lookupNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishery_Change",
			"Scenario specification - changing fisheries conditions over time", "", "");

	/* not sure about the grouping of these nodes */
	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Selectivity_Change", "Selectivity curve change parameters", "", "");
	createHarvestParamXML(bm, fp, selGroupNode, SEL_num_changes_id, "SelectivityChange", "_sel_changes$", "Changes in selectivity through time", "", INTEGER,
			"1");

	parseFile(
			bm,
			fp,
			selGroupNode,
			"Start",
			"^SELchange_start_",
			"Arrays to indicate when each change in selectivity begins (days from run start). \nThere must be as many entries in this array as there are number of changes in selectivity for that fishery",
			"", INTEGERARRAY, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	node
			= parseFile(
					bm,
					fp,
					selGroupNode,
					"NewCurve",
					"^SELchange_curve_",
					"Arrays to indicate new form of the selectivity for that group. select curve: \n0=const, \n1=logistic, \n2=norm, \n3=lognorm, \n4=gamma. \nThere must be as many entries in this array as there are number of changes in selectivity for that group.",
					"", LOOKUPARRAY, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Constant");
	createAtlantisLookupValueXML(lookupNode, "1", "Logistic");
	createAtlantisLookupValueXML(lookupNode, "2", "Norm");
	createAtlantisLookupValueXML(lookupNode, "3", "lognorm");
	createAtlantisLookupValueXML(lookupNode, "4", "gamma");

	parseFile(
			bm,
			fp,
			selGroupNode,
			"ConstantValueAddition",
			"^SELchange_addlsm_",
			"Arrays to indicate change in lsm of selectivity curve for each change in selectivity for the fishery. If a constant selectivity is being used than this parameter indicates the change in this constant value. There must be as many entries in this array as there are number of changes in selectivity for that group.",
			"", FLOAT, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	parseFile(
			bm,
			fp,
			selGroupNode,
			"SigmaValueAddition",
			"^SELchange_addsigma_",
			"Arrays to indicate change in sigma of selectivity curve for each change in selectivity for the fishery. There must be as many entries in this array as there are number of changes in selectivity for that group.",
			"", FLOAT, -1, TRUE, createFisheryXMLNodes, FisheryLastXMLFunction);

	/* */
	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Coverage_Change", "Changes in fishery coverage.", "", "");
	createHarvestParamXML(bm, fp, selGroupNode, P_num_changes_id, "NumCoverageChanges", "_p_changes$", "Change in fisheries coverage through time", "",
			INTEGER, "1");

	createFisheryChangeXML(bm, fp, doc, selGroupNode, "Pchange", "fishing coverage", "K_cover");

	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Swept_change", "Changes in fishing gear swept area.", "", "");
	createHarvestParamXML(bm, fp, selGroupNode, SWEPT_num_changes_id, "NumSweptAreaChanges", "_swept_changes$", "number of changes in fishing gear swept area",
			"", INTEGER, "1");

	createFisheryChangeXML(bm, fp, doc, selGroupNode, "SWEPTchange", "swept area", "swept_area");

	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Discard_Changes", "Changes in discarding through time.", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, DISCRD_num_changes_id, "DiscardingChanges", "_discard_changes$", "Number of changes in discarding",
			"", INTEGER);

	parseFile(
			bm,
			fp,
			selGroupNode,
			"Start",
			"^DISCRDchange_start_",
			"Arrays to indicate when each change in discarding begins (days from run start). \nThere must be as many entries in this array as the MAXIMUM number of changes in discarding across all groups (e.g. if the highest number of changes in a single fishery by a single group is 6 then there must be 6 entries etc).",
			"d", INTEGERARRAY, -1, TRUE, createFishedSpeciesXMLNodes, SpeciesLastXMLFunction);

	parseFile(
			bm,
			fp,
			selGroupNode,
			"ChangeThreshMult",
			"^DISCRDchange_threshmult_",
			"Arrays to indicate new minimum legal size limit for fishery. \nIts a multiplication factor relative to the original minimum size. There must be as many entries in this array as the MAXIMUM number of changes in discarding for any group.",
			"d", FLOATARRAY, -1, TRUE, createFishedSpeciesXMLNodes, SpeciesLastXMLFunction);

	parseFile(
			bm,
			fp,
			selGroupNode,
			"RetainMult",
			"^DISCRDchange_retainmult_",
			"Arrays to indicate new proportion of undersize fish retained. \nIts a multiplication factor relative to the original proportion retained. There must be as many entries in this array as the MAXIMUM number of changes in discarding for any group.",
			"", FLOATARRAY, -1, TRUE, createFishedSpeciesXMLNodes, SpeciesLastXMLFunction);

	parseFile(
			bm,
			fp,
			selGroupNode,
			"DiscardMult",
			"^DISCRDchange_discardmult_",
			"Arrays to indicate new level of discarding for that group. \nThere must be as many entries in this array as the MAXIMUM number of changes in discarding for any group. It a a multiplcation factor relative to the original level of discarding (if using constant rates) or wastes (guts/skin) disposed of (if using size based discarding).",
			"", FLOATARRAY, -1, TRUE, createFishedSpeciesXMLNodes, SpeciesLastXMLFunction);

	/* not sure about the grouping of these nodes */
	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Catchability_Change", "Changes in catchability through time", "", "");

	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, Q_num_changes_id, "CatchabilityChanges", "_q_changes$", "Number of changes of catchability", "",
			INTEGER);

	createFishedGroupsChangeXML(bm, fp, doc, selGroupNode, "Qchange", "catchability");

	/* not sure about the grouping of these nodes */
	selGroupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Mortality_Change", "Changes in fishing mortality through time",
			"", "");

	createHarvestFisheryGroupParamXML(bm, fp, selGroupNode, mFC_num_changes_id, "FishingMortalityChanges", "_mFC_changes$",
			"Number of changes of fishing mortality", "", INTEGER);

	createFishedGroupsChangeXML(bm, fp, doc, selGroupNode, "mFCchange", "fishing mortality");

}

void convertHarvestToXML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL) {
		quit("Cannot open harvest input file. \n");
	}

	doc = xmlNewDoc((unsigned char *) "1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP], NULL);
	addNodeProperty(rootnode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP][ATTRIBUTE_NAME], "AtlantisHarvest");

	xmlDocSetRootElement(doc, rootnode);

	FisheryFlagXML(bm, fp, doc, rootnode);
	FisheryCatchTimeXML(bm, fp, doc, rootnode);
	FisheryScenarioFlags(bm, fp, doc, rootnode);
	GeneralVesselCharateristics(bm, fp, doc, rootnode);
	FisheryHabitat(bm, fp, doc, rootnode);
	FisheryTimeValues(bm, fp, doc, rootnode);
	CatchReportingValues(bm, fp, doc, rootnode);
	FishingMortalityXML(bm, fp, doc, rootnode);
	FishingSelectivityXML(bm, fp, doc, rootnode);
	FishingEscapmentXML(bm, fp, doc, rootnode);
	FishingDiscardingXML(bm, fp, doc, rootnode);
	FishingGearXML(bm, fp, doc, rootnode);
	//SpatialManagementXML(bm, fp, doc, rootnode);
	FisheryChangeXML(bm, fp, doc, rootnode);

	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();
	// quit("");

	return;
}
