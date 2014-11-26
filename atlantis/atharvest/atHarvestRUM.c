/*
 * atHarvestRUM.c
 *
 *
 *	Code to interact with the RUM R code.
 *
 *
 *  Created on: 25/11/2014
 *      Author: bec
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <atHarvest.h>
#include <atHarvestPrivate.h>

/**
 * 	Update the stats of the Catch data to be passed to the RUM R script.
 *
 * 	Called from Harvest_Init_Layer_Arrays();
 *
 *
 *
 */
void Update_RUM_Catch(MSEBoxModel *bm, int layer) {
	int nf, sp, b;

	/* Reset catch and cumulative statistics for the year */
	for (nf = 0; nf < bm->K_num_fisheries; nf++) {
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			for (b = 0; b < bm->nbox; b++) {
				bm->RUM_CumCatch[sp][nf][b][bm->MofY] += bm->Catch[b][sp][nf][layer];

				//fprintf(bm->logFile, "bm->RUM_CumCatch[%d][%d][%d][%d] = %e\n", sp, nf, b, bm->MofY, bm->RUM_CumCatch[sp][nf][b][bm->MofY]);
			}
		}
	}
	abort();
}

/**
 * 	Update the stats of the effort data to be passed to the RUM R script.
 *
 * 	Called from Harvest_Init_Layer_Arrays();
 *
 */
void Update_RUM_Effort(MSEBoxModel *bm) {
	int nf, b;

	/* Reset catch and cumulative statistics for the year */
	for (nf = 0; nf < bm->K_num_fisheries; nf++) {
		for (b = 0; b < bm->nbox; b++) {
			bm->RUM_CumEffort[nf][b][bm->MofY] += bm->Effort[b][nf];
			//fprintf(bm->logFile, "bm->RUM_CumEffort[%d][%d][%d] = %e\n", nf, b, bm->MofY, bm->RUM_CumEffort[nf][b][bm->MofY]);

		}
	}
}

/**
 * 	Allocate the RUM arrays.
 *
 */
void Allocate_RUM_Arrays(MSEBoxModel *bm) {
	bm->RUM_CumCatch = Util_Alloc_Init_4D_Double(12, bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);
	bm->RUM_CumEffort = Util_Alloc_Init_3D_Double(12, bm->nbox, bm->K_num_fisheries, 0.0);
	bm->RUM_Effort = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_num_fisheries, 0.0);
}

/**
 * 	Free up the RUM arrays.
 *
 */
void Free_RUM_Arrays(MSEBoxModel *bm) {

	free4d(bm->RUM_CumCatch);
	free3d(bm->RUM_CumEffort);
	free2d(bm->RUM_Effort);
}

/**
 * 	Reset the RUM arrays - called after the RUM call or
 *
 */
void Reset_RUM_Arrays(MSEBoxModel *bm) {
	int b, nf, sp;

	/* Reset catch and cumulative statistics for the year */
	for (nf = 0; nf < bm->K_num_fisheries; nf++) {
		for (b = 0; b < bm->nbox; b++) {

			bm->RUM_CumEffort[nf][b][bm->MofY] = 0.0;
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

				bm->RUM_CumCatch[sp][nf][b][bm->MofY] = 0.0;
			}
		}
	}
}

/**
 * Write out the data files needed by the RUM r script.
 *
 *
 *
 */
