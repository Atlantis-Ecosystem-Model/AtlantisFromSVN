/**************************************************************************//**
\file
\brief Biological processes that need to be reset at start of each year
\ingroup atecology

    File:		atannualbiology.c
	Created:	5/10/2005
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2005
	Purpose:	C file for annual biological event handling
    Note:
 		Determines timing of annual events that will execute in main
		biological code

    Revisions: 	5/10/2005 Created from atannualbiology.c

				12/10/2005 Corrected code to do with first round of wrapping
				  of reproduction (recruits in the pipeline), particularly
				  to do with those groups that have linear relationship
				  between pupping and adult abundance

				24/2/2006 Rewrote vertebrate date determination in Annual_biology().
				  Added flagrandom so could switch off random factors. Added
				  initDATES and consistency checks to make sure don't have
				  artificial recruitment failure due to Wrap, WrapOld value mismatch.

				3/4/2006 Moved handling of first year carry over recruits from
					initBiology() to AnnualBiology()

				26-05-2008 Bec Gorton
				Changed all references from bm->VERTind to the tracer arrays associated with
				each functional group.

				16-01-2009 Bec Gorton
				Added code to check the flagrandom flag in the invertegrate
				migration date code. Previously this was not checked and a random
				value was always added.

				03-04-2009 Bec Gorton
				Fixed a bug in a fprintf statement in Annual_biology.

				03-06-2009 Bec Gorton
				Added a additional debugging option to the Annual_biology function. When
				bm->debug == debug_prey_biology_process is true do_debug will be set to true.


**************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"


static void Scale_Group_Size(MSEBoxModel *bm, FILE *llogfp);
/**************************************************************************//**
 *	This routine resets any annual biological processes (done 1st day of the year)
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
 *****************************************************************************/
