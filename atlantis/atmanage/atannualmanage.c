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

		    15/4/2008 Beth Fulton
				In Apply_Annual_Fisheries_Mgmt, for the in_quota check corrected id misread from nf to fishery_id

			26/5/2008 Bec Gorton
				Changed all references from bm->VERTind to the tracer arrays associated with
				each functional group.

			16/6/2009 Beth Fulton
				Replaced SP_of_Concern[sp] with bm->SP_prms[sp][spconcern_id]

			6/4/2010 Beth Fulton
				Caught a [nf] array cell reference when should have been [fishery_id] in 
				Apply_Annual_Fisheries_Mgmt(. Removed extraneous loops over nf too
				(as major loop is based on fishery_id and [nf] not actually used anywhere.
				<NB: Maybe should change fishery_id to nf for consistency>

			 26-04-2010 Bec Gorton
			 Fixed a couple of bugs in the Check_F_Harvest_Control_Rule code. Also added extensive
			 debugging output for Penny. Will removed once she is happy with the output.

			 05-05-2010 Bec Gorton
			 Changed the broken-stick management strategy to store the current mFC scalar (in the new mFC_scale_id slot) instead of directly
			 applying it to the actual mFC value. Directly applying it mean't that when the stock recovered fishing
			 never resumed as it was trying to scale up the mFC value which was 0.

			 03-10-2011 Beth Fulton
			 Added OldCatchSum[sp], TotOldCumCatch[sp][n], TotOldCumDiscards[sp][n],
			 tac_resetcount_id and tac_resetperiod_id to handle multi-year TAC setting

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
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/**************************************************************************//**
 *	Annual management model
 *****************************************************************************/
void Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp)
{
	int b = 0, sp = 0, did_printout = 0, nf = 0;

	if(verbose > 0)
		printf("Annual fisheries management\n");

	/* Update year of run */
	bm->thisyear++;
	bm->renewTrade++;

	/* Report catches in log file */
	Report_Fisheries_Stats(bm, llogfp);

	/* Report on extra catch and discards and reset for the new year */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		for(b=0; b<bm->nbox; b++){
			did_printout = 0;
			if(bm->FCtsCarryOver[b][tscocatch_id][sp] > 0){
				did_printout = 1;
				fprintf(llogfp,"Time: %e, box %d %s had %e t undercatch",
					bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscocatch_id][sp] * bm->cell_vol * bm->X_CN * mg_2_tonne);
			}
			if(bm->FCtsCarryOver[b][tscodiscard_id][sp] > 0){
				if(did_printout)
					fprintf(llogfp," and %e t underdiscard", bm->FCtsCarryOver[b][tscodiscard_id][sp] * bm->cell_vol *  bm->X_CN * mg_2_tonne);
				else
					fprintf(llogfp,"Time: %e, box %d %s had %e t underdiscard", bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscodiscard_id][sp] * bm->cell_vol * bm->dt * bm->X_CN * mg_2_tonne);
				did_printout = 1;
			}
			if(did_printout){
				fprintf(llogfp,"\n");
			}
			bm->FCtsCarryOver[b][tscocatch_id][sp] = 0;
			bm->FCtsCarryOver[b][tscodiscard_id][sp] = 0;
		}
		/* Report and reset global totals */
		if((bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] > 0) || (bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] > 0)){
			fprintf(llogfp,"Time: %e, %s had %e t undercatch and %e t underdiscard\n",
				bm->dayt, bm->spNAME[sp], bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] * bm->X_CN * mg_2_tonne, bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] * bm->dt * bm->X_CN * mg_2_tonne);
		}
		bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] = 0;
		bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] = 0;
	}

	/* Report annual catch statistics */
	Report_Annual_Fisheries_Stats(bm,llogfp);

	/* Reset annual catch statistics */
	bm->OldCatchReset = 0;
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		if(!bm->bulkTAC || (bm->SP_prms[sp][tac_resetcount_id] >= bm->SP_prms[sp][tac_resetperiod_id])){
			OldCatchSum[sp][tscocatch_id] = 0;
			OldCatchSum[sp][tscodiscard_id] = 0;
			OldCatchSum[sp][tsactcatch_id] = 0;
			bm->OldCatchReset = 1;
		}
		OldCatchSum[sp][tscocatch_id] += CatchSum[sp][tscocatch_id];
		OldCatchSum[sp][tscodiscard_id] += CatchSum[sp][tscodiscard_id];
		OldCatchSum[sp][tsactcatch_id] += CatchSum[sp][tsactcatch_id];
		CatchSum[sp][tscocatch_id] = 0;
		CatchSum[sp][tscodiscard_id] = 0;
		CatchSum[sp][tsactcatch_id] = 0;
	}

	/* See if management active */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->FISHERYprms[nf][manage_on_id] = 0;
		if((bm->dayt >= bm->FISHERYprms[nf][start_manage_id]) && (bm->dayt < bm->FISHERYprms[nf][end_manage_id])){
			bm->FISHERYprms[nf][manage_on_id] = 1;
		}
	}

	/* Make management decisions */
	Make_Mgmt_Decisions(bm, llogfp);
	/* Update fisheries performance measures */
	Update_Harvest_Indx(bm, llogfp);

	/* Apply management decisions */
	Apply_Annual_Fisheries_Mgmt(bm, llogfp);

	/* Update and output management peformance measures */
	Update_Management_Indx(bm, llogfp);
	Output_Indices(bm);

	return;
}

/**************************************************************************//**
 *	A routine to report the aggregate fisheries statistics to date - called from
 *	Check_Gape() in atecology.lib
 *****************************************************************************/
void Report_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0, spid = 0;

	/* Report catch statistics for current year to date */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		fprintf(llogfp,"Time: %e, %s catch %e t discards %e t\n",
			bm->dayt, bm->spNAME[spid], CatchSum[sp][tscocatch_id] * bm->X_CN * mg_2_tonne, CatchSum[sp][tscodiscard_id] * bm->X_CN * mg_2_tonne);
	}

}
/**************************************************************************//**
 *	This routine implements any formal decision rules to reach final management decisions
 *	(e.g. sets TACs here, but implemented in Apply_Annual_Fisheries_Mgmt()
 *
 *	FIX -- once know decision rules to implement, give option of using assessments not perfect
 *	knowledge in management
 *****************************************************************************/
