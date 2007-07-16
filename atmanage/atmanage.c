/************************************************************************************

   File:	atmanage.c
   Author:	Beth Fulton
   Created:	8/8/2004
   Purpose:	C file for fisheries and management models for south east
   Revisions: 8/8/2004 Created from the semanage.c file

			  13/8/2004 Counters such as TofY updated to reflect now part of MSEBoxModel
			     structure

			  16/8/2005 Put in default case for all switch statements

			  20/8/2005 Moved each step in management calculations into its own routine
			     (for clarity as details are growing beyond manageable levels for a 
				 single routine).

			  24/8/2005 Modified handling MPAs so can have unlimited number that can
			     change through time. Entire list is stored in MPAlist and brought over
				 to current MPA array as required through time

			  27/9/2005 Added effort time series usage

******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"

/******************************************************************************************
bm->Effort and management model - this is run at each model timestep to determine what is the
current appropriate level of effort for each box for each fishery. Annual management options 
are carried out in Annual_Fisheries_Mgmt()

*/
void Total_effort(MSEBoxModel *bm, FILE *llogfp)
{
	double EFF_scale1, EFF_scale2, EFF_scale3, EFF_scale4, FCpressure, 
		orig_FCpressure, fish_infringe, FCdisplaced, prop_pop_fish, cell_vol, 
		FC_likeREEF, FC_likeFLAT, FC_likeSOFT, FC_dempel, reef_area,
		flat_area, soft_area, otherFC_likeREEF, otherFC_likeFLAT, totconflict,
		otherFC_likeSOFT, otherFC_dempel, dempel_match, K_GearConflict,
		conflict_contrib;
	int ij, k, sp, catid, nf, flagspeffortmodel, fishery_id, do_debug,
		trigger_tripped, nid, flagmanage, end_trigger_tripped, diff, relk,
		new_fish_loc, nstock, sp_stock_type, crunch_id, do_debug_nf;
	int ncells = bm->nbox;
	double  record_period = (bm->t - (bm->tfishout - bm->toutfinc)) + 1;
	
	if(bm->debug == debug_effort){
		fprintf(llogfp,"time: %e record_period: %e, t: %e, tfishout: %e, toutfinc: %e\n",
			bm->dayt, record_period, bm->t, bm->tfishout, bm->toutfinc);
		do_debug = 1;
	} else
		do_debug = 0;

	if(verbose > 1)
		printf("Determine total effort\n");
		
	/* Initialise local arrays */
	for(sp=0; sp<bm->K_num_fisheries; sp++){
		bm->harvestindx[sp][checkdone_id] = 0;
		for(ij=0; ij<ncells; ij++){
			bm->CumEffort[sp][ij] += bm->Effort[ij][sp];
			bm->OldEffort[ij][sp] = bm->Effort[ij][sp];
			bm->totOldEffort[sp] += bm->OldEffort[ij][sp];
			bm->Effort[ij][sp] = 0.0;
			/* Once a day update CPUE tracker so that don't give up fishing
			because didn't find	anything for half a day */
			if(bm->flagday)
				bm->TempCPUE[ij][sp] = 0.0;

			if(do_debug && (sp == bm->which_fleet)){
				fprintf(llogfp,"Time: %e, %s-%d, effort: %e (oldeffort: %e with totOldEffort: %e)\n", 
					bm->dayt, bm->fisheryNAME[sp], ij, bm->Effort[ij][sp], bm->OldEffort[ij][sp], bm->totOldEffort[sp]);
			}


		}
		scale_effort[sp] = 0;
		/* As for bm->TempCPUE, only update bm->totCPUE once per day so that don't
		give up fishing because didn't find	anything for half a day */
		if(bm->flagday)
			bm->totCPUE[sp] = 0;
	}

	for(sp=0; sp<bm->K_num_fishedtac_sp; sp++)
		for(ij=0; ij<bm->K_num_fisheries; ij++)
			for(k=0; k<bm->K_num_basket; k++)
				bm->TAC_over[ij][sp][k] = 0;

	/* Find distribution of catch across regions (for regional TAC based management).*/
	for(sp=0; sp<bm->K_num_fished_sp; sp++){	
		nid = bm->SPid[sp];
		sp_stock_type = (int)(bm->SP_prms[nid][stockstruct_type_id]);		
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			for(ij=0; ij<bm->nbox; ij++){
				if(bm->boxes[ij].type != BOUNDARY){
					diff = bm->wcnz - bm->boxes[ij].nz;
					for(k=0; k<bm->boxes[ij].nz; k++){
						/* Identify appropriate stock */

						if(!bm->flagecon_on || bm->MultiPlanEffort){
							/* Base model - regional management areas match stocks */
							relk = k + diff;

							if(sp > bm->K_num_vert_sp - 1){
								/* No stock structure for invert stocks yet */
								nstock = 0;
							} else {
								switch(sp_stock_type){
								case horiz_only:
									nstock = bm->stock_struct[ij][sp] - 1;
									break;
								case vert_only:
									nstock = bm->v_stock_struct[relk][sp] - 1;
									break;
								case mixed_stock:
									nstock = (bm->stock_struct[ij][sp] - 1) + 
										(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
									break;
								default:
									quit("No such stock structure case (%d) defined. Recode\n");
									break;
								}
							}
						} else {
							/* Dan Holland's model where regional management areas needn't match stocks and is
							   assume constant over all stocks.
							   The id name nstock used as name of id here as that's the id used from base model,
							   but actual value passed is the region id
							*/
							nstock = bm->regID[ij];
						}
						bm->RegionalData[sp][nstock][reg_catch_id] = bm->CumCatch[sp][nf][ij][k] / (bm->TotCumCatch[sp][nf] + small);
					}
				}
			}
		}
	}

	/* Find average CPUE for each box over the last fisheries recording period
	(becasue catch is cumulative you can't just divide the total catch recorded
	for the square by the effort from yesterday. As a first pass, reduce catch from
	yesterday to average catch from the period and then divide by the effort from 
	yesterday.
	NOTE: that CPUE for recreational fishing will be very overstated
	as catch is lumped for inverts, pelagics, demersals, but is counted for each
	component species. This was done for ease of computation and will be ok so long
	as dynamic effort allocation is NOT used for the recreational fishing. A warning
	to this effect has been added to the model initialisation code. */
	
	if(do_debug && (bm->which_fleet < No_such_fishery_id)){
		fprintf(llogfp, "Time: %e, %s totCPUE starts %e\n",
			bm->dayt, bm->fisheryNAME[bm->which_fleet], bm->totCPUE[bm->which_fleet]);
	}

	/* Update Port population if not using dynamic economic drivers */
	if(bm->flagForceRec)
		UpdatePortPopulation(bm, llogfp);

	for(ij=0; ij<bm->nbox; ij++){
		if(bm->boxes[ij].type != BOUNDARY){
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				nid = bm->SPid[sp];
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					catid = catchind[sp][nf];

					if(!bm->totOldEffort[nf])
						bm->TempCPUE[ij][nf] = 0.0;
					else {
						for(k=0; k<bm->boxes[ij].nz; k++){	
							cell_vol = bm->boxes[ij].area * bm->boxes[ij].dz[k];
							bm->TempCPUE[ij][nf] += ((bm->boxes[ij].fishstat[catid] / cell_vol)
								/ record_period) / (bm->OldEffort[ij][nf] + small);

							if(do_debug && (bm->which_fleet == nf)){
								fprintf(llogfp, "Time: %e, sp: %s %s tempCPUE-%d in %d = %e catch[%d]: %e, cell_vol: %e, record_period: %e, OldEffort: %e\n",
									bm->dayt, bm->spNAME[sp], bm->fisheryNAME[nf], ij, k, bm->TempCPUE[ij][nf], catid, bm->boxes[ij].fishstat[catid], cell_vol, record_period, bm->OldEffort[ij][nf]);
							}
						}
					}

					if(do_debug && (bm->which_fleet == nf)){
						fprintf(llogfp, "Time: %e, %s tempCPUE-%d: %e\n",
							bm->dayt, bm->fisheryNAME[nf], ij, bm->TempCPUE[ij][nf]);
					}
				}
			}

			for(k=0; k<bm->K_num_fisheries; k++){
				bm->totCPUE[k] += bm->TempCPUE[ij][k];

				if(do_debug && (bm->which_fleet == k)){
					fprintf(llogfp, "Time: %e, %s totCPUE %e tempCPUE-%d %e\n",
						bm->dayt, bm->fisheryNAME[k], bm->totCPUE[k], ij, bm->TempCPUE[ij][k]);
				}
			}
		}
	}

	for(k=0; k<bm->K_num_fisheries; k++){
		if(!bm->totCPUE[k])
			bm->totCPUE[k] = 1.0;
		if(bm->totOldEffort[k] < small)
			bm->totOldEffort[k] = 0.0;
	}

	/**** Calculate new distribution of effort *******************************************/
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){

		if(do_debug && (bm->which_fleet == fishery_id)){
			do_debug_nf = 1;
		} else
			do_debug_nf = 0;

		/* Determine effort model type */					
		flagspeffortmodel = (int)(bm->FISHERYprms[fishery_id][flageffortmodel_id]);

		if(flagspeffortmodel != readts_effort){

			/* Effort management */
			flagmanage = (int)(bm->FISHERYprms[fishery_id][flagmanage_id]);
			EFF_scale1 = TAC_check(bm, fishery_id, flagmanage, &trigger_tripped, llogfp);

			/* Protected-endangered-threatened species management */
			EFF_scale2 = Endangered_check(bm, fishery_id, EFF_scale1, &end_trigger_tripped, llogfp);

			/* If general change in fishing pressure through time (gradual change) calculate
			new levels here. */
			EFF_scale3 = ForcedEffortChange(bm, fishery_id, flagspeffortmodel, llogfp);
			
			/* Seasonal closures */
			EFF_scale4 = Season_check(bm, fishery_id, llogfp);		

			/* If recreational fishery determine human population actually fishing */
			if(fishery_id == recfish_id)
				prop_pop_fish = k_proprecfish;
			else
				prop_pop_fish = 1.0;
			
			/* Before do spatially explicit management identify active MPAs */
			if(bm->dayt != bm->predayt)
				Check_For_Active_MPA(bm, fishery_id, trigger_tripped, end_trigger_tripped);
		}

		/* Allocate effort */
		for(ij=0; ij<bm->nbox; ij++){
			if(bm->boxes[ij].type != BOUNDARY){

				if(flagspeffortmodel != readts_effort){

					FCpressure = Allocate_Immediate_Effort(bm, fishery_id, ij, flagspeffortmodel, prop_pop_fish, llogfp);

					/* Adjust based on spatially independent effort management (or changes) above */
					FCpressure = EFF_scale1 * EFF_scale2 * EFF_scale3 * EFF_scale4 * FCpressure;

					/* Set the flag allowing an effort drop to on if management 
					is forcing an effort drop */
					if((EFF_scale1 < 1) || (EFF_scale2 < 1) || (EFF_scale3 < 1))
						flagdropeffort[fishery_id] = 1;

					scale_effort[fishery_id] = EFF_scale1 * EFF_scale2 * EFF_scale3 * EFF_scale4;

					if(do_debug_nf){ 
						fprintf(llogfp,"%s in %d FCpressure: %e, EFF_scale1: %e, EFF_scale2: %e, EFF_scale3: %e, EFF_scale4: %e\n",
							bm->fisheryNAME[fishery_id], ij, FCpressure, EFF_scale1, EFF_scale2, EFF_scale3, EFF_scale4); 
					}

					/* Spatial management */
					orig_FCpressure = FCpressure;		
					FCpressure = FCpressure * bm->MPA[ij][fishery_id];

					if(do_debug_nf){ 
						fprintf(llogfp,"FCpressure (with MPA_scale): %e\n", FCpressure); 
					}

					/* Potential infringement (if using spatial management) is calculated 
					as a percentage of the fishing that would occur if the area wasn't spatially managed */
					if( bm->flaginfringe ) {	
					/* Apply in infringement (end result can't be greater than if no spatial management
						at all) */
						fish_infringe = bm->FISHERYprms[fishery_id][infringe_id] * orig_FCpressure;	
						FCpressure += fish_infringe;
						if( orig_FCpressure < FCpressure )
							FCpressure = orig_FCpressure;
					}

					
					/* Effort displacement - this can be due to the institution of an
					MPA without any reduction int total effort; or it can be due to 
					effort transfer when local stocks are exhausted */
					Effort_Displacement(bm, fishery_id, ij, orig_FCpressure, &FCpressure, &FCdisplaced, &new_fish_loc, llogfp);
					
					if(FCpressure < 0.0)
						FCpressure = 0.0;

					if(FCdisplaced < 0.0)
						FCdisplaced = 0.0;
				
				} else {
					/* Load effort to impose */
					FisheryTimeSeries *this_tsEffort = &bm->tsEffort[ij];

					if(bm->tsEfforttype == interpolate_id)
						FCpressure = tsEval(&this_tsEffort->ts, bm->tseffortid[fishery_id], bm->t);
					else
						FCpressure = tsEvalEx(&this_tsEffort->ts, bm->tseffortid[fishery_id], bm->t);
					FCdisplaced = 0.0;
				}

				bm->Effort[ij][fishery_id] += FCpressure;
				bm->Effort[new_fish_loc][fishery_id] += FCdisplaced;

				if(do_debug_nf){ 
					fprintf(llogfp,"time: %e, %s bm->Effort[%d][%d] = %f, displaced: %f to bm->Effort[%d][%d]: %f\n", 
						bm->dayt, bm->fisheryNAME[fishery_id], ij, fishery_id, bm->Effort[ij][fishery_id], FCdisplaced, new_fish_loc, fishery_id, bm->Effort[new_fish_loc][fishery_id]);
				}
			}
		}
	}

	/* If overall effort declines not allowed for that fishery at that time rescale effort */
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		for(ij=0; ij<ncells; ij++){
			bm->totNewEffort[fishery_id] += bm->Effort[ij][fishery_id]; 
		}

		flagspeffortmodel = (int)(bm->FISHERYprms[fishery_id][flageffortmodel_id]);
		if(flagspeffortmodel == wgt_effort || flagspeffortmodel == dist_effort){
			if(bm->flagbuffereffort){
				if(flagspeffortmodel == array_effort || flagspeffortmodel == dist_effort){
					if( scale_effort[fishery_id] > 1.0 ){
						if(bm->totNewEffort[fishery_id] > scale_effort[fishery_id] * bm->totOldEffort[fishery_id]){
							bm->totNewEffort[fishery_id] = scale_effort[fishery_id] * bm->totOldEffort[fishery_id];
							flagdropeffort[fishery_id] = 0;
						}
					} else {
						if(bm->totNewEffort[fishery_id] < scale_effort[fishery_id] * bm->totOldEffort[fishery_id]){
							bm->totNewEffort[fishery_id] = scale_effort[fishery_id] * bm->totOldEffort[fishery_id];
							flagdropeffort[fishery_id] = 0;
						}
					}
				}
			}
			if(!flagdropeffort[fishery_id]){
				if(bm->totNewEffort[fishery_id] < bm->totOldEffort[fishery_id]){
					if(!bm->totNewEffort[fishery_id]){
						bm->totNewEffort[fishery_id] = 0.0;
						for(ij=0; ij<ncells; ij++){
							bm->totNewEffort[fishery_id] += bm->OldEffort[ij][fishery_id];
						}

					}
					
					for(ij=0; ij<ncells; ij++)
						bm->Effort[ij][fishery_id] *= bm->totOldEffort[fishery_id] / (bm->totNewEffort[fishery_id] + small);
				}
			}
		}
		if(flagspeffortmodel == alt_cpue_effort && bm->dayt > 0){
			for(ij=0; ij<ncells; ij++){

				if(!bm->TofY && !bm->totOldEffort[fishery_id])
					/* If no previous effort leave as is so that can get exploratory fishing */
					bm->Effort[ij][fishery_id] = bm->Effort[ij][fishery_id];
				else 
					/* If there was previous effort then redistribute it based on above
					bm->TempCPUE calcs */
					bm->Effort[ij][fishery_id] *= scale_effort[fishery_id] * bm->totOldEffort[fishery_id] / (bm->totNewEffort[fishery_id] + small);
			}
		}


	}

	/* Calculate final effort and any gear conflict */
	crunch_id = bm->conflict_id;
	for(ij=0; ij<bm->nbox; ij++)
		bm->boxes[ij].fishstat[crunch_id] = 0;
	totconflict = 0;
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){

		/* Fisheries' habitat preferences */
		FC_likeREEF = bm->FC_HABITATlike[fishery_id][REEFcover_id];
		FC_likeFLAT = bm->FC_HABITATlike[fishery_id][FLATcover_id];
		FC_likeSOFT = bm->FC_HABITATlike[fishery_id][SOFTcover_id];
		FC_dempel = bm->FISHERYprms[fishery_id][flagdempelfishery_id];
		bm->totNewEffort[fishery_id] = 0.0;
		
		bm->FISHERYprms[fishery_id][conflict_contrib_id] = 0;
		for(ij=0; ij<ncells; ij++){
			bm->totNewEffort[fishery_id] += bm->Effort[ij][fishery_id];
			
			/* Find gear overlap */
			if(!bm->FISHERYprms[fishery_id][flagconflict_id]){
				if(!fishery_id){
					/* Initialise the value */
					bm->boxes[ij].fishstat[crunch_id] = 0;
				}
				continue;
			}

			reef_area = bm->boxes[ij].reef;
			flat_area = bm->boxes[ij].flat;
			soft_area = bm->boxes[ij].soft;
			if(!fishery_id){
				/* Initialise the value */
				bm->boxes[ij].fishstat[crunch_id] = 0;
			}
			/* Calculate simple conflict proxy */
			for(k=0; k<bm->K_num_fisheries; k++){
				otherFC_likeREEF = bm->FC_HABITATlike[k][REEFcover_id];
				otherFC_likeFLAT = bm->FC_HABITATlike[k][FLATcover_id];
				otherFC_likeSOFT = bm->FC_HABITATlike[k][SOFTcover_id];
				otherFC_dempel = bm->FISHERYprms[k][flagdempelfishery_id];

				dempel_match = FC_dempel * otherFC_dempel;

				K_GearConflict = gear_conflict[fishery_id][k];
				conflict_contrib = dempel_match * K_GearConflict * (FC_likeREEF * otherFC_likeREEF * reef_area
					+ FC_likeFLAT * otherFC_likeFLAT * flat_area + FC_likeSOFT * otherFC_likeSOFT * soft_area);
				bm->boxes[ij].fishstat[crunch_id] += conflict_contrib;
				bm->FISHERYprms[fishery_id][conflict_contrib_id] += conflict_contrib;
				totconflict += conflict_contrib;
			}
		}
	}

	/* Check fishing effort cap */
	Check_CAP(bm, llogfp);

	for(sp=0; sp<bm->K_num_fisheries; sp++){
		/* Final relative conflict (as running average) */
		bm->FISHERYprms[sp][relconflict_id] = bm->FISHERYprms[sp][conflict_contrib_id] / (totconflict + small);
		
		/* Reset Effort */
		bm->totOldEffort[sp] = 0.0; 
		bm->totNewEffort[sp] = 0.0;
	}

	return;
}

