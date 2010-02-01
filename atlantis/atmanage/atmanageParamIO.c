/**
 *	\file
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
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>
//#include <atmanagesetup.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

/* These functions are defined in the harvest input files */
void readFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readFisheryParamXMLFloat(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, FPTYPE **targetArray, int size);
void readFisheryParamXMLInt(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, int **targetArray, int size);

void readFishedGroupParamXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int check_type, double **targetArray);

void readImpactedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readFishedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID) ;


void readChangeXML(MSEBoxModel *bm, xmlNodePtr attributeGroup, char *paramName, int paramID, FPTYPE ***array);
/**
 *	\brief Create the XML structure to hold the seasonal effort distribution for each fishery.
 */
void ReadPrescribedEffortDistributionXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int fisheryIndex, b, season;
	xmlNodePtr attributeNode, fisheryNode;
	char str[100];

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "PrescribedEffortDistribution");
	if (attributeNode == NULL)
		quit("Effort/PrescribedEffortDistribution attribute group not found.\n");

	if (verbose)
		printf("Reading PrescribedEffortDistribution values\n");

	/* Read in the data for each functional group.*/
	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		fisheryNode = getAtlantisXMLNode(ATLANTIS_FISHERY_ATTRIBUTE, attributeNode, FisheryArray[fisheryIndex].fisheryCode);
		if (fisheryNode == NULL)
			quit("Effort/PrescribedEffortDistribution/%s fishery attribute group not found.\n", FisheryArray[fisheryIndex].fisheryCode);

		if(verbose > 1)
			printf(" FisheryArray[fisheryIndex].fisheryCode = %s\n", FisheryArray[fisheryIndex].fisheryCode);
		for (season = 1; season <= 4; season++) {
			sprintf(str, "season%d",season);
			readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, fisheryNode, proportion_check, str, &values,  bm->nbox);

			for (b = 0; b < bm->nbox; b++){
				bm->Effort_hdistrib[b][fisheryIndex][season - 1] = values[b];
				//fprintf(bm->logFile, "bm->Effort_hdistrib[%d][%d][%d] = %e\n", b, fisheryIndex, season, bm->Effort_hdistrib[b][fisheryIndex][season]);
			}

			free(values);
		}
	}
}

/**
 * Read integer data into the given array.
 *
 */
void readEffortPenaltyXMLData(MSEBoxModel *bm, xmlNodePtr parent) {
	FPTYPE *values = 0;
	int fisheryIndex, b;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "EffortPenalty");
	if (attributeNode == NULL)
		quit("Effort/EffortPenalty attribute group not found.\n");

	if (verbose)
		printf("Reading EffortPenalty values\n");

	/* Read in the data for each functional group.*/
	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE, attributeNode, no_checking, FisheryArray[fisheryIndex].fisheryCode, &values,  bm->nbox);

		for (b = 0; b < bm->nbox; b++){
			bm->EffortPenalty[b][fisheryIndex] = values[b];
		}

		free(values);
	}
}

/**
 * Read integer data into the given array.
 *
 */
void readPortXMLData(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int paramID) {
	FPTYPE *values = 0;
	int b;

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, parent, no_checking, paramName, &values, bm->K_num_ports);

	for (b = 0; b < bm->K_num_ports; b++) {
		bm->Port_info[b][paramID] = values[b];
	}
	free(values);

}


