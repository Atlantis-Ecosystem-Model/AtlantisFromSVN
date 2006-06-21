/************************************************************************************

   File:	atquota.c
   Author:	Beth Fulton
   Created:	7/10/2005
   Purpose:	C file for economic models for Atlantis
   Revisions: 7/10/2005 Created the file

******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "ateconomic.h"

/********************************************************************************************
Get monthly price of each species in the markets - either major domestic or export markets.
Currently two markets used - FIX will have to redo weighting prm storage if > markets.
*/
void Get_Fish_Prices(MSEBoxModel *bm, FILE *llogfp)
{
	int sp, nfid, sp_max_num_fishery, nmarket, ts_id, nf;
	double market_wgt, market_intercept, trend_coefft, month_coefft,
		auto_coefft, resid;

	/* Initialise */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
		for(nfid=0; nfid<sp_max_num_fishery; nfid++){
			bm->SP_FISHERYprms[sp][nfid][saleprice_id] = 0;
		}
	}

	/* Find new prices */
	for(nmarket=0; nmarket<bm->K_num_markets; nmarket++){
		/* Residual times series for use with autoregressive price model */
		FisheryTimeSeries *this_residual = &bm->tsResid[nmarket];
		
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			ts_id = bm->tseconid[sp];
			sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
			for(nfid=0; nfid<sp_max_num_fishery; nfid++){
				nf = bm->Fisheries_Indices[sp][nfid];
				market_wgt = bm->SP_FISHERYprms[sp][nfid][marketwgt_id];

				/* Get weighted average over the autoregressive
				   regression models used to represent the prices
				   in each of the markets. This gives the final
				   saleprice - the weighting is to show preference
				   for one or other of the markets.
				*/
				market_intercept = bm->MARKETprms[nmarket][market_intercept_id];
				trend_coefft = bm->MARKETprms[nmarket][trend_coefft_id];
				month_coefft = bm->MARKETmonth[nmarket][bm->MofY];
				auto_coefft = bm->MARKETprms[nmarket][auto_coefft_id];
				resid = tsEval(&this_residual->ts, ts_id, bm->t);
				bm->SP_FISHERYprms[sp][nfid][saleprice_id] += market_wgt * (market_intercept + trend_coefft * bm->thisyear
					+ month_coefft + auto_coefft * resid);
			}
		}
	}

	return;
}


/******************************************************************************************
Calculate relative profit margin associated with each species
*/
void Marginal_Profit_Calc(MSEBoxModel *bm, FILE *llogfp)
{
	int sp, nf, ns, nfid, sp_max_num_fishery;
	double TAC, TACdenom, temp_correct;

	/* Calculate marginal profit and rent */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				/* Initialise rent per species */
				MargRent[nf][ns][sp][bm->MofY] = 0.0;
				sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
				for(nfid=0; nfid<sp_max_num_fishery; nfid++){
					if(nf == bm->Fisheries_Indices[sp][nfid]){
						/** Marginal profit **/
						bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id] = bm->SP_FISHERYprms[sp][nfid][saleprice_id]
							- bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id] / (bm->QuotaAlloc[nf][ns][sp][boatcatch_id] + small);
						bm->MargProfit[nf][ns][sp][bm->MofY] = bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id];
						
						/** Rent - first find the temporal variation due to time of year 
						and then determine the final realised value **/
						TAC = (bm->TACamt[sp][nfid][now_id] * 1000000000 / 20) / X_CN;
						TACdenom = TAC - bm->TotCumCatch[sp][nfid];
						if(!TACdenom) 
							TACdenom = small;
						temp_correct =  (TAC / TACdenom) * ((364 - bm->TofY) / 365); 
						QuotaRent[sp] += temp_correct * bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id] / (bm->FISHERYprms[nf][nvessel_id] + small);
					}
				}
			}
		}
	}

	/* Calculate final marginal rent */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
				for(nfid=0; nfid<sp_max_num_fishery; nfid++){
					if(nf == bm->Fisheries_Indices[sp][nfid]){
						bm->QuotaAlloc[nf][ns][sp][spmarg_rent_id] = bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id] - QuotaRent[sp];
						MargRent[nf][ns][sp][bm->MofY] = bm->QuotaAlloc[nf][ns][sp][spmarg_rent_id];

						/* Calculate final utility */
						bm->QuotaAlloc[nf][ns][sp][finalutility_id] = bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id]
							- bm->QuotaAlloc[nf][ns][sp][quotaprice_id] * bm->QuotaAlloc[nf][ns][sp][leased_id];
					}
				}
			}
		}
	}

	return;
}

