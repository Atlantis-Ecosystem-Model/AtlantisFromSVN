/**
 * Code to allocate and free the RBCstructure data structures.
 *
 *
 *
 */

#include <stdarg.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include "atsample.h"
#include <convertXML.h>

/**
 * Allocate the Tier assessment data structures.
 */
int Tier_Assessment_Allocate(MSEBoxModel *bm) {

	int groupIndex;
	int nYears;
	int nFuture = bm->RBCestimation.nFuture;
	int nPast;
	int nFtier3;
	int AccumAge;
	int sp_maxAge;
	int sp_cCsel;
	int nLen;

	// Need to read in from somewhere */

	bm->RBCestimation.RBCspeciesArray = (RBCarrays *) malloc(sizeof(RBCarrays) * bm->K_num_tot_sp);
	bm->RBCestimation.RBCspeciesParam = Util_Alloc_Init_2D_Double(num_rbc_species_params_id, bm->K_num_tot_sp, 0.0);

	/* Allocate the arrays in the RBCspeciesArray structure */

	for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {
		/* Length attributes */
		bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id] = bm->K_num_size;
		nLen = (int)bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];

		/* Hack for testing purposes */
		bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id] = 1915;
		bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id] = 2008;
		nPast = bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id] - bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id] + 1;
		nYears = nFuture + nPast;

		/* Model structure */
		bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id] = bm->K_num_fisheries;
		bm->RBCestimation.RBCspeciesArray[groupIndex].Ia = Util_Alloc_Init_2D_Int(bm->K_num_reg, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Future_catchprop = Util_Alloc_Init_1D_Double(bm->K_num_reg, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].LenBin = Util_Alloc_Init_1D_Double((int)bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id], 0.0);
	    //bm->RBCestimation.RBCspeciesArray[groupIndex].Lambda0 = Util_Alloc_Init_2D_Double(bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);

		/* Biological parameters */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Lengths;    		/* Mid-point of length bins */

		/* Should be number of stock but in the SS3 info code the number of stock is always 1 */
		bm->RBCestimation.RBCspeciesArray[groupIndex].CvLA0 = Util_Alloc_Init_2D_Double(bm->K_num_sexes, bm->K_num_reg, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CvLAmax = Util_Alloc_Init_2D_Double(bm->K_num_sexes, bm->K_num_reg, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Fecund = Util_Alloc_Init_3D_Double(nYears+2, bm->K_num_max_cohort, bm->K_num_stocks_per_sp, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].MeanLenAge =  Util_Alloc_Init_4D_Double(nYears+2, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].MeanWtAge = Util_Alloc_Init_4D_Double(nYears+2, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].MidWtAge = Util_Alloc_Init_4D_Double(nYears+2, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Mzero = Util_Alloc_Init_3D_Double(bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Movrate = Util_Alloc_Init_3D_Double(bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].SigmaLenAge = Util_Alloc_Init_4D_Double(nYears+2, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].WtLen = Util_Alloc_Init_3D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id], bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_a = Util_Alloc_Init_2D_Double(bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_b = Util_Alloc_Init_2D_Double(bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].MoveProb

		bm->RBCestimation.RBCspeciesArray[groupIndex].VBLinf = Util_Alloc_Init_3D_Double(nYears, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);  // Should it actually be this to be general?
		bm->RBCestimation.RBCspeciesArray[groupIndex].VBk = Util_Alloc_Init_3D_Double(nYears, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].VBt0 = Util_Alloc_Init_3D_Double(nYears, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].Xsa = Util_Alloc_Init_4D_Double(bm->K_num_reg, bm->K_num_reg, bm->K_num_max_cohort, bm->K_num_sexes, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Xmove = Util_Alloc_Init_5D_Double(bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_reg, bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);

		/* Exploitation-related quantities */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Calc_catch = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].RetCatch = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].TotCatch = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Uage = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Ufleet = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);

		/* Selectivity */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].CorSel = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].CorDevSel = Util_Alloc_Init_3D_Double(nLen, nLen, bm->K_num_fisheries, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].DevSel = Util_Alloc_Init_3D_Double(nYears, nLen, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen = Util_Alloc_Init_5D_Double(nLen, nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].HiLenBin = Util_Alloc_Init_1D_Double(nLen, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin = Util_Alloc_Init_1D_Double(nLen, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].SelAge = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen = Util_Alloc_Init_3D_Double(nYears, nLen, bm->K_num_fisheries, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].VarDevSel = Util_Alloc_Init_1D_Double(nLen, 0.0);

		/* Retention */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].AgeRetain = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_stocks_per_sp, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscardType = Util_Alloc_Init_1D_Double(nLen, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain = Util_Alloc_Init_3D_Double(nYears, nLen, bm->K_num_fisheries, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].RetGamma = Util_Alloc_Init_3D_Double(3, nYears, bm->K_num_fisheries, 0.0);

		// Recruitment
		//bm->RBCestimation.RBCspeciesArray[groupIndex].CorRecDevs = Util_Alloc_Init_2D_Double(bm->K_num_reg, bm->K_num_reg, 0.0);     /* Correlation of rec resids among regions */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].FracRec = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_reg, 0.0);       /* Expected fraction of age0's by stock assigned to regions through time */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].HaveRecDev = Util_Alloc_Init_2D_Int(nYears, bm->K_num_reg, 0.0);    	/* Flag if have recruitment dev this year (1=y,0=n) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Hsteep = Util_Alloc_Init_1D_Double(bm->K_num_stocks_per_sp, 0.0);         /* Steepness */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].Recruits = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);     /* No of recuits by stock, area and time */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].RecDevs = Util_Alloc_Init_2D_Double(nYears, bm->K_num_reg, 0.0);       /* Recruitment deviations by region and time */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].R0 = Util_Alloc_Init_1D_Double(bm->K_num_stocks_per_sp, 0.0);             /* Unfished recruitment by stock */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Rshift = Util_Alloc_Init_1D_Double(bm->K_num_stocks_per_sp, 0.0);         /* Equilibrium recruitment at regime shift */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].SigmaR = Util_Alloc_Init_1D_Double(nYears, 0.0);         /* sigmaR at time t */
		//double *SB0 = Util_Alloc_Init_1D_Double(nLen, 0.0);          /* Pre-exploitation spawning biomass - commented out by Sally */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].Transition = Util_Alloc_Init_2D_Int(4, 4, 0.0);  		/* Rec dev transition matrix for blue grenadier */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].TransCol = Util_Alloc_Init_1D_Int(4, 0.0);       		/* Transition matrix column sums */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].VarRecDevs = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_reg, 0.0);    /* Variance-covariance matrix of the recruitment devs */

		/* Temporary globals for passing information */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].GrangerM = Util_Alloc_Init_2D_Double(500, 500, 0.0);

		/* Data generation */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].AgeFuture = Util_Alloc_Init_1D_Int(3, 0.0);          /* Flag for  future age  data (retained, whole, discard) */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].AgeN = Util_Alloc_Init_1D_Int(3, 0.0);               /* Sample size of age comps  (retained, whole, discard) */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].AgeYears = Util_Alloc_Init_2D_Int(3, nYears, 0.0);          /* Flags which years for which to generate age comps (retained, whole, discard) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].AgeFltYr = Util_Alloc_Init_3D_Int(nYears, bm->K_num_fisheries, 3, 0.0);         /* Flags AF years, fleets in past (r,w,d) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].AgeComp = Util_Alloc_Init_5D_Int(bm->K_num_max_cohort, 4, nYears, bm->K_num_sexes, bm->K_num_fisheries, 0);        /* Generated age composition data */
		bm->RBCestimation.RBCspeciesArray[groupIndex].AFss = Util_Alloc_Init_4D_Int(4, nYears, bm->K_num_sexes, bm->K_num_fisheries, 0);

		//	bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEfuture = Util_Alloc_Init_1D_Int(bm->K_num_fisheries, 0.0);         /* Flag for future CPUE by fleet */
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears = Util_Alloc_Init_3D_Int(nYears, bm->K_num_reg, bm->K_num_fisheries, 0);    /* Flags which years (by fleet, region) for which to generate cpue */
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEqmu = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEpow = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEq = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData = Util_Alloc_Init_4D_Double(2, nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].DiscFuture = Util_Alloc_Init_1D_Int(bm->K_num_fisheries, 0.0);	     /* Flag for future discard by fleet */
		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears = Util_Alloc_Init_2D_Int(nYears, bm->K_num_fisheries, 0);		/* Flags which years (by fleet) for which to generate discards to feed to/from SS3 */

		//	bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFuture = Util_Alloc_Init_1D_Int(4, 0.0);       /* Flag for future length data (retained, whole, discard) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].LengthN = Util_Alloc_Init_1D_Int(4, 0);					  /* Sample size of length comps  (retained, whole, discard) */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears = Util_Alloc_Init_2D_Int(nYears, 4, 0);;       /* flags which years for which to generate length comps (retained, whole, discard) */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr = Util_Alloc_Init_3D_Int(nYears, bm->K_num_fisheries, 4, 0);      /* Flags LF years, fleets in past (r,w,d) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears = Util_Alloc_Init_2D_Int(nYears, 4, 0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr = Util_Alloc_Init_3D_Int(nYears, bm->K_num_fisheries, 4, 0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].LenComp = Util_Alloc_Init_5D_Int(nLen, 4, nYears, bm->K_num_sexes, bm->K_num_fisheries, 0);        /* Generated length composition data */
		bm->RBCestimation.RBCspeciesArray[groupIndex].LFss = Util_Alloc_Init_4D_Int(4, nYears, bm->K_num_sexes, bm->K_num_fisheries, 0);

		/* Assessment specifications */
		bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id] = FunctGroupArray[groupIndex].numCohorts * FunctGroupArray[groupIndex].speciesParams[AgeClassSize_id];
		AccumAge = bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id] + ceil(bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id] / 4.0); // accumulator age used in SS
		bm->RBCestimation.RBCspeciesParam[groupIndex][AccumAge_id] = AccumAge;
		bm->RBCestimation.RBCspeciesArray[groupIndex].Ageing_error =  Util_Alloc_Init_1D_Double(AccumAge, 0.0);;     /* Aging error matrix. dimensions 0..AccumAge (SS data file) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Mortality = Util_Alloc_Init_1D_Double(bm->K_num_sexes, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_SelInflect = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_SelWidth = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_RetInflect = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_RetSlope = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Tier3_Linf = Util_Alloc_Init_1D_Double(bm->K_num_sexes, 0.0);       /* Linf input for tier 3 (from table 1 in Neil's tier 3 document) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Tier3_k = Util_Alloc_Init_1D_Double(bm->K_num_sexes, 0.0);          /* k input for tier 3 */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Tier3_t0 = Util_Alloc_Init_1D_Double(bm->K_num_sexes, 0.0);         /* t0 input for tier 3 */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Tier5_Bstart = Util_Alloc_Init_1D_Double(4, 0.0);     /* Initial B for surplus production model */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Tier5_r = Util_Alloc_Init_1D_Double(4, 0.0);          /* Initial r (and bounds) for surplus production model */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].Tier5_K = Util_Alloc_Init_1D_Double(4, 0.0);          /* Initial K (B0) for surplus production model */
		bm->RBCestimation.RBCspeciesArray[groupIndex].T5_removal = Util_Alloc_Init_1D_Double(nYears, 0.0);       /* Total removals by year */
		bm->RBCestimation.RBCspeciesArray[groupIndex].TAC_mult = Util_Alloc_Init_1D_Double(nYears + nFuture, 0.0); 		  /* Multiplier on the TAC - vector over future years */

		nFtier3 = (int)(1000 * bm->RBCestimation.RBCspeciesParam[groupIndex][Tier3_maxF_id]);
		bm->RBCestimation.RBCspeciesArray[groupIndex].T5_Fval = Util_Alloc_Init_1D_Double(nFtier3, 0.0);          /* Fvals for Tier 5 avlen method */
		bm->RBCestimation.RBCspeciesArray[groupIndex].T5_Avlen_atF = Util_Alloc_Init_1D_Double(nFtier3, 0.0);    /* Average length at F for Tier 5 avlen method */

		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_CPUE = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);      /* Variance adjustment for CPUE (SS control file) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_discard = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);   /* Variance adjustment for discards (SS control file) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_length = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);    /* Variance adjustment for length (SS control file) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_age = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);       /* Variance adjustment for age (SS control file) */

		/* Derived quantities */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Num = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_reg, bm->K_num_stocks_per_sp, 0);         /* Number of animals stock j, sex s, age a, region r */

		bm->RBCestimation.RBCspeciesArray[groupIndex].RetVulBio = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0); /* Retainable vulnerable biomass by fleet,region,time */
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].RetVulBio_byall = Util_Alloc_Init_6D_Int(nYears, bm->K_num_max_cohort, bm->K_num_sexes, bm->K_num_fisheries, bm->K_num_reg, bm->K_num_stocks_per_sp, 0);  /* Retainable vulnerable biomass by stock, region, fleet, sex, age, time */

		bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero_shift = Util_Alloc_Init_2D_Double(bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero = Util_Alloc_Init_2D_Double(bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].SpawnBio = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_stocks_per_sp, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].VulBio = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, bm->K_num_fisheries, 0.0);        /* Vulnerable biomass by fleet, region, time */

		/* HSF implementation */
		sp_maxAge = bm->RBCestimation.RBCspeciesParam[groupIndex][Tier3_maxage_id];
		sp_cCsel = bm->RBCestimation.RBCspeciesParam[groupIndex][CCsel_years_id];
		bm->RBCestimation.RBCspeciesArray[groupIndex].Obsageprop = Util_Alloc_Init_2D_Double(sp_maxAge, sp_cCsel, 0.0);      /* Global used to pass information to minimisation routine in Tier 3 calculations */
		//	double **Xi;              /* TAC allocation parameter xi by fleet and region */
		//	double **Psi;             /* TAC allocation parameter psi by fleet and region */
		//	double **Zeta;            /* TAC allocation parameter zeta by fleet and region */

	}
	return 0;
}

