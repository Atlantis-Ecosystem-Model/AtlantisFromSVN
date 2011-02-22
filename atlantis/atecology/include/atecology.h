/**
 *   \file atecology.h
 *   \brief atecology.h is a header file for the ecology module
 *	 \ingroup atEcology
 *	 \author Beth Fulton
 *
 *   CSIRO Marine Laboratories,  2004
 *
 *   <b>Revisions:</b>
 *
 *   8/8/2004 Created mseecom.h from the seecom.h file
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
 *
 *				02-02-2010 Bec Gorton
 *				Removed the TotVert array - no longer needed.
 *
 *				03-02-2010 Bec Gorton
 *				Changes to a number of function prototypes to reflect the passing around of local copies
 *				of tracer and flux values rather than using a global value stored in atEcologyModule.
 *
 *				26-02-2010 Bec Gorton
 *				Moved the function prototypes from the atbiolUtil.h file into here and deleted the atbiolUtil.h file
 *				Moved the prototypes that were in the atNutrient.h header into here as well. atNutrient.h has been deleted.
 *
 *				26-02-2010 Bec Gorton
 *				Got rid of the atEcologyModule structure. All variables that were references in that structure
 *				are now in the BoxLayerValues structure which is used to store information relevant to the current layer.
 *				The only excecption are the linkage arrays and these are now defined in this file.
 */

#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <atEcologyLib.h>


/**********************************************************************************
 Variables defined in main routine area
 */
extern int verbose; /** \var If true then detailed debugging information is written to the log file */

/******************************************************************************
 Modelling variables for control of processes within the model
 */

/* Migration arrays */

extern int ***MigrateAway, ***MigrateBack;
extern FPTYPE ****Migration, ****MigIOBox, ****MigrateIO, **MIGrecruit;

/* Recruitment Arrays */
extern int **initDATES, *Spawn_Now, *Age_Now, *StartDay, *StartDayOld, *EndDay, *EndDayOld, *Wrap, *WrapOld, *readytospawn, *RecruitPeriod, *RecruitPeriodOld,
		*shiftVERTON;

extern int **recover_help, **starve_vert, **nSTOCK;

/* Population arrays */
extern FPTYPE *****boxVERTpopratio, ****readinpopratio, ****AGEnewden, ****newden, ***init_stock_struct_prop, ***AGE_stock_struct_prop, ***recVERTpopratio,
		***initVERTinfo, ***prop_mig, ***num_recruits, ***num_recruits_old, ***KMIG, ***BEDchange, ***Vchange, ***pSTOCK, **sumSTOCK, **Tchange, **roc,
		**spSTOCKprop, *sizeMinMax, **stock_prop, **recSTOCK, **totden, **recruit_vdistrib, **tempdistrib, **totrecruit, **VERTembryo, **VERTembryoOld,
		**KDENR, **VERTabund_check, **Schange, **tot_yoy, *adults_spawning, *tot_SSB, *recover_help_set, *BED_scale, **PREYinfo, **GRAZEinfo, **EATINGinfo,
		**FEEDinfo;


extern int   maxMortChange;
extern int ***numMortChanges;

extern FPTYPE *****LinearMortChange;

extern FPTYPE ****distrib_VERTICAL;

extern int *Fluxflag; /* Flag vector for diagonostic tracers, 1=yes, 0=no */
extern int *Tolflag; /* Flag vector for tolerance checking variables, 1=yes, 0=no*/
extern int *Bioflag; /* Flag vector for flag_id checking variables, 1=yes, 0=no*/
extern int *Activeflag; /* Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
extern int *DiagFluxflag; /* Diagnostics - Flag vector for diagonostic tracers, 1=yes, 0=no */
extern int *DiagTolflag; /* Diagnostics - Flag vector for tolerance checking variables, 1=yes, 0=no*/
extern int *DiagBioflag; /* Diagnostics - Flag vector for flag_id checking variables, 1=yes, 0=no*/
extern int *DiagActiveflag; /* Diagnostics - Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/

extern char **Varname;
extern char **DiagVarname;

extern int   maxMortChange;
extern int ***numMortChanges;

extern FPTYPE *****LinearMortChange;

extern FPTYPE ***VERTinfo, ***shiftVERT, *TotVERT, *Box_degradedi;

extern FPTYPE *KMIGa_INVERTi, *regIDi;

extern char *pFCPIN, *pFCWHT, *pFCWHS, *Box_degraded, *regids;

extern FPTYPE Susp_Sed, cell_depth, DRdepth, O2depth, newO2depth, current_layer_sed, Turbatn_contribs, Irrig_contribs, H2Otemp, Bact_stim, current_depth,
		area_reef, area_flat, area_canyon, area_box, area_soft, eddy_strength;

extern FPTYPE tot_model_area, Enviro_turb, BioirrigEnh, BioturbEnh;

extern int numwcvar, numepivar, numdiagvar, numfstatvar, first_year, idum, maxspage;

/* Flags and switches */
extern int flagtrecruitdistrib, flagresp, flagkdrop, flagbactstim, flagchangepop, REEFchange_max_num, FLATchange_max_num, SOFTchange_max_num, readin_popratio;

