/**************************************************************************//**
\file
\brief Convert management input files.
\ingroup atFileConvert

	Revisions:

	24-06-2008 Bec Gorton

	Changed the conversion code to always convert the input files.
	The converted file is also deleted when the loading is complete.

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "ateconomic.h"
#include <hash.h>
#include <regex.h>
#include "atFileConvert.h"

#define NUM_TAGS  34
int manageConvertParamIndex  = 0;
int numManageParams = 27 + NUM_TAGS;
FileConvertRegExStruct *ManageConvertArray;


void manage_convertSetup(void)
{
	// Work out how many regular expressions there will be.
	ManageConvertArray = (FileConvertRegExStruct *)malloc(sizeof(FileConvertRegExStruct) * numManageParams);

	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_MEFF",			"^mEff_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_MK_COVER",		"^k_cover");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_EFFORT_HDISTRIB",	"^Effort_hdistrib");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_EFFORT_VDISTRIB",	"^Effort_vdistrib");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_HABITAT",			"^habitat_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GEAR_CONFLICT",	"^gear_conflict");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_CO_SP",			"^co_sp_[^c]");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_TARGET",			"^target_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_TS",				"^CatchTS_agedistrib|^DiscardTS_agedistrib");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_REGTAC",			"^RegTAC_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_BITAC",			"^BiTAC_Reg");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_FC_CASE",			"^FC_case");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_PORTS",			"^ports_");

	// Add the group specific ones.

    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_SEL",				"^sel_.*[^dv]$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGQCHANGE",		"^flagQchange_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_Q_CHANGES",			"_q_changes$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_Q",					"^q_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_MFC_STARTAGE",		"_mFC_startage$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_MFC_CHANGES",		"_mFC_changes$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_MFC",				"^mFC_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGFCHANGE",		"^flagFchange_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGHABITAT",		"^flaghabitat_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGESCAPEMENT",	"^flagescapement_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGF",				"^flagF_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_KA_ESCAPE",			"^Ka_escape_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_KB_ESCAPE",			"^Kb_escape_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGDISCARD",		"^flagdiscard_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGCHANGEDISCRD",	"^flagchangeDISCRD_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_DISCARD_CHANGES",	"_discard_changes$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FFCDR",				"^FFCDR_[A-Z]{2,3}$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FC_THRESH",			"^FC_thresh_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FC_HIGH_THRESH",	"^FC_high_thresh_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FCTHRESHLI",		"^FCthreshli_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_K_RETAIN",			"^k_retain_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_INCIDMORT",			"^incidmort_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_K_WASTE",			"^k_waste_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_P_ESCAPE",			"^p_escape_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_TAC_CHANGES",		"_TAC_changes$");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_FLAGIMPOSECATCH",	"^flagimposecatch_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_IMPOSECATCHSTART",	"^imposecatchstart_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_IMPOSECATCHEND",	"^imposecatchend_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_REPORTSCALE",		"^reportscale_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_TRIPLIMIT",			"^TripLimit_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_CO_SP_CATCH",		"^co_sp_catch_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_CO_SP_CATCH2",		"^co_sp_catch2_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_PROP_SPAWN_CLOSE",	"^prop_spawn_close_");
    at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_GROUP_TAC",				"^TAC_[A-Z]{2,3}$");

	// Add the second pass parameters.
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_Q_CHANGE",		"^Qchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_DISCRD_CHANGE",	"^DISCRDchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_EFFORT_CHANGE",	"^EffortChange_start_|^EffortChange_period_|^Effort_mult_|^flagpulse");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_MFC_CHANGE",		"^mFCchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_FFCDR",			"^FFCDR_.*chrt");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_SELECTIVITY",		"^sel_.*[dv]$");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_SP_BASKET",		"^basketTAC_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_SEL_CHANGE",		"^SELchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_P_CHANGE",		"^Pchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_CAP_CHANGE",		"^CAPchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_SWEPT_CHANGE",	"^SWEPTchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_TAC_CHANGE",		"^TACchange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_POP_CHANGE",		"^PortPopChange_");
	at_FCaddConvertTag(ManageConvertArray, &manageConvertParamIndex,	"FLAG_FCCOCATCH",		"^FCcocatch");
}

/**
 *	\brief Convert the manage input file.
 *
 */
int manage_convertFile ( char *inputFileName, char *outputFileName )
{
    FILE *inputFP, *outputFP, *databaseOutput;
	int i;
	char databaseOutputStr[200];
	sprintf(databaseOutputStr, "%s_%s", "dbOut", inputFileName);

	manage_convertSetup();

    // Open the file.
    if ( ( inputFP = fopen ( inputFileName, "rt" ) ) == NULL ) {
        fprintf ( stderr, "Cannot open Manage input file. \n" );
		quit("Error in Manage parameter file !! \n");
    }

    // Open the file.
	if ( ( outputFP = fopen ( outputFileName, "w" ) ) == NULL ){
        fprintf ( stderr, "Cannot open manage file convert output file. \n" );
        return FALSE;
    }

	// Open the file.
	if ( ( databaseOutput = fopen ( databaseOutputStr, "w" ) ) == NULL ){
		quit ("Cannot open biological database file %s. \n", databaseOutputStr);
	}


	// Convert the file
    at_FCconvertInput ( inputFP, outputFP, ManageConvertArray, numManageParams, databaseOutput);

	fclose(inputFP);
	fclose(outputFP);

	// Now free up the memory
	for(i = 0; i < numManageParams; i++)
		regfree(&(ManageConvertArray[i].regBuffer));

	free(ManageConvertArray);
	return 1;
}
