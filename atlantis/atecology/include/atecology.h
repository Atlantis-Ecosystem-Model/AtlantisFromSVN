/**
 * \defgroup atecology atecology
 *
 * The ecology module of Atlantis
 *
 *
 */


/**
 *   \brief atecology.h is a header file for the ecology module
 *	\ingroup atecology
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
 *				   equations (using Invert_Activities()). Removed the "global" FPTYPEs no
 *                 longer needed as using Global arrays now.
 *
 *				16/04/2008 Bec Gorton
 *					Removed the tracers from this file and moved them into atTracer.h
 *
 * 				18/02/2009
 * 					Changed the varname and DiagVarname arrays to string.
 *
 *				12-06-2009 Bec Gorton
 *				Added the calculateBBScale function.
 */

#include <atTracer.h>
#include <atlantisMem.h>

#include <atlantisboxmodel.h>
#include <atecologyModule.h>
#include <atlantisutil.h>
#include <atecologylib.h>
#include <atbiolUtil.h>
/**********************************************************************************
Variables defined in main routine area
*/
extern int  verbose;	/** \var If true then detailed debugging information is written to the log file */

/******************************************************************************
Modelling variables for control of processes within the model
*/

extern int  **recover_help, **starve_vert,
	***MigrateAway, ***MigrateBack, **nSTOCK, **initDATES,
	*COVERid, *MIGRATEid, *shiftVERTON, *Spawn_Now,
	*Age_Now, *StartDay, *StartDayOld, *EndDay, *EndDayOld, *Wrap, *WrapOld,
	*readytospawn, *RecruitPeriod, *RecruitPeriodOld;

extern FPTYPE	*****boxVERTpopratio, ****distribVERT_VERTICAL, ****readinpopratio,
	****Migration, ****MigIOBox, ****MigrateIO, ****AGEnewden, ****currentden, ****newden,
	 ***init_stock_struct_prop, ***AGE_stock_struct_prop,
	***recVERTpopratio, ***VERTinfo, ***shiftVERT,
	***initVERTinfo, ***prop_mig, ***num_recruits, ***num_recruits_old, ***KMIGa_i,
	***BEDchange, ***Vchange, ***pSTOCK, **sumSTOCK, **Tchange, **roc, **spSTOCKprop,
	*sizeMinMax, **stock_prop, **recSTOCK,
	**leftden, **totden, **preyamt, **boxden, **recruit_vdistrib, **tempdistrib,
	**totrecruit, **VERTembryo, **VERTembryoOld, **KDENR, **VERTabund_check, **Schange, **tot_yoy,
	**MIGrecruit, **totprop_mig, *adults_spawning, *tot_SSB,
	*recover_help_set, *BED_scale, *totroc, *totboxden, *ratioA, *IndSpawn,
	**PREYinfo, **GRAZEinfo, **EATINGinfo, **FEEDinfo, *TotVERT, *sp_amt, *tot_new_mat,
	**VERTfoodAnim, **VERTfoodPlant,**VERTfoodDead;

extern FPTYPE ****distrib_VERTICAL;

extern FPTYPE  *Ylocal, /*Pointer to initial variables of the mixed cells */
	*DYlocal;/*Pointer to end variables of the mixed cells */

