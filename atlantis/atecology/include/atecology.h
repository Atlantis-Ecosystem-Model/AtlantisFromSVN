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
 *				   equations (using Invert_Activities()). Removed the "global" doubles no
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
 *
 *				20-10-2011 Beth Fulton
 *				Changed VERTembryo to EMBRYO (and brought all into one array rather than
 *				Changed having one for current year and one for previous year).
 *
 *				18-11-2011 Beth Fulton
 *				Moved IndSpawn to global as used in multiple routines now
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
extern double ****Migration, ****MigIOBox, ****MigrateIO, **MIGrecruit;

/* Recruitment Arrays and data structures */
extern int *shiftVERTON;
extern int **recover_help, **starve_vert, **nSTOCK;

/* Population arrays */
extern double /******boxVERTpopratio,*/ ****readinpopratio,
	//****AGEnewden,
	****newden, ***init_stock_struct_prop, ***AGE_stock_struct_prop, ***recVERTpopratio,
		***initVERTinfo, ***prop_mig, ***KMIG, ***BEDchange, ***Vchange, ***pSTOCK,
		**sumSTOCK, **Tchange, **roc, **spSTOCKprop, *sizeMinMax, **stock_prop, **recSTOCK, **totden,
		**recruit_vdistrib, **tempdistrib, **totrecruit, **KDENR, **VERTabund_check, **Schange, **tot_yoy, **PHchange,
		*adults_spawning, *tot_SSB, *recover_help_set, *BED_scale,
		**PREYinfo, **GRAZEinfo, **EATINGinfo, **FEEDinfo;

extern int   maxMortChange;
extern int ***numMortChanges;
extern int **counted;

extern double *IndSpawn;
extern double *****LinearMortChange;

//extern double ****distrib_VERTICAL;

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

extern double *****LinearMortChange;

extern double ***VERTinfo, ***shiftVERT, *TotVERT, *Box_degradedi;

extern double *regIDi;

extern char *pFCPIN, *pFCWHT, *pFCWHS, *Box_degraded, *regids;

extern double Susp_Sed, cell_depth, DRdepth, O2depth, newO2depth, current_layer_sed, Turbatn_contribs, Irrig_contribs,
		H2Otemp, Bact_stim, current_depth, current_SALT, current_PH,
		area_reef, area_flat, area_canyon, area_box, area_soft, eddy_strength;

extern double tot_model_area, Enviro_turb, BioirrigEnh, BioturbEnh;

extern int numwcvar, numepivar, numdiagvar, numfstatvar, first_year, idum;

/* Flags and switches */
extern int flagtrecruitdistrib, flagresp, flagkdrop, flagbactstim, flagchangepop, REEFchange_max_num, FLATchange_max_num, SOFTchange_max_num, readin_popratio;

/********************************************************************************
 Model  Parameters
 */

extern double *FDM;
extern int Tchange_max_num, Schange_max_num, PHchange_max_num, BEDchange_max_num, Vchange_max_num;

double Fben_den, FDL_wc, MB_wc, FDL_benth, FDL_fish, FDL_top, p_linePIN, p_netPIN, p_trawlPIN, p_mtrawlPIN, p_lineWHT, p_BBfish, p_BBben, p_PBwc, p_PBben,
		recover_span, recover_trigger, recover_subseq, lognorm_mu, p_lineWHS, lognorm_sigma, roc_wgt, ref_chl, Kthresh1, Kthresh2, KHTD, KHTI,
		Kthreshm, r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15, FFDDR, FDR_DL, FDON_D, FDR_DC, KST_fish, KST_shark, KST_bird, KST_mammal, Ktmp_fish,
		Ktmp_shark, Ktmp_bird, Ktmp_mammal, R_0_T15, R_D_T15, Dmax, X_RS, X_ON, X_CN, X_CHLN, X_SiN, X_FeN, k_w_depth, k_w_cdepth, k_w_deep, k_w_shallow, k_PN,
		k_DON, k_DL, k_IS, K_TUR_DEP, k_SED, K_addepth, K_conc, K_nit_T15, k_wetdry, KI_avail, KIOP_min, KIOP_shift, K_IRR, K_MAX_IRR, K_MAX_TUR, K_MIN_IRR,
		K_TUR, Q10, RelTol, rec_sigma, rec_m, Flux_tol, k_migslow, XPB_DL, XPB_DR, XBB_DL, XBB_DR, k_PB, k_BB, FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad,
		k_roc_food, k_refDL, k_refDR, k_refsDL;

extern double r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D;

