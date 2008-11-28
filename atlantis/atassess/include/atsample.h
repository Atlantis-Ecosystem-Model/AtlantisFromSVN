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

extern double ***initVERTinfo;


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

extern double **aprm;
extern double *avginvsze;
extern double *contribvert;
extern double *CONii;
extern double **detrit_import;
extern double **dietpref;
extern double *DiscardFate;
extern double *limaxi;
extern double **lwprm;

//extern double *pZSi;
//extern double *pZMi;
//extern double *pZLi;
//extern double *pZGi;
//extern double *pCEPi;
//extern double *pPWNi;
//extern double *pBOi;
//extern double *pBDi;
//extern double *pBCi;
//extern double *pBFSi;
//extern double *pBFFi;
//extern double *pBFDi;
//extern double *pBMSi;
//extern double *pBMLi;
//extern double *pBMDi;
//extern double *pBGi;
//extern double *pFPLi;
//extern double *pFPSi;
//extern double *pFVDji;
//extern double *pFVDai;
//extern double *pFVSji;
//extern double *pFVSai;
//extern double *pFVTji;
//extern double *pFVTai;
//extern double *pFVOji;
//extern double *pFVOai;
//extern double *pFVBji;
//extern double *pFVBai;
//extern double *pFMMji;
//extern double *pFMMai;
//extern double *pFMNji;
//extern double *pFMNai;
//extern double *pFBPji;
//extern double *pFBPai;
//extern double *pFDDji;
//extern double *pFDDai;
//extern double *pFDSji;
//extern double *pFDSai;
//extern double *pFDBji;
//extern double *pFDBai;
//extern double *pFDCji;
//extern double *pFDCai;
//extern double *pFDOji;
//extern double *pFDOai;
//extern double *pFDEji;
//extern double *pFDEai;
//extern double *pFDFji;
//extern double *pFDFai;
//extern double *pSHBji;
//extern double *pSHBai;
//extern double *pSHDji;
//extern double *pSHDai;
//extern double *pSHPji;
//extern double *pSHPai;
//extern double *pSHRji;
//extern double *pSHRai;
//extern double *pSSKji;
//extern double *pSSKai;
//extern double *pSBji;
//extern double *pSBai;
//extern double *pSPji;
//extern double *pSPai;
//extern double *pREPji;
//extern double *pREPai;
//extern double *pPINji;
//extern double *pPINai;
//extern double *pWDGji;
//extern double *pWDGai;
//extern double *pWHTji;
//extern double *pWHTai;
//extern double *pWHBi;

extern double **qprm;
extern double *Rmax;

/* Data storage arrays */
extern double *samplearea;
extern double *totalarea;
extern double *zonearea;

extern double **biolbiom;
extern double **bioleat;
extern double **biolprod;
extern double ****biolVERTinfo;
extern double **phys;
extern double **physprocess;

/* Sample storage arrays */
extern double *****individVERTinfo;
extern double ****invstockinfo;
extern double ***pop_fraction;
extern double ***samplebiom;
extern double ***sampleeat;
extern double ***samplephys;
extern double ***sampleprocess;
extern double ***sampleprod;
extern double ****stockinfo;

/* Fisheries data arrays */
extern double *****agebins;
extern double *****agelengthkey;
extern double *****fishery;
extern double **samplenums;
extern double ******sizebins;

/* Diet info arrays */
extern double **inshorediet;
extern double **intruediet;
extern double **offshorediet;
extern double **offtruediet;
extern double **totareadiet;
extern double **tottruediet;
extern double **TL;
extern double **trueTL;

/* Data processing arrays */
extern double **altavailfood;
extern double **availfood;
extern double ***biom;
extern double ***globalnums;
extern double ***oldbaby;
extern double **nums;
extern double *totn;
extern double ***totnums;
extern double **totsamplebiom;

/* Network calculation arrays */
extern double **biomnetwk;
extern double **eatnetwk;
extern double **exportnetwk;
extern double **importnetwk;
extern double **mortnetwk;
extern double **prodnetwk;
extern double **respnetwk;

/* Indice calculation arrays */
extern int    **divsp;
extern int    **divfn;
extern int    ****nsq;
extern int    *numsort;
extern int    *permpivot;
extern int	   **stomachs;

extern double **coefftmat;
extern double ***cvsample;
extern double *food;
extern double *fooditems;
extern double **globalfledge;
extern double **globalpd;
extern double **mineat;
extern double **oi;
extern double **PBRglobal;
extern double *rhsmat;
extern double *zasum;

