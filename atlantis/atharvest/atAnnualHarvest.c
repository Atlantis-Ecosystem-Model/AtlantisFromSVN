/**********************************************************************************//**
\file Harvest functions that are performed annually.
\ingroup atmanage

   File:	atannualmanage.c
   Author:	Beth Fulton
   Created:	5/10/2005
   Purpose:	C file for harvest models for south east
   Revisions: 5/10/2005 Created from the atannualmanage.c file

	25-06-2009 Bec Gorton
	Split the management module into management, harvest and management implementation.

	28-10-2009 Bec Gorton
	Removed references to the K_num_fished_sp and K_num_impacted_sp. Arrays that were this
	size have been resized to K_num_tot_sp.
	Also changed references to the arrays that have been moved into one of the modules.

******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atHarvest.h"

void Report_Annual_Harvest(MSEBoxModel *bm, FILE *llogfp);


void Annual_Harvest(MSEBoxModel *bm, FILE *llogfp){

	int nf;

	Report_Annual_Harvest(bm, llogfp);

	/* See if management active */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->FISHERYprms[nf][manage_on_id] = 0;
		if((bm->dayt >= bm->FISHERYprms[nf][start_manage_id]) && (bm->dayt < bm->FISHERYprms[nf][end_manage_id])){
			bm->FISHERYprms[nf][manage_on_id] = 1;
		}
	}

	/* Update fisheries performance measures */
	Update_Harvest_Indx(bm, llogfp);

	/* Apply management decisions */
	//Apply_Annual_Fisheries_Mgmt(bm, llogfp);

	/* Update and output management peformance measures */
	//Update_Management_Indx(bm, llogfp);
	//Output_Indices(bm);

	return;
}
/**
 *
 *
 *
 */
void Report_Annual_Harvest(MSEBoxModel *bm, FILE *llogfp){
	int b = 0, sp = 0, did_printout = 0;

	if(verbose > 0)
		printf("Annual fisheries management\n");

	/* Update year of run */
	bm->thisyear++;

	/* Report catches in log file */
	Report_Fisheries_Stats(bm, llogfp);

	/* Report on extra catch and discards and reset for the new year */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isImpacted == TRUE){
			for(b=0; b<bm->nbox; b++){
				did_printout = 0;
				if(bm->FCtsCarryOver[b][tscocatch_id][sp] > 0){
					did_printout = 1;
					fprintf(llogfp,"Time: %e, box %d %s had %e t undercatch",
						bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscocatch_id][sp] * bm->cell_vol * bm->X_CN * mg_2_tonne);
				}
				if(bm->FCtsCarryOver[b][tscodiscard_id][sp] > 0){
					if(did_printout)
						fprintf(llogfp," and %e t underdiscard", bm->FCtsCarryOver[b][tscodiscard_id][sp] * bm->cell_vol *  bm->X_CN * mg_2_tonne);
					else
						fprintf(llogfp,"Time: %e, box %d %s had %e t underdiscard", bm->dayt, b, bm->spNAME[sp], bm->FCtsCarryOver[b][tscodiscard_id][sp] * bm->cell_vol * bm->dt * bm->X_CN * mg_2_tonne);
					did_printout = 1;
				}
				if(did_printout){
					fprintf(llogfp,"\n");
				}
				bm->FCtsCarryOver[b][tscocatch_id][sp] = 0;
				bm->FCtsCarryOver[b][tscodiscard_id][sp] = 0;
			}
			/* Report and reset global totals */
			if((bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] > 0) || (bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] > 0)){
				fprintf(llogfp,"Time: %e, %s had %e t undercatch and %e t underdiscard\n",
					bm->dayt, bm->spNAME[sp], bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] * bm->X_CN * mg_2_tonne, bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] * bm->dt * bm->X_CN * mg_2_tonne);
			}
			bm->FCtsCarryOver[bm->nbox][tscocatch_id][sp] = 0;
			bm->FCtsCarryOver[bm->nbox][tscodiscard_id][sp] = 0;
		}
	}

	/* Report annual catch statistics */
	Report_Annual_Fisheries_Stats(bm,llogfp);

	/* Reset annual catch statistics */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isImpacted == TRUE){
			bm->atHarvestModule->CatchSum[sp][tscocatch_id] = 0;
			bm->atHarvestModule->CatchSum[sp][tscodiscard_id] = 0;
			bm->atHarvestModule->CatchSum[sp][tsactcatch_id] = 0;
		}
	}
}

