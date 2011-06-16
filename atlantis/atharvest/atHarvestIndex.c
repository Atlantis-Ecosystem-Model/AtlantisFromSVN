/**
 \ingroup atHarvestLib
 \file	atHarvestIndex.c
 \brief Functions to calculate the harvest performance indices. These are written to the harvestIndex output file
 with the management performance measures.
 \author Beth Fulton

 <b> Revisions:</b>

 01/12/2008 Bec Gorton
 Moved the management and fisheries performance measures output file into the
 atManageModule structure so that it can be correctly closed at the end of the
 model run.

 25-06-2009 Bec Gorton
 Split the management module into management, harvest and management implementation.

 02-11-2009 Bec Gorton
 Removed more references to K_num_fished and K_num_impacted.
 **************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "atHarvest.h"
#include "atManageLib.h"

/* Variable definitions */
char **harvestindxNAME; /**< name of fisheries performance measures */
FPTYPE **harvestindx; /**< fisheries performance measures */

/**
 * \brief Write out the names of the harvest index parameters to the provided outputFile.
 *
 */
void Harvest_Init_Index_Output(MSEBoxModel *bm, FILE *outputFile) {

	int index;

	/* Harvest performance measures (don't want to list harvest_indx update checker) */
	for (index = 0; index < K_num_harvest_indx - 1; index++) {
		fprintf(outputFile, " %s", harvestindxNAME[index]);
	}
}

/**
 * \brief Write out the values of each of the harvest index value for the given fishery to the
 * given outputFile.
 */
void Harvest_Write_Harvest_Index(MSEBoxModel *bm, int nf, FILE *outputFile) {
	int index;

	/* Harvest performance measures (don't want to list harvest_indx update checker)*/
	for (index = 0; index < K_num_harvest_indx - 1; index++) {
		fprintf(outputFile, " %e", harvestindx[nf][index]);
	}
}

void Harvest_Set_Harvest_Index(MSEBoxModel *bm, int nf, int index, FPTYPE value) {
	harvestindx[nf][index] = value;
}
FPTYPE Harvest_Get_Harvest_Index(MSEBoxModel *bm, int nf, int index) {
	return harvestindx[nf][index];
}

/**
 *
 * Routines to set names of harvest and management performance measures
 *
 *	\brief This sets up names of fisheries performance indices
 */
void Set_Harvest_Index_Names(MSEBoxModel *bm) {
	sprintf(harvestindxNAME[avg_sze_id], "%s", "AvgCatchSize");
	sprintf(harvestindxNAME[tot_land_id], "%s", "TotLanding");
	sprintf(harvestindxNAME[tot_num_caught_id], "%s", "TotNumCaught");
	sprintf(harvestindxNAME[tot_trash_id], "%s", "TotDiscards");
	sprintf(harvestindxNAME[gearchange_id], "%s", "GearChange");
	sprintf(harvestindxNAME[discardchange_id], "%s", "DiscardChange");
	sprintf(harvestindxNAME[tepkill_id], "%s", "TEPkills");
	sprintf(harvestindxNAME[habkill_id], "%s", "HabImpact");
	sprintf(harvestindxNAME[tot_dayfishing_id], "%s", "TotEffort");
	sprintf(harvestindxNAME[overallcpue_id], "%s", "TotCPUE");
	sprintf(harvestindxNAME[sociallike_id], "%s", "SocialAccept");
	sprintf(harvestindxNAME[realconflict_id], "%s", "GearConflict");
	sprintf(harvestindxNAME[sp_comp_id], "%s", "SpComp_Evenness");
	sprintf(harvestindxNAME[checkdone_id], "%s", "UpdateCheck");

	return;
}

/**
 * \brief Routine to update harvest performance measures
 *
 */
