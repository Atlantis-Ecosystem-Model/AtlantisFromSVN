/**
 \file
 \brief C file for running the movement routines in south east.
 \ingroup atecology
 File:		atmovement.c
 Created:	21/9/2004
 Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
 Based on work by Ouyang and Fulton for Port Phillip Bay
 Purpose:	C file for running the movement routines in south east.

 Revisions:  8/8/2004 Created msebiolmove.c from from the sebiolmove.c file

 23/8/2004 Parameter arrays generalised to simplify routines and
 remove switch statements for verebrate parameter definitions

 21/9/2004 Created atmovement.c from msebiolmove.c. And renamed
 FSL, FSO, FSF, FST and FSG to generic names so apply to
 other models/generic case.
 FSL -> FDC  (Ling -> Demersal_DC_Fish)
 FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 FSF -> FDB  (Flathead -> Demersal_B_Fish)
 FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 FSG -> SHB  (Gummy_Shark -> Shark_B)

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers.

 26/9/2004 Added invertebrate geographic migration to Invert_Migration()

 15/10/2004 Added BML and BFF.

 19/10/2004 Added Prawns

 24/10/2004 Added soft sediments

 26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG. Also
 added non-homogeneous sizes (so could have some differential
 effects of fishing pressure/closures on vertebrates at different
 locations

 5/11/2004 Removed KMIGa call from Total_Verts_And_Migration() and
 put into atbiolsetup

 7/12/2004 Added call to Check_Gape()

 29/3/2005 Added bm->DIN_id so can track "stock size" of DIN. Increased
 totbiom, totfishpop, totinitpop from bm->K_num_vert_sp + K_num_prey
 entries to bm->K_num_tot_sp to allow for the DIN entry.

 16/8/2005 Put in default case for all switch statements

 1/9/2005 Added multiple stock structure (horizontal and vertical)
 including ReturnStock entry for migration

 3/10/2005 Corrected multiple stock code (was getting artifical stock
 growth as normalisation incorrect) and added sp_amt so that don't
 process a group if less than one individual left in the model domain

 5/10/2005 Moved total abundance reporting code to Ecology_Calculate_Total_Abundance()
 in atbiology.c

 20/10/2005 Simplifed movement code to reduce number of loops (so
 easier to understand and more efficient to execute). Required
 some restructuring of initialisation points so initiliased before
 used at all. Needed to add checks to make sure stock structure
 has no artifical re-seeding

 17/8/2006 Fixed bug in localised recruitment case where was reinitialising
 recruit_hdistrib in each water layer not for each box.

 14/5/2008 Beth Fulton
 Fixed VERTfoodDead, VERTfoodAnimal and VERTfoodPlant - was only assigning
 last value as had a = not the necessary +=. Also fixed preyamt[DC_id]
 (was asigning to preyamt[n] instead).

 20/5/2008 Bec Gorton
 Fixed the VERTfoodAnimal set code. Adult values were not being set.

 26-05-2008 Bec Gorton
 Changed all references from bm->VERTind to the tracer arrays associated with
 each functional group.

 29-11-2008 Beth Fulton
 Added home-range based movement.

 2-12-2008 Beth Fulton
 Corrected storage of migrators in box0 (was updating at wrong point (i.e. every box
 instead of a final assignment after all boxes) and also needed to move the
 intialisation of avgsn etc accordingly


 20-01-2009 Bec Gorton
 Fixed the Ecology_Invert_Migration function. Changed all code in this function to
 use the K_num_tot_sp and then check the isVertebrate flag instead of using the
 K_num_vert_sp flag. Changed all code to use the Util_Get_Current_Stock_Index function.
 Change the code to use the number of cohorts stored with each functional group in the
 FunctGroupArray instead of the more generic K_num_cohorts. This will allow the user
 to vary the number of cohorts in the functional groups.
 Changed the code that calculates the preyamt array values in Total_Verts_And_Migration
 to loop over the functional groups instead of explicitly calculating the biomass of the
 invertebrate groups.
 Note: The water column groups are calculated first, then the sediment, then the epibenthic.
 We could change the code to loop over all groups and check the habitat_type but this results in
 a different result due to differences in the adding order. So will leave it as it is for now.

 11-05-2009 Bec Gorton
 Moved the num_migrate_id parameter from the cohort species parameters to the normal species
 parameters.

 10-06-2009 Bec Gorton
 Added the SEAGRASS invertebrate type.

 23-05-2009 Beth Fulton
 Trunk merge 1126 - Added tidal movement routines and checks

 15-12-2009 Bec Gorton
 Merged in trunk changes to get same movement outcomes.

 29-01-2010 Bec Gorton
 Updated the Calculate_Species_Clearance_Rate function to reflect a possible issue in the main code.
 Will need to check with Beth.
 Also updated code to use the renamed harvest functions.

 17-02-2010 Bec Gorton
 Removed the VERTfoodAnim, VERTfoodPlant and VERTfoodDead arrays as these can just be variables in Calculate_Species_Clearance_Rate.

 01-03-2010 Bec Gorton
 Added support for vertebrate larval dispersion in the movement code.
 larval_dispersal is now a valid localised recruitment option.

 5-04-2010 Beth Fulton
 Added expanded environmental forcing of movement and recruitment locations (envirodepend).

 ************************************************************************************

 Table 1. Summary of Model State Variables.

 Description	Symbol					Units
 ------------------              ------------
 Large phytoplankton				PL	mg N m-3
 Small phytoplankton	(pico)		PS	mg N m-3
 Dinoflagellates					DF	mg N m-3
 Seagrass						SG	mg N m-2
 Macroalgae						MA	mg N m-2
 Small planktivorous fish        FPS special
 Large planktivorous fish        FPL special
 Deep piscivorous fish           FVD special
 Shallow piscivorous fish        FVS special
 Other piscivorous fish          FVB special
 Large piscivorous fish (tuna)   FVT special
 Other tuna                      FVO special
 Migratory mesopelagics fish     FMM special
 Non-migratory mesopelagics fish FMN special
 Benthopelagics                  FBP special
 Herbivorous demersal fish       FDE special
 Shallow demersal fish           FDS special
 Other shallow demersal fish     FDB special
 Deep demersal fish              FDD special
 Other deep demersal fish        FDC special
 Longlived deep demersal fish    FDO special
 Flat deep demersal fish         FDF special
 Protected demersal fish         FDP special
 Miscellaneous demersal fish     FDM special
 Demersal sharks                 SHD special
 Other demersal sharks           SHB special
 Pelagic sharks                  SHP special
 Reef sharks                     SHR special
 Skates and rays                 SSK special
 Seabirds                        SB  special
 Penguins                        SP  special
 Reptiles						REP special
 Pinnipeds                       PIN special
 Baleen whales                   WHB special
 Small toothed whales            WHS special
 Toothed whales                  WHT special
 Dugongs                         WDG special
 Prawns                          PWN mg N m-3
 Cephalopods                     CEP mg N m-3
 Gelatinous zooplankton			ZG	mg N m-3
 Large carnivorous zooplankton	ZL	mg N m-3
 Mesozooplankton					ZM	mg N m-3
 Small zooplankton				ZS	mg N m-3
 Pelagic associated bacteria		PB	mg N m-2
 Sedimentary bacteria			BB	mg N m-2
 Meiobenthos						BO	mg N m-2
 Deposit feeders					BD	mg N m-2
 Benthic infaunal carnivores		BC	mg N m-2
 Benthic grazers					BG	mg N m-2
 Benthic filter feeders shallow	BFS	mg N m-2
 Benthic filter feeders deep		BFD	mg N m-2
 Other benthic filter feeders	BFF	mg N m-2
 Macrozoobenthos	shallow			BMS	mg N m-2
 Macrozoobenthos	deep			BMD	mg N m-2
 Megazoobenthos			        BML	mg N m-2
 Labile detritus					DL	mg N m-3
 Refractory detritus				DR	mg N m-3
 Carrion							DC	mg N m-3
 Dissolved organic nitrogen		DON	mg N m-3
 Ammonia							NH	mg N m-3
 Nitrate							NO	mg N m-3
 Dissolved silica				Si	mg Si m-3
 Biogenic silica					DSi	mg Si m-3
 Dissolved oxygen				O2	mg O m-3
 Light							IRR	W m-2

 Those marked with a + also have Si pool too.
 Those marked special have three pools, a sructural N (mg N individual-1),
 reserve N (mg N individual-1) and numbers (per box)
 *************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "atecology.h"
#include <atHarvestLib.h>

static int Invade_Spread(MSEBoxModel *bm, int sp, FILE *llogfp, int b, int nb, int k, double *dist );

static double Calculate_Migration_Proportion(MSEBoxModel *bm, FILE *llogfp, double dt, double start, double period, double IOBox){
	double migtime2;
	double migtemp = dt/86400.0;
	double x, y;

	if(IOBox == 0)
		return 0;

		/* Calculate the proportion that are coming back in this timesetp */
     if(k_migslow == 1){
			if(period > migtemp ){
				if(bm->TofY < start){
					x = 365.0 + bm->DayInYear - start;
				}
				else{
					x = bm->DayInYear - start;
				}

				y = period - x;

				migtime2 = ( migtemp * IOBox)/ ( x * (1-IOBox) + y);

			}else{
				migtime2 = 1.0;
			}
     }else{
			migtime2 = 1.0;
     }

     if(migtime2 > 1.0)
    	 migtime2 = 1.0;

     return migtime2;
}
 static double Calculate_Migration_Proportion_Back(MSEBoxModel *bm, FILE *llogfp, double dt, double back, double period){
	double migtemp = 86400.0/dt;
	double propStep = dt/86400.0;
	double migtime2;

	/* Calculate the proportion that are coming back in this timesetp */
	if(k_migslow == 1){
		if(period > propStep ){
			if(bm->TofY < back){
				migtime2 = 1.0 / (1.0 + (period - (365.0 + bm->DayInYear - back) - 1/migtemp) * migtemp);
			}else{
				migtime2 = 1.0 / (1.0 + (period - (bm->DayInYear - back) - 1/migtemp) * migtemp);
			}
		}else{
			migtime2 = 1.0;
		}
	}else{
		migtime2 = 1.0;
	}
	return migtime2;
 }

/**
 * \brief Calculate the clearance rate of the given cohort of the species in the ijth box.
 *
 *
 */
static double Calculate_Species_Clearance_Rate(MSEBoxModel *bm, FILE *llogfp, int sp, int cohort, int ij, double ***preyamt) {

	double step1, clear;
	int prey, chrtstage;
	double invertPreyAmount;
	double E1_sp = FunctGroupArray[sp].speciesParams[E1_id];
	double E2_sp = FunctGroupArray[sp].speciesParams[E2_id];
	double E3_sp = FunctGroupArray[sp].speciesParams[E3_id];
	double KDEP_sp = FunctGroupArray[sp].speciesParams[KDEP_id];
	double C_SP = 0;
	double mum_SP = 0;
	double VERTfoodAnim = 0.0;
	double VERTfoodPlant = 0.0;
	double VERTfoodDead = 0.0;

	C_SP = FunctGroupArray[sp].SP_C_per_day[cohort];
	mum_SP = FunctGroupArray[sp].mum_per_day[cohort];

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Calculate_Species_Clearance_Rate input parameters sp = %d, cohort = %d, E1_sp = %e, E2_sp = %e, E3_sp = %e, KDEP_sp = %e\n", sp,
				cohort, E1_sp, E2_sp, E3_sp, KDEP_sp);

		fprintf(llogfp, "SP_C = %.20e\n", C_SP);
		fprintf(llogfp, "mum= %.20e\n", mum_SP);
	}

	/* Get details of feeding preferences */
	if (cohort < FunctGroupArray[sp].speciesParams[age_mat_id])
		chrtstage = 0;
	else
		chrtstage = 1;

	/* Vertebrate prey - juvenile */
	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE) {
			if (FunctGroupArray[prey].isVertebrate == TRUE) {
				step1 = min(1.0, bm->pSPVERTeat[sp][prey][chrtstage][juv_id] / (bm->refuge_status[prey][ij][juv_id] + small_num));
				VERTfoodAnim += step1 * preyamt[prey][ij][juv_id];
			}
		}
	}
	/* Vertebrate prey - adult */
	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE) {
			if (FunctGroupArray[prey].isVertebrate == TRUE) {
				step1 = min(1.0, bm->pSPVERTeat[sp][prey][chrtstage][adult_id] / (bm->refuge_status[prey][ij][adult_id] + small_num));
				VERTfoodAnim += step1 * preyamt[prey][ij][adult_id];

			}
		}
	}

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		int preyID;
		double preyFlag;

#ifdef ORIGINAL_GROUP_ORDER
		preyID = groupMovementOrder[prey];
		if(preyID == -1)
			continue;
#else
		preyID = prey;
#endif
		invertPreyAmount = 0;
		preyFlag = FunctGroupArray[preyID].speciesParams[flag_id];
		if (FunctGroupArray[preyID].speciesParams[flag_id] == TRUE) {
			switch (FunctGroupArray[preyID].groupAgeType) {
			case AGE_STRUCTURED:
				/*Do nothing handled above */
				continue;
			case AGE_STRUCTURED_BIOMASS:
				/* the preyAmt values is a summation of adult and juv values so we don't need to worry about adding the cohort values.*/
				invertPreyAmount = FunctGroupArray[sp].pSPEat[0][preyID][wc_id] * preyamt[preyID][ij][0];
				VERTfoodAnim += (preyFlag * FunctGroupArray[sp].pSPEat[0][preyID][wc_id] * preyamt[preyID][ij][0]);
				break;
			case BIOMASS:
				invertPreyAmount = FunctGroupArray[sp].pSPEat[0][preyID][wc_id] * preyamt[preyID][ij][0];
				if (FunctGroupArray[preyID].habitatCoeffs[EPIFAUNA]  > 0) {
					invertPreyAmount = invertPreyAmount / (KDEP_sp + small_num);
				}

				switch (FunctGroupArray[preyID].groupType) {

					case SM_PHY:
						break;	/* TODO: Check with Beth */
					case LG_PHY:
				//	case SM_PHY:
					case DINOFLAG:
					case PHYTOBEN:
					case SEAGRASS:
					case MICROPHTYBENTHOS:
					case ICE_DIATOMS:
					case ICE_MIXOTROPHS:
						VERTfoodPlant += (preyFlag * invertPreyAmount);
						break;
					case LAB_DET:
						VERTfoodDead += (1.0 * invertPreyAmount);
						break;
					case CARRION:
						VERTfoodAnim += (1.0 * invertPreyAmount);
						break;
						/* original code does not include this! */
					case REF_DET:
						//VERTfoodDead += invertPreyAmount;
						break;
					default: /* All the rest */
						VERTfoodAnim += invertPreyAmount;
						break;
				}
				break;
			}

//			if(strcmp(FunctGroupArray[sp].groupCode, "SP") == 0 )
//				fprintf(bm->logFile, "After %s VERTfoodAnim = %.20e, invertPreyAmount = %.20e\n", FunctGroupArray[preyID].groupCode, VERTfoodAnim, invertPreyAmount);
		}
	}

	/* Feeding rates resulting from this level of food supply */
	clear = (VERTfoodAnim + VERTfoodPlant + VERTfoodDead) * C_SP
			/ (1.0 + (VERTfoodAnim * E1_sp + VERTfoodPlant * E2_sp + VERTfoodDead * E3_sp) * C_SP / mum_SP);

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(
				llogfp,
				"Calculate_Species_Clearance_Rate sp = %d, cohort = %d, box = %d, VERTfoodAnim[ij][cohort] = %.20e, VERTfoodPlant[ij][cohort] = %.20e, VERTfoodDead[ij][cohort] = %.20e, clear = %.20e, E1_sp = %e\n",
				sp, cohort, ij, VERTfoodAnim, VERTfoodPlant, VERTfoodDead, clear, E1_sp);
	}

	return clear;
}

/**
 * \brief Calculate the prey values. Determine tot numbers per cohort per species and total
 amount of each prey in each box.
 *
 *
 */
