/*******************************************************************//**
\file
\brief Functions to load parameters from the biology input file.
\ingroup atecology

    File:			atbiolParamIO.c

    Purpose:        Functions to load parameters from the biology input file.

    Revisions:

	20/05/2008 Bec Gorton

	Made sure each function prints its name if the species index is not found.
	Also deleted getMoveSpeciesFG() as its no longer needed.

	20-07-2008 Bec Gorton

	Split the MIGRATEIO flag into seperate tags so that these values are
	printed as seperate groups in the database output file that will be
	used to load the model data into the database.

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
#include "atbiology.h"
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#ifdef _WIN32
#ifdef _DEBUG
#include <crtdbg.h>
#endif
#endif

char *dayStrings[] = {"day", "night"};
char *cohortString[] = {"juv", "adult"};



// Will allocate memory for the array as well.
int readXMLArray(FPTYPE **values, int size, char *valueStr, int entry_type) {
	int i;
	FPTYPE val, lastval;
	int index = 0;
	char	seps[] = " ";
	char *varStr;

	if(values == NULL)
		quit("values is NULL");
	lastval = 0;
	*values = (FPTYPE *) malloc(size * sizeof(FPTYPE));

	// Read in value until size is reached.
	for (i = 0; i < size; ++i) {

		if(i == 0)
			// Get the first token in the line.
			varStr = strtok ( valueStr, seps );
		else
			// Get the first token in the line.
			varStr = strtok ( NULL, seps );

		if(varStr == NULL){
			if (i == 0) {
				quit("readkeyprm_darray: Can't read any array values for %s\n", valueStr);
				return -1;
			} else {
				// not enough values - fill remainder with last value */
				printf("readkeyprm_darray: Filling to end of array %s with last value, %e\n", valueStr, lastval);
				for (; i < size; ++i)
					(*values)[i] = lastval;
				break;
			}
		}
		else{
			val = atof(varStr);
			// A single value was located, so populate the array */
			(*values)[i] = val;
			lastval = val;
		}
	}

	// Check the data is of the correct type.
	if (checkArray(values, size, entry_type, valueStr))
		return index;

	return -1;
}


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadVertSpeciesXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, FPTYPE **array, int size, int checkType){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
			valueStr = getNodeValue(doc, xpath);
			// Read the data into a temp array.
			readXMLArray(&values, size, valueStr, checkType);

			for (b=0; b<size; b++)
				array[b][guild] = values[b];
		}
	}
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadVertSpeciesFirstXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, FPTYPE **array, int size, int checkType){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
			valueStr = getNodeValue(doc, xpath);
			// Read the data into a temp array.
			readXMLArray(&values, size, valueStr, checkType);

			for (b=0; b<size; b++)
				array[guild][b] = values[b];
		}
	}
}




/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadVertSpeciesIntegerXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, int **array, int size, int checkType){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
			printf("xpath = %s\n", xpath);
			valueStr = getNodeValue(doc, xpath);
			// Read the data into a temp array.
			readXMLArray(&values, size, valueStr, checkType);

			for (b=0; b<size; b++)
				array[b][guild] = (int)values[b];

		}
	}
}


/**************************************************************************//**
 *	/brief Load the vertical distribution data from the biology input file.
 *
 *	Data will be read into the distribVERT_VERTICAL array.
 *
 *****************************************************************************/