/**
  *	A routine to report the aggregate fisheries statistics to date - called from
  *	Check_Gape() in atecology.lib
  */
void Report_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp)
{
	int sp = 0;

	/* Report catch statistics for current year to date */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isImpacted == TRUE){
			fprintf(llogfp,"Time: %e, %s catch %e t discards %e t\n",
					bm->dayt, bm->spNAME[sp], bm->atHarvestModule->CatchSum[sp][tscocatch_id] * bm->X_CN * mg_2_tonne, bm->atHarvestModule->CatchSum[sp][tscodiscard_id] * bm->X_CN * mg_2_tonne);
		}
	}
}

/**************************************************************************//**
 *	Annual fisheries reset
 *****************************************************************************/
void Annual_Fisheries_Reset(MSEBoxModel *bm, FILE *llogfp)
{
	int k = 0, n = 0, b = 0, nf = 0, flagspeffortmodel = 0, sp = 0, ij = 0;
	FPTYPE effort_scale = 0, toteffort = 0, totcatch = 0, ann_CPUE = 0, newtoteffort = 0, reset_yrs = 0, lastEffort = 0;

	/* If aqppropriate rescale effort based on past years CPUE */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		flagspeffortmodel = (int)(bm->FISHERYprms[nf][flageffortmodel_id]);
		effort_scale = bm->FISHERYprms[nf][CPUE_effort_scale_id];

		if((flagspeffortmodel == alt_cpue_effort) || (flagspeffortmodel == alt_cpue_scale_effort)){
			/* Get annual CPUE */
			totcatch = 0;
			for(sp=0; sp<bm->K_num_tot_sp; sp++){
				if(FunctGroupArray[sp].isFished == TRUE){
					if(bm->FISHERYtarget[nf][sp]){
						totcatch +=	bm->TotCumCatch[sp][nf];
					}
				}
			}

			toteffort = 0;
			for(b=0; b<bm->nbox; b++){
				toteffort += bm->CumEffort[nf][b];
			}
			bm->TotOldCumEffort[nf] = toteffort;

			/* Convert catch to tonnes (effort already in days) */
			totcatch *= (bm->X_CN * mg_2_tonne);
			ann_CPUE = totcatch / (toteffort + small_num);

			/* Adjust effort based on CPUE - scale up or down and then dependence on
			   totOldEffort will see it filter through the fishery
			*/
			if(ann_CPUE > bm->FISHERYprms[nf][CPUE_effort_thresh_id]){
				bm->totOldEffort[nf] *= (1.0 + effort_scale);
				for(b=0; b<bm->nbox; b++){
					bm->Effort[b][nf] *= (1.0 + effort_scale);
				}
				if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
					fprintf(llogfp,"Time: %e, %s totOldEffort scaled by %e (effort_scale = %e)\n",
						bm->dayt, bm->fisheryNAME[nf], (1.0 + effort_scale), effort_scale);
				}

			}
			else {
				bm->totOldEffort[nf] *= (1.0 - effort_scale / 2.0);
				for(b=0; b<bm->nbox; b++){
					bm->Effort[b][nf] *= (1.0 - effort_scale / 2.0);
				}
				if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
					fprintf(llogfp,"Time: %e, %s totOldEffort scaled down by %e (effort_scale / 2 = %e)\n",
						bm->dayt, bm->fisheryNAME[nf], (1.0 - effort_scale / 2.0), effort_scale / 2.0);
				}

			}

			/* Check effort change isn't too radical - espeically for use with pseudo assessment code */
			newtoteffort = 0;
			for(b=0; b<bm->nbox; b++){
				newtoteffort += bm->Effort[b][nf] * 365.0 * (86400.0 / bm->dt);
				/* Need to multiply by 365 to get daily rate to approximate annual rate */
			}

			if(fabs(1 - (newtoteffort / ((1.0 - effort_scale) * toteffort))) > buffer_rounding){
				for(b=0; b<bm->nbox; b++){
					lastEffort = bm->Effort[b][nf];
					bm->Effort[b][nf] *= (((1.0 - effort_scale) * toteffort) / (newtoteffort + small_num));

					if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
						fprintf(llogfp, "Time: %e  %s in %d newEffort = %e (effort_scale: %e, toteffort: %e, newtoteffort: %e, lastEffort: %e)\n",
							bm->dayt, bm->fisheryNAME[nf], b, bm->Effort[b][nf], effort_scale, toteffort, newtoteffort, lastEffort);
					}

				}
			}

			/* Double check result of rescaling */
			newtoteffort = 0;
			for(b=0; b<bm->nbox; b++){
				newtoteffort += bm->Effort[b][nf] * 365.0 * (86400.0 / bm->dt);
			}
			if(fabs(1 - (newtoteffort / ((1.0 - effort_scale) * toteffort))) > buffer_rounding){
				fprintf(llogfp,"Time: %e - Something is wrong in annual effort adjustment for %s as oldeffort: %e, neweffort: %e but expecting %e so resetting\n",
					bm->dayt, bm->fisheryNAME[nf], toteffort, newtoteffort, ((1.0 - effort_scale) * toteffort));
				reset_yrs = bm->FISHERYprms[nf][reset_id];
				for(b=0; b<bm->nbox; b++){
					/* Need to use power representation of multiplicative decreases as if just multply decrease by reset_yrs end up with an increase */
					bm->Effort[b][nf] = bm->Effort_hdistrib[b][nf][bm->QofY] * bm->FISHERYprms[nf][EffortLevel_id] * pow((1.0 - effort_scale),reset_yrs);

					if((bm->debug == debug_effort) && (bm->which_fleet == nf)){
						fprintf(llogfp, "Time: %e  %s in %d newEffort = %e (hdistrib: %e, EffortLevel: %e, effort_scale: %e, reset_yrs: %e)\n",
							bm->dayt, bm->fisheryNAME[nf], b, bm->Effort[b][nf], bm->Effort_hdistrib[b][nf][bm->QofY], bm->FISHERYprms[nf][EffortLevel_id], effort_scale, reset_yrs);
					}

				}
				bm->FISHERYprms[nf][reset_id]++;
			}

			if(bm->totOldEffort[nf] < 0)
				bm->totOldEffort[nf] = 0;
		}
	}

	/* Reset catch and cumulative statistics for the year */
	for(k=0; k<bm->K_num_tot_sp; k++){
		if(FunctGroupArray[k].isImpacted == TRUE){
			for(n=0; n<bm->K_num_fisheries; n++){
				for(b=0; b<bm->nbox; b++){
					for(ij=0; ij<bm->wcnz; ij++){
						bm->Catch[b][k][n][ij] = 0.0;
						bm->CumCatch[k][n][b][ij] = 0.0;
					}
				}
			}
		}
	}

	for(k=0; k<bm->K_num_tot_sp; k++){
		if(FunctGroupArray[k].isTAC == TRUE){
			for(n=0; n<bm->K_num_fisheries; n++){
				bm->TotCumCatch[k][n] = 0.0;
				bm->TripCatch[k][n] = 0.0;			// Reset here incase economic module not on, but still want the behaviour
			}
			bm->TotCumRecCatch[k] = 0.0;
		}
	}

	for(k=0; k<bm->K_num_fisheries; k++){
		for(b=0; b<bm->nbox; b++){
			bm->OldCumEffort[k][b] = bm->CumEffort[k][b];
			bm->CumEffort[k][b] = 0;
			bm->GhostEffort[b][k] = 0;
		}
		for(b=0; b<K_num_harvest_indx; b++){
			bm->harvestindx[k][b] = 0;
		}
	}

	for(k=0; k<bm->K_num_tot_sp; k++){
		if(FunctGroupArray[k].isImpacted == TRUE){
			for(n=0; n<bm->K_num_fisheries; n++){
				for(b=0; b<bm->nbox; b++){
					bm->CumDiscards[k][n][b] = 0;
				}
				bm->TotCumDiscards[k][n] = 0.0;
			}
		}
	}

	bm->annual_sample = 0;
	return;
}


