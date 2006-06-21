/************************************************************************************

   File:	ateconindicator.c
   Author:	Beth Fulton
   Created:	27/9/2005
   Purpose:	C file for economic models for Atlantis
   Revisions: 28/9/2005 Created the file from ateconomic.c

			  29/9/2005 Added Economic_Indicators(), 
			    Simple_Econ_Indicators() and EconIndCalc() routines

******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "ateconomic.h"

/******************************************************************************************
Boxmodel economic indicators and statistics calculator
*/
void Economic_Indicators(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, flageconind;

	/* Get overall catch value */
	Total_Catch_Value(bm, llogfp);

	/* Calculate economic indicators */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){

			flageconind = (int)bm->SUBFLEET_ECONprms[nf][ns][flag_econind_id];

			switch(flageconind){
			case simple_func:
				Simple_Econ_Indicators(bm, nf, ns, llogfp);
				break;
			case dynamic_func:
				Dynamic_Econ_Indicators(bm, nf, ns, llogfp);
				break;
			case expect_func:
				Expected_Indicators(bm, nf, ns, llogfp);
				break;
			default:			
				quit("This flag_econind option is not coded yet, reset to %d\n", simple_func);
				break;
			}

		}
	}

	/* Calculate overall quota value */
	Total_Quota_Price(bm, llogfp);

	/* If appropriate, calculate profit margin dependent indicators */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){

			flageconind = (int)bm->SUBFLEET_ECONprms[nf][ns][flag_econind_id];

			if(flageconind == expect_func)
				Profit_Dependent_Indicators(bm, nf, ns, llogfp);
		}
	}


	return;
}

/*******************************************************************************************
Simple functional responses mapping economic response to ecological indicators changes
- data (in delphic sense) from Gerry Geen and Tom Kompas (ABARE)

Returns relative (normalised) indicators

Multiplicative and additive options given
*/
void Simple_Econ_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp)
{
	int flageconindtype, ne, eind, neh;
	double ind_val;

	flageconindtype = (int)bm->SUBFLEET_ECONprms[nf][ns][flag_indtype_id];

	/******* Calculate indicators *******/
	/* Assumes the following order for the economic indicators
	GVP is gross value of the product - which is the landed catch value 
	Revenue / ton landed
	Revenue / day
	Cost / day
	Cash income = (revenue - costs)
	Return on investment
	Capital utilisation
	Leased value of quota
	Sale value of quota
	Quota trade levels
	Cost / ton
	*/
	
	for(ne=0; ne<K_econ_indicators; ne++){
		/* Initialis ethe economic indicator value */
		switch(flageconindtype){
		case add_funcs: 
			ind_val = 0.0; 
			break;
		case mult_funcs:
			ind_val = 1.0; 
			break;
		default:
			quit("Only multiplicative and additive options for economic indicators thus far. Reset to %d or %d\n",
				add_funcs, mult_funcs);
			break;
		}
		eind = ne + gvp_ind_id;

		/* Calculate individual economic indicator terms based on following 
		ecological or harvest values
		CPUE
		Yield
		Size
		Species composition
		Spatial closures
		Gear restrictions
		Management costs
		Research costs
		Discards
		*/
		for(neh=0; neh<K_ecolharvest_indicators; neh++){
			switch(flageconindtype){
			case add_funcs: /* Divide through by number of indicators so end with average result */
				ind_val += EconIndCalc(bm, nf, ns, ne, neh) / (K_ecolharvest_indicators + small); 
				break;
			case mult_funcs:
				ind_val *= EconIndCalc(bm, nf, ns, ne, neh); 
				break;
			default:
				quit("Only multiplicative and additive options for economic indicators thus far. Reset to %d or %d\n",
					add_funcs, mult_funcs);
				break;
			}
		}

		/* Assign the final value */
		bm->SUBFLEET_ECONprms[nf][ns][eind] = ind_val; 
	}
			
	return;
}

