/************************************************************************************

   File:	atharvest.c
   Author:	Beth Fulton
   Created:	8/8/2004
   Purpose:	C file for fisheries and management models for south east
   Revisions: 8/8/2004 Created from the semanage.c file

			  10/8/2004 moved fisheries activity staus to FisheryActive()

			  20/8/2004 Updated values such as K_num_vert_sp to reflect now a part of
			     the MSEBoxModel structure.

			  22/8/2004 replaced group specific catch, discards arrays with
			     general bm->FCcaught, bm->FCdiscard arrays

			  16/8/2005 Put	in default case for all switch statements

			  27/9/2005 Added catch and discard time series usage

			  18/2/2006 Added scalars to and tsEvalEx so that didn't get under/over
			     application of catch given different potential activity patterns 
				 (at night or in day or all the time etc). Also added CatchSum so
				 can track total catch and discards

***************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include <atlantisboxmodel.h>
#include "atharvest.h"

/***************************************************************************************
These routines are called from BioProcess() and initialise the fisheries arrays for use in
that cell or layer
*/
void  Init_Fisheries_Arrays(MSEBoxModel *bm, int ij)
{
	int k, n, sp;

	if(verbose > 1)
		printf("Initialise fisheries arrays\n");

	for(k=bm->K_num_fished_sp; k<bm->K_num_fishedtac_sp; k++){
		sp = bm->SPid[k];
		for(n=0; n<tot_target_id; n++){
			bm->TotCumCatch[k][n] += bm->Discards[ij][sp][n];
		}
	}

	for(k=0; k<bm->K_num_impacted_sp; k++){
		for(n=0; n<tot_target_id; n++){
			bm->CumDiscards[k][n][ij] = bm->Discards[ij][k][n];
			bm->Discards[ij][k][n] = 0.0;
		}
	}

	
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(n=0; n<bm->K_num_cohorts; n++){
			bm->FCcaught[sp][n] = 0.0;
			bm->FCdiscard[sp][n] = 0.0;
		}
	}

	return;
}


void  Init_Fisheries_Layer_Arrays(MSEBoxModel *bm, int ij, int nl)
{
	int k, n;

	if(verbose > 1)
		printf("Initialise fisheries arrays\n");

	for(k=0; k<bm->K_num_fished_sp; k++){
		for(n=0; n<tot_target_id; n++){
			bm->TotCumCatch[k][n] += bm->Catch[ij][k][n][nl];
			bm->CumCatch[k][n][ij][nl] += bm->Catch[ij][k][n][nl];
			bm->Catch[ij][k][n][nl] = 0.0;
		}
	}
	return;
}
/*****************************************************************************************
This array is called from the main loop after the fisheries statistics have been output.
It resets the pools so cumulative storage can be restarted. 

Assumes all ids to be reset sit within the pBox->fstat vector
*/

void refresh_FC(MSEBoxModel *bm)
{
	int b, id;

	if(verbose)
		printf("Resetting fisheries statistics\n");

			
	for(b=0; b<bm->nbox; b++){
		for(id=bm->min_fstatid; id<bm->max_fstatid+1; id++){
			bm->boxes[b].fishstat[id] = 0;
		}
	}
}

/*****************************************************************************************/

void FisheryActive(MSEBoxModel *bm, FILE *llogfp)
/*  This subroutine determines which consumer groups and fisheries are active,
light limitation prevents the primary producers from being active at night. 
A 2 indicates no preference, 1 = day, 0 = night and 3 = fishery not implemented. 
*/
{
	int nf;

	//if(verbose)
	//	fprintf(llogfp,"\n");
	
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		if((bm->FISHERYprms[nf][fisheriesflagactive_id] == 2) || (bm->flagday == bm->FISHERYprms[nf][fisheriesflagactive_id]))
			bm->FISHERYprms[nf][fisheriesactive_id] = 1;
		else
			bm->FISHERYprms[nf][fisheriesactive_id] = 0;

		//if(verbose)
		//	fprintf(llogfp,"fishery: %s, active: %d\n", bm->fisheryNAME[nf], bm->FISHERYprms[nf][fisheriesactive_id]);
	}
	
	return;
}


