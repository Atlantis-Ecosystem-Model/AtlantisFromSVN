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

			  02-02-2009 Beth Fulton
			    Changed the writeMortPerPred function to take the log file.

			  03-04-2009 Bec Gorton
			    Added a debug state check around the debugging code that prints out the BSSslope
			    values to the log file in TotalAbundance.

              17-09-2009 Bec Gorton
                Fixed a formatting issue in the mortality files. Got rid of the additional space before
                 the first functional group.

              24-11-2009 Bec Gorton
                Added code to print out the summation of the prey mortality to
                the mortality per pred output file.

              17-7-2010 Beth Fulton
                Put a check vs maxwcbotz in the totbiom calculations so that the benthos
                of oceanic only cells are not included in the total biomass estimates (as
                they are not dynamic)

              14-05-2012 Beth Fulton
				Added stuff for Savina seagrass model - including totagepop so can
				get age structured overall output



**************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"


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
    for (k=0; k<bm->K_num_vert_sp; k++) {
        starve_now = 0;
        for (ij=0; ij<bm->nbox; ij++) {
            if (starve_vert[k][ij])
                starve_now = 1;
        }
        if (starve_now) {
            fprintf(llogfp, "time: %e, species %s is starving in box", bm->dayt, bm->spNAME[k]);
            for (ij=0; ij<bm->nbox; ij++) {
                if (starve_vert[k][ij])
                    fprintf(llogfp," %d", ij);
                starve_vert[k][ij] = 0;
            }
            fprintf(llogfp,"\n");
        }
    }

    return;
}

/**************************************************************************//**
 *	Routine to determine current overall biomasses per group
 *
 *	Assumes that call_type of 0 wants info across the model domain, and
 *	a call_type of 1 is box specific
 *
 *	call_type
 *		-2 - Indicated that the model is coming to an end.
 *		-1 - The annual call.
 *		0 - Non-annual call
 *		1 - Box specific information.
 *
 *****************************************************************************/
