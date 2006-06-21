/************************************************************************************

   File:	atannualmanage.c
   Author:	Beth Fulton
   Created:	5/10/2005
   Purpose:	C file for fisheries and management models for south east
   Revisions: 5/10/2005 Created from the atmanage.c file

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


/******************************************************************************************
Annual management model 
*/

void Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp)
{
	int b, sp, did_printout;

	if(verbose > 0)
		printf("Annual fisheries management\n");

	/* Update year of run */
	bm->thisyear++;

	/* Report catches in log file */
	Report_Fisheries_Stats(bm, llogfp);

	/* Report on extra catch and discards and reset for the new year */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		for(b=0; b<bm->nbox; b++){
			did_printout = 0;
			if(bm->FCtsCarryOver[b][tscocatch_id][sp] > 0){
				did_printout = 1;
				fprintf(llogfp,"Time: %e, box %d %s had %e t undercatch",
					bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscocatch_id][sp] * cell_vol * bm->dt * 5.7 * 20 / 1000000000);
			}
			if(bm->FCtsCarryOver[b][tscodiscard_id][sp] > 0){
				if(did_printout)
					fprintf(llogfp," and %e t underdiscard", bm->FCtsCarryOver[b][tscodiscard_id][sp] * cell_vol * bm->dt * 5.7 * 20 / 1000000000);
				else
					fprintf(llogfp,"Time: %e, box %d %s had %e t underdiscard", bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscodiscard_id][sp] * cell_vol * bm->dt * 5.7 * 20 / 1000000000);
				did_printout = 1;
			}
			if(did_printout){
				fprintf(llogfp,"\n");
			}
			bm->FCtsCarryOver[b][tscocatch_id][sp] = 0;
			bm->FCtsCarryOver[b][tscodiscard_id][sp] = 0;
		}
		/* Reset global totals */
		bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] = 0;
		bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] = 0;
	}

	/* Report annual catch statistics */
	Report_Annual_Fisheries_Stats(bm);

	/* Reset annual catch statistics */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		CatchSum[sp][tscocatch_id] = 0;
		CatchSum[sp][tscodiscard_id] = 0;
		CatchSum[sp][tsactcatch_id] = 0;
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

/*******************************************************************************************
Routines to report the aggregate fisheries statistics to date - done on an annual basis,
as only called from Annual_Fisheries_Mgmt()
*/

void Report_Annual_Fisheries_Stats(MSEBoxModel *bm)
{
    static FILE *anncatchfp = NULL;
	static FILE *anndiscardfp = NULL;
	
	if( verbose )
		fprintf(stderr,"Writing annual catch output (instead of puting it in a logfile)\n");    
	
	/* Initialise files if necessary */
	if( !anncatchfp )
		anncatchfp = initAnnCatchFile(bm);
	if( !anndiscardfp )
		anndiscardfp = initAnnDiscardFile(bm);

	/* Write output */
	writeAnnCatch(anncatchfp,anndiscardfp,bm);	

	return;
}

FILE * initAnnCatchFile(MSEBoxModel *bm)
/* Routine to initialise catch information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp, flag_sp, spid;
	
	/** Create filename **/
	sprintf(fname,"%sCatch.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initAnnCatchFile: Can't open %s\n",fname);
    
    /** Column definitions **/
    fprintf(fid,"Time ");
	
	/* Species caught name */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}

	/* Repeat species caught name for record of actual catch in ts files */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," TsAct%s", bm->spNAME[spid]);
	}

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

FILE * initAnnDiscardFile(MSEBoxModel *bm)
/* Routine to initialise discard information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp, flag_sp, spid;
	
	/** Create filename **/
	sprintf(fname,"%sDiscard.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initAnnDiscardFile: Can't open %s\n",fname);
    
    /** Column definitions **/
    fprintf(fid,"Time ");
	
	/* Species caught name */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}
	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writeAnnCatch(FILE *fid, FILE *fid2, MSEBoxModel *bm)
{
    int sp, flag_sp, spid;

	if( verbose > 1)
		fprintf(stderr,"Write total biomass information\n");    

	/* Write time */
	fprintf(fid,"%e", bm->dayt);
	fprintf(fid2,"%e", bm->dayt);

	/* Write catch values */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %f", CatchSum[sp][tscocatch_id] * 5.7 * 20 / 1000000000);
	}

	/* Write actual catch values from ts files */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %f", CatchSum[sp][tsactcatch_id] * 5.7 * 20 / 1000000000);
	}
	fprintf(fid,"\n");

	/* Write discard values */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid2," %f", CatchSum[sp][tscodiscard_id] * 5.7 * 20 / 1000000000);
	}

	fprintf(fid2,"\n");

	return;
}