/* Indices arrays */
extern double **avgtl;
extern double *cvt;
extern double ***endnums;
extern double ***endnumsbig;
extern double *disrate;
extern double **fledge;
extern double **habindx;
extern double **max_lngth;
extern double **monbet;
extern double **netwkindx;
extern double *nppb;
extern double **PBRcat;
extern double **pd;
extern double **pdcat;
extern double ***pelbin;
extern double **sedbin;
extern double *soi;
extern double ***trophspect;

extern int    **divindx;

/* Asessment arrays */
extern double *BootResu;
extern double **CData;
extern double *CTData;
extern double **CPUEtrend;
extern double **F;
extern double **IData;
extern double *ITData;
extern double **IDatahat;
extern double **NEst;
extern double ***NResult;
extern double **num_nyr;
extern double **P;
extern double **PP;
extern double **Resu;
extern double *ResultToSort;
extern double *ResultSorted;
extern double *X;
extern double *XX;
extern double *Y;
extern double *YY;
extern double ****zoneVERTpopratio;

extern int *nbsSort;

/* Extra calculation arrays */
extern int *checkedz;

/* Global parameters */
double SSmin;

int    flagphys, flaginvpbiom, flagepibiom, flaginfbiom, flagdetbiom, flagverts,
	   flagprod, flageat, flagcatch, flageffort, flagdiscrd, flagcount, flagcurve,
	   flagprms, flagage, flagfishbiom, K_num_stomaches;

double k_avgsalt, k_avgphys, k_avgnuts, k_avgprocs, k_avgphytl, k_avgphyts,
	   k_avgzoops, k_avgzoopl, k_avgcep, k_avgpbact, k_avgsbact,
	   k_avginfs, k_avginfl, k_avgepif1, k_avgepif2, k_avgppben, k_avgrdet,
	   k_avgldet, k_avgpelpp, k_avgzoopp, k_avgcepp, k_avgpbactp,
       k_avgsbactp, k_avginfsp, k_avginflp, k_avgepi1p, k_avgepi2p, k_avgbenpp,
	   k_avgzoopeat, k_avgcepeat, k_avgpbacteat, k_avgsbacteat, k_avginfseat,
	   k_avginfleat, k_avgepi1eat, k_avgepi2eat, k_avgweight, k_avgprodn,
	   k_avgeat, k_avgdiscrd, k_avgcount, k_avgcatch, k_avgeffort,
	   k_avgtdiscrd, k_avgcobs, k_avgcurve, k_avgprms, k_avgage, k_avgfish;

double k_varsalt, k_varphys, k_varnuts, k_varprocs, k_varphytl, k_varphyts,
	   k_varzoops, k_varzoopl, k_varcep, k_varpbact, k_varsbact,
	   k_varinfs, k_varinfl, k_varepif1, k_varepif2, k_varppben, k_varrdet,
	   k_varldet, k_varpelpp, k_varzoopp, k_varcepp, k_varpbactp,
       k_varsbactp, k_varinfsp, k_varinflp, k_varepi1p, k_varepi2p, k_varbenpp,
	   k_varzoopeat, k_varcepeat, k_varpbacteat, k_varsbacteat, k_varinfseat,
	   k_varinfleat, k_varepi1eat, k_varepi2eat, k_varweight, k_varprodn,
	   k_vareat, k_vardiscrd, k_varcount, k_varcatch, k_vareffort, k_vartdiscrd,
	   k_varcobs, k_varcurve, k_varprms, k_varage, k_varfish;

double TINY, minpool;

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
double  GetLength(double w, int i);
double  GetWeight(double l, int i);
void	LengthAgeKey(int z, int i, int ni, double l, int c, int cmax, double n, int id);
double  Selectivity(double li, int i, double av, int err, FILE *ofp);
void    SortLengthWeight(int casetype, int flag, int ni, int z, int i, int fishery_id, double l, double num, double w, int ci,
					  int id, int *lengthclass, FILE *ofp);

/* Diet sampDemersal_DC routines */
void    CalculateTrophicLevels(MSEBoxModel *bm, double **tl, double **indiet, double **offdiet,
							   double **totdiet, FILE *ofp);
void    Multinomial(int n, double *p, int **count, int m, int pred);
void    setPreferenceMatrix(MSEBoxModel *bm, FILE *ofp);
void    SetupAvailfood(MSEBoxModel *bm, int b, FILE *ofp);
void    YearOfStomach(MSEBoxModel *bm, FILE *ofp);