void Make_Mgmt_Decisions(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0, nid = 0, sp_basket_mem = 0, tier = 0, nf = 0, flag_sp = 0, flagrecfish = 0,
		co_sp = 0, co_sp2 = 0, co_TYPE = 0, dont_scale = 0, dont_scale2 = 0, do_assess = 0, assess_flag_sp = 0,
		cue_spatial_closure = 0, bim = 0, in_quota = 0, use_lever = 0, yr_id = 0;
	double RBC_scale = 0, BrefA = 0, BrefB = 0, BrefC = 0, BrefD = 0, Bcurr = 0, FrefA = 0, Fcurr = 0, M = 0, Ccurr = 0,
		Cslope = 0, Num_yr = 0, CPUE_now = 0, CPUE_start = 0, CPUE_ratio = 0, FTARG = 0, RBC = 0, Blim = 0, FrefC = 0,
		totTAC = 0, TACorig = 0, TAC_prop = 0, TAC_scale = 0, RBC_alloc = 0, olddiff = 0, newdiff = 0,
		FC_ratio = 0, FC2_ratio = 0, spA_TAC = 0, spB_TAC = 0, spC_TAC = 0, expect_spB = 0, expect_spC = 0,
		end_date = 0, start_date = 0, period = 0, totcatch = 0, avg_DAS = 0, num_DAS = 0, FC_restrict = 0,
		Fratio = 0, K_est = 0, r_est = 0;


	if(verbose)
		printf("Making management decisions\n");

	Check_F_Harvest_Control_Rule(bm, llogfp);
	Check_Ecosystem_F_Harvest_Control_Rule(bm, llogfp);

	/* If doing pseudo assessments go do them now */
	if(bm->pseudo_assess){
		do_assess = 1;
	} else if(!bm->do_assessing){
		do_assess = 0;
	}

	/* If only using F skip ahead now */
	if(bm->SP_prms[nid][flagFonly_id])
		return;

	/* If not using assessment model then don't bother with this step */
	if(!do_assess){
		return;
	}

	/* If the first timestep and initial conditions still apply
	   for the TACs then don't bother with this step
	*/
	if(bm->dayt < 1){
		Report_TACs(bm, llogfp);
		return;
	}

	/* Initialise TAC flags */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->TAC_trigger[nf][triggered_scalar_id] = 1.0;
	}

	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		nid = bm->SPid[sp];
		cue_spatial_closure = 0;
		bm->DAScalc[sp] = 0;

		assess_flag_sp = (int)(bm->SP_prms[nid][assess_flag_id]);
		if(!assess_flag_sp)
			continue;

	/* Set Basket TACs - No changes at present so skip to next species */
	/* FIX - in future make it dynamic too */
		sp_basket_mem = (int)(bm->SP_prms[nid][basketSP_id]);
		if(sp_basket_mem)
			continue;

	/* If using pseudo assessment then can't change value of invert TACs
	   FIX - Make this more flexible!
	*/
		if(bm->pseudo_assess){
			if(sp < bm->K_num_vert_sp)
				Psuedo_Estimate_Prm(bm, sp, llogfp);
			else
				break;
		}

	/* If only resetting Fs skip ahead now */
		if(bm->SP_prms[nid][flagFonly_id])
			continue;

	/* If multiyear TAC and not the correct year continue on */
		bm->SP_prms[nid][tac_resetnow_id] = 0;
		if(bm->SP_prms[nid][tac_resetcount_id] < bm->SP_prms[nid][tac_resetperiod_id])
			continue;
		bm->SP_prms[nid][tac_resetcount_id] = 0; // Reinitialise the counter if going to reset TAC
		bm->SP_prms[nid][tac_resetnow_id] = 1;

	/** Make decisions on effort and total quota **/
	/* Use assessment model output to determine changes needed.
		Target reference point RefA is typically 40% and
		Limit reference point RefB is typically 20%

		Assumes all biomasses in tonnes until get final RBC which is then
		converted to kg.

	*/
		RBC_scale = 1.0;
		TACorig = bm->SP_prms[nid][TACorig_id];
		tier = (int)(bm->SP_prms[nid][tier_id]);
		BrefA = bm->SP_prms[nid][BrefA_id] * bm->estinitpop[nid];
		BrefB = bm->SP_prms[nid][BrefB_id] * bm->estinitpop[nid];
		BrefC = bm->SP_prms[nid][BrefC_id] * bm->estinitpop[nid];
		BrefD = bm->SP_prms[nid][BrefD_id] * bm->estinitpop[nid];
		Blim = bm->SP_prms[nid][Blim_id] * bm->estinitpop[nid];
		Bcurr = bm->NAssess[nid][est_med_stock_id];
		FrefA = bm->NAssess[nid][est_FrefA_id];
		FrefC = bm->NAssess[nid][est_FrefC_id];
		Fcurr = bm->NAssess[nid][est_Fcurr_id];
		M = bm->NAssess[nid][est_M_id];
		Ccurr = bm->NAssess[nid][est_Ccurr_id];
		Cslope = bm->NAssess[nid][est_Cslope_id];
		Num_yr = bm->NAssess[nid][est_numyr_id];
		CPUE_now = bm->NAssess[nid][est_CPUEnow_id];
		CPUE_start = bm->NAssess[nid][est_CPUEstart_id];

		switch(tier){
		case tier_orig: /* Historical TAC setting based on CPUE trend.
			If TAC changed reset est_numyr = 0 for next round
			*/
			CPUE_ratio = CPUE_now / (CPUE_start + small_num);
			if((Cslope > 0) && (Num_yr >= bm->TAC_multiyr)){
				RBC_scale = bm->prop_incTAC;
				bm->NAssess[nid][est_numyr_id] = 0;
			}
			if((Cslope < 0) && (CPUE_ratio < bm->critCPUE) && (Num_yr >= bm->TAC_multiyr)){
				RBC_scale = bm->prop_decTAC;
				bm->NAssess[nid][est_numyr_id] = 0;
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
					bm->dayt, bm->spNAME[nid], tier, RBC, Bcurr, FTARG, BrefA, BrefB, Blim);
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
					bm->dayt, bm->spNAME[nid], tier, RBC, Bcurr, FTARG, BrefC, BrefD, Blim);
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
			quit("No actual code for this tier yet - %s tier5", bm->spNAME[nid]);
			break;
		case tier6:		/* US management system - based on Bmsy and Fmsy */
			r_est = bm->NAssess[sp][est_med_recruit_id];
			K_est = bm->NAssess[sp][est_med_prm2_id];

			RBC = Ccurr;
			bm->DAScalc[sp] = 1.0;

			/* MSY-based management updating */
			use_lever = (int)(bm->SP_prms[nid][use_lever_id]);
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
						bm->LeverQueue[sp][nf][yr_id] = 1.0;
						break;
					case use_effort:	/* Effort change */
					case use_catch:		/* Quota change */
					case use_space:		/* Spatial management change */
					case use_season:	/* Season change */
					case use_gear:		/* Gear change */
						bm->LeverQueue[sp][nf][yr_id] = Fratio;
						break;
					default:
						quit("No such lever for MSY based management (must be between %d for no lever to %d to for changing gear\n", use_none, use_gear);
						break;
				}
			}
			break;
		case tier7:
			// Do nothing as its for cross species rules see Check_Ecosystem_F_Harvest_Control_Rule();
		default:
			quit("No such management tier (%d) currently defined - species %s\n", tier, bm->spNAME[nid]);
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

					totTAC += bm->TACamt[nid][nf][now_id];
				}
				if(bm->SP_prms[nid][spconcern_id]){
					totcatch += bm->TotCumCatch[sp][nf];
					if(bm->BycatchCountDiscards && (!bm->flagTACincludeDiscard && (sp < bm->K_num_fished_sp))){
						totcatch += (bm->TotCumDiscards[sp][nf] + bm->TotOldCumDiscards[sp][nf]);
					}
				}
			}
		}


	/* Sanity check */
		if(_isnan(RBC))
			RBC = totTAC;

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
					if(bm->SP_FISHERYprms[nid][nf][TACvsMPA_id])
						cue_spatial_closure = 1;
				}
			}

			fprintf(llogfp,"Time: %e, %s RBC: %e check before bounding\n", bm->dayt, bm->spNAME[nid], RBC);

			if(bm->flagQuotaBound){
				if(RBC > (bm->TACbound * TACorig)){
					RBC = bm->TACbound * TACorig;

					fprintf(llogfp,"Time: %e, %s RBC: %e, TACbound: %e, TACorig: %e\n", bm->dayt, bm->spNAME[nid], RBC, bm->TACbound, TACorig);
				}
			}
			if((bm->flagQuotaBound > 1) && (bm->TACbound)){
				if(RBC < (TACorig / bm->TACbound)){
					RBC = TACorig / bm->TACbound;

					fprintf(llogfp,"Time: %e, %s RBC: %e, TACbound: %e, TACorig: %e\n", bm->dayt, bm->spNAME[nid], RBC, bm->TACbound, TACorig);
				}
			}
		}

	/* Handle multi-year TAC by multiplying annual allocation by the period of time it is to apply - if bulkTAC (i.e. one TAC to cover tac_reset number of years)
	 * If instead its a case where its an annual TAC, but only reset the TAC every tac_reset years then don't need the multiplier here
	 */
		if(bm->bulkTAC){
			RBC_scale = (double)(bm->SP_prms[nid][tac_resetperiod_id]);
			RBC *= RBC_scale;
		}

	/* When calculating days-at-sea cap resets only include species of concern and species where catch is actually taken */
		if(bm->SP_prms[nid][spconcern_id] && (totcatch > 0)){
			bm->DAScalc[sp] = RBC / (totcatch + small_num);
		}

	/* For all other tiers don't shift TAC unless sufficiently different from current TAC */
		if(fabs(RBC - totTAC) < bm->TAC_crit_change){
			continue;
		}

	/* TODO: dynamic phase out rules needed */
		for(nf=0; nf<bm->K_num_fisheries; nf++){

		/* Only change management in fisheries where management active */
			if(bm->FISHERYprms[nf][manage_on_id] < 1)
				continue;

		/* If phase out date elapsed turn off ability to have TAC for the group */
			if(bm->SP_FISHERYprms[nid][nf][phase_out_id] > bm->dayt){
				bm->phased_out[nid][nf] = 0.0;
			} else if(bm->SP_FISHERYprms[nid][nf][phase_start_id] > bm->dayt){
				end_date = bm->SP_FISHERYprms[nid][nf][phase_out_id];
				start_date = bm->SP_FISHERYprms[nid][nf][phase_start_id];
				period = end_date - start_date;
				TAC_scale = 1.0 - (bm->dayt - start_date) / period;
				bm->phased_out[nid][nf] = TAC_scale;
			} else {
				/* Do nothing so keep as 1.0 */
				bm->phased_out[nid][nf] = 1.0;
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
				TAC_prop =TACorig * bm->phased_out[nid][nf] / (totTAC + small_num);
				bm->TACamt[sp][nf][now_id] = TAC_prop * RBC;
				TAC_scale = bm->TACamt[sp][nf][now_id] / (bm->TACamt[nid][nf][old_id] + small_num);
				RBC_alloc += bm->TACamt[sp][nf][now_id];

			/* Check for magnitude of TAC change */
				olddiff = fabs(1.0 - bm->TAC_trigger[nf][triggered_scalar_id]);
				newdiff = fabs(1.0 - TAC_scale);
				if(newdiff > olddiff)
					bm->TAC_trigger[nf][triggered_scalar_id] = TAC_scale;

				/* Output simple list of new TACs */
				fprintf(llogfp,"Time: %e, sp %s in %s new TAC = %e (TAC_prop: %e, RBC: %e, TAC_scale: %e, TACold: %e, RBC_alloc: %e)\n",
					bm->dayt, bm->spNAME[nid], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], TAC_prop, RBC, TAC_scale, bm->TACamt[nid][nf][old_id], RBC_alloc);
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
						bm->dayt, bm->spNAME[nid], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], RBC, RBC_alloc);
				}
			}
		}

		/* Output simple list of new TACs */
		fprintf(llogfp,"Time: %e, sp %s RBC (t): %e (old TAC (t): %e, RBC_alloc: %e)\n", bm->dayt, bm->spNAME[nid], RBC / 1000.0, totTAC / 1000.0, RBC_alloc);

		/* If trading seasonal spatial closure of group for reduced TAC put in marker now */
		if(cue_spatial_closure){
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				bm->SP_FISHERYprms[nid][nf][TACvsMPA_id] = 1;
			}
		} else {
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				bm->SP_FISHERYprms[nid][nf][TACvsMPA_id] = 0;
			}
		}

		// Iterate TAC counter (so for multiple years know if next year want to reset TAC (potentially depending on assessments)
		bm->SP_prms[sp][tac_resetcount_id] += 1.0;
	}

	/* Set Companion TACs */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){

		nid = bm->SPid[sp];

		co_sp = (int)(bm->SP_prms[nid][co_sp_id]);
		co_sp2 = (int)(bm->SP_prms[nid][co_sp2_id]);
		co_TYPE = (int)(bm->SP_prms[nid][coType_id]);

		/* If only resetting Fs skip ahead now */
		if(bm->SP_prms[nid][flagFonly_id])
			continue;

		if((co_sp != Not_fished_id) || (co_sp2 != Not_fished_id)){
			/* Do nothing as want to continue */
		} else {
			/* No companions so skip */
			continue;
		}

		fprintf(llogfp,"Time: %e, looking at %s vs co_sp: %s, co_sp2: %s, flagdyn_coupdate: %d\n",
			bm->dayt, bm->spNAME[nid], bm->spNAME[co_sp], bm->spNAME[co_sp2], bm->flagdyn_coupdate);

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
				FC_ratio = bm->SP_FISHERYprms[nid][nf][co_sp_catch_id];
				FC2_ratio = bm->SP_FISHERYprms[nid][nf][co_sp_catch2_id];
			}
			spA_TAC = bm->TACamt[nid][nf][now_id];

			/*
			if((nf == dtrawlBMS_id) && ((co_sp == FPO_id) || (co_sp2 == FPO_id))){
				fprintf(llogfp, "Time: %e, %s, FC_ratio: %e, FC2_ratio: %e, spA_TAC: %e\n", bm->dayt, bm->fisheryNAME[nf], FC_ratio, FC2_ratio, spA_TAC);
				fprintf(llogfp, "TotCumCatch%s: %e, TotCumCatch%s: %e, TotCumCatch%s: %e, co_sp_catch: %e, co_sp_Catch2: %e\n",
					bm->spNAME[sp], bm->TotCumCatch[sp][nf], bm->spNAME[co_sp], bm->TotCumCatch[co_sp][nf], bm->spNAME[co_sp2], bm->TotCumCatch[co_sp2][nf], bm->SP_FISHERYprms[nid][nf][co_sp_catch_id], bm->SP_FISHERYprms[nid][nf][co_sp_catch2_id]);
			}
			*/

			/* Cope with zero catches when quota still available */
			if((bm->TotCumCatch[sp][nf] == 0) && spA_TAC){
				FC_ratio = max(1.0, bm->SP_FISHERYprms[nid][nf][co_sp_catch_id]);
				FC2_ratio = max(1.0, bm->SP_FISHERYprms[nid][nf][co_sp_catch2_id]);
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
				bm->dayt, bm->spNAME[nid], bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id], bm->spNAME[co_sp], bm->TACamt[co_sp][nf][now_id], bm->spNAME[co_sp2], bm->TACamt[co_sp2][nf][now_id]);
		}

	}

	/* Set for Dan Holland-like Bimonthly trip limits */
	if(!bm->MultiPlanEffort){
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			nid = bm->SPid[sp];
			/* If only resetting Fs skip ahead now */
			if(bm->SP_prms[nid][flagFonly_id])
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
					bm->BiTACamt[bim][sp][nf][now_id] = bm->BiTAC_sp[bim][totalreg_id][nid][old_id] * bm->TACamt[sp][nf][now_id];
				}
			}
		}
	}

	/** Set Regional TAC **/

	/** Temporal management changes **/
	/* If on then handled in Apply_Annual_Fisheries_Mgmt()
	   by scaling the season by the same scalar as stored
	   in effort_scale.

	   TODO: In Future may want direct seasonal decisions made here.
	*/

	/* TODO: Put in decision model for more dynamic alternative management changes */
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
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			nid = bm->SPid[sp];

			/* If only resetting Fs skip ahead now */
			if(bm->SP_prms[nid][flagFonly_id])
				continue;

			flag_sp = (int)(bm->SP_prms[nid][flag_id]);
			if(flag_sp){
				totTAC = 0;
				fprintf(llogfp,"Time: %e %s", bm->dayt, bm->spNAME[nid]);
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
				fprintf(llogfp," TAC = %f (%e)", totTAC / 1000.0, totTAC / 1000.0);		/* Convert kg to tonnes */
			}
			fprintf(llogfp,"\n");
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
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				nid = bm->SPid[sp];
				if(bm->SP_prms[nid][spconcern_id]){
					avg_DAS += bm->DAScalc[sp];
					num_DAS++;
				}
			}

			/* Rescale effort cap based on average ratio of RBC and last year's catch (across species) */
			if(num_DAS > 0){
				avg_DAS /= num_DAS;
				bm->FISHERYprms[nf][cap_id] *= avg_DAS;
			} else
				avg_DAS = 1.0;
		}
	}

	Do_MSY_Management(bm, llogfp);

	return;

}

