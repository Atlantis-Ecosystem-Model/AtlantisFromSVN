/*********************************************************************

    File:           atsample.h

    Created:        8/8/2004

    Author:         Beth Fulton

    Purpose:        Include file for assessment code for Box Model

    Revisions:      8/8/2004 Created from southeast sesample.h

					10/9/2004 Reorganised list of function prototypes so easier to
					follow based on what they processes they are deaDemersal_DC with

					11/9/2004 Removed arrays used in Ecopath calculations
					(no longer required)

					12/9/2004 added prototype for Classical_Assessment()

					14/9/2004 added prototypes for VPA_Assessment(),
					and definitions for the arrays needed in model minimisation routines

					15/9/2004 added prototypes for Amoeba() and amotry(). Also added
					"#define" definitions for alpha, beta and gammaF

					16/9/2004 added prototypes for BackCalc(), SolvePlus(),
					SolveBack(), VPAFunkVal() and funk()

					20/9/2004 added prototypes for Schafer_Production_Assessment(),
					ProdCalc(), ProdFunkVal(), CalcPercentile(), LinearRegression()
					RegressionFunkVal(), and AmoebaL()

					21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to generic
					names so apply to other models/generic case.
 					FSL -> FDC  (Ling -> Demersal_DC_Fish)
 					FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 					FSF -> FDB  (Flathead -> Demersal_B_Fish)
 					FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 					FSG -> SHB  (Gummy_Shark -> Shark_B)

					3/10/2004 Added index names for the additional biological groups
					(prawns, other filter feeders, megazoobenthos, estuarine demersal fish,
					flat deep demersal fish, benthopelagics, other piscivores, penguins,
					skates and rays, reptiles and dugongs) and their diagnostic variables

					16/04/2008 Bec Gorton
 					Removed the tracers from this file and moved them into atTracer.h

*********************************************************************/
#include <atTracer.h>
#include <atlantisboxmodel.h>

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

#define alpha 1.0
#define beta 0.5
#define gamma 2.0

#define est1_id 0
#define est2_id 1
/*********************************************************************
Global variables
*********************************************************************/
extern int verbose;

extern FPTYPE ***initVERTinfo;


/********************************************************************/
//TODO: Why are these not stored in the box model?

/* Index arrays */
extern int    *SPfishedid;
extern int    *SPAguildid;
extern int	  *SPpreyid;
extern int	  *SPmappreyid;

extern char   **spNetName, **spInvName;

/* Parameter arrays */
extern int    *CON;
extern int    *InOffshorei;
extern int    *samplesize;

extern FPTYPE **aprm;
extern FPTYPE *avginvsze;
extern FPTYPE *contribvert;
extern FPTYPE *CONii;
extern FPTYPE **detrit_import;
extern FPTYPE **dietpref;
extern FPTYPE *DiscardFate;
extern FPTYPE *limaxi;
extern FPTYPE **lwprm;

