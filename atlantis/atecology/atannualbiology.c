/**
 * \file atannualbiology.c
 * \brief Biological processes that are done annually
 * \ingroup atEcology
 * \author Beth Fulton 	5/10/2005 CSIRO Marine Laboratories,  2005
 *
 *
 * 	Determines timing of annual events that will execute in main biological code
 *
 * <b>Revisions:</b>
 * 5/10/2005 Created from atannualbiology.c
 *
 * 12/10/2005 Corrected code to do with first round of wrapping
 * of reproduction (recruits in the pipeline), particularly
 * to do with those groups that have linear relationship
 * between pupping and adult abundance
 *
 * 24/2/2006 Rewrote vertebrate date determination in Annual_biology().
 * Added flagrandom so could switch off random factors. Added
 * initDATES and consistency checks to make sure don't have
 * artificial recruitment failure due to Wrap, WrapOld value mismatch.
 *
 * 3/4/2006 Moved handling of first year carry over recruits from
 * initBiology() to AnnualBiology()
 *
 * 26-05-2008 Bec Gorton
 * Changed all references from bm->VERTind to the tracer arrays associated with
 * each functional group.
 *
 * 02-10-2008 Bec Gorton
 * Removed references to jCEP and jPWN.
 *
 * 15/01/2009 Bec Gorton
 * Rewrote all code to loop over all the functional groups.
 * Created the Init_Vert_Spawning and Calculate_Migration_Dates functions.
 *
 * 16-01-2009 Bec Gorton
 * Added code to check the flagrandom flag in the invertegrate
 * migration date code. Previously this was not checked and a random
 * value was always added.
 *
 * 03-04-2009 Bec Gorton
 * Fixed a bug in a fprintf statement in Annual_biology.
 *
 * 03-06-2009 Bec Gorton
 * Added a additional debugging option to the Annual_biology function. When
 * bm->debug == debug_prey_biology_process is true do_debug will be set to true.
 *
 * 16-02-2010 Bec Gorton
 * Renamed the KMIGa array to KMIG.
 * 
 * 08-02-2012 Bec Gorton
 * Added a check on flagRandom before we add a random value to the invertebrate spawning and
 * aging dates. This makes testing easier.
 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <atecology.h>

/**
 * prototypes for static functions that are only defined in this file.
 */
static void Init_Mortality_Estimates(MSEBoxModel *bm);
static void Init_Vert_Spawning(MSEBoxModel *bm, FILE *llogfp, int do_debug, int sp);
static void Calculate_Migration_Dates(MSEBoxModel *bm, FILE *llogfp, int sp, int cohort, int migrationID, int do_debug);
static void Scale_Group_Size(MSEBoxModel *bm, FILE *llogfp);

/**
 *	\brief This routine resets any annual biological processes (done 1st day of the year)
 *	It is called by main() in the transport module.
 *
 *	For each active vertebrate and immigrating invert:<br>
 *	<ul>
 *	<li>Find the spawning date</li>
 *	<li>Find start and end dates of recruitment and the recruitment period.</li>
 *	<li>Populate the MigrateAway and MigrateReturn arrays.</li>
 *	</ul>
 *	@param t  current time  (seconds)
 *	@param dt time range
 *	@param llogfp The model log file
 *
 *  Outputs :
 *  New spawning and migration times
 */