extern int     *Fluxflag;  /* Flag vector for diagonostic tracers, 1=yes, 0=no */
extern int     *Tolflag; /* Flag vector for tolerance checking variables, 1=yes, 0=no*/
extern int     *Bioflag; /* Flag vector for flag_id checking variables, 1=yes, 0=no*/
extern int     *Activeflag; /* Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
extern int     *DiagFluxflag;  /* Diagnostics - Flag vector for diagonostic tracers, 1=yes, 0=no */
extern int     *DiagTolflag; /* Diagnostics - Flag vector for tolerance checking variables, 1=yes, 0=no*/
extern int     *DiagBioflag; /* Diagnostics - Flag vector for flag_id checking variables, 1=yes, 0=no*/
extern int     *DiagActiveflag; /* Diagnostics - Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/

extern  FPTYPE   sporosity, surf_stress;
extern  FPTYPE   wcLayerThick, smLayerThick;

extern char **Varname;
extern char **DiagVarname;

extern FPTYPE ***VERTinfo, ***shiftVERT, ***BEDchange,
	***Vchange, ***pSTOCK, ***prop_mig,
	**recruit_vdistrib, **tempdistrib, **VERTfoodDead, **roc, **Schange, **totprop_mig,
	***num_recruits, ***num_recruits_old, **recruit_vdistrib, **Tchange, **KDENR,
	 **VERTembryo, **VERTembryoOld, **totrecruit, **recSTOCK,
	*ratioA, *recover_help_set, *recover_help_set, **PREYinfo, **GRAZEinfo,
	**EATINGinfo, **FEEDinfo,*TotVERT, *IndSpawn, *BED_scale, *Box_degradedi, *sp_amt, **VERTabund_check,
	**tot_yoy;


extern FPTYPE *KMIGa_INVERTi, *pFCPINi, *pFCWHTi, *pFCWHSi, *regIDi;


extern char
	*pFCPIN, *pFCWHT, *pFCWHS, *Box_degraded, *regids;

extern int **recover_help,
	*shiftVERTON, *Spawn_Now, *Age_Now, *StartDay, *StartDayOld, *RecruitPeriodOld,
	*EndDay, *EndDayOld, *Wrap, *WrapOld, *readytospawn, *RecruitPeriod;
	/**spAGE_PREYid*/;

extern FPTYPE Susp_Sed, FPSlarvae, FVSlarvae, FDSlarvae, cell_depth,
	DRdepth, O2depth, newO2depth, current_layer_sed, Turbatn_contribs, Irrig_contribs,
	H2Otemp, Bact_stim, current_depth, area_reef, area_flat,
	area_canyon, area_box, area_soft, eddy_strength;

extern FPTYPE Susp_Sed, tot_model_area,
	DRdepth, O2depth, newO2depth, Enviro_turb, current_layer_sed, eddy_strength,
	BioirrigEnh, BioturbEnh, Turbatn_contribs, Irrig_contribs, cell_depth,
	H2Otemp, Bact_stim,	current_depth, area_reef, area_flat,
	area_canyon, area_box, area_soft;

extern int numwcvar, numepivar, numdiagvar, numfstatvar, first_year, idum, maxspage;

/* Flags and switches */
extern int	flagtrecruitdistrib, flagresp, flagkdrop, flagbactstim,
	flagchangepop, REEFchange_max_num, FLATchange_max_num,
	SOFTchange_max_num, readin_popratio;
/********************************************************************************
Model  Parameters
*/

extern FPTYPE *FDM;
extern int Tchange_max_num, Schange_max_num, BEDchange_max_num, Vchange_max_num;

