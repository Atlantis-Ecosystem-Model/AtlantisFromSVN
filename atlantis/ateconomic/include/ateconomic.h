/**
 * \defgroup ateconomic ateconomic
 *
 * The economic module of Atlantis
 *
 *
 */
/**
 *   ateconomic.h is a header file for management routines in south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2004
 *
 *   Revisions: 27/10/2004 Created the file
 *
 *   28-10-2009 Bec Gorton
 *   The following arrays were moved into the atHarvestModule:
 *   	SELchange
 *   	Qchange
 *    	Pchange
 *		SWEPTchange
 *		DISCRDchange
 *
 */


#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

#define linPI_id    0
#define idd_id		1

#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atlantisutil.h>
#include "atHarvestLib.h"

/***********************************************************************************
Modelling variables for control of processes within the model
*/
extern FPTYPE ****pi, ****friendship_netwk, ****RegCatch, ***linearPI, ***prop_tow_time,
	**tot_marg_rent, **totland,	**tot_cumcatch, **quota_left, ***net_return,
	*ax, *bx, *cx,  *dx, *ex, *portweight, *maxTargetCatch, *all_pi, *max_demand, *any2spare,
	*old_effort, *new_effort, *orig_pi, *raw_pi, *tradeable_quota, *quota_check;

extern int **boats_free, **boats_new, *best_subfleet, *tempTarget, *redo_effort;

/* External parameters */
extern FPTYPE H2Otemp, tot_model_area, X_CN, k_avgcatch, k_varcatch;

extern int it_count, waterboundary, flagcatch, flaglbs;

//extern FPTYPE  ****DISCRDchange;

FPTYPE k_initEffortThresh;

extern char ** EconIndicatorInputNames;
extern char ** entryInputNames;
extern char **econInputNames;

extern char *monthStrings[];

/*************************************************************************************
Model  Parameters
*/
/**************************************************************************
  Function prototypes
*/

/* Initialisation routines */
int		readModelEconParameter(MSEBoxModel *bm, char *filename, FILE *llogfp);

FPTYPE	readEconValue(int localecotest, FILE *infile, int entry_type, char *valueName);

void	FreeEconParamArrays(MSEBoxModel *bm);
void	InitialiseSubfleets(MSEBoxModel *bm, FILE *llogfp);
void	readEconTimeSeries(char *name, char *tsname, char *t_units, FisheryTimeSeries **ts);
void 	freeEconTimeSeries(FisheryTimeSeries **ts);

/* Economic model routines */
void	Allocate_Catch(MSEBoxModel *bm, FILE *llogfp);
void	Allocate_Final_Effort(MSEBoxModel *bm, FILE *llogfp);
void	Annual_Effort_Schedule(MSEBoxModel *bm, FILE *llogfp);
void	Annual_Quota_Allocation(MSEBoxModel *bm, FILE *llogfp);
void	Consolidate_Allowed_Catches(MSEBoxModel *bm, FILE *llogfp);
void	Economic_Response(MSEBoxModel *bm, FILE *llogfp);
void	Get_Fish_Prices(MSEBoxModel *bm, FILE *llogfp);
void    Marginal_Profit_Calc(MSEBoxModel *bm, FILE *llogfp);
void	Marginal_Rent_Calc(MSEBoxModel *bm, FILE *llogfp);
void	Monthly_Effort_Schedule(MSEBoxModel *bm, FILE *llogfp);
void	Quota_trade(MSEBoxModel *bm, FILE *llogfp);
void	Total_Catch_Value(MSEBoxModel *bm, FILE *llogfp);
void	Total_Quota_Price(MSEBoxModel *bm, FILE *llogfp);
void	trade(MSEBoxModel *bm, int sp, int month, int buyernf, int buyerns, int sellernf, int sellerns, FPTYPE demand,
			  FPTYPE supply, int buyerMonth, int sellerMonth, FPTYPE max_month_effort, FPTYPE *remain_demand,
			  FPTYPE *remain_supply, FILE *llogfp);
void	Effort_Quota_trade(MSEBoxModel *bm, FILE *llogfp);
void	Update_Vessel_Numbers(MSEBoxModel *bm, FILE *llogfp);

/* Economic indicator calculation routines */
FPTYPE  EconIndCalc(MSEBoxModel *bm, int nf, int ns, int econind_id, int ecolharvind_id, int actharvind_id);

void	Dynamic_Econ_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Expected_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Profit_Dependent_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Simple_Econ_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Update_Econ_Indx(MSEBoxModel *bm, FILE *llogfp);
void	Update_Port_Indx(MSEBoxModel *bm, FILE *llogfp);
void	writeEconInd(FILE *fid, MSEBoxModel *bm);
void    writeEconMeas(FILE *fid, MSEBoxModel *bm);
void	writeEffortScehdule(FILE *fid, MSEBoxModel *bm);
void    writePortMeas(FILE *fid, MSEBoxModel *bm);
void	writePrices(FILE *fid, MSEBoxModel *bm);
void	writeQuotaAlloc(FILE *fid, MSEBoxModel *bm, FILE *llogfp);
void	writeRealEffortScehdule(FILE *fid, MSEBoxModel *bm);
void	writeTemporalCatches(FILE *fid, MSEBoxModel *bm);
void	writeTrades(FILE *fid, MSEBoxModel *bm);
void	writeTradeMatrix(FILE *fid, MSEBoxModel *bm, FILE *llogfp);

/* Output files */
FILE * initEconIndFile(MSEBoxModel *bm);
FILE * initEconMeasFile(MSEBoxModel *bm);
FILE * initEffortScheduleFile(MSEBoxModel *bm);
FILE * initPortMeasFile(MSEBoxModel *bm);
FILE * initPriceFile(MSEBoxModel *bm);
FILE * initQuotaAllocFile(MSEBoxModel *bm);
FILE * initRealEffortScheduleFile(MSEBoxModel *bm);
FILE * initTemporalCatchFile(MSEBoxModel *bm);
FILE * initTradesFile(MSEBoxModel *bm);
FILE * initTradeMatrixFile(MSEBoxModel *bm);


/* Numerical routines */
void	quicksort_dir(double *x, double *bbx, double *ccx, double *ddx, double *eex, int n, int ascendflag);



void allocateEconomicStruct(MSEBoxModel *bm);
void freeEconomicStruct(MSEBoxModel *bm);
