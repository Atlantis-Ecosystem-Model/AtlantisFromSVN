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
 *				14-04-3009 Bec Gorton
 *				Removed the predayt variable.
 *
 *				01-03-2010 Bec Gorton
 *				Added function prototypes for the larval dispersion code.
 *
 *				19-06-2012 Beth Fulton
 *				Made temp_coefftA a species specific parameter not a global
 */

#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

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

double   sporosity;
double   surf_stress;   /* stress on bottom */
double   wcLayerThick, smLayerThick;  /* depth of wc and sm layer */

extern int **spMinMax, **recover_help, **starve_vert, **Inv_Spawn_Now, **Inv_Age_Now,
	***MigrateAway, ***MigrateBack, **nSTOCK, **initDATES, **DIET_check,
	*COVERid, *MIGRATEid, *shiftVERTON, *Spawn_Now,
	*Age_Now, *StartDay, *StartDayOld, *EndDay, *EndDayOld, *Wrap, *WrapOld, *epiPREYid,
	*readytospawn, *RecruitPeriod, *RecruitPeriodOld, *spPREYid, *MOVEid, *spAGE_PREYid,
	*epiSPnid2guild, *cover2guild, *SGcohortid;

extern int **InvertMOVEID;

extern double	*****boxVERTpopratio, ****distribVERT_VERTICAL, ****readinpopratio,
	****Migration, ****MigIOBox, ****MigrateIO, ****AGEnewden, ****currentden, ****newden,
	 ***init_stock_struct_prop, ***AGE_stock_struct_prop,
	***recVERTpopratio, ***tempINVpopratio, ***VERTinfo, ***shiftVERT, ***distribINVERT_VERTICAL,
	***initVERTinfo, ***prop_mig, ***INVpopratio, ***num_recruits, ***num_recruits_old, ***KMIGa_i,
	***BEDchange, ***Vchange, ***pSTOCK, **sumSTOCK, **Tchange, **roc, **spSTOCKprop,
	**VERTfoodAnim, **VERTfoodPlant, *sizeMinMax, **stock_prop, **recSTOCK,
	**leftden, **totden, **preyamt, **boxden, **recruit_vdistrib, **tempdistrib, **VERTfoodDead,
	**totrecruit, **VERTembryo, **VERTembryoOld, **KDENR, **VERTabund_check, **Schange, **tot_yoy,
	**MIGrecruit, **totprop_mig, **pHchange, *adults_spawning, *tot_SSB,
	*recover_help_set, *BED_scale, *totroc, *totboxden, *ratioA, *IndSpawn,
	*PREYinfo, *GRAZEinfo, *EATINGinfo, *FEEDinfo, *TotVERT, *sp_amt, *tot_new_mat;

extern double ****distrib_VERTICAL;

extern int   maxMortChange;
extern int ***numMortChanges;

extern double *****LinearMortChange;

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
	H2Otemp, Bact_stim,	current_depth, area_reef, area_flat,
	area_canyon, area_box, area_soft, current_SALT, current_PH;

int numwcvar, numepivar, numdiagvar, numfstatvar, first_year, idum, maxspage;

/* defining sizes for arrays for preference and fish distribution parameters*/
int BEDchange_max_num, Tchange_max_num, Schange_max_num, Vchange_max_num, pHchange_max_num;
/**************************************************************************
Model  Parameters
*/

double
	KIRR_BD, KIRR_BC, KIRR_BO, KTUR_BC, KTUR_BD, KTUR_BMS, KTUR_BG, KTUR_BMD, KTUR_BML,
	Fben_den, FDL_wc,
	MB_wc, mL_DF_T15, KN_BB,
	FDL_benth,
	mS_MA_T15, mS_SG_T15,
	p_linePIN, p_netPIN, p_trawlPIN, p_mtrawlPIN, p_lineWHT, p_BBfish, p_BBben, p_PBwc, p_PBben,
	recover_span, recover_trigger, recover_subseq, lognorm_mu, KLP_tuna, p_lineWHS,
	lognorm_sigma, roc_wgt, ref_chl, Kthresh1, Kthresh2, KHTD, KHTI, KLP_otherfish, KLP_whale,
	KLP_fish, KLP_shark, KLP_bird, KLP_mammal, KLP_baleen, KLP_deepfish, KUP_mesopelag,
	KUP_fish, KUP_shark, KUP_bird, KUP_mammal, KUP_baleen, KUP_deepfish, KUP_whale, KUP_otherfish,
	Kthreshm, mL_CEP_T15, mQ_CEP_T15, FDL_top, FDL_fish, FDL_SG_roots, FDL_SG_leaves, mL_jCEP_T15, mQ_jCEP_T15,
	KDEP_Pelfish, KDEP_Demfish, KDEP_fishery,
	r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15,
	FFDDR, FDR_DL, FDON_D, FDR_DC,
	KST_fish, KST_shark, KST_bird, KST_mammal,
	Ktmp_fish, Ktmp_shark, Ktmp_bird, Ktmp_mammal,
	R_0_T15, R_D_T15, Dmax, X_RS, X_ON, X_CN, X_CHLN, X_SiN, X_FeN,
	k_w_depth, k_w_cdepth, k_w_deep, k_w_shallow, k_PN, k_DON, k_DL, k_IS, K_TUR_DEP,k_SED,
	K_addepth, K_conc, K_nit_T15, k_wetdry,	KI_avail, KIOP_min, KIOP_shift,
	K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR, K_TUR, k_trans,
	Q10, RelTol, rec_sigma, rec_m, Flux_tol, k_migslow,
	XPB_DL, XPB_DR, XBB_DL, XBB_DR,
	k_PB, k_BB,
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad, BBdamp, BBthresh, KLP_BMS, KUP_BMS,
	adjust_feed_CEP, KLP_CEP, KUP_CEP, KLP_ZG, KUP_ZG, KL_CEP, KU_CEP, E_CEP,
	k_pattern, k_patches, Bmaxdepth, Bmindepth, k_roc_food,
	q_FC_CEP, q_FC_BMD, q_FC_BFD, k_refDL, k_refDR, k_refsDL,
	hO_BFF, KO2_BFF, KO2LIM_BFF,
	BFF_CLEAR, KL_BFF, KU_BFF, E_BFF, EDL_BFF,
	mL_BFF_T15, mL_PWN_T15, mQ_BFF_T15, mQ_PWN_T15, KL_PWN, KU_PWN, E_PWN, mL_jPWN_T15,  mQ_jPWN_T15, mQ_BG_T15,
	temp_coefftB, temp_coefftC, temp_exp;


