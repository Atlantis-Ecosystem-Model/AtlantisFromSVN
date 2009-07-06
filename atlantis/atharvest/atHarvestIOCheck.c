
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
