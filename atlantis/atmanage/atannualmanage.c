/**********************************************************************************//**
\file Functions that are performed annually.
\ingroup atmanage

   File:	atannualmanage.c
   Author:	Beth Fulton
   Created:	5/10/2005
   Purpose:	C file for fisheries and management models for south east
   Revisions: 5/10/2005 Created from the atmanage.c file

			16/6/2006 Added 	Report_Annual_Fisheries_Stats(), Report_Fisheries_Stats(),
			  Update_Harvest_Indx(), Update_Management_Indx() and Output_Indices(bm)
  			  for reporting aggregate fisheries statistics. Also expanded Annual_Fisheries_Mgmt()
			  and Apply_Annual_Fisheries_Mgmt() to set up, execute or faciltate
			  these new routines. Also added Make_Mgmt_Decisions() to handle dynamic TAC setting.

			1/7/2006 Added bm->FCtsCarryOver so can correct for any immediate shortfalls
			  when applying timeseries of catch (needed as most time series are broken
			  down from annual statistics and so day-to-day shortfalls or excesses can be created).

			8/8/2006 Removed extra Effort[b][nf] from annual effort adjusting calculations
			  (as already had *= by having *Effort[b][nf] on the end was effectively
			  squaring effort!)

			27/2/2007 Fixed the back-to-front companion TAC calculation code and added the
			  flagdyn_coupdate option

		    15-04-2008 Beth Fulton
				In Apply_Annual_Fisheries_Mgmt, for the in_quota check corrected id misread from nf to fishery_id

			26-05-2008 Bec Gorton
				Changed all references from bm->VERTind to the tracer arrays associated with
				each functional group.

			22-04-2009 Bec Gorton
			Got rid of the bm->SPid array. The isImpacted variable in the FunctGroupArray is not used to determine
			if a group is impacted by fishing.

			16/6/2009 Beth Fulton
				Replaced SP_of_Concern[sp] with FunctGroupArray[sp].speciesParams[sp_concern_id]

			28-10-2009 Bec Gorton
			Removed references to the K_num_impacted_sp and K_num_fished_sp variables.

******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"


void Do_MSY_Management(MSEBoxModel *bm, FILE *llogfp);

/**************************************************************************//**
 *	Annual management model
 *****************************************************************************/
void Annual_Management(MSEBoxModel *bm, FILE *llogfp)
{
//	int b = 0, sp = 0, did_printout = 0;
//
//	if(verbose > 0)
//		printf("Annual fisheries management\n");
//
//	/* Update year of run */
//	bm->thisyear++;
//
//	/* Report catches in log file */
//	Report_Fisheries_Stats(bm, llogfp);
//
//	/* Report on extra catch and discards and reset for the new year */
//	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
//		for(b=0; b<bm->nbox; b++){
//			did_printout = 0;
//			if(bm->FCtsCarryOver[b][tscocatch_id][sp] > 0){
//				did_printout = 1;
//				fprintf(llogfp,"Time: %e, box %d %s had %e t undercatch",
//					bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscocatch_id][sp] * bm->cell_vol * bm->X_CN * mg_2_tonne);
//			}
//			if(bm->FCtsCarryOver[b][tscodiscard_id][sp] > 0){
//				if(did_printout)
//					fprintf(llogfp," and %e t underdiscard", bm->FCtsCarryOver[b][tscodiscard_id][sp] * bm->cell_vol *  bm->X_CN * mg_2_tonne);
//				else
//					fprintf(llogfp,"Time: %e, box %d %s had %e t underdiscard", bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscodiscard_id][sp] * bm->cell_vol * bm->dt * bm->X_CN * mg_2_tonne);
//				did_printout = 1;
//			}
//			if(did_printout){
//				fprintf(llogfp,"\n");
//			}
//			bm->FCtsCarryOver[b][tscocatch_id][sp] = 0;
//			bm->FCtsCarryOver[b][tscodiscard_id][sp] = 0;
//		}
//		/* Report and reset global totals */
//		if((bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] > 0) || (bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] > 0)){
//			fprintf(llogfp,"Time: %e, %s had %e t undercatch and %e t underdiscard\n",
//				bm->dayt, bm->spNAME[sp], bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] * bm->X_CN * mg_2_tonne, bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] * bm->dt * bm->X_CN * mg_2_tonne);
//		}
//		bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] = 0;
//		bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] = 0;
//	}
//
//	/* Report annual catch statistics */
//	Report_Annual_Fisheries_Stats(bm,llogfp);
//
//	/* Reset annual catch statistics */
//	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
//		CatchSum[sp][tscocatch_id] = 0;
//		CatchSum[sp][tscodiscard_id] = 0;
//		CatchSum[sp][tsactcatch_id] = 0;
//	}

	/* Make management decisions */
	Make_Mgmt_Decisions(bm, llogfp);

	/* Update fisheries performance measures */
	//Update_Harvest_Indx(bm, llogfp);

	/* Apply management decisions */
	//Apply_Annual_Fisheries_Mgmt(bm, llogfp);

	/* Update and output management peformance measures */
	Update_Management_Indx(bm, llogfp);
	Output_Indices(bm);

	return;
}
//
///**************************************************************************//**
// *	A routine to report the aggregate fisheries statistics to date - called from
// *	Check_Gape() in atecology.lib
// *****************************************************************************/
//void Report_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp)
//{
//	int sp = 0;
//
//	/* Report catch statistics for current year to date */
//	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
//		if(FunctGroupArray[sp].isImpacted == TRUE){
//			fprintf(llogfp,"Time: %e, %s catch %e t discards %e t\n",
//					bm->dayt, bm->spNAME[sp], CatchSum[sp][tscocatch_id] * bm->X_CN * mg_2_tonne, CatchSum[sp][tscodiscard_id] * bm->X_CN * mg_2_tonne);
//		}
//	}
//
//}

