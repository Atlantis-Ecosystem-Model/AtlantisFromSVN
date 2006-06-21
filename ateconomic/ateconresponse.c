/************************************************************************************

   File:	ateconresponse.c
   Author:	Beth Fulton
   Created:	27/9/2005
   Purpose:	C file for economic models for Atlantis
   Revisions: 27/9/2005 Created the file (to split it away from file
				where calculate indicators)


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
Boxmodel economics model - dynamics economics and response model (where make 
decisions on effort allocation in response to socio-economic drivers)
*/
void Economic_Response(MSEBoxModel *bm, FILE *llogfp)
{
	
	/* Economic decision - decide on target groups could be done here,
	   but currently done in Annual_Effort_Schedule
	
	   Investment-Disinvestment called here - so can determine whether
	   boats have entered/left the fishery.
	*/
	Update_Vessel_Numbers(bm, llogfp);

	/* Social considerations */
	Port_Growth(bm, llogfp);


	return;
}

/******************************************************************************************
Port population model - concerned with linking port population sizes to economics
(profits) of fisheries and landings at each port location
*/
void Port_Growth(MSEBoxModel *bm, FILE *llogfp)
{
	int porti, nf, ns, home_port, flagfishhere, flagchangePOP, POP_num_changes, i, 
		now_change, past_change;
	double POP_active_scale, pop_num, end_date, POPmultA, POPmultB, POPstart, 
		POPperiod, POP_scale;

	/* Initialise ports */
	for(porti=0; porti<bm->K_num_ports; porti++){
		portweight[porti] = 0;
	}
		
	/* Find fishing activity scalar */
	portweight[porti] = 0;
	for(nf=0; nf<bm->K_num_fisheries; nf++){	
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			/* Find main home port of the subfleet and weight heavily for that */
			home_port = (int)(bm->SUBFLEET_ECONprms[nf][ns][home_port_id]);
			portweight[home_port] += bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
		}
	}
		
	for(porti=0; porti<bm->K_num_ports; porti++){

		/* Check if currently active - only interested in active ports */
		if((bm->dayt < bm->Port_info[porti][port_start_id]) || (bm->dayt > bm->Port_info[porti][port_end_id]))
			flagfishhere = 0;
		if(!flagfishhere)
			continue;

		/* If fishery uses the port then add this to the activity scalar */
		for(nf=0; nf<bm->K_num_fisheries; nf++){	
			if(bm->Port_Fishery[nf][porti])
				portweight[porti]++;
		}

		/* Update activity index */
		bm->Port_info[porti][old_act_id] = bm->Port_info[porti][new_act_id];
		bm->Port_info[porti][new_act_id] = portweight[porti];
		POP_active_scale = bm->Port_info[porti][new_act_id] / (bm->Port_info[porti][old_act_id] + small);

		/* Basic Population Growth */
		pop_num = bm->Port_info[porti][population_id];
		flagchangePOP = (int)(bm->Port_info[porti][popchange_id]);
		POP_num_changes = (int)(bm->Port_info[porti][POP_num_changes_id]);
		if( flagchangePOP && (bm->dayt >= bm->POPchange[porti][0][start_id]) && (bm->POPchange[porti][0][start_id] != 0) ){
			for(i=0; i<POP_num_changes; i++){
				if( bm->dayt >= bm->POPchange[porti][i][start_id])
					now_change = i;
			}
			end_date = (bm->POPchange[porti][now_change][start_id] + bm->POPchange[porti][now_change][period_id]);
			past_change = now_change - 1;
			POPmultA = bm->POPchange[porti][now_change][mult_id];
			if(now_change > 0)
				POPmultB = bm->POPchange[porti][past_change][mult_id];
			else
				POPmultB = 1;
			POPstart = bm->POPchange[porti][now_change][start_id];
			POPperiod = bm->POPchange[porti][now_change][period_id] + small;
			
			if( end_date < bm->dayt ){
				POP_scale = POPmultA;
			} else {
				if( POPmultA >= POPmultB ){
					POP_scale = POPmultB + (POPmultA - POPmultB) * (bm->dayt - POPstart)
						/ POPperiod;
				}
				else {
					POP_scale = POPmultB - (POPmultB - POPmultA) * (bm->dayt - POPstart)
						/ POPperiod;
				}
			} 
		} else
			POP_scale = 1.0;

		bm->Port_info[porti][popactive_id] = pop_num * POP_scale * POP_active_scale;

	}

	return;
}