void Ecology_Annual(MSEBoxModel *bm, FILE *llogfp) {

	double temp1, real_mig_length;
	int b, sp, Time_Spawn_sp, VarTime1, sp_Migrate_Time, sp_Migrate_Return, Time_Age_sp, cohort, do_debug, migrationID;
	int sp_migrate;

	if (bm->debug && ((bm->debug == debug_migrate) || (bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_recruit) || (bm->debug
			== debug_prey_biology_process))) {
		do_debug = 1;
	} else
		do_debug = 0;

	if (verbose > 0)
		printf("First day of year so annual events are done first\n");

	/* First day of the year stuff. Note years go from day 0 to day	364 NOT day 1 to day 365! */

	/* Setup new variable spawning and recruitment lengths and update old ones
	 if recruitment spans 1st day of the yr */
	if (verbose > 0) {
		printf("Spawning and migration dates are sorted out for vertebrates\n");
		//fprintf(llogfp, "Spawning and migration dates are sorted out for vertebrates\n");
	}

	/* Done like this to get the drandom calls in the same order as the orginal code so that we get consistent results */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

		/* Check that the group is on */
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			switch (FunctGroupArray[sp].groupAgeType) {
			case AGE_STRUCTURED:

				/* Initialise the vertebrate spawning dates */
				Init_Vert_Spawning(bm, llogfp, do_debug, sp);

				for (cohort = 0; cohort < 2; cohort++) {
					/* Loop through each possible migration and calculate the migration dates */
					//for(migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++){
					for (migrationID = 0; migrationID < bm->K_num_migout; migrationID++) {

						sp_migrate = FALSE;
						MigrateAway[migrationID][cohort][sp] = 366;
						MigrateBack[migrationID][cohort][sp] = 366;

						/* If the period of this migration is not positive then move on to the next migration */
						if (MigrateIO[sp][cohort][migrationID][Period_id] > 0)
							sp_migrate = TRUE;

						sp_Migrate_Time = (int) (MigrateIO[sp][cohort][migrationID][Time_id]);
						sp_Migrate_Return = (int) (MigrateIO[sp][cohort][migrationID][Return_id]);

						/* Check for zero length migrations */
						if (sp_Migrate_Time < sp_Migrate_Return) {
							real_mig_length = sp_Migrate_Return - sp_Migrate_Time;
						} else if (sp_Migrate_Time > sp_Migrate_Return) {
							real_mig_length = sp_Migrate_Return + 364 - sp_Migrate_Time;
						} else
							real_mig_length = 0;

						/* If the real_mig_length value is not greater than one move onto the next migration */
						if (fabs(real_mig_length) <= 1)
							sp_migrate = FALSE;

						if (do_debug && (sp == bm->which_check)) {
							fprintf(llogfp, "%s-%d migrate_sp%d: %d, T%d: %d, R%d: %d, mig_length: %e\n", FunctGroupArray[sp].groupCode, cohort, migrationID,
									sp_migrate, migrationID, sp_Migrate_Time, migrationID, sp_Migrate_Return, real_mig_length);
						}

						/* If assuming migrants just emerge into the model domain at the correct size */
						if (sp_migrate == TRUE) {
							if (!bm->flagavgmig && !cohort) {
								for (b = 0; b < FunctGroupArray[sp].numCohorts; b++) {
									Migration[sp][migrationID][b][SN_id] = KMIG[sp][b][SN_id];
									Migration[sp][migrationID][b][RN_id] = KMIG[sp][b][RN_id];

									/*
									 if(do_debug && (sp == bm->which_check)){

									 fprintf(llogfp,"Reset %s-%d SN and RN to values in KMIG array (%e and %e)\n",
									 FunctGroupArray[sp].groupCode, b, KMIG[sp][b][SN_id], KMIG[sp][b][RN_id]);
									 }
									 */
								}
							}

							/* And finally calculate the migration dates */
							Calculate_Migration_Dates(bm, llogfp, sp, cohort, migrationID, do_debug);
						}
					}
				}

				break;
			case BIOMASS:
				/* Do nothing handled above */
				break;
			case AGE_STRUCTURED_BIOMASS:
				/* Do nothing handled above */
				break;
			}
		}
	}

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

		/* Check that the group is on */
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			switch (FunctGroupArray[sp].groupAgeType) {
			case AGE_STRUCTURED:
				/* Do nothing handled above */
				break;
			case BIOMASS:
				/* Do nothing handled below */
				break;
			case AGE_STRUCTURED_BIOMASS:

				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
					/* Get base parameter values */
					Time_Age_sp = FunctGroupArray[sp].cohortSpeciesParams[cohort][Time_Age_id];
					Time_Spawn_sp = FunctGroupArray[sp].cohortSpeciesParams[cohort][Time_Spawn_id];

					if (bm->flagrandom) {
						temp1 = drandom(-14.0, 14.0);
						if (temp1 < 0.0)
							VarTime1 = (int) (ceil(temp1 - 0.5));
						else
							VarTime1 = (int) (floor(temp1 + 0.5));
					}else{
						VarTime1 = 0;
					}

					FunctGroupArray[sp].SpawnNow[cohort] = Time_Spawn_sp + VarTime1;
					if (FunctGroupArray[sp].SpawnNow[cohort] < 0)
						FunctGroupArray[sp].SpawnNow[cohort] = Time_Spawn_sp + VarTime1;	/* do nothing */
					else if (FunctGroupArray[sp].SpawnNow[cohort] <= 2)
						FunctGroupArray[sp].SpawnNow[cohort] = 2;
					else if (FunctGroupArray[sp].SpawnNow[cohort] >= 364)
						FunctGroupArray[sp].SpawnNow[cohort] = 363;

					/* Use same random variation so "simultaneous" aging and spawning
					 don't get out of step (which is a problem for biomass pool groups */
					FunctGroupArray[sp].AgeNow[cohort] = Time_Age_sp + VarTime1;
					if (FunctGroupArray[sp].AgeNow[cohort] < 0)
						FunctGroupArray[sp].AgeNow[cohort] = Time_Age_sp + VarTime1;	/* do nothing */
					else if (FunctGroupArray[sp].AgeNow[cohort] <= 2)
						FunctGroupArray[sp].AgeNow[cohort] = 2;
					else if (FunctGroupArray[sp].AgeNow[cohort] >= 364)
						FunctGroupArray[sp].AgeNow[cohort] = 363;

					/* Loop through each possible migration and calcule the migration dates */
					for (migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++)
						Calculate_Migration_Dates(bm, llogfp, sp, cohort, migrationID, do_debug);

					if (do_debug && (sp == bm->which_check)) {
						fprintf(llogfp, "%s-%d SpawnNow = %d, AgeNow = %d\n", FunctGroupArray[sp].groupCode, cohort, FunctGroupArray[sp].SpawnNow[cohort],
								FunctGroupArray[sp].AgeNow[cohort]);
					}

				}
				break;
			}
		}
	}

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

		/* Check that the group is on */
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			switch (FunctGroupArray[sp].groupAgeType) {
			case AGE_STRUCTURED:
				/* Do nothing handled above*/
				break;
			case BIOMASS:
				/* Loop through each possible migration and calcule the migration dates */
				for (migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++)
					Calculate_Migration_Dates(bm, llogfp, sp, 0, migrationID, do_debug);

				break;
			case AGE_STRUCTURED_BIOMASS:

				/* Do nothing handled above */
				break;
			}
		}
	}

	/* Its no longer the first year to set the first_year flag to false */
	first_year = 0;

	/* Write out annual stock size file */
	Ecology_Calculate_Total_Abundance(bm, bm->dt, -1, llogfp);

	/* Initialse mortality estimate arrays */
	Init_Mortality_Estimates(bm);

	/* Scale the groups size (sn and rn values) */
	Scale_Group_Size(bm, llogfp);

	return;
}

