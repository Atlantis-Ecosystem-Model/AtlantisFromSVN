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


int **spMinMax = 0, **recover_help = 0, **starve_vert = 0, **Inv_Spawn_Now = 0, **Inv_Age_Now = 0,
	***MigrateAway = 0, ***MigrateBack = 0, **nSTOCK = 0, **initDATES = 0, **DIET_check = 0,
	*COVERid = 0, *MIGRATEid = 0, *shiftVERTON = 0, *Spawn_Now = 0,
	*Age_Now = 0, *StartDay = 0, *StartDayOld = 0, *EndDay = 0, *EndDayOld = 0, *Wrap = 0, *WrapOld = 0, *epiPREYid = 0,
	*readytospawn = 0, *RecruitPeriod = 0, *RecruitPeriodOld = 0, *spPREYid = 0, *MOVEid = 0, *spAGE_PREYid = 0,
	*epiSPnid2guild = 0, *cover2guild = 0, *SGcohortid;

double ****distrib_VERTICAL;
int **InvertMOVEID;

double	*****boxVERTpopratio = 0, ****distribVERT_VERTICAL = 0, ****currentden = 0,
	****Migration = 0, ****MigIOBox = 0, ****MigrateIO = 0, ****AGEnewden = 0, ****newden = 0,
	***init_stock_struct_prop = 0, ***AGE_stock_struct_prop = 0,
	***recVERTpopratio = 0, ***tempINVpopratio = 0, ***VERTinfo = 0, ***shiftVERT = 0, ***distribINVERT_VERTICAL = 0,
	***initVERTinfo = 0, ***prop_mig = 0, ***INVpopratio = 0, ***num_recruits = 0, ***num_recruits_old = 0, ***KMIGa_i = 0,
	***BEDchange = 0, ***Vchange = 0, ***pSTOCK = 0,
	**sumSTOCK = 0, **Tchange = 0, **roc = 0, **spSTOCKprop = 0, **recSTOCK = 0, **tot_yoy = 0,
	**VERTfoodAnim = 0, **VERTfoodPlant = 0, *sizeMinMax = 0,  **stock_prop = 0,
	**leftden = 0, **totden = 0, **preyamt = 0, **boxden = 0, **recruit_vdistrib = 0, **tempdistrib = 0, **VERTfoodDead = 0,
	**totrecruit = 0, **VERTembryo = 0, **VERTembryoOld = 0, **KDENR = 0, **VERTabund_check = 0, **Schange = 0,
	**MIGrecruit = 0, **totprop_mig = 0, **pHchange = 0, *adults_spawning = 0, *tot_SSB = 0,
	*recover_help_set = 0, *BED_scale = 0, *totroc = 0, *totboxden = 0, *ratioA = 0, *IndSpawn = 0,
	*PREYinfo = 0, *GRAZEinfo = 0, *EATINGinfo = 0, *FEEDinfo = 0, *TotVERT = 0, *sp_amt = 0, *tot_new_mat = 0;

double  *Ylocal = 0, /*Pointer to initial variables of the mixed cells */
	*DYlocal = 0;/*Pointer to end variables of the mixed cells */

double ****readinpopratio = 0;

int   maxMortChange;
int ***numMortChanges;
double *****LinearMortChange = 0;
/**************************************************************************************
Defining pointers to arrays for preference and fish distribution
- the names given are the same as the parameter
names in the parameter file but with an i on the end.
*/

//TODO: Move all of the STOCK values in the a single 2D array.
// have an intialise function that will setup a names array based on enumed biological parameters.
// The readin code can then just loop through the bio enums and store the data in the array.
// Can have an array for pSTOCK, recSTOCK, pjSTOCK etc.

