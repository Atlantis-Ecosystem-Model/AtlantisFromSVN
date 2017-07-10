/**
 \file
 \brief C file for process subroutines for south east ecological model
 ingroup atEcology

 File:	atprocess.c
 Author:	Beth Fulton
 Created:	21/9/2004
 Purpose:	C file for process subroutines for south east ecological model
 Revisions: 8/8/2004 Created mseecomproc.c from the seecomproc.c file

 11/8/2004 Time related routines move to msetime.c

 21/9/2004 Created atprocess.c from mseecomproc.c. And renamed
 FSL, FSO, FSF, FST and FSG to generic names so apply to
 other models/generic case.
 FSL -> FDC  (Ling -> Demersal_DC_Fish)
 FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 FSF -> FDB  (Flathead -> Demersal_B_Fish)
 FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 FSH -> SHB  (Gummy_Shark -> Shark_B)

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers. Added age structure to cephalopods; also
 and invertebrate aging and reproduction in Invertebrate_Reproduction()

 15/10/2004 Added BML and BFF.

 19/10/2004 Added Prawns

 26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG

 8/4/2005 Added Invert_Activities() to handle mortality, growth,
 assimilation and waste equations in a general way

 10/4/2005 Added Primary_Production() to handle all primary production

 16/8/2005 Put in default case for all switch statements

 1/9/2005 Added multiple stock structure (horizontal and vertical)

 28/10/2005 Modified Invert_Activities() so mortality parameters read
 straight from parameter array not feed through routine call
 (so can allow for separate juvenile and adult mortality in
 vertebrates). Similarly modified Added Primary_Production()

 18/07/2008 Bec Gorton
 Changing the code within and called by Box_Bio_Process to use the temporary data
 stores in the EcologyModule instead of Pool and NetFLUX.

 13/08/2008 Bec Gorton

 Changed the invertebrate code to store calculated values in the
 invertProps structure instead of returning values.
 Changed Eat, PrimaryProduction and InvertActivites functions
 to store returned values in the invertProps structure.

 20-01-2009 Bec Gorton
 Changed the DIET_check array to store habitat level information. This
 array is now in the atEcologyStruct and its contents are output to
 a seperate file called DietCheck.txt if the flagdietcheck flag is TRUE.

 Added the age_structure_prey species param. If this is true then the prey availability
 value in the bm->pSPageeat array is used instead of the more generic pSPEat value.

 02-02-2009 Beth Fulton
 Changed the variable called small to small_num.

 03-02-2009 Bec Gorton
 Added additional debug statements to Eat and PrimaryProduction to
 allow easy testing of the species parameters input code.


 10-03-2009 Bec Gorton
 Re-wrote the prey_avail function to make it more generic. This also changed the diagnostic output.

 18-03-2009 Bec Gorton
 Changed the Eat function to scale the epibenthic prey and predators
 based on the habitat_type value instead of the invert_types. This makes this
 code more generic. This also highlighted a potential bug in the original code.
 The old code was not doing any scaling if the predator was CEP or PWN.

 23-03-2009 Bec Gorton
 Changed Eat to no longer expect KDEP_sp as this is never used.
 Also got rid of the KDEP_sp and spPREYInfo parameters in the Invert_activites function
 these were not used.

 02-04-2009 Bec Gorton
 Changed Nutrient_lim to expect the box model so that we can get rid of the gen_nut_case parameter.
 This was just set to bm->flagnut anyway.

 06-04-2009 Beth Fulton

 Changed irr_adapt_on case so actually get values < 1 as output
 (appears bug inherited from original ERSEM code on this one)

 10-06-2009 Bec Gorton
 Fixed a bug in the invertegrate_reproduction code.
 The j_sp and a_sp value were not being calculated when they should be.

 10-06-2009 Bec Gorton
 Added the SEAGRASS invertebrate type.

 02-11-2009 Bec Gorton
 Removed references to the bm->K_num_invcohorts value.

 03-11-2009 Bec Gorton
 Removed references to bm->SPtoCATid..

 05-11-2009 Bec Gorton
 Trunk merge 1064 - Changed the spawned_biomass calculation to use the species specific values
 calculated in Parameter_Q10.

 29-01-2010 Bec Gorton
 Updated the Calculate_Catch code to reflect the changes made to the harvest library.
 Also updated some other debugging output.

 28-04-2010 Bec Gorton
 Changed the group process functions to use the new Ecology_Get_Species_LMort function
 to get the linear mortality of a group - this function will calculate apply any scaling that should occur.

 10-05-2010 Bec Gorton
 Got rid of the Ecology_Get_Species_LMort function. These calculation are now done in ParameterQ10.

 26-03-2013 Bec Gorton
 Updated the invertebrate reproduction code to work for age structure epibenthic groups.

 17-04-2013 Bec Gorton
 ATL-346 - Added support of tracking P:N:C ratios in groups.

 21-04-2013 Beth Fulton
 Added overwintering and encystment
 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "string.h"
#include "atecology.h"
#include <atHarvestLib.h>

/* Invertebrate and general routines ***********************************************/

/**
 *	\brief Nutrient Limitation
 *
 *
 *	Questions:
 *	How does this relate to upwelling or vertical flux? Is this the eddy strength?
 *
 *
 */
double Nutrient_Lim(MSEBoxModel *bm, int nut_case, int micro_case, double amt_din, double amt_si,
		double amt_fe, double amt_p, double PRatio, double P0, double P1, double KN_sp, double KS_sp, double KF_sp, double KP_sp) {
	double hN =0, xx;
	double PValue = 0;
	double x,  Pmiddle;

	/* Do the Phosphorus calculation once */
	if(bm->track_atomic_ratio == TRUE){
		Pmiddle = P0 + (P1 - P0)/2.0;
		x = (PRatio - P0) / (Pmiddle - P0);

		PValue = x * (amt_p/(KP_sp + amt_p));

		PValue = (min(1.0, max(PValue, 0)));


		if(PRatio == 0){
			printf("nut_case = %d, micro_case = %d, amt_din = %.20e, amt_si = %.20e, amt_fe = %.20e, amt_p = %.20e, KN_sp = %.20e, KS_sp = %.20e, KF_sp = %.20e,KP_sp= %e, PValue= %e\n",
						nut_case, micro_case, amt_din, amt_si, amt_fe, amt_p, KN_sp, KS_sp, KF_sp, KP_sp, PValue);


			abort();
		}
	}

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(bm->logFile, "nut_case = %d, micro_case = %d, amt_din = %.20e, amt_si = %.20e, amt_fe = %.20e, amt_p = %.20e, KN_sp = %.20e, KS_sp = %.20e, KF_sp = %.20e,KP_sp= %e, PValue= %e\n",
			nut_case, micro_case, amt_din, amt_si, amt_fe, amt_p, KN_sp, KS_sp, KF_sp, KP_sp, PValue);
	}
	if (!micro_case) {
		/* Si and N limitation only */
		switch (nut_case) {
		case leibig_id:
			hN = min(amt_din/(KN_sp + amt_din), amt_si/(KS_sp + amt_si));
			if(bm->track_atomic_ratio == TRUE){
				hN = min(PValue, hN);
			}
			break;
		case mult_nut_id:
			xx = (amt_din / (KN_sp + amt_din)) * (amt_si / (KS_sp + amt_si));
			if(bm->track_atomic_ratio == TRUE){
				xx = xx * PValue;
			}
			hN = pow(xx, 0.5);
			break;
		case WQI_id:
			if(bm->track_atomic_ratio == TRUE){
				hN = 2.0 / ((KN_sp + amt_din) / amt_din + (KS_sp + amt_si) / amt_si + 1.0/PValue);
			}else{
				hN = 2.0 / ((KN_sp + amt_din) / amt_din + (KS_sp + amt_si) / amt_si);
			}
			break;
		case monod_nut_id:
			hN = amt_din / (KN_sp + amt_din);
			break;
		default:
			quit("No such nut_case defined (%d) - value must be between 0 and 3 currently\n", nut_case);
			break;
		}
	} else {
		/* Micro-nutrient limitation */
		switch (nut_case) {
		case leibig_id:
			xx = min(amt_din/(KN_sp + amt_din), amt_si/(KS_sp + amt_si));
			hN = min(amt_fe/(KF_sp + amt_fe), xx);
			if(bm->track_atomic_ratio == TRUE){
				hN = min(PValue, hN);
			}
			break;
		case mult_nut_id:
			xx = (amt_din / (KN_sp + amt_din)) * (amt_si / (KS_sp + amt_si)) * (amt_fe / (KF_sp + amt_fe));
			if(bm->track_atomic_ratio == TRUE){
				xx = xx * PValue;
			}
			hN = pow(xx, 0.5);
			break;
		case WQI_id:
			if(bm->track_atomic_ratio == TRUE){
				hN = 3.0 / ((KN_sp + amt_din) / amt_din + (KS_sp + amt_si) / amt_si + (KF_sp + amt_fe) / amt_fe + 1.0/PValue);
			}else{
				hN = 3.0 / ((KN_sp + amt_din) / amt_din + (KS_sp + amt_si) / amt_si + (KF_sp + amt_fe) / amt_fe);
			}
			break;
		case monod_nut_id: /* Uses nut_case setting to determine which nutrient limtation to use
		 when relying on N and micro-nutrient */
			switch (bm->flagnut) {
			case leibig_id:
				hN = min(amt_din/(KN_sp + amt_din), amt_fe/(KF_sp + amt_fe));
				if(bm->track_atomic_ratio == TRUE){
					hN = min(hN, PValue);
				}
				break;
			case mult_nut_id:
				xx = (amt_din / (KN_sp + amt_din)) * (amt_fe / (KF_sp + amt_fe));
				if(bm->track_atomic_ratio == TRUE){
					xx = xx * PValue;
				}
				hN = pow(xx, 0.5);
				break;
			case WQI_id:
				if(bm->track_atomic_ratio == TRUE){
					hN = 2.0 / ((KN_sp + amt_din) / amt_din + (KF_sp + amt_fe) / amt_fe + PValue);
				}else{
					hN = 2.0 / ((KN_sp + amt_din) / amt_din + (KF_sp + amt_fe) / amt_fe);
				}
				break;
			default:
				quit("No such bm->flagnut defined (%d) - value must be between 0 and 2 currently\n", bm->flagnut);
				break;
			}
			break;
		default:
			quit("No such nut_case defined (%d) - value must be between 0 and 3 currently\n", nut_case);
			break;
		}
	}
	return (hN);
}

/**
 *	\brief Light Limitation
 *
 */

double Light_Lim(MSEBoxModel *bm, int light_case, double amt_irr, double KI_sp, double opt_irr, double prop_daylight,  double PBmax_D) {
	double hI = 0;
	double step1 = 0.0;
	double step2 = 0.0;


	switch (light_case) {
	case irr_adapt_off:
		hI = min(amt_irr/KI_sp, 1.0);
		break;
	case irr_adapt_on:
		hI = min(amt_irr/(KI_sp+opt_irr), 1.0);
		break;
	case irr_ice:
		/* From Griffith & Spitz 2009

		aB_D = 0.035		Photosynthetic efficiency Lavoie Resolute Passage 2005 (or 0.05 Smith and Herman 1991 (In situ))
							mapped to KI_sp here
		PBmax_D = 0.285		Lavoie Resolute Passage 2005 (or 0.44 Smith and Herman 1991 (In situ))
		Beta_D = 0.002		Photoinhibition  microg of C per mg of Chlorophyll a per hour per (Wm^-2)
							mapped to opt_irr here

		*/
		step1 = -1.0 * KI_sp / bm->X_CN; 	// C to N
		step2 = PBmax_D / bm->X_CN;

		// Light limitation with photoadaptation
		hI = (1.0 - exp(step1 * amt_irr / step2)) * exp(-1.0 * opt_irr * amt_irr / step2);
		break;
	default:
		quit("No such light_case defined (%d) - value must be between 0 and 1 currently\n", light_case);
		break;
	}


	/* Assume worrying about hours of daylight in the timestep,
	 if not prop_light_time setp = 1 when figuring out TimeODay()
	 */
	hI *= prop_daylight;

	return (hI);
}

/**
 * Calculate the actual biomass that can be eaten of each group by this species/cohort.
 * Also calculates how much of the prey available is plant, living, ref detritus and lab detritus.
 *
 *
 */
