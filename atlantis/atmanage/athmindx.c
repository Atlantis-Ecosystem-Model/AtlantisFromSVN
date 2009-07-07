/************************************************************************************
\ingroup atmanage
   File:	athmindx.c
   Author:	Beth Fulton
   Created:	16/5/2006
   Purpose:	C file for fisheries and management performance measures
   Revisions:


	01/12/2008 Bec Gorton
	Moved the management and fisheries performance measures output file into the
	atManageModule structure so that it can be correctly closed at the end of the
	model run.
******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"

///******************************************************************************************
//Routines to set names of harvest and management performance measures
//*/
//void setHarvestIndxNameID(MSEBoxModel *bm)
///* This sets up names of fisheries performance indices */
//{
//	sprintf(bm->harvestindxNAME[avg_sze_id], "%s", "AvgCatchSize");
//	sprintf(bm->harvestindxNAME[tot_land_id], "%s", "TotLanding");
//	sprintf(bm->harvestindxNAME[tot_num_caught_id], "%s", "TotNumCaught");
//	sprintf(bm->harvestindxNAME[tot_trash_id], "%s", "TotDiscards");
//	sprintf(bm->harvestindxNAME[gearchange_id], "%s", "GearChange");
//	sprintf(bm->harvestindxNAME[discardchange_id], "%s", "DiscardChange");
//	sprintf(bm->harvestindxNAME[tepkill_id], "%s", "TEPkills");
//	sprintf(bm->harvestindxNAME[habkill_id], "%s", "HabImpact");
//	sprintf(bm->harvestindxNAME[tot_dayfishing_id], "%s", "TotEffort");
//	sprintf(bm->harvestindxNAME[overallcpue_id], "%s", "TotCPUE");
//	sprintf(bm->harvestindxNAME[sociallike_id], "%s", "SocialAccept");
//	sprintf(bm->harvestindxNAME[realconflict_id], "%s", "GearConflict");
//	sprintf(bm->harvestindxNAME[sp_comp_id], "%s", "SpComp_Evenness");
//	sprintf(bm->harvestindxNAME[checkdone_id], "%s", "UpdateCheck");
//
//	return;
//}

void setManageIndxNameID(MSEBoxModel *bm)
/* This sets up names of fisheries management performance indices */
{
	sprintf(bm->manageindxNAME[mgmtstability_id], "%s", "mgmtStability");
	sprintf(bm->manageindxNAME[mgmtaccess_id], "%s", "mgmtAccess");
	sprintf(bm->manageindxNAME[mgmtcost_id], "%s", "mgmtCost");
	sprintf(bm->manageindxNAME[frstindx_id], "%s", "1stindx");

	return;
}

