/*******************************************************************//**
\file
\brief Functions to load the functional group parameters from the biology input file.
\ingroup atecology

    File:			atbiolParamIO.c

    Purpose:        Functions to load parameters from the biology input file.


    Revisions:      20/05/2008 Bec Gorton

					Changed the buflen from 200 to 500 to allow for Issacs input file to be read.
					Also ignoring lines that start with a digit or ).

					02-02-2009 Beth Fulton
					Added the home range species parameters. Also added a new value called
					must_have so that we can set check the species params that must be loaded.

					03-02-2009 Bec Gorton
					Simplified how the number of species parameters is set. This is all now set in the
					atlantisboxmodel.h header file.

					16-08-2009 Bec Gorton
					Added support for the Q10 parameter to be specified for each functional group.
					Also added an additional warning in the code that reads in the species parameters.

					05-05-2010 Bec Gorton
					There is now an additional method of implementing temperature correction based on work by Gary G.
					The new parameters to implement this are now read in from the input file. These are not compulsory unless the
					q10_method_id method is set to 1 in which case ecol_readSpeciesParam will display an error message and quit.

					26-03-2011 Beth Fulton
					Added mStarve so have species specific starvation coefficients

					07-06-2011 Bec Gorton
					Updated the ecol_readSpeciesParam function to quit if a required species parameter is not found.

					14-05-2012 Beth Fulton
					Added stuff for Savina seagrass model - including totagepop so can get age structured overall output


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
#include "atbiology.h"
#include "atbiolParamIO.h"

SpeciesParamStruct speciesParamStructArray[numSpeciesParams] = {
	{"FLAG_FUNCTIONAL",				flag_id},
    {"FLAG_PREFERRED_LOCATION_TREND",	flagdem_id},
    {"FLAG_PLANKTIVORE",			flagplankfish_id},
    {"FLAG_ISBIRD",					isbird_id},
    {"FLAG_ISSHARK",				isshark_id},
    {"FLAG_ISMAMMAL",				ismammal_id},
    {"FLAG_BEARLIVE",				flagbearlive_id},
    {"FLAG_FEED_WHILE_SPAWN",		feed_while_spawn_id},
    {"FLAG_TEMPSENSITIVE",			flagtempsensitive_id},	//9

    {"FLAG_MOTHER",					flagmother_id},
    {"FLAG_RECRUIT",				flagrecruit_id},
    {"FLAG_RECPEAK",				flagrecpeak_id},
    {"FLAG_LOCALRECRUIT",			flaglocalrecruit_id},
    {"FLAG_Q10EFF",					flagq10eff_id},
    {"FLAG_PREDCASE",				predcase_id},
    {"FLAG_RECOVERSTART",			recover_start_id},
    {"FLAG_RECRUIT_PERIOD",			Recruit_Period_id},
    {"FLAG_SEPERATE",				flagseperate_id},	//18
    {"FLAG_HABITATDEPENDENT",		habitat_dependent_id},	//19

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
	{"FLAG_KUP",					KUP_id},
	{"FLAG_KLP",					KLP_id},
	{"FLAG_KDEP",					KDEP_id},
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
    {"FLAG_MIN_LI_MAT",				min_li_mat_id},
    {"FLAG_KA",						KA_id},
    {"FLAG_KB",						KB_id},
    {"FLAG_KSPA",					KSPA_id},
    {"FLAG_FSP",					FSP_id},
    {"FLAG_VLB",					vlb_id},	//56

    {"FLAG_MAX_MOVE_TEMP",			max_move_temp_id},
    {"FLAG_MIN_MOVE_TEMP",			min_move_temp_id},
    {"FLAG_LOG_MULT",				log_mult_id},
    {"FLAG_MIN_SPAWN_TEMP",			min_spawn_temp_id},
    {"FLAG_MAX_SPAWN_TEMP",			max_spawn_temp_id},
    {"FLAG_AGECLASSSIZE",			AgeClassSize_id},	//62

    {"FLAG_E",						E1_id},
    {"FLAG_EPLANT",					E2_id},
    {"FLAG_EDL",					E3_id},
    {"FLAG_EDR",					E4_id},
    {"FLAG_FDM",					FDMort_id},
    {"FLAG_FDG",					FDG_id},	//68

    {"FLAG_ML_T15",					mL_T15_id},
    {"FLAG_JML_T15",				jmL_T15_id},
    {"FLAG_ML3_T15",				mL3_T15_id},
    {"FLAG_MQ_T15",					mQ_T15_id},
    {"FLAG_JMQ_T15",				jmQ_T15_id}, //73
    {"FLAG_MSTARVE",				mStarve_id},

    {"FLAG_SPEED",					Speed_id}, //75
	{"FLAG_FDGDL",					FDGDL_id},
	{"FLAG_FDGDR",					FDGDR_id},

	{"FLAG_CHANNEL",				flagchannel_id}, //78
	{"FLAG_MINDEPTH",				mindepth_id},
	{"FLAG_MAXDEPTH",				maxdepth_id},
	{"FLAG_HOMERANGE",				homerangerad_id},
	{"FLAG_OVERLAP",				rangeoverlap_id},
	
	{"FLAG_Q10",					q10_id},  //83
	{"FLAG_Q10_METHOD",				q10_method_id},
	{"FLAG_Q10_OPTIMAL_TEMP",		q10_optimal_temp_id},
	{"FLAG_Q10_CORRECTION",			q10_correction_id},
	{"FLAG_Q10_TEMP_COEFFTA",		temp_coefftA_id}, // 87

	{"FLAG_MAX_MOVE_SALT",			max_move_salt_id},
    {"FLAG_MIN_MOVE_SALT",			min_move_salt_id},
    {"FLAG_MIN_SPAWN_SALT",			min_spawn_salt_id},
    {"FLAG_MAX_SPAWN_SALT",			max_spawn_salt_id},
    {"FLAG_MIN_O2",					min_O2_id},  //92

	{"FLAG_pH_SENSITIVE",			flagsensitive_id},  // 93
	{"FLAG_pH_FECUNDSENSITIVE",		flagfecundsensitive_id},
	{"FLAG_pH_NUTVAL",				flagnutvaleffect_id},
	{"FLAG_pH_PREDAVAIL",			flagpredavaileffect_id},
	{"FLAG_pH_FLAGCONTRACT_TOL",	flagcontract_tol_id},
	{"FLAG_pH_CONTRACT_TOL",		contract_tol_id},
	{"FLAG_pH_KN",					KN_pH_id},
	{"FLAG_pH_OPT",					optimal_pH_id},
	{"FLAG_pH_CORRECT",				pH_correction_id},
	{"FLAG_pH_CONSTA",				pH_constA_id},
	{"FLAG_pH_CONSTB",				pH_constB_id},
	{"FLAG_pH_MODEL",				pHsensitive_model_id} // 104
    
};

void initialiseSpeciesParams(MSEBoxModel *bm, FILE *llogfp)
{
	int i;
	for(i = 0;i < bm->K_num_tot_sp; i++){
		bm->SP_prms[i][feed_while_spawn_id] = 1;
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
    double  numsechr = 3600.0;		/* number of seconds in a hour */
    double  numsec = 86400.0;		/* number of seconds in a day */
    char    *speciesStr = NULL;
    int     speciesIndex;
    int		checkValue = 0;				/* The type of check that will be used to check each data value */
    int	    buflen = 500;
	int     must_have = FALSE;
	int		found  = FALSE;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valueStr;
    double  value;
    char	strPtr[50];
    double	divider = 1.0;			/* The divider value. Each data value is divided by this value
									Most of the time this value will be 1.0 but some species parameters
									are divider after they are loaded.
									*/

