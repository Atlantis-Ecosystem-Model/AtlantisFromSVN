/*********************************************************************

    File:           atclassical.c
    
    Created:        10/9/2004
    
    Author:         Beth Fulton
    
    Purpose:        Routine to calculate classical assessment models

    Arguments:      bm    - Pointer to box model.

    Returns:        void
    
    Revisions:      12/9/2004 added basic routine structure for assessment
					model routines.

					14/9/2004 added VPA_Assessment(), bm->EffortRecord and bm->CatchRecord
					and parameters and arrays needed in model minimisation routines

					16/9/2004 completed VPA routines adding BackCalc(), SolvePlus(),
					SolveBack(), VPAFunkVal() and VPA parts of funk()

					20/9/2004 added Schafer_Production_Assessment(), ProdCalc(). Also
					added ProdFunkVal(), production model parameter
					calls, production model parts of funk(), CalcPercentile(), and linear
					regression routines LinearRegression() and RegressionFunkVal(). 

					16/8/2005 Put in default case for all switch statements

*********************************************************************/

#include <process.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

void Classical_Assessment(MSEBoxModel *bm, FILE *ofp)
/* This routine calls the appropriate classical assessment method
(if there is one) for each fished species */
{
	int sp, assess_flag_sp, assess_bootstrap_sp, indx;
	double mort_sp, pmodel_sp, top_pcnt, bot_pcnt;

	for(indx=0; indx<bm->K_num_fished_sp; indx++){

		/* Initialise sums of squares */
		SSmin = MAXDOUBLE;

		sp = bm->SPid[indx];
		assess_flag_sp = (int)(bm->SP_prms[sp][assess_flag_id]);
		assess_bootstrap_sp = (int)(bm->SP_prms[sp][assess_bootstrap_id]);
		mort_sp = bm->SP_prms[sp][assess_nat_mort_id];
		pmodel_sp = bm->SP_prms[sp][flag_prod_model_id];
		top_pcnt = bm->SP_prms[sp][top_pcnt_id];
		bot_pcnt = bm->SP_prms[sp][bot_pcnt_id];

		switch(assess_flag_sp){
		case no_assess:	/* No assessment */
			break;
		case schafer_model:	/* Schafer production model used in the assessment */
			Schafer_Production_Assessment(bm,sp,assess_flag_sp,assess_bootstrap_sp,pmodel_sp,
				top_pcnt,bot_pcnt,ofp);
			break;
		case VPA_model: /* ADAPT VPA used in the assessment */
			VPA_Assessment(bm,sp,assess_flag_sp,assess_bootstrap_sp,mort_sp,top_pcnt,bot_pcnt,
				ofp);
			break;
		case MSVPA_model: /* MSVPA used in the assessment */
			MSVPA_Assessment(bm,sp,assess_flag_sp,assess_bootstrap_sp,mort_sp,top_pcnt,bot_pcnt,
				ofp);
			break;
		case CAB_model: /* Integrated assessment model used in the assessment */
			Integrated_Assessment(bm,sp,assess_flag_sp,assess_bootstrap_sp,mort_sp,top_pcnt,
				bot_pcnt,ofp);
			break;
		case CAB_mimic: /* Assessment mimic - as time saver, uses perfect knowledge with error */
			Assessment_mimic(bm,sp,assess_flag_sp,assess_bootstrap_sp,mort_sp,top_pcnt,
				bot_pcnt,ofp);
			break;
		default:
			quit("No such assess_flag defined (i.e. value must be between %d and %d at present)\n",
				no_assess, CAB_mimic);
			break;
		}

	}

	return;
}

/************************** Schafer Production Model ****************************/
void Schafer_Production_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap,
								   double prm_sp, double top_pcnt, double bot_pcnt, FILE *ofp)
