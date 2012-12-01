/**************************************************************************//**
\file
\brief C file for process subroutines for south east ecological model
ingroup atecology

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
                Changing the code within and called by BioProcess to use the temporary data
                stores in the EcologyModule instead of Pool and NetFLUX.

				13/08/2008 Bec Gorton

				Changed the invertebrate code to store calculated values in the
				invertProps structure instead of returning values.
                Changed Eat, PrimaryProduction and InvertActivites functions
                to store returned values in the invertProps structure.


				02-02-2009 Beth Fulton
				Changed the variable called small to small_num.

				03-02-2009 Bec Gorton
				Added additional debug statements to Eat and PrimaryProduction to
				allow easy testing of the species parameters input code.
				06-04-2009 Beth Fulton

				Changed irr_adapt_on case so actually get values < 1 as output
				(appears bug inherited from original ERSEM code on this one)

				06-04-2009 Bec Gorton
				Changed the eat function to correct for the CEP and PWN (non epibenthic prey) groups.
				This was a bug that i discussed with Beth.

				17-04-2009 Bec Gorton
				Changed the order of the plankton calculation.

				16-08-2009 Bec Gorton
				Changed the spawned_biomass calculation to use the species specific values
				calculated in ParameterQ10.

				28-04-2010 Bec Gorton
				Changed the group process functions to use the new Ecology_Get_Species_LMort function
				to get the linear mortality of a group - this function will calculate apply any scaling that should occur.

				10-05-2010 Bec Gorton
				Got rid of the Ecology_Get_Species_LMort function. These calculation are now done in ParameterQ10.

				14-05-2012 Beth Fulton
				Added stuff for Savina seagrass model - including totagepop so can get age structured overall output

				6-06-2012 Beth Fulton
				Added avgTcorr traceker (to allow for calibration of climate runs)

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include "attime.h"
#include "atlog.h"
#include "atecology.h"
#include "atecologyModule.h"
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/* Invertebrate and general routines ***********************************************/

/**************************************************************************//**
 *	\brief Nutrient Limitationxxxx
 *
 *****************************************************************************/
double Nutrient_Lim(MSEBoxModel *bm, int nut_case, int micro_case, double amt_din, double amt_si, double amt_fe,
					double KN_sp, double KS_sp, double KF_sp)
{
	double hN = 0, xx = 0;
	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(bm->logFile, "nut_case = %d, micro_case = %d, amt_din = %.20e, amt_si = %.20e, amt_fe = %.20e, KN_sp = %.20e, KS_sp = %.20e, KF_sp = %.20e\n",
				nut_case, micro_case, amt_din, amt_si, amt_fe, KN_sp, KS_sp, KF_sp);
	}

	if(!micro_case){
		/* Si and N limitation only */
		switch(nut_case)
		{
		case leibig_id:
			hN = min(amt_din/(KN_sp + amt_din), amt_si/(KS_sp + amt_si));
			break;
		case mult_nut_id:
			xx = (amt_din/(KN_sp + amt_din))*(amt_si/(KS_sp + amt_si));
			hN = pow(xx,0.5);
			break;
		case WQI_id:
			hN = 2.0 / ((KN_sp + amt_din)/amt_din + (KS_sp + amt_si)/amt_si);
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
		switch(nut_case)
		{
		case leibig_id:
			xx = min(amt_din/(KN_sp + amt_din), amt_si/(KS_sp + amt_si));
			hN = min(amt_fe/(KF_sp + amt_fe), xx);
			break;
		case mult_nut_id:
			xx = (amt_din/(KN_sp + amt_din))*(amt_si/(KS_sp + amt_si))*(amt_fe/(KF_sp + amt_fe));
			hN = pow(xx,0.5);
			break;
		case WQI_id:
			hN = 3.0 / ((KN_sp + amt_din)/amt_din + (KS_sp + amt_si)/amt_si  + (KF_sp + amt_fe)/amt_fe);
			break;
		case monod_nut_id: /* Uses nut_case setting to determine which nutrient limtation to use
				   when relying on N and micro-nutrient */
			switch(gen_nut_case)
			{
			case leibig_id:
				hN = min(amt_din/(KN_sp + amt_din), amt_fe/(KF_sp + amt_fe));
				break;
			case mult_nut_id:
				xx = (amt_din/(KN_sp + amt_din))*(amt_fe/(KF_sp + amt_fe));
				hN = pow(xx,0.5);
				break;
			case WQI_id:
				hN = 2.0 / ((KN_sp + amt_din)/amt_din + (KF_sp + amt_fe)/amt_fe);
				break;
			default:
				quit("No such gen_nut_case defined (%d) - value must be between 0 and 2 currently\n", nut_case);
				break;
			}
			break;
		default:
			quit("No such nut_case defined (%d) - value must be between 0 and 3 currently\n", nut_case);
			break;
		}
	}
	return(hN);
}

/**************************************************************************//**
 *	\brief Light Limitation
 *
 *****************************************************************************/
double Light_Lim(int light_case, double amt_irr, double KI_sp, double opt_irr, double prop_daylight)
{
	double hI = 0;

	switch(light_case)
	{
	case irr_adapt_off:
		hI = min(amt_irr/KI_sp, 1.0);
		break;
	case irr_adapt_on:
		hI = min(amt_irr/(KI_sp+opt_irr), 1.0);
		break;
	default:
		quit("No such light_case defined (%d) - value must be between 0 and 1 currently\n", light_case);
		break;
	}

	/* Assume worrying about hours of daylight in the timestep,
		if not prop_light_time setp = 1 when figuring out TimeODay()
	*/
	hI *= prop_daylight;

	return(hI);
}

/**************************************************************************//**
 * \brief Consumption
 *
 *****************************************************************************/
void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int guild, int cohort, double sp,
		 double C_sp, double mum_sp, double KL_sp, double KU_sp,
		 double vl_sp, double ht_sp, double E1_sp, double E2_sp, double EDL_sp,
		 double EDR_sp, double KDEP_sp, int sp_feed_while_spawn, int sp_spawn_now,
		 double chrt_mat, double *spPREYinfo, double *spGRAZEinfo )
{
	int i = 0, nid = 0, pid = 0, sppred_id = 0, do_it = 0, pHsensitive_sp = 0, nut_val_sensitive_sp = 0;
	double living_prey = 0, tot_prey = 0, living_prey_sq = 0, tot_prey_sq = 0, labdet = 0, refdet = 0, pHscalar = 0,
		CLEAR = 0, step1 = 0, plant_prey = 0, prey_avail = 0, prey_active = 0, graze_live = 0, prey_eat = 0;

	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "EAT parameters: flagcase = %d, sp_id = %d, cohort = %d, sp = %.20e, C_sp = %.20e, mum_sp = %.20e, KL_sp = %.20e, KU_sp = %.20e, vl_sp = %.20e, ht_sp = %.20e, E1_sp = %.20e, E2_sp = %.20e, EDL_sp = %.20e, EDR_sp = %.20e, KDEP_sp = %.20e, sp_feed_while_spawn = %d,  sp_spawn_now = %d, chrt_mat = %.20e\n",
			flagcase, sp_id ,cohort,sp,C_sp,mum_sp,KL_sp,KU_sp,vl_sp, ht_sp,E1_sp, E2_sp, EDL_sp,
			EDR_sp, KDEP_sp, sp_feed_while_spawn, sp_spawn_now , chrt_mat);

	}

