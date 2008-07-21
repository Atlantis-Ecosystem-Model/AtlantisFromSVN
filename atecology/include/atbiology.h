/*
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
 */

#define	UINT		unsigned int
#define	BOOL		UINT

#include "atecologyModule.h"
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atTracer.h>

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>


/**************************************************************************************
Local Modelling variables
*/
typedef struct
{
    char  name[50];
}  Name;

Name    *Varname;
Name    *DiagVarname;
char **paramStrings;

double   predayt;
double   sporosity;
double   surf_stress;   /* stress on bottom */
double   wcLayerThick, smLayerThick;  /* depth of wc and sm layer */

extern int **spMinMax, **recover_help, **starve_vert, **Inv_Spawn_Now, **Inv_Age_Now,
	***MigrateAway, ***MigrateBack, **nSTOCK, **initDATES, **DIET_check,
	*COVERid, *MIGRATEid, *shiftVERTON, *Spawn_Now,
	*Age_Now, *StartDay, *StartDayOld, *EndDay, *EndDayOld, *Wrap, *WrapOld, *epiPREYid,
	*readytospawn, *RecruitPeriod, *RecruitPeriodOld, *spPREYid, *MOVEid, *spAGE_PREYid,
	*epiSPnid2guild, *cover2guild;

extern int **InvertMOVEID;

extern double	*****boxVERTpopratio, ****distribVERT_VERTICAL, ****readinpopratio,
	****Migration, ****MigIOBox, ****MigrateIO, ****AGEnewden, ****currentden, ****newden,
	***VERTgrow, ***init_stock_struct_prop, ***AGE_stock_struct_prop,
	***recVERTpopratio, ***tempINVpopratio, ***VERTinfo, ***shiftVERT, ***distribINVERT_VERTICAL,
	***initVERTinfo, ***prop_mig, ***INVpopratio, ***num_recruits, ***num_recruits_old, ***KMIGa_i,
	***BEDchange, ***Vchange, ***pSTOCK, **sumSTOCK, **Tchange, **roc, **spSTOCKprop,
	**VERTfoodAnim, **VERTfoodPlant, *sizeMinMax, **VERTgrazeLive, **VERTdead, **stock_prop, **recSTOCK,
	**leftden, **totden, **preyamt, **boxden, **recruit_vdistrib, **tempdistrib, **VERTfoodDead,
	**totrecruit, **VERTembryo, **VERTembryoOld, **KDENR, **VERTabund_check, **Schange, **tot_yoy,
	**MIGrecruit, **totprop_mig, *adults_spawning, *tot_SSB,
	*recover_help_set, *BED_scale, *totroc, *totboxden, *ratioA, *IndSpawn,
	*PREYinfo, *GRAZEinfo, *EATINGinfo, *FEEDinfo, *TotVERT, *sp_amt, *tot_new_mat;

extern double ****distrib_VERTICAL;

extern double  *Ylocal, /*Pointer to initial variables of the mixed cells */
	*DYlocal;/*Pointer to end variables of the mixed cells */

extern int     *Fluxflag;  /* Flag vector for diagonostic tracers, 1=yes, 0=no */
extern int     *Tolflag; /* Flag vector for tolerance checking variables, 1=yes, 0=no*/
extern int     *Bioflag; /* Flag vector for flag_id checking variables, 1=yes, 0=no*/
extern int     *Activeflag; /* Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
extern int     *DiagFluxflag;  /* Diagnostics - Flag vector for diagonostic tracers, 1=yes, 0=no */
extern int     *DiagTolflag; /* Diagnostics - Flag vector for tolerance checking variables, 1=yes, 0=no*/
extern int     *DiagBioflag; /* Diagnostics - Flag vector for flag_id checking variables, 1=yes, 0=no*/
extern int     *DiagActiveflag; /* Diagnostics - Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/


/************************************************************************
 Modelling variables for control of processes within the model
*/

double Susp_Sed, tot_model_area, yoy_cep, yoy_pwn,
	DRdepth, O2depth, newO2depth, Enviro_turb, current_layer_sed, eddy_strength,
	BioirrigEnh, BioturbEnh, Turbatn_contribs, Irrig_contribs, cell_depth,
	H2Otemp, Bact_stim,	current_depth, sec_in_tsz, area_reef, area_flat,
	area_canyon, area_box, area_soft;