/* This is a schafer produciton model taken from the model description in Chapter 10
 of Modelling and Quantitative Methods in Fisheries by Malcolm Haddon. 

prm_sp in the flag indicating whether assymetry assumed in the production model
- if prm_sp == 0, p = 1 and schaefer model used
- if prm_sp == 1, p is free to vary and Pella and Tomlinson model used
*/
{
	
	int i, j, nbs, icnt, ipnt, Yr, age, nfunk, Ilow, Ndim, low_p, high_p, med_p, 
		indxm, indxt, indxb;
	double yr_effort;
	/* Sums of squares */
	double SS = MAXDOUBLE;
	double GRD = 1.2;
	/* Current year since assessment started */
	int YrMax = (int)((bm->dt - bm->tassessstart)/(86400 * 365)); 

	/* Number of dimensions in data arrays to be solved */
	if((int)(prm_sp)){
		Ndim = est_p_id+1;
	} else
		Ndim = est_B0_id+1;
	
	/* Data is loaded in the sampling routines FisheriesRecords() and FishEstimates() */
	/* Set up base data for the optimisation 
	FIX -- At present uses commerical cpue at age, when should really use survey
	cpue at age, but how to define survey effort so can get cpue?? */
	for(Yr=0; Yr<YrMax+1; Yr++){
		CTData[Yr] = 0;
		ITData[Yr] = 0;
		yr_effort = bm->EffortRecord[Yr][sp][commerical_id];
		for(age=0; age<bm->K_num_cohorts; age++){
			CTData[Yr] += bm->CatchRecord[Yr][sp][age][commerical_id];
			ITData[Yr] += bm->CatchRecord[Yr][sp][age][commerical_id] / yr_effort;
		}
	}

	/* Bootstrap loop - nbs set to -1 so get one assessment loop even when not
	bootstrapping */
	for(nbs=-1; nbs<bootstrap; nbs++){
		/* Do projections and minimise sums of squares using amoeba 
		Assumes 
		X[est_r_id] = r
		X[est_K_id] = K
		X[est_B0_id] = B0 
		X[est_p_id] = p

		Set them all about the same magnitude to speed up minimisation process, but correct
		back to correct magnitudes when used in ProdCalc()
		*/
		for(i=est_r_id; i<est_B0_id+1; i++){
		  X[i] = 20;
		}
 
		/** Fit the model using Amoeba **/
		/* Set up tolerances and gridding */
		for(i=0; i<Ndim; i++){
			for(j=0; j<Ndim; j++){
				P[i][j] = X[j];
				if(i-1 == j)
					P[i][j] *= GRD;
			}
		}

		for(i=0; i<Ndim; i++){
			for(j=0; j<Ndim; j++){
				X[j] = P[i][j];
			}
			Y[i] = funk(funkflag, bm->K_num_cohorts, Ndim, YrMax, prm_sp, X, ofp);
		}
 
		Amoeba(1, bm->dayt, bm->spNAME[sp], P, Y, Ndim, bm->Assess_Tol, bm->Assess_Max_Int, 
			funkflag, bm->K_num_cohorts, YrMax, prm_sp, &nfunk, &Ilow, ofp);

		
		if(nfunk <= bm->Assess_Max_Int){
			for(j=0; j<Ndim; j++){
				X[j] = P[Ilow][j];
			}
			SS = funk(funkflag, bm->K_num_cohorts, Ndim, YrMax, prm_sp, X, ofp);
		} else
			SS = MAXDOUBLE;	

		if(SS < MAXDOUBLE){  
			/* Assessment ok - store Nest results as stock assessment for use in further 
			management calculations and decisions (as no age structure store and use 
			parameter etimates and results in age zero 0-3) */
			for(i=0; i<est_msy_id; i++){
				if(i == est_B_id){
					for(Yr=0; Yr<YrMax+1; Yr++){
						NResult[Yr][i][nbs+1] = NEst[Yr][i];
					}
				} else {
					NResult[YrMax][i][nbs+1] = NEst[YrMax][i];
				}
			}
		} else {
			/* Assessment fails - identify this via MAXDOUBLE do can trap below */
			for(i=0; i<est_msy_id; i++){
				NResult[YrMax][i][nbs+1] = MAXDOUBLE;
			}
		}

		/* Store residuals - as no age structure carried, store results in entry zero (0) */
		icnt = 0;
		for(Yr=0; Yr<YrMax+1; Yr++){
			BootResu[icnt] = Resu[Yr][0];
			icnt++;
		}

		/* Set up next round of bootstrap data */
		for(Yr=0; Yr<YrMax+1; Yr++){
			ITData[Yr] = 0;
			yr_effort = bm->EffortRecord[Yr][sp][survey_id];
			ipnt = (int)(icnt*drandom(0, 1) + 1);
			for(age=0; age<bm->K_num_cohorts; age++){
				ITData[Yr] += (bm->CatchRecord[Yr][sp][age][survey_id] / yr_effort)
					* exp(BootResu[ipnt]);
			}	
		}
	}


	/* Determine median, and percentile results for decision support */
	/* First determine which entry in each list is low, median and high percentile */
	low_p = (int)(nbs - (bot_pcnt / 100) * nbs);
	med_p = (int)(0.5 * nbs);
	high_p = (int)(nbs - (top_pcnt / 100) * nbs);
	
	if(bootstrap > 0){
		/* Bootstraps to chose between */
		for(i=0; i<est_msy_id; i++){
			if((NResult[YrMax][i][nbs+1] < MAXDOUBLE) && ((i == est_r_id) || (i == est_K_id) || (i == est_B_id))){
				for(j=0; j<bootstrap; j++){
					ResultToSort[j] = NResult[YrMax][i][j];
				}
				CalcPercentile(ResultToSort,ResultSorted,nbsSort,nbs,bm->K_num_cohorts,YrMax);			

				/* Save the estimates for r, K, stock biomass estimate */
				/* Get index */
				switch(i){
				case est_r_id:
					indxm = est_med_recruit_id;
					indxt = est_top_recruit_id;
					indxb = est_bot_recruit_id;
					break;
				case est_K_id:
					indxm = est_med_prm2_id;
					indxt = est_top_prm2_id;
					indxb = est_bot_prm2_id;
					break;
				case est_B_id:
					indxm = est_med_stock_id;
					indxt = est_top_stock_id;
					indxb = est_bot_stock_id;
					break;
				default:
					quit("No such estimatible parameter index (%d) - how did it get here?\n", i);
						break;
				}

				/* Median */
				bm->NAssess[sp][indxm] = ResultSorted[med_p];

				/* Lower x percentile */
				bm->NAssess[sp][indxb] = ResultSorted[low_p];

				/* Upper x percentile */
				bm->NAssess[sp][indxt] = ResultSorted[high_p];
			}

			/* If Assessment failed don't update the values - use last valid set */
		}
	} else {		
		/* Single estimate - if Assessment failed don't	update the values,
		but use last valid set */
		/* Recruitment */
		if(NResult[YrMax][est_r_id][0] < MAXDOUBLE){
			bm->NAssess[sp][est_med_recruit_id] = NResult[YrMax][est_r_id][0];
			bm->NAssess[sp][est_top_recruit_id] = NResult[YrMax][est_r_id][0];
			bm->NAssess[sp][est_bot_recruit_id] = NResult[YrMax][est_r_id][0];
		}
		/* Carrying capacity */
		if(NResult[YrMax][est_K_id][0] < MAXDOUBLE){
			bm->NAssess[sp][est_med_prm2_id] = NResult[YrMax][est_K_id][0];
			bm->NAssess[sp][est_top_prm2_id] = NResult[YrMax][est_K_id][0];
			bm->NAssess[sp][est_bot_prm2_id] = NResult[YrMax][est_K_id][0];
		}
		/* Total biomass */
		if(NResult[YrMax][est_B_id][0] < MAXDOUBLE){
			bm->NAssess[sp][est_med_recruit_id] = NResult[YrMax][est_B_id][0];
			bm->NAssess[sp][est_top_recruit_id] = NResult[YrMax][est_B_id][0];
			bm->NAssess[sp][est_bot_recruit_id] = NResult[YrMax][est_B_id][0];
		}
	}
	
	bm->NAssess[sp][est_SS_id] = SSmin; 
	return;
}