//	printEatDiagnostics(bm, logfp, sp_id, wc_id, 0);

	/* Initialise grazing terms and determine available biomass of each prey item */
	living_prey = 0.0;
	living_prey_sq = 0.0;
	plant_prey = 0.0;
	labdet = 0.0;
	refdet = 0.0;
	graze_live = 0.0;

	// Check if this group feeds at all
	if(!bm->SP_prms[sp_id][flageat_id]) {
		for(i=0; i<nprey_id; i++)
			spGRAZEinfo[i] = 0.0;

        FunctGroupArray[guild].processProps[cohort].CLEAR = 0.0;
        FunctGroupArray[guild].processProps[cohort].GrazeLive = 0.0;
		return;
	}

	// Check if this group feeds during spawning or not
	if(!sp_feed_while_spawn && sp_spawn_now){
		if(chrt_mat < 1.0){
			/* Adjust biomass down according to proportion of the population currently spawning */
			sp *= (1.0 - chrt_mat);
		} else if(chrt_mat == 1.0){
			for(i=0; i<nprey_id; i++)
				spGRAZEinfo[i] = 0.0;

            FunctGroupArray[guild].processProps[cohort].CLEAR = 0.0;
            FunctGroupArray[guild].processProps[cohort].GrazeLive = 0.0;
			return;
		} else
			quit("Can't have more than 100% of the population of %s spawning\n", bm->spNAME[sp_id]);
	}

	/* Determine if use age structured prey availability to represent ontogenetic feeding
	shifts for this group */
	sppred_id = 0;
	switch(sp_id){
	case FVD_id:
	case FVV_id:
	case FVS_id:
	case FVB_id:
	case FVT_id:
	case FVO_id:
	case FMM_id:
	case FDD_id:
	case FDS_id:
	case FDB_id:
	case FDC_id:
	case FDO_id:
	case FDE_id:
	case FDF_id:
	case SHB_id:
	case SHD_id:
	case SHC_id:
	case SHP_id:
	case SHR_id:
		sppred_id = 1;
		break;
	default:
		sppred_id = 0;
		break;
	}


	/* Corrections when dealing with epibenthic predators or prey */
	for(i=0; i<nprey_id; i++){
		/* if not epibenthic predator convert epibenthic prey to m-3 */
		if((sp_id<CEPguild_id || sp_id>PWNguild_id) && (i>=BFSinv_id && i<=SGinv_id))
			spGRAZEinfo[i] /= smLayerThick;

		/* if epibenthic predator and water column prey correct watercolumn prey */
		if((sp_id<CEPguild_id || sp_id>PWNguild_id) && (i<BBinv_id || (i>=DLinv_id && i<=DCinv_id) || i == MBwcinv_id))
			spGRAZEinfo[i] *= wcLayerThick;

		/* if epibenthic predator and sediiment prey correct watercolumn prey */
		if((sp_id<CEPguild_id || sp_id>PWNguild_id) && ((i>=BOinv_id && i<=BCinv_id) || (i>=DLsedinv_id && i<=DCsedinv_id) || i == MBinv_id))
			spGRAZEinfo[i] *= smLayerThick;
	}


	for(i=0; i<nprey_id; i++){
		spGRAZEinfo[i] = 0;
		if(i<nprey_id-2){

			/* If we are not using macro seagrass model ignore the two additional prey values or we will add seagrass twice */
			if(!bm->flag_macro_model){
				if(i == SGepi_id || i == SGroots_id)
					continue;
			}

			/* for invertebrates and detritus need to include availability term */
			nid = spPREYid[i];
			pid = spAGE_PREYid[i];
			prey_active = 1;
			if(i >= DLinv_id && i <= DRsedinv_id)
				prey_active = 1;
			else if(i != MBwcinv_id)
				prey_active = bm->SP_prms[nid][flag_id];
			else
				prey_active = bm->SP_prms[MBguild_id][flag_id];

			/* pH effects on behaviour and exposure to predation - assume making
			 * it more available but that pHCorr < 1.0 as growth etc is falling
			 */
			pHsensitive_sp = (int) (bm->SP_prms[nid][flagpredavaileffect_id]);
			if(pHsensitive_sp){
				pHscalar = (1.0 / FunctGroupArray[nid].pHCorr);
			} else {
				pHscalar = 1.0;
			}

			/* Get general prey availabilty term */
			prey_avail = bm->pSPeat[sp_id][nid] * pHscalar;
			//printf("\n bm->pSPeat[%d][%d] = %e\n", sp_id, nid, bm->pSPeat[sp_id][nid]);

			/* don't do bacteria here as handled elsewhere */
			if(i == PBinv_id || i == BBinv_id) prey_avail = 0;

			/* get cephalopod and prawn age structured prey availability terms */
			if(sp_id == CEPguild_id){
				if(!cohort)
					prey_avail = bm->pSPeat[jCEPguild_id][nid];
			} else if(sp_id == PWNguild_id){
				if(!cohort)
					prey_avail = bm->pSPeat[jPWNguild_id][nid];
			}


			/* get vertebrate age structured prey availability terms */
			if(pid != Not_age_specific_id && sppred_id){

				/* Check for BMD and BFD splits (where chose not to use ontogenetic lumping with BMS and BFF) */
				do_it = 1;
				if(bm->p_BFDsplit && (pid == BFageAGE_PREY_id))
					do_it = 0;

				if(bm->p_BMDsplit && (pid == BMageAGE_PREY_id))
					do_it = 0;

				/* Only use ontogenetic shift if possible link identified in general array */
				if(do_it && (prey_avail > 0)){
					//printf("pSPageeat \n");
					prey_avail = bm->pSPageeat[sp_id][cohort][pid];
				}
			}

			/* If the prey is seagrass and the macro model is on get the prey availbility term for this cohort */
			/* We could do this in many more cleve ways but leave it simple for now */
			if(bm->flag_macro_model && nid == SGguild_id){
				if(prey_avail > 0){
					switch(i){
					case SGinv_id:	/* Leaves */
						prey_avail = bm->pSP_SG_eat[sp_id][main_biomass_id];
						break;
					case SGepi_id:	/* Epiphytes */
						prey_avail = bm->pSP_SG_eat[sp_id][epiphyte_biomass_id];
						break;
					case SGroots_id:	/* The roots */
						prey_avail = bm->pSP_SG_eat[sp_id][below_ground_biomass_id];
						break;

					}
				}
			}

			/* determine biomass available */
			prey_eat = spPREYinfo[i] * prey_avail * prey_active;
			EATINGinfo[i] = prey_eat;


			//printf("spPREYinfo[i] = %e, prey_avail = %e\n",spPREYinfo[i], prey_avail);
			/**
			if(_isnan(EATINGinfo[i])){
				fprintf(llogfp, "pred: %s, chrt: %d, prey: %s, EATINGinfo: %.20e, spPREYinfo: %.20e, prey_avail: %.20e, prey_active: %.20e, prey_eat: %.20e\n",
					bm->spNAME[sp_id], cohort, bm->spNAME[nid], EATINGinfo[i], spPREYinfo[i], prey_avail, prey_active, prey_eat);
			}
			**/

			if(i < ZSinv_id){
				plant_prey += EATINGinfo[i];
			} else if(i < MAinv_id){
				living_prey += EATINGinfo[i];
				living_prey_sq += (EATINGinfo[i] * EATINGinfo[i]);
			} else if(i < DLinv_id || i == MBinv_id || i == MBwcinv_id || i == SGepi_id || i == SGroots_id){
				nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
				if ( nut_val_sensitive_sp ) {
					pHscalar = FunctGroupArray[nid].pHCorr;
				} else {
					pHscalar = 1.0;
				}
				plant_prey += (EATINGinfo[i] * pHscalar);
			} else if(i == DLinv_id || i == DLsedinv_id){
				labdet += EATINGinfo[i];
			} else if(i == DCinv_id || i == DCsedinv_id){
				living_prey += EATINGinfo[i];
				living_prey_sq += EATINGinfo[i] * EATINGinfo[i];
   			} else {
				refdet += EATINGinfo[i];
			}

		} else {

			//if(guild == CEPguild_id){
				// fprintf(llogfp, "living_prey = %e\n", living_prey);
			//}

			/* availfish and availcatch as availability already accounted for */
			EATINGinfo[i] = spPREYinfo[i];
			living_prey += EATINGinfo[i];
			living_prey_sq += EATINGinfo[i] * EATINGinfo[i];

			/**
			if(_isnan(EATINGinfo[i])){
				fprintf(llogfp, "pred: %s, chrt: %d, prey: verts, EATINGinfo: %e, spPREYinfo: %e\n",
					bm->spNAME[sp_id], cohort, EATINGinfo[i], spPREYinfo[i]);
			}
			**/

		}
//		fprintf(llogfp, "prey = %d, prey_eat = %.20e, spPREYinfo[preyGuildID][habitat] = %.20e,prey_active = %e, prey_avail = %e\n",
//				nid, prey_eat, spPREYinfo[i], prey_active, prey_avail);
//
//		fprintf(llogfp, "living_prey = %e\n", living_prey);
//
//
//		printf("labdet = %.20e\n", labdet);
//		if(sp_id == 18 && cohort == 0 && i == DLsedinv_id && bm->current_box == 1 && bm->current_layer == 0)
//			quit("");

	}

//    if(sp_id == 3 && cohort == 3)
//    	quit("");

	tot_prey = living_prey + plant_prey + labdet + refdet + small_num;
	tot_prey_sq = living_prey_sq + plant_prey * plant_prey
		+ labdet * labdet + refdet * refdet;

////	   printf("living_prey = %.14e\n", living_prey);
//	    printf("plant_prey = %.14e\n", plant_prey);
//	    printf("labdet = %.14e\n", labdet);
//	    printf("refdet = %.14e\n", refdet);
//	    printf("tot_prey = %.14e\n", tot_prey);
   // fprintf(llogfp, "living_prey = %.20e\n", living_prey);
   /* printf("plant_prey = %.14e\n", plant_prey);
    printf("labdet = %.14e\n", labdet);
    printf("refdet = %.14e\n", refdet);
    printf("tot_prey = %.14e\n", tot_prey);*/

	// Sanity check
	if(!mum_sp) mum_sp = small_num;

	switch(flagcase)
	{
	case eat_holling2:
		step1 = 1.0 + (living_prey * E1_sp + plant_prey * E2_sp
			+ labdet * EDL_sp + refdet * EDR_sp) * C_sp / mum_sp;

		if(!step1) step1 = small_num;

   		CLEAR  = sp * C_sp / step1;


		if(CLEAR < 0.0) CLEAR = 0.0;

		for(i=0; i<nprey_id; i++){
			nid = spPREYid[i];
			nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
			if ( nut_val_sensitive_sp ) {
				pHscalar = FunctGroupArray[nid].pHCorr;
			} else {
				pHscalar = 1.0;
			}

			spGRAZEinfo[i] = EATINGinfo[i] * CLEAR * pHscalar;

			/**/
			//if((spGRAZEinfo[i] > 0.0 ) && (i == MAinv_id) && (bm->dayt > 190) && (bm->current_box == 61)){
			if(!(_finite(CLEAR))){
				fprintf(llogfp,"Pred %s eats %e %s (of EATINGinfo: %e)\n", bm->spNAME[sp_id], spGRAZEinfo[i], bm->spNAME[spPREYid[i]], EATINGinfo[i]);
				fprintf(llogfp,"CLEAR: %e, sp: %e, C_sp: %e, living_prey: %e, E1_sp: %e, plant_prey: %e, E2_sp: %e, labdet: %e, EDL_sp: %e, refdet: %e, EDR_sp: %e, mum_sp: %e\n",
					CLEAR, sp, C_sp, living_prey, E1_sp, plant_prey, E2_sp, labdet, EDL_sp, refdet, EDR_sp, mum_sp);

			}
			/**/

		}
        FunctGroupArray[guild].processProps[cohort].CLEAR = CLEAR;
		//*sp_CLEAR = CLEAR;
		break;
	case eat_holling1:
		if((C_sp * tot_prey) > (mum_sp / E1_sp)) {
			CLEAR = sp * mum_sp / E1_sp;

			if(CLEAR < 0.0) CLEAR = 0.0;

			for(i=0; i<nprey_id; i++) {
				nid = spPREYid[i];
				nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
				if ( nut_val_sensitive_sp ) {
					pHscalar = FunctGroupArray[nid].pHCorr;
				} else {
					pHscalar = 1.0;
				}

				spGRAZEinfo[i] = EATINGinfo[i] * CLEAR * pHscalar / tot_prey;
			}
		} else {
			CLEAR = C_sp * sp;

			if(CLEAR < 0.0) CLEAR = 0.0;

			for(i=0; i<nprey_id; i++) {
				nid = spPREYid[i];
				nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
				if ( nut_val_sensitive_sp ) {
					pHscalar = FunctGroupArray[nid].pHCorr;
				} else {
					pHscalar = 1.0;
				}

				spGRAZEinfo[i] = EATINGinfo[i] * CLEAR * pHscalar;
			}

		}
		//*sp_CLEAR = CLEAR;
        FunctGroupArray[guild].processProps[cohort].CLEAR = CLEAR;
		break;
	case eat_holling3:
		CLEAR  = sp * C_sp / (1.0 + (living_prey_sq * E1_sp + plant_prey * plant_prey *E2_sp
			+ labdet * labdet * EDL_sp + refdet * refdet * EDR_sp) * C_sp / mum_sp);

		if(CLEAR < 0.0) CLEAR = 0.0;

		for(i=0; i<nprey_id; i++) {
			nid = spPREYid[i];
			nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
			if ( nut_val_sensitive_sp ) {
				pHscalar = FunctGroupArray[nid].pHCorr;
			} else {
				pHscalar = 1.0;
			}

			spGRAZEinfo[i] = EATINGinfo[i] * EATINGinfo[i] * CLEAR * pHscalar;
		}
		//*sp_CLEAR = CLEAR;
        FunctGroupArray[guild].processProps[cohort].CLEAR = CLEAR;
		break;
	case eat_ecosim:  /* Not used at present */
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
		for(i=0; i<nprey_id; i++){
			FEEDinfo[i] = EATINGinfo[i] * MichMent(EATINGinfo[i], KL_sp);
			step1 += FEEDinfo[i];
		}
		CLEAR  = sp * C_sp / (step1 + KU_sp);

		if(CLEAR < 0.0) CLEAR = 0.0;

		for(i=0; i<nprey_id; i++) {
			nid = spPREYid[i];
			nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
			if ( nut_val_sensitive_sp ) {
				pHscalar = FunctGroupArray[nid].pHCorr;
			} else {
				pHscalar = 1.0;
			}

			spGRAZEinfo[i] = EATINGinfo[i] * CLEAR * mum_sp * FEEDinfo[i] * pHscalar;
		}

        FunctGroupArray[guild].processProps[cohort].CLEAR = CLEAR;
		break;
	case eat_holling3size:
		CLEAR = sp * vl_sp * tot_prey / ( 1.0 + vl_sp * ht_sp);

		if(CLEAR < 0.0) CLEAR = 0.0;

		for(i=0; i<nprey_id; i++) {
			nid = spPREYid[i];
			nut_val_sensitive_sp = (int) (bm->SP_prms[nid][flagnutvaleffect_id]);
			if ( nut_val_sensitive_sp ) {
				pHscalar = FunctGroupArray[nid].pHCorr;
			} else {
				pHscalar = 1.0;
			}

			spGRAZEinfo[i] = EATINGinfo[i] * CLEAR * pHscalar / tot_prey;
		}

        FunctGroupArray[guild].processProps[cohort].CLEAR = CLEAR;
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
	for(i=0; i<nprey_id; i++){

  		/* if not epibenthic predator convert epibenthic prey back to m-2 */
		if((sp_id<=CEPguild_id || sp_id>=PWNguild_id) && ((i>=BFSinv_id && i<=SGinv_id) || i == SGepi_id || i == SGroots_id)){
			spGRAZEinfo[i] *= smLayerThick;
		}

		/* if epibenthic predator and water column prey correct watercolumn prey */
		if((sp_id>CEPguild_id && sp_id<PWNguild_id) && (i<BBinv_id || (i>=DLinv_id && i<=DCinv_id) || i == MBwcinv_id)){
			spGRAZEinfo[i] /= wcLayerThick;
		}

		/* if epibenthic predator and sediment prey correct sediment prey */
		if((sp_id>CEPguild_id && sp_id<PWNguild_id) && ((i>=BBinv_id && i<=BCinv_id) || (i>=DLsedinv_id && i<=DCsedinv_id) || i == MBinv_id)){
			spGRAZEinfo[i] /= smLayerThick;
		}

		/* Update GrazeLive - units in m-3 */
		if(i>=BFSinv_id && i<=SGinv_id){
			graze_live += spGRAZEinfo[i] / smLayerThick;
        }
		else if(i < DLinv_id || i >= MBwcinv_id){
			graze_live += spGRAZEinfo[i];
        }

		/**
		if((bm->dayt > 100.0)& (bm->current_box == 7) && (i == ZSinv_id) && (sp_id == ZLguild_id))
			fprintf(llogfp, "Time: %e box%d-%d %s on %s graze_live = %.20e, spGRAZEinfo = %.20e\n",
				bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp_id], bm->spNAME[spPREYid[i]], graze_live, spGRAZEinfo[i]);
		**/

		if(spGRAZEinfo[i] > 0 && i < availfish_id){
			DIET_check[sp_id][spPREYid[i]] = 1;
		}
     }

	/**/
	if(!(_finite(graze_live))){
		for(i=0; i<availfish_id; i++){
			fprintf(llogfp,"box: %d, pred %s eats %e %s, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %e, CLEAR: %e\n",
				bm->current_box, bm->spNAME[sp_id], spGRAZEinfo[i], bm->spNAME[spPREYid[i]], wcLayerThick, smLayerThick, EATINGinfo[i], CLEAR);
		}
		fprintf(llogfp,"box: %d, pred %s eats %e preyfish, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %e, CLEAR: %e\n",
				bm->current_box, bm->spNAME[sp_id], spGRAZEinfo[i], wcLayerThick, smLayerThick, EATINGinfo[i], CLEAR);


	}
	/**/

	/**
	if(bm->newmonth){
		if(spGRAZEinfo[PWNinv_id]){
			fprintf(llogfp,"box: %d, pred %s eats %e %s, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %e, CLEAR: %e\n",
				bm->current_box, bm->spNAME[sp_id], spGRAZEinfo[aPWN_id], bm->spNAME[spPREYid[aPWN_id]], wcLayerThick, smLayerThick, EATINGinfo[aPWN_id], CLEAR);
		}
	}

	**/


	//*GrazeLive = graze_live;

    FunctGroupArray[guild].processProps[cohort].GrazeLive = graze_live;
    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
   // if(guild == CEPguild_id){
        fprintf(llogfp, "Eat outcomes: sp_id = %d, tot_prey = %.20e, living_prey = %.20e, plant_prey = %.20e, labdet = %.20e, refdet = %.20e, spGRAZEinfo[availfish_id][wc_id] = %.20e, spGRAZEinfo[availcatch_id][wc_id] = %.20e, GrazeLive = %.20e, CLEAR = %.20e\n",
        		sp_id, tot_prey, living_prey, plant_prey, labdet, refdet,  spGRAZEinfo[availfish_id], spGRAZEinfo[availcatch_id], FunctGroupArray[guild].processProps[cohort].GrazeLive, FunctGroupArray[guild].processProps[cohort].CLEAR);
    }

	return;
}