extern FPTYPE
	MB_wc, KN_BB,
	Fben_den,
	/*KIRR_BD, KIRR_BC, KIRR_BO, KTUR_BC, KTUR_BD, KTUR_BMS, KTUR_BG, KTUR_BMD, KTUR_BML,*/
	mS_MA_T15, mS_SG_T15,
	p_DLBMS, E_BFD, EDL_BFD,
	mFC_max_CEP, mFC_max_BFS, mFC_max_BG, mFC_max_BMS,
	mFC_a_CEP, mFC_a_BFS, mFC_a_BG, mFC_a_BMS, q_BFS, KLP_BMS, KUP_BMS,
	adjust_feed_CEP, KLP_CEP, KUP_CEP,
	FDGDR_ZL,
	FDL_benth, KLP_ZG, KUP_ZG,
	EDL_ZG, KL_CEP, KU_CEP,
	p_PBwc, p_BBben, p_PBben, p_BBfish,
	lognorm_mu, lognorm_sigma, roc_wgt, ref_chl,
	recover_span, recover_trigger, recover_subseq,
	Kthresh1, Kthresh2, KHTD, KHTI, mStarve, Kthreshm,
	KDEP_Pelfish, KDEP_Demfish, KDEP_fishery,
	r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15,
	FFDDR, FDR_DL, FDON_D, FDR_DC, EDR_BC,
	R_0_T15, R_D_T15, X_RS, Q10, RelTol, Dmax, Enviro_turb, Flux_tol,
	k_w, k_PN, k_DON, k_DL, k_IS, K_TUR_DEP, K_addepth, K_conc, K_nit_T15, k_wetdry,
	KI_avail, KIOP_min, KIOP_shift, X_ON, X_CN, X_CHLN, X_SiN, X_FeN,
	K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR, K_TUR,
	XPB_DL, XPB_DR, XBB_DL, XBB_DR, FDL_wc,
	k_PB, k_BB, BBdamp, BBthresh,
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad,
	C_CEP_T15, rec_sigma, rec_m, k_trans,
	E_CEP, FRC_SHD, FDL_top, FRC_PIN,
	q_BMS, q_BG, Bmaxdepth, Bmindepth, q_FC_CEP, q_FC_BMD, q_FC_BFD,
	k_refDL, k_refDR, k_refsDL, hO_BFF,
	BFF_CLEAR, KL_BFF, KU_BFF, E_BFF, EDL_BFF, KL_PWN, KU_PWN,  E_PWN;

extern FPTYPE
	/*KIRR_BD, KIRR_BC, KIRR_BO, KTUR_BC, KTUR_BD, KTUR_BMS, KTUR_BG, KTUR_BMD, KTUR_BML,*/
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
	k_w_depth, k_w_cdepth, k_w_deep, k_w_shallow, k_PN, k_DON, k_DL, k_IS, K_TUR_DEP,
	K_addepth, K_conc, K_nit_T15, k_wetdry,	KI_avail, KIOP_min, KIOP_shift,
	K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR, K_TUR, k_trans,
	Q10, RelTol, rec_sigma, rec_m, Flux_tol, k_migslow,
	XPB_DL, XPB_DR, XBB_DL, XBB_DR,
	k_PB, k_BB,
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad, BBdamp, BBthresh, KLP_BMS, KUP_BMS,
	adjust_feed_CEP, KLP_CEP, KUP_CEP, KLP_ZG, KUP_ZG, KL_CEP, KU_CEP, E_CEP,
	k_pattern, k_patches, Bmaxdepth, Bmindepth, k_roc_food,
	q_FC_CEP, q_FC_BMD, q_FC_BFD, k_refDL, k_refDR, k_refsDL,
	hO_BFF, hO_BFF, KO2_BFF, KO2LIM_BFF,
	BFF_CLEAR, KL_BFF, KU_BFF, E_BFF, EDL_BFF,
	mL_BFF_T15, mL_PWN_T15, mQ_BFF_T15, mQ_PWN_T15, KL_PWN, KU_PWN, E_PWN, mL_jPWN_T15,  mQ_jPWN_T15, mQ_BG_T15;

extern FPTYPE  r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D;

extern FPTYPE

*Tchange_periodi, *Tchange_multi, *Tchange_starti, *vertTchange_multi,
*Schange_periodi, *Schange_multi, *Schange_starti, *vertSchange_multi,
*REEFchange_starti, *REEFchange_periodi,
*REEFchange_multi, *FLATchange_starti, *FLATchange_periodi, *FLATchange_multi,
*SOFTchange_periodi, *SOFTchange_multi, *SOFTchange_starti,
*Box_degradedi, *regIDi;

/* Flags and switches */
extern int  flagresp, flagkdrop;

/****************************************************************************
Tracking values for one step per day animals that impact on multi-dt per day groups
*/
extern FPTYPE RecycledNHglobal, wcFlux2global, wcFlux3global, wcFlux2aglobal, wcFlux3aglobal,
	wcFlux4global, smFlux2global, epiFlux2global, wcFishingGlobal, epiFishingGlobal;
