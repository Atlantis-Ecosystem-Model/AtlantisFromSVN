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
*********************************************************************/

/* Index arrays */
int    *SPfishedid = 0;
int    *SPAguildid = 0;
int	   *SPmappreyid = 0;
int	   *SPpreyid = 0;

char   **spNetName, **spInvName;

/* Parameter arrays */
//int    *CON = 0;
int    *InOffshorei = 0;

FPTYPE **aprm = 0;
FPTYPE *avginvsze = 0;
//FPTYPE **contribvert = 0;
//FPTYPE *CONii = 0;
FPTYPE **detrit_import = 0;
FPTYPE ****dietpref = 0;
FPTYPE *DiscardFate = 0;
//FPTYPE *limaxi = 0;
//FPTYPE **lwprm = 0;
FPTYPE *pZSi = 0;
FPTYPE *pZMi = 0;
FPTYPE *pZLi = 0;
FPTYPE *pZGi = 0;
FPTYPE *pCEPi = 0;
FPTYPE *pPWNi = 0;
FPTYPE *pBOi = 0;
FPTYPE *pBDi = 0;
FPTYPE *pBCi = 0;
FPTYPE *pBFSi = 0;
FPTYPE *pBFFi = 0;
FPTYPE *pBFDi = 0;
FPTYPE *pBMSi = 0;
FPTYPE *pBMLi = 0;
FPTYPE *pBMDi = 0;
FPTYPE *pBGi = 0;
FPTYPE *pFPLi = 0;
FPTYPE *pFPSi = 0;
FPTYPE *pFVDji = 0;
FPTYPE *pFVDai = 0;
FPTYPE *pFVSji = 0;
FPTYPE *pFVSai = 0;
FPTYPE *pFVTji = 0;
FPTYPE *pFVTai = 0;
FPTYPE *pFVOji = 0;
FPTYPE *pFVOai = 0;
FPTYPE *pFVBji = 0;
FPTYPE *pFVBai = 0;
FPTYPE *pFMMji = 0;
FPTYPE *pFMMai = 0;
FPTYPE *pFMNji = 0;
FPTYPE *pFMNai = 0;
FPTYPE *pFBPji = 0;
FPTYPE *pFBPai = 0;
FPTYPE *pFDDji = 0;
FPTYPE *pFDDai = 0;
FPTYPE *pFDSji = 0;
FPTYPE *pFDSai = 0;
FPTYPE *pFDBji = 0;
FPTYPE *pFDBai = 0;
FPTYPE *pFDCji = 0;
FPTYPE *pFDCai = 0;
FPTYPE *pFDOji = 0;
FPTYPE *pFDOai = 0;
FPTYPE *pFDEji = 0;
FPTYPE *pFDEai = 0;
FPTYPE *pFDFji = 0;
FPTYPE *pFDFai = 0;
FPTYPE *pSHBji = 0;
FPTYPE *pSHBai = 0;
FPTYPE *pSHDji = 0;
FPTYPE *pSHDai = 0;
FPTYPE *pSHPji = 0;
FPTYPE *pSHPai = 0;
FPTYPE *pSHRji = 0;
FPTYPE *pSHRai = 0;
FPTYPE *pSSKji = 0;
FPTYPE *pSSKai = 0;
FPTYPE *pSBji = 0;
FPTYPE *pSBai = 0;
FPTYPE *pSPji = 0;
FPTYPE *pSPai = 0;
FPTYPE *pREPji = 0;
FPTYPE *pREPai = 0;
FPTYPE *pPINji = 0;
FPTYPE *pPINai = 0;
FPTYPE *pWDGji = 0;
FPTYPE *pWDGai = 0;
FPTYPE *pWHTji = 0;
FPTYPE *pWHTai = 0;
FPTYPE *pWHBi = 0;
FPTYPE **qprm = 0;
FPTYPE *Rmax = 0;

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

//FPTYPE **coefftmat = 0;
FPTYPE ***cvsample = 0;
FPTYPE ***cvphys = 0; /* Array to store coefficient variance values for the physical parameters that are sampled */
//FPTYPE **food = 0;
FPTYPE **globalfledge = 0;
FPTYPE **globalpd = 0;
FPTYPE **mineat = 0;
FPTYPE ***oi = 0;
FPTYPE **PBRglobal = 0;
//FPTYPE *rhsmat = 0;
FPTYPE *zasum = 0;

/* Arrays to store the standard deviation of sampled values */
FPTYPE **sampledSigma;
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

biolInfoStruct ***bioInfoArray ; // size is [species][cohort][box]
ErrorStructure *spErrorStructure;

int readModelAssessmentParameters(MSEBoxModel *bm, char *filename);
