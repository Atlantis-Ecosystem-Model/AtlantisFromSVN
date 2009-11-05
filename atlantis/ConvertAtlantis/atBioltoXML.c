/**

 \file
 \brief This file contains functions to convert the biology prm file to an XML file.




 Changes:

	31-03-2009 Bec Gorton
	Got rid of the getNodeValue function as it did not allow for freeing the memory allocated in the execute_xpath_expression
	function call. This has been replaced by doesNodeExist which can be used to check if a node exists.
	Have created a new function where you pass a string to it and the node string is copied into that string. This means
	we can free the node allocated in the execute_xpath_expression function.


	14-04-2009 Bec Gorton
	Added code to split the normal prey avail and the detritus prey avail. These values are now stored in the DetritusSedimentFoodAvail
	xml element.

	15-05-2009 Bec Gorton
	Changed the structure of the XML document to use a more generic Attribute structure.
	constant use of the word flag - this will now only be used when
	the attribute is a boolean.

	10-06-2009 Bec Gorton
	Change the names of many of the attributes to try and have a similar structure throughout the document.


	10-06-2009 Bec Gorton
	Added the SEAGRASS invertebrate type.


	10-06-2009 Bec Gorton
	Added the SEAGRASS invertebrate type.

	15-06-2009 Bec Gorton
	Changed the k_trans value to be a species parameter. The k_trans value is now used for the
	BFS, BFF and BFD values. For the rest of the groups 1.0 is used. parseFileSingleLine is used in convertAtlantis
	to create the new XML.

	09-07-2009 Bec Gorton
	Change the biology XML to contain a number of additional values:
	- the type of the parameters are stored. The possible types are defined in AtlantisXMLAttributeTypeStrings.
	- the possible value are also added with the LOOKUP attribute type.
	- the recommended values

	04-11-2009 Bec Gorton
	Merged the k_SED functionality in the trunk into the bec-dev branch.

	16-08-2009 Bec Gorton
	Merged in the q10 species parameter.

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
#include <atecologylib.h>
#include "convertXML.h"
#include "atXMLUtil.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

static regmatch_t pmatch[32];
char *cohortStrings[] = { "juv", "adult" };

extern int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAgeStructuredSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitInvertSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
		}
	}
}
/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAGESTRUCTUREDBIOMASSSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitInvertSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  "", "", "0");
		}
	}
}

void InitSpeciesQ10ValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {
	char valueStr[20];
	xmlNodePtr attributeGroupNode, attributeGroup;
	FPTYPE Q10;
	int guild;

	/* Get the generic Q10 value */
	/* Temperature effects */
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent->doc->children, "PhysicalChemical");
	if (attributeGroupNode == NULL)
		quit("Chemical_Limitation attribute group not found.\n");
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Temperature_Effects");
	if (attributeGroup == NULL)
		quit("Temperature_Effects attribute group not found.\n");

	Q10 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Q10");

	sprintf(valueStr, "%f", Q10);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  "", "", "0");
		}
	}

}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitInvertEfficiencyXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			if (	FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == SEAGRASS
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "1.0");
			else
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the predator data.
 */
xmlNodePtr InitOxygenXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			if (	FunctGroupArray[guild].invert_type == PL_BACT
					|| FunctGroupArray[guild].invert_type == SED_BACT
					|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
					|| FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == SM_INF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == SED_EP_FF) {
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "0.0");

			}
		}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the predator data.
 */
xmlNodePtr InitPredatorXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isPredator == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "0.0");
		}
	}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the invertebrate predator data.
 */
xmlNodePtr InitInvertPredatorXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, "", "", "0.0");
		}
	}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the invertebrate consumer data.
 */
xmlNodePtr InitInvertConsumerXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units, int value) {

	int guild;
	xmlNodePtr newNode;
	char valueStr[20];
	sprintf(valueStr, "%d", value);

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isConsumer == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", valueStr);
		}
	}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitBiomassSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (strlen(FunctGroupArray[guild].name) > 0) {
			if (FunctGroupArray[guild].groupType == BIOMASS) {
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitPrimaryProducerSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (strlen(FunctGroupArray[guild].name) > 0) {
			if (FunctGroupArray[guild].groupType == BIOMASS &&
					(
							FunctGroupArray[guild].invert_type == LG_PHY
							|| FunctGroupArray[guild].invert_type == SM_PHY
							|| FunctGroupArray[guild].invert_type == DINOFLAG
							|| FunctGroupArray[guild].invert_type == PHYTOBEN
							|| FunctGroupArray[guild].invert_type == SEAGRASS
							|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)) {

				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "0.0");
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitVertSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
		}
	}
}


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitSpeciesValuesXML(MSEBoxModel *bm, xmlNodePtr parent, char *valueStr) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,"", "", valueStr);
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	InitSpeciesValuesXML(bm, parent, "0.0");
}

/**
 *	\brief Create a node for all groups with a value of 1.0
 */
void InitSpeciesOneValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	InitSpeciesValuesXML(bm, parent, "1.0");
}


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAdJuvSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

		switch (FunctGroupArray[guild].groupType) {
		case BIOMASS: /* Do nothing */
			break;
		case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
		case AGE_STRUCTURED:
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
			break;
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAdJuvVertSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
		}
	}
}

/**
 Want the XML for these parameter to be:
 <StockStructure>
 <FPL>
 </FPL>
 </StockStructure>
 */
void SpeciesXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char speciesStr[50];
	char *strPtr;
	int speciesIndex;

	strcpy(speciesStr, str);
	strPtr = strchr(speciesStr, '_');
	*strPtr = '\0';
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
}

/**
 */
void SpeciesLastXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	int speciesIndex;

	speciesStr = strchr(str, '_');
	speciesStr++;
	while (strchr(speciesStr, '_') != NULL) {
		speciesStr = strchr(speciesStr, '_');
		speciesStr++;
	}

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
}

void InitMinDepthXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
		}
	}
}

void InitMaxDepthXML(MSEBoxModel *bm, xmlNodePtr parent) {
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", MAXSEDIMENTDEPTHSTR);
		}
	}
}
void MinDepthXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (guild == BFFguild_id || guild == BFDguild_id || guild == BMDguild_id) {
			setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  valueStr);
		}
	}
}

void MaxDepthXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	int guild;
	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (guild == BFSguild_id || guild == BMLguild_id || guild == BMSguild_id) {
			setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  valueStr);
		}
	}
}

void KTransXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (guild == BFSguild_id) {
			setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  valueStr);
		}
	}
}

/**
 */
xmlNodePtr createSpeciesParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent,
		int paramID, char *tag, char *regEx, char *comment, char *units, int type, char *recommendedValue) {
	char *speciesStr = NULL;
	int buflen = 5000;
	char ch, buf[5000], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[5000];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int guild;

	at_compileRegExpression(&regBuffer, regEx);
	printf("Reading in %s values, paramID = %d\n", tag, paramID);

	fseek(inputFP, 0L, 0);

	/* Check to see if the parent node already exists
	 * If not create the new node.
	 * This allows for cases when we want to pre fill have values in the tree.
	 * */

	newNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag);
	if(newNode == NULL)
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
				case flag_id:
				case flagdem_id:
				case flagplankfish_id:
				case isbird_id:
				case isshark_id:
				case ismammal_id:
				case flagbearlive_id:
				case feed_while_spawn_id:
				case flagtempsensitive_id:
				case flagmother_id:
				case flagrecruit_id:
				case flagrecpeak_id:
				case flaglocalrecruit_id:
				case flagq10eff_id:
				case q10_id:
				case predcase_id:
				case recover_start_id:
				case Recruit_Period_id:
				case flagseperate_id:
				case Kcov_juv_id:
				case Bcov_juv_id:
				case Kcov_ad_id:
				case Bcov_ad_id:
				case KL_id:
				case KU_id:
				case KUP_id:
				case KLP_id:
				case KDEP_id:
				case KWSR_id:
				case KWRR_id:
				case recover_mult_id:
				case BHbeta_id:
				case BHalpha_id:
				case Rbeta_id:
				case Ralpha_id:
				case PP_id:
				case hta_id:
				case htb_id:
				case pR_id:
				case li_a_id:
				case li_b_id:
				case KA_id:
				case KB_id:
				case KSPA_id:
				case FSP_id:
				case vlb_id:
				case E1_id:
				case E2_id:
				case E3_id:
				case E4_id:
				case FDMort_id:
				case FDG_id:
				case FDGDL_id:
				case FDGDR_id:
				case KTUR_id:
				case KIRR_id:
				case vl_id:
				case ht_id:
				case KN_id:
				case KS_id:
				case KF_id:
				case KLYS_id:
				case mD_id:
				case mO_id:
				case mS_id:
				case KO2_id:
				case KO2LIM_id:
				case FSBDR_id:
				case age_structured_prey_id:

					speciesStr = varStr + strlen(paramStrings[paramID]);
					break;

				case low_id:
				case max_id:
				case sat_id:
				case thresh_id:
				case flux_thresh_id:
				case flux_damp_id:
					strcpy(strPtr, varStr);
					(*strstr(strPtr, paramStrings[paramID])) = '\0';
					speciesStr = strPtr;
					break;

				case KI_T15_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("KI_");
					(*strstr(speciesStr, "_")) = '\0';
					break;
				case habitat_dependent_id:
					/* Note the different order of the sprintf - this is intentional. These
					 * parameters have the format "FPS_habdepend"
					 */

					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;
					break;

				case ddepend_move_id:
				case Recruit_Time_id:
				case spawn_period_id:
				case age_mat_id:
				case catcheater_id:
					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;
					break;

				case flagactive_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("flag");
					(*strstr(speciesStr, "day")) = '\0';
					break;

				case vla_T15_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("vla_");
					(*strstr(speciesStr, "_T15")) = '\0';
					break;

				case min_move_temp_id:
				case max_move_temp_id:
				case log_mult_id:
				case min_spawn_temp_id:
				case max_spawn_temp_id:
				case AgeClassSize_id:
					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;
					break;

				case Speed_id:
					speciesStr = varStr + strlen("Speed_");
					break;

				case mS_T15_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("mS_");
					(*strstr(speciesStr, "_T15")) = '\0';
					break;
				case num_migrate_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("flag");

					if (speciesStr[0] == 'j') {
						speciesStr++;
					}

					(*strstr(speciesStr, "Migrate")) = '\0';
					break;

				default:
					quit("createSpeciesParamXML: paramID not found = %d\n", paramID);

				}

				printf("varStr = %s\n", varStr);
				/* Get the groupCode */
				guild = getFunctionalGroupIndex(bm, speciesStr);
				if(guild != -1){

					/* Get the next token. */
					valuestr = strtok(NULL, seps);
					/* Set the group attribute - if the node does not already exist it will be created */
					setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, valuestr);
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
xmlNodePtr createSpeciesCohortParamXML(MSEBoxModel *bm, FILE *inputFP, xmlDocPtr doc, xmlNodePtr parent, int paramID, char *tag, char *regEx,
	char *comment, char *units, int type, char *recommendedValue) {
	char *speciesStr = NULL;
	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[500];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int cohort, speciesIndex;
	char commentString[200];
	int size = 0;

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

	at_compileRegExpression(&regBuffer, regEx);

	fseek(inputFP, 0L, 0);
	printf("tag = %s\n", tag);

	/* Does the attribute node already exist? If not create it */
	newNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent,  tag);
	if(newNode == NULL)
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

			// Get the first token in the line.
			varStr = strtok(tempBuf, seps);

			//printf("varStr  = %s\n", varStr);
			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {

				printf("varStr = %s\n", varStr);

				/* Assume all the values are adult unless a 'j' is found*/
				cohort = -1;

				/* Get the speciesName. */
				switch (paramID) {

				case Time_Spawn_id:

					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;

					break;

				case mL_T15_id:
				case mQ_T15_id:

					if (varStr[0] == 'j') {
						cohort = juv_id;
						varStr++;
					}
					speciesStr = varStr + strlen("mL_");

					if (speciesStr[0] == 'j') {
						cohort = juv_id;
						speciesStr++;
					}

					strcpy(strPtr, speciesStr);
					(*strstr(strPtr, "_T15")) = '\0';
					speciesStr = strPtr;
					break;

				default:
					quit("paramID not found = %d\n", paramID);

				}

				// Get the speciesIndex;
				speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

				/* Now we know what type of group it is. Check to see if a cohort should have been found */
				if (FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED) {
					if (cohort == -1)
						cohort = adult_id;

					if(paramID == Time_Spawn_id ){
						if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS)
							size = 2;
						else
							size = 1;
					}else{
						size = 2;
					}
				} else {
					cohort = juv_id;
					size = 1;
				}

				if (speciesIndex == -1)
					quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s\n", speciesStr, varStr, tag);

				/* Get the next token. */
				valuestr = strtok(NULL, seps);

				/* If there is more than one value in this node replace the correct value - else just set the node value */
				if(size > 1)
					setAtlantisXMLNodeValueReplace(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[speciesIndex].groupCode, valuestr, size, cohort);
				else
					setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[speciesIndex].groupCode, valuestr);
			}
		}
	}
	regfree(&(regBuffer));
	addNodeProperty(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	addNodeProperty(newNode, "AttributeRecommendedValue", recommendedValue);
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the invert food avail data.
 */
void InitspInvertEatXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {

			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
			}
		}
	}
}

/**
 Want the XML for these parameter to be:
 <InvertebrateFoodAvail>
 <ZM>
 </ZM>
 </VertebrateFoodAvail>
 */
void spInvertEatXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char seps[] = " ";
	char speciesStr[20];
	int cohort = -1;
	char sedimentValues[1000];
	char finalValues[1000];
	int sp;
	char *varStr;
	int speciesIndex;
	xmlNodePtr speciesNode, attributeGroupNode, attributeNode;

	sscanf(str, "pPREY%s", speciesStr);
	strcpy(sedimentValues, "");
	strcpy(finalValues, "");

	/* See if there is a cohort value on the end */
	if (isdigit(speciesStr[strlen(speciesStr) - 1])) {
		cohort = atoi(speciesStr + strlen(speciesStr) - 1) - 1;
		speciesStr[strlen(speciesStr) - 1] = '\0';
	}

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

	/* Split the last 5 values off the end */
	for (sp = 0; sp < (bm->K_num_tot_sp + bm->K_num_detritus); sp++) {

		if (sp == 0)
			varStr = strtok(valueStr, seps);
		else
			varStr = strtok(NULL, seps);

		if (sp < DLsedguild_id) {
			strcat(finalValues, " ");
			strcat(finalValues, varStr);
		} else {
			if (sp >= DLsedguild_id && sp <= DCsedguild_id) {
				strcat(sedimentValues, " ");
				strcat(sedimentValues, varStr);
			}
		}
	}

	/* If this is a biomass group then the cohort value will be -1 so set the group attribute value.
	 * Else get or create the species node and set the age class attribute node to the finalValues string.
	 */
	if (cohort != -1){
		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);

		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[cohort], finalValues);
	}else{
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  finalValues);
	}

	/* Now set the sediment detritus values.*/
	attributeGroupNode = parent->parent;
	attributeNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroupNode, "DetritusSedimentFoodAvail");
	if (cohort != -1){

		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[speciesIndex].groupCode);
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[cohort], sedimentValues);
	}else{
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[speciesIndex].groupCode, sedimentValues);
	}
}

/**
 Want the XML for these parameter to be:
 <VertebrateFoodAvail>
 <FPL>
 <juv>
 <juvprey>
 </juvprey>
 <adultprey>
 </adultprey>
 </juv>
 </FPL>
 </VertebrateFoodAvail>
 */
void spVERTEatXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char speciesStr[20];
	int i, j, sp;
	char seps[] = " ";
	char *varStr;
	char sedimentValues[1000];
	char finalValues[1000];
	char *tempValues;
	int speciesIndex;
	xmlNodePtr speciesNode;
	xmlNodePtr cohortNode;
	xmlNodePtr attributeGroupNode, attributeNode, ageClassNode;

	strcpy(sedimentValues, "");
	strcpy(finalValues, "");

	sscanf(str, "pPREY%d%s", &j, speciesStr);

	i = atoi(speciesStr + strlen(speciesStr) - 1);
	*(speciesStr + strlen(speciesStr) - 1) = '\0';
	j--;
	i--;

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);
	cohortNode = getOrCreateAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[i]);

	/* Split the last 3 values off the end */
	for (sp = 0; sp < (bm->K_num_tot_sp + bm->K_num_detritus); sp++) {

		if (sp == 0)
			varStr = strtok(valueStr, seps);
		else
			varStr = strtok(NULL, seps);

		if (sp < DLsedguild_id) {
			strcat(finalValues, " ");
			strcat(finalValues, varStr);

			//sprintf(finalValues, "%s %s", finalValues, varStr);
		} else {
			if (sp >= DLsedguild_id && sp <= DCsedguild_id) {
				strcat(sedimentValues, " ");
				strcat(sedimentValues, varStr);
			}
		}
	}

	/* Now find the node and set the value */
	setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, cohortStrings[j], finalValues);

	/* Now set the sediment detritus values.*/
	attributeGroupNode = parent->parent;
	attributeNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroupNode, "DetritusSedimentFoodAvail");
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[speciesIndex].groupCode);
	ageClassNode = getOrCreateAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[i]);

	/* See if there are already some values - if not use these one */
	tempValues = getNodeProperty(ageClassNode, AtlantisXMLObjectNAMES[ATLANTIS_AGE_CLASS_ATTRIBUTE][ATTRIBUTE_VALUE]);

	if (strcmp(sedimentValues, " 0 0 0") != 0) {
		if (tempValues == NULL || strcmp(tempValues, "0 0 0") == 0 || strlen(tempValues) == 0) {
			setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[i], sedimentValues);
		}
	}
	free(tempValues);
}

/**
 *	\brief Create the XML structure to hold the detritus sediment diet availability,
 */
void InitSedimentFoodAvailXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units, int type, int length) {

	int guild;
	xmlNodePtr newNode;
	xmlNodePtr groupNode;
	char lengthStr[100];

	sprintf(lengthStr, "%d", length);

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
	addNodeProperty(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	addNodeProperty(newNode, "ArrayLength", lengthStr);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
	//for (guild = 0; guild < (bm->K_num_tot_sp + bm->K_num_detritus); guild++) {

		if (FunctGroupArray[guild].isVertebrate == TRUE
				|| (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE)) {

			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "");

			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "0 0 0");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "0 0 0");
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */

//TODO: This XML structure might need to change.
void InitspVertEatXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	//xmlNodePtr newnode;
	xmlNodePtr cohortNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "juv", "", "", "");


			cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "juv", "", "", "");
		}
	}
}

/**
 Want the XML for these parameter to be:
 <VerticalDistribution>
 <FPL>
 <day>
 <adult>0.0 0.0 0.0 0.2 0.8</adult>
 <juv>0.0 0.0 0.0 0.2 0.8</juv>
 </day>
 <night>
 <adult>0.0 0.0 0.0 0.2 0.8</adult>
 <juv>0.0 0.0 0.0 0.2 0.8</juv>
 </night>
 </FPL>
 </VerticalDistribution>


 */
void VERTXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	char tempStr[50];
	char *speciesStr;
	int juvIndex = -1;
	char *lastLetter;
	int day_part = 0;
	char dayStr[10];
	xmlNodePtr speciesNode,  tempNode;
	int speciesIndex;

	strcpy(tempStr, str);
	// Find out if this is day or night.
	if (strstr(tempStr, "day")) {
		day_part = 1;
		sprintf(dayStr, "day");
	} else {
		sprintf(dayStr, "night");
	}

	speciesStr = strchr(tempStr, '_') + 1;

	lastLetter = speciesStr + strlen(speciesStr) - 1;
	if (*lastLetter == '1') {
		juvIndex = 1;
		*lastLetter = '\0';
	} else if (*lastLetter == '2') {
		juvIndex = 2;
		*lastLetter = '\0';
	}


	// Get the speciesIndex;
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);

	if (strcmp(speciesStr, "SB") == 0 || strcmp(speciesStr, "SP") == 0) {
		tempNode = getOrCreateAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr);

		/* Set the adult and juv values*/
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", valueStr);

	} else {
		/*  */
		switch (juvIndex) {
		case -1:
			setAtlantisXMLNodeValue(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr, valueStr);
			break;
		case 1:
			tempNode = getOrCreateAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr);
			setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", valueStr);
			break;
		case 2:
			tempNode = getOrCreateAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr);
			setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", valueStr);
			break;
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitVertDistributionXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	xmlNodePtr tempNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isVertebrate || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type
				== LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO) {

			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			tempNode = createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, groupNode, "day", "", "", "");
			/* If this is a vertebrate group add the adult and juv nodes*/
			if (FunctGroupArray[guild].isVertebrate) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", "", "", "");
			}

			tempNode = createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, groupNode, "night", "", "", "");
			/* If this is a vertebrate group add the adult and juv nodes*/
			if (FunctGroupArray[guild].isVertebrate) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", "", "", "");
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitVertSeasonalDistXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	xmlNodePtr cohortNode;
	int guild;
	int cohort;
	int season;
	char str[100];

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			for (cohort = 0; cohort <= 1; cohort++) {
				cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, cohortStrings[cohort], "", "", "");
				for (season = 1; season <= 4; season++) {
					sprintf(str, "season%d", season);
					createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, str, "", "", "");

				}
			}
		} else if (guild == BMLguild_id || guild == ZLguild_id) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
			cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");

			for (season = 1; season <= 4; season++) {
				sprintf(str, "season%d", season);
				createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, str, "", "",  "");
			}
		}
	}
}

/**
 Want the XML for these parameter to be:
 <SeasonalDistribution>
 <ZM>
 <adult>
 <season1>
 ..
 <season4>
 </adult>
 </ZM>
 </SeasonalDistribution>
 */
void VertSeasonalDistXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char speciesStr[20];
	int cohort = adult_id;
	int index;
	int speciesIndex;
	xmlNodePtr speciesNode, ageClassNode;
	char stockStr[100];

	sscanf(str, "F%s", speciesStr);

	if (strstr(speciesStr, "juv") != NULL) {
		cohort = juv_id;
		// Get rid of the 'juv' text on the end.
		*(speciesStr + strlen(speciesStr) - 3) = '\0';
	}
	index = atoi(speciesStr + strlen(speciesStr) - 1);

	if (index < 0)
		quit("VertSeasonalDistXMLFunction - Failed to get the index value %s\n", speciesStr);

	*(speciesStr + strlen(speciesStr) - 3) = '\0';

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);
	ageClassNode = getOrCreateAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[cohort]);
	sprintf(stockStr, "season%d", index);
	setAtlantisXMLNodeValue(ATLANTIS_TEMPORAL_ATTRIBUTE, ageClassNode, stockStr, valueStr);
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitDietAvailXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	xmlNodePtr newNode;
	//xmlNodePtr daynode;
	int guild;
	int vertGuild;

	/* Create a node for each functional group */
	for (vertGuild = 0; vertGuild < bm->K_num_tot_sp; vertGuild++) {
		if (FunctGroupArray[vertGuild].isVertebrate) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[vertGuild].groupCode, "", "", "");

			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

				if (FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO
						|| FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == SED_EP_FF
						|| FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {

					newNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, groupNode, FunctGroupArray[guild].groupCode, "", "", "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
				}
			}
		}
	}
}

/**
 Want the XML for these parameter to be:
 <AgeDietAvail>
 <FPL>
 <ZM></ZM>
 </FPL>
 </AgeDietAvail>
 */
void AgeDietXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char tempStr[50];
	char *speciesStr;
	char *strPtr;
	xmlNodePtr speciesNode;
	//char xpath[100];

	// copy the key to the key string.
	strcpy(tempStr, str);
	speciesStr = str + strlen(str) - 3;
	strcpy(tempStr, speciesStr);

	*speciesStr = '\0';
	strPtr = strchr(str, '_');
	strPtr++;

	/* Find the parent node in the tree*/
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, tempStr);

	if (strcmp(strPtr, "BM") == 0) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BMS", valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BMD", valueStr);
	} else if (strcmp(strPtr, "BF") == 0) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BFF", valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BFD", valueStr);
	} else {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode,strPtr , valueStr);
	}
}
/**
 Want the XML for these parameter to be:
 <ClearanceRate>
 <FPL>
 </FPL>
 </ClearanceRate>

 NOTE: This will only work if the adult values for CEP and PWN are before the j values.
 */
void InvertebrateClearanceRateXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char speciesStr[50];
	char *strPtr;
	int cohort = adult_id;
	int speciesIndex, append = FALSE;

	strcpy(speciesStr, str);
	strPtr = strchr(str, '_');
	strPtr++;

	if (strstr(strPtr, "_T15") != NULL)
		strPtr[strlen(strPtr) - 4] = '\0';

	printf("speciesStr  = %s\n", strPtr);
	if (strstr(speciesStr, "j") != NULL) {
		strPtr++;
		cohort = juv_id;
		append = TRUE;
	}
	speciesIndex = getFunctionalGroupIndex(bm, strPtr);

	/** if this group is an age structured biomass group then we want to either replace the juv or adult value with the new value */
	if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS)
		setAtlantisXMLNodeValueReplace(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr, 2, cohort);
	else
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr);
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitImplicitMortalityRateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0 0.0 0.0 0.0");
		}
	}
}


void ImplicitMortalityRateXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	int speciesIndex;

	speciesStr = str + 5;

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
}


/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitMigrateIOBoxXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode,cohortNode;
	int guild, cohort, migrate;
	char migrateString[20];

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
			case AGE_STRUCTURED:
				for (cohort = 0; cohort < 2; cohort++) {
					cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, cohortStrings[cohort], "", "", "");

					for (migrate = 0; migrate < K_max_num_mig; migrate++) {
						sprintf(migrateString, "Migrate%d", migrate + 1);
						createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cohortNode, migrateString, "", "", "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");

					}
				}
				break;
			case BIOMASS:
				for (migrate = 0; migrate < K_max_num_mig; migrate++) {
					sprintf(migrateString, "Migrate%d", migrate + 1);
					createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupNode, migrateString, "", "", "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
				}

				break;
			}
		}
	}
}

/**
 Want the XML for these parameter to be:
 <MigrateIOBox>
 <ZL></ZL>
 <FPL>
 <adult></adult>
 <juv></juv>
 </FPL>
 </ImplicitMortalityRate>
 */
void MigrateReturnXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *strPtr;
	char speciesStr[50];
	int adultIndex = -1; // default value.
	int speciesIndex;
	char param[30];
	xmlNodePtr paramNode, speciesNode;

	strcpy(speciesStr, str);
	strPtr = strchr(speciesStr, '_');
	*strPtr = '\0';
	// Point it back to the front.
	strPtr = speciesStr;

	// Check to see if there is a j present.
	if (*strPtr == 'j') {
		adultIndex = juv_id;
		strPtr++;
	} else {
		adultIndex = adult_id;
	}
	speciesIndex = getFunctionalGroupIndex(bm, strPtr);
	if (speciesIndex == -1)
		quit("migrateIOFunction - species index not found %s\n", strPtr);

	if (strstr(str, "Migrate_Time") != NULL) {
		sprintf(param, "MigrateTime");
	} else if (strstr(str, "Migrate_Return") != NULL) {
		sprintf(param, "MigrateReturn");
	} else if (strstr(str, "Period") != NULL) {
		sprintf(param, "MigratePeriod");
	} else if (strstr(str, "ReturnStock") != NULL) {
		sprintf(param, "MigrateStockReturn");
	} else if (strstr(str, "FSMG") != NULL) {
		sprintf(param, "MigrateProportionIncrease");
	} else if (strstr(str, "FSM") != NULL) {
		sprintf(param, "MigrateSurvivorshipProportion");
	}

	paramNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent->parent, param);

	/* If this is a biomass group just create a species attribute node - else create a species node and then add a child age class
	 * attribute node with the value.
	 */
	if (FunctGroupArray[speciesIndex].groupType == BIOMASS) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, paramNode, FunctGroupArray[speciesIndex].groupCode, valueStr);
	} else {
		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, paramNode, FunctGroupArray[speciesIndex].groupCode);
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[adultIndex], valueStr);
	}
}

/**
 * FLAG_MIGRATE_RETURN
 */

void InitMigrateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {

			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
			case AGE_STRUCTURED:
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
				break;
			case BIOMASS:
				/* Do nothing */
				break;
			}
		}
	}
}

/**
 * FLAG_MIGRATE_RETURN
 */

void InitStockMigrateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED:
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
				break;
			case BIOMASS:
			case AGE_STRUCTURED_BIOMASS:
				/* Do nothing */
				break;
			}
		}
	}
}

/**
 Want the XML for these parameter to be:
 <MigrateIOBox>
 <ZL></ZL>
 <FPL>
 <adult></adult>
 <juv></juv>
 </FPL>
 </ImplicitMortalityRate>
 */
void MigrateIOBoxXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char tempStr[50];
	char *strPtr, *speciesStr, *lastLetter;
	int index = 0;
	int adultIndex = -1; // default value.
	xmlNodePtr speciesNode, ageNode;
	int speciesIndex;
	char migrateString[20];

	// Copy the str into the key string.
	strcpy(tempStr, str);

	speciesStr = strchr(tempStr, '_');
	speciesStr++;

	strPtr = strstr(speciesStr, "ad");
	if (strPtr != NULL) {
		adultIndex = adult_id;
		*strPtr = '\0';
	}

	strPtr = strstr(speciesStr, "juv");
	if (strPtr != NULL) {
		adultIndex = juv_id;
		*strPtr = '\0';
	}

	// Check the last letter is not a number.
	lastLetter = speciesStr + strlen(speciesStr) - 1;
	if (*lastLetter == '2') {
		index = 1;
		*lastLetter = '\0';
	} else if (*lastLetter == '3') {
		index = 2;
		*lastLetter = '\0';
	}

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);

	sprintf(migrateString, "Migrate%d", index + 1);
	if (adultIndex != -1){
		ageNode = getOrCreateAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[adultIndex]);
		setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, ageNode, migrateString, valueStr);

	}else{
		setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, speciesNode, migrateString, valueStr);
	}
}

void KMIGXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {

	char tempStr[20];

	strcpy(tempStr, str);
	tempStr[strlen(tempStr) - 2] = '\0';
	SpeciesLastXMLFunction(bm, parent, tempStr, valueStr);
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitHabitatXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		switch (FunctGroupArray[guild].groupType) {
		case BIOMASS: /* Do nothing */
			if (	FunctGroupArray[guild].invert_type == SED_EP_FF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
					|| FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == SEAGRASS
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS){
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0 0 0 0 0 0 0 0 0 0");
			}
			break;
		case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
		case AGE_STRUCTURED:
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult",  "", "", "0 0 0 0 0 0 0 0 0 0");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv",  "", "", "0 0 0 0 0 0 0 0 0 0");
			break;
		}
	}
}

/**
 Want the XML for these parameter to be:
 <habitat>
 <FPL>
 <adult\>
 <juv\>
 </FPL>
 </habitat>
 */
void HabitatXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr, *temp;
	int adultIndex = -1;
	int speciesIndex;
	xmlNodePtr speciesNode;

	if (strstr(str, "juv") != NULL) {
		adultIndex = juv_id;
	} else if (strstr(str, "ad") != NULL) {
		adultIndex = adult_id;
	}
	speciesStr = strchr(str, '_');
	speciesStr++;

	// Check to see if there is another '_' - if so get the string after that.
	temp = strchr(speciesStr, '_');
	if (temp != NULL) {
		speciesStr = temp;
		speciesStr++;
	}
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

	if (adultIndex == -1) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
	} else {
		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[adultIndex], valueStr);
	}
}

/**
 *	\brief Create the XML structure to hold the popratio stock data.
 *
 *
 *	<popratioStock>
 *		<FPL>
 *			<cohort1>
 *				<stock1>
 *				</stock1>
 *			</cohor1>
 *		</FPL>
 *
 *	</popratioStock>
 *
 */
void InitPopRatioStockXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	xmlNodePtr cohortNode;
	int guild, cohort, stock;
	char str[50];

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {

				sprintf(str, "cohort%d", cohort + 1);
				cohortNode = createAtlantisXMLNode(ATLANTIS_COHORT_ATTRIBUTE, groupNode, str, "", "", "");

				for (stock = 0; stock < bm->K_num_stocks_per_sp; stock++) {
					sprintf(str, "stock%d", stock + 1);
					createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cohortNode, str, "", "", "");
				}
			}
		}
	}
}

void PopRatioStockXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	int cohortIndex, stockIndex;
	char *lastLetter;
	char speciesStr[50];
	int i;
	char tempStr[50];
	char cohortString[100], attributeName[100];
	int speciesIndex;
	xmlNodePtr speciesNode, cohortNode;

	strcpy(tempStr, str);
	lastLetter = tempStr + strlen(tempStr) - 1;
	stockIndex = atoi(lastLetter);

	tempStr[strlen(tempStr) - strlen("popratioStock") - 1] = '\0';

	// Get the species string section of the string.
	for (i = 0; isalpha(tempStr[i]); i++) {
		speciesStr[i] = tempStr[i];
	}
	speciesStr[i] = '\0';
	cohortIndex = atoi(tempStr + i);

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);

	sprintf(cohortString, "cohort%d", cohortIndex);
	cohortNode = getOrCreateAtlantisXMLNode(ATLANTIS_COHORT_ATTRIBUTE, speciesNode, cohortString);

	sprintf(attributeName, "stock%d", stockIndex);
	setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, cohortNode, attributeName, valueStr);
}

void pStockXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	int juvIndex = adult_id;
	xmlNodePtr speciesNode;
	int speciesIndex;

	speciesStr = strchr(str, '_');
	speciesStr++;

	// Check to see if this is a juv value.
	if (*speciesStr == 'j') {
		juvIndex = juv_id;
		speciesStr++;
	}
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);
	setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[juvIndex], valueStr);
}


xmlNodePtr parseFile(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr cur, char *tag, char *regEx, char *comment, char *units, int type, int length,
		void(*initFP)(MSEBoxModel *bm, xmlNodePtr parent),
		void(*fp)(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr)) {

	char ch, buf[STRLEN], seps[] = " ,\t\n";
	char *varStr;
	char tempBuf[STRLEN];
	int found = FALSE;
	char lengthStr[100];

	xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression(&regBuffer, regEx);
	if(length > 0)
		sprintf(lengthStr, "%d", length);
	else
		strcpy(lengthStr, "");

	printf("Searching for %s\n", tag);
	fseek(inputFP, 0L, 0);

	if (initFP != NULL) {
		newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cur, tag, comment, units, "");
		initFP(bm, newnode);
	}else{
		newnode = cur;
	}

	while (fgets(buf, STRLEN, inputFP) != NULL) {
		strcpy(tempBuf, buf);
		ch = tempBuf[0];

		if (ch == '#' || !isalpha(ch))
			continue;

		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */

			//printf("buf = %s", tempBuf);
			// Get the first token in the line.
			varStr = strtok(tempBuf, seps);

			// Get the next line.
			fgets(buf, STRLEN, inputFP);
			// valueStr = strtok ( NULL, seps );

			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {
				fp(bm, newnode, varStr, buf);
				found = TRUE;
			}
		}
	}
	regfree(&(regBuffer));

	if (!found)
		quit("ParseFile %s not found. Regex = %s\n", tag, regEx);

	setNodeProperty(newnode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	setNodeProperty(newnode, "ArrayLength", lengthStr);

	return newnode;
}

void PopulationLimitationXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *strPtr;
	char *speciesStr;
	char tempStr[50];
	//char xpath[50];
	int speciesIndex;

	strcpy(tempStr, str);
	speciesStr = tempStr + strlen("flag");

	strPtr = strstr(speciesStr, "lim");
	*strPtr = '\0';

	/* Check to see if the value is for all BF groups */
	if (strcmp(speciesStr, "BF") == 0) {
		//TODO: Fix.
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[BFSguild_id].groupCode, valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[BFDguild_id].groupCode, valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[BFFguild_id].groupCode, valueStr);

	} else {
		speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr);
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
xmlNodePtr InitMaxLimitationSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	int guild;
	xmlNodePtr newnode;

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			if (	FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == SEAGRASS
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
					|| FunctGroupArray[guild].invert_type == SED_EP_FF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == SM_INF) {
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newnode, FunctGroupArray[guild].groupCode, "", "", "0.0");
			}
		}
	}
	return newnode;
}

void TimeSpawnFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	char tempStr[50];
	int speciesIndex;

	strcpy(tempStr, str);
	speciesStr = tempStr + strlen("Time_Spawn_");

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
}

xmlNodePtr parseFileSingleLine(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, char *tag, char *regEx, char *comment, char *units, int type, char *recommendedValue,
		void(*initFP)(MSEBoxModel *bm, xmlNodePtr parent),
		void(*fp)(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr)) {

	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr, *valueStr;
	char tempBuf[500];
	int found = FALSE;

	xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression(&regBuffer, regEx);

	if (initFP != NULL) {
		/* Create the new node */
		newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
		initFP(bm, newnode);
	}
	else{
		newnode = parent;
	}

	fseek(inputFP, 0L, 0);

	while (fgets(buf, buflen, inputFP) != NULL) {
		strcpy(tempBuf, buf);
		ch = tempBuf[0];

		if (ch == '#' || !isalpha(ch))
			continue;

		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */

			//printf("buf = %s\n", tempBuf);
			// Get the first token in the line.
			varStr = strtok(tempBuf, seps);
			valueStr = strtok(NULL, seps);

			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {
				fp(bm, newnode, varStr, valueStr);
				found = TRUE;
			}
		}
	}
	if (found == FALSE)
		quit("Could not find any lines to match tag %s, regEx = %s\n", tag, regEx);

	regfree(&(regBuffer));
	setNodeProperty(newnode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	setNodeProperty(newnode, "AttributeRecommendedValue", recommendedValue);

	return newnode;
}


/**
 */
void InvertebrateSNXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char speciesStr[50];
	char *strPtr;
	int cohort = adult_id;
	int speciesIndex;
	int append = FALSE;

	strcpy(speciesStr, str);
	strPtr = speciesStr;
	*(strstr(speciesStr, "_")) = '\0';


	if (strstr(strPtr, "j") != NULL) {
		strPtr++;
		cohort = juv_id;
		append = TRUE;
	}

	speciesIndex = getFunctionalGroupIndex(bm, strPtr);


	speciesIndex = getFunctionalGroupIndex(bm, strPtr);
	if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS)
		setAtlantisXMLNodeValueReplace(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr, 2, cohort);
	else
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr);
}

void createSetupXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	xmlNodePtr node, lookupNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Setup", "Those determining set-up and recording", "", "");

	node = createNode(fp, groupingNode, "ecotest", "Debugging option. This flag indicates the messages printed to the log file.", "", LOOKUP, "2");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "No additional debugging");
	createAtlantisLookupValueXML(lookupNode, "1", "Part additional debugging");
	createAtlantisLookupValueXML(lookupNode, "2", "More additional debugging");
	createAtlantisLookupValueXML(lookupNode, "3", "All additional debugging");
	createAtlantisLookupValueXML(lookupNode, "4", "Flux debugging");
	createAtlantisLookupValueXML(lookupNode, "5", "Do one iteration only");


	createNode(fp, groupingNode, "availflag", "Switch to filter flows based on active groups", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "flagrandom", "Flag indicating whether add random wobble in aging/spawning dates", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "readin_popratio", "Switch to indicate whether loading pre-existing age distributions or not.", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagresp",
			"Switch to turn fish resperation on. If fish respiration is off then the fish model is essentially/very similar to a Deriso-Schnute", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "flagavgmig", "Switch to turn averaging of migrate sizes on/off.", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "flagkdrop", "Switch to turn cubic bacterial growth on/off.", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagbactstim", "Switch to turn stimulation of bacterial growth on/off", "", BOOLEAN, "0");

}

void createPhysicalLimXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "PhysicalLimitation",
			"Those determining which temperature, light, oxygen and nutrient limitation formulations are used ", "", "");

	createNode(fp, groupingNode, "flagtrackpops", "Flag to indicate whether yearly stock value required", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "flagseason", "Flag to indicate seasonal change.", "", BOOLEAN, "1");
	createNode(
			fp,
			groupingNode,
			"flaglight",
			"Light adaptation so that production is not so tightly bound to irradiance and captures algae's ability to adapt to a wide range of light conditions. Light adaptation: 1 = on, 0 = off",
			"", BOOLEAN, "1");


	node = createNode(fp, groupingNode, "flaglightopt", "The option to use when calculating the light intensity on the surface of each cell", "", LOOKUP, "3");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Original");
	createAtlantisLookupValueXML(lookupNode, "1", "Bottom");
	createAtlantisLookupValueXML(lookupNode, "2", "Top");
	createAtlantisLookupValueXML(lookupNode, "3", "Mod-depth of cell");

	node = createNode(fp, groupingNode, "flagmodeltemp", "The temperature model used.", "", LOOKUP, "1'");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "From Data");
	createAtlantisLookupValueXML(lookupNode, "1", "Regression");
	createAtlantisLookupValueXML(lookupNode, "2", "Fixed Baseline");

	createNode(fp, groupingNode, "flagq10", "Switch to turn on Q10 corrections in the model", "", BOOLEAN, "1'");
	node = createNode(fp, groupingNode, "O2case", "Oxygen limitation equation used", "", LOOKUP, "3");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Ambient");
	createAtlantisLookupValueXML(lookupNode, "1", "Based on depth");
	createAtlantisLookupValueXML(lookupNode, "2", "IGBEM");
	createAtlantisLookupValueXML(lookupNode, "3", "Quadratic Limitation");

	node = createNode(fp, groupingNode, "flagnut", "Option to indicate there is nutrient lim by micronutrient", "", LOOKUP, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Leibig (min)");
	createAtlantisLookupValueXML(lookupNode, "1", "Multiplicative");
	createAtlantisLookupValueXML(lookupNode, "2", "WQI");

	createNode(fp, groupingNode, "flagtempchange", "Flag to indicate that the mean temperature can change", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagmicro", "Nutrient lim by micronutrient.", "", BOOLEAN, "0");

	createNode(fp, groupingNode, "flagsaltchange", "Flag to indicate that the mean salinity can change", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagstarve", "Flag to turn on starvation notices being printed to the log file", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagdegrade", "Flag to turn on degradation of coastal habitats, this will effect the growth of coastal groups", "", BOOLEAN, "0");


	node = createNode(fp, groupingNode, "flagroc", "Density dependant drop off option.", "", LOOKUP, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "None");
	createAtlantisLookupValueXML(lookupNode, "1", "Ratio drop off");
	createAtlantisLookupValueXML(lookupNode, "2", "exponential decline");

	createNode(fp, groupingNode, "flaghomog_sp", "Flag to indicate if body condition is homogenised across the entire area", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagagestruct", "Age structure option: FALSE = homogeneous cohorts, TRUE = track cohorts", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagsenesce", "Flag to indicate if oldest sub-part of final age group senesces", "", BOOLEAN, "0");
	createNode(fp, groupingNode, "flagtsforcerecruit", "Flag to indicate forcing of recruitment of 1+ groups with environmental forcing", "", BOOLEAN, "0");
}

void speciesXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "FunctionalGroupFlags", "", "", "");

	/* Create the species param nodes */
	createSpeciesParamXML(bm, fp, groupingNode, flag_id, "Group_Functioning_Flag", "^flag(j[A-Z]{3}|[A-Z]{2,3})$", "Groups functioning",
			"", BOOLEAN, "");
	createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			flagdem_id,
			"Preferred_Location_Trend_Flag",
			"^flagdem",
			"Preferred location trend (whether to weight vertical distributions towards surface or bottom layers when in depths where there were less than complete set of depth layers)",
			"", BOOLEAN, "1");
	createSpeciesParamXML(bm, fp, groupingNode, flagplankfish_id, "IsPlanktivore_Flag", "^flagplankfish",
			"Flag indicating whether or not the vertebrate is a planktivore", "", BOOLEAN, "1");
	createSpeciesParamXML(bm, fp, groupingNode, isbird_id, "IsBird_Flag", "^isbird",
			"Identifier indicating whether vertebrate group is parameterised as a bird.", "", BOOLEAN, "0");
	createSpeciesParamXML(bm, fp, groupingNode, isshark_id, "IsShark_Flag", "^isshark",
			"Identifier indicating whether vertebrate group is parameterised as a shark", "", BOOLEAN, "0");
	createSpeciesParamXML(bm, fp, groupingNode, ismammal_id, "IsMammal_Flag", "^ismammal",
			"Identifier indicating whether vertebrate group is parameterised as a mammal", "", BOOLEAN, "0");

	parseFileSingleLine(bm, fp, groupingNode, "flaglim", "^flag.*lim$", "Flag to turn on population limitation for biomass groups.",
			"", BOOLEAN, "0",
			InitInvertSpeciesZeroValuesXML, PopulationLimitationXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, flux_thresh_id, "Flux_Threshhold", "BBthresh$", "Threshold BB flux level where damping starts",
			"mg N m-2 s-1", FLOAT, "0.1");
	createSpeciesParamXML(bm, fp, groupingNode, flux_damp_id, "Flux_Damp", "BBdamp$", "Damping coefficient for group fluxes", "", FLOAT, "0.75");

}

void createPhysicalChemicalXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr childGoupingNode, groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "PhysicalChemical", "Physical and chemical parameters", "", "");
	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Bioturbation", "Bioturbation", "", "");

	createNode(fp, childGoupingNode, "Enviro_turb", "Background level of bioturbation (physical mixing)", "", FLOAT, "0.00002");
	createNode(fp, childGoupingNode, "K_TUR", "Half saturation of bioturbation", "",FLOAT, "116.0");
	createNode(fp, childGoupingNode, "K_TUR_DEP", "Bioturbation depth", "m", FLOAT, "0.02");
	createNode(fp, childGoupingNode, "K_MAX_TUR", "Maximum contributions to bioturbation", "", FLOAT, "10.0");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Bioirrigation", "Bioirrigation", "", "");
	createNode(fp, childGoupingNode, "K_IRR", "Half saturation of bioirrigation", "", FLOAT, "101.0");
	createNode(fp, childGoupingNode, "K_MAX_IRR", "Maximum contributions to bioirrigation", "", FLOAT, "10.0");
	createNode(fp, childGoupingNode, "K_MIN_IRR", "Minimum contributions to bioirrigation ", "", FLOAT, "2.0");

	//TODO: Work out what to do about DR , DL and DC.
	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "DetritusBreakdown",
			"Detrital breakdown (DL and DR breakdown not used if bacteria groups are on)", "", "");

	createNode(fp, childGoupingNode, "r_DC_T15", "Rate of carrion breakdown to detritus at 15 deg C ", "d-1", FLOAT, "0.5");
	createNode(fp, childGoupingNode, "r_DL_T15", "Rate of labile detrital breakdown at 15 deg C ", "d-1", FLOAT, "0.1");
	createNode(fp, childGoupingNode, "r_DR_T15", "Rate of ref detrital breakdown at 15 deg C", "d-1", FLOAT, "0.008");
	createNode(fp, childGoupingNode, "r_DON_T15", "Rate of DON breakdown at 15 deg C", "d-1", FLOAT, "0.00176");
	createNode(fp, childGoupingNode, "r_DSi_T15", "Rate of detrital Si breakdown at 15 deg C", "d-1", FLOAT, "0.5");

	createNode(fp, childGoupingNode, "FDR_DC", "Fraction of carrion that breaks down to refractory detritus", "", FLOAT, "0.1");
	createNode(fp, childGoupingNode, "FDR_DL", "Fraction of lab detrit that breaks down to refractory detritus", "", FLOAT, "0.2");
	createNode(fp, childGoupingNode, "FDON_D", "Fraction of DON breakdown that becomes detritus", "", FLOAT, "0.05");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Nitrification_And_Denitrification", "Nitrification and denitrification", "", "");

	createNode(fp, childGoupingNode, "R_0_T15", "Minimum rate of sediment respiration that supports nitrification", "", FLOAT, "200 - 250");
	createNode(fp, childGoupingNode, "R_D_T15", "Peak of nitrification-denitrification curve ", "", FLOAT, "10 - 20");
	createNode(fp, childGoupingNode, "Dmax", "Maximum rate of denitrification", "", FLOAT, "0.25");
	createNode(fp, childGoupingNode, "K_nit_T15", "Rate of nitrification by free bacteria", "", FLOAT, "0.01");
	createNode(fp, childGoupingNode, "K_conc", "Half concentration level for nitrification by PFB", "mg N m-3", FLOAT, "2000.0");

	createNode(fp, childGoupingNode, "p_NH_anad", "Proportion of NH4 adsorped to NH4 dissolved", "", FLOAT, "3.0");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Redfield", "Redfield parameters", "", "");

	createNode(fp, childGoupingNode, "X_ON", "Redfield ratio of O:N", "", FLOAT, "16.0");
	createNode(fp, childGoupingNode, "X_CN", "Redfield ratio of C:N", "", FLOAT, "5.7");
	createNode(fp, childGoupingNode, "X_CHLN", "Ratio of chla to N", "", FLOAT, "7.0");
	createNode(fp, childGoupingNode, "X_SiN", "Redfield ratio of Si:N", "", FLOAT, "3.0");
	createNode(fp, childGoupingNode, "X_FeN", "Redfield ratio of Fe:N", "", FLOAT, "30000.0");

	createNode(fp, groupingNode, "k_wetdry", "Ratio of Wet weight to AFDW", "", FLOAT, "20.0");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Light_Penetration", "Light penetration through the water column", "", "");

	createNode(fp, childGoupingNode, "k_w_depth", "Bottom depth marking estuarine vs oceanic water (for light absorp)", "m", FLOAT, "55.0");
	createNode(fp, childGoupingNode, "k_w_cdepth", "Bottom depth marking coastal from oceanic water (for light absorp)", "m", FLOAT, "205.0");
	createNode(fp, childGoupingNode, "k_w_deep", "Coefficient of background light absorption due to oceanic water ", "", FLOAT, "0.005 - 0.016");
	createNode(fp, childGoupingNode, "k_w_shallow", "Coefficient of background light absorption due to coastal water ", "", FLOAT, "0.016 - 0.078");
	createNode(fp, childGoupingNode, "k_PN", "Coefficient of light absorption due to particulate matter", "", FLOAT, "0.0035");
	createNode(fp, childGoupingNode, "k_DON", " Coefficient of light absorption due to DON", "", FLOAT, "0.0009");
	createNode(fp, childGoupingNode, "k_DL", "Coefficient of light absorption due to labile detritus", "", FLOAT, "0.0038");
	createNode(fp, childGoupingNode, "k_IS", " Basic coefficient of light absorption", "", FLOAT, "0.05");
	createNode(fp, childGoupingNode, "k_SED", " Basic coefficient of light absorption due to sediment", "", FLOAT, "0.05");

	createNode(fp, childGoupingNode, "KIOP_min", "Minimum level of light adaptation", "", FLOAT, "4.0");
	createNode(fp, childGoupingNode, "KIOP_shift", "Minimum rate of shift under light adaptation", "", FLOAT, "0.25");
	createNode(fp, childGoupingNode, "KI_avail", "Available light", "", FLOAT, "0.5");
	createNode(fp, childGoupingNode, "K_addepth", "Depth down to which adaptation occurs", "", FLOAT, "10.0");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Temperature_Effects", "Temperature effects", "", "");

	createNode(fp, childGoupingNode, "Q10", "Exponent in temperature effect on rate parameters", "", FLOAT, "2.0");

	createNode(fp, childGoupingNode, "Tchange_max_num", "Number of changes in average base temperature", "", INTEGER, "1");

	createNodeValueNextLine(fp, childGoupingNode, "Tchange_start",
			"Day changes in base temperature begins (must have same number of entries as given by Tchange_max_num)", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "Tchange_period",
			"Period of time changes in base temperature take (must have same number of entries as given by Tchange_max_num)", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "Tchange_mult",
			"Scale of change in base temperature (must have same number of entries as given by Tchange_max_num)", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "vertTchange_mult",
			"Differential scaling with depth (must be as many entries as number of water column layers * Tchange_max_num)", "", FLOATARRAY);

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Salinity_Effects", "Salinity effects", "", "");
	createNode(fp, childGoupingNode, "Schange_max_num", "Number of changes in average base salinity", "", INTEGER, "1");
	createNodeValueNextLine(fp, childGoupingNode, "Schange_start",
			"Day changes in base salinity begins (must have same number of entries as given by Schange_max_num)", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "Schange_period",
			"Period of time changes in base salinity take (must have same number of entries as given by Schange_max_num)", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "Schange_mult",
			"Scale of change in base salinity (must have same number of entries as given by Schange_max_num)", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "vertSchange_mult",
			"Differential scaling with depth (must be as many entries as number of water column layers * number of changes)", "", FLOATARRAY);

}

void createMovementXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, node, lookupNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Movement", "Group movement options", "", "");

	createNode(fp, groupingNode, "roc_wgt", "Wgt factor for density dependent fish move", "", FLOAT, "10000.0");
	createNode(fp, groupingNode, "k_roc_food", "Percent of body mass needed as food before disperse (ddepend move on)", "", FLOAT, "0.5");
	parseFile(bm, fp, groupingNode, "VerticalDistribution", "^VERTday|^VERTnight", "Vertical Distribution", "", FLOATARRAY, bm->wcnz,
			InitVertDistributionXML, VERTXMLFunction);

	parseFile(bm, fp, groupingNode, "SeasonalDistribution", "^F.*_S[1234]$|^F.*_S[1234]juv$", "Seasonal distribution", "", FLOATARRAY, bm->nbox,
			InitVertSeasonalDistXML, VertSeasonalDistXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, Speed_id, "FLAG_SPEED", "^Speed_", "Swimming speed", "m.hr-1", FLOAT, "12500");

	createSpeciesParamXML(bm, fp, groupingNode, max_move_temp_id, "FLAG_MAX_MOVE_TEMP", "_max_move_temp$", "Min tolerated temperatures", "deg C", FLOAT, "");
	createSpeciesParamXML(bm, fp, groupingNode, min_move_temp_id, "FLAG_MIN_MOVE_TEMP", "_min_move_temp$", "Maximum tolerated temperatures", "deg C", FLOAT, "");

	createNode(fp, groupingNode, "flagtempdepend", "Switch to turn on group temperature preferences", "", BOOLEAN, "0");


	node = createSpeciesParamXML(bm, fp, groupingNode, ddepend_move_id, "FLAG_DEPEND_MOVE", "_ddepend_move$",
			"Vertebrate density dependent movement related flags.", "", LOOKUP, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Off");
	createAtlantisLookupValueXML(lookupNode, "1", "Sedentary");
	createAtlantisLookupValueXML(lookupNode, "2", "On");
	createAtlantisLookupValueXML(lookupNode, "3", "Sticky");
	createAtlantisLookupValueXML(lookupNode, "4", "No explicit movement");

	parseFileSingleLine(bm, fp, groupingNode, "MIN_DEPTH", "mindepth$", "Minimum depth deep benthic groups found at.", "m", FLOAT, "150",
			InitMinDepthXML,
			MinDepthXMLFunction);
	parseFileSingleLine(bm, fp, groupingNode, "MAX_DEPTH", "maxdepth$", "Maximum depth deep benthic groups found at.", "m", FLOAT, "250",
			InitMaxDepthXML,
			MaxDepthXMLFunction);

}

void createMortalityXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr groupingNode) {
	xmlNodePtr childGoupingNode, newChildGoupingNode;
	xmlNodePtr newnode;

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Mortality", "Mortality Parameters", "", "");

	InitPrimaryProducerSpeciesZeroValuesXML(bm, childGoupingNode, "FLAG_LYSIS_RATE", "Mircoalgae groups lysis rate", "mg O2 m-3");
	createSpeciesParamXML(bm, fp, childGoupingNode, KLYS_id, "FLAG_LYSIS_RATE", "^KLYS_", "Mircoalgae groups lysis rate", "d-1", FLOAT, "0.01 - 0.0001");

	//# Extra macrophyte mortality (based on physical environment)
	createSpeciesParamXML(bm, fp, childGoupingNode, mS_T15_id, "FLAG_mS_T15", "^mS_.*_T15$",
			"Extra macrophyte mortality (based on physical environment)", "d-1", FLOAT, "0.0 - 180");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_ML_T15", "Linear mortality rate", "d-1", "");
	InitBiomassSpeciesZeroValuesXML(bm, newnode);

	createSpeciesCohortParamXML(bm, fp, doc, childGoupingNode, mL_T15_id, "FLAG_ML_T15", "^mL_|^jmL_", "Linear mortality rate", "d-1", FLOAT, "0.0 - 1.0");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_MQ_T15", "Quadratic mortality rate", "d-1", "");
	InitBiomassSpeciesZeroValuesXML(bm, newnode);
	createSpeciesCohortParamXML(bm, fp, doc, childGoupingNode, mQ_T15_id, "FLAG_MQ_T15", "^mQ_|^jmQ_", "Quadratic mortality rate", "d-1", FLOAT, "0.0 - 0.2");

	parseFile(bm, fp, childGoupingNode, "ImplicitSeabirdMortalityRate", "^mS_SB",
			"Static seabird induced mortality of each fish group, per quarter, d-1", "", FLOATARRAY, 4,
			InitImplicitMortalityRateXML,
			ImplicitMortalityRateXMLFunction);

	parseFile(bm, fp, childGoupingNode, "ImplicitFishMortalityRate", "^mS_FD",
			"Static mammal induced mortality of each fish group, per quarter, d-1", "", FLOATARRAY, 4,
			InitImplicitMortalityRateXML,
			ImplicitMortalityRateXMLFunction);

	createNode(fp, childGoupingNode, "mStarve", "Starvation mortality of fish", "d-1", FLOAT, "0.005");
	createNode(fp, childGoupingNode, "Kthreshm", "Threshold starvation level when mort starts ", "", FLOAT, "0.7");

	/* Oxygen species parameters */
	newChildGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, childGoupingNode, "Oxygen_Mortality", "Oxygen Mortality Parameters", "", "");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_DEPTH_OXYGEN_MORTALITY",
			"Half oxygen mortality depth for groups - based on depth and oxygen horizon", "m");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, mD_id, "FLAG_DEPTH_OXYGEN_MORTALITY", "^mD_", "", "", FLOAT, "0 - 0.001");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_OXYGEN_DEP_MORTALITY", "Oxygen dependent mortality for groups - based on ambient oxygen",
			"d-1");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, mO_id, "FLAG_OXYGEN_DEP_MORTALITY", "^mO_", "", "", FLOAT, "0.1 - 0.3");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_LETHAL_OXYGEN", "Lethal oxygen level", "mg O2 m-3");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, KO2_id, "FLAG_LETHAL_OXYGEN", "^KO2_", "", "", FLOAT, "0.0");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_LIMITING_OXYGEN", "Limiting oxygen level", "mg O2 m-3");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, KO2LIM_id, "FLAG_LIMITING_OXYGEN", "^KO2LIM_", "", "", FLOAT, "0.0");

	/* Init the FSBDR values to 0 for all verts */
	/* Create the new node */
	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_FSBDR", "Seabird sloppy feeding - Proportion of seabird catch of each group lost", "", "");

	InitVertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, childGoupingNode, FSBDR_id, "FLAG_FSBDR", "^FSBDR_", "Seabird sloppy feedin", "", FLOAT, "0.05 - 0.2");

	//# Demersal fish sloppy feeding
	createNode(fp, childGoupingNode, "FFDDR", "Proportion of static demersal fish's planktivore prey that's lost", "", FLOAT, "");
}

void createToleranceXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Tolerance", "Tolerances and boundaries", "", "");

	createNode(fp, groupingNode, "RelTol", "Relative tolerance of the adaptive differentiation scheme", "mg N m-3", FLOAT, "0.1");
	createNode(fp, groupingNode, "Flux_tol", "Tolerance of mass balance assumption per cell", "", FLOAT, "0.1");
	createNode(fp, groupingNode, "min_pool", "Minimum pool size", "", FLOAT, "0.00000001");
	createNode(fp, groupingNode, "min_dens", "Minimum density of top predators and fish", "", FLOAT, "0.0001");
}

void createFishRespirationXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fish_Respiration", "Fish Respiration", "", "");

	createNode(fp, groupingNode, "KST_fish", "Factor respiration reduced by when fish are starved", "", FLOAT, "0.3");
	createNode(fp, groupingNode, "KST_shark", "Factor respiration reduced by when sharks are starved", "", FLOAT, "0.3");
	createNode(fp, groupingNode, "KST_bird", "Factor respiration reduced by when seabirds are starved", "", FLOAT, "0.3");
	createNode(fp, groupingNode, "KST_mammal", "Factor respiration reduced by when mammals are starved", "", FLOAT, "0.3");

	createNode(fp, groupingNode, "Ktmp_fish", "Factor relating temperature to respiration for fish", "", FLOAT ,"0.08");
	createNode(fp, groupingNode, "Ktmp_shark", "Factor relating temperature to respiration for sharks", "", FLOAT, "0.075");
	createNode(fp, groupingNode, "Ktmp_bird", "Factor relating temperature to respiration for seabirds", "", FLOAT, "0.08");
	createNode(fp, groupingNode, "Ktmp_mammal", "Factor relating temperature to respiration for mammals", "", FLOAT, "0.08");
	createSpeciesParamXML(bm, fp, groupingNode, KA_id, "FLAG_KA", "^KA_",
			"Fish respiration - Scaling coefft in allometry of resp vs weight for groups", "", FLOAT, "0.01 - 0.025");
	createSpeciesParamXML(bm, fp, groupingNode, KB_id, "FLAG_KB", "^KB_", "Fish respiration - Exponent in respiration vs weight for groups", "", FLOAT, "0.8 - 0.85");
}

void createPrimaryProduceXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr groupingNode) {
	xmlNodePtr childGoupingNode;

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "PrimaryProduction", "Primary Producer Parameters", "", "");

	createNode(fp, childGoupingNode, "MB_wc", "Scalar for microphytoben. growth in wc (reduced as not on substrate)", "", FLOAT, "0.1");
	createNode(fp, childGoupingNode, "eddy_scale", "Coefficient scaling eddy strength impact on phytoplankton growth", "", FLOAT, "1.0");

	createSpeciesParamXML(bm, fp, childGoupingNode, KTUR_id, "FLAG_KTUR", "^KTUR_", "Bioturbation contribution by the group.", "", FLOAT, "0.5 - 1.0");
	createSpeciesParamXML(bm, fp, childGoupingNode, KIRR_id, "FLAG_KIRR", "^KIRR_", "Bioirrigation contribution by the group", "", FLOAT, "0.2 - 1.0");
	createSpeciesParamXML(bm, fp, childGoupingNode, KN_id, "FLAG_DIN_HALF_SAT", "^KN_", "Half-sat const for group growth on DIN", "", FLOAT, "4.0 - 200.0");
	createSpeciesParamXML(bm, fp, childGoupingNode, KS_id, "FLAG_SI_HALF_SAT", "^KS_", "Half-sat const for group growth on Si", "", FLOAT, "0 - 100");
	createSpeciesParamXML(bm, fp, childGoupingNode, KF_id, "FLAG_MICRONUTRIENT_HALF_SAT", "^KF_",
			"Half-sat const for group growth on Micro-nutrient ", "", FLOAT, "0 - 100");
	createSpeciesParamXML(bm, fp, childGoupingNode, KI_T15_id, "FLAG_KI_T15", "^KI_.*_T15$", "Primary producer light requirements ", "W m-2", FLOAT, "3 - 65");
}

void createBacteriaXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr groupingNode) {
	xmlNodePtr childGoupingNode, node, lookupNode;

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Bacteria", "Bacteria Parameters", "", "");
	createNode(fp, childGoupingNode, "XPB_DL", "Maximum ratio of PB to DL biomass", "", FLOAT, "0.3 - 0.4");
	createNode(fp, childGoupingNode, "XBB_DL", "Maximum ratio of BB to DL biomass", "", FLOAT, "0.15 - 0.2");
	createNode(fp, childGoupingNode, "XPB_DR", "Maximum ratio of PB to DR biomass", "", FLOAT, "0.01 - 0.015");
	createNode(fp, childGoupingNode, "XBB_DR", "Maximum ratio of BB to DR biomass", "", FLOAT, "0.005 - 0.01");
	node = createNode(fp, childGoupingNode, "k_PB", "Shape of PB growth eq'n, 1 = linear, 3 = drop before max, 5 = drop at max", "", LOOKUP, "3.0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "1", "Linear");
	createAtlantisLookupValueXML(lookupNode, "3", "drop before max");
	createAtlantisLookupValueXML(lookupNode, "5", "drop at max");

	node = createNode(fp, childGoupingNode, "k_BB", "Shape of BB growth eq'n, 1 = linear, 3 = drop before max, 5 = drop at max", "", LOOKUP, "3.0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "1", "Linear");
	createAtlantisLookupValueXML(lookupNode, "3", "drop before max");
	createAtlantisLookupValueXML(lookupNode, "5", "drop at max");
}

void createHabitatXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	xmlNodePtr childGoupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Habitat", "Habitat parameters", "", "");
	createNode(fp, groupingNode, "flaghabdepend", "General vertebrate demersal habitat dependency", "", BOOLEAN, "0");

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP,
					groupingNode,
					"Habitat_Degradation",
					"This represents effects on suitable bottom types used by macroalgae, seagrass and benthic filter feeders due to human activities (e.g. reef removal, dredging)", "", "");
	createNode(fp, childGoupingNode, "REEFchange_max_num", "Number of changes in area of available reef habitat per coastal cell", "", INTEGER, "");
	createNode(fp, childGoupingNode, "FLATchange_max_num", "Number of changes in area of available flat bottom per coastal cell", "", INTEGER, "");
	createNode(fp, childGoupingNode, "SOFTchange_max_num", "Number of changes in area of available soft bottom per coastal cell", "", INTEGER, "");

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP,
					groupingNode,
					"Habitat_Change_Start",
					"Arrays to indicate start of change in available habitat for each bed type. There must be as many entries in this array as there are number of changes in area for that bed type.", "", "");
	createNodeValueNextLine(fp, childGoupingNode, "REEFchange_start", "", "d", INTEGERARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "FLATchange_start", "", "d", INTEGERARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "SOFTchange_start", "", "d", INTEGERARRAY);

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP,
					groupingNode,
					"Habitat_Change_Period",
					"Arrays to indicate period of change in available habitat for each bed type. Number of entries is equal to the number of changes in area for this bed type.", "", "");

	createNodeValueNextLine(fp, childGoupingNode, "REEFchange_period", "", "d", INTEGERARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "FLATchange_period", "", "d", INTEGERARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "SOFTchange_period", "", "d", INTEGERARRAY);

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP,
					groupingNode,
					"Habitat_Change_Mult",
					"Arrays to indicate proportional of change in available habitat for each bed type. Number of entries is equal to the number of changes in area for this bed type.", "", "");
	createNodeValueNextLine(fp, childGoupingNode, "REEFchange_mult", "",  "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "FLATchange_mult", "",  "", FLOATARRAY);
	createNodeValueNextLine(fp, childGoupingNode, "SOFTchange_mult", "",  "", FLOATARRAY);

	createNodeValueNextLine(fp, groupingNode, "Box_degraded", "Array indicating cells effected by coastal degradation", "", INTEGERARRAY);

	createSpeciesParamXML(bm, fp, groupingNode, Kcov_juv_id, "FLAG_KCOV_JUV", "^Kcov_juv_",
			"Exponent of refuge relationship with biogenic habitat - juv value", "", FLOAT, "3.0");
	createSpeciesParamXML(bm, fp, groupingNode, Bcov_juv_id, "FLAG_BCOV_JUV", "^Bcov_juv_",
			"Coefft of refuge relationship with biogenic habitat - juv value", "", FLOAT, "0.5 - 0.6");
	createSpeciesParamXML(bm, fp, groupingNode, Kcov_ad_id, "FLAG_KCOV_AD", "^Kcov_ad_",
			"Exponent of refuge relationship with biogenic habitat - adult value", "", FLOAT, "2.1 - 3.0");
	createSpeciesParamXML(bm, fp, groupingNode, Bcov_ad_id, "FLAG_BCOV_AD", "^Bcov_ad_",
			"Coefft of refuge relationship with biogenic habitat - adult value", "", FLOAT, "0.01 - 0.6");

	createSpeciesParamXML(bm, fp, groupingNode, habitat_dependent_id, "IsHabitat_Dependent_Flag", "_habdepend$",
			"This flag specifies whether the presence of any species is linked to presence of a geologic or biogenic habitat type",
			"", BOOLEAN, "0");

	parseFile(
			bm,
			fp,
			groupingNode,
			"Group_Habitat_Preference",
			"habitat",
			"Vectors indicating which habitats each group prefers. 1=group lives on the habitat, 0=not present. The list of habitats are BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon",
			"",
			BOOLEANARRAY, 10, InitHabitatXML, HabitatXMLFunction);

}

void createSpatialThresholdXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Spatial_Threshold", "Threshold spatial factors for filter feeders if using ERSEM formulation", "", "");

	newnode = InitMaxLimitationSpeciesXML(bm, groupingNode, "FLAG_MAX", "Maximum Biomass", "mg.N.m-2");
	createSpeciesParamXML(bm, fp, groupingNode, max_id, "FLAG_MAX", "[A-Z]{2,3}max$", "", "", FLOAT, "1000 - 50000");
	createSpeciesParamXML(bm, fp, groupingNode, sat_id, "FLAG_SAT", "_sat$", "Interference to uptake due to shading", "mg.N.m-2", FLOAT, "2500 - 3000");
	createSpeciesParamXML(bm, fp, groupingNode, thresh_id, "FLAG_THRESH", "[A-Z]{3}thresh$", "", "mg.N.m-2", FLOAT, "1000");
	createSpeciesParamXML(bm, fp, groupingNode, low_id, "FLAG_LOW", "_low$", "Little space limitation (pop too small_num)", "mg.N.m-2", FLOAT, "2000 - 3000");

}

void createMigrationXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;


	/* migration information */
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Migration", "The migration information", "", "");

	createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			num_migrate_id,
			"NUM_MIGRATIONS",
			"Migrate$",
			"Flags for species migration out of model domain (enter juveniles and adults separately for age structured groups), 0=always remain within the model domain, 1+=migrate in/out of the model",
			"", INTEGER, "0");

	parseFile(
			bm,
			fp,
			groupingNode,
			"MigrateIOBox",
			"^MigIOBox_",
			"Proportion from each box in the model that exit when group migrates out of the model domain (default value will be 0.0 except for the few cells along the boundary where the group can flow out of the model. Juv stands for juveniles and ad for adults (treated seperately in the model so separate entries for them are given here)",
			"", FLOATARRAY, bm->nbox, InitMigrateIOBoxXML, MigrateIOBoxXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateReturn", "_Migrate_Return$", "Day of year the functional group returns to the model domain. Array of size NUM_MIGRATIONS for each migrating group", "day",
			INTEGERARRAY, -1, InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigratePeriod", "_Migrate_Period$", "Period of time migrating group exits/enters over, Array of size NUM_MIGRATIONS for each migrating group", "days",
			INTEGERARRAY, -1, InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateTime", "_Migrate_Time$", "Day of year the functional group leaves to the model domain. Array of size NUM_MIGRATIONS for each migrating group", "day",
			INTEGERARRAY,-1, InitMigrateXML, MigrateReturnXMLFunction);

	createNode(fp, groupingNode, "k_migslow", "0 = all migrators leave at once, 1 = migrators leave gradually", "", BOOLEAN, "0");

	parseFile(
			bm,
			fp,
			groupingNode,
			"MigrateStockReturn",
			"_ReturnStock$",
			"Migration return stock - set value to the integer number identifying the stock the immigrating individuals enter. If set to 0 then the returning individuals will be spread uniformly across all stocks. Array of size NUM_MIGRATIONS for each migrating group.",
			"", INTEGERARRAY,-1, InitStockMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateProportionIncrease", "_FSMG$", "Proportional increases in size while outside model domain. Array of size NUM_MIGRATIONS for each migrating group", "",
			INTEGERARRAY,-1, InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateSurvivorshipProportion", "_FSM$",
			"external/migration survivorship - proportion of migrating biomass that return to the model domain. Array of size NUM_MIGRATIONS for each migrating group", "",
			INTEGERARRAY,-1 , InitMigrateXML,
			MigrateReturnXMLFunction);

	parseFile(bm, fp, groupingNode, "KMIG_DEN", "^KMIGa_[A-Z]{2,3}$",
			"Numbers of each group that begin outside the model domain and must migrate in during the first year", "",
			FLOATARRAY, bm->K_num_cohorts, InitVertSpeciesZeroValuesXML,
			SpeciesLastXMLFunction);
	parseFile(bm, fp, groupingNode, "KMIG_SN", "^KMIGa_[A-Z]{2,3}sn$",
			"Reserve weights for each age group that begin outside the model domain and must migrate in during the first year", "",
			FLOATARRAY, bm->K_num_cohorts, InitVertSpeciesZeroValuesXML,
			KMIGXMLFunction);
	parseFile(bm, fp, groupingNode, "KMIG_RN", "^KMIGa_[A-Z]{2,3}rn$",
			"Structural weights for each age group that begin outside the model domain and must migrate in during the first year", "",
			FLOATARRAY, bm->K_num_cohorts, InitVertSpeciesZeroValuesXML,
			KMIGXMLFunction);

	createNodeValueNextLine(fp, groupingNode, "KMIGa_INVERT", "Invertebrate migration parameters - biomass beginning outside model domain", "", FLOATARRAY);
}

void createVertBodyXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	/* migration information */
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "VertebrateBody", "Vertebrate body form and aging detail", "", "");

	createNode(fp, groupingNode, "X_RS", "Ratio reserve to structure tissue in well fed vertebrates", "", FLOAT, "2.2 - 2.7");
	createNode(fp, groupingNode, "Kthresh1", "Threshhold rel. reserve when handling time is reduced", "", FLOAT, "0.99");
	createNode(fp, groupingNode, "Kthresh2", "Threshhold rel. reserve when costs reduce + handling time inc", "", FLOAT, "0.92");
	createNode(fp, groupingNode, "KHTD", "Factor handling time reduced by for thresh2<relres<thesh1", "", FLOAT, "0.5");
	createNode(fp, groupingNode, "KHTI", "Factor handling time increased by for relres<thresh2", "", FLOAT, "1.5");
}

void createDietXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, childGroupingNode;
	xmlNodePtr newnode, node, lookupNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Diet", "The group diet information", "", "");

	// Predator species parameters
	newnode = InitPredatorXML(bm, groupingNode, "FLAG_PREDCASE", "Predation formulation switches", "");
	node = createSpeciesParamXML(bm, fp, groupingNode, predcase_id, "FLAG_PREDCASE", "^predcase", "Predation formulation switches", "", LOOKUP, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "Holling type II");
	createAtlantisLookupValueXML(lookupNode, "1", "Holling type I");
	createAtlantisLookupValueXML(lookupNode, "2", "Holling type III");
	createAtlantisLookupValueXML(lookupNode, "3", "ECOSIM (currently disabled)");
	createAtlantisLookupValueXML(lookupNode, "4", "min-max");
	createAtlantisLookupValueXML(lookupNode, "5", "Size specific Holling type III");


	createSpeciesParamXML(bm, fp, groupingNode, catcheater_id, "FLAG_CATCHEATE", "_catcheater$",
			"Flags indicating whether large mammals steal from fisheries catches", "", BOOLEAN, "1");

	newnode = InitInvertConsumerXML(bm, groupingNode, "FLAG_ACTIVE",
			"Period of activity for consumer groups. Active: 2 = no preference, 1 = day, 0 = night ", "", 2);
	node = createSpeciesParamXML(bm, fp, groupingNode, flagactive_id, "FLAG_ACTIVE", "day$", "", "", LOOKUP, "2");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "night");
	createAtlantisLookupValueXML(lookupNode, "1", "day");
	createAtlantisLookupValueXML(lookupNode, "2", "no preference");

	InitSedimentFoodAvailXML(bm, groupingNode, "DetritusSedimentFoodAvail", "", "", FLOATARRAY, bm->K_num_detritus);
	parseFile(bm, fp, groupingNode, "VertebrateFoodAvail", "^pPREY[12]", "Vertebrate food availability", "",
			FLOATARRAY, bm->K_num_tot_sp,
			InitspVertEatXML, spVERTEatXMLFunction);
	parseFile(bm, fp, groupingNode, "InvertebrateFoodAvail", "^pPREY[A-Z]", "Invertebrate food availability", "",
			FLOATARRAY, bm->K_num_tot_sp,
			InitspInvertEatXML, spInvertEatXMLFunction);

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "Cohort_Prey_Avail_Flag",  "Flag to indicate that the group uses age structured prey.", "", "");

	InitVertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, groupingNode, age_structured_prey_id, "Cohort_Prey_Avail_Flag", "^age_structured_prey_",
			"Flag to indicate that the group uses age structured prey.", "", BOOLEAN, "1");

	parseFile(bm, fp, groupingNode, "AgeDietAvail", "^p_(ZG|ZL|ZM|BC|BD|BF|BG|BM).*[^a-z]$", "Age Diet Avail", "",
			FLOATARRAY, bm->K_num_cohorts,
			InitDietAvailXML, AgeDietXMLFunction);

	parseFile(bm, fp, groupingNode, "pStock", "^pSTOCK_", "Variable availability per stock. Array length of each group is the number of stocks.", "",
			FLOATARRAY, bm->K_num_stocks_per_sp,
			InitAdJuvVertSpeciesXML, pStockXMLFunction);

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Catch_Opportunity", "Availability of catch to opportunistic catch grazers (thieves)", "", "");

	createNodeValueNextLine(fp, childGroupingNode, "pFCPIN", "", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGroupingNode, "pFCWHT", "", "", FLOATARRAY);
	createNodeValueNextLine(fp, childGroupingNode, "pFCWHS", "", "", FLOATARRAY);

	createNode(fp, childGroupingNode, "p_linePIN", "Prop. of line catch exploitable by pinnipeds", "", FLOAT, "0.1 - 1.0");
	createNode(fp, childGroupingNode, "p_netPIN", "Prop. of gillnet catch exploitable by pinnipeds", "", FLOAT, "0.01 - 1.0 ");
	createNode(fp, childGroupingNode, "p_trawlPIN", "Prop. of trawl catch exploitable by pinniped", "", FLOAT, "0.1 - 1.0");
	createNode(fp, childGroupingNode, "p_mtrawlPIN", "Prop. of midwater trawl catch exploitable by pinnipeds", "", FLOAT , "0.1 - 1.0");
	createNode(fp, childGroupingNode, "p_lineWHT", "Prop. of line catch exploitable by toothed whales", "", FLOAT , "0.1 - 1.0");
	createNode(fp, childGroupingNode, "p_lineWHS", "Prop. of line catch exploitable by toothed whales", "", FLOAT , "0.1 - 1.0");

	//Availability of bacteria being cleaned from ingested detritus
	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Bacteria_availability", "Availability of bacteria being cleaned from ingested detritus", "", "");

	createNode(fp, childGroupingNode, "p_BBfish", "Prop. of sed. bacteria taken when detrit eaten by verts.", "", FLOAT, "0.3 - 1.0");
	createNode(fp, childGroupingNode, "p_BBben", "Prop. of sed. bacteria taken when detrit eaten by benthos", "", FLOAT, "0.6 - 1.0");
	createNode(fp, childGroupingNode, "p_PBwc", "Prop. of pelag. bacteria taken when detrit eaten in wc", "", FLOAT, "0.6 - 1.0");
	createNode(fp, childGroupingNode, "p_PBben", "Prop. of pelag. bact. taken when detrit eaten by benthos", "", FLOAT, "0.6 - 1.0");

	createSpeciesParamXML(bm, fp, groupingNode, KDEP_id, "FLAG_KDEP", "^KDEP_([A-Z]{2,3})$", "Sediment penetration depth", "m", FLOAT, "0.0 - 1");

	createSpeciesParamXML(bm, fp, groupingNode, KUP_id, "FLAG_KLP", "^KLP_([A-Z]{2,3})$",
			"Gape size for vertebrates, to determine available prey fish groups - Upper limit. The size is proportional to the group length.", "", FLOAT, "0 - 15");
	createSpeciesParamXML(bm, fp, groupingNode, KLP_id, "FLAG_KUP", "^KUP_([A-Z]{2,3})$",
			"Gape size for vertebrates, to determine available prey fish groups - lower limit. The size is proportional to the group length.", "", FLOAT, "0 - 0.0001");

	parseFileSingleLine(bm, fp, groupingNode, "InvertebrateSN", "_sn$",
			"Size of fish eating invertebrates (needed here as required in ecology and assessment libraries). There will be a value in the array for each age group.", "",
			FLOATARRAY, "",
			InitInvertSpeciesZeroValuesXML,	InvertebrateSNXMLFunction);

	//
	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Detritus_Handover", "Detritus handother deep demersal parameters", "", "");

	parseFileSingleLine(bm, fp, childGroupingNode, "K_TRANS", "k_trans", "Damping coefficient on rate of detritus transferral by benthic filter feeders", "",
			FLOAT, "",
			InitSpeciesOneValuesXML, KTransXMLFunction);

	//createNode(fp, childGroupingNode, "k_trans", "Damping coefficient on rate of detritus transferral by benthic filter feeders", "");
	createNode(fp, childGroupingNode, "k_refDL", "Reference labile detrit. level in water column (if higher availability to omnivores reduced)", "", FLOAT, "10.0");
	createNode(fp, childGroupingNode, "k_refDR", "Reference refract. detrit. level in water column (if higher availability to omnivores reduced)", "", FLOAT, "20.0");
	createNode(fp, childGroupingNode, "k_refsDL", "Reference labile detrit. level in sediments (if higher availability to omnivores reduced)", "", FLOAT, "10000.0");

	/*# Clearance rate of each vertebrate group, per age class                mg3(mg N)-1 d-1*/
	createNode(fp, groupingNode, "flagfishrates",
			"Switch to show whether vertebrate clearance and growth rates are absolute=TRUE, or as proportion of body mass=FALSE", "", BOOLEAN, "0");

	parseFile(bm, fp, groupingNode, "ClearanceRate", "^C_[A-Z]{2,3}$", "Clearance Rate", "mg3(mg N)-1 d-1",
			FLOATARRAY, bm->K_num_cohorts,
			InitVertSpeciesZeroValuesXML, SpeciesLastXMLFunction);
	parseFileSingleLine(bm, fp, groupingNode, "InvertebrateClearanceRate", "^C_.*_T15$", "Invertebrate Clearance Rate", "mg3(mg N)-1 d-1",
			FLOATARRAY, "0.0002 - 0.4",
			InitInvertSpeciesZeroValuesXML, InvertebrateClearanceRateXMLFunction);

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Growth_Rates", "Consumer growth - this is used by Holling type feeding (predcase 0, 1, 2)", "", "");
	parseFile(bm, fp, childGroupingNode, "VertebrateGrowthRate", "^mum_[A-Z]{2,3}$",
			"Vertebrate Growth Rate. These are not corrected for temperature before use. Array length is the number of age groups.", "mg N d-1",
			FLOATARRAY, bm->K_num_cohorts,
			InitVertSpeciesZeroValuesXML, SpeciesLastXMLFunction);
	parseFileSingleLine(bm, fp, childGroupingNode, "InvertebrateGrowthRate", "^mum.*_T15$",
			"Invertebrate Growth Rate. These are corrected for temperature before use.", "mg N d-1",
			FLOATARRAY, "0.001 - 2.5",
			InitInvertSpeciesZeroValuesXML,	InvertebrateClearanceRateXMLFunction);

	createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			KL_id,
			"FLAG_KL",
			"^KL_([A-Z]{2,3})$",
			"Seed bank/population refuge based on consumer intake if available food below this feeding slows/stops so can't eat out all food. This is used by min-max feeding (predcase 4)",
			"mg N m-3", FLOAT, "0.05 - 4000");
	createSpeciesParamXML(bm, fp, groupingNode, KU_id, "FLAG_KU", "^KU_([A-Z]{2,3})$",
			"Saturation levels for consumer food intake. This is used by min-max feeding (predcase 4)", "mg N m-3", FLOAT, "");

	/* These two are invert only paramaters */
	newnode = InitInvertPredatorXML(bm, groupingNode, "FLAG_SEARCH_VOLUME", "Search volume - used by size specific Holling type III (predcase 5)",
			"m3 d-1");
	createSpeciesParamXML(bm, fp, groupingNode, vl_id, "FLAG_SEARCH_VOLUME", "^vl_", "", "", FLOAT, "0.00005 - 0.4");

	createSpeciesParamXML(bm, fp, groupingNode, vla_T15_id, "FLAG_VLA_T15", "vla_[A-Z]{2,3}_T15$", "Coefficient of search volume", "", FLOAT, "1.0 - 5.0");
	createSpeciesParamXML(bm, fp, groupingNode, vlb_id, "FLAG_VLB", "^vlb_", "Exponent for search volume relation", "", FLOAT, "0.25 - 0.55");

	newnode = InitInvertPredatorXML(bm, groupingNode, "FLAG_HANDOVER_TIME",
			"Handother deep demersal time - used by size specific Holling type III (predcase 5)", "d");
	createSpeciesParamXML(bm, fp, groupingNode, ht_id, "FLAG_HANDOVER_TIME", "^ht_", "", "d", FLOAT, "0.14 - 100.0");

	createSpeciesParamXML(bm, fp, groupingNode, hta_id, "FLAG_HTA", "^hta_", "Coefficient of handling deep demersal time", "", FLOAT, "10.0 - 250.0");
	createSpeciesParamXML(bm, fp, groupingNode, htb_id, "FLAG_HTB", "^htb_", "Exponent for handling time relation", "", FLOAT, "0.1 - 0.63");

	createSpeciesParamXML(bm, fp, groupingNode, pR_id, "FLAG_PR", "^pR_", "Vertebrate preference for rebuilding reserves over structure", "", FLOAT, "2.0 - 5.0");
	createSpeciesParamXML(bm, fp, groupingNode, li_a_id, "FLAG_LI_A", "^li_a_", "Coefficient of allometic length-weight relation", "", FLOAT, "0.0048 - 0.0178");
	createSpeciesParamXML(bm, fp, groupingNode, li_b_id, "FLAG_LI_B", "^li_b_", "Exponent in allometic length-weight relation", "", FLOAT, "3.0");
	createSpeciesParamXML(bm, fp, groupingNode, min_li_mat_id, "FLAG_MIN_LI_MAT", "^min_li_mat_", "This is the minimum size (in cm) that FXX can spawn - if don't want this option on set it to 0.", "cm", FLOAT, "0");


	/* Assimilation_Efficiency parameters */
	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Assimilation_Efficiency", "Assimilation efficiency values", "", "");


	//reateSpeciesParamXML(bm, fp, childGroupingNode, E2_id, "FLAG_EPLANT", "^EPlant_", "Assimilation efficiencies of consumers on plants", "");

	createSpeciesParamXML(bm, fp, childGroupingNode, E1_id, "FLAG_E", "^E_([A-Z]{2,3})$",
			"Assimilation efficiency of consumers on live food and carrion", "", FLOAT, "");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGroupingNode, "FLAG_EDL", "Assimilation efficiency of consumers on labile detritus", "", "");
	InitInvertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, childGroupingNode, E3_id, "FLAG_EDL", "^EDL_([A-Z]{2,3})$","", "", FLOAT, "0.002 - 0.5");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGroupingNode, "FLAG_EDR", "Assimilation efficiency of consumers on refractory detritus", "", "");
	InitInvertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, childGroupingNode, E4_id, "FLAG_EDR", "^EDR_([A-Z]{2,3})$", "", "", FLOAT, "0.001 - 0.25");

	createSpeciesParamXML(bm, fp, childGroupingNode, E2_id, "FLAG_EPLANT", "^EPlant_", "Assimilation efficiencies of consumers on plants", "", FLOAT, "0.01 - 0.9");

	node = createSpeciesParamXML(bm, fp, childGroupingNode, flagq10eff_id, "FLAG_Q10EFF", "^flagq10eff",
			"Switch indicating whether or not efficiency of assimilation is temperature dependent", "", LOOKUP, "1");

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "no (same efficiency regardless)");
	createAtlantisLookupValueXML(lookupNode, "1", "poorer when cooler");
	createAtlantisLookupValueXML(lookupNode, "2", "poorer when warmer");



	parseFile(bm, fp, childGroupingNode, "FLAG_Q10", "^q10_",
			"Exponent in temperature effect on rate parameters", "",
			FLOATARRAY, bm->K_num_tot_sp,
			InitSpeciesQ10ValuesXML, SpeciesLastXMLFunction);
}

void createRecruitmentXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	int readinPopratioFlag;
	xmlNodePtr groupAttribute, attributeNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Recruitment", "Recruitment options", "", "");

	createNode(fp, groupingNode, "flagtrecruitdistrib", "0=humped recruit arrival distrib, 1=flat distrib of recruits", "", BOOLEAN, "1");

	groupAttribute = parseFile(
			bm,
			fp,
			groupingNode,
			"KDENR",
			"^KDENR_([FSRW]|PIN)",
			"Total number of new recruits for the year (used if recruit flag is set to 1)  or number produced per adult (used if recruit flag is set to 12). Array size is number of stocks for that species.",
			"",
			FLOATARRAY, bm->K_num_stocks_per_sp,
			InitAgeStructuredSpeciesXML, SpeciesLastXMLFunction);
	parseFileSingleLine(bm, fp, groupAttribute, "KDENR", "^KDENR_(CEP|PWN)", "", NULL, FLOATARRAY, "0.01",
			NULL, SpeciesLastXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, PP_id, "FLAG_PP", "^PP_", "Primary production dependent recruitment", "", FLOAT, "");

	createSpeciesParamXML(bm, fp, groupingNode, Ralpha_id, "FLAG_RALPHA", "^Ralpha_", "Alpha in Ricker recruitment", "", FLOAT, "");
	createSpeciesParamXML(bm, fp, groupingNode, Rbeta_id, "FLAG_RBETA", "^Rbeta_", "Beta in Ricker recruitment", "", FLOAT, "");

	createSpeciesParamXML(bm, fp, groupingNode, BHalpha_id, "FLAG_BHALPHA", "^BHalpha_", "Alpha in Beverton-Holt recruitment", "", FLOAT, "");
	createSpeciesParamXML(bm, fp, groupingNode, BHbeta_id, "FLAG_BHBETA", "^BHbeta_", "Beta in Beverton-Holt recruitment", "", FLOAT, "");

	parseFile(
			bm,
			fp,
			groupingNode,
			"recSTOCK",
			"^recSTOCK_",
			"Stock specific recruitment scalars - to represent differential recruitment effectiveness for different stocks. Maybe contributing factor for regional differences in stock size, but required in calibration occassionally. If don't believe there is stock specific differences set array cell contents to 1.0",
			"",
			FLOATARRAY, bm->K_num_stocks_per_sp,
			InitVertSpeciesZeroValuesXML, SpeciesLastXMLFunction);
	createSpeciesParamXML(bm, fp, groupingNode, recover_mult_id, "FLAG_RECOVER_MULT", "^recover_mult_",
			"Recruitment modifiers to 'encourage recovery' of stocks", "", FLOAT, "1.0");

	createNode(fp, groupingNode, "recover_trigger", "Prop. of init. stock remaining that triggers 'encourage recovery'", "", FLOAT, "");
	createNode(fp, groupingNode, "recover_span", "Number of days from initial trigger until recover_mult used", "days", FLOAT, "");
	createNode(fp, groupingNode, "recover_subseq", "Number of years in a row where get increased recruitment", "years", FLOAT, "");

	createSpeciesParamXML(bm, fp, groupingNode, recover_start_id, "FLAG_RECOVERSTART", "^recover_start",
			"Starting time of perscribed recruitment 'recovery' of stocks", "day", INTEGER, "");

	//# Log-normal random recruitment
	createNode(fp, groupingNode, "lognorm_mu", "Centre for lognormal distribution of the number of recruits", "", FLOAT, "");
	createNode(fp, groupingNode, "lognorm_sigma", "Variation of lognormal distribution of the number of recruits", "", FLOAT, "");

	createSpeciesParamXML(bm, fp, groupingNode, log_mult_id, "FLAG_LOG_MULT", "_log_mult$", "Log-normal random recruitment", "", FLOAT, "");

	createSpeciesParamXML(bm, fp, groupingNode, KWSR_id, "FLAG_KWSR", "^KWSR_", "Structural weight of group recruits", "mg N m-3", FLOAT, "0.01 - 117362680.0");
	createSpeciesParamXML(bm, fp, groupingNode, KWRR_id, "FLAG_KWRR", "^KWRR_", "Reserve weight of group recruits", "mg N m-3", FLOAT, "0.038 -  311011104.0");

	createSpeciesParamXML(bm, fp, groupingNode, min_spawn_temp_id, "FLAG_MIN_SPAWN_TEMP", "_min_spawn_temp$", "Minimum spawning temperature", "deg C", FLOAT, "4.0 - 22.0");
	createSpeciesParamXML(bm, fp, groupingNode, max_spawn_temp_id, "FLAG_MAX_SPAWN_TEMP", "_max_spawn_temp$", "Maximum spawning temperature", "deg C", FLOAT, "21.0 - 25.0");

	createSpeciesParamXML(bm, fp, groupingNode, AgeClassSize_id, "FLAG_AGECLASSSIZE", "_AgeClassSize$",
			"Number of years represented in each age class", "years", FLOAT, "1 - 10");

	groupAttribute = parseFile(bm, fp, groupingNode, "FLAG_TIME_AGE", "^Time_Age_", "Day of year that the group ages.", "day",
			FLOAT, bm->K_num_cohorts,
			InitAGESTRUCTUREDBIOMASSSpeciesXML, SpeciesLastXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, age_mat_id, "FLAG_AGE_MAT", "_age_mat$", "First mature age class", "", INTEGER, "1 - 4");

	/* These are only read in if the readin_popratio flag is true */
	groupAttribute = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Setup");
	if(groupAttribute == NULL)
		quit("Node steup not found\n");
	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupAttribute, "readin_popratio");
	readinPopratioFlag = getAtlantisNodeValueInt(ATLANTIS_ATTRIBUTE, attributeNode);

	if (readinPopratioFlag == TRUE)
		parseFile(bm, fp, groupingNode, "popratioStock", "popratioStock[1234]$",
				"Vectors of pre-existing age distirbutions (how numbers within age class are split up by years in that class)", "",
				FLOATARRAY, bm->K_num_stocks_per_sp,
				InitPopRatioStockXML, PopRatioStockXMLFunction);

	parseFile(bm, fp, groupingNode, "VerticalRecruitLocation", "_recruit_vdistrib",
			"Recruit location vertical distibutions - uses appropriate VERTday or VERTnight entry from movement parameters above", "",
			FLOATARRAY, bm->wcnz,
			InitVertSpeciesZeroValuesXML, SpeciesXMLFunction);
}

void createReproductionXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, parentNode, node, lookupNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Reproduction", "Reproduction variables", "", "");

	node = createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			flagmother_id,
			"Provided_Parental_Care",
			"^flagmother",
			"Flag indicating whether the vertebrate group provides parental care for young until maturity (0 = no, 1 = yes, -1 = semelparous so die after reproduction)",
			"", LOOKUP, "");

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "no");
	createAtlantisLookupValueXML(lookupNode, "1", "yes");
	createAtlantisLookupValueXML(lookupNode, "-1", "semelparous so die after reproduction");

	node = createSpeciesParamXML(bm, fp, groupingNode, flagrecruit_id, "Recruitment_Function", "^flagrecruit",
			"Vertebrate reproduction related flags. The flagrecruit entries refer to the recruitment function used.", "", LOOKUP, "3");

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "1", "Constant");
	createAtlantisLookupValueXML(lookupNode, "2", "dependent on prim producers (Chla)");
	createAtlantisLookupValueXML(lookupNode, "3", "Beverton-Holt");
	createAtlantisLookupValueXML(lookupNode, "4", "lognormal");
	createAtlantisLookupValueXML(lookupNode, "5", "dependent on all plankton groups not just Chla");
	createAtlantisLookupValueXML(lookupNode, "6", "Bev-Holt with lognormal variation added");
	createAtlantisLookupValueXML(lookupNode, "7", "Bev-Holt with 'encourage recovery'");
	createAtlantisLookupValueXML(lookupNode, "8", "Bev-Holt with perscribed 'recovery'");
	createAtlantisLookupValueXML(lookupNode, "9", "Ricker");
	createAtlantisLookupValueXML(lookupNode, "10", "Standard Bev-Holt (no explict use of spawn included)");
	createAtlantisLookupValueXML(lookupNode, "11", "pupping/calving linearly dependent on maternal condition");
	createAtlantisLookupValueXML(lookupNode, "12", "pupping/calving a fixed number per adult spawning");
	createAtlantisLookupValueXML(lookupNode, "13", "forced timeseries of recruitment");

	node = createSpeciesParamXML(bm, fp, groupingNode, flagrecpeak_id, "FLAG_RECPEAK",
			"^flagrecpeak",
			"Vertebrate reproduction strength flags.", "", BOOLEAN, "1");

	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "only moderate variation in year class strength possible, mainly for top predators with few young per reproductive event, relative strength set using recruitRangeFlat");
	createAtlantisLookupValueXML(lookupNode, "1", "very strong year classes possible, relative strength set using recruitRange");


	node = createSpeciesParamXML(bm, fp, groupingNode, flaglocalrecruit_id, "FLAG_LOCALRECRUIT", "^flaglocalrecruit", "Local recruitment", "", LOOKUP, "0");
	lookupNode = createAtlantisLookupXMLNode(node);
	createAtlantisLookupValueXML(lookupNode, "0", "independent distribution");
	createAtlantisLookupValueXML(lookupNode, "1", "demersal and piscivorous fish recruit at parental locations");
	createAtlantisLookupValueXML(lookupNode, "2", "external reproduction");

	createSpeciesParamXML(bm, fp, groupingNode, flagbearlive_id, "Bearlive_Flag", "^flagbearlive",
			"Flag indicating whether the vertebrate group bears live young", "", BOOLEAN, "");
	createSpeciesParamXML(bm, fp, groupingNode, feed_while_spawn_id, "Feed_While_Spawn_Flag", "^feed_while_spawn",
			"Flag indicating whether feed during the spawning period", "", BOOLEAN, "0");
	createSpeciesParamXML(bm, fp, groupingNode, flagtempsensitive_id, "Temp_Sensitive_Flag", "^flagtempsensitive",
			"Temperature sensitivity of vertebrates and age structured biomass groups", "", BOOLEAN, "0");

	parentNode = createSpeciesCohortParamXML(bm, fp, doc, groupingNode, Time_Spawn_id, "FLAG_TIME_SPAWN", "_Time_Spawn$",
			"Day of year the group spawns", "day", INTEGER, "0 - 360");

	/* Add the age structured biomass values*/
	InitAGESTRUCTUREDBIOMASSSpeciesXML(bm, parentNode);
	parseFile(bm, fp, parentNode, "FLAG_TIME_SPAWN", "^Time_Spawn_", "day", NULL,
			INTEGER, -1,
			NULL, TimeSpawnFunction);

	createSpeciesParamXML(bm, fp, groupingNode, spawn_period_id, "FLAG_SPAWN_PERIOD", "_spawn_period$", "Period of spawning in days", "days", INTEGER, "1 - 365");
	createSpeciesParamXML(bm, fp, groupingNode, Recruit_Time_id, "Recruitment_Function_TIME", "_Recruit_Time$", "Length of larval period in days", "days", INTEGER, "20 - 720");
	createSpeciesParamXML(bm, fp, groupingNode, Recruit_Period_id, "Recruitment_Function_PERIOD", "^Recruit_Period", "Length of time recruits arrive over",
			"days", INTEGER, "15 - 90");

	createSpeciesParamXML(bm, fp, groupingNode, KSPA_id, "FLAG_KSPA", "^KSPA_", "Constant in spawning formulation", "", FLOAT, "31.93 - 38376.9");
	createSpeciesParamXML(bm, fp, groupingNode, FSP_id, "FLAG_FSP", "^FSP_[A-Z]{2,3}$", "Fraction used in spawning formulation", "", FLOAT, "0.16 - 0.425");

	parseFile(bm, fp, groupingNode, "SpawningProportion", "^FSPB_", "Proportion of the population (per age) spawning", "",
			FLOATARRAY, bm->K_num_cohorts,
			InitVertSpeciesZeroValuesXML, SpeciesLastXMLFunction);

	parseFile(bm, fp, groupingNode, "RecruitDistribution", "_recruit_hdistrib$", "Recruit location spatial distributions. One value per functional group per box in the model.", "",
			FLOATARRAY, bm->nbox,
			InitVertSpeciesZeroValuesXML,			SpeciesXMLFunction);

	//# Distribution of recruits within recruitment period
	createNode(fp, groupingNode, "rec_m", "", "", FLOAT, "");
	createNode(fp, groupingNode, "rec_sigma", "", "", FLOAT, "");
	createNode(fp, groupingNode, "recruitRange", "max relative cohort strength (multiplicative) for groups with strong year classes", "", FLOAT, "");
	createNode(fp, groupingNode, "recruitRangeFlat", "max relative cohort strength (multiplicative) for groups without strong year classes", "", FLOAT ,"");

	createNode(fp, groupingNode, "ref_chl", "Reference level of chla", "", FLOAT, "1.5");

}
void createStockStructureXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Stock_Structure", "Stock Structure", "", "");
	parseFile(bm, fp, groupingNode, "StockStructure", "[A-Z]{2,3}_stock_struct$", "Stock Structure. One value per functional group per box.", "",
			INTEGERARRAY, bm->nbox,
			InitVertSpeciesZeroValuesXML, SpeciesXMLFunction);
	parseFile(
			bm,
			fp,
			groupingNode,
			"VerticalStockStructure",
			"[A-Z]{2,3}_vert_stock_struct$",
			"Vertical Stock Structure First entry for each vector refers to water column layer closest to the sediment and then up through the watercolumn to surface most layer on the extreme right",
			"",
			INTEGERARRAY, bm->wcnz,
			InitVertSpeciesZeroValuesXML, SpeciesXMLFunction);

	createNodeValueNextLine(
				fp,
				groupingNode,
				"regID",
				"Regional output information - when want overall Biom.txt file split by region too Biomass reporting regions - give the region each box will be counted in (so if two regions each box must be either in region 0 or 1 etc)",
				"", INTEGER);

}
void createDetritusConversionXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Detritus_Conversion", "Conversion to detritus", "", "");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "FLAG_FDG", "Fraction of non-assimilate lost to detritus  - Detrit contrib from unassim material ingested by group", "", "");
	InitInvertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, groupingNode, FDG_id, "FLAG_FDG", "^FDG_([A-Z]{2,3})$", "", "", FLOAT, "0.1 - 0.5");

	newnode = InitPredatorXML(bm, groupingNode, "FLAG_FDGDL",
			"Fraction of non-assimilate from labile detrital food lost to detritus  - Detrit contrib from unassim lab detrit ingested by group", "");
	createSpeciesParamXML(bm, fp, groupingNode, FDGDL_id, "FLAG_FDGDL", "^FDGDL_", "", "", FLOAT, "0.0 - 0.9");


	newnode = InitInvertPredatorXML(bm, groupingNode, "FLAG_FDGDR", "Fraction of non-assimilate from refractory detrital food lost to detritus ", "");
	createSpeciesParamXML(bm, fp, groupingNode, FDGDR_id, "FLAG_FDGDR", "^FDGDR_", "", "", FLOAT, "0.5 - 0.95");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "FLAG_FDM", "Fraction of mortality products lost to detritus - Detrit contrib from mortality of group", "", "");
	InitInvertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, groupingNode, FDMort_id, "FLAG_FDM", "^FDM_([A-Z]{2,3}$)", "", "", FLOAT, "0.2 - 0.6");

	//# Split up of losses to detritus between labile and refractory detritus
	createNode(fp, groupingNode, "FDL_fish", "Split between DL and DR for fish", "", FLOAT, "0.0 - 1.0");
	createNode(fp, groupingNode, "FDL_benth", "Split between DL and DR for benthos", "", FLOAT, "0.0 - 1.0");
	createNode(fp, groupingNode, "FDL_top", "Split between DL and DR for top predators", "", FLOAT, "0.0 - 1.0");
	createNode(fp, groupingNode, "FDL_wc", "Split between DL and DR for pelagic invertebrates", "", FLOAT, "0.0 - 1.0");

	//# Fraction of bacterial losses sent to detritus
	createNode(fp, groupingNode, "FPB_DR", "Detrit contrib from pelagic bacteria", "", FLOAT, "0.2");
	createNode(fp, groupingNode, "FBB_DR", "Detrit contrib from sediment bacteria", "", FLOAT, "0.2");

	//# Fraction of bacterial losses sent to DON
	createNode(fp, groupingNode, "FPB_DON", "DON contrib from pelagic bacteria", "", FLOAT, "0.05");
	createNode(fp, groupingNode, "FBB_DON", "DON contrib from sediment bacteria", "", FLOAT, "0.05");

	//# Fraction of infaunal NH involved in denitrification
	createNode(fp, groupingNode, "Fben_den", "Fraction of NH release from OB and BD used in nitrif etc calcs", "", FLOAT, "0.5 - 0.7");
}

void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	xmlNodePtr groupingNode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL) {
		quit("Cannot open biological input file. \n");
	}

	doc = xmlNewDoc((unsigned char *)"1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP], NULL);
	addNodeProperty(rootnode, AtlantisXMLObjectNAMES[ATLANTIS_ATTRIBUTE_GROUP][ATTRIBUTE_NAME], "AtlantisBiology");

	//rootnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Setup", "Those determining set-up and recording", "", "");

	xmlDocSetRootElement(doc, rootnode);

	createSetupXML(bm, fp, doc, rootnode);
	speciesXML(bm, fp, doc, rootnode);

	createPhysicalLimXML(bm, fp, doc, rootnode);
	createPhysicalChemicalXML(bm, fp, doc, rootnode);
	createToleranceXML(bm, fp, doc, rootnode);

	createPrimaryProduceXML(bm, fp, doc, rootnode);
	createBacteriaXML(bm, fp, doc, rootnode);
	createHabitatXML(bm, fp, doc, rootnode);
	createSpatialThresholdXML(bm, fp, doc, rootnode);
	createMovementXML(bm, fp, doc, rootnode);

	/* migration information */
	createMigrationXML(bm, fp, doc, rootnode);
	createVertBodyXML(bm, fp, doc, rootnode);

	createDietXML(bm, fp, doc, rootnode);

	/* Fish Resperation */
	createFishRespirationXML(bm, fp, doc, rootnode);

	createMortalityXML(bm, fp, doc, rootnode);
	createDetritusConversionXML(bm, fp, doc, rootnode);

	createRecruitmentXML(bm, fp, doc, rootnode);
	createStockStructureXML(bm, fp, doc, rootnode);
	createReproductionXML(bm, fp, doc, rootnode);


	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Invading_Species", "Parameters associated with invading species", "", "");
	createNode(fp, groupingNode, "invading_sp_model", "", "", INTEGER, "");
	createNode(fp, groupingNode, "InvaderIndex", "", "", INTEGER, "");
	createNode(fp, groupingNode, "minInvaderAge", "", "", INTEGER, "");
	createNode(fp, groupingNode, "maxInvaderAge", "", "", INTEGER, "");
	createNode(fp, groupingNode, "InvaderEntryBox", "", "", INTEGER, "");
	createNode(fp, groupingNode, "InvaderMinDepth", "", "", FLOAT, "");
	createNode(fp, groupingNode, "InvaderMaxDepth", "", "", FLOAT, "");
	createNode(fp, groupingNode, "InvaderStartDay", "", "", FLOAT, "");
	createNode(fp, groupingNode, "InvaderEndDay", "", "", FLOAT, "");
	createNode(fp, groupingNode, "InvaderScalar", "", "", FLOAT, "");
	createNode(fp, groupingNode, "InvaderSpeed", "", "", FLOAT, "");

	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();
	// quit("");

	return;
}