void readBiMonthlyXML(MSEBoxModel *bm, xmlNodePtr parent){
	int guild;
	xmlNodePtr attributeGroup, speciesNode;
	int region;
	FPTYPE *values = 0;
	int b;
	char str[STRLEN];

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "BiMonthlyTAC");
	if (attributeGroup == NULL)
		quit("readBiMonthlyXML - %s/BiMonthlyTAC attribute group not found.\n", parent->name);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isFished == TRUE) {

			speciesNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FunctGroupArray[guild].groupCode);
			if (speciesNode == NULL)
				quit("readBiMonthlyXML - BiMonthlyTAC/%s attribute group not found.\n", FunctGroupArray[guild].groupCode);

			printf("FunctGroupArray[guild].groupCode = %s\n", FunctGroupArray[guild].groupCode);
			for(region = 0; region < 2; region++){

				sprintf(str, "region%d", region + 1);

				readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, speciesNode, proportion_check,
						str,
						&values, 6);

				for (b = 0; b < 6; b++) {
					 bm->BiTAC_sp[b][region][guild][old_id] = values[b];
				}
				free(values);
			}
		}
	}
}



void readRegionalTACXML(MSEBoxModel *bm, xmlNodePtr parent){
	int guild, i;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "RegionalTAC");
	if (attributeGroup == NULL)
		quit("readRegionalTACXML - %s/RegionalTAC attribute group not found.\n", parent->name);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isFished == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, proportion_check,
					FunctGroupArray[guild].groupCode,
					&values, bm->K_num_reg);

			for ( i=0; i < bm->K_num_reg; i++ )
				bm->RegionalData[guild][i][reg_catch_id] = values[i];
			free(values);

		}
	}
}



void readBasketTACXML(MSEBoxModel *bm, xmlNodePtr parent){
	int guild, i;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;
	int counter = 0;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "BasketTAC");
	if (attributeGroup == NULL)
		quit("BasketTAC - %s/BasketTAC attribute group not found.\n", parent->name);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isFished == TRUE) {

			counter = ( int ) ( FunctGroupArray[guild].speciesParams[basket_size_id] );

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, integer_check,
					FunctGroupArray[guild].groupCode,
					&values, counter);

			for ( i=0; i < counter; i++ )
				bm->sp_basket[guild][i] = values[i];
			free(values);

		}
	}
}



/**
 *
 *
 *
 */
void readCompanionSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent){
	int guild, i, b;
	xmlNodePtr attributeGroup;
	FPTYPE *values = 0;

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "CompanionSpecies");
	if (attributeGroup == NULL)
		quit("readCompanionSpeciesXML - %s/CompanionSpecies attribute group not found.\n", parent->name);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isFished == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup,integer_check,
					FunctGroupArray[guild].groupCode,
					&values, max_co_sp);

			for ( i=0; i < max_co_sp; i++ ){
			        b = co_sp_id + i;
			        FunctGroupArray[guild].speciesParams[b] = values[i];
			    }
			free(values);
		}
	}
}

/**
 *
 *
 *
 */
void readEffortChangeXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int paramID){

	FPTYPE *values = 0;
	int fisheryIndex, b;
	xmlNodePtr attributeNode;
	int numChanges = 0;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeNode == NULL)
		quit("Effort/%s attribute group not found.\n", paramName);

	if (verbose)
		printf("Reading %s values\n", paramName);

	/* Read in the data for each functional group.*/
	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		numChanges = bm->FISHERYprms[fisheryIndex][EFF_num_changes_id];
		if(numChanges > 0){
			printf("fishery = %d, numChanges = %d\n", fisheryIndex, numChanges);
			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE,
					attributeNode, no_checking, FisheryArray[fisheryIndex].fisheryCode, &values,  numChanges);

			for (b = 0; b < numChanges; b++)
				bm->atManageModule->EFFORTchange[fisheryIndex][b][paramID] = values[b];

			free(values);
		}
	}
}

/**
 *
 *	Read in the endangeredMPA values.
 *	These are automatically stored in the bm->MPAEndangeredlist array.
 *
 */