extern double *vertTchange_multi, *vertSchange_multi, *vertPHchange_multi, *Box_degradedi;

/* Flags and switches */
extern int flagresp, flagkdrop;
extern int availfish_id, availcatch_id;

/****************************************************************************
 Tracking values for one step per day animals that impact on multi-dt per day groups
 */
extern double RecycledNHglobal, wcFlux2global, wcFlux3global, wcFlux2aglobal, wcFlux3aglobal, wcFlux4global, smFlux2global, epiFlux2global, wcFishingGlobal,
		epiFishingGlobal;
/****/
extern double predayt;
extern double sporosity;
extern double surf_stress; /* stress on bottom */
extern double wcLayerThick, smLayerThick; /* depth of wc and sm layer */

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
extern double ****spPreyAvail; /** Information about prey availbility for predators. Calculated once at the start of the model and then used in Eat() */


/**
 * Linkage arrays - use to store results of calls to other models.
 */


/*
 * The additional mortality values that are used when atlantis links to other models such as EwE
 */
extern double ****linkageWCMortality;
extern double ****linkageSEDMortality;
extern double ***linkageEPIMortality;

/* The additional detritus flux values that are used to change the atlantis detritus biomass values
 * when Atlantis links with other models such as EwE
 */

extern double ***linkageWCDetritusFlux;
extern double ***linkageSEDDetritusFlux;

/**************************************************************************
 Function prototypes
 */

/* For setup */
void Convert_Biol_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName);
int Read_Biology_Parameters(MSEBoxModel *bm, char *filename);
int Read_Biology_Stock_Parameters(MSEBoxModel *bm, char *filename);

/*  For main biology code and daily migration code */

void Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp);
void Check_Gape(MSEBoxModel *bm, FILE *llogfp);

void Sediment_Box(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp);
void Water_Column_Box(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp);
void Epibenthic_Box(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp);

void Calculate_Catch(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double SN, double RN, double NUMS, double propSediment, double propWater);
void Get_Vertical_Distribution(MSEBoxModel *bm, int ij, int species, int enviro_depend, int day_part, int cohort);

double Get_Species_Area_Hab(MSEBoxModel *bm, int guild, int cohot);

/* Vertebrate prototypes */
void Set_VERTinfo(MSEBoxModel *bm, double *localWCTracers, FILE *llogfp);
void Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, double **cover_info, double cdepth, FILE *llogfp);

double Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id, BoxLayerValues *boxLayerInfo,
		double DLsed, double DRsed, double DCsed, double **spPREYinfo, double **spGRAZEinfo,
		double ***spSPinfo);

/* Invertebrate prototypes */
void Init_Invert_Properties(MSEBoxModel *bm);
void Invert_Activities(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, double SP, double E_SP, double EDL_SP, double EDR_SP, double bact_DL,
		double bact_DR, double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale, double mL_other, double FDL_SP, double DL, double DR,
		double DLsed, double DRsed, double **spGRAZEinfo);

void Calculate_PelagicBact_Scale(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo);
void Calculate_SedBact_Scale(MSEBoxModel *bm, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo);
double calculateBBScale(MSEBoxModel *bm, FILE *llogfp, int guild, BoxLayerValues *boxLayerInfo);

/* Error checking */
void Call_Diagnostics(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int level_id, FILE *llogfp, int qnancall);
void Max_Flux_Check(MSEBoxModel *bm, int callerid, int *fluxsp, int *fluxid, int *fluxpool, int *fluxn, double *localWCFlux, double *localSEDFlux,
		double *localEPIFlux, FILE *llogfp);

void Print_Flux(MSEBoxModel *bm, int level_id, double ***spSPinfo, int qnancheck_id, double wcFlux, double wcFlux1, double wcFlux2, double wcFlux3,
		double wcFlux4, double smFlux, double epiFlux, double TotFlux, double FishingFlux, double *localWCFlux, double *localSEDFlux, double *localEPIFlux,
		FILE *llogfp);
void Print_Eat_Diagnostics(MSEBoxModel *bm, FILE *llogfp, int guild, HABITAT_TYPES habitatType, int diagType);

void Output_Diet_Check(MSEBoxModel *bm, FILE *llogfp);

/* Record output prototypes */
void Open_Ecology_Output_Files(MSEBoxModel *bm);
void Close_Ecology_Output_Files(MSEBoxModel *bm);

/* Biophysics */
double Oxygen(int O2_case, double oxy, double lethal, double lim, double mD_sp);
double Get_Enviro_Scalar(MSEBoxModel *bm, double **Xchange, int Xchange_max_num, int X_may_change, int scale_id, int clayer);