/********************************************************************************
 Model  Parameters
 */

extern FPTYPE *FDM;
extern int Tchange_max_num, Schange_max_num, BEDchange_max_num, Vchange_max_num;

FPTYPE Fben_den, FDL_wc, MB_wc, FDL_benth, FDL_fish, FDL_top, p_linePIN, p_netPIN, p_trawlPIN, p_mtrawlPIN, p_lineWHT, p_BBfish, p_BBben, p_PBwc, p_PBben,
		recover_span, recover_trigger, recover_subseq, lognorm_mu, p_lineWHS, lognorm_sigma, roc_wgt, ref_chl, Kthresh1, Kthresh2, KHTD, KHTI, mStarve,
		Kthreshm, r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15, FFDDR, FDR_DL, FDON_D, FDR_DC, KST_fish, KST_shark, KST_bird, KST_mammal, Ktmp_fish,
		Ktmp_shark, Ktmp_bird, Ktmp_mammal, R_0_T15, R_D_T15, Dmax, X_RS, X_ON, X_CN, X_CHLN, X_SiN, X_FeN, k_w_depth, k_w_cdepth, k_w_deep, k_w_shallow, k_PN,
		k_DON, k_DL, k_IS, K_TUR_DEP, k_SED, K_addepth, K_conc, K_nit_T15, k_wetdry, KI_avail, KIOP_min, KIOP_shift, K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR,
		K_TUR, Q10, RelTol, rec_sigma, rec_m, Flux_tol, k_migslow, XPB_DL, XPB_DR, XBB_DL, XBB_DR, k_PB, k_BB, FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad,
		k_roc_food, k_refDL, k_refDR, k_refsDL;

extern FPTYPE r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D;

extern FPTYPE *vertTchange_multi, *vertSchange_multi, *Box_degradedi;

/* Flags and switches */
extern int flagresp, flagkdrop;

/****************************************************************************
 Tracking values for one step per day animals that impact on multi-dt per day groups
 */
extern FPTYPE RecycledNHglobal, wcFlux2global, wcFlux3global, wcFlux2aglobal, wcFlux3aglobal, wcFlux4global, smFlux2global, epiFlux2global, wcFishingGlobal,
		epiFishingGlobal;
/****/
extern FPTYPE predayt;
extern FPTYPE sporosity;
extern FPTYPE surf_stress; /* stress on bottom */
extern FPTYPE wcLayerThick, smLayerThick; /* depth of wc and sm layer */

/**
 * Indices of specific functional groups - these just make things faster - it means we don't need to go searching for
 * particular groups.
 */
//extern int pelagicBactIndex;
//extern int SedBactIndex;
//extern int LabDetIndex;
//extern int RefDetIndex;
//extern int CarrionIndex;

extern int ***DIET_check;

/*
 *
 */
extern FPTYPE ****spPreyAvail; /** Information about prey availbility for predators. Calculated once at the start of the model and then used in Eat() */


/**
 * Linkage arrays - use to store results of calls to other models.
 */


/*
 * The additional mortality values that are used when atlantis links to other models such as EwE
 */
extern FPTYPE ****linkageWCMortality;
extern FPTYPE ****linkageSEDMortality;
extern FPTYPE ***linkageEPIMortality;