/**************************************************************************//**
 *	This routine implements any formal decision rules to reach final management decisions
 *	(e.g. sets TACs here, but implemented in Apply_Annual_Fisheries_Mgmt()
 *
 *	FIX -- once know decision rules to implement, give option of using assessments not perfect
 *	knowledge in management
 *****************************************************************************/
void Make_Mgmt_Decisions(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0, sp_basket_mem = 0, tier = 0, nf = 0, flag_sp = 0, flagrecfish = 0,
		co_sp = 0, co_sp2 = 0, co_TYPE = 0, dont_scale = 0, dont_scale2 = 0, do_assess = 0, assess_flag_sp = 0,
		cue_spatial_closure = 0, bim = 0, in_quota = 0, use_lever = 0, yr_id = 0;
	FPTYPE RBC_scale = 0, BrefA = 0, BrefB = 0, BrefC = 0, BrefD = 0, Bcurr = 0, FrefA = 0, Fcurr = 0, M = 0, Ccurr = 0,
		Cslope = 0, Num_yr = 0, CPUE_now = 0, CPUE_start = 0, CPUE_ratio = 0, FTARG = 0, RBC = 0, Blim = 0, FrefC = 0,
		totTAC = 0, TACorig = 0, TAC_prop = 0, TAC_scale = 0, RBC_alloc = 0, olddiff = 0, newdiff = 0,
		FC_ratio = 0, FC2_ratio = 0, spA_TAC = 0, spB_TAC = 0, spC_TAC = 0, expect_spB = 0, expect_spC = 0,
		end_date = 0, start_date = 0, period = 0, totcatch = 0, avg_DAS = 0, num_DAS = 0, FC_restrict = 0,
		Fratio = 0, K_est = 0, r_est = 0;

	if(verbose)
		printf("Making management decisions\n");

	Check_F_Harvest_Control_Rule(bm, llogfp);

	/* If doing pseudo assessments go do them now */
	if(bm->pseudo_assess){
		do_assess = 1;
	} else if(!bm->do_assessing){
		do_assess = 0;
	}

	/* If not using assessment model or its the first timestep and initial conditions still apply
	   for the TACs then don't bother with this step
	*/
	if(!do_assess || (bm->dayt < 1)){
		return;
	}

	/* Initialise TAC flags */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->TAC_trigger[nf][triggered_scalar_id] = 1.0;
	}

	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){
			cue_spatial_closure = 0;
			bm->DAScalc[sp] = 0;

			assess_flag_sp = (int)(FunctGroupArray[sp].speciesParams[assess_flag_id]);
			if(!assess_flag_sp)
				continue;

		/* Set Basket TACs - No changes at present so skip to next species */
		/* FIX - in future make it dynamic too */
			sp_basket_mem = (int)(FunctGroupArray[sp].speciesParams[basketSP_id]);
			if(sp_basket_mem)
				continue;

		/* If using pseudo assessment then can't change value of invert TACs
		   FIX - Make this more flexible!
		*/
			if(bm->pseudo_assess){
				if(FunctGroupArray[sp].isVertebrate == TRUE)
					Psuedo_Estimate_Prm(bm, sp, llogfp);
				else
					break;
			}

			/* If only resetting Fs skip ahead now */
			if(FunctGroupArray[sp].speciesParams[flagFonly_id])
				continue;

		/** Make decisions on effort and total quota **/
		/* Use assessment model output to determine changes needed.
			Target reference point RefA is typically 40% and
			Limit reference point RefB is typically 20%

			Assumes all biomasses in tonnes until get final RBC which is then
			converted to kg.

		*/
			RBC_scale = 1.0;
			TACorig = FunctGroupArray[sp].speciesParams[TACorig_id];
			tier = (int)(FunctGroupArray[sp].speciesParams[tier_id]);
			BrefA = FunctGroupArray[sp].speciesParams[BrefA_id] * bm->estinitpop[sp];
			BrefB = FunctGroupArray[sp].speciesParams[BrefB_id] * bm->estinitpop[sp];
			BrefC = FunctGroupArray[sp].speciesParams[BrefC_id] * bm->estinitpop[sp];
			BrefD = FunctGroupArray[sp].speciesParams[BrefD_id] * bm->estinitpop[sp];
			Blim = FunctGroupArray[sp].speciesParams[Blim_id] * bm->estinitpop[sp];
			Bcurr = bm->NAssess[sp][est_med_stock_id];
			FrefA = bm->NAssess[sp][est_FrefA_id];
			FrefC = bm->NAssess[sp][est_FrefC_id];
			Fcurr = bm->NAssess[sp][est_Fcurr_id];
			M = bm->NAssess[sp][est_M_id];
			Ccurr = bm->NAssess[sp][est_Ccurr_id];
			Cslope = bm->NAssess[sp][est_Cslope_id];
			Num_yr = bm->NAssess[sp][est_numyr_id];
			CPUE_now = bm->NAssess[sp][est_CPUEnow_id];
			CPUE_start = bm->NAssess[sp][est_CPUEstart_id];

			switch(tier){
			case tier_orig: /* Historical TAC setting based on CPUE trend.
				If TAC changed reset est_numyr = 0 for next round
				*/
				CPUE_ratio = CPUE_now / CPUE_start;
				if((Cslope > 0) && (Num_yr >= bm->TAC_multiyr)){
					RBC_scale = bm->prop_incTAC;
					bm->NAssess[sp][est_numyr_id] = 0;
				}
				if((Cslope < 0) && (CPUE_ratio < bm->critCPUE) && (Num_yr >= bm->TAC_multiyr)){
					RBC_scale = bm->prop_decTAC;
					bm->NAssess[sp][est_numyr_id] = 0;
				}
				break;
			case tier1:		/* Tier 1 - Best quantitative assessment available */
				if(Bcurr >= BrefA){
					/* Greater than BrefA (e.g. B48) so use F48 */
					FTARG = FrefA;
				} else if((Bcurr < BrefA) && (Bcurr >= BrefB)){
					/* Less than BrefA and greater than BrefB (e.g. B40), for stability remain at F48 */
					FTARG = FrefA;
				} else if((Bcurr < BrefB) && (Bcurr > Blim)){
					/* Less than BrefB and greater than Blim (e.g. B20) so reduce F rate */
					FTARG = FrefA * ((Bcurr - Blim) / (BrefB - Blim));
				} else {
					/* Less than Blim so set F = 0 */
					FTARG = 0;
				}
				RBC = Bcurr * (1.0 - exp(-FTARG));

				if(bm->debug == debug_assess){
					fprintf(llogfp,"Time: %e %s tier: %d, RBC: %e, Bcurr: %e, FTARG: %e (BrefA: %e, BrefB: %e, Blim: %e)\n",
						bm->dayt, bm->spNAME[sp], tier, RBC, Bcurr, FTARG, BrefA, BrefB, Blim);
				}
				break;
			case tier2:		/* Tier 2 - Out of date or lower quality analysis */
				if(Bcurr >= BrefC){
					/* Greater than BrefC (e.g. B60) so use F60 */
					FTARG = FrefC;
				} else if ((Bcurr < BrefC) &&  (Bcurr >= BrefD)){
					/* Less than BrefC and greater than BrefD (e.g. B50), for stability remain at F60 */
					FTARG = FrefC;
				} else if ((Bcurr < BrefD) &&  (Bcurr >= Blim)){
					/* Less than BrefD and greater than Blim (e.g. B20) so reduce F rate */
					FTARG = FrefC * ((Bcurr - Blim) / (BrefD - Blim));
				} else {
					/* Less than Blim so set F = 0 */
					FTARG = 0;
				}
				RBC = Bcurr * (1.0 - exp(-FTARG));

				if(bm->debug == debug_assess){
					fprintf(llogfp,"Time: %e %s tier: %d, RBC: %e, Bcurr: %e, FTARG: %e (BrefC: %e, BrefD: %e, Blim: %e)\n",
						bm->dayt, bm->spNAME[sp], tier, RBC, Bcurr, FTARG, BrefC, BrefD, Blim);
				}
				break;
			case tier3:		/* Tier 3 - Catch based */
				if(Fcurr <= 0.5 * M)
					RBC = 1.2 * Ccurr;
				else if((Fcurr <= 0.75 * M) && (Fcurr > 0.5 * M))
					RBC = 1.1 * Ccurr;
				else if((Fcurr <= M) && (Fcurr > 0.75 * M))
					RBC = Ccurr;
				else if((Fcurr <= 1.25 * M) && (Fcurr > M))
					RBC = 0.9 * Ccurr;
				else if((Fcurr <= 1.5 * M) && (Fcurr > 1.25 * M))
					RBC = 0.8 * Ccurr;
				else if((Fcurr < 2.0 * M) && (Fcurr > 1.5 * M))
					RBC = 0.5 * Ccurr;
				else
					RBC = 0;
				break;
			case tier4:		/* Tier 4 - Catch trends */
				/* In assessment code first calculate:
					Ccurr (average catch over last NC (e.g. 4) years)
					Cslope (trend in CPUE over last NS (e.g. 4) years)
				   Now calculate RBC
				*/
				RBC = (1.0 + bm->RBCalpha * Cslope) * Ccurr;
				break;
			case tier5:		/* Tier 5 - ERA-like analysis only. FIX - Finish (using ecological indicators) */
				quit("No actual code for this tier yet - %s tier5", bm->spNAME[sp]);
				break;
			case tier6:		/* US management system - based on Bmsy and Fmsy */
				r_est = bm->NAssess[sp][est_med_recruit_id];
				K_est = bm->NAssess[sp][est_med_prm2_id];

				RBC = Ccurr;
				bm->DAScalc[sp] = 1.0;

				/* MSY-based management updating */
				use_lever = (int)(FunctGroupArray[sp].speciesParams[use_lever_id]);
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					FC_restrict = bm->FISHERYprms[nf][FC_restrict_id];
					Fratio = 1.0;

					FTARG = Fcurr;
					if(Bcurr < (0.5 * (K_est / 2.0))){
						/* Overfished */
						FTARG = Fcurr * (1.0 - FC_restrict);
					} else {
						/* If not overfished then set F so not overfishing */
						FTARG = 0.5 * (r_est / 2.0);
					}

					if(Fcurr > (0.5 * (r_est / 2.0))){
						/* Overfishing */
						FTARG = Fcurr * (1.0 - FC_restrict);
					}

					/* Find ratio of current F and desirable F - so can modify effort or catch accordingly */
					Fratio = 1.0;
					if(Fcurr != 0.0){
						Fratio = FTARG / (Fcurr);
					}

					yr_id = (int)floor((bm->FISHERYprms[nf][FC_period_id] / 364.0) + 0.5);
					yr_id += bm->thisyear;	/* Year management will take effect */
					switch(use_lever){
						case use_none:		/* Nothing to do */
							bm->atManageModule->LeverQueue[sp][nf][yr_id] = 1.0;
							break;
						case use_effort:	/* Effort change */
						case use_catch:		/* Quota change */
						case use_space:		/* Spatial management change */
						case use_season:	/* Season change */
						case use_gear:		/* Gear change */
							bm->atManageModule->LeverQueue[sp][nf][yr_id] = Fratio;
							break;
						default:
							quit("No such lever for MSY based management (must be between %d for no lever to %d to for changing gear\n", use_none, use_gear);
							break;
					}
				}
				break;
			default:
				quit("No such management tier (%d) currently defined - species %s\n", tier, bm->spNAME[sp]);
				break;
			}

			/* Convert RBC to kg from tonnes */
			RBC *= 1000.0;

			/* Get total quota for the previous year */
			totTAC = 0;
			totcatch = 0;
			for(nf=0; nf<bm->K_num_fisheries; nf++){

				/* Only change management in fisheries where management active */
				if(bm->FISHERYprms[nf][manage_on_id] < 1)
					continue;

				flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
				in_quota = bm->inQuota[nf][sp];
				if(!flagrecfish){
					if(in_quota){
						/* Don't include recfishing in quota allocation for now (as often not quota-ed)
						FIX - may have to change this if recfishing becomes quota allocated group
						*/

						/* Also update annual reporting and storage of old quotas */
						bm->TACamt[sp][nf][old_id] = bm->TACamt[sp][nf][now_id];

						totTAC += bm->TACamt[sp][nf][now_id];
					}
					if(FunctGroupArray[sp].speciesParams[sp_concern_id]){
						totcatch += bm->TotCumCatch[sp][nf];
						if(bm->BycatchCountDiscards && (!bm->flagTACincludeDiscard && (sp < bm->K_num_fished_sp))){
							totcatch += bm->TotCumDiscards[sp][nf];
						}
					}
				}
			}

		/* If historical TAC setting then scale current TAC based on long-term CPUE trends */
			if(tier == tier_orig){
				RBC = totTAC * RBC_scale;
			} else {
		/* Else check if moderation of TAC change required */
				if(RBC > (bm->prop_incTAC * totTAC))
					RBC = bm->prop_incTAC * totTAC;
				else if(RBC < (bm->prop_decTAC * totTAC)){
					RBC = bm->prop_decTAC * totTAC;
					if(bm->flagTradeTACvsMPA){
						cue_spatial_closure = 1;
					}
				} else {
					/* Not changing by much and spatial closures already in place then they should continue */
					for(nf=0; nf<bm->K_num_fisheries; nf++){
						if(bm->SP_FISHERYprms[sp][nf][TACvsMPA_id])
							cue_spatial_closure = 1;
					}
				}

				if(RBC > (bm->TACbound * TACorig)){
					RBC = bm->TACbound * TACorig;

					fprintf(llogfp,"Time: %e, RBC: %e, TACbound: %e, TACorig: %e\n", bm->dayt, RBC, bm->TACbound, TACorig);
				}
			}

			/* When calculating days-at-sea cap resets only include species of concern and species where catch is actually taken */
			if(FunctGroupArray[sp].speciesParams[sp_concern_id] && (totcatch > 0)){
				bm->DAScalc[sp] = RBC / (totcatch + small_num);
			}

		/* For all other tiers don't shift TAC unless sufficiently different from current TAC */
			if(fabs(RBC - totTAC) < bm->TAC_crit_change){
				continue;
			}

		/* FIX - add multi-year quotas */

		/* FIX - dynamic phase out rules needed */
			for(nf=0; nf<bm->K_num_fisheries; nf++){

				/* Only change management in fisheries where management active */
				if(bm->FISHERYprms[nf][manage_on_id] < 1)
					continue;

				/* If phase out date elapsed turn off ability to have TAC for the group */
				if(bm->SP_FISHERYprms[sp][nf][phase_out_id] > bm->dayt){
					bm->phased_out[sp][nf] = 0.0;
				} else if(bm->SP_FISHERYprms[sp][nf][phase_start_id] > bm->dayt){
					end_date = bm->SP_FISHERYprms[sp][nf][phase_out_id];
					start_date = bm->SP_FISHERYprms[sp][nf][phase_start_id];
					period = end_date - start_date;
					TAC_scale = 1.0 - (bm->dayt - start_date) / period;
					bm->phased_out[sp][nf] = TAC_scale;
				} else {
					/* Do nothing so keep as 1.0 */
					bm->phased_out[sp][nf] = 1.0;
				}
			}

		/* Set total quota changes - checking for "phased out" fisheries.
		   Then allocate across the fisheries.
		*/
			RBC_alloc = 0;
			for(nf=0; nf<bm->K_num_fisheries; nf++){

				/* Only change management in fisheries where management active */
				if(bm->FISHERYprms[nf][manage_on_id] < 1)
					continue;

				flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
				in_quota = bm->inQuota[nf][sp];
				if(!flagrecfish && in_quota){
					/* Don't include recfishing in quota allocation for now (as often not quota-ed)
					FIX - may have to change this if recfishing becomes quota allocated group
					*/

					TACorig = bm->TACamt[sp][nf][old_id];
					TAC_prop =TACorig * bm->phased_out[sp][nf] / totTAC;
					bm->TACamt[sp][nf][now_id] = TAC_prop * RBC;
					TAC_scale = bm->TACamt[sp][nf][now_id] / (bm->TACamt[sp][nf][old_id] + small_num);
					RBC_alloc += bm->TACamt[sp][nf][now_id];

				/* Check for magnitude of TAC change */
					olddiff = fabs(1.0 - bm->TAC_trigger[nf][triggered_scalar_id]);
					newdiff = fabs(1.0 - TAC_scale);
					if(newdiff > olddiff)
						bm->TAC_trigger[nf][triggered_scalar_id] = TAC_scale;

					/* Output simple list of new TACs */
					fprintf(llogfp,"Time: %e, sp %s in %s new TAC = %e (TAC_prop: %e, RBC: %e, TAC_scale: %e, TACold: %e, RBC_alloc: %e)\n",
						bm->dayt, bm->spNAME[sp], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], TAC_prop, RBC, TAC_scale, bm->TACamt[sp][nf][old_id], RBC_alloc);
				}
			}

			if(fabs(RBC_alloc - RBC) > buffer_rounding){
				/* If some fisheries phased out will need to
				   rescale here so don't under allocate in total
				*/
				for(nf=0; nf<bm->K_num_fisheries; nf++){

					/* Only change management in fisheries where management active */
					if(bm->FISHERYprms[nf][manage_on_id] < 1)
						continue;

					flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
					in_quota = bm->inQuota[nf][sp];
					if(!flagrecfish && in_quota){
						/* Don't include recfishing in quota allocation for now (as often not quota-ed)
						FIX - may have to change this if recfishing becomes quota allocated group
						*/
						bm->TACamt[sp][nf][now_id] *= RBC / (RBC_alloc + small_num);

						/* Output simple list of new TACs */
						fprintf(llogfp,"Time: %e, sp %s in %s new updated TAC = %e (RBC: %e, RBC_alloc: %e)\n",
							bm->dayt, bm->spNAME[sp], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], RBC, RBC_alloc);
					}
				}
			}

			/* Output simple list of new TACs */
			fprintf(llogfp,"Time: %e, sp %s RBC (t): %e (old TAC (t): %e, RBC_alloc: %e)\n", bm->dayt, bm->spNAME[sp], RBC / 1000.0, totTAC / 1000.0, RBC_alloc);

			/* If trading seasonal spatial closure of group for reduced TAC put in marker now */
			if(cue_spatial_closure){
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					bm->SP_FISHERYprms[sp][nf][TACvsMPA_id] = 1;
				}
			} else {
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					bm->SP_FISHERYprms[sp][nf][TACvsMPA_id] = 0;
				}
			}
		}
	}

	/* Set Companion TACs */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){

			co_sp = (int)(FunctGroupArray[sp].speciesParams[co_sp_id]);
			co_sp2 = (int)(FunctGroupArray[sp].speciesParams[co_sp2_id]);
			co_TYPE = (int)(FunctGroupArray[sp].speciesParams[coType_id]);

			/* If only resetting Fs skip ahead now */
			if(FunctGroupArray[sp].speciesParams[flagFonly_id])
				continue;

			if((co_sp != Not_fished_id) || (co_sp2 != Not_fished_id)){
				/* Do nothing as want to continue */
			} else {
				/* No companions so skip */
				continue;
			}
			fprintf(llogfp,"Time: %e, looking at %s vs co_sp: %s, co_sp2: %s, flagdyn_coupdate: %d\n",
				bm->dayt, bm->spNAME[sp], bm->spNAME[co_sp], bm->spNAME[co_sp2], bm->flagdyn_coupdate);

			for(nf=0; nf<bm->K_num_fisheries; nf++){

				/* Only change management in fisheries where management active */
				if(bm->FISHERYprms[nf][manage_on_id] < 1)
					continue;

				if(bm->flagdyn_coupdate){
					/* Update catch ratios */
					if(co_sp != Not_fished_id){
						FC_ratio = bm->TotCumCatch[co_sp][nf] / (bm->TotCumCatch[sp][nf] + small_num);
					} else
						FC_ratio = 1.0;
					if(co_sp2 != Not_fished_id){
						FC2_ratio = bm->TotCumCatch[co_sp2][nf] / (bm->TotCumCatch[sp][nf] + small_num);
					} else
						FC2_ratio = 1.0;
				} else {
					/* Always use initial (read-in) catch ratios */
					FC_ratio = bm->SP_FISHERYprms[sp][nf][co_sp_catch_id];
					FC2_ratio = bm->SP_FISHERYprms[sp][nf][co_sp_catch2_id];
				}
				spA_TAC = bm->TACamt[sp][nf][now_id];

				/*
				if((nf == dtrawlBMS_id) && ((co_sp == FPO_id) || (co_sp2 == FPO_id))){
					fprintf(llogfp, "Time: %e, %s, FC_ratio: %e, FC2_ratio: %e, spA_TAC: %e\n", bm->dayt, bm->fisheryNAME[nf], FC_ratio, FC2_ratio, spA_TAC);
					fprintf(llogfp, "TotCumCatch%s: %e, TotCumCatch%s: %e, TotCumCatch%s: %e, co_sp_catch: %e, co_sp_Catch2: %e\n",
						bm->spNAME[sp], bm->TotCumCatch[sp][nf], bm->spNAME[co_sp], bm->TotCumCatch[co_sp][nf], bm->spNAME[co_sp2], bm->TotCumCatch[co_sp2][nf], bm->SP_FISHERYprms[sp][nf][co_sp_catch_id], bm->SP_FISHERYprms[sp][nf][co_sp_catch2_id]);
				}
				*/

				/* Cope with zero catches when quota still available */
				if((bm->TotCumCatch[sp][nf] == 0) && spA_TAC){
					FC_ratio = max(1.0, bm->SP_FISHERYprms[sp][nf][co_sp_catch_id]);
					FC2_ratio = max(1.0, bm->SP_FISHERYprms[sp][nf][co_sp_catch2_id]);
				}

				if(co_sp != Not_fished_id){
					spB_TAC = bm->TACamt[co_sp][nf][now_id];
					expect_spB = FC_ratio * spA_TAC;			// What expected TAC of companion to A should be
					dont_scale = 0;

					/* For those cases where there is no actual catch despite woning quota don't play with the TACs */
					if(!bm->TotCumCatch[co_sp][nf] && spB_TAC)
						dont_scale = 1;
				} else
					dont_scale = 1;

				if(co_sp2 != Not_fished_id){
					spC_TAC = bm->TACamt[co_sp2][nf][now_id];
					expect_spC = FC2_ratio * spA_TAC;			// What expected TAC of companion to A should be
					dont_scale2 = 0;

					/* For those cases where there is no actual catch despite woning quota don't play with the TACs */
					if(!bm->TotCumCatch[co_sp2][nf] && spC_TAC)
						dont_scale2 = 1;
				} else
					dont_scale2 = 1;

				/*
				if((nf == dtrawlBMS_id) && ((co_sp == FPO_id) || (co_sp2 == FPO_id))){
					fprintf(llogfp,"Time: %e, spB_TAC: %e, expect_spB: %e, dont_scale: %d, spC_TAC: %e, expect_spC: %e, dont_scale2: %d\n",
						bm->dayt, spB_TAC, expect_spB, dont_scale, spC_TAC, expect_spC, dont_scale2);
				}
				*/

				/* Reset TACs dependent on TAC of companion group */
				switch(co_TYPE){
				case Weakest_Link:		/* Set TAC based on weakest link in the pair */
					if(!dont_scale && (spB_TAC > expect_spB)){
						bm->TACamt[co_sp][nf][now_id] = expect_spB;
						bm->TAC_trigger[nf][triggered_scalar_id] *= expect_spB / (spB_TAC + small_num);

						fprintf(llogfp,"Time: %e, TAC for %s in %s was changed by %e (WLtrig_scalar: %e, expect_spB: %e, spB_Tac: %e) to %e\n",
							bm->dayt, bm->spNAME[co_sp], bm->fisheryNAME[nf],  expect_spB / (spB_TAC + small_num), bm->TAC_trigger[nf][triggered_scalar_id], expect_spB, spB_TAC, bm->TACamt[co_sp][nf][now_id]);

					}
					if(!dont_scale2 && (spC_TAC > expect_spC)){
						bm->TACamt[co_sp2][nf][now_id] = expect_spC;
						bm->TAC_trigger[nf][triggered_scalar_id] *= expect_spC / (spC_TAC + small_num);

						fprintf(llogfp,"Time: %e, TAC for %s in %s was changed by %e (WLtrig_scalar: %e, expect_spB: %e, spC_Tac: %e) to %e\n",
							bm->dayt, bm->spNAME[co_sp2], bm->fisheryNAME[nf],  expect_spC / (spC_TAC + small_num), bm->TAC_trigger[nf][triggered_scalar_id], expect_spC, spC_TAC, bm->TACamt[co_sp2][nf][now_id]);
					}
					break;
				case Strongest_link:	/* Set TAC based on strongest link in the pair */
					if(!dont_scale && (spB_TAC < expect_spB)){
						bm->TACamt[co_sp][nf][now_id] = expect_spB;
						bm->TAC_trigger[nf][triggered_scalar_id] *= expect_spB / (spB_TAC + small_num);

						fprintf(llogfp,"Time: %e, TAC for %s in %s was changed by %e (SLtrig_scalar: %e, expect_spB: %e, spB_Tac: %e) to %e\n",
							bm->dayt, bm->spNAME[co_sp], bm->fisheryNAME[nf],  expect_spB / (spB_TAC + small_num), bm->TAC_trigger[nf][triggered_scalar_id], expect_spB, spB_TAC, bm->TACamt[co_sp][nf][now_id]);
					}
					if(!dont_scale2 && (spC_TAC < expect_spC)){
						bm->TACamt[co_sp2][nf][now_id] = expect_spC;
						bm->TAC_trigger[nf][triggered_scalar_id] *= expect_spC / (spC_TAC + small_num);

						fprintf(llogfp,"Time: %e, TAC for %s in %s was changed by %e (SLtrig_scalar: %e, expect_spB: %e, spC_Tac: %e) to %e\n",
							bm->dayt, bm->spNAME[co_sp2], bm->fisheryNAME[nf],  expect_spC / (spC_TAC + small_num), bm->TAC_trigger[nf][triggered_scalar_id], expect_spC, spC_TAC, bm->TACamt[co_sp2][nf][now_id]);
					}
					break;
				default:
					quit("No such companion TAC option as yet. Must chose either weakest (0) or strongest (1) link\n");

				}

				/* Output simple list of new TACs */
				if((!dont_scale) || (!dont_scale2))
					fprintf(llogfp,"Time: %e, sp %s in %s coTAC = %e (%s-TAC: %e, %s-TAC: %e)\n",
					bm->dayt, bm->spNAME[sp], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], bm->spNAME[co_sp], bm->TACamt[co_sp][nf][now_id], bm->spNAME[co_sp2], bm->TACamt[co_sp2][nf][now_id]);
			}
		}
	}

	/* Set for Dan Holland-like Bimonthly trip limits */
	if(!bm->MultiPlanEffort){
		for(sp=0; sp<bm->K_num_tot_sp; sp++){
			if(FunctGroupArray[sp].isFished == TRUE){

				/* If only resetting Fs skip ahead now */
				if(FunctGroupArray[sp].speciesParams[flagFonly_id])
					continue;

				for(nf=0; nf<bm->K_num_fisheries; nf++){

					/* Only change management in fisheries where management active */
					if(bm->FISHERYprms[nf][manage_on_id] < 1)
						continue;

					for(bim=0; bim<6; bim++){
						/* Store last values */
						bm->BiTACamt[bim][sp][nf][old_id] = bm->BiTACamt[bim][sp][nf][now_id];

						/* Update with new values - use fixed read-in distribution as old could be reset to zero by dynamic management,
						   but need reset every year here.
						*/
						bm->BiTACamt[bim][sp][nf][now_id] = bm->BiTAC_sp[bim][totalreg_id][sp][old_id] * bm->TACamt[sp][nf][now_id];
					}
				}
			}
		}
	}

	/** Set Regional TAC **/

	/** Temporal management changes **/
	/* If on then handled in Apply_Annual_Fisheries_Mgmt()
	   by scaling the season by the same scalar as stored
	   in effort_scale.

	   FIX - In Future may want direct seasonal decisions made here.
	*/

	/* FIX - Put in decision model for more dynamic alternative management changes */
	/** Discards changed **/
	/** Gear changed - selectivity and swept area **/
	/** Spatial management changes **/

	/** Update Management stability index and give TAC messages **/
	/* Report changes in TACs */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->manageindx[nf][mgmtstability_id]++;

		/* Only change management in fisheries where management active */
		if(bm->FISHERYprms[nf][manage_on_id] < 1)
			continue;

		if(bm->TAC_trigger[nf][triggered_scalar_id] < 1.0){
			fprintf(llogfp,"Time: %e, fishery %s has at least one TAC reduction of %e\n",
				bm->dayt, bm->fisheryNAME[nf], bm->TAC_trigger[nf][triggered_scalar_id]);
			bm->manageindx[nf][mgmtstability_id] = 0;
		} else if(bm->TAC_trigger[nf][triggered_scalar_id] > 1.0){
			fprintf(llogfp,"Time: %e, fishery %s has at least one TAC increase  of %e\n",
				bm->dayt, bm->fisheryNAME[nf], bm->TAC_trigger[nf][triggered_scalar_id]);
			bm->manageindx[nf][mgmtstability_id] = 0;
		}
	}

	/* Check TAC values */
	//if(bm->debug == debug_assess){
		for(sp=0; sp<bm->K_num_tot_sp; sp++){
			if(FunctGroupArray[sp].isFished == TRUE){

				/* If only resetting Fs skip ahead now */
				if(FunctGroupArray[sp].speciesParams[flagFonly_id])
					continue;

				flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
				if(flag_sp){
					totTAC = 0;
					fprintf(llogfp,"Time: %e %s", bm->dayt, bm->spNAME[sp]);
					for(nf=0; nf<bm->K_num_fisheries; nf++){
						flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
						in_quota = bm->inQuota[nf][sp];
						if(!flagrecfish && in_quota){
							/* Don't include recfishing in quota allocation for now (as often not quota-ed)
							FIX - may have to change this if recfishing becomes quota allocated group
							*/
							totTAC += bm->TACamt[sp][nf][now_id];
							fprintf(llogfp," %s=%e", bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id]);
						}
					}
					if(totTAC < 0)
						totTAC = 0;
					fprintf(llogfp," TAC = %e (%e)", totTAC / 1000.0, totTAC / 1000.0);		/* Convert kg to tonnes */
				}
				fprintf(llogfp,"\n");
			}
		}
	//}

	/* Report new TACs */
	Report_TACs(bm, llogfp);

	/* Reset Days-At-Sea caps */
	if(bm->DynDAS || bm->UsingEffortIncentive){
		for(nf=0; nf<bm->K_num_fisheries; nf++){

			/* Only change management in fisheries where management active */
			if(bm->FISHERYprms[nf][manage_on_id] < 1)
				continue;

			avg_DAS = 0.0;
			num_DAS = 0.0;
			for(sp=0; sp<bm->K_num_tot_sp; sp++){
				if(FunctGroupArray[sp].isFished == TRUE){
					if(FunctGroupArray[sp].speciesParams[sp_concern_id]){
						avg_DAS += bm->DAScalc[sp];
						num_DAS++;
					}
				}
			}

			/* Rescale effort cap based on average ratio of RBC and last year's catch (across species) */
			if(num_DAS > 0){
				avg_DAS /= num_DAS;
				bm->FISHERYprms[nf][cap_id] *= avg_DAS;
			}else{
				avg_DAS = 1.0;
			}
		}
	}

	Do_MSY_Management(bm, llogfp);

	return;

}