/**************************************************************************//**
 *	\brief Invertebrate metabolic, consumption and waste processes
 *
 *****************************************************************************/
void Invert_Activities(MSEBoxModel *bm, FILE *llogfp, int sp_id, int guild, int cohort, double SP, double E_SP,
					   double EDL_SP, double EDR_SP, double bact_DL, double bact_DR,
					   double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale,
					   double mL_other, double FDL_SP,
					   double DL, double DR, double DLsed, double DRsed, double *spPREYinfo,
					   double *spGRAZEinfo, double KDEP_sp)
{
	double SPmort = 0, SPmortNH = 0, SPgrazePB = 0, SPgrazeBB = 0, SPgrazeDR = 0, SPgrazeDL = 0, SPprodnDET = 0;
	double mL_SP = bm->SP_prms[sp_id][mL_id] + mL_other;
	double mQ_SP = bm->SP_prms[sp_id][mQ_id];
	double FDM_SP = bm->SP_prms[sp_id][FDMort_id];
	double FDG_SP = bm->SP_prms[sp_id][FDG_id];
	double FDGDL_SP = bm->SP_prms[sp_id][FDGDL_id];
	double FDGDR_SP = bm->SP_prms[sp_id][FDGDR_id];

	 if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "Invert_Activities, sp_id = %d, sp = %.20e, E_SP = %.20e, EDL_SP = %.20e, EDR_SP = %.20e, bact_DL = %.20e, bact_DR = %.20e, sedbact_DL = %.20e, sedbact_DR = %.20e, PB_scale = %.20e, BB_scale = %.20e, mL_other = %.20e, SPgrazeLive = %.20e, FDL_SP = %.20e, DL = %.20e, DR = %.20e, DLsed = %.20e, DRsed = %.20e, mL_SP = %e, mQ_SP = %e\n\n ",
					   sp_id, SP, E_SP, EDL_SP, EDR_SP, bact_DL, bact_DR, sedbact_DL, sedbact_DR, PB_scale,BB_scale,
					   mL_other,  FunctGroupArray[guild].processProps[cohort].GrazeLive, FDL_SP,
					   DL, DR, DLsed, DRsed,
					   mL_SP,
					   mQ_SP);
	}

	SPgrazeDR = spGRAZEinfo[DRinv_id] + spGRAZEinfo[DRsedinv_id];
	SPgrazeDL = spGRAZEinfo[DLinv_id] + spGRAZEinfo[DLsedinv_id];

	/* Start with grazing on bacteria - in m-3 */
	SPgrazePB = (spGRAZEinfo[DLinv_id] * bact_DL / (DL + small_num)
		+ spGRAZEinfo[DRinv_id] * bact_DR / (DR + small_num)) * PB_scale;
	SPgrazeBB = (spGRAZEinfo[DLsedinv_id] * sedbact_DL / (DLsed + small_num)
		+ spGRAZEinfo[DRsedinv_id] * sedbact_DR / (DRsed + small_num)) * BB_scale;

	//fprintf(llogfp, "Invert_Activities - FunctGroupArray[%d].processProps[%d].GrazeLive = %.20e, SPgrazePB = %.20e, SPgrazeBB = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].GrazeLive, SPgrazePB, SPgrazeBB);
	FunctGroupArray[guild].processProps[cohort].GrazeLive += SPgrazePB + SPgrazeBB;

	/* Do mortality */
	SPmort = (mL_SP + mQ_SP * SP) * SP;
	//*SPmortality = SPmort;
    FunctGroupArray[guild].processProps[cohort].mortality = SPmort;
	bm->calcMLinearMort[guild][current_id] += (mL_SP * SP);
	bm->calcMQuadMort[guild][current_id] += (mQ_SP * SP * SP);
	bm->calcTrackedMort[guild][cohort][0][ongoingM1_id] += (FunctGroupArray[guild].processProps[cohort].mortality * bm->SP_prms[guild][Mdt_id]);

	/* If epibenthos need to get in m-3 for the rest of detritus and NH release calculations */
	if(sp_id>CEPguild_id && sp_id<BGguild_id){
		SPmortNH = SPmort / wcLayerThick;
		SPmort /= smLayerThick;
	} else if(sp_id>BFDguild_id && sp_id<PWNguild_id){
		SPmortNH = SPmort / smLayerThick;
		SPmort /= smLayerThick;
	} else
		SPmortNH = SPmort;

	/* Do detritus production */
	SPprodnDET = FunctGroupArray[guild].processProps[cohort].GrazeLive * (1.0 - E_SP) * FDG_SP + SPgrazeDR * (1.0 - EDR_SP) * FDGDR_SP
		+ SPgrazeDL * (1.0 - EDL_SP) * FDGDL_SP + SPmort * FDM_SP;

 	/* Return the final growth, waste etc values */
	spGRAZEinfo[PBinv_id] = SPgrazePB;
	spGRAZEinfo[BBinv_id] = SPgrazeBB;


	FunctGroupArray[guild].processProps[cohort].grazing =
		FunctGroupArray[guild].processProps[cohort].GrazeLive + SPgrazeDR + SPgrazeDL;
	FunctGroupArray[guild].processProps[cohort].growth =
		E_SP * FunctGroupArray[guild].processProps[cohort].GrazeLive + EDR_SP * (spGRAZEinfo[DRinv_id] + spGRAZEinfo[DRsedinv_id])
		+ EDL_SP * (spGRAZEinfo[DLinv_id] + spGRAZEinfo[DLsedinv_id]);


	/**
	if((bm->dayt > 100.0)& (bm->current_box == 7) && (sp_id == ZSguild_id)){
		fprintf(llogfp,"Time: %e, box%d-layer%d %smort: %e, mL: %e, mQ: %e, SP: %e\n",
			bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp_id], SPmort, mL_SP, mQ_SP, SP);
		fprintf(llogfp,"%sgrowth: %e, E_SP: %e grazeLive: %e (grazePB: %e, grazeBB: %e), EDL_SP: %e\n",
			bm->spNAME[sp_id], FunctGroupArray[guild].processProps[cohort].growth, E_SP, FunctGroupArray[sp_id].processProps->GrazeLive, SPgrazePB, SPgrazeBB, EDL_SP);
		fprintf(llogfp,"grazeDL: %e, EDR_SP: %e, grazeDR: %e, wcLayerThick: %e, smLayerThick: %e\n",
			spGRAZEinfo[DLinv_id] + spGRAZEinfo[DLsedinv_id], EDR_SP, spGRAZEinfo[DRinv_id] + spGRAZEinfo[DRsedinv_id], wcLayerThick, smLayerThick);
	}

	**/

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

	FunctGroupArray[sp_id].invertProps->releaseNH = SPmortNH * (1.0 - FDM_SP) + FunctGroupArray[guild].processProps[cohort].GrazeLive * (1.0 - E_SP) * (1.0 - FDG_SP)
		+ SPgrazeDR * (1.0 - EDR_SP) * (1.0 - FDGDR_SP) + SPgrazeDL * (1.0 - EDL_SP) * (1.0 - FDGDL_SP);

	FunctGroupArray[sp_id].invertProps->prodnDL = SPprodnDET * FDL_SP;
	FunctGroupArray[sp_id].invertProps->prodnDR = SPprodnDET * (1.0 - FDL_SP);

	/* If epibenthos need to set back to m-2 */
	if(sp_id>CEPguild_id && sp_id<PWNguild_id)
		FunctGroupArray[guild].processProps[cohort].growth *= smLayerThick;


	/**
	if((bm->dayt > 100.0)& (bm->current_box == 7) && (sp_id == ZSguild_id)){
		fprintf(llogfp,"%sreleaseNH: %e, mortNH: %e grazeLive: %e, grazeDL: %e, grazeDR: %e\n",
			bm->spNAME[sp_id], FunctGroupArray[sp_id].invertProps->releaseNH, SPmortNH, FunctGroupArray[sp_id].processProps->GrazeLive, spGRAZEinfo[DLinv_id] + spGRAZEinfo[DLsedinv_id], spGRAZEinfo[DRinv_id] + spGRAZEinfo[DRsedinv_id]);
		fprintf(llogfp,"%sprodDL: %e, %sprodDR: %e, SPprodDET: %e, FDL: %e\n",
			bm->spNAME[sp_id], FunctGroupArray[sp_id].invertProps->prodnDL, bm->spNAME[sp_id], FunctGroupArray[sp_id].invertProps->prodnDR, SPprodnDET, FDL_SP);
	}
	**/
	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
        fprintf(llogfp, "Invert_Activities outcomes: sp_id = %d, SPgrazePB = %.20e, SPgrazeBB = %.20e, GrazeLive = %.20e, mortality = %.20e, grazing = %.20e, growth = %.20e, releaseNH = %.20e, prodnDL = %.20e, prodnDR = %.20e\n",
        sp_id, SPgrazePB, SPgrazeBB, FunctGroupArray[guild].processProps[cohort].GrazeLive,  FunctGroupArray[guild].processProps[cohort].mortality,
        FunctGroupArray[guild].processProps[cohort].grazing, FunctGroupArray[guild].processProps[cohort].growth, FunctGroupArray[sp_id].invertProps->releaseNH,
        FunctGroupArray[sp_id].invertProps->prodnDL, FunctGroupArray[sp_id].invertProps->prodnDR);
    }

	return;
}

