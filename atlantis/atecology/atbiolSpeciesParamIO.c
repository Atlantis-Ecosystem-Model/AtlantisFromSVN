/*******************************************************************//**
\file
\brief Functions to load the functional group parameters from the biology input file.
\ingroup atecology

    File:			atbiolParamIO.c

    Purpose:        Functions to load parameters from the biology input file.


    Revisions:      20/05/2008 Bec Gorton

					Changed the buflen from 200 to 500 to allow for Issacs input file to be read.
					Also ignoring lines that start with a digit or ).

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
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

int numSpeciesParams = 68;
SpeciesParamStruct speciesParamStructArray[68] = {
//	{"FLAG_FUNCTIONAL",				flag_id},
//    {"FLAG_PREFERRED_LOCATION_TREND",	flagdem_id},
//    {"FLAG_PLANKTIVORE",			flagplankfish_id},
//    {"FLAG_ISBIRD",					isbird_id},
//    {"FLAG_ISSHARK",				isshark_id},
//    {"FLAG_ISMAMMAL",				ismammal_id},
//    {"FLAG_BEARLIVE",				flagbearlive_id},
//    {"FLAG_FEED_WHILE_SPAWN",		feed_while_spawn_id},
//    {"FLAG_TEMPSENSITIVE",			flagtempsensitive_id},	//9
//    {"FLAG_MOTHER",					flagmother_id},
//    {"FLAG_RECRUIT",				flagrecruit_id},
//    {"FLAG_RECPEAK",				flagrecpeak_id},
//    {"FLAG_LOCALRECRUIT",			flaglocalrecruit_id},
//    {"FLAG_Q10EFF",					flagq10eff_id},
//    {"FLAG_PREDCASE",				predcase_id},
//    {"FLAG_RECOVERSTART",			recover_start_id},
//    {"FLAG_RECRUIT_PERIOD",         Recruit_Period_id},
//    {"FLAG_SEPERATE",				flagseperate_id},	//18
//    {"FLAG_HABITATDEPENDENT",		habitat_dependent_id},	//19
//    {"FLAG_DEPEND_MOVE",			ddepend_move_id},
//    {"FLAG_RECRUIT_TIME",           Recruit_Time_id},
//    {"FLAG_SPAWN_PERIOD",			spawn_period_id},
//    {"FLAG_AGE_MAT",				age_mat_id},
//    {"FLAG_CATCHEATE",				catcheater_id},	//25
//    {"FLAG_ACTIVE",					flagactive_id},
//    {"FLAG_VLA_T15",				vla_T15_id},		//28
//    {"FLAG_KCOV_JUV",				Kcov_juv_id},
//    {"FLAG_BCOV_JUV",				Bcov_juv_id},
//    {"FLAG_KCOV_AD",				Kcov_ad_id},
//    {"FLAG_BCOV_AD",				Bcov_ad_id}	,
//    {"FLAG_KL",						KL_id},
//    {"FLAG_KU",						KU_id},
//	{"FLAG_KUP",					KUP_id},
//	{"FLAG_KLP",					KLP_id},
//	{"FLAG_KDEP",					KDEP_id},
//    {"FLAG_KWSR",					KWSR_id},
//    {"FLAG_KWRR",					KWRR_id},
//    {"FLAG_RECOVER_MULT",			recover_mult_id},
//    {"FLAG_BHBETA",					BHbeta_id},
//    {"FLAG_BHALPHA",				BHalpha_id},
//    {"FLAG_RBETA",					Rbeta_id},
//    {"FLAG_RALPHA",					Ralpha_id},
//    {"FLAG_PP",						PP_id},
//    {"FLAG_HTA",					hta_id},
//    {"FLAG_HTB",					htb_id},
//    {"FLAG_PR",						pR_id},
//    {"FLAG_LI_A",					li_a_id},
//    {"FLAG_LI_B",					li_b_id},
//    {"FLAG_KA",						KA_id},
//    {"FLAG_KB",						KB_id},
//    {"FLAG_KSPA",					KSPA_id},
//    {"FLAG_FSP",					FSP_id},
//    {"FLAG_VLB",					vlb_id},	//52
//    {"FLAG_MAX_MOVE_TEMP",			max_move_temp_id},
//    {"FLAG_MIN_MOVE_TEMP",			min_move_temp_id},
//    {"FLAG_LOG_MULT",				log_mult_id},
//    {"FLAG_MIN_SPAWN_TEMP",			min_spawn_temp_id},
//    {"FLAG_MAX_SPAWN_TEMP",			max_spawn_temp_id},
//    {"FLAG_AGECLASSSIZE",			AgeClassSize_id},	//58
//    {"FLAG_E",						E1_id},
//    {"FLAG_EPLANT",					E2_id},
//    {"FLAG_EDL",					E3_id},
//    {"FLAG_EDR",					E4_id},
//    {"FLAG_FDM",					FDMort_id},
//    {"FLAG_FDG",					FDG_id},	//64
//    {"FLAG_SPEED",					Speed_id}, //69
//	{"FLAG_FDGDL",					FDGDL_id}, //70
//	{"FLAG_FDGDR",					FDGDR_id} //71
		{"FLAG_FUNCTIONAL",flag_id,binary_check,1},
			{"FLAG_PREFERRED_LOCATION_TREND",flagdem_id,binary_check,1},
			{"FLAG_PLANKTIVORE",flagplankfish_id,binary_check,1},
			{"FLAG_ISBIRD",isbird_id,binary_check,1},
			{"FLAG_ISSHARK",isshark_id,binary_check,1},
			{"FLAG_ISMAMMAL",ismammal_id,binary_check,1},
			{"FLAG_BEARLIVE",flagbearlive_id,binary_check,1},
			{"FLAG_FEED_WHILE_SPAWN",feed_while_spawn_id,binary_check,1},
			{"FLAG_TEMPSENSITIVE",flagtempsensitive_id,binary_check,1},
			{"FLAG_MOTHER",flagmother_id,integer_check,1},
			{"FLAG_RECRUIT",flagrecruit_id,integer_check,1},
			{"FLAG_RECPEAK",flagrecpeak_id,integer_check,1},
			{"FLAG_LOCALRECRUIT",flaglocalrecruit_id,integer_check,1},
			{"FLAG_Q10EFF",flagq10eff_id,integer_check,1},
			{"FLAG_PREDCASE",predcase_id,integer_check,1},
			{"FLAG_RECOVERSTART",recover_start_id,integer_check,1},
			{"FLAG_RECRUIT_PERIOD",Recruit_Period_id,integer_check,1},
			{"FLAG_SEPERATE",flagseperate_id,integer_check,1},
			{"FLAG_HABITATDEPENDENT",habitat_dependent_id,binary_check,1},
			{"FLAG_DEPEND_MOVE",ddepend_move_id,integer_check,1},
			{"FLAG_RECRUIT_TIME",   Recruit_Time_id,integer_check,1},
			{"FLAG_SPAWN_PERIOD",spawn_period_id,integer_check,1},
			{"FLAG_AGE_MAT",age_mat_id,integer_check,1},
			{"FLAG_CATCHEATE",catcheater_id,integer_check,1},
			{"FLAG_ACTIVE",flagactive_id,integer_check,1},
			{"FLAG_VLA_T15",vla_T15_id,no_checking,1},
			{"FLAG_KCOV_JUV",Kcov_juv_id,no_checking,1},
			{"FLAG_BCOV_JUV",Bcov_juv_id,no_checking,1},
			{"FLAG_KCOV_AD",Kcov_ad_id,no_checking,1},
			{"FLAG_BCOV_AD",Bcov_ad_id,no_checking,1},
			{"FLAG_KL",KL_id,no_checking,1},
			{"FLAG_KU",KU_id,no_checking,1},
			{"FLAG_KUP",KUP_id,no_checking,1},
			{"FLAG_KLP",KLP_id,no_checking,1},
			{"FLAG_KDEP",KDEP_id,no_checking,1},
			{"FLAG_KWSR",KWSR_id,no_checking,1},
			{"FLAG_KWRR",KWRR_id,no_checking,1},
			{"FLAG_RECOVER_MULT",recover_mult_id,no_checking,1},
			{"FLAG_BHBETA",BHbeta_id,no_checking,1},
			{"FLAG_BHALPHA",BHalpha_id,no_checking,1},
			{"FLAG_RBETA",Rbeta_id,no_checking,1},
			{"FLAG_RALPHA",Ralpha_id,no_checking,1},
			{"FLAG_PP",PP_id,no_checking,1},
			{"FLAG_HTA",hta_id,no_checking,1},
			{"FLAG_HTB",htb_id,no_checking,1},
			{"FLAG_PR",pR_id,no_checking,1},
			{"FLAG_LI_A",li_a_id,no_checking,1},
			{"FLAG_LI_B",li_b_id,no_checking,1},
			{"FLAG_KA",KA_id,no_checking,1},
			{"FLAG_KB",KB_id,no_checking,1},
			{"FLAG_KSPA",KSPA_id,no_checking,1},
			{"FLAG_FSP",FSP_id,no_checking,1},
			{"FLAG_VLB",vlb_id,no_checking,1},
			{"FLAG_MAX_MOVE_TEMP",max_move_temp_id,no_checking,1},
			{"FLAG_MIN_MOVE_TEMP",min_move_temp_id,no_checking,1},
			{"FLAG_LOG_MULT",log_mult_id,no_checking,1},
			{"FLAG_MIN_SPAWN_TEMP",min_spawn_temp_id,no_checking,1},
			{"FLAG_MAX_SPAWN_TEMP",max_spawn_temp_id,no_checking,1},
			{"FLAG_AGECLASSSIZE",AgeClassSize_id,no_checking,1},
			{"FLAG_E",E1_id,no_checking,1},
			{"FLAG_EPLANT",E2_id,no_checking,1},
			{"FLAG_EDL",E3_id,no_checking,1},
			{"FLAG_EDR",E4_id,no_checking,1},
			{"FLAG_FDM",FDMort_id,no_checking,1},
			{"FLAG_FDG",FDG_id,no_checking,1},
			{"FLAG_SPEED",Speed_id,no_checking,3600},
			{"FLAG_FDGDL",FDGDL_id,no_checking,1},
			{"FLAG_FDGDR",FDGDR_id,no_checking,1}


};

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
int numCohortSpeciesParams = 7;
SpeciesParamStruct cohortSpeciesParamStructArray[7] = {

    {"FLAG_MQ_T15",                mQ_T15_id},
    {"FLAG_ML_T15",                 mL_T15_id},
    {"FLAG_JMQ_T15",               jmQ_T15_id},
    {"FLAG_JML_T15",                jmL_T15_id},
    {"FLAG_MIGRATE",               num_migrate_id},
    {"FLAG_TIME_SPAWN",         Time_Spawn_id},
    {"FLAG_TIME_AGE",             Time_Age_id},


};

void initialiseSpeciesParams(MSEBoxModel *bm, FILE *llogfp)
{
	int i;
	for(i = 0;i < bm->K_num_tot_sp; i++){
		FunctGroupArray[i].speciesParams[feed_while_spawn_id] = 1;
	}

}

double getSpeciesNodeValue(xmlDocPtr doc, int paramID, int guild, SpeciesParamStruct *paramStruct){

	char *valueStr;
	double value;
	char xpath[100];
	xmlXPathObjectPtr node;

	sprintf(xpath, "/AtlantisBiology/%s/%s", paramStruct[paramID].tag, FunctGroupArray[guild].groupCode);

	//printf("xpath = %s\n",xpath);
	node = execute_xpath_expression(doc, xpath, NULL);

	if(node->nodesetval->nodeNr > 0)
		valueStr = xmlNodeGetContent(node->nodesetval->nodeTab[0]);
	else
		quit("ERROR: %s not found\n", xpath);


	value = atof ( valueStr );
	value = value / paramStruct[paramID].divider;
	valueCheck(valueStr, value, paramStruct[paramID].checkType);

	return value;
}

void readSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc){
	int paramID;
	int guild;
	int index;


	for(index = 0; index < numSpeciesParams; index++){
		paramID = speciesParamStructArray[index].paramID;
		
		if(paramID == KLP_id  || paramID == KDEP_id)
			continue;
		printf("Read species parameters %s\n", speciesParamStructArray[index].tag);
		switch(paramID){
			case catcheater_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(guild == PIN_id || guild == WHS_id || guild == WHT_id)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;
			/* Deal with all the vertebrate only params first */
			case flagplankfish_id:
			case isbird_id:
			case isshark_id:
			case ismammal_id:
			case flagbearlive_id:
			case flagmother_id:
			case flagrecpeak_id:
			case flaglocalrecruit_id:
			case flagq10eff_id:
			case recover_start_id:
			case Recruit_Period_id:
			case habitat_dependent_id:
			case Recruit_Time_id:
			case age_mat_id:			
			case vla_T15_id:
			case Kcov_juv_id:
			case Bcov_juv_id:
			case Kcov_ad_id:
			case Bcov_ad_id:
			case KWSR_id:
			case KWRR_id:
			case recover_mult_id:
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
			case max_move_temp_id:
			case min_move_temp_id:
			case min_spawn_temp_id:
			case max_spawn_temp_id:
			case AgeClassSize_id:
			case Speed_id:
			case E2_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(FunctGroupArray[guild].isVertebrate == TRUE)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;

			/* Vertebrates and age structured biomass groups */
			case feed_while_spawn_id:
			case flagtempsensitive_id:
			case flagrecruit_id:
			case spawn_period_id:
			case BHbeta_id:
			case BHalpha_id:
			case Rbeta_id:
			case Ralpha_id:
			case PP_id:
			case log_mult_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;

			/* All functional groups */
			case flag_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(strlen(FunctGroupArray[guild].name) > 0)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);

				break;
				
			case flagdem_id:
			case flagactive_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(strlen(FunctGroupArray[guild].name) > 0 && FunctGroupArray[guild].invert_type != REF_DET 
						&& FunctGroupArray[guild].invert_type != LAB_DET 
						&& FunctGroupArray[guild].invert_type != PHYTOBEN
						&& FunctGroupArray[guild].invert_type != LG_PHY
						&& FunctGroupArray[guild].invert_type != SM_PHY)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);

				break;
			/* Consumers */
			case predcase_id:				
			case KL_id:
			case KU_id:
			case KDEP_id:
			case FDMort_id:
			case FDG_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(FunctGroupArray[guild].isPredator == TRUE)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;

			/* Invert consumers */
			case E1_id:
			
			case E3_id:
			case E4_id:
			case KLP_id:
			case FDGDL_id:
			case FDGDR_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(FunctGroupArray[guild].isPredator == TRUE && FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].groupType == BIOMASS)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;

			case ddepend_move_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(FunctGroupArray[guild].sp_geo_move == TRUE)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;


			/* Age structured biomass only */
			case flagseperate_id:
				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
					if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
				break;
		}
	}
}
/**
 *	\brief This function is used to load data into the bm->SP_prms array from
 *	the biology input file.
 *
 *
 *	@param bm		A pointer the the MSEBoxModel structure
 *	@param inputFP  A pointer to the biology input file.
 *	@param paramID	The index of the species parameter. This is the index into the
 *	bm->SP_prms where the read data should be stored.
 *	@param tag		A pointer to the tag string that is used to indicate the start of the
 *	data in the input file.
 *
 */