void ReadVERTFunction(MSEBoxModel *bm,  xmlDocPtr doc) {
    FPTYPE *values = 0;
    int b;
    int day_part = 0;
    char *valueStr;
    char xpath[100];
	int cohort, dayIndex;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){

		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED){
			for(dayIndex = 0; dayIndex < 2; dayIndex++){
				for(cohort = 0; cohort<2; cohort++){
					sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s/%s", FunctGroupArray[guild].groupCode, dayStrings[dayIndex], cohortString[cohort]);
					valueStr = getNodeValue(doc, xpath);

			 		// Read the data into a temp array.
    				readXMLArray(&values, bm->wcnz, valueStr, probability_check);

    				for (b=0; b<bm->wcnz; b++)
        				distrib_VERTICAL[dayIndex][b][cohort][guild] = values[b];
				}
			}
        }

        if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO){
			for(dayIndex = 0; dayIndex < 2; dayIndex++){
				sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s", FunctGroupArray[guild].groupCode, dayStrings[dayIndex]);
				valueStr = getNodeValue(doc, xpath);

				// Read the data into a temp array.
				readXMLArray(&values, bm->wcnz, valueStr, probability_check);

				for (b=0; b<bm->wcnz; b++){
					distrib_VERTICAL[day_part][b][adult_id][guild] = values[b];
					distrib_VERTICAL[day_part][b][juv_id][guild] = values[b];
				}
			}
        }
	}

    // Free allocated memory
    free(values);
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void ReadVertebrateFoodAvail(MSEBoxModel *bm,  xmlDocPtr doc) {

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int cohort, guild, preyCohort, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			for(cohort = 0; cohort < 2; cohort++){
				for(preyCohort = 0; preyCohort < 2; preyCohort++){
					sprintf(xpath, "/AtlantisBiology/VertebrateFoodAvail/%s/%s/%sprey", FunctGroupArray[guild].groupCode, cohortString[cohort], cohortString[preyCohort]);
					valueStr = getNodeValue(doc, xpath);

					// Read the data into a temp array.
					readXMLArray(&values, bm->K_num_tot_sp, valueStr, proportion_check);

					for (b=0; b<bm->K_num_tot_sp; b++)
						bm->pSPVERTeat[guild][b][preyCohort][cohort] = values[b];
				}
			}
		}
	}
}



/**
 *	\brief Read in the invertebrate food availability data.
 */
void ReadInvertebrateFoodAvail(MSEBoxModel *bm,  xmlDocPtr doc) {

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int cohort, guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator  == TRUE){
			switch(FunctGroupArray[guild].groupType){
			case AGE_STRUCTURED_BIOMASS:
				for(cohort = 0; cohort < 2; cohort++){
					sprintf(xpath, "/AtlantisBiology/InvertebrateFoodAvail/%s/%s", FunctGroupArray[guild].groupCode, cohortString[cohort]);
					valueStr = getNodeValue(doc, xpath);

					// Read the data into a temp array.
					readXMLArray(&values, bm->K_num_tot_sp, valueStr, proportion_check);

					for (b=0; b<bm->K_num_tot_sp; b++){
						bm->pSPVERTeat[guild][b][cohort][juv_id] = values[b];
						bm->pSPVERTeat[guild][b][cohort][adult_id] = values[b];
						FunctGroupArray[guild].pSPEat[cohort][b][wc_id] = values[b];
					}
				}
				break;
			case BIOMASS:
				sprintf(xpath, "/AtlantisBiology/InvertebrateFoodAvail/%s", FunctGroupArray[guild].groupCode);
				valueStr = getNodeValue(doc, xpath);

				// Read the data into a temp array.
				readXMLArray(&values, bm->K_num_tot_sp, valueStr, proportion_check);

				for (b=0; b<bm->K_num_tot_sp; b++){
					bm->pSPVERTeat[guild][b][juv_id][juv_id] = values[b];
					bm->pSPVERTeat[guild][b][juv_id][adult_id] = values[b];

					bm->pSPVERTeat[guild][b][adult_id][juv_id] = values[b];
					bm->pSPVERTeat[guild][b][adult_id][adult_id] = values[b];

					FunctGroupArray[guild].pSPEat[0][b][wc_id] = values[b];

				}
				break;
			case AGE_STRUCTURED:
				/* Do nothing */
				break;
			}
		}
	}
}


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadSesonalDistXML(MSEBoxModel *bm, xmlDocPtr doc){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int cohort, guild, b, season;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		switch(FunctGroupArray[guild].groupType){
		case AGE_STRUCTURED:	/* Follow through */
		case AGE_STRUCTURED_BIOMASS:

			for(cohort = 0; cohort <=1; cohort++){
				for(season = 1; season <= 4; season++){
					sprintf(xpath, "/AtlantisBiology/SeasonalDistribution/%s/%s/season%d", FunctGroupArray[guild].groupCode, cohortString[cohort], season);
					valueStr = getNodeValue(doc, xpath);
					// Read the data into a temp array.
					readXMLArray(&values, bm->nbox, valueStr, proportion_check);

					for (b=0; b<bm->nbox; b++)
						bm->distrib[b][season - 1][cohort][guild] = values[b];
				}
			}
			break;
		case BIOMASS:
			if(FunctGroupArray[guild].sp_geo_move){
				for(season = 1; season <= 4; season++){
					sprintf(xpath, "/AtlantisBiology/SeasonalDistribution/%s/adult/season%d", FunctGroupArray[guild].groupCode,  season);
					valueStr = getNodeValue(doc, xpath);
					// Read the data into a temp array.
					readXMLArray(&values, bm->nbox, valueStr, proportion_check);

					for (b=0; b<bm->nbox; b++)
						bm->distrib[b][season - 1][adult_id][guild] = values[b];
				}
			}
		}
	}
}



