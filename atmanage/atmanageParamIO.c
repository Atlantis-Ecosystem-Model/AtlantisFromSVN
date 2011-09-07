/*******************************************************************//**
\file
\brief Functions to load parameters from the management input file.
\ingroup atmanage

    File:			atmanageParamIO.c

    Purpose:        Functions to load parameters from the management input file.


    Revisions:      20/05/2008 Bec Gorton

					Changed the buflen from 200 to 500 to allow for Issacs input file to be read.
					Also ignoring lines that start with a digit or ). Added more intelligent quit
					messages to assist debugging input files.

					3/07/2008 Beth Fulton

					Corrected bug in DISCRDchange parameter read in (had counter as Q_num_changes_id
					instead of DISCRD_num_changes_id).

					27-04-2010 Bec Gorton
					Added code to check that management parameters are read in. The code will quit if values are
					not found in the input file.

*********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atmanageParamIO.h"

int manageParamIndex  = 0;
int numManageParams;
int numFirstPassParams;
int numSecondPassParams;

/*
	Group specific fisheries parameters (fishery specific parameters are
	read in directly in readModelFCParameter()

	bm->SP_FISHERYprms[guild][i][sel_id] = sel_FPLi[i];
	readkeyprm_darray_checked(infile, proportion_check, sel_FPL, &sel_FPLi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagQchange_id] = flagQchange_FPSi[i];
	readkeyprm_darray_checked(infile, binary_check, flagQchange_FPS, &flagQchange_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][Q_num_changes_id] = FPS_q_changesi[i];
	readkeyprm_darray_checked(infile, no_checking, FPS_q_changes, &FPS_q_changesi, &counter, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][q_id] = q_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, q_FPS, &q_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][mFC_start_age_id] = FPS_mFC_startagei[i];
	readkeyprm_darray_checked(infile, no_checking, FPS_mFC_startage, &FPS_mFC_startagei, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][mFC_num_changes_id] = FPS_mFC_changesi[i];
	readkeyprm_darray_checked(infile, no_checking, FPS_mFC_changes, &FPS_mFC_changesi, &counter, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][mFC_id] = mFC_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, mFC_FPS, &mFC_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagF_id] = flagF_FPSi[i];
	readkeyprm_darray_checked(infile, integer_check, flagF_FPS, &flagF_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagFchange_id] = flagFchange_FPSi[i];
	readkeyprm_darray_checked(infile, binary_check, flagFchange_FPS, &flagFchange_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flaghabitat_id] = flaghabitat_FPSi[i];
	readkeyprm_darray_checked(infile, binary_check, flaghabitat_FPS, &flaghabitat_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagescapement_id] = flagescapement_FPSi[i];
	readkeyprm_darray_checked(infile, integer_check, flagescapement_FPS, &flagescapement_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][Ka_escape_id] = Ka_escape_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, Ka_escape_FPS, &Ka_escape_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][Kb_escape_id] = Kb_escape_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, Kb_escape_FPS, &Kb_escape_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagdiscard_id] = flagdiscard_FPSi[i];
	readkeyprm_darray_checked(infile, integer_check, flagdiscard_FPS, &flagdiscard_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagchangeDISCRD_id] = flagchangeDISCRD_FPSi[i];
	readkeyprm_darray_checked(infile, binary_check, flagchangeDISCRD_FPS, &flagchangeDISCRD_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][DISCRD_num_changes_id] = FPS_discard_changesi[i];
	readkeyprm_darray_checked(infile, no_checking, FPS_discard_changes, &FPS_discard_changesi, &counter, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][FFCDR_id] = FFCDR_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, FFCDR_FPS, &FFCDR_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][FC_thresh_id] = FC_thresh_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, FC_thresh_FPS, &FC_thresh_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][FC_high_thresh_id] = FC_high_thresh_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, FC_high_thresh_FPS, &FC_high_thresh_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][FCthreshli_id] = FCthreshli_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, FCthreshli_FPS, &FCthreshli_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][k_retain_id] = k_retain_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, k_retain_FPS, &k_retain_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][incidmort_id] = incidmort_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, incidmort_FPS, &incidmort_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][k_waste_id] = k_waste_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, k_waste_FPS, &k_waste_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][p_escape_id] = p_escape_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, p_escape_FPS, &p_escape_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][TAC_num_changes_id] = FPS_TAC_changesi[i];
	readkeyprm_darray_checked(infile, no_checking, FPS_TAC_changes, &FPS_TAC_changesi, &counter, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][flagimposecatch_id] = flagimposecatch_FPSi[i];
	readkeyprm_darray_checked(infile, integer_check, flagimposecatch_FPS, &flagimposecatch_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][imposecatchstart_id] = imposecatchstart_FPSi[i];
	readkeyprm_darray_checked(infile, integer_check, imposecatchstart_FPS, &imposecatchstart_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][imposecatchend_id] = imposecatchend_FPSi[i];
	readkeyprm_darray_checked(infile, integer_check, imposecatchend_FPS, &imposecatchend_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][FC_reportscale_id] = reportscale_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, reportscale_FPS, &reportscale_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][trip_lim_id] = TripLimit_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, TripLimit_FPS, &TripLimit_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][co_sp_catch_id] = co_sp_catch_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, co_sp_catch_FPS, &co_sp_catch_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][co_sp_catch2_id] = co_sp_catch2_FPSi[i];
	readkeyprm_darray_checked(infile, no_checking, co_sp_catch2_FPS, &co_sp_catch2_FPSi, &nfisheries, bm->K_num_fisheries);

	bm->SP_FISHERYprms[guild][i][prop_spawn_close_id] = prop_spawn_close_FPSi[i];
	readkeyprm_darray_checked(infile, proportion_check, prop_spawn_close_FPS, &prop_spawn_close_FPSi, &nfisheries, bm->K_num_fisheries);
*/
struct GroupSpecificTags manageTags[NUM_TAGS] =
{

