/*******************************************************************//**
\file
\brief  Include file for assessment code arrays for Box Model
    File:           atsamplesetup.h

    Created:        18/5/2006

    Author:         Beth Fulton

    Purpose:        Include file for assessment code arrays for Box Model

    Revisions:


    08-04-2010 Bec Gorton
    Removed the CON array as we can now just use the isConsumer flag in the functional group definition file.
	Resized the availfood and altavailfood arrays to store stage and habitat information .

	16-04-2010 Bec Gorton
	Added the cvphys array so we can store the coefficient variance values for the physical properties that are
	sampled.

	26-05-2010 Bec Gorton
	Removed the spNetName, SPmappreyid, SPAguildid, SPpreyid and SPfishedid arrays.

*********************************************************************/

/* Parameter arrays */
int    *InOffshorei = 0;

FPTYPE **detrit_import = 0;
FPTYPE ****dietpref = 0;
FPTYPE **DiscardFate = 0;

/* Data storage arrays */
FPTYPE *samplearea = 0;
FPTYPE *totalarea = 0;
FPTYPE *zonearea = 0;
int    *zoneboxes; /* The number of boxes in a zone */

FPTYPE ***biolbiom = 0;
FPTYPE **bioleat = 0;
FPTYPE **biolprod = 0;
FPTYPE ****biolVERTinfo = 0;
FPTYPE **phys = 0;
FPTYPE **physprocess = 0;

/* Sample storage arrays */
FPTYPE *****individVERTinfo = 0;
FPTYPE ****invstockinfo = 0;
FPTYPE ***pop_fraction = 0;
FPTYPE ***samplebiom = 0;
FPTYPE ****sampledetbiom;
FPTYPE ***sampleeat = 0;
FPTYPE ***samplephys = 0;
FPTYPE ***sampleprocess = 0;
FPTYPE ***sampleprod = 0;
FPTYPE ****stockinfo = 0;

/* Fisheries data arrays */
FPTYPE *****agebins = 0;
FPTYPE *****agelengthkey = 0;
FPTYPE *****fishery = 0;
FPTYPE **samplenums = 0;
FPTYPE ******sizebins = 0;

/* Diet info arrays */
FPTYPE ****inshorediet = 0;
FPTYPE ****intruediet = 0;
FPTYPE ****offshorediet = 0;
FPTYPE ****offtruediet = 0;
FPTYPE ****totareadiet = 0;
FPTYPE ****tottruediet = 0;
FPTYPE ***TL = 0;
FPTYPE ***trueTL = 0;

/* Data processing arrays */
FPTYPE ****altavailfood = 0;
FPTYPE ****availfood = 0;
FPTYPE ***biom = 0;
FPTYPE ***globalnums = 0;
FPTYPE ***oldbaby = 0;
FPTYPE **nums = 0;
FPTYPE *totn = 0;
FPTYPE ***totnums = 0;
FPTYPE **totsamplebiom = 0;

/* Network calculation arrays */
FPTYPE ***biomnetwk = 0;
FPTYPE ***eatnetwk = 0;
FPTYPE ***exportnetwk = 0;
FPTYPE ***importnetwk = 0;
FPTYPE ***mortnetwk = 0;
FPTYPE ***prodnetwk = 0;
FPTYPE ***respnetwk = 0;

/* Indice calculation arrays */
int    **divsp = 0;
int    **divfn = 0;
int    ****nsq = 0;
int    *numsort = 0;
int    *permpivot = 0;
int	   **stomachs = 0;

FPTYPE ***cvsample = 0;
FPTYPE ***cvphys = 0; /* Array to store coefficient variance values for the physical parameters that are sampled */
FPTYPE **globalfledge = 0;
FPTYPE **globalpd = 0;
FPTYPE **mineat = 0;
FPTYPE ***oi = 0;
FPTYPE **PBRglobal = 0;
FPTYPE *zasum = 0;

/* Arrays to store the standard deviation of sampled values */
FPTYPE **physicalSigma;

/* Indices arrays */
FPTYPE **avgtl = 0;
FPTYPE *cvt = 0;
FPTYPE ***endnums = 0;
FPTYPE ***endnumsbig = 0;
FPTYPE *disrate = 0;
FPTYPE **fledge = 0;
FPTYPE **habindx = 0;
FPTYPE **max_lngth = 0;
FPTYPE **monbet = 0;
FPTYPE **netwkindx = 0;
FPTYPE *nppb = 0;
FPTYPE **PBRcat = 0;
FPTYPE **pd = 0;
FPTYPE **pdcat = 0;
FPTYPE ***pelbin = 0;
FPTYPE **sedbin = 0;
FPTYPE *soi = 0;
FPTYPE ***trophspect = 0;

int    **divindx = 0;

/* Asessment arrays */
FPTYPE *BootResu = 0;
FPTYPE **CData = 0;
FPTYPE *CTData = 0;
FPTYPE **CPUEtrend = 0;
FPTYPE **F = 0;
FPTYPE **IData = 0;
FPTYPE *ITData = 0;
FPTYPE **IDatahat = 0;
FPTYPE **NEst = 0;
FPTYPE ***NResult = 0;
FPTYPE **num_nyr = 0;
FPTYPE **P = 0;
FPTYPE **PP = 0;
FPTYPE **Resu = 0;
FPTYPE *ResultToSort = 0;
FPTYPE *ResultSorted = 0;
FPTYPE *X = 0;
FPTYPE *XX = 0;
FPTYPE *Y = 0;
FPTYPE *YY = 0;
FPTYPE ****zoneVERTpopratio = 0;

int *nbsSort = 0;

/* Extra calculation arrays */
int *checkedz = 0;


/**
 * /struct Structure to store functional group data characteristics
 */
typedef struct
{
	FPTYPE structValue;         /**< no idea yet */
	FPTYPE res;
	FPTYPE stockNums;
	FPTYPE catchNums;
	FPTYPE prod;
	FPTYPE eat;
	FPTYPE discards;
} biolInfoStruct;

biolInfoStruct ***bioInfoArray ; // size is [species][cohort][box]//
ErrorStructure *spErrorStructure;

int readModelAssessmentParameters(MSEBoxModel *bm, char *filename);
