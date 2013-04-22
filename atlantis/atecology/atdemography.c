/**
 \file
 \brief C file for all aging and reproduction related routines
 \ingroup atecology

 File:	atdemography.c
 Author:	Beth Fulton
 Created:	20/10/2011
 Purpose:	C file for all age structured subroutines for reproduction and aging
 Revisions: 20/10/2011 Created atdemography.c from the atvertprocesses.c and atprocess.c files

 20-10-2011 Beth Fulton
 Changed VERTembryo to EMBRYO (and brought all into one array rather than
 having one for current year and one for previous year)

 07-11-2011 Beth Fulton
 Removed INVpopratio array - each cohort now treated separately

 17-11-2011 Beth Fulton
 Changed boxVERTpopratio to boxPopRatio and tempVERTpopratio
 to tempPopRatio (so deals with vertebrates and invertebrates together)

 18-11-2011 Beth Fulton
 Get_Cohort_Stage() converted from static int to int so could be called from atverprocesses.c

 ***************************************************************************************

 Note the kind of agent is stored in FunctGroupArray[].groupAgeType with
 BIOMASS = Biomass pool (in mg N m-3 unless epibenthic then mg N m-2), no age structure
 AGE_STRUCTURED_BIOMASS - Biomass pool, but with age stanzas
 AGE_STRUCTURED - numbers tracked (per box) as are the structural and reserve weights (weights in mg N per individual)

 *************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"

/* Prototypes of routines */
static void Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp);
static void Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp);
static void Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp);
static void Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp);

/*********************************************************************************************************************************************************
 * Age structured (vertebrate) Reproduction
 */

/**
 *
 *	Note that spawning and recruitment are envisaged as working like:
 *	1. Is date = to date spawn/mate? (Time_Spawn)
 *	2  Young spend Recruit_Time days in gestation + weaning or as larvae in the plankton
 *	3  After day (Time_Spawn + Recruit_Time) then for the next Recruit_Period days
 *	recruits come in with a density from vector KDENR (one entry for each day of
 *	the recruit period) - i.e. at the very least those represented explicitly
 *	are the young individuals with almsot adult behvaiour adult like behaviour
 *	(so born or settled etc etc no zygotes etc).
 *
 *	Note: that also added a little variation to this by adding random number
 *	to Time_Spawn (+/-14days) and Recruit_Time (+/- 5 days)
 *
 */
void Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz, double *localWCTracers, FILE *llogfp) {
	int cohort, num_cohorts, species, flagSP, spmig, sp_active, i, sp_need_update, need_update, flagmother, sp_ddepend_move, stock_id, maxstock_id,
			do_debug, diff, relk, need_recupdate, senesce_on, need_matupdate, qid, nq;
	int overall_checkday = (int) (floor(bm->dayt));
	int sp_checkday = 0;
	double TotSpawn, lostden, dennow, CHLa, temprec = 0, KWSR_sp, KWRR_sp, enviro_scalar, p_ageup = 0, recruitSPden, recruitSPsn,
			recruitSPrn, plankton, vertdistrib, starting_num, new_num, amt, sp_AgeClassSize, lostden_zero;

	if (verbose > 1)
		printf("Doing vertebrate reproduction\n");

	/******************** Initialisation ********************/
	for (species = 0; species < bm->K_num_tot_sp; species++) {
		if (FunctGroupArray[species].speciesParams[flag_id] == TRUE) {
			if (FunctGroupArray[species].isVertebrate == TRUE) {
				for (int cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
					for (int i = 0; i < 3; i++)
						shiftVERT[species][cohort][i] = 0.0;
				}
				shiftVERTON[species] = 0;
			}
		}
	}
	recruitSPsn = 0.0;
	recruitSPrn = 0.0;
	recruitSPden = 0.0;

	/***** Find do_debug setting and do initial print if appropriate *****/
	if (bm->debug && bm->which_check < bm->K_num_tot_sp && ((FunctGroupArray[bm->which_check].isVertebrate == TRUE) && ((bm->debug == debug_general)
			|| ((bm->debug == debug_age) && (bm->TofY >= EMBRYO[bm->which_check].Age_Now[expect_id] - 1) && (bm->TofY
					<= EMBRYO[bm->which_check].Age_Now[expect_id] + 1)) || (bm->debug == debug_spawn) || (bm->debug == debug_recruit)) && (bm->dayt
			>= bm->checkstart))) {
		do_debug = 1;
	} else {
		do_debug = 0;
	}

	/*******************************************************************************
	 Get initial values for vertebrate vectors
	 */
	Set_VERTinfo(bm, localWCTracers, llogfp);

	if (do_debug && (bm->debug != debug_recruit) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox))) {
		fprintf(llogfp, "day: %e, box: %d, layer %d\n", bm->dayt, bm->current_box, bm->current_layer);
		for (cohort = 0; cohort < FunctGroupArray[bm->which_check].numCohorts; cohort++) {
			fprintf(llogfp, "%s reprod vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n", FunctGroupArray[bm->which_check].groupCode, cohort,
					VERTinfo[bm->which_check][cohort][SN_id], cohort, VERTinfo[bm->which_check][cohort][RN_id], cohort,
					VERTinfo[bm->which_check][cohort][DEN_id]);
		}
	}

	/*******************************************************************************
	 Get plankton values in case have plankton based reproduction
	 */
	CHLa = localWCTracers[Chl_a_i];

	/* Plankton in this sense represents the plankton groups that are really
	 fish larvae or feed on by fish larvae */
	plankton = Ecology_Get_PLankton(bm, localWCTracers, llogfp);

	/**** Main loop through species ****/
	for (species = 0; species < bm->K_num_tot_sp; species++) {
		if ((FunctGroupArray[species].speciesParams[flag_id] == TRUE) && ((FunctGroupArray[species].isVertebrate == TRUE)
				|| (FunctGroupArray[species].groupAgeType == AGE_STRUCTURED))) {
			/** Initialisation **/
			/* Define num_cohorts = FunctGroupArray[species].numCohorts so that when use it as index to call
			 value from vector have already corrected for the fact index starts at 0 not 1.
			 */
			num_cohorts = FunctGroupArray[species].numCohorts - 1;

			/* Parameter values */
			spmig = species;
			flagSP = (int) (FunctGroupArray[species].speciesParams[flag_id]);
			KWSR_sp = FunctGroupArray[species].speciesParams[KWSR_id];
			KWRR_sp = FunctGroupArray[species].speciesParams[KWRR_id];
			sp_AgeClassSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];
			sp_need_update = (int) (FunctGroupArray[species].speciesParams[need_update_id]);
			flagmother = (int) (FunctGroupArray[species].speciesParams[flagmother_id]);
			maxstock_id = (int) (FunctGroupArray[species].speciesParams[numstock_id]);
			sp_ddepend_move = (int) (FunctGroupArray[species].speciesParams[ddepend_move_id]);

			sp_active = Ecology_Sp_Active(bm, species, llogfp);

			/* ID stock recruits to enter - assume stock fidelity (i.e. add to adult stock
			 that spawned them */
			diff = bm->wcnz - bm->boxes[bm->current_box].nz;
			relk = bm->current_layer + diff;
			stock_id = Util_Get_Current_Stock_Index(bm, species, bm->current_box, relk);

			need_update = 0;
			need_matupdate = 0;
			need_recupdate = 0;
			/* If species in model and active then proceed */
			if (flagSP && sp_active) {
				EMBRYO[species].recruiting_now = 0;
				recruitSPsn = 0.0;
				recruitSPrn = 0.0;
				recruitSPden = 0.0;
				Ecology_Init_Spawn_Params(bm, species, maxstock_id, wclayer, llogfp);

				if (do_debug && (bm->which_check == species)) {
					fprintf(llogfp, "%s Spawn_Now = %f\n", FunctGroupArray[species].groupCode, EMBRYO[species].Spawn_Now[expect_id]);
				}

				/** Spawning **/
				sp_checkday = (int) (floor(EMBRYO[species].Spawn_Now[expect_id]));

				if (overall_checkday == sp_checkday) {
					TotSpawn = 0.0;

					/* External to model spawning */
					TotSpawn += Ecology_Do_External_Age_Structured_Spawning(bm, species, flagmother, do_debug, llogfp);

					/* Internal to model spawning */
					TotSpawn += Ecology_Do_Internal_Age_Structured_Spawning(bm, species, flagmother, do_debug, llogfp);

					/* Determine number of embryoes created */
					Ecology_Find_Embryoes(bm, species, stock_id, plankton, CHLa, TotSpawn, do_debug, llogfp);

					/* Now spawning is started turn the switch off (so any once off events not repeated) */
					EMBRYO[species].readytospawn = 0;

				} else {
					for (cohort = num_cohorts; cohort >= 0; cohort--) {
						IndSpawn[cohort] = 0;
					}
				}

				/* Reset spawning readiness - can't do it at the time due to multiple layer handling */
				if (overall_checkday == (sp_checkday + 1)) {
					EMBRYO[species].readytospawn = 2; // Reset so ready for next spawning event (now this one is done)

					/* Determine population spawning */
					Determine_Stock_Prop(bm, species, maxstock_id, 1, &amt, llogfp);

					/* Get base number of arrivals */
					temprec = Get_Recruits(bm, species, stock_id, plankton, TotSpawn, llogfp);

					/* Check for environmental effects */
					enviro_scalar = 1.0;
					enviro_scalar = Get_Enviro_Recruit_Forcing(bm, species, do_debug, llogfp);
					temprec *= enviro_scalar;

					/* Get vertical position in the water column */
					vertdistrib = Get_Vertical_Recruit_Position(species, wclayer, maxdeep, totaldeep);

					/* Check for final recruit distribution */
					Find_Final_Recruit_Distribtuion(bm, species, temprec, vertdistrib, wclayer, stock_id, do_debug, llogfp);
				}

				/** Do record keeping and diagostic tracking **/
				if (overall_checkday == (sp_checkday + 2)) {
					qid = EMBRYO[species].latest_in_queue;
					EMBRYO[species].Larvae[stock_id][qid] = totrecruit[species][stock_id];

					if (recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))) {
						/* Reset the helper indicator so don't keep getting "help" */
						recover_help[species][0] = 0;
					}

					if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
						Store_Recruitment_Diagnostics(bm, species, 0, llogfp);

						/* Shuffle Spawning Queue */
						for (nq = 1; nq < EMBRYO[species].num_in_yr; nq++) {
							EMBRYO[species].Spawn_Now[nq - 1] = EMBRYO[species].Spawn_Now[nq];
						}

						/* Update latest_in_queue */
						EMBRYO[species].latest_in_queue++;
					}
				}

				/******* Aging and Settlement of new young ******/
				lostden = 0.0;
				lostden_zero = 0.0;
				sp_checkday = (int) (floor(EMBRYO[species].Age_Now[expect_id]));

				if (do_debug && (bm->which_check == species)) {
					fprintf(llogfp, "Time: %e, box%d, %d, %s Age_Now: %f\n", bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode,
							EMBRYO[species].Age_Now[expect_id]);
				}

				/* Find any recruits settling in this timestep */
				recruitSPden = Get_Settlers(bm, species, wclayer, stock_id, do_debug, llogfp);

				/* Start aging */
				if (overall_checkday == sp_checkday) {
					Init_Aging_Arrays(bm, species, stock_id, maxstock_id, llogfp);

					/* Turn switch on to let groups age */
					shiftVERTON[species]++;

					if (bm->flagsenesce && (sp_AgeClassSize >= 1.0)) {
						/* If assuming senescence - not necessary if each age phase represents < 1 year */
						senesce_on = 1;
					} else {
						/* The oldest age group doesn't age up. */
						senesce_on = 0;
					}

					/* Iterate of cohorts and calculate number aging up */
					for (cohort = num_cohorts; cohort >= 0; cohort--) {

						if (!senesce_on && (cohort == num_cohorts)) {
							/* Skip to next cohort as oldest don't age away in this option */
							continue;
						}

						p_ageup = Get_Proportion_Aging(bm, species, cohort, do_debug, llogfp);

						/* Shift numbers lost - ones added done in aging update */
						shiftVERT[species][cohort][DEN_id] = (1.0 - p_ageup) * VERTinfo[species][cohort][DEN_id];
						dennow = p_ageup * VERTinfo[species][cohort][DEN_id];

						if (do_debug && (bm->which_check == species)) {
							fprintf(llogfp, "Time: %e, %s-%d shiftVERT[den]: %e, p_ageup: %e, VERTinfo[den]: %e (shiftVERTON: %d)\n", bm->dayt,
									FunctGroupArray[species].groupCode, cohort, shiftVERT[species][cohort][DEN_id], p_ageup, VERTinfo[species][cohort][DEN_id],
									shiftVERTON[species]);
						}

						/* Update numbers to age and local distribution */
						Update_Aging_Numbers(bm, species, cohort, stock_id, dennow, IndSpawn[cohort], do_debug, llogfp);

						/* Store numbers lost so can be used in calculate size after new recruits arrive */
						lostden = dennow;
						if (!cohort)
							lostden_zero = lostden;
						// Used to assume that as iterating down last lostden was for the youngest ageclass,
						// now storing it explicitly, just to be safe.

						/** Update Migration array **/
						Update_Migration_Array(bm, species, cohort, maxstock_id, p_ageup, do_debug, llogfp);

					}

					/* Set flag to indicate need age distribution update */
					need_update = 1;

					/* Set flag to indicate need to update general spatial distribution and
					 age-structured information due to aging */
					need_matupdate = 1;

					/* Shuffle Aging Queue */
					for (nq = 1; nq < EMBRYO[species].num_in_yr; nq++) {
						EMBRYO[species].Spawn_Now[nq - 1] = EMBRYO[species].Age_Now[nq];
					}

				}

				/* If first day that recruits arriving calculate new age distribution
				 (anticipating all future arrivals so working with static figures not
				 moving target - not 100% correct probably but much easier to deal with) */
				if (EMBRYO[species].recruiting_now) {
					Get_Latest_Additions(bm, wclayer, species, maxstock_id, stock_id, lostden_zero, need_update, do_debug, llogfp);
					/* Set flag to indicate need to update distributions due to recruitment */
					need_recupdate = 1;

					/* Set flag so know recruitment has been running sometime
					 so don't need to update age distribution */
					if ((bm->current_box == bm->last_box) && (!bm->current_layer))
						FunctGroupArray[species].speciesParams[firstrecday_id] = 0;

				}

				/* Update flags */
				FunctGroupArray[species].speciesParams[need_update_id] = need_update;
				FunctGroupArray[species].speciesParams[need_recupdate_id] = need_recupdate;
				FunctGroupArray[species].speciesParams[need_matupdate_id] = need_matupdate;

				/* Update sizes of smallest age class - calculate new sn and rn */
				cohort = 0;
				starting_num = VERTinfo[species][cohort][DEN_id] - lostden_zero; // lostden is due to aging up
				new_num = starting_num + recruitSPden + small_num;
				shiftVERT[species][cohort][SN_id] = (KWSR_sp * recruitSPden + VERTinfo[species][cohort][SN_id] * starting_num) / new_num;
				shiftVERT[species][cohort][RN_id] = (KWRR_sp * recruitSPden + (VERTinfo[species][cohort][RN_id] - IndSpawn[cohort]) * starting_num) / new_num;

				/**/
				if ((recruitSPden > 0) && do_debug && (bm->which_check == species)) {
					//fprintf(bm->logFile, "VERTinfo[species][cohort][DEN_id] = %e\n", VERTinfo[species][cohort][DEN_id]);

					fprintf(llogfp, "Time: %e, box%d %s shiftVERT-SN: %e, KWSR_sp: %e, recruitSPden: %e, VERTinfo-SN: %e, starting_num: %e, new_num: %e, lostden: %e\n",
							bm->dayt, bm->current_box, FunctGroupArray[species].groupCode, shiftVERT[species][cohort][SN_id], KWSR_sp, recruitSPden,
							VERTinfo[species][cohort][SN_id], starting_num, new_num, lostden);
				}

				/**/
				/* Debugging check of shifts and recruitment */
				if ((need_update || need_recupdate) && (do_debug && (species == bm->which_check)
						&& (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox))) {
					for (i = 0; i < FunctGroupArray[species].numCohorts; i++) {
						if (shiftVERT[species][i][DEN_id] > 0) {
							fprintf(llogfp, "day: %e, box: %d, layer %d, shiftDEN-%d %e\n", bm->dayt, bm->current_box, wclayer, i,
									shiftVERT[species][i][DEN_id]);
						}
					}
					if (recruitSPden > 0) {
						fprintf(llogfp, "recruitSPden: %e\n", recruitSPden);
					}
				}
				/**/

				/* Update local dPools */
				for (i = 0; i < FunctGroupArray[species].numCohorts; i++) {
					Update_Local_dPool(bm, species, i, IndSpawn[i], recruitSPden, localWCTracers, do_debug, llogfp);
				}

				/* Update age distributions - only do at end for typical group, but do it every box for site attached */
				if (bm->flagagestruct && need_update && (((bm->current_box == bm->last_box) && (!bm->current_layer))
						|| ((sp_ddepend_move == 1) && !bm->current_layer))) {
					if (species == bm->which_check)
						fprintf(llogfp, "Time: %e entering update\n", bm->dayt);

					Update_Age_Distrib(bm, species, stock_id, sp_ddepend_move, llogfp);
				}

				/* If no general aging but only new recruits still do update but of more limited extent (if general
				 aging occuring here too then skip this step as update already done */
				need_update = (int) (FunctGroupArray[species].speciesParams[need_update_id]);
				if (bm->flagagestruct && (need_update > -1) && need_recupdate && (((bm->current_box == bm->last_box) && !bm->current_layer)
						|| ((sp_ddepend_move == 1) && !bm->current_layer))) {
					Update_RecAge_Distrib(bm, species, stock_id, sp_ddepend_move, llogfp);
				}

			}
		}
	}

	return;
}