/******************************************************************************************
TAC checking - management agency checking landings so can restrict, close fishery if TAC is filled

Returns a scalar to adjust realised effort by to take into account TAC issues
*/
double TAC_check(MSEBoxModel *bm, int fishery_id, int flagmanage, int *trigger_tripped, FILE *llogfp)
{
	int sp, nstock, max_sp, taccount, sp_basket_mem, regtaccount, nreg, co_basket_sp,
		sp_no_adapt_mgmt, sp_stock_adapt_mgmt, sp_reg, sp_TAC_mgmt, sp_coTAC_mgmt,
		sp_basketTAC_mgmt, sp_regionalTAC_mgmt, nid;
	double TAC, basketCatch, regTAC_scale, regC_scale, baseEFF_scale1, baskEFF_scale1, regEFF_scale1;
	double EFF_scale1 = 1.0;

	sp_no_adapt_mgmt = 0;
	sp_stock_adapt_mgmt = 0;
	sp_TAC_mgmt = 0;
	sp_coTAC_mgmt = 0;
	sp_basketTAC_mgmt = 0;
	sp_regionalTAC_mgmt = 0;
	if(!flagmanage){
		sp_no_adapt_mgmt = 1;
	} else if(flagmanage == stock_adapt_mgmt){
		sp_stock_adapt_mgmt = 1;
	} else if(flagmanage == TAC_mgmt) {
		sp_TAC_mgmt = 1; 
	} else if((flagmanage == coTAC_mgmt) || (flagmanage == coBTAC_mgmt) || (flagmanage == coBRTAC_mgmt)){
		sp_coTAC_mgmt = 1;
	}

	if((flagmanage == basketTAC_mgmt) || (flagmanage == coBTAC_mgmt) || (flagmanage == RbasketTAC_mgmt)){
		sp_basketTAC_mgmt = 1;
	}
 
	if((flagmanage == regionalTAC_mgmt) || (flagmanage == coBRTAC_mgmt) || (flagmanage == RbasketTAC_mgmt)){
		sp_regionalTAC_mgmt = 1;
	}

	/* No adaptive management - do nothing */
	if(sp_no_adapt_mgmt){	
		EFF_scale1 = 1.0;
		return EFF_scale1;
	}
	
	/* Simple adaptive management responds to the size of the target
		species for this fishery. If a population has fallen to critical 
		% of virgin stock size overall effort is reduced.
		The assessments are made in Annual_Fisheries_Mgmt() and applied here */
	if(sp_stock_adapt_mgmt){
		EFF_scale1 = effort_scale[fishery_id][target_tac_id];
		if(EFF_scale1 != 1.0){
			*trigger_tripped = 1;
			/* If first time for the year record the fact */
			if(effort_scale[fishery_id][target_message_id]){
				fprintf(llogfp,"time: %e, Stock size trigger set off by fishery %s\n", bm->dayt, bm->fisheryNAME[fishery_id]);
				effort_scale[fishery_id][target_message_id] = 0;
			}
		}
		else
			*trigger_tripped = 0;
	}

	/* simple or companion TACs in place */
	/* companion TACs - in effect the same as simple except how calculated
		in the first place */
	if(sp_TAC_mgmt || sp_coTAC_mgmt){ 
		taccount = 0;
		for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
			/* Convert from kg wet weight to mg N */
			TAC = (bm->TACamt[sp][fishery_id][now_id] * kg_2_mg) / bm->X_CN;
			if(bm->TotCumCatch[sp][fishery_id] > TAC){
				bm->TAC_over[sp][fishery_id][0] = 1;
				fprintf(llogfp,"time: %e, Cumulative catch of %s (%e) is over TAC (%e) for fishery %s\n", bm->dayt, bm->spNAME[sp], bm->TotCumCatch[sp][fishery_id], TAC, bm->fisheryNAME[fishery_id]);
				taccount++;
			}
		}
		max_sp = (int)(bm->FISHERYprms[fishery_id][max_num_sp_id]);
		if((taccount >= max_sp) && !bm->FISHERYprms[fishery_id][closenotice_id]){
			fprintf(llogfp,"time: %e, due to number of species over TAC (%d vs max_allowed %d) fishery %s closed\n", bm->dayt, taccount, max_sp, bm->fisheryNAME[fishery_id]);
			baseEFF_scale1 = 0.0;
			bm->FISHERYprms[fishery_id][closenotice_id] = 1;
		} else
			baseEFF_scale1 = 1.0;
	} else
		baseEFF_scale1 = 1.0;

	/* Do rest outside switch so can have combos of regional, companion and basket TACs */
	 /* basket TACs */
	if(sp_basketTAC_mgmt){
		taccount = 0;
		for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
			nid = bm->SPid[sp];
			sp_basket_mem = (int)(bm->SP_prms[nid][basketSP_id]);
			if(!sp_basket_mem)  /* Only include those members in the basket */
				continue;
			/* Check to see if basket exceeded already */
			if(bm->TAC_over[sp][fishery_id][0]) 
				continue;

			/* Convert from kg wet weight to mg N */
			TAC = (bm->TACamt[sp][fishery_id][now_id] * kg_2_mg) / bm->X_CN;
			
			/* Get total catch of the basket */
			/* Leading group */
			basketCatch = bm->TotCumCatch[sp][fishery_id];
			/* All other groups */
			nstock = (int)(bm->SP_prms[sp][basket_size_id]);	
			for(nreg=0; nreg<nstock; nreg++){
				co_basket_sp = bm->sp_basket[sp][nreg];
				/* Don't try and do anything for groups that aren't fished
				- should never actually be tripped, but here just to be safe */
				if(co_basket_sp == Not_fished_id) 
					continue;
				basketCatch += bm->TotCumCatch[co_basket_sp][fishery_id];
				TAC += (bm->TACamt[co_basket_sp][fishery_id][now_id] * kg_2_mg) / bm->X_CN;
			}
			
			if(basketCatch > TAC){
				/* Set the bm->TAC_over flag for all groups in the basket */
				/* Leading group */
				bm->TAC_over[sp][fishery_id][0] = 1; 

				/* All other groups */
				nstock = (int)(bm->SP_prms[sp][basket_size_id]);
				for(nreg=0; nreg<nstock; nreg++){
					co_basket_sp = bm->sp_basket[sp][nreg];
				/* Don't try and do anything for groups that aren't fished
				- should never actually be tripped, but here just to be safe */
					if(co_basket_sp == Not_fished_id) 
						continue;
					bm->TAC_over[co_basket_sp][fishery_id][0] = 1; 
				}
				
				fprintf(llogfp,"time: %e, Cumulative basket catch of %s (%e) is over TAC (%e) for fishery %s\n", bm->dayt, bm->spNAME[sp], basketCatch, TAC, bm->fisheryNAME[fishery_id]);
				taccount += nstock;
			}
		}
		max_sp = (int)(bm->FISHERYprms[fishery_id][max_num_sp_id]);
		if((taccount >= max_sp) && !bm->FISHERYprms[fishery_id][closenotice_id]){
			fprintf(llogfp,"time: %e, due to number of basket species over TAC (%d vs max_allowed %d) fishery %s closed\n", bm->dayt, taccount, max_sp, bm->fisheryNAME[fishery_id]);
			baskEFF_scale1 = 0.0;
			bm->FISHERYprms[fishery_id][closenotice_id] = 1;
		} else
			baskEFF_scale1 = 1.0;

	} else 
		baskEFF_scale1 = 1.0;
	
	/* regional TACs */
	if(sp_regionalTAC_mgmt){ 
		taccount = 0;
		for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
			nid = bm->SPid[sp];
			sp_reg = (int)(bm->SP_prms[nid][regionalSP_id]);
			nstock = (int)(bm->SP_prms[sp][numstock_id]);

			if(!sp_reg && (nstock < 1))		/* Only include those groups under regional TACs with seperate stocks */
				continue;

			for(nreg=0; nreg<nstock; nreg++){
				/* Get regional scaling */
				regTAC_scale = bm->RegionalData[sp][nreg][reg_tac_id];
				regC_scale = bm->RegionalData[sp][nreg][reg_catch_id];

				/* Convert from tonnes wet weight to mg N */
				TAC = (regTAC_scale * bm->TACamt[sp][fishery_id][now_id] * kg_2_mg) / bm->X_CN;
				if((bm->TotCumCatch[sp][fishery_id] * regC_scale) > TAC){
					bm->TAC_over[sp][fishery_id][nreg] = 1;
					fprintf(llogfp,"time: %e, Cumulative regional catch of %s (%e) is over TAC (%e) for fishery %s in region %d\n", bm->dayt, bm->spNAME[sp], (bm->TotCumCatch[sp][fishery_id] * regC_scale), TAC, bm->fisheryNAME[fishery_id], nreg);					
				}
			}
		}
		/* Check for complete fishery closure everywhere */
		for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
			regtaccount = 0;
			nstock = (int)(bm->SP_prms[sp][numstock_id]);
			for(nreg=0; nreg<nstock; nreg++){
				if(bm->TAC_over[sp][fishery_id][nreg])
					regtaccount++;
			}
			if(regtaccount == nstock){
				taccount++;
			}
		}
		max_sp = (int)(bm->FISHERYprms[fishery_id][max_num_sp_id]);
		if((taccount >= max_sp) && !bm->FISHERYprms[fishery_id][closenotice_id]){
			fprintf(llogfp,"time: %e, due to number of regional species over TAC (%d vs max_allowed %d) in every region fishery %s closed\n", bm->dayt, taccount, max_sp, bm->fisheryNAME[fishery_id]);
			regEFF_scale1 = 0.0;
			bm->FISHERYprms[fishery_id][closenotice_id] = 1;
		} else
			regEFF_scale1 = 1.0;	
	} else
			regEFF_scale1 = 1.0;

	EFF_scale1 = baseEFF_scale1 * baskEFF_scale1 * regEFF_scale1;
	return EFF_scale1;
}

