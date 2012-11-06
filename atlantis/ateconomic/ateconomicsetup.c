/**************************************************************************//**
\file
\brief C file for running the setup of economic models in Atlantis.
\ingroup ateconomic

    File:		ateconomicsetup.c
	Created:	27/10/2004
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
	Purpose:	C file for running the setup of economic models in Atlantis.

    Note:

    Revisions:  3/10/2005 Added contents of parameter readin routines
				initEconomic(), FreeEconParamArrays(), readModelEconParameter()
				and readEconValue()

				13/03/2008 Bec Gorton
				Added the code to convert the input file and parse the file based on
				tags.

				16-04-2008 Beth Fulton
					Fixed inQuota readin (in initEonomic) so ignores inactive subfleets and species
					with no quota restrictions


				02-02-2009 Bec Gorton
				Moved the freeing of the economic arrays in the bm structure into the freeEconomic
				function in this file instead of them being freed in the shutdownmodel function. This
				means that we can check to see if the conomic module is on - if not these
				arrays should not be freed.

				03-04-2009 Bec Gorton
				Changed the initEconomic function to not allocate any memory unless bm->flagecon_on is true.

				27-08-2009 Beth Fulton
				Added option so clear whether TAC from harvest file is added to or superseded by infor from econ.prm

				30-09-3009 Bec Gorton
				Added some code to free up some new arrays correctly.

				04-05-2010 Bec Gorton
				Changed the allocation of the bm->blackBook array to use the K_num_BBook_prms value. This
				array was not being allocated the correct size resulting in a memory overwrite.

				26-11-2010 Beth Fulton
				Put in a more accurate (algebraically speaking) way of initialising discards

				11-02-2011 Bec Gorton
				Added code to read in the friendship network values from a csv file. Could probably
				be done in a more generic manner but this will do for now.

				11-10-2011 Beth Fulton
				Added a check whether bulkTAC and if it is (i.e. multiyear spanning TAC) then apply a multiplication of
				Allocation * tac_resetperiod_id length so that annual size allocation read-in converted to multi-year TAC


******************************************************************************/


/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include "ateconomic.h"
#include "ateconomicsetup.h"
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atFileConvert.h"
#include "ateconParamIO.h"

void economicPreLoadArrayAllocation(MSEBoxModel *bm);
void economicPostLoadArrayAllocation(MSEBoxModel *bm);
int Read_FriendShip_Network(MSEBoxModel *bm, char *filePath);

void setUpInputnames(MSEBoxModel *bm)
{
	//int i;
	EconIndicatorInputNames =  (char **)c_alloc2d(15, K_sub_fleet_params);

//	for(i = 0; i < K_sub_fleet_params; i++)
//	{
//		//EconIndicatorInputNames[i] = "";
//		sprintf(EconIndicatorInputNames[i], "%s", "");
//	}

	sprintf(EconIndicatorInputNames[nboat_id], "%s", "nboat");
	sprintf(EconIndicatorInputNames[boat_size_id], "%s", "boat_size");
	sprintf(EconIndicatorInputNames[crew_size_id], "%s", "crewsize");
	sprintf(EconIndicatorInputNames[home_port_id], "%s", "home_port");
	sprintf(EconIndicatorInputNames[FCwgtscale_id], "%s", "FCwgtscale");
	sprintf(EconIndicatorInputNames[max_trip_length_id], "%s", "triplength");
	sprintf(EconIndicatorInputNames[ShotLength_id], "%s", "ShotLength");
	sprintf(EconIndicatorInputNames[down_time_id], "%s", "DownTime");
	sprintf(EconIndicatorInputNames[choicebuffer_id], "%s", "choicebuffer");
	sprintf(EconIndicatorInputNames[effortDiscount_id], "%s", "EffortDiscount");
	sprintf(EconIndicatorInputNames[bycatchDiscount_id], "%s", "BycatchDiscount");
	sprintf(EconIndicatorInputNames[var_cost_id], "%s", "varcost");
	sprintf(EconIndicatorInputNames[supp_cost_id], "%s", "suppcost");
	sprintf(EconIndicatorInputNames[switch_cost_id], "%s", "switchcost");
	sprintf(EconIndicatorInputNames[newboat_cost_id], "%s", "newcost");
	sprintf(EconIndicatorInputNames[tol_debt_id], "%s", "TolDebt");
	sprintf(EconIndicatorInputNames[fuel_cost_id], "%s", "fuelcost");
	sprintf(EconIndicatorInputNames[gear_cost_id], "%s", "gearcost");
	sprintf(EconIndicatorInputNames[unload_cost_id], "%s", "unloadcost");
	sprintf(EconIndicatorInputNames[fixed_cost_id], "%s", "fixedcost");
	sprintf(EconIndicatorInputNames[capital_cost_id], "%s", "capitalcost");
	sprintf(EconIndicatorInputNames[crewshare_id], "%s", "crewshare");
	sprintf(EconIndicatorInputNames[mgmt_cost_id], "%s", "mgmtcost");
	sprintf(EconIndicatorInputNames[flexweight_orig_id], "%s", "flexweight");
	sprintf(EconIndicatorInputNames[resale_id], "%s", "resale");
	sprintf(EconIndicatorInputNames[buyout_id ], "%s", "buyout");
	sprintf(EconIndicatorInputNames[propbuyback_id], "%s", "propbuyback");
	sprintf(EconIndicatorInputNames[flag_econind_id], "%s", "flageconind");
	sprintf(EconIndicatorInputNames[flag_indtype_id], "%s", "flagtypeind");
	sprintf(EconIndicatorInputNames[betarev_id], "%s", "betarev");
	sprintf(EconIndicatorInputNames[minprob_id], "%s", "minprob");
	sprintf(EconIndicatorInputNames[down_time_id], "%s", "minDownTime");
	sprintf(EconIndicatorInputNames[hold_capacity_id], "%s", "hold_capacity");

}

void setUpEntryNames(MSEBoxModel *bm)
{

	//int i;
	entryInputNames =  (char **)c_alloc2d(15, K_num_entry_indabc);

//	for(i = 0; i < K_num_entry_indabc; i++)
//	{
//		sprintf(entryInputNames[i], "%s", "");
//	}

	sprintf(entryInputNames[ecoefft_ind], "%s", "ecoefft");
	sprintf(entryInputNames[escale_ind], "%s", "escale");
	sprintf(entryInputNames[escaleB_ind], "%s", "escaleB");
	sprintf(entryInputNames[ethresh_ind], "%s", "ethresh");
	sprintf(entryInputNames[eindtype_ind], "%s", "eindtype");

	econInputNames =  (char **)c_alloc2d(15, K_econ_indicators);

//	for(i = 0; i < K_econ_indicators; i++)
//	{
//		sprintf(econInputNames[i], "%s", "");
//	}

	sprintf(econInputNames[igvp_id], "%s", "GVP");
	sprintf(econInputNames[irevland_id], "%s", "RevLand");
	sprintf(econInputNames[irevenue_id], "%s", "Revenue");
	sprintf(econInputNames[icost_id], "%s", "Cost");
	sprintf(econInputNames[icash_id], "%s", "Cash");
	sprintf(econInputNames[iinvest_id], "%s", "Invest");
	sprintf(econInputNames[icaputil_id], "%s", "CapUtil");
	sprintf(econInputNames[ileaseQ_id], "%s", "LeaseQ");
	sprintf(econInputNames[isaleQ_id], "%s", "SaleQ");
	sprintf(econInputNames[iQtrade_id], "%s", "TradeQ");
	sprintf(econInputNames[icostton_id], "%s", "CostTon");
}

/**************************************************************************//**
 *
 * \brief This routine is to initialise biological global data,
 * and is called by main() in transport module.
 * Initialisation.
 *
 * The routine initEconomic() is called once at the beginning of
 * the run. It carries out the following steps.
 *
 * 1. Read economic parameter files
 *
 * 2. It allocates space for economic indicator vectors used in the economic models.
 *
 *****************************************************************************/