int numwcvar, numepivar, numdiagvar, numfstatvar, first_year, idum, maxspage;

/* defining sizes for arrays for preference and fish distribution parameters*/
int BEDchange_max_num, Tchange_max_num, Schange_max_num, Vchange_max_num;
/**************************************************************************
Model  Parameters
*/

double mum_PL_T15, mum_PS_T15, mum_MA_T15, mum_SG_T15, mum_MB_T15, mL_MB_T15, KF_PL, KF_PS,
	KS_PL, MAmax, SGmax, BDmax, BOmax, BGmax, KI_MB_T15, KN_MB, KS_MB, KLYS_MB, KS_PS, KF_MB,
	KI_PL_T15, KI_PS_T15, KI_MA_T15, KI_SG_T15, KN_PL, KN_PS, KN_MA, KN_SG, KN_BB, KF_DF, KLYS_DF,
	KLYS_PL, KLYS_PS, KO2_PB, KDL_PB, KDR_PB, KO2_BO, KO2LIM_BO, KO2_BMS, KO2LIM_BMS, KI_DF_T15,
	KO2_BD, KO2LIM_BD, KO2_BC, KO2LIM_BC, KO2_BFS, KO2LIM_BFS, KO2_BG, KO2LIM_BG, mum_DF_T15,
	KO2_BMD, KO2LIM_BMD, KO2_BFD, KO2LIM_BFD, KO2_BML, KO2LIM_BML, MBmax, BFSmax, BFFmax, KN_DF,
	KDEP_BO, KDEP_BD, KDEP_BC, KDEP_BFS, KDEP_BG, KDEP_BMS, KDEP_BMD, KDEP_BFD, KDEP_BML, KS_DF,
	KIRR_BD, KIRR_BC, KIRR_BO, KTUR_BC, KTUR_BD, KTUR_BMS, KTUR_BG, KTUR_BMD, KTUR_BML,
	mum_ZM_T15, mum_ZS_T15, mum_BFS_T15, mum_ZL_T15, mum_BO_T15, mum_BFD_T15, BFDmax,
	mum_BD_T15, mum_BC_T15, mum_BG_T15, mum_BMS_T15, mum_PB_T15, mum_BMD_T15, mum_BML_T15,
	mum_BB_T15, mum_ZG_T15, EDL_BMS, FDGDL_BMS, Fben_den, EDL_BMD, FDG_BFF, FDGDL_BFF,
	E_ZM, E_ZS, E_BFS, EDL_BFS, EDR_ZS, EDR_ZM, E_ZL, EDR_ZL, E_BMS, E_BG, EDL_ZM, E_BMD,
	E_BO, EDL_BO, EDR_BO, E_BD, EDL_BD, EDR_BD, E_BC, EDL_BG, E_ZG, EDR_ZG, E_BML, EDL_BML,
	EDL_ZS, EDL_ZL, FDGDL_ZS, FDL_wc, FDGDL_ZL, EDL_CEP, EDL_PWN, EDR_CEP, EDR_PWN,
	FDGDL_PWN, FDGDL_CEP, FDGDR_PWN, FDGDR_CEP, MB_wc, C_DF_T15, E_DF, mL_DF_T15,
	E_BFD, EDL_BFD, EDL_ZG, FDG_ZM, FDM_ZM, FDG_ZS, FDM_ZS, FDGDR_ZS, FDGDR_ZM, FDG_ZL, FDGDR_ZL,
	FDG_BFS, FDGDL_BFS, FDG_BO, FDGDL_BO, FDGDR_BO, FDL_benth, FDG_BD, FDGDL_BD, FDGDR_BD,
	FDG_BC, FDM_BMS, FDG_BMS, FDM_BFS, FDM_ZL, FDM_PB, FDM_BO, FDM_BD, FDGDL_ZM, FDM_BFF,
	FDM_BMD, FDG_BMD, FDGDL_BMD, FDG_BFD, FDGDL_BFD, FDM_BFD, FDGDL_ZG, FDG_BML,
	FDM_BC, FDM_BB, FDM_BG, FDG_BG, FDGDL_BG, FDG_ZG, FDGDR_ZG, FDM_ZG, FDGDL_BML, FDM_BML,
	BD_sat, BDthresh, BD_low, BFS_low, BFS_sat, BFSthresh, BFD_low, BFD_sat, BFDthresh,
	C_BG_T15, C_BMS_T15, C_BMD_T15, C_BFS_T15, C_BFD_T15, C_BML_T15,
	C_ZM_T15, C_ZS_T15, C_ZL_T15, C_BO_T15, C_BD_T15, C_BC_T15, C_ZG_T15, KL_DF, KU_DF,
	KL_ZS, KL_ZM, KL_ZL, KL_BO, KL_BD, KL_BC, KL_BFS, KL_BG, KL_BMS, KL_ZG, KL_BMD, KL_BFD, KL_BML,
	KU_ZS, KU_ZM, KU_ZL, KU_BO, KU_BD, KU_BC, KU_BFS, KU_BG, KU_BMS, KU_ZG, KU_BMD, KU_BFD, KU_BML,
	vl_ZS, vl_ZM, vl_ZL, vl_BO, vl_BD, vl_BC, vl_BFS, vl_BG, vl_BMS, vl_ZG, vl_BMD, vl_BFD, vl_BML,
	ht_ZS, ht_ZM, ht_ZL, ht_BO, ht_BD, ht_BC, ht_BFS, ht_BG, ht_BMS, ht_ZG, ht_BMD, ht_BFD, ht_BML,
	mL_PL_T15, mL_PS_T15, mL_MA_T15, mL_BO_T15, mL_ZG_T15, mL_BML_T15, ht_DF, vl_DF,
	mL_SG_T15, mL_ZM_T15, mL_ZS_T15, mL_ZL_T15, mL_PB_T15, mL_BFD_T15,
	mL_BD_T15, mL_BB_T15, mL_BFS_T15, mL_BG_T15, mL_BMS_T15, mL_BC_T15, mL_BMD_T15,
	mQ_ZM_T15, mQ_ZS_T15, mQ_BFS_T15, mQ_ZL_T15, mQ_BC_T15, mQ_BMS_T15, mQ_ZG_T15, mQ_BML_T15,
	mQ_BMD_T15,  mQ_BD_T15, mQ_BFD_T15, mS_MA_T15, mS_SG_T15, mQ_BO_T15,
	mO_PB, mO_BO, mO_BD, mO_BB, mO_BFS, mO_BG, mO_BMS, mO_BC, mO_BMD, mO_BFD, mO_BML,
	mD_BO, mD_BD, mD_BC, mD_BB, mD_BFS, mD_BG, mD_BMS, mD_BMD, mD_BFD, mD_BML,
	p_linePIN, p_netPIN, p_trawlPIN, p_mtrawlPIN, p_lineWHT, p_BBfish, p_BBben, p_PBwc, p_PBben,
	recover_span, recover_trigger, recover_subseq, lognorm_mu, KLP_tuna, p_lineWHS,
	lognorm_sigma, roc_wgt, ref_chl, Kthresh1, Kthresh2, KHTD, KHTI, KLP_otherfish, KLP_whale,
	KLP_fish, KLP_shark, KLP_bird, KLP_mammal, KLP_baleen, KLP_deepfish, KUP_mesopelag,
	KUP_fish, KUP_shark, KUP_bird, KUP_mammal, KUP_baleen, KUP_deepfish, KUP_whale, KUP_otherfish,
	mStarve, Kthreshm, mL_CEP_T15, mQ_CEP_T15, FDL_top, FDL_fish, mL_jCEP_T15, mQ_jCEP_T15,
	KDEP_Pelfish, KDEP_Demfish, KDEP_fishery, BFF_low, BFF_sat, BFFthresh,
	r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15,
	FFDDR, FDR_DL, FDON_D, FDGDL_FDS, FDR_DC,
	KST_fish, KST_shark, KST_bird, KST_mammal,
	Ktmp_fish, Ktmp_shark, Ktmp_bird, Ktmp_mammal,
	R_0_T15, R_D_T15, Dmax, X_RS, X_ON, X_CN, X_CHLN, X_SiN, X_FeN,
	k_w_depth, k_w_cdepth, k_w_deep, k_w_shallow, k_PN, k_DON, k_DL, k_IS, K_TUR_DEP,
	K_addepth, K_conc, K_nit_T15, k_wetdry,	KI_avail, KIOP_min, KIOP_shift,
	K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR, K_TUR, k_trans,
	Q10, RelTol, rec_sigma, rec_m, Flux_tol, k_migslow,
	XPB_DL, XPB_DR, XBB_DL, XBB_DR,
	EDR_BFS, FDGDR_BFS, EDR_BFF, EDR_BFD, EDR_BML, EDR_BMS, EDR_BMD, EDR_BG,
	FDGDR_BFF, FDGDR_BFD, FDGDR_BML, FDGDR_BMS, FDGDR_BMD, FDGDR_BG,
	k_PB, k_BB, EDL_PB, EDR_PB, EDL_BB, EDR_BB, EDL_BC, EDR_BC, FDGDL_BC, FDGDR_BC,
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad, BBdamp, BBthresh, KLP_BMS, KUP_BMS,
	adjust_feed_CEP, KLP_CEP, KUP_CEP, KLP_ZG, KUP_ZG, KL_CEP, KU_CEP, FDG_CEP, FDM_CEP,
	KDEP_CEP, vl_CEP, ht_CEP, E_CEP, mum_CEP_T15, C_CEP_T15, mum_jCEP_T15, C_jCEP_T15,
	k_pattern, k_patches, Bmaxdepth, Bmindepth, k_roc_food,
	q_FC_CEP, q_FC_BMD, q_FC_BFD, k_refDL, k_refDR, k_refsDL,
	hO_BFF, KO2_BFF, KO2LIM_BFF, mD_BFF, KDEP_BFF, KDEP_PWN, hO_BFF, KO2_BFF, KO2LIM_BFF,
	mD_BFF, KDEP_BFF, BFF_CLEAR, C_BFF_T15, mum_BFF_T15, KL_BFF, KU_BFF, vl_BFF,
	ht_BFF, E_BFF, EDL_BFF, mum_PWN_T15, mum_BFF_T15, C_BFF_T15, C_PWN_T15, C_jPWN_T15,
	mL_BFF_T15, mL_PWN_T15, mQ_BFF_T15, mQ_PWN_T15, KDEP_PWN, KL_PWN, KU_PWN, vl_PWN,
	ht_PWN, E_PWN, FDM_PWN, FDG_PWN, mL_jPWN_T15, mum_jPWN_T15, mQ_jPWN_T15, mQ_BG_T15;

