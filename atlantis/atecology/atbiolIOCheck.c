/*******************************************************************//**
\file
\brief  This file contains functions that are used to insert token strings into a hash table before a
		parameter group is loaded from the biology input file.
\ingroup atecology

    File:           atbiolIOCheck.h

    Created:        18/5/2006

    Author:         Bec Gorton

    Purpose:

	<p>
		The basic idea that these functions are called before a parameter group is loaded.
		These functions build an arrays of HashArrayStruct structures. These structures contain a string
		which is the parameter token that will be present in the input file and a flag that is set to TRUE
		when the parameter token has been parsed in the input file.
		Once the HashArrayStruct structure array has been built each string is inserted into a hash table
		along with the index of the HashArrayStruct in the HashArrayStruct structure array.
	</p>
	<p>
		When parameter tokens are parsed by the load functions the hash table is searched and the tokens
		associated index in the HashArrayStruct structure array is found. The HashArrayStruct flag is set
		to indicate that this token has been found.
	</p>
	<p>
		Once all the parameter tokens have been parsed in the current parameter group the HashArrayStruct structure array
		flag values are checked to ensure that all the parameter tokens were found in the input file.
	</p>

    Revisions:

******************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include "atbiology.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#include "atbiolParamIO.h"

int ecolArrayHashIndex;
int ecolArrayHashSize;

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_VERTDAY parameter tag data.
 *
 *****************************************************************************/
hash *addVERTChecks(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;
    int speciesIndex, index;
    int inVertArray[] = {CEPguild_id, PWNguild_id, ZGguild_id, ZLguild_id, ZMguild_id, ZSguild_id, SP_id, SB_id};

    // Calculate the size of the hash table.
    ecolArrayHashSize = 0;
    for (i = 0; i < 8; i++) {
        speciesIndex = inVertArray[i];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE)
            ecolArrayHashSize +=2;
    }
    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            if (speciesIndex == SB_id || speciesIndex == SP_id) {
                continue;
            }
            ecolArrayHashSize +=4;
        }
    }

    // Build the hash table and add the values to it
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < 8; i++) {
        speciesIndex = inVertArray[i];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "VERTday_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "VERTnight_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }

    // (bm->K_num_vert_sp - 2)* 4
    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            if (speciesIndex == SB_id || speciesIndex == SP_id) {
                continue;
            }
            for (index = 1; index < 3; index++) {
                sprintf(str, "VERTday_%s%d", bm->spNAME[speciesIndex], index);
                at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
                sprintf(str, "VERTnight_%s%d", bm->spNAME[speciesIndex], index);
                at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            }
        }
    }

    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addVERTChecks");
    return hash_fp;
}

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_FOOD_AVAIL parameter tag data.
 *
 *****************************************************************************/
hash *addSPVertChecks(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int speciesIndex, i, j;

    ecolArrayHashSize = bm->num_active_funcGroups*4;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    // bm->K_num_vert_sp * 4
    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            for (i = 1; i < 3; i++) {
                for (j = 1; j < 3; j++) {
                    sprintf(str, "pPREY%d%s%d", i, bm->spNAME[speciesIndex], j);
                    at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
                }
            }
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addSPVertChecks");
    return hash_fp;
}

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_DISTRIBVERT parameter tag data.
 *
 ****************************************************************************/
hash *adddistribVERTCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int speciesIndex, index, i;

    ecolArrayHashSize = bm->num_active_funcGroups*8;

    if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize +=8; // juv + ad

    if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize +=8; // juv + ad

    if (FunctGroupArray[ZLguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize +=4; // ad only

    if (FunctGroupArray[BMLguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize +=4; // ad only

    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            for (index = 1; index <= 4; index++) {
                sprintf(str, "F%s_S%d", bm->spNAME[speciesIndex], index);
                at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
                sprintf(str, "F%s_S%djuv", bm->spNAME[speciesIndex], index);
                at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            }
        }
    }

    for (i = 1; i <= 4; i++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "FCEP_S%d", i);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "FCEP_S%djuv", i);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }

        if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE) {
            sprintf(str, "FPWN_S%d", i);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "FPWN_S%djuv", i);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
        if (FunctGroupArray[ZLguild_id].speciesParams[flag_id] == TRUE) {
            sprintf(str, "FZL_S%d", i);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
        if (FunctGroupArray[BMLguild_id].speciesParams[flag_id] == TRUE) {
            sprintf(str, "FBML_S%d", i);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }

    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "adddistribVERTCheck");
    return hash_fp;
}

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_RECRUIT_HDISTRIB parameter tag data.
 *
 ****************************************************************************/