/** Supporting routines required to calculate stock estimates during VPA model fitting **/
void ProdCalc(int ndim, int nchrt, int YrMax, double prm_sp, FILE *ofp)
/* Calculate all aspects of production model, estimate biomass and cpue so can calculate SS */
{
	int Yr, model_state, p_dynamic, q_dynamic;
	double r, K, B0, step1, step2, step3, Biom_estimate, p, avgq, q, qinc;

	/* Determine production model assumptions being used 
	prm_sp = 0: Constant q and p
	prm_sp = 1: Constant q, assymetric p
	prm_sp = 2: Changing q, constant p
	prm_sp = 3: Constant q, assymetric p
	*/
	model_state = (int)(prm_sp);

	switch(model_state){
	case 0:
		p_dynamic = 0;
		q_dynamic = 0;
		break;
	case 1:
		p_dynamic = 1;
		q_dynamic = 0;
		break;
	case 2:
		p_dynamic = 0;
		q_dynamic = 1;
		break;
	case 3:
		p_dynamic = 1;
		q_dynamic = 1;
		break;
	default:
		quit("No such VPA model_state defined - how did it get here?\n");
		break;
	}

	/* Assumes latest estimates of r, K, B0 are stored in NEst[YrMax][i] */
	r = NEst[YrMax][est_r_id] / 100;
	K = NEst[YrMax][est_K_id] * 1000;
	B0 = NEst[YrMax][est_B0_id] * 1000;

	if(p_dynamic){
		/* Allow for assymetric production, but constrain so that p>0 always */
		step1 = max(0.1, NEst[YrMax][est_p_id]);
		p = step1 / 1000000;
	} else
		p = 1 / 1000000;

	/* Calculate estimates of biomass */
	NEst[0][est_B_id] = B0;
	for(Yr=1; Yr<YrMax+1; Yr++){
		step1 = NEst[Yr-1][est_B_id] / K;
		step2 = pow(step1,p);
		Biom_estimate = NEst[Yr-1][est_B_id] + NEst[Yr-1][est_B_id] * (r / p) * (1 - step2)
			- CTData[Yr];
		/* Put in constraint to prevent negative biomasses */
		NEst[Yr][est_B_id] = max(1.0, Biom_estimate);  
	}

	/* Calculate estimates of q */
	for(Yr=0; Yr<YrMax+1; Yr++){
		NEst[Yr][est_q_id] = log(CTData[Yr] / NEst[Yr][est_B_id]);
	}

	if(q_dynamic){
		/* Changing catchabillity so perform a linear regression */
	
		/* Set starting points for minimisation */
		XX[0] = 1.0;  
		XX[1] = 1.0;

		LinearRegression(5,XX,ndim,PP,YY,YrMax,ofp);

		/* Get results of regression - need to take exponent as linear
		regression dealt with logged ratios */
		q = exp(XX[0]);
		qinc = exp(XX[1]);
	} else {
		/* Constant (estimated) q */
		
		avgq = 0;
		for(Yr=0; Yr<YrMax+1; Yr++)
			avgq += NEst[Yr][est_q_id];

		avgq /= YrMax;

		q = exp(avgq); /* Take the exponent as NEst[Yr][est_q_id] are logged ratios */
		qinc = 1.0;

	}

	/* Update q predictions */
	NEst[0][est_q_id] = q;
	for(Yr=1; Yr<YrMax+1; Yr++){
		NEst[Yr][est_q_id] = NEst[Yr-1][est_q_id] * qinc; 
	}
	
	/* Calculate predicted CPUE (IData) */
	for(Yr=0; Yr<YrMax+1; Yr++){
		NEst[Yr][est_I_id] = NEst[Yr][est_B_id] * NEst[Yr][est_q_id];
	}

	/* Calculate MSY */
	step1 = (p + 1);
	step2 = ((p + 1) / p);
	step3 = pow(step1,step2);
	NEst[YrMax][est_msy_id] = (r * K) / (step3);
	
	return;
}