/********************************************************************************/
extern FPTYPE   predayt;
extern FPTYPE   sporosity;
extern FPTYPE   surf_stress;   /* stress on bottom */
extern FPTYPE   wcLayerThick, smLayerThick;  /* depth of wc and sm layer */

/**************************************************************************
  Function prototypes
*/

/* For setup */
FPTYPE  readValue(int localecotest, int non_reg, FILE *infile, int entry_type, char *valueName);
int     readModelBioParameter(MSEBoxModel *bm, char *filename);
//int		trIndex(TracerInfo *tinfo, int n, char* name);

void  FreeBiolParamArrays(MSEBoxModel *bm);
void  free_ReadinPopratio(MSEBoxModel *bm, FILE *llogfp);
void  getExtraIndex(MSEBoxModel *bm);
void  getInvertIndex(MSEBoxModel *bm);
void  getVertIndex(MSEBoxModel *bm);
//void  initBiology(MSEBoxModel *bm, FILE *llogfp);
void  InitialiseArrays(MSEBoxModel *bm);
void  InitMortEst(MSEBoxModel *bm, FILE *llogfp);
void  Load_PopRatio(MSEBoxModel *bm, FILE *llogfp);
void  Read_PopRatio(MSEBoxModel *bm, char *filename, FILE *llogfp);
void  setActiveFlag(MSEBoxModel *bm, FILE *llogfp);
void  setBiologyIDMatches(MSEBoxModel *bm);
void  setDiagnosticIndex(MSEBoxModel* pbm, FILE *llogfp);
void  setEpibenIndex(MSEBoxModel *pbm, FILE *llogfp);
void  setFisheriesStatIndex(MSEBoxModel* pbm, FILE *llogfp);
void  setTracerIndex(MSEBoxModel *pbm, FILE *llogfp);

/*  For main biology code and daily migration code */
void  AdapDiffMethod(MSEBoxModel *bm, int flagModel, FPTYPE tsz, int maxdeep, int totaldeep, int nz, FILE *llogfp);

void  BioActive(MSEBoxModel *bm, FILE *llogfp);
void  BioProcess(MSEBoxModel *bm, Box *pBox, FPTYPE dt, FILE *llogfp);
void  Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp);
void  Check_Gape(MSEBoxModel *bm, FILE *llogfp);

void  Irrig_and_Turb(MSEBoxModel *bm, FPTYPE *Irrig, FPTYPE *Turb);
void  LightProcess(MSEBoxModel *bm, Box *pBox, FILE *llogfp);
void  O2DepthProcess( MSEBoxModel *bm, Box *pBox );

void  SedimentBox(MSEBoxModel *bm,  int maxdeep, int totaldeep, int nz, FPTYPE dtsz, FILE *llogfp);
void  WaterColumnBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz, FPTYPE dtsz, FILE *llogfp);
void  EpibenthicBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz, FPTYPE dtsz, FILE *llogfp);

void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, int maxdeep, int totaldeep,
        int nz, FPTYPE tracerValue, FPTYPE divideValue, FPTYPE multValue);
void setFStat(MSEBoxModel *bm, FPTYPE *FstatPool, int fgIndex);
FPTYPE getAreaHab(MSEBoxModel *bm, int guild, int cohot);

/* Vertebrate prototypes */
void  Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, FPTYPE SN, FPTYPE *availcatch, FPTYPE ***SP, FILE *llogfp);
void  Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, FPTYPE SN, FPTYPE RN, FPTYPE *vl, FPTYPE *ht);
void  Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, FPTYPE *remnant, FILE *llogfp);
void  Fish_respiration(MSEBoxModel *bm, int guildcase, FPTYPE SN, FPTYPE RN, FPTYPE Dens, FPTYPE *respire);
void  Invertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep,
                               int totaldeep, int nz, FILE *llogfp);

void  Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz,
                             FILE *llogfp);

void  Partition_grazed_catch(MSEBoxModel *bm, int guildcase, int chrt, FPTYPE SN, FPTYPE availcatch,
							 FPTYPE grazedcatch, FPTYPE ***SP, FILE *llogfp);
