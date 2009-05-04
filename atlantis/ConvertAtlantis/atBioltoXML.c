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
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

static regmatch_t pmatch[32];
char *cohortStrings[] = { "juv", "adult" };

extern int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);

//
//void addNewGroupCodeNode(xmlNodePtr parent, int guild, char *value){
//	xmlNodePtr newNode;
//
//	newNode = xmlNewChild(parent, NULL, (unsigned char *)"GroupValue", (unsigned char *)"");
//	xmlNewChild(newNode, NULL, (unsigned char *)"GroupCode", (unsigned char *) FunctGroupArray[guild].groupCode);
//	xmlNewChild(newNode, NULL, (unsigned char *)"Value", (unsigned char *)value);
//}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAgeStructuredSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {

			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
//
//			groupnode = xmlNewNode(NULL, (unsigned char *) FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitInvertSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
		}
	}
}
/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAGESTRUCTUREDBIOMASSSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitInvertSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  "", "", "0");
//
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//			xmlNodeSetContent(groupnode, "0");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitInvertEfficiencyXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0) {
			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);
			if (FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "1.0");
				//xmlNodeSetContent(groupnode, "1.0");
			else
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
				//xmlNodeSetContent(groupnode, "0.0");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the predator data.
 */
xmlNodePtr InitOxygenXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	//xmlNodePtr groupnode;
	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

//	addCommentNode(parent, comment, units);
//
//	xmlNewChild(parent, NULL, (unsigned char *)tag, (unsigned char *)"");
//	newnode = xmlNewNode(NULL, tag);
//	xmlAddChild(parent, newnode);
	//xmlSetProp(newnode, "comment", comment);
	//xmlSetProp(newnode, "units", units);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			if (FunctGroupArray[guild].invert_type == PL_BACT || FunctGroupArray[guild].invert_type == SED_BACT || FunctGroupArray[guild].invert_type
					== MOB_EP_OTHER || FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == SM_INF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type == SED_EP_FF) {
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "0.0");

				//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
				//xmlAddChild(newnode, groupnode);
				//xmlNodeSetContent(groupnode, "0.0");
			}
		}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the predator data.
 */
xmlNodePtr InitPredatorXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	//xmlNodePtr groupnode;
	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
//	addCommentNode(parent, comment, units);
//	xmlNewChild(parent, NULL, (unsigned char *)tag, (unsigned char *)"");
//	newnode = xmlNewNode(NULL, tag);
//	xmlAddChild(rootnode, newnode);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isPredator == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "0.0");
//
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(newnode, groupnode);
//			xmlNodeSetContent(groupnode, "0.0");
		}
	}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the invertebrate predator data.
 */
xmlNodePtr InitInvertPredatorXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	//xmlNodePtr groupnode;
	int guild;
	xmlNodePtr newNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
//	addCommentNode(parent, comment, units);
//	xmlNewChild(parent, NULL, (unsigned char *)tag, (unsigned char *)"");
//	newnode = xmlNewNode(NULL, tag);
//	xmlAddChild(parent, newnode);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, "", "", "0.0");

//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(newnode, groupnode);
//			xmlNodeSetContent(groupnode, "0.0");
		}
	}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the invertebrate consumer data.
 */
xmlNodePtr InitInvertConsumerXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units, int value) {

	//xmlNodePtr groupnode;
	int guild;
	xmlNodePtr newNode;
	char valueStr[20];
	sprintf(valueStr, "%d", value);

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

//	addCommentNode(parent, comment, units);
//
//	xmlNewChild(parent, NULL, (unsigned char *)tag, (unsigned char *)"");
//	newnode = xmlNewNode(NULL, tag);
//	xmlAddChild(rootnode, newnode);
	//xmlSetProp(newnode, "comment", comment);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isConsumer == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", valueStr);

//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(newnode, groupnode);
//			xmlNodeSetContent(groupnode, valueStr);
		}
	}
	return newNode;
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitBiomassSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (strlen(FunctGroupArray[guild].name) > 0) {
			if (FunctGroupArray[guild].groupType == BIOMASS) {
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
//				groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//				xmlAddChild(parent, groupnode);
//				xmlNodeSetContent(groupnode, "0");
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitPrimaryProducerSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	//xmlNodePtr groupnode;
	int guild;
	xmlNodePtr newNode;
	//char valueStr[20];

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
//	addCommentNode(parent, comment, units);
//
//	xmlNewChild(parent, NULL, (unsigned char *)tag, (unsigned char *)"");
//	newnode = xmlNewNode(NULL, tag);
//	xmlAddChild(rootnode, newnode);


	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (strlen(FunctGroupArray[guild].name) > 0) {
			if (FunctGroupArray[guild].groupType == BIOMASS && (FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type
					== SM_PHY || FunctGroupArray[guild].invert_type == DINOFLAG || FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)) {

				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "0.0");
//				groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//				xmlAddChild(newnode, groupnode);
//				xmlNodeSetContent(groupnode, "0");
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitVertSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//			xmlNodeSetContent(groupnode, "0");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (strlen(FunctGroupArray[guild].name) > 0) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,"", "", "0.0");
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//			xmlNodeSetContent(groupnode, "0");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAdJuvSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
	//	groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
	//	xmlAddChild(parent, groupnode);
		groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
		//groupNode = addNewGroupCodeNode(parent, guild);

		switch (FunctGroupArray[guild].groupType) {
		case BIOMASS: /* Do nothing */
			break;
		case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
		case AGE_STRUCTURED:
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");

//			cohortnode = xmlNewNode(NULL, "adult");
//			xmlAddChild(groupnode, cohortnode);
//			cohortnode = xmlNewNode(NULL, "juv");
//			xmlAddChild(groupnode, cohortnode);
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
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);

			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
//			cohortnode = xmlNewNode(NULL, "adult");
//			xmlAddChild(groupnode, cohortnode);
//			cohortnode = xmlNewNode(NULL, "juv");
//			xmlAddChild(groupnode, cohortnode);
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
//	char xpath[100];
	char *strPtr;
	//xmlNodePtr parent;
	int speciesIndex;

	strcpy(speciesStr, str);
	strPtr = strchr(speciesStr, '_');
	*strPtr = '\0';
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
//
//	parent = getAttributeFromXPath(doc, prefix);
//	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);
//
//
//	/* Find the parent node in the tree*/
//	sprintf(xpath, "%s[%s", prefix, speciesStr);
//
//	/* Now find the node and set the value */
//	setNodeValue(doc, xpath, valueStr);
}


/**
 */
void SpeciesLastXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
//	char xpath[100];
	int speciesIndex;


	speciesStr = strchr(str, '_');
	speciesStr++;
	if (strchr(speciesStr, '_') != NULL) {
		speciesStr = strchr(speciesStr, '_');
		speciesStr++;
	}
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);


//	/* Find the parent node in the tree*/
//	sprintf(xpath, "%s%s", prefix, speciesStr);
//
//	/* Now find the node and set the value */
//	setNodeValue(doc, xpath, valueStr);
}

void InitMinDepthXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {
			//addNewGroupCodeNode(parent, guild, "0.0");
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0");
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//			xmlNodeSetContent(groupnode, "0");
		}
	}
}

void InitMaxDepthXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {

			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", MAXSEDIMENTDEPTHSTR);
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//			xmlNodeSetContent(groupnode, MAXSEDIMENTDEPTHSTR);
		}
	}
}
void MinDepthXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	int guild;
	char xpath[1000];

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (guild == BFFguild_id || guild == BFDguild_id || guild == BMDguild_id) {
			setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  valueStr);
			//sprintf(xpath, "/AtlantisBiology/AttributeGroup[AttributeGroupName=Movement]/Attribute[AttributeName=MIN_DEPTH]/GroupAttribute[GroupCode=%s]", FunctGroupArray[guild].groupCode);
		//	setNodeValue(doc, xpath, valueStr);
		}
	}
}

void MaxDepthXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
	int guild;
	char xpath[1000];
	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (guild == BFSguild_id || guild == BMLguild_id || guild == BMSguild_id) {
			setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode,  valueStr);
//			sprintf(xpath, "/AtlantisBiology/Movement/MAX_DEPTH/%s", FunctGroupArray[guild].groupCode);
//			printf("xpath = %s\n", xpath);
//
//			setNodeValue(doc, xpath, valueStr);
		}
	}
}

/**
 */
xmlNodePtr createSpeciesParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment, char *units) {
	char *speciesStr = NULL;
	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[500];
	xmlNodePtr newNode;
	regex_t regBuffer;
//	char xpath[100];
	//xmlXPathObjectPtr node;
	char commentString[200];
	//char *currentPath;
	int guild;
	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

	at_compileRegExpression(&regBuffer, regEx);
	printf("Reading in %s values\n", tag);

	fseek(inputFP, 0L, 0);

	/* Check to see if the parent node already exists
	 * If not create the new node.
	 * This allows for cases when we want to pre fill have values in the tree.
	 * */

	newNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag);
	if(newNode == NULL)
		newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
//	currentPath = xmlGetNodePath(parent);
//	sprintf(xpath, "%s/%s", currentPath, (unsigned char *) tag);
//	printf("xpath = %s\n",xpath);
//	free(currentPath);
//
//	/**
//	 * See if the node already exists.
//	 */
//	node = execute_xpath_expression(parent->doc, xpath, NULL);
//
//	if (node->nodesetval->nodeNr > 0) {
//		newNode = node->nodesetval->nodeTab[0];
//	} else {
//
//		newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
//
////		addCommentNode(cur, commentString, units);
////
//////		commentNode = xmlNewComment(commentString);
//////		xmlAddChild(cur, commentNode);
////
////		//addNewGroupCodeNode(parent, guild);
////		newnode = xmlNewNode(NULL, (unsigned char *) tag);
////		xmlAddChild(cur, newnode);
//		//xmlSetProp(newnode, (unsigned char *) "comment", (unsigned char *)comment);
//		//if(strlen(units) > 0)
//		//	xmlSetProp(newnode, (unsigned char *) "units", (unsigned char *)units);
//	}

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

				default:
					quit("createSpeciesParamXML: paramID not found = %d\n", paramID);

				}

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
	//xmlXPathFreeObject(node);
	regfree(&(regBuffer));
	return newNode;
}

/**
 */
xmlNodePtr createSpeciesCohortParamXML(MSEBoxModel *bm, FILE *inputFP, xmlDocPtr doc, xmlNodePtr parent, int paramID, char *tag, char *regEx,
		char *comment, char *units) {
	char *speciesStr = NULL;
	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[500];
	xmlNodePtr newNode, groupnode;
	xmlXPathObjectPtr node;
	regex_t regBuffer;
	int cohort, speciesIndex;
	char xpath[100];
	char currentValue[200];
	char newNodeValue[100];
	char commentString[200];
	xmlNodePtr commentNode;
	char *currentPath;

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

	at_compileRegExpression(&regBuffer, regEx);

	fseek(inputFP, 0L, 0);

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

				//printf("varStr = %s\n", varStr);

				/* Assume all the values are adult unless a 'j' is found*/
				cohort = -1;

				/* Get the speciesName. */
				switch (paramID) {

				case Time_Spawn_id:

					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;
					break;

				case num_migrate_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("flag");

					if (speciesStr[0] == 'j') {
						cohort = juv_id;
						speciesStr++;
					}

					(*strstr(speciesStr, "Migrate")) = '\0';
					break;

				case vla_T15_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("vla_");
					if (speciesStr[0] == 'j') {
						cohort = juv_id;
						speciesStr++;
					}
					(*strstr(speciesStr, "_T15")) = '\0';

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
				} else {
					cohort = juv_id;
				}
				if (speciesIndex == -1)
					quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s\n", speciesStr, varStr, tag);

				/* Get the next token. */
				valuestr = strtok(NULL, seps);
				if (cohort == juv_id)
					setAtlantisXMLNodeValueAppend(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[speciesIndex].groupCode, valuestr, TRUE);
				else
					setAtlantisXMLNodeValueAppend(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[speciesIndex].groupCode, valuestr, FALSE);
//
//
//				/* If the group is age structured then we want to append the value to the node */
//				if (FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED) {
//					/* Get the current value of the node*/
//
//					setGroupAttributeAppend(newNode, speciesIndex, valueStr);
//
//					currentPath = (char *)xmlGetNodePath(newNode);
//					sprintf(xpath, "%s/%s", currentPath, speciesStr);
//					free(currentPath);
//
//
//					/* If the current node value is null then we can just set the node value. If the
//					 * node value is not NULL then we need to either insert the new value in front if
//					 * this is a juv value or append it to the end. There should be a space added
//					 * between values.
//					 */
//					if (getNodeValue(doc, xpath, FALSE, currentValue)) {
//
//						if (cohort == juv_id)
//							sprintf(newNodeValue, "%s %s", valuestr, currentValue);
//						else
//							sprintf(newNodeValue, "%s %s", currentValue, valuestr);
//
//						setNodeValue(doc, xpath, newNodeValue);
//					} else {
//						/* Adding new node */
//						createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,speciesIndex, valuestr);
//
//						//groupnode = xmlNewChild(newnode, NULL, speciesStr, valuestr);
//					}
//				} else {
//					currentPath = xmlGetNodePath(newNode);
//					sprintf(xpath, "%s/%s", currentPath, speciesStr);
//					free(currentPath);
//					//sprintf(xpath, "/AtlantisBiology/%s/%s", (unsigned char *)tag, speciesStr);
//					printf("in here xpath = %s\n", xpath);
//
//					/*
//					 * As we have prefilled some of these values we want to overwrite that value.
//					 * If the node is found then set it else create a new node.
//					 */
//					if (doesNodeExist(doc, xpath)) {
//						setNodeValue(doc, xpath, valuestr);
//					} else {
//						/* Adding new node */
//						createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,speciesIndex, valuestr);
//						//groupnode = xmlNewChild(newnode, NULL, speciesStr, valuestr);
//
//					}
//				}
			}
		}
	}
	//xmlXPathFreeObject(node);
	regfree(&(regBuffer));
	//c_free1d(currentValue);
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