/******************************************************************************************
Endangered species checking

Returns a scalar to adjust realised effort by to take into account 
Protected-Endangered-Threatened species issues
*/
double Endangered_check(MSEBoxModel *bm, int fishery_id, double EFF_scale1, int *end_trigger_tripped, FILE *llogfp)
{
	double EFF_scale2 = 1.0;

	if(bm->flagendangered){
		/* Adaptive management responds to the size of the stock and any 
		charismatic or endangered species of concern. In each case if population 
		has fallen to critical % of virgin stock size reduce effort
		(done gradually over a specified time period rather than as a sudden drop).
		Once again assessment made in Annual_Fisheries_Mgmt() and the result is
		applied here*/
		EFF_scale2 = effort_scale[fishery_id][endangered_tac_id];
		if(EFF_scale2 != 1.0){
			*end_trigger_tripped = 1;
			/* If first time for the year record the fact */
			if(effort_scale[fishery_id][endangered_message_id]){
				fprintf(llogfp,"time: %e, endangered species trigger set off by fishery %s\n", bm->dayt, bm->fisheryNAME[fishery_id]);
				effort_scale[fishery_id][endangered_message_id] = 0;
			}
		}
		else
			*end_trigger_tripped = 0;

		/* Check to see if effort already sufficiently reduced or whether 
		more reductions are necessary due to pressure on endangered groups */
		if( EFF_scale1 < EFF_scale2 ){
			EFF_scale2 = 1.0;
		} else /* As multiplicative adjustments must make sure adjust this contribution
		   so in combination with any stock inspired drops you reach the right spot */
			EFF_scale2 = EFF_scale2 / (EFF_scale1 + small);
	} else
		EFF_scale2 = 1.0;

	return EFF_scale2;
}

