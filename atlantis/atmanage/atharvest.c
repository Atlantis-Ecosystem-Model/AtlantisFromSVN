/**********************************************************************************//**
\ingroup atmanage
   File:	atharvest.c
   Author:	Beth Fulton
   Created:	8/8/2004
   Purpose:	C file for fisheries and management models for south east
   Revisions: 8/8/2004 Created from the semanage.c file

			  10/8/2004 moved fisheries activity staus to FisheryActive()

			  20/8/2004 Updated values such as K_num_vert_sp to reflect now a part of
			     the MSEBoxModel structure.

			  22/8/20f04 replaced group specific catch, discards arrays with
			     general bm->FCcaught, bm->FCdiscard arrays

			  16/8/2005 Put	in default case for all switch statements

			  27/9/2005 Added catch and discard time series usage

			  18/2/2006 Added scalars to and tsEvalEx so that didn't get under/over
			     application of catch given different potential activity patterns
				 (at night or in day or all the time etc). Also added CatchSum so
				 can track total catch and discards

			  17/8/2006 Allowed for case where no direct fishing pressure but catch
			     dependent bycatch case (flagdiscard == 4) to run in historical
				 fishing cases

			  19/11/2006 Added forced F mortality option

			  7/3/2007 Added ability to displace historical catch due to MPAs


			  21/05/2008 Bec Gorton
			  Added extra %e to fprintf on line 1439 to get rid of compiler warning.

			  26-05-2008 Bec Gorton
				Changed all references from bm->VERTind to the tracer arrays associated with
				each functional group.

			  6/6/2008 Added volume and timestep corrections to catch_at_age and discards_at_age
			     stored values (so in correct units for use in the assessment model).

			  1/7/2008 Beth Fulton
			  To make fisheries code simpler to carry about moved all dt and cell_vol
			  corrections on Catch and Discards moved to here (atharvest.c)

			  24/11/2008 Bec Gorton
			  Fixed a bug in Catch_Skip_Biology. The bm->Catch array was being updated
			  in the epibenthic layer using the layer index of 5. I have changed this to 0. Also
			  when the totCumCatch was being summed k=5 was being used. I have added a loop to
			  sum over the wc layers.

			  02-02-2009 Bec Gorton
			  Fixed a fprintf statement in Fishing_and_Bycatch that was generating a warning.

              13-01-2010 Bec Gorton
              Updated log messages to match the new code.

              03-05-2010 Bec Gorton
              Changed the code that calculates the SWEPT_scale value to use the start and period of the current change
              not the previous change. Also added code to insert a new change into the Qchange and mFCChange arrays.

			  05-05-2010 Bec Gorton
			  Changed the code that used the mFC value to apply the mFC_scale value before its used. This mFC_scale
			  slot is used to store any scaling that should be applied to implement the broken-stick management strategy.

			  16-08-2011 Beth Fulton
			  Added DependDiscardsTot so that discards dependent on catch could be represented without the
			  full harvest model being used. ALso added the routines Do_Dependent_Discards(),
			  Calc_Dependent_Discards_For_Species() and Calc_Dependent_Discards_For_Other_Species()
			  to do the calculations

			  03-10-2011 Beth Fulton
			  Added TotOldCumCatch[sp][n] to deal with multi-year quota contributions

***************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include <atlantisboxmodel.h>
#include "atharvest.h"
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/**************************************************************************//**
 *	These routines are called from BioProcess() and initialise the fisheries arrays for use in
 *	that cell or layer
 *****************************************************************************/
void  Init_Fisheries_Arrays(MSEBoxModel *bm, int ij, FILE *llogfp)
{
	int k = 0, n = 0, sp = 0;

	if(verbose > 1)
		printf("Initialise fisheries arrays\n");

	/* Discards are what interested in for bycatch as not landed so store it */
	for(k=bm->K_num_fished_sp; k<bm->K_num_fishedtac_sp; k++){
		sp = bm->SPid[k];
		for(n=0; n<bm->K_num_fisheries; n++){
			bm->TotCumCatch[k][n] += bm->Discards[ij][sp][n];

//			fprintf(llogfp, "Time: %e, %s %s box-%d TotCumCatch: %e, Discards: %e \n",
//                bm->dayt, bm->spNAME[sp], bm->fisheryNAME[n], ij,
//                bm->TotCumCatch[k][n] * bm->X_CN * mg_2_kg,
//                bm->Discards[ij][sp][n] * bm->X_CN * mg_2_kg);

		}
	}

	/* For target species its not a given that discards are included TAC accounting */
	if(bm->flagTACincludeDiscard){
		for(k=0; k<bm->K_num_fished_sp; k++){
			sp = bm->SPid[k];
			for(n=0; n<bm->K_num_fisheries; n++){
				bm->TotCumCatch[k][n] += bm->Discards[ij][sp][n];

				/**/
				//if((k == FPO_id) &&  (bm->Discards[ij][sp][n] > 0))
//					fprintf(llogfp, "Time: %e, %s %s box-%d TotCumCatch: %e Discards: %e \n",
//						bm->dayt, bm->spNAME[k], bm->fisheryNAME[n], ij, bm->TotCumCatch[k][n] * bm->X_CN * mg_2_kg,
//						bm->Discards[ij][sp][n] * bm->X_CN * mg_2_kg);
//				/**/


			}
		}
	}

	for(k=0; k<bm->K_num_impacted_sp; k++){
		for(n=0; n<bm->K_num_fisheries; n++){
			bm->CumDiscards[k][n][ij] += bm->Discards[ij][k][n];
			bm->TotCumDiscards[k][n] += bm->Discards[ij][k][n];
			bm->Discards[ij][k][n] = 0.0;
		}
		for(n=0; n<bm->nbox; n++){
			bm->TotCumCatch[k][recfish_id] += bm->RecCatch[n][k];

			/**/
			//if((k == FPO_id) && (bm->RecCatch[n][k] > 0))
//				fprintf(llogfp, "Time: %e, %s %s box-%d TotCumCatch: %e reccatch: %e \n",
//					bm->dayt, bm->spNAME[k], bm->fisheryNAME[recfish_id], n,
//					bm->TotCumCatch[k][recfish_id] * bm->X_CN * mg_2_kg,
//					bm->RecCatch[n][k] * bm->X_CN * mg_2_kg);
			/**/
		}
	}

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(n=0; n<bm->K_num_cohorts; n++){
			bm->FCcaught[sp][n] = 0.0;
			bm->FCdiscard[sp][n] = 0.0;
		}
	}

	/* Rec-fisheries data */
	for(k=0; k<bm->K_num_impacted_sp; k++){
		sp = bm->SPid[k];
		for(n=0; n<bm->nbox; n++){
			bm->TotCumRecCatch[k] += bm->RecCatch[n][k];
			bm->RecCatch[n][k] = 0;
		}
	}

	return;
}

/**************************************************************************//**
 *
 *****************************************************************************/
void  Init_Fisheries_Layer_Arrays(MSEBoxModel *bm, int ij, int nl, FILE *llogfp)
{
	int k = 0, n = 0;

	if(verbose > 1)
		printf("Initialise fisheries arrays\n");

	for(k=0; k<bm->K_num_fished_sp; k++){
		for(n=0; n<bm->K_num_fisheries; n++){

			bm->TripCatch[k][n] += bm->Catch[ij][k][n][nl];
			bm->TotCumCatch[k][n] += bm->Catch[ij][k][n][nl];
			bm->TotCumBiCatch[k][n] += bm->Catch[ij][k][n][nl];
			bm->CumCatch[k][n][ij][nl] += bm->Catch[ij][k][n][nl];

			/**/
		//	if(k == FPO_id &&  bm->Catch[ij][k][n][nl] > 0)
			//	fprintf(llogfp, "Time: %e, %s %s box-%d-%d TotCumCatch: %e (regcatch: %e) Catch: %e\n",
			//		bm->dayt, bm->spNAME[k], bm->fisheryNAME[n], ij, nl, bm->TotCumCatch[k][n] * bm->X_CN * mg_2_kg, RegCatch[n][0][0][k], bm->Catch[ij][k][n][nl] * bm->X_CN * mg_2_kg);
			/**/
//
//                fprintf(llogfp, "Time: %e, %s %s box-%d-%d uncorrectTotCumCatch: %e, TotCumCatch: %e TotCumBiCatch: %e, CumCatch: %e, Catch: %e\n",
//                        bm->dayt, bm->spNAME[k], bm->fisheryNAME[n],
//                        ij, nl,
//                        bm->TotCumCatch[k][n],
//                        bm->TotCumCatch[k][n] * bm->X_CN * mg_2_kg,
//                        bm->TotCumBiCatch[k][n],
//                        bm->CumCatch[k][n][ij][nl],
//                        bm->Catch[ij][k][n][nl] * bm->X_CN * mg_2_kg);

			bm->Catch[ij][k][n][nl] = 0.0;
		}
	}
	return;
}
/**************************************************************************//**
 *	This array is called from the main loop after the all the biology is done.
 *	It updates the LastCatch array (for use in calculating recent CPUE) and
 *  manages the CatchQueue (so can do a running average for LastCatch)
 *
 *	Assumes all ids to be reset sit within the pBox->fstat vector
 *****************************************************************************/
void    UpdateTempCatchArray(MSEBoxModel *bm, FILE *llogfp)
{
	int k = 0, n = 0, ij = 0, nl = 0;
	int d = bm->K_num_catchqueue-1;
	double list_length = (double)(bm->K_num_catchqueue);

	/* Obviously for the first k_length_catchqueue time steps you
	   really not taking anything off the queue, just building it up,
	   so fill it up initially with the first value over and over.

	   Also setting up first value of LastCatch to work from.
     */
	if(bm->t < (2.0 * bm->dt)){
		for(k=0; k<bm->K_num_fished_sp; k++){
			for(n=0; n<bm->K_num_fisheries; n++){
				for(ij=0; ij<bm->nbox; ij++){

					/* Set up the catch queue */
					for(d=0; d<bm->K_num_catchqueue; d++){
						bm->CatchQueue[k][n][ij][d] = 0;
						for(nl=0; nl<bm->boxes[ij].nz; nl++){
							bm->CatchQueue[k][n][ij][d] += (bm->Catch[ij][k][n][nl] / list_length);
						}
					}

					/* Store the first value of LastCatch (could simply sum over the catch
					   too, but hard to guess which is faster when both numlayers and
					   queue length can vary so stick with queue length here - once off
					   calculation so not too expensive anyway).
				     */
					bm->LastCatch[k][n][ij] = 0.0;
					for(d=0; d<bm->K_num_catchqueue; d++){
						bm->LastCatch[k][n][ij] += bm->CatchQueue[k][n][ij][d];
					}
				}
			}
		}

	} else {
		/* Standard case - once queue initialised */
		for(k=0; k<bm->K_num_fished_sp; k++){
			for(n=0; n<bm->K_num_fisheries; n++){
				for(ij=0; ij<bm->nbox; ij++){
					bm->LastCatch[k][n][ij] -= bm->CatchQueue[k][n][ij][d];

					/* Shift everything along the CatchQueue one spot */
					for(d=0; d<bm->K_num_catchqueue-1; d++){
						bm->CatchQueue[k][n][ij][d+1]=bm->CatchQueue[k][n][ij][d];
					}
					/* Reinitialise first (most recent) spot in the queue as about to fill it */
					bm->CatchQueue[k][n][ij][0] = 0;

					for(nl=0; nl<bm->boxes[ij].nz; nl++){
						bm->CatchQueue[k][n][ij][0] += (bm->Catch[ij][k][n][nl] / list_length);
					}

					/* Update LastCatch */
					bm->LastCatch[k][n][ij] += bm->CatchQueue[k][n][ij][0];

				}
			}
		}
	}
	return;
}
/**************************************************************************//**
 *	This array is called from the main loop after the fisheries statistics have been output.
 *	It resets the pools so cumulative storage can be restarted.
 *
 *	Assumes all ids to be reset sit within the pBox->fstat vector
 *****************************************************************************/
void refresh_FC(MSEBoxModel *bm)
{
	int b = 0, id = 0;

	if(verbose)
		printf("Resetting fisheries statistics\n");


	for(b=0; b<bm->nbox; b++){
		for(id=bm->min_fstatid; id<bm->max_fstatid+1; id++){
			bm->boxes[b].fishstat[id] = 0;
		}
	}
}

/**************************************************************************//**
 *	This subroutine determines which consumer groups and fisheries are active,
 *	light limitation prevents the primary producers from being active at night.
 *	A 2 indicates no preference, 1 = day, 0 = night and 3 = fishery not implemented.
 *****************************************************************************/
void FisheryActive(MSEBoxModel *bm, FILE *llogfp)
{
	int nf = 0;

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		if((bm->FISHERYprms[nf][fisheriesflagactive_id] == 2) || (bm->flagday == bm->FISHERYprms[nf][fisheriesflagactive_id]))
			bm->FISHERYprms[nf][fisheriesactive_id] = 1;
		else
			bm->FISHERYprms[nf][fisheriesactive_id] = 0;
	}

	return;
}


