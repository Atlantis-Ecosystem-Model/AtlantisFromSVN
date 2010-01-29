/*******************************************************************//**
 \file
 \brief Functions to load the functional group parameters from the biology input file.
 \ingroup atecology

 File:			atbiolParamIO.c

 Purpose:        Functions to load parameters from the biology input file.


 Revisions:      20/05/2008 Bec Gorton

 Changed the buflen from 200 to 500 to allow for Issacs input file to be read.
 Also ignoring lines that start with a digit or ).

 20-01-2009 Bec Gorton
 Added the age_structured_prey flag to the species parameters.

 02-02-2009 Beth Fulton
 Added the home range species parameters. Also added a new value called
 must_have so that we can set check the species params that must be loaded.

 03-02-2009 Bec Gorton
 Simplified how the number of species parameters is set. This is all now set in the
 atlantisboxmodel.h header file.

 15-05-2009 Bec Gorton
 Changed the structure of the XML document to use a more generic Attribute structure.
 Also started changing the names of the species attributes to get rid of the
 constant use of the word flag - this will now only be used when
 the attribute is a boolean.

10-06-2009 Bec Gorton
Added the SEAGRASS invertebrate type.

06-07-2009 Bec Gorton
Added support for the other species parameters to be read in using the atecology code. These species params are
read in from the harvest and management input file.

09-07-2009 Bec Gorton
Changed the FLAG_MIGRATE species parameter tag to NUM_MIGRATIONS.

28-10-2009 Bec Gorton
Started adding the assessment and management species parameters.

06-01-2010 Bec Gorton
Added the homerange parameters.

29-01-2010 Bec Gorton
Move a number of functions (getSpeciesNodeValue) and array definitions (speciesParamStructArray) into the utility library as these are also used by the harvest and management
libs.
 *********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atXMLUtil.h>
#include "atbiolParamIO.h"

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

	/** 	Reproduction paremeters  */
{ "FLAG_TIME_SPAWN", Time_Spawn_id, integer_check, 1 },

/** Recruitment */
{ "FLAG_TIME_AGE", Time_Age_id, integer_check, 1 } };

void initialiseSpeciesParams(MSEBoxModel *bm, FILE *llogfp) {
	int i;
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		FunctGroupArray[i].speciesParams[feed_while_spawn_id] = 1;
	}
}


FPTYPE *getSpeciesCohortNodeValue(xmlNodePtr parent, int paramID, int guild, int numCohorts, SpeciesParamStruct *paramStruct) {

	FPTYPE *values;

	readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, parent, paramStruct[paramID].checkType,
			FunctGroupArray[guild].groupCode,&values, numCohorts);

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

	printf("in here\n");

	index = getSpeciesParamIndex(cohortSpeciesParamStructArray, numCohortSpeciesParams, paramID);
	printf("Read species cohort parameters %s\n", cohortSpeciesParamStructArray[index].tag);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, cohortSpeciesParamStructArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, cohortSpeciesParamStructArray[index].tag);


	printf("numCohortSpeciesParams = %d\n", numCohortSpeciesParams);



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
							//printf("FunctGroupArray[%d].cohortSpeciesParams[%d][paramID] = %e\n", guild, cohort, FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID]);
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
		//quit("");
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