/******************************************************************************************
Fishing mortality for target groups (vertebrate and invertebrate. 
This subroutine works out the pressure put on the groups
impacted by fishing and then determines the numbers caught and discarded.
It incorporates fishing induced incidental mortality on fish and invertebrates.
*/
void Fishing_And_Bycatch(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SC, double RC, double NUMS, 
			 double **FishingRes, double *numsdead, double *waste, int maxdeep, int totaldeep, int nz)
{
	double FC_scale, w_on_a, li_a, li_b, step1, step2, end_date, wi, li, loadDetFC, sel1, sel2,
		addlsm, addsigma, discard_scale1, discard_scale2, discard_scale3, thresh_li,sel_temp1,
		FCillegal, FCwaste,	FCescape, Ka_escape, Kb_escape, FCtoDR, loadFFC, SPtoFC, FCvol,
		FCpressure, sel, sel_b, sel_lsm, sel_sigma, QmultA, QmultB, Qstart, Qperiod, sel_temp2,
		q_scale, q, p_fished, pop_prop, k_patchcover, fishing, age_catch, discards, Wgt, distrib_scale,
		Dens, Biom, deadnums, vertdistrib, age_discard, sumnz1, sumnz2, sel_temp, x, y, vert_scale,
		swept_area, SWEPTmultA, SWEPTmultB, SWEPTstart, SWEPTperiod, SWEPT_scale, q_pos_scale,
		age_scale_catch, loadFC, tsEvaled, tsDetFC, FCdiff, step3, active_scale, ts_dtscale,
		biomCarryOver, disCarryOver, gear_change_scale, discard_change_scale;
	int i, j, flagspescapement, flagspdiscard, spcat, k, nf, sp, sp_target_fisheries, 
		sp_fish_id, fishery_id, flagQchange, flagsphabitat, flagchangeSEL, SEL_num_changes, 
		flagchangeDISCRD, DISCRD_num_changes, Q_num_changes, now_change, sel_curve, this_stock,
		past_change, sel_curveB, stage,	age_mat, flagspfish, flagactive, diffdeep, access_thru_wc,
		layerk, flagmanage, flagchangeSWEPT, SWEPT_num_changes, fishery_dempel, sp_dempel,
		sp_stock_type, diff, relk, flagimposecatch, boxkey_id, ts_id;

	if(verbose > 1)
		printf("Fishing and Bycatch\n");
	
	loadFFC = 0.0;

	ts_dtscale = 86400 / bm->dt;  // As timeseries generating code assumes timestep of 86400 timestep
			
	FC_scale = 1.0;
	flagspfish = 1;
	access_thru_wc = 0;

	x = bm->boxes[bm->current_box].inside.x;
	y = bm->boxes[bm->current_box].inside.y;
	/* Determine local biomass for vertebrates (invertebrates assume SC entry = Biomass */
	if(guildcase < bm->K_num_vert_sp){
		Wgt = SC + RC;
		Dens = NUMS / (cell_vol + small);
		Biom = Wgt * Dens;
	} else {
		Biom = SC;
		Wgt = 1;
	}

	/* Initilise returns */
	for(i=0; i<tot_target_id-1; i++){
		for(j=0; j<4; j++)
			FishingRes[i][j] = 0.0;
	}
	*waste = 0.0;
	*numsdead = 0.0;
	
	spcat = bm->SPtoCATid[guildcase];
	li_a = bm->SP_prms[guildcase][li_a_id];
	li_b = 1 / (bm->SP_prms[guildcase][li_b_id] + small);	
	age_mat = (int)(bm->SP_prms[guildcase][age_mat_id]);
	flagspfish = (int)(bm->SP_prms[guildcase][flagfish_id]);
	access_thru_wc = (int)(bm->SP_prms[guildcase][access_thru_wc_id]);

	sp = guildcase;

	if(chrt < age_mat)
		stage = 0;
	else 
		stage = 1;
	    
	/* Convert model weight (mg AFDSW) into g wet weight and then length in cm */
	if(guildcase < bm->K_num_vert_sp){
		wi = (Wgt * k_wetdry * X_CN) / 1000;
		w_on_a = wi / (li_a + small);
		li = pow(w_on_a, li_b);

		vert_scale = bm->boxes[bm->current_box].vert_vdistrib[guildcase][stage][bm->current_layer];

	} else {
		li = 1.0;

		if(guildcase < bm->K_num_impacted_sp)
			vert_scale = bm->boxes[bm->current_box].vert_vdistrib[guildcase][stage][bm->current_layer];
		else
			vert_scale = 1.0;
	}

	sp_target_fisheries = (int)(bm->Fisheries_Indices[spcat][tot_target_id]);
	
	deadnums = 0.0;

	if(!bm->flagincidmort && !flagspfish && !bm->flagfinfish) {
		/* Nothing to actually do so stop now */
		return;
	}
	else {
		nf = 0;

		while((bm->Fisheries_Indices[spcat][nf] != No_such_fishery_id) && (nf < tot_target_id)){	
			gear_change_scale = 1.0;
			discard_change_scale = 1.0;

			/* Check for imposed catch */
			flagimposecatch = (int)(bm->SP_FISHERYprms[guildcase][nf][flagimposecatch_id]);
			if((bm->dayt < bm->SP_FISHERYprms[guildcase][nf][imposecatchstart_id]) || (bm->dayt > bm->SP_FISHERYprms[guildcase][nf][imposecatchend_id]))
				flagimposecatch = 0;

			if(flagimposecatch){
				boxkey_id = BoxKeyMap[bm->current_box][catchkey_id];

				if(guildcase >= bm->K_num_fished_sp)
					quit("%s can not have catch imposed, use another option or recode\n", bm->spNAME[guildcase]);
			}

			/* Check for use of fishing mortalities */
			//flagF = (int)(bm->SP_FISHERYprms[guildcase][nf][flagF_id]);

			/* If no incidental mortality don't continue longer than is necessary for
			targeted fishing */

			if(!bm->flagincidmort)
				if(nf == sp_target_fisheries)
					break;

			/**** Do actual fisheries calculations *******************************************/
			sp_fish_id = nf;
			fishery_id = bm->Fisheries_Indices[spcat][sp_fish_id];

			/* Check to see if fishery active in this box and at this time of day if 
			not go on to next fishery */
			flagactive = (int)(bm->FISHERYprms[fishery_id][fisheriesactive_id]);

			//if(guildcase == FVT_id)
			//	fprintf(llogfp,"\nguildcase: %s, box: %d, chrt: %d, flagactive: %d, Effort[%d][%d]: %e\n", 
			//		bm->spNAME[guildcase], bm->current_box, chrt, flagactive, bm->current_box, fishery_id, bm->Effort[bm->current_box][fishery_id]);

			if(!flagactive){
				nf++;
				continue;
			}
			
			if(!flagimposecatch && !flagF){
				/* Determine how much of the effort in the box is applied actually at this depth.
				If considering a an area that is too shallow to have all
				the water column layers present	rescale */
				diffdeep = 0;
				layerk = 0;
				if(totaldeep < maxdeep){
					diffdeep = maxdeep - totaldeep;
					sumnz1 = 0.0;
					sumnz2 = 0.0;
					for(k=0; k<nz; k++){
						layerk = k + diffdeep - 1;
						sumnz1 += Effort_vdistrib[layerk][fishery_id];
						sumnz2 += Effort_vdistrib[k][fishery_id];
					}
					if(sumnz1 < sumnz2){
						vertdistrib = Effort_vdistrib[bm->current_layer][fishery_id] / sumnz2;
					} else if(!sumnz1){
						if(bm->FISHERYprms[fishery_id][flagdempelfishery_id] && (bm->current_layer == 0)){
							vertdistrib = 1;
						} else if (!bm->FISHERYprms[fishery_id][flagdempelfishery_id] && (bm->current_layer == totaldeep - 1)){
							vertdistrib = 1;
						} else
							vertdistrib = 0;
					} else {
						layerk = bm->current_layer + diffdeep - 1;
						vertdistrib = Effort_vdistrib[layerk][fishery_id] / sumnz1;
					}
				} else 
					vertdistrib = Effort_vdistrib[bm->current_layer][fishery_id];

				/* Read total effort for the box from effort matrix and adjust for depth using 
				vertdistrib value from above. Also check if pressure is now zero, if it is skip to next
				fishery */
				FCpressure =  bm->Effort[bm->current_box][fishery_id] * vertdistrib;

				//if(guildcase == FVT_id)
				//	fprintf(llogfp,"guildcase: %s, fishery_id: %d, Effort[%d][%d]: %e, FCpressure: %e, vertdistrib: %e, current_layer: %d\n", 
				//		bm->spNAME[guildcase], fishery_id, bm->current_box, fishery_id, bm->Effort[bm->current_box][fishery_id], FCpressure, vertdistrib, bm->current_layer);			
				
				if(!FCpressure){
					nf++;
					continue;
				}

				/* Calculate selectivity - size based only applies to vertebrates not 
				the biomass pool invertebrates */
				flagchangeSEL = (int)(bm->FISHERYprms[fishery_id][flagchangeSEL_id]);
				SEL_num_changes = (int)(bm->FISHERYprms[fishery_id][SEL_num_changes_id]);
				sel_curve = (int)(bm->FISHERYprms[fishery_id][selcurve_id]);

				if( flagchangeSEL && (bm->dayt >= SELchange[fishery_id][0][start_id]) && (SELchange[fishery_id][0][start_id] != 0) ){
					for(i=0; i<SEL_num_changes; i++){
						if( bm->dayt >= SELchange[fishery_id][i][start_id])
							now_change = i;
					}
					sel_curve = (int)(SELchange[fishery_id][now_change][selcurvechange_id]);
					past_change = now_change - 1;
					if(now_change > 0)
						sel_curveB = (int)(SELchange[fishery_id][past_change][selcurvechange_id]);
					else
						sel_curveB = (int)(bm->FISHERYprms[fishery_id][selcurve_id]);
					if(sel_curve == sel_curveB){
						addlsm = SELchange[fishery_id][now_change][addlsm_id];
						addsigma = SELchange[fishery_id][now_change][addsigma_id];
					} else {
						addlsm = 0.0;
						addsigma = 0.0;
					}
				} else {
					addlsm = 0.0;
					addsigma = 0.0;
				}

				/* Make sure invertebrates restricted to constant selectivity options */
				if((guildcase >= bm->K_num_vert_sp) && (sel_curve > 1)){
					/* Scale back addlsm if necessary */
					if(addlsm != 0.0){
						switch(sel_curve)
						{
						case q_const_id: /* Group specific constant - should be nothing to do here as sel_curve > 1 */
						case q_ageconst_id:	/* Constant proportion of age class - - should be nothing to do
							here as sel_curve > 1 */
						case q_knife_id:  /* Knife edge selectivity */
							break;
						case q_logistic_id:	/* Dynamic so selectivity based on size, logistic */
							sel_b = bm->FISHERYprms[fishery_id][sel_b_id];
							sel_lsm = bm->FISHERYprms[fishery_id][sel_lsm_id];
							sel_temp = 1 / ( 1 + exp(-sel_b * (li - sel_lsm)));
							sel_b = bm->FISHERYprms[fishery_id][sel_b_id] + addsigma;
							sel_lsm = bm->FISHERYprms[fishery_id][sel_lsm_id] + addlsm;
							sel = 1 / ( 1 + exp(-sel_b * (li - sel_lsm)));
							addlsm = sel - sel_temp;
							break;
						case q_norm_id:	/* Dynamic so selectivity based on size, normal */
							sel_lsm = bm->FISHERYprms[fishery_id][sel_normlsm_id];
							sel_sigma = bm->FISHERYprms[fishery_id][sel_normsigma_id];
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
							sel_temp = exp(step2);
							sel_lsm = bm->FISHERYprms[fishery_id][sel_normlsm_id] + addlsm;
							sel_sigma = bm->FISHERYprms[fishery_id][sel_normsigma_id] + addsigma;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
							sel = exp(step2);
							addlsm = sel - sel_temp;
							break;
						case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
							sel_lsm = bm->FISHERYprms[fishery_id][sel_lognormlsm_id];
							sel_sigma = bm->FISHERYprms[fishery_id][sel_lognormsigma_id];
							sel_temp = lognorm_distrib(sel_lsm, sel_sigma, li);
							sel_lsm = bm->FISHERYprms[fishery_id][sel_lognormlsm_id] + addlsm;
							sel_sigma = bm->FISHERYprms[fishery_id][sel_lognormsigma_id] + addsigma;
							sel = lognorm_distrib(sel_lsm, sel_sigma, li);
							addlsm = sel - sel_temp;
							break;
						case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
							sel_lsm = bm->FISHERYprms[fishery_id][sel_gammalsm_id] + small;
							sel_sigma = bm->FISHERYprms[fishery_id][sel_gammasigma_id];
							step1 = sel_lsm * sel_lsm + 4 * sel_sigma * sel_sigma;
							step2 = (sqrt(step1) - sel_lsm) / 2 + small;
							sel_temp = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
							sel_lsm = bm->FISHERYprms[fishery_id][sel_gammalsm_id] + addlsm + small;
							sel_sigma = bm->FISHERYprms[fishery_id][sel_gammasigma_id] + addsigma;
							step1 = sel_lsm * sel_lsm + 4 * sel_sigma * sel_sigma;
							step2 = (sqrt(step1) - sel_lsm) / 2 + small;
							sel = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
							addlsm = sel - sel_temp;
							break;
						case q_bimodal_id:	/* Bimodal "normal" selectivity curve based on size */
							sel_lsm = bm->FISHERYprms[fishery_id][sel_bilsm1_id];
							sel_sigma = bm->FISHERYprms[fishery_id][sel_bisigma_id];
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
							sel_temp1 = exp(step2);
							sel_lsm = bm->FISHERYprms[fishery_id][sel_bilsm2_id] + addlsm;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
							sel_temp2 = exp(step2);
							sel_temp = max(sel_temp1, sel_temp2);
							sel_lsm = bm->FISHERYprms[fishery_id][sel_bilsm1_id] + addlsm;
							sel_sigma = bm->FISHERYprms[fishery_id][sel_bisigma_id] + addsigma;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
							sel1 = exp(step2);
							sel_lsm = bm->FISHERYprms[fishery_id][sel_bilsm2_id] + addlsm;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
							sel2 = exp(step2);
							sel = max(sel1, sel2);
							addlsm = sel - sel_temp;
							break;
						default:
							quit("No such selectivity curve defined (%d) - value must be between 0 and 6 currently\n", sel_curve);
							break;
						}
					}					
					/* As sel_curve entries for both case 0 and case 1 identical for all
					invertebrates except squid set sel_curve to case 1 so squid can
					have age based selectivity of necessary */
					sel_curve = 1;  
					
				}
					
				/* Make sure use logistic curve for nets interacting with large mammals */
				if(sp == WHB_id || sp == WHT_id || (sp == PIN_id && fishery_id != cullPIN_id)){
					sel_curve = 2;
				}

				switch(sel_curve)
				{
				case q_const_id:	/* Group specific constant */
					sel = bm->SP_FISHERYprms[sp][sp_fish_id][sel_id] + addlsm;
					break;
				case q_ageconst_id:	/* Constant proportion of maturity stage - also used for stages in cephalopods */
					sel = selectivity[sp][sp_fish_id][stage] + addlsm;
					break;
				case q_logistic_id:	/* Dynamic so selectivity based on size, logistic */
					sel_b = bm->FISHERYprms[fishery_id][sel_b_id] + addsigma;
					sel_lsm = bm->FISHERYprms[fishery_id][sel_lsm_id] + addlsm;
					sel = 1 / ( 1 + exp(-sel_b * (li - sel_lsm)));
					break;
				case q_norm_id:	/* Dynamic so selectivity based on size, normal */
					sel_lsm = bm->FISHERYprms[fishery_id][sel_normlsm_id] + addlsm;
					sel_sigma = bm->FISHERYprms[fishery_id][sel_normsigma_id] + addsigma;
					step1 = li - sel_lsm;
					step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
					sel = exp(step2);
					break;
				case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
					sel_lsm = bm->FISHERYprms[fishery_id][sel_lognormlsm_id] + addlsm;
					sel_sigma = bm->FISHERYprms[fishery_id][sel_lognormsigma_id] + addsigma;
					sel = lognorm_distrib(sel_lsm, sel_sigma, li);
					break;
				case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
					sel_lsm = bm->FISHERYprms[fishery_id][sel_gammalsm_id] + addlsm + small;
					sel_sigma = bm->FISHERYprms[fishery_id][sel_gammasigma_id] + addsigma;
					step1 = sel_lsm * sel_lsm + 4 * sel_sigma * sel_sigma;
					step2 = (sqrt(step1) - sel_lsm) / 2 + small;
					sel = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
					break;
				case q_knife_id: /* Knife edged */
					if(sp < CEPguild_id){
						/* For vertebrates check to see if over minimum length */
						sel_lsm = selectivity[sp][sp_fish_id][juv_id];;
						if(li < sel_lsm)
							sel = 0.0;
						else
							sel = selectivity[sp][sp_fish_id][adult_id] + addlsm;
					} else {
						/* For invertebrates assume all equally available as no size check possible */
						sel = bm->SP_FISHERYprms[sp][sp_fish_id][sel_id] + addlsm;
					}
					break;
				case q_bimodal_id:	/* Bimodal "normal" selectivity curve based on size */
					sel_lsm = bm->FISHERYprms[fishery_id][sel_bilsm1_id] + addlsm;
					sel_sigma = bm->FISHERYprms[fishery_id][sel_bisigma_id] + addsigma;
					step1 = li - sel_lsm;
					step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
					sel1 = exp(step2);
					sel_lsm = bm->FISHERYprms[fishery_id][sel_bilsm2_id] + addlsm;
					step1 = li - sel_lsm;
					step2 = - (step1 * step1) / (2 * sel_sigma * sel_sigma + small);
					sel2 = exp(step2);
					sel = max(sel1, sel2);
					break;
				default:
					quit("No such selectivity curve defined (%d) - value must be between 0 and 6 currently\n", sel_curve);
					break;
				}
				if(addlsm != 0)
					gear_change_scale *= 1 / (fabs(addlsm) + small);

				/* Ensure selecitivity is bounded between zero and one */
				if(sel > 1.0)
					sel = 1.0;
				if(sel < 0.0)
					sel = 0.0;

				/* Correct for gear selectivity and check if pressure is now zero, if it is skip to next
				fishery */
				FCpressure = FCpressure * sel;	 

				//if(guildcase == FVT_id)
				//	fprintf(llogfp,"guildcase: %s, FCpressure: %e, sel: %e, sel_curve: %d, sel[%d][%d]: %e\n", 
				//		bm->spNAME[guildcase], FCpressure, sel,	sel_curve, fishery_id, selcurve_id, bm->FISHERYprms[fishery_id][selcurve_id]);
				
				if(!FCpressure){
					nf++;
					continue;
				}
				
				/* Calculate catchability */
				flagQchange = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][flagQchange_id]);
				Q_num_changes = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][Q_num_changes_id]);
				if(flagQchange && (bm->dayt >= Qchange[spcat][sp_fish_id][0][start_id]) && (Qchange[spcat][sp_fish_id][0][start_id] != 0)){
					for(i=0; i<Q_num_changes; i++){
						if( bm->dayt >= Qchange[spcat][sp_fish_id][i][start_id])
							now_change = i;
					}
					end_date = (Qchange[spcat][sp_fish_id][now_change][start_id]
						+ Qchange[spcat][sp_fish_id][now_change][period_id]);
					past_change = now_change - 1;
					QmultA = Qchange[spcat][sp_fish_id][now_change][mult_id];
					if(now_change > 0)
						QmultB = Qchange[spcat][sp_fish_id][past_change][mult_id];
					else
						QmultB = 1.0;
					Qstart = Qchange[spcat][sp_fish_id][now_change][start_id];
					Qperiod = Qchange[spcat][sp_fish_id][now_change][period_id] + small;
					
					if( end_date < bm->dayt )
						q_scale = QmultA;
					else {
						if( QmultA > QmultB )
							q_scale = QmultB + (QmultA - QmultB) * (bm->dayt - Qstart)	/ Qperiod;
						else
							q_scale = QmultB - (QmultB - QmultA) * (bm->dayt - Qstart) / Qperiod;
					} 
				} else
					q_scale = 1.0;
				q = bm->SP_FISHERYprms[sp][sp_fish_id][q_id] * q_scale;

				/* Availability - take account of position of fishing in the water column. 
				If the gear's position doesn't match the position of the vertebrates
				then reduce the catch accordingly */
				fishery_dempel = (int)(bm->FISHERYprms[fishery_id][flagdempelfishery_id]);
				sp_dempel = (int)(bm->SP_prms[sp][flagdem_id]);
	 			if((sp_dempel != fishery_dempel) && (access_thru_wc < 1))
					q_pos_scale = k_mismatch;
				else
					q_pos_scale = 1.0;
				FCpressure = FCpressure * q_pos_scale;

				/*if(guildcase == FVT_id)
					fprintf(llogfp,"vert_dempel: %d, fishery_dempel: %d, access_thru_wc: %d, k_mismatch: %e, q_pos_scale: %e\n",
						vert_dempel, fishery_dempel, access_thru_wc, k_mismatch, q_pos_scale);

				/* Availability - take account of area fished */
				flagsphabitat = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][flaghabitat_id]);
				p_fished = p_fishi[guildcase][stage][sp_fish_id];

				switch(flagsphabitat) {
				case homog_habitat_pressure: /* Fishery and species dsitributions homogeneous, only area of
						overlap determines availability. Include catchability q in expression here
						too as can't include it serperately above as then would be double 
						accounting of it if use other flagsphabitat case (where its used inside
						the availbility calculations */	
					FCpressure = FCpressure * p_fished * q;
					break;
				case ellis_habitat_pressure: /* Use Ellis and Pantus two stage model to determine proportion of population
						fished	(as assuming habitat and fishing can be patchy) where 
						p_fished = probabiltity that trawl point is within the population's area
						k_patchcover = level of cover in the patch
						k_pattern = distribution of fishing (so 0 if Poission, -1 if uniform)
						k_patches = total number of patches per box. Currently assumed to = 2 
						   (fished and not fished) 
						pop_prop = proportion untouched by fishing (i.e. 1 - availability) */
					k_patchcover = k_cover[fishery_id][bm->current_box] / (p_fished + small);
					pop_prop = p_fished * exp(-k_patchcover * log(1 + q * k_pattern) 
						/ (k_pattern + small)) + 1 - p_fished;
					FCpressure = FCpressure * (1.0 - min(1.0, pow(pop_prop, k_patches)));
					break;
				default:
					quit("No such habitat patchiness algorithm defined (%d) - value must be between 0 and 1 currently\n", flagsphabitat);
					break;

				}

				/* Area correct the effort estimate - effort read in as number of events
				per day per box, now multiply by swept area of each event and 
				divide by area the fishery can access to get it into m-3 so matches biomass units */
				
				/* Calculate swept_area */
				flagchangeSWEPT = (int)(bm->FISHERYprms[fishery_id][flagchangeSWEPT_id]);
				SWEPT_num_changes = (int)(bm->FISHERYprms[fishery_id][SWEPT_num_changes_id]);
				swept_area = bm->FISHERYprms[fishery_id][swept_area_id];

				if( flagchangeSWEPT && (bm->dayt >= SWEPTchange[fishery_id][0][start_id]) && (SWEPTchange[fishery_id][0][start_id] != 0) ){
					for(i=0; i<SWEPT_num_changes; i++){
						if( bm->dayt >= SWEPTchange[fishery_id][i][start_id])
							now_change = i;
					}
					end_date = (SWEPTchange[fishery_id][past_change][start_id]
						+ SWEPTchange[fishery_id][past_change][period_id]);
					past_change = now_change - 1;
					SWEPTmultA = SWEPTchange[fishery_id][now_change][mult_id];
					if(now_change > 0)
						SWEPTmultB = SWEPTchange[fishery_id][past_change][mult_id];
					else
						SWEPTmultB = 1.0;
					SWEPTstart = SWEPTchange[fishery_id][past_change][start_id];
					SWEPTperiod = SWEPTchange[fishery_id][past_change][period_id] + small;
					
					if( end_date < bm->dayt )
						SWEPT_scale = SWEPTmultA;
					else {
						if( SWEPTmultA > SWEPTmultB )
							SWEPT_scale = SWEPTmultB + (SWEPTmultA - SWEPTmultB) * (bm->dayt - SWEPTstart)	/ SWEPTperiod;
						else
							SWEPT_scale = SWEPTmultB - (SWEPTmultB - SWEPTmultA) * (bm->dayt - SWEPTstart) / SWEPTperiod;
					}
				} else {
					SWEPT_scale = 1.0;
				}
				gear_change_scale *= SWEPT_scale;
				swept_area *= SWEPT_scale;

				/* Scale fishing pressure by area fished vs entire area that could be fished */
				FCvol = cell_vol * FC_hdistrib[bm->current_box][fishery_id];
				FCpressure *= swept_area / FCvol;

				/*if(guildcase == FVT_id)
					fprintf(llogfp,"guildcase: %s, q_pos_scale: %e, FCpressure: %e, q: %e, p_fished: %e, swept_area: %e\n", 
						bm->spNAME[guildcase], q_pos_scale, FCpressure, q, p_fished, swept_area);
				
				/* Check if pressure is now zero, if it is skip to next fishery */
				if(!FCpressure){
					nf++;
					continue;
				}

				/* Fisheries escapement - those fish that escape alive and so are effectively
				never caught */
				flagspescapement = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][flagescapement_id]);
				switch(flagspescapement){
				case no_escape:	/* No escapement all returns are discards and are dead */
					FCescape = 0;
					break;
				case fixed_escape:	/* Fixed proportion escape alive */
					FCescape = bm->SP_FISHERYprms[sp][sp_fish_id][p_escape_id];
					break;
				case size_escape:	/* Size based */
					Ka_escape = bm->SP_FISHERYprms[sp][sp_fish_id][Ka_escape_id];
					Kb_escape = bm->SP_FISHERYprms[sp][sp_fish_id][Kb_escape_id];
					FCescape = Ka_escape * li + Kb_escape;
					if(FCescape < 0.0)
						FCescape = 0;
					else if(FCescape > 1.0)
						FCescape = 1.0;
					break;
				default:
					quit("No such escapement option defined (%d) - value must be between 0 and 2 currently\n", flagspescapement);
					break;
				}
				FCpressure = FCpressure * (1 - FCescape);

				/* Check if pressure is now zero, if it is skip to next fishery */

				//if(guildcase == FVT_id)
				//	fprintf(llogfp,"guildcase: %s, FCpressure: %e, FCescape: %e, flagspescapement: %d\n", 
				//		bm->spNAME[guildcase], FCpressure, FCescape, flagspescapement);
				
				if(!FCpressure){
					nf++;
					continue;
				}
				
				/* Correct into seconds */
				FCpressure = FCpressure / 86400;  

				if(FCpressure > 1)
					FCpressure = 1;

				/* Fluxes to fishing */
				SPtoFC = FCpressure * Biom;

				/*if(guildcase == FVT_id)
					fprintf(llogfp,"time: %e, sp: %d, chrt: %d, fishery_id: %d, box: %d, Biom: %e, SPtoFC: %e\n", 
						bm->dayt, sp, chrt, fishery_id, bm->current_box, Biom, SPtoFC);
				*/
						
			} else if(flagimposecatch) {
				/* Assumes one time series per box - FIX generalise so checks for time series to use
				so don't have to have dummy fields in unfished boxes */

				if(boxkey_id > -1){
					FisheryTimeSeries *this_tsCatch = &bm->tsCatch[boxkey_id];
					ts_id = bm->tscatchid[spcat];

					/* Load size of catch to impose - currently assume one dump for all
					fisheries,	FIX - will need to allow for this to be fishery specific 
					(by doing (i*j + i) kind of index allocation) */
					if((sp < bm->K_num_vert_sp) || (sp == CEPguild_id) || (sp == PWNguild_id))
						age_scale_catch = bm->CatchTS_agedistrib[fishery_id][guildcase][chrt];
					else
						age_scale_catch = 1.0;

					/* If always active (vs only diurnally active) then adjust accordingly */
					if(bm->FISHERYprms[fishery_id][fisheriesflagactive_id] > 1)
						active_scale = 0.5;
					else
						active_scale = 1.0;

					/* Correct for any mismatch in model and tsgenerator dt */
					active_scale *= ts_dtscale;
					
					/* Load catch - assumed to be in mgs-1 */
					if(bm->tsCatchtype == interpolate_id)
						tsEvaled = tsEval(&this_tsCatch->ts, ts_id, bm->t);
					else
						tsEvaled = tsEvalEx(&this_tsCatch->ts, ts_id, bm->t);

					if(!bm->flagimposeglobal){
						/* Spatially explicit time series loaded so nothing to do here */
						distrib_scale = 1.0;
					} else {
						/* Global time series loaded and then corrected by current spatial distribution */
						distrib_scale = bm->targetspbiom[spcat][bm->current_box] / (bm->totbiom[sp] + small);
					}
					loadFC = distrib_scale * active_scale * vert_scale * age_scale_catch * tsEvaled / (cell_vol + small);
			
					/* 
					Store actual potential catch for records 
					*/
					CatchSum[spcat][tsactcatch_id] += tsEvaled * cell_vol * bm->dt;

					if((bm->debug == debug_fishing) && (guildcase == bm->which_check) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox)) && (bm->dayt > bm->checkstart)){
						fprintf(llogfp,"Time: %e, %s-%d (%d) box%d-%d (%d), biom: %e, histcatch: %e (totscale: %e, tsEval: %e, active_scale: %e, vert_scale: %e, age_scale_catch: %e, distrib_scale: %e)\n",
							bm->dayt, bm->spNAME[sp], chrt, bm->tscatchid[spcat], bm->current_box, bm->current_layer, boxkey_id, Biom, loadFC, (loadFC * cell_vol / (tsEvaled + small)), tsEvaled, active_scale, vert_scale, age_scale_catch, distrib_scale);
					}

					if(!first_data_done && (tsEvaled > 0)){
						fprintf(llogfp,"First hist catch data used at %e in box%d-%d on %s\n",
							bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp]);
						first_data_done = 1;
					}
					
				} else {
					if(!tsCatchwarned){
						fprintf(llogfp,"expecting imposed catch in box %d (and maybe others), but never got it - check catch timeseries definitions\n", bm->current_box);
						tsCatchwarned++;
					}
					loadFC = 0;
				}

				/* To avoid handing around a pointer set SPtoFC = loadFC here */
				SPtoFC = loadFC;
			
			}