/**************************************************************************//**
 *	Fishing mortality for target groups (vertebrate and invertebrate.
 *	This subroutine works out the pressure put on the groups
 *	impacted by fishing and then determines the numbers caught and discarded.
 *	It incorporates fishing induced incidental mortality on fish and invertebrates.
 *****************************************************************************/
void Fishing_And_Bycatch(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SC, double RC, double NUMS,
			 double **FishingRes, double *numsdead, double *waste, int maxdeep, int totaldeep, int nz)
{
	double FC_scale = 0, w_on_a = 0, li_a = 0, li_b = 0, step1 = 0, step2 = 0, end_date = 0, wi = 0, li = 0, loadDetFC = 0,
		sel1 = 0, sel2 = 0, addlsm = 0, addsigma = 0, discard_scale1 = 0, discard_scale2 = 0, discard_scale3 = 0,
		thresh_li = 0,sel_temp1 = 0, FCillegal = 0, FCwaste = 0,	FCescape = 0, Ka_escape = 0, Kb_escape = 0,
		FCtoDR = 0, loadFFC = 0, SPtoFC = 0, FCvol = 0,	FCpressure = 0, sel = 0, sel_b = 0, sel_lsm = 0,
		sel_sigma = 0, QmultA = 0, QmultB = 0, Qstart = 0, Qperiod = 0, sel_temp2 = 0, q_scale = 0, q = 0,
		p_fished = 0, pop_prop = 0, k_patchcover = 0, fishing = 0, age_catch = 0, discards = 0, Wgt = 0,
		distrib_scale = 0, Dens = 0, Biom = 0, deadnums = 0, vertdistrib = 0, age_discard = 0, sel_temp = 0,
		x = 0, y = 0, vert_scale = 0, swept_area = 0, SWEPTmultA = 0, SWEPTmultB = 0, SWEPTstart = 0,
		SWEPTperiod = 0, SWEPT_scale = 0, q_pos_scale = 0, age_scale_catch = 0, loadFC = 0, tsEvaled = 0,
		tsDetFC = 0, FCdiff = 0, step3 = 0, active_scale = 0, ts_dtscale = 0, biomCarryOver = 0,
		disCarryOver = 0, gear_change_scale = 0, discard_change_scale = 0, mFC = 0, mFCmultA = 0, survivors = 0,
		mFCmultB = 0, mFCstart = 0, mFCperiod = 0, mFC_scale = 0, quota = 0, saleprice = 0,
		maxsaleprice = 0, prop_dis_dead = 0, report_scale = 0, flagrecfish = 0, prop_spawn = 0, loadDetFCorig = 0,
		prop_adjust = 0, mpa_scale = 0, mpa_losses = 0, histcatch = 0, mpa_infringe = 0, mgmt_scale = 0,
		fishery_start = 0, fishery_end = 0, scaler = 0, catch_step = 0;
	int i = 0, j = 0, flagspescapement = 0, flagspdiscard = 0, spcat = 0, nf = 0, sp = 0, desired_chrt = 0, mustkeep = 0,
		flagQchange = 0, flagsphabitat = 0, flagchangeSEL = 0, SEL_num_changes = 0, flagchangeDISCRD = 0, larger_extant = 0,
		DISCRD_num_changes = 0, Q_num_changes = 0, now_change = 0, sel_curve = 0, this_stock = 0, past_change = 0,
		sel_curveB = 0, stage = 0, age_mat = 0, flagspfish = 0, flagactive = 0, access_thru_wc = 0,
		flagmanage = 0, flagchangeSWEPT = 0, SWEPT_num_changes = 0, fishery_dempel = 0, sp_dempel = 0,
		sp_stock_type = 0, diff = 0, relk = 0, flagimposecatch = 0, boxkey_id = 0, ts_id = 0, flagF = 0, mFC_num_changes = 0,
		depend_dis = 0, mFC_start_age = 0, adbox = 0, chkbox = 0, flagfcmpa = 0, impose_catch_depend_discard = 0;
	int do_debug = 0, do_debug_dis = 0, do_debug_orig = 0, do_debug_dis_orig = 0, do_debug_econ = 0, do_debug_econ_orig = 0;

	/* Comment out the debug flags for speed - only uncomment as needed */
	if(((bm->debug == debug_fishing) || (bm->debug == debug_histfishing)) && ((guildcase == bm->which_check) || (bm->which_check == not_tracking_flux)) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox)) && (bm->dayt >= bm->checkstart) && (bm->dayt <= bm->checkstop)){
		do_debug_orig = 1;
	} else
		do_debug_orig = 0;

	if((bm->debug == debug_discard) && ((guildcase == bm->which_check) || (bm->which_check == not_tracking_flux)) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox)) && (bm->dayt >= bm->checkstart) && (bm->dayt <= bm->checkstop)){
		do_debug_dis_orig = 1;
	} else
		do_debug_dis_orig = 0;

	if((((bm->debug == debug_econeffort) && (!bm->debug_it)) || (bm->debug == debug_econ)) && ((guildcase == bm->which_check) || (bm->which_check == not_tracking_flux)) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox)) && (bm->dayt >= bm->checkstart) && (bm->dayt <= bm->checkstop)){
		do_debug_econ_orig = 1;
	} else
		do_debug_econ_orig = 0;

	//fprintf(llogfp,"Time: %e, %s, do_debug_orig: %d (debug: %d which_check: %s, checkbox: %d, checkstart: %e, checkstop: %e\n", 
	//	bm->dayt, bm->spNAME[guildcase], do_debug_orig, bm->debug, bm->spNAME[bm->which_check], bm->checkbox, bm->checkstart, bm->checkstop);

	if(verbose > 1)
		printf("Fishing and Bycatch\n");

	if(do_debug_orig || do_debug_dis_orig)
		fprintf(llogfp, "Fishing and bycatch %d:%d, SC = %.20e, RC = %.20e, NUMS = %.20e\n", guildcase, chrt, SC, RC, NUMS);

	loadFFC = 0.0;

	ts_dtscale = 86400.0 / bm->dt;  // As timeseries generating code assumes timestep of 86400 timestep

	FC_scale = 1.0;
	flagspfish = 1;
	access_thru_wc = 0;

	x = bm->boxes[bm->current_box].inside.x;
	y = bm->boxes[bm->current_box].inside.y;
	/* Determine local biomass for vertebrates (invertebrates assume SC entry = Biomass */
	if(guildcase < bm->K_num_vert_sp){
		Wgt = SC + RC;
		if(Wgt < small_num)
			Wgt = small_num;     /* To avoid divide by zero problems - Biom will
							    still be zero as NUMS will be zero in this instance too	*/
		Dens = NUMS / (bm->cell_vol + small_num);
		Biom = Wgt * Dens;
	} else if (bm->SP_prms[guildcase][isepiben_id]){
		Biom = SC / wcLayerThick;
		Wgt = 1.0;
	} else {
		Biom = SC;
		Wgt = 1.0;
	}

	/* Initilise returns */
	for(i=0; i<bm->K_num_fisheries; i++){
		for(j=0; j<DiscardsAtAge_result_id+1; j++)
			FishingRes[i][j] = 0.0;
	}
	*waste = 0.0;
	*numsdead = 0.0;

	spcat = bm->SPtoCATid[guildcase];
	li_a = bm->SP_prms[guildcase][li_a_id];
	li_b = 1.0 / (bm->SP_prms[guildcase][li_b_id] + small_num);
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
		wi = (Wgt * k_wetdry * bm->X_CN) / 1000.0;
		w_on_a = wi / (li_a + small_num);
		li = pow(w_on_a, li_b);

		vert_scale = bm->boxes[bm->current_box].vert_vdistrib[spcat][stage][bm->current_layer];

	} else {
		li = 1.0;

		if(guildcase < bm->K_num_impacted_sp)
			vert_scale = bm->boxes[bm->current_box].vert_vdistrib[spcat][stage][bm->current_layer];
		else
			vert_scale = 1.0;
	}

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

	deadnums = 0.0;

	if(!bm->flagincidmort && !flagspfish && !bm->flagfinfish) {
		/* Nothing to actually do so stop now */
		return;
	}
	else {
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			gear_change_scale = 1.0;
			discard_change_scale = 1.0;
			SPtoFC = 0;
			flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
			flagmanage = (int)(bm->FISHERYprms[nf][flagmanage_id]);
			fishery_end = bm->FISHERYprms[nf][tEnd_id];
			fishery_start = bm->FISHERYprms[nf][tStart_id];

			/* Check if fishery even allowed - fishery may not have started yet or may have been
			   ended by legislation (e.g. international fisheries kicked out of EEZ
		     */
			if((bm->dayt < fishery_start) || (bm->dayt > fishery_end))
				continue;

			if(do_debug_orig && (bm->which_fleet < bm->K_num_fisheries)){
				if(bm->which_fleet == nf)
					do_debug = 1;
				else
					do_debug = 0;
			} else if(do_debug_orig){
				/* As must mean which fleet >= K_num_fisheries */
				do_debug = 1;
			}

			if(do_debug_dis_orig && (bm->which_fleet < bm->K_num_fisheries)){
				if(bm->which_fleet == nf)
					do_debug_dis = 1;
				else
					do_debug_dis = 0;
			} else if(do_debug_dis_orig){
				/* As must mean which fleet >= K_num_fisheries */
				do_debug_dis = 1;
			}

			//if(do_debug_econ_orig && (bm->which_fleet < bm->K_num_fisheries)){
			if(do_debug_econ_orig && (bm->FISHERYprms[nf][flageffortmodel_id] > rec_econ_model)){
				if(bm->which_fleet == nf)
					do_debug_econ = 1;
				else
					do_debug_econ = 0;
			} else if(do_debug_econ_orig){
				/* As must mean which fleet >= K_num_fisheries */
				do_debug_econ = 1;
			}

			//fprintf(llogfp,"Time: %e, do_debug_orig: %d, do_debug: %d\n", bm->dayt, do_debug_orig, do_debug);

			/* Check for imposed catch and dependent discards */
			flagspdiscard = (int)(bm->SP_FISHERYprms[sp][nf][flagdiscard_id]);

			if(flagspdiscard == depend_discard)
				depend_dis = 1;
			else
				depend_dis = 0;

			flagimposecatch = (int)(bm->SP_FISHERYprms[guildcase][nf][flagimposecatch_id]);
			if((bm->dayt < bm->SP_FISHERYprms[guildcase][nf][imposecatchstart_id]) || (bm->dayt > bm->SP_FISHERYprms[guildcase][nf][imposecatchend_id]))
				flagimposecatch = 0;

			if(flagimposecatch || depend_dis)
				boxkey_id = BoxKeyMap[bm->current_box][catchkey_id];

			if(flagimposecatch && (guildcase >= bm->K_num_fished_sp)){
					quit("%s can not have catch imposed, use another option or recode\n", bm->spNAME[guildcase]);
			}
			histcatch = 0;

			/*
			if(do_debug){
				fprintf(llogfp, "Time: %e Calculate Catch %s:%d, Biom = %.20e, stage = %d, fishery = %s, flagimposecatch = %d, depend_dis = %d\n",
						bm->dayt, FunctGroupArray[sp].groupCode, chrt, Biom, stage, bm->fisheryNAME[nf], flagimposecatch, depend_dis);
			}
			*/

			/* Check for use of fishing mortalities */
			flagF = (int)(bm->SP_FISHERYprms[guildcase][nf][flagF_id]);

			/* To short cut the loop when can't catch anything skip ahead - including when no incidental
			mortality don't continue longer than is necessary for targeted fishing */
			if((!flagimposecatch) && (!bm->SP_FISHERYprms[sp][nf][q_id]) && (!depend_dis) && (!flagF) && (!bm->flagincidmort && (bm->FISHERYtarget[nf][spcat] < 1)))
				continue;

			/**** Do actual fisheries calculations *******************************************/
			/* Check to see if fishery active in this box and at this time of day if
			not go on to next fishery */
			flagactive = (int)(bm->FISHERYprms[nf][fisheriesactive_id]);

			if(!flagactive){
				continue;
			}

			mpa_losses = 0.0;
			if(!flagimposecatch && !flagF){
				/* Determine how much of the effort in the box is applied actually at this depth.
				If considering a an area that is too shallow to have all
				the water column layers present	rescale (done in set-up, result read-in here */
				vertdistrib = Effort_vdistrib[bm->current_box][bm->current_layer][nf];

				/* Read total effort for the box from effort matrix and adjust for depth using
				vertdistrib value from above. Also check if pressure is now zero, if it is skip to next
				fishery */
				FCpressure =  bm->Effort[bm->current_box][nf] * vertdistrib;

				/**/
				if((do_debug) && (bm->newweek)){
					fprintf(llogfp,"guildcase: %s:%d, nf: %s, Effort[%d][%s]: %.20e, FCpressure: %.20e, vertdistrib: %.20e, current_layer: %d\n",
						bm->spNAME[guildcase], chrt, bm->fisheryNAME[nf], bm->current_box, bm->fisheryNAME[nf], bm->Effort[bm->current_box][nf], FCpressure, vertdistrib, bm->current_layer);
				}
				/**/

				if(!FCpressure && !depend_dis){
					continue;
				}

				/* Calculate selectivity - size based only applies to vertebrates not
				the biomass pool invertebrates */
				flagchangeSEL = (int)(bm->FISHERYprms[nf][flagchangeSEL_id]);
				SEL_num_changes = (int)(bm->FISHERYprms[nf][SEL_num_changes_id]);
				sel_curve = (int)(bm->FISHERYprms[nf][selcurve_id]);

				if( flagchangeSEL && (bm->dayt >= SELchange[nf][0][start_id]) && (SELchange[nf][0][start_id] != 0) ){
					for(i=0; i<SEL_num_changes; i++){
						if( bm->dayt >= SELchange[nf][i][start_id])
							now_change = i;
					}
					sel_curve = (int)(SELchange[nf][now_change][selcurvechange_id]);
					past_change = now_change - 1;
					if(now_change > 0)
						sel_curveB = (int)(SELchange[nf][past_change][selcurvechange_id]);
					else
						sel_curveB = (int)(bm->FISHERYprms[nf][selcurve_id]);
					if(sel_curve == sel_curveB){
						addlsm = SELchange[nf][now_change][addlsm_id];
						addsigma = SELchange[nf][now_change][addsigma_id];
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
							sel_b = bm->FISHERYprms[nf][sel_b_id];
							sel_lsm = bm->FISHERYprms[nf][sel_lsm_id];
							sel_temp = 1.0 / ( 1.0 + exp(-sel_b * (li - sel_lsm)));
							sel_b = bm->FISHERYprms[nf][sel_b_id] + addsigma;
							sel_lsm = bm->FISHERYprms[nf][sel_lsm_id] + addlsm;
							sel = 1.0 / ( 1.0 + exp(-sel_b * (li - sel_lsm)));
							addlsm = sel - sel_temp;
							break;
						case q_norm_id:	/* Dynamic so selectivity based on size, normal */
							sel_lsm = bm->FISHERYprms[nf][sel_normlsm_id];
							sel_sigma = bm->FISHERYprms[nf][sel_normsigma_id];
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
							sel_temp = exp(step2);
							sel_lsm = bm->FISHERYprms[nf][sel_normlsm_id] + addlsm;
							sel_sigma = bm->FISHERYprms[nf][sel_normsigma_id] + addsigma;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
							sel = exp(step2);
							addlsm = sel - sel_temp;
							break;
						case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
							sel_lsm = bm->FISHERYprms[nf][sel_lognormlsm_id];
							sel_sigma = bm->FISHERYprms[nf][sel_lognormsigma_id];
							sel_temp = lognorm_distrib(sel_lsm, sel_sigma, li);
							sel_lsm = bm->FISHERYprms[nf][sel_lognormlsm_id] + addlsm;
							sel_sigma = bm->FISHERYprms[nf][sel_lognormsigma_id] + addsigma;
							sel = lognorm_distrib(sel_lsm, sel_sigma, li);
							addlsm = sel - sel_temp;
							break;
						case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
							sel_lsm = bm->FISHERYprms[nf][sel_gammalsm_id] + small_num;
							sel_sigma = bm->FISHERYprms[nf][sel_gammasigma_id];
							step1 = sel_lsm * sel_lsm + 4.0 * sel_sigma * sel_sigma;
							step2 = (sqrt(step1) - sel_lsm) / 2.0 + small_num;
							sel_temp = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
							sel_lsm = bm->FISHERYprms[nf][sel_gammalsm_id] + addlsm + small_num;
							sel_sigma = bm->FISHERYprms[nf][sel_gammasigma_id] + addsigma;
							step1 = sel_lsm * sel_lsm + 4.0 * sel_sigma * sel_sigma;
							step2 = (sqrt(step1) - sel_lsm) / 2.0 + small_num;
							sel = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
							addlsm = sel - sel_temp;
							break;
						case q_bimodal_id:	/* Bimodal "normal" selectivity curve based on size */
							sel_lsm = bm->FISHERYprms[nf][sel_bilsm1_id];
							sel_sigma = bm->FISHERYprms[nf][sel_bisigma_id];
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
							sel_temp1 = exp(step2);
							sel_lsm = bm->FISHERYprms[nf][sel_bilsm2_id] + addlsm;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
							sel_temp2 = exp(step2);
							sel_temp = max(sel_temp1, sel_temp2);
							sel_lsm = bm->FISHERYprms[nf][sel_bilsm1_id] + addlsm;
							sel_sigma = bm->FISHERYprms[nf][sel_bisigma_id] + addsigma;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
							sel1 = exp(step2);
							sel_lsm = bm->FISHERYprms[nf][sel_bilsm2_id] + addlsm;
							step1 = li - sel_lsm;
							step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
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
				if(sp == WHB_id || sp == WHT_id || (sp == PIN_id && nf != cullPIN_id)){
					sel_curve = 2;
				}

				switch(sel_curve)
				{
				case q_const_id:	/* Group specific constant */
					sel = bm->SP_FISHERYprms[sp][nf][sel_id] + addlsm;
					break;
				case q_ageconst_id:	/* Constant proportion of maturity stage - also used for stages in cephalopods */
					sel = selectivity[sp][nf][stage] + addlsm;
					break;
				case q_logistic_id:	/* Dynamic so selectivity based on size, logistic */
					sel_b = bm->FISHERYprms[nf][sel_b_id] + addsigma;
					sel_lsm = bm->FISHERYprms[nf][sel_lsm_id] + addlsm;
					sel = 1.0 / ( 1.0 + exp(-sel_b * (li - sel_lsm)));
					break;
				case q_norm_id:	/* Dynamic so selectivity based on size, normal */
					sel_lsm = bm->FISHERYprms[nf][sel_normlsm_id] + addlsm;
					sel_sigma = bm->FISHERYprms[nf][sel_normsigma_id] + addsigma;
					step1 = li - sel_lsm;
					step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
					sel = exp(step2);
					break;
				case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
					sel_lsm = bm->FISHERYprms[nf][sel_lognormlsm_id] + addlsm;
					sel_sigma = bm->FISHERYprms[nf][sel_lognormsigma_id] + addsigma;
					sel = lognorm_distrib(sel_lsm, sel_sigma, li);
					break;
				case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
					sel_lsm = bm->FISHERYprms[nf][sel_gammalsm_id] + addlsm + small_num;
					sel_sigma = bm->FISHERYprms[nf][sel_gammasigma_id] + addsigma;
					step1 = sel_lsm * sel_lsm + 4.0 * sel_sigma * sel_sigma;
					step2 = (sqrt(step1) - sel_lsm) / 2.0 + small_num;
					sel = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
					break;
				case q_knife_id: /* Knife edged */
					if(sp < CEPguild_id){
						/* For vertebrates check to see if over minimum length */
						sel_lsm = selectivity[sp][nf][juv_id];;
						if(li < sel_lsm)
							sel = 0.0;
						else
							sel = selectivity[sp][nf][adult_id] + addlsm;
					} else {
						/* For invertebrates assume all equally available as no size check possible */
						sel = bm->SP_FISHERYprms[sp][nf][sel_id] + addlsm;
					}
					break;
				case q_bimodal_id:	/* Bimodal "normal" selectivity curve based on size */
					sel_lsm = bm->FISHERYprms[nf][sel_bilsm1_id] + addlsm;
					sel_sigma = bm->FISHERYprms[nf][sel_bisigma_id] + addsigma;
					step1 = li - sel_lsm;
					step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
					sel1 = exp(step2);
					sel_lsm = bm->FISHERYprms[nf][sel_bilsm2_id] + addlsm;
					step1 = li - sel_lsm;
					step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
					sel2 = exp(step2);
					sel = max(sel1, sel2);
					break;
				default:
					quit("No such selectivity curve defined (%d) - value must be between 0 and 6 currently\n", sel_curve);
					break;
				}
				if(addlsm != 0)
					gear_change_scale *= 1.0 / (fabs(addlsm) + small_num);

				/* Ensure selecitivity is bounded between zero and one */
				if(sel > 1.0)
					sel = 1.0;
				if(sel < 0.0)
					sel = 0.0;

				/* Correct for gear selectivity and check if pressure is now zero, if it is skip to next
				fishery */
				FCpressure = FCpressure * sel;

				if(do_debug && bm->newweek){
					fprintf(llogfp,"Fishing after selectivity - guildcase: %s-%d, box%d FCpressure: %e, sel: %e, sel_curve: %d, sel[%s][%d]: %e\n",
						bm->spNAME[guildcase], chrt, bm->current_box, FCpressure, sel, sel_curve, bm->fisheryNAME[nf], selcurve_id, bm->FISHERYprms[nf][selcurve_id]);
				}

				if(!FCpressure && !depend_dis){
					continue;
				}

				/* Calculate catchability */
				flagQchange = (int)(bm->SP_FISHERYprms[sp][nf][flagQchange_id]);
				Q_num_changes = (int)(bm->SP_FISHERYprms[sp][nf][Q_num_changes_id]);
				if(flagQchange && (bm->dayt >= Qchange[spcat][nf][0][start_id]) && (Qchange[spcat][nf][0][start_id] != 0)){
					for(i=0; i<Q_num_changes; i++){
						if( bm->dayt >= Qchange[spcat][nf][i][start_id])
							now_change = i;
					}
					end_date = (Qchange[spcat][nf][now_change][start_id]
						+ Qchange[spcat][nf][now_change][period_id]);
					past_change = now_change - 1;
					QmultA = Qchange[spcat][nf][now_change][mult_id];
					if(now_change > 0)
						QmultB = Qchange[spcat][nf][past_change][mult_id];
					else
						QmultB = 1.0;
					Qstart = Qchange[spcat][nf][now_change][start_id];
					Qperiod = Qchange[spcat][nf][now_change][period_id] + small_num;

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
				q = bm->SP_FISHERYprms[sp][nf][q_id] * q_scale;

				/**
				if(guildcase == FDD_id){
					fprintf(llogfp,"time: %e, sp: %s, chrt: %d, nf: %s, box: %d-%d, q: %e, q_id: %e, q_scale: %e)\n",
						bm->dayt, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], bm->current_box, bm->current_layer, q, bm->SP_FISHERYprms[sp][nf][q_id], q_scale);
				}
				**/

				/* If can't catch the group skip ahead */
				if(!q){
					continue;
				}


				/* If have seasonal spawning spatial closures or trading off TAC and spatial closures
				   and closures in place adjust q to mimic effects
				*/
				flagfcmpa = (int)(bm->FISHERYprms[nf][flagmpa_id]);
				if(bm->SP_FISHERYprms[sp][nf][TACvsMPA_id] || (flagfcmpa == mix_fix_rolling_mpa) || (flagfcmpa == spawn_closure)){
					if(bm->SP_prms[sp][spawn_now_id]){
						/* In the spawning season then adjust q if a reproductively mature adult age class */
						if(sp < bm->K_num_vert_sp)
							prop_spawn = bm->scaled_FSPB[sp][chrt];
						else if(stage)
							prop_spawn = 1;
						else
							prop_spawn = 0;
						prop_spawn *= bm->SP_FISHERYprms[sp][nf][prop_spawn_close_id];
						prop_adjust = (1 - prop_spawn);
						q *= prop_adjust;
					}
				}

				/* Availability - take account of position of fishing in the water column.
				If the gear's position doesn't match the position of the vertebrates
				then reduce the catch accordingly */
				fishery_dempel = (int)(bm->FISHERYprms[nf][flagdempelfishery_id]);
				sp_dempel = (int)(bm->SP_prms[sp][flagdem_id]);
	 			if((sp_dempel != fishery_dempel) && (access_thru_wc < 1))
					q_pos_scale = k_mismatch;
				else
					q_pos_scale = 1.0;
				FCpressure = FCpressure * q_pos_scale;

				if(do_debug && bm->newweek){
					fprintf(llogfp,"Correct for positional avail - %s by %s in %d fishery_dempel: %d, access_thru_wc: %d, k_mismatch: %e, q_pos_scale: %e\n",
						bm->spNAME[sp], bm->fisheryNAME[nf], bm->current_box, fishery_dempel, access_thru_wc, k_mismatch, q_pos_scale);
					fprintf(llogfp, "Fishing Pressure after Availability - FCpressure = %e\n", FCpressure);
				}

				/* Availability - take account of area fished */
				flagsphabitat = (int)(bm->SP_FISHERYprms[sp][nf][flaghabitat_id]);
				p_fished = p_fishi[guildcase][stage][nf];

				switch(flagsphabitat) {
				case homog_habitat_pressure: /* Fishery and species dsitributions homogeneous, only area of
						overlap determines availability. Include catchability q in expression here
						too as can't include it serperately above as then would be double
						accounting of it if use other flagsphabitat case (where its used inside
						the availbility calculations */
				    scaler =  p_fished * q;
					break;
				case ellis_habitat_pressure: /* Use Ellis and Pantus two stage model to determine proportion of population
						fished	(as assuming habitat and fishing can be patchy) where
						p_fished = probabiltity that trawl point is within the population's area
						k_patchcover = level of cover in the patch
						k_pattern = distribution of fishing (so 0 if Poission, -1 if uniform)
						k_patches = total number of patches per box. Currently assumed to = 2
						   (fished and not fished)
						pop_prop = proportion untouched by fishing (i.e. 1 - availability) */
					k_patchcover = k_cover[nf][bm->current_box] / (p_fished + small_num);
					pop_prop = p_fished * exp(-k_patchcover * log(1.0 + q * k_pattern)
						/ (k_pattern + small_num)) + 1.0 - p_fished;
					scaler =  (1.0 - min(1.0, pow(pop_prop, k_patches)));
					break;
				default:
					quit("No such habitat patchiness algorithm defined (%d) - value must be between 0 and 1 currently\n", flagsphabitat);
					break;

				}
				/**/
				if (do_debug && bm->newweek) {
					fprintf(llogfp, "Correct for habitat avail - %s by %s in %d flagsphabitat: %d, p_fished: %e, q = %e, areaScaler: %e\n",
							bm->spNAME[sp], bm->fisheryNAME[nf], bm->current_box, flagsphabitat, p_fished, q, scaler);
				}
				/**/
				FCpressure = FCpressure * scaler;


                /**/
                if (do_debug && bm->newweek) {
                    fprintf(llogfp, "Fishing Pressure after area fished - FCpressure = %e\n", FCpressure);
                }
                /**/



//				/**/
//				if(do_debug && bm->newweek){
//					fprintf(llogfp,"%s by %s in %d FCpressure: %e, fishery_dempel: %d, access_thru_wc: %d, k_mismatch: %e, q_pos_scale: %e\n",
//						bm->spNAME[sp], bm->fisheryNAME[nf], bm->current_box, FCpressure, fishery_dempel, access_thru_wc, k_mismatch, q_pos_scale);
//				}
//				/**/


				/* Area correct the effort estimate - effort read in as number of events
				per day per box, now multiply by swept area of each event and
				divide by area the fishery can access to get it into m-3 so matches biomass units */

				/* Calculate swept_area */
				flagchangeSWEPT = (int)(bm->FISHERYprms[nf][flagchangeSWEPT_id]);
				SWEPT_num_changes = (int)(bm->FISHERYprms[nf][SWEPT_num_changes_id]);
				swept_area = bm->FISHERYprms[nf][swept_area_id];

				if( flagchangeSWEPT && (bm->dayt >= SWEPTchange[nf][0][start_id]) && (SWEPTchange[nf][0][start_id] != 0) ){
					for(i=0; i<SWEPT_num_changes; i++){
						if( bm->dayt >= SWEPTchange[nf][i][start_id])
							now_change = i;
					}
					end_date = (SWEPTchange[nf][past_change][start_id]
						+ SWEPTchange[nf][past_change][period_id]);
					past_change = now_change - 1;
					SWEPTmultA = SWEPTchange[nf][now_change][mult_id];
					if(now_change > 0)
						SWEPTmultB = SWEPTchange[nf][past_change][mult_id];
					else
						SWEPTmultB = 1.0;
					SWEPTstart = SWEPTchange[nf][now_change][start_id];
					SWEPTperiod = SWEPTchange[nf][now_change][period_id] + small_num;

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
				FCvol = bm->cell_vol * FC_hdistrib[bm->current_box][nf];
				FCpressure *= swept_area / (FCvol + small_num);

//				/**/
//				if(do_debug && bm->newweek){
//					fprintf(llogfp,"Calculate swept area - guildcase: %s, by %s in box%d, q_pos_scale: %e, FCpressure: %e, q: %e, p_fished: %e, swept_area: %e\n",
//						bm->spNAME[guildcase], bm->fisheryNAME[nf], bm->current_box,
//						q_pos_scale, FCpressure, q, swept_area);
//				}
//				/**/

				/**/
				if(do_debug && bm->newweek){
                    fprintf(llogfp,"Fishing correct for swept area - guildcase: %s, by %s in box%d, FCpressure: %e, swept_area: %e\n",
                        bm->spNAME[guildcase], bm->fisheryNAME[nf], bm->current_box,
                        FCpressure, swept_area);
                }

				/* Check if pressure is now zero, if it is skip to next fishery */
				if(!FCpressure && !depend_dis){
					continue;
				}

				/* Fisheries escapement - those fish that escape alive and so are effectively
				never caught */
				flagspescapement = (int)(bm->SP_FISHERYprms[sp][nf][flagescapement_id]);
				switch(flagspescapement){
				case no_escape:	/* No escapement all returns are discards and are dead */
					FCescape = 0;
					break;
				case fixed_escape:	/* Fixed proportion escape alive */
					FCescape = bm->SP_FISHERYprms[sp][nf][p_escape_id];
					break;
				case size_escape:	/* Size based */
					Ka_escape = bm->SP_FISHERYprms[sp][nf][Ka_escape_id];
					Kb_escape = bm->SP_FISHERYprms[sp][nf][Kb_escape_id];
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
				FCpressure = FCpressure * (1.0 - FCescape);

				/* Check if pressure is now zero, if it is skip to next fishery */
				if(do_debug && bm->newweek){
					fprintf(llogfp,"guildcase: %s, by %s in box%d FCescape: %e, flagspescapement: %d\n",
						bm->spNAME[guildcase], bm->fisheryNAME[nf], bm->current_box, FCescape, flagspescapement);
				}

				if(!FCpressure && !depend_dis){
					continue;
				}

				/* Correct into seconds */
				FCpressure = FCpressure / 86400.0;

				if(FCpressure > 1)
					FCpressure = 1;

				/* Fluxes to fishing */
				SPtoFC = FCpressure * Biom;


				if(!(_finite(SPtoFC))){
					fprintf(llogfp,"Time: %e, sp: %d, chrt: %d, nf: %d, box: %d, Biom: %e, FCpressure: %e, SPtoFC: %e\n",
						bm->dayt, sp, chrt, nf, bm->current_box, Biom, FCpressure, SPtoFC);
				}


			} else if(flagimposecatch) {
				if(do_debug){
					fprintf(llogfp,"Calculate Catch - Time: %e, %s-%d (%d) box%d-%d %s flagimposecatch: %d, boxkey_id: %d\n",
						bm->dayt, bm->spNAME[sp], chrt, bm->tscatchid[spcat], bm->current_box, bm->current_layer, bm->fisheryNAME[nf], flagimposecatch, boxkey_id);
				}

				/* Assumes one time series per box - FIX generalise so checks for time series to use
				so don't have to have dummy fields in unfished boxes */

				q = 1.0;
				if(boxkey_id > -1){
					FisheryTimeSeries *this_tsCatch = &bm->tsCatch[boxkey_id];
					ts_id = bm->tscatchid[spcat];

					/* Load size of catch to impose - currently assume one dump for all
					fisheries,	FIX - will need to allow for this to be fishery specific
					(by doing (i*j + i) kind of index allocation) */
					if((sp < bm->K_num_vert_sp) || (sp == CEPguild_id) || (sp == PWNguild_id))
						age_scale_catch = bm->CatchTS_agedistrib[nf][guildcase][chrt];
					else
						age_scale_catch = 1.0;

					/* If always active (vs only diurnally active) then adjust accordingly */
					if(bm->FISHERYprms[nf][fisheriesflagactive_id] > 1)
						active_scale = 0.5;
					else
						active_scale = 1.0;

					/* Correct for any mismatch in model and tsgenerator dt */
					active_scale *= ts_dtscale;

					switch(flagimposecatch){
					case no_impose:
						distrib_scale = 0.0;
						break;
					case spatial_impose:
					case stock_impose:
					case adjacent_impose:
						/* Spatially explicit time series loaded so nothing to do here
						   (if stock-based case any short fall may be siphoned off rest of stock
							in carryover section)
						*/
						distrib_scale = 1.0;

						/* Load catch - assumed to be in mgs-1 */
						if(bm->tsCatchtype == interpolate_id)
							tsEvaled = tsEval(&this_tsCatch->ts, ts_id, bm->t);
						else
							tsEvaled = tsEvalEx(&this_tsCatch->ts, ts_id, bm->t);

						break;
					case global_impose:
						/* Global time series loaded and then corrected by current spatial distribution */
						distrib_scale = bm->targetspbiom[spcat][bm->current_box] / (bm->totbiom[sp] + small_num);

						/* Load catch - assumed to be in mgs-1 */
						tsEvaled = 0;
						if(bm->tsCatchtype == interpolate_id){
							for(i=0; i<bm->ntsCatch; i++){
								boxkey_id = BoxKeyMap[i][catchkey_id];
								this_tsCatch = &bm->tsCatch[boxkey_id];
								ts_id = bm->tscatchid[spcat];
								tsEvaled += tsEval(&this_tsCatch->ts, ts_id, bm->t);
							}
						} else {
							for(i=0; i<bm->ntsCatch; i++){
								boxkey_id = BoxKeyMap[i][catchkey_id];
								this_tsCatch = &bm->tsCatch[boxkey_id];
								ts_id = bm->tscatchid[spcat];
								tsEvaled += tsEvalEx(&this_tsCatch->ts, ts_id, bm->t);


								if(do_debug){
									fprintf(llogfp,"Time: %e, box%d, key: %d, tsid: %d, tsEval: %e\n",
										bm->dayt, i, boxkey_id, ts_id, tsEvaled);
								}

							}
						}
						break;
					default:
						quit("No such case (%d) for flagimposecatch for %s - reset to 0, 1 or 2\n", flagimposecatch, bm->spNAME[sp]);
					}

					/* Correct for simple adaptive management (if appropriate) */
					if(flagmanage == stock_adapt_mgmt)
						mgmt_scale = effort_scale[nf][target_tac_id];
					else
						mgmt_scale = 1.0;

					/* Correction for under reporting */
					report_scale = bm->SP_FISHERYprms[sp][nf][FC_reportscale_id];

					/* Correct for presence of mpas */
					flagfcmpa = (int)(bm->FISHERYprms[nf][flagmpa_id]);
					if(flagfcmpa)
						mpa_scale = bm->MPA[bm->current_box][nf];
					else
						mpa_scale = 1.0;

					loadFC = mgmt_scale * report_scale * distrib_scale * active_scale * vert_scale * age_scale_catch * tsEvaled / (bm->cell_vol + small_num);

					/* Find any losses (displaced catch) due to MPAs */
					mpa_losses = (1 - mpa_scale) * loadFC;
					loadFC *= mpa_scale;

					/*
					Store actual potential catch for records
					*/
					CatchSum[spcat][tsactcatch_id] += loadFC * bm->cell_vol * bm->dt;

					if(do_debug){
						fprintf(llogfp,"Time: %e, %s-%d (%d) box%d-%d (%d), biom: %e, histcatch: %e (totscale: %e, tsEval: %e, mpa_scale: %e, active_scale: %e, vert_scale: %e (vert_vdistrib[%d-%d]: %e), age_scale_catch: %e, distrib_scale: %e, mgmt_scale: %e, report_scale: %e, ts_dtscale: %e, bm->cell_vol: %e)\n",
							bm->dayt, bm->spNAME[sp], chrt, bm->tscatchid[spcat], bm->current_box, bm->current_layer, boxkey_id, Biom, loadFC, (loadFC * bm->cell_vol / (tsEvaled + small_num)), tsEvaled, mpa_scale, active_scale, vert_scale, bm->current_box, bm->current_layer, bm->boxes[bm->current_box].vert_vdistrib[guildcase][stage][bm->current_layer], age_scale_catch, distrib_scale, mgmt_scale, report_scale, ts_dtscale, bm->cell_vol);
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
				histcatch = loadFC;
			} else if(flagF){

				q = 1.0;
				/* Get fishing mortality - corrected from (day-1) to (s-1) */
				mFC_start_age = (int)(bm->SP_FISHERYprms[sp][nf][mFC_start_age_id]);
				mFC = bm->SP_FISHERYprms[sp][nf][mFC_id] / 86400.0;

				/* Apply the broken stick scaler is there is any  - default will be 1.0*/
				mFC = mFC * bm->SP_FISHERYprms[sp][nf][mFC_scale_id];
	
				if(do_debug){
					fprintf(llogfp,"Time: %e %s %s origmFC: %e, mFC_scale: %e, mFC: %e)\n",
						bm->dayt, bm->fisheryNAME[nf], bm->spNAME[sp], bm->SP_FISHERYprms[sp][nf][mFC_id] / 86400.0, bm->SP_FISHERYprms[sp][nf][mFC_scale_id], mFC);
				}

				/* Get scenario scalars */
				mFC_num_changes = (int)(bm->SP_FISHERYprms[sp][nf][mFC_num_changes_id]);
				if(bm->flagchangeF && mFC_num_changes && (bm->dayt >= mFCchange[spcat][nf][0][start_id]) && (mFCchange[spcat][nf][0][start_id] != 0)){
					for(i=0; i<mFC_num_changes; i++){
						if( bm->dayt >= mFCchange[spcat][nf][i][start_id])
							now_change = i;
					}
					end_date = (mFCchange[spcat][nf][now_change][start_id]
						+ mFCchange[spcat][nf][now_change][period_id]);
					past_change = now_change - 1;
					mFCmultA = mFCchange[spcat][nf][now_change][mult_id];
					if(now_change > 0)
						mFCmultB = mFCchange[spcat][nf][past_change][mult_id];
					else
						mFCmultB = 1.0;
					mFCstart = mFCchange[spcat][nf][now_change][start_id];
					mFCperiod = mFCchange[spcat][nf][now_change][period_id] + small_num;

					if( end_date < bm->dayt )
						mFC_scale = mFCmultA;
					else {
						if( mFCmultA > mFCmultB )
							mFC_scale = mFCmultB + (mFCmultA - mFCmultB) * (bm->dayt - mFCstart) / mFCperiod;
						else
							mFC_scale = mFCmultB - (mFCmultB - mFCmultA) * (bm->dayt - mFCstart) / mFCperiod;
					}
				} else
					mFC_scale = 1.0;

				/* Correct for presence of mpas */
				flagfcmpa = (int)(bm->FISHERYprms[nf][flagmpa_id]);
				if(flagfcmpa)
					mpa_scale = bm->MPA[bm->current_box][nf];
				else
					mpa_scale = 1.0;

				/* Allow for infringement */
				if( bm->flaginfringe ){
					mpa_infringe = bm->FISHERYprms[nf][infringe_id];
					if(mpa_infringe > mpa_scale)
						mpa_scale = mpa_infringe;
				}


				/* In the case where using selectivity to determine which ages suffer the fishing mortality */
				sel_curve = (int)(bm->FISHERYprms[nf][selcurve_id]);
				if( bm->flag_sel_with_mFC) {
					switch(sel_curve)
					{
					case q_const_id:	/* Group specific constant */
						sel = bm->SP_FISHERYprms[sp][nf][sel_id];
						break;
					case q_ageconst_id:	/* Constant proportion of maturity stage - also used for stages in cephalopods */
						sel = selectivity[sp][nf][stage];
						break;
					case q_logistic_id:	/* Dynamic so selectivity based on size, logistic */
						sel_b = bm->FISHERYprms[nf][sel_b_id];
						sel_lsm = bm->FISHERYprms[nf][sel_lsm_id];
						sel = 1.0 / ( 1.0 + exp(-sel_b * (li - sel_lsm)));
						break;
					case q_norm_id:	/* Dynamic so selectivity based on size, normal */
						sel_lsm = bm->FISHERYprms[nf][sel_normlsm_id];
						sel_sigma = bm->FISHERYprms[nf][sel_normsigma_id];
						step1 = li - sel_lsm;
						step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
						sel = exp(step2);
						break;
					case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
						sel_lsm = bm->FISHERYprms[nf][sel_lognormlsm_id];
						sel_sigma = bm->FISHERYprms[nf][sel_lognormsigma_id];
						sel = lognorm_distrib(sel_lsm, sel_sigma, li);
						break;
					case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
						sel_lsm = bm->FISHERYprms[nf][sel_gammalsm_id] + small_num;
						sel_sigma = bm->FISHERYprms[nf][sel_gammasigma_id];
						step1 = sel_lsm * sel_lsm + 4.0 * sel_sigma * sel_sigma;
						step2 = (sqrt(step1) - sel_lsm) / 2.0 + small_num;
						sel = pow((li / sel_lsm), (sel_lsm / step2)) * exp((sel_lsm - li) / step2);
						break;
					case q_knife_id: /* Knife edged */
						if(sp < CEPguild_id){
							/* For vertebrates check to see if over minimum length */
							sel_lsm = selectivity[sp][nf][juv_id];;
							if(li < sel_lsm)
								sel = 0.0;
							else
								sel = selectivity[sp][nf][adult_id];
						} else {
							/* For invertebrates assume all equally available as no size check possible */
							sel = bm->SP_FISHERYprms[sp][nf][sel_id];
						}
						break;
					case q_bimodal_id:	/* Bimodal "normal" selectivity curve based on size */
						sel_lsm = bm->FISHERYprms[nf][sel_bilsm1_id];
						sel_sigma = bm->FISHERYprms[nf][sel_bisigma_id];
						step1 = li - sel_lsm;
						step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
						sel1 = exp(step2);
						sel_lsm = bm->FISHERYprms[nf][sel_bilsm2_id];
						step1 = li - sel_lsm;
						step2 = - (step1 * step1) / (2.0 * sel_sigma * sel_sigma + small_num);
						sel2 = exp(step2);
						sel = max(sel1, sel2);
						break;
					default:
						quit("No such selectivity curve defined (%d) - value must be between 0 and 6 currently\n", sel_curve);
						break;
					}

					/* Ensure selecitivity is bounded between zero and one */
					if(sel > 1.0)
						sel = 1.0;
					if(sel < 0.0)
						sel = 0.0;
				} else {
					sel = 1.0;

					/* Only put this filter on if not using selectivity as the filter */
					if((sp < bm->K_num_vert_sp) || (sp == CEPguild_id) || (sp == PWNguild_id)){
						if(chrt < mFC_start_age)
							/* Actually too young to be caught so don't apply the mortality here */
							mFC = 0;
					}

				}

				/* Apply fishing mortality */
				SPtoFC = mFC * mpa_scale * mFC_scale * Biom * sel;

				if(do_debug){
					fprintf(llogfp,"Time: %e, %d-%d %s-%d %s SPtoFC orig: %e (with mFC: %e and Biom: %e)\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], SPtoFC, mFC, Biom);
				}

			}

			/*
			if(do_debug){
				fprintf(llogfp, "Time: %e %s Catch Outcomes %s:%d SPtoFC = %.20e\n", 
					bm->dayt, bm->fisheryNAME[nf], FunctGroupArray[sp].groupCode, chrt, SPtoFC);
			}
			*/

			/* Fisheries discarding - assumes all discards are dead */
			if(do_debug_dis){
				fprintf(llogfp, "Time %e %s by %s Calculating Discard - %s:%d. Biom = %.20e, SPtoFC = %.20e\n", 
					bm->dayt, bm->spNAME[sp], bm->fisheryNAME[nf], FunctGroupArray[guildcase].groupCode, chrt, Biom, SPtoFC);
			}
			tsDetFC = 0;

			flagchangeDISCRD = (int)(bm->SP_FISHERYprms[sp][nf][flagchangeDISCRD_id]);
			DISCRD_num_changes = (int)(bm->SP_FISHERYprms[sp][nf][DISCRD_num_changes_id]);
			if( flagchangeDISCRD && (bm->dayt >= DISCRDchange[spcat][nf][0][start_id]) && (DISCRDchange[spcat][nf][0][start_id] != 0) ){
				for(i=0; i<DISCRD_num_changes; i++){
					if( bm->dayt >= DISCRDchange[spcat][nf][0][start_id])
						now_change = i;
				}
				discard_scale1 = DISCRDchange[spcat][nf][now_change][thresh_mult_id];
				discard_scale2 = DISCRDchange[spcat][nf][now_change][retain_mult_id];
				discard_scale3 = DISCRDchange[spcat][nf][now_change][discard_mult_id];
			} else {
				discard_scale1 = 1.0;
				discard_scale2 = 1.0;
				discard_scale3 = 1.0;
			}
			discard_change_scale = discard_scale1 * discard_scale2 * discard_scale3;

			/* Check to see if allowed to discard at all */
			if(bm->FISHERYprms[nf][landallTAC_sp_id] && bm->SP_FISHERYprms[sp][i][flagquota_id])
				mustkeep = 1;
			else
				mustkeep = 0;

			/* Discarding takes into account whether its targeted fishing or bycatch and whether
			any is kept as byproduct */
			thresh_li = 0;
			FCillegal = 0;
			FCwaste = 0;

			impose_catch_depend_discard = 0;
			switch(flagspdiscard)
			{
			case fixed_discard:	/* Fixed proportion discarded */
				loadDetFC = bm->SP_FISHERYprms[sp][nf][FFCDR_id] * discard_scale3;
				break;
			case fixedage_discard: /* Fixed proportion per cohort discarded */
				loadDetFC = bm->FFCDR[spcat][nf][chrt] * discard_scale3;

				if((do_debug || do_debug_dis) && bm->newweek){
					fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC initial: %e (with FFCDR: %e, discard_scale: %e)\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC, bm->FFCDR[spcat][nf][chrt], discard_scale3);
				}

				break;
			case size_discard:	/* Size based */
				/* Convert model weight (mg AFDSW) into g wet weight and then length in cm */
				thresh_li = bm->SP_FISHERYprms[sp][nf][FCthreshli_id] * discard_scale1;
				FCillegal = bm->SP_FISHERYprms[sp][nf][k_retain_id] * discard_scale2;
				FCwaste = bm->SP_FISHERYprms[sp][nf][k_waste_id] * discard_scale3;
				if( li < thresh_li )  /* Discard under size */
					loadDetFC = (1.0 - FCillegal);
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
						age_scale_catch = bm->DiscardTS_agedistrib[nf][guildcase][chrt];
					else
						age_scale_catch = 1.0;

					/* If always active (vs only diurnally active) then adjust accordingly */
					if(bm->FISHERYprms[nf][fisheriesflagactive_id] == 2)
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
					tsDetFC = active_scale * vert_scale * age_scale_catch * tsEvaled / (bm->cell_vol + small_num);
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
				if(flagimposecatch){  // Getting discards of current species due to the catch of other species - used when imposing catch time series
					impose_catch_depend_discard = 1;
					loadDetFC = 1.0;
				} else
					impose_catch_depend_discard = 0; // Getting discard of other species due to the catch of the current species - used for any fishing case

				catch_step = 0.0;
				Do_Dependent_Discards(bm, impose_catch_depend_discard, sp, spcat, boxkey_id, nf, chrt, vert_scale, SPtoFC, &loadDetFC, &catch_step, llogfp);
				SPtoFC += catch_step;  // In case any extra catch occurs as a result - due to catch of other species

				if((do_debug || do_debug_dis) && bm->newweek){
					fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC initial: %e (with SPtoFC = %e)\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC, SPtoFC);
				}

				break;
			default:
				quit("No such discard option defined (%d) - value must be between 0 and 2 currently\n", flagspdiscard);
				break;
			}

			loadDetFCorig = loadDetFC;

			/* Reset if not allowed to discard this group */
			if(mustkeep)
				loadDetFC = 0.0;

			/* Recognise those that survive discarding */
			prop_dis_dead = bm->SP_FISHERYprms[sp][nf][incidmort_id];

			if((do_debug || do_debug_dis || do_debug_econ) && bm->newweek){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC initial: %e (flagspdiscard = %d)\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC, flagspdiscard);
			}

			/* If using TAC and exceed TAC for the species then dump all of the catch as
			discards */
			if(flagmanage > stock_adapt_mgmt){
				if(spcat < bm->K_num_fishedtac_sp){
					if(bm->TAC_over[spcat][nf][this_stock] && !mustkeep && ((bm->FISHERYprms[nf][flagDV_id] < simpleDV_id) || ((bm->FISHERYprms[nf][flagDV_id] > noDV_id) && (bm->dayt < bm->DVstart))))
						loadDetFC = 1.0;
				}
			}

			/* Check no discarding more than caught or sucking more in (negative) */
			loadDetFC = min(1.0,max(0.0,loadDetFC));

			if((do_debug || do_debug_dis || do_debug_econ) && bm->newweek){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC after flagmanage: %e\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC);
			}

			/* If loaded catch from time series calculate total initial catch (landed and discards) */
			if(flagimposecatch){
				if(flagspdiscard == impose_discard){
					SPtoFC = loadFC + tsDetFC;
				} else {
					SPtoFC = loadFC / (1.0 - loadDetFC + small_num);
				}

				if(do_debug){
					fprintf(llogfp, "Get_Imposed_Discards - sp %d:%d stage = %d, fishery %s, li = %e, vert_scale = %e, Biom = %e, boxkey_id = %d, loadFC = %e, loadFC = %e, loadDetFC = %e, SPtoFC = %e\n",
							guildcase, chrt, stage, bm->fisheryNAME[nf], li, vert_scale, Biom, boxkey_id, loadFC, tsDetFC, loadDetFC, SPtoFC);
				}

				if(!(_finite(SPtoFC))){
					fprintf(llogfp,"Time: %e, %d-%d %s-%d %s SPtoFC: %e, loadFC: %e, loadDetFC: %e\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], SPtoFC, loadFC, loadDetFC);
				}
				/* Check whether enough biomass present to be caught and discarded */
				if(SPtoFC > Biom){
					/* Catch vs Available Biomass */
					if(loadFC > Biom){
						FCdiff = loadFC - Biom;
						bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] += FCdiff * bm->cell_vol;
						bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] += loadDetFC * SPtoFC * bm->cell_vol;
						bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] += FCdiff * bm->cell_vol;
						bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] += loadDetFC * SPtoFC * bm->cell_vol;
						bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] += FCdiff * bm->cell_vol;
						bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] += loadDetFC * SPtoFC * bm->cell_vol;

						if(do_debug || do_debug_dis){
							fprintf(llogfp, "Time: %e, %s-%d box%d reset loadDetFC = 0, cOver %e catch (now %e stock%dv %e) %e discards (now %e stock%dv %e)\n",
								bm->dayt, bm->spNAME[sp], chrt, bm->current_box, FCdiff, bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat], this_stock, bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat], loadDetFC * SPtoFC, bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat], this_stock, bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat]);
						}

						/* All available biomass is caught */
						SPtoFC = Biom;
						/* No discards possible */
						loadDetFC = 0.0;

					} else {
					/* Sufficient Biomass for Catch, but too much discards */
						FCdiff = SPtoFC - Biom;
						bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] += FCdiff * bm->cell_vol;
						bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] += FCdiff * bm->cell_vol;
						bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] += FCdiff * bm->cell_vol;

						/* Reset discards */
						step1 = loadDetFC * SPtoFC - FCdiff;
						SPtoFC = Biom;
						loadDetFC = step1 / (SPtoFC + small_num);


						if(do_debug || do_debug_dis){
							fprintf(llogfp, "Time: %e, %s-%d box%d reducing loadDetFC to %e, cOver %e discards (now %e or stock%dv: %e)\n",
								bm->dayt, bm->spNAME[sp], chrt, bm->current_box, loadDetFC, FCdiff, bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat], this_stock, bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat]);
						}

					}
				}
				
				/* Check if must account for displacement due to an MPA */
				if(mpa_losses > 0){
					bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] += mpa_losses * bm->cell_vol;
					bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] += loadDetFC * SPtoFC * bm->cell_vol;
					bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] += mpa_losses * bm->cell_vol;
					bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] += loadDetFC * SPtoFC * bm->cell_vol;
					bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] += mpa_losses * bm->cell_vol;
					bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] += loadDetFC * SPtoFC * bm->cell_vol;
				}

				/* Check to see whether there is any carry over to deal with */
				switch(flagimposecatch){
				case spatial_impose:
					biomCarryOver = bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] / (bm->cell_vol + small_num);
					disCarryOver = bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] / (bm->cell_vol + small_num);
					break;
				case global_impose:
					biomCarryOver = bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] / (bm->cell_vol + small_num);
					disCarryOver = bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] / (bm->cell_vol + small_num);
					break;
				case stock_impose:
					biomCarryOver = bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] / (bm->cell_vol + small_num);
					disCarryOver = bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] / (bm->cell_vol + small_num);
					break;
				case adjacent_impose:
					biomCarryOver = 0;
					disCarryOver = 0;
					biomCarryOver += bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] / (bm->cell_vol + small_num);
					disCarryOver += bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] / (bm->cell_vol + small_num);
					for(adbox=0; adbox<bm->boxes[bm->current_box].nconn; adbox++){
						chkbox = bm->boxes[bm->current_box].ibox[adbox];
						checkedbox[chkbox] = 0;
					}
					for(adbox=0; adbox<bm->boxes[bm->current_box].nconn; adbox++){
						chkbox = bm->boxes[bm->current_box].ibox[adbox];
						if(!checkedbox[chkbox]){
							if(bm->boxes[chkbox].type != BOUNDARY){
								biomCarryOver += bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] / (bm->cell_vol + small_num);
								disCarryOver += bm->FCtsCarryOver[chkbox][tscodiscard_id][spcat] / (bm->cell_vol + small_num);
							}
							checkedbox[chkbox] = 1;
						}
					}
					break;
				default:
					quit("No such case (%d) for flagimposecatch for %s - reset to 0, 1 or 2\n", flagimposecatch, bm->spNAME[sp]);
				}

				if(!(_finite(SPtoFC))){
					fprintf(llogfp,"Time: %e, %d-%d %s-%d %s SPtoFC: %e, Biom: %e\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], SPtoFC, Biom);
				}

				if(biomCarryOver > 0){
					step1 = Biom - SPtoFC;

					if(do_debug){
						fprintf(llogfp,"Time %e %s-%d box%d %e catch to catchup from spare %e biom\n",
							bm->dayt, bm->spNAME[sp], chrt, bm->current_box, biomCarryOver, step1);
					}

					/* Can only take extra if there is anything to take in the first place */
					if(step1 > 0){
						/* More extra catch than available biomass */
						if(biomCarryOver > step1){
							/* Calculate the amount of extra that can be soaked up
							by the available biomass */
							loadFC += step1;
							step2 = loadDetFC * SPtoFC;
							SPtoFC += step1;
							loadDetFC = step2 / (SPtoFC + small_num);
							/* Reset stored values of extra catch */
							if(flagimposecatch != adjacent_impose){
								/** Update local, global or stock level cases **/
								bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] -= step1 * bm->cell_vol;
								bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] -= step1 * bm->cell_vol;
								bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] -= step1 * bm->cell_vol;

								/* Reset values */
								if(bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;


								if(!(_finite(SPtoFC))){
									fprintf(llogfp, "Time %e %s-%d box%d caught up %e catch (cOver now %e gcOver: %e stock%dOver: %e)\n",
										bm->dayt, bm->spNAME[sp], chrt, bm->current_box, step1, bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat], bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat], this_stock, bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat]);
								}

							} else {
								/** Update case when checking adjacent cells **/
								/* First update global record */
								bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] -= step1 * bm->cell_vol;

								/* Update current cell */
								bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] -= step1 * bm->cell_vol * bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] / (biomCarryOver + small_num);
								if(bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;
								/* Update adjacent cells */
								for(adbox=0; adbox<bm->boxes[bm->current_box].nconn; adbox++){
									chkbox = bm->boxes[bm->current_box].ibox[adbox];
									checkedbox[chkbox] = 0;
								}
								for(adbox=0; adbox<bm->boxes[bm->current_box].nconn; adbox++){
									chkbox = bm->boxes[bm->current_box].ibox[adbox];
									if(!checkedbox[chkbox]){
										bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] -= step1 * bm->cell_vol * bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] / (biomCarryOver + small_num);
										if(bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] < 0)
											bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] = 0;
										checkedbox[chkbox] = 1;

										/**
										if(do_debug){
											fprintf(llogfp, "Time %e %s-%d box%d caught up %e catch (cOver now %e)\n",
												bm->dayt, bm->spNAME[sp], chrt, chkbox, step1, bm->FCtsCarryOver[chkbox][tscocatch_id][spcat]);
										}
										**/
									}
								}

								/**
								if(do_debug){
									fprintf(llogfp, "Time %e %s-%d box%d caught up %e catch (cOver now %e gcOver: %e stock%dOver: %e)\n",
										bm->dayt, bm->spNAME[sp], chrt, bm->current_box, step1, bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat], bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat]);
								}
								**/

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
							loadDetFC = step1 / (SPtoFC + small_num);
							/* Reset stored values of extra catch and discards */

							if(flagimposecatch != adjacent_impose){
								/** Update local, global or stock level cases **/
								bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] -= biomCarryOver * bm->cell_vol;
								bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] -= biomCarryOver * bm->cell_vol;
								bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] -= biomCarryOver * bm->cell_vol;
								bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] -= step3 * bm->cell_vol;
								bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] -= step3 * bm->cell_vol;
								bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] -= step3 * bm->cell_vol;


								assert((_finite(SPtoFC)));
								if(!(_finite(SPtoFC))){
									fprintf(llogfp, "Time %e %s-%d box%d caught up %e catch (cOver now %e and gcOver: %e and stock%dOver) and %e discards (now %e and %e and %e), %e\n",
										bm->dayt,
										bm->spNAME[sp],
										chrt,
										bm->current_box,
										biomCarryOver,
										bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat],
										bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat],
										this_stock,
										bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat],
										step3,
										bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat],
										bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat],
										bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat]);
								}


								/* Reset values */
								if(bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->nbox+this_stock+1][tscocatch_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] < 0)
									bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] < 0)
									bm->FCtsCarryOver[bm->nbox+this_stock+1][tscodiscard_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] < 0)
									bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] = 0;

							} else {
								/** Update case when checking adjacent cells **/
								/* First update global record */
								bm->FCtsCarryOver[bm->nbox][tscocatch_id][spcat] -= biomCarryOver * bm->cell_vol;
								bm->FCtsCarryOver[bm->nbox][tscodiscard_id][spcat] -= step3 * bm->cell_vol;

								/* Update current cell */
								bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;
								bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] -= step3 * bm->cell_vol * bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] / (disCarryOver + small_num);
								if(bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] < 0)
									bm->FCtsCarryOver[bm->current_box][tscocatch_id][spcat] = 0;
								if(bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] < 0)
									bm->FCtsCarryOver[bm->current_box][tscodiscard_id][spcat] = 0;
								/* Update adjacent cells */
								for(adbox=0; adbox<bm->boxes[bm->current_box].nconn; adbox++){
									chkbox = bm->boxes[bm->current_box].ibox[adbox];
									checkedbox[chkbox] = 0;
								}
								for(adbox=0; adbox<bm->boxes[bm->current_box].nconn; adbox++){
									chkbox = bm->boxes[bm->current_box].ibox[adbox];
									if(!checkedbox[chkbox]){
										bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] = 0;
										bm->FCtsCarryOver[chkbox][tscodiscard_id][spcat] -= step3 * bm->cell_vol * bm->FCtsCarryOver[chkbox][tscodiscard_id][spcat] / (disCarryOver + small_num);
										if(bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] < 0)
											bm->FCtsCarryOver[chkbox][tscocatch_id][spcat] = 0;
										if(bm->FCtsCarryOver[chkbox][tscodiscard_id][spcat] < 0)
											bm->FCtsCarryOver[chkbox][tscodiscard_id][spcat] = 0;
										checkedbox[chkbox] = 1;
									}
								}
							}
						}
					}
				}
			}


			if((do_debug || do_debug_dis) && bm->newweek){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC after carry-over: %e, SPtoFC: %e\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC, SPtoFC);
			}

			/* High grade */
			quota = bm->TACamt[spcat][nf][now_id] * kg_2_mg / bm->X_CN;
			desired_chrt = (int)(bm->SP_FISHERYprms[guildcase][nf][desired_chrt_id]);
			larger_extant = (int)(bm->SP_FISHERYprms[guildcase][nf][larger_extant_id]);
			if(bm->flaghighgrading && !mustkeep && ((bm->TotCumCatch[sp][nf] + bm->TotOldCumCatch[sp][nf]) > bm->prop_within * quota) && ((chrt < desired_chrt) && (larger_extant)) && (!flagimposecatch))
				loadDetFC = 1.0;

			if((do_debug || do_debug_dis || do_debug_econ) && bm->newweek){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC after high grading: %e\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC);
			}

			/* Check whether allowed to retain the catch (i.e. check if over quota) */
			if(!mustkeep && (bm->TripCatch[sp][nf] > bm->SP_FISHERYprms[guildcase][nf][catch_allowed]) && (!flagimposecatch)){
				loadDetFC = 1.0;
				//fprintf(llogfp,"Time: %e %s has exceeded allowed catch of %s (allowed: %e, TripCatch: %e, nf = %d, guildcase = %d\n",
				//	bm->dayt, bm->fisheryNAME[nf], bm->spNAME[sp], bm->SP_FISHERYprms[guildcase][nf][catch_allowed], bm->TripCatch[sp][nf], nf, guildcase);
			}

			if((do_debug || do_debug_dis || do_debug_econ) && bm->newweek){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC after trip limits: %e (tripcatch: %e, catch_allowed: %e)\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC, bm->TripCatch[sp][nf], bm->SP_FISHERYprms[guildcase][nf][catch_allowed]);
			}

			/* Market based discarding */
			saleprice = bm->SP_FISHERYprms[guildcase][nf][saleprice_id];
			maxsaleprice = bm->FISHERYprms[nf][maxsaleprice_id];
			if(bm->flagmarketdiscard && !mustkeep && (saleprice < bm->salethresh * maxsaleprice) && (!flagimposecatch))
			{
				loadDetFC = 1.0;
			}

			if((do_debug || do_debug_dis || do_debug_econ) && bm->newweek){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d %s loatDetFC after market-based discarding: %e\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], loadDetFC);
			}

			/* Calculate total discards - minus any that are discarded and survive the experience */
			FCtoDR = loadDetFC * SPtoFC * prop_dis_dead;
			survivors = loadDetFC * SPtoFC * (1.0 - prop_dis_dead);

			/* Correct for those that survive discarding */
			(*waste) += FCtoDR;

			if(!(_finite(*waste))){
				fprintf(llogfp,"Time: %e, %d-%d %s-%d (sp%d-cat%d) %s waste: %e, loatDetFC final: %e (FCtoDR: %e, SPtoFC: %e, prop_dis_dead: %e)\n",
					bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], chrt, sp, spcat, bm->fisheryNAME[nf], (*waste), loadDetFC,
					FCtoDR, SPtoFC, prop_dis_dead);

			}

			/* Total landed catch */
			fishing = SPtoFC - FCtoDR - survivors;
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
			deadnums += SPtoFC * bm->cell_vol / Wgt;

			/* Assign results - correcting for volume and timestep size (as sampled once per timestep) */
			FishingRes[nf][Catch_result_id] = fishing * bm->dt * bm->cell_vol;
			FishingRes[nf][CatchAtAge_result_id] = age_catch * bm->dt * bm->cell_vol;
			FishingRes[nf][Discards_result_id] = discards * bm->dt  * bm->cell_vol;
			FishingRes[nf][DiscardsAtAge_result_id] = age_discard * bm->dt * bm->cell_vol;

			if(!flagrecfish){
				CatchSum[spcat][tscocatch_id] += fishing * bm->cell_vol * bm->dt;
				CatchSum[spcat][tscodiscard_id] += discards * bm->cell_vol * bm->dt;
			}

			/**
			if(do_debug){
				fprintf(llogfp,"diff: %e, catchsum: %e vs actsum: %e, Time: %e, %s-%d box%d-%d\n",
					(CatchSum[spcat][tsactcatch_id] - CatchSum[spcat][tscocatch_id]) * bm->X_CN * mg_2_tonne, CatchSum[spcat][tsactcatch_id] * bm->X_CN * mg_2_tonne, CatchSum[spcat][tscocatch_id] * bm->X_CN * mg_2_tonne, bm->dayt, bm->spNAME[guildcase], chrt, bm->current_box, bm->current_layer);
			}
			**/


			if((do_debug || do_debug_dis || do_debug_econ) && bm->newweek){
				fprintf(llogfp,"time: %e, sp: %s, chrt: %d, nf: %s, box: %d-%d, Catchsum: %e (vs quota: %e), DiscardSum: %e\n",
					bm->dayt, bm->spNAME[sp], chrt, bm->fisheryNAME[nf], bm->current_box, bm->current_layer, CatchSum[spcat][tscocatch_id], bm->TACamt[spcat][nf][now_id] * kg_2_mg / bm->X_CN, CatchSum[spcat][tscodiscard_id]);
				fprintf(llogfp,"time: %e, fishres: %e, totbiom: %e, SPtoFC: %e, Wgt: %e, bm->cell_vol: %e, fishing: %e, discards: %e, loadDetFC: %e prop_dis_dead: %e, survivors: %e, FCtoDR: %e\n",
					bm->dayt, FishingRes[nf][Catch_result_id], Biom * bm->cell_vol, SPtoFC, Wgt, bm->cell_vol, fishing, discards, loadDetFC, prop_dis_dead, survivors, FCtoDR);
				fprintf(llogfp,"(quota: %e, TripCatch: %e, catch_allowed: %e, TotCumCatch: %e, prop_within: %e)\n",
					quota, bm->TripCatch[sp][nf], bm->SP_FISHERYprms[guildcase][nf][catch_allowed], bm->TotCumCatch[sp][nf], bm->prop_within);
				fprintf(llogfp,"Effort[%d][%d]: %e, sel: %e, p_fished: %e, q: %e, FCvol: %e, FCescape: %e\n",
					 bm->current_box, nf, bm->Effort[bm->current_box][nf], sel, p_fished, q, FCvol, FCescape);
			}


			/* Update fisheries performance indices */
			bm->harvestindx[nf][avg_sze_id] += fishing;
			bm->harvestindx[nf][tot_num_caught_id] += age_catch;
			if(!bm->harvestindx[nf][checkdone_id]){
				bm->harvestindx[nf][gearchange_id] += gear_change_scale;
				bm->harvestindx[nf][discardchange_id] += discard_change_scale;
				bm->harvestindx[nf][checkdone_id]++;
			}
		}

		/* Return total number dead */
		*numsdead = deadnums;
	}

	return;

}

