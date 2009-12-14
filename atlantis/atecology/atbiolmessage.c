/**************************************************************************//**
\file
\brief C file for running the log writing routines for Atlantis ecosystem model
\ingroup atecology

    File:		atbiomessage.c
	Created:	5/10/2005
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2005
				Created from previous atbiology.c file
	Purpose:	C file for running the log writing routines for Atlantis
				ecosystem model
    Note:

    Revisions: 	5/10/2005 Added Write_VirginBiom()

		20/04/2006 Moved calculation of targetspbiom to movement.c.
		This means less knowledge lag for redistribution of effort,
		but allows use in forcing globally imposed catches. As
		effort routine that may call for targetspbiom updates per
		time step anyway then this is less of an issue perfect knowledge
		wise than it could be - may need reconsidering if move away
		from aggregate high technology level fleet model.

		26-05-2008 Bec Gorton
		Changed all references from bm->VERTind to the tracer arrays associated with
		each functional group.

		01/12/2008 Bec Gorton

		Moved all of the static output files into the atEcologyModule. These files are
		opened the first time they are used and then closed when the model run is complete.

		5-6-2008 Beth Fulton
		Added MortPerPred write outs and file creation

		5-6-2008 Bec Gorton
		Moved the MortPerPred file into the atEcologyModule

		15-01-2009 Bec Gorton
		Got rid of the group specific code so move towards generic functional groups.

		20-01-2009 Bec Gorton
		Added the code to create the DietCheck output file. New functions are OutputDietCheck,
		initDietCheckFile and writeDietCheck. OutputDietCheck is called from Check_Gape when the
		bm->dietCheckFlag is true.

		02-02-2009 Beth Fulton
		Changed the writeMortPerPred function to take the log file.

		03-04-2009 Bec Gorton
		Added a debug state check around the debugging code that prints out the BSSslope
		values to the log file in TotalAbundance.

		19-03-2009 Bec Gorton
		Got rid of the cover2guild array. The coverTracer is now checked.
		Added the calculateBoxBiomass function to calculate the biomass of each group
		in each box - this replaces code in TotalAbundance and initPopulations. This code was pretty much
		the same.

		17-09-2009 Bec Gorton
		Fixed a formatting issue in the mortality files. Got rid of the additional space before
		the first functional group.

		15-12-2009 Bec Gorton
		Trunk merge 1433 -  Added code to print out the summation of the prey mortality to the
		mortality per pred output file.


**************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include <atecology.h>

char *HABITAT_NAMES[] = {"WC", "SED", "EPIBENTHIC"};

/**************************************************************************//**
 *	Starvation Notice
 *	when vertebrate getting insufficient food to cover maintence costs
 *	This routine totals up the numbers in each cohort for each vertebrate group.
 *
 *  Inputs:
 *   MSEBoxModel:	MSEBoxModel data structure
 *   FILE:      log file
 *****************************************************************************/
void  Starve_Notice(MSEBoxModel *bm, FILE *llogfp) {

    int ij, k, starve_now;

    if (!bm->flagstarve)
        return;

    /* Identify any starving vertebrate group */
    for (k=0; k<bm->K_num_tot_sp; k++) {
    	if(FunctGroupArray[k].isVertebrate == TRUE){
			starve_now = 0;
			for (ij=0; ij<bm->nbox; ij++) {
				if (starve_vert[k][ij])
					starve_now = 1;
			}
			if (starve_now) {
				fprintf(llogfp, "time: %e, species %s is starving in box", bm->dayt, FunctGroupArray[k].groupCode);
				for (ij=0; ij<bm->nbox; ij++) {
					if (starve_vert[k][ij])
						fprintf(llogfp," %d", ij);
					starve_vert[k][ij] = 0;
				}
				fprintf(llogfp,"\n");
			}
    	}
    }

    return;
}
/*
 * \brief Calculate the biomass within the given box.
 *
 * This function will loop over each water column layer in the given box and calculate the
 * biomass of each functional group in that layer. The biomass will be added to the value in the
 * bm->totbiom array for this group. Similarly the tot_SSB value for the group is calculated as the
 * biomass * the spawning proportion and the biomass of this group is added to the species biomass in the
 * reporting region as specified by the nreg input parameter.
 * If the isInitPops flag is true then this function call was made from within initPopulations and
 * the following arrays are also updated:
 * 		bm->targetspbiom
 * 		totden
 * 		bm->calcNstart
 * 		bm->stock_struct_prop
 * 		tot_yoy
 *
 * The function then loops over each sediment layer and the epibenthic layer and updates the
 * biomass arrays.
 *
 *
 * @param bm : The pointer to the BoxModel structure
 * @param llogfp: The log file
 * @param ij: The box index
 * @param nreg: The biomass reporting region for this box
 * @param isInitPops: If TRUE then this call has been made from initPopulations so initial setps
 * 	are doen to initialise the targetspbiom and other arrays.
 */