//    if(verbose > 1)
//    	fprintf(bm->logFile, "Read species paramer - reading in %s\n", tag);
    // Clear the check array.
    Init1DArrayInt(checkFlags, bm->K_num_tot_sp, FALSE);

	printf("Doing %d %s\n", paramID, tag);

    // Go to the start of the file.
    fseek(inputFP, 0L, 0);

    if(paramID == flagchannel_id || paramID == flagseperate_id || paramID == q10_id || paramID == q10_method_id ||
    		paramID == q10_optimal_temp_id || paramID == q10_correction_id || paramID == min_li_mat_id)
    	must_have = FALSE;
    else
    	must_have = TRUE;

	printf("step1\n");

    while (skipToKeyEndNoRewind ( inputFP, tag ) != 0) {

    	/* Found the tag in the input file */
    	found = TRUE;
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

			case flagchannel_id:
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
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = integer_check;
                break;

            case flagseperate_id:
                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = integer_check;
				/* Only this param needne't be included for each group as not needed for all groups as its
				  only needed to show whether age structured biomass pools representing two separate groups or not
			     */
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
            case Time_Spawn_id:
            case spawn_period_id:
            case age_mat_id:
            case catcheater_id:
            case rangeoverlap_id:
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

            case num_migrate_id:
                strcpy(strPtr, varStr);
                speciesStr = strPtr + strlen ("flag");
                (*strstr(speciesStr, "Migrate")) = '\0';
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
            case min_li_mat_id:
            case KA_id:
            case KB_id:
            case KSPA_id:
            case FSP_id:
            case vlb_id:
            case q10_id:
            case q10_method_id:
            case q10_optimal_temp_id:
            case q10_correction_id:
			case temp_coefftA_id:
			case flagsensitive_id:
			case flagfecundsensitive_id:
			case flagnutvaleffect_id:
			case flagpredavaileffect_id:
			case flagcontract_tol_id:
			case contract_tol_id:
			case KN_pH_id:
			case optimal_pH_id:
			case pH_correction_id:
			case pH_constA_id:
			case pH_constB_id:
			case pHsensitive_model_id:

                speciesStr = varStr + strlen ( paramStrings[paramID] );
                checkValue = no_checking;
                break;

            case mindepth_id:
			case maxdepth_id:
			case homerangerad_id:
			case min_move_temp_id:
            case max_move_temp_id:
            case log_mult_id:
            case min_spawn_temp_id:
            case max_spawn_temp_id:
            case min_move_salt_id:
            case max_move_salt_id:
            case min_spawn_salt_id:
            case max_spawn_salt_id:
            case min_O2_id:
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


            case mL_T15_id:
            case mQ_T15_id:
                speciesStr = varStr +  strlen("mL_");
                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;	// Data values are divided by the numsec value.
                break;

            case jmL_T15_id:
            case jmQ_T15_id:
                speciesStr = varStr +  strlen("jmL_");
                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;	// Data values are divided by the numsec value.
                break;

            case mL3_T15_id:
                speciesStr = varStr +  strlen("mL3_");
                strcpy(strPtr, speciesStr);
                (*strstr(strPtr, "_T15")) = '\0';
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;	// Data values are divided by the numsec value.
                break;

            case mStarve_id:
                speciesStr = varStr +  strlen("mStarve_");
                strcpy(strPtr, speciesStr);
                speciesStr = strPtr;
                checkValue = proportion_check;
                divider = numsec;	// Data values are divided by the numsec value.
                break;
            case Speed_id:
                speciesStr = varStr + strlen ("Speed_");
                checkValue = no_checking;
                divider = numsechr;
                break;

            default:
                quit("paramID not found = %d\n", paramID);
                break;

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

            checkFlags[speciesIndex] = TRUE;
        }
    }

    printf("step2\n");

    /* Check that we at least found the tag in the input file - should really find them all. */
    //TODO: Change to fail.
    if(found == FALSE && must_have == TRUE){
    	quit("biosetup failed to load the %s parameters from the biology input file\n", tag);
    }

    printf("step3\n");

    /* Check that we have found values for groups where its required  - if not a zero value is assumed.*/
	if(must_have == TRUE){
		for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++){
			if (checkFlags[speciesIndex] == FALSE){
				if((paramID == KLP_id) || (paramID == KUP_id || paramID == mStarve_id))
					quit("atbiolsetup failed to load the %s parameter for the %s species\n", tag, bm->spNAME[speciesIndex]);
				else
					warn("atbiolsetup failed to load the %s parameter for the %s species\n", tag, bm->spNAME[speciesIndex]);
			}
		}
	}

	printf("step4\n");

	/* Check that the compulsory values were read in */
	if (
				paramID == KUP_id ||
				paramID == KLP_id ||
				paramID == KDEP_id){
		for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++){
			if(FunctGroupArray[speciesIndex].isGrazer == TRUE && strlen(FunctGroupArray[speciesIndex].name) > 0){
				if (checkFlags[speciesIndex] == FALSE)
					quit("atbiolsetup failed to load the %s parameter for the %s species\n", tag, bm->spNAME[speciesIndex]);
			}
		}
	}

	printf("step5\n");

	/* Movement related parameters - for now require values for vertebrates and migrating inverts. */
	if (
				paramID == mindepth_id ||
				paramID == maxdepth_id ||
				paramID == homerangerad_id ||
				paramID == rangeoverlap_id){
		for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++){
			if(FunctGroupArray[speciesIndex].sp_geo_move == TRUE && strlen(FunctGroupArray[speciesIndex].name) > 0){
				if (checkFlags[speciesIndex] == FALSE)
					quit("atbiolsetup failed to load the %s parameter for the %s species\n", tag, bm->spNAME[speciesIndex]);
			}
		}
	}

	printf("step6\n");

	/* New temperature correction values - make sure they are read in when required.*/
	if(paramID == q10_optimal_temp_id || paramID == q10_correction_id){
		for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++){
			if(bm->SP_prms[speciesIndex][q10_method_id] > 0){
				if (checkFlags[speciesIndex] == FALSE){
					fprintf(stderr, "atbiolsetup failed to load the %s parameter for the %s species\n", tag, bm->spNAME[speciesIndex]);
					quit("You have selected the 'Griffith' temperature correction option for this group %s which makes this parameter mandatory\n", bm->spNAME[speciesIndex]);
				}
			}
		}
	}
}