/*****************************************************************************************************************
 * Reproduction helper routines
 */

/**
 *	\brief Vertebrate reproductive subroutines - find spawn for age structured groups
 *
 *	@returns The amount (N) spawned by an individual
 */
double Ecology_Age_Structured_Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp) {
	double WforS, Wgt, Spwn, Wgtcheck;

	WforS = (1.0 + X_RS) * SN;
	Wgt = SN + RN;
	Spwn = FSP_SP * WforS - KSPA_SP;
	Wgtcheck = FSPB_SP * RN;
	if (Wgt < WforS)
		Spwn = Spwn - (WforS - Wgt);
	if (Spwn < 0.0)
		Spwn = 0.0;
	if (Wgtcheck > RN) {
		/* This was adopted from ERSEM way back when, it should never actually happen
		 as FSPB_SP <= 1 (or should be at any rate!!!!) */
		if (FSPB_SP != 0)
			Spwn = RN / FSPB_SP;
		else
			Spwn = RN;
	}

	return (Spwn);
}

/**
 *
 *	\brief Plankton in this sense represents the plankton groups that are really
 *  fish larvae or feed on by fish larvae
 *
 */
double Ecology_Get_PLankton(MSEBoxModel *bm, double *localWCTracers, FILE *llogfp) {
	double plankton = 0.0;

	for (int species = 0; species < bm->K_num_tot_sp; species++) {
		if (FunctGroupArray[species].speciesParams[flag_id] == TRUE) {
			/* Calculate the plankton value - only if an active group*/
			if (FunctGroupArray[species].groupType == LG_PHY || FunctGroupArray[species].groupType == LG_ZOO || FunctGroupArray[species].groupType == MED_ZOO
					|| FunctGroupArray[species].groupType == SM_ZOO) {
				plankton += localWCTracers[FunctGroupArray[species].totNTracers[0]];
			}
		}
	}

	return plankton;
}

/**
 *
 *  \brief Finding sp_active to see if spawning
 *
 */
int Ecology_Sp_Active(MSEBoxModel *bm, int species, FILE *llogfp) {
	int sp_active = (int) (FunctGroupArray[species].speciesParams[flagactive_id]);

	/* If species has no temporal preference then spawn and age update in day */
	if (sp_active == 2) {
		if (bm->flagday)
			sp_active = 1;
		else
			sp_active = 0;
	} else if ((sp_active == bm->flagday) || (bm->dt >= 86400.0)) {
		sp_active = 1;
	} else {
		sp_active = 0;
	}

	return sp_active;
}

/**
 *
 * \brief Initialising spawning related arrays
 *
 */
void Ecology_Init_Spawn_Params(MSEBoxModel *bm, int species, int maxstock_id, int wclayer, FILE *llogfp) {
	int i = 0, nq = 0;
	int not_finished = 0;
	int none_left = 1;
	int qid = EMBRYO[species].latest_in_queue;

	/* If no embryos there can be no recruits */
	shiftVERTON[species] = 0;
	for (i = 0; i < maxstock_id; i++) {
		if (EMBRYO[species].Larvae[i][expect_id] > 0.0) {
			none_left = 0;
			not_finished++;
		}
	}
	if (none_left) {
		EMBRYO[species].num_recruits[bm->current_box][wclayer][expect_id] = 0.0;
	}

	if (!not_finished) {
		/* If all settlers arrived then need to reset EndDay */
		EMBRYO[species].EndDay[expect_id] = bm->dayt - 1;
	}

	/* If settlers all done shuffle everything along and reset */
	if (bm->dayt > EMBRYO[species].EndDay[expect_id]) {
		for (nq = 0; nq < EMBRYO[species].num_in_queue; nq++) {
			EMBRYO[species].StartDay[nq - 1] = EMBRYO[species].StartDay[nq];
			EMBRYO[species].EndDay[nq - 1] = EMBRYO[species].EndDay[nq];
			EMBRYO[species].RecruitPeriod[nq - 1] = EMBRYO[species].RecruitPeriod[nq];
			for (i = 0; i < maxstock_id; i++) {
				EMBRYO[species].Larvae[i][nq - 1] = EMBRYO[species].Larvae[i][nq];
			}
			for (i = 0; i < bm->nbox; i++) {
				for (int k = 0; k < bm->wcnz; k++) {
					EMBRYO[species].num_recruits[i][k][nq - 1] = EMBRYO[species].num_recruits[i][k][nq];
				}
			}
		}
		/* Zero last entry in the queue */
		EMBRYO[species].StartDay[nq] = 0.0;
		EMBRYO[species].EndDay[nq] = 0.0;
		EMBRYO[species].RecruitPeriod[nq] = 1.0;
		for (i = 0; i < maxstock_id; i++) {
			EMBRYO[species].Larvae[i][nq] = 0.0;
		}
		for (i = 0; i < bm->nbox; i++) {
			for (int k = 0; k < bm->wcnz; k++) {
				EMBRYO[species].num_recruits[i][k][nq] = 0.0;
			}
		}

	}

	/* Reset larval values */
	if (bm->dayt == EMBRYO[species].Spawn_Now[expect_id] - 2.0) {
		if (EMBRYO[species].readytospawn > 1)
			EMBRYO[species].readytospawn = 1;
	}
	if (bm->dayt == EMBRYO[species].Spawn_Now[expect_id] - 1.0) {
		if (EMBRYO[species].readytospawn == 1) {
			for (i = 0; i < maxstock_id; i++) {
				EMBRYO[species].Larvae[i][qid] = 0.0;
				totrecruit[species][i] = 0.0;
			}
		}
	}
}

/**
 *
 * \brief External spawning (occurring by adults outside the model domain)
 *
 */
double Ecology_Do_External_Age_Structured_Spawning(MSEBoxModel *bm, int species, int flagmother, int do_debug, FILE *llogfp) {
	double KSPA_sp = FunctGroupArray[species].speciesParams[KSPA_id];
	double FSP_sp = FunctGroupArray[species].speciesParams[FSP_id];
	double Wgt = 0.0;
	double li = 0.0;
	double MigIndSpawn = 0.0;
	double TotSpawn = 0.0;
	double sp_spawn_start = 0.0;
	double sp_spawn_end = 0.0;
	int num_cohorts = FunctGroupArray[species].numCohorts - 1;
	int allowed_to_spawn = 0;
	int localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);

	/* If spawn outside model and in first dynamic box then add in spawning due to migrants */
	if ((localised_recruit == external_reprod) && ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer))) {
		for (int ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
			for (int cohort = num_cohorts; cohort >= 0; cohort--) {

				allowed_to_spawn = 1;

				sp_spawn_start = FunctGroupArray[species].SpawnNow[cohort];
				sp_spawn_end = FunctGroupArray[species].SpawnNow[cohort] + FunctGroupArray[species].speciesParams[spawn_period_id];
				;

				if ((bm->dayt >= sp_spawn_start) && (bm->dayt <= sp_spawn_end)) {
					allowed_to_spawn = 1;
				} else {
					allowed_to_spawn = 0;
				}

				if (!allowed_to_spawn) // If not big enough to spawn skip ahead
					continue;

				/* for those species with size-based age of maturity, check teh age class is big enough to spawn */
				Wgt = Migration[species][ij][cohort][SN_id] + Migration[species][ij][cohort][RN_id];
				li = Ecology_Get_Size(bm, species, Wgt);
				if (li < FunctGroupArray[species].speciesParams[min_li_mat_id]) {
					allowed_to_spawn = 0;
				}

				if (!allowed_to_spawn) // If not big enough to spawn skip ahead
					continue;

				MigIndSpawn = FunctGroupArray[species].scaled_FSPB[cohort] * Ecology_Age_Structured_Spawn(species, KSPA_sp, FSP_sp,
						Migration[species][ij][cohort][SN_id], Migration[species][ij][cohort][RN_id], FunctGroupArray[species].scaled_FSPB[cohort], llogfp);
				TotSpawn += MigIndSpawn * Migration[species][ij][cohort][DEN_id];
				Migration[species][ij][cohort][RN_id] -= MigIndSpawn;

				/* If semelparous reproduction */
				if (flagmother < 0)
					Migration[species][ij][cohort][DEN_id] *= (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]);
			}

			if (do_debug && (bm->which_check == species)) {
				fprintf(llogfp, "Time: %e, %s spawned (%e)\n", bm->dayt, FunctGroupArray[species].groupCode, TotSpawn);
			}
		}
	}

	return TotSpawn;
}

/**
 *
 * \brief External spawning (occurring by adults outside the model domain)
 *
 */
double Ecology_Do_Internal_Age_Structured_Spawning(MSEBoxModel *bm, int species, int flagmother, int do_debug, FILE *llogfp) {
	double KSPA_sp = FunctGroupArray[species].speciesParams[KSPA_id];
	double FSP_sp = FunctGroupArray[species].speciesParams[FSP_id];
	double Wgt = 0.0, li;
	double TotSpawn = 0.0;
	int allowed_to_spawn = 0;
	int num_cohorts = FunctGroupArray[species].numCohorts - 1;

	for (int cohort = num_cohorts; cohort >= 0; cohort--) {
		allowed_to_spawn = 1;

		/* for those species with size-based age of maturity, check teh age class is big enough to spawn */
		Wgt = VERTinfo[species][cohort][SN_id] + VERTinfo[species][cohort][RN_id];
		li = Ecology_Get_Size(bm, species, Wgt);
		if (li < FunctGroupArray[species].speciesParams[min_li_mat_id]) {
			allowed_to_spawn = 0;
		}

		if (!allowed_to_spawn) // If not big enough to spawn skip ahead
			continue;

		/* Animals in this box spawn */
		IndSpawn[cohort] = FunctGroupArray[species].scaled_FSPB[cohort] * Ecology_Age_Structured_Spawn(species, KSPA_sp, FSP_sp,
				VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id], FunctGroupArray[species].scaled_FSPB[cohort], llogfp);
		TotSpawn += IndSpawn[cohort] * VERTinfo[species][cohort][DEN_id];

		if (do_debug && (bm->which_check == species)) {
			fprintf(llogfp, "Time: %e, %s TotSpawn: %e, IndSpawn[%d]: %e, DEN: %e, FSPB: %e, SN: %e, RN: %e, FSP: %e, KSPA: %e\n", bm->dayt,
					FunctGroupArray[species].groupCode, TotSpawn, cohort, IndSpawn[cohort], VERTinfo[species][cohort][DEN_id],
					FunctGroupArray[species].scaled_FSPB[cohort], VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id], FSP_sp, KSPA_sp);
		}

		/* If semelparous reproduction */
		if (flagmother < 0) {
			/* In case need to do aging correct adult abundance directly */
			VERTinfo[species][cohort][DEN_id] *= (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]);

			/* If not at same time aging then need to update the shift values */
			shiftVERT[species][cohort][DEN_id] = (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]) * VERTinfo[species][cohort][DEN_id];
			shiftVERTON[species]++;
		}
	}

	return TotSpawn;
}

/**
 * \brief Update the EMBRYO array
 *
 */
void Ecology_Find_Embryoes(MSEBoxModel *bm, int species, int stock_id, double plankton, double CHLa, double TotSpawn, int do_debug, FILE *llogfp) {
	double KDENR_sp = KDENR[species][stock_id];
	double PP_sp = FunctGroupArray[species].speciesParams[PP_id];
	double sp_log_mult = FunctGroupArray[species].speciesParams[log_mult_id];
	int recruit_sp = (int) (FunctGroupArray[species].speciesParams[flagrecruit_id]);
	int tsrecruitid = (int) (FunctGroupArray[species].speciesParams[tsrecruit_id]);
	int qid = EMBRYO[species].latest_in_queue;

	switch (recruit_sp) {
	case no_recruit:
		quit("No such flagrecruit defined (i.e. value must be > 0)\n");
		break;
	case const_recruit: /* Fixed set of constants */
		if (EMBRYO[species].readytospawn == 1)
			EMBRYO[species].Larvae[stock_id][qid] = KDENR_sp;
		break;
	case chl_recruit: /* Proportional to primary productivity */
		EMBRYO[species].Larvae[stock_id][qid] += recSTOCK[species][stock_id] * PP_sp * bm->cell_vol * (CHLa / ref_chl);
		break;
	case rand_recruit: /* Random - follows lognormal */
		if (EMBRYO[species].readytospawn == 1)
			EMBRYO[species].Larvae[stock_id][qid] = recSTOCK[species][stock_id] * sp_log_mult * Util_Logx_Result(-lognorm_mu, lognorm_sigma);
		break;
	case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
		EMBRYO[species].Larvae[stock_id][qid] += recSTOCK[species][stock_id] * PP_sp * plankton / ref_chl;
		break;
	case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship - so uses
	 spawn calculated above */
	case BevHolt_rand_recruit: /* Spawn is based on Beverton Holt with lognormal variation and
	 dependence on plankton levels  - so uses spawn calculated above */
	case recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
	 spawn calculated above */
	case force_recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
	 spawn calculated above */
	case Ricker_recruit: /* Ricker - so uses    spawn calculated above */
	case SSB_BevHolt_recruit:/* Standard Beverton Holt */
	case linear_recruit:/* Pupping or calving linearly dependent on maternal condition */
		EMBRYO[species].Larvae[stock_id][qid] += TotSpawn;
		break;
	case fixed_linear_recruit:/* Pupping or calving a fixed number per adult spawning */
		for (int cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
			EMBRYO[species].Larvae[stock_id][qid] += recSTOCK[species][stock_id] * KDENR_sp * FunctGroupArray[species].scaled_FSPB[cohort]
					* VERTinfo[species][cohort][DEN_id];
		}
		break;
	case ts_recruit:/* Read in timeseries of recruitment */
		if (EMBRYO[species].readytospawn == 1) {
			EMBRYO[species].Larvae[stock_id][qid] = tsEval(bm->tsRecruit, tsrecruitid, bm->t);
		}
		break;
	default:
		quit("No such flagrecruit defined for vertebrates (i.e. value must be between 1 ands 10 at present)\n");
		break;
	}

	if (do_debug && (bm->which_check == species)) {
		fprintf(llogfp, "species %s, case: %d, Larvae[%d][%d]: %e, totspawn: %e\n", FunctGroupArray[species].groupCode, recruit_sp, species, stock_id,
				EMBRYO[species].Larvae[stock_id][qid], TotSpawn);
	}
}

/**
 * \brief Find the number of recruits
 *
 */
