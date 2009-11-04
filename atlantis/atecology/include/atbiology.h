/**
 *   atbiology.h is a header file of ecological module in south east Study
 *
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories
 *   2004
 *
 *   Revisions: 8/8/2004 Created msebiol.h from the sebiol.h file
 *
 *				21/8/2004 Cut back so only the biologically relevant arrays remain
 *
 *				21/9/2004 Created atbiology.h from msebiol.h. And renamed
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
 *              30/9/2004 Added Prawns and extra trophic link parameters for exiting
 *				groups so they match the generic diet matrix (see comments
 *				in atprocess.c)
 *
 *              3/10/2004 Added index names for the additional biological groups
 *				(other filter feeders, megazoobenthos, estuarine demersal fish,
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
 *				    Also removed juvenileCEP as now handled explicitly via cephalopod
 *					aging and migration
 *
 *				9/4/2005 Added parameters needed for new generalised form of invertebrate
 *				   equations (using Invert_Activities())
 *
 *				13/7/2005 Added readkeyprm_darray_checked() and extended readValue()
 *					so that knows what data is expected so that can check on readin
 *					for obvious parameter errors
 *
 *				16/04/2008 Bec Gorton
 * 				Removed the tracers from this file and moved them into atTracer.h
 *
 *				18/05/2008 Bec Gorton
 *				Changed the Name char array from 30 to 50 to fix issues with tracer names over writing
 *				each other.
 *
 *				02/03/2009 Bec Gorton
 *				Changed the structure of the header files in the ecology library. The atecologylib.h header
 *				file now contains the functions that are used outside the ecology library. This header contains the
 *				variables that are global within the ecology library. These will be moved into the atEcologyModule.
 *
 *				14-04-2009 Bec Gorton
 *				Removed the predayt variable.
 *
 *				22-04-2009 Bec Gorton
 *				Got rid of the Name structure as it was just contained a string.
 *
 *				06-07-2009 Bec Gorton
 *				Moved the paramstrings and cohortParamStrings into the atlantisUtil lib.
 *
 *				17-07-2009 Bec Gorton
 *				Moved the k_pattern and k_patches variables into the harvest module.
 *
 */

#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

/**************************************************************************************
Local Modelling variables
*/
//typedef struct
//{
//    char  name[50];
//}  Name;

char **Varname;
char **DiagVarname;
//char **paramStrings;
//char **cohortParamStrings;

FPTYPE   sporosity;
FPTYPE   surf_stress;   /* stress on bottom */
FPTYPE   wcLayerThick, smLayerThick;  /* depth of wc and sm layer */



/************************************************************************
 Modelling variables for control of processes within the model
*/

FPTYPE Susp_Sed, tot_model_area,
	DRdepth, O2depth, newO2depth, Enviro_turb, current_layer_sed, eddy_strength,
	BioirrigEnh, BioturbEnh, Turbatn_contribs, Irrig_contribs, cell_depth,
	H2Otemp, Bact_stim,	current_depth, area_reef, area_flat,
	area_canyon, area_box, area_soft;

int numwcvar, numepivar, numdiagvar, numfstatvar, first_year, idum, maxspage;

/* defining sizes for arrays for preference and fish distribution parameters*/
int BEDchange_max_num, Tchange_max_num, Schange_max_num, Vchange_max_num;
/**************************************************************************
Model  Parameters
*/
FPTYPE
	Fben_den, FDL_wc,
	MB_wc, mL_DF_T15, KN_BB,
	FDL_benth,
	mS_MA_T15, mS_SG_T15,
	p_linePIN, p_netPIN, p_trawlPIN, p_mtrawlPIN, p_lineWHT, p_BBfish, p_BBben, p_PBwc, p_PBben,
	recover_span, recover_trigger, recover_subseq, lognorm_mu, KLP_tuna, p_lineWHS,
	lognorm_sigma, roc_wgt, ref_chl, Kthresh1, Kthresh2, KHTD, KHTI, KLP_otherfish, KLP_whale,
	KLP_fish, KLP_shark, KLP_bird, KLP_mammal, KLP_baleen, KLP_deepfish, KUP_mesopelag,
	KUP_fish, KUP_shark, KUP_bird, KUP_mammal, KUP_baleen, KUP_deepfish, KUP_whale, KUP_otherfish,
	mStarve, Kthreshm, mL_CEP_T15, mQ_CEP_T15, FDL_top, FDL_fish, mL_jCEP_T15, mQ_jCEP_T15,
	KDEP_Pelfish, KDEP_Demfish, KDEP_fishery,
	r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15,
	FFDDR, FDR_DL, FDON_D, FDR_DC,
	KST_fish, KST_shark, KST_bird, KST_mammal,
	Ktmp_fish, Ktmp_shark, Ktmp_bird, Ktmp_mammal,
	R_0_T15, R_D_T15, Dmax, X_RS, X_ON, X_CN, X_CHLN, X_SiN, X_FeN,
	k_w_depth, k_w_cdepth, k_w_deep, k_w_shallow, k_PN, k_DON, k_DL, k_IS, K_TUR_DEP, k_SED,
	K_addepth, K_conc, K_nit_T15, k_wetdry,	KI_avail, KIOP_min, KIOP_shift,
	K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR, K_TUR,
	Q10, RelTol, rec_sigma, rec_m, Flux_tol, k_migslow,
	XPB_DL, XPB_DR, XBB_DL, XBB_DR,
	k_PB, k_BB,
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad, BBdamp, BBthresh, KLP_BMS, KUP_BMS,
	adjust_feed_CEP, KLP_CEP, KUP_CEP, KLP_ZG, KUP_ZG, KL_CEP, KU_CEP, E_CEP,
	Bmaxdepth, Bmindepth, k_roc_food,
	q_FC_CEP, q_FC_BMD, q_FC_BFD, k_refDL, k_refDR, k_refsDL,
	hO_BFF, hO_BFF, KO2_BFF, KO2LIM_BFF,
	BFF_CLEAR, KL_BFF, KU_BFF, E_BFF, EDL_BFF,
	mL_BFF_T15, mL_PWN_T15, mQ_BFF_T15, mQ_PWN_T15, KL_PWN, KU_PWN, E_PWN, mL_jPWN_T15,  mQ_jPWN_T15, mQ_BG_T15;


/* Parameters after Q10 adjustments */
FPTYPE  KI_PL, KI_PS, KI_MA, KI_SG, KI_DF,
	 r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D,r_DL,
	mL_MB;


/* Flags and switches */
int	flagtrecruitdistrib, flagresp, flagkdrop, flagbactstim,
	flagchangepop, REEFchange_max_num, FLATchange_max_num,
	SOFTchange_max_num, readin_popratio;

/* defining pointers to arrays for preference and fish distribution
- the names given are the same as the parameter
names in the parameter file but with an i on the end.*/

extern FPTYPE *Box_degradedi;


/****************************************************************************
Tracking values for one step per day animals that impact on multi-dt per day groups
*/
FPTYPE RecycledNHglobal, wcFlux2global, wcFlux3global, wcFlux2aglobal, wcFlux3aglobal,
	wcFlux4global, smFlux2global, epiFlux2global, wcFishingGlobal, epiFishingGlobal;


void allocateEcologyStruct(MSEBoxModel *bm);
void freeEcologyStruct(MSEBoxModel *bm);
void allocateEcologyStruct(MSEBoxModel *bm);
void freeEcologyStruct(MSEBoxModel *bm);