static void Calculate_PreyAvail(MSEBoxModel *bm, FILE *llogfp, int predatorGuildID, int cohort, int preyGuildID, double **spPREYinfo, long double *plant_prey,
		long double *living_prey, long double *living_prey_sq, long double *refdet, long double *labdet) {
	int h, habitat, pHsensitive_sp, nut_val_sensitive_sp;
	long double prey_eat, prey_active, prey_avail;
	double pHscalar = 1.0;

	/* pH effects on behaviour and exposure to predation - assume making
	 * it more available but that pHCorr < 1.0 as growth etc is falling
	 */
	if(bm->use_pHfiles){
		pHsensitive_sp = (int) (FunctGroupArray[preyGuildID].speciesParams[flagpredavaileffect_id]);
		if(pHsensitive_sp){
			pHscalar = (1.0 / FunctGroupArray[preyGuildID].pHcorr);
		} else {
			pHscalar = 1.0;
		}
	}

	/* Piggy back on the habitat loops for the seagrass cohorts */
	for (h = wc_id; h <  bm->num_active_habitats; h++) {

		/* so so fuggly  - In for testing with original code.*/
		if(strcmp(FunctGroupArray[preyGuildID].groupCode, "MB") == 0){
			if(h == wc_id)
				habitat = sed_id;
			else if(h == sed_id){
				habitat = wc_id;
			}
			else{
				habitat = h;
			}
		}
		else{
			habitat = h;
		}
		/* for invertebrates and detritus need to include availability term */
		prey_active = FunctGroupArray[preyGuildID].speciesParams[flag_id];

		/* Ignore these - this is handled separately*/
		if (FunctGroupArray[preyGuildID].groupType == LAB_DET || FunctGroupArray[preyGuildID].groupType == REF_DET
				|| FunctGroupArray[preyGuildID].groupType == CARRION)
			prey_active = 1;

		/* Get the prey availability for the pre calculated array */
		prey_avail = spPreyAvail[predatorGuildID][cohort][preyGuildID][habitat];

		// 	main_biomass_id = 0,    /* Leaves */
		// below_ground_biomass_id,	/* Roots */
		// epiphyte_biomass_id,		/* Epiphytes */

		/* If the prey is seagrass and the macro model is on get the prey availbility term for this cohort */
		/* We could do this in many more clever ways but leave it simple for now */
		if(bm->flag_macro_model && FunctGroupArray[preyGuildID].groupType == SEAGRASS){
			if(prey_avail > 0){
				prey_avail = FunctGroupArray[predatorGuildID].pSP_SG_eat[h];
			}
		}

		/* determine biomass available */
		prey_eat = spPREYinfo[preyGuildID][habitat] * prey_avail * prey_active * pHscalar;
		EATINGinfo[preyGuildID][habitat] = prey_eat;

		/**
		//if (_isnan(EATINGinfo[preyGuildID][habitat])) {
		//if ((bm->which_check == preyGuildID) && (bm->current_box == bm->checkbox)) {
		if ((predatorGuildID == 2) && (cohort == 1)) {
			fprintf(llogfp, "pred: %s, chrt: %d, prey: %s, EATINGinfo: %.20e, spPREYinfo: %.20e, prey_avail: %.20Le (hab %d), prey_active: %.20Le, prey_eat: %.20Le\n",
					FunctGroupArray[predatorGuildID].groupCode, cohort, FunctGroupArray[preyGuildID].groupCode, EATINGinfo[preyGuildID][habitat],
					spPREYinfo[preyGuildID][habitat], prey_avail, habitat, prey_active, prey_eat);
		}
		**/

		/* Check on the type of prey to work out if its plant/living etc */
		switch (FunctGroupArray[preyGuildID].groupType) {
		case LG_PHY:
		case SM_PHY:
		case DINOFLAG:
		case PHYTOBEN:
		case SEAGRASS:
		case MICROPHTYBENTHOS:


			if(bm->use_pHfiles){
				nut_val_sensitive_sp = (int) (FunctGroupArray[preyGuildID].speciesParams[flagnutvaleffect_id]);
				if ( nut_val_sensitive_sp ) {
					pHscalar = FunctGroupArray[preyGuildID].pHcorr;
				} else {
					pHscalar = 1.0;
				}
			}else{
				pHscalar = 1.0;
			}
			*plant_prey += EATINGinfo[preyGuildID][habitat] * pHscalar;
			break;
		case LAB_DET:
			*labdet += EATINGinfo[preyGuildID][habitat];
			break;
		case CARRION:
			*living_prey += EATINGinfo[preyGuildID][habitat];
			*living_prey_sq += EATINGinfo[preyGuildID][habitat] * EATINGinfo[preyGuildID][habitat];
			break;
		case REF_DET:
			*refdet += EATINGinfo[preyGuildID][habitat];
			break;
		default: /* All the rest */
			*living_prey += EATINGinfo[preyGuildID][habitat];
			*living_prey_sq += (EATINGinfo[preyGuildID][habitat] * EATINGinfo[preyGuildID][habitat]);
			break;
		}

		/**
		if((strcmp(FunctGroupArray[predatorGuildID].groupCode, "CEP") == 0)  && prey_eat > 0 ){//&& FunctGroupArray[preyGuildID].isDetritus == FALSE){
			fprintf(llogfp, "after %s - living_prey = %.20Le, plant_prey = %.20Le, prey_eat = %.20Le, prey_avail = %.20Le, labdet = %.20Le, refdet = %.20Le, biomass = %.20e, eatingInfo = %.20e\n",
					FunctGroupArray[preyGuildID].groupCode, *living_prey, *plant_prey, prey_eat, prey_avail, *labdet, *refdet,
					spPREYinfo[preyGuildID][habitat], EATINGinfo[preyGuildID][habitat]);
		}
		*/
	}
}

/**
 * \brief Consumption
 *
 * Calculate the amount of a prey eaten. The values calculated have the units
 * mg N s-1. This change per second is later calculated by the size of the timestep
 * to get the total change in mg N.
 *
 */
void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int cohort, double sp, double C_sp, double mum_sp, double KL_sp, double KU_sp, double vl_sp,
		double ht_sp, double E1_sp, double E2_sp, double EDL_sp, double EDR_sp, int sp_feed_while_spawn, int sp_spawn_now, double chrt_mat,
		double **spPREYinfo, double **spGRAZEinfo) {
	int preyID;
	int i = 0;
	int habitat;
	long double living_prey, tot_prey, living_prey_sq,  labdet, refdet, CLEAR, step1, plant_prey, graze_live;
	//long double tot_prey_sq;
	char code[100];
	int ncohort;
	int is_overwintering;

	/* Added so we can compare old and new log files */
	if (FunctGroupArray[sp_id].groupAgeType == AGE_STRUCTURED_BIOMASS && cohort == 0)
		sprintf(code, "j%s", FunctGroupArray[sp_id].groupCode);
	else
		sprintf(code, "%s", FunctGroupArray[sp_id].groupCode);

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf( llogfp,
				"EAT parameters: flagcase = %d, box %d:%d, sp_id = %s, cohort = %d, sp = %.20e, C_sp = %.20e, mum_sp = %.20e, KL_sp = %.20e, KU_sp = %.20e, vl_sp = %.20e, ht_sp = %.20e, E1_sp = %.20e, E2_sp = %.20e, EDL_sp = %.20e, EDR_sp = %.20e, sp_feed_while_spawn = %d,  sp_spawn_now = %d, chrt_mat = %.20e\n",
				flagcase, bm->current_box, bm->current_layer,  code, cohort, sp, C_sp, mum_sp, KL_sp, KU_sp, vl_sp, ht_sp, E1_sp, E2_sp, EDL_sp, EDR_sp, sp_feed_while_spawn, sp_spawn_now, chrt_mat);
	}
	/* Initialise grazing terms and determine available biomass of each prey item */
	living_prey = 0.0;
	living_prey_sq = 0.0;
	plant_prey = 0.0;
	labdet = 0.0;
	refdet = 0.0;
	graze_live = 0.0;

	if(FunctGroupArray[sp_id].groupAgeType == AGE_STRUCTURED_BIOMASS){
		ncohort = cohort;
	}else{
		ncohort = 0;
	}

	// Check if this group feeds at all - could be non-consumer, or no suitable habitat so no growth possible
	if((FunctGroupArray[sp_id].cohortSpeciesParams[ncohort][flageat_id] <= 0) || (mum_sp == 0.0)){
		for (i = 0; i < bm->K_num_tot_sp + 2; i++) {
			for(habitat = 0; habitat < bm->num_active_habitats; habitat++){
				spGRAZEinfo[i][habitat] = 0.0;
			}
		}
		FunctGroupArray[sp_id].CLEAR[cohort] = 0.0;
		FunctGroupArray[sp_id].GrazeLive[cohort] = 0.0;
		return;
	}
	//Print_Eat_Diagnostics(bm, logfp, sp_id, wc_id, 0);

	if (!sp_feed_while_spawn && sp_spawn_now) {
		if (chrt_mat < 1.0) {
			/* Adjust biomass down according to proportion of the population currently spawning */
			sp *= (1.0 - chrt_mat);
		} else if (chrt_mat == 1.0) {
			for (i = 0; i < bm->K_num_tot_sp + 2; i++) {
				for(habitat = 0; habitat < bm->num_active_habitats; habitat++){
					spGRAZEinfo[i][habitat] = 0.0;
				}
			}
			FunctGroupArray[sp_id].CLEAR[cohort] = 0.0;
			FunctGroupArray[sp_id].GrazeLive[cohort] = 0.0;

			return;
		} else
			quit("Can't have more than 100% of the population of %s spawning, cohort = %d\n", FunctGroupArray[sp_id].groupCode, cohort);
	}

	// Check for overwintering - when don't eat
	is_overwintering = FunctGroupArray[sp_id].speciesParams[overwintering_id];
	if (is_overwintering) {
		for (i = 0; i < bm->K_num_tot_sp + 2; i++) {
			for(habitat = 0; habitat < bm->num_active_habitats; habitat++){
				spGRAZEinfo[i][habitat] = 0.0;
			}
		}
		FunctGroupArray[sp_id].CLEAR[cohort] = 0.0;
		FunctGroupArray[sp_id].GrazeLive[cohort] = 0.0;

		return;
	}

	//TODO: Check that BB and PB will be ignored when we turn off the groupEatOrder.
	for (i = 0; i < bm->K_num_tot_sp; i++) {
	#ifdef ORIGINAL_GROUP_ORDER
		preyID = groupEatOrder[i];
		if(preyID == -1)
		continue;
	#else
		preyID = i;
	#endif
		if (FunctGroupArray[preyID].isVertebrate == FALSE) {
			for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++)
				spGRAZEinfo[preyID][habitat] = 0.0;

			/* Calculate how much of each possible prey biomass is actually available for consumption by this group/cohort
			 * The results of these calculations are stored in the EATINGinfo array.
			 */
			Calculate_PreyAvail(bm, llogfp, sp_id, cohort, preyID, spPREYinfo, &plant_prey, &living_prey, &living_prey_sq, &refdet, &labdet);
		}
	}

	/*
	 * Now do availcatch_id and availfish_id.
	 */
	EATINGinfo[availfish_id][wc_id] = spPREYinfo[availfish_id][wc_id];
	living_prey += EATINGinfo[availfish_id][wc_id];
	living_prey_sq += EATINGinfo[availfish_id][wc_id] * EATINGinfo[availfish_id][wc_id];
	
	EATINGinfo[availcatch_id][wc_id] = spPREYinfo[availcatch_id][wc_id];
	living_prey += EATINGinfo[availcatch_id][wc_id];
	living_prey_sq += EATINGinfo[availcatch_id][wc_id] * EATINGinfo[availcatch_id][wc_id];

	tot_prey = living_prey + plant_prey + labdet + refdet + small_num;
	//tot_prey_sq = living_prey_sq + (plant_prey * plant_prey) + (labdet * labdet) + (refdet * refdet);

	switch (flagcase) {
	case eat_holling2:
		/* Calculate the clearance rate */

		step1 = 1.0 + (living_prey * E1_sp + plant_prey * E2_sp
					+ labdet * EDL_sp + refdet * EDR_sp) * C_sp / mum_sp;

		if(!step1) step1 = small_num;

		CLEAR  = sp * C_sp / step1;

		if (CLEAR < 0.0)
			CLEAR = 0.0;

		/* calculate the biomass actually eaten of each prey group */
		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
					spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR;

					/**
					//if ((bm->which_check == sp_id) && (bm->current_box == bm->checkbox) && (cohort < 1)) {
					if ((bm->which_check == sp_id) || (bm->which_check == i)){
						fprintf(llogfp,"Time %e box%d-%d %s-%d eating %s hab: %d, spGRAZEinfo: %e, EATINGinfo: %e CLEAR: %Lf ",
							bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[sp_id].groupCode, cohort, FunctGroupArray[i].groupCode, habitat, spGRAZEinfo[i][habitat], EATINGinfo[i][habitat], CLEAR);
						fprintf(llogfp,"CLEAR: %Lf, step1: %Lf, living_prey: %Lf, E1_sp: %e, plant_prey: %Lf, E2_sp: %e, labdet: %Lf, EDL_sp: %e, refdet: %Lf EDR_sp: %e, C_sp: %e, mum_sp: %e, sp: %e,\n",
							CLEAR, step1, living_prey, E1_sp, plant_prey, E2_sp, labdet, EDL_sp, refdet, EDR_sp, C_sp, mum_sp, sp);
					}
					**/
				}
			}
		}

		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR;
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR;

		/*
		if ((sp_id == bm->which_check) && (bm->current_box == bm->checkbox)) {
			fprintf(llogfp,"Time %e %s-%d eating %s hab: %d, spGRAZEinfoFISH: %e, EATINGinfoFISH: %e CLEAR: %Lf\n",
				bm->dayt, FunctGroupArray[sp_id].groupCode, cohort, FunctGroupArray[i].groupCode, habitat, spGRAZEinfo[availfish_id][wc_id], EATINGinfo[availfish_id][wc_id], CLEAR);
			fprintf(llogfp,"Time %e %s-%d eating %s hab: %d, spGRAZEinfoCATCH: %e, EATINGinfoCATCH: %e CLEAR: %Lf\n",
				bm->dayt, FunctGroupArray[sp_id].groupCode, cohort, FunctGroupArray[i].groupCode, habitat, spGRAZEinfo[availcatch_id][wc_id], EATINGinfo[availcatch_id][wc_id], CLEAR);
		}
		*/

		FunctGroupArray[sp_id].CLEAR[cohort] = CLEAR;
		break;

	case eat_holling1:
		if ((C_sp * tot_prey) > (mum_sp / E1_sp)) {
			CLEAR = sp * mum_sp / E1_sp;

			if (CLEAR < 0.0)
				CLEAR = 0.0;

			/* calculate the amount actually eaten of each prey group */
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
					if (FunctGroupArray[i].isVertebrate == FALSE) {
						spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR / tot_prey;
					}
				}
			}
			spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR / tot_prey;
			spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR / tot_prey;

		} else {
			CLEAR = C_sp * sp;

			if (CLEAR < 0.0)
				CLEAR = 0.0;

			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE) {
					for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
						spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR;
					}
				}
			}
			spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR;
			spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR;
		}

		FunctGroupArray[sp_id].CLEAR[cohort] = CLEAR;

		break;
	case eat_holling3:
		CLEAR = sp * C_sp / (1.0 + (living_prey_sq * E1_sp + plant_prey * plant_prey * E2_sp + labdet * labdet * EDL_sp + refdet * refdet * EDR_sp) * C_sp
				/ mum_sp);

		if (CLEAR < 0.0)
			CLEAR = 0.0;

		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
					spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * EATINGinfo[i][habitat] * CLEAR;
				}
			}
		}
		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * EATINGinfo[availfish_id][wc_id] * CLEAR;
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * EATINGinfo[availcatch_id][wc_id] * CLEAR;

		FunctGroupArray[sp_id].CLEAR[cohort] = CLEAR;
		break;
	case eat_ecosim: /* Not used at present */
		quit("At this point case 3 (ecosim-based) feeding is not implemented reset the case and try again");
		/* QBij=aijVij/(1+hjSiaijVij) where aij is the rate of effective search by predator j for
		 type i prey, hj is the predator handling time parameter, and Vij is the instantaneous density
		 of prey type i vulnerable to predator j.

		 At each simulation time step the program updates an estimate of the ratio of predator
		 search time to total time (this ratio is given by Psj=1/(1+hjSiaijVij)  in the Holling
		 formulation), using this update to provide an improved estimate of the Vij.

		 */
		break;
	case eat_minmax:

		step1 = 0;

		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
					FEEDinfo[i][habitat] = EATINGinfo[i][habitat] * Util_Mich_Ment(EATINGinfo[i][habitat], KL_sp);
					step1 += FEEDinfo[i][habitat];
				}
			}
		}

		FEEDinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * Util_Mich_Ment(EATINGinfo[availfish_id][wc_id], KL_sp);
		step1 += FEEDinfo[availfish_id][wc_id];

		FEEDinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * Util_Mich_Ment(EATINGinfo[availcatch_id][wc_id], KL_sp);
		step1 += FEEDinfo[availcatch_id][wc_id];

		CLEAR = sp * C_sp / (step1 + KU_sp);

		if (CLEAR < 0.0)
			CLEAR = 0.0;

		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
					spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR * mum_sp * FEEDinfo[i][habitat];
				}
			}
		}
		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR * mum_sp * FEEDinfo[availfish_id][wc_id];
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR * mum_sp * FEEDinfo[availcatch_id][wc_id];

		FunctGroupArray[sp_id].CLEAR[cohort] = CLEAR;
		break;
	case eat_holling3size:
		CLEAR = sp * vl_sp * tot_prey / (1.0 + vl_sp * ht_sp);

		if (CLEAR < 0.0)
			CLEAR = 0.0;

		/* calculate the amount actually eaten of each prey group */

		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
					spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR / tot_prey;
				}
			}
		}
		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR / tot_prey;
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR / tot_prey;

		FunctGroupArray[sp_id].CLEAR[cohort] = CLEAR;
		break;
	case eat_ratio_dependent:
		quit("Ask Beth to finish coding this\n");
		/*
		 Put in ratio dependent + all functional responses from Kinzey paper - interference, pre-emption, Hassell-Varley, Ecosim
		 */
		break;
	default:
		quit("No such pred_case defined (%d) - value must be between 0 and 5 currently\n", flagcase);
		break;

	}

	graze_live = 0.0;

	/* Corrections when dealing with epibenthic predators or prey */
	for (preyID = 0; preyID < bm->K_num_tot_sp; preyID++) {
#ifdef ORIGINAL_GROUP_ORDER
		i = groupEatOrder[preyID];
		if(i == -1)
		continue;
#else
		i = preyID;
#endif

		if (FunctGroupArray[i].isVertebrate == FALSE) {

			/* if not epibenthic predator convert epibenthic prey back to m-2 */
			if (FunctGroupArray[sp_id].habitatType != EPIFAUNA) {
				if (FunctGroupArray[i].habitatType == EPIFAUNA) {
					if(FunctGroupArray[i].groupType == SEAGRASS){
						spGRAZEinfo[i][main_biomass_id] *= smLayerThick;
						spGRAZEinfo[i][below_ground_biomass_id] *= smLayerThick;
						spGRAZEinfo[i][epiphyte_biomass_id] *= smLayerThick;

					}else{
						spGRAZEinfo[i][epi_id] *= smLayerThick;
					}
				}
			} else {
				if (FunctGroupArray[i].groupType != REF_DET) { /* not 100% sure about this - might be a bug in the original code */
					/* if epibenthic predator convert watercolumn and sediment prey */

					if(FunctGroupArray[i].groupType == SEAGRASS){
						spGRAZEinfo[i][main_biomass_id] /= smLayerThick;
						spGRAZEinfo[i][below_ground_biomass_id] /= smLayerThick;
						spGRAZEinfo[i][epiphyte_biomass_id] /= smLayerThick;
					}else{
						spGRAZEinfo[i][wc_id] /= wcLayerThick;
						spGRAZEinfo[i][sed_id] /= smLayerThick;
					}

				}
			}

			/* Update GrazeLive - units in m-3 */

			/* Add the epibenthic prey to graze_live in m-3 */
			if (FunctGroupArray[i].groupType != MICROPHTYBENTHOS) {
				if(FunctGroupArray[i].groupType == SEAGRASS){
					graze_live += spGRAZEinfo[i][main_biomass_id] / smLayerThick;
					graze_live += spGRAZEinfo[i][epiphyte_biomass_id] / smLayerThick;
					graze_live += spGRAZEinfo[i][below_ground_biomass_id] / smLayerThick;
				}else{
					graze_live += spGRAZEinfo[i][epi_id] / smLayerThick;
				}
			}
			if ((FunctGroupArray[i].groupType != SEAGRASS && FunctGroupArray[i].groupType != LAB_DET && FunctGroupArray[i].groupType != REF_DET && FunctGroupArray[i].groupType != CARRION)) {
				/* Add the wc and sed values */
				graze_live += spGRAZEinfo[i][wc_id];
				graze_live += spGRAZEinfo[i][sed_id];
			}

			/* See if we need to check the diet for this combination */
			for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
				if (spGRAZEinfo[i][habitat] > 0) {
					DIET_check[sp_id][i][habitat] += spGRAZEinfo[i][habitat];
				}
			}

			/* Add in a check to make sure things are still in control */
			for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++){
				if(!_finite(spGRAZEinfo[i][habitat] )){
					printf("In Eat for group %s, cohort %d. Amount of %s eaten is infinite\n", FunctGroupArray[sp_id].groupCode, cohort,
						FunctGroupArray[i].groupCode);
					quit("");
				}
			}
		}
	}

	/* Now deal with the available catch and fish values - don't need to worry about correcting the units here */