/* Parameters after Q10 adjustments */
double  mum_PL, mum_PS, mum_MA, mum_SG, mum_PB, KI_PL, KI_PS, KI_MA, KI_SG, mum_BMD, mum_DF,
	mum_ZM, mum_ZS, mum_BFS, mum_ZL, mum_BO, mum_BD, mum_BC, mum_BG, mum_BMS, mum_BML, KI_DF,
	mum_BB, mum_CEP, mum_ZG, mum_BFD, mum_BFF, mum_PWN, C_CEP, C_BMD, C_BFF, C_DF,
	C_ZM, C_ZS, C_BFS, C_ZL, C_BO, C_BC, C_BD, C_BG, C_BMS, C_ZG, C_BFD, C_BML, C_PWN,
	mS_MA, mS_SG, _DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D, mS_MA, r_DL,
	mO_BFF, C_jCEP, mum_jCEP, C_jPWN, mum_jPWN, KI_MB, mum_MB, mL_MB;

/* Flags and switches */
int	flagtrecruitdistrib, flagresp, flagkdrop, flagbactstim,
	flagBOlim, flagBDlim, flagBGlim, flagBFlim,
	flagchangepop, REEFchange_max_num, FLATchange_max_num,
	SOFTchange_max_num, gen_nut_case, readin_popratio;