//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
//				newnode = xmlNewNode(NULL, "juv");
//				xmlAddChild(groupnode, newnode);
//				newnode = xmlNewNode(NULL, "adult");
//				xmlAddChild(groupnode, newnode);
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
	//char xpath[100];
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

	/* Find the parent node in the tree*/
	if (cohort != -1){
		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);

		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[cohort], finalValues);
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateFoodAvail/%s/%s", speciesStr, cohortStrings[cohort]);
	}else{
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  finalValues);
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateFoodAvail/%s", speciesStr);
	}


	/* Now find the node and set the value */
	//setNodeValue(doc, xpath, finalValues);

	/* Now set the sediment detritus values.*/
	attributeGroupNode = parent->parent;
	attributeNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroupNode, "DetritusSedimentFoodAvail");
	if (cohort != -1){

		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[speciesIndex].groupCode);


		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[cohort], sedimentValues);
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/DetritusSedimentFoodAvail/%s/%s", speciesStr, cohortStrings[cohort]);
	}else{
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[speciesIndex].groupCode, sedimentValues);
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/DetritusSedimentFoodAvail/%s", speciesStr);
	}
	//setNodeValue(doc, xpath, sedimentValues);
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
	//char xpath[100];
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

	//char *endOfvaluesPtr;
	//strcpy(tempBuf, valueStr);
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

	/* Find the parent node in the tree*/
	//sprintf(xpath, "/AtlantisBiology/Diet_Information/VertebrateFoodAvail/%s/%s/%sprey", speciesStr, cohortStrings[i], cohortStrings[j]);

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

	//setNodeValue(doc, xpath, finalValues);

	/* Now set the sediment detritus values.*/
	//TODO: Check that this is correct - seems strange to always be using the juv values.

	attributeGroupNode = parent->parent;
	attributeNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroupNode, "DetritusSedimentFoodAvail");
	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[speciesIndex].groupCode);
	ageClassNode = getOrCreateAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[i]);


	//sprintf(xpath, "/AtlantisBiology/Diet_Information/DetritusSedimentFoodAvail/%s/%s", speciesStr, cohortStrings[i]);
	//printf("xpath = %s\n", xpath);
	/* See if there are already some values - if not use these one */
	tempValues = getNodeProperty(ageClassNode, "AgeClassAttributeValue");

	if (strcmp(sedimentValues, " 0 0 0") != 0) {
		// printf("in here\n");
		if (tempValues == NULL || strcmp(tempValues, " 0 0 0") == 0 || strlen(tempValues) == 0) {
			//setNodeValue(doc, xpath, sedimentValues);
			setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[i], sedimentValues);
			//   printf("setting values \n");
		}
	}
}

/**
 *	\brief Create the XML structure to hold the detritus sediment diet availability,
 */
void InitSedimentFoodAvailXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	int guild;
	xmlNodePtr newNode;
	xmlNodePtr groupNode;

	newNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

//	addCommentNode(parent, comment, units);
//
//	tagNode = xmlNewChild(parent, NULL, tag, "");

	/* Create a node for each functional group*/
	for (guild = 0; guild < (bm->K_num_tot_sp + bm->K_num_detritus); guild++) {

		if (FunctGroupArray[guild].isVertebrate == TRUE
				|| (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE)) {

			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newNode,FunctGroupArray[guild].groupCode, "", "", "");

			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
		//	xmlAddChild(tagNode, groupnode);
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "0 0 0");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "0 0 0");

//				newnode = xmlNewChild(groupnode, NULL, "juv", "");
//				xmlNodeSetContent(newnode, " 0 0 0");
//				newnode = xmlNewChild(groupnode, NULL, "adult", "");
//				xmlNodeSetContent(newnode, " 0 0 0");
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
	for (guild = 0; guild < bm->K_num_vert_sp; guild++) {

		groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
//
//		groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//		xmlAddChild(parent, groupnode);

		cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
		createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "adult", "", "", "");
		createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "juv", "", "", "");


		cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
		createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "adult", "", "", "");
		createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, "juv", "", "", "");



//		addNewAgeClassNode(groupNode, "adult");
//		addNewAgeClassNode(groupNode, "juv");

//		newnode = xmlNewNode(NULL, "juv");
//		xmlAddChild(groupnode, newnode);
//		eatnode = xmlNewNode(NULL, "juvprey");
//		xmlAddChild(newnode, eatnode);
//		eatnode = xmlNewNode(NULL, "adultprey");
//		xmlAddChild(newnode, eatnode);
//
//		newnode = xmlNewNode(NULL, "adult");
//		xmlAddChild(groupnode, newnode);
//		eatnode = xmlNewNode(NULL, "juvprey");
//		xmlAddChild(newnode, eatnode);
//		eatnode = xmlNewNode(NULL, "adultprey");
//		xmlAddChild(newnode, eatnode);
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
	//xmlNodePtr newnode;
	//char xpath[100];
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


		/* Set the adult and juv values*/
//		sprintf(xpath, "/AtlantisBiology/Movement/VerticalDistribution/%s/%s/juv", speciesStr, dayStr);
//		setNodeValue(doc, xpath, valueStr);
//		sprintf(xpath, "/AtlantisBiology/Movement/VerticalDistribution/%s/%s/adult", speciesStr, dayStr);
//		setNodeValue(doc, xpath, valueStr);

	} else {
		/* Find the parent node in the tree*/
		switch (juvIndex) {
		case -1:
			setAtlantisXMLNodeValue(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr, valueStr);
			//sprintf(xpath, "/AtlantisBiology/Movement/VerticalDistribution/%s/%s", speciesStr, dayStr);
			break;
		case 1:
			tempNode = getOrCreateAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr);
			setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", valueStr);
			//sprintf(xpath, "/AtlantisBiology/Movement/VerticalDistribution/%s/%s/juv", speciesStr, dayStr);
			break;
		case 2:
			tempNode = getOrCreateAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, speciesNode, dayStr);
			setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", valueStr);
			//sprintf(xpath, "/AtlantisBiology/Movement/VerticalDistribution/%s/%s/adult", speciesStr, dayStr);
			break;
		}
		/* Now find the node and set the value */
		//setNodeValue(doc, xpath, valueStr);
	}
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitVertDistributionXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
//	xmlNodePtr newnode;
	xmlNodePtr tempNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isVertebrate || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type
				== LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO) {

			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);

			tempNode = createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, groupNode, "day", "", "", "");

			//daynode = xmlNewNode(NULL, "day");
			//xmlAddChild(groupnode, daynode);
			/* If this is a vertebrate group add the adult and juv nodes*/
			if (FunctGroupArray[guild].isVertebrate) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", "", "", "");


//				newnode = xmlNewNode(NULL, "adult");
//				xmlAddChild(daynode, newnode);
//				newnode = xmlNewNode(NULL, "juv");
//				xmlAddChild(daynode, newnode);
			}

			tempNode = createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, groupNode, "night", "", "", "");
			//daynode = xmlNewNode(NULL, "night");
			//xmlAddChild(groupnode, daynode);
			/* If this is a vertebrate group add the adult and juv nodes*/
			if (FunctGroupArray[guild].isVertebrate) {
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "juv", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, "adult", "", "", "");


//				newnode = xmlNewNode(NULL, "adult");
//				xmlAddChild(daynode, newnode);
//				newnode = xmlNewNode(NULL, "juv");
//				xmlAddChild(daynode, newnode);
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitVertSeasonalDistXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode;
//	xmlNodePtr newnode;
	xmlNodePtr cohortNode;
	int guild;
	int cohort;
	int season;
	char str[100];

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");

//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);

			for (cohort = 0; cohort <= 1; cohort++) {
				cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, cohortStrings[cohort], "", "", "");

				//cohortnode = xmlNewNode(NULL, cohortStrings[cohort]);
				//xmlAddChild(groupnode, cohortnode);
				for (season = 1; season <= 4; season++) {
					sprintf(str, "season%d", season);
					createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, str, "", "", "");

//					sprintf(str, "season%d", season);
//					newnode = xmlNewNode(NULL, str);
//					xmlAddChild(cohortnode, newnode);
				}
			}
		} else if (guild == BMLguild_id || guild == ZLguild_id) {
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");


			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);

			cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");

			//cohortnode = xmlNewNode(NULL, cohortStrings[adult_id]);
			//xmlAddChild(groupnode, cohortnode);
			for (season = 1; season <= 4; season++) {
				sprintf(str, "season%d", season);
				createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, str, "", "",  "");
//				sprintf(str, "season%d", season);
//				newnode = xmlNewNode(NULL, str);
//				xmlAddChild(cohortnode, newnode);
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
	//char xpath[1000];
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

	/* Find the parent node in the tree*/
	//sprintf(xpath, "/AtlantisBiology/AttributeGroup[AttributeGroupName=Movement]/Attribute[AttributeName=SeasonalDistribution]/GroupAttribute[GroupName = %s]/AgeClassAttribute[AgeClassName=%s]/TemporalAttribute[AttributeName=season%d]", speciesStr, cohortStrings[cohort], index);
//	sprintf(xpath, "/AtlantisBiology/AttributeGroup[AttributeGroupName=Movement]/Attribute[AttributeName=SeasonalDistribution]");
//
//
//	printf("xpath = %s\n", xpath);
//
//	/* Now find the node and set the value */
//	setNodeValue(doc, xpath, valueStr);
//	quit("");
}
//
///**
// Want the XML for these parameter to be:
// <RecruitDistribution>
// <FPL>
// </FPL>
// </RecruitDistribution>
// */
//void VertRecruitDistXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr) {
//
//	SpeciesXMLFunction(bm, str, valueStr, parent);
//}
//
///**
// Want the XML for these parameter to be:
// <StockStructure>
// <FPL>
// </FPL>
// </StockStructure>
// */
//void StockStructureXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr) {
//
//	SpeciesXMLFunction(bm, doc, str, valueStr, "/AtlantisBiology/Stock_Structure/StockStructure/");
//}
//
///**
// Want the XML for these parameter to be:
// <VerticalStockStructure>
// <FPL>
// </FPL>
// </VerticalStockStructure>
// */
//void VertStockStructureXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr) {
//
//	SpeciesXMLFunction(bm, doc, str, valueStr, "/AtlantisBiology/Stock_Structure/VerticalStockStructure/");
//}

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

//			groupnode = xmlNewNode(NULL, FunctGroupArray[vertGuild].groupCode);
//			xmlAddChild(parent, groupnode);

			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

				if (FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO
						|| FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == SED_EP_FF
						|| FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {

					newNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
					//newnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
					//xmlAddChild(groupnode, newnode);
					//xmlNodeSetContent(newnode, "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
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

	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, tempStr);


	if (strcmp(strPtr, "BM") == 0) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BMS", valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BMD", valueStr);
		/* Find the parent node in the tree*/
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/AgeDietAvail/%s/BMS", tempStr);
		//setNodeValue(doc, xpath, valueStr);

		/* Find the parent node in the tree*/
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/AgeDietAvail/%s/BMD", tempStr, strPtr);
		//setNodeValue(doc, xpath, valueStr);

	} else if (strcmp(strPtr, "BF") == 0) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BFF", valueStr);
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode, "BFD", valueStr);
		/* Find the parent node in the tree*/
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/AgeDietAvail/%s/BFF", tempStr);
		//setNodeValue(doc, xpath, valueStr);

		/* Find the parent node in the tree*/
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/AgeDietAvail/%s/BFD", tempStr, strPtr);
		//setNodeValue(doc, xpath, valueStr);
	} else {
		/* Find the parent node in the tree*/
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, speciesNode,strPtr , valueStr);
		//sprintf(xpath, "/AtlantisBiology/Diet_Information/AgeDietAvail/%s/%s", tempStr, strPtr);

		/* Now find the node and set the value */
		//setNodeValue(doc, xpath, valueStr);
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
//void ClearanceRateXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	//SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Diet_Information/ClearanceRate/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//
//}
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
	//char xpath[100];
	char *strPtr;
	//char currentValueStr[200];
	int cohort = adult_id;
	//char newNodeValue[100];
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
	setAtlantisXMLNodeValueAppend(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr, append);