/**
 *	\brief This routine resets any mortality arrays so can estimate natural
 *  mortality for output. (NB: in some cases some of these already reset
 *  in Assess_Psuedo_Estimate_Prm())
 *
 */

static void Init_Mortality_Estimates(MSEBoxModel *bm) {
	int sp, pred;

	/* Re-initialise mortality array for biomass pool invertebrates */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		/* For biomass pool invertebrates store starting biomass */
		if ((FunctGroupArray[sp].isVertebrate == FALSE) && (FunctGroupArray[sp].groupAgeType == BIOMASS)) {
			bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
			bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
			bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
			bm->calcNstartPerPred[sp][hist_id] = bm->calcNstartPerPred[sp][expect_id];
			bm->calcMnum[sp][expect_id] = 0;
			bm->calcFnum[sp][expect_id] = 0;
			FunctGroupArray[sp].speciesParams[calcupdate_date_id] = 0.0;
			bm->calcNstart[sp][expect_id] = bm->totbiom[sp];
			bm->calcNstartPerPred[sp][expect_id] = bm->totbiom[sp];
			for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
				bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				bm->calcMnumPerPred[sp][pred][expect_id] = 0;
			}
		}
	}
	return;
}

/**
 * \brief Initialise the vertebrate spawning dates.
 *
 *
 *
 *
 */