void calculateBoxBiomass(MSEBoxModel *bm, FILE *llogfp, int ij, int nreg, int isInitPops)
{
	int sp, sn, rn, den, pid, n, nid;
	int k, fished_chrt, stock_id;
	FPTYPE biomass;
	int diff, relk;


	diff = bm->wcnz - bm->boxes[ij].nz;
	for(k=0; k<bm->boxes[ij].nz; k++){	// loop through each layer in this box.
		relk = k + diff;
		for(sp = 0; sp < bm->K_num_tot_sp; sp++){
			 switch(FunctGroupArray[sp].groupType){
					case AGE_STRUCTURED:
						fished_chrt = (int)(FunctGroupArray[sp].speciesParams[Age95pcntV_id]);
						if(fished_chrt < (bm->K_num_cohorts/2))
							fished_chrt = (bm->K_num_cohorts/2);

						for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
							sn = FunctGroupArray[sp].structNTracers[n];
							rn = FunctGroupArray[sp].resNTracers[n];
							den = FunctGroupArray[sp].NumsTracers[n];
							biomass = (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn])* bm->boxes[ij].tr[k][den] * FunctGroupArray[sp].habitatCoeffs[WC];

							bm->totbiom[sp] += biomass;
							tot_SSB[sp] += bm->FSPB[sp][n]*biomass;

							/* If this is the initPopulations call then do the extra steps */
							if(isInitPops == FALSE){
								bm->reg_prop[sp][nreg] += biomass;
							}else{
								bm->initreg_prop[sp][nreg] += biomass;


								/* Need to store target species biomass here so can be used in calculations for Dan Holland's
								   economically based effort model (movement code not executed before Economics done, so need
								   to do the first round of values here first, so don't just end up with zero values everywhere
								   and no valid effort allocation).
								 */
								bm->targetspbiom[sp][ij] += biomass;

								totden[sp][n] += bm->boxes[ij].tr[k][den];
								if(n == fished_chrt){
									bm->calcNstart[sp][hist_id] += bm->boxes[ij].tr[k][den];
								}

								/**/
								if(bm->debug && ((bm->debug > debug_stock) && (sp == bm->which_check))){
									fprintf(llogfp,"%s in %d-%d contribs %.16f to totden:%d %e\n",
											FunctGroupArray[sp].groupCode, ij, k, bm->boxes[ij].tr[k][den], n, totden[sp][n]);

								}
								/**/

								/* Get initial young-of-the-year stock sizes - so can check
								for artifical reseeding */
								stock_id = getCurrentStockID(bm, sp, ij, relk);

								bm->stock_struct_prop[sp][n][stock_id] += bm->boxes[ij].tr[k][den];

								if  (
										bm->debug &&
										(
											(bm->debug == debug_stock) &&
											((sp == bm->which_check) || (sp == bm->move_check))
										)
									){
									fprintf
										(
											llogfp,
											"sp: %s, adding: %e, stock-%d: %e, totden: %e\n",
											FunctGroupArray[sp].groupCode,
											bm->boxes[ij].tr[k][den],
											stock_id,
											bm->stock_struct_prop[sp][n][stock_id],
											totden[sp][n]
										);
								}

								/* Starting YOY */
								if(n == 0)
									tot_yoy[sp][stock_id] +=
										(
											boxVERTpopratio[ij][k][sp][0][0] *
											(bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) *
											bm->boxes[ij].tr[k][den]
										);

							 }
						}
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
							pid = FunctGroupArray[sp].totNTracers[n];
							biomass = bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];

							bm->totbiom[sp] += biomass;
							if(isInitPops == TRUE){
								bm->targetspbiom[sp][nreg] += biomass;
								bm->initreg_prop[sp][nreg] += biomass;
							}
							else{
								bm->reg_prop[sp][nreg] += biomass;
							}
						}
						break;
					 case BIOMASS:

						if(FunctGroupArray[sp].invert_type != REF_DET  && FunctGroupArray[sp].invert_type != LAB_DET){
							pid = FunctGroupArray[sp].totNTracers[0];
							biomass = bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];

							bm->totbiom[sp] += biomass;

							if(isInitPops == TRUE){
								bm->initreg_prop[sp][nreg] += biomass;
							}else{
								bm->reg_prop[sp][nreg] += biomass;
							}

							//fprintf(llogfp, "ij = %d, k = %d, bm->initreg_prop[%d][nreg] = %.20e\n", ij, k, sp, bm->initreg_prop[sp][nreg]);

						}
						break;
			 }
         }

        pid = NH3_i;			/* Water column DIN - use hardwired references as above and
							beyond dynamic numbers used for prey elsewhere in the code */
        nid = bm->DIN_id;
        bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
        if(isInitPops == TRUE){
        	bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
        }else{
           	bm->reg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
        }

        pid = NO3_i;
        nid = bm->DIN_id;
        bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
        if(isInitPops == TRUE){
        	bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
        }else{
        	bm->reg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
		}

    }

    for(k=0; k<bm->boxes[ij].sm.nz; k++){ // Loop through each sediment layer
        for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        	switch(FunctGroupArray[sp].groupType){
				case AGE_STRUCTURED:
					/* Do nothing  - this is not yet supported.*/
				   break;
				case AGE_STRUCTURED_BIOMASS:
				   /* Do nothing  - this is not yet supported.*/
					break;
				case BIOMASS:
					//TODO: Fix this.
					if(FunctGroupArray[sp].invert_type != LG_PHY && FunctGroupArray[sp].invert_type != SM_PHY){

						pid = FunctGroupArray[sp].totNTracers[0];
						/* Calculate the biomass of this group in this cell */
						biomass =  bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[SED];

						bm->totbiom[sp] += biomass;

						if(isInitPops == TRUE){
							if(FunctGroupArray[sp].isImpacted == TRUE)
								bm->targetspbiom[sp][ij] += biomass;
							bm->initreg_prop[sp][nreg] += biomass;
						}else{
							bm->reg_prop[sp][nreg] += biomass;
						}
					}
					break;

			}
		}
    }

    /* The eipbenthic layer */
    for(sp = 0; sp < bm->K_num_tot_sp; sp++){
    	switch(FunctGroupArray[sp].groupType){
            case AGE_STRUCTURED:
                /* Do nothing  - this is not yet supported.*/
               break;
            case AGE_STRUCTURED_BIOMASS:
               /* Do nothing  - this is not yet supported.*/
                break;
            case BIOMASS:
                pid = FunctGroupArray[sp].totNTracers[0];
                 /* Calculate the biomass of this group in this cell */
                 if(FunctGroupArray[sp].habitatCoeffs[EPIFAUNA] > 0)
                    biomass =  bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
                else
                    biomass = 0.0;

                bm->totbiom[sp] += biomass;



        		if(isInitPops == TRUE){
        			if(FunctGroupArray[sp].isImpacted == TRUE)
        				bm->targetspbiom[sp][ij] += biomass;
					bm->initreg_prop[sp][nreg] += biomass;
				}else{
					bm->reg_prop[sp][nreg] += biomass;
				}


        		//fprintf(llogfp, "sm ij = %d, k = %d, bm->initreg_prop[%d][nreg] = %.20e\n", ij, k, sp, bm->initreg_prop[sp][nreg]);

                break;

    	}
    }
   // quit("");
}