/**
 * Routines to handle catch dependent discarding
 */

void Do_Dependent_Discards(MSEBoxModel *bm, int impose_catch_depend_discard, int sp, int spcat, int boxkey_id, int nf, int chrt, double vert_scale,
		double base_catch_sp, double *loadDetFC, double *SPtoFC, FILE *llogfp)
{
	int i, icohort;
	*SPtoFC = 0.0;  // Just in case...

	if(impose_catch_depend_discard){
		*SPtoFC = Calc_Dependent_Discards_For_Species(bm, sp, spcat, boxkey_id, nf, chrt, vert_scale, llogfp);
		*loadDetFC = 1.0;
	} else {
		for(i=0; i<bm->K_num_impacted_sp; i++){
			for(icohort=0; icohort<FunctGroupArray[i].numCohorts; icohort++){
				bm->DependDiscardsTot[nf][i][icohort] += Calc_Dependent_Discards_For_Other_Species(bm, i, icohort, sp, chrt, nf, vert_scale, base_catch_sp, llogfp);
			}
		}
	}

}

/**
 *  Routine to calculate discards of the current species due to catch of other species - when imposing catch time series
 */

double Calc_Dependent_Discards_For_Species(MSEBoxModel *bm, int sp, int spcat, int boxkey_id, int nf, int chrt, double vert_scale, FILE *llogfp)
{
	int guildcase = sp;
	int ts_id = 0;
	double age_scale_catch = 1.0;
	double active_scale = 1.0;
	double distrib_scale = 1.0;
	double tsEvaled = 0.0;
	double SPtoFC = 0.0;
	int i;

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
	if(bm->FISHERYprms[nf][fisheriesflagactive_id] == 2)
		active_scale = 0.5;
	else
		active_scale = 1.0;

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

				switch(bm->flagimposeglobal){
				case no_impose:
					distrib_scale = 0.0;
					break;
				case spatial_impose:
				case stock_impose:
				case adjacent_impose:
					/* Spatially explicit time series loaded so nothing to do here */
					distrib_scale = 1.0;
					break;
				case global_impose:
					/* Global time series loaded and then corrected by current spatial distribution */
					distrib_scale = bm->targetspbiom[i][bm->current_box] / (bm->totbiom[i] + small_num);
					break;
				default:
					quit("Fishing for %s, no such case (%d) for flagimposeglobal - reset to 0 to 4\n", bm->spNAME[i], bm->flagimposeglobal);
				}

				// bm->FCcocatch[spcat][i] used here as worried about catch of sp (spcat) due to catch of the other i species
				// Assuming under this parameter selection that the spcat column of the array covers the dependent catch, with the row
				// being defined for the ith species
				SPtoFC += bm->FCcocatch[spcat][i] * distrib_scale * active_scale * age_scale_catch * vert_scale * tsEvaled / (bm->cell_vol + small_num);

			}
		}
	}

	return SPtoFC;
}