#if TURN_OFF_EATING_VERTS
	spGRAZEinfo[availfish_id][wc_id] = 0;
#endif
	graze_live += spGRAZEinfo[availfish_id][wc_id];
	graze_live += spGRAZEinfo[availcatch_id][wc_id];

	/**
	//if (!(_finite(graze_live))) {

		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				if(strcmp(FunctGroupArray[i].groupCode, "ZM") == 0){
					for (habitat = wc_id; habitat <= epi_id; habitat++) {
						if(spGRAZEinfo[i][habitat] > 0)
						fprintf(llogfp, "box: %d, pred %s eats %.20e %s, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %.20e, CLEAR: %.20Le\n", bm->current_box,
								FunctGroupArray[sp_id].groupCode, spGRAZEinfo[i][habitat], FunctGroupArray[i].groupCode, wcLayerThick, smLayerThick,
								EATINGinfo[i][habitat], CLEAR);
					}
				}
			}
		}
//		for (habitat = wc_id; habitat <= epi_id; habitat++) {
//			if(spGRAZEinfo[i][habitat] > 0)
//			fprintf(llogfp, "box: %d, pred %s eats %.20e preyfish, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %.20e, CLEAR: %.20Le\n", bm->current_box,
//					FunctGroupArray[sp_id].groupCode, spGRAZEinfo[i][habitat], wcLayerThick, smLayerThick, EATINGinfo[i][habitat], CLEAR);
//		}
	}
	**

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if ((bm->which_check == i) && (bm->current_box == bm->checkbox)){
			for (habitat = wc_id; habitat <= epi_id; habitat++) {
				if(spGRAZEinfo[i][habitat] > 0)
					fprintf(llogfp, "box: %d, pred %s eats %.20e %s, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %.20e, CLEAR: %.20Le\n", bm->current_box,
						FunctGroupArray[sp_id].groupCode, spGRAZEinfo[i][habitat], FunctGroupArray[i].groupCode, wcLayerThick, smLayerThick,
						EATINGinfo[i][habitat], CLEAR);
			}
		}
	}
	*/

	FunctGroupArray[sp_id].GrazeLive[cohort] = graze_live;

	/*if (((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))) {
	if ((bm->which_check == sp_id) && (bm->current_box == bm->checkbox) && (cohort < 1)) {
		fprintf(
				llogfp,
				"Eat outcomes: sp_id = %s:%d, tot_prey = %.20Le, living_prey = %.20Le, plant_prey = %.20Le, labdet = %.20Le, refdet = %.20Le, spGRAZEinfo[availfish_id][wc_id] = %.20e, spGRAZEinfo[availcatch_id][wc_id] = %.20e, GrazeLive = %.20Le, CLEAR = %.20e\n",
				code, cohort, tot_prey, living_prey, plant_prey, labdet, refdet, spGRAZEinfo[availfish_id][wc_id], spGRAZEinfo[availcatch_id][wc_id],
				FunctGroupArray[sp_id].GrazeLive[cohort], FunctGroupArray[sp_id].CLEAR[cohort]);
	}
	*/
	return;

}

/**
 *	\brief Invertebrate metabolic, consumption and waste processes
 *
 */