static void Init_Vert_Spawning(MSEBoxModel *bm, FILE *llogfp, int do_debug, int sp) {
	double temp1, temp2, sumnzj1, sumnzj2, vertdistrib, maxstock, AgeClassSize_sp;
	int nboxes = bm->nbox;
	int nlayers = bm->wcnz;
	int i, j, k, b, layerk, Time_Spawn_sp, Recruit_Period_sp, Recruit_Time_sp, den, VarTime1, VarTime2, stock_id = 0, diffdeep, cohort, flagdem, recruit_sp,
			age_mat, diff, relk;
	double *adults_spawning = (double *) alloc1d(bm->K_num_stocks_per_sp);

	do_debug = 1;

	Time_Spawn_sp = (int) (FunctGroupArray[sp].cohortSpeciesParams[0][Time_Spawn_id]);
	Recruit_Period_sp = (int) (FunctGroupArray[sp].speciesParams[Recruit_Period_id]);
	Recruit_Time_sp = (int) (FunctGroupArray[sp].speciesParams[Recruit_Time_id]);

	AgeClassSize_sp = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	flagdem = (int) (FunctGroupArray[sp].speciesParams[flagdem_id]);
	recruit_sp = (int) (FunctGroupArray[sp].speciesParams[flagrecruit_id]);
	age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);

	if (bm->flagrandom) {
		temp1 = drandom(-14.0, 14.0);
		if (temp1 < 0.0)
			VarTime1 = (int) (ceil(temp1 - 0.5));
		else
			VarTime1 = (int) (floor(temp1 + 0.5));
		temp2 = drandom(-7.0, 7.0);
		if (temp2 < 0.0)
			VarTime2 = (int) (ceil(temp2 - 0.5));
		else
			VarTime2 = (int) (floor(temp2 + 0.5));
	} else {
		VarTime1 = 0;
		VarTime2 = 0;
	}
	/* Find spawning date */
	Spawn_Now[sp] = Time_Spawn_sp + VarTime1;
	if (Spawn_Now[sp] <= 2)
		Spawn_Now[sp] = 2;
	else if (Spawn_Now[sp] >= 364)
		Spawn_Now[sp] = 363;

	/* Find dates of recruitment (beginning and end) */
	if (!first_year) // If not the first year of the run then take on previous values
		StartDayOld[sp] = StartDay[sp];
	StartDay[sp] = Spawn_Now[sp] + Recruit_Time_sp + VarTime2;

	if (bm->debug == debug_recruit) {
		fprintf(llogfp, "%s StartDay: %d, SpawnNow: %d, RecTime: %d, VarTime: %d\n", FunctGroupArray[sp].groupCode, StartDay[sp], Spawn_Now[sp],
				Recruit_Time_sp, VarTime2);
	}

	if (StartDay[sp] < Spawn_Now[sp])
		StartDay[sp] = Spawn_Now[sp];

	if (!first_year) { // If not the first year of the run then take on previous values
		EndDayOld[sp] = EndDay[sp];
		WrapOld[sp] = Wrap[sp];
		for (stock_id = 0; stock_id < bm->K_num_stocks_per_sp; stock_id++) {
			VERTembryoOld[sp][stock_id] = VERTembryo[sp][stock_id];
		}
		for (i = 0; i < nboxes; i++) {
			for (j = 0; j < nlayers; j++) {
				num_recruits_old[i][j][sp] = num_recruits[i][j][sp];
			}
		}
	}
	EndDay[sp] = StartDay[sp] + Recruit_Period_sp;

	if (bm->debug == debug_recruit) {
		fprintf(llogfp, "%s EndDay: %d, StartDay: %d, RecPeriod: %d\n", FunctGroupArray[sp].groupCode, EndDay[sp], StartDay[sp], Recruit_Period_sp);
	}

	if (EndDay[sp] > 364) {
		if ((StartDay[sp] < 362) && (EndDay[sp] - 364 < 30)) {
			EndDay[sp] = 363;
			Wrap[sp] = 0;
		} else {
			Wrap[sp] = 1;
			EndDay[sp] -= 364;
		}

		if (EndDay[sp] > 364)
			EndDay[sp] = 363;
	} else
		Wrap[sp] = 0;

	if (StartDay[sp] > 364)
		StartDay[sp] -= 364;

	if (StartDay[sp] < 0)
		StartDay[sp] = 0;

	if (first_year) // If the first year of the run set to current values
		StartDayOld[sp] = StartDay[sp];

	/* Get initial first year number of recruits */
	if (first_year) { // If the first year of the run set to current values
		EndDayOld[sp] = EndDay[sp];
		WrapOld[sp] = Wrap[sp];

		if (WrapOld[sp]) {
			/* If a vertebrate using fixed_linear_recruit need to get entire adult
			 population to see total recruits produced - can't base it on local
			 population as adults and juveniles spatial disjunct */
			if (recruit_sp != fixed_linear_recruit) {
				for (stock_id = 0; stock_id < bm->K_num_stocks_per_sp; stock_id++) {
					adults_spawning[stock_id] = 1.0;
				}
			} else {
				for (stock_id = 0; stock_id < bm->K_num_stocks_per_sp; stock_id++) {
					adults_spawning[stock_id] = 0.0;
				}
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

					/* Start with Migrants */
					if (cohort < age_mat)
						i = 0;
					else
						i = 1;

					/* Assume from first migrant group only */
					stock_id = (int) (MigrateIO[sp][i][0][returnstock_id]) - 1;
					if (stock_id < 0) {
						/* Homogeneously spread across stocks */
						maxstock = FunctGroupArray[sp].speciesParams[numstock_id];
						for (j = 0; j < maxstock; j++)
							adults_spawning[j] += FunctGroupArray[sp].scaled_FSPB[cohort] * (KMIG[sp][cohort][DEN_id] / maxstock);
					} else
						/* Directed to a specific stock */
						adults_spawning[stock_id] += FunctGroupArray[sp].scaled_FSPB[cohort] * KMIG[sp][cohort][DEN_id];

					/* Now do those inside the model domain */
					den = FunctGroupArray[sp].NumsTracers[cohort];

					for (i = 0; i < nboxes; i++) {
						diff = bm->wcnz - bm->boxes[i].nz;
						for (j = 0; j < bm->boxes[i].nz; j++) {
							relk = j + diff;
							stock_id = Util_Get_Current_Stock_Index(bm, sp, i, relk);

							adults_spawning[stock_id] += FunctGroupArray[sp].scaled_FSPB[cohort] * bm->boxes[i].tr[j][den];
						}
					}
				}

				/* Initialuse VERTembryoOld for use below */
				for (stock_id = 0; stock_id < bm->K_num_stocks_per_sp; stock_id++) {
					VERTembryoOld[sp][stock_id] = 0;
				}
			}

			/* Get actual number of recruits arriving and their settlement sites */
			for (i = 0; i < nboxes; i++) {
				diff = bm->wcnz - bm->boxes[i].nz;
				for (j = 0; j < bm->boxes[i].nz; j++) {
					if (bm->boxes[i].nz < nlayers) {
						diffdeep = nlayers - bm->boxes[i].nz;
						sumnzj1 = 0.0;
						sumnzj2 = 0.0;
						for (k = 0; k < bm->boxes[i].nz; k++) {
							layerk = k + diffdeep - 1;
							sumnzj1 += recruit_vdistrib[layerk][sp];
							sumnzj2 += recruit_vdistrib[k][sp];
						}
						if (sumnzj1 < sumnzj2) {
							vertdistrib = recruit_vdistrib[j][sp] / sumnzj2;
						} else if (!sumnzj1) {
							/* If demersal and on the bottom */
							if (flagdem && (j == 0)) {
								vertdistrib = 1;
								/* If pelagic and at the surface */
							} else if (!flagdem && (j == bm->boxes[i].nz - 1)) {
								vertdistrib = 1;
							} else
								vertdistrib = 0;
						} else {
							layerk = j + diffdeep - 1;
							vertdistrib = recruit_vdistrib[layerk][sp] / sumnzj1;
						}
					} else
						vertdistrib = recruit_vdistrib[j][sp];

					relk = j + diff;
					stock_id = Util_Get_Current_Stock_Index(bm, sp, i, relk);

					/* If not fixed_linear_recruit then adults_spawning = 1.0
					 so effectively just spreading recruits read-in voa KDENR
					 across the model domain (boxes and layers). If
					 fixed_linear_recruit is in use then adults_spawning
					 is the number spawning so scaling pups)per_adult by number
					 of adults to get the final numbers produced */
					num_recruits_old[i][j][sp] = KDENR[sp][stock_id] * adults_spawning[stock_id] * vertdistrib * bm->recruit_hdistrib[i][sp];

					/* Update total number of potential recruits
					 that were spawned last year (before model began)
					 and arriving this year (first year of model run).
					 All potential recruits spawned year one will
					 happen explicitly in the run so no calculations
					 needed here - or will end up with too many of them!!!! */
					VERTembryoOld[sp][stock_id] += num_recruits_old[i][j][sp];

					if (do_debug && (sp == bm->which_check)) {
						fprintf(
								llogfp,
								"%s, num_recruits_old_start-%d-%d: %e, VERTembryo%s-%d: %e (old: %e), KDENR: %e, adults_spawning: %e, vertdistrib: %e, bm->recruit_hdistrib%d-%s: %e\n",
								FunctGroupArray[sp].groupCode, i, j, num_recruits_old[i][j][sp], FunctGroupArray[sp].groupCode, stock_id,
								VERTembryo[sp][stock_id], VERTembryoOld[sp][stock_id], KDENR[sp][stock_id], adults_spawning[stock_id], vertdistrib, i,
								FunctGroupArray[sp].groupCode, bm->recruit_hdistrib[i][sp]);
					}

				}
			}
		}

		/* Reset all VERTembryo - if wrapped then covered by VERTembryoOld
		 and if not wrapped then need to be calculated a fresh anyway
		 */
		for (b = 0; b < bm->K_num_stocks_per_sp; b++) {
			VERTembryo[sp][b] = 0;
		}
	}

	/* Find the recruit period */
	if (!first_year) // If not the first year of the run then take on previous values
		RecruitPeriodOld[sp] = RecruitPeriod[sp];

	if (StartDay[sp] > EndDay[sp])
		RecruitPeriod[sp] = EndDay[sp] + 364 - StartDay[sp];
	else
		RecruitPeriod[sp] = EndDay[sp] - StartDay[sp];

	if (RecruitPeriod[sp] < 1)
		RecruitPeriod[sp] = 1;

	if (first_year) // If the first year of the run set to current values
		RecruitPeriodOld[sp] = RecruitPeriod[sp];

	/* Find date of aging */
	if (AgeClassSize_sp >= 1) {
		if (WrapOld[sp])
			Age_Now[sp] = StartDayOld[sp] - 1;
		else
			Age_Now[sp] = StartDay[sp] - 1;
	} else
		Age_Now[sp] = (int) floor(ROUNDGUARD + (364.0 * AgeClassSize_sp));

	if (Age_Now[sp] < 1)
		Age_Now[sp] = 1;

	/* Check dates sensible */
	if ((Age_Now[sp] > 364) || (StartDay[sp] > 364) || (StartDayOld[sp] > 364) || (EndDay[sp] > 364) || (EndDayOld[sp] > 364)) {
		fprintf(llogfp,
				"%s Spawn_Now: %d, StartDay: %d, StartDayOld: %d, RecruitPeriod: %d, RecruitPeriodOld: %d, EndDay: %d, EndDayOld: %d, Wrap: %d, WrapOld: %d\n",
				FunctGroupArray[sp].groupCode, Spawn_Now[sp], StartDay[sp], StartDayOld[sp], RecruitPeriod[sp], RecruitPeriodOld[sp], EndDay[sp],
				EndDayOld[sp], Wrap[sp], WrapOld[sp]);
		printf("%s Spawn_Now: %d, StartDay: %d, StartDayOld: %d, RecruitPeriod: %d, RecruitPeriodOld: %d, EndDay: %d, EndDayOld: %d, Wrap: %d, WrapOld: %d\n",
				FunctGroupArray[sp].groupCode, Spawn_Now[sp], StartDay[sp], StartDayOld[sp], RecruitPeriod[sp], RecruitPeriodOld[sp], EndDay[sp],
				EndDayOld[sp], Wrap[sp], WrapOld[sp]);
		quit("There was a spawning/aging date foul up in Annual_biology for %s see log file for details\n", FunctGroupArray[sp].groupCode);
	}

	/* Calibration helper messages */
	if (do_debug && (bm->which_check == sp)) {
		fprintf(llogfp, "%s StartDay: %d, StartDayOld: %d, RecruitPeriod: %d, RecruitPeriodOld: %d, EndDay: %d, EndDayOld: %d, Wrap: %d, WrapOld: %d, Age_now: %d\n",
				FunctGroupArray[sp].groupCode, StartDay[sp], StartDayOld[sp], RecruitPeriod[sp], RecruitPeriodOld[sp], EndDay[sp], EndDayOld[sp], Wrap[sp],
				WrapOld[sp], Age_Now[sp]);
		for (stock_id = 0; stock_id < bm->K_num_stocks_per_sp; stock_id++) {
			fprintf(llogfp, "%s stock: %d VERTembryo: %e VERTembryoOld: %e\n", FunctGroupArray[sp].groupCode, stock_id, VERTembryo[sp][stock_id],
					VERTembryoOld[sp][stock_id]);
		}
	}

	/* Store first year info and correct subsequent years if necessary */
	if (first_year) {
		initDATES[sp][startday_id] = StartDay[sp];
		initDATES[sp][endday_id] = EndDay[sp];
		initDATES[sp][ageday_id] = Age_Now[sp];
		initDATES[sp][recdays_id] = RecruitPeriod[sp];
		initDATES[sp][wrapon_id] = Wrap[sp];
	} else {
		/* Getting wrapping mis-match so reset to initial state
		 (if aging about day 1 of the year then sometimes will wrap,
		 sometimes won't. Unfortunately causes problems within
		 aging model if have a calendar year where no recruits arrive,
		 so safer with this reset( */
		if (Wrap[sp] != initDATES[sp][wrapon_id]) {
			StartDay[sp] = initDATES[sp][startday_id];
			EndDay[sp] = initDATES[sp][endday_id];
			Age_Now[sp] = initDATES[sp][ageday_id];
			RecruitPeriod[sp] = initDATES[sp][recdays_id];
			Wrap[sp] = initDATES[sp][wrapon_id];

			fprintf(llogfp, "Time: %e, %s had recruitdate etc reset as had wrapping mismatch (not a problem just for info sake)\n", bm->dayt,
					FunctGroupArray[sp].groupCode);
			fprintf(llogfp, "Now AgeDate: %d, SpawnDate: %d, RecruitDate:%d, EndDate: %d, (Wrap: %d, WrapOld: %d) RecruitPeriod: %d\n", Age_Now[sp],
					Spawn_Now[sp], StartDay[sp], EndDay[sp], Wrap[sp], WrapOld[sp], RecruitPeriod[sp]);
		}
	}

	free1d(adults_spawning);
	/* Final check on consistency */
	if (Wrap[sp] != WrapOld[sp])
		quit("Time: %e, %s had wrap mismatch even after reallocation\n", bm->dayt, FunctGroupArray[sp].groupCode);
}

