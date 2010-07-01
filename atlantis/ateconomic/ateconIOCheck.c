///**
// * \brief The functions to check that all of the required economic parameters are
// * read in from the input files.
// *	\ingroup ateconomic
// *
// *
// *	Revisions:
// *
// *	04-11-2009 Bec Gorton
// *	Merged in Beth new bycatch incentive code - revision 961.
// *
// */
//#include <stdio.h>
//#include <string.h>
//#include <stdlib.h>
//#include <math.h>
//#include <sjwlib.h>
//#include <netcdf.h>
//#include <ateconomic.h>
//#include <regex.h>
//#include <hash.h>
//#include <regExUtil.h>
//#include <atXMLUtil.h>
//#include <atHashUtil.h>
//#include "ateconParamIO.h"
//
//int econArrayHashIndex;
//int econArrayHashSize;
//
///*
//	*MARKET_intercept1 = "MARKET_intercept1",
//*	*MARKET_trend1 = "MARKET_trend1",
//*	*MARKET_coefft1 = "MARKET_autocoefft1",
//*/
//hash *addMarketChecks(MSEBoxModel *bm)
//{
//
//	hash *hash_fp;
//
//	econArrayHashSize = 6;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	//6
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"MARKET_intercept1");
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"MARKET_intercept2");
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"MARKET_trend1");
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"MARKET_trend2");
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"MARKET_autocoefft1");
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"MARKET_autocoefft2");
//
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex, hash_fp, "addMARKETChecks");
//	return hash_fp;
//}
//
///*
//	*JanMarketCoefft1 = "JanMarketCoefft1",
//	*FebMarketCoefft1 = "FebMarketCoefft1",
//
//	*JanMarketCoefft2 = "JanMarketCoefft2",
//*/
//hash *addMarketCoefftChecks(MSEBoxModel *bm)
//{
//	hash *hash_fp;
//	char str[50];
//	int monthIndex, index;
//
//	econArrayHashSize = 24;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	// 12 * 2
//	for(monthIndex = 0; monthIndex < 12; monthIndex++){
//		for(index = 1; index <= 2; index++){
//			sprintf(str, "%sMarketCoefft%d", monthStrings[monthIndex], index);
//			at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//		}
//	}
//
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addMARKETChecks");
//	return hash_fp;
//}
//
//hash *addMonthCoefftChecks(MSEBoxModel *bm)
//{
//	hash *hash_fp;
//
//	econArrayHashSize = 1;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,"FuelMonthCoefft");
//
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addMonthCoefftChecks");
//	return hash_fp;
//}
//
///*
//	 OwnQuotaFPL_sub1i
// */
//void addSpeciesQuotaCheck(MSEBoxModel *bm, int speciesIndex)
//{
//	int index;
//	char str[50];
//
//	for(index = 1; index <= 5; index++){
//		sprintf(str, "OwnQuota%s_sub%d", FunctGroupArray[speciesIndex].groupCode, index);
//		at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//	}
//}
//
//hash *addOwnQuotaChecks(MSEBoxModel *bm)
//{
//	int speciesIndex;
//	hash *hash_fp;
//
//	econArrayHashSize = (bm->K_num_vert_sp + 12)* 5;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	for(speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++){
//		addSpeciesQuotaCheck(bm, speciesIndex);
//	}
//
//	for(speciesIndex = CEPguild_id; speciesIndex <= MAguild_id; speciesIndex++){
//		addSpeciesQuotaCheck(bm, speciesIndex);
//	}
//
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addOwnQuotaChecks");
//	return hash_fp;
//}
//
///*
//	*JanCatchFPL_sub1 = "JanCatchFPL_sub1",
//*/
//hash *addCatchChecks(MSEBoxModel *bm)
//{
//	int speciesIndex, monthIndex, index;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = (bm->K_num_vert_sp + 12)*12*5;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	// (bm->K_num_vert_sp + 12)*12*5
//	for(speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++){
//		for(monthIndex = 0; monthIndex < 12; monthIndex++){
//			for(index = 1; index <=5; index++){
//				sprintf(str, "%sCatch%s_sub%d", monthStrings[monthIndex], FunctGroupArray[speciesIndex].groupCode, index);
//				at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//			}
//		}
//	}
//
//	for(speciesIndex = CEPguild_id; speciesIndex <= MAguild_id; speciesIndex++){
//		for(monthIndex = 0; monthIndex < 12; monthIndex++){
//			for(index = 1; index <=5; index++){
//				sprintf(str, "%sCatch%s_sub%d", monthStrings[monthIndex], FunctGroupArray[speciesIndex].groupCode, index);
//				at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//			}
//		}
//	}
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addCatchChecks");
//	return hash_fp;
//}
//
///*
//	*JanmidwcCEPEffort_sub1 = "JanmidwcCEPEffort_sub1",
//*/
//hash *addEffortChecks(MSEBoxModel *bm)
//{
//	int fisheryIndex, monthIndex, index;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = bm->K_num_fisheries * 12 * 5;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	// bm->K_num_fisheries * 12 * 5
//	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
//		for(monthIndex = 0; monthIndex < 12; monthIndex++){
//			for(index = 1; index <=5; index++){
//				sprintf(str, "%s%sEffort_sub%d", monthStrings[monthIndex], FisheryArray[fisheryIndex].fisheryCode, index);
//				at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//			}
//		}
//	}
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addEffortChecks");
//	return hash_fp;
//}
//
///*
//	*JanmidwcCEPCPUE_sub1 = "JanmidwcCEPCPUE_sub1",
//	*JanmidwcCEPCPUE_sub5 = "JanmidwcCEPCPUE_sub5",
//
//	bm->K_num_fisheries * 12 * 5
//
//*/
//hash *addSpatialCPUEChecks(MSEBoxModel *bm)
//{
//	int fisheryIndex, monthIndex, index;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = bm->K_num_fisheries * 12 * 5;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
//		for(monthIndex = 0; monthIndex < 12; monthIndex++){
//			for(index = 1; index <=5; index++){
//				sprintf(str, "%s%sCPUE_sub%d", monthStrings[monthIndex], FisheryArray[fisheryIndex].fisheryCode, index);
//				at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//			}
//		}
//	}
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addSpatialCPUEChecks");
//	return hash_fp;
//}
//
///*
//	*FPSsaleprice = "FPSsaleprice",
//*/
//hash *addSalePriceChecks(MSEBoxModel *bm)
//{
//	int speciesIndex;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = bm->K_num_vert_sp + 16;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	// bm->K_num_vert_s + 11
//
//	for(speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++){
//		sprintf(str, "%ssaleprice", FunctGroupArray[speciesIndex].groupCode);
//		at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//	}
//
//	for(speciesIndex = CEPguild_id; speciesIndex <= ZGguild_id; speciesIndex++){
//		sprintf(str, "%ssaleprice", FunctGroupArray[speciesIndex].groupCode);
//		at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//	}
//
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addSalePriceChecks");
//	return hash_fp;
//}
//
//
///*
//	*FPStax = "FPStax",
//*/
//hash *addtaxChecks(MSEBoxModel *bm)
//{
//	int speciesIndex;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = bm->K_num_vert_sp + 16;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	// bm->K_num_vert_s + 11
//
//	for(speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++){
//		sprintf(str, "%stax", FunctGroupArray[speciesIndex].groupCode);
//		at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//	}
//
//	for(speciesIndex = CEPguild_id; speciesIndex <= ZGguild_id; speciesIndex++){
//		sprintf(str, "%stax", FunctGroupArray[speciesIndex].groupCode);
//		at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//	}
//
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addTaxChecks");
//	return hash_fp;
//}
//
///*
//	*midwcCEP_flageconind = "midwcCEP_flageconind",
//*/
//hash *addEconIndCheck(MSEBoxModel *bm)
//{
//	int fisheryIndex, paramIndex;
//	char str[50];
//	hash *hash_fp;
//	int count = 0;
//
//	for(paramIndex = 0; paramIndex < K_sub_fleet_params; paramIndex++){
//		if(strcmp(EconIndicatorInputNames[paramIndex], "") != 0)
//			if(paramIndex != betarev_id && paramIndex != minprob_id)
//				count++;
//	}
//
//	econArrayHashSize = bm->K_num_fisheries * count;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	// bm->K_num_fisheries * K_sub_fleet_params
//	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
//		for(paramIndex = 0; paramIndex < K_sub_fleet_params; paramIndex++){
//			if(strcmp(EconIndicatorInputNames[paramIndex], "") != 0){
//				if(paramIndex != betarev_id && paramIndex != minprob_id){
//					sprintf(str, "%s_%s", FisheryArray[fisheryIndex].fisheryCode,EconIndicatorInputNames[paramIndex]);
//					at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//				}
//			}
//		}
//	}
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addEconIndCheck");
//	return hash_fp;
//}
//
///*
//	econIndex = getArrayIndex(econInputNames, K_econ_indicators, econStr);
//
//	// Now get the paramIndex;
//	entryIndex = getArrayIndex(entryInputNames, K_num_entry_indabc, entryStr);
//
//	econ_entry
//	*GVP_eindtype = "GVP_eindtype",
//*/
//hash *addEntryCheck(MSEBoxModel *bm)
//{
//	int econIndex, entryIndex;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = K_econ_indicators * K_num_entry_indabc;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	for(econIndex = 0; econIndex < K_econ_indicators; econIndex++){
//		for(entryIndex= 0; entryIndex < K_num_entry_indabc; entryIndex++){
//
//			sprintf(str, "%s_%s", econInputNames[econIndex],entryInputNames[entryIndex]);
//			at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//		}
//	}
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addEntryCheck");
//	return hash_fp;
//}
//
///*
//	*TowTimemidwcCEP = "TowTimemidwcCEP",
//
//	bm->K_num_fisheries
//
//*/
//hash *addTowTimeChecks(MSEBoxModel *bm)
//{
//	int fisheryIndex;
//	char str[50];
//	hash *hash_fp;
//
//	econArrayHashSize = bm->K_num_fisheries;
//	hash_fp = at_initHashTable(&econArrayHashIndex, econArrayHashSize, &econArrayStrings);
//
//	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
//		sprintf(str, "TowTime%s", FisheryArray[fisheryIndex].fisheryCode);
//		at_buildArrayStruct(econArrayStrings, &econArrayHashIndex,str);
//	}
//	at_addToHash(econArrayStrings, econArrayHashSize, econArrayHashIndex,hash_fp, "addTowTimeChecks");
//	return hash_fp;
//}