//extern FPTYPE *pZSi;
//extern FPTYPE *pZMi;
//extern FPTYPE *pZLi;
//extern FPTYPE *pZGi;
//extern FPTYPE *pCEPi;
//extern FPTYPE *pPWNi;
//extern FPTYPE *pBOi;
//extern FPTYPE *pBDi;
//extern FPTYPE *pBCi;
//extern FPTYPE *pBFSi;
//extern FPTYPE *pBFFi;
//extern FPTYPE *pBFDi;
//extern FPTYPE *pBMSi;
//extern FPTYPE *pBMLi;
//extern FPTYPE *pBMDi;
//extern FPTYPE *pBGi;
//extern FPTYPE *pFPLi;
//extern FPTYPE *pFPSi;
//extern FPTYPE *pFVDji;
//extern FPTYPE *pFVDai;
//extern FPTYPE *pFVSji;
//extern FPTYPE *pFVSai;
//extern FPTYPE *pFVTji;
//extern FPTYPE *pFVTai;
//extern FPTYPE *pFVOji;
//extern FPTYPE *pFVOai;
//extern FPTYPE *pFVBji;
//extern FPTYPE *pFVBai;
//extern FPTYPE *pFMMji;
//extern FPTYPE *pFMMai;
//extern FPTYPE *pFMNji;
//extern FPTYPE *pFMNai;
//extern FPTYPE *pFBPji;
//extern FPTYPE *pFBPai;
//extern FPTYPE *pFDDji;
//extern FPTYPE *pFDDai;
//extern FPTYPE *pFDSji;
//extern FPTYPE *pFDSai;
//extern FPTYPE *pFDBji;
//extern FPTYPE *pFDBai;
//extern FPTYPE *pFDCji;
//extern FPTYPE *pFDCai;
//extern FPTYPE *pFDOji;
//extern FPTYPE *pFDOai;
//extern FPTYPE *pFDEji;
//extern FPTYPE *pFDEai;
//extern FPTYPE *pFDFji;
//extern FPTYPE *pFDFai;
//extern FPTYPE *pSHBji;
//extern FPTYPE *pSHBai;
//extern FPTYPE *pSHDji;
//extern FPTYPE *pSHDai;
//extern FPTYPE *pSHPji;
//extern FPTYPE *pSHPai;
//extern FPTYPE *pSHRji;
//extern FPTYPE *pSHRai;
//extern FPTYPE *pSSKji;
//extern FPTYPE *pSSKai;
//extern FPTYPE *pSBji;
//extern FPTYPE *pSBai;
//extern FPTYPE *pSPji;
//extern FPTYPE *pSPai;
//extern FPTYPE *pREPji;
//extern FPTYPE *pREPai;
//extern FPTYPE *pPINji;
//extern FPTYPE *pPINai;
//extern FPTYPE *pWDGji;
//extern FPTYPE *pWDGai;
//extern FPTYPE *pWHTji;
//extern FPTYPE *pWHTai;
//extern FPTYPE *pWHBi;

extern FPTYPE **qprm;
extern FPTYPE *Rmax;

/* Data storage arrays */
extern FPTYPE *samplearea;
extern FPTYPE *totalarea;
extern FPTYPE *zonearea;

extern FPTYPE **biolbiom;
extern FPTYPE **bioleat;
extern FPTYPE **biolprod;
extern FPTYPE ****biolVERTinfo;
extern FPTYPE **phys;
extern FPTYPE **physprocess;

/* Sample storage arrays */
extern FPTYPE *****individVERTinfo;
extern FPTYPE ****invstockinfo;
extern FPTYPE ***pop_fraction;
extern FPTYPE ***samplebiom;
extern FPTYPE ***sampleeat;
extern FPTYPE ***samplephys;
extern FPTYPE ***sampleprocess;
extern FPTYPE ***sampleprod;
extern FPTYPE ****stockinfo;

/* Fisheries data arrays */
extern FPTYPE *****agebins;
extern FPTYPE *****agelengthkey;
extern FPTYPE *****fishery;
extern FPTYPE **samplenums;
extern FPTYPE ******sizebins;

/* Diet info arrays */
extern FPTYPE **inshorediet;
extern FPTYPE **intruediet;
extern FPTYPE **offshorediet;
extern FPTYPE **offtruediet;
extern FPTYPE **totareadiet;
extern FPTYPE **tottruediet;
extern FPTYPE **TL;
extern FPTYPE **trueTL;

/* Data processing arrays */
extern FPTYPE **altavailfood;
extern FPTYPE **availfood;
extern FPTYPE ***biom;
extern FPTYPE ***globalnums;
extern FPTYPE ***oldbaby;
extern FPTYPE **nums;
extern FPTYPE *totn;
extern FPTYPE ***totnums;
extern FPTYPE **totsamplebiom;

/* Network calculation arrays */
extern FPTYPE **biomnetwk;
extern FPTYPE **eatnetwk;
extern FPTYPE **exportnetwk;
extern FPTYPE **importnetwk;
extern FPTYPE **mortnetwk;
extern FPTYPE **prodnetwk;
extern FPTYPE **respnetwk;

