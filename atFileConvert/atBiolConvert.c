/**************************************************************************//**
\file
\brief Convert biology input files.
\ingroup atFileConvert

	Revisions:

	24-06-2008 Bec Gorton

	Changed the conversion code to always convert the input files.

	20-07-2008 Bec Gorton

	Split the MIGRATEIO flag into seperate tags so that these values are
	printed as seperate groups in the database output file that will be
	used to load the model data into the database.

	05-11-2008 Bec Gorton
	Added the KDEP, KLP and KUP species parameters. These values are now read in for each functional group.

	02-02-2009 Bec Gorton
	Simplified the setting of the number of species params. This is now set as a #define in the
	atlantisboxmodel.h file.

	02-04-2009 Bec Gorton
	Changed the code that frees up the regular expressions in convertEcologyFile to also free up the
	speciesParam regular expressions. This was generating an error when valgrind was used.

	16-08-2009 Bec Gorton
	Added the q10 species parameter.

	26-03-2011 Beth Fulton
	Added mStarve so have species specific starvation coefficients

******************************************************************************/
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <hash.h>
#include <regex.h>
#include "atFileConvert.h"
#include <atlantisboxmodel.h>

int ecolConvertParamIndex  = 0;
FileConvertRegExStruct *EcologyConvertArray;

void ecol_convertSetup(void)
{
	int size;

	// Work out how many regular expressions there will be.
	size = numSpeciesParams + numEcologyParams;  //129

	EcologyConvertArray = (FileConvertRegExStruct *)malloc(sizeof(FileConvertRegExStruct) * size);

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_VERTDAY",					"^VERTday|^VERTnight");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FOOD_AVAIL",				"^pPREY[12]");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_DISTRIBVERT",				"^F.*_S[1234]$|^F.*_S[1234]juv$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECRUIT_HDISTRIB",		"_recruit_hdistrib$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_STOCK_STRUCT",			"_stock_struct$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_AGEDIETAVAIL",			"^p_(ZG|ZL|ZM|BC|BD|BF|BG|BM).*[^a-z]$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_C_SPVERT",				"^C_[A-Z]+[^_]$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MUM_SPVERT",				"^mum_[A-Z]+[^_]$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FSPB",					"^FSPB_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MS_SB",					"^mS_SB");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MS_FD",					"^mS_FD");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGIOBOX",				"^MigIOBox_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE_RETURN",			"_Migrate_Return$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE_PERIOD",			"_Migrate_Period$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE_TIME",			"_Migrate_Time$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE_STOCK_RETURN",	"_ReturnStock$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE_FSMG",			"_FSMG$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE_FSM",				"_FSM$"); //18

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECRUIT_VDISTRIB",		"_recruit_vdistrib");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KMIG",					"^KMIGa_[^I]");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_HABITAT",					"habitat");

	// Stock parameters. These are read in after the first batch of parameters.
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_POPRATIOSTOCK",			"popratioStock[1234]$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_PSTOCK",					"^pSTOCK_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KDENR",					"^KDENR_([FSRW]|PIN)");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_REC_STOCK",				"^recSTOCK_"); //25 = numEcologyParams 

	// Species parameters
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FUNCTIONAL",				"^flag(j[A-Z]{3}|[A-Z]{2,3})$");
    at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_PREFERRED_LOCATION_TREND",		"^flagdem");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_PLANKTIVORE",				"^flagplankfish");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_ISBIRD",					"^isbird");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_ISSHARK",					"^isshark");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_ISMAMMAL",				"^ismammal");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_BEARLIVE",				"^flagbearlive");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FEED_WHILE_SPAWN",		"^feed_while_spawn");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_TEMPSENSITIVE",			"^flagtempsensitive");	//34

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MOTHER",					"^flagmother");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECRUIT",					"^flagrecruit");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECPEAK",					"^flagrecpeak");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_LOCALRECRUIT",			"^flaglocalrecruit");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_Q10EFF",					"^flagq10eff");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_PREDCASE",				"^predcase");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECOVERSTART",			"^recover_start");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECRUIT_PERIOD",			"^Recruit_Period");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_SEPERATE",				"^flagseperate");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_HABITATDEPENDENT",		"_habdepend$");	// 44

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_DEPEND_MOVE",				"_ddepend_move$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECRUIT_TIME",			"_Recruit_Time$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_TIME_SPAWN",				"_Time_Spawn$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_SPAWN_PERIOD",			"_spawn_period$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_AGE_MAT",					"_age_mat$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_CATCHEATE",				"_catcheater$");	//50

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_ACTIVE",					"day$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIGRATE",					"Migrate$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_VLA_T15",					"vla_[A-Z]{2,3}_T15$");		//53

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KCOV_JUV",				"^Kcov_juv_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_BCOV_JUV",				"^Bcov_juv_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KCOV_AD",					"^Kcov_ad_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_BCOV_AD",					"^Bcov_ad_"); // 32

	/* Seed bank/population refuge based on consumer intake,
if available food below this feeding slows/stops so can't
eat out all food */
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KL",						"^KL_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KU",						"^KU_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KLP",						"^KLP_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KUP",						"^KUP_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KDEP",					"^KDEP_([A-Z]{2,3})$");  // 37

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KWSR",					"^KWSR_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KWRR",					"^KWRR_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RECOVER_MULT",			"^recover_mult_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_BHBETA",					"^BHbeta_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_BHALPHA",					"^BHalpha_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RBETA",					"^Rbeta_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_RALPHA",					"^Ralpha_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_PP",						"^PP_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_HTA",						"^hta_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_HTB",						"^htb_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_PR",						"^pR_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_LI_A",					"^li_a_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_LI_B",					"^li_b_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIN_LI_MAT",				"^min_li_mat_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KA",						"^KA_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KB",						"^KB_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_KSPA",					"^KSPA_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FSP",						"^FSP_[A-Z]{2,3}$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_VLB",						"^vlb_");	//56

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MAX_MOVE_TEMP",			"_max_move_temp$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIN_MOVE_TEMP",			"_min_move_temp$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_LOG_MULT",				"_log_mult$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIN_SPAWN_TEMP",			"_min_spawn_temp$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MAX_SPAWN_TEMP",			"_max_spawn_temp$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_AGECLASSSIZE",			"_AgeClassSize$");	//62

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_E",						"^E_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_EPLANT",					"^EPlant_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_EDL",						"^EDL_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_EDR",						"^EDR_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FDM",						"^FDM_([A-Z]{2,3}$)");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FDG",						"^FDG_([A-Z]{2,3})$");	//68

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_ML_T15",					"^mL_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_JML_T15",					"^jmL_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_ML3_T15",					"^mL3_"); //71
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MQ_T15",					"^mQ_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_JMQ_T15",					"^jmQ_"); //73

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MSTARVE",					"^mStarve_");

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_SPEED",					"^Speed_"); //75
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FDGDL",					"^FDGDL_");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_FDGDR",					"^FDGDR_");

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_CHANNEL",					"^flagchannel");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MINDEPTH",				"_mindepth$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MAXDEPTH",				"_maxdepth$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_HOMERANGE",				"_homerangerad$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_OVERLAP",					"_overlap$"); //107

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_Q10",					 	"^q10_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_Q10_METHOD",				"^q10_method_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_Q10_OPTIMAL_TEMP",		"^q10_optimal_temp_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_Q10_CORRECTION",			"^q10_correction_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_Q10_TEMP_COEFFTA",		"^temp_coefftA_([A-Z]{2,3})$"); // 87

	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MAX_MOVE_SALT",			"_max_move_salt$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIN_MOVE_SALT",			"_min_move_salt$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIN_SPAWN_SALT",			"_min_spawn_salt$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MAX_SPAWN_SALT",			"_max_spawn_salt$"); // 91
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_MIN_O2",					"_min_O2$"); // 92
	
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_SENSITIVE",			"flagsensitive_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_FECUNDSENSITIVE",		"flagfecundsensitive_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_NUTVAL",				"flagnutvaleffect_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_PREDAVAIL",			"flagpredavaileffect_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_FLAGCONTRACT_TOL",		"flagcontract_tol_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_CONTRACT_TOL",			"contract_tol_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_KN",					"KN_pH_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_OPT",					"optimal_pH_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_CORRECT",				"pH_correction_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_CONSTA",				"pH_constA_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_CONSTB",				"pH_constB_([A-Z]{2,3})$");
	at_FCaddConvertTag(EcologyConvertArray, &ecolConvertParamIndex, "FLAG_pH_MODEL",				"pHsensitive_model_([A-Z]{2,3})$"); // 103
}