/**************************************************************************//**
 *	When using F rates for the fishing model, may still want a harvest control
 *  rule. In this case use this routine
 *
 *****************************************************************************/

void Check_F_Harvest_Control_Rule(MSEBoxModel *bm, FILE *llogfp)
{
	int nid = 0, sp = 0, nf = 0, update_date = 0, tier = 0, flagF = 0;
	double Bcurr = 0, BrefA = 0, BrefB = 0, Blim = 0, FrefA = 0, FTARG = 0, F_rescale = 0,
		start_N = 0, catch_N = 0, mort_scale = 0, Fcurr = 0;

	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		nid = bm->SPid[sp];

		/* Set the mFC scale value to 1.0 just in case */
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			bm->SP_FISHERYprms[sp][nf][mFC_scale_id] = 1.0;
		}

		/* If not resetting (but doing TAC reset etc) skip ahead now */
		if(!bm->SP_prms[nid][flagFonly_id])
			continue;

		/* Check to see that want to use a harvest control rule */
		tier = (int)(bm->SP_prms[nid][tier_id]);

		if(tier != tier_orig){
			/* Calculate Fcurr and update using the harvest control rule */
			update_date = (int)(bm->SP_prms[nid][calcupdate_date_id]);
			Bcurr = bm->totfishpop[sp] * bm->X_CN * mg_2_tonne;
			BrefA = bm->SP_prms[nid][BrefA_id] * bm->estBo[sp];
			BrefB = bm->SP_prms[nid][BrefB_id] * bm->estBo[sp];
			Blim = bm->SP_prms[nid][Blim_id] * bm->estBo[sp];
			FrefA = bm->SP_prms[nid][FrefA_id];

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
				FTARG = 0;;
			}

			/* Rescale all F accordingly */
			F_rescale = FTARG / (Fcurr + small_num);

			if(bm->checkstart){
				fprintf(llogfp,"Time: %e %s F_rescale: %e, FTARG: %e, Fcurr: %e)\n",
					bm->dayt, bm->spNAME[sp], F_rescale, FTARG, Fcurr);
			}

			/*if this is the first year then don't do the scaling */
			if(bm->thisyear > 0){

				for(nf=0; nf<bm->K_num_fisheries; nf++){
					/* Only change management in fisheries where management active */
					if(bm->FISHERYprms[nf][manage_on_id] < 1)
						continue;

					flagF = (int)(bm->SP_FISHERYprms[sp][nf][flagF_id]);
					if(flagF) {
						bm->SP_FISHERYprms[sp][nf][mFC_scale_id] = F_rescale;
						WriteAnnBrokenStickFile(bm, sp, nf, Fcurr, FTARG, Bcurr, F_rescale);

						if(bm->checkstart){
							fprintf(llogfp,"Time: %e %s mFC_scale: %e, F_rescale: %e)\n",
								bm->dayt, bm->spNAME[sp], bm->SP_FISHERYprms[sp][nf][mFC_scale_id], F_rescale);
						}
					}
				}
			}

		}
	}

	return;
}