/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadAgeDietAvailXML(MSEBoxModel *bm, xmlDocPtr doc){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int  guild, vertGuild, b;

	for(vertGuild = 0; vertGuild < bm->K_num_tot_sp; vertGuild++){
		if(FunctGroupArray[vertGuild].isVertebrate){
			for(guild = 0; guild < bm->K_num_tot_sp; guild++){
				if(FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == SM_ZOO
					|| FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == SED_EP_FF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
				){
					sprintf(xpath, "/AtlantisBiology/AgeDietAvail/%s/%s", FunctGroupArray[vertGuild].groupCode, FunctGroupArray[guild].groupCode);
					valueStr = getNodeValue(doc, xpath);
					// Read the data into a temp array.
					readXMLArray(&values, bm->K_num_cohorts, valueStr, proportion_check);

					for (b=0; b<bm->K_num_cohorts; b++)
						bm->pSPageeat[vertGuild][b][guild] = values[b];
				}
			}
		}
	}
}


/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadClearanceRatesXML(MSEBoxModel *bm, xmlDocPtr doc){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			sprintf(xpath, "/AtlantisBiology/ClearanceRate/%s", FunctGroupArray[guild].groupCode);
			valueStr = getNodeValue(doc, xpath);
			// Read the data into a temp array.
			readXMLArray(&values, FunctGroupArray[guild].numCohorts, valueStr, no_checking);

			for (b=0; b<FunctGroupArray[guild].numCohorts; b++)
				FunctGroupArray[guild].processProps[b].SP_C = values[b];
		}
	}
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadVertebrateGrowthRateXML(MSEBoxModel *bm, xmlDocPtr doc){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			sprintf(xpath, "/AtlantisBiology/VertebrateGrowthRate/%s", FunctGroupArray[guild].groupCode);
			valueStr = getNodeValue(doc, xpath);
			// Read the data into a temp array.
			readXMLArray(&values, FunctGroupArray[guild].numCohorts, valueStr, no_checking);

			for (b=0; b<FunctGroupArray[guild].numCohorts; b++)
				FunctGroupArray[guild].processProps[b].mum = values[b];
		}
	}
}



/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadImplicitMortalityRateXML(MSEBoxModel *bm, xmlDocPtr doc){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			sprintf(xpath, "/AtlantisBiology/VertebrateGrowthRate/%s", FunctGroupArray[guild].groupCode);
			valueStr = getNodeValue(doc, xpath);
			// Read the data into a temp array.
			readXMLArray(&values, FunctGroupArray[guild].numCohorts, valueStr, no_checking);

			for (b=0; b<FunctGroupArray[guild].numCohorts; b++)
				FunctGroupArray[guild].processProps[b].mum = values[b];
		}
	}
}