void ecol_readSpeciesParam ( MSEBoxModel *bm, FILE *inputFP, int paramID, char *tag ) {
    FPTYPE  numsechr = 3600.0;		/* number of seconds in a hour */
    char    *speciesStr = NULL;
    int     speciesIndex;
    int		checkValue = 0;				/* The type of check that will be used to check each data value */
    int	    buflen = 500;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valueStr;
    FPTYPE  value;
    char	strPtr[50];
    FPTYPE	divider = 1.0;			/* The divider value. Each data value is divided by this value
									Most of the time this value will be 1.0 but some species parameters
									are divider after they are loaded.
									*/

	printf("Read species paramer - reading in %s\n", tag);
    // Clear the check array.
    Init1DArrayInt(checkFlags, bm->K_num_tot_sp, FALSE);

    // Go to the start of the file.
    fseek(inputFP, 0L, 0);

    while (skipToKeyEndNoRewind ( inputFP, tag ) != 0) {
        // Skip the rest of the line.
        fgets ( buf, buflen, inputFP );

        // Now deal with each line.
        while ( fgets ( buf, buflen, inputFP ) != NULL ) {
            if ( strstr ( buf, "TAG_END" ) != NULL )
                break;

			//printf("buf = '%s'\n", buf);
            ch = buf[0];

            if ( (
                        ch == '#' ) || ( ch == ' ' ) ||
                    ( ch == '\n' ) || ( ch == '\t' ) || (ch == '(')
					|| isdigit(ch)
				)
                continue;


            // Get the first token in the line.
            varStr = strtok ( buf, seps );

			//printf("varStr = %s\n", varStr);
            /* Get the next token. */
            valueStr = strtok ( NULL, seps );

            /* Get the speciesName. */
            switch ( paramID ) {
            case flag_id:
            case flagdem_id:
            case flagplankfish_id:
            case isbird_id:
            case isshark_id:
            case ismammal_id:
            case flagbearlive_id:
            case feed_while_spawn_id:
            case flagtempsensitive_id:

                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = binary_check;
                break;

            case flagmother_id:
            case flagrecruit_id:
            case flagrecpeak_id:
            case flaglocalrecruit_id:
            case flagq10eff_id:
            case predcase_id:
            case recover_start_id:
            case Recruit_Period_id:
            case flagseperate_id:
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = integer_check;
                break;

            case habitat_dependent_id:
                /* Note the different order of the sprintf - this is intentional. These
                 * parameters have the format "FPS_habdepend"
				 */

                strcpy(strPtr, varStr);
                (*strchr(strPtr, '_')) = '\0';
                speciesStr = strPtr;
                checkValue = binary_check;
                break;

            case ddepend_move_id:
            case Recruit_Time_id:
            case spawn_period_id:
            case age_mat_id:
            case catcheater_id:
                strcpy(strPtr, varStr);
                (*strchr(strPtr, '_')) = '\0';
                speciesStr = strPtr;
                checkValue = integer_check;
                break;

            case flagactive_id:
                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("flag");
                (*strstr(speciesStr, "day")) = '\0';

                checkValue = integer_check;
                break;

            case vla_T15_id:
                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("vla_");
                (*strstr(speciesStr, "_T15")) = '\0';

                checkValue = no_checking;
                break;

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
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = no_checking;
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
                checkValue = no_checking;
                break;

            case E1_id:
            case E2_id:
            case E3_id:
            case E4_id:
            case FDMort_id:
            case FDG_id:
			case FDGDL_id:
			case FDGDR_id:
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = proportion_check;
                break;

            case Speed_id:
                speciesStr = varStr + strlen ("Speed_");
                checkValue = no_checking;
                divider = numsechr;

                break;

            default:
                quit("paramID not found = %d\n", paramID);

            }

            // Get the speciesIndex;
            speciesIndex = getSpeciesIndex ( bm, speciesStr );
            if ( speciesIndex == -1 )
                speciesIndex = getGuildSpeciesIndex ( bm, speciesStr );

			if(speciesIndex == -1)
				quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s, paramName = %s\n", speciesStr, varStr, tag, paramStrings[paramID]);

            value = atof ( valueStr );
            value = value / divider;
            valueCheck(varStr, value, checkValue);

            // finally set the value.
            FunctGroupArray[speciesIndex].speciesParams[paramID] = value;
            //printf("FunctGroupArray[%d].speciesParams[%d] = %e\n",speciesIndex, paramID, FunctGroupArray[speciesIndex].speciesParams[paramID]);

            // Check that we have found this data chunk.
            checkFlags[speciesIndex] = TRUE;
        }
    }

    // Check that the data was loaded for this parameter.
    if (paramID == flagmother_id)
        for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++)
            if (checkFlags[speciesIndex] == FALSE)
                quit("atbiolsetup failed to load the flagmother parameter for the %s species\n", bm->spNAME[speciesIndex]);

}


