/****************************************************************************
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
Starvation Notice - when vertebrate getting insufficient food to cover maintence costs
*/
void  Starve_Notice(MSEBoxModel *bm, FILE *llogfp){
/*  This routine totals up the numbers in each cohort for each vertebrate group. 
 *
 *  Inputs:
 *   MSEBoxModel:	MSEBoxModel data structure
 *   FILE:      log file
 *
 */
	int ij, k, starve_now;

	if(!bm->flagstarve)
		return;

	/* Identify any starving vertebrate group */
	for(k=0; k<bm->K_num_vert_sp; k++){
		starve_now = 0;
		for(ij=0; ij<bm->nbox; ij++){
			if(starve_vert[k][ij])
				starve_now = 1;
		}
		if(starve_now){
			fprintf(llogfp, "time: %e, species %s is starving in box", bm->dayt, bm->spNAME[k]);
			for(ij=0; ij<bm->nbox; ij++){
				if(starve_vert[k][ij])
					fprintf(llogfp," %d", ij);
				starve_vert[k][ij] = 0;
			}
			fprintf(llogfp,"\n");
		}
	}

	return;
}

/************************************************************************************************
Routine to determine current overall biomasses per group

  Assumes that call_type of 0 wants info across the model domain, and
  a call_type of 1 is box specific

*/
void TotalAbundance(MSEBoxModel *bm, double dt, int call_type, FILE *llogfp)
{
	int ij, k, n, sp, nid, sn, rn, den, pid, 
		spmig, flag_sp, spmigin, sid, flagstockout;
	int ncells = bm->nbox;
	int ncohorts = bm->K_num_cohorts;
	int nvertsp = bm->K_num_vert_sp;
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
	double coverindx;

	flagstockout = 0;

	if(call_type < -1)
		bm->coming_to_end = 1;
	else
		bm->coming_to_end = 0;

	/* Identify annual call and reset to global so correct calculations done,
	also set flagstockout to indicate need to write out Virgin Biomass file */
	if(call_type < 0){
		 call_type = 0;
		 flagstockout = 2;
	}

	/* Biomass info needed for effort management */
	if(bm->need_pops){
		for(sp=0; sp<totnum; sp++){
			bm->totbiom[sp] = 0.0;
			bm->totfishpop[sp] = 0.0;
		}

		/* Add in migrators if they exist */
		if(!call_type){
			for(sp=0; sp<nvertsp; sp++){
				spmigin = 0;
				if(bm->SP_prms[sp][num_migrate_id] > 0)
					spmigin = 1;
				for(n=0; n<ncohorts; n++){ 
					for(ij=0; ij<3; ij++){
						if(spmigin){
							bm->totbiom[sp] += (Migration[sp][ij][n][SN_id] + Migration[sp][ij][n][RN_id]) * Migration[sp][ij][n][DEN_id];
						}
					}
				}		
			}

			for(ij=0; ij<bm->K_num_invmig; ij++){
			/* Include any invertebrate migration into the model after the model starts */
				n = 0;
				sp = bm->SPmove2guild[ij];
				switch(ij){
				case ZGmove_id: /* Getlatinous zooplankton */
				case ZMmove_id: /* Mesozooplankton */
				case ZSmove_id: /* Microzooplankton */
					continue;
					break;
				case ZLmove_id: /* Large zooplankton (e.g. krill) */
					spmig = ZLmigrate_id;
					break;
				case jCEPmove_id: /* Cephalopods (e.g. squid) */
					spmig = CEPmigrate_id;
					break;
				case aCEPmove_id:
					spmig = CEPmigrate_id;
					n = 1;
					break; 
				case jPWNmove_id: /* Prawns */
					spmig = PWNmigrate_id;
					break;
				case aPWNmove_id:
					spmig = PWNmigrate_id;
					n = 1;
					break;
				case BMLmove_id: /* Megazoobenthos */
					spmig = BMLmigrate_id;
					break;
				default:
					quit("No such migratory invertebrate species defined - how did it get here in the invertebrate movement routine?\n");
					break;
				}

				for(k=0; k<3; k++){
					bm->totbiom[sp] += Migration[spmig][k][n][DEN_id];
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
		bm->ecolindx[BSSslope_id] = 0;
		bm->ecolindx[coverindx_id] = 0;
		coverindx = 0;
		
		for(ij=0; ij<ncells; ij++){
			if((!call_type && bm->boxes[ij].type != BOUNDARY) || (call_type && ij == bm->current_box)){
				for(k=0; k<bm->boxes[ij].nz; k++){
					for(n=0; n<ncohorts; n++){  
						for(sp=0; sp<nvertsp; sp++){  /* Vertebrates */
							sn = VERTind[sp][n][SN_id];
							rn = VERTind[sp][n][RN_id];
							den = VERTind[sp][n][DEN_id];

							bm->totbiom[sp] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn])* bm->boxes[ij].tr[k][den];
						}
					}
					for(n=0; n<aCEP_id; n++){	   /* Pelagic Invertebrates */
						pid = PREYid[n];
						sid = 2*nvertsp + n;
						nid = bm->SPnid2guild[sid];
						bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					}
					pid = PREYid[PS_id];
					bm->totbiom[PSguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					
					pid = PREYid[DF_id];
					bm->totbiom[DFguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

					pid = PREYid[PB_id];
					bm->totbiom[PBguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

					flag_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
					if(flag_sp){
						pid = PREYid[jCEP_id];
						bm->totbiom[CEPguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					}

					flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
					if(flag_sp){
						pid = PREYid[aCEP_id];
						bm->totbiom[CEPguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					}

					flag_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
					if(flag_sp){
						pid = PREYid[jPWN_id];
						bm->totbiom[PWNguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					}

					flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
					if(flag_sp){
						pid = PREYid[aPWN_id];
						bm->totbiom[PWNguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					}

					pid = PREYid[DC_id];			/* Discards from fisheries */	
					bm->totbiom[DCguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
			
					pid = NH3_i;			/* Water column DIN - use hardwired references as above and
										beyond dynamic numbers used for prey elsewhere in the code */
					nid = bm->DIN_id;
					bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

					pid = NO3_i;
					nid = bm->DIN_id;
					bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				}
				for(k=0; k<bm->boxes[ij].sm.nz; k++){
					for(n=BO_id; n<BG_id; n++){			/* Benthic Invertebrates */
						pid = PREYid[n];
						sid = 2*nvertsp + n;
						nid = bm->SPnid2guild[sid];
						bm->totbiom[nid] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
					}
					pid = PREYid[BB_id];
					bm->totbiom[BBguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;			
					
					pid = PREYid[DL_id];			/* Sediment labile detritus */
					bm->totbiom[DLguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

					pid = PREYid[DR_id];			/* Sediment refractory detritus */
					bm->totbiom[DRguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

					pid = PREYid[DC_id];			/* Discards from fisheries */	
					bm->totbiom[DCguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				}
				for(n=BG_id; n<DL_id; n++){			/* Epibenthos */
					pid = PREYid[n];				
					sid = 2*nvertsp + n;
					nid = bm->SPnid2guild[sid];
					bm->totbiom[nid] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
				}
			
				if(call_type){
					break;
				}

				/* Ecological indicators */
				bm->ecolindx[PDratio_id] += bm->diagnost[ij][PelDem_ratio_i] / (bm->nbox - bm->nboundary);
				bm->ecolindx[FPFVratio_id] += bm->diagnost[ij][PiscPlank_ratio_i] / (bm->nbox - bm->nboundary);
				bm->ecolindx[DivCount_id] += bm->diagnost[ij][DivCount_i] / (bm->nbox - bm->nboundary);
				bm->ecolindx[InfEpi_id] += bm->diagnost[ij][InfEpi_ratio_i] / (bm->nbox - bm->nboundary);
				for(k=0; k<MBcover_id+1; k++){
					pid = COVERid[k];
					coverindx += bm->boxes[ij].epi[pid];
				}
				bm->ecolindx[coverindx_id] += coverindx / (bm->nbox - bm->nboundary);
			}
		}
		bm->ecolindx[BSSslope_id] = (bm->totfishpop[bm->smallID] - bm->totfishpop[bm->largeID]) / (log(bm->smallsize) - log(bm->largesize) + small);

		/* Only update the other arrays if a global call not a local debugging call */
		if(!call_type){
			/* Current total population size */
			for(sp=0; sp<totnum; sp++){
				bm->totfishpop[sp] = bm->totbiom[sp];
			}

			/* If not an annual call then do all other necessary checks */
			if(!flagstockout){
				/* If need to reinitialise populations do so now */
				if(bm->flagreinitpop && bm->dayt == bm->reinit_pop_day){
					for(sp=0; sp<totnum; sp++)
						bm->totinitpop[sp] = bm->totfishpop[sp];
				}

				/* Determine whether stock so depressed would trigger "recovery pulse" in stock
				recruitment model 7 - Beverton Holt with "encouraged recovery" */
				if((bm->TofY == 0) && bm->flagday){
					fprintf(llogfp,"\n");
				}

				if(bm->t > bm->tsumoutnext || bm->t > bm->tstop - 86400){
					/* Every tsumout days of the run give stock state summary */
					flagstockout = 1;
					bm->tsumoutnext = bm->t + bm->tsumout;
				}
			}
		}

		/* If annual call write to Biom.txt file */
		if(flagstockout == 2){
			Write_VirginBiom(bm);
			return;
		}
	
		/* If non-annual call proceed with standard log.txt output */
		if(flagstockout == 1 || call_type){
			fprintf(llogfp,"\n");

			for(sp=0; sp<totnum; sp++){
				if(sp<DLguild_id)
					flag_sp = (int)(bm->SP_prms[sp][flag_id]);
				else
					flag_sp = 1;
				if((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp){
					if(!call_type){
						/* Final biomass results */
						if(!bm->totinitpop[sp]){
							fprintf(llogfp,"Time: %e, species %s is at %f of virgin biomass (now %f t vs virgin %f t)\n",
								bm->dayt, bm->spNAME[sp], 1.0, bm->totfishpop[sp] * 5.7 * 20 / 1000000000, bm->totinitpop[sp] * 5.7 * 20 / 1000000000);
						} else {
							fprintf(llogfp,"Time: %e, species %s is at %f of virgin biomass (now %f t vs virgin %f t)\n",
								bm->dayt, bm->spNAME[sp], bm->totfishpop[sp] / bm->totinitpop[sp], bm->totfishpop[sp] * 5.7 * 20 / 1000000000, bm->totinitpop[sp] * 5.7 * 20 / 1000000000);
						}
					} else {
						fprintf(llogfp,"Time: %e, box%d-%d, species %s is %f\n",
							bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], bm->totbiom[sp] * 5.7 * 20 / 1000000000);
					}
				}
			}		
		}

		if(flagstockout)
			Check_Gape(bm,llogfp);

		if(!call_type){
			for(sp=0; sp<nvertsp; sp++){
				if((bm->TofY == 0) && bm->flagday){
					if(recover_trigger * bm->totinitpop[sp] < bm->totfishpop[sp])
						recover_help[sp][0] = 0;
					else{
						if(!recover_help[sp][0]){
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

/*****************************************************************************************
Routines to output absolute and relative biomass files to text file
*/

void Write_VirginBiom(MSEBoxModel *bm)
/* This writes out all the perfect knowledge overall biomass and indicator output 
*/
{
    static FILE *vbiomfp = NULL;
	
	if( verbose )
		fprintf(stderr,"Writing relative biomass output (instead of puting it in a logfile)\n");    
	
	/* Initialise file if necessary */
	if( !vbiomfp )
		vbiomfp = initVBiomFile(bm);

	/* Write output */
	writeVBioms(vbiomfp,bm);	
	return;
}

FILE * initVBiomFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
	int sp, flag_sp;
	
	/** Create filename **/
	sprintf(fname,"%sBiom.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initBiolVBiomFile: Can't open %s\n",fname);
    
    /** Column definitions **/
    fprintf(fid,"Time ");
	
	/* Absolute values */
	for(sp=0; sp<totnum; sp++){
		if(sp<DLguild_id)
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		else
			flag_sp = 1;
		if((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp){
			fprintf(fid, " %s", bm->spNAME[sp]);
		}
	}

	/* Relative values */
	for(sp=0; sp<totnum; sp++){
		if(sp<DLguild_id)
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		else
			flag_sp = 1;
		if((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp){
			fprintf(fid, " Rel%s", bm->spNAME[sp]);
		}
	}

	/* Write ecological indicators */
	for(sp=0; sp<K_num_ecol_indx; sp++){
		fprintf(fid," %s", bm->ecolindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writeVBioms(FILE *fid, MSEBoxModel *bm)
{
    int sp, flag_sp;
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN

	if( verbose > 1)
		fprintf(stderr,"Write total biomass information\n");    

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write absolute values */
	for(sp=0; sp<totnum; sp++){
		if(sp<DLguild_id)
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		else
			flag_sp = 1;

		if((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp){
			fprintf(fid," %f", bm->totfishpop[sp] * 5.7 * 20 / 1000000000);
		}
	}

	/* Write relative values */
	for(sp=0; sp<totnum; sp++){
		if(sp<DLguild_id)
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		else
			flag_sp = 1;

		if((sp < DLsedguild_id || sp > jPWNguild_id) && flag_sp){
			if(!bm->totinitpop[sp]){
				fprintf(fid," %f", 1.0);
			} else {
				fprintf(fid," %f", bm->totfishpop[sp] / bm->totinitpop[sp]);
			}
		}
	}

	/* Write ecological indicators */
	for(sp=0; sp<K_num_ecol_indx; sp++){
		fprintf(fid," %f", bm->ecolindx[sp]);
	}

	fprintf(fid,"\n");

	return;
}