/**
 *  When getting dicards of other species dependent on catch of current species
 */
double Calc_Dependent_Discards_For_Other_Species(MSEBoxModel *bm, int i, int ichrt, int sp, int chrt, int nf, double vert_scale,
		double base_catch_sp, FILE *llogfp)
{
	double SPtoFC = 0.0;
	double active_scale = 0.0;
	double age_scale_catch = 1.0;
	int spcat = bm->SPtoCATid[i];

	/* Load size of discards to impose - currently assume one dump for all
	fisheries,	FIX - will need to allow for this to be fishery specific
	(by doing (i*j + i) kind of index allocation) */
	if((i < bm->K_num_vert_sp) || (i == CEPguild_id) || (i == PWNguild_id)){
		age_scale_catch = bm->DiscardTS_agedistrib[nf][i][ichrt];
	}
	else
		age_scale_catch = 1.0;

	/* If always active (vs only diurnally active) then adjust accordingly
	- should really be whether active fisheries (i.e. target species to be
	checked has fishery that is dirunal or not, but for now this will do
	as all catch in time series grouped per species so aggregate answers
	are fine so long as take account of activity of "bycatch species fishery"
	doing the calling here - i.e. if it calls twice then must halve the result */
	if(bm->FISHERYprms[nf][fisheriesflagactive_id] == 2)
		active_scale = 0.5;
	else
		active_scale = 1.0;

	/* Get amount of discards of the bycatch species i due to the catch of species sp */
	// bm->FCcocatch[sp][spcat] used here as worried about catch of spcat due to catch of species sp and
	// assuming under this parameter selection that the sp row defines the catches of all the other species (spcat)
	// due to the catch of sp

	/* Need to talk to Beth about it we should be including all the other calculation values */
	SPtoFC = bm->FCcocatch[sp][spcat] * base_catch_sp * age_scale_catch;

//	if(SPtoFC > 0){
//		fprintf(bm->logFile, "Primary species%s:%d discard species%s:%d - SPtoFC = %e, base_catch_sp = %e, age_scale_catch = %e, bm->FCcocatch[%d][%d] = %e\n",
//				FunctGroupArray[sp].groupCode, chrt, FunctGroupArray[i].groupCode, ichrt, SPtoFC, base_catch_sp, age_scale_catch, sp, spcat, bm->FCcocatch[sp][spcat]);
//
//	}

	return SPtoFC;

}