void  Partition_wgt(int sp, FPTYPE pR_SP, FPTYPE SN, FPTYPE RN, FPTYPE *FRC_sp, FILE *llogfp);


void  Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp);
void  Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FPTYPE ***SPinfo, FILE *llogfp);
void  Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FPTYPE ***SPinfo, FILE *llogfp);
void  Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, FPTYPE **cover_info,
							   FPTYPE cdepth, FILE *llogfp);
void  Vert_mortality(MSEBoxModel *bm, int guildcase, int chrt, FPTYPE SN, FPTYPE Biom, FPTYPE Dens,
					FPTYPE Wgt, FPTYPE *mort, FPTYPE *waste, FILE *llogfp);


void calculatePelagicBactScale(MSEBoxModel *bm);
void calculateSedBactScale(MSEBoxModel *bm, int processType);
FPTYPE calculateBBScale(MSEBoxModel *bm, FILE *llogfp, int guild);

/* Biological prototypes */
FPTYPE Spawn(int species, FPTYPE KSPA_SP, FPTYPE FSP_SP, FPTYPE SN, FPTYPE RN, FPTYPE FSPB_SP, FILE *llogfp);

//void    Annual_biology(MSEBoxModel *bm, FPTYPE t, FPTYPE dt, FILE *llogfp);
void    Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, FPTYPE SC, FPTYPE *availfish, FPTYPE ***SP);
void	Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id,
						  FPTYPE PB_DL, FPTYPE PB_DR, FPTYPE BB_DL, FPTYPE BB_DR,
						  FPTYPE sDLscale, FPTYPE sDRscale, FPTYPE sDCscale,
						  FPTYPE DLsed, FPTYPE DRsed, FPTYPE DCsed, FPTYPE *totSP,
						  FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo, FPTYPE ***spSPinfo);

void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int cohort, FPTYPE sp,
         FPTYPE C_sp, FPTYPE mum_sp, FPTYPE KL_sp, FPTYPE KU_sp,
         FPTYPE vl_sp, FPTYPE ht_sp, FPTYPE E1_sp, FPTYPE E2_sp, FPTYPE EDL_sp,
         FPTYPE EDR_sp, int sp_feed_while_spawn, int sp_spawn_now,
         FPTYPE chrt_mat, FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo);

void Invert_Activities(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, FPTYPE SP, FPTYPE E_SP,
					   FPTYPE EDL_SP, FPTYPE EDR_SP, FPTYPE bact_DL, FPTYPE bact_DR,
					   FPTYPE sedbact_DL, FPTYPE sedbact_DR, FPTYPE PB_scale, FPTYPE BB_scale,
					   FPTYPE mL_other, FPTYPE FDL_SP,
					   FPTYPE DL, FPTYPE DR, FPTYPE DLsed, FPTYPE DRsed,
					   FPTYPE **spGRAZEinfo);

void	OutputMortEst(MSEBoxModel *bm, FILE *llogfp);
void	OutputMortPerPredEst(MSEBoxModel *bm, FILE *llogfp);
void    OutputDietCheck(MSEBoxModel *bm, FILE *llogfp);

void	ParameterQ10(MSEBoxModel *bm, Box *pBox, FPTYPE dayt, int numwclayer, FPTYPE cdepth,
				   int clayer, FPTYPE midpoint, int flagmodel, FILE *llogfp);
void    Partition_grazed_fish(MSEBoxModel *bm, int guildcase, int chrt, FPTYPE SC, FPTYPE availfish,
							  FPTYPE grazedfish, FPTYPE ***SP, FILE *llogfp);

void Prey_Avail(MSEBoxModel *bm, FILE *llogfp, int guild, FPTYPE KDEP_sp, FPTYPE sDLscale, FPTYPE sDRscale, FPTYPE sDCscale,
                FPTYPE **spPREYinfo, FPTYPE *avail_BB);