void TotalAbundance(MSEBoxModel *bm, double dt, int call_type, FILE *llogfp) {

	int ij = 0, k = 0, n = 0, sp = 0, nid = 0, sn = 0, rn = 0, den = 0, pid = 0, nreg = 0,
		flag_sp = 0, spmigin = 0, sid = 0, flagstockout = 0;
	int ncells = bm->nbox;
	int ncohorts = bm->K_num_cohorts;
	int nvertsp = bm->K_num_vert_sp;
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
	double coverindx = 0, regtot = 0;
    int cohort, fgIndex;
    double biomass;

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

            for(n = 0; n < bm->K_num_cohorts; n++){
            	bm->totagepop[sp][n] = 0.0;

            }
        }

        /* Add in migrators if they exist */
        if (!call_type) {

        	/* Vertebrates */
            for (sp=0; sp<nvertsp; sp++) {
                spmigin = 0;
                if (bm->SP_prms[sp][num_migrate_id] > 0)
                    spmigin = 1;

                for (n=0; n<ncohorts; n++) {
                    for (ij=0; ij<3; ij++) {
                        if (spmigin) {
                            bm->totbiom[sp] += (Migration[sp][ij][n][SN_id] + Migration[sp][ij][n][RN_id]) * Migration[sp][ij][n][DEN_id];
                            bm->totagepop[sp][n] += (Migration[sp][ij][n][SN_id] + Migration[sp][ij][n][RN_id]) * Migration[sp][ij][n][DEN_id];

                            /* No regional contributions considered */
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
                            bm->totagepop[sp][n] += Migration[fgIndex][k][cohort][DEN_id];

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
            	for (k=0; k<bm->boxes[ij].nz; k++) {

                     for(sp = 0; sp < bm->K_num_tot_sp; sp++){

                         switch(FunctGroupArray[sp].groupType){
                                case AGE_STRUCTURED:
                                    for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
                                        sn = FunctGroupArray[sp].structNTracers[n];
                                        rn = FunctGroupArray[sp].resNTracers[n];
                                        den = FunctGroupArray[sp].NumsTracers[n];

                                        biomass = (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn])* bm->boxes[ij].tr[k][den] * FunctGroupArray[sp].habitatCoeffs[WC];

                                        bm->totbiom[sp] += biomass;
                                        bm->totagepop[sp][n] += biomass;

                                        tot_SSB[sp] += bm->scaled_FSPB[sp][n]*biomass;
                                        bm->reg_prop[sp][nreg] += biomass;

                                    }
                                    break;
                                case AGE_STRUCTURED_BIOMASS:
                                    for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
                                    	if(bm->SP_prms[FunctGroupArray[sp].ageGroupGuilds[n]][flag_id]){
											pid = FunctGroupArray[sp].totNTracers[n];
											biomass = bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];

											bm->totbiom[sp] += biomass;
											bm->totagepop[sp][n] += biomass;

											bm->reg_prop[sp][nreg] += biomass;
                                    	}
                                    }
                                    break;
                                 case BIOMASS:
                                    pid = FunctGroupArray[sp].totNTracers[0];
                                    if(sp != DRguild_id && sp != DLguild_id){
                                        biomass = bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[WC];

                                        bm->totbiom[sp] += biomass;
                                        bm->totagepop[sp][0] += biomass;

                                        bm->reg_prop[sp][nreg] += biomass;
                                    }
                                    break;
                         }
                     }

                    pid = NH3_i;			/* Water column DIN - use hardwired references as above and
										beyond dynamic numbers used for prey elsewhere in the code */
                    nid = bm->DIN_id;
                    bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                    bm->reg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

                    pid = NO3_i;
                    nid = bm->DIN_id;
                    bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
                    bm->reg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

                }

            	if(bm->boxes[ij].botz < bm->maxwcbotz){
            		/* Oceanic cell so no dynamic benthos so do nothing here */
            	} else {
                  	/* Only include benthos and epibenthics if not oceanic cell - oceanic cells should not be counted as their sediments are not dynamic */
          				for(k=0; k<bm->boxes[ij].sm.nz; k++){ // Loop through each sediment layer
          					for(sp = 0; sp < bm->K_num_tot_sp; sp++){
          						if(FunctGroupArray[sp].habitatCoeffs[SED] > 0){
          							switch(FunctGroupArray[sp].groupType){
										case AGE_STRUCTURED:
											/* Do nothing  - this is not yet supported.*/
										   break;
										case AGE_STRUCTURED_BIOMASS:
										   /* Do nothing  - this is not yet supported.*/
											break;
										case BIOMASS:
											if(sp != PLguild_id && sp != PSguild_id){
												pid = FunctGroupArray[sp].totNTracers[0];
												/* Calculate the biomass of this group in this cell */
												biomass =  bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

												bm->totbiom[sp] += biomass;
												bm->totagepop[sp][n] += biomass;
												bm->reg_prop[sp][nreg] += biomass;
											}
											break;
									 }
          						}
          					}
						}



          				/* The eipbenthic layer */
          				for(sp = 0; sp < bm->K_num_tot_sp; sp++){
          					if(FunctGroupArray[sp].habitat_type == EPIFAUNA){
          						switch(FunctGroupArray[sp].groupType){
									case AGE_STRUCTURED:
										/* Do nothing  - this is not yet supported.*/
									   break;
									case AGE_STRUCTURED_BIOMASS:
									   for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
											if(bm->SP_prms[FunctGroupArray[sp].ageGroupGuilds[n]][flag_id]){
												pid = FunctGroupArray[sp].totNTracers[n];
												biomass = bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
												bm->totbiom[sp] += biomass;
												bm->totagepop[sp][n] += biomass;
												bm->reg_prop[sp][nreg] += biomass;
											}
										}

										break;
									case BIOMASS:
										pid = FunctGroupArray[sp].totNTracers[0];
										 /* Calculate the biomass of this group in this cell */

										biomass =  bm->boxes[ij].epi[pid] * bm->boxes[ij].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
										bm->totbiom[sp] += biomass;
										bm->totagepop[sp][0] += biomass;
										bm->reg_prop[sp][nreg] += biomass;

										break;
								 }
							}
						}
            	}

                if (call_type) {
                    break;
                }

                /* Ecological indicators */
                bm->ecolindx[PDratio_id] += bm->diagnost[ij][PelDem_ratio_i] / (bm->nbox - bm->nboundary);
                bm->ecolindx[FPFVratio_id] += bm->diagnost[ij][PiscPlank_ratio_i] / (bm->nbox - bm->nboundary);
                bm->ecolindx[DivCount_id] += bm->diagnost[ij][DivCount_i] / (bm->nbox - bm->nboundary);
                bm->ecolindx[InfEpi_id] += bm->diagnost[ij][InfEpi_ratio_i] / (bm->nbox - bm->nboundary);
                for (k=0; k<MBcover_id+1; k++) {
                    sid = cover2guild[k];
                    if(bm->SP_prms[sid][flag_id]){
						pid = COVERid[k];
						coverindx += bm->boxes[ij].epi[pid];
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

            if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
            	fprintf(llogfp,"BSSslope: %e, fishpop[small-%s]: %e, fishpop[large-%s]: %e, log(smallsize): %e, smallsize: %e, log(largesize): %e, largesize: %e\n",
            			bm->ecolindx[BSSslope_id], bm->spNAME[bm->smallID], bm->totfishpop[bm->smallID], bm->spNAME[bm->largeID], bm->totfishpop[bm->largeID], log(bm->smallsize), bm->smallsize, log(bm->largesize), bm->largesize);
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

                if (bm->t >= bm->tsumoutnext && bm->t > 0 && bm->TofY != 0){
                	 /* Added for 2-03-2011 For Gary Griffith to enable advanced analysis */
					if (flagstockout != 2){
						Write_VirginBiom(bm);
					}
                }

                if (bm->t >= bm->tsumoutnext || bm->t > bm->tstop - 86400.0) {
                //if (bm->t > bm->tsumoutnext || bm->t > bm->tstop - 86400.0) {
                    /* Every tsumout days of the run give stock state summary */
                    flagstockout = 1;
                    bm->tsumoutnext = bm->t + bm->tsumout;

                }
            }
        }

        /* If annual call write to Biom.txt file */
        if (flagstockout == 2) {
        	fprintf(stderr, "flagstockout = 2, t = %e\n", bm->t);
            Write_VirginBiom(bm);
            return;
        }

        /* If non-annual call proceed with standard log.txt output */
        if (flagstockout == 1 || call_type) {
            fprintf(llogfp,"\n");

            for (sp=0; sp<totnum; sp++) {
                if (sp<DLguild_id)
                    flag_sp = (int)(bm->SP_prms[sp][flag_id]);
                else
                    flag_sp = 1;
                if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
                    if (!call_type) {
                        /* Final biomass results */
                        if (!bm->totinitpop[sp]) {
                            fprintf(llogfp,"Time: %e, species %s is at %f of virgin biomass (now %f t vs virgin %f t)\n",
                                    bm->dayt, bm->spNAME[sp], 1.0, bm->totfishpop[sp] * bm->X_CN * mg_2_tonne, bm->totinitpop[sp] * bm->X_CN * mg_2_tonne);
                        } else {
                            fprintf(llogfp,"Time: %e, species %s is at %f of virgin biomass (now %f t vs virgin %f t)\n",
                                    bm->dayt, bm->spNAME[sp], bm->totfishpop[sp] / bm->totinitpop[sp], bm->totfishpop[sp] * bm->X_CN * mg_2_tonne, bm->totinitpop[sp] * bm->X_CN * mg_2_tonne);
                        }
                    } else {
                        fprintf(llogfp,"Time: %e, box%d-%d, species %s is %f\n",
                                bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], bm->totbiom[sp] * bm->X_CN * mg_2_tonne);
                    }
                }
            }

			if((!bm->flagannual_Mest) && (call_type != 1)){
				OutputMortPerPredEst(bm, llogfp);
			}
        }

        if (flagstockout)
            Check_Gape(bm,llogfp);

        if (!call_type) {
            for (sp=0; sp<nvertsp; sp++) {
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

	if (bm->flag_macro_model){
		if(!bm->atEcologyModule->vbiomSfp)
			bm->atEcologyModule->vbiomSfp = Init_MacrophyteBiom_File(bm);
	}

	if (bm->flag_age_output){
		if(!bm->atEcologyModule->vbiomAgefp)
			bm->atEcologyModule->vbiomAgefp = Init_AgeBiom_File(bm);
	}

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

	/* Write age structured files */
	if(bm->flag_age_output){
		Write_AgeBiomass(bm->atEcologyModule->vbiomAgefp, bm);
	}

	/* Write macrophyte files */
	if(bm->flag_macro_model){
		Write_MacrophyteBiomass(bm->atEcologyModule->vbiomSfp, bm);
	}


    OutputMigrationData(bm, bm->logFile);
    OutputSizeData(bm);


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
    int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sBiomIndx.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initBiolVBiomFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

    /* Absolute values */
    for (sp=0; sp<totnum; sp++) {
        if (sp<DLguild_id)
            flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        else
            flag_sp = 1;
        if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
            fprintf(fid, " %s", bm->spNAME[sp]);
        }
    }

    /* Relative values */
    for (sp=0; sp<totnum; sp++) {
        if (sp<DLguild_id)
            flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        else
            flag_sp = 1;
        if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
            fprintf(fid, " Rel%s", bm->spNAME[sp]);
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

    int sp = 0, flag_sp = 0;
    int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN

    if ( verbose > 1)
        fprintf(stderr,"Write total biomass information\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    /* Write absolute values */
    for (sp=0; sp<totnum; sp++) {
        if (sp<DLguild_id)
            flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        else
            flag_sp = 1;

        if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
            fprintf(fid," %f", bm->totfishpop[sp] * bm->X_CN * mg_2_tonne);
        }
    }

    /* Write relative values */
    for (sp=0; sp<totnum; sp++) {
        if (sp<DLguild_id)
            flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        else
            flag_sp = 1;

        if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
            if (!bm->totinitpop[sp]) {
                fprintf(fid," %f",1.0);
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
    int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sBiomReg.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initBiolVBiomFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Reg ");

    /* Absolute values */
    for (sp=0; sp<totnum; sp++) {
        if (sp<DLguild_id)
            flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        else
            flag_sp = 1;
        if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
            fprintf(fid, " %s", bm->spNAME[sp]);
        }
    }

    /* Relative values */
    for (sp=0; sp<totnum; sp++) {
        if (sp<DLguild_id)
            flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        else
            flag_sp = 1;
        if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
            fprintf(fid, " Rel%s", bm->spNAME[sp]);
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
	int sp = 0, flag_sp = 0, nreg = 0;
    int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN

    if ( verbose > 1)
        fprintf(stderr,"Write regional biomass information\n");

    for (nreg=0; nreg<bm->K_num_active_reg; nreg++) {

        /* Write time */
        fprintf(fid,"%e", bm->dayt);

        /* Write region */
        fprintf(fid," %d", nreg);

        /* Write absolute values */
        for (sp=0; sp<totnum; sp++) {
            if (sp<DLguild_id)
                flag_sp = (int)(bm->SP_prms[sp][flag_id]);
            else
                flag_sp = 1;

            if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
                fprintf(fid," %f", bm->totfishpop[sp] * bm->reg_prop[sp][nreg] * bm->X_CN * mg_2_tonne);
            }
        }

        /* Write relative values */
        for (sp=0; sp<totnum; sp++) {
            if (sp<DLguild_id)
                flag_sp = (int)(bm->SP_prms[sp][flag_id]);
            else
                flag_sp = 1;

            if ((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp) {
                if (!bm->totinitpop[sp] || !bm->initreg_prop[sp][nreg]) {
                    fprintf(fid," %f", 1.0);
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
    int totnum = bm->K_num_vert_sp;
    int sp, flag_sp, nstock, stock;

    /** Create filename **/
    sprintf(fname,"%sYOY.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initYOYFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Active group names */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            nstock = (int)(bm->SP_prms[sp][numstock_id]);
            for (stock=0; stock<nstock; stock++) {
                /* Write stock */
                fprintf(fid, " %s-%d", bm->spNAME[sp], stock);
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
    int totnum = bm->K_num_vert_sp;

    if ( verbose > 1)
        fprintf(stderr,"Write YOY information\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            nstock = (int)(bm->SP_prms[sp][numstock_id]);
            for (stock=0; stock<nstock; stock++) {
                /* Write YOY values */
                fprintf(fid," %f", tot_yoy[sp][stock] * bm->X_CN * mg_2_tonne);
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
    int totnum = bm->K_num_vert_sp;
    int sp, flag_sp;

    /** Create filename **/
    sprintf(fname,"%sSSB.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initSSBFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

    /* Active group names */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s", bm->spNAME[sp]);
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
    int totnum = bm->K_num_vert_sp;

    if ( verbose > 1)
        fprintf(stderr,"Write YOY information\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    for (sp=0; sp<totnum; sp++) {
        /* Write SSB values */
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            fprintf(fid," %f", tot_SSB[sp] * bm->X_CN * mg_2_tonne);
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
    if ( !bm->atEcologyModule->specificmortfp )
    	bm->atEcologyModule->specificmortfp = initSpecificMortEstFile(bm);
    if ( !bm->atEcologyModule->specificpredmortfp )
    	bm->atEcologyModule->specificpredmortfp = initSpecificPredMortEstFile(bm);

	writeMort(bm->atEcologyModule->mortfp, bm);
	writeSpecificMort(bm->atEcologyModule->specificmortfp, bm);
	writeSpecificPredMort(bm->atEcologyModule->specificpredmortfp, bm);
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

	writeMortPerPred(bm->atEcologyModule->mortppfp, bm, llogfp);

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
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initMortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Active group names for M and F */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s-M", bm->spNAME[sp]);
        }
    }
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s-F", bm->spNAME[sp]);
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
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
			update_date = (int)(bm->SP_prms[sp][calcupdate_date_id]);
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
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
			update_date = (int)(bm->SP_prms[sp][calcupdate_date_id]);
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
 *	\brief Routine to initialise the specific mortality files
 *
 *****************************************************************************/
FILE * initSpecificMortEstFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int totnum = bm->K_num_tot_sp;
    int sp, flag_sp, cohort, maxstock, stock;

    /** Create filename **/
    sprintf(fname,"%sSpecificMort.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initMortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Active group names for M and F */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			fprintf(fid, " %s-%d-S%d-M1", bm->spNAME[sp], cohort, stock);
        		}
        	}
        }
    }
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			fprintf(fid, " %s-%d-S%d-M2", bm->spNAME[sp], cohort, stock);
        		}
        	}
        }
    }
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			fprintf(fid, " %s-%d-S%d-F", bm->spNAME[sp], cohort, stock);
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
 *	\brief Routine to write out the data to the simple gross mortality files
 *
 *****************************************************************************/
void writeSpecificMort(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, flag_sp = 0, maxstock = 0, stock = 0, cohort = 0;
    int totnum = bm->K_num_tot_sp;

    if ( verbose > 1)
        fprintf(stderr,"Write mortality estimates\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

	/* Write natural mortality values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			fprintf(fid," %e", bm->calcTrackedMort[sp][cohort][stock][finalM1_id]);
        		}
        	}
        }
    }
	/* Write natural mortality values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			fprintf(fid," %e", bm->calcTrackedMort[sp][cohort][stock][finalM2_id]);
        		}
        	}
        }
    }
	/* Write F values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			fprintf(fid," %e", bm->calcTrackedMort[sp][cohort][stock][finalF_id]);
        		}
        	}
        }
    }
    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the specific predation mortality files
 *
 *****************************************************************************/
FILE * initSpecificPredMortEstFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
    int totnum = bm->K_num_tot_sp;
    int sp, flag_sp, cohort, maxstock, stock, pred;

    /** Create filename **/
    sprintf(fname,"%sSpecificPredMort.txt",bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initMortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Active group names for age specific M */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			for (pred=0; pred<totnum; pred++) {
        				fprintf(fid, " %s-%d-S%d-%d-M2", bm->spNAME[sp], cohort, stock, pred);
        			}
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
 *	\brief Routine to write out the data to the ahe specific mortality per predator files
 *
 *****************************************************************************/
void writeSpecificPredMort(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, flag_sp = 0, maxstock = 0, stock = 0, cohort = 0, pred = 0;
    int totnum = bm->K_num_tot_sp;

    if ( verbose > 1)
        fprintf(stderr,"Write mortality estimates\n");

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

	/* Write natural mortality values */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
        	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
        	for(cohort=0; cohort<FunctGroupArray[sp].numCohorts; cohort++) {
        		for(stock=0; stock<maxstock; stock++){
        			for (pred=0; pred<totnum; pred++) {
        				fprintf(fid," %e", bm->calcTrackedPredMort[sp][cohort][stock][pred][final_id]);
        			}
        		}
        	}
        }
    }
    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the general mortality per predator files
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

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("initMortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Note rows are prey, columns are predators - all groups printed out as predator and prey for convenience (if not a consumer)\n");
	fprintf(fid,"Time ");
	fprintf(fid,"Prey");
	fprintf(fid," startN");
	fprintf(fid," mL");
	fprintf(fid," mQ");
	fprintf(fid," implicitMortality");

    /* Active group names for M and F */
    for (sp=0; sp<totnum; sp++) {
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
            fprintf(fid, " %s", bm->spNAME[sp]);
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
void writeMortPerPred(FILE *fid, MSEBoxModel *bm, FILE *llogfp)
{
    int sp = 0, flag_sp = 0, update_date = 0, caseid = 0, pred = 0;
    int totnum = bm->K_num_tot_sp;
	double start_N = 0.0, natDead_N = 0.0, mort_scale = 0.0,
	 Mest = 0.0, scale_denom = 0.0, total = 0.0;
	double totalPredMort = 0;

    if ( verbose > 1)
        fprintf(stderr,"Write mortality estimates\n");

	/* Write mortality per predetor values */
    for (sp=0; sp<totnum; sp++) {
		/* Write time */
        totalPredMort = 0.0;
        flag_sp = (int)(bm->SP_prms[sp][flag_id]);
        if (flag_sp) {
			fprintf(fid,"%e ", bm->dayt);
            fprintf(fid, "%s", bm->spNAME[sp]);
			update_date = (int)(bm->SP_prms[sp][calcupdate_date_id]);

			mort_scale = 1.0;
			if(bm->flagannual_Mest || ((bm->dayt > 367.0) && (update_date > 182))){
				/* If restarted records within last 6 months use previous
				year's records as more complete */
				start_N = bm->calcNstartPerPred[sp][hist_id];
				caseid = hist_id;
				mort_scale = 1.0;
			} else {
				/*
				   If restart records early each year then current records should be sufficient,
				   or if this is the first year then have no choice (!),
				   or this is actually coming out more frequently than annually (probably during model calibration)
				*/
				if(bm->dayt < 364.0){
					scale_denom = bm->dayt - update_date;
				} else {
					scale_denom = 365.0 - update_date;
				}

				if(scale_denom == 0)
					scale_denom = 1.0;

				start_N = bm->calcNstartPerPred[sp][expect_id];
				caseid = expect_id;
				mort_scale = 365.0 / scale_denom;
			}

			fprintf(fid," %e", start_N);
			fprintf(fid," %e", mort_scale * bm->calcMLinearMort[sp][caseid] / (start_N + small_num));
			fprintf(fid," %e", mort_scale * bm->calcMQuadMort[sp][caseid] / (start_N + small_num));
			fprintf(fid," %e", mort_scale * bm->calcMPredMort[sp][caseid] / (start_N + small_num));

//			fprintf(llogfp, "group: %s, start_N = %e, caseid = %d\n", bm->spNAME[sp], start_N, caseid);
//			fprintf(llogfp, "bm->calcMLinearMort[sp][caseid] = %e\n", bm->calcMLinearMort[sp][caseid]);
//			fprintf(llogfp, "bm->calcMQuadMort[sp][caseid] = %e\n",bm->calcMQuadMort[sp][caseid]);
//			fprintf(llogfp, "bm->calcMPredMort[sp][caseid] = %e\n", bm->calcMPredMort[sp][caseid]);

			for (pred=0; pred<totnum; pred++) {
		       flag_sp = (int)(bm->SP_prms[pred][flag_id]);

				if (flag_sp) {

					natDead_N = bm->calcMnumPerPred[sp][pred][caseid];

					total += natDead_N;
				
					Mest = mort_scale * (natDead_N / (start_N + small_num));
					fprintf(fid," %e", Mest);
					totalPredMort = totalPredMort + Mest;
				}
			}
			//fprintf(llogfp, "group: %s, totalDead = %e\n", bm->spNAME[sp], total);
			fprintf(fid," %e\n", totalPredMort);
		}
    }
    //fprintf(fid,"\n");

    return;
}


/**************************************************************************//**
 *	\brief Routines to initialise the v Biomass information file
 *
 *****************************************************************************/
FILE * Init_Migration_File(MSEBoxModel *bm)
{
    FILE *fid;
    int spmigrate, sp, i;
    char fname[BMSLEN];

    /** Create filename **/
    sprintf(fname,"%sMigration.txt",bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_Migration_File: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time");

    /* Absolute values */
    for (sp=0; sp<bm->K_num_tot_sp; sp++) {

        if ( (int)(bm->SP_prms[sp][flag_id])){
        	 spmigrate = (int)(bm->SP_prms[sp][num_migrate_id]);
        	 for(i = 0; i < spmigrate; i++){
				fprintf(fid, " %s_%d_Nums", bm->spNAME[sp], i);
				fprintf(fid, " %s_%d_SN", bm->spNAME[sp], i);
				fprintf(fid, " %s_%d_RN", bm->spNAME[sp], i);
				fprintf(fid, " %s_%d_Migrating_Biomass", bm->spNAME[sp], i);
				fprintf(fid, " %s_%d_non_migrating_biomass", bm->spNAME[sp], i);
        	 }
        }
    }
    fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *	\brief Routines to write data to the V Biomass information file
 *
 *****************************************************************************/
void Write_Migration_File(FILE *fid, MSEBoxModel *bm)
{
	double sum, dynsn, dynrn, numsSum, rnSum, snSum;
    int sp, n, i,  spmigrate, age_mat;

    /* Write time */
    fprintf(fid,"%e", bm->dayt);

    for (sp=0; sp<bm->K_num_tot_sp; sp++) {

           if ( (int)(bm->SP_prms[sp][flag_id])){
           	 spmigrate = (int)(bm->SP_prms[sp][num_migrate_id]);

           	 for(i = 0; i < spmigrate; i++){
           		sum = 0;
           		numsSum = 0;
           		rnSum = 0;
           		snSum = 0;
           		if(FunctGroupArray[sp].isVertebrate == TRUE){
           			age_mat = (int)(bm->SP_prms[sp][age_mat_id]);
					for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){

						dynsn = Migration[sp][i][n][SN_id];
						dynrn = Migration[sp][i][n][RN_id];

						sum += (Migration[sp][i][n][DEN_id] * (dynsn + dynrn));
						numsSum += Migration[sp][i][n][DEN_id];
						rnSum += (Migration[sp][i][n][DEN_id] * dynrn);
						snSum += (Migration[sp][i][n][DEN_id] * dynsn);

					}
					if(numsSum > 0){
						rnSum = rnSum / numsSum;
						snSum = snSum / numsSum;
					}else{
						rnSum = 0;
						snSum = 0;
					}


					fprintf(fid, " %e", numsSum);
					fprintf(fid, " %e", snSum);
					fprintf(fid, " %e", rnSum);
					fprintf(fid, " %e", sum * bm->X_CN * mg_2_tonne);
					fprintf(fid, " %e", bm->totfishpop[sp] * bm->X_CN * mg_2_tonne);
           		}else{
           			for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
           				//sum = sum + MigrateIO[sp][n][i][FSM_id] * Migration[sp][i][n][DEN_id];
           				sum = sum + Migration[sp][i][n][DEN_id];
           			}
           		}
           	 }

        }
    }
    fprintf(fid,"\n");

    return;
}

/**************************************************************************//**
 *
 *	\brief This routine calls routines to output mortality per predator arrays
 *
 *****************************************************************************/
void OutputMigrationData(MSEBoxModel *bm, FILE *llogfp)
{
   /* migration data */
    if ( !bm->atEcologyModule->migrationfp )
    	bm->atEcologyModule->migrationfp = Init_Migration_File(bm);

    Write_Migration_File(bm->atEcologyModule->migrationfp, bm);

	return;

}


FILE *Init_Size_Data_File(MSEBoxModel *bm){
	 FILE *fid;
	int sp;
	char fname[BMSLEN];

	/** Create filename **/
	sprintf(fname,"%sVertSize.txt",bm->startfname);

	/** Create file **/
	if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
		quit("Init_Size_Data_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid,"Time");


	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if ( (int)(bm->SP_prms[sp][flag_id])){
			if((int)(bm->SP_prms[sp][num_migrate_id])){
				if(FunctGroupArray[sp].groupType == AGE_STRUCTURED){
					fprintf(fid, " %s_DEN", FunctGroupArray[sp].groupCode);
					fprintf(fid, " %s_SN", FunctGroupArray[sp].groupCode);
					fprintf(fid, " %s_RN", FunctGroupArray[sp].groupCode);
					fprintf(fid, " %s_Biomass", FunctGroupArray[sp].groupCode);

				}
			}
		}
	}
	fprintf(fid,"\n");
	return fid;

}
void Write_Size_Data_File(FILE *fid, MSEBoxModel *bm){

	int b, k, sp, n;
	double DENsum, RNsum, SNsum, biomassSum;
	int den, sn, rn;

	/* Write time */
	fprintf(fid,"%e", bm->dayt);



	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if ( (int)(bm->SP_prms[sp][flag_id])){

			if((int)(bm->SP_prms[sp][num_migrate_id])){

				if(FunctGroupArray[sp].groupType == AGE_STRUCTURED){
					DENsum = 0;
					RNsum = 0;
					SNsum = 0;

					for(n = 0; n < FunctGroupArray[sp].numCohorts; n++){
						sn = FunctGroupArray[sp].structNTracers[n];
						rn = FunctGroupArray[sp].resNTracers[n];
						den = FunctGroupArray[sp].NumsTracers[n];
						biomassSum = 0;
						for (b=0; b<bm->nbox; b++) {
							if (bm->boxes[b].type != BOUNDARY) {
								for (k=0; k<bm->boxes[b].nz; k++) {

									DENsum += bm->boxes[b].tr[k][den];
									SNsum = SNsum + (bm->boxes[b].tr[k][sn] * bm->boxes[b].tr[k][den]);
									RNsum = RNsum + (bm->boxes[b].tr[k][rn] * bm->boxes[b].tr[k][den]);
								}
							}
						}
					}
					if(DENsum > 0){
						/* Normalise the Sn and Rn values*/
						SNsum = SNsum / DENsum;
						RNsum = RNsum / DENsum;
					}else{
						SNsum = 0;
						RNsum= 0;
					}

					biomassSum = DENsum * (SNsum + RNsum)* bm->X_CN * mg_2_tonne;
					fprintf(fid, " %e", DENsum);
					fprintf(fid, " %e", SNsum);
					fprintf(fid, " %e", RNsum);
					fprintf(fid, " %e", biomassSum);
				}
			}
		}
	}
	fprintf(fid,"\n");
}
void OutputSizeData(MSEBoxModel *bm)
{
	/* migration data */
	if ( !bm->atEcologyModule->sizeDataFP )
		bm->atEcologyModule->sizeDataFP = Init_Size_Data_File(bm);

	Write_Size_Data_File(bm->atEcologyModule->sizeDataFP, bm);

	return;
}

/****************************************************************************************************************
 *	\brief Routines to initialise the seagrass biomass information file - from Savina model
 */
FILE * Init_MacrophyteBiom_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int sp, cohort;

	/** Create filename **/
	sprintf(fname, "%sSeagrassBiomIndx.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_MacrophyteBiom_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time ");

	/* Absolute values */
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(sp == SGguild_id){
			for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
				fprintf(fid, " %s-%d", FunctGroupArray[sp].groupCode, cohort);
			}
		}
	}
	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}

/**
 *	\brief Routines to write data to the seagrass biomass information file
 *
 */
void Write_MacrophyteBiomass(FILE *fid, MSEBoxModel *bm) {
	int sp, cohort;

	if (verbose > 1)
		fprintf(stderr, "Write total age structured biomass information\n");

	/* Write time */
	fprintf(fid, "%e", bm->dayt);

	/* Write absolute values */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if(sp == SGguild_id){
			for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
				fprintf(fid, " %e", bm->totagepop[sp][cohort] * bm->X_CN * mg_2_tonne);
			}
		}
	}

	fprintf(fid, "\n");

	return;
}


/****************************************************************************************************************
 *	\brief Routines to initialise the age strctured biomass information file - from Savina model
 */
FILE * Init_AgeBiom_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int sp, cohort;

	/** Create filename **/
	sprintf(fname, "%sAgeBiomIndx.txt", bm->startfname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_AgeBiom_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time ");

	/* Absolute values */
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
			fprintf(fid, " %s-%d", FunctGroupArray[sp].groupCode, cohort);
		}
	}
	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}

