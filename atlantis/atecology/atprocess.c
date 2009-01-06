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
 *	\brief Nutrient Limitation
 *
 *****************************************************************************/
FPTYPE Nutrient_Lim(int nut_case, int micro_case, FPTYPE amt_din, FPTYPE amt_si, FPTYPE amt_fe,
					FPTYPE KN_sp, FPTYPE KS_sp, FPTYPE KF_sp)
{
	FPTYPE hN = 0, xx = 0;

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
FPTYPE Light_Lim(int light_case, FPTYPE amt_irr, FPTYPE KI_sp, FPTYPE opt_irr)
{

	FPTYPE hI = 0;
	switch(light_case)
	{
	case irr_adapt_off:
		hI = min(amt_irr/KI_sp, 1.0);
		break;
	case irr_adapt_on:
		hI = min(amt_irr/(KI_sp*amt_irr/opt_irr), 1.0);
		break;
	default:
		quit("No such light_case defined (%d) - value must be between 0 and 1 currently\n", light_case);
		break;
	}

	return(hI);
}

/**
 * Calculate the actual biomass that can be eaten of each group by this species/cohort.
 * Also calculates how much of the prey available is plant, living, ref detritus and lab detritus.
 *
 *
 */
void getPreyAvail(MSEBoxModel *bm, FILE *llogfp, int predatorGuildID, int cohort, int preyGuildID, int sppred_id,
		FPTYPE **spPREYinfo, FPTYPE *plant_prey, FPTYPE *living_prey, FPTYPE *living_prey_sq, FPTYPE *refdet, FPTYPE *labdet)
{
	int habitat;
	FPTYPE prey_eat, prey_active, prey_avail;

	for(habitat = wc_id; habitat <= epi_id; habitat++){

		/* for invertebrates and detritus need to include availability term */
		prey_active = FunctGroupArray[preyGuildID].speciesParams[flag_id];

		if(FunctGroupArray[preyGuildID].invert_type == LAB_DET || FunctGroupArray[preyGuildID].invert_type == REF_DET)
			prey_active = 1;

		/* get general prey availabilty term */
		if(FunctGroupArray[predatorGuildID].groupType == AGE_STRUCTURED_BIOMASS)
			prey_avail =  FunctGroupArray[predatorGuildID].pSPEat[cohort][preyGuildID][habitat];
		else
			prey_avail =  FunctGroupArray[predatorGuildID].pSPEat[0][preyGuildID][habitat];

//		if(preyGuildID == CEPguild_id && habitat == WC)
//			fprintf(llogfp, "prey_avail = %e\n", prey_avail);

		/* don't do bacteria here as handled elsewhere */
		if(FunctGroupArray[preyGuildID].invert_type == PL_BACT || FunctGroupArray[preyGuildID].invert_type == SED_BACT){
			prey_avail = 0.0;
		}

		/* get vertebrate age structured prey availability terms */
		if(sppred_id && (FunctGroupArray[preyGuildID].invert_type == LG_ZOO
							|| FunctGroupArray[preyGuildID].invert_type == SM_ZOO
							|| FunctGroupArray[preyGuildID].invert_type == LG_INF
							|| FunctGroupArray[preyGuildID].invert_type == SED_EP_FF
							|| FunctGroupArray[preyGuildID].invert_type == SED_EP_OTHER
							|| FunctGroupArray[preyGuildID].invert_type == MOB_EP_OTHER
						)){
	//	if(sppred_id){
			/* Only use ontogenetic shift if possible link identified in general array */
			if(prey_avail > 0)
				prey_avail = bm->pSPageeat[predatorGuildID][cohort][preyGuildID];
		}

		/* determine biomass available */
		prey_eat = spPREYinfo[preyGuildID][habitat] * prey_avail * prey_active;
		EATINGinfo[preyGuildID][habitat] = prey_eat;

//		if(preyGuildID == CEPguild_id && habitat == WC)
//			fprintf(llogfp, "prey_avail = %e, prey_eat = %e\n", prey_avail, prey_eat);

		/**/
		if(_isnan(EATINGinfo[preyGuildID][habitat])){
			fprintf(llogfp, "pred: %s, chrt: %d, prey: %s, EATINGinfo: %e, spPREYinfo: %e, prey_avail: %e, prey_active: %e, prey_eat: %e\n",
				bm->spNAME[predatorGuildID], cohort, bm->spNAME[preyGuildID], EATINGinfo[preyGuildID][habitat], spPREYinfo[preyGuildID][habitat], prey_avail, prey_active, prey_eat);
		}

		/* Check on the type of prey to work out if its plant/living etc */
		switch(FunctGroupArray[preyGuildID].invert_type){
			case LG_PHY:
			case SM_PHY:
				*plant_prey += EATINGinfo[preyGuildID][habitat];
				break;
			case PHYTOBEN:
				*plant_prey += EATINGinfo[preyGuildID][habitat];
				break;
			case LAB_DET:
				if(preyGuildID == DCguild_id){
					*living_prey +=  EATINGinfo[preyGuildID][habitat];
					*living_prey_sq +=  EATINGinfo[preyGuildID][habitat] * EATINGinfo[preyGuildID][habitat];
				}
				else{
					 *labdet += EATINGinfo[preyGuildID][habitat];
				}
				break;
			case REF_DET:
				*refdet += EATINGinfo[preyGuildID][habitat];
				break;
			default: /* All the rest */
				*living_prey += EATINGinfo[preyGuildID][habitat];
				*living_prey_sq += (EATINGinfo[preyGuildID][habitat] * EATINGinfo[preyGuildID][habitat]);

		}
		//fprintf(llogfp, "living_prey = %.20e\n", *living_prey);
	}

}

/**************************************************************************//**
 * \brief Consumption
 *
 *****************************************************************************/
void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int cohort, FPTYPE sp,
		 FPTYPE C_sp, FPTYPE mum_sp, FPTYPE KL_sp, FPTYPE KU_sp,
		 FPTYPE vl_sp, FPTYPE ht_sp, FPTYPE E1_sp, FPTYPE E2_sp, FPTYPE EDL_sp,
		 FPTYPE EDR_sp, FPTYPE KDEP_sp, int sp_feed_while_spawn, int sp_spawn_now,
		 FPTYPE chrt_mat, FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo)