/**
 * \brief Add the discarding due to the catch of a companion species to the CatchSum array values.
 * 
 * 
 */
int Harvest_Update_CatchSum(MSEBoxModel *bm){

	int guild, cohort, flag_sp, nf;

	for(guild=0; guild<bm->K_num_impacted_sp; guild++){
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		if(flag_sp){
			for(cohort=0; cohort<FunctGroupArray[guild].numCohorts; cohort++){

				for(nf=0; nf<bm->K_num_fisheries; nf++){
					/* Also add in discards to other species due to catch of this species  - not sure if we should do this here or in another location */
					CatchSum[guild][tscodiscard_id] += (bm->DependDiscardsTot[nf][guild][cohort] * bm->cell_vol * bm->dt);
//					if(bm->DependDiscardsTot[nf][guild][cohort] > 0)
//						fprintf(bm->logFile, "CatchSum[%s][tscodiscard_id] = %e\n", FunctGroupArray[guild].groupCode, CatchSum[guild][tscodiscard_id]);
				}
			}
		}
	}
	return 0;
}

/**
 *	Potential total area effected by fishing.
 */
void Basic_Habitat_Overlap(MSEBoxModel *bm, int b, FILE *llogfp)
{
	int stage = 0, nf = 0, sp_likeREEF = 0, sp_likeFLAT = 0, sp_likeCANYON = 0,	FC_likeREEF = 0, FC_likeFLAT = 0,
		FC_likeCANYON = 0, sp = 0, check1 = 0, check2 = 0, check3 = 0, check4 = 0, sp_likeSOFT = 0, FC_likeSOFT = 0;
	double prop_reef = 0, prop_flat = 0, prop_soft = 0, prop_canyon = 0, prop_access = 0;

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
		for(nf=0; nf<bm->K_num_fisheries; nf++)
			for(stage=0; stage<2; stage++)
				p_fish_origi[b][sp][stage][nf] = 0.0;

	for(sp=0; sp<Not_fished_id; sp++){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			for(stage=0; stage<2; stage++){
				/* Group's habitat preferences */
				sp_likeREEF = bm->HABITATlike[sp][stage][REEFcover_id];
				sp_likeFLAT = bm->HABITATlike[sp][stage][FLATcover_id];
				sp_likeSOFT = bm->HABITATlike[sp][stage][SOFTcover_id];
				sp_likeCANYON = bm->HABITATlike[sp][stage][CANYONcover_id];

				/* Fisheries' habitat preferences */
				FC_likeREEF = bm->FC_HABITATlike[nf][REEFcover_id];
				FC_likeFLAT = bm->FC_HABITATlike[nf][FLATcover_id];
				FC_likeSOFT = bm->FC_HABITATlike[nf][SOFTcover_id];
				FC_likeCANYON = bm->FC_HABITATlike[nf][CANYONcover_id];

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
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						}
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									+ bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[REEFcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						}
					}
				} else if(sp_likeREEF){ /* Not conincident because fishery not on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = (bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b]) * (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									+ bm->coveramt[FLATcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						}
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					}
				} else if(FC_likeREEF){ /* Not conincident because fish not on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						}
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					}
				} else { /* Neither on reefs */
					if(check2){ /* Both on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[FLATcover_id][b];
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						}
					} else if(sp_likeFLAT){ /* Not conincident because fishery not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 + bm->coveramt[CANYONcover_id][b]);
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b]
									* (1.0 - bm->coveramt[CANYONcover_id][b]);
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = bm->coveramt[SOFTcover_id][b];
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					} else if(FC_likeFLAT){ /* Not conincident because fish not on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					} else { /* Neither on flats */
						if(check3){ /* Both on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0 - bm->coveramt[CANYONcover_id][b];
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 1.0;
							}
						} else if(sp_likeSOFT){ /* Not conincident because fishery not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else if(FC_likeSOFT){ /* Not conincident because fish not on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						} else { /* Neither on soft */
							if(check4){ /* Both in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(sp_likeCANYON){ /* Not conincident because fishery not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else if(FC_likeCANYON){ /* Not conincident because fish not in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							} else { /* Neither in canyons */
								p_fish_origi[b][sp][stage][nf] = 0.0;
							}
						}
					}
				}
			}
		}
	}


	return;
}

