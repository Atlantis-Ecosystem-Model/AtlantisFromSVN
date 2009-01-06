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

#include "atbiolParamIO.h"

#ifdef _WIN32
#ifdef _DEBUG
#include <crtdbg.h>
#endif
#endif

int ecolParamIndex  = 0;
int ecolNumParams;

void ecol_setUpTagStruct(void) {
    int size;

    // Work out how many regular expressions there will be.
    size = numEcologyParams + numSpeciesParams;

    EcologyParamStructArray = (TagParamStruct *)malloc(sizeof(TagParamStruct) * size);

    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_VERTDAY",			VERTFunction,					addVERTChecks);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_FOOD_AVAIL",		readDietAvailabilityFunction,	addSPVertChecks);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_DISTRIBVERT",		distribVERTFunction,			adddistribVERTCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_RECRUIT_HDISTRIB",recruit_hdistribFunction,		addHDistribCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_STOCK_STRUCT",	stock_structFunction,			addStockStructCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_AGEDIETAVAIL",	ageDietAvailFuntion,			addpSPageeatCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_C_SPVERT",		spVERTFunction,					addC_spVERTCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MUM_SPVERT",		mum_spVERTFunction,				addMum_spVERTCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_FSPB",			FSBSFunction,					addFSPBCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MS_SB",			msSBFunction,					addMS_SBCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MS_FD",			msFDFunction,					addMS_FDCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGIOBOX",		MigIOBoxFunction,				addMigIOBoxCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGRATE_RETURN",	migrateIOFunction,				addMigrateReturnCheck);
	at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGRATE_TIME",	migrateIOFunction,				addMigrateTimeCheck);
	at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGRATE_PERIOD",	migrateIOFunction,				addMigratePeriodCheck);
	at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGRATE_STOCK_RETURN",		migrateIOFunction,				addMigrateReturnStockCheck);
	at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGRATE_FSMG",	migrateIOFunction,				addMigrateFSMGCheck);
	at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_MIGRATE_FSM",		migrateIOFunction,				addMigrateFSMCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_RECRUIT_VDISTRIB",recruit_vdistriFunction,		addVDistribCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_KMIG",			KMIGa_Function,					addKMIGCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_HABITAT",			habitatFunction,				addHabitatCheck);



    /* Stock parameters. These are read in after the first batch of parameters. */
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_POPRATIOSTOCK",	popratioStockFunction,			addPopratioStockCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_PSTOCK",			pSTOCKFunction,					addPSTOCKCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_KDENR",			KDENRFunction,					addKDENRCheck);
    at_addTag(EcologyParamStructArray, &ecolParamIndex, "FLAG_REC_STOCK",		recSTOCKFunction,				addRECSTOCKCheck);

}

/**************************************************************************//**
 *	/brief This function is called when the FLAG_VERTDAY tag is found
 *
 *	Data will be read into the distribVERT_VERTICAL and distribINVERT_VERTICAL arrays.
 *
 *****************************************************************************/
void VERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char tempStr[50];
    char *speciesStr;
    FPTYPE *dayValues = 0;
    int b;
    int juvIndex = -1;
    char *lastLetter;
    int day_part = 0;
    int fgIndex;

    strcpy(tempStr, str);
    // Find out if this is day or night.
    if (strstr(tempStr, "day")) {
        day_part = 1;
    }

    speciesStr = strchr(tempStr, '_') + 1;

    lastLetter = speciesStr + strlen(speciesStr)-1;
    if (*lastLetter == '1') {
        juvIndex = 1;
        *lastLetter = '\0';
    } else if (*lastLetter == '2') {
        juvIndex = 2;
        *lastLetter = '\0';
    }
    // Get the species index.
    fgIndex = getFunctionalGroupIndex(bm, speciesStr);
    if (fgIndex == -1)
        quit("VERTFunction species string not found '%s', original parameter = %s\n", speciesStr, str);

    // Read the data into a temp array.
    readArray(&dayValues, bm->wcnz, valueStr, fp,  probability_check, str);

    for (b=0; b<bm->wcnz; b++) {
        if (juvIndex == -1) {
            distrib_VERTICAL[day_part][b][0][fgIndex] = dayValues[b];
            distrib_VERTICAL[day_part][b][1][fgIndex] = dayValues[b];
        } else {
            distrib_VERTICAL[day_part][b][juvIndex-1][fgIndex] = dayValues[b];
        }
    }

    // Free allocated memory
    free(dayValues);
}

