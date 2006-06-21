/************************************************************************************
    File:		ateconomicsetup.c 
	Created:	27/10/2004
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
	Purpose:	C file for running the setup of economic models in Atlantis.
 
    Note: 
 
    Revisions:  3/10/2005 Added contents of parameter readin routines
				initEconomic(), FreeEconParamArrays(), readModelEconParameter()
				and readEconValue()


************************************************************************************

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include <attime.h>
#include "ateconomic.h"
#include "ateconomicsetup.h"
  
/**********************************************************************
Initialisation.

The routine initEconomic() is called once at the beginning of
the run. It carries out the following steps.

1. Read economic parameter files

2. It allocates space for economic indicator vectors used in the economic models.
*/

void initEconomic(MSEBoxModel *bm, FILE *llogfp) 
/* This routine is to initialise biological global data, 
 * and is called by main() in transport module.
 */ 
{
	char   economicsfile[120];
	int i;
	int maxmonth = 12;	
	int totpi = bm->K_num_subfleet * bm->K_num_fisheries * maxmonth;
	
	
	printf("Initialise economics\n");

	if(!bm->flagecon_on){
		/* Not using economics so skip it, set the arrays and leave */
		printf("Skipping economics as not active\n");
		bm->BlackBook = (double *****)d_alloc5d(3, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		bm->BoxAlloc = (double ****)d_alloc4d(3, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		bm->MonthAlloc = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		bm->QuotaAlloc = (double ****)d_alloc4d(K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		bm->SpatialBlackBook = (double *****)d_alloc5d(3, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		bm->SpatialCPUE = (double ****)d_alloc4d(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		return;
	}

	/* Build global vectors ******************************************************************
	Using sjwlib routines for doubles and ints but spell it out in standard c for Name case */
	strcpy(economicsfile, bm->econprmIfname);

	/* Read fisheries parameters ***************************************************/
	printf("Start reading economics parameters from %s.\n", economicsfile);
	if (readModelEconParameter(bm, economicsfile) == FALSE){
		fprintf(llogfp,"Error in economics parameter file !! \n");
		quit("Error in economics parameter file !! \n");
	}

	/* Create economic arrays */
	ax = (double *)d_alloc1d(totpi);
	best_subfleet = (int *)i_alloc1d(bm->K_num_fisheries);
	bm->BlackBook = (double *****)d_alloc5d(3, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
	boats_free = (int **)i_alloc2d(bm->K_num_subfleet, bm->K_num_fisheries);
	bm->BoxAlloc = (double ****)d_alloc4d(3, 12, bm->K_num_subfleet, bm->K_num_fisheries);
	bx = (double *)d_alloc1d(totpi);
	MargRent = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
	bm->MonthAlloc = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
	net_return = (double *)d_alloc1d(bm->K_num_subfleet);
	portweight = (double *)d_alloc1d(bm->K_num_ports);
	bm->QuotaAlloc = (double ****)d_alloc4d(K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
	QuotaRent = (double *)d_alloc1d(bm->K_num_fished_sp);
	bm->SpatialBlackBook = (double *****)d_alloc5d(3, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
	bm->SpatialCPUE = (double ****)d_alloc4d(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
	tot_marg_rent = (double **)d_alloc2d(bm->K_num_subfleet, bm->K_num_fisheries);

	/* Set indices of all tracers and variables */
	InitialiseEconArrays(bm);	  
	
	/* Populate arrays ***********************************************************/
	printf("Populate economic arrays\n");

	for(i=0; i<bm->K_num_subfleet; i++){
		/* Indicator flags for each subfleet of each fishery */
		bm->SUBFLEET_ECONprms[midwcCEP_id][i][flag_econind_id] = midwcCEP_flageconindi[i];
		bm->SUBFLEET_ECONprms[jigCEP_id][i][flag_econind_id] = jigCEP_flageconindi[i];
		bm->SUBFLEET_ECONprms[midwcFP_id][i][flag_econind_id] = midwcFP_flageconindi[i];
		bm->SUBFLEET_ECONprms[dredgeBFS_id][i][flag_econind_id] = dredgeBFS_flageconindi[i];
		bm->SUBFLEET_ECONprms[netFD_id][i][flag_econind_id] = netFD_flageconindi[i];
		bm->SUBFLEET_ECONprms[netSH_id][i][flag_econind_id] = netSH_flageconindi[i];
		bm->SUBFLEET_ECONprms[plineFVO_id][i][flag_econind_id] = plineFVO_flageconindi[i];
		bm->SUBFLEET_ECONprms[pseineFVO_id][i][flag_econind_id] = pseineFVO_flageconindi[i];
		bm->SUBFLEET_ECONprms[pseineFP_id][i][flag_econind_id] = pseineFP_flageconindi[i];
		bm->SUBFLEET_ECONprms[trapBMS_id][i][flag_econind_id] = trapBMS_flageconindi[i];
		bm->SUBFLEET_ECONprms[trapFD_id][i][flag_econind_id] = trapFD_flageconindi[i];
		bm->SUBFLEET_ECONprms[dtrawlBMS_id][i][flag_econind_id] = dtrawlBMS_flageconindi[i];
		bm->SUBFLEET_ECONprms[dtrawlCEP_id][i][flag_econind_id] = dtrawlCEP_flageconindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFD_id][i][flag_econind_id] = dtrawlFD_flageconindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFDB_id][i][flag_econind_id] = dtrawlFDB_flageconindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFDO_id][i][flag_econind_id] = dtrawlFDO_flageconindi[i];
		bm->SUBFLEET_ECONprms[midwcFD_id][i][flag_econind_id] = midwcFD_flageconindi[i];
		bm->SUBFLEET_ECONprms[dseineFDB_id][i][flag_econind_id] = dseineFDB_flageconindi[i];
		bm->SUBFLEET_ECONprms[dlineFD_id][i][flag_econind_id] = dlineFD_flageconindi[i];
		bm->SUBFLEET_ECONprms[dlineFVS_id][i][flag_econind_id] = dlineFVS_flageconindi[i];
		bm->SUBFLEET_ECONprms[dlineSH_id][i][flag_econind_id] = dlineSH_flageconindi[i];
		bm->SUBFLEET_ECONprms[diveBG_id][i][flag_econind_id] = diveBG_flageconindi[i];
		bm->SUBFLEET_ECONprms[pseineFVS_id][i][flag_econind_id] = pseineFVS_flageconindi[i];
		bm->SUBFLEET_ECONprms[cullPIN_id][i][flag_econind_id] = cullPIN_flageconindi[i];
		bm->SUBFLEET_ECONprms[recfish_id][i][flag_econind_id] = recfish_flageconindi[i];
		bm->SUBFLEET_ECONprms[ptrawlPWN_id][i][flag_econind_id] = ptrawlPWN_flageconindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFBP_id][i][flag_econind_id] = dtrawlFBP_flageconindi[i];
		bm->SUBFLEET_ECONprms[midwcZL_id][i][flag_econind_id] = midwcZL_flageconindi[i];
		bm->SUBFLEET_ECONprms[trapFDE_id][i][flag_econind_id] = trapFDE_flageconindi[i];
		bm->SUBFLEET_ECONprms[dlineFDE_id][i][flag_econind_id] = dlineFDE_flageconindi[i];
		bm->SUBFLEET_ECONprms[netFDE_id][i][flag_econind_id] = netFDE_flageconindi[i];
		bm->SUBFLEET_ECONprms[midwcPWN_id][i][flag_econind_id] = midwcPWN_flageconindi[i];
		bm->SUBFLEET_ECONprms[mowMA_id][i][flag_econind_id] = mowMA_flageconindi[i];

		bm->SUBFLEET_ECONprms[midwcCEP_id][i][flag_indtype_id] = midwcCEP_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[jigCEP_id][i][flag_indtype_id] = jigCEP_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[midwcFP_id][i][flag_indtype_id] = midwcFP_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dredgeBFS_id][i][flag_indtype_id] = dredgeBFS_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[netFD_id][i][flag_indtype_id] = netFD_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[netSH_id][i][flag_indtype_id] = netSH_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[plineFVO_id][i][flag_indtype_id] = plineFVO_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[pseineFVO_id][i][flag_indtype_id] = pseineFVO_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[pseineFP_id][i][flag_indtype_id] = pseineFP_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[trapBMS_id][i][flag_indtype_id] = trapBMS_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[trapFD_id][i][flag_indtype_id] = trapFD_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dtrawlBMS_id][i][flag_indtype_id] = dtrawlBMS_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dtrawlCEP_id][i][flag_indtype_id] = dtrawlCEP_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFD_id][i][flag_indtype_id] = dtrawlFD_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFDB_id][i][flag_indtype_id] = dtrawlFDB_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFDO_id][i][flag_indtype_id] = dtrawlFDO_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[midwcFD_id][i][flag_indtype_id] = midwcFD_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dseineFDB_id][i][flag_indtype_id] = dseineFDB_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dlineFD_id][i][flag_indtype_id] = dlineFD_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dlineFVS_id][i][flag_indtype_id] = dlineFVS_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dlineSH_id][i][flag_indtype_id] = dlineSH_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[diveBG_id][i][flag_indtype_id] = diveBG_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[pseineFVS_id][i][flag_indtype_id] = pseineFVS_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[cullPIN_id][i][flag_indtype_id] = cullPIN_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[recfish_id][i][flag_indtype_id] = recfish_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[ptrawlPWN_id][i][flag_indtype_id] = ptrawlPWN_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dtrawlFBP_id][i][flag_indtype_id] = dtrawlFBP_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[midwcZL_id][i][flag_indtype_id] = midwcZL_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[trapFDE_id][i][flag_indtype_id] = trapFDE_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[dlineFDE_id][i][flag_indtype_id] = dlineFDE_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[netFDE_id][i][flag_indtype_id] = netFDE_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[midwcPWN_id][i][flag_indtype_id] = midwcPWN_flagtypeindi[i];
		bm->SUBFLEET_ECONprms[mowMA_id][i][flag_indtype_id] = mowMA_flagtypeindi[i];
	}

	for(i=0; i<K_ecolharvest_indicators; i++){
		bm->ECON_INDprms[igvp_id][i][ecoefft_ind] = GVP_ecoeffti[i];
		bm->ECON_INDprms[irevland_id][i][ecoefft_ind] = RevLand_ecoeffti[i];
		bm->ECON_INDprms[irevenue_id][i][ecoefft_ind] = Revenue_ecoeffti[i];
		bm->ECON_INDprms[icost_id][i][ecoefft_ind] = Cost_ecoeffti[i];
		bm->ECON_INDprms[icash_id][i][ecoefft_ind] = Cash_ecoeffti[i];
		bm->ECON_INDprms[iinvest_id][i][ecoefft_ind] = Invest_ecoeffti[i];
		bm->ECON_INDprms[icaputil_id][i][ecoefft_ind] = CapUtil_ecoeffti[i];
		bm->ECON_INDprms[ileaseQ_id][i][ecoefft_ind] = LeaseQ_ecoeffti[i];
		bm->ECON_INDprms[isaleQ_id][i][ecoefft_ind] = SaleQ_ecoeffti[i];
		bm->ECON_INDprms[iQtrade_id][i][ecoefft_ind] = TradeQ_ecoeffti[i];
		bm->ECON_INDprms[icostton_id][i][ecoefft_ind] = CostTon_ecoeffti[i];	

		bm->ECON_INDprms[igvp_id][i][escale_ind] = GVP_escalei[i];
		bm->ECON_INDprms[irevland_id][i][escale_ind] = RevLand_escalei[i];
		bm->ECON_INDprms[irevenue_id][i][escale_ind] = Revenue_escalei[i];
		bm->ECON_INDprms[icost_id][i][escale_ind] = Cost_escalei[i];
		bm->ECON_INDprms[icash_id][i][escale_ind] = Cash_escalei[i];
		bm->ECON_INDprms[iinvest_id][i][escale_ind] = Invest_escalei[i];
		bm->ECON_INDprms[icaputil_id][i][escale_ind] = CapUtil_escalei[i];
		bm->ECON_INDprms[ileaseQ_id][i][escale_ind] = LeaseQ_escalei[i];
		bm->ECON_INDprms[isaleQ_id][i][escale_ind] = SaleQ_escalei[i];
		bm->ECON_INDprms[iQtrade_id][i][escale_ind] = TradeQ_escalei[i];
		bm->ECON_INDprms[icostton_id][i][escale_ind] = CostTon_escalei[i];	

		bm->ECON_INDprms[igvp_id][i][escaleB_ind] = GVP_escaleBi[i];
		bm->ECON_INDprms[irevland_id][i][escaleB_ind] = RevLand_escaleBi[i];
		bm->ECON_INDprms[irevenue_id][i][escaleB_ind] = Revenue_escaleBi[i];
		bm->ECON_INDprms[icost_id][i][escaleB_ind] = Cost_escaleBi[i];
		bm->ECON_INDprms[icash_id][i][escaleB_ind] = Cash_escaleBi[i];
		bm->ECON_INDprms[iinvest_id][i][escaleB_ind] = Invest_escaleBi[i];
		bm->ECON_INDprms[icaputil_id][i][escaleB_ind] = CapUtil_escaleBi[i];
		bm->ECON_INDprms[ileaseQ_id][i][escaleB_ind] = LeaseQ_escaleBi[i];
		bm->ECON_INDprms[isaleQ_id][i][escaleB_ind] = SaleQ_escaleBi[i];
		bm->ECON_INDprms[iQtrade_id][i][escaleB_ind] = TradeQ_escaleBi[i];
		bm->ECON_INDprms[icostton_id][i][escaleB_ind] = CostTon_escaleBi[i];	

		bm->ECON_INDprms[igvp_id][i][ethresh_ind] = GVP_ethreshi[i];
		bm->ECON_INDprms[irevland_id][i][ethresh_ind] = RevLand_ethreshi[i];
		bm->ECON_INDprms[irevenue_id][i][ethresh_ind] = Revenue_ethreshi[i];
		bm->ECON_INDprms[icost_id][i][ethresh_ind] = Cost_ethreshi[i];
		bm->ECON_INDprms[icash_id][i][ethresh_ind] = Cash_ethreshi[i];
		bm->ECON_INDprms[iinvest_id][i][ethresh_ind] = Invest_ethreshi[i];
		bm->ECON_INDprms[icaputil_id][i][ethresh_ind] = CapUtil_ethreshi[i];
		bm->ECON_INDprms[ileaseQ_id][i][ethresh_ind] = LeaseQ_ethreshi[i];
		bm->ECON_INDprms[isaleQ_id][i][ethresh_ind] = SaleQ_ethreshi[i];
		bm->ECON_INDprms[iQtrade_id][i][ethresh_ind] = TradeQ_ethreshi[i];
		bm->ECON_INDprms[icostton_id][i][ethresh_ind] = CostTon_ethreshi[i];	

		bm->ECON_INDprms[igvp_id][i][eindtype_ind] = GVP_eindtypei[i];
		bm->ECON_INDprms[irevland_id][i][eindtype_ind] = RevLand_eindtypei[i];
		bm->ECON_INDprms[irevenue_id][i][eindtype_ind] = Revenue_eindtypei[i];
		bm->ECON_INDprms[icost_id][i][eindtype_ind] = Cost_eindtypei[i];
		bm->ECON_INDprms[icash_id][i][eindtype_ind] = Cash_eindtypei[i];
		bm->ECON_INDprms[iinvest_id][i][eindtype_ind] = Invest_eindtypei[i];
		bm->ECON_INDprms[icaputil_id][i][eindtype_ind] = CapUtil_eindtypei[i];
		bm->ECON_INDprms[ileaseQ_id][i][eindtype_ind] = LeaseQ_eindtypei[i];
		bm->ECON_INDprms[isaleQ_id][i][eindtype_ind] = SaleQ_eindtypei[i];
		bm->ECON_INDprms[iQtrade_id][i][eindtype_ind] = TradeQ_eindtypei[i];
		bm->ECON_INDprms[icostton_id][i][eindtype_ind] = CostTon_eindtypei[i];	
	}

	/* Initialise subfleet marginal rent and profit */
	InitialiseSubfleets(bm, llogfp);	  

	/* Free memory for those parameter arrays no longer needed (as allocated
	to species/time/cohort specific entries of larger arrays */
	printf("Free unneeded memory\n");
	FreeEconParamArrays(bm);

	/* Read economic time series */
	readEconTimeSeries(bm->forceIfname, "Econ", bm->t_units, &bm->tsGDP);
	bm->GDP_id = 1;	// FIX - as only timeseries entry thus far, make this variable once multiple entries in time series

	return;
}