///******************************************************************************************
//Routine to update harvest performance measures
//*/
//
//void Update_Harvest_Indx(MSEBoxModel *bm, FILE *llogfp)
//{
//	int b = 0, sp = 0, nf = 0, k = 0, is_cute = 0, is_shark = 0, is_hab = 0, ij = 0, nid = 0;
//	FPTYPE tot_sp_catch = 0, totconflict = 0, catch_ratio = 0, sp_catch = 0, max_ratio = 0;
//	FPTYPE dtscale = 86400.0 / bm->dt;
//
//	if(verbose > 0)
//		printf("Updating harvest performance measures\n");
//
//	for(nf=0; nf<bm->K_num_fisheries; nf++){
//		/* Initialisations */
//		bm->harvestindx[nf][tot_land_id] = 0;
//		bm->harvestindx[nf][tot_trash_id] = 0;
//		bm->harvestindx[nf][tepkill_id] = 0;
//		bm->harvestindx[nf][habkill_id] = 0;
//
//		/* Average size of catch */
//		bm->harvestindx[nf][avg_sze_id] /= (bm->harvestindx[nf][tot_num_caught_id] + small_num);
//
//		/* Total effort */
//		bm->harvestindx[nf][tot_dayfishing_id] = 0;
//		for(b=0; b<bm->nbox; b++){
//			bm->harvestindx[nf][tot_dayfishing_id] += bm->CumEffort[nf][b];
//		}
//
//		/* Gear and discarding changes */
//		bm->harvestindx[nf][gearchange_id] /= (365.0 * dtscale);
//		bm->harvestindx[nf][discardchange_id] /= (365.0 * dtscale);
//
//	}
//
//	for(k=0; k<bm->K_num_fished_sp; k++){
//		/* Identify is species is one the public cares about */
//		sp = bm->SPid[k];
//		if(FunctGroupArray[sp].speciesParams[isbird_id] || FunctGroupArray[sp].speciesParams[ismammal_id])
//			is_cute = 1;
//		else
//			is_cute = 0;
//
//		if(FunctGroupArray[sp].speciesParams[isshark_id])
//			is_shark = 1;
//		else
//			is_shark = 0;
//
////TODO: Replace with a simple check of the invert type
//		if(FunctGroupArray[sp].speciesParams[isbiogenhab_id])
//			is_hab = 1;
//		else
//			is_hab = 0;
//
//		for(nf=0; nf<bm->K_num_fisheries; nf++){
//			tot_sp_catch = 0;
//			for(b=0; b<bm->nbox; b++){
//				/* Total discards */
//				bm->harvestindx[nf][tot_trash_id] += bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//				for(ij=0; ij<bm->boxes[b].nz; ij++){
//					/* Total landings */
//					bm->harvestindx[nf][tot_land_id] += bm->CumCatch[k][nf][b][ij] * bm->X_CN * mg_2_tonne;
//
//					/* Social acceptance contribution */
//					if(is_cute){
//						bm->harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumCatch[k][nf][b][ij] * bm->X_CN * mg_2_tonne;
//						bm->harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//					}
//					if(is_shark){
//						bm->harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumCatch[k][nf][b][ij] * bm->X_CN * mg_2_tonne;
//						bm->harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//					}
//					if(is_hab){
//						bm->harvestindx[nf][habkill_id] += bm->CumCatch[k][nf][b][ij] * bm->X_CN * mg_2_tonne;
//						bm->harvestindx[nf][habkill_id] += bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//					}
//				}
//			}
//		}
//	}
//
//	for(k=bm->K_num_fished_sp; k<bm->K_num_impacted_sp; k++){
//		/* Identify is species is one the public cares about */
//		sp = bm->SPid[k];
//		if(FunctGroupArray[sp].speciesParams[isbird_id] || FunctGroupArray[sp].speciesParams[ismammal_id])
//			is_cute = 1;
//		else
//			is_cute = 0;
//
//		if(FunctGroupArray[sp].speciesParams[isshark_id])
//			is_shark = 1;
//		else
//			is_shark = 0;
//
////TODO: Replace with a simple check of the invert type
//		if(FunctGroupArray[sp].speciesParams[isbiogenhab_id])
//			is_hab = 1;
//		else
//			is_hab = 0;
//
//		for(nf=0; nf<bm->K_num_fisheries; nf++){
//			for(b=0; b<bm->nbox; b++){
//				/* Total discards */
//				bm->harvestindx[nf][tot_trash_id] += bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//
//				/* Social acceptance contribution */
//				if(is_cute)
//					bm->harvestindx[nf][tepkill_id] += bm->tepcoefft * bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//				if(is_shark)
//					bm->harvestindx[nf][tepkill_id] += bm->sharkcoefft * bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//				if(is_hab)
//					bm->harvestindx[nf][habkill_id] += bm->CumDiscards[k][nf][b] * bm->X_CN * mg_2_tonne;
//
//			}
//		}
//	}
//
//	/* Overall gear conflict */
//	totconflict = 0;
//	for(b=0; b<bm->nbox; b++){
//		totconflict += bm->boxes[b].fishstat[bm->conflict_id];
//	}
//
//	for(nf=0; nf<bm->K_num_fisheries; nf++){
//		/* Total CPUE */
//		bm->harvestindx[nf][overallcpue_id] = bm->harvestindx[nf][tot_land_id] / (bm->harvestindx[nf][tot_dayfishing_id] + small_num);
//
//		/* Final social acceptance */
//		bm->harvestindx[nf][sociallike_id] = 1.0 / (bm->harvestindx[nf][tepkill_id] + bm->habcoefft * bm->harvestindx[nf][habkill_id] + small_num);
//
//		/* Gear conflict */
//		bm->harvestindx[nf][realconflict_id] = bm->FISHERYprms[nf][relconflict_id] * totconflict;
//	}
//
//	/* Species catch composition evenness - actually largest proportion of catch due to any one group */
//	for(nf=0; nf<bm->K_num_fisheries; nf++){
//		bm->manageindx[nf][mgmtcost_id] = 0;
//		max_ratio = 0;
//		for(k=0; k<bm->K_num_fished_sp; k++){
//			sp_catch = 0;
//			for(b=0; b<bm->nbox; b++){
//				for(ij=0; ij<bm->boxes[b].nz; ij++){
//					sp_catch += bm->CumCatch[k][nf][b][ij] * bm->X_CN * mg_2_tonne;
//				}
//			}
//			catch_ratio = sp_catch / (bm->harvestindx[nf][tot_land_id] + small_num);
//			if(catch_ratio > max_ratio)
//				max_ratio = catch_ratio;
//
//			/* Calculate management costs */
//			nid = bm->SPid[sp];
//			if((bm->TotCumCatch[sp][nf] > 0) && (bm->SP_FISHERYprms[nid][nf][TAC_id] < no_quota))
//				bm->manageindx[nf][mgmtcost_id]++;
//		}
//		bm->harvestindx[nf][sp_comp_id] = max_ratio;
//
//	}
//
//	return;
//}

