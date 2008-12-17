/**************************************************************************//**
\file
\brief C file for running the calibration tools
\ingroup atecology

    File:		atcalibtools.c
	Created:	5/10/2005
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2005
				Created from previous atbiology.c file
	Purpose:	C file for running the calibration tools for use in Atlantis
				model calibration.
    Note:

    Revisions:

			26-05-2008 Bec Gorton
			Changed all references from bm->VERTind to the tracer arrays associated with
			each functional group. Changed testBalance to expect the boxModel as
            a parameter. This allows the code to be changed to loop over the functional groups
            and use the FunctGroupArray[fgIndex].totNTracers[0] tracer index instead of the
            old tracer indices that were defined seperately for each vertebrate gourp
            (e.g. Planktiv_S_Fish_N_i)

**************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"


/**************************************************************************//**
 *	\brief Routine to test that vertebrate abundance totals haven't
 *	increased erroneously
 *
 *  This routine totals up the numbers in each cohort for each vertebrate group.
 *
 *  Inputs:
 *   MSEBoxModel:	MSEBoxModel data structure
 *
 *  Outputs:
 *   totden:	tot numbers for each vertebrate group in each cohort
 *
 *****************************************************************************/
void TestFishTotal(MSEBoxModel *bm, FPTYPE ***valtr, int calltype, char *spotcall, FILE *llogfp)
{
	int ij = 0, k = 0, n = 0, sp = 0, den;
	FPTYPE diff = 0, buffsize = 0, totold = 0, totnew = 0;

	/* Initialise the totden matrix */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(n=0; n<bm->K_num_cohorts; n++){
			totden[sp][n] = 0.0;
		}
	}

	/* Determine tot numbers per vertebrate group */
	if(!calltype){
		/* Use box model stored values */
		for(ij=0; ij<bm->nbox; ij++){
			if(bm->boxes[ij].type != BOUNDARY){
				for(k=0; k<bm->boxes[ij].nz; k++){
					for(n=0; n<bm->K_num_cohorts; n++){
						for(sp=0; sp<bm->K_num_vert_sp; sp++){
							den = FunctGroupArray[sp].NumsTracers[n];

							totden[sp][n] += bm->boxes[ij].tr[k][den];
						}
					}
				}
			}
		}
	} else {
		/* Use new updated values */
		for(ij=0; ij<bm->nbox; ij++){
			if(bm->boxes[ij].type != BOUNDARY){
				for(k=0; k<bm->boxes[ij].nz; k++){
					for(n=0; n<bm->K_num_cohorts; n++){
						for(sp=0; sp<bm->K_num_vert_sp; sp++){
							den = FunctGroupArray[sp].NumsTracers[n];

							if(ij <= bm->current_box) {
								totden[sp][n] += valtr[ij][k][den];

								/**/
								if(bm->debug && ((bm->debug > debug_stock) && bm->current_box == bm->checkbox && sp == bm->which_check && (bm->dayt > bm->checkstart))){
									fprintf(llogfp,"%s in %d-%d contribs %.16f to totden %e\n",
										bm->spNAME[sp], ij, k, valtr[ij][k][den], totden[sp][n]);
								}
								/**/

							} else {
								totden[sp][n] += bm->boxes[ij].tr[k][den];

								/**/
								if(bm->debug && ((bm->debug > debug_stock) && bm->current_box == bm->checkbox && sp == bm->which_check && (bm->dayt > bm->checkstart))){
									fprintf(llogfp,"%s in %d-%d contribs %.16f to totden %e\n",
										bm->spNAME[sp], ij, k, bm->boxes[ij].tr[k][den], totden[sp][n]);
								}
								/**/
							}
						}
					}
				}
			}
		}
	}

	/* Output results */
	totold = 0;
	totnew = 0;
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		totold = 0;	// Not sure if this is the correct place for these to get set.
		totnew = 0;
		for(n=0; n<bm->K_num_cohorts; n++){
			totold += VERTabund_check[sp][n];
			totnew += totden[sp][n];

			/* Update the abundances */
			VERTabund_check[sp][n] = totden[sp][n];
		}

		diff = totnew - totold;
		buffsize = small * totold;
		if((diff > buffsize) && (diff > small))
			fprintf(llogfp,"time: %e, %s %s gained in size (%e vs now %e so gained %e individuals)\n",
				bm->dayt, spotcall, bm->spNAME[sp], totold, totnew, diff);
	}

	return;
}