void ProdFunkVal(int ndim, int nchrt, int YrMax, double *SS)
/* This routine calculates minisattion criteria for Schaefer Production model fit.
Not using sum of squares, bur using log likelihood - as suggested in Chapter 10
of Modelling and Quantitative Methods in Fisheries by Malcolm Haddon */
{
	int Yr;
	double Nval, Lval, SSQval, SSavg, Error;

	*SS = 0;

	/* Calculate SS */ 
	Nval = 0;
	Lval =0;
	for(Yr=0; Yr<YrMax+1; Yr++){
		Nval++;
		SSQval = log(ITData[Yr]) - log(NEst[Yr][est_I_id]);
		SSQval *= SSQval;
		Lval += SSQval;
	}

	SSavg = sqrt(Lval / Nval); 
	*SS = -(Nval / 2.0) * (log(2.0 * 3.1415926) + 2.0 * log(SSavg) + 1.0);

	/* Calculate residuals - as no age structure carried, store results in entry zero (0) */
	for(Yr=0; Yr<YrMax+1; Yr++){
		Error = ITData[Yr] / NEst[Yr][est_I_id];
		Resu[Yr][0] = Error;
	}

	return;
}




/************************** Virtual Population Analysis *************************/
void VPA_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp, 
					double top_pcnt, double bot_pcnt, FILE *ofp)
