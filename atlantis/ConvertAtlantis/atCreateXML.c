/**

 \file
 \brief This file contains utility functions that are used in the conversion code.




 Changes:

 06-01-2010 Bec Gorton
 Added the homerangerad_id and rangeoverlap_id parameters to the Create_Species_ParamXML function.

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
#include <atUtilLib.h>
#include <atEcologyLib.h>
#include "convertXML.h"

static regmatch_t pmatch[32];

extern char *cohortStrings[];



//int Check_Params(MSEBoxModel *bm, char *fileName, char *paramName, int checkType, int **guildCheck) {
//	int sp;
//
//	switch (checkType) {
//	case GENERAL_VERT_MOVEMENT:
//		for(sp = 0; sp < bm->K_num_tot_sp; sp++){
//			if(FunctGroupArray[sp].)
//		}
//		break;
//	default:
//		quit("Check_Params - paramType %d not found\n", checkType);
//		/* Do nothing */
//		break;
//
//	}
//}

//static int getArrayValues(FILE *fp, char *buf, int length, char *paramName, char *fileName){
//
//	int i;
//	double lastValue, val;
//	char temp[100];
//
//	/* Clear the buffer */
//	strcpy(buf, "");
//
//	// Read in value until size is reached.
//	for (i=0; i<length; ++i)	{
//		if(fscanf(fp,"%lf",&val) != 1 )		{
//			if ( i == 0 ) {
//				printf("Error: Can't read any array values for %s in file %s\n", paramName, fileName);
//				return -1;
//			}
//			else {
//				// not enough values - fill remainder with last value */
//				printf("getArrayValues: Filling to end of array %s with last value, %f (thought the array should be %d long)\n",
//						paramName, lastValue, length);
//				for(; i<length; ++i){
//					strcat(buf, " ");
//					sprintf(temp, "%lf", lastValue);
//					strcat(buf, temp);
//				}
//				 break;
//			}
//		}
//		else {
//			// A single value was located, so populate the array */
//			if(i > 0)
//				strcat(buf, " ");
//			sprintf(temp, "%lf", val);
//			strcat(buf, temp);
//			lastValue = (double)val;
//		}
//	}
//	printf("%s '%s'\n", paramName, buf);
//	return TRUE;
//}

xmlNodePtr parseFile(MSEBoxModel *bm, FILE *inputFP, char *fileName, xmlNodePtr cur, char *tag, char *regEx, char *comment, char *units, int type, int length,
		int required, void(*initFP)(MSEBoxModel *bm, xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str,
				char *valueStr)) {

	char ch, buf[STRLEN], seps[] = " ,\t\n";
	char *varStr;
	char tempBuf[STRLEN];
	int found = FALSE;
	char lengthStr[100];

	xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression(&regBuffer, regEx);
	if (length > 0)
		sprintf(lengthStr, "%d", length);
	else
		strcpy(lengthStr, "");

	fseek(inputFP, 0L, 0);

	if (initFP != NULL) {
		newnode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, cur, tag, comment, units, "");
		initFP(bm, newnode);
	} else {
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

			if (regexec(&(regBuffer), varStr, elementsof ( pmatch ), pmatch, 0) == 0) {
				// Get the next line.
				//getArrayValues(inputFP, buf, length, varStr, fileName);
				fgets(buf, STRLEN, inputFP);

				//printf("buf = %s\n", buf);

				fp(bm, fileName, newnode, varStr, buf);
				found = TRUE;
			}
		}
	}
	regfree(&(regBuffer));

	if (!found && required)
		quit("ParseFile %s not found in file %s. Regex = %s\n", tag, fileName, regEx);

	Util_XML_Set_Node_Property(newnode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	Util_XML_Set_Node_Property(newnode, "ArrayLength", lengthStr);

	return newnode;
}