    {"FLAG_GROUP_SEL",				"sel_",				"^sel_.*[^dv]$",		sel_id,					proportion_check,	END,	TRUE},
    {"FLAG_GROUP_FLAGQCHANGE",		"flagQchange_",		"^flagQchange_",		flagQchange_id,			binary_check,		END,	TRUE},
    {"FLAG_GROUP_Q_CHANGES",		"_q_changes",		"_q_changes$",			Q_num_changes_id,		no_checking,		START,	TRUE},
    {"FLAG_GROUP_Q",				"q_",				"^q_",					q_id,					proportion_check,	END,	TRUE},
    {"FLAG_GROUP_MFC_STARTAGE",		"_mFC_startage",	"_mFC_startage$",		mFC_start_age_id,		no_checking,		START,	FALSE},
    {"FLAG_GROUP_MFC_CHANGES",		"_mFC_changes",		"_mFC_changes$",		mFC_num_changes_id,		no_checking,		START,	TRUE},
    {"FLAG_GROUP_MFC",				"mFC_",				"^mFC_",				mFC_id,					proportion_check,	END,	TRUE},
    {"FLAG_GROUP_FLAGFCHANGE",		"flagFchange_",		"^flagFchange_",		flagFchange_id,			binary_check,		END,	TRUE},
    {"FLAG_GROUP_FLAGHABITAT",		"flaghabitat_",		"^flaghabitat_",		flaghabitat_id,			binary_check,		END,	TRUE},
    {"FLAG_GROUP_FLAGESCAPEMENT",	"flagescapement_",	"^flagescapement_",		flagescapement_id,		integer_check,		END,	TRUE},
    {"FLAG_GROUP_FLAGF",			"flagF_",			"^flagF_",				flagF_id,				integer_check,		END,	TRUE},
    {"FLAG_GROUP_KA_ESCAPE",		"Ka_escape_",		"^Ka_escape_",			Ka_escape_id,			proportion_check,	END,	TRUE},
    {"FLAG_GROUP_KB_ESCAPE",		"Kb_escape_",		"^Kb_escape_",			Kb_escape_id,			proportion_check,	END,	TRUE},
    {"FLAG_GROUP_FLAGDISCARD",		"flagdiscard_",		"^flagdiscard_",		flagdiscard_id,			integer_check,		END,	TRUE},
    {"FLAG_GROUP_FLAGCHANGEDISCRD",	"flagchangeDISCRD_","^flagchangeDISCRD_",	flagchangeDISCRD_id,	binary_check,		END,	TRUE},
    {"FLAG_GROUP_DISCARD_CHANGES",	"_discard_changes",	"_discard_changes$",	DISCRD_num_changes_id,	no_checking,		START,	TRUE},
    {"FLAG_GROUP_FFCDR",			"FFCDR_",			"^FFCDR_[A-Z]{2,3}$",	FFCDR_id,				proportion_check,	END,	TRUE},
    {"FLAG_GROUP_FC_THRESH",		"FC_thresh_",		"^FC_thresh_",			FC_thresh_id,			no_checking,		END,	TRUE},
    {"FLAG_GROUP_FC_HIGH_THRESH",	"FC_high_thresh_",	"^FC_high_thresh_",		FC_high_thresh_id,		no_checking,		END,	TRUE},
    {"FLAG_GROUP_FCTHRESHLI",		"FCthreshli_",		"^FCthreshli_",			FCthreshli_id,			no_checking,		END,	FALSE},
    {"FLAG_GROUP_K_RETAIN",			"k_retain_",		"^k_retain_",			k_retain_id,			no_checking,		END,	FALSE},
    {"FLAG_GROUP_INCIDMORT",		"incidmort_",		"^incidmort_",			incidmort_id,			no_checking,		END,	FALSE},
    {"FLAG_GROUP_K_WASTE",			"k_waste_",			"^k_waste_",			k_waste_id,				no_checking,		END,	FALSE},
    {"FLAG_GROUP_P_ESCAPE",			"p_escape_",		"^p_escape_",			p_escape_id,			proportion_check,	END,	TRUE},
    {"FLAG_GROUP_TAC_CHANGES",		"_TAC_changes",		"_TAC_changes$",		TAC_num_changes_id,		no_checking,		START,	TRUE},
    {"FLAG_GROUP_FLAGIMPOSECATCH",	"flagimposecatch_",	"^flagimposecatch_",	flagimposecatch_id,		integer_check,		END,	TRUE},
    {"FLAG_GROUP_IMPOSECATCHSTART",	"imposecatchstart_","^imposecatchstart_",	imposecatchstart_id,	integer_check,		END,	TRUE},
    {"FLAG_GROUP_IMPOSECATCHEND",	"imposecatchend_",	"^imposecatchend_",		imposecatchend_id,		integer_check,		END,	TRUE},
    {"FLAG_GROUP_REPORTSCALE",		"reportscale_",		"^reportscale_",		FC_reportscale_id,		no_checking,		END,	TRUE},
    {"FLAG_GROUP_TRIPLIMIT",		"TripLimit_",		"^TripLimit_",			trip_lim_id,			no_checking,		END,	TRUE},
    {"FLAG_GROUP_CO_SP_CATCH",		"co_sp_catch_",		"^co_sp_catch_",		co_sp_catch_id,			no_checking,		END,	TRUE},
    {"FLAG_GROUP_CO_SP_CATCH2",		"co_sp_catch2_",	"^co_sp_catch2_",		co_sp_catch2_id,		no_checking,		END,	TRUE},
    {"FLAG_GROUP_PROP_SPAWN_CLOSE",	"prop_spawn_close_","^prop_spawn_close_",	prop_spawn_close_id,	proportion_check,	END,	TRUE},
    {"FLAG_GROUP_TAC",				"TAC_",				"^TAC_[A-Z]{2,3}$",		TAC_id,					no_checking,		END,	TRUE}

};

/**
 *	Build the array of TagParamStruct structures. These are used to parse the input file once it
 *	has been converted,
 *
 *	The start tags are found and then the specified function pointer is called for read in the data.
 *	Before the function is called the checkSetupFP is called to insert values into the hash table.
 *	As values are read in they are flagged in the hash table.
 *	Once all of the parameters have been read from the input file the values in the hash table are
 *	checked to make sure they were all read.
 *
 */
void manage_setUpTagStruct(void)
{
	// Work out how many regular expressions there will be.
	numFirstPassParams = 13;
	numSecondPassParams = 14;
	numManageParams = numFirstPassParams + numSecondPassParams;

	ManageParamStructArray = (TagParamStruct *)malloc(sizeof(TagParamStruct) * numManageParams);

	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_MEFF",				mEffFunction,					addmEffChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_MK_COVER",			k_coverFunction,				addk_coverChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_EFFORT_HDISTRIB",	Effort_hdistribFunction,		addEffort_hdistribChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_EFFORT_VDISTRIB",	origEffort_vdistribFunction,	addEffort_vdistribChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_HABITAT",			FC_HABITATlikeFunction,			addFC_HABITATlikeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_GEAR_CONFLICT",		gear_conflictFunction,			addFgear_conflictChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_CO_SP",				co_spFunction,					addco_spChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_TARGET",				targetFunction,					addTargetChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_TS",					TS_agedistribFunction,			addTS_agedistribChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_REGTAC",				RegTACFunction,					addRegTACChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_BITAC",				BiTAC_spFunction,				addBiTAC_RegChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_FC_CASE",			FC_caseFunction,				addFC_caseChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_PORTS",				PortsFunction,					addPortsChecks);

	// Add the second pass parameters.
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_Q_CHANGE",			QchangeFunction,				addQchangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_DISCRD_CHANGE",		DISCRDchangeFunction,			addDISCRDchangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_EFFORT_CHANGE",		EFFORTchangeFunction,			addEFFORTchangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_MFC_CHANGE",			mFCchangeFunction,				addmFCchangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_FFCDR",				FFCDRFunction,					addFFCDRChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_SELECTIVITY",		selectivityFunction,			addselectivityChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_SP_BASKET",			sp_basketFunction,				addbasketTACChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_SEL_CHANGE",			SELchangeFunction,				addSELChangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_P_CHANGE",			PchangeFunction,				addPChangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_CAP_CHANGE",			CAPchangeFunction,				addCAPChangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_SWEPT_CHANGE",		SWEPTchangeFunction,			addSWEPTChangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_TAC_CHANGE",			TACchangeFunction,				addTACchangeChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_POP_CHANGE",			POPchangeFunction,				addPortPopChecks);
	at_addTag(ManageParamStructArray, &manageParamIndex, "FLAG_FCCOCATCH",			FCcocatchFunction,				addFCcocatchChecks);

}
/**
 *	This function is used to read values from the input file into the bm->SP_FISHERYprms
 *	array.
 *
 */
void manage_readGroupParams ( MSEBoxModel *bm, FILE *inputFP, int index)
{
	char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valueStr;
	int	    buflen = 500;
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;
	hash *hash_pt;
	char tempStr[50];
	int found = FALSE;

	// Add the values to the hash table for this param.
	hash_pt = addGroupSpecificChecks(bm, index);

	// Go to the start of the file.
    fseek(inputFP, 0L, 0);
    
	while(skipToKeyEndNoRewind ( inputFP, manageTags[index].tag) != 0)
	{
		found = TRUE;
		// Skip the rest of the line.
		fgets ( buf, buflen, inputFP );

		// Now deal with each line.
		while ( fgets ( buf, buflen, inputFP ) != NULL )
		{
			if ( strstr ( buf, "TAG_END" ) != NULL )
				break;

			ch = buf[0];

			if ( (
				ch == '#' ) || ( ch == ' ' ) ||
			( ch == '\n' ) || ( ch == '\t' ) )
				continue;

			// Get the first token in the line.
			varStr = strtok ( buf, seps );

			// Get the next token.
			valueStr = strtok ( NULL, seps );

			if(valueStr == NULL){
				fprintf(stderr, "ERROR: Reading in the fishery parameters (%s). You must specify the number of values to be read in. Atlantis was trying to read in %s\n", manageTags[index].tag, varStr);
				fprintf(stderr, "Parameters format must be \n parameter_name N\n Then a line containing a value for each fishery.\n");
				quit("");
			}

			// Get a temp copy to stuff around with.
			strcpy ( tempStr, varStr );

            if ( manageTags[index].endFlag == END )
            {
                strPtr = tempStr + strlen ( manageTags[index].str );
            }
            else
            {
                strPtr = strchr ( tempStr, '_' );
                *strPtr = '\0';
                // Point the pointer to the start of the species string.
                strPtr = tempStr;
            }

			// Get the speciesIndex
			speciesIndex = getSpeciesIndex ( bm, strPtr );
			if ( speciesIndex == -1 )
			{
				speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
				if ( speciesIndex == -1 )
					quit ( "manage_readGroupParams - species is not found %s, varStr = %s, index = %d\n", strPtr, varStr, index);
			}

			// Finally read in the data and store it in the array.
			readArray ( &values, bm->K_num_fisheries, valueStr, inputFP, manageTags[index].check, varStr);
			for ( i=0; i<bm->K_num_fisheries; i++ )
				bm->SP_FISHERYprms[speciesIndex][i][manageTags[index].paramID] = values[i];

			// Free allocated memory
			free ( values );
		}
	}

	// Check that the all required tags have been found.
	if (hash_pt != NULL) {
		// now free up the hash table memory. Important or there will be a nasty memory leak.
	//	free(hash_pt);
		hash_destroy(hash_pt);

		free(manageArrayStrings);
	}
	if(found == FALSE){
		quit("manage setup failed to load the %s parameters from the management input file\n", manageTags[index].tag);
	}

}

