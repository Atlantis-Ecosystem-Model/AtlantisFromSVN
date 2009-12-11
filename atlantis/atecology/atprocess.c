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
				calculated in ParameterQ10.
******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include "atecology.h"



/* Invertebrate and general routines ***********************************************/

/**************************************************************************//**
 *	\brief Nutrient Limitation
 *
 *****************************************************************************/
FPTYPE Nutrient_Lim(MSEBoxModel *bm, int nut_case, int micro_case, FPTYPE amt_din, FPTYPE amt_si, FPTYPE amt_fe,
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
			switch(bm->flagnut)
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
				quit("No such bm->flagnut defined (%d) - value must be between 0 and 2 currently\n", bm->flagnut);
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

double Light_Lim(int light_case, double amt_irr, double KI_sp, double opt_irr, double prop_daylight){
	FPTYPE hI = 0;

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

/**
 * Calculate the actual biomass that can be eaten of each group by this species/cohort.
 * Also calculates how much of the prey available is plant, living, ref detritus and lab detritus.
 *
 *
 */
void getPreyAvail(MSEBoxModel *bm, FILE *llogfp, int predatorGuildID, int cohort, int preyGuildID,
		FPTYPE **spPREYinfo, FPTYPE *plant_prey, FPTYPE *living_prey, FPTYPE *living_prey_sq, FPTYPE *refdet, FPTYPE *labdet)
{
	int habitat;
	FPTYPE prey_eat, prey_active, prey_avail;

	for(habitat = wc_id; habitat <= epi_id; habitat++){

		/* for invertebrates and detritus need to include availability term */
		prey_active = FunctGroupArray[preyGuildID].speciesParams[flag_id];

		/* Ignore these - this is handled separately*/
		if(FunctGroupArray[preyGuildID].invert_type == LAB_DET || FunctGroupArray[preyGuildID].invert_type == REF_DET || FunctGroupArray[preyGuildID].invert_type == CARRION)
			prey_active = 1;

		/* Get the prey availability for the pre calculated array */
		prey_avail = bm->atEcologyModule->spPreyAvail[predatorGuildID][cohort][preyGuildID][habitat];

		/* determine biomass available */
		prey_eat = spPREYinfo[preyGuildID][habitat] * prey_avail * prey_active;
		EATINGinfo[preyGuildID][habitat] = prey_eat;

		//fprintf(llogfp, "prey = %d, prey_eat = %.20e, spPREYinfo[preyGuildID][habitat] = %.20e,prey_active = %e, prey_avail = %e\n", preyGuildID, prey_eat, spPREYinfo[preyGuildID][habitat], prey_active, prey_avail);
		//fprintf(llogfp, "prey = %d, prey_eat = %.20e, spPREYinfo[preyGuildID][habitat] = %.20e,prey_active = %e, prey_avail = %e\n", preyGuildID, prey_eat, spPREYinfo[preyGuildID][habitat], prey_active, prey_avail);


		/**/
		if(_isnan(EATINGinfo[preyGuildID][habitat])){
			fprintf(llogfp, "pred: %s, chrt: %d, prey: %s, EATINGinfo: %e, spPREYinfo: %e, prey_avail: %e, prey_active: %e, prey_eat: %e\n",
				FunctGroupArray[predatorGuildID].groupCode, cohort, FunctGroupArray[preyGuildID].groupCode, EATINGinfo[preyGuildID][habitat], spPREYinfo[preyGuildID][habitat], prey_avail, prey_active, prey_eat);
		}

		/* Check on the type of prey to work out if its plant/living etc */
		switch(FunctGroupArray[preyGuildID].invert_type){
			case LG_PHY:
			case SM_PHY:
			case DINOFLAG:
				*plant_prey += EATINGinfo[preyGuildID][habitat];
				break;
			case PHYTOBEN:
			case SEAGRASS:
			case MICROPHTYBENTHOS:
				*plant_prey += EATINGinfo[preyGuildID][habitat];
				break;
			case LAB_DET:
				*labdet += EATINGinfo[preyGuildID][habitat];
				break;
			case CARRION:
				*living_prey +=  EATINGinfo[preyGuildID][habitat];
				*living_prey_sq +=  EATINGinfo[preyGuildID][habitat] * EATINGinfo[preyGuildID][habitat];
				break;
			case REF_DET:
				*refdet += EATINGinfo[preyGuildID][habitat];
				break;
			default: /* All the rest */
				*living_prey += EATINGinfo[preyGuildID][habitat];
				*living_prey_sq += (EATINGinfo[preyGuildID][habitat] * EATINGinfo[preyGuildID][habitat]);

		}
	}
}

/**************************************************************************//**
 * \brief Consumption
 *
 * Calculate the amount of a prey eaten. The values calculated have the units
 * mg N s-1. This change per second is later calculated by the size of the timestep
 * to get the total change in mg N.
 *
 *****************************************************************************/
void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int cohort, FPTYPE sp,
		 FPTYPE C_sp, FPTYPE mum_sp, FPTYPE KL_sp, FPTYPE KU_sp,
		 FPTYPE vl_sp, FPTYPE ht_sp, FPTYPE E1_sp, FPTYPE E2_sp, FPTYPE EDL_sp,
		 FPTYPE EDR_sp, int sp_feed_while_spawn, int sp_spawn_now,
		 FPTYPE chrt_mat, FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo)
{
	int preyID;
	int i = 0;
    int habitat;
	FPTYPE living_prey = 0, tot_prey = 0, living_prey_sq = 0, tot_prey_sq = 0, labdet = 0, refdet = 0,
			CLEAR = 0, step1 = 0, plant_prey = 0, /*prey_avail = 0, prey_active = 0, */graze_live = 0;//, prey_eat = 0;

	int displayGuild = sp_id;

	if(FunctGroupArray[sp_id].groupType == AGE_STRUCTURED_BIOMASS){
		 displayGuild = FunctGroupArray[sp_id].ageGroupGuilds[cohort];
	}

	if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "EAT parameters: flagcase = %d, sp_id = %d, cohort = %d, sp = %.20e, C_sp = %.20e, mum_sp = %.20e, KL_sp = %.20e, KU_sp = %.20e, vl_sp = %.20e, ht_sp = %.20e, E1_sp = %.20e, E2_sp = %.20e, EDL_sp = %.20e, EDR_sp = %.20e, sp_feed_while_spawn = %d,  sp_spawn_now = %d, chrt_mat = %.20e\n",
			flagcase, displayGuild ,cohort, sp,C_sp,mum_sp,KL_sp,KU_sp,vl_sp, ht_sp,E1_sp, E2_sp, EDL_sp,
			EDR_sp, sp_feed_while_spawn, sp_spawn_now , chrt_mat);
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
			quit("Can't have more than 100% of the population of %s spawning, cohort = %d\n", FunctGroupArray[sp_id].groupCode, cohort);
	}

	//TODO: Check that BB and PB will be ignored when we turn off the groupEatOrder.
    for(i = 0; i < bm->K_num_tot_sp; i++){
    	preyID = groupEatOrder[i];
        if(FunctGroupArray[preyID].isPrey == TRUE){
        	for(habitat = wc_id; habitat <= epi_id; habitat++)
        		spGRAZEinfo[preyID][habitat] = 0.0;

        	/* Calculate how much of each possible prey biomass is actually available for consumption by this group/cohort
        	 * The results of these calculations are stored in the EATINGinfo array.
           	 */
        	getPreyAvail(bm, llogfp, sp_id, cohort, preyID, spPREYinfo,
        			&plant_prey, &living_prey, &living_prey_sq, &refdet, &labdet);

        }
    }