/**************************************************************************//**
 *	\brief The loading function that is called when the FLAG_FOOD_AVAIL parameter tag is called.
 *
 *	This function is called when a key is found in the input file that matches
 *	the regular expression "^pPREY[12]".
 *
 *	The key will be of the form "pPREY1FPS1".
 *
 *	The data will be read into the bm->pSPVERTeat array.
 *****************************************************************************/
void readDietAvailabilityFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    int i, j;
    char speciesStr[20];
    FPTYPE *values = 0;
    int speciesIndex, prey;

    sscanf(str, "pPREY%d%s", &j, speciesStr);

    i = atoi(speciesStr + strlen(speciesStr) - 1);
    *(speciesStr + strlen(speciesStr) - 1) = '\0';

    speciesIndex =  getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("readDietAvailabilityFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    readArray(&values, bm->K_num_tot_sp, valueStr, fp, proportion_check, str );

    i--;
    j--;

    for (prey=0; prey<bm->K_num_tot_sp; prey++)
        bm->pSPVERTeat[speciesIndex][prey][i][j] = values[prey];

    free(values);
}
/**************************************************************************//**
 *
 *	Data is read into the bm->distribVERT or bm->distribINVERT array.
 *
 *	This function is called when a key is found in the input file that matches
 *	the FLAG_DISTRIBVERT tag.
 *
 *	The keys of each value will be of the form "FFDC_S4" or "FFDC_S4juv".
 *****************************************************************************/
void distribVERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    int adult = adult_id;
    char speciesStr[50];
    FPTYPE *values = 0;
    int index;
    int speciesIndex;
    int b;

    sscanf(str, "F%s", speciesStr);

    if (strstr(speciesStr, "juv") != NULL) {
        adult = juv_id;
        // Get rid of the 'juv' text on the end.
        *(speciesStr + strlen(speciesStr) - 3) = '\0';
    }
    index = atoi(speciesStr + strlen(speciesStr) - 1) - 1;

    if (index < 0)
        quit("distribVERTFunction - Failed to get the index value %s\n", speciesStr);


    *(speciesStr + strlen(speciesStr) - 3) = '\0';

    speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        quit("distribVERTFunction - Failed to find a match for the species name %s, original paremeter = %s\n", speciesStr, str);
    }

    readArray(&values, bm->nbox, valueStr, fp, probability_check, str);
    for (b=0; b<bm->nbox; b++)
        bm->distrib[b][index][adult][speciesIndex] = values[b];

    // Free allocated memory
    free(values);
}
/**************************************************************************//**
 *	\brief This function is called when a key is found in the input file that matches
 *	the key FLAG_RECRUIT_HDISTRIB.
 *
 *	The key for each data chuck will be of the form "FPL_recruit_hdistrib".
 *
 *	The species index is set from the characters before the '_' character.
 *
 *	The data will be read into the bm->recruit_hdistrib array.
 *****************************************************************************/