//	/* Check to see if this group already has a value */
//	sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateClearanceRate/%s", strPtr);
//	printf("xpath = %s\n", xpath);
//
//	//currentValueStr = c_alloc1d(200);
//
//	getNodeValue(doc, xpath, TRUE, currentValueStr);
//	/* If the current node value is null then we can just set the node value. If the
//	 * node value is not NULL then we need to either insert the new value in front if
//	 * this is a juv value or append it to the end. There should be a space added
//	 * between values.
//	 */
//	if (currentValueStr != NULL && strcmp(currentValueStr, "0") != 0) {
//		if (cohort == juv_id)
//			sprintf(newNodeValue, "%s %s", valueStr, currentValueStr);
//		else
//			sprintf(newNodeValue, "%s %s", currentValueStr, valueStr);
//
//		setNodeValue(doc, xpath, newNodeValue);
//	} else {
//		//* Now find the node and set the value */
//		setNodeValue(doc, xpath, valueStr);
//
//	}

	//c_free1d(currentValueStr);
}

/**
 Want the XML for these parameter to be:
 <VertebrateGrowthRate>
 <FPL>
 </FPL>
 </VertebrateGrowthRate>
 */
//void GrowthRateXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	//SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Diet_Information/Growth_Rates/VertebrateGrowthRate/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//
//}
//
///**
// Want the XML for these parameter to be:
// <InvertebrateGrowthRate>
// <FPL>
// </FPL>
// </InvertebrateGrowthRate>
//
// NOTE: This will only work if the adult values for CEP and PWN are before the j values.
// */
//void InvertebrateGrowthRateXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr) {
//
//	char speciesStr[50];
//	char xpath[100];
//	char *strPtr;
//	char currentValueStr[200];
//	int cohort = adult_id;
//	char newNodeValue[100];
//
//	printf("str  = %s\n", str);
//	strcpy(speciesStr, str);
//	strPtr = strchr(str, '_');
//	strPtr++;
//
//	if (strstr(strPtr, "_T15") != NULL)
//		strPtr[strlen(strPtr) - 4] = '\0';
//
//	printf("speciesStr  = %s\n", strPtr);
//
//	if (strstr(speciesStr, "j") != NULL) {
//		strPtr++;
//		cohort = juv_id;
//	}
//
//	setAtlantisXMLNodeAppend(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex], valueStr, append);
//
//	/* Check to see if this group already has a value */
//	sprintf(xpath, "/AtlantisBiology/Diet_Information/Growth_Rates/InvertebrateGrowthRate/%s", strPtr);
//	printf("xpath = %s\n", xpath);
//
//	/* If the current node value is null then we can just set the node value. If the
//	 * node value is not NULL then we need to either insert the new value in front if
//	 * this is a juv value or append it to the end. There should be a space added
//	 * between values.
//	 */
//	if (getNodeValue(doc, xpath, TRUE, currentValueStr) && strcmp(currentValueStr, "0") != 0) {
//		if (cohort == juv_id)
//			sprintf(newNodeValue, "%s %s", valueStr, currentValueStr);
//		else
//			sprintf(newNodeValue, "%s %s", currentValueStr, valueStr);
//
//		setNodeValue(doc, xpath, newNodeValue);
//	} else {
//		//* Now find the node and set the value */
//		setNodeValue(doc, xpath, valueStr);
//
//	}
//}

/**
 Want the XML for these parameter to be:
 <SpawningProportion>
 <FPL>
 </FPL>
 </SpawningProportion>
 */
//void SpawningProportionXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {
//
////	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Reproduction/SpawningProportion/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitImplicitMortalityRateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//xmlNodePtr groupnode;
	//xmlNodePtr mortNode;
	int guild;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0.0 0.0 0.0 0.0");

//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//			xmlNodeSetContent(groupnode, "0.0 0.0 0.0 0.0");

		}
	}
}


void ImplicitFishMortalityRateXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	//char xpath[100];
	int speciesIndex;

	speciesStr = str + 5;

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);

//	printf("speciesStr = %s\n", speciesStr);
//	sprintf(xpath, "/AtlantisBiology/Mortality/ImplicitFishMortalityRate/%s", speciesStr);

	//setNodeValue(doc, xpath, valueStr);
}

void ImplicitSeabirdMortalityRateXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	int speciesIndex;

	speciesStr = str + 5;
	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);


	//sprintf(xpath, "/AtlantisBiology/Mortality/ImplicitSeabirdMortalityRate/%s", speciesStr);

	//setNodeValue(doc, xpath, valueStr);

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

			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
			case AGE_STRUCTURED:
				for (cohort = 0; cohort < 2; cohort++) {
					cohortNode = createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, cohortStrings[cohort], "", "", "");

					//newnode = xmlNewNode(NULL, cohortStrings[cohort]);
					//xmlAddChild(groupnode, newnode);
					for (migrate = 0; migrate < K_max_num_mig; migrate++) {
						sprintf(migrateString, "Migrate%d", migrate + 1);
						createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cohortNode, migrateString, "", "", "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");

//						sprintf(migrateString, "Migrate%d", migrate + 1);
//						migratenode = xmlNewNode(NULL, migrateString);
//						xmlAddChild(newnode, migratenode);
//						xmlNodeSetContent(
//								migratenode,
//								"0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
					}
				}
				break;
			case BIOMASS:
				for (migrate = 0; migrate < K_max_num_mig; migrate++) {
					sprintf(migrateString, "Migrate%d", migrate + 1);
					createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupNode, migrateString, "", "", "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");


//					sprintf(migrateString, "Migrate%d", migrate + 1);
//					migratenode = xmlNewNode(NULL, migrateString);
//					xmlAddChild(groupnode, migratenode);
//					xmlNodeSetContent(
//							migratenode,
//							"0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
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
	//char xpath[100];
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

	if (FunctGroupArray[speciesIndex].groupType == BIOMASS) {
		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, paramNode, FunctGroupArray[speciesIndex].groupCode, valueStr);
		//sprintf(xpath, "/AtlantisBiology/Migration_Information/%s/%s", param, strPtr);
	} else {
		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, paramNode, FunctGroupArray[speciesIndex].groupCode);
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[adultIndex], valueStr);
		//sprintf(xpath, "/AtlantisBiology/Migration_Information/%s/%s/%s", param, strPtr, cohortStrings[adultIndex]);
	}

	/* Now find the node and set the value */
	//setNodeValue(doc, xpath, valueStr);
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

			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);
			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
			case AGE_STRUCTURED:
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");
//				for (cohort = 0; cohort <= adult_id; cohort++) {
//					newnode = xmlNewNode(NULL, cohortStrings[cohort]);
//					xmlAddChild(groupnode, newnode);
//				}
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
			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);
			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED:
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult", "", "", "");
				createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv", "", "", "");

//				for (cohort = 0; cohort <= adult_id; cohort++) {
//					newnode = xmlNewNode(NULL, cohortStrings[cohort]);
//					xmlAddChild(groupnode, newnode);
//				}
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
//	FPTYPE *values = 0;
	int index = 0;
	int adultIndex = -1; // default value.
//	char xpath[100];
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

		//sprintf(xpath, "/AtlantisBiology/Migration_Information/MigrateIOBox/%s/%s/Migrate%d", speciesStr, cohortStrings[adultIndex], index + 1);
	}else{
		setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, speciesNode, migrateString, valueStr);
		//sprintf(xpath, "/AtlantisBiology/Migration_Information/MigrateIOBox/%s/Migrate%d", speciesStr, index + 1);
	}
	/* Now find the node and set the value */
	//setNodeValue(doc, xpath, valueStr);
}

///**
// Want the XML for these parameter to be:
// <VerticalRecruitLocation>
// <FPL>
// </FPL>
// </VerticalRecruitLocation>
// */
//void VerticalRecruitLocationXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr) {
//
//	SpeciesXMLFunction(bm, doc, str, valueStr, "/AtlantisBiology/Recruitment/VerticalRecruitLocation/");
//}
//
///**
// Want the XML for these parameter to be:
// <KMIG_DEN>
// <FPL>
// </FPL>
// </KMIG_DEN>
// */
//void KMIGDENXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {
//
//	//SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Migration_Information/KMIG_DEN/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//}

/**
 Want the XML for these parameter to be:
 <KMIG_SN>
 <FPL>
 </FPL>
 </KMIG_SN>
 */
void KMIGSNXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {

	char tempStr[20];

	strcpy(tempStr, str);
	tempStr[strlen(tempStr) - 2] = '\0';
//	SpeciesLastXMLFunction(doc, tempStr, valueStr, "/AtlantisBiology/Migration_Information/KMIG_SN/");
	SpeciesLastXMLFunction(bm, parent, tempStr, valueStr);
}

/**
 Want the XML for these parameter to be:
 <KMIG_RN>
 <FPL>
 </FPL>
 </KMIG_RN>
 */
void KMIGRNXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {

	char tempStr[20];

	strcpy(tempStr, str);
	tempStr[strlen(tempStr) - 2] = '\0';
	printf("tempStr = %s\n", tempStr);
	//SpeciesLastXMLFunction(doc, tempStr, valueStr, "/AtlantisBiology/Migration_Information/KMIG_RN/");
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
			if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER || FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS){
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "0 0 0 0 0 0 0 0 0 0");
			}
				//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);
			//xmlNodeSetContent(groupnode, "0 0 0 0 0 0 0 0 0 0");
			break;
		case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
		case AGE_STRUCTURED:
			groupNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "adult",  "", "", "0 0 0 0 0 0 0 0 0 0");
			createAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, groupNode, "juv",  "", "", "0 0 0 0 0 0 0 0 0 0");

			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);

//			xmlAddChild(parent, groupnode);
//			cohortnode = xmlNewNode(NULL, "adult");
//			xmlNodeSetContent(cohortnode, "0 0 0 0 0 0 0 0 0 0");
//			xmlAddChild(groupnode, cohortnode);
//			cohortnode = xmlNewNode(NULL, "juv");
//			xmlAddChild(groupnode, cohortnode);
//			xmlNodeSetContent(cohortnode, "0 0 0 0 0 0 0 0 0 0");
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
	//char xpath[50];
	int speciesIndex;
	xmlNodePtr speciesNode;
	//char *currentPath = (char *)xmlGetNodePath(parent);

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
		//sprintf(xpath, "/AtlantisBiology/Habitat/habitat/%s", speciesStr);
	} else {
		speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);
		setAtlantisXMLNodeValue(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, cohortStrings[adultIndex], valueStr);
		//sprintf(xpath, "/AtlantisBiology/Habitat/habitat/%s/%s", speciesStr, cohortStrings[adultIndex]);
	}
	/* Now find the node and set the value */
	//setNodeValue(doc, xpath, valueStr);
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

			//groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
			//xmlAddChild(parent, groupnode);
			for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {

				sprintf(str, "cohort%d", cohort + 1);
				cohortNode = createAtlantisXMLNode(ATLANTIS_COHORT_ATTRIBUTE, groupNode, str, "", "", "");

				//cohortnode = xmlNewNode(NULL, str);
				//xmlAddChild(groupNode, cohortnode);
				for (stock = 0; stock < bm->K_num_stocks_per_sp; stock++) {
					sprintf(str, "stock%d", stock + 1);
					createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cohortNode, str, "", "", "");

//					stocknode = xmlNewNode(NULL, str);
//					xmlAddChild(cohortnode, stocknode);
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
//	char xpath[50];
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
	cohortNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, speciesNode, cohortString);

	sprintf(attributeName, "stock%d", stockIndex);
	setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, cohortNode, attributeName, valueStr);


	//sprintf(xpath, "/AtlantisBiology/Recruitment/popratioStock/%s/cohort%d/stock%d", speciesStr, cohortIndex, stockIndex);
	/* Now find the node and set the value */
	//setNodeValue(doc, xpath, valueStr);

}

void pStockXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	//char xpath[100];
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

//	sprintf(xpath, "/AtlantisBiology/Diet_Information/pStock/%s/%s", speciesStr, cohortStrings[juvIndex]);

	/* Now find the node and set the value */
	//setNodeValue(doc, xpath, valueStr);
}

//void KDENRXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {
//
//	//SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Recruitment/KDENR/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//}
//
//void recStockXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {
//
//	//SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Recruitment/recSTOCK/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//}
//
//void TimeAgeXMLFunction(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {
//
//	//SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/Recruitment/FLAG_TIME_AGE/");
//	SpeciesLastXMLFunction(bm, str, valueStr, parent);
//}