void initEconomic(MSEBoxModel *bm, FILE *llogfp)
{
	char   economicsfile[120];
	double this_catch = 0.0, this_effort = 0, max_month_effort = 0, down_time = 0, tot_quota_owned = 0, tot_TAC = 0, loadDetFC = 0;
	double divnumhr = 1.0 / 24.0;
	int i = 0, b = 0, nf = 0, ns = 0, porti = 0, home_port = 0, mth = 0, sp = 0, spp_id = 0, quitcheck = 0, in_quota = 0,
		trade_sp = 0, flagspdiscard = 0, chrt = 0;
	int maxmonth = 12;
	int key_id = 0;		// As only one economic property time series thus far - FIX make this read from array if get multiple time series
	char convertedFileName[50];

	printf("Initialise economics\n");


	if(!bm->flagecon_on){
		/* Not using economics so skip it, set the arrays and leave */
		printf("Skipping economics as not active\n");
		return;
	}

	allocateEconomicStruct(bm);

	setUpInputnames(bm);
	setUpEntryNames(bm);

	// Allocate memory for the box model arrays.
	economicPreLoadArrayAllocation(bm);

	/* Build global vectors ******************************************************************
	Using sjwlib routines for doubles and ints but spell it out in standard c for Name case */
	strcpy(economicsfile, bm->econprmIfname);

	// Build the converted filename
	sprintf(convertedFileName, "con_%s", economicsfile);
	// Convert the file.

	// 0 is return is the file is already converted, else 1 is returned.
	if(econ_convertFile(economicsfile, convertedFileName) == 1)
	{
		strcpy(economicsfile, convertedFileName);
	}


	/* Read fisheries parameters ***************************************************/
	if (readModelEconParameter(bm, economicsfile, llogfp) == FALSE){
		fprintf(llogfp,"Error in economics parameter file !! \n");
		quit("Error in economics parameter file !! \n");
	}


	/* Create economic arrays and set indices of all tracers and variables */
	economicPostLoadArrayAllocation(bm);

	/* Populate arrays ***********************************************************/
	printf("Populate economic arrays\n");

	for(i=0; i<bm->K_num_subfleet; i++){

		for(b=0; b<bm->K_num_fisheries; b++){
			/* Correct unloading cost from per tonne to per kg */
			bm->SUBFLEET_ECONprms[b][i][unload_cost_id] /= 1000.0;
			/* Re4cord starting fleet size */
			bm->SUBFLEET_ECONprms[b][i][nboat_orig_id] = bm->SUBFLEET_ECONprms[b][i][nboat_id];
		}

		for(nf = 0; nf < bm->K_num_fisheries; nf++)
		{
			bm->SUBFLEET_ECONprms[nf][i][ShotLength_id] = bm->SUBFLEET_ECONprms[nf][i][ShotLength_id] * divnumhr;
		}
	}

	/* Set up effective flex weights */
	if(!bm->hist_only){
		for(nf=0; nf< bm->K_num_fisheries; nf++){
			for(i=0; i<bm->K_num_subfleet; i++){
				bm->SUBFLEET_ECONprms[nf][i][flexweight_id] = bm->SUBFLEET_ECONprms[nf][i][flexweight_orig_id];
			}
		}
	} else {
		for(nf=0; nf< bm->K_num_fisheries; nf++){
			for(i=0; i<bm->K_num_subfleet; i++){
				bm->SUBFLEET_ECONprms[nf][i][flexweight_id] = 0.0;
			}
		}
	}

	for(i=0; i<bm->K_num_fisheries; i++){
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			bm->SP_FISHERYprms[sp][i][FixedMinTax_id] = FixedMinTaxi[sp];
		}
	}

	for(i=0; i<bm->K_num_fisheries; i++)
	{

		/* Convert quotas to kg from tonnes and update catch_allowed for the first time step */
		if(bm->FISHERYprms[i][flageffortmodel_id] > rec_econ_model){
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				bm->inQuota[i][sp] = 0;
				spp_id = bm->SPid[sp];
				bm->SP_FISHERYprms[spp_id][i][catch_allowed] = 0;

				/* If superseding TAC from harvest prm with that from econ prm warn the user */
				if(bm->UseEconQuotaDefine){
					warn("Using TAC from econ.prm in place of that from harvest.prm\n");
				} else {
					warn ("Adding quota from econ.prm to that from harvest.prm\n");
				}
		
				tot_quota_owned = 0;
				for(b=0; b<bm->FISHERYprms[i][nsubfleets_id]; b++){

//					if(sp == FVD_id){
//						fprintf(llogfp, "%s by %s-%d catch_allowed %e (vs %e)\n", bm->spNAME[sp], bm->fisheryNAME[i], b, bm->QuotaAlloc[i][b][sp][owned_id], no_quota);
//					}

					if(bm->QuotaAlloc[i][b][sp][owned_id] < no_quota)
						bm->inQuota[i][sp] = 1;

					/* Convert from tonnes to kg */
					bm->QuotaAlloc[i][b][sp][owned_id] *= 1000.0;

			       /* If using Bulk TAC then scale up allocation accordingly - so goes from annual to the multi-year period length */
			       if( bm->bulkTAC && (bm->SP_prms[sp][tac_resetperiod_id] > 1.0)) {
			    	   bm->QuotaAlloc[i][b][sp][owned_id] *= bm->SP_prms[sp][tac_resetperiod_id];
			       }

			       // Get final sum
			       tot_quota_owned += bm->QuotaAlloc[i][b][sp][owned_id];
				}
				tot_TAC = 0;
				for(b=0; b<bm->FISHERYprms[i][nsubfleets_id]; b++){
					/* Up date to include  "discard" quota contribution - stored in TACamt from harvest.prm
					(typically when doing flagTACindcludDiscards so beefing up the total TAC to give room for discards) */
					if(!bm->UseEconQuotaDefine) /* you can't have unallocated quota */
						bm->QuotaAlloc[i][b][sp][owned_id] += (bm->TACamt[sp][i][now_id]* bm->QuotaAlloc[i][b][sp][owned_id] / (tot_quota_owned + small_num));
					bm->QuotaAlloc[i][b][sp][oldquota_id] = bm->QuotaAlloc[i][b][sp][owned_id];
					tot_TAC += bm->QuotaAlloc[i][b][sp][owned_id];
				}
				/* Update old TAC - make sure it the TAC value reflects the Quota and TAC values. */
				bm->TACamt[sp][i][now_id] = tot_TAC;
				bm->TACamt[sp][i][old_id] = bm->TACamt[sp][i][now_id];

				fprintf(llogfp,"Quota on %s is %e kg for %s\n", bm->spNAME[spp_id], bm->TACamt[sp][i][now_id], bm->fisheryNAME[i]);

				trade_sp = (int)(bm->SP_FISHERYprms[sp][i][flagquota_id]);
				/*if(trade_sp != bm->inQuota[i][sp]){
					printf("trade_sp = %d\n", trade_sp);
					printf("sp = %d\n", sp);
					printf("fishey =  %d\n", i);
					quit("How can the species be under quota but not tradeable? There must be a mismatch between TAC_F?? in harvest.prm and OwnQuotaF?? in econ.prm\n");
				}
				*/

				bm->SP_FISHERYprms[spp_id][i][catch_allowed] = bm->TACamt[sp][i][now_id] * kg_2_mg / bm->X_CN;;
				if(bm->SP_FISHERYprms[spp_id][i][catch_allowed] > bm->SP_FISHERYprms[spp_id][i][trip_lim_id])
					bm->SP_FISHERYprms[spp_id][i][catch_allowed] = bm->SP_FISHERYprms[spp_id][i][trip_lim_id];
			}
			for(sp=bm->K_num_fished_sp; sp<bm->K_num_impacted_sp; sp++){
				spp_id = bm->SPid[sp];
				bm->SP_FISHERYprms[spp_id][i][catch_allowed] = MAXDOUBLE;
				bm->TACamt[sp][i][now_id] = bm->SP_FISHERYprms[spp_id][i][catch_allowed];
			}
		}


		for(ns=0; ns<bm->K_num_subfleet; ns++){
			this_catch = 0.0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				/* Initialise subfleet targeting */
				bm->SUBFISHERYtarget[i][ns][sp] = bm->FISHERYtarget[i][sp];
				spp_id = bm->SPid[sp];

				for(mth=0; mth<12; mth++){
					/* Set initial BlackBook values for the starting year */
					if(flaglbs){
						/* Convert from pounds if necessary */
						bm->BlackBook[i][ns][sp][mth][hist_id] /= 2.2;
					}
					bm->BlackBook[i][ns][sp][mth][expect_id] = bm->BlackBook[i][ns][sp][mth][hist_id];
					bm->BlackBook[i][ns][sp][mth][current_id] = bm->BlackBook[i][ns][sp][mth][hist_id];
				}

				/* Initialise boatcatch - using average value per week in first month */
				bm->QuotaAlloc[i][ns][sp][boatcatch_id] = bm->BlackBook[i][ns][sp][0][hist_id] * (7.0 / 30.0);
				bm->QuotaAlloc[i][ns][sp][cummonthcatch_id] = bm->BlackBook[i][ns][sp][0][hist_id];

				/* Get expected discards */
				if( bm->TemporalBycatchAvoid || bm->SpatialBycatchAvoid ){
					flagspdiscard = (int)(bm->SP_FISHERYprms[sp][i][flagdiscard_id]);
					chrt = (int)(bm->SP_prms[sp][age_mat_id]);
					switch(flagspdiscard){
					case fixed_discard:	/* Fixed proportion discarded */
						loadDetFC = bm->SP_FISHERYprms[sp][i][FFCDR_id];
						break;
					case fixedage_discard: /* Fixed proportion per cohort discarded */
						loadDetFC = bm->FFCDR[sp][i][chrt];
						break;
					case size_discard:	/* Size based */
					case impose_discard: /* Read from time series */
					case depend_discard: /* Dependent on catch of other groups */
						/* Not coded as yet */
						quit("No code for having bycatch taxation and this form of dicsarding (size-based, imposed or density dependent) - change flagdiscard or recode\n");
						break;
					}
					/* To get discards from catch you must multiply catch by (loadDetFC / (1 - loadDetFC))
					 * This is because
					 * 		Catch = Haul - Discards
					 * where Discards = Haul * loadDetFC
					 * so as Catch = Haul * (1 - loadDetFC)
					 * then Haul = Catch / (1 - loadDetFC)
					 * so substituting back in we get Discards = Catch * (loadDetFC / (1 - loadDetFC))
					 */
					bm->QuotaAlloc[i][ns][sp][cummonthbycatch_id] = bm->BlackBook[i][ns][sp][0][hist_id] * (loadDetFC / (small_num + (1.0 - loadDetFC))) * bm->SP_prms[sp][spconcern_id];
					for(mth=0; mth<12; mth++){
						/* Set initial BlackBook bycatch values for the starting year */
						bm->BlackBook[i][ns][sp][mth][bycatch_id] = bm->BlackBook[i][ns][sp][mth][hist_id] * (loadDetFC / (small_num + (1.0 - loadDetFC))) * bm->SP_prms[sp][spconcern_id];
						/*
						if(i == bm->which_fleet){
							fprintf(llogfp,"Blackbook_bycatch for %s-%d on %s in mth: %d set = %e (hist: %e, loadDetFC: %e, spconcern: %e)\n", 
								bm->fisheryNAME[i], ns, bm->spNAME[sp], mth, bm->BlackBook[i][ns][sp][mth][bycatch_id], bm->BlackBook[i][ns][sp][mth][hist_id], loadDetFC, bm->SP_prms[sp][spconcern_id]);
						}
						*/

						for(b=0; b<bm->nbox; b++){
							bm->SpatialDisPUE[i][ns][mth][b] = bm->SpatialCPUE[i][ns][mth][b] * (loadDetFC / (small_num + (1.0 - loadDetFC))) * bm->SP_prms[sp][spconcern_id];
						}
					}

				} else
					bm->QuotaAlloc[i][ns][sp][cummonthbycatch_id] = 0;

				//fprintf(llogfp, "bm->QuotaAlloc[%d][%d][%d][cummonthcatch_id] = %e\n", i, ns, sp, bm->QuotaAlloc[i][ns][sp][cummonthcatch_id]);
				this_catch += bm->QuotaAlloc[i][ns][sp][boatcatch_id];
			}
			bm->SUBFLEET_ECONprms[i][ns][CurrentCatch_id] = this_catch;
			//fprintf(llogfp, "this_catch = %.25e\n", this_catch);
			/* Give catch a starting values so can calculate a CPUE index for
			   initial effort allocation
			*/

		}
	}

	/* Spatial CPUE and DisPUE - correct units (form pounds) for our American collegues */
	if(flaglbs){
		for(i=0; i<bm->nbox; i++){
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(ns=0; ns<bm->K_num_subfleet; ns++){
					for(mth=0; mth<12; mth++){
						bm->SpatialCPUE[nf][ns][mth][i] /= 2.2;
						bm->SpatialDisPUE[nf][ns][mth][i] /= 2.2;
					}
				}
			}
		}
	}


	/* Deal with parameters specific to the Dan Holland economic model */
	if(!bm->MultiPlanEffort){

		/* Set quota_trading = 0 as that is what is assumed by Holland model */
		if(bm->quota_trading){
			warn("Resetting quota_trading = 0 as Holland economic model has no quota trading\n");
			bm->quota_trading = 0;
		}

		/* Warnings to do with assumptions behind Dan Holland model */
		warn("qscale not used in Holland economic effort allocation calculations, but may still be used in actual fishing code - so qs may not match exactly\n");
		warn("Regions for management identical over all species in model in Holland economic effort allocation model - location of regions set in biol.prm\n");
		warn("No change in vessel numbers through time in Holland economic effort allocation model\n");

		for(i=0; i<bm->nbox; i++){
			/* Area specific tow times (actually representing differential steam times as different distances from port */
			prop_tow_time[midwcCEP_id][0][i] = TowTimemidwcCEPi[i];
			prop_tow_time[jigCEP_id][0][i] = TowTimejigCEPi[i];
			prop_tow_time[midwcFP_id][0][i] = TowTimemidwcFPi[i];
			prop_tow_time[dredgeBFS_id][0][i] = TowTimedredgeBFSi[i];
			prop_tow_time[netFD_id][0][i] = TowTimenetFDi[i];
			prop_tow_time[netSH_id][0][i] = TowTimenetSHi[i];
			prop_tow_time[plineFVO_id][0][i] = TowTimeplineFVOi[i];
			prop_tow_time[pseineFVO_id][0][i] = TowTimepseineFVOi[i];
			prop_tow_time[pseineFP_id][0][i] = TowTimepseineFPi[i];
			prop_tow_time[trapBMS_id][0][i] = TowTimetrapBMSi[i];
			prop_tow_time[trapFD_id][0][i] = TowTimetrapFDi[i];
			prop_tow_time[dtrawlBMS_id][0][i] = TowTimedtrawlBMSi[i];
			prop_tow_time[dtrawlCEP_id][0][i] = TowTimedtrawlCEPi[i];
			prop_tow_time[dtrawlFD_id][0][i] = TowTimedtrawlFDi[i];
			prop_tow_time[dtrawlFDB_id][0][i] = TowTimedtrawlFDBi[i];
			prop_tow_time[dtrawlFDO_id][0][i] = TowTimedtrawlFDOi[i];
			prop_tow_time[midwcFD_id][0][i] = TowTimemidwcFDi[i];
			prop_tow_time[dseineFDB_id][0][i] = TowTimedseineFDBi[i];
			prop_tow_time[dlineFD_id][0][i] = TowTimedlineFDi[i];
			prop_tow_time[dlineFVS_id][0][i] = TowTimedlineFVSi[i];
			prop_tow_time[dlineSH_id][0][i] = TowTimedlineSHi[i];
			prop_tow_time[diveBG_id][0][i] = TowTimediveBGi[i];
			prop_tow_time[cullPIN_id][0][i] = TowTimecullPINi[i];
			prop_tow_time[recfish_id][0][i] = TowTimerecfishi[i];
			prop_tow_time[ptrawlPWN_id][0][i] = TowTimeptrawlPWNi[i];
			prop_tow_time[midwcPWN_id][0][i] = TowTimemidwcPWNi[i];
			prop_tow_time[dtrawlFBP_id][0][i] = TowTimedtrawlFBPi[i];
			prop_tow_time[midwcZL_id][0][i] = TowTimemidwcZLi[i];
			prop_tow_time[trapFDE_id][0][i] = TowTimetrapFDEi[i];
			prop_tow_time[dlineFDE_id][0][i] = TowTimedlineFDEi[i];
			prop_tow_time[netFDE_id][0][i] = TowTimenetFDEi[i];
			prop_tow_time[mowMA_id][0][i] = TowTimemowMAi[i];

			/* Load area specific prices */
			bm->ECONexprice[midwcCEP_id][0][FPLcat_id][i][hist_id] = ECONexpriceFPLi[i];
			bm->ECONexprice[midwcCEP_id][0][FPScat_id][i][hist_id] = ECONexpriceFPSi[i];
			bm->ECONexprice[midwcCEP_id][0][FPOcat_id][i][hist_id] = ECONexpriceFPOi[i];
			bm->ECONexprice[midwcCEP_id][0][FVDcat_id][i][hist_id] = ECONexpriceFVDi[i];
			bm->ECONexprice[midwcCEP_id][0][FVVcat_id][i][hist_id] = ECONexpriceFVVi[i];
			bm->ECONexprice[midwcCEP_id][0][FVScat_id][i][hist_id] = ECONexpriceFVSi[i];
			bm->ECONexprice[midwcCEP_id][0][FVBcat_id][i][hist_id] = ECONexpriceFVBi[i];
			bm->ECONexprice[midwcCEP_id][0][FVTcat_id][i][hist_id] = ECONexpriceFVTi[i];
			bm->ECONexprice[midwcCEP_id][0][FVOcat_id][i][hist_id] = ECONexpriceFVOi[i];
			bm->ECONexprice[midwcCEP_id][0][FBPcat_id][i][hist_id] = ECONexpriceFBPi[i];
			bm->ECONexprice[midwcCEP_id][0][FMMcat_id][i][hist_id] = ECONexpriceFMMi[i];
			bm->ECONexprice[midwcCEP_id][0][FMNcat_id][i][hist_id] = ECONexpriceFMNi[i];
			bm->ECONexprice[midwcCEP_id][0][FBPcat_id][i][hist_id] = ECONexpriceFBPi[i];
			bm->ECONexprice[midwcCEP_id][0][FDDcat_id][i][hist_id] = ECONexpriceFDDi[i];
			bm->ECONexprice[midwcCEP_id][0][FDEcat_id][i][hist_id] = ECONexpriceFDEi[i];
			bm->ECONexprice[midwcCEP_id][0][FDScat_id][i][hist_id] = ECONexpriceFDSi[i];
			bm->ECONexprice[midwcCEP_id][0][FDBcat_id][i][hist_id] = ECONexpriceFDBi[i];
			bm->ECONexprice[midwcCEP_id][0][FDCcat_id][i][hist_id] = ECONexpriceFDCi[i];
			bm->ECONexprice[midwcCEP_id][0][FDFcat_id][i][hist_id] = ECONexpriceFDFi[i];
			bm->ECONexprice[midwcCEP_id][0][FDMcat_id][i][hist_id] = ECONexpriceFDMi[i];
			bm->ECONexprice[midwcCEP_id][0][FDPcat_id][i][hist_id] = ECONexpriceFDPi[i];
			bm->ECONexprice[midwcCEP_id][0][FDOcat_id][i][hist_id] = ECONexpriceFDOi[i];
			bm->ECONexprice[midwcCEP_id][0][SHBcat_id][i][hist_id] = ECONexpriceSHBi[i];
			bm->ECONexprice[midwcCEP_id][0][SHDcat_id][i][hist_id] = ECONexpriceSHDi[i];
			bm->ECONexprice[midwcCEP_id][0][SHCcat_id][i][hist_id] = ECONexpriceSHCi[i];
			bm->ECONexprice[midwcCEP_id][0][SHRcat_id][i][hist_id] = ECONexpriceSHRi[i];
			bm->ECONexprice[midwcCEP_id][0][SSKcat_id][i][hist_id] = ECONexpriceSSKi[i];
			bm->ECONexprice[midwcCEP_id][0][SBcat_id][i][hist_id] = ECONexpriceSBi[i];
			bm->ECONexprice[midwcCEP_id][0][SPcat_id][i][hist_id] = ECONexpriceSPi[i];
			bm->ECONexprice[midwcCEP_id][0][REPcat_id][i][hist_id] = ECONexpriceREPi[i];
			bm->ECONexprice[midwcCEP_id][0][PINcat_id][i][hist_id] = ECONexpricePINi[i];
			bm->ECONexprice[midwcCEP_id][0][WDGcat_id][i][hist_id] = ECONexpriceWDGi[i];
			bm->ECONexprice[midwcCEP_id][0][WHScat_id][i][hist_id] = ECONexpriceWHSi[i];
			bm->ECONexprice[midwcCEP_id][0][WHBcat_id][i][hist_id] = ECONexpriceWHBi[i];
			bm->ECONexprice[midwcCEP_id][0][WHTcat_id][i][hist_id] = ECONexpriceWHTi[i];
			bm->ECONexprice[midwcCEP_id][0][CEPcat_id][i][hist_id] = ECONexpriceCEPi[i];
			bm->ECONexprice[midwcCEP_id][0][PWNcat_id][i][hist_id] = ECONexpricePWNi[i];
			bm->ECONexprice[midwcCEP_id][0][BFScat_id][i][hist_id] = ECONexpriceBFSi[i];
			bm->ECONexprice[midwcCEP_id][0][BFFcat_id][i][hist_id] = ECONexpriceBFFi[i];
			bm->ECONexprice[midwcCEP_id][0][BFDcat_id][i][hist_id] = ECONexpriceBFDi[i];
			bm->ECONexprice[midwcCEP_id][0][BGcat_id][i][hist_id] = ECONexpriceBGi[i];
			bm->ECONexprice[midwcCEP_id][0][BMLcat_id][i][hist_id] = ECONexpriceBMLi[i];
			bm->ECONexprice[midwcCEP_id][0][BMScat_id][i][hist_id] = ECONexpriceBMSi[i];
			bm->ECONexprice[midwcCEP_id][0][BMDcat_id][i][hist_id] = ECONexpriceBMDi[i];
			bm->ECONexprice[midwcCEP_id][0][ZLcat_id][i][hist_id] = ECONexpriceZLi[i];
			bm->ECONexprice[midwcCEP_id][0][BDcat_id][i][hist_id] = ECONexpriceBDi[i];
			bm->ECONexprice[midwcCEP_id][0][MAcat_id][i][hist_id] = ECONexpriceMAi[i];

			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(ns=0; ns<bm->K_num_subfleet; ns++){
					prop_tow_time[nf][ns][i] = prop_tow_time[nf][0][i];
					for(spp_id=0; spp_id<bm->K_num_fished_sp; spp_id++){
						bm->ECONexprice[nf][ns][spp_id][i][hist_id] = bm->ECONexprice[midwcCEP_id][0][spp_id][i][hist_id];
						bm->ECONexprice[nf][ns][spp_id][i][expect_id] = bm->ECONexprice[nf][ns][spp_id][i][hist_id];
					}
				}
			}
		}
	}

	/* Sanity check on whether effort is missing but still get catch */
	quitcheck = 0;
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		if(bm->FISHERYprms[nf][flageffortmodel_id] > rec_econ_model){
			for(ns=0; ns<bm->K_num_subfleet; ns++){
				for(mth=0; mth<maxmonth; mth++){
					this_effort = 0;
					for(i=0; i<bm->nbox; i++){
						this_effort += bm->SpatialBlackBook[nf][ns][mth][i][hist_id];
					}
					bm->BoxAlloc[nf][ns][mth][hist_id] = this_effort;
					for(i=0; i<bm->K_num_fished_sp; i++){
						if(!this_effort && 	bm->BlackBook[nf][ns][i][mth][hist_id]){
							fprintf(llogfp,"%s-%d in month %d effort: %e %s catch: %e this is a problem - catch without effort\n",
								bm->fisheryNAME[nf], ns, mth, this_effort, bm->spNAME[bm->SPid[i]], bm->BlackBook[nf][ns][i][mth][hist_id]);
							quitcheck = 1;
						}
					}
				}
			}
		}
	}
	if(quitcheck)
		quit("Catch and effort mismatch - see log.txt\n");

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->K_num_subfleet; ns++){
			/* Sanity check on effort levels (in days at sea vs number of boats per subfleet) */
			down_time = bm->SUBFLEET_ECONprms[nf][ns][down_time_id];
			max_month_effort = bm->month_scalar * (1 - down_time) * bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
			for(mth=0; mth<maxmonth; mth++){
				this_effort = 0;
				for(i=0; i<bm->nbox; i++){
					this_effort += bm->SpatialBlackBook[nf][ns][mth][i][hist_id] * (7.0 / 30.0);
				}
				if(this_effort > max_month_effort){
					for(i=0; i<bm->nbox; i++){
						/* Rescale to maximum humanly possible */
						bm->SpatialBlackBook[nf][ns][mth][i][hist_id] *= (max_month_effort / (this_effort + small_num));
					}
				}
			}

			/* Initialise effort records */
			this_effort = 0;
			mth = 0;
			for(i=0; i<bm->nbox; i++){
				this_effort += bm->SpatialBlackBook[nf][ns][0][i][hist_id] * (7.0 / 30.0);
			}
			/* Give catch a starting values to effort so can calculate a CPUE index for
			   initial effort allocation - using average per week in first month of
			   historical data.
			*/
			bm->SUBFLEET_ECONprms[nf][ns][CurrentEffort_id] = this_effort;
		}
	}

	/* Now split off total Effort vs relative spatial distribution */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->K_num_subfleet; ns++){
			for(mth=0; mth<maxmonth; mth++){
				/* Get total historical monthly effort */
				for(i=0; i<bm->nbox; i++){
					bm->EffortSchedule[nf][ns][mth][hist_id] += bm->SpatialBlackBook[nf][ns][mth][i][hist_id];
				}
				/* Now normalise historical spatial effort to make it relative */
				for(i=0; i<bm->nbox; i++){
					bm->SpatialBlackBook[nf][ns][mth][i][hist_id] /= (bm->EffortSchedule[nf][ns][mth][hist_id] + small_num);
					bm->SpatialBlackBook[nf][ns][mth][i][updated_id] = bm->SpatialBlackBook[nf][ns][mth][i][hist_id];
				}
			}
		}
	}

	/* Get final number of boats per fishery */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->FISHERYprms[nf][nvessel_id] = 0;
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			/* Total up the boats */
			bm->FISHERYprms[nf][nvessel_id] += bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
		}
	}

	/* Initialise subfleet marginal rent and profit */
	InitialiseSubfleets(bm, llogfp);

	/* Free memory for those parameter arrays no longer needed (as allocated
	to species/time/cohort specific entries of larger arrays */
	printf("Free unneeded memory\n");
	FreeEconParamArrays(bm);

	if(bm->flagecon_on){
		FisheryTimeSeries *this_ts;

		/* Read economic time series */
		readEconTimeSeries(bm->forceIfname, "Econ", bm->t_units, &bm->tsGDP);

		/* This test just so can have the FisheryTimeSeries definition here
		   (to get this far flagecon_on must be > 0 anyway */
		this_ts = &bm->tsGDP[key_id];

		/* Assign economic property ids (currently only GDP and fuel costs) */
		bm->GDP_id = -1;
		bm->FuelCost_id = -1;
		for(b=0; b<this_ts->ts.nv; b++){
			if(strcmp("GDP",this_ts->ts.varname[b]) == 0){
				bm->GDP_id = b;
			} else if(strcmp("FuelCost",this_ts->ts.varname[b]) == 0){
				bm->FuelCost_id = b;
			}
		}
		if(bm->GDP_id < 0)
			quit("Did not find time series of GDP in %s - check the ts files and retry\n",bm->tsGDP[key_id].ts.df->name);
		if(bm->FuelCost_id < 0)
			quit("Did not find time series of FuelCost in %s - check the ts files and retry\n",bm->tsGDP[key_id].ts.df->name);
	}

	/* Set port activity levels */
	for(porti=0; porti<bm->K_num_ports; porti++){
		portweight[porti] = 0;
	}

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			/* If no boats in the subfleet currently skip ahead */
			if(!bm->SUBFLEET_ECONprms[nf][ns][nboat_id]){
				continue;
			}

			home_port = (int)(bm->SUBFLEET_ECONprms[nf][ns][home_port_id]);
			if(home_port < bm->K_num_ports){
				portweight[home_port] += bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
			}
		}

		fprintf(llogfp,"BycatchDiscount rate for %s-%d = %e\n", bm->fisheryNAME[nf], ns, bm->SUBFLEET_ECONprms[nf][ns][bycatchDiscount_id]);

	}

	for(porti=0; porti<bm->K_num_ports; porti++){
		if(!portweight[porti])
			portweight[porti] = 1.0;
		bm->Port_info[porti][new_act_id] = portweight[porti];
	}

	if(bm->hist_only){
		warn("Using historical forcing of economic effort only with timeout %e\n", bm->hist_only_timeout);
		fprintf(llogfp,"Using historical forcing of economic effort only with timeout %e\n", bm->hist_only_timeout);
	}

	/* Rescale and printout starting quotas in effect */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		spp_id = bm->SPid[sp];
		tot_quota_owned = 0;
		tot_TAC = 0;
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			in_quota = bm->inQuota[nf][sp];
			if(in_quota && (bm->FISHERYprms[nf][flagrecfish_id] < 1)){
				/* Don't count recfishing in this as only want commercial quota */
				tot_TAC += bm->TACamt[sp][nf][now_id];

				fprintf(llogfp, "%s %s TAC: %e (totTAC: %e)\n", bm->spNAME[sp], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], tot_TAC);

				for(i=0; i<bm->FISHERYprms[nf][nsubfleets_id]; i++){
					tot_quota_owned += bm->QuotaAlloc[nf][i][sp][owned_id];

					fprintf(llogfp,"%s by %s-%d owned: %e\n", bm->spNAME[sp], bm->fisheryNAME[nf], i, bm->QuotaAlloc[nf][i][sp][owned_id]);
				}
			}
		}
		//fprintf(llogfp,"%s TAC: %e with %e owned by starting vessels\n", bm->spNAME[spp_id], mg_2_kg, tot_quota_owned);
		bm->SP_prms[spp_id][TACorig_id] = tot_TAC;
	}

	for(sp=bm->K_num_fished_sp; sp<bm->K_num_impacted_sp; sp++){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			if(bm->FISHERYprms[nf][flageffortmodel_id] > rec_econ_model){
				bm->TACamt[sp][nf][now_id] = 1000000000.0;
				bm->inQuota[nf][sp] = 0;
				for(i=0; i<bm->FISHERYprms[nf][nsubfleets_id]; i++){
					bm->QuotaAlloc[nf][i][sp][owned_id] = 1000000000.0;
				}
			}
		}
	}

	/* To keep harvest and economic libaries in synch, find new max price off prices
	   read in from the economics parameter file
	 */
	if(bm->UpdateMaxSalePrice){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			bm->FISHERYprms[nf][maxsaleprice_id] = 0;
		}
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			spp_id = bm->SPid[sp];
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				if(bm->SP_FISHERYprms[spp_id][nf][saleprice_id] > bm->FISHERYprms[nf][maxsaleprice_id]){
					bm->FISHERYprms[nf][maxsaleprice_id] = bm->SP_FISHERYprms[spp_id][nf][saleprice_id];
				}
			}
		}
	}

	bm->reset_month_val = 0;
	bm->renewTrade = 0;
	bm->TaxDone = 0;

	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		fprintf(llogfp, "%s spconcern: %e\n", bm->spNAME[sp], bm->SP_prms[sp][spconcern_id]);
	}
	free(EconomicParamStructArray);


	/* Initialise the tac reset values */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		bm->SP_prms[sp][tac_resetnow_id] = 1;
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Economic Index names set
 *	This sets up names of economics performance indices
 *
 *****************************************************************************/