/* defining pointers to arrays for preference and fish distribution
- the names given are the same as the parameter
names in the parameter file but with an i on the end.*/

extern double *Box_degradedi, *Time_Age_PWNi, *Time_Age_CEPi, *Time_Spawn_CEPi, *Time_Spawn_PWNi;


/**************************************************************************
  Function prototypes
*/

/* For setup */
double  readValue(int localecotest, int non_reg, FILE *infile, int entry_type, char *valueName);
int     readModelBioParameter(MSEBoxModel *bm, char *filename);
int		trIndex(TracerInfo *tinfo, int n, char* name);

void  FreeBiolParamArrays(MSEBoxModel *bm);
void  free_ReadinPopratio(MSEBoxModel *bm, FILE *llogfp);
void  getExtraIndex(MSEBoxModel *bm);
void  getInvertIndex(MSEBoxModel *bm);
void  getVertIndex(MSEBoxModel *bm);
void  initBiology(MSEBoxModel *bm, FILE *llogfp);
void  InitialiseArrays(MSEBoxModel *bm);
void  Load_PopRatio(MSEBoxModel *bm, FILE *llogfp);
void  Read_PopRatio(MSEBoxModel *bm, char *filename, FILE *llogfp);
void  setActiveFlag(MSEBoxModel *bm, FILE *llogfp);
void  setBiologyIDMatches(MSEBoxModel *bm);
void  setDiagnosticIndex(MSEBoxModel* pbm, FILE *llogfp);
void  setEpibenIndex(MSEBoxModel *pbm, FILE *llogfp);
void  setFisheriesStatIndex(MSEBoxModel* pbm, FILE *llogfp);
void  setTracerIndex(MSEBoxModel *pbm, FILE *llogfp);