/********************************************************************************************
Update number of vessels per fleet (across subfleets) - also update market weighting
*/
void Update_Vessel_Numbers(MSEBoxModel *bm, FILE *llogfp)
{
	int ns, nf, sp, month, nyr, num_moving, fishery_id, subf_id, this_fishery,
		this_subfleet, best_sub, new_boats, porti, home_port, nfid;
	double max_marg_rent, overal_tot_marg_rent, tot_net_return, avg_net_return,
		final_net_return, resale, crew_size, final_VNR, p_decom, switch_cost,
		p_switch, rndnum, totportweight, totmarketwgt, marketwgt, rndnum2;

	/* Initialise */
	for(nf=0; nf<bm->K_num_fisheries; nf++){	
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			boats_free[nf][ns] = 0;
		}
	}

	/** Boats leaving or entering the fishery */
	for(nf=0; nf<bm->K_num_fisheries; nf++){	
		bm->FISHERYprms[nf][nvessel_id] = 0;
		max_marg_rent = 0;
		overal_tot_marg_rent = 0;
		best_subfleet[nf] = -1;
		tot_net_return = 0;

		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){

			/** Check for boats leaving fishery **/

			/* First find current net returns over a year to the fishery - assume
			   carries into future at this rate.
			*/
			tot_marg_rent[nf][ns] = 0;
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				for(month=0; month<12; month++){
					tot_marg_rent[nf][ns] += MargRent[nf][ns][sp][month];
				}
			}

			/* Find the net returns for use in relative probabilties below */
			net_return[ns] = 0;
			for(nyr=0; nyr<bm->yr_horizon; nyr++){
				net_return[ns] += ((tot_marg_rent[nf][ns] / (pow((1 + bm->interest_rate),nyr) + small)) / (bm->SUBFLEET_ECONprms[nf][ns][boat_size_id] + small));
			}
			tot_net_return += net_return[ns];

			/* Check for most profitable subfleet as new boats (if any) will enter here */
			if(tot_marg_rent[nf][ns] > max_marg_rent)
				best_subfleet[nf] = ns;
		}

		avg_net_return = tot_net_return / (bm->FISHERYprms[nf][nsubfleets_id] + small);

		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){

			/* If no boats in the subfleet currently skip ahead */
			if(!bm->SUBFLEET_ECONprms[nf][ns][nboat_id]){
				continue;
			}
			
			/** Find relative probabilities of decomissioning and switching of fleets **/
			final_net_return = net_return[ns] / (avg_net_return + small);
			resale = log((bm->SUBFLEET_ECONprms[nf][ns][resale_id] / (pow((1 + bm->interest_rate),nyr) + small)) / (bm->SUBFLEET_ECONprms[nf][ns][boat_size_id] + small));
			crew_size = log(bm->SUBFLEET_ECONprms[nf][ns][crew_size_id]);

			/* Decomissioning probabilty */
			final_VNR = bm->decom_return_coefft * final_net_return + bm->resale_coeff * resale - bm->decom_crew_coefft * crew_size;
			p_decom = 1 / (1 + exp(final_VNR));

			/* Switching probability */
			switch_cost = bm->SUBFLEET_ECONprms[nf][ns][switch_cost_id];
			final_VNR = bm->switch_return_coefft * final_net_return - bm->switch_coefft * switch_cost - bm->decom_crew_coefft * crew_size;
			p_switch = 1 / (1 + exp(-final_VNR));

			/* Simply switching fleets */
			rndnum = drandom(0, 1);
			if(rndnum < p_switch){
				rndnum2 = drandom(0, 1) * bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
				num_moving = (int)(min(1, floor(rndnum2)));
				boats_free[nf][ns] += num_moving;
			} else if(rndnum < p_decom){
			/* Actual decomissioning - nothing to do actually as will be lost below 
			   as num_moving not being reset
			*/
			} else {
			/* None leaving the fishery */
				num_moving = 0;
			}
			bm->SUBFLEET_ECONprms[nf][ns][nboat_id] -= num_moving;

			if(bm->SUBFLEET_ECONprms[nf][ns][nboat_id] < 0)
				bm->SUBFLEET_ECONprms[nf][ns][nboat_id] = 0;

			/* Total up the boats */
			bm->FISHERYprms[nf][nvessel_id] += bm->SUBFLEET_ECONprms[nf][ns][nboat_id];

		}
	}

	/* Move boats switching fisheries */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			if(!boats_free[nf][ns]){
				/* If none to swap skip it */ 
				continue;
			}
			
			/* First find best compatible subfleet in another fishery (based on vessel size) */
			max_marg_rent = 0;
			for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
				for(subf_id=0; subf_id<bm->FISHERYprms[fishery_id][nsubfleets_id]; subf_id++){

					if((bm->SUBFLEET_ECONprms[nf][ns][boat_size_id] > bm->min_size_buffer * bm->SUBFLEET_ECONprms[fishery_id][subf_id][boat_size_id]) && (bm->SUBFLEET_ECONprms[nf][ns][boat_size_id] < bm->max_size_buffer * bm->SUBFLEET_ECONprms[fishery_id][subf_id][boat_size_id])){
						if(tot_marg_rent[fishery_id][subf_id] > max_marg_rent){
							max_marg_rent = tot_marg_rent[fishery_id][subf_id];
							this_fishery = fishery_id;
							this_subfleet = subf_id;
						}
					}

				}
			}

			/* Switch boats to best alternative compatible fleet */
			bm->SUBFLEET_ECONprms[this_fishery][this_subfleet][nboat_id] += boats_free[nf][ns];
			bm->FISHERYprms[this_fishery][nvessel_id] += boats_free[nf][ns];
		}
	}

	/* Check for new boats - if new boats are allowed to enter */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		if(bm->FISHERYprms[nf][nvessel_id] < bm->FISHERYprms[nf][nlicence_id]){
			if(bm->flagnewboat){
				best_sub = best_subfleet[nf];
				new_boats = (int)(bm->FISHERYprms[nf][nlicence_id] - bm->FISHERYprms[nf][nvessel_id]);
				bm->FISHERYprms[nf][nvessel_id] = bm->FISHERYprms[nf][nlicence_id];
				bm->SUBFLEET_ECONprms[nf][best_sub][nboat_id] += new_boats;
			}
		}

	/** Update market weighting - to reflect which markets are being fed **/
		/* Initialise ports */
		for(porti=0; porti<bm->K_num_ports; porti++){
			portweight[porti] = 0;
		}

		/* Find new weighting */
		totportweight = 0;
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			/* Find main home port of the subfleet and weight heavily for that */
			home_port = (int)(bm->SUBFLEET_ECONprms[nf][ns][home_port_id]);
			portweight[home_port] += bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
			totportweight += bm->SUBFLEET_ECONprms[nf][ns][nboat_id];
		}

		/* Check of fishery uses the port and that the port is active */
		for(porti=0; porti<bm->K_num_ports; porti++){
			if(bm->Port_Fishery[nf][porti] && ((bm->dayt < bm->Port_info[porti][port_start_id]) || (bm->dayt > bm->Port_info[porti][port_end_id]))){
				portweight[porti]++;
				totportweight++;
			}
		}

		/* Normalise and allocate weighting from ports to markets */
		totmarketwgt = 0;
		for(porti=0; porti<bm->K_num_ports; porti++){
			marketwgt = bm->Port_info[porti][prime_market_id];
			totmarketwgt += marketwgt * (portweight[porti] / (totportweight + small));
		}

		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			nfid = bm->FisheriesID[sp][nf];
			if(nfid != No_such_fishery_id)
				bm->SP_FISHERYprms[sp][nfid][marketwgt_id] = totmarketwgt;
		}
	}
	return;
}