static void Calculate_Prey_Values(MSEBoxModel *bm, double ***preyamt, FILE *llogfp) {

	int ij, k, sp, stock_id, n, sn, rn, den, rij, rangeid, nid, pid;
	int spjmin, spjmax, spamin, spamax, preystage, age_mat;
	double cdepth, diff, relk;

	/* Determine tot numbers per cohort per species and total
	 amount of each prey in each box */

	for (ij = 0; ij < bm->nbox; ij++) {

		for (k = 0; k < bm->REEFcover_id; k++)
			bm->coveramt[k][ij] = 0.0;

		/* Determine initial biomasses */
		if (bm->boxes[ij].type != BOUNDARY) {
			cdepth = bm->boxes[ij].botz;
			diff = bm->wcnz - bm->boxes[ij].nz;
			for (k = 0; k < bm->boxes[ij].nz; k++) {

				/* Initialise whether species counted in this depth band */
				//Util_Init_2D_Int(counted, bm->K_num_tot_sp, bm->K_num_max_cohort, 0.0);

				/* Determine relative depth */
				relk = k + diff;
				for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

					if (FunctGroupArray[sp].habitatType == WC){
						/* Skip over groups not in the model */
						if (!(int) (FunctGroupArray[sp].speciesParams[flag_id]))
							continue;

						switch (FunctGroupArray[sp].groupAgeType) {
						case AGE_STRUCTURED:
							/* Identify the stock under consideration */
							stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);
							age_mat = FunctGroupArray[sp].speciesParams[age_mat_id];

							/* For each cohort */
							for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {

								counted[sp][n] = 0;
								/* Vertebrate numbers */
								sn = FunctGroupArray[sp].structNTracers[n];
								rn = FunctGroupArray[sp].resNTracers[n];
								den = FunctGroupArray[sp].NumsTracers[n];

								totden[sp][n] += bm->boxes[ij].tr[k][den];

								if(n < age_mat)
									preystage = juv_id;
								else
									preystage = adult_id;

								/**
								if ((bm->which_check == sp) && (bm->newmonth)) {
									fprintf(llogfp, "START Time: %e, %s-%d box%d-%d totden: %e, den: %.20e\n", bm->dayt, FunctGroupArray[sp].groupCode, n, ij, k,
											totden[sp][n], bm->boxes[ij].tr[k][den]);
								}
								**/

								/* Update home range information for those species using home ranges
								 Find proportion of population in home range x
								 As this is a 2D distribution then only do once for each box
								 (DO NOT do it for every layer)
								 */
								if (((int) (FunctGroupArray[sp].speciesParams[ddepend_move_id]) == homerange_move) && (k == 0)) {
									for (rij = 0; rij < bm->boxes[ij].HomeRangeInfo[sp].n; rij++) {
										rangeid = bm->boxes[ij].HomeRangeInfo[sp].ids[rij];
										bm->HomeRangeTotal[sp][n][rangeid] += bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij];

										//fprintf(llogfp,"Time: %e, box%d-%d %s-%d HR-%d (id: %d) num: %e, tot: %e\n",
										//	bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n, rij, rangeid, bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij], bm->HomeRangeTotal[sp][n][rangeid]);
									}
								}

								/* Split across stocks */
								init_stock_struct_prop[sp][n][stock_id] += bm->boxes[ij].tr[k][den];

								/* Determine size of vertebrates - divide by totden below to get final values (averages) */
								if (bm->boxes[ij].tr[k][den] > 0.0) {
									VERTinfo[sp][n][SN_id] += bm->boxes[ij].tr[k][sn] * bm->boxes[ij].tr[k][den];
									VERTinfo[sp][n][RN_id] += bm->boxes[ij].tr[k][rn] * bm->boxes[ij].tr[k][den];
									VERTinfo[sp][n][DEN_id] +=  bm->boxes[ij].tr[k][den];
								}

								/** Prey and refuges available **/
								/* Vertebrate prey */
								for (nid = 0; nid < bm->K_num_tot_sp; nid++) {
									if (FunctGroupArray[nid].speciesParams[flag_id] == TRUE && FunctGroupArray[nid].isVertebrate == TRUE) {
										if (!counted[sp][n] && FunctGroupArray[nid].pSPEat[0][sp][wc_id]) {

											spjmin = FunctGroupArray[nid].spMinMax[0];
											spjmax = FunctGroupArray[nid].spMinMax[1];
											spamin = FunctGroupArray[nid].spMinMax[2];
											spamax = FunctGroupArray[nid].spMinMax[3];

											/* The juv groups */
											if ((bm->boxes[ij].tr[k][sn] >= FunctGroupArray[nid].speciesParams[KLP_id] * bm->boxes[ij].tr[k][spjmin])
													&& (bm->boxes[ij].tr[k][sn] <= FunctGroupArray[nid].speciesParams[KUP_id] * bm->boxes[ij].tr[k][spjmax])) {

												// This was initially juv_id but that was an error as its the predator juvenile size dictating the test not the prey,
												// prey is dictated by n but the loop used in the clearance rate calculaiton assumes preystage for the third dim
												preyamt[sp][ij][preystage] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];
												counted[sp][n] = 1;
											}
											/* The adults */
											if ((bm->boxes[ij].tr[k][sn] >= FunctGroupArray[nid].speciesParams[KLP_id] * bm->boxes[ij].tr[k][spamin])
													&& (bm->boxes[ij].tr[k][sn] <= FunctGroupArray[nid].speciesParams[KUP_id] * bm->boxes[ij].tr[k][spamax])) {

												// This was initially adult_id but that was an error as its the predator adult size dictating the test not the prey,
												// prey is dictated by n but the loop used in the clearance rate calculaiton assumes preystage for the third dim
												preyamt[sp][ij][preystage] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];
												counted[sp][n] = 1;
											}

											//fprintf(bm->logFile, "pred: %s ij: %d prey %s-%d stage: %d counted: %d sn = %.20e rn = %.20e den = %.20e preyamt[juv_id] = %.20e\n",
											//		FunctGroupArray[nid].groupCode, ij, FunctGroupArray[sp].groupCode, n, preystage, counted[sp][n], bm->boxes[ij].tr[k][sn], bm->boxes[ij].tr[k][rn], bm->boxes[ij].tr[k][den], preyamt[sp][ij][preystage]);

										}
									}
								}
							}

							break;
						case AGE_STRUCTURED_BIOMASS:	/* Intentional follow through */
						case BIOMASS:
							for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
								preyamt[sp][ij][0] += bm->boxes[ij].tr[k][FunctGroupArray[sp].totNTracers[n]];
							}
							break;
						}
					}
				}

			}

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE){
					if (FunctGroupArray[sp].habitatType == SED || FunctGroupArray[sp].groupType == CARRION) {
						if(FunctGroupArray[sp].groupAgeType == BIOMASS){
							for (k = 0; k < bm->boxes[ij].sm.nz; k++) {
								preyamt[sp][ij][0] += bm->boxes[ij].sm.tr[k][FunctGroupArray[sp].totNTracers[0]];
							}
						}
					}
				}
			}

			/* Epibenthos and benthic biogenic habitat coverage - use epi call here
			 for epibenthos values instead of tracer value array as easier to
			 access and no difference in value as yet (no invertebrate movement yet)
			 */

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE){
					if (FunctGroupArray[sp].habitatType == EPIFAUNA) {
						switch (FunctGroupArray[sp].groupAgeType) {
						case AGE_STRUCTURED:
							/* Do nothing */
							break;
						case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
						case BIOMASS:
							for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
								preyamt[sp][ij][0] += bm->boxes[ij].epi[FunctGroupArray[sp].totNTracers[n]];
							}
							break;
						}
					}
				}
			}
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE){
					if (FunctGroupArray[sp].isCover == TRUE) {
						pid = FunctGroupArray[sp].CoverTracer;
						n = FunctGroupArray[sp].coverID;
						bm->coveramt[n][ij] += bm->boxes[ij].epi[pid];
					}
				}
			}

			/** Assess the environment (to account for habitat depdendency due to
			 refuges not just diet requirements **/
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if(FunctGroupArray[sp].speciesParams[flag_id]){
					if (FunctGroupArray[sp].isVertebrate == TRUE) {

						/* Skip over groups not in the model */
						if (! (int) (FunctGroupArray[sp].speciesParams[flag_id]))
							continue;

						Vertebrate_Assess_Enviro(bm, sp, ij, bm->coveramt, cdepth, llogfp);
					}
				}
			}
		}
	}
}

/**
 *	\brief This routine calculates any movements by vertebrates
 *	(horizontal or vertical)
 */