/**
 * \brief Calculate the migration dates of the given species, cohort and migrationID combination.
 * The resulting values are stored in the MigrateAway and MigrateBack arrays.
 * If the species is the bm->which_Check species and we are debuging this code messages
 * are written to the log file.
 *
 *
 */
static void Calculate_Migration_Dates(MSEBoxModel *bm, FILE *llogfp, int sp, int cohort, int migrationID, int do_debug) {
	int sp_Migrate_Time, sp_Migrate_Return, mig_window, VarTime4, VarTime3;
	double temp3, temp4;

	sp_Migrate_Time = (int) (MigrateIO[sp][cohort][migrationID][Time_id]);
	sp_Migrate_Return = (int) (MigrateIO[sp][cohort][migrationID][Return_id]);

	mig_window = (int) floor(ROUNDGUARD + (min(14.0, (abs(sp_Migrate_Return - sp_Migrate_Time) / 2.0))));
	if (bm->flagrandom) {
		temp3 = drandom(-mig_window, mig_window);
		if (temp3 < 0.0)
			VarTime3 = (int) (ceil(temp3 - 0.5));
		else
			VarTime3 = (int) (floor(temp3 + 0.5));

		temp4 = drandom(-mig_window, mig_window);
		if (temp4 < 0.0)
			VarTime4 = (int) (ceil(temp4 - 0.5));
		else
			VarTime4 = (int) (floor(temp4 + 0.5));
	} else {
		VarTime3 = 0;
		VarTime4 = 0;
	}
	MigrateAway[migrationID][cohort][sp] = sp_Migrate_Time + VarTime3;
	MigrateBack[migrationID][cohort][sp] = sp_Migrate_Return + VarTime4;

	if (MigrateAway[migrationID][cohort][sp] > 364)
		MigrateAway[migrationID][cohort][sp] = MigrateAway[migrationID][cohort][sp] - 364;
	if (MigrateBack[migrationID][cohort][sp] > 364)
		MigrateBack[migrationID][cohort][sp] = MigrateBack[migrationID][cohort][sp] - 364;
	if (MigrateAway[migrationID][cohort][sp] < 1)
		MigrateAway[migrationID][cohort][sp] = 1;
	if (MigrateBack[migrationID][cohort][sp] < 1)
		MigrateBack[migrationID][cohort][sp] = 1;

	if ((MigrateAway[migrationID][cohort][sp] > MigrateBack[migrationID][cohort][sp]) && (sp_Migrate_Return > sp_Migrate_Time)) {
		MigrateAway[migrationID][cohort][sp] = sp_Migrate_Time;
		MigrateBack[migrationID][cohort][sp] = sp_Migrate_Return;
	} else if ((MigrateBack[migrationID][cohort][sp] > MigrateAway[migrationID][cohort][sp]) && (sp_Migrate_Return < sp_Migrate_Time)) {
		MigrateAway[migrationID][cohort][sp] = sp_Migrate_Time;
		MigrateBack[migrationID][cohort][sp] = sp_Migrate_Return;
	}

	if ((do_debug && (sp == bm->which_check)) || (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)) {
		fprintf(
				llogfp,
				"sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (migwindow%d: %d, VarTime3: %d, sp_Migrate%d_Time: %d, VarTime4: %d, sp_Migrate%d_Return: %d)\n",
				FunctGroupArray[sp].groupCode, cohort, migrationID, MigrateAway[migrationID][cohort][sp], migrationID, MigrateBack[migrationID][cohort][sp],
				migrationID, mig_window, VarTime3, migrationID, sp_Migrate_Time, VarTime4, migrationID, sp_Migrate_Return);
	}
}