{
	int preyID;
	int i = 0, sppred_id = 0;
    int habitat;
	FPTYPE living_prey = 0, tot_prey = 0, living_prey_sq = 0, tot_prey_sq = 0, labdet = 0, refdet = 0,
			CLEAR = 0, step1 = 0, plant_prey = 0, /*prey_avail = 0, prey_active = 0, */graze_live = 0;//, prey_eat = 0;

	int displayGuild = sp_id;

	if(sp_id == PWNguild_id && cohort == juv_id)
	   displayGuild = jPWNguild_id;

	if(sp_id == CEPguild_id && cohort == juv_id)
		displayGuild = jCEPguild_id;


	 if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "EAT parameters: flagcase = %d, sp_id = %d, cohort = %d, sp = %.10e, C_sp = %.10e, mum_sp = %.10e, KL_sp = %.10e, KU_sp = %.10e, vl_sp = %.10e, ht_sp = %.10e, E1_sp = %.10e, E2_sp = %.10e, EDL_sp = %.10e, EDR_sp = %.10e, KDEP_sp = %.10e, sp_feed_while_spawn = %d,  sp_spawn_now = %d, chrt_mat = %.10e\n",
			flagcase, displayGuild ,cohort, sp,C_sp,mum_sp,KL_sp,KU_sp,vl_sp, ht_sp,E1_sp, E2_sp, EDL_sp,
			EDR_sp, KDEP_sp, sp_feed_while_spawn, sp_spawn_now , chrt_mat);
	}
	/* Initialise grazing terms and determine available biomass of each prey item */
	living_prey = 0.0;
	living_prey_sq = 0.0;
	plant_prey = 0.0;
	labdet = 0.0;
	refdet = 0.0;
	graze_live = 0.0;

	if(!sp_feed_while_spawn && sp_spawn_now){
		if(chrt_mat < 1.0){
			/* Adjust biomass down according to proportion of the population currently spawning */
			sp *= (1.0 - chrt_mat);
		} else if(chrt_mat == 1.0){

			for(i = 0; i < bm->K_num_tot_sp; i++){
				spGRAZEinfo[i][wc_id] = 0.0;
				spGRAZEinfo[i][sed_id] = 0.0;
				spGRAZEinfo[i][epi_id] = 0.0;
			}
            FunctGroupArray[sp_id].processProps[cohort].CLEAR = 0.0;
            FunctGroupArray[sp_id].processProps[cohort].GrazeLive = 0.0;

			return;
		} else
			quit("Can't have more than 100% of the population of %s spawning, cohort = %d\n", bm->spNAME[sp_id], cohort);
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

	fprintf(llogfp, "sppred_id = %d\n", sppred_id);


    for(i = 0; i < bm->K_num_tot_sp; i++){
    	preyID = groupEatOrder[i];
        if(FunctGroupArray[preyID].isPrey == TRUE){
        	for(habitat = wc_id; habitat <= epi_id; habitat++)
        		spGRAZEinfo[preyID][habitat] = 0.0;

        	/* Calculate how much of each possible prey biomass is actually available for consumption by this group/cohort
        	 * The results of these calculations are stored in the EATINGinfo array.
           	 */
        	getPreyAvail(bm, llogfp, sp_id, cohort, preyID, sppred_id, spPREYinfo,
        			&plant_prey, &living_prey, &living_prey_sq, &refdet,&labdet);

        	//fprintf(llogfp, "prey = %s, living_prey = %.20e\n", FunctGroupArray[preyID].groupCode, living_prey);

        }
    }

    /*
	 * Now do availcatch_id and availfish_id.
	 */
	 EATINGinfo[availfish_id][wc_id] = spPREYinfo[availfish_id][wc_id];
	 living_prey += EATINGinfo[availfish_id][wc_id];
	 living_prey_sq += EATINGinfo[availfish_id][wc_id] * EATINGinfo[availfish_id][wc_id];

	// fprintf(llogfp, "living_prey = %.20e\n", living_prey);

	 EATINGinfo[availcatch_id][wc_id] = spPREYinfo[availcatch_id][wc_id];
	 living_prey += EATINGinfo[availcatch_id][wc_id];
	 living_prey_sq += EATINGinfo[availcatch_id][wc_id]  * EATINGinfo[availcatch_id][wc_id];

	 fprintf(llogfp, "living_prey = %.20e\n", living_prey);
	 fprintf(llogfp, "living_prey = %.20e, plant_prey = %.20e, labdet = %.20e, refdet = %.20e\n", living_prey, plant_prey, labdet, refdet);


	tot_prey = living_prey + plant_prey + labdet + refdet + small;
	tot_prey_sq = living_prey_sq + (plant_prey * plant_prey)
		+ (labdet * labdet) + (refdet * refdet);

	switch(flagcase)
	{
	case eat_holling2:
		/* Calculate the clearance rate */
   		CLEAR  = sp * C_sp / (1.0 + (living_prey * E1_sp + plant_prey * E2_sp
			+ labdet * EDL_sp + refdet * EDR_sp) * C_sp / mum_sp);

   		fprintf(llogfp, "CLEAR = %.20e\n",CLEAR);

   		if(CLEAR < 0.0) CLEAR = 0.0;

        /* calculate the biomass actually eaten of each prey group */
		for(i = 0; i < bm->K_num_tot_sp; i++){
			for(habitat = wc_id; habitat <= epi_id; habitat++){
				if(FunctGroupArray[i].isPrey == TRUE){
					spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR;
				}
			}
		}

		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR;
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR;

        FunctGroupArray[sp_id].processProps[cohort].CLEAR = CLEAR;
		break;

	case eat_holling1:
		if((C_sp * tot_prey) > (mum_sp / E1_sp)) {
			CLEAR = sp * mum_sp / E1_sp;

			if(CLEAR < 0.0) CLEAR = 0.0;

            /* calculate the amount actually eaten of each prey group */
			for(i = 0; i < bm->K_num_tot_sp; i++){
				for(habitat = wc_id; habitat <= epi_id; habitat++){
					if(FunctGroupArray[i].isPrey == TRUE){
						spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR/ tot_prey;
					}
				}
			}
            spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR/ tot_prey;
            spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR/ tot_prey;

		} else {
			CLEAR = C_sp * sp;

			if(CLEAR < 0.0) CLEAR = 0.0;

			for(i = 0; i < bm->K_num_tot_sp; i++){
				if(FunctGroupArray[i].isPrey == TRUE){
                   	for(habitat = wc_id; habitat <= epi_id; habitat++){
                        spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR;
                    }
                }
			}
			spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR;
			spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR;

		}

        FunctGroupArray[sp_id].processProps[cohort].CLEAR = CLEAR;

		break;
	case eat_holling3:
		CLEAR  = sp * C_sp / (1.0 + (living_prey_sq * E1_sp + plant_prey * plant_prey *E2_sp
			+ labdet * labdet * EDL_sp + refdet * refdet * EDR_sp) * C_sp / mum_sp);

		if(CLEAR < 0.0) CLEAR = 0.0;

		for(i = 0; i < bm->K_num_tot_sp; i++){
			if(FunctGroupArray[i].isPrey == TRUE){
				for(habitat = wc_id; habitat <= epi_id; habitat++){
                    spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * EATINGinfo[i][habitat] * CLEAR;
                }
            }
        }
		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * EATINGinfo[availfish_id][wc_id] * CLEAR;
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * EATINGinfo[availcatch_id][wc_id] * CLEAR;


        FunctGroupArray[sp_id].processProps[cohort].CLEAR = CLEAR;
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

		for(i = 0; i < bm->K_num_tot_sp; i++){
			if(FunctGroupArray[i].isPrey == TRUE){
            	 for(habitat = wc_id; habitat <= epi_id; habitat++){
                    FEEDinfo[i][habitat] = EATINGinfo[i][habitat] * MichMent(EATINGinfo[i][habitat], KL_sp);
                    step1 += FEEDinfo[i][habitat];
                }
            }
        }

		FEEDinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * MichMent(EATINGinfo[availfish_id][wc_id], KL_sp);
		step1 += FEEDinfo[availfish_id][wc_id];

		FEEDinfo[availcatch_id][habitat] = EATINGinfo[availcatch_id][wc_id] * MichMent(EATINGinfo[availcatch_id][wc_id], KL_sp);
		step1 += FEEDinfo[availcatch_id][wc_id];

		CLEAR  = sp * C_sp / (step1 + KU_sp);

		if(CLEAR < 0.0) CLEAR = 0.0;

		for(i = 0; i < bm->K_num_tot_sp; i++){
			if(FunctGroupArray[i].isPrey == TRUE){
				for(habitat = wc_id; habitat <= epi_id; habitat++){
                    spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR * mum_sp * FEEDinfo[i][habitat];
                }
            }
		}
		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR * mum_sp * FEEDinfo[availfish_id][wc_id];
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR * mum_sp * FEEDinfo[availcatch_id][wc_id];

        FunctGroupArray[sp_id].processProps[cohort].CLEAR = CLEAR;
		break;
	case eat_holling3size:
		CLEAR = sp * vl_sp * tot_prey / ( 1.0 + vl_sp * ht_sp);

		if(CLEAR < 0.0) CLEAR = 0.0;

         /* calculate the amount actually eaten of each prey group */

		for(i = 0; i < bm->K_num_tot_sp; i++){
			if(FunctGroupArray[i].isPrey == TRUE){
				for(habitat = wc_id; habitat <= epi_id; habitat++){
					spGRAZEinfo[i][habitat] = EATINGinfo[i][habitat] * CLEAR/ tot_prey;
				}
			}
		}
		spGRAZEinfo[availfish_id][wc_id] = EATINGinfo[availfish_id][wc_id] * CLEAR/ tot_prey;
		spGRAZEinfo[availcatch_id][wc_id] = EATINGinfo[availcatch_id][wc_id] * CLEAR/ tot_prey;

        FunctGroupArray[sp_id].processProps[cohort].CLEAR = CLEAR;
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
   for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
		i = groupEatOrder[preyID];

        if(FunctGroupArray[i].isPrey == TRUE){

			if( ((sp_id<CEPguild_id || sp_id>PWNguild_id) ||
					((sp_id == CEPguild_id && cohort == juv_id) || (sp_id == PWNguild_id && cohort == juv_id)))
					&& ((FunctGroupArray[i].invert_type == SED_EP_FF ||
						FunctGroupArray[i].invert_type == SED_EP_OTHER ||
						FunctGroupArray[i].invert_type == MOB_EP_OTHER ||
						FunctGroupArray[i].invert_type == PHYTOBEN) && i != MBguild_id))
						{
							spGRAZEinfo[i][epi_id] *= smLayerThick;
						}
			if((sp_id>CEPguild_id && sp_id<PWNguild_id)){
				spGRAZEinfo[i][wc_id] /= wcLayerThick;
			}

			if((sp_id>CEPguild_id && sp_id<PWNguild_id)){
				spGRAZEinfo[i][sed_id] /= smLayerThick;
			}

            /* Update GrazeLive - units in m-3 */

             /* Add the epibenthic prey to graze_live in m-3 */
            if( i != MBguild_id){
                graze_live += spGRAZEinfo[i][epi_id] / smLayerThick;
            }
            if((FunctGroupArray[i].invert_type != LAB_DET && FunctGroupArray[i].invert_type != REF_DET ) || i == MBguild_id){
                /* Add the wc and sed values */
                graze_live += spGRAZEinfo[i][wc_id];
                graze_live += spGRAZEinfo[i][sed_id];

            }
            /* See if we need to check the diet for this combination */
            for(habitat = wc_id; habitat <= epi_id; habitat++)
                if(spGRAZEinfo[i][habitat] > 0)
                    DIET_check[sp_id][i] = 1;
        }
     }

    /* Now deal with the available catch and fish values - don't need to worry about correcting the units here */
    graze_live += spGRAZEinfo[availfish_id][wc_id];
    graze_live += spGRAZEinfo[availcatch_id][wc_id];


	/**/
	if(!(_finite(graze_live))){
        for(i = 0; i < bm->K_num_tot_sp; i++){
            if(FunctGroupArray[i].isPrey == TRUE){
                for(habitat = wc_id; habitat <= epi_id; habitat++){
                    fprintf(llogfp,"box: %d, pred %s eats %e %s, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %e, CLEAR: %e\n",
                        bm->current_box, bm->spNAME[sp_id], spGRAZEinfo[i][habitat], bm->spNAME[i], wcLayerThick, smLayerThick, EATINGinfo[i][habitat], CLEAR);
                }
            }
        }
        for(habitat = wc_id; habitat <= epi_id; habitat++){
            fprintf(llogfp,"box: %d, pred %s eats %e preyfish, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %e, CLEAR: %e\n",
                bm->current_box, bm->spNAME[sp_id], spGRAZEinfo[i][habitat], wcLayerThick, smLayerThick, EATINGinfo[i][habitat], CLEAR);
        }
    }

    FunctGroupArray[sp_id].processProps[cohort].GrazeLive = graze_live;
    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Eat outcomes: sp_id = %d, spGRAZEinfo[availfish_id][wc_id] = %.20e, spGRAZEinfo[availcatch_id][wc_id] = %.20e, GrazeLive = %.20e, CLEAR = %.20e\n", displayGuild, spGRAZEinfo[availfish_id][wc_id], spGRAZEinfo[availcatch_id][wc_id], FunctGroupArray[sp_id].processProps[cohort].GrazeLive, FunctGroupArray[sp_id].processProps[cohort].CLEAR);
    }
	return;

}