xmlNodePtr parseFileSingleLine(MSEBoxModel *bm, FILE *inputFP, char *fileName, xmlNodePtr parent, char *tag, char *regEx, char *comment, char *units, int type,
		char *recommendedValue, int required, void(*initFP)(MSEBoxModel *bm, xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, char *fileName, xmlNodePtr parent,
				char *str, char *valueStr)) {

	int buflen = STRLEN;
	char ch, buf[STRLEN], seps[] = " ,\t\n";
	char *varStr, *valueStr;
	char tempBuf[STRLEN];
	int found = FALSE;

	xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression(&regBuffer, regEx);

	if (initFP != NULL) {
		/* Create the new node */
		newnode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, parent, tag, comment, units, "");
		initFP(bm, newnode);
	} else {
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
				fp(bm, fileName, newnode, varStr, valueStr);
				found = TRUE;
			}
		}
	}
	if (found == FALSE && required == TRUE)
		quit("Could not find any lines to match tag %s, regEx = %s in file %s\n", tag, regEx, fileName);

	regfree(&(regBuffer));
	Util_XML_Set_Node_Property(newnode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	Util_XML_Set_Node_Property(newnode, "AttributeRecommendedValue", recommendedValue);

	return newnode;
}

void Print_Species_Param_Error(MSEBoxModel *bm, char *fileName, int paramIndex, int guild) {
	fprintf(stderr, "\n\nERROR: Failed to find species parameter %s in file %s for group %s\n\n", paramStrings[paramIndex], fileName,
			FunctGroupArray[guild].groupCode);
	fflush(stderr);
	fflush(stdout);

	quit("");
}

//void Check_Or_Read(MSEBoxModel *bm, char *fileName, int paramID, int paramIndex, int opType, xmlNodePtr attributeGroup, int *checkGuild) {
//	if (opType == 0) {
//		/* read in the data */
//		FunctGroupArray[guild].speciesParams[paramID] = Util_XML_Get_Species_Node_Value(attributeGroup, paramIndex, guild, speciesParamStructArray);
//	} else {
//		if (guildCheck[guild] == FALSE)
//			Print_Species_Param_Error(bm, fileName, paramID, guild);
//	}
//}
int Check_Species_Param(MSEBoxModel *bm, char *fileName, int index, int paramID, int *guildCheck) {
	int guild;

	/* First check that we have a paramStrings value for this paramID */
	if(strlen(paramStrings[paramID]) == 0){
		quit("Check_Species_Param: Please fill in the paramStrings slot for parameter %d:%s (%s).\n",
				paramID, speciesParamStructArray[index].tag, speciesParamStructArray[index].regEx);
	}
	switch (speciesParamStructArray[index].paramType) {
	case SP_TURNED_ON:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (guildCheck[guild] == FALSE)
				Print_Species_Param_Error(bm, fileName, paramID, guild);
		}
		break;
	case SP_ALL:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_VERTS:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].isVertebrate == TRUE) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_REMIN_CONTRIB:
			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
				if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE){
					if (FunctGroupArray[guild].groupType == SM_INF || FunctGroupArray[guild].groupType == LG_INF || FunctGroupArray[guild].groupType == SED_BACT){
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
			break;
	case SP_VERTS_HOME_RANGE:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].isVertebrate == TRUE
					&& (int) (FunctGroupArray[guild].speciesParams[ddepend_move_id]) == homerange_move) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_NOT_DET:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].groupType != REF_DET && FunctGroupArray[guild].groupType
					!= LAB_DET && FunctGroupArray[guild].groupType != CARRION) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_SED_BACT:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].groupType == SED_BACT) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_AGE_STRUCTURED:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED || FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED_BIOMASS)
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}

		break;
	case SP_PREDATOR:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isPredator == TRUE)
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_INVERT_PREDATORS:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE)
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_Q10:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].speciesParams[q10_method_id])
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}

		break;
	case SP_BIOTURB:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupType == LG_INF || FunctGroupArray[guild].groupType == MOB_EP_OTHER || FunctGroupArray[guild].groupType
						== SED_EP_OTHER)
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		break;
	case SP_INF:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isInfauna == TRUE)
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		break;
	case SP_KN:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].isPrimaryProducer == TRUE || FunctGroupArray[guild].groupType == SED_BACT) {
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
		break;
	case SP_PP:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].isPrimaryProducer == TRUE) {
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
		break;
	case SP_MICROALGAE:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].isPrimaryProducer == TRUE) {
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
		break;
	case SP_MACROPHYTE:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupType == PHYTOBEN || FunctGroupArray[guild].groupType == SEAGRASS) {
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
				}
			}
		}
		break;

	case SP_OXYGEN:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].groupType == SED_BACT || FunctGroupArray[guild].groupType == PL_BACT || FunctGroupArray[guild].groupType
							== MOB_EP_OTHER || FunctGroupArray[guild].groupType == LG_INF || FunctGroupArray[guild].groupType == SM_INF
							|| FunctGroupArray[guild].groupType == SED_EP_OTHER || FunctGroupArray[guild].groupType == SED_EP_FF) {
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
		break;
	case SP_SED_EP_FF:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].groupType == SED_EP_FF) {
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
		break;
	case SP_BASAL:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].isInfauna || FunctGroupArray[guild].isEpiFauna == TRUE) {
						if (guildCheck[guild] == FALSE)
							Print_Species_Param_Error(bm, fileName, paramID, guild);
					}
				}
			}
		break;
	case SP_HORIZONATAL_MOVE:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].sp_geo_move == TRUE)
					if (guildCheck[guild] == FALSE)
						Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		break;
	case SP_MOVEMENT:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].groupType == SED_EP_FF || FunctGroupArray[guild].groupType == MOB_EP_OTHER || FunctGroupArray[guild].sp_geo_move
					== TRUE) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_FISHED:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isFished == TRUE) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_IMPACTED:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isImpacted == TRUE) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_NOT_PP:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isPrimaryProducer == FALSE && FunctGroupArray[guild].isDetritus == FALSE) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_POP_LIM:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isInfauna == TRUE || FunctGroupArray[guild].groupAgeType == SED_EP_OTHER || FunctGroupArray[guild].groupAgeType == SED_EP_FF) {
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
			}
		}
		break;
	case SP_AGE_DIET:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].groupType == LG_ZOO  || FunctGroupArray[guild].groupType == MED_ZOO || FunctGroupArray[guild].groupType == SM_ZOO || FunctGroupArray[guild].groupType == LG_INF
					|| FunctGroupArray[guild].groupType == SED_EP_FF || FunctGroupArray[guild].groupType == SED_EP_OTHER
					|| FunctGroupArray[guild].groupType == MOB_EP_OTHER)
				if (guildCheck[guild] == FALSE)
					Print_Species_Param_Error(bm, fileName, paramID, guild);
		}
		break;
	case SP_MORT:
	case SP_MORT_NOT_PP:
	case SP_TIME:
	case SP_TIME_AGE:
		break;
	default:
		quit("Check_Species_Param. Does not handle the speciesParamStructArray[index].paramType value %d\n", speciesParamStructArray[index].paramType);

	}
	return TRUE;
}

