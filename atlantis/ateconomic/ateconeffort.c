/************************************************************************************

   File:	ateconeffort.c
   Author:	Beth Fulton
   Created:	10/5/2006
   Purpose:	C file for effort allocation for economic models for Atlantis
   Revisions: 10/5/2006 Created the file (to split it away from ateconresponse.c)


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
Effort Allocation routines

Annual
*/
void Annual_Effort_Schedule(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, month, sp, sp_max_num_fishery, nfid, checkmonth, ij,
		target1, target2, target3, targetsp1, targetsp2, targetsp3;
	double totexpect_return, EffpTrip, TripCost, ExpEffort, ExpCatch, ans,
		quota_avail, thiscatch, rndnum, expectedCatch, max_month_effort,
		maxcatch1, maxcatch2, maxcatch3, lost_pi, cumcatch, prop_olease, 
		prop_tlease;
	double min_month_effort = 1;

	/* Initialise expected catches and effort distribution */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			bm->SUBFLEET_ECONprms[nf][ns][ExpectedCatch_id] = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				bm->SUBFLEET_ECONprms[nf][ns][AnnualCatch_id] = bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];
				bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id] = 0;	// Reset annual total catch
				bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] = 0;
			}
		}
		for(ij=0; ij<bm->nbox; ij++){
			for(month=0; month<12; month++){
				bm->Effort_hdistrib[ij][nf][month] = 0.0;
			}
		}
	}

	/* Updated expectations */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			totexpect_return = 0;
			EffpTrip = bm->SUBFLEET_ECONprms[nf][ns][EffortPerTrip_id];
			TripCost = bm->SUBFLEET_ECONprms[nf][ns][cost_ind_id];
			max_month_effort = 30 * bm->SUBFLEET_ECONprms[nf][ns][nboat_id];

			if(max_month_effort < min_month_effort){
				/* Nothing to do here so clear the decks and continue with the next subfleet */

				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					for(month=0; month<12; month++){
						pi[nf][ns][month][sp] = 0;
						bm->MonthAlloc[nf][ns][sp][month] = 0;
						bm->EffortSchedule[nf][ns][month][expect_id] = 0;
						bm->BoxAlloc[nf][ns][month][current_id] = 0;
					}
					bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] = 0;
				}
				bm->SUBFLEET_ECONprms[nf][ns][ExpectedCatch_id] = 0;
				bm->SUBFLEET_ECONprms[nf][ns][totPlanEffort_id] = 0;
				bm->SUBFLEET_ECONprms[nf][ns][totPlanCatch_id] = 0;

				continue;
			}

			for(month=0; month<12; month++){
				ExpEffort = bm->EffortSchedule[nf][ns][month][hist_id];
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
					for(nfid=0; nfid<sp_max_num_fishery; nfid++){
						if(nf == bm->Fisheries_Indices[sp][nfid]){
							ExpCatch = bm->BlackBook[nf][ns][sp][month][expect_id];
							ans = (EffpTrip * bm->SP_FISHERYprms[sp][nfid][saleprice_id] 
								* ExpCatch / (ExpEffort + small)) - TripCost;
						}
					}

					if(ans < 0)
						ans = 0;
					pi[nf][ns][month][sp] = ans; 
					totexpect_return += ans;
				}
			}
			if(totexpect_return < 0)
				totexpect_return = 0;

			/* Normalise and determine new expected catch for the year based on Black Book entries */
			if(totexpect_return > 0){
				for(sp=0; sp<bm->K_num_fished_sp; sp++){
					thiscatch = 0;
					for(month=0; month<12; month++){
						pi[nf][ns][month][sp] /= (totexpect_return + small);
						bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] += bm->BlackBook[nf][ns][sp][month][expect_id];
						bm->MonthAlloc[nf][ns][sp][month] = bm->BlackBook[nf][ns][sp][month][expect_id];
					}
				}
			} 

			/** Identify species to target **/
			maxcatch1 = 0;
			maxcatch2 = 0;
			maxcatch3 = 0;
			target1 = -1;
			target2 = -1;
			target3 = -1;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				/* Find species providing highest expected catches */
				sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
				for(nfid=0; nfid<sp_max_num_fishery; nfid++){
					if(nf == bm->Fisheries_Indices[sp][nfid]){
						if(bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] > maxcatch1)
							target1 = sp;
						else if((bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] < maxcatch1) && (bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] > maxcatch2))
							target2 = sp;
						else if((bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] < maxcatch2) && (bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] > maxcatch3))
							target3 = sp;
					}
				}
			}

			/** Check for targeting shifts **/
			targetsp1 = (int)(bm->FISHERYprms[nf][mEff_targetsp1_id]);
			targetsp3 = (int)(bm->FISHERYprms[nf][mEff_targetsp2_id]);
			targetsp2 = (int)(bm->FISHERYprms[nf][mEff_targetsp3_id]);
			if(target1 != targetsp1){
				fprintf(llogfp,"Time: %e, %s subfleet %d switching to target %s (from %s)\n", 
					bm->dayt, bm->fisheryNAME[nf], ns, bm->spNAME[target1], bm->spNAME[targetsp1]);
				bm->FISHERYprms[nf][mEff_targetsp1_id] = target1;
			}
			if(target2 != targetsp2){
				fprintf(llogfp,"Time: %e, %s subfleet %d switching to target %s (from %s)\n", 
					bm->dayt, bm->fisheryNAME[nf], ns, bm->spNAME[target2], bm->spNAME[targetsp2]);
				bm->FISHERYprms[nf][mEff_targetsp2_id] = target2;
			}
			if(target3 != targetsp3){
				fprintf(llogfp,"Time: %e, %s subfleet %d switching to target %s (from %s)\n", 
					bm->dayt, bm->fisheryNAME[nf], ns, bm->spNAME[target2], bm->spNAME[targetsp2]);
				bm->FISHERYprms[nf][mEff_targetsp3_id] = target3;
			}

			/** Allocate general effort level **/
			bm->SUBFLEET_ECONprms[nf][ns][ExpectedCatch_id] = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				// As no quota used caught yet available quota is currently held quota
				prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
				prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];
				quota_avail = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id] + bm->QuotaAlloc[nf][ns][sp][leased_id]; 
				quota_avail *= ((100000000 / 20) / X_CN);  // Converted from mg to 100kg
				quota_avail = floor(quota_avail + 0.5);	   // So will not bother chasing final 50kg of quota

				while(quota_avail >= 0 || totexpect_return > 0){
					rndnum = drandom(0, 1);
					for(month=0; month<12; month++){
						/* Find first month where can expect to catch this proportion of the annual catch */
						if(rndnum < pi[nf][ns][month][sp]){ 
							checkmonth = month;
							break;
						}
					}
					/* Calculate in effort days and then correct to units used in the harvest library */
					bm->EffortSchedule[nf][ns][checkmonth][expect_id] += min(min_month_effort, max_month_effort - bm->EffortSchedule[nf][ns][checkmonth][expect_id]);
					
					/* If now have a full month of effort for checkmonth then reset pi so don't try this month again */
					if(bm->EffortSchedule[nf][ns][checkmonth][expect_id] < max_month_effort){
						lost_pi = pi[nf][ns][checkmonth][sp];
						pi[nf][ns][checkmonth][sp] = 0;
						totexpect_return = 0;
						for(month=0; month<12; month++){
							/* Find remnants of totexpect_return */
							totexpect_return += pi[nf][nf][month][sp];
							/* Renormalise pi */
							pi[nf][nf][month][sp] /= (1.0 - lost_pi + small);
						}
					}

					/* New expected catch for the month selected = current effort * historical CPUE */
					expectedCatch = bm->EffortSchedule[nf][ns][checkmonth][expect_id] * bm->BlackBook[nf][ns][sp][checkmonth][expect_id]
							/ (bm->EffortSchedule[nf][ns][checkmonth][hist_id] + small);
					cumcatch += expectedCatch;
					
					/* Update quota_avail - take away new expected catch to see amount remaining */
					quota_avail = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id] + bm->QuotaAlloc[nf][ns][sp][leased_id] - cumcatch;
					quota_avail *= ((100000000 / 20) / X_CN);  // Converted from mg to 100kg
					quota_avail = floor(quota_avail + 0.5);	   // So will not bother chasing final 50kg of quota
				}

				/* Finalise expected catches - as planned effort * historical CPUE per month */
				expectedCatch = 0;
				for(month=0; month<12; month++){
					expectedCatch += bm->EffortSchedule[nf][ns][month][expect_id] * bm->BlackBook[nf][ns][sp][month][expect_id]
						/ (bm->EffortSchedule[nf][ns][bm->MofY][hist_id] + small);
				}
				bm->QuotaAlloc[nf][ns][sp][spexpectcatch_id] = expectedCatch;
			}
			for(month=0; month<12; month++){
				bm->SUBFLEET_ECONprms[nf][ns][totPlanEffort_id] += bm->EffortSchedule[nf][ns][month][expect_id]; 

				/** Determine general effort location. Interpolate between historical map of CPUE and 
					last years map of CPUE - recorded at monthly level. Do this by finding difference
					between historical and last years total CPUE map for this subfleet, weighting
					it based on strength of memory (or flexibility to change) and add that weighted
					amount to the historical mapvto get the new map
				**/

				bm->BoxAlloc[nf][ns][month][expect_id] = bm->EffortSchedule[nf][ns][month][expect_id];
				bm->BoxAlloc[nf][ns][month][current_id] = bm->SUBFLEET_ECONprms[nf][ns][flexweight_id] * (bm->BoxAlloc[nf][ns][month][expect_id] - bm->BoxAlloc[nf][ns][month][hist_id]) 
					+ bm->BoxAlloc[nf][ns][month][hist_id];

				/* Consolidate effort allocation */
				for(ij=0; ij<bm->nbox; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						for(sp=0; sp<bm->K_num_fished_sp; sp++){
							bm->Effort_hdistrib[ij][nf][month] += bm->BoxAlloc[nf][ns][month][current_id] * bm->SpatialBlackBook[nf][ns][month][ij][hist_id];
						}
					}
				}
			}
			bm->SUBFLEET_ECONprms[nf][ns][ExpectedCatch_id] += expectedCatch;

			/* Calculate total scheduled effort and expected catch */
			bm->SUBFLEET_ECONprms[nf][ns][totPlanEffort_id] = 0;
			bm->SUBFLEET_ECONprms[nf][ns][totPlanCatch_id] = bm->SUBFLEET_ECONprms[nf][ns][ExpectedCatch_id];
		}
	}

	return;
}