void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case,
                        int macro_producer, FPTYPE sp, FPTYPE DIN, FPTYPE NH, FPTYPE NO,
                        FPTYPE Si, FPTYPE Fe, FPTYPE IRR, FPTYPE E_sp,
                        FPTYPE mL_other, FPTYPE SPmax, FPTYPE area_hab);

void    TemperatureAtDepth(MSEBoxModel *bm, Box *pBox, FPTYPE dayt, int numwclayer, FPTYPE cdepth,
			int clayer, FPTYPE midpoint, int flagmodel, FPTYPE *ansH2Otemp, FILE *llogfp);
//void	TotalAbundance(MSEBoxModel *bm, FPTYPE dt, int call_type, FILE *llogfp);

//void	Update_Aged_Cohorts(MSEBoxModel *bm, FILE *llogfp);
//void	Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void    Vertebrate_Activities(MSEBoxModel *bm, FILE *llogfp, int guildcase, FPTYPE SC, FPTYPE RC,
						   FPTYPE NUMS, int predcase, int chrt, FPTYPE E1_sp,
						   FPTYPE E2_sp, FPTYPE E3_sp, FPTYPE E4_sp, FPTYPE KDEP_sp,
						   FPTYPE PB_scale, FPTYPE BB_scale, FPTYPE bact_DL, FPTYPE bact_DR,
						   FPTYPE sedbact_DL, FPTYPE sedbact_DR,
						   FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo, FPTYPE ***spSPinfo,
						   FPTYPE *Growth, FPTYPE *GrazeLive, FPTYPE *FRCsp, FPTYPE *Tot_sp,
						   FPTYPE *Mort, FPTYPE *ReleaseNH, FPTYPE *ProdnDL, FPTYPE *ProdnDR);

/* Error checking */
void	Call_Diagnostics(MSEBoxModel *bm, int level_id, FILE *llogfp, int qnancall);
void 	MaxFluxCheck(MSEBoxModel *bm, double ***spSPinfo, int callerid, int *fluxsp, int *fluxid,
		int *fluxpool, int *fluxn, FILE *llogfp)
;

void	PrintFlux(MSEBoxModel *bm, int level_id, double ***spSPinfo, int qnancheck_id, double wcFlux, double wcFlux1,
			   double wcFlux2, double wcFlux3, double wcFlux4, double smFlux, double epiFlux,
			   double TotFlux, double FishingFlux, FILE *llogfp);
void printEatDiagnostics(MSEBoxModel *bm, FILE *llogfp, int guild, int processType, int diagType);

/* Record output prototypes */
void  writeMort(FILE *fid, MSEBoxModel *bm);
void  writeMortPerPred(FILE *fid, MSEBoxModel *bm);
void  writeSSB(FILE *fid, MSEBoxModel *bm);
void  Write_VirginBiom(MSEBoxModel *bm);
void  writeVBioms(FILE *fid, MSEBoxModel *bm);
void  writeVBiomsReg(FILE *fid, MSEBoxModel *bm);
void  writeYOY(FILE *fid, MSEBoxModel *bm);

FILE * initDietCheckFile(MSEBoxModel *bm);
void  writeDietCheck(FILE *fid, MSEBoxModel *bm);
/* Output files */

FILE * initMortEstFile(MSEBoxModel *bm);
FILE * initMortPerPredEstFile(MSEBoxModel *bm);
FILE * initVBiomFile(MSEBoxModel *bm);
FILE * initVBiomFileReg(MSEBoxModel *bm);
FILE * initYOYFile(MSEBoxModel *bm);
FILE * initSSBFile(MSEBoxModel *bm);


void allocateEcologyStruct(MSEBoxModel *bm);
void freeEcologyStruct(MSEBoxModel *bm);

/* General ecological subroutine prototypes */


FPTYPE Oxygen(int O2_case, FPTYPE oxy, FPTYPE lethal, FPTYPE lim, FPTYPE mD_sp);
void Avail(int aerob_case, FPTYPE sp, FPTYPE Depth, FPTYPE *avail_sp);