void printBiomassValue(MSEBoxModel *bm, int call_type, FILE *llogfp, int sp)
{
	if (!call_type) {
		/* Final biomass results */
		if (!bm->totinitpop[sp]) {
			fprintf(llogfp,"Time: %e, species %s is at %f of virgin biomass (now %f t vs virgin %f t)\n",
					bm->dayt, FunctGroupArray[sp].groupCode, (FPTYPE)1.0, bm->totfishpop[sp] * bm->X_CN * mg_2_tonne, bm->totinitpop[sp] * bm->X_CN * mg_2_tonne);
		} else {
			fprintf(llogfp,"Time: %e, species %s is at %f of virgin biomass (now %f t vs virgin %f t)\n",
					bm->dayt, FunctGroupArray[sp].groupCode, bm->totfishpop[sp] / bm->totinitpop[sp], bm->totfishpop[sp] * bm->X_CN * mg_2_tonne, bm->totinitpop[sp] * bm->X_CN * mg_2_tonne);
		}
	} else {
		fprintf(llogfp,"Time: %e, box%d-%d, species %s is %f\n",
				bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[sp].groupCode, bm->totbiom[sp] * bm->X_CN * mg_2_tonne);
	}
}
/**************************************************************************//**
 *	Routine to determine current overall biomasses per group
 *
 *	Assumes that call_type of 0 wants info across the model domain, and
 *	a call_type of 1 is box specific
 *
 *****************************************************************************/