/**************************************************************************//**
 *	\brief Primary productivity
 *
 *****************************************************************************/
void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case,
						int macro_producer, double sp, double DIN, double NH, double NO,
						double Si, double Fe, double IRR, double mum, double E_sp,
						double mL_other, double SPmax, double area_hab)
{
	double hN_sp = 0, hI_sp = 0, sp_grow = 0, scale_uptake = 0, uptakeNH = 0, uptakeNO = 0, uptakeSi = 0, uptakeFe = 0,
		prop_daylight = 0;
	double pH_lim = 1.0;
	double mL_sp = bm->SP_prms[sp_id][mL_id] + mL_other;

    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "Primary_Production parameters: sp_id = %d, micro_case = %d, lim_case = %d, macro_producer = %d, sp = %.20e, DIN = %.20e, NH = %.20e, NO = %.20e, Si = %.20e, Fe = %.20e, KN_sp = %.20e, KS_sp = %.20e, KF_sp = %.20e, KI_sp = %.20e, IRR = %.20e, OPT_IRR_sp = %.20e, mum_sp = %.20e, E_sp = %.20e, KLYS_sp = %.20e, mL_other = %.20e, SPmax = %.20e, area_hab = %.20e, mL_sp = %.20e\n",
			sp_id, micro_case, lim_case,
			macro_producer, sp, DIN, NH, NO, Si, Fe, FunctGroupArray[sp_id].invertProps->KN,
			FunctGroupArray[sp_id].invertProps->KS, FunctGroupArray[sp_id].invertProps->KF,
			FunctGroupArray[sp_id].invertProps->KI, IRR, FunctGroupArray[sp_id].invertProps->SP_IRR,
			mum, E_sp, FunctGroupArray[sp_id].invertProps->KLYS,
			mL_other, SPmax, area_hab, mL_sp);


	}

	/* Calculate limitation factors */
	hN_sp = Nutrient_Lim(bm, lim_case, micro_case, DIN, Si, Fe, FunctGroupArray[sp_id].invertProps->KN, FunctGroupArray[sp_id].invertProps->KS, FunctGroupArray[sp_id].invertProps->KF);
	FunctGroupArray[sp_id].invertProps->hN = hN_sp;

	prop_daylight = bm->boxes[bm->current_box].prop_light_time;

	hI_sp = Light_Lim(bm->flaglight, IRR, FunctGroupArray[sp_id].invertProps->KI, FunctGroupArray[sp_id].invertProps->SP_IRR, prop_daylight);

	/* Calculate pH limitation  - leave out for now as captured through changed growth rates
	k_pH = FunctGroupArray[sp_id].speciesParams[KpH_id];
	pH_lim = pH / (k_pH + pH);
	*/
	pH_lim = 1.0;

	//fprintf(llogfp, "hN_sp = %e, hI_sp= %e, eddy_strength = %e, bm->eddy_scale = %e\n",hN_sp, hI_sp, eddy_strength, bm->eddy_scale);
	/* Calculate resulting growth */
	if(!macro_producer)
	    sp_grow = sp * mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale * pH_lim;
	else
		sp_grow = sp * mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale * pH_lim
					* min(1.0,max(0.0,(1.0 - sp / (SPmax * area_hab + small_num))));

	//*sp_growth = sp_grow;
	FunctGroupArray[sp_id].processProps[0].growth = sp_grow;

	/* Calculate nutrient uptake */
	uptakeNH = sp_grow * (NH/(FunctGroupArray[sp_id].invertProps->KN + NH)) * ((FunctGroupArray[sp_id].invertProps->KN +DIN)/DIN);
	uptakeNO = sp_grow * (NO /(FunctGroupArray[sp_id].invertProps->KN + DIN))* (FunctGroupArray[sp_id].invertProps->KN/(FunctGroupArray[sp_id].invertProps->KN + NH))*(1.0+FunctGroupArray[sp_id].invertProps->KN/DIN);

	if(lim_case != one_nut_lim)
		uptakeSi = sp_grow * X_SiN;
	else
		uptakeSi= 0.0;

	if(micro_case)
		uptakeFe = sp_grow * X_FeN;
	else
		uptakeFe= 0.0;

	/* Cap nutrient uptake to what is available */
	scale_uptake = 1.0;
	if(uptakeNH > NH)
		scale_uptake = NH / uptakeNH;
	if(uptakeNO > NO)
		scale_uptake = max(scale_uptake, NO / uptakeNO);
	if(uptakeSi > Si)
		scale_uptake = max(scale_uptake, Si / uptakeSi);
	if(uptakeFe > Fe)
		scale_uptake = max(scale_uptake, Fe / uptakeFe);

	/* Assign uptake */
	/**sp_uptakeNH = uptakeNH * scale_uptake;
	*sp_uptakeNO = uptakeNO * scale_uptake;
	*sp_uptakeSi = uptakeSi * scale_uptake;
	*sp_uptakeFe = uptakeFe * scale_uptake;*/

	FunctGroupArray[sp_id].invertProps->uptakeNH = uptakeNH * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeNO = uptakeNO * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeSi = uptakeSi * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeFe = uptakeFe * scale_uptake;

	/* Calculate mortality and lysis */
	//*sp_mortality = mL_sp * sp;
	//*sp_lysis = KLYS_sp * sp / (hN_sp + 0.1);

	FunctGroupArray[sp_id].processProps[0].mortality = mL_sp * sp;
	FunctGroupArray[sp_id].processProps[0].lysis = FunctGroupArray[sp_id].invertProps->KLYS * sp / (hN_sp + 0.1);
	bm->calcTrackedMort[sp_id][0][0][ongoingM1_id] += (FunctGroupArray[sp_id].processProps[0].mortality * bm->SP_prms[sp_id][Mdt_id]);

	/* For dinoflagellates calculate maximum growth rate possible if nutrients non-limiting */
	if(sp_id == DFguild_id)
		//*sp_maxPhagotrophy = sp * (mum_sp / E_sp) * hI_sp * (1.0 - hN_sp);
		FunctGroupArray[sp_id].invertProps->maxPhagotrophy = sp * (mum / E_sp) * hI_sp * (1.0 - hN_sp);
	else
		//*sp_maxPhagotrophy = 0.0;
		FunctGroupArray[sp_id].invertProps->maxPhagotrophy  = 0.0;

	/**
	if(bm->debug && ((bm->debug > debug_stock) && (sp_id == bm->which_check))){
		fprintf(llogfp,"sp: %s, uptakeNH: %e, uptakeNO: %e, uptakeSi: %e\n",
			bm->spNAME[sp_id], *sp_uptakeNH,  *sp_uptakeNO,  *sp_uptakeSi);
		fprintf(llogfp,"uptakeFE: %e, growth: %e, mort: %e, lysis: %e, scale_uptake: %e\n",
			*sp_uptakeFe, *sp_growth, *sp_mortality, *sp_lysis, scale_uptake);
	}
	**/
    //if((bm->debug == debug_biology_process) && ((bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))){
	if((sp_id == SGguild_id) && ((bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))){
		fprintf(llogfp, "Primary_Production outcomes: sp_id = %s, box%d-%d, growth = %.20e, uptakeNH = %.20e, uptakeNO = %.20e, uptakeSi = %.20e, uptakeFe = %.20e, mortality = %.20e, lysis = %.20e, maxPhagotrophy = %.20e, hN_sp = %.20e\n",
			bm->spNAME[sp_id], bm->current_box, bm->current_layer, FunctGroupArray[sp_id].processProps[0].growth, FunctGroupArray[sp_id].invertProps->uptakeNH,
                 FunctGroupArray[sp_id].invertProps->uptakeNO, FunctGroupArray[sp_id].invertProps->uptakeSi, FunctGroupArray[sp_id].invertProps->uptakeFe,
                 FunctGroupArray[sp_id].processProps[0].mortality,FunctGroupArray[sp_id].processProps[0].lysis, FunctGroupArray[sp_id].invertProps->maxPhagotrophy, FunctGroupArray[sp_id].invertProps->hN);

		fprintf(llogfp,"%s sp_grow: %e, sp: %e, mum: %e, hN_sp: %e, hI_sp: %e, eddy_strength: %e, eddy_scale: %e, min: %e",
			bm->spNAME[sp_id], sp_grow, sp, FunctGroupArray[sp_id].invertProps->mum, hN_sp, hI_sp, eddy_strength, bm->eddy_scale, min(1.0,max(0.0,(1.0 - sp / (SPmax * area_hab + small_num)))));
    }
	return;
}



/**************************************************************************//**
 *	\brief Availability of sediment fauna to epibenthos and pelagos
 *
 *****************************************************************************/
void Prey_Avail(MSEBoxModel *bm, FILE *llogfp, int guild, double BO, double BD, double BC, double MBsed, double DLsed, double DRsed,
				double DCsed, double KDEP_sp, double sDLscale, double sDRscale, double sDCscale,
				double *spPREYinfo, double *avail_BB)
{
	double avail_BO = 0, avail_BD = 0, avail_BC = 0, avail_MB = 0, avail_DLsed = 0, avail_DRsed = 0, avail_DCsed = 0,
		depth_scalar = 0;

	if(KDEP_sp < O2depth){
		depth_scalar = (O2depth - KDEP_sp)/(O2depth + small_num);
	}

    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
        fprintf(llogfp, "Prey_Avail parameters: guild = %d, KDEP_sp = %e, sDLscale = %e, sDRscale = %e, sDCscale = %e, depth_scalar = %e\n",
        guild, KDEP_sp, sDLscale, sDRscale, sDCscale, depth_scalar );

    }

	/* Initialise */
	avail_BO = 1.0;
	avail_BD = 1.0;
	avail_BC = 1.0;
	avail_MB = 1.0;
	avail_DLsed = 1.0;
	avail_DRsed = 1.0;
	avail_DCsed = 1.0;

	/* Find avalability */
	Avail(0, BO, KDEP_sp, &avail_BO);
	Avail(0, BD, KDEP_sp, &avail_BD);
	Avail(0, BC, KDEP_sp, &avail_BC);
	Avail(0, MBsed, KDEP_sp, &avail_MB);
	Avail(0, DLsed, KDEP_sp, &avail_DLsed);
	Avail(0, DRsed, KDEP_sp, &avail_DRsed);
	Avail(0, DCsed, KDEP_sp, &avail_DCsed);

	/* Depth correct */
	if(KDEP_sp < O2depth){
		//depth_scalar = (O2depth - KDEP_sp)/(O2depth + small_num);
		*avail_BB = depth_scalar;
		avail_BO = avail_BO * depth_scalar;
		avail_BD = avail_BD * depth_scalar;
		avail_BC = avail_BC * depth_scalar;
		avail_MB = avail_MB * depth_scalar;
	} else
		*avail_BB = 1.0;

	/* Update prey availability */
	spPREYinfo[DLsedinv_id] = avail_DLsed * sDLscale;
	spPREYinfo[DRsedinv_id] = avail_DRsed * sDRscale;
	spPREYinfo[DCsedinv_id] = avail_DCsed * sDCscale;
	spPREYinfo[BOinv_id] = avail_BO;
	spPREYinfo[BDinv_id] = avail_BD;
	spPREYinfo[BCinv_id] = avail_BC;
	spPREYinfo[MBinv_id] = avail_MB;

	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", BDguild_id, BD, avail_BD);
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", MBguild_id, MBsed, avail_MB);
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", BCguild_id, BC, avail_BC);
	    fprintf(llogfp, "Prey_Avail avail_BB = %e\n", *avail_BB);
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", BOguild_id, BO, avail_BO);
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", DLguild_id, DLsed, avail_DLsed * sDLscale);
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", DRguild_id, DRsed, avail_DRsed * sDRscale);
	    fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", DCguild_id, DCsed, avail_DCsed * sDCscale);
	}
	return;
}
/**************************************************************************//**
 *	\brief Availability in the sediment
 *
 *****************************************************************************/