/******************************************************************************************
Institute perscribed effort changes. Note don't need to correct end_date to seconds
here as bm->dayt is in days too 

Returns scalar scaling effort to represent "drawn scenario" changes
*/
double ForcedEffortChange(MSEBoxModel *bm, int fishery_id, int flagspeffortmodel, FILE *llogfp)
{
	int flagspchangeEFF, EFF_num_changes, i, past_change, flagpulsefish,now_change;
	double step1, EFFperiod, EFFmultB, EFFmultA, EFFstart, end_date;
	double EFF_scale3 = 1.0;

	flagspchangeEFF = (int)(bm->FISHERYprms[fishery_id][flagchangeEFF_id]);
	EFF_num_changes = (int)(bm->FISHERYprms[fishery_id][EFF_num_changes_id]);
	if( flagspchangeEFF && (bm->dayt >= EFFORTchange[fishery_id][0][start_id]) && (EFFORTchange[fishery_id][0][start_id] != 0) ){
		for(i=0; i<EFF_num_changes; i++){
			if( bm->dayt >= EFFORTchange[fishery_id][i][start_id])
				now_change = i;
		}
		end_date = (EFFORTchange[fishery_id][now_change][start_id]
			+ EFFORTchange[fishery_id][now_change][period_id]);
		past_change = now_change - 1;
		EFFmultA = EFFORTchange[fishery_id][now_change][mult_id];
		if(now_change > 0)
			EFFmultB = EFFORTchange[fishery_id][past_change][mult_id];
		else
			EFFmultB = 1;
		EFFstart = EFFORTchange[fishery_id][now_change][start_id];
		EFFperiod = EFFORTchange[fishery_id][now_change][period_id] + small;
		
		/* For those fisheries which depend on previous effort to calculate new effort
		each little change in effort is cumulative */
		if(flagspeffortmodel > 3){
			if( end_date < bm->dayt ){
				/* Change over */
				flagpulsefish = (int)(EFFORTchange[fishery_id][now_change][pulse_id]);
				if( flagpulsefish){
					/* If only pulse of change, divide by level of change to return to 
					normal for fisheries dependent on previosu effort levels */
					EFF_scale3 = 1.0 / EFFmultA;  
				} else {
					/* Otherwise change is complete no more scaling necessary */
					EFF_scale3 = 1.0;
				}
			} else {
				/* Change still underway - increment change in effort only for
				that due to current day */
				if( EFFmultA >= EFFmultB ){
					step1 = prev_mult[fishery_id] + ((EFFmultA - EFFmultB) / EFFmultB) / (EFFperiod * (86400.0 / bm->dt));
					EFF_scale3 = step1 / prev_mult[fishery_id];
					prev_mult[fishery_id] = step1;
					flagdropeffort[fishery_id] = 0;	
				}
				else {
					step1 = prev_mult[fishery_id] - ((EFFmultB - EFFmultA) / EFFmultB) / (EFFperiod * (86400.0 / bm->dt));
					EFF_scale3 = step1 / prev_mult[fishery_id];
					prev_mult[fishery_id] = step1;
					flagdropeffort[fishery_id] = 1;
				}
			} 
		} else {
		/* For those fisheries using simple perscribed effort models original effort levels
		are simply scaled to reach new levels at each timestep, there is no cumulative
		change everything remains relative to the original ("baseline") level */
			if( end_date < bm->dayt ){
				/* Change over */
				flagpulsefish = (int)(EFFORTchange[fishery_id][now_change][pulse_id]);
				if( flagpulsefish){
					/* If only a pulse of change then remove scaling of simple effort to
					return to normal */
					EFF_scale3 = 1.0;
				} else {
					/* Otherwise change is complete is simply multiple by final level of
					change desired */
					EFF_scale3 = EFFmultA;
				}
			} else {
				/* Change still underway - calculate scaling based on time elapsed
				since change started */
				if( EFFmultA >= EFFmultB ){
					EFF_scale3 = EFFmultB + (EFFmultA - EFFmultB) * (bm->dayt - EFFstart)
						/ EFFperiod;
					flagdropeffort[fishery_id] = 0;
				} else {
					EFF_scale3 = EFFmultB - (EFFmultB - EFFmultA) * (bm->dayt - EFFstart)
						/ EFFperiod;
					flagdropeffort[fishery_id] = 1;
				}
			} 
		}
	} else {
		EFF_scale3 = 1.0;
		EFFperiod = 1.0;
		flagdropeffort[fishery_id] = (int)(bm->FISHERYprms[fishery_id][flagdropEFF_id]);
	}


	return EFF_scale3;
}