/* Economic Index names set ********************************************************************/

void setEconIndxNameID(MSEBoxModel *bm)
/* This sets up names of economics performance indices */
{
	sprintf(bm->econindxNAME[fleetnum_id], "%s", "FleetSize");
	sprintf(bm->econindxNAME[fleet_switch_id], "%s", "GearSwitching");
	sprintf(bm->econindxNAME[avgboatsze_id], "%s", "AvgBoatSize");
	sprintf(bm->econindxNAME[overallrent_id], "%s", "TotalRent");
	sprintf(bm->econindxNAME[GrossVal_id], "%s", "GrossValue");
	sprintf(bm->econindxNAME[SubfleetCash_id], "%s", "CashPerSubfleet");
	sprintf(bm->econindxNAME[LeaseVal_id], "%s", "LeaseValue");
	sprintf(bm->econindxNAME[InvestReturn_id], "%s", "InvestReturn");
	sprintf(bm->econindxNAME[RevPerT_id], "%s", "RevenuePerTrip");
	sprintf(bm->econindxNAME[TradeExtent_id], "%s", "TradeExtent");
	sprintf(bm->econindxNAME[RevPerEffort_id], "%s", "RevenuePerEffort");

	return;
}

/* Port Index names set ********************************************************************/

void setPortIndxNameID(MSEBoxModel *bm)
/* This sets up names of port performance indices */
{
	sprintf(bm->portindxNAME[portwgt_id], "%s", "PortActivity");
	sprintf(bm->portindxNAME[portpop_id], "%s", "PortEffectivePop");

	return;
}

