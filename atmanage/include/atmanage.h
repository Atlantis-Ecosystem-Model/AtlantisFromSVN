/**
 * \defgroup atmanage atmanage
 *
 * The management module of Atlantis
 *
 *
 */
/*
 *   atmanage.h is a header file for managemment routines in south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2004
 *
 *   Revisions: 8/8/2004 Created from the semanage.h file
 *
 *    16/8/2004 Cut back to include only those integers and doubles actually
 *                 used in msemanage.c
 *
 *              21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to generic names so apply to
 *       other models/generic case.
 *       FSL -> FDC  (Ling -> Demersal_DC_Fish)
 *       FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 *       FSF -> FDB  (Flathead -> Demersal_B_Fish)
 *       FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 *			   FSG -> SHB  (Gummy_Shark -> Shark_B)
 *
 *              5/10/2004 Added parameter initalisation for new fisheries (ptrawlPWN,
 *				   dtrawlFBP, midwcZL, trapFDE, dlineFDE, netFDE) and biological
 *				   groups (BML, BFF, ZL, PWN, FBP, FDE, FDF, FVB, SSK, SHR, SP, REP, WDG)
 *
 *				18/1/2005 Modfified age specific selectivity names so now just one
 *					addults and one juvenile entry for each group (rather than a fishery
 *					entry for each group). Also added FisheriesID.
 *
 *				8/6/2005 Added mowMA and the 3 groups FDM, FDP, WHS.
 *
 *				16/04/2008 Bec Gorton
 *					Removed the tracers from this file and moved them into atTracer.h
 */

#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atTracer.h>

/***********************************************************************************
Modelling variables for control of processes within the model
*/
extern int knife_curve, need_discard;
extern int **catchind, *flagdropeffort, **BoxKeyMap, *MPAKeyMap, *checkedbox;

extern double ***p_fishi, **k_cover, ***Effort_vdistrib, ****TACchange,
	****Qchange, ****DISCRDchange, ****p_fish_origi, ****mFCchange, ***SELchange,
	***EFFORTchange, ***Pchange, ***SWEPTchange, ***selectivity, ***Effort_hdistrib,
	**mEff, **FC_hdistrib, **MPAendangered, **SEASONAL, **effort_scale, ***CAPchange,
	**CatchSum, **gear_conflict, *oldFishEndDay, *scale_effort, *prev_mult,**origEffort_vdistrib,
	**OldCatchSum, **FC_case, *DistPeak;

/* External parameters */

extern double H2Otemp, tot_model_area, current_SALT, current_PH;

extern int it_count, waterboundary;

char **fisheryPrmStrings;



/*************************************************************************************
Model  Parameters
*/

double k_mismatch, k_pattern, k_patches, k_proprecfish;

extern double k_wetdry, X_CN;

int DISCRD_changes, Q_changes, POP_changes, tsCatchwarned, tsDiscardwarned, first_data_done,
	Effort_max_num_changes, MPA_max_num_changes, SEL_max_num_changes, POP_max_num_changes,
	P_max_num_changes, DISCRD_max_num_changes, Q_max_num_changes, maxMortChange, SWEPT_max_num_changes,
	mFC_max_num_changes, mFC_changes, CAP_max_num_changes, max_co_sp, TAC_changes, TAC_max_num_changes;

/**************************************************************************
  Function prototypes
*/

/* Harvesting routines */
void Basic_Habitat_Overlap(MSEBoxModel *bm, int b, FILE *llogfp);
void CalcPortContrib(MSEBoxModel *bm, int fishery_id, int flagspeffortmodel, FILE *llogfp);
void Check_CAP(MSEBoxModel *bm, FILE *llogfp);
void Check_For_Active_MPA(MSEBoxModel *bm, int fishery_id);
void Effort_Displacement(MSEBoxModel *bm, int fishery_id, int ij, double orig_FCpressure,
       double *FCpressure, double *FCdisplaced, int *new_fish_loc, FILE *llogfp);