void Ecology_Total_Verts_And_Migration(MSEBoxModel *bm, double dt, FILE *llogfp) {
	int ij, k, n, qrt, sp, flagmother, diff, relk, flagsp, /*spjmin, spjmax, spamin =
	 0, spamax,*/age_mat, sp_ddepend_move, day_part, localised_recruit, sn, rn, den, pid, mig_done, spmigrate, bearlive, stage,
			flagimposecatch, stock_id = -1, spupdatemig, i, do_debug, recalc_needed, decdis, do_debug2, sp_feed_while_spawn, sp_spawn_now,
			flagchannel, desired_chrt, nf, flagcontract_sp;
	double ldayt = bm->t / 86400.0;
	double migtemp = 86400.0 / dt;
	int maxij = bm->K_num_stocks_per_sp;

	double clear, E1_sp, spSpeed, vertdistrib, mignum, mignum_actual, spawnmove = 1.0, totmig, totad, midpoint,
			FSMG_grow, migtime, oldden, totdenom, min_temp_sp, max_temp_sp, maxstock, min_spawntemp_sp, max_spawntemp_sp, temp_effect, finalmig,
			avgsn, avgrn, dynsn, dynrn, min_salt_sp, max_salt_sp, min_O2_sp, current_enviro, min_spawnsalt_sp, max_spawnsalt_sp, salt_effect,
			o2_effect, contract_sp, pH_scale;
	int enviro_depend = 0;
	int **counted;
	int rij, rangeid;
	double nbox_spread;
	int adbox, chkbox;
	double prop_range;
	int prij, rrid;
	double ***preyamt;
	double **boxden;
	double ****currentden;
	double **leftden;
	double sp_amt;
	double *totboxden;
	double *totroc;
	double migProp;
	double migtime2;
	double some_ice = 0.0, ice_effect;
	int migrateNow;


	counted = Util_Alloc_Init_2D_Int(bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);

	if (bm->debug && (((bm->debug > debug_eat) || ((bm->debug > debug_spawn) && (bm->debug < debug_biom))) && (bm->dayt >= bm->checkstart)))
		do_debug = 1;
	else
		do_debug = 0;

	if (bm->flagtempdepend || bm->flagsaltdepend || bm->flagO2depend)
		enviro_depend = 1;

	mig_done = 0;

	if (verbose)
		printf("Dealing with migration\n");

	/* Determine current date and metabolic parameter values.
	 Bases everything on the latitude of box 0, so don't have to worry
	 about accidently calling a box that isn't in the geometry being used. */
	midpoint = bm->boxes[1].inside.y;

	Parameter_Q10(bm, &bm->boxes[1], ldayt, 1, 0, bm->boxes[1].nz - 1, midpoint, wc_id, llogfp);

	day_part = bm->flagday; // 1 = day time, 0 = night time
	qrt = bm->QofY;

	/* Initialise local arrays */
	totboxden = Util_Alloc_Init_1D_Double(bm->K_num_max_cohort, 0.0);
	Util_Init_2D_Double(bm->targetspbiom, bm->K_num_tot_sp, bm->nbox, 0.0);
	Util_Init_2D_Double(totden, bm->K_num_tot_sp, bm->K_num_max_cohort, 0.0);
	currentden = Util_Alloc_Init_4D_Double(bm->nbox, bm->wcnz, bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	Util_Init_4D_Double(newden, bm->K_num_tot_sp, bm->K_num_max_cohort, bm->wcnz, bm->nbox, 0.0);
	Util_Init_3D_Double(VERTinfo, bm->K_num_tot_sp, bm->K_num_max_cohort, 3, 0.0);
	Util_Init_3D_Double(init_stock_struct_prop, bm->K_num_tot_sp, bm->K_num_max_cohort, bm->K_num_stocks_per_sp, 0.0);
	Util_Init_3D_Double(bm->stock_struct_prop, bm->K_num_tot_sp, bm->K_num_max_cohort, bm->K_num_stocks_per_sp, 0.0);

	Util_Init_3D_Double(bm->HomeRangeTotal, bm->K_num_homerange, bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	preyamt = Util_Alloc_Init_3D_Double(2, bm->nbox, bm->K_num_tot_sp, 0.0);
	boxden = Util_Alloc_Init_2D_Double(bm->K_num_max_cohort, bm->nbox, 0.0);
	leftden = Util_Alloc_Init_2D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	totroc = Util_Alloc_Init_1D_Double(bm->K_num_max_cohort, 0.0);

	/* Determine tot numbers per cohort per species and total
	 amount of each prey in each box of the bay. Will update the totden array. */
	Calculate_Prey_Values(bm, preyamt, llogfp);

	/* Check for desired cohorts for each fishery */
	if (bm->flag_fisheries_on) {
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {
				for (nf = 0; nf < bm->K_num_fisheries; nf++) {
					bm->SP_FISHERYprms[sp][nf][larger_extant_id] = 0.0;
					desired_chrt = (int) (bm->SP_FISHERYprms[sp][nf][desired_chrt_id]);
					for (n = desired_chrt; n < FunctGroupArray[sp].numCohorts; n++) {
						if (totden[sp][n] > bm->min_dens) {
							bm->SP_FISHERYprms[sp][nf][larger_extant_id] = 1.0;
						}
					}
				}
			}
		}
	}
	if (do_debug && (bm->move_check < no_move_check) && (bm->move_check < bm->K_num_tot_sp)) {
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {
				if (sp == bm->move_check) {
					//if(bm->which_check == sp){
					fprintf(llogfp, "guild: %s, time: %e, ", FunctGroupArray[sp].groupCode, bm->dayt);
					for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
						fprintf(llogfp, "stotden[%s][%d]: %e, ", FunctGroupArray[sp].groupCode, n, totden[sp][n]);
					}
					fprintf(llogfp, "\n");
				}
			}
		}
	}

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			flagimposecatch = (int) (FunctGroupArray[sp].speciesParams[flagimpose_id]);
			flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);

			if (bm->debug && (((bm->debug == debug_migrate) || (bm->debug == debug_age)) && (((sp == bm->which_check) && (bm->dayt > bm->checkstart))
					|| (bm->which_check > bm->K_num_tot_sp)))) {
				do_debug2 = 1;
			} else{
				do_debug2 = 0;
			}

			/* Skip over groups not in the model */
			if (!flagsp)
				continue;

			/* Finish finding new structural and reserve weights for each fish group - weight each box's
			 relative contribution by the relative amount of the population in that box */
			recalc_needed = 0;
			decdis = 0;
			for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
				if (totden[sp][n] > bm->min_dens) {
					VERTinfo[sp][n][SN_id] /= totden[sp][n];
					VERTinfo[sp][n][RN_id] /= totden[sp][n];
				} else {
					VERTinfo[sp][n][SN_id] = bm->min_pool;
					VERTinfo[sp][n][RN_id] = bm->min_pool;
				}
				dynsn = VERTinfo[sp][n][SN_id];
				dynrn = VERTinfo[sp][n][RN_id];

				if (flagimposecatch || bm->flaghighgrading) {
					/* Check if catch distribution recalculation needed */
					mignum = 0;
					for (ij = 0; ij < FunctGroupArray[sp].speciesParams[num_migrate_id]; ij++) {
						mignum += Migration[sp][ij][n][DEN_id] * (Migration[sp][ij][n][SN_id] + Migration[sp][ij][n][RN_id]);
					}

					if ((totden[sp][n] + mignum) < (bm->min_dens * bm->nbox * 2)) {
						/* Fallen to negligible levels so recalc */
						if (!bm->pSPcheck[sp][n]) {
							recalc_needed = 1;
							decdis = 1;
						}
					} else {
						/* Risen again so reset */
						if (bm->pSPcheck[sp][n]) {
							recalc_needed = 1;
							decdis = 0;
						}
					}
				}

				/* Sort out home range proportions */
				for (rij = 0; rij < bm->K_num_homerange; rij++) {
					bm->HomeRangeTotal[sp][n][rij] /= (totden[sp][n] + small_num);

					//if(sp == REP_id)
					//	fprintf(llogfp,"Time: %e, %s-%d rij: %d, tot: %e (totden: %e, orig_val: %e)\n", bm->dayt, FunctGroupArray[sp].groupCode, n, rij, bm->HomeRangeTotal[sp][n][rij], totden[sp][n], orig_val);
				}
			}

			/* Recalculate time series catch distributions if necessary */
			if (recalc_needed) {
				Harvest_Recalc_Time_Series_Distrib(bm, totden, sp, decdis, llogfp);
			}

			/* Update information to take into account returning migrants (if any) */
			age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);
			spmigrate = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);

			/* Loop over each of the migrations for this group */
			for (ij = 0; ij < spmigrate; ij++) {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					if (n < age_mat)
						pid = 0;
					else
						pid = 1;

					/**/
					 if(do_debug2){
						fprintf(llogfp, "Time %d, Species %s:%d. spmigrate = %d, Period = %e, Back = %d\n",
								bm->TofY, FunctGroupArray[sp].groupCode, n, spmigrate, MigrateIO[sp][pid][ij][Period_id],
								MigrateBack[ij][pid][sp]);
					 }
					/**/


					migrateNow = 0;

					if(MigrateIO[sp][pid][ij][Period_id] > 0){

						if(((MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id]) > 365)
								&& bm->TofY < (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id] - 365.0))	{

							if(bm->TofY >  MigrateBack[ij][pid][sp] || bm->TofY < (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id]))
								migrateNow = 1;
						}else{
							if((bm->TofY >= MigrateBack[ij][pid][sp]) && (bm->TofY < (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id])))
								migrateNow = 1;
						}
					}

					/* Migrating species returing to the model */
					if (migrateNow && (bm->t / 86400.0 > 0.0)) {

						/**
						 if(do_debug2){
						 fprintf(llogfp,"Time: %e, %s-%d mig-%d, TofY: %d, MigBack: %d, MigPeriod: %e, FinalMigBack: %e\n",
						 bm->dayt, FunctGroupArray[sp].groupCode, pid, ij, bm->TofY, MigrateBack[ij][pid][sp], MigrateIO[sp][pid][ij][Period_id], MigrateBack[ij][pid][sp]+MigrateIO[sp][pid][ij][Period_id]);
						 }
						 **/

						migtime2 = Calculate_Migration_Proportion_Back(bm, llogfp, dt, MigrateBack[ij][pid][sp], MigrateIO[sp][pid][ij][Period_id]);

						/* Update numbers for returning migrants and then update overall size,
						 based on contributions from returning migrants */

						if (MigrateBack[ij][pid][sp] > MigrateAway[ij][pid][sp]){
							migtime = MigrateBack[ij][pid][sp] - MigrateAway[ij][pid][sp];
						}else{
							migtime = 364 - MigrateAway[ij][pid][sp] + MigrateBack[ij][pid][sp];
						}

						/**
						 if(do_debug2){
						 	 fprintf(llogfp, "sp %s, spmigrate: %d, MigrateBack: %d, period: %e\n",
						 	 FunctGroupArray[sp].groupCode, spmigrate, MigrateBack[ij][pid][sp], MigrateIO[sp][pid][ij][Period_id]);
						 }
						 **/
						if(do_debug2){
							fprintf(bm->logFile, "%s bm->TofY = %d, prop = %e,period = %e, migtemp = %e, migrateBack = %d, away = %d\n",
									 FunctGroupArray[sp].groupCode, bm->TofY, migtime2, MigrateIO[sp][pid][ij][Period_id],
									 migtemp, MigrateBack[ij][pid][sp], MigrateAway[ij][pid][sp]);
						}

						/* Migrants coming in. For all years after the first year the values
						 are based on populations that migrated out of the model domain previously.
						 For migrations back in the first year values from KMIG are used
						 (fed into Migration matrix in biolsetup) */
						oldden = totden[sp][n];
						//mignum = Migration[sp][ij][n][DEN_id] / (1.0 + k_migslow * (MigrateIO[sp][pid][ij][Period_id] * migtemp - 1));
						mignum = Migration[sp][ij][n][DEN_id] * migtime2;
						Migration[sp][ij][n][DEN_id] -= mignum;

						/* Actual numbers returning - corrected for losses while away */
						mignum_actual = MigrateIO[sp][pid][ij][FSM_id] * mignum;
						totden[sp][n] += mignum_actual;

						/**
						 if(do_debug2){
							 fprintf(llogfp, "Time: %e, sp %s (cohort %d), migration: %e, FSM: %e, mignum: %e, mignum_actual = %e\n",
									 bm->dayt, FunctGroupArray[sp].groupCode, n, Migration[sp][ij][n][DEN_id], MigrateIO[sp][pid][ij][FSM_id], mignum, mignum_actual);

						 }
						 **/

						/* Split across stocks */
						stock_id = (int) (MigrateIO[sp][pid][ij][returnstock_id]) - 1;
						if (stock_id < 0) {
							/* Homogeneously spread across stocks */
							maxstock = FunctGroupArray[sp].speciesParams[numstock_id];
							for (k = 0; k < maxstock; k++)
								init_stock_struct_prop[sp][n][k] += (mignum_actual / maxstock);
						} else{
							/* Directed to a specific stock */
							init_stock_struct_prop[sp][n][stock_id] += mignum_actual;
						}

						/**/
						 if(do_debug2){
							fprintf(llogfp, "Time: %e, sp %s (cohort %d), num returning: %e\n",
								bm->dayt, FunctGroupArray[sp].groupCode, n, mignum_actual);
						 }
						 /**/

						/* Adjust average size to account for fact not all those who migrate out return (FSM_sp)
						 and growth during the intervening period - rather than add extra parameters
						 for this, assume that over the course of a year recover what is lost in spawning
						 so pro-rate that recovery for the period out side the model domain. Only exceptions
						 are juvenile FVO, which actively grow not just recover reserves during the period,
						 and baleen whales which on recover reserves in the summer migration as don't feed
						 in the winter.  */

						/**
						 if(do_debug2){
							 fprintf(llogfp,"Time: %e, oldSN: %e ", bm->dayt, VERTinfo[sp][n][SN_id]);
						 }
						 **/

						FSMG_grow = 1.0 + (MigrateIO[sp][pid][ij][FSMG_id] * migtime / 364.0) / X_RS;
						VERTinfo[sp][n][SN_id] = (VERTinfo[sp][n][SN_id] * oldden + Migration[sp][ij][n][SN_id] * FSMG_grow * mignum_actual) / (totden[sp][n]
								+ small_num);

						FSMG_grow = 1.0 + MigrateIO[sp][pid][ij][FSMG_id] * (migtime / 364.0);
						VERTinfo[sp][n][RN_id] = (VERTinfo[sp][n][RN_id] * oldden + Migration[sp][ij][n][RN_id] * FSMG_grow * mignum_actual) / (totden[sp][n]
								+ small_num);

						/**
						if(do_debug2){
							 fprintf(llogfp,"Time: %e, %s-%d newSN: %e (oldden: %e, MigSN: %e, FSMG: %e, mignum: %e, totden: %e)\n",
									 bm->dayt, FunctGroupArray[sp].groupCode, n, VERTinfo[sp][n][SN_id], oldden, Migration[sp][ij][n][SN_id], FSMG_grow, mignum, totden[sp][n]);
						 }
						**/

						/* Reset Migration matrix if all have returned or this migration period is over */
						if (Migration[sp][ij][n][DEN_id] < 0.0) {
							if (bm->flagavgmig) {
								Migration[sp][ij][n][SN_id] = 0.0;
								Migration[sp][ij][n][RN_id] = 0.0;
							}
							Migration[sp][ij][n][DEN_id] = 0.0;
						}

						if((MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id]) > 365.0){

							if(((bm->TofY + 1) < (MigrateBack[ij][pid][sp]) &&
									(bm->TofY + 1) >= (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id] - 365))){
								if (bm->flagavgmig) {
									Migration[sp][ij][n][SN_id] = 0.0;
									Migration[sp][ij][n][RN_id] = 0.0;
								}
								Migration[sp][ij][n][DEN_id] = 0.0;
							}
						}else{

							if (((bm->TofY + 1) > (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id]))){
								if (bm->flagavgmig) {
									Migration[sp][ij][n][SN_id] = 0.0;
									Migration[sp][ij][n][RN_id] = 0.0;
								}
								Migration[sp][ij][n][DEN_id] = 0.0;
							}
						}

						mig_done++;
					}
				}
			}
		}
	}

	/* Normalise proportion of total abundance in each stock */
	//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
	//		if (FunctGroupArray[sp].isVertebrate == TRUE) {
	//			sp_amt[sp] = 0;
	//
	//			flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);
	//
	//			/* Skip over groups not in the model */
	//			if (!flagsp) {
	//				continue;
	//			}
	//
	//			for (ij = 0; ij < maxij; ij++) {
	//				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
	//					bm->stock_struct_prop[sp][n][ij] = init_stock_struct_prop[sp][n][ij] / (totden[sp][n] + small_num);
	//					sp_amt[sp] += totden[sp][n];
	//
	//					/*
	//					 if(do_debug && (sp == bm->which_check)){
	//					 fprintf(llogfp,"%s-%d, stock: %d (of %e), prop_stock: %e\n",
	//					 FunctGroupArray[sp].groupCode, n, ij, FunctGroupArray[sp].speciesParams[numstock_id], bm->stock_struct_prop[sp][n][ij]);
	//					 }
	//					 */
	//				}
	//			}
	//		}
	//	}

	/* Movement of vertebrates */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {

			spmigrate = 0;
			bearlive = 0;
			flagmother = 0;
			localised_recruit = 0;
			sp_amt = 0;

			flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);

			/* If which check is greater than all funct groups then show debugging for all groups */
			if (bm->debug && ((bm->debug == debug_migrate)
					&& (((sp == bm->which_check) && (bm->dayt > bm->checkstart)) || (bm->which_check > bm->K_num_tot_sp)))) {
				do_debug2 = 1;
			} else
				do_debug2 = 0;

			/* Skip over groups not in the model */
			if (!flagsp)
				continue;

			/* if a group doesn't move vertically or horizontally then skip */
			if(FunctGroupArray[sp].isMobile == FALSE && FunctGroupArray[sp].sp_geo_move == FALSE)
				continue;

			/* Normalise proportion of total abundance in each stock */
			for (ij = 0; ij < maxij; ij++) {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					bm->stock_struct_prop[sp][n][ij] = init_stock_struct_prop[sp][n][ij] / (totden[sp][n] + small_num);
					sp_amt += totden[sp][n];

					/*
					 if(do_debug && (sp == bm->which_check)){
					 */
					if(do_debug2){
						 fprintf(llogfp,"%s-%d, stock: %d (of %e), prop_stock: %e\n",
							 FunctGroupArray[sp].groupCode, n, ij, FunctGroupArray[sp].speciesParams[numstock_id], bm->stock_struct_prop[sp][n][ij]);
					}
					 /**/
				}
			}

			/* If non present (less than one individual present in entire system) then skip ahead */
			if (sp_amt < 1.0) {
				if (do_debug && (sp == bm->move_check))
					fprintf(llogfp, "No %s present so skipping ahead (%e)\n", FunctGroupArray[sp].groupCode, sp_amt);
				continue;
			}

			for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
				/* Initialise totnumber being distributed */
				totboxden[n] = 0.0;
			}

			/* Note that this use of growth rate and clearance parameters is based only
			 on the default Holling type feeding relation and on surface temperatures. This
			 would need to change if other feeding types are used regularly and if depth related
			 changes in feeding efficiency guiding feeding depths */
			sp_ddepend_move = (int) (FunctGroupArray[sp].speciesParams[ddepend_move_id]);
			age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);
			spSpeed = FunctGroupArray[sp].speciesParams[Speed_id];
			min_temp_sp = FunctGroupArray[sp].speciesParams[min_move_temp_id];
			max_temp_sp = FunctGroupArray[sp].speciesParams[max_move_temp_id];
			min_spawntemp_sp = FunctGroupArray[sp].speciesParams[min_spawn_temp_id];
			max_spawntemp_sp = FunctGroupArray[sp].speciesParams[max_spawn_temp_id];
			min_salt_sp = FunctGroupArray[sp].speciesParams[min_move_salt_id];
			max_salt_sp = FunctGroupArray[sp].speciesParams[max_move_salt_id];
			min_spawnsalt_sp = FunctGroupArray[sp].speciesParams[min_spawn_salt_id];
			max_spawnsalt_sp = FunctGroupArray[sp].speciesParams[max_spawn_salt_id];
			min_O2_sp = FunctGroupArray[sp].speciesParams[min_O2_id];

			localised_recruit = (int) (FunctGroupArray[sp].speciesParams[flaglocalrecruit_id]);
			bearlive = (int) (FunctGroupArray[sp].speciesParams[flagbearlive_id]);
			flagmother = (int) (FunctGroupArray[sp].speciesParams[flagmother_id]);

			sp_feed_while_spawn = (int) (FunctGroupArray[sp].speciesParams[feed_while_spawn_id]);
			sp_spawn_now = (int) (FunctGroupArray[sp].speciesParams[spawn_now_id]);

			flagchannel = (int) (FunctGroupArray[sp].speciesParams[flagchannel_id]);

			spupdatemig = 0;

			spmigrate = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);


			/* Make parameter adjustments due to acidification */
			if(bm->use_pHfiles){
				flagcontract_sp = FunctGroupArray[sp].speciesParams[flagcontract_tol_id];
				pH_scale = (FunctGroupArray[sp].pHcorr - 1.0);
				if( flagcontract_sp  && (pH_scale > 0.0)) {
					contract_sp = FunctGroupArray[sp].speciesParams[contract_tol_id];
					min_temp_sp += contract_sp * pH_scale;
					max_temp_sp -= contract_sp * pH_scale;
					min_spawntemp_sp += contract_sp * pH_scale;
					max_spawntemp_sp -= contract_sp * pH_scale;
				}
			}

			/* if this group moves vertically only then work out existing % in each box */
			if(FunctGroupArray[sp].isMobile == TRUE && FunctGroupArray[sp].sp_geo_move == FALSE){
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					den = FunctGroupArray[sp].NumsTracers[n];

					/* Get details of feeding preferences */
					for (ij = 0; ij < bm->nbox; ij++) {
						boxden[ij][n] = 0;

						if (bm->boxes[ij].type != BOUNDARY) {
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								boxden[ij][n] += bm->boxes[ij].tr[k][den];
							}
						}

						boxden[ij][n]= boxden[ij][n]/(totden[sp][n] + small_num);
					}
				}
			}

			/* For forage and density dependent movement determine ideal forage locations */
			/* if this group is not vertically mobile then need the currentden for use in Get_Vertical_Distribution() */
			if (sp_ddepend_move > perscribed_move || FunctGroupArray[sp].isMobile == FALSE) {

				/* Get general parameter values for density- and food-dependent movement,
				 cohort specific ones are dealt with below. Note that this use of growth rate
				 and clearance parameters is based only on the default Holling type feeding
				 relation and on surface temperatures. This would need to change if other
				 feeding types are used regularly and if depth related
				 changes in feeding efficiency guiding feeding depths */

				E1_sp = FunctGroupArray[sp].speciesParams[E1_id];

				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					den = FunctGroupArray[sp].NumsTracers[n];

					/* Initialise totroc */
					totroc[n] = 0.0;

					/* Get details of feeding preferences */
					for (ij = 0; ij < bm->nbox; ij++) {
						/* Initialise density record */
						boxden[ij][n] = 0.0;

						/* Initilaise home range information for those species using home ranges */
						if (sp_ddepend_move == homerange_move) {
							for (rij = 0; rij < bm->boxes[ij].HomeRangeInfo[sp].n; rij++) {
								rangeid = bm->boxes[ij].HomeRangeInfo[sp].ids[rij];
								bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij] = 0.0;
							}
						}

						if (bm->boxes[ij].type != BOUNDARY) {
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								currentden[sp][n][k][ij] = bm->boxes[ij].tr[k][den] / (totden[sp][n] + small_num);
							}
							if (sp_ddepend_move > sedentary_move) {

								/* Calculate potential growth as an index of habitat suitability */
								clear = Calculate_Species_Clearance_Rate(bm, llogfp, sp, n, ij, preyamt);

								//roc[ij][n] = E1_sp * clear;

								if (((-1.0 * bm->boxes[ij].botz) > FunctGroupArray[sp].speciesParams[mindepth_id]) && ((-1.0 * bm->boxes[ij].botz)
										< FunctGroupArray[sp].speciesParams[maxdepth_id])) {
									roc[ij][n] = E1_sp * clear;
								} else {
									roc[ij][n] = 0.0;
								}

								switch (bm->flagroc) {
								case no_ddepend_id: /* No forage- and density- dependent movement so do nothing */
									break;
								case step_ddepend_id: /* Threshold breakpoint - base comparison vs average
								 sized individual */
									if (roc[ij][n] > (k_roc_food * VERTinfo[sp][n][SN_id]))
										/* If good feed area will clump */
										roc[ij][n] = roc[ij][n] * roc_wgt;
									else
										/* If poor feed area will disperse */
										roc[ij][n] = roc[ij][n] / roc_wgt;
									break;
								case decay_ddepend_id: /* Exponentially decaying effects */
									roc[ij][n] = exp(-1.0 / (roc[ij][n] + small_num));
									break;
								default:
									quit("No such forage ideal distrib model defined - how did it get here in the vertebrate migration routine?\n");
									break;
								}

								/* Scale outcome based on own refuge_status of local habitat */
								if (bm->flaghabdepend) {
									if (n < age_mat)
										roc[ij][n] *= bm->refuge_status[sp][ij][0];
									else
										roc[ij][n] *= bm->refuge_status[sp][ij][1];
								}

								/* Calculate total potential growth across entire area for each species */
								totroc[n] += roc[ij][n];
							}

							if (sp_ddepend_move == sticky_ddepend) {
								/* If using 'sticky' density dependent movement determine what proportion has to move
								 then move them. Use average sized individual for comparison purposes */
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									if ((flagmother > 0) && (n < age_mat)) {
										if ((roc[ij][age_mat] / roc_wgt) > (k_roc_food * VERTinfo[sp][n][SN_id])) {
											boxden[ij][n] += currentden[sp][n][k][ij];
											totboxden[n] += currentden[sp][n][k][ij];
										}
									} else {
										if ((roc[ij][n] / roc_wgt) > (k_roc_food * VERTinfo[sp][n][SN_id])) {

											boxden[ij][n] += currentden[sp][n][k][ij];
											totboxden[n] += currentden[sp][n][k][ij];
										}
									}
								}
							} else if (sp_ddepend_move == sedentary_move) {
								/* Sedentary apart from vertical movement determine current distribution */
								if (!bm->t) { /* At startup read it in from fixed spatial distributions */
									if (n < age_mat)
										boxden[ij][n] = bm->distrib[ij][0][0][sp];
									else
										boxden[ij][n] = bm->distrib[ij][0][1][sp];
								} else {
									for (k = 0; k < bm->boxes[ij].nz; k++) {
										boxden[ij][n] += currentden[sp][n][k][ij];
									}
								}
							}

							if ((!sp_feed_while_spawn && sp_spawn_now) && (sp_ddepend_move == switch_ddepend)) {
								/* If using the case where using forage distribution when not spawning and perscribed
								 spawning distribution in the spawning distribution, then if in spawning season set
								 roc contribution to 1.0 (set roc = 1.0 + small_num as the equation is roc / (totroc + small_num))
								 */
								roc[ij][n] = 1.0 + small_num;
								totroc[n] = 1.0;
							}
						}
					}
				}
			}

			/* If using 'sticky' density dependent movement start by determining
			 leftden and reinitialising totboxden */
			if (sp_ddepend_move == sticky_ddepend) {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					leftden[sp][n] = 1.0 - totboxden[n];
					if (leftden[sp][n] < 0.0)
						leftden[sp][n] = 0.0;
					else if (leftden[sp][n] > 1)
						leftden[sp][n] = 1.0;
					totboxden[n] = 0.0;
					/* Initialise the stock sums */
					for (k = 0; k < bm->K_num_stocks_per_sp; k++) {
						init_stock_struct_prop[sp][n][k] = 0.0;
					}
				}
			} else {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					/* Initialise totnumber being distributed */
					totboxden[n] = 0.0;
					/* Initialise the stock sums */
					for (k = 0; k < bm->K_num_stocks_per_sp; k++) {
						init_stock_struct_prop[sp][n][k] = 0.0;
					}
				}
			}

			/* Determine final movement distributions */
			for (ij = 0; ij < bm->nbox; ij++) {
				if (bm->boxes[ij].type != BOUNDARY) {

					Get_Vertical_Distribution(bm, ij, sp, currentden, enviro_depend, day_part, -1, llogfp);

					/* Get final distributions per box and stock */
					diff = bm->wcnz - bm->boxes[ij].nz;
					for (k = 0; k < bm->boxes[ij].nz; k++) {
						relk = k + diff;
						stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

						for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
							sp_spawn_now = FunctGroupArray[sp].speciesParams[spawn_now_id];

							if (n < age_mat)
								stage = 0;
							else
								stage = 1;

							/* Update stored vertdistrib value - so can condition catch timeseries if need be */
							bm->boxes[ij].vert_vdistrib[sp][stage][k] = tempdistrib[k][stage];

							/* Allow for vertical movement only */
							if(FunctGroupArray[sp].sp_geo_move == FALSE){
								if (n < age_mat) {
									vertdistrib = tempdistrib[k][juv_id];
								}else{
									vertdistrib = tempdistrib[k][adult_id];

								}
								/* percentage in this layer is vertical dist * percentage in this box. Means no H movement but allows for V movement. */
								newden[sp][n][k][ij] = vertdistrib * boxden[ij][n];

							}else{

								switch (sp_ddepend_move) {
								case weight_ddepend:
								case switch_ddepend:

									/* If using weighted density dependent movement (weights slow movement but still drift
									 as if ideal free distributed then determine ideal distribution */
									/* FIX -- may want to have depth based on roc too not just always at optimal,
									 otherwise with conditions change may not see distribution changes */
									if (n < age_mat) {
										vertdistrib = tempdistrib[k][juv_id];

										/* Find other migration pressure */
										if (sp_ddepend_move != switch_ddepend) {
											if (qrt < 3)
												spawnmove = bm->HowFar * (bm->distrib[ij][qrt + 1][0][sp] - bm->distrib[ij][qrt][0][sp])
														+ bm->distrib[ij][qrt][0][sp];
											else
												spawnmove = bm->HowFar * (bm->distrib[ij][0][0][sp] - bm->distrib[ij][qrt][0][sp]) + bm->distrib[ij][qrt][0][sp];
										} else {
											/* If case where use perscribed spawning movement in spawning season and juvenile
											 then assume always use forage dependent movement alone, so set spawn_move = 1.0 so
											 that it makes no contribution.
											 */
											spawnmove = 1.0;
										}
									} else {
										vertdistrib = tempdistrib[k][adult_id];

										if ((!sp_feed_while_spawn && sp_spawn_now) || (sp_ddepend_move != switch_ddepend)) {
											if (qrt < 3)
												spawnmove = bm->HowFar * (bm->distrib[ij][qrt + 1][1][sp] - bm->distrib[ij][qrt][1][sp])
														+ bm->distrib[ij][qrt][1][sp];
											else
												spawnmove = bm->HowFar * (bm->distrib[ij][0][1][sp] - bm->distrib[ij][qrt][1][sp]) + bm->distrib[ij][qrt][1][sp];
										} else if (!sp_feed_while_spawn && !sp_spawn_now) {
											/* Not spawning and using case where use forage only in non-spawning period,
											 so using forage dependent distribution only, so set spawnmove = 1,0
											 */
											spawnmove = 1.0;
										}
									}

									/* Find feeding migration pressure.
									 For animals (e.g. dolphins) where stay with mother
									 until mature have the juveniles stay with mother via
									 basing their allocation on that of the older age group(s) */


									if( (flagmother > 0) && (n < age_mat) ){
										newden[sp][n][k][ij] = spawnmove * roc[ij][age_mat] / (totroc[age_mat] + small_num);
									}else{
										newden[sp][n][k][ij] = spawnmove * roc[ij][n] / (totroc[n] + small_num);
									}

									// This needs to be a minimum (so never goes negative), but we need to multiply with vertdistrib AFTER this
									// step so that distinguish horizontal and vertical movement limitations
									newden[sp][n][k][ij] = min(1.0,(spSpeed * dt / bm->width)) * (newden[sp][n][k][ij] - currentden[sp][n][k][ij])
										+ currentden[sp][n][k][ij];
									newden[sp][n][k][ij] *= vertdistrib;

									if(newden[sp][n][k][ij]  < 0){
										printf("Error in Ecology_Total_Verts_And_Migration\n");
										printf("newden[%s][n][%d][%d] = %e\n", FunctGroupArray[sp].groupCode, k, ij, newden[sp][n][k][ij]);
										printf("currentden[sp][n][%d][%d] = %e\n",k, ij,currentden[sp][n][k][ij]);
										printf("(spSpeed * dt / bm->width) = %e\n", (spSpeed * dt / bm->width));
										printf("spSpeed  = %e,  dt = %e, bm->width = %e\n", spSpeed,dt, bm->width);
										quit("");
									}

									break;
								case sticky_ddepend:
									/* FIX -- may want to have depth based on roc too not just always at optimal,
									 otherwise with conditions change may not see distribution changes */
									if (n < age_mat) {
										vertdistrib = tempdistrib[k][juv_id];
										/* Find other migration pressure */
										if (qrt < 3)
											spawnmove = bm->HowFar * (bm->distrib[ij][qrt + 1][0][sp] - bm->distrib[ij][qrt][0][sp]) + bm->distrib[ij][qrt][0][sp];
										else
											spawnmove = bm->HowFar * (bm->distrib[ij][0][0][sp] - bm->distrib[ij][qrt][0][sp]) + bm->distrib[ij][qrt][0][sp];
									} else {
										vertdistrib = tempdistrib[k][adult_id];
										if (qrt < 3)
											spawnmove = bm->HowFar * (bm->distrib[ij][qrt + 1][1][sp] - bm->distrib[ij][qrt][1][sp]) + bm->distrib[ij][qrt][1][sp];
										else
											spawnmove = bm->HowFar * (bm->distrib[ij][0][1][sp] - bm->distrib[ij][qrt][1][sp]) + bm->distrib[ij][qrt][1][sp];
									}

									/* For animals (e.g. dolphins) where stay with mother
									 until mature have the juveniles stay with mother via
									 basing their allocation on that of the older age group(s).
									 Also use averaged sized individual for comparison purposes */
									if ((flagmother > 0) && (n < age_mat)) {

										if ((roc[ij][age_mat] / roc_wgt) > (k_roc_food * VERTinfo[sp][n][SN_id]))
											newden[sp][n][k][ij] = spawnmove * vertdistrib * boxden[ij][n];
										else {
											newden[sp][n][k][ij] = spawnmove * leftden[sp][n] * roc[ij][age_mat] / (totroc[age_mat] + small_num);

											// This needs to be a minimum (so never goes negative), but we need to multiply with vertdistrib AFTER this
											// step so that distinguish horizontal and vertical movement limitations
											newden[sp][n][k][ij] = min(1.0, (spSpeed * dt / bm->width)) * (newden[sp][n][k][ij] - currentden[sp][n][k][ij])
													+ currentden[sp][n][k][ij];
											newden[sp][n][k][ij] *= vertdistrib;
										}
									} else {

										if ((roc[ij][n] / roc_wgt) > (k_roc_food * VERTinfo[sp][n][SN_id])) {
											newden[sp][n][k][ij] = spawnmove * vertdistrib * boxden[ij][n];
										} else {
											newden[sp][n][k][ij] = spawnmove * leftden[sp][n] * roc[ij][n] / (totroc[n] + small_num);

											// This needs to be a minimum (so never goes negative), but we need to multiply with vertdistrib AFTER this
											// step so that distinguish horizontal and vertical movement limitations
											newden[sp][n][k][ij] = min(1.0, (spSpeed * dt / bm->width)) * (newden[sp][n][k][ij] - currentden[sp][n][k][ij])
													+ currentden[sp][n][k][ij];
											newden[sp][n][k][ij] *= vertdistrib;
										}
									}


									break;
								case sedentary_move:
									vertdistrib = tempdistrib[k][stage];
									newden[sp][n][k][ij] = vertdistrib * boxden[ij][n];
									break;
								case perscribed_move:
									/* Used prescribed migration routes */
									vertdistrib = tempdistrib[k][stage];

									if (qrt < 3)
										newden[sp][n][k][ij] = vertdistrib * (bm->HowFar * (bm->distrib[ij][qrt + 1][stage][sp] - bm->distrib[ij][qrt][stage][sp])
												+ bm->distrib[ij][qrt][stage][sp]);
									else
										newden[sp][n][k][ij] = vertdistrib * (bm->HowFar * (bm->distrib[ij][0][stage][sp] - bm->distrib[ij][qrt][stage][sp])
												+ bm->distrib[ij][qrt][stage][sp]);


									/**
									if(do_debug2){
										fprintf(bm->logFile, "newden[%d][%d][%d][%d]  = %e, vertdistrib= %e, bm->distrib[ij][qrt][stage][sp]= %e\n",
												sp, n, k, ij, newden[sp][n][k][ij], vertdistrib, bm->distrib[ij][qrt][stage][sp]);
									}
									**/

									break;
								case homerange_move:
									/* Use home ranges

									 This distributes individuals across home-range based on weighted averages
									 (where weights are areas of boxes in the home range). The individuals are
									 drawn from the matrix that keeps track of the numbers of animals in each
									 home range.

									 Note HomeRangeTotal is proportion of the total population in each home range
									 whereas rangewgt is the proportion of those in home range x in the current cell
									 */
									vertdistrib = tempdistrib[k][stage];

									newden[sp][n][k][ij] = 0;
									for (rij = 0; rij < bm->boxes[ij].HomeRangeInfo[sp].n; rij++) {
										rangeid = bm->boxes[ij].HomeRangeInfo[sp].ids[rij];
										newden[sp][n][k][ij] += vertdistrib * bm->HomeRangeTotal[sp][n][rangeid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[rij];
									}

									break;
								default:
									quit("No such ddepend flag value (%d) for %s\n", sp_ddepend_move, FunctGroupArray[sp].groupCode);
									break;
								}
							}


							/* Do a check to see how we are travelling so far */
							if(newden[sp][n][k][ij]  < 0){
								quit("Vertebrate movement. Density is less than 0 for group %s, cohort %d in box %d:%d, sp_ddepend_move = %d\n",
										FunctGroupArray[sp].groupCode, n, ij, k, sp_ddepend_move);
							}

							if (enviro_depend) {
								/* If temperature dependent check to see if temperatures suitable here.
								 If not zero the entry. Similarly for salinity and oxygen.
								 */
								current_enviro = bm->boxes[ij].tr[k][Temp_i];
								if (bm->flagtempdepend && ((current_enviro < min_temp_sp) || (current_enviro > max_temp_sp))) {

									/**/
									 if(do_debug2 && (newden[sp][n][k][ij] > 0.0)){
										 fprintf(llogfp,"Time: %e, box-%d-%d %s-%d must leave (min: %e, max: %e, temp: %e\n",
											 bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n, min_temp_sp, max_temp_sp, current_enviro);
									 }
									 /**/

									newden[sp][n][k][ij] = 0.0;
								}
								current_enviro = bm->boxes[ij].tr[k][Salinity_i];
								if (bm->flagsaltdepend && ((current_enviro < min_salt_sp) || (current_enviro > max_salt_sp))) {
									/**/
									 if(do_debug2 && (newden[sp][n][k][ij] > 0.0)){
										 fprintf(llogfp,"Time: %e, box-%d-%d %s-%d must leave (min: %e, max: %e, salt: %e\n",
											 bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n, min_salt_sp, max_salt_sp, current_enviro);
									 }
									 /**/


									newden[sp][n][k][ij] = 0.0;
								}
								current_enviro = bm->boxes[ij].tr[k][Oxygen_i];
								if (bm->flagO2depend && (current_enviro < min_O2_sp)) {

									/**/
									 if(do_debug2 && (newden[sp][n][k][ij] > 0.0)){
										 fprintf(llogfp,"Time: %e, box-%d-%d %s-%d must leave (min: %e, temp: %e\n",
											 bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n, min_O2_sp, current_enviro);
									 }
									 /**/

									newden[sp][n][k][ij] = 0.0;
								}

								// If ice dependent and no ice present then not present
								if(bm->ice_on) {
									some_ice = Get_Ice_Presence(bm, sp, stage, ij, k, bm->ICE_HABITATlike);
									if(!some_ice){
										newden[sp][n][k][ij] = 0.0;
									}
								}
							}

							if (!bm->tidal && !enviro_depend) {
								/* Do summation now as no further correction needed */

								/* Total up the new proportions just to make sure */
								totboxden[n] += newden[sp][n][k][ij];
								/* Get new allocation per stock */
								init_stock_struct_prop[sp][n][stock_id] += newden[sp][n][k][ij];

								/*
								 if(do_debug  && (bm->newmonth) && (sp == bm->which_check) && ((ij == bm->checkbox) || (bm->checkbox > bm->nbox))){
								 fprintf(llogfp,"day: %e, box: %d, layer: %d, sp_ddepend_move: %d, newden-%d: %e, boxden-%d: %e, totboxden-%d: %e, vertdistrib: %e, HowFar: %e, bm->distrib[%d][%d]: %e, bm->distrib[%d][%d]: %e\n",
								 bm->dayt, ij, k, sp_ddepend_move, n, newden[sp][n][k][ij], n, boxden[ij][n], n, totboxden[n], vertdistrib, bm->HowFar, qrt+1, stage, bm->distrib[ij][qrt+1][stage][sp], qrt, stage, bm->distrib[ij][qrt][stage][sp]);
								 }
								 */
							}
						}
					}
				}
			}

			/* If tidal or environmentally driven then deal with that now */
			if (enviro_depend || bm->tidal) {
				/* If tidal move channel lovers into deeper water on ebb tide.
				 Base distribution should put them on flats in flood tife
				 */
				if (bm->tidal && flagchannel) {
					for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
						if (n < age_mat)
							stage = 0;
						else
							stage = 1;

						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {

								/* Find channels - any with depth > min_channel_depth */
								nbox_spread = 0.0;
								if (bm->boxes[ij].current_botz < bm->min_channel_depth) {
									for (adbox = 0; adbox < bm->boxes[ij].nconn; adbox++) {
										chkbox = bm->boxes[ij].ibox[adbox];
										if (bm->boxes[chkbox].current_botz > bm->min_channel_depth) {
											nbox_spread += (bm->boxes[chkbox].area * bm->boxes[chkbox].current_botz);
										}
									}
									/* Move out into the channel - based on size of channel boxes */
									if (nbox_spread > 0.0) {
										chkbox = 0;
										for (adbox = 0; adbox < bm->boxes[ij].nconn; adbox++) {
											chkbox = bm->boxes[ij].ibox[adbox];
											for (k = 0; k < bm->boxes[chkbox].nz; k++) {
												newden[sp][n][k][chkbox] += newden[sp][n][k][ij] * bm->boxes[chkbox].area * bm->boxes[chkbox].dz[k]
														* tempdistrib[k][stage] / nbox_spread;
											}
										}
										/* Empty the shallows and flats */
										for (k = 0; k < bm->boxes[chkbox].nz; k++) {
											newden[sp][n][k][ij] = 0;
										}
									}
								}
							}
						}
					}
					/* Do final summation */
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Get stock id */
								relk = k + diff;
								stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								/* Total up the new proportions just to make sure */
								totboxden[n] += newden[sp][n][k][ij];
								/* Get new allocation per stock */
								init_stock_struct_prop[sp][n][stock_id] += newden[sp][n][k][ij];
							}
						}
					}
					/* Normalise new stock prop */
					for (k = 0; k < bm->K_num_stocks_per_sp; k++) {
						init_stock_struct_prop[sp][n][k] /= (totboxden[n] + small_num);
					}
				}
			}

			for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
				/* Normalise */
				totboxden[n] = 0;
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						diff = bm->wcnz - bm->boxes[ij].nz;
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							relk = k + diff;
							stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

							newden[sp][n][k][ij] = newden[sp][n][k][ij] * bm->stock_struct_prop[sp][n][stock_id] / (init_stock_struct_prop[sp][n][stock_id] + small_num);

							if(newden[sp][n][k][ij]  < 0){
								printf("newDen - %e, stock structure = %e, init stock sturcture = %e\n", newden[sp][n][k][ij], bm->stock_struct_prop[sp][n][stock_id], init_stock_struct_prop[sp][n][stock_id]);
								quit("Vertebrate movement. Density is less than 0 for group %s, cohort %d in box %d:%d\n", FunctGroupArray[sp].groupCode, n, ij, k);
							}

							totboxden[n] += newden[sp][n][k][ij];

							if(totboxden[n] < 0)
							{
								quit("Total box density is less than 0\n");
							}
						}
					}
				}
				/* Most likely need to rescale is environmental drivers invalidating some cells */
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							newden[sp][n][k][ij] /= (totboxden[n] + small_num);
						}
					}
				}

				/* Add some checks to make sure our new density is positive */
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							if(newden[sp][n][k][ij]  < 0){
								quit("Vertebrate movement. Density is less than 0 for group %s, cohort %d in box %d:%d\n", FunctGroupArray[sp].groupCode, n, ij, k);
							}
						}
					}
				}
			}

			/* For those species bearing live young update the recruit location
			 matrix to match adult distribution (for use in Vertebrate_Reproduction())*/
			totad = 1.0;
			if ((bearlive || enviro_depend || (localised_recruit == at_parent_location) || (localised_recruit == larval_dispersal)) && (bm->TofY
					== StartDay[sp]) && (bm->t / 86400.0 > 0.0)) {
				totad = 0.0;
				for (ij = 0; ij < bm->nbox; ij++) {
					bm->recruit_hdistrib[ij][sp] = 0.0;
					if (bm->boxes[ij].type != BOUNDARY) {
						for (k = 0; k < bm->boxes[ij].nz; k++) {

							temp_effect = 1.0;
							current_enviro = bm->boxes[ij].tr[k][Temp_i];
							if (bm->flagtempdepend && ((current_enviro < min_spawntemp_sp) || (current_enviro > max_spawntemp_sp)))
								temp_effect = 0.0;
							salt_effect = 1.0;
							current_enviro = bm->boxes[ij].tr[k][Salinity_i];
							if (bm->flagsaltdepend && ((current_enviro < min_spawnsalt_sp) || (current_enviro > max_spawnsalt_sp)))
								salt_effect = 0.0;
							o2_effect = 1.0;
							current_enviro = bm->boxes[ij].tr[k][Oxygen_i];
							if (bm->flagO2depend && (current_enviro < min_O2_sp))
								o2_effect = 0.0;

							// If ice dependent and no ice present then not present
							ice_effect = 1.0;
							if(bm->ice_on) {
								some_ice = Get_Ice_Presence(bm, sp, adult_id, ij, k, bm->ICE_HABITATlike);
								if(!some_ice){
									ice_effect = 0.0;
								}
							}
							for (n = age_mat; n < FunctGroupArray[sp].numCohorts; n++) {
								/* Sum over current distribution of adult age groups */
								bm->recruit_hdistrib[ij][sp] += newden[sp][n][k][ij] * temp_effect * ice_effect * o2_effect;
								totad += newden[sp][n][k][ij] * temp_effect * salt_effect * o2_effect * ice_effect;

								/**
								 if(sp == 27)
								 fprintf(llogfp,"Time: %e, %s box-%d rechdistrib: %e (newden-%d in %d-%d: %e, temp_effect: %e)\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, ij, bm->recruit_hdistrib[ij][sp], n, ij, k, newden[sp][n][k][ij], temp_effect);
								 */
							}
						}
					}
				}

				/* Calculate the larval dispersion matrix  - the recruit_hdistrib matrix should not be normalised.*/
				if (localised_recruit == larval_dispersal)
					Larval_Dispersal(bm, sp, llogfp);
			}

			/* Initialise the sum */
			for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
				for (k = 0; k < bm->K_num_stocks_per_sp; k++) {
					init_stock_struct_prop[sp][n][k] = 0.0;
				}
			}

			/* If appropriate initialise box 0 for migrant storage
			 - so can be read in output file */
			if (spmigrate) {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					sn = FunctGroupArray[sp].structNTracers[n];
					rn = FunctGroupArray[sp].resNTracers[n];
					den = FunctGroupArray[sp].NumsTracers[n];

					bm->boxes[0].tr[0][sn] = 0;
					bm->boxes[0].tr[0][rn] = 0;
					bm->boxes[0].tr[0][den] = 0;
				}
			}
			finalmig = 0;
			avgsn = 0;
			avgrn = 0;
			spupdatemig = 0;

			/* Final movement allocations - including migration out of model domain (if any) and
			 normalisation of any local recruitment */
			for (ij = 0; ij < bm->nbox; ij++) {
				if (bm->boxes[ij].type != BOUNDARY) {

					/* Normalise localised recruitment if necessary */
					if ((bearlive || enviro_depend || (localised_recruit == at_parent_location)) && (!enviro_depend && (totad != 1.0)) && (bm->TofY
							== StartDay[sp]) && (bm->t / 86400.0 > 0.0)) {
						/* If not temperature dependent (when want to see effect of temperature potentially
						 hitting recruits differentially), normalise result - with regard to total population.
						 Shouldn't need to renormalise for stocks as already working off stock normalised basis
						 and any skew due to temperature effects is desired and shouldn't be normalised away,
						 but just to be safe for now */
						bm->recruit_hdistrib[ij][sp] = bm->recruit_hdistrib[ij][sp] / (totad + small_num);
					}

					diff = bm->wcnz - bm->boxes[ij].nz;
					for (k = 0; k < bm->boxes[ij].nz; k++) {
						relk = k + diff;
						stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

						for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {

							sn = FunctGroupArray[sp].structNTracers[n];
							rn = FunctGroupArray[sp].resNTracers[n];
							den = FunctGroupArray[sp].NumsTracers[n];

							if (spmigrate > 0) {
								if (n < age_mat)
									pid = 0;
								else
									pid = 1;

								for (i = 0; i < spmigrate; i++) {
									/**
									 if(do_debug2){
									 fprintf(llogfp,"Time: %e, %s-%d spmig: %d, (i: %d), MigAway%d: %d, MigAwayFin%d: %e, MigBack%d: %d\n",
									 bm->dayt, FunctGroupArray[sp].groupCode, pid, spmigrate, i, i, MigrateAway[i][pid][sp], i, MigrateAway[i][pid][sp]+MigrateIO[sp][pid][i][Period_id], i, MigrateBack[i][pid][sp]);
									 }
									 **/
									if (MigrateIO[sp][pid][i][Period_id] > 0) {
										/**
										 if(do_debug2){
											 fprintf(llogfp,"Time: %e, TofY: %d, MigAway: %d, MigAwayFin: %e (Period: %e)\n",
													 bm->dayt, bm->TofY, MigrateAway[i][pid][sp], MigrateAway[i][pid][sp]+MigrateIO[sp][pid][i][Period_id], MigrateIO[sp][pid][i][Period_id]);
										 }
										**/
										migrateNow = 0;
										if(((MigrateAway[i][pid][sp] + MigrateIO[sp][pid][i][Period_id]) > 365))	{
											if(bm->TofY >  MigrateAway[i][pid][sp] ||
													bm->TofY < (MigrateAway[i][pid][sp] + MigrateIO[sp][pid][i][Period_id] - 365.0))
												migrateNow = 1;
										}else{
											if((bm->TofY >= MigrateAway[i][pid][sp]) &&
																		(bm->TofY < (MigrateAway[i][pid][sp] + MigrateIO[sp][pid][i][Period_id])))
												migrateNow = 1;
										}

										if (migrateNow == 1 && (bm->t / 86400.0 > 0.0)) {

											migtime2 = Calculate_Migration_Proportion(bm, llogfp, dt,
													MigrateAway[i][pid][sp], MigrateIO[sp][pid][i][Period_id], MigIOBox[ij][i][pid][sp]);


											if(do_debug2){
												fprintf(bm->logFile, "%s, %d, migtemp = %e, MigIOBox = %e\n",
														FunctGroupArray[sp].groupCode, n, migtemp, MigIOBox[ij][i][pid][sp]);
											}
											/* Calculate proportion of the tot numbers that will
											 migrate out of the system this timestep */


											if(newden[sp][n][k][ij] < 0){
												warn("before migration newden is less than 0. Box %d;%d group %s:%d\n", ij, ij, FunctGroupArray[sp].groupCode, n);
												quit("");
											}
											/* newden = proportion of total numbers in this box/layer for this group */
											/* mignum = proportion of this box that are migrating in this time step */
											migProp = migtime2;
											mignum = migProp * newden[sp][n][k][ij];

											/**
											if(do_debug2){

												fprintf(bm->logFile, "%s MigIOBox-%d-%d-%d: %e, updated newden: %e, (mignum: %e), migProp = %e\n",
														FunctGroupArray[sp].groupCode, ij, i, pid, MigIOBox[ij][i][pid][sp], newden[sp][n][k][ij],
														mignum, migProp);
											}
											**/

											newden[sp][n][k][ij] -= mignum;

											if(newden[sp][n][k][ij] < 0 ){
												warn("after migration back into box %d:%d numbers for group %s:%d are less than 0.\n",
														ij, k,FunctGroupArray[sp].groupCode, n);
												warn("migProp = %e, mignum- %e, newden = %e\n", migProp, mignum, newden[sp][n][k][ij]);
												warn("away = %d, period = %e, IOBox = %e\n", MigrateAway[i][pid][sp],
														MigrateIO[sp][pid][i][Period_id], MigIOBox[ij][i][pid][sp]);

												fprintf(stderr, "MigrateAway[%d][%d][%d] = %d\n", i, pid, sp, MigrateAway[i][pid][sp]);
												fprintf(stderr, "MigrateIO[%d][%d][%d][Period_id] = %e\n",  sp, pid, i, MigrateIO[sp][pid][i][Period_id]);

												fprintf(stderr, "MigIOBox[%d][%d][%d][%d]) = %e\n", ij, i, pid, sp, MigIOBox[ij][i][pid][sp]);
												//abort();
											}


											/* Update the Migration array to take account of the new
											 immigrants */
											totmig = Migration[sp][i][n][DEN_id] + (mignum * totden[sp][n]);


											Migration[sp][i][n][SN_id] = (Migration[sp][i][n][SN_id] * Migration[sp][i][n][DEN_id] + bm->boxes[ij].tr[k][sn]
													* (mignum * totden[sp][n])) / (totmig + small_num);
											Migration[sp][i][n][RN_id] = (Migration[sp][i][n][RN_id] * Migration[sp][i][n][DEN_id] + bm->boxes[ij].tr[k][rn]
													* (mignum * totden[sp][n])) / (totmig + small_num);
											Migration[sp][i][n][DEN_id] = totmig;

											finalmig += totmig;
											avgsn = (avgsn * (finalmig - totmig) + Migration[sp][i][n][SN_id] * totmig) / (finalmig + small_num);
											avgrn = (avgrn * (finalmig - totmig) + Migration[sp][i][n][RN_id] * totmig) / (finalmig + small_num);

											/**/
											if(do_debug2){
												 fprintf(llogfp, "Time: %e, sp %s (cohort %d), totmig = %e, totden[sp][n] = %e\n",bm->dayt, FunctGroupArray[sp].groupCode, n, totmig, totden[sp][n]);
												 fprintf(bm->logFile, "migProp = %e, migration = %e, mignum = %e, totden[sp][n]= %e\n",
														migProp, Migration[sp][i][n][DEN_id], mignum, totden[sp][n]);

												 fprintf(llogfp, "Time: %e, %d:%d, sp %s (cohort %d), num leaving: %e (%e of %e) - migration: %e (avgsn: %e, avgrn: %e, finalmig: %e), newDen = %e\n",
													 bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n,
													 mignum * totden[sp][n], mignum, totden[sp][n],
													 Migration[sp][i][n][DEN_id], Migration[sp][i][n][SN_id],
													 Migration[sp][i][n][RN_id], finalmig, newden[sp][n][k][ij]);
											}
											/**/

											mig_done++;
										} else if (bm->TofY == (MigrateAway[i][pid][sp] + MigrateIO[sp][pid][i][Period_id] + 1)) {
											spupdatemig++;
										}
									}
								}
							}

							/* Update/assign new vertebrate sn and rn pool values */
							if (!bm->flaghomog_sp) {
								/* If not homogenising size across group/species disribution,
								 but allowing for differentiation and local memory. Very hard
								 to track individual movements so take new value as weighted
								 mean of	old residents' size and the size of the new entrants
								 (assuming the new ones have size matching average across
								 the entire stock) */
								totdenom = currentden[sp][n][k][ij] + totden[sp][n] * newden[sp][n][k][ij] + small_num;

								bm->boxes[ij].tr[k][sn] = (bm->boxes[ij].tr[k][sn] * currentden[sp][n][k][ij] + VERTinfo[sp][n][SN_id] * totden[sp][n]
										* newden[sp][n][k][ij]) / totdenom;
								bm->boxes[ij].tr[k][rn] = (bm->boxes[ij].tr[k][rn] * currentden[sp][n][k][ij] + VERTinfo[sp][n][RN_id] * totden[sp][n]
										* newden[sp][n][k][ij]) / totdenom;

							} else {
								/* If homogenising growth/size to reflect random movement of individuals
								 within the global distribution of the group/species over the entire
								 domain of the stock, set SN and RN to that mean value now */
								bm->boxes[ij].tr[k][sn] = VERTinfo[sp][n][SN_id];
								bm->boxes[ij].tr[k][rn] = VERTinfo[sp][n][RN_id];

							}

							/**/
							if (do_debug2) {
								fprintf(llogfp, "day: %e, %s-%d box: %d, layer: %d, SN-%d: %e, RN-%d: %e (vs SNinit %e, RNinit %e)\n", bm->dayt,
										FunctGroupArray[sp].groupCode, n, ij, k, n, bm->boxes[ij].tr[k][sn], n, bm->boxes[ij].tr[k][rn],
										VERTinfo[sp][n][SN_id], VERTinfo[sp][n][RN_id]);
							}
							/**/

							/* Allocate vertebrates based on preferred habitat, feed conditions
							 or known migration paths - that is update numbers in current cell */

							bm->boxes[ij].tr[k][den] = totden[sp][n] * newden[sp][n][k][ij];

							if(bm->boxes[ij].tr[k][den] < 0){
								printf("%e %s-%d box%d-%d den: %.20e, totden: %.20e, newden: %.20e\n", bm->dayt,
									FunctGroupArray[sp].groupCode, n, ij, k, bm->boxes[ij].tr[k][den], totden[sp][n], newden[sp][n][k][ij]);
								warn("Numbers of %s%d in box %d:%d are less than 0 after movement.\n", FunctGroupArray[sp].groupCode, n, ij, k);
							}
							/**
							//if(do_debug && bm->newmonth && ((sp == bm->which_check) || (sp == bm->move_check))){
							if(do_debug2){
								fprintf(llogfp, "END Time: %e %s-%d box%d-%d den: %.20e, totden: %.20e, newden: %.20e\n", bm->dayt,
										FunctGroupArray[sp].groupCode, n, ij, k, bm->boxes[ij].tr[k][den], totden[sp][n], newden[sp][n][k][ij]);
							}
							**/

							/* Update home range information for those species using home ranges */
							if (sp_ddepend_move == homerange_move) {
								for (rij = 0; rij < bm->boxes[ij].HomeRangeInfo[sp].n; rij++) {
									rangeid = bm->boxes[ij].HomeRangeInfo[sp].ids[rij];

									/* If this is the first step in the iteration over layers and cohorts
									 then initialise the counter
									 */
									if ((n == 0) && (k == 0)) {
										bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij] = 0.0;
									}

									prop_range = 0;
									for (prij = 0; prij < bm->boxes[ij].HomeRangeInfo[sp].n; prij++) {
										rrid = bm->boxes[ij].HomeRangeInfo[sp].ids[prij];
										prop_range += bm->HomeRangeTotal[sp][n][rrid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[prij];

										//fprintf(llogfp,"Time: %e, box: %d layer %d, %s-%d prij: %d rrid: %d (vs rij: %d, id: %d), prop_range: %e, contrib: %e - bm->HomeRangeTotal: %e, rangewgt : %e\n",
										//		bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n, prij, rrid, rij, rangeid, prop_range, bm->HomeRangeTotal[sp][n][rrid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[prij], bm->HomeRangeTotal[sp][n][rrid], bm->boxes[ij].HomeRangeInfo[sp].rangewgt[prij]);

									}

									bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij] += bm->boxes[ij].tr[k][den] * bm->HomeRangeTotal[sp][n][rangeid]
											* bm->boxes[ij].HomeRangeInfo[sp].rangewgt[rij] / (prop_range + small_num);

									//fprintf(llogfp,"Time: %e, box: %d layer %d, %s-%d rij: %d (id: %d), num: %e (den: %e, prop: %e, prop_range: %e)\n",
									//	bm->dayt, ij, k, FunctGroupArray[sp].groupCode, n, rij, rangeid, bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij], bm->boxes[ij].tr[k][den], bm->HomeRangeTotal[sp][n][rangeid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[rij] / (prop_range + small_num), prop_range);
								}
							}

							init_stock_struct_prop[sp][n][stock_id] += bm->boxes[ij].tr[k][den];

							bm->totbiom[sp] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];
							bm->targetspbiom[sp][ij] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];

						}
					}
				}
			}

			/* Finalise migration now all boxes iterated through */
			if (spmigrate > 0) {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					dynsn = VERTinfo[sp][n][SN_id];
					dynrn = VERTinfo[sp][n][RN_id];

					if (!spupdatemig) {
						avgsn = dynsn;
						avgrn = dynrn;
					}

					/* If assuming migrants just emerge into the model domain at the correct size */
					if (!bm->flagavgmig && spupdatemig) {
						avgsn = 0;
						avgrn = 0;
						/*
						for (i = 0; i < spmigrate; i++) {
							Migration[sp][i][n][SN_id] = KMIG[sp][n][SN_id];
							Migration[sp][i][n][RN_id] = KMIG[sp][n][RN_id];
						}
						*/
						for (i = 0; i < spmigrate; i++) {
							if (Migration[sp][i][n][DEN_id] > 0) {
								avgsn = Migration[sp][0][n][SN_id];
								avgrn = Migration[sp][0][n][RN_id];
								break;
							}
						}
						/*
						 if(do_debug2){
						 fprintf(llogfp,"Reset %s-%d SN and RN to values in KMIG array (%e and %e)\n",
						 FunctGroupArray[sp].groupCode, b, KMIG[sp][b][SN_id], KMIG[sp][b][RN_id]);
						 }
						 */

					}

					/* Store migrants in box 0 layer 0 so can look at it in netcdf output file
					 - initialised above and then give average values for size and total numbers */
					sn = FunctGroupArray[sp].structNTracers[n];
					rn = FunctGroupArray[sp].resNTracers[n];
					den = FunctGroupArray[sp].NumsTracers[n];

					finalmig = 0;

					for (i = 0; i < spmigrate; i++) {
						finalmig += Migration[sp][i][n][DEN_id];
					}

					bm->boxes[0].tr[0][sn] = avgsn;
					bm->boxes[0].tr[0][rn] = avgrn;
					bm->boxes[0].tr[0][den] += finalmig;

					if( n < age_mat )
						pid = 0;
					else
						pid = 1;

					/**/
					if (do_debug2) {
						if(finalmig > 0){
							fprintf(llogfp, "Time: %e setting %s-%d-mig sn = %e, rn = %e, finalmig = %e (totmigDEN: %e, totden: %e), FSM = %e, spupdatemig= %d\n", bm->dayt,
								FunctGroupArray[sp].groupCode, n, avgsn, avgrn, finalmig, bm->boxes[0].tr[0][den], totden[sp][n], MigrateIO[sp][pid][0][FSM_id], spupdatemig);
						}
					}

					/**/
				}
			}

			if (do_debug && bm->newmonth && ((sp == bm->which_check) || (sp == bm->move_check))) {
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {

								den = FunctGroupArray[sp].NumsTracers[n];

								fprintf(llogfp, "END Time: %e, %s-%d box%d-%d totden: %e, den: %e (newden: %e)\n", bm->dayt, FunctGroupArray[sp].groupCode, n, ij,
										k, totden[sp][n], bm->boxes[ij].tr[k][den], newden[sp][n][k][ij]);
							}
						}
					}
				}
			}

			/* Store population sizes and check stock structure */
			for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
				VERTabund_check[sp][n] = totden[sp][n];
			}
			/* Check stock structure split *
			 if(do_debug && (sp == bm->which_check)){
			 for(ij=0; ij<maxij; ij++){
			 for(n=0; n<ncohorts; n++){
			 fprintf(llogfp,"sp: %s, cohort: %d, stock: %d (of %e), prop_stock: %e\n",
			 FunctGroupArray[sp].groupCode, n, ij, FunctGroupArray[sp].speciesParams[numstock_id], (init_stock_struct_prop[sp][n][ij] / (totden[sp][n] + small_num)));
			 }
			 }
			 }
			 */
		}
	}

	/*
	 if(do_debug && bm->newmonth && (bm->which_check < bm->K_num_vert_sp) && (bm->checkbox < bm->nbox)){
	 for (ij=0; ij<bm->boxes[bm->checkbox].nz; ij++){
	 for(n=0; n<FunctGroupArray[bm->which_check].numCohorts; n++){
	 den = FunctGroupArray[bm->which_check].NumsTracers[n];

	 fprintf(llogfp,"Time: %e, end box %d, %s-%d (%s) in layer %d %e\n",
	 bm->dayt, bm->checkbox, FunctGroupArray[bm->which_check].groupCode, n, bm->tinfo[den].name, ij, bm->boxes[bm->checkbox].tr[ij][den]);
	 }
	 }
	 }
	 */

	i_free2d(counted);
	free3d(preyamt);
	free2d(boxden);
	free4d(currentden);
	free2d(leftden);
	free1d(totboxden);
	free1d(totroc);

	if (bm->debug && (mig_done && ((bm->debug == debug_migrate) || (bm->debug == debug_general)) && (bm->dayt > bm->checkstart)))
		Check_Gape(bm, llogfp);

	return;
}