/**
 *	\brief Routines to write data to the Age structrured Biomass information file
 *
 */
void Write_AgeBiomass(FILE *fid, MSEBoxModel *bm) {
	int sp, cohort;

	if (verbose > 1)
		fprintf(stderr, "Write total age structured biomass information\n");

	/* Write time */
	fprintf(fid, "%e", bm->dayt);

	/* Write absolute values */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
			fprintf(fid, " %e", bm->totagepop[sp][cohort]);
		}
	}

	fprintf(fid, "\n");

	return;
}

/****************************************************************************************************************
 *	\brief Routines to initialise the avgTcorf information file
 */
FILE * Init_AvgTcorr_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int sp;
	//int cohort;

	/** Create filename **/
	sprintf(fname, "%sAvgTcorr.txt", bm->startfname);
    printf("Creating %s\n",fname);

    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_AvgTcorr_File: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(fid, "Time ");

	/* Absolute values */
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		fprintf(fid, " %sTcorr", FunctGroupArray[sp].groupCode);
	}
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		fprintf(fid, " %sTemp", FunctGroupArray[sp].groupCode);
	}	
	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}

/**
 *	\brief Routines to write data to the AvgTcorr information file
 *
 */
void Write_AvgTcorr(FILE *fid, MSEBoxModel *bm) {
	int sp;
	//int cohort;

	if (verbose > 1)
		fprintf(stderr, "Write total avg Tcorr information\n");

	/* Write time */
	fprintf(fid, "%e", bm->dayt);

	/* Write absolute values */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		fprintf(fid, " %e", bm->SP_prms[sp][avgTcorr_id] / (bm->SP_prms[sp][num_dyn_cells_id] + small_num));
	}
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		fprintf(fid, " %e", bm->SP_prms[sp][avgTemp_id] / (bm->SP_prms[sp][num_dyn_cells_id] + small_num));
	}

	fprintf(fid, "\n");

	return;
}