void TotalAbundance(MSEBoxModel *bm, FPTYPE dt, int call_type, FILE *llogfp) {

	int ij = 0, k = 0, n = 0, sp = 0, nreg = 0,
		spmigin = 0, flagstockout = 0;
	int ncells = bm->nbox;
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
	FPTYPE coverindx = 0, regtot = 0;
    int cohort, fgIndex;

    if (verbose > 0)
        printf("Doing TotalAbundance\n");

    if (call_type < -1)
        bm->coming_to_end = 1;
    else
        bm->coming_to_end = 0;

    /* Identify annual call and reset to global so correct calculations done,
    also set flagstockout to indicate need to write out Virgin Biomass file */
    if (call_type < 0) {
        call_type = 0;
        flagstockout = 2;
    }

    /* Biomass info needed for effort management */
    if (bm->need_pops) {
        for (sp=0; sp<totnum; sp++) {
            bm->totbiom[sp] = 0.0;
            bm->totfishpop[sp] = 0.0;
            tot_SSB[sp] = 0.0;

            for (nreg=0; nreg<bm->K_num_active_reg; nreg++)
                bm->reg_prop[sp][nreg] = 0.0;
        }

        /* Add in migrators if they exist */
        if (!call_type) {

        	/* Vertebrates */
            for (sp=0; sp< bm->K_num_tot_sp; sp++) {
            	if(FunctGroupArray[sp].isVertebrate == TRUE){
            		spmigin = 0;
            		if (FunctGroupArray[sp].speciesParams[num_migrate_id] > 0)
            			spmigin = 1;

            		for (n=0; n<FunctGroupArray[sp].numCohorts; n++) {
            			for (ij=0; ij<3; ij++) {
            				if (spmigin) {
            					bm->totbiom[sp] += (Migration[sp][ij][n][SN_id] + Migration[sp][ij][n][RN_id]) * Migration[sp][ij][n][DEN_id];

                            /* No regional contributions considered */
            				}
            			}
            		}
            	}
            }

            for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
                if (FunctGroupArray[fgIndex].isVertebrate == FALSE && FunctGroupArray[fgIndex].isMobile == TRUE) {
                    for (cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++) {
                        if (FunctGroupArray[fgIndex].sp_geo_move == FALSE)
                            continue;

                        for (k=0; k<3; k++) {
                            bm->totbiom[fgIndex] += Migration[fgIndex][k][cohort][DEN_id];

                            /* No regional contributions - considered */
                        }
                    }
                }
            }
        }

		/** Work out the total biomass in the model domain for all groups, the biomass
        per box for the groups targeted by fisheries and the ecological indicators **/

        /* Initialise the ecological indicators */
        bm->ecolindx[PDratio_id] = 0;
        bm->ecolindx[FPFVratio_id] = 0;
        bm->ecolindx[DivCount_id] = 0;
        bm->ecolindx[InfEpi_id] = 0;
        bm->ecolindx[coverindx_id] = 0;
        coverindx = 0;

        for (ij=0; ij<ncells; ij++) {
            nreg = bm->regID[ij];

            if ((!call_type && bm->boxes[ij].type != BOUNDARY) || (call_type && ij == bm->current_box)) {

            	/* Calculate the biomass of each functional group in this box */
            	calculateBoxBiomass(bm, llogfp, ij, nreg, FALSE);

                if (call_type) {
                    break;
                }

                /* Ecological indicators */
                bm->ecolindx[PDratio_id] += bm->diagnost[ij][PelDem_ratio_i] / (bm->nbox - bm->nboundary);
                bm->ecolindx[FPFVratio_id] += bm->diagnost[ij][PiscPlank_ratio_i] / (bm->nbox - bm->nboundary);
                bm->ecolindx[DivCount_id] += bm->diagnost[ij][DivCount_i] / (bm->nbox - bm->nboundary);
                bm->ecolindx[InfEpi_id] += bm->diagnost[ij][InfEpi_ratio_i] / (bm->nbox - bm->nboundary);
                for(k = 0; k < bm->K_num_tot_sp; k++){
                	if(FunctGroupArray[k].CoverTracer != -1 && FunctGroupArray[k].speciesParams[flag_id] == TRUE){
                		coverindx += bm->boxes[ij].epi[FunctGroupArray[k].CoverTracer];
                	}
                }
                bm->ecolindx[coverindx_id] += coverindx / (bm->nbox - bm->nboundary);

                /*
                fprintf(llogfp,"PelDem_ratio_i: %d, PiscPlank_ratio_i: %d, DivCount_i: %d, InfEpi_ratio_i: %d\n",
                	PelDem_ratio_i, PiscPlank_ratio_i, DivCount_i, InfEpi_ratio_i);
                fprintf(llogfp,"Time: %e, ij: %d, PD: %e, FPFV: %e, Div: %e, IE: %e, cover: %e, denom: %d (box: %d, boundary: %d)\n",
                	bm->dayt, ij, bm->diagnost[ij][PelDem_ratio_i], bm->diagnost[ij][PiscPlank_ratio_i], bm->diagnost[ij][DivCount_i], bm->diagnost[ij][InfEpi_ratio_i], bm->ecolindx[coverindx_id], (bm->nbox - bm->nboundary), bm->nbox, bm->nboundary);
                */
            }
        }

       // output1DArray(llogfp, bm->totbiom, bm->K_num_tot_sp+1, "- after tracers added bm->totbiom");
//        output2DArray(llogfp, bm->reg_prop, bm->K_num_reg, bm->K_num_tot_sp+1, "bm->reg_prop");
//        quit("");


        //output1DArray(llogfp, bm->totbiom, bm->K_num_tot_sp+1, "- after tracers added bm->totbiom");
       // output2DArray(llogfp, bm->reg_prop, bm->K_num_reg, bm->K_num_tot_sp+1, "bm->reg_prop");
       // output2DArray(llogfp, bm->reg_prop, bm->K_num_reg, bm->K_num_tot_sp+1, "in TotalAbundance");

        /* Only update the other arrays if a global call not a local debugging call */
        if (!call_type) {
            bm->ecolindx[BSSslope_id] = 0;

            /* Current total population size */
            for (sp=0; sp<totnum; sp++) {
                bm->totfishpop[sp] = bm->totbiom[sp];

                /** Regional contributions **/
                /* As no migrators considered for the regional proportions - as yet - then
                   sum here as regtot may not equal totbiom (which includes migrators)
                */
                regtot = 0;
                for (nreg=0; nreg<bm->K_num_active_reg; nreg++) {
                    regtot += bm->reg_prop[sp][nreg];
                }
                /* Make reg_prop trully proportions */
                for (nreg=0; nreg<bm->K_num_active_reg; nreg++) {
                    bm->reg_prop[sp][nreg] = bm->reg_prop[sp][nreg] / (regtot + small_num);
                }
            }
            /* Find BSS - numerator and denominator to be all in kg in calculation */
            bm->ecolindx[BSSslope_id] = ((bm->totfishpop[bm->smallID] - bm->totfishpop[bm->largeID]) * bm->X_CN * mg_2_tonne) / (log(bm->smallsize) - log(bm->largesize) + small_num);

            if(bm->debug >= debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
				fprintf(llogfp,"BSSslope: %e, fishpop[small-%s]: %e, fishpop[large-%s]: %e, log(smallsize): %e, smallsize: %e, log(largesize): %e, largesize: %e\n",
					bm->ecolindx[BSSslope_id],
					FunctGroupArray[bm->smallID].groupCode,
					bm->totfishpop[bm->smallID],
					FunctGroupArray[bm->largeID].groupCode,
					bm->totfishpop[bm->largeID],
					log(bm->smallsize),
					bm->smallsize,
					log(bm->largesize),
					bm->largesize);
            }


            /* If not an annual call then do all other necessary checks */
            if (!flagstockout) {
                /* If need to reinitialise populations do so now */
                if (bm->flagreinitpop && bm->dayt == bm->reinit_pop_day) {
                    for (sp=0; sp<totnum; sp++)
                        bm->totinitpop[sp] = bm->totfishpop[sp];
                }

                /* Determine whether stock so depressed would trigger "recovery pulse" in stock
                recruitment model 7 - Beverton Holt with "encouraged recovery" */
                if ((bm->TofY == 0) && bm->flagday) {
                    fprintf(llogfp,"\n");
                }

                if (bm->t > bm->tsumoutnext || bm->t > bm->tstop - 86400.0) {
                    /* Every tsumout days of the run give stock state summary */
                    flagstockout = 1;
                    bm->tsumoutnext = bm->t + bm->tsumout;
                }
            }
        }


        /* If annual call write to Biom.txt file */
        if (flagstockout == 2) {
            Write_VirginBiom(bm);
            return;
        }

        /* If non-annual call proceed with standard log.txt output */
        if (flagstockout == 1 || call_type) {

            fprintf(llogfp,"\n");

            for (sp=0; sp<bm->K_num_tot_sp; sp++) {
            	if(strlen(FunctGroupArray[sp].name) > 0){
            		if (FunctGroupArray[sp].isDetritus == TRUE
            		|| (FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))
            		){ /* Allow for DIN */

            			printBiomassValue(bm, call_type, llogfp, sp);
					}
            	}
            }

            /* Now print out DIN value */
            printBiomassValue(bm, call_type, llogfp, bm->K_num_tot_sp);

			if(!bm->flagannual_Mest){
				OutputMortPerPredEst(bm, llogfp);
			}
        }

        if (flagstockout)
            Check_Gape(bm,llogfp);

        if (!call_type) {
            for (sp=0; sp<bm->K_num_tot_sp; sp++) {
            	if(FunctGroupArray[sp].isVertebrate == TRUE){
					if ((bm->TofY == 0) && bm->flagday) {
						if ((recover_trigger * bm->totinitpop[sp]) < bm->totfishpop[sp])
							recover_help[sp][0] = 0;
						else {
							if (!recover_help[sp][0]) {
								recover_help[sp][0] = 1;
								recover_help[sp][1] = 1;
								recover_help_set[sp] = bm->dayt;
							}
						}
					}
				}
            }
        }
    }
    return;
}