/******************************************************************************************
Seasonal fisheries checking

Returns a scalar to adjust realised effort to take into account seasonal issues
*/
double Season_check(MSEBoxModel *bm, int fishery_id, FILE *llogfp)
{
	int flagseasonal;
	double fishstartday, fishendday;
	double EFF_scale4 = 1.0;

	flagseasonal = (int)(bm->FISHERYprms[fishery_id][flagseasonal_id]);
	if(flagseasonal){
		fishstartday = SEASONAL[fishery_id][0];
		fishendday = SEASONAL[fishery_id][1];
		if(fishstartday < fishendday){
			/* The entire season is within in a single calendar year */
			if((bm->TofY >= fishstartday) && (bm->TofY <= fishendday))
				EFF_scale4 = 1.0;
			else
				EFF_scale4 = 0.0;
		} else {
			/* Or the season runs over from one year into the next */
			if((bm->TofY > fishendday) && (bm->TofY < fishstartday) )
				EFF_scale4 = 0.0;
			else
				EFF_scale4 = 1.0;
		}
	} else
		EFF_scale4 = 1.0;

	return EFF_scale4;
}

/*****************************************************************************************
Effort determination and allocation

Returns fishing pressure in box ij
*/
double Allocate_Immediate_Effort(MSEBoxModel *bm, int fishery_id, int ij, int flagspeffortmodel, 
								 double prop_pop_fish, FILE *llogfp)
{
	int  flagfishhere, porti, chkbox, adjacent_to_effort, flagexplore, do_debug;
	double mEff_offset, mEffscale, mEff_max, mEff_a, FCweight, tempFCpressure, 
		boxarea, FCtestpressure, das_effort, depth_constraint;
	double FCpressure = 0.0;
	int ncells = bm->nbox;

	if(((bm->debug == debug_effort) || (bm->debug == debug_econeffort)) && ((bm->which_fleet == fishery_id) || (bm->which_fleet == No_such_fishery_id))){
		do_debug = 1;
	} else
		do_debug = 0;

	boxarea = bm->boxes[ij].area;
	flagexplore = (int)(bm->FISHERYprms[fishery_id][flagexplore_id]);
	depth_constraint = bm->FISHERYprms[fishery_id][maxFCdepth_id];
					
	/* Fishing effort - this is where effort management should be dealt with */
	FCweight = 1.0;
	switch(flagspeffortmodel)
	{
	case const_effort:	/* Constant fishing pressure per quarter per cell 
		(evenly distributed across cells) */
		FCpressure = (bm->HowFar * (mEff[fishery_id][bm->NextQofY] - mEff[fishery_id][bm->QofY]) + mEff[fishery_id][bm->QofY]) / ncells;
		break;
	case const_qrt_effort:	/* Constant fishing pressure per quarter per cell (adjusted by relative
		area of the cell) */
		FCpressure = (bm->HowFar * (mEff[fishery_id][bm->NextQofY] - mEff[fishery_id][bm->QofY]) + mEff[fishery_id][bm->QofY]) * boxarea / tot_model_area;
		break;
	case cpue_effort:	/* bm->Effort scaled based on location of previous day's cpue */
		if(bm->dayt < 1){
			FCpressure = bm->Effort_hdistrib[ij][fishery_id][bm->QofY] * bm->FISHERYprms[fishery_id][EffortLevel_id];
		} else {
			FCpressure = (bm->HowFar * (mEff[fishery_id][bm->NextQofY] - mEff[fishery_id][bm->QofY]) + mEff[fishery_id][bm->QofY]) * bm->TempCPUE[ij][fishery_id];
		}

		/* Once a year do exploratory fish - in case low stocks have seen fishery 
		close and now no CPUE to base dynamics on */
		if(bm->TofY == 0 && bm->totOldEffort[fishery_id])
			FCtestpressure = bm->FISHERYprms[fishery_id][mEff_testfish_id];
		else 
			FCtestpressure = 1.0;

		if(!FCpressure)
			FCpressure = FCtestpressure;

		break;
	case array_effort:	/* Prescribed spatial effort matrices */
		if(bm->QofY < 3)
			FCpressure =  bm->HowFar * (bm->Effort_hdistrib[ij][fishery_id][bm->QofY+1] - bm->Effort_hdistrib[ij][fishery_id][bm->QofY]) 
				+ bm->Effort_hdistrib[ij][fishery_id][bm->QofY];
		else
			FCpressure =  bm->HowFar * (bm->Effort_hdistrib[ij][fishery_id][0] - bm->Effort_hdistrib[ij][fishery_id][bm->QofY]) 
				+ bm->Effort_hdistrib[ij][fishery_id][bm->QofY];
		FCpressure *= bm->FISHERYprms[fishery_id][EffortLevel_id];

		if(do_debug){
			fprintf(llogfp,"Time: %e, %s %d FCpressure: %e (Effort_hdistrib: %e and Level: %e)\n", 
				bm->dayt, bm->fisheryNAME[fishery_id], ij, FCpressure, bm->Effort_hdistrib[ij][fishery_id][bm->QofY], bm->FISHERYprms[fishery_id][EffortLevel_id]);
		}

		break;
	case wgt_effort:	/* Weights effort based on effort of previous day */
		mEff_max = bm->FISHERYprms[fishery_id][mEff_max_id];
		mEff_a = bm->FISHERYprms[fishery_id][mEff_a_id];
		mEff_offset = bm->FISHERYprms[fishery_id][mEff_offset_id];
		tempFCpressure =  mEff_max / ( 1.0 + exp(-mEff_a * bm->TempCPUE[ij][fishery_id])) - mEff_offset;
		FCpressure = max(1.0,(bm->Speed_boat * bm->dt / bm->width)) * (tempFCpressure - bm->OldEffort[ij][fishery_id]) + bm->OldEffort[ij][fishery_id];
		break;
	case dist_effort:	/* Fleet dynamics model based on - distance to port considered in the calculations */
		/* For the first step use some inital distributions */
		if(bm->dayt < 1){
			FCpressure = bm->Effort_hdistrib[ij][fishery_id][bm->QofY] * bm->FISHERYprms[fishery_id][EffortLevel_id];
		} else {
			mEffscale = bm->FISHERYprms[fishery_id][mFCscale_id];
			mEff_max = bm->FISHERYprms[fishery_id][mEff_max_id];
			mEff_a = bm->FISHERYprms[fishery_id][mEff_a_id];
			mEff_offset = bm->FISHERYprms[fishery_id][mEff_offset_id];
			tempFCpressure =  mEff_max / ( 1.0 + exp(-mEff_a * bm->TempCPUE[ij][fishery_id])) - mEff_offset;
			FCweight = 0;
			for(porti=0; porti<bm->K_num_ports; porti++){
				/* See if ever an active port for this fishery */
				flagfishhere = bm->Port_Fishery[fishery_id][porti];
				/* Check if currently active */
				if((bm->dayt < bm->Port_info[porti][port_start_id]) || (bm->dayt > bm->Port_info[porti][port_end_id]))
					flagfishhere = 0;
				/* If an active port than determine contribution to effort from that port 
				use the scalar mEffscale to heighten or lessen effects of distance
				- so can also capture social and economic forces which may push
				fishers to either stay close to home or go far out to sea even when
				not economically efficent to do so */
				if(flagfishhere){
					FCweight += mEffscale * bm->Speed_boat * bm->dt / bm->Port_distance[porti][ij];
					//fprintf(llogfp, "mEffscale: %e, Speed_boat: %e, bm->dt: %e, bm->Port_distance[%d][%d]: %e\n",
					//	mEffscale, bm->Speed_boat, bm->dt, porti, ij, bm->Port_distance[porti][ij]);
				}
			}
			/* Take distance based weights and previous days CPUE distribution 
			and use these to weight new effort allocation */
			FCpressure = FCweight * ((tempFCpressure - bm->OldEffort[ij][fishery_id]) + bm->OldEffort[ij][fishery_id]);

			/* Once a year do exploratory fish - in case low stocks have seen fishery 
			close and now no CPUE to base dynamics on */
			if(bm->TofY == 0 && bm->totOldEffort[fishery_id])
				FCtestpressure = bm->FISHERYprms[fishery_id][mEff_testfish_id];
			else 
				FCtestpressure = 1.0;

			if(!FCpressure)
				FCpressure = FCtestpressure;
		}
		break;
	case rec_effort: /* Recreational fishing where effort is based on the size of the human population */
	case rec_econ_model: /* Recreational fishing effort model - when using economic drivers */
		FCweight = 0;
		for(porti=0; porti<bm->K_num_ports; porti++){
			/* No check if active here as needn't be a commerical port to have recreational fishing pressure */

			/* Get population of port fishing */
			mEffscale = prop_pop_fish * bm->Port_info[porti][popactive_id];
			
			/* If an active port than determine contribution to effort from that port 
			use the scalar mEffscale to heighten or lessen effects of distance
			- so can also capture social and economic forces which may push
			affect a sites attractiveness */
			FCweight += mEffscale * bm->Speed_recboat * bm->dt / bm->Port_distance[porti][ij];
		}
		/* Use population-based effort weight to scale effort in coastal boxes */
		if(bm->QofY < 3)
			FCpressure =  FCweight * (bm->HowFar * (bm->Effort_hdistrib[ij][fishery_id][bm->QofY+1] - bm->Effort_hdistrib[ij][fishery_id][bm->QofY]) 
				+ bm->Effort_hdistrib[ij][fishery_id][bm->QofY]);
		else
			FCpressure =  FCweight * (bm->HowFar * (bm->Effort_hdistrib[ij][fishery_id][0] - bm->Effort_hdistrib[ij][fishery_id][bm->QofY]) 
				+ bm->Effort_hdistrib[ij][fishery_id][bm->QofY]);
		FCpressure *= bm->FISHERYprms[fishery_id][EffortLevel_id];

		if(do_debug){
			fprintf(llogfp,"Time: %e, %s-%d, FCpressure: %e, FCweight: %e, EffortLevel: %e, hdistrib: %e\n",
				bm->dayt, bm->fisheryNAME[fishery_id], ij, FCpressure, FCweight, bm->FISHERYprms[fishery_id][EffortLevel_id], bm->Effort_hdistrib[ij][fishery_id][bm->QofY]);
		}
		break;
	case alt_cpue_effort: /* Alternative fleet dynamics model - effort distribution is drawn
		toward CPUE distribution of previous day */
		/* For the first step use some inital distributions */
		mEffscale = bm->FISHERYprms[fishery_id][mFCscale_id];
			
		if(bm->dayt < 1){
			FCpressure = bm->Effort_hdistrib[ij][fishery_id][bm->QofY] * bm->FISHERYprms[fishery_id][EffortLevel_id];
		} else {
			tempFCpressure = (bm->TempCPUE[ij][fishery_id]/bm->totCPUE[fishery_id]) * bm->totOldEffort[fishery_id];
			FCweight = 0;
			for(porti=0; porti<bm->K_num_ports; porti++){
				/* See if ever an active port for this fishery */
				flagfishhere = bm->Port_Fishery[fishery_id][porti];
				/* Check if currently active */
				if((bm->dayt < bm->Port_info[porti][port_start_id]) || (bm->dayt > bm->Port_info[porti][port_end_id]))
					flagfishhere = 0;
				/* If an active port than determine contribution to effort from that port 
				use the scalar mEffscale to heighten or lessen effects of distance
				- so can also capture social and economic forces which may push
				fishers to either stay close to home or go far out to sea even when
				not economically efficent to do so */
				if(flagfishhere){
					FCweight += mEffscale * bm->Speed_boat * bm->dt / bm->Port_distance[porti][ij];
					//fprintf(llogfp, "mEffscale: %e, Speed_boat: %e, bm->dt: %e, bm->Port_distance[%d][%d]: %e\n",
					//	mEffscale, bm->Speed_boat, bm->dt, porti, ij, bm->Port_distance[porti][ij]);
				}
			}
			/* Take distance based weights and previous days CPUE distribution 
			and use these to weight new effort allocation */
			FCpressure = FCweight * ((tempFCpressure - bm->OldEffort[ij][fishery_id]) + bm->OldEffort[ij][fishery_id]);

			/* Once a year do exploratory fish - in case low stocks have seen fishery 
			close and now no CPUE to base dynamics on */
			if(bm->TofY == 0 && !FCpressure){
				if(bm->totOldEffort[fishery_id])
					FCtestpressure = bm->FISHERYprms[fishery_id][mEff_testfish_id];
				else 
					FCtestpressure = 1.0;

				FCpressure = FCtestpressure;
			}
			//if(fishery_id == dtrawlFDB_id && (bm->dayt < 7 || (bm->dayt > 2547 && bm->dayt < 2557) || (bm->dayt < 3550) || (bm->dayt < 365) || (bm->dayt > 1800 && bm->dayt < 1900)))
			//	fprintf(llogfp, "\nFCpressure: %e, FCweight: %e, tempFCpressure: %e, bm->OldEffort[%d][%d]: %e, bm->TempCPUE/bm->totCPUE: %e\n",
			//		FCpressure, FCweight, tempFCpressure, ij, fishery_id, bm->OldEffort[ij][fishery_id], bm->TempCPUE[ij][fishery_id]/bm->totCPUE[fishery_id]);
		}
		break;
	case alt_cpue_scale_effort:
		/* Alternative fleet dynamics model weighted by prescribed 
			spatial effort matrices and CPUE distribution of previous day */
		/* For the first step use some inital distributions */
		mEffscale = bm->FISHERYprms[fishery_id][mFCscale_id];
			
		if(bm->dayt < 1){
			FCpressure = bm->Effort_hdistrib[ij][fishery_id][bm->QofY] * bm->FISHERYprms[fishery_id][EffortLevel_id];

			if(do_debug){
				fprintf(llogfp,"Time: %e, %s-%d, FCpressure: %e, hdistrib: %e, EffortLevel: %e\n",
					bm->dayt, bm->fisheryNAME[fishery_id], ij, FCpressure, bm->Effort_hdistrib[ij][fishery_id][bm->QofY], bm->FISHERYprms[fishery_id][EffortLevel_id]);
			}

		} else {
			if(bm->pseudo_assess && !bm->dynanyway){
				/* If using pseudo assessment then use this as fast proxy until can double check fleet movement model */
				das_effort = bm->totOldEffort[fishery_id];
				if(das_effort < (bm->FISHERYprms[fishery_id][reset_id] * (1.0 - bm->FISHERYprms[fishery_id][CPUE_effort_scale_id]) * bm->FISHERYprms[fishery_id][EffortLevel_id]))
					das_effort = bm->FISHERYprms[fishery_id][reset_id] * (1.0 - bm->FISHERYprms[fishery_id][CPUE_effort_scale_id]) * bm->FISHERYprms[fishery_id][EffortLevel_id];
				FCpressure = bm->Effort_hdistrib[ij][fishery_id][bm->QofY] * das_effort;

				if(do_debug){
					fprintf(llogfp,"Time: %e, %s-%d, das_effort: %e, reset: %e, CPUE_effort_scale: %e, EffortLevel: %e, oldeffort: %e\n",
						bm->dayt, bm->fisheryNAME[fishery_id], ij, das_effort, bm->FISHERYprms[fishery_id][reset_id], bm->FISHERYprms[fishery_id][CPUE_effort_scale_id], bm->FISHERYprms[fishery_id][EffortLevel_id], bm->totOldEffort[fishery_id]);
				}
			} else {
				tempFCpressure = bm->Effort_hdistrib[ij][fishery_id][bm->QofY];
				tempFCpressure *= (bm->TempCPUE[ij][fishery_id]/bm->totCPUE[fishery_id]) * bm->totOldEffort[fishery_id];
				FCweight = 0;

				/*
				if(do_debug){
					fprintf(llogfp, "Time: %e: %s in %d has tempFCpressure: %e, hdistrib: %e, TempCPUE: %e, totCPUE: %e, totOldEffort: %e\n",
						bm->dayt, bm->fisheryNAME[fishery_id], ij, tempFCpressure, bm->Effort_hdistrib[ij][fishery_id][bm->QofY], bm->TempCPUE[ij][fishery_id], bm->totCPUE[fishery_id], bm->totOldEffort[fishery_id]);
				}
				*/

				for(porti=0; porti<bm->K_num_ports; porti++){
					/* See if ever an active port for this fishery */
					flagfishhere = bm->Port_Fishery[fishery_id][porti];
					/* Check if currently active */
					if((bm->dayt < bm->Port_info[porti][port_start_id]) || (bm->dayt > bm->Port_info[porti][port_end_id]))
						flagfishhere = 0;

					/*
					if(do_debug){
						fprintf(llogfp, "Time: %e, %s port-%d has flagfishhere = %d (port_start: %d port_end: %d)\n",
							bm->dayt, bm->fisheryNAME[fishery_id], porti, flagfishhere, bm->Port_info[porti][port_start_id], bm->Port_info[porti][port_end_id]);
					}
					*/

					/* If an active port than determine contribution to effort from that port 
					use the scalar mEffscale to heighten or lessen effects of distance
					- so can also capture social and economic forces which may push
					fishers to either stay close to home or go far out to sea even when
					not economically efficent to do so */
					if(flagfishhere){
						FCweight += mEffscale * bm->Speed_boat * bm->dt / bm->Port_distance[porti][ij];

						/*
						if(do_debug){
							fprintf(llogfp, "Time: %e, %s in %d has FCweight: %e, mEffscale: %e, Speed: %e, dt: %e, port_dist-%d: %e\n",
								bm->dayt, bm->fisheryNAME[fishery_id], ij, FCweight, mEffscale, bm->Speed_boat, bm->dt, porti, bm->Port_distance[porti][ij]);
						}
						*/

					}
				}
				/* Take distance based weights and previous days CPUE distribution 
				and use these to weight new effort allocation */
				FCpressure = FCweight * ((tempFCpressure - bm->OldEffort[ij][fishery_id]) + bm->OldEffort[ij][fishery_id]);

				/* If a fishery that explores and at appropriate depths then once
				a year do exploratory fish - in case low stocks have seen fishery 
				close and now no CPUE to base dynamics on */
				if(flagexplore && (bm->boxes[ij].botz < depth_constraint)){
					if(bm->TofY == 0 && !FCpressure){
						if(bm->totOldEffort[fishery_id])
							FCtestpressure = bm->FISHERYprms[fishery_id][mEff_testfish_id];
						else 
							FCtestpressure = 1.0;

						FCpressure = FCtestpressure;
					}
				}
				if(do_debug){
					fprintf(llogfp, "time: %e, %s %d FCpressure: %e, FCweight: %e, tempFCpressure: %e, bm->OldEffort[%d][%d]: %e, bm->TempCPUE/bm->totCPUE: %e totOldEffort: %e\n",
						bm->dayt, bm->fisheryNAME[fishery_id], ij, FCpressure, FCweight, tempFCpressure, ij, fishery_id, bm->OldEffort[ij][fishery_id], bm->TempCPUE[ij][fishery_id]/bm->totCPUE[fishery_id], bm->totOldEffort[fishery_id]);
				}
			}
		}
		break;
	case readts_effort: /* Effort time series read-in */
		quit("Don't calculate effort, read it from time series so should never get here, check code path\n");
		break;
	case econ_model_effort: /* Effort time series as calculated in the economics model (in atecon.lib) */
		FCpressure = bm->Effort_hdistrib[ij][fishery_id][today_effort];

		/* If a fishery that explores and at appropriate depths then once a year do exploratory
		fish - in case low stocks have seen fishery close and now no CPUE to base dynamics
		on. FIX - This could be made once a quarter.
		
		First find if adjacent to a cell fished in previous year. If is nearby then do exploratory fishing.
		*/
		if(flagexplore && (bm->boxes[ij].botz < depth_constraint)){
			if(((bm->TofY == 0) || (bm->newmonth)) && (!FCpressure)){
				adjacent_to_effort = 0;
				for(chkbox=0; chkbox<bm->boxes[ij].nconn; chkbox++){
					if((bm->OldCumEffort[fishery_id][chkbox] / (bm->TotOldCumEffort[fishery_id] + small)) > bm->explore_thresh_effort){
						adjacent_to_effort = 1;
					}
				}	
				if(adjacent_to_effort)
					FCpressure = bm->FISHERYprms[fishery_id][mEff_testfish_id];
			}
		}

		if(do_debug){
			fprintf(llogfp,"Time: %e, %s %d applied FCpressure: %e (Effort_hdistrib: %e vs forced: %e)\n", 
				bm->dayt, bm->fisheryNAME[fishery_id], ij, FCpressure, bm->Effort_hdistrib[ij][fishery_id][today_effort], bm->Effort_hdistrib[ij][fishery_id][bm->QofY] * bm->FISHERYprms[fishery_id][EffortLevel_id]);
		}

		break;
	default:
		quit("No such effort model defined (%d) - value must be between 0 and 7 currently\n", flagspeffortmodel);
		break;
	}

	return FCpressure;
}