/**
 *	\brief This routine calculates any movements by invertebrates
 *	(horizontal or vertical).
 *
 *	Incudes vertical migration for pelagic groups and broader geographic
 *	movements (currently on prescribed) for lobsters and age structured
 *	vertebrates (cephalopods and prawns)
 *
 * Basic algorithm for migration out of the model:
 *
 * For each migrating invertebrate group
 * Calculate the total biomass in the model
 * For each non-boundary box calculate the new group density in that box based on the prescribed movement and migration
 * Calculate the new biomass in each box as the total biomass * new biomass proportion in each box.
 *
 * Migration into the model
 *
 *
 */

void Ecology_Invert_Migration(MSEBoxModel *bm, double dt, FILE *llogfp) {
	int fgIndex;
	int ij, k, day_part, pid, sp, flagsp, migij, sp_ddepend_move, sp_geo_move, spmigrate, cohort, do_debug, flagcontract_sp;
	double amt, current_enviro, min_temp_sp, max_temp_sp, migperiod, FSM_sp, FSMG_sp, migtime,
			migbiom, migbiom_basic, FSMG_grow, origamt, totamt, min_O2_sp, min_salt_sp, max_salt_sp, pH_scale, contract_sp;
	//double min_spawnsalt_sp, max_spawnsalt_sp, min_spawntemp_sp, max_spawntemp_sp; - TODO: Shouldn't these be used?
	double migtime2;
	int qrt = bm->QofY;
	int sp_debug;
	double totboxden[invert_biosum + 1];
	int enviro_depend = 0;
	double ****currentden;
	double some_ice;

	currentden = Util_Alloc_Init_4D_Double(bm->nbox, bm->wcnz, bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);

	if (bm->debug && ((bm->debug == debug_migrate) || ((bm->debug > debug_eat) || ((bm->debug > debug_spawn) && (bm->debug < debug_biom)))) && (bm->dayt
			> (bm->checkstart - 1)))
		do_debug = 1;
	else
		do_debug = 0;
	//do_debug = 1;

	/* FIX - This code probably doesn't work for mobile inverts yet 
	 if( bm->flagtempdepend || bm->flagsaltdepend || bm->flagO2depend )
	 enviro_depend = 1;
	 */

	if (verbose)
		printf("Dealing with invertebrate movement\n");

	if (bm->flagday)
		day_part = 0;
	else
		day_part = 1;

	/* Initialise local arrays */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].isImpacted == TRUE) {
			bm->totbiom[sp] = 0.0;
			for (ij = 0; ij < bm->nbox; ij++) {
				bm->targetspbiom[sp][ij] = 0.0;
			}
		}
	}

	/* Determine the new distribution for the diel vertical migrating invertebrates */
	for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
		if (FunctGroupArray[fgIndex].speciesParams[flag_id] == TRUE && FunctGroupArray[fgIndex].isVertebrate == FALSE && FunctGroupArray[fgIndex].isMobile == TRUE) {
			for (cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++) {
				/* Trap so don't try to run with more than two cohorts without */
				if (cohort > 1) {
					quit("Check following code can handle more than two *cohorts* (juvenile and adult) before removing this quit\n");
				}

				pid = FunctGroupArray[fgIndex].totNTracers[cohort];

				spmigrate = 0;
				migperiod = MAXDOUBLE;
				FSM_sp = 1.0;
				FSMG_sp = 1.0;

				sp = fgIndex;

				sp_debug = do_debug;
				/* Sort this out now so we don't have to keep doing this test all though this function */
				if (do_debug && (((bm->move_check < no_move_check) && (bm->move_check > bm->K_num_tot_sp - 1)) || (sp == bm->move_check))) {
					sp_debug = 2;
				}

				flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);
				sp_ddepend_move = (int) (FunctGroupArray[sp].speciesParams[ddepend_move_id]);
				min_temp_sp = FunctGroupArray[sp].speciesParams[min_move_temp_id];
				max_temp_sp = FunctGroupArray[sp].speciesParams[max_move_temp_id];
				min_salt_sp = FunctGroupArray[sp].speciesParams[min_move_salt_id];
				max_salt_sp = FunctGroupArray[sp].speciesParams[max_move_salt_id];
				min_O2_sp = FunctGroupArray[sp].speciesParams[min_O2_id];

				spmigrate = (int) (FunctGroupArray[fgIndex].speciesParams[num_migrate_id]);

				sp_geo_move = FunctGroupArray[fgIndex].sp_geo_move;

				if ((sp_ddepend_move > sedentary_move) && (sp_ddepend_move != no_move))
					quit(
							"No density- or forage- dependent movement for invertebrates yet, set ddepend_move flag to 0 or 1 for %s or set to 4 for no geographic movement\n",
							FunctGroupArray[sp].groupCode);

				if (flagsp) {
					totamt = 0;

					/* Make parameter adjustments due to acidification */
					if(bm->use_pHfiles){
						flagcontract_sp = FunctGroupArray[sp].speciesParams[flagcontract_tol_id];
						pH_scale = (FunctGroupArray[sp].pHcorr - 1.0);
						if( flagcontract_sp  && (pH_scale > 0.0)) {
							contract_sp = FunctGroupArray[sp].speciesParams[contract_tol_id];
							min_temp_sp += contract_sp * pH_scale;
							max_temp_sp -= contract_sp * pH_scale;
						}
					}

					/* Starting biomass check */
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							amt = 0;
							if (FunctGroupArray[fgIndex].habitatType != EPIFAUNA) {
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									amt += bm->boxes[ij].tr[k][pid];
									totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

									if (sp_debug == 2) {
										fprintf(llogfp, "Time: %e, sp %s (%d)in box: %d layer: %d, starts with %e (%.20e)\n",
											bm->dayt, FunctGroupArray[sp].groupCode, pid, ij, k, amt, bm->boxes[ij].tr[k][pid]);
									}

								}
							} else {
								amt += bm->boxes[ij].epi[pid];
								totamt += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
								/**/

								if (sp_debug == 2) {
									fprintf(llogfp, "Time: %e, sp %s in box: %d epilayer starts with %e\n", bm->dayt, FunctGroupArray[sp].groupCode, ij, amt);
								}
								/**/
							}
						}
					}

					origamt = totamt;
					if (sp_debug == 2) {
						fprintf(llogfp, "Time: %e %s:%d total starting amt: %.20e ", bm->dayt, FunctGroupArray[sp].groupCode, cohort, totamt);
						fprintf(llogfp, "spmigrate = %d ", spmigrate);
						fprintf(llogfp, "sp_ddepend_move = %d ", sp_ddepend_move);
						fprintf(llogfp, "sp_geo_move = %d\n", sp_geo_move);

					}

					/* Store biomass so can scale movement distributions */
					totboxden[invert_biosum] = totamt;

					/** Do any horizontal movement necessary **/
					/* Currently assumes prescribed migration. And deposits
					 the migrating individuals in lowest water column layer
					 and lets vertical movement routine below redistribute them.
					 Also note that reusing newden and totboxden arrays but as
					 no vertical	layering or cohort loops required using on the
					 first cell in each of those dimensions (thus newden[n][0][0][ij],
					 totboxden[0]).
					 */
					if (!sp_ddepend_move && sp_geo_move) {
						totboxden[invert_propsum] = 0;

						for (migij = 0; migij < spmigrate; migij++) {
							migperiod = MigrateIO[sp][cohort][migij][Period_id];
							FSM_sp = MigrateIO[sp][cohort][migij][FSM_id];
							FSMG_sp = MigrateIO[sp][cohort][migij][FSMG_id];

							/**/
							if (sp_debug == 2) {
								fprintf(llogfp, "Time: %e, %s:%d is moving with migrate %d: sp_ddepend_move: %d, sp_geo_move: %d\n", 
									bm->dayt, FunctGroupArray[sp].groupCode, cohort, migij, sp_ddepend_move, sp_geo_move);
							}
							/**/

							/* Migration back into to model domain */
							if ((bm->TofY >= MigrateBack[migij][cohort][sp]) && (bm->TofY < (MigrateBack[migij][cohort][sp] + migperiod)) && (bm->t / 86400.0
									> 0.0)) {
								/* Update numbers for returning migrants and then update overall size,
								 based on contributions from returning migrants */

								if (MigrateBack[migij][cohort][sp] > MigrateAway[migij][cohort][sp])
									migtime = MigrateBack[migij][cohort][sp] - MigrateAway[migij][cohort][sp];
								else
									migtime = 364 - MigrateAway[migij][cohort][sp] + MigrateBack[migij][cohort][sp];


								/* Calculate the proportion that are coming back in this timesetp */
								migtime2 = Calculate_Migration_Proportion_Back(bm, llogfp, dt, MigrateBack[migij][cohort][sp], MigrateIO[sp][cohort][migij][Period_id]);

								/* Migrants coming in all years after the first year are
								 based on populations that migrated out of the model domain previously,
								 otherwise use in KMIGa (set up in biolsetup) */
								migbiom_basic = Migration[sp][migij][cohort][DEN_id] * migtime2;
								Migration[sp][migij][cohort][DEN_id] -= migbiom_basic;

								/* Correct for losses while away */
								migbiom = FSM_sp * migbiom_basic;

								/* Adjust to account for growth during the intervening period */
								FSMG_grow = 1.0 + (FSMG_sp * migtime / 364.0);
								migbiom *= FSMG_grow;

								/* Save result */
								totboxden[invert_biosum] += migbiom;

								/* Reset Migration matrix if all have returned or this migration period is over */
								if (Migration[sp][migij][cohort][DEN_id] < 0.0) {
									Migration[sp][migij][cohort][DEN_id] = 0.0;
								}

								if ((bm->TofY + 1) > (MigrateBack[migij][cohort][sp] + migperiod)) {
									Migration[sp][migij][cohort][DEN_id] = 0.0;
								}

								if (sp_debug == 2) {
									fprintf(llogfp, "Time: %e, %s-%d Migration %d Total biomass back into model = %e ", 
										bm->dayt, FunctGroupArray[sp].groupCode, cohort, migij, migbiom * bm->X_CN * mg_2_tonne);
									fprintf(bm->logFile, "Migration[sp][migij][cohort][DEN_id] = %e\n", Migration[sp][migij][cohort][DEN_id] * bm->X_CN * mg_2_tonne);
								}

							}
						}

						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {
								/* Prescribed movement */
								if (qrt < 3)
									newden[sp][cohort][0][ij] = bm->HowFar * (bm->distrib[ij][qrt + 1][cohort][sp] - bm->distrib[ij][qrt][cohort][sp])
											+ bm->distrib[ij][qrt][cohort][sp];
								else
									newden[sp][cohort][0][ij] = bm->HowFar * (bm->distrib[ij][0][cohort][sp] - bm->distrib[ij][qrt][cohort][sp])
											+ bm->distrib[ij][qrt][cohort][sp];
								/*
								 if(sp_debug == 2){

								 fprintf(llogfp,"day: %d, %s-newden[%d][%d]: %e, HowFar: %e, distrib%s-%d-%d-%d: %e, distrib%s-%d-%d-%d: %e\n",
										 bm->TofY, FunctGroupArray[sp].groupCode, cohort, ij, newden[sp][cohort][0][ij], bm->HowFar,
										 FunctGroupArray[sp].groupCode, ij, qrt+1, cohort, bm->distrib[ij][qrt+1][cohort][sp],
										 FunctGroupArray[sp].groupCode, ij, qrt, cohort, bm->distrib[ij][qrt][cohort][sp]);
								 }
								 */

								/* Do environmental checks - FIX - This needs to be tidied up in new code where
								 distinction between vertebrates and invertebrates reduced (talk to Bec)
								 */
								if (enviro_depend) {
									/* If temperature dependent check to see if temperatures suitable here.
									 If not zero the entry. Simialrly for salinity and oxygen.
									 */
									current_enviro = bm->boxes[ij].tr[0][Temp_i];
									if (bm->flagtempdepend && ((current_enviro < min_temp_sp) || (current_enviro > max_temp_sp))) {
										newden[sp][cohort][0][ij] = 0.0;
									}
									current_enviro = bm->boxes[ij].tr[0][Salinity_i];
									if (bm->flagsaltdepend && ((current_enviro < min_salt_sp) || (current_enviro > max_salt_sp))) {
										newden[sp][cohort][0][ij] = 0.0;
									}
									current_enviro = bm->boxes[ij].tr[0][Oxygen_i];
									if (bm->flagO2depend && (current_enviro < min_O2_sp)) {
										newden[sp][cohort][0][ij] = 0.0;
									}

									// If ice dependent and no ice present then not present
									if(bm->ice_on) {
										some_ice = Get_Ice_Presence(bm, sp, cohort, ij, 0, bm->ICE_HABITATlike);
										if(!some_ice){
											newden[sp][cohort][0][ij] = 0.0;
										}
									}
								}

								/* Total up the new proportions just to make sure */
								totboxden[invert_propsum] += newden[sp][cohort][0][ij];

								for (migij = 0; migij < spmigrate; migij++) {

									migperiod = MigrateIO[sp][cohort][migij][Period_id];

									/* Migration out of model domain */
									if ((bm->TofY >= MigrateAway[migij][cohort][sp]) && (bm->TofY < (MigrateAway[migij][cohort][sp] + migperiod)) && (bm->t
											/ 86400.0 > 0.0)) {


										/* Calculate the proportion that are leaving in this timesetp */
										migtime2 = Calculate_Migration_Proportion(bm, llogfp, dt, MigrateAway[migij][cohort][sp], MigrateIO[sp][cohort][migij][Period_id], MigIOBox[ij][migij][cohort][sp]);


										/* Calculate proportion of tot biomass that will
										 migrate out of the system this timestep */
										migbiom = newden[sp][cohort][0][ij] * migtime2;
										newden[sp][cohort][0][ij] -= migbiom;

										/* Update the Migration array to take account of the new
										 immigrants */
										Migration[sp][migij][cohort][DEN_id] += migbiom * totboxden[invert_biosum];

										if (sp_debug == 2){
											fprintf(llogfp, "Time: %e, %s-%d Migration %d Box:%d Biomass out of box = %e (migbiom: %e)\n", 
												bm->dayt, FunctGroupArray[sp].groupCode, cohort, migij, ij, migbiom * totboxden[invert_biosum], migbiom);
										}
									}
								}
							}
						}

						if (sp_debug == 2) {
							for (migij = 0; migij < spmigrate; migij++) {
								fprintf(llogfp, "Time: %e, %s-%d Migration %d Total group biomass outside model is %e\n", 
									bm->dayt, FunctGroupArray[sp].groupCode, cohort, migij, Migration[sp][migij][cohort][DEN_id] * bm->X_CN * mg_2_tonne);
							}
						}

						/* If something doesn't add up normalise */
						if (totboxden[invert_propsum] != 1.0) {
							for (ij = 0; ij < bm->nbox; ij++) {
								if (bm->boxes[ij].type != BOUNDARY) {
									newden[sp][cohort][0][ij] = newden[sp][cohort][0][ij] / (totboxden[invert_propsum] + small_num);
								}
							}
						}

						/* Allocate to new locations */
						if (FunctGroupArray[fgIndex].habitatType != EPIFAUNA) {
							/* Animals allowed in the water column - including prawns */
							for (ij = 0; ij < bm->nbox; ij++) {
								if (bm->boxes[ij].type != BOUNDARY) {
									/* As benthic invertebrates or water column	invertebrates
									 with vertical movement still to happen put entire biomass
									 in bottom-most water layer and set all other layers
									 to zero - divide by volume so back in mgN m-3*/
									bm->boxes[ij].tr[0][pid] = totboxden[invert_biosum] * newden[sp][cohort][0][ij] / (bm->boxes[ij].dz[0] * bm->boxes[ij].area
											+ small_num);
									/*
									 if(sp_debug == 2){
									 fprintf(llogfp,"%s has totboxden: %e, newden[%d][%d]: %e\n",
									 FunctGroupArray[sp].groupCode, totboxden[invert_biosum], cohort, ij, newden[sp][cohort][0][ij]);
									 }
									 */

									for (k = 1; k < bm->boxes[ij].nz; k++)
										bm->boxes[ij].tr[k][pid] = 0;
								}
							}
						} else {
							/* Epibenthos */
							for (ij = 0; ij < bm->nbox; ij++) {
								if (bm->boxes[ij].type != BOUNDARY) {
									bm->boxes[ij].epi[pid] = totboxden[invert_biosum] * newden[sp][cohort][0][ij] / (bm->boxes[ij].area + small_num);
								}
							}
						}
					}

					/* Intermediate biomass check */
					if (sp_debug == 2) {
						totamt = 0;
						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {
								amt = 0;
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									amt += bm->boxes[ij].tr[k][pid];
									totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
									fprintf(llogfp, "Time: %e, sp %s in box: %d layer: %d, ends ddepend with %e (%.20e)\n", 
										bm->dayt, FunctGroupArray[sp].groupCode, ij, k, amt, bm->boxes[ij].tr[k][pid]);
								}
							}
						}
						fprintf(llogfp, "TIme: %e %s total end biom: %e (%e of orig)\n", bm->dayt, FunctGroupArray[sp].groupCode, totamt, totamt / origamt);

					}
					/** For animals in the water column do any vertical movement necessary **/
					if (FunctGroupArray[fgIndex].habitatType != EPIFAUNA) {
						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {

								amt = 0.0;

								/* Calculate total in the local watercolumn */
								for (k = 0; k < bm->boxes[ij].nz; k++){
									amt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

									if (!(_finite(bm->boxes[ij].tr[k][pid] ))) {
										fprintf(stderr, "Ecology_Invert_Migration - Tracer %s in Box %d, layer %d is infinite\n",
												Varname[pid], ij, k);
										abort();
									}
								}
								/* Get vertical distribution - fo any non-mobile groups */
								for (k = 0; k < bm->boxes[ij].nz; k++){
									currentden[fgIndex][cohort][k][ij] = bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area / (amt + small_num);
								}

								/* Get vertical distribution - including environmental constraints */
								Get_Vertical_Distribution(bm, ij, sp, currentden, enviro_depend, day_part, cohort, llogfp);

								for (k = 0; k < bm->boxes[ij].nz; k++) {
									/* Update stored vertdistrib value - so can condition catch timeseries if need be */
									if (FunctGroupArray[sp].isImpacted == TRUE){
										bm->boxes[ij].vert_vdistrib[sp][cohort][k] = tempdistrib[k][cohort];
									}

									/* Redistribute accordingly */
									bm->boxes[ij].tr[k][pid] = amt * tempdistrib[k][cohort] / (bm->boxes[ij].dz[k] * bm->boxes[ij].area + small_num);

									if (!(_finite(bm->boxes[ij].tr[k][pid] ))) {
										printf("amt = %e,  tempdistrib[k][0] = %e, bm->boxes[ij].dz[k] = %e, bm->boxes[ij].area = %e \n",
												amt,  tempdistrib[k][cohort], bm->boxes[ij].dz[k], bm->boxes[ij].area);
										quit("Ecology_Invert_Migration - day: %e, box: %d, layer: %d %s set to %e.\n",
												bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[sp].groupCode,
												bm->boxes[ij].tr[k][pid] );
									}

									/**/
									if (sp_debug == 2) {
										fprintf(llogfp, "Time: %e, sp %s in box: %d layer: %d, ends redistrib with %.20e (amt: %.20e tempdistrib: %.20e)\n",
											bm->dayt, FunctGroupArray[sp].groupCode, ij, k, bm->boxes[ij].tr[k][pid], amt, tempdistrib[k][cohort]);
									}
									/**/

								}
							}
						}
					}

					/* Final biomass check */
					if (sp_debug == 2) {
						totamt = 0;
						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {
								amt = 0;
								if (FunctGroupArray[fgIndex].habitatType != EPIFAUNA) {
									for (k = 0; k < bm->boxes[ij].nz; k++) {
										amt += bm->boxes[ij].tr[k][pid];
										totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
										fprintf(llogfp, "Time: %e, sp %s in box: %d layer: %d, ends with %e (%e, dz: %e, area: %e)\n", 
											bm->dayt, FunctGroupArray[sp].groupCode, ij, k, amt, bm->boxes[ij].tr[k][pid], bm->boxes[ij].dz[k], bm->boxes[ij].area);
									}
								} else {
									amt += bm->boxes[ij].epi[pid];
									totamt += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
								}
							}
						}
						fprintf(llogfp, "Time: %e, %s total end biom: %e (%e of orig)\n", bm->dayt, FunctGroupArray[sp].groupCode, totamt, totamt / origamt);
					}
				}
			}
		}
	}

	/* Update fisheries target groups */
	for(ij=0; ij<bm->nbox; ij++){
		if(bm->boxes[ij].type != BOUNDARY){
			/* Pelagic invertebrates */

			for(sp = 0; sp < bm->K_num_tot_sp; sp++){
				if(FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].isImpacted == TRUE){
					for(cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++){

						pid = FunctGroupArray[sp].totNTracers[cohort];

						if(FunctGroupArray[sp].habitatType == WC){
							for(k=0; k<bm->boxes[ij].nz; k++){
								bm->totbiom[sp] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
								bm->targetspbiom[sp][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
							}
						}else if(FunctGroupArray[sp].habitatType == SED){
							for(k=0; k<bm->boxes[ij].sm.nz; k++){
								bm->totbiom[sp] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
								bm->targetspbiom[sp][ij] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
							}
						}else{
							bm->totbiom[sp] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
							bm->targetspbiom[sp][ij] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
						}
					}
				}
			}
		}
	}
	free4d(currentden);
	return;
}

