/*
 *   atmanage.h is a header file for harvest routines in south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2004
 *
 *   Revisions:
 *
 *   8/8/2004 Created from the semanage.h file
 *
 *	16/8/2004 Cut back to include only those integers and FPTYPEs actually used in atharvest.c
 *
 *
 * 	22-04-2009 Bec Gorton
 *  Removed the sec_in_tsz variable.
 *
 *  28-10-2009 Bec Gorton
 *  Moved the following arrays into the atHarvestModule.
 *  	FFCDR
 *		checkedbox
 *		Qchange
 *		DISCRDchange
 *		mFCchange
 *		SELchange
 *		Pchange
 *		SWEPTchange
 *
 *	Moved the following arrays into the atImplementationModule
 *		CatchSum
 *
 *	Moved the following arrays into the atManageModule:
 *		EFFORTchange
 *		CAPchange
 *		origEffort_vdistrib
 *
 *
 */

#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atTracer.h>
#include <atlantisutil.h>
#include <atHarvestLib.h>
#include <atecologylib.h>
#include <atManageLib.h>
#include "atImposedCatch.h"

/***********************************************************************************
 Modelling variables for control of processes within the model
 */

extern int /***catchind,*/**BoxKeyMap, *MPAKeyMap;

extern FPTYPE ***p_fishi, ***Effort_vdistrib, ****p_fish_origi, ***MPAchange, **FC_hdistrib, **effort_scale, ***Effort_hdistrib;

extern double ****RegCatch; // From economics library

extern FPTYPE H2Otemp, tot_model_area;
extern FPTYPE wcLayerThick, smLayerThick;

/*************************************************************************************
 Model  Parameters
 */
/* From biological library */
extern FPTYPE k_wetdry, X_CN;

/* From atmanage.h */
extern int tsCatchwarned, tsDiscardwarned, first_data_done;
extern FPTYPE k_proprecfish, KDEP_fishery;

/* Arrays */
extern FPTYPE **k_cover;
extern FPTYPE k_pattern;
extern FPTYPE k_patches;
extern FPTYPE k_mismatch;

extern FPTYPE ***selectivity;
extern FPTYPE ***FFCDR;
extern FPTYPE ***SELchange;
extern FPTYPE ***Pchange;
extern FPTYPE ****Qchange;
extern FPTYPE ***SWEPTchange;
extern FPTYPE ****mFCchange;

extern FPTYPE ****DISCRDchange;
extern FPTYPE **CatchSum;
extern int *checkedBox;

extern int **FisherySpeciesCatchFlags; /* Array to hold a flag for each fishery/species combinations to indicate which species are fished by which fisheries */
extern FPTYPE **TotCumCatch; /**< Total cumulative catch over the entire region (or stock) */


/* Harvest Performance measure variables */
extern char **harvestindxNAME; /**< name of fisheries performance measures */
extern FPTYPE **harvestindx; /**< fisheries performance measures */

FPTYPE Get_Selectivity(MSEBoxModel *bm, int sp, int stage, int nf, FPTYPE li, int sel_curve, FPTYPE addlsm, FPTYPE addsigma);


FPTYPE Get_Discards(MSEBoxModel *bm, int guildcase, int chrt, int stage, int nf, int do_debug, int flagimposecatch, int boxkey_id, FPTYPE Biom, FPTYPE li,
		FPTYPE vert_scale, FPTYPE loadFC, FPTYPE *SPtoFC, FPTYPE *quota, FPTYPE mpa_losses, FILE *llogfp);

int Get_Catch(MSEBoxModel *bm, int sp, int chrt, int stage, int nf, int do_debug, int flagimposecatch, int depend_dis, int boxkey_id, FPTYPE Biom, FPTYPE li,
		FPTYPE vert_scale, FPTYPE *gear_change_scale, FPTYPE *loadFC, FPTYPE *SPtoFC, FPTYPE *mpa_losses, FILE *llogfp);
FPTYPE Get_Fishery_Change_Scale(MSEBoxModel *bm, int nf, int paramID, int numChangeParamID, FPTYPE ***changeArray);

/**
 * Performance measure functions
 */
void Update_Harvest_Index_Values(MSEBoxModel *bm, FILE *llogfp);
void Set_Harvest_Index_Names(MSEBoxModel *bm);