/**************************************************************************//**
 *	When using F rates for the fishing model, may still want a harvest control
 *  rule based on other species in the system. In this case use this routine
 *
 *****************************************************************************/

void Check_Ecosystem_F_Harvest_Control_Rule(MSEBoxModel *bm, FILE *llogfp)
{
	int sp, i, b, nid, tier, nf, flagF, co_sp;
	double FC_thresh, fishnowpop, F_rescale;

	if(bm->flagendangered){
		// Don't need to reset mFC_scale_id to 1.0 as done in Check_F_Harvest_Control_Rule()

		for(sp=0; sp<bm->K_num_impacted_sp; sp++){
			if(bm->SP_prms[sp][spconcern_id]){
				fishnowpop = bm->totfishpop[sp];

				for(nf=0; nf<bm->K_num_fisheries; nf++){
					/* Only change management in fisheries where management active */
					if(bm->FISHERYprms[nf][manage_on_id] < 1)
						continue;

					FC_thresh = bm->SP_FISHERYprms[sp][nf][FC_thresh_id];

					// If species of concern less than threshold value down scale effort of relevant fisheries
					if(fishnowpop < FC_thresh){
						for(i=0; i<max_co_sp; i++){
							b = co_sp_id + i;
							co_sp = (int)(bm->SP_prms[sp][b]);

							/* Check to see that want to use a harvest control rule */
							nid = bm->SPid[co_sp];
							tier = (int)(bm->SP_prms[nid][tier_id]);
							flagF = (int)(bm->SP_FISHERYprms[nid][nf][flagF_id]);
							if((flagF) && (tier == tier7)){
								/*if this is the first year then don't do the scaling */
								if(bm->thisyear > 0){
									F_rescale = bm->FISHERYprms[nf][FC_restrict_id];
									bm->SP_FISHERYprms[nid][nf][mFC_scale_id] *= F_rescale;
									// Do the multiplication here so don't overwrite anything done in Check_F_Harvest_Control_Rule()
									// May need to change this to make it minimum required change not cumulative change
								}
							}
						}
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
	int sp = 0, nf = 0, use_lever = 0, nid = 0, update_scale = 0,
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
			nid = bm->SPid[sp];
			use_lever = (int)(bm->SP_prms[nid][use_lever_id]);
			lever_scale = bm->LeverQueue[sp][nf][bm->thisyear];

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
			tempendday = (int) (oldFishEndDay[nf]);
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

/**************************************************************************//**
 *	Apply annual management decisions to get final form of management for the coming year of
 *	the model - concerned with setting TACS, dates for seasonal closures
 *	(currently only one closure per year implemented) and spatial closures for current year
 *
 *	Any management associated with perfect knowledge case is calculated and implemented in here
 *	(rather than having calculation steps in Make_Mgmt_Decisions() routine above
 *****************************************************************************/
void Apply_Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp)
{

	int fishery_id = 0, flagADJUSTmanage = 0, trigger_tripped = 0, sp = 0, nid = 0, nstock = 0, nreg = 0, ij = 0,
		diff = 0, k = 0, relk = 0, end_trigger_tripped = 0, flagTACchange = 0, flagseasonal = 0, flagSEASONchange = 0,
		fishstartday = 0, snid = 0,	fishendday = 0, season_length = 0, new_length = 0, high_trigger_tripped = 0,
		high_end_trigger_tripped = 0, chrt = 0, TAC_num_changes = 0, i = 0, past_change = 0, now_change = 0, n = 0,
		fished_chrt = 0, flag_sp = 0,	sn = 0, rn = 0, den = 0, pid = 0, sid = 0, pseudo_survey_trip = 0,
		in_quota = 0, spp_id = 0;

	double FC_restrict = 0, FC_period = 0, FC_period2 = 0, EFF_scale = 0, FC_thresh = 0, startpop = 0, fishnowpop = 0,
		step1 = 0, TACorig = 0, TAC_scale = 0, SEASON_scale = 0, tempendday = 0, newfishendday = 0, FC_high_thresh = 0,
		end_date = 0, TACmultA = 0, TACmultB = 0, TACstart = 0, TACperiod = 0, regtot = 0;


	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;

	if(verbose)
		printf("Annual fisheries management\n");

	/* Apply management decisions */
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){

		/* Only change management in fisheries where management active */
		if(bm->FISHERYprms[fishery_id][manage_on_id] < 1)
			continue;

		flagADJUSTmanage = (int)(bm->FISHERYprms[fishery_id][flagADJUSTmanage_id]);

		/* If using stock based management, determine if any group trips the trigger */
		FC_restrict = bm->FISHERYprms[fishery_id][FC_restrict_id];
		FC_period = bm->FISHERYprms[fishery_id][FC_period_id] + small_num;
		FC_period2 = bm->FISHERYprms[fishery_id][FC_period2_id];
		EFF_scale = 1.0;
		high_trigger_tripped = 1;
		if(flagADJUSTmanage > 0){
			trigger_tripped = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				nid = bm->SPid[sp];
				snid = nid;
				FC_thresh = bm->SP_FISHERYprms[nid][fishery_id][FC_thresh_id];
				FC_high_thresh = bm->SP_FISHERYprms[nid][fishery_id][FC_high_thresh_id];
				startpop = bm->totinitpop[snid];
				fishnowpop = bm->totfishpop[snid];

				/* Using original simple adaptive management with perfect knowledge model
					(explicit TAC model handed in Make_Mgmt_Decisions())
				*/
				if(!bm->do_assessing){
					if(fishnowpop < FC_thresh * startpop){
						trigger_tripped = 1;
						fprintf(llogfp,"Time: %e, species %s (targeted by fishery %s) is at critical population levels (%.2f)\n",
							bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], fishnowpop / startpop);

						break;
					} else if(fishnowpop < FC_high_thresh * startpop) {
						high_trigger_tripped = 0;
						break;
					} else {
						if(verbose > 1 && bm->debug < debug_biology_process)
							fprintf(llogfp,"Time: %e, species %s population (targeted by fishery %s) is larger than upper reference level (%.2f)\n",
								bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], fishnowpop / startpop);
					}
				} else {
					/* Use assessment model output */
					if(bm->TAC_trigger[fishery_id][triggered_scalar_id] < 1.0){
						trigger_tripped = 1;
					} else if(bm->TAC_trigger[fishery_id][triggered_scalar_id] > 1.0){
						/* Nothing to do here */
					} else {
						high_trigger_tripped = 0;
					}
				}
				/*
				if((sp == ZLcat_id) && (fishery_id == midwcZL_id)){
					fprintf(llogfp, "time: %e, species: %s, trigger_tripped: %d, startpop: %f, fishnowpop: %f, FC_thresh: %e\n",
						bm->dayt, bm->spNAME[nid], trigger_tripped, startpop, fishnowpop, FC_thresh);
				}
				*/
			}

			/* If trigger tripped by low reference value, there is a reduction in effort,
			but that reduction is re-evaluated after the period FC_period2. So the
			trigger system is reset, if the system is still poor the trigger will go off again */
			if(trigger_tripped){
				bm->manageindx[fishery_id][mgmtstability_id] = 0;

				if( (bm->TAC_trigger[fishery_id][target_day_id] > 0.0) && ((bm->dayt > (bm->TAC_trigger[fishery_id][target_day_id] + FC_period2) || (bm->TAC_trigger[fishery_id][triggered_scalar_id] != 1.0))))
					bm->TAC_trigger[fishery_id][target_day_id] = 0.0;
				if( bm->TAC_trigger[fishery_id][target_day_id] == 0.0)
					bm->TAC_trigger[fishery_id][target_day_id] = bm->dayt;

				if(!bm->do_assessing){
				/* Using original simple adaptive management with perfect knowledge model */
					if( bm->dayt < (bm->TAC_trigger[fishery_id][target_day_id] + FC_period))
						step1 = (bm->dayt + 1.0 - bm->TAC_trigger[fishery_id][target_day_id]) / FC_period;
					else
						step1 = 1.0;
					EFF_scale = 1.0 - ( step1 * (1 - FC_restrict));
				} else
				/* Use assessment model output */
					EFF_scale = bm->TAC_trigger[fishery_id][triggered_scalar_id];

				/*
				if(fishery_id == midwcZL_id){
					fprintf(llogfp,"%e %s bm->TAC_trigger[target_day_i]: %e (trigger_tripped: %d), step1: %e, FC_restrict: %e, EFF_scale: %e\n",
						bm->dayt, bm->fisheryNAME[fishery_id], bm->TAC_trigger[fishery_id][target_day_id], trigger_tripped, step1, FC_restrict, EFF_scale);
				}
				*/
			} else {
				bm->TAC_trigger[fishery_id][target_day_id] = 0.0;
				EFF_scale = 1.0;
			}
		}

		if((high_trigger_tripped) && (!bm->do_assessing)){
			/* If in recovery mode let it rebuild */
			step1 = (bm->dayt + 1.0 - bm->TAC_trigger[fishery_id][target_day_id]) / FC_period;
			EFF_scale = 1.0 - ( step1 * (1 + FC_restrict));
		}

		/* If have stock-based management (flagADJUSTmanage > 0) then this EFF_scale may have a value other than 1.0
		Note that it is stored in effort_scale[fishery_id][target_tac_id] in all cases (whether adjusting
		gear, season, spatial management, effort or TACs). For gear and season this is applied below. For
		spatial management it is done in Check_For_Active_MPA. For effort it is applied in Effort_Restrict_check().
		And for TACs it is applied below at TAC_scale
		*/
		effort_scale[fishery_id][target_tac_id] = EFF_scale;

		/* Set flag so management action recorded */
		if(effort_scale[fishery_id][target_tac_id] != 1.0)
			effort_scale[fishery_id][target_message_id] = 1;

		//fprintf(llogfp, "time: %e, effort_scale[%d][0]: %e\n",
		//	bm->dayt, fishery_id, effort_scale[fishery_id][target_tac_id]);

		/* If using stock management that is sensitive to the population levels of
		endangered groups, determine if any group trips the trigger */
		FC_restrict = bm->FISHERYprms[fishery_id][FC_restrict_endangered_id];
		FC_period = bm->FISHERYprms[fishery_id][FC_endanger_period_id] + small_num;
		FC_period2 = bm->FISHERYprms[fishery_id][FC_period2_id];
		EFF_scale = 1.0;
		high_end_trigger_tripped = 1;
		pseudo_survey_trip = 0;
		if(bm->flagendangered){
			end_trigger_tripped = 0;
			for(sp=0; sp<bm->K_num_impacted_sp; sp++){
				if(bm->SP_prms[sp][spconcern_id]){
					snid = sp;
					FC_thresh = bm->SP_FISHERYprms[sp][fishery_id][FC_thresh_id];
					FC_high_thresh = bm->SP_FISHERYprms[sp][fishery_id][FC_high_thresh_id];
					startpop = bm->totinitpop[snid];
					fishnowpop = bm->totfishpop[snid];

					/* Using original simple adaptive management with perfect knowledge model */
					if(((sp < bm->K_num_fished_sp) && (bm->SP_prms[sp][assess_flag_id] < 0)) || (sp > (bm->K_num_fished_sp - 1))){
						if(fishnowpop < FC_thresh * startpop){
							end_trigger_tripped = 1;
							fprintf(llogfp,"Time: %e, endangered species %s (impacted by fishery %s) is at critical population levels (%.2f)\n",
								bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], fishnowpop / startpop);
							break;
						} else if(fishnowpop < FC_high_thresh * startpop) {
							high_end_trigger_tripped = 0;
							break;
						} else {
							if(verbose > 1)
								fprintf(llogfp,"Time: %e, endangered species %s population (impacted by fishery %s) is larger than upper reference level (%.2f)\n",
									bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], fishnowpop / startpop);
						}
						pseudo_survey_trip = 1;
					} else {
						/* Use assessment model output */
						if(bm->TAC_trigger[fishery_id][triggered_scalar_id] < 1.0 && bm->TAC_trigger[fishery_id][endanger_is_trigger_id]){
							end_trigger_tripped = 1;
							fprintf(llogfp,"Time: %e, endangered species %s (impacted by fishery %s) is at critical population levels so fishery effort impacted (%.2f)\n",
								bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], fishnowpop / startpop);
							break;
						} else if(bm->TAC_trigger[fishery_id][triggered_scalar_id] > 1.0 && bm->TAC_trigger[fishery_id][endanger_is_trigger_id]){
							if(verbose > 1)
								fprintf(llogfp,"Time: %e, endangered species %s population (impacted by fishery %s) is not endangered any more (%.2f)\n",
									bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], fishnowpop / startpop);
						} else {
							high_end_trigger_tripped = 0;
						}

					}
				}
			}
			if(end_trigger_tripped){
				bm->manageindx[fishery_id][mgmtstability_id] = 0;

				if( (bm->TAC_trigger[fishery_id][endangered_day_id] > 0.0) && (bm->dayt > (bm->TAC_trigger[fishery_id][endangered_day_id] + FC_period2)))
					bm->TAC_trigger[fishery_id][endangered_day_id] = 0.0;
				if( bm->TAC_trigger[fishery_id][endangered_day_id] == 0.0)
					bm->TAC_trigger[fishery_id][endangered_day_id] = bm->dayt;

				if(pseudo_survey_trip){
				/* Using original simple adaptive management with perfect knowledge model */
					if( bm->dayt < (bm->TAC_trigger[fishery_id][endangered_day_id] + FC_period))
						step1 = (bm->dayt - bm->TAC_trigger[fishery_id][endangered_day_id]) / FC_period;
					else
						step1 = 1.0;
					EFF_scale = 1.0 - ( step1 * (1 - FC_restrict));
				} else
				/* Use assessment model output */
					EFF_scale = bm->TAC_trigger[fishery_id][triggered_scalar_id];
			} else {
				bm->TAC_trigger[fishery_id][endangered_day_id] = 0.0;
				EFF_scale = 1.0;
			}
		}

		if((high_end_trigger_tripped) && (!bm->do_assessing)){
			/* If in recovery mode let it rebuild */
			step1 = (bm->dayt - bm->TAC_trigger[fishery_id][endangered_day_id]) / FC_period;
			EFF_scale = 1.0 - ( step1 * (1 + FC_restrict));
		}

		effort_scale[fishery_id][endangered_tac_id] = EFF_scale;
		/* Set flag so management action recorded */
		if(effort_scale[fishery_id][endangered_tac_id] != 1.0)
			effort_scale[fishery_id][endangered_message_id] = 1;

		/*if(bm->dayt > 1090 && (fishery_id == 14 || fishery_id == 13 || fishery_id == 17))
			fprintf(llogfp, "time: %e, effort_scale[%d][0]: %f, effort_scale[%d][1]: %f, trigger_tripped: %d, end_trigger_tripped: %d\n",
				bm->dayt, fishery_id, effort_scale[fishery_id][target_tac_id], fishery_id, effort_scale[fishery_id][endangered_tac_id], trigger_tripped, end_trigger_tripped);

		*/
		/* If using scenario painting (i.e. not using assessments) then set new TACs if need be */
		flagTACchange = (int)(bm->FISHERYprms[fishery_id][TACchange_id]);
		if((!bm->do_assessing) && (flagTACchange > 0)){
			bm->manageindx[fishery_id][mgmtstability_id] = 0;

		/* Check to see which scalar (one based on stock or one based on endangered groups)
			is required to calculate the new TAC adjustment */
			if( effort_scale[fishery_id][target_tac_id] < effort_scale[fishery_id][endangered_tac_id] ){
				TAC_scale = effort_scale[fishery_id][target_tac_id];
			} else
				TAC_scale = effort_scale[fishery_id][endangered_tac_id];

		/* Apply TAC adjustment to give the new TAC */
			for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
				spp_id = bm->SPid[sp];

				/* Update annual reporting and storage of old quotas */

				in_quota = bm->inQuota[fishery_id][sp];
				if(!in_quota){
					/* If not participating in the quota pool skip on */
					continue;

				}
				bm->TACamt[sp][fishery_id][old_id] = bm->TACamt[sp][fishery_id][now_id];

				/* Get forced species specific TAC scaling */
				if(flagTACchange == change_forced){
					TAC_num_changes = (int)(bm->SP_FISHERYprms[sp][fishery_id][TAC_num_changes_id]);
					if((bm->dayt >= TACchange[sp][fishery_id][0][start_id]) && (TACchange[sp][fishery_id][0][start_id] != 0)){
						for(i=0; i<TAC_num_changes; i++){
							if( bm->dayt >= TACchange[sp][fishery_id][i][start_id])
								now_change = i;
						}
						end_date = (TACchange[sp][fishery_id][now_change][start_id]
							+ TACchange[sp][fishery_id][now_change][period_id]);
						past_change = now_change - 1;
						TACmultA = TACchange[sp][fishery_id][now_change][mult_id];
						if(now_change > 0)
							TACmultB = TACchange[sp][fishery_id][past_change][mult_id];
						else
							TACmultB = 1.0;
						TACstart = TACchange[sp][fishery_id][now_change][start_id];
						TACperiod = TACchange[sp][fishery_id][now_change][period_id] + small_num;

						if( end_date < bm->dayt )
							TAC_scale = TACmultA;
						else {
							if( TACmultA > TACmultB )
								TAC_scale = TACmultB + (TACmultA - TACmultB) * (bm->dayt - TACstart) / TACperiod;
							else
								TAC_scale = TACmultB - (TACmultB - TACmultA) * (bm->dayt - TACstart) / TACperiod;
						}
						effort_scale[fishery_id][target_message_id] = 1;
					} else
						TAC_scale = 1.0;
				}

				/* Get new TAC */
				nid = bm->SPid[sp];
				//if(bm->dayt < 366 || (high_trigger_tripped && high_end_trigger_tripped))
				if(bm->dayt < 366)  // high_trigger cases handled explicitly above;
					TACorig = bm->SP_FISHERYprms[nid][fishery_id][TAC_id];
				else
					TACorig = bm->TACamt[sp][fishery_id][old_id];
				bm->TACamt[sp][fishery_id][now_id] = TACorig * TAC_scale;

				//fprintf(llogfp,"%e, %s TAC set to %e (TACorig: %e, TAC_scale: %e\n",
					//	bm->dayt, bm->spNAME[sp], bm->TACamt[sp][nf][now_id], TACorig, TAC_scale);
			}
		}

		/* Set regional TAC - can't have regional TACs or stocks for invertebrates as yet
		   FIX - allow multiple stocks and regional TACs for all groups
		*/
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(!bm->flagecon_on || bm->MultiPlanEffort){
				nid = bm->SPid[sp];

				if(bm->manage_reg){
					/* As not using stocks figure out relative biomass in each area so can put in relative proportion of TAC */
					nstock = bm->K_num_active_reg;

					for(nreg=0; nreg<bm->K_num_active_reg; nreg++){
						bm->lastreg_prop[sp][nreg] = bm->RegionalData[nid][nreg][reg_tac_id];
						bm->initreg_prop[sp][nreg] = 0.0;
					}

					for(ij=0; ij<bm->nbox; ij++){
						nreg = bm->regID[ij];
						if(bm->boxes[ij].type != BOUNDARY){
							diff = bm->wcnz - bm->boxes[ij].nz;
							for(k=0; k<bm->boxes[ij].nz; k++){
								relk = k + diff;
								for(n=0; n<ncohorts; n++){
									for(sp=0; sp<bm->K_num_vert_sp; sp++){  /* Vertebrates */
										fished_chrt = (int)(bm->SP_prms[sp][Age95pcntV_id]);
										if(fished_chrt < (bm->K_num_cohorts/2))
											fished_chrt = (bm->K_num_cohorts/2);
										flag_sp = (int)(bm->SP_prms[sp][flag_id]);

										sn = FunctGroupArray[sp].structNTracers[n];
										rn = FunctGroupArray[sp].resNTracers[n];
										den = FunctGroupArray[sp].NumsTracers[n];

										bm->initreg_prop[sp][nreg] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];
									}
								}
								for(n=0; n<aCEP_id; n++){			   /* Pelagic Invertebrates */
									pid = bm->PREYid[n];
									sid = 2*nvertsp + n;
									nid = bm->SPnid2guild[sid];
									bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
								}
								pid = bm->PREYid[PS_id];
								bm->initreg_prop[PSguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

								pid = bm->PREYid[DF_id];
								bm->initreg_prop[DFguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

								pid = bm->PREYid[PB_id];
								bm->initreg_prop[PBguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

								/* Store cephalopod from each age groups of cephalopods as a single entry */
								flag_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
								if(flag_sp){
									pid = bm->PREYid[jCEP_id];
									bm->initreg_prop[CEPguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
								}

								flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
								if(flag_sp){
									pid = bm->PREYid[aCEP_id];
									bm->initreg_prop[CEPguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
								}

								/* Store prawn from each age groups of cephalopods as a single entry */
								flag_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
								if(flag_sp){
									pid = bm->PREYid[jPWN_id];
									bm->initreg_prop[PWNguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
								}

								flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
								if(flag_sp){
									pid = bm->PREYid[aPWN_id];
									bm->initreg_prop[PWNguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
								}

								pid = bm->PREYid[DC_id];			/* Discards from fisheries */
								bm->initreg_prop[DCguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

								pid = NH3_i;			/* Water column DIN - use hardwired references as above and
													beyond dynamic numbers used for prey elsewhere in the code */
								nid = bm->DIN_id;
								bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

								pid = NO3_i;
								nid = bm->DIN_id;
								bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
							}
							for(k=0; k<bm->boxes[ij].sm.nz; k++){
								for(n=BO_id; n<BG_id; n++){			/* Benthic Invertebrates */
									pid = bm->PREYid[n];
									sid = 2*nvertsp + n;
									nid = bm->SPnid2guild[sid];
									bm->initreg_prop[nid][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
								}
								pid = bm->PREYid[BB_id];
								bm->initreg_prop[BBguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

								pid = bm->PREYid[DL_id];			/* Sediment labile detritus */
								bm->initreg_prop[DLguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

								pid = bm->PREYid[DR_id];			/* Sediment refractory detritus */
								bm->initreg_prop[DRguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

								pid = bm->PREYid[DC_id];			/* Sediment carrion */
								bm->initreg_prop[DCguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
							}
							for(n=BG_id; n<DL_id; n++){				/* Epibenthos */
								pid = bm->PREYid[n];
								sid = 2*nvertsp + n;
								nid = bm->SPnid2guild[sid];
								bm->initreg_prop[nid][nreg] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
							}
						}
					}

					regtot = 0;
					for(nreg=0; nreg<bm->K_num_active_reg; nreg++){
						regtot += bm->initreg_prop[sp][nreg];
					}
					/* Make reg_prop trully proportions */
					for(nreg=0; nreg<bm->K_num_active_reg; nreg++){
						if(bm->lastreg_prop[sp][nreg] < no_quota){		// So can have regions where no TAC used
							bm->RegionalData[nid][nreg][reg_tac_id] = bm->initreg_prop[sp][nreg] / (regtot + small_num);
						}
					}

				} else {
					nstock = (int)(bm->SP_prms[sp][numstock_id]);
					for(nreg=0; nreg<nstock; nreg++){
						/* Get regional scaling */
						for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
							bm->RegionalData[nid][nreg][reg_tac_id] += bm->stock_struct_prop[nid][chrt][nreg] / bm->K_num_cohorts;
						}
					}
				}
			} else {
				/* Dan Holland's model currently assumes US system, which this caricatures */
				Visit_Council(bm, llogfp);
			}
		}

		/* Adjust seasonal closures if need be */
		flagseasonal = (int)(bm->FISHERYprms[fishery_id][flagseasonal_id]);
		flagSEASONchange = (int)(bm->FISHERYprms[fishery_id][flagchangeseason_id]);
		fishstartday = (int)(bm->FISHERYprms[fishery_id][seasonopen_id]);
		fishendday = (int)(bm->FISHERYprms[fishery_id][seasonclose_id]);
		SEASONAL[fishery_id][0] = fishstartday;
		if(fishstartday < fishendday)
			season_length = fishendday - fishstartday;
		else
			season_length = fishendday + 364 - fishstartday;
		if(flagSEASONchange){
			/* Check to see whether the season length is changing */
			if( effort_scale[fishery_id][target_tac_id] < effort_scale[fishery_id][endangered_tac_id] ){
				SEASON_scale = effort_scale[fishery_id][target_tac_id];
			} else
				SEASON_scale = effort_scale[fishery_id][endangered_tac_id];

			if(SEASON_scale != 1.0)
				bm->manageindx[fishery_id][mgmtstability_id] = 0;

			new_length = (int)floor(ROUNDGUARD + (season_length * SEASON_scale));

			newfishendday = fishstartday + new_length;
			/* If season starts in one year and finish in the next */
			if(newfishendday > 364)
				newfishendday = newfishendday - 364;
			tempendday = oldFishEndDay[fishery_id];
			if(tempendday > 0){
				SEASONAL[fishery_id][1] = tempendday;
				oldFishEndDay[fishery_id] = newfishendday;
			} else {
			/* If season all in one year */
				SEASONAL[fishery_id][1] = newfishendday;
				oldFishEndDay[fishery_id] = 0;
			}
		} else {
			/* If it isn't just sort out whether the season starts in one
			year and finish in the next... */
			if(fishendday > 364)
				fishendday = fishendday - 364;
			tempendday = oldFishEndDay[fishery_id];
			if(tempendday > 0){
				SEASONAL[fishery_id][1] = tempendday;
				oldFishEndDay[fishery_id] = fishendday;
			} else {
			/*... or if season all in one year */
				SEASONAL[fishery_id][1] = fishendday;
				oldFishEndDay[fishery_id] = 0;
			}
		}

		/* Do gear shifts - based on stock size */
		if(bm->FISHERYprms[fishery_id][flagchangeSEL_id] == change_dynamic){
			/* To do a rapid change irrespective of the shape of the gear, actually apply it to the q per species */
			for(sp=0; sp<bm->K_num_impacted_sp; sp++){
				bm->SP_FISHERYprms[sp][fishery_id][q_id] *= effort_scale[fishery_id][target_tac_id];
			}
		}

		/* Reset notice switches */
		bm->FISHERYprms[fishery_id][closenotice_id] = 0;
	}
	return;
}

/**************************************************************************//**
 *	Annual fisheries reset
 *****************************************************************************/
void Annual_Fisheries_Reset(MSEBoxModel *bm, FILE *llogfp)
{
	int k = 0, n = 0, b = 0, nf = 0, flagspeffortmodel = 0, sp = 0, ij = 0;
	double effort_scale = 0, toteffort = 0, totcatch = 0, ann_CPUE = 0, newtoteffort = 0, reset_yrs = 0, lastEffort = 0;

	/* If aqppropriate rescale effort based on past years CPUE */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		flagspeffortmodel = (int)(bm->FISHERYprms[nf][flageffortmodel_id]);
		effort_scale = bm->FISHERYprms[nf][CPUE_effort_scale_id];

		if((flagspeffortmodel == alt_cpue_effort) || (flagspeffortmodel == alt_cpue_scale_effort)){
			/* Get annual CPUE */
			totcatch = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				if(bm->FISHERYtarget[nf][sp]){
					totcatch +=	bm->TotCumCatch[sp][nf];
				}
			}

			toteffort = 0;
			for(b=0; b<bm->nbox; b++){
				toteffort += bm->CumEffort[nf][b];
			}
			bm->TotOldCumEffort[nf] = toteffort;

			/* Convert catch to tonnes (effort already in days) */
			totcatch *= (bm->X_CN * mg_2_tonne);
			ann_CPUE = totcatch / (toteffort + small_num);

			/* Adjust effort based on CPUE - scale up or down and then dependence on
			   totOldEffort will see it filter through the fishery
			*/
			if(ann_CPUE > bm->FISHERYprms[nf][CPUE_effort_thresh_id]){
				bm->totOldEffort[nf] *= (1.0 + effort_scale);
				for(b=0; b<bm->nbox; b++){
					bm->Effort[b][nf] *= (1.0 + effort_scale);
				}
				if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
					fprintf(llogfp,"Time: %e, %s totOldEffort scaled by %e (effort_scale = %e)\n",
						bm->dayt, bm->fisheryNAME[nf], (1.0 + effort_scale), effort_scale);
				}

			}
			else {
				bm->totOldEffort[nf] *= (1.0 - effort_scale / 2.0);
				for(b=0; b<bm->nbox; b++){
					bm->Effort[b][nf] *= (1.0 - effort_scale / 2.0);
				}
				if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
					fprintf(llogfp,"Time: %e, %s totOldEffort scaled down by %e (effort_scale / 2 = %e)\n",
						bm->dayt, bm->fisheryNAME[nf], (1.0 - effort_scale / 2.0), effort_scale / 2.0);
				}

			}

			/* Check effort change isn't too radical - espeically for use with pseudo assessment code */
			newtoteffort = 0;
			for(b=0; b<bm->nbox; b++){
				newtoteffort += bm->Effort[b][nf] * 365.0 * (86400.0 / bm->dt);
				/* Need to multiply by 365 to get daily rate to approximate annual rate */
			}

			if(fabs(1 - (newtoteffort / ((1.0 - effort_scale) * toteffort))) > buffer_rounding){
				for(b=0; b<bm->nbox; b++){
					lastEffort = bm->Effort[b][nf];
					bm->Effort[b][nf] *= (((1.0 - effort_scale) * toteffort) / (newtoteffort + small_num));

					if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
						fprintf(llogfp, "Time: %e  %s in %d newEffort = %e (effort_scale: %e, toteffort: %e, newtoteffort: %e, lastEffort: %e)\n",
							bm->dayt, bm->fisheryNAME[nf], b, bm->Effort[b][nf], effort_scale, toteffort, newtoteffort, lastEffort);
					}

				}
			}

			/* Double check result of rescaling */
			newtoteffort = 0;
			for(b=0; b<bm->nbox; b++){
				newtoteffort += bm->Effort[b][nf] * 365.0 * (86400.0 / bm->dt);
			}
			if(fabs(1 - (newtoteffort / ((1.0 - effort_scale) * toteffort))) > buffer_rounding){
				fprintf(llogfp,"Time: %e - Something is wrong in annual effort adjustment for %s as oldeffort: %e, neweffort: %e but expecting %e so resetting\n",
					bm->dayt, bm->fisheryNAME[nf], toteffort, newtoteffort, ((1.0 - effort_scale) * toteffort));
				reset_yrs = bm->FISHERYprms[nf][reset_id];
				for(b=0; b<bm->nbox; b++){
					/* Need to use power representation of multiplicative decreases as if just multply decrease by reset_yrs end up with an increase */
					bm->Effort[b][nf] = bm->Effort_hdistrib[b][nf][bm->QofY] * bm->FISHERYprms[nf][EffortLevel_id] * pow((1.0 - effort_scale),reset_yrs);

					if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
						fprintf(llogfp, "Time: %e  %s in %d newEffort = %e (hdistrib: %e, EffortLevel: %e, effort_scale: %e, reset_yrs: %e)\n",
							bm->dayt, bm->fisheryNAME[nf], b, bm->Effort[b][nf], bm->Effort_hdistrib[b][nf][bm->QofY], bm->FISHERYprms[nf][EffortLevel_id], effort_scale, reset_yrs);
					}

				}
				bm->FISHERYprms[nf][reset_id]++;
			}

			if(bm->totOldEffort[nf] < 0)
				bm->totOldEffort[nf] = 0;

			for(b=0; b<bm->nbox; b++){
				fprintf(llogfp, "bm->Effort[%d][%d] = %e\n", b, nf, bm->Effort[b][nf]);
			}

			for(b=0; b<bm->nbox; b++){
				fprintf(llogfp, "bm->Effort[%d][%d] = %e\n", b, nf, bm->Effort[b][nf]);
			}

		}
	}

	/* Reset catch and cumulative statistics for the year */
	for(k=0; k<bm->K_num_impacted_sp; k++){
		for(n=0; n<bm->K_num_fisheries; n++){
			for(b=0; b<bm->nbox; b++){
				for(ij=0; ij<bm->wcnz; ij++){
					bm->Catch[b][k][n][ij] = 0.0;
					bm->CumCatch[k][n][b][ij] = 0.0;
				}
			}
		}
	}

	for(k=0; k<bm->K_num_fishedtac_sp; k++){
		for(n=0; n<bm->K_num_fisheries; n++){
			if(bm->OldCatchReset){
				bm->TotOldCumCatch[k][n] = 0; // If just do test above then will fail as will have new TAC setting in between which resets the counters
			}
			bm->TotOldCumCatch[k][n] += bm->TotCumCatch[k][n];
			if(!bm->bulkTAC)
				bm->TotOldCumCatch[k][n] = 0.0; // As not summing over years, so don't count previous years in cumulative sums
			bm->TotCumCatch[k][n] = 0.0;
			bm->TripCatch[k][n] = 0.0;			// Reset here incase economic module not on, but still want the behaviour
		}
		bm->TotCumRecCatch[k] = 0.0;
	}

	for(k=0; k<bm->K_num_fisheries; k++){
		for(b=0; b<bm->nbox; b++){
			bm->OldCumEffort[k][b] = bm->CumEffort[k][b];
			bm->CumEffort[k][b] = 0;
			bm->GhostEffort[b][k] = 0;
		}
		for(b=0; b<K_num_harvest_indx; b++){
			bm->harvestindx[k][b] = 0;
		}
	}

	for(k=0; k<bm->K_num_impacted_sp; k++){
		for(n=0; n<bm->K_num_fisheries; n++){
			for(b=0; b<bm->nbox; b++){
				bm->CumDiscards[k][n][b] = 0;
			}
			if(bm->OldCatchReset){
				bm->TotOldCumDiscards[k][n] = 0.0;
			}
			bm->TotOldCumDiscards[k][n] += bm->TotCumDiscards[k][n];
			if(!bm->bulkTAC)
				bm->TotOldCumDiscards[k][n] = 0.0; // As not summing over years, so don't count previous years in cumulative sums
			bm->TotCumDiscards[k][n] = 0.0;
		}
	}
	return;
}

