/**

 \file
 \brief This file contains utility functions that are used in the conversion code.




 Changes:

	06-01-2010 Bec Gorton
	Added the homerangerad_id and rangeoverlap_id parameters to the createSpeciesParamXML function.

 */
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
#include <atecologylib.h>
#include "convertXML.h"
#include "atXMLUtil.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>



static regmatch_t pmatch[32];

int at_compileRegExpression(regex_t *regBuffer, char *str)
{
	int returnValue;
	regBuffer->re_nsub = 1;
	returnValue = regcomp(regBuffer, str, REG_EXTENDED);

	if(returnValue != 0)
	{
		printf("error compiling regular expression");
		return -1;
	}
	return 0;
}

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr) {
	xmlXPathObjectPtr node;

	node = execute_xpath_expression(doc, (unsigned char *)xpath, NULL);

	if (node->nodesetval->nodeNr > 0)
		xmlNodeSetContent(node->nodesetval->nodeTab[0], (unsigned char *)valueStr);

	xmlXPathFreeObject(node);
}

int getNodeValue(xmlDocPtr doc, char *xpath, int doQuit, char *value) {
	char *tempValue;
	xmlXPathObjectPtr node;
	printf("getNodeValue - xpath = %s\n", xpath);

	node = execute_xpath_expression(doc, (unsigned char *)xpath, NULL);

	/* If the parent node is not NULL we can just create the new node and add to the parent */
	//	if(node == NULL || node->nodesetval->nodeNr  == 0 )
	//		quit("%s node not found in XML\n", xpath);

	if (node->nodesetval->nodeNr > 0) {
		/* This is just ugly but it shoudl work - i should just be able to set the pointer */
		tempValue = (char *)xmlNodeGetContent(node->nodesetval->nodeTab[0]);
		strcpy(value, tempValue);
		free(tempValue);
		xmlXPathFreeObject(node);
		return 1;
	} else {

		if (doQuit)
			quit("getNodeValue - xpath %s not found", xpath);

		xmlXPathFreeObject(node);
		return 0;
	}
}


xmlNodePtr parseFile(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr cur, char *tag, char *regEx, char *comment, char *units, int type, int length, int required,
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

	if (!found && required)
		quit("ParseFile %s not found. Regex = %s\n", tag, regEx);

	setNodeProperty(newnode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	setNodeProperty(newnode, "ArrayLength", lengthStr);

	return newnode;
}


xmlNodePtr parseFileSingleLine(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, char *tag, char *regEx, char *comment, char *units, int type, char *recommendedValue,
		int required,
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
	if (found == FALSE && required == TRUE)
		quit("Could not find any lines to match tag %s, regEx = %s\n", tag, regEx);

	regfree(&(regBuffer));
	setNodeProperty(newnode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	setNodeProperty(newnode, "AttributeRecommendedValue", recommendedValue);

	return newnode;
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
	if(newNode == NULL){
		newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
		addNodeProperty(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
		addNodeProperty(newNode, "AttributeRecommendedValue", recommendedValue);
	}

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
	            case q10_method_id:
	            case q10_optimal_temp_id:
	            case q10_correction_id:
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
				case min_li_mat_id:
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
				case mindepth_id:
				case maxdepth_id:
				case homerangerad_id:
				case rangeoverlap_id:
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
				case min_move_salt_id:
				case max_move_salt_id:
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
					quit("createSpeciesParamXML: paramID not found = %d, tag = %s\n", paramID, tag);

				}


				/* Get the groupCode */
				guild = getFunctionalGroupIndex(bm, speciesStr);
				if(guild != -1){

					/* Get the next token. */
					valuestr = strtok(NULL, seps);
					//printf("varStr = %s, valuestr = %s\n", varStr, valuestr);
					/* Set the group attribute - if the node does not already exist it will be created */
					setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, valuestr);
				}
			}
		}
	}
	regfree(&(regBuffer));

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