//    if(sp_id == CEPguild_id){
//    	fprintf(llogfp, "before adding availfish_id and availcatch_id - living_prey = %e\n", living_prey);
//    }

    /*
	 * Now do availcatch_id and availfish_id.
	 */
	 EATINGinfo[availfish_id][wc_id] = spPREYinfo[availfish_id][wc_id];
	 living_prey += EATINGinfo[availfish_id][wc_id];
	 living_prey_sq += EATINGinfo[availfish_id][wc_id] * EATINGinfo[availfish_id][wc_id];

	// fprintf(llogfp, "living_prey = %.20e\n", living_prey);
//
//	 if(sp_id == CEPguild_id){
//		fprintf(llogfp, "before adding availfish_id and availcatch_id - living_prey = %e\n", living_prey);
//	 }
	 EATINGinfo[availcatch_id][wc_id] = spPREYinfo[availcatch_id][wc_id];
	 living_prey += EATINGinfo[availcatch_id][wc_id];
	 living_prey_sq += EATINGinfo[availcatch_id][wc_id]  * EATINGinfo[availcatch_id][wc_id];

//    printf("living_prey = %.14e\n", living_prey);
//    printf("plant_prey = %.14e\n", plant_prey);
//    printf("labdet = %.14e\n", labdet);
//    printf("refdet = %.14e\n", refdet);
//    printf("tot_prey = %.14e\n", tot_prey);

	tot_prey = living_prey + plant_prey + labdet + refdet + small_num;
	tot_prey_sq = living_prey_sq + (plant_prey * plant_prey)
		+ (labdet * labdet) + (refdet * refdet);

	switch(flagcase)
	{
	case eat_holling2:
		/* Calculate the clearance rate */

   		CLEAR  = sp * C_sp / (1.0 + (living_prey * E1_sp + plant_prey * E2_sp
			+ labdet * EDL_sp + refdet * EDR_sp) * C_sp / mum_sp);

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

			/* if not epibenthic predator convert epibenthic prey back to m-2 */
			if(FunctGroupArray[sp_id].habitat_type != EPIFAUNA){
				if(FunctGroupArray[i].habitat_type == EPIFAUNA)
					spGRAZEinfo[i][epi_id] *= smLayerThick;
			}else{
				/* if epibenthic predator convert watercolumn and sediment prey */
				spGRAZEinfo[i][wc_id] /= wcLayerThick;
				spGRAZEinfo[i][sed_id] /= smLayerThick;
			}

            /* Update GrazeLive - units in m-3 */

             /* Add the epibenthic prey to graze_live in m-3 */
            if( FunctGroupArray[i].invert_type != MICROPHTYBENTHOS){
                graze_live += spGRAZEinfo[i][epi_id] / smLayerThick;
            }
            if((FunctGroupArray[i].invert_type != LAB_DET && FunctGroupArray[i].invert_type != REF_DET && FunctGroupArray[i].invert_type != CARRION )
            	|| FunctGroupArray[i].invert_type == MICROPHTYBENTHOS){
                /* Add the wc and sed values */
                graze_live += spGRAZEinfo[i][wc_id];
                graze_live += spGRAZEinfo[i][sed_id];

            }
            /* See if we need to check the diet for this combination */
            for(habitat = wc_id; habitat <= epi_id; habitat++){
                if(spGRAZEinfo[i][habitat] > 0){
                    bm->atEcologyModule->DIET_check[sp_id][i][habitat] = 1;
                }
            }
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
                        bm->current_box, FunctGroupArray[sp_id].groupCode, spGRAZEinfo[i][habitat], FunctGroupArray[i].groupCode, wcLayerThick, smLayerThick, EATINGinfo[i][habitat], CLEAR);
                }
            }
        }
        for(habitat = wc_id; habitat <= epi_id; habitat++){
            fprintf(llogfp,"box: %d, pred %s eats %e preyfish, wcLayerThick: %e, smLayerThick: %e, EATINGinfo: %e, CLEAR: %e\n",
                bm->current_box, FunctGroupArray[sp_id].groupCode, spGRAZEinfo[i][habitat], wcLayerThick, smLayerThick, EATINGinfo[i][habitat], CLEAR);
        }
    }

    FunctGroupArray[sp_id].processProps[cohort].GrazeLive = graze_live;
    //if(sp_id == CEPguild_id){
    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Eat outcomes: sp_id = %d, tot_prey = %.20e, living_prey = %.20e, plant_prey = %.20e, labdet = %.20e, refdet = %.20e, spGRAZEinfo[availfish_id][wc_id] = %.20e, spGRAZEinfo[availcatch_id][wc_id] = %.20e, GrazeLive = %.20e, CLEAR = %.20e\n",
        		displayGuild, tot_prey, living_prey, plant_prey, labdet, refdet, spGRAZEinfo[availfish_id][wc_id], spGRAZEinfo[availcatch_id][wc_id], FunctGroupArray[sp_id].processProps[cohort].GrazeLive, FunctGroupArray[sp_id].processProps[cohort].CLEAR);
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
					   FPTYPE DL, FPTYPE DR, FPTYPE DLsed, FPTYPE DRsed,
					   FPTYPE **spGRAZEinfo)
{
	FPTYPE SPmort = 0, SPmortNH = 0, SPgrazePB = 0, SPgrazeBB = 0, SPgrazeDR = 0, SPgrazeDL = 0, SPprodnDET = 0;
	FPTYPE mL_SP = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id] + mL_other;
	FPTYPE mQ_SP = FunctGroupArray[guild].cohortSpeciesParams[cohort][mQ_id];
	FPTYPE FDM_SP = FunctGroupArray[guild].speciesParams[FDMort_id];
	FPTYPE FDG_SP = FunctGroupArray[guild].speciesParams[FDG_id];
	FPTYPE FDGDL_SP = FunctGroupArray[guild].speciesParams[FDGDL_id];
	FPTYPE FDGDR_SP = FunctGroupArray[guild].speciesParams[FDGDR_id];

    int habitat, i, displayGuild = guild;

	if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
		displayGuild = FunctGroupArray[guild].ageGroupGuilds[cohort];
	}

	if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "Invert_Activities, sp_id = %d, sp = %.20e, E_SP = %.20e, EDL_SP = %.20e, EDR_SP = %.20e, bact_DL = %.20e, bact_DR = %.20e, sedbact_DL = %.20e, sedbact_DR = %.20e, PB_scale = %.20e, BB_scale = %.20e, mL_other = %.20e, SPgrazeLive = %.20e, FDL_SP = %.20e, DL = %.20e, DR = %.20e, DLsed = %.20e, DRsed = %.20e, mL_SP = %e, mQ_SP = %e\n\n ",
					displayGuild, SP, E_SP, EDL_SP, EDR_SP, bact_DL, bact_DR, sedbact_DL,
					sedbact_DR, PB_scale, BB_scale,
					   mL_other,  FunctGroupArray[guild].processProps[cohort].GrazeLive,
					   FDL_SP,
					   DL, DR, DLsed, DRsed,
					   mL_SP,
					   mQ_SP);
	}

    SPgrazeDR = 0.0;
    SPgrazeDL = 0.0;

    for(habitat = wc_id; habitat <= epi_id; habitat++){
	   SPgrazeDR += spGRAZEinfo[bm->atEcologyModule->RefDetIndex][habitat];
       SPgrazeDL += spGRAZEinfo[bm->atEcologyModule->LabDetIndex][habitat];
    }

    /* Start with grazing on bacteria - in m-3 */
	SPgrazePB = (spGRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id] * bact_DL / (DL + small_num)
		+ spGRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id] * bact_DR / (DR + small_num)) * PB_scale;


	SPgrazeBB = (spGRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id] * sedbact_DL / (DLsed + small_num)
		+ spGRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id] * sedbact_DR / (DRsed + small_num)) * BB_scale;


	//fprintf(llogfp, "Invert_Activities - FunctGroupArray[%d].processProps[%d].GrazeLive = %.20e, SPgrazePB = %.20e, SPgrazeBB = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].GrazeLive, SPgrazePB, SPgrazeBB);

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
	FunctGroupArray[guild].processProps[cohort].growth =
		E_SP * FunctGroupArray[guild].processProps[cohort].GrazeLive + EDR_SP * SPgrazeDR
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
	material produced by small_num phytoplankton and microzooplankton is very small_num,
	and should remain in the water column. To correct for this, a larger
	fraction of the losses from microzooplankton are directly recycled as ammonia.
	The other losses which occur from the grazer pool are due to mortality.
	Again, these are partitioned between detritus production and ammonia
	production, with a fraction FDM going to detritus. It follows that:
	**/

	FunctGroupArray[guild].processProps[cohort].releaseNH = SPmortNH * (1.0 - FDM_SP)
		+ FunctGroupArray[guild].processProps[cohort].GrazeLive * (1.0 - E_SP) * (1.0 - FDG_SP)
		+ SPgrazeDR * (1.0 - EDR_SP) * (1.0 - FDGDR_SP)
		+ SPgrazeDL * (1.0 - EDL_SP) * (1.0 - FDGDL_SP);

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
	FPTYPE prop_daylight;

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "Primary_Production parameters: sp_id = %d, micro_case = %d, lim_case = %d, macro_producer = %d, sp = %.20e, DIN = %.20e, NH = %.20e, NO = %.20e, Si = %.20e, Fe = %.20e, KN_sp = %.20e, KS_sp = %.20e, KF_sp = %.20e, IRR = %.20e, KI_sp = %.20e, OPT_IRR_sp = %.20e, mum_sp = %.20e, E_sp = %.20e, KLYS_sp = %.20e, mL_other = %.20e, SPmax = %.20e, area_hab = %.20e, mL_sp = %.20e\n",
			sp_id, micro_case, lim_case,
			macro_producer, sp, DIN, NH, NO, Si, Fe, FunctGroupArray[sp_id].speciesParams[KN_id],
			FunctGroupArray[sp_id].speciesParams[KS_id], FunctGroupArray[sp_id].speciesParams[KF_id],
			IRR, FunctGroupArray[sp_id].speciesParams[KI_id], FunctGroupArray[sp_id].invertProps->SP_IRR,
			FunctGroupArray[sp_id].processProps[0].mum, E_sp, FunctGroupArray[sp_id].speciesParams[KLYS_id],
			mL_other, SPmax, area_hab,
			mL_sp);

	}

	/* Calculate limitation factors */
	hN_sp = Nutrient_Lim(bm, lim_case, micro_case, DIN, Si, Fe, FunctGroupArray[sp_id].speciesParams[KN_id], FunctGroupArray[sp_id].speciesParams[KS_id], FunctGroupArray[sp_id].speciesParams[KF_id]);
	FunctGroupArray[sp_id].invertProps->hN = hN_sp;

	prop_daylight = bm->boxes[bm->current_box].prop_light_time;
	hI_sp = Light_Lim(bm->flaglight, IRR, FunctGroupArray[sp_id].speciesParams[KI_id], FunctGroupArray[sp_id].invertProps->SP_IRR, prop_daylight);

	/* Calculate resulting growth */
	if(!macro_producer)
		sp_grow = sp * FunctGroupArray[sp_id].processProps[0].mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale;
	else
		sp_grow = sp * FunctGroupArray[sp_id].processProps[0].mum * hN_sp * hI_sp * eddy_strength * bm->eddy_scale * min(1.0,max(0.0,(1.0 - sp / (SPmax * area_hab + small_num))));

	//*sp_growth = sp_grow;
	FunctGroupArray[sp_id].processProps[0].growth = sp_grow;

	/* Calculate nutrient uptake */
	uptakeNH = sp_grow * (NH/(FunctGroupArray[sp_id].speciesParams[KN_id] + NH)) * ((FunctGroupArray[sp_id].speciesParams[KN_id] +DIN)/DIN);
	uptakeNO = sp_grow * (NO /(FunctGroupArray[sp_id].speciesParams[KN_id] + DIN))* (FunctGroupArray[sp_id].speciesParams[KN_id]/(FunctGroupArray[sp_id].speciesParams[KN_id] + NH))*(1.0+FunctGroupArray[sp_id].speciesParams[KN_id]/DIN);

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
	FunctGroupArray[sp_id].processProps[0].lysis = FunctGroupArray[sp_id].speciesParams[KLYS_id] * sp / (hN_sp + 0.1);


	/* For dinoflagellates calculate maximum growth rate possible if nutrients non-limiting */
	if(FunctGroupArray[sp_id].invert_type == DINOFLAG)
		//*sp_maxPhagotrophy = sp * (mum_sp / E_sp) * hI_sp * (1.0 - hN_sp);
		FunctGroupArray[sp_id].invertProps->maxPhagotrophy = sp * (FunctGroupArray[sp_id].processProps[0].mum / E_sp) * hI_sp * (1.0 - hN_sp);
	else
		FunctGroupArray[sp_id].invertProps->maxPhagotrophy  = 0.0;

	/**
	if(bm->debug && ((bm->debug > debug_stock) && (sp_id == bm->which_check))){
		fprintf(llogfp,"sp: %s, uptakeNH: %e, uptakeNO: %e, uptakeSi: %e\n",
			FunctGroupArray[sp_id].groupCode, *sp_uptakeNH,  *sp_uptakeNO,  *sp_uptakeSi);
		fprintf(llogfp,"uptakeFE: %e, growth: %e, mort: %e, lysis: %e, scale_uptake: %e\n",
			*sp_uptakeFe, *sp_growth, *sp_mortality, *sp_lysis, scale_uptake);
	}
	**/
    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Primary_Production outcomes: sp_id = %d, growth = %.20e, uptakeNH = %.20e, uptakeNO = %.20e, uptakeSi = %.20e, uptakeFe = %.20e, mortality = %.20e, lysis = %.20e, maxPhagotrophy = %.20e\n",
                 sp_id, FunctGroupArray[sp_id].processProps[0].growth, FunctGroupArray[sp_id].invertProps->uptakeNH, FunctGroupArray[sp_id].invertProps->uptakeNO, FunctGroupArray[sp_id].invertProps->uptakeSi, FunctGroupArray[sp_id].invertProps->uptakeFe,
                 FunctGroupArray[sp_id].processProps[0].mortality,FunctGroupArray[sp_id].processProps[0].lysis, FunctGroupArray[sp_id].invertProps->maxPhagotrophy);

    }

	return;
}


