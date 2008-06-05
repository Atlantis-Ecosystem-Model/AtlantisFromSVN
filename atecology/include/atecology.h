/*
 *   atecology.h is a header file for south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2004
 *
 *   Revisions: 8/8/2004 Created mseecom.h from the seecom.h file
 *
 *				21/8/2004 Cut back so only the biologically relevant arrays remain
 *
 *              21/9/2004 Created atecology.h from the mseecom.h file. And renamed
 *				FSL, FSO, FSF, FST and FSG to generic names so apply to
 *				other models/generic case.
 *				FSL -> FDC  (Ling -> Demersal_DC_Fish)
 *				FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 *				FSF -> FDB  (Flathead -> Demersal_B_Fish)
 *				FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 *				FSG -> SHB  (Gummy_Shark -> Shark_B)
 *
 *              26/9/2004 Added Megazoobenthos
 *
 *              30/9/2004 Added Prawns
 *
 *              1/10/2004 Moved all invertbrate structural equivalency parameters (XX_sn)
 *              to core boxmodel (e.g. CEP_sn is now bm->CEP_sn) so assessment library
 *              can access them too
 *
 *              3/10/2004 Added index names for the additional biological groups
 *				(prawns, other filter feeders, megazoobenthos, estuarine demersal fish,
 *				flat deep demersal fish, benthopelagics, other piscivores, penguins,
 *				skates and rays, reptiles and dugongs) and their diagnostic variables
 *
 *              15/10/2004 Added BML and BFF.parameters
 *			   
 *			    19/10/2004 Added Prawn parameters
 *
 *			    24/10/2004 Added soft sediments
 *
 *			    26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG parameters.
 *				    Also removed juvCEP as now handled explicitly via cephalopod
 *					aging and migration
 *
 *				9/4/2005 Added parameters needed for new generalised form of invertebrate
 *				   equations (using Invert_Activities()). Removed the "global" doubles no
 *                 longer needed as using Global arrays now.
 *
 *				16/04/2008 Bec Gorton
 *					Removed the tracers from this file and moved them into atTracer.h
 *
 */

#include <atTracer.h>


/**********************************************************************************
Variables defined in main routine area
*/
extern int  verbose;

/******************************************************************************
Modelling variables for control of processes within the model
*/

extern  double   sporosity, surf_stress;
extern  double   wcLayerThick, smLayerThick;

extern double ***VERTinfo, ***shiftVERT, ***BEDchange, ***tempINVpopratio,
	***INVpopratio, ***VERTgrow, ***Vchange, ***pSTOCK, ***prop_mig,
	**recruit_vdistrib, **tempdistrib, **VERTfoodDead, **roc, **Schange, **totprop_mig,
	***num_recruits, ***num_recruits_old, **recruit_vdistrib, **Tchange, **KDENR, 
	**VERTgrazeLive, **VERTdead, **VERTembryo, **VERTembryoOld, **totrecruit, **recSTOCK,
	*ratioA, *recover_help_set, *recover_help_set, *PREYinfo, *GRAZEinfo,
	*EATINGinfo, *FEEDinfo,*TotVERT, *IndSpawn, *BED_scale, *Box_degradedi, *sp_amt, **VERTabund_check;

extern int **recover_help, **starve_vert, **Inv_Spawn_Now, **Inv_Age_Now,
	*shiftVERTON, *Spawn_Now, *Age_Now, *StartDay, *StartDayOld, *RecruitPeriodOld,
	*EndDay, *EndDayOld, *Wrap, *WrapOld, *readytospawn, *RecruitPeriod, *spPREYid,
	*spAGE_PREYid,  **DIET_check;

extern double Susp_Sed, FPSlarvae, FVSlarvae, FDSlarvae, cell_depth, 
	DRdepth, O2depth, newO2depth, current_layer_sed, Turbatn_contribs, Irrig_contribs, 
	H2Otemp, Bact_stim, current_depth, sec_in_tsz, area_reef, area_flat, 
	area_canyon, area_box, area_soft, eddy_strength, yoy_cep, yoy_pwn;

extern int numwcvar, numepivar, numdiagvar, numfstatvar, idum;

/********************************************************************************
Model  Parameters 
*/

extern int Tchange_max_num, Schange_max_num, BEDchange_max_num, Vchange_max_num; 