/* Subfleet initialisation ********************************************************************/
void InitialiseSubfleets(MSEBoxModel *bm, FILE *llogfp)
/* Initialise marginal profit and rent per month for subfleets */
{
	int nf, ns, sp, month, sp_max_num_fishery, nfid;

	for(month=0; month<12; month++){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			for(ns=0; ns<bm->K_num_subfleet; ns++){
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					QuotaRent[sp]  = 0;
					sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
					for(nfid=0; nfid<sp_max_num_fishery; nfid++){
						if(nf == bm->Fisheries_Indices[sp][nfid]){
							/* Initial marginal profit - boatcatch is from first historic catches 
							(read in from param file) averaged over the year. Soon updated by actual
							catches or end of historical catches so little impact on projection 
							dynamics. FIX - is this true or need to read in season catch for all? */
							bm->MargProfit[nf][ns][sp][month] = bm->SP_FISHERYprms[sp][nfid][saleprice_id]
								- bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id] / (bm->QuotaAlloc[nf][ns][sp][boatcatch_id] + small);
							QuotaRent[sp] += bm->MargProfit[nf][ns][sp][month] / (bm->FISHERYprms[nf][nvessel_id] + small);
						}
					}
				}
			}
		}
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			for(ns=0; ns<bm->K_num_subfleet; ns++){
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					QuotaRent[sp]  = 0;
					sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
					for(nfid=0; nfid<sp_max_num_fishery; nfid++){
						if(nf == bm->Fisheries_Indices[sp][nfid]){
							/* Initial marginal rent */
							for(month=0; month<12; month++){
								bm->MargRent[nf][ns][sp][month] = bm->MargProfit[nf][ns][sp][month] - QuotaRent[sp];;
							}
						}
					}
				}
			}
		}
	}

	return;
}