/**************************************************************************//**
 *	\brief Availability of sediment fauna to epibenthos and pelagos
 *
 *****************************************************************************/
void Prey_Avail(MSEBoxModel *bm, FILE *llogfp, int guild, FPTYPE KDEP_sp,
				FPTYPE sDLscale, FPTYPE sDRscale, FPTYPE sDCscale,
				FPTYPE **spPREYinfo, FPTYPE *avail_BB)
{
	FPTYPE depth_scalar = 1.0;
	FPTYPE biomass, avail, corrected_avail;
	int prey;

    if(KDEP_sp < O2depth)
		depth_scalar = (O2depth - KDEP_sp)/(O2depth + small_num);
	else
		depth_scalar = 1.0;

	if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Prey_Avail parameters: guild = %d, KDEP_sp = %e, sDLscale = %e, sDRscale = %e, sDCscale = %e, depth_scalar = %e\n",
        guild, KDEP_sp, sDLscale, sDRscale, sDCscale, depth_scalar );
    }

    for(prey = 0; prey < bm->K_num_tot_sp; prey++){

		if(FunctGroupArray[prey].invert_type == LG_INF ||
			FunctGroupArray[prey].invert_type == SM_INF ||
			FunctGroupArray[prey].invert_type == MICROPHTYBENTHOS ||
			prey == bm->atEcologyModule->sedBactIndex ||
			prey == bm->atEcologyModule->LabDetIndex ||
			prey == bm->atEcologyModule->RefDetIndex ||
			prey == bm->atEcologyModule->CarrionIndex){

				biomass = bm->atEcologyModule->localSed[FunctGroupArray[prey].totNTracers[0]];
				avail = 1.0;

				/* Find avalability */
				Avail(0, biomass, KDEP_sp, &avail);

				switch(FunctGroupArray[prey].invert_type){
				case SED_BACT:
					*avail_BB = depth_scalar;
					if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
						fprintf(llogfp, "Prey_Avail avail_BB = %e\n", *avail_BB);
					}
					continue;
					break;
				case CARRION:
					spPREYinfo[prey][sed_id] =  avail * sDCscale;
					break;
				case LAB_DET:
					spPREYinfo[prey][sed_id] =  avail * sDLscale;
					break;
				case REF_DET:
					spPREYinfo[prey][sed_id] =  avail * sDRscale;
					break;
				default:

					/* Depth correct */
					corrected_avail = avail * depth_scalar;

					/* Update prey availability */
					spPREYinfo[prey][sed_id] = corrected_avail;
					break;
				}
//				if(prey == bm->atEcologyModule->sedBactIndex){
//					*avail_BB = depth_scalar;
//					if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
//			    		fprintf(llogfp, "Prey_Avail avail_BB = %e\n", *avail_BB);
//					}
//					continue;
//				}
//				else if(prey == bm->atEcologyModule->LabDetIndex){
//					spPREYinfo[prey][sed_id] =  avail * sDLscale;
//				}else if(prey == bm->atEcologyModule->RefDetIndex){
//					spPREYinfo[prey][sed_id] =  avail * sDRscale;
//				}else if(prey ==  bm->atEcologyModule->CarrionIndex){
//					spPREYinfo[prey][sed_id] =  avail * sDCscale;
//				}else{
//					/* Depth correct */
//					corrected_avail = avail * depth_scalar;
//
//					/* Update prey availability */
//					spPREYinfo[prey][sed_id] = corrected_avail;
//				}

				if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
					fprintf(llogfp, "Prey_Avail prey = %d, biomass = %e, avail = %e\n", prey, biomass, spPREYinfo[prey][sed_id]);

				}


    	}
    }
	return;
}
/**************************************************************************//**
 *	\brief Availability in the sediment
 *
 *****************************************************************************/