/* Parameters after Q10 adjustments */
double  KI_PL, KI_PS, KI_MA, KI_SG, KI_DF,
	 r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D,
	mL_MB;


/* Flags and switches */
int	flagtrecruitdistrib, flagresp, flagkdrop, flagbactstim,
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
void  AdapDiffMethod(MSEBoxModel *bm, int flagModel, double tsz, int maxdeep, int totaldeep, int nz, FILE *llogfp);

void  BioActive(MSEBoxModel *bm, FILE *llogfp);
void  BioProcess(MSEBoxModel *bm, Box *pBox, double dt, FILE *llogfp);
void  Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp);
void  Check_Gape(MSEBoxModel *bm, FILE *llogfp);

void  Irrig_and_Turb(MSEBoxModel *bm, double *Irrig, double *Turb);
void  LightProcess(MSEBoxModel *bm, Box *pBox, FILE *llogfp);
void  O2DepthProcess( MSEBoxModel *bm, Box *pBox );

void  SedimentBox(MSEBoxModel *bm,  int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp);
void  WaterColumnBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp);
void  EpibenthicBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp);

void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, int maxdeep, int totaldeep,
        int nz, double tracerValue, double *dead, double *globalDead, double divideValue, double multValue);
void setFStat(MSEBoxModel *bm, double *FstatPool, int fgIndex);
double getAreaHab(MSEBoxModel *bm, int guild, int cohot);

/* Vertebrate prototypes */
void  Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double *availcatch, double ***SP, FILE *llogfp);
void  Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, double SN, double RN, double *vl, double *ht);
void  Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp);
void  Fish_respiration(MSEBoxModel *bm, int guildcase, double SN, double RN, double Dens, double *respire);
void  Invertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep,
                               int totaldeep, int nz, FILE *llogfp);

void  Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz,
                             FILE *llogfp);

void  Partition_grazed_catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double availcatch,
							 double grazedcatch, double ***SP, FILE *llogfp);
void  Partition_wgt(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp);
void  Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp);
void  Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp);
void  UpdateMortEsts(MSEBoxModel *bm, double dtsz, FILE *llogfp);
void  UpdateMdt(MSEBoxModel *bm, double dtsz, FILE *llogfp);
void  Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp);
void  Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, double **cover_info,
							   double cdepth, FILE *llogfp);
void  Vert_mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens,
					double Wgt, double *mort, double *waste, FILE *llogfp);

double Nutrient_Lim(MSEBoxModel *bm, int nut_case, int micro_case, double amt_din, double amt_si, double amt_fe,
					double KN_sp, double KS_sp, double KF_sp);

/* Record output prototypes */
void  writeMort(FILE *fid, MSEBoxModel *bm);
void  writeSpecificMort(FILE *fid, MSEBoxModel *bm);
void  writeSpecificPredMort(FILE *fid, MSEBoxModel *bm);
void  writeMortPerPred(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
void  writeSSB(FILE *fid, MSEBoxModel *bm);
void  Write_VirginBiom(MSEBoxModel *bm);
void  writeVBioms(FILE *fid, MSEBoxModel *bm);
void  writeVBiomsReg(FILE *fid, MSEBoxModel *bm);
void  writeYOY(FILE *fid, MSEBoxModel *bm);
void  Write_AgeBiomass(FILE *fid, MSEBoxModel *bm);
void  Write_MacrophyteBiomass(FILE *fid, MSEBoxModel *bm);
void  Write_AvgTcorr(FILE *fid, MSEBoxModel *bm);

/* Output files */
FILE * initMortEstFile(MSEBoxModel *bm);
FILE * initSpecificMortEstFile(MSEBoxModel *bm);
FILE * initSpecificPredMortEstFile(MSEBoxModel *bm);
FILE * initMortPerPredEstFile(MSEBoxModel *bm);
FILE * initVBiomFile(MSEBoxModel *bm);
FILE * initVBiomFileReg(MSEBoxModel *bm);
FILE * initYOYFile(MSEBoxModel *bm);
FILE * initSSBFile(MSEBoxModel *bm);
FILE * Init_MacrophyteBiom_File(MSEBoxModel *bm);
FILE * Init_AgeBiom_File(MSEBoxModel *bm);
FILE * Init_AvgTcorr_File(MSEBoxModel *bm);

void allocateEcologyStruct(MSEBoxModel *bm);
void freeEcologyStruct(MSEBoxModel *bm);

void InitTcorr(MSEBoxModel *bm);

/* Functions related to larval dispersion */
int Ecology_Read_Larval_Matrix(MSEBoxModel *bm);
int Larval_Dispersal(MSEBoxModel *bm, int sp, FILE *llogfp);