void Avail(int aerob_case, double sp, double Depth, double *avail_sp)
{
	double BotDpth = 0, TopDpth = 0, PercentDpth = 0;

	BotDpth = current_layer_sed*smLayerThick + smLayerThick;
	TopDpth = current_layer_sed*smLayerThick;
	if( TopDpth < 0.0 )
		TopDpth = 0.0;
	PercentDpth = (Depth - TopDpth)/smLayerThick;

	switch(aerob_case)
	{
	/*** Aerobic case ***/
	case aerobic_sed:
		/* Layer completely above depth down to which DR completely available to that
		species then all detritus is available. */
		if( BotDpth <= Depth )
			*avail_sp = sp;
		else if(TopDpth < Depth )
			/* Layer spans the depth down to which DR completely available to that species
			then only a % of the detritus is available. (=% layer above exploitation depth).
			*/
			*avail_sp = sp*PercentDpth;
		else
			/* Layer below the depth down to which DR completely available to that species
			then no detritus is available. */
			*avail_sp = 0.0;
		break;

	/*** Anaerobic case ***/
	case anaerobic_sed:
		/* Layer completely above depth down to which DR becomes available to that
		species then no detritus is available. */
		if( BotDpth <= Depth )
			*avail_sp = 0.0;
		else if(TopDpth < Depth )
			/* Layer spans the depth down to which DR becomes available to that species
			then only a % of the detritus is available. (=% layer below exploitation depth).
			*/
			*avail_sp = sp*(1.0 - PercentDpth);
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

/**************************************************************************//**
 *	\brief Effects of oxygen (limitation)
 *
 *****************************************************************************/
double Oxygen(int O2_case, double oxy, double lethal, double lim, double mD_sp)
{
	double hO = 0, xx = 0, mm = 0, effect = 0, hO1 = 0, hO2 = 0;

	switch(O2_case)
	{
	case O2_ambient_id:
		xx = (oxy - lethal)*(oxy - lethal);
		mm = (lim - lethal)*(lim - lethal);
		hO = MichMent(xx, mm);
		/* If statement used to deal with low/absent oxygen as then don't get positive effect
		of negative oxygen, that would have got just using quadratic Michelis-Mentin. IGEBM
		used cubic Michelis-Mentin, but this would actually give negative growth effect (hO < 0).
		*/
		if( oxy < 0.0 )
			hO = 0.0;
		break;
	case O2_depth_id:
		hO = O2depth / (O2depth + mD_sp);
		break;
	case O2_IGBEM_id:
		effect = 1.0;
		/* Was a formulation in ERSEM, but never reached a point where less than 1.0 anyway */
		hO = effect/(lethal + effect);
		break;
	case O2_quad_id:
		xx = (oxy - lethal)*(oxy - lethal);
		mm = (lim - lethal)*(lim - lethal);
		hO1 = MichMent(xx, mm);
		/* If statement used to deal with low/absent oxygen as then don't get positive effect
		of negative oxygen, that would have got just using quadratic Michelis-Mentin. IGEBM
		used cubic Michelis-Mentin, but this would actually give negative growth effect (hO < 0).
		*/
		if( oxy < 0.0 )
			hO1 = 0.0;
		hO2 = O2depth / (O2depth + mD_sp);
		hO = max(hO1, hO2);
		break;
	default:
		quit("No such O2_case defined (%d) - value must be between 0 and 3 currently\n", O2_case);
		break;
	}

	return(hO);
}

/**************************************************************************//**
 *	\brief Invertebrate aging and reproduction in age structured vertebrates
 *
 *****************************************************************************/
void Invertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep,
                               int totaldeep, int nz, FILE *llogfp)
{
    double jCEP = 0, aCEP = 0, juv_sp = 0, ad_sp = 0, biomass_terminal_class = 0, biomass_newly_mature = 0,
        age_mature_adjustment = 0, spawned_biomass = 0, spawn_active = 0, exist_active = 0, ad_active = 0,
        juv_active = 0, spawning_biomass = 0, biomass_existing_juv = 0, step1 = 0, step2 = 0, newjuvbiomass = 0,
        maturebiomass = 0, KSPAWN_sp = 0, PP_sp = 0, BHalpha_sp = 0, BHbeta_sp = 0, sp_log_mult = 0, Ralpha_sp = 0,
        Rbeta_sp = 0, plankton = 0, CHLa = 0, jPWN = 0, aPWN = 0, yoysum = 0, j_sp = 0, a_sp = 0;
    int i = 0, sp = 0, sp_Spawn_Now = 0, sp_Age_Now = 0, spawnchrt = 0, agechrt = 0, recruit_sp = 0, temp_sensitive_sp = 0,
        sp_active = 0, flagSP = 0, species = 0, seperate_sp = 0, jpid = 0, pid = 0, do_debug = 0;
    int ij = bm->current_box;
    int k = bm->current_layer;

    /* Local biomass values */
    jCEP = bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]];
    aCEP = bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]];

    jPWN = bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]];
    aPWN = bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]];

    CHLa = bm->atEcologyModule->localTracer[Chl_a_i];

    /* Plankton in this sense represents the plankton groups that are really
    squid larvae or feed on by squid larvae */
    plankton = bm->atEcologyModule->localTracer[FunctGroupArray[ZLguild_id].totNTracers[0]] + bm->atEcologyModule->localTracer[FunctGroupArray[ZMguild_id].totNTracers[0]] + bm->atEcologyModule->localTracer[FunctGroupArray[ZSguild_id].totNTracers[0]];

    for(sp=0; sp<K_num_inv_aging; sp++){

        /* Get starting biomass values */
        switch(sp){
        case CEPspawn_id: /* Cephalopods */
            juv_sp = jCEP;
            ad_sp = aCEP;
            species = CEPguild_id;
            jpid = bm->PREYid[jCEP_id];
            pid = bm->PREYid[aCEP_id];
            break;
        case PWNspawn_id: /* Prawns */
            juv_sp = jPWN;
            ad_sp = aPWN;
            species = PWNguild_id;
            jpid = bm->PREYid[jPWN_id];
            pid = bm->PREYid[aPWN_id];
            break;
        default:
            quit("CEP and PWN are the only invertebrates spawning explicitly currently - how did it get here in the invertebrate reproduction routine?\n");
            break;
        }

        if(bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == species))){
            do_debug = 1;
        } else
            do_debug = 0;

        /* Get parameters */
        flagSP = (int)(bm->SP_prms[species][flag_id]);
        sp_active = (int)(bm->SP_prms[species][flagactive_id]);
        recruit_sp = (int)(bm->SP_prms[species][flagrecruit_id]);
        seperate_sp = (int)(bm->SP_prms[species][flagseperate_id]);
        temp_sensitive_sp = (int)(bm->SP_prms[species][flagtempsensitive_id]);
        BHalpha_sp = bm->SP_prms[species][BHalpha_id];
        BHbeta_sp = bm->SP_prms[species][BHbeta_id];
        Ralpha_sp = bm->SP_prms[species][Ralpha_id];
        Rbeta_sp = bm->SP_prms[species][Rbeta_id];
        KSPAWN_sp = bm->SP_prms[species][KDENR_id];
        PP_sp = bm->SP_prms[species][PP_id];
        sp_log_mult = bm->SP_prms[species][log_mult_id];

        /* If species has no temporal preference then spawn and age update in day */
        if(sp_active == 2){
            if(bm->flagday)
                sp_active = 1;
            else
                sp_active = 0;
        } else {
            sp_active = bm->flagday;
        }

        if (!sp_active || !flagSP || seperate_sp){
            /* Not active now (or actually seperate species) so don't do anything */
            continue;
        }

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



        /* Determine if time to spawn or age */
        for(i=0; i<bm->K_num_invcohorts; i++){
            if(bm->TofY == Inv_Spawn_Now[sp][i]){
                sp_Spawn_Now = 1;
                spawnchrt = i;
            }
            if(bm->TofY == Inv_Age_Now[sp][i]){
                sp_Age_Now = 1;
                agechrt = i;
            }
        }