/*****************************************************************************
Indicator calculator that returns the final value. The general form of functional
response is implemented here and parameters stored in SUBFLEET_ECONprms and
ECON_INDprms arrays
*/
double EconIndCalc(MSEBoxModel *bm, int nf, int ns, int econind_id, int ecolharvind_id)
{
	double ans, val, e_b, e_m;
	int ind_type;
	
	/* Initialise the ivalue of the term to be returned */
	ans = 1.0;

	val = bm->SUBFLEET_ECONprms[nf][ns][ecolharvind_id];
	ind_type = (int)(bm->ECON_INDprms[econind_id][ecolharvind_id][eindtype_ind]);
	
	switch(ind_type){  
	case simple_linear:
		ans = bm->ECON_INDprms[econind_id][ecolharvind_id][ecoefft_ind] 
			+ bm->ECON_INDprms[econind_id][ecolharvind_id][escale_ind] * val;
		break;
	case piecewise_linear:
		if(val > bm->ECON_INDprms[econind_id][ecolharvind_id][ethresh_ind])
			ans = bm->ECON_INDprms[econind_id][ecolharvind_id][ecoefft_ind] 
				+ bm->ECON_INDprms[econind_id][ecolharvind_id][escaleB_ind] * val;
		else
			ans = bm->ECON_INDprms[econind_id][ecolharvind_id][ecoefft_ind] 
				+ bm->ECON_INDprms[econind_id][ecolharvind_id][escale_ind] * val;
	case asymptotic_curve:
		e_b = bm->ECON_INDprms[econind_id][ecolharvind_id][ecoefft_ind];
		e_m = bm->ECON_INDprms[econind_id][ecolharvind_id][escale_ind];
		ans = 1 / ( 1 + exp(-e_b * (val - e_m)));
		break;
	case humped_curve:
		ans = val * bm->ECON_INDprms[econind_id][ecolharvind_id][ecoefft_ind] 
			* (1 - val / (bm->ECON_INDprms[econind_id][ecolharvind_id][escale_ind] + small));
		break;
	}

	return ans;
}


/*******************************************************************************************
Dynamic economic indicator calculation based on simple equations relating costs and prices

Returns relative (normalised) indicators
*/
void Dynamic_Econ_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp)
{

	double cost = bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id];
	double totcatch = bm->SUBFLEET_ECONprms[nf][ns][yield_ind_id];
	double saleprice = bm->SUBFLEET_ECONprms[nf][ns][totcatch_saleprice_id];

	/* Cost / ton */
	bm->SUBFLEET_ECONprms[nf][ns][cost_ton_ind_id] = cost /	(totcatch + small);
	
	/* Index of average marginal profit (boat cash income), also calc per species in quota model */
	bm->SUBFLEET_ECONprms[nf][ns][boat_cash_ind_id] = saleprice - bm->SUBFLEET_ECONprms[nf][ns][cost_ton_ind_id];
			
	return;
}

/*****************************************************************************************
Indicator calculations based on expected values rather than on going values (as in model by Rich Little)
*/
void Expected_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp)
{

	double cost = bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id];
	double CPUE = bm->SUBFLEET_ECONprms[nf][ns][ExpectCPUE_id];
	double EffpTrip = bm->SUBFLEET_ECONprms[nf][ns][EffortPerTrip_id];
	double saleprice = bm->SUBFLEET_ECONprms[nf][ns][totcatch_saleprice_id];

	/* Cost / ton */
	bm->SUBFLEET_ECONprms[nf][ns][cost_ton_ind_id] = cost / (CPUE * EffpTrip + small); 
	
	/* Marginal profit (boat cash income) given as saleprice per ton - cost per ton*/
	bm->SUBFLEET_ECONprms[nf][ns][boat_cash_ind_id] = saleprice	- bm->SUBFLEET_ECONprms[nf][ns][cost_ton_ind_id];

	return;
}