void read2DArrayFirst
(
	MSEBoxModel *bm,
	char *str,
	char *valueStr,
	FILE *fp,
	char *prefixStr,
	int check,
	int size,
	double **targetArray
	)
{
	char tempStr[50];
    char *strPtr;
    int fisheryIndex, i;
    double *values = 0;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    strPtr = tempStr + strlen (prefixStr);
    fisheryIndex = getFisheryIndex ( bm, strPtr );

    if ( fisheryIndex == -1 )
        quit ( "read2DArrayFirst - Fishery parameter is not found %s, original parameter = %s\n", strPtr, str);

    readArray ( &values, size, valueStr, fp, check, str );
    for ( i=0; i < size; i++ )
        targetArray[fisheryIndex][i] = values[i];

    // Free allocated memory
    free ( values );

}
void read2DArrayIntFirst
(
	MSEBoxModel *bm,
	char *str,
	char *valueStr,
	FILE *fp,
	char *prefixStr,
	int check,
	int size,
	int **targetArray
	)
{
	char tempStr[50];
    char *strPtr;
    int fisheryIndex, i;
    double *values = 0;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    strPtr = tempStr + strlen (prefixStr);
    fisheryIndex = getFisheryIndex ( bm, strPtr );

    if ( fisheryIndex == -1 )
        quit ( "read2DArrayIntFirst - Fishery parameter is not found %s, original parameter = %s\n", strPtr , str);

    readArray ( &values, size, valueStr, fp, check, str );
    for ( i=0; i < size; i++ )
        targetArray[fisheryIndex][i] = (int)values[i];

    // Free allocated memory
    free ( values );

}

/**
 *	This function is after the FLAG_MEFF tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		mEff_midwcCEP
 *
 *	where the string after the underscore is the name of the fishery. The fishery index
 *	is found using the getFisheryIndex function.
 *
 *	The values are read in from the input file and stored in the mEff array.
 *
 */
void mEffFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
	read2DArrayFirst(bm, str, valueStr, fp, "mEff_", no_checking, 4, mEff);
}

/**
 *	This function is after the FLAG_MK_COVER tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		k_covermidwcCEP
 *
 *	where the string after the "k_cover" string is the name of the fishery. The fishery index
 *	is found using the getFisheryIndex function.
 *
 *	The values are read in from the input file and stored in the k_cover array. No checking
 *	is performed on the values read in.
 *
 */
void k_coverFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
	read2DArrayFirst(bm, str, valueStr, fp, "k_cover", no_checking, bm->nbox, k_cover);
}

/**
 *	This function is after the FLAG_EFFORT_HDISTRIB tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		Effort_hdistribmidwcCEP1
 *
 *	where the string after the "Effort_hdistrib" string is the name of the fishery. The fishery index
 *	is found using the getFisheryIndex function. The index is also parsed from the last character of
 *	the parameter string.
 *
 *	The values are read in from the input file and stored in the bm->Effort_hdistrib array. Probability checking
 *	is performed on the values read in.
 *
 */
void Effort_hdistribFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int fisheryIndex, i, index;
    double *values = 0;
    char *lastLetter;

    strcpy ( tempStr, str );

	//printf("str = %s, valueStr = %s\n", str, valueStr);

    lastLetter = tempStr + strlen ( tempStr ) - 1;
    index = atoi ( lastLetter ) - 1;
    *lastLetter = '\0';

    // Get the fisheryIndex
    strPtr = tempStr + strlen("Effort_hdistrib");
    fisheryIndex = getFisheryIndex ( bm, strPtr );

    if ( fisheryIndex == -1 )
        quit ( "Effort_hdistribFunction -fishery parameter is not found %s, original parameter = %s\n", strPtr, str);

    readArray ( &values,bm->nbox, valueStr, fp, probability_check, str );
    for ( i=0; i < bm->nbox; i++ )
        bm->Effort_hdistrib[i][fisheryIndex][index] = values[i];

    // Free allocated memory
    free ( values );
}

/**
 *	This function is called after the FLAG_EFFORT_VDISTRIB tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		Effort_vdistribmidwcCEP
 *
 *	where the string after the "Effort_vdistrib" string is the name of the fishery. The fishery index
 *	is found using the getFisheryIndex function.
 *
 *	The values are read in from the input file and stored in the origEffort_vdistrib array. Probability checking
 *	is performed on the values read in.
 *
 *	origEffort_vdistrib[b][midwcCEP_id] = Effort_vdistribmidwcCEPi[b];
 *	readkeyprm_darray_checked(infile, probability_check, Effort_vdistribmidwcCEP, &Effort_vdistribmidwcCEPi, &numlayer, bm->wcnz);
 *	*Effort_vdistribmidwcCEP = "Effort_vdistribmidwcCEP"
 */
void origEffort_vdistribFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int fisheryIndex, i;
    double *values = 0;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    strPtr = tempStr + strlen ( "Effort_vdistrib" );
    fisheryIndex = getFisheryIndex ( bm, strPtr );

    if ( fisheryIndex == -1 )
        quit ( "origEffort_vdistribFunction -fishery parameter is not found %s. original parameter = %s\n", strPtr, str);

    readArray ( &values, bm->wcnz, valueStr, fp, probability_check, str );
    for ( i=0; i < bm->wcnz; i++ )
        origEffort_vdistrib[i][fisheryIndex] = values[i];

    // Free allocated memory
    free ( values );
}

/**
 *	This function is called after the FLAG_HABITAT tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		habitat_midwcCEP
 *
 *	where the string after the "habitat_" string is the name of the fishery. The fishery index
 *	is found using the getFisheryIndex function.
 *
 *	The values are read in from the input file and stored in the bm->FC_HABITATlike array. Binary checking
 *	is performed on the values read in.
 *
 *	bm->FC_HABITATlike[midwcCEP_id][i] = (int)(habitat_midwcCEPi[i])
 *	readkeyprm_darray_checked(infile, binary_check, habitat_midwcCEP, &habitat_midwcCEPi, &counter, bm->K_num_cover_types);
 *	*habitat_midwcCEP = "habitat_midwcCEP"
 *
 */
void FC_HABITATlikeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
	read2DArrayIntFirst(bm, str, valueStr, fp, "habitat_", binary_check, bm->K_num_cover_types, bm->FC_HABITATlike);
}

/**
 *	This function is called after the FLAG_BITAC tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		BiTAC_Reg1_FPL
 *
 *	where the string after the "BiTAC_Reg1_" string is the name of the functional group. The group index
 *	is found using the getSpeciesIndex function. The index is parsed from the character before the second
 *	'_' character.
 *
 *	The values are read in from the input file and stored in the bm->FC_HABITATlike array. Binary checking
 *	is performed on the values read in.
 *
 *	bm->BiTAC_sp[bim][0][FPL_id][old_id] = BiTAC_Reg1_FPLi[bim];
 *	bm->BiTAC_sp[bim][1][FPL_id][old_id] = BiTAC_Reg2_FPLi[bim];
 *	readkeyprm_darray_checked(infile, proportion_check, BiTAC_Reg1_FPS, &BiTAC_Reg1_FPSi, &counter, verifcounter);
 *
 */
void BiTAC_spFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i, index;
    double *values = 0;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    if ( strstr ( tempStr, "BiTAC_Reg1" ) != NULL )
        index = 0;
    else
        index = 1;

    strPtr = tempStr + strlen ( "BiTAC_Reg1_" );

    speciesIndex = getSpeciesIndex ( bm, strPtr );
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "BiTAC_spFunction - species Index is not found %s, original parameter = %s\n", strPtr, str);
    }

    readArray ( &values, 6, valueStr, fp, proportion_check, str );
    for ( i=0; i < 6; i++ )
        bm->BiTAC_sp[i][index][speciesIndex][old_id] = values[i];

    // Free allocated memory
    free ( values );

}
/**
 *	This function is called after the FLAG_BITAC tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		gear_conflict_midwcFP
 *
 *	where the string after the "gear_conflict_" string is the name of the fishery. The group index
 *	is found using the getSpeciesIndex function. The index is parsed from the character before the second
 *	'_' character.
 *
 *	The values are read in from the input file and stored in the gear_conflict array. proportional checking
 *	is performed on the values read in.
 *
 *	gear_conflict[midwcFP_id][i] = gear_conflict_midwcFPi[i];
 *	readkeyprm_darray_checked(infile, proportion_check, gear_conflict_midwcFP, &gear_conflict_midwcFPi, &counter, bm->K_num_fisheries);
 */
