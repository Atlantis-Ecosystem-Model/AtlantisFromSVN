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
	int b, sp, Time_Spawn_sp, VarTime1, sp_Migrate_Time, sp_Migrate_Return, Time_Age_sp, qid, aid;
	int cohort, do_debug, migrationID, stage, age_mat;
	int sp_migrate, basecohort, ngene;
	int newdim, olddim;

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

				for (cohort = 0; cohort < FunctGroupArray[sp].numStages; cohort++) {
					/* Loop through each possible migration and calculate the migration dates */
					//for (migrationID = 0; migrationID < bm->K_num_migout; migrationID++) {
					for(migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++){

						sp_migrate = FALSE;
						MIGRATION[sp].Leave_Now[cohort][migrationID] = 366;
						MIGRATION[sp].Return_Now[cohort][migrationID] = 366;

						/* If the period of this migration is not positive then move on to the next migration */
						if (MIGRATION[sp].Period[cohort][migrationID] > 0)
							sp_migrate = TRUE;

						sp_Migrate_Time = (int) (MIGRATION[sp].StartDay[cohort][migrationID]);
						sp_Migrate_Return = (int) (MIGRATION[sp].EndDay[cohort][migrationID]);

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
								for (b = 0; b < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; b++) {
									basecohort = floor(b / FunctGroupArray[sp].numGeneTypes);
									MIGRATION[sp].SN[b][migrationID] = MIGRATION[sp].SN[basecohort][migrationID];
									MIGRATION[sp].RN[b][migrationID] = MIGRATION[sp].RN[basecohort][migrationID];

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
			case BIOMASS:
				/* Do nothing handled below */
				break;
			case AGE_STRUCTURED_BIOMASS:
				if (first_year) {
					EMBRYO[sp].next_spawn = 366;
					EMBRYO[sp].next_age = 366;
				} else {
					EMBRYO[sp].latest_in_spawn_queue++;
				}

				qid = EMBRYO[sp].latest_in_spawn_queue;
				if( qid >= (EMBRYO[sp].num_in_spawn_queue + 1) ) {
					newdim = EMBRYO[sp].latest_in_spawn_queue + 1;
					olddim = EMBRYO[sp].num_in_spawn_queue;
					cohort = FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes;
					EMBRYO[sp].Spawn_Now = Util_ReAlloc_2D_Int(newdim, olddim, cohort, cohort, EMBRYO[sp].Spawn_Now, 0);
					EMBRYO[sp].num_in_spawn_queue = newdim;
				}
				for (ngene = 0; ngene < FunctGroupArray[sp].numGeneTypes; ngene++) {
					if (bm->flagrandom) {
						temp1 = drandom(-14.0, 14.0);
						if (temp1 < 0.0)
							VarTime1 = (int) (ceil(temp1 - 0.5));
						else
							VarTime1 = (int) (floor(temp1 + 0.5));
					}else{
						VarTime1 = 0;
					}

					for(cohort = 0; cohort < FunctGroupArray[sp].numCohorts * ngene; cohort++){
						basecohort = floor(cohort / FunctGroupArray[sp].numGeneTypes);
						printf("Currently doing calendar coordination for %s-%d\n", FunctGroupArray[sp].groupCode, cohort);

						/* Get base parameter values */
						Time_Age_sp = FunctGroupArray[sp].cohortSpeciesParams[basecohort][Time_Age_id];
						Time_Spawn_sp = FunctGroupArray[sp].cohortSpeciesParams[basecohort][Time_Spawn_id];

						EMBRYO[sp].Spawn_Now[cohort][qid] = Time_Spawn_sp + VarTime1;
						if (EMBRYO[sp].Spawn_Now[cohort][qid] < 0)
							EMBRYO[sp].Spawn_Now[cohort][qid] = Time_Spawn_sp + VarTime1;	/* do nothing */
						else if (EMBRYO[sp].Spawn_Now[cohort][qid] <= 2)
							EMBRYO[sp].Spawn_Now[cohort][qid] = 2;
						else if (EMBRYO[sp].Spawn_Now[cohort][qid] >= 364)
							EMBRYO[sp].Spawn_Now[cohort][qid] = 363;

						if (do_debug && (sp == bm->which_check)) {
							fprintf(llogfp, "%s-%d SpawnNow = %d\n", FunctGroupArray[sp].groupCode, cohort, EMBRYO[sp].Spawn_Now[cohort][qid]);
						}

						/* Use same random variation so "simultaneous" aging and spawning
						don't get out of step (which is a problem for biomass pool groups */
						for (aid = 0; aid < EMBRYO[sp].num_in_aging_queue; aid++) {
							EMBRYO[sp].Age_Now[cohort][aid] = Time_Age_sp + VarTime1;
							if (EMBRYO[sp].Age_Now[cohort][aid] < 0)
								EMBRYO[sp].Age_Now[cohort][aid] = Time_Age_sp + VarTime1;	/* do nothing */
							else if (EMBRYO[sp].Age_Now[cohort][aid] <= 2)
								EMBRYO[sp].Age_Now[cohort][aid] = 2;
							else if (EMBRYO[sp].Age_Now[cohort][aid] >= 364)
								EMBRYO[sp].Age_Now[cohort][aid] = 363;

							if (do_debug && (sp == bm->which_check)) {
								fprintf(llogfp, "%s-%d AgeNow%d = %d\n", FunctGroupArray[sp].groupCode, cohort, aid, EMBRYO[sp].Age_Now[cohort][aid]);
							}
						}

						/* Loop through each possible migration and calculate the migration dates */
						age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);
						if (cohort < age_mat)
							stage = juv_id;
						else
							stage = adult_id;

						for (migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++)
							Calculate_Migration_Dates(bm, llogfp, sp, stage, migrationID, do_debug);

						if (first_year) {
							if(EMBRYO[sp].next_spawn > EMBRYO[sp].Spawn_Now[cohort][expect_id])
								EMBRYO[sp].next_spawn = EMBRYO[sp].Spawn_Now[cohort][expect_id];
							if(EMBRYO[sp].next_age > EMBRYO[sp].Age_Now[cohort][expect_id])
								EMBRYO[sp].next_age = EMBRYO[sp].Age_Now[cohort][expect_id];
						}

						fprintf(llogfp,"%s annual setting next_spawn to %d\n", FunctGroupArray[sp].groupCode, EMBRYO[sp].next_spawn);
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
			case AGE_STRUCTURED_BIOMASS:
				/* Do nothing handled above*/
				break;
			case BIOMASS:
				/* Loop through each possible migration and calcule the migration dates */
				for (migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++)
					Calculate_Migration_Dates(bm, llogfp, sp, 0, migrationID, do_debug);
				break;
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
	double ngenes;
	int nboxes = bm->nbox;
	int nlayers = bm->wcnz;
	int this_day = (int)(bm->dayt);
	int qid = 0;
	int mid = 0;
	int i, j, k, b, layerk, Time_Spawn_sp, Recruit_Period_sp, Recruit_Time_sp, den, VarTime1, 
		VarTime2, stock_id = 0, diffdeep, cohort, flagdem, recruit_sp, age_mat, diff, relk, 
		basecohort, stage, wrap_this, aid, countback, newdim, olddim, temp_val, ngene;

	double *adults_spawning = (double *) alloc1d(bm->K_num_stocks_per_sp);

	if (first_year) {
		EMBRYO[sp].next_spawn = 366;
		EMBRYO[sp].next_age = 366;
	} else {
		EMBRYO[sp].latest_in_spawn_queue++;
	}

	qid = EMBRYO[sp].latest_in_spawn_queue;

	if( qid >= (EMBRYO[sp].num_in_spawn_queue + 1) ) {
		newdim = EMBRYO[sp].latest_in_spawn_queue + 1;
		olddim = EMBRYO[sp].num_in_spawn_queue;
		EMBRYO[sp].Spawn_Now = Util_ReAlloc_2D_Int(newdim, olddim, FunctGroupArray[sp].numGeneTypes, FunctGroupArray[sp].numGeneTypes, EMBRYO[sp].Spawn_Now, 0);
		EMBRYO[sp].num_in_larval_queue = newdim;
	}
	fprintf(llogfp,"%s-0 qid: %d, StartDay: %d step 1\n", FunctGroupArray[sp].groupCode, qid, EMBRYO[sp].StartDay[0][qid]);

	Time_Spawn_sp = (int) (FunctGroupArray[sp].cohortSpeciesParams[0][Time_Spawn_id]);
	Recruit_Period_sp = (int) (FunctGroupArray[sp].speciesParams[Recruit_Period_id]);
	Recruit_Time_sp = (int) (FunctGroupArray[sp].speciesParams[Recruit_Time_id]);

	AgeClassSize_sp = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	flagdem = (int) (FunctGroupArray[sp].speciesParams[flagdem_id]);
	recruit_sp = (int) (FunctGroupArray[sp].speciesParams[flagrecruit_id]);
	age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);

	// Assume the genetypes can go at different times but that all cohorts per genetype go at the same time
	// This is different to the old code where it was the cohort not the genetype that was being set
	for (ngene = 0; ngene < FunctGroupArray[sp].numGeneTypes; ngene++) {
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
		
		for(cohort = 0; cohort < FunctGroupArray[sp].numCohorts * ngene; cohort++){
			basecohort = floor(cohort / FunctGroupArray[sp].numGeneTypes);
			/* Start with Migrants */
			if (basecohort < age_mat)
				stage = 0;
			else
				stage = 1;
			printf("Currently doing calendar coordination for %s-%d\n", FunctGroupArray[sp].groupCode, cohort);

			/* Find spawning date */
			EMBRYO[sp].Spawn_Now[cohort][qid] = Time_Spawn_sp + VarTime1;
			if (EMBRYO[sp].Spawn_Now[cohort][qid] <= 2)
				EMBRYO[sp].Spawn_Now[cohort][qid] = 2;
			else if (EMBRYO[sp].Spawn_Now[cohort][qid] >= 364)
				EMBRYO[sp].Spawn_Now[cohort][qid] = 363;

			fprintf(llogfp,"%s-%d AgeClassSize_sp: %f, qid: %d, StartDay: %d step 2\n", 
				FunctGroupArray[sp].groupCode, cohort, AgeClassSize_sp, qid, EMBRYO[sp].StartDay[0][qid]);


			/* Find dates of recruitment (beginning and end) */
			EMBRYO[sp].StartDay[cohort][qid] = EMBRYO[sp].Spawn_Now[cohort][qid] + Recruit_Time_sp + VarTime2;

			fprintf(llogfp,"%s-%d qid: %d, StartDay: %d step 2 spawn_Now: %d, recruit_time: %d, varTime2: %d\n", 
				FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid], EMBRYO[sp].Spawn_Now[cohort][qid], Recruit_Time_sp, VarTime2);


			if (bm->debug == debug_recruit) {
				fprintf(llogfp, "%s StartDay: %d, SpawnNow: %d, RecTime: %d, VarTime: %d\n", FunctGroupArray[sp].groupCode,
						EMBRYO[sp].StartDay[cohort][qid], EMBRYO[sp].Spawn_Now[cohort][qid], Recruit_Time_sp, VarTime2);
			}

			if (EMBRYO[sp].StartDay[cohort][qid] < EMBRYO[sp].Spawn_Now[cohort][qid])
				EMBRYO[sp].StartDay[cohort][qid] = EMBRYO[sp].Spawn_Now[cohort][qid];

			EMBRYO[sp].RecruitPeriod[qid] = Recruit_Period_sp;
			EMBRYO[sp].EndDay[cohort][qid] = EMBRYO[sp].StartDay[cohort][qid] + EMBRYO[sp].RecruitPeriod[qid];

			if (bm->debug == debug_recruit) {
				fprintf(llogfp, "%s-%d EndDay: %d, StartDay: %d, RecPeriod: %f\n", FunctGroupArray[sp].groupCode, cohort,
						EMBRYO[sp].EndDay[cohort][qid], EMBRYO[sp].StartDay[cohort][qid], EMBRYO[sp].RecruitPeriod[qid]);
			}

			fprintf(llogfp,"%s-%d qid: %d, StartDay: %d step 3\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid]);

			if (EMBRYO[sp].StartDay[cohort][qid] < 0)
				EMBRYO[sp].StartDay[cohort][qid] = 0;

			// Check if larval period > 364 days (would have wrapped in old code, needed to set up values in first_year)
			wrap_this = 0;
			if (EMBRYO[sp].EndDay[cohort][qid] > 364)
				wrap_this = 1;

			// Now have calendar sorted add it on to current day to give actual day of events
			EMBRYO[sp].Spawn_Now[cohort][qid] += this_day;
			EMBRYO[sp].StartDay[cohort][qid] += this_day;
			EMBRYO[sp].EndDay[cohort][qid] += this_day;

			fprintf(llogfp,"%s-%d qid: %d, StartDay: %d, EndDay: %d step 4\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid], EMBRYO[sp].EndDay[0][qid]);		

			/* Get initial first year number of recruits */
			if (first_year) { // If the first year of the run set to current values
				EMBRYO[sp].RecruitPeriod[qid] = Recruit_Period_sp;
				countback = 0;
				// First deal with the case where StartDay (and thus EndDay) are > 364
				if ( EMBRYO[sp].StartDay[cohort][qid] > 364 ) {
					temp_val = EMBRYO[sp].StartDay[cohort][qid];
					while ( temp_val > 364 ) {
						temp_val -= 364;
						countback++;
					}
					for(i = countback; i > 0; i++){
						EMBRYO[sp].StartDay[cohort][qid+countback] = EMBRYO[sp].StartDay[cohort][qid] - 364 * (countback - i);
						EMBRYO[sp].EndDay[cohort][qid+countback] = EMBRYO[sp].EndDay[cohort][qid] - 364 * (countback - i);
						EMBRYO[sp].RecruitPeriod[qid+countback] = Recruit_Period_sp;
					}
					EMBRYO[sp].StartDay[cohort][qid] -= 364 * countback;
					EMBRYO[sp].EndDay[cohort][qid] -= 364 * countback;
				}
				// Now the case where EndDay is > 364 but StartDay was < 364 - if don't do this then may not get recruits in the first year
				if((countback < 1) && (EMBRYO[sp].EndDay[cohort][qid] > 364)){
					EMBRYO[sp].StartDay[cohort][qid+1] = EMBRYO[sp].StartDay[cohort][qid];
					EMBRYO[sp].StartDay[cohort][qid] = 0;  // As must have been < 364 not to trigger (countback > 0) test
					EMBRYO[sp].EndDay[cohort][qid+1] = EMBRYO[sp].EndDay[cohort][qid];
					EMBRYO[sp].EndDay[cohort][qid] -= 364;
					EMBRYO[sp].RecruitPeriod[qid+1] = Recruit_Period_sp;
				}

				fprintf(llogfp,"%s-%d qid: %d, StartDay: %d, EndDay: %d step 4a\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[cohort][qid], EMBRYO[sp].EndDay[cohort][qid]);

				if ( EMBRYO[sp].Spawn_Now[cohort][qid] > 364 ) {			
					countback = 0;
					temp_val = EMBRYO[sp].Spawn_Now[cohort][qid];
					while ( temp_val > 364 ) {
						temp_val -= 364;
						countback++;
					}
					for(i = countback; i > 0; i++){
						EMBRYO[sp].Spawn_Now[cohort][qid+countback] = EMBRYO[sp].Spawn_Now[cohort][qid] - 364 * (countback - i);
					}
					EMBRYO[sp].Spawn_Now[cohort][qid] -= 364 * countback;
				}

				if (wrap_this) {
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

						/* Assume from first migrant group only */
						stock_id = (int) (MIGRATION[sp].returnstock[stage][0]) - 1;
						if (stock_id < 0) {
							/* Homogeneously spread across stocks */
							maxstock = FunctGroupArray[sp].speciesParams[numstock_id];
							for(mid = 0; mid < FunctGroupArray[sp].speciesParams[num_migrate_id]; mid++){
								for (j = 0; j < maxstock; j++){
									adults_spawning[j] += FunctGroupArray[sp].scaled_FSPB[basecohort] * (MIGRATION[sp].InitDEN[cohort][mid] / maxstock);
								}
							}
						} else {
							/* Directed to a specific stock */
							for(mid = 0; mid < FunctGroupArray[sp].speciesParams[num_migrate_id]; mid++){
								adults_spawning[stock_id] += FunctGroupArray[sp].scaled_FSPB[basecohort] * MIGRATION[sp].InitDEN[cohort][mid];
							}
						}

						/* Now do those inside the model domain */
						den = FunctGroupArray[sp].NumsTracers[cohort];

						for (i = 0; i < nboxes; i++) {
							diff = bm->wcnz - bm->boxes[i].nz;
							for (j = 0; j < bm->boxes[i].nz; j++) {
								relk = j + diff;
								stock_id = Util_Get_Current_Stock_Index(bm, sp, i, relk);

								adults_spawning[stock_id] += FunctGroupArray[sp].scaled_FSPB[basecohort] * bm->boxes[i].tr[j][den];
							}
						}

						fprintf(llogfp,"%s-%d qid: %d, StartDay: %d step 5\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid]);

						/* Initialise EMBRYO[sp].Larvae for use below */
						for (stock_id = 0; stock_id < FunctGroupArray[sp].speciesParams[numstock_id]; stock_id++) {
							EMBRYO[sp].Larvae[stock_id][ngene][qid] = 0;
						}
					}

					fprintf(llogfp,"%s-%d qid: %d, StartDay: %d step 6\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid]);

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
							so effectively just spreading recruits read-in via KDENR
							across the model domain (boxes and layers). If
							fixed_linear_recruit is in use then adults_spawning
							is the number spawning so scaling pups)per_adult by number
							of adults to get the final numbers produced */
							ngenes = (double)(FunctGroupArray[sp].numGeneTypes);
							EMBRYO[sp].num_recruits[i][j][ngene][qid] = KDENR[sp][stock_id] * adults_spawning[stock_id] * vertdistrib * bm->recruit_hdistrib[ngene][i][sp] / ngenes;

							/* Update total number of potential recruits
							that were spawned last year (before model began)
							and arriving this year (first year of model run).
							All potential recruits spawned year one will
							happen explicitly in the run so no calculations
							needed here - or will end up with too many of them!!!! */
							EMBRYO[sp].Larvae[stock_id][ngene][qid] += EMBRYO[sp].num_recruits[i][j][ngene][qid];

							if (do_debug && (sp == bm->which_check)) {
								fprintf(llogfp,
										"%s, num_recruits_old_start-%d-%d: %e, VERTembryo%s-%d: %e (old: %e), KDENR: %e, adults_spawning: %e, vertdistrib: %e, bm->recruit_hdistrib%d-%s: %e\n",
										FunctGroupArray[sp].groupCode, i, j, EMBRYO[sp].num_recruits[i][j][ngene][qid], FunctGroupArray[sp].groupCode, stock_id,
										EMBRYO[sp].Larvae[stock_id][i][qid], EMBRYO[sp].Larvae[stock_id][i][qid], KDENR[sp][stock_id], adults_spawning[stock_id], vertdistrib, i,
										FunctGroupArray[sp].groupCode, bm->recruit_hdistrib[k][i][sp]);
							}
						}
					}
				}
				if(EMBRYO[sp].next_spawn > EMBRYO[sp].Spawn_Now[cohort][expect_id])
					EMBRYO[sp].next_spawn = EMBRYO[sp].Spawn_Now[cohort][expect_id];
				if(EMBRYO[sp].next_age > EMBRYO[sp].Age_Now[cohort][expect_id])
					EMBRYO[sp].next_age = EMBRYO[sp].Age_Now[cohort][expect_id];

				fprintf(llogfp,"%s annual setting next_spawn to %d with Spawn_Now[%d][%d] = %d\n", FunctGroupArray[sp].groupCode, EMBRYO[sp].next_spawn, cohort, expect_id, EMBRYO[sp].Spawn_Now[cohort][expect_id]);

			}
		}

		fprintf(llogfp,"%s-%d qid: %d, StartDay: %d step 7\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid]);

		/* Reset all EMBRYO[sp].Larvae for the latest in the queue
		* (actually initialised again anyway, but just to be safe)
		* and if not wrapped then need to be calculated a fresh anyway
		*/
		for (b = 0; b < FunctGroupArray[sp].speciesParams[numstock_id]; b++) {
			for(k = 0; k < FunctGroupArray[sp].numGeneTypes; k++){
				EMBRYO[sp].Larvae[b][k][qid] = 0.0;
			}
		}

		fprintf(llogfp,"%s-%d qid: %d, StartDay: %d step 9\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid]);

		/* Find date of aging */
		qid = EMBRYO[sp].latest_in_spawn_queue;
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; cohort++) {
			if (AgeClassSize_sp >= 1.0) {
				aid = qid;
				if( aid < 0 )
					quit("Trying to create a -ve index (aid: %d) for %s\n", aid, FunctGroupArray[sp].groupCode);
				EMBRYO[sp].Age_Now[cohort][aid] = EMBRYO[sp].StartDay[cohort][qid] - 1;
			} else {
				/* When doing it a new each time, but first idea probably incorrect approach
				do it as for larger ageclass sizes but over whole queue 
				when updating queue becareful that don't lose entries that have 
				wrapped into next calendar year
				 
				stepsize = (int) floor(ROUNDGUARD + (364.0 * AgeClassSize_sp));
				for (aid = 0; aid < EMBRYO[sp].num_in_aging_queue; aid++) {
					EMBRYO[sp].Age_Now[cohort][aid] = stepsize * aid + this_day;
				}

				*/

				for (aid = 0; aid < EMBRYO[sp].num_in_aging_queue; aid++) {
					if( EMBRYO[sp].Age_Now[cohort][aid] < (EMBRYO[sp].StartDay[cohort][aid] - 1)) {
						quit("Aging Queue: Entry%d, trying to create new aging date %d that is older than existing queue entry %d (i.e. likely lose an aging event for %s-%d)\n",
							aid, EMBRYO[sp].StartDay[cohort][aid] - 1, EMBRYO[sp].Age_Now[cohort][aid], FunctGroupArray[sp].groupCode, cohort);
					}
					EMBRYO[sp].Age_Now[cohort][aid] = EMBRYO[sp].StartDay[cohort][aid] - 1;
				}
			}

			if (EMBRYO[sp].Age_Now[cohort][expect_id] < (this_day + 1))
				EMBRYO[sp].Age_Now[cohort][expect_id] = this_day + 1;

			fprintf(llogfp,"%s-%d qid: %d, StartDay: %d Age_Now: %d step 10\n", FunctGroupArray[sp].groupCode, cohort, qid, EMBRYO[sp].StartDay[0][qid], EMBRYO[sp].Age_Now[cohort][expect_id]);


			// TODO: ALLOW FOR MULTIPLE SPAWNING PER YEAR

			/* If first year set up first round of aging */
			if (first_year) {
				if ((AgeClassSize_sp >= 1.0) && (EMBRYO[sp].Age_Now[cohort][aid] > 364)) {
					for (aid = 1; aid < qid + 1; aid++) {
						EMBRYO[sp].Age_Now[cohort][aid-1] = EMBRYO[sp].Age_Now[cohort][aid] - 364;

						fprintf(llogfp,"%s-%d aid: %d, age_now: %d, num_in_yr: %d\n", 
							FunctGroupArray[sp].groupCode, cohort, aid, EMBRYO[sp].Age_Now[cohort][aid-1],EMBRYO[sp].num_in_yr); 
					}
				} 
				// Don't do it for the other case (<1) as sorted each year anyways
			}

			/* Check dates sensible */
			if ((EMBRYO[sp].Age_Now[cohort][expect_id] > (this_day + 364)) 
					|| (EMBRYO[sp].StartDay[cohort][expect_id] > (364 + this_day)) 
					|| (EMBRYO[sp].EndDay[cohort][expect_id] > (364 + this_day))) {
				fprintf(llogfp,
					"%s-%d day: %f first_year: %d, AgeClassSize_sp: %f, num_in_yr: %d, Spawn_Now: %d, StartDay: %d, RecruitPeriod: %f, EndDay: %d, Age_now: %d\n",
						FunctGroupArray[sp].groupCode, cohort, bm->dayt, first_year, AgeClassSize_sp, 
						EMBRYO[sp].num_in_yr, EMBRYO[sp].Spawn_Now[cohort][qid],
						EMBRYO[sp].StartDay[cohort][expect_id], EMBRYO[sp].RecruitPeriod[expect_id],
						EMBRYO[sp].EndDay[cohort][expect_id], EMBRYO[sp].Age_Now[cohort][expect_id]);
				quit("There was a spawning/aging date foul up in Annual_biology for %s see log file for details\n", FunctGroupArray[sp].groupCode);
			}

			/* Calibration helper messages */
			if (do_debug && (bm->which_check == sp)) {
				fprintf(llogfp, "%s-%d StartDay: %d, RecruitPeriod: %f, EndDay: %d, Age_now: %d\n",
					FunctGroupArray[sp].groupCode, cohort, EMBRYO[sp].StartDay[cohort][qid], EMBRYO[sp].RecruitPeriod[qid], 
					EMBRYO[sp].EndDay[cohort][qid], EMBRYO[sp].Age_Now[cohort][expect_id]);

				for (stock_id = 0; stock_id < FunctGroupArray[sp].speciesParams[numstock_id]; stock_id++) {
					fprintf(llogfp, "%s stock: %d VERTembryo: %e\n", FunctGroupArray[sp].groupCode, stock_id, EMBRYO[sp].Larvae[stock_id][ngene][qid]);
				}
			}
		}
	}

	free1d(adults_spawning);
	return;
}
/**
 * \brief Calculate the migration dates of the given species, cohort and migrationID combination.
 * The resulting values are stored in the Leave_now and Return_Now arrays (used to be MigrateAway and MigrateBack).
 * If the species is the bm->which_Check species and we are debuging this code messages
 * are written to the log file.
 *
 *
 */
static void Calculate_Migration_Dates(MSEBoxModel *bm, FILE *llogfp, int sp, int cohort, int migrationID, int do_debug) {
	int sp_Migrate_Time, sp_Migrate_Return, mig_window, VarTime4, VarTime3;
	double temp3, temp4;

	sp_Migrate_Time = (int) (MIGRATION[sp].StartDay[cohort][migrationID]);
	sp_Migrate_Return = (int) (MIGRATION[sp].EndDay[cohort][migrationID]);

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
	MIGRATION[sp].Leave_Now[cohort][migrationID] = sp_Migrate_Time + VarTime3;
	MIGRATION[sp].Return_Now[cohort][migrationID] = sp_Migrate_Return + VarTime4;

	if (MIGRATION[sp].Leave_Now[cohort][migrationID] > 364)
		MIGRATION[sp].Leave_Now[cohort][migrationID] = MIGRATION[sp].Leave_Now[cohort][migrationID] - 364;
	if (MIGRATION[sp].Return_Now[cohort][migrationID] > 364)
		MIGRATION[sp].Return_Now[cohort][migrationID] = MIGRATION[sp].Return_Now[cohort][migrationID] - 364;
	if (MIGRATION[sp].Leave_Now[cohort][migrationID] < 1)
		MIGRATION[sp].Leave_Now[cohort][migrationID] = 1;
	if (MIGRATION[sp].Return_Now[cohort][migrationID] < 1)
		MIGRATION[sp].Return_Now[cohort][migrationID] = 1;

	if ((MIGRATION[sp].Leave_Now[cohort][migrationID] > MIGRATION[sp].Return_Now[cohort][migrationID]) && (sp_Migrate_Return > sp_Migrate_Time)) {
		MIGRATION[sp].Leave_Now[cohort][migrationID] = sp_Migrate_Time;
		MIGRATION[sp].Return_Now[cohort][migrationID] = sp_Migrate_Return;
	} else if ((MIGRATION[sp].Return_Now[cohort][migrationID] > MIGRATION[sp].Leave_Now[cohort][migrationID]) && (sp_Migrate_Return < sp_Migrate_Time)) {
		MIGRATION[sp].Leave_Now[cohort][migrationID] = sp_Migrate_Time;
		MIGRATION[sp].Return_Now[cohort][migrationID] = sp_Migrate_Return;
	}

	if ((do_debug && (sp == bm->which_check)) || (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)) {
		fprintf(
				llogfp,
				"sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (migwindow%d: %d, VarTime3: %d, sp_Migrate%d_Time: %d, VarTime4: %d, sp_Migrate%d_Return: %d)\n",
				FunctGroupArray[sp].groupCode, cohort, migrationID, MIGRATION[sp].Leave_Now[cohort][migrationID], migrationID, MIGRATION[sp].Return_Now[cohort][migrationID],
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
	int b, k, sn, rn, basecohort;
	double sizeScaler;

	if(verbose > 2)
		printf("Scaling group size\n");
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isVertebrate == TRUE){

			for(cohort = 0; cohort < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; cohort++){
				basecohort = cohort / FunctGroupArray[sp].numGeneTypes;
				size_scale_index = bm->scaling_indices[size_scale_id][sp][basecohort];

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