/**
 *	\brief This routine introduces invading species by scaling existing trophic group.
 *
 *	Incudes scaling for vertebrate and invertebrate groups
 *
 */
void Ecology_Invading_Species(MSEBoxModel *bm, double dt, FILE *llogfp) {
	int ij, k, den, n, curr_ind, last_ind, b, chkbox, nb, chrtstage, habsp, go_there, found_food, prey, pn, preystage, bk;
	double InvadeScalar = 0.0, InvadeHowFar = 0.0, step1 = 0.0, tot_scalar = 0.0, this_depth = 0.0,
        sp_like = 0.0;
    double sp_likeREEF, sp_likeFLAT, sp_likeSOFT, sp_likeCANYON, preyamt, this_scalar, dist;

	if ((bm->dayt < bm->InvaderStartDay) || (bm->dayt > bm->InvaderEndDay))
		return;

	switch (bm->invading_sp_model) {
	case no_invader: /* Nothing to do so continue */
		break;
	case simple_invader: /* Simple invading species */
		if (FunctGroupArray[bm->InvaderIndex].isVertebrate == TRUE) {
			/* Invading species is a vertebrate so scale numbers in
			 appropriate cohorts. Do it only in first entry box as
			 explicit movement will move it from there
			 */
			for (n = bm->minInvaderAge; n < bm->maxInvaderAge; n++) {
				den = FunctGroupArray[bm->InvaderIndex].NumsTracers[n];

				for (k = 0; k < bm->boxes[bm->InvaderEntryBox].nz; k++) {
					bm->boxes[bm->InvaderEntryBox].tr[k][den] *= (1.0 + bm->InvaderScalar);
				}
			}
		} else {
			/* Invading species is an invertebrate so scale biomass in first cell
			 and spill it to adjacent cells through time, if not explicitly
			 migrating already (done via InvadingArray, which is set up on read-in).
			 */

			step1 = (bm->dayt - bm->InvaderStartDay) / bm->Invadedt;
			InvadeHowFar = (bm->dayt - bm->InvaderStartDay) / (bm->InvaderSatDay - bm->InvaderStartDay);
			curr_ind = (int) (ceil(step1));
			if (curr_ind > bm->Invadendt)
				curr_ind = bm->Invadendt;
			last_ind = (int) (floor(step1));
			if (last_ind > bm->Invadendt)
				last_ind = bm->Invadendt;

			for (ij = 0; ij < bm->nbox; ij++) {
				if (bm->dayt < bm->InvaderSatDay) { /* Still spreading - below saturation */
					InvadeScalar = InvadeHowFar * (bm->InvadeArray[ij][curr_ind] - bm->InvadeArray[ij][last_ind]) + bm->InvadeArray[ij][curr_ind];
				} else
					/* At saturation so all increasing at same rate as inflow point */
					InvadeScalar = bm->InvaderScalar;
				for (k = 0; k < bm->boxes[ij].nz; k++) {
					bm->boxes[ij].tr[k][bm->InvaderPID] *= (1.0 + InvadeScalar);
				}
			}
		}
		break;
	case conditional_invader:

		Util_Init_2D_Double(bm->invader_spread_scalars, bm->wcnz, bm->max_nconn + 1, 0.0);
		// First get new entrants
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->boxes[b].nz; k++) {
				if (FunctGroupArray[bm->InvaderIndex].isVertebrate == TRUE) {
					/* Invading species is a vertebrate so scale numbers in appropriate cohorts. */
					for (n = bm->minInvaderAge; n < bm->maxInvaderAge; n++) {
						den = FunctGroupArray[bm->InvaderIndex].NumsTracers[n];
						bm->boxes[bm->InvaderEntryBox].tr[k][den] *= (1.0 + bm->InvaderScalar);
					}
				} else {
					/* Invading species is an invertebrate so scale biomass in first cell
					 and spill it to adjacent cells through time */
					bm->boxes[b].tr[k][bm->InvaderPID] *= (1.0 + InvadeScalar);
				}
			}

			// Now spread to nearby boxes with correct conditions
			tot_scalar = 0.0;
			for (chkbox = 0; chkbox < bm->boxes[b].nconn; chkbox++) {
				nb = bm->boxes[b].ibox[chkbox];
				this_depth = bm->boxes[nb].botz;
				if ((this_depth <= (-1.0 * FunctGroupArray[bm->InvaderIndex].speciesParams[mindepth_id])) && (this_depth >= (-1.0 * bm->InvaderMaxDepth))) {
					for (n = bm->minInvaderAge; n < bm->maxInvaderAge; n++) {

						/* Get details of feeding preferences */
						if (n < FunctGroupArray[bm->InvaderIndex].speciesParams[age_mat_id])
							chrtstage = 0;
						else
							chrtstage = 1;


						// Depth ok so check habitat
						sp_like = 0;
						if(FunctGroupArray[bm->InvaderIndex].speciesParams[habitat_dependent_id] > 0){
							sp_likeREEF = bm->HABITATlike[bm->InvaderIndex][chrtstage][bm->REEFcover_id];
							sp_likeFLAT = bm->HABITATlike[bm->InvaderIndex][chrtstage][bm->FLATcover_id];
							sp_likeSOFT = bm->HABITATlike[bm->InvaderIndex][chrtstage][bm->SOFTcover_id];
							sp_likeCANYON = bm->HABITATlike[bm->InvaderIndex][chrtstage][bm->CANYONcover_id];
							if ((sp_likeREEF > 0.0) || (sp_likeFLAT > 0.0) || (sp_likeSOFT > 0.0) || (sp_likeCANYON > 0.0))
								sp_like = 1;

							if(!sp_like) {
								for(habsp = 0; habsp < bm->K_num_tot_sp; habsp++){
									if (FunctGroupArray[habsp].isCover == TRUE) {
										sp_like = bm->HABITATlike[bm->InvaderIndex][chrtstage][FunctGroupArray[habsp].coverID] * bm->coveramt[FunctGroupArray[habsp].coverID][nb];
										if (sp_like)
											break;
									}
								}
							}
						} else {
							sp_like = 1;
						}

						if (sp_like) {  // Habitat found in potential new location
							for (k = 0; k < bm->boxes[nb].nz; k++) {
								// Then check the environment
								go_there = Invade_Spread(bm, bm->InvaderIndex, llogfp, b, nb, k, &dist);
								found_food = 0;
								if (go_there) {  // Conditions suitable so check prey
									for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
										if (FunctGroupArray[prey].habitatType == WC){
											switch (FunctGroupArray[prey].groupAgeType) {
												case AGE_STRUCTURED:
													break;
												case AGE_STRUCTURED_BIOMASS:	/* Intentional follow through */
												case BIOMASS:
													for (pn = 0; pn < FunctGroupArray[prey].numCohorts; pn++) {

														/* Get details of feeding preferences */
														if (pn < FunctGroupArray[prey].speciesParams[age_mat_id])
															preystage = 0;
														else
															preystage = 1;

														preyamt = bm->boxes[nb].tr[k][FunctGroupArray[prey].totNTracers[pn]] * bm->pSPVERTeat[bm->InvaderIndex][prey][chrtstage][preystage];
														if (preyamt) {
															found_food = 1;
															break;
														}
													}
													break;
											}
										}
										if (FunctGroupArray[prey].habitatType == SED){
											preyamt = bm->boxes[nb].sm.tr[k][FunctGroupArray[prey].totNTracers[0]];
											if (preyamt) {
												found_food = 1;
											}
										}
										if (FunctGroupArray[prey].habitatType == EPIFAUNA){
											for (pn = 0; pn < FunctGroupArray[prey].numCohorts; pn++) {

												/* Get details of feeding preferences */
												if (pn < FunctGroupArray[prey].speciesParams[age_mat_id])
													preystage = 0;
												else
													preystage = 1;

												preyamt = bm->boxes[nb].epi[FunctGroupArray[prey].totNTracers[pn]];
												if (preyamt) {
													found_food = 1;
													break;
												}
											}
										}
										if (found_food)  // Break the count as found food at the new location
											break;
									}
								}

								if (found_food ) {  // All a go so lets find out how much moves
									this_scalar = bm->InvaderScalar * bm->InvaderSpeed / dist;   // dt already taken into account in calculation of bm->InvaderScalar
									bm->invader_spread_scalars[chkbox][k] = this_scalar;
									tot_scalar += this_scalar;
								}
							}
						}
					}
				}
			}
			bm->invader_spread_scalars[chkbox][k] = bm->InvaderScalar;  // Actually current source box
			tot_scalar += bm->InvaderScalar;

			// Normalise the scalars
			if (tot_scalar > 0.0) {
				for (chkbox = 0; chkbox < bm->boxes[b].nconn; chkbox++) {
					bm->invader_spread_scalars[chkbox][k] /= tot_scalar;
				}

			// Now do the invader dispersal
				for (chkbox = 0; chkbox < bm->boxes[b].nconn; chkbox++) {
					nb = bm->boxes[b].ibox[chkbox];
					for (k = 0; k < bm->boxes[nb].nz; k++) {
						bk = k;
						if(bk >= bm->boxes[b].nz)
							bk = bm->boxes[b].nz - 1;
						this_scalar = bm->invader_spread_scalars[chkbox][k];
						if (FunctGroupArray[bm->InvaderIndex].isVertebrate == TRUE) {
							/* Invading species is a vertebrate so scale numbers in appropriate cohorts. */
							for (n = bm->minInvaderAge; n < bm->maxInvaderAge; n++) {
								den = FunctGroupArray[bm->InvaderIndex].NumsTracers[n];
								bm->boxes[nb].tr[k][den] += this_scalar * bm->boxes[b].tr[bk][den];
							}
						} else {
							/* Invading species is an invertebrate so scale biomass in first cell
								and spill it to adjacent cells through time */
							bm->boxes[b].tr[k][bm->InvaderPID] += this_scalar * bm->boxes[b].tr[bk][bm->InvaderPID];
						}
					}
				}
				// Reset local numbers or biomass to reflect those that dispersed
				for (k = 0; k < bm->boxes[b].nz; k++) {
					this_scalar = bm->invader_spread_scalars[b][k];
					if (FunctGroupArray[bm->InvaderIndex].isVertebrate == TRUE) {
						/* Invading species is a vertebrate so scale numbers in appropriate cohorts. */
						for (n = bm->minInvaderAge; n < bm->maxInvaderAge; n++) {
							den = FunctGroupArray[bm->InvaderIndex].NumsTracers[n];
							bm->boxes[b].tr[k][den] *= this_scalar;
						}
					} else {
						/* Invading species is an invertebrate so scale biomass in first cell
						 and spill it to adjacent cells through time */
						bm->boxes[b].tr[k][bm->InvaderPID] *= this_scalar;
					}
				}
			}
		}
		break;

	case complex_invader: /* More complex invading species */
		quit("No such code for this invader case - only simple case (flaginvade = 1) coded to date\n");
		break;
	default:
		quit("No such code for this invader case - only simple case (flaginvade = 1) coded to date\n");
		break;
	}

	return;
}


