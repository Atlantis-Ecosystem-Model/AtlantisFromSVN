/*******************************************************************//**
 \file
 \brief Functions to load parameters from the biology input XML file.
 \ingroup atEcology

 File:			atbiologyXMLParamIO.c

 Purpose:        Functions to load parameters from the biology input XML file.

 Revisions:

 20/05/2008 Bec Gorton

 Made sure each function prints its name if the species index is not found.
 Also deleted getMoveSpeciesFG() as its no longer needed.

 20-07-2008 Bec Gorton

 Split the MIGRATEIO flag into seperate tags so that these values are
 printed as seperate groups in the database output file that will be
 used to load the model data into the database.

 31-03-2009 Bec Gorton
 Changed the readXMLArray function from
 int readXMLArray(FPTYPE **values, int size, char *valueStr, int entry_type)
 to
 int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type)

 So the readXMLArray now takes the xpath, finds the node in the tree, allocates memory for
 the values array, checks each values is the correct entry_type and sets each value in the
 newly allocated values array.

 10-06-2009 Bec Gorton
 Changed the structure of the XML document. The structure is not using the attributeNode concept.
 See Jira task around this for more information.

 10-06-2009 Bec Gorton
 Added the SEAGRASS invertebrate type.

 28-10-2009 Bec Gorton
 Change many of the attribute_groups to attribute_sub_groups.

 14-12-2009 Bec Gorton
 Resolved the duplicate min_deth_id and mindepth_id species parameters. The parameter is now called
 mindepth_id.

 06-01-2010 Bec Gorton
 Added code to read in the lim_sun_hours and min_channel_depth parameters. Also the homerangerad_id and
 rangeoverlap_id species parameters.

 16-02-2010 Bec Gorton
 Added the ReadChangeDataXML function to streamline reading in values that change over a period of time.
 This function is used to read in the T_change and S_change data. The Schange_max_num and Tchange_max_num
 values are now calculated as the input file is parsed allowing for allocation of arrays to store
 the change information. This removes the need to have a second pass of the input file.
 This function is very similar to the one used to read in fisheries data.

 22-02-2010 Bec Gorton
 Added the getSpeciesCohortNodeValue and readCohortSpeciesParamValues functions to this file.
 These were previously in the atbiolSpeciesParamIO.c file.

 *********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include "convertXML.h"

#ifdef _WIN32
#ifdef _DEBUG
#include <crtdbg.h>
#endif
#endif

char *dayStrings[] = { "night", "day" };
char *cohortString[] = { "juv", "adult" };


/*
 * 	mQ_T15_id,
 mL_T15_id,
 jmL_T15_id,
 jmQ_T15_id,
 mL_id ,
 mQ_id ,
 jmL_id,
 jmQ_id,
 num_migrate_id,
 Time_Spawn_id ,
 Time_Age_id
 */
int numCohortSpeciesParams = 4;
SpeciesParamStruct cohortSpeciesParamStructArray[4] = {

/** Mortality values */
{ "FLAG_MQ_T15", mQ_T15_id, proportion_check, 86400.0 }, /* Divide by the number of seconds in a day*/
{ "FLAG_ML_T15", mL_T15_id, proportion_check, 86400.0 },

/** Reproduction paremeters  */
{ "FLAG_TIME_SPAWN", Time_Spawn_id, integer_check, 1 },

/** Recruitment */
{ "FLAG_TIME_AGE", Time_Age_id, integer_check, 1 } };


void readSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc);
void readSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readCohortSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc);
void ReadVertSpeciesXMLSecondIndex(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, FPTYPE **array, int size, int checkType);


static FPTYPE *getSpeciesCohortNodeValue(xmlNodePtr parent, int paramID, int guild, int numCohorts, SpeciesParamStruct *paramStruct) {

	FPTYPE *values;

	readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, parent, paramStruct[paramID].checkType,
			FunctGroupArray[guild].groupCode, &values, numCohorts);

	return values;
}



/**
 * \brief Read in the cohort species parameters.
 *
 *
 *
 */
void readCohortSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
	int guild;
	int index;
	int cohort;
	FPTYPE *values;
	xmlNodePtr attributeGroup;

	index = getSpeciesParamIndex(cohortSpeciesParamStructArray, numCohortSpeciesParams, paramID);
	printf("Read species cohort parameters %s\n", cohortSpeciesParamStructArray[index].tag);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, cohortSpeciesParamStructArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, cohortSpeciesParamStructArray[index].tag);

	switch (paramID) {
	case mL_T15_id:
	case mQ_T15_id:

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0) {
					switch (FunctGroupArray[guild].groupType) {
					case AGE_STRUCTURED:
						/* We need to read in the adult and juv values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, 2, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < 2; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort]
									/ cohortSpeciesParamStructArray[paramID].divider;
						}
						free(values);
						break;
					case BIOMASS:
						FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(attributeGroup, index, guild,
								cohortSpeciesParamStructArray);
						printf("FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = %e\n",
								FunctGroupArray[guild].cohortSpeciesParams[0][paramID]);
						break;
					case AGE_STRUCTURED_BIOMASS:
						/* We need to read in the array of values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort]
									/ cohortSpeciesParamStructArray[paramID].divider;
						}
						free(values);
						break;

					}
				}
			}
		}
		break;

	case Time_Spawn_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0) {
					if (FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
						FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(attributeGroup, index, guild,
								cohortSpeciesParamStructArray);
					} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
						/* We need to read in the array of values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
						}
						free(values);
					}
				}
			}
		}
		break;
	case num_migrate_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].sp_geo_move == TRUE) {
					if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == BIOMASS) {
						FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(attributeGroup, index, guild,
								cohortSpeciesParamStructArray);
					} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
						/* We need to read in the array of values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
						}
						free(values);
					}
				}
			}
		}
		break;

	case Time_Age_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
					/* We need to read in the array of values and then store then in the cohort slots*/
					values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
					for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
						FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
					}
					free(values);
				}
			}
		}
		break;

	default:
		quit("paramID not found = %d\n", paramID);
	}
}


void ReadChangeDataXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, FPTYPE **array, int size, int checkType) {
	FPTYPE *values = 0;
	int b, i;
	char *names[] = {"_start", "_period", "_mult"};
	char indexValues[] = {start_id, period_id, mult_id};
	char str[200];

	for(i = 0; i < 3; i++){

		sprintf(str, "%s%s", parameterName, names[i]);
		if (verbose)
			printf("Reading %s values\n", str);

		/* Read in the value */
		readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, parent, checkType, str, &values, size);

		for (b = 0; b < size; b++)
			array[b][indexValues[i]] = (int) values[b];

		free(values);
	}

}
/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadVertSpeciesIntegerXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, int **array, int size, int checkType) {

	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading %s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("%s attribute group not found.\n", parameterName);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, checkType, FunctGroupArray[guild].groupCode, &values, size);

			for (b = 0; b < size; b++)
				array[b][guild] = (int) values[b];

			free(values);
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadVertSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, FPTYPE **array, int size, int checkType) {

	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading %s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("%s attribute group not found.\n", parameterName);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, checkType, FunctGroupArray[guild].groupCode, &values, size);

			for (b = 0; b < size; b++)
				array[b][guild] = values[b];
			free(values);
		}
	}
}

/**
 *	\brief Read in data
 *
 *	The data is stored in the second dimension of the given array.
 *
 *
 */
void ReadVertSpeciesXMLSecondIndex(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, FPTYPE **array, int size, int checkType) {

	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading %s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("%s attribute group not found.\n", parameterName);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, checkType, FunctGroupArray[guild].groupCode, &values, size);

			for (b = 0; b < size; b++)
				array[guild][b] = values[b];
			free(values);
		}
	}
}

/**
 * \brief Read in the physical limitation input parameters.
 *
 */
void readSetupValues(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Setup");
	if (attributeGroupNode == NULL)
		quit("Setup attribute group not found.\n");

	bm->ecotest = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "ecotest");
	bm->do_availflag = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "availflag");
	bm->flagrandom = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagrandom");

	readin_popratio = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "readin_popratio");
	flagresp = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagresp");
	bm->flagavgmig = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagkdrop");
	flagbactstim = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagbactstim");
}