void Invert_Activities(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, FILE *llogfp, int guild, int cohort, double SP, double E_SP, double EDL_SP, double EDR_SP, double bact_DL,
		double bact_DR, double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale, double mL_other, double FDL_SP, double DL, double DR,
		double DLsed, double DRsed, double **spGRAZEinfo) {

	double SPmort, SPmortNH, SPgrazePB, SPgrazeBB, SPgrazeDR, SPgrazeDL, SPprodnDET, growth_scalar;
	double mL_SP = Ecology_Get_Linear_Mortality(bm, guild, cohort, cohort) + mL_other;
	double mQ_SP = FunctGroupArray[guild].cohortSpeciesParams[cohort][mQ_id];
	double mE_SP = FunctGroupArray[guild].cohortSpeciesParams[cohort][mE_id];
	double FDM_SP = FunctGroupArray[guild].speciesParams[FDMort_id];
	double FDG_SP = FunctGroupArray[guild].speciesParams[FDG_id];
	double FDGDL_SP = FunctGroupArray[guild].speciesParams[FDGDL_id];
	double FDGDR_SP = FunctGroupArray[guild].speciesParams[FDGDR_id];
	double cyst_growth = 0.0;
	double cyst_transfer = 0.0;
	double dummy = MAXDOUBLE;
	char code[100];
	int habitat;
	double scalar;
	double mortality_scalar;


	/* If there is a scalar to apply then grab it now */
	if(bm->scale_all_mortality == TRUE){
		mortality_scalar = Ecology_Get_Mortality_Scalar(bm, guild, cohort);
	}else{
		mortality_scalar = 1.0;
	}



	growth_scalar = 1.0;

	if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED_BIOMASS && cohort == 0)
		sprintf(code, "j%s", FunctGroupArray[guild].groupCode);
	else
		sprintf(code, "%s", FunctGroupArray[guild].groupCode);


	if (((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))) {
		fprintf(
				llogfp,
				"Invert_Activities, sp_id = %s, sp = %.20e, E_SP = %.20e, EDL_SP = %.20e, EDR_SP = %.20e, bact_DL = %.20e, bact_DR = %.20e, sedbact_DL = %.20e, sedbact_DR = %.20e, PB_scale = %.20e, BB_scale = %.20e, mL_other = %.20e, SPgrazeLive = %.20Le, FDL_SP = %.20e, DL = %.20e, DR = %.20e, DLsed = %.20e, DRsed = %.20e, mL_SP = %e, mQ_SP = %e\n\n ",
				code, SP, E_SP, EDL_SP, EDR_SP, bact_DL, bact_DR, sedbact_DL, sedbact_DR, PB_scale, BB_scale, mL_other,
				FunctGroupArray[guild].GrazeLive[cohort], FDL_SP, DL, DR, DLsed, DRsed, mL_SP, mQ_SP);
	}

	SPgrazeDR = 0.0;
	SPgrazeDL = 0.0;

	for (habitat = wc_id; habitat <  bm->num_active_habitats; habitat++) {
		SPgrazeDR += spGRAZEinfo[RefDetIndex][habitat];
		SPgrazeDL += spGRAZEinfo[LabDetIndex][habitat];
	}

	/* Start with grazing on bacteria - in m-3 */
	SPgrazePB = (spGRAZEinfo[LabDetIndex][wc_id] * bact_DL / (DL + small_num) + spGRAZEinfo[RefDetIndex][wc_id] * bact_DR / (DR + small_num)) * PB_scale;

	SPgrazeBB = (spGRAZEinfo[LabDetIndex][sed_id] * sedbact_DL / (DLsed + small_num) + spGRAZEinfo[RefDetIndex][sed_id] * sedbact_DR / (DRsed + small_num))
			* BB_scale;

	FunctGroupArray[guild].GrazeLive[cohort] += SPgrazePB + SPgrazeBB;

	/* Check whether overwintering or not */
	FunctGroupArray[guild].speciesParams[overwintering_id] = Check_OverWintering(bm, llogfp, guild);
	if (FunctGroupArray[guild].speciesParams[overwintering_id] > 0)
		Encystment(bm, llogfp, guild, SP, dummy, &cyst_growth, &cyst_transfer);  // Enter nutrients as MAXDOUBLE as invertebrate consumers don't trigger on this
	else {
		cyst_growth = 0.0;
		cyst_transfer = 0.0;
	}

	/* Do mortality */
	bm->calcMLinearMort[guild][current_id] += (mortality_scalar * (mL_SP * SP + cyst_transfer));
	bm->calcELinearMort[guild][current_id] += (mortality_scalar * (mE_SP * SP));
	bm->calcMQuadMort[guild][current_id] += (mortality_scalar * (mQ_SP * SP * SP));

	SPmort = mortality_scalar * ((mL_SP + mE_SP + mQ_SP * SP) * SP + cyst_transfer);
	FunctGroupArray[guild].mortality[cohort] = SPmort;
	bm->calcTrackedMort[guild][cohort][0][ongoingM1_id] += (FunctGroupArray[guild].mortality[cohort] * FunctGroupArray[guild].speciesParams[Mdt_id]);

	/* If epibenthos need to get in m-3 for the rest of detritus and NH release calculations */
	if (FunctGroupArray[guild].groupType == SED_EP_FF) {
		SPmortNH = SPmort / wcLayerThick;
		SPmort /= smLayerThick;
	} else if (FunctGroupArray[guild].groupType == SED_EP_OTHER || FunctGroupArray[guild].groupType == MOB_EP_OTHER) {
		SPmortNH = SPmort / smLayerThick;
		SPmort /= smLayerThick;
	} else {
		SPmortNH = SPmort;
	}

	/* Do detritus production */
	SPprodnDET = FunctGroupArray[guild].GrazeLive[cohort] * (1.0 - E_SP) * FDG_SP + SPgrazeDR * (1.0 - EDR_SP) * FDGDR_SP + SPgrazeDL * (1.0
			- EDL_SP) * FDGDL_SP + SPmort * FDM_SP;

 	/* Return the final growth, waste etc values */
	spGRAZEinfo[pelagicBactIndex][WC] = SPgrazePB;
	spGRAZEinfo[SedBactIndex][SED] = SPgrazeBB;

	/* Growth */
	FunctGroupArray[guild].grazing[cohort] = FunctGroupArray[guild].GrazeLive[cohort] + SPgrazeDR + SPgrazeDL;
	FunctGroupArray[guild].growth[cohort] = (E_SP * FunctGroupArray[guild].GrazeLive[cohort] + EDR_SP * SPgrazeDR + EDL_SP * SPgrazeDL + cyst_growth);

	if(bm->track_atomic_ratio == TRUE){
		if (FunctGroupArray[guild].groupType == SED_EP_FF || FunctGroupArray[guild].groupType == SED_EP_OTHER || FunctGroupArray[guild].groupType
					== MOB_EP_OTHER)
			scalar = smLayerThick;
		else
			scalar = 1.0;

		if (FunctGroupArray[guild].groupType == CEP)
			Transfer_To_Pred(bm, boxLayerInfo, spGRAZEinfo, habitatType, guild, cohort, scalar, E_SP, EDR_SP, EDL_SP, WC);
		else
			Transfer_To_Pred(bm, boxLayerInfo, spGRAZEinfo, habitatType, guild, cohort, scalar, E_SP, EDR_SP, EDL_SP, habitatType);

	}

	/**
	 Ammonia and detritus production by grazers.

	 There are two ways in which grazers can contribute to both the ammonia pool
	 and the labile detritus pool. Part of the losses which occur between grazing
	 and growth, and are summarised by the growth efficiency E, can be attributed
	 to production of particulate detritus either through inefficient feeding or
	 faecal production. The remainder are due to respiration, and excretion of the
	 associated nitrogen as ammonia. The fraction allocated to detritus is
	 denoted by FDG. In the model, only one size class of labile detritus is
	 used, and this sinks comparatively rapidly. However, the particulate
	 material produced by small_num phytoplankton and microzooplankton is very small,
	 and should remain in the water column. To correct for this, a larger
	 fraction of the losses from microzooplankton are directly recycled as ammonia.
	 The other losses which occur from the grazer pool are due to mortality.
	 Again, these are partitioned between detritus production and ammonia
	 production, with a fraction FDM going to detritus. It follows that:
	 **/

	FunctGroupArray[guild].releaseNH[cohort] = SPmortNH * (1.0 - FDM_SP) +
			FunctGroupArray[guild].GrazeLive[cohort] * (1.0 - E_SP) * (1.0 - FDG_SP) +
			SPgrazeDR * (1.0 - EDR_SP) * (1.0 - FDGDR_SP) +
			SPgrazeDL * (1.0 - EDL_SP) * (1.0 - FDGDL_SP);

	FunctGroupArray[guild].prodnDL[cohort] = SPprodnDET * FDL_SP;
	FunctGroupArray[guild].prodnDR[cohort] = SPprodnDET * (1.0 - FDL_SP);

	/* Handle zooplankton excretion */
	if(bm->track_atomic_ratio == TRUE){
		Zooplankton_Excretion(bm,  boxLayerInfo,  habitatType,  guild, cohort, FunctGroupArray[guild].releaseNH[cohort]);
		/* Transferral to DL and DR is handled in Update_Detritus() */
	}

	/* If epibenthos need to set back to m-2 */
	if (FunctGroupArray[guild].groupType == SED_EP_FF || FunctGroupArray[guild].groupType == SED_EP_OTHER || FunctGroupArray[guild].groupType
			== MOB_EP_OTHER)
		FunctGroupArray[guild].growth[cohort] *= smLayerThick;


//	if ((bm->which_check == guild) && (bm->current_box == bm->checkbox)) {
    if (((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))) {
		fprintf(llogfp,
				"Time: %e, Invert_Activities outcomes: sp_id = %s, SPgrazePB = %.20e, SPgrazeBB = %.20e, GrazeLive = %.20Le, mortality = %.20e, grazing = %.20e, growth = %.20e, releaseNH = %.20e, prodnDL = %.20e, prodnDR = %.20e growth_scalar: %e\n",
				bm->dayt, code, SPgrazePB, SPgrazeBB, FunctGroupArray[guild].GrazeLive[cohort],
				FunctGroupArray[guild].mortality[cohort], FunctGroupArray[guild].grazing[cohort],
				FunctGroupArray[guild].growth[cohort], FunctGroupArray[guild].releaseNH[cohort],
				FunctGroupArray[guild].prodnDL[cohort], FunctGroupArray[guild].prodnDR[cohort], growth_scalar);
	}


	return;
}

/**
 *	\brief Whether overwintering (encysting or not) - based on Samuelsen et al (2009) MEPS 386: 163�180
 *
 */
double Check_OverWintering(MSEBoxModel *bm, FILE *llogfp, int sp_id)
{
	int ans = 0;
	int overStartDay = 0;
	int overEndDay = 0;
	double overStartTemp = 0.0;
	double overEndTemp = 0.0;

	switch(FunctGroupArray[sp_id].isOverWinter) {
	case no_overwintering:
		ans = 0;
		break;
	case date_overwintering:
		overStartDay = (int)(FunctGroupArray[sp_id].speciesParams[overwinterStartTofY_id]);
		overEndDay = (int)(FunctGroupArray[sp_id].speciesParams[overwinterEndTofY_id]);

		if(overStartDay <= overEndDay){
			if ((bm->TofY >= overStartDay) && (bm->TofY < overEndDay)){
				ans = 1;
			} else {
				ans = 0;
			}
		} else {
			if ((bm->TofY >= overStartDay) || (bm->TofY < overEndDay)){
				ans = 1;
			} else {
				ans = 0;
			}
		}
		break;
	case enviro_overwintering:
		overStartTemp = (int)(FunctGroupArray[sp_id].speciesParams[overwinterStartTemp_id]);
		overEndTemp = (int)(FunctGroupArray[sp_id].speciesParams[overwinterEndTemp_id]);

		if(H2Otemp < overStartTemp)
			ans = 1;
		if(H2Otemp > overEndTemp)
			ans = 0;

		break;
	default:
		ans = 0;
		break;
	}

	return ans;
}

/**
 *	\brief Primary productivity
 *
 */
void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case, int macro_producer, double sp_biom,
		double DIN, double NH, double NO, double Si, double Fe, double P, double PRatio, double C, double CRatio,
		double IRR, double mum, double E_sp, double mL_other, double SPmax,
		double area_hab, double *spUptakeNO,
		double *spUptakeSi, double *spUptakeFe, double *spUptakeP,  double *spUptakeC, double *sphN) {

	double hN_sp, hI_sp, sp_grow, scale_uptake, uptakeNH, uptakeNO, uptakeSi, uptakeFe, uptakeP = 0, uptakeC = 0;
	double mL_sp = Ecology_Get_Linear_Mortality(bm, sp_id, 0, 0) + mL_other;
	double mE_sp = FunctGroupArray[sp_id].cohortSpeciesParams[0][mE_id];
	double cyst_transfer = 0.0;
	double prop_daylight;
	double P0 = FunctGroupArray[sp_id].speciesParams[P_min_internal_id];
	double P1 = FunctGroupArray[sp_id].speciesParams[P_max_internal_id];
	double mortality_scalar;


	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(
			llogfp,
			"Primary_Production parameters: sp_id = %d, micro_case = %d, lim_case = %d, macro_producer = %d, sp = %.20e, DIN = %.20e, NH = %.20e, NO = %.20e, Si = %.20e, Fe = %.20e, KN_sp = %.20e, KS_sp = %.20e, KF_sp = %.20e, KI_sp = %.20e, IRR = %.20e, OPT_IRR_sp = %.20e, mum_sp = %.20e, E_sp = %.20e, KLYS_sp = %.20e, mL_other = %.20e, SPmax = %.20e, area_hab = %.20e, mL_sp = %.20e\n",
			sp_id, micro_case, lim_case, macro_producer, sp_biom, DIN, NH, NO, Si, Fe, FunctGroupArray[sp_id].speciesParams[KN_id],
			FunctGroupArray[sp_id].speciesParams[KS_id], FunctGroupArray[sp_id].speciesParams[KF_id], FunctGroupArray[sp_id].speciesParams[KI_id], IRR,
			FunctGroupArray[sp_id].SP_IRR, mum, E_sp, FunctGroupArray[sp_id].speciesParams[KLYS_id],
			mL_other, SPmax, area_hab, mL_sp);

	}
	/* Loop over strata here */

	/* Calculate limitation factors */
	//P = 0;
	hN_sp = Nutrient_Lim(bm, lim_case, micro_case, DIN, Si, Fe, P, PRatio, P0, P1,
			FunctGroupArray[sp_id].speciesParams[KN_id], FunctGroupArray[sp_id].speciesParams[KS_id],
			FunctGroupArray[sp_id].speciesParams[KF_id], FunctGroupArray[sp_id].speciesParams[KP_id]);

	//if(bm->ecotest > 1 && hN_sp <= small_num){
	if(hN_sp <= small_num){

		fprintf(bm->logFile, "group %s is nutrient limited in box %d, layer %d, DIN (NO + NH) = %e, Si = %e, Fe = %e, P = %e\n",  FunctGroupArray[sp_id].groupCode, bm->current_box, bm->current_layer,
						DIN, Si, Fe, P);
		warn("group %s is nutrient limited in box %d, layer %d, DIN (NO + NH) = %e, Si = %e, Fe = %e, P = %e. lim_case = %d, micro_case= %d\n",  FunctGroupArray[sp_id].groupCode, bm->current_box, bm->current_layer,
				DIN, Si, Fe, P, lim_case, micro_case);
	}

	*sphN = hN_sp;

	prop_daylight = bm->boxes[bm->current_box].prop_light_time;
	hI_sp = Light_Lim(bm, bm->flaglight, IRR, FunctGroupArray[sp_id].speciesParams[KI_id], FunctGroupArray[sp_id].SP_IRR, prop_daylight, 0.0);

	/* eddy_strength is a value per box. Think this is read in from the bgm file?
	 * Eddy_scale is an input parameter from the input biology file
	 */
	/* Calculate resulting growth */
	if (!macro_producer){
		sp_grow = sp_biom * mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale;
	}else{
		if(bm->ecotest > 1 && area_hab ==0 ){
			warn("Group %s has no suitable substrate habitats in box %d, layer %d. Will result in 0 growth.\n", FunctGroupArray[sp_id].groupCode, bm->current_box, bm->current_layer);
		}

		sp_grow = sp_biom * mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale
				* min(1.0,max(0.0,(1.0 - sp_biom / (SPmax * area_hab + small_num))));
	}

	/* Check for encystment
	 *
	 * Cysts "hatching" = add to growth
	 * Cysts forming and sinking = local additional mortality with cysts being moved into a global to settle on the bottom
	 *
	 */
	FunctGroupArray[sp_id].speciesParams[overwintering_id] = Check_OverWintering(bm, llogfp, sp_id);
	if (FunctGroupArray[sp_id].speciesParams[overwintering_id] > 0){
		Encystment(bm, llogfp, sp_id, sp_biom, DIN, &sp_grow, &cyst_transfer);
	}