/**************************************************************************//**
 *	\brief Invertebrate metabolic, consumption and waste processes
 *
 *****************************************************************************/
void Invert_Activities(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, FPTYPE SP, FPTYPE E_SP,
					   FPTYPE EDL_SP, FPTYPE EDR_SP, FPTYPE bact_DL, FPTYPE bact_DR,
					   FPTYPE sedbact_DL, FPTYPE sedbact_DR, FPTYPE PB_scale, FPTYPE BB_scale,
					   FPTYPE mL_other, FPTYPE FDL_SP,
					   FPTYPE DL, FPTYPE DR, FPTYPE DLsed, FPTYPE DRsed, FPTYPE **spPREYinfo,
					   FPTYPE **spGRAZEinfo, FPTYPE KDEP_sp)
{
	FPTYPE SPmort = 0, SPmortNH = 0, SPgrazePB = 0, SPgrazeBB = 0, SPgrazeDR = 0, SPgrazeDL = 0, SPprodnDET = 0;
	FPTYPE mL_SP = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id] + mL_other;
	FPTYPE mQ_SP = FunctGroupArray[guild].cohortSpeciesParams[cohort][mQ_id];
	FPTYPE FDM_SP = FunctGroupArray[guild].speciesParams[FDMort_id];
	FPTYPE FDG_SP = FunctGroupArray[guild].speciesParams[FDG_id];
	FPTYPE FDGDL_SP = FunctGroupArray[guild].speciesParams[FDGDL_id];
	FPTYPE FDGDR_SP = FunctGroupArray[guild].speciesParams[FDGDR_id];

    int habitat, i, displayGuild = guild;

    if(guild == PWNguild_id && cohort == juv_id)
            displayGuild = jPWNguild_id;

	  if(guild == CEPguild_id && cohort == juv_id)
		displayGuild = jCEPguild_id;


	 if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "Invert_Activities, sp_id = %d, sp = %.20e, E_SP = %.20e, EDL_SP = %.20e, EDR_SP = %.20e, bact_DL = %.20e, bact_DR = %.20e, sedbact_DL = %.20e, sedbact_DR = %.20e, PB_scale = %.20e, BB_scale = %.20e, mL_other = %.20e, SPgrazeLive = %.20e, FDL_SP = %.20e, DL = %.20e, DR = %.20e, DLsed = %.20e, DRsed = %.20e\n\n ",
					displayGuild, SP, E_SP, EDL_SP, EDR_SP, bact_DL, bact_DR, sedbact_DL, sedbact_DR, PB_scale,BB_scale,
					   mL_other,  FunctGroupArray[guild].processProps[cohort].GrazeLive, FDL_SP,
					   DL, DR, DLsed, DRsed);
	}

    SPgrazeDR = 0.0;
    SPgrazeDL = 0.0;

    for(habitat = wc_id; habitat <= epi_id; habitat++){
	   SPgrazeDR += spGRAZEinfo[DRguild_id][habitat];
       SPgrazeDL += spGRAZEinfo[DLguild_id][habitat];
    }

    /* Start with grazing on bacteria - in m-3 */
	SPgrazePB = (spGRAZEinfo[DLguild_id][wc_id] * bact_DL / (DL + small)
		+ spGRAZEinfo[DRguild_id][wc_id] * bact_DR / (DR + small)) * PB_scale;


	SPgrazeBB = (spGRAZEinfo[DLguild_id][sed_id] * sedbact_DL / (DLsed + small)
		+ spGRAZEinfo[DRguild_id][sed_id] * sedbact_DR / (DRsed + small)) * BB_scale;


	FunctGroupArray[guild].processProps[cohort].GrazeLive += SPgrazePB + SPgrazeBB;

	/* Do mortality */
	SPmort = (mL_SP + mQ_SP * SP) * SP;
    FunctGroupArray[guild].processProps[cohort].mortality = SPmort;

	/* If epibenthos need to get in m-3 for the rest of detritus and NH release calculations */
    if(FunctGroupArray[guild].invert_type == SED_EP_FF){
        SPmortNH = SPmort / wcLayerThick;
        SPmort /= smLayerThick;
    }
    else if(FunctGroupArray[guild].invert_type == SED_EP_OTHER ||  FunctGroupArray[guild].invert_type == MOB_EP_OTHER){
        SPmortNH = SPmort / smLayerThick;
        SPmort /= smLayerThick;
    }
    else{
        SPmortNH = SPmort;
    }

	/* Do detritus production */
	SPprodnDET = FunctGroupArray[guild].processProps[cohort].GrazeLive * (1.0 - E_SP) * FDG_SP + SPgrazeDR * (1.0 - EDR_SP) * FDGDR_SP
		+ SPgrazeDL * (1.0 - EDL_SP) * FDGDL_SP + SPmort * FDM_SP;

	/* Return the final growth, waste etc values */
    for(habitat = wc_id; habitat <= epi_id; habitat++){
        for(i = 0; i < bm->K_num_tot_sp; i++){
            if(FunctGroupArray[i].invert_type == PL_BACT)
                spGRAZEinfo[i][habitat] = SPgrazePB;
            if(FunctGroupArray[i].invert_type == SED_BACT)
                spGRAZEinfo[i][habitat] = SPgrazeBB;
        }
    }

	FunctGroupArray[guild].processProps[cohort].grazing = FunctGroupArray[guild].processProps[cohort].GrazeLive + SPgrazeDR + SPgrazeDL;
	FunctGroupArray[guild].processProps[cohort].growth = E_SP * FunctGroupArray[guild].processProps[cohort].GrazeLive + EDR_SP * SPgrazeDR
		+ EDL_SP * SPgrazeDL;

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
	material produced by small phytoplankton and microzooplankton is very small,
	and should remain in the water column. To correct for this, a larger
	fraction of the losses from microzooplankton are directly recycled as ammonia.
	The other losses which occur from the grazer pool are due to mortality.
	Again, these are partitioned between detritus production and ammonia
	production, with a fraction FDM going to detritus. It follows that:
	**/

	FunctGroupArray[guild].processProps[cohort].releaseNH = SPmortNH * (1.0 - FDM_SP) + FunctGroupArray[guild].processProps[cohort].GrazeLive * (1.0 - E_SP) * (1.0 - FDG_SP)
		+ SPgrazeDR * (1.0 - EDR_SP) * (1.0 - FDGDR_SP) + SPgrazeDL * (1.0 - EDL_SP) * (1.0 - FDGDL_SP);

	FunctGroupArray[guild].processProps[cohort].prodnDL = SPprodnDET * FDL_SP;
	FunctGroupArray[guild].processProps[cohort].prodnDR = SPprodnDET * (1.0 - FDL_SP);


	/* If epibenthos need to set back to m-2 */
    if( FunctGroupArray[guild].invert_type == SED_EP_FF
            || FunctGroupArray[guild].invert_type == SED_EP_OTHER
            || FunctGroupArray[guild].invert_type == MOB_EP_OTHER)
        FunctGroupArray[guild].processProps[cohort].growth *= smLayerThick;


    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Invert_Activities outcomes: sp_id = %d, SPgrazePB = %.20e, SPgrazeBB = %.20e, GrazeLive = %.20e, mortality = %.20e, grazing = %.20e, growth = %.20e, releaseNH = %.20e, prodnDL = %.20e, prodnDR = %.20e\n",
        		displayGuild, SPgrazePB, SPgrazeBB, FunctGroupArray[guild].processProps[cohort].GrazeLive,  FunctGroupArray[guild].processProps[cohort].mortality,
        FunctGroupArray[guild].processProps[cohort].grazing, FunctGroupArray[guild].processProps[cohort].growth, FunctGroupArray[guild].processProps[cohort].releaseNH,
        FunctGroupArray[guild].processProps[cohort].prodnDL, FunctGroupArray[guild].processProps[cohort].prodnDR);
    }

	return;
}

