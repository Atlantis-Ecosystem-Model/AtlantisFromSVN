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

extern int **catchind, **BoxKeyMap;

extern double ***FFCDR, ***p_fishi, **k_cover, **Effort_vdistrib, **CatchSum, 
	****Qchange, ****DISCRDchange, ****p_fish_origi, ***SELchange,
	***EFFORTchange, ***Pchange, ***MPAchange, ***SWEPTchange, **FC_hdistrib, 
	***selectivity, ***Effort_hdistrib;

extern double cell_vol, H2Otemp, sec_in_tsz, tot_model_area;

/*************************************************************************************
Model  Parameters 
*/
/* From biological library */
extern double k_wetdry, X_CN;  

/* From atmanage.h */
extern int tsCatchwarned, tsDiscardwarned, first_data_done;
extern double k_mismatch, k_pattern, k_patches, k_proprecfish, KDEP_fishery;

