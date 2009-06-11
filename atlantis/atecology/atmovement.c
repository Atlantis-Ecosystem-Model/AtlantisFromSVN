/**************************************************************************//**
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

 5/10/2005 Moved total abundance reporting code to TotalAbundance()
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
 Fixed the Invert_Migration function. Changed all code in this function to
 use the K_num_tot_sp and then check the isVertebrate flag instead of using the
 K_num_vert_sp flag. Changed all code to use the getCurrentStockID function.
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
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atecology.h"

FPTYPE CalculateClearanceRates(MSEBoxModel *bm, FILE *llogfp, int sp, int cohort, int ij) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE step1, clear;
	int prey, chrtstage;
	//	FPTYPE VERTfoodAnim = 0.0;
	//	FPTYPE VERTfoodPlant = 0.0;
	//	FPTYPE VERTfoodDead  = 0.0;
	FPTYPE invertPreyAmount;
	FPTYPE E1_sp = FunctGroupArray[sp].speciesParams[E1_id];
	FPTYPE E2_sp = FunctGroupArray[sp].speciesParams[E2_id];
	FPTYPE E3_sp = FunctGroupArray[sp].speciesParams[E3_id];
	FPTYPE KDEP_sp = FunctGroupArray[sp].speciesParams[KDEP_id];
	FPTYPE C_SP = 0;
	FPTYPE mum_SP = 0;

	C_SP = FunctGroupArray[sp].processProps[cohort].SP_C_per_day;
	mum_SP = FunctGroupArray[sp].processProps[cohort].mum_per_day;

	if (bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		fprintf(llogfp, "CalculateClearanceRates input parameters sp = %d, cohort = %d, E1_sp = %e, E2_sp = %e, E3_sp = %e, KDEP_sp = %e\n", sp,
				cohort, E1_sp, E2_sp, E3_sp, KDEP_sp);

		fprintf(llogfp, "FunctGroupArray[sp].processProps[cohort].SP_C = %.20e\n", C_SP);
		fprintf(llogfp, "FunctGroupArray[sp].processProps[cohort].mum= %.20e\n", mum_SP);

	}

	/* Get details of feeding preferences */
	if (cohort < FunctGroupArray[sp].speciesParams[age_mat_id])
		chrtstage = 0;
	else
		chrtstage = 1;

	/* Vertebrate prey - juvenile */
	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE) {
			if (FunctGroupArray[prey].groupType == AGE_STRUCTURED) {
				step1 = min(1.0, bm->pSPVERTeat[sp][prey][chrtstage][juv_id] / (bm->refuge_status[prey][ij][0] + small_num));
				VERTfoodAnim[ij][cohort] += step1 * bm->atEcologyModule->preyamt[prey][ij][juv_id];

			}
		}
	}

	/* Vertebrate prey - juvenile */
	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE) {
			if (FunctGroupArray[prey].groupType == AGE_STRUCTURED) {

				step1 = min(1.0, bm->pSPVERTeat[sp][prey][chrtstage][adult_id] / (bm->refuge_status[prey][ij][1] + small_num));
				VERTfoodAnim[ij][cohort] += step1 * bm->atEcologyModule->preyamt[prey][ij][adult_id];
			}
		}
	}

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		int preyID = groupMovementOrder[prey];
		if (FunctGroupArray[preyID].speciesParams[flag_id] == TRUE) {
			switch (FunctGroupArray[preyID].groupType) {
			case AGE_STRUCTURED:
				/*Do nothing handled above */
				break;
			case AGE_STRUCTURED_BIOMASS:

				/* the preyAmt values is a summation of adult and juv values so we don't need to worry about adding the cohort values.*/
				VERTfoodAnim[ij][cohort] += FunctGroupArray[sp].pSPEat[0][preyID][wc_id] * bm->atEcologyModule->preyamt[preyID][ij][0];

				break;
			case BIOMASS:

				invertPreyAmount = FunctGroupArray[sp].pSPEat[0][preyID][wc_id] * bm->atEcologyModule->preyamt[preyID][ij][0];
				if (FunctGroupArray[preyID].habitat_type == EPIFAUNA)
					invertPreyAmount = invertPreyAmount / (KDEP_sp + small_num);

				switch (FunctGroupArray[preyID].invert_type) {
				case LG_PHY:
				case SM_PHY:
				case DINOFLAG:
				case PHYTOBEN:
				case SEAGRASS:
				case MICROPHTYBENTHOS:
					VERTfoodPlant[ij][cohort] += invertPreyAmount;
					break;
				case LAB_DET:
					VERTfoodDead[ij][cohort] += invertPreyAmount;
					break;
				case CARRION:
					VERTfoodAnim[ij][cohort] += invertPreyAmount;
					break;
				case REF_DET:
					VERTfoodDead[ij][cohort] += invertPreyAmount;
					break;
				default: /* All the rest */
					VERTfoodAnim[ij][cohort] += invertPreyAmount;
					break;
				}
				break;
			}
		}
	}

	//
	//	clear = bm->C_spVERT[sp][n] / (1.0 + (VERTfoodAnim[ij][n] * E1_sp
	//			+ VERTfoodPlant[ij][n] * E2_sp + VERTfoodDead[ij][n] * E3_sp)
	//			* bm->C_spVERT[sp][n] / bm->mum_spVERT[sp][n]);


	/* Feeding rates resulting from this level of food supply */
	clear = C_SP / (1.0 + (VERTfoodAnim[ij][cohort] * E1_sp + VERTfoodPlant[ij][cohort] * E2_sp + VERTfoodDead[ij][cohort] * E3_sp) * C_SP / mum_SP);

	if (bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		fprintf(
				llogfp,
				"CalculateClearanceRates sp = %d, cohort = %d, box = %d, VERTfoodAnim[ij][cohort] = %.20e, VERTfoodPlant[ij][cohort] = %.20e, VERTfoodDead[ij][cohort] = %.20e, clear = %.20e\n",
				sp, cohort, ij, VERTfoodAnim[ij][cohort], VERTfoodPlant[ij][cohort], VERTfoodDead[ij][cohort], clear);
	}
	return clear;

}

/**************************************************************************//**
 *	\brief This routine calculates any movements by vertebrates
 *	(horizontal or vertical)
 *****************************************************************************/
