/*
 *   ateconomic.h is a header file for managemment routines in south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2004
 *
 *   Revisions: 27/10/2004 Created the file
 *
 */

#define	UINT		unsigned int
#define TRUE		1
#define FALSE		0
#define	BOOL		UINT

#define linPI_id    0
#define idd_id		1

#include <sjwlib.h>
#include <atlantisboxmodel.h>

/***********************************************************************************
Modelling variables for control of processes within the model 
*/
extern double ****MargRent, ****pi, ***linearPI, **tot_marg_rent,
	*QuotaRent, *ax, *bx, *portweight, *net_return;

extern int **boats_free, *best_subfleet;

/* External parameters */

extern double cell_vol, H2Otemp, sec_in_tsz, tot_model_area, X_CN;

extern int it_count, waterboundary;

/*************************************************************************************
Model  Parameters 
*/
/* Initialisation arrays - for paramater readins then they are freed */
extern double 	*GVP_ecoeffti, *RevLand_ecoeffti, *Revenue_ecoeffti, *Cost_ecoeffti,
	*Cash_ecoeffti, *Invest_ecoeffti, *CapUtil_ecoeffti, *LeaseQ_ecoeffti,
	*SaleQ_ecoeffti, *TradeQ_ecoeffti, *CostTon_ecoeffti,
	*GVP_escalei, *RevLand_escalei, *Revenue_escalei, *Cost_escalei,
	*Cash_escalei, *Invest_escalei, *CapUtil_escalei, *LeaseQ_escalei,
	*SaleQ_escalei, *TradeQ_escalei, *CostTon_escalei, 
	*GVP_escaleBi, *RevLand_escaleBi, *Revenue_escaleBi, *Cost_escaleBi,
	*Cash_escaleBi, *Invest_escaleBi, *CapUtil_escaleBi, *LeaseQ_escaleBi,
	*SaleQ_escaleBi, *TradeQ_escaleBi, *CostTon_escaleBi,
	*GVP_ethreshi, *RevLand_ethreshi, *Revenue_ethreshi, *Cost_ethreshi,
	*Cash_ethreshi, *Invest_ethreshi, *CapUtil_ethreshi, *LeaseQ_ethreshi,
	*SaleQ_ethreshi, *TradeQ_ethreshi, *CostTon_ethreshi,	
	*GVP_eindtypei, *RevLand_eindtypei, *Revenue_eindtypei, *Cost_eindtypei,
	*Cash_eindtypei, *Invest_eindtypei, *CapUtil_eindtypei, *LeaseQ_eindtypei,
	*SaleQ_eindtypei, *TradeQ_eindtypei, *CostTon_eindtypei,
	*midwcCEP_flageconindi, *jigCEP_flageconindi, *midwcFP_flageconindi,
	*dredgeBFS_flageconindi, *netFD_flageconindi, *netSH_flageconindi,
	*plineFVO_flageconindi, *pseineFVO_flageconindi, *pseineFP_flageconindi,
	*trapBMS_flageconindi, *trapFD_flageconindi, *dtrawlBMS_flageconindi,
	*dtrawlCEP_flageconindi, *dtrawlFD_flageconindi, *dtrawlFDB_flageconindi,
	*dtrawlFDO_flageconindi, *midwcFD_flageconindi, *dseineFDB_flageconindi,
	*dlineFD_flageconindi, *dlineFVS_flageconindi, *dlineSH_flageconindi,
	*diveBG_flageconindi, *pseineFVS_flageconindi, *cullPIN_flageconindi,
	*recfish_flageconindi, *ptrawlPWN_flageconindi, *dtrawlFBP_flageconindi,
	*midwcZL_flageconindi, *trapFDE_flageconindi, *dlineFDE_flageconindi,
	*netFDE_flageconindi, *midwcPWN_flageconindi, *mowMA_flageconindi,
	*midwcCEP_flagtypeindi, *jigCEP_flagtypeindi, *midwcFP_flagtypeindi,
	*dredgeBFS_flagtypeindi, *netFD_flagtypeindi, *netSH_flagtypeindi,
	*plineFVO_flagtypeindi, *pseineFVO_flagtypeindi, *pseineFP_flagtypeindi,
	*trapBMS_flagtypeindi, *trapFD_flagtypeindi, *dtrawlBMS_flagtypeindi,
	*dtrawlCEP_flagtypeindi, *dtrawlFD_flagtypeindi, *dtrawlFDB_flagtypeindi,
	*dtrawlFDO_flagtypeindi, *midwcFD_flagtypeindi, *dseineFDB_flagtypeindi,
	*dlineFD_flagtypeindi, *dlineFVS_flagtypeindi, *dlineSH_flagtypeindi,
	*diveBG_flagtypeindi, *pseineFVS_flagtypeindi, *cullPIN_flagtypeindi,
	*recfish_flagtypeindi, *ptrawlPWN_flagtypeindi, *dtrawlFBP_flagtypeindi,
	*midwcZL_flagtypeindi, *trapFDE_flagtypeindi, *dlineFDE_flagtypeindi,
	*netFDE_flagtypeindi, *midwcPWN_flagtypeindi, *mowMA_flagtypeindi;

