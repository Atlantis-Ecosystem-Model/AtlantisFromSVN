/****************************************************************************
    File:		atcalibtools.c 
	Created:	5/10/2005
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2005
				Created from previous atbiology.c file
	Purpose:	C file for running the calibration tools for use in Atlantis
				model calibration.
    Note: 
 
    Revisions: 	

**************************************************************************

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"
  
/*************************************************************************************
Routine to test that vertebrate abundance totals haven't increased erroneously
*/
void TestFishTotal(MSEBoxModel *bm, FPTYPE ***valtr, int calltype, char *spotcall, FILE *llogfp)
{
/*  This routine totals up the numbers in each cohort for each vertebrate group. 
 *
 *  Inputs:
 *   MSEBoxModel:	MSEBoxModel data structure
 *
 *  Outputs:
 *   totden:	tot numbers for each vertebrate group in each cohort
 */
	int ij, k, n, sp, den;
	double diff, buffsize, totold, totnew;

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
							den = VERTind[sp][n][DEN_id];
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
							den = VERTind[sp][n][DEN_id];
							if(ij <= bm->current_box) {
								totden[sp][n] += valtr[ij][k][den];

								/**/
								if((bm->debug > debug_stock) && bm->current_box == bm->checkbox && sp == bm->which_check && (bm->dayt > bm->checkstart)){
								//if(bm->debug && sp == bm->which_check && ( (bm->dayt == 1) || (bm->dayt == 5) || (bm->dayt == 10) || (bm->dayt == 30) || (bm->dayt == 100) || (bm->dayt == 250))){
									fprintf(llogfp,"%s in %d-%d contribs %.16f to totden %e\n", 
										bm->spNAME[sp], ij, k, valtr[ij][k][den], totden[sp][n]);
								}
								/**/

							} else {
								totden[sp][n] += bm->boxes[ij].tr[k][den];

								/**/
								if((bm->debug > debug_stock) && bm->current_box == bm->checkbox && sp == bm->which_check && (bm->dayt > bm->checkstart)){
								//if(bm->debug && sp == bm->which_check && ( (bm->dayt == 1) || (bm->dayt == 5) || (bm->dayt == 10) || (bm->dayt == 30) || (bm->dayt == 100) || (bm->dayt == 250))){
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
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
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

/***************************************************************************************************
Calibration tool used to check prey availability given gape limitation 
(what prey are actually being caught)
*/
void  Check_Gape(MSEBoxModel *bm, FILE *llogfp)
{
/*  This routine checks gape vs prey for each cohort for each vertebrate group. 
 *
 *  Inputs:
 *   MSEBoxModel:	MSEBoxModel data structure
 *   FILE:      log file
 *
 */
	char keywithin[BMSLEN];
	char keyless[BMSLEN];
	char keymore[BMSLEN];
	char key[BMSLEN];
	int ij, k, n, sn, rn, den, sp, prey, preyage, chrtstage, preychrt, spmig, flag_sp,
		maxstock_id, i, recdate, spmigrate, age_mat, pid; 
	int ncells = bm->nbox;
	int ncohorts = bm->K_num_cohorts;
	int nvertsp = bm->K_num_vert_sp;
	int ntotsp = bm->K_num_tot_sp;
	double sp_abund, sum_prop, totrec, totrecold, sp_AgeClassSize;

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
	for(n=0; n<ncohorts; n++){  
		for(sp=0; sp<nvertsp; sp++){ 
			/* Initialise min and max per species */
			sizeMinMax[sp][min_SN_id] = MAXDOUBLE; // Minimum SN
			sizeMinMax[sp][max_SN_id] = 0;		 // Maximum SN
			sizeMinMax[sp][min_RN_id] = MAXDOUBLE; // Minimum RN
			sizeMinMax[sp][max_RN_id] = 0;		 // Maximum RN

			/* Initalise abundance */
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
			sp_abund = 0;

			sn = VERTind[sp][n][SN_id];
			rn = VERTind[sp][n][RN_id];
			den = VERTind[sp][n][DEN_id];

			for(ij=0; ij<ncells; ij++){
				if(bm->boxes[ij].type != BOUNDARY){
					for(k=0; k<bm->boxes[ij].nz; k++){
						sp_abund += bm->boxes[ij].tr[k][den];

						if(((bm->debug == debug_age) || (bm->debug == debug_migrate)) && (sp == bm->which_check) && (bm->dayt > bm->checkstart)){
							fprintf(llogfp,"Time: %e, %s-%d box%d-%d added abund: %e\n", 
								bm->dayt, bm->spNAME[sp], n, ij, k, bm->boxes[ij].tr[k][den]);
						}

						if(bm->boxes[ij].tr[k][den] > bm->min_pool){
							/* Check minimum SN */
							if(bm->boxes[ij].tr[k][sn] < sizeMinMax[sp][min_SN_id])
								sizeMinMax[sp][min_SN_id] = bm->boxes[ij].tr[k][sn];
							/* Check maximum SN */
							if(bm->boxes[ij].tr[k][sn] > sizeMinMax[sp][max_SN_id])
								sizeMinMax[sp][max_SN_id] = bm->boxes[ij].tr[k][sn];
							/* Check minimum RN */
							if(bm->boxes[ij].tr[k][rn] < sizeMinMax[sp][min_RN_id])
								sizeMinMax[sp][min_RN_id] = bm->boxes[ij].tr[k][rn];
							/* Check maximum RN */
							if(bm->boxes[ij].tr[k][rn] > sizeMinMax[sp][max_RN_id])
								sizeMinMax[sp][max_RN_id] = bm->boxes[ij].tr[k][rn];
						}
					}
				}
			}

			/* Add in migrating individuals to abundance estimate */
			spmig = sp;
			for(ij=0; ij<3; ij++){
				sp_abund += Migration[spmig][ij][n][DEN_id];

				if(((bm->debug == debug_age) || (bm->debug == debug_migrate)) && (sp == bm->which_check) && (bm->dayt > bm->checkstart)){
					fprintf(llogfp,"Time: %e, %s-%d mig-%d added abund: %e\n", 
						bm->dayt, bm->spNAME[sp], n, ij, Migration[spmig][ij][n][DEN_id]);
				}

				
				if(Migration[spmig][ij][n][DEN_id] > bm->min_pool){
					/* Check minimum SN */
					if(Migration[spmig][ij][n][SN_id]  < sizeMinMax[sp][min_SN_id])
						sizeMinMax[sp][min_SN_id] = Migration[spmig][ij][n][SN_id];
					/* Check maximum SN */
					if(Migration[spmig][ij][n][SN_id] > sizeMinMax[sp][max_SN_id])
						sizeMinMax[sp][max_SN_id] = Migration[spmig][ij][n][SN_id];
					/* Check minimum RN */
					if(Migration[spmig][ij][n][RN_id] < sizeMinMax[sp][min_RN_id])
						sizeMinMax[sp][min_RN_id] = Migration[spmig][ij][n][RN_id];
					/* Check maximum RN */
					if(Migration[spmig][ij][n][RN_id] > sizeMinMax[sp][max_RN_id])
						sizeMinMax[sp][max_RN_id] = Migration[spmig][ij][n][RN_id];
				}
			}

			/* If no individuals left check size again with relaxed density constraints */
			if(flag_sp && ((sp_abund < bm->min_pool) || (sizeMinMax[sp][min_SN_id] > (MAXDOUBLE / 4.0)))){
				for(ij=0; ij<ncells; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						for(k=0; k<bm->boxes[ij].nz; k++){
							sp_abund += bm->boxes[ij].tr[k][den];

							/* Check minimum SN */
							if(bm->boxes[ij].tr[k][sn] < sizeMinMax[sp][min_SN_id])
								sizeMinMax[sp][min_SN_id] = bm->boxes[ij].tr[k][sn];
							/* Check maximum SN */
							if(bm->boxes[ij].tr[k][sn] > sizeMinMax[sp][max_SN_id])
								sizeMinMax[sp][max_SN_id] = bm->boxes[ij].tr[k][sn];
							/* Check minimum RN */
							if(bm->boxes[ij].tr[k][rn] < sizeMinMax[sp][min_RN_id])
								sizeMinMax[sp][min_RN_id] = bm->boxes[ij].tr[k][rn];
							/* Check maximum RN */
							if(bm->boxes[ij].tr[k][rn] > sizeMinMax[sp][max_RN_id])
								sizeMinMax[sp][max_RN_id] = bm->boxes[ij].tr[k][rn];
						}
					}
				}
			}

			/* Determine average size for each species */
			VERTinfo[sp][n][SN_id] = (sizeMinMax[sp][min_SN_id] + sizeMinMax[sp][max_SN_id]) / 2;
			VERTinfo[sp][n][RN_id] = (sizeMinMax[sp][min_RN_id] + sizeMinMax[sp][max_RN_id]) / 2;
			if(!bm->SP_prms[sp][flag_id])
				VERTinfo[sp][n][DEN_id] = initVERTinfo[sp][n][DEN_id] + small;
			else
				VERTinfo[sp][n][DEN_id] = sp_abund;
		}
	}


	if(bm->flagchecksize || bm->coming_to_end){
		for(sp=0; sp<nvertsp; sp++){ 
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
			sp_AgeClassSize = bm->SP_prms[sp][AgeClassSize_id];
			maxstock_id = (int)(bm->SP_prms[sp][numstock_id]);
			spmigrate = (int)(bm->SP_prms[sp][num_migrate_id]);
			age_mat = (int)(bm->SP_prms[sp][age_mat_id]);
			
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
								sum_prop += tempVERTpopratio[i][sp][n][k];
								fprintf(llogfp," nc-%d: %e", k, tempVERTpopratio[i][sp][n][k]);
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
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
			if(flag_sp){
				for(n=0; n<ncohorts; n++){  // Predator age groups
					if(n < bm->SP_prms[sp][age_mat_id])
						chrtstage = 0;
					else 
						chrtstage = 1;

					/* Print output - predator name */
					fprintf(llogfp,"Predator: %s cohort: %d, KLP: %e, KUP: %e\n", 
						bm->spNAME[sp], n, bm->SP_prms[sp][KLP_id], bm->SP_prms[sp][KUP_id]);

					for(preychrt=0; preychrt<bm->K_num_cohorts; preychrt++){  // Prey age groups
						sprintf(keywithin," ");
						sprintf(keymore," ");
						sprintf(keyless," ");
						for(prey=0; prey<bm->K_num_vert_sp; prey++){		  // Prey
							if(preychrt < bm->SP_prms[prey][age_mat_id])
								preyage = 0;
							else
								preyage = 1;
							
							/* Check to see if groups are active and if link is non-zero */
							if(bm->SP_prms[sp][flag_id] && bm->SP_prms[prey][flag_id] && (bm->pSPVERTeat[sp][prey][chrtstage][preyage] > 0.0)){

								/* Check to see if fit in gape */
								if(VERTinfo[prey][preychrt][SN_id] >= bm->SP_prms[sp][KLP_id] * VERTinfo[sp][n][SN_id]){
								/* Above lower gape */
					
									if(VERTinfo[prey][preychrt][SN_id] <= bm->SP_prms[sp][KUP_id] * VERTinfo[sp][n][SN_id]){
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


/******************************************************************************
Testing routines
*/
void testBalance(double *Y, double yc, char *str)
/*  This routine check the difference between the sum of all 
 *	values in *Y and yc.
 *
 *  Inputs: 
 *	*Y: pointer to a vector,
 *	yc: a single value, and
 *    *str: a string of text.
 */
{
  double testsum;

  testsum = Y[Diatom_N_i];
  testsum += Y[PicoPhytopl_N_i];
  testsum += Y[DinoFlag_N_i];
  testsum += Y[MicroZoo_N_i];
  testsum += Y[Zoo_N_i];
  testsum += Y[Carniv_Zoo_N_i];
  testsum += Y[Gelat_Zoo_N_i];
  testsum += Y[Cephalopod_N1_i];
  testsum += Y[Cephalopod_N2_i];
  testsum += Y[Prawn_N1_i];
  testsum += Y[Prawn_N2_i];
  testsum += Y[Pelag_Bact_N_i];
  testsum += Y[DON_i];
  testsum += Y[NH3_i];
  testsum += Y[NO3_i];
  testsum += Y[Lab_Det_N_i];
  testsum += Y[Ref_Det_N_i];
  testsum += Y[Carrion_N_i];
  testsum += Y[Sed_Bact_N_i];
  testsum += Y[Meiobenth_N_i];
  testsum += Y[Deposit_Feeder_N_i];
  testsum += Y[Benthic_Carniv_N_i];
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
  testsum += Y[Whale_Tooth_N_i];
  
  if (fabs(testsum+yc) > 10.0e-8) 
     quit("Error in model balance for %s: %e != %e\n",str, testsum, yc);
  return;
}

void testEpiBalance(double *Y, double yc, char *str)
/*  This routine check the difference between the sum of all 
 *	epibenthic values (in *Y) and yc.
 *
 *  Inputs: 
 *	*Y: pointer to a vector of epibenthic values,
 *	yc: a single value, and
 *    *str: a string of text.
 */
{
  double testsum;

  testsum = Y[Seagrass_N_i];
  testsum += Y[Macroalgae_N_i];
  testsum += Y[Filter_Shallow_N_i];
  testsum += Y[Filter_Deep_N_i];
  testsum += Y[Filter_Other_N_i];
  testsum += Y[Macrobenth_Shallow_N_i];
  testsum += Y[Macrobenth_Deep_N_i];
  testsum += Y[Megazoobenthos_N_i];
  testsum += Y[Benthic_grazer_N_i];

  if (fabs(testsum+yc) > 10.0e-8) 
     quit("Error in model balance for %s: %e != %e\n",str, testsum, yc);
  return;
}

void testZero(double xv, char *str)
{
    if (xv == 0.0) quit("Error for  %s == 0.0\n", str);
	return;
}

