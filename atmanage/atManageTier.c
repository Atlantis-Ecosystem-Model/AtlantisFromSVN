/**
 \file atManageTier.c
 \brief C file for running the tiers for the harvest control rules
 \ingroup atManageLib
 \author Beth Fulton 19/5/2013

  Based on Assessment.CPP from Sally Wayte

  From Natalie Dowling's paper on tiered harvest strategies:

  Table 2
Tier 	Description																		Coded
 0 		Robust assessment of F and B based on fishery dependent AND independent data     No
 1 		Robust assessment of F and B based on fishery dependent data ONLY				 Yes
 2 		Assessment of F and B based on fishery dependent and/or fishery independ. data	 Yes
 3 		Empirical estimates of F based on size and/or age data						  	 Yes - Catch curves, F
 4 		Empirical estimates of
			(a) relative biomass based on fishery dependent data						 Yes - CPUE based
			(b) within season changes to relative biomass based on fishery depend. data
			(c) relative biomass based on fishery independent surveys
 5 		Empirical estimates of F based on spatial distribution of effort relative		 Yes - surplus production, average length
 	 	 	 to species distribution
 6 		No estimate of biomass and F; use of fishery dependent sp. specific triggers 	 No
 7 		No estimate of biomass and F; use of fishery dependent triggers for				 No
  	  	  	 groups of species

************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "atManage.h"
#include "atHarvestLib.h"
#include <time.h>

#include "atSS3LinkLib.h"

/* Prototypes */
void Evaluation(MSEBoxModel *bm, int species, int year, FILE *llogfp, FILE *fid);
void getF20_40_48(MSEBoxModel *bm, int species, double *agesel, double *wt, double *mat, double natM, double hsteep, FILE *llogfp);
void get_T5_F20_40_48(MSEBoxModel *bm, int species, double bstart, double k, double r, FILE *llogfp);
void newTier3Rule(MSEBoxModel *bm, int species, int year, double current_catch, FILE *llogfp);
void newTierFour (MSEBoxModel *bm, int species, int year, double current_catch, double *avprop, FILE *llogfp);
void Tier_averages(MSEBoxModel *bm, int species, int year, int tier, double *current_catch, double *discard_rate,
		double **propcatch, double *avprop, double ***propcatch_reg, double **avprop_reg, FILE *llogfp);
void TierOne(MSEBoxModel *bm, int species, int year, FILE *llogfp);
void TierOneMimic(MSEBoxModel *bm, int species, int year, FILE *llogfp);
void TierThree_CC(MSEBoxModel *bm, int species, int year, double **propcatch, FILE *llogfp);
void TierThree_CCsel(MSEBoxModel *bm, int species, int year, double **propcatch, FILE *llogfp);
void Tier3Rule(MSEBoxModel *bm, int species, int year, double current_catch, FILE *llogfp);
void TierFour(MSEBoxModel *bm, int species, int year, double current_catch, double *avprop, FILE *llogfp);
void TierFive_AvLen(MSEBoxModel *bm, int species, int year, FILE *llogfp);
void TierFive_SP(MSEBoxModel *bm, int species, int year, FILE *llogfp, FILE *fid);
void WriteCPUE(MSEBoxModel *bm, int species, int region, FILE *fid);
void WriteResults(MSEBoxModel *bm, int species, int region, int year, FILE *llogfp, FILE *fid);
void YPR(MSEBoxModel *bm, int species, double fval, double natM, double *spbpr, double *wt, double *mat, double *sel, FILE *llogfp);

void downhill_simplex(MSEBoxModel *bm, int funkflag, int species, double **simplex, double *func, int npar, double ftol, int iter, int *ok, FILE *llogfp, double *xpar);

double getSlope(double *x, double *y, int n, FILE *llogfp);
double TierThree_trueF(MSEBoxModel *bm, int species, int year, double agesel95, FILE *llogfp);
double Transform(double par, double constraint, FILE *llogfp);
double UnTransform(double transpar, double constraint);

/* Output files */
static FILE *tierRBCfp;
static FILE *histCPUEfp;
static FILE *tier5fp;

static FILE * Init_tierRBC_File(MSEBoxModel *bm);
static FILE * Init_histCPUE_File(MSEBoxModel *bm);
static FILE * Init_tier5_File(MSEBoxModel *bm);

/********************************************************************************************************
 * \brief  Call the assessment code only if at start of "true assessment" period,
 * before then collate "historical data"
 *
 *  If doing the assessment then do stock assessment on historic data(up to year - 2)
 *  as assessment to calc this year's TAC happened last year on data from year before
 *  e.g. assessment performed in 2007 on data to end of 2006 is for 2008 TAC
 */
void CallTierAssessment(MSEBoxModel *bm, int species, int year, FILE *llogfp) {
	int nf;
	double TAC, RBC;
    int assess_flag_sp = (int) (FunctGroupArray[species].speciesParams[assess_flag_id]);

    if (!assess_flag_sp)
        return;

	// Check to see if historical data needed
	if(bm->RBCestimation.RBCspeciesParam[species][HistDataInit_id] == FALSE) {
		SS3Link_Init(bm, species);
	}
    
    bm->RBCestimation.RBCspeciesArray[species].CurrentYear = year;

	if(bm->RBCestimation.RBCspeciesParam[species][AssessStart_id] > year) {
        
        fprintf(llogfp, "Collecting data only - for %s in year %d (%e)\n", FunctGroupArray[species].groupCode, year, bm->dayt);

		/******* Historical data collection *******/

		// As Atlantis is providing the historical period then don't need HistProj()
		// Generate historical dataset (to HistYrMax) - calls GenData for each historical year

        
        fprintf(bm->logFile, "Year being done CallTierAssessment %d gendata bit\n", year);

        
        if((int)(FunctGroupArray[species].speciesParams[tier_id]) == tier3)
            printf("Time: %e %s has pre data gen sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
        
		// generate the appropriate data
		GenData(bm, species, year);

        if((int)(FunctGroupArray[species].speciesParams[tier_id]) == tier3)
            printf("Time: %e %s has post data gen sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
        
		// As no actual assessment yet just roll over any TACs
		TAC = 0.0;
		RBC = 0.0;
		for (nf = 0; nf < bm->K_num_fisheries; nf++) {
			// save TAC value so can compare to next year - don't modify now_id cases
			bm->TACamt[species][nf][old_id] = bm->TACamt[species][nf][now_id];
			bm->TACamt[species][nf][RBCold_id] = bm->TACamt[species][nf][RBCnow_id];
			TAC += bm->TACamt[species][nf][now_id];  // This is "old" as new one not set yet (and so old_id one is year before last)
			RBC += bm->TACamt[species][nf][RBCold_id];

		}
		  // For reporting
		bm->RBCestimation.RBCspeciesParam[species][TAC_old_id] = TAC;
		bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = TAC;
		bm->RBCestimation.RBCspeciesParam[species][TACest_id] = TAC;
        
        if((int)(FunctGroupArray[species].speciesParams[tier_id]) == tier3)
            printf("Time: %e %s has post TAC set sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
        

		// No actual assessment required so continue to the next species
		return;

	} else {
        
        fprintf(bm->logFile, "Year being done CallTierAssessment %d\n", year);

		/******* Actual assessment running *******/

        fprintf(llogfp, "Run tiered assessment for %s in year %d (%e)\n", FunctGroupArray[species].groupCode, year, bm->dayt);

		// generate the appropriate data
		GenData(bm, species, year);

		// do the actual assessment
		DoTierAssessment(bm, species, year, llogfp);
        
        // store values from each sim for later analysis
        Evaluation(bm, species, year, llogfp, tierRBCfp);

	}

	return;
}

/********************************************************************************************************
 * \brief  Do the assessment and get catches for next year
 *
 *  Routine to do the specified assessment on data up to end of year
 *  (i.e. assessment presumably happening in year on data to year-1), 
 *  and assessment set for coming year (may need to make delay 2 years)
 *  in which doing assessment (the input parameter 'year' here is the
 *  final year of data being collected and year-delay is used in assessment
 */
void DoTierAssessment(MSEBoxModel *bm, int species, int year, FILE *llogfp){
	double current_catch, tac_change, cpue_ratio;
	double maxprop, tacAss, tacPost, TAC, RBC, minCatch, lastHistCatch;
	double TAC_old, TACnf, RBCnf;
	double discard_rate = FunctGroupArray[species].speciesParams[est_discard_rate_id];
	double inc_check = (bm->prop_incTAC - 1.0);
	double dec_check = (1.0 - bm->prop_decTAC);
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[species][NumRegions_id]);
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);
	int AgeSel95 = bm->RBCestimation.RBCspeciesParam[species][AgeSel95_id];
	int tier = (int) (FunctGroupArray[species].speciesParams[tier_id]);
	int tiertype = (int) (bm->RBCestimation.RBCspeciesParam[species][tiertype_id]);
	int nyears = year + 1;
	int nf, nreg, CPUEfleet, assess_flag_sp, nfishery, index1, index2;
    int delay = bm->RBCestimation.AssessDelay;
    
    if (year - delay < 0)
        delay = year;  // So delay is long as possible even if not as long as desired
    
    // Now reset year so its the final year of the assessment historical data series used
    year = year - delay;
        
	int do_debug = 0;
	if((bm->debug == debug_quota) && (bm->which_check == species)){
		do_debug = 1;
	}
    

	// Check to see if worth continuing
	assess_flag_sp = (int) (FunctGroupArray[species].speciesParams[assess_flag_id]);
	if (!assess_flag_sp)
		return;

	/* If only resetting Fs skip ahead now */
	if (FunctGroupArray[species].speciesParams[flagFonly_id])
		return;

    
    if((int)(FunctGroupArray[species].speciesParams[tier_id]) == tier3)
        printf("Time: %e %s has pre init sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
 
    
	bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = FALSE;  // For purposes of sending warning messages later

    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].propcatch, Nfleets, nyears, 0.0);
    Util_Init_3D_Double(bm->RBCestimation.RBCspeciesArray[species].propcatch_reg, Nfleets, Nregions, nyears, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].avprop, Nfleets, 0.0);
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].avprop_reg, Nfleets, Nregions, 0.0);

	/******* Find total old TAC *******/
	TAC_old = 0.0;
	for (nf = 0; nf < bm->K_num_fisheries; nf++){
        if (!bm->FISHERYprms[nf][flagrecfish_id] && bm->inQuota[nf][species])
            TAC_old += bm->TACamt[species][nf][now_id] * bm->X_CN * mg_2_tonne;  // This is "old" as new one not set yet (and so old_id one is year before last)
	}
	bm->RBCestimation.RBCspeciesParam[species][TAC_old_id] = TAC_old;

	// find final historical year catch
	lastHistCatch = 0.0;
	for (nf = 0; nf < Nfleets; nf++) {
		for (nreg = 0; nreg < Nregions; nreg++){
			lastHistCatch += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][year];
		}
	}
    
    if((int)(FunctGroupArray[species].speciesParams[tier_id]) == tier3)
        printf("Time: %e %s has post past TAC sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
    

	/******* Calculate average current catch and discard rate - from catch data *******/
	Tier_averages(bm, species, year, tier, &current_catch, &discard_rate, bm->RBCestimation.RBCspeciesArray[species].propcatch, bm->RBCestimation.RBCspeciesArray[species].avprop, bm->RBCestimation.RBCspeciesArray[species].propcatch_reg, bm->RBCestimation.RBCspeciesArray[species].avprop_reg, llogfp);

    if((int)(FunctGroupArray[species].speciesParams[tier_id]) == tier3)
        printf("Time: %e %s has post tier average sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
    
	/******* Do the tier analyses *******/
	switch (tier){
	case tier0: /* ----------- No future catches ---------- */
        bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = 1;
        RBC = bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = TAC_old;
		break;
	case tier1: /* ----------- Tier 1 --------------------- */
            if (!bm->RBCestimation.UseSS) {
                TierOneMimic(bm, species, year, llogfp);   // calculate RBC from perfect information + error
            } else {
                TierOne(bm, species, year, llogfp);          // use SS to do Tier 1 analysis
            }
		break;
	case tier2: /* ----------- Tier 2 --------------------- */
		// No nothing for now so set it as an assess fail until rules for this tier are instituted
        bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = 1;
        RBC = bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = TAC_old;
		break;
	case tier3: /* ------------ Tier 3 --------------------- */
		bm->RBCestimation.RBCspeciesParam[species][True_F_id] = TierThree_trueF(bm, species, year, AgeSel95, llogfp);
		bm->RBCestimation.RBCspeciesParam[species][True_F48_id] = bm->RBCestimation.RBCspeciesParam[species][F48_id];
		//-------- calculate current F  (global Fcurr)

		switch ((int)(bm->RBCestimation.RBCspeciesParam[species][Tier3_Fcalc_id])){
		case 1: // ----- catch curves (old T3)
			if ( AgeSel95 > (FunctGroupArray[species].numCohorts-1)) {
				quit("Catch curves will not work for this species because age at full selectivity > maximum age\n");
			} else {
				TierThree_CC(bm, species, year, bm->RBCestimation.RBCspeciesArray[species].propcatch, llogfp);
			}
			break;
		case 2: // ----- catch curves with selectivity  (new T3)
			TierThree_CCsel(bm, species, year, bm->RBCestimation.RBCspeciesArray[species].propcatch, llogfp);
			break;
		case 3:  // ----- true F
			bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] = bm->RBCestimation.RBCspeciesParam[species][True_F_id];
			// if using true F use only final year's catch + true discard ***************
			current_catch = 0.0;
			for (nf = 0; nf < bm->K_num_fisheries; nf++)
				for (nreg = 1; nreg < Nregions; nreg++)
					current_catch += Harvest_Get_TotCumCatch(species, nf, bm->thisyear);   // True catchs and discards
			break;
		}

		// ---------  apply tier 3 rule to get RBC
		if (tiertype == orig_tier_rule) {   // original rule
			Tier3Rule(bm, species, year, current_catch, llogfp);
		} else if (tiertype == new_tier_rule) {    // Neils' new rule
			newTier3Rule(bm, species, year, current_catch, llogfp);
		}
		break;
	case tier4: // ----------------  tier 4 --------------------
		if (tiertype == orig_tier_rule) {
			TierFour(bm, species, year, current_catch, bm->RBCestimation.RBCspeciesArray[species].avprop, llogfp);
		} else if (tiertype == new_tier_rule) {
            newTierFour(bm, species, year, current_catch, bm->RBCestimation.RBCspeciesArray[species].avprop, llogfp);
		}
		break;
	case tier5: //  ---------------- tier 5 --------------------
		if (tiertype == orig_tier_rule) {         // Surplus production
			TierFive_SP(bm, species, year, llogfp, tier5fp);
		} else if (tiertype == new_tier_rule) {    // av length
			TierFive_AvLen(bm, species, year, llogfp);
			newTier3Rule(bm, species, year, current_catch, llogfp);
		}
		break;
	case tier6: //  ---------------- tier 6 --------------------
		break;
	case tier7: //  ---------------- tier 7 --------------------
		break;
	default:
		printf("No such tier (%d)\n", tier);
		fprintf(llogfp,"No such tier (%d)\n", tier);
		quit("");
		break;

	}
	RBC = bm->RBCestimation.RBCspeciesParam[species][RBCest_id];

	/******* Now calculate TAC from RBC *******/
	if (tier == tier0 ) { //------------- no change in future catches ---------------
		RBC = 0.0;
		TAC = 0.0;
        bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = 0.0;
        for (nf = 0; nf < bm->K_num_fisheries; nf++) {
            if (!bm->FISHERYprms[nf][flagrecfish_id] && bm->inQuota[nf][species]) {
                RBC += bm->TACamt[species][nf][RBCold_id] * bm->X_CN * mg_2_tonne;
                TAC += bm->TACamt[species][nf][old_id] * bm->X_CN * mg_2_tonne;
                bm->RBCestimation.RBCspeciesParam[species][TACpost_id] += bm->TACamt[species][nf][old_id] * bm->X_CN * mg_2_tonne;
            }
        }
	} else {
		//  if Tier 1 assessment and SS has not converged, ignore this assessment and set catches to
		//  those used in previous year
		// TODO: Ask Sally if AssessFail case should only apply to Tier1 as the note says
		if (bm->RBCestimation.RBCspeciesParam[species][AssessFail_id]) {
			RBC = 0.0;
			TAC = 0.0;
			bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = 0.0;
			for (nf = 0; nf < bm->K_num_fisheries; nf++) {
                if (!bm->FISHERYprms[nf][flagrecfish_id] && bm->inQuota[nf][species]) {
                    RBC += bm->TACamt[species][nf][RBCold_id] * bm->X_CN * mg_2_tonne;
                    TAC += bm->TACamt[species][nf][old_id] * bm->X_CN * mg_2_tonne;
                    bm->RBCestimation.RBCspeciesParam[species][TACpost_id] += bm->TACamt[species][nf][old_id] * bm->X_CN * mg_2_tonne;
                }
			}
            
            if (do_debug) {
                fprintf(llogfp, "As AssessFail: %e, Time: %e, %s, year: %d, RBC: %e, TAC: %e\n",
                        bm->RBCestimation.RBCspeciesParam[species][AssessFail_id], bm->dayt, FunctGroupArray[species].groupCode, year, RBC, TAC);
            }

		} else {
			// remove discards (unless using Tier 1 perfect info 25/3/09 or Tier 1 SS as RBC is retained)
			if (tier == tier1 )
				bm->RBCestimation.RBCspeciesParam[species][TACdisc_id] = RBC;
			else
				bm->RBCestimation.RBCspeciesParam[species][TACdisc_id] = RBC - discard_rate * RBC;

			// apply post-assessment CPUE indicator rule, use CPUE from next year of data
			if (bm->RBCestimation.PostRule > 0) {
				tacAss = bm->RBCestimation.RBCspeciesParam[species][TACdisc_id];
				// which fleet has highest proportion of catch (av over last 5 years) ?
				maxprop = 0;
				CPUEfleet = 0;
				for (nf = 0; nf < Nfleets; nf++){
					if (bm->RBCestimation.RBCspeciesArray[species].avprop[nf] > maxprop) {
						maxprop = bm->RBCestimation.RBCspeciesArray[species].avprop[nf];
						CPUEfleet = nf;
					}
				}
                
                if(delay) {
                    index1 = year;
                    index2 = year+1;
                } else {
                    index1 = year-1;
                    index2 = year;
                }
                
				cpue_ratio = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[CPUEfleet][0][index2] / bm->RBCestimation.RBCspeciesArray[species].CPUEgen[CPUEfleet][0][index1];

				if (bm->RBCestimation.PostRule == 1)
					tacPost = tacAss * (1.0 + bm->RBCestimation.RBCspeciesParam[species][CPUEmult_id] * (cpue_ratio - 1));
				else if (bm->RBCestimation.PostRule == 2)
					tacPost = tacAss * (1.0 + bm->RBCestimation.RBCspeciesParam[species][CPUEmult_id] * log(cpue_ratio) / exp(1.0));

				tac_change = (tacAss - tacPost) / tacAss;
				if (tac_change > inc_check)
					bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = tacAss - inc_check * tacAss;
				else if (tac_change < dec_check)
					bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = tacAss + dec_check * tacAss;
				else
					bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = tacPost;

				if (do_debug) {
					fprintf(llogfp, "Time: %e, %s, year: %d, RBC: %e, tacAss: %e, tacPost: %e, TACpost: %e, CPUEfleet: %d\n",
							bm->dayt, FunctGroupArray[species].groupCode, year, RBC, tacAss, tacPost, bm->RBCestimation.RBCspeciesParam[species][TACpost_id], CPUEfleet);
				}
			} else
				bm->RBCestimation.RBCspeciesParam[species][TACpost_id] = bm->RBCestimation.RBCspeciesParam[species][TACdisc_id];

			//  implement +/- constraints on TAC change (was 50% in sally code)
			tac_change = (TAC_old - bm->RBCestimation.RBCspeciesParam[species][TACpost_id]) / TAC_old;

			if (tac_change > inc_check)
				TAC = TAC_old - inc_check * TAC_old;
			else if (tac_change < bm->prop_decTAC)
				TAC = TAC_old + dec_check * TAC_old;
			else
				TAC = bm->RBCestimation.RBCspeciesParam[species][TACpost_id];

			// implement no change if TAC differs by less than min threshold (set to 10% in Sally code)
			if (fabs(tac_change) < bm->RBCestimation.min_TACchange)
				TAC = TAC_old;

			// TAC = TACpost;   // only if want no constraints
			minCatch = FunctGroupArray[species].speciesParams[MinCatch_id] * lastHistCatch;
			if (TAC < minCatch)
				TAC = FunctGroupArray[species].speciesParams[MinCatch_id];   //	MinCatch set to 5% of final year historic catch
            
            
            if (do_debug) {
                fprintf(llogfp, "Time: %e, %s, year: %d TAC: %e tac_change: %e TAC_old: %e TACpost: %e  min_TACchange %e minCatch: %e MinCatch: %e lastHistCatch: %e\n",
                        bm->dayt, FunctGroupArray[species].groupCode, year, TAC, tac_change, TAC_old, bm->RBCestimation.RBCspeciesParam[species][TACpost_id], bm->RBCestimation.min_TACchange, minCatch, FunctGroupArray[species].speciesParams[MinCatch_id], lastHistCatch);
            }
            
		}
	}

	bm->RBCestimation.RBCspeciesParam[species][TACest_id] = TAC;  // For reporting

    // Convert back to mg for use in Atlantis
    TAC /= (bm->X_CN * mg_2_tonne);
    RBC /= (bm->X_CN * mg_2_tonne);
    
	// allocate retained catch to fleets and regions, based on previous relative allocation - for commercial fisheries only (for now)
	for (nfishery = 0; nfishery < bm->K_num_fisheries; nfishery++) {
        if (!bm->FISHERYprms[nfishery][flagrecfish_id] && bm->inQuota[nfishery][species]) {
            
            // Proportion of the total TAC to provide this fleet
            TACnf = TAC * (bm->TACamt[species][nfishery][now_id] / (TAC_old + small_num));
            RBCnf = RBC * (bm->TACamt[species][nfishery][now_id] / (TAC_old + small_num));

            // save TAC value so can compare to next year
            bm->TACamt[species][nfishery][old_id] = bm->TACamt[species][nfishery][now_id];
            bm->TACamt[species][nfishery][RBCold_id] = bm->TACamt[species][nfishery][RBCnow_id];
            bm->TACamt[species][nfishery][now_id] = TACnf;
            bm->TACamt[species][nfishery][RBCnow_id] = RBCnf;
            
            fprintf(llogfp, "Time: %e %s fishery %d TAC %e (RBC %e) TAC_old: %e, RBC_old: %e\n",
                    bm->dayt, FunctGroupArray[species].groupCode, nfishery, TACnf, RBCnf, TAC_old, bm->TACamt[species][nfishery][RBCold_id]);
        }
	}


	if (do_debug){
		fprintf(llogfp, "Time: %e, %s current_catch: %e, Fcurr: %e, RBC: %e, discard_rate: %e, TAC: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, current_catch,
				bm->RBCestimation.RBCspeciesParam[species][Fcurr_id], RBC, discard_rate, TAC);
	}

	return;

}