void Avail(int aerob_case, FPTYPE sp, FPTYPE Depth, FPTYPE *avail_sp)
{
	FPTYPE BotDpth = 0, TopDpth = 0, PercentDpth = 0;

	/* Get the top and bottom depth*/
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
    FPTYPE juv_sp = 0, ad_sp = 0, biomass_terminal_class = 0, biomass_newly_mature = 0,
        age_mature_adjustment = 0, spawned_biomass = 0, spawn_active = 0, exist_active = 0, ad_active = 0,
        juv_active = 0, spawning_biomass = 0, biomass_existing_juv = 0, step1 = 0, step2 = 0, newjuvbiomass = 0,
        maturebiomass = 0, KSPAWN_sp = 0, PP_sp = 0, BHalpha_sp = 0, BHbeta_sp = 0, sp_log_mult = 0, Ralpha_sp = 0,
        Rbeta_sp = 0, plankton = 0, CHLa = 0, yoysum = 0, j_sp = 0, a_sp = 0;
    int sp = 0, sp_Spawn_Now = 0, sp_Age_Now = 0, spawnchrt = 0, agechrt = 0, recruit_sp = 0, temp_sensitive_sp = 0,
        sp_active = 0, flagSP = 0, seperate_sp = 0, do_debug = 0;
    int ij = bm->current_box;
    int k = bm->current_layer;
    int cohort;

    /* Local biomass values */
    CHLa = bm->atEcologyModule->localTracer[Chl_a_i];

    /* Plankton in this sense represents the plankton groups that are really
    squid larvae or feed on by squid larvae */
    plankton = 0;
    for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        if(FunctGroupArray[sp].invert_type == LG_ZOO || FunctGroupArray[sp].invert_type == SM_ZOO)
            plankton += bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[0]];
    }

    for(sp = 0; sp < bm->K_num_tot_sp; sp++){
    	if(FunctGroupArray[sp].groupType == AGE_STRUCTURED_BIOMASS){

    		juv_sp = bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[0]];
    		ad_sp = bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[1]];

    		if(bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == sp))){
				do_debug = 1;
			} else
				do_debug = 0;

			/* Get parameters */
			flagSP = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
			sp_active = (int)(FunctGroupArray[sp].speciesParams[flagactive_id]);
			recruit_sp = (int)(FunctGroupArray[sp].speciesParams[flagrecruit_id]);
			seperate_sp = (int)(FunctGroupArray[sp].speciesParams[flagseperate_id]);
			temp_sensitive_sp = (int)(FunctGroupArray[sp].speciesParams[flagtempsensitive_id]);
			BHalpha_sp = FunctGroupArray[sp].speciesParams[BHalpha_id];
			BHbeta_sp = FunctGroupArray[sp].speciesParams[BHbeta_id];
			Ralpha_sp = FunctGroupArray[sp].speciesParams[Ralpha_id];
			Rbeta_sp = FunctGroupArray[sp].speciesParams[Rbeta_id];
			KSPAWN_sp = FunctGroupArray[sp].speciesParams[KDENR_id];
			PP_sp = FunctGroupArray[sp].speciesParams[PP_id];
			sp_log_mult = FunctGroupArray[sp].speciesParams[log_mult_id];

			/* If species has no temporal preference then spawn and age update in day */
			if(sp_active == 2){
				if(bm->flagday)
					sp_active = 1;
				else
					sp_active = 0;
			} else {
				sp_active = bm->flagday;
			}

			if (!sp_active || !flagSP){
				/* Not active now so move onto next group*/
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
			for(cohort=0; cohort < FunctGroupArray[sp].numCohorts; cohort++){
				if(bm->TofY == FunctGroupArray[sp].SpawnNow[cohort]){
					sp_Spawn_Now = 1;
					spawnchrt = cohort;
				}
				if(bm->TofY == FunctGroupArray[sp].AgeNow[cohort]){
					sp_Age_Now = 1;
					agechrt = cohort;
				}
			}

			if(do_debug)
				fprintf(llogfp, "sp_Spawn_Now = %d, spawnchrt = %d\n", sp_Spawn_Now, spawnchrt);

			if (!sp_Spawn_Now && !sp_Age_Now){
				/* Not spawning or aging now so don't do anything */
				continue;
			}

			/* Find current active proportions */
			if(spawnchrt > -1){
				spawn_active = FunctGroupArray[sp].INVpopratio[spawnchrt][adult_id];
				exist_active = FunctGroupArray[sp].INVpopratio[spawnchrt][juv_id];

				FunctGroupArray[sp].tempINVpopratio[spawnchrt][olda_id] = spawn_active;
				FunctGroupArray[sp].tempINVpopratio[spawnchrt][oldj_id] = exist_active;

				/* Initialise YOY sum */
				tot_yoy[sp][0] = 0.0;
			}

			if(agechrt > -1){
				ad_active = FunctGroupArray[sp].INVpopratio[agechrt][adult_id];
				juv_active = FunctGroupArray[sp].INVpopratio[agechrt][juv_id];

				FunctGroupArray[sp].tempINVpopratio[agechrt][olda_id] = ad_active;
				FunctGroupArray[sp].tempINVpopratio[agechrt][oldj_id] = juv_active;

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

//				if(temp_sensitive_sp)
//					spawned_biomass *= bm->temp_influence;

	            if(temp_sensitive_sp)
	            	spawned_biomass *= FunctGroupArray[sp].Tcorr;

				/* Update yoy sum */
				tot_yoy[sp][0] += spawned_biomass;

				/* In final cell output results */
				if((bm->current_box == bm->last_box) && (bm->current_layer == 0)){
					yoysum = tot_yoy[sp][0];

					fprintf(llogfp,"At %e species %s has %e YOY (avgbiom = %e)\n",
						bm->dayt, FunctGroupArray[sp].groupCode, yoysum, yoysum / bm->nbox);
				}

				if(do_debug){
					fprintf(llogfp,"Time: %e, %s box%d-%d spawned_biomass: %e recruitcase: %d\n",
						bm->dayt, FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, spawned_biomass, recruit_sp);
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
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][spawnbiom_id] += spawned_biomass * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][newadult_id] += biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][updateage_id] = 1;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][updatespawn_id] = 1;
				}

			} else if(spawnchrt > -1){
				/* Spawning only */
				if(((spawned_biomass + biomass_existing_juv) > 0) || (newjuvbiomass > 0) || (biomass_newly_mature > 0)){
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][spawnbiom_id] = (spawned_biomass + biomass_existing_juv) * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][newadult_id] = biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][updatespawn_id] = 1;
				}

			} else if(agechrt > -1){
				/* Aging only */
				if((biomass_newly_mature > 0) || (maturebiomass > 0)){
					FunctGroupArray[sp].tempINVpopratio[agechrt][newadult_id] = biomass_newly_mature * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[agechrt][updateage_id] = 1;
				}

			}

			/**/
		//	if(bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == sp))){
				fprintf(llogfp,"Time: %e %s box%d-%d jSPstart: %e, aSPstart: %e, jSPend: %e, aSPend: %e\n",
					bm->dayt, FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, juv_sp, ad_sp, juv_sp + spawned_biomass - biomass_newly_mature, ad_sp + age_mature_adjustment);
			//}
			/**/

			/* Update Pools  */
			bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[0]] += spawned_biomass - biomass_newly_mature;
			bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[1]] += age_mature_adjustment;

			j_sp = bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[0]];
			a_sp = bm->atEcologyModule->localTracer[FunctGroupArray[sp].totNTracers[1]];

			/* Get total biomasses - in absolute terms not mg N m-3 */
			if(spawnchrt > -1 || agechrt > -1){
				if(spawnchrt > -1){
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][adbiom_id] += a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[spawnchrt][juvbiom_id] += j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

					/*
					if(do_debug){
						fprintf(llogfp,"Time: %e %s box%d-%d added j_sp: %e, totjsp: %e, a_sp: %e, totasp: %e\n",
							bm->dayt, FunctGroupArray[species].groupCode, bm->current_box, bm->current_layer, j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[spawnchrt][juvbiom_id], a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[spawnchrt][adbiom_id]);
					}
					*/
				} else if(agechrt > -1){
					FunctGroupArray[sp].tempINVpopratio[agechrt][adbiom_id] += a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					FunctGroupArray[sp].tempINVpopratio[agechrt][juvbiom_id] += j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

					/*
					if(do_debug){
						fprintf(llogfp,"Time: %e %s box%d-%d added j_sp: %e, totjsp: %e, a_sp: %e, totasp: %e\n",
							bm->dayt, FunctGroupArray[species].groupCode, bm->current_box, bm->current_layer, j_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[agechrt][juvbiom_id], a_sp * bm->boxes[ij].dz[k] * bm->boxes[ij].area, FunctGroupArray[sp].tempINVpopratio[agechrt][adbiom_id]);
					}
					*/

				}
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
	int spawnupdate = 0, ageupdate = 0, cohort = 0, sp = 0, chrt = 0, species = 0,
		done_something = 0, ij = 0, k = 0, n = 0, pid = 0;
	FPTYPE j_sp = 0, a_sp = 0, new_jratio = 0, old_jratio = 0, new_aratio = 0, old_aratio = 0, ratio_scalar = 0,
		jtotsum = 0, atotsum = 0, biomass = 0;
	int pred;

	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if((int)(FunctGroupArray[species].speciesParams[flag_id]) == TRUE){
			if(FunctGroupArray[sp].groupType == AGE_STRUCTURED_BIOMASS){
				done_something = 0;

				for(cohort=0; cohort < FunctGroupArray[sp].numCohorts; cohort++){
					spawnupdate = (int)(FunctGroupArray[sp].tempINVpopratio[cohort][updatespawn_id]);
					ageupdate = (int)(FunctGroupArray[sp].tempINVpopratio[cohort][updateage_id]);
					a_sp = FunctGroupArray[sp].tempINVpopratio[cohort][adbiom_id];
					j_sp = FunctGroupArray[sp].tempINVpopratio[cohort][juvbiom_id];

					if(!ageupdate && !spawnupdate){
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
						for(chrt=0; chrt<bm->FunctGroupArray[species].numCohorts; chrt++){
							fprintf(llogfp,"Time: %e, %s doing %d with chrt: %d, startjpopratio: %e (jsp: %e), apopratio: %e (asp: %e)\n",
								bm->dayt, FunctGroupArray[species].groupCode, i, chrt, INVpopratio[sp][chrt][juv_id], j_sp, INVpopratio[sp][chrt][adult_id], a_sp);
						}
					}
					*/

					/* Update cohort biomass ratios - ignoring delays due to larval periods */

					/* First if age and spawn simultaneously - juvenile and adult stages need updating */
					if(spawnupdate && ageupdate){

						FunctGroupArray[sp].INVpopratio[cohort][juv_id] = FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] / (j_sp + small_num);
						FunctGroupArray[sp].INVpopratio[cohort][adult_id] = FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] / (a_sp + small_num);
						done_something++;

					} else if(spawnupdate){
					/* Spawning only - juvenile only needs updating (adult ratio remains unchanged
						as added spawn to youngest class but aging flag shows not also aging here
						so unchanged) */

						FunctGroupArray[sp].INVpopratio[cohort][juv_id] = FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] / (j_sp + small_num);
						done_something++;

					} else if(ageupdate){
					/* Aging only - juvenile and adult stages need updating (as no spawning flag then
						no new spawn yet so juvenile class is emptied) */

						FunctGroupArray[sp].INVpopratio[cohort][adult_id] = FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] / (a_sp + small_num);
						FunctGroupArray[sp].INVpopratio[cohort][juv_id] = 0.0;
						done_something++;

					}

					/* Original check was for an abort if > 1.0 but numerical rounding could end
					   up with tiny slop over (like 1 + 1e-26) which would then fail the test so put
					   in minpool sized buffer */
					if((FunctGroupArray[sp].INVpopratio[cohort][juv_id] > 1.0 + bm->min_pool) || (FunctGroupArray[sp].INVpopratio[cohort][adult_id] > 1.0 + bm->min_pool))
						quit("Error in invert aging (jratio: %e, aratio: %e)\n", FunctGroupArray[sp].INVpopratio[cohort][juv_id], FunctGroupArray[sp].INVpopratio[cohort][adult_id]);

					/* Update (rescale) other age classes so still sum to one.
					   First get relative size of new to old ratio covered by
					   the other age classes (i.e. with above modifications
					   to age class of question what rescaling of other age
					   classes is necessaary to keep sum equal to one)
					*/
					new_jratio = FunctGroupArray[sp].INVpopratio[cohort][juv_id];
					old_jratio = FunctGroupArray[sp].tempINVpopratio[cohort][oldj_id];
					if(new_jratio != old_jratio){
				ratio_scalar = (1.0 - new_jratio) / ((1.0 - old_jratio) + small_num);

						for(chrt=0; chrt< FunctGroupArray[sp].numCohorts; chrt++){
							if(chrt != cohort)
								FunctGroupArray[sp].INVpopratio[chrt][juv_id] *= ratio_scalar;
						}
					}

					new_aratio = FunctGroupArray[sp].INVpopratio[cohort][adult_id];
					old_aratio = FunctGroupArray[sp].tempINVpopratio[cohort][olda_id];
					if(new_aratio != old_aratio){
				ratio_scalar = (1.0 - new_aratio) / ((1.0 - old_aratio) + small_num);

						for(chrt=0; chrt< FunctGroupArray[sp].numCohorts; chrt++){
							if(chrt != cohort)
								FunctGroupArray[sp].INVpopratio[chrt][adult_id] *= ratio_scalar;
						}
					}

					/* Reset the temporary storage array */
					FunctGroupArray[sp].tempINVpopratio[cohort][updatespawn_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][updateage_id]= 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][spawnbiom_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][newadult_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][oldj_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][olda_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][adbiom_id] = 0;
					FunctGroupArray[sp].tempINVpopratio[cohort][juvbiom_id] = 0;

				}

				/* Do a final rescaling to make sure proportions in each cohort sum to one */
				if(done_something){
					jtotsum = 0;
					atotsum = 0;
					for(cohort=0; cohort < FunctGroupArray[sp].numCohorts; cohort++){
						jtotsum += FunctGroupArray[sp].INVpopratio[cohort][juv_id];
						atotsum += FunctGroupArray[sp].INVpopratio[cohort][adult_id];

					}

					if(jtotsum != 1.0){
						for(cohort=0; cohort < FunctGroupArray[sp].numCohorts; cohort++){
							FunctGroupArray[sp].INVpopratio[cohort][juv_id] /= (jtotsum + small_num);
						}
					}

					if(atotsum != 1.0){
						for(cohort=0; cohort < FunctGroupArray[sp].numCohorts; cohort++){
							FunctGroupArray[sp].INVpopratio[cohort][adult_id] /= (atotsum + small_num);
						}
					}
					/*
					if(do_debug){
						fprintf(llogfp,"Time: %e, %s end chrt: %d, jpopratio: %e, apopratio: %e\n",
							bm->dayt, FunctGroupArray[species].groupCode, i, INVpopratio[sp][i][juv_id], INVpopratio[sp][i][adult_id]);
					}
					*/
				}
			}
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
			FunctGroupArray[sp].speciesParams[calcupdate_date_id] = bm->dayt;

			for(pred=0; pred < bm->K_num_tot_sp; pred++){
				bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				bm->calcMnumPerPred[sp][pred][expect_id] = 0;
			}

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
 	                if(FunctGroupArray[sp].habitatCoeffs[EPIFAUNA] > 0)
 	                	biomass +=  bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
				}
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
		cohort = 0;

	sp_spawn_now = FALSE;

	for(sp = 0; sp < bm->K_num_tot_sp; sp++){

		sp_spawn_period = (int)(FunctGroupArray[sp].speciesParams[spawn_period_id]);
		sp_spawn_now = 0;

		switch(FunctGroupArray[sp].groupType){
		case AGE_STRUCTURED:
			/* Vertebrates */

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

			break;
		case AGE_STRUCTURED_BIOMASS:
			/* Check both cohorts */
			for(cohort=0; cohort < FunctGroupArray[sp].numCohorts; cohort++){
				wrap_spawn = 0;
				sp_spawn_start = FunctGroupArray[sp].SpawnNow[cohort];
				sp_spawn_end = sp_spawn_start + sp_spawn_period;
				if(sp_spawn_end > 364){
					sp_spawn_end -= 364;
					wrap_spawn = 1;
				}

				if(!wrap_spawn && ((bm->TofY > sp_spawn_start) && (bm->TofY <= sp_spawn_end))){
					sp_spawn_now = 1;
				}

				if(wrap_spawn && ((bm->TofY > sp_spawn_start) || (bm->TofY <= sp_spawn_end))){
					sp_spawn_now = 1;
				}
			}

			break;
		case BIOMASS:
			/* Do nothing */
			break;
		}
		FunctGroupArray[sp].speciesParams[spawn_now_id] = sp_spawn_now;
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
void Irrig_and_Turb(MSEBoxModel *bm, FPTYPE *Irrig, FPTYPE *Turb)
{
	FPTYPE Turb_enhance = 0, Irr_enhance = 0;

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
        int nz, FPTYPE tracerValue, FPTYPE divideValue, FPTYPE multValue)
{
    FPTYPE tracertoDL;
    FPTYPE dummy;
    int flagimposecatch, flag_sp;
    int nf;

    flagimposecatch = (int)(FunctGroupArray[guild].speciesParams[flagimpose_id]);

    flag_sp = (int)(FunctGroupArray[guild].speciesParams[flag_id]);

    FunctGroupArray[guild].processProps[cohort].dead = 0.0;

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
   		fprintf(llogfp, "updateCatch parameters: sp_id = %d, cohort = %d, maxdeep = %d, totaldeep = %d, nz = %d, tracerValue = %.20e, divideValue = %.20e, multValue = %.20e\n",
   			guild ,cohort, maxdeep, totaldeep, nz, tracerValue, divideValue, multValue);
    }

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "updateCatch parameters: sp_id = %d, cohort = %d, maxdeep = %d, totaldeep = %d, nz = %d, tracerValue = %.20e, divideValue = %.20e, multValue = %.20e\n",
			guild ,cohort, maxdeep, totaldeep, nz, tracerValue, divideValue, multValue);
	}

    if(flag_sp && ((tracerValue > bm->min_pool) || flagimposecatch)){
        Fishing_And_Bycatch(bm, llogfp, guild, cohort, tracerValue, 0.0, 1.0, bm->FishingResults,
            &dummy, &tracertoDL, maxdeep, totaldeep, nz);

        for(nf=0; nf<bm->K_num_fisheries; nf++){
            if(nf != recfish_id){
                bm->Catch[bm->current_box][guild][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id];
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

    if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
		fprintf(llogfp, "updateCatch outcomes: sp_id = %d, cohort = %d, FunctGroupArray[guild].processProps[cohort].dead = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].dead);
   }

}

void setFStat(MSEBoxModel *bm, FPTYPE *FstatPool, int fgIndex)
{
    int cohort;
    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
    {
        FstatPool[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] * bm->dt;
        FstatPool[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] * bm->dt;
    }
}

/**
 * \brief Get the area habitat of the given species/cohort.
 *
 *
 */
FPTYPE getAreaHab(MSEBoxModel *bm, int guild, int cohort)
{
    FPTYPE sp_likeREEF, sp_likeFLAT, sp_likeSOFT;
    FPTYPE area_hab;

    sp_likeREEF = bm->HABITATlike[guild][cohort][REEFcover_id];
    sp_likeFLAT = bm->HABITATlike[guild][cohort][FLATcover_id];
    sp_likeSOFT = bm->HABITATlike[guild][cohort][SOFTcover_id];

    area_hab = (sp_likeREEF * area_reef * BED_scale[reef_id]) +
        (sp_likeFLAT * area_flat * BED_scale[flat_id]) +
        (sp_likeSOFT * area_soft * BED_scale[soft_id]);

    return area_hab;
}
/**
 *	Pelagic Bacteria partitioning
 */
void calculatePelagicBactScale(MSEBoxModel *bm)
{
	FPTYPE PB, DR, DL;
	int flag_sp = (int)(FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].speciesParams[flag_id]);

	DL = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	DR = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	PB = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].totNTracers[0]];

	if(flag_sp){
		bm->atEcologyModule->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small_num);
		bm->atEcologyModule->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small_num);
	} else {
		bm->atEcologyModule->PB_DL = 0.0;
		bm->atEcologyModule->PB_DR = 0.0;
	}
}
/**
 *	Sediment Bacteria partitioning
 */