/**
 * \brief Calculate the larvaldistrib values for the given species.
 *
 * These are used in vertebrate_reproduction to calculate the num_recruits.
 */
int Invade_Spread(MSEBoxModel *bm, int sp, FILE *llogfp, int b, int nb, int k, double *dist ) {
    int temp_sensitive_sp = (int)(FunctGroupArray[sp].speciesParams[flagtempsensitive_id]);
    int salt_sensitive_sp = (int)(FunctGroupArray[sp].speciesParams[flagSaltSensitive_id]);
    double min_temp_sp = FunctGroupArray[sp].speciesParams[min_move_temp_id];
    double max_temp_sp = FunctGroupArray[sp].speciesParams[max_move_temp_id];
    double min_salt_sp = FunctGroupArray[sp].speciesParams[min_move_salt_id];
    double max_salt_sp = FunctGroupArray[sp].speciesParams[max_move_salt_id];
    double min_O2_sp = FunctGroupArray[sp].speciesParams[min_O2_id];
    double there_temp = bm->boxes[nb].tr[k][Temp_i];
    double there_salt = bm->boxes[nb].tr[k][Salinity_i];
    double there_o2 = bm->boxes[nb].tr[k][Oxygen_i];
    int go_there = 0;

    double xdiff = bm->boxes[b].inside.x - bm->boxes[nb].inside.x;
    double ydiff = bm->boxes[b].inside.y - bm->boxes[nb].inside.y;
    *dist = sqrt(xdiff * xdiff + ydiff * ydiff);

    if ((!temp_sensitive_sp) && (!salt_sensitive_sp) && (!bm->flagO2depend))
        go_there = 1;

    if (temp_sensitive_sp) {
        if ( (min_temp_sp < there_temp ) || (max_temp_sp > there_temp ))
            go_there = 0;
        else
            go_there = 1;
    }

    if (salt_sensitive_sp) {
        if ( (min_salt_sp < there_salt ) || (max_salt_sp > there_salt ))
            go_there = 0;
        else
            go_there = 1;
    }

    if (bm->flagO2depend) {
        if (there_o2 > min_O2_sp )
            go_there = 1;
        else
            go_there = 0;
    }

    return go_there;

}
/**
 * \brief Calculate the larvaldistrib values for the given species.
 *
 * These are used in vertebrate_reproduction to calculate the num_recruits.
 */