#if 0
			} else if(flagF){
				/* Get fishing mortality */
				mFC = bm->SP_FISHERYprms[sp][sp_fish_id][mFC_id];

				/* Get scalars */
				flagmFCchange = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][flagmFCchange_id]);
				mFC_num_changes = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][mFC_num_changes_id]);
				if(flagmFCchange && (bm->dayt >= mFCchange[spcat][sp_fish_id][0][start_id]) && (mFCchange[spcat][sp_fish_id][0][start_id] != 0)){
					for(i=0; i<mFC_num_changes; i++){
						if( bm->dayt >= mFCchange[spcat][sp_fish_id][i][start_id])
							now_change = i;
					}
					end_date = (mFCchange[spcat][sp_fish_id][now_change][start_id]
						+ mFCchange[spcat][sp_fish_id][now_change][period_id]);
					past_change = now_change - 1;
					mFCmultA = mFCchange[spcat][sp_fish_id][now_change][mult_id];
					if(now_change > 0)
						mFCmultB = mFCchange[spcat][sp_fish_id][past_change][mult_id];
					else
						mFCmultB = 1.0;
					mFCstart = mFCchange[spcat][sp_fish_id][now_change][start_id];
					mFCperiod = mFCchange[spcat][sp_fish_id][now_change][period_id] + small;
					
					if( end_date < bm->dayt )
						mFC_scale = mFCmultA;
					else {
						if( mFCmultA > mFCmultB )
							mFC_scale = mFCmultB + (mFCmultA - mFCmultB) * (bm->dayt - mFCstart)	/ mFCperiod;
						else
							mFC_scale = mFCmultB - (mFCmultB - mFCmultA) * (bm->dayt - mFCstart) / mFCperiod;
					} 
				} else
					mFC_scale = 1.0;

				/* Apply fishing mortality */
				SPtoFC = mFC * mFC_scale * Biom;
			}