/* Array initialisation ********************************************************************/
void InitialiseEconArrays(MSEBoxModel *bm)
/* Initialise parameter arrays */
{



	return;
}

/* Memory rationalisation ************************************************************/
void FreeEconParamArrays(MSEBoxModel *bm)
/* Free memory for those parameter arrays no longer needed (as allocated
to species/time/cohort specific entries of larger arrays in the main setup code) */
{
	if(verbose > 1)
		printf("Free economic parameter read-in vectors\n");

	d_free1d(GVP_ecoeffti);
	d_free1d(RevLand_ecoeffti);
	d_free1d(Revenue_ecoeffti);
	d_free1d(Cost_ecoeffti);
	d_free1d(Cash_ecoeffti);
	d_free1d(Invest_ecoeffti);
	d_free1d(CapUtil_ecoeffti);
	d_free1d(LeaseQ_ecoeffti);
	d_free1d(SaleQ_ecoeffti);
	d_free1d(TradeQ_ecoeffti);
	d_free1d(CostTon_ecoeffti);	

	d_free1d(GVP_escalei);
	d_free1d(RevLand_escalei);
	d_free1d(Revenue_escalei);
	d_free1d(Cost_escalei);
	d_free1d(Cash_escalei);
	d_free1d(Invest_escalei);
	d_free1d(CapUtil_escalei);
	d_free1d(LeaseQ_escalei);
	d_free1d(SaleQ_escalei);
	d_free1d(TradeQ_escalei);
	d_free1d(CostTon_escalei);	

	d_free1d(GVP_escaleBi);
	d_free1d(RevLand_escaleBi);
	d_free1d(Revenue_escaleBi);
	d_free1d(Cost_escaleBi);
	d_free1d(Cash_escaleBi);
	d_free1d(Invest_escaleBi);
	d_free1d(CapUtil_escaleBi);
	d_free1d(LeaseQ_escaleBi);
	d_free1d(SaleQ_escaleBi);
	d_free1d(TradeQ_escaleBi);
	d_free1d(CostTon_escaleBi);	

	d_free1d(GVP_ethreshi);
	d_free1d(RevLand_ethreshi);
	d_free1d(Revenue_ethreshi);
	d_free1d(Cost_ethreshi);
	d_free1d(Cash_ethreshi);
	d_free1d(Invest_ethreshi);
	d_free1d(CapUtil_ethreshi);
	d_free1d(LeaseQ_ethreshi);
	d_free1d(SaleQ_ethreshi);
	d_free1d(TradeQ_ethreshi);
	d_free1d(CostTon_ethreshi);	

	d_free1d(GVP_eindtypei);
	d_free1d(RevLand_eindtypei);
	d_free1d(Revenue_eindtypei);
	d_free1d(Cost_eindtypei);
	d_free1d(Cash_eindtypei);
	d_free1d(Invest_eindtypei);
	d_free1d(CapUtil_eindtypei);
	d_free1d(LeaseQ_eindtypei);
	d_free1d(SaleQ_eindtypei);
	d_free1d(TradeQ_eindtypei);
	d_free1d(CostTon_eindtypei);	

	if(verbose > 1)
		printf("Free vessel characteristics read-in parameter vectors\n");

	if(verbose > 1)
		printf("Free subfleet economic parameter read-in vectors\n");

	d_free1d(midwcCEP_flageconindi);
	d_free1d(jigCEP_flageconindi);
	d_free1d(midwcFP_flageconindi);
	d_free1d(dredgeBFS_flageconindi);
	d_free1d(netFD_flageconindi);
	d_free1d(netSH_flageconindi);
	d_free1d(plineFVO_flageconindi);
	d_free1d(pseineFVO_flageconindi);
	d_free1d(pseineFP_flageconindi);
	d_free1d(trapBMS_flageconindi);
	d_free1d(trapFD_flageconindi);
	d_free1d(dtrawlBMS_flageconindi);
	d_free1d(dtrawlCEP_flageconindi);
	d_free1d(dtrawlFD_flageconindi);
	d_free1d(dtrawlFDB_flageconindi);
	d_free1d(dtrawlFDO_flageconindi);
	d_free1d(midwcFD_flageconindi);
	d_free1d(dseineFDB_flageconindi);
	d_free1d(dlineFD_flageconindi);
	d_free1d(dlineFVS_flageconindi);
	d_free1d(dlineSH_flageconindi);
	d_free1d(diveBG_flageconindi);
	d_free1d(pseineFVS_flageconindi);
	d_free1d(cullPIN_flageconindi);
	d_free1d(recfish_flageconindi);
	d_free1d(ptrawlPWN_flageconindi);
	d_free1d(dtrawlFBP_flageconindi);
	d_free1d(midwcZL_flageconindi);
	d_free1d(trapFDE_flageconindi);
	d_free1d(dlineFDE_flageconindi);
	d_free1d(netFDE_flageconindi);
	d_free1d(midwcPWN_flageconindi);
	d_free1d(mowMA_flageconindi);

	d_free1d(midwcCEP_flagtypeindi);
	d_free1d(jigCEP_flagtypeindi);
	d_free1d(midwcFP_flagtypeindi);
	d_free1d(dredgeBFS_flagtypeindi);
	d_free1d(netFD_flagtypeindi);
	d_free1d(netSH_flagtypeindi);
	d_free1d(plineFVO_flagtypeindi);
	d_free1d(pseineFVO_flagtypeindi);
	d_free1d(pseineFP_flagtypeindi);
	d_free1d(trapBMS_flagtypeindi);
	d_free1d(trapFD_flagtypeindi);
	d_free1d(dtrawlBMS_flagtypeindi);
	d_free1d(dtrawlCEP_flagtypeindi);
	d_free1d(dtrawlFD_flagtypeindi);
	d_free1d(dtrawlFDB_flagtypeindi);
	d_free1d(dtrawlFDO_flagtypeindi);
	d_free1d(midwcFD_flagtypeindi);
	d_free1d(dseineFDB_flagtypeindi);
	d_free1d(dlineFD_flagtypeindi);
	d_free1d(dlineFVS_flagtypeindi);
	d_free1d(dlineSH_flagtypeindi);
	d_free1d(diveBG_flagtypeindi);
	d_free1d(pseineFVS_flagtypeindi);
	d_free1d(cullPIN_flagtypeindi);
	d_free1d(recfish_flagtypeindi);
	d_free1d(ptrawlPWN_flagtypeindi);
	d_free1d(dtrawlFBP_flagtypeindi);
	d_free1d(midwcZL_flagtypeindi);
	d_free1d(trapFDE_flagtypeindi);
	d_free1d(dlineFDE_flagtypeindi);
	d_free1d(netFDE_flagtypeindi);
	d_free1d(midwcPWN_flagtypeindi);
	d_free1d(mowMA_flagtypeindi);

	return;
}