/**************************************************************************//**
 *	When using F rates for thr fishing model, may still want a harvest control
 *  rule. In this case use this routine
 *
 *****************************************************************************/

void Check_F_Harvest_Control_Rule(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0, nf = 0, update_date = 0, tier = 0, flagF = 0;
	double Bcurr = 0, BrefA = 0, BrefB = 0, Blim = 0, FrefA = 0, FTARG = 0, F_rescale = 0,
		start_N = 0, catch_N = 0, mort_scale = 0, Fcurr = 0;

	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){


			/* If not resetting (but doing TAC reset etc) skip ahead now */
			if(!FunctGroupArray[sp].speciesParams[flagFonly_id])
				continue;

			/* Check to see that want to use a harvest control rule */
			tier = (int)(FunctGroupArray[sp].speciesParams[tier_id]);

			if(tier != tier1){
				/* Not using a rule so skip ahead */
				continue;
			} else {
				/* Calculate Fcurr and update using the harvest control rule */
				update_date = (int)(FunctGroupArray[sp].speciesParams[calcupdate_date_id]);
				Bcurr = bm->totfishpop[sp] * bm->X_CN * mg_2_tonne;
				BrefA = FunctGroupArray[sp].speciesParams[BrefA_id] * bm->estBo[sp];
				BrefB = FunctGroupArray[sp].speciesParams[BrefB_id] * bm->estBo[sp];
				Blim = FunctGroupArray[sp].speciesParams[Blim_id] * bm->estBo[sp];
				FrefA = FunctGroupArray[sp].speciesParams[FrefA_id];

				/* Find Fcurr */
				/* Start with mortality estimates */
				if(update_date > 182){
					/* If restarted records within last 6 months use previous
					year's records as more complete */
					start_N = bm->calcNstart[sp][hist_id];
					catch_N = bm->calcFnum[sp][hist_id];
					mort_scale = 1.0;
				} else {
					/* If restart records early each year then current records should be sufficent */
					start_N = bm->calcNstart[sp][expect_id];
					catch_N = bm->calcFnum[sp][expect_id];
					mort_scale = 365.0 / (365.0 - update_date);
				}

				/* Sanity checks */
				if(start_N < 0)
					start_N = 1;
				if(catch_N < 0)
					catch_N = 0;

				Fcurr = catch_N / (start_N + small_num);

				/* Adjust for any partial year of data effects */
				Fcurr *= mort_scale;

				/* Tier 1 - Best quantitative assessment available */
				if(Bcurr >= BrefA){
					/* Greater than BrefA (e.g. B48) so use F48 */
					FTARG = FrefA;
				} else if((Bcurr < BrefA) && (Bcurr >= BrefB)){
					/* Less than BrefA and greater than BrefB (e.g. B40), for stability remain at F48 */
					FTARG = FrefA;
				} else if((Bcurr < BrefB) && (Bcurr > Blim)){
					/* Less than BrefB and greater than Blim (e.g. B20) so reduce F rate */
					FTARG = FrefA * ((Bcurr - Blim) / (BrefB - Blim));
				} else {
					/* Less than Blim so set F = 0 */
					FTARG = 0;
				}

				/* Rescale all F accordingly */
				F_rescale = FTARG / (Fcurr + small_num);

				for(nf=0; nf<bm->K_num_fisheries; nf++){
					/* Only change management in fisheries where management active */
					if(bm->FISHERYprms[nf][manage_on_id] < 1)
						continue;

					flagF = (int)(bm->SP_FISHERYprms[sp][nf][flagF_id]);
					if(flagF) {
						bm->SP_FISHERYprms[sp][nf][mFC_id] *= F_rescale;
					}
				}
			}
		}
	}

	return;
}