void Print_Species_Cohort_Param_Error(MSEBoxModel *bm, char *fileName, int paramIndex, int guild, int cohort) {
	fprintf(stderr, "ERROR: Failed to find species parameter %s in file %s for group %s, cohort %s", cohortParamStrings[paramIndex], fileName,
			FunctGroupArray[guild].groupCode, cohortStrings[cohort]);
	fflush(stderr);
	fflush(stdout);

	quit("");
}

int Check_Species_Cohort_Param(MSEBoxModel *bm, char *fileName, int index, int paramID, int **guildCheck) {
	int guild, cohort;

	switch (cohortSpeciesParamStructArray[index].paramType) {

	case SP_MORT:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].isDetritus == FALSE) {
				if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED || FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED_BIOMASS) {
					for (cohort = 0; cohort < 2; cohort++) {
						if (guildCheck[guild][cohort] == FALSE)
							Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, cohort);
					}
				} else {
					cohort = juv_id;
					if (guildCheck[guild][cohort] == FALSE)
						Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, cohort);

				}
			}
		}
		break;
	case SP_MORT_NOT_PP:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].isDetritus == FALSE && FunctGroupArray[guild].isPrimaryProducer
					== FALSE && FunctGroupArray[guild].isBacteria == FALSE) {
				if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED || FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED_BIOMASS) {
					for (cohort = 0; cohort < 2; cohort++) {
						if (guildCheck[guild][cohort] == FALSE)
							Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, cohort);
					}
				} else {
					cohort = juv_id;
					if (guildCheck[guild][cohort] == FALSE)
						Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, cohort);

				}
			}
		}

	case SP_TIME:

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED) {
					if (guildCheck[guild][adult_id] == FALSE)
						Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, adult_id);

				} else if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED_BIOMASS) {
					for (cohort = 0; cohort < 2; cohort++) {
						if (guildCheck[guild][cohort] == FALSE) {
							Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, cohort);
						}
					}
				}
			}
		}

		break;
	case SP_TIME_AGE:

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED_BIOMASS) {
					for (cohort = 0; cohort < 2; cohort++) {
						if (guildCheck[guild][cohort] == FALSE)
							Print_Species_Cohort_Param_Error(bm, fileName, paramID, guild, cohort);
					}
				}
			}
		}

		break;
	default:
		quit("Check_Species_Cohort_Param - paramType %d not found\n", cohortSpeciesParamStructArray[index].paramType);
		/* Do nothing */
		break;
	}

	//abort();
	return TRUE;
}