/* Parameter reading **********************************************************************/

double  readEconValue(int localecotest, FILE *infile, int entry_type, char *valueName)
/*  This routine reads parameters value of social and economic models and
    modelling process according to its name, by searching from the begining of the file. 
 
    Inputs: FILE  *infile:  handle of input file,  
	 	    char  *valueName: parameter name.
    Output: returned value of the parameter, or 0.0 if it's not found.
 */
{
    double	value, base, diff;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;

   /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) { 
	   ch = buf[0];
	   if ( (ch != '#') && (ch != ' ') && 
		(ch != '\n')&& (ch != '\t') )
	   {  /* it's a parameter line */

	      varstr = strtok( buf, seps);

	      if (strcmp(varstr, valueName) == 0) {
			valuestr = strtok( NULL, seps);
			if (localecotest > 2)
				printf("Economics parameter: %s = %s\n", varstr, valuestr);
 			value = (double) atof(valuestr);
			if (value < 0.0) 
				quit("Error: Parameter %s with an invalid value: %e\n",varstr, value);
			switch(entry_type){
			case no_checking:
			/* No check necessary */
				break;
			case binary_check:
				/* flag value so either 1 or 0 */
				if(value != 0.0 && value != 1.0)
					quit("Error: flag %s must be either 1 or 0\n", valueName);
				break;
			case proportion_check:
				/* value must be between 0 and 1 */
				if(value < 0.0 && value > 1.0)
					quit("Error: flag %s must be between 0 and 1 (currently %f)\n", valueName, value);
				break;
			case integer_check:
				/* value must be an integer */
				base = floor(value);
				diff = fabs(base - value);
				if(diff > 0)
					quit("Error: %s must be an integer value (currently %f)\n", valueName, value);
				break;
			default:
				quit("Error: entry_value must be set to 0, 1, 2, or 4, but current set to %d for %s (entry type 3 only makes sense for arrays as it is a sum check, no use for single values)\n", entry_type, valueName);
				break;
			}
			
	        return value;
	      }	  
	   }
    } 
    quit("Error: Cannot find harvest or management parameter %s.\n", valueName); 
    return 0.0;
}