double Get_Recruits(MSEBoxModel *bm, int species, int stock_id, double plankton, double TotSpawn, FILE *llogfp) {
	double step1, step2;
	double temprec = 0.0;
	double BHalpha_sp = FunctGroupArray[species].speciesParams[BHalpha_id];
	double BHbeta_sp = FunctGroupArray[species].speciesParams[BHbeta_id];
	double Ralpha_sp = FunctGroupArray[species].speciesParams[Ralpha_id];
	double Rbeta_sp = FunctGroupArray[species].speciesParams[Rbeta_id];
	double recover_mult_sp = FunctGroupArray[species].speciesParams[recover_mult_id];
	double recover_start_sp = FunctGroupArray[species].speciesParams[recover_start_id];
	int recruit_sp = (int) (FunctGroupArray[species].speciesParams[flagrecruit_id]);
	int qid = EMBRYO[species].latest_in_queue;

	switch (recruit_sp) {
	case no_recruit:
		quit("No such flagrecruit defined (i.e. value must be > 0)\n");
		break;
	case const_recruit: /* Fixed set of constants */
	case chl_recruit: /* Proportional to primary productivity */
	case rand_recruit: /* Random - follows lognormal */
	case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
	case linear_recruit:/* Pupping or calving linearly dependent on maternal condition */
	case fixed_linear_recruit:/* Pupping or calving a fixed number per adult spawning */
	case ts_recruit:/* Read in timeseries of recruitment */
		temprec = EMBRYO[species].Larvae[stock_id][qid];
		break;
	case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship */
		temprec = (recSTOCK[species][stock_id] * BHalpha_sp * EMBRYO[species].Larvae[stock_id][qid] / (BHbeta_sp + bm->totfishpop[species]
				* stock_prop[species][stock_id]));
		break;
	case BevHolt_rand_recruit: /* Spawn is based on Beverton Holt with lognormal variation and
	 dependence on plankton levels */
		step1 = Util_Logx_Result(-lognorm_mu, lognorm_sigma);
		step2 = (recSTOCK[species][stock_id] * BHalpha_sp * EMBRYO[species].Larvae[stock_id][qid] / (BHbeta_sp + bm->totfishpop[species]
				* stock_prop[species][stock_id])) * (plankton / ref_chl);
		temprec = step2 * step1;
		break;
	case recover_recruit: /* Spawn is allowed a recovery encouraging boost of recruits
	 after "recovery_span" years of depressed stock levels */
		temprec = (recSTOCK[species][stock_id] * BHalpha_sp * EMBRYO[species].Larvae[stock_id][qid] / (BHbeta_sp + bm->totfishpop[species]
				* stock_prop[species][stock_id]));

		if (recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))) {
			temprec *= recover_mult_sp;
			if (recover_help[species][1]) {
				fprintf(llogfp, "Time: %e, species %s has had a recovery event (temprec = %e)\n", bm->dayt, FunctGroupArray[species].groupCode, temprec);
				recover_help[species][1] = 0;
			}
		}
		break;
	case force_recover_recruit: /* Spawn has a pre-specified recovery encouraging boost of recruits */
		temprec = (recSTOCK[species][stock_id] * BHalpha_sp * EMBRYO[species].Larvae[stock_id][qid] / (BHbeta_sp + bm->totfishpop[species]
				* stock_prop[species][stock_id]));

		if ((bm->dayt >= recover_start_sp) && (bm->dayt <= (recover_start_sp + recover_subseq))) {
			temprec *= recover_mult_sp;
			fprintf(llogfp, "Time: %e, species %s has had a prescribed recovery event (temprec = %e)\n", bm->dayt, FunctGroupArray[species].groupCode, temprec);
		}
		break;
	case Ricker_recruit: /* Ricker */
		temprec = bm->totfishpop[species] * stock_prop[species][stock_id] * exp(recSTOCK[species][stock_id] * Ralpha_sp * (1.0 - bm->totfishpop[species]
				* stock_prop[species][stock_id] / Rbeta_sp));
		break;
	case SSB_BevHolt_recruit: /* Standard Beverton-Holt stock-recruit relationship */
		temprec = (recSTOCK[species][stock_id] * BHalpha_sp * bm->totfishpop[species] * stock_prop[species][stock_id] / (BHbeta_sp + bm->totfishpop[species]
				* stock_prop[species][stock_id]));
		break;
	default:
		quit("No such flagrecruit defined for vertebrates (%d) - value must be between 0 and 10 currently\n", recruit_sp);
		break;
	}
	return temprec;
}

/**
 * \brief Apply any environmental forcing or conditioning to the recruitment
 *
 */
double Get_Enviro_Recruit_Forcing(MSEBoxModel *bm, int species, int do_debug, FILE *llogfp) {
	int sensitive_sp = (int) (FunctGroupArray[species].speciesParams[flagsensitive_id]);
	int sp_q10eff = (int) (FunctGroupArray[species].speciesParams[flagq10eff_id]);
	int envforceid = (int) (FunctGroupArray[species].speciesParams[envforce_id]);
	double min_spawntemp_sp = FunctGroupArray[species].speciesParams[min_spawn_temp_id];
	double max_spawntemp_sp = FunctGroupArray[species].speciesParams[max_spawn_temp_id];
	double min_spawnsalt_sp = FunctGroupArray[species].speciesParams[min_spawn_salt_id];
	double max_spawnsalt_sp = FunctGroupArray[species].speciesParams[max_spawn_salt_id];
	double min_spawnpH_sp = FunctGroupArray[species].speciesParams[min_spawn_pH_id];
	double max_spawnpH_sp = FunctGroupArray[species].speciesParams[max_spawn_pH_id];
	double enviro_force = 1.0;
	double enviro_scalar = 1.0;

	/* Temperature effects */
	if (sensitive_sp) {
		if (sp_q10eff == 1) {
			enviro_scalar *= FunctGroupArray[species].Tcorr;
		} else if (sp_q10eff == 2) {
			enviro_scalar /= FunctGroupArray[species].Tcorr;
		}

		if (H2Otemp < min_spawntemp_sp)
			enviro_scalar *= 0.0;
		else if (H2Otemp > max_spawntemp_sp)
			enviro_scalar *= 0.0;

		/* Salinity effects */
		enviro_scalar *= FunctGroupArray[species].Scorr;

		if ( current_SALT < min_spawnsalt_sp)
			enviro_scalar *= 0.0;
		else if ( current_SALT > max_spawnsalt_sp)
			enviro_scalar *= 0.0;

		/* pH effects */
		enviro_scalar *= FunctGroupArray[species].pHcorr;

		if ( current_PH < min_spawnpH_sp)
			enviro_scalar *= 0.0;
		else if ( current_PH > max_spawnpH_sp)
			enviro_scalar *= 0.0;
	}

	/* Environmental forcing */
	if (bm->flagtsforcerecruit) {
		enviro_force = tsEval(bm->env_force, envforceid, bm->t);
		enviro_scalar *= enviro_force;

		if (do_debug && (bm->which_check == species)) {
			fprintf(llogfp, "Time: %e, box%d-%d, species %s, enviro_force: %e\n", bm->dayt, bm->current_box, bm->current_layer,
					FunctGroupArray[species].groupCode, enviro_force);
		}
	}

	return enviro_scalar;
}

/**
 * \brief Get final distribution of recruits across horizontal boxes and vertical layers (taking into account local recruitment)
 */
void Find_Final_Recruit_Distribtuion(MSEBoxModel *bm, int species, double temprec, double vertdistrib, int wclayer, int stock_id, int do_debug, FILE *llogfp) {
	int recruit_outside = 0, check_now = 0;
	int qid = EMBRYO[species].latest_in_queue;
	int localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
	double thisday = EMBRYO[species].Spawn_Now[expect_id];

	if (do_debug && (bm->which_check == species)) {
		fprintf(
				llogfp,
				"Time: %e, box%d-%d, species %s, case: %d, temprec: %e, vertdistrib: %e, recruit_hdistrib[%d][%s]: %e, localised_recruit: %d (EMBRYO[%s][%d]: %e)\n",
				bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode, localised_recruit, temprec, vertdistrib, bm->current_box,
				FunctGroupArray[species].groupCode, bm->recruit_hdistrib[bm->current_box][species], localised_recruit, FunctGroupArray[species].groupCode,
				stock_id, EMBRYO[species].Larvae[stock_id][qid]);
	}

	switch (localised_recruit) {
	case independent_recruit_distrib:
	case at_parent_location:
		/* If recruitment occurs within the model domain, assign final values
		 - checks to make sure distributions don't lead to artifical reseeding are
		 done on model initialisation on whenever the're reset (e.g. by movement, if
		 have localised recruitment) */
		EMBRYO[species].num_recruits[bm->current_box][wclayer][qid] = temprec * vertdistrib * bm->recruit_hdistrib[bm->current_box][species];
		totrecruit[species][stock_id] += EMBRYO[species].num_recruits[bm->current_box][wclayer][qid];
		break;
	case external_reprod:
		if ((thisday / 365.0) < 1.0)
			check_now = (int) (floor(thisday + 0.5));
		else
			check_now = (int) (floor((thisday / 365.0 - floor(thisday / 365.0)) * 365.0 + 0.5));

		if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
			/* If recruit outside model area and in first dynamic box then update
			 the Migration array */
			for (int ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
				recruit_outside = 0;
				for (int pid = 0; pid < adult_id + 1; pid++) {
					/* Migrate away and back within same calendar year */
					if ((MigrateBack[ij][pid][species] >= check_now) && (MigrateAway[ij][pid][species] <= check_now)) {
						recruit_outside = 1;
					}
					/* Migrate away one year and return the next */
					if ((MigrateAway[ij][pid][species] > MigrateBack[ij][pid][species]) && (MigrateBack[ij][pid][species] >= check_now)) {
						recruit_outside = 1;
					}
				}
				if (recruit_outside) {
					Migration[species][ij][0][DEN_id] += temprec;
					MIGrecruit[species][ij] = temprec;

					fprintf(llogfp, "Time: %e, %s had %e recruits arrive in Migration array\n", bm->dayt, FunctGroupArray[species].groupCode, temprec);

				} else
					MIGrecruit[species][ij] = 0;
			}
			totrecruit[species][stock_id] = 0.0;
		}
		break;
	case larval_dispersal:
		EMBRYO[species].num_recruits[bm->current_box][wclayer][qid] = temprec * vertdistrib * bm->larvaldistrib[bm->current_box][species];
		totrecruit[species][stock_id] += EMBRYO[species].num_recruits[bm->current_box][wclayer][qid];

		fprintf(llogfp, "species %s: totrecruit[%d][%d]: %e\n", FunctGroupArray[species].groupCode, species, stock_id, totrecruit[species][stock_id]);

		/* Takes larvae and distributes based on read in time series of distributions (updated in physical library)
		 num_recruits[bm->current_box][wclayer][species] = temprec * bm->larvaldistrib[bm->current_box][wclayer][d]

		 where temprec = totspawn * array_survivourship (conditioned on plankton and time in watercolumn to get from site A to B)
		 and larvaldistrib is proportion of spawn starting at site A that reaches site B after recruit period of time

		 For expanded case of larval_dispersal don't sum over layers and boxes to get temprec,
		 do num_recruits iterative allocation at time calc TotSpawn

		 May also want to include super expanded case where have Larvae as life history stage
		 and explicitly consider mortality and growth at each time step (so predation and
		 temperature dependent mortality explicitly represented)

		 totrecruit[species][stock_id] += num_recruits[bm->current_box][wclayer][species];
		 */
		break;
	default:
		quit("No such flaglocalrecruit defined for vertebrates (%d) - value must be between 0 and 3 currently\n", localised_recruit);
		break;
	}

	if (do_debug && (bm->which_check == species)) {
		fprintf(llogfp, "species %s: totrecruit[%d][%d]: %e\n", FunctGroupArray[species].groupCode, species, stock_id, totrecruit[species][stock_id]);
	}

}

/*
 * \brief Helper routine to determines vertical position in the water column
 *
 */

double Get_Vertical_Recruit_Position(int species, int wclayer, int maxdeep, int totaldeep) {
	double sumnzj1, sumnzj2;
	int layerk, diffdeep;
	int flagdem = (int) (FunctGroupArray[species].speciesParams[flagdem_id]);

	double vertdistrib = 1.0;

	/* If considering a vertebrate group in an area that is too shallow to have
	 all the water column layers present rescale */
	if (totaldeep < maxdeep) {
		diffdeep = maxdeep - totaldeep;
		sumnzj1 = 0.0;
		sumnzj2 = 0.0;
		for (int k = 0; k < totaldeep; k++) {
			layerk = k + diffdeep;
			sumnzj1 += recruit_vdistrib[layerk][species];
			sumnzj2 += recruit_vdistrib[k][species];
		}
		if (sumnzj1 < sumnzj2) {
			vertdistrib = recruit_vdistrib[wclayer][species] / sumnzj2;
		} else if (!sumnzj1) {
			if (flagdem && (wclayer == 0)) {
				/* If demersal and on the bottom */
				vertdistrib = 1;
			} else if (!flagdem && (wclayer == totaldeep - 1)) {
				/* If pelagic and at the surface */
				vertdistrib = 1;
			} else
				vertdistrib = 0;
		} else {
			layerk = wclayer + diffdeep;
			vertdistrib = recruit_vdistrib[layerk][species] / sumnzj1;
		}
	} else
		vertdistrib = recruit_vdistrib[wclayer][species];

	return vertdistrib;
}

/**
 * \brief Store diagnostics to do with recruitment or estimating natural mortality
 *
 */
void Store_Recruitment_Diagnostics(MSEBoxModel *bm, int species, int use_aggregate, FILE *llogfp) {
	int pred = 0;
	int cohort, maxstock, k;
	int qid = EMBRYO[species].latest_in_queue;
	int maxstock_id = (int) (FunctGroupArray[species].speciesParams[numstock_id]);
	double yoysum = 0.0;
	double KWSR_sp = FunctGroupArray[species].speciesParams[KWSR_id];
	double KWRR_sp = FunctGroupArray[species].speciesParams[KWRR_id];

	/* yoy = young of the year */
	for (int i = 0; i < maxstock_id; i++) {
		yoysum += EMBRYO[species].Larvae[i][qid];
		if (use_aggregate) {
			// Do nothing its stored already
		} else {
			tot_yoy[species][i] = EMBRYO[species].Larvae[i][qid];
			bm->calcTrackedMort[species][0][i][start_id] = EMBRYO[species].Larvae[i][qid];

		}
	}

	fprintf(llogfp, "At %e species %s has %e YOY (biom = %e) which should arrive %f to %f\n", bm->dayt, FunctGroupArray[species].groupCode, yoysum, yoysum
			* (KWRR_sp + KWSR_sp) * bm->X_CN * mg_2_tonne, EMBRYO[species].StartDay[qid], EMBRYO[species].EndDay[qid]);

	/* Update numbers to use for per pred calculations -- TODO Fix this so recognises existence of a queue */
	bm->calcNstartPerPred[species][hist_id] = bm->calcNstartPerPred[species][expect_id];
	bm->calcNstartPerPred[species][expect_id] = yoysum;
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		bm->calcMnumPerPred[species][pred][hist_id] = bm->calcMnumPerPred[species][pred][expect_id];
		bm->calcMnumPerPred[species][pred][expect_id] = 0;
	}

	/* Update the linear mortality, quad mortality and mortality due to explict birds and mammals */
	bm->calcMLinearMort[species][hist_id] = bm->calcMLinearMort[species][expect_id];
	bm->calcMLinearMort[species][expect_id] = 0;

	bm->calcMQuadMort[species][hist_id] = bm->calcMQuadMort[species][expect_id];
	bm->calcMQuadMort[species][expect_id] = 0;

	bm->calcMPredMort[species][hist_id] = bm->calcMPredMort[species][expect_id];
	bm->calcMPredMort[species][expect_id] = 0;

	FunctGroupArray[species].speciesParams[calcPerPredupdate_date_id] = bm->TofY;

	/* Update Pseudo assessment estimates */
	int fished_chrt = (int) (FunctGroupArray[species].speciesParams[Age95pcntV_id]);
	if (fished_chrt < (FunctGroupArray[species].numCohorts / 2))
		fished_chrt = (FunctGroupArray[species].numCohorts / 2);

	/* If the fished cohort for this group is the first cohort then we want to
	 * count the young of year (yoy) as the start numbers
	 * Don't think this can ever happen due to check above!
	 */

	if (fished_chrt == 0) {
		/* Store last year's records in case they're needed in the assessment */
		bm->calcMnum[species][hist_id] = bm->calcMnum[species][expect_id];
		bm->calcFnum[species][hist_id] = bm->calcFnum[species][expect_id];
		bm->calcNstart[species][hist_id] = bm->calcNstart[species][expect_id];
		FunctGroupArray[species].speciesParams[calcupdate_date_id] = bm->TofY;

		/* Initialise mortality trackers for pseudo assessment */
		bm->calcMnum[species][expect_id] = 0;
		bm->calcFnum[species][expect_id] = 0;

		for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
			bm->calcMnumPerPred[species][pred][hist_id] = bm->calcMnumPerPred[species][pred][expect_id];
			bm->calcMnumPerPred[species][pred][expect_id] = 0;
		}

		/* Set starting cohort size for pseduo assessment */
		bm->calcNstart[species][expect_id] = yoysum;

		fprintf(llogfp, "%s set startN to %e\n", FunctGroupArray[species].groupCode, yoysum);
	}
}

/**
 * \brief Get any settlers coming in on the day
 *
 * Note: expect_id is the zeroth entry in the array, so top of the queue
 */