/**************************************************************************//**
 *	\brief Primary productivity
 *
 *****************************************************************************/
void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case,
						int macro_producer, FPTYPE sp, FPTYPE DIN, FPTYPE NH, FPTYPE NO,
						FPTYPE Si, FPTYPE Fe, FPTYPE IRR, FPTYPE E_sp,
						FPTYPE mL_other, FPTYPE SPmax, FPTYPE area_hab)

{
	FPTYPE hN_sp = 0, hI_sp = 0, sp_grow = 0, scale_uptake = 0, uptakeNH = 0, uptakeNO = 0, uptakeSi = 0, uptakeFe = 0;
	FPTYPE mL_sp = FunctGroupArray[sp_id].cohortSpeciesParams[0][mL_id] + mL_other;

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "Primary_Production parameters: sp_id = %d, micro_case = %d, lim_case = %d, macro_producer = %d, sp = %e, DIN = %e, NH = %e, NO = %e, Si = %e, Fe = %e, KN_sp = %e, KS_sp = %e, KF_sp = %e, IRR = %e, KI_sp = %e, OPT_IRR_sp = %e, mum_sp = %e, E_sp = %e, KLYS_sp = %e, mL_other = %e, SPmax = %e, area_hab = %e\n",
			sp_id, micro_case, lim_case,
					 macro_producer, sp, DIN, NH, NO, Si, Fe, FunctGroupArray[sp_id].invertProps->KN, FunctGroupArray[sp_id].invertProps->KS, FunctGroupArray[sp_id].invertProps->KF,
					 IRR, FunctGroupArray[sp_id].invertProps->KI, FunctGroupArray[sp_id].invertProps->SP_IRR, FunctGroupArray[sp_id].processProps[0].mum, E_sp, FunctGroupArray[sp_id].invertProps->KLYS, mL_other, SPmax, area_hab);
	}

	/* Calculate limitation factors */
	hN_sp = Nutrient_Lim(lim_case, micro_case, DIN, Si, Fe, FunctGroupArray[sp_id].invertProps->KN, FunctGroupArray[sp_id].invertProps->KS, FunctGroupArray[sp_id].invertProps->KF);
	FunctGroupArray[sp_id].invertProps->hN = hN_sp;

	hI_sp = Light_Lim(bm->flaglight, IRR, FunctGroupArray[sp_id].invertProps->KI, FunctGroupArray[sp_id].invertProps->SP_IRR);

	/* Calculate resulting growth */
	if(!macro_producer)
		sp_grow = sp * FunctGroupArray[sp_id].processProps[0].mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale;
	else
		sp_grow = sp * FunctGroupArray[sp_id].processProps[0].mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale * min(1.0,max(0.0,(1.0 - sp / (SPmax * area_hab + small))));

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
	FunctGroupArray[sp_id].invertProps->uptakeNH = uptakeNH * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeNO = uptakeNO * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeSi = uptakeSi * scale_uptake;
	FunctGroupArray[sp_id].invertProps->uptakeFe = uptakeFe * scale_uptake;

	/* Calculate mortality and lysis */
    FunctGroupArray[sp_id].processProps[0].mortality = mL_sp * sp;
	FunctGroupArray[sp_id].processProps[0].lysis = FunctGroupArray[sp_id].invertProps->KLYS * sp / (hN_sp + 0.1);


	/* For dinoflagellates calculate maximum growth rate possible if nutrients non-limiting */
	if(sp_id == DFguild_id)
		//*sp_maxPhagotrophy = sp * (mum_sp / E_sp) * hI_sp * (1.0 - hN_sp);
		FunctGroupArray[sp_id].invertProps->maxPhagotrophy = sp * (FunctGroupArray[sp_id].processProps[0].mum / E_sp) * hI_sp * (1.0 - hN_sp);
	else
		FunctGroupArray[sp_id].invertProps->maxPhagotrophy  = 0.0;

	/**
	if(bm->debug && ((bm->debug > debug_stock) && (sp_id == bm->which_check))){
		fprintf(llogfp,"sp: %s, uptakeNH: %e, uptakeNO: %e, uptakeSi: %e\n",
			bm->spNAME[sp_id], *sp_uptakeNH,  *sp_uptakeNO,  *sp_uptakeSi);
		fprintf(llogfp,"uptakeFE: %e, growth: %e, mort: %e, lysis: %e, scale_uptake: %e\n",
			*sp_uptakeFe, *sp_growth, *sp_mortality, *sp_lysis, scale_uptake);
	}
	**/
    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Primary_Production outcomes: sp_id = %d, growth = %.10e, uptakeNH = %.10e, uptakeNO = %.10e, uptakeSi = %.10e, uptakeFe = %.10e, mortality = %.10e, lysis = %.10e, maxPhagotrophy = %.10e\n",
                 sp_id, FunctGroupArray[sp_id].processProps[0].growth, FunctGroupArray[sp_id].invertProps->uptakeNH, FunctGroupArray[sp_id].invertProps->uptakeNO, FunctGroupArray[sp_id].invertProps->uptakeSi, FunctGroupArray[sp_id].invertProps->uptakeFe,
                 FunctGroupArray[sp_id].processProps[0].mortality,FunctGroupArray[sp_id].processProps[0].lysis, FunctGroupArray[sp_id].invertProps->maxPhagotrophy);

    }

	return;
}