void gear_conflictFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
	read2DArrayFirst(bm, str, valueStr, fp, "gear_conflict_", proportion_check, bm->K_num_fisheries, gear_conflict);
}

/**
 *	This function is called after the FLAG_CO_SP tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		co_sp_FPS
 *
 *	where the string after "co_sp_" is the name of the functional group. The group index
 *	is found using the getSpeciesIndex and getGuildSpeciesIndex functions.
 *
 *	The values are read in from the input file and stored in the bm->SP_prms array.
 *
 *	b = co_sp_id + i;
 *	bm->SP_prms[FPS_id][b] = co_sp_FPSi[i];
 *	readkeyprm_darray_checked(infile, integer_check, co_sp_FPS, &co_sp_FPSi, &verifcounter, max_co_sp);
 *	*co_sp_FPS = "co_sp_FPS",
 */

void co_spFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;
    int b;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    strPtr = tempStr + strlen ( "co_sp_" );
    speciesIndex = getSpeciesIndex ( bm, strPtr );

    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "co_spFunction - species is not found %s, original parameter = %s\n", strPtr, str);
    }

    readArray ( &values, max_co_sp, valueStr, fp, integer_check, str );
    for ( i=0; i < max_co_sp; i++ )
    {
        b = co_sp_id + i;
        bm->SP_prms[speciesIndex][b] = values[i];
    }

    // Free allocated memory
    free ( values );
}

/**
 *	This function is called after the FLAG_TARGET tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		target_midwcCEP
 *
 *	where the string after the "target_" string is the name of the fishery. The fishery index
 *	is found using the getFisheryIndex function.
 *
 *	The values are read in from the input file and stored in the bm->FISHERYtarget array. Binary checking
 *	is performed on the values read in.
 *
 *	bm->FISHERYtarget[midwcCEP_id][sp] = (int)(target_midwcCEPi[sp]);
 *	readkeyprm_darray_checked(infile, binary_check, target_midwcCEP, &target_midwcCEPi, &counter, bm->K_num_fished_sp);
 *
 */
void targetFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
	read2DArrayIntFirst(bm, str, valueStr, fp, "target_", binary_check, bm->K_num_fished_sp, bm->FISHERYtarget);
}

/**
 *	This function is called after the FLAG_TS tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		DiscardTS_agedistribFPS or CatchTS_agedistribFPS
 *
 *	where the string after "DiscardTS_agedistrib" or "CatchTS_agedistrib" is the name of the
 *	functional group. The group index is found using the getSpeciesIndex and getGuildSpeciesIndex
 *	functions.
 *
 *	If the str string contains "DiscardTS_agedistrib" the values are stored in the bm->DiscardTS_agedistrib
 *	array, else they are stored in the bm->CatchTS_agedistrib array.
 *
 *	bm->DiscardTS_agedistrib[i][FPS_id][b] = DiscardTS_agedistribFPSi[b];
 *	bm->CatchTS_agedistrib[i][FPS_id][b] = CatchTS_agedistribFPSi[b];
 *	readkeyprm_darray_checked(infile, proportion_check, CatchTS_agedistribFPS, &CatchTS_agedistribFPSi, &cohort, bm->K_num_cohorts);
 *
 */
void TS_agedistribFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;
    int b;
    int size = bm->K_num_cohorts;
    double ***arrayPtr = bm->CatchTS_agedistrib;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "Discard" ) != NULL )
    {
        arrayPtr = bm->DiscardTS_agedistrib;
        strPtr = tempStr + strlen ( "DiscardTS_agedistrib" );
    }
    else
    {
        strPtr = tempStr + strlen ( "CatchTS_agedistrib" );
    }

    // Get the fisheryIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );

    if ( speciesIndex == -1 )
    {
        size = K_num_invageclass;
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "TS_agedistribFunction - species is not found %s, original parameter = %s\n", strPtr, str);
    }

    readArray ( &values, size, valueStr, fp, proportion_check, str );
    for ( i=0; i<bm->K_num_fisheries; i++ )
        for ( b=0; b < size; b++ )
			arrayPtr[i][speciesIndex][b] = values[b];

    // Free allocated memory
    free ( values );
}
/**
 *	This function is called after the FLAG_REGTAC tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		RegTAC_FPS
 *
 *	where the string after the "target_" string is the name of the functional group. The group index
 *	is found using the getSpeciesIndex and getGuildSpeciesIndex functions.
 *
 *	The values are read in from the input file and stored in the bm->RegionalData array. No checking
 *	is performed on the values read in.
 *
 *	bm->RegionalData[FPScat_id][i][reg_catch_id] = RegTAC_FPSi[i];
 *	readkeyprm_darray_checked(infile, no_checking, RegTAC_FPS, &RegTAC_FPSi, &nreg, bm->K_num_reg);
 */
void RegTACFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    strPtr = tempStr + strlen ( "RegTAC_" );

    speciesIndex = getSpeciesIndex ( bm, strPtr );

    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "RegTACFunction - species is not found %s, original parameter = %s\n", strPtr, str);
    }

    readArray ( &values, bm->K_num_reg, valueStr, fp, no_checking, str );
    for ( i=0; i < bm->K_num_reg; i++ )
        bm->RegionalData[speciesIndex][i][reg_catch_id] = values[i];

    // Free allocated memory
    free ( values );
}
/**
 *	This function is called after the FLAG_FC_CASE tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	The parameter tag string will have the format:
 *		FC_caseFPL
 *
 *	where the string after the "FC_case" string is the name of the functional group. The group index
 *	is found using the getSpeciesIndex and getGuildSpeciesIndex functions.
 *
 *	The values are read in from the input file and stored in the bFC_case array. Integer checking
 *	is performed on the values read in.
 *
 *	readkeyprm_darray_checked(infile, integer_check, FC_caseFPL, &FC_caseFPLi, &nfisheries, bm->K_num_fisheries);
 *	FC_case[speciesIndex][i] = values[i];
 */
void FC_caseFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;

    strcpy ( tempStr, str );

    // Get the fisheryIndex
    strPtr = tempStr + strlen ( "FC_case" );

    speciesIndex = getSpeciesIndex ( bm, strPtr );
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "FCcocatchFunction - species is not found %s, original parameter = %s\n", strPtr, str);
    }

    readArray ( &values, bm->K_num_fisheries, valueStr, fp, integer_check, str );

    for ( i=0; i < bm->K_num_fisheries; i++ )
        FC_case[speciesIndex][i] = values[i];

    // Free allocated memory
    free ( values );
}

/**
 *	This function is called after the FLAG_PORTS tag is encountered in the converted input file to
 *	handle each of the parameter tag lines and the values line beneath it.
 *
 *	This function will be passed the parameter tag string, value string which contains the
 *	number of values to be read in and the file pointer.
 *
 *	This function deals with a number of different parameter tag types:
 *			ports_x
 *			ports_y
 *			ports_start
 *			ports_end
 *			ports_pop
 *			ports_popchange
 *			ports_popnumchange
 *			ports_markets
 *			ports_midwcCEP
 *
 *	In the last case the fishery name is found by stripping the ports_ string from the start
 *	of the string and the values are stored in the bm->Port_Fishery array.
 *
 *	The other values are stored in the bm->Port_info array with the appropriate index.
 *
 *
 *	readkeyprm_darray_checked(infile, no_checking, ports_x, &ports_xi, &counter, bm->K_num_ports);
 *	readkeyprm_darray_checked(infile, no_checking, ports_y, &ports_yi, &counter, bm->K_num_ports);
 *	readkeyprm_darray_checked(infile, no_checking, ports_start, &ports_starti, &counter, bm->K_num_ports);
 *	readkeyprm_darray_checked(infile, no_checking, ports_end, &ports_endi, &counter, bm->K_num_ports);
 *	readkeyprm_darray_checked(infile, no_checking, ports_pop, &ports_popi, &counter, bm->K_num_ports);
 *	readkeyprm_darray_checked(infile, no_checking, ports_markets, &ports_marketsi, &counter, bm->K_num_ports);
 *
 *	readkeyprm_darray_checked(infile, binary_check, ports_midwcCEP, &ports_midwcCEPi, &counter, bm->K_num_ports);
 *
 *	for(i=0; i<bm->K_num_ports; i++){
 *		bm->Port_info[i][portx_id] = ports_xi[i];
 *		bm->Port_info[i][porty_id] = ports_yi[i];
 *		bm->Port_info[i][port_start_id] = ports_starti[i];
 *		bm->Port_info[i][port_end_id] = ports_endi[i];
 *		bm->Port_info[i][population_id] = ports_popi[i];
 *		bm->Port_info[i][popchange_id] = ports_popchangei[i];
 *		bm->Port_info[i][POP_num_changes_id] = ports_popnumchangei[i];
 *		bm->Port_info[i][prime_market_id] = ports_marketsi[i];
 *
 *		bm->Port_Fishery[midwcCEP_id][i] = (int)(ports_midwcCEPi[i]);
 */
void PortsFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int fisheryIndex, i;
    double *values = 0;
    int index = -1;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "ports_x" ) != NULL ){
        index = portx_id;
    }
    else if ( strstr ( tempStr, "ports_y" ) != NULL ){
        index = porty_id;
    }
    else if ( strstr ( tempStr, "ports_start" ) != NULL ){
        index = port_start_id;
    }
    else if ( strstr ( tempStr, "ports_end" ) != NULL ){
        index = port_end_id;
    }
    else if ( strstr ( tempStr, "ports_popchange" ) != NULL ){
        index = popchange_id;
    }
    else if ( strstr ( tempStr, "ports_popnumchange" ) != NULL ){
        index = POP_num_changes_id;
    }
    else if ( strstr ( tempStr, "ports_pop" ) != NULL ){
        index = population_id;
    }
    else if ( strstr ( tempStr, "ports_markets" ) != NULL ){
        index = prime_market_id;
    }
    else{
        // Get the fisheryIndex
        strPtr = tempStr + strlen ( "ports_" );
        fisheryIndex = getFisheryIndex ( bm, strPtr );

        if ( fisheryIndex == -1 )
            quit ( "PortsFunction - fishery parameter is not found %s, original parameter = %s\n", strPtr, str );

        readArray ( &values, bm->K_num_ports, valueStr, fp, binary_check, str );
        for ( i=0; i < bm->K_num_ports; i++ )
            bm->Port_Fishery[fisheryIndex][i] = ( int ) values[i];
    }

    if ( index != -1 )
    {
        readArray ( &values, bm->K_num_ports, valueStr, fp, no_checking, str );
        for ( i=0; i <  bm->K_num_ports; i++ )
            bm->Port_info[i][index] = values[i];
    }

    // Free allocated memory
    free ( values );
}
/**
 *	This function is called when the FLAG_GROUPSPECIFIC tag is found in the converted input file.
 *
 *	This is used to handle any bm->SP_FISHERYprms data to be read from the input file.
 *
 *	The function loops through the manageTags array and finds which parameter is to be loaded.
 *	It then either strips the start or end of the parameter string to get the functional
 *	group index.
 *
 *	The values are then read in and stored in the array.
 *
 */
void groupSpecificFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr = NULL;
    int speciesIndex, i;
    double *values = 0;
    int paramIndex = 0;
    int check = no_checking;

    strcpy ( tempStr, str );

    for ( i = 0; i < NUM_TAGS; i++ )
    {
        if ( strstr ( tempStr, manageTags[i].str ) != NULL )
        {
            paramIndex = manageTags[i].paramID;
            if ( manageTags[i].endFlag == END )
            {
                strPtr = tempStr + strlen ( manageTags[i].str );
            }
            else
            {
                strPtr = strchr ( tempStr, '_' );
                *strPtr = '\0';
                // Point the pointer to the start of the species string.
                strPtr = tempStr;
            }
            check = manageTags[i].check;
            break;
        }
    }

    // Get the speciesIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "groupSpecificFunction - species is not found %s. original parameter = %s\n", strPtr, str );
    }

    readArray ( &values, bm->K_num_fisheries, valueStr, fp, check, str );
    for ( i=0; i<bm->K_num_fisheries; i++ )
        bm->SP_FISHERYprms[speciesIndex][i][paramIndex] = values[i];

    // Free allocated memory
    free ( values );
}

/******************************************************************************************
	Second Pass Functions
*/

/**
 *	This function is called when the FLAG_Q_CHANGE tag is encountered in the converted input file.
 *
 *	There are three potential parameter string formats, corresponding to the following index values:
 *		Qchange_start_FPS	 - start_id
 *		Qchange_period_FPS	 - period_id
 *		Qchange_mult_FPS	 - mult_id
 *
 *	The functional group index is found by stripping the "Qchange_start_", "Qchange_period_" or
 *	"Qchange_mult_" string from the parameter string.
 *
 *	If the parameter string is the Qchange_start_FPS format then integer checking is used, else no
 *	checking is done.
 *
 *	The number of parameters read in is calculated as the max value stored in
 *	bm->SP_FISHERYprms[speciesIndex][i][Q_num_changes_id] for i 0:bm->K_num_fisheries.
 *
 *	for(b=0; b<bm->SP_FISHERYprms[BFSguild_id][i][Q_num_changes_id]; b++){
			Qchange[BFScat_id][i][b][start_id] = Qchange_start_BFSi[b];
			Qchange[BFScat_id][i][b][period_id] = Qchange_period_BFSi[b];
			Qchange[BFScat_id][i][b][mult_id] = Qchange_mult_BFSi[b];
		}


	verifcounter = counter;
	readkeyprm_darray_checked(infile, integer_check, Qchange_start_FPS, &Qchange_start_FPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, Qchange_period_FPS, &Qchange_period_FPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, Qchange_mult_FPS, &Qchange_mult_FPSi, &counter, verifcounter);

 */
void QchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr = NULL;
    int speciesIndex, i;
    double *values = 0;
    int b;
    int index = -1;
    int check = no_checking;
    int counter;

	/* TO DO - To allow for flexible q changes in different fisheries allow
	   Qchange be the number of changes per fishery and q_change be the rel
	   scalar for that particular fishery on the change multiplier
	   e.g. mult = 10
	   q_change for midwcCEP = 1, so end_result_mult = 10
	   q_change for jigCEP = 0.1, so end_result_mult = 1.0
	   q_change for midwcCEP = 100, so end_result_mult = 1000
	*/

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "Qchange_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( "Qchange_start_" );
        check = integer_check;
    }
    else if ( strstr ( tempStr, "Qchange_period_" ) != NULL )
    {
        index = period_id;
        strPtr = tempStr + strlen ( "Qchange_period_" );
    }
    else if ( strstr ( tempStr, "Qchange_mult_" ) != NULL )
    {
        index = mult_id;
        strPtr = tempStr + strlen ( "Qchange_mult_" );
    }
    // Get the fisheryIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );

    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "QChangeFunction - species is not found %s\n", strPtr );
    }
    counter = 1;
    for ( i=0; i<bm->K_num_fisheries; i++ )
    {
        counter = max ( counter,(int) bm->SP_FISHERYprms[speciesIndex][i][Q_num_changes_id] );
    }

    readArray ( &values, counter, valueStr, fp, check, str );
    for ( i=0; i<bm->K_num_fisheries; i++ )
        for ( b=0; b < bm->SP_FISHERYprms[speciesIndex][i][Q_num_changes_id]; b++ )
            Qchange[speciesIndex][i][b][index] = values[b];

    // Free allocated memory
    free ( values );
}