#endif

			/* Fisheries discarding - assumes all discards are dead */
			tsDetFC = 0;
		
			flagspdiscard = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][flagdiscard_id]);
			flagchangeDISCRD = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][flagchangeDISCRD_id]);
			DISCRD_num_changes = (int)(bm->SP_FISHERYprms[sp][sp_fish_id][DISCRD_num_changes_id]);
			if( flagchangeDISCRD && (bm->dayt >= DISCRDchange[spcat][sp_fish_id][0][start_id]) && (DISCRDchange[spcat][sp_fish_id][0][start_id] != 0) ){
				for(i=0; i<DISCRD_num_changes; i++){
					if( bm->dayt >= DISCRDchange[spcat][sp_fish_id][0][start_id])
						now_change = i;
				}
				discard_scale1 = DISCRDchange[spcat][sp_fish_id][now_change][thresh_mult_id];
				discard_scale2 = DISCRDchange[spcat][sp_fish_id][now_change][retain_mult_id];
				discard_scale3 = DISCRDchange[spcat][sp_fish_id][now_change][discard_mult_id];
			} else {
				discard_scale1 = 1.0;
				discard_scale2 = 1.0;
				discard_scale3 = 1.0;
			}
			discard_change_scale = discard_scale1 * discard_scale2 * discard_scale3;
			
			/* Discarding takes into account whether its targeted fishing or bycatch and whether 
			any is kept as byproduct */
			thresh_li = 0;
			FCillegal = 0;
			FCwaste = 0;
			switch(flagspdiscard)
			{
			case fixed_discard:	/* Fixed proportion discarded */	
				loadDetFC = bm->SP_FISHERYprms[sp][sp_fish_id][FFCDR_id] * discard_scale3;
				break;
			case fixedage_discard: /* Fixed proportion per cohort discarded */
				loadDetFC = FFCDR[spcat][sp_fish_id][chrt] * discard_scale3;
				break;
			case size_discard:	/* Size based */		
				/* Convert model weight (mg AFDSW) into g wet weight and then length in cm */
				thresh_li = bm->SP_FISHERYprms[sp][sp_fish_id][FCthreshli_id] * discard_scale1;
				FCillegal = bm->SP_FISHERYprms[sp][sp_fish_id][k_retain_id] * discard_scale2;
				FCwaste = bm->SP_FISHERYprms[sp][sp_fish_id][k_waste_id] * discard_scale3;
				if( li < thresh_li )  /* Discard under size */
					loadDetFC = (1 - FCillegal);
				else				/* Guts and other waste that are thrown overboard */
					loadDetFC = FCwaste;
				break;
			case impose_discard: /* Read from time series */
				boxkey_id = BoxKeyMap[bm->current_box][discardkey_id];

				if(discardkey_id > -1){
					FisheryTimeSeries *this_tsDiscard = &bm->tsDiscard[boxkey_id];
					ts_id = bm->tsdiscardid[spcat];

					/* Load size of discards to impose - currently assume one dump for all
					fisheries,	FIX - will need to allow for this to be fishery specific 
					(by doing (i*j + i) kind of index allocation) */
					if((sp < bm->K_num_vert_sp) || (sp == CEPguild_id) || (sp == PWNguild_id))
						age_scale_catch = bm->DiscardTS_agedistrib[fishery_id][guildcase][chrt];
					else
						age_scale_catch = 1.0;
					
					/* If always active (vs only diurnally active) then adjust accordingly */
					if(bm->FISHERYprms[fishery_id][fisheriesflagactive_id] == 2)
						active_scale = 0.5;
					else
						active_scale = 1.0;
					
					/* Correct for any mismatch in model and tsgenerator dt */
					active_scale *= ts_dtscale;
					
					/* Load total discards - assumed to be in mgs-1 */
					if(bm->tsDiscardtype == interpolate_id)
						tsEvaled = tsEval(&this_tsDiscard->ts, ts_id, bm->t);
					else
						tsEvaled = tsEvalEx(&this_tsDiscard->ts, ts_id, bm->t);
					tsDetFC = active_scale * vert_scale * age_scale_catch * tsEvaled / (cell_vol + small);
					loadDetFC = tsDetFC / (tsDetFC + loadFC);
				} else {
					if(!tsDiscardwarned){
						fprintf(llogfp,"expecting imposed catch in box %d (and maybe others), but never got it - check catch timeseries definitions\n", bm->current_box);
						tsDiscardwarned++;
					}
					loadDetFC = 0;
				}
				break;
			case depend_discard: /* Dependent on catch of other groups - typically used
						in conjunction with forced catch time series */

				/* Load size of discards to impose - currently assume one dump for all
				fisheries,	FIX - will need to allow for this to be fishery specific 
				(by doing (i*j + i) kind of index allocation) */
				if((sp < bm->K_num_vert_sp) || (sp == CEPguild_id) || (sp == PWNguild_id))
					age_scale_catch = bm->DiscardTS_agedistrib[nf][guildcase][chrt];
				else
					age_scale_catch = 1.0;
				
				/* If always active (vs only diurnally active) then adjust accordingly 
				- should really be whether active fisheries (i.e. target species to be
				checked has fishery that is dirunal or not, but for now this will do
				as all catch in time series grouped per species so aggregate answers
				are fine so long as take account of activity of "bycatch species fishery"
				doing the calling here - i.e. if it calls twice then must halve the result */
				if(bm->FISHERYprms[fishery_id][fisheriesflagactive_id] == 2)
					active_scale = 0.5;
				else
					active_scale = 1.0;
						
				loadDetFC = 0;
				for(i=0; i<bm->K_num_fished_sp; i++){
					if(bm->FCcocatch[spcat][i] > 0){	
						if(boxkey_id > -1){
							FisheryTimeSeries *this_tsCatch = &bm->tsCatch[boxkey_id];
							ts_id = bm->tscatchid[i];

							/* Load catch of target species - assumed to be in mgs-1 */
							if(bm->tsCatchtype == interpolate_id)
								tsEvaled = tsEval(&this_tsCatch->ts, ts_id, bm->t);
							else
								tsEvaled = tsEvalEx(&this_tsCatch->ts, ts_id, bm->t);

							if(!bm->flagimposeglobal){
								/* Spatially explicit time series loaded so nothing to do here */
								distrib_scale = 1.0;
							} else {
								/* Global time series loaded and then corrected by current spatial distribution */
								distrib_scale = bm->targetspbiom[i][bm->current_box] / (bm->totbiom[i] + small);
							}

							loadDetFC += bm->FCcocatch[spcat][i] * distrib_scale * active_scale * age_scale_catch * vert_scale * tsEvaled / (cell_vol + small);
						}
					}
				}
				break;
						
			default:
				quit("No such discard option defined (%d) - value must be between 0 and 2 currently\n", flagspdiscard);
				break;
			}

			/* If using TAC and exceed TAC for the species then dump all of the catch as
			discards */
			flagmanage = (int)(bm->FISHERYprms[fishery_id][flagmanage_id]);
			/* Identify the stock under consideration */
			if(sp > bm->K_num_vert_sp - 1){
				/* No stock structure for invert stocks yet */
				this_stock = 0;
			} else {
				/* Vertebrates can have stock structure */
				sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
				diff = bm->wcnz - bm->boxes[bm->current_box].nz;
				relk = bm->current_layer + diff;
				switch(sp_stock_type){
				case horiz_only:
					this_stock = bm->stock_struct[bm->current_box][sp] - 1;
					break;
				case vert_only:
					this_stock = bm->v_stock_struct[relk][sp] - 1;
					break;
				case mixed_stock:
					this_stock = (bm->stock_struct[bm->current_box][sp] - 1) + 
						(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
					break;
				default:
					quit("No such stock structure case (%d) defined. Recode\n");
					break;
				}
			}

			if(flagmanage > 1){
				if(spcat < bm->K_num_fishedtac_sp){
					if(bm->TAC_over[spcat][sp_fish_id][this_stock])
						loadDetFC = 1.0;
				}
			}

			/* Check no discarding more than caught or sucking more in (negative) */
			loadDetFC = min(1.0,max(0.0,loadDetFC));

			/* If loaded catch from time series calculate total initial catch (landed and discards) */
			if(flagimposecatch){
				if(flagspdiscard == impose_discard){
					SPtoFC = loadFC + tsDetFC;
				} else {
					SPtoFC = loadFC / (1 - loadDetFC + small);
				}

				/* Check whether enough biomass present to be caught and discarded */
				if(SPtoFC > Biom){
					/* Catch vs Available Biomass */
					if(loadFC > Biom){
						FCdiff = loadFC - Biom;
						bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] += FCdiff;
						bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] += loadDetFC * SPtoFC;
						bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] += FCdiff;
						bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] += loadDetFC * SPtoFC;

						if((sp == bm->which_check) && (bm->debug == debug_fishing)){
							fprintf(llogfp, "Time: %e, %s-%d box%d reset loadDetFC = 0, cOver %e catch (now %e) %e discards (now %e)\n",
								bm->dayt, bm->spNAME[sp], chrt, bm->current_box, FCdiff, bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat], loadDetFC * SPtoFC, bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat]);
						}

						/* All available biomass is caught */
						SPtoFC = Biom;
						/* No discards possible */
						loadDetFC = 0.0;

					} else {
					/* Sufficient Biomass for Catch, but too much discards */
						FCdiff = SPtoFC - Biom;
						bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] += FCdiff;
						bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] += FCdiff;
						
						/* Reset discards */
						step1 = loadDetFC * SPtoFC - FCdiff;
						SPtoFC = Biom;
						loadDetFC = step1 / (SPtoFC + small);

						if((sp == bm->which_check) && (bm->debug == debug_fishing)){
							fprintf(llogfp, "Time: %e, %s-%d box%d reducing loadDetFC to %e, cOver %e discards (now %e)\n",
								bm->dayt, bm->spNAME[sp], chrt, bm->current_box, loadDetFC, FCdiff, bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat]);
						}

					}
				}

				/* Check to see whether there is any carry over to deal with */
				if(bm->flagimposeglobal){
					biomCarryOver = bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat];
					disCarryOver = bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat];
				} else {
					biomCarryOver = bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat];
					disCarryOver = bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat];
				}

				if(biomCarryOver > 0){
					step1 = Biom - SPtoFC;

					if((sp == bm->which_check) && (bm->debug == debug_fishing)){
						fprintf(llogfp,"Time %e %s-%d box%d %e catch to catchup from spare %e biom\n",
							bm->dayt, bm->spNAME[sp], chrt, bm->current_box, biomCarryOver, step1);
					}

					/* Can only take etxra if there is anything to take in the first place */
					if(step1 > 0){
						/* More extra catch than available biomass */
						if(biomCarryOver > step1){
							/* Calculate the amount of extra that can be soaked up
							by the available biomass */
							loadFC += step1;
							step2 = loadDetFC * SPtoFC;
							SPtoFC += step1;
							loadDetFC = step2 / (SPtoFC + small);	
							/* Reset stored values of extra catch */
							bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] -= step1;
							bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] -= step1;

							/* Reset values */
							if(bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] < 0)
								bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] = 0;
							if(bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] < 0)
								bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;

							if((sp == bm->which_check) && (bm->debug == debug_fishing)){
								fprintf(llogfp, "Time %e %s-%d box%d caught up %e catch (cOver now %e gcOver: %e)\n",
									bm->dayt, bm->spNAME[sp], chrt, bm->current_box, step1, bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat], bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat]);
							}
						} else {
						/* Enough available biomass to soak up all extra catch */
							/* Calculate amount leftover for extra discards */
							step2 = step1 - biomCarryOver;
							/* Reset catch and discard amounts*/
							loadFC += biomCarryOver;
							step3 = min(disCarryOver, step2);
							tsDetFC += step3;
							step1 = loadDetFC * SPtoFC + step3;
							SPtoFC += biomCarryOver + step3;
							loadDetFC = step1 / (SPtoFC + small);	

							/* Reset stored values of extra catch and discards */
							bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] -= biomCarryOver;
							bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] -= biomCarryOver;
							bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] -= disCarryOver;
							bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] -= disCarryOver;

							if((sp == bm->which_check) && (bm->debug == debug_fishing)){
								fprintf(llogfp, "Time %e %s-%d box%d caught up %e catch (cOver now %e and gcOver: %e) and %e discards (now %e and %e)\n",
									bm->dayt, bm->spNAME[sp], chrt, bm->current_box, biomCarryOver, bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat], bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat], step3, bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat], bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat]);
							}
							
							/* Reset values */
							if(bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] < 0)
								bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] = 0;
							if(bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] < 0)
								bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;
							if(bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] < 0)
								bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] = 0;
							if(bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] < 0)
								bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] = 0;

						}
					}
				}
			}

			/* Calculate total discards */
			FCtoDR = loadDetFC * SPtoFC;

			*waste += FCtoDR;

			/* Total landed catch */
			fishing = SPtoFC - FCtoDR;
			if(fishing < 0.0)
				fishing = 0.0;

			/* Biomass discarded */
			discards = FCtoDR;
			if(discards < 0.0)
				discards = 0.0;

			/* Numbers caught and discarded (for age frequency of catch) */
			age_catch = fishing / Wgt;
			age_discard = discards / Wgt;
			
			/* Number of dead */
			deadnums += SPtoFC * cell_vol / Wgt;
			
			/* Assign results */
			FishingRes[nf][Catch_result_id] = fishing;
			FishingRes[nf][CatchAtAge_result_id] = age_catch;
			FishingRes[nf][Discards_result_id] = discards;
			FishingRes[nf][DiscardsAtAge_result_id] = age_discard;
			CatchSum[spcat][tscocatch_id] += fishing * cell_vol * bm->dt;
			CatchSum[spcat][tscodiscard_id] += discards * cell_vol * bm->dt;

			if((bm->debug == debug_fishing) && (guildcase == bm->which_check) && (bm->current_box == bm->checkbox) && (bm->dayt > bm->checkstart)){
				fprintf(llogfp,"time: %e, sp: %s, chrt: %d, fishery_id: %s, box: %d-%d, Catchsum: %e, DiscardSum: %e, fishres: %e, SPtoFC: %e, Wgt: %e, cell_vol: %e, fishing: %e, discards: %e, Effort[%d][%d]: %e, sel: %e, p_fished: %e, q: %e, FCvol: %e, FCescape: %e\n", 
					bm->dayt, bm->spNAME[sp], chrt, bm->fisheryNAME[fishery_id], bm->current_box, bm->current_layer, CatchSum[spcat][tscocatch_id], CatchSum[spcat][tscodiscard_id], FishingRes[nf][Catch_result_id], SPtoFC, Wgt, cell_vol, fishing, discards, bm->current_box, fishery_id, bm->Effort[bm->current_box][fishery_id], sel, p_fished, q, FCvol, FCescape);
			}
			
			/**
			if(guildcase == PIN_id && fishery_id == cullPIN_id)
				fprintf(llogfp,"time: %e, sp: %d, chrt: %d, fishery_id: %d, box: %d, propSPtoFC: %e\n", 
					bm->dayt, sp, chrt, fishery_id, bm->current_box, SPtoFC/Biom);
		
			/* Update fisheries performance indices */
			bm->harvestindx[fishery_id][avg_sze_id] += fishing;
			bm->harvestindx[fishery_id][tot_num_caught_id] += age_catch;
			if(!bm->harvestindx[fishery_id][checkdone_id]){
				bm->harvestindx[fishery_id][gearchange_id] += gear_change_scale;
				bm->harvestindx[fishery_id][discardchange_id] += discard_change_scale;
				bm->harvestindx[fishery_id][checkdone_id]++;
			}
			/* Iterate counter */
			nf++;
		}

		/* Return total number dead */
		*numsdead = deadnums;

		//if(sp == FPL_id || sp == FVS_id)
		//	fprintf(llogfp,"time: %e, sp: %d, numsdead: %e, deadnums: %e\n", bm->dayt, sp, *numsdead, deadnums);
	}

	//if(sp == FPL_id || sp == FVS_id)
	//	fprintf(llogfp,"time: %e, sp: %d, numsdead in the end: %e\n", bm->dayt, sp, *numsdead);

	return;

}

 
/******************************************************************************************
Potential total area effected by fishing.
*/
void Basic_Habitat_Overlap(MSEBoxModel *bm, int b)
{
	int sp_fish_id, stage, nf, sp_likeREEF, sp_likeFLAT, sp_likeCANYON,
		FC_likeREEF, FC_likeFLAT, FC_likeCANYON, sp, fishery_id,
		check1, check2, check3, check4, sp_likeSOFT, FC_likeSOFT;
	double prop_reef, prop_flat, prop_soft, prop_canyon, prop_access;
	
	if(verbose > 1)
		printf("Determine basic habitat overlap\n");

	/* Determine area of each box available to each fishery as trawlable ground */
	for(sp=0; sp<bm->K_num_fisheries; sp++){
		/* Fisheries' habitat preferences */
		FC_likeREEF = bm->FC_HABITATlike[sp][REEFcover_id];
		FC_likeFLAT = bm->FC_HABITATlike[sp][FLATcover_id];
		FC_likeSOFT = bm->FC_HABITATlike[sp][SOFTcover_id];
		FC_likeCANYON = bm->FC_HABITATlike[sp][CANYONcover_id];

		/* Determine area of cell covered by the habitat types */
		prop_reef = bm->coveramt[REEFcover_id][b];
		prop_flat = bm->coveramt[FLATcover_id][b];
		prop_soft = bm->coveramt[SOFTcover_id][b];
		prop_canyon = bm->coveramt[CANYONcover_id][b];

		prop_access = 0.0;
		if(FC_likeREEF) 
			prop_access += prop_reef;
		if(FC_likeFLAT)
			prop_access += prop_flat;
		if(FC_likeSOFT)
			prop_access += prop_soft;
		if(FC_likeCANYON)
			prop_access += prop_canyon;

		if(prop_access > 1.0)
			prop_access = 1.0;

		FC_hdistrib[b][sp] = prop_access;
	}

	/* Determine relative area in common with each species */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++)
		for(sp_fish_id=0; sp_fish_id<tot_target_id; sp_fish_id++)
			for(stage=0; stage<2; stage++)
				p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;

	for(sp=0; sp<Not_fished_id; sp++){		
		nf = 0;
		while((bm->Fisheries_Indices[sp][nf] != No_such_fishery_id) && (nf < 6)){	
			for(stage=0; stage<2; stage++){
				sp_fish_id = nf;
				fishery_id = bm->Fisheries_Indices[sp][sp_fish_id];

				/* Group's habitat preferences */
				sp_likeREEF = bm->HABITATlike[sp][stage][REEFcover_id];
				sp_likeFLAT = bm->HABITATlike[sp][stage][FLATcover_id];
				sp_likeSOFT = bm->HABITATlike[sp][stage][SOFTcover_id];
				sp_likeCANYON = bm->HABITATlike[sp][stage][CANYONcover_id];

				/* Fisheries' habitat preferences */
				FC_likeREEF = bm->FC_HABITATlike[fishery_id][REEFcover_id];
				FC_likeFLAT = bm->FC_HABITATlike[fishery_id][FLATcover_id];
				FC_likeSOFT = bm->FC_HABITATlike[fishery_id][SOFTcover_id];
				FC_likeCANYON = bm->FC_HABITATlike[fishery_id][CANYONcover_id];

				/* Compare preferences */
				/* Both the group and the fishery operate over reefs */
				if(sp_likeREEF && FC_likeREEF)
					check1 = 1;
				else
					check1 = 0;

				/* Both the group and the fishery operate over flat ground */
				if(sp_likeFLAT && FC_likeFLAT)
					check2 = 1;
				else
					check2 = 0;

				if(sp_likeSOFT && FC_likeSOFT)
					check3 = 1;
				else
					check3 = 0;

				/* Both the group and the fishery aggregate on canyons */
				if(sp_likeCANYON && FC_likeCANYON)
					check4 = 1;
				else
					check4 = 0;

				/* Both the group and the fishery operate over soft ground */
				/* Determine Overlap */
				if(check1){ /* Both on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						}	
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[REEFcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						}
					}
				} else if(sp_likeREEF){ /* Not conincident because fishery not on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = (bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						}	
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					}
				} else if(FC_likeREEF){ /* Not conincident because fish not on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						}	
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					}
				} else { /* Neither on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[FLATcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						}	
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][sp_fish_id] = 0.0;
							}
						}
					}
				}		
			}	
			nf++;
		}	
	}	

	
	return;
}

/******************************************************************************************
Adjust total area effected by fishing to reflect changes in actual area fished. 
*/
void Update_Habitat_Overlap(MSEBoxModel *bm, int b)
{
	double end_date, PmultA, PmultB, Pstart, Pperiod, P_scale, P_orig, newP;
	int nf, fishery_id, flagchangeP, P_num_changes, now_change, past_change, sp, stage, i,
		sp_fish_id;

	if(verbose > 1)
		printf("Updating habitat overlap information\n");

	for(sp=0; sp<Not_fished_id; sp++){
		if(sp != 19){
			nf = 0;
			while((bm->Fisheries_Indices[sp][nf] != No_such_fishery_id) && (nf < 6)){	
				sp_fish_id = nf;

				fishery_id = bm->Fisheries_Indices[sp][sp_fish_id];
				flagchangeP = (int)(bm->FISHERYprms[fishery_id][flagchangeP_id]);
				P_num_changes = (int)(bm->FISHERYprms[fishery_id][P_num_changes_id]);

				for(stage=0; stage<2; stage++){		
					/* If changing fishing spatial extent through time (gradual change). 
					Note don't need to correct end_date to seconds here as bm->dayt
					in days too */

					if( flagchangeP && (bm->dayt >= Pchange[fishery_id][0][start_id]) && (Pchange[fishery_id][0][start_id] != 0) ){
						for(i=0; i<P_num_changes; i++){
							if( bm->dayt >= Pchange[fishery_id][i][start_id])
								now_change = i;
						}
						end_date = (Pchange[fishery_id][now_change][start_id]
							+ Pchange[fishery_id][now_change][period_id]);
						past_change = now_change - 1;
						PmultA = Pchange[fishery_id][now_change][mult_id];
						if(now_change > 0)
							PmultB = Pchange[fishery_id][past_change][mult_id];
						else
							PmultB = 1.0;
						Pstart = Pchange[fishery_id][now_change][start_id];
						Pperiod = Pchange[fishery_id][now_change][period_id] + small;
						if( end_date < bm->dayt ){
							P_scale = PmultA;
						} else {
							if( PmultA > PmultB )
								P_scale = PmultB + (PmultA - PmultB) * (bm->dayt - Pstart)
									/ Pperiod;
							else
								P_scale = PmultB - (PmultB - PmultA) * (bm->dayt - Pstart)
									/ Pperiod;
						} 
					} else
						P_scale = 1.0;

					P_orig = p_fish_origi[b][sp][stage][sp_fish_id];
					newP = P_scale * P_orig;

					if(newP < 0.0)
						newP = 0.0;

					/* Is allowed to be > 1.0 as can represent concentration of fish and
					boats at aggregation sites (e.g. canyons) */
					p_fishi[sp][stage][sp_fish_id] = newP;
				}
				nf++;
			}
		}
	}

	return;
}