/**
 *
 * \brief Create a species parameter in the XML document for the given paramID.
 *
 *
 * @param bm The pointer to the BoxModel
 * @param fileName The name of the current prm input file. This is used to create useful error messages.
 * @param inputFP The pointer to the input prm file.
 * @param paramID The species parameter defined in the SPECIES_PARAMS enum
 * @param comment The comment string to be written to the XML file.
 * @param units: The units value written to the XML file.
 * @param type: The type of XML node to create.
 * @recommendedValue: A recommended value if one is suitable.*
 *
 *
 */
xmlNodePtr Create_Species_ParamXML(MSEBoxModel *bm, char *fileName, FILE *inputFP, xmlNodePtr parent,
		int paramID, char *comment, char *units, ATL_XML_ATTRIBUTE_TYPES type,
		char *recommendedValue) {
	char *speciesStr = NULL;
	int buflen = 5000;
	char ch, buf[5000], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[5000];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int guild, index;
	int *guildCheck = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, FALSE);

	/* Get the index of this paramID in the speciesParamStructArray structure - done this way so the
	 * values in speciesParamStructArray don't have to be in any particular order
	 */
	index = Util_XML_Get_Param_Index(speciesParamStructArray, tot_prms, paramID);

	at_compileRegExpression(&regBuffer, speciesParamStructArray[index].regEx);
	//if (verbose > 0)
	//printf("Reading in %s values, paramID = %d\n", speciesParamStructArray[index].tag, paramID);

	fseek(inputFP, 0L, 0);

	/* Check to see if the parent node already exists
	 * If not create the new node.
	 * This allows for cases when we want to pre fill have values in the tree.
	 * */

	newNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, speciesParamStructArray[index].tag);
	if (newNode == NULL) {
		newNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, parent, speciesParamStructArray[index].tag, comment, units, "");
		Util_XML_Add_Node_Property(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
		Util_XML_Add_Node_Property(newNode, "AttributeRecommendedValue", recommendedValue);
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
				case flagfish_id:
				case access_thru_wc_id:
				case tier_id:
				case regionalSP_id:
				case basketSP_id:
				case basket_size_id:
				case coType_id:
				case p_split_id:
	            case mStarve_id:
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

					/* Note the different order of the sprintf - this is intentional. These
					 * parameters have the format "FPS_habdepend"
					 */
				case habitat_dependent_id:
				case ddepend_move_id:
				case Recruit_Time_id:
				case spawn_period_id:
				case age_mat_id:
				case catcheater_id:
				case mindepth_id:
				case maxdepth_id:
				case homerangerad_id:
				case rangeoverlap_id:
				case sp_remin_contrib_id:
					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;
					break;

				case flagactive_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("flag");
					(*strstr(speciesStr, "day")) = '\0';
					break;

				case flag_lim_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen("flag");
					(*strstr(speciesStr, "lim")) = '\0';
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
					quit("Create_Species_ParamXML: paramID not found = %d (%s) in switch statement. \n", paramID, speciesParamStructArray[index].tag, fileName);

				}

				//printf("speciesStr = %s\n", speciesStr);
				/* Get the groupCode */
				guild = Util_Get_FG_Index(bm, speciesStr);
				//printf("guild = %d\n", guild);
				if (guild != -1) {

					guildCheck[guild] = TRUE;
					/* Get the next token. */
					valuestr = strtok(NULL, seps);
					//printf("varStr = %s, valuestr = %s\n", varStr, valuestr);
					/* Set the group attribute - if the node does not already exist it will be created */
					Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[guild].groupCode, valuestr);
				}
			}
		}
	}

	/* Check that we read in all of the required values */
	Check_Species_Param(bm, fileName, index, paramID, guildCheck);
	regfree(&(regBuffer));
	free(guildCheck);
	return newNode;
}