/**************************************************************************//**
 *	Routines to output absolute and relative biomass files to text file
 *
 *****************************************************************************/

/**************************************************************************//**
 *	This writes out all the perfect knowledge overall biomass
 *	and indicator output
 *
 *****************************************************************************/
void Write_VirginBiom(MSEBoxModel *bm)
{

    if ( verbose )
        fprintf(stderr,"Writing relative biomass output (instead of puting it in a logfile)\n");

    /** Initialise files if necessary **/
    /* Overall file */
    if ( !bm->atEcologyModule->vbiomfp )
    	bm->atEcologyModule->vbiomfp = initVBiomFile(bm);

    /* Regional files */
    if ( bm->K_num_stocks_per_sp > 1) {
        if ( !bm->atEcologyModule->vbiomRfp )
        	bm->atEcologyModule->vbiomRfp = initVBiomFileReg(bm);
    }

    /* Spawning stock biomass for vertebrates */
    if ( !bm->atEcologyModule->SSBfp )
    	bm->atEcologyModule->SSBfp = initSSBFile(bm);

    /* Recruits for vertebrate stocks */
    if ( !bm->atEcologyModule->yoyfp )
    	bm->atEcologyModule->yoyfp = initYOYFile(bm);

    /** Write output **/
    /* Overall file */
    writeVBioms(bm->atEcologyModule->vbiomfp,bm);

    /* Regional files */
    if ( bm->K_num_stocks_per_sp > 1) {
        writeVBiomsReg(bm->atEcologyModule->vbiomRfp,bm);
    }

    /* Spawning stock biomass for vertebrates */
    writeSSB(bm->atEcologyModule->SSBfp,bm);

    /* Recruits for vertebrate stocks */
    writeYOY(bm->atEcologyModule->yoyfp,bm);


    return;
}

/**************************************************************************//**
 *	\brief Routines to initialise the v Biomass information file
 *
 *****************************************************************************/