/**************************************************************************//**
 *	\brief Availability of sediment fauna to epibenthos and pelagos
 *
 *****************************************************************************/
void Prey_Avail(MSEBoxModel *bm, FILE *llogfp, int guild, FPTYPE BO, FPTYPE BD, FPTYPE BC, FPTYPE MBsed, FPTYPE DLsed, FPTYPE DRsed,
				FPTYPE DCsed, FPTYPE KDEP_sp, FPTYPE sDLscale, FPTYPE sDRscale, FPTYPE sDCscale,
				FPTYPE **spPREYinfo, FPTYPE *avail_BB, int processType)
{
	FPTYPE avail_BO = 0, avail_BD = 0, avail_BC = 0, avail_MB = 0, avail_DLsed = 0, avail_DRsed = 0, avail_DCsed = 0,
		depth_scalar = 0;

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Prey_Avail parameters: guild = %d, BO = %e, BD = %e, BC = %e, MBsed = %e, DLsed = %e, DRsed = %e, DCsed = %e, KDEP_sp = %e, sDLscale = %e, sDRscale = %e, sDCscale = %e\n",
        guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_sp, sDLscale, sDRscale, sDCscale);

    }

	/* Initialise */
	avail_BO = 1.0;
	avail_BD = 1.0;
	avail_BC = 1.0;
	avail_MB = 1.0;
	avail_DLsed = 1.0;
	avail_DRsed = 1.0;
	avail_DCsed = 1.0;
	depth_scalar = 1.0;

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
		depth_scalar = (O2depth - KDEP_sp)/(O2depth + small);
		*avail_BB = depth_scalar;
		avail_BO = avail_BO * depth_scalar;
		avail_BD = avail_BD * depth_scalar;
		avail_BC = avail_BC * depth_scalar;
		avail_MB = avail_MB * depth_scalar;
	} else
		*avail_BB = 1.0;

	/* Update prey availability */
    spPREYinfo[DLguild_id][sed_id] =  avail_DLsed * sDLscale;
    spPREYinfo[DRguild_id][sed_id] =  avail_DRsed * sDRscale;
    spPREYinfo[DCguild_id][sed_id] =  avail_DCsed * sDCscale;

    spPREYinfo[BOguild_id][sed_id] = avail_BO;
    spPREYinfo[BDguild_id][sed_id] = avail_BD;
    spPREYinfo[BCguild_id][sed_id] = avail_BC;
    spPREYinfo[MBguild_id][sed_id] = avail_MB;

	return;
}
/**************************************************************************//**
 *	\brief Availability in the sediment
 *
 *****************************************************************************/