//	else {
//		cyst_growth = 0.0;
//		cyst_transfer = 0.0;
//	}

	FunctGroupArray[sp_id].growth[0] = sp_grow;

	/* End loop over strata */

	/* Calculate nutrient uptake */
	uptakeNH = sp_grow * (NH / (FunctGroupArray[sp_id].speciesParams[KN_id] + NH)) * ((FunctGroupArray[sp_id].speciesParams[KN_id] + DIN) / DIN);
	uptakeNO = sp_grow * (NO / (FunctGroupArray[sp_id].speciesParams[KN_id] + DIN))
			* (FunctGroupArray[sp_id].speciesParams[KN_id]	/ (FunctGroupArray[sp_id].speciesParams[KN_id] + NH))
			* (1.0 + FunctGroupArray[sp_id].speciesParams[KN_id] / DIN);

	if (lim_case != one_nut_lim)
		uptakeSi = sp_grow * X_SiN;
	else
		uptakeSi = 0.0;

	if (micro_case)
		uptakeFe = sp_grow * X_FeN;
	else
		uptakeFe = 0.0;

	/* Cap nutrient uptake to what is available */
	scale_uptake = 1.0;
	if (uptakeNH > NH)
		scale_uptake = NH / uptakeNH;
	if (uptakeNO > NO)
		scale_uptake = max(scale_uptake, NO / uptakeNO);
	if (uptakeSi > Si)
		scale_uptake = max(scale_uptake, Si / uptakeSi);
	if (uptakeFe > Fe)
		scale_uptake = max(scale_uptake, Fe / uptakeFe);

	/* Assign uptake */
	FunctGroupArray[sp_id].uptakeNH[0] = uptakeNH * scale_uptake;

	/* If there is a scalar to apply then grab it now */
	if(bm->scale_all_mortality == TRUE){
		mortality_scalar = Ecology_Get_Mortality_Scalar(bm, sp_id, 0);
	}else{
		mortality_scalar = 1.0;
	}

	/* Calculate mortality and lysis - do before P and C calcs.*/
	FunctGroupArray[sp_id].mortality[0] = mortality_scalar * ((mL_sp + mE_sp) * sp_biom + cyst_transfer);
	FunctGroupArray[sp_id].lysis[0] = mortality_scalar * (FunctGroupArray[sp_id].speciesParams[KLYS_id] * sp_biom / (hN_sp + 0.1));

	if(bm->track_atomic_ratio == TRUE && sp_biom > bm->min_pool){

		/* Calculate P uptake */
		uptakeP = Calculate_Phosphorus_Uptake(bm, sp_id, sp_grow, PRatio, P, sp_biom);


		/* Now do carbon */
		uptakeC = Calculate_Carbon_Uptake(bm, sp_id, sp_grow, CRatio);

	}

	if(bm->ecotest > 1){
		if(!_finite(FunctGroupArray[sp_id].uptakeNH[0])){
			printf("group %s - uptakeNH = %e, scale_uptake = %e, DIN = %e, NH= %e, sp_grow= %e\n",
					FunctGroupArray[sp_id].groupCode, uptakeNH, scale_uptake, DIN, NH, sp_grow);
			quit("ERROR: uptakeNH is infinite.\n");
		}
	}
	*spUptakeNO = uptakeNO * scale_uptake;
	*spUptakeSi = uptakeSi * scale_uptake;
	*spUptakeFe = uptakeFe * scale_uptake;
	*spUptakeP = uptakeP * scale_uptake;
	*spUptakeC = uptakeC * scale_uptake;

	if(bm->track_atomic_ratio == TRUE && sp_biom > bm->min_pool){
		PP_uptake(bm, sp_id, FunctGroupArray[sp_id].uptakeNH[0] + *spUptakeNO, *spUptakeP , *spUptakeC);
	}

	bm->calcMLinearMort[sp_id][current_id] += (mortality_scalar * (mL_sp * sp_biom + cyst_transfer));
	bm->calcELinearMort[sp_id][current_id] += (mortality_scalar * (mE_sp * sp_biom));
	//bm->calcMQuadMort[sp_id][current_id] += (mQ_sp * sp_biom * sp_biom);

	bm->calcTrackedMort[sp_id][0][0][ongoingM1_id] += (mortality_scalar * (FunctGroupArray[sp_id].mortality[0] * FunctGroupArray[sp_id].speciesParams[Mdt_id]));

	/* For dinoflagellates calculate maximum growth rate possible if nutrients non-limiting */
	if (FunctGroupArray[sp_id].groupType == DINOFLAG){
		if(E_sp > 0)
			FunctGroupArray[sp_id].maxPhagotrophy = sp_biom * (mum / E_sp) * hI_sp * (1.0 - hN_sp);
		else
			FunctGroupArray[sp_id].maxPhagotrophy = 0.0;
	}
	else{
		FunctGroupArray[sp_id].maxPhagotrophy = 0.0;
	}

	/**
	 if(bm->debug && ((bm->debug > debug_stock) && (sp_id == bm->which_check))){
	 fprintf(llogfp,"sp: %s, uptakeNH: %e, uptakeNO: %e, uptakeSi: %e\n",
	 FunctGroupArray[sp_id].groupCode, *sp_uptakeNH,  *sp_uptakeNO,  *sp_uptakeSi);
	 fprintf(llogfp,"uptakeFE: %e, growth: %e, mort: %e, lysis: %e, scale_uptake: %e\n",
	 *sp_uptakeFe, *sp_growth, *sp_mortality, *sp_lysis, scale_uptake);
	 }
	 **/
	if (((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop) && sp_biom > 0.0)){
		fprintf(
			llogfp,
			"Primary_Production outcomes: sp_id = %s, box%d-%d, growth = %.20e, uptakeNH = %.20e, uptakeNO = %.20e, uptakeSi = %.20e, uptakeFe = %.20e, mortality = %.20e, lysis = %.20e, maxPhagotrophy = %.20e, hN_sp = %.20e\n",
			FunctGroupArray[sp_id].groupCode, bm->current_box, bm->current_layer, FunctGroupArray[sp_id].growth[0], FunctGroupArray[sp_id].uptakeNH[0], *spUptakeNO, *spUptakeSi, *spUptakeFe,
			FunctGroupArray[sp_id].mortality[0], FunctGroupArray[sp_id].lysis[0], FunctGroupArray[sp_id].maxPhagotrophy,
			*sphN);

		fprintf(llogfp,"%s sp_grow: %e, sp: %e, mum: %e, hN_sp: %e, hI_sp: %e, eddy_strength: %e, eddy_scale: %e, min: %e, (SPmax = %e, area_hab = %e)\n",
				FunctGroupArray[sp_id].groupCode, sp_grow, sp_biom, mum, hN_sp,
					hI_sp, eddy_strength, bm->eddy_scale, min(1.0,max(0.0,(1.0 - sp_biom / (SPmax * area_hab + small_num)))), SPmax, area_hab);
	}

	return;
}

/**
 *	\brief Encystment of primary producers - based on model by Hense and Beckmann (2010) Ecological Modelling 221:2330�2338
 *
 */
void Encystment(MSEBoxModel *bm, FILE *llogfp, int sp_id, double sp_biom, double DIN, double *sp_grow, double *cyst_transfer)
{
	int encyst_rollover;
	double this_grow = *sp_grow;
	double encyst_rate = FunctGroupArray[sp_id].speciesParams[encyst_rate_id];
	double hatch_rate = FunctGroupArray[sp_id].speciesParams[hatch_rate_id];
	double crit_growth = FunctGroupArray[sp_id].speciesParams[crit_mum_id];
	double crit_nut = FunctGroupArray[sp_id].speciesParams[crit_nut_id];
	double crit_temp = FunctGroupArray[sp_id].speciesParams[crit_temp_id];
	int hatch_TofY = (int)(FunctGroupArray[sp_id].speciesParams[overwinterEndTofY_id]);
	int encyst_TofY = (int)(FunctGroupArray[sp_id].speciesParams[overwinterStartTofY_id]);
	int encyst_period = (int)(FunctGroupArray[sp_id].speciesParams[encyst_period_id]);
	int flagencyst = (int)(FunctGroupArray[sp_id].speciesParams[flagencyst_id]);

	double this_cyst_hatch = 0.0;
	double this_encyst = 0.0;

	/* Deal with wrapping event */
	if((encyst_TofY + encyst_period) > 365) {
		encyst_rollover = (encyst_TofY + encyst_period) - 365;
		encyst_TofY = 0;
		encyst_period = encyst_rollover;
	}

	/* Form cysts */
	switch(flagencyst){
	case no_overwintering: // Do nothing
		break;
	case date_overwintering:
		if((encyst_TofY <= bm->TofY) && (bm->TofY <= (encyst_TofY + encyst_period))) {
			this_encyst = encyst_rate * sp_biom;
			cysts[sp_id][bm->current_box][cystenter_id] += this_encyst;
		}
		break;
	case enviro_overwintering:
		if(this_grow < crit_growth){
			this_encyst = encyst_rate * sp_biom;
			cysts[sp_id][bm->current_box][cystenter_id] += this_encyst;
		}
		break;
	default: // Do nothing
		break;
	}

	/* Deal with wrapping event */
	if((hatch_TofY + encyst_period) > 365) {
		encyst_rollover = (hatch_TofY + encyst_period) - 365;
		hatch_TofY = 0;
		encyst_period = encyst_rollover;
	}

	/* Leave cyst state */
	switch(flagencyst){
	case no_overwintering: // Do nothing
		break;
	case date_overwintering:
		if((hatch_TofY <= bm->TofY) && (bm->TofY <= (hatch_TofY + encyst_period))) {
			this_cyst_hatch = hatch_rate * cysts[sp_id][bm->current_box][cystenter_id];
			cysts[sp_id][bm->current_box][cystexit_id] += this_cyst_hatch;
			cysts[sp_id][bm->current_box][cystenter_id] -= this_cyst_hatch;
		}
		break;
	case enviro_overwintering:
		if((DIN < crit_nut) || (H2Otemp > crit_temp)) {
			this_cyst_hatch = hatch_rate * cysts[sp_id][bm->current_box][cystenter_id];
			cysts[sp_id][bm->current_box][cystexit_id] += this_cyst_hatch;
			cysts[sp_id][bm->current_box][cystenter_id] -= this_cyst_hatch;
		}
		break;
	default: // Do nothing
		break;
	}

	// Sanity checks
	if(cysts[sp_id][bm->current_box][cystenter_id] < 0.0)
		cysts[sp_id][bm->current_box][cystenter_id] = 0.0;
	if(cysts[sp_id][bm->current_box][cystexit_id] < 0.0)
		cysts[sp_id][bm->current_box][cystexit_id] = 0.0;

	if(bm->current_layer == (bm->boxes[bm->current_box].nz-1)){
		// Add hatched cysts to population growth and ten zero out the cyst pool
		*sp_grow += cysts[sp_id][bm->current_box][cystexit_id];
		cysts[sp_id][bm->current_box][cystexit_id] = 0.0;
	}

	*cyst_transfer = this_encyst; // To be applied as mortality back in the calling routines routine

	return;
}

/**
 *	\brief Availability of sediment fauna to epibenthos and pelagos
 *
 */
void Calculate_Sediment_Prey_Avail(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, double **spPREYinfo, double *avail_BB) {
	double depth_scalar = 1.0;
	double biomass, avail, corrected_avail;
	int prey;
	double KDEP_sp = FunctGroupArray[guild].speciesParams[KDEP_id];

	*avail_BB = 0.0;
	if (KDEP_sp < O2depth)
		depth_scalar = (O2depth - KDEP_sp) / (O2depth + small_num);
	else
		depth_scalar = 1.0;

	//	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
	//		fprintf(llogfp, "Prey_Avail parameters: guild = %d, KDEP_sp = %e, sDLscale = %e, sDRscale = %e, sDCscale = %e, depth_scalar = %e\n", guild, KDEP_sp,
	//				boxLayerInfo->sDLscale, boxLayerInfo->sDRscale, boxLayerInfo->sDCscale, depth_scalar);
	//	}

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE) {

			if (FunctGroupArray[prey].groupType == LG_INF ||
					FunctGroupArray[prey].groupType == SM_INF ||
					FunctGroupArray[prey].groupType == MICROPHTYBENTHOS ||
					prey == SedBactIndex ||
					prey == LabDetIndex ||
					prey == RefDetIndex ||
					prey == CarrionIndex) {

				biomass = boxLayerInfo->localSEDTracers[FunctGroupArray[prey].totNTracers[0]];
				avail = 1.0;

				/* Find availability */
				Avail(0, biomass, KDEP_sp, &avail);

				switch (FunctGroupArray[prey].groupType) {
				case SED_BACT:
					*avail_BB = depth_scalar;
					//				if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
					//					fprintf(llogfp, "Prey_Avail avail_BB = %e\n", *avail_BB);
					//				}
					continue;
					break;
				case CARRION:
					spPREYinfo[prey][sed_id] = avail * boxLayerInfo->sDCscale;
					break;
				case LAB_DET:
					spPREYinfo[prey][sed_id] = avail * boxLayerInfo->sDLscale;
					break;
				case REF_DET:
					spPREYinfo[prey][sed_id] = avail * boxLayerInfo->sDRscale;
					break;
				default:
					/* Depth correct */
					corrected_avail = avail * depth_scalar;

					/* Update prey availability */
					spPREYinfo[prey][sed_id] = corrected_avail;

					break;
				}
			}
		}
	}
	return;
}
/**
 *	\brief Availability in the sediment
 *
 */