/**
 */
xmlNodePtr createSpeciesCohortParamXML(MSEBoxModel *bm, char *fileName, FILE *inputFP, xmlDocPtr doc, xmlNodePtr parent, int paramID, char *comment,
		char *units, int type, char *recommendedValue) {
	char *speciesStr = NULL;
	int buflen = STRLEN;
	char ch, buf[STRLEN], seps[] = " ,\t\n";
	char *varStr, *valuestr;
	char strPtr[50];
	char tempBuf[STRLEN];
	xmlNodePtr newNode;
	regex_t regBuffer;
	int cohort, speciesIndex;
	char commentString[200];
	int size = 0;
	int **guildCheck = Util_Alloc_Init_2D_Int(2, bm->K_num_tot_sp, FALSE);
	int index;

	/* Get the index of this paramID in the speciesParamStructArray structure - done this way so the
	 * values in speciesParamStructArray don't have to be in any particular order
	 */
	index = Util_XML_Get_Param_Index(cohortSpeciesParamStructArray, cohortDepParams, paramID);

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

	at_compileRegExpression(&regBuffer, cohortSpeciesParamStructArray[index].regEx);

	fseek(inputFP, 0L, 0);

	/* Does the attribute node already exist? If not create it */
	newNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, cohortSpeciesParamStructArray[index].tag);
	if (newNode == NULL)
		newNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, parent, cohortSpeciesParamStructArray[index].tag, comment, units, "");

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

					if (varStr[0] == 'j') {
						cohort = juv_id;
						varStr++;
					}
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
				speciesIndex = Util_Get_FG_Index(bm, speciesStr);

				/* if this is a juv value and its not an age structured group ignore the value */
				if(FunctGroupArray[speciesIndex].groupAgeType == BIOMASS){
					if(cohort == juv_id){
						continue;
					}
				}


				/* Now we know what type of group it is. Check to see if a cohort should have been found */
				if (FunctGroupArray[speciesIndex].groupAgeType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[speciesIndex].groupAgeType == AGE_STRUCTURED) {
					if (cohort == -1)
						cohort = adult_id;

					if (paramID == Time_Spawn_id) {
						if (FunctGroupArray[speciesIndex].groupAgeType == AGE_STRUCTURED_BIOMASS)
							size = 2;
						else
							size = 1;
					} else {
						size = 2;
					}
				} else {

					cohort = juv_id;
					size = 1;
				}

				if (speciesIndex == -1)
					quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s in file %s\n", speciesStr, varStr,
							cohortSpeciesParamStructArray[index].tag, fileName);

				guildCheck[speciesIndex][cohort] = TRUE;
				/* Get the next token. */
				valuestr = strtok(NULL, seps);

				/* If there is more than one value in this node replace the correct value - else just set the node value */
				if (size > 1)
					Util_XML_Replace_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[speciesIndex].groupCode, valuestr, size, cohort);
				else
					Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, newNode, FunctGroupArray[speciesIndex].groupCode, valuestr);
			}
		}
	}

	Check_Species_Cohort_Param(bm, fileName, index, paramID, guildCheck);

	i_free2d(guildCheck);
	regfree(&(regBuffer));
	Util_XML_Add_Node_Property(newNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
	Util_XML_Add_Node_Property(newNode, "AttributeRecommendedValue", recommendedValue);
	return newNode;
}
