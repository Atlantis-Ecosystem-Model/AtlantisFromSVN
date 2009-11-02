/************************************************************************************
\ingroup atHarvest
   File:	atHarvestIndex.c
   Author:	Beth Fulton
   Created:	16/5/2006
   Purpose:	C file for fisheries performance measures
   Revisions:


	01/12/2008 Bec Gorton
	Moved the management and fisheries performance measures output file into the
	atManageModule structure so that it can be correctly closed at the end of the
	model run.

	25-06-2009 Bec Gorton
	Split the management module into management, harvest and management implementation.

	02-11-2009 Bec Gorton
	Removed more references to K_num_fished and K_num_impacted.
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


/**
 *
 * Routines to set names of harvest and management performance measures
 *
 *	\brief This sets up names of fisheries performance indices
 */
void setHarvestIndxNameID(MSEBoxModel *bm)
{
	sprintf(bm->harvestindxNAME[avg_sze_id], "%s", "AvgCatchSize");
	sprintf(bm->harvestindxNAME[tot_land_id], "%s", "TotLanding");
	sprintf(bm->harvestindxNAME[tot_num_caught_id], "%s", "TotNumCaught");
	sprintf(bm->harvestindxNAME[tot_trash_id], "%s", "TotDiscards");
	sprintf(bm->harvestindxNAME[gearchange_id], "%s", "GearChange");
	sprintf(bm->harvestindxNAME[discardchange_id], "%s", "DiscardChange");
	sprintf(bm->harvestindxNAME[tepkill_id], "%s", "TEPkills");
	sprintf(bm->harvestindxNAME[habkill_id], "%s", "HabImpact");
	sprintf(bm->harvestindxNAME[tot_dayfishing_id], "%s", "TotEffort");
	sprintf(bm->harvestindxNAME[overallcpue_id], "%s", "TotCPUE");
	sprintf(bm->harvestindxNAME[sociallike_id], "%s", "SocialAccept");
	sprintf(bm->harvestindxNAME[realconflict_id], "%s", "GearConflict");
	sprintf(bm->harvestindxNAME[sp_comp_id], "%s", "SpComp_Evenness");
	sprintf(bm->harvestindxNAME[checkdone_id], "%s", "UpdateCheck");

	return;
}

/**
 * \brief Routine to update harvest performance measures
 *
 */