/********************************************************************************************************
 * \brief  Tier_averages
 * Description: calculate average total catch  over last x (4) years for each fleet, sum over fleets
 *              get average discard rate combined over all fleets for last x (4) years
 *
 */

void Tier_averages(MSEBoxModel *bm, int species, int year, int tier, double *current_catch, double *discard_rate,
		double **propcatch, double *avprop, double ***propcatch_reg, double **avprop_reg, FILE *llogfp)
{
	int nf, iy, sumregion, nreg, MinCyr, MaxCyr, DiscType, nyears, startyear;
	double ccurr, meancatch, avrate, curcatch, sumcatch, indexcount;
	double fltdiscbio, totdiscbio, totretbio;
	int CCsel_years = bm->RBCestimation.RBCspeciesParam[species][CCsel_years_id];
	int AgeSel50 = bm->RBCestimation.RBCspeciesParam[species][AgeSel50_id];
	int Tier3_time = bm->RBCestimation.RBCspeciesParam[species][Tier3_time_id];
	int Tier3_Fcalc = bm->RBCestimation.RBCspeciesParam[species][Tier3_Fcalc_id];
	int Tier4_avtime = bm->RBCestimation.RBCspeciesParam[species][Tier4_avtime_id];
	int Tier4_CPUEyrmin = bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmin_id];
	int Tier4_CPUEyrmax = bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmax_id];
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[species][NumRegions_id]);
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);
	double nyrs;

	int do_debug = 0;
	//if((bm->debug == debug_quota) && (bm->which_check == species)){
		do_debug = 1;
	//}

	sumregion = 0;  // region=0 is sum over regions

	/* Sally deleted code snippet AA was here */

	// work out proportion of catch taken by each fleet and region in each of last 5 years of data in the assessment
	// assessments don't know about regions, but need to know the proportion of catch by region
	// and fleet so can allocate TACs
    startyear = year-4;
    if (startyear < 0) startyear = 0;
	for (iy = startyear; iy < year+1; iy++) {
		sumcatch = 0.0;
		for (nreg = 0; nreg < Nregions ; nreg++){
			for (nf = 0; nf< Nfleets; nf++){
				//sumcatch += Harvest_Get_TotCumCatch(species, nf, iy);   Use this if want true catch and for loop is over K_num_fisheries
                sumcatch += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][iy];  // Use this for "pseudo-data" in MSE and summing oonly over assessment NumFisheries
                if (bm->flagTACincludeDiscard) {
                    sumcatch += bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][nreg][iy];
                }
			}
		}
        // Similarly to above could get true catch using Harvest_Get_TotCumCatch(), but makes more sense in MSE to use the "pseudo-data" instead
		for (nf = 0; nf< Nfleets; nf++){
            for (nreg = 0; nreg < Nregions ; nreg++){
                if (sumcatch > 0.0) {
                    if (bm->flagTACincludeDiscard) {
                        propcatch_reg[nf][nreg][iy] = (bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][iy] + bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][nreg][iy]) / (sumcatch + small_num);
                    } else
                        propcatch_reg[nf][nreg][iy] = bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][iy] / (sumcatch + small_num);

                } else
                    propcatch_reg[nf][nreg][iy] = 0.0;
                propcatch[nf][iy] += propcatch_reg[nf][nreg][iy];
			}
		}
	}

	/* Sally deleted code snippet AB was here */

	// calculate average proportion of catch in each fleet and region over last 5 years of assessment data
    startyear = year-4;
    if (startyear < 0) startyear = 0;
	for (nf = 0; nf< Nfleets; nf++){
		for (nreg = 0; nreg < Nregions ; nreg++){
			for (iy = startyear; iy < year+1; iy++) {
				avprop_reg[nf][nreg] += propcatch_reg[nf][nreg][iy];
			}
			avprop_reg[nf][nreg] /= bm->RBCestimation.num_avg_year;
			avprop[nf] += avprop_reg[nf][nreg];
		}
	}

	// years over which to average catch
	switch(tier){
	case tier0:
	case tier1:
	case tier2: /* nothing to do */
		MinCyr = year - 4;  // ***** was year
		MaxCyr = year;
		break;
	case tier3:
		if (Tier3_time == 1) { // most recent  years
			MinCyr = year-3;
			MaxCyr = year;
		}
		else if (Tier3_time==2) {
			// CCsel_years/2.0 is subtracted because F is av over 5 most recent years CCs, want catch av to match
			MinCyr = year - ((FunctGroupArray[species].numCohorts-1) - AgeSel50) - ceil(CCsel_years/2.0);
			MaxCyr = year - ceil(CCsel_years/2.0);
		}
		if (Tier3_Fcalc == 3) {  // true
			MinCyr = year;
			MaxCyr = year;
		}
		break;
	case tier4:
		if (Tier4_avtime > 0) {
			MinCyr = year - Tier4_avtime + 1;
			MaxCyr = year;
		}
		else if (Tier4_avtime == 0) {
			MinCyr = Tier4_CPUEyrmin;
			MaxCyr = Tier4_CPUEyrmax;
		}
		break;
	case tier5:
		MinCyr = year - ((FunctGroupArray[species].numCohorts-1) - AgeSel50);
		MaxCyr = year;
		break;
	default:
		quit("No such tier");
		break;
	}

    if (MaxCyr < 0) MaxCyr = 0;
    if (MinCyr < 0) MinCyr = 0;
    
	nyears = MaxCyr - MinCyr + 1;
	nyrs = (double)(nyears);

// calculate average total catch (discard + retained) over last nyears years for each fleet, sum over fleets (for Tier 3 rule)
	curcatch = 0.0;
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].discrate, nyears, 0.0);

	for (nf = 0; nf < Nfleets; nf++){
		DiscType = bm->RBCestimation.RBCspeciesArray[species].DiscardType[nf];

        // calculate weighted average discard rate over last 4 years by fleet
        startyear = year-3;
        if (startyear < 0) startyear = 0;
		for (iy = startyear; iy < year+1; iy++){
			if (bm->RBCestimation.RBCspeciesArray[species].DiscYears[nf][iy] > 0)   // presumably these will be generated if testing tier 3
			{
				if (DiscType == 1)
					bm->RBCestimation.RBCspeciesArray[species].discrate[iy] = bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy]
					               / (bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy]
					                  + bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy]);
				else if (DiscType == 2)
					bm->RBCestimation.RBCspeciesArray[species].discrate[iy] = bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy];
			}
            
            if(do_debug)
                fprintf(llogfp,"Time: %e %s iy: %d DiscYears: %d, discrate: %e\n", bm->dayt, FunctGroupArray[species].groupCode, iy,
                    bm->RBCestimation.RBCspeciesArray[species].DiscYears[nf][iy], bm->RBCestimation.RBCspeciesArray[species].discrate[iy]);
		}
		avrate = 8 * bm->RBCestimation.RBCspeciesArray[species].discrate[year];
        indexcount = 8.0;
        
        if ((year-1) > 0) {
            avrate += 4 * bm->RBCestimation.RBCspeciesArray[species].discrate[year-1];
            indexcount += 4.0;
        }
        if ((year-2) > 0) {
            avrate += 2 * bm->RBCestimation.RBCspeciesArray[species].discrate[year-2];
            indexcount += 2.0;
        }
        if ((year-3) > 0) {
            avrate += bm->RBCestimation.RBCspeciesArray[species].discrate[year-3];
            indexcount += 1.0;
        }
        avrate /= indexcount;

		// calculate av landed catch over last maxyr-minyr+1 years
		meancatch = 0;
		for (iy = MinCyr; iy< MaxCyr+1; iy++) {
			meancatch += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy];
			// meancatch += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy]
            //                + true_discards;  we would need to get this last term from Atlantis operating model array so getting using avrate
            
            fprintf(llogfp, "Time: %e %s iy: %d nf: %d, catch: %e meancatch: %e\n", bm->dayt, FunctGroupArray[species].groupCode, iy, nf,
                    bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy], meancatch);
            
		}
		meancatch = meancatch / nyrs;

        fprintf(llogfp, "Time: %e %s iy: %d nf: %d, meancatch: %e nyrs: %e\n", bm->dayt, FunctGroupArray[species].groupCode, iy, nf,
                meancatch, nyrs);

		// ideally would use past discard rates to adjust these historic catches, but mostly don't have them
		// so use recent av discard rate instead (could test this)

		ccurr = meancatch + avrate * meancatch / (1.0 - avrate);

		curcatch += ccurr;
        
        if(do_debug)
            fprintf(llogfp,"Time: %e %s curcatch: %e ccurr: %e meancatch: %e avrate: %e meancatch: %e\n",
                bm->dayt, FunctGroupArray[species].groupCode, curcatch, ccurr, meancatch, avrate, meancatch);
        
	}
	*current_catch = curcatch;