void setEconIndxNameID(MSEBoxModel *bm)
{
	/* Overall performance measures */
	sprintf(bm->econindxNAME[fleetnum_id], "%s", "FleetSize");
	sprintf(bm->econindxNAME[fleet_switch_id], "%s", "GearSwitching");
	sprintf(bm->econindxNAME[avgboatsze_id], "%s", "AvgBoatSize");
	sprintf(bm->econindxNAME[overallrent_id], "%s", "TotalRent");
	sprintf(bm->econindxNAME[GrossVal_id], "%s", "GrossValue");
	sprintf(bm->econindxNAME[GrossTax_id], "%s", "GrossTax");
	sprintf(bm->econindxNAME[GrossDV_id], "%s", "GrossDV");
	sprintf(bm->econindxNAME[SubfleetCash_id], "%s", "CashPerSubfleet");
	sprintf(bm->econindxNAME[LeaseVal_id], "%s", "LeaseValue");
	sprintf(bm->econindxNAME[InvestReturn_id], "%s", "InvestReturn");
	sprintf(bm->econindxNAME[RevPerT_id], "%s", "RevenuePerTonne");
	sprintf(bm->econindxNAME[TradeExtent_id], "%s", "TradeExtent");
	sprintf(bm->econindxNAME[RevPerEffort_id], "%s", "RevenuePerEffort");

	/* Subfleet parameters and performance measures */
	sprintf(bm->SUBFLEETeconindxNAME[crew_size_id], "%s", "CrewSize");
	sprintf(bm->SUBFLEETeconindxNAME[capital_cost_id], "%s", "CapCost");
	sprintf(bm->SUBFLEETeconindxNAME[max_trip_length_id], "%s", "TripLength (days)");
	sprintf(bm->SUBFLEETeconindxNAME[var_cost_id], "%s", "VarCost");
	sprintf(bm->SUBFLEETeconindxNAME[boat_size_id], "%s", "BoatSize");
	sprintf(bm->SUBFLEETeconindxNAME[home_port_id], "%s", "HomePort");
	sprintf(bm->SUBFLEETeconindxNAME[nboat_id], "%s", "FleetSize");
	sprintf(bm->SUBFLEETeconindxNAME[flag_econind_id], "%s", "EconInd");
	sprintf(bm->SUBFLEETeconindxNAME[cpue_ind_id], "%s", "CPUEInd");
	sprintf(bm->SUBFLEETeconindxNAME[yield_ind_id], "%s", "YieldInd");
	sprintf(bm->SUBFLEETeconindxNAME[size_ind_id], "%s", "SizeInd");
	sprintf(bm->SUBFLEETeconindxNAME[comp_ind_id], "%s", "CompInd");
	sprintf(bm->SUBFLEETeconindxNAME[zone_ind_id], "%s", "ZoneInd");
	sprintf(bm->SUBFLEETeconindxNAME[gear_ind_id], "%s", "GearInd");
	sprintf(bm->SUBFLEETeconindxNAME[mgmt_cost_ind_id], "%s", "MgmtCost");
	sprintf(bm->SUBFLEETeconindxNAME[res_cost_ind_id], "%s", "ResCost");
	sprintf(bm->SUBFLEETeconindxNAME[discards_ind_id], "%s", "DiscrdInd");
	sprintf(bm->SUBFLEETeconindxNAME[gvp_ind_id], "%s", "GVPInd");
	sprintf(bm->SUBFLEETeconindxNAME[tax_ind_id], "%s", "TaxInd");
	sprintf(bm->SUBFLEETeconindxNAME[dv_ind_id], "%s", "DVInd");
	sprintf(bm->SUBFLEETeconindxNAME[AnnualExpectPI_id], "%s", "AnnualExpectedProfitInd");
	sprintf(bm->SUBFLEETeconindxNAME[rev_land_ind_id], "%s", "RevLandInd");
	sprintf(bm->SUBFLEETeconindxNAME[rev_effort_ind_id], "%s", "RevEffortInd");
	sprintf(bm->SUBFLEETeconindxNAME[revenue_ind_id], "%s", "RevenueInd");
	sprintf(bm->SUBFLEETeconindxNAME[minrev_ind_id], "%s", "MinRevInd");
	sprintf(bm->SUBFLEETeconindxNAME[cost_ind_id], "%s", "CostInd");
	sprintf(bm->SUBFLEETeconindxNAME[boat_cash_ind_id], "%s", "BoatCashInd");
	sprintf(bm->SUBFLEETeconindxNAME[invest_return_ind_id], "%s", "InvestReturn");
	sprintf(bm->SUBFLEETeconindxNAME[cap_util_ind_id], "%s", "CapUtil");
	sprintf(bm->SUBFLEETeconindxNAME[leased_Q_val_ind_id], "%s", "QuotaLeaseVal");
	sprintf(bm->SUBFLEETeconindxNAME[maxleased_Q_val_ind_id], "%s", "MaxQuotaLeaseVal");
	sprintf(bm->SUBFLEETeconindxNAME[sale_Q_val_ind_id], "%s", "QuotaSaleVal");
	sprintf(bm->SUBFLEETeconindxNAME[Q_trade_ind_id], "%s", "QuotaTradeInd");
	sprintf(bm->SUBFLEETeconindxNAME[cost_ton_ind_id], "%s", "CostPTon");
	sprintf(bm->SUBFLEETeconindxNAME[flag_indtype_id], "%s", "FlagIndType");
	sprintf(bm->SUBFLEETeconindxNAME[Expectedeffort_id], "%s", "ExpectEffort");
	sprintf(bm->SUBFLEETeconindxNAME[marg_rent_id], "%s", "MargRent");
	sprintf(bm->SUBFLEETeconindxNAME[totPlanEffort_id], "%s", "PlanEffort");
	sprintf(bm->SUBFLEETeconindxNAME[totPlanCatch_id], "%s", "PlanCatch");
	sprintf(bm->SUBFLEETeconindxNAME[AnnualCatch_id], "%s", "AnnCatch");
	sprintf(bm->SUBFLEETeconindxNAME[CurrentCatch_id], "%s", "CurrCatch");
	sprintf(bm->SUBFLEETeconindxNAME[ShotLength_id], "%s", "ShotLength");
	sprintf(bm->SUBFLEETeconindxNAME[effortDiscount_id], "%s", "effortDiscount");
	sprintf(bm->SUBFLEETeconindxNAME[bycatchDiscount_id], "%s", "bycatchDiscount");
	sprintf(bm->SUBFLEETeconindxNAME[CurrentEffort_id], "%s", "CurrEffort");
	sprintf(bm->SUBFLEETeconindxNAME[AnnualEffort_id], "%s", "AnnEffort");
	sprintf(bm->SUBFLEETeconindxNAME[AnnualUtility_id], "%s", "AnnUtil");
	sprintf(bm->SUBFLEETeconindxNAME[ExpectCPUE_id], "%s", "ExpectCPUE");
	sprintf(bm->SUBFLEETeconindxNAME[totcatch_saleprice_id], "%s", "totSalePrice");
	sprintf(bm->SUBFLEETeconindxNAME[totQuota_id], "%s", "totQuota");
	sprintf(bm->SUBFLEETeconindxNAME[ExpectedCatch_id], "%s", "ExpectCatch");
	sprintf(bm->SUBFLEETeconindxNAME[OpUtility_id], "%s", "OpUtil");
	sprintf(bm->SUBFLEETeconindxNAME[crewshare_id], "%s", "CrewShare");
	sprintf(bm->SUBFLEETeconindxNAME[OldQuota_id], "%s", "OldQuota");
	sprintf(bm->SUBFLEETeconindxNAME[flexweight_id], "%s", "FlexWgt");
	sprintf(bm->SUBFLEETeconindxNAME[resale_id], "%s", "ResaleVal");
	sprintf(bm->SUBFLEETeconindxNAME[switch_cost_id], "%s", "SwitchCost");
	sprintf(bm->SUBFLEETeconindxNAME[fuel_cost_id], "%s", "FuelCost");
	sprintf(bm->SUBFLEETeconindxNAME[gear_cost_id], "%s", "GearCost");
	sprintf(bm->SUBFLEETeconindxNAME[unload_cost_id], "%s", "UnloadCost");
	sprintf(bm->SUBFLEETeconindxNAME[fixed_cost_id], "%s", "FixedCost");
	sprintf(bm->SUBFLEETeconindxNAME[buyout_id], "%s", "BuyoutVal");
	sprintf(bm->SUBFLEETeconindxNAME[newboat_id], "%s", "NewBoats");
	sprintf(bm->SUBFLEETeconindxNAME[switchboat_id], "%s", "Switching");
	sprintf(bm->SUBFLEETeconindxNAME[newboat_cost_id], "%s", "NewBoatCost");
	sprintf(bm->SUBFLEETeconindxNAME[lostboat_id], "%s", "LostBoats");
	sprintf(bm->SUBFLEETeconindxNAME[down_time_id], "%s", "minDownTime");
	sprintf(bm->SUBFLEETeconindxNAME[tot_cash_id], "%s", "YearlyIncome");
	sprintf(bm->SUBFLEETeconindxNAME[tied_up_id], "%s", "NumTiedUp");
	sprintf(bm->SUBFLEETeconindxNAME[mth_tiedup_id], "%s", "MonthsTiedUp");

	return;
}