void recruit_hdistribFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char speciesStr[50];
    FPTYPE *values = 0;
    int speciesIndex;
    int b;
    char *strPtr;

    strcpy(speciesStr, str);
    strPtr = strchr(speciesStr, '_');
    *strPtr = '\0';

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        quit("recruit_hdistribFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
    }

    readArray(&values, bm->nbox, valueStr, fp, proportion_check, str);
    for (b=0; b<bm->nbox; b++) {
        bm->recruit_hdistrib[b][speciesIndex] = values[b];
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *
 *	\brief This function is called when a key is found in the input file that matches
 *	the tag FLAG_STOCK_STRUCT.
 *
 *	The keys for the data will be of the form "FPL_stock_struct" or "FPL_vert_stock_struct".
 *
 *	The species index is set from the characters before the '_' character.
 *
 *	If the key contains the 'vert' string then the data is read into
 *	the bm->v_stock_struct array, else it is read into the bm->stock_struct
 *	array.
 *****************************************************************************/
void stock_structFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {

    char speciesStr[50];
    FPTYPE *values = 0;
    int speciesIndex;
    int b;
    char *strPtr;

    strcpy(speciesStr, str);
    strPtr = strchr(speciesStr, '_');
    *strPtr = '\0';

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("stock_structFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    if (strstr(str, "vert") != NULL) {
        readArray(&values, bm->wcnz, valueStr, fp, integer_check, str);
        for (b=0; b<bm->wcnz; b++)
            bm->v_stock_struct[b][speciesIndex] = (int)values[b];
    } else {
        readArray(&values, bm->nbox, valueStr, fp, integer_check, str);
        for (b=0; b<bm->nbox; b++)
            bm->stock_struct[b][speciesIndex] = (int)values[b];
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *
 *	This function is called when a key is found in the input file that matches
 *	the tag FLAG_AGEDIETAVAIL.
 *	The data is read into the bm->pSPageeat array.
 *
 *	The value key will be of the form "p_ZGFVD".
 *
 *	The species index is set from the characters after the '_' character.
 *
 *****************************************************************************/
void ageDietAvailFuntion(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char tempStr[50];
    char *speciesStr;
    char *strPtr;
    FPTYPE *values = 0;
    int speciesIndex, b;
    int preyIndex;

    // copy the key to the key string.
    strcpy(tempStr, str);
    speciesStr = tempStr + strlen(tempStr) - 3;

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("ageDietAvailFuntion - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    *speciesStr = '\0';
    strPtr = strchr(tempStr, '_');
    strPtr++;

    if (strcmp(strPtr, "BM") == 0) {
    	readArray(&values, bm->K_num_cohorts, valueStr, fp, proportion_check, str);
		for (b=0; b<bm->K_num_cohorts; b++) {
			bm->pSPageeat[speciesIndex][b][BMSguild_id] = values[b];
			bm->pSPageeat[speciesIndex][b][BMDguild_id] = values[b];
		}
    }else if (strcmp(strPtr, "BF") == 0) {
    	readArray(&values, bm->K_num_cohorts, valueStr, fp, proportion_check, str);
		for (b=0; b<bm->K_num_cohorts; b++) {
			bm->pSPageeat[speciesIndex][b][BFDguild_id] = values[b];
			bm->pSPageeat[speciesIndex][b][BFFguild_id] = values[b];
		}
    }else{
    	preyIndex = getGuildSpeciesIndex(bm, strPtr);
        if (preyIndex == -1)
            quit("ageDietAvailFuntion - Failed to find a match for the species name %s, original parameter = %s\n", strPtr, str);

        readArray(&values, bm->K_num_cohorts, valueStr, fp, proportion_check, str);
        for (b=0; b<bm->K_num_cohorts; b++) {
        	bm->pSPageeat[speciesIndex][b][preyIndex] = values[b];
        }
    }
    printf("str = %s, speciesIndex = %d, preyIndex = %d\n", str, speciesIndex, preyIndex);


//    }
//
//	//TODO: Get rid of this.
//    if (strcmp(strPtr, "ZG") == 0) {
//        valueIndex = ZGageAGE_PREY_id;
//    } else if (strcmp(strPtr, "ZL") == 0) {
//        valueIndex = ZLageAGE_PREY_id;
//    } else if (strcmp(strPtr, "ZM") == 0) {
//        valueIndex = ZMageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BC") == 0) {
//        valueIndex = BCageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BD") == 0) {
//        valueIndex = BDageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BFS")  == 0) {
//        valueIndex = BFSageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BF") == 0) {
//        valueIndex = BFageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BG") == 0) {
//        valueIndex = BGageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BML") == 0) {
//        valueIndex = BMLageAGE_PREY_id;
//    } else if (strcmp(strPtr, "BM") == 0) {
//        valueIndex = BMageAGE_PREY_id;
//    }
//
//    readArray(&values, bm->K_num_cohorts, valueStr, fp, proportion_check, str);
//    for (b=0; b<bm->K_num_cohorts; b++) {
//        bm->pSPageeat[speciesIndex][b][valueIndex] = values[b];
//    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *	This function is called when a key is found in the input file that matches
 *	the tag FLAG_C_SPVERT.
 *
 *	The data key will be of the form "C_FPL".
 *
 *	The species index is set from the characters after the '_' character.
 *
 *****************************************************************************/
void spVERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char *speciesStr;
    FPTYPE *values = 0;
    int speciesIndex;
    int b;

    speciesStr = strchr(str, '_');
    speciesStr++;

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("spVERTFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    readArray(&values, bm->K_num_cohorts, valueStr, fp, no_checking, str);

    for (b=0; b<bm->K_num_cohorts; b++)
        bm->C_spVERT[speciesIndex][b] = values[b];

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *	This function is called when a key is found in the input file that matches
 *	the tag FLAG_MUM_SPVERT.
 *
 *	The data key will be of the form "mum_FPL".
 *
 *	The species index is set from the characters after the '_' character.
 *
 *****************************************************************************/
void mum_spVERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char	*speciesStr;
    FPTYPE	*values = 0;
    int		speciesIndex, b;

	//printf("str = %s\n", str);
    speciesStr = strchr(str, '_');
	if(speciesStr == NULL)
		quit("ERROR: Vertebrate growth rates data. Value String %s format is incorrect \n", str);

    speciesStr++;

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("mum_spVERTFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    readArray(&values, bm->K_num_cohorts, valueStr, fp, no_checking, str);
    for (b=0; b<bm->K_num_cohorts; b++)
        bm->mum_spVERT[speciesIndex][b] = values[b];

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *	This function is called when a key is found in the input file that matches
 *	the tag FLAG_FSPB.
 *
 *	The data key will be of the form "FSPB_FPL".
 *
 *	The species index is set from the characters after the '_' character.
 *
 *****************************************************************************/
void FSBSFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char	*speciesStr;
    FPTYPE	*values = 0;
    int		speciesIndex, b;

    speciesStr = strchr(str, '_');
    speciesStr++;

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("FSBSFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    readArray(&values, bm->K_num_cohorts, valueStr, fp, proportion_check, str);

    for (b=0; b<bm->K_num_cohorts; b++)
        bm->FSPB[speciesIndex][b] = values[b];

    // Free allocated memory
    free(values);
}

/**
 *	This function is called when a key is found in the input file that matches
 *	the tag FLAG_MS_SB.
 *	The data is read into the bm->mS array with the last index set to 0.
 *
 *	The data key will be of the form "mS_SBFPS".
 *
 *	The species index is set from the characters after the "mS_SB" string.
 *
 */
void msSBFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char *speciesStr;
    FPTYPE *values = 0;
    int speciesIndex, b;

    speciesStr = str + strlen("mS_SB");
    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("msSBFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    readArray(&values, 4, valueStr, fp, no_checking, str);
    for (b=0; b<4; b++)
        bm->mS[speciesIndex][b][0] = values[b];

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *	This function is called when a key is found in the input file that matches
 *	the tag FLAG_MS_FD.
 *	The data is read into the bm->mS array with the last index set to 1.
 *
 *	The data key will be of the form "mS_FDFPS".
 *
 *	The species index is set from the characters after the "mS_FD" string.
 *
 *****************************************************************************/
void msFDFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char *speciesStr;
    FPTYPE *values = 0;
    int speciesIndex, b;

    speciesStr = str + strlen("mS_FD");

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        quit("msFDFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
    }

    readArray(&values, 4, valueStr, fp, no_checking, str);
    for (b=0; b<4; b++) {
        bm->mS[speciesIndex][b][1] = values[b];
    }

    // Free allocated memory
    free(values);
}
/**************************************************************************//**
 *
 *	This function is called when a key is found that matches the tag FLAG_MIGIOBOX.
 *	Data is read into the MigIOBox array.
 *
 *	data keys will be of the format:
 *		"MigIOBox_FPLad", "MigIOBox_ZL", or "MigIOBox_FPLjuv",
 *
 *	If the key ends with "ad" or "juv" then the data is read into the adult_id and juv_id fields
 *	respectively. Else the values are read into the juv_id field.
 *
 *	The species index is found from the characters after the '_' ignoring the 'ad' and 'juv'
 *	string if present.
 *
 *
 *****************************************************************************/
void MigIOBoxFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char tempStr[50];
    char *strPtr, *speciesStr, *lastLetter;
    FPTYPE *values = 0;
    int speciesIndex, b, index = 0;
    int adultIndex = juv_id; // default value.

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
    lastLetter = speciesStr + strlen(speciesStr)-1;
    if (*lastLetter == '2') {
        index = 1;
        *lastLetter = '\0';
    } else if (*lastLetter == '3') {
        index = 2;
        *lastLetter = '\0';
    }
    /* Get the speciesIndex */
    speciesIndex = getFunctionalGroupIndex(bm, speciesStr);
	if(speciesIndex == -1)
		quit("MigIOBoxFunction - failed to find the species %s, original parameter = %s\n", speciesStr, str);

    readArray(&values, bm->nbox, valueStr, fp, proportion_check, str);
    for (b=0; b<bm->nbox; b++) {
        MigIOBox[b][index][adultIndex][speciesIndex] = values[b];
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *	\brief This function is called when a key is found in the input file that matches the following
 *	FLAG_MIGRATEIO tag.
 *
 *	The data keys will have the following format:
 *		"FPS_Migrate_Time", "jFPS_Migrate_Time", "jFPS_Migrate_Return", "FPS_Migrate_Return"
 *		"FPL_Migrate_Period",  "jFPL_Migrate_Period", "jFPO_ReturnStock", "jFPS_FSM"
 *
 *	Depending on the key value the appropriate parameter is set.
 *	If the following string is found in the key then the given parameter is used.
 *		String				Parameter
 *
 *		"Migrate_Time"		Time_id
 *		"Migrate_Return"	Return_id
 *		"Period"			Period_id
 *		"ReturnStock"		returnstock_id
 *		"FSMG"				FSMG_id
 *		"FSM"				FSM_id
 *
 *
 *	If the first letter is the key is a 'j' then the values are read into the
 *	juv_id field. Else they are read into the adult_id field.
 *
 *	The species index is found from the letters before the first '_' character.
 *****************************************************************************/
void migrateIOFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    FPTYPE *values = 0;
    int adultIndex, i, counter, speciesIndex;
    char speciesStr[50];
    char *strPtr;
    int migrationIDValue = -1;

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

    /* Get the speciesIndex */
    //speciesIndex = getMigrationSpeciesID(bm, strPtr);
    speciesIndex = getFunctionalGroupIndex(bm, strPtr);
	if(speciesIndex == -1)
		quit("migrateIOFunction - species index not found %s\n", strPtr);

    if (strstr(str, "Migrate_Time") != NULL) {
        migrationIDValue = Time_id;
    } else if (strstr(str, "Migrate_Return") != NULL) {
        migrationIDValue = Return_id;
    } else if (strstr(str, "Period") != NULL) {
        migrationIDValue = Period_id;
    } else if (strstr(str, "ReturnStock") != NULL) {
        migrationIDValue = returnstock_id;
    } else if (strstr(str, "FSMG") != NULL) {
        migrationIDValue = FSMG_id;
    } else if (strstr(str, "FSM") != NULL) {
        migrationIDValue = FSM_id;
    }

    if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS)
        counter = (int)(FunctGroupArray[speciesIndex].cohortSpeciesParams[adultIndex][num_migrate_id]);
    else
        counter = (int)(FunctGroupArray[speciesIndex].cohortSpeciesParams[0][num_migrate_id]);

    readArray(&values, counter, valueStr, fp, no_checking, str);
    for (i=0; i<counter; i++) {
        MigrateIO[speciesIndex][adultIndex][i][migrationIDValue] = values[i];
    }
    free(values);
}

/**************************************************************************//**
 *
 *	\brief This function is called when a key is found in the input file that matches the
 *	tag FLAG_RECRUIT_VDISTRIB. The values are then read into the recruit_vdistrib
 *	array.
 *
 *	The data key will be like "FPL_recruit_vdistrib".
 *	The species index is found from the characters before the first '_' character.
 *
 *****************************************************************************/
void recruit_vdistriFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char speciesStr[50];
    FPTYPE *values = 0;
    int speciesIndex, b;
    char *strPtr;

    strcpy(speciesStr, str);
    strPtr = strchr(speciesStr, '_');
    *strPtr = '\0';

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        quit("recruit_vdistriFunction - Failed to find a match for the species name %s, original paremeter = %s\n", speciesStr, str);
    }

    readArray(&values, bm->wcnz, valueStr, fp, proportion_check, str);
    for (b=0; b<bm->wcnz; b++) {
        recruit_vdistrib[b][speciesIndex] = values[b];
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 * \brief read data into the KMIGa_i array
 *
 *	Read data into the KMIGa_i from the input file. This function will be called when a key is found that
 *	matches the FLAG_KMIG tag.
 *
 *	The data key will be like "KMIGa_FPL", "KMIGa_FPLsn", or "KMIGa_FPLrn",
 *
 *	If the last two letters are "sn" or "rn" then the data is read into the SN_id and RN_id
 *	fields respectively. Else the data is read into the DEN_id field.
 *
 *	The species index is found from the characters after the '_' character.
 *
 *
 *****************************************************************************/
void KMIGa_Function(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char speciesStr[50];
    FPTYPE *values = 0;
    int speciesIndex, b;
    char *strPtr;
    int paramIndex = DEN_id;
    char strTemp[50];

    strcpy(strTemp, str);
    strPtr = strTemp + strlen(strTemp) - 2;

    // First get the param id.
    if (strcmp(strPtr, "sn") == 0) {
        paramIndex = SN_id;
        *strPtr = '\0';
    } else if (strcmp(strPtr, "rn") == 0) {
        paramIndex = RN_id;
        *strPtr = '\0';
    }

    sscanf(strTemp, "KMIGa_%s", speciesStr);

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        quit("KMIGa_Function - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
    }

    readArray(&values, bm->K_num_cohorts, valueStr, fp, no_checking, str);
    for (b=0; b<bm->K_num_cohorts; b++) {
        KMIGa_i[speciesIndex][b][paramIndex] = values[b];
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *	\brief Read the data from parameters in the input file that match the FLAG_HABITAT tag.
 *	Data is read into the bm->HABITATlike array.
 *
 *	The species is determined from the key string, as is it the values are for
 *	adult, juv or both.
 *
 *	The data keys will like 'juv_habitat_CEP', 'ad_habitat_CEP' or 'habitat_BFS'.
 *
 *****************************************************************************/
void habitatFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char	*speciesStr, *temp;
    FPTYPE	*values = 0;
    int		speciesIndex, b, adultIndex = -1;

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

    speciesIndex = getGuildSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        speciesIndex = getSpeciesIndex(bm, speciesStr);
        if (speciesIndex == -1) {
            quit("habitatFunction - Failed to find a match for the species name %s, original parameter = %s \n", speciesStr, str);
        }
    }

    readArray(&values, bm->K_num_cover_types, valueStr, fp, binary_check, str);
    for (b=0; b<bm->K_num_cover_types; b++) {
        if (adultIndex == -1) {
            bm->HABITATlike[speciesIndex][0][b] = (int)(values[b]);
            bm->HABITATlike[speciesIndex][1][b] = (int)(values[b]);
        } else {
            bm->HABITATlike[speciesIndex][adultIndex][b] = (int)(values[b]);
        }
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *
 *	\brief Routine to readin the pre-existing age distributions from the
 *	biol.prm file. This can't be done in the initial read as the number of
 *	stocks per group isn't finalised at that point.
 *
 *****************************************************************************/
void popratioStockFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    int ageIndex, vertIndex, speciesIndex, b, counter;
    char *lastLetter;
    FPTYPE *values = 0;
    FPTYPE stock_id;
    char speciesStr[50];
    int i;
    char tempStr[50];

    // Only read in the data if the ratios are to be read.
    if (readin_popratio) {

        strcpy(tempStr, str);
        lastLetter = tempStr + strlen(tempStr)-1;
        ageIndex = atoi(lastLetter);

        tempStr[strlen(tempStr) - strlen("popratioStock")-1] = '\0';
        vertIndex = atoi(tempStr);

        // Get the species string section of the string.
        for (i = 0; isalpha(tempStr[i]); i++) {
            speciesStr[i] = tempStr[i];
        }
        speciesStr[i] = '\0';
        vertIndex = atoi(tempStr + i);

        speciesIndex = getSpeciesIndex(bm, speciesStr);
        if (speciesIndex == -1) {
            quit("popratioStockFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
        }

        stock_id = FunctGroupArray[speciesIndex].speciesParams[numstock_id];

        if (stock_id >= ageIndex) {
            counter = (int)(FunctGroupArray[speciesIndex].speciesParams[AgeClassSize_id]);

            readArray(&values, counter, valueStr, fp, proportion_check, str);

            for (b=0; b<counter; b++)
                readinpopratio[ageIndex-1][speciesIndex][vertIndex-1][b] = values[b];

            // Free allocated memory
            free(values);
        }
    }
}

/**************************************************************************//**
 *
 *
 *
 *****************************************************************************/
void KDENRFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char	*speciesStr;
    FPTYPE	*values = 0;
    int		speciesIndex, b, mstock;
    FPTYPE	sum = 0;

    if (strcmp(str, "KDENR_CEP") == 0)
        return;

    if (strcmp(str, "KDENR_PWN") == 0)
        return;

    speciesStr = strchr(str, '_');
    speciesStr++;

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        speciesIndex = getGuildSpeciesIndex(bm, speciesStr);
        if (speciesIndex == -1)
            quit("KDENRFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
    }

    mstock = (int)FunctGroupArray[speciesIndex].speciesParams[numstock_id];
    readArray(&values, mstock, valueStr, fp, no_checking, str);

    for (b=0; b<mstock; b++) {
        KDENR[speciesIndex][b] = values[b];
        sum = sum + values[b];
    }
    FunctGroupArray[speciesIndex].speciesParams[KDENR_id] = sum;

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *
 *
 *
 *****************************************************************************/
void pSTOCKFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char	*speciesStr;
    FPTYPE	*values = 0;
    int		speciesIndex, b, mstock, juvIndex = adult_id;

    speciesStr = strchr(str, '_');
    speciesStr++;

    // Check to see if this is a juv value.
    if (*speciesStr == 'j') {
        juvIndex = juv_id;
        speciesStr++;
    }

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1) {
        quit("pSTOCKFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
    }

    mstock = (int)FunctGroupArray[speciesIndex].speciesParams[numstock_id];
    readArray(&values, mstock, valueStr, fp, no_checking, str);

    for (b=0; b<mstock; b++) {
        pSTOCK[speciesIndex][b][juvIndex] = values[b];
    }

    // Free allocated memory
    free(values);
}

/**************************************************************************//**
 *
 *
 *
 *****************************************************************************/
void recSTOCKFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp) {
    char	*speciesStr;
    FPTYPE	*values = 0;
    int		speciesIndex, b, mstock;

    speciesStr = strchr(str, '_');
    speciesStr++;

    speciesIndex = getSpeciesIndex(bm, speciesStr);
    if (speciesIndex == -1)
        quit("recSTOCKFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);

    mstock = (int)FunctGroupArray[speciesIndex].speciesParams[numstock_id];
    readArray(&values, mstock, valueStr, fp, no_checking, str);

    for (b=0; b<mstock; b++)
        recSTOCK[speciesIndex][b] = values[b];

    // Free allocated memory
    free(values);
}