void Write_Rum(MSEBoxModel *bm) {

	int month, nf, sp, b;
	char fileName[100];
	FILE *fid;

	/* Need to write out two sets of data - the first is the cumCatch data, the second is the cum effort data */
	for (month = 1; month <= 12; month++) {
		sprintf(fileName, "%s/EffortMonth%d.csv", bm->RUM_Path, month);

		if ((fid = fopen(fileName, "w")) == NULL) {
			quit("Write_Rum: Can't open %s\n", fileName);
		}

		for (nf = 0; nf < bm->K_num_fisheries; nf++) {
			for (b = 0; b < bm->nbox; b++) {
				if (b > 0)
					fprintf(fid, ",");

				fprintf(fid, "%e", bm->RUM_CumEffort[nf][b][month - 1]);

			}
			fprintf(fid, "\n");
		}

		fclose(fid);
	}

	/* Need to write out two sets of data - the first is the cumCatch data, the second is the cum effort data */
	for (b = 0; b < bm->nbox; b++) {
		for (month = 1; month <= 12; month++) {
			sprintf(fileName, "%s/Catch_box%d_month%d.csv", bm->RUM_Path, b + 1, month);

			if ((fid = fopen(fileName, "w")) == NULL) {
				quit("Write_Rum: Can't open %s\n", fileName);
			}

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if(FunctGroupArray[sp].speciesParams[flag_id]){
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						if (nf > 0)
							fprintf(fid, ",");

						fprintf(fid, "%e", bm->X_CN * mg_2_tonne * bm->RUM_CumCatch[sp][nf][b][month - 1]);

					}
				}
				fprintf(fid, "\n");
			}

			fclose(fid);
		}
	}
}
/**
 * Read in the RUM data.
 *
 *
 *
 */
void Read_Rum(MSEBoxModel *bm) {

	FILE *fid;
	char *varStr;
	char fileName[100] = "RUM_EffortOutput.csv";
	int buflen = 2000;
	char buf[2000], seps[] = ",";
	int b, nf;
	char fullPath[2000];

	sprintf(fullPath, "%s/%s", bm->RUM_Path, fileName);

	if ((fid = fopen(fullPath, "r")) == NULL) {
		quit("Read_Rum: Can't open %s\n", fullPath);
	}

	/* Go to the start of the file */
	fseek(fid, 0L, 0);

	nf = 0;
	while (fgets(buf, buflen, fid) != NULL) {

		/* ignore the first token */
		for (b = 0; b < bm->nbox; b++) {
			if (b == 0)
				varStr = strtok(buf, seps);
			else
				varStr = strtok(NULL, seps);

			bm->RUM_Effort[nf][b] = atof(varStr);
		}
		nf++;
	}

	fprintf(bm->logFile, "Read in RUM effort values\n");
	fclose(fid);
}

void Call_RUM(MSEBoxModel *bm) {

	char callString[2000];

	Write_Rum(bm);

	fprintf(bm->logFile, "Calling RUM R script\n");

#ifdef _WIN32

	sprintf(callString, "C:\\\"Program Files\"\\R\\R-2.15.1\\bin\\R -f %sAtlantisRUM_coupling_updated.R --args %s", bm->RUM_Path, bm->RUM_Path);
	printf("callString = %s\n",callString);
	system(callString);

#else
	sprintf(callString, "R -f %s%sAtlantisRUM_coupling_updated.R '--args %s'", bm->RUM_Path, FOLDER_SEP, bm->RUM_Path);
	printf("callString = %s\n",callString);
	system(callString);

#endif

	Read_Rum(bm);
}

/*
 * Called once per month to reset RUM arrays and called the RUM r code.
 *
 * If the RUM code is called then
 *
 *
 */

void Harvest_Run_Rum(MSEBoxModel *bm) {

	int nf;
	int botherRunning = FALSE;

	for (nf = 0; nf < bm->K_num_fisheries; nf++) {

		if ((int) (bm->FISHERYprms[nf][flageffortmodel_id]) == RUM_effort_model) {
			printf("bm->FISHERYprms[nf][start_RUM_effortModel_id] = %e\n", bm->FISHERYprms[nf][start_RUM_effortModel_id]);

			if ((int) (bm->dayt >= bm->FISHERYprms[nf][start_RUM_effortModel_id])){
				botherRunning = TRUE;
				printf("fishery %d\n", nf);
				printf("bm->FISHERYprms[nf][start_RUM_effortModel_id] = %e\n", bm->FISHERYprms[nf][start_RUM_effortModel_id]);
				printf("bm->dayt = %e\n", bm->dayt);
			}
		}
	}

	/* Check the start dates */
	if (botherRunning) {
		Call_RUM(bm);
	}

	/* Reset the data for the current month */
	Reset_RUM_Arrays(bm);
}