/*  For main biology code and daily migration code */
void  AdapDiffMethod(MSEBoxModel *bm, int FlagModel, int numvar, int diagstartvar, double tsz,
		double *Pool, double *NewPool, int maxdeep, int totaldeep, int nz, FILE *llogfp);
        
void  WaterAdapDiffMethod(MSEBoxModel *bm, double tsz, int maxdeep, int totaldeep, int nz, FILE *llogfp);

void  BioActive(MSEBoxModel *bm, FILE *llogfp);
void  BioProcess(MSEBoxModel *bm, Box *pBox, double dt, FILE *llogfp);
void  Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp);
void  Check_Gape(MSEBoxModel *bm, FILE *llogfp);
void  EpibenthicBox(MSEBoxModel *bm, double *Pool, double *NETFLUX, int maxdeep, int totaldeep,
		int nz, int diagstartvar, double dtsz, FILE *llogfp);
void  Irrig_and_Turb(double *Irrig, double *Turb);
void  LightProcess(MSEBoxModel *bm, Box *pBox, FILE *llogfp);
void  O2DepthProcess( MSEBoxModel *bm, Box *pBox );
void  SedimentBox(MSEBoxModel *bm, double *Pool, double *NETFLUX, int maxdeep, int totaldeep,
		int nz, int diagstartvar, double dtsz, FILE *llogfp);
void  WaterColumnBox(MSEBoxModel *bm, double *Pool, double *NETFLUX, int maxdeep, int totaldeep,
		int nz, int diagstartvar, double dtsz, FILE *llogfp);


void  NewSedimentBox(MSEBoxModel *bm,  int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp);

/* Vertebrate prototypes */
void  Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double *availcatch, double ***SP, FILE *llogfp);
void  Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, double SN, double RN, double *vl, double *ht);
void  Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp);
void  Fish_respiration(MSEBoxModel *bm, int guildcase, double SN, double RN, double Dens, double *respire);
void  Invertebrate_Reproduction(MSEBoxModel *bm, double *Pool, int wclayer, int maxdeep, int totaldeep, int nz, FILE *llogfp);

void Invertebrate_ReproductionNew(MSEBoxModel *bm, int wclayer, int maxdeep, 
                               int totaldeep, int nz, FILE *llogfp);
                               
void NewVertebrate_Reproduction(MSEBoxModel *bm, EcologyModule *em, int wclayer, int maxdeep, int totaldeep, int nz,
                             FILE *llogfp);
                                                            
void  Partition_grazed_catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double availcatch,
							 double grazedcatch, double ***SP, FILE *llogfp);
void  Partition_wgt(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp);
void  Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp);
void  Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp);
void  Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp);
void  Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, double **cover_info,
							   double cdepth, FILE *llogfp);
void  Vertebrate_Reproduction(MSEBoxModel *bm, double *Pool, int wclayer, int maxdeep, int totaldeep, int nz, FILE *llogfp);
void  Vert_mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens,
					double Wgt, double *mort, double *waste, FILE *llogfp);

/* Record output prototypes */
void  writeSSB(FILE *fid, MSEBoxModel *bm);
void  Write_VirginBiom(MSEBoxModel *bm);
void  writeVBioms(FILE *fid, MSEBoxModel *bm);
void  writeVBiomsReg(FILE *fid, MSEBoxModel *bm);
void  writeYOY(FILE *fid, MSEBoxModel *bm);

/* Output files */
FILE * initVBiomFile(MSEBoxModel *bm);
FILE * initVBiomFileReg(MSEBoxModel *bm);
FILE * initYOYFile(MSEBoxModel *bm);
FILE * initSSBFile(MSEBoxModel *bm);