void readFunctionalGroupFlags(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;
	xmlNodePtr attributeGroupNode, attributeNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "FunctionalGroupFlags");
	if (attributeGroupNode == NULL)
		quit("FunctionalGroupFlags attribute group not found.\n");

	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].isVertebrate == FALSE)
			FunctGroupArray[guild].invertProps->flagLim = FALSE;

	/* Read in the population limitation flag */
	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroupNode, "flaglim");
	if (attributeNode == NULL)
		quit("FunctionalGroupFlags/flaglim attribute group not found.\n");

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && (strlen(FunctGroupArray[guild].name) > 0)) {
			FunctGroupArray[guild].invertProps->flagLim = (int) readXMLValue(ATLANTIS_GROUP_ATTRIBUTE, bm->ecotest, 1, attributeNode, binary_check,
					FunctGroupArray[guild].groupCode);
		}
	}

	readSpeciesParamValues(bm, attributeGroupNode, flag_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagdem_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagplankfish_id);
	readSpeciesParamValues(bm, attributeGroupNode, isbird_id);
	readSpeciesParamValues(bm, attributeGroupNode, isshark_id);
	readSpeciesParamValues(bm, attributeGroupNode, ismammal_id);
	readSpeciesParamValues(bm, attributeGroupNode, flux_thresh_id);
	readSpeciesParamValues(bm, attributeGroupNode, flux_damp_id);

}

/**
 * \brief Read in the physical limitation input parameters.
 *
 */
void readPhysicalLimitation(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "PhysicalLimitation");
	if (attributeGroupNode == NULL)
		quit("PhysicalLimitation attribute group not found.\n");

	/* Those determining which temperature, light, oxygen and nutrient limitation
	 formulations are used */

	bm->flagtrackpops = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtrackpops");
	bm->flagseason = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagseason");
	bm->flaglight = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaglight");
	bm->flaglightopt = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flaglightopt");
	bm->lim_sun_hours = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "lim_sun_hours");
	bm->flagmodeltemp = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagmodeltemp");
	bm->flagq10 = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagq10");
	bm->O2case = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "O2case");
	bm->flagnut = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagnut");
	bm->flagmicro = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagmicro");
	bm->flagtempchange = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtempchange");
	bm->flagsaltchange = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagsaltchange");
	bm->flagstarve = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagstarve");
	bm->flagdegrade = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagdegrade");
	bm->flagroc = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagroc");
	bm->flaghomog_sp = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaghomog_sp");
	bm->flagagestruct = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagagestruct");
	bm->flagsenesce = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagsenesce");
	bm->flagtsforcerecruit = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtsforcerecruit");

	//	if((bm->flagmodeltemp == 1) && (bm->flaghemisphere == 1))
	//		quit("Regression temperature model only works in southern hemisphere.  You have set flagmodeltemp = 1.\n");

}

void readPhysicalChemValues(MSEBoxModel *bm, xmlNodePtr rootnode) {
	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	int counter;
	FPTYPE nset = 0, base = 0, diff = 0;

	/** Biophysical constants ************/
	xmlNodePtr attributeGroupNode, attributeGroup;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "PhysicalChemical");
	if (attributeGroupNode == NULL)
		quit("Chemical_Limitation attribute group not found.\n");

	/* Bioturbation */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Bioturbation");
	if (attributeGroup == NULL)
		quit("Bioturbation attribute group not found.\n");

	Enviro_turb = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Enviro_turb") / numsec;
	K_TUR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_TUR") / numsec;
	K_TUR_DEP = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_TUR_DEP");
	K_MAX_TUR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_MAX_TUR");

	/* Bioirrigation */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Bioirrigation");
	if (attributeGroup == NULL)
		quit("Bioirrigation attribute group not found.\n");

	K_IRR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_IRR") / numsec;
	K_MAX_IRR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_MAX_IRR");
	K_MIN_IRR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_MIN_IRR");

	/* Detrital breakdown */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "DetritusBreakdown");
	if (attributeGroup == NULL)
		quit("DetritusBreakdown attribute group not found.\n");

	r_DC_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DC_T15") / numsec;
	r_DL_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DL_T15") / numsec;
	r_DR_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DR_T15") / numsec;
	r_DON_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DON_T15") / numsec;
	r_DSi_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DSi_T15") / numsec;

	FDR_DC = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FDR_DC");
	FDR_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FDR_DL");
	FDON_D = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FDON_D");

	/* Nitrification and denitrification */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Nitrification_And_Denitrification");
	if (attributeGroup == NULL)
		quit("Nitrification_And_Denitrification attribute group not found.\n");

	R_0_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "R_0_T15") / numsec;
	R_D_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "R_D_T15") / numsec;

	Dmax = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Dmax");

	K_nit_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_nit_T15") / numsec;
	K_conc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_conc");

	/* Adsorption */
	p_NH_anad = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "p_NH_anad");

	/* Redfield */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Redfield");
	if (attributeGroup == NULL)
		quit("Redfield attribute group not found.\n");

	X_ON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_ON");
	bm->X_CN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_CN");
	X_CHLN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_CHLN");
	X_SiN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_SiN");
	X_FeN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_FeN");

	k_wetdry = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_wetdry");

	/* Light penetration through the water column. Note that the coastal-ocean split
	 depth is multipled by -1 as depths must be negative and program reads in positives */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Light_Penetration");
	if (attributeGroup == NULL)
		quit("Light_Penetration attribute group not found.\n");

	k_w_cdepth = -1.0 * readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_cdepth");
	k_w_depth = -1.0 * readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_depth");
	k_w_deep = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_deep");
	k_w_shallow = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_shallow");
	k_PN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_PN");
	k_DON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_DON");
	k_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_DL");
	k_IS = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_IS");
	k_SED = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_SED");
	KIOP_min = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "KIOP_min");
	KIOP_shift = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "KIOP_shift") / numsec;
	KI_avail = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "KI_avail");
	K_addepth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_addepth");

	/* Temperature effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Temperature_Effects");
	if (attributeGroup == NULL)
		quit("Temperature_Effects attribute group not found.\n");

	Q10 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Q10");

	Tchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Tchange_max_num");

	/* We can now allocate the Tchange array */
	Tchange = (FPTYPE **) alloc2d(3, Tchange_max_num);
	//	void ReadChangeDataXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, int **array, int paramID, int size, int checkType)

	ReadChangeDataXML(bm, attributeGroup, "Tchange", Tchange, Tchange_max_num, no_checking);
	//ReadChangeDataXML(bm, attributeGroup, "Tchange_period", Tchange, period_id, Tchange_max_num, no_checking);
	//ReadChangeDataXML(bm, attributeGroup, "Tchange_mult", Tchange, mult_id, Tchange_max_num, no_checking);

	//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Tchange_start", &Tchange_starti, Tchange_max_num);
	//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Tchange_period", &Tchange_periodi, Tchange_max_num);
	//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Tchange_mult", &Tchange_multi, Tchange_max_num);

	/* Salinity effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Salinity_Effects");
	if (attributeGroup == NULL)
		quit("Salinity_Effects attribute group not found.\n");

	Schange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Schange_max_num");

	Schange = (FPTYPE **) alloc2d(3, Schange_max_num);
	ReadChangeDataXML(bm, attributeGroup, "Schange", Schange, Schange_max_num, no_checking);
	//ReadChangeDataXML(bm, attributeGroup, "Schange_start", Schange, start_id, Schange_max_num, no_checking);
	//ReadChangeDataXML(bm, attributeGroup, "Schange_period", Schange, period_id, Schange_max_num, no_checking);
	//ReadChangeDataXML(bm, attributeGroup, "Schange_mult", Schange, mult_id, Schange_max_num, no_checking);

	//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Schange_start", &Schange_starti, Schange_max_num);
	//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Schange_period", &Schange_periodi, Schange_max_num);
	//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Schange_mult", &Schange_multi, Schange_max_num);

	/* Vertical differential in temperature and salinity scaling */

	Vchange_max_num = max(Schange_max_num, Tchange_max_num);

	/* Temperature effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Temperature_Effects");
	if (attributeGroup == NULL)
		quit("Temperature_Effects attribute group not found.\n");

	//TODO: Check this - we might need to quit if there are not the right number of entries. It might be safer.
	counter = Vchange_max_num * bm->wcnz;
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "vertTchange_mult", &vertTchange_multi, Vchange_max_num * bm->wcnz);
	base = Vchange_max_num * bm->wcnz;
	nset = counter / 1.0;
	diff = fabs(base - nset);
	if (diff > 0) {
		quit("Incomplete set of entries for vertTchange_mult (says there are %e entries instead of %e = %d * %d (Vchange_num * wcnz)\n", nset, base,
				Vchange_max_num, bm->wcnz);
	}

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Salinity_Effects");
	if (attributeGroup == NULL)
		quit("Salinity_Effects attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "vertSchange_mult", &vertSchange_multi, Vchange_max_num * bm->wcnz);
	nset = counter / bm->wcnz;
	base = floor(nset);
	diff = fabs(base - nset);
	if (diff > 0) {
		quit("Incomplete set of entries for vertSchange_mult (says there are %e entries instead of %d = %d * %d (Vchange_num * wcnz)\n", nset, Vchange_max_num
				* bm->wcnz, Vchange_max_num, bm->wcnz);
	}
}

void readToleranceValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Tolerance");
	if (attributeGroupNode == NULL)
		quit("Tolerance attribute group not found.\n");

	/* Tolerances and boundaries */
	RelTol = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "RelTol");
	Flux_tol = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Flux_tol");
	bm->min_pool = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "min_pool");
	bm->min_dens = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "min_dens");
	bm->min_channel_depth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "min_channel_depth");
}

void readPrimaryProducerValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "PrimaryProduction");
	if (attributeGroupNode == NULL)
		quit("PrimaryProduction attribute group not found.\n");

	MB_wc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "MB_wc");

	bm->eddy_scale = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "eddy_scale");

	readSpeciesParamValues(bm, attributeGroupNode, KTUR_id);
	readSpeciesParamValues(bm, attributeGroupNode, KIRR_id);
	readSpeciesParamValues(bm, attributeGroupNode, KN_id);
	readSpeciesParamValues(bm, attributeGroupNode, KS_id);
	readSpeciesParamValues(bm, attributeGroupNode, KF_id);
	readSpeciesParamValues(bm, attributeGroupNode, KI_T15_id);
}

void readBacteriaValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Bacteria");
	if (attributeGroupNode == NULL)
		quit("Bacteria attribute group not found.\n");

	/* Bacterial population parameters (how much bacterial biomass detritus can support) */
	XPB_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XPB_DL");
	XBB_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XBB_DL");

	XPB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XPB_DR");
	XBB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XBB_DR");

	k_PB = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_PB");
	k_BB = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_BB");
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadHabitatXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int guild, b, cohort;
	xmlNodePtr attributeGroup, speciesNode;

	if (verbose)
		printf("Reading habitat values\n");

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Group_Habitat_Preference");
	if (attributeGroup == NULL)
		quit("Group_Habitat_Preference attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		switch (FunctGroupArray[guild].groupType) {
		case BIOMASS:
			if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type
					== MOB_EP_OTHER || FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
					|| FunctGroupArray[guild].invert_type == SEAGRASS) {

				// Read the data into a temp array.
				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, no_checking, FunctGroupArray[guild].groupCode, &values,
						bm->K_num_cover_types);

				for (b = 0; b < bm->K_num_cover_types; b++) {
					bm->HABITATlike[guild][0][b] = values[b];
					bm->HABITATlike[guild][1][b] = values[b];
				}
				free(values);
			}
			break;
		case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
		case AGE_STRUCTURED:
			/* get the species node */
			speciesNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FunctGroupArray[guild].groupCode);
			if (speciesNode == NULL)
				quit("Group_Habitat_Preference/%s attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (cohort = 0; cohort < 2; cohort++) {
				readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, no_checking, cohortString[cohort], &values, bm->K_num_cover_types);
				for (b = 0; b < bm->K_num_cover_types; b++) {
					bm->HABITATlike[guild][cohort][b] = values[b];
				}
				free(values);
			}
			break;
		}
	}
}

void readHabitatValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Habitat");
	if (attributeGroupNode == NULL)
		quit("Habitat attribute group not found.\n");

	bm->flaghabdepend = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaghabdepend");

	/* Habitat degradation effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Habitat_Degradation");
	if (attributeGroup == NULL)
		quit("Habitat_Degradation attribute group not found.\n");

	REEFchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "REEFchange_max_num");
	FLATchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FLATchange_max_num");
	SOFTchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "SOFTchange_max_num");

	/* Find the max of these values */
	/* Check which is largest number of habitat degradations */
	//TODO: change to use math.max
	BEDchange_max_num = 0;
	if (REEFchange_max_num > BEDchange_max_num)
		BEDchange_max_num = REEFchange_max_num;
	if (FLATchange_max_num > BEDchange_max_num)
		BEDchange_max_num = FLATchange_max_num;
	if (SOFTchange_max_num > BEDchange_max_num)
		BEDchange_max_num = SOFTchange_max_num;

	/* Now we can allocate the BEDchange array */
	BEDchange = (FPTYPE ***)alloc3d(3, BEDchange_max_num, K_num_sed_type);

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Habitat_Change");
	if (attributeGroup == NULL)
		quit("Habitat_Change attribute group not found.\n");
	ReadChangeDataXML(bm, attributeGroup, "REEFchange", BEDchange[reef_id], REEFchange_max_num, no_checking);
	ReadChangeDataXML(bm, attributeGroup, "FLATchange", BEDchange[flat_id], REEFchange_max_num, no_checking);
	ReadChangeDataXML(bm, attributeGroup, "SOFTchange", BEDchange[soft_id], SOFTchange_max_num, no_checking);

//
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "REEFchange_start", &REEFchange_starti, REEFchange_max_num);
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "FLATchange_start", &FLATchange_starti, FLATchange_max_num);
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "SOFTchange_start", &SOFTchange_starti, SOFTchange_max_num);
//
//	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Habitat_Change_Period");
//	if (attributeGroup == NULL)
//		quit("Habitat_Change_Period attribute group not found.\n");
//
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "REEFchange_period", &REEFchange_periodi, REEFchange_max_num);
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "FLATchange_period", &FLATchange_periodi, FLATchange_max_num);
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "SOFTchange_period", &SOFTchange_periodi, SOFTchange_max_num);
//
//	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Habitat_Change_Mult");
//	if (attributeGroup == NULL)
//		quit("Habitat_Change_Period attribute group not found.\n");
//
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "REEFchange_mult", &REEFchange_multi, REEFchange_max_num);
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "FLATchange_mult", &FLATchange_multi, FLATchange_max_num);
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "SOFTchange_mult", &SOFTchange_multi, SOFTchange_max_num);

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroupNode, binary_check, "Box_degraded", &Box_degradedi, bm->nbox);

	readSpeciesParamValues(bm, attributeGroupNode, habitat_dependent_id);
	readSpeciesParamValues(bm, attributeGroupNode, Kcov_juv_id);
	readSpeciesParamValues(bm, attributeGroupNode, Bcov_juv_id);
	readSpeciesParamValues(bm, attributeGroupNode, Kcov_ad_id);
	readSpeciesParamValues(bm, attributeGroupNode, Bcov_ad_id);

	ReadHabitatXML(bm, attributeGroupNode);
}

void readSpatialThresholdValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Spatial_Threshold");
	if (attributeGroupNode == NULL)
		quit("Spatial_Threshold attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, low_id);
	readSpeciesParamValues(bm, attributeGroupNode, max_id);
	readSpeciesParamValues(bm, attributeGroupNode, sat_id);
	readSpeciesParamValues(bm, attributeGroupNode, thresh_id);
}

/**
 *	/brief Load the vertical distribution data from the biology input file.
 *
 *	Data will be read into the distribVERT_VERTICAL array.
 *
 **/
void ReadVERTFunction(MSEBoxModel *bm, xmlNodePtr parent) {
	FPTYPE *values = 0;
	int b;
	int cohort, dayIndex;
	int guild;
	xmlNodePtr attributeNode, specieNode, tempNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VerticalDistribution");
	if (attributeNode == NULL)
		quit("Movement/VerticalDistribution attribute group not found.\n");

	if (verbose)
		printf("Reading VerticalDistribution values\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Movement/VerticalDistribution/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (dayIndex = 0; dayIndex < 2; dayIndex++) {
				tempNode = getAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, specieNode, dayStrings[dayIndex]);
				if (tempNode == NULL)
					quit("Movement/VerticalDistribution/%s/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode, dayStrings[dayIndex]);

				for (cohort = 0; cohort < 2; cohort++) {
					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, probability_check, cohortString[cohort], &values, bm->wcnz);
					for (b = 0; b < bm->wcnz; b++)
						distrib_VERTICAL[dayIndex][b][cohort][guild] = values[b];

					free(values);
				}
			}
		}

		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type
				== SM_ZOO) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Movement/VerticalDistribution/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (dayIndex = 0; dayIndex < 2; dayIndex++) {

				readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, specieNode, probability_check, dayStrings[dayIndex], &values, bm->wcnz);

				for (b = 0; b < bm->wcnz; b++) {
					distrib_VERTICAL[dayIndex][b][adult_id][guild] = values[b];
					distrib_VERTICAL[dayIndex][b][juv_id][guild] = values[b];
				}
				free(values);
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the seasonal distribution data for all functional groups.
 */
void ReadSesonalDistXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int cohort, guild, b, season;
	xmlNodePtr attributeNode, specieNode, cohortNode;
	char str[100];

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "SeasonalDistribution");
	if (attributeNode == NULL)
		quit("Movement/SeasonalDistribution attribute group not found.\n");

	if (verbose)
		printf("Reading SeasonalDistribution values\n");

	/* Read in the data for each functional group.*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].sp_geo_move) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Movement/SeasonalDistribution/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED: /* Follow through */
			case AGE_STRUCTURED_BIOMASS:

				for (cohort = 0; cohort <= 1; cohort++) {
					cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, cohortString[cohort]);
					if (cohortNode == NULL)
						quit("Movement/SeasonalDistribution/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);

					for (season = 1; season <= 4; season++) {
						sprintf(str, "season%d", season);
						readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, proportion_check, str, &values, bm->nbox);

						for (b = 0; b < bm->nbox; b++)
							bm->distrib[b][season - 1][cohort][guild] = values[b];

						free(values);
					}
				}
				break;
			case BIOMASS:

				cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, "adult");
				if (cohortNode == NULL)
					quit("Movement/SeasonalDistribution/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);

				for (season = 1; season <= 4; season++) {
					sprintf(str, "season%d", season);
					readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, proportion_check, str, &values, bm->nbox);

					for (b = 0; b < bm->nbox; b++)
						bm->distrib[b][season - 1][adult_id][guild] = values[b];

					free(values);
				}
			}
		}
	}
}

void readMovementValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Movement");
	if (attributeGroupNode == NULL)
		quit("Movement attribute group not found.\n");

	/* Vertebrate movement - these can represent the total prescribed movement
	 or the contribution due to spawning migration pressure */
	roc_wgt = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "roc_wgt");
	k_roc_food = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_roc_food");
	ReadVERTFunction(bm, attributeGroupNode);
	ReadSesonalDistXML(bm, attributeGroupNode);

	bm->flagtempdepend = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagtempdepend");

	readSpeciesParamValues(bm, attributeGroupNode, ddepend_move_id);
	readSpeciesParamValues(bm, attributeGroupNode, max_move_temp_id);
	readSpeciesParamValues(bm, attributeGroupNode, min_move_temp_id);
	readSpeciesParamValues(bm, attributeGroupNode, Speed_id);
	readSpeciesParamValues(bm, attributeGroupNode, mindepth_id);
	readSpeciesParamValues(bm, attributeGroupNode, maxdepth_id);
	readSpeciesParamValues(bm, attributeGroupNode, homerangerad_id);
	readSpeciesParamValues(bm, attributeGroupNode, rangeoverlap_id);

}

/**
 *	\brief Read the data into the MigBoxIO array from the input XML file.
 */
void ReadMigrateIOBoxXML(MSEBoxModel *bm, xmlNodePtr parent) {

	char str[100];
	FPTYPE *values = 0;
	int guild, cohort, migrate, b;
	xmlNodePtr attributeNode, specieNode, cohortNode;

	if (verbose)
		printf("Reading MigrateIOBox values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "MigrateIOBox");
	if (attributeNode == NULL)
		quit("Migration/MigrateIOBox attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Migration/MigrateIOBox/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
			case AGE_STRUCTURED:
				for (cohort = 0; cohort < 2; cohort++) {
					cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, cohortString[cohort]);
					if (cohortNode == NULL)
						quit("Migration/MigrateIOBox/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);

					for (migrate = 0; migrate < K_max_num_mig; migrate++) {
						sprintf(str, "Migrate%d", migrate + 1);
						readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, cohortNode, proportion_check, str, &values, bm->nbox);
						for (b = 0; b < bm->nbox; b++)
							MigIOBox[b][migrate][cohort][guild] = values[b];

						free(values);
					}
				}
				break;
			case BIOMASS:
				cohort = juv_id;
				for (migrate = 0; migrate < K_max_num_mig; migrate++) {
					sprintf(str, "Migrate%d", migrate + 1);
					readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, specieNode, proportion_check, str, &values, bm->nbox);
					for (b = 0; b < bm->nbox; b++)
						MigIOBox[b][migrate][cohort][guild] = values[b];

					free(values);
				}
				break;
			}
		}
	}
}

/**
 *	\brief Read the data into the MigrateIO array from the input XML file.
 */
void ReadMigrateIOXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, int parameterIndex) {

	FPTYPE *values = 0;
	int guild, cohort, b;
	int counter;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading MigrateIO%s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("Migration/%s attribute group not found.\n", parameterName);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {
			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
				if (parameterIndex != returnstock_id) {
					specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
					if (specieNode == NULL)
						quit("Migration/%s/%s species attribute group not found.\n", parameterName, FunctGroupArray[guild].groupCode);

					for (cohort = 0; cohort < 2; cohort++) {
						counter = (int) (FunctGroupArray[guild].speciesParams[num_migrate_id]);
						readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values, counter);

						for (b = 0; b < counter; b++)
							MigrateIO[guild][cohort][b][parameterIndex] = values[b];

						free(values);

					}
				}
				break;

			case AGE_STRUCTURED:
				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Migration/%s/%s species attribute group not found.\n", parameterName, FunctGroupArray[guild].groupCode);

				counter = (int) (FunctGroupArray[guild].speciesParams[num_migrate_id]);
				for (cohort = 0; cohort < 2; cohort++) {
					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values, counter);
					for (b = 0; b < counter; b++)
						MigrateIO[guild][cohort][b][parameterIndex] = values[b];

					free(values);
				}
				break;
			case BIOMASS:
				if (parameterIndex != returnstock_id) {
					counter = (int) (FunctGroupArray[guild].speciesParams[num_migrate_id]);
					readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, counter);
					for (b = 0; b < counter; b++)
						MigrateIO[guild][0][b][parameterIndex] = values[b];

					free(values);
				}
				break;
			}
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadKMIGXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, int parameterIndex) {

	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading %s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("Migration/%s attribute group not found.\n", parameterName);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, bm->K_num_cohorts);
			for (b = 0; b < bm->K_num_cohorts; b++)
				KMIG[guild][b][parameterIndex] = values[b];
			free(values);
		}
	}
}

void readMigrationInformation(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Migration");
	if (attributeGroupNode == NULL)
		quit("Migration attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, num_migrate_id);
	ReadMigrateIOBoxXML(bm, attributeGroupNode);

	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateReturn", Return_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigratePeriod", Period_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateTime", Time_id);

	k_migslow = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_migslow");

	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateStockReturn", returnstock_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateProportionIncrease", FSMG_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateSurvivorshipProportion", FSM_id);

	ReadKMIGXML(bm, attributeGroupNode, "KMIG_DEN", DEN_id);
	ReadKMIGXML(bm, attributeGroupNode, "KMIG_RN", RN_id);
	ReadKMIGXML(bm, attributeGroupNode, "KMIG_SN", SN_id);

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroupNode, no_checking, "KMIGa_INVERT", &KMIGa_INVERTi, K_num_inv_move);

}

void readVertBodyValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "VertebrateBody");
	if (attributeGroupNode == NULL)
		quit("VertebrateBody attribute group not found.\n");

	/* Fish body form and aging details */
	X_RS = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "X_RS");

	Kthresh1 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Kthresh1");
	Kthresh2 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Kthresh1");
	KHTD = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KHTD");
	KHTI = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KHTI");
}

/**
 *	\brief Read in the detritus sediment food availability data from the input file.
 *	Data is read into the bm->pSPVERTeat array.
 */