void Avail(int aerob_case, FPTYPE sp, FPTYPE Depth, FPTYPE *avail_sp)
{
	FPTYPE BotDpth = 0, TopDpth = 0, PercentDpth = 0;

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
FPTYPE Oxygen(int O2_case, FPTYPE oxy, FPTYPE lethal, FPTYPE lim, FPTYPE mD_sp)
{
	FPTYPE hO = 0, xx = 0, mm = 0, effect = 0, hO1 = 0, hO2 = 0;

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
    FPTYPE jCEP = 0, aCEP = 0, juv_sp = 0, ad_sp = 0, biomass_terminal_class = 0, biomass_newly_mature = 0,
        age_mature_adjustment = 0, spawned_biomass = 0, spawn_active = 0, exist_active = 0, ad_active = 0,
        juv_active = 0, spawning_biomass = 0, biomass_existing_juv = 0, step1 = 0, step2 = 0, newjuvbiomass = 0,
        maturebiomass = 0, KSPAWN_sp = 0, PP_sp = 0, BHalpha_sp = 0, BHbeta_sp = 0, sp_log_mult = 0, Ralpha_sp = 0,
        Rbeta_sp = 0, plankton = 0, CHLa = 0, jPWN = 0, aPWN = 0, yoysum = 0, j_sp = 0, a_sp = 0;
    int i = 0, sp = 0, sp_Spawn_Now = 0, sp_Age_Now = 0, spawnchrt = 0, agechrt = 0, recruit_sp = 0, temp_sensitive_sp = 0,
        sp_active = 0, flagSP = 0, species = 0, seperate_sp = 0, jpid = 0, pid = 0, do_debug = 0;
    int ij = bm->current_box;
    int k = bm->current_layer;

    /* Local biomass values */
    jCEP = em->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]];
    aCEP = em->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]];

    jPWN = em->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]];
    aPWN = em->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]];

    CHLa = em->localTracer[Chl_a_i];

    /* Plankton in this sense represents the plankton groups that are really
    squid larvae or feed on by squid larvae */
    plankton = em->localTracer[FunctGroupArray[ZSguild_id].totNTracers[0]] + em->localTracer[FunctGroupArray[ZMguild_id].totNTracers[0]] + em->localTracer[FunctGroupArray[ZLguild_id].totNTracers[0]];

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
        flagSP = (int)(FunctGroupArray[species].speciesParams[flag_id]);
        sp_active = (int)(FunctGroupArray[species].speciesParams[flagactive_id]);
        recruit_sp = (int)(FunctGroupArray[species].speciesParams[flagrecruit_id]);
        seperate_sp = (int)(FunctGroupArray[species].speciesParams[flagseperate_id]);
        temp_sensitive_sp = (int)(FunctGroupArray[species].speciesParams[flagtempsensitive_id]);
        BHalpha_sp = FunctGroupArray[species].speciesParams[BHalpha_id];
        BHbeta_sp = FunctGroupArray[species].speciesParams[BHbeta_id];
        Ralpha_sp = FunctGroupArray[species].speciesParams[Ralpha_id];
        Rbeta_sp = FunctGroupArray[species].speciesParams[Rbeta_id];
        KSPAWN_sp = FunctGroupArray[species].speciesParams[KDENR_id];
        PP_sp = FunctGroupArray[species].speciesParams[PP_id];
        sp_log_mult = FunctGroupArray[species].speciesParams[log_mult_id];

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
            }

            if(temp_sensitive_sp)
                spawned_biomass *= bm->temp_influence;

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
        maturebiomass = ad_sp + age_mature_adjustment + small;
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
                tempINVpopratio[sp][spawnchrt][spawnbiom_id] = (spawned_biomass + biomass_existing_juv) * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][newadult_id] = biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][spawnchrt][updatespawn_id] = 1;
            }

        } else if(agechrt > -1){
        /* Aging only */

            if((biomass_newly_mature > 0) || (maturebiomass > 0)){
                tempINVpopratio[sp][agechrt][newadult_id] = biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                tempINVpopratio[sp][agechrt][updateage_id] = 1;
            }

        }

        /*
        if(bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == species))){
            fprintf(llogfp,"Time: %e %s box%d-%d jSPstart: %e, aSPstart: %e, jSPend: %e, aSPend: %e\n",
                bm->dayt, bm->spNAME[species], bm->current_box, bm->current_layer, juv_sp, ad_sp, juv_sp + spawned_biomass - biomass_newly_mature, ad_sp + age_mature_adjustment);
        }
        */

        /* Update Pools  */
        switch(sp){
        case CEPspawn_id: /* Cephalopods */
            em->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]] += spawned_biomass - biomass_newly_mature;
            em->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]] += age_mature_adjustment;
            j_sp = em->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]];
            a_sp = em->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]];
            break;
        case PWNspawn_id: /* Prawns */
            em->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]] += spawned_biomass - biomass_newly_mature;
            em->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]] += age_mature_adjustment;
            j_sp = em->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]];
            a_sp = em->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]];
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
		done_something = 0, ij = 0, k = 0, n = 0, pid = 0;
	FPTYPE j_sp = 0, a_sp = 0, new_jratio = 0, old_jratio = 0, new_aratio = 0, old_aratio = 0, ratio_scalar = 0,
		jtotsum = 0, atotsum = 0, biomass = 0;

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

		flagSP = (int)(FunctGroupArray[species].speciesParams[flag_id]);
		seperate_sp = (int)(FunctGroupArray[species].speciesParams[flagseperate_id]);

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

				INVpopratio[sp][i][juv_id] = tempINVpopratio[sp][i][spawnbiom_id] / (j_sp + small);
				INVpopratio[sp][i][adult_id] = tempINVpopratio[sp][i][newadult_id] / (a_sp + small);
				done_something++;

			} else if(spawnupdate){
			/* Spawning only - juvenile only needs updating (adult ratio remains unchanged
				as added spawn to youngest class but aging flag shows not also aging here
				so unchanged) */

				INVpopratio[sp][i][juv_id] = tempINVpopratio[sp][i][spawnbiom_id] / (j_sp + small);
				done_something++;

			} else if(ageupdate){
			/* Aging only - juvenile and adult stages need updating (as no spawning flag then
				no new spawn yet so juvenile class is emptied) */

				INVpopratio[sp][i][adult_id] = tempINVpopratio[sp][i][newadult_id] / (a_sp + small);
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
				ratio_scalar = (1.0 - new_jratio) / ((1.0 - old_jratio) + small);

				for(chrt=0; chrt<bm->K_num_invcohorts; chrt++){
					if(chrt != i)
						INVpopratio[sp][chrt][juv_id] *= ratio_scalar;
				}
			}

			new_aratio = INVpopratio[sp][i][adult_id];
			old_aratio = tempINVpopratio[sp][i][olda_id];
			if(new_aratio != old_aratio){
				ratio_scalar = (1.0 - new_aratio) / ((1.0 - old_aratio) + small);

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
					INVpopratio[sp][i][juv_id] /= (jtotsum + small);
				}
			}

			if(atotsum != 1.0){
				for(i=0; i<bm->K_num_invcohorts; i++){
					INVpopratio[sp][i][adult_id] /= (atotsum + small);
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
			bm->calcMnum[sp][expect_id] = 0;
			bm->calcFnum[sp][expect_id] = 0;
			FunctGroupArray[sp].speciesParams[calcupdate_date_id] = bm->dayt;

			/* Calculate total biomass */
			biomass = 0;
	        for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
                pid = FunctGroupArray[sp].totNTracers[n];
			    for (ij=0; ij<bm->nbox; ij++) {
					// Loop through each pelagic layer
					for (k=0; k<bm->boxes[ij].nz; k++) {
		               biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];
					}
					// Loop through each sediment layer
 	                for(k=0; k<bm->boxes[ij].sm.nz; k++){
						biomass +=  bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];
					}
					// Loop over epibenthic layer
 	                if( FunctGroupArray[sp].habitatCoeffs[EPIFAUNA] > 0)
 	                {
 	                	biomass +=  bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
 	                }
				}
			}
			bm->calcNstart[sp][expect_id] = biomass;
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
		sp_spawn_period = (int)(FunctGroupArray[sp].speciesParams[spawn_period_id]);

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

		FunctGroupArray[sp].speciesParams[spawn_now_id] = sp_spawn_now;

	}

	/* Cephalopods */
	sp = CEPguild_id;
	seperate_sp = (int)(FunctGroupArray[sp].speciesParams[flagseperate_id]);
	sp_spawn_period = (int)(FunctGroupArray[sp].speciesParams[spawn_period_id]);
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
	FunctGroupArray[sp].speciesParams[spawn_now_id] = sp_spawn_now;

	/* Prawns */
	sp = PWNguild_id;
	seperate_sp = (int)(FunctGroupArray[sp].speciesParams[flagseperate_id]);
	sp_spawn_period = (int)(FunctGroupArray[sp].speciesParams[spawn_period_id]);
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
	FunctGroupArray[sp].speciesParams[spawn_now_id] = sp_spawn_now;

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
FPTYPE MichMent(FPTYPE x, FPTYPE m)
{
	FPTYPE result_MM = 0;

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
FPTYPE logx_result(FPTYPE mu, FPTYPE sigma)
{
	FPTYPE x_b = 0, result = 0, step_a = 0, step_b = 0, step_c = 0;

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
FPTYPE lognorm_distrib(FPTYPE mu, FPTYPE sigma, FPTYPE x_b)
{
	FPTYPE result = 0, step_a = 0, step_b = 0, step_c = 0;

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
void Irrig_and_Turb(FPTYPE *Irrig, FPTYPE *Turb)
{
	FPTYPE Turb_enhance = 0, Irr_enhance = 0;

	/* Must multiply by number in the day as only working it out once now not every iteration */

	Turb_enhance = 1.0 + K_MAX_TUR*MichMent(Turbatn_contribs*sec_in_tsz, K_TUR);
	*Turb = (*Turb + Turb_enhance) / 2.0;

	Irr_enhance = K_MIN_IRR + K_MAX_IRR*MichMent(Irrig_contribs*sec_in_tsz, K_IRR);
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
        int nz, FPTYPE tracerValue, FPTYPE divideValue, FPTYPE multValue)
{
    FPTYPE tracertoDL;
    FPTYPE dummy;
    int flagimposecatch, guildcat, flag_sp;
    int nf;

    flagimposecatch = (int)(FunctGroupArray[guild].speciesParams[flagimpose_id]);
    guildcat = bm->SPtoCATid[guild];
    flag_sp = (int)(FunctGroupArray[guild].speciesParams[flag_id]);

    FunctGroupArray[guild].processProps[cohort].dead = 0.0;

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
   		fprintf(llogfp, "updateCatch parameters: sp_id = %d, cohort = %d, maxdeep = %d, totaldeep = %d, nz = %d, tracerValue = %.20e, divideValue = %.20e, multValue = %.20e\n",
   			guild ,cohort, maxdeep, totaldeep, nz, tracerValue, divideValue, multValue);
   	}

    if(flag_sp && ((tracerValue > bm->min_pool) || flagimposecatch)){
        Fishing_And_Bycatch(bm, llogfp, guild, cohort, tracerValue, 0.0, 1.0, bm->FishingResults,
            &dummy, &tracertoDL, maxdeep, totaldeep, nz);

        for(nf=0; nf<bm->K_num_fisheries; nf++){
            if(nf != recfish_id){
                bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id];
            } else {
                bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id];
            }

            bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id];

            FunctGroupArray[guild].processProps[cohort].dead += (bm->FishingResults[nf][Catch_result_id] * multValue / (bm->cell_vol * bm->dt));
            FunctGroupArray[guild].processProps[cohort].dead += (bm->FishingResults[nf][Discards_result_id]  * multValue / (bm->cell_vol * bm->dt));
        }

        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += tracertoDL / divideValue;
    }

    if(FunctGroupArray[guild].groupType != AGE_STRUCTURED_BIOMASS)
    	FunctGroupArray[guild].processProps[cohort].deadGlobal = FunctGroupArray[guild].processProps[cohort].dead;

}


void setFStat(MSEBoxModel *bm, FPTYPE *FstatPool, int fgIndex)
{
    int cohort;
    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
    {
        FstatPool[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] * sec_in_tsz;
        FstatPool[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] * sec_in_tsz;
    }
}

FPTYPE getAreaHab(MSEBoxModel *bm, int guild, int cohort)
{
    FPTYPE sp_likeREEF, sp_likeFLAT, sp_likeSOFT;
    FPTYPE area_hab;

    sp_likeREEF = bm->HABITATlike[guild][cohort][REEFcover_id];
    sp_likeFLAT = bm->HABITATlike[guild][cohort][FLATcover_id];
    sp_likeSOFT = bm->HABITATlike[guild][cohort][SOFTcover_id];

    area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] +
        sp_likeFLAT * area_flat * BED_scale[flat_id] +
        sp_likeSOFT * area_soft * BED_scale[soft_id];

    return area_hab;
}
