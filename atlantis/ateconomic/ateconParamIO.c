/*******************************************************************//**
\file
\brief Functions to load parameters from the economic input file.
\ingroup ateconomic

    File:			atbiolParamIO.c

    Purpose:        Functions to load parameters from the economic input file.


    Revisions:      20/05/2008 Bec Gorton

					Made sure each function prints its name if the species
					index or fishery index is not found.

*********************************************************************/
//
///*  Open library routines */
//#include <stdio.h>
//#include <string.h>
//#include <stdlib.h>
//#include <math.h>
//#include <ctype.h>
//#include <malloc.h>
//#include <sjwlib.h>
//#include <netcdf.h>
//#include <ateconomic.h>
//#include <hash.h>
//#include <regex.h>
//#include <regExUtil.h>
//#include <atlantisutil.h>
//#include "ateconParamIO.h"
//
//
//int paramIndex  = 0;
//int numEconomicParams;
//
//int getMonthIndex(char *str)
//{
//	int i;
//
//	for(i = 0; i < 12; i++)
//	{
//		if(strcmp(str, monthStrings[i]) == 0)
//			return i;
//	}
//	return -1;
//}
//
//void setUpEconTagStruct(MSEBoxModel *bm)
//{
//	// Work out how many regular expressions there will be.
//	numEconomicParams = 12;
//	EconomicParamStructArray = (TagParamStruct *)malloc(sizeof(TagParamStruct) * numEconomicParams);
//
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_MARKET",			marketFunction,					addMarketChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_MARKET_COEFF",	marketMonthFunction,			addMarketCoefftChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_MONTH_COEFF",	fuelMonthFunction,				addMonthCoefftChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_OWNQUOTA",		QuotaAllocFunction,				addOwnQuotaChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_CATCH",			BlackBookFunction,				addCatchChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_EFFORT",			SpatialBlackBookFunction,		addEffortChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_CPUE",			SpatialCPUEFunction,			addSpatialCPUEChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_SALEPRICE",		salePriceFunction,				addSalePriceChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_TAX",			taxFunction,					addtaxChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_DV",				DVFunction,						addDVChecks);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_ECON_IND",		SUBFLEET_ECONprmsFunction,		addEconIndCheck);
//	at_addTag(EconomicParamStructArray, &paramIndex, "FLAG_ENTRY_INPUT",	ECON_INDFunction,				addEntryCheck);
//}
//
///**
//*	readkeyprm_darray_checked(infile, no_checking, MARKET_intercept1, &market_intercept1i, &nfished_sp, bm->K_num_fished_sp);
//*	readkeyprm_darray_checked(infile, no_checking, MARKET_trend1, &trend_coefft1i, &nfished_sp, bm->K_num_fished_sp);
//*	readkeyprm_darray_checked(infile, no_checking, MARKET_coefft1, &auto_coefft1i, &nfished_sp, bm->K_num_fished_sp);
//*
//*	bm->MARKETprms[0][sp][market_intercept_id] = market_intercept1i[sp];
//*	bm->MARKETprms[0][sp][trend_coefft_id] = trend_coefft1i[sp];
//*	bm->MARKETprms[0][sp][auto_coefft_id] = auto_coefft1i[sp];
//*
//*	*MARKET_intercept1 = "MARKET_intercept1",
//*	*MARKET_trend1 = "MARKET_trend1",
//*	*MARKET_coefft1 = "MARKET_autocoefft1",
//*
//*/
//void marketFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	int index, paramIndex;
//	char *lastLetter;
//	int sp;
//
//	paramIndex = -1;
//	lastLetter = str + strlen(str) - 1;
//	index = atoi(lastLetter) - 1;
//
//	if(strstr( str, "intercept") != NULL)
//		paramIndex = market_intercept_id;
//	else if(strstr(str, "trend") != NULL)
//		paramIndex = trend_coefft_id;
//	else if(strstr(str, "autocoefft") != NULL)
//		paramIndex = auto_coefft_id;
//
//	readArray(&values, bm->K_num_fished_sp, valueStr, fp, no_checking, str);
//	for(sp=0; sp<bm->K_num_fished_sp; sp++)
//		bm->MARKETprms[index][sp][paramIndex] = values[sp];
//
//	// Free allocated memory
//	free(values);
//}
//
///**
// *
// *
// *	readkeyprm_darray_checked(infile, no_checking, JanMarketCoefft1, &Jan_marketcoefft1i, &nfished_sp, bm->K_num_fished_sp);
//
//	bm->MARKETmonth[0][sp][0] = Jan_marketcoefft1i[sp];
//	bm->MARKETmonth[0][sp][1] = Feb_marketcoefft1i[sp];
//
//	*JanMarketCoefft1 = "JanMarketCoefft1",
//	*FebMarketCoefft1 = "FebMarketCoefft1",
//
//	readkeyprm_darray_checked(infile, no_checking, JanMarketCoefft2, &Jan_marketcoefft2i, &nfished_sp, bm->K_num_fished_sp);
//
//	*JanMarketCoefft2 = "JanMarketCoefft2",
//
//	bm->MARKETmonth[1][sp][0] = Jan_marketcoefft2i[sp];
//
//*/
//void marketMonthFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	int index;
//	char *lastLetter;
//	int sp;
//	char monthStr[50];
//	int monthIndex;
//
//	lastLetter = str + strlen(str) - 1;
//	index = atoi(lastLetter) - 1;
//
//	strcpy(monthStr, str);
//
//	// Get rid of the characters past the third char.
//	monthStr[3] = '\0';
//
//	monthIndex = getMonthIndex(monthStr);
//	if(monthIndex == -1)
//		quit("marketMonthFunction - MonthIndex not found %s, orginal parameters = %s\n", monthStr, str);
//
//	readArray(&values, bm->K_num_fished_sp, valueStr, fp, no_checking, str);
//
//	for(sp=0; sp < bm->K_num_fished_sp; sp++)
//		bm->MARKETmonth[index][sp][monthIndex] = values[sp];
//
//	// Free allocated memory
//	free(values);
//}
///**
//bm->FUELmonth[i] = FUELmonthi[i];
//readkeyprm_darray_checked(infile, no_checking, FuelMonthCoefft, &FUELmonthi, &counter, nmonth);
//*FuelMonthCoefft = "FuelMonthCoefft",
//
//*/
//void fuelMonthFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	int counter = 12;
//	int i;
//
//	readArray(&values,counter, valueStr, fp, no_checking, str);
//
//	for(i=0; i < counter; i++)
//		bm->FUELmonth[i] = values[i];
//
//	// Free allocated memory
//	free(values);
//}
//
///**
//	Indicator flags for each subfleet of each fishery
// bm->SUBFLEET_ECONprms[midwcCEP_id][i][flag_econind_id] = midwcCEP_flageconindi[i];
//
// readkeyprm_darray_checked(infile, binary_check, midwcCEP_flageconind, &midwcCEP_flageconindi, &nsubfleet, bm->K_num_subfleet);
//
// *midwcCEP_flageconind = "midwcCEP_flageconind",
//*/
//
//void SUBFLEET_ECONprmsFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	char *paramStr;
//	char fisheryStr[50];
//	char *strPtr;
//	int fisheryIndex, paramIndex, i, check;
//
//	// Get the "midwcCEP" bit
//	strcpy(fisheryStr, str);
//	strPtr = strchr(fisheryStr, '_');
//	*strPtr = '\0';
//
//	// Get the "nlicence" bit.
//	paramStr = strchr(str, '_');
//	paramStr++;
//
//	// Right - now get the fisheryIndex.
//	fisheryIndex = getArrayIndex(bm->fisheryNAME, bm->K_num_fisheries, fisheryStr);
//
//	if(fisheryIndex == -1)
//		quit("SUBFLEET_ECONprmsFunction - fishery Index not found %s, original parameter = %s\n", fisheryStr, str);
//
//	// Now get the paramIndex;
//	paramIndex = getArrayIndex(EconIndicatorInputNames, K_sub_fleet_params, paramStr);
//
//	if(paramIndex == -1)
//		quit("SUBFLEET_ECONprmsFunction - fishery Param not found %s, original parameter = %s\n", paramStr, str);
//
//	switch(paramIndex)
//	{
//	case propbuyback_id:
//		check = proportion_check;
//		break;
//	case flag_econind_id:
//	case flag_indtype_id:
//		check = binary_check;
//		break;
//	default:
//		check = no_checking;
//
//	}
//	readArray(&values,bm->K_num_subfleet, valueStr, fp, check, str);
//
//	for(i=0; i < bm->K_num_subfleet; i++)
//		bm->SUBFLEET_ECONprms[fisheryIndex][i][paramIndex] = values[i];
//
//
//	// Free allocated memory
//	free(values);
//}
///*
//
//	bm->ECON_INDprms[igvp_id][i][eindtype_ind] = GVP_eindtypei[i];
//
//	readkeyprm_darray_checked(infile, integer_check, GVP_eindtype, &GVP_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, RevLand_eindtype, &RevLand_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, Revenue_eindtype, &Revenue_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, Cost_eindtype, &Cost_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, Cash_eindtype, &Cash_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, Invest_eindtype, &Invest_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, CapUtil_eindtype, &CapUtil_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, LeaseQ_eindtype, &LeaseQ_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, SaleQ_eindtype, &SaleQ_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, TradeQ_eindtype, &TradeQ_eindtypei, &necolhav, K_ecolharvest_indicators);
//	readkeyprm_darray_checked(infile, integer_check, CostTon_eindtype, &CostTon_eindtypei, &necolhav, K_ecolharvest_indicators);
//
//
//	econ_entry
//	*GVP_eindtype = "GVP_eindtype",
//
//	*/
//void ECON_INDFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	char econStr[50];
//	char *entryStr, *strPtr;
//	int entryIndex, econIndex, i;
//	int check = no_checking;
//
//	// Get the "econ" bit
//	strcpy(econStr, str);
//	strPtr = strchr(econStr, '_');
//	*strPtr = '\0';
//
//	// Get the "entry" bit.
//	entryStr = strchr(str, '_');
//	entryStr++;
//
//	// Right - now get the econIndex.
//	econIndex = getArrayIndex(econInputNames, K_econ_indicators, econStr);
//
//	// Now get the paramIndex;
//	entryIndex = getArrayIndex(entryInputNames, K_num_entry_indabc, entryStr);
//
//	if(entryIndex == -1){
//		quit("ECON_INDFunction - Entry param not found %s, original parameter = %s\n", entryStr, str);
//	}
//
//	if(econIndex == -1){
//		quit("ECON_INDFunction - Econ param not found %s, original parameter = %s\n", econStr, str);
//	}
//
//	if(entryIndex == eindtype_ind){
//		check = integer_check;
//	}
//	readArray(&values,K_ecolharvest_indicators, valueStr, fp, check, str);
//
//	for(i=0; i < K_ecolharvest_indicators; i++) {
//		bm->ECON_INDprms[econIndex][i][entryIndex] = values[i];
//	}
//
//	// Free allocated memory
//	free(values);
//}
//
///**
// Quota owned initially by each subfleet
//
//	bm->QuotaAlloc[i][0][FPLcat_id][owned_id] = OwnQuotaFPL_sub1i[i];
//		bm->QuotaAlloc[i][1][FPLcat_id][owned_id] = OwnQuotaFPL_sub2i[i];
//		bm->QuotaAlloc[i][2][FPLcat_id][owned_id] = OwnQuotaFPL_sub3i[i];
//		bm->QuotaAlloc[i][3][FPLcat_id][owned_id] = OwnQuotaFPL_sub4i[i];
//		bm->QuotaAlloc[i][4][FPLcat_id][owned_id] = OwnQuotaFPL_sub5i[i];
//
//
//		readkeyprm_darray_checked(infile, no_checking, OwnQuotaFPL_sub1, &OwnQuotaFPL_sub1i, &nfisheries, bm->K_num_fisheries);
//	readkeyprm_darray_checked(infile, no_checking, OwnQuotaFPL_sub2, &OwnQuotaFPL_sub2i, &nfisheries, bm->K_num_fisheries);
//
//*OwnQuotaFPL_sub1 = "OwnQuotaFPL_sub1",
//*/
//void QuotaAllocFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	int index, speciesIndex, i;
//	char *lastLetter, *strPtr;
//	char speciesStr[50];
//
//	lastLetter = str + strlen(str) - 1;
//	index = atoi(lastLetter) - 1;
//
//	sscanf(str, "OwnQuota%s", speciesStr);
//
//	strPtr = strchr(speciesStr, '_');
//	*strPtr = '\0';
//	speciesIndex = getGuildSpeciesIndex(bm, speciesStr);
//	if(speciesIndex == -1)
//	{
//		speciesIndex = getSpeciesIndex(bm, speciesStr);
//		if(speciesIndex == -1)
//			quit("QuotaAllocFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
//	}
//
//	readArray(&values, bm->K_num_fisheries, valueStr, fp, no_checking, str);
//	for(i=0; i < bm->K_num_fisheries; i++)
//		bm->QuotaAlloc[i][index][speciesIndex][owned_id] = values[i];
//
//	// Free allocated memory
//	free(values);
//}
//
///**
//
// readkeyprm_darray_checked(infile, no_checking, FPSsaleprice, &FPSsalepricei, &nfisheries, bm->K_num_fisheries);
//
// bm->SP_FISHERYprms[FPS_id][nf][saleprice_id] = FPSsalepricei[nf];
//
// 	*FPSsaleprice = "FPSsaleprice",
// */
//
//void salePriceFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	char tempStr[50];
//	double *values = 0;
//	int i, speciesIndex;
//	char *strPtr;
//
//	strcpy(tempStr, str);
//	strPtr = strstr(tempStr, "saleprice");
//	*strPtr = '\0';
//
//	speciesIndex = getGuildSpeciesIndex(bm, tempStr);
//	if(speciesIndex == -1)
//	{
//		speciesIndex = getSpeciesIndex(bm, tempStr);
//		if(speciesIndex == -1)
//			quit("salePriceFunction - Failed to find a match for the species name %s, original parameter = %s\n", tempStr, str);
//	}
//	readArray(&values, bm->K_num_fisheries, valueStr, fp, no_checking, str);
//
//	for(i=0; i < bm->K_num_fisheries; i++)
//	{
//		bm->SP_FISHERYprms[speciesIndex][i][saleprice_id] = values[i];
//		bm->SP_FISHERYprms[speciesIndex][i][origprice_id] = values[i];
//	}
//
//	// Free allocated memory
//	free(values);
//}
//
///**
//
//	Black books
//	bm->BlackBook[i][0][FPLcat_id][0][hist_id] = JanCatchFPL_sub1i[i];
//	bm->BlackBook[i][1][FPLcat_id][0][hist_id] = JanCatchFPL_sub2i[i];
//
//	readkeyprm_darray_checked(infile, no_checking, JanCatchFPL_sub1, &JanCatchFPL_sub1i, &nfisheries, bm->K_num_fisheries);
//	readkeyprm_darray_checked(infile, no_checking, JanCatchFPL_sub2, &JanCatchFPL_sub2i, &nfisheries, bm->K_num_fisheries);
//
//	*JanCatchFPL_sub1 = "JanCatchFPL_sub1",
//*/
//
//
//void BlackBookFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	char tempStr[50];
//	double *values = 0;
//	int index,  monthIndex,  i, speciesIndex;
//	char *lastLetter, *speciesStr, *strPtr;
//	char monthStr[50];
//
//	strcpy(tempStr, str);
//	lastLetter = tempStr + strlen(tempStr) - 1;
//	index = atoi(lastLetter) - 1;
//
//	strcpy(monthStr, tempStr);
//
//	// Get rid of the characters past the third char.
//	monthStr[3] = '\0';
//
//	monthIndex = getMonthIndex(monthStr);
//	if(monthIndex == -1)
//		quit("BlackBookFunction - MonthIndex not found %s, orginal parameters = %s\n", monthStr, str);
//
//	speciesStr = tempStr + strlen("JanCatch");
//
//	strPtr = strchr(speciesStr, '_');
//	*strPtr = '\0';
//
//	speciesIndex = getGuildSpeciesIndex(bm, speciesStr);
//	if(speciesIndex == -1)
//	{
//		speciesIndex = getSpeciesIndex(bm, speciesStr);
//		if(speciesIndex == -1)
//		{
//			quit("BlackBookFunction - Failed to find a match for the species name %s, original parameter = %s\n", speciesStr, str);
//		}
//	}
//	readArray(&values, bm->K_num_fisheries, valueStr, fp, no_checking, str);
//	for(i=0; i < bm->K_num_fisheries; i++)
//		bm->BlackBook[i][index][speciesIndex][monthIndex][hist_id] = values[i];
//
//	// Free allocated memory
//	free(values);
//}
///*
//	SpatialBlack books
//	bm->SpatialBlackBook[midwcCEP_id][0][0][i][hist_id] = JanmidwcCEPEffort_sub1i[i];
//	bm->SpatialBlackBook[midwcCEP_id][1][0][i][hist_id] = JanmidwcCEPEffort_sub2i[i];
//
//	readkeyprm_darray_checked(infile, no_checking, JanmidwcCEPEffort_sub1, &JanmidwcCEPEffort_sub1i, &ncells, bm->nbox);
//	readkeyprm_darray_checked(infile, no_checking, JanmidwcCEPEffort_sub2, &JanmidwcCEPEffort_sub2i, &ncells, bm->nbox);
//
//	*JanmidwcCEPEffort_sub1 = "JanmidwcCEPEffort_sub1",
//*/
//void SpatialBlackBookFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	char tempStr[50];
//	double *values = 0;
//	int index, monthIndex, i, fisheryIndex;
//	char *lastLetter, *fisheryStr, *strPtr;
//	char monthStr[50];
//
//	strcpy(tempStr, str);
//
//	lastLetter = tempStr + strlen(tempStr) - 1;
//	index = atoi(lastLetter) - 1;
//
//	strcpy(monthStr, tempStr);
//
//	// Get rid of the characters past the third char.
//	monthStr[3] = '\0';
//
//	monthIndex = getMonthIndex(monthStr);
//	if(monthIndex == -1)
//		quit("SpatialBlackBookFunction - MonthIndex not found %s, orginal parameters = %s\n", monthStr, str);
//
//	fisheryStr = tempStr + 3;// Length of the month string.
//
//	strPtr = strstr(fisheryStr, "Effort");
//	*strPtr = '\0';
//
//	// Right - now get the fisheryIndex.
//	fisheryIndex = getArrayIndex(bm->fisheryNAME, bm->K_num_fisheries, fisheryStr);
//
//	if(fisheryIndex == -1){
//		quit("SpatialBlackBookFunction - fishery Index not found %s, original parameter = %s\n", fisheryStr, str);
//	}
//
//	if(fisheryIndex == betarev_id || fisheryIndex == minprob_id)
//	{
//		// If bm->MultiPlanEffort then these params shouldn't be loaded or present.
//		if(bm->MultiPlanEffort)
//			return;
//
//	}
//
//	readArray(&values, bm->nbox, valueStr, fp, no_checking, str);
//	for(i=0; i < bm->nbox; i++){
//		bm->SpatialBlackBook[fisheryIndex][index][monthIndex][i][hist_id] = values[i];
//	}
//
//	// Free allocated memory
//	free(values);
//}
//
///**
//
//	 Spatial CPUE
//		bm->SpatialCPUE[midwcCEP_id][0][0][i] = JanmidwcCEPCPUE_sub1i[i];
//		bm->SpatialCPUE[midwcCEP_id][1][0][i] = JanmidwcCEPCPUE_sub2i[i];
//
//		readkeyprm_darray_checked(infile, no_checking, JanmidwcCEPCPUE_sub1, &JanmidwcCEPCPUE_sub1i, &ncells, bm->nbox);
//		readkeyprm_darray_checked(infile, no_checking, JanmidwcCEPCPUE_sub2, &JanmidwcCEPCPUE_sub2i, &ncells, bm->nbox);
//
//		*JanmidwcCEPCPUE_sub1 = "JanmidwcCEPCPUE_sub1",
//*/
//void SpatialCPUEFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	char tempStr[50];
//	double *values = 0;
//	int i, fisheryIndex, monthIndex, index;
//	char monthStr[50];
//	char *fisheryStr, *strPtr, *lastLetter;
//
//	/* Make a copy */
//	strcpy(tempStr, str);
//
//	lastLetter = tempStr + strlen(tempStr) - 1;
//	index = atoi(lastLetter) - 1;
//
//	strcpy(monthStr, tempStr);
//
//	// Get rid of the characters past the third char.
//	monthStr[3] = '\0';
//
//	monthIndex = getMonthIndex(monthStr);
//	if(monthIndex == -1)
//		quit("SpatialCPUEFunction - MonthIndex not found %s, orginal parameters = %s\n", monthStr, str);
//
//
//	fisheryStr = tempStr + 3;// Length of the month string.
//
//	strPtr = strstr(fisheryStr, "CPUE");
//	*strPtr = '\0';
//
//	// Right - now get the fisheryIndex.
//	fisheryIndex = getArrayIndex(bm->fisheryNAME, bm->K_num_fisheries, fisheryStr);
//	if(fisheryIndex == -1)
//		quit("SpatialCPUEFunction - fishery Index not found %s, original parameter = %s\n", fisheryStr, str);
//
//	readArray(&values, bm->nbox, valueStr, fp, no_checking, str);
//	for(i=0; i < bm->nbox; i++){
//		bm->SpatialCPUE[fisheryIndex][index][monthIndex][i] = values[i];
//
//		/* Start with VPUE matching CPUE */
//		bm->SpatialVPUE[fisheryIndex][index][monthIndex][i] = bm->SpatialCPUE[fisheryIndex][index][monthIndex][i];
//	}
//
//	// Free allocated memory
//	free(values);
//}
//
///*
//	prop_tow_time[midwcCEP_id][0][i] = TowTimemidwcCEPi[i];
//	readkeyprm_darray_checked(infile, no_checking, TowTimemidwcCEP, &TowTimemidwcCEPi, &ncells, bm->nbox);
//	*TowTimemidwcCEP = "TowTimemidwcCEP",
//*/
//void TowTimeFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	double *values = 0;
//	char fisheryStr[50];
//	char *strPtr;
//	int fisheryIndex, i;
//
//	// only load this data is !bm->MultiPlanEffort
//	if(!bm->MultiPlanEffort)
//	{
//		// Get the "midwcCEP" bit
//		strcpy(fisheryStr, str);
//		strPtr = fisheryStr + strlen("TowTime");
//
//		// Right - now get the fisheryIndex.
//		fisheryIndex = getArrayIndex(bm->fisheryNAME, bm->K_num_fisheries, strPtr);
//		if(fisheryIndex == -1)
//			quit("TowTimeFunction - fishery Index not found %s, original parameter = %s\n", fisheryStr, str);
//
//		readArray(&values, bm->nbox, valueStr, fp, no_checking, str);
//		for(i=0; i < bm->K_num_subfleet; i++)
//			prop_tow_time[fisheryIndex][0][i] = values[i];
//
//		// Free allocated memory
//		free(values);
//	}
//}
//
///**
//
//   Routine to read in taxes per species per fishery to act as penalties on discarded species.
//   This could be set by species OR by fishery, but the combination more flexible
//
// */
//
//void taxFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	char tempStr[50];
//	double *values = 0;
//	int i, speciesIndex;
//	char *strPtr;
//
//	strcpy(tempStr, str);
//	strPtr = strstr(tempStr, "tax");
//	*strPtr = '\0';
//
//	speciesIndex = getGuildSpeciesIndex(bm, tempStr);
//	if(speciesIndex == -1)
//	{
//		speciesIndex = getSpeciesIndex(bm, tempStr);
//		if(speciesIndex == -1)
//			quit("taxFunction - Failed to find a match for the species name %s, original parameter = %s\n", tempStr, str);
//	}
//	readArray(&values, bm->K_num_fisheries, valueStr, fp, no_checking, str);
//
//	for(i=0; i < bm->K_num_fisheries; i++)
//	{
//		bm->SP_FISHERYprms[speciesIndex][i][origtax_id] = values[i];
//	}
//
//	// Free allocated memory
//	free(values);
//}
//
///**
//
//   Routine to read in deemed value proportions per species per fishery to act as penalties on discarded species.
//   This could be set by species OR by fishery, but the combination is more flexible
//
// */
//
//void DVFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp)
//{
//	char tempStr[50];
//	double *values = 0;
//	int i, speciesIndex;
//	char *strPtr;
//
//	strcpy(tempStr, str);
//	strPtr = strstr(tempStr, "deemed");
//	*strPtr = '\0';
//
//	speciesIndex = getGuildSpeciesIndex(bm, tempStr);
//	if(speciesIndex == -1)
//	{
//		speciesIndex = getSpeciesIndex(bm, tempStr);
//		if(speciesIndex == -1)
//			quit("DVFunction - Failed to find a match for the species name %s, original parameter = %s\n", tempStr, str);
//	}
//	readArray(&values, bm->K_num_fisheries, valueStr, fp, no_checking, str);
//
//	for(i=0; i < bm->K_num_fisheries; i++)
//	{
//		bm->SP_FISHERYprms[speciesIndex][i][deemedvalue_id] = values[i];
//	}
//
//	// Free allocated memory
//	free(values);
//}