/********************************************************************************************
Get overall quota prices
*/
void Total_Quota_Price(MSEBoxModel *bm, FILE *llogfp)
{ 
	int nf, ns, nfid, sp_max_num_fishery, sp, mth;
	double totLeasePrice, current_GDP, price_coefft, price_coefftsq, cost_coefft, 
		prev_fill_coefft, prev_fill_coefftsq, part_fill_coefft,	part_fill_coefftsq, 
		bind_coefft, tac_trend_coefft, const_coefft, past_cum_catch, this_cum_catch,
		price, cost, last_catch, last_quota, this_quota, cumCatch, last_totQuota,
		this_totQuota, gdp_coefft, prop_olease, prop_tlease;

	int key_id = 0;		// As only one GDP time series thus far - FIX make this read from array if get multiple time series

	/* Rich Little's lease price proxy */
	if(bm->flagLease){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
				totLeasePrice = 0;
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
					for(nfid=0; nfid<sp_max_num_fishery; nfid++){
						if(nf == bm->Fisheries_Indices[sp][nfid]){
							bm->QuotaAlloc[nf][ns][sp][quotaprice_id] = bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id] * (1 + 1 / (bm->interest_rate + small));
							totLeasePrice += bm->QuotaAlloc[nf][ns][sp][quotaprice_id];
						}
					}
				}
				bm->SUBFLEET_ECONprms[nf][ns][leased_Q_val_ind_id] = totLeasePrice;
			}
		}
	} else {
	/* Lease price calculation from Newell et al 2005 - NZ quota market paper */
		FisheryTimeSeries *this_GDP = &bm->tsGDP[key_id];
		current_GDP = tsEval(&this_GDP->ts, bm->GDP_id, bm->t);

		/* Coefficients set - FIX may need to make these subfleet specific,
		   for now just use single set from Newell et al 
		*/
		price_coefft = bm->price_Coefft;
		price_coefftsq = bm->price_CoefftSq;
		cost_coefft = bm->cost_Coefft;
		prev_fill_coefft = bm->prev_fill_Coefft;
		prev_fill_coefftsq = bm->prev_fill_CoefftSq;
		part_fill_coefft = bm->part_fill_Coefft;
		part_fill_coefftsq = bm->part_fill_CoefftSq;
		bind_coefft = bm->bind_Coefft;
		tac_trend_coefft = bm->tac_trend_Coefft;
		const_coefft = bm->const_Coefft;
		gdp_coefft = bm->GDP_Coefft;

		for(nf=0; nf<bm->K_num_fisheries; nf++){
			for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
				totLeasePrice = 0;				
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
					for(nfid=0; nfid<sp_max_num_fishery; nfid++){
						if(nf == bm->Fisheries_Indices[sp][nfid]){
							past_cum_catch = 0;
							this_cum_catch = 0;

							for(mth=0; mth<=bm->MofY; mth++){
								past_cum_catch += bm->BlackBook[nf][ns][sp][mth][hist_id];
								this_cum_catch += bm->BlackBook[nf][ns][sp][mth][current_id];
							}

							price = bm->SP_FISHERYprms[sp][nfid][saleprice_id];
							cost = bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id];
							last_catch = bm->SUBFLEET_ECONprms[nf][ns][AnnualCatch_id];
							last_quota = bm->SUBFLEET_ECONprms[nf][ns][OldQuota_id];
							prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
							prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];
							this_quota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id] + bm->QuotaAlloc[nf][ns][sp][leased_id];
							cumCatch = bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];
							last_totQuota = bm->TACamt[sp][nf][old_id];
							this_totQuota = bm->TACamt[sp][nf][now_id];
						
							bm->QuotaAlloc[nf][ns][sp][quotaprice_id] = price_coefft * log(price) + price_coefftsq * log(price) * log(price) 
								+ cost_coefft * log(cost) + prev_fill_coefft * last_catch / (last_quota + small) 
								+ prev_fill_coefftsq * (last_catch / (last_quota + small)) * (last_catch / (last_quota + small))
								+ part_fill_coefft * (this_cum_catch / (this_quota + small) - past_cum_catch / (last_quota + small))
								+ part_fill_coefftsq * (this_cum_catch / (this_quota + small) - past_cum_catch / (last_quota + small)) * (this_cum_catch / (this_quota + small) - past_cum_catch / (last_quota + small))
								+ bind_coefft * log(price * (last_catch / (last_quota + small))) + gdp_coefft * log(current_GDP)
								+ tac_trend_coefft * last_totQuota / (this_totQuota + small) + const_coefft;
							/* Note: ignored SOI and fixed effects as values not stated in the Newell et al paper */
							totLeasePrice += bm->QuotaAlloc[nf][ns][sp][quotaprice_id];
						}
					}
				}
				bm->SUBFLEET_ECONprms[nf][ns][leased_Q_val_ind_id] = totLeasePrice;
			}
		}
	}

	return;
}