/* This is an ADAPT Virtual Population Analysis taken from a macro in an excel spreadsheet
supplied by Andre Punt.

prm_sp in this case is natural mortality (M) for use in VPA calculations
*/
{
	int chrt, i, j, nbs, icnt, ipnt, Yr, age, nfunk, Ilow, low_p, high_p, med_p, 
		indxm, indxt, indxb, pchrt, assess_failed;
	double yr_effort, top_biom, bot_biom, med_biom;
	/* Sums of squares */
	double SS = MAXDOUBLE;
	double GRD = 1.2;
	/* Number of dimensions in data arrays to be solved */
	int Ndim = bm->K_num_cohorts;
	/* Current year since assessment started */
	int YrMax = (int)((bm->dt - bm->tassessstart)/(86400 * 365)); 

	/* Data is loaded in the sampling routines FisheriesRecords() and FishEstimates() */
	/* Set up base data for the optimisation 
	FIX -- At present uses commerical cpue at age, when should really use survey
	cpue at age, but how to define survey effort so can get cpue?? */
	for(Yr=0; Yr<YrMax+1; Yr++){
		yr_effort = bm->EffortRecord[Yr][sp][commerical_id];
		for(age=0; age<bm->K_num_cohorts; age++){
			CData[Yr][age] = bm->CatchRecord[Yr][sp][age][commerical_id];
			IData[Yr][age] = bm->CatchRecord[Yr][sp][age][commerical_id] / yr_effort;
		}
	}

	/* Bootstrap loop - nbs set to -1 so get one assessment loop even when not
	bootstrapping */
	for(nbs=-1; nbs<bootstrap; nbs++){
		/* Do projections and minimise sums of squares using amoeba */
		for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
		  X[chrt] = 5;
		}
 
		/** Fit the model using Amoeba **/
		/* Set up tolerances and gridding */
		for(i=0; i<Ndim; i++){
			for(j=0; j<Ndim; j++){
				P[i][j] = X[j];
				if(i-1 == j)
					P[i][j] *= GRD;
			}
		}

		for(i=0; i<Ndim; i++){
			for(j=0; j<Ndim; j++){
				X[j] = P[i][j];
			}
			Y[i] = funk(funkflag, bm->K_num_cohorts, Ndim, YrMax, prm_sp, X, ofp);
		}
 
		Amoeba(1, bm->dayt, bm->spNAME[sp], P, Y, Ndim, bm->Assess_Tol, bm->Assess_Max_Int, 
			funkflag, bm->K_num_cohorts, YrMax, prm_sp, &nfunk, &Ilow, ofp);

		
		if(nfunk <= bm->Assess_Max_Int){
			for(j=0; j<Ndim; j++){
				X[j] = P[Ilow][j];
			}
			SS = funk(funkflag, bm->K_num_cohorts, Ndim, YrMax, prm_sp, X, ofp);
		} else
			SS = MAXDOUBLE;	

		if(SS < MAXDOUBLE){  
			/* Assessment ok - store Nest results as stock assessment for use in further 
			management calculations and decisions */
			for(Yr=0; Yr<YrMax+1; Yr++){
				for(age=0; age<bm->K_num_cohorts; age++){
					NResult[Yr][age][nbs+1] = NEst[Yr][age];
				}
			}
		} else {
			/* Assessment fails - use MAXDOUBLE to indicate this so can trap for it
			in percentile calculation section */
			for(age=0; age<bm->K_num_cohorts; age++){
				NResult[YrMax][age][nbs+1] = MAXDOUBLE;
			}
		}

		/* Store residuals */
		icnt = 0;
		for(Yr=0; Yr<YrMax+1; Yr++){
			for(age=0; age<bm->K_num_cohorts; age++){
				BootResu[icnt] = Resu[Yr][age];
				icnt++;
			}
		}

		/* Set up next round of bootstrap data */
		for(Yr=0; Yr<YrMax+1; Yr++){
			yr_effort = bm->EffortRecord[Yr][sp][survey_id];
			for(age=0; age<bm->K_num_cohorts; age++){
				ipnt = (int)(icnt*drandom(0, 1) + 1);
				IData[Yr][age] = (bm->CatchRecord[Yr][sp][age][survey_id] / yr_effort)
					* exp(BootResu[ipnt]);
			}
		}
	}


	/* Determine median, and percentile results for decision support */
	/* First determine which entry in each list is low, median and high percentile */
	low_p = (int)(nbs - (bot_pcnt / 100) * nbs);
	med_p = (int)(0.5 * nbs);
	high_p = (int)(nbs - (top_pcnt / 100) * nbs);
	pchrt = bm->K_num_cohorts-1;
	
	if(bootstrap > 0){
		/* Bootstraps to chose between */
		top_biom = 0;
		bot_biom = 0;
		med_biom = 0;
		assess_failed = 0;
		for(i=0; i<bm->K_num_cohorts; i++){

			/* FIX -- Only want latest estimates or over the entire assessment period ?*/

			if(NResult[YrMax][i][nbs+1] < MAXDOUBLE){
				for(j=0; j<bootstrap; j++){
					ResultToSort[j] = NResult[YrMax][i][j];
				}
				CalcPercentile(ResultToSort,ResultSorted,nbsSort,nbs,bm->K_num_cohorts,YrMax);			

				/* Save the estimates for r, K, stock biomass estimate */
				if((i == 0) || (i == pchrt)){
					/* Get index */
					if(i == 0){  /* Recruits */
						indxm = est_med_recruit_id;
						indxt = est_top_recruit_id;
						indxb = est_bot_recruit_id;
					} else if(i == pchrt){  /* Plus Group */
						indxm = est_med_prm2_id;
						indxt = est_top_prm2_id;
						indxb = est_bot_prm2_id;
					}

					/* Median */
					bm->NAssess[sp][indxm] = ResultSorted[med_p];

					/* Lower x percentile */
					bm->NAssess[sp][indxb] = ResultSorted[low_p];

					/* Upper x percentile */
					bm->NAssess[sp][indxt] = ResultSorted[high_p];
				}

				top_biom += ResultSorted[high_p];
				med_biom += ResultSorted[med_p];
				bot_biom += ResultSorted[low_p];
			} else
				assess_failed = 1;

			/* If assessment valid save biomasses */
			if(!assess_failed){
				/* Median */
				bm->NAssess[sp][est_med_stock_id] = med_biom;

				/* Lower x percentile */
				bm->NAssess[sp][est_bot_stock_id] = bot_biom;

				/* Upper x percentile */
				bm->NAssess[sp][est_top_stock_id] = top_biom;

			}

			/* If assessment failed don't update the values - use last valid set */
		}
	} else {		
		/* Single estimate - if Assessment failed don't	update the values,
		but use last valid set */
		/* Recruitment */
		if(NResult[YrMax][est_r_id][0] < MAXDOUBLE){
			bm->NAssess[sp][est_med_recruit_id] = NResult[YrMax][est_r_id][0];
			bm->NAssess[sp][est_top_recruit_id] = NResult[YrMax][est_r_id][0];
			bm->NAssess[sp][est_bot_recruit_id] = NResult[YrMax][est_r_id][0];
		}
		/* Plus group */
		if(NResult[YrMax][pchrt][0] < MAXDOUBLE){
			bm->NAssess[sp][est_med_prm2_id] = NResult[YrMax][pchrt][0];
			bm->NAssess[sp][est_top_prm2_id] = NResult[YrMax][pchrt][0];
			bm->NAssess[sp][est_bot_prm2_id] = NResult[YrMax][pchrt][0];
		}
		/* Total biomass */
		top_biom = 0;
		for(i=0; i<bm->K_num_cohorts; i++){
			top_biom += NResult[YrMax][i][0];
		}
		if(top_biom < MAXDOUBLE){
			bm->NAssess[sp][est_med_stock_id] = top_biom;
			bm->NAssess[sp][est_top_stock_id] = top_biom;
			bm->NAssess[sp][est_bot_stock_id] = top_biom;
		}
	}
	
	bm->NAssess[sp][est_SS_id] = SSmin; 

	return;
}
			