/**
 *	Adjust total area effected by fishing to reflect changes in actual area fished.
 */
void Update_Habitat_Overlap(MSEBoxModel *bm, int b)
{
	double end_date = 0, PmultA = 0, PmultB = 0, Pstart = 0, Pperiod = 0, P_scale = 0, P_orig = 0, newP = 0;
	int nf = 0, flagchangeP = 0, P_num_changes = 0, now_change = 0, past_change = 0, sp = 0, stage = 0, i = 0;

	if(verbose > 1)
		printf("Updating habitat overlap information\n");

	for(sp=0; sp<Not_fished_id; sp++){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			flagchangeP = (int)(bm->FISHERYprms[nf][flagchangeP_id]);
			P_num_changes = (int)(bm->FISHERYprms[nf][P_num_changes_id]);
			for(stage=0; stage<2; stage++){
				/* If changing fishing spatial extent through time (gradual change).
				Note don't need to correct end_date to seconds here as bm->dayt
				in days too */

				if( flagchangeP && (bm->dayt >= Pchange[nf][0][start_id]) && (Pchange[nf][0][start_id] != 0) ){
					for(i=0; i<P_num_changes; i++){
						if( bm->dayt >= Pchange[nf][i][start_id])
							now_change = i;
					}
					end_date = (Pchange[nf][now_change][start_id]
						+ Pchange[nf][now_change][period_id]);
					past_change = now_change - 1;
					PmultA = Pchange[nf][now_change][mult_id];
					if(now_change > 0)
						PmultB = Pchange[nf][past_change][mult_id];
					else
						PmultB = 1.0;
					Pstart = Pchange[nf][now_change][start_id];
					Pperiod = Pchange[nf][now_change][period_id] + small_num;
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

				//fprintf(bm->logFile, "P_scale = %e\n", P_scale);
				P_orig = p_fish_origi[b][sp][stage][nf];
				newP = P_scale * P_orig;

				if(newP < 0.0)
					newP = 0.0;

				/* Is allowed to be > 1.0 as can represent concentration of fish and
				boats at aggregation sites (e.g. canyons) */
				p_fishi[sp][stage][nf] = newP;
			}
		}
	}

	return;
}