/********************************************************************************************
Get total value for use in revenue calculations
*/
void Total_Catch_Value(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, nfid, sp, sp_max_num_fishery;
	double catchval;

	/* Calculate prices from market price model */
	Get_Fish_Prices(bm, llogfp);

	/* Calculate marginal rent, yields */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			bm->SUBFLEET_ECONprms[nf][ns][yield_ind_id] = 0.0;
			catchval = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
				for(nfid=0; nfid<sp_max_num_fishery; nfid++){
					if(nf == bm->Fisheries_Indices[sp][nfid]){
						catchval += bm->QuotaAlloc[nf][ns][sp][boatcatch_id] * bm->SP_FISHERYprms[sp][nfid][saleprice_id];
						bm->SUBFLEET_ECONprms[nf][ns][yield_ind_id] += bm->QuotaAlloc[nf][ns][sp][boatcatch_id];
					}
				}
			}
			/* Get final average value of price of catch per kilo by dividing by total catch */
			bm->SUBFLEET_ECONprms[nf][ns][totcatch_saleprice_id] = catchval / (bm->SUBFLEET_ECONprms[nf][ns][yield_ind_id] + small);
			bm->SUBFLEET_ECONprms[nf][ns][boat_cash_ind_id] = catchval;
		}
	}

	return;
}