/*******************************************************************************************
A routine to report the aggregat fisheries statistics to date - called from
Check_Gape() in atecology.lib
*/
void Report_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp)
{
	int sp, spid;

	/* Report catch statistics for current year to date */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		fprintf(llogfp,"Time: %e, %s catch %e t discards %e t\n",
			bm->dayt, bm->spNAME[spid], CatchSum[sp][tscocatch_id] * 5.7 * 20 / 1000000000,	CatchSum[sp][tscodiscard_id] * 5.7 * 20 / 1000000000);
	}

}
/*******************************************************************************************
This routine implements any formal decision rules to reach final management decisions
(e.g. sets TACs here, but implemented in Apply_Annual_Fisheries_Mgmt()

FIX -- once know decision rules to implement, give option of using assessments not perfect
knowledge in management
*/
void Make_Mgmt_Decisions(MSEBoxModel *bm, FILE *llogfp)
{
	int fishery_id, sp, nid, sp_basket_mem, tier, nf, sp_max_num_fishery,
		co_TAC, co_sp, co_TYPE;
	double RBC_scale, BrefA, BrefB, Bcurr, BF_M, FrefA, Fcurr, M, Ccurr, 
		Cslope, Num_yr, CPUE_now, CPUE_start, CPUE_ratio, FTARG, RBC, 
		totTAC, TACorig, TAC_prop, TAC_scale, RBC_alloc, olddiff, newdiff,
		FC_ratio, spA_TAC, spB_TAC, expect_spB;

	/* If not using assessment model then don't bother with this step */
	if(!bm->do_assessing){
		return;
	}

	/* Initialise TAC flags */
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		bm->TAC_trigger[fishery_id][triggered_scalar_id] = 1.0;
	}

	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		nid = bm->SPid[sp];

	/* Set Basket TACs - No changes at present so skip to next species */
	/* FIX - in future make it dynamic too */
		sp_basket_mem = (int)(bm->SP_prms[nid][basketSP_id]);
		if(sp_basket_mem)
			continue;

	/** Make decisions on effort and total quota **/
	/* Use assessment model output to determine changes needed.
		Target reference point RefA is typically 40% and
		Limit reference point RefB is typically 20% 

	*/
		RBC_scale = 1.0;
		tier = (int)(bm->SP_prms[nid][tier_id]);
		BrefA = bm->targ_ref * bm->estinitpop[nid];
		BrefB = bm->lim_ref * bm->estinitpop[nid];
		Bcurr = bm->NAssess[nid][est_med_stock_id];
		BF_M = bm->NAssess[nid][est_BFM_id];
		FrefA = bm->NAssess[nid][est_FrefA_id];
		Fcurr = bm->NAssess[nid][est_Fcurr_id];
		M = bm->NAssess[nid][est_M_id];
		Ccurr = bm->NAssess[nid][est_Ccurr_id];
		Cslope = bm->NAssess[nid][est_Cslope_id];
		Num_yr = bm->NAssess[nid][est_numyr_id];
		CPUE_now = bm->NAssess[nid][est_CPUEnow_id];
		CPUE_start = bm->NAssess[nid][est_CPUEstart_id];

		switch(tier){
		case tier_orig: /* Historical TAC setting based on CPUE trend */
			CPUE_ratio = CPUE_now / CPUE_start;
			if((Cslope > 0) && (Num_yr >= bm->TAC_multiyr))
				RBC_scale = bm->prop_incTAC;
			if((Cslope < 0) && (CPUE_ratio < bm->critCPUE) && (Num_yr >= bm->TAC_multiyr))
				RBC_scale = bm->prop_decTAC;
			break;
		case tier1:		/* Tier 1 - Best quantitative assessment available */
			if(Bcurr > BrefA)
				FTARG = FrefA;
			else if((Bcurr < BrefA) && (Bcurr > BrefB))
				FTARG = FrefA * (Bcurr / (BrefB + small) - 1.0);
			else 
				FTARG = 0;
			break;
			RBC = Bcurr * (1.0 - exp(-FTARG));
		case tier2:		/* Tier 2 - Out of date or lower quality analysis */
			if(Bcurr > BF_M)
				FTARG = M;
			else if ((Bcurr < BF_M) &&  (Bcurr > BrefB))
				FTARG = M * (Bcurr / (BrefB + small) - 1.0);
			else
				FTARG = 0;
			break;
			RBC = Bcurr * (1.0 - exp(-FTARG));
		case tier3:		/* Tier 3 - Catch based */
			if(Fcurr < 0.5 * M)
				RBC = 1.2 * Ccurr;
			else if((Fcurr < 0.75 * M) && (Fcurr > 0.5 * M))
				RBC = 1.1 * Ccurr;				
			else if((Fcurr < M) && (Fcurr > 0.75 * M))
				RBC = Ccurr;
			else if((Fcurr < 1.25 * M) && (Fcurr > M))
				RBC = 0.9 * Ccurr;
			else if((Fcurr < 1.5 * M) && (Fcurr > 1.25 * M))
				RBC = 0.8 * Ccurr;
			else if((Fcurr < 2 * M) && (Fcurr > 1.5 * M))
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
			RBC = (1 + bm->RBCalpha * Cslope) * Ccurr;
			break;
		case tier5:		/* Tier 5 - ERA-like analysis only. FIX - Finish (using ecological indicators) */
			quit("No actual code for this tier yet - %s tier5", bm->spNAME[nid]);
			break;
		default:
			quit("No such management tier (%d) currently defined - species %s\n", tier, bm->spNAME[nid]);
			break;
		}


	/* Get total quota for the previous year */
		sp_max_num_fishery = bm->Fisheries_Indices[nid][tot_target_id];
		totTAC = 0;
		for(nf=0; nf<sp_max_num_fishery; nf++){
			/* Also update annual reporting and storage of old quotas */
			bm->TACamt[sp][nf][old_id] = bm->TACamt[sp][nf][now_id];

			totTAC += bm->TACamt[nid][nf][now_id];
		}

	/* If historical TAC setting then scale current TAC based on long-term CPUE trends */
		if(tier == tier_orig){
			RBC = totTAC * RBC_scale;
		}

	/* For all other tiers don't shift TAC unless sufficiently different from current TAC */
		if(fabs(RBC - totTAC) < bm->TAC_crit_change){
			continue;
		}

	/* FIX - add multi-year quotas */

	/* Set total quota changes - checking for "phased out" fisheries.
	   Then allocate across the fisheries.
	*/
		sp_max_num_fishery = bm->Fisheries_Indices[nid][tot_target_id];
		for(nf=0; nf<sp_max_num_fishery; nf++){
			TACorig = bm->TACamt[sp][nf][old_id];
			TAC_prop =TACorig * bm->phased_out[nid][nf] / totTAC;
			bm->TACamt[sp][nf][now_id] = TAC_prop * RBC;
			TAC_scale = bm->TACamt[sp][nf][now_id] / (bm->TACamt[nid][nf][old_id] + small);
			RBC_alloc += TAC_scale;

	/* Check for magnitude of TAC change */
			fishery_id = bm->Fisheries_Indices[nid][nf];
			olddiff = fabs(1.0 - bm->TAC_trigger[fishery_id][triggered_scalar_id]);
			newdiff = fabs(1.0 - TAC_scale);
			if(newdiff > olddiff)
				bm->TAC_trigger[fishery_id][triggered_scalar_id] = TAC_scale;
		}

		if(fabs(RBC_alloc - RBC) > buffer_rounding){
			/* If some fisheries phased out will need to
			   rescale here so don't under allocate in total 
			*/
			for(nf=0; nf<sp_max_num_fishery; nf++){
				bm->TACamt[sp][nf][now_id] *= RBC / (RBC_alloc + small);
			}
		}
	}

	/* Set Companion TACs */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		nid = bm->SPid[sp];

		co_TAC = (int)(bm->SP_prms[nid][coTAC_id]);
		co_sp = (int)(bm->SP_prms[nid][co_sp_id]);
		co_TYPE = (int)(bm->SP_prms[nid][coType_id]);
		sp_max_num_fishery = bm->Fisheries_Indices[nid][tot_target_id];

		for(nf=0; nf<sp_max_num_fishery; nf++){
			fishery_id = bm->Fisheries_Indices[nid][nf];
			FC_ratio = bm->SP_FISHERYprms[nid][nf][co_sp_catch_id];
			spA_TAC = bm->TACamt[nid][nf][now_id];
			spB_TAC = bm->TACamt[co_sp][nf][now_id];
			expect_spB = FC_ratio * spA_TAC;			// What expected TAC of companion to A should be

			/* Reset TACs dependent on TAC of companion group */
			switch(co_TYPE){
			case Weakest_Link:		/* Set TAC based on weakest link in the pair */
				if(spB_TAC > expect_spB){
					bm->TACamt[co_sp][nf][now_id] = expect_spB;
					bm->TAC_trigger[fishery_id][triggered_scalar_id] *= expect_spB / (spB_TAC + small);
				}
				break;
			case Strongest_link:	/* Set TAC based on strongest link in the pair */
				if(spB_TAC < expect_spB){
					bm->TACamt[co_sp][nf][now_id] = expect_spB;
					bm->TAC_trigger[fishery_id][triggered_scalar_id] *= expect_spB / (spB_TAC + small);
				}
				break;
			default:
				quit("No such companion TAC option as yet. Must chose either weakest (0) or strongest (1) link\n");

			}
		}
	}

	/* Set Regional TAC */

	/** Temporal management changes **/
	/* If on then handled in Apply_Annual_Fisheries_Mgmt()
	   by scaling the season by the same scalar as stored
	   in effort_scale.

	   FIX - In Future may want direct seasonal decisions made here.
	*/
	
	/* FIX - Put in decision model for more dynamic alternative management changes */
	/** Spatial managment changes **/
	/** Discards changed **/
	/** Gear changed - selectivity and swept area **/

	/** Update Management stability index and give TAC messages **/
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		bm->manageindx[fishery_id][mgmtstability_id]++;
		if(bm->TAC_trigger[fishery_id][triggered_scalar_id] < 1.0){
			fprintf(llogfp,"Time: %e, fishery %s has at least one TAC reduction of %e\n",
				bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], bm->TAC_trigger[fishery_id][triggered_scalar_id]); 
			bm->manageindx[fishery_id][mgmtstability_id] = 0;
		} else if(bm->TAC_trigger[fishery_id][triggered_scalar_id] > 1.0){
			fprintf(llogfp,"Time: %e, fishery %s has at least one TAC increase  of %e\n",
				bm->dayt, bm->spNAME[nid], bm->fisheryNAME[fishery_id], bm->TAC_trigger[fishery_id][triggered_scalar_id]); 
			bm->manageindx[fishery_id][mgmtstability_id] = 0;
		}
	}
	return;

}