/*****************************************************************************************
Effort displacement - due to MPA locaiton or depletion of local stocks
 */
void Effort_Displacement(MSEBoxModel *bm, int fishery_id, int ij, double orig_FCpressure,
						 double *FCpressure, double *FCdisplaced, int *new_fish_loc, FILE *llogfp)
{
	int  nb, k, sp;
	double prop_displaced, MPA_check, fishthere, maxfishthere, fishhere, mEff_thresh;

	/* Initialise displaced effort magnitude and location  */
	*FCdisplaced = 0;
	*new_fish_loc = ij;
	fishhere = 0;

	if ( bm->flagdisplace ){
		mEff_thresh = bm->FISHERYprms[fishery_id][mEff_thresh_id];
		/* Test to see if CPUE is high enough */
		if(bm->TempCPUE[ij][fishery_id] < mEff_thresh){
		/* Find target stock in current cell */
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				if(bm->FISHERYtarget[fishery_id][sp])
					fishhere += bm->targetspbiom[sp][ij];
			}
		/* See which of the adjacent cells has the highest potential target stock 
			and which have MPAs */
			maxfishthere = 0;
			for(k=0; k<bm->boxes[ij].nconn; k++){
				nb = bm->boxes[ij].ibox[k];
				fishthere = 0;
				/* Determine potential stock */
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					if(bm->FISHERYtarget[fishery_id][sp])
						fishthere += bm->targetspbiom[sp][nb];
				}
				/* Check MPA status */
				MPA_check = 1.0 - bm->MPA[nb][fishery_id];
				
				/* Scale stock by MPA access scalar to get final potentail stock */
				fishthere *= MPA_check;

				/* If its the best so far record it */
				if(fishthere > maxfishthere){
					maxfishthere = fishthere;
					*new_fish_loc = nb;
				}
			}

			/* If stock in an adjacent box is better than in the current box displace
			some effort to that location */ 
			if( maxfishthere > fishhere ){
				/* If displacement is due to poor stocks the effort displaced matches
				the relative stock sizes in the current and adjacent box */
				prop_displaced = maxfishthere / (maxfishthere + fishhere);
				*FCdisplaced = *FCpressure * prop_displaced;
				*FCpressure -= *FCdisplaced;

				/* If displacement is due to an MPA, the effort displaced
				is the difference between the full effort for the box and
				that left after MPA restrictions imposed */
				*FCdisplaced = orig_FCpressure - *FCpressure;
			}
		}
	}			

	return;
}