void Total_Verts_And_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp) {
	int ij = 0, k = 0, n = 0, qrt = 0, sp = 0, nid = 0, flagmother = 0, layerk = 0, diff = 0, relk = 0, flagsp = 0, spjmin = 0, spjmax = 0, spamin =
			0, spamax = 0, age_mat = 0, sp_ddepend_move = 0, day_part = 0, localised_recruit = 0, sn = 0, rn = 0, den = 0, pid = 0, diffdeep = 0,
			totaldeep = 0, mig_done = 0, spmigrate = 0, bearlive = 0, stage = 0, flagimposecatch = 0, chrtstage = 0, flagdem = 0, stock_id = 0,
			spupdatemig = 0, i = 0, do_debug = 0, recalc_needed = 0, decdis = 0, do_debug2 = 0, sp_feed_while_spawn = 0, sp_spawn_now = 0;
	FPTYPE ldayt = bm->t / 86400.0;
	FPTYPE migtemp = 86400.0 / dt;
	int maxdeep = bm->wcnz;
	int maxij = bm->K_num_stocks_per_sp;
	FPTYPE clear = 0, E1_sp = 0, E2_sp = 0, E3_sp = 0, spSpeed = 0, vertdistrib = 0, KDEP_sp = 0, mignum = 0, mignum_actual = 0, spawnmove = 0,
			totmig = 0, totad = 0, midpoint = 0, sumnzj1 = 0, sumnza1 = 0, sumnzj2 = 0, sumnza2 = 0, FSMG_grow = 0, migtime = 0, oldden = 0, cdepth =
					0, totdenom = 0, min_temp_sp = 0, max_temp_sp = 0, maxstock = 0, min_spawntemp_sp = 0, max_spawntemp_sp = 0, current_temp = 0,
			temp_effect = 0, finalmig = 0, avgsn = 0, avgrn = 0, sumdiff = 0, dynsn = 0, dynrn = 0, flagchannel;

	int **counted;
	int cohort, rij, rangeid;
	FPTYPE orig_val, nbox_spread;
	int adbox, chkbox;
	FPTYPE prop_range;
	int prij, rrid;

	nid = -100;
	counted = AllocInit2DArrayInt(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);

	if (bm->debug && (((bm->debug > debug_eat) || ((bm->debug > debug_spawn) && (bm->debug < debug_biom))) && (bm->dayt >= bm->checkstart)))
		do_debug = 1;
	else
		do_debug = 0;

	mig_done = 0;

	if (verbose)
		printf("Dealing with migration\n");

	/* Determine current date and metabolic parameter values.
	 Bases everything on the latitude of box 0, so don't have to worry
	 about accidently calling a box that isn't in the geometry being used. */
	midpoint = bm->boxes[1].inside.y;

	ParameterQ10(bm, &bm->boxes[1], ldayt, 1, 0, bm->boxes[1].nz - 1, midpoint, wc_id, llogfp);

	day_part = bm->flagday; // 1 = day time, 0 = night time
	qrt = bm->QofY;

	/* Initialise local arrays */
	Init2DArrayDouble(bm->targetspbiom, bm->K_num_tot_sp, bm->nbox, 0.0);
	Init2DArrayDouble(totden, bm->K_num_tot_sp, bm->K_num_cohorts, 0.0);
	Init2DArrayDouble(leftden, bm->K_num_tot_sp, bm->K_num_cohorts, 0.0);
	Init4DArrayDouble(currentden, bm->K_num_tot_sp, bm->K_num_cohorts, bm->wcnz, bm->nbox, 0.0);
	Init4DArrayDouble(newden, bm->K_num_tot_sp, bm->K_num_cohorts, bm->wcnz, bm->nbox, 0.0);
	Init3DArrayDouble(VERTinfo, bm->K_num_tot_sp, bm->K_num_cohorts, 3, 0.0);
	Init3DArrayDouble(init_stock_struct_prop, bm->K_num_tot_sp, bm->K_num_cohorts, bm->K_num_stocks_per_sp, 0.0);
	Init3DArrayDouble(bm->stock_struct_prop, bm->K_num_tot_sp, bm->K_num_cohorts, bm->K_num_stocks_per_sp, 0.0);

	Init3DArrayDouble(bm->HomeRangeTotal, bm->K_num_homerange, bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);

	for (ij = 0; ij < bm->nbox; ij++) {
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			bm->atEcologyModule->preyamt[sp][ij][juv_id] = 0.0;
			bm->atEcologyModule->preyamt[sp][ij][adult_id] = 0.0;
		}
		/* Initialise as needed */
		for (k = 0; k < 4; k++)
			bm->coveramt[k][ij] = 0.0;
	}

	/* Determine tot numbers per cohort per species and total
	 amount of each prey in each box of the bay */

	for (ij = 0; ij < bm->nbox; ij++) {

		/* Determine initial biomasses */
		if (bm->boxes[ij].type != BOUNDARY) {
			cdepth = bm->boxes[ij].botz;
			diff = bm->wcnz - bm->boxes[ij].nz;
			for (k = 0; k < bm->boxes[ij].nz; k++) {

				/* Initialise whether species counted in this depth band */
				Init2DArrayInt(counted, bm->K_num_tot_sp, bm->K_num_cohorts, 0.0);

				/* Determine relative depth */
				relk = k + diff;
				for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
					flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);

					/* Skip over groups not in the model */
					if (!flagsp)
						continue;

					if (FunctGroupArray[sp].habitat_type == WC) {
						switch (FunctGroupArray[sp].groupType) {
						case AGE_STRUCTURED:
							/* Identify the stock under consideration */
							stock_id = getCurrentStockID(bm, sp, ij, relk);

							/* For each cohort */
							for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
								/* Vertebrate numbers */
								sn = FunctGroupArray[sp].structNTracers[n];
								rn = FunctGroupArray[sp].resNTracers[n];
								den = FunctGroupArray[sp].NumsTracers[n];

								totden[sp][n] += bm->boxes[ij].tr[k][den];

								/**
								 if(bm->which_check == sp){
								 fprintf(llogfp,"Time: %e, %s-%d box%d-%d totden: %e, den: %e\n",
								 bm->dayt, bm->spNAME[sp], n, ij, k, totden[sp][n], bm->boxes[ij].tr[k][den]);
								 }
								 **/

								/* Update home range information for those species using home ranges
								 Find proportion of population in home range x
								 As this is a 2D distribution then only do once for each box
								 (DO NOT do it for every layer)
								 */
								if ((sp_ddepend_move == homerange_move) && (k == 0)) {
									for (rij = 0; rij < bm->boxes[ij].HomeRangeInfo[sp].n; rij++) {
										rangeid = bm->boxes[ij].HomeRangeInfo[sp].ids[rij];
										bm->HomeRangeTotal[sp][n][rangeid] += bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij];

										//fprintf(llogfp,"Time: %e, box%d-%d %s-%d HR-%d (id: %d) num: %e, tot: %e\n",
										//	bm->dayt, ij, k, bm->spNAME[sp], n, rij, rangeid, bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij], bm->HomeRangeTotal[sp][n][rangeid]);
									}
								}

								/* Split across stocks */
								init_stock_struct_prop[sp][n][stock_id] += bm->boxes[ij].tr[k][den];

								/* Determine size of vertebrates - divide by totden below to get final values (averages) */
								if (bm->boxes[ij].tr[k][den] > 0.0) {
									VERTinfo[sp][n][SN_id] += bm->boxes[ij].tr[k][sn] * bm->boxes[ij].tr[k][den];
									VERTinfo[sp][n][RN_id] += bm->boxes[ij].tr[k][rn] * bm->boxes[ij].tr[k][den];
								}

								/** Prey and refuges available **/
								/* Vertebrate prey */
								for (nid = 0; nid < bm->K_num_tot_sp; nid++) {
									if (FunctGroupArray[nid].isVertebrate == TRUE) {
										if (!counted[sp][n] && FunctGroupArray[nid].pSPEat[0][sp][wc_id]) {

											spjmin = FunctGroupArray[nid].spMinMax[0];
											spjmax = FunctGroupArray[nid].spMinMax[1];
											spamin = FunctGroupArray[nid].spMinMax[2];
											spamax = FunctGroupArray[nid].spMinMax[3];

											/* The juv groups */
											if ((bm->boxes[ij].tr[k][sn] >= FunctGroupArray[nid].speciesParams[KLP_id] * bm->boxes[ij].tr[k][spjmin])
													&& (bm->boxes[ij].tr[k][sn] <= FunctGroupArray[nid].speciesParams[KUP_id]
															* bm->boxes[ij].tr[k][spjmax])) {

												bm->atEcologyModule->preyamt[sp][ij][juv_id] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn])
														* bm->boxes[ij].tr[k][den];
												counted[sp][n] = 1;
											}
											/* The adults */
											if ((bm->boxes[ij].tr[k][sn] >= FunctGroupArray[nid].speciesParams[KLP_id] * bm->boxes[ij].tr[k][spamin])
													&& (bm->boxes[ij].tr[k][sn] <= FunctGroupArray[nid].speciesParams[KUP_id]
															* bm->boxes[ij].tr[k][spamax])) {
												bm->atEcologyModule->preyamt[sp][ij][adult_id] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn])
														* bm->boxes[ij].tr[k][den];

												counted[sp][n] = 1;
											}
										}
									}
								}
							}

							break;
						case AGE_STRUCTURED_BIOMASS:
							if (FunctGroupArray[sp].isPrey == TRUE) {
								for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
									bm->atEcologyModule->preyamt[sp][ij][0] += bm->boxes[ij].tr[k][FunctGroupArray[sp].totNTracers[cohort]];
								}
							}
							break;
						case BIOMASS:
							if (FunctGroupArray[sp].isPrey == TRUE) {
								bm->atEcologyModule->preyamt[sp][ij][0] += bm->boxes[ij].tr[k][FunctGroupArray[sp].totNTracers[0]];
							}
							break;
						}
					}
				}
			}

			for (k = 0; k < bm->boxes[ij].sm.nz; k++) {
				for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
					if (FunctGroupArray[sp].habitat_type == SED || FunctGroupArray[sp].invert_type == CARRION) {
						switch (FunctGroupArray[sp].groupType) {
						case AGE_STRUCTURED:
							/* Do nothing */
							break;
						case AGE_STRUCTURED_BIOMASS:
							/* Do nothing */
							break;
						case BIOMASS:
							if (FunctGroupArray[sp].isPrey == TRUE) {
								bm->atEcologyModule->preyamt[sp][ij][0] += bm->boxes[ij].sm.tr[k][FunctGroupArray[sp].totNTracers[0]];
							}
							break;

						}
					}
				}
			}

			/* Epibenthos and benthic biogenic habitat coverage - use epi call here
			 for epibenthos values instead of tracer value array as easier to
			 access and no difference in value as yet (no invertebrate movement yet)
			 */

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].habitat_type == EPIFAUNA) {
					switch (FunctGroupArray[sp].groupType) {
					case AGE_STRUCTURED:
						/* Do nothing */
						break;
					case AGE_STRUCTURED_BIOMASS:
						/* Do nothing */
						break;
					case BIOMASS:
						if (FunctGroupArray[sp].isPrey == TRUE) {
							bm->atEcologyModule->preyamt[sp][ij][0] += bm->boxes[ij].epi[FunctGroupArray[sp].totNTracers[0]];
						}
						break;

					}
				}
			}

			//TODO: Get rid of this - use the cover value in the functgroup array.
			for (n = 0; n < SGcover_id + 1; n++) {
				pid = COVERid[n];
				bm->coveramt[n][ij] += bm->boxes[ij].epi[pid];
			}

			/** Assess the environment (to account for habitat depdendency due to
			 refuges not just diet requirements **/
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);

					/* Skip over groups not in the model */
					if (!flagsp)
						continue;

					Vertebrate_Assess_Enviro(bm, sp, ij, bm->coveramt, cdepth, llogfp);
				}
			}
		}
	}

	if (do_debug && (bm->move_check < no_move_check) && (bm->move_check < bm->K_num_vert_sp)) {
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {
				if (sp == bm->move_check) {
					//if(bm->which_check == sp){
					fprintf(llogfp, "guild: %s, time: %e, ", bm->spNAME[sp], bm->dayt);
					for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
						fprintf(llogfp, "stotden[%s][%d]: %e, ", bm->spNAME[sp], n, totden[sp][n]);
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
					|| (bm->which_check > bm->K_num_vert_sp)))) {
				do_debug2 = 1;
			} else
				do_debug2 = 0;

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
					for (ij = 0; ij < 3; ij++) {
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
					orig_val = bm->HomeRangeTotal[sp][n][rij];
					bm->HomeRangeTotal[sp][n][rij] /= (totden[sp][n] + small_num);

					//if(sp == REP_id)
					//	fprintf(llogfp,"Time: %e, %s-%d rij: %d, tot: %e (totden: %e, orig_val: %e)\n", bm->dayt, bm->spNAME[sp], n, rij, bm->HomeRangeTotal[sp][n][rij], totden[sp][n], orig_val);
				}
			}

			/* Recalculate time series catch distributions if necessary */
			if (recalc_needed) {
				Recalc_TsDistrib(bm, totden, sp, decdis, llogfp);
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

					/* Migrating species returing to the model */
					if ((spmigrate && (MigrateIO[sp][pid][ij][Period_id] > 0)) && (bm->TofY >= MigrateBack[ij][pid][sp]) && (bm->TofY
							<= (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {

						/**
						 if(do_debug2){
						 fprintf(llogfp,"Time: %e, %s-%d mig-%d, TofY: %d, MigBack: %d, MigPeriod: %e, FinalMigBack: %e\n",
						 bm->dayt, bm->spNAME[sp], pid, ij, bm->TofY, MigrateBack[ij][pid][sp], MigrateIO[sp][pid][ij][Period_id], MigrateBack[ij][pid][sp]+MigrateIO[sp][pid][ij][Period_id]);
						 }
						 **/

						/* Update numbers for returning migrants and then update overall size,
						 based on contributions from returning migrants */

						if (MigrateBack[ij][pid][sp] > MigrateAway[ij][pid][sp])
							migtime = MigrateBack[ij][pid][sp] - MigrateAway[ij][pid][sp];
						else
							migtime = 364 - MigrateAway[ij][pid][sp] + MigrateBack[ij][pid][sp];

						/**
						 if(do_debug2){
						 fprintf(llogfp, "sp %s, spmigrate: %d, MigrateBack: %d, period: %e\n",
						 bm->spNAME[sp], spmigrate, MigrateBack[ij][pid][sp], MigrateIO[sp][pid][ij][Period_id]);
						 }
						 **/

						/* Migrants coming in. For all years after the first year the values
						 are based on populations that migrated out of the model domain previously.
						 For migrations back in the first year values from KMIG are used
						 (fed into Migration matrix in biolsetup) */
						oldden = totden[sp][n];
						mignum = Migration[sp][ij][n][DEN_id] / (1.0 + k_migslow * (MigrateIO[sp][pid][ij][Period_id] * migtemp - 1));
						Migration[sp][ij][n][DEN_id] -= mignum;

						/* Actual numbers returning - corrected for losses while away */
						mignum_actual = MigrateIO[sp][pid][ij][FSM_id] * mignum;
						totden[sp][n] += mignum_actual;

						/**
						 if(do_debug2){
						 fprintf(llogfp, "Time: %e, sp %s (cohort %d), migration: %e, FSM: %e, mignum: %e\n",
						 bm->dayt, bm->spNAME[sp], n, Migration[spmig][ij][n][DEN_id], MigrateIO[sp][pid][ij][FSM_id], mignum);
						 }
						 **/

						/* Split across stocks */
						stock_id = (int) (MigrateIO[sp][pid][ij][returnstock_id]) - 1;
						if (stock_id < 0) {
							/* Homogeneously spread across stocks */
							maxstock = FunctGroupArray[sp].speciesParams[numstock_id];
							for (k = 0; k < maxstock; k++)
								init_stock_struct_prop[sp][n][k] += (mignum_actual / maxstock);
						} else
							/* Directed to a specific stock */
							init_stock_struct_prop[sp][n][stock_id] += mignum_actual;

						/**
						 if(do_debug2){
						 fprintf(llogfp, "Time: %e, sp %s (cohort %d), num returning: %e\n",
						 bm->dayt, bm->spNAME[sp], n, mignum_actual);
						 }
						 **/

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
						VERTinfo[sp][n][SN_id] = (VERTinfo[sp][n][SN_id] * oldden + Migration[sp][ij][n][SN_id] * FSMG_grow * mignum)
								/ (totden[sp][n] + small_num);

						FSMG_grow = 1.0 + MigrateIO[sp][pid][ij][FSMG_id] * (migtime / 364.0);
						VERTinfo[sp][n][RN_id] = (VERTinfo[sp][n][RN_id] * oldden + Migration[sp][ij][n][RN_id] * FSMG_grow * mignum)
								/ (totden[sp][n] + small_num);

						/**
						 if(do_debug2){
						 fprintf(llogfp,"Time: %e, %s-%d newSN: %e (oldden: %e, MigSN: %e, FSMG: %e, mignum: %e, totden: %e)\n",
						 bm->dayt, bm->spNAME[sp], n, VERTinfo[sp][n][SN_id], oldden, Migration[spmig][ij][n][SN_id], FSMG_grow, mignum, totden[sp][n]);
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

						if ((bm->TofY + 1) > (MigrateBack[ij][pid][sp] + MigrateIO[sp][pid][ij][Period_id])) {
							if (bm->flagavgmig) {
								Migration[sp][ij][n][SN_id] = 0.0;
								Migration[sp][ij][n][RN_id] = 0.0;
							}
							Migration[sp][ij][n][DEN_id] = 0.0;
						}

						mig_done++;
					}
				}
			}
		}
	}

	/* Normalise proportion of total abundance in each stock */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			sp_amt[sp] = 0;

			flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);

			/* Skip over groups not in the model */
			if (!flagsp)
				continue;

			for (ij = 0; ij < maxij; ij++) {
				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					bm->stock_struct_prop[sp][n][ij] = init_stock_struct_prop[sp][n][ij] / (totden[sp][n] + small_num);
					sp_amt[sp] += totden[sp][n];

					/*
					 if(do_debug && (sp == bm->which_check)){
					 fprintf(llogfp,"%s-%d, stock: %d (of %e), prop_stock: %e\n",
					 bm->spNAME[sp], n, ij, FunctGroupArray[sp].speciesParams[numstock_id], bm->stock_struct_prop[sp][n][ij]);
					 }
					 */
				}
			}
		}
	}

	/* Movement of vertebrates */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {

			spmigrate = 0;
			bearlive = 0;
			flagmother = 0;
			localised_recruit = 0;

			flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);

			if (bm->debug && ((bm->debug == debug_migrate) && (((sp == bm->which_check) && (bm->dayt > bm->checkstart)) || (bm->which_check
					> bm->K_num_vert_sp)))) {
				do_debug2 = 1;
			} else
				do_debug2 = 0;

			/* Skip over groups not in the model */
			if (!flagsp)
				continue;

			/* If non present (less than one individual present in entire system) then skip ahead */
			if (sp_amt[sp] < 1.0) {
				if (do_debug && (sp == bm->move_check))
					fprintf(llogfp, "No %s present so skipping ahead (%e)\n", bm->spNAME[sp], sp_amt[sp]);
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

			localised_recruit = (int) (FunctGroupArray[sp].speciesParams[flaglocalrecruit_id]);
			bearlive = (int) (FunctGroupArray[sp].speciesParams[flagbearlive_id]);
			flagmother = (int) (FunctGroupArray[sp].speciesParams[flagmother_id]);

			sp_feed_while_spawn = (int) (FunctGroupArray[sp].speciesParams[feed_while_spawn_id]);
			sp_spawn_now = (int) (FunctGroupArray[sp].speciesParams[spawn_now_id]);

			flagdem = (int) (FunctGroupArray[sp].speciesParams[flagdem_id]);
			flagchannel = (int) (FunctGroupArray[sp].speciesParams[flagchannel_id]);

			spupdatemig = 0;

			spmigrate = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);

			/* For forage and density dependent movement determine ideal forage locations */
			if (sp_ddepend_move > perscribed_move) {

				/* Get general parameter values for density- and food-dependent movement,
				 cohort specific ones are dealt with below. Note that this use of growth rate
				 and clearance parameters is based only on the default Holling type feeding
				 relation and on surface temperatures. This would need to change if other
				 feeding types are used regularly and if depth related
				 changes in feeding efficiency guiding feeding depths */

				E1_sp = FunctGroupArray[sp].speciesParams[E1_id];
				E2_sp = FunctGroupArray[sp].speciesParams[E2_id];
				E3_sp = FunctGroupArray[sp].speciesParams[E3_id];
				KDEP_sp = FunctGroupArray[sp].speciesParams[KDEP_id];

				for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
					den = FunctGroupArray[sp].NumsTracers[n];

					/* Initialise totroc */
					totroc[n] = 0.0;

					/* Get details of feeding preferences */
					if (n < FunctGroupArray[sp].speciesParams[age_mat_id])
						chrtstage = 0;
					else
						chrtstage = 1;

					for (ij = 0; ij < bm->nbox; ij++) {
						/* Initialise density record */
						boxden[ij][n] = 0.0;

						/* Initialise food arrays */
						VERTfoodAnim[ij][n] = 0;
						VERTfoodPlant[ij][n] = 0;
						VERTfoodDead[ij][n] = 0;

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

								if (sp_ddepend_move > sedentary_move) {

									/* Calculate potential growth as an index of habitat suitability */
									clear = CalculateClearanceRates(bm, llogfp, sp, n, ij);

									roc[ij][n] = E1_sp * clear;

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
										quit(
												"No such forage ideal distrib model defined - how did it get here in the vertebrate migration routine?\n");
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
								} else if (sp_ddepend_move == sedentary_move) {
									/* Sedentary apart from vertical movement determine current distribution */
									if (!bm->t) { /* At startup read it in from fixed spatial distributions */
										if (n < age_mat)
											boxden[ij][n] = bm->distrib[ij][0][0][sp];
										else
											boxden[ij][n] = bm->distrib[ij][0][1][sp];
									} else {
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

					/* Calculate vertical depth contribution */
					totaldeep = bm->boxes[ij].nz;
					if (!bm->flagtempdepend) {
						if (totaldeep < maxdeep) {
							/* If considering a vertebrate group in an area that is too
							 shallow to have all the water column layers present rescale */
							diffdeep = maxdeep - totaldeep;
							sumnzj1 = 0.0;
							sumnza1 = 0.0;
							sumnzj2 = 0.0;
							sumnza2 = 0.0;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								layerk = k + diffdeep;

								sumnzj1 += distrib_VERTICAL[day_part][layerk][juv_id][sp];
								sumnza1 += distrib_VERTICAL[day_part][layerk][adult_id][sp];
								sumnzj2 += distrib_VERTICAL[day_part][k][juv_id][sp];
								sumnza2 += distrib_VERTICAL[day_part][k][adult_id][sp];
							}
							if (sumnzj1 < sumnzj2) {
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									tempdistrib[k][juv_id] = distrib_VERTICAL[day_part][k][juv_id][sp] / sumnzj2;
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
									tempdistrib[k][0] = distrib_VERTICAL[day_part][layerk][juv_id][sp] / sumnzj1;
								}
							}
							if (sumnza1 < sumnza2) {
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									tempdistrib[k][adult_id] = distrib_VERTICAL[day_part][k][adult_id][sp] / sumnza2;
								}
							} else if (!sumnza1) {
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									tempdistrib[k][adult_id] = 0;
								}

								if (!flagdem) {
									/* If pelagic */
									k = bm->boxes[ij].nz - 1;
									tempdistrib[k][adult_id] = 1;
								} else {
									/* If demersal */
									k = 0;
									tempdistrib[k][adult_id] = 1;
								}
							} else {
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									layerk = k + diffdeep;
									tempdistrib[k][adult_id] = distrib_VERTICAL[day_part][layerk][adult_id][sp] / sumnza1;
								}
							}

						} else {
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								tempdistrib[k][juv_id] = distrib_VERTICAL[day_part][k][juv_id][sp];
								tempdistrib[k][adult_id] = distrib_VERTICAL[day_part][k][adult_id][sp];
							}
						}
					} else {
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							current_temp = bm->boxes[ij].tr[k][Temp_i];
							if ((current_temp >= min_temp_sp) && (current_temp <= max_temp_sp)) {
								tempdistrib[k][juv_id] = 1.0 / bm->boxes[ij].nz;
								tempdistrib[k][adult_id] = 1.0 / bm->boxes[ij].nz;
							}
						}
					}

					/* Get final distributions per box and stock */
					diff = bm->wcnz - bm->boxes[ij].nz;
					for (k = 0; k < bm->boxes[ij].nz; k++) {
						relk = k + diff;
						stock_id = getCurrentStockID(bm, sp, ij, relk);

						for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
							if (n < age_mat)
								stage = 0;
							else
								stage = 1;

							/* Update stored vertdistrib value - so can condition catch timeseries if need be */
							bm->boxes[ij].vert_vdistrib[sp][stage][k] = tempdistrib[k][stage];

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
											spawnmove = bm->HowFar * (bm->distrib[ij][0][0][sp] - bm->distrib[ij][qrt][0][sp])
													+ bm->distrib[ij][qrt][0][sp];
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
											spawnmove = bm->HowFar * (bm->distrib[ij][0][1][sp] - bm->distrib[ij][qrt][1][sp])
													+ bm->distrib[ij][qrt][1][sp];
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
								if ((flagmother > 0) && (n < age_mat))
									newden[sp][n][k][ij] = spawnmove * vertdistrib * roc[ij][age_mat] / (totroc[age_mat] + small_num);
								else
									newden[sp][n][k][ij] = spawnmove * vertdistrib * roc[ij][n] / (totroc[n] + small_num);
								newden[sp][n][k][ij] = max(1.0, (spSpeed * dt / bm->width)) * (newden[sp][n][k][ij] - currentden[sp][n][k][ij])
										+ currentden[sp][n][k][ij];
								break;
							case sticky_ddepend:
								/* FIX -- may want to have depth based on roc too not just always at optimal,
								 otherwise with conditions change may not see distribution changes */
								if (n < age_mat) {
									vertdistrib = tempdistrib[k][juv_id];
									/* Find other migration pressure */
									if (qrt < 3)
										spawnmove = bm->HowFar * (bm->distrib[ij][qrt + 1][0][sp] - bm->distrib[ij][qrt][0][sp])
												+ bm->distrib[ij][qrt][0][sp];
									else
										spawnmove = bm->HowFar * (bm->distrib[ij][0][0][sp] - bm->distrib[ij][qrt][0][sp])
												+ bm->distrib[ij][qrt][0][sp];
								} else {
									vertdistrib = tempdistrib[k][adult_id];
									if (qrt < 3)
										spawnmove = bm->HowFar * (bm->distrib[ij][qrt + 1][1][sp] - bm->distrib[ij][qrt][1][sp])
												+ bm->distrib[ij][qrt][1][sp];
									else
										spawnmove = bm->HowFar * (bm->distrib[ij][0][1][sp] - bm->distrib[ij][qrt][1][sp])
												+ bm->distrib[ij][qrt][1][sp];
								}

								/* For animals (e.g. dolphins) where stay with mother
								 until mature have the juveniles stay with mother via
								 basing their allocation on that of the older age group(s).
								 Also use averaged sized individual for comparison purposes */
								if ((flagmother > 0) && (n < age_mat)) {
									if ((roc[ij][age_mat] / roc_wgt) > (k_roc_food * VERTinfo[sp][n][SN_id]))
										newden[sp][n][k][ij] = spawnmove * vertdistrib * boxden[ij][n];
									else {
										newden[sp][n][k][ij] = spawnmove * vertdistrib * leftden[sp][n] * roc[ij][age_mat] / (totroc[age_mat]
												+ small_num);
										newden[sp][n][k][ij] = max(1.0, (spSpeed * dt / bm->width)) * (newden[sp][n][k][ij]
												- currentden[sp][n][k][ij]) + currentden[sp][n][k][ij];
									}
								} else {
									if ((roc[ij][n] / roc_wgt) > (k_roc_food * VERTinfo[sp][n][SN_id]))
										newden[sp][n][k][ij] = spawnmove * vertdistrib * boxden[ij][n];
									else {
										newden[sp][n][k][ij] = spawnmove * vertdistrib * leftden[sp][n] * roc[ij][n] / (totroc[n] + small_num);
										newden[sp][n][k][ij] = max(1.0, (spSpeed * dt / bm->width)) * (newden[sp][n][k][ij]
												- currentden[sp][n][k][ij]) + currentden[sp][n][k][ij];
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
									newden[sp][n][k][ij] = vertdistrib * (bm->HowFar * (bm->distrib[ij][qrt + 1][stage][sp]
											- bm->distrib[ij][qrt][stage][sp]) + bm->distrib[ij][qrt][stage][sp]);
								else
									newden[sp][n][k][ij] = vertdistrib * (bm->HowFar * (bm->distrib[ij][0][stage][sp]
											- bm->distrib[ij][qrt][stage][sp]) + bm->distrib[ij][qrt][stage][sp]);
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
									newden[sp][n][k][ij] += vertdistrib * bm->HomeRangeTotal[sp][n][rangeid]
											* bm->boxes[ij].HomeRangeInfo[sp].rangewgt[rij];
								}

								break;
							default:
								quit("No such ddepend flag value (%d) for %s\n", sp_ddepend_move, bm->spNAME[sp]);
							}

							if (!bm->tidal) {
								/* Do summation now as no further correction needed */

								/* Total up the new proportions just to make sure */
								totboxden[n] += newden[sp][n][k][ij];
								/* Get new allocation per stock */
								init_stock_struct_prop[sp][n][stock_id] += newden[sp][n][k][ij];

								/**
								 if(do_debug && (sp == bm->which_check) && ((ij == bm->checkbox) || (bm->checkbox > bm->nbox))){
								 fprintf(llogfp,"day: %e, box: %d, layer: %d, sp_ddepend_move: %d, newden-%d: %e, boxden-%d: %e, totboxden-%d: %e, vertdistrib: %e, HowFar: %e, bm->distribVERT[%d][%d]: %e, bm->distribVERT[%d][%d]: %e\n",
								 bm->dayt, ij, k, sp_ddepend_move, n, newden[sp][n][k][ij], n, boxden[ij][n], n, totboxden[n], vertdistrib, bm->HowFar, qrt+1, stage, bm->distribVERT[ij][qrt+1][stage][sp], qrt, stage, bm->distribVERT[ij][qrt][stage][sp]);
								 }
								 **/
							}
						}
					}
				}
			}

			/* If tidal move channel lovers into deeper water on ebb tide.
			 Base distribution should put them on flats in flood tife
			 */
			if (bm->tidal) {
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
					/* Do final summation */
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Get stock id */
								relk = k + diff;
								stock_id = getCurrentStockID(bm, sp, ij, relk);

								/* Total up the new proportions just to make sure */
								totboxden[n] += newden[sp][n][k][ij];
								/* Get new allocation per stock */
								init_stock_struct_prop[sp][n][stock_id] += newden[sp][n][k][ij];
							}
						}
					}
				}
			}

			for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
				/* Normalise new stock prop */
				for (k = 0; k < bm->K_num_stocks_per_sp; k++) {
					init_stock_struct_prop[sp][n][k] /= (totboxden[n] + small_num);
				}

				/* Normalise if sum doesn't match what it needs to - check per stock first */
				sumdiff = fabs(init_stock_struct_prop[sp][n][stock_id] - bm->stock_struct_prop[sp][n][stock_id]);
				if (sumdiff > buffer_rounding) {
					totboxden[n] = 0;
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								relk = k + diff;
								stock_id = getCurrentStockID(bm, sp, ij, relk);

								newden[sp][n][k][ij] = newden[sp][n][k][ij] * bm->stock_struct_prop[sp][n][stock_id]
										/ (init_stock_struct_prop[sp][n][stock_id] + small_num);

								totboxden[n] += newden[sp][n][k][ij];
							}
						}
					}
				}
				sumdiff = fabs(totboxden[n] - 1.0);
				if (sumdiff > buffer_rounding) {
					/* Then entire population */
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								newden[sp][n][k][ij] = newden[sp][n][k][ij] / (totboxden[n] + small_num);

							}
						}
					}
				}
			}

			/* For those species bearing live young update the recruit location
			 matrix to match adult distribution (for use in Vertebrate_Reproduction())*/
			totad = 1.0;
			if ((bearlive || bm->flagtempdepend || (localised_recruit == at_parent_location)) && (bm->TofY == StartDay[sp])
					&& (bm->t / 86400.0 > 0.0)) {
				totad = 0.0;
				for (ij = 0; ij < bm->nbox; ij++) {
					bm->recruit_hdistrib[ij][sp] = 0.0;
					if (bm->boxes[ij].type != BOUNDARY) {
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							current_temp = bm->boxes[ij].tr[k][Temp_i];
							if (bm->flagtempdepend && ((current_temp >= min_spawntemp_sp) && (current_temp <= max_spawntemp_sp)))
								temp_effect = 1.0;
							else if (!bm->flagtempdepend)
								temp_effect = 1.0;
							else
								temp_effect = 0.0;
							for (n = age_mat; n < FunctGroupArray[sp].numCohorts; n++) {
								/* Sum over current distribution of adult age groups */
								bm->recruit_hdistrib[ij][sp] += newden[sp][n][k][ij] * temp_effect;
								totad += newden[sp][n][k][ij] * temp_effect;
							}
						}
					}
				}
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

					bm->boxes[0].tr[k][sn] = 0;
					bm->boxes[0].tr[k][rn] = 0;
					bm->boxes[0].tr[k][den] = 0;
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
					if ((bearlive || bm->flagtempdepend || (localised_recruit == at_parent_location)) && (!bm->flagtempdepend && (totad != 1.0))
							&& (bm->TofY == StartDay[sp]) && (bm->t / 86400.0 > 0.0)) {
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
						stock_id = getCurrentStockID(bm, sp, ij, relk);

						for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {

							sn = FunctGroupArray[sp].structNTracers[n];
							rn = FunctGroupArray[sp].resNTracers[n];
							den = FunctGroupArray[sp].NumsTracers[n];

							if (sn != FunctGroupArray[sp].structNTracers[n])
								quit("sn not the same sp = %d\n", sp);

							if (rn != FunctGroupArray[sp].resNTracers[n])
								quit("sn not the same sp = %d\n", sp);

							if (den != FunctGroupArray[sp].NumsTracers[n])
								quit("denn not the same sp = %d\n", sp);

							if (spmigrate > 0) {
								if (n < age_mat)
									pid = 0;
								else
									pid = 1;

								for (i = 0; i < spmigrate; i++) {
									/**
									 if(do_debug2){
									 fprintf(llogfp,"Time: %e, %s-%d spmig: %d, (i: %d), MigAway%d: %d, MigAwayFin%d: %e, MigBack%d: %d\n",
									 bm->dayt, bm->spNAME[sp], pid, spmigrate, i, i, MigrateAway[i][pid][spmig], i, MigrateAway[i][pid][spmig]+MigrateIO[sp][pid][i][Period_id], i, MigrateBack[i][pid][spmig]);
									 }
									 **/
									if (MigrateIO[sp][pid][i][Period_id] > 0) {
										/**
										 if(do_debug2){
										 fprintf(llogfp,"Time: %e, TofY: %d, MigAway: %d, MigAwayFin: %e (Period: %e)\n",
										 bm->dayt, bm->TofY, MigrateAway[i][pid][spmig], MigrateAway[i][pid][spmig]+MigrateIO[sp][pid][i][Period_id], MigrateIO[sp][pid][i][Period_id]);
										 }
										 **/
										if ((bm->TofY >= MigrateAway[i][pid][sp]) && (bm->TofY <= (MigrateAway[i][pid][sp]
												+ MigrateIO[sp][pid][i][Period_id])) && (bm->t / 86400.0 > 0.0)) {
											/* Calculate proportion of the tot numbers that will
											 migrate out of the system this timestep */
											mignum = MigIOBox[ij][i][pid][sp] * newden[sp][n][k][ij] / (1.0 + k_migslow
													* (MigrateIO[sp][pid][i][Period_id] * migtemp - 1.0));
											;
											newden[sp][n][k][ij] -= mignum;

											/**
											 if(do_debug2){
											 fprintf(llogfp,"%s MigIOBox-%d-%d-%d: %e, updated newden: %e, scale: %e (mignum: %e)\n",
											 bm->spNAME[spmig], ij, i, pid, MigIOBox[ij][i][pid][spmig], newden[sp][n][k][ij], 1 / ( 1 + k_migslow * (MigrateIO[sp][pid][i][Period_id] * migtemp - 1)), mignum);
											 }
											 **/

											/* Update the Migration array to take account of the new
											 immigrants */
											totmig = Migration[sp][i][n][DEN_id] + mignum * totden[sp][n];

											Migration[sp][i][n][SN_id] = (Migration[sp][i][n][SN_id] * Migration[sp][i][n][DEN_id]
													+ bm->boxes[ij].tr[k][sn] * (mignum * totden[sp][n])) / (totmig + small_num);
											Migration[sp][i][n][RN_id] = (Migration[sp][i][n][RN_id] * Migration[sp][i][n][DEN_id]
													+ bm->boxes[ij].tr[k][rn] * (mignum * totden[sp][n])) / (totmig + small_num);
											Migration[sp][i][n][DEN_id] += mignum * totden[sp][n];

											finalmig += totmig;
											avgsn = (avgsn * (finalmig - totmig) + Migration[sp][i][n][SN_id] * totmig) / (finalmig + small_num);
											avgrn = (avgrn * (finalmig - totmig) + Migration[sp][i][n][RN_id] * totmig) / (finalmig + small_num);

											/**
											 if(do_debug2){
											 fprintf(llogfp, "Time: %e, sp %s (cohort %d), num leaving: %e (%e of %e) - migration: %e (avgsn: %e, avgrn: %e, finalmig: %e)\n",
											 bm->dayt, bm->spNAME[sp], n,
											 mignum * totden[sp][n], mignum, totden[sp][n],
											 Migration[spmig][i][n][DEN_id], Migration[spmig][i][n][SN_id],
											 Migration[spmig][i][n][RN_id], finalmig);
											 }
											 */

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

								bm->boxes[ij].tr[k][sn] = (bm->boxes[ij].tr[k][sn] * currentden[sp][n][k][ij] + VERTinfo[sp][n][SN_id]
										* totden[sp][n] * newden[sp][n][k][ij]) / totdenom;
								bm->boxes[ij].tr[k][rn] = (bm->boxes[ij].tr[k][rn] * currentden[sp][n][k][ij] + VERTinfo[sp][n][RN_id]
										* totden[sp][n] * newden[sp][n][k][ij]) / totdenom;

							} else {
								/* If homogenising growth/size to reflect random movement of individuals
								 within the global distribution of the group/species over the entire
								 domain of the stock, set SN and RN to that mean value now */
								bm->boxes[ij].tr[k][sn] = VERTinfo[sp][n][SN_id];
								bm->boxes[ij].tr[k][rn] = VERTinfo[sp][n][RN_id];

							}

							/**
							 if(do_debug2){
							 fprintf(llogfp,"day: %e, %s-%d box: %d, layer: %d, SN-%d: %e, RN-%d: %e (vs SNinit %e, RNinit %e)\n",
							 bm->dayt, bm->spNAME[sp], n, ij, k, n, bm->boxes[ij].tr[k][sn], n, bm->boxes[ij].tr[k][rn], VERTinfo[sp][n][SN_id], VERTinfo[sp][n][RN_id]);
							 }
							 **/

							/* Allocate vertebrates based on preferred habitat, feed conditions
							 or known migration paths - that is update numbers in current cell */

							bm->boxes[ij].tr[k][den] = totden[sp][n] * newden[sp][n][k][ij];

							/* Update home range information for those species using home ranges */
							if(sp_ddepend_move == homerange_move){
								for(rij=0; rij<bm->boxes[ij].HomeRangeInfo[sp].n; rij++){
									rangeid = bm->boxes[ij].HomeRangeInfo[sp].ids[rij];

									/* If this is the first step in the iteration over layers and cohorts
									   then initialise the counter
									 */
									if((n == 0) && (k == 0)){
										bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij] = 0.0;
									}

									prop_range = 0;
									for(prij=0; prij<bm->boxes[ij].HomeRangeInfo[sp].n; prij++){
										rrid = bm->boxes[ij].HomeRangeInfo[sp].ids[prij];
										prop_range += bm->HomeRangeTotal[sp][n][rrid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[prij];

										//fprintf(llogfp,"Time: %e, box: %d layer %d, %s-%d prij: %d rrid: %d (vs rij: %d, id: %d), prop_range: %e, contrib: %e - bm->HomeRangeTotal: %e, rangewgt : %e\n",
										//		bm->dayt, ij, k, bm->spNAME[sp], n, prij, rrid, rij, rangeid, prop_range, bm->HomeRangeTotal[sp][n][rrid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[prij], bm->HomeRangeTotal[sp][n][rrid], bm->boxes[ij].HomeRangeInfo[sp].rangewgt[prij]);

									}

									bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij] += bm->boxes[ij].tr[k][den] * bm->HomeRangeTotal[sp][n][rangeid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[rij] / (prop_range + small_num);

									//fprintf(llogfp,"Time: %e, box: %d layer %d, %s-%d rij: %d (id: %d), num: %e (den: %e, prop: %e, prop_range: %e)\n",
									//	bm->dayt, ij, k, bm->spNAME[sp], n, rij, rangeid, bm->boxes[ij].HomeRangeInfo[sp].rangenum[n][rij], bm->boxes[ij].tr[k][den], bm->HomeRangeTotal[sp][n][rangeid] * bm->boxes[ij].HomeRangeInfo[sp].rangewgt[rij] / (prop_range + small_num), prop_range);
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
						for (i = 0; i < spmigrate; i++) {
							Migration[sp][i][n][SN_id] = KMIGa_i[sp][n][SN_id];
							Migration[sp][i][n][RN_id] = KMIGa_i[sp][n][RN_id];
						}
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
						 bm->spNAME[sp], b, KMIGa_i[sp][b][SN_id], KMIGa_i[sp][b][RN_id]);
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

					/**/
					if (do_debug2) {
						fprintf(llogfp, "Time: %e setting %s-%d-mig sn = %e, rn = %e, finalmig = %e (totmigDEN: %e, totden: %e)\n", bm->dayt,
								bm->spNAME[sp], n, avgsn, avgrn, finalmig, bm->boxes[0].tr[0][den], totden[sp][n]);
					}

					/**/
				}
			}

			if (do_debug && (bm->move_check < no_move_check) && (bm->move_check < bm->K_num_vert_sp)) {
				if (sp == bm->move_check) {
					fprintf(llogfp, "guild: %s, time: %e, ", bm->spNAME[sp], bm->dayt);
					for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
						fprintf(llogfp, "totden[%s][%d]: %e, ", bm->spNAME[sp], n, totden[sp][n]);
					}
					fprintf(llogfp, "\n");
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
			 bm->spNAME[sp], n, ij, FunctGroupArray[sp].speciesParams[numstock_id], (init_stock_struct_prop[sp][n][ij] / (totden[sp][n] + small_num)));
			 }
			 }
			 }
			 */
		}
	}

	if (do_debug && (bm->which_check < bm->K_num_vert_sp) && (bm->checkbox < bm->nbox)) {
		for (ij = 0; ij < bm->boxes[bm->checkbox].nz; ij++) {
			for (n = 0; n < bm->K_num_cohorts; n++) {
				den = FunctGroupArray[bm->which_check].NumsTracers[n];

				fprintf(llogfp, "box %d, %s-%d (%s) in layer %d %e\n", bm->checkbox, bm->spNAME[bm->which_check], n, bm->tinfo[den].name, ij,
						bm->boxes[bm->checkbox].tr[ij][den]);
			}
		}
	}
	i_free2d(counted);

	if (bm->debug && (mig_done && ((bm->debug == debug_migrate) || (bm->debug == debug_general)) && (bm->dayt > bm->checkstart)))
		Check_Gape(bm, llogfp);

	return;
}