// get average discard rate combined over all fleets for last 4 years
    startyear = year-3;
    if (startyear < 0) startyear = 0;
	for (iy = startyear; iy < year+1; iy++){
		totdiscbio = 0.0;
		totretbio = 0.0;
		// sum over fleets
		for (nf = 0; nf < Nfleets; nf++){
			if (DiscType==1)    // biomass
				fltdiscbio = bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy];
			else if (DiscType==2)    // fraction of total
				fltdiscbio = bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy] * bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy] / (1.0 - bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy]);
			totdiscbio = totdiscbio + fltdiscbio;
			totretbio = totretbio + bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy];
		}
		bm->RBCestimation.RBCspeciesArray[species].discrate[iy] = totdiscbio / (totretbio + totdiscbio);
	}
    avrate = 8 * bm->RBCestimation.RBCspeciesArray[species].discrate[year];
    indexcount = 8.0;
    
    if ((year-1) > 0) {
        avrate += 4 * bm->RBCestimation.RBCspeciesArray[species].discrate[year-1];
        indexcount += 4.0;
    }
    if ((year-2) > 0) {
        avrate += 2 * bm->RBCestimation.RBCspeciesArray[species].discrate[year-2];
        indexcount += 2.0;
    }
    if ((year-3) > 0) {
        avrate += bm->RBCestimation.RBCspeciesArray[species].discrate[year-3];
        indexcount += 1.0;
    }
	*discard_rate = avrate / indexcount;

	if (do_debug){
		fprintf(llogfp,"Proportion of catch taken by each fleet in each of last 5 years\n");
        startyear = year-4;
        if (startyear < 0) startyear = 0;
		for (iy=startyear; iy< year+1; iy++){
			fprintf(llogfp, "Year: %d ", iy);
			for (nf = 0; nf < Nfleets; nf++)
				fprintf(llogfp, "nf: %d propcatch: %e\n", nf, propcatch[nf][iy]);
			fprintf(llogfp,"\n");
		}
		for (nf = 0; nf < Nfleets; nf++)
			fprintf(llogfp, "nf: %d avprop: %e\n", nf, avprop[nf]);
		fprintf(llogfp, "\n");
	}

}

/******************************************************************************
 *
 * \brief  TierOne
 * Description: do a tier 1 assessment and get RBC for next year
 *
 * called by : DoAssessment
 * calls : WriteSSFiles
 * created  : off code from Sally Wayte
 */
/******************************************************************************/
void TierOne(MSEBoxModel *bm, int species, int year, FILE *llogfp)
{

	// Write SS dat, ctl and forecast and starter files from HistYrMin to ny-1
	WriteSSFiles(bm, species, year, llogfp);

	if (bm->RBCestimation.RBCspeciesParam[species][MaxConvergCrit_id] > 0.1){   // This was originally 0.01 but Sally had changed it to 0.1
		bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = 1;
	}

	return;
}
/******************************************************************************
 *
 \brief  TierOneMimic
 *	    TierOneMimic:   do a tier 1 assessment and get RBC for next year using perfect information + error (because SS3 takes too long)
 * Description: do a tier 1 assessment and get RBC for next year using perfect
 *              information + error (because SS takes too long)
 *
 *              Returns RBCest
 *
 * called by: DoAssessment
 * calls:
 * created: Beth Fulton
 ******************************************************************************/
void TierOneMimic(MSEBoxModel *bm, int species, int year, FILE *llogfp)
{
    double sb0, depletion, sigma, norm, depgen, fmax, yield, Hsteep, ftarg, natm, sf;
    int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[species][NumRegions_id]);
    int Nstocks = FunctGroupArray[species].numStocks;
    double totcount = 0.0;
    double num_individuals = 0.0;
    double bodysize = 0.0;
    int s, a, ia, sn, rn, den, ij, k;
    int index1, index2;
    int do_debug = 1;
    int maxage = (int)(bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]);
    
    // So got meaningful data as assessing as go here
    if(bm->RBCestimation.AssessDelay > 1) {
        index1 = year+1;
        index2 = year+2;
    } else if (bm->RBCestimation.AssessDelay) {
        index1 = year+1;
        index2 = year+1;
    } else {
        index1 = year;
        index2 = year;
    }
    
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].agesel_bysex, FunctGroupArray[species].numCohorts, bm->K_num_sexes, 0.0);
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].fval, FunctGroupArray[species].numCohorts, bm->K_num_sexes, 0.0);

    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].agesel, maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].mat, maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].wt, maxage, 0.0);

    // Find the level of depletion
	if ((bm->RBCestimation.RBCspeciesParam[species][Regime_year_id] > 0)
        && (year >= bm->RBCestimation.RBCspeciesParam[species][Regime_year_id])){
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero_shift[Nstocks][Nregions];
    } else
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero[Nstocks][Nregions];
    
	depletion = bm->RBCestimation.RBCspeciesArray[species].SpawnBio[Nstocks][Nregions][year] / sb0;
    
    if(do_debug) {
        fprintf(llogfp, "Time: %e (Year: %d), %s (Nstocks: %d) SpawnBio: %e sb0: %e depletion: %e\n",
                bm->dayt, year, FunctGroupArray[species].groupCode, Nstocks, bm->RBCestimation.RBCspeciesArray[species].SpawnBio[Nstocks][Nregions][year], sb0, depletion);
    }
    
	sigma = sqrt(log(1.0 + bm->RBCestimation.Tier1_cv * bm->RBCestimation.Tier1_cv));
	norm = Util_xnorm(0, sigma, &bm->RBCestimation.Iseedy);
	depgen = depletion * exp(norm - 0.5 * sigma * sigma);
    
	// calculate F20, F40 and F48
	fmax = 0;
	for (s=0; s < bm->K_num_sexes; s++){
		for (a=0; a < FunctGroupArray[species].numCohorts; a++) {         //  should this be year+1?
			bm->RBCestimation.RBCspeciesArray[species].fval[s][a] = -log(1.0 - bm->RBCestimation.RBCspeciesArray[species].Uage[0][0][s][a][index1]);    //harvest rate to F. Uage r=0 is combined over fleets and regions
			if ((s == FEMALE) && (bm->RBCestimation.RBCspeciesArray[species].fval[s][a] > fmax))
				fmax = bm->RBCestimation.RBCspeciesArray[species].fval[s][a];
		}
		for (a=0; a <= (FunctGroupArray[species].numCohorts-1); a++) {
			bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[s][a] = bm->RBCestimation.RBCspeciesArray[species].fval[s][a]/fmax;
            
            if(do_debug) {
                fprintf(llogfp, "Time: %e, %s-%d sex %d agesel: %e fval: %e fmax: %e Uage: %e\n",
                        bm->dayt, FunctGroupArray[species].groupCode, a, s, bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[s][a], bm->RBCestimation.RBCspeciesArray[species].fval[s][a], fmax, bm->RBCestimation.RBCspeciesArray[species].Uage[0][0][s][a][index1]);
            }
   
        }
	}
    
    
	for (a=0; a < bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]; a++) {
        ia = (int)(a / FunctGroupArray[species].ageClassSize);
		bm->RBCestimation.RBCspeciesArray[species].wt[a] = bm->RBCestimation.RBCspeciesArray[species].MeanWtAge[0][FEMALE][a][year];
		bm->RBCestimation.RBCspeciesArray[species].mat[a] = bm->RBCestimation.RBCspeciesArray[species].Fecund[0][a];
		bm->RBCestimation.RBCspeciesArray[species].agesel[a] = bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[FEMALE][ia];
        
        /*
        if(do_debug) {
            fprintf(llogfp, "Time: %e, %s-%d (ia: %d) wt: %e (%e %e) mat: %e (%e %e) agesel: %e (%e %e)\n",
                    bm->dayt, FunctGroupArray[species].groupCode, a, ia,
                    bm->RBCestimation.RBCspeciesArray[species].wt[a], bm->RBCestimation.RBCspeciesArray[species].MeanWtAge[0][FEMALE][a][year], bm->RBCestimation.RBCspeciesArray[species].MeanWtAge[0][MALE][a][year],
                    bm->RBCestimation.RBCspeciesArray[species].mat[a], bm->RBCestimation.RBCspeciesArray[species].Fecund[0][a], bm->RBCestimation.RBCspeciesArray[species].Fecund[1][a],
                    bm->RBCestimation.RBCspeciesArray[species].agesel[a], bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[FEMALE][ia], bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[MALE][ia]);
        }
        */
	}
    
	Hsteep = bm->RBCestimation.RBCspeciesParam[species][Hsteep_id];  // was Hsteep[1] in Sally's code
	getF20_40_48(bm, species, bm->RBCestimation.RBCspeciesArray[species].agesel, bm->RBCestimation.RBCspeciesArray[species].wt, bm->RBCestimation.RBCspeciesArray[species].mat, bm->RBCestimation.RBCspeciesArray[species].Mnat[0][0][0][0][year], Hsteep, llogfp);
    
	// now apply the 20:35:48 harvest control rule
	if (depgen < 0.2)
		ftarg = 0.0;
	else if (depgen<0.35)
		ftarg = bm->RBCestimation.RBCspeciesParam[species][F40_id] * (depgen/0.2 - 1.0);
	else
		ftarg = bm->RBCestimation.RBCspeciesParam[species][F48_id];

    if(do_debug) {
        fprintf(llogfp, "Time: %e, %s depletion: %e depgen: %e ftarg: %e F40: %e, F48: %e\n",
                bm->dayt, FunctGroupArray[species].groupCode, depletion, depgen, ftarg, bm->RBCestimation.RBCspeciesParam[species][F40_id], bm->RBCestimation.RBCspeciesParam[species][F48_id]);
    }

	// now calculate RBC - assume 1 region
	yield = 0;
	for (s=0 ; s < bm->K_num_sexes; s++){
		for (a=0; a < FunctGroupArray[species].numCohorts * FunctGroupArray[species].numGeneTypes; a++){
            ia = (int)(a / FunctGroupArray[species].numGeneTypes);
            sn = FunctGroupArray[species].structNTracers[a];
            rn = FunctGroupArray[species].resNTracers[a];
            den = FunctGroupArray[species].NumsTracers[a];
            
            totcount = 0.0;
            num_individuals = 0.0;
            bodysize = 0.0;
            for (ij = 0; ij < bm->nbox; ij++) {
                for (k = 0; k < bm->boxes[ij].nz; k++) {
                    if (bm->boxes[ij].tr[k][den] > bm->min_dens) {
                        bodysize += bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn];
                        num_individuals += bm->boxes[ij].tr[k][den];
                        totcount += 1;
                    }
                }
            }
            if (totcount > 0.0) {  // Get the mean size
                bodysize /= totcount;
            }
            
            natm = bm->RBCestimation.RBCspeciesArray[species].Mnat[0][0][s][a][index2];
            sf = bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[s][ia] * ftarg;
            if( natm || sf ) {
                yield += num_individuals * bodysize * (1.0 - exp(-(natm + sf))) * sf/(natm + sf);
            } else {
                yield += 0.0;
            }
            
            /*
            if(do_debug) {
                fprintf(llogfp, "Time: %e, %s sex: %d age: %d num: %e bodysize: %e rest: %e sel: %e natm: %e, sf: %e, ftarg: %e, yield: %e\n",
                        bm->dayt, FunctGroupArray[species].groupCode, s, a, num_individuals, bodysize, ((1.0 - exp(-(natm+sf))) * sf/(natm+sf)), bm->RBCestimation.RBCspeciesArray[species].agesel_bysex[s][ia], natm, sf, ftarg, yield);
            }
            */
		}
	}

    if(do_debug)
        fprintf(llogfp, "Time: %e, %s yield: %e\n", bm->dayt, FunctGroupArray[species].groupCode, yield);


    bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = yield;
	
	return;
    
}
/******************************************************************************
 *
\brief:  TierThree_CC
 *      TierThree_CC:     estimate Fcurr using catch curves
 * Description: estimate Fcurr using catch curves (old Tier3)
 *
 *
 * called by : DoAssessment
 * calls :  getSlope, Tier3_averages, Tier3rule
 * created  : From code by Sally Wayte
 *
******************************************************************************/
void TierThree_CC(MSEBoxModel *bm, int species, int year, double **propcatch, FILE *llogfp)
{
	int s, nf, a, i, iy, nz, ia, isum05, sumnum;
	// int region;
	double sumz, meanz, step1, sp_a, sp_b;
	int nselage, this_nselage;
	double age, len, temp;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);
	int AgeSel95 = (int)(bm->RBCestimation.RBCspeciesParam[species][AgeSel95_id]);
    int do_debug = 1;
    int maxage = (int)(bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]);

	if (do_debug)
		fprintf(llogfp,"Tier 3 catch curve calculations for %s assessment in year %d\n", FunctGroupArray[species].groupCode, year);

// This is the method Neil uses - use growth and selectivity params read in
	nselage = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id] - bm->RBCestimation.RBCspeciesParam[species][AgeSel95_id]);
	//region = 1;
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].agesel, maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].mat, maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].wt, maxage, 0.0);
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].numatage, nselage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].ages, nselage, 0.0);
    Util_Init_1D_Int(bm->RBCestimation.RBCspeciesArray[species].propgt05, nselage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].z, Nfleets * 5, 0.0);   // absolute max size needed

//  calc Z values for fleets X years where agecomps exist, there are enough fully selected ages
//  to calculate slope and where proportion of total catch of that fleet in that year is >=.3
	nz = 0;

	for (iy=year-4;iy<=year;iy++){
		for (nf = 0; nf < Nfleets; nf++){
			if((bm->RBCestimation.RBCspeciesArray[species].AgeFltYr[1][nf][iy] > 0) && (propcatch[nf][iy] > 0.3) && (nselage > 2)) {

				//if (do_debug)
				//	fprintf(llogfp,"Assessment %s iy: %d fleet: %d\n", FunctGroupArray[species].groupCode, iy, nf);

				for (a = 0; a < nselage; a++) {
					bm->RBCestimation.RBCspeciesArray[species].numatage[a] = 0;
					bm->RBCestimation.RBCspeciesArray[species].ages[a] = 0;
					bm->RBCestimation.RBCspeciesArray[species].propgt05[a] = 0;
				}
				this_nselage = nselage;    //  sometimes use less ages

				// store numbers at age  - don't use values when get to a run of 3 values with < 5% total nos
				// this is to avoid having long tails in the regression
				ia = 0;
				sumnum = 0;
				for (a = AgeSel95; a <= bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]-1; a++){
					ia = ia + 1;
					// combine sexes
					for (s=0; s< bm->K_num_sexes; s++){
						bm->RBCestimation.RBCspeciesArray[species].numatage[ia] += bm->RBCestimation.RBCspeciesArray[species].AgeComp[nf][s][iy][1][a];
					}
					// the following throws out the first nos at age if nos < nos at next age (to avoid -Z)
					//  make more comparable to doing this by eye
					if ( (a == AgeSel95 + 1 ) && ( bm->RBCestimation.RBCspeciesArray[species].numatage[1] < bm->RBCestimation.RBCspeciesArray[species].numatage[2] ) ){
						ia = ia - 1;
						bm->RBCestimation.RBCspeciesArray[species].numatage[1] = bm->RBCestimation.RBCspeciesArray[species].numatage[2];
						bm->RBCestimation.RBCspeciesArray[species].numatage[2] = 0;
						sumnum = sumnum - bm->RBCestimation.RBCspeciesArray[species].numatage[1];
						this_nselage = nselage - 1;
					}
					sumnum += bm->RBCestimation.RBCspeciesArray[species].numatage[ia];
					bm->RBCestimation.RBCspeciesArray[species].ages[ia] = a;
				}
				for ( ia = 0; ia <= this_nselage; ia++){
					if( (float)(bm->RBCestimation.RBCspeciesArray[species].numatage[ia] / sumnum) > 0.05)
						bm->RBCestimation.RBCspeciesArray[species].propgt05[ia] = 1;
                    
                    if (do_debug)
                        fprintf(llogfp,"Time: %e %s ages-%d: %e, numatage: %e, propt05: %d\n",
                                bm->dayt, FunctGroupArray[species].groupCode, ia, bm->RBCestimation.RBCspeciesArray[species].ages[ia], bm->RBCestimation.RBCspeciesArray[species].numatage[ia], bm->RBCestimation.RBCspeciesArray[species].propgt05[ia]);
                    
                    
				}

				ia = 1;
				do{
					ia = ia + 1;
					isum05 = bm->RBCestimation.RBCspeciesArray[species].propgt05[ia-1] + bm->RBCestimation.RBCspeciesArray[species].propgt05[ia] + bm->RBCestimation.RBCspeciesArray[species].propgt05[ia+1];
				}
				while ((ia <= this_nselage-2) && (isum05 > 0));  // change from ia<nselage-2 && isum05>0   14-8-08
				if (isum05 == 0) ia = ia - 1;   // include first value in run of <0.05
				if (ia > this_nselage-2) ia = this_nselage;  // use all selected ages if don't have run of <0.05

				if (ia > 2){
					nz++;
					bm->RBCestimation.RBCspeciesArray[species].z[nz] = -1.0 * getSlope(bm->RBCestimation.RBCspeciesArray[species].ages, bm->RBCestimation.RBCspeciesArray[species].numatage, ia, llogfp);
                    
                    if (do_debug)
                        fprintf(llogfp,"Time: %e %s-%d Z: %e\n",
                                bm->dayt, FunctGroupArray[species].groupCode, ia, bm->RBCestimation.RBCspeciesArray[species].z[nz]);

					// total mortality should be > natural mortality and positive
					if ((bm->RBCestimation.RBCspeciesArray[species].z[nz] < bm->RBCestimation.RBCspeciesParam[species][Tier3_M_id]) || (bm->RBCestimation.RBCspeciesArray[species].z[nz] < 0)) nz = nz - 1;
				}
			}
		}
	}