/******************************************************************************************
Routine to update management performance measures
*/

void Update_Management_Indx(MSEBoxModel *bm, FILE *llogfp)
{
	int fishery_id = 0, flagseasonal = 0, ij = 0, first_indx = 0;
	FPTYPE season_impact = 0, TAC_impact = 0, MPA_impact = 0, TEP_impact = 0,
		newindx = 0, oldindx = 0, mpa_enforce = 0;

	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		/* Access - running average of largest change in TAC for the fishery,
		   adjusted for large changes in gear and impacts of spatial management
		*/
		flagseasonal = (int)(bm->FISHERYprms[fishery_id][flagseasonal_id]);
		if(flagseasonal)
			season_impact = fabs(SEASONAL[fishery_id][0] - SEASONAL[fishery_id][1]) / 365.0;
		else
			season_impact = 1.0;
		TAC_impact = bm->TAC_trigger[fishery_id][triggered_scalar_id];
		MPA_impact = 0;
		mpa_enforce = 0;
		for(ij=0; ij<bm->nbox; ij++){
			MPA_impact += bm->MPA[ij][fishery_id] / bm->nbox;
			if(bm->MPA[ij][fishery_id] < 1)
				mpa_enforce++;
		}
		TEP_impact = effort_scale[fishery_id][endangered_tac_id];
		newindx = season_impact * TAC_impact * MPA_impact * TEP_impact;

		first_indx = (int)(bm->manageindx[fishery_id][frstindx_id]);
		if(!first_indx)
			oldindx = bm->manageindx[fishery_id][mgmtaccess_id];
		else {
			oldindx = newindx;
		    bm->manageindx[fishery_id][frstindx_id] = 0;
		}

		bm->manageindx[fishery_id][mgmtaccess_id] = (oldindx + newindx) / 2.0;

		/* Finalise management costs */
		bm->manageindx[fishery_id][mgmtcost_id] += mpa_enforce * bm->enforce_coefft;
	}

	return;
}

/*******************************************************************************************
Routines to report the management and fisheries performance measures.
*/

void Output_Indices(MSEBoxModel *bm)
{
	//static FILE *annhmindxfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing annual catch output (instead of puting it in a logfile)\n");

	/* Initialise files if necessary */
	if( !bm->atManageModule->annhmindxfp )
		bm->atManageModule->annhmindxfp = initPMeasureFile(bm);

	/* Write output */
	writePMeasure(bm->atManageModule->annhmindxfp, bm);
	return;
}

FILE * initPMeasureFile(MSEBoxModel *bm)
/* Routine to initialise fishery performance measure information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp;

	/** Create filename **/
	sprintf(fname,"%sHarvestIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPMeasureFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery");

	/* Harvest performance measures (don't want to list harvest_indx update checker) */
	for(sp=0; sp<K_num_harvest_indx-1; sp++){
		fprintf(fid," %s", bm->harvestindxNAME[sp]);
	}

	/* Management performance measures */
	for(sp=0; sp<K_num_manage_indx; sp++){
		fprintf(fid," %s", bm->manageindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writePMeasure(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, nf = 0;

	if( verbose > 1)
		fprintf(stderr,"Write total biomass information\n");

	/* Write catch values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		/* Write time */
		fprintf(fid,"%e %s", bm->dayt, bm->fisheryNAME[nf]);

		/* Harvest performance measures (don't want to list harvest_indx update checker)*/
		for(sp=0; sp<K_num_harvest_indx-1; sp++){
			fprintf(fid," %e", bm->harvestindx[nf][sp]);
		}

		/* Management performance measures */
		for(sp=0; sp<K_num_manage_indx; sp++){
			fprintf(fid," %e", bm->manageindx[nf][sp]);
		}

		fprintf(fid,"\n");
	}

	return;
}