double Get_Settlers(MSEBoxModel *bm, int species, int wclayer, int stock_id, int do_debug, FILE *llogfp) {
	double recruitSPden = 0.0, Dayj = 0.0;
	double temprec = 1.0;
	double step1 = 0.0;

	/* If recruit within the same year do so now */
	if (do_debug && (bm->which_check == species)) {
		fprintf(llogfp, "Time: %e, %s startday: %f, endday: %f\n", bm->dayt, FunctGroupArray[species].groupCode, EMBRYO[species].StartDay[expect_id],
				EMBRYO[species].EndDay[expect_id]);
	}
	if ((bm->dayt >= EMBRYO[species].StartDay[expect_id]) && (bm->dayt < EMBRYO[species].EndDay[expect_id])) {
		Dayj = bm->dayt - EMBRYO[species].StartDay[expect_id];
		/* Flat recruitment distribution through recruitment period */
		if (flagtrecruitdistrib) {
			recruitSPden = EMBRYO[species].num_recruits[bm->current_box][wclayer][expect_id] / EMBRYO[species].RecruitPeriod[expect_id];
			temprec = 1.0;
		} else {
			/* Humped recruitment distribution through recruitment period */
			step1 = Dayj / EMBRYO[species].RecruitPeriod[expect_id];
			temprec = Util_Lognorm_Distrib(rec_m, rec_sigma, step1);
			recruitSPden = EMBRYO[species].num_recruits[bm->current_box][wclayer][expect_id] * temprec;
		}

		/* Update numbers of recruits yet to settle */
		if (recruitSPden > 0) {
			EMBRYO[species].Larvae[expect_id][stock_id] -= recruitSPden;
		}

		if (do_debug && (bm->which_check == species)) {
			fprintf(llogfp, "Time: %e, %s nowrap recruitSPden: %e, num_recruits%d-%d: %e, temprec: %e, RecruitPeriod: %e\n", bm->dayt,
					FunctGroupArray[species].groupCode, recruitSPden, bm->current_box, wclayer,
					EMBRYO[species].num_recruits[bm->current_box][wclayer][expect_id], temprec, EMBRYO[species].RecruitPeriod[expect_id]);
		}

		if (EMBRYO[species].Larvae[expect_id][stock_id] < 0.0) {
			/** Reset EMBRYO information **/
			EMBRYO[species].Larvae[expect_id][stock_id] = 0.0;
		}

		if (FunctGroupArray[species].speciesParams[firstrecday_id])
			EMBRYO[species].recruiting_now = 1;
	} else {
		FunctGroupArray[species].speciesParams[firstrecday_id] = 1;
	}

	return recruitSPden;

}

/****************************************************************************************************************************
 Age related helper routines
 */

/**
 * \brief Initialising age related arrays
 *
 */
void Init_Aging_Arrays(MSEBoxModel *bm, int species, int stock_id, int maxstock_id, FILE *llogfp) {
	int cohort, i, nc;
	int sp_ddepend_move = (int) (FunctGroupArray[species].speciesParams[ddepend_move_id]);
	int sp_AgeClassSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];

	/* Initialise aging arrays - once if no site attachment, per box if there is site_attachment */
	if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
		for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
			for (i = 0; i < maxstock_id; i++) {
				if (FunctGroupArray[species].groupAgeType == AGE_STRUCTURED) {
					FunctGroupArray[species].agingVERT[cohort][i][DEN_id] = 0.0;
					FunctGroupArray[species].agingVERT[cohort][i][SN_id] = 0.0;
					FunctGroupArray[species].agingVERT[cohort][i][RN_id] = 0.0;
				}
				if (sp_ddepend_move != 1) {
					for (nc = 0; nc < sp_AgeClassSize; nc++) {
						bm->tempPopRatio[i][species][cohort][nc] = 0.0;
					}
				}
			}
			bm->agingMIG[species][cohort] = 0.0;
		}

		/* Prepare for update of age distributions */
		if (bm->flagagestruct) {
			Prepare_Age_Distrib(bm, species, llogfp);
		}
	}

	if ((sp_ddepend_move == 1) && (bm->current_layer == bm->boxes[bm->current_box].nz - 1)) {
		for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
			for (nc = 0; nc < sp_AgeClassSize; nc++) {
				bm->tempPopRatio[stock_id][species][cohort][nc] = 0.0;
			}
		}
	}
}

/**
 *	\brief Check for spawning groups - so can set spawn_now_id, which has feeding
 *	and fishing implications due to changed behaviour during spawning period
 *	and spawning season closures
 *
 */
void Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp) {
	int sp_spawn_now = 0;
	double sp_spawn_period, sp_spawn_start, sp_spawn_end;

	sp_spawn_now = FALSE;

	for (int sp = 0; sp < bm->K_num_tot_sp; sp++) {

		sp_spawn_period = FunctGroupArray[sp].speciesParams[spawn_period_id];
		sp_spawn_now = 0;

		switch (FunctGroupArray[sp].groupAgeType) {
		case AGE_STRUCTURED: /* Was vertebrates */
		case AGE_STRUCTURED_BIOMASS:
			for (int cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
				sp_spawn_start = FunctGroupArray[sp].SpawnNow[cohort];
				sp_spawn_end = sp_spawn_start + sp_spawn_period;

				if ((bm->dayt >= sp_spawn_start) && (bm->dayt <= sp_spawn_end)) {
					sp_spawn_now = 1;
					FunctGroupArray[sp].SpawningNow[cohort] = 1;
				} else
					FunctGroupArray[sp].SpawningNow[cohort] = 0;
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

/**
 * \brief Get the proportion of the age class aging into the next age class
 * For groups where teh age class represents > 1 year then this need not be = 1.0
 */
double Get_Proportion_Aging(MSEBoxModel *bm, int species, int cohort, int do_debug, FILE *llogfp) {
	int i = 0;
	double p_ageup = 1.0;
	double sp_AgeSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];

	/* Proportion to age on, uniform distribution case */
	if (!bm->flagagestruct) {
		p_ageup = 1.0 / sp_AgeSize;
		if (p_ageup > 1.0)
			p_ageup = 1.0;
	} else {
		/* If non-homogeneous distribution, determine proportion to age-up */
		i = (int) (sp_AgeSize - 1);
		if (i < 0)
			i = 0;
		p_ageup = FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i];

		if (do_debug && (bm->which_check == species)) {
			fprintf(bm->logFile, "FunctGroupArray[%d].boxPopRatio[%d][%d][%d][%d] = %e\n", species, bm->current_box, bm->current_layer, cohort, i,
					FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i]);
		}

		if (p_ageup < 0) {
			fprintf(llogfp, "p_ageup: %e, sp: %s, cohort: %d, i: %d is NEGATIVE?! (boxPopRatio: %e)\n", p_ageup, FunctGroupArray[species].groupCode, cohort, i,
					FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i]);
			quit("p_ageup: %e, sp: %s, cohort: %d, i: %d is NEGATIVE?!  (boxPopRatio: %e)\n", p_ageup, FunctGroupArray[species].groupCode, cohort, i,
					FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i]);
		}
	}

	return p_ageup;
}

/**
 * \brief Updating numbers of aging up through age classes. Also updating teh local distributions
 *
 */
void Update_Aging_Numbers(MSEBoxModel *bm, int species, int cohort, int stock_id, double dennow, double Spawned_Matter, int do_debug, FILE *llogfp) {
	int num_cohorts = FunctGroupArray[species].numCohorts - 1;
	int sp_AgeClassSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];

	if (bm->flagagestruct) {
		/* If non-homogeneous distribution, update local distribution
		 - youngest group (i=0) already zeroed */
		for (int i = (int) (sp_AgeClassSize - 1); i > 0; i--) {
			bm->tempPopRatio[stock_id][species][cohort][i] += VERTinfo[species][cohort][DEN_id]
					* FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i - 1];
		}
		if (cohort < num_cohorts) {
			bm->tempPopRatio[stock_id][species][cohort + 1][0] += dennow;
		}

	}

	/* Store numbers and sizes to carry over in aging updating of stocks */
	if (cohort < num_cohorts) {
		FunctGroupArray[species].agingVERT[cohort + 1][stock_id][SN_id] += VERTinfo[species][cohort][SN_id] * dennow;
		FunctGroupArray[species].agingVERT[cohort + 1][stock_id][RN_id] += (VERTinfo[species][cohort][RN_id] - Spawned_Matter) * dennow;
		FunctGroupArray[species].agingVERT[cohort + 1][stock_id][DEN_id] += dennow;

		if (do_debug && (bm->which_check == species)) {
			fprintf(llogfp, "Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n", bm->dayt, FunctGroupArray[species].groupCode,
					cohort + 1, stock_id, FunctGroupArray[species].agingVERT[cohort + 1][stock_id][DEN_id],
					FunctGroupArray[species].agingVERT[cohort + 1][stock_id][SN_id], FunctGroupArray[species].agingVERT[cohort + 1][stock_id][RN_id]);
		}
	}

}

/**
 * \brief Update Migration array for aging
 *
 */
void Update_Migration_Array(MSEBoxModel *bm, int species, int cohort, int maxstock_id, double p_ageup, int do_debug, FILE *llogfp) {
	int ij = 0, pid = 0, ok_to_go_on = 0, juv_mig_status = 0, adult_mig_status = 0, update_as_normal = 0, migstock_id = 0;
	double mignum, mignum_actual;
	double mxs = (double)(maxstock_id);
	int spmigrate = (int) (FunctGroupArray[species].speciesParams[num_migrate_id]);
	int num_cohorts = FunctGroupArray[species].numCohorts - 1;
	int age_mat = (int) (FunctGroupArray[species].speciesParams[age_mat_id]);

	if (spmigrate && (bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
		for (ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
			if (cohort < num_cohorts) {
				mignum = p_ageup * Migration[species][ij][cohort][DEN_id];

				/* If nothing aging don't bother with the rest of the calculations */
				if (!mignum)
					continue;

				/* See if even migrating at present */
				if (cohort < age_mat)
					pid = 0;
				else
					pid = 1;

				if ((MigrateIO[species][pid][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][pid][species]) && (bm->TofY <= (MigrateBack[ij][pid][species]
						+ MigrateIO[species][pid][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
					ok_to_go_on = 1;
				} else
					ok_to_go_on = 0;

				if (!ok_to_go_on)
					continue;

				if ((cohort < age_mat) && ((cohort + 1) >= age_mat)) {
					/* Juvenile migration status (currently outside model domain?) */
					if ((MigrateIO[species][juv_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][juv_id][species]) && (bm->TofY
							<= (MigrateBack[ij][juv_id][species] + MigrateIO[species][juv_id][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
						juv_mig_status = 1;
					} else
						juv_mig_status = 0;

					/* Adult migration status (currently outside model domain?) */
					if ((MigrateIO[species][adult_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][adult_id][species]) && (bm->TofY
							<= (MigrateBack[ij][adult_id][species] + MigrateIO[species][adult_id][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
						adult_mig_status = 1;
					} else
						adult_mig_status = 0;

					if ((!juv_mig_status && !adult_mig_status) || (juv_mig_status && adult_mig_status)) {
						/* If both adults and juveniles away then update as normal */
						update_as_normal = 1;
					} else if (juv_mig_status && !adult_mig_status) {
						/* If juveniles away and adults not then add to agingVERT */
						update_as_normal = 0;
					} else {
						/* If adults away and juveniles not then use code in Ecology_Update_Vertebrate_Cohorts() */
						update_as_normal = -1;
					}
				} else {
					/* Both this cohort and the next are in the same migration state pattern
					 - i.e. both present or both away as both juvenile or both adult */
					update_as_normal = 1;
				}

				if (do_debug && (bm->which_check == species)) {
					fprintf(llogfp, "Time: %e, %s has update_as_normal (chrt %d to %d) = %d\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, cohort
							+ 1, update_as_normal);
				}

				if (update_as_normal > 0) {
					/* Both in same state */
					/* Age up migrants - adjusting their average sizes */
					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s-%d Migration%d oldDEN = %e (oldMigSN: %e, oldMigRN: %e), addDEN: %e (addMigSN: %e, addMigRN: %e)\n",
								bm->dayt, FunctGroupArray[species].groupCode, cohort + 1, ij, Migration[species][ij][cohort + 1][DEN_id],
								Migration[species][ij][cohort + 1][SN_id], Migration[species][ij][cohort + 1][RN_id], mignum, Migration[species][ij][cohort][SN_id],
								Migration[species][ij][cohort][RN_id]);
					}

					Migration[species][ij][cohort + 1][SN_id] = (Migration[species][ij][cohort + 1][SN_id] * Migration[species][ij][cohort + 1][DEN_id] + mignum
							* Migration[species][ij][cohort][SN_id]) / (Migration[species][ij][cohort + 1][DEN_id] + mignum + small_num);
					Migration[species][ij][cohort + 1][RN_id] = (Migration[species][ij][cohort + 1][RN_id] * Migration[species][ij][cohort + 1][DEN_id] + mignum
							* Migration[species][ij][cohort][RN_id]) / (Migration[species][ij][cohort + 1][DEN_id] + mignum + small_num);

					Migration[species][ij][cohort + 1][DEN_id] += mignum; // Going to...

					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s-%d Migration%d DEN = %e (MigSN: %e, MigRN: %e)\n", bm->dayt, FunctGroupArray[species].groupCode, cohort
								+ 1, ij, mignum, Migration[species][ij][cohort + 1][SN_id], Migration[species][ij][cohort + 1][RN_id]);
					}

					/* Store numbers aging so can update age distribution */
					bm->agingMIG[species][cohort + 1] += mignum;
				} else if (!update_as_normal) {
					/* Juveniles away and adults not */
					/* Split across stocks - Going too... */
					migstock_id = (int) (MigrateIO[species][pid][ij][returnstock_id]) - 1;
					if (migstock_id < 0) {
						/* Homogeneously spread across stocks */
						for (int mxk = 0; mxk < maxstock_id; mxk++) {
							mignum_actual = (mignum / mxs);
							FunctGroupArray[species].agingVERT[cohort + 1][mxk][DEN_id] += mignum_actual;
							FunctGroupArray[species].agingVERT[cohort + 1][mxk][SN_id] += Migration[species][ij][cohort][SN_id] * mignum_actual;
							FunctGroupArray[species].agingVERT[cohort + 1][mxk][RN_id] += Migration[species][ij][cohort][RN_id] * mignum_actual;
						}
					} else {
						/* Directed to a specific stock */
						FunctGroupArray[species].agingVERT[cohort + 1][migstock_id][DEN_id] += mignum;
						FunctGroupArray[species].agingVERT[cohort + 1][migstock_id][SN_id] += Migration[species][ij][cohort][SN_id] * mignum;
						FunctGroupArray[species].agingVERT[cohort + 1][migstock_id][RN_id] += Migration[species][ij][cohort][RN_id] * mignum;
					}

					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s-%d agingVERT[stock%d] DEN = %e (addSN: %e, addRN: %e)\n", bm->dayt, FunctGroupArray[species].groupCode,
								cohort + 1, migstock_id, mignum, Migration[species][ij][cohort][SN_id], Migration[species][ij][cohort][RN_id]);
					}

				} else {
					/* Adults away and juveniles not */
					// Going to...
					quit("The code path should not have got here as if not away when age then should get error trapped earlier - see Vertebrate_Reproduction() code for %s\n",
							FunctGroupArray[species].groupCode);
				}

				/* Update losses from migration ageclass aging up */
				Migration[species][ij][cohort][DEN_id] -= mignum; // Coming from...
				if (Migration[species][ij][cohort][DEN_id] < 0) {
					Migration[species][ij][cohort][DEN_id] = 0.0;

					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s-%d had Migration%d DEN reset to zero\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, ij);
					}
				}
			} else {
				Migration[species][ij][cohort][DEN_id] *= (1.0 - p_ageup);
			}
		}
	}
}

/**
 * \brief Handle new settlers and prepare for their addition to the youngest age class
 *
 */
void Get_Latest_Additions(MSEBoxModel *bm, int wclayer, int species, int maxstock_id, int stock_id, double lostden_zero, int need_update, int do_debug, FILE *llogfp) {
	int i = 0, nc = 0, cohort = 0, migstock_id = 0;
	double sp_AgeClassSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];

	/* Get total settlers that are in the process of arriving */
	double coming_SPden = EMBRYO[species].num_recruits[bm->current_box][wclayer][expect_id];

	/* If non-homogeneous distribution, update distribution for new recruits */
	/* If not already in terms of absolute numbers make it so */
	if (!need_update) {
		/* Initialise in first cell */
		if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
			for (nc = 0; nc < sp_AgeClassSize; nc++) {
				recVERTpopratio[stock_id][species][nc] = 0.0;
			}
		}

		for (i = (int) (sp_AgeClassSize - 1); i >= 0; i--) {
			recVERTpopratio[stock_id][species][i] += VERTinfo[species][cohort][DEN_id]
					* FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i];
		}

		recVERTpopratio[stock_id][species][0] += coming_SPden;

	} else {
		bm->tempPopRatio[stock_id][species][cohort][0] += coming_SPden;
	}

	/* Add any recruits due to arrival in migration array */
	if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
		for (int migi = 0; migi < FunctGroupArray[species].speciesParams[num_migrate_id]; migi++) {
			if (MIGrecruit[species][migi] > 0) {
				/* Split across stocks */
				migstock_id = (int) (MigrateIO[species][cohort][migi][returnstock_id]) - 1;
				if (migstock_id < 0) {
					/* Homogeneously spread across stocks */
					for (int mxk = 0; mxk < maxstock_id; mxk++) {
						bm->tempPopRatio[mxk][species][cohort][0] += (MIGrecruit[species][migi] / (double) maxstock_id);
					}
				} else {
					/* Directed to a specific stock */
					bm->tempPopRatio[migstock_id][species][cohort][0] += MIGrecruit[species][migi];
				}
			}

			/* Reset MIGrecruit */
			MIGrecruit[species][migi] = 0;
		}
	}

}