/*
for(i=0; i<nfleets; i++){
	for(b=0; b<bm->SP_FISHERYprms[BFSguild_id][i][DISCRD_num_changes_id]; b++){
			DISCRDchange[BFScat_id][i][b][start_id] = DISCRDchange_start_BFSi[b];
			DISCRDchange[BFScat_id][i][b][thresh_mult_id] = DISCRDchange_threshmult_BFSi[b];
			DISCRDchange[BFScat_id][i][b][retain_mult_id] = DISCRDchange_retainmult_BFSi[b];
			DISCRDchange[BFScat_id][i][b][discard_mult_id] = DISCRDchange_discardmult_BFSi[b];
		}
		}

	counter = 1;
	for(i=0; i<bm->K_num_fisheries; i++){
		if( BFS_discard_changesi[i] > max_num_changes )
			max_num_changes = (int)(BFS_discard_changesi[i]);
		if( BFS_discard_changesi[i] > counter )
			counter = (int)(BFS_discard_changesi[i]);
	}
	verifcounter = counter;
	readkeyprm_darray_checked(infile, integer_check, DISCRDchange_start_BFS, &DISCRDchange_start_BFSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, DISCRDchange_threshmult_BFS, &DISCRDchange_threshmult_BFSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, DISCRDchange_retainmult_BFS, &DISCRDchange_retainmult_BFSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, DISCRDchange_discardmult_BFS, &DISCRDchange_discardmult_BFSi, &counter, verifcounter);

*/
void DISCRDchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr = NULL;
    int speciesIndex, i;
    double *values = 0;
    int b;
    int index = -1;
    int check = no_checking;
    int counter;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "DISCRDchange_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( "DISCRDchange_start_" );
        check = integer_check;
    }
    else if ( strstr ( tempStr, "DISCRDchange_threshmult_" ) != NULL )
    {
        index = thresh_mult_id;
        strPtr = tempStr + strlen ( "DISCRDchange_threshmult_" );
    }
    else if ( strstr ( tempStr, "DISCRDchange_retainmult_" ) != NULL )
    {
        index = retain_mult_id;
        strPtr = tempStr + strlen ( "DISCRDchange_retainmult_" );
    }
    else if ( strstr ( tempStr, "DISCRDchange_discardmult_" ) != NULL )
    {
        index = discard_mult_id;
        strPtr = tempStr + strlen ( "DISCRDchange_discardmult_" );
    }

    // Get the speciesIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );

    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "DISCRDchangeFunction - species is not found %s - %s\n", strPtr, str );
    }
    counter = 1;
    for ( i=0; i<bm->K_num_fisheries; i++ )
    {
        counter = max ( counter, (int)bm->SP_FISHERYprms[speciesIndex][i][DISCRD_num_changes_id] );
    }

    readArray ( &values, counter, valueStr, fp, check, str );
    for ( i=0; i<bm->K_num_fisheries; i++ )
        for ( b=0; b < bm->SP_FISHERYprms[speciesIndex][i][DISCRD_num_changes_id]; b++ )
            DISCRDchange[speciesIndex][i][b][index] = values[b];

    // Free allocated memory
    free ( values );
}

/*
	readkeyprm_darray_checked(infile, no_checking, EffortChange_start_midwcCEP, &EffortChange_start_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, EffortChange_period_midwcCEP, &EffortChange_period_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, Effort_mult_midwcCEP, &Effort_mult_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, binary_check, flagpulsemidwcCEP, &flagpulsemidwcCEPi, &counter, verifcounter);

	EFFORTchange[midwcCEP_id][i][start_id] = EffortChange_start_midwcCEPi[i];
	EFFORTchange[midwcCEP_id][i][period_id] = EffortChange_period_midwcCEPi[i];
	EFFORTchange[midwcCEP_id][i][mult_id] = Effort_mult_midwcCEPi[i];
	EFFORTchange[midwcCEP_id][i][pulse_id] = flagpulsemidwcCEPi[i];

	if( bm->flagchangeeffort ){

		for(i=0; i<bm->FISHERYprms[midwcCEP_id][EFF_num_changes_id]; i++){
			if( Effort_mult_midwcCEPi[i] < 0 )
				quit("Effort_mult_midwcCEP must be >0, if not using it set it to 1.0, if want decrease make it a fraction\n");
			if( EffortChange_period_midwcCEPi[i] == 0 )
				quit("EffortChange_period_midwcCEP must be >0, if not using it set it to 1, if want decrease make it a fraction\n");
		}
	}
*/

void EFFORTchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr = NULL;
    int fisheryIndex, i;
    double *values = 0;
    int index = -1;
    int check = no_checking;
    int counter;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "EffortChange_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( "EffortChange_start_" );
    }
    else if ( strstr ( tempStr, "EffortChange_period_" ) != NULL )
    {
        index = period_id;
        strPtr = tempStr + strlen ( "EffortChange_period_" );
    }
    else if ( strstr ( tempStr, "Effort_mult_" ) != NULL )
    {
        index = mult_id;
        strPtr = tempStr + strlen ( "Effort_mult_" );
    }
    else if ( strstr ( tempStr, "flagpulse" ) != NULL )
    {
        index = pulse_id;
        strPtr = tempStr + strlen ( "flagpulse" );
        check = binary_check;
    }

    // Get the fisheryIndex
    fisheryIndex = getFisheryIndex ( bm, strPtr );
    if ( fisheryIndex == -1 )
        quit ( "EFFORTchangeFunction - fishery parameter is not found %s - %s\n", strPtr, str );

    counter = (int)bm->FISHERYprms[fisheryIndex][EFF_num_changes_id];

    readArray ( &values, counter, valueStr, fp, check, str );
    for ( i=0; i<bm->FISHERYprms[fisheryIndex][EFF_num_changes_id]; i++ )
        EFFORTchange[fisheryIndex][i][index] = values[i];

    // Free allocated memory
    free ( values );
}

/*
	readkeyprm_darray_checked(infile, integer_check, mFCchange_start_FPS, &mFCchange_start_FPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, mFCchange_period_FPS, &mFCchange_period_FPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, mFCchange_mult_FPS, &mFCchange_mult_FPSi, &counter, verifcounter);

	for(b=0; b<bm->SP_FISHERYprms[BFSguild_id][i][mFC_num_changes_id]; b++){
		mFCchange[BFScat_id][i][b][start_id] = mFCchange_start_BFSi[b];
		mFCchange[BFScat_id][i][b][period_id] = mFCchange_period_BFSi[b];
		mFCchange[BFScat_id][i][b][mult_id] = mFCchange_mult_BFSi[b];
	}
*/

void mFCchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr = NULL;
    int speciesIndex, i;
    double *values = 0;
    int b;
    int index = -1;
    int check = no_checking;
    int counter;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "mFCchange_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( "mFCchange_start_" );
        check = integer_check;
    }
    else if ( strstr ( tempStr, "mFCchange_period_" ) != NULL )
    {
        index = period_id;
        strPtr = tempStr + strlen ( "mFCchange_period_" );
    }
    else if ( strstr ( tempStr, "mFCchange_mult_" ) != NULL )
    {
        index = mult_id;
        strPtr = tempStr + strlen ( "mFCchange_mult_" );
    }

    // Get the speciesIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "mFCchangeFunction - species is not found %s - %s\n", strPtr, str );
    }

    counter = 1;
    for ( i=0; i<bm->K_num_fisheries; i++ )
    {
        counter = max ( counter, (int)bm->SP_FISHERYprms[speciesIndex][i][mFC_num_changes_id] );
    }

    readArray ( &values, counter, valueStr, fp, check, str );
    for ( i=0; i<bm->K_num_fisheries; i++ )
        for ( b=0; b < bm->SP_FISHERYprms[speciesIndex][i][mFC_num_changes_id]; b++ )
            mFCchange[speciesIndex][i][b][index] = values[b];

    // Free allocated memory
    free ( values );
}

/*
	for(i=0; i<nfleets; i++){
		for(b=0; b<bm->K_num_cohorts; b++){
			if(FC_caseFPSi[i])
				FFCDR[FPS_id][i][b] = FFCDR_FPSchrtBi[b];
			else
				FFCDR[FPS_id][i][b] = FFCDR_FPSchrti[b];


	readkeyprm_darray_checked(infile, proportion_check, FFCDR_FPLchrt, &FFCDR_FPLchrti, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FFCDR_CEPchrt, &FFCDR_CEPchrti, &ninvageclass, K_num_invageclass);
	readkeyprm_darray_checked(infile, proportion_check, FFCDR_PWNchrt, &FFCDR_PWNchrti, &ninvageclass, K_num_invageclass);

	readkeyprm_darray_checked(infile, proportion_check, FFCDR_FPLchrtB, &FFCDR_FPLchrtBi, &cohort, bm->K_num_cohorts);


	if(K_num_invageclass < bm->K_num_cohorts){
		for(b=0; b<K_num_invageclass; b++){
			FFCDR[CEPcat_id][i][b] = FFCDR_CEPchrti[b];
			FFCDR[PWNcat_id][i][b] = FFCDR_PWNchrti[b];
		}
		for(b=K_num_invageclass; b<bm->K_num_cohorts; b++){
			FFCDR[CEPcat_id][i][b] = 1.0;
			FFCDR[PWNcat_id][i][b] = 1.0;
		}
	} else {
		for(b=0; b<bm->K_num_cohorts; b++){
			FFCDR[CEPcat_id][i][b] = FFCDR_CEPchrti[b];
			FFCDR[PWNcat_id][i][b] = FFCDR_PWNchrti[b];
		}
	}
*/

void FFCDRFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;
    int b;
    int isB = FALSE;
    int counter;

    strcpy ( tempStr, str );

    strPtr = tempStr + strlen ( "FFCDR_" );

    if ( strstr ( strPtr, "chrtB" ) !=  NULL )
    {
        * ( strstr ( strPtr, "chrtB" ) ) = '\0';
        isB = TRUE;
    }
    else
    {
        * ( strstr ( strPtr, "chrt" ) ) = '\0';
    }

    // Get the speciesIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );
    counter = bm->K_num_cohorts;
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        counter = K_num_invageclass;
        if ( speciesIndex == -1 )
            quit ( "FFCDRFunction - species is not found %s - %s\n", strPtr, str );
    }

    readArray ( &values, counter, valueStr, fp, proportion_check, str );

    if ( counter == K_num_invageclass ){
        for ( i=0; i<bm->K_num_fisheries; i++ ){
            if ( K_num_invageclass < bm->K_num_cohorts ){
                for ( b=0; b<K_num_invageclass; b++ ){
                    bm->FFCDR[speciesIndex][i][b] = values[b];
                }
                for ( b=K_num_invageclass; b<bm->K_num_cohorts; b++ ){
                    bm->FFCDR[speciesIndex][i][b] = 1.0;
                }
            }
            else{
                for ( b=0; b<bm->K_num_cohorts; b++ ){
                    bm->FFCDR[speciesIndex][i][b] = values[b];
                }
            }
        }
    }
    else{
        for ( i=0; i<bm->K_num_fisheries; i++ ){
            for ( b=0; b<counter; b++ ){
                if ( FC_case[speciesIndex][i] ){
                    if ( isB == TRUE ){
                        bm->FFCDR[speciesIndex][i][b] = values[b];
                    }
                }
                else{
                    if ( isB == FALSE ){
                        bm->FFCDR[speciesIndex][i][b] = values[b];
                    }
                }
            }
        }
    }
    // Free allocated memory
    free ( values );
}
/*
	counter = (int)(bm->SP_prms[FPS_id][basket_size_id]);
	verifcounter = counter;
	readkeyprm_darray_checked(infile, integer_check, basketTAC_FPS, &basketTAC_FPSi, &counter, verifcounter);

	nstock = (int)(bm->SP_prms[guild][basket_size_id]);
		for(nreg=0; nreg<nstock; nreg++)
			bm->sp_basket[guild][nreg] = (int)(basketTAC_FPSi[nreg]);

*/

void sp_basketFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, nreg;
    double *values = 0;
    int counter;

    strcpy ( tempStr, str );

    // Get the speciesIndex
    strPtr = tempStr + strlen ( "basketTAC_" );

    // Get the speciesIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "sp_basketFunction - species is not found %s - %s\n", strPtr, str );
    }

    counter = ( int ) ( bm->SP_prms[speciesIndex][basket_size_id] );
    readArray ( &values, counter, valueStr, fp, integer_check, str );

    for ( nreg=0; nreg<counter; nreg++ )
        bm->sp_basket[speciesIndex][nreg] = ( int ) ( values[nreg] );

    // Free allocated memory
    free ( values );
}

/*
	if(knife_curve)
		checktype = no_checking;
	else
		checktype = proportion_check;

	readkeyprm_darray_checked(infile, proportion_check, sel_CEPad, &sel_CEPadi, &nfisheries, bm->K_num_fisheries);
	readkeyprm_darray_checked(infile, checktype, sel_CEPjuv, &sel_CEPjuvi, &nfisheries, bm->K_num_fisheries);
	for(i=0; i<nfleets; i++){
		selectivity[guild][i][0] = sel_FPSjuvi[i];
		selectivity[guild][i][1] = sel_FPSadi[i];
	}
*/
void selectivityFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;
    int adultIndex = 0;
    int checkType = proportion_check;

    strcpy ( tempStr, str );

    // Get the speciesIndex
    strPtr = tempStr + strlen ( "sel_" );

    if ( strstr ( strPtr, "juv" ) !=  NULL )
    {
        * ( strstr ( strPtr, "juv" ) ) = '\0';

        if ( knife_curve )
            checkType = no_checking;
    }
    else
    {
        * ( strstr ( strPtr, "ad" ) ) = '\0';
        adultIndex = 1;
    }


    speciesIndex = getSpeciesIndex ( bm, strPtr );
    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "selectivityFunction - species is not found %s\n", strPtr );
    }

    readArray ( &values, bm->K_num_fisheries, valueStr, fp, checkType, str );
    for ( i=0; i < bm->K_num_fisheries; i++ ){
        selectivity[speciesIndex][i][adultIndex] = values[i];
    }

    // Free allocated memory
    free ( values );
}

/*
		counter = (int)(readFCValue(bm->ecotest, infile, no_checking, "midwcCEP_sel_changes"));
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, SELchange_start_midwcCEP, &SELchange_start_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SELchange_curve_midwcCEP, &SELchange_curve_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SELchange_addlsm_midwcCEP, &SELchange_addlsm_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SELchange_addsigma_midwcCEP, &SELchange_addsigma_midwcCEPi, &counter, verifcounter);

	for(i=0; i<bm->FISHERYprms[midwcCEP_id][SEL_num_changes_id]; i++){
		SELchange[midwcCEP_id][i][start_id] = SELchange_start_midwcCEPi[i];
		SELchange[midwcCEP_id][i][selcurvechange_id] = SELchange_curve_midwcCEPi[i];
		SELchange[midwcCEP_id][i][addlsm_id] = SELchange_addlsm_midwcCEPi[i];
		SELchange[midwcCEP_id][i][addsigma_id] = SELchange_addsigma_midwcCEPi[i];
	}

*/

void SELchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr  = NULL;
    int fisheryIndex, i;
    double *values = 0;
    int index = -1;
    int counter;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "SELchange_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( "SELchange_start_" );
    }
    else if ( strstr ( tempStr, "SELchange_curve_" ) != NULL )
    {
        index = selcurvechange_id;
        strPtr = tempStr + strlen ( "SELchange_curve_" );
    }
    else if ( strstr ( tempStr, "SELchange_addlsm_" ) != NULL )
    {
        index = addlsm_id;
        strPtr = tempStr + strlen ( "SELchange_addlsm_" );
    }
    else if ( strstr ( tempStr, "SELchange_addsigma_" ) != NULL )
    {
        index = addsigma_id;
        strPtr = tempStr + strlen ( "SELchange_addsigma_" );
    }

    // Get the fisheryIndex
    fisheryIndex = getFisheryIndex ( bm, strPtr );
    if ( fisheryIndex == -1 )
        quit ( "SELchangeFunction - fishery parameter is not found %s - %s\n", strPtr, str );

    counter = (int)bm->FISHERYprms[fisheryIndex][SEL_num_changes_id];

    readArray ( &values, counter, valueStr, fp, no_checking, str );
    for ( i=0; i<counter; i++ )
        SELchange[fisheryIndex][i][index] = values[i];

    // Free allocated memory
    free ( values );
}

void changeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp,
                      char *startStr, double ***array, int paramID )
{
    char tempStr[50];
    char *strPtr  = NULL;
    int fisheryIndex, i;
    double *values = 0;
    int index = -1;
    int counter;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( startStr ) + strlen ( "_start_" );
    }
    else if ( strstr ( tempStr, "_period_" ) != NULL )
    {
        index = period_id;
        strPtr = tempStr + strlen ( startStr ) + strlen ( "_period_" );
    }
    else if ( strstr ( tempStr, "_mult_" ) != NULL )
    {
        index = mult_id;
        strPtr = tempStr + strlen ( startStr ) + strlen ( "_mult_" );
    }
    // Get the fisheryIndex
    fisheryIndex = getFisheryIndex ( bm, strPtr );
    if ( fisheryIndex == -1 )
        quit ( "%schangeFunction - fishery parameter is not found %s - %s\n", startStr, strPtr, str );

    counter = (int) bm->FISHERYprms[fisheryIndex][paramID];

    readArray ( &values, counter, valueStr, fp, no_checking, str );
    for ( i=0; i<counter; i++ )
        array[fisheryIndex][i][index] = values[i];

    // Free allocated memory
    free ( values );
}

