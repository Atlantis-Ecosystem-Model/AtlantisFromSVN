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
 *    16/8/2004 Cut back to include only those integers and FPTYPEs actually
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
 *
 *				29-06-2009 Bec Gorton
 *				Changed references to fisheryPrmStrings with bm->fisheryParamNAME. This means these
 *				names can be refenced from the XML code.
 *
 *				17-09-2009 Bec Gorton
 *				Started moving the harvest parameters out of the management code that allocates and frees arrays.
 *
 */


#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atTracer.h>
#include <atlantisutil.h>
#include "atManageLib.h"
#include "atecologylib.h"

/***********************************************************************************
Modelling variables for control of processes within the model
*/
extern int knife_curve, need_discard;
extern int **catchind, *flagdropeffort, /**SP_of_Concerni,*/ **BoxKeyMap, *MPAKeyMap, *checkedbox;

//extern FPTYPE ***FFCDR, ***p_fishi, **k_cover, ***Effort_vdistrib, ****TACchange,
//	****Qchange, ****DISCRDchange, ****p_fish_origi, ****mFCchange, ***SELchange,
//	***EFFORTchange, ***Pchange, ***SWEPTchange, ***selectivity, ***Effort_hdistrib,
//	**mEff, **FC_hdistrib, **MPAendangered, **SEASONAL, **effort_scale, ***CAPchange,
//	**CatchSum, **gear_conflict, *oldFishEndDay, *scale_effort, *prev_mult,**origEffort_vdistrib,
//	**FC_case, *DistPeak;

/* External parameters */
extern FPTYPE H2Otemp, tot_model_area;

extern int it_count, waterboundary;

//char **fisheryPrmStrings;



/*************************************************************************************
Model  Parameters
*/

FPTYPE k_proprecfish;

extern FPTYPE k_wetdry, X_CN;

int DISCRD_changes, Q_changes, POP_changes, tsCatchwarned, tsDiscardwarned, first_data_done,
	Effort_max_num_changes, MPA_max_num_changes, SEL_max_num_changes, POP_max_num_changes,
	P_max_num_changes, DISCRD_max_num_changes, Q_max_num_changes, SWEPT_max_num_changes,
	mFC_max_num_changes, mFC_changes, CAP_max_num_changes, max_co_sp, TAC_changes, TAC_max_num_changes;

/**************************************************************************
  Function prototypes
*/

/* Harvesting routines */
void Basic_Habitat_Overlap(MSEBoxModel *bm, int b, FILE *llogfp);
//void CalcPortContrib(MSEBoxModel *bm, int fishery_id, int flagspeffortmodel, FILE *llogfp);
//void Check_CAP(MSEBoxModel *bm, FILE *llogfp);
//void Check_For_Active_MPA(MSEBoxModel *bm, int fishery_id, int trigger_tripped, int end_trigger_tripped);
//void Effort_Displacement(MSEBoxModel *bm, int fishery_id, int ij, FPTYPE orig_FCpressure,
//       FPTYPE *FCpressure, FPTYPE *FCdisplaced, int *new_fish_loc, FILE *llogfp);
void UpdatePortPopulation(MSEBoxModel *bm, FILE *llogfp);

//FPTYPE Allocate_Immediate_Effort(MSEBoxModel *bm, int fishery_id, int ij, int flagspeffortmodel,
//          FPTYPE prop_pop_fish, FILE *llogfp);
//FPTYPE Endangered_check(MSEBoxModel *bm, int fishery_id, FPTYPE EFF_scale1, int *end_trigger_tripped, FILE *llogfp);
//FPTYPE ForcedEffortChange(MSEBoxModel *bm, int fishery_id, int flagspeffortmodel, FILE *llogfp);
//FPTYPE Season_check(MSEBoxModel *bm, int fishery_id, int ij, FILE *llogfp);
//FPTYPE TAC_check(MSEBoxModel *bm, int fishery_id, int flagmanage, int *trigger_tripped, FILE *llogfp);

/* Management routines */
//void Apply_Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp);
void Make_Mgmt_Decisions(MSEBoxModel *bm, FILE *llogfp);

/* Initialisation routines */
FPTYPE readFCValue(int localecotest, FILE *infile, int entry_type, char  *valueName);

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


/* Index routines */
void Update_Harvest_Indx(MSEBoxModel *bm, FILE *llogfp);
void Update_Management_Indx(MSEBoxModel *bm, FILE *llogfp);
void Output_Indices(MSEBoxModel *bm);

/* Record output prototypes */
void Report_TACs(MSEBoxModel *bm, FILE *llogfp);
//void writeAnnCatch(FILE *fid, FILE *fid2, FILE *fid3, MSEBoxModel *bm, FILE *llogfp);
//void writeAnnCatchPerFishery(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
//void writeAnnEffort(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
//void writeAnnTAC(FILE *fid, MSEBoxModel *bm);
void writePMeasure(FILE *fid, MSEBoxModel *bm);

/* Output files */
//FILE * initAnnCatchFile(MSEBoxModel *bm);
//FILE * initAnnCatchPerFisheryFile(MSEBoxModel *bm);
//FILE * initAnnDiscardFile(MSEBoxModel *bm);
//FILE * initAnnEffortFile(MSEBoxModel *bm);
//FILE * initAnnRecCatchFile(MSEBoxModel *bm);
FILE * initAnnTACFile(MSEBoxModel *bm);
FILE * initPMeasureFile(MSEBoxModel *bm);

/* Functions to deal with allocated and freeing the management module data structure */
void allocateManageStruct(MSEBoxModel *bm);
void freeManageStruct(MSEBoxModel *bm);