/**************************************************************************//**
 *	Use this to fake catch data while skipping biology - so runs faster.
 *
 *****************************************************************************/
void Catch_Skip_Biology(MSEBoxModel *bm, FILE *llogfp)
{
	int ij = 0, spcat = 0, sp = 0, pid = 0, n = 0, k = 0, nf = 0, sn = 0, rn = 0, den = 0, age_mat = 0, stage = 0;
	double spbiom = 0, q = 0, spfishing = 0, swept_area = 0, vertdistrib = 0, FCpressure = 0, sel = 0, loadDetFC = 0;

	/* Initialise values */
	for(ij=0; ij<bm->nbox; ij++){
		for(spcat=0; spcat<bm->K_num_impacted_sp; spcat++){
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				bm->Discards[ij][spcat][nf] = 0;
				for(k=0; k<bm->boxes[ij].nz; k++){
					bm->Catch[ij][spcat][nf][k] = 0.0;
				}
			}
		}
	}

	/* Assign fake catches */
	for(ij=0; ij<bm->nbox; ij++){
		if(bm->boxes[ij].type != BOUNDARY){
			for(k=0; k<bm->boxes[ij].nz; k++){
				bm->cell_vol = bm->boxes[ij].area * bm->boxes[ij].dz[k];

				/* Get total biomass - summing over each cohort */
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					swept_area = bm->FISHERYprms[nf][swept_area_id] / (bm->cell_vol * FC_hdistrib[ij][nf] + small_num);
					vertdistrib = Effort_vdistrib[ij][k][nf];
					FCpressure =  bm->Effort[ij][nf] * vertdistrib / 86400.0;

					/** Do vertebrate catches first **/
					for(sp=0; sp<bm->K_num_vert_sp; sp++){
						spcat = bm->SPtoCATid[sp];
						for(n=0; n<bm->K_num_cohorts; n++){

							sn = FunctGroupArray[sp].structNTracers[n];
							rn = FunctGroupArray[sp].resNTracers[n];
							den = FunctGroupArray[sp].NumsTracers[n];


							age_mat = (int)(bm->SP_prms[sp][age_mat_id]);
							if(n < age_mat)
								stage = 0;
							else
								stage = 1;

							spbiom = (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];

							/* Get catch per fishery */
							sel = selectivity[sp][nf][stage];
							q = bm->SP_FISHERYprms[sp][nf][q_id];
							loadDetFC = bm->SP_FISHERYprms[sp][nf][FFCDR_id];
							spfishing = FCpressure * sel* q * spbiom * (1.0 - loadDetFC) * swept_area;

							bm->Catch[ij][spcat][nf][k] += spfishing * bm->cell_vol * bm->dt;
							CatchSum[spcat][tscocatch_id] += spfishing * bm->cell_vol * bm->dt;
						}
					}

					/** Do invertebrate target species **/
					/* Cephalopods */
					pid = bm->PREYid[aCEP_id];
					sp = CEPguild_id;
					spcat = CEPcat_id;
					spbiom = bm->boxes[ij].tr[k][pid];

					/* Get catch per fishery */
					sel = selectivity[sp][nf][stage];
					q = bm->SP_FISHERYprms[sp][nf][q_id];
					loadDetFC = bm->SP_FISHERYprms[sp][nf][FFCDR_id];
					spfishing = FCpressure * sel* q * spbiom * (1.0 - loadDetFC) * swept_area;

					bm->Catch[ij][spcat][nf][k] = spfishing * bm->cell_vol * bm->dt;
					CatchSum[spcat][tscocatch_id] += spfishing * bm->cell_vol * bm->dt;

					/* Prawns */
					pid = bm->PREYid[aPWN_id];
					sp = PWNguild_id;
					spcat = PWNcat_id;
					spbiom = bm->boxes[ij].tr[k][pid];

					/* Get catch per fishery */
					sel = selectivity[sp][nf][stage];
					q = bm->SP_FISHERYprms[sp][nf][q_id];
					loadDetFC = bm->SP_FISHERYprms[sp][nf][FFCDR_id];
					spfishing = FCpressure * sel* q * spbiom * (1.0 - loadDetFC) * swept_area;

					bm->Catch[ij][spcat][nf][k] = spfishing * bm->cell_vol * bm->dt;
					CatchSum[spcat][tscocatch_id] += spfishing * bm->cell_vol * bm->dt;
				}
			}
			/* Epibenthos */
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				bm->cell_vol = bm->boxes[ij].area * bm->boxes[ij].dz[0];
				swept_area = bm->FISHERYprms[nf][swept_area_id] / (bm->cell_vol * FC_hdistrib[ij][nf] + small_num);
				vertdistrib = Effort_vdistrib[ij][0][nf];
				FCpressure =  bm->Effort[ij][nf] * vertdistrib / 86400.0;

				for(n=BG_id; n<DL_id; n++){
					pid = bm->PREYid[n];
					sp = bm->SPtoGUILD[n];
					spcat = bm->SPtoCATid[sp];
					spbiom = bm->boxes[ij].epi[pid];
					/* Get catch per fishery */
					for(nf=0; nf<bm->K_num_fisheries; nf++){
						sel = selectivity[sp][nf][stage];
						q = bm->SP_FISHERYprms[sp][nf][q_id];
						loadDetFC = bm->SP_FISHERYprms[sp][nf][FFCDR_id];
						spfishing = FCpressure * sel* q * spbiom * (1.0 - loadDetFC) * swept_area;

						bm->Catch[ij][spcat][nf][0] = spfishing * bm->cell_vol * bm->dt;
						CatchSum[spcat][tscocatch_id] += spfishing * bm->cell_vol * bm->dt;
					}
				}
			}

			/* Update catch per fishery records */
			for(k=0; k<bm->boxes[ij].nz; k++){
				for(spcat=0; spcat<bm->K_num_fishedtac_sp; spcat++){
					for(nf=0; nf<bm->K_num_fisheries; nf++){
						bm->TotCumCatch[spcat][nf] += bm->Catch[ij][spcat][nf][k];
						//fprintf(llogfp, "bm->TotCumCatch[%d][%d] = %.20e\n", spcat, nf, bm->TotCumCatch[spcat][nf]);
					}
				}
			}


			/* Save effort */
			bm->boxes[ij].fishstat[Tot_Effort_FC1_i] += bm->Effort[ij][midwcCEP_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC2_i] += bm->Effort[ij][jigCEP_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC3_i] += bm->Effort[ij][midwcFP_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC4_i] += bm->Effort[ij][dredgeBFS_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC5_i] += bm->Effort[ij][netFD_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC6_i] += bm->Effort[ij][netSH_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC7_i] += bm->Effort[ij][plineFVO_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC8_i] += bm->Effort[ij][pseineFVO_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC9_i] += bm->Effort[ij][pseineFP_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC10_i] += bm->Effort[ij][trapBMS_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC11_i] += bm->Effort[ij][trapFD_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC12_i] += bm->Effort[ij][dtrawlBMS_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC13_i] += bm->Effort[ij][dtrawlCEP_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC14_i] += bm->Effort[ij][dtrawlFD_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC15_i] += bm->Effort[ij][dtrawlFDB_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC16_i] += bm->Effort[ij][dtrawlFDO_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC17_i] += bm->Effort[ij][midwcFD_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC18_i] += bm->Effort[ij][dseineFDB_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC19_i] += bm->Effort[ij][dlineFD_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC20_i] += bm->Effort[ij][dlineFVS_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC21_i] += bm->Effort[ij][dlineSH_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC22_i] += bm->Effort[ij][diveBG_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC23_i] += bm->Effort[ij][pseineFVS_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC24_i] += bm->Effort[ij][cullPIN_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC25_i] += bm->Effort[ij][midwcPWN_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC26_i] += bm->Effort[ij][ptrawlPWN_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC27_i] += bm->Effort[ij][dtrawlFBP_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC28_i] += bm->Effort[ij][midwcZL_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC29_i] += bm->Effort[ij][trapFDE_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC30_i] += bm->Effort[ij][dlineFDE_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC31_i] += bm->Effort[ij][netFDE_id];
			bm->boxes[ij].fishstat[Tot_Effort_FC32_i] += bm->Effort[ij][mowMA_id];
			bm->boxes[ij].fishstat[Tot_Effort_Recfish_i] += bm->Effort[ij][recfish_id];

		}
	}
	return;
}