/* Indice calculation arrays */
extern int    **divsp;
extern int    **divfn;
extern int    ****nsq;
extern int    *numsort;
extern int    *permpivot;
extern int	   **stomachs;

extern FPTYPE **coefftmat;
extern FPTYPE ***cvsample;
extern FPTYPE *food;
extern FPTYPE *fooditems;
extern FPTYPE **globalfledge;
extern FPTYPE **globalpd;
extern FPTYPE **mineat;
extern FPTYPE **oi;
extern FPTYPE **PBRglobal;
extern FPTYPE *rhsmat;
extern FPTYPE *zasum;

/* Indices arrays */
extern FPTYPE **avgtl;
extern FPTYPE *cvt;
extern FPTYPE ***endnums;
extern FPTYPE ***endnumsbig;
extern FPTYPE *disrate;
extern FPTYPE **fledge;
extern FPTYPE **habindx;
extern FPTYPE **max_lngth;
extern FPTYPE **monbet;
extern FPTYPE **netwkindx;
extern FPTYPE *nppb;
extern FPTYPE **PBRcat;
extern FPTYPE **pd;
extern FPTYPE **pdcat;
extern FPTYPE ***pelbin;
extern FPTYPE **sedbin;
extern FPTYPE *soi;
extern FPTYPE ***trophspect;

extern int    **divindx;

/* Asessment arrays */
extern FPTYPE *BootResu;
extern FPTYPE **CData;
extern FPTYPE *CTData;
extern FPTYPE **CPUEtrend;
extern FPTYPE **F;
extern FPTYPE **IData;
extern FPTYPE *ITData;
extern FPTYPE **IDatahat;
extern FPTYPE **NEst;
extern FPTYPE ***NResult;
extern FPTYPE **num_nyr;
extern FPTYPE **P;
extern FPTYPE **PP;
extern FPTYPE **Resu;
extern FPTYPE *ResultToSort;
extern FPTYPE *ResultSorted;
extern FPTYPE *X;
extern FPTYPE *XX;
extern FPTYPE *Y;
extern FPTYPE *YY;
extern FPTYPE ****zoneVERTpopratio;

extern int *nbsSort;

/* Extra calculation arrays */
extern int *checkedz;

/* Global parameters */
FPTYPE SSmin;

int    flagphys, flaginvpbiom, flagepibiom, flaginfbiom, flagdetbiom, flagverts,
	   flagprod, flageat, flagcatch, flageffort, flagdiscrd, flagcount, flagcurve,
	   flagprms, flagage, flagfishbiom, K_num_stomaches;

FPTYPE k_avgsalt, k_avgphys, k_avgnuts, k_avgprocs, k_avgphytl, k_avgphyts,
	   k_avgzoops, k_avgzoopl, k_avgcep, k_avgpbact, k_avgsbact,
	   k_avginfs, k_avginfl, k_avgepif1, k_avgepif2, k_avgppben, k_avgrdet,
	   k_avgldet, k_avgpelpp, k_avgzoopp, k_avgcepp, k_avgpbactp,
       k_avgsbactp, k_avginfsp, k_avginflp, k_avgepi1p, k_avgepi2p, k_avgbenpp,
	   k_avgzoopeat, k_avgcepeat, k_avgpbacteat, k_avgsbacteat, k_avginfseat,
	   k_avginfleat, k_avgepi1eat, k_avgepi2eat, k_avgweight, k_avgprodn,
	   k_avgeat, k_avgdiscrd, k_avgcount, k_avgcatch, k_avgeffort,
	   k_avgtdiscrd, k_avgcobs, k_avgcurve, k_avgprms, k_avgage, k_avgfish;

