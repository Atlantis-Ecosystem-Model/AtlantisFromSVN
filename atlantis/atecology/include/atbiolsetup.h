/**
 *   atbiolsetup.h is a header file for parameter array read in information
 *   for the  ecological module in south east study
 *
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories
 *   2004
 *
 *   Revisions: 8/8/2004 Created msebiolsetup.h from the sebiolsetup.h file
 *
 *				21/8/2004 Cut back so only the biologically relevant parameters remain
 *
 *				13/9/2004 Moved Namelist structure to own header file msenamelist.h
 *              so other libraries can access it without creating circularities
 *
 *              21/9/2004 Created atbiolsetup.h from msebiolsetup.h. And renamed
 *				FSL, FSO, FSF, FST and FSG to generic names so apply to
 *				other models/generic case.
 *				FSL -> FDC  (Ling -> Demersal_DC_Fish)
 *				FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 *				FSF -> FDB  (Flathead -> Demersal_B_Fish)
 *				FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 *				FSG -> SHB  (Gummy_Shark -> Shark_B)
 *
 *				22/9/2004 Added age parameters for aging and reproduction of invertebrates
 *
 *              30/9/2004 Added in names for extra trophic link parameters for exiting
 *				groups (so they match the generic diet matrix - see comments in atprocess.c)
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
 *				16-06-2009 Bec Gorton
 *				Removed the distribINVERT_VERTICAL array - its no longer used. All the invert values are stored
 *				in the same array as the vertebrates.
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


int **recover_help = 0, **starve_vert = 0,
	***MigrateAway = 0, ***MigrateBack = 0, **nSTOCK = 0, **initDATES = 0,
	*COVERid = 0, *shiftVERTON = 0, *Spawn_Now = 0,
	*Age_Now = 0, *StartDay = 0, *StartDayOld = 0, *EndDay = 0, *EndDayOld = 0, *Wrap = 0, *WrapOld = 0,
	*readytospawn = 0, *RecruitPeriod = 0, *RecruitPeriodOld = 0;

FPTYPE ****distrib_VERTICAL;

FPTYPE	*****boxVERTpopratio = 0 , //****currentden = 0,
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
	/***leftden = 0,*/ **totden = 0, /***boxden = 0,*/ **recruit_vdistrib = 0, **tempdistrib = 0,
	**totrecruit = 0, **VERTembryo = 0, **VERTembryoOld = 0, **KDENR = 0, **VERTabund_check = 0, **Schange = 0,
	**MIGrecruit = 0, /***totprop_mig = 0, */*adults_spawning = 0, *tot_SSB = 0,
	*recover_help_set = 0, *BED_scale = 0, //*totroc = 0, //*totboxden = 0,
	**PREYinfo = 0, **GRAZEinfo = 0, **EATINGinfo = 0, **FEEDinfo = 0; /**sp_amt = 0, *///*tot_new_mat = 0;

FPTYPE  *Ylocal = 0, /*Pointer to initial variables of the mixed cells */
	*DYlocal = 0;/*Pointer to end variables of the mixed cells */

FPTYPE ****readinpopratio = 0;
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

	*pPREYCEP1i = 0, *pPREYCEP2i = 0, *pPREYBMLi =0,*pPREYBMSi =0,
	*pFCPINi = 0, *pFCWHTi = 0, *pFCWHSi = 0,
	*KMIGa_INVERTi = 0,
	*Tchange_periodi, *Tchange_multi, *Tchange_starti, *vertTchange_multi,
	*Schange_periodi, *Schange_multi, *Schange_starti, *vertSchange_multi,
	*REEFchange_starti, *REEFchange_periodi,
	*REEFchange_multi, *FLATchange_starti, *FLATchange_periodi, *FLATchange_multi,
	*SOFTchange_periodi, *SOFTchange_multi, *SOFTchange_starti,
	*Box_degradedi, *regIDi;

int     *Fluxflag;  /* Flag vector for diagonostic tracers, 1=yes, 0=no */
int		*Tolflag;	/* Flag vector for tolerance checking variables, 1=yes, 0=no*/
int		*Bioflag;   /* Flag vector for flag_id checking variables, 1=yes, 0=no*/
int		*Activeflag; /* Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
int		*DiagFluxflag;  /* Diagnostics - Flag vector for diagonostic tracers, 1=yes, 0=no */
int		*DiagTolflag;	/* Diagnostics - Flag vector for tolerance checking variables, 1=yes, 0=no*/
int		*DiagBioflag;   /* Diagnostics - Flag vector for flag_id checking variables, 1=yes, 0=no*/
int		*DiagActiveflag; /* Diagnostics - Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/

/*******************************************************************
Defining keys to arrays for preference and fish distribution parameters.
These are exactly the same as the names used in the parameter file.
*/

char
	*pFCPIN = "pFCPIN",
	*pFCWHT = "pFCWHT",
	*pFCWHS = "pFCWHS",
	*Box_degraded = "Box_degraded",
	*regids = "regID"
	;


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