/* The additional detritus flux values that are used to change the atlantis detritus biomass values
 * when Atlantis links with other models such as EwE
 */

extern FPTYPE ***linkageWCDetritusFlux;
extern FPTYPE ***linkageSEDDetritusFlux;

/**************************************************************************
 Function prototypes
 */

/* For setup */
void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);
int Read_Biology_Parameters(MSEBoxModel *bm, char *filename);
int Read_Biology_Stock_Parameters(MSEBoxModel *bm, char *filename);

/*  For main biology code and daily migration code */

void Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp);
void Check_Gape(MSEBoxModel *bm, FILE *llogfp);

void Sediment_Box(MSEBoxModel *bm, FPTYPE dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp);
void Water_Column_Box(MSEBoxModel *bm, FPTYPE dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp);
void Epibenthic_Box(MSEBoxModel *bm, FPTYPE dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp);

void Calculate_Catch(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, FPTYPE SN, FPTYPE RN, FPTYPE NUMS, FPTYPE propSediment, FPTYPE propWater);

FPTYPE Get_Species_Area_Hab(MSEBoxModel *bm, int guild, int cohot);

/* Vertebrate prototypes */
void Set_VERTinfo(MSEBoxModel *bm, FPTYPE *localWCTracers, FILE *llogfp);
void Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz, FPTYPE *localWCTracers, FILE *llogfp);
void Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, FPTYPE **cover_info, FPTYPE cdepth, FILE *llogfp);
//FPTYPE Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id, FPTYPE PB_DL, FPTYPE PB_DR, FPTYPE BB_DL, FPTYPE BB_DR,
//		FPTYPE sDLscale, FPTYPE sDRscale, FPTYPE sDCscale, FPTYPE DLsed, FPTYPE DRsed, FPTYPE DCsed, FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo,
//		FPTYPE ***spSPinfo, FPTYPE *localSEDTracers);

FPTYPE Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id, BoxLayerValues *boxLayerInfo,
		FPTYPE DLsed, FPTYPE DRsed, FPTYPE DCsed, FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo,
		FPTYPE ***spSPinfo);



/* Invertebrate proptypes */
void Init_Invert_Properties(MSEBoxModel *bm);
void Invertebrate_Reproduction(MSEBoxModel *bm, FPTYPE *localWCTracers, FILE *llogfp);
void Invert_Activities(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, FPTYPE SP, FPTYPE E_SP, FPTYPE EDL_SP, FPTYPE EDR_SP, FPTYPE bact_DL,
		FPTYPE bact_DR, FPTYPE sedbact_DL, FPTYPE sedbact_DR, FPTYPE PB_scale, FPTYPE BB_scale, FPTYPE mL_other, FPTYPE FDL_SP, FPTYPE DL, FPTYPE DR,
		FPTYPE DLsed, FPTYPE DRsed, FPTYPE **spGRAZEinfo);

void Calculate_PelagicBact_Scale(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo);
void Calculate_SedBact_Scale(MSEBoxModel *bm, int processType, BoxLayerValues *boxLayerInfo);
FPTYPE calculateBBScale(MSEBoxModel *bm, FILE *llogfp, int guild, BoxLayerValues *boxLayerInfo);

/* Error checking */
void Call_Diagnostics(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int level_id, FILE *llogfp, int qnancall);
void Max_Flux_Check(MSEBoxModel *bm, int callerid, int *fluxsp, int *fluxid, int *fluxpool, int *fluxn, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux, FILE *llogfp);

void Print_Flux(MSEBoxModel *bm, int level_id, FPTYPE ***spSPinfo, int qnancheck_id, FPTYPE wcFlux, FPTYPE wcFlux1, FPTYPE wcFlux2, FPTYPE wcFlux3,
		FPTYPE wcFlux4, FPTYPE smFlux, FPTYPE epiFlux, FPTYPE TotFlux, FPTYPE FishingFlux, FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux,
		FILE *llogfp);
void Print_Eat_Diagnostics(MSEBoxModel *bm, FILE *llogfp, int guild, int processType, int diagType);

void Output_Diet_Check(MSEBoxModel *bm, FILE *llogfp);

/* Record output prototypes */
void Open_Ecology_Output_Files(MSEBoxModel *bm);
void Close_Ecology_Output_Files(MSEBoxModel *bm);