/**
 * \brief Update the Local tracers - the cohort index used to be i in the original code when was all in one routine
 *
 */
void Update_Local_dPool(MSEBoxModel *bm, int species, int cohort, double Spawned_Matter, double recruitSPden, double *localWCTracers, int do_debug,
		FILE *llogfp) {
	int vids = FunctGroupArray[species].structNTracers[cohort];
	int vidr = FunctGroupArray[species].resNTracers[cohort];
	int vidd = FunctGroupArray[species].NumsTracers[cohort];

	/* Update any loses due to spawning */
	localWCTracers[vidr] -= Spawned_Matter;

	/* Update numbers remaining after aging up - numbers added occurs in update */
	if (shiftVERTON[species] > 0) {
		localWCTracers[vidd] = shiftVERT[species][cohort][DEN_id];

	}

	/* For the youngest age class update all characteristics */
	if (!cohort) {
		localWCTracers[vids] = shiftVERT[species][cohort][SN_id];
		localWCTracers[vidr] = shiftVERT[species][cohort][RN_id];
		localWCTracers[vidd] += recruitSPden;

		/**/
		if ((recruitSPden > 0) && do_debug && (species == bm->which_check)) {
			fprintf(llogfp, "Time: %e, box%d %s-%d newden: %e, recruitSPden: %e\n", bm->dayt, bm->current_box, FunctGroupArray[species].groupCode, cohort,
					localWCTracers[vidd], recruitSPden);
		}
		/**/
	}
	if (do_debug && (bm->which_check == species)) {
		fprintf(llogfp, "Time: %e, %s-%d newPool: %e\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, localWCTracers[vidd]);
	}

}

/*******************
 * Static Functions.
 *
 */

/**
 *	\brief Routine to update overall population age distribution arrays,
 *	for homogeneous populations that smoothes local variations and
 *	resets for the coming year
 *
 */
static void Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp) {

	int cohort, k, classize, maxstock_id, need_recupdate, i, ij, diff, relk, b, sp_recruitpeak;
	double totsum, totksum, maxvalue, sp_recruitRange, sp_AgeClassSize;
	int s_id;

	sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	maxstock_id = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
	need_recupdate = (int) (FunctGroupArray[sp].speciesParams[need_recupdate_id]);
	sp_recruitpeak = (int) (FunctGroupArray[sp].speciesParams[flagrecpeak_id]);

	if (sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;

	if (verbose > 1)
		printf("Updating age distribution\n");

	if ((int) (sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int) (sp_AgeClassSize);

	if (classize == 1) {
		/* If an age class is a year class then should always just have a transference ratio of 1.0 */
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
			for (i = 0; i < maxstock_id; i++) {
				bm->tempPopRatio[i][sp][cohort][0] = 1.0;
			}
			if (sp_ddepend_move == 1) {
				/* If site attached just update one box - doesn't effect calculations, but done for speed
				 (remove redundant loops)
				 */
				FunctGroupArray[sp].boxPopRatio[bm->current_box][bm->current_layer][cohort][0] = 1.0;
			} else {
				for (ij = 0; ij < bm->nbox; ij++) {
					for (k = 0; k < bm->boxes[ij].nz; k++) {
						FunctGroupArray[sp].boxPopRatio[ij][k][cohort][0] = 1.0;
					}
				}
			}
		}
	} else {
		/* Check to see if animal has site attachment and non homogeneous populations */
		if (!bm->flaghomog_sp) {
			/* Nothing to do as want to keep local distributions unchanged */
		} else if (sp_ddepend_move == 1) {
			/* Site attached case done box by box */
			for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
				totsum = 0;
				for (k = 0; k < classize; k++) {
					totsum += bm->tempPopRatio[stock_id][sp][cohort][k];
				}

				if (!totsum)
					quit("%s-%d had ltotsum = 0\n", FunctGroupArray[sp].groupCode, cohort);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for (k = 0; k < classize; k++) {
					bm->tempPopRatio[stock_id][sp][cohort][k] /= (totsum + small_num);

					if (bm->tempPopRatio[stock_id][sp][cohort][k] > maxvalue)
						maxvalue = bm->tempPopRatio[stock_id][sp][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				 cohorts are disproportinately lost and that not all individuals grow
				 equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for (k = 0; k < classize; k++) {
					if ((cohort || (!cohort && k)) && (bm->tempPopRatio[stock_id][sp][cohort][k] < (maxvalue / sp_recruitRange))) {
						bm->tempPopRatio[stock_id][sp][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempPopRatio[stock_id][sp][cohort][k];
				}

				/*
				 if(do_debug && (bm->which_check == species)){
				 fprintf(llogfp,"Time: %e, %s-%d stock: %d, ltotksum: %e\n",
				 bm->dayt, FunctGroupArray[sp].groupCode, cohort, stock_id, totksum);
				 }
				 */

				if (totksum != 1) {
					/* Renormalise */
					for (k = 0; k < classize; k++) {
						bm->tempPopRatio[stock_id][sp][cohort][k] /= totksum;
					}
				}

				/* If site attached update local age distribution */
				for (k = 0; k < classize; k++) {
					FunctGroupArray[sp].boxPopRatio[bm->current_box][bm->current_layer][cohort][k] = bm->tempPopRatio[stock_id][sp][cohort][k];
				}

				/* If last box then save average value for the entire stock */
				if (bm->current_box == bm->last_box && !bm->current_layer) {
					for (i = 0; i < maxstock_id; i++) {
						for (k = 0; k < classize; k++) {
							sumSTOCK[i][k] = 0;
							nSTOCK[i][k] = 0;
						}
					}

					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								s_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								for (b = 0; b < classize; b++) {
									sumSTOCK[s_id][b] += FunctGroupArray[sp].boxPopRatio[ij][k][cohort][b];
									nSTOCK[s_id][b]++;

								}
							}
						}
					}

					for (i = 0; i < maxstock_id; i++) {
						for (k = 0; k < classize; k++) {
							bm->tempPopRatio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small_num);
						}
					}
				}
			}
		} else {
			/* Global population done simultaneously */
			for (i = 0; i < maxstock_id; i++) {
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
					totsum = 0;
					for (k = 0; k < classize; k++) {
						totsum += bm->tempPopRatio[i][sp][cohort][k] + bm->agingMIG[sp][cohort];
					}

					if (!totsum)
						quit("%s-%d had totsum = 0\n", FunctGroupArray[sp].groupCode, cohort);

					/* Normalise and find maximum entry */
					maxvalue = -MAXDOUBLE;
					for (k = 0; k < classize; k++) {

						if (!k) {
							/* If first slice of the ageclass then may have entrants from
							 the Migration array to consider */
							bm->tempPopRatio[i][sp][cohort][k] = (bm->tempPopRatio[i][sp][cohort][k] + bm->agingMIG[sp][cohort]) / (totsum + small_num);
						} else
							bm->tempPopRatio[i][sp][cohort][k] /= (totsum + small_num);

						if (bm->tempPopRatio[i][sp][cohort][k] > maxvalue)
							maxvalue = bm->tempPopRatio[i][sp][cohort][k];
					}

					/* Re-adjust (if necessary) - assuming that very populus
					 cohorts are disproportinately lost and that not all individuals grow
					 equally fast so some will sneak ahead/lag behind anyway */
					totksum = 0;
					for (k = 0; k < classize; k++) {
						if ((cohort || (!cohort && k)) && (bm->tempPopRatio[i][sp][cohort][k] < (maxvalue / sp_recruitRange))) {
							bm->tempPopRatio[i][sp][cohort][k] = maxvalue / sp_recruitRange;
						}

						totksum += bm->tempPopRatio[i][sp][cohort][k];
					}

					/*
					 if(do_debug && (bm->which_check == species)){
					 fprintf(llogfp,"Time: %e, %s-%d stock: %d, totksum: %e\n",
					 bm->dayt, FunctGroupArray[sp].groupCode, cohort, i, totksum);
					 }
					 */

					if (totksum != 1) {
						/* Renormalise */
						for (k = 0; k < classize; k++) {
							bm->tempPopRatio[i][sp][cohort][k] /= totksum;
						}
					}

					/* Update local age distribution */
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								if (stock_id == i) {
									/* If in box matching current stock id then update local age distribution with
									 overall stock value */
									for (b = 0; b < classize; b++) {
										FunctGroupArray[sp].boxPopRatio[ij][k][cohort][b] = bm->tempPopRatio[i][sp][cohort][b];
									}
								}
							}
						}
					}
				}
			}
		}
	}

	/* If aging alone then ended, if has to recruit also then set flag to -1 to signal already
	 done age distribution recalculation */
	if (need_recupdate)
		FunctGroupArray[sp].speciesParams[need_update_id] = -1;
	else
		FunctGroupArray[sp].speciesParams[need_update_id] = 0;

	return;
}

/**
 *
 *	\brief Routine to update population age distribution for only the youngest entry,
 *	for homogeneous populations that smoothes local variations and
 *	resets for the coming year
 *
 */
static void Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp) {

	int cohort, k, classize, maxstock_id, i, ij, diff, relk, s_id, b, sp_recruitpeak;
	double totsum, totksum, maxvalue, sp_recruitRange, sp_AgeClassSize;

	if (verbose > 1)
		printf("Updating recage distribution for %s\n", FunctGroupArray[sp].groupCode);

	sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	maxstock_id = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
	sp_recruitpeak = (int) (FunctGroupArray[sp].speciesParams[flagrecpeak_id]);

	if (sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;

	cohort = 0; // As only the youngest age class being dealt with

	if ((int) (sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int) (sp_AgeClassSize);

	if (classize == 1) {
		/* If an age class is a year class then should always just have a transference ratio of 1.0 */
		for (i = 0; i < maxstock_id; i++) {
			bm->tempPopRatio[stock_id][sp][cohort][0] = 1.0;
		}

		if (sp_ddepend_move == 1) {
			/* If site attached just update one box - doesn't effect calculations, but done for speed
			 (remove redundant loops)
			 */
			FunctGroupArray[sp].boxPopRatio[bm->current_box][bm->current_layer][cohort][0] = 1.0;
		} else {
			for (ij = 0; ij < bm->nbox; ij++) {
				for (k = 0; k < bm->boxes[ij].nz; k++) {
					FunctGroupArray[sp].boxPopRatio[ij][k][cohort][0] = 1.0;
				}
			}
		}
	} else {
		/* Check to see if animal has site attachment and non homogeneous populations */
		if (!bm->flaghomog_sp) {
			/* Nothing to do as want to keep local distributions unchanged */
		} else if (sp_ddepend_move == 1) {
			/* Site attached case done box by box */
			totsum = 0;
			for (k = 0; k < classize; k++) {
				totsum += recVERTpopratio[stock_id][sp][k];
			}

			if (!totsum)
				quit("%s-0 had lrectotsum = 0\n", FunctGroupArray[sp].groupCode);

			/* Normalise and find maximum entry */
			maxvalue = -MAXDOUBLE;
			for (k = 0; k < classize; k++) {
				bm->tempPopRatio[stock_id][sp][cohort][k] = recVERTpopratio[stock_id][sp][k] / (totsum + small_num);
				if (bm->tempPopRatio[stock_id][sp][cohort][k] > maxvalue)
					maxvalue = bm->tempPopRatio[stock_id][sp][cohort][k];
			}

			/* Re-adjust (if necessary) - assuming that very populus
			 cohorts are disproportinately lost and that not all individuals grow
			 equally fast so some will sneak ahead/lag behind anyway */
			totksum = 0;
			for (k = 0; k < classize; k++) {
				if (bm->tempPopRatio[stock_id][sp][cohort][k] < (maxvalue / sp_recruitRange)) {
					bm->tempPopRatio[stock_id][sp][cohort][k] = maxvalue / sp_recruitRange;
				}

				totksum += bm->tempPopRatio[stock_id][sp][cohort][k];
			}

			/*
			 if(do_debug && (bm->which_check == species)){
			 fprintf(llogfp,"Time: %e, %s-%d stock: %d, lrectotksum: %e\n",
			 bm->dayt, FunctGroupArray[sp].groupCode, cohort, stock_id, totksum);
			 }
			 */

			if (totksum != 1) {
				/* Renormalise */
				for (k = 0; k < classize; k++) {
					bm->tempPopRatio[stock_id][sp][cohort][k] /= totksum;
				}
			}

			/* If site attached update local age distribution */
			for (k = 0; k < classize; k++) {
				FunctGroupArray[sp].boxPopRatio[bm->current_box][bm->current_layer][cohort][k] = bm->tempPopRatio[stock_id][sp][cohort][k];
			}

			/* If last box then save average value for the entire stock */
			if (bm->current_box == bm->last_box && !bm->current_layer) {
				for (i = 0; i < maxstock_id; i++) {
					for (k = 0; k < classize; k++) {
						sumSTOCK[i][k] = 0;
						nSTOCK[i][k] = 0;
					}
				}

				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						diff = bm->wcnz - bm->boxes[ij].nz;
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							s_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

							for (b = 0; b < classize; b++) {
								sumSTOCK[s_id][b] += FunctGroupArray[sp].boxPopRatio[ij][k][cohort][b];
								nSTOCK[s_id][b]++;
							}
						}
					}
				}

				for (i = 0; i < maxstock_id; i++) {
					for (k = 0; k < classize; k++) {
						bm->tempPopRatio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small_num);
					}
				}
			}
		} else {
			/* Global population done simultaneously */
			for (i = 0; i < maxstock_id; i++) {
				totsum = 0;
				for (k = 0; k < classize; k++) {
					totsum += recVERTpopratio[i][sp][k];
				}

				if (!totsum)
					quit("%s-0 had rectotsum = 0\n", FunctGroupArray[sp].groupCode);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for (k = 0; k < classize; k++) {
					bm->tempPopRatio[i][sp][cohort][k] = recVERTpopratio[i][sp][k] / (totsum + small_num);

					if (bm->tempPopRatio[i][sp][cohort][k] > maxvalue)
						maxvalue = bm->tempPopRatio[i][sp][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				 cohorts are disproportinately lost and that not all individuals grow
				 equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for (k = 0; k < classize; k++) {
					if (bm->tempPopRatio[i][sp][cohort][k] < (maxvalue / sp_recruitRange)) {
						bm->tempPopRatio[i][sp][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempPopRatio[i][sp][cohort][k];
				}

				/*
				 if(do_debug && (bm->which_check == species)){
				 fprintf(llogfp,"Time: %e, %s-%d stock: %d, rectotksum: %e\n",
				 bm->dayt, FunctGroupArray[sp].groupCode, cohort, i, totksum);
				 }
				 */

				if (totksum != 1) {
					/* Renormalise */
					for (k = 0; k < classize; k++) {
						bm->tempPopRatio[i][sp][cohort][k] /= totksum;
					}
				}

				/* Update local age distribution */
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						diff = bm->wcnz - bm->boxes[ij].nz;
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							s_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

							if (s_id == i) {
								/* If in box matching current stock id then update local age distribution with
								 overall stock value */
								for (b = 0; b < classize; b++) {
									FunctGroupArray[sp].boxPopRatio[ij][k][cohort][b] = bm->tempPopRatio[i][sp][cohort][b];
								}
							}
						}
					}
				}
			}
		}
	}

	/* Reset the update flags */
	FunctGroupArray[sp].speciesParams[need_update_id] = 0;
	FunctGroupArray[sp].speciesParams[need_recupdate_id] = 0;

	return;
}

/**
 *
 *	\brief Routine to prepare for aging (if done after process is begun then can
 *	have zero entries so update fails as not completed again up so can't
 *	determine correct distribution.
 *
 */