void ecol_readCohortSpeciesParam ( MSEBoxModel *bm, FILE *inputFP, int paramID, char *tag ) {
   // double  numsechr = 3600.0;      /* number of seconds in a hour */
    double  numsec = 86400.0;       /* number of seconds in a day */
    char    *speciesStr = NULL;
    int     speciesIndex;
    int     checkValue = 0;             /* The type of check that will be used to check each data value */
    int     buflen = 500;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valueStr;
    int     cohort;
    double  value;
    char    strPtr[50];
    double  divider = 1.0;          /* The divider value. Each data value is divided by this value
                                                    Most of the time this value will be 1.0 but some species parameters
                                                    are divider after they are loaded.
                                                  */

    printf("Read cohort species paramer - reading in %s\n", tag);

    // Clear the check array.
    Init1DArrayInt(checkFlags, bm->K_num_tot_sp, FALSE);

    // Go to the start of the file.
    fseek(inputFP, 0L, 0);

    while (skipToKeyEndNoRewind ( inputFP, tag ) != 0) {
        // Skip the rest of the line.
        fgets ( buf, buflen, inputFP );

        // Now deal with each line.
        while ( fgets ( buf, buflen, inputFP ) != NULL ) {
            if ( strstr ( buf, "TAG_END" ) != NULL )
                break;

           // printf("buf = '%s'\n", buf);
            ch = buf[0];

            if ( (
                        ch == '#' ) || ( ch == ' ' ) ||
                    ( ch == '\n' ) || ( ch == '\t' ) || (ch == '(')
                    || isdigit(ch)
                )
                continue;


            // Get the first token in the line.
            varStr = strtok ( buf, seps );

            //printf("varStr = %s\n", varStr);
            /* Get the next token. */
            valueStr = strtok ( NULL, seps );

            /* Assume all the values are adult unless a 'j' is found*/
            cohort = -1;

            /* Get the speciesName. */
            switch ( paramID ) {

             case Time_Spawn_id:

                strcpy(strPtr, varStr);
                (*strchr(strPtr, '_')) = '\0';
                speciesStr = strPtr;
                checkValue = integer_check;
                break;

            case num_migrate_id:
                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("flag");

                if(speciesStr[0] == 'j'){
                    cohort = juv_id;
                    speciesStr++;
                }

                (*strstr(speciesStr, "Migrate")) = '\0';
                checkValue = integer_check;
                break;

            case vla_T15_id:
                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("vla_");
                 if(speciesStr[0] == 'j'){
                    cohort = juv_id;
                    speciesStr++;
                 }
                (*strstr(speciesStr, "_T15")) = '\0';

                checkValue = no_checking;
                break;

            case mL_T15_id:
            case mQ_T15_id:
                speciesStr = varStr +  strlen("mL_");

                 if(speciesStr[0] == 'j'){
                    cohort = juv_id;
                    speciesStr++;
                 }

                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;   // Data values are divided by the numsec value.
                break;

            case jmL_T15_id:
            case jmQ_T15_id:
                speciesStr = varStr +  strlen("jmL_");
                if(speciesStr[0] == 'j'){
                    cohort = juv_id;
                    speciesStr++;
                 }
                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;   // Data values are divided by the numsec value.
                break;

            default:
                quit("paramID not found = %d\n", paramID);

            }

            // Get the speciesIndex;
            speciesIndex = getSpeciesIndex ( bm, speciesStr );
            if ( speciesIndex == -1 )
                speciesIndex = getGuildSpeciesIndex ( bm, speciesStr );

            /* Now we know what type of group it is. Check to see if a cohort should have been found */
            if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS){
                if(cohort == -1)
                    cohort = adult_id;
            }
            else
            {
                cohort = 0;
            }
            if(speciesIndex == -1)
                quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s\n", speciesStr, varStr, tag);

            value = atof ( valueStr );
            value = value / divider;
            valueCheck(varStr, value, checkValue);

            // finally set the value.
            FunctGroupArray[speciesIndex].cohortSpeciesParams[cohort][paramID] = value;

           	// Check that we have found this data chunk.
            checkFlags[speciesIndex] = TRUE;
        }
    }

    // Check that the data was loaded for this parameter.
    if (paramID == flagmother_id)
        for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++)
            if (checkFlags[speciesIndex] == FALSE)
                quit("atbiolsetup failed to load the flagmother parameter for the %s species\n", bm->spNAME[speciesIndex]);

}
