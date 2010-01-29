/**
 * \ingroup atManageLib
 * \file athmindx.c
 * \brief Functions to calculate and write out performance measures.
 * \author Beth Fulton 16/5/2006
 *
 *
 * <b>Revisions:</b>
 *
 *
 * 01/12/2008 Bec Gorton
 * Moved the management and fisheries performance measures output file into the
 * atManageModule structure so that it can be correctly closed at the end of the
 * model run.
 *
 * 03-11-2009 Bec Gorton
 * Removed commented out code that has been moved into the harvest or managementImplementation
 * modules.
 *
 * 27-01-2010 Bec Gorton
 * Removed direct references to the harvestindx array. This is now private within the harvest lib so
 * is accessed via functions defined in atHarvestLib.h
 *
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"

static void Write_Performance_Measures(FILE *fid, MSEBoxModel *bm);
static FILE * Init_Performance_Measures_File(MSEBoxModel *bm);
/**
 * \brief  This sets up names of fisheries management performance indices
 */
void Set_Manage_Index_Names(MSEBoxModel *bm) {

	sprintf(bm->manageindxNAME[mgmtstability_id], "%s", "mgmtStability");
	sprintf(bm->manageindxNAME[mgmtaccess_id], "%s", "mgmtAccess");
	sprintf(bm->manageindxNAME[mgmtcost_id], "%s", "mgmtCost");
	sprintf(bm->manageindxNAME[frstindx_id], "%s", "1stindx");

	return;
}

/**
 * \brief Routine to update management performance measures
 */

void Update_Management_Indx(MSEBoxModel *bm, FILE *llogfp) {
	int fishery_id = 0, flagseasonal = 0, ij = 0, first_indx = 0;
	FPTYPE season_impact = 0, TAC_impact = 0, MPA_impact = 0, TEP_impact = 0, newindx = 0, oldindx = 0, mpa_enforce = 0;

	for (fishery_id = 0; fishery_id < bm->K_num_fisheries; fishery_id++) {
		/* Access - running average of largest change in TAC for the fishery,
		 adjusted for large changes in gear and impacts of spatial management
		 */
		flagseasonal = (int) (bm->FISHERYprms[fishery_id][flagseasonal_id]);
		fprintf(llogfp, "flagseasonal = %d\n", flagseasonal);

		if (flagseasonal)
			season_impact = fabs(SEASONAL[fishery_id][0] - SEASONAL[fishery_id][1]) / 365.0;
		else
			season_impact = 1.0;
		TAC_impact = bm->TAC_trigger[fishery_id][triggered_scalar_id];
		MPA_impact = 0;
		mpa_enforce = 0;
		for (ij = 0; ij < bm->nbox; ij++) {
			MPA_impact += bm->MPA[ij][fishery_id] / bm->nbox;
			if (bm->MPA[ij][fishery_id] < 1)
				mpa_enforce++;
		}
		TEP_impact = effort_scale[fishery_id][endangered_tac_id];
		fprintf(llogfp, "season_impact = %e,TAC_impact = %e,  MPA_impact = %e, TEP_impact = %e\n", season_impact, TAC_impact, MPA_impact, TEP_impact);

		newindx = season_impact * TAC_impact * MPA_impact * TEP_impact;

		first_indx = (int) (bm->manageindx[fishery_id][frstindx_id]);
		if (!first_indx)
			oldindx = bm->manageindx[fishery_id][mgmtaccess_id];
		else {
			oldindx = newindx;
			bm->manageindx[fishery_id][frstindx_id] = 0;
		}

		fprintf(llogfp, "oldindx = %e, newindx = %e\n ", oldindx, newindx);

		bm->manageindx[fishery_id][mgmtaccess_id] = (oldindx + newindx) / 2.0;

		/* Finalise management costs */
		bm->manageindx[fishery_id][mgmtcost_id] += mpa_enforce * bm->enforce_coefft;
	}

	return;
}

/**
 * \brief Routines to report the management and fisheries performance measures.
 */
void Output_Indices(MSEBoxModel *bm) {
	if (verbose)
		fprintf(stderr, "Writing annual catch output (instead of puting it in a logfile)\n");

	/* Initialise files if necessary */
	if (!bm->atManageModule->annhmindxfp)
		bm->atManageModule->annhmindxfp = Init_Performance_Measures_File(bm);

	/* Write output */
	Write_Performance_Measures(bm->atManageModule->annhmindxfp, bm);
	return;
}

/**
 * \brief Routine to initialise fishery performance measure information file
 */
FILE * Init_Performance_Measures_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int sp;

	/** Create filename **/
	sprintf(fname, "%sHarvestIndx.txt", bm->startfname);
	printf("Creating %s\n", fname);

	/** Create file **/
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPMeasureFile: Can't open %s\n", fname);

	/** Column definitions **/
	fprintf(fid, "Time Fishery");

	Harvest_Init_Index_Output(bm, fid);

	/* Management performance measures */
	for (sp = 0; sp < K_num_manage_indx; sp++) {
		fprintf(fid, " %s", bm->manageindxNAME[sp]);
	}

	fprintf(fid, "\n");

	/* Return file pointer */
	return (fid);
}
/**
 * \brief Write out the harvest and management performance indicies.
 */
void Write_Performance_Measures(FILE *fid, MSEBoxModel *bm) {
	int sp = 0, nf = 0;

	if (verbose > 1)
		fprintf(stderr, "Write total biomass information\n");

	/* Write catch values */
	for (nf = 0; nf < bm->K_num_fisheries; nf++) {
		/* Write time */
		fprintf(fid, "%e %s", bm->dayt, FisheryArray[nf].fisheryCode);

		/* Write out the harvest performance measures */
		Harvest_Write_Harvest_Index(bm, nf, fid);

		/* Management performance measures */
		for (sp = 0; sp < K_num_manage_indx; sp++) {
			fprintf(fid, " %e", bm->manageindx[nf][sp]);
		}

		fprintf(fid, "\n");
	}

	return;
}