/**************************************************************************//**
 *	\brief Calibration tool used to check prey availability given gape limitation
 *	(what prey are actually being caught)
 *
 *	This routine checks gape vs prey for each cohort for each vertebrate group.
 *
 *  Inputs:
 *   MSEBoxModel:	MSEBoxModel data structure
 *   FILE:      log file
 *
 *****************************************************************************/
void  Check_Gape(MSEBoxModel *bm, FILE *llogfp)
{
	char keywithin[BMSLEN];
	char keyless[BMSLEN];
	char keymore[BMSLEN];
	char key[BMSLEN];
	int ij = 0, k = 0, n = 0, sn = 0, rn = 0, den = 0, sp = 0, prey = 0, preyage = 0, chrtstage = 0,
		preychrt = 0, spmig = 0, flag_sp = 0, maxstock_id = 0, i = 0, recdate = 0, spmigrate = 0,
		age_mat = 0, pid = 0;
	int ncells = bm->nbox;
	int ncohorts = bm->K_num_cohorts;
	int nvertsp = bm->K_num_vert_sp;
	int ntotsp = bm->K_num_tot_sp;
	FPTYPE sp_abund = 0, sum_prop = 0, totrec = 0, totrecold = 0, sp_AgeClassSize = 0;

	if(!bm->flaggape && !bm->flagchecksize && !bm->flagdietcheck && !bm->fishout && !bm->coming_to_end)
		return;

	/* Initialise VERTinfo array */
	for(sp=0; sp<nvertsp; sp++){
		for(n=0; n<ncohorts; n++){
			for(ij=0; ij<3; ij++){
				VERTinfo[sp][n][ij] = 0.0;
			}
		}
	}


	/* Set up biomasses to check against */
	for(sp=0; sp<nvertsp; sp++){
		flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
		if(flag_sp){

			for(n=0; n<ncohorts; n++){

				sn = FunctGroupArray[sp].structNTracers[n];
				rn = FunctGroupArray[sp].resNTracers[n];
				den = FunctGroupArray[sp].NumsTracers[n];

				/* Initialise min and max per species */
				sizeMinMax[min_SN_id] = MAXDOUBLE; // Minimum SN
				sizeMinMax[max_SN_id] = 0;		 // Maximum SN
				sizeMinMax[min_RN_id] = MAXDOUBLE; // Minimum RN
				sizeMinMax[max_RN_id] = 0;		 // Maximum RN

				/* Initalise abundance */
				sp_abund = 0;

				for(ij=0; ij<ncells; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						for(k=0; k<bm->boxes[ij].nz; k++){
							sp_abund += bm->boxes[ij].tr[k][den];

							/*
							if(bm->debug && (((bm->debug == debug_age) || (bm->debug == debug_migrate)) && (sp == bm->which_check) && (bm->dayt > bm->checkstart))){
								fprintf(llogfp,"Time: %e, %s-%d box%d-%d added abund: %e\n",
									bm->dayt, bm->spNAME[sp], n, ij, k, bm->boxes[ij].tr[k][den]);
							}
							*/
							if(bm->boxes[ij].tr[k][den] > bm->min_pool){
								/* Check minimum SN */
								if(bm->boxes[ij].tr[k][sn] < sizeMinMax[min_SN_id])
									sizeMinMax[min_SN_id] = bm->boxes[ij].tr[k][sn];
								/* Check maximum SN */
								if(bm->boxes[ij].tr[k][sn] > sizeMinMax[max_SN_id])
									sizeMinMax[max_SN_id] = bm->boxes[ij].tr[k][sn];
								/* Check minimum RN */
								if(bm->boxes[ij].tr[k][rn] < sizeMinMax[min_RN_id])
									sizeMinMax[min_RN_id] = bm->boxes[ij].tr[k][rn];
								/* Check maximum RN */
								if(bm->boxes[ij].tr[k][rn] > sizeMinMax[max_RN_id])
									sizeMinMax[max_RN_id] = bm->boxes[ij].tr[k][rn];
							}
						}
					}
				}

				/* Add in migrating individuals to abundance estimate */
				spmig = sp;
				for(ij=0; ij<3; ij++){
					sp_abund += Migration[spmig][ij][n][DEN_id];

					/*
					if(bm->debug && (((bm->debug == debug_age) || (bm->debug == debug_migrate)) && (sp == bm->which_check) && (bm->dayt > bm->checkstart))){
						fprintf(llogfp,"Time: %e, %s-%d mig-%d added abund: %e\n",
							bm->dayt, bm->spNAME[sp], n, ij, Migration[spmig][ij][n][DEN_id]);
					}
					*/

					if(Migration[spmig][ij][n][DEN_id] > bm->min_pool){
						/* Check minimum SN */
						if(Migration[spmig][ij][n][SN_id]  < sizeMinMax[min_SN_id])
							sizeMinMax[min_SN_id] = Migration[spmig][ij][n][SN_id];
						/* Check maximum SN */
						if(Migration[spmig][ij][n][SN_id] > sizeMinMax[max_SN_id])
							sizeMinMax[max_SN_id] = Migration[spmig][ij][n][SN_id];
						/* Check minimum RN */
						if(Migration[spmig][ij][n][RN_id] < sizeMinMax[min_RN_id])
							sizeMinMax[min_RN_id] = Migration[spmig][ij][n][RN_id];
						/* Check maximum RN */
						if(Migration[spmig][ij][n][RN_id] > sizeMinMax[max_RN_id])
							sizeMinMax[max_RN_id] = Migration[spmig][ij][n][RN_id];
					}
				}

				/* If no individuals left check size again with relaxed density constraints */
				if(flag_sp && ((sp_abund < bm->min_pool) || (sizeMinMax[min_SN_id] > (MAXDOUBLE / 4.0)))){
					for(ij=0; ij<ncells; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							for(k=0; k<bm->boxes[ij].nz; k++){
								sp_abund += bm->boxes[ij].tr[k][den];

								/* Check minimum SN */
								if(bm->boxes[ij].tr[k][sn] < sizeMinMax[min_SN_id])
									sizeMinMax[min_SN_id] = bm->boxes[ij].tr[k][sn];
								/* Check maximum SN */
								if(bm->boxes[ij].tr[k][sn] > sizeMinMax[max_SN_id])
									sizeMinMax[max_SN_id] = bm->boxes[ij].tr[k][sn];
								/* Check minimum RN */
								if(bm->boxes[ij].tr[k][rn] < sizeMinMax[min_RN_id])
									sizeMinMax[min_RN_id] = bm->boxes[ij].tr[k][rn];
								/* Check maximum RN */
								if(bm->boxes[ij].tr[k][rn] > sizeMinMax[max_RN_id])
									sizeMinMax[max_RN_id] = bm->boxes[ij].tr[k][rn];
							}
						}
					}
				}

				/* Determine average size for each species */
				VERTinfo[sp][n][SN_id] = (sizeMinMax[min_SN_id] + sizeMinMax[max_SN_id]) / 2.0;
				VERTinfo[sp][n][RN_id] = (sizeMinMax[min_RN_id] + sizeMinMax[max_RN_id]) / 2.0;
				if(!FunctGroupArray[sp].speciesParams[flag_id])
					VERTinfo[sp][n][DEN_id] = initVERTinfo[sp][n][DEN_id] + small;
				else
					VERTinfo[sp][n][DEN_id] = sp_abund;
			}
		}
	}

	if(bm->flagchecksize || bm->coming_to_end){
		for(sp=0; sp<nvertsp; sp++){
			flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
			sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
			maxstock_id = (int)(FunctGroupArray[sp].speciesParams[numstock_id]);
			spmigrate = (int)(FunctGroupArray[sp].cohortSpeciesParams[0][num_migrate_id]);
			age_mat = (int)(FunctGroupArray[sp].speciesParams[age_mat_id]);

			if(flag_sp){
				/* Recruitment check */
				totrec = 0;
				totrecold = 0;
				for(k=0; k<bm->K_num_stocks_per_sp; k++){
					totrec += VERTembryo[sp][k];
					totrecold += VERTembryoOld[sp][k];
				}
				if(totrec || totrecold){
					fprintf(llogfp,"%s has %e (%e + %e old) larvae in watercolumn - spawndate: %d, settledate: %d (wrap: %d)\n",
						bm->spNAME[sp], totrec + totrecold, totrec, totrecold, Spawn_Now[sp], StartDay[sp], Wrap[sp]);
				}

				for(n=0; n<ncohorts; n++){
					/* Migration check */
					if( n < age_mat )
						pid = 0;
					else
						pid = 1;

					for(k=0; k<3; k++){
						if(spmigrate && (((MigrateIO[sp][pid][k][Time_id] > MigrateIO[sp][pid][k][Return_id]) && (bm->TofY < MigrateBack[k][pid][sp])) || ((MigrateIO[sp][pid][k][Time_id] > MigrateIO[sp][pid][k][Return_id]) && (bm->TofY > MigrateAway[k][pid][sp])))){
							fprintf(llogfp,"%s - migration %d underway (return %d)\n",
								bm->spNAME[sp], k, MigrateBack[k][pid][sp]);
						}
					}

					/* Size structure */
					fprintf(llogfp,"%s-%d sn-%d %e, rn-%d %e, den-%d %e (SN: %e, RN: %e, DEN: %e vs initSN: %e, initRN: %e, initDEN: %e)\n",
						bm->spNAME[sp], n, n, VERTinfo[sp][n][SN_id] / (initVERTinfo[sp][n][SN_id] + small), n, VERTinfo[sp][n][RN_id] / (initVERTinfo[sp][n][RN_id] + small), n, VERTinfo[sp][n][DEN_id] / (initVERTinfo[sp][n][DEN_id] + small), VERTinfo[sp][n][SN_id], VERTinfo[sp][n][RN_id], VERTinfo[sp][n][DEN_id], initVERTinfo[sp][n][SN_id], initVERTinfo[sp][n][RN_id], initVERTinfo[sp][n][DEN_id]);
				}

				/* Age distribution summary */
				if(bm->flagagecheck || bm->coming_to_end){
					recdate = -1;
					if(!Wrap[sp]){
						recdate = StartDay[sp];
					}
					if(WrapOld[sp]){
						recdate = StartDayOld[sp];
					}

					fprintf(llogfp,"Current TofY: %d, AgeDate: %d, SpawnDate: %d, RecruitDate:%d (Wrap: %d, WrapOld: %d) ageclass_size: %e\n",
						bm->TofY, Age_Now[sp], Spawn_Now[sp], recdate, Wrap[sp], WrapOld[sp], sp_AgeClassSize);
					for(n=0; n<ncohorts; n++){
						for(i=0; i<maxstock_id; i++){
							sum_prop = 0;
							fprintf(llogfp,"%s-%d stock: %d", bm->spNAME[sp], n, i);
							for(k=0; k<sp_AgeClassSize; k++){
								sum_prop += bm->tempVERTpopratio[i][sp][n][k];
								fprintf(llogfp," nc-%d: %e", k, bm->tempVERTpopratio[i][sp][n][k]);
							}
							fprintf(llogfp," sumprop: %e\n", sum_prop);
						}
					}
				}
			}
		}
	}

	if(!bm->flaggape && !bm->flagdietcheck &&!bm->fishout && !bm->coming_to_end)
		return;

	/* Check gape match */
	if(bm->flaggape){
		for(sp=0; sp<nvertsp; sp++){    // Predator
			flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
			if(flag_sp){
				for(n=0; n<ncohorts; n++){  // Predator age groups
					if(n < FunctGroupArray[sp].speciesParams[age_mat_id])
						chrtstage = 0;
					else
						chrtstage = 1;

					/* Print output - predator name */
					fprintf(llogfp,"Predator: %s cohort: %d, KLP: %e, KUP: %e\n",
						bm->spNAME[sp], n, FunctGroupArray[sp].speciesParams[KLP_id], FunctGroupArray[sp].speciesParams[KUP_id]);

					for(preychrt=0; preychrt<bm->K_num_cohorts; preychrt++){  // Prey age groups
						sprintf(keywithin," ");
						sprintf(keymore," ");
						sprintf(keyless," ");
						for(prey=0; prey<bm->K_num_vert_sp; prey++){		  // Prey
							if(preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
								preyage = 0;
							else
								preyage = 1;

							/* Check to see if groups are active and if link is non-zero */
							if(FunctGroupArray[sp].speciesParams[flag_id] && FunctGroupArray[prey].speciesParams[flag_id] && (bm->pSPVERTeat[sp][prey][chrtstage][preyage] > 0.0)){

								/* Check to see if fit in gape */
								if(VERTinfo[prey][preychrt][SN_id] >= FunctGroupArray[sp].speciesParams[KLP_id] * VERTinfo[sp][n][SN_id]){
								/* Above lower gape */

									if(VERTinfo[prey][preychrt][SN_id] <= FunctGroupArray[sp].speciesParams[KUP_id] * VERTinfo[sp][n][SN_id]){
									/* Less than upper gape */
										sprintf(key,"%s %s-%d", keywithin, bm->spNAME[prey], preychrt);
										sprintf(keywithin,"%s", key);
									} else {
									/* Above upper gape */
										if(VERTinfo[prey][preychrt][SN_id] > VERTinfo[sp][n][SN_id]){
											sprintf(key,"%s %s-%d (>SN %e)", keymore, bm->spNAME[prey], preychrt, VERTinfo[prey][preychrt][SN_id] / VERTinfo[sp][n][SN_id]);
											sprintf(keymore,"%s", key);
										} else {
											sprintf(key,"%s %s-%d (%e)", keymore, bm->spNAME[prey], preychrt, VERTinfo[prey][preychrt][SN_id] / VERTinfo[sp][n][SN_id]);
											sprintf(keymore,"%s", key);
										}
									}
								} else {
								/* Less than lower gape */
									sprintf(key,"%s %s-%d (%e)", keyless, bm->spNAME[prey], preychrt, VERTinfo[prey][preychrt][SN_id] / VERTinfo[sp][n][SN_id]);
									sprintf(keyless,"%s", key);
								}
							}
						}

						/* Print output - predator name */
						if( strcmp(keywithin, " ") == 0)
							fprintf(llogfp,"Preychrt: %d, Nothing available\n", preychrt);
						else
							fprintf(llogfp,"Preychrt: %d, Can eat %s\n", preychrt, keywithin);
						if( strcmp(keyless, " ") == 0){
							/* Nothing to do - don't print out as no info content */
						} else
							fprintf(llogfp,"Preychrt: %d, Too small %s\n", preychrt, keyless);
						if( strcmp(keymore, " ") == 0){
							/* Nothing to do - don't print out as no info content */
						} else
							fprintf(llogfp,"Preychrt: %d, Too large %s\n", preychrt, keymore);

					}
				}
			}
		}
	}

	if(!bm->flagdietcheck && !bm->fishout && !bm->coming_to_end)
		return;




	/* Diet matrix check */
	fprintf(llogfp,"Pred ");
	for(sp=0; sp<ntotsp; sp++){
		fprintf(llogfp,"%s ", bm->spNAME[sp]);
	}
	fprintf(llogfp,"\n");

	/* With labels in place dump the diet match up */
	for(ij=0; ij<ntotsp; ij++){
		fprintf(llogfp,"%s ", bm->spNAME[ij]);
		for(sp=0; sp<ntotsp; sp++){
			/* Print out diet matrix */
			fprintf(llogfp,"%d ", DIET_check[ij][sp]);
			/* And reinitialise it */
			DIET_check[ij][sp] = 0;
		}
		fprintf(llogfp,"\n");
	}



	/* Report cumulative total fisheries for the year to date */
	if(bm->fishout)
		Report_Fisheries_Stats(bm, llogfp);

	return;

}