/******************************************************************************************
Boxmodel quota trading model - based on Rich Little's quota model
*/
void Quota_trade(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, checkmonth, sp, month, nfid, sp_max_num_fishery, quota_sp, b, s,
		step1, buyernf, buyerns, buyermonth, sellernf, sellerns, sellermonth, m,
		within_min, any_spare, idd, nsort, idp;
	int tnf = bm->K_num_fisheries;
	int maxmonth = 12;	
	int nm = maxmonth - bm->MofY;
	int ascendflag = 0;
	int zero_based = 1;
	int totpi = bm->K_num_subfleet * bm->K_num_fisheries * maxmonth;
	double scheduledEffort, EffpTrip, TripCost, cumCatch, expectedCatch,
		ownQuota, leaseQuota, priceQuota, fishprice, expectedCPUE,
		aggDemand, aggSupply, demand, supply, ExpCatch, ExpEffort,
		expectedIncreasedCatch, expectedDecreaseCatch, remainderQ,
		totPlannedEffort, totPlannedCatch, effThresh, max_month_effort, 
		prop_olease, prop_tlease;
	
	checkmonth = 0;

	/** Trading - FIX STEP THROUGH RICH'S DOCUMENT AND SEE WHAT IN CODE MATCHES WHAT IN TEXT **/
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		nsort = 0;
		quota_sp = 0;
		aggDemand = 0;
		aggSupply = 0;
		within_min = 0;
		any_spare = 0;
		sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
		for(nf=0; nf<bm->K_num_fisheries; nf++){

			/* Initialise linearPI */
			for(ns=0; ns<totpi; ns++){
				linearPI[sp][linPI_id][ns] = 0;
				linearPI[sp][idd_id][ns] = 0;
				ax[ns] = 0;
				bx[ns] = 0;
			}

			/* Identify quota mix and rank subfleets/fisheries */
			for(nfid=0; nfid<sp_max_num_fishery; nfid++){
				if(nf == bm->Fisheries_Indices[sp][nfid]){
					/* Only bother continuing if a quota species */
					if(bm->SP_FISHERYprms[sp][nfid][flagquota_id]){
						quota_sp = 1;
						for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
							scheduledEffort = bm->EffortSchedule[nf][ns][checkmonth][expect_id];
							EffpTrip = bm->SUBFLEET_ECONprms[nf][ns][EffortPerTrip_id];
							TripCost = bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id];			

							/* Identify if anyone actually needs to trade this species rightly now */
							if(bm->SUBFLEET_ECONprms[nf][ns][within_id])
								within_min = 1;

							/* Identify if anyone actually has some to spare */
							if(bm->SUBFLEET_ECONprms[nf][ns][spare2sell_id])
								any_spare = 1;

							/* Calculate profit (pi) */
							cumCatch = bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];
							expectedCatch = bm->MonthAlloc[nf][ns][sp][month];
							prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
							prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];
							ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id];
							leaseQuota = bm->QuotaAlloc[nf][ns][sp][leased_id];
							priceQuota = bm->QuotaAlloc[nf][ns][sp][spmarg_profit_id] * (1 + 1 / (bm->interest_rate + small));
							for(month=bm->MofY; month<12; month++){
								fishprice = bm->SP_FISHERYprms[sp][nfid][saleprice_id];
								expectedCPUE = bm->BlackBook[nf][ns][sp][bm->MofY][expect_id] / (bm->EffortSchedule[nf][ns][bm->MofY][hist_id] + small);
								pi[nf][ns][month][sp] = scheduledEffort	* ((fishprice * expectedCPUE) - (TripCost / (EffpTrip + small)));
								pi[nf][ns][month][sp] -= priceQuota * (cumCatch + expectedCatch - ownQuota - leaseQuota);

								idd = ns*tnf*nm + nm*nf + month - bm->MofY;
								linearPI[sp][linPI_id][idd] = bm->QuotaAlloc[nf][ns][sp][spmarg_rent_id];
								linearPI[sp][idd_id][idd] = idd;

								if(bm->SUBFLEET_ECONprms[nf][ns][within_id] || bm->SUBFLEET_ECONprms[nf][ns][spare2sell_id]){
									/* To keep sort times to a minimum only include those
									   fishery components that are actually buying or selling
									   at this time.
									*/
									ax[idp] = linearPI[sp][linPI_id][idd];
									bx[idp] = linearPI[sp][idd_id][idd];
									idp++;
								}
							}

							/** Calculate aggregate demand and supply **/
							/* Aggregate demand - is sum of the differences between the cumulative catch
							+ expected future catch and the quota held already */
							aggDemand += cumCatch + expectedCatch - ownQuota - leaseQuota;
			        
							/* Aggregate supply - here purchase quota is sold quota so need is negative */
							aggSupply += ownQuota + leaseQuota - cumCatch;

						}
					}
				}
			}
		}

		/* Only continue if quota species that someone has nearly filled their quota on 
		   and someone else has some spare to sell. Also don't bother continuing if not
		   using the sp_by_sp code. More complex case is handled below. 
		*/
		if(!quota_sp || !within_min || !any_spare || !bm->sp_by_sp)
			continue;
		
		/* Sort participating subfleet and fisheries based on marginal rent - set nsort first 
		   (so don't waste time sorting non-participating members */
		nsort = idp;
		quicksort_dir(ax, bx, nsort, ascendflag);

		/* Copy ax and bx across to linearPIP for use below */
		for(ns=0; ns<totpi; nsort++){
			linearPI[sp][linPI_id][ns] = ax[ns];
			linearPI[sp][idd_id][ns] = bx[ns];
		}

		
		/* If single species match-up rather than packages then do buying and selling */
		if(bm->sp_by_sp){
			b = 0;
			s = nsort;
			while((s >= 0) && (b < nsort && b >= 0)){
				b = 0;
				demand = 1;
				while((demand > 0) && (b < nsort && b >= 0)){
					demand = 0;
					/* Deconstructing ids from single sorted array - assuming ids in
					the sorted array are of the form ns*tnf*(12 - month) + (12 - month)*nf + month - bm->MofY */
					step1 = (int)(linearPI[sp][idd_id][b] / (nm + small));	/* First step in finding fishery_id and subfleet_id */
					buyerns = (int)(step1 / (tnf + small));				/* Finding subfleet_id */
					buyernf = step1 % tnf;								/* Finding the fishery_id */
					buyermonth = (int)(linearPI[sp][idd_id][b]) % nm;		/* Finding the month_id */
					max_month_effort = 30 * bm->SUBFLEET_ECONprms[buyernf][buyerns][nboat_id];

					/* The expected increase in catch by filling the current month */
					if((max_month_effort - bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id] >= 1) && (MargRent[buyernf][buyerns][sp][buyermonth] >= 0)){
						scheduledEffort = bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id];
						ExpCatch = bm->BlackBook[buyernf][buyerns][sp][buyermonth][expect_id];
						ExpEffort = bm->EffortSchedule[buyernf][buyerns][buyermonth][hist_id];
						expectedIncreasedCatch = (max_month_effort - scheduledEffort) * ExpCatch / (ExpEffort + small);
						expectedCatch = 0;
						prop_olease = bm->QuotaAlloc[buyernf][buyerns][sp][permolease_id];
						prop_tlease = bm->QuotaAlloc[buyernf][buyerns][sp][templease_id];
						ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[buyernf][buyerns][sp][owned_id];
						leaseQuota = bm->QuotaAlloc[buyernf][buyerns][sp][leased_id];
						cumCatch = bm->QuotaAlloc[buyernf][buyerns][sp][cumboatcatch_id];
						for(m=bm->MofY; m<12; m++){
							scheduledEffort = bm->EffortSchedule[buyernf][buyerns][m][expect_id];
							ExpCatch = bm->BlackBook[buyernf][buyerns][sp][m][expect_id];
							ExpEffort = bm->EffortSchedule[buyernf][buyerns][m][hist_id];
							expectedCatch += scheduledEffort * ExpCatch / (ExpEffort + small);
						}
						demand = cumCatch + expectedCatch + expectedIncreasedCatch - ownQuota - leaseQuota;
					}
					if(demand <= 0)
						b++;
				}
        
				s = nsort;
				supply = 0;
				while(supply <= 0 && s >= 0){
					/* Deconstructing ids from single sorted array - assuming ids in
					the sorted array are of the form ns*tnf*(12 - month) + (12 - month)*nf + month - bm->MofY */
					step1 = (int)(linearPI[sp][idd_id][s] / (nm + small));	/* First step in finding fishery_id and subfleet_id */
					sellerns = (int)(step1 / (tnf + small));			/* Finding subfleet_id */
					sellernf = step1 % tnf;								/* Finding the fishery_id */
					sellermonth = (int)(linearPI[sp][idd_id][s]) % nm;				/* Finding the month_id */

					/* Expected annual quota leftover if no fishing in this month */
					if((bm->EffortSchedule[sellernf][sellerns][sellermonth][expect_id] > 0) && (bm->MargRent[sellernf][sellerns][sp][sellermonth] < 0)){
						scheduledEffort = bm->EffortSchedule[sellernf][sellerns][sellermonth][expect_id];
						ExpCatch = bm->BlackBook[sellernf][sellerns][sp][sellermonth][expect_id];
						ExpEffort = bm->EffortSchedule[sellernf][sellerns][sellermonth][hist_id];
						expectedDecreaseCatch = scheduledEffort * ExpCatch / (ExpEffort + small);
						prop_olease = bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id];
						prop_tlease = bm->QuotaAlloc[sellernf][sellerns][sp][templease_id];
						ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
						leaseQuota = bm->QuotaAlloc[sellernf][sellerns][sp][leased_id];
						cumCatch = bm->QuotaAlloc[sellernf][sellerns][sp][cumboatcatch_id];
						/* Need supply to cover the rest of the year */
						expectedCatch = 0;
						for(m = bm->MofY; m<12; m++){
							scheduledEffort = bm->EffortSchedule[sellernf][sellerns][m][expect_id];
							ExpCatch = bm->BlackBook[sellernf][sellerns][sp][m][expect_id];
							ExpEffort = bm->EffortSchedule[sellernf][sellerns][m][hist_id];
							expectedCatch += scheduledEffort * ExpCatch / (ExpEffort + small);
						}
						remainderQ = ownQuota + leaseQuota - cumCatch - (expectedCatch - expectedDecreaseCatch);
						supply = min(expectedDecreaseCatch, remainderQ);
					}
					if(supply <= 0)
						s--;
				} 
    
				if((demand <= 0.01) || (supply <= 0.01))
					break;
    
				max_month_effort = 30 * bm->SUBFLEET_ECONprms[buyernf][buyerns][nboat_id];
				trade(bm, sp, bm->MofY, buyernf, buyerns, sellernf, sellerns, demand, supply, buyermonth, sellermonth, max_month_effort, llogfp);

				/* Need to recalculate expected catch and planned effort as just changed schedule in
				quota trading routine trade() */
				bm->SUBFLEET_ECONprms[sellernf][sellerns][totPlanEffort_id] = 0;
				bm->SUBFLEET_ECONprms[sellernf][sellerns][totPlanCatch_id] = 0;
				for(m=bm->MofY; m<12; m++){
					scheduledEffort = bm->EffortSchedule[sellernf][sellerns][m][expect_id];
					ExpCatch = bm->BlackBook[sellernf][sellerns][sp][m][expect_id];
					ExpEffort = bm->EffortSchedule[sellernf][sellerns][m][hist_id];
					bm->SUBFLEET_ECONprms[sellernf][sellerns][totPlanEffort_id] += scheduledEffort;
					bm->SUBFLEET_ECONprms[sellernf][sellerns][totPlanCatch_id] += scheduledEffort * ExpCatch / ExpEffort;
				}

				bm->SUBFLEET_ECONprms[buyernf][buyerns][totPlanEffort_id] = 0;
				bm->SUBFLEET_ECONprms[buyernf][buyerns][totPlanCatch_id] = 0;
				for(m=bm->MofY; m<12; m++){
					scheduledEffort = bm->EffortSchedule[buyernf][buyerns][m][expect_id];
					ExpCatch = bm->BlackBook[buyernf][buyerns][sp][m][expect_id];
					ExpEffort = bm->EffortSchedule[buyernf][buyerns][m][hist_id];
					bm->SUBFLEET_ECONprms[buyernf][buyerns][totPlanEffort_id] += scheduledEffort;
					bm->SUBFLEET_ECONprms[buyernf][buyerns][totPlanCatch_id] += scheduledEffort * ExpCatch / ExpEffort;
				}
    
				/* Get new aggregate supply and demand */		
				aggDemand = 0;
				aggSupply = 0;
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					for(nfid=0; nfid<sp_max_num_fishery; nfid++){
						if(nf == bm->Fisheries_Indices[sp][nfid]){
							for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
								cumCatch = bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];
								expectedCatch = bm->MonthAlloc[nf][ns][sp][month];
								prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
								prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];
								ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id];
								leaseQuota = bm->QuotaAlloc[nf][ns][sp][leased_id];

								/** Calculate aggregate demand and supply **/
								/* Aggregate demand - is sum of the differences between the cumulative catch
								+ expected future catch and the quota held already */
								aggDemand += cumCatch + expectedCatch - ownQuota - leaseQuota;
						
								/* Aggregate supply - here purchase quota is sold quota so need is negative */
								aggSupply += ownQuota + leaseQuota - cumCatch;
							}
						}
					}
				}
			}

			/* Step 2 see if there is anyone with full effort scedule but is expected to not fill their quota */

			s = nsort;
			b = 0;

			while(s >= 0 && (b < nsort && b >= 0)){
				s = nsort;
				supply = 0;
				while((supply <= 0) && (s >= 0)){
					/* Deconstructing ids from single sorted array - assuming ids in
					the sorted array are of the form ns*tnf*(12 - month) + (12 - month)*nf + month - bm->MofY */
					step1 = (int)(linearPI[sp][idd_id][s] / (nm + small));	/* First step in finding fishery_id and subfleet_id */
					sellerns = (int)(step1 / (tnf + small));			/* Finding subfleet_id */
					sellernf = step1 % tnf;								/* Finding the fishery_id */

					/* Use totPlanEffort and totPlanCatch calculated elsewhere */    
					supply = 0;
					totPlannedEffort = bm->SUBFLEET_ECONprms[sellernf][sellerns][totPlanEffort_id];
					totPlannedCatch = bm->SUBFLEET_ECONprms[sellernf][sellerns][totPlanCatch_id];
					cumCatch = bm->QuotaAlloc[sellernf][sellerns][sp][cumboatcatch_id];
					expectedCatch = bm->MonthAlloc[sellernf][sellerns][sp][month];
					prop_olease = bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id];
					prop_tlease = bm->QuotaAlloc[sellernf][sellerns][sp][templease_id];
					ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
					leaseQuota = bm->QuotaAlloc[sellernf][sellerns][sp][leased_id];
					effThresh = 30; /* Effort threshold as max can actually do 
									   - if effort = days fishing then 30 is thresh,
									   if seconds then 86400*30 etc */
					if((totPlannedEffort >= (12 - month) * effThresh) && ((totPlannedCatch + cumCatch) < (ownQuota + leaseQuota))){
						supply = (ownQuota + leaseQuota) - (totPlannedCatch + cumCatch);
					}
        
					if(supply <= 0)
						s--;
				} 

				b = 0;
				demand = 0;
				while((demand <= 0) && (b < nsort && b >= 0)){
					demand = 0;
					/* Deconstructing ids from single sorted array - assuming ids in
					the sorted array are of the form ns*tnf*(12 - month) + (12 - month)*nf + month - bm->MofY */
					step1 = (int)(linearPI[sp][idd_id][b] / (nm + small));	/* First step in finding fishery_id and subfleet_id */
					buyerns = (int)(step1 / (tnf + small));				/* Finding subfleet_id */
					buyernf = step1 % tnf;								/* Finding the fishery_id */
					buyermonth = (int)(linearPI[sp][idd_id][b]) % nm;	/* Finding the month_id */

					/* The expected increase in catch by filling the current month */
					if((max_month_effort - bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id] >= 1) && (bm->MargRent[buyernf][buyerns][sp][buyermonth] >= 0)){
						scheduledEffort = bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id];
						ExpCatch = bm->BlackBook[buyernf][buyerns][sp][buyermonth][expect_id];
						ExpEffort = bm->EffortSchedule[buyernf][buyerns][buyermonth][hist_id];
						prop_olease = bm->QuotaAlloc[buyernf][buyerns][sp][permolease_id];
						prop_tlease = bm->QuotaAlloc[buyernf][buyerns][sp][templease_id];
						ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[buyernf][buyerns][sp][owned_id];
						leaseQuota = bm->QuotaAlloc[buyernf][buyerns][sp][leased_id];
						cumCatch = bm->QuotaAlloc[buyernf][buyerns][sp][cumboatcatch_id];
						expectedIncreasedCatch = (max_month_effort - scheduledEffort) * ExpCatch / (ExpEffort + small);
						expectedCatch = 0;
						for(m=bm->MofY; m<12; m++){
							scheduledEffort = bm->EffortSchedule[buyernf][buyerns][m][expect_id];
							ExpCatch = bm->BlackBook[buyernf][buyerns][sp][m][expect_id];
							ExpEffort = bm->EffortSchedule[buyernf][buyerns][m][hist_id];
			                expectedCatch += scheduledEffort * ExpCatch / (ExpEffort + small);
						}
						demand = cumCatch + expectedCatch + expectedIncreasedCatch - ownQuota - leaseQuota;
            
					}
					if(demand <= 0)
						b++;
				} 

				if((demand <= 0.01) || (supply <= 0.01))
					break;
    
				max_month_effort = 30 * bm->SUBFLEET_ECONprms[buyernf][buyerns][nboat_id];
				trade(bm, sp, bm->MofY, buyernf, buyerns, sellernf, sellerns, demand, supply, buyermonth, -1, max_month_effort, llogfp);

				/* Use totPlanEffort and totPlanCatch calculated elsewhere 
					 FIX - AS NOT UPDATING EFFORT ETC HERE RIGHT?? WHY NEED TO CALCULATE IT AGAIN? */   
    
				if((demand <= 0.01) || (supply <= 0.01))
					break;
			}
		}
	}


	/* If dealing with packages not single species quota trading */
	if(!bm->sp_by_sp){
		/* Get ideal quota mix */
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				if(nf == bm->Fisheries_Indices[sp][nfid]){

				}
			}
		}


		/* See whose sale package is the closest match */
		

		/* Sort participating subfleet and fisheries based on size of matches
		   (want to sort based on size of difference between what is wanted
			and what is available 
		*/
		quicksort_dir(ax, bx, nsort, ascendflag);
	}

	/** Consolidation of holdings **/
	Consolidate_Allowed_Catches(bm, llogfp);

	return;
}