FPTYPE k_varsalt, k_varphys, k_varnuts, k_varprocs, k_varphytl, k_varphyts,
	   k_varzoops, k_varzoopl, k_varcep, k_varpbact, k_varsbact,
	   k_varinfs, k_varinfl, k_varepif1, k_varepif2, k_varppben, k_varrdet,
	   k_varldet, k_varpelpp, k_varzoopp, k_varcepp, k_varpbactp,
       k_varsbactp, k_varinfsp, k_varinflp, k_varepi1p, k_varepi2p, k_varbenpp,
	   k_varzoopeat, k_varcepeat, k_varpbacteat, k_varsbacteat, k_varinfseat,
	   k_varinfleat, k_varepi1eat, k_varepi2eat, k_varweight, k_varprodn,
	   k_vareat, k_vardiscrd, k_varcount, k_varcatch, k_vareffort, k_vartdiscrd,
	   k_varcobs, k_varcurve, k_varprms, k_varage, k_varfish;

FPTYPE TINY, minpool;

int    firstdata, numsteps, datain, nextij, nexteatij;

/*********************************************************************
Prototypes
*********************************************************************/

/* Setup routines */
void    readAssessParams1st(char *name, MSEBoxModel *bm);
void    readAssessParams2nd(char *name, MSEBoxModel *bm);
void	readRandParams(char *name, MSEBoxModel *bm, int numsamples, int numyr);
void    setConstantSampleID(MSEBoxModel *bm);
void	allocateArrays(MSEBoxModel *bm);

/* Sampling routines */
void    CharismaticEstimates(MSEBoxModel *bm,  FILE *ofp);
void    FishEstimates(MSEBoxModel *bm, FILE *ofp);
void    FisheriesRecords(MSEBoxModel *bm, FILE *ofp);
void	InitArray(MSEBoxModel *bm);
void	InitDataArray(MSEBoxModel *bm);
void    InvertebrateSampling(MSEBoxModel *bm, FILE *ofp);
void    PopulateArrays(MSEBoxModel *bm, FILE *ofp);
void    SampleStuff(MSEBoxModel *bm, FILE *ofp);

/* Sample handDemersal_DC routines */
FPTYPE  GetLength(FPTYPE w, int i);
FPTYPE  GetWeight(FPTYPE l, int i);
void	LengthAgeKey(int z, int i, int ni, FPTYPE l, int c, int cmax, FPTYPE n, int id);
FPTYPE  Selectivity(FPTYPE li, int i, FPTYPE av, int err, FILE *ofp);
void    SortLengthWeight(int casetype, int flag, int ni, int z, int i, int fishery_id, FPTYPE l, FPTYPE num, FPTYPE w, int ci,
					  int id, int *lengthclass, FILE *ofp);

/* Diet sampDemersal_DC routines */
void    CalculateTrophicLevels(MSEBoxModel *bm, FPTYPE **tl, FPTYPE **indiet, FPTYPE **offdiet,
							   FPTYPE **totdiet, FILE *ofp);
void    Multinomial(int n, FPTYPE *p, int **count, int m, int pred);
void    setPreferenceMatrix(MSEBoxModel *bm, FILE *ofp);
void    SetupAvailfood(MSEBoxModel *bm, int b, FILE *ofp);
void    YearOfStomach(MSEBoxModel *bm, FILE *ofp);

/* Ecological indicator routines */
void    CalcABC(MSEBoxModel *bm, int z, int id);
void    CalcAvgtl(MSEBoxModel *bm, FPTYPE **tl, int id, FILE *ofp);
void    CalcCV(MSEBoxModel *bm, int z);
void    CalcDiscards(MSEBoxModel *bm, int z, int id);
void    CalcDiv(MSEBoxModel *bm, FILE *ofp);
void    CalcHabComplx(MSEBoxModel *bm, int z, int id);
void    CalcMaxSize(MSEBoxModel *bm, int z, int id);
void    CalcMonbet(MSEBoxModel *bm, int z, int id);
void	CalcNetworkInfo(MSEBoxModel *bm, int z, int id);
void    CalcNppb(MSEBoxModel *bm, int z, int id);
void    CalcPBR(MSEBoxModel *bm, int z, int id, FILE *ofp);
void    CalcPDratio(MSEBoxModel *bm, int z, int id);
void	CalcOI(MSEBoxModel *bm, FPTYPE **tl, FPTYPE **indiet, FPTYPE **offdiet, FPTYPE **totdiet);
void    CalcReprodSuccess(MSEBoxModel *bm, int z, int id, FILE *ofp);
void    CalcSizeMatureAndCondn(MSEBoxModel *bm, int z, int id, FILE *ofp);
void	CalcSizeSpectra(MSEBoxModel *bm, int z, int id);
void    CalcSOI(MSEBoxModel *bm, int z, int id, FILE *ofp);
void	CalcTotalPP(MSEBoxModel *bm, int z);
void    CalcTrophicSpectra(MSEBoxModel *bm, FPTYPE **tl, int id);
void    DietIndices(MSEBoxModel *bm);
void    Indices(MSEBoxModel *bm, FILE *ofp);
void    InitGlobalsAndArrays(MSEBoxModel *bm);