// average Z values over years and fleets
	sumz = 0.0;
	for (i=0; i < nz; i++)
		sumz += bm->RBCestimation.RBCspeciesArray[species].z[i];
	if (nz > 0){
		meanz = sumz / nz;
		bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] =  meanz - bm->RBCestimation.RBCspeciesParam[species][Tier3_M_id] ;
	}
	else
		bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = TRUE;

	if (do_debug)
        fprintf(llogfp,"Time: %e %s nz: %d meanz: %e Fcurr: %e\n",
                 bm->dayt, FunctGroupArray[species].groupCode, nz, meanz, bm->RBCestimation.RBCspeciesParam[species][Fcurr_id]);

// calculate Freference values
// calculate weight, length, selectivity and maturity at age for females
	for (a = 0; a<= (bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]-1); a++){
		age = a + 0.5;
		step1 = -1.0 * bm->RBCestimation.RBCspeciesArray[species].Tier3_k[FEMALE] * (age - bm->RBCestimation.RBCspeciesArray[species].Tier3_t0[FEMALE]);
		len = bm->RBCestimation.RBCspeciesArray[species].Tier3_Linf[FEMALE] * (1.0 - exp(step1));
		sp_a = bm->RBCestimation.RBCspeciesParam[species][Tier3_a_id];
		sp_b = bm->RBCestimation.RBCspeciesParam[species][Tier3_b_id];
		bm->RBCestimation.RBCspeciesArray[species].wt[a] = sp_a * pow(len,sp_b);                 // weight in kg
		if ( len > bm->RBCestimation.RBCspeciesParam[species][Tier3_matlen_id])
			bm->RBCestimation.RBCspeciesArray[species].mat[a] = 1.0;
		else
			bm->RBCestimation.RBCspeciesArray[species].mat[a] = 0.0;      // knife-edge maturity at length = matlen

		temp = (len - bm->RBCestimation.RBCspeciesParam[species][Tier3_S50_id])
				/ (bm->RBCestimation.RBCspeciesParam[species][Tier3_S95_id] - bm->RBCestimation.RBCspeciesParam[species][Tier3_S50_id]);

		bm->RBCestimation.RBCspeciesArray[species].agesel[a] = 1.0/(1.0 + exp(-log(19.0) * temp));
	}

	getF20_40_48(bm, species, bm->RBCestimation.RBCspeciesArray[species].agesel, bm->RBCestimation.RBCspeciesArray[species].wt, bm->RBCestimation.RBCspeciesArray[species].mat, bm->RBCestimation.RBCspeciesParam[species][Tier3_M_id], bm->RBCestimation.RBCspeciesParam[species][Tier3_h_id], llogfp);

	return;

}



//******************************************************************************
//
// Name:  getSlope
//      getSlope:         calculate slope of ln(numbers) vs age
// Description: calculate slope of ln(numbers) vs age
//
//
// called by : TierThree_CC or TierFour
// calls :
// created  : Mar 2008 Sally
//
//******************************************************************************
double getSlope(double *x, double *y, int n, FILE *llogfp){
	int i, ni;
	double z, sumx = 0, sumy = 0, sumxy = 0, sumx2 = 0;

	ni = 0;       // number of non-zero obsns
	for (i=1; i<=n; i++){
		if (y[i] != 0){
			sumx = sumx + x[i];
			sumy = sumy + log(y[i]);
			sumxy = sumxy + x[i] * log(y[i]);
			sumx2 = sumx2 + x[i] * x[i];
			ni = ni + 1;
		}
	}

	z = (sumxy - sumx * sumy / ni) / (sumx2 - sumx * sumx / ni);

	return z;

}

//******************************************************************************
//
// Name:  TierThree_CCsel
//      TierThree_CCsel:  calculate current F using Andre's YPR catch curve with selectivity
// Description: calculate current F using Andre's yield per recruit (new Tier 3)
//               catch curves with selectivity (now calling this Equilibrium F method)
//
//
// called by : DoAssessment
// calls :  downhill_simplex, Transform, UnTransform
// created  : April 2008 Sally
//
//******************************************************************************
void TierThree_CCsel(MSEBoxModel *bm, int species, int year, double **propcatch, FILE *llogfp){

	int s, a, iy, i, j, nF, nf, NCA;
	int iter = bm->RBCestimation.Tier_Max_Int;
	double sumage, init_S95, init_S50, step1;
	double ftol;
	double sumF, sumchi;
	double linf,kpar,t0;
	double age,len;
	double Tier3_M = bm->RBCestimation.RBCspeciesParam[species][Tier3_M_id];
	double Tier3_h = bm->RBCestimation.RBCspeciesParam[species][Tier3_h_id];
	double Tier3_a = bm->RBCestimation.RBCspeciesParam[species][Tier3_a_id];
	double Tier3_b = bm->RBCestimation.RBCspeciesParam[species][Tier3_b_id];
	double Tier3_F = bm->RBCestimation.RBCspeciesParam[species][Tier3_F_id];
	double Tier3_matlen = bm->RBCestimation.RBCspeciesParam[species][Tier3_matlen_id];
	double Tier3_S50 = bm->RBCestimation.RBCspeciesParam[species][Tier3_S50_id];
	double Tier3_S95 = bm->RBCestimation.RBCspeciesParam[species][Tier3_S95_id];
	double Nsexes = (double)(bm->K_num_sexes);
	int CCsel_years = bm->RBCestimation.RBCspeciesParam[species][CCsel_years_id];
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);
	int ok, startyear;
	int do_debug = 0;
    int npar = 3;
    int Tier3maxage = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]);
    int CCselyr = (int)(bm->RBCestimation.RBCspeciesParam[species][CCsel_years_id]);

	//if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

	if (do_debug) {
		printf("Time: %e Tier 3 equilibrium F calculations for %s assessment\n", bm->dayt,FunctGroupArray[species].groupCode);
		fprintf(llogfp, "Time: %e Tier 3 equilibrium F calculations for %s assessment\n", bm->dayt,FunctGroupArray[species].groupCode);
    }
    
	/* Initialise */
	ftol = 1.0e-4;
    
    printf("Initialised sel with Tier3maxage: %d Nfleets: %d\n", Tier3maxage, Nfleets);
    printf("Initialised sel with Tier3maxage: %d Nfleets: %d and sel[1][0]: %e\n", Tier3maxage, Nfleets, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
    
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].sel, Nfleets, Tier3maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].chi, Nfleets, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].fvalF, Nfleets, 0.0);
    
    npar = 3;
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].xunit, npar+1, npar+1, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].xpar, npar+1, 0.0);
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].simplex, npar+1, npar+1, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].scale, npar+1, 1.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].func, npar+1, 0.0);
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].agesel, Tier3maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].mat, Tier3maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].wt, Tier3maxage, 0.0);
    
    printf("Time: %e %s has step1 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

// average growth parameters over sexes
	linf = 0.0;
	kpar = 0.0;
	t0 = 0.0;
	for (s = 0; s < bm->K_num_sexes; s++){
		linf += bm->RBCestimation.RBCspeciesArray[species].Tier3_Linf[s];
		kpar += bm->RBCestimation.RBCspeciesArray[species].Tier3_k[s];
		t0 += bm->RBCestimation.RBCspeciesArray[species].Tier3_t0[s];
	}
	linf = linf/Nsexes;
	kpar = kpar/Nsexes;
	t0 = t0/Nsexes;

// calc initial age selectivity params from length selectivity and growth
	init_S50 = (-1.0 * log(1-Tier3_S50/linf)/kpar + t0);
	init_S95 = (-1.0 * log(1-Tier3_S95/linf)/kpar + t0);

	nF = 0;
	for (nf = 0; nf < Nfleets; nf++){
		// Initalise
        
        printf("Time: %e Reinit Obsageprop with dim sp_maxAge: %d sp_cCsel: %d\n", bm->dayt, Tier3maxage, CCselyr);
        fprintf(llogfp, "Time: %e Reinit Obsageprop with dim sp_maxAge: %d sp_cCsel: %d\n", bm->dayt, Tier3maxage, CCselyr);
        
        Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].totnumatage, Tier3maxage, 0.0);
        Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].Obsageprop, CCselyr, Tier3maxage, 0.0);
		bm->RBCestimation.RBCspeciesParam[species][Ncage_id] = 0;
        
        printf("Time: %e %s has step2-%d sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, nf, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
		
        startyear = year - CCsel_years + 1;
        if(startyear < 0) startyear = 0;
        for (iy = startyear; iy <= year; iy++){
            
            printf("Time %e %s (nf: %d iy: %d) AgeFltYr: %d, propcatch: %e\n",
                    bm->dayt, FunctGroupArray[species].groupCode, nf, iy, bm->RBCestimation.RBCspeciesArray[species].AgeFltYr[1][nf][iy], propcatch[nf][iy]);
            fprintf(llogfp, "Time %e %s (nf: %d iy: %d) AgeFltYr: %d, propcatch: %e\n",
                    bm->dayt, FunctGroupArray[species].groupCode, nf, iy, bm->RBCestimation.RBCspeciesArray[species].AgeFltYr[1][nf][iy], propcatch[nf][iy]);
            
			if((bm->RBCestimation.RBCspeciesArray[species].AgeFltYr[1][nf][iy]>0) && (propcatch[nf][iy]> 0.3)) {
				bm->RBCestimation.RBCspeciesParam[species][Ncage_id] += 1;     // number of years of catch-at-age data for this fleet
				NCA = bm->RBCestimation.RBCspeciesParam[species][Ncage_id];
				// store numbers at age
				sumage = 0;
				for (a = 0; a < Tier3maxage; a++){
					// calc num at age over all years used for this fleet
					bm->RBCestimation.RBCspeciesArray[species].totnumatage[a] += bm->RBCestimation.RBCspeciesArray[species].AgeComp[nf][FEMALE][iy][1][a];
					sumage += bm->RBCestimation.RBCspeciesArray[species].AgeComp[nf][FEMALE][iy][1][a];
				}
				for (a = 0; a < Tier3maxage; a++){
					bm->RBCestimation.RBCspeciesArray[species].Obsageprop[NCA][a] = bm->RBCestimation.RBCspeciesArray[species].AgeComp[nf][FEMALE][iy][1][a] / (sumage + small_num);
					if (do_debug){
						fprintf(llogfp, "Time: %e, %s f: %d, iy: %d a: %d Obsageprop[%d][%d]: %e\n",
								bm->dayt, FunctGroupArray[species].groupCode, nf, iy, a, NCA, a, bm->RBCestimation.RBCspeciesArray[species].Obsageprop[NCA][a]);
						printf("Time: %e, %s f: %d, iy: %d a: %d Obsageprop[%d][%d]: %e\n",
								bm->dayt, FunctGroupArray[species].groupCode, nf, iy, a, NCA, a, bm->RBCestimation.RBCspeciesArray[species].Obsageprop[NCA][a]);
                    }
				}
                
                printf("Time: %e %s has step3-%d sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, nf, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

			}
		}
        
        if (do_debug) {
            fprintf(llogfp, "Time %e %s NCA: %d\n",
                bm->dayt, FunctGroupArray[species].groupCode, NCA);
            printf("Time %e %s NCA: %d\n",
                    bm->dayt, FunctGroupArray[species].groupCode, NCA);
            
        }
        
		if (NCA > 0){    // only do the minimisation if have data from this fleet
			// call powell to estimate, S50 and S95

			/* Sally deleted code snippet CA was here */

			bm->RBCestimation.RBCspeciesArray[species].simplex[0][0] = Transform(Tier3_F, 0.01, llogfp);
			bm->RBCestimation.RBCspeciesArray[species].simplex[0][1] = init_S95;
			bm->RBCestimation.RBCspeciesArray[species].simplex[0][2] = init_S50;

            Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].xunit, npar+1, npar+1, 0.0);

			for (i=0; i < npar; i++) {
				for (j=0; j < npar; j++){
					// Initialise
					bm->RBCestimation.RBCspeciesArray[species].xunit[i][j] = 0.0;
					if (i == j) bm->RBCestimation.RBCspeciesArray[species].xunit[i][j] = 1.0;
					bm->RBCestimation.RBCspeciesArray[species].simplex[i+1][j] = bm->RBCestimation.RBCspeciesArray[species].simplex[0][j] + bm->RBCestimation.RBCspeciesArray[species].scale[j] * bm->RBCestimation.RBCspeciesArray[species].xunit[i][j];
				}
			}
            
            printf("Time: %e %s has step4 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

            
			for (i=0; i < npar+1; i++){
				for (j=0; j < npar; j++) {
					bm->RBCestimation.RBCspeciesArray[species].xpar[j] = bm->RBCestimation.RBCspeciesArray[species].simplex[i][j];
				}
                
                printf("Time: %e EquilF_Funk called i: %d npar: %d\n", bm->dayt, i, npar);
                fprintf(llogfp, "Time: %e EquilF_Funk called i: %d npar: %d\n", bm->dayt, i, npar);
                
				bm->RBCestimation.RBCspeciesArray[species].func[i] = EquilF_Funk(bm, species, bm->RBCestimation.RBCspeciesArray[species].xpar, llogfp);
			}
            
            printf("Time: %e %s has step5 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);


            printf("Time: %e EquilF_Funk to be called by downhill\n", bm->dayt);
            fprintf(llogfp, "Time: %e EquilF_Funk to be called by downhill\n", bm->dayt);

			downhill_simplex(bm, EquilF_Funk_model, species, bm->RBCestimation.RBCspeciesArray[species].simplex, bm->RBCestimation.RBCspeciesArray[species].func, npar, ftol, iter, &ok, llogfp, bm->RBCestimation.RBCspeciesArray[species].xpar);
			//powell(bm->RBCestimation.RBCspeciesArray[species].xpar,bm->RBCestimation.RBCspeciesArray[species].xunit,npar,ftol,&iter,&ss,EquilF_Funk);

			nF++;
			bm->RBCestimation.RBCspeciesArray[species].fvalF[nF] = UnTransform(bm->RBCestimation.RBCspeciesArray[species].simplex[0][0], 0.01);

            printf("Time: %e %s has step6 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

			if (bm->RBCestimation.RBCspeciesArray[species].fvalF[nF] < 0.05){
				// restart with larger F to ensure not in local minimum
				// very brute-force method !!
				bm->RBCestimation.RBCspeciesArray[species].simplex[0][0] = Transform(Tier3_F+2.0, 0.01, llogfp);
				bm->RBCestimation.RBCspeciesArray[species].simplex[0][1] = init_S95;
				bm->RBCestimation.RBCspeciesArray[species].simplex[0][2] = init_S50;

				for (i=0; i < npar; i++){
					for (j=0; j < npar; j++){
						bm->RBCestimation.RBCspeciesArray[species].simplex[i+1][j] = bm->RBCestimation.RBCspeciesArray[species].simplex[0][j] + bm->RBCestimation.RBCspeciesArray[species].scale[j] * bm->RBCestimation.RBCspeciesArray[species].xunit[i][j];
					}
				}
                
                printf("Time: %e %s has step7 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

				for (i=0; i < npar+1; i++){
					for (j=0; j < npar; j++)
						bm->RBCestimation.RBCspeciesArray[species].xpar[j] = bm->RBCestimation.RBCspeciesArray[species].simplex[i][j];
                    
                    printf("Time: %e EquilF_Funk second loop called i: %d npar: %d\n", bm->dayt, i, npar);
                    fprintf(llogfp, "Time: %e EquilF_Funk second loop called i: %d npar: %d\n", bm->dayt, i, npar);
                    
					bm->RBCestimation.RBCspeciesArray[species].func[i] = EquilF_Funk(bm, species, bm->RBCestimation.RBCspeciesArray[species].xpar, llogfp);
				}
                printf("Time: %e %s has step8 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

                
                printf("Time: %e EquilF_Funk to be called second time by downhill\n", bm->dayt);
                fprintf(llogfp, "Time: %e EquilF_Funk to be called second time by downhill\n", bm->dayt);

				downhill_simplex(bm, EquilF_Funk_model, species, bm->RBCestimation.RBCspeciesArray[species].simplex, bm->RBCestimation.RBCspeciesArray[species].func, npar, ftol, iter, &ok, llogfp, bm->RBCestimation.RBCspeciesArray[species].xpar);

				bm->RBCestimation.RBCspeciesArray[species].fvalF[nF] = UnTransform(bm->RBCestimation.RBCspeciesArray[species].simplex[1][1], 0.01);
                
                printf("Time: %e %s has step9 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

			}

			if (bm->RBCestimation.RBCspeciesArray[species].fvalF[nF] > 7.0)
				bm->RBCestimation.RBCspeciesArray[species].fvalF[nF] = 7.0;
            
            printf("Time: %e %s has step10 sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);


			// calculate selectivity vector for this fleet
			for (a=0; a < Tier3maxage; a++){
				bm->RBCestimation.RBCspeciesArray[species].sel[nF][a] = 1.0 / (1.0 + exp(-log(19) * (a - bm->RBCestimation.RBCspeciesArray[species].simplex[0][2])/(bm->RBCestimation.RBCspeciesArray[species].simplex[0][1] - bm->RBCestimation.RBCspeciesArray[species].simplex[0][2])));
                
                printf("Time: %e %s has step11-%d sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, a, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);

            }

			for (a=0; a < Tier3maxage; a++) {
				if (bm->RBCestimation.RBCspeciesArray[species].sel[nF][a] != 0.0) bm->RBCestimation.RBCspeciesArray[species].chi[nF] += bm->RBCestimation.RBCspeciesArray[species].totnumatage[a] / bm->RBCestimation.RBCspeciesArray[species].sel[nF][a];
                
                printf("Time: %e %s has step12-%d sel[1][0]: %e\n", bm->dayt, FunctGroupArray[species].groupCode, a, bm->RBCestimation.RBCspeciesArray[species].sel[1][0]);
            }

		}  // end - (if this fleet has data)
	}  // end (fleets)
    
    if (do_debug){
        printf("Time: %e %s has nF %d\n", bm->dayt, FunctGroupArray[species].groupCode, nF);
        fprintf(llogfp, "Time: %e %s has nF %d\n", bm->dayt, FunctGroupArray[species].groupCode, nF);
    }
    // average F values over  fleets that have agecomp data (because each F is estimating same thing)
	sumF = 0.0;
	sumchi = 0.0;
	for (i = 0; i < nF; i++){
		sumF += bm->RBCestimation.RBCspeciesArray[species].fvalF[i];
		sumchi += bm->RBCestimation.RBCspeciesArray[species].chi[i];
        
        if (do_debug){
            printf("Time: %e, %s year: %d fleet: %d sumF: %e, sumchi: %e (Fcurr: %e)\n",
                    bm->dayt, FunctGroupArray[species].groupCode, year, i, sumF, sumchi, sumF/(nF + small_num));
            fprintf(llogfp, "Time: %e, %s year: %d fleet: %d sumF: %e, sumchi: %e (Fcurr: %e)\n",
                    bm->dayt, FunctGroupArray[species].groupCode, year, i, sumF, sumchi, sumF/(nF + small_num));
        }
	}
	bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] = sumF/(nF + small_num);
    
    fprintf(llogfp, "Time %e %s year: %d Fcurr: %e sumF: %e nF: %d\n",
            bm->dayt, FunctGroupArray[species].groupCode, year, bm->RBCestimation.RBCspeciesParam[species][Fcurr_id], sumF, nF);

    // combine selectivity vectors over fleets
	for (i = 0; i < nF; i++){
		bm->RBCestimation.RBCspeciesArray[species].chi[i] = bm->RBCestimation.RBCspeciesArray[species].chi[i] / (sumchi + small_num);
	}
	for (a = 0; a < bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]; a++){
		for (i = 0; i < nF; i++){
			bm->RBCestimation.RBCspeciesArray[species].agesel[a] += bm->RBCestimation.RBCspeciesArray[species].chi[i] * bm->RBCestimation.RBCspeciesArray[species].sel[i][a];
            
            if (do_debug){
                printf("Time: %e, %s year: %d a: %d and agesel: %e chi: %e, sel: %e\n", bm->dayt, FunctGroupArray[species].groupCode, year, a, bm->RBCestimation.RBCspeciesArray[species].agesel[a], bm->RBCestimation.RBCspeciesArray[species].chi[i], bm->RBCestimation.RBCspeciesArray[species].sel[i][a]);
                fprintf(llogfp, "Time: %e, %s year: %d a: %d and agesel: %e chi: %e, sel: %e\n", bm->dayt, FunctGroupArray[species].groupCode, year, a, bm->RBCestimation.RBCspeciesArray[species].agesel[a], bm->RBCestimation.RBCspeciesArray[species].chi[i], bm->RBCestimation.RBCspeciesArray[species].sel[i][a]);
            }
		}
	}

    // calculate weight, length, and maturity at age for females
	for (a = 0; a < bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]; a++){
		age = a + 0.5;
		step1 = -1.0 * bm->RBCestimation.RBCspeciesArray[species].Tier3_k[FEMALE] * (age - bm->RBCestimation.RBCspeciesArray[species].Tier3_t0[FEMALE]);
		len = bm->RBCestimation.RBCspeciesArray[species].Tier3_Linf[FEMALE] * (1.0 - exp(step1));
		bm->RBCestimation.RBCspeciesArray[species].wt[a] = Tier3_a * pow(len, Tier3_b);                 // weight in kg
		if ( len > Tier3_matlen )
			bm->RBCestimation.RBCspeciesArray[species].mat[a] = 1.0;
		else
			bm->RBCestimation.RBCspeciesArray[species].mat[a] = 0.0;      // knife-edge maturity at length = matlen
	}

    // calculate Freference values
	getF20_40_48(bm, species, bm->RBCestimation.RBCspeciesArray[species].agesel, bm->RBCestimation.RBCspeciesArray[species].wt, bm->RBCestimation.RBCspeciesArray[species].mat, Tier3_M, Tier3_h, llogfp);



}
//******************************************************************************
//
// Name:  Transform
//      Transform:        transform the input parameter so it is constrained to be >=constraint
// Description: transform the input parameter so it is constrained to be >=constraint
//
//
// called by :  TierThree_CCsel and TierFive_SP
// calls :
// created: April 2008  Sally
// generalised : May 2010
//
//******************************************************************************
double Transform(double par, double constraint, FILE *llogfp)
{
	double transpar;

	transpar = log(par - constraint);

	return transpar;
}

//******************************************************************************
//
// Name:  UnTransform
//      UnTransform :     transforms the input parameter back to original scale
// Description: transforms the input parameter back to original scale
//
//
// called by :  TierThree_CCsel, EquilF_Funk,TierFive_SP, SurplusProduction
// calls :
// created: April 2008  Sally
// generalised : May 2010
//
//******************************************************************************
double UnTransform(double transpar, double constraint)
{
	double par;

	par = exp(transpar) + constraint;

	return par;
}


//******************************************************************************
//
// Name:  EquilF_Funk
//      EquilF_Funk:      the objective function for solving the CCsel
// Description: the objective function for solving the CCsel
//
//  xpar(1) = F, xpar(2) = S95, xpar(3) = S50
//
// called by : powell or downhill_simplex from TierThree_CCsel
// calls :
// created: April 2008  Sally
//
//******************************************************************************

double EquilF_Funk(MSEBoxModel *bm, int species, double *xpar, FILE *llogfp){
	int a,iy;
	double fmort, sumyield, sel, ss;
	double inF, inS95, inS50;
	int do_debug = 0;
    int Tier3maxage = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]);

	//if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

	inF = xpar[0];
	inS95 = xpar[1];
	inS50 = xpar[2];
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].yield, Tier3maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].exp_prop, Tier3maxage, 0.0);
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].num, Tier3maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].Funkz, Tier3maxage, 0.0);


	fmort = UnTransform(inF, 0.01);
	bm->RBCestimation.RBCspeciesArray[species].num[0] = 1.0;
	sumyield = 0.0;
	for (a=0; a< bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]; a++){
		sel = 1.0 / (1.0 + exp(-log(19) * (a - inS50) / (inS95 - inS50)));
		bm->RBCestimation.RBCspeciesArray[species].Funkz[a] = bm->RBCestimation.RBCspeciesParam[species][Tier3_M_id] + sel * fmort;
		if ((a < bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]) && (a > 0))
			bm->RBCestimation.RBCspeciesArray[species].num[a] = bm->RBCestimation.RBCspeciesArray[species].num[a-1] * exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[a-1]);
		else if (a == bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id])
			bm->RBCestimation.RBCspeciesArray[species].num[a] = bm->RBCestimation.RBCspeciesArray[species].num[a-1] * exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[a-1]) / (1.0 - exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[a-1]));  // the last z(a-1) should be z(a)
		bm->RBCestimation.RBCspeciesArray[species].yield[a] = bm->RBCestimation.RBCspeciesArray[species].num[a] * sel * fmort / bm->RBCestimation.RBCspeciesArray[species].Funkz[a] * (1 - exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[a]));  // will be equal anyway if fully-selected