/************************************************************************************************************* 
Routine to trade quota
*/ 
void trade(MSEBoxModel *bm, int sp, int month, int buyernf, int buyerns, int sellernf, int sellerns, double demand, double supply, 
		   int buyermonth, int sellermonth, double max_month_effort, FILE *llogfp)
{
	double scheduledEffort, expectCPUE_b, expectCPUE_s, prop_olease, prop_tlease,
		ownQuota, final_VNR, p_buy, p_perm, rndnum, old_perm, new_perm, old_temp, new_temp;
	int nosupply;

	scheduledEffort = bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id];
	expectCPUE_b = bm->BlackBook[buyernf][buyerns][sp][buyermonth][expect_id] / (bm->EffortSchedule[buyernf][buyerns][buyermonth][hist_id] + small);
	expectCPUE_s = bm->BlackBook[sellernf][sellerns][sp][sellermonth][expect_id] / (bm->EffortSchedule[sellernf][sellerns][sellermonth][hist_id] + small);
			
	nosupply = 0;

	/* Calculate relevant probabiltities of buying versus leasing */
	prop_olease = bm->QuotaAlloc[buyernf][buyerns][sp][permolease_id];
	prop_tlease = bm->QuotaAlloc[buyernf][buyerns][sp][templease_id];
	ownQuota = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[buyernf][buyerns][sp][owned_id];

	/* Add leased quota to buyers information. First determine if bought, permanent ot
	   temporary lease. Also adjust sellers information accordingly.
	*/
	final_VNR = net_return[buyerns] - bm->buy_coefft * bm->QuotaAlloc[buyernf][buyerns][sp][quotaprice_id];
	p_buy = 1 / (1 + exp(-final_VNR));
	final_VNR = net_return[buyerns] - bm->perm_coefft * bm->QuotaAlloc[buyernf][buyerns][sp][quotaprice_id];
	p_perm = 1 / (1 + exp(-final_VNR));

	rndnum = drandom(0, 1);

	if(demand > supply){
    
        if((scheduledEffort + supply / (expectCPUE_b + small)) > max_month_effort){  // CHECK THAT THIS IS WHAT RICH MEANT
			supply = (max_month_effort - scheduledEffort) * expectCPUE_b;
			nosupply = 1;
		}

		/* Update holdings */
		if(rndnum < p_buy){
			/* Bought quota */
			bm->QuotaAlloc[buyernf][buyerns][sp][owned_id] += supply;
			bm->QuotaAlloc[sellernf][sellerns][sp][owned_id] -= supply;
		} else if (rndnum < p_perm){
			/* Adding permanent lease to buyers holdings */
			old_perm = bm->QuotaAlloc[buyernf][buyerns][sp][permilease_id] * bm->QuotaAlloc[buyernf][buyerns][sp][leased_id];
			new_perm = (old_perm + supply) / (bm->QuotaAlloc[buyernf][buyerns][sp][leased_id] + supply);
			bm->QuotaAlloc[buyernf][buyerns][sp][permilease_id] = new_perm;
			bm->QuotaAlloc[buyernf][buyerns][sp][leased_id] += supply;
			
			/* Noting changes in sellers holdings */
			old_perm = bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id] * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
			if(supply > ((1 - old_perm) * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id])){
				/* Exhaust owned and dip in to temporary leases */
				bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id] = 1.0;
				bm->QuotaAlloc[sellernf][sellerns][sp][leased_id] -= supply - (1 - old_perm) * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
			} else {
				/* All covered by owned quota */
				new_perm = (supply + old_perm) / (bm->QuotaAlloc[sellernf][sellerns][sp][owned_id] + small);
				bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id] = new_perm;
			}
		} else {
			/* Temporary leases only - exhaust own leases before touch owned quota */
			bm->QuotaAlloc[buyernf][buyerns][sp][leased_id] += supply;

			if(supply < bm->QuotaAlloc[sellernf][sellerns][sp][leased_id]){
				bm->QuotaAlloc[sellernf][sellerns][sp][leased_id] -= supply;
			} else {
				supply -= bm->QuotaAlloc[sellernf][sellerns][sp][leased_id];
				bm->QuotaAlloc[sellernf][sellerns][sp][leased_id] = 0;

				old_temp = bm->QuotaAlloc[buyernf][buyerns][sp][templease_id] * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
				new_temp = (old_temp + supply) / bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
				bm->QuotaAlloc[sellernf][sellerns][sp][templease_id] = new_temp;
			}
		}

		/* Update effort schedule accordingly */
        bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id] += supply / (expectCPUE_b + small);

		if(!nosupply && (sellermonth > -1)){
			bm->EffortSchedule[buyernf][sellerns][sellermonth][expect_id] -= (supply / (expectCPUE_s + small));
		} else {
			bm->EffortSchedule[buyernf][sellerns][sellermonth][expect_id] = 0;
		}

    } else {
		/* supply > demand */
    
        if((scheduledEffort + demand / (expectCPUE_b + small)) > max_month_effort){
            demand = (max_month_effort - scheduledEffort) * expectCPUE_b;
		}
		
		/* Update holdings */
		if(rndnum < p_buy){
			/* Bought quota */
			bm->QuotaAlloc[buyernf][buyerns][sp][owned_id] += demand;
			bm->QuotaAlloc[sellernf][sellerns][sp][owned_id] -= demand;
		} else if (rndnum < p_perm){
			/* Adding permanent lease to buyers holdings */
			old_perm = bm->QuotaAlloc[buyernf][buyerns][sp][permilease_id] * bm->QuotaAlloc[buyernf][buyerns][sp][leased_id];
			new_perm = (old_perm + demand) / (bm->QuotaAlloc[buyernf][buyerns][sp][leased_id] + demand);
			bm->QuotaAlloc[buyernf][buyerns][sp][permilease_id] = new_perm;
			bm->QuotaAlloc[buyernf][buyerns][sp][leased_id] += demand;
			
			/* Noting changes in sellers holdings */
			old_perm = bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id] * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
			if(demand > ((1 - old_perm) * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id])){
				/* Exhaust owned and dip in to own temporary leases */
				bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id] = 1.0;
				bm->QuotaAlloc[sellernf][sellerns][sp][leased_id] -= demand - (1 - old_perm) * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
			} else {
				/* All covered by owned quota */
				new_perm = (demand + old_perm) / (bm->QuotaAlloc[sellernf][sellerns][sp][owned_id] + small);
				bm->QuotaAlloc[sellernf][sellerns][sp][permolease_id] = new_perm;
			}
		} else {
			/* Temporary leases only - exhaust own leases before touch owned quota */
			bm->QuotaAlloc[buyernf][buyerns][sp][leased_id] += demand;

			if(demand < bm->QuotaAlloc[sellernf][sellerns][sp][leased_id]){
				bm->QuotaAlloc[sellernf][sellerns][sp][leased_id] -= demand;
			} else {
				demand -= bm->QuotaAlloc[sellernf][sellerns][sp][leased_id];
				bm->QuotaAlloc[sellernf][sellerns][sp][leased_id] = 0;
				
				old_temp = bm->QuotaAlloc[sellernf][sellerns][sp][templease_id] * bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
				new_temp = (old_temp + demand) / bm->QuotaAlloc[sellernf][sellerns][sp][owned_id];
				bm->QuotaAlloc[sellernf][sellerns][sp][templease_id] = new_temp;
			}
		}
                   
		/* Update effort schedule accordingly */
		bm->EffortSchedule[buyernf][buyerns][buyermonth][expect_id] += demand / (expectCPUE_b + small);

        if(sellermonth > -1){
            bm->EffortSchedule[buyernf][sellerns][sellermonth][expect_id] -= (demand / (expectCPUE_s + small));
		}                       
    }

	return;
}