/*******************************************************************************************
Profit dependent indicator calculations
*/
void Profit_Dependent_Indicators(MSEBoxModel *bm, int nf, int ns, FILE *llogfp)
{
	double boat_cash = bm->SUBFLEET_ECONprms[nf][ns][boat_cash_ind_id];
	double Quota_lease_value = bm->SUBFLEET_ECONprms[nf][ns][leased_Q_val_ind_id];
	double effort = bm->SUBFLEET_ECONprms[nf][ns][CurrentEffort_id];
	double cost = bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id];
	double EffpTrip = bm->SUBFLEET_ECONprms[nf][ns][EffortPerTrip_id];
	double purchased_quota = bm->SUBFLEET_ECONprms[nf][ns][Q_trade_ind_id];
	double crew_share = bm->SUBFLEET_ECONprms[nf][ns][crewshare_id];

	/* Marginal rent given as profit - tot lease price */
	bm->SUBFLEET_ECONprms[nf][ns][marg_rent_id] = boat_cash - Quota_lease_value;

	/* Utility */
    bm->SUBFLEET_ECONprms[nf][ns][AnnualUtility_id] = boat_cash - effort * (cost / (EffpTrip + small)) 
		- Quota_lease_value * purchased_quota;

	/* Operator share */
	bm->SUBFLEET_ECONprms[nf][ns][OpUtility_id] = (1 - crew_share) * bm->SUBFLEET_ECONprms[nf][ns][AnnualUtility_id];

	return;
}

/****************************************************************************************
Write out economic indicators per subfleet
*/

void Output_Econ_Indx(MSEBoxModel *bm)
{
	static FILE *anneconindfp = NULL;
	
	if( verbose )
		fprintf(stderr,"Writing annual economic indices\n");    
	
	/* Initialise files if necessary */
	if( !anneconindfp )
		anneconindfp = initEconIndFile(bm);

	/* Write output */
	writeEconInd(anneconindfp, bm);
	return;
}

FILE * initEconIndFile(MSEBoxModel *bm)
/* Routine to initialise fishery performance measure information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp;
	
	/** Create filename **/
	sprintf(fname,"%sEconIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initEconMeasFile: Can't open %s\n",fname);
    
    /** Column definitions **/
    fprintf(fid,"Time Fishery Subfleet");
	
	/* Economic performance measures */
	for(sp=0; sp<K_num_econ_indx; sp++){
		fprintf(fid," %s", bm->econindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writeEconInd(FILE *fid, MSEBoxModel *bm)
{
    int sp, nf, ns;

	if( verbose > 1)
		fprintf(stderr,"Write total biomass information\n");    

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write catch values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			fprintf(fid," %s %d", bm->fisheryNAME[nf], ns); 

			/* Economic indicators */
			for(sp=0; sp<sub_fleet_params; sp++){
				fprintf(fid," %e", bm->SUBFLEET_ECONprms[nf][ns][sp]);
			}
			fprintf(fid,"\n");
		}
	}
	

	return;
}

/*****************************************************************************************
Economic performance measures - update and output
*/
void Update_Econ_Indx(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, sp, ij;
	double numexchange, totcatch, prop_olease, prop_tlease, toteffort;

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		bm->econindx[nf][fleet_switch_id] = 0;
		bm->econindx[nf][avgboatsze_id] = 0;
		bm->econindx[nf][overallrent_id] = 0;
		bm->econindx[nf][TradeExtent_id] = 0;
		bm->econindx[nf][SubfleetCash_id] = 0;
		bm->econindx[nf][LeaseVal_id] = 0;
		bm->econindx[nf][InvestReturn_id] = 0;
		bm->econindx[nf][GrossVal_id] = 0;
		numexchange = 0;
		totcatch = 0;

		/* Number of boats */
		bm->econindx[nf][fleetnum_id] = bm->FISHERYprms[nf][nvessel_id];

		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
		/* Fleet changes */
			bm->econindx[nf][fleet_switch_id] += boats_free[nf][ns];

		/* Average boat size */
			bm->econindx[nf][avgboatsze_id] += bm->SUBFLEET_ECONprms[nf][ns][boat_size_id] 
				* bm->SUBFLEET_ECONprms[nf][ns][nboat_id] / (bm->FISHERYprms[nf][nvessel_id] + small);

		/* Rent (profit) */
			bm->econindx[nf][overallrent_id] += tot_marg_rent[nf][ns];

		/* Gross value */
			bm->econindx[nf][GrossVal_id] += bm->SUBFLEET_ECONprms[nf][ns][gvp_ind_id];

		/* Boat cash */
			bm->econindx[nf][SubfleetCash_id] += bm->SUBFLEET_ECONprms[nf][ns][boat_cash_ind_id];

		/* Leased quota value */
			bm->econindx[nf][LeaseVal_id] += bm->SUBFLEET_ECONprms[nf][ns][leased_Q_val_ind_id];

		/* Return on investment */
			bm->econindx[nf][InvestReturn_id] += bm->SUBFLEET_ECONprms[nf][ns][invest_return_ind_id];

			for(sp=0; sp<bm->K_num_fished_sp; sp++){
		/* Revenue per tonne */
				totcatch += bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];

		/* Trading extent */
				prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
				prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];

				bm->econindx[nf][TradeExtent_id] += (prop_olease + prop_tlease);
				numexchange++;
			}						
		}
		bm->econindx[nf][RevPerT_id] = bm->econindx[nf][SubfleetCash_id] / (totcatch + small);
		bm->econindx[nf][TradeExtent_id] /= (numexchange + small);

		/* Revenue per effort */
		toteffort = 0;
		for(ij=0; ij<bm->nbox; ij++){
			toteffort += bm->CumEffort[nf][ij];
		}
		bm->econindx[nf][RevPerEffort_id] = bm->econindx[nf][SubfleetCash_id] / (toteffort + small);

	}
	return;
}