/**
 * \brief Scale the group size based on scaler values read in from the SizeChange ts forcing input file.
 *
 *
 *
 */
void Scale_Group_Size(MSEBoxModel *bm, FILE *llogfp){

	int sp;
	int size_scale_index;
	int cohort;
	int b, k, sn, rn;
	double sizeScaler;

	if(verbose > 2)
		printf("Scaling group size\n");
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isVertebrate == TRUE){

			for(cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++){

				size_scale_index = bm->scaling_indices[size_scale_id][sp][cohort];

				if(size_scale_index > -1){
					printf("bm->scaling_indices[%d][%d][%d] = %d\n",size_scale_id, sp, cohort, bm->scaling_indices[size_scale_id][sp][cohort]);

					sizeScaler = tsEval(bm->tsSizeChange, size_scale_index, bm->t);


					if(fabs(sizeScaler - 1.0) > 1e-100){
						sn = FunctGroupArray[sp].structNTracers[cohort];
						rn = FunctGroupArray[sp].resNTracers[cohort];

						for(b = 0; b < bm->nbox; b++){
							if(bm->boxes[b].type != BOUNDARY){
								/* Cover the wc tracers first */

								// Loop through each wc layer
								for (k=0; k<bm->boxes[b].nz; k++) {
									fprintf(llogfp, "Before - sizeScaler = %e\n", sizeScaler);
									fprintf(llogfp, "%s:%d bm->boxes[%d].tr[%d][sn] = %e\n", FunctGroupArray[sp].groupCode, cohort, b, k, bm->boxes[b].tr[k][sn]);
									fprintf(llogfp, "%s:%d bm->boxes[%d].tr[%d][rn] = %e\n", FunctGroupArray[sp].groupCode, cohort, b, k, bm->boxes[b].tr[k][rn]);
									bm->boxes[b].tr[k][sn] = bm->boxes[b].tr[k][sn] * sizeScaler;
									bm->boxes[b].tr[k][rn] = bm->boxes[b].tr[k][rn] * sizeScaler;
									fprintf(llogfp, "After\n");
									fprintf(llogfp, "%s:%d bm->boxes[%d].tr[%d][sn] = %e\n", FunctGroupArray[sp].groupCode, cohort, b, k, bm->boxes[b].tr[k][sn]);
									fprintf(llogfp, "%s:%d bm->boxes[%d].tr[%d][rn] = %e\n", FunctGroupArray[sp].groupCode, cohort, b, k, bm->boxes[b].tr[k][rn]);
								}
								/* No support for SED or EPI yet */
							}
						}
					}
				}
			}
		}
	}
}
