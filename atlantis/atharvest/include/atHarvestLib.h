/*
 *   atHarvestLib.h The public header file for the harvest library. This includes definitions for
 *   all functions that are called from outside the lib.
 *
 *   Author: Bec Gorton
 *   CSIRO Marine Laboratories,  2009
 *
 *   Revisions:
 *
 *		28-10-2009 Bec Gorton
 *		Added the freeHarvest function.
 *
 */

void Annual_Harvest(MSEBoxModel *bm, FILE *llogfp);
void Annual_Fisheries_Reset(MSEBoxModel *bm, FILE *llogfp);
void Report_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp);

/* Setup and IO functions */
void initHarvest(MSEBoxModel *bm, FILE *llogfp);
void freeHarvest(MSEBoxModel *bm);
void UpdateTempCatchArray(MSEBoxModel *bm, FILE *llogfp);



/* Public Functions*/

void    Init_Fisheries_Arrays(MSEBoxModel *bm, int ij, FILE *llogfp);
void	Init_Fisheries_Layer_Arrays(MSEBoxModel *bm, int ij, int nl, FILE *llogfp);
void    UpdateTempCatchArray(MSEBoxModel *bm, FILE *llogfp);
void	refresh_FC(MSEBoxModel *bm);
void    FisheryActive(MSEBoxModel *bm, FILE *llogfp);

void    Fishing_And_Bycatch(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, FPTYPE SC, FPTYPE RC, FPTYPE NUMS,
		 FPTYPE **FishingRes, FPTYPE *numsdead, FPTYPE *waste, int maxdeep, int totaldeep, int nz);