FILE * initVBiomFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int sp;

    /** Create filename **/
    sprintf(fname,"%sBiomIndx.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initBiolVBiomFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

    /* Absolute values
     *  The +1 is for DIN
     */
    for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
			(FunctGroupArray[sp].isDetritus == TRUE ||
			(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
				fprintf(fid, " %s", FunctGroupArray[sp].groupCode);
		}
    }
    /* Relative values */
    for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
			(FunctGroupArray[sp].isDetritus == TRUE ||
			(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
   				fprintf(fid, " Rel%s", FunctGroupArray[sp].groupCode);
		}
	}


    /* Write ecological indicators */
    for (sp=0; sp<K_num_ecol_indx; sp++) {
        fprintf(fid," %s", bm->ecolindxNAME[sp]);
    }

    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *	\brief Routines to write data to the V Biomass information file
 *
 *****************************************************************************/
void writeVBioms(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0;

    if ( verbose > 1)
        fprintf(stderr,"Write total biomass information\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    //TODO: Fix - ugly but works
    /* Write absolute values
     * The +1 is for DIN
     * */
    for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
   		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
   				(FunctGroupArray[sp].isDetritus == TRUE ||
   				(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
   				fprintf(fid," %f", bm->totfishpop[sp] * bm->X_CN * mg_2_tonne);
        }
    }

    /* Write relative values */
    for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
   		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
			(FunctGroupArray[sp].isDetritus == TRUE ||
			(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
				if (!bm->totinitpop[sp]) {
					fprintf(fid," %f",  (FPTYPE)1.0);
				} else {
					fprintf(fid," %f", bm->totfishpop[sp] / bm->totinitpop[sp]);
				}
   		}
    }

    /* Write ecological indicators */
    for (sp=0; sp<K_num_ecol_indx; sp++) {
        fprintf(fid," %f", bm->ecolindx[sp]);
    }

    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the regional biomass file
 *
 *****************************************************************************/
FILE * initVBiomFileReg(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
   	int sp;

    /** Create filename **/
    sprintf(fname,"%sBiomReg.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initBiolVBiomFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Reg ");

    /* Absolute values
     *  The +1 is for DIN
     */
    for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
   		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
			(FunctGroupArray[sp].isDetritus == TRUE ||
			(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
   				fprintf(fid, " %s", FunctGroupArray[sp].groupCode);
        }
    }

    /* Relative values */
    for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
			(FunctGroupArray[sp].isDetritus == TRUE ||
			(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
				fprintf(fid, " Rel%s", FunctGroupArray[sp].groupCode);
        }
    }

    /* Write ecological indicators */
    for (sp=0; sp<K_num_ecol_indx; sp++) {
        fprintf(fid," %s", bm->ecolindxNAME[sp]);
    }

    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the regional biomass file
 *
 *****************************************************************************/
void writeVBiomsReg(FILE *fid, MSEBoxModel *bm)
{
	int sp = 0, nreg = 0;

    if ( verbose > 1)
        fprintf(stderr,"Write regional biomass information\n");

    for (nreg=0; nreg<bm->K_num_active_reg; nreg++) {

        /* Write time */
        fprintf(fid,"%e", bm->dayt);

        /* Write region */
        fprintf(fid," %d", nreg);

        /* Write absolute values
         * The +1 is for DIN
         */
        for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
       		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
			(FunctGroupArray[sp].isDetritus == TRUE ||
			(FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
				fprintf(fid," %f", bm->totfishpop[sp] * bm->reg_prop[sp][nreg] * bm->X_CN * mg_2_tonne);
            }
        }


        /* Write relative values */
        for (sp=0; sp<bm->K_num_tot_sp + 1; sp++) {
       		if(sp == bm->K_num_tot_sp || ((strlen(FunctGroupArray[sp].name) > 0) &&
       				(FunctGroupArray[sp].isDetritus == TRUE ||
			(	FunctGroupArray[sp].isDetritus == FALSE && (int)(FunctGroupArray[sp].speciesParams[flag_id]))))){
				if (!bm->totinitpop[sp] || !bm->initreg_prop[sp][nreg]) {
					fprintf(fid," %f",  (FPTYPE)1.0);
				} else {
					fprintf(fid," %f", bm->totfishpop[sp] * bm->reg_prop[sp][nreg] / (bm->totinitpop[sp] * bm->initreg_prop[sp][nreg]));
				}
       		}
        }

        /* Leave space to write ecological indicators */
        for (sp=0; sp<K_num_ecol_indx; sp++) {
            fprintf(fid," ");
        }

        fprintf(fid,"\n");
    }
    return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the recruits per year files
 *
 *****************************************************************************/
FILE * initYOYFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int sp, flag_sp, nstock, stock;

    /** Create filename **/
    sprintf(fname,"%sYOY.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initYOYFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Active group names */
    for (sp=0; sp<bm->K_num_tot_sp; sp++) {
    	if(FunctGroupArray[sp].isVertebrate == TRUE){
			flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
			if (flag_sp) {
				nstock = (int)(FunctGroupArray[sp].speciesParams[numstock_id]);
				for (stock=0; stock<nstock; stock++) {
					/* Write stock */
					fprintf(fid, " %s-%d", FunctGroupArray[sp].groupCode, stock);
				}
			}
    	}
    }
    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}
/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the recruits per year files
 *
 *****************************************************************************/
void writeYOY(FILE *fid, MSEBoxModel *bm)
{
	int sp = 0, flag_sp = 0, stock = 0, nstock = 0;

    if ( verbose > 1)
        fprintf(stderr,"Write YOY information\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    for (sp=0; sp<bm->K_num_tot_sp; sp++) {
        if(FunctGroupArray[sp].isVertebrate == TRUE){
        	flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        	if (flag_sp) {
        		nstock = (int)(FunctGroupArray[sp].speciesParams[numstock_id]);
        		for (stock=0; stock<nstock; stock++) {
        			/* Write YOY values */
        			fprintf(fid," %f", tot_yoy[sp][stock] * bm->X_CN * mg_2_tonne);
        		}
        	}
        }
    }
    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the spawning stock files
 *
 *****************************************************************************/
FILE * initSSBFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sSSB.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initSSBFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

    /* Active group names */
    for (sp=0; sp<bm->K_num_tot_sp; sp++) {
    	if(FunctGroupArray[sp].isVertebrate == TRUE){
    		flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
    		if (flag_sp) {
    			fprintf(fid, " %s", FunctGroupArray[sp].groupCode);
    		}
    	}
    }
    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the spawning stock files
 *
 *****************************************************************************/
void writeSSB(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, flag_sp = 0;

    if ( verbose > 1)
        fprintf(stderr,"Write YOY information\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    for (sp=0; sp<bm->K_num_tot_sp; sp++) {
    	if(FunctGroupArray[sp].isVertebrate == TRUE){
    		/* Write SSB values */
    		flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
    		if (flag_sp) {
    			fprintf(fid," %f", tot_SSB[sp] * bm->X_CN * mg_2_tonne);
    		}
    	}
    }
    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief This routine calls routines to output simple mortality arrays
 *
 *****************************************************************************/
void OutputMortEst(MSEBoxModel *bm, FILE *llogfp)
{

	/* Mortality estimates - simple overall estimates */
    if ( !bm->atEcologyModule->mortfp )
    	bm->atEcologyModule->mortfp = initMortEstFile(bm);

	writeMort(bm->atEcologyModule->mortfp, bm);
	return;

}
/**************************************************************************//**
 *
 *	\brief This routine calls routines to output mortality per predator arrays
 *
 *****************************************************************************/
void OutputMortPerPredEst(MSEBoxModel *bm, FILE *llogfp)
{
   /* Mortality estimates - per predator estimates */
    if ( !bm->atEcologyModule->mortppfp )
    	bm->atEcologyModule->mortppfp = initMortPerPredEstFile(bm);

	writeMortPerPred(bm->atEcologyModule->mortppfp, bm);

	return;

}
/**************************************************************************//**
 *
 *	\brief Routine to initialise the simple mortality files
 *
 *****************************************************************************/
FILE * initMortEstFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int totnum = bm->K_num_tot_sp;
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sMort.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initMortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Active group names for M and F */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s-M", FunctGroupArray[sp].groupCode);
        }
    }
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s-F", FunctGroupArray[sp].groupCode);
        }
    }
    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the simple gross mortality files
 *
 *****************************************************************************/
void writeMort(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, flag_sp = 0, update_date = 0;
    int totnum = bm->K_num_tot_sp;
	double catch_N = 0.0, start_N = 0.0, natDead_N = 0.0, mort_scale = 0.0,
		Fest = 0.0, Mest = 0.0;

    if ( verbose > 1)
        fprintf(stderr,"Write mortality estimates\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

	/* Write natural mortality values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
			update_date = (int)(FunctGroupArray[sp].speciesParams[calcupdate_date_id]);
			if((bm->dayt > 367.0) && (update_date > 182)){
				/* If restarted records within last 6 months use previous
				year's records as more complete */
				start_N = bm->calcNstart[sp][hist_id];
				natDead_N = bm->calcMnum[sp][hist_id];
				mort_scale = 1.0;
			} else {
				/* If restart records early each year then current records should be sufficent
				 Or if this is the first year then have no choice! */
				start_N = bm->calcNstart[sp][expect_id];
				natDead_N = bm->calcMnum[sp][expect_id];
				mort_scale = 365.0 / (365.0 - update_date);
			}

			Mest = mort_scale * (natDead_N / (start_N + small_num));
            fprintf(fid," %e", Mest);
        }
    }
	/* Write F values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
			update_date = (int)(FunctGroupArray[sp].speciesParams[calcupdate_date_id]);
			if((bm->dayt > 367.0) && (update_date > 182)){
				/* If restarted records within last 6 months use previous
				year's records as more complete */
				start_N = bm->calcNstart[sp][hist_id];
				catch_N = bm->calcFnum[sp][hist_id];
				mort_scale = 1.0;
			} else {
				/* If restart records early each year then current records should be sufficent
				 Or if this is the first year then have no choice! */
				start_N = bm->calcNstart[sp][expect_id];
				catch_N = bm->calcFnum[sp][expect_id];
				mort_scale = 365.0 / (365.0 - update_date);
			}

			Fest = mort_scale * (catch_N / (start_N + small_num));
            fprintf(fid," %e", Fest);
        }
    }
    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the mortality per predator files
 *
 *****************************************************************************/