void calculateSedBactScale(MSEBoxModel *bm, int processType)
{
	FPTYPE BB, O2, DLsed, DRsed, hO_BB;
	int flag_sp = (int)(FunctGroupArray[bm->atEcologyModule->sedBactIndex].speciesParams[flag_id]);

	BB = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->sedBactIndex].totNTracers[0]];
	if(processType == SED){
		O2  = bm->atEcologyModule->localSed[Oxygen_i];
		DLsed = 1.0;
		DRsed = 1.0;
	}else{
		O2 = bm->atEcologyModule->localTracer[Oxygen_i];
		DLsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
		DRsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	}
	if(flag_sp){
		hO_BB = Oxygen(1, O2, 0.0, 0.0, FunctGroupArray[bm->atEcologyModule->sedBactIndex].speciesParams[mD_id]);
		bm->atEcologyModule->BB_DL = BB * Bact_stim * XBB_DL * hO_BB
			/ (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small_num);
		bm->atEcologyModule->BB_DR = BB * Bact_stim * XBB_DR * hO_BB
			/ (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small_num);
	} else {
		bm->atEcologyModule->BB_DL = 0.0;
		bm->atEcologyModule->BB_DR = 0.0;
	}
}
/**
 * \brief Calculate the BB_scale value to pass to the Eat() function.
 *
 *
 */
FPTYPE calculateBBScale(MSEBoxModel *bm, FILE *llogfp, int guild){

	FPTYPE avail_BB, BB_scale;

	Prey_Avail(bm, llogfp, guild,
			FunctGroupArray[guild].speciesParams[KDEP_id],
			bm->atEcologyModule->sDLscale,
			bm->atEcologyModule->sDRscale,
			bm->atEcologyModule->sDCscale, PREYinfo,
			&avail_BB);


	BB_scale = avail_BB * p_BBben;
	return BB_scale;

}
