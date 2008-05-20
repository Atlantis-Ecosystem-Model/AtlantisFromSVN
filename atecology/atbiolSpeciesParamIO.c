/*******************************************************************//**
/file 
/brief Functions to load parameters from the biology input file.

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
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include "atbiology.h"
#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#include "atbiolParamIO.h"

int numSpeciesParams = 69;
SpeciesParamStruct speciesParamStructArray[69] = {
    {"FUNCTIONAL_FLAG",				flag_id},
    {"PREFERRED_LOCATION_TREND",	flagdem_id},
    {"PLANKTIVORE_FLAG",			flagplankfish_id},
    {"ISBIRD_FLAG",					isbird_id},
    {"ISSHARK_FLAG",				isshark_id},
    {"ISMAMMAL_FLAG",				ismammal_id},
    {"FLAGBEARLIVE_FLAG",			flagbearlive_id},
    {"FEED_WHILE_SPAWN_FLAG",		feed_while_spawn_id},
    {"FLAGTEMPSENSITIVE",			flagtempsensitive_id},	//9

    {"FLAGMOTHER",					flagmother_id},
    {"FLAGRECRUIT",					flagrecruit_id},
    {"FLAGRECPEAK",					flagrecpeak_id},
    {"FLAGLOCALRECRUIT",			flaglocalrecruit_id},
    {"FLAGQ10EFF",					flagq10eff_id},
    {"FLAGPREDCASE",				predcase_id},
    {"FLAGRECOVERSTART",			recover_start_id},
    {"FLAGRECRUIT_PERIOD",			Recruit_Period_id},
    {"FLAGSEPERATE",				flagseperate_id},	//18
    {"FLAGHABITATDEPENDENT",		habitat_dependent_id},	//19

    {"FLAG_DEPEND_MOVE",			ddepend_move_id},
    {"FLAG_RECRUIT_TIME",			Recruit_Time_id},
    {"FLAG_TIME_SPAWN",				Time_Spawn_id},
    {"FLAG_SPAWN_PERIOD",			spawn_period_id},
    {"FLAG_AGE_MAT",				age_mat_id},
    {"FLAG_CATCHEATE",				catcheater_id},	//25

    {"FLAG_ACTIVE",					flagactive_id},
    {"FLAG_MIGRATE",				num_migrate_id},
    {"FLAG_VLA_T15",				vla_T15_id},		//28

    {"FLAG_KCOV_JUV",				Kcov_juv_id},
    {"FLAG_BCOV_JUV",				Bcov_juv_id},
    {"FLAG_KCOV_AD",				Kcov_ad_id},
    {"FLAG_BCOV_AD",				Bcov_ad_id}	,
    {"FLAG_KL",						KL_id},
    {"FLAG_KU",						KU_id},
    {"FLAG_KWSR",					KWSR_id},
    {"FLAG_KWRR",					KWRR_id},
    {"FLAG_RECOVER_MULT",			recover_mult_id},
    {"FLAG_BHBETA",					BHbeta_id},
    {"FLAG_BHALPHA",				BHalpha_id},
    {"FLAG_RBETA",					Rbeta_id},
    {"FLAG_RALPHA",					Ralpha_id},
    {"FLAG_PP",						PP_id},
    {"FLAG_HTA",					hta_id},
    {"FLAG_HTB",					htb_id},
    {"FLAG_PR",						pR_id},
    {"FLAG_LI_A",					li_a_id},
    {"FLAG_LI_B",					li_b_id},
    {"FLAG_KA",						KA_id},
    {"FLAG_KB",						KB_id},
    {"FLAG_KSPA",					KSPA_id},
    {"FLAG_FSP",					FSP_id},
    {"FLAG_VLB",					vlb_id},	//52

    {"FLAG_MAX_MOVE_TEMP",			max_move_temp_id},
    {"FLAG_MIN_MOVE_TEMP",			min_move_temp_id},
    {"FLAG_LOG_MULT",				log_mult_id},
    {"FLAG_MIN_SPAWN_TEMP",			min_spawn_temp_id},
    {"FLAG_MAX_SPAWN_TEMP",			max_spawn_temp_id},
    {"FLAG_AGECLASSSIZE",			AgeClassSize_id},	//58

    {"FLAG_E",						E1_id},
    {"FLAG_EPLANT",					E2_id},
    {"FLAG_EDL",					E3_id},
    {"FLAG_EDR",					E4_id},
    {"FLAG_FDM",					FDMort_id},
    {"FLAG_FDG",					FDG_id},	//64

    {"FLAG_ML_T15",					mL_T15_id},
    {"FLAG_JML_T15",				jmL_T15_id},
    {"FLAG_MQ_T15",					mQ_T15_id},
    {"FLAG_JMQ_T15",				jmQ_T15_id}, //68

    {"FLAG_SPEED",					Speed_id} //69

};

/**
 *	This function is used to load data into the bm->SP_prms array from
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
    double  numsechr = 3600.0;		/* number of seconds in a hour */
    double  numsec = 86400.0;		/* number of seconds in a day */
    char    *speciesStr = NULL;
    int     speciesIndex;
    int		checkValue = 0;				/* The type of check that will be used to check each data value */
    int	    buflen = 500;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valueStr;
    double  value;
    char	strPtr[50];
    double	divider = 1.0;			/* The divider value. Each data value is divided by this value
									Most of the time this value will be 1.0 but some species parameters
									are divider after they are loaded.
									*/

	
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

            ch = buf[0];

            if ( (
                        ch == '#' ) || ( ch == ' ' ) ||
                    ( ch == '\n' ) || ( ch == '\t' ) || (ch == '(')
					|| isdigit(ch)	
				)
                continue;

            // Get the first token in the line.
            varStr = strtok ( buf, seps );		

            // Get the next token.
            valueStr = strtok ( NULL, seps );

			//if(verbose)
			//	printf("%s - varStr = %s, valueStr = %s\n", tag, varStr, valueStr);

            // Get the speciesName.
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
                // Note the different order of the sprintf - this is intentional. These
                // parameters have the format "FPS_habdepend"

                strcpy(strPtr, varStr);
                (*strchr(strPtr, '_')) = '\0';
                speciesStr = strPtr;
                checkValue = binary_check;
                break;

            case ddepend_move_id:
            case Recruit_Time_id:
            case Time_Spawn_id:
            case spawn_period_id:
            case age_mat_id:
            case catcheater_id:

                // Note the different order of the sprintf - this is intentional. These
                // parameters have the format "FPS_habdepend"
                strcpy(strPtr, varStr);
                (*strchr(strPtr, '_')) = '\0';
                speciesStr = strPtr;
                checkValue = integer_check;
                break;

            case flagactive_id:
                // Note the different str composition.
                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("flag");
                (*strstr(speciesStr, "day")) = '\0';

                checkValue = integer_check;
                break;

            case num_migrate_id:
                // Note the different str composition.
                //sprintf(str, "flag%sMigrate", bm->spNAME[speciesIndex]);

                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("flag");
                (*strstr(speciesStr, "Migrate")) = '\0';
                checkValue = integer_check;
                break;

            case vla_T15_id:
                // Note the different str composition.
                //sprintf(str, "vla_%s_T15", bm->spNAME[speciesIndex]);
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

                // Note the different str composition.
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = no_checking;
                break;

            case min_move_temp_id:
            case max_move_temp_id:
            case log_mult_id:
            case min_spawn_temp_id:
            case max_spawn_temp_id:
            case AgeClassSize_id:

                // Note the different str composition.
                //sprintf(str, "%s%s", bm->spNAME[speciesIndex], paramStrings[paramID]);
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

                // Note the different str composition.
                //sprintf(str, "%s%s", paramStrings[paramID], bm->spNAME[speciesIndex]);
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = proportion_check;
                break;


            case mL_T15_id:
            case mQ_T15_id:
                // Note the different str composition.
                //sprintf(str, "%s%s_T15", paramStrings[paramID], bm->spNAME[speciesIndex]);
                speciesStr = varStr +  strlen("mL_");
                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;	// Data values are divided by the numsec value.
                break;

            case jmL_T15_id:
            case jmQ_T15_id:
                // Note the different str composition.
                //sprintf(str, "%s%s_T15", paramStrings[paramID], bm->spNAME[speciesIndex]);
                speciesStr = varStr +  strlen("jmL_");
                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;	// Data values are divided by the numsec value.
                break;

            case Speed_id:
                // Note the different str composition.
                //sprintf(str, "Speed_%s", bm->spNAME[speciesIndex]);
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
				quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s\n", speciesStr, varStr, tag);

            value = atof ( valueStr );
            value = value / divider;
            valueCheck(varStr, value, checkValue);

            // finally set the value.
            bm->SP_prms[speciesIndex][paramID] = value;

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