hash *addHDistribCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int speciesIndex;

    // calculate the size
    ecolArrayHashSize = bm->num_active_funcGroups;

    // Build the hash table and allocate memory for the
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "%s_recruit_hdistrib", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addHDistribCheck");
    return hash_fp;
}
/**
 *	\brief Insert checks for the FLAG_STOCK_STRUCT parameter tag data.
 */
hash *addStockStructCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int speciesIndex;

    // calculate the size
    ecolArrayHashSize = bm->num_active_funcGroups*2;

    //ecolArrayHashSize = bm->K_num_vert_sp * 2;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "%s_stock_struct", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "%s_vert_stock_struct", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addStockStructCheck");
    return hash_fp;
}

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_AGEDIETAVAIL parameter tag data.
 *
 *****************************************************************************/
hash *addpSPageeatCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    char *speciesStr[] = {"ZG", "ZL", "ZM", "BC", "BD", "BFS", "BF", "BG", "BML", "BM"};
    int preyIndex[] = {FVD_id,FVV_id,FVS_id, FVB_id,FVT_id,FVO_id,FMM_id,FDD_id,FDS_id,FDB_id,FDC_id
                       ,FDO_id,FDE_id,FDF_id,SHB_id,SHD_id,SHC_id,SHP_id,SHR_id
                      };
    int i, prey, speciesIndex;

    ecolArrayHashSize = 10 * 19;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (speciesIndex = 0; speciesIndex < 10; speciesIndex++) {
        for (i = 0; i < 19; i++) {
            prey = preyIndex[i];
            sprintf(str, "p_%s%s", speciesStr[speciesIndex], bm->spNAME[prey]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addpSPageeatCheck");
    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_C_SPVERT parameter tag data.
 *
 *****************************************************************************/
hash *addC_spVERTCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int speciesIndex;

    // calculate the size
    ecolArrayHashSize = bm->num_active_funcGroups;

    //ecolArrayHashSize = bm->K_num_vert_sp;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "C_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addStockStructCheck");
    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_MUM_SPVERT parameter tag data.
 *
 ****************************************************************************/
hash *addMum_spVERTCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;

    // calculate the size
    ecolArrayHashSize = bm->num_active_funcGroups;

    //ecolArrayHashSize = bm->K_num_vert_sp;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "mum_%s", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addMum_spVERTCheck");

    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_FSPB parameter tag data.
 *
 ****************************************************************************/
hash *addFSPBCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;

    // calculate the size
    ecolArrayHashSize = bm->num_active_funcGroups;
    //ecolArrayHashSize = bm->K_num_vert_sp;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "FSPB_%s", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addFSPBCheck");

    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_MS_SB parameter tag data.
 *
 ****************************************************************************/
hash *addMS_SBCheck(MSEBoxModel *bm) {
    char str[50];
    int i, speciesIndex;
    hash *hash_fp;
    int vertArray[] = {FPS_id, FPL_id, FPO_id, FBP_id, FVS_id, FVT_id, FVB_id, FDS_id, FDE_id, FDB_id};

    //Yuck...
    ecolArrayHashSize = 0;
    for (i = 0; i < 10; i++) {
        speciesIndex = vertArray[i];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE)
            ecolArrayHashSize++;
    }

    //ecolArrayHashSize = 10;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < 10; i++) {
        speciesIndex = vertArray[i];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "mS_SB%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addMS_SBCheck");
    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_MS_FD parameter tag data.
 *
 ****************************************************************************/
hash *addMS_FDCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    int i, speciesIndex, maxecolArrayHashSize;
    char str[50];
    int vertArray[] = {FPS_id, FPL_id, FPO_id, FVS_id, FVD_id, FVV_id, FVT_id, FVO_id, FVB_id,
                       FMM_id, FMN_id, FBP_id, FDS_id, FDD_id, FDB_id, FDE_id, FDF_id, FDC_id, FDO_id, SHB_id,
                       FDM_id, FDP_id
                      };

    ecolArrayHashSize = 0;
    for (i = 0; i < 22; i++) {
        speciesIndex = vertArray[i];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE)
            ecolArrayHashSize++;
    }

    maxecolArrayHashSize = max(ecolArrayHashSize,22);
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < maxecolArrayHashSize; i++) {
        speciesIndex = vertArray[i];
		if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "mS_FD%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
		}
    }

    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addMS_FDCheck");
    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_MIGIOBOX parameter tag data.
 *
 ****************************************************************************/