/******************************************************************************************
Effort Allocation routines

Annual
*/
void Annual_Quota_Allocation(MSEBoxModel *bm, FILE *llogfp)
{

	int sp, sp_max_num_fishery, nfid, nf, ns;
	double last_totQuota, last_owned_prop;

	for(sp=0; sp<bm->K_num_fished_sp; sp++){ 
		sp_max_num_fishery = bm->Fisheries_Indices[sp][tot_target_id];
		for(nfid=0; nfid<sp_max_num_fishery; nfid++){
			nf = bm->Fisheries_Indices[sp][nfid];
			last_totQuota = bm->TACamt[sp][nfid][old_id];
			for(ns=0; ns<bm->K_num_subfleet; ns++){
				/* Find old proportion */
				last_owned_prop = bm->QuotaAlloc[nf][ns][sp][owned_id] / (last_totQuota + small);

				/* Set new allocations - assume that permanent leases scale up and down 
				   with owned quota (for now don't worry about fixed tonage leases, instead
				   assume they lease 2% of the sellers quota etc, which is itself a 
				   percentage of the total TAC rather than fixed tonages.
				*/
				bm->QuotaAlloc[nf][ns][sp][owned_id] = last_owned_prop * bm->TACamt[sp][nfid][now_id];

				/* Reset temporary leases */
				bm->QuotaAlloc[nf][ns][sp][templease_id] = 0;			// Temporarily leased out
				bm->QuotaAlloc[nf][ns][sp][leased_id] = 0;				// Temporarily leased in
			}
		}
	}
	
	return;
}
				