void readCellMPAStatusXML(MSEBoxModel *bm, xmlNodePtr parent){

	FPTYPE *values = 0;
	int fisheryIndex, b;
	xmlNodePtr attributeNode;
	int flagF = 0, index = 0;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "CellMPAStatus");
	if (attributeNode == NULL)
		quit("Spatial_Management/CellMPAStatus attribute group not found.\n");

	if (verbose)
		printf("Reading CellMPAStatus values\n");

	/* Read in the data for each functional group.*/
	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		flagF = 0;
		for(index=0; index<bm->K_num_tot_sp; index++){
			if(FunctGroupArray[index].isImpacted == TRUE){
				flagF += (int)(bm->SP_FISHERYprms[index][fisheryIndex][flagF_id]);
			}
		}
		if(flagF > 0)
			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE,
							attributeNode, no_checking, FisheryArray[fisheryIndex].fisheryCode, &values,  bm->nbox);
		else
			readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE,
							attributeNode, proportion_check, FisheryArray[fisheryIndex].fisheryCode, &values,  bm->nbox);

		for (b = 0; b < bm->nbox; b++){
			/* Zoning for each box per fishery */
			bm->MPA[b][fisheryIndex] = values[b];
			if(values[b] > 1.0)
				warn("MPA value for %s in box %d > 1.0 (this is ok if *fishing the line*, but otherwise may want to reset <= 1.0)\n", getFisheryName(bm, fisheryIndex), b);
		}
		free(values);
	}
}
/**
 *
 *	Read in the endangeredMPA values.
 *	These are automatically stored in the bm->MPAEndangeredlist array.
 *
 */
void readMPAEndangeredXML(MSEBoxModel *bm, xmlNodePtr parent){

	FPTYPE *values = 0;
	int fisheryIndex, b, thisday;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "MPAEndangered");
	if (attributeNode == NULL)
		quit("Spatial_Management/MPAEndangered attribute group not found.\n");

	if (verbose)
		printf("Reading MPAEndangered values\n");

	/* Read in the data for each functional group.*/
	for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {

		readAtlantisXMLArrayChecked(ATLANTIS_FISHERY_ATTRIBUTE,
				attributeNode, no_checking, FisheryArray[fisheryIndex].fisheryCode, &values,  bm->nbox);

		for (b = 0; b < bm->nbox; b++)
			for(thisday = 0; thisday < 365; thisday++)
				bm->atManageModule->MPAendangeredlist[thisday][b][fisheryIndex] = values[b];

		free(values);

	}
}

/* Zoning for each box per fishery when	trip limit trigger to protect
		qoverfished groups is set off */
void readMPAOverFishedXML(MSEBoxModel *bm, xmlNodePtr parent){

	FPTYPE *values = 0;
	int speciesIndex, b;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "MPAOverFished");
	if (attributeNode == NULL)
		quit("Spatial_Management/MPAOverFished attribute group not found.\n");

	if (verbose)
		printf("Reading MPAOverFished values\n");

	/* Read in the data for each functional group.*/
	for (speciesIndex = 0; speciesIndex < bm->K_num_fisheries; speciesIndex++) {

		if(FunctGroupArray[speciesIndex].isImpacted == TRUE){
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE,
					attributeNode, proportion_check, FunctGroupArray[speciesIndex].groupCode, &values,  bm->nbox);

			for (b = 0; b < bm->nbox; b++)
				bm->atManageModule->MPAoverfishedlist[b][speciesIndex] = values[b];

			free(values);
		}

	}
}


/* Zoning for each box per fishery when	trip limit trigger to protect
		qoverfished groups is set off */
void readPopulationChangeXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int paramID){

	FPTYPE *values = 0;
	int counter, b;
	xmlNodePtr attributeNode;
	int index;
	char str[200];

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, paramName);
	if (attributeNode == NULL)
		quit("Population_Changes/%s attribute group not found.\n", paramName);

	if (verbose)
		printf("Reading %s values\n", paramName);

	/* Read in the data for each functional group.*/
	for(index = 0; index < bm->K_num_ports; index++){

		counter = (int)bm->Port_info[index][POP_num_changes_id];

		sprintf(str, "port%d", index + 1);
		readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE,
				attributeNode, no_checking, str, &values,  counter);

		for (b = 0; b < counter; b++)
			bm->POPchange[index][b][paramID] = values[b];

		free(values);

	}
}



void readManamentFlagTimeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	int i, do_fish_prm;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Management_Flags");
	if(attributeGroupNode == NULL)
		quit("readManamentFlagTimeXML: Management_Flags attribute group not found.\n");


	/* Flags and switches */
	/* Those determining set-up and recording */
	printf("Fisheries parameter file loading\n");
	printf("0                                 100\n");
	printf("***");
	fflush(stdout);

	//	/bm->dynanyway = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "dynanyway");


	/* General harvest related flags */
	bm->flagincidmort = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagincidmort"));
	bm->flaghighgrading = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaghighgrading"));
	bm->flagmarketdiscard = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagmarketdiscard"));

	/* General management related flags */
	bm->flagendangered = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagendangered"));
	bm->flagmpa = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagmpa"));
	bm->flaginfringe = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaginfringe"));
	bm->flagdisplace = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagdisplace"));

	bm->flagreinitpop = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagreinitpop"));
	bm->pseudo_assess = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "pseudo_assess"));

	/* Scenario painting switches */
	bm->flagbuffereffort = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagbuffereffort"));
	bm->flagchangeeffort = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangeeffort"));
	bm->flagchangediscard = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangediscrd"));
	bm->flagchangesel = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangesel"));
	bm->flagchangeF = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangeF"));
	bm->flagchangeq = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangeq"));
	bm->flagchangep = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangep"));
	bm->flagchangecap = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangecap"));
	bm->flagchangeswept = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangeswept"));
	bm->flagnewport = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagnewport"));
	bm->flagchangepop = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagchangepop"));

    /** Fisheries flags **/
	bm->DynDAS = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "dynDAS"));


	/* Set flagfinfish and check it matches the flagfish settings read in from the harvest input file. */
	bm->flagfinfish = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagfinfish"));

	do_fish_prm = 0;
	bm->flag_fisheries_on = 0;
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == TRUE) {
			if (FunctGroupArray[i].speciesParams[flagfish_id]) {
				do_fish_prm = 1;
				bm->flag_fisheries_on = 1;
			}
		}
	}

	if (do_fish_prm != bm->flagfinfish)
		quit("flagfinfish and flagfish mismatch. If fishing any vertebrates (flagfish set to 1 above) then set flagfinfish = 1 otherwise set = 0\n");

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if(FunctGroupArray[i].isVertebrate == FALSE){
			if (FunctGroupArray[i].speciesParams[flagfish_id]) {
				bm->flag_fisheries_on = 1;
			}
		}
	}

	/** Management flags **/
	bm->flagTACincludeDiscard = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagTACincludeDiscard"));
	bm->flagdyn_coupdate = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagdyn_coupdate"));
	bm->flagTradeTACvsMPA = (int) (readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagTradeTACvsMPA"));

	readFisheryParamXML(bm, attributeGroupNode, flagmanage_id);
	readFisheryParamXML(bm, attributeGroupNode, flagTACpartipcate_id);
	readFisheryParamXML(bm, attributeGroupNode, flagcap_id);
	readFisheryParamXML(bm, attributeGroupNode, flagcap_peak_id);
	readFisheryParamXML(bm, attributeGroupNode, flaguseall_id);
	readFisheryParamXML(bm, attributeGroupNode, flagseasonal_id);
	readFisheryParamXML(bm, attributeGroupNode, flagmpa_id);
}

void readManagementSenarioFlagsXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "ScenarioFlags");
	if(groupingNode == NULL)
		quit("readManagementSenarioFlagsXML: ScenarioFlags attribute group not found.\n");

	readFisheryParamXML(bm, groupingNode, flagchangeEFF_id);
	readFisheryParamXML(bm, groupingNode, flagchangeseason_id);
	readFisheryParamXML(bm, groupingNode, TACchange_id);
}

void readManagementMSYXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "MSYParameters");
	if(groupingNode == NULL)
		quit("readManagementMSYXML: MSYParameters attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, integer_check, "UseLever", &LeverUsei, bm->K_num_tot_sp );

	readFisheryParamXML(bm, groupingNode, use_min_lever_id);
}


void readManagementEffortXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Effort");
	if(groupingNode == NULL)
		quit("readManagementEffortXML: Effort attribute group not found.\n");

	readFisheryParamXMLFloat(bm, groupingNode, "PerscribedEffort", no_checking, bm->atManageModule->mEff, 4);

	readFisheryParamXML(bm, groupingNode, mEff_max_id);
	readFisheryParamXML(bm, groupingNode, mEff_a_id);
	readFisheryParamXML(bm, groupingNode, mEff_offset_id);
	readFisheryParamXML(bm, groupingNode, mEff_testfish_id);

	readFisheryParamXML(bm, groupingNode, mEff_thresh_id);
	readFisheryParamXML(bm, groupingNode, mEff_thresh_top_id);
	readFisheryParamXML(bm, groupingNode, mEff_shift_id);
	readFisheryParamXML(bm, groupingNode, mFCscale_id);
	readFisheryParamXML(bm, groupingNode, EffortLevel_id);

	ReadPrescribedEffortDistributionXML(bm, groupingNode);
	readFisheryParamXMLFloat(bm, groupingNode, "VerticalEffortDistribution", no_checking, bm->atManageModule->origEffort_vdistrib, bm->wcnz);

	/* Read in the new EffortPenalty values */
	readEffortPenaltyXMLData(bm, groupingNode);

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "CPUE_Thresholds");
	if(childGroupingNode == NULL)
		quit("readManagementEffortXML: EPUE_Thresholds attribute group not found.\n");

	readFisheryParamXML(bm, childGroupingNode, CPUE_effort_thresh_id);
	readFisheryParamXML(bm, childGroupingNode, CPUE_effort_scale_id);
	readFisheryParamXML(bm, childGroupingNode, cap_id);

	//TODO: Check why this is not loaded in the original code.
	bm->explore_thresh_effort = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode, no_checking, "explore_thresh_effort");

}


void readPortIndexXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Port_Information");
	if(groupingNode == NULL)
		quit("readPortIndexXML: Port_Information attribute group not found.\n");


	readFisheryParamXMLInt(bm, groupingNode, "FisheryPort", no_checking, bm->Port_Fishery, bm->K_num_ports);

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Location_And_Timing");

	readPortXMLData(bm, childGroupingNode, "ports_x", portx_id);
	readPortXMLData(bm, childGroupingNode, "ports_y", porty_id);
	readPortXMLData(bm, childGroupingNode, "ports_start", port_start_id);
	readPortXMLData(bm, childGroupingNode, "ports_pop", population_id);
	readPortXMLData(bm, childGroupingNode, "ports_markets", prime_market_id);

	k_proprecfish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "k_proprecfish" );
}



