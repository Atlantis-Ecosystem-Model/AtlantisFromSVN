/**
 * Code to allocate and free the RBCstructure data structures.
 *
 *
 *
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "atManage.h"
#include "atHarvestLib.h"

/**
 * Allocate the Tier assessment data structures.
 */
int Tier_Assessment_Allocate(MSEBoxModel *bm) {

	int groupIndex;
	int nYears;

	// Need to read in from somewhere */

	bm->RBCestimation.RBCspeciesArray = (RBCarrays *) malloc(sizeof(RBCarrays) * bm->K_num_tot_sp);
	bm->RBCestimation.RBCspeciesParam = Util_Alloc_Init_2D_Double(num_rbc_species_params_id, bm->K_num_tot_sp, 0.0);

	/* Allocate the arrays in the RBCspeciesArray structure */

	for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {

		/* Hack for testing purposes */
		bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id] = 1915;
		bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id] = 2008;
		bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id] = bm->K_num_fisheries;

		nYears = bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id] - bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id];

		bm->RBCestimation.RBCspeciesArray[groupIndex].Ia = Util_Alloc_Init_2D_Int(bm->K_num_reg,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Future_catchprop = Util_Alloc_Init_1D_Double(bm->K_num_reg, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].LenBin
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Lambda0
		///bm->RBCestimation.RBCspeciesArray[groupIndex].Lengths;    		/* Mid-point of length bins */

		/* Should be number of stock but in the SS3 info code the number of stock is always 1 */
		bm->RBCestimation.RBCspeciesArray[groupIndex].CvLA0 = Util_Alloc_Init_2D_Double(bm->K_num_sexes, 1, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CvLAmax = Util_Alloc_Init_2D_Double(bm->K_num_sexes, 1, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Fecund = Util_Alloc_Init_3D_Double(nYears, bm->K_num_max_cohort, 2, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].MeanLenAge
		bm->RBCestimation.RBCspeciesArray[groupIndex].MeanWtAge = Util_Alloc_Init_4D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, 2, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].MidWtAge

		//bm->RBCestimation.RBCspeciesArray[groupIndex].Mzero
		bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, 2, 2, 0.0);

		//bm->RBCestimation.RBCspeciesArray[groupIndex].MoveProb
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Movrate
		//bm->RBCestimation.RBCspeciesArray[groupIndex].SigmaLenAge

		bm->RBCestimation.RBCspeciesArray[groupIndex].VBLinf = Util_Alloc_Init_3D_Double(nYears, 2, 2, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].VBk = Util_Alloc_Init_3D_Double(nYears, 2, 2, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].VBt0 = Util_Alloc_Init_3D_Double(nYears, 2, 2, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_a = Util_Alloc_Init_2D_Double(2, 2, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Wtlen_b = Util_Alloc_Init_2D_Double(2, 2, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Xsa
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Xmove

		//bm->RBCestimation.RBCspeciesArray[groupIndex].Calc_catch
		bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData = Util_Alloc_Init_3D_Double(nYears, bm->K_num_active_reg,
				bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		//bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy][0]
		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData = Util_Alloc_Init_4D_Double(2, nYears, 1,
				bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].RetCatch
		//bm->RBCestimation.RBCspeciesArray[groupIndex].TotCatch
		//Uage[1][1][s][a][year+1]
		bm->RBCestimation.RBCspeciesArray[groupIndex].Uage = Util_Alloc_Init_5D_Double(nYears, bm->K_num_max_cohort, bm->K_num_sexes, 2, 2, 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].Ufleet = Util_Alloc_Init_3D_Double(nYears, bm->K_num_active_reg,
				bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		// Selectivity
		//bm->RBCestimation.RBCspeciesArray[groupIndex].CorSel
		//bm->RBCestimation.RBCspeciesArray[groupIndex].CorDevSel
		//bm->RBCestimation.RBCspeciesArray[groupIndex].DevSel
		//bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen
		//bm->RBCestimation.RBCspeciesArray[groupIndex].HiLenBin
		//bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin = Util_Alloc_Init_1D_Double((int)bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id], 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].SelAge
		//bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen
		//bm->RBCestimation.RBCspeciesArray[groupIndex].VarDevSel

		// Retention
		//bm->RBCestimation.RBCspeciesArray[groupIndex].AgeRetain
		//bm->RBCestimation.RBCspeciesArray[groupIndex].DiscardType
		//bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain = Util_Alloc_Init_3D_Double(nYears, bm->K_num_max_cohort, 2, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].RetGamma

		// Recruitment
		//bm->RBCestimation.RBCspeciesArray[groupIndex].HaveRecDev;    	/* Flag if have recruitment dev this year (1=y,0=n) */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Transition;  		/* Rec dev transition matrix for blue grenadier */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].TransCol;    		/* Transition matrix column sums */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].CorRecDevs;    /* Correlation of rec resids among regions */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].FracRec;      /* Expected fraction of age0's by stock assigned to regions through time */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Hsteep;         /* Steepness */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Hsteep = Util_Alloc_Init_1D_Double(1, 0.0);
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Recruits;     /* No of recuits by stock, area and time */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].RecDevs;       /* Recruitment deviations by region and time */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].R0;             /* Unfished recruitment by stock */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].Rshift;         /* Equilibrium recruitment at regime shift */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].SigmaR;         /* sigmaR at time t */
		//double *SB0;          /* Pre-exploitation spawning biomass - commented out by Sally */
		//bm->RBCestimation.RBCspeciesArray[groupIndex].VarRecDevs;   /* Variance-covariance matrix of the recruitment devs */

		//	// Temporary globals for passing information
		//	int GrangerI;
		//	int Sim;
		//
		//	bm->RBCestimation.RBCspeciesArray[groupIndex].GrangerM;

		//	// Derived quantities
		//	double *****Num;         /* Number of animals stock j, sex s, age a, region r */
		/* Retainable vulnerable biomass by fleet,region,time */
		bm->RBCestimation.RBCspeciesArray[groupIndex].RetVulBio = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		//	double ******RetVulBio_byall;  /* Retainable vulnerable biomass by stock, region, fleet, sex, age, time */
		bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero_shift = Util_Alloc_Init_2D_Double(2, 2, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].SBioZero = Util_Alloc_Init_2D_Double(2, 2, 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].SpawnBio = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg, 2, 0.0);
		//	double ***VulBio;        /* Vulnerable biomass by fleet, region, time */

		//	// Data generation
		//	int *AgeFuture;          /* Flag for  future age  data (retained, whole, discard) */
		//	int *AgeN;               /* Sample size of age comps  (retained, whole, discard) */
		//	int **AgeYears;          /* Flags which years for which to generate age comps (retained, whole, discard) */
		//	int ***AgeFltYr;         /* Flags AF years, fleets in past (r,w,d) */
		//	int *CPUEfuture;         /* Flag for future CPUE by fleet */
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears = Util_Alloc_Init_3D_Int(nYears, bm->K_num_reg,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0);
		//	int ***CPUEyears;        /* Flags which years (by fleet, region) for which to generate cpue */
		//	int *DiscFuture;	     /* Flag for future discard by fleet */

		/* Flags which years (by fleet) for which to generate discards to feed to/from SS3 */
		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears = Util_Alloc_Init_2D_Int(nYears,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0);
		//	int *LengthFuture;       /* Flag for future length data (retained, whole, discard) */

		/* Sample size of length comps  (retained, whole, discard) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].LengthN = Util_Alloc_Init_1D_Int(2, 0);

		//	int **LengthYears;       /* flags which years for which to generate length comps (retained, whole, discard) */
		//	int ***LengthFltYr;      /* Flags LF years, fleets in past (r,w,d) */

		bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears = Util_Alloc_Init_2D_Int(nYears, 4, 0);

		printf("nYears = %d, groupIndex= %d\n", nYears, groupIndex);
		bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr = Util_Alloc_Init_3D_Int(nYears,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 4, 0);
		//	int *****LenComp;        /* Generated length composition data */
		//	int *****AgeComp;        /* Generated age composition data */

		//bm->RBCestimation.RBCspeciesArray[groupIndex].LFss[fleetIndex][s][yearIndex][it]
		bm->RBCestimation.RBCspeciesArray[groupIndex].LFss = Util_Alloc_Init_4D_Int(4, nYears, bm->K_num_sexes,
				bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].AFss = Util_Alloc_Init_4D_Int(4, nYears, bm->K_num_sexes,
				bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id],
				0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEqmu = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id],
				0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEpow = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id],
				0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id],
				0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id],
				0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEq = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen = Util_Alloc_Init_3D_Double(nYears, bm->K_num_reg,
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id],
				0.0);

		//	// Assessment specifications
		//	int CurrentYear;         /* Current year needed for SP model minimisation */
		//	int Warnings;            /* Number of warnings */
		//
		//	char *SSDirName;         /* Directory name for where to write SS files */
		//
		//	double *Ageing_error;     /* Aging error matrix. dimensions 0..AccumAge (SS data file) */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Mortality = Util_Alloc_Init_1D_Double(2, 0.0);
		//	double **Obsageprop;      /* Global used to pass information to minimisation routine in Tier 3 calculations */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_SelInflect = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_SelWidth = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_RetInflect = Util_Alloc_Init_1D_Double(
				bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Start_RetSlope = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		//	double *Tier3_Linf;       /* Linf input for tier 3 (from table 1 in Neil's tier 3 document) */
		//	double *Tier3_k;          /* k input for tier 3 */
		//	double *Tier3_t0;         /* t0 input for tier 3 */
		//	double *Tier5_Bstart;     /* Initial B for surplus production model */
		//	double *Tier5_r;          /* Initial r (and bounds) for surplus production model */
		//	double *Tier5_K;          /* Initial K (B0) for surplus production model */
		//	double *T5_removal;       /* Total removals by year */
		//	double *T5_Fval;          /* Fvals for Tier 5 avlen method */
		//	double *T5_Avlen_atF;     /* Average length at F for Tier 5 avlen method */
		//	double *TAC_mult; 		  /* Multiplier on the TAC - vector over future years */
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_CPUE = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_discard = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_length = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
		bm->RBCestimation.RBCspeciesArray[groupIndex].Varadj_age = Util_Alloc_Init_1D_Double(
				(int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

		//	double *Varadj_CPUE;      /* Variance adjustment for CPUE (SS control file) */
		//	double *Varadj_discard;   /* Variance adjustment for discards (SS control file) */
		//	double *Varadj_length;    /* Variance adjustment for length (SS control file) */
		//	double *Varadj_age;       /* Variance adjustment for age (SS control file) */
		//
		//	// HSF implementation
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
	double AccumAge;

	Tier_Assessment_Allocate(bm);

	/* Transfer data from Atlantis data structures into RBC data structures */

	for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {

		/* Length attributes */
		bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id] = bm->K_num_size;

		bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id], 0.0);

		for (n = 0; n < bm->K_num_size; n++) {
			bm->RBCestimation.RBCspeciesArray[groupIndex].LoLenBin[n] = FunctGroupArray[groupIndex].speciesParams[allometic_bin_start_id]
					+ FunctGroupArray[groupIndex].speciesParams[allometic_bin_size_id] * n;
		}

		/* Age attributes */
		bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id] = FunctGroupArray[groupIndex].numCohorts
				* FunctGroupArray[groupIndex].speciesParams[AgeClassSize_id];

		AccumAge = bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id] + ceil(bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id] / 4.0); // accumulator age used in SS

		bm->RBCestimation.RBCspeciesParam[groupIndex][AccumAge_id] = AccumAge;
		bm->RBCestimation.RBCspeciesArray[groupIndex].Ageing_error = Util_Alloc_Init_1D_Double(AccumAge, 0.0);

	}
	return 0;
}