void Update_Harvest_Index_Values(MSEBoxModel *bm, FILE *llogfp) {
	int b, sp, nf, is_cute, is_shark, is_hab, ij;
	FPTYPE tot_sp_catch, totconflict, catch_ratio, sp_catch, max_ratio;
	FPTYPE dtscale = 86400.0 / bm->dt;
	int managementCost;

	if (verbose > 0)
		printf("Updating harvest performance measures\n");

	for (nf = 0; nf < bm->K_num_fisheries; nf++) {
		/* Initialisations */
		harvestindx[nf][tot_land_id] = 0;
		harvestindx[nf][tot_trash_id] = 0;
		harvestindx[nf][tepkill_id] = 0;
		harvestindx[nf][habkill_id] = 0;

		/* Average size of catch */
		harvestindx[nf][avg_sze_id] /= (harvestindx[nf][tot_num_caught_id] + small_num);

		/* Total effort */
		harvestindx[nf][tot_dayfishing_id] = 0;
		for (b = 0; b < bm->nbox; b++) {
			harvestindx[nf][tot_dayfishing_id] += bm->CumEffort[nf][b];
		}

		/* Gear and discarding changes */
		harvestindx[nf][gearchange_id] /= (365.0 * dtscale);
		harvestindx[nf][discardchange_id] /= (365.0 * dtscale);

	}

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if(FunctGroupArray[sp].isFished == TRUE){
			/* Identify is species is one the public cares about */
			if (FunctGroupArray[sp].invert_type == BIRD || FunctGroupArray[sp].invert_type == MAMMAL)
				is_cute = 1;
			else
				is_cute = 0;

			if (FunctGroupArray[sp].invert_type == SHARK)
				is_shark = 1;
			else
				is_shark = 0;

			//TODO: Replace with a simple check of the invert type
			if (FunctGroupArray[sp].speciesParams[isbiogenhab_id])
				is_hab = 1;
			else
				is_hab = 0;

			for (nf = 0; nf < bm->K_num_fisheries; nf++) {
				tot_sp_catch = 0;
				for (b = 0; b < bm->nbox; b++) {
					/* Total discards */
					harvestindx[nf][tot_trash_id] += bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
					for (ij = 0; ij < bm->boxes[b].nz; ij++) {
						/* Total landings */
						harvestindx[nf][tot_land_id] += bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;



						/* Social acceptance contribution */
						if (is_cute) {
							fprintf(bm->logFile, "cute - %s - bm->tepcoefft = %e\n", FunctGroupArray[sp].groupCode, bm->tepcoefft);
							fprintf(bm->logFile, "bm->sharkcoefft = %e\n", bm->sharkcoefft);
							fprintf(bm->logFile, "bm->CumCatch[sp][nf][b][ij] = %e\n", bm->CumCatch[sp][nf][b][ij]);
							fprintf(bm->logFile, "bm->CumDiscards[sp][nf][b] = %e\n", bm->CumDiscards[sp][nf][b]);
							if (FunctGroupArray[sp].isFished == TRUE)
								harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
							if (FunctGroupArray[sp].isImpacted == TRUE)
								harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
						}
						if (is_shark) {
							fprintf(bm->logFile, "shark - %s - bm->tepcoefft = %e\n", FunctGroupArray[sp].groupCode, bm->tepcoefft);
							fprintf(bm->logFile, "bm->sharkcoefft = %e\n", bm->sharkcoefft);
							fprintf(bm->logFile, "bm->CumCatch[sp][nf][b][ij] = %e\n", bm->CumCatch[sp][nf][b][ij]);
							fprintf(bm->logFile, "bm->CumDiscards[sp][nf][b] = %e\n", bm->CumDiscards[sp][nf][b]);
							if (FunctGroupArray[sp].isFished == TRUE)
								harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
							if (FunctGroupArray[sp].isImpacted == TRUE)
								harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
						}
						if (is_hab) {
							fprintf(bm->logFile, "hab - %s - bm->tepcoefft = %e\n", FunctGroupArray[sp].groupCode, bm->tepcoefft);
							fprintf(bm->logFile, "bm->sharkcoefft = %e\n", bm->sharkcoefft);
							fprintf(bm->logFile, "bm->CumCatch[sp][nf][b][ij] = %e\n", bm->CumCatch[sp][nf][b][ij]);
							fprintf(bm->logFile, "bm->CumDiscards[sp][nf][b] = %e\n", bm->CumDiscards[sp][nf][b]);
							if (FunctGroupArray[sp].isFished == TRUE)
								harvestindx[nf][habkill_id] += bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
							if (FunctGroupArray[sp].isImpacted == TRUE)
								harvestindx[nf][habkill_id] += bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
						}
					}
				}
			}
		}
	}
	if(bm->t > 0)
		abort();

	/* Overall gear conflict */
	totconflict = 0;
	for (b = 0; b < bm->nbox; b++) {
		totconflict += bm->boxes[b].fishstat[bm->conflict_id];
	}

	/* Species catch composition evenness - actually largest proportion of catch due to any one group */
	for (nf = 0; nf < bm->K_num_fisheries; nf++) {

		/* Total CPUE */
		harvestindx[nf][overallcpue_id] = harvestindx[nf][tot_land_id] / (harvestindx[nf][tot_dayfishing_id] + small_num);

		/* Final social acceptance */
		harvestindx[nf][sociallike_id] = 1.0 / (harvestindx[nf][tepkill_id] + bm->habcoefft * harvestindx[nf][habkill_id] + small_num);

		/* Gear conflict */
		harvestindx[nf][realconflict_id] = bm->FISHERYprms[nf][relconflict_id] * totconflict;

		managementCost = 0;
		max_ratio = 0;

		/* Species catch composition evenness - actually largest proportion of catch due to any one group */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isFished == TRUE) {
				sp_catch = 0;
				for (b = 0; b < bm->nbox; b++) {
					for (ij = 0; ij < bm->boxes[b].nz; ij++) {
						sp_catch += bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
					}
				}
				catch_ratio = sp_catch / (harvestindx[nf][tot_land_id] + small_num);
				if (catch_ratio > max_ratio)
					max_ratio = catch_ratio;

				/* Calculate management costs */
				if ((TotCumCatch[sp][nf] > 0) && (bm->SP_FISHERYprms[sp][nf][TAC_id] < no_quota))
					managementCost++;
			}
		}
		harvestindx[nf][sp_comp_id] = max_ratio;
		/* Set the management performance indicator */
		Manage_Set_Manage_Index(bm, nf, mgmtcost_id, managementCost);
	}
	return;
}