void  Annual_biology(MSEBoxModel *bm, double t, double dt, FILE *llogfp)
{
	double temp1 = 0, temp2 = 0, temp3 = 0, temp4 = 0, sumnzj1 = 0, sumnzj2 = 0, vertdistrib = 0,
		maxstock = 0, real_mig_length = 0, AgeClassSize_sp = 0;
	int nboxes = bm->nbox;
	int nlayers = bm->wcnz;
	int i = 0, j = 0, k = 0, b = 0, layerk = 0, sp = 0, Time_Spawn_sp = 0, Recruit_Period_sp = 0,
		Recruit_Time_sp = 0, den = 0, migrate_sp = 0, migrate2_sp = 0, migrate3_sp = 0, spmig = 0,
		VarTime1 = 0, VarTime2 = 0, stock_id = 0, VarTime3 = 0, VarTime4 = 0, sp_Migrate_Time = 0,
		sp_Migrate_Return = 0, mig_window = 0, diffdeep = 0, Time_Age_sp = 0, spinv = 0, cohort = 0,
		flagdem = 0, recruit_sp = 0, do_debug = 0, sp_stock_type = 0, age_mat = 0, diff = 0, relk = 0, flag_sp;

	if(bm->debug && ((bm->debug == debug_migrate) || (bm->debug == debug_spawn) || (bm->debug == debug_age) || (bm->debug == debug_recruit) || (bm->debug == debug_prey_biology_process))){
		do_debug = 1;
	} else
		do_debug = 0;

	if(verbose > 0)
		printf("First day of year so annual events are done first\n");

	/* First day of the year stuff. Note years go from day 0 to day	364 NOT day 1 to day 365! */

	/* Setup new variable spawning and recruitment lengths and update old ones
	if recruitment spans 1st day of the yr */
	if(verbose > 0)
		printf("Spawning and migration dates are sorted out for vertebrates\n");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		/* Do spawning */
		Time_Spawn_sp = (int)(bm->SP_prms[sp][Time_Spawn_id]);
		Recruit_Period_sp = (int)(bm->SP_prms[sp][Recruit_Period_id]);
		Recruit_Time_sp = (int)(bm->SP_prms[sp][Recruit_Time_id]);
		AgeClassSize_sp = bm->SP_prms[sp][AgeClassSize_id];
		flagdem = (int)(bm->SP_prms[sp][flagdem_id]);
		recruit_sp = (int)(bm->SP_prms[sp][flagrecruit_id]);
		sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
		age_mat = (int)(bm->SP_prms[sp][age_mat_id]);
		flag_sp = (int)(bm->SP_prms[sp][flag_id]);

		if(flag_sp){
			if(bm->flagrandom){
				temp1 = drandom(-14.0, 14.0);
				if( temp1 < 0.0 )
					VarTime1 = (int)(ceil(temp1 - 0.5));
				else
					VarTime1 = (int)(floor(temp1 + 0.5));
				temp2 = drandom(-7.0, 7.0);
				if( temp2 < 0.0 )
					VarTime2 = (int)(ceil(temp2 - 0.5));
				else
					VarTime2 = (int)(floor(temp2 + 0.5));
			} else {
				VarTime1 = 0;
				VarTime2 = 0;
			}

			/* Find spawning date */
			Spawn_Now[sp] = Time_Spawn_sp + VarTime1;
			if( Spawn_Now[sp] <= 2 )
				Spawn_Now[sp] = 2;
			else if( Spawn_Now[sp] >= 364 )
				Spawn_Now[sp] = 363;

			/* Find dates of recruitment (beginning and end) */
			if(!first_year) // If not the first year of the run then take on previous values
				StartDayOld[sp] = StartDay[sp];
			StartDay[sp] = Spawn_Now[sp] + Recruit_Time_sp + VarTime2;

			if(bm->debug == debug_recruit){
				fprintf(llogfp,"%s StartDay: %d, SpawnNow: %d, RecTime: %d, VarTime: %d\n",
					bm->spNAME[sp], StartDay[sp], Spawn_Now[sp], Recruit_Time_sp, VarTime2);
			}
			if( StartDay[sp] < Spawn_Now[sp] )
				StartDay[sp] = Spawn_Now[sp];

			if(!first_year){ // If not the first year of the run then take on previous values
				EndDayOld[sp] = EndDay[sp];
				WrapOld[sp] = Wrap[sp];
				for(stock_id=0; stock_id<bm->K_num_stocks_per_sp; stock_id++){
					VERTembryoOld[sp][stock_id] = VERTembryo[sp][stock_id];
				}
				for(i=0; i<nboxes; i++){
					for(j=0; j<nlayers; j++){
						num_recruits_old[i][j][sp] = num_recruits[i][j][sp];
					}
				}
			}
			EndDay[sp] = StartDay[sp] + Recruit_Period_sp;

			if(bm->debug == debug_recruit){
				fprintf(llogfp,"%s EndDay: %d, StartDay: %d, RecPeriod: %d\n",
					bm->spNAME[sp], EndDay[sp], StartDay[sp], Recruit_Period_sp);
			}

			if( EndDay[sp] > 364 ){
				if((StartDay[sp] < 362) && (EndDay[sp]-364 < 30)){
					EndDay[sp] = 363;
					Wrap[sp] = 0;
				} else {
					Wrap[sp] = 1;
					EndDay[sp] -= 364;
				}

				if(EndDay[sp] > 364)
					EndDay[sp] = 363;
			} else
				Wrap[sp] = 0;

			if( StartDay[sp] > 364 )
				StartDay[sp] -= 364;

			if( StartDay[sp] < 0 )
				StartDay[sp] = 0;

			if(first_year) // If the first year of the run set to current values
				StartDayOld[sp] = StartDay[sp];

			/* Get initial first year number of recruits */
			if(first_year){  // If the first year of the run set to current values
				EndDayOld[sp] = EndDay[sp];
				WrapOld[sp] = Wrap[sp];

				if( WrapOld[sp] ){
					/* If a vertebrate using fixed_linear_recruit need to get entire adult
					 population to see total recruits produced - can't base it on local
					 population as adults and juveniles spatial disjunct */
					if(recruit_sp != fixed_linear_recruit){
						for(stock_id=0; stock_id<bm->K_num_stocks_per_sp; stock_id++){
							adults_spawning[stock_id] = 1.0;
						}
					} else {
						for(stock_id=0; stock_id<bm->K_num_stocks_per_sp; stock_id++){
							adults_spawning[stock_id] = 0.0;
						}
						for(cohort=0; cohort<bm->K_num_cohorts; cohort++){

							/* Start with Migrants */
							if( cohort < age_mat )
								i = 0;
							else
								i = 1;

							/* Assume from first migrant group only */
							stock_id = (int)(MigrateIO[sp][i][0][returnstock_id]) - 1;
							if(stock_id < 0){
								/* Homogeneously spread across stocks */
								maxstock = bm->SP_prms[sp][numstock_id];
								for(j=0; j<maxstock; j++)
									adults_spawning[j] += bm->scaled_FSPB[sp][cohort] * (KMIGa_i[sp][cohort][DEN_id] / maxstock);
							} else /* Directed to a specific stock */
								adults_spawning[stock_id] += bm->scaled_FSPB[sp][cohort] * KMIGa_i[sp][cohort][DEN_id];

							/* Now do those inside the model domain */
							den = FunctGroupArray[sp].NumsTracers[cohort];

							for(i=0; i<nboxes; i++){
								diff = bm->wcnz - bm->boxes[i].nz;
								for(j=0; j<bm->boxes[i].nz; j++){
									relk = j + diff;
									switch(sp_stock_type){
									case horiz_only:
										stock_id = bm->stock_struct[i][sp] - 1;
										break;
									case vert_only:
										stock_id = bm->v_stock_struct[relk][sp] - 1;
										break;
									case mixed_stock:
										stock_id = (bm->stock_struct[i][sp] - 1) +
											(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
										break;
									default:
										quit("No such stock structure case (%d) defined. Recode\n");
										break;
									}
									adults_spawning[stock_id] += bm->scaled_FSPB[sp][cohort] * bm->boxes[i].tr[j][den];
								}
							}
						}

						/* Initialuse VERTembryoOld for use below */
						for(stock_id=0; stock_id<bm->K_num_stocks_per_sp; stock_id++){
							VERTembryoOld[sp][stock_id] = 0;
						}
					}

					/* Get actual number of recruits arriving and their settlement sites */
					for(i=0; i<nboxes; i++){
						diff = bm->wcnz - bm->boxes[i].nz;
						for(j=0; j<bm->boxes[i].nz; j++){
							if(bm->boxes[i].nz < nlayers){
								diffdeep = nlayers - bm->boxes[i].nz;
								sumnzj1 = 0.0;
								sumnzj2 = 0.0;
								for(k=0; k<bm->boxes[i].nz; k++){
									layerk = k + diffdeep - 1;
									sumnzj1 += recruit_vdistrib[layerk][sp];
									sumnzj2 += recruit_vdistrib[k][sp];
								}
								if(sumnzj1 < sumnzj2){
									vertdistrib = recruit_vdistrib[j][sp] / sumnzj2;
								} else if(!sumnzj1){
									/* If demersal and on the bottom */
									if(flagdem && (j == 0)){
										vertdistrib = 1;
									/* If pelagic and at the surface */
									} else if (!flagdem && (j == bm->boxes[i].nz - 1)){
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
							switch(sp_stock_type){
							case horiz_only:
								stock_id = bm->stock_struct[i][sp] - 1;
								break;
							case vert_only:
								stock_id = bm->v_stock_struct[relk][sp] - 1;
								break;
							case mixed_stock:
								stock_id = (bm->stock_struct[i][sp] - 1) +
									(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
								break;
							default:
								quit("No such stock structure case (%d) defined. Recode\n");
								break;
							}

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

							if(do_debug && (sp == bm->which_check)){
								fprintf(llogfp,"%s, num_recruits_old_start-%d-%d: %e, VERTembryo%s-%d: %e (old: %e), KDENR: %e, adults_spawning: %e, vertdistrib: %e, bm->recruit_hdistrib%d-%s: %e\n",
									bm->spNAME[sp], i, j, num_recruits_old[i][j][sp], bm->spNAME[sp], stock_id, VERTembryo[sp][stock_id], VERTembryoOld[sp][stock_id], KDENR[sp][stock_id], adults_spawning[stock_id], vertdistrib, i, bm->spNAME[sp], bm->recruit_hdistrib[i][sp]);
							}

						}
					}
				}

				/* Reset all VERTembryo - if wrapped then covered by VERTembryoOld
				   and if not wrapped then need to be calculated a fresh anyway
				*/
				for(b=0; b<bm->K_num_stocks_per_sp; b++){
					VERTembryo[sp][b] = 0;
				}
			}

			/* Find the recruit period */
			if(!first_year) // If not the first year of the run then take on previous values
				RecruitPeriodOld[sp] = RecruitPeriod[sp];

			if( StartDay[sp] > EndDay[sp] )
				RecruitPeriod[sp] = EndDay[sp] + 364 - StartDay[sp];
			else
				RecruitPeriod[sp] = EndDay[sp] - StartDay[sp];

			if(RecruitPeriod[sp] < 1)
				RecruitPeriod[sp] = 1;

			if(first_year) // If the first year of the run set to current values
				RecruitPeriodOld[sp] = RecruitPeriod[sp];

			/* Find date of aging */
			if( AgeClassSize_sp >= 1 ){
				if( WrapOld[sp] )
					Age_Now[sp] = StartDayOld[sp] - 1;
				else
					Age_Now[sp] = StartDay[sp] - 1;
			} else
				Age_Now[sp] = (int)floor(ROUNDGUARD + (364.0 * AgeClassSize_sp));

			if(Age_Now[sp] < 1)
				Age_Now[sp] = 1;

			/* Check dates sensible */
			if((Age_Now[sp] > 364) || (StartDay[sp] > 364) || (StartDayOld[sp] > 364) || (EndDay[sp] > 364) || (EndDayOld[sp] > 364)){
				fprintf(llogfp,"%s Spawn_Now: %d, StartDay: %d, StartDayOld: %d, RecruitPeriod: %d, RecruitPeriodOld: %d, EndDay: %d, EndDayOld: %d, Wrap: %d, WrapOld: %d\n",
					bm->spNAME[sp], Spawn_Now[sp], StartDay[sp], StartDayOld[sp], RecruitPeriod[sp], RecruitPeriodOld[sp], EndDay[sp], EndDayOld[sp], Wrap[sp], WrapOld[sp]);
				quit("There was a spawning/aging date foul up in Annual_biology for %s see log file for details\n", bm->spNAME[sp]);
			}

			/* Calibration helper messages */
			if(do_debug && (bm->which_check == sp)){
				fprintf(llogfp,"%s StartDay: %d, StartDayOld: %d, RecruitPeriod: %d, RecruitPeriodOld: %d, EndDay: %d, EndDayOld: %d, Wrap: %d, WrapOld: %d, Age_now: %d\n",
					bm->spNAME[sp], StartDay[sp], StartDayOld[sp], RecruitPeriod[sp], RecruitPeriodOld[sp], EndDay[sp], EndDayOld[sp], Wrap[sp], WrapOld[sp], Age_Now[sp]);
				for(stock_id=0; stock_id<bm->K_num_stocks_per_sp; stock_id++){
					fprintf(llogfp,"%s stock: %d VERTembryo: %e VERTembryoOld: %e\n",
						bm->spNAME[sp], stock_id, VERTembryo[sp][stock_id], VERTembryoOld[sp][stock_id]);
				}
			}

			/* Store first year info and correct subsequent years if necessary */
			if(first_year){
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
				if(Wrap[sp] != initDATES[sp][wrapon_id]){
					StartDay[sp] = initDATES[sp][startday_id];
					EndDay[sp] = initDATES[sp][endday_id];
					Age_Now[sp] = initDATES[sp][ageday_id];
					RecruitPeriod[sp] = initDATES[sp][recdays_id];
					Wrap[sp] = initDATES[sp][wrapon_id];

					fprintf(llogfp,"Time: %e, %s had recruitdate etc reset as had wrapping mismatch (not a problem just for info sake)\n",
						bm->dayt, bm->spNAME[sp]);
					fprintf(llogfp,"Now AgeDate: %d, SpawnDate: %d, RecruitDate:%d, EndDate: %d, (Wrap: %d, WrapOld: %d) RecruitPeriod: %d\n",
							Age_Now[sp], Spawn_Now[sp], StartDay[sp], EndDay[sp], Wrap[sp], WrapOld[sp], RecruitPeriod[sp]);
				}
			}

			/* Final check on consistency */
			if(Wrap[sp] != WrapOld[sp])
				quit("Time: %e, %s had wrap mismatch even after reallocation\n", bm->dayt, bm->spNAME[sp]);

			/* Do migration */
			spmig = sp;
			for(cohort=0; cohort<2; cohort++){
				for(i=0; i<bm->K_num_migout; i++){
					migrate_sp = 0;

					MigrateAway[i][cohort][spmig] = 366;
					MigrateBack[i][cohort][spmig] = 366;

					if((int)(bm->SP_prms[sp][num_migrate_id]) >= i && (MigrateIO[sp][cohort][i][Period_id] > 0))
						migrate_sp = 1;

					sp_Migrate_Time = (int)(MigrateIO[sp][cohort][i][Time_id]);
					sp_Migrate_Return = (int)(MigrateIO[sp][cohort][i][Return_id]);

					/* Check for zero length migrations */
					if(sp_Migrate_Time < sp_Migrate_Return){
						real_mig_length = sp_Migrate_Return - sp_Migrate_Time;
					} else if(sp_Migrate_Time > sp_Migrate_Return){
						real_mig_length = sp_Migrate_Return + 364 - sp_Migrate_Time;
					} else
						real_mig_length = 0;

					if(fabs(real_mig_length) <= 1)
						migrate_sp = 0;

					/* Check for cases where not really migrating - especially when one age group
					does and the other doesn't. Assumes these will be marked as Migrate_Time = 364
					and Return_Time = 0. Used to be the reverse, but need to use that option for
					adults that are not present in the model domain, but where still need Beverton-Holt
					recruitment.
					*/
					if(!sp_Migrate_Return && (sp_Migrate_Time == 364))
						migrate_sp = 0;

					if(do_debug && (sp == bm->which_check)){
						fprintf(llogfp, "%s-%d migrate_sp%d: %d, T%d: %d, R%d: %d, mig_length: %e\n",
							bm->spNAME[sp], cohort, i, migrate_sp, i, sp_Migrate_Time, i, sp_Migrate_Return, real_mig_length);
					}

					/* Calculate migration information */
					if(migrate_sp){
						/* If assuming migrants just emerge into the model domain at the correct size */
						if(!bm->flagavgmig && !cohort){
							for(b=0; b<bm->K_num_cohorts; b++){
								Migration[sp][i][b][SN_id] = KMIGa_i[sp][b][SN_id];
								Migration[sp][i][b][RN_id] = KMIGa_i[sp][b][RN_id];

								/*
								if(do_debug && (sp == bm->which_check)){
									fprintf(llogfp,"Reset %s-%d SN and RN to values in KMIG array (%e and %e)\n",
										bm->spNAME[sp], b, KMIGa_i[sp][b][SN_id], KMIGa_i[sp][b][RN_id]);
								}
								*/
							}
						}

						/* Timing of migration out of model domain */
						mig_window = (int)floor(ROUNDGUARD + (min(14.0, (abs(sp_Migrate_Return - sp_Migrate_Time) / 2.0))));

						if(bm->flagrandom){
							temp3 = drandom(-mig_window, mig_window);
							if( temp3 < 0.0 )
								VarTime3 = (int)(ceil(temp3 - 0.5));
							else
								VarTime3 = (int)(floor(temp3 + 0.5));

							temp4 = drandom(-mig_window, mig_window);
							if( temp4 < 0.0 )
								VarTime4 = (int)(ceil(temp4 - 0.5));
							else
								VarTime4 = (int)(floor(temp4 + 0.5));
						} else {
							VarTime3 = 0;
							VarTime4 = 0;
						}

						MigrateAway[i][cohort][spmig] = sp_Migrate_Time + VarTime3;
						MigrateBack[i][cohort][spmig] = sp_Migrate_Return + VarTime4;

						if(MigrateAway[i][cohort][spmig] > 364)
							MigrateAway[i][cohort][spmig] = MigrateAway[i][cohort][spmig] - 364;
						if(MigrateBack[i][cohort][spmig] > 364)
							MigrateBack[i][cohort][spmig] = MigrateBack[i][cohort][spmig] - 364;
						if(MigrateAway[i][cohort][spmig] < 1)
							MigrateAway[i][cohort][spmig] = 1;
						if(MigrateBack[i][cohort][spmig] < 1)
							MigrateBack[i][cohort][spmig] = 1;

						if((MigrateAway[i][cohort][spmig] > MigrateBack[i][cohort][spmig]) && (sp_Migrate_Return > sp_Migrate_Time)){
							MigrateAway[i][cohort][spmig] = sp_Migrate_Time;
							MigrateBack[i][cohort][spmig] = sp_Migrate_Return;
						} else if((MigrateBack[i][cohort][spmig] > MigrateAway[i][cohort][spmig]) && (sp_Migrate_Return < sp_Migrate_Time)){
							MigrateAway[i][cohort][spmig] = sp_Migrate_Time;
							MigrateBack[i][cohort][spmig] = sp_Migrate_Return;
						}

						if((do_debug && (sp == bm->which_check)) ||
									(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)){
							fprintf(llogfp, "sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (migwindow%d: %d, VarTime3: %d, sp_Migrate%d_Time: %d, VarTime4: %d, sp_Migrate%d_Return: %d)\n",
								bm->spNAME[spmig], cohort, i, MigrateAway[i][cohort][spmig], i, MigrateBack[i][cohort][spmig], i, mig_window, VarTime3, i, sp_Migrate_Time, VarTime4, i, sp_Migrate_Return);
						}
					}
				}
			}
		}
	}

	if(verbose > 0)
		printf("Spawning and migration dates are sorted out for invertebrates\n");

	/* Invertebrate spawning and aging dates */
	for(sp=0; sp<K_num_inv_aging; sp++){
		for(cohort=0; cohort<bm->K_num_invcohorts; cohort++){

			/* Get base parameter values */
			switch(sp){
			case CEPspawn_id: /* Cephalopods */
				Time_Age_sp = (int)(Time_Age_CEPi[cohort]);
				Time_Spawn_sp = (int)(Time_Spawn_CEPi[cohort]);
				break;
			case PWNspawn_id: /* Prawns */
				Time_Age_sp = (int)(Time_Age_PWNi[cohort]);
				Time_Spawn_sp = (int)(Time_Spawn_PWNi[cohort]);
				break;
			default:
				quit("CEP and PWN are the only invertebrates that spawn explicitly thus far - how did it get here?\n");
				break;
			}


			temp1 = drandom(-14.0, 14.0);
			if( temp1 < 0.0 )
				VarTime1 = (int)(ceil(temp1 - 0.5));
			else
				VarTime1 = (int)(floor(temp1 + 0.5));

			Inv_Spawn_Now[sp][cohort] = Time_Spawn_sp + VarTime1;
			if( Inv_Spawn_Now[sp][cohort] <= 2 )
				Inv_Spawn_Now[sp][cohort] = 2;
			else if( Inv_Spawn_Now[sp][cohort] >= 364 )
				Inv_Spawn_Now[sp][cohort] = 363;


			/* Use same random variation so "simultaneous" aging and spawning
			don't get out of step (which is a problem for biomass pool groups */
			Inv_Age_Now[sp][cohort] = Time_Age_sp + VarTime1;
			if( Inv_Age_Now[sp][cohort] <= 2 )
				Inv_Age_Now[sp][cohort] = 2;
			else if( Inv_Age_Now[sp][cohort] >= 364 )
				Inv_Age_Now[sp][cohort] = 363;

			/* Migration out of the model domain */
			switch(sp){
			case CEPspawn_id: /* Cephalopods */
				if(!cohort){
					spmig = CEPguild_id;
					spinv = jCEPguild_id;
				} else {
					spmig = CEPguild_id;
					spinv = CEPguild_id;
				}
				break;
			case PWNspawn_id: /* Prawns */
				spmig = PWNguild_id;
				if(!cohort){
					spinv = jPWNguild_id;
				} else {
					spinv = PWNguild_id;
				}
				break;
			default:
				quit("CEP and PWN are the only invertebrates that migrate explicitly thus far - how did it get here?\n");
				break;
			}

			if(do_debug && (sp == bm->which_check)){
                fprintf(llogfp, "%s-%d SpawnNow = %d, AgeNow = %d\n",
                    FunctGroupArray[spmig].groupCode, cohort, Inv_Spawn_Now[sp][cohort], Inv_Age_Now[sp][cohort]);
            }

			Time_Spawn_sp = (int)(bm->SP_prms[spinv][Time_Spawn_id]);
			Recruit_Period_sp = (int)(bm->SP_prms[spinv][Recruit_Period_id]);
			Recruit_Time_sp = (int)(bm->SP_prms[spinv][Recruit_Time_id]);
			migrate_sp = 0;
			migrate2_sp = 0;
			migrate3_sp = 0;
			if((int)(bm->SP_prms[spinv][num_migrate_id] == 1))
				migrate_sp = 1;

			sp_Migrate_Time = (int)(MigrateIO[spmig][cohort][0][Time_id]);
			sp_Migrate_Return = (int)(MigrateIO[spmig][cohort][0][Return_id]);

			if(migrate_sp){
				mig_window = (int)floor(ROUNDGUARD + (min(14.0, (abs(sp_Migrate_Return - sp_Migrate_Time) / 2.0))));

				if(bm->flagrandom){
					temp3 = drandom(-mig_window, mig_window);
					if( temp3 < 0.0 )
						VarTime3 = (int)(ceil(temp3 - 0.5));
					else
						VarTime3 = (int)(floor(temp3 + 0.5));

					temp4 = drandom(-mig_window, mig_window);
					if( temp4 < 0.0 )
						VarTime4 = (int)(ceil(temp4 - 0.5));
					else
						VarTime4 = (int)(floor(temp4 + 0.5));
				}
				else{
					VarTime3 = 0;
					VarTime4 = 0.;
				}

				MigrateAway[0][cohort][spmig] = sp_Migrate_Time + VarTime3;
				MigrateBack[0][cohort][spmig] = sp_Migrate_Return + VarTime4;

				if(MigrateAway[0][cohort][spmig] > 364)
					MigrateAway[0][cohort][spmig] = MigrateAway[0][cohort][spmig] - 364;
				if(MigrateBack[0][cohort][spmig] > 364)
					MigrateBack[0][cohort][spmig] = MigrateBack[0][cohort][spmig] - 364;
				if(MigrateAway[0][cohort][spmig] < 1)
					MigrateAway[0][cohort][spmig] = 1;
				if(MigrateBack[0][cohort][spmig] < 1)
					MigrateBack[0][cohort][spmig] = 1;

				if((do_debug && (spmig == bm->which_check)) ||
					(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)){
						fprintf(llogfp, "sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (migwindow%d: %d, VarTime3: %d, sp_Migrate%d_Time: %d, VarTime4: %d, sp_Migrate%d_Return: %d)\n",
						bm->spNAME[spmig], cohort, 0, MigrateAway[0][cohort][spmig], 0, MigrateBack[0][cohort][spmig], 0, mig_window, VarTime3, 0, sp_Migrate_Time, VarTime4, 0, sp_Migrate_Return);
				}
			}

		}
	}

	/* Other invertebrate migration out of model domain */
	for(i=0; i<2; i++){
		switch(i){
		case ZLmigrateout_id: /* Large zooplankton */
			//spmig = ZLmigrate_id;
			spmig = ZLguild_id;
			sp = ZLguild_id;
			break;
		case BMLmigrateout_id: /* Prawns */
			//spmig = BMLmigrate_id;
			spmig = BMLguild_id;
			sp = BMLguild_id;
			break;
		default:
			quit("Only ZL and BML are the only invertebrates that currently migrate out of the model - how did it get here?\n");
			break;
		}
		migrate_sp = 0;
		migrate2_sp = 0;
		migrate3_sp = 0;
		if((int)(bm->SP_prms[sp][num_migrate_id]) == 1)
			migrate_sp = 1;

		sp_Migrate_Time = (int)(MigrateIO[spmig][0][0][Time_id]);
		sp_Migrate_Return = (int)(MigrateIO[spmig][0][0][Return_id]);

		sp_Migrate_Time = (int)(MigrateIO[sp][0][0][Time_id]);
		sp_Migrate_Return = (int)(MigrateIO[sp][0][0][Return_id]);


		if(migrate_sp){
			mig_window = (int)floor(ROUNDGUARD + (min(14.0, (abs(sp_Migrate_Return - sp_Migrate_Time) / 2.0))));

			if(bm->flagrandom){
				temp3 = drandom(-mig_window, mig_window);
				if( temp3 < 0.0 )
					VarTime3 = (int)(ceil(temp3 - 0.5));
				else
					VarTime3 = (int)(floor(temp3 + 0.5));

				temp4 = drandom(-mig_window, mig_window);
				if( temp4 < 0.0 )
					VarTime4 = (int)(ceil(temp4 - 0.5));
				else
					VarTime4 = (int)(floor(temp4 + 0.5));
			}
			else{
				VarTime3 = 0;
				VarTime4 = 0.;
			}

			MigrateAway[0][0][spmig] = sp_Migrate_Time + VarTime3;
			MigrateBack[0][0][spmig] = sp_Migrate_Return + VarTime4;

			if(MigrateAway[0][0][spmig] > 364)
				MigrateAway[0][0][spmig] = MigrateAway[0][0][spmig] - 364;
			if(MigrateBack[0][0][spmig] > 364)
				MigrateBack[0][0][spmig] = MigrateBack[0][0][spmig] - 364;
			if(MigrateAway[0][0][spmig] < 1)
				MigrateAway[0][0][spmig] = 1;
			if(MigrateBack[0][0][spmig] < 1)
				MigrateBack[0][0][spmig] = 1;

			if((do_debug && (sp == bm->which_check)) ||
					(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)){
				fprintf(llogfp, "sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (migwindow%d: %d, VarTime3: %d, sp_Migrate%d_Time: %d, VarTime4: %d, sp_Migrate%d_Return: %d)\n",
				bm->spNAME[spmig], 0, 0, MigrateAway[0][0][spmig], 0, MigrateBack[0][0][spmig], 0, mig_window, VarTime3, 0, sp_Migrate_Time, VarTime4, 0, sp_Migrate_Return);
			}
		}
	}
	first_year = 0;

	/* Write out annual stock size file */
	TotalAbundance(bm, bm->dt, -1, llogfp);

	/* Initialse mortality estimate arrays */
	InitMortEst(bm, llogfp);

	/* Scale the groups size (sn and rn values) */
	Scale_Group_Size(bm, llogfp);
	return;
}

/**************************************************************************//**
 *	This routine resets any mortality arrays so can estimate natural
 *  mortality for output. (NB: in some cases some of these already reset
 *  in Psuedo_Estimate_Prm())
 *
 *****************************************************************************/

void InitMortEst(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0, pred = 0;

	/* Re-initialise mortality array for biomass pool invertebrates */
    for(sp = 0; sp < bm->K_num_tot_sp; sp++){

        /* For biomass pool invertebrates store starting biomass */
		if((FunctGroupArray[sp].isVertebrate == FALSE) && (FunctGroupArray[sp].groupType == BIOMASS)){
			bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
			bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
			bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
			bm->calcNstartPerPred[sp][hist_id] = bm->calcNstartPerPred[sp][expect_id];
			bm->calcMnum[sp][expect_id] = 0;
			bm->calcFnum[sp][expect_id] = 0;
			bm->SP_prms[sp][calcupdate_date_id] = 0.0;
			bm->calcNstart[sp][expect_id] = bm->totbiom[sp];
			bm->calcNstartPerPred[sp][expect_id] = bm->totbiom[sp];
			for(pred=0; pred < bm->K_num_tot_sp; pred++){
				bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				bm->calcMnumPerPred[sp][pred][expect_id] = 0;
			}
		}
    }

	return;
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

	//if(bm->tsSizeChange != NULL){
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
	//}
}