//      catch nos a = numbers * fraction dead due to fishing * total no dead
		sumyield += bm->RBCestimation.RBCspeciesArray[species].yield[a];
	}

	for (a=0; a < bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]; a++)
		bm->RBCestimation.RBCspeciesArray[species].exp_prop[a] = bm->RBCestimation.RBCspeciesArray[species].yield[a] / (sumyield + small_num);

	ss = 0.0;
	for (iy=0; iy < bm->RBCestimation.RBCspeciesParam[species][Ncage_id]; iy++){
		for (a=0; a < bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]; a++) {
            
            printf("Time: %e Now inside EquilF_Funk Obsageprop iy: %d a: %d\n", bm->dayt, iy, a);
            fprintf(llogfp, "Time: %e Now inside EquilF_Funk Obsageprop iy: %d a: %d\n", bm->dayt, iy, a);
            
			if (bm->RBCestimation.RBCspeciesArray[species].Obsageprop[iy][a] != 0.0)
				ss += bm->RBCestimation.RBCspeciesArray[species].Obsageprop[iy][a] * log( bm->RBCestimation.RBCspeciesArray[species].exp_prop[a] / bm->RBCestimation.RBCspeciesArray[species].Obsageprop[iy][a]);
		}
	}

	if (do_debug) {
		fprintf(llogfp,"Time: %e %s s50: %e s95: %e F: %e ss: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, inS50, inS95, fmort, ss);
		printf("Time: %e %s s50: %e s95: %e F: %e ss: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, inS50, inS95, fmort, ss);
	}

	return -ss;

}

//******************************************************************************
//
// Name:  TierThree_trueF
//      TierThree_trueF:  calculate current almost true F
// Description: calculate current true F (used to test new rule)
//
//
// called by : DoAssessment
// calls :
// created  : June 2008 Sally
//
//******************************************************************************
double TierThree_trueF(MSEBoxModel *bm, int species, int year, double agesel95, FILE *llogfp)
{
	int a;
	double fmax;
    int maxage = (int)(bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]);
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].agesel, maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].mat, maxage, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].wt, maxage, 0.0);
    
	fmax = 0;
	for (a=0; a < bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]; a++){
		bm->RBCestimation.RBCspeciesArray[species].fvalA[a] = -log(1.0 - bm->RBCestimation.RBCspeciesArray[species].Uage[0][0][FEMALE][a][year]);    //harvest rate to F. Uage r=0 is combined over region and fleet
		if (bm->RBCestimation.RBCspeciesArray[species].fvalA[a] > fmax) fmax = bm->RBCestimation.RBCspeciesArray[species].fvalA[a];
	}

	//Fcurr = fmax;

	//  calculate F20, F40, F48
	for (a=0; a < bm->RBCestimation.RBCspeciesParam[species][MaxAge_id]; a++){
		bm->RBCestimation.RBCspeciesArray[species].wt[a] = bm->RBCestimation.RBCspeciesArray[species].MeanWtAge[0][FEMALE][a][year];
		bm->RBCestimation.RBCspeciesArray[species].mat[a] = bm->RBCestimation.RBCspeciesArray[species].Fecund[0][a];
		bm->RBCestimation.RBCspeciesArray[species].agesel[a] = bm->RBCestimation.RBCspeciesArray[species].fvalA[a] / fmax;   // this assumes that fish subject to fmax are fully-selected, but for whiting they aren't for trawl fleet so does this work ?
	}

	getF20_40_48(bm, species, bm->RBCestimation.RBCspeciesArray[species].agesel, bm->RBCestimation.RBCspeciesArray[species].wt, bm->RBCestimation.RBCspeciesArray[species].mat, bm->RBCestimation.RBCspeciesArray[species].Mnat[0][0][0][0][year], bm->RBCestimation.RBCspeciesParam[species][Hsteep_id], llogfp);

	return fmax;

}


//******************************************************************************
//
// Name:  Tier3rule
//      Tier3rule:        calculate RBC using the original Tier 3 rule, given Fcurr, Ccur and M
// Description: calculate RBC using the original Tier 3 rule, given Fcurr, Ccur and M
//
//
// called by : DoAssessment
// calls :
// created  : Mar 2008 Sally
//
// Note replaced the fixed constants with variable parameters so for reference
//  tier3RuleA = 0.0295
//  tier3RuleB = 0.2313
//  tier3RuleC = 1.209
//  tier3RuleD = 1.0413
//  tier3RuleE = 0.283
//
//******************************************************************************
void Tier3Rule(MSEBoxModel *bm, int species, int year, double current_catch, FILE *llogfp)
{
	double p,r,mnat;

	mnat = bm->RBCestimation.RBCspeciesArray[species].Mnat[0][0][0][0][year];
	r = bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] / mnat;
	p = bm->RBCestimation.tier3RuleA + (-1.0 * bm->RBCestimation.tier3RuleB * r) + (bm->RBCestimation.tier3RuleC * r * r) + (-1.0 * bm->RBCestimation.tier3RuleD * r * r * r)
			+ (bm->RBCestimation.tier3RuleE * r * r * r * r) + (-1.0 * bm->RBCestimation.tier3RuleF * r * r * r * r * r);
	if (p < 0.0) p = 0.0;
	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = p * current_catch;

}
//******************************************************************************
//
// Name:  newTier3rule
//      newTier3rule:     calculate RBC using Neil's Tier 3 rule, given Fcurr, Ccur ,F20,F40
// Description: calculate RBC using Neil's Tier 3 rule, given Fcurr, Ccur ,F20,F40
//
//
// called by : DoAssessment
// calls :
// created  : May 2008 Sally
//
//******************************************************************************
void newTier3Rule(MSEBoxModel *bm, int species, int year, double current_catch, FILE *llogfp)
{
	double frbc, step1;
	int do_debug = 0;

	//if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

	if (bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] >= bm->RBCestimation.RBCspeciesParam[species][F20_id])
		frbc = 0.0;
	else if (bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] <= bm->RBCestimation.RBCspeciesParam[species][F40_id])
		frbc = bm->RBCestimation.RBCspeciesParam[species][F48_id];
	else {
		step1 = (bm->RBCestimation.RBCspeciesParam[species][F40_id] - bm->RBCestimation.RBCspeciesParam[species][F20_id])
				* (bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] - bm->RBCestimation.RBCspeciesParam[species][F20_id]);
		frbc = bm->RBCestimation.RBCspeciesParam[species][F48_id] / step1;
	}

	bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id] = (1.0-exp(-frbc)) / (1.0-exp(-bm->RBCestimation.RBCspeciesParam[species][Fcurr_id]));
	// Sally's note: maybe don't need all these restrictions any more ?  2 April 2009
	if (bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id] > 3.0)
		bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id] = 3.0;       // do need this one