/**************************************************************************//**
 *
 *	\brief Port Index names set
 *
 *	This sets up names of port performance indices
 *****************************************************************************/
void setPortIndxNameID(MSEBoxModel *bm)
{
	sprintf(bm->portindxNAME[portwgt_id], "%s", "PortActivity");
	sprintf(bm->portindxNAME[portpop_id], "%s", "PortEffectivePop");

	return;
}

/**************************************************************************//**
 *
 *	\brief Subfleet initialisation
 *
 *	Initialise marginal profit and rent per month for subfleets
 *****************************************************************************/
void InitialiseSubfleets(MSEBoxModel *bm, FILE *llogfp)
{
	int nf = 0, ns = 0, sp = 0, month = 0, spp_id = 0;
	double rent_scale = 0, tot_cash = 0;

	for(month=0; month<12; month++){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			if(bm->FISHERYprms[nf][flageffortmodel_id] > rec_econ_model){
				for(ns=0; ns<bm->K_num_subfleet; ns++){
					tot_cash = 0;
					for(sp=0; sp<bm->K_num_fished_sp; sp++){
						/* If can't catch the group skip ahead */
						spp_id = bm->SPid[sp];
						if(!bm->SP_FISHERYprms[spp_id][nf][q_id])
							continue;

						/* Put in average historical value (summed over all months) as
						  starting value of previous catch - for calculating quota prices etc */
						bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id] += bm->BlackBook[nf][ns][sp][month][hist_id];

						/* Initial marginal profit - boatcatch is from first historic catches
						(read in from param file) averaged over the year. Soon updated by actual
						catches or end of historical catches so little impact on projection
						dynamics. FIX - is this true or need to read in season catch for all? */
						bm->MargProfit[nf][ns][sp][month] = bm->SP_FISHERYprms[spp_id][nf][saleprice_id]
							- bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id] / (bm->QuotaAlloc[nf][ns][sp][boatcatch_id] + small_num);
						tot_cash += bm->MargProfit[nf][ns][sp][month] * bm->BlackBook[nf][ns][sp][month][hist_id];
					}
					bm->SUBFLEET_ECONprms[nf][ns][tot_cash_id] = tot_cash;
				}
			}
		}
	}

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		if(bm->FISHERYprms[nf][flageffortmodel_id] > rec_econ_model){
			for(ns=0; ns<bm->K_num_subfleet; ns++){
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					/* If can't catch the group skip ahead */
					spp_id = bm->SPid[sp];
					if(!bm->SP_FISHERYprms[spp_id][nf][q_id])
						continue;
					/* Initial marginal rent */
					for(month=0; month<12; month++){
						bm->QuotaAlloc[nf][ns][sp][spmarg_rent_id] += bm->MargProfit[nf][ns][sp][month] / (bm->FISHERYprms[nf][nvessel_id] + small_num);
					}
					/* If single vessel fleet then rescale so some rent left from profit */
					rent_scale = 1.0;
					if(bm->FISHERYprms[nf][nvessel_id] == 1.0)
						rent_scale = 0.9;

					for(month=0; month<12; month++){
						bm->MargRent[nf][ns][sp][month] = bm->MargProfit[nf][ns][sp][month] - rent_scale * bm->MargProfit[nf][ns][sp][month] / (bm->FISHERYprms[nf][nvessel_id] + small_num);

						//fprintf(llogfp,"Time: %e, %s (%d) %s, mth: %d, MargProfit: %e, rent_scale: %e, nvessel: %e\n",
						//	bm->dayt, bm->fisheryNAME[nf], ns, bm->spNAME[sp], month, bm->MargProfit[nf][ns][sp][month], rent_scale, bm->FISHERYprms[nf][nvessel_id]);

					}
				}
			}
		}
	}

	return;
}