int Larval_Dispersal(MSEBoxModel *bm, int sp, FILE *llogfp) {

	int ij;
	int year = (bm->t / 86400.0) / 365.0;
	double totlarvae = 0;
	int recipientbox, donorbox;
	ij = 0;

	fprintf(llogfp, "Larval_Dispersal - year = %d\n", year);
	fprintf(logfp, "bm->larvalYears = %d\n", bm->larvalYears);
	fprintf(llogfp, "bm->larval_rewind = %d\n", bm->larval_rewind);

	if (year >= bm->larvalYears) {
		if (bm->larval_rewind == TRUE)
			year = 0;
		else
			year = bm->larvalYears;

	}

	fprintf(llogfp, "updated - year = %d\n", year);

	// Do the matrix multiplication of connectivitymatrx * adults
	for (recipientbox = 0; recipientbox < bm->nbox; recipientbox++) {
		bm->larvaldistrib[recipientbox][sp] = 0;
		if (bm->boxes[recipientbox].type != BOUNDARY) {
			for (donorbox = 0; donorbox < bm->nbox; donorbox++) {
				bm->larvaldistrib[recipientbox][sp] += bm->recruit_hdistrib[donorbox][sp] * bm->connectivitymatrix[sp][year][donorbox][recipientbox];
				totlarvae += bm->larvaldistrib[recipientbox][sp];
			}
		}
	}

	//Normalize
	for (recipientbox = 0; recipientbox < bm->nbox; recipientbox++) {
		bm->larvaldistrib[recipientbox][sp] = bm->larvaldistrib[recipientbox][sp] / (totlarvae + small_num);
	}

	/* Print the proportional spatial dist of larvae and adults*/
	// if (bm->newmonth)  {
	fprintf(llogfp, "Species: %s , For each box, Prop of Adults (column 1) and Prop of Recruits Settling (column 2) \n", FunctGroupArray[sp].groupCode);
	for (ij = 0; ij < bm->nbox; ij++) {
		fprintf(llogfp, " %e  %e  \n", bm->recruit_hdistrib[ij][sp], bm->larvaldistrib[ij][sp]);
	}
	// }

	return 0;
}