/**
 * Free the Tier assessment data structures.
 */
int Tier_Assessment_Free(MSEBoxModel *bm) {

	int groupIndex;

	for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Future_catchprop)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Future_catchprop);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CvLA0)
			free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].CvLA0);
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CvLAmax)
			free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].CvLAmax);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Fecund)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].Fecund);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].MeanWtAge)
			free4d(bm->RBCestimation.RBCspeciesArray[groupIndex].MeanWtAge);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat)
			free5d(bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].VBLinf)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].VBLinf);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].VBk)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].VBk);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].VBt0)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].VBt0);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_a)
			free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_a);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_b)
			free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_b);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData)
			free4d(bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Uage)
			free5d(bm->RBCestimation.RBCspeciesArray[groupIndex].Uage);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero_shift)
			free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero_shift);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero)
			free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].SpawnBio)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].SpawnBio);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].AgeFltYr)
			i_free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].AgeFltYr);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LFss)
			i_free4d(bm->RBCestimation.RBCspeciesArray[groupIndex].LFss);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEq)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEq);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEqmu)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEqmu);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEpow)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEpow);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Mortality)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Mortality);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Start_SelInflect)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Start_SelInflect);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Hsteep)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Hsteep);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_CPUE)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_CPUE);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_discard)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_discard);
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_length)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_length);
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_age)
			free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_age);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr)
			i_free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears)
			i_free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].WtLen)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].WtLen);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].RetVulBio)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].RetVulBio);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Ia)
			i_free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].Ia);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears)
			i_free2d(bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LengthN)
			i_free1d(bm->RBCestimation.RBCspeciesArray[groupIndex].LengthN);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].Ufleet)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].Ufleet);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen)
			free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen);

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears)
			i_free3d(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears);
	}

	if (bm->RBCestimation.RBCspeciesArray)
		free(bm->RBCestimation.RBCspeciesArray);

	if (bm->RBCestimation.RBCspeciesParam)
		free2d(bm->RBCestimation.RBCspeciesParam);
	return 0;
}

int Tier_Assessment_Setup(MSEBoxModel *bm) {

	int groupIndex, n;

	Tier_Assessment_Allocate(bm);

	/* Transfer data from Atlantis data structures into RBC data structures */
	for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {
		for (n = 0; n < bm->K_num_size; n++) {
			bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin[n] = FunctGroupArray[groupIndex].speciesParams[allometic_bin_start_id]
					+ FunctGroupArray[groupIndex].speciesParams[allometic_bin_size_id] * n;
		}
	}
	return 0;
}