static void Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp) {
	int ij, k, stock_id, diff, relk, cohort, age_mat, den, maxstock, sp_mignum;
	double sp_AgeSize, sp_AgeClassSize;

	sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	sp_AgeSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	maxstock = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
	sp_mignum = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);
	age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);

	/* Initialise */
	for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
		totden[sp][cohort] = 0;
		for (k = 0; k < maxstock; k++) {
			AGE_stock_struct_prop[sp][cohort][k] = 0;
		}
		for (k = 0; k < bm->wcnz; k++) {
			for (ij = 0; ij < bm->nbox; ij++) {
				FunctGroupArray[sp].AGEnewden[cohort][k][ij] = 0.0;
			}
		}
	}

	/* Get spatial distributions */
	for (ij = 0; ij < bm->nbox; ij++) {
		if (bm->boxes[ij].type != BOUNDARY) {
			diff = bm->wcnz - bm->boxes[ij].nz;
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				/* Determine relative depth */
				relk = k + diff;

				/* Identify the stock under consideration */
				stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

				/* Update density and current stock distribution */
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

					den = FunctGroupArray[sp].NumsTracers[cohort];

					totden[sp][cohort] += bm->boxes[ij].tr[k][den];
					AGE_stock_struct_prop[sp][cohort][stock_id] += bm->boxes[ij].tr[k][den];

					/* Begin constructing spatial distribution */
					FunctGroupArray[sp].AGEnewden[cohort][k][ij] = bm->boxes[ij].tr[k][den];
				}
			}
		}
	}

	/* Normalise distributions */
	for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
		for (ij = 0; ij < bm->nbox; ij++) {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				FunctGroupArray[sp].AGEnewden[cohort][k][ij] /= totden[sp][cohort];
			}
		}
	}

	/* Get stock structure */
	for (k = 0; k < maxstock; k++) {
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
			AGE_stock_struct_prop[sp][cohort][k] /= totden[sp][cohort];
			if (!AGE_stock_struct_prop[sp][cohort][k])
				AGE_stock_struct_prop[sp][cohort][k] = small_num;
		}
	}

	return;
}

/**
 *	Routine to calculate spawning stock size when multiple stocks per group
 *
 */
static void Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp) {
	int n, stock_id;
	double scale, amt;

	for (n = 0; n < maxstock_id; n++)
		stock_prop[sp][n] = 0.0;

	for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
		/* If spawning return only spawners in population */
		if (!who_call)
			scale = 1.0;
		else
			scale = FunctGroupArray[sp].scaled_FSPB[n];

		for (stock_id = 0; stock_id < maxstock_id; stock_id++) {
			stock_prop[sp][stock_id] += bm->stock_struct_prop[sp][n][stock_id] * scale;
		}
	}

	/* Find total amount */
	amt = 0;
	for (n = 0; n < maxstock_id; n++)
		amt += stock_prop[sp][n];

	*remnant = amt;

	/* Error tracking *
	 if((bm->debug == debug_age) && ((sp == bm->which_check) || (sp == bm->move_check)) && (bm->dayt > bm->checkstart)){
	 for(n=0; n<maxstock_id; n++){
	 fprintf(llogfp,"%s stock%d %e\n",
	 FunctGroupArray[sp].groupCode, n, stock_prop[sp][n]);
	 }
	 }
	 */

	return;
}

/**
 * \brief Get The cohort stage of this group.
 *
 * If this group is a vertebrate group then compare the given cohort value to the age when
 * the group matures. If its greater than this age then its a adult else its a jub.
 * For the rest of the groups just return the given cohort value.
 *
 */
int Get_Cohort_Stage(MSEBoxModel *bm, int guildcase, int cohort) {
	int chrtstage;

	if (FunctGroupArray[guildcase].isVertebrate == TRUE) {
		if (cohort < FunctGroupArray[guildcase].speciesParams[age_mat_id])
			chrtstage = 0;
		else
			chrtstage = 1;
	} else {
		chrtstage = cohort;
	}
	return chrtstage;
}

/**
 *	\brief Routine to handle aging (and subsequent distribution of individuals into new age class
 *	- do this before movement so matches existing distribution with no discontinuities.
 *
 */
void Ecology_Update_Vertebrate_Cohorts(MSEBoxModel *bm, FILE *llogfp) {
	int ij, k, stock_id, diff, relk, sp, cohort, age_mat, sn, rn, den, maxstock, need_update, sp_mignum, fished_chrt, juv_mig_status, adult_mig_status, wk,
			do_debug, pred;
	double dennow, denup, snnow, rnnow, totsum, nextden, sp_AgeSize, sp_AgeClassSize, oldden, oldSN, oldRN, finalmig, avgsn, avgrn, totmig;
	double *tot_new_mat;
	double *totprop_mig;
	double totalDen = 0.0;

	tot_new_mat = (double *) alloc1d(bm->K_num_max_cohort);
	totprop_mig = Util_Alloc_Init_1D_Double(bm->K_num_max_cohort, 0.0);

	if (((bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->dayt > bm->checkstart))
		do_debug = 1;
	else
		do_debug = 0;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE && FunctGroupArray[sp].isVertebrate == TRUE) {

			need_update = (int) (FunctGroupArray[sp].speciesParams[need_matupdate_id]);
			sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
			sp_AgeSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
			maxstock = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
			sp_mignum = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);
			age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);

			if (need_update) {
				/* Store last year's records in case they're needed in the assessment */
				bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
				bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
				bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
				FunctGroupArray[sp].speciesParams[calcupdate_date_id] = bm->TofY;

				for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
					bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
					bm->calcMnumPerPred[sp][pred][expect_id] = 0;
				}

				/* Done once at point of reproduction so no need for an update here
				 for(pred=0; pred < bm->K_num_tot_sp; pred++){
				 bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				 bm->calcMnumPerPred[sp][pred][expect_id] = 0;
				 }
				 */

				/* Get starting numbers for pseduo assessment */
				fished_chrt = (int) (FunctGroupArray[sp].speciesParams[Age95pcntV_id]);
				if (fished_chrt < (FunctGroupArray[sp].numCohorts / 2))
					fished_chrt = (FunctGroupArray[sp].numCohorts / 2);

				if (fished_chrt > 0) {
					bm->calcNstart[sp][expect_id] = 0;
					for (k = 0; k < maxstock; k++) {
						bm->calcNstart[sp][expect_id] += FunctGroupArray[sp].agingVERT[fished_chrt][k][DEN_id];
					}
					fprintf(llogfp, "%s has startN = %e. Fished cohort = %d\n", FunctGroupArray[sp].groupCode, bm->calcNstart[sp][expect_id], fished_chrt);
				}

				/* For purposes of PerPred calculations sum on all these new individuals too */
				for (k = 0; k < maxstock; k++) {
					bm->calcNstartPerPred[sp][expect_id] += FunctGroupArray[sp].agingVERT[fished_chrt][k][DEN_id];
				}

				/* Initialise mortality trackers for pseudo assessment */
				bm->calcMnum[sp][expect_id] = 0;
				bm->calcFnum[sp][expect_id] = 0;

				/* Initialise */
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
					tot_new_mat[cohort] = 0;
					for (k = 0; k < maxstock; k++) {

						/* tot_new_mat = sum of vertebrates aging in this cohort */
						tot_new_mat[cohort] += FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];

						/* Correct SN and RN to average rather than cumulative value */
						FunctGroupArray[sp].agingVERT[cohort][k][SN_id] /= (FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] + small_num);
						FunctGroupArray[sp].agingVERT[cohort][k][RN_id] /= (FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] + small_num);

						/**/
						if (do_debug && (bm->which_check == sp)) {
							fprintf(llogfp, "Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n", bm->dayt,
									FunctGroupArray[sp].groupCode, cohort, k, FunctGroupArray[sp].agingVERT[cohort][k][DEN_id],
									FunctGroupArray[sp].agingVERT[cohort][k][SN_id], FunctGroupArray[sp].agingVERT[cohort][k][RN_id]);
						}
						/* */
					}

					if (!tot_new_mat[cohort])
						tot_new_mat[cohort] = small_num;
				}

				/* Get stock structure */
				for (k = 0; k < maxstock; k++) {
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						/* proportion of aging vertebrates aging in this stock */
						/* Proportion of total vertebrates aging into this cohort that are in this stock */
						spSTOCKprop[k][cohort] = FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] / tot_new_mat[cohort];
					}
				}

				/* Determine proportion of the population that is currently outside the model domain */
				if (sp_mignum) {
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts - 1; cohort++) {
						totprop_mig[cohort] = 0.0;
						finalmig = 0;
						avgsn = 0;
						avgrn = 0;
						// For each migration group?
						for (ij = 0; ij < 3; ij++) {
							prop_mig[sp][cohort][ij] = Migration[sp][ij][cohort + 1][DEN_id] / (totden[sp][cohort] + Migration[sp][ij][cohort + 1][DEN_id]
									+ small_num);
							totprop_mig[cohort] += prop_mig[sp][cohort][ij];

							/*
							 if(do_debug && (bm->which_check == species)){
							 fprintf(llogfp,"Time: %e, %s-%d had prop_mig %e (Migration: %e, totden: %e)\n",
							 bm->dayt, FunctGroupArray[sp].groupCode, cohort, prop_mig[sp][cohort][ij], Migration[sp][ij][cohort+1][DEN_id], totden[sp][cohort]);
							 }
							 */

							/* Allocate those who would age-up into an age class outside the model domain
							 to the Migration array. Only do this if juveniles becoming adults and one away
							 while the other isn't */
							if ((cohort < age_mat) && (cohort + 1 >= age_mat)) {
								/* Juvenile migration status (currently outside model domain?) */
								if ((MigrateIO[sp][juv_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][juv_id][sp]) && (bm->TofY
										<= (MigrateBack[ij][juv_id][sp] + MigrateIO[sp][juv_id][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
									juv_mig_status = 1;
								} else
									juv_mig_status = 0;
								/* Adult migration status (currently outside model domain?) */
								if ((MigrateIO[sp][adult_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][adult_id][sp]) && (bm->TofY
										<= (MigrateBack[ij][adult_id][sp] + MigrateIO[sp][adult_id][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
									adult_mig_status = 1;
								} else
									adult_mig_status = 0;

								/*
								 if(do_debug && (bm->which_check == species)){
								 fprintf(llogfp,"Time: %e, %s-%d had juv_mig_status %d, adult_mig_status: %d\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, cohort, juv_mig_status, adult_mig_status);
								 }
								 */

								/* Do allocation of aging into Migration array only when appropriate
								 - i.e. juveniles in model domain and adults not. If both outside model
								 domain then code in Vertebrate_Reproduction() will handle it. Also if
								 juveniles are outside the domain and the adults are inside then this
								 is dealt with in Vertebrate_Reproduction() */

								/*
								 if(do_debug && (bm->which_check == species)){
								 fprintf(llogfp, "Time: %e, Looking at %s-%d, with juvstat %d and adstat: %d\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, cohort, juv_mig_status, adult_mig_status);

								 }
								 */

								if (!juv_mig_status && adult_mig_status) {
									for (k = 0; k < maxstock; k++) {
										oldden = Migration[sp][ij][cohort + 1][DEN_id];
										oldSN = Migration[sp][ij][cohort + 1][SN_id];
										oldRN = Migration[sp][ij][cohort + 1][RN_id];
										Migration[sp][ij][cohort + 1][DEN_id] += prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];
										Migration[sp][ij][cohort + 1][SN_id] += (oldden * oldSN + prop_mig[sp][cohort][ij]
												* FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] * FunctGroupArray[sp].agingVERT[cohort][k][SN_id])
												/ (Migration[sp][ij][cohort + 1][DEN_id] + small_num);
										Migration[sp][ij][cohort + 1][RN_id] += (oldden * oldRN + prop_mig[sp][cohort][ij]
												* FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] * FunctGroupArray[sp].agingVERT[cohort][k][RN_id])
												/ (Migration[sp][ij][cohort + 1][DEN_id] + small_num);
										totmig = prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];
										finalmig += prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];
										avgsn = (avgsn * (finalmig - totmig) + Migration[sp][ij][cohort + 1][SN_id] * totmig) / (finalmig + small_num);
										avgrn = (avgrn * (finalmig - totmig) + Migration[sp][ij][cohort + 1][RN_id] * totmig) / (finalmig + small_num);

										/*
										 if(do_debug && (bm->which_check == species)){
										 fprintf(llogfp,"Time: %e, %s-%d aged up: %e (prop: %e, agingVERT[%s][%d][%d]: %e)\n",
										 bm->dayt, FunctGroupArray[sp].groupCode, cohort, (prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id]), prop_mig[sp][cohort][ij], FunctGroupArray[sp].groupCode, cohort, k, FunctGroupArray[sp].agingVERT[cohort][k][DEN_id]);
										 }
										 */
									}
								}
							}
							/* Update box zero so have record of actions in cdf */
							sn = FunctGroupArray[sp].structNTracers[cohort + 1];
							rn = FunctGroupArray[sp].resNTracers[cohort + 1];
							den = FunctGroupArray[sp].NumsTracers[cohort + 1];

							for (wk = 0; wk < bm->boxes[0].nz; wk++) {
								bm->boxes[0].tr[wk][sn] = avgsn;
								bm->boxes[0].tr[wk][rn] = avgrn;
								bm->boxes[0].tr[wk][den] = finalmig;
							}
						}

						if (do_debug && (bm->which_check == sp)) {
							fprintf(llogfp, "Time: %e, %s-%d had prop %e of population update to migration box\n", bm->dayt, FunctGroupArray[sp].groupCode,
									cohort, totprop_mig[cohort]);
						}

					}
				} else {
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						totprop_mig[cohort] = 0.0;
						for (ij = 0; ij < FunctGroupArray[sp].speciesParams[num_migrate_id]; ij++) {
							prop_mig[sp][cohort][ij] = 0.0;
						}
					}

				}

				/* Apply newly mature individuals accordingly */
				totsum = 0;
				for (cohort = 1; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

					sn = FunctGroupArray[sp].structNTracers[cohort];
					rn = FunctGroupArray[sp].resNTracers[cohort];
					den = FunctGroupArray[sp].NumsTracers[cohort];

					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								/* Update relevant pool values - needn't do youngest age class as can't age up
								 into it	(their settlement is all handed back in Vertebrate_Reproduction()).
								 Note that totprop_mig is the proportion of the updated ages that need
								 to go into the Migration Array instead of these boxes here */

								/*
								 * 	FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id] = number of vertebrates in this stock that are aging into
								 *  the this cohort.
								 *
								 *
								 *  FunctGroupArray[sp].AGEnewden[cohort][k][ij] = proportion of the vertebrates in this box/layer.
								 *
								 *  spSTOCKprop[stock_id][cohort] =  Proportion of total vertebrates aging into this cohort that are in this stock
								 *
								 *
								 *  AGE_stock_struct_prop = total number of vertebrates in cohort ageclass that are in this stock.
								 *
								 *
								 */
								denup = (1.0 - totprop_mig[cohort]) * FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id]
										* FunctGroupArray[sp].AGEnewden[cohort][k][ij] * spSTOCKprop[stock_id][cohort]
										/ AGE_stock_struct_prop[sp][cohort][stock_id];

								nextden = bm->boxes[ij].tr[k][den] + denup + small_num;
								dennow = bm->boxes[ij].tr[k][den];
								snnow = bm->boxes[ij].tr[k][sn];
								rnnow = bm->boxes[ij].tr[k][rn];

								if (nextden > 0 && totprop_mig[cohort] < 0.99) {
									bm->boxes[ij].tr[k][sn] = (dennow * snnow + FunctGroupArray[sp].agingVERT[cohort][stock_id][SN_id] * denup) / nextden;
									bm->boxes[ij].tr[k][rn] = (dennow * rnnow + FunctGroupArray[sp].agingVERT[cohort][stock_id][RN_id] * denup) / nextden;
								}
								bm->boxes[ij].tr[k][den] = nextden;

								if (do_debug && (bm->which_check == sp)) {
									fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, dennow: %e, snnow: %e, aging-stock%d-SN: %e, denup: %e, nextden: %e\n",
											bm->dayt, ij, k, FunctGroupArray[sp].groupCode, cohort, dennow, snnow, stock_id,
											FunctGroupArray[sp].agingVERT[cohort][stock_id][SN_id], denup, nextden);
									fprintf(llogfp, "Time: %e, box: %d-%d %s-chrt%d den: %e (dennow: %e, agingDEN: %e, AGEnewden: %e, stockratio: %e)\n",
											bm->dayt, ij, k, FunctGroupArray[sp].groupCode, cohort, bm->boxes[ij].tr[k][den], dennow,
											FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id], FunctGroupArray[sp].AGEnewden[cohort][k][ij],
											spSTOCKprop[stock_id][cohort] / AGE_stock_struct_prop[sp][cohort][stock_id]);
									fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, denratio: %e, snratio: %e, rnratio: %e\n", bm->dayt, ij, k,
											FunctGroupArray[sp].groupCode, cohort, bm->boxes[ij].tr[k][den] / (dennow + small_num), bm->boxes[ij].tr[k][sn]
													/ snnow, bm->boxes[ij].tr[k][rn] / rnnow);
								}

								/* For those groups where the age class is less than a year long, for
								 those age records where there would be a "zero" entry (the individuals
								 aging out to the next phase already) keep the structural and reserve
								 weights of the previous members for record keeping purposes (avoid
								 zigzag netcdf files). This should have little effect on the aging calcs
								 as multiple by density (very close to zero) so negligible effect
								 when are actually aging things rather than "fiddling with zeros" */
								if (sp_AgeSize < 1 && bm->boxes[ij].tr[k][sn] < bm->min_pool * 10.0)
									bm->boxes[ij].tr[k][sn] = snnow;
								if (sp_AgeSize < 1 && bm->boxes[ij].tr[k][rn] < bm->min_pool * 10.0)
									bm->boxes[ij].tr[k][rn] = rnnow;

								/* Note that age distributions have already been updated in Vertebrate_Reproduction */
							}

						}
					}
				}

				if (sp == bm->which_check) {
					double grandTotal = 0.0;
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

						totalDen = 0.0;
						den = FunctGroupArray[sp].NumsTracers[cohort];

						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {
								diff = bm->wcnz - bm->boxes[ij].nz;
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									totalDen += bm->boxes[ij].tr[k][den];
								}
							}
						}

						grandTotal += totalDen;
						//fprintf(llogfp, "Update_Aged_Cohort %s;%d = %e\n", FunctGroupArray[sp].groupCode, cohort, totalDen);
					}

					//fprintf(llogfp, "Update_Aged_Cohort %s = %e\n", FunctGroupArray[sp].groupCode, grandTotal);
				}

				/* Reset update */
				FunctGroupArray[sp].speciesParams[need_matupdate_id] = 0;
			}
		}
	}
	free1d(tot_new_mat);
	free1d(totprop_mig);

	if (do_debug)
		Check_Gape(bm, llogfp);

	return;
}