extern double  mum_PL_T15, mum_PS_T15, mum_MA_T15, mum_SG_T15, mum_DF_T15, C_DF_T15, KF_PL,
	KI_PL_T15, KI_PS_T15, KI_MA_T15, KI_SG_T15, mum_MB_T15, mL_MB_T15, mL_DF_T15, KI_DF_T15,
	KN_PL, KN_PS, KN_MA, KN_SG, KN_BB, KI_MB_T15, KN_MB, KS_MB, KLYS_MB, BFFmax, E_DF, KF_PS,
	KS_PL, KS_PS, Fben_den, MAmax, SGmax, BDmax, BOmax, BGmax, MBmax, BFDmax, BFSmax, KF_MB,
	KLYS_PL, KLYS_PS, KO2_PB, KDL_PB, KDR_PB, KO2_BO, KO2LIM_BO, KO2_BMS, KO2LIM_BMS, KF_DF,
	KO2_BD, KO2LIM_BD, KO2_BC, KO2LIM_BC, KO2_BFS, KO2LIM_BFS, KO2_BG, KO2LIM_BG, KN_DF, KS_DF,
	KO2_BMD, KO2LIM_BMD, KO2_BFD, KO2LIM_BFD, KO2_BML, KO2LIM_BML, MB_wc, KLYS_DF,
	KDEP_BO, KDEP_BD, KDEP_BC, KDEP_BFS, KDEP_BG, KDEP_BMS, KDEP_BMD, KDEP_BFD, KDEP_BML,
	KIRR_BD, KIRR_BC, KIRR_BO, KTUR_BC, KTUR_BD, KTUR_BMS, KTUR_BG, KTUR_BMD, KTUR_BML,
	C_ZM_T15, C_ZS_T15, C_BFS_T15, C_ZL_T15, C_BO_T15, C_BD_T15, KL_DF, KU_DF,
	C_BC_T15, C_BG_T15, C_BMS_T15, C_ZG_T15, C_BMD_T15, C_BFD_T15, C_BML_T15, ht_DF, vl_DF,
	KL_ZS, KL_ZM, KL_ZL, KL_BO, KL_BD, KL_BC, KL_BFS, KL_BG, KL_BMS, KL_ZG, KL_BMD, KL_BFD, KL_BML,
	KU_ZS, KU_ZM, KU_ZL, KU_BO, KU_BD, KU_BC, KU_BFS, KU_BG, KU_BMS, KU_ZG, KU_BMD, KU_BFD, KU_BML,
	vl_ZS, vl_ZM, vl_ZL, vl_BO, vl_BD, vl_BC, vl_BFS, vl_BG, vl_BMS, vl_ZG, vl_BMD, vl_BFD, vl_BML,
	ht_ZS, ht_ZM, ht_ZL, ht_BO, ht_BD, ht_BC, ht_BFS, ht_BG, ht_BMS, ht_ZG, ht_BMD, ht_BFD, ht_BML,
	mum_ZM_T15, mum_ZS_T15, mum_BFS_T15, mum_ZL_T15, mum_BO_T15, mum_ZG_T15, mum_BFD_T15,
	mum_BD_T15, mum_BC_T15, mum_BG_T15, mum_BMS_T15, mum_PB_T15, mum_BMD_T15, mum_BML_T15,
	mum_BB_T15, EDL_BMS, p_DLBMS, FDGDL_BMS, E_BFD, EDL_BFD, FDM_BFF, FDG_BFF, FDGDL_BFF,
	E_BMD, E_ZM, E_ZS, E_BFS, EDL_BFS, EDR_ZS, EDR_ZM, E_ZL, EDR_ZL, E_BMS, E_BG, EDL_ZM,
	E_BO, EDL_BO, EDR_BO, E_BD, EDL_BD, EDR_BD, E_BC, EDL_BG, E_ZG, EDR_ZG, EDL_BMD,
	E_BML, EDL_BML, mO_BML, mD_BML,	mO_PB, mO_BO, mO_BD, mO_BB, mO_BFS, mO_BG, mO_BMS, 
	mO_BC, mO_BMD, mO_BFD, mD_BO, mD_BD, mD_BC, mD_BB, mD_BFS, mD_BG, mD_BMS, mD_BMD, mD_BFD,
	mFC_max_CEP, mFC_max_BFS, mFC_max_BG, mFC_max_BMS, 
	mFC_a_CEP, mFC_a_BFS, mFC_a_BG, mFC_a_BMS, q_BFS, KLP_BMS, KUP_BMS,
	adjust_feed_CEP, KLP_CEP, KUP_CEP, mum_CEP_T15,	BFF_low, BFF_sat, BFFthresh,
	FDG_ZM, FDM_ZM, FDG_ZS, FDM_ZS, FDGDR_ZS, FDGDR_ZM, FDG_ZL, FDGDR_ZL,
	FDG_BFS, FDGDL_BFS, FDG_BO, FDGDL_BO, FDGDR_BO, FDL_benth, KLP_ZG, KUP_ZG, 
	FDG_BD, FDGDL_BD, FDGDR_BD, FDG_ZG, FDGDR_ZG, FDM_ZG, FDGDL_BMD, FDGDL_ZG,
	FDG_BC, FDM_BMS, FDG_BMS, FDM_BFS, FDM_ZL, FDM_PB, FDM_BO, FDGDL_ZM, FDM_BML, FDG_BML,
	FDM_BD, FDM_BC, FDM_BB, FDM_BG, FDG_BG, FDGDL_BG, FDM_BMD, FDG_BMD, FDGDL_BML,
	FDG_BFD, FDGDL_BFD, FDM_BFD, EDL_ZG, KL_CEP, KU_CEP,
	BFS_low, BFS_sat, BFSthresh, BFD_low, BFD_sat, BFDthresh, BD_sat, BDthresh, BD_low, 
	BFF_low, BFF_sat, BFFthresh, p_PBwc, p_BBben, p_PBben, p_BBfish,
	lognorm_mu, lognorm_sigma, roc_wgt, ref_chl,
	recover_span, recover_trigger, recover_subseq,
	Kthresh1, Kthresh2, KHTD, KHTI, mStarve, Kthreshm, 
	KDEP_Pelfish, KDEP_Demfish, KDEP_fishery, 
	EDR_BFS, FDGDR_BFS, EDR_BFF, EDR_BFD, EDR_BML, EDR_BMS, EDR_BMD, EDR_BG,
	FDGDR_BFF, FDGDR_BFD, FDGDR_BML, FDGDR_BMS, FDGDR_BMD, FDGDR_BG,
	r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15, 
	FFDDR, FDR_DL, FDON_D, FDGDL_FDS, FDR_DC, EDL_BC, EDR_BC, FDGDL_BC, FDGDR_BC,
	R_0_T15, R_D_T15, X_RS, Q10, RelTol, Dmax, Enviro_turb, Flux_tol,
	k_w, k_PN, k_DON, k_DL, k_IS, K_TUR_DEP, K_addepth, K_conc, K_nit_T15, k_wetdry,
	KI_avail, KIOP_min, KIOP_shift, X_ON, X_CN, X_CHLN, X_SiN, X_FeN,
	K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR, K_TUR, 	
	XPB_DL, XPB_DR, XBB_DL, XBB_DR, EDL_ZS, EDL_ZL, FDL_wc, FDGDL_ZS, FDGDL_ZL,
	EDL_CEP, EDL_PWN, EDR_CEP, EDR_PWN, FDGDL_PWN, FDGDL_CEP, FDGDR_PWN, FDGDR_CEP,
	k_PB, k_BB, EDL_PB, EDR_PB, EDL_BB, EDR_BB, BBdamp, BBthresh,
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad,  
	C_CEP_T15, KDEP_CEP, vl_CEP, ht_CEP, rec_sigma, rec_m, k_trans,
	E_CEP, FDM_CEP, FDG_CEP, FRC_SHD, FDL_top, FRC_PIN, 
	q_BMS, q_BG, Bmaxdepth, Bmindepth, q_FC_CEP, q_FC_BMD, q_FC_BFD,
	k_refDL, k_refDR, k_refsDL, hO_BFF, KO2_BFF, KO2LIM_BFF, mD_BFF, KDEP_BFF,
	BFF_CLEAR, C_BFF_T15, mum_BFF_T15, KL_BFF, KU_BFF, vl_BFF,
	ht_BFF, E_BFF, EDL_BFF, mum_PWN_T15, mum_BFF_T15, C_BFF_T15, C_PWN_T15, 
	KDEP_PWN, KL_PWN, KU_PWN, vl_PWN, ht_PWN, E_PWN, FDM_PWN, FDG_PWN;