/* Ecological indicator routines */
void    CalcABC(MSEBoxModel *bm, int z, int id);
void    CalcAvgtl(MSEBoxModel *bm, double **tl, int id, FILE *ofp);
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
void	CalcOI(MSEBoxModel *bm, double **tl, double **indiet, double **offdiet, double **totdiet);
void    CalcReprodSuccess(MSEBoxModel *bm, int z, int id, FILE *ofp);
void    CalcSizeMatureAndCondn(MSEBoxModel *bm, int z, int id, FILE *ofp);
void	CalcSizeSpectra(MSEBoxModel *bm, int z, int id);
void    CalcSOI(MSEBoxModel *bm, int z, int id, FILE *ofp);
void	CalcTotalPP(MSEBoxModel *bm, int z);
void    CalcTrophicSpectra(MSEBoxModel *bm, double **tl, int id);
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
void	writeinDiets(FILE *fid, MSEBoxModel *bm, int ij, double **indiet);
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
void	writeoffDiets(FILE *fid, MSEBoxModel *bm, int ij, double **offdiet);
void	writeOis(FILE *fid, MSEBoxModel *bm, int ij);
void	writeSois(FILE *fid, MSEBoxModel *bm, int ij);
void    writeStockEP(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeStockF(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeStockNums(FILE *fid, MSEBoxModel *bm, int ij, int id);
void    writeStockSize(FILE *fid, MSEBoxModel *bm, int ij, int id);
void	writeTLs(FILE *fid, MSEBoxModel *bm, int ij, double **tl);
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
double  amotry(double **p, double *y, double *psum, int ndim, int funkflag, int ihi, int *nfunk,
			 double fac, int nchrt, int YrMax, double prm_sp, int sp, FILE *ofp);
void    Amoeba(int assessing, int sp, double dayt, char* speciesname, double **p, double *y, int ndim,
			double ftol, int itmax, int funkflag, int nchrt, int YrMax, double prm_sp,
			int *nfunk, int *ilow, FILE *ofp);
void    AmoebaL(double **p, double *y, int ndim, double ftol, int itmax, int funkflag, int nchrt,
			 int YrMax, double prm_sp, int sp, int *nfunk, int *ilow, FILE *ofp);
void    Lubacksub(double **a, int n, int *indx, double b[]);
void    Ludecomp(double **a, int n, int *indx, double *d);

/* Assessment routines */
double funk(int funkflag, int sp, int nchrt, int ndim, int YrMax, double prm_sp, double *X, FILE *ofp);

void Assessment_mimic(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp,
						   double top_pcnt, double bot_pcnt, FILE *ofp);
void Classical_Assessment(MSEBoxModel *bm, FILE *ofp);
void Estimate_Other_AssessPrm(MSEBoxModel *bm, int sp, int nid, FILE *ofp);
void Integrated_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp,
						   double top_pcnt, double bot_pcnt, FILE *ofp);
void MSVPA_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp,
					  double top_pcnt, double bot_pcnt, FILE *ofp);
void Schafer_Production_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap,
								   double prm_sp, double top_pcnt, double bot_pcnt, FILE *ofp);
void VPA_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp,
					double top_pcnt, double bot_pcnt, FILE *ofp);

/* VPA specific routines */
void BackCalc(int ndim, int nchrt, int YrMax, double prm_sp);
void VPAFunkVal(int ndim, int nchrt, int YrMax, double *SS);
void SolveBack(int Yr, int age, int ndim, double M_sp);
void SolvePlus(int Yr, int nchrt, int ndim, double M_sp);

/* Production model routines */
void ProdCalc(int ndim, int sp, int nchrt, int YrMax, double prm_sp, FILE *ofp);
void ProdFunkVal(int ndim, int sp, int nchrt, int YrMax, double *SS);

/* Linear regression routines */
void LinearRegression(int funkflag, int sp, double *X, int ndim, double **P, double *Y, int YrMax, int ESTQ, FILE *ofp);
void RegressionCPUEFunkVal(int ndim, int nid, int YrMax, double *X, double *SS);
void RegressionFunkVal(int ndim, int YrMax, double *X, double *SS);

/* Percentile calculation */
void CalcPercentile(double *EstToSort, double *SortedResults, int *SortRank, int nbs, int nchrt,
			   int YrMax);

/* Writing out assessment result routines and files */
void WriteAssessOut(MSEBoxModel *bm, int ij);
void writeAssessResults(FILE *fid, MSEBoxModel *bm, int ij);

/* Writing out random numbers */
void WriteRandom(MSEBoxModel *bm, int numyr, int numsamples);
void writeRandNum(FILE *fid, MSEBoxModel *bm, int numyr, int numsamples);

FILE * initAssessFile(MSEBoxModel *bm);

/* Memory handling routines */
double	*****d_alloc5d(long n1, long n2, long n3, long n4, long n5);
double	******d_alloc6d(long n1, long n2, long n3, long n4, long n5, long n6);
void	d_free5d(double *****ppppp);
void	d_free6d(double ******pppppp);