/*
	counter = (int)(readFCValue(bm->ecotest, infile, no_checking, "midwcCEP_p_changes"));
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, Pchange_start_midwcCEP, &Pchange_start_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, Pchange_period_midwcCEP, &Pchange_period_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, Pchange_mult_midwcCEP, &Pchange_mult_midwcCEPi, &counter, verifcounter);


	for(i=0; i<bm->FISHERYprms[midwcCEP_id][P_num_changes_id]; i++){
		Pchange[midwcCEP_id][i][start_id] = Pchange_start_midwcCEPi[i];
		Pchange[midwcCEP_id][i][period_id] = Pchange_period_midwcCEPi[i];
		Pchange[midwcCEP_id][i][mult_id] = Pchange_mult_midwcCEPi[i];
	}
*/
void PchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    changeFunction ( bm, str, valueStr, fp, "Pchange", Pchange, P_num_changes_id );
}

/*

	counter = (int)(readFCValue(bm->ecotest, infile, no_checking, "midwcCEP_cap_changes"));
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, CAPchange_start_midwcCEP, &CAPchange_start_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CAPchange_period_midwcCEP, &CAPchange_period_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CAPchange_mult_midwcCEP, &CAPchange_mult_midwcCEPi, &counter, verifcounter);

	for(i=0; i<bm->FISHERYprms[midwcCEP_id][CAP_num_changes_id]; i++){
		CAPchange[midwcCEP_id][i][start_id] = CAPchange_start_midwcCEPi[i];
		CAPchange[midwcCEP_id][i][period_id] = CAPchange_period_midwcCEPi[i];
		CAPchange[midwcCEP_id][i][mult_id] = CAPchange_mult_midwcCEPi[i];
	}
*/
void CAPchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    changeFunction ( bm, str, valueStr, fp, "CAPchange", CAPchange, CAP_num_changes_id );
}

/*
	counter = (int)(readFCValue(bm->ecotest, infile, no_checking, "midwcCEP_swept_changes"));
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, SWEPTchange_start_midwcCEP, &SWEPTchange_start_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SWEPTchange_period_midwcCEP, &SWEPTchange_period_midwcCEPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SWEPTchange_mult_midwcCEP, &SWEPTchange_mult_midwcCEPi, &counter, verifcounter);

	for(i=0; i<bm->FISHERYprms[midwcCEP_id][SWEPT_num_changes_id]; i++){
		SWEPTchange[midwcCEP_id][i][start_id] = SWEPTchange_start_midwcCEPi[i];
		SWEPTchange[midwcCEP_id][i][period_id] = SWEPTchange_period_midwcCEPi[i];
		SWEPTchange[midwcCEP_id][i][mult_id] = SWEPTchange_mult_midwcCEPi[i];
	}
*/
void SWEPTchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    changeFunction ( bm, str, valueStr, fp, "SWEPTchange", SWEPTchange, SWEPT_num_changes_id );
}

/*
	for(i=0; i<(int)(bm->Port_info[0][POP_num_changes_id]); i++){
		bm->POPchange[0][i][start_id] = PortPopChange_start_Port1i[i];
		bm->POPchange[0][i][period_id] = PortPopChange_period_Port1i[i];
		bm->POPchange[0][i][mult_id] = PortPopChange_mult_Port1i[i];
	}
	readkeyprm_darray_checked(infile, no_checking, PortPopChange_start_Port1, &PortPopChange_start_Port1i, &max_num_changes, POP_changes);
	readkeyprm_darray_checked(infile, no_checking, PortPopChange_period_Port1, &PortPopChange_period_Port1i, &max_num_changes, POP_changes);
		readkeyprm_darray_checked(infile, no_checking, PortPopChange_mult_Port1, &PortPopChange_mult_Port1i, &max_num_changes, POP_changes);
*/

void POPchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    int i;
    double *values = 0;
    int index = -1;
    int counter;
    int paramIndex = 0;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "PortPopChange_start_" ) !=  NULL )
    {
        paramIndex = start_id;
        sscanf ( tempStr, "PortPopChange_start_Port%d", &index );
    }
    else if ( strstr ( tempStr, "PortPopChange_period_" ) != NULL )
    {
        paramIndex = period_id;
        sscanf ( tempStr, "PortPopChange_period_Port%d", &index );
    }
    else if ( strstr ( tempStr, "PortPopChange_mult_" ) != NULL )
    {
        paramIndex = mult_id;
        sscanf ( tempStr, "PortPopChange_mult_Port%d", &index );
    }

    counter = (int)bm->Port_info[index - 1][POP_num_changes_id];

    readArray ( &values, counter, valueStr, fp, no_checking, str );
    for ( i=0; i<counter; i++ )
        bm->POPchange[index-1][i][paramIndex] = values[i];

    // Free allocated memory
    free ( values );
}

/*
		for(b=0; b<bm->SP_FISHERYprms[BFSguild_id][i][TAC_num_changes_id]; b++){
			TACchange[BFScat_id][i][b][start_id] = TACchange_start_BFSi[b];
			TACchange[BFScat_id][i][b][period_id] = TACchange_period_BFSi[b];
			TACchange[BFScat_id][i][b][mult_id] = TACchange_mult_BFSi[b];
		}

		verifcounter = counter;
		readkeyprm_darray_checked(infile, integer_check, TACchange_start_BFS, &TACchange_start_BFSi, &counter, verifcounter);
		readkeyprm_darray_checked(infile, no_checking, TACchange_period_BFS, &TACchange_period_BFSi, &counter, verifcounter);
		readkeyprm_darray_checked(infile, no_checking, TACchange_mult_BFS, &TACchange_mult_BFSi, &counter, verifcounter);

*/
void TACchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr  = NULL;
    int speciesIndex, i;
    double *values = 0;
    int index = -1;
    int counter;
    int b;
    int checkType = no_checking;

    strcpy ( tempStr, str );

    if ( strstr ( tempStr, "TACchange_start_" ) !=  NULL )
    {
        index = start_id;
        strPtr = tempStr + strlen ( "TACchange_start_" );
        checkType = integer_check;
    }
    else if ( strstr ( tempStr, "TACchange_period_" ) != NULL )
    {
        index = selcurvechange_id;
        strPtr = tempStr + strlen ( "TACchange_period_" );
    }
    else if ( strstr ( tempStr, "TACchange_mult_" ) != NULL )
    {
        index = addlsm_id;
        strPtr = tempStr + strlen ( "TACchange_mult_" );
    }
    else if ( strstr ( tempStr, "SELchange_addsigma_" ) != NULL )
    {
        index = addsigma_id;
        strPtr = tempStr + strlen ( "SELchange_addsigma_" );
    }

    // Get the fisheryIndex
    speciesIndex = getSpeciesIndex ( bm, strPtr );

    if ( speciesIndex == -1 )
    {
        speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
        if ( speciesIndex == -1 )
            quit ( "RegTACFunction - species is not found %s\n", strPtr );
    }
    counter = 1;
    for ( i=0; i<bm->K_num_fisheries; i++ )
    {
        counter = max ( counter, (int)bm->SP_FISHERYprms[speciesIndex][i][TAC_num_changes_id] );
    }

    readArray ( &values, counter, valueStr, fp, no_checking, str );
    for ( i=0; i<bm->K_num_fisheries; i++ )
        for ( b=0; b < bm->SP_FISHERYprms[BFSguild_id][i][TAC_num_changes_id]; b++ )
            TACchange[speciesIndex][i][b][index] = values[b];

    // Free allocated memory
    free ( values );
}

/*
	bm->FCcocatch[FPL_id][sp] = FCcocatchFPLi[sp];
	readkeyprm_darray_checked(infile, no_checking, FCcocatchFPL, &FCcocatchFPLi, &nspecies, bm->K_num_impacted_sp);
*/

void FCcocatchFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp )
{
    char tempStr[50];
    char *strPtr;
    int speciesIndex, i;
    double *values = 0;

    if ( need_discard )   {

        strcpy ( tempStr, str );

        // Get the fisheryIndex
        strPtr = tempStr + strlen ( "FCcocatch" );
        speciesIndex = getSpeciesIndex ( bm, strPtr );

        if ( speciesIndex == -1 )
        {
            speciesIndex = getGuildSpeciesIndex ( bm, strPtr );
            if ( speciesIndex == -1 )
                quit ( "FCcocatchFunction - species is not found %s\n", strPtr );
        }

        readArray ( &values, bm->K_num_impacted_sp, valueStr, fp, no_checking, str );
        for ( i=0; i < bm->K_num_impacted_sp; i++ ){
            bm->FCcocatch[speciesIndex][i] = values[i];
        }

        // Free allocated memory
        free ( values );
    }
}