/**************************************************************************************************************************************************/

/*
 * \brief Helper routine to determines vertical position in the water column - for age-structured groups (i.e. "vertebrates")
 *
 */

void Get_Vertical_Distribution(MSEBoxModel *bm, int ij, int species, double ****currentden, int enviro_depend, int day_part, int cohort, FILE *llogfp){
	int layerk, diffdeep, k, tracker_id;
	int flagdem = (int) (FunctGroupArray[species].speciesParams[flagdem_id]);
	int maxdeep = bm->wcnz;
	double sumnzj1, sumnza1, sumnzj2, sumnza2, current_enviro;
	double min_temp_sp = FunctGroupArray[species].speciesParams[min_move_temp_id];
	double max_temp_sp = FunctGroupArray[species].speciesParams[max_move_temp_id];
	double min_salt_sp = FunctGroupArray[species].speciesParams[min_move_salt_id];
	double max_salt_sp = FunctGroupArray[species].speciesParams[max_move_salt_id];
	double min_O2_sp = FunctGroupArray[species].speciesParams[min_O2_id];
	int totaldeep, first_id, second_id, stage;
	int age_mat = (int) (FunctGroupArray[species].speciesParams[age_mat_id]);

	int do_debug = 0;
	if ((species == bm->which_check) && (bm->dayt >= bm->checkstart))
		do_debug = 1;

	if(cohort < age_mat)
		stage = juv_id;
	else
		stage = adult_id;

	if(cohort <= -1){
		// Doing adults and juveniles in bulk
		tracker_id = adult_id;
	} else {
		// Doing a specific cohort
		tracker_id = stage;
	}

	/* Load in overwintering or normal vertical distributions */
	if(FunctGroupArray[species].isMobile){
		for (k = 0; k < bm->wcnz; k++) {
			step1distrib[k][juv_id] = FunctGroupArray[species].distrib_VERTICAL[day_part][k][juv_id];
			step1distrib[k][tracker_id] = FunctGroupArray[species].distrib_VERTICAL[day_part][k][tracker_id];

			if (FunctGroupArray[species].speciesParams[overwintering_id] > 0) {
				step1distrib[k][juv_id] = FunctGroupArray[species].distrib_OVERWINTER[k][juv_id];
				step1distrib[k][tracker_id] = FunctGroupArray[species].distrib_OVERWINTER[k][tracker_id];
			}
		}
	} else {
		if(cohort == -1){
			first_id = juv_id;
			second_id = adult_id;
		}else{
			if(cohort < age_mat){
				first_id = cohort;
				second_id = age_mat;
			} else {
				first_id = juv_id;
				second_id = cohort;
			}
		}

		for (k = 0; k < bm->wcnz; k++) {
			step1distrib[k][juv_id] = currentden[species][first_id][k][ij];
			step1distrib[k][tracker_id] = currentden[species][second_id][k][ij];
		}
	}

	if(do_debug){
		for (k = 0; k < bm->wcnz; k++) {
			fprintf(llogfp,"Time: %e %s box %d-%d day_part: %d, step1-juv: %e (%e), step1-tracker: %e (%e), step1-adult: %e (%e) \n",
				bm->dayt, FunctGroupArray[species].groupCode, ij, k, day_part, step1distrib[k][juv_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][juv_id],
				 step1distrib[k][tracker_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][tracker_id],
				   step1distrib[k][adult_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][adult_id]);
		}
	}

	/* If considering a vertebrate group in an area that is too shallow to have
	 all the water column layers present rescale */
	/* Calculate vertical depth contribution - start with ideal distribution */
	totaldeep = bm->boxes[ij].nz;


	if ((totaldeep < maxdeep) && FunctGroupArray[species].isMobile) {
		/* If considering a vertebrate group in an area that is too
		 shallow to have all the water column layers present rescale */
		diffdeep = maxdeep - totaldeep;
		sumnzj1 = 0.0;
		sumnza1 = 0.0;
		sumnzj2 = 0.0;
		sumnza2 = 0.0;
		for (k = 0; k < bm->boxes[ij].nz; k++) {
			layerk = k + diffdeep;

			if(cohort <= -1){
				// Doing adults and juveniles in bulk - so make sure do juvenile case, adult done under tracker_id and store_id
				sumnzj1 += step1distrib[layerk][juv_id];
				sumnzj2 += step1distrib[k][juv_id];
			} else {
				// Doing a specific cohort - done under tracker id and store_id
			}
			sumnza1 += step1distrib[layerk][tracker_id];
			sumnza2 += step1distrib[k][tracker_id];

		}

		if (sumnzj1 < sumnzj2) {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				tempdistrib[k][juv_id] = step1distrib[k][juv_id] / sumnzj2;
			}

		} else if (!sumnzj1) {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				tempdistrib[k][juv_id] = 0;
			}

			if (!flagdem) {
				/* If pelagic */
				k = bm->boxes[ij].nz - 1;
				tempdistrib[k][juv_id] = 1;
			} else {
				/* If demersal */
				k = 0;
				tempdistrib[k][juv_id] = 1;
			}
		} else {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				layerk = k + diffdeep;
				tempdistrib[k][0] = step1distrib[layerk][juv_id] / sumnzj1;
			}
		}
		if (sumnza1 < sumnza2) {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				tempdistrib[k][tracker_id] = step1distrib[k][tracker_id] / sumnza2;
			}
		} else if (!sumnza1) {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				tempdistrib[k][tracker_id] = 0;
			}

			if (!flagdem) {
				/* If pelagic */
				k = bm->boxes[ij].nz - 1;
				tempdistrib[k][tracker_id] = 1;
			} else {
				/* If demersal */
				k = 0;
				tempdistrib[k][tracker_id] = 1;
			}
		} else {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				layerk = k + diffdeep;
				tempdistrib[k][tracker_id] = step1distrib[layerk][tracker_id] / sumnza1;
			}
		}

	} else {
		for (k = 0; k < bm->boxes[ij].nz; k++) {
			tempdistrib[k][juv_id] = step1distrib[k][juv_id];
			tempdistrib[k][tracker_id] = step1distrib[k][tracker_id];
		}
	}


	if(do_debug){
		for (k = 0; k < bm->wcnz; k++) {
			fprintf(llogfp,"Time: %e %s box %d-%d day_part: %d, temp-juv: %e (%e), temp-tracker: %e (%e), temp-adult: %e (%e) \n",
				bm->dayt, FunctGroupArray[species].groupCode, ij, k, day_part, tempdistrib[k][juv_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][juv_id],
					tempdistrib[k][tracker_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][tracker_id],
					tempdistrib[k][adult_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][adult_id]);
		}
	}

	/* Correct for any environmental constraintts */
	if (enviro_depend) {
		for (k = 0; k < bm->boxes[ij].nz; k++) {
			if (bm->flagtempdepend) {
				current_enviro = bm->boxes[ij].tr[k][Temp_i];
				if ((current_enviro < min_temp_sp) || (current_enviro > max_temp_sp)) {
					tempdistrib[k][juv_id] = 0.0;
					tempdistrib[k][adult_id] = 0.0;

					if(do_debug){
						fprintf(llogfp,"Time: %e %s box %d-%d day_part: %d, temp-juv: %e (%e), temp-tracker: %e (%e), temp-adult: %e (%e) current_enviro: %e, min_temp: %e, max_temp: %e\n",
							bm->dayt, FunctGroupArray[species].groupCode, ij, k, day_part, tempdistrib[k][juv_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][juv_id],
								tempdistrib[k][tracker_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][tracker_id],
								tempdistrib[k][adult_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][adult_id],
								current_enviro, min_temp_sp, max_temp_sp);
					}

				}
			}
			if (bm->flagsaltdepend) {
				current_enviro = bm->boxes[ij].tr[k][Salinity_i];
				if ((current_enviro < min_salt_sp) || (current_enviro > max_salt_sp)) {
					tempdistrib[k][juv_id] = 0.0;
					tempdistrib[k][adult_id] = 0.0;

					if(do_debug){
						fprintf(llogfp,"Time: %e %s box %d-%d day_part: %d, temp-juv: %e (%e), temp-tracker: %e (%e), temp-adult: %e (%e) current_enviro: %e, min_salt: %e, max_salt: %e\n",
							bm->dayt, FunctGroupArray[species].groupCode, ij, k, day_part, tempdistrib[k][juv_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][juv_id],
								tempdistrib[k][tracker_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][tracker_id],
								tempdistrib[k][adult_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][adult_id],
								current_enviro, min_salt_sp, max_salt_sp);
					}

				}
			}
			if (bm->flagO2depend) {
				current_enviro = bm->boxes[ij].tr[k][Oxygen_i];
				if (current_enviro < min_O2_sp) {
					tempdistrib[k][juv_id] = 0.0;
					tempdistrib[k][adult_id] = 0.0;

					if(do_debug){
						fprintf(llogfp,"Time: %e %s box %d-%d day_part: %d, temp-juv: %e (%e), temp-tracker: %e (%e), temp-adult: %e (%e) current_enviro: %e, min_O2: %e\n",
							bm->dayt, FunctGroupArray[species].groupCode, ij, k, day_part, tempdistrib[k][juv_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][juv_id],
								tempdistrib[k][tracker_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][tracker_id],
								tempdistrib[k][adult_id], FunctGroupArray[species].distrib_VERTICAL[day_part][k][adult_id],
								current_enviro, min_O2_sp);
					}

				}
			}

		}
	}
}