void Output_Econ_Meas(MSEBoxModel *bm)
{
	static FILE *anneconfp = NULL;
	
	if( verbose )
		fprintf(stderr,"Writing annual economic indices\n");    
	
	/* Initialise files if necessary */
	if( !anneconfp )
		anneconfp = initEconMeasFile(bm);

	/* Write output */
	writeEconMeas(anneconfp, bm);
	return;
}

FILE * initEconMeasFile(MSEBoxModel *bm)
/* Routine to initialise fishery performance measure information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp;
	
	/** Create filename **/
	sprintf(fname,"%sEconIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initEconMeasFile: Can't open %s\n",fname);
    
    /** Column definitions **/
    fprintf(fid,"Time Fishery");
	
	/* Economic performance measures */
	for(sp=0; sp<K_num_econ_indx; sp++){
		fprintf(fid," %s", bm->econindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writeEconMeas(FILE *fid, MSEBoxModel *bm)
{
    int sp, nf;

	if( verbose > 1)
		fprintf(stderr,"Write economic indices\n");    

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write catch values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		fprintf(fid," %s", bm->fisheryNAME[nf]);

		/* Economic performance measures */
		for(sp=0; sp<K_num_econ_indx; sp++){
			fprintf(fid," %e", bm->econindx[nf][sp]);
		}
	}
	fprintf(fid,"\n");

	return;
}

/*****************************************************************************************
Economic performance measures - update and output
*/
void Update_Port_Indx(MSEBoxModel *bm, FILE *llogfp)
{
	int porti;

	for(porti=0; porti<bm->K_num_ports; porti++){
		bm->portindx[porti][portwgt_id] = portweight[porti];
		bm->portindx[porti][portpop_id] = bm->Port_info[porti][popactive_id];
	}

	return;
}

void Output_Port_Meas(MSEBoxModel *bm)
{
	static FILE *annportfp = NULL;
	
	if( verbose )
		fprintf(stderr,"Writing annual port indices\n");    
	
	/* Initialise files if necessary */
	if( !annportfp )
		annportfp = initPortMeasFile(bm);

	/* Write output */
	writePortMeas(annportfp, bm);
	return;
}

FILE * initPortMeasFile(MSEBoxModel *bm)
/* Routine to initialise fishery performance measure information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp;
	
	/** Create filename **/
	sprintf(fname,"%sPortIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPortMeasFile: Can't open %s\n",fname);
    
    /** Column definitions **/
    fprintf(fid,"Time Port");
	
	/* Economic performance measures */
	for(sp=0; sp<K_num_port_indx; sp++){
		fprintf(fid," %s", bm->portindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writePortMeas(FILE *fid, MSEBoxModel *bm)
{
    int sp, nm;

	if( verbose > 1)
		fprintf(stderr,"Write port performance measures\n");    

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write catch values */
	for(nm=0; nm<bm->K_num_markets; nm++){
		fprintf(fid," %d", nm);

		/* Economic performance measures */
		for(sp=0; sp<K_num_port_indx; sp++){
			fprintf(fid," %e", bm->portindx[nm][sp]);
		}
	}
	fprintf(fid,"\n");

	return;
}