void Avail(int aerob_case, double sp, double Depth, double *avail_sp);
void Properties_At_Depth(MSEBoxModel *bm, Box *pBox, double dayt, int numwclayer, double cdepth, int clayer, double midpoint,
		int flagmodel, FILE *llogfp);
void Irrig_and_Turb(MSEBoxModel *bm, double *Irrig, double *Turb);
void Box_Light_Process(MSEBoxModel *bm, Box *pBox, FILE *llogfp);
void Box_O2_Depth_Process(MSEBoxModel *bm, Box *pBox);

/* General ecological subroutine prototypes */
double Get_pHcorr(MSEBoxModel *bm, int sp, int sensitive_sp, double current_pH);
double Get_Scorr(MSEBoxModel *bm, int sp, int sensitive_sp, double current_salt);
double Get_Tcorr(MSEBoxModel *bm, int sp, double current_temp, double current_corr);

void Apply_Q10_Corrections(MSEBoxModel *bm, double Tcorr);
void Calculate_Box_Biomass(MSEBoxModel *bm, FILE *llogfp, int ij, int nreg, int isInitPops);
void Parameter_Q10(MSEBoxModel *bm, Box *pBox, double dayt, int numwclayer, double cdepth, int clayer, double midpoint, int flagmodel, FILE *llogfp);
void Partition_Grazed_Fish(MSEBoxModel *bm, int guildcase, int chrt, double SC, double availfish, double grazedfish, double ***SP, FILE *llogfp);

void Calculate_Sediment_Prey_Avail(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, double KDEP_sp,
		double **spPREYinfo, double *avail_BB);

void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case, int macro_producer, double sp, double DIN, double NH,
		double NO, double Si, double Fe, double IRR, double pH, double E_sp, double mL_other, double SPmax, double area_hab,
		double *spUptakeNO, double *spUptakeSi, double *spUptakeFe, double *sphN);

void Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SC, double *availfish, double ***SP);

void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int cohort, double sp, double C_sp, double mum_sp, double KL_sp, double KU_sp, double vl_sp,
		double ht_sp, double E1_sp, double E2_sp, double EDL_sp, double EDR_sp, int sp_feed_while_spawn, int sp_spawn_now, double chrt_mat,
		double **spPREYinfo, double **spGRAZEinfo);

/* Functions associated with building and freeing the tracer arrays */
void Tracer_Array_Free(MSEBoxModel *bm);
void Epi_Tracer_Array_Free(MSEBoxModel *bm);
void Build_TrName_NameList(MSEBoxModel *bm);
void Build_Diagnostic_NameList(MSEBoxModel *bm);
void Build_EPI_NameList(MSEBoxModel *bm);

/* The biological process and change of equation function declarations */
int Invert_Consumers_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Phytoplankton_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Dinoflag_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

int Pelagic_Bacteria_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

int Sediment_Bacterica_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Epibenthic_Invert_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Sediment_Epi_Other_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

int Labile_Detritus_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Refractory_Detritus_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);
int Carrion_Process(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int guild, int cohort, BoxLayerValues *boxLayerInfo);

/*
 * The nutrient process functions.
 */
void Detrital_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo);
void Refractory_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo);
void Labile_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo);
void Carrion_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo);

void Ammonium_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo);
void Nitrate_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo);
void Micronutrient_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index,  BoxLayerValues *boxLayerInfo);
void DON_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index,  BoxLayerValues *boxLayerInfo);
void Oxygen_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index,  BoxLayerValues *boxLayerInfo);
void Dissolved_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index,  BoxLayerValues *boxLayerInfo);

/* Functions related to larval dispersion */
int Larval_Dispersal(MSEBoxModel *bm, int sp, FILE *llogfp);

void 	Setup_Linear_Mortality_Indicies(MSEBoxModel *bm) ;
void 	Setup_Size_Change_Indicies(MSEBoxModel *bm) ;
void 	Setup_Change_Indicies(MSEBoxModel *bm, TimeSeries *ts, int index);
double  Get_Biomass_Correction(MSEBoxModel *bm, int sp, HABITAT_TYPES habitatType);


/**
 *   \brief all prototypes associated with reproduction
 *
 */