/* Biophysics */
FPTYPE Oxygen(int O2_case, FPTYPE oxy, FPTYPE lethal, FPTYPE lim, FPTYPE mD_sp);
void Avail(int aerob_case, FPTYPE sp, FPTYPE Depth, FPTYPE *avail_sp);
void Temperature_At_Depth(MSEBoxModel *bm, Box *pBox, FPTYPE dayt, int numwclayer, FPTYPE cdepth, int clayer, FPTYPE midpoint, int flagmodel,
		FPTYPE *ansH2Otemp, FILE *llogfp);
void Irrig_and_Turb(MSEBoxModel *bm, FPTYPE *Irrig, FPTYPE *Turb);
void Box_Light_Process(MSEBoxModel *bm, Box *pBox, FILE *llogfp);
void Box_O2_Depth_Process(MSEBoxModel *bm, Box *pBox);

/* General ecological subroutine prototypes */
void Calculate_Box_Biomass(MSEBoxModel *bm, FILE *llogfp, int ij, int nreg, int isInitPops);
void Parameter_Q10(MSEBoxModel *bm, Box *pBox, FPTYPE dayt, int numwclayer, FPTYPE cdepth, int clayer, FPTYPE midpoint, int flagmodel, FILE *llogfp);
void Partition_Grazed_Fish(MSEBoxModel *bm, int guildcase, int chrt, FPTYPE SC, FPTYPE availfish, FPTYPE grazedfish, FPTYPE ***SP, FILE *llogfp);

void Calculate_Sediment_Prey_Avail(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, FPTYPE KDEP_sp,
		FPTYPE **spPREYinfo, FPTYPE *avail_BB);

void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case, int macro_producer, FPTYPE sp, FPTYPE DIN, FPTYPE NH,
		FPTYPE NO, FPTYPE Si, FPTYPE Fe, FPTYPE IRR, FPTYPE E_sp, FPTYPE mL_other, FPTYPE SPmax, FPTYPE area_hab);

void Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, FPTYPE SC, FPTYPE *availfish, FPTYPE ***SP);

void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int cohort, FPTYPE sp, FPTYPE C_sp, FPTYPE mum_sp, FPTYPE KL_sp, FPTYPE KU_sp, FPTYPE vl_sp,
		FPTYPE ht_sp, FPTYPE E1_sp, FPTYPE E2_sp, FPTYPE EDL_sp, FPTYPE EDR_sp, int sp_feed_while_spawn, int sp_spawn_now, FPTYPE chrt_mat,
		FPTYPE **spPREYinfo, FPTYPE **spGRAZEinfo);

/* Functions associated with building and freeing the tracer arrays */
void Tracer_Array_Free(MSEBoxModel *bm);
void Epi_Tracer_Array_Free(MSEBoxModel *bm);
void Build_TrName_NameList(MSEBoxModel *bm);
void Build_Diagnostic_NameList(MSEBoxModel *bm);
void Build_EPI_NameList(MSEBoxModel *bm);

/* The biological process and change of equation function declarations */
int Invert_Consumers_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Phytoplankton_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Dinoflag_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

int Pelagic_Bacteria_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

int Sediment_Bacterica_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Epibenthic_Invert_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Sediment_Epi_Other_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

int Labile_Detritus_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Refractory_Detritus_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Carrion_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

/*
 * The nutrient process functions.
 */
void Detrital_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo);
void Refractory_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, BoxLayerValues *boxLayerInfo);
void Labile_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, BoxLayerValues *boxLayerInfo);
void Carrion_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, BoxLayerValues *boxLayerInfo);

void Ammonium_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo);
void Nitrate_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo);
void Micronutrient_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index,  BoxLayerValues *boxLayerInfo);
void DON_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index,  BoxLayerValues *boxLayerInfo);
void Oxygen_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index,  BoxLayerValues *boxLayerInfo);
void Dissolved_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index,  BoxLayerValues *boxLayerInfo);

/* Functions related to larval dispersion */
int Larval_Dispersal(MSEBoxModel *bm, int sp, FILE *llogfp);

void 	Setup_Linear_Mortality_Indicies(MSEBoxModel *bm) ;
void 	Setup_Size_Change_Indicies(MSEBoxModel *bm) ;