/** Supporting routines required to calculate stock estimates during VPA model fitting **/
void BackCalc(int ndim, int nchrt, int YrMax, double prm_sp)
/* For VPA assessment, back project for all ages and years */
{
	int Yr, age;
 
	for(Yr=YrMax; Yr>0; Yr--){
		for(age=1; age<nchrt-1; age++){
			SolveBack(Yr, age, ndim, prm_sp);
		}
		SolvePlus(Yr-1, nchrt, ndim, prm_sp);
	}
	
	return;

}

void SolvePlus(int Yr, int nchrt, int ndim, double M_sp)
{
	double Fmin, Fmax, Nmax1, Nmax2, Nproj, Nhit, FF, ZZ;
	int II;

	Fmin = 0;
	Fmax = 3;
	Nhit = NEst[Yr+1][nchrt-1];

	for(II=0; II<ndim; II++){
		FF = (Fmin + Fmax) / 2.0;
		ZZ = FF + M_sp;
		Nmax1 = (CData[Yr][nchrt-2] * ZZ / FF) / (1.0 - exp(-ZZ));
		Nmax2 = (CData[Yr][nchrt-1] * ZZ / FF) / (1.0 - exp(-ZZ));
		Nproj = (Nmax1 + Nmax2) * exp(-ZZ);
		if(fabs(Nproj - Nhit) < 0.01){
			F[Yr][nchrt-2] = FF;
			NEst[Yr][nchrt-2] = Nmax1;
			F[Yr][nchrt-1] = FF;
			NEst[Yr][nchrt-1] = Nmax2;
		}
		if(Nproj > Nhit)
			Fmin = FF;
		else 
			Fmax = FF;
	}

	return;
}

void SolveBack(int Yr, int age, int ndim, double M_sp)
/* Back projection */
{
	double ZZ, FF, Fmin, Fmax, Nback, CTarg, CProj;
	int II;

	Fmin = 0;
	Fmax = 3;
	CTarg = CData[Yr-1][age-1];
	for(II=0; II<ndim; II++){
		FF = (Fmin + Fmax) / 2;
		ZZ = M_sp + FF;
		Nback = NEst[Yr][age] * exp(ZZ);
		CProj = (FF / ZZ) * Nback * (1 - exp(-ZZ));
		if(fabs(CProj - CTarg) < 0.001){
			F[Yr-1][age-1] = FF;
			NEst[Yr-1][age-1] = Nback;
		}
		if(CProj > CTarg)
			Fmax = FF;
		else
			Fmin = FF;
	}

	return;
}