//	if (bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id] < 0.25)
//		bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id] = 0.25;     // mincatch = 5% initial catch
	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id] * current_catch;

	if (do_debug){
		fprintf(llogfp,"Time: %e %s F20: %e F40: %e F48: %e Fcurr: %e frbc: %e RBC: %e current catch : %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesParam[species][F20_id],
				bm->RBCestimation.RBCspeciesParam[species][F40_id], bm->RBCestimation.RBCspeciesParam[species][F48_id],
				bm->RBCestimation.RBCspeciesParam[species][Fcurr_id], frbc,
				bm->RBCestimation.RBCspeciesParam[species][RBCest_id], current_catch);
	}
}

//******************************************************************************
//
// Name:  getF20_40_48
//      getF40_F40_F48:   calculate equilibrium F20, F40 and F48 for Tier3
// Description: calculate equilibrium F20, F40 and F48
//
//
// called by : TierThree_CCsel
// calls :
// created  : May 2008 Sally
//
//******************************************************************************
void getF20_40_48(MSEBoxModel *bm, int species, double *agesel, double *wt, double *mat, double natM, double hsteep, FILE *llogfp)
{
	double alpha, beta;
	double fval, spbpr;
	int i, nfint, a;
	double spb0, spfrac, spbf, spbf0, rec_prog;
	//double rec_phd;
	int do_debug = 0;

	//if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

	alpha = (1.0 - hsteep) / (4.0 * hsteep);    // this is (usual alpha) / B0
	beta = (5.0 * hsteep - 1.0) / (4.0 * hsteep);

	if (do_debug){
		fprintf(llogfp, "Time %e %s Calculate F20, F40, F48 - steepness: %e B-H stock-recruit alpha: %e B-H stock-recruit beta : %e (natM: %e)\n",
				bm->dayt, FunctGroupArray[species].groupCode, hsteep, alpha, beta, natM);
		for (a=0; a < FunctGroupArray[species].numCohorts; a++) {
			fprintf(llogfp, "Time: %e %s a: %d wt: %e mat: %e agesel: %e\n", bm->dayt, FunctGroupArray[species].groupCode, a, wt[a], mat[a], agesel[a]);
		}
	}

	fval = 0.0;
	nfint = (int)(1000 * bm->RBCestimation.RBCspeciesParam[species][Tier3_maxF_id]);   // no of F's over which to calculate YPR

	for (i=0; i < nfint; i++){  // f = i/1000  f goes from 0 to 2
		YPR(bm, species, fval, natM, &spbpr, wt, mat, agesel, llogfp);

		if (i == 0) spb0 = spbpr;
		spfrac = spbpr / spb0;

		rec_prog = spfrac / (alpha + beta * spfrac);
		//rec_phd = (spfrac - alpha) / (beta * spfrac);

		spbf = spbpr * rec_prog;
		//spbf = spbpr * rec_phd;  // Old method prior to 2008

		if (i == 0) spbf0 = spbf;

		// F20, F40 F48
		if (spbf > (spbf0*0.2)) bm->RBCestimation.RBCspeciesParam[species][F20_id] = fval;
		if (spbf > (spbf0*0.4)) bm->RBCestimation.RBCspeciesParam[species][F40_id] = fval;
		if (spbf > (spbf0*0.48)) bm->RBCestimation.RBCspeciesParam[species][F48_id] = fval;

		/*
		if (do_debug){
			fprintf(llogfp, "Time: %e %s fval: %e yieldpr: %e rec_prog: %e rec_phd: %e spbf_prog: %e spbf_phd: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, fval, yieldpr, rec_prog, rec_phd, spbf_prog, spbf_phd);
		}
		 */
		fval = i / 1000.0;
	}

	if (do_debug){
		fprintf(llogfp,"Time: %e %s F20: %e F40: %e F48: %e\n",
			bm->dayt, FunctGroupArray[species].groupCode, bm->RBCestimation.RBCspeciesParam[species][F20_id],
			bm->RBCestimation.RBCspeciesParam[species][F40_id],bm->RBCestimation.RBCspeciesParam[species][F48_id]);
	}

}

//******************************************************************************
//
// Name:  YPR
//      YPR:              yield-per-recruit calculations for given F
// Description: yield-per-recruit calculations for given F
//
//
// called by : getF20_40_48
// calls :
// created  : May 2008 Sally
//
//******************************************************************************
void YPR(MSEBoxModel *bm, int species, double fval, double natM, double *spbpr, double *wt, double *mat, double *sel, FILE *llogfp){

	int a;
    
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].num, FunctGroupArray[species].numCohorts, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].Funkz, FunctGroupArray[species].numCohorts, 0.0);

	*spbpr = 0.0;

	for (a=0; a < FunctGroupArray[species].numCohorts; a++)
		bm->RBCestimation.RBCspeciesArray[species].Funkz[a] = natM + sel[a] * fval;

	bm->RBCestimation.RBCspeciesArray[species].num[0] = 1.0;

    //  calculate numbers at age relative to age 0
	for (a=1; a < FunctGroupArray[species].numCohorts-1; a++)
		bm->RBCestimation.RBCspeciesArray[species].num[a] = bm->RBCestimation.RBCspeciesArray[species].num[a-1] * exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[a-1]);
	// plus group
	bm->RBCestimation.RBCspeciesArray[species].num[FunctGroupArray[species].numCohorts-1] = bm->RBCestimation.RBCspeciesArray[species].num[FunctGroupArray[species].numCohorts-2] * exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[FunctGroupArray[species].numCohorts-2])/(1.0 - exp(-bm->RBCestimation.RBCspeciesArray[species].Funkz[FunctGroupArray[species].numCohorts-1]));

    // YPR
	for (a=0; a< FunctGroupArray[species].numCohorts; a++)
		*spbpr = *spbpr + bm->RBCestimation.RBCspeciesArray[species].num[a] * wt[a] * mat[a];

}

//******************************************************************************
//
// Name:  TierFour
//      TierFour:         do an old-style tier 4 assessment and get RBC for next year
// Description: do a tier 4 assessment and get RBC for next year (old T4)
//
//
// called by : DoAssessment
// calls :
// created  : May 2008 Sally
//
//******************************************************************************
void TierFour (MSEBoxModel *bm, int species, int year, double current_catch, double *avprop, FILE *llogfp)
{
	int iy, nf, maxfleet, ii;
	double slope, maxprop;
	int do_debug = 0;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);

    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].xyear, 4, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].ycpue, 4, 0.0);

	//if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

// which fleet has highest proportion of catch (av over last 5 years) ?
	// 17 May 2010 - should check whether CPUE exists for these years and fleets
	maxprop = avprop[1];
	maxfleet = 1;
	for (nf = 0; nf < Nfleets; nf++)
		if (avprop[nf] > maxprop){
			maxprop = avprop[nf];
			maxfleet = nf;
		}

// get slope of last 4 years Ln(CPUE)
	ii = 0;
	for (iy = year-3; iy <= year; iy++){
		ii = ii+1;
		bm->RBCestimation.RBCspeciesArray[species].xyear[ii] = ii;
		bm->RBCestimation.RBCspeciesArray[species].ycpue[ii] = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[maxfleet][0][iy];
	}
	slope = getSlope(bm->RBCestimation.RBCspeciesArray[species].xyear, bm->RBCestimation.RBCspeciesArray[species].ycpue, 4, llogfp);

	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = (1 + bm->RBCestimation.RBCspeciesParam[species][Tier4_alpha_id] * slope) * current_catch;

	if (do_debug){
		fprintf(llogfp,"Time: %e %s Fleet for cpue: %d\n", bm->dayt, FunctGroupArray[species].groupCode, maxfleet);
		for (ii=0; ii < 4; ii++)
			fprintf(llogfp,"Time: %e %s ii: %d ycpue: %e\n", bm->dayt, FunctGroupArray[species].groupCode, ii, bm->RBCestimation.RBCspeciesArray[species].ycpue[ii]);
		fprintf(llogfp,"Time: %e %s current catch: %e cpue slope: %e\n",
			bm->dayt, FunctGroupArray[species].groupCode, current_catch, slope);
	}

}

//******************************************************************************
//
// Name:  newTierFour
//      newTierFour:      do a tier 4 assessment using Rich's new rule and get RBC for next year
// Description: do a tier 4 assessment using Rich's new rule and get RBC for next year
//
//
// called by : DoAssessment
// calls :
// created  : May 2008 Sally
//
//******************************************************************************
void newTierFour (MSEBoxModel *bm, int species, int year, double current_catch, double *avprop, FILE *llogfp){
	int iy, region, r, nf;
	double cpuesum, maxprop, mult, step1;
	int do_debug = 0;
	int fleetid, startyear;
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[species][NumRegions_id]);
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);

	//if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

	region = 0;   // weighted sum over regions, assessment doesn't know about regions
	// which fleet has highest proportion of catch (av over last 5 years) ?
	// 22.3.2011 only do this at start of projection
	if (year == (bm->RBCestimation.RBCspeciesParam[species][HistYrMax_id] - 1)){
		maxprop = 0;
		bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id] = 0;
		for (nf = 0; nf < Nfleets; nf++)
			if (avprop[nf] > maxprop){
				maxprop = avprop[nf];
				bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id] = nf;
			}
	}
	fleetid = (int)(bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id]);

	// calculate CPUE target and limit
	cpuesum = 0.0;

	for (iy=bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmin_id]; iy < bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmax_id]; iy++){
		cpuesum += bm->RBCestimation.RBCspeciesArray[species].CPUEgen[fleetid][region][iy];
        
        if (do_debug) {
            fprintf(llogfp, "Time: %e %s iy: %d cpuesum: %e cpuegen: %e (fleet: %d, region: %d)\n",
                    bm->dayt, FunctGroupArray[species].groupCode, year, cpuesum, bm->RBCestimation.RBCspeciesArray[species].CPUEgen[fleetid][region][iy], fleetid, region);
        }

	}
	step1 = bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmax_id] - bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmin_id] + 1.0;
	bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id] = cpuesum / (step1 + small_num);

	bm->RBCestimation.RBCspeciesParam[species][CPUElim_id] = bm->RBCestimation.CPUElim * bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id];

    if (do_debug) {
        fprintf(llogfp, "Time: %e %s iy: %d step1: %e CPUEtarg: %e, CPUElim: %e (baselim: %e)\n",
                bm->dayt, FunctGroupArray[species].groupCode, year, step1, bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id], bm->RBCestimation.RBCspeciesParam[species][CPUElim_id], bm->RBCestimation.CPUElim);
    }

	/* Sally deleted code snippet DA was here */
	bm->RBCestimation.RBCspeciesParam[species][Cmax_id] = current_catch * (1.0 + bm->RBCestimation.RBCspeciesParam[species][Tier4_Cmaxmult_id]);

	// calculate average CPUE over last m years
	cpuesum = 0.0;
    startyear = year-bm->RBCestimation.RBCspeciesParam[species][Tier4_m_id];   // Used to have +1 on end
    if (startyear < 0) startyear = 0;
	for (iy=startyear; iy <= year; iy++){
		cpuesum += bm->RBCestimation.RBCspeciesArray[species].CPUEgen[fleetid][region][iy];
        
        if (do_debug) {
            fprintf(llogfp, "Time: %e %s iy: %d cpuesum: %e cpuegen: %e (fleet: %d, region: %d)\n",
                    bm->dayt, FunctGroupArray[species].groupCode, year, cpuesum, bm->RBCestimation.RBCspeciesArray[species].CPUEgen[fleetid][region][iy], fleetid, region);
        }
        
	}
	bm->RBCestimation.RBCspeciesParam[species][CPUEav_id] = cpuesum / bm->RBCestimation.RBCspeciesParam[species][Tier4_m_id];

	// RBC
	if (bm->RBCestimation.RBCspeciesParam[species][CPUEav_id] < bm->RBCestimation.RBCspeciesParam[species][CPUElim_id]) {
		mult = 0.0;
        step1 = 0.0;
	} else {
		step1 = bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id] - bm->RBCestimation.RBCspeciesParam[species][CPUElim_id];
		mult = (bm->RBCestimation.RBCspeciesParam[species][CPUEav_id] - bm->RBCestimation.RBCspeciesParam[species][CPUElim_id]) / (step1 + small_num);
	}

	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = current_catch * mult;
    
	if (bm->RBCestimation.RBCspeciesParam[species][RBCest_id] > bm->RBCestimation.RBCspeciesParam[species][Cmax_id])
		bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = bm->RBCestimation.RBCspeciesParam[species][Cmax_id];

    if (do_debug) {
		fprintf(llogfp, "Time: %e %s year %d RBCest: %e current_catch: %e mult: %e step1: %e CPUEav: %e CPUElim: %e CPUEtarg: %e Cmax: %e\n",
                bm->dayt, FunctGroupArray[species].groupCode, year, bm->RBCestimation.RBCspeciesParam[species][RBCest_id], current_catch, mult, step1,
                bm->RBCestimation.RBCspeciesParam[species][CPUEav_id], bm->RBCestimation.RBCspeciesParam[species][CPUElim_id],
                bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id], bm->RBCestimation.RBCspeciesParam[species][Cmax_id]);
    }
    
	// write CPUE history for each region. region=0 is sum over regions
	if (year == (bm->RBCestimation.RBCspeciesParam[species][HistYrMax_id]-1))
		for (r=0; r < Nregions; r++)
			WriteCPUE(bm, species, r, histCPUEfp);

	// for log file
	bm->RBCestimation.RBCspeciesParam[species][Cmult_id] = mult;
	bm->RBCestimation.RBCspeciesParam[species][CCcur_id] = current_catch;

	if (do_debug) {
		fprintf(llogfp, "Time: %e %s CPUEfleet: %e CPUElim: %e CPUEtarg: %e Cmax: %e CPUEav: %e mult: %e current_catch: %e RBC: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode,bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id],
				bm->RBCestimation.RBCspeciesParam[species][CPUElim_id], bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id],
				bm->RBCestimation.RBCspeciesParam[species][Cmax_id], bm->RBCestimation.RBCspeciesParam[species][CPUEav_id],
				mult, current_catch, bm->RBCestimation.RBCspeciesParam[species][RBCest_id]);
	}

}
//******************************************************************************
//
// Name:  WriteCPUE
//      WriteCPUE:        write CPUE by region for plotting
// Description: write CPUE by region for plotting

//
// called by : newTierFour
// calls :
// created  : Nov 2010 Sally
//
// Note fid is the HistCPUE file TODO: create this file
//
//******************************************************************************

void WriteCPUE(MSEBoxModel *bm, int species, int region, FILE *fid)
{
	int iy;
	double step1;
	int fleetid = (int)(bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id]);

	for (iy=bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmin_id]; iy < bm->RBCestimation.RBCspeciesParam[species][HistYrMax_id]; iy++){
		step1 = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[fleetid][region][iy];
		fprintf(fid, "%e %s %d %d %e %e %e\n",
			bm->dayt, FunctGroupArray[species].groupCode, region, iy, step1,
			bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id], bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id]);
	}
}


