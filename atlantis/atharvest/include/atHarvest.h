/*
 *   atmanage.h is a header file for managemment routines in south east ecological models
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

/***********************************************************************************
Modelling variables for control of processes within the model
*/

extern int /***catchind,*/ **BoxKeyMap, *MPAKeyMap;

extern FPTYPE ***p_fishi, ***Effort_vdistrib, ****p_fish_origi, ***MPAchange, **FC_hdistrib, **effort_scale,
	***Effort_hdistrib;

extern double ****RegCatch;	// From economics library

extern FPTYPE H2Otemp, tot_model_area;
extern  FPTYPE   wcLayerThick, smLayerThick;

/*************************************************************************************
Model  Parameters
*/
/* From biological library */
extern FPTYPE k_wetdry, X_CN;

/* From atmanage.h */
extern int tsCatchwarned, tsDiscardwarned, first_data_done;
extern FPTYPE  k_proprecfish, KDEP_fishery;

extern int
	Tot_Effort_FC1_i,
	Tot_Effort_FC2_i,
	Tot_Effort_FC3_i,
	Tot_Effort_FC4_i,
	Tot_Effort_FC5_i,
	Tot_Effort_FC6_i,
	Tot_Effort_FC7_i,
	Tot_Effort_FC8_i,
	Tot_Effort_FC9_i,
	Tot_Effort_FC10_i,
	Tot_Effort_FC11_i,
	Tot_Effort_FC12_i,
	Tot_Effort_FC13_i,
	Tot_Effort_FC14_i,
	Tot_Effort_FC15_i,
	Tot_Effort_FC16_i,
	Tot_Effort_FC17_i,
	Tot_Effort_FC18_i,
	Tot_Effort_FC19_i,
	Tot_Effort_FC20_i,
	Tot_Effort_FC21_i,
	Tot_Effort_FC22_i,
	Tot_Effort_FC23_i,
	Tot_Effort_FC24_i,
	Tot_Effort_FC25_i,
	Tot_Effort_FC26_i,
	Tot_Effort_FC27_i,
	Tot_Effort_FC28_i,
	Tot_Effort_FC29_i,
	Tot_Effort_FC30_i,
	Tot_Effort_FC31_i,
	Tot_Effort_FC32_i,
	Tot_Effort_Recfish_i;


void Update_Harvest_Indx(MSEBoxModel *bm, FILE *llogfp);
void allocateHarvestStruct(MSEBoxModel *bm);
void freeHarvestStruct(MSEBoxModel *bm);