//        if(do_debug)
//        	fprintf(llogfp, "sp_Spawn_Now = %d, spawnchrt = %d\n", sp_Spawn_Now, spawnchrt);


        if (!sp_Spawn_Now && !sp_Age_Now){
            /* Not spawning or aging now so don't do anything */
            continue;
        }

        /* Find current active proportions */
        if(spawnchrt > -1){
            spawn_active = INVpopratio[sp][spawnchrt][adult_id];
            exist_active = INVpopratio[sp][spawnchrt][juv_id];

            tempINVpopratio[sp][spawnchrt][olda_id] = spawn_active;
            tempINVpopratio[sp][spawnchrt][oldj_id] = exist_active;

            /* Initialise YOY sum */
            if(species == CEPguild_id)
                yoy_cep = 0;
            else
                yoy_pwn = 0;
        }

        if(agechrt > -1){
            ad_active = INVpopratio[sp][agechrt][adult_id];
            juv_active = INVpopratio[sp][agechrt][juv_id];

            tempINVpopratio[sp][agechrt][olda_id] = ad_active;
            tempINVpopratio[sp][agechrt][oldj_id] = juv_active;

        }


        /* Spawn */
        if(sp_Spawn_Now && spawnchrt > -1){
            biomass_existing_juv = exist_active * juv_sp;

            /* Adult spawning biomass */
            spawning_biomass = spawn_active * ad_sp;

            /* Spawning */
            switch(recruit_sp){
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
            case SSB_BevHolt_recruit:
                spawned_biomass = (BHalpha_sp * spawning_biomass) / (BHbeta_sp + spawning_biomass);
                break;
            case rand_recruit: /* Random - follows lognormal */
                spawned_biomass = sp_log_mult * logx_result(-lognorm_mu, lognorm_sigma);
                break;
            case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
                spawned_biomass = PP_sp * plankton / ref_chl;
                break;
            case BevHolt_rand_recruit:  /* Spawn is based on Beverton Holt with lognormal variation and
                    dependence on plankton levels  - so uses spawn calculated above */
                step1 = logx_result(-lognorm_mu, lognorm_sigma);
                step2 = ((BHalpha_sp * spawning_biomass) / (BHbeta_sp + spawning_biomass));
                spawned_biomass = step1 * step2 * (plankton / ref_chl);
                break;
            case recover_recruit:
            case force_recover_recruit:
                quit("No such flagrecruit defined for invertebrates (i.e. value must be > 0 and a value other than %d or %d)\n",
                    recover_recruit, force_recover_recruit);
                break;
            case Ricker_recruit: /* Ricker */
                spawned_biomass = spawning_biomass * exp(Ralpha_sp * (1.0 - spawning_biomass / Rbeta_sp));
                break;
            default:
                quit("No such flagrecruit defined for invertebrates - value must be between %d and %d or %d\n",
                    const_recruit, BevHolt_rand_recruit, Ricker_recruit);
                break;
            }

           /* if(temp_sensitive_sp)
                spawned_biomass *= bm->temp_influence;*/

            if(temp_sensitive_sp)
            	spawned_biomass *= FunctGroupArray[species].Tcorr * FunctGroupArray[species].pHCorr;

            /* Update yoy sum */
            if(species == CEPguild_id)
                yoy_cep += spawned_biomass;
            else
                yoy_pwn += spawned_biomass;

            /* In final cell output results */
            if((bm->current_box == bm->last_box) && (bm->current_layer == 0)){
                if(species == CEPguild_id)
                    yoysum = yoy_cep;
                else
                    yoysum = yoy_pwn;

                fprintf(llogfp,"At %e species %s has %e YOY (avgbiom = %e)\n",
                    bm->dayt, bm->spNAME[species], yoysum, yoysum / bm->nbox);
            }


            if(do_debug){
                fprintf(llogfp,"Time: %e, %s box%d-%d spawned_biomass: %e recruitcase: %d\n",
                    bm->dayt, bm->spNAME[species], bm->current_box, bm->current_layer, spawned_biomass, recruit_sp);
            }
        }

        /* Age - does assume age of maturity is about 12 months
        and total life span is about 24 months */
        if(sp_Age_Now && agechrt > -1){
            /* Remove the cohort dying off */
            biomass_terminal_class = ad_active * ad_sp;

            /* Add the cohort that is maturing */
            biomass_newly_mature = juv_active * juv_sp;

            /* Begin update cohort biomass ratios */
            age_mature_adjustment = biomass_newly_mature - biomass_terminal_class;

            /*
            if(do_debug){
                fprintf(llogfp,"Time: %e, box%d-%d biomterm: %e (adactive: %e adsp: %e), biomnewmat: %e (jactive: %e jsp: %e), agematadj: %e, dz: %e\n",
                    bm->dayt, bm->current_box, bm->current_layer, biomass_terminal_class, ad_active, ad_sp, biomass_newly_mature, juv_active, juv_sp, age_mature_adjustment, bm->boxes[ij].dz[k] * bm->boxes[ij].area);
            }
            */
        }

        /* Total biomasses - was used to find new INVpopratio, that is now found below.
           These values still calculated here in case of future need */
        maturebiomass = ad_sp + age_mature_adjustment + small_num;
        newjuvbiomass = juv_sp + spawned_biomass - biomass_newly_mature;

        /* Get absolute biomasses for updating cohort biomass ratios
           (ignoring delays due to larval periods). Actually update
           of INVpopratio is done after all cells are complete and before next
           time step by calling Update_Invert_Cohorts() from the main routine.
           Also note that only include in the update if nonzero contributions.
        */

        /* First age and spawn simultaneously */
        if(spawnchrt > -1 && agechrt == spawnchrt){

            if((spawned_biomass > 0) || (newjuvbiomass > 0) || (biomass_newly_mature > 0) || (maturebiomass > 0)){
                tempINVpopratio[sp][spawnchrt][spawnbiom_id] += spawned_biomass * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][newadult_id] += biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][updateage_id] = 1;
                tempINVpopratio[sp][spawnchrt][updatespawn_id] = 1;
            }

        } else if(spawnchrt > -1){
        /* Spawning only */

            if(((spawned_biomass + biomass_existing_juv) > 0) || (newjuvbiomass > 0) || (biomass_newly_mature > 0)){
                tempINVpopratio[sp][spawnchrt][spawnbiom_id] += (spawned_biomass + biomass_existing_juv) * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][newadult_id] += biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][updatespawn_id] = 1;
            }

        } else if(agechrt > -1){
        /* Aging only */

            if((biomass_newly_mature > 0) || (maturebiomass > 0)){
                tempINVpopratio[sp][agechrt][newadult_id] += biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][agechrt][updateage_id] = 1;
            }

        }

        /**/
       // if(bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == species))){
            fprintf(llogfp,"Time: %e %s box%d-%d jSPstart: %e, aSPstart: %e, jSPend: %e, aSPend: %e\n",
                bm->dayt, bm->spNAME[species], bm->current_box, bm->current_layer, juv_sp, ad_sp, juv_sp + spawned_biomass - biomass_newly_mature, ad_sp + age_mature_adjustment);
       //}
        /**/

        /* Update Pools  */
        switch(sp){
        case CEPspawn_id: /* Cephalopods */
            bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]] += spawned_biomass - biomass_newly_mature;
            bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]] += age_mature_adjustment;

            j_sp = bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]];
            a_sp = bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]];
            break;
        case PWNspawn_id: /* Prawns */
            bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]] += spawned_biomass - biomass_newly_mature;
            bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]] += age_mature_adjustment;

            j_sp = bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]];
            a_sp = bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]];
            break;
        default:
            quit("CEP and PWN are the only invertebrates explicitly spawning currently - how did it get here in update stage of invertebrate reproduction routine?");
            break;
        }

        /* Get total biomasses - in absolute terms not mg N m-3 */
        if(spawnchrt > -1 || agechrt > -1){
            if(spawnchrt > -1){
                tempINVpopratio[sp][spawnchrt][adbiom_id] += a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][juvbiom_id] += j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

                /*
                if(do_debug){
                    fprintf(llogfp,"Time: %e %s box%d-%d added j_sp: %e, totjsp: %e, a_sp: %e, totasp: %e\n",
                        bm->dayt, bm->spNAME[species], bm->current_box, bm->current_layer, j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, tempINVpopratio[sp][spawnchrt][juvbiom_id], a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, tempINVpopratio[sp][spawnchrt][adbiom_id]);
                }
                */
            } else if(agechrt > -1){
                tempINVpopratio[sp][agechrt][adbiom_id] += a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][agechrt][juvbiom_id] += j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

                /*
                if(do_debug){
                    fprintf(llogfp,"Time: %e %s box%d-%d added j_sp: %e, totjsp: %e, a_sp: %e, totasp: %e\n",
                        bm->dayt, bm->spNAME[species], bm->current_box, bm->current_layer, j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, tempINVpopratio[sp][agechrt][juvbiom_id], a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, tempINVpopratio[sp][agechrt][adbiom_id]);
                }
                */

            }
        }
    }

    return;

}


/**************************************************************************//**
 *	Routine to handle aging and spawning update for invertebrates -
 *	needs to be a global action so don't get erroneous weighting if migrating
 *
 *****************************************************************************/
void Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp)
{

	int spawnupdate = 0, ageupdate = 0, i = 0, sp = 0, chrt = 0, flagSP = 0, species = 0, seperate_sp = 0,
		done_something = 0, ij = 0, k = 0, n = 0, pid = 0, pred = 0;
	double j_sp = 0, a_sp = 0, new_jratio = 0, old_jratio = 0, new_aratio = 0, old_aratio = 0, ratio_scalar = 0,
		jtotsum = 0, atotsum = 0, biomass = 0, chrt_biomass = 0;

	for(sp=0; sp<K_num_inv_aging; sp++){
		done_something = 0;

		/* Get group identity */
		switch(sp){
		case CEPspawn_id: /* Cephalopods */
			species = CEPguild_id;
			break;
		case PWNspawn_id: /* Prawns */
			species = PWNguild_id;
			break;
		default:
			quit("CEP and PWN are the only invertebrates spawning explicitly currently - how did it get here in the invertebrate reproduction routine?\n");
			break;
		}

		flagSP = (int)(bm->SP_prms[species][flag_id]);
		seperate_sp = (int)(bm->SP_prms[species][flagseperate_id]);

		if(!flagSP || seperate_sp)
			/* Not active in model or actually separate species instead of age classes so do nothing */
			continue;

		for(i=0; i<bm->K_num_invcohorts; i++){
			spawnupdate = (int)(tempINVpopratio[sp][i][updatespawn_id]);
			ageupdate = (int)(tempINVpopratio[sp][i][updateage_id]);
			a_sp = tempINVpopratio[sp][i][adbiom_id];
			j_sp = tempINVpopratio[sp][i][juvbiom_id];

			if(!ageupdate && !spawnupdate){
				/* Nothing to do so reset and continue */
				tempINVpopratio[sp][i][updatespawn_id] = 0;
				tempINVpopratio[sp][i][updateage_id] = 0;
				tempINVpopratio[sp][i][spawnbiom_id] = 0;
				tempINVpopratio[sp][i][newadult_id] = 0;
				tempINVpopratio[sp][i][oldj_id] = 0;
				tempINVpopratio[sp][i][olda_id] = 0;
				tempINVpopratio[sp][i][adbiom_id] = 0;
				tempINVpopratio[sp][i][juvbiom_id] = 0;
				continue;
			}

			/*
			if(do_debug && spawnupdate){
				for(chrt=0; chrt<bm->K_num_invcohorts; chrt++){
					fprintf(llogfp,"Time: %e, %s doing %d with chrt: %d, startjpopratio: %e (jsp: %e), apopratio: %e (asp: %e)\n",
						bm->dayt, bm->spNAME[species], i, chrt, INVpopratio[sp][chrt][juv_id], j_sp, INVpopratio[sp][chrt][adult_id], a_sp);
				}
			}
			*/

			/* Update cohort biomass ratios - ignoring delays due to larval periods */

			/* First if age and spawn simultaneously - juvenile and adult stages need updating */
			if(spawnupdate && ageupdate){

				INVpopratio[sp][i][juv_id] = tempINVpopratio[sp][i][spawnbiom_id] / (j_sp + small_num);
				INVpopratio[sp][i][adult_id] = tempINVpopratio[sp][i][newadult_id] / (a_sp + small_num);
				done_something++;

			} else if(spawnupdate){
			/* Spawning only - juvenile only needs updating (adult ratio remains unchanged
				as added spawn to youngest class but aging flag shows not also aging here
				so unchanged) */

				INVpopratio[sp][i][juv_id] = tempINVpopratio[sp][i][spawnbiom_id] / (j_sp + small_num);
				done_something++;

			} else if(ageupdate){
			/* Aging only - juvenile and adult stages need updating (as no spawning flag then
				no new spawn yet so juvenile class is emptied) */

				INVpopratio[sp][i][adult_id] = tempINVpopratio[sp][i][newadult_id] / (a_sp + small_num);
				INVpopratio[sp][i][juv_id] = 0.0;
				done_something++;

			}

			/* Original check was for an abort if > 1.0 but numerical rounding could end
			   up with tiny slop over (like 1 + 1e-26) which would then fail the test so put
			   in minpool sized buffer */
			if((INVpopratio[sp][i][juv_id] > 1.0 + bm->min_pool) || (INVpopratio[sp][i][adult_id] > 1.0 + bm->min_pool))
				quit("Error in invert aging (jratio: %e, aratio: %e)\n", INVpopratio[sp][i][juv_id], INVpopratio[sp][i][adult_id]);

			/* Update (rescale) other age classes so still sum to one.
			   First get relative size of new to old ratio covered by
			   the other age classes (i.e. with above modifications
			   to age class of question what rescaling of other age
			   classes is necessaary to keep sum equal to one)
			*/
			new_jratio = INVpopratio[sp][i][juv_id];
			old_jratio = tempINVpopratio[sp][i][oldj_id];
			if(new_jratio != old_jratio){
				ratio_scalar = (1.0 - new_jratio) / ((1.0 - old_jratio) + small_num);

				for(chrt=0; chrt<bm->K_num_invcohorts; chrt++){
					if(chrt != i)
						INVpopratio[sp][chrt][juv_id] *= ratio_scalar;
				}
			}

			new_aratio = INVpopratio[sp][i][adult_id];
			old_aratio = tempINVpopratio[sp][i][olda_id];
			if(new_aratio != old_aratio){
				ratio_scalar = (1.0 - new_aratio) / ((1.0 - old_aratio) + small_num);

				for(chrt=0; chrt<bm->K_num_invcohorts; chrt++){
					if(chrt != i)
						INVpopratio[sp][chrt][adult_id] *= ratio_scalar;
				}
			}

			/* Reset the temporary storage array */
			tempINVpopratio[sp][i][updatespawn_id] = 0;
			tempINVpopratio[sp][i][updateage_id]= 0;
			tempINVpopratio[sp][i][spawnbiom_id] = 0;
			tempINVpopratio[sp][i][newadult_id] = 0;
			tempINVpopratio[sp][i][oldj_id] = 0;
			tempINVpopratio[sp][i][olda_id] = 0;
			tempINVpopratio[sp][i][adbiom_id] = 0;
			tempINVpopratio[sp][i][juvbiom_id] = 0;

		}

		/* Do a final rescaling to make sure proportions in each cohort sum to one */
		if(done_something){
			jtotsum = 0;
			atotsum = 0;
			for(i=0; i<bm->K_num_invcohorts; i++){
				jtotsum += INVpopratio[sp][i][juv_id];
				atotsum += INVpopratio[sp][i][adult_id];

			}

			if(jtotsum != 1.0){
				for(i=0; i<bm->K_num_invcohorts; i++){
					INVpopratio[sp][i][juv_id] /= (jtotsum + small_num);
				}
			}

			if(atotsum != 1.0){
				for(i=0; i<bm->K_num_invcohorts; i++){
					INVpopratio[sp][i][adult_id] /= (atotsum + small_num);
				}
			}


			/*
			if(do_debug){
				fprintf(llogfp,"Time: %e, %s end chrt: %d, jpopratio: %e, apopratio: %e\n",
					bm->dayt, bm->spNAME[species], i, INVpopratio[sp][i][juv_id], INVpopratio[sp][i][adult_id]);
			}
			*/
		}
	}

	/* Updating starting biomass for age structured invertebrate pools here */
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if((FunctGroupArray[sp].isVertebrate == FALSE) && (FunctGroupArray[sp].groupType == AGE_STRUCTURED_BIOMASS)){
			bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
			bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
			bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
			bm->calcNstartPerPred[sp][hist_id] = bm->calcNstartPerPred[sp][expect_id];
			bm->calcMnum[sp][expect_id] = 0;
			bm->calcFnum[sp][expect_id] = 0;
			bm->SP_prms[sp][calcupdate_date_id] = bm->dayt;

			for(pred=0; pred < bm->K_num_tot_sp; pred++){
				bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				bm->calcMnumPerPred[sp][pred][expect_id] = 0;
			}

			/* Calculate total biomass  - note want biomass as we are dealing with the biomass pool groups. */
			biomass = 0;
	        for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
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
			    for (ij=0; ij<bm->nbox; ij++) {
					// Loop through each pelagic layer
					for (k=0; k<bm->boxes[ij].nz; k++) {
		               biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];
		               chrt_biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];
					}
					// Loop through each sediment layer
 	                for(k=0; k<bm->boxes[ij].sm.nz; k++){
						biomass +=  bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];
						chrt_biomass += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];
					}
					// Loop over epibenthic layer
 	                if(FunctGroupArray[sp].habitatCoeffs[EPIFAUNA] > 0) {
 	                	biomass +=  bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
 	                	chrt_biomass += bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
 	                }
				}
	            bm->calcTrackedMort[sp][n][0][start_id] += chrt_biomass;

	        }
			bm->calcNstart[sp][expect_id] = biomass;
			bm->calcNstartPerPred[sp][expect_id] = biomass;

		}
	}

	return;
}