//******************************************************************************
//
// Name: TierFive_SP:      do a tier 5 assessment - surplus production model - and get RBC for next year
// Description: do a tier 5 assessment - surplus production model
//              and get RBC for next year
//
// created  : Apr 2010 Sally
//
// note fid is the tier_RBC reporting file TODO: Create this file
//
//******************************************************************************
void TierFive_SP(MSEBoxModel *bm, int species, int year, FILE *llogfp, FILE *fid)
{
	int i, j, npar, iy, sumregion, minyr, nf;
	int iter = bm->RBCestimation.Tier_Max_Int;
	int ok;
	double ftol, step1;
	double bstart, k, r, current_depletion, ftarg;
	double discy, catchy;
	//double funcy;
	int do_debug = 1;
	int Tier5_flt = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier5_flt_id]);
	int Tier5_reg = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier5_reg_id]);
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);

	if((bm->debug == debug_ss3) && (bm->which_check == species))
		do_debug = 1;

	sumregion = 0;
	// inputs for downhill simplex
	// parameters are Bstart, K, r

	npar = 3;

    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].xunit, npar+1, npar+1, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].xpar, npar+1, 0.0);
    Util_Init_2D_Double(bm->RBCestimation.RBCspeciesArray[species].simplex, npar+1, npar+1, 0.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].scale, npar+1, 1.0);
    Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].func, npar+1, 0.0);
    
    bm->RBCestimation.RBCspeciesArray[species].scale[0] = 1000;
	bm->RBCestimation.RBCspeciesArray[species].scale[1] = 1000;
	bm->RBCestimation.RBCspeciesArray[species].scale[2] = 0.1;
	ftol = 1.0e-4;

// get total removals if first year of this simulation
// same within simulation, but can be different between sims because DiscData is generated
	if (bm->RBCestimation.RBCspeciesArray[species].CurrentYear == (bm->RBCestimation.RBCspeciesParam[species][HistYrMax_id]-1))
		minyr = bm->RBCestimation.RBCspeciesParam[species][HistYrMin_id];
	else
		minyr = bm->RBCestimation.RBCspeciesArray[species].CurrentYear - 1;
    
    fprintf(llogfp, "Time: %e %s year: %d minyr: %d currentyear %d\n",
            bm->dayt, FunctGroupArray[species].groupCode, year, minyr, bm->RBCestimation.RBCspeciesArray[species].CurrentYear);
    
	for (iy=minyr; iy < (bm->RBCestimation.RBCspeciesArray[species].CurrentYear + 1); iy++){
		// get total removals for this year
		catchy = 0;
		discy = 0;
		for (nf = 0; nf < Nfleets; nf++){
			if (bm->RBCestimation.RBCspeciesParam[species][DiscType_id] == 1)      // discard data is biomass
				discy += bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy];
			else if (bm->RBCestimation.RBCspeciesParam[species][DiscType_id] == 2)  // discard data is rate
				discy += bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy] * bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy] / (1.0 - bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][sumregion][iy]);
			catchy += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy];
		}
		bm->RBCestimation.RBCspeciesArray[species].T5_removal[iy] = discy + catchy;
		if (do_debug){
			step1 = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[Tier5_flt][Tier5_reg][iy];
			fprintf(llogfp, "Time: %e %s iy: %d T5_removal: %e step1 %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, iy, bm->RBCestimation.RBCspeciesArray[species].T5_removal[iy], step1);
		}
	}

// set up initial values of parameters
	bm->RBCestimation.RBCspeciesArray[species].simplex[0][0] = bm->RBCestimation.RBCspeciesArray[species].Tier5_Bstart[0];
	bm->RBCestimation.RBCspeciesArray[species].simplex[0][1] = bm->RBCestimation.RBCspeciesArray[species].Tier5_Bstart[0];
	bm->RBCestimation.RBCspeciesArray[species].simplex[0][2] = Transform(bm->RBCestimation.RBCspeciesArray[species].Tier5_r[0], 0.0, llogfp);     // transform to constrain r > 0

	for (i=0; i < npar; i++){
		for (j=0; j < npar; j++){
			if (i==j) bm->RBCestimation.RBCspeciesArray[species].xunit[i][j] = 1.0;
			bm->RBCestimation.RBCspeciesArray[species].simplex[i+1][j] = bm->RBCestimation.RBCspeciesArray[species].simplex[0][j] + bm->RBCestimation.RBCspeciesArray[species].scale[j] * bm->RBCestimation.RBCspeciesArray[species].xunit[i][j];
		}
	}
	for (i=0; i < npar+1; i++){
		for (j=0; j < npar; j++)
			bm->RBCestimation.RBCspeciesArray[species].xpar[j] = bm->RBCestimation.RBCspeciesArray[species].simplex[i][j];
		bm->RBCestimation.RBCspeciesArray[species].func[i] = SurplusProduction(bm, species, bm->RBCestimation.RBCspeciesArray[species].xpar, llogfp);
	}


// call simplex to estimate Bstart, K, r
	downhill_simplex(bm, SurplusProduction_model, species, bm->RBCestimation.RBCspeciesArray[species].simplex, bm->RBCestimation.RBCspeciesArray[species].func, npar, ftol, iter, &ok, llogfp, bm->RBCestimation.RBCspeciesArray[species].xpar);

	bstart = bm->RBCestimation.RBCspeciesArray[species].simplex[0][0];
	k = bm->RBCestimation.RBCspeciesArray[species].simplex[0][0];
	r = UnTransform(bm->RBCestimation.RBCspeciesArray[species].simplex[0][2], 0.0);

	bm->RBCestimation.RBCspeciesArray[species].xpar[0] = bm->RBCestimation.RBCspeciesArray[species].simplex[0][0];
	bm->RBCestimation.RBCspeciesArray[species].xpar[1] = bm->RBCestimation.RBCspeciesArray[species].simplex[0][0];
	bm->RBCestimation.RBCspeciesArray[species].xpar[2] = bm->RBCestimation.RBCspeciesArray[species].simplex[0][2];
	//funcy = SurplusProduction(bm, species, xpar, llogfp);

	if (!ok || (r <= bm->RBCestimation.RBCspeciesArray[species].Tier5_r[1])
			|| (r >= bm->RBCestimation.RBCspeciesArray[species].Tier5_r[2])
			|| (bstart <= bm->RBCestimation.RBCspeciesArray[species].Tier5_Bstart[1])
			|| (bstart >= bm->RBCestimation.RBCspeciesArray[species].Tier5_Bstart[2])){
		bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = TRUE;
	}
	current_depletion = bm->RBCestimation.RBCspeciesParam[species][BcurrSP_id] / k;

	// calculate F20, F40 and F48
	get_T5_F20_40_48(bm, species, bstart, k, r, llogfp);

	// now apply the 20:35:48 harvest control rule
	if (current_depletion<0.2)
		ftarg = 0.0;
	else if (current_depletion<0.35)
		ftarg = bm->RBCestimation.RBCspeciesParam[species][F40_id] * (current_depletion / 0.2 -1.0);
	else
		ftarg = bm->RBCestimation.RBCspeciesParam[species][F48_id];

	// now calculate RBC
	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = bm->RBCestimation.RBCspeciesParam[species][BcurrSP_id] * (1-exp(-ftarg));
    
	fprintf(llogfp, "Time %e %s year %d bstart %e k %e r %e current_depletion %e F48 %e F40 %e F20 %e ftarg %e BcurrSP %e RBCest %e\n",
            bm->dayt, FunctGroupArray[species].groupCode, year, bstart, k, r,
            current_depletion, bm->RBCestimation.RBCspeciesParam[species][F48_id],
            bm->RBCestimation.RBCspeciesParam[species][F40_id], bm->RBCestimation.RBCspeciesParam[species][F20_id],
            ftarg, bm->RBCestimation.RBCspeciesParam[species][BcurrSP_id],
            bm->RBCestimation.RBCspeciesParam[species][RBCest_id]);
    

	// Write the output to store the result
	fprintf(fid,"%e %s %d %e %e %e %e %e %e %e %e %e %e\n",
		bm->dayt, FunctGroupArray[species].groupCode, year, bstart, k, r,
		current_depletion, bm->RBCestimation.RBCspeciesParam[species][F48_id],
		bm->RBCestimation.RBCspeciesParam[species][F40_id], bm->RBCestimation.RBCspeciesParam[species][F20_id],
		ftarg, bm->RBCestimation.RBCspeciesParam[species][BcurrSP_id],
		bm->RBCestimation.RBCspeciesParam[species][RBCest_id]);

	return;
}
//******************************************************************************
//
// Name:  SurplusProduction: the objective function for the Surplus production model
// Description: the objective function for the Surplus production model
//  can go to start of Currentyear+1 becuase know catch in Currentyear
//
//  xpar[0] = Bstart, xpar[1] = K, xpar[2] = r
//
// called by : powell or downhill_simplex from TierFive_SP
// created: April 2010  Sally
//
//******************************************************************************
double SurplusProduction(MSEBoxModel *bm, int species, double *xpar, FILE *llogfp)
{
	int iy, nq, index1M, index2M;
	//int sumregion = 0;  // index for sum of catches over regions
	double in_Bstart, in_K, in_r, step1, step2;
	double bt,q,sigma,diff2,expect_cpue,sumq,ll;
	int Tier5_flt = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier5_flt_id]);
	int Tier5_reg = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier5_reg_id]);
    int index1, index2;

    // So got meaningful data as assessing as go here
    if(bm->RBCestimation.AssessDelay > 1) {
        index1 = bm->RBCestimation.RBCspeciesArray[species].CurrentYear+1;
        index2 = bm->RBCestimation.RBCspeciesArray[species].CurrentYear+2;
    } else if (bm->RBCestimation.AssessDelay) {
        index1 = bm->RBCestimation.RBCspeciesArray[species].CurrentYear+1;
        index2 = bm->RBCestimation.RBCspeciesArray[species].CurrentYear+1;
    } else {
        index1 = bm->RBCestimation.RBCspeciesArray[species].CurrentYear;
        index2 = bm->RBCestimation.RBCspeciesArray[species].CurrentYear;
    }
    
    index1M = index1;
    if(!index1)
        index1M = 1;
    index2M = index2;
    if(!index2)
        index2M = 1;

	Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].expectB, index2M, 0.0);
	Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].expectq, index1M, 0.0);

	nq = 0;
	sumq = 0.0;
	sigma = 0.0;

	in_Bstart = xpar[0];
	in_K = xpar[0];
	in_r = UnTransform(xpar[2], 0);

	// can only do this to CurrentYear because only have CPUE up to this year
	for (iy=bm->RBCestimation.RBCspeciesParam[species][HistYrMin_id]; iy < bm->RBCestimation.RBCspeciesArray[species].CurrentYear; iy++){
		if (iy==bm->RBCestimation.RBCspeciesParam[species][HistYrMin_id])
			bm->RBCestimation.RBCspeciesArray[species].expectB[iy] = in_Bstart;
		else {
			bt = bm->RBCestimation.RBCspeciesArray[species].expectB[iy-1];
			step1 = (1.0 - exp(bm->RBCestimation.RBCspeciesParam[species][Tier5_p_id] * log(bt/in_K))) - bm->RBCestimation.RBCspeciesArray[species].T5_removal[iy-1];
			bm->RBCestimation.RBCspeciesArray[species].expectB[iy] = bt + bt * in_r / bm->RBCestimation.RBCspeciesParam[species][Tier5_p_id] * step1;
			if (bm->RBCestimation.RBCspeciesArray[species].expectB[iy] < 75.0) bm->RBCestimation.RBCspeciesArray[species].expectB[iy] = 75.0;
		}
		// if there is a cpue for this year
		step1 = bm->RBCestimation.RBCspeciesArray[species].CPUEyears[Tier5_flt][Tier5_reg][iy];
		if (step1 == 1){
			step1 = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[Tier5_flt][Tier5_reg][iy];
			bm->RBCestimation.RBCspeciesArray[species].expectq[iy] = log(step1 / bm->RBCestimation.RBCspeciesArray[species].expectB[iy]);
			sumq = sumq + bm->RBCestimation.RBCspeciesArray[species].expectq[iy];
			nq = nq + 1;
		}
	}

	// now calculate average of all the ln(cpue/B) and exponentiate to get q est
	q = exp(sumq / nq);

	// then can loop over years again and calc expected cpue , compare to obs cpue, calc ll
	for (iy=bm->RBCestimation.RBCspeciesParam[species][HistYrMin_id]; iy < bm->RBCestimation.RBCspeciesArray[species].CurrentYear; iy++){
		step1 = bm->RBCestimation.RBCspeciesArray[species].CPUEyears[Tier5_flt][Tier5_reg][iy];
		if (step1==1){
			expect_cpue = q * bm->RBCestimation.RBCspeciesArray[species].expectB[iy];
			step2 = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[Tier5_flt][Tier5_reg][iy];
			diff2 = (log(step2) - log(expect_cpue)) * (log(step2) - log(expect_cpue));
			sigma = sigma + diff2;
		}
	}

	sigma = sqrt(sigma / nq);

	ll = log(sigma);     // ignore constants and multipliers in ll

	// project biomass to start of year+2 (because know catch in year+1 (year of assessment)
	for (iy=bm->RBCestimation.RBCspeciesArray[species].CurrentYear; iy < index2; iy++){
		bt = bm->RBCestimation.RBCspeciesArray[species].expectB[iy-1];
		bm->RBCestimation.RBCspeciesArray[species].expectB[iy] = bt + bt * in_r / bm->RBCestimation.RBCspeciesParam[species][Tier5_p_id] * (1.0 - exp(bm->RBCestimation.RBCspeciesParam[species][Tier5_p_id] * log(bt / in_K)))
				- bm->RBCestimation.RBCspeciesArray[species].T5_removal[iy-1];
		if (bm->RBCestimation.RBCspeciesArray[species].expectB[iy] < 75.0) bm->RBCestimation.RBCspeciesArray[species].expectB[iy] = 75.0;
	}

	// BcurrSP is biomass at start of CurrentYear+2  (CurrentYear is last year of data, but do have catch for CurrentYear+1)
	bm->RBCestimation.RBCspeciesParam[species][BcurrSP_id] = bm->RBCestimation.RBCspeciesArray[species].expectB[index1];    // save in global for use when solution found

	return ll;      // minimise negative ll
}

//******************************************************************************
//
// Name:  get_T5_F20_40_48
//      get_T5_F20_40_48:  calculate equilibrium F20, F40 and F48 for surplus production model
// Description: calculate equilibrium F20, F40 and F48 for surplus production model
//
//
// called by : TierFive_SP
// calls :
// created  : April 2010 Sally
//
//******************************************************************************
void get_T5_F20_40_48(MSEBoxModel *bm, int species, double bstart, double k, double r, FILE *llogfp)
{
	double fval, bt, longterm_dep, step1;
	int i, iy, nfint;

	Util_Init_1D_Double(bm->RBCestimation.RBCspeciesArray[species].TSbiomass, 1000, 0.0);

	bm->RBCestimation.RBCspeciesParam[species][F20_id] = 0.0;
	bm->RBCestimation.RBCspeciesArray[species].TSbiomass[0] = bstart;

	nfint = (int)(1000 * bm->RBCestimation.RBCspeciesParam[species][Tier3_maxF_id]);   // max no of F's over which to calculate YPR
	bm->RBCestimation.RBCspeciesParam[species][Nfint_id] = nfint;
	i = 0;

	// loop over Fs until find F40 or get to max F
	do{
		i = i + 1;
		fval = i / 1000.0;
		iy = 0;
		// project the population with this F until it stabilises
		do {
			iy = iy+1;
			bt = bm->RBCestimation.RBCspeciesArray[species].TSbiomass[iy-1];
			step1 = (1.0 - exp(bm->RBCestimation.RBCspeciesParam[species][Tier5_p_id] * log(bt/k)));
			bm->RBCestimation.RBCspeciesArray[species].TSbiomass[iy] = bt + bt * r / bm->RBCestimation.RBCspeciesParam[species][Tier5_p_id] * step1 - bt * (1.0 - exp(-1.0 * fval));
		}  while ((abs(bm->RBCestimation.RBCspeciesArray[species].TSbiomass[iy] - bm->RBCestimation.RBCspeciesArray[species].TSbiomass[iy-1]) > 1.0) && (iy < 1000));

		longterm_dep = bm->RBCestimation.RBCspeciesArray[species].TSbiomass[iy] / k;
		if (longterm_dep >= 0.48) bm->RBCestimation.RBCspeciesParam[species][F48_id] = fval;
		if (longterm_dep >= 0.40) bm->RBCestimation.RBCspeciesParam[species][F40_id] = fval;
		//if (longterm_dep >= 0.20) F20 = fval;

	}  while ((longterm_dep >= 0.40)  && (i < nfint));

}