FILE * initMortPerPredEstFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int totnum = bm->K_num_tot_sp;
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sMortPerPred.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initMortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Note rows are prey, columns are predators - all groups printed out as predator and prey for convenience (if not a consumer)\n");
	fprintf(fid,"Prey");
	fprintf(fid," startN");
	fprintf(fid," mL");
	fprintf(fid," mQ");
	fprintf(fid," implicitMortality");

    /* Active group names for M and F */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s", FunctGroupArray[sp].groupCode);
        }
    }
    fprintf(fid," TotalPredMort");
    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the mortality per predator files
 *
 *	The values written out should be a percentage of the groups biomass or total numbers.
 *
 *
 *****************************************************************************/
void writeMortPerPred(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, flag_sp = 0, update_date = 0, caseid = 0, pred = 0;
    int totnum = bm->K_num_tot_sp;
	double start_N = 0.0, natDead_N = 0.0, mort_scale = 0.0, Mest = 0.0,
		total = 0.0;
	double totalPredMort = 0;

    if ( verbose > 1)
        fprintf(stderr,"Write mortality estimates\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

	/* Write mortality per pred values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
            totalPredMort = 0.0;
            fprintf(fid, "%s", FunctGroupArray[sp].groupCode);
			update_date = (int)(FunctGroupArray[sp].speciesParams[calcupdate_date_id]);
			if(bm->flagannual_Mest || ((bm->dayt > 367.0) && (update_date > 182))){
				/* If restarted records within last 6 months use previous
				year's records as more complete */
				start_N = bm->calcNstart[sp][hist_id];
				caseid = hist_id;
				mort_scale = 1.0;
			} else {
				/* If restart records early each year then current records should be sufficent,
				   or if this is the first year then have no choice (!),
				   or this is actually coming out more frequently than annually (probably during model calibration)
				*/
				start_N = bm->calcNstart[sp][expect_id];
				caseid = expect_id;
				mort_scale = 365.0 / (365.0 - update_date);
			}
			fprintf(fid," %e", start_N);
			fprintf(fid," %e", mort_scale * bm->calcMLinearMort[sp][caseid] / (start_N + small_num));
			fprintf(fid," %e", mort_scale * bm->calcMQuadMort[sp][caseid] / (start_N + small_num));
			fprintf(fid," %e", mort_scale * bm->calcMPredMort[sp][caseid] / (start_N + small_num));

			for (pred=0; pred<totnum; pred++) {
		       flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
				if (flag_sp) {
					natDead_N = bm->calcMnumPerPred[sp][pred][caseid];
					total += natDead_N;
					Mest = mort_scale * (natDead_N / (start_N + small_num));
					fprintf(fid," %e", Mest);
					totalPredMort = totalPredMort + Mest;
				}
			}
			fprintf(fid," %e\n", totalPredMort);
		}
    }

    return;
}
/**************************************************************************//**
 *
 *	\brief This routine calls routines to output the diet check arrays.
 *	If the file has not yet been opened initDietCheckFile is called to
 *	initialise the output file. Then the writeDietCheck function is called to
 *	output the values stored in the DIET_check array.
 *
 *****************************************************************************/
