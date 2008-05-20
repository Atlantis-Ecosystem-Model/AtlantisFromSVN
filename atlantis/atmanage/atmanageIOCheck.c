/************************************************************************************
    File:		atmanageIOCheck.c 
	Created:	14/3/2008
	Author:		Bec Gorton,   CSIRO Marine Laboratories,  2008
				Based on work by Beth Fulton.
	Purpose:	
					
				These set of functions each build an array of HashArrayStruct structures. These
				structures store two things, a parameter string and a flag to set when this 
				parameter has been loaded from the input file.

				A new array is allocated (and freed in the at_readParams function) big enough to
				hold information about each parameter that will be read. There is one of these 
				functions for each tag group in each input file. The idea is that once we are
				only reading in information for each functional group/fishery only the
				applicable parameter structures will be created and this checked.

				Once the array of parameter structs is created each of the parameter strings are
				inserted into a newly created hash table. Memory for each hash table is also created 
				in these functions (and freed in at_readParams) of the correct size to 
				hold the parameter strings. The parameter string and the index of that string
				in the HashArrayStruct structure array are stored in the hash table.

				When the at_readParams function reads in a parameter string in the input file
				it is found in the hash table and the index of that string in the HashArrayStruct structure array
				is returned. The foundFlag for that parameter string is then set indicating that this
				parameter has been sucessfully read.

				Once all of the parameters have been read in for the current parameter tag the 
				array of HashArrayStruct structures is checked to make sure that all of the flagFound 
				flags have been set indicating that all required parameters in this tag group have
				been found. If any of the flags are false an error message is displayed an
				the application quits.

 
    Note: 
 	
    Revisions: 


************************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>

#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#include "atmanageParamIO.h"

int manageArrayHashIndex;
int manageArrayHashSize;


void addGroupSpecificFishSpChecks ( MSEBoxModel *bm, int speciesIndex, int tagID )
{
    char	str[50];

    if ( manageTags[tagID].endFlag == END )
        sprintf ( str, "%s%s", manageTags[tagID].str, bm->spNAME[speciesIndex] );
    else
        sprintf ( str, "%s%s", bm->spNAME[speciesIndex], manageTags[tagID].str );

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex, str );
}


hash *addGroupSpecificChecks(MSEBoxModel *bm, int index)
{	
	int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = 0;

    manageArrayHashSize += bm->K_num_vert_sp;

    if (
        manageTags[index].paramID != FCthreshli_id &&
        manageTags[index].paramID !=  k_retain_id &&
        manageTags[index].paramID !=  k_waste_id &&
        manageTags[index].paramID !=  incidmort_id )
    {
        manageArrayHashSize += 2;
    }

    if ( manageTags[index].includeVERT )
    {
        if (
            manageTags[index].paramID != trip_lim_id &&
            manageTags[index].paramID != prop_spawn_close_id &&
            manageTags[index].paramID != TAC_id
        )
        {
            manageArrayHashSize += 4;
        }
        manageArrayHashSize += 10;
    }
    

	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        addGroupSpecificFishSpChecks( bm, speciesIndex, index );
    }

    if (
        manageTags[index].paramID !=  FCthreshli_id &&
        manageTags[index].paramID !=  k_retain_id &&
        manageTags[index].paramID !=  k_waste_id &&
        manageTags[index].paramID !=  incidmort_id )
    {
        // These are always included.
        addGroupSpecificFishSpChecks( bm, CEPguild_id, index );
        addGroupSpecificFishSpChecks( bm, PWNguild_id, index );
    }

    if ( manageTags[index].includeVERT )
    {
        // (16 + bm->K_num_vert_sp) * numTags
        if (
            manageTags[index].paramID != trip_lim_id &&
            manageTags[index].paramID != prop_spawn_close_id &&
            manageTags[index].paramID != TAC_id
        )
        {
            addGroupSpecificFishSpChecks ( bm, ZGguild_id, index );
            addGroupSpecificFishSpChecks ( bm, BCguild_id, index );
            addGroupSpecificFishSpChecks ( bm, MBguild_id, index );
            addGroupSpecificFishSpChecks ( bm, SGguild_id, index );
        }

        addGroupSpecificFishSpChecks ( bm, ZLguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BFSguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BFDguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BFFguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BGguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BMSguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BMDguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BMLguild_id, index );
        addGroupSpecificFishSpChecks ( bm, BDguild_id, index );
        addGroupSpecificFishSpChecks ( bm, MAguild_id, index );
    }
    

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addGroupSpecificChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the mEff parameters.
 *	A parameter string is created for each fishery in the following format:
 *		mEff_midwcCEP
 *
 */