hash *addMigIOBoxCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    int i;
    char str[50];

    ecolArrayHashSize = bm->num_active_funcGroups * 2;

    if (FunctGroupArray[ZL_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize++;
    if (FunctGroupArray[BML_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize++;
    if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;

    if (FunctGroupArray[FVB_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[FVT_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[FVO_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=4;
    if (FunctGroupArray[SHP_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[REP_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[PIN_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[WHT_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[WHB_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;

    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    if (FunctGroupArray[ZL_id].speciesParams[flag_id] == TRUE)
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_ZL");
    if (FunctGroupArray[BML_id].speciesParams[flag_id] == TRUE)
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_BML");
    if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_CEPad");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_CEPjuv");
    }
    if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_PWNad");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_PWNjuv");
    }

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "MigIOBox_%sad", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "MigIOBox_%sjuv", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }

    if (FunctGroupArray[FVB_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVB2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVB2ad");
    }
    if (FunctGroupArray[FVT_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVT2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVT2ad");
    }
    if (FunctGroupArray[FVO_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVO2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVO3juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVO2ad");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_FVO3ad");
    }

    if (FunctGroupArray[SHP_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_SHP2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_SHP2ad");
    }
    if (FunctGroupArray[REP_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_REP2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_REP2ad");
    }
    if (FunctGroupArray[PIN_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_PIN2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_PIN2ad");
    }
    if (FunctGroupArray[WHT_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_WHT2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_WHT2ad");
    }
    if (FunctGroupArray[WHB_id].speciesParams[flag_id] == TRUE) {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_WHB2juv");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "MigIOBox_WHB2ad");
    }

    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addMigIOBoxCheck");
    return hash_fp;
}

/**************************************************************************//**
 *	\Called by the addMigrateIOCheck to insert Migrate values in the ecolArrayStrings
 *	for the given species.
 *
 *****************************************************************************/
void addMigrateIOSpeciesCheck(MSEBoxModel *bm, int speciesIndex, char *paramStr, int doJuv) {
    char str[50];

    // 5 +
	if (strcmp(paramStr, "ReturnStock") == 0){
		if(speciesIndex < bm->K_num_vert_sp) {
			sprintf(str, "%s_%s", bm->spNAME[speciesIndex], paramStr);
			at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
		}
	}else{
		sprintf(str, "%s_%s", bm->spNAME[speciesIndex], paramStr);
		at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
	}

    if (doJuv == TRUE) {
        // Now do the juv values.
		if (strcmp(paramStr, "ReturnStock") == 0){
			if(speciesIndex < bm->K_num_vert_sp) {
				sprintf(str, "j%s_%s", bm->spNAME[speciesIndex], paramStr);
				at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
			}
		}else{
			sprintf(str, "j%s_%s", bm->spNAME[speciesIndex], paramStr);
			at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
		}
    }
}

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_MIGRATEIO parameter tag data.
 *
 ****************************************************************************/
hash *addMigrateIOCheck(MSEBoxModel *bm, char *str) {
    hash *hash_fp;
    int speciesIndex;

    ecolArrayHashSize = 2 * bm->num_active_funcGroups;

	if (strcmp(str, "ReturnStock") != 0){
		if (FunctGroupArray[ZLguild_id].speciesParams[flag_id] == TRUE)
			ecolArrayHashSize ++ ;
		if (FunctGroupArray[BMLguild_id].speciesParams[flag_id] == TRUE)
			ecolArrayHashSize ++ ;
		if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE)
			ecolArrayHashSize +=2;
		if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE)
			ecolArrayHashSize +=2 ;
	}

    //ecolArrayHashSize = 1 + 4 + 2*bm->K_num_vert_sp;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    if (FunctGroupArray[ZLguild_id].speciesParams[flag_id] == TRUE)
        addMigrateIOSpeciesCheck(bm, ZLguild_id, str, FALSE);
    if (FunctGroupArray[BMLguild_id].speciesParams[flag_id] == TRUE)
        addMigrateIOSpeciesCheck(bm, BMLguild_id, str, FALSE);

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE)
            addMigrateIOSpeciesCheck(bm, speciesIndex, str, TRUE);
    }
    if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE)
        addMigrateIOSpeciesCheck(bm, CEPguild_id, str, TRUE);
    if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE)
        addMigrateIOSpeciesCheck(bm, PWNguild_id, str, TRUE);

    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addMigrateIOCheck");
    return hash_fp;
}

hash *addMigrateReturnCheck(MSEBoxModel *bm)
{
	return addMigrateIOCheck(bm, "Migrate_Return");
}
hash *addMigrateTimeCheck(MSEBoxModel *bm)
{
	return addMigrateIOCheck(bm, "Migrate_Time");
}
hash *addMigratePeriodCheck(MSEBoxModel *bm)
{
	return addMigrateIOCheck(bm, "Migrate_Period");
}
hash *addMigrateFSMCheck(MSEBoxModel *bm)
{
	return addMigrateIOCheck(bm, "FSM");
}
hash *addMigrateFSMGCheck(MSEBoxModel *bm)
{
	return addMigrateIOCheck(bm, "FSMG");
}
hash *addMigrateReturnStockCheck(MSEBoxModel *bm)
{
	return addMigrateIOCheck(bm, "ReturnStock");
}

/**************************************************************************//**
 *	\brief Insert checks for the FLAG_RECRUIT_VDISTRIB parameter tag data.
 *
 ****************************************************************************/
hash *addVDistribCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;

    ecolArrayHashSize = bm->num_active_funcGroups;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "%s_recruit_vdistrib", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addVDistribCheck");

    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_KMIG parameter tag data.
 *
 ****************************************************************************/
hash *addKMIGCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int speciesIndex;

    ecolArrayHashSize = 3 * bm->num_active_funcGroups;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "KMIGa_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "KMIGa_%ssn", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "KMIGa_%srn", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addKMIGCheck");

    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_HABITAT parameter tag data.
 *
 *****************************************************************************/
hash *addHabitatCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int index;
    int speciesIndex;
    int species[13] = {
        BFSguild_id,
        BFFguild_id,
        BFDguild_id,
        BGguild_id,
        BMSguild_id,
        BMLguild_id,
        BMDguild_id,
        ZGguild_id,
        ZLguild_id,
        BCguild_id,
        BDguild_id,
        MAguild_id,
        SGguild_id
    };

    ecolArrayHashSize = bm->num_active_funcGroups * 2;
    for (index = 0; index < 13; index++) {
        speciesIndex = species[index];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE)
            ecolArrayHashSize++;
    }
    if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;
    if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE)
        ecolArrayHashSize+=2;

    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (index = 0; index < 13; index++) {
        speciesIndex = species[index];
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "habitat_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    if (FunctGroupArray[CEPguild_id].speciesParams[flag_id] == TRUE)  {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "juv_habitat_CEP");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "ad_habitat_CEP");
    }
    if (FunctGroupArray[PWNguild_id].speciesParams[flag_id] == TRUE)  {
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "juv_habitat_PWN");
        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, "ad_habitat_PWN");
    }

    for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
        if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
            sprintf(str, "juv_habitat_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "ad_habitat_%s", bm->spNAME[speciesIndex]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addKMIGCheck");
    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_POPRATIOSTOCK parameter tag data.
 *
 *****************************************************************************/
hash *addPopratioStockCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    int speciesIndex;
    int stock_id;
    char str[50];
    int index, i;

    if (readin_popratio) {

        ecolArrayHashSize = 0;
        for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
            if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE)
                ecolArrayHashSize+= (int)FunctGroupArray[speciesIndex].speciesParams[numstock_id]*10;
        }
        hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

        for (speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++) {
            if (FunctGroupArray[speciesIndex].speciesParams[flag_id] == TRUE) {
                stock_id = (int)FunctGroupArray[speciesIndex].speciesParams[numstock_id];

                for (index = 1; index <= stock_id; index++) {
                    for (i = 1; i <= 10; i++) {
                        sprintf(str, "%s%dpopratioStock%d", bm->spNAME[speciesIndex], i, index);
                        at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
                    }
                }
            }
        }
        at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addPopratioStockCheck");

        return hash_fp;
    }
    return NULL;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_PSTOCK parameter tag data.
 *
 *****************************************************************************/
hash *addPSTOCKCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;

    ecolArrayHashSize = bm->num_active_funcGroups * 2;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "pSTOCK_j%s", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
            sprintf(str, "pSTOCK_%s", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addPSTOCKCheck");

    return hash_fp;
}
/**
 *	\brief Insert checks for the FLAG_KDENR parameter tag data.
 */
hash *addKDENRCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;

    ecolArrayHashSize = bm->num_active_funcGroups;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "KDENR_%s", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addKDENRCheck");
    return hash_fp;
}
/**************************************************************************//**
 *	\brief Insert checks for the FLAG_REC_STOCK parameter tag data.
 *
 *****************************************************************************/
hash *addRECSTOCKCheck(MSEBoxModel *bm) {
    hash *hash_fp;
    char str[50];
    int i;

    ecolArrayHashSize = bm->num_active_funcGroups;
    hash_fp = at_initHashTable(&ecolArrayHashIndex, ecolArrayHashSize, &ecolArrayStrings);

    for (i = 0; i < bm->K_num_vert_sp; i++) {
        if (FunctGroupArray[i].speciesParams[flag_id] == TRUE) {
            sprintf(str, "recSTOCK_%s", bm->spNAME[i]);
            at_buildArrayStruct(ecolArrayStrings, &ecolArrayHashIndex, str);
        }
    }
    at_addToHash(ecolArrayStrings, ecolArrayHashSize, ecolArrayHashIndex, hash_fp, "addRECSTOCKCheck");
    return hash_fp;
}