/********* Monthly Effort Allocation ******************************************************/
void Monthly_Effort_Schedule(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, month, sp, ij;
	double expectedCatch, max_eff_ratio, max_month_effort, cumcatch, 
		expectedcatch, eff_ratio, cum_effort, old_effort;

	/* Updated effort expectations */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		max_eff_ratio = 0;
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			max_month_effort = 30 * bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				/** First to see where expected catch is sitting **/
				/* Actually caught */
				cumcatch = bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];

				/* Expected to catch */
				expectedCatch = 0;
				for(month=0; month<bm->MofY; month++){
					expectedcatch += bm->MonthAlloc[nf][ns][sp][month];
				}

				/* Scaling ratio */
				eff_ratio = expectedcatch / (cumcatch + small);

				/* Find maximum scalar */
				if(eff_ratio > max_eff_ratio)
					max_eff_ratio = eff_ratio;
			}			

			/** Rescale future effort to compensate - if appropriate **/
			if(eff_ratio > 0){
				cum_effort = 0;
				for(month=bm->MofY; month<12; month++){
					old_effort = bm->EffortSchedule[nf][ns][month][expect_id];
					bm->EffortSchedule[nf][ns][month][expect_id] = max_eff_ratio * bm->EffortSchedule[nf][ns][month][expect_id] + cum_effort;
					cum_effort = 0;
					if(bm->EffortSchedule[nf][ns][month][expect_id] > max_month_effort){
						cum_effort = bm->EffortSchedule[nf][ns][month][expect_id] - max_month_effort;
						bm->EffortSchedule[nf][ns][month][expect_id] = max_month_effort;
					}

					/** Rescale general effort location **/
					for(ij=0; ij<bm->nbox; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							bm->Effort_hdistrib[ij][nf][month] += (bm->EffortSchedule[nf][ns][month][expect_id] 
								/ (old_effort + small))	* bm->Effort_hdistrib[ij][nf][month];
						}
					}
				}
				if(cum_effort > 0){
					fprintf(llogfp,"Time: %e %s subfleet %d couldn't follow up on %e effort (as maxed out)\n",
						bm->dayt, bm->fisheryNAME[nf], ns, cum_effort);
				}
			}
		}
	}

	return;
}