hash *addmEffChecks ( MSEBoxModel *bm )
{
    int fisheryIndex;
    char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )
    {
        sprintf ( str, "mEff_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addmEffChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the k_cover parameters.
 *	A parameter string is created for each fishery in the following format:
 *		k_covermidwcCEP
 *
 */
hash *addk_coverChecks ( MSEBoxModel *bm )
{
	int fisheryIndex;
    char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )
    {
        sprintf ( str, "k_cover%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addk_coverChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the Effort_hdistrib parameters.
 *	Four parameter strings are created for each fishery in the following format:
 *		Effort_hdistribmidwcCEP1
 *		Effort_hdistribmidwcCEP2
 *		Effort_hdistribmidwcCEP3
 *		Effort_hdistribmidwcCEP4
 */
hash *addEffort_hdistribChecks ( MSEBoxModel *bm )
{
    int fisheryIndex, index;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries * 4;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
        for ( index = 1; index <=4; index++ ){
            sprintf ( str, "Effort_hdistrib%s%d", getFisheryName ( bm, fisheryIndex ), index );
            at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,str );
		}
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addEffort_hdistribChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the Effort_vdistrib parameters.
 *	Four parameter strings are created for each fishery in the following format:
 *		Effort_vdistribmidwcCEP1
 *		Effort_vdistribmidwcCEP2
 *		Effort_vdistribmidwcCEP3
 *		Effort_vdistribmidwcCEP4
 */
hash *addEffort_vdistribChecks( MSEBoxModel *bm )
{
	int fisheryIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )
    {
        sprintf ( str, "Effort_vdistrib%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addEffort_vdistribChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the bm->FC_HABITATlike parameters.
 *	A parameter string is created for each fishery in the following format:
 *		habitat_midwcCEP
 */
hash *addFC_HABITATlikeChecks ( MSEBoxModel *bm )
{
    int fisheryIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
        sprintf ( str, "habitat_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addFC_HABITATlikeChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the gear_conflict parameters.
 *	A parameter string is created for each fishery in the following format:
 *		gear_conflict_midwcFP
 */
hash *addFgear_conflictChecks ( MSEBoxModel *bm )
{
	int fisheryIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
        sprintf ( str, "gear_conflict_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addFgear_conflictChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the co_sp species parameters.
 *	A parameter string is created for each vert species and a number if invertebrates 
 *	in the following format:
 *		co_sp_FPS
 */
hash *addco_spChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = 12 + bm->K_num_vert_sp;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ )
    {
        sprintf ( str, "co_sp_%s", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    // 12 + bm->K_num_vert_sp
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_ZL" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_MA" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BFS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BFD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BFF" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BG" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BMS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BMD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_BML" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_CEP" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "co_sp_PWN" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addco_spChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the bm->FISHERYtarget parameters.
 *	A parameter string is created for each fishery in the following format:
 *		target_midwcCEP
 */
hash *addTargetChecks ( MSEBoxModel *bm )
{
	int fisheryIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
        sprintf ( str, "target_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addTargetChecks");	
	return hash_fp;
}
/**
 *	Setup the manageArrayStrings array and hash table for the bm->DiscardTS_agedistrib
 *  and bm->CatchTS_agedistrib parameters.
 *	Two parameter strings are created for each vert species as well as PWN and CEP in the 
 *	following format:
 *		CatchTS_agedistribFPL
 *		DiscardTS_agedistribFPL
 */
hash *addTS_agedistribChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = 2 * (bm->K_num_vert_sp + 2);
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    // (2*bm->K_num_vert_sp + 2)
    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "CatchTS_agedistrib%s", bm->spNAME[speciesIndex] );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex, str );
        sprintf ( str, "DiscardTS_agedistrib%s", bm->spNAME[speciesIndex] );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex, str );
    }

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,"CatchTS_agedistribPWN");
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,"CatchTS_agedistribCEP");

	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,"DiscardTS_agedistribPWN");
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,"DiscardTS_agedistribCEP");

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addTS_agedistribChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the bm->RegionalData parameters.
 *	A parameter string is created for each vert species and a number of invertebrate species
 *	in the following format:
 *		RegTAC_FPS
 */
hash *addRegTACChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = 12 + bm->K_num_vert_sp;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "RegTAC_%s", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_ZL" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BFS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BFD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BFF" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BG" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BMS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BMD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BML" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_CEP" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_PWN" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_BD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "RegTAC_MA" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addRegTACChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the bm->BiTAC_sp parameters.
 *	Two parameter strings are created for each vert species and a number of invertebrate species
 *	in the following format:
 *		BiTAC_Reg1_FPL
 *		BiTAC_Reg2_FPL
 */
hash *addBiTAC_RegChecks ( MSEBoxModel *bm )
{
    int		i, index;
    int	speciesIndexValues[] = {ZLguild_id, BDguild_id, MAguild_id, BFSguild_id, BFDguild_id,
                                BFFguild_id, BGguild_id, BMSguild_id, BMDguild_id, BMLguild_id, 
								CEPguild_id, PWNguild_id
                               };
    int		speciesIndex;
    char	str[50];
	hash *hash_fp;

	manageArrayHashSize = ( bm->K_num_vert_sp * 2 ) + 24;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    // bm->K_num_vert_sp * 2 + 24
    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        for ( i = 1; i<=2; i++ ){
            sprintf ( str, "BiTAC_Reg%d_%s", i, bm->spNAME[speciesIndex] );
            at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
        }
    }

    for ( index = 0; index < 12; index++ ){
        speciesIndex = speciesIndexValues[index];
        for ( i = 1; i<=2; i++ ){
            sprintf ( str, "BiTAC_Reg%d_%s", i, bm->spNAME[speciesIndex] );
            at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
        }
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addBiTAC_RegChecks");	
	return hash_fp;
}
/**
 *	Setup the manageArrayStrings array and hash table for the FC_case parameters.
 *	A parameter string is created for each vert species and a number of invertebrate species
 *	in the following format:
 *		FC_caseFPL
 */
hash *addFC_caseChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp;// + 16;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "FC_case%s", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    /*
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseZL" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseZG" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBFS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBFD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBFF" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBG" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBMS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBMD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBML" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseCEP" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_casePWN" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseMA" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseMB" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseBC" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FC_caseSG" );
	*/

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addFC_caseChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the bm->Port_info parameters.
 *	A parameter string is created for each fishery as well as a number of other parameters.
 *	The format of the parameter strings is:
 *
 *		ports_x
 *		ports_y
 *		ports_start
 *		ports_end
 *		ports_pop
 *		ports_popchange
 *		ports_popnumchange
 *		ports_markets
 *	And then for each fishery:
 *		ports_midwcCEP
 */
hash *addPortsChecks ( MSEBoxModel *bm )
{
    int fisheryIndex;
	char str[50];
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries + 8;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
        sprintf ( str, "ports_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_x" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_y" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_start" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_end" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_pop" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_popchange" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_popnumchange" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "ports_markets" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addPortsChecks");	
	return hash_fp;
}

/*****************************************************************************************
		Second pass 
*****************************************************************************************/
/**
 *	Create three parameter strings for the given species in the format:
 *		Qchange_start_FPL
 *		Qchange_period_FPL
 *		Qchange_mult_FPL
 *
 */
void addQchangeSpeciesChecks ( MSEBoxModel *bm, int speciesIndex )
{
    char str[50];
    sprintf ( str, "Qchange_start_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "Qchange_period_%s", bm->spNAME[speciesIndex] );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "Qchange_mult_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
}
/**
 *	Setup the manageArrayStrings array and hash table for the Qchange parameters.
 *	Three parameter strings are created for each vert species and a number of invert species
 *	using the addQchangeSpeciesChecks function. 
 */
hash *addQchangeChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp * 3 + (ZGguild_id - CEPguild_id + 1) * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ )
        addQchangeSpeciesChecks ( bm, speciesIndex );

    for ( speciesIndex = CEPguild_id; speciesIndex <= ZGguild_id; speciesIndex++ )
        addQchangeSpeciesChecks ( bm, speciesIndex );
    
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addQchangeChecks");	
	return hash_fp;
}
/**
 *	Create four parameter strings for the given species in the format:
 *		DISCRDchange_start_FPL
 *		DISCRDchange_threshmult_FPL
 *		DISCRDchange_retainmult_FPL
 *		DISCRDchange_discardmult_FPL
 */
void addDISCRDSpeciesChecks ( MSEBoxModel *bm, int speciesIndex )
{
    char str[50];
    sprintf ( str, "DISCRDchange_start_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "DISCRDchange_threshmult_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "DISCRDchange_retainmult_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "DISCRDchange_discardmult_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
}
/**
 *	Setup the manageArrayStrings array and hash table for the DISCRDchange parameters.
 *	Four parameter strings are created for each vert species and a number of invert species
 *	using the addDISCRDSpeciesChecks function. 
 */
hash *addDISCRDchangeChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp * 4 + (ZGguild_id - CEPguild_id + 1) * 4;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ )
        addDISCRDSpeciesChecks ( bm, speciesIndex );

    for ( speciesIndex = CEPguild_id; speciesIndex <= ZGguild_id; speciesIndex++ )
        addDISCRDSpeciesChecks ( bm, speciesIndex );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addDISCRDchangeChecks");	
	return hash_fp;
}

/**
 *	Create three parameter strings for the given species in the format:
 *		TACchange_start_FPL
 *		TACchange_period_FPL
 *		TACchange_mult_FPL
 */
void addTACchangeSpeciesChecks ( MSEBoxModel *bm, int speciesIndex )
{
    char str[50];
    sprintf ( str, "TACchange_start_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "TACchange_period_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "TACchange_mult_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
}
/**
 *	Setup the manageArrayStrings array and hash table for the TACchange parameters.
 *	Three parameter strings are created for each vert species and a number of invert species
 *	using the addTACchangeSpeciesChecks function. 
 */
hash *addTACchangeChecks ( MSEBoxModel *bm )
{
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp * 3 + (ZGguild_id - CEPguild_id + 1) * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ )
        addTACchangeSpeciesChecks ( bm, speciesIndex );

    for ( speciesIndex = CEPguild_id; speciesIndex <= ZGguild_id; speciesIndex++ )
        addTACchangeSpeciesChecks ( bm, speciesIndex );
    
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addTACchangeChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the EFFORTchange parameters.
 *	Four parameter strings are created for each fishery in the following format:
 *		EffortChange_start_midwcCEP
 *		EffortChange_period_midwcCEP
 *		Effort_mult_midwcCEP
 *		flagpulsemidwcCEP
 */
hash *addEFFORTchangeChecks ( MSEBoxModel *bm )
{
	int fisheryIndex;
	hash *hash_fp;
	char str[50];

	manageArrayHashSize = bm->K_num_fisheries * 4;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
        sprintf ( str, "EffortChange_start_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
		sprintf ( str, "EffortChange_period_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
		sprintf ( str, "Effort_mult_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
		sprintf ( str, "flagpulse%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addEFFORTchangeChecks");	
	return hash_fp;
}

/**
 *	Create three parameter strings for the given species in the format:
 *		mFCchange_start_BFS
 *		mFCchange_period_BFS
 *		mFCchange_mult_BFS
 */
void addmFCchangeSpeciesChecks ( MSEBoxModel *bm, int speciesIndex )
{
    char str[50];

    sprintf ( str, "mFCchange_start_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "mFCchange_period_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    sprintf ( str, "mFCchange_mult_%s", bm->spNAME[speciesIndex] );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
}
/**
 *	Setup the manageArrayStrings array and hash table for the mFCchange parameters.
 *	Three parameter strings are created for each vert species and a number of invert species
 *	using the addmFCchangeSpeciesChecks function. 
 */
hash *addmFCchangeChecks ( MSEBoxModel *bm )
{
	int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp * 3 + ( ZGguild_id - CEPguild_id + 1 ) * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ )
        addmFCchangeSpeciesChecks ( bm, speciesIndex );
    
    for ( speciesIndex = CEPguild_id; speciesIndex <= ZGguild_id; speciesIndex++ )
        addmFCchangeSpeciesChecks ( bm, speciesIndex );
   
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addmFCchangeChecks");	
	return hash_fp;
}
/**
 *	Setup the manageArrayStrings array and hash table for the FFCDR parameters.
 *	Two parameter strings are created for each vert species in the following format:
 *		FFCDR_FPLchrt
 *		FFCDR_FPLchrtB
 *	and the following parameter strings are also added:
 *		FFCDR_CEPchrt
 *		FFCDR_PWNchrt
 */
hash *addFFCDRChecks ( MSEBoxModel *bm )
{
    char str[50];
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp * 2 + 2;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "FFCDR_%schrt", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
        sprintf ( str, "FFCDR_%schrtB", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex, "FFCDR_CEPchrt" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex, "FFCDR_PWNchrt" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addFFCDRChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the selectivity parameters.
 *	Two parameter strings are created for each vert species and the PWN and CEP invert species
 *	in the following format:
 *		sel_FPSjuv
 *		sel_FPSad
 */
hash *addselectivityChecks ( MSEBoxModel *bm )
{
    char str[50];
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp * 2 + 4;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);
    
    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "sel_%sjuv", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
        sprintf ( str, "sel_%sad", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "sel_CEPad" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "sel_CEPjuv" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "sel_PWNad" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "sel_PWNjuv" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addselectivityChecks");	
	return hash_fp;	
}
/**
 *	Setup the manageArrayStrings array and hash table for the bm->sp_basket parameters.
 *	A parameter string is created for each vert species and a number of invert species
 *	in the following format:
 *		basketTAC_FPS
 */
hash *addbasketTACChecks ( MSEBoxModel *bm )
{
    char str[50];
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = 12 + bm->K_num_vert_sp;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "basketTAC_%s", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_ZL" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BFS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BFD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BFF" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BG" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BMS" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BMD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BML" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_CEP" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_PWN" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_BD" );
    at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "basketTAC_MA" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addbasketTACChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the SELChange parameters.
 *	Four parameter strings are created for each fishery in the following format:
 *		SELchange_start_midwcCEP
 *		SELchange_curve_midwcCEP
 *		SELchange_addlsm_midwcCEP
 *		SELchange_addsigma_midwcCEP
 */
hash *addSELChangeChecks ( MSEBoxModel *bm )
{
	char str[50];
    int fisheryIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries * 4;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )    {
		sprintf ( str, "SELchange_start_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

        sprintf ( str, "SELchange_curve_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

        sprintf ( str, "SELchange_addlsm_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

        sprintf ( str, "SELchange_addsigma_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addSELChangeChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the PChange parameters.
 *	Three parameter strings are created for each fishery in the following format:
 *		Pchange_start_midwcCEP
 *		Pchange_period_midwcCEP
 *		Pchange_mult_midwcCEP
 */
hash *addPChangeChecks ( MSEBoxModel *bm )
{
    char str[50];
    int fisheryIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
		sprintf ( str, "Pchange_start_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

		sprintf ( str, "Pchange_period_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

		sprintf ( str, "Pchange_mult_%s", getFisheryName ( bm, fisheryIndex ) );
		at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addPChangeChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the CAPChange parameters.
 *	Three parameter strings are created for each fishery in the following format:
 *		CAPchange_start_midwcCEP
 *		CAPchange_curve_midwcCEP
 *		CAPchange_addlsm_midwcCEP
 */
hash *addCAPChangeChecks ( MSEBoxModel *bm )
{
	char str[50];
    int fisheryIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ ){
		sprintf ( str, "CAPchange_start_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

        sprintf ( str, "CAPchange_period_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

        sprintf ( str, "CAPchange_mult_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addCAPChangeChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the SWEPTChange parameters.
 *	Three parameter strings are created for each fishery in the following format:
 *		SWEPTchange_start_midwcCEP
 *		SWEPTchange_curve_midwcCEP
 *		SWEPTchange_addlsm_midwcCEP
 */
hash *addSWEPTChangeChecks ( MSEBoxModel *bm )
{
	char str[50];
    int fisheryIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_fisheries * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )  {
		sprintf ( str, "SWEPTchange_start_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );

        sprintf ( str, "SWEPTchange_period_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
        
		sprintf ( str, "SWEPTchange_mult_%s", getFisheryName ( bm, fisheryIndex ) );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addSWEPTChangeChecks");	
	return hash_fp;
}
/**
 *	Setup the manageArrayStrings array and hash table for the bm->POPchange parameters.
 *	17 * 3 parameter strings are created in the following format:
 *		PortPopChange_start_Port1
 *		PortPopChange_period_Port1
 *		PortPopChange_mult_Port1
 *		PortPopChange_start_Port2
 *		PortPopChange_period_Port2
 *		PortPopChange_mult_Port2
 *		.
 *		.
 *		PortPopChange_start_Port17
 *		PortPopChange_period_Port17
 *		PortPopChange_mult_Port17
 */
hash *addPortPopChecks ( MSEBoxModel *bm )
{
	char str[50];
	hash *hash_fp;
	int i;

	manageArrayHashSize = 17 * 3;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( i = 1; i <=17; i++ ){
        sprintf ( str, "PortPopChange_start_Port%d", i );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
        sprintf ( str, "PortPopChange_period_Port%d", i );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
		sprintf ( str, "PortPopChange_mult_Port%d", i );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }
	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addPortPopChecks");	
	return hash_fp;
}

/**
 *	Setup the manageArrayStrings array and hash table for the SWEPTChange parameters.
 *	A parameter string is created for each vert species and a number of invert species
 *	in the following format:
 *		FCcocatchFLS
 */
hash *addFCcocatchChecks ( MSEBoxModel *bm )
{
    char str[50];
    int speciesIndex;
	hash *hash_fp;

	manageArrayHashSize = bm->K_num_vert_sp + 16;
	hash_fp = at_initHashTable(&manageArrayHashIndex, manageArrayHashSize, &manageArrayStrings);

    for ( speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++ ){
        sprintf ( str, "FCcocatch%s", bm->spNAME[speciesIndex] );
        at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  str );
    }

	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchZL" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchZG" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBFS" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBFD" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBFF" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBG" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBMS" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBMD" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBML" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchCEP" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchPWN" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBD" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchMA" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchMB" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchBC" );
	at_buildArrayStruct(manageArrayStrings, &manageArrayHashIndex,  "FCcocatchSG" );

	at_addToHash(manageArrayStrings, manageArrayHashSize, manageArrayHashIndex, hash_fp, "addFCcocatchChecks");	
	return hash_fp;
}