double

	*pPREYCEP1i = 0, *pPREYCEP2i = 0, *pPREYBMLi =0,*pPREYBMSi =0,

	*pPREYZGi = 0, *pPREYZLi = 0, *pPREYZMi = 0, *pPREYZSi = 0, *pPREYBDi = 0, *pPREYBOi = 0, *pPREYBCi = 0, *pPREYDFi = 0,
	*pPREYBFSi = 0, *pPREYBFFi = 0, *pPREYBFDi = 0, *pPREYBGi = 0, *pPREY1WHS2i = 0, *pPREY2WHS2i = 0, *pPREYBMDi = 0,
	*pPREYPWN1i = 0, *pPREYPWN2i = 0,
	*pFCPINi = 0, *pFCWHTi = 0, *pFCWHSi = 0,
	*KMIGa_INVERTi = 0,

	*VERT_SBi = 0, *VERTday_FPS1i = 0, *VERTday_FPS2i = 0, *VERTday_FDS1i = 0, *VERTday_FDS2i = 0,
	*VERTday_CEPi = 0, *VERTday_FVS1i = 0, *VERTday_FVS2i = 0, *VERTday_SHD1i = 0, *VERTday_SHD2i = 0,
	*VERTday_PIN1i = 0, *VERTday_ZSi = 0, *VERTday_ZGi = 0, *VERTday_ZLi = 0, *VERTday_ZMi = 0,
	*VERTday_PWNi = 0, *VERTnight_PWNi = 0,
	*VERTnight_CEPi = 0, *VERTnight_ZGi = 0, *VERTnight_ZLi = 0, *VERTnight_ZMi = 0, *VERTnight_ZSi = 0,

	*Tchange_periodi = 0, *Tchange_multi = 0, *Tchange_starti = 0, *vertTchange_multi = 0,
	*Schange_periodi = 0, *Schange_multi = 0, *Schange_starti = 0, *vertSchange_multi = 0,
	*pHchange_periodi = 0, *pHchange_multi = 0, *pHchange_starti = 0, *vertpHchange_multi = 0,
	*REEFchange_starti = 0, *REEFchange_periodi = 0,
	*REEFchange_multi = 0, *FLATchange_starti = 0, *FLATchange_periodi = 0, *FLATchange_multi = 0,
	*SOFTchange_periodi = 0, *SOFTchange_multi = 0, *SOFTchange_starti = 0,
	*Box_degradedi = 0, *Time_Age_PWNi = 0, *Time_Age_CEPi = 0, *Time_Spawn_CEPi = 0, *Time_Spawn_PWNi = 0,
	*regIDi = 0
;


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
	*pPREYBMS = "pPREYBMS",
	*pPREYBML = "pPREYBML",
	*pPREYBMD = "pPREYBMD",
	*pPREYCEP1 = "pPREYCEP1",
	*pPREYCEP2 = "pPREYCEP2",
	*pPREYPWN1 = "pPREYPWN1",
	*pPREYPWN2 = "pPREYPWN2",
	*pPREYZG = "pPREYZG",
	*pPREYZL = "pPREYZL",
	*pPREYZM = "pPREYZM",
	*pPREYDF = "pPREYDF",
	*pPREYZS = "pPREYZS",
	*pPREYBD = "pPREYBD",
	*pPREYBO = "pPREYBO",
	*pPREYBC = "pPREYBC",
	*pPREYBFS = "pPREYBFS",
	*pPREYBFF = "pPREYBFF",
	*pPREYBFD = "pPREYBFD",
	*pPREYBG = "pPREYBG",

	*VERTday_CEP = "VERTday_CEP",
	*VERTnight_CEP = "VERTnight_CEP",
	*VERTday_PWN = "VERTday_PWN",
	*VERTnight_PWN = "VERTnight_PWN",
	*VERTday_ZG = "VERTday_ZG",
	*VERTnight_ZG = "VERTnight_ZG",
	*VERTday_ZL = "VERTday_ZL",
	*VERTnight_ZL = "VERTnight_ZL",
	*VERTday_ZM = "VERTday_ZM",
	*VERTnight_ZM = "VERTnight_ZM",
	*VERTday_ZS = "VERTday_ZS",
	*VERTnight_ZS = "VERTnight_ZS",

	*KMIGa_INVERT = "KMIGa_INVERT",

	*Tchange_start = "Tchange_start",
	*Tchange_period = "Tchange_period",
	*Tchange_mult = "Tchange_mult",
	*vertTchange_mult = "vertTchange_mult",
	*Schange_start = "Schange_start",
	*Schange_period = "Schange_period",
	*Schange_mult = "Schange_mult",
	*vertSchange_mult = "vertSchange_mult",
	*pHchange_start = "pHchange_start",
	*pHchange_period = "pHchange_period",
	*pHchange_mult = "pHchange_mult",
	*vertpHchange_mult = "vertpHchange_mult",
	*REEFchange_start = "REEFchange_start",
	*REEFchange_period = "REEFchange_period",
	*REEFchange_mult = "REEFchange_mult",
	*FLATchange_start = "FLATchange_start",
	*FLATchange_period = "FLATchange_period",
	*FLATchange_mult = "FLATchange_mult",
	*SOFTchange_start = "SOFTchange_start",
	*SOFTchange_period = "SOFTchange_period",
	*SOFTchange_mult = "SOFTchange_mult",
	*Box_degraded = "Box_degraded",
	*Time_Age_CEP = "Time_Age_CEP",
	*Time_Age_PWN = "Time_Age_PWN",
	*Time_Spawn_CEP = "Time_Spawn_CEP",
	*Time_Spawn_PWN = "Time_Spawn_PWN",
	*regids = "regID"
	;