//******************************************************************************
//
// Name:  TierFive_AvLen
//      TierFive_AvLen:   do a tier 5 assessment - average length - and get RBC for next year
// Description: do a tier 5 assessment - av length
//              and get RBC for next year
//
//
// called by : DoAssessment
// calls :
// created  : June 2010 Sally
//
//******************************************************************************
void TierFive_AvLen(MSEBoxModel *bm, int species, int year, FILE *llogfp)
{
	int i, it, l, fleet;
	double avlen, nolen, totlen, len;
	// double avlen1;
    int do_debug = 1;

	it = 1;     // retained
	avlen = 0.0;
	nolen = totlen = 0;

	/* Replaced Sally snippet EA here as wanted to generalise */
	fleet = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier5_flt_id]);
    
    if (do_debug) {
        fprintf(llogfp, "Time: %e %s fleet %d year %d, LengthFltYr: %d\n",
                bm->dayt, FunctGroupArray[species].groupCode, fleet, year, bm->RBCestimation.RBCspeciesArray[species].LengthFltYr[it][fleet][year]);
    }

// calculate female avlen (above given length) of chosen fleet if have data
	if (bm->RBCestimation.RBCspeciesArray[species].LengthFltYr[it][fleet][year] > 0){
		for (l=0; l < bm->RBCestimation.RBCspeciesParam[species][Nlen_id]; l++){
			len = bm->RBCestimation.RBCspeciesArray[species].LoLenBin[l] + (bm->RBCestimation.RBCspeciesParam[species][Lbin_id] / 2.0);
			totlen += bm->RBCestimation.RBCspeciesArray[species].LenComp[fleet][FEMALE][year][it][l];
            
            if (do_debug) {
                fprintf(llogfp, "Time: %e %s it: %d year: %d, l: %d len: %e totlen: %e lencomp: %d, LoLenBin: %e, lbin: %e nlen: %e Tier5len: %e\n",
                        bm->dayt, FunctGroupArray[species].groupCode, it, year, l, len, totlen,
                        bm->RBCestimation.RBCspeciesArray[species].LenComp[fleet][FEMALE][year][it][l],
                        bm->RBCestimation.RBCspeciesArray[species].LoLenBin[l],
                        bm->RBCestimation.RBCspeciesParam[species][Lbin_id],
                        bm->RBCestimation.RBCspeciesParam[species][Nlen_id],
                        bm->RBCestimation.RBCspeciesParam[species][Tier5_length_id]);
            }

            
			if (len >= bm->RBCestimation.RBCspeciesParam[species][Tier5_length_id]){
				avlen += bm->RBCestimation.RBCspeciesArray[species].LenComp[fleet][FEMALE][year][it][l] * len;
				nolen += bm->RBCestimation.RBCspeciesArray[species].LenComp[fleet][FEMALE][year][it][l];
                
                if (do_debug) {
                    fprintf(llogfp, "Time: %e %s has avlen: %e nolen: %e len: %e lencomp: %d\n",
                            bm->dayt, FunctGroupArray[species].groupCode, avlen, nolen, len,
                            bm->RBCestimation.RBCspeciesArray[species].LenComp[fleet][FEMALE][year][it][l]);
                }
                
			}
		}
		if (nolen > 0.00001)
			avlen = avlen / nolen;
		else
			avlen = 0.0;
        
        if (do_debug) {
            fprintf(llogfp, "Time: %e %s year: %d avlen: %e nolen: %e len: %e\n", bm->dayt, FunctGroupArray[species].groupCode, year, avlen, nolen, len);
        }
	} else {
		//quit("No length data for the chosen fleet\n");
        bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = 1;  // As no length data for the chosen fleet
	}

	/* Removed Sally snippet EB here as wanted to generalise */

// find the F that corresponds to this avlen
	i = 1;
	do { i = i+1; }
	while ((avlen < bm->RBCestimation.RBCspeciesArray[species].T5_Avlen_atF[i])
			&& (i < bm->RBCestimation.RBCspeciesParam[species][Nfint_id]));

	bm->RBCestimation.RBCspeciesParam[species][Avlen_id] = avlen;
	bm->RBCestimation.RBCspeciesParam[species][Fcurr_id] = bm->RBCestimation.RBCspeciesArray[species].T5_Fval[i-1];
	bm->RBCestimation.RBCspeciesParam[species][PropAvlen_id] = nolen / (totlen + small_num);    // proportion of catch > reference length
    
    if (do_debug) {
        fprintf(llogfp, "Time: %e %s year: %d avlen: %e Fcurr: %e nolen: %e totlen: %e PropAvlen: %e i: %d T5_Avlen_atF: %e Nfint: %e\n",
                bm->dayt, FunctGroupArray[species].groupCode, year,
                bm->RBCestimation.RBCspeciesParam[species][Avlen_id], bm->RBCestimation.RBCspeciesParam[species][Fcurr_id],
                nolen, totlen, bm->RBCestimation.RBCspeciesParam[species][PropAvlen_id], i,
                bm->RBCestimation.RBCspeciesArray[species].T5_Avlen_atF[i], bm->RBCestimation.RBCspeciesParam[species][Nfint_id]);
    }


    
}



//******************************************************************************
//
// Name:  Evaluation
//      Evaluation:       write results for later evaluation
// Description: write results for later evaluation
//
//
// called by : main
// calls : WriteResults
// created  : Mar 2008 Sally
//
//******************************************************************************
void Evaluation(MSEBoxModel *bm, int species, int year, FILE *llogfp, FILE *fid)
{
	int  r;
	double sb0;
	int tier = (int) (FunctGroupArray[species].speciesParams[tier_id]);
	int tiertype = (int) (FunctGroupArray[species].speciesParams[tiertype_id]);
	double step1;
	int fleetid = (int)(bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id]);
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[species][NumRegions_id]);
    int Nstocks = FunctGroupArray[species].numStocks;

	for (r=0; r < Nregions; r++)
		WriteResults(bm, species, r, year, llogfp, fid);

	if (bm->RBCestimation.RBCspeciesParam[species][Regime_year_id] > 0)
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero_shift[0][0];
	else
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero[0][0];

	switch (tier){
	case tier0: /* ----------- No future catches ---------- */
		break;
	case tier1: /* ----------- Tier 1 --------------------- */
		fprintf(llogfp, "Time: %e %s year: %d MaxConvergCrit: %e sb0: %e, EstB0: %e, SpawnBio: %e, EstBcurr: %e, relSpawnBio: %e, EstDepletion: %e, SaveIseedx: %d, SaveIseedz: %d\n",
			bm->dayt, FunctGroupArray[species].groupCode, year,
			bm->RBCestimation.RBCspeciesParam[species][MaxConvergCrit_id], sb0,
			bm->RBCestimation.RBCspeciesParam[species][EstB0_id],
			bm->RBCestimation.RBCspeciesArray[species].SpawnBio[Nstocks][Nregions][year],
			bm->RBCestimation.RBCspeciesParam[species][EstBcurr_id],
			bm->RBCestimation.RBCspeciesArray[species].SpawnBio[Nstocks][Nregions][year] / sb0,
			bm->RBCestimation.RBCspeciesParam[species][EstDepletion_id],
			bm->RBCestimation.SaveIseedx, bm->RBCestimation.SaveIseedz);
		break;
    case tier2: /* ------------ Tier 2 --------------------- */
        break;
	case tier3: /* ------------ Tier 3 --------------------- */
		fprintf(llogfp, "Time: %e %s year: %d F20: %e F40: %e F48: %e Fcurr: %e Tier3_mult: %e MinCyr: %e MaxCyr: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, year,
				bm->RBCestimation.RBCspeciesParam[species][F20_id], bm->RBCestimation.RBCspeciesParam[species][F40_id],
				bm->RBCestimation.RBCspeciesParam[species][F48_id], bm->RBCestimation.RBCspeciesParam[species][Fcurr_id],
				bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id],
				bm->RBCestimation.RBCspeciesParam[species][MinCyr_id], bm->RBCestimation.RBCspeciesParam[species][MaxCyr_id]);
		break;
	case tier4: /* ------------ Tier 4 --------------------- */
		fprintf(llogfp, "Time: %e %s year: %d CPUEfleet: %e CPUElim: %e CPUEtarg: %e Cmax: %e CPUEav: %e Cmult: %e CCcur: %e RBC: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, year,
				bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id],
				bm->RBCestimation.RBCspeciesParam[species][CPUElim_id], bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id],
				bm->RBCestimation.RBCspeciesParam[species][Cmax_id], bm->RBCestimation.RBCspeciesParam[species][CPUEav_id],
				bm->RBCestimation.RBCspeciesParam[species][Cmult_id], bm->RBCestimation.RBCspeciesParam[species][CCcur_id],
				bm->RBCestimation.RBCspeciesParam[species][RBCest_id]);
		step1 = bm->RBCestimation.RBCspeciesArray[species].CPUEgen[fleetid][r][year];
		for (r=0; r < Nregions; r++)
			fprintf(llogfp, "%e %s %d %d %e %e %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, r, year, step1,
				bm->RBCestimation.RBCspeciesParam[species][CPUEfleet_id], bm->RBCestimation.RBCspeciesParam[species][CPUEtarg_id]);
		break;
	case tier5: /* ------------ Tier 5 --------------------- */
		if (tiertype == new_tier_rule) {  //**********************************
			fprintf(llogfp, "Time: %e %s year: %d F20: %e F40: %e F48: %e Avlen: %e PropAvlen: %e Fcurr: %e True_F: %e Tier3_mult: %e  MinCyr: %e MaxCyr: %e\n",
					bm->dayt, FunctGroupArray[species].groupCode, year,
					bm->RBCestimation.RBCspeciesParam[species][F20_id], bm->RBCestimation.RBCspeciesParam[species][F40_id],
					bm->RBCestimation.RBCspeciesParam[species][F48_id], bm->RBCestimation.RBCspeciesParam[species][Avlen_id],
					bm->RBCestimation.RBCspeciesParam[species][PropAvlen_id], bm->RBCestimation.RBCspeciesParam[species][Fcurr_id],
					bm->RBCestimation.RBCspeciesParam[species][True_F_id], bm->RBCestimation.RBCspeciesParam[species][Tier3_mult_id],
					bm->RBCestimation.RBCspeciesParam[species][MinCyr_id], bm->RBCestimation.RBCspeciesParam[species][MaxCyr_id]);
			if (year == bm->RBCestimation.RBCspeciesParam[species][MaxYr_id]){
				fprintf(llogfp,"Time: %e %s\n", bm->dayt, FunctGroupArray[species].groupCode);
			}
		}
		break;
	default:
		printf("No such tier (%d)\n", tier);
		fprintf(llogfp,"No such tier (%d)\n", tier);
		quit("");
		break;
	}

	/* Sally deleted code snippet FA was here */
}

//******************************************************************************
//
// Name:  WriteResults
// WriteResults:     write results by region for later evaluation
// Description: write results by region for later evaluation
//
//
// called by : Evaluation
// calls :
// created  : Nov 2010 Sally
//
// note fid is the tier_RBC_eval reporting file TODO: Create this file
//
//******************************************************************************

void WriteResults(MSEBoxModel *bm, int species, int region, int year, FILE *llogfp, FILE *fid)
{
	int nf;
	//int r;
	double sb0;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[species][NumFisheries_id]);
    int Nstock = FunctGroupArray[species].numStocks;

	if ((bm->RBCestimation.RBCspeciesParam[species][Regime_year_id] > 0)
        && (year >= bm->RBCestimation.RBCspeciesParam[species][Regime_year_id]))
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero_shift[Nstock][region];
	else
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero[Nstock][region];
    

    // where region subscript = 0, the value is summed over regions
	// Write the output to store the result
	fprintf(fid,"%e %s %d %d %e %e %e %e %e %e %e %e",
		bm->dayt, FunctGroupArray[species].groupCode, year, region,
		sb0, bm->RBCestimation.RBCspeciesArray[species].SpawnBio[Nstock][region][year],
		bm->RBCestimation.RBCspeciesArray[species].SpawnBio[Nstock][region][year] / sb0,
		bm->RBCestimation.RBCspeciesParam[species][AssessFail_id],
		bm->RBCestimation.RBCspeciesParam[species][RBCest_id],
		bm->RBCestimation.RBCspeciesParam[species][TACdisc_id],
		bm->RBCestimation.RBCspeciesParam[species][TACpost_id],
        bm->RBCestimation.RBCspeciesParam[species][TACest_id]);

	for (nf = 0; nf < Nfleets; nf++)
		fprintf(fid, " %e", bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][region][year]);
    for (nf = Nfleets; nf < bm->K_num_fisheries; nf++)
        fprintf(fid, " 0");

	for (nf = 0; nf < Nfleets; nf++)
		fprintf(fid, " %e", bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][region][year]);  // TODO: FIX I think this was real discards in Sally's code
    for (nf = Nfleets; nf < bm->K_num_fisheries; nf++)
        fprintf(fid, " 0");

	/* Sally deleted code snippet GA was here */

	fprintf(fid,"\n");

	return;

}

/*********************************************************************************
 * Calls amoeba search (also known as downhill_simplex) - from numerical recipes
*********************************************************************************/
void downhill_simplex(MSEBoxModel *bm, int funkflag, int species, double **simplex, double *func, int npar,
		double ftol, int iter, int *ok, FILE *llogfp, double *xpar) {

	int Ilow = 0;
	int nfunk = 0;
	int nyears = (int)(ceil(bm->dayt/365.0));

	// Point to the amoeba routine in the atassess library
	Amoeba(bm, 0, species, bm->dayt, FunctGroupArray[species].groupCode, simplex, func, npar, ftol, iter, funkflag,
			FunctGroupArray[species].numCohorts, nyears, 0, &nfunk, &Ilow, llogfp, xpar);

}


/*********************************************************************************
 * Handles output files - creating and closing
 *********************************************************************************/
void Open_Tiered_Output_File(MSEBoxModel *bm) {
    
    tierRBCfp = Init_tierRBC_File(bm);
    histCPUEfp = Init_histCPUE_File(bm);
    tier5fp = Init_tier5_File(bm);
    
}

void Close_Tiered_Output_Files(MSEBoxModel *bm) {

    Util_Close_Output_File(tierRBCfp);
    Util_Close_Output_File(histCPUEfp);
    Util_Close_Output_File(tier5fp);
    
}

/**
 *	\brief Routines to initialise the v Biomass information file
 *
 */
static FILE * Init_tierRBC_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int nf;
    int Nfleets = bm->K_num_fisheries;
    
	/** Create filename **/
	sprintf(fname, "%sTierRBC.txt", bm->startfname);
    
    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_tierRBC_File: Can't open %s\n",fname);
    
	/** Column definitions **/
	fprintf(fid, "Time Group year region sb0 SpawnBio RelSpawnBio AssessFail RBCest TACdisc TACpost TACest");
    
    for (nf = 0; nf < Nfleets; nf++)
		fprintf(fid, " fleet%d-catch", nf);
    
	for (nf = 0; nf < Nfleets; nf++)
		fprintf(fid, " fleet%d-discard", nf);
    
    fprintf(fid, "\n");
    
	/* Return file pointer */
	return (fid);
}

/**
 *	\brief Routines to initialise the v Biomass information file
 *
 */
static FILE * Init_histCPUE_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
    
	/** Create filename **/
	sprintf(fname, "%sHistCPUE.txt", bm->startfname);
    
    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_tierRBC_File: Can't open %s\n",fname);
    
	/** Column definitions **/
	fprintf(fid, "Time Group year region CPUEgen CPUEfleet CPUEtarg\n");
    
	/* Return file pointer */
	return (fid);
}

/**
 *	\brief Routines to initialise the v Biomass information file
 *
 */
static FILE * Init_tier5_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
    
	/** Create filename **/
	sprintf(fname, "%sTier5.txt", bm->startfname);
    
    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_tier5_File: Can't open %s\n",fname);
    
	/** Column definitions **/
	fprintf(fid, "Time Group year bstart k r depletion F48 F40 F20 ftarg Bcurr RBCest\n");
    
	/* Return file pointer */
	return (fid);
}