/**
 *
 * Change the Catchability of a group for a fishery.
 *
 * At present the way things work is the same changes in catchability are applied to all fisheries for each groups.
 * This is a single set of changes in catchability are read in for each group and these changes are applied across all fisheries
 * provide the num changes is correct.
 *
 *
 */
void Harvest_Scale_Q(MSEBoxModel *bm, int species, int fishery, double start, double period, double mult, FILE *llogfp) {
	double ****tempArray;
	double ****tempArrayPointer;

	/* Make sure this species and fishery combination is scaled */
	bm->SP_FISHERYprms[species][fishery][flagQchange_id] = TRUE;

	/* Increase the number of scaling events */
	bm->SP_FISHERYprms[species][fishery][Q_num_changes_id]++;

	if (((int)bm->SP_FISHERYprms[species][fishery][Q_num_changes_id]) > Q_max_num_changes) {
		Q_max_num_changes = (int)bm->SP_FISHERYprms[species][fishery][Q_num_changes_id];
	}

	/* Check to see if there is just a single dummy value in the array - if so just overwrite it */
	if(Q_max_num_changes == 1 && Qchange[species][fishery] == 0){
		Qchange[species][fishery][0][start_id] = start + bm->dayt;
		Qchange[species][fishery][0][period_id] = period;
		Qchange[species][fishery][0][mult_id] = mult;
		return;
	}

	/* Allocate a new array */
	tempArray = AllocInit4DArrayDouble(3, Q_max_num_changes, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0);

	/* Now insert the new value in the correct place */
	Copy_Change_Values(bm, Qchange[species][fishery], tempArray[species][fishery], bm->SP_FISHERYprms[species][fishery][Q_num_changes_id],
		start, period, mult);

	/* Now do some pointer magic and free up the 'old' array*/
	tempArrayPointer = Qchange;
	Qchange = tempArray;
	d_free4d(tempArrayPointer);
}



/**
 *
 * \brief Add a new mFC scaling event.
 *
 *
 */
void Harvest_Scale_mFC(MSEBoxModel *bm, int species, int fishery, double start, double period, double mult, FILE *llogfp) {
	double ****tempArray;
	double ****tempArrayPointer;


	/* Make sure this species and fishery combination is scaled */
	bm->flagchangeF = TRUE;

	/* Increase the number of scaling events */
	bm->SP_FISHERYprms[species][fishery][mFC_num_changes_id]++;

	if (((int)bm->SP_FISHERYprms[species][fishery][mFC_num_changes_id]) > mFC_num_changes_id) {
		mFC_max_num_changes = (int)bm->SP_FISHERYprms[species][fishery][mFC_num_changes_id];
	}

	/* Check to see if there is just a single dummy value in the array - if so just overwrite it */
	if(mFC_max_num_changes == 1 && mFCchange[species][fishery] == 0){
		mFCchange[species][fishery][0][start_id] = start + bm->dayt;
		mFCchange[species][fishery][0][period_id] = period;
		mFCchange[species][fishery][0][mult_id] = mult;
		return;
	}


	/* Allocate a new array */
	tempArray =  AllocInit4DArrayDouble ( 3, Q_max_num_changes, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0 );

	/* Now insert the new value in the correct place */
	Copy_Change_Values(bm, mFCchange[species][fishery], tempArray[species][fishery], bm->SP_FISHERYprms[species][fishery][mFC_num_changes_id],
		start, period, mult);

	/* Now do some pointer magic and free up the 'old' array*/
	tempArrayPointer = mFCchange;
	mFCchange = tempArray;
	d_free4d(tempArrayPointer);
}