void Avail(int aerob_case, double sp, double Depth, double *avail_sp) {
	double BotDpth, TopDpth, PercentDpth;

	/* Get the top and bottom depth*/
	BotDpth = current_layer_sed * smLayerThick + smLayerThick;
	TopDpth = current_layer_sed * smLayerThick;
	if (TopDpth < 0.0)
		TopDpth = 0.0;
	PercentDpth = (Depth - TopDpth) / smLayerThick;

	switch (aerob_case) {
	/*** Aerobic case ***/
	case aerobic_sed:
		/* Layer completely above depth down to which DR completely available to that
		 species then all detritus is available. */
		if (BotDpth <= Depth)
			*avail_sp = sp;
		else if (TopDpth < Depth)
			/* Layer spans the depth down to which DR completely available to that species
			 then only a % of the detritus is available. (=% layer above exploitation depth).
			 */
			*avail_sp = sp * PercentDpth;
		else
			/* Layer below the depth down to which DR completely available to that species
			 then no detritus is available. */
			*avail_sp = 0.0;
		break;

		/*** Anaerobic case ***/
	case anaerobic_sed:
		/* Layer completely above depth down to which DR becomes available to that
		 species then no detritus is available. */
		if (BotDpth <= Depth)
			*avail_sp = 0.0;
		else if (TopDpth < Depth)
			/* Layer spans the depth down to which DR becomes available to that species
			 then only a % of the detritus is available. (=% layer below exploitation depth).
			 */
			*avail_sp = sp * (1.0 - PercentDpth);
		else
			/* Layer below the depth down to which DR becomes available to that species
			 then all detritus is available. */
			*avail_sp = sp;
		break;
	default:
		quit("No such aerob_case defined (%d) - value must be between 0 and 1 currently\n", aerob_case);
		break;
	}

	return;

}

/**
 *	\brief Effects of oxygen (limitation)
 *
 */
double Oxygen(int O2_case, double oxy, double lethal, double lim, double mD_sp) {
	double hO = 0, xx, mm, effect, hO1, hO2;

	switch (O2_case) {
	case O2_ambient_id:
		xx = (oxy - lethal) * (oxy - lethal);
		mm = (lim - lethal) * (lim - lethal);
		hO = Util_Mich_Ment(xx, mm);
		/* If statement used to deal with low/absent oxygen as then don't get positive effect
		 of negative oxygen, that would have got just using quadratic Michelis-Mentin. IGEBM
		 used cubic Michelis-Mentin, but this would actually give negative growth effect (hO < 0).
		 */
		if (oxy < 0.0)
			hO = 0.0;
		break;
	case O2_depth_id:
		hO = O2depth / (O2depth + mD_sp + small_num);
		break;
	case O2_IGBEM_id:
		effect = 1.0;
		/* Was a formulation in ERSEM, but never reached a point where less than 1.0 anyway */
		hO = effect / (lethal + effect);
		break;
	case O2_quad_id:
		xx = (oxy - lethal) * (oxy - lethal);
		mm = (lim - lethal) * (lim - lethal);
		hO1 = Util_Mich_Ment(xx, mm);
		/* If statement used to deal with low/absent oxygen as then don't get positive effect
		 of negative oxygen, that would have got just using quadratic Michelis-Mentin. IGEBM
		 used cubic Michelis-Mentin, but this would actually give negative growth effect (hO < 0).
		 */
		if (oxy < 0.0)
			hO1 = 0.0;
		hO2 = O2depth / (O2depth + mD_sp + small_num);
		hO = max(hO1, hO2);
		break;
	default:
		quit("No such O2_case defined (%d) - value must be between 0 and 3 currently\n", O2_case);
		break;
	}

	if(isnan(hO)){
		quit("Oxygen: resulted in a nan value for h0 (%e). O2_case = %d, oxy = %e, lethal = %e, lim = %e, mD_sp = %e\n", hO, O2_case, oxy, lethal, lim, mD_sp);
	}
	return (hO);
}

/**
 *	\brief Invertebrate aging and reproduction in age structured vertebrates
 *
 */
void Invertebrate_Reproduction(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp) {

	double juv_sp, ad_sp, biomass_terminal_class, biomass_newly_mature, age_mature_adjustment, spawned_biomass, spawn_active, exist_active, ad_active,
			juv_active, spawning_biomass, biomass_existing_juv, step1, step2, newjuvbiomass, maturebiomass, KSPAWN_sp, PP_sp, BHalpha_sp, BHbeta_sp,
			sp_log_mult, Ralpha_sp, Rbeta_sp, plankton, CHLa, yoysum, j_sp, a_sp, jack_SSB, jack_B, jack_a;
	int sp, sp_Spawn_Now, sp_Age_Now, spawnchrt, agechrt, recruit_sp, temp_sensitive_sp, sp_active, flagSP,  do_debug;
	int ij = bm->current_box;
	int k = bm->current_layer;
	int cohort, stocking_sp, boxkey_id;
	double *tracerArray;
	double *localWCTracers = getTracerArray(boxLayerInfo, WC);
	double areaScalar, recruitment_scalar;

	/* Local biomass values */
	CHLa = localWCTracers[Chl_a_i];

	/* Plankton in this sense represents the plankton groups that are really
	 squid larvae or feed on by squid larvae */
	plankton = 0;
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE){
			if (FunctGroupArray[sp].groupType == LG_ZOO || FunctGroupArray[sp].groupType == MED_ZOO || FunctGroupArray[sp].groupType == SM_ZOO)
				plankton += localWCTracers[FunctGroupArray[sp].totNTracers[0]];
		}
	}

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE && FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED_BIOMASS){

			/* If the group is an epibenthic group then the epibenthic layer will be grabbed
			 * Else the current layer will be grabbed from the water column or sediment.
			 */
			tracerArray = getTracerArray(boxLayerInfo, FunctGroupArray[sp].habitatType);
			juv_sp = tracerArray[FunctGroupArray[sp].totNTracers[0]];
			ad_sp = tracerArray[FunctGroupArray[sp].totNTracers[1]];

			if(FunctGroupArray[sp].habitatType == WC)
				areaScalar = bm->boxes[ij].dz[k] * bm->boxes[ij].area;
			else if(FunctGroupArray[sp].habitatType == SED)
				areaScalar = bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
			else
				areaScalar = bm->boxes[ij].area;

			if (bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == sp))) {
				do_debug = 1;
			} else
				do_debug = 0;
			
			if((bm->current_box == bm->checkbox) && (bm->dayt > bm->checkstart))
				do_debug = 1;
			//do_debug = 1;

			/* Get parameters */
			flagSP = (int) (FunctGroupArray[sp].speciesParams[flag_id]);
			sp_active = (int) (FunctGroupArray[sp].speciesParams[flagactive_id]);
			recruit_sp = (int) (FunctGroupArray[sp].speciesParams[flagrecruit_id]);
			temp_sensitive_sp = (int) (FunctGroupArray[sp].speciesParams[flagtempsensitive_id]);
			BHalpha_sp = FunctGroupArray[sp].speciesParams[BHalpha_id];
			BHbeta_sp = FunctGroupArray[sp].speciesParams[BHbeta_id];
			Ralpha_sp = FunctGroupArray[sp].speciesParams[Ralpha_id];
			Rbeta_sp = FunctGroupArray[sp].speciesParams[Rbeta_id];
			KSPAWN_sp = FunctGroupArray[sp].speciesParams[KDENR_id];
			PP_sp = FunctGroupArray[sp].speciesParams[PP_id];
			sp_log_mult = FunctGroupArray[sp].speciesParams[log_mult_id];

			/* If species has no temporal preference then spawn and age update in day */
			if (sp_active == 2) {
				if (bm->flagday)
					sp_active = 1;
				else
					sp_active = 0;
			} else {
				sp_active = bm->flagday;
			}

			if (!sp_active || !flagSP) {
				/* Not active now so move onto next group*/
				continue;
			}

			/* Determine if time to spawn or age */
			for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

				/* Initialisation */
				sp_Spawn_Now = 0;
				sp_Age_Now = 0;
				spawnchrt = -1;
				agechrt = -1;
				biomass_terminal_class = 0;
				biomass_newly_mature = 0;
				age_mature_adjustment = 0;
				spawned_biomass = 0;
				spawn_active = 0;
				exist_active = 0;
				ad_active = 0;
				juv_active = 0;
				spawning_biomass = 0;
				biomass_existing_juv = 0;
				maturebiomass = 1;
				newjuvbiomass = 1;

				if (bm->TofY == FunctGroupArray[sp].SpawnNow[cohort]) {
					sp_Spawn_Now = 1;
					spawnchrt = cohort;
				}
				if (bm->TofY == FunctGroupArray[sp].AgeNow[cohort]) {
					sp_Age_Now = 1;
					agechrt = cohort;
				}
				
				if (!sp_Spawn_Now && !sp_Age_Now) {
					/* Not spawning or aging now so don't do anything */
					continue;
				}


				if (do_debug && (bm->which_check == sp)){
					fprintf(llogfp, "Time %e - %s - sp_Spawn_Now = %d (%d), spawnchrt = %d\n", bm->dayt, FunctGroupArray[sp].groupCode, sp_Spawn_Now, FunctGroupArray[sp].SpawnNow[cohort], spawnchrt);
					fprintf(llogfp, "Time %e - %s - sp_Age_Now = %d (%d), agechrt = %d\n", bm->dayt, FunctGroupArray[sp].groupCode, sp_Age_Now, FunctGroupArray[sp].AgeNow[cohort], agechrt);
				}

				/* Find current active proportions */
				if (spawnchrt > -1) {

					/* If this cohort is spawning grab the proportion of adult and juv biomass pools that are a result of this
					 * cohort spawning so we can age them.
					 */
					spawn_active = FunctGroupArray[sp].INVpopratio[spawnchrt][adult_id];
					exist_active = FunctGroupArray[sp].INVpopratio[spawnchrt][juv_id];

					//spawn_active = 1.0;
					//exist_active = 1.0;

					FunctGroupArray[sp].tempINVpopratio[spawnchrt][olda_id] = spawn_active;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][oldj_id] = exist_active;

					/* Initialise YOY sum */
					tot_yoy[sp][0] = 0.0;
				}

				if (agechrt > -1) {

					/* Grab proportion of this cohort in each biomass pool. */
					ad_active = FunctGroupArray[sp].INVpopratio[agechrt][adult_id];
					juv_active = FunctGroupArray[sp].INVpopratio[agechrt][juv_id];

					//ad_active = 1.0;
					//juv_active = 1.0;

					FunctGroupArray[sp].tempINVpopratio[agechrt][olda_id] = ad_active;
					FunctGroupArray[sp].tempINVpopratio[agechrt][oldj_id] = juv_active;

				}

				/* Spawn */
				if (sp_Spawn_Now && spawnchrt > -1) {
					biomass_existing_juv = exist_active * juv_sp;

					/* Adult spawning biomass */
					spawning_biomass = spawn_active * ad_sp;

					/* Spawning */
					switch (recruit_sp) {
					case no_recruit:
						quit("No such flagrecruit defined (i.e. value must be > 0)\n");
						break;
					case const_recruit: /* Fixed set of constants */
						spawned_biomass = KSPAWN_sp;
						break;
					case chl_recruit: /* Proportional to primary productivity */
						spawned_biomass = PP_sp * CHLa / ref_chl;
						break;
					case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship */
					case BevHolt_num_recruit: /* Beverton-Holt stock-recruit relationship */
					case SSB_BevHolt_recruit:
						spawned_biomass = (BHalpha_sp * spawning_biomass) / (BHbeta_sp + spawning_biomass);
						break;
					case rand_recruit: /* Random - follows lognormal */
						spawned_biomass = sp_log_mult * Util_Logx_Result(-lognorm_mu, lognorm_sigma);
						break;
					case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
						spawned_biomass = PP_sp * plankton / ref_chl;
						break;
					case BevHolt_rand_recruit: /* Spawn is based on Beverton Holt with lognormal variation and
					 dependence on plankton levels  - so uses spawn calculated above */
						step1 = Util_Logx_Result(-lognorm_mu, lognorm_sigma);
						step2 = ((BHalpha_sp * spawning_biomass) / (BHbeta_sp + spawning_biomass));
						spawned_biomass = step1 * step2 * (plankton / ref_chl);
						break;
					case recover_recruit:
					case force_recover_recruit:
						quit("No such flagrecruit defined for invertebrates (i.e. value must be > 0 and a value other than %d or %d)\n", recover_recruit,
								force_recover_recruit);
						break;
					case Ricker_recruit: /* Ricker */
						spawned_biomass = spawning_biomass * exp(Ralpha_sp * (1.0 - spawning_biomass / Rbeta_sp));
						break;
					case jackknife_recruit: /* Jackknife spawning function - sum up spawning stock biomass */
						jack_SSB = spawning_biomass;
						jack_B = FunctGroupArray[sp].speciesParams[jack_b_id];
						jack_a = FunctGroupArray[sp].speciesParams[jack_a_id];

						if (jack_SSB <  jack_B)
							spawned_biomass = jack_a * jack_SSB;
						else
							spawned_biomass = jack_a * jack_B;
						break;
					case baltic_ricker: /* Baltic version of the ricker */
						spawned_biomass = Ralpha_sp * spawning_biomass * exp( -1.0 * Rbeta_sp * spawning_biomass);
						break;
					default:
						quit("Group %s - No such flagrecruit defined for invertebrates %d - value must be between %d and %d or %d\n",
								FunctGroupArray[sp].groupCode, recruit_sp, const_recruit, BevHolt_rand_recruit,
								Ricker_recruit);
						break;
					}

			        stocking_sp = (int) (FunctGroupArray[sp].speciesParams[flagstocking_id]);
			        if (stocking_sp) {
			            /* Read in timeseries of number of recruits added due to stocking - assume all genotypes get the same number of recruits */
			            boxkey_id = bm->BoxKeyMap[bm->current_box][rects_key_id];
			            spawned_biomass += Get_Imposed_MultRecruits(bm, sp, do_debug, boxkey_id, llogfp);
			        }

					if (temp_sensitive_sp)
						spawned_biomass *= FunctGroupArray[sp].Tcorr;

					/* Recruitment scaling due to external files - added for Cam for the GOC model */
					recruitment_scalar = Ecology_Get_Recruitment_Scalar(bm, sp);
					if (bm->debug == debug_external_scaling && (bm->which_check == sp)) {
						fprintf(bm->logFile, "Time: %e, External recruitment scaling of group %s in box %d:%d. Scaling - %e. Spawning numbers before scaling = %e, after = %e\n",
								bm->dayt, FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, recruitment_scalar, spawned_biomass, spawned_biomass * recruitment_scalar );
					}
					spawned_biomass *= recruitment_scalar;

					/* Update yoy sum */
					tot_yoy[sp][0] += spawned_biomass;

					/* In final cell output results */
					if ((bm->current_box == bm->last_box) && (bm->current_layer == 0)) {
						yoysum = tot_yoy[sp][0];

						fprintf(llogfp, "At %e species %s has %e YOY (avgbiom = %e)\n", bm->dayt, FunctGroupArray[sp].groupCode, yoysum, yoysum / bm->nbox);
					}

					if (do_debug && (bm->which_check == sp)) {
						fprintf(llogfp, "Time: %e, %s box%d-%d spawned_biomass: %e recruitcase: %d\n", bm->dayt, FunctGroupArray[sp].groupCode, bm->current_box,
								bm->current_layer, spawned_biomass, recruit_sp);
					}
				}

				/* Age - does assume age of maturity is about 12 months
				 and total life span is about 24 months */
				if (sp_Age_Now && agechrt > -1) {
					/* Remove the cohort dying off */
					biomass_terminal_class = ad_active * ad_sp;

					/* Add the cohort that is maturing. */
					biomass_newly_mature = juv_active * juv_sp;

					/* Begin update cohort biomass ratios */
					age_mature_adjustment = biomass_newly_mature - biomass_terminal_class;

					/**/
					 if(do_debug && (bm->which_check == sp)){
						 fprintf(llogfp,"Time: %e, box%d-%d biomterm: %e (adactive: %e adsp: %e), biomnewmat: %e (jactive: %e jsp: %e), agematadj: %e\n",
							 bm->dayt, bm->current_box, bm->current_layer, biomass_terminal_class, ad_active, ad_sp,
							 biomass_newly_mature, juv_active, juv_sp, age_mature_adjustment);
					 }
					 /**/
				}

				/* Total biomasses - was used to find new INVpopratio, that is now found below.
				 These values still calculated here in case of future need */
				maturebiomass = ad_sp + age_mature_adjustment + small_num;
				newjuvbiomass = juv_sp + spawned_biomass - biomass_newly_mature;

				/* Get absolute biomasses for updating cohort biomass ratios
				 (ignoring delays due to larval periods). Actually update
				 of INVpopratio is done after all cells are complete and before next
				 time step by calling Ecology_Update_Invert_Cohorts() from the main routine.
				 Also note that only include in the update if nonzero contributions.
				 */

				/* First age and spawn simultaneously */
				if (spawnchrt > -1 && agechrt == spawnchrt) {

					if ((spawned_biomass > 0) || (newjuvbiomass > 0) || (biomass_newly_mature > 0) || (maturebiomass > 0)) {

						FunctGroupArray[sp].tempINVpopratio[spawnchrt][spawnbiom_id] += spawned_biomass * areaScalar;
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][newadult_id] += biomass_newly_mature * areaScalar;
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][updateage_id] = 1;
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][updatespawn_id] = 1;

					}

				} else if (spawnchrt > -1) {
					/* Spawning only */
					if (((spawned_biomass + biomass_existing_juv) > 0) || (newjuvbiomass > 0) || (biomass_newly_mature > 0)) {
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][spawnbiom_id] += (spawned_biomass + biomass_existing_juv) * areaScalar;

						FunctGroupArray[sp].tempINVpopratio[spawnchrt][newadult_id] += biomass_newly_mature * areaScalar;
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][updatespawn_id] = 1;
					}

				} else if (agechrt > -1) {
					/* Aging only */
					if ((biomass_newly_mature > 0) || (maturebiomass > 0)) {
						FunctGroupArray[sp].tempINVpopratio[agechrt][newadult_id] += biomass_newly_mature * areaScalar;
						FunctGroupArray[sp].tempINVpopratio[agechrt][updateage_id] = 1;
					}
				}

				/**/
				//if (bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == sp))) {
				if(do_debug && (bm->which_check == sp)){
					fprintf(llogfp, "Time: %e %s box%d-%d jSPstart: %e, aSPstart: %e, jSPend: %e, aSPend: %e\n", bm->dayt, FunctGroupArray[sp].groupCode,
							bm->current_box, bm->current_layer, juv_sp, ad_sp, juv_sp + spawned_biomass - biomass_newly_mature, ad_sp + age_mature_adjustment);
				}
				/**/

				/* Update Pools  */
				/* Juv gets newly spawning biomass less biomass that is aging */
				tracerArray[FunctGroupArray[sp].totNTracers[0]] += spawned_biomass - biomass_newly_mature;
				/* Adult pool gets newly aging biomass less biomass that is dying due to old age */
				tracerArray[FunctGroupArray[sp].totNTracers[1]] += age_mature_adjustment;

				j_sp = tracerArray[FunctGroupArray[sp].totNTracers[0]];
				a_sp = tracerArray[FunctGroupArray[sp].totNTracers[1]];

				/* Get total biomasses - in absolute terms not mg N m-3 */
				if (spawnchrt > -1 || agechrt > -1) {
					if (spawnchrt > -1) {
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][adbiom_id] += a_sp * areaScalar;
						FunctGroupArray[sp].tempINVpopratio[spawnchrt][juvbiom_id] += j_sp * areaScalar;

						/*
						 if(do_debug){

							fprintf(llogfp,"Time: %e %s box%d-%d added j_sp: %e, totjsp: %e, a_sp: %e, totasp: %e\n",
							bm->dayt, FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[spawnchrt][juvbiom_id], a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[spawnchrt][adbiom_id]);
						 }
						 */
					} else if (agechrt > -1) {
						FunctGroupArray[sp].tempINVpopratio[agechrt][adbiom_id] += a_sp * areaScalar;
						FunctGroupArray[sp].tempINVpopratio[agechrt][juvbiom_id] += j_sp * areaScalar;

						/*
						 if(do_debug){

							 fprintf(llogfp,"Time: %e %s box%d-%d added j_sp: %e, totjsp: %e, a_sp: %e, totasp: %e\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer,
								 j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[agechrt][juvbiom_id],
								 a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[agechrt][adbiom_id]);
						 }
						 */
					}
				}
			}
		}
	}
	return;
}