/**************************************************************************//**
 *	\brief  Initialise parameter arrays
 *
 *****************************************************************************/
void InitialiseEconArrays(MSEBoxModel *bm)
{
	int nf = 0, ns = 0, i = 0, j = 0, sp = 0, b = 0;
	int maxmonth = 12;
	int totpi = bm->K_num_subfleet * bm->K_num_fisheries * maxmonth;

	if(verbose)
		printf("Initialising economic arrays\n");

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->K_num_subfleet; ns++){
			net_return[nf][ns][immed_id] = 0;
			net_return[nf][ns][fut_id] = 0;
			for(i=0; i<bm->K_num_fisheries; i++){
				for(j=0; j<bm->K_num_subfleet; j++){
					friendship_netwk[nf][i][ns][j] = 1.0;
				}
			}
			for(i=0; i<K_sub_fleet_params; i++){
				bm->SUBFLEET_ECONprms[nf][ns][i] = 0;
			}
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				bm->SUBFISHERYtarget[nf][ns][sp] = 0;
				for(i=0; i<maxmonth; i++){
					bm->MargRent[nf][ns][sp][i] = 0;
					bm->MargProfit[nf][ns][sp][i] = 0;
					bm->MonthAlloc[nf][ns][sp][i] = 0;
					for(j=0; j<4; j++){
						bm->BlackBook[nf][ns][sp][i][j] = 0;
					}
				}
				for(i=0; i<K_num_sp_econ_prms; i++){
					bm->QuotaAlloc[nf][ns][sp][i] = 0;
				}
				for(i=0; i<bm->nbox; i++){
					prop_tow_time[nf][ns][i] = 1.0;
					for(j=0; j<3; j++){
						bm->ECONexprice[nf][ns][sp][i][j] = 0;
					}
				}
				for(i=0; i<bm->K_num_reg; i++){
					RegCatch[nf][ns][i][sp] = 0;
				}
			}
			for(i=0; i<maxmonth; i++){
				for(j=0; j<3; j++){
					bm->BoxAlloc[nf][ns][i][j] = 0;
					bm->EffortSchedule[nf][ns][i][j] = 0;
				}
				bm->EffortSchedule[nf][ns][i][3] = 0;
				for(b=0; b<bm->nbox; b++){
					for(j=0; j<K_num_BBook_prms; j++){
						bm->SpatialBlackBook[nf][ns][i][b][j] = 0;
					}
					bm->SpatialCPUE[nf][ns][i][b] = 0;
				}
				bm->EffortTrades[nf][i][source_id] = 0;
				bm->EffortTrades[nf][i][sink_id] = 0;
			}
			boats_free[nf][ns] = 0;
			tot_marg_rent[nf][ns] = 0;
		}
		best_subfleet[nf] = -1;
	}

	for(i=0; i<totpi; i++){
		ax[i] = 0;
		bx[i] = 0;
		cx[i] = 0;
		dx[i] = 0;
		ex[i] = 0;
	}

	for(sp=0; sp>bm->K_num_fished_sp; sp++){
		maxTargetCatch[sp] = 0;
		tempTarget[sp] = 0;
		all_pi[sp] = 0;
		orig_pi[sp] = 0;
		raw_pi[sp] = 0;
		any2spare[sp] = 0;
		max_demand[sp] = 0;
		tradeable_quota[sp] = 0;
		for(b=0; b<maxmonth; b++){
			bm->Trades[b][sp] = 0;
		}
		for(i=0; i<bm->K_num_reg; i++){
			totland[sp][i] = 0;
			tot_cumcatch[sp][i] = 0;
			quota_left[sp][i] = 0;
		}
	}

	for(i=0; i<bm->K_num_ports; i++){
		portweight[i] = 0;
	}

	for(i=0; i<K_econ_indicators; i++){
		for(ns=0; ns<K_ecolharvest_indicators; ns++){
			for(sp=0; sp<K_num_entry_indabc; sp++){
				bm->ECON_INDprms[i][ns][sp] = 0;
			}
		}
	}

	for(i=0; i<maxmonth; i++){
		new_effort[i] = 0;
		old_effort[i] = 0;
		redo_effort[i] = 0;
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Free memory for those parameter arrays no longer needed (as allocated
 *	to species/time/cohort specific entries of larger arrays in the main setup code)
 *
 *****************************************************************************/
void FreeEconParamArrays(MSEBoxModel *bm)
{
	d_free1d(FixedMinTaxi);

	/* Free Dan Holland model parameters */
	if(!bm->MultiPlanEffort){
		d_free1d(midwcCEP_betarevi);
		d_free1d(jigCEP_betarevi);
		d_free1d(midwcFP_betarevi);
		d_free1d(dredgeBFS_betarevi);
		d_free1d(netFD_betarevi);
		d_free1d(netSH_betarevi);
		d_free1d(plineFVO_betarevi);
		d_free1d(pseineFVO_betarevi);
		d_free1d(pseineFP_betarevi);
		d_free1d(trapBMS_betarevi);
		d_free1d(trapFD_betarevi);
		d_free1d(dtrawlBMS_betarevi);
		d_free1d(dtrawlCEP_betarevi);
		d_free1d(dtrawlFD_betarevi);
		d_free1d(dtrawlFDB_betarevi);
		d_free1d(dtrawlFDO_betarevi);
		d_free1d(midwcFD_betarevi);
		d_free1d(dseineFDB_betarevi);
		d_free1d(dlineFD_betarevi);
		d_free1d(dlineFVS_betarevi);
		d_free1d(dlineSH_betarevi);
		d_free1d(diveBG_betarevi);
		d_free1d(pseineFVS_betarevi);
		d_free1d(cullPIN_betarevi);
		d_free1d(recfish_betarevi);
		d_free1d(ptrawlPWN_betarevi);
		d_free1d(dtrawlFBP_betarevi);
		d_free1d(midwcZL_betarevi);
		d_free1d(trapFDE_betarevi);
		d_free1d(dlineFDE_betarevi);
		d_free1d(netFDE_betarevi);
		d_free1d(midwcPWN_betarevi);
		d_free1d(mowMA_betarevi);

		d_free1d(midwcCEP_minprobi);
		d_free1d(jigCEP_minprobi);
		d_free1d(midwcFP_minprobi);
		d_free1d(dredgeBFS_minprobi);
		d_free1d(netFD_minprobi);
		d_free1d(netSH_minprobi);
		d_free1d(plineFVO_minprobi);
		d_free1d(pseineFVO_minprobi);
		d_free1d(pseineFP_minprobi);
		d_free1d(trapBMS_minprobi);
		d_free1d(trapFD_minprobi);
		d_free1d(dtrawlBMS_minprobi);
		d_free1d(dtrawlCEP_minprobi);
		d_free1d(dtrawlFD_minprobi);
		d_free1d(dtrawlFDB_minprobi);
		d_free1d(dtrawlFDO_minprobi);
		d_free1d(midwcFD_minprobi);
		d_free1d(dseineFDB_minprobi);
		d_free1d(dlineFD_minprobi);
		d_free1d(dlineFVS_minprobi);
		d_free1d(dlineSH_minprobi);
		d_free1d(diveBG_minprobi);
		d_free1d(pseineFVS_minprobi);
		d_free1d(cullPIN_minprobi);
		d_free1d(recfish_minprobi);
		d_free1d(ptrawlPWN_minprobi);
		d_free1d(dtrawlFBP_minprobi);
		d_free1d(midwcZL_minprobi);
		d_free1d(trapFDE_minprobi);
		d_free1d(dlineFDE_minprobi);
		d_free1d(netFDE_minprobi);
		d_free1d(midwcPWN_minprobi);
		d_free1d(mowMA_minprobi);

		d_free1d(TowTimemidwcCEPi);
		d_free1d(TowTimejigCEPi);
		d_free1d(TowTimemidwcFPi);
		d_free1d(TowTimedredgeBFSi);
		d_free1d(TowTimenetFDi);
		d_free1d(TowTimenetSHi);
		d_free1d(TowTimeplineFVOi);
		d_free1d(TowTimepseineFVOi);
		d_free1d(TowTimepseineFPi);
		d_free1d(TowTimetrapBMSi);
		d_free1d(TowTimetrapFDi);
		d_free1d(TowTimedtrawlBMSi);
		d_free1d(TowTimedtrawlCEPi);
		d_free1d(TowTimedtrawlFDi);
		d_free1d(TowTimedtrawlFDBi);
		d_free1d(TowTimedtrawlFDOi);
		d_free1d(TowTimemidwcFDi);
		d_free1d(TowTimedseineFDBi);
		d_free1d(TowTimedlineFDi);
		d_free1d(TowTimedlineFVSi);
		d_free1d(TowTimedlineSHi);
		d_free1d(TowTimediveBGi);
		d_free1d(TowTimepseineFVSi);
		d_free1d(TowTimecullPINi);
		d_free1d(TowTimerecfishi);
		d_free1d(TowTimeptrawlPWNi);
		d_free1d(TowTimedtrawlFBPi);
		d_free1d(TowTimemidwcZLi);
		d_free1d(TowTimetrapFDEi);
		d_free1d(TowTimedlineFDEi);
		d_free1d(TowTimenetFDEi);
		d_free1d(TowTimemidwcPWNi);
		d_free1d(TowTimemowMAi);

		d_free1d(ECONexpriceFPSi);
		d_free1d(ECONexpriceFPLi);
		d_free1d(ECONexpriceFPOi);
		d_free1d(ECONexpriceFVSi);
		d_free1d(ECONexpriceFVDi);
		d_free1d(ECONexpriceFVVi);
		d_free1d(ECONexpriceFVTi);
		d_free1d(ECONexpriceFMMi);
		d_free1d(ECONexpriceFMNi);
		d_free1d(ECONexpriceFDSi);
		d_free1d(ECONexpriceFDDi);
		d_free1d(ECONexpriceFDBi);
		d_free1d(ECONexpriceSHBi);
		d_free1d(ECONexpriceFDCi);
		d_free1d(ECONexpriceFDOi);
		d_free1d(ECONexpriceFDPi);
		d_free1d(ECONexpriceFDMi);
		d_free1d(ECONexpriceFVOi);
		d_free1d(ECONexpriceSHDi);
		d_free1d(ECONexpriceSHCi);
		d_free1d(ECONexpriceSHPi);
		d_free1d(ECONexpriceSBi);
		d_free1d(ECONexpricePINi);
		d_free1d(ECONexpriceWHBi);
		d_free1d(ECONexpriceWHTi);
		d_free1d(ECONexpriceWHSi);
		d_free1d(ECONexpriceBFSi);
		d_free1d(ECONexpriceBFDi);
		d_free1d(ECONexpriceBGi);
		d_free1d(ECONexpriceBMSi);
		d_free1d(ECONexpriceBMDi);
		d_free1d(ECONexpriceBDi);
		d_free1d(ECONexpriceMAi);
		d_free1d(ECONexpriceZLi);
		d_free1d(ECONexpricePWNi);
		d_free1d(ECONexpriceBMLi);
		d_free1d(ECONexpriceBFFi);
		d_free1d(ECONexpriceFVBi);
		d_free1d(ECONexpriceFDEi);
		d_free1d(ECONexpriceFDFi);
		d_free1d(ECONexpriceFBPi);
		d_free1d(ECONexpriceSPi);
		d_free1d(ECONexpriceSHRi);
		d_free1d(ECONexpriceSSKi);
		d_free1d(ECONexpriceWDGi);
		d_free1d(ECONexpriceREPi);
	}

	return;
}

/* Parameter reading **********************************************************************/

/**************************************************************************//**
 *
 *	\brief This routine reads parameters value of social and economic models and
 *   modelling process according to its name, by searching from the begining of the file.
 *
 *  @param infile:  handle of input file,
 *	@param valueName: parameter name.
 *  @return returned value of the parameter, or 0.0 if it's not found.
 *
 *****************************************************************************/
double  readEconValue(int localecotest, FILE *infile, int entry_type, char *valueName)
{
    double	value = 0, base = 0, diff = 0;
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

			if ((value < 0.0) && (entry_type > no_checking) )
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
    quit("Error: Cannot find economics parameter %s.\n", valueName);
    return 0.0;
}

void readFisheryParam(MSEBoxModel *bm, FILE *fp, char *tag, int paramID, int check_type)
{
	int i;
	char str[50];


	for(i = 0; i < bm->K_num_fisheries; i++)
	{
		//"midwcCEP_nsubfleets"
		sprintf(str, "%s%s", getFisheryName(bm, i), tag);
		bm->FISHERYprms[i][paramID] = readEconValue(bm->ecotest, fp, check_type, str);
	}
}

/**************************************************************************//**
 *	/brief This routine reads all parameters of the economics models
 *
 *  @param  filename: pointer to constant filename
 *
 *****************************************************************************/
int readModelEconParameter(MSEBoxModel *bm, char *filename, FILE *llogfp)
{
	FILE	*infile;
	int  nsubfleet = bm->K_num_subfleet;
	int  ncells = bm->nbox;
	int  nsp = bm->K_num_fished_sp;
	int  counter;
	char friendship_network_file[5000];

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
	printf("*****");
	fflush(stdout);

	/* General economic fleet dynamics flags */
	bm->immed_cost_only = (int) readEconValue(bm->ecotest, infile, binary_check, "immed_cost_only");
	bm->UseConstPrice = (int) readEconValue(bm->ecotest, infile, binary_check, "UseConstPrice");
	bm->UseEconQuotaDefine = (int) readEconValue(bm->ecotest, infile, binary_check, "UseEconQuotaDefine");
	bm->UseMinValue = (int) readEconValue(bm->ecotest, infile, binary_check, "UseMinValue");
	bm->MultiPlanEffort = (int) readEconValue(bm->ecotest, infile, binary_check, "MultiPlanEffort");
	bm->EconLimDemand = (int) readEconValue(bm->ecotest, infile, binary_check, "EconLimDemand");
	bm->OrigEconCalc = (int) readEconValue(bm->ecotest, infile, binary_check, "OrigEconCalc");
	bm->econweekly = (int) readEconValue(bm->ecotest, infile, binary_check, "econweekly");
	bm->quota_trading = (int) readEconValue(bm->ecotest, infile, binary_check, "quota_trading");

	bm->fish_withoutQ = (int) readEconValue(bm->ecotest, infile, integer_check, "fish_withoutQ");
	bm->stochastic_effort = (int) readEconValue(bm->ecotest, infile, integer_check, "stochastic_effort");
	bm->flagallmonths = (int) readEconValue(bm->ecotest, infile, integer_check, "flagallmonths");
	bm->flagslowsell = (int) readEconValue(bm->ecotest, infile, integer_check, "flagslowsell");
	bm->flagnewboat = (int) readEconValue(bm->ecotest, infile, integer_check, "flagnewboat");
	bm->flagsupp_allowed = (int) readEconValue(bm->ecotest, infile, integer_check, "flagsupp_allowed");
	bm->sp_by_sp = (int) readEconValue(bm->ecotest, infile, integer_check, "sp_by_sp");
	bm->flagLease = (int) readEconValue(bm->ecotest, infile, integer_check, "flagLease");
	bm->yr_horizon = (int) readEconValue(bm->ecotest, infile, integer_check, "yr_horizon");
	bm->interest_rate = readEconValue(bm->ecotest, infile, no_checking, "interest_rate");

	bm->hist_only = (int) readEconValue(bm->ecotest, infile, integer_check, "hist_only");
	bm->hist_only_timeout = readEconValue(bm->ecotest, infile, integer_check, "hist_only_timeout");

	bm->month_scalar = readEconValue(bm->ecotest, infile, integer_check, "month_scalar");
	bm->DVstart = readEconValue(bm->ecotest, infile, integer_check, "DVstart");
	bm->TaxStart = readEconValue(bm->ecotest, infile, integer_check, "TaxStart");

	bm->UseVPUE = (int) readEconValue(bm->ecotest, infile, integer_check, "UseVPUE");

	//bm->TradeEffort = (int) ( readEconValue ( bm->ecotest, infile, binary_check, "TradeEffort" ) );

	bm->prop_leave = readEconValue(bm->ecotest, infile, proportion_check, "prop_leave");
	bm->prop_switch = readEconValue(bm->ecotest, infile, proportion_check, "prop_switch");
	bm->prop_supp = readEconValue(bm->ecotest, infile, proportion_check, "prop_supp");
	bm->prop_boatbound = readEconValue(bm->ecotest, infile, proportion_check, "prop_boatbound");

	/* Bycatch incentive flags */
	bm->UsingEffortIncentive = (int) readEconValue(bm->ecotest, infile, binary_check, "UsingEffortIncentive");
	bm->BycatchCountDiscards = (int) readEconValue(bm->ecotest, infile, binary_check, "BycatchCountDiscards");
	bm->TemporalBycatchAvoid = (int) readEconValue(bm->ecotest, infile, binary_check, "TemporalBycatchAvoid");
	bm->SpatialBycatchAvoid = (int) readEconValue(bm->ecotest, infile, binary_check, "SpatialBycatchAvoid");

	setUpEconTagStruct(bm);

	/* Read the rest of the input parameters */
	at_readParams
		(
			bm,
			infile,
			0,
			numEconomicParams,
			EconomicParamStructArray,
			&econArrayStrings,
			&econArrayHashSize,
			"atEconomicsetup"
			);

	/* Vessel characteristics */
	readFisheryParam(bm, infile, "_nsubfleets", nsubfleets_id, integer_check);

	/* Maximum number of licences the fishery can hold */
	readFisheryParam(bm, infile, "_nlicence", nlicence_id, integer_check);

	/* Vessel targeting considerations */
	readFisheryParam(bm, infile, "_flagMultiSpEffort", flagMultiSpEffort_id, binary_check);

	/* Use of deemed value */
	readFisheryParam(bm, infile, "_flagDV", flagDV_id, integer_check);

	printf("********");
	fflush(stdout);

	/* Subfleet costs */
	bm->shorecost = readEconValue(bm->ecotest, infile, integer_check, "shore_costs");

	/* Debt related parameters */
	bm->effort_reduction = readEconValue(bm->ecotest, infile, proportion_check, "effort_reduction");
	bm->cripple_nboat = readEconValue(bm->ecotest, infile, proportion_check, "cripple_nboat");
	bm->cripple_period = (int) readEconValue(bm->ecotest, infile, integer_check, "cripple_period");

	/* Fuel cost characteristics */
	counter = 12;
	bm->FUELprms[fuel_intercept_id] = readEconValue(bm->ecotest, infile, no_checking, "fuel_intercept");
	bm->FUELprms[trend_coefft_id] = readEconValue(bm->ecotest, infile, no_checking, "fuel_trend_coefft");
	bm->FUELprms[auto_coefft_id] = readEconValue(bm->ecotest, infile, no_checking, "fuel_auto_coefft");

	printf("********");
	fflush(stdout);

	/* Quota reconciliation */
	bm->recon_buffer = readEconValue(bm->ecotest, infile, no_checking, "recon_buffer");

	/* Newell et al lease price model coefficients */
	bm->price_Coefft = readEconValue(bm->ecotest, infile, no_checking, "price_Coefft");
	bm->price_CoefftSq = readEconValue(bm->ecotest, infile, no_checking, "price_CoefftSq");
	bm->cost_Coefft = readEconValue(bm->ecotest, infile, no_checking, "cost_Coefft");
	bm->prev_fill_Coefft = readEconValue(bm->ecotest, infile, no_checking, "prev_fill_Coefft");
	bm->prev_fill_CoefftSq = readEconValue(bm->ecotest, infile, no_checking, "prev_fill_CoefftSq");
	bm->part_fill_Coefft = readEconValue(bm->ecotest, infile, no_checking, "part_fill_Coefft");
	bm->part_fill_CoefftSq = readEconValue(bm->ecotest, infile, no_checking, "part_fill_CoefftSq");
	bm->bind_Coefft = readEconValue(bm->ecotest, infile, no_checking, "bind_Coefft");
	bm->tac_trend_Coefft = readEconValue(bm->ecotest, infile, no_checking, "tac_trend_Coefft");
	bm->const_Coefft = readEconValue(bm->ecotest, infile, no_checking, "const_Coefft");
	bm->GDP_Coefft = readEconValue(bm->ecotest, infile, no_checking, "GDP_Coefft");

	bm->minValue = readEconValue(bm->ecotest, infile, no_checking, "minValue");

	if(!bm->minValue && bm->UseMinValue && (bm->flagLease == NZmodel))
		quit("Can not have zero minimum value for Newell quota model as will need to take the log, please set to a balue (e.g. 0.01)\n");

	/* Fleet switching and decomission parameters - from Thebaud et al 2006 and Guyader 2002 */
	bm->decom_return_coefft = readEconValue(bm->ecotest, infile, no_checking, "decom_return_coefft");
	bm->resale_coeff = readEconValue(bm->ecotest, infile, no_checking, "resale_coeff");
	bm->decom_crew_coefft = readEconValue(bm->ecotest, infile, no_checking, "decom_crew_coefft");
	bm->switch_return_coefft = readEconValue(bm->ecotest, infile, no_checking, "switch_return_coefft");
	bm->switch_coefft = readEconValue(bm->ecotest, infile, no_checking, "switch_coefft");
	bm->max_size_buffer = readEconValue(bm->ecotest, infile, no_checking, "max_size_buffer");
	bm->min_size_buffer = readEconValue(bm->ecotest, infile, no_checking, "min_size_buffer");
	bm->new_return_coefft = readEconValue(bm->ecotest, infile, no_checking, "new_return_coefft");
	bm->new_coefft = readEconValue(bm->ecotest, infile, no_checking, "new_coefft");

	flaglbs = (int) readEconValue(bm->ecotest, infile, binary_check, "flaglbs");

	/* Buyback parameters */
	readFisheryParam(bm, infile, "_buybackdate", buybackdate_id, integer_check);

	/* Quota purchase coefficents */
	bm->perm_coefft = readEconValue(bm->ecotest, infile, no_checking, "perm_coefft");
	bm->buy_coefft = readEconValue(bm->ecotest, infile, no_checking, "buy_coefft");

	/* Relative weighting of target species above other species in preferences */
	bm->targetscale = readEconValue(bm->ecotest, infile, no_checking, "targetscale");

	/* Proportions where buyng and selling kick-on/off */
	bm->prop_within = readEconValue(bm->ecotest, infile, no_checking, "prop_within");
	bm->prop_spareend = readEconValue(bm->ecotest, infile, no_checking, "prop_spareend");

	/* Tax information */
	readkeyprm_darray_checked(infile, no_checking, FixedMinTax, &FixedMinTaxi, &nsp, bm->K_num_fished_sp);

    printf("********");
	fflush(stdout);

	printf("***** done \n");

	/** Read Holland economic model specific parameters **/
	if(!bm->MultiPlanEffort){
		printf("Holland economics parameter file loading\n");
		printf("0                                 100\n");
		printf("*");
		fflush(stdout);

		bm->ITQ_think_ahead = (int) readEconValue(bm->ecotest, infile, integer_check, "ITQ_think_ahead");
		bm->high_price = readEconValue(bm->ecotest, infile, no_checking, "high_price");

		readkeyprm_darray_checked(infile, no_checking, midwcCEP_betarev, &midwcCEP_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, jigCEP_betarev, &jigCEP_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcFP_betarev, &midwcFP_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dredgeBFS_betarev, &dredgeBFS_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, netFD_betarev, &netFD_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, netSH_betarev, &netSH_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, plineFVO_betarev, &plineFVO_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, pseineFVO_betarev, &pseineFVO_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, pseineFP_betarev, &pseineFP_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, trapBMS_betarev, &trapBMS_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, trapFD_betarev, &trapFD_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlBMS_betarev, &dtrawlBMS_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlCEP_betarev, &dtrawlCEP_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFD_betarev, &dtrawlFD_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFDB_betarev, &dtrawlFDB_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFDO_betarev, &dtrawlFDO_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcFD_betarev, &midwcFD_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dseineFDB_betarev, &dseineFDB_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineFD_betarev, &dlineFD_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineFVS_betarev, &dlineFVS_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineSH_betarev, &dlineSH_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, diveBG_betarev, &diveBG_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, pseineFVS_betarev, &pseineFVS_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, cullPIN_betarev, &cullPIN_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, recfish_betarev, &recfish_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, ptrawlPWN_betarev, &ptrawlPWN_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFBP_betarev, &dtrawlFBP_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcZL_betarev, &midwcZL_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, trapFDE_betarev, &trapFDE_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineFDE_betarev, &dlineFDE_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, netFDE_betarev, &netFDE_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcPWN_betarev, &midwcPWN_betarevi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, mowMA_betarev, &mowMA_betarevi, &nsubfleet, bm->K_num_subfleet);

		printf("****");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, midwcCEP_minprob, &midwcCEP_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, jigCEP_minprob, &jigCEP_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcFP_minprob, &midwcFP_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dredgeBFS_minprob, &dredgeBFS_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, netFD_minprob, &netFD_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, netSH_minprob, &netSH_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, plineFVO_minprob, &plineFVO_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, pseineFVO_minprob, &pseineFVO_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, pseineFP_minprob, &pseineFP_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, trapBMS_minprob, &trapBMS_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, trapFD_minprob, &trapFD_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlBMS_minprob, &dtrawlBMS_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlCEP_minprob, &dtrawlCEP_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFD_minprob, &dtrawlFD_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFDB_minprob, &dtrawlFDB_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFDO_minprob, &dtrawlFDO_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcFD_minprob, &midwcFD_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dseineFDB_minprob, &dseineFDB_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineFD_minprob, &dlineFD_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineFVS_minprob, &dlineFVS_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineSH_minprob, &dlineSH_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, diveBG_minprob, &diveBG_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, pseineFVS_minprob, &pseineFVS_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, cullPIN_minprob, &cullPIN_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, recfish_minprob, &recfish_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, ptrawlPWN_minprob, &ptrawlPWN_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dtrawlFBP_minprob, &dtrawlFBP_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcZL_minprob, &midwcZL_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, trapFDE_minprob, &trapFDE_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, dlineFDE_minprob, &dlineFDE_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, netFDE_minprob, &netFDE_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, midwcPWN_minprob, &midwcPWN_minprobi, &nsubfleet, bm->K_num_subfleet);
		readkeyprm_darray_checked(infile, no_checking, mowMA_minprob, &mowMA_minprobi, &nsubfleet, bm->K_num_subfleet);

		printf("********");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, TowTimemidwcCEP, &TowTimemidwcCEPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimejigCEP, &TowTimejigCEPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimemidwcFP, &TowTimemidwcFPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedredgeBFS, &TowTimedredgeBFSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimenetFD, &TowTimenetFDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimenetSH, &TowTimenetSHi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimeplineFVO, &TowTimeplineFVOi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimepseineFVO, &TowTimepseineFVOi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimepseineFP, &TowTimepseineFPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimetrapFD, &TowTimetrapFDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimetrapBMS, &TowTimetrapBMSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedtrawlBMS, &TowTimedtrawlBMSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedtrawlCEP, &TowTimedtrawlCEPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedtrawlFD, &TowTimedtrawlFDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedtrawlFDB, &TowTimedtrawlFDBi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedtrawlFDO, &TowTimedtrawlFDOi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimemidwcFD, &TowTimemidwcFDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedseineFDB, &TowTimedseineFDBi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedlineFD, &TowTimedlineFDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedlineFVS, &TowTimedlineFVSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedlineSH, &TowTimedlineSHi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimediveBG, &TowTimediveBGi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimepseineFVS, &TowTimepseineFVSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimecullPIN, &TowTimecullPINi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimerecfish, &TowTimerecfishi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimeptrawlPWN, &TowTimeptrawlPWNi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedtrawlFBP, &TowTimedtrawlFBPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimemidwcZL, &TowTimemidwcZLi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimetrapFDE, &TowTimetrapFDEi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimedlineFDE, &TowTimedlineFDEi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimenetFDE, &TowTimenetFDEi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimemidwcPWN, &TowTimemidwcPWNi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, TowTimemowMA, &TowTimemowMAi, &ncells, bm->nbox);

		printf("******");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFPL, &ECONexpriceFPLi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFPS, &ECONexpriceFPSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFPO, &ECONexpriceFPOi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFVS, &ECONexpriceFVSi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFVD, &ECONexpriceFVDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFVV, &ECONexpriceFVVi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFVB, &ECONexpriceFVBi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFVT, &ECONexpriceFVTi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFVO, &ECONexpriceFVOi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFMM, &ECONexpriceFMMi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFMN, &ECONexpriceFMNi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFBP, &ECONexpriceFBPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDD, &ECONexpriceFDDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDS, &ECONexpriceFDSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDB, &ECONexpriceFDBi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDC, &ECONexpriceFDCi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDE, &ECONexpriceFDEi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDF, &ECONexpriceFDFi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDM, &ECONexpriceFDMi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDP, &ECONexpriceFDPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceFDO, &ECONexpriceFDOi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSHB, &ECONexpriceSHBi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSHD, &ECONexpriceSHDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSHC, &ECONexpriceSHCi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSHR, &ECONexpriceSHRi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSSK, &ECONexpriceSSKi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSHP, &ECONexpriceSHPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSB, &ECONexpriceSBi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceSP, &ECONexpriceSPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceREP, &ECONexpriceREPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpricePIN, &ECONexpricePINi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceWDG, &ECONexpriceWDGi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceWHB, &ECONexpriceWHBi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceWHS, &ECONexpriceWHSi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceWHT, &ECONexpriceWHTi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceCEP, &ECONexpriceCEPi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpricePWN, &ECONexpricePWNi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBFS, &ECONexpriceBFSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBFD, &ECONexpriceBFDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBFF, &ECONexpriceBFFi, &ncells, bm->nbox);

		printf("**");
		fflush(stdout);

		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBG, &ECONexpriceBGi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBMS, &ECONexpriceBMSi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBMD, &ECONexpriceBMDi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBML, &ECONexpriceBMLi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceZL, &ECONexpriceZLi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceMA, &ECONexpriceMAi, &ncells, bm->nbox);
		readkeyprm_darray_checked(infile, no_checking, ECONexpriceBD, &ECONexpriceBDi, &ncells, bm->nbox);

		printf("*** done \n");
	}

	/* read in the path to the friendship network input file  - don't quit if we don't find it in the input file.*/
	set_keyprm_errfn(warn);
	if(readkeyprm_s(infile, "friendship_network_file", friendship_network_file))
		Read_FriendShip_Network(bm, friendship_network_file);
	set_keyprm_errfn(quit);
	printf("* done \n");

	fclose(infile);
	return TRUE;
}