/***************************************************************************//**
 * Apply any changes in management levers - for US-like MSY-based (tier6) fisheries
 * All relevant info stored in LeverQueue.
 ******************************************************************************/
void Do_MSY_Management(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0, nf = 0, use_lever = 0, update_scale = 0,
		update_season = 0, fishstartday = 0, fishendday = 0, season_length = 0,
		newfishendday = 0, tempendday;
	double new_scale = 0.0, avg_scale = 0.0, num_scale = 0.0, min_scale = 0.0,
		lever_scale = 0.0;

	/* If not doing MSY related management leave routine */
	if(!bm->do_MSY)
		return;

	/* MSY-based management updating */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		new_scale = 1.0;
		avg_scale = 0.0;
		num_scale = 0.0;
		min_scale = MAXDOUBLE;
		bm->FISHERYprms[nf][use_msy_effort_id] = 0;
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			if(FunctGroupArray[sp].isFished == TRUE){
				use_lever = (int)(FunctGroupArray[sp].speciesParams[use_lever_id]);
				lever_scale = bm->atManageModule->LeverQueue[sp][nf][bm->thisyear];

				switch(use_lever){
					case use_none:		/* Nothing to do */
						break;
					case use_effort:	/* Effort change */
					case use_season:	/* Season change */
					case use_space:		/* Spatial management change */
						break;
					case use_catch:		/* Quota change */
						bm->TACamt[sp][nf][now_id] *= lever_scale;
						break;
					case use_gear:		/* Gear change */
						bm->SP_FISHERYprms[sp][nf][q_id] *= lever_scale;
						break;
					default:
						quit("No such lever for MSY based management (must be between %d for no lever to %d to for changing gear\n", use_none, use_gear);
						break;
				}
				switch(use_lever){
					case use_none:		/* Nothing to do */
					case use_catch:		/* Quota change */
					case use_gear:		/* Gear change */
						break;
					case use_effort:	/* Effort change */
						bm->FISHERYprms[nf][use_msy_effort_id] = 1;
						update_scale = 1;
						break;
					case use_season:	/* Season change */
						update_season = 1;
						break;
					case use_space:		/* Spatial management change */
						update_scale = 1;
						break;
					default:
						quit("No such lever for MSY based management (must be between %d for no lever to %d to for changing gear\n", use_none, use_gear);
						break;
				}
			}

		}
		/* Find average rescale necessary */
		if(num_scale > 0.0)
			avg_scale /= num_scale;

		if(bm->FISHERYprms[nf][use_min_lever_id])
			new_scale = min_scale;
		else
			new_scale = avg_scale;

		/* Update effort and spatial management */
		if(update_scale){
			effort_scale[nf][target_tac_id] = new_scale;
		}

		/* Update season */
		if(update_season){
			fishstartday = (int)(bm->FISHERYprms[nf][seasonopen_id]);
			fishendday = (int)(bm->FISHERYprms[nf][seasonclose_id]);
			SEASONAL[nf][0] = fishstartday;
			if(fishstartday < fishendday)
				season_length = fishendday - fishstartday;
			else
				season_length = fishendday + 364 - fishstartday;

			newfishendday = (int)floor(ROUNDGUARD + (season_length * new_scale));
			newfishendday += fishstartday;

			/* If season starts in one year and finish in the next */
			if(newfishendday > 364)
				newfishendday = newfishendday - 364;
			tempendday = oldFishEndDay[nf];
			if(tempendday > 0){
				SEASONAL[nf][1] = tempendday;
				oldFishEndDay[nf] = newfishendday;
			} else {
			/* If season all in one year */
				SEASONAL[nf][1] = newfishendday;
				oldFishEndDay[nf] = 0;
			}
		}
	}
	return;
}