/**************************************************************************//**
 *	\brief Check for spawning groups - so can set spawn_now_id, which has feeding
 *	and fishing implications due to changed behaviour during spawning period
 *	and spawning season closures
 *
 *	Currently really only done for Cephalopods (CEP), Prawns (PWN) and Vertebrates
 *
 *****************************************************************************/
void Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp)
{
	int sp_spawn_period = 0, sp_spawn_now = 0, wrap_spawn = 0, sp_spawn_start = 0, sp_spawn_end = 0, sp = 0,
		seperate_sp = 0, spawnchrt = 0, spawnguild = 0, kij = 0;

	/* Vertebrates */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if((int)bm->SP_prms[sp][flag_id]){
			sp_spawn_period = (int)(bm->SP_prms[sp][spawn_period_id]);

			sp_spawn_now = 0;
			wrap_spawn = 0;
			sp_spawn_start = Spawn_Now[sp];
			sp_spawn_end = sp_spawn_start + sp_spawn_period;

			if(sp_spawn_end > 364){
				sp_spawn_end -= 364;
				wrap_spawn = 1;
			}

			if(!wrap_spawn && ((bm->TofY >= sp_spawn_start) && (bm->TofY <= sp_spawn_end))){
				sp_spawn_now = 1;
			}

			if(wrap_spawn && ((bm->TofY >= sp_spawn_start) || (bm->TofY <= sp_spawn_end))){
				sp_spawn_now = 1;
			}

			bm->SP_prms[sp][spawn_now_id] = sp_spawn_now;
		}else{
			bm->SP_prms[sp][spawn_now_id] = 0;
		}
	}

	/* Cephalopods */
	sp = CEPguild_id;
	if((int)bm->SP_prms[sp][flag_id]){
		seperate_sp = (int)(bm->SP_prms[sp][flagseperate_id]);
		sp_spawn_period = (int)(bm->SP_prms[sp][spawn_period_id]);
		spawnchrt = 0;
		spawnguild = CEPspawn_id;

		sp_spawn_now = 0;
		if(!seperate_sp){
			for(kij=0; kij<bm->K_num_invcohorts; kij++){
				wrap_spawn = 0;
				sp_spawn_start = Inv_Spawn_Now[CEPspawn_id][kij];
				sp_spawn_end = sp_spawn_start + sp_spawn_period;
				if(sp_spawn_end > 364){
					sp_spawn_end -= 364;
					wrap_spawn = 1;
				}

				if(!wrap_spawn && ((bm->TofY > sp_spawn_start) && (bm->TofY <= sp_spawn_end))){
					sp_spawn_now = 1;
					spawnchrt = kij;
				}

				if(wrap_spawn && ((bm->TofY > sp_spawn_start) || (bm->TofY <= sp_spawn_end))){
					sp_spawn_now = 1;
					spawnchrt = kij;
				}
			}
		}
		bm->SP_prms[sp][spawn_now_id] = sp_spawn_now;
	}else{
		bm->SP_prms[sp][spawn_now_id] = 0;
	}

	/* Prawns */
	sp = PWNguild_id;
	if((int)bm->SP_prms[sp][flag_id]){
		seperate_sp = (int)(bm->SP_prms[sp][flagseperate_id]);
		sp_spawn_period = (int)(bm->SP_prms[sp][spawn_period_id]);
		spawnchrt = 0;
		spawnguild = PWNspawn_id;

		sp_spawn_now = 0;
		if(!seperate_sp){
			for(kij=0; kij<bm->K_num_invcohorts; kij++){
				wrap_spawn = 0;
				sp_spawn_start = Inv_Spawn_Now[PWNspawn_id][kij];
				sp_spawn_end = sp_spawn_start + sp_spawn_period;
				if(sp_spawn_end > 364){
					sp_spawn_end -= 364;
					wrap_spawn = 1;
				}

				if(!wrap_spawn && ((bm->TofY > sp_spawn_start) && (bm->TofY <= sp_spawn_end))){
					sp_spawn_now = 1;
					spawnchrt = kij;
				}

				if(wrap_spawn && ((bm->TofY > sp_spawn_start) || (bm->TofY <= sp_spawn_end))){
					sp_spawn_now = 1;
					spawnchrt = kij;
				}
			}
		}
		bm->SP_prms[sp][spawn_now_id] = sp_spawn_now;
	}else{
		bm->SP_prms[sp][spawn_now_id] = 0;
	}

	return;
}

/******** HELPER ROUTINES ************************************************************

These general routines are used by all the modules, mainly to do with feeding
or are other helper routines.
**/

/**************************************************************************//**
 *	\brief Michaelis-Menten Kinetics
 *
 *****************************************************************************/
double MichMent(double x, double m)
{
	double result_MM = 0;

	if( x > 0.0 )
		if( m > 0.0 )
			result_MM = x / ( m + x );
		else
			result_MM = 1.0;
	else
		result_MM = 0.0;

	return( result_MM );
}


/**************************************************************************//**
 *	\brief random number from lognormal distribution
 *
 *****************************************************************************/
double logx_result(double mu, double sigma)
{
	double x_b = 0, result = 0, step_a = 0, step_b = 0, step_c = 0;

	x_b = drandom(0.0, 1.0);
	step_a = 1.0/(x_b*sigma*sqrt(2.0*3.141592654));
	step_b = (log(x_b) - mu) * (log(x_b) - mu);
	step_c = 2.0 * sigma * sigma;
	result = step_a * exp( - step_b / step_c );

	return( result );

}

/**************************************************************************//**
 *	\brief lognormal distribution
 *
 *****************************************************************************/
double lognorm_distrib(double mu, double sigma, double x_b)
{
	double result = 0, step_a = 0, step_b = 0, step_c = 0;

	step_a = 1.0/(sigma*sqrt(2.0*3.141592654));
	step_b = (log(x_b) - mu) * (log(x_b) - mu);
	step_c = 2.0 * sigma * sigma;
	result = step_a * exp( - step_b / step_c );

	return( result );

}

/**************************************************************************//**
 *	\brief Biophysical activity in the sediment
 *
 *****************************************************************************/
void Irrig_and_Turb(MSEBoxModel *bm, double *Irrig, double *Turb)
{
	double Turb_enhance = 0, Irr_enhance = 0;

	/* Must multiply by number in the day as only working it out once now not every iteration */

	Turb_enhance = 1.0 + K_MAX_TUR*MichMent(Turbatn_contribs*bm->dt, K_TUR);
	*Turb = (*Turb + Turb_enhance) / 2.0;

	Irr_enhance = K_MIN_IRR + K_MAX_IRR*MichMent(Irrig_contribs*bm->dt, K_IRR);
	*Irrig = (*Irrig + Irr_enhance) / 2.0;

	return;
}


/***************************************************************************//*
 *
 * \brief Function used to update the catch and discard arrays.
 *
 *
 * ***************************************************************************/
void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, int maxdeep, int totaldeep,
        int nz, double tracerValue, double *dead, double *globalDead, double divideValue, double multValue)
{
    double tracertoDL;
    double dummy;
    int flagimposecatch, guildcat, flag_sp;
    int nf;

    flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
    guildcat = bm->SPtoCATid[guild];
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);

    if(flag_sp && ((tracerValue > bm->min_pool) || flagimposecatch)){

//        if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
//    		fprintf(llogfp, "updateCatch parameters: sp_id = %d, cohort = %d, divideValue = %.20e, multValue = %.20e\n",
//    			guild ,cohort, divideValue, multValue);
//    	}

        Fishing_And_Bycatch(bm, llogfp, guild, cohort, tracerValue, 0.0, 1.0, bm->FishingResults,
            &dummy, &tracertoDL, maxdeep, totaldeep, nz);

        *dead = 0.0;
        for(nf=0; nf<bm->K_num_fisheries; nf++){
            if(nf != recfish_id){
                bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id];

            } else {
                bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id];
            }

            bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id];

            if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
                fprintf(llogfp, "bm->FishingResults[nf][Catch_result_id] = %e\n", bm->FishingResults[nf][Catch_result_id]);
                fprintf(llogfp, "bm->FishingResults[nf][Discards_result_id] = %e\n", bm->FishingResults[nf][Discards_result_id]);
            }

            *dead += (bm->FishingResults[nf][Catch_result_id] * multValue / (bm->cell_vol * bm->dt));
            *dead += (bm->FishingResults[nf][Discards_result_id]  * multValue / (bm->cell_vol * bm->dt));
        }

        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += tracertoDL / divideValue;
    }
    else {
        *dead = 0.0;
    }

    if(globalDead != NULL){
        *globalDead = *dead;
    }

	bm->calcTrackedMort[guild][cohort][0][ongoingF_id] += (*dead * bm->dt);