/**
 *	\brief Read the data into the MigBoxIO array from the input XML file.
 */
void ReadMigrateIOBoxXML(MSEBoxModel *bm, xmlDocPtr doc){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, cohort, migrate, b;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].sp_geo_move == TRUE){
			switch(FunctGroupArray[guild].groupType){
				case AGE_STRUCTURED_BIOMASS:
				case AGE_STRUCTURED:
					for(cohort = 0; cohort <2; cohort++){
						for(migrate = 0; migrate < K_max_num_mig; migrate++){
							sprintf(xpath, "/AtlantisBiology/MigrateIOBox/%s/%s/Migrate%d", FunctGroupArray[guild].groupCode, cohortString[cohort], migrate + 1);
							valueStr = getNodeValue(doc, xpath);
							// Read the data into a temp array.
							readXMLArray(&values, bm->nbox, valueStr, proportion_check);

							for (b=0; b<bm->nbox; b++)
								MigIOBox[b][migrate][cohort][guild] = values[b];

						}
					}
					break;
				case BIOMASS:
					cohort = juv_id;

					for(migrate = 0; migrate < K_max_num_mig; migrate++){
						sprintf(xpath, "/AtlantisBiology/MigrateIOBox/%s/Migrate%d", FunctGroupArray[guild].groupCode, migrate + 1);
						valueStr = getNodeValue(doc, xpath);
						// Read the data into a temp array.
						readXMLArray(&values, bm->nbox, valueStr, proportion_check);

						for (b=0; b<bm->nbox; b++)
							MigIOBox[b][migrate][cohort][guild] = values[b];
					}
					break;
			}
		}
	}
}


/**
 *	\brief Read the data into the MigrateIO array from the input XML file.
 */
void ReadMigrateIOXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, int parameterIndex){

	FPTYPE *values = 0;
	char *valueStr;
	char xpath[100];
	int guild, cohort, b;
	int counter;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].sp_geo_move == TRUE){
			switch(FunctGroupArray[guild].groupType){
				case AGE_STRUCTURED_BIOMASS:

					for(cohort = 0; cohort <2; cohort++){
						counter = (int)(FunctGroupArray[guild].cohortSpeciesParams[cohort][num_migrate_id]);
						sprintf(xpath, "/AtlantisBiology/%s/%s/%s", parameterName, FunctGroupArray[guild].groupCode, cohortString[cohort]);
						valueStr = getNodeValue(doc, xpath);
						// Read the data into a temp array.
						readXMLArray(&values, counter, valueStr, no_checking);

						for (b=0; b<counter; b++)
							MigrateIO[guild][cohort][b][parameterIndex] = values[b];

					}
					break;

				case AGE_STRUCTURED:
					counter = (int)(FunctGroupArray[guild].cohortSpeciesParams[0][num_migrate_id]);
					for(cohort = 0; cohort <2; cohort++){
						sprintf(xpath, "/AtlantisBiology/%s/%s/%s", parameterName, FunctGroupArray[guild].groupCode, cohortString[cohort]);
						valueStr = getNodeValue(doc, xpath);
						// Read the data into a temp array.
						readXMLArray(&values, counter, valueStr, no_checking);

						for (b=0; b<counter; b++)
							MigrateIO[guild][cohort][b][parameterIndex] = values[b];
					}
					break;
				case BIOMASS:
					counter = (int)(FunctGroupArray[guild].cohortSpeciesParams[0][num_migrate_id]);
					sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
					valueStr = getNodeValue(doc, xpath);
					// Read the data into a temp array.
					readXMLArray(&values, counter, valueStr, no_checking);

					for (b=0; b<counter; b++)
						MigrateIO[guild][0][b][parameterIndex] = values[b];

					break;
			}
		}
	}
}