/**************************************************************************//**
 *	\brief Free economic arrays
 *
 *****************************************************************************/
void freeEconomic(MSEBoxModel *bm)
{


	if(!bm->flagecon_on){
		/* Not using economics so skip it */
		printf("Skip freeing economic specific arrays\n");
		return;
	}

	printf("Freeing economic specific arrays\n");

	/* These are always allocated */
	c_free2d(entryInputNames);
	c_free2d(EconIndicatorInputNames);
	c_free2d(econInputNames);

	d_free1d(all_pi);
	d_free1d(any2spare);
	d_free1d(ax);
	i_free1d(best_subfleet);
	i_free2d(boats_free);
	i_free2d(boats_new);
	d_free1d(bx);
	d_free1d(cx);
	d_free1d(dx);
	d_free1d(ex);
	d_free1d(maxTargetCatch);
	d_free4d(friendship_netwk);
	d_free1d(max_demand);
	d_free3d(net_return);
	d_free1d(new_effort);
	d_free1d(old_effort);
	d_free1d(orig_pi);
	d_free4d(pi);
	d_free1d(portweight);
	d_free3d(prop_tow_time);
	d_free1d(raw_pi);
	i_free1d(redo_effort);
	i_free1d(tempTarget);
	d_free1d(tradeable_quota);
	d_free2d(tot_marg_rent);
	d_free4d(RegCatch);
	d_free2d(tot_cumcatch);
	d_free2d(quota_left);
	d_free2d(totland);
	d_free1d(quota_check);

	d_free5d(bm->BlackBook);
	d_free4d(bm->BoxAlloc);
	d_free3d(bm->ECON_INDprms);
	d_free5d(bm->ECONexprice);
	d_free4d(bm->EffortSchedule);
	d_free4d(bm->MargProfit);
	d_free4d(bm->MargRent);
	d_free4d(bm->MonthAlloc);
	d_free4d(bm->QuotaAlloc);
	d_free4d(bm->QuotaTrade);
	d_free5d(bm->SpatialBlackBook);
	d_free4d(bm->SpatialCPUE);
	d_free4d(bm->SpatialDisPUE);
	d_free4d(bm->SpatialVPUE);
	i_free3d(bm->SUBFISHERYtarget);
	d_free3d(bm->SUBFLEET_ECONprms);
	i_free2d(bm->Trades);
	i_free3d(bm->EffortTrades);

	/* Free the bm->tsGDP time series. Tried to call freeEconTimeSeries
	 * but it dumped core so do it by hand.
	 */
	//tsFree(&bm->tsGDP->ts);
	if (bm->tsGDP->ts.varname != NULL) {
		int i;
		for (i = 0; i < bm->tsGDP->ts.nv; ++i) {

			if (bm->tsGDP->ts.varname[i] != NULL)
				free(bm->tsGDP->ts.varname[i]);
			if (bm->tsGDP->ts.varunit[i] != NULL)
				free(bm->tsGDP->ts.varunit[i]);

		}
		free(bm->tsGDP->ts.varname);
		free(bm->tsGDP->ts.varunit);
	}

	dfFree(bm->tsGDP->ts.df);

	free(bm->tsGDP);

	/* Free the economic structure*/
	freeEconomicStruct(bm);
	return;
}