void ReadDetritusSedimentFoodAvail(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int cohort, guild, b;
	int prey;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading Detritus Sediment values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "DetritusSedimentFoodAvail");
	if (attributeNode == NULL)
		quit("Diet/DetritusSedimentFoodAvail attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isPredator == TRUE) {

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED:
				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Diet/DetritusSedimentFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

				for (cohort = 0; cohort < 2; cohort++) {
					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values, bm->K_num_detritus);

					for (b = 0; b < bm->K_num_detritus; b++) {
						prey = b + (bm->K_num_tot_sp - bm->K_num_detritus);
						if (FunctGroupArray[guild].pSPEat[0][prey][SED] == 0 && values[b] > 0)
							FunctGroupArray[guild].pSPEat[0][prey][SED] = values[b];
					}
					free(values);
				}
				break;
			case AGE_STRUCTURED_BIOMASS:
				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Diet/DetritusSedimentFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

				for (cohort = 0; cohort < 2; cohort++) {

					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values, bm->K_num_detritus);

					for (b = 0; b < bm->K_num_detritus; b++) {
						prey = b + (bm->K_num_tot_sp - bm->K_num_detritus);
						FunctGroupArray[guild].pSPEat[cohort][prey][SED] = values[b];
					}
					free(values);
				}
				break;
			case BIOMASS:
				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, bm->K_num_detritus);

				for (b = 0; b < bm->K_num_detritus; b++) {
					prey = b + (bm->K_num_tot_sp - bm->K_num_detritus);
					FunctGroupArray[guild].pSPEat[0][prey][SED] = values[b];
				}
				free(values);
				break;
			}
		}
	}
}

/**
 *	\brief Read in the vertebrate food availability data from the input file.
 *	Data is read into the bm->pSPVERTeat array.
 */
void ReadVertebrateFoodAvail(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int cohort, guild, preyCohort, b;
	xmlNodePtr attributeNode, specieNode, cohortNode;

	if (verbose)
		printf("Reading VertebrateFoodAvail values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VertebrateFoodAvail");
	if (attributeNode == NULL)
		quit("Diet/VertebrateFoodAvail attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Diet/VertebrateFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (cohort = 0; cohort < 2; cohort++) {
				cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, cohortString[cohort]);
				if (cohortNode == NULL)
					quit("Migration/VertebrateFoodAvail/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);

				for (preyCohort = 0; preyCohort < 2; preyCohort++) {

					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, proportion_check, cohortString[preyCohort], &values, bm->K_num_tot_sp);

					for (b = 0; b < bm->K_num_tot_sp; b++)
						bm->pSPVERTeat[guild][b][cohort][preyCohort] = values[b];
					free(values);
				}
			}
		}
	}
}

/**
 *	\brief Read in the invertebrate food availability data.
 */
void ReadInvertebrateFoodAvail(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int cohort, guild, b;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading InvertebrateFoodAvail values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateFoodAvail");
	if (attributeNode == NULL)
		quit("Diet/InvertebrateFoodAvail attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:

				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Diet/InvertebrateFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

				/* Predator cohort */
				for (cohort = 0; cohort < 2; cohort++) {

					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, proportion_check, cohortString[cohort], &values, bm->K_num_tot_sp);
					//
					//
					//					sprintf(xpath, "/AtlantisBiology/Diet/InvertebrateFoodAvail/%s/%s", FunctGroupArray[guild].groupCode, cohortString[cohort]);
					//
					//					// Read the data into a temp array.
					//					readXMLArray(doc, xpath, TRUE, &values, bm->K_num_tot_sp, proportion_check);

					for (b = 0; b < bm->K_num_tot_sp; b++) {
						bm->pSPVERTeat[guild][b][cohort][juv_id] = values[b];
						bm->pSPVERTeat[guild][b][cohort][adult_id] = values[b];
						FunctGroupArray[guild].pSPEat[cohort][b][wc_id] = values[b];
					}
					free(values);
				}
				break;
			case BIOMASS:

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, proportion_check, FunctGroupArray[guild].groupCode, &values,
						bm->K_num_tot_sp);

				for (b = 0; b < bm->K_num_tot_sp; b++) {
					bm->pSPVERTeat[guild][b][juv_id][juv_id] = values[b];
					bm->pSPVERTeat[guild][b][juv_id][adult_id] = values[b];

					bm->pSPVERTeat[guild][b][adult_id][juv_id] = values[b];
					bm->pSPVERTeat[guild][b][adult_id][adult_id] = values[b];

					FunctGroupArray[guild].pSPEat[0][b][wc_id] = values[b];

				}
				free(values);
				break;
			case AGE_STRUCTURED:
				/* Do nothing */
				break;
			}
		}
	}
}

/**
 *	\brief Read in the age diet availability data. There won't be data for all groups
 *	here. In the future we might add functionality to allow users to provide this for
 *	all functional groups.
 */
void ReadAgeDietAvailXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, vertGuild, b;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading AgeDietAvail values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "AgeDietAvail");
	if (attributeNode == NULL)
		quit("Diet/AgeDietAvail attribute group not found.\n");

	for (vertGuild = 0; vertGuild < bm->K_num_tot_sp; vertGuild++) {
		if (FunctGroupArray[vertGuild].isVertebrate) {

			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[vertGuild].groupCode);
			if (specieNode == NULL)
				quit("Diet/AgeDietAvail/%s species attribute group not found.\n", FunctGroupArray[vertGuild].groupCode);

			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
				if (FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO || FunctGroupArray[guild].invert_type
						== LG_INF || FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER
						|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {

					readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, specieNode, proportion_check, FunctGroupArray[guild].groupCode, &values,
							bm->K_num_cohorts);

					for (b = 0; b < bm->K_num_cohorts; b++)
						bm->pSPageeat[vertGuild][b][guild] = values[b];

					free(values);
				}
			}
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadpStockXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b, cohort;
	int counter;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading pStock values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "pStock");
	if (attributeNode == NULL)
		quit("Diet/pStock attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Diet/pStock/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (cohort = 0; cohort < 2; cohort++) {

				counter = (int) FunctGroupArray[guild].speciesParams[numstock_id];
				readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values, counter);

				for (b = 0; b < counter; b++) {
					pSTOCK[guild][b][cohort] = values[b];
				}
				free(values);
			}
		}
	}
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadInvertebrateSNXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//  numsec = 86400.0;		/* number of seconds in a day */
	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading InvertebrateSN values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateSN");
	if (attributeNode == NULL)
		quit("Diet/InvertebrateSN attribute group not found.\n");

	/* Clearance rates for invertebrate consumers */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		//TODO: Get rid of once functional groups are cleaned up.
		if (strlen(FunctGroupArray[guild].name) > 0) {
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == BIOMASS) {
				if (FunctGroupArray[guild].isGrazer == TRUE || FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == SEAGRASS
						|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS || FunctGroupArray[guild].invert_type == LG_PHY
						|| FunctGroupArray[guild].invert_type == DINOFLAG || FunctGroupArray[guild].invert_type == SM_PHY) {

					readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,
							FunctGroupArray[guild].numCohorts);
					for (b = 0; b < FunctGroupArray[guild].numCohorts; b++)
						FunctGroupArray[guild].processProps[b].sn = values[b];
					free(values);
				}
			}
		}
	}
}

/**
 *	\brief Read in the vertebrate clearance rate data. This data is stored in the SP_C parameter.
 */
void ReadClearanceRatesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading ClearanceRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "ClearanceRate");
	if (attributeNode == NULL)
		quit("Diet/ClearanceRate attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,
					FunctGroupArray[guild].numCohorts);

			for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
				FunctGroupArray[guild].processProps[b].SP_C = values[b] / numsec;
				FunctGroupArray[guild].processProps[b].SP_C_per_day = values[b];
			}
			free(values);
		}
	}
}

/**
 *	\brief Read in the invertebrate clearance rates. These are only read in for the grazing functional groups.
 */
void ReadInvertebrateClearanceRatesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading InvertebrateClearanceRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateClearanceRate");
	if (attributeNode == NULL)
		quit("Diet/InvertebrateClearanceRate attribute group not found.\n");

	/* Clearance rates for invertebrate consumers */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == BIOMASS) {
			if (FunctGroupArray[guild].isGrazer == TRUE && strlen(FunctGroupArray[guild].name) > 0) {

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,
						FunctGroupArray[guild].numCohorts);

				for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
					FunctGroupArray[guild].processProps[b].C_T15 = values[b] / numsec;
					FunctGroupArray[guild].processProps[b].SP_C_per_day = values[b];
				}
				free(values);
			}
		}
	}
}

/**
 *	\brief Read in the invertebrate maximum growth rates.
 */
void ReadInvertebrateGrowthRatesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading InvertebrateGrowthRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateGrowthRate");
	if (attributeNode == NULL)
		quit("Diet/InvertebrateGrowthRate attribute group not found.\n");

	/* Create a node for each functional group*/
	/* Clearance rates for invertevrate consumers */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == BIOMASS) {
			if (strlen(FunctGroupArray[guild].name) > 0 && (FunctGroupArray[guild].isGrazer == TRUE || FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == SEAGRASS || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
					|| FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == DINOFLAG || FunctGroupArray[guild].invert_type
					== SM_PHY)) {

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,
						FunctGroupArray[guild].numCohorts);

				for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
					FunctGroupArray[guild].processProps[b].mum_T15 = values[b] / numsec;
					FunctGroupArray[guild].processProps[b].mum_T15_per_day = values[b];
				}
				free(values);
			}
		}
	}
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadVertebrateGrowthRateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading VertebrateGrowthRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VertebrateGrowthRate");
	if (attributeNode == NULL)
		quit("Diet/VertebrateGrowthRate attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,
					FunctGroupArray[guild].numCohorts);

			for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
				FunctGroupArray[guild].processProps[b].mum = values[b] / numsec;
				FunctGroupArray[guild].processProps[b].mum_per_day = values[b];
			}
			free(values);
		}
	}
}

void readDietInformationValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;
	int sp;

	if (verbose)
		printf("Reading the Diet values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Diet");
	if (attributeGroupNode == NULL)
		quit("Diet attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, predcase_id);
	readSpeciesParamValues(bm, attributeGroupNode, catcheater_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagactive_id);

	ReadDetritusSedimentFoodAvail(bm, attributeGroupNode);
	ReadVertebrateFoodAvail(bm, attributeGroupNode);
	ReadInvertebrateFoodAvail(bm, attributeGroupNode);

	readSpeciesParamValues(bm, attributeGroupNode, age_structured_prey_id);

	ReadAgeDietAvailXML(bm, attributeGroupNode);

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Catch_Opportunity");
	if (attributeGroup == NULL)
		quit("Diet/Catch_Opportunity attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, proportion_check, "pFCPIN", &pFCPINi, bm->K_num_tot_sp);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, proportion_check, "pFCWHT", &pFCWHTi, bm->K_num_tot_sp);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, proportion_check, "pFCWHS", &pFCWHSi, bm->K_num_tot_sp);

	p_linePIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_linePIN");
	p_netPIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_netPIN");
	p_trawlPIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_trawlPIN");
	p_mtrawlPIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_mtrawlPIN");

	p_lineWHT = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_lineWHT");
	p_lineWHS = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_lineWHS");

	/* Availability of bacteria being cleaned from ingested detritus is done on
	 a general medium rather than group based level */

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Bacteria_availability");
	if (attributeGroup == NULL)
		quit("Diet/Bacteria_availability attribute group not found.\n");

	p_BBfish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_BBfish");
	p_BBben = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_BBben");
	p_PBwc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_PBwc");
	p_PBben = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_PBben");

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if (FunctGroupArray[sp].speciesParams[flagdem_id])
				FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBben;
			else
				FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBwc;
			FunctGroupArray[sp].speciesParams[BBscale_id] = p_BBfish;
		}
	}

	readSpeciesParamValues(bm, attributeGroupNode, KDEP_id);
	readSpeciesParamValues(bm, attributeGroupNode, KLP_id);
	readSpeciesParamValues(bm, attributeGroupNode, KUP_id);
	ReadInvertebrateSNXML(bm, attributeGroupNode);

	/* Detritus handling parameters (transfer rates to sediment by filter feeders,
	 and reference levels for omnivores supplementing on detritus) */

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Detritus_Handover");
	if (attributeGroup == NULL)
		quit("Diet/Detritus_Handover attribute group not found.\n");

	//TODO: Change this to a species param - the BFS group should have this value, all other groups it should be set to 1.
	readSpeciesParamValues(bm, attributeGroup, k_trans_id);
	k_refDL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_refDL");
	k_refDR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_refDR");
	k_refsDL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_refsDL");

	bm->flagfishrates = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "flagfishrates");

	ReadClearanceRatesXML(bm, attributeGroupNode);
	ReadInvertebrateClearanceRatesXML(bm, attributeGroupNode);

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Growth_Rates");
	if (attributeGroup == NULL)
		quit("Diet/Growth_Rates attribute group not found.\n");

	ReadVertebrateGrowthRateXML(bm, attributeGroup);
	ReadInvertebrateGrowthRatesXML(bm, attributeGroup);

	readSpeciesParamValues(bm, attributeGroupNode, KL_id);
	readSpeciesParamValues(bm, attributeGroupNode, KU_id);
	readSpeciesParamValues(bm, attributeGroupNode, vl_id);
	readSpeciesParamValues(bm, attributeGroupNode, vla_T15_id);
	readSpeciesParamValues(bm, attributeGroupNode, vlb_id);
	readSpeciesParamValues(bm, attributeGroupNode, ht_id);
	readSpeciesParamValues(bm, attributeGroupNode, hta_id);
	readSpeciesParamValues(bm, attributeGroupNode, htb_id);
	readSpeciesParamValues(bm, attributeGroupNode, pR_id);
	readSpeciesParamValues(bm, attributeGroupNode, li_a_id);
	readSpeciesParamValues(bm, attributeGroupNode, li_b_id);

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Assimilation_Efficiency");
	if (attributeGroup == NULL)
		quit("Diet/Assimilation_Efficiency attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroup, E1_id);
	readSpeciesParamValues(bm, attributeGroup, E2_id);
	readSpeciesParamValues(bm, attributeGroup, E3_id);
	readSpeciesParamValues(bm, attributeGroup, E4_id);
	readSpeciesParamValues(bm, attributeGroup, flagq10eff_id);
	readSpeciesParamValues(bm, attributeGroup, q10_id);

	/* In case need temperature dependent efficiencies store original values */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			FunctGroupArray[sp].speciesParams[E1orig_id] = FunctGroupArray[sp].speciesParams[E1_id];
			FunctGroupArray[sp].speciesParams[E2orig_id] = FunctGroupArray[sp].speciesParams[E2_id];
			FunctGroupArray[sp].speciesParams[E3orig_id] = FunctGroupArray[sp].speciesParams[E3_id];
			FunctGroupArray[sp].speciesParams[E4orig_id] = FunctGroupArray[sp].speciesParams[E4_id];
		}
	}
}

void readFishRespirationValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;
	int sp;

	if (verbose)
		printf("Reading the Fish_Respiration values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Fish_Respiration");
	if (attributeGroupNode == NULL)
		quit("Fish_Respiration attribute group not found.\n");

	KST_fish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_fish");
	KST_shark = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_shark");
	KST_bird = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_bird");
	KST_mammal = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_mammal");

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if (FunctGroupArray[sp].speciesParams[isfish_id] > 0)
				FunctGroupArray[sp].speciesParams[KST_id] = KST_fish;
			else if (FunctGroupArray[sp].speciesParams[isshark_id] > 0)
				FunctGroupArray[sp].speciesParams[KST_id] = KST_shark;
			else if (FunctGroupArray[sp].speciesParams[isbird_id] > 0)
				FunctGroupArray[sp].speciesParams[KST_id] = KST_bird;
			else
				FunctGroupArray[sp].speciesParams[KST_id] = KST_mammal;
		}
	}

	Ktmp_fish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_fish");
	Ktmp_shark = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_shark");
	Ktmp_bird = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_bird");
	Ktmp_mammal = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_mammal");

	readSpeciesParamValues(bm, attributeGroupNode, KA_id);
	readSpeciesParamValues(bm, attributeGroupNode, KB_id);
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadImplicitMortalityRateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading ImplicitSeabirdMortalityRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "ImplicitSeabirdMortalityRate");
	if (attributeNode == NULL)
		quit("Mortality/ImplicitSeabirdMortalityRate attribute group not found.\n");

	/* Read in the seabird data first */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, 4);
			for (b = 0; b < 4; b++)
				bm->mS[guild][b][0] = values[b];

			free(values);
		}
	}

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "ImplicitFishMortalityRate");
	if (attributeNode == NULL)
		quit("Mortality/ImplicitFishMortalityRate attribute group not found.\n");

	/* Read in the seabird data first */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, 4);

			for (b = 0; b < 4; b++)
				bm->mS[guild][b][1] = values[b];
			free(values);

		}
	}
}

void readMortalityValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;
	FPTYPE numsec = 86400.0; /* number of seconds in a day */

	if (verbose)
		printf("Reading the Mortality values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Mortality");
	if (attributeGroupNode == NULL)
		quit("Mortality attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, KLYS_id);
	readSpeciesParamValues(bm, attributeGroupNode, mS_T15_id);
	readCohortSpeciesParamValues(bm, attributeGroupNode, mL_T15_id);
	readCohortSpeciesParamValues(bm, attributeGroupNode, mQ_T15_id);

	ReadImplicitMortalityRateXML(bm, attributeGroupNode);

	/* Starvation mortality for fish (based on condition) */
	mStarve = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "mStarve") / numsec;
	Kthreshm = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "Kthreshm");

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Oxygen_Mortality");
	if (attributeGroup == NULL)
		quit("Mortality/Oxygen_Mortality attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroup, mD_id);
	readSpeciesParamValues(bm, attributeGroup, mO_id);
	readSpeciesParamValues(bm, attributeGroup, KO2_id);
	readSpeciesParamValues(bm, attributeGroup, KO2LIM_id);

	readSpeciesParamValues(bm, attributeGroupNode, FSBDR_id);
	/* Demersal fish sloppy feeding */
	FFDDR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "FFDDR");

}
void readDetritusConversionValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;
	int sp;

	if (verbose)
		printf("Reading the Detritus_Conversion values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Detritus_Conversion");
	if (attributeGroupNode == NULL)
		quit("Detritus_Conversion attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, FDG_id);
	readSpeciesParamValues(bm, attributeGroupNode, FDGDL_id);
	readSpeciesParamValues(bm, attributeGroupNode, FDGDR_id);
	readSpeciesParamValues(bm, attributeGroupNode, FDMort_id);

	/* Split up of losses to detritus between labile and refractory detritus */
	FDL_fish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_fish");
	FDL_benth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_benth");
	FDL_top = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_top");
	FDL_wc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_wc");

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if ((FunctGroupArray[sp].speciesParams[isfish_id] > 0) || (FunctGroupArray[sp].speciesParams[isshark_id] > 0))
				FunctGroupArray[sp].speciesParams[FDL_id] = FDL_fish;
			else
				FunctGroupArray[sp].speciesParams[FDL_id] = FDL_top;
		}
	}

	/* Fraction of bacterial losses sent to detritus */
	FPB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FPB_DR");
	FBB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FBB_DR");

	/* Fraction of bacterial losses sent to DON */
	FPB_DON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FPB_DON");
	FBB_DON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FBB_DON");

	/* Fraction of infaunal NH involved in denitrification */
	Fben_den = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "Fben_den");

}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadKDENRXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int guild, b;
	int counter;
	FPTYPE sum;

	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading KDENR values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "KDENR");
	if (attributeNode == NULL)
		quit("KDENR attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		switch (FunctGroupArray[guild].groupType) {
		case AGE_STRUCTURED:
			counter = (int) FunctGroupArray[guild].speciesParams[numstock_id];

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, counter);

			sum = 0.0;

			for (b = 0; b < counter; b++) {
				KDENR[guild][b] = values[b];
				sum = sum + values[b];
			}
			FunctGroupArray[guild].speciesParams[KDENR_id] = sum;

			free(values);
			break;
		case AGE_STRUCTURED_BIOMASS:
			FunctGroupArray[guild].speciesParams[KDENR_id] = readXMLValue(ATLANTIS_GROUP_ATTRIBUTE, bm->ecotest, 1, attributeNode, no_checking,
					FunctGroupArray[guild].groupCode);

			break;
		case BIOMASS:
			/* Do nothing */
			break;

		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadrecSTOCKXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int guild, b;
	int counter;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading recSTOCK values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "recSTOCK");
	if (attributeNode == NULL)
		quit("recSTOCK attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			counter = (int) FunctGroupArray[guild].speciesParams[numstock_id];

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, 4);

			for (b = 0; b < counter; b++) {
				recSTOCK[guild][b] = values[b];
			}
			free(values);
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadpopratioStockXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int guild, b, cohort, stock_id, i, counter;
	xmlNodePtr attributeNode, speciesNode, cohortNode;
	char str[100];

	if (verbose)
		printf("Reading popratioStock values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "popratioStock");
	if (attributeNode == NULL)
		quit("popratioStock attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			speciesNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (speciesNode == NULL)
				quit("Recruitment/popratioStock/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {

				sprintf(str, "cohort%d", cohort + 1);
				cohortNode = getAtlantisXMLNode(ATLANTIS_COHORT_ATTRIBUTE, speciesNode, str);
				if (cohortNode == NULL)
					quit("Recruitment/popratioStock/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, str);

				stock_id = FunctGroupArray[guild].speciesParams[numstock_id];

				for (i = 0; i < stock_id; i++) {
					counter = (int) (FunctGroupArray[guild].speciesParams[AgeClassSize_id]);

					sprintf(str, "stock%d", i + 1);

					readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, cohortNode, no_checking, str, &values, counter);

					for (b = 0; b < counter; b++) {
						readinpopratio[i][guild][cohort][b] = values[b];
					}
					free(values);
				}
			}
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadVerticalRecruitLocationXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading VerticalRecruitLocation values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VerticalRecruitLocation");
	if (attributeNode == NULL)
		quit("VerticalRecruitLocation attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, bm->wcnz);

			for (b = 0; b < bm->wcnz; b++)
				recruit_vdistrib[b][guild] = values[b];
			free(values);
		}
	}
}

void readRecruitmentValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	if (verbose)
		printf("Reading the Recruitment values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Recruitment");
	if (attributeGroupNode == NULL)
		quit("Recruitment attribute group not found.\n");

	/* Spawning related */
	flagtrecruitdistrib = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtrecruitdistrib");

	readSpeciesParamValues(bm, attributeGroupNode, PP_id);
	readSpeciesParamValues(bm, attributeGroupNode, Ralpha_id);
	readSpeciesParamValues(bm, attributeGroupNode, Rbeta_id);
	readSpeciesParamValues(bm, attributeGroupNode, BHalpha_id);
	readSpeciesParamValues(bm, attributeGroupNode, BHbeta_id);

	/* Pulse dynamics for recruitment - e.g. recovery pulses */

	recover_trigger = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "recover_trigger");
	recover_span = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "recover_span");
	recover_subseq = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "recover_subseq");

	readSpeciesParamValues(bm, attributeGroupNode, recover_start_id);

	/* Log-normal random recruitment */
	lognorm_mu = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "lognorm_mu");
	lognorm_sigma = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "lognorm_sigma");

	readSpeciesParamValues(bm, attributeGroupNode, log_mult_id);
	readSpeciesParamValues(bm, attributeGroupNode, KWSR_id);
	readSpeciesParamValues(bm, attributeGroupNode, KWRR_id);

	readSpeciesParamValues(bm, attributeGroupNode, min_spawn_temp_id);
	readSpeciesParamValues(bm, attributeGroupNode, max_spawn_temp_id);
	readSpeciesParamValues(bm, attributeGroupNode, AgeClassSize_id);

	readCohortSpeciesParamValues(bm, attributeGroupNode, Time_Age_id);

	readSpeciesParamValues(bm, attributeGroupNode, age_mat_id);

	ReadVerticalRecruitLocationXML(bm, attributeGroupNode);

}

void readStockStructureValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	if (verbose)
		printf("Reading the Stock_Structure values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Stock_Structure");
	if (attributeGroupNode == NULL)
		quit("Stock_Structure attribute group not found.\n");

	ReadVertSpeciesIntegerXML(bm, attributeGroupNode, "StockStructure", bm->stock_struct, bm->nbox, integer_check);
	ReadVertSpeciesIntegerXML(bm, attributeGroupNode, "VerticalStockStructure", bm->v_stock_struct, bm->wcnz, integer_check);

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroupNode, integer_check, regids, &regIDi, bm->nbox);
}

void readReproductionValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	if (verbose)
		printf("Reading the Reproduction values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Reproduction");
	if (attributeGroupNode == NULL)
		quit("Reproduction attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, flagmother_id);
	readSpeciesParamValues(bm, attributeGroupNode, Recruit_Time_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagrecruit_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagrecpeak_id);
	readSpeciesParamValues(bm, attributeGroupNode, flaglocalrecruit_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagbearlive_id);
	readSpeciesParamValues(bm, attributeGroupNode, feed_while_spawn_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagtempsensitive_id);

	readCohortSpeciesParamValues(bm, attributeGroupNode, Time_Spawn_id);
	readSpeciesParamValues(bm, attributeGroupNode, spawn_period_id);
	readSpeciesParamValues(bm, attributeGroupNode, Recruit_Time_id);
	readSpeciesParamValues(bm, attributeGroupNode, Recruit_Period_id);
	readSpeciesParamValues(bm, attributeGroupNode, KSPA_id);
	readSpeciesParamValues(bm, attributeGroupNode, FSP_id);

	ReadVertSpeciesXMLSecondIndex(bm, attributeGroupNode, "SpawningProportion", bm->FSPB, bm->K_num_cohorts, proportion_check);

	ReadVertSpeciesXML(bm, attributeGroupNode, "RecruitDistribution", bm->recruit_hdistrib, bm->nbox, proportion_check);

	/* Distribution of recruits within recruitment period */
	rec_m = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "rec_m");
	rec_sigma = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "rec_sigma");

	bm->recruitRange = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "recruitRange");
	bm->recruitRangeFlat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "recruitRangeFlat");

	ref_chl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "ref_chl");

}

void readInvadingSpeciesValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;
	FPTYPE numsechr = 3600.0; /* number of seconds in a hour */

	if (verbose)
		printf("Reading the Invading_Species values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Invading_Species");
	if (attributeGroupNode == NULL)
		quit("Invading_Species attribute group not found.\n");

	/** Invading species related ************/
	bm->invading_sp_model = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "invading_sp_model");
	bm->InvaderIndex = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "InvaderIndex");
	bm->minInvaderAge = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "minInvaderAge");
	bm->maxInvaderAge = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "maxInvaderAge");
	bm->InvaderEntryBox = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "InvaderEntryBox");
	bm->InvaderMinDepth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "InvaderMinDepth");
	bm->InvaderMaxDepth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "InvaderMaxDepth");
	bm->InvaderStartDay = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "InvaderStartDay");
	bm->InvaderEndDay = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "InvaderEndDay");
	bm->InvaderScalar = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "InvaderScalar");
	bm->InvaderSpeed = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "InvaderSpeed") / numsechr;

}

/**
 *	This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to biology input XML file.
 *
 */
int readModelBioParameter(MSEBoxModel *bm, char *filename) {
	FILE *infile;
	xmlDocPtr inputDoc;
	int guild, sp;

	inputDoc = xmlReadFile(filename, NULL, 0);

	printf("Calling ecol_setUpTagStruct\n");
	//ecol_setUpTagStruct();

	printf("Opening files\n");

	infile = NULL;
	/** Flags and switches ******************/

	/* Flags and switches determining set-up and recording */
	printf("Biological parameter file loading\n");
	printf("0                                 100\n");
	printf("**");
	fflush(stdout);

	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].isVertebrate == FALSE)
			FunctGroupArray[guild].invertProps->flagLim = FALSE;

	/* Initalise the min and max depth values for each group - this is only used for the shallow and deep benthic groups.*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		FunctGroupArray[guild].speciesParams[mindepth_id] = 0;
		FunctGroupArray[guild].speciesParams[maxdepth_id] = -1000000; /* Just a large number */
	}

	readSetupValues(bm, inputDoc->children);
	readFunctionalGroupFlags(bm, inputDoc->children);
	readPhysicalLimitation(bm, inputDoc->children);
	readPhysicalChemValues(bm, inputDoc->children);
	readToleranceValues(bm, inputDoc->children);
	readPrimaryProducerValues(bm, inputDoc->children);
	readBacteriaValues(bm, inputDoc->children);
	readHabitatValues(bm, inputDoc->children);

	readSpatialThresholdValues(bm, inputDoc->children);
	readMovementValues(bm, inputDoc->children);
	readMigrationInformation(bm, inputDoc->children);
	readVertBodyValues(bm, inputDoc->children);
	readDietInformationValues(bm, inputDoc->children);
	readFishRespirationValues(bm, inputDoc->children);
	readMortalityValues(bm, inputDoc->children);
	readDetritusConversionValues(bm, inputDoc->children);
	readRecruitmentValues(bm, inputDoc->children);
	readStockStructureValues(bm, inputDoc->children);
	readReproductionValues(bm, inputDoc->children);

	//output1DArray(bm->logFile, regIDi, bm->nbox, "regids");
	readInvadingSpeciesValues(bm, inputDoc->children);

	printf("Checking the loaded biology data\n");

	// Calculate the number of active functional groups.
	bm->num_active_funcGroups = 0;
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE)
				bm->num_active_funcGroups++;
		}
	}

	/* Check for fish based on ismammal, isbird and isshark - assume if not one of these then isfish */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if ((FunctGroupArray[sp].speciesParams[ismammal_id] < 1) && (FunctGroupArray[sp].speciesParams[isshark_id] < 1)
					&& (FunctGroupArray[sp].speciesParams[isbird_id] < 1))
				FunctGroupArray[sp].speciesParams[isfish_id] = 1;
			else
				FunctGroupArray[sp].speciesParams[isfish_id] = 0;
		}
	}

	/* Record habitat defining groups */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].invert_type == MICROPHTYBENTHOS || FunctGroupArray[sp].invert_type == SED_EP_FF || FunctGroupArray[sp].invert_type == SEAGRASS
				|| FunctGroupArray[sp].invert_type == PHYTOBEN)
			FunctGroupArray[sp].speciesParams[isbiogenhab_id] = TRUE;
	}

	bm->K_num_migout = K_max_num_mig;
	/* Get the max number of cohorts in/out of the model. This value is used to allocate the migration arrays */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[num_migrate_id] > bm->K_num_migout)
			bm->K_num_migout = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);
	}

	printf("**");
	fflush(stdout);

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if (FunctGroupArray[sp].speciesParams[flagdem_id])
				FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBben;
			else
				FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBwc;
			FunctGroupArray[sp].speciesParams[BBscale_id] = p_BBfish;
		}
	}

	/* In case need temperature dependent efficiencies store original values */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			FunctGroupArray[sp].speciesParams[E1orig_id] = FunctGroupArray[sp].speciesParams[E1_id];
			FunctGroupArray[sp].speciesParams[E2orig_id] = FunctGroupArray[sp].speciesParams[E2_id];
			FunctGroupArray[sp].speciesParams[E3orig_id] = FunctGroupArray[sp].speciesParams[E3_id];
			FunctGroupArray[sp].speciesParams[E4orig_id] = FunctGroupArray[sp].speciesParams[E4_id];
		}
	}

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			if (FunctGroupArray[sp].speciesParams[isfish_id] > 0)
				FunctGroupArray[sp].speciesParams[KST_id] = KST_fish;
			else if (FunctGroupArray[sp].speciesParams[isshark_id] > 0)
				FunctGroupArray[sp].speciesParams[KST_id] = KST_shark;
			else if (FunctGroupArray[sp].speciesParams[isbird_id] > 0)
				FunctGroupArray[sp].speciesParams[KST_id] = KST_bird;
			else
				FunctGroupArray[sp].speciesParams[KST_id] = KST_mammal;

			if (FunctGroupArray[sp].speciesParams[isfish_id] > 0)
				FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_fish;
			else if (FunctGroupArray[sp].speciesParams[isshark_id] > 0)
				FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_shark;
			else if (FunctGroupArray[sp].speciesParams[isbird_id] > 0)
				FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_bird;
			else
				FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_mammal;

			if ((FunctGroupArray[sp].speciesParams[isfish_id] > 0) || (FunctGroupArray[sp].speciesParams[isshark_id] > 0))
				FunctGroupArray[sp].speciesParams[FDL_id] = FDL_fish;
			else
				FunctGroupArray[sp].speciesParams[FDL_id] = FDL_top;

		} else {
			/* Age class of maturity */
			FunctGroupArray[sp].speciesParams[age_mat_id] = 1;
		}
	}

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();

	return TRUE;
}

/**
 * \brief Read in the stock parameters from the input file.
 *
 *
 */
int readStockParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;
	xmlNodePtr attributeGroupNode, parent;
	inputDoc = xmlReadFile(filename, NULL, XML_PARSE_PEDANTIC);

	parent = inputDoc->children;

	if (verbose)
		printf("Reading the Recruitment values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Recruitment");
	if (attributeGroupNode == NULL)
		quit("Recruitment attribute group not found.\n");

	if (readin_popratio) {
		ReadpopratioStockXML(bm, attributeGroupNode);
	}

	ReadKDENRXML(bm, attributeGroupNode);
	ReadrecSTOCKXML(bm, attributeGroupNode);

	if (verbose)
		printf("Reading the Diet values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, parent, "Diet");
	if (attributeGroupNode == NULL)
		quit("Diet attribute group not found.\n");

	ReadpStockXML(bm, attributeGroupNode);
	xmlFreeDoc(inputDoc);

	/* Shutdown libxml */
	xmlCleanupParser();
	return 1;
}