void Update_Harvest_Indx(MSEBoxModel *bm, FILE *llogfp)
{
	int b = 0, sp = 0, nf = 0, is_cute = 0, is_shark = 0, is_hab = 0, ij = 0, nid = 0;
	FPTYPE tot_sp_catch = 0, totconflict = 0, catch_ratio = 0, sp_catch = 0, max_ratio = 0;
	FPTYPE dtscale = 86400.0 / bm->dt;

	if(verbose > 0)
		printf("Updating harvest performance measures\n");

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		/* Initialisations */
		bm->harvestindx[nf][tot_land_id] = 0;
		bm->harvestindx[nf][tot_trash_id] = 0;
		bm->harvestindx[nf][tepkill_id] = 0;
		bm->harvestindx[nf][habkill_id] = 0;

		/* Average size of catch */
		bm->harvestindx[nf][avg_sze_id] /= (bm->harvestindx[nf][tot_num_caught_id] + small_num);

		/* Total effort */
		bm->harvestindx[nf][tot_dayfishing_id] = 0;
		for(b=0; b<bm->nbox; b++){
			bm->harvestindx[nf][tot_dayfishing_id] += bm->CumEffort[nf][b];
		}

		/* Gear and discarding changes */
		bm->harvestindx[nf][gearchange_id] /= (365.0 * dtscale);
		bm->harvestindx[nf][discardchange_id] /= (365.0 * dtscale);

	}

	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){
		/* Identify is species is one the public cares about */
			if(FunctGroupArray[sp].speciesParams[isbird_id] || FunctGroupArray[sp].speciesParams[ismammal_id])
				is_cute = 1;
			else
				is_cute = 0;

			if(FunctGroupArray[sp].speciesParams[isshark_id])
				is_shark = 1;
			else
				is_shark = 0;

			//TODO: Replace with a simple check of the invert type
			if(FunctGroupArray[sp].speciesParams[isbiogenhab_id])
				is_hab = 1;
			else
				is_hab = 0;

			for(nf=0; nf<bm->K_num_fisheries; nf++){
				tot_sp_catch = 0;
				for(b=0; b<bm->nbox; b++){
					/* Total discards */
					bm->harvestindx[nf][tot_trash_id] += bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
					for(ij=0; ij<bm->boxes[b].nz; ij++){
						/* Total landings */
						bm->harvestindx[nf][tot_land_id] += bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;

						/* Social acceptance contribution */
						if(is_cute){
							bm->harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
							bm->harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
						}
						if(is_shark){
							bm->harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
							bm->harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
						}
						if(is_hab){
							bm->harvestindx[nf][habkill_id] += bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
							bm->harvestindx[nf][habkill_id] += bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
						}
					}
				}
			}
		}
	}

	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == FALSE && FunctGroupArray[sp].isImpacted == TRUE){
			/* Identify is species is one the public cares about */
			if(FunctGroupArray[sp].speciesParams[isbird_id] || FunctGroupArray[sp].speciesParams[ismammal_id])
				is_cute = 1;
			else
				is_cute = 0;

			if(FunctGroupArray[sp].speciesParams[isshark_id])
				is_shark = 1;
			else
				is_shark = 0;

			//TODO: Replace with a simple check of the invert type
			if(FunctGroupArray[sp].speciesParams[isbiogenhab_id])
				is_hab = 1;
			else
				is_hab = 0;

			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(b=0; b<bm->nbox; b++){
					/* Total discards */
					bm->harvestindx[nf][tot_trash_id] += bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;

					/* Social acceptance contribution */
					if(is_cute)
						bm->harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
					if(is_shark)
						bm->harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;
					if(is_hab)
						bm->harvestindx[nf][habkill_id] += bm->CumDiscards[sp][nf][b] * bm->X_CN * mg_2_tonne;

				}
			}
		}
	}

	/* Overall gear conflict */
	totconflict = 0;
	for(b=0; b<bm->nbox; b++){
		totconflict += bm->boxes[b].fishstat[bm->conflict_id];
	}

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		/* Total CPUE */
		bm->harvestindx[nf][overallcpue_id] = bm->harvestindx[nf][tot_land_id] / (bm->harvestindx[nf][tot_dayfishing_id] + small_num);

		/* Final social acceptance */
		bm->harvestindx[nf][sociallike_id] = 1.0 / (bm->harvestindx[nf][tepkill_id] + bm->habcoefft * bm->harvestindx[nf][habkill_id] + small_num);

		/* Gear conflict */
		bm->harvestindx[nf][realconflict_id] = bm->FISHERYprms[nf][relconflict_id] * totconflict;
	}

	/* Species catch composition evenness - actually largest proportion of catch due to any one group */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->manageindx[nf][mgmtcost_id] = 0;
		max_ratio = 0;

		for(sp = 0; sp < bm->K_num_tot_sp; sp++){
			if(FunctGroupArray[sp].isFished == TRUE){
				sp_catch = 0;
				for(b=0; b<bm->nbox; b++){
					for(ij=0; ij<bm->boxes[b].nz; ij++){
						sp_catch += bm->CumCatch[sp][nf][b][ij] * bm->X_CN * mg_2_tonne;
					}
				}
				catch_ratio = sp_catch / (bm->harvestindx[nf][tot_land_id] + small_num);
				if(catch_ratio > max_ratio)
					max_ratio = catch_ratio;

				/* Calculate management costs */
				if((bm->TotCumCatch[sp][nf] > 0) && (bm->SP_FISHERYprms[nid][nf][TAC_id] < no_quota))
					bm->manageindx[nf][mgmtcost_id]++;
			}
		}
		bm->harvestindx[nf][sp_comp_id] = max_ratio;

	}
	return;
}