/******************************************************************************************
Distance from each port to centre of each box in the model domain.
*/
void Distance_to_Port(MSEBoxModel *bm)
{
	double xdiff, ydiff, step1;
	int i, b;

	for(i=0; i<bm->K_num_ports; i++){
		for(b=0; b<bm->nbox; b++){
			xdiff = fabs(bm->Port_info[i][portx_id] - bm->boxes[b].inside.x);
			ydiff = fabs(bm->Port_info[i][porty_id] - bm->boxes[b].inside.y);
			step1 = xdiff * xdiff + ydiff * ydiff;
			bm->Port_distance[i][b] = sqrt(step1);
		}
	}
	return;
}

/*******************************************************************************************
Check for which MPAs are active on current day of the year
*/
void Check_For_Active_MPA(MSEBoxModel *bm, int fishery_id, int trigger_tripped, int end_trigger_tripped)
{
	int flagfcmpa, ij;
	double temp_scale, temp_scale2;

	flagfcmpa = (int)(bm->FISHERYprms[fishery_id][flagmpa_id]);
				
	for(ij=0; ij<bm->nbox; ij++){
		switch(flagfcmpa)
		{
		case no_mpa:	/* No spatial management - so set = 1.0 */
			bm->MPA[ij][fishery_id] = 1.0;
			break;
		case fix_mpa:	/* Spatial management fixed at initial distribution */
		case cycle_mpa:	/* Rotational spatial management */
		case mix_fix_rolling_mpa: /* Mix of fixed and rolling spatial management */
		case mix_f_r_spawn_mpa: /* Mix of fixed, rolling and seasonal spawning closures used in management */
			bm->MPA[ij][fishery_id] = bm->MPAlist[bm->thisyear][bm->TofY][ij][fishery_id];	
			break;
		case stock_mpa:	/* Spatial management responds to the size of the target
			species for this fishery (using fixed mpas) */
		case cycle_stock_mpa:	/* Spatial management responds to the size of the target
			species for this fishery (using changing mpa locations) */
			if(trigger_tripped){
				bm->MPA[ij][fishery_id] = bm->MPAlist[bm->thisyear][bm->TofY][ij][fishery_id];
				bm->manageindx[fishery_id][mgmtstability_id] = 0;
			}
			break;
		case pet_mpa:	/* Spatial management responds to the size of 
			charismatic species population (using fixed mpas) */
		case cycle_pet_mpa:	/* Spatial management responds to the size of 
			charismatic species population (using changing mpa locations) */
			if(end_trigger_tripped){
				bm->MPA[ij][fishery_id] = bm->MPAendangeredlist[bm->TofY][ij][fishery_id];
				bm->manageindx[fishery_id][mgmtstability_id] = 0;
			}
			break;
		case stock_pet_mpa: /* Spatial management responds to the size of the target
			species for this fishery and the charismatic species populations 
			(using fixed mpas) */
		case cycle_stock_pet_mpa:	/* Spatial management responds to the size of the target
			species for this fishery and the charismatic species populations 
			(using changing mpa locations) */
			if(trigger_tripped){
				temp_scale = bm->MPAlist[bm->thisyear][bm->TofY][ij][fishery_id];
				bm->manageindx[fishery_id][mgmtstability_id] = 0;
			} else
				temp_scale = 1.0;
			if(end_trigger_tripped){
				temp_scale2 = bm->MPAendangeredlist[bm->TofY][ij][fishery_id];
				bm->manageindx[fishery_id][mgmtstability_id] = 0;
			} else
				temp_scale2 = 1.0;
			if(temp_scale < temp_scale2)
				bm->MPA[ij][fishery_id] = temp_scale;
			else
				bm->MPA[ij][fishery_id] = temp_scale2;
			break;
		default:
			quit("No such mpa case defined (%d) - value must be between %d and %d currently\n", 
				flagfcmpa, no_mpa, cycle_stock_pet_mpa);
			break;
		}	
	}

	return;
}