int readModelEconParameter(MSEBoxModel *bm, char *filename)
/*  This routine reads all parameters of the economics models
 *
 *  Input:  char *filename: pointer to constant filename 
 *
 */
{
	FILE	*infile;
	double  numsec = 86400.0;		/* number of seconds in a day */
	double  numsechr = 3600.0;		/* number of seconds in a hour */
	int  quarters = 4;				/* number of quarters a year */
	int	 necolhav = K_ecolharvest_indicators;
	int nsubfleet = bm->K_num_subfleet;

	if ((infile = fopen(filename, "rt")) == NULL)
	{ 
	  fprintf(stderr, "Cannot open economics input file. \n");
	  return FALSE;
	}
	/* Note: time dependent parameters adjusted from /d to /s */

/* Flags and switches */
	/* Those determining set-up and recording */
	printf("Economics parameter file loading\n");
	printf("0                                 100\n");
	printf("*");
	
	printf("**");

	/* FIX - Code up readin of vessel characteristics and original catches so can set initial marginal rents and profits */

	printf("**");

	/* Basic economic indicators */
	readkeyprm_darray_checked(infile, binary_check, midwcCEP_flageconind, &midwcCEP_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, jigCEP_flageconind, &jigCEP_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcFP_flageconind, &midwcFP_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dredgeBFS_flageconind, &dredgeBFS_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, netFD_flageconind, &netFD_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, netSH_flageconind, &netSH_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, plineFVO_flageconind, &plineFVO_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, pseineFVO_flageconind, &pseineFVO_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, pseineFP_flageconind, &pseineFP_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, trapBMS_flageconind, &trapBMS_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, trapFD_flageconind, &trapFD_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlBMS_flageconind, &dtrawlBMS_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlCEP_flageconind, &dtrawlCEP_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFD_flageconind, &dtrawlFD_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFDB_flageconind, &dtrawlFDB_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFDO_flageconind, &dtrawlFDO_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcFD_flageconind, &midwcFD_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dseineFDB_flageconind, &dseineFDB_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineFD_flageconind, &dlineFD_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineFVS_flageconind, &dlineFVS_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineSH_flageconind, &dlineSH_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, diveBG_flageconind, &diveBG_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, pseineFVS_flageconind, &pseineFVS_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, cullPIN_flageconind, &cullPIN_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, recfish_flageconind, &recfish_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, ptrawlPWN_flageconind, &ptrawlPWN_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFBP_flageconind, &dtrawlFBP_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcZL_flageconind, &midwcZL_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, trapFDE_flageconind, &trapFDE_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineFDE_flageconind, &dlineFDE_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, netFDE_flageconind, &netFDE_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcPWN_flageconind, &midwcPWN_flageconindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, mowMA_flageconind, &mowMA_flageconindi, &nsubfleet, bm->K_num_subfleet);

	readkeyprm_darray_checked(infile, binary_check, midwcCEP_flagtypeind, &midwcCEP_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, jigCEP_flagtypeind, &jigCEP_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcFP_flagtypeind, &midwcFP_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dredgeBFS_flagtypeind, &dredgeBFS_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, netFD_flagtypeind, &netFD_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, netSH_flagtypeind, &netSH_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, plineFVO_flagtypeind, &plineFVO_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, pseineFVO_flagtypeind, &pseineFVO_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, pseineFP_flagtypeind, &pseineFP_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, trapBMS_flagtypeind, &trapBMS_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, trapFD_flagtypeind, &trapFD_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlBMS_flagtypeind, &dtrawlBMS_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlCEP_flagtypeind, &dtrawlCEP_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFD_flagtypeind, &dtrawlFD_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFDB_flagtypeind, &dtrawlFDB_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFDO_flagtypeind, &dtrawlFDO_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcFD_flagtypeind, &midwcFD_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dseineFDB_flagtypeind, &dseineFDB_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineFD_flagtypeind, &dlineFD_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineFVS_flagtypeind, &dlineFVS_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineSH_flagtypeind, &dlineSH_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, diveBG_flagtypeind, &diveBG_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, pseineFVS_flagtypeind, &pseineFVS_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, cullPIN_flagtypeind, &cullPIN_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, recfish_flagtypeind, &recfish_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, ptrawlPWN_flagtypeind, &ptrawlPWN_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dtrawlFBP_flagtypeind, &dtrawlFBP_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcZL_flagtypeind, &midwcZL_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, trapFDE_flagtypeind, &trapFDE_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, dlineFDE_flagtypeind, &dlineFDE_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, netFDE_flagtypeind, &netFDE_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, midwcPWN_flagtypeind, &midwcPWN_flagtypeindi, &nsubfleet, bm->K_num_subfleet);
	readkeyprm_darray_checked(infile, binary_check, mowMA_flagtypeind, &mowMA_flagtypeindi, &nsubfleet, bm->K_num_subfleet);

	printf("**");


	printf("**");

	
	printf("**");


	printf("**");

	readkeyprm_darray_checked(infile, no_checking, GVP_ecoefft, &GVP_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, RevLand_ecoefft, &RevLand_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Revenue_ecoefft, &Revenue_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cost_ecoefft, &Cost_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cash_ecoefft, &Cash_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Invest_ecoefft, &Invest_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CapUtil_ecoefft, &CapUtil_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, LeaseQ_ecoefft, &LeaseQ_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, SaleQ_ecoefft, &SaleQ_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, TradeQ_ecoefft, &TradeQ_ecoeffti, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CostTon_ecoefft, &CostTon_ecoeffti, &necolhav, K_ecolharvest_indicators);	

	printf("**");

	readkeyprm_darray_checked(infile, no_checking, GVP_escale, &GVP_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, RevLand_escale, &RevLand_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Revenue_escale, &Revenue_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cost_escale, &Cost_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cash_escale, &Cash_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Invest_escale, &Invest_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CapUtil_escale, &CapUtil_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, LeaseQ_escale, &LeaseQ_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, SaleQ_escale, &SaleQ_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, TradeQ_escale, &TradeQ_escalei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CostTon_escale, &CostTon_escalei, &necolhav, K_ecolharvest_indicators);	

	printf("**");

	readkeyprm_darray_checked(infile, no_checking, GVP_escaleB, &GVP_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, RevLand_escaleB, &RevLand_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Revenue_escaleB, &Revenue_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cost_escaleB, &Cost_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cash_escaleB, &Cash_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Invest_escaleB, &Invest_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CapUtil_escaleB, &CapUtil_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, LeaseQ_escaleB, &LeaseQ_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, SaleQ_escaleB, &SaleQ_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, TradeQ_escaleB, &TradeQ_escaleBi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CostTon_escaleB, &CostTon_escaleBi, &necolhav, K_ecolharvest_indicators);	

	printf("**");

	readkeyprm_darray_checked(infile, no_checking, GVP_ethresh, &GVP_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, RevLand_ethresh, &RevLand_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Revenue_ethresh, &Revenue_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cost_ethresh, &Cost_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Cash_ethresh, &Cash_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, Invest_ethresh, &Invest_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CapUtil_ethresh, &CapUtil_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, LeaseQ_ethresh, &LeaseQ_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, SaleQ_ethresh, &SaleQ_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, TradeQ_ethresh, &TradeQ_ethreshi, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, no_checking, CostTon_ethresh, &CostTon_ethreshi, &necolhav, K_ecolharvest_indicators);	

	printf("**");

	readkeyprm_darray_checked(infile, integer_check, GVP_eindtype, &GVP_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, RevLand_eindtype, &RevLand_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, Revenue_eindtype, &Revenue_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, Cost_eindtype, &Cost_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, Cash_eindtype, &Cash_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, Invest_eindtype, &Invest_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, CapUtil_eindtype, &CapUtil_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, LeaseQ_eindtype, &LeaseQ_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, SaleQ_eindtype, &SaleQ_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, TradeQ_eindtype, &TradeQ_eindtypei, &necolhav, K_ecolharvest_indicators);
	readkeyprm_darray_checked(infile, integer_check, CostTon_eindtype, &CostTon_eindtypei, &necolhav, K_ecolharvest_indicators);	
 
	printf("**");

	/* Newell et al parameters - for quota lease price model */
	bm->price_Coefft = readEconValue(bm->ecotest, infile, no_checking, "price_Coefft");
	bm->price_CoefftSq  = readEconValue(bm->ecotest, infile, no_checking, "price_CoefftSq");
	bm->cost_Coefft = readEconValue(bm->ecotest, infile, no_checking, "cost_Coefft");
	bm->prev_fill_Coefft = readEconValue(bm->ecotest, infile, no_checking, "prev_fill_Coefft");
	bm->prev_fill_CoefftSq = readEconValue(bm->ecotest, infile, no_checking, "prev_fill_CoefftSq");
	bm->part_fill_Coefft = readEconValue(bm->ecotest, infile, no_checking, "part_fill_Coefft");
	bm->part_fill_CoefftSq = readEconValue(bm->ecotest, infile, no_checking, "part_fill_CoefftSq");
	bm->bind_Coefft = readEconValue(bm->ecotest, infile, no_checking, "bind_Coefft");
	bm->tac_trend_Coefft = readEconValue(bm->ecotest, infile, no_checking, "tac_trend_Coefft");
	bm->const_Coefft = readEconValue(bm->ecotest, infile, no_checking, "const_Coefft");
	bm->GDP_Coefft = readEconValue(bm->ecotest, infile, no_checking, "GDP_Coefft");		

	printf("*");


	printf("*");


	printf("**");


	printf("*");


	printf("**");


	printf("**");


	printf("**");


	printf("* done \n");

	fclose(infile);
	return TRUE;
}

/****************************************************************************************************
Free economic arrays 
*/
void freeEconomic(MSEBoxModel *bm)
{
	if(!bm->flagecon_on){
		/* Not using economics so skip it */
		return;
	}

	printf("Freeing assessment specific arrays\n");

	d_free1d(ax);
	i_free1d(best_subfleet);
	i_free2d(boats_free); 
	d_free1d(bx);
	d_free4d(MargRent);
	d_free1d(net_return);
	d_free1d(portweight);
	d_free1d(QuotaRent);
	d_free2d(tot_marg_rent);
	
	return;
}