void VPAFunkVal(int ndim, int nchrt, int YrMax, double *SS)
/* This routine calculates sum of squares for VPA model fit */
{
	int age, Yr;
	double Qval, Nval, Error;

	*SS = 0;
	
	for(age=0; age<nchrt; age++){
		/* Estimate Q */
		Nval = 0;
		Qval = 0;
		for(Yr=0; Yr<YrMax+1; Yr++){
			if(IData[Yr][age] > 0){
				Nval++;
				Qval += log(IData[Yr][age] / NEst[Yr][age]);
			}
		}
		Qval = exp(Qval / Nval);
  
		/* Estimate contribution to SS */
		for(Yr=0; Yr<YrMax+1; Yr++){
			if(IData[Yr][age] > 0){ 
				/* Calculate residuals */
				Error = log(IData[Yr][age]) - log(NEst[Yr][age] * Qval);
				Resu[Yr][age] = Error;
				IDatahat[Yr][age] = NEst[Yr][age] * Qval;
				*SS += Error * Error;
			}
		}
	}

	return;
}

/********************** MultiSpecies Virtual Population Analysis ***************/
void MSVPA_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp, 
					  double top_pcnt, double bot_pcnt, FILE *ofp)
/* This is a MultiSpecies Virtual Population Analysis taken from
*/
{
	return;
}

/********************** Integrated Assessment **********************************/
void Integrated_Assessment(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp,
						   double top_pcnt, double bot_pcnt, FILE *ofp)
/* This is a standard integrated assessment model taken from Andre Punt - links to CAB by
spawning child process to CAB and sucking in CAB output. Note that under Linux compilations
a file containing _spawnlp() is needed. In that file define the _spawnlp() routine using 
something like:

  i = fork()
  if(i == 0)
	execlp(bm->cabspot);
  else
    wait(i);

*/
{

	/* Write CAB input file - called cab.dat and cab.ctl */

	/* Run CAB */
	_spawnlp(_P_WAIT, bm->cabspot, NULL);

	/* Readin CAB output file - called cab.rep */


	return;
}

/********************** CAB mimic (perfect knowledge with error) ***************/
void Assessment_mimic(MSEBoxModel *bm, int sp, int funkflag, int bootstrap, double prm_sp,
						   double top_pcnt, double bot_pcnt, FILE *ofp)
/* This is a time saving exercise - just uses perfect knowledge and adds lognormal error */
{
	int z, i;
	double med_recruit, bot_recruit, top_recruit, med_biom, bot_biom, top_biom, biom_yoy;

	/** Initialise estimates **/
	med_recruit = 0;
	bot_recruit = 0;
	top_recruit= 0;
	med_biom = 0;
	bot_biom = 0;
	top_biom = 0;

	/** Find new recruitment and biomass estimates **/
	for(z=0; z<bm->nfzones+1; z++){

		/** Get biomass estimate **/
		med_biom += stockinfo[sbiomass_id][sp][z];
		bot_biom += (bot_pcnt / 100) * stockinfo[sbiomass_id][sp][z];
		top_biom += (top_pcnt / 100) * stockinfo[sbiomass_id][sp][z];

		/** Get recruitment estimate **/
		/* Get Biomass of young-of-year */
		biom_yoy = 0;
		for(i=0; i<bm->K_num_size; i++){
			biom_yoy += individVERTinfo[ibiomass_id][i][sp][z] * agelengthkey[i][0][sp][z];
		}
		med_recruit += biom_yoy;
		bot_recruit += (bot_pcnt / 100) * biom_yoy;
		top_recruit += (top_pcnt / 100) * biom_yoy;
	}

	/** Save recruitmemt **/
	/* Median */
	bm->NAssess[sp][est_med_recruit_id] = med_recruit;

	/* Lower x percentile */
	bm->NAssess[sp][est_bot_recruit_id] = bot_recruit;

	/* Upper x percentile */
	bm->NAssess[sp][est_top_recruit_id] = top_recruit;

	/** Set prm2 results to zero as nothing else to estimate as mimic only */
	bm->NAssess[sp][est_med_prm2_id] = 0.0;
	bm->NAssess[sp][est_top_prm2_id] = 0.0;
	bm->NAssess[sp][est_bot_prm2_id] = 0.0;

	/** Save biomasses **/
	/* Median */
	bm->NAssess[sp][est_med_stock_id] = med_biom;

	/* Lower x percentile */
	bm->NAssess[sp][est_bot_stock_id] = bot_biom;

	/* Upper x percentile */
	bm->NAssess[sp][est_top_stock_id] = top_biom;

	return;
}