/**************************************************************************//**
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
 *****************************************************************************/

void Invert_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp)
{
	int fgIndex;
	int ij = 0, k = 0, n = 0, day_part = 0, pid = 0, layerk = 0, diffdeep = 0, totaldeep = 0,
		sp = 0, flagsp = 0, migij = 0, sp_ddepend_move = 0, sp_geo_move = 0, spmigrate = 0,
		cohort = 0, do_debug = 0, spcat = 0;
	FPTYPE amt = 0, spSpeed = 0, sumnz1 = 0, sumnz2 = 0, current_temp = 0, min_temp_sp = 0, max_temp_sp = 0,
		min_spawntemp_sp = 0, max_spawntemp_sp = 0, migperiod = 0, FSM_sp = 0, FSMG_sp = 0, migtime = 0,
		oldden = 0, migbiom = 0, migbiom_basic = 0, FSMG_grow = 0, origamt = 0, totamt = 0;
	FPTYPE migtemp = 86400.0 / dt;
	int maxdeep = bm->wcnz;
	int qrt = bm->QofY;

	if(bm->debug && ((bm->debug == debug_migrate) || ((bm->debug > debug_eat) || ((bm->debug > debug_spawn) && (bm->debug < debug_biom)))) && (bm->dayt > (bm->checkstart-1)))
		do_debug = 1;
	else
		do_debug = 0;

	if(verbose)
		printf("Dealing with invertebrate movement\n");

	if(bm->flagday)
		day_part = 0;
	else
		day_part = 1;

	/* Initialise local arrays */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].isImpacted == TRUE){
			bm->totbiom[sp] = 0.0;
			for(ij=0; ij<bm->nbox; ij++){
				bm->targetspbiom[sp][ij] = 0.0;
			}
		}
	}

	/* Determine the new distribution for the diel vertical migrating invertebrates */

	n = -1;
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
	{
		if(FunctGroupArray[fgIndex].isVertebrate == FALSE && FunctGroupArray[fgIndex].isMobile == TRUE)
		{
			for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
			{
				/* Trap so don't try to run with more than two cohorts without */
				if(cohort > 1){
					quit("Check following code can handle more than two *cohorts* (juvenile and adult) before removing this quit\n");
				}

				//pid = InvertMOVEID[fgIndex][cohort];
				pid = FunctGroupArray[fgIndex].totNTracers[cohort];

				spmigrate = 0;
				migperiod = MAXDOUBLE;
				FSM_sp = 1.0;
				FSMG_sp = 1.0;

				sp = fgIndex;

				flagsp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
				sp_ddepend_move = (int)(FunctGroupArray[sp].speciesParams[ddepend_move_id]);
				spSpeed = FunctGroupArray[sp].speciesParams[Speed_id];
				min_temp_sp = FunctGroupArray[sp].speciesParams[min_move_temp_id];
				max_temp_sp = FunctGroupArray[sp].speciesParams[max_move_temp_id];
				min_spawntemp_sp = FunctGroupArray[sp].speciesParams[min_spawn_temp_id];
				max_spawntemp_sp = FunctGroupArray[sp].speciesParams[max_spawn_temp_id];

				spmigrate = (int)(FunctGroupArray[fgIndex].speciesParams[num_migrate_id]);

				sp_geo_move = FunctGroupArray[fgIndex].sp_geo_move;

				if(sp_geo_move == FALSE)
					spcat = bm->K_num_impacted_sp;
				else
					spcat = bm->SPtoCATid[sp];


				if((sp_ddepend_move > sedentary_move) && (sp_ddepend_move != no_move))
					quit("No density- or forage- dependent movement for invertebrates yet, set ddepend_move flag to 0 or 1 for %s or set to 4 for no geographic movement\n", bm->spNAME[sp]);

				if(flagsp){
					totamt = 0;
					/* Starting biomass check */
					for(ij=0; ij<bm->nbox; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							amt = 0;
							if( FunctGroupArray[fgIndex].habitat_type != EPIFAUNA){
								for(k=0; k<bm->boxes[ij].nz; k++){
									amt += bm->boxes[ij].tr[k][pid];
									totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

									if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
										fprintf(llogfp,"sp %s in box: %d layer: %d, starts with %e (%e)\n", bm->spNAME[sp], ij, k, amt, bm->boxes[ij].tr[k][pid]);
									}

								}
							} else {
								amt += bm->boxes[ij].epi[pid];
								totamt += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
								/**/
								if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
									fprintf(llogfp,"sp %s in box: %d epilayer starts with %e\n", bm->spNAME[sp], ij, amt);
								}
								/**/
							}
						}
					}

					origamt = totamt;
					if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
						fprintf(llogfp,"%s:%d total starting amt: %e\n", bm->spNAME[sp], cohort, totamt);
						fprintf(llogfp, "spmigrate = %d\n", spmigrate);
						fprintf(llogfp, "sp_ddepend_move = %d\n", sp_ddepend_move);
						fprintf(llogfp, "sp_geo_move = %d\n",sp_geo_move);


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
					if(!sp_ddepend_move && sp_geo_move){
						totboxden[invert_propsum] = 0;

						for(migij=0; migij<spmigrate; migij++){
							migperiod = MigrateIO[sp][cohort][migij][Period_id];
							FSM_sp = MigrateIO[sp][cohort][migij][FSM_id];
							FSMG_sp = MigrateIO[sp][cohort][migij][FSMG_id];

							/**/
							if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
								fprintf(llogfp,"%s:%d is moving with migrate %d: sp_ddepend_move: %d, sp_geo_move: %d\n",
									bm->spNAME[sp], cohort, migij, sp_ddepend_move, sp_geo_move);
							}
							/**/

							/* Migration in to model domain */
							if((bm->TofY >= MigrateBack[migij][cohort][sp]) && (bm->TofY <= (MigrateBack[migij][cohort][sp]+migperiod)) && (bm->t/86400.0 > 0.0) ){
							/* Update numbers for returning migrants and then update overall size,
								based on contributions from returning migrants */

								if(MigrateBack[migij][cohort][sp] > MigrateAway[migij][cohort][sp])
									migtime = MigrateBack[migij][cohort][sp] - MigrateAway[migij][cohort][sp];
								else
									migtime = 364 - MigrateAway[migij][cohort][sp] + MigrateBack[migij][cohort][sp];

								/* Migrants coming in all years after the first year are
								based on populations that migrated out of the model domain previously,
								otherwise use in KMIGa (set up in biolsetup) */
								oldden = totboxden[invert_biosum];
								migbiom_basic = Migration[sp][migij][cohort][DEN_id] / ( 1.0 + k_migslow * (migperiod * migtemp - 1.0));
								Migration[sp][migij][cohort][DEN_id] -= migbiom_basic;


								/* Correct for losses while away */
								migbiom = FSM_sp * migbiom_basic;

								/* Adjust to account for growth during the intervening period */
								FSMG_grow = 1.0 + (FSMG_sp * migtime / 364.0);
								migbiom *= FSMG_grow;

								/* Save result */
								totboxden[invert_biosum] += migbiom;

								if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
									fprintf(llogfp, "%s-%d Migration %d Total biomass back into model = %e\n", bm->spNAME[sp], cohort, migij,  migbiom * bm->X_CN * mg_2_tonne);
								}

								/* Reset Migration matrix if all have returned or this migration period is over */
								if( Migration[sp][migij][cohort][DEN_id] < 0.0 ){
									Migration[sp][migij][cohort][DEN_id] = 0.0;
								}

								if( (bm->TofY+1) > (MigrateBack[migij][cohort][sp]+migperiod)) {
									Migration[sp][migij][cohort][DEN_id] = 0.0;
								}
							}
						}

						for(ij=0; ij<bm->nbox; ij++){
							if(bm->boxes[ij].type != BOUNDARY){
								/* Prescribed movement */
								if(qrt < 3)
									newden[sp][cohort][0][ij] = bm->HowFar * (bm->distrib[ij][qrt+1][cohort][sp] - bm->distrib[ij][qrt][cohort][sp])
										+ bm->distrib[ij][qrt][cohort][sp];
								else
									newden[sp][cohort][0][ij] = bm->HowFar *(bm->distrib[ij][0][cohort][sp] - bm->distrib[ij][qrt][cohort][sp])
										+ bm->distrib[ij][qrt][cohort][sp];

								/*
								if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
									fprintf(llogfp,"%s-newden[%d][%d]: %e, HowFar: %e, distrib%s-%d-%d-%d: %e, distrib%s-%d-%d-%d: %e\n",
										bm->spNAME[sp], cohort, ij, newden[sp][cohort][0][ij], bm->HowFar, bm->spNAME[sp], ij, qrt+1, cohort, bm->distrib[ij][qrt+1][cohort][sp], bm->spNAME[sp], ij, qrt, cohort, bm->distrib[ij][qrt][cohort][sp]);
								}
								*/

								/* Total up the new proportions just to make sure */
								totboxden[invert_propsum] += newden[sp][cohort][0][ij];

								for(migij=0; migij<spmigrate; migij++){
									/* Migration out of model domain */
									if((bm->TofY >= MigrateAway[migij][cohort][sp]) && (bm->TofY <= (MigrateAway[migij][cohort][sp]+migperiod)) && (bm->t/86400.0 > 0.0)){
										/* Calculate proportion of tot biomass that will
										migrate out of the system this timestep */
										migbiom = MigIOBox[ij][migij][cohort][sp] * newden[sp][cohort][0][ij] / ( 1.0 + k_migslow * (migperiod * migtemp - 1.0));
										newden[sp][cohort][0][ij] -= migbiom;

										/* Update the Migration array to take account of the new
										immigrants */
										Migration[sp][migij][cohort][DEN_id] += migbiom * totboxden[invert_biosum];

										if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
											fprintf(llogfp, "%s-%d Migration %d Box:%d Biomass out of box = %e\n", bm->spNAME[sp], cohort, migij, ij, migbiom * totboxden[invert_biosum]);
											fprintf(llogfp, "%s-%d Migration %d Box:%d Biomass out of box = %e\n", bm->spNAME[sp], cohort, migij, ij, migbiom);
										}

									}
								}
							}
						}

						if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
								for(migij=0; migij<spmigrate; migij++){
									fprintf(llogfp, "%s-%d Migration %d Total group biomass leaving model is %e\n", bm->spNAME[sp], cohort, migij, Migration[sp][migij][cohort][DEN_id] * bm->X_CN * mg_2_tonne);
							}
						}

						/* If something doesn't add up normalise */
						if(totboxden[invert_propsum] != 1.0){
							for(ij=0; ij<bm->nbox; ij++){
								if(bm->boxes[ij].type != BOUNDARY){
									newden[sp][cohort][0][ij] = newden[sp][cohort][0][ij] / (totboxden[invert_propsum] + small_num);
								}
							}
						}

						/* Allocate to new locations */
						if( FunctGroupArray[fgIndex].habitat_type != EPIFAUNA){
							/* Animals allowed in the water column - including prawns */
							for(ij=0; ij<bm->nbox; ij++){
								if(bm->boxes[ij].type != BOUNDARY){
									/* As benthic invertebrates or water column	invertebrates
									with vertical movement still to happen put entire biomass
									in bottom-most water layer and set all other layers
									to zero - divide by volume so back in mgN m-3*/
									bm->boxes[ij].tr[0][pid] = totboxden[invert_biosum] * newden[sp][cohort][0][ij] / (bm->boxes[ij].dz[0] * bm->boxes[ij].area + small_num);

									/*
									if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
										fprintf(llogfp,"%s has totboxden: %e, newden[%d][%d]: %e\n",
										bm->spNAME[sp], totboxden[invert_biosum], cohort, ij, newden[sp][cohort][0][ij]);
									}
									*/

									for(k=1; k<bm->boxes[ij].nz; k++)
										bm->boxes[ij].tr[k][pid] = 0;
								}
							}
						} else {
							/* Epibenthos */
							for(ij=0; ij<bm->nbox; ij++){
								if(bm->boxes[ij].type != BOUNDARY){
									bm->boxes[ij].epi[pid] = totboxden[invert_biosum] * newden[sp][cohort][0][ij] / (bm->boxes[ij].area + small_num);
								}
							}
						}
					}

					/* Intermediate biomass check */
					if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
						totamt = 0;
						for(ij=0; ij<bm->nbox; ij++){
							if(bm->boxes[ij].type != BOUNDARY){
								amt = 0;
								for(k=0; k<bm->boxes[ij].nz; k++){
									amt += bm->boxes[ij].tr[k][pid];
									totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
									fprintf(llogfp,"sp %s in box: %d layer: %d, ends ddepend with %e (%e)\n",
										bm->spNAME[sp], ij, k, amt, bm->boxes[ij].tr[k][pid]);
								}
							}
						}
						fprintf(llogfp,"%s total end biom: %e (%e of orig)\n", bm->spNAME[sp], totamt, totamt / origamt);

					}
					/**/

					/** For animals in the water column do any vertical movement necessary **/
					if( FunctGroupArray[fgIndex].habitat_type != EPIFAUNA){
						for(ij=0; ij<bm->nbox; ij++){
							if(bm->boxes[ij].type != BOUNDARY){

								amt = 0;

								/* Calculate total in the local watercolumn */
								for(k=0; k<bm->boxes[ij].nz; k++)
									amt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

								/* Determine if redistribtion necessary */
								totaldeep = bm->boxes[ij].nz;
								if(!bm->flagtempdepend){
									if(totaldeep < maxdeep){
										/* If considering an invertebrate group in an area that is too
										shallow to have all the water column layers present rescale */
										diffdeep = maxdeep - totaldeep;
										sumnz1 = 0.0;
										sumnz2 = 0.0;
										for(k=0; k<bm->boxes[ij].nz; k++){
											layerk = k + diffdeep;
											//sumnz1 += distribINVERT_VERTICAL[day_part][layerk][n];
											//sumnz2 += distribINVERT_VERTICAL[day_part][k][n];

											sumnz1 += distrib_VERTICAL[day_part][layerk][cohort][fgIndex];
											sumnz2 += distrib_VERTICAL[day_part][k][cohort][fgIndex];

										}
										if(sumnz1 < sumnz2){
											for(k=0; k<bm->boxes[ij].nz; k++){
												//tempdistrib[k][0] = distribINVERT_VERTICAL[day_part][k][n] / sumnz2;
												tempdistrib[k][0] = distrib_VERTICAL[day_part][k][cohort][fgIndex] / sumnz2;

											}
										} else if(!sumnz1){
											for(k=0; k<bm->boxes[ij].nz; k++)
												tempdistrib[k][0] = 0;
											k = k<bm->boxes[ij].nz - 1;
											tempdistrib[k][0] = 1;
										} else {
											for(k=0; k<bm->boxes[ij].nz; k++){
												layerk = k + diffdeep;
												//tempdistrib[k][0] = distribINVERT_VERTICAL[day_part][layerk][n] / sumnz1;
												tempdistrib[k][0] = distrib_VERTICAL[day_part][layerk][cohort][fgIndex] / sumnz1;


											}
										}
									} else {
										for(k=0; k<bm->boxes[ij].nz; k++){
											//tempdistrib[k][0] = distribINVERT_VERTICAL[day_part][k][n];
											tempdistrib[k][0] = distrib_VERTICAL[day_part][k][cohort][fgIndex];

										}
									}
								} else {
									for(k=0; k<bm->boxes[ij].nz; k++){
										current_temp = bm->boxes[ij].tr[k][Temp_i];
										if((current_temp >= min_temp_sp) && (current_temp <= max_temp_sp)){
											tempdistrib[k][0] = 1.0 / bm->boxes[ij].nz;
										}
									}
								}

								for(k=0; k<bm->boxes[ij].nz; k++){
									/* Update stored vertdistrib value - so can condition catch timeseries if need be */
									if(spcat < bm->K_num_impacted_sp)
										bm->boxes[ij].vert_vdistrib[spcat][cohort][k] = tempdistrib[k][0];

									/* Redistribute accordingly */
									bm->boxes[ij].tr[k][pid] = amt * tempdistrib[k][0] / (bm->boxes[ij].dz[k] * bm->boxes[ij].area + small_num);

									/**/
									if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
										fprintf(llogfp,"sp %s in box: %d layer: %d, ends redistrib with %e (amt: %e tempdistrib: %e)\n",
											bm->spNAME[sp], ij, k, bm->boxes[ij].tr[k][pid], amt, tempdistrib[k][0]);
									}
									/**/

								}
							}
						}
					}

					/* Final biomass check */
					if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
						totamt = 0;
						for(ij=0; ij<bm->nbox; ij++){
							if(bm->boxes[ij].type != BOUNDARY){
								amt = 0;
								if( FunctGroupArray[fgIndex].habitat_type != EPIFAUNA){
									for(k=0; k<bm->boxes[ij].nz; k++){
										amt += bm->boxes[ij].tr[k][pid];
										totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
										fprintf(llogfp,"sp %s in box: %d layer: %d, ends with %e (%e, dz: %e, area: %e)\n",
											bm->spNAME[sp], ij, k, amt, bm->boxes[ij].tr[k][pid], bm->boxes[ij].dz[k], bm->boxes[ij].area);
									}
								} else {
									amt += bm->boxes[ij].epi[pid];
									totamt += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
									fprintf(llogfp,"sp %s in box: %d epilayer starts with %e\n", bm->spNAME[sp], ij, amt);
								}
							}
						}
						fprintf(llogfp,"%s total end biom: %e (%e of orig)\n", bm->spNAME[sp], totamt, totamt / origamt);
					}
				}
			}
		}
	}
	return;
}
//
//void Invert_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp) {
//	int fgIndex;
//	int ij = 0, k = 0, n = 0, day_part = 0, pid = 0, layerk = 0, diffdeep = 0, totaldeep = 0, sp = 0, flagsp = 0, migij = 0, sp_ddepend_move = 0,
//			sp_geo_move = 0, spmigrate = 0, cohort = 0, do_debug = 0, spcat = 0;
//	FPTYPE amt = 0, spSpeed = 0, sumnz1 = 0, sumnz2 = 0, current_temp = 0, min_temp_sp = 0, max_temp_sp = 0, min_spawntemp_sp = 0, max_spawntemp_sp =
//			0, migperiod = 0, FSM_sp = 0, FSMG_sp = 0, migtime = 0, oldden = 0, migbiom = 0, migbiom_basic = 0, FSMG_grow = 0, origamt = 0, totamt =
//			0;
//	FPTYPE migtemp = 86400.0 / dt;
//	int maxdeep = bm->wcnz;
//	int qrt = bm->QofY;
//
//	if (bm->debug && ((bm->debug == debug_migrate) || ((bm->debug > debug_eat) || ((bm->debug > debug_spawn) && (bm->debug < debug_biom))))
//			&& (bm->dayt > (bm->checkstart - 1)))
//		do_debug = 1;
//	else
//		do_debug = 0;
//
//	if (verbose)
//		printf("Dealing with invertebrate movement\n");
//
//	if (bm->flagday)
//		day_part = 0;
//	else
//		day_part = 1;
//
//	/* Initialise local arrays */
//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
//		if (FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].isImpacted == TRUE) {
//			bm->totbiom[sp] = 0.0;
//			for (ij = 0; ij < bm->nbox; ij++) {
//				bm->targetspbiom[sp][ij] = 0.0;
//			}
//		}
//	}
//
//	/* Determine the new distribution for the diel vertical migrating invertebrates */
//
//	n = -1;
//	for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
//		if (FunctGroupArray[fgIndex].isVertebrate == FALSE && FunctGroupArray[fgIndex].isMobile == TRUE) {
//			for (cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++) {
//				/* Trap so don't try to run with more than two cohorts without */
//				if (cohort > 1) {
//					quit("Check following code can handle more than two *cohorts* (juvenile and adult) before removing this quit\n");
//				}
//
//				//pid = InvertMOVEID[fgIndex][cohort];
//				pid = FunctGroupArray[fgIndex].totNTracers[cohort];
//
//				spmigrate = 0;
//				migperiod = MAXDOUBLE;
//				FSM_sp = 1.0;
//				FSMG_sp = 1.0;
//
//				sp = fgIndex;
//
//				flagsp = (int) (FunctGroupArray[sp].speciesParams[flag_id]);
//				sp_ddepend_move = (int) (FunctGroupArray[sp].speciesParams[ddepend_move_id]);
//				spSpeed = FunctGroupArray[sp].speciesParams[Speed_id];
//				min_temp_sp = FunctGroupArray[sp].speciesParams[min_move_temp_id];
//				max_temp_sp = FunctGroupArray[sp].speciesParams[max_move_temp_id];
//				min_spawntemp_sp = FunctGroupArray[sp].speciesParams[min_spawn_temp_id];
//				max_spawntemp_sp = FunctGroupArray[sp].speciesParams[max_spawn_temp_id];
//
//				spmigrate = (int) (FunctGroupArray[fgIndex].cohortSpeciesParams[cohort][num_migrate_id]);
//				sp_geo_move = FunctGroupArray[fgIndex].sp_geo_move;
//
//				if (sp_geo_move == FALSE)
//					spcat = bm->K_num_impacted_sp;
//				else
//					spcat = bm->SPtoCATid[sp];
//
//				if ((sp_ddepend_move > sedentary_move) && (sp_ddepend_move != no_move))
//					quit(
//							"No density- or forage- dependent movement for invertebrates yet, set ddepend_move flag to 0 or 1 for %s or set to 4 for no geographic movement\n",
//							bm->spNAME[sp]);
//
//				if (flagsp) {
//					totamt = 0;
//					/* Starting biomass check */
//					for (ij = 0; ij < bm->nbox; ij++) {
//						if (bm->boxes[ij].type != BOUNDARY) {
//							amt = 0;
//							if (FunctGroupArray[fgIndex].habitat_type != EPIFAUNA) {
//								for (k = 0; k < bm->boxes[ij].nz; k++) {
//									amt += bm->boxes[ij].tr[k][pid];
//									totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
//
//									if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp
//											== bm->move_check)) {
//										fprintf(llogfp, "sp %s in box: %d layer: %d, starts with %e (%e)\n", bm->spNAME[sp], ij, k, amt,
//												bm->boxes[ij].tr[k][pid]);
//									}
//
//								}
//							} else {
//								amt += bm->boxes[ij].epi[pid];
//								totamt += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
//								/**/
//								if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1)
//										&& (sp == bm->move_check)) {
//									fprintf(llogfp, "sp %s in box: %d epilayer starts with %e\n", bm->spNAME[sp], ij, amt);
//								}
//								/**/
//							}
//						}
//					}
//
//					origamt = totamt;
//					if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp == bm->move_check)) {
//						fprintf(llogfp, "%s:%d total starting amt: %e\n", bm->spNAME[sp], cohort, totamt);
//						fprintf(llogfp, "spmigrate = %d\n", spmigrate);
//						fprintf(llogfp, "sp_ddepend_move = %d\n", sp_ddepend_move);
//						fprintf(llogfp, "sp_geo_move = %d\n", sp_geo_move);
//
//					}
//
//					/* Store biomass so can scale movement distributions */
//					totboxden[invert_biosum] = totamt;
//
//					/** Do any horizontal movement necessary **/
//					/* Currently assumes prescribed migration. And deposits
//					 the migrating individuals in lowest water column layer
//					 and lets vertical movement routine below redistribute them.
//					 Also note that reusing newden and totboxden arrays but as
//					 no vertical	layering or cohort loops required using on the
//					 first cell in each of those dimensions (thus newden[n][0][0][ij],
//					 totboxden[0]).
//					 */
//					if (!sp_ddepend_move && sp_geo_move) {
//						totboxden[invert_propsum] = 0;
//
//						for (migij = 0; migij < spmigrate; migij++) {
//							migperiod = MigrateIO[sp][cohort][migij][Period_id];
//							FSM_sp = MigrateIO[sp][cohort][migij][FSM_id];
//							FSMG_sp = MigrateIO[sp][cohort][migij][FSMG_id];
//
//							/**/
//							if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp == bm->move_check)) {
//								fprintf(llogfp, "%s:%d is moving with migrate %d: sp_ddepend_move: %d, sp_geo_move: %d\n", bm->spNAME[sp], cohort,
//										migij, sp_ddepend_move, sp_geo_move);
//							}
//							/**/
//
//							/* Migration in to model domain */
//							if ((bm->TofY >= MigrateBack[migij][cohort][sp]) && (bm->TofY <= (MigrateBack[migij][cohort][sp] + migperiod)) && (bm->t
//									/ 86400.0 > 0.0)) {
//								/* Update numbers for returning migrants and then update overall size,
//								 based on contributions from returning migrants */
//
//								if (MigrateBack[migij][cohort][sp] > MigrateAway[migij][cohort][sp])
//									migtime = MigrateBack[migij][cohort][sp] - MigrateAway[migij][cohort][sp];
//								else
//									migtime = 364 - MigrateAway[migij][cohort][sp] + MigrateBack[migij][cohort][sp];
//
//								/* Migrants coming in. For all years after the first year the values
//								 are based on populations that migrated out of the model domain previously.
//								 For migrations back in the first year values from KMIG are used
//								 (fed into Migration matrix in biolsetup) */
//								oldden = totboxden[invert_biosum];
//								migbiom_basic = Migration[sp][migij][cohort][DEN_id] / (1.0 + k_migslow * (migperiod * migtemp - 1.0));
//								Migration[sp][migij][cohort][DEN_id] -= migbiom_basic;
//
//								/* Correct for losses while away */
//								migbiom = FSM_sp * migbiom_basic;
//
//								/* Adjust to account for growth during the intervening period */
//								FSMG_grow = 1.0 + (FSMG_sp * migtime / 364.0);
//								migbiom *= FSMG_grow;
//
//								/* Save result */
//								totboxden[invert_biosum] += migbiom;
//
//								if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1)
//										&& (sp == bm->move_check)) {
//									fprintf(llogfp, "%s-%d Migration %d Total biomass back into model = %e\n", bm->spNAME[sp], cohort, migij, migbiom
//											* bm->X_CN * mg_2_tonne);
//								}
//
//								/* Reset Migration matrix if all have returned or this migration period is over */
//								if (Migration[sp][migij][cohort][DEN_id] < 0.0) {
//									Migration[sp][migij][cohort][DEN_id] = 0.0;
//								}
//
//								if ((bm->TofY + 1) > (MigrateBack[migij][cohort][sp] + migperiod)) {
//									Migration[sp][migij][cohort][DEN_id] = 0.0;
//								}
//							}
//						}
//
//						for (ij = 0; ij < bm->nbox; ij++) {
//							if (bm->boxes[ij].type != BOUNDARY) {
//								/* Prescribed movement */
//								if (qrt < 3)
//									newden[sp][cohort][0][ij] = bm->HowFar
//											* (bm->distrib[ij][qrt + 1][cohort][sp] - bm->distrib[ij][qrt][cohort][sp])
//											+ bm->distrib[ij][qrt][cohort][sp];
//								else
//									newden[sp][cohort][0][ij] = bm->HowFar * (bm->distrib[ij][0][cohort][sp] - bm->distrib[ij][qrt][cohort][sp])
//											+ bm->distrib[ij][qrt][cohort][sp];
//
//								/*
//								 if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
//								 fprintf(llogfp,"%s-newden[%d][%d]: %e, HowFar: %e, distrib%s-%d-%d-%d: %e, distrib%s-%d-%d-%d: %e\n",
//								 bm->spNAME[sp], cohort, ij, newden[sp][cohort][0][ij], bm->HowFar, bm->spNAME[sp], ij, qrt+1, cohort, bm->distrib[ij][qrt+1][cohort][sp], bm->spNAME[sp], ij, qrt, cohort, bm->distrib[ij][qrt][cohort][sp]);
//								 }
//								 */
//
//								/* Total up the new proportions just to make sure */
//								totboxden[invert_propsum] += newden[sp][cohort][0][ij];
//
//								for (migij = 0; migij < spmigrate; migij++) {
//									/* Migration out of model domain */
//									if ((bm->TofY >= MigrateAway[migij][cohort][sp]) && (bm->TofY <= (MigrateAway[migij][cohort][sp] + migperiod))
//											&& (bm->t / 86400.0 > 0.0)) {
//										/* Calculate proportion of tot biomass that will
//										 migrate out of the system this timestep */
//										migbiom = MigIOBox[ij][migij][cohort][sp] * newden[sp][cohort][0][ij] / (1.0 + k_migslow * (migperiod
//												* migtemp - 1.0));
//										newden[sp][cohort][0][ij] -= migbiom;
//
//										/* Update the Migration array to take account of the new
//										 immigrants */
//										Migration[sp][migij][cohort][DEN_id] += migbiom * totboxden[invert_biosum];
//
//										if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp
//												== bm->move_check)) {
//											fprintf(llogfp, "%s-%d Migration %d Box:%d Biomass out of box = %e\n", bm->spNAME[sp], cohort, migij, ij,
//													migbiom * totboxden[invert_biosum]);
//											fprintf(llogfp, "%s-%d Migration %d Box:%d Biomass out of box = %e\n", bm->spNAME[sp], cohort, migij, ij,
//													migbiom);
//										}
//
//									}
//								}
//							}
//						}
//					}
//
//					if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp == bm->move_check)) {
//						for (migij = 0; migij < spmigrate; migij++) {
//							fprintf(llogfp, "%s-%d Migration %d Total group biomass leaving model is %e\n", bm->spNAME[sp], cohort, migij,
//									Migration[sp][migij][cohort][DEN_id] * bm->X_CN * mg_2_tonne);
//						}
//					}
//
//					/* If something doesn't add up normalise */
//					if (totboxden[invert_propsum] != 1.0) {
//						for (ij = 0; ij < bm->nbox; ij++) {
//							if (bm->boxes[ij].type != BOUNDARY) {
//								newden[sp][cohort][0][ij] = newden[sp][cohort][0][ij] / (totboxden[invert_propsum] + small_num);
//							}
//						}
//					}
//
//					/* Allocate to new locations */
//					if (FunctGroupArray[fgIndex].habitat_type != EPIFAUNA) {
//						/* Animals allowed in the water column - including prawns */
//						for (ij = 0; ij < bm->nbox; ij++) {
//							if (bm->boxes[ij].type != BOUNDARY) {
//								/* As benthic invertebrates or water column	invertebrates
//								 with vertical movement still to happen put entire biomass
//								 in bottom-most water layer and set all other layers
//								 to zero - divide by volume so back in mgN m-3*/
//								bm->boxes[ij].tr[0][pid] = totboxden[invert_biosum] * newden[sp][cohort][0][ij] / (bm->boxes[ij].dz[0]
//										* bm->boxes[ij].area + small_num);
//
//								/*
//								 if(do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp-1) && (sp == bm->move_check)){
//								 fprintf(llogfp,"%s has totboxden: %e, newden[%d][%d]: %e\n",
//								 bm->spNAME[sp], totboxden[invert_biosum], cohort, ij, newden[sp][cohort][0][ij]);
//								 }
//								 */
//
//								for (k = 1; k < bm->boxes[ij].nz; k++)
//									bm->boxes[ij].tr[k][pid] = 0;
//							}
//						}
//					} else {
//						/* Epibenthos */
//						for (ij = 0; ij < bm->nbox; ij++) {
//							if (bm->boxes[ij].type != BOUNDARY) {
//								bm->boxes[ij].epi[pid] = totboxden[invert_biosum] * newden[sp][cohort][0][ij] / (bm->boxes[ij].area + small_num);
//							}
//						}
//					}
//				}
//
//				/* Intermediate biomass check */
//				if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp == bm->move_check)) {
//					totamt = 0;
//					for (ij = 0; ij < bm->nbox; ij++) {
//						if (bm->boxes[ij].type != BOUNDARY) {
//							amt = 0;
//							for (k = 0; k < bm->boxes[ij].nz; k++) {
//								amt += bm->boxes[ij].tr[k][pid];
//								totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
//								fprintf(llogfp, "sp %s in box: %d layer: %d, ends ddepend with %e (%e)\n", bm->spNAME[sp], ij, k, amt,
//										bm->boxes[ij].tr[k][pid]);
//							}
//						}
//					}
//					fprintf(llogfp, "%s total end biom: %e (%e of orig)\n", bm->spNAME[sp], totamt, totamt / origamt);
//
//				}
//				/**/
//
//				/** For animals in the water column do any vertical movement necessary **/
//				if (FunctGroupArray[fgIndex].habitat_type != EPIFAUNA) {
//					for (ij = 0; ij < bm->nbox; ij++) {
//						if (bm->boxes[ij].type != BOUNDARY) {
//
//							amt = 0;
//
//							/* Calculate total in the local watercolumn */
//							for (k = 0; k < bm->boxes[ij].nz; k++)
//								amt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
//
//							/* Determine if redistribtion necessary */
//							totaldeep = bm->boxes[ij].nz;
//							if (!bm->flagtempdepend) {
//								if (totaldeep < maxdeep) {
//									/* If considering an invertebrate group in an area that is too
//									 shallow to have all the water column layers present rescale */
//									diffdeep = maxdeep - totaldeep;
//									sumnz1 = 0.0;
//									sumnz2 = 0.0;
//									for (k = 0; k < bm->boxes[ij].nz; k++) {
//										layerk = k + diffdeep;
//										//sumnz1 += distribINVERT_VERTICAL[day_part][layerk][n];
//										//sumnz2 += distribINVERT_VERTICAL[day_part][k][n];
//
//										sumnz1 += distrib_VERTICAL[day_part][layerk][cohort][fgIndex];
//										sumnz2 += distrib_VERTICAL[day_part][k][cohort][fgIndex];
//
//									}
//									if (sumnz1 < sumnz2) {
//										for (k = 0; k < bm->boxes[ij].nz; k++) {
//											//tempdistrib[k][0] = distribINVERT_VERTICAL[day_part][k][n] / sumnz2;
//											tempdistrib[k][0] = distrib_VERTICAL[day_part][k][cohort][fgIndex] / sumnz2;
//
//										}
//									} else if (!sumnz1) {
//										for (k = 0; k < bm->boxes[ij].nz; k++)
//											tempdistrib[k][0] = 0;
//										k = k < bm->boxes[ij].nz - 1;
//										tempdistrib[k][0] = 1;
//									} else {
//										for (k = 0; k < bm->boxes[ij].nz; k++) {
//											layerk = k + diffdeep;
//											//tempdistrib[k][0] = distribINVERT_VERTICAL[day_part][layerk][n] / sumnz1;
//											tempdistrib[k][0] = distrib_VERTICAL[day_part][layerk][cohort][fgIndex] / sumnz1;
//
//										}
//									}
//								} else {
//									for (k = 0; k < bm->boxes[ij].nz; k++) {
//										//tempdistrib[k][0] = distribINVERT_VERTICAL[day_part][k][n];
//										tempdistrib[k][0] = distrib_VERTICAL[day_part][k][cohort][fgIndex];
//
//									}
//								}
//							} else {
//								for (k = 0; k < bm->boxes[ij].nz; k++) {
//									current_temp = bm->boxes[ij].tr[k][Temp_i];
//									if ((current_temp >= min_temp_sp) && (current_temp <= max_temp_sp)) {
//										tempdistrib[k][0] = 1.0 / bm->boxes[ij].nz;
//									}
//								}
//							}
//
//							for (k = 0; k < bm->boxes[ij].nz; k++) {
//								/* Update stored vertdistrib value - so can condition catch timeseries if need be */
//								if (spcat < bm->K_num_impacted_sp)
//									bm->boxes[ij].vert_vdistrib[spcat][cohort][k] = tempdistrib[k][0];
//
//								/* Redistribute accordingly */
//								bm->boxes[ij].tr[k][pid] = amt * tempdistrib[k][0] / (bm->boxes[ij].dz[k] * bm->boxes[ij].area + small_num);
//
//								/**/
//								if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1)
//										&& (sp == bm->move_check)) {
//									fprintf(llogfp, "sp %s in box: %d layer: %d, ends redistrib with %e (amt: %e tempdistrib: %e)\n", bm->spNAME[sp],
//											ij, k, bm->boxes[ij].tr[k][pid], amt, tempdistrib[k][0]);
//								}
//								/**/
//
//							}
//						}
//					}
//				}
//
//				/* Final biomass check */
//				if (do_debug && (bm->move_check < no_move_check) && (bm->move_check > bm->K_num_vert_sp - 1) && (sp == bm->move_check)) {
//					totamt = 0;
//					for (ij = 0; ij < bm->nbox; ij++) {
//						if (bm->boxes[ij].type != BOUNDARY) {
//							amt = 0;
//							if (FunctGroupArray[fgIndex].habitat_type != EPIFAUNA) {
//								for (k = 0; k < bm->boxes[ij].nz; k++) {
//									amt += bm->boxes[ij].tr[k][pid];
//									totamt += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
//									fprintf(llogfp, "sp %s in box: %d layer: %d, ends with %e (%e, dz: %e, area: %e)\n", bm->spNAME[sp], ij, k, amt,
//											bm->boxes[ij].tr[k][pid], bm->boxes[ij].dz[k], bm->boxes[ij].area);
//								}
//							} else {
//								amt += bm->boxes[ij].epi[pid];
//								totamt += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
//								fprintf(llogfp, "sp %s in box: %d epilayer starts with %e\n", bm->spNAME[sp], ij, amt);
//							}
//						}
//					}
//					fprintf(llogfp, "%s total end biom: %e (%e of orig)\n", bm->spNAME[sp], totamt, totamt / origamt);
//				}
//			}
//		}
//	}
//	return;
//}

/**************************************************************************//**
 *	\brief This routine introduces invading species by scaling existing trophic group.
 *
 *	Incudes scaling for vertebrate and invertebrate groups
 *
 *****************************************************************************/
void InvadingSpecies(MSEBoxModel *bm, double dt, FILE *llogfp) {
	int ij = 0, k = 0, den = 0, n = 0, curr_ind = 0, last_ind = 0;
	double InvadeScalar = 0.0, InvadeHowFar = 0.0, step1 = 0.0;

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
	case complex_invader: /* More complex invading species */
		quit("No such code for this invader case - only simple case (flaginvade = 1) coded to date\n");
		break;
	default:
		quit("No such code for this invader case - only simple case (flaginvade = 1) coded to date\n");
		break;
	}

	return;
}