/**************************************************************************//**
 * \brief Allocate the economic arrays prior to loading data from the
 *	economic input arrays.
 *
 *
 *****************************************************************************/
void economicPreLoadArrayAllocation(MSEBoxModel *bm)
{
	bm->BlackBook = AllocInit5DArrayDouble(K_num_BBook_prms, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->BoxAlloc = AllocInit4DArrayDouble(3, 12, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->ECON_INDprms = AllocInit3DArrayDouble(K_num_entry_indabc, K_ecolharvest_indicators, K_econ_indicators, 0.0);
	bm->ECONexprice = AllocInit5DArrayDouble(3, bm->nbox, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->EffortSchedule = AllocInit4DArrayDouble(4, 12, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->MargProfit = AllocInit4DArrayDouble(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->MargRent = AllocInit4DArrayDouble(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->MonthAlloc = AllocInit4DArrayDouble(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->QuotaAlloc = AllocInit4DArrayDouble(K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->QuotaTrade = AllocInit4DArrayDouble(2, bm->K_num_fishedtac_sp, bm->K_num_fisheries, bm->K_num_fisheries, 0.0);
	bm->SpatialBlackBook = AllocInit5DArrayDouble(K_num_BBook_prms, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->SpatialCPUE = AllocInit4DArrayDouble(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->SpatialVPUE = AllocInit4DArrayDouble(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->SpatialDisPUE = AllocInit4DArrayDouble(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->SUBFISHERYtarget = (int ***)AllocInit3DArrayDouble(bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->SUBFLEET_ECONprms = AllocInit3DArrayDouble(K_sub_fleet_params, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	bm->Trades = AllocInit2DArrayInt(bm->K_num_fished_sp, 12, 0);
	bm->EffortTrades = AllocInit3DArrayInt(bm->K_num_fisheries, 12, 2, 0);
	friendship_netwk = AllocInit4DArrayDouble(bm->K_num_subfleet, bm->K_num_subfleet, bm->K_num_fisheries, bm->K_num_fisheries, 1.0);

}

/**************************************************************************//**
 * \brief Allocate the economic arrays after loading data from the
 *	economic input arrays.
 *
 *****************************************************************************/
void economicPostLoadArrayAllocation(MSEBoxModel *bm)
{
	int maxmonth = 12;
	int totpi = bm->K_num_subfleet * bm->K_num_fisheries * maxmonth;

	/* Create economic arrays */
	all_pi = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	any2spare = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	ax = AllocInit1DArrayDouble(totpi, 0.0);
	best_subfleet = AllocInit1DArrayInt(bm->K_num_fisheries, 0);

	boats_free = AllocInit2DArrayInt(bm->K_num_subfleet, bm->K_num_fisheries, 0);
	boats_new = AllocInit2DArrayInt(bm->K_num_subfleet, bm->K_num_fisheries, 0);

	bx = AllocInit1DArrayDouble(totpi, 0.0);
	cx = AllocInit1DArrayDouble(totpi, 0.0);
	dx = AllocInit1DArrayDouble(totpi, 0.0);
	ex = AllocInit1DArrayDouble(totpi, 0.0);

	max_demand = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	maxTargetCatch = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	net_return = AllocInit3DArrayDouble(2, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	new_effort = AllocInit1DArrayDouble(12, 0.0);
	old_effort = AllocInit1DArrayDouble(12, 0.0);
	orig_pi = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	pi = AllocInit4DArrayDouble(bm->K_num_fished_sp, maxmonth, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	portweight = AllocInit1DArrayDouble(bm->K_num_ports, 0.0);
	prop_tow_time = AllocInit3DArrayDouble(bm->nbox, bm->K_num_subfleet, bm->K_num_fisheries, 1.0);
	quota_left = AllocInit2DArrayDouble(bm->K_num_reg, bm->K_num_fished_sp, 0.0);
	quota_check = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	raw_pi = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	redo_effort = AllocInit1DArrayInt(12, 0);
	RegCatch = AllocInit4DArrayDouble(bm->K_num_fished_sp, bm->K_num_reg, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
	tempTarget = AllocInit1DArrayInt(bm->K_num_fished_sp, 0);
	tradeable_quota = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	tot_cumcatch = AllocInit2DArrayDouble(bm->K_num_reg, bm->K_num_fished_sp, 0.0);
	totland = AllocInit2DArrayDouble(bm->K_num_reg, bm->K_num_fished_sp, 0.0);
	tot_marg_rent = AllocInit2DArrayDouble(bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
}


/**
 * \brief Read in the friendship network cvs file.
 *
 * This is a csv file of size ( K_num_fisheries * K_num_subfleets) * ( K_num_fisheries * K_num_subfleets)
 *
 * Each row represents a friendship network for a  fleet within a fishery with other fleets.
 *
 *
 */
int Read_FriendShip_Network(MSEBoxModel *bm, char *filePath){

	FILE *inputFP;
	int		buflen = 2000;
	char	buf[2000], seps[] = ",";
	int index, count, fisheryIndex, rowIndex;
	char *indexStr, *varStr;
	FPTYPE value;

	int numExpectedTokens = (bm->K_num_fisheries * bm->K_num_subfleet);
	int **columnIndexValues = AllocInit2DArrayInt(2, numExpectedTokens, 0);


	if( (inputFP=fopen(filePath,"r")) == NULL )
		quit("Read_FriendShip_Network: Can't open %s\n",filePath);

	/* This is a wee bit hard coded for this file structure due to time but would be
	* easy to generalise if required later.
	*
	* So we know this file structure is ( K_num_fisheries * K_num_subfleets) * ( K_num_fisheries * K_num_subfleets)
	*/

	fseek ( inputFP, 0L, 0 );

	/* Get the first line */
	fgets ( buf, buflen, inputFP );

	/* First we need to check that the number of tokens is correct */
	varStr = strtok ( buf, seps );
	count = 0;
	while((varStr = strtok ( NULL, seps )) != NULL){

		/* get rid of a \n in case there is one */
		if(strchr(varStr, '\n') != NULL)
			*(strchr(varStr, '\n')) = '\0';
		/* Parse the values */
		/* grab the fleet index off the end */
		indexStr = varStr + strlen(varStr) - 1;

		index = atoi(indexStr);
		*(indexStr) = '\0';

		/* get the index of the fishery */
		fisheryIndex = getFisheryIndex(bm, varStr);
		if(fisheryIndex == -1)
			quit("\n\nERROR: The friendship network input file %s contains an unrecognised fishery name %s\n\n", filePath, varStr);

		columnIndexValues[count][0] = fisheryIndex;
		columnIndexValues[count][1] = index;
		count++;
	}

	if(count != numExpectedTokens){
		quit("\n\nERROR: The friendship network input file %s does not have the correct number of columns %d it has %d columns\n\n", filePath, numExpectedTokens, count);
	}


	while ( fgets ( buf, buflen, inputFP ) != NULL )
	{
		if(strstr(buf, "FisheryGroup") != NULL)
			continue;

		//printf("buf = %s\n", buf);
		varStr = strtok ( buf, seps );

		/* Parse the values */
		indexStr = varStr + strlen(varStr) - 1;
		//printf("indexStr = %s\n", indexStr);
		index = atoi(indexStr);
		*(indexStr) = '\0';
		fisheryIndex = getFisheryIndex(bm, varStr);
		if(fisheryIndex == -1)
			quit("\n\nERROR: The friendship network input file %s contains an unrecognised fishery name %s\n\n", filePath, varStr);

		/* Now parse all of the values */
		rowIndex = 0;
		while((varStr = strtok ( NULL, seps )) != NULL){
			if(strcmp(varStr, "-") == 0){
				rowIndex++;
				continue;	/* the friendship value will default to 1.0 */
			}
			value = atof(varStr);

			if(value <= 1.0){
				warn("Read_FriendShip_Network. You have tried to set the friendship index between %s:%d and %s:%d to less than the min value 1.0. It will default back to 1.0\n",
						bm->fisheryNAME[fisheryIndex], index, bm->fisheryNAME[columnIndexValues[rowIndex][0]], columnIndexValues[rowIndex][1]);
				value = 1.0;
			}
			friendship_netwk[fisheryIndex][columnIndexValues[rowIndex][0]][index][columnIndexValues[rowIndex][1]] = value;
			//fprintf(bm->logFile, "friendship_netwk[%s][%s][%d][%d] = %e\n", bm->fisheryNAME[fisheryIndex], bm->fisheryNAME[columnIndexValues[rowIndex][0]], index, columnIndexValues[rowIndex][1], friendship_netwk[fisheryIndex][columnIndexValues[rowIndex][0]][index][columnIndexValues[rowIndex][1]]);

			rowIndex++;
		}
		if(rowIndex != numExpectedTokens){
			quit("\n\nERROR: The friendship network input file %s does not have the correct number of columns %d it has %d columns\n\n", filePath, numExpectedTokens, rowIndex);
		}
	}
	i_free2d(columnIndexValues);
	fclose(inputFP);
	return 0;

}