/********* Daily Effort Allocation ********************************************************/
void Allocate_Final_Effort(MSEBoxModel *bm, FILE *llogfp)
{
	int end_run, nf, ij, ns, any_quota, sp, all_done, porti, flagfishhere;
	double max_month_effort, cumcatch, toteffort, CPUEbased, FCweight, Costscale,
		tempEffort, FCpressure, prop_olease, prop_tlease;

	/* Initialise effort distribution */
	for(ij=0; ij<bm->nbox; ij++){
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			bm->Effort_hdistrib[ij][nf][today_effort] = 0;
		}
	}

	/* Determine how close to the end of the month or year currently are */
	if((bm->TofY > 330) || (bm->DofM > 23))
		end_run = 1;
	else
		end_run = 0;

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			max_month_effort = 30 * bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
			
			/* Identify species with quota remaining - for each species
			   check if the subfleet has any remaining quota available.
			   If no quota is available it can't target that group and if
			   there is no available quota for any group then they will
			   not fish. 
			*/

			any_quota = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				cumcatch = bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id];
				prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
				prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];
				if(cumcatch > ((1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id] + bm->QuotaAlloc[nf][ns][sp][leased_id])){
					bm->QuotaAlloc[nf][ns][sp][over_id] = 1;
				} else {
					bm->QuotaAlloc[nf][ns][sp][over_id] = 0;
					any_quota = 1;
				}
			}
				

			/* Check if effort scheduled for the current month and if it is 
			   whether the effort scheduled for the month has already been exhausted.
			   If scheduled effort remains continue allocating it. 
			   Also if expected return less than fixed rate tie up y% of the subfleet.
			*/
			if(bm->EffortSchedule[nf][ns][bm->MofY][expect_id] <= bm->EffortSchedule[nf][ns][bm->MofY][current_id]){
				all_done = 1;
			} else {
				all_done = 0;
			}

			/* If quota remains (or quota management not in use) allocate
			   effort level based on expected returns. If this is the last
			   week of the month (or last month of the year) and total catch
			   is still less than allowed quota then the vessel will go
			   beyond what was scheduled
			*/
			if(all_done && any_quota && end_run){
				bm->EffortSchedule[nf][ns][bm->MofY][expect_id] = max_month_effort;
				all_done = 0;
			}

			if(!any_quota || all_done){
				/* If run out of quota in total (over all gruops) or done for the month skip ahead */
				continue;
			}


			/* Determine effort location - dependent on trip length, costs,
			   catch plans at higher temporal steps, spatial distribution
			   of target groups 
			*/
			toteffort = 0;
			for(ij=0; ij<bm->nbox; ij++){
				if(bm->boxes[ij].type != BOUNDARY){
					/* Start by finding optimal map based on CPUE - weighted by targetting
					   preferences - and constrained by zoning (spatial management).
					*/
					CPUEbased = bm->MPA[ij][nf] * (bm->SpatialCPUE[nf][ns][bm->MofY][ij]/(bm->SUBFLEET_ECONprms[nf][ns][cpue_ind_id] + small))
						* bm->EffortSchedule[nf][ns][bm->MofY][expect_id];

					/* Find petrol cost implications - as for alt_cpue_effort fleet dynamics
					   models in atmanage.lib
					*/
					FCweight = 0;
					for(porti=0; porti<bm->K_num_ports; porti++){

						/* See if ever an active port for this fishery */
						flagfishhere = bm->Port_Fishery[nf][porti];
						
						/* Check if currently active */
						if((bm->dayt < bm->Port_info[porti][port_start_id]) || (bm->dayt > bm->Port_info[porti][port_end_id]))
							flagfishhere = 0;
						
						Costscale = bm->SUBFLEET_ECONprms[nf][ns][varcost_id];

						/* If an active port than determine contribution to effort from that port 
						use the scalar Costscale to heighten or lessen effects of distance
						- so can also capture social and economic forces which may push
						fishers to either stay close to home or go far out to sea even when
						not economically efficent to do so */
						if(flagfishhere){
							FCweight += Costscale * bm->Speed_boat * bm->dt / bm->Port_distance[porti][ij];
						}
					}

					/* Interpolate between planned effort locations and CPUE-based ones (so shift across
					   as information spreads), but constrained by flexibility.
					*/
					tempEffort = bm->SUBFLEET_ECONprms[nf][ns][flexweight_id] * (CPUEbased - bm->Effort_hdistrib[ij][nf][bm->MofY])
						+ bm->Effort_hdistrib[ij][nf][bm->MofY];

					/* For final effort distribution take distribution based on plan update by immediate CPUE 
					   results (the ideal distribution effectively) and interpolate it with the current 
					   effort map, constrained by costs and trip length behaviour
					*/
					FCpressure = FCweight * (max(1.0,(bm->Speed_boat * bm->dt / bm->width)) * (tempEffort - bm->OldEffort[ij][nf]) + bm->OldEffort[ij][nf]);
					bm->SpatialBlackBook[nf][ns][bm->MofY][ij][current_id] = FCpressure;
					bm->Effort_hdistrib[ij][nf][calc_effort] += FCpressure;
					toteffort += FCpressure;
				}
			}

			/* Normalise calc_effort and calculate final realised effort per day prt fishery */
			for(ij=0; ij<bm->nbox; ij++){
				if(bm->boxes[ij].type != BOUNDARY){
					bm->Effort_hdistrib[ij][nf][today_effort] += (bm->EffortSchedule[nf][ns][bm->MofY][expect_id] / 30) * 
						(bm->Effort_hdistrib[ij][nf][calc_effort] / (toteffort + small));
				}
			}
		}
	}

	/* Calculate split-up of relative effort within each box for each subfleet */
	for(ij=0; ij<bm->nbox; ij++){
		toteffort = 0;
		if(bm->boxes[ij].type != BOUNDARY){
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
					toteffort += bm->SpatialBlackBook[nf][ns][bm->MofY][ij][current_id];
				}
			}

		/* Normalise relative effort per subfleet in each box (for use in Allocate_Catch()) */
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
					bm->SpatialBlackBook[nf][ns][bm->MofY][ij][current_id] /= (toteffort + small);
				}
			}
		}
	}

	return;
}