typedef struct {
	// Queue size
	int num_in_queue;
	int num_in_yr;
	int latest_in_queue; // ID of most recent queue entry

	// Current readiness to spawn
	int readytospawn;
	int recruiting_now;

	// Entries per set of recruits in the water column - so can have a queue like structure
	double *Spawn_Now;
	double *StartDay;
	double *EndDay;
	double *RecruitPeriod; // This used to be an int so this may well cause a difference in results
	double **Larvae; // Numbers of recruits per stock - replaces VERTembryo
	double ***num_recruits;

	double *Age_Now; // So that can have continuous cohorts

} SettlerInfo;

SettlerInfo *EMBRYO;

/**************************************************************************
 Function prototypes
 */

void Check_For_Spawning(MSEBoxModel *bm, FILE *llogfp);
void Init_Aging_Arrays(MSEBoxModel *bm, int species, int stock_id, int maxstock_id, FILE *llogfp);
void Store_Recruitment_Diagnostics(MSEBoxModel *bm, int species, int use_aggregate, FILE *llogfp);

double Get_Proportion_Aging(MSEBoxModel *bm, int species, int cohort, int do_debug, FILE *llogfp);

/* Vertebrate routines */
void Ecology_Find_Embryoes(MSEBoxModel *bm, int species, int stock_id, double plankton, double CHLa, double TotSpawn, int do_debug, FILE *llogfp);
void Ecology_Init_Spawn_Params(MSEBoxModel *bm, int species, int maxstock_id, int wclayer, FILE *llogfp);
void Find_Final_Recruit_Distribtuion(MSEBoxModel *bm, int species, double temprec, double vertdistrib, int wclayer, int stock_id, int do_debug, FILE *llogfp);
void Get_Latest_Additions(MSEBoxModel *bm, int wclayer, int species, int maxstock_id, int stock_id, double lostden_zero, int need_update, int do_debug, FILE *llogfp);
void Update_Aging_Numbers(MSEBoxModel *bm, int species, int cohort, int stock_id, double dennow, double Spawned_Matter, int do_debug, FILE *llogfp);
void Update_Local_dPool(MSEBoxModel *bm, int species, int cohort, double Spawned_Matter, double recruitSPden, double *localWCTracers, int do_debug, FILE *llogfp);
void Update_Migration_Array(MSEBoxModel *bm, int species, int cohort, int maxstock_id, double p_ageup, int do_debug, FILE *llogfp) ;
void Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz, double *localWCTracers, FILE *llogfp);

double Ecology_Age_Structured_Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp);
double Ecology_Do_External_Age_Structured_Spawning(MSEBoxModel *bm, int species, int flagmother, int do_debug, FILE *llogfp);
double Ecology_Do_Internal_Age_Structured_Spawning(MSEBoxModel *bm, int species, int flagmother, int do_debug, FILE *llogfp);
double Ecology_Get_PLankton(MSEBoxModel *bm, double *localWCTracers, FILE *llogfp);
double Get_Enviro_Recruit_Forcing(MSEBoxModel *bm, int species, int do_debug, FILE *llogfp);
double Get_Recruits(MSEBoxModel *bm, int species, int stock_id, double plankton, double TotSpawn, FILE *llogfp);
double Get_Settlers(MSEBoxModel *bm, int species, int wclayer, int stock_id, int do_debug, FILE *llogfp);
double Get_Vertical_Recruit_Position(int species, int wclayer, int maxdeep, int totaldeep);

int Ecology_Sp_Active(MSEBoxModel *bm, int species, FILE *llogfp);
int Get_Cohort_Stage(MSEBoxModel *bm, int guildcase, int cohort);

/* INvertebrate routines */
void Ecology_Find_Invert_Spawn(MSEBoxModel *bm, int species, int spawning_biomass, int stock_id, double plankton, double CHLa, FILE *llogfp);
void Ecology_Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void Find_Final_Invert_Recruit_Distribtuion(MSEBoxModel *bm, int species, double spawned_biomass, int stock_id, int wclayer, FILE *llogfp);
void Invertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, double *localWCTracers, FILE *llogfp);
void Update_Invert_Aging_Numbers(MSEBoxModel *bm, double *localWCTracers, int species, int cohort, int spawnchrt, int agechrt, int stock_id,
		double new_settled_biomass, double biomass_newly_mature, double spawning_biomass, int ij, int wclayer, int do_debug, FILE *llogfp);
void Update_Invert_Cohorts(MSEBoxModel *bm, int species, int stock_id, int maxstock_id, FILE *llogfp);

double Ecology_Do_External_InVert_Spawning(MSEBoxModel *bm, int species, int cohort, int do_debug, FILE *llogfp);
double Ecology_Find_Invert_Recruits(MSEBoxModel *bm, int species, int stock_id, double plankton, FILE *llogfp);