//	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
//		fprintf(llogfp, "updateCatch outcomes: sp_id = %d, cohort = %d, FunctGroupArray[guild].processProps[cohort].dead = %.20e\n", guild, cohort, *dead);
//	}

//        if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
//			fprintf(llogfp, "updateCatch outcome: sp_id = %d, cohort = %d, dead = %.20e, globalDeal = %.20e\n",
//					guild, cohort, *dead, *globalDead);
//		}
//    }else{
//		if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
//			fprintf(llogfp, "updateCatch outcome: sp_id = %d, cohort = %d, dead = %.20e, globalDeal = %.20e\n",
//					guild, cohort, *dead, 0);
//		}
//    }
}


void setFStat(MSEBoxModel *bm, double *FstatPool, int fgIndex)
{
    int cohort;
    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
    {
        FstatPool[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] * bm->dt;
        FstatPool[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] * bm->dt;
    }
}

double getAreaHab(MSEBoxModel *bm, int guild, int cohort)
{
    double sp_likeREEF, sp_likeFLAT, sp_likeSOFT;
    double area_hab;

    sp_likeREEF = bm->HABITATlike[guild][cohort][REEFcover_id];
    sp_likeFLAT = bm->HABITATlike[guild][cohort][FLATcover_id];
    sp_likeSOFT = bm->HABITATlike[guild][cohort][SOFTcover_id];

    area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] +
        sp_likeFLAT * area_flat * BED_scale[flat_id] +
        sp_likeSOFT * area_soft * BED_scale[soft_id];

    return area_hab;
}


/**************************************************************************//**
 *	\brief Seagrass model developed by Marie Savina-Rolland 2012
 *
 *****************************************************************************/
void Grow_Macrophytes(MSEBoxModel *bm, FILE *llogfp, int sp_id, int cohort, int micro_case, int lim_case, int macro_producer,
		double sp_biom, double sp_biom_sed, double sp_biom_epi,
		double DINs, double NHs, double NOs, double DIN, double NH, double NO, double Si, double Fe, double IRR,
		double E_sp, double mL_other, double SPmax, double area_hab ) {

	double mL_sp = 0.0, this_biom = 0.0, step1 = 0.0, step2 = 0.0, hI_sp = 0.0, hN_sp = 0.0, hSPACE_sp = 0.0,
			sp_grow = 0.0, uptakeNH = 0.0, uptakeNO = 0.0, this_mum = 0.0;
	double ratio = 1.0;
	double prop_daylight = 1.0;
	double scale_uptake = 1.0;
	double trans = FunctGroupArray[sp_id].invertProps->Ktrans;

	prop_daylight = bm->boxes[bm->current_box].prop_light_time;
	IRR = IRR * prop_daylight;

	/* do some checks of the values we have got */

	switch (cohort ) {
	case main_biomass_id:  /** Above-ground biomass - i.e. Leaves **/
		this_biom = sp_biom;
		mL_sp = bm->SP_prms[sp_id][jmL_id];
		this_mum = FunctGroupArray[sp_id].invertProps->mum;

		// Light limitation (epiphyte shading formulation: Fong and Harwell 94)
		ratio = sp_biom_epi / (sp_biom + small_num);
		step1 = exp(-FunctGroupArray[sp_id].invertProps->Kext * ratio) * IRR;
		step2 = step1 / FunctGroupArray[sp_id].invertProps->KI_L;
		hI_sp = min(step2,1.0);

		// Nutrient limitation
		hN_sp = Nutrient_Lim(bm, lim_case, micro_case, DINs, Si, Fe, FunctGroupArray[sp_id].invertProps->KN, FunctGroupArray[sp_id].invertProps->KS,
				FunctGroupArray[sp_id].invertProps->KF);

		// Space limitation
		//ratio = sp_biom_sed / sp_biom;
		ratio = sp_biom_sed / (sp_biom + small_num);
		hSPACE_sp = (1.0 - exp(-FunctGroupArray[sp_id].invertProps->Ksub * ratio)); //changed (1.0-trans) deleted

		// Growth
		FunctGroupArray[sp_id].processProps[cohort].growth = this_biom * this_mum * hI_sp * hN_sp * hSPACE_sp*(1.0-trans); // changed (1-trans) added

		if(!_finite(hSPACE_sp) || isnan(hSPACE_sp)){
			fprintf(bm->logFile, "sp_biom = %e\n", sp_biom);
			fprintf(bm->logFile, "FunctGroupArray[sp_id].invertProps->Ksub = %e, ratio = %e, trans = %e\n", FunctGroupArray[sp_id].invertProps->Ksub, ratio, trans);
			quit("");
		}
		break;
	case epiphyte_biomass_id:  /** Epiphytes **/
		ratio = sp_biom / (sp_biom_epi + small_num);
		this_biom = sp_biom_epi;
		mL_sp = ( bm->SP_prms[sp_id][mL3_id] + bm->SP_prms[sp_id][jmL_id] );
		this_mum = FunctGroupArray[sp_id].invertProps->mumEpi;

		hI_sp = Light_Lim(bm->flaglight, IRR, FunctGroupArray[sp_id].invertProps->KI, FunctGroupArray[sp_id].invertProps->SP_IRR, prop_daylight);

		// Nutrient limitation
		hN_sp = Nutrient_Lim(bm, lim_case, micro_case, DIN, Si, Fe, FunctGroupArray[sp_id].invertProps->KNepi, FunctGroupArray[sp_id].invertProps->KS,
				FunctGroupArray[sp_id].invertProps->KF);

		// Space limitation (from Bartleson et al)
		// Alternatively (from Plus et al)
		// hSPACE_sp = 1.0 - (FunctGroupArray[sp_id].growth[main_biomass_id]/(FunctGroupArray[sp_id].growth[main_biomass_id]+Ksub));
		hSPACE_sp = 1.0 - exp(-FunctGroupArray[sp_id].invertProps->KsubEpi * ratio);

		// Growth
		FunctGroupArray[sp_id].processProps[cohort].growth = this_biom * this_mum * hI_sp * hN_sp * hSPACE_sp;
		break;
	case below_ground_biomass_id:  /** Below ground biomass - i.e. Roots **/
		this_biom = sp_biom_sed;
		mL_sp = bm->SP_prms[sp_id][mL_id];
		hI_sp = 1.0;  // As not relevant
		hN_sp = 1.0;  // As not relevant

		// Space limitation - the main relevant process other than mortality
		if(sp_biom_sed < FunctGroupArray[sp_id].invertProps->max) {
			hSPACE_sp = (fabs(1.0 - sp_biom_sed / FunctGroupArray[sp_id].invertProps->max)); //changed trans deleted
		}

		/* Growth in the roots is related to growth of leaves - no max growth rate for roots */
		FunctGroupArray[sp_id].processProps[cohort].growth = this_biom * FunctGroupArray[sp_id].processProps[main_biomass_id].growth * hI_sp * hN_sp * hSPACE_sp*trans/(1-trans);
//changed trans added and also divided by (1-trans) because FunctGroupArray[sp_id].processProps[main_biomass_id].growth has this *(1-trans) component that we want to get rid of to calculate the root growth
		break;
	}

	// Growth
	//FunctGroupArray[sp_id].processProps[cohort].growth = this_biom * this_mum * hI_sp * hN_sp * hSPACE_sp;
	sp_grow = FunctGroupArray[sp_id].processProps[cohort].growth;

	if(!_finite(FunctGroupArray[sp_id].processProps[cohort].growth) || isnan(FunctGroupArray[sp_id].processProps[cohort].growth)){
		fprintf(bm->logFile, "cohort = %d, this_biom = %e, this_mum = %e, hI_sp = %e, hN_sp = %e, hSPACE_s p= %e\n", cohort, this_biom, this_mum, hI_sp, hN_sp, hSPACE_sp);

		fprintf(bm->logFile, "FunctGroupArray[sp_id].processProps[cohort].growth = %e\n", FunctGroupArray[sp_id].processProps[cohort].growth);

		quit("Seagrass growth is out of control!.");

	}


	// Mortality
	FunctGroupArray[sp_id].processProps[cohort].mortality = mL_sp * this_biom;
	bm->calcTrackedMort[sp_id][cohort][0][ongoingM1_id] += (FunctGroupArray[sp_id].processProps[cohort].mortality * bm->SP_prms[sp_id][Mdt_id]);

	/** Handle total nutrient uptake **/
	if (cohort != epiphyte_biomass_id) {
		/* Calculate sediment nutrient uptake - sediment nutrients */
		uptakeNH = sp_grow * (NHs / (FunctGroupArray[sp_id].invertProps->KN + NHs)) * ((FunctGroupArray[sp_id].invertProps->KN + DINs) / DINs);
		uptakeNO = sp_grow * (NOs / (FunctGroupArray[sp_id].invertProps->KN + DINs)) * (FunctGroupArray[sp_id].invertProps->KN
				/ (FunctGroupArray[sp_id].invertProps->KN + NHs)) * (1.0 + FunctGroupArray[sp_id].invertProps->KN / DINs);

		/* Cap nutrient uptake to what is available */
		scale_uptake = 1.0;
		if (uptakeNH > NHs)
			scale_uptake = NHs / uptakeNH;
		if (uptakeNO > NOs)
			scale_uptake = max(scale_uptake, NOs / uptakeNO);

	} else {
		/* Calculate nutrient uptake - water column nutrients */
		uptakeNH = sp_grow * (NH / (FunctGroupArray[sp_id].invertProps->KN + NH)) * ((FunctGroupArray[sp_id].invertProps->KN + DIN) / DIN);
		uptakeNO = sp_grow * (NO / (FunctGroupArray[sp_id].invertProps->KN + DIN)) * (FunctGroupArray[sp_id].invertProps->KN
				/ (FunctGroupArray[sp_id].invertProps->KN + NH)) * (1.0 + FunctGroupArray[sp_id].invertProps->KN / DIN);

		/* Cap nutrient uptake to what is available */
		scale_uptake = 1.0;
		if (uptakeNH > NH)
			scale_uptake = NH / uptakeNH;
		if (uptakeNO > NO)
			scale_uptake = max(scale_uptake, NO / uptakeNO);

	}
	/* Assign uptake */
	FunctGroupArray[sp_id].invertProps->uptakeNH = uptakeNH * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeNO = uptakeNO * scale_uptake;


	return;
}

/**************************************************************************//**
 *	\brief Tracker for avgTcorr so can calibrate climate runs
 *
 *****************************************************************************/
void TrackTcorr(MSEBoxModel *bm, FILE *llogfp, int guild) {

	bm->SP_prms[guild][avgTcorr_id] += (FunctGroupArray[guild].Tcorr * FunctGroupArray[guild].pHCorr);
	bm->SP_prms[guild][avgTemp_id] += H2Otemp;
	bm->SP_prms[guild][num_dyn_cells_id] += 1.0;

	return;
}
