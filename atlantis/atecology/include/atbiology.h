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
 *				01-03-2010 Bec Gorton
 *				Added function prototypes for the larval dispersion code.
 */

#define TRUE		1
#define FALSE		0

#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

/**************************************************************************************
Local Modelling variables
*/

char **Varname;
char **DiagVarname;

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
	MB_wc,	FDL_benth, FDL_fish, FDL_top,
	p_linePIN, p_netPIN, p_trawlPIN, p_mtrawlPIN, p_lineWHT, p_BBfish, p_BBben, p_PBwc, p_PBben,
	recover_span, recover_trigger, recover_subseq, lognorm_mu, p_lineWHS,
	lognorm_sigma, roc_wgt, ref_chl, Kthresh1, Kthresh2, KHTD, KHTI,
	mStarve, Kthreshm, r_DL_T15, r_DR_T15, r_DON_T15, r_DSi_T15, r_DC_T15,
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
	FPB_DR, FPB_DON, FBB_DR, FBB_DON, p_NH_anad, k_roc_food,
	k_refDL, k_refDR, k_refsDL;


/* Parameters after Q10 adjustments */
FPTYPE  r_DL, r_DR, r_DC, r_DON, r_DSi, K_nit, R_0, R_D;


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


/**************************************************************************************
Local Modelling variables
*/


int **recover_help = 0, **starve_vert = 0,
	***MigrateAway = 0, ***MigrateBack = 0, **nSTOCK = 0, **initDATES = 0,
	*shiftVERTON = 0, *Spawn_Now = 0,
	*Age_Now = 0, *StartDay = 0, *StartDayOld = 0, *EndDay = 0, *EndDayOld = 0, *Wrap = 0, *WrapOld = 0,
	*readytospawn = 0, *RecruitPeriod = 0, *RecruitPeriodOld = 0;

FPTYPE ****distrib_VERTICAL;


extern int   maxMortChange;
extern int ***numMortChanges;

extern FPTYPE *****LinearMortChange;

FPTYPE	*****boxVERTpopratio = 0 ,
	****Migration = 0, ****MigIOBox = 0, ****MigrateIO = 0,
	****AGEnewden = 0, 	/* Updated in Prepare_Age_Distrib which is called when a group ages. - used to store the normalised spatial distribution of each species cohort. */
	***AGE_stock_struct_prop = 0, /* Also updated in Prepare_Age_Distrib - used to store the normalised distribution of the cohort species across each stock */
	****newden = 0,
	***init_stock_struct_prop = 0,
	***recVERTpopratio = 0,  ***VERTinfo = 0, ***shiftVERT = 0,
	***initVERTinfo = 0, ***prop_mig = 0,***num_recruits = 0, ***num_recruits_old = 0, ***KMIG = 0,
	***BEDchange = 0, ***Vchange = 0, ***pSTOCK = 0,
	**sumSTOCK = 0, **Tchange = 0, **roc = 0, **spSTOCKprop = 0, **recSTOCK = 0, **tot_yoy = 0,
	*sizeMinMax = 0,  **stock_prop = 0,
	**totden = 0, **recruit_vdistrib = 0, **tempdistrib = 0,
	**totrecruit = 0, **VERTembryo = 0, **VERTembryoOld = 0, **KDENR = 0, **VERTabund_check = 0, **Schange = 0,
	**MIGrecruit = 0, *adults_spawning = 0, *tot_SSB = 0,
	*recover_help_set = 0, *BED_scale = 0,
	**PREYinfo = 0, **GRAZEinfo = 0, **EATINGinfo = 0, **FEEDinfo = 0;

FPTYPE ****readinpopratio = 0;

int   maxMortChange;
int ***numMortChanges;
FPTYPE *****LinearMortChange = 0;

/**************************************************************************************
Defining pointers to arrays for preference and fish distribution
- the names given are the same as the parameter
names in the parameter file but with an i on the end.
*/

//TODO: Move all of the STOCK values in the a single 2D array.
// have an intialise function that will setup a names array based on enumed biological parameters.
// The readin code can then just loop through the bio enums and store the data in the array.
// Can have an array for pSTOCK, recSTOCK, pjSTOCK etc.

FPTYPE
	*pFCPINi = 0, *pFCWHTi = 0, *pFCWHSi = 0,
	*KMIGa_INVERTi = 0,
	*vertTchange_multi,
	*vertSchange_multi,
	*Box_degradedi, *regIDi;

int     *Fluxflag;  /* Flag vector for diagonostic tracers, 1=yes, 0=no */
int		*Tolflag;	/* Flag vector for tolerance checking variables, 1=yes, 0=no*/
int		*Bioflag;   /* Flag vector for flag_id checking variables, 1=yes, 0=no*/
int		*Activeflag; /* Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
int		*DiagFluxflag;  /* Diagnostics - Flag vector for diagonostic tracers, 1=yes, 0=no */
int		*DiagTolflag;	/* Diagnostics - Flag vector for tolerance checking variables, 1=yes, 0=no*/
int		*DiagBioflag;   /* Diagnostics - Flag vector for flag_id checking variables, 1=yes, 0=no*/
int		*DiagActiveflag; /* Diagnostics - Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/


int ***DIET_check;
/*******************************************************************
Defining keys to arrays for preference and fish distribution parameters.
These are exactly the same as the names used in the parameter file.
*/

char
	*pFCPIN = "pFCPIN",
	*pFCWHT = "pFCWHT",
	*pFCWHS = "pFCWHS",
	*Box_degraded = "Box_degraded",
	*regids = "regID";


/**
 * Indices of specific functional groups - these just make things faster - it means we don't need to go searching for
 * particular groups.
 */
int pelagicBactIndex;
int SedBactIndex;
int LabDetIndex;
int RefDetIndex;
int CarrionIndex;

FPTYPE ****spPreyAvail;	/** Information about prey availbility for predators. Calculated once at the start of the model and then used in Eat() */
char **cohortParamStrings;

/**
 * Linkage arrays - use to store results of calls to other models.
 */

/*
 * The additional mortality values that are used when atlantis links to other models such as EwE
 */
double ****linkageWCMortality;
double ****linkageSEDMortality;
double ***linkageEPIMortality;

/* The additional detritus flux values that are used to change the atlantis detritus biomass values
 * when Atlantis links with other models such as EwE
 */

double ***linkageWCDetritusFlux;
double ***linkageSEDDetritusFlux;