/* Write output routines */
void	writeAbcs(FILE *fid, MSEBoxModel *bm, int ij);
void	writeAges(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeAvgtls(FILE *fid, MSEBoxModel *bm, int ij);
void	writeBinbioms(FILE *fid, MSEBoxModel *bm, int ij);
void	writeBinabunds(FILE *fid, MSEBoxModel *bm, int ij);
void	writeBioms(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeCatchs(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeCvts(FILE *fid, MSEBoxModel *bm, int ij);
void	WriteDietOut(MSEBoxModel *bm, int ij);
void	writeDiscards(FILE *fid, MSEBoxModel *bm, int ij);
void	writeDivs(FILE *fid, MSEBoxModel *bm, int ij);
void	writeEats(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeFledges(FILE *fid, MSEBoxModel *bm, int ij);
void	writeHabs(FILE *fid, MSEBoxModel *bm, int ij);
void	WriteIndexOut(MSEBoxModel *bm, int ij);
void	writeinDiets(FILE *fid, MSEBoxModel *bm, int ij, FPTYPE **indiet);
void	writeIndivids(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeMaxLs(FILE *fid, MSEBoxModel *bm, int ij);
void	writeMonbets(FILE *fid, MSEBoxModel *bm, int ij);
void    writeMorts(FILE *fid, MSEBoxModel *bm, int ij);
void	writeNetwkInfos(FILE *fid, MSEBoxModel *bm, int ij);
void	writeNppbs(FILE *fid, MSEBoxModel *bm, int ij);
void	writePds(FILE *fid, MSEBoxModel *bm, int ij);
void	writePhyss(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writePbrs(FILE *fid, MSEBoxModel *bm, int ij);
void	writePopFracts(FILE *fid, MSEBoxModel *bm, int ij);
void	writeProds(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeoffDiets(FILE *fid, MSEBoxModel *bm, int ij, FPTYPE **offdiet);
void	writeOis(FILE *fid, MSEBoxModel *bm, int ij);
void	writeSois(FILE *fid, MSEBoxModel *bm, int ij);
void    writeStockEP(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeStockF(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeStockNums(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeStockSize(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeTLs(FILE *fid, MSEBoxModel *bm, int ij, FPTYPE **tl);
void    writeTrophSpec(FILE *fid, MSEBoxModel *bm, int ij);
void    writeTotBioms(FILE *fid, MSEBoxModel *bm, int ij);

/* Output files */
FILE * initAbcFile(MSEBoxModel *bm);
FILE * initAgeFile(MSEBoxModel *bm);
FILE * initAvgtlFile(MSEBoxModel *bm);
FILE * initBinbiomFile(MSEBoxModel *bm);
FILE * initBinabundFile(MSEBoxModel *bm);
FILE * initBiomFile(MSEBoxModel *bm);
FILE * initCatchFile(MSEBoxModel *bm);
FILE * initCvtFile(MSEBoxModel *bm);
FILE * initDiscardFile(MSEBoxModel *bm);
FILE * initDivFile(MSEBoxModel *bm);
FILE * initEatFile(MSEBoxModel *bm);
FILE * initFledgeFile(MSEBoxModel *bm);
FILE * initHabFile(MSEBoxModel *bm);
FILE * initinDietFile(MSEBoxModel *bm);
FILE * initIndividFile(MSEBoxModel *bm);
FILE * initMaxLFile(MSEBoxModel *bm);
FILE * initMortFile(MSEBoxModel *bm);
FILE * initMonbetFile(MSEBoxModel *bm);
FILE * initNetwkFile(MSEBoxModel *bm);
FILE * initNppbFile(MSEBoxModel *bm);
FILE * initPbrFile(MSEBoxModel *bm);
FILE * initPdFile(MSEBoxModel *bm);
FILE * initPhysFile(MSEBoxModel *bm);
FILE * initPopFractFile(MSEBoxModel *bm);
FILE * initProdFile(MSEBoxModel *bm);
FILE * initoffDietFile(MSEBoxModel *bm);
FILE * initOiFile(MSEBoxModel *bm);
FILE * initSoiFile(MSEBoxModel *bm);
FILE * initStockNumFile(MSEBoxModel *bm);
FILE * initStockEPFile(MSEBoxModel *bm);
FILE * initStockSzFile(MSEBoxModel *bm);
FILE * initStockFFile(MSEBoxModel *bm);
FILE * initTLFile(MSEBoxModel *bm);
FILE * initTotBiomFile(MSEBoxModel *bm);
FILE * initTrophSpectraFile(MSEBoxModel *bm);

/* Attribute calculations and write out routines */
void	AtrributeValues(MSEBoxModel *bm, FILE *ofp);
void	CharismaticAttributes(MSEBoxModel *bm, FILE *ofp);
void	FishAttributes(MSEBoxModel *bm, FILE *ofp);
void	FisheriesAttributes(MSEBoxModel *bm, FILE *ofp);
void	InitAttribArray(MSEBoxModel *bm, FILE *ofp);
void	InvertebrateAttributes(MSEBoxModel *bm);
void	RealStomachs(MSEBoxModel *bm, FILE *ofp);
void    TrueDietIndices(MSEBoxModel *bm);
void	TrueValues(MSEBoxModel *bm, FILE *ofp);
void	WriteAttributes(MSEBoxModel *bm, int ij);
void	WriteTrueDietOut(MSEBoxModel *bm, int ij);

/* Attribute files */
FILE * initAFile(MSEBoxModel *bm);
FILE * initAtlFile(MSEBoxModel *bm);
FILE * initBFile(MSEBoxModel *bm);
FILE * initBbFile(MSEBoxModel *bm);
FILE * initBaFile(MSEBoxModel *bm);
FILE * initCFile(MSEBoxModel *bm);
FILE * initDFile(MSEBoxModel *bm);
FILE * initEFile(MSEBoxModel *bm);
FILE * initIFile(MSEBoxModel *bm);
FILE * initinDFile(MSEBoxModel *bm);
FILE * initNetFile(MSEBoxModel *bm);
FILE * initOFile(MSEBoxModel *bm);
FILE * initoffDFile(MSEBoxModel *bm);
FILE * initPhFile(MSEBoxModel *bm);
FILE * initPopFile(MSEBoxModel *bm);
FILE * initPFile(MSEBoxModel *bm);
FILE * initRtFile(MSEBoxModel *bm);
FILE * initSoFile(MSEBoxModel *bm);
FILE * initStEPFile(MSEBoxModel *bm);
FILE * initStFFile(MSEBoxModel *bm);
FILE * initStNumsFile(MSEBoxModel *bm);
FILE * initStSzFile(MSEBoxModel *bm);
FILE * initTFile(MSEBoxModel *bm);
FILE * initTLSFile(MSEBoxModel *bm);
FILE * initRandFile(MSEBoxModel *bm);

/* Numerical matrix solution and minimisation routines */
FPTYPE  amotry(FPTYPE **p, FPTYPE *y, FPTYPE *psum, int ndim, int funkflag, int ihi, int *nfunk,
			 FPTYPE fac, int nchrt, int YrMax, FPTYPE prm_sp, int sp, FILE *ofp);
void    Amoeba(int assessing, int sp, FPTYPE dayt, char* speciesname, FPTYPE **p, FPTYPE *y, int ndim,
			FPTYPE ftol, int itmax, int funkflag, int nchrt, int YrMax, FPTYPE prm_sp,
			int *nfunk, int *ilow, FILE *ofp);
void    AmoebaL(FPTYPE **p, FPTYPE *y, int ndim, FPTYPE ftol, int itmax, int funkflag, int nchrt,
			 int YrMax, FPTYPE prm_sp, int sp, int *nfunk, int *ilow, FILE *ofp);
void    Lubacksub(FPTYPE **a, int n, int *indx, FPTYPE b[]);
void    Ludecomp(FPTYPE **a, int n, int *indx, FPTYPE *d);

/* Assessment routines */
FPTYPE funk(int funkflag, int sp, int nchrt, int ndim, int YrMax, FPTYPE prm_sp, FPTYPE *X, FILE *ofp);

void Assessment_mimic(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, FPTYPE prm_sp,
						   FPTYPE top_pcnt, FPTYPE bot_pcnt, FILE *ofp);
void Classical_Assessment(MSEBoxModel *bm, FILE *ofp);
void Estimate_Other_AssessPrm(MSEBoxModel *bm, int sp, int nid, FILE *ofp);
void Integrated_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, FPTYPE prm_sp,
						   FPTYPE top_pcnt, FPTYPE bot_pcnt, FILE *ofp);
void MSVPA_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, FPTYPE prm_sp,
					  FPTYPE top_pcnt, FPTYPE bot_pcnt, FILE *ofp);
void Schafer_Production_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap,
								   FPTYPE prm_sp, FPTYPE top_pcnt, FPTYPE bot_pcnt, FILE *ofp);
void VPA_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, FPTYPE prm_sp,
					FPTYPE top_pcnt, FPTYPE bot_pcnt, FILE *ofp);

/* VPA specific routines */
void BackCalc(int ndim, int nchrt, int YrMax, FPTYPE prm_sp);
void VPAFunkVal(int ndim, int nchrt, int YrMax, FPTYPE *SS);
void SolveBack(int Yr, int age, int ndim, FPTYPE M_sp);
void SolvePlus(int Yr, int nchrt, int ndim, FPTYPE M_sp);

/* Production model routines */
void ProdCalc(int ndim, int sp, int nchrt, int YrMax, FPTYPE prm_sp, FILE *ofp);
void ProdFunkVal(int ndim, int sp, int nchrt, int YrMax, FPTYPE *SS);

/* Linear regression routines */
void LinearRegression(int funkflag, int sp, FPTYPE *X, int ndim, FPTYPE **P, FPTYPE *Y, int YrMax, int ESTQ, FILE *ofp);
void RegressionCPUEFunkVal(int ndim, int nid, int YrMax, FPTYPE *X, FPTYPE *SS);
void RegressionFunkVal(int ndim, int YrMax, FPTYPE *X, FPTYPE *SS);

/* Percentile calculation */
void CalcPercentile(FPTYPE *EstToSort, FPTYPE *SortedResults, int *SortRank, int nbs, int nchrt,
			   int YrMax);

/* Writing out assessment result routines and files */
void WriteAssessOut(MSEBoxModel *bm, int ij);
void writeAssessResults(FILE *fid, MSEBoxModel *bm, int ij);

/* Writing out random numbers */
void WriteRandom(MSEBoxModel *bm, int numyr, int numsamples);
void writeRandNum(FILE *fid, MSEBoxModel *bm, int numyr, int numsamples);

FILE * initAssessFile(MSEBoxModel *bm);

/* Memory handling routines */
FPTYPE	*****d_alloc5d(long n1, long n2, long n3, long n4, long n5);
FPTYPE	******d_alloc6d(long n1, long n2, long n3, long n4, long n5, long n6);
void	d_free5d(FPTYPE *****ppppp);
void	d_free6d(FPTYPE ******pppppp);