/********************************************************************************************
Check effort cap
*/
void Check_CAP(MSEBoxModel *bm, FILE *llogfp)
{
	int flagchangeCAP, ij, fishery_id, i, CAP_num_changes, now_change, 
		past_change, b, flagcap, flagspeffortmodel, do_debug, do_debug_base;
	double CAP_scale, cap, end_date, CAPmultA, CAPmultB, CAPstart,
		CAPperiod, toteffort, allow_effort, effort_rescale;

	if(bm->debug == debug_effort){
		do_debug_base = 1;
	} else
		do_debug_base = 0;
	
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){

		if(do_debug_base && ((bm->which_fleet == fishery_id) || (bm->which_fleet == No_such_fishery_id))){
			do_debug = 1;
		} else
			do_debug = 0;
		
		cap = bm->FISHERYprms[fishery_id][cap_id];
		flagcap = (int)(bm->FISHERYprms[fishery_id][flagcap_id]);
		flagspeffortmodel = (int)(bm->FISHERYprms[fishery_id][flageffortmodel_id]);

		/* Only finish the check if caps in place */
		if(!flagcap)
			continue;

		flagchangeCAP = (int)(bm->FISHERYprms[fishery_id][flagchangeP_id]);
		CAP_num_changes = (int)(bm->FISHERYprms[fishery_id][P_num_changes_id]);

		if( flagchangeCAP && (bm->dayt >= CAPchange[fishery_id][0][start_id]) && (CAPchange[fishery_id][0][start_id] != 0) ){
			for(i=0; i<CAP_num_changes; i++){
				if( bm->dayt >= CAPchange[fishery_id][i][start_id])
					now_change = i;
			}
			end_date = (CAPchange[fishery_id][now_change][start_id]
				+ CAPchange[fishery_id][now_change][period_id]);
			past_change = now_change - 1;
			CAPmultA = CAPchange[fishery_id][now_change][mult_id];
			if(now_change > 0)
				CAPmultB = CAPchange[fishery_id][past_change][mult_id];
			else
				CAPmultB = 1.0;
			CAPstart = CAPchange[fishery_id][now_change][start_id];
			CAPperiod = CAPchange[fishery_id][now_change][period_id] + small;
			if( end_date < bm->dayt ){
				CAP_scale = CAPmultA;
			} else {
				if( CAPmultA > CAPmultB )
					CAP_scale = CAPmultB + (CAPmultA - CAPmultB) * (bm->dayt - CAPstart)
						/ CAPperiod;
				else
					CAP_scale = CAPmultB - (CAPmultB - CAPmultA) * (bm->dayt - CAPstart)
						/ CAPperiod;
			} 
		} else
			CAP_scale = 1.0;

		cap *= CAP_scale;

		/* Total shots to date */
		toteffort = 0;		
		for(b=0; b<bm->nbox; b++){
			toteffort += bm->CumEffort[fishery_id][b];
		}

		/* Reset effort to days fishing not shots and compare vs the cap */
		if((toteffort + bm->totNewEffort[fishery_id]) > cap){
			/* If cumulative effort plus projected effort > cap then scale back so can't exceed the cap */
			allow_effort = cap - toteffort;
			if(allow_effort < 0)
				allow_effort = 0;

			/* Reset effort */
			for(ij=0; ij<bm->nbox; ij++){
				bm->Effort[ij][fishery_id] *= allow_effort / (bm->totNewEffort[fishery_id] + small);

				//if(do_debug){
					fprintf(llogfp,"Time: %e, %s-%d neweffort: %e (due to cap being exceeded)\n", 
						bm->dayt, bm->fisheryNAME[fishery_id], ij, bm->Effort[ij][fishery_id]);
				//}

			}
		} else if(flagspeffortmodel < readts_effort){
			/* For aggregate fleet models rescale so effort spreed through the year rather than flooding
			   in year start and then sitting idle for majority of the year
			*/
			if((bm->totNewEffort[fishery_id] * 365.0) > cap){
			/* Reset effort so spread through the year */

				fprintf(llogfp,"Time: %e %s effort restreamed to avoid effective cap\n", 
					bm->dayt, bm->fisheryNAME[fishery_id]);

				effort_rescale = cap / (bm->totNewEffort[fishery_id] * 365.0 + small);
				for(ij=0; ij<bm->nbox; ij++){
					bm->Effort[ij][fishery_id] *= effort_rescale;

					//if(do_debug){
						fprintf(llogfp,"Time: %e, %s-%d neweffort: %e (due to cap rescaling)\n", 
							bm->dayt, bm->fisheryNAME[fishery_id], ij, bm->Effort[ij][fishery_id]);
					//}

				}
			}			
		}
	}

	return;
}

/*************************************************************************************************
Port activity corrections - for when not using economic drivers (as that case is dealt with
explicitly in the economics library
*/
void UpdatePortPopulation(MSEBoxModel *bm, FILE *llogfp)
{
	int porti, now_change, i, flagchangePOP, POP_num_changes, past_change;
	double start_pop, POP_scale, end_date, POPmultA, POPmultB, POPstart, POPperiod;

	for(porti=0; porti<bm->K_num_ports; porti++){
		/* No check if active here as needn't be a commerical port to have recreational fishing pressure */

		/* Get population of port fishing and scale it for growth if necessary */
		start_pop = bm->Port_info[porti][population_id];
		flagchangePOP = (int)(bm->Port_info[porti][popchange_id]);
		POP_num_changes = (int)(bm->Port_info[porti][POP_num_changes_id]);
		if( flagchangePOP && (bm->dayt >= bm->POPchange[porti][0][start_id]) && (bm->POPchange[porti][0][start_id] != 0) ){
			for(i=0; i<POP_num_changes; i++){
				if( bm->dayt >= bm->POPchange[porti][i][start_id])
					now_change = i;
			}
			end_date = (bm->POPchange[porti][now_change][start_id] + bm->POPchange[porti][now_change][period_id]);
			past_change = now_change - 1;
			POPmultA = bm->POPchange[porti][now_change][mult_id];
			if(now_change > 0)
				POPmultB = bm->POPchange[porti][past_change][mult_id];
			else
				POPmultB = 1;
			POPstart = bm->POPchange[porti][now_change][start_id];
			POPperiod = bm->POPchange[porti][now_change][period_id] + small;
			
			if( end_date < bm->dayt ){
				POP_scale = POPmultA;
			} else {
				if( POPmultA >= POPmultB ){
					POP_scale = POPmultB + (POPmultA - POPmultB) * (bm->dayt - POPstart)
						/ POPperiod;
				}
				else {
					POP_scale = POPmultB - (POPmultB - POPmultA) * (bm->dayt - POPstart)
						/ POPperiod;
				}
			} 
		} else
			POP_scale = 1.0;

		bm->Port_info[porti][popactive_id] = start_pop * POP_scale;
	}

	return;
}