/*********************************************************************************************************************************************************
 * Invertebrate Reproduction
 */

/**
 *	\brief Invertebrate aging and reproduction in age structured vertebrates
 *
 */
void Invertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, double *localWCTracers, FILE *llogfp) {
	double biomass_terminal_class, biomass_newly_mature, age_mature_adjustment, spawned_biomass, spawn_active, exist_active, ad_active,
			juv_active, spawning_biomass, biomass_existing_juv, newjuvbiomass, maturebiomass, KSPAWN_sp, PP_sp, BHalpha_sp, BHbeta_sp,
			sp_log_mult, Ralpha_sp, Rbeta_sp, plankton, CHLa, vertdistrib, new_settled_biomass, p_ageup, this_biom, amt;
	double enviro_scalar = 1.0;
	int species, sp_Spawn_Now, sp_Age_Now, spawnchrt, agechrt, recruit_sp, sp_active, flagSP, do_debug, localised_recruit, additional_day,
			maxstock_id, did_something, num_cohorts, diff, relk, stock_id, sp_checkday, flagmother;
	int ij = bm->current_box;
	int cohort;
	int overall_checkday = (int) (floor(bm->dayt));

	/* Local biomass values */
	CHLa = localWCTracers[Chl_a_i];

	/* Plankton in this sense represents the plankton groups that are really
	 squid larvae or feed on by squid larvae */
	plankton = Ecology_Get_PLankton(bm, localWCTracers, llogfp);

	for (species = 0; species < bm->K_num_tot_sp; species++) {
		if ((FunctGroupArray[species].speciesParams[flag_id] == TRUE) && (FunctGroupArray[species].groupAgeType == AGE_STRUCTURED_BIOMASS)) {
			/* Define num_cohorts = FunctGroupArray[species].numCohorts so that when use it as index to call
			 value from vector have already corrected for the fact index starts at 0 not 1.
			 */
			num_cohorts = FunctGroupArray[species].numCohorts - 1;

			if (bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == species))) {
				do_debug = 1;
			} else
				do_debug = 0;

			/* Get parameters */
			flagSP = (int) (FunctGroupArray[species].speciesParams[flag_id]);
			sp_active = (int) (FunctGroupArray[species].speciesParams[flagactive_id]);
			BHalpha_sp = FunctGroupArray[species].speciesParams[BHalpha_id];
			BHbeta_sp = FunctGroupArray[species].speciesParams[BHbeta_id];
			Ralpha_sp = FunctGroupArray[species].speciesParams[Ralpha_id];
			Rbeta_sp = FunctGroupArray[species].speciesParams[Rbeta_id];
			KSPAWN_sp = FunctGroupArray[species].speciesParams[KDENR_id];
			PP_sp = FunctGroupArray[species].speciesParams[PP_id];
			sp_log_mult = FunctGroupArray[species].speciesParams[log_mult_id];
			spawn_active = FunctGroupArray[species].speciesParams[prop_matter_spawned_id];
			localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
			maxstock_id = (int) (FunctGroupArray[species].speciesParams[numstock_id]);
			flagmother = (int) (FunctGroupArray[species].speciesParams[flagmother_id]);
	        recruit_sp = (int)(FunctGroupArray[species].speciesParams[flagrecruit_id]);


			sp_active = Ecology_Sp_Active(bm, species, llogfp);

			/* ID stock recruits to enter - assume stock fidelity (i.e. add to adult stock
			 that spawned them */
			diff = bm->wcnz - bm->boxes[bm->current_box].nz;
			relk = wclayer + diff;
			stock_id = Util_Get_Current_Stock_Index(bm, species, bm->current_box, relk);

			if (!sp_active || !flagSP) {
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
			additional_day = 0;
			new_settled_biomass = 0;
			did_something = 0;
			p_ageup = 0;

			/* Determine if time to spawn or age */
			for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {

				this_biom = localWCTracers[FunctGroupArray[species].totNTracers[cohort]];

				sp_checkday = (int) (floor(EMBRYO[species].Spawn_Now[expect_id]));

				if (overall_checkday == sp_checkday) {
					sp_Spawn_Now = 1;
					spawnchrt = cohort;
					if (localised_recruit)
						additional_day = 0;
					else
						additional_day = 1;
				}

				sp_checkday = (int) (floor(EMBRYO[species].Age_Now[expect_id]));
				if (overall_checkday == sp_checkday) {
					sp_Age_Now = 1;
					agechrt = cohort;
				}

				if (do_debug)
					fprintf(llogfp, "sp_Spawn_Now = %d, spawnchrt = %d\n", sp_Spawn_Now, spawnchrt);

				if (!sp_Spawn_Now && !sp_Age_Now) {
					/* Not spawning or aging now so don't do anything */
					continue;
				}

				/* Find current active proportions - i.e. proportion of biomass due to that cohort */
				if (spawnchrt > -1) {
					/* Initialise YOY sum - including aggregate one stored in maxstock_id slot */
					for (int i = 0; i < maxstock_id + 1; i++) {
						tot_yoy[species][i] = 0.0;
					}
				}

				/**** Spawn *****/
				if (sp_Spawn_Now && spawnchrt > -1) {
					/* Adult spawning biomass */
					spawning_biomass = spawn_active * this_biom * FunctGroupArray[species].scaled_FSPB[spawnchrt];

					/* Spawning - external to model domain (by migrating adults) */
					spawning_biomass += Ecology_Do_External_InVert_Spawning(bm, species, cohort, do_debug, llogfp);

					/* Spawning - internal to model domain */
					Ecology_Find_Invert_Spawn(bm, species, spawning_biomass, stock_id, plankton, CHLa, llogfp);

					/* Now spawning is started turn the switch off (so any once off events not repeated) */
					EMBRYO[species].readytospawn = 0;

					/* Did something */
					did_something = 1;
				}

				/* Reset spawning readiness - can't do it at the time due to multiple layer handling */
				if (overall_checkday == (sp_checkday + additional_day)) {
					EMBRYO[species].readytospawn = 2; // Reset so ready for next spawning event (now this one is done)

					/* Determine population spawning */
					Determine_Stock_Prop(bm, species, maxstock_id, 1, &amt, llogfp);

					/* Get base level for recruitment */
					spawned_biomass = Ecology_Find_Invert_Recruits(bm, species, stock_id, plankton, llogfp);

					/* Check for environmental effects */
					enviro_scalar = 1.0;
					enviro_scalar = Get_Enviro_Recruit_Forcing(bm, species, do_debug, llogfp);
					spawned_biomass *= enviro_scalar;

					/* Check for vertical distribution of new recruits */
					if (localised_recruit) {
						vertdistrib = 1.0;
					} else {
						vertdistrib = Get_Vertical_Recruit_Position(species, wclayer, maxdeep, totaldeep);
					}
					spawned_biomass *= vertdistrib;

					Find_Final_Invert_Recruit_Distribtuion(bm, species, spawned_biomass, stock_id, wclayer, llogfp);

					/* Update yoy sum - only if localised recruit as all other cases done in Store_Recruitment_Diagnostics() */
					if (localised_recruit) {
						tot_yoy[species][maxstock_id] += spawned_biomass;
						tot_yoy[species][stock_id] += spawned_biomass;
					}
				}
				if (overall_checkday == (sp_checkday + (additional_day * 2.0))) {
					if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
						Store_Recruitment_Diagnostics(bm, species, localised_recruit, llogfp);

						/*
						fprintf(llogfp, "At %e species %s has %e YOY (avgbiom = %e)\n", bm->dayt,
								FunctGroupArray[species].groupCode, yoysum, yoysum / bm->nbox);
								*/

						/* Shuffle Spawning Queue */
						for (int nq = 1; nq < EMBRYO[species].num_in_yr; nq++) {
							EMBRYO[species].Spawn_Now[nq - 1] = EMBRYO[species].Spawn_Now[nq];
						}

						/* Update latest_in_queue */
						EMBRYO[species].latest_in_queue++;
					}

					if (do_debug) {
						fprintf(llogfp, "Time: %e, %s box%d-%d spawned_biomass: %e recruitcase: %d\n", bm->dayt, FunctGroupArray[species].groupCode,
								bm->current_box, bm->current_layer, spawned_biomass, recruit_sp);
					}
				}

				/* If semelparous reproduction - update biomass to be lost (i.e. all adults spawning rather than just spawn produced)
				 * TODO: May need to distinguish when only external stocks reproduce not internal stocks, in which case don't need to
				 * do this step as already sorted in Ecology_Do_External_InVert_Spawning()
				 */
				if (spawning_biomass && (flagmother < 0)) {
					spawning_biomass = this_biom * (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]);
				}

				/******* Aging and Settlement of new young ******/

				/* Aging - used to assume age of maturity is about 12 months and total life span is about 24 months.
				 * Now should be assumption free
				 */
				if (sp_Age_Now && agechrt > -1) {
					Init_Aging_Arrays(bm, species, stock_id, maxstock_id, llogfp);

					/* Add the cohort that is maturing */
					if (bm->flagsenesce) {
						/* If assuming senescence */
						p_ageup = Get_Proportion_Aging(bm, species, cohort, do_debug, llogfp);
					} else if (cohort == num_cohorts) {
						/* No senescence the oldest age group doesn't age up. */
						p_ageup = 0.0;
					}
					biomass_newly_mature = this_biom * p_ageup;

					/* Get new recruits - TODO: finish */
					if (cohort > 0)
						new_settled_biomass = 0.0;
					else {
						new_settled_biomass = Get_Settlers(bm, species, wclayer, stock_id, do_debug, llogfp);
					}

					/* Did something */
					did_something = 1;
				}

				/* Update Pools - shifting biomass agins and lost to reproduction and adding in any new recruits */
				if (did_something) {
					Update_Invert_Aging_Numbers(bm, localWCTracers, species, cohort, spawnchrt, agechrt, stock_id,
							new_settled_biomass, biomass_newly_mature, spawning_biomass, ij, wclayer, do_debug, llogfp);

					/** Update Migration array **/
					Update_Migration_Array(bm, species, cohort, maxstock_id, p_ageup, do_debug, llogfp);

					/** Update final box-age distributions **/
					Update_Invert_Cohorts(bm, species, stock_id, maxstock_id, llogfp);
				}
			}
		}
	}
	return;
}

/**
 * \brief: Invertebrate spawning function
 *
 */
void Ecology_Find_Invert_Spawn(MSEBoxModel *bm, int species, int spawning_biomass, int stock_id, double plankton, double CHLa, FILE *llogfp) {
	int recruit_sp = (int) (FunctGroupArray[species].speciesParams[flagrecruit_id]);
	int qid = EMBRYO[species].latest_in_queue;
	int localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
	int tsrecruitid = (int) (FunctGroupArray[species].speciesParams[tsrecruit_id]);
	double local_spawn_biomass = 0.0;
	double KSPAWN_sp = KDENR[species][stock_id];
	double PP_sp = FunctGroupArray[species].speciesParams[PP_id];
	double sp_log_mult = FunctGroupArray[species].speciesParams[log_mult_id];

	switch (recruit_sp) {
	case no_recruit:
		quit("No such flagrecruit defined (i.e. value must be > 0)\n");
		break;
	case const_recruit: /* Fixed set of constants */
	case fixed_linear_recruit: /* Reproduction a fixed number per adult spawning - not really valid here */
		local_spawn_biomass = KSPAWN_sp;
		break;
	case chl_recruit: /* Proportional to primary productivity */
		local_spawn_biomass = PP_sp * CHLa / ref_chl;
		break;
	case rand_recruit: /* Random - follows lognormal */
		local_spawn_biomass = sp_log_mult * Util_Logx_Result(-lognorm_mu, lognorm_sigma);
		break;
	case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
		local_spawn_biomass = PP_sp * plankton / ref_chl;
		break;
	case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship */
	case SSB_BevHolt_recruit:
	case BevHolt_rand_recruit:
	case recover_recruit:
	case force_recover_recruit:
	case Ricker_recruit: /* Ricker */
		local_spawn_biomass = spawning_biomass;
		break;
	case ts_recruit:/* Read in timeseries of recruitment */
		if (EMBRYO[species].readytospawn == 1) {
			EMBRYO[species].Larvae[stock_id][qid] = tsEval(bm->tsRecruit, tsrecruitid, bm->t);
		}
		break;
	default:
		quit("No such flagrecruit defined for invertebrates - value must be between %d and %d or %d\n", const_recruit, BevHolt_rand_recruit, Ricker_recruit);
	}

	if (localised_recruit)
		EMBRYO[species].Larvae[stock_id][qid] = local_spawn_biomass; // Local biomass sets the number of recruits
	else
		EMBRYO[species].Larvae[stock_id][qid] += local_spawn_biomass; // Population biomass cumulatively contributes to the number of recruits
}

/**
 *
 * \brief External invertebrate spawning (occurring by adults outside the model domain)
 *
 */
double Ecology_Do_External_InVert_Spawning(MSEBoxModel *bm, int species, int cohort, int do_debug, FILE *llogfp) {
	double MigSpawn = 0.0;
	int localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
	int flagmother = (int) (FunctGroupArray[species].speciesParams[flagmother_id]);
	double prop_mat = FunctGroupArray[species].scaled_FSPB[cohort];
	double spawn_active = FunctGroupArray[species].speciesParams[prop_matter_spawned_id];

	/* If spawn outside model and in first dynamic box then add in spawning due to migrants */
	if ((localised_recruit == external_reprod) && ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer))) {
		for (int ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
			MigSpawn = spawn_active * prop_mat * Migration[species][ij][cohort][DEN_id]; // In this case DEN is the total biomass of the migrating group

			/* Update biomass left in migrating cohort */
			if (flagmother < 0) {
				// If semelparous then all that spawned die
				Migration[species][ij][cohort][DEN_id] *= (1.0 - spawn_active);
			} else {
				// Only matter spawned lost
				Migration[species][ij][cohort][DEN_id] -= MigSpawn;
			}
		}
	}

	return MigSpawn;
}

/**
 * \brief: Invertebrate recruit function
 *
 */