/**
 *	Routine to handle aging and spawning update for invertebrates -
 *	needs to be a global action so don't get erroneous weighting if migrating
 *
 */
void Ecology_Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp) {
	int spawnupdate, ageupdate, cohort, sp, chrt, done_something, ij, k, n, pid;
	double j_sp, a_sp, new_jratio, old_jratio, new_aratio, old_aratio, ratio_scalar,
		jtotsum, atotsum, biomass, chrt_biomass;
	int pred;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			if (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED_BIOMASS) {
				done_something = 0;

				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

					spawnupdate = (int) (FunctGroupArray[sp].tempINVpopratio[cohort][updatespawn_id]);
					ageupdate = (int) (FunctGroupArray[sp].tempINVpopratio[cohort][updateage_id]);
					a_sp = FunctGroupArray[sp].tempINVpopratio[cohort][adbiom_id];
					j_sp = FunctGroupArray[sp].tempINVpopratio[cohort][juvbiom_id];

					if (!ageupdate && !spawnupdate) {
						/* Nothing to do so reset and continue */
						FunctGroupArray[sp].tempINVpopratio[cohort][updatespawn_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][updateage_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][oldj_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][olda_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][adbiom_id] = 0;
						FunctGroupArray[sp].tempINVpopratio[cohort][juvbiom_id] = 0;
						continue;
					}

					/*
					 if(do_debug && spawnupdate){

					 for(chrt=0; chrt< FunctGroupArray[sp].numCohorts; chrt++){
						 fprintf(llogfp,"Time: %e, %s doing %d with chrt: %d, startjpopratio: %e (jsp: %e), apopratio: %e (asp: %e)\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, cohort, chrt, FunctGroupArray[sp].INVpopratio[chrt][juv_id],
								 j_sp, FunctGroupArray[sp].INVpopratio[chrt][adult_id], a_sp);
					 //}
					 }
					 */

					/* Update cohort biomass ratios - ignoring delays due to larval periods */

					/* First if age and spawn simultaneously - juvenile and adult stages need updating */
					if (spawnupdate && ageupdate) {

						FunctGroupArray[sp].INVpopratio[cohort][juv_id] = FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] / (j_sp + small_num);
						FunctGroupArray[sp].INVpopratio[cohort][adult_id] = FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] / (a_sp + small_num);
						done_something++;


					} else if (spawnupdate) {
						/* Spawning only - juvenile only needs updating (adult ratio remains unchanged
						 as added spawn to youngest class but aging flag shows not also aging here
						 so unchanged) */

						/* Calculate the proportion of the biomass that is spawning */
						FunctGroupArray[sp].INVpopratio[cohort][juv_id] = FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] / (j_sp + small_num);
						done_something++;

					} else if (ageupdate) {
						/* Aging only - juvenile and adult stages need updating (as no spawning flag then
						 no new spawn yet so juvenile class is emptied) */

						FunctGroupArray[sp].INVpopratio[cohort][adult_id] = FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] / (a_sp + small_num);
						FunctGroupArray[sp].INVpopratio[cohort][juv_id] = 0.0;

						done_something++;

					}


					/* Original check was for an abort if > 1.0 but numerical rounding could end
					 up with tiny slop over (like 1 + 1e-26) which would then fail the test so put
					 in minpool sized buffer */
					if ((FunctGroupArray[sp].INVpopratio[cohort][juv_id] > 1.0 + bm->min_pool) || (FunctGroupArray[sp].INVpopratio[cohort][adult_id] > 1.0
							+ bm->min_pool)){
						quit("Error in invert aging (jratio: %e, aratio: %e)\n", FunctGroupArray[sp].INVpopratio[cohort][juv_id],
								FunctGroupArray[sp].INVpopratio[cohort][adult_id]);

						/*
						FunctGroupArray[sp].INVpopratio[0][0] = 1.0;
						FunctGroupArray[sp].INVpopratio[1][0] = 0.0;
						FunctGroupArray[sp].INVpopratio[0][1] = 0.0;
						FunctGroupArray[sp].INVpopratio[1][1] = 1.0;
						*/

					}

					/* Update (rescale) other age classes so still sum to one.
					 First get relative size of new to old ratio covered by
					 the other age classes (i.e. with above modifications
					 to age class of question what rescaling of other age
					 classes is necessaary to keep sum equal to one)
					 */
					new_jratio = FunctGroupArray[sp].INVpopratio[cohort][juv_id];
					old_jratio = FunctGroupArray[sp].tempINVpopratio[cohort][oldj_id];

					if (new_jratio != old_jratio) {
						ratio_scalar = (1.0 - new_jratio) / ((1.0 - old_jratio) + small_num);

						for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
							if (chrt != cohort)
								FunctGroupArray[sp].INVpopratio[chrt][juv_id] *= ratio_scalar;
						}
					}

					new_aratio = FunctGroupArray[sp].INVpopratio[cohort][adult_id];
					old_aratio = FunctGroupArray[sp].tempINVpopratio[cohort][olda_id];

					if (new_aratio != old_aratio) {
						ratio_scalar = (1.0 - new_aratio) / ((1.0 - old_aratio) + small_num);
						for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
							if (chrt != cohort)
								FunctGroupArray[sp].INVpopratio[chrt][adult_id] *= ratio_scalar;
						}
					}

					/* Reset the temporary storage array */
					FunctGroupArray[sp].tempINVpopratio[cohort][updatespawn_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][updateage_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][oldj_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][olda_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][adbiom_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][juvbiom_id] = 0;

				}

				/* Do a final rescaling to make sure proportions in each cohort sum to one */
				if (done_something) {
					jtotsum = 0;
					atotsum = 0;
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						jtotsum += FunctGroupArray[sp].INVpopratio[cohort][juv_id];
						atotsum += FunctGroupArray[sp].INVpopratio[cohort][adult_id];

					}

					if (jtotsum != 1.0) {
						for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
							FunctGroupArray[sp].INVpopratio[cohort][juv_id] /= (jtotsum + small_num);
						}
					}

					if (atotsum != 1.0) {
						for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
							FunctGroupArray[sp].INVpopratio[cohort][adult_id] /= (atotsum + small_num);
						}
					}
					/*
					 if(do_debug){
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						 fprintf(llogfp,"Time: %e, %s end chrt: %d, jpopratio: %e, apopratio: %e\n",
						 bm->dayt, FunctGroupArray[sp].groupCode, cohort,
						 FunctGroupArray[sp].INVpopratio[cohort][juv_id], FunctGroupArray[sp].INVpopratio[cohort][adult_id]);
					}
					}
					 */
				}
			}
		}
	}

	/* Updating starting biomass for age structured invertebrate pools here */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			if (FunctGroupArray[sp].isVertebrate == FALSE){//&& (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED_BIOMASS)) {
				bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
				bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
				bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
				bm->calcNstartPerPred[sp][hist_id] = bm->calcNstartPerPred[sp][expect_id];
				bm->calcMnum[sp][expect_id] = 0;
				bm->calcFnum[sp][expect_id] = 0;
				FunctGroupArray[sp].speciesParams[calcupdate_date_id] = bm->dayt;

				for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
					bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
					bm->calcMnumPerPred[sp][pred][expect_id] = 0;
				}

				/* Calculate total biomass */
				biomass = 0;
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					pid = FunctGroupArray[sp].totNTracers[n];
	                bm->calcTrackedMort[sp][n][0][finalM1_id] = bm->calcTrackedMort[sp][n][0][ongoingM1_id] / (bm->calcTrackedMort[sp][n][0][start_id] + small_num);
	                bm->calcTrackedMort[sp][n][0][finalM2_id] = bm->calcTrackedMort[sp][n][0][ongoingM2_id] / (bm->calcTrackedMort[sp][n][0][start_id] + small_num);
	                bm->calcTrackedMort[sp][n][0][finalF_id] = bm->calcTrackedMort[sp][n][0][ongoingF_id] / (bm->calcTrackedMort[sp][n][0][start_id] + small_num);

	                for(pred=0; pred < bm->K_num_tot_sp; pred++){
	                	bm->calcTrackedPredMort[sp][n][0][pred][final_id] = bm->calcTrackedPredMort[sp][n][0][pred][ongoing_id] / (bm->calcTrackedMort[sp][n][0][start_id] + small_num);
	                	bm->calcTrackedPredMort[sp][n][0][pred][ongoing_id] = 0.0;
	                }

	                bm->calcTrackedMort[sp][n][0][ongoingM1_id] = 0.0;
					bm->calcTrackedMort[sp][n][0][ongoingM2_id] = 0.0;
					bm->calcTrackedMort[sp][n][0][ongoingF_id] = 0.0;
	                bm->calcTrackedMort[sp][n][0][start_id] = 0.0;
	                chrt_biomass = 0.0;
					for (ij = 0; ij < bm->nbox; ij++) {
						// Loop through each pelagic layer
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];
			               chrt_biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];
						}
						// Loop through each sediment layer
						for (k = 0; k < bm->boxes[ij].sm.nz; k++) {
							biomass += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];
							chrt_biomass += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];
						}
						// Loop over epibenthic layer
						if (FunctGroupArray[sp].habitatType == EPIFAUNA) {
							biomass += bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
	 	                	chrt_biomass += bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
						}

						if(bm->ice_on == TRUE){
							if (FunctGroupArray[sp].habitatCoeffs[ICE_BASED]){
								for (k = 0; k < bm->boxes[ij].ice.nz; k++) {
									biomass += bm->boxes[ij].ice.tr[k][pid] * bm->boxes[ij].ice.dz[k] * bm->boxes[ij].area;
									chrt_biomass += bm->boxes[ij].ice.tr[k][pid] * bm->boxes[ij].ice.dz[k] * bm->boxes[ij].area;
								}

							}

						}
					}
		            bm->calcTrackedMort[sp][n][0][start_id] += chrt_biomass;
				}
				bm->calcNstart[sp][expect_id] = biomass;
				bm->calcNstartPerPred[sp][expect_id] = biomass;
			}
		}
	}

	return;
}

