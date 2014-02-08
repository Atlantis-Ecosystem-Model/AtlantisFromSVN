/**
 * 	\ingroup atManageLib
 *	\file atmanageParamIO.c
 *	\brief Functions to load the management parameters from the manage.xml input document.
 *	Created: 12-08-06-2009 Bec Gorton CSIRO 2009
 *
 *	28-10-2009 Bec Gorton
 *	Finished rewriting the management input file parsing code to read in values from the new XML input file.
 *
 *
 *	02-11-2009 Bec Gorton
 *	Fixed a bug in the PrescribedEffortDistribution code.
 *
 */

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <atManage.h>

xmlNodePtr getParentNode(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *nodeName, char *errorString) {

	char *parentNodeName = Util_Get_Node_Name(parent);
	xmlNodePtr attributeGroup;

	sprintf(errorString, "%s/%s", parentNodeName, nodeName);
	attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, nodeName);
	if (attributeGroup == NULL)
		quit("readGroupFisheryXMLData - %s attribute group not found.\n", errorString);

	return attributeGroup;
}

void readGroupFisheryXMLData(MSEBoxModel *bm, char *fileName, xmlNodePtr attributeGroup, int guild, double *array, ATLANTIS_CHECK_TYPES checkType,
		char *errorString, int length) {
	double *values = 0;
	int index;

	if (FunctGroupArray[guild].isFished == TRUE) {
		if (Util_XML_Read_Array_Double(ATLANTIS_GROUP_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, FunctGroupArray[guild].groupCode, &values,
				length) == FALSE) {
			quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, FunctGroupArray[guild].groupCode, fileName);
		}

		for (index = 0; index < length; index++)
			array[index] = values[index];
		free(values);

	}

}

/*
 * Tier Assessment
 */
void readTierAssessmentManagementXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, childGroupingNode, attributeGroup;
	char errorString[STRLEN];
	int guild;

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Tier_Assessment");
	if (groupingNode == NULL)
		quit("readTierAssessmentManagementXML: Tier_Assessment attribute group not found in input file %s.\n", fileName);

	bm->K_num_sexes = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "Num_Sexes");

	/* Now allocate the rest of the memory */
	Tier_Assessment_Setup(bm);

	bm->RBCestimation.UseSS = (int) (Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "UseSS"));

	childGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Seeds");
	if (childGroupingNode == NULL)
		quit("readTierAssessmentManagementXML: Seeds attribute group not found in input file %s.\n", fileName);

	bm->RBCestimation.Iseedz = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "Iseedz");
	bm->RBCestimation.Iseedx = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "Iseedx");
	bm->RBCestimation.Iseedy = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "Iseedy");

	bm->RBCestimation.CPUEmult = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "CPUEmult");

	bm->RBCestimation.num_avg_year = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_avg_year");

	bm->RBCestimation.Tier1_cv = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tier1_cv");

	bm->RBCestimation.tier3RuleA = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tier3RuleA");
	bm->RBCestimation.tier3RuleB = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tier3RuleB");
	bm->RBCestimation.tier3RuleC = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tier3RuleC");
	bm->RBCestimation.tier3RuleD = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tier3RuleD");
	bm->RBCestimation.tier3RuleE = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tier3RuleE");

	bm->RBCestimation.Use_TAC_mult = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Use_TAC_mult");

	bm->RBCestimation.min_TACchange = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "RBC_TACchange_min");

	/* Should change these all to check on if we are doing tier assessment for group instead of if they are being fished.
	 * We are not going to do a tier assessment for all groups in the model.
	 */

	attributeGroup = getParentNode(bm, fileName, groupingNode, "DiscardCV", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].DiscCV, no_checking, errorString,
				bm->K_num_fisheries);
	}

	childGroupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "CPUE");
	if (childGroupingNode == NULL)
		quit("readTierAssessmentManagementXML: CPUE attribute group not found in input file %s.\n", fileName);

	attributeGroup = getParentNode(bm, fileName, childGroupingNode, "CPUECV", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].CPUEcv, no_checking, errorString,
				bm->K_num_fisheries);
	}
	attributeGroup = getParentNode(bm, fileName, childGroupingNode, "CPUEqmu", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].CPUEqmu, no_checking, errorString,
				bm->K_num_fisheries);
	}
	attributeGroup = getParentNode(bm, fileName, childGroupingNode, "CPUEpow", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].CPUEpow, no_checking, errorString,
				bm->K_num_fisheries);
	}

	attributeGroup = getParentNode(bm, fileName, childGroupingNode, "CPUEvar", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].CPUEvar, no_checking, errorString,
				bm->K_num_fisheries);
	}
	attributeGroup = getParentNode(bm, fileName, childGroupingNode, "CPUEcorr", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].CPUEcorr, no_checking, errorString,
				bm->K_num_fisheries);
	}

	attributeGroup = getParentNode(bm, fileName, attributeGroup, "Aging_Error", errorString);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		readGroupFisheryXMLData(bm, fileName, attributeGroup, guild, bm->RBCestimation.RBCspeciesArray[guild].Ageing_error, no_checking, errorString,
				bm->RBCestimation.RBCspeciesParam[guild][AccumAge_id]);
	}

}