/**************************************************************************//**
 *	Testing routines
 *
 *****************************************************************************/

/**************************************************************************//**
 *
 *	\brief This routine check the difference between the sum of all
 *	values in *Y and yc.
 *
 *  Inputs:
 *	*Y: pointer to a vector,
 *	yc: a single value, and
 *    *str: a string of text.
 *****************************************************************************/
void testBalance(MSEBoxModel *bm, FPTYPE *Y, FPTYPE yc, char *str)
{
    FPTYPE testsum;
    int fgIndex;

    testsum = 0.0;

    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
             testsum += Y[FunctGroupArray[fgIndex].totNTracers[0]];
        }
    }

    testsum = Y[FunctGroupArray[PLguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[PSguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[DFguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[ZSguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[ZMguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[ZLguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[ZGguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[CEPguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[CEPguild_id].totNTracers[1]];
    testsum += Y[FunctGroupArray[PWNguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[PWNguild_id].totNTracers[1]];
    testsum += Y[FunctGroupArray[PBguild_id].totNTracers[0]];
    testsum += Y[DON_i];
    testsum += Y[NH3_i];
    testsum += Y[NO3_i];
    testsum += Y[FunctGroupArray[DLguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[DRguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[DCguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[BBguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[BOguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[BDguild_id].totNTracers[0]];
    testsum += Y[FunctGroupArray[BCguild_id].totNTracers[0]];

	/*

  testsum = Y[Diatom_N_i];
  testsum += Y[FunctGroupArray[PSguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[DFguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[ZSguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[ZMguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[ZLguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[ZGguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[CEPguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[CEPguild_id].totNTracers[1]];
  testsum += Y[FunctGroupArray[PWNguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[PWNguild_id].totNTracers[1]];
  testsum += Y[FunctGroupArray[PBguild_id].totNTracers[0]];
  testsum += Y[DON_i];
  testsum += Y[NH3_i];
  testsum += Y[NO3_i];
  testsum += Y[FunctGroupArray[DLguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[DRguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[DCguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BBguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BOguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BDguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BCguild_id].totNTracers[0]];
  testsum += Y[Planktiv_S_Fish_N_i];
  testsum += Y[Planktiv_L_Fish_N_i];
  testsum += Y[Pisciv_S_Fish_N_i];
  testsum += Y[Pisciv_D_Fish_N_i];
  testsum += Y[Pisciv_T_Fish_N_i];
  testsum += Y[Pisciv_B_Fish_N_i];
  testsum += Y[Pisciv_O_Fish_N_i];
  testsum += Y[Mesopel_M_Fish_N_i];
  testsum += Y[Mesopel_N_Fish_N_i];
  testsum += Y[Benthopel_Fish_N_i];
  testsum += Y[Demersal_S_Fish_N_i];
  testsum += Y[Demersal_D_Fish_N_i];
  testsum += Y[Demersal_B_Fish_N_i];
  testsum += Y[Demersal_DC_Fish_N_i];
  testsum += Y[Demersal_O_Fish_N_i];
  testsum += Y[Demersal_E_Fish_N_i];
  testsum += Y[Demersal_F_Fish_N_i];
  testsum += Y[Shark_B_N_i];
  testsum += Y[Shark_D_N_i];
  testsum += Y[Shark_P_N_i];
  testsum += Y[Shark_R_N_i];
  testsum += Y[SkateRay_N_i];
  testsum += Y[Seabird_N_i];
  testsum += Y[Penguin_N_i];
  testsum += Y[Pinniped_N_i];
  testsum += Y[Reptile_N_i];
  testsum += Y[Dugong_N_i];
  testsum += Y[Whale_Baleen_N_i];
  testsum += Y[Whale_Tooth_N_i];*/

  if (fabs(testsum+yc) > 10.0e-8)
     quit("Error in model balance for %s: %e != %e\n",str, testsum, yc);
  return;
}

/**************************************************************************//**
 *	\brief This routine check the difference between the sum of all
 *	epibenthic values (in *Y) and yc.
 *
 *  Inputs:
 *	*Y: pointer to a vector of epibenthic values,
 *	yc: a single value, and
 *    *str: a string of text.
 *
 *****************************************************************************/
void testEpiBalance(FPTYPE *Y, FPTYPE yc, char *str)
{
  FPTYPE testsum;


//
//     testsum = Y[FunctGroupArray[SGguild_id].totNTracers[0]]; //Y[Seagrass_N_i];
//  testsum += Y[FunctGroupArray[MAguild_id].totNTracers[0]]; //Y[Macroalgae_N_i];
//  testsum += Y[Filter_Shallow_N_i];
//  testsum += Y[Filter_Deep_N_i];
//  testsum += Y[Filter_Other_N_i];
//  testsum += Y[Macrobenth_Shallow_N_i];
//  testsum += Y[Macrobenth_Deep_N_i];
//  testsum += Y[Megazoobenthos_N_i];
//  testsum += Y[Benthic_grazer_N_i];


  testsum = Y[FunctGroupArray[SGguild_id].totNTracers[0]]; //Y[Seagrass_N_i];
  testsum += Y[FunctGroupArray[MAguild_id].totNTracers[0]]; //Y[Macroalgae_N_i];
  testsum += Y[FunctGroupArray[BFSguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BFDguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BFFguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BFSguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BMDguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BMLguild_id].totNTracers[0]];
  testsum += Y[FunctGroupArray[BGguild_id].totNTracers[0]];

  if (fabs(testsum+yc) > 10.0e-8)
     quit("Error in model balance for %s: %e != %e\n",str, testsum, yc);
  return;
}

void testZero(FPTYPE xv, char *str)
{
    if (xv == 0.0)
		quit("Error for  %s == 0.0\n", str);
	return;
}