/**
 *	\brief Check for spawning groups - so can set spawn_now_id, which has feeding
 *	and fishing implications due to changed behaviour during spawning period
 *	and spawning season closures
 *
 *	Currently really only done for Cephalopods (CEP), Prawns (PWN) and Vertebrates
 *
 */
void Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp) {
	int sp_spawn_period, sp_spawn_now, wrap_spawn, sp_spawn_start, sp_spawn_end, sp, cohort;

	sp_spawn_now = FALSE;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if((int)FunctGroupArray[sp].speciesParams[flag_id]){

			sp_spawn_period = (int) (FunctGroupArray[sp].speciesParams[spawn_period_id]);
			sp_spawn_now = 0;

			switch (FunctGroupArray[sp].groupAgeType) {
			case AGE_STRUCTURED:
				/* Vertebrates */

				wrap_spawn = 0;
				sp_spawn_start = Spawn_Now[sp];
				sp_spawn_end = sp_spawn_start + sp_spawn_period;


				if (sp_spawn_end > 364) {
					sp_spawn_end -= 364;
					wrap_spawn = 1;
				}

				if (!wrap_spawn && ((bm->TofY >= sp_spawn_start) && (bm->TofY <= sp_spawn_end))) {
					sp_spawn_now = 1;
				}

				if (wrap_spawn && ((bm->TofY >= sp_spawn_start) || (bm->TofY <= sp_spawn_end))) {
					sp_spawn_now = 1;
				}

				break;
			case AGE_STRUCTURED_BIOMASS:
				/* Check both cohorts */
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
					wrap_spawn = 0;
					sp_spawn_start = FunctGroupArray[sp].SpawnNow[cohort];

					if(sp_spawn_start == -1)
						continue;
					sp_spawn_end = sp_spawn_start + sp_spawn_period;

					if (sp_spawn_end > 364) {
						sp_spawn_end -= 364;
						wrap_spawn = 1;
					}

					if (!wrap_spawn && ((bm->TofY > sp_spawn_start) && (bm->TofY <= sp_spawn_end))) {
						sp_spawn_now = 1;
					}

					if (wrap_spawn && ((bm->TofY > sp_spawn_start) || (bm->TofY <= sp_spawn_end))) {
						sp_spawn_now = 1;
					}
					if(FunctGroupArray[sp].SpawnNow[cohort] < 0)
						sp_spawn_now = 0;
				}

				break;
			case BIOMASS:
				/* Do nothing */
				break;
			}
			FunctGroupArray[sp].speciesParams[spawn_now_id] = sp_spawn_now;
		}
	}
	return;
}

/**
 *	\brief Biophysical activity in the sediment
 *
 */
void Irrig_and_Turb(MSEBoxModel *bm, double *Irrig, double *Turb) {
	double Turb_enhance, Irr_enhance;

	/* Must multiply by number in the day as only working it out once now not every iteration */
	Turb_enhance = 1.0 + K_MAX_TUR * Util_Mich_Ment(Turbatn_contribs * bm->dt, K_TUR);
	*Turb = (*Turb + Turb_enhance) / 2.0;

	Irr_enhance = K_MIN_IRR + K_MAX_IRR * Util_Mich_Ment(Irrig_contribs * bm->dt, K_IRR);
	*Irrig = (*Irrig + Irr_enhance) / 2.0;

	return;
}
/**
 *
 * \brief Function used to update the catch and discard arrays.
 *
 * The divideValue and multValue values are used in the epibenthic layer.
 *
 * This is used for both invertebrates and vertebrates. For inverts the biomass is passed in SN, RN is set to 0 and NUMS will be 1.0.
 *
 *
 *
 */
void Calculate_Catch(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double SN, double RN, double NUMS,
		double propSediment, double propWater) {
	double biomassToDL, numDead;
	int nf, diff, relk, stock_type, stock_id = 0;

	FunctGroupArray[guild].dead[cohort] = 0.0;

	/* Calculate the biomass that is lost due to fishing - either though catch (stored in the bm->FishingResults array), and the amount that is discarded dead
	 * that will be added to the DL biomass pool
	 */
	if(Harvest_Do_Fishing_And_ByCatch(bm, llogfp, guild, cohort, SN, RN, NUMS, bm->FishingResults, &numDead, &biomassToDL)){

		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			FunctGroupArray[guild].dead[cohort] = numDead; // This used to be in the loop, but to no erroneous effect as it is an = not a +=
			boxLayerInfo->DetritusProd[WC][DCdet_id] += biomassToDL; // This differs to the original code, which added it with each fishery but that was a bug
		}

        diff = bm->wcnz - bm->boxes[bm->current_box].nz;
        relk = bm->current_layer + diff;
		stock_type = (int)(FunctGroupArray[guild].speciesParams[stockstruct_type_id]);
		switch(stock_type){
		case horiz_only:
			stock_id = bm->stock_struct[bm->current_box][guild] - 1;
			break;
		case vert_only:
			stock_id = bm->v_stock_struct[relk][guild] - 1;
			break;
		case mixed_stock:
			stock_id = (bm->stock_struct[bm->current_box][guild] - 1) +
				(bm->v_stock_struct[relk][guild] - 1) * ((int)(FunctGroupArray[guild].speciesParams[hstockstruct_id]));
			break;
		default:
			quit("No such stock structure case (%d) defined. Recode\n", stock_type);
			break;
		}
		bm->calcTrackedMort[guild][cohort][stock_id][ongoingF_id] += (numDead * bm->dt);

		for (nf = 0; nf < bm->K_num_fisheries; nf++) {
			if (!FisheryArray[nf].isRec) {
				bm->Catch[bm->current_box][guild][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id];

				if (FunctGroupArray[guild].isVertebrate == TRUE) {
					bm->FCcaughttemp[guild][nf][cohort] += bm->FishingResults[nf][CatchAtAge_result_id];
					FunctGroupArray[guild].SizeCaught[cohort][nf][bm->current_box] += bm->FishingResults[nf][CatchAtAge_result_id];
					FunctGroupArray[guild].SizeDiscard[cohort][nf][bm->current_box] += bm->FishingResults[nf][DiscardsAtAge_result_id];
				}
			} else {
				bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id];
			}

			if (FunctGroupArray[guild].isVertebrate == TRUE) {
				bm->FCdiscard[guild][cohort] += bm->FishingResults[nf][DiscardsAtAge_result_id];

			} else {
				FunctGroupArray[guild].dead[cohort] += (bm->FishingResults[nf][Catch_result_id] * propWater / (bm->cell_vol * bm->dt));
				FunctGroupArray[guild].dead[cohort] += (bm->FishingResults[nf][Discards_result_id] * propWater / (bm->cell_vol * bm->dt));
			}

			/**/
			if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
				if(bm->FishingResults[nf][Catch_result_id] > 0){
					fprintf(llogfp, "Group %s:%d - bm->FishingResults[%s][Catch_result_id] = %.20e\n", FunctGroupArray[guild].groupCode, cohort, FisheryArray[nf].fisheryCode,
							bm->FishingResults[nf][Catch_result_id]);
					fprintf(llogfp, "bm->FishingResults[%s][Discards_result_id] = %e\n", FisheryArray[nf].fisheryCode, bm->FishingResults[nf][Discards_result_id]);
				}
			}
			/**/
		}
	}
	if (FunctGroupArray[guild].isVertebrate == FALSE) {
		boxLayerInfo->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += biomassToDL / propSediment;

		if (FunctGroupArray[guild].groupAgeType == BIOMASS)
			FunctGroupArray[guild].deadGlobal[cohort] = FunctGroupArray[guild].dead[cohort];
	}

}

/**
 * \brief Get the area habitat of the given species/cohort.
 *
 *
 */
double Get_Species_Area_Hab(MSEBoxModel *bm, int guild, int cohort) {
	double sp_likeREEF, sp_likeFLAT, sp_likeSOFT;
	double area_hab;

	sp_likeREEF = bm->HABITATlike[guild][cohort][bm->REEFcover_id];
	sp_likeFLAT = bm->HABITATlike[guild][cohort][bm->FLATcover_id];
	sp_likeSOFT = bm->HABITATlike[guild][cohort][bm->SOFTcover_id];

	area_hab = (sp_likeREEF * area_reef * BED_scale[reef_id]) + (sp_likeFLAT * area_flat * BED_scale[flat_id]) + (sp_likeSOFT * area_soft * BED_scale[soft_id]);

    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
    	fprintf(bm->logFile, "Group %s cohort %d area_hab = %e\n", FunctGroupArray[guild].groupCode, cohort, area_hab);
    	fprintf(bm->logFile, "sp_likeREEF - %e, sp_likeFLAT = %e, sp_likeSOFT= %e\n",sp_likeREEF, sp_likeFLAT, sp_likeSOFT);
    }
    if(area_hab > 1.0)   // Check needed as sp_likeREEF now no longer binary
    	area_hab = 1.0;

	return area_hab;
}
/**
 *	\brief Pelagic Bacteria partitioning
 */
void Calculate_PelagicBact_Scale(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo) {
	double PB, DR, DL;
	int flag_sp = (int) (FunctGroupArray[pelagicBactIndex].speciesParams[flag_id]);


	if (flag_sp) {

		DL = boxLayerInfo->localWCTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DR = boxLayerInfo->localWCTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
		PB = boxLayerInfo->localWCTracers[FunctGroupArray[pelagicBactIndex].totNTracers[0]];

		boxLayerInfo->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small_num);
		boxLayerInfo->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small_num);
	} else {
		boxLayerInfo->PB_DL = 0.0;
		boxLayerInfo->PB_DR = 0.0;
	}
}
/**
 *	\brief Sediment Bacteria partitioning
 */
void Calculate_SedBact_Scale(MSEBoxModel *bm, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo) {
	double BB, O2, DLsed, DRsed, hO_BB;
	int flag_sp = (int) (FunctGroupArray[SedBactIndex].speciesParams[flag_id]);

	if (habitatType == SED) {
		O2 = boxLayerInfo->localSEDTracers[Oxygen_i];
		DLsed = 1.0;
		DRsed = 1.0;
	} else {
		O2 = boxLayerInfo->localWCTracers[Oxygen_i];
		DLsed = boxLayerInfo->localSEDTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DRsed = boxLayerInfo->localSEDTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
	}
	if (flag_sp) {
		BB = boxLayerInfo->localSEDTracers[FunctGroupArray[SedBactIndex].totNTracers[0]];

		hO_BB = Oxygen(1, O2, 0.0, 0.0, FunctGroupArray[SedBactIndex].speciesParams[mD_id]);
		boxLayerInfo->BB_DL = BB * Bact_stim * XBB_DL * hO_BB / (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small_num);
		boxLayerInfo->BB_DR = BB * Bact_stim * XBB_DR * hO_BB / (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small_num);
	} else {
		boxLayerInfo->BB_DL = 0.0;
		boxLayerInfo->BB_DR = 0.0;
	}
}