/**************************************************************************
  Function prototypes 
*/

/* Initialisation routines */
int		readModelEconParameter(MSEBoxModel *bm, char *filename);

double	readEconValue(int localecotest, FILE *infile, int entry_type, char *valueName);

void	FreeEconParamArrays(MSEBoxModel *bm);
void	InitialiseEconArrays(MSEBoxModel *bm);
void	InitialiseSubfleets(MSEBoxModel *bm, FILE *llogfp);
void	readEconTimeSeries(char *name, char *tsname, char *t_units, FisheryTimeSeries **ts);

/* Economic model routines */
void	Allocate_Catch(MSEBoxModel *bm, FILE *llogfp);
void	Allocate_Final_Effort(MSEBoxModel *bm, FILE *llogfp);
void	Annual_Effort_Schedule(MSEBoxModel *bm, FILE *llogfp);
void	Annual_Quota_Allocation(MSEBoxModel *bm, FILE *llogfp);
void	Consolidate_Allowed_Catches(MSEBoxModel *bm, FILE *llogfp);
void	Economic_Response(MSEBoxModel *bm, FILE *llogfp);
void	Monthly_Effort_Schedule(MSEBoxModel *bm, FILE *llogfp);
void	Quota_trade(MSEBoxModel *bm, FILE *llogfp);
void	Total_Catch_Value(MSEBoxModel *bm, FILE *llogfp);
void	Total_Quota_Price(MSEBoxModel *bm, FILE *llogfp);
void	trade(MSEBoxModel *bm, int sp, int month, int buyernf, int buyerns, int sellernf, int sellerns, double demand,
			  double supply, int buyerMonth, int sellerMonth, double max_month_effort, FILE *llogfp);
void	Update_Vessel_Numbers(MSEBoxModel *bm, FILE *llogfp);

/* Economic indicator calculation routines */
double	EconIndCalc(MSEBoxModel *bm, int nf, int ns, int econind_id, int ecolharvind_id);

void	Dynamic_Econ_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Expected_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Profit_Dependent_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Simple_Econ_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp);
void	Output_Econ_Indx(MSEBoxModel *bm);
void    Output_Econ_Meas(MSEBoxModel *bm);
void    Output_Port_Meas(MSEBoxModel *bm);
void	Update_Econ_Indx(MSEBoxModel *bm, FILE *llogfp);
void	Update_Port_Indx(MSEBoxModel *bm, FILE *llogfp);
void	writeEconInd(FILE *fid, MSEBoxModel *bm);
void    writeEconMeas(FILE *fid, MSEBoxModel *bm);
void    writePortMeas(FILE *fid, MSEBoxModel *bm);

/* Output files */
FILE * initEconIndFile(MSEBoxModel *bm);
FILE * initEconMeasFile(MSEBoxModel *bm);
FILE * initPortMeasFile(MSEBoxModel *bm);

/* Numerical routines */
void	quicksort_dir(double *x, double *bx, int n, int ascendflag);