/********************** Model fitting function (funk) **************************/
double funk(int funkflag, int nchrt, int ndim, int YrMax, double prm_sp, double *X, FILE *ofp)
{
	int age, i;
	double SS = 0;
	double ans;

	switch(funkflag){
	case no_assess:	/* No assessment */
		break;
	case schafer_model:	/* Schafer production model assessment function */
		for(i=0; i<est_B0_id+1; i++){
			NEst[YrMax][i] = exp(X[i]);
		}

		ProdCalc(ndim,nchrt,YrMax,prm_sp,ofp);
		ProdFunkVal(ndim,nchrt,YrMax,&SS);

		if(SS < SSmin)
			SSmin = SS;

		ans = SS;

		break;
	case VPA_model: /* ADAPT VPA assessment functions */
		for(age=0; age<nchrt; age++){
			NEst[YrMax][age] = exp(X[age]);
		}
 
		BackCalc(ndim,nchrt,YrMax,prm_sp);
		VPAFunkVal(ndim,nchrt,YrMax,&SS);

		if(SS < SSmin)
			SSmin = SS;

		ans = SS;

		break;
	case MSVPA_model: /* MSVPA assessment functions */
	case CAB_model: /* Integrated assessment functions */
	case CAB_mimic: /* Integrated assessment mimic */
		break;
	case linear_regress: /* Linear regression */

		RegressionFunkVal(ndim,YrMax,X,&SS);

		ans = SS;

		break;
	default:
		quit("No such function flag defined - how did it get here?\n");
		break;
	}

	return ans;
}

/*********************************************************************************************/
/* Linear regression - least squares fitting of line y = b + ax */

void LinearRegression(int funkflag, double *X, int ndim, double **P, double *Y, int YrMax, FILE *ofp)
/* This routine fits a linear regression model of the form Y = A1 + A2*X by doing
least squares minimisation using amoeba */
{
	int i, j, nfunk, Ilow;
	double SS;
	double GRD = 1.2;

	/* Assumes X already initialised so set up tolerances and gridding */
	for(i=0; i<ndim; i++){
		for(j=0; j<ndim; j++){
			P[i][j] = X[j];
			if(i-1 == j)
				P[i][j] *= GRD;
		}
	}

	for(i=0; i<ndim; i++){
		for(j=0; j<ndim; j++){
			X[j] = P[i][j];
		}
		Y[i] = funk(funkflag, ndim, ndim, YrMax, 1.0, X, ofp);
	}

	AmoebaL(P, Y, ndim, 0.001, 1000, funkflag, ndim, YrMax, 1.0, &nfunk, &Ilow, ofp);

	if(nfunk <= 1000){
		for(j=0; j<ndim; j++){
			X[j] = P[Ilow][j];
		}
		SS = funk(funkflag, ndim, ndim, YrMax, 1.0, X, ofp);
	} else {
		SS = MAXDOUBLE;	

		for(j=0; j<ndim; j++){
			X[j] = P[Ilow][j];
		}

		fprintf(ofp,"Failed to fit regression line to production model q estimates are q: %e and qinc: %e so making do or assuming constant q = 0.8 - see documentation\n", X[0], X[1]);

		/* Fitting failed so take best on offer or assume q = 0.8 with no increase through time */
		if(X[0] > 1 || X[0] < 0){
			X[0] = 0.8;
			X[1] = 1.0;
		}

		if(X[1] < 0.7 || X[1] > 1.5){
			X[1] = 1.0;
		}
	}

	return;

}

void RegressionFunkVal(int ndim, int YrMax, double *X, double *SS)
/* Routine calculating sums of squares for linear regression line  y = a + bx*/
{
	int Yr;
	double a, b, y, Error;

	a = X[0];
	b = X[1];

	for(Yr=0; Yr<YrMax+1; Yr++){
		y = a + b * Yr;
		Error = NEst[Yr][est_q_id] - y;
		*SS += Error * Error; 
	}
	

	return;

}

/******************************************************************************************/
void CalcPercentile(double *EstToSort, double *SortedResults, int *SortRank, int nbs, 
					int nchrt, int YrMax)
{
	int i, j, rank, indx;

	/* Sort in descending order */
	/* Initialise the sort */
	for(j=0; j<nbs; j++)
		numsort[j] = 0;

	/* Do the sort */
	for(j=0; j<nbs; j++){
		rank = 0;
		for(i=0; i<nbs; i++)
			if(EstToSort[j] > EstToSort[i])
				rank++;
		SortRank[j] = nbs-1-rank;
	}

	/* Save sorted results */
	for(j=0; j<nbs; j++){
		indx = SortRank[j];
		SortedResults[indx] = EstToSort[j];
	}

	return;
}