void UpdatePortPopulation(MSEBoxModel *bm, FILE *llogfp);

double Allocate_Immediate_Effort(MSEBoxModel *bm, int fishery_id, int ij, int flagspeffortmodel,
          double prop_pop_fish, FILE *llogfp);
double Effort_Restrict_check(MSEBoxModel *bm, int fishery_id, int flagmanage, int *trigger_tripped, FILE *llogfp);
double Endangered_check(MSEBoxModel *bm, int fishery_id, double EFF_scale1, int *end_trigger_tripped, FILE *llogfp);
double ForcedEffortChange(MSEBoxModel *bm, int fishery_id, int flagspeffortmodel, FILE *llogfp);
double Season_check(MSEBoxModel *bm, int fishery_id, int ij, FILE *llogfp);
double TAC_check(MSEBoxModel *bm, int fishery_id, int flagmanage, FILE *llogfp);

/* Management routines */
void Apply_Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp);
void Check_F_Harvest_Control_Rule(MSEBoxModel *bm, FILE *llogfp);
void Check_Ecosystem_F_Harvest_Control_Rule(MSEBoxModel *bm, FILE *llogfp);
void Do_MSY_Management(MSEBoxModel *bm, FILE *llogfp);
void Make_Mgmt_Decisions(MSEBoxModel *bm, FILE *llogfp);

/* Initialisation routines */
double readFCValue(int localecotest, FILE *infile, int entry_type, char  *valueName);

int  readFCTargetValue(MSEBoxModel *bm, int localecotest, FILE *infile, char *valueName);
int  readModelBioParameter(MSEBoxModel *bm, char *filename);
int  readModelFCParameter(MSEBoxModel *bm, char *filename, FILE *llogfp);
int  trIndex(TracerInfo *tinfo, int n, char* name);

void FreeFCParamArrays(MSEBoxModel *bm);
void getCatchIndex(MSEBoxModel *bm);
void InitialiseFCArrays(MSEBoxModel *bm);
void Load_MPAlist_From_File(MSEBoxModel *bm, FILE *llogfp);
void readFisheriesTimeSeries(char *name, char *tsname, char *t_units, FisheryTimeSeries **ts, int *nts, int *typets);
void Setup_MPA_Lists(MSEBoxModel *bm, FILE *infile, FILE *llogfp);
void tsFisheryTSFree(FisheryTimeSeries *fts, int nnts);

/* Index routines */
void Update_Harvest_Indx(MSEBoxModel *bm, FILE *llogfp);
void Update_Management_Indx(MSEBoxModel *bm, FILE *llogfp);


/* Record output prototypes */
void Report_TACs(MSEBoxModel *bm, FILE *llogfp);
void writeAnnCatch(FILE *fid, FILE *fid2, FILE *fid3, MSEBoxModel *bm, FILE *llogfp);
void writeAnnCatchPerFishery(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
void writeAnnDiscardPerFishery(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
void writeAnnEffort(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
void writeAnnTAC(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
void writePMeasure(FILE *fid, MSEBoxModel *bm);
void WriteAnnBrokenStickFile(MSEBoxModel *bm,  int species, int nf, double Fcurr, double FTARG, double Bcurr, double scaler);

/* Output files */
FILE * initAnnCatchFile(MSEBoxModel *bm);
FILE * initAnnCatchPerFisheryFile(MSEBoxModel *bm);
FILE * initAnnDiscardFile(MSEBoxModel *bm);
FILE * initAnnDiscardPerFisheryFile(MSEBoxModel *bm);
FILE * initAnnEffortFile(MSEBoxModel *bm);
FILE * initAnnRecCatchFile(MSEBoxModel *bm);
FILE * initAnnTACFile(MSEBoxModel *bm);
FILE * initPMeasureFile(MSEBoxModel *bm);
FILE * initAnnBrokenStickFile(MSEBoxModel *bm);


/* Functions to deal with allocated and freeing the management module data structure */
void allocateManageStruct(MSEBoxModel *bm);
void freeManageStruct(MSEBoxModel *bm);