void OutputDietCheck(MSEBoxModel *bm, FILE *llogfp)
{

	/* Mortality estimates - simple overall estimates */
    if ( !bm->atEcologyModule->dietCheckfp )
    	bm->atEcologyModule->dietCheckfp = initDietCheckFile(bm);

	writeDietCheck(bm->atEcologyModule->dietCheckfp, bm);
	return;

}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the diet check output file.
 *
 *****************************************************************************/
FILE * initDietCheckFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sDietCheck.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=fopen(fname,"w")) == NULL )
        quit("initDietCheckFile: Can't open %s\n",fname);

    /** Column definitions **/
   	fprintf(fid,"Time Predator Habitat");

    /* Active group names for M and F */
    for (sp=0; sp<bm->K_num_tot_sp; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s", FunctGroupArray[sp].groupCode);
        }
    }
    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the mortality per predator files
 *
 *****************************************************************************/
void writeDietCheck(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, flag_sp = 0, prey = 0, habitat;

    if ( verbose > 1)
        fprintf(stderr,"Write diet check output\n");

	/* Write natural mortality values */
    for (sp=0; sp<bm->K_num_tot_sp; sp++) {
        flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
        if (flag_sp) {
        	for(habitat = wc_id; habitat<=epi_id; habitat++){
        		fprintf(fid, "%e %s %s",  bm->dayt, FunctGroupArray[sp].groupCode, HABITAT_NAMES[habitat]);

        		for (prey=0; prey<bm->K_num_tot_sp; prey++) {
		       		flag_sp = (int)(FunctGroupArray[prey].speciesParams[flag_id]);
					if (flag_sp) {
							fprintf(fid," %d", bm->atEcologyModule->DIET_check[sp][prey][habitat]);
					}
				}
				fprintf(fid,"\n");
        	}

		}
    }
    fprintf(fid,"\n");

    return;
}
