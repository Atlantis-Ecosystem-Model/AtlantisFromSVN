/*
 *   atmanage.h is a header file for managemment routines in south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2004
 *
 *   Revisions: 8/8/2004 Created from the semanage.h file
 *
 *				16/8/2004 Cut back to include only those integers and doubles actually
 *                 used in atharvest.c
 */

/***********************************************************************************
Modelling variables for control of processes within the model
*/


extern int **catchind, **BoxKeyMap, *MPAKeyMap, *checkedbox;

extern double ***p_fishi, **k_cover, ***Effort_vdistrib, **CatchSum, **OldCatchSum, ****TACchange,
	****Qchange, ****DISCRDchange, ****p_fish_origi, ****mFCchange, ***SELchange,
	***EFFORTchange, ***Pchange, ***MPAchange, ***SWEPTchange, **FC_hdistrib, **effort_scale,
	***selectivity, ***Effort_hdistrib,***CAPchange,**origEffort_vdistrib;

extern double ****RegCatch;	// From economics library

extern double H2Otemp, tot_model_area, current_SALT, current_PH;
extern  double   wcLayerThick, smLayerThick;

/*************************************************************************************
Model  Parameters
*/
/* From biological library */
extern double k_wetdry, X_CN;

/* From atmanage.h */
extern int tsCatchwarned, tsDiscardwarned, first_data_done;
extern double k_mismatch, k_pattern, k_patches, k_proprecfish, KDEP_fishery;
extern int DISCRD_changes, Q_changes, POP_changes, tsCatchwarned, tsDiscardwarned, first_data_done,
	Effort_max_num_changes, MPA_max_num_changes, SEL_max_num_changes, POP_max_num_changes,
	P_max_num_changes, DISCRD_max_num_changes, Q_max_num_changes, SWEPT_max_num_changes,
	mFC_max_num_changes, mFC_changes, CAP_max_num_changes, max_co_sp, TAC_changes, TAC_max_num_changes;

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

/**** Routines only called from harvest.c ***************/
void Do_Dependent_Discards(MSEBoxModel *bm, int impose_catch_depend_discard, int sp, int spcat, int boxkey_id, int nf, int chrt, double vert_scale,
		double base_catch_sp, double *loadDetFC, double *SPtoFC, FILE *llogfp);
double Calc_Dependent_Discards_For_Species(MSEBoxModel *bm, int sp, int spcat, int boxkey_id, int nf, int chrt,
		double vert_scale, FILE *llogfp);
double Calc_Dependent_Discards_For_Other_Species(MSEBoxModel *bm, int i, int ichrt, int sp, int chrt, int nf, double vert_scale,
		double base_catch_sp, FILE *llogfp);