/* Create the TAC xml ndoes */
void readTACXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	int i;
	xmlNodePtr groupingNode, childGroupingNode;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "TAC_Parameters");
	if(groupingNode == NULL)
		quit("readTACXML: TAC_Parameters attribute group not found.\n");


	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Reference_Points");
	if(childGroupingNode == NULL)
		quit("readTACXML: Reference_Points attribute group not found.\n");


	 /** Management parameters **/
	/* General management reference points */
	bm->targ_refA = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "targ_refA" );
	bm->targ_refB = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "targ_refB" );
	bm->targ_refC = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "targ_refC" );
	bm->targ_refD = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "targ_refD" );
	bm->lim_ref = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "lim_ref" );
	bm->forage_refA = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "forage_refA" );
	bm->forage_refB = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "forage_refB" );
	bm->forage_refC = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "forage_refC" );
	bm->forage_refD = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "forage_refD" );
	bm->forage_lim_ref = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  proportion_check, "forage_lim_ref" );

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, childGroupingNode, binary_check, "whichref", &bm->atManageModule->whichrefi, bm->K_num_tot_sp);

	bm->TAC_multiyr = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "TAC_multiyr" );
	bm->critCPUE = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "critCPUE" );
	bm->TACbound = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "TACbound" );
	bm->prop_incTAC = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "prop_incTAC" );
	bm->prop_decTAC = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "prop_decTAC" );
	bm->RBCalpha = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "RBCalpha" );
	bm->TAC_crit_change = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, childGroupingNode,  no_checking, "TAC_crit_change" );

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, childGroupingNode, no_checking, "estBo", &bm->estBo, bm->K_num_tot_sp );
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, childGroupingNode, no_checking, "Fref", &FrefAi, bm->K_num_tot_sp );

	readSpeciesParamValues(bm, groupingNode, tier_id);

	readFishedGroupFisheryParamXML(bm, groupingNode, trip_lim_id);
	readFishedGroupFisheryParamXML(bm, groupingNode, TAC_id);

	readBiMonthlyXML(bm, groupingNode);

	readFisheryParamXML(bm, groupingNode, landallTAC_sp_id);
	readFisheryParamXML(bm, groupingNode, max_num_sp_id);

	readSpeciesParamValues(bm, groupingNode, regionalSP_id);
	bm->manage_reg = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode,  binary_check, "manage_reg" );

	readRegionalTACXML(bm, groupingNode);

	readSpeciesParamValues(bm, groupingNode, basketSP_id);
	readSpeciesParamValues(bm, groupingNode, basket_size_id);

	/* Find the max number of baskets - this can be used to allocate the bm->sp_basket array */
	bm->K_num_basket = 1;
	for ( i=0; i<bm->K_num_tot_sp; i++ ){
		if(FunctGroupArray[i].isImpacted == TRUE){
			if ( FunctGroupArray[i].speciesParams[basket_size_id] > bm->K_num_basket )
				bm->K_num_basket = ( int ) ( FunctGroupArray[i].speciesParams[basket_size_id] );
		}
	}

	bm->sp_basket = AllocInit2DArrayInt( bm->K_num_basket,bm->K_num_tot_sp, bm->K_num_tot_sp);

	readBasketTACXML(bm, groupingNode);

	max_co_sp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode,  integer_check, "max_co_sp" );

	//createNode(fp, groupingNode, "max_co_sp", "Maximum number of companions in a companion TAC", "", INTEGER, "2");

	readCompanionSpeciesXML(bm, groupingNode);


	readSpeciesParamValues(bm, groupingNode, coType_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, co_sp_catch_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, co_sp_catch2_id);
	readFishedGroupFisheryParamXML(bm, groupingNode, prop_spawn_close_id);

	readSpeciesParamValues(bm, groupingNode, sp_concern_id);

}


/* Create the Seasonal Fishery xml ndoes */
void readSeaonalFisheryXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	int i;
	xmlNodePtr groupingNode;
	FPTYPE *values = 0;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Seasonal_Fishery_Parameters");
	if(groupingNode == NULL)
		quit("readSeaonalFisheryXML: Seasonal_Fishery_Parameters attribute group not found.\n");


	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, integer_check, "RegSeason", (FPTYPE **)&values, bm->K_num_reg);
	for(i = 0; i < bm->K_num_reg; i++){
		bm->reg_season[i] = (int)values[i];
	}
	free(values);
	readFisheryParamXML(bm, groupingNode, seasonopen_id);
	readFisheryParamXML(bm, groupingNode, seasonclose_id);
}


/* Create the Seasonal Fishery xml ndoes */
void readRuleBasedFisheryManagementXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Rule_Based_Fishery_Management");
	if(groupingNode == NULL)
		quit("readRuleBasedFisheryManagementXML: Rule_Based_Fishery_Management attribute group not found.\n");

	readImpactedGroupFisheryParamXML(bm, groupingNode, FC_thresh_id);
	readImpactedGroupFisheryParamXML(bm, groupingNode, FC_high_thresh_id);

	bm->reinit_pop_day = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "reinit_pop_day" );
}