double Ecology_Find_Invert_Recruits(MSEBoxModel *bm, int species, int stock_id, double plankton, FILE *llogfp) {
	int recruit_sp = (int) (FunctGroupArray[species].speciesParams[flagrecruit_id]);
	int localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
	int qid = EMBRYO[species].latest_in_queue;
	double step1, step2;
	double spawned_biomass = 0.0;
	double spawning_biomass = EMBRYO[species].Larvae[stock_id][qid];
	double pop_spawning_biomass = spawning_biomass;
	double stock_scalar1 = 1.0;
	double BHalpha_sp = FunctGroupArray[species].speciesParams[BHalpha_id];
	double BHbeta_sp = FunctGroupArray[species].speciesParams[BHbeta_id];
	double Ralpha_sp = FunctGroupArray[species].speciesParams[Ralpha_id];
	double Rbeta_sp = FunctGroupArray[species].speciesParams[Rbeta_id];
	double recover_mult_sp = FunctGroupArray[species].speciesParams[recover_mult_id];
	double recover_start_sp = FunctGroupArray[species].speciesParams[recover_start_id];

	if (localised_recruit) {
		pop_spawning_biomass = spawning_biomass;
	} else {
		stock_scalar1 = recSTOCK[species][stock_id];
		pop_spawning_biomass = bm->totfishpop[species] * stock_prop[species][stock_id];
	}

	switch (recruit_sp) {
	case no_recruit:
		quit("No such flagrecruit defined (i.e. value must be > 0)\n");
		break;
	case const_recruit: /* Fixed set of constants */
	case fixed_linear_recruit: /* Reproduction a fixed number per adult spawning - not really valid here */
	case chl_recruit: /* Proportional to primary productivity */
	case rand_recruit: /* Random - follows lognormal */
	case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
	case ts_recruit:/* Read in timeseries of recruitment */
		spawned_biomass = EMBRYO[species].Larvae[stock_id][qid];
		break;
	case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship */
	case SSB_BevHolt_recruit:
		spawned_biomass = (stock_scalar1 * BHalpha_sp * spawning_biomass) / (BHbeta_sp + pop_spawning_biomass);
		break;
	case BevHolt_rand_recruit: /* Spawn is based on Beverton Holt with lognormal variation and
	 dependence on plankton levels  - so uses spawn calculated above */
		step1 = Util_Logx_Result(-lognorm_mu, lognorm_sigma);
		step2 = ((stock_scalar1 * BHalpha_sp * spawning_biomass) / (BHbeta_sp + pop_spawning_biomass));
		spawned_biomass = step1 * step2 * (plankton / ref_chl);
		break;
	case recover_recruit: /* Spawn is allowed a recovery encouraging boost of recruits
	 after "recovery_span" years of depressed stock levels */
		spawned_biomass = (stock_scalar1 * BHalpha_sp * spawning_biomass / (BHbeta_sp + pop_spawning_biomass));

		if (recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))) {
			spawned_biomass *= recover_mult_sp;
			if (recover_help[species][1]) {
				fprintf(llogfp, "Time: %e, species %s has had a recovery event (spawned_biomass = %e)\n", bm->dayt, FunctGroupArray[species].groupCode, spawned_biomass);
				recover_help[species][1] = 0;
			}
		}
		break;
	case force_recover_recruit: /* Spawn has a pre-specified recovery encouraging boost of recruits */
		spawned_biomass = (stock_scalar1 * BHalpha_sp * spawning_biomass / (BHbeta_sp + pop_spawning_biomass));

		if ((bm->dayt >= recover_start_sp) && (bm->dayt <= (recover_start_sp + recover_subseq))) {
			spawned_biomass *= recover_mult_sp;
			fprintf(llogfp, "Time: %e, species %s has had a prescribed recovery event (spawned_biomass = %e)\n", bm->dayt, FunctGroupArray[species].groupCode, spawned_biomass);
		}

		//quit("No such flagrecruit defined for invertebrates (i.e. value must be > 0 and a value other than %d or %d)\n", recover_recruit,
		//		force_recover_recruit);
		break;
	case Ricker_recruit: /* Ricker */
		spawned_biomass = pop_spawning_biomass * exp(stock_scalar1 * Ralpha_sp * (1.0 - pop_spawning_biomass / Rbeta_sp));
		break;
	default:
		quit("No such flagrecruit defined for invertebrates - value must be between %d and %d or %d\n", const_recruit, BevHolt_rand_recruit, Ricker_recruit);
	}

	return spawned_biomass;

}

/**
 *	Routine to handle aging and spawning update for invertebrates -
 *	needs to be a global action so don't get erroneous weighting if migrating
 *
 */
void Ecology_Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp) {
	//int spawnupdate, ageupdate, done_something, cohort
	int sp, ij, k, n, pid;
	double biomass;
	int pred;


//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
//		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
//			if (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED_BIOMASS) {
//				done_something = 0;
//
//				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
//					/* Update cohort biomass ratios - ignoring delays due to larval periods */
//
//					spawnupdate = (int)(tempINVpopratio[sp][cohort][updatespawn_id]);
//					ageupdate = (int)(tempINVpopratio[sp][cohort][updateage_id]);
//
//					/* First if age and spawn simultaneously - juvenile and adult stages need updating */
//					if (spawnupdate && ageupdate) {
//
//						done_something++;
//
//					} else if (spawnupdate) {
//						/* Spawning only - juvenile only needs updating (adult ratio remains unchanged
//						 as added spawn to youngest class but aging flag shows not also aging here
//						 so unchanged) */
//
//						done_something++;
//
//					} else if (ageupdate) {
//						/* Aging only - juvenile and adult stages need updating (as no spawning flag then
//						 no new spawn yet so juvenile class is emptied) */
//
//						done_something++;
//
//					}
//				}
//			}
//		}
//	}

	/* Updating starting biomass for age structured invertebrate pools here */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			if ((FunctGroupArray[sp].isVertebrate == FALSE) && (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED_BIOMASS)) {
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
					for (ij = 0; ij < bm->nbox; ij++) {
						// Loop through each pelagic layer
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];
						}
						// Loop through each sediment layer
						for (k = 0; k < bm->boxes[ij].sm.nz; k++) {
							biomass += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];
						}
						// Loop over epibenthic layer
						if (FunctGroupArray[sp].habitatType == EPIFAUNA)
							biomass += bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
					}
				}
				bm->calcNstart[sp][expect_id] = biomass;
				bm->calcNstartPerPred[sp][expect_id] = biomass;
			}
		}
	}

	return;
}

/*
 * \brief Spatial distribution of invertebrate new recruits
 *
 */
void Find_Final_Invert_Recruit_Distribtuion(MSEBoxModel *bm, int species, double spawned_biomass, int stock_id, int wclayer, FILE *llogfp) {
	int recruit_outside = 0;
	int qid = EMBRYO[species].latest_in_queue;
	int localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
	int check_now = 0;
	double thisday = EMBRYO[species].Spawn_Now[expect_id];

	switch (localised_recruit) {
	case independent_recruit_distrib:
		/* If recruitment occurs within the model domain, assign final values
		 - checks to make sure distributions don't lead to artificial reseeding are
		 done on model initialisation on whenever the're reset (e.g. by movement, if
		 have localised recruitment) */
		EMBRYO[species].num_recruits[bm->current_box][wclayer][qid] = spawned_biomass * bm->recruit_hdistrib[bm->current_box][species];
		totrecruit[species][stock_id] += EMBRYO[species].num_recruits[bm->current_box][wclayer][qid];
		break;
	case at_parent_location:
		EMBRYO[species].num_recruits[bm->current_box][wclayer][qid] = spawned_biomass;
		totrecruit[species][stock_id] += EMBRYO[species].num_recruits[bm->current_box][wclayer][qid];
		break;
	case external_reprod:
		if ((thisday / 365.0) < 1.0)
			check_now = (int) (floor(thisday + 0.5));
		else
			check_now = (int) (floor((thisday / 365.0 - floor(thisday / 365.0)) * 365.0 + 0.5));

		if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
			/* If recruit outside model area and in first dynamic box then update
			 the Migration array */
			for (int ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
				recruit_outside = 0;
				for (int pid = 0; pid < adult_id + 1; pid++) {
					/* Migrate away and back within same calendar year */
					if ((MigrateBack[ij][pid][species] >= check_now) && (MigrateAway[ij][pid][species] <= check_now)) {
						recruit_outside = 1;
					}
					/* Migrate away one year and return the next */
					if ((MigrateAway[ij][pid][species] > MigrateBack[ij][pid][species]) && (MigrateBack[ij][pid][species] >= check_now)) {
						recruit_outside = 1;
					}
				}
				if (recruit_outside) {
					Migration[species][ij][0][DEN_id] += spawned_biomass;
					MIGrecruit[species][ij] = spawned_biomass;
				} else
					MIGrecruit[species][ij] = 0;
			}
			totrecruit[species][stock_id] = 0.0;
		}
		break;
	case larval_dispersal:
		EMBRYO[species].num_recruits[bm->current_box][wclayer][qid] = spawned_biomass * bm->larvaldistrib[bm->current_box][species];
		totrecruit[species][stock_id] += EMBRYO[species].num_recruits[bm->current_box][wclayer][qid];

		/* Takes larvae and distributes based on read in time series of distributions (updated in physical library)
		 num_recruits[bm->current_box][wclayer][species] = spawned_biomass * bm->larvaldistrib[bm->current_box][wclayer][d]

		 where temprec = totspawn * array_survivourship (conditioned on plankton and time in watercolumn to get from site A to B)
		 and larvaldistrib is proportion of spawn starting at site A that reaches site B after recruit period of time

		 For expanded case of larval_dispersal don't sum over layers and boxes to get temprec,
		 do num_recruits iterative allocation at time calc TotSpawn

		 May also want to include super expanded case where have Larvae as life history stage
		 and explicitly consider mortality and growth at each time step (so predation and
		 temperature dependent mortality explicitly represented)

		 totrecruit[species][stock_id] += num_recruits[bm->current_box][wclayer][species];
		 */
		break;
	default:
		quit("No such flaglocalrecruit defined for vertebrates (%d) - value must be between 0 and 3 currently\n", localised_recruit);
		break;
	}

}

/**
 * \brief Updating numbers of aging up through age classes. Also updating teh local distributions
 *
 */
void Update_Invert_Aging_Numbers(MSEBoxModel *bm, double *localWCTracers, int species, int cohort, int spawnchrt, int agechrt, int stock_id,
		double new_settled_biomass, double biomass_newly_mature, double spawning_biomass, int ij, int wclayer, int do_debug, FILE *llogfp) {
	double base_biomass = localWCTracers[FunctGroupArray[species].totNTracers[cohort]];
	int sp_AgeClassSize = (int)(FunctGroupArray[species].speciesParams[AgeClassSize_id]);
	int num_cohorts = FunctGroupArray[species].numCohorts - 1;

	base_biomass *= bm->boxes[ij].dz[wclayer] * bm->boxes[ij].area;

	/* Update age distributions within cohorts. Get absolute biomasses for
	 updating cohort biomass ratios (ignoring delays due to larval periods).
	 Actually update of PopRatio is done after all cells are complete and before next
	 time step by calling Update_Invert_Cohorts() from the main routine.
	 Also note that only include in the update if nonzero contributions.
	 */

	/* First age and spawn simultaneously */
	if (bm->flagagestruct) {
		/* If non-homogeneous distribution, update local distribution
		 - youngest group (i=0) already zeroed */
		for (int i = (sp_AgeClassSize - 1); i > 0; i--) {
			bm->tempPopRatio[stock_id][species][cohort][i] += (base_biomass - spawning_biomass)
					* FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][i - 1];
		}
		if (cohort < num_cohorts) {
			bm->tempPopRatio[stock_id][species][cohort + 1][0] += ((new_settled_biomass + biomass_newly_mature) * bm->boxes[ij].dz[wclayer]
					* bm->boxes[ij].area);
		}
	}

	/* Now update final tracer pool */
	localWCTracers[FunctGroupArray[species].totNTracers[cohort]] += new_settled_biomass - biomass_newly_mature - spawning_biomass;
	if (cohort < (FunctGroupArray[species].numCohorts - 1))
		localWCTracers[FunctGroupArray[species].totNTracers[cohort + 1]] += biomass_newly_mature;

	/**/
	if (bm->debug && (((bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->which_check == species))) {
		fprintf(llogfp, "Time: %e %s box%d-%d this_biom: %e, biom_end: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->current_box, bm->current_layer,
				base_biomass, localWCTracers[FunctGroupArray[species].totNTracers[cohort]]);
	}
	/**/

}

/*
 *	\brief Routine to handle aging update for invertebrates.
 *
 * TODO: May need to further update to be more like the "vertebrate" case
 */
void Update_Invert_Cohorts(MSEBoxModel *bm, int species, int stock_id, int maxstock_id, FILE *llogfp) {
	int i = 0, ij = 0, k = 0, n = 0, pid = 0, pred = 0, classize = 1, sp_recruitpeak = 0;
	double totksum = 0, sp_recruitRange = 0, biomass = 0, totsum = 0, maxvalue = 0;
	double sp_AgeClassSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];

	if ((int) (sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int) (sp_AgeClassSize);

	sp_recruitpeak = (int) (FunctGroupArray[species].speciesParams[flagrecpeak_id]);

	if (sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;


	for (int cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
		/* Update cohort biomass ratios - ignoring delays due to larval periods */

		if (classize == 1) {
			/* If an age class is a year class then should always just have a transference ratio of 1.0 */
			for (i = 0; i < maxstock_id; i++) {
				bm->tempPopRatio[i][species][cohort][0] = 1.0;
			}
			FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][0] = 1.0;
		} else {
			/* Check to see if animal has site attachment and non homogeneous populations */
			if (!bm->flaghomog_sp) {
				/* Nothing to do as want to keep local distributions unchanged */
			} else {
				/* Site attached case done box by box */
				totsum = 0;
				for (k = 0; k < classize; k++) {
					totsum += (bm->tempPopRatio[stock_id][species][cohort][k] + bm->agingMIG[species][cohort]);
				}

				if (!totsum)
					quit("%s-%d had ltotsum = 0\n", FunctGroupArray[species].groupCode, cohort);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for (k = 0; k < classize; k++) {
					if (!k) {
						/* If first slice of the ageclass then may have entrants from
						 the Migration array to consider */
						bm->tempPopRatio[stock_id][species][cohort][k] = (bm->tempPopRatio[stock_id][species][cohort][k] + bm->agingMIG[species][cohort]) / (totsum
								+ small_num);
					} else
						bm->tempPopRatio[stock_id][species][cohort][k] /= (totsum + small_num);

					if (bm->tempPopRatio[stock_id][species][cohort][k] > maxvalue)
						maxvalue = bm->tempPopRatio[stock_id][species][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				 cohorts are disproportinately lost and that not all individuals grow
				 equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for (k = 0; k < classize; k++) {
					if ((cohort || (!cohort && k)) && (bm->tempPopRatio[stock_id][species][cohort][k] < (maxvalue / sp_recruitRange))) {
						bm->tempPopRatio[stock_id][species][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempPopRatio[stock_id][species][cohort][k];
				}

				if (totksum != 1) {
					/* Renormalise */
					for (k = 0; k < classize; k++) {
						bm->tempPopRatio[stock_id][species][cohort][k] /= totksum;
					}
				}

				/* Set final age distribution */
				for (k = 0; k < classize; k++) {
					FunctGroupArray[species].boxPopRatio[bm->current_box][bm->current_layer][cohort][k] = bm->tempPopRatio[stock_id][species][cohort][k];
				}
			}
		}
	}

	/* Updating starting biomass for age structured invertebrate pools here */
	if ((FunctGroupArray[species].isVertebrate == FALSE) && (FunctGroupArray[species].groupAgeType == AGE_STRUCTURED_BIOMASS)) {
		bm->calcMnum[species][hist_id] = bm->calcMnum[species][expect_id];
		bm->calcFnum[species][hist_id] = bm->calcFnum[species][expect_id];
		bm->calcNstart[species][hist_id] = bm->calcNstart[species][expect_id];
		bm->calcNstartPerPred[species][hist_id] = bm->calcNstartPerPred[species][expect_id];
		bm->calcMnum[species][expect_id] = 0;
		bm->calcFnum[species][expect_id] = 0;
		FunctGroupArray[species].speciesParams[calcupdate_date_id] = bm->dayt;

		for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
			bm->calcMnumPerPred[species][pred][hist_id] = bm->calcMnumPerPred[species][pred][expect_id];
			bm->calcMnumPerPred[species][pred][expect_id] = 0;
		}

		/* Calculate total biomass  - note want biomass as we are dealing with the biomass pool groups. */
		biomass = 0;
		for (n = 0; n < FunctGroupArray[species].numCohorts; n++) {
			pid = FunctGroupArray[species].totNTracers[n];
			for (ij = 0; ij < bm->nbox; ij++) {
				// Loop through each pelagic layer
				for (k = 0; k < bm->boxes[ij].nz; k++) {
					biomass += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[species].habitatCoeffs[WC];
				}
				// Loop through each sediment layer
				for (k = 0; k < bm->boxes[ij].sm.nz; k++) {
					biomass += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[species].habitatCoeffs[SED];
				}
				// Loop over epibenthic layer
				if (FunctGroupArray[species].habitatCoeffs[EPIFAUNA] > 0)
					biomass += bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[species].habitatCoeffs[EPIFAUNA];
			}
		}
		bm->calcNstart[species][expect_id] = biomass;
		bm->calcNstartPerPred[species][expect_id] = biomass;
	}

	return;
}