/**
 *	\brief Convert the ecology input file.
 *
 *	This function will convert the input biology file.z
 *
 */
int convertEcologyFile ( char *inputFileName, char *outputFileName )
{
    FILE *inputFP, *outputFP;
	FILE *databaseOutput;
	char databaseOutputStr[200];
	int i;

	sprintf(databaseOutputStr, "%s_%s", "dbOut", inputFileName);

	ecol_convertSetup();

    // Open the file.
    if ( ( inputFP = fopen ( inputFileName, "rt" ) ) == NULL ) {
        fprintf ( stderr, "Cannot open biological input file '%s'. \n", inputFileName);
		quit("Error in biological parameter file !! \n");
    }
    // Open the file.
	if ( ( outputFP = fopen ( outputFileName, "w" ) ) == NULL ){
        quit("Cannot open coverted biological input file '%s'. \n", outputFileName);
    }


	databaseOutput = NULL;
//	// Open the file.
//	if ( ( databaseOutput = fopen ( databaseOutputStr, "w" ) ) == NULL ){
//		quit ("Cannot open biological database file %s. \n", databaseOutputStr);
//    }

	// Convert the file.

    at_FCconvertInput ( inputFileName, inputFP, outputFP, EcologyConvertArray, (numSpeciesParams + numEcologyParams), databaseOutput);

	if(databaseOutput != NULL)
		fclose(databaseOutput);
	fclose(inputFP);
	fclose(outputFP);

	// Now free up the memory
	for(i = 0; i < (numSpeciesParams + numEcologyParams); i++)
		regfree(&(EcologyConvertArray[i].regBuffer));

	free(EcologyConvertArray);
	return 1;
}