/* This should perhaps be in the HarvestManagement input file */
void readRestricturedXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Effort_Reduction");
	if(groupingNode == NULL)
		quit("readRestricturedXML: Effort_Reduction attribute group not found.\n");

	readFisheryParamXML(bm, groupingNode, FC_restrict_id);
	readFisheryParamXML(bm, groupingNode, FC_period_id);
	readFisheryParamXML(bm, groupingNode, FC_period2_id);

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Endangered_Restrictions");
	if(childGroupingNode == NULL)
		quit("readRestricturedXML: Endangered_Restrictions attribute group not found.\n");

	readFisheryParamXML(bm, childGroupingNode, FC_restrict_endangered_id);
	readFisheryParamXML(bm, childGroupingNode, FC_endanger_period_id);

}


/* Changes in effort */
void readEffortChangedXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	int Effort_max_num_changes, CAP_max_num_changes;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Effort_Changes");
	if(groupingNode == NULL)
		quit("readEffortChangedXML: Effort_Changes attribute group not found.\n");

	readFisheryParamXML(bm, groupingNode, EFF_num_changes_id);

    Effort_max_num_changes = 1;
    if ( bm->flagchangeeffort )
        Effort_max_num_changes = Manage_Get_Max_Fishery_Param ( bm, EFF_num_changes_id );

    bm->atManageModule->EFFORTchange = AllocInit3DArrayDouble ( 4, Effort_max_num_changes, bm->K_num_fisheries, 0.0 );

	readEffortChangeXML(bm, groupingNode, "StartChangeDay", start_id);
	readEffortChangeXML(bm, groupingNode, "StartChangePeriod", period_id);
	readEffortChangeXML(bm, groupingNode, "EffortChangeProportion", mult_id);
	readEffortChangeXML(bm, groupingNode, "EffortChangePulseFlag", pulse_id);

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Effort_CAP");
	if(childGroupingNode == NULL)
		quit("Effort_CAP: Effort_CAP attribute group not found.\n");

	readFisheryParamXML(bm, childGroupingNode, CAP_num_changes_id);

	/* Get the maximum number of CAP changes so we can allocate the array and load the values */
	CAP_max_num_changes = 1;
	if ( bm->flagchangecap )
		CAP_max_num_changes = Manage_Get_Max_Fishery_Param(bm, CAP_num_changes_id ) + 1;
	bm->atManageModule->CAPchange = AllocInit3DArrayDouble ( 4, CAP_max_num_changes, bm->K_num_fisheries, 0.0 );

	readChangeXML(bm, childGroupingNode, "CAPchange", CAP_num_changes_id, bm->atManageModule->CAPchange);

}


/**
 * changes in management over time
 *
 */

void readManagementChangeXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	int POP_changes, i;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Management_Changes");
	if(groupingNode == NULL)
		quit("readManagementChangeXML: Management_Changes attribute group not found.\n");

	childGroupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Population_Changes");
	if(childGroupingNode == NULL)
		quit("readManagementChangeXML: Population_Changes attribute group not found.\n");


	readPortXMLData(bm, childGroupingNode, "ports_popchange", popchange_id);
	readPortXMLData(bm, childGroupingNode, "ports_popnumchange", POP_num_changes_id);

	/* Get the max number of POP changes and then allocate the POP change array.*/
	//TODO: This might be a bug - should POP_changes be set to 0 intially?
	POP_changes = 1;
	for ( i=0; i<bm->K_num_ports; i++ ){
		POP_changes = (int)max ( (FPTYPE) POP_changes, bm->Port_info[i][POP_num_changes_id] );
	}

	if ( POP_changes > 0 )
		bm->flagchangepop = 0;

	POP_max_num_changes = 1;
	if ( bm->flagchangepop )
		POP_max_num_changes = POP_changes + 1;


	bm->POPchange = ( FPTYPE *** ) alloc3d ( 3, POP_max_num_changes, bm->K_num_ports );

	readPopulationChangeXML(bm, childGroupingNode, "PortPopulationChangeStart", start_id);
	readPopulationChangeXML(bm, childGroupingNode, "PortPopulationChangePeriod", period_id);
	readPopulationChangeXML(bm, childGroupingNode, "PortPopulationChangeMult", mult_id);
}