extern double  mum_PL, mum_PS, mum_MA, mum_SG, mum_PB, KI_PL, KI_PS, KI_MA, KI_SG, mum_BMD,
	mum_ZM, mum_ZS, mum_BFS, mum_ZL, mum_BO, mum_BD, mum_BC, mum_BG, mum_BMS, mum_BML, KI_DF,
	mum_PWN, mum_BB, mum_CEP, mum_ZG, mum_BFD, mL_CEP, C_CEP, C_BMD, C_BML, C_BFF, mum_BFF,
	C_ZM, C_ZS, C_BFS, C_ZL, C_BO, C_BC, C_BD, C_BG, C_BMS, C_ZG, C_BFD, C_PWN, mum_DF, C_DF,
	E_DF, C_jCEP, mum_jCEP, C_jPWN, mum_jPWN, mS_MA, mS_SG, mO_BFF, KI_MB, mum_MB, 
	r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D, mS_MA;

/* Flags and switches */
extern int  flagresp, flagkdrop, flagBOlim, flagBDlim, flagBGlim, flagBFlim,
	gen_nut_case;

/****************************************************************************
Tracking values for one step per day animals that impact on multi-dt per day groups
*/
double RecycledNHglobal, wcFlux2global, wcFlux3global, wcFlux2aglobal, wcFlux3aglobal,
	wcFlux4global, smFlux2global, epiFlux2global, BGgrazePSsedGlobal, BGgrazePLsedGlobal,
	BGgrazeDFsedGlobal, BFSdeadglobal, BFFdeadglobal, BFDdeadglobal, MAdeadglobal,
	SGdeadglobal, wcFishingGlobal, epiFishingGlobal;
/********************************************************************************/

/****************************************************************************************
Prototypes for routines called from seecom that are elsewhere
*/

/* General ecological subroutine prototypes */

double Light_Lim(int light_case, double amt_irr, double KI_sp, double opt_irr);
double Nutrient_Lim(int nut_case, int micro_case, double amt_din, double amt_si, double amt_fe,
					double KN_sp, double KS_sp, double KF_sp);
double Oxygen(int O2_case, double oxy, double lethal, double lim, double mD_sp);

void Avail(int aerob_case, double sp, double Depth, double *avail_sp);