/******************************************************************************************
Catch allocation routines (also cumulative effort updating

Distribute realised catch amongst subfleets
*/
void Allocate_Catch(MSEBoxModel *bm, FILE *llogfp)
{ 
	int nf, ns, sp, fishery_id, b, ij, targetsp1, targetsp2, targetsp3;
	double cpueval, totcatch, thiscatch, oldcpue, newcpue, target_scale;

	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			bm->SUBFLEET_ECONprms[nf][ns][CurrentCatch_id] = 0;
			/* Allocate catch from fleet amongst subfleets */
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				target_scale = 1.0;
				targetsp1 = (int)(bm->FISHERYprms[nf][mEff_targetsp1_id]);
				targetsp3 = (int)(bm->FISHERYprms[nf][mEff_targetsp2_id]);
				targetsp2 = (int)(bm->FISHERYprms[nf][mEff_targetsp3_id]);
				if((sp == targetsp1) && (sp == targetsp2) && (sp == targetsp3))
					target_scale = bm->targetscale;

				fishery_id = bm->FisheriesID[FPL_id][midwcCEP_id];
				if(fishery_id != No_such_fishery_id){
					for(b=0; b<bm->nbox; b++){
						totcatch = 0;
						for(ij=0; ij<bm->wcnz; ij++){
							thiscatch = target_scale * bm->Catch[b][sp][fishery_id][ij] * bm->SpatialBlackBook[nf][ns][bm->MofY][b][current_id];
							totcatch += thiscatch; 
							bm->SUBFLEET_ECONprms[nf][ns][CurrentCatch_id] += thiscatch;
							bm->QuotaAlloc[nf][ns][sp][cumboatcatch_id] += bm->SUBFLEET_ECONprms[nf][ns][CurrentCatch_id];
						}
						oldcpue = bm->SpatialCPUE[nf][ns][bm->MofY][b];
						newcpue = totcatch / (bm->Effort_hdistrib[ij][nf][today_effort] + small);
						bm->SpatialCPUE[nf][ns][bm->MofY][b] = (newcpue + oldcpue) / 2;
					}
				}
			}

			/* If a new month update values */
			if(bm->newmonth){
				/* Update cumulative realised effort expenditure */
				bm->SUBFLEET_ECONprms[nf][ns][AnnualEffort_id] += bm->SUBFLEET_ECONprms[nf][ns][CurrentEffort_id];
    
				/* Update expected effort */
				if(bm->EffortSchedule[nf][ns][bm->lastMofY][expect_id] > 0){
					bm->EffortSchedule[nf][ns][bm->lastMofY][hist_id] = bm->EffortSchedule[nf][ns][bm->lastMofY][hist_id] 
						* bm->SUBFLEET_ECONprms[nf][ns][effortDiscount_id] + bm->EffortSchedule[nf][ns][bm->lastMofY][expect_id];
				}

				/* Update expected catch and CPUE */
				cpueval = 0;
				if(bm->SUBFLEET_ECONprms[nf][ns][CurrentCatch_id] > 0){
					for(sp=0; sp<bm->K_num_fished_sp; sp++){
						bm->BlackBook[nf][ns][sp][bm->lastMofY][expect_id] = bm->BlackBook[nf][ns][sp][bm->lastMofY][expect_id] 
							* bm->SUBFLEET_ECONprms[nf][ns][effortDiscount_id] + bm->QuotaAlloc[nf][ns][sp][boatcatch_id];			
						cpueval += bm->BlackBook[nf][ns][sp][bm->lastMofY][expect_id] / bm->EffortSchedule[nf][ns][bm->lastMofY][hist_id];
					}
				}

				bm->SUBFLEET_ECONprms[nf][ns][ExpectCPUE_id] = cpueval;
			}
		}
	}
	return;
}

/******************************************************************************************
Routine calculating how much of each group each fleet may catch
*/
void  Consolidate_Allowed_Catches(MSEBoxModel *bm, FILE *llogfp)
{
	int nf, ns, sp, nfid, sp_max_num_fishery;
	double totallowedcatch, prop_olease, prop_tlease;

	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		sp_max_num_fishery = (int)(bm->Fisheries_Indices[sp][tot_target_id]);
		for(nf=0; nf<bm->K_num_fisheries; nf++){
			totallowedcatch = 0;
			for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
				/* Total per group */
				prop_olease = bm->QuotaAlloc[nf][ns][sp][permolease_id];
				prop_tlease = bm->QuotaAlloc[nf][ns][sp][templease_id];
				bm->QuotaAlloc[nf][ns][sp][totalallowed_id] = (1 - prop_olease - prop_tlease) * bm->QuotaAlloc[nf][ns][sp][owned_id]
					+ bm->QuotaAlloc[nf][ns][sp][leased_id];

				/* Allocating to fleet */
				for(nfid=0; nfid<sp_max_num_fishery; nfid++){
					if(nf == bm->Fisheries_Indices[sp][nfid]){
						totallowedcatch += bm->QuotaAlloc[nf][ns][sp][totalallowed_id];
					}
				}
			}
			bm->SP_FISHERYprms[sp][nfid][catch_allowed] = totallowedcatch;
		}
	}

	return;
}