void parseFile(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr cur, char *tag, char *regEx, char *comment, char *units, void(*initFP)(
		MSEBoxModel *bm, xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr)) {

	int buflen = 500;
	char ch, buf[500], seps[] = " ,\t\n";
	char *varStr;
	char tempBuf[500];
	int found = FALSE;

	xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression(&regBuffer, regEx);

	printf("Searching for %s\n", tag);
	fseek(inputFP, 0L, 0);

	if (initFP != NULL) {
		newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cur, tag, comment, units, "");

//		addCommentNode(cur, comment, units);
//
//		/* Create the new node */
//		newnode = xmlNewNode(NULL, tag);
//		xmlAddChild(cur, newnode);

		initFP(bm, newnode);
	}else{
		newnode = cur;
	}

	while (fgets(buf, buflen, inputFP) != NULL) {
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
			fgets(buf, buflen, inputFP);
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

//		sprintf(xpath, "/AtlantisBiology/Functional_Group_Flags/flaglim/BFS");
//		/* Now find the node and set the value */
//		setNodeValue(doc, xpath, valueStr);
//		sprintf(xpath, "/AtlantisBiology/Functional_Group_Flags/flaglim/BFD");
//		/* Now find the node and set the value */
//		setNodeValue(doc, xpath, valueStr);
//		sprintf(xpath, "/AtlantisBiology/Functional_Group_Flags/flaglim/BFF");
//		/* Now find the node and set the value */
//		setNodeValue(doc, xpath, valueStr);
	} else {
		speciesIndex = getFunctionalGroupIndex(bm, speciesStr);

		setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[BFSguild_id].groupCode, valueStr);
		//sprintf(xpath, "/AtlantisBiology/Functional_Group_Flags/flaglim/%s", speciesStr);
		/* Now find the node and set the value */
		//setNodeValue(doc, xpath, valueStr);
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
xmlNodePtr InitMaxLimitationSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent, char *tag, char *comment, char *units) {

	//xmlNodePtr groupnode;
	int guild;
	xmlNodePtr newnode;

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

//	newnode = addCommentNode(parent, comment, units);

//	newnode = xmlNewNode(NULL, tag);
//	xmlAddChild(rootnode, newnode);
	//	xmlSetProp(newnode, "comment", comment);
	//	xmlSetProp(newnode, "units", units);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			if (FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
					|| FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == SM_INF) {
				createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, newnode, FunctGroupArray[guild].groupCode, "0.0", "", "");

//				groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//				xmlAddChild(newnode, groupnode);
//				xmlNodeSetContent(groupnode, "0.0");
			}
		}
	}
	return newnode;
}

//void CreateInvertSpawnNodes(MSEBoxModel *bm, xmlNodePtr parent) {
//
//	xmlNodePtr groupnode;
//	int guild, cohort;
//
//	/* Create a node for each functional group*/
//	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
//			groupnode = xmlNewNode(NULL, FunctGroupArray[guild].groupCode);
//			xmlAddChild(parent, groupnode);
//		}
//	}
//}

void TimeSpawnFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *speciesStr;
	char tempStr[50];
	//char xpath[50];
	int speciesIndex;

	strcpy(tempStr, str);
	speciesStr = tempStr + strlen("Time_Spawn_");

	speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode,  valueStr);

//	sprintf(xpath, "/AtlantisBiology/Reproduction/FLAG_TIME_SPAWN/%s", speciesStr);
//
//	/* Now find the node and set the value */
//	setNodeValue(doc, xpath, valueStr);

}

void parseFileSingleLine(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, char *tag, char *regEx, char *comment, char *units,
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
	//	addCommentNode(cur, comment, units);

		/* Create the new node */
		newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");

//		newnode = xmlNewNode(NULL, tag);
//		xmlAddChild(cur, newnode);
		//	xmlSetProp(newnode, "comment", comment);
		//	xmlSetProp(newnode, "units", units);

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
}

/**
 */
void InvertebrateSNXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char speciesStr[50];
	//char xpath[100];
	char *strPtr;
	//char currentValueStr[200];
	int cohort = adult_id;
	//char newNodeValue[100];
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

	setAtlantisXMLNodeValueAppend(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr, append);


//	/* Check to see if this group already has a value */
//	sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateSN/%s", strPtr);
//
//	/* If the current node value is null then we can just set the node value. If the
//	 * node value is not NULL then we need to either insert the new value in front if
//	 * this is a juv value or append it to the end. There should be a space added
//	 * between values.
//	 */
//	if (getNodeValue(doc, xpath, TRUE, currentValueStr) && strcmp(currentValueStr, "0") != 0) {
//		if (cohort == juv_id)
//			sprintf(newNodeValue, "%s %s", valueStr, currentValueStr);
//		else
//			sprintf(newNodeValue, "%s %s", currentValueStr, valueStr);
//
//		setNodeValue(doc, xpath, newNodeValue);
//	} else {
//		//* Now find the node and set the value */
//		setNodeValue(doc, xpath, valueStr);
//
//	}
}
void createSetupXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	//xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Setup", "Those determining set-up and recording", "", "");

	createNode(fp, groupingNode, "ecotest", "Debugging option. This flag indicates the messages printed to the log file.", "");
	createNode(fp, groupingNode, "availflag", "Switch to filter flows based on active groups", "");
	createNode(fp, groupingNode, "flagrandom", "Flag indicating whether add random wobble in aging/spawning dates (0=no, 1=yes)", "");
	createNode(fp, groupingNode, "readin_popratio", "Switch to indicate whether loading pre-existing age distributions or not.", "");
	createNode(fp, groupingNode, "flagresp",
			"Switch to turn fish resperation on. If fish respiration is off then the fish model is essentially/very similar to a Deriso-Schnute", "");
	createNode(fp, groupingNode, "flagavgmig", "Switch to turn averaging of migrate sizes on/off.", "");
	createNode(fp, groupingNode, "flagkdrop", "Switch to turn cubic bacterial growth on/off: off=0, on=1", "");
	createNode(fp, groupingNode, "flagbactstim", "Switch to turn stimulation of bacterial growth on/off", "");

}

void createPhysicalLimXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
//	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Physical_Limitation",
			"Those determining which temperature, light, oxygen and nutrient limitation formulations are used ", "", "");

	createNode(fp, groupingNode, "flagtrackpops", "Flag to indicate whether yearly stock value required", "");
	createNode(fp, groupingNode, "flagseason", "Flag to indicate seasonal change.", "");
	createNode(
			fp,
			groupingNode,
			"flaglight",
			"Light adaptation so that production is not so tightly bound to irradiance and captures algae's ability to adapt to a wide range of light conditions. Light adaptation: 1 = on, 0 = off",
			"");
	createNode(fp, groupingNode, "flaglightopt", "The option to use when calculating the light intensity on the surface of each cell", "");

	createNode(fp, groupingNode, "flagmodeltemp", "The temperature model used.", "");
	createNode(fp, groupingNode, "flagq10", "Switch to turn on Q10 corrections in the model", "");
	createNode(fp, groupingNode, "O2case", "Oxygen limitation equation used", "");
	createNode(fp, groupingNode, "flagnut", "Switch to indicate there is nutrient lim by micronutrient", "");
	createNode(fp, groupingNode, "flagtempchange", "Flag to indicate that the mean temperature can change", "");
	createNode(fp, groupingNode, "flagmicro", "Nutrient lim by micronutrient: 0 = no, 1 = yes", "");

	createNode(fp, groupingNode, "flagsaltchange", "Flag to indicate that the mean salinity can change", "");
	createNode(fp, groupingNode, "flagstarve", "Flag to turn on starvation notices being printed to the log file", "");
	createNode(fp, groupingNode, "flagdegrade", "Flag to trun on degradation of coastal habitats, this will effect the growth of coastal groups", "");
	createNode(fp, groupingNode, "flagroc", "Density dependant drop off option.", "");
	createNode(fp, groupingNode, "flaghomog_sp", "Flag to indicate if body condition is homogenised across the entire area", "");
	createNode(fp, groupingNode, "flagagestruct", "Age structure option: 0 = homogeneous cohorts, 1 = track cohorts", "");
	createNode(fp, groupingNode, "flagsenesce", "Flag to indicate if oldest sub-part of final age group senesces", "");
	createNode(fp, groupingNode, "flagtsforcerecruit", "Flag to indicate forcing of recruitment of 1+ groups with environmental forcing", "");
}

void speciesXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Functional_Group_Flags", "", "", "");

	/* Create the species param nodes */
	createSpeciesParamXML(bm, fp, groupingNode, flag_id, "FLAG_FUNCTIONAL", "^flag(j[A-Z]{3}|[A-Z]{2,3})$", "Groups functioning",
			"Boolean: 0 = false, 1 = true");
	createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			flagdem_id,
			"FLAG_PREFERRED_LOCATION_TREND",
			"^flagdem",
			"Preferred location trend (whether to weight vertical distributions towards surface or bottom layers when in depths where there were less than complete set of depth layers)",
			"Boolean: 0 = false, 1 = true");
	createSpeciesParamXML(bm, fp, groupingNode, flagplankfish_id, "FLAG_PLANKTIVORE", "^flagplankfish",
			"Flag indicating whether or not the vertebrate is a planktivore", "Boolean: 0 = false, 1 = true");
	createSpeciesParamXML(bm, fp, groupingNode, isbird_id, "FLAG_ISBIRD", "^isbird",
			"Identifier indicating whether vertebrate group is parameterised as a bird (1 = yes, 0 = no)", "Boolean: 0 = false, 1 = true");
	createSpeciesParamXML(bm, fp, groupingNode, isshark_id, "FLAG_ISSHARK", "^isshark",
			"Identifier indicating whether vertebrate group is parameterised as a shark", "Boolean: 0 = false, 1 = true");
	createSpeciesParamXML(bm, fp, groupingNode, ismammal_id, "FLAG_ISMAMMAL", "^ismammal",
			"Identifier indicating whether vertebrate group is parameterised as a mammal", "Boolean: 0 = false, 1 = true");

	parseFileSingleLine(bm, fp, groupingNode, "flaglim", "^flag.*lim$", "Flag to turn on population limitation for biomass groups.",
			"Boolean 0 = false, 1 = true", InitInvertSpeciesZeroValuesXML, PopulationLimitationXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, flux_thresh_id, "FLUX_THRESHHOLD", "BBthresh$", "Threshold BB flux level where damping starts",
			"mg N m-2 s-1");
	createSpeciesParamXML(bm, fp, groupingNode, flux_damp_id, "FLUX_DAMP", "BBdamp$", "Damping coefficient for group fluxes", "");

	//  parseFileSingleLine(bm, fp, doc, groupingNode, "FluxThreshhold", "thresh$", "Threshold BB flux level where damping starts", "mg N m-2 s-1", InitInvertSpeciesZeroValuesXML, PopulationLimitationXMLFunction);
	// parseFileSingleLine(bm, fp, doc, groupingNode, "FluxDamp", "damp$", "Damping coefficient for group fluxes", "", InitInvertSpeciesZeroValuesXML, PopulationLimitationXMLFunction);


}
void createPhysicalChemicalXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr childGoupingNode, groupingNode;
//	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Physical_Chemical", "Physical and chemical parameters", "", "");
	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Bioturbation", "Bioturbation", "", "");

	createNode(fp, childGoupingNode, "Enviro_turb", "Background level of bioturbation (physcial mixing)", "");
	createNode(fp, childGoupingNode, "K_TUR", "Half saturation of bioturbation", "");
	createNode(fp, childGoupingNode, "K_TUR_DEP", "Bioturbation depth", "m");
	createNode(fp, childGoupingNode, "K_MAX_TUR", "Maximum contributions to bioturbation", "");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Bioirrigation", "Bioirrigation", "", "");
	createNode(fp, childGoupingNode, "K_IRR", "Half saturation of bioirrigation", "");
	createNode(fp, childGoupingNode, "K_MAX_IRR", "Maximum contributions to bioirrigation", "");
	createNode(fp, childGoupingNode, "K_MIN_IRR", "Minimum contributions to bioirrigation ", "");

	//TODO: Work out what to do about DR , DL and DC.
	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Detritus_Breakdown",
			"Detrital breakdown (DL and DR breakdown not used if bacteria groups are on)", "", "");

	createNode(fp, childGoupingNode, "r_DC_T15", "Rate of carrion breakdown to detritus at 15 deg C ", "d-1");
	createNode(fp, childGoupingNode, "r_DL_T15", "Rate of labile detrital breakdown at 15 deg C ", "d-1");
	createNode(fp, childGoupingNode, "r_DR_T15", "Rate of ref detrital breakdown at 15 deg C", "d-1");
	createNode(fp, childGoupingNode, "r_DON_T15", "Rate of DON breakdown at 15 deg C", "d-1");
	createNode(fp, childGoupingNode, "r_DSi_T15", "Rate of detrital Si breakdown at 15 deg C", "d-1");

	createNode(fp, childGoupingNode, "FDR_DC", "Fraction of carrion that breaks down to refractory detritus", "");
	createNode(fp, childGoupingNode, "FDR_DL", "Fraction of lab detrit that breaks down to refractory detritus", "");
	createNode(fp, childGoupingNode, "FDON_D", "Fraction of DON breakdown that becomes detritus", "");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Nitrification_And_Denitrification", "Nitrification and denitrification", "", "");

	createNode(fp, childGoupingNode, "R_0_T15", "Minimum rate of sediment respiration that supports nitrification", "");
	createNode(fp, childGoupingNode, "R_D_T15", "Peak of nitrification-denitrification curve ", "");
	createNode(fp, childGoupingNode, "Dmax", "Maximum rate of denitrification", "");
	createNode(fp, childGoupingNode, "K_nit_T15", "Rate of nitrification by free bacteria", "");
	createNode(fp, childGoupingNode, "K_conc", "Half concentration level for nitrification by PFB", "mg N m-3");

	createNode(fp, groupingNode, "p_NH_anad", "Proportion of NH4 adsorped to NH4 dissolved", "");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Redfield", "Redfield parameters", "", "");

	createNode(fp, childGoupingNode, "X_ON", "Redfield ratio of O:N", "");
	createNode(fp, childGoupingNode, "X_CN", "Redfield ratio of C:N", "");
	createNode(fp, childGoupingNode, "X_CHLN", "Ratio of chla to N", "");
	createNode(fp, childGoupingNode, "X_SiN", "Redfield ratio of Si:N", "");
	createNode(fp, childGoupingNode, "X_FeN", "Redfield ratio of Fe:N", "");

	createNode(fp, groupingNode, "k_wetdry", "Ratio of Wet weight to AFDW", "");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Light_Penetration", "Light penetration through the water column", "", "");

	createNode(fp, childGoupingNode, "k_w_depth", "Bottom depth marking estuarine vs oceanic water (for light absorp)", "m");
	createNode(fp, childGoupingNode, "k_w_cdepth", "Bottom depth marking coastal from oceanic water (for light absorp)", "m");
	createNode(fp, childGoupingNode, "k_w_deep", "Coefficient of background light absorption due to oceanic water ", "");
	createNode(fp, childGoupingNode, "k_w_shallow", "Coefficient of background light absorption due to coastal water ", "");
	createNode(fp, childGoupingNode, "k_PN", "Particulate matter light absorbtion", "");
	createNode(fp, childGoupingNode, "k_DON", " Coefficient of light absorption due to DON", "");
	createNode(fp, childGoupingNode, "k_DL", "Coefficient of light absorption due to labile detritus", "");
	createNode(fp, childGoupingNode, "k_IS", " Basic coefficient of light absorption", "");
	createNode(fp, childGoupingNode, "KIOP_min", "Minimum level of light adaptation", "");
	createNode(fp, childGoupingNode, "KIOP_shift", "Minimum rate of shift under light adaptation", "");
	createNode(fp, childGoupingNode, "KI_avail", "Available light", "");
	createNode(fp, childGoupingNode, "K_addepth", "Depth down to which adaptation occurs", "");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Temperature_Effects", "Temperature effects", "", "");

	createNode(fp, childGoupingNode, "Q10", "Exponent in temperature effect on rate parameters", "");

	createNode(fp, childGoupingNode, "Tchange_max_num", "Number of changes in average base temperature", "");
	createNodeValueNextLine(fp, childGoupingNode, "Tchange_start",
			"Day changes in base temperature begins (must have same number of entries as given by Schange_num)", "");
	createNodeValueNextLine(fp, childGoupingNode, "Tchange_period",
			"Period of time changes in base temperature take (must have same number of entries as given by Schange_num)", "");
	createNodeValueNextLine(fp, childGoupingNode, "Tchange_mult",
			"Scale of change in base temperature (must have same number of entries as given by Schange_num)", "");
	createNodeValueNextLine(fp, childGoupingNode, "vertTchange_mult",
			"Differential scaling with depth (must be as many entries as number of water column layers * number of changes)", "");

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Salinity_Effects", "Salinity effects", "", "");
	createNode(fp, childGoupingNode, "Schange_max_num", "Number of changes in average base salinity", "");
	createNodeValueNextLine(fp, childGoupingNode, "Schange_start",
			"Day changes in base salinity begins (must have same number of entries as given by Schange_num)", "");
	createNodeValueNextLine(fp, childGoupingNode, "Schange_period",
			"Period of time changes in base salinity take (must have same number of entries as given by Schange_num)", "");
	createNodeValueNextLine(fp, childGoupingNode, "Schange_mult",
			"Scale of change in base salinity (must have same number of entries as given by Schange_num)", "");
	createNodeValueNextLine(fp, childGoupingNode, "vertSchange_mult",
			"Differential scaling with depth (must be as many entries as number of water column layers * number of changes)", "");

}

void createMovementXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Movement", "Group movement options", "", "");

	createNode(fp, groupingNode, "roc_wgt", "Wgt factor for density dependent fish move", "");
	createNode(fp, groupingNode, "k_roc_food", "Percent of body mass needed as food before disperse (ddepend move on)", "");
	parseFile(bm, fp, groupingNode, "VerticalDistribution", "^VERTday|^VERTnight", "Vertical Distribution", "", InitVertDistributionXML,
			VERTXMLFunction);
	parseFile(bm, fp, groupingNode, "SeasonalDistribution", "^F.*_S[1234]$|^F.*_S[1234]juv$", "Seasonal distribution", "",
			InitVertSeasonalDistXML, VertSeasonalDistXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, Speed_id, "FLAG_SPEED", "^Speed_", "Swimming speed", "m.hr-1");

	createSpeciesParamXML(bm, fp, groupingNode, max_move_temp_id, "FLAG_MAX_MOVE_TEMP", "_max_move_temp$", "Min tolerated temperatures", "deg C");
	createSpeciesParamXML(bm, fp, groupingNode, min_move_temp_id, "FLAG_MIN_MOVE_TEMP", "_min_move_temp$", "Maximum tolerated temperatures", "deg C");

	createNode(fp, groupingNode, "flagtempdepend", "0 = off, 1 = temperature preferences used", "Boolean: 0 = false, 1 = true");
	createSpeciesParamXML(bm, fp, groupingNode, ddepend_move_id, "FLAG_DEPEND_MOVE", "_ddepend_move$",
			"Vertebrate density dependent movement related flags. 0 = off, 1 = sedentary, 2 = on, 3 = sticky  4 = no explicit movement", "Lookup");

	parseFileSingleLine(bm, fp, groupingNode, "MIN_DEPTH", "mindepth$", "Minimum depth deep benthic groups found at.", "m", InitMinDepthXML,
			MinDepthXMLFunction);
	parseFileSingleLine(bm, fp, groupingNode, "MAX_DEPTH", "maxdepth$", "Maximum depth deep benthic groups found at.", "m", InitMaxDepthXML,
			MaxDepthXMLFunction);

}

void createMortalityXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr groupingNode) {
	xmlNodePtr childGoupingNode, newChildGoupingNode;
	xmlNodePtr newnode;

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Mortality", "Mortality Parameters", "", "");

	InitPrimaryProducerSpeciesZeroValuesXML(bm, childGoupingNode, "FLAG_LYSIS_RATE", "Mircoalgae groups lysis rate", "mg O2 m-3");
	createSpeciesParamXML(bm, fp, childGoupingNode, KLYS_id, "FLAG_LYSIS_RATE", "^KLYS_", "Mircoalgae groups lysis rate", "");

	//# Extra macrophyte mortality (based on physical environment)
	createSpeciesParamXML(bm, fp, childGoupingNode, mS_T15_id, "FLAG_mS_T15", "^mS_.*_T15$",
			"Extra macrophyte mortality (based on physical environment)", "d-1");
	//	createNode(fp, childGoupingNode, "mS_MA_T15", "Scour (bottom stress) macroalgae mortality", "d-1");
	//	createNode(fp, childGoupingNode, "mS_SG_T15", "Excessive DIN seagrass mortality", "d-1");

	//addCommentNode(childGoupingNode, "Linear mortality rate", "d-1");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_ML_T15", "Linear mortality rate", "d-1", "");
	//newnode = xmlNewNode(NULL, "FLAG_ML_T15");
	//xmlAddChild(childGoupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Linear mortality rate");
	InitBiomassSpeciesZeroValuesXML(bm, newnode);

	createSpeciesCohortParamXML(bm, fp, doc, childGoupingNode, mQ_T15_id, "FLAG_ML_T15", "^mL_|^jmL_", "Linear mortality rate", "d-1");
	//createSpeciesCohortParamXML(bm, fp,  doc, rootnode,jmL_T15_id,"FLAG_JML_T15","^jmL_","Linear mortality for adults for juveniles");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_MQ_T15", "Quadratic mortality rate", "d-1", "");
	//addCommentNode(childGoupingNode, "Quadratic mortality rate", "d-1");

	//newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_MQ_T15", "", "");
	//newnode = xmlNewNode(NULL, "FLAG_MQ_T15");
	//xmlAddChild(childGoupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Quadratic mortality rate");
	InitBiomassSpeciesZeroValuesXML(bm, newnode);
	createSpeciesCohortParamXML(bm, fp, doc, childGoupingNode, mL_T15_id, "FLAG_MQ_T15", "^mQ_|^jmQ_", "Quadratic mortality rate", "d-1");

	parseFile(bm, fp, childGoupingNode, "ImplicitSeabirdMortalityRate", "^mS_SB",
			"Static seabird induced mortality of each fish group, per quarter, d-1", "", InitImplicitMortalityRateXML,
			ImplicitSeabirdMortalityRateXMLFunction);
	parseFile(bm, fp, childGoupingNode, "ImplicitFishMortalityRate", "^mS_FD",
			"Static mammal induced mortality of each fish group, per quarter, d-1", "", InitImplicitMortalityRateXML,
			ImplicitFishMortalityRateXMLFunction);

	createNode(fp, childGoupingNode, "mStarve", "Starvation mortality of fish", "d-1");
	createNode(fp, childGoupingNode, "Kthreshm", "Threshold starvation level when mort starts ", "");

	/* Oxygen species parameters */
	newChildGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, childGoupingNode, "Oxygen_Mortality", "Oxygen Mortality Parameters", "", "");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_DEPTH_OXYGEN_MORTALITY",
			"Half oxygen mortality depth for groups - based on depth and oxygen horizon", "m");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, mD_id, "FLAG_DEPTH_OXYGEN_MORTALITY", "^mD_", "", "");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_OXYGEN_DEP_MORTALITY", "Oxygen dependent mortality for groups - based on ambient oxygen",
			"d-1");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, mO_id, "FLAG_OXYGEN_DEP_MORTALITY", "^mO_", "", "");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_LETHAL_OXYGEN", "Lethal oxygen level", "mg O2 m-3");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, KO2_id, "FLAG_LETHAL_OXYGEN", "^KO2_", "", "");

	newnode = InitOxygenXML(bm, newChildGoupingNode, "FLAG_LIMITING_OXYGEN", "Limiting oxygen level", "mg O2 m-3");
	createSpeciesParamXML(bm, fp, newChildGoupingNode, KO2LIM_id, "FLAG_LIMITING_OXYGEN", "^KO2LIM_", "", "");

	/* Init the FSBDR values to 0 for all verts */
	/* Create the new node */
	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGoupingNode, "FLAG_FSBDR", "Seabird sloppy feeding - Proportion of seabird catch of each group lost", "", "");

//	addCommentNode(childGoupingNode, "Seabird sloppy feeding - Proportion of seabird catch of each group lost", "");
	//newnode = xmlNewNode(NULL, "FLAG_FSBDR");
	//xmlAddChild(childGoupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Seabird sloppy feeding");
	InitVertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, childGoupingNode, FSBDR_id, "FLAG_FSBDR", "^FSBDR_", "Seabird sloppy feedin", "");

	//# Demersal fish sloppy feeding
	createNode(fp, childGoupingNode, "FFDDR", "Proportion of static demersal fish's planktivore prey that's lost", "");
}

void createToleranceXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	//xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Tolerance", "Tolerances and boundaries", "", "");

	createNode(fp, groupingNode, "RelTol", "Relative tolerance,Relative tolerance of the adaptive differentiation scheme", "mg N m-3");
	createNode(fp, groupingNode, "Flux_tol", "Mass balence tolerence,Tolerance of mass balance assumption per cell", "");
	createNode(fp, groupingNode, "min_pool", "Minimum pool size,Minimum pool size", "");
	createNode(fp, groupingNode, "min_dens", "Minimum density,Minimum density of top predators and fish", "");

}
void createFishRespirationXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	//xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Fish_Respiration", "Fish Respiration", "", "");

	createNode(fp, groupingNode, "KST_fish", "Factor respiration reduced by when fish are starved", "");
	createNode(fp, groupingNode, "KST_shark", "Factor respiration reduced by when sharks are starved", "");
	createNode(fp, groupingNode, "KST_bird", "Factor respiration reduced by when seabirds are starved", "");
	createNode(fp, groupingNode, "KST_mammal", "Factor respiration reduced by when mammals are starved", "");

	createNode(fp, groupingNode, "Ktmp_fish", "Factor relating temperature to respiration for fish", "");
	createNode(fp, groupingNode, "Ktmp_shark", "Factor relating temperature to respiration for sharks", "");
	createNode(fp, groupingNode, "Ktmp_bird", "Factor relating temperature to respiration for seabirds", "");
	createNode(fp, groupingNode, "Ktmp_mammal", "Factor relating temperature to respiration for mammals", "");
	createSpeciesParamXML(bm, fp, groupingNode, KA_id, "FLAG_KA", "^KA_",
			"Fish respiration - Scaling coefft in allometry of resp vs weight for groups", "");
	createSpeciesParamXML(bm, fp, groupingNode, KB_id, "FLAG_KB", "^KB_", "Fish respiration - Exponent in respiration vs weight for groups", "");
}

void createPrimaryProduceXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr groupingNode) {
	xmlNodePtr childGoupingNode;
	//xmlNodePtr newnode;

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Primary_Producer_Parameters", "Primary Producer Parameters", "", "");

	createNode(fp, childGoupingNode, "MB_wc", "Scalar for microphytoben. growth in wc (reduced as not on substrate)", "");
	createNode(fp, childGoupingNode, "eddy_scale", "Coefficient scaling eddy strength impact on phytoplankton growth", "");
	createSpeciesParamXML(bm, fp, childGoupingNode, KTUR_id, "FLAG_KTUR", "^KTUR_", "Bioturbation contribution by the group.", "");
	createSpeciesParamXML(bm, fp, childGoupingNode, KIRR_id, "FLAG_KIRR", "^KIRR_", "Bioirrigation contribution by the group", "");
	createSpeciesParamXML(bm, fp, childGoupingNode, KN_id, "FLAG_DIN_HALF_SAT", "^KN_", "Half-sat const for group growth on DIN", "");
	createSpeciesParamXML(bm, fp, childGoupingNode, KS_id, "FLAG_SI_HALF_SAT", "^KS_", "Half-sat const for group growth on Si", "");
	createSpeciesParamXML(bm, fp, childGoupingNode, KF_id, "FLAG_MICRONUTRIENT_HALF_SAT", "^KF_",
			"Half-sat const for group growth on Micro-nutrient ", "");
	createSpeciesParamXML(bm, fp, childGoupingNode, KI_T15_id, "FLAG_KI_T15", "^KI_.*_T15$", "Primary producer light requirements ", "W m-2");
}

void createBacteriaXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr groupingNode) {
	xmlNodePtr childGoupingNode;
	//xmlNodePtr newnode;

	childGoupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Bacteria", "Bacteria Parameters", "", "");
	createNode(fp, childGoupingNode, "XPB_DL", "Maximum ratio of PB to DL biomass", "");
	createNode(fp, childGoupingNode, "XBB_DL", "Maximum ratio of BB to DL biomass", "");
	createNode(fp, childGoupingNode, "XPB_DR", "Maximum ratio of PB to DR biomass", "");
	createNode(fp, childGoupingNode, "XBB_DR", "Maximum ratio of BB to DR biomass", "");
	createNode(fp, childGoupingNode, "k_PB", "Shape of PB growth eq'n, 1 = linear, 3 = drop before max, 5 = drop at max", "");
	createNode(fp, childGoupingNode, "k_BB", "Shape of BB growth eq'n, 1 = linear, 3 = drop before max, 5 = drop at max", "");

	createNode(fp, childGoupingNode, "BBthresh", "Threshold BB flux level where damping starts", "mg N m-2 s-1");
	createNode(fp, childGoupingNode, "BBdamp", "Damping coefficient for BB fluxes", "");

	createNode(fp, childGoupingNode, "Bmindepth", "Minimum depth deep benthic groups found at", "m");
	createNode(fp, childGoupingNode, "Bmaxdepth", "Maximum depth shallow benthic groups fount at", "m");
}

void createHabitatXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	xmlNodePtr childGoupingNode;


	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Habitat", "Habitat parameters", "", "");
	createNode(fp, groupingNode, "flaghabdepend", "general vertebrate demersal habitat dependency: 0 = no, 1 = yes", "Boolean: 0 = false, 1 = true");

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP,
					groupingNode,
					"Habitat_Degradation",
					"This represents effects on suitable bottom types used by macroalgae, seagrass and benthic filter feeders due to human activities (e.g. reef removal, dredging)", "", "");
	createNode(fp, childGoupingNode, "REEFchange_max_num", "Number of changes in area of available reef habitat per coastal cell", "");
	createNode(fp, childGoupingNode, "FLATchange_max_num", "Number of changes in area of available flat bottom per coastal cell", "");
	createNode(fp, childGoupingNode, "SOFTchange_max_num", "Number of changes in area of available soft bottom per coastal cell", "");

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP,
					groupingNode,
					"Habitat_Change_Start",
					"Arrays to indicate start of change in available habitat for each bed type. There must be as many entries in this array as there are number of changes in area for that bed type.", "", "");
	createNodeValueNextLine(fp, childGoupingNode, "REEFchange_start", "", "");
	createNodeValueNextLine(fp, childGoupingNode, "FLATchange_start", "",  "");
	createNodeValueNextLine(fp, childGoupingNode, "SOFTchange_start", "",  "");

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP,
					groupingNode,
					"Habitat_Change_Period",
					"Arrays to indicate period of change in available habitat for each bed type. Number of entries is equal to the number of changes in area for this bed type.", "", "");

	createNodeValueNextLine(fp, childGoupingNode, "REEFchange_period", "",  "");
	createNodeValueNextLine(fp, childGoupingNode, "FLATchange_period", "",  "");
	createNodeValueNextLine(fp, childGoupingNode, "SOFTchange_period", "",  "");

	childGoupingNode
			= createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP,
					groupingNode,
					"Habitat_Change_Mult",
					"Arrays to indicate proportional of change in available habitat for each bed type. Number of entries is equal to the number of changes in area for this bed type.", "", "");
	createNodeValueNextLine(fp, childGoupingNode, "REEFchange_mult", "",  "");
	createNodeValueNextLine(fp, childGoupingNode, "FLATchange_mult", "",  "");
	createNodeValueNextLine(fp, childGoupingNode, "SOFTchange_mult", "",  "");

	createNodeValueNextLine(fp, rootnode, "Box_degraded", "Array indicating cells effected by coastal degradation", "");

	createSpeciesParamXML(bm, fp, groupingNode, Kcov_juv_id, "FLAG_KCOV_JUV", "^Kcov_juv_",
			"Exponent of refuge relationship with biogenic habitat - juv value", "");
	createSpeciesParamXML(bm, fp, groupingNode, Bcov_juv_id, "FLAG_BCOV_JUV", "^Bcov_juv_",
			"Coefft of refuge relationship with biogenic habitat - juv value", "");
	createSpeciesParamXML(bm, fp, groupingNode, Kcov_ad_id, "FLAG_KCOV_AD", "^Kcov_ad_",
			"Exponent of refuge relationship with biogenic habitat - adult value", "");
	createSpeciesParamXML(bm, fp, groupingNode, Bcov_ad_id, "FLAG_BCOV_AD", "^Bcov_ad_",
			"Coefft of refuge relationship with biogenic habitat - adult value", "");

	createSpeciesParamXML(bm, fp, groupingNode, habitat_dependent_id, "FLAG_HABITATDEPENDENT", "_habdepend$",
			"This flag specifies whether the presence of any species is linked to presence of a geologic or biogenic habitat type",
			"Boolean: 0 = false, 1 = true");

	parseFile(
			bm,
			fp,
			groupingNode,
			"Group_Habitat_Preference",
			"habitat",
			"Vectors indicating which habitats each group prefers. 1=group lives on the habitat, 0=not present. The list of habitats are BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon",
			"", InitHabitatXML, HabitatXMLFunction);

}

void createSpatialThresholdXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Spatial_Threshold", "Threshold spatial factors for filter feeders if using ERSEM formulation", "", "");

	newnode = InitMaxLimitationSpeciesXML(bm, groupingNode, "FLAG_MAX", "Maximum Biomass", "mg.N.m-2");
	createSpeciesParamXML(bm, fp, groupingNode, max_id, "FLAG_MAX", "[A-Z]{2,3}max$", "", "");
	createSpeciesParamXML(bm, fp, groupingNode, sat_id, "FLAG_SAT", "_sat$", "Interference to uptake due to shading", "mg.N.m-2");
	createSpeciesParamXML(bm, fp, groupingNode, thresh_id, "FLAG_THRESH", "[A-Z]{3}thresh$", "", "mg.N.m-2");
	createSpeciesParamXML(bm, fp, groupingNode, low_id, "FLAG_LOW", "_low$", "Little space limitation (pop too small_num)", "mg.N.m-2");

}

void createMigrationXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	//xmlNodePtr newnode;


	/* migration information */
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Migration_Information", "The migration information", "", "");

	createSpeciesCohortParamXML(
			bm,
			fp,
			doc,
			groupingNode,
			num_migrate_id,
			"FLAG_MIGRATE",
			"Migrate$",
			"Flags for invertebrate migration out of model domain (enter juveniles and adults separately for CEP and PWN - as may be separate groups, rather than age groups), 0=always remain within the model domain, 1+=migrate in/out of the model",
			"");

	parseFile(
			bm,
			fp,
			groupingNode,
			"MigrateIOBox",
			"^MigIOBox_",
			"Proportion from each box in the model that exit when group migrates out of the model domain (default value will be 0.0 except for the few cells along the boundary where the group can flow out of the model. Juv stands for juveniles and ad for adults (treated seperately in the model so separate entries for them are given here)",
			"", InitMigrateIOBoxXML, MigrateIOBoxXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateReturn", "_Migrate_Return$", "Day of year the functional group returns to the model domain", "day",
			InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigratePeriod", "_Migrate_Period$", "Period of time migrating group exits/enters over", "days",
			InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateTime", "_Migrate_Time$", "Day of year the functional group leaves to the model domain", "day",
			InitMigrateXML, MigrateReturnXMLFunction);

	createNode(fp, groupingNode, "k_migslow", "0 = all migrators leave at once, 1 = migrators leave gradually", "");

	parseFile(
			bm,
			fp,
			groupingNode,
			"MigrateStockReturn",
			"_ReturnStock$",
			"Migration return stock - set value to the integer number identifiying the stock the immigrating individuals enter. If set to 0 then the returning individuals will be spread uniformly across all stocks.",
			"", InitStockMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateProportionIncrease", "_FSMG$", "Proportional increases in size while outside model domain", "",
			InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, groupingNode, "MigrateSurvivorshipProportion", "_FSM$",
			"external/migration survivorship - proportion of migrating biomass that return to the model domain", "", InitMigrateXML,
			MigrateReturnXMLFunction);

	parseFile(bm, fp, groupingNode, "KMIG_DEN", "^KMIGa_[A-Z]{2,3}$",
			"Numbers of each group that begin outside the model domain and must migrate in during the first year", "", InitVertSpeciesZeroValuesXML,
			SpeciesLastXMLFunction);
	parseFile(bm, fp, groupingNode, "KMIG_SN", "^KMIGa_[A-Z]{2,3}sn$",
			"Reserve weights for each age group that begin outside the model domain and must migrate in during the first year", "", InitVertSpeciesZeroValuesXML,
			KMIGSNXMLFunction);
	parseFile(bm, fp, groupingNode, "KMIG_RN", "^KMIGa_[A-Z]{2,3}rn$",
			"Structural weights for each age group that begin outside the model domain and must migrate in during the first year", "", InitVertSpeciesZeroValuesXML,
			KMIGRNXMLFunction);

	createNodeValueNextLine(fp, groupingNode, "KMIGa_INVERT", "Invertebrate migration parameters - biomass beginning outside model domain", "");
}

void createVertBodyXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	//xmlNodePtr newnode;

	/* migration information */
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Vert_Body", "Vertebrate body form and aging detail", "", "");

	createNode(fp, groupingNode, "X_RS", "Ratio reserve to structure tissue in well fed vertebrates", "");
	createNode(fp, groupingNode, "Kthresh1", "Threshhold rel. reserve when handling time is reduced", "");
	createNode(fp, groupingNode, "Kthresh2", "Threshhold rel. reserve when costs reduce + handling time inc", "");
	createNode(fp, groupingNode, "KHTD", "Factor handling time reduced by for thresh2<relres<thesh1", "");
	createNode(fp, groupingNode, "KHTI", "Factor handling time increased by for relres<thresh2", "");
}

void createDietXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, childGroupingNode;
	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Diet_Information", "The group diet information", "", "");

	// Predator species parameters
	newnode = InitPredatorXML(bm, groupingNode, "FLAG_PREDCASE", "Predation formulation switches", "");
	createSpeciesParamXML(bm, fp, groupingNode, predcase_id, "FLAG_PREDCASE", "^predcase", "Predation formulation switches", "");

	createSpeciesParamXML(bm, fp, groupingNode, catcheater_id, "FLAG_CATCHEATE", "_catcheater$",
			"Flags indicating whether large mammals steal from fisheries catches", "");

	newnode = InitInvertConsumerXML(bm, groupingNode, "FLAG_ACTIVE",
			"Period of activity for consumer groups. Active: 2 = no preference, 1 = day, 0 = night ", "", 2);
	createSpeciesParamXML(bm, fp, groupingNode, flagactive_id, "FLAG_ACTIVE", "day$", "", "");
	//quit("");

	InitSedimentFoodAvailXML(bm, groupingNode, "DetritusSedimentFoodAvail", "", "");
	parseFile(bm, fp, groupingNode, "VertebrateFoodAvail", "^pPREY[12]", "Vertebrate food availability", "", InitspVertEatXML,
			spVERTEatXMLFunction);
	parseFile(bm, fp, groupingNode, "InvertebrateFoodAvail", "^pPREY[A-Z]", "Invertebrate food availability", "", InitspInvertEatXML,
			spInvertEatXMLFunction);

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "FLAG_AGE_STRUCTURED_PREY",  "Flag to indicate that the group uses age structured prey.", "", "");

	//xmlSetProp(newnode, "comment", "Flag to indicate that the group uses age structured prey.");
	InitVertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, groupingNode, age_structured_prey_id, "FLAG_AGE_STRUCTURED_PREY", "^age_structured_prey_",
			"Flag to indicate that the group uses age structured prey.", "Boolean: 0 = false, 1 = true");

	parseFile(bm, fp, groupingNode, "AgeDietAvail", "^p_(ZG|ZL|ZM|BC|BD|BF|BG|BM).*[^a-z]$", "Age Diet Avail", "", InitDietAvailXML,
			AgeDietXMLFunction);

	parseFile(bm, fp, groupingNode, "pStock", "^pSTOCK_", "Variable availability per stock", "", InitAdJuvVertSpeciesXML, pStockXMLFunction);

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Catch_Opportunity", "Availability of catch to opportunistic catch grazers (thieves)", "", "");

	createNodeValueNextLine(fp, childGroupingNode, "pFCPIN", "", "");
	createNodeValueNextLine(fp, childGroupingNode, "pFCWHT", "", "");
	createNodeValueNextLine(fp, childGroupingNode, "pFCWHS", "", "");

	createNode(fp, childGroupingNode, "p_linePIN", "Prop. of line catch exploitable by pinnipeds", "");
	createNode(fp, childGroupingNode, "p_netPIN", "Prop. of gillnet catch exploitable by pinnipeds", "");
	createNode(fp, childGroupingNode, "p_trawlPIN", "Prop. of trawl catch exploitable by pinniped", "");
	createNode(fp, childGroupingNode, "p_mtrawlPIN", "Prop. of midwater trawl catch exploitable by pinnipeds", "");
	createNode(fp, childGroupingNode, "p_lineWHT", "Prop. of line catch exploitable by toothed whaless", "");
	createNode(fp, childGroupingNode, "p_lineWHS", "Prop. of line catch exploitable by toothed whales", "");

	//Availability of bacteria being cleaned from ingested detritus
	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Bacteria_availability", "Availability of bacteria being cleaned from ingested detritus", "", "");

	createNode(fp, childGroupingNode, "p_BBfish", "Prop. of sed. bacteria taken when detrit eaten by verts.", "");
	createNode(fp, childGroupingNode, "p_BBben", "Prop. of sed. bacteria taken when detrit eaten by benthos", "");
	createNode(fp, childGroupingNode, "p_PBwc", "Prop. of pelag. bacteria taken when detrit eaten in wc", "");
	createNode(fp, childGroupingNode, "p_PBben", "Prop. of pelag. bact. taken when detrit eaten by benthos", "");

	createSpeciesParamXML(bm, fp, groupingNode, KDEP_id, "FLAG_KDEP", "^KDEP_([A-Z]{2,3})$", "Sediment penetration depth", "m");

	createSpeciesParamXML(bm, fp, groupingNode, KUP_id, "FLAG_KLP", "^KLP_([A-Z]{2,3})$",
			"Gape size for vertebrates, to determine available prey fish groups - Upper limit", "");
	createSpeciesParamXML(bm, fp, groupingNode, KLP_id, "FLAG_KUP", "^KUP_([A-Z]{2,3})$",
			"Gape size for vertebrates, to determine available prey fish groups - lower limit", "");

	parseFileSingleLine(bm, fp, groupingNode, "InvertebrateSN", "_sn$",
			"Size of fish eating invertebrates (needed here as required in ecology and assessment libraries", "", InitInvertSpeciesZeroValuesXML,
			InvertebrateSNXMLFunction);

	//
	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Detritus_Handover", "Detritus handother deep demersal parameters", "", "");

	createNode(fp, childGroupingNode, "k_trans", "Damping coefficient on rate of detritus transferral by benthic filter feeders", "");
	createNode(fp, childGroupingNode, "k_refDL", "Reference labile detrit. level in water column (if higher availability to omnivores reduced)", "");
	createNode(fp, childGroupingNode, "k_refDR", "Reference refract. detrit. level in water column (if higher availability to omnivores reduced)", "");
	createNode(fp, childGroupingNode, "k_refsDL", "Reference labile detrit. level in sediments (if higher availability to omnivores reduced)", "");

	/*# Clearance rate of each vertebrate group, per age class                mg3(mg N)-1 d-1*/
	createNode(fp, groupingNode, "flagfishrates",
			"Switch to show whether vertebrate clearance and growth rates are absolute=0, or as proportion of body mass=1 ", "");

	parseFile(bm, fp, groupingNode, "ClearanceRate", "^C_[A-Z]{2,3}$", "Clearance Rate", "mg3(mg N)-1 d-1", InitVertSpeciesZeroValuesXML,
			SpeciesLastXMLFunction);
	parseFileSingleLine(bm, fp, groupingNode, "InvertebrateClearanceRate", "^C_.*_T15$", "Invertebrate Clearance Rate", "mg3(mg N)-1 d-1",
			InitInvertSpeciesXML, InvertebrateClearanceRateXMLFunction);

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Growth_Rates", "Consumer growth - this is used by Holling type feeding (predcase 0, 1, 2)", "", "");
	parseFile(bm, fp, childGroupingNode, "VertebrateGrowthRate", "^mum_[A-Z]{2,3}$",
			"Vertebrate Growth Rate. These are not corrected for temperature before use.", "mg N d-1", InitVertSpeciesZeroValuesXML, SpeciesLastXMLFunction);
	parseFileSingleLine(bm, fp, childGroupingNode, "InvertebrateGrowthRate", "^mum.*_T15$",
			"Invertebrate Growth Rate. These are corrected for temperature before use.", "mg N d-1", InitInvertSpeciesXML,
			InvertebrateClearanceRateXMLFunction);

	createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			KL_id,
			"FLAG_KL",
			"^KL_([A-Z]{2,3})$",
			"Seed bank/population refuge based on consumer intake if available food below this feeding slows/stops so can't eat out all food. This is used by min-max feeding (predcase 4)",
			"mg N m-3");
	createSpeciesParamXML(bm, fp, groupingNode, KU_id, "FLAG_KU", "^KU_([A-Z]{2,3})$",
			"Saturation levels for consumer food intake. This is used by min-max feeding (predcase 4)", "mg N m-3");

	/* These two are invert only paramaters */
	newnode = InitInvertPredatorXML(bm, groupingNode, "FLAG_SEARCH_VOLUME", "Search volume - used by size specific Holling type III (predcase 5)",
			"m3 d-1");
	createSpeciesParamXML(bm, fp, groupingNode, vl_id, "FLAG_SEARCH_VOLUME", "^vl_", "", "");

	createSpeciesParamXML(bm, fp, groupingNode, vla_T15_id, "FLAG_VLA_T15", "vla_[A-Z]{2,3}_T15$", "Coefficient of search volume", "");
	createSpeciesParamXML(bm, fp, groupingNode, vlb_id, "FLAG_VLB", "^vlb_", "Exponent for search volume relation", "");

	newnode = InitInvertPredatorXML(bm, groupingNode, "FLAG_HANDOVER_TIME",
			"Handother deep demersal time - used by size specific Holling type III (predcase 5)", "d");
	createSpeciesParamXML(bm, fp, groupingNode, ht_id, "FLAG_HANDOVER_TIME", "^ht_", "", "");

	createSpeciesParamXML(bm, fp, groupingNode, hta_id, "FLAG_HTA", "^hta_", "Coefficient of handling deep demersal time", "");
	createSpeciesParamXML(bm, fp, groupingNode, htb_id, "FLAG_HTB", "^htb_", "Exponent for handling time relation", "");

	createSpeciesParamXML(bm, fp, groupingNode, pR_id, "FLAG_PR", "^pR_", "Vertebrate preference for rebuilding reserves over structure", "");
	createSpeciesParamXML(bm, fp, groupingNode, li_a_id, "FLAG_LI_A", "^li_a_", "Coefficient of allometic length-weight relation", "");
	createSpeciesParamXML(bm, fp, groupingNode, li_b_id, "FLAG_LI_B", "^li_b_", "Exponent in allometic length-weight relation", "");

	//	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "CONSUMPTION", "Consumption Values");

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Assimilation_Efficiency", "Assimilation efficiency values", "", "");

	createSpeciesParamXML(bm, fp, childGroupingNode, E1_id, "FLAG_E", "^E_([A-Z]{2,3})$",
			"Assimilation efficiency of consumers on live food and carrion", "");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGroupingNode, "FLAG_EDL", "Assimilation efficiency of consumers on labile detritus", "", "");


	//addCommentNode(childGroupingNode, "Assimilation efficiency of consumers on labile detritus", "");

	//newnode = xmlNewNode(NULL, "FLAG_EDL");
	//xmlAddChild(childGroupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Assimilation efficiency of consumers on labile detritus");
	InitInvertSpeciesZeroValuesXML(bm, newnode);

	createSpeciesParamXML(bm, fp, childGroupingNode, E3_id, "FLAG_EDL", "^EDL_([A-Z]{2,3})$","", "");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, childGroupingNode, "FLAG_EDR", "Assimilation efficiency of consumers on refractory detritus", "", "");

	//addCommentNode(childGroupingNode, "Assimilation efficiency of consumers on refractory detritus", "");
	//newnode = xmlNewNode(NULL, "FLAG_EDR");
	//xmlAddChild(childGroupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Assimilation efficiency of consumers on refractory detritus");
	InitInvertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, childGroupingNode, E4_id, "FLAG_EDR", "^EDR_([A-Z]{2,3})$", "", "");

	createSpeciesParamXML(bm, fp, childGroupingNode, E2_id, "FLAG_EPLANT", "^EPlant_", "Assimilation efficiencies of consumers on plants", "");

	createSpeciesParamXML(bm, fp, childGroupingNode, flagq10eff_id, "FLAG_Q10EFF", "^flagq10eff",
			"Switch indicating whether or not efficiency of assimilation is temperature dependent", "Boolean: 0 = false, 1 = true");

}

void createRecruitmentXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	//xmlNodePtr newnode;
	int readinPopratioFlag;
	xmlNodePtr groupAttribute, attributeNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Recruitment", "Recruitment options", "", "");

	createNode(fp, groupingNode, "flagtrecruitdistrib", "0=humped recruit arrival distrib, 1=flat distrib of recruits", "");

	parseFile(
			bm,
			fp,
			groupingNode,
			"KDENR",
			"^KDENR_([FSRW]|PIN)",
			"Total number of new recruits for the year (used if recruit flag is set to 1)  or number produced per adult (used if recruit flag is set to 12)",
			"", InitAgeStructuredSpeciesXML, SpeciesLastXMLFunction);
	parseFileSingleLine(bm, fp, groupingNode, "KDENR", "^KDENR_(CEP|PWN)", "", NULL, NULL, SpeciesLastXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, PP_id, "FLAG_PP", "^PP_", "Primary production dependent recruitment", "");

	createSpeciesParamXML(bm, fp, groupingNode, Ralpha_id, "FLAG_RALPHA", "^Ralpha_", "Alpha in Ricker recruitment", "");
	createSpeciesParamXML(bm, fp, groupingNode, Rbeta_id, "FLAG_RBETA", "^Rbeta_", "Beta in Ricker recruitment", "");

	createSpeciesParamXML(bm, fp, groupingNode, BHalpha_id, "FLAG_BHALPHA", "^BHalpha_", "Alpha in Beverton-Holt recruitment", "");
	createSpeciesParamXML(bm, fp, groupingNode, BHbeta_id, "FLAG_BHBETA", "^BHbeta_", "Beta in Beverton-Holt recruitment", "");

	parseFile(
			bm,
			fp,
			groupingNode,
			"recSTOCK",
			"^recSTOCK_",
			"Stock specific recruitment scalars - to represent differential recruitment effectiveness for different stocks. Maybe contributing factor for regional differences in stock size, but required in calibration occassionally. If don't believe there is stock specific differences set array cell contents to 1.0",
			"", InitVertSpeciesZeroValuesXML, SpeciesLastXMLFunction);
	createSpeciesParamXML(bm, fp, groupingNode, recover_mult_id, "FLAG_RECOVER_MULT", "^recover_mult_",
			"Recruitment modifiers to 'encourage recovery' of stocks", "");

	createNode(fp, groupingNode, "recover_trigger", "Prop. of init. stock remaining that triggers 'encourage recovery'", "");
	createNode(fp, groupingNode, "recover_span", "Number of days from initial trigger until recover_mult used", "days");
	createNode(fp, groupingNode, "recover_subseq", "Number of years in a row where get increased recruitment", "days");

	createSpeciesParamXML(bm, fp, groupingNode, recover_start_id, "FLAG_RECOVERSTART", "^recover_start",
			"Starting time of perscribed recruitment 'recovery' of stocks", "day");

	//# Log-normal random recruitment
	createNode(fp, groupingNode, "lognorm_mu", "Centre for lognormal distribution of the number of recruits", "");
	createNode(fp, groupingNode, "lognorm_sigma", "Variation of lognormal distribution of the number of recruits", "");

	createSpeciesParamXML(bm, fp, groupingNode, log_mult_id, "FLAG_LOG_MULT", "_log_mult$", "Log-normal random recruitment", "");

	createSpeciesParamXML(bm, fp, groupingNode, KWSR_id, "FLAG_KWSR", "^KWSR_", "Structural weight of group recruits", "mg N m-3");
	createSpeciesParamXML(bm, fp, groupingNode, KWRR_id, "FLAG_KWRR", "^KWRR_", "Reserve weight of group recruits", "mg N m-3");

	createSpeciesParamXML(bm, fp, groupingNode, min_spawn_temp_id, "FLAG_MIN_SPAWN_TEMP", "_min_spawn_temp$", "Minimum spawning temperature", "deg C");
	createSpeciesParamXML(bm, fp, groupingNode, max_spawn_temp_id, "FLAG_MAX_SPAWN_TEMP", "_max_spawn_temp$", "Maximum spawning temperature", "deg C");

	createSpeciesParamXML(bm, fp, groupingNode, AgeClassSize_id, "FLAG_AGECLASSSIZE", "_AgeClassSize$",
			"Number of years represented in each age class", "years");

	parseFile(bm, fp, groupingNode, "FLAG_TIME_AGE", "^Time_Age_", "Day of year that the group ages.", "day",
			InitAGESTRUCTUREDBIOMASSSpeciesXML, SpeciesLastXMLFunction);

	createSpeciesParamXML(bm, fp, groupingNode, age_mat_id, "FLAG_AGE_MAT", "_age_mat$", "First mature age class", "");

	/* These are only read in if the readin_popratio flag is true */
	groupAttribute = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Setup");
	if(groupAttribute == NULL)
		quit("Node steup not found\n");
	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupAttribute, "readin_popratio");
	readinPopratioFlag = getAtlantisNodeValueInt(ATLANTIS_ATTRIBUTE, attributeNode);

	printf("readinPopratioFlag = %d\n", readinPopratioFlag);
//quit("");
//	readinPopratioFlag = (int) readXMLValue(bm->ecotest, 1, doc, no_checking, "Setup/readin_popratio");
	if (readinPopratioFlag == TRUE)
		parseFile(bm, fp, groupingNode, "popratioStock", "popratioStock[1234]$",
				"Vectors of pre-existing age distirbutions (how numbers within age class are split up by years in that class)", "",
				InitPopRatioStockXML, PopRatioStockXMLFunction);

	parseFile(bm, fp, groupingNode, "VerticalRecruitLocation", "_recruit_vdistrib",
			"Recruit location vertical distibutions - uses appropriate VERTday or VERTnight entry from movement parameters above", "",
			InitVertSpeciesZeroValuesXML, SpeciesXMLFunction);
}

void createReproductionXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, parentNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Reproduction", "Reproduction variables", "", "");

	createSpeciesParamXML(
			bm,
			fp,
			groupingNode,
			flagmother_id,
			"FLAG_MOTHER",
			"^flagmother",
			"Flag indicating whether the vertebrate group provides parental care for young until maturity (0 = no, 1 = yes, -1 = semelparous so die after reproduction)",
			"");
	createSpeciesParamXML(bm, fp, groupingNode, flagrecruit_id, "FLAG_RECRUIT", "^flagrecruit",
			"Vertebrate reproduction related flags. The flagrecruit entries refer to the recruitment function used.", "");
	createSpeciesParamXML(bm, fp, groupingNode, flagrecpeak_id, "FLAG_RECPEAK", "^flagrecpeak", "Vertebrate reproduction strength flags", "");
	createSpeciesParamXML(bm, fp, groupingNode, flaglocalrecruit_id, "FLAG_LOCALRECRUIT", "^flaglocalrecruit", "Local recruitment", "");

	createSpeciesParamXML(bm, fp, groupingNode, flagbearlive_id, "FLAG_BEARLIVE", "^flagbearlive",
			"Flag indicating whether the vertebrate group bears live young", "");
	createSpeciesParamXML(bm, fp, groupingNode, feed_while_spawn_id, "FLAG_FEED_WHILE_SPAWN", "^feed_while_spawn",
			"Flag indicating whether feed during the spawning period", "");
	createSpeciesParamXML(bm, fp, groupingNode, flagtempsensitive_id, "FLAG_TEMPSENSITIVE", "^flagtempsensitive",
			"Temperature sensitivty of vertebrates and age structured biomass groups", "");

	parentNode = createSpeciesCohortParamXML(bm, fp, doc, groupingNode, Time_Spawn_id, "FLAG_TIME_SPAWN", "_Time_Spawn$",
			"Day of year the group spawns", "day");

	/* Add the age structured biomass values*/
	//CreateInvertSpawnNodes(bm, parentNode);
	InitAGESTRUCTUREDBIOMASSSpeciesXML(bm, parentNode);
	parseFile(bm, fp, parentNode, "FLAG_TIME_SPAWN", "^Time_Spawn_", "day", NULL, NULL, TimeSpawnFunction);

	createSpeciesParamXML(bm, fp, groupingNode, spawn_period_id, "FLAG_SPAWN_PERIOD", "_spawn_period$", "Period of spawning in days", "days");
	createSpeciesParamXML(bm, fp, groupingNode, Recruit_Time_id, "FLAG_RECRUIT_TIME", "_Recruit_Time$", "Length of larval period in days", "days");
	createSpeciesParamXML(bm, fp, groupingNode, Recruit_Period_id, "FLAG_RECRUIT_PERIOD", "^Recruit_Period", "Length of time recruits arrive over",
			"days");

	createSpeciesParamXML(bm, fp, groupingNode, KSPA_id, "FLAG_KSPA", "^KSPA_", "Constant in spawning formulation", "");
	createSpeciesParamXML(bm, fp, groupingNode, FSP_id, "FLAG_FSP", "^FSP_[A-Z]{2,3}$", "Fraction used in spawning formulation", "");

	parseFile(bm, fp, groupingNode, "SpawningProportion", "^FSPB_", "Proportion of the population (per age) spawning", "", InitVertSpeciesZeroValuesXML,
			SpeciesLastXMLFunction);

	parseFile(bm, fp, groupingNode, "RecruitDistribution", "_recruit_hdistrib$", "Recruit location spatial distibutions", "", InitVertSpeciesZeroValuesXML,
			SpeciesXMLFunction);

	//# Distribution of recruits within recruitment period
	createNode(fp, groupingNode, "rec_m", "", "");
	createNode(fp, groupingNode, "rec_sigma", "", "");
	createNode(fp, groupingNode, "recruitRange", "max relative cohort strength (multiplicative) for groups with strong year classes", "");
	createNode(fp, groupingNode, "recruitRangeFlat", "max relative cohort strength (multiplicative) for groups without strong year classes", "");

}
void createStockStructureXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Stock_Structure", "Stock Structure", "", "");
	parseFile(bm, fp, groupingNode, "StockStructure", "[A-Z]{2,3}_stock_struct$", "Stock Structure", "", InitVertSpeciesZeroValuesXML,
			SpeciesXMLFunction);
	parseFile(
			bm,
			fp,
			groupingNode,
			"VerticalStockStructure",
			"[A-Z]{2,3}_vert_stock_struct$",
			"Vertical Stock Structure First entry for each vector refers to water column layer closest to the sediment and then up through the watercolumn to surface most layer on the extreme right",
			"", InitVertSpeciesZeroValuesXML, SpeciesXMLFunction);

}
void createDetritusConversionXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;
	xmlNodePtr newnode;

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Detritus_Conversion", "Conversion to detritus", "", "");

	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "FLAG_FDG", "Fraction of non-assimilate lost to detritus  - Detrit contrib from unassim material ingested by group", "", "");


	//addCommentNode(groupingNode, "Fraction of non-assimilate lost to detritus  - Detrit contrib from unassim material ingested by group", "");

	//newnode = xmlNewNode(NULL, "FLAG_FDG");
	//xmlAddChild(groupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Fraction of non-assimilate lost to detritus  - Detrit contrib from unassim material ingested by group");
	InitInvertSpeciesZeroValuesXML(bm, newnode);

	createSpeciesParamXML(bm, fp, groupingNode, FDG_id, "FLAG_FDG", "^FDG_([A-Z]{2,3})$", "", "");


	newnode = InitPredatorXML(bm, groupingNode, "FLAG_FDGDL",
			"Fraction of non-assimilate from labile detrital food lost to detritus  - Detrit contrib from unassim lab detrit ingested by group", "");
	createSpeciesParamXML(bm, fp, groupingNode, FDGDL_id, "FLAG_FDGDL", "^FDGDL_", "", "");

	newnode = InitInvertPredatorXML(bm, groupingNode, "FLAG_FDGDR", "Fraction of non-assimilate from refractory detrital food lost to detritus ", "");
	createSpeciesParamXML(bm, fp, groupingNode, FDGDR_id, "FLAG_FDGDR", "^FDGDR_", "", "");

	//InitInvertSpeciesXML(bm, groupingNode, "FLAG_FDM", "Fraction of mortality products lost to detritus - Detrit contrib from mortality of group", "");
	newnode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "FLAG_FDM", "Fraction of mortality products lost to detritus - Detrit contrib from mortality of group", "", "");

	//addCommentNode(groupingNode, "Fraction of mortality products lost to detritus - Detrit contrib from mortality of group", "");

	//newnode = xmlNewNode(NULL, "FLAG_FDM");
	//xmlAddChild(groupingNode, newnode);
	//xmlSetProp(newnode, "comment", "Fraction of mortality products lost to detritus - Detrit contrib from mortality of group");
	InitInvertSpeciesZeroValuesXML(bm, newnode);
	createSpeciesParamXML(bm, fp, groupingNode, FDMort_id, "FLAG_FDM", "^FDM_([A-Z]{2,3}$)", "", "");

	//# Split up of losses to detritus between labile and refractory detritus
	createNode(fp, groupingNode, "FDL_fish", "Split between DL and DR for fish", "");
	createNode(fp, groupingNode, "FDL_benth", "Split between DL and DR for benthos", "");
	createNode(fp, groupingNode, "FDL_top", "Split between DL and DR for top predators", "");
	createNode(fp, groupingNode, "FDL_wc", "Split between DL and DR for pelagic invertebrates", "");

	//# Fraction of bacterial losses sent to detritus
	createNode(fp, groupingNode, "FPB_DR", "Detrit contrib from pelagic bacteria", "");
	createNode(fp, groupingNode, "FBB_DR", "Detrit contrib from sediment bacteria", "");

	//# Fraction of bacterial losses sent to DON
	createNode(fp, groupingNode, "FPB_DON", "DON contrib from pelagic bacteria", "");
	createNode(fp, groupingNode, "FBB_DON", "DON contrib from sediment bacteria", "");

	//# Fraction of infaunal NH involved in denitrification
	createNode(fp, groupingNode, "Fben_den", "Fraction of NH release from OB and BD used in nitrif etc calcs", "");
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

	doc = xmlNewDoc("1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisBiology", NULL);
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

	createNodeValueNextLine(fp, rootnode, "Box_degraded", "Array indicating cells effected by coastal degradation", "");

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

	createNode(fp, rootnode, "ref_chl", "Reference level of chla", "");

	createNodeValueNextLine(
			fp,
			rootnode,
			"regID",
			"Regional output information - when want overall Biom.txt file split by region too Biomass reporting regions - give the region each box will be counted in (so if two regions each box must be either in region 0 or 1 etc)",
			"");

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Invading_Species", "Parameters associated with invading species", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "invading_sp_model", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderIndex", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "minInvaderAge", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "maxInvaderAge", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderEntryBox", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderMinDepth", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderMaxDepth", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderStartDay", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderScalar", "", "", "");
	createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "InvaderSpeed", "", "", "");


	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();
	// quit("");

	return;
}