/*******************************************************************************************
Apply annual management decisions to get final form of management for the coming year of
the model - concerned with setting TACS, dates for seasonal closures
(currently only one closure per year implemented) and spatial closures for current year

Any management associated with perfect knowledge case is calculated and implemented in here
(rather than having calculation steps in Make_Mgmt_Decisions() routine above
*/
void Apply_Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp)
{
	int fishery_id, flagmanage, k, n, b, trigger_tripped, sp, nid, sp_max_num_fishery, nf, ij,
		end_trigger_tripped, flagTACchange, flagseasonal, flagSEASONchange, fishstartday, snid,
		fishendday, season_length, new_length, high_trigger_tripped, high_end_trigger_tripped;
	double FC_restrict, FC_period, FC_period2, EFF_scale, FC_thresh, startpop, fishnowpop,
		step1, TACorig, TAC_scale, SEASON_scale, tempendday, newfishendday, FC_high_thresh;
	
	if(verbose > 0)
		printf("Annual fisheries management\n");

	/* Update year of run */
	bm->thisyear++;

	/* Make management decisions */

	/* Apply management decisions */
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		flagmanage = (int)(bm->FISHERYprms[fishery_id][flagmanage_id]);

		/* If using stock based management, determine if any group trips the trigger */
		FC_restrict = bm->FISHERYprms[fishery_id][FC_restrict_id];
		FC_period = bm->FISHERYprms[fishery_id][FC_period_id] + small;
		FC_period2 = bm->FISHERYprms[fishery_id][FC_period2_id];
		EFF_scale = 1.0;
		high_trigger_tripped = 1;
		if(flagmanage > 0){
			trigger_tripped = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				nid = bm->SPid[sp];
				snid = nid;
				
				sp_max_num_fishery = bm->Fisheries_Indices[nid][tot_target_id];

				for(nf=0; nf<sp_max_num_fishery; nf++){
					if(fishery_id == bm->Fisheries_Indices[nid][nf]){
						FC_thresh = bm->SP_FISHERYprms[nid][nf][FC_thresh_id];
						FC_high_thresh = bm->SP_FISHERYprms[nid][nf][FC_high_thresh_id];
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
								if(verbose > 1)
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
						//if(bm->dayt > 1090 && (sp == FDS_id || sp == FDD_id || sp == FDB_id || sp == FSL_id))
						//fprintf(llogfp, "time: %e, species: %d, trigger_tripped: %d, startpop: %f, fishnowpop: %f, FC_thresh: %e\n",
						//	bm->dayt, nid, trigger_tripped, startpop, fishnowpop, FC_thresh);
					}
				}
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
						step1 = (bm->dayt + 1 - bm->TAC_trigger[fishery_id][target_day_id]) / FC_period;
					else
						step1 = 1.0;
					EFF_scale = 1 - ( step1 * (1 - FC_restrict));
				} else
				/* Use assessment model output */
					EFF_scale = bm->TAC_trigger[fishery_id][triggered_scalar_id];

				//fprintf(llogfp,"bm->TAC_trigger[%d][target_day_i]: %e, step1: %e, FC_restrict: %e, EFF_scale: %e\n",
				//	fishery_id, bm->TAC_trigger[fishery_id][target_day_id], step1, FC_restrict, EFF_scale);
			} else {
				bm->TAC_trigger[fishery_id][target_day_id] = 0.0;
				EFF_scale = 1.0;
			}
		}
		effort_scale[fishery_id][target_tac_id] = EFF_scale;
		
		/* Set flag so management action recorded */
		if(effort_scale[fishery_id][target_tac_id] != 1.0)
			effort_scale[fishery_id][target_message_id] = 1;

		//fprintf(llogfp, "time: %e, effort_scale[%d][0]: %e\n",
		//	bm->dayt, fishery_id, effort_scale[fishery_id][target_tac_id]);

		/* If using stock management that is sensitive to the population levels of
		endangered groups, determine if any group trips the trigger */
		FC_restrict = bm->FISHERYprms[fishery_id][FC_restrict_endangered_id];
		FC_period = bm->FISHERYprms[fishery_id][FC_endanger_period_id] + small;
		FC_period2 = bm->FISHERYprms[fishery_id][FC_period2_id];
		EFF_scale = 1.0;
		high_end_trigger_tripped = 1;
		if(bm->flagendangered){
			end_trigger_tripped = 0;
			for(sp=0; sp<bm->K_num_impacted_sp; sp++){
				if(SP_of_Concerni[sp]){
					snid = sp;
					
					sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
					
					for(nf=0; nf<sp_max_num_fishery; nf++){
						if(fishery_id == bm->Fisheries_Indices[sp][nf]){
							FC_thresh = bm->SP_FISHERYprms[sp][nf][FC_thresh_id];
							FC_high_thresh = bm->SP_FISHERYprms[sp][nf][FC_high_thresh_id];
							startpop = bm->totinitpop[snid];
							fishnowpop = bm->totfishpop[snid];
							
							/* Using original simple adaptive management with perfect knowledge model */
							if(!bm->do_assessing){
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
				}
			}
			if(end_trigger_tripped){
				bm->manageindx[fishery_id][mgmtstability_id] = 0;

				if( (bm->TAC_trigger[fishery_id][endangered_day_id] > 0.0) && (bm->dayt > (bm->TAC_trigger[fishery_id][endangered_day_id] + FC_period2)))
					bm->TAC_trigger[fishery_id][endangered_day_id] = 0.0;
				if( bm->TAC_trigger[fishery_id][endangered_day_id] == 0.0)
					bm->TAC_trigger[fishery_id][endangered_day_id] = bm->dayt;

				if(!bm->do_assessing){
				/* Using original simple adaptive management with perfect knowledge model */
					if( bm->dayt < (bm->TAC_trigger[fishery_id][endangered_day_id] + FC_period))
						step1 = (bm->dayt - bm->TAC_trigger[fishery_id][endangered_day_id]) / FC_period;
					else
						step1 = 1.0;
					EFF_scale = 1 - ( step1 * (1 - FC_restrict));
				} else
				/* Use assessment model output */
					EFF_scale = bm->TAC_trigger[fishery_id][triggered_scalar_id];
			} else {
				bm->TAC_trigger[fishery_id][endangered_day_id] = 0.0;
				EFF_scale = 1.0;
			}
		}

		effort_scale[fishery_id][endangered_tac_id] = EFF_scale;
		/* Set flag so management action recorded */
		if(effort_scale[fishery_id][endangered_tac_id] != 1.0)
			effort_scale[fishery_id][endangered_message_id] = 1;
		
		/*if(bm->dayt > 1090 && (fishery_id == 14 || fishery_id == 13 || fishery_id == 17))
			fprintf(llogfp, "time: %e, effort_scale[%d][0]: %f, effort_scale[%d][1]: %f, trigger_tripped: %d, end_trigger_tripped: %d\n",
				bm->dayt, fishery_id, effort_scale[fishery_id][target_tac_id], fishery_id, effort_scale[fishery_id][endangered_tac_id], trigger_tripped, end_trigger_tripped);
			
		/* If using scenario painting (i.e. not using assessments) then set new TACs if need be */
		flagTACchange = (int)(bm->FISHERYprms[fishery_id][TACchange_id]);
		if(!bm->do_assessing && ((flagmanage > stock_adapt_mgmt) && flagTACchange)){
			bm->manageindx[fishery_id][mgmtstability_id] = 0;

		/* Check to see which scalar (one based on stock or one based on endangered groups)
			is required to calculate the new TAC adjustment */
			if( effort_scale[fishery_id][target_tac_id] < effort_scale[fishery_id][endangered_tac_id] ){
				TAC_scale = effort_scale[fishery_id][target_tac_id];
			} else 
				TAC_scale = effort_scale[fishery_id][endangered_tac_id];
			
		/* Apply TAC adjustment to give the new TAC - note that assuming only
			manage fished species via TACs not bycatch. For the case of pinnipeds
			as bycatch this is still OK as PIN is classified a fished species
			due to PINcull. */
			for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){ 
				/* Update annual reporting and storage of old quotas */
				bm->TACamt[sp][nf][old_id] = bm->TACamt[sp][nf][now_id];

				/* Get new TAC */
				nid = bm->SPid[sp];
				sp_max_num_fishery = bm->Fisheries_Indices[nid][tot_target_id];
				for(nf=0; nf<sp_max_num_fishery; nf++){
					if(bm->dayt < 366 || (high_trigger_tripped && high_end_trigger_tripped))
						TACorig = bm->SP_FISHERYprms[nid][nf][TAC_id];
					else
						TACorig = bm->TACamt[sp][nf][old_id];
					if(fishery_id == bm->Fisheries_Indices[nid][nf]){
						bm->TACamt[sp][nf][now_id] = TACorig * TAC_scale;
					}
				}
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

			new_length = (int)(season_length * SEASON_scale);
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
	}

	/* Reset catch and cumulative statistics for the year */
	for(k=0; k<bm->K_num_fished_sp; k++){
		for(n=0; n<tot_target_id; n++){
			for(b=0; b<bm->nbox; b++){
				for(ij=0; ij<bm->wcnz; ij++){
					bm->Catch[b][k][n][ij] = 0.0;
					bm->CumCatch[k][n][b][ij] = 0.0;
				}
			}
		}
	}

	for(k=0; k<bm->K_num_fishedtac_sp; k++){
		for(n=0; n<tot_target_id; n++){
			bm->TotCumCatch[k][n] = 0.0;
		}
	}

	for(k=0; k<bm->K_num_fisheries; k++){
		for(b=0; b<bm->nbox; b++){
			bm->CumEffort[k][b] = 0;
		}
		for(b=0; b<K_num_harvest_indx; b++){
			bm->harvestindx[k][b] = 0;
		}
	}
	
	for(k=0; k<bm->K_num_impacted_sp; k++){
		for(n=0; n<tot_target_id; n++){
			for(b=0; b<bm->nbox; b++){
				bm->CumDiscards[k][n][b] = 0;
			}
		}
	}


	bm->annual_sample = 0;

	return;
}