/**
 * Management performance indicators.
 *
 */

void readManagementPerformanceIndicatorsXML(MSEBoxModel *bm,  xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Management_Performance_Indicators");
	if(groupingNode == NULL)
		quit("readManagementPerformanceIndicatorsXML: Management_Performance_Indicators attribute group not found.\n");

	/* Performance Measure coefficients */
	bm->enforce_coefft = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode,  no_checking, "enforce_coefft" );
	bm->habcoefft = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode,  no_checking, "habcoefft" );
	bm->tepcoefft = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode,  no_checking, "tepcoefft" );
	bm->sharkcoefft = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode,  no_checking, "sharkcoefft" );



}


//void FisheriesgearConflictXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {
//
//	FisheriesNodeXML(bm, parent, str, valueStr,"gear_conflict_");
//}


/*
 * Fishing gear
 */
void readGearConflictXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Gear_Conflict");
	if(groupingNode == NULL)
		quit("readGearConflictXML: Gear_Conflict attribute group not found.\n");


	readFisheryParamXMLFloat(bm, groupingNode, "GearConflictBetweenFisheries", binary_check, bm->atManageModule->gear_conflict, bm->K_num_fisheries);
}


/*
 * Fishing Spatial Management
 */
void readSpatialManagementXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode;

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Spatial_Management");
	if(groupingNode == NULL)
		quit("readSpatialManagementXML: Spatial_Management attribute group not found.\n");

	readFisheryParamXML(bm, groupingNode, infringe_id);

	//createHarvestParamXML(bm, fp, groupingNode, infringe_id, "ProportionInfringement", "_infringe", "Infringement (as proportion of uncontrolled effort)", "", FLOAT, "0.0");

	readCellMPAStatusXML(bm, groupingNode);

	/* Zoning for each box per fishery when	trigger to protect
			   endangered groups is set off */

	readMPAEndangeredXML(bm, groupingNode);
	/* Zoning for each box per fishery when	trip limit trigger to protect
			qoverfished groups is set off */

	readMPAOverFishedXML(bm, groupingNode);

}

/**************************************************************************//**
 *	This routine reads all parameters of the management models
 *
 *  Input:  char *filename: The name of the management xml input file.
 *
 *****************************************************************************/
int readModelManageParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;
	inputDoc = xmlReadFile(filename, NULL, 0);


	printf ( "Management parameter file loading\n" );
	printf ( "0                                 100\n" );
	printf ( "***" );

	readManamentFlagTimeXML(bm, inputDoc->children);
	readManagementSenarioFlagsXML(bm, inputDoc->children);
	readManagementMSYXML(bm, inputDoc->children);
	readManagementEffortXML(bm, inputDoc->children);
	readPortIndexXML(bm, inputDoc->children);
	readTACXML(bm, inputDoc->children);

	readSeaonalFisheryXML(bm, inputDoc->children);
	readRuleBasedFisheryManagementXML(bm, inputDoc->children);
	readRestricturedXML(bm, inputDoc->children);
	readEffortChangedXML(bm, inputDoc->children);
	readManagementChangeXML(bm, inputDoc->children);
	readManagementPerformanceIndicatorsXML(bm, inputDoc->children);
	readSpatialManagementXML(bm, inputDoc->children);
	readGearConflictXML(bm, inputDoc->children);


	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;
}
