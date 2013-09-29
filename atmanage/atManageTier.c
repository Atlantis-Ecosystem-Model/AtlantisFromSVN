/**
 \file atManageTier.c
 \brief C file for running the tiers for the harvest control rules
 \ingroup atManageLib
 \author Beth Fulton 19/5/2013

  Based on Assessment.CPP from Sally Wayte

************************************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "atManage.h"

/********************************************************************************************************
 * \brief  Do the assessment and get catches for next year
 *
 *  Routine to do the specified assessment on data up to end of year=year
 *  (presumably in year=year+1), and get catches for the year following year
 *  in which doing assessment i.e. year+2 the input parameter 'year' here is the
 *  final year of data used in assessment
 */
void DoAssessment(MSEBoxModel *bm, int species, int year, int isim, FILE *llogfp)
{
	double **propcatch;
	double **avprop_reg;
	double ***propcatch_reg;
	double *avprop;
	double current_catch,discard_rate, tac_change, cpue_ratio;
	double maxprop, tacAss, tacPost, TAC, TACpost, RBC;
	double True_F, True_F48, F48, Fcurr, TACdisc;
	double TAC_old, TACnf, RBCnf;
	double discard_rate = FunctGroupArray[species].speciesParams[est_discard_rate_id];
	double inc_check = (bm->prop_incTAC - 1.0);
	double dec_check = (1.0 - bm->prop_decTAC);
	int AgeSel95 = bm->RBCestimation.RBCspeciesParam[species][AgeSel95_id];
	int tier = (int) (FunctGroupArray[species].speciesParams[tier_id]);
	int tiertype = (int) (FunctGroupArray[species].speciesParams[tiertype_id]);
	int nyears = (int)(ceil(bm->dayt/365.0));
	int nf, nreg, CPUEfleet;

	int do_debug = 0;
	if((bm->debug == debug_quota) && (bm->which_check == species)){
		do_debug = 1;
	}

	bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = FALSE;  // For purposes of sending warning messages later

	propcatch = Util_Alloc_Init_2D_Double(nyears, bm->K_num_fisheries, 0.0);
	propcatch_reg = Util_Alloc_Init_3D_Double(nyears, bm->K_num_reg, bm->K_num_fisheries, 0.0);
	avprop = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
	avprop_reg = Util_Alloc_Init_2D_Double(bm->K_num_reg, bm->K_num_fisheries, 0.0);

	// find total old TAC
	TAC_old = 0.0;
	for (nf = 0; nf < bm->K_num_fisheries; nf++){
		TAC_old += bm->TACamt[species][nf][now_id];  // This is "old" as new one not set yet (and so old_id one is year before last)
	}

	// calculate average current catch and discard rate
	Tier_averages(bm, species, tier, year, &current_catch, &discard_rate, propcatch, avprop, propcatch_reg, avprop_reg);

	switch (tier){
	case tier0: /* ----------- No future catches ---------- */

	case tier1: /* ----------- Tier 1 --------------------- */
		if (bm->RBCestimation.UseSS)
			TierOne(bm, species, year, llogfp);          // use SS to do Tier 1 analysis
		else
			TierOnePerfect(year);   // calculate RBC from perfect information + error
		break;
	case tier3: /* ------------ Tier 3 --------------------- */
		True_F = TierThree_trueF(year, &F48, &AgeSel95);
		True_F48 = F48;
		//-------- calculate current F  (global Fcurr)

		switch (bm->RBCestimation.Tier3_Fcalc){
		case 1: // ----- catch curves (old T3)
			if ( AgeSel95 > (FunctGroupArray[species].numCohorts-1)) {
				quit("Catch curves will not work for this species because age at full selectivity > maximum age\n");
			} else {
				TierThree_CC(year,propcatch);
			}
			break;
		case 2: // ----- catch curves with selectivity  (new T3)
			TierThree_CCsel(year,propcatch);
			break;
		case 3:  // ----- true F
			Fcurr = True_F;
			// if using true F use only final year's catch + true discard ***************
			current_catch = 0.0;
			for (nf = 0; nf < bm->K_num_fisheries; nf++)
				for (nreg = 1; nreg < bm->K_num_reg; nreg++)
					current_catch += Harvest_Get_TotCumCatch(species, nf);
			break;
		}

		// ---------  apply tier 3 rule to get RBC
		if (tiertype == orig_tier_rule) {   // original rule
			Tier3Rule(year,current_catch);
		} else if (tiertype == new_tier_rule) {    // Neils' new rule
			newTier3Rule(year,current_catch);
		}
		break;
	case tier4: // ----------------  tier 4 --------------------
		if (tiertype == orig_tier_rule) {
			TierFour(year,current_catch,avprop);
		} else if (tiertype == new_tier_rule) {
				newTierFour(year,current_catch,avprop);
		}
		break;
	case tier5: //  ---------------- tier 5 --------------------
		if (tiertype == orig_tier_rule) {         // Surplus production
			TierFive_SP(year);
		} else if (tiertype == new_tier_rule) {    // av length
			TierFive_AvLen(year);
			newTier3Rule(year,current_catch);
		}
		break;
	default:
		printf("No such tier (%d)\n", tier);
		fprintf(llogfp,"No such tier (%d)\n", tier);
		quit("");
		break;

	}

	// now calculate TAC from RBC
	if (tier == tier0 ) { //------------- no future catches ---------------
		RBC = 0.0;
		TAC = 0.0;
	} else {
		//  if Tier 1 assessment and SS has not converged, ignore this assessment and set catches to
		//  those used in previous year
		// TODO: Ask Sally if AssessFail case should only apply to Tier1 as the note says
		if (bm->RBCestimation.RBCspeciesParam[species][AssessFail_id]) {
			RBC = bm->TACamt[species][nf][RBCold_id];
			TAC = bm->TACamt[species][nf][old_id];
			TACpost = bm->TACamt[species][nf][old_id];
		} else {
			// remove discards (unless using Tier 1 perfect info 25/3/09 or Tier 1 SS as RBC is retained)
			if (tier == tier1 )
				TACdisc = RBC;
			else
				TACdisc = RBC - discard_rate * RBC;

			// apply post-assessment CPUE indicator rule, use CPUE from next year
			if (bm->RBCestimation.PostRule > 0) {
				tacAss = TACdisc;
				// which fleet has highest proportion of catch (av over last 5 years) ?
				maxprop = 0;
				CPUEfleet = 0;
				for (nf = 0; nf < bm->K_num_fisheries; nf++){
					if (avprop[nf] > maxprop) {
						maxprop = avprop[nf];
						CPUEfleet = nf;
					}
				}
				cpue_ratio = CPUEgen(CPUEfleet, 1, year+1) / CPUEgen(CPUEfleet, 1, year);

				if (bm->RBCestimation.PostRule == 1)
					tacPost = tacAss * (1.0 + bm->RBCestimation.CPUEmult * (cpue_ratio - 1));
				else if (bm->RBCestimation.PostRule == 2)
					tacPost = tacAss * (1.0 + bm->RBCestimation.CPUEmult * log(cpue_ratio) / exp(1.0));

				tac_change = (tacAss - tacPost) / tacAss;
				if (tac_change > inc_check)
					TACpost = tacAss - inc_check * tacAss;
				else if (tac_change < dec_check)
					TACpost = tacAss + dec_check * tacAss;
				else
					TACpost = tacPost;

				if (do_debug) {
					fprintf(llogfp, "Time: %e, %s, isim: %d, year: %d, RBC: %e, tacAss: %e, tacPost: %e, TACpost: %e, CPUEfleet: %d\n",
							bm->dayt, FunctGroupArray[species].groupCode, isim, year, RBC, tacAss, tacPost, TACpost, CPUEfleet);

					/* May also need to print out
					 * CPUEgen(CPUEfleet, 1, year)
					 * CPUEgen(CPUEfleet, 1, year+1)
					 * RetVulBio(CPUEfleet, 1, year)
					 * SpawnBio(1, 1, year) / SBioZero(1, 1)
					 */
				}
			} else
				TACpost = TACdisc;

			//  implement +/- constraints on TAC change (was 50% in sally code)
			tac_change = (TAC_old - TACpost) / TAC_old;

			if (tac_change > inc_check)
				TAC = TAC_old - inc_check * TAC_old;
			else if (tac_change < bm->prop_decTAC)
				TAC = TAC_old + dec_check * TAC_old;
			else
				TAC = TACpost;

			// implement no change if TAC differs by less than min threshold (set to 10% in Sally code)
			if (fabs(tac_change) < bm->RBCestimation.min_TACchange)
				TAC = TAC_old;

			// TAC = TACpost;   // only if want no constraints
			if (TAC < FunctGroupArray[species].speciesParams[MinCatch_id])
				TAC = FunctGroupArray[species].speciesParams[MinCatch_id];   //	MinCatch set to 5% of final year historic catch
		}
	}

	// allocate retained catch to fleets and regions, based on average proportion of catch
	// in each fleet and region in last 5 years
	//  should do this using multinomial allocation ( from gavin)
	//  multiply by TAC multiplier e.g. catches may not equal TAC
	for (nf = 0; nf < bm->K_num_fisheries; nf++) {
		for (nreg = 0; nreg < bm->K_num_reg; nreg++){
			if (bm->RBCestimation.Use_TAC_mult)
				bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][year+2] = avprop[nf] * bm->RBCestimation.RBCspeciesArray[species].Future_catchprop[nreg]
				                                                                                    * TAC * bm->RBCestimation.RBCspeciesArray[species].TAC_mult[year+2];
			else
				bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][year+2] = avprop[nf] * bm->RBCestimation.RBCspeciesArray[species].Future_catchprop[nreg] * TAC;
			//Catches(f,0,year+2) = Catches(f,0,year+2) + Catches(f,r,year+2);     // catch sum over regions

			if (do_debug){
				fprintf(llogfp,"Time: %e, %s nf: %d, nreg: %d, avprop_reg: %e, TAC_mult: %e, Catch: %e\n",
						bm->dayt, FunctGroupArray[species].groupCode, nf, nreg, avprop[nf],
						bm->RBCestimation.RBCspeciesArray[species].TAC_mult[year+2],
						bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][nreg][year+2]);
			}

		}
		// Proportion of the total TAC to provide this fleet
		TACnf = TAC * (bm->TACamt[species][nf][now_id] / (TAC_old + small_num));
		RBCnf = RBC * (bm->TACamt[species][nf][now_id] / (TAC_old + small_num));

		// save TAC value so can compare to next year
		bm->TACamt[species][nf][old_id] = bm->TACamt[species][nf][now_id];
		bm->TACamt[species][nf][RBCold_id] = bm->TACamt[species][nf][RBCnow_id];
		bm->TACamt[species][nf][now_id] = TACnf;
		bm->TACamt[species][nf][RBCnow_id] = RBCnf;
	}


	if (do_debug){
		fprintf(llogfp, "Time: %e, %s current_catch: %e, Fcurr: %e, RBC: %e, discard_rate: %e, TAC: %e\n",
				bm->dayt, FunctGroupArray[species].groupCode, current_catch, Fcurr, RBC, discard_rate, TAC);
	}

	free2d(propcatch);
	free1d(avprop);
	free3d(propcatch_reg);
	free2d(avprop_reg);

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
	int nf, iy, sumregion, nreg, MinCyr, MaxCyr, do_debug, DiscType;
	double ccurr, meancatch, avrate, curcatch, sumcatch;
	double fltdiscbio, totdiscbio, totretbio;
	double *discrate;
	int CCsel_years = bm->RBCestimation.RBCspeciesParam[species][CCsel_years_id];
	int AgeSel50 = bm->RBCestimation.RBCspeciesParam[species][AgeSel50_id];
	int nyears;
	int Tier3_time = bm->RBCestimation.RBCspeciesParam[species][Tier3_time_id];
	int Tier3_Fcalc = bm->RBCestimation.RBCspeciesParam[species][Tier3_Fcalc_id];
	int Tier4_avtime = bm->RBCestimation.RBCspeciesParam[species][Tier4_avtime_id];
	int Tier4_CPUEyrmin = bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmin_id];
	int Tier4_CPUEyrmax = bm->RBCestimation.RBCspeciesParam[species][Tier4_CPUEyrmax_id];
	int nyears = year + 1;
	double nyrs = (double)(nyears);

	int do_debug = 0;
	if((bm->debug == debug_quota) && (bm->which_check == species)){
		do_debug = 1;
	}

	sumregion = 0;  // region=0 is sum over regions

	/* Sally deleted code snippet AA was here */

	// work out proportion of catch taken by each fleet and region in each of last 5 years
	// assessments don't know about regions, but need to know the proportion of catch by region
	// and fleet so can allocate TACs
	for (iy = year-4; iy < year+1; iy++) {
		sumcatch = 0.0;
		for (nreg = 0; nreg < bm->K_num_reg ; nreg++){
			for (nf = 0; nf< bm->K_num_fisheries; nf++){
				sumcatch += sHarvest_Get_TotCumCatch(species, nf, iy);
			}
		}
		for (nf = 0; nf< bm->K_num_fisheries; nf++){
			for (nreg = 0; nreg < bm->K_num_reg ; nreg++){
				if (sumcatch > 0.0)
					propcatch_reg[nf][nreg][iy] = Harvest_Get_TotCumCatch(species, nf, iy) / (sumcatch + small_num);
				else
					propcatch_reg[nf][nreg][iy] = 0.0;
				propcatch[nf][iy] = propcatch[nf][iy] + propcatch_reg[nf][nreg][iy];
			}
		}
	}

	/* Sally deleted code snippet AB was here */

	// calculate average proportion of catch in each fleet and region over last 5 years
	for (nf = 0; nf< bm->K_num_fisheries; nf++){
		for (nreg = 0; nreg < bm->K_num_reg ; nreg++){
			for (iy = year-4; iy < nyears; iy++) {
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
		if (Tier3_time == 1)   // most recent  years
		{
			MinCyr = year-3;
			MaxCyr = year;
		}
		else if (Tier3_time==2)
		{
			// CCsel_years/2.0 is subtracted because F is av over 5 most recent years CCs, want catch av to match
			MinCyr = year - ((FunctGroupArray[species].numCohorts-1) - AgeSel50) - ceil(CCsel_years/2.0);
			MaxCyr = year - ceil(CCsel_years/2.0);
		}
		if (Tier3_Fcalc == 3)   // true
		{
			MinCyr = year;
			MaxCyr = year;
		}
		break;
	case tier4:
		if (Tier4_avtime > 0)
		{
			MinCyr = year - Tier4_avtime + 1;
			MaxCyr = year;
		}
		else if (Tier4_avtime == 0)
		{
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

	nyears = MaxCyr - MinCyr + 1;

// calculate average total catch (discard + retained) over last nyears years for each fleet, sum over fleets (for Tier 3 rule)
	discrate = Util_Alloc_Init_1D_Double(nyears, 0.0);
	curcatch = 0.0;

	for (nf = 0; nf <bm->K_num_fisheries; nf++){
		DiscType = bm->RBCestimation.RBCspeciesArray[species].DiscardType[nf];

        // calculate weighted average discard rate over last 4 years by fleet
		for (iy = year-3; iy< nyears; iy++){
			if (bm->RBCestimation.RBCspeciesArray[species].DiscYears[nf][iy] > 0)   // presumably these will be generated if testing tier 3
			{
				if (DiscType == 1)
					discrate[iy] = bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][iy]
					               / (bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][iy]
					                  + bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy]);
				else if (DiscType == 2)
					discrate[iy] = bm->RBCestimation.RBCspeciesArray[species].DiscData[nf][iy];
			}
		}
		avrate = (8 * discrate[year] + 4 * discrate[year-1] + 2 * discrate[year-2] + discrate[year-3]) / 15.0;

		// calculate av landed catch over last maxyr-minyr+1 years
		meancatch = 0;
		for (iy = MinCyr; iy< MaxCyr+1; iy++) {
			meancatch += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy];
			/* meancatch += bm->RBCestimation.RBCspeciesArray[species].CatchData[nf][sumregion][iy]
                            + bm->RBCestimation.RBCspeciesArrayDiscData[nf][1][iy][hist_id];  true discards are stored in hist_id slot
		}
		meancatch = meancatch / nyrs;

		//ideally would use past discard rates to adjust these historic catches, but mostly don't have them
		// so use recent av discard rate instead (could test this)

		ccurr = meancatch + avrate * meancatch / (1.0 - avrate);

		curcatch = curcatch + ccurr;
	}
	*current_catch = curcatch;


// get average discard rate combined over all fleets for last 4 years
	for (iy = year-3; iy < nyears; iy++){
		totdiscbio = 0.0;
		totretbio = 0.0;
		// sum over fleets
		for (nf = 0; nf <bm->K_num_fisheries; nf++){
			if (DiscType==1)    // biomass
				fltdiscbio = bm->RBCestimation.DiscData[nf][iy];
			else if (DiscType==2)    // fraction of total
				fltdiscbio = bm->RBCestimation.DiscData[nf][iy] * bm->RBCestimation.CatchData[nf][sumregion][iy] / (1.0 - bm->RBCestimation.DiscData[nf][iy]);
			totdiscbio = totdiscbio + fltdiscbio;
			totretbio = totretbio + bm->RBCestimation.CatchData[nf][sumregion][iy];
		}
		discrate[iy] = totdiscbio / (totretbio + totdiscbio);
	}
	*discard_rate = (8 * discrate[year] + 4 * discrate[year-1] + 2 * discrate[year-2] + discrate[year-3]) / 15.0;


	if (do_debug){
		fprintf(llogfp,"Proportion of catch taken by each fleet in each of last 5 years\n");
		for (iy=year-4; iy< nyears; iy++){
			fprintf(llogfp, "Year: %d ", iy);
			for (nf = 0; nf <bm->K_num_fisheries; nf++)
				fprintf(llogfp, "nf: %d propcatch: %e\n", nf, propcatch[nf][iy]);
			fprintf(llogfp,"\n");
		}
		for (nf = 0; nf <bm->K_num_fisheries; nf++)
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
	char str[1000];
	//char *name;
	//char *name2;
	char *dum;
	double totcatch, d1, d2, d3, d4, d5, d6, RBC;
	int f, i1, i2, i, yr, nf;

	// Write SS dat, ctl and forecast and starter files from HistYrMin to ny-1
	WriteSSFiles(year);

	// create run file and run it to call SS
	// TODO: Call Bec's routines here - to write out data file, run SS3 and then read back in next year's catches
	// This will supply values for i1, yr, i2, d1, d2, d3, EstBcurr, EstDepletion and d4;
	bm->RBCestimation.RBCspeciesParam[species][EstB0_id] = bm->RBCestimation.RBCspeciesParam[species][EstBcurr_id] / bm->RBCestimation.RBCspeciesParam[species][EstDepletion_id];

	RBC = 0.0;
	for (nf = 0; nf <bm->K_num_fisheries; nf++) {
		// read in total and retained catches for each fleet from forecast report file
		// this will provide info on d1, d2, totcatch, d3, d4, d5, d6 and dum
		RBC += totcatch;
	}
	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = RBC;

	// read max convergence criterion from ss3.par - TODO: Will Bec have covered this too?
	//for ( i = 1; i <= 15; i++)
	//		parfile>>dum;
	//parfile>>MaxConvergCrit;

	if (bm->RBCestimation.RBCspeciesParam[species][MaxConvergCrit_id] > 0.1){   // This was originally 0.01 but Sally had changed it to 0.1
		bm->RBCestimation.RBCspeciesParam[species][AssessFail_id] = 1;
	}

	return;
}
/******************************************************************************
 *
 \brief  TierOnePerfect
 *	    TierOnePerfect:   do a tier 1 assessment and get RBC for next year using perfect information + error (because SS2 takes too long)
 * Description: do a tier 1 assessment and get RBC for next year using perfect
 *              information + error (because SS takes too long)
 *              This RBC is retained catch only because exploitation rates are calculated
 *              from retained catches, so do not remove discards from RBC
 *
 *
 * called by: DoAssessment
 * calls:
 * created: from code from Sally Wayte
/******************************************************************************/
void TierOnePerfect(MSEBoxModel *bm, int species, int year, FILE *llogfp)
{
	int a,s,r,f,stock;
	double fmax,ftarg;
	double **fval;
	double *wt;
	double *mat;
	double *agesel;
	double **agesel_bysex;
	double depletion, sigma, norm, depgen, sb0, Hsteep;
	double yield, natm, sf;

	sigma = FunctGroupArray[species].speciesParams[assess_sigma_id];

	/* Sally deleted code snippet BA was here */

	agesel_bysex = Util_Alloc_Init_2D_Double(bm->K_num_sexes, FunctGroupArray[species].numCohorts, 0.0);
	fval = Util_Alloc_Init_2D_Double(bm->K_num_sexes, FunctGroupArray[species].numCohorts, 0.0);
	agesel = Util_Alloc_Init_1D_Double(FunctGroupArray[species].numCohorts, 0.0);
	mat = Util_Alloc_Init_1D_Double(FunctGroupArray[species].numCohorts, 0.0);
	wt = Util_Alloc_Init_1D_Double(FunctGroupArray[species].numCohorts, 0.0);

	/* Sally deleted code snippet BB was here */

	// allow for regime-shift
	if (FunctGroupArray[species].speciesParams[Regime_year_id] > 0)
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero_shift[1][1];
	else
		sb0 = bm->RBCestimation.RBCspeciesArray[species].SBioZero[1][1];

	depletion = SpawnBio(1,1,year+2)/sb0;
	sigma = sqrt(log(1.0 + bm->RBCestimation.Tier1_cv * bm->RBCestimation.Tier1_cv));
	norm = xnorm(0, sigma, &bm->RBCestimation.Iseedy);
	depgen = depletion * exp(norm - 0.5 * sigma * sigma);

	// calculate F20, F40 and F48
	fmax = 0;
	for (s=1; s <= bm->K_num_sexes; s++){
		for (a=0; a <= (FunctGroupArray[species].numCohorts-1); a++) {         //  should this be year+1?
			fval[s][a] = -log(1.0 - Uage(1, 1, s, a, year+1));    //harvest rate to F. Uage r=0 is combined over fleets and regions
			if ((s == FEMALE) && (fval[s][a] > fmax))
				fmax = fval[s][a];
		}
		for (a=0; a <= (FunctGroupArray[species].numCohorts-1); a++)
			agesel_bysex[s][a] = fval[s][a]/fmax;
	}


	for (a=0; a <= (FunctGroupArray[species].numCohorts-1); a++) {
		wt[a] = bm->RBCestimation.RBCspeciesArray[species].MeanWtAge[1][FEMALE][a][year];
		mat[a] = bm->RBCestimation.RBCspeciesArray[species].Fecund[1][a][year];
		agesel[a] = agesel_bysex[FEMALE][a];
	}

	Hsteep = bm->RBCestimation.RBCspeciesParam[species][Hsteep_id];  // was Hsteep[1] in Sally's code
	getF20_40_48(agesel, wt, mat, bm->RBCestimation.RBCspeciesArray[species].Mnat[1][1][1][1][year], Hsteep);

	// now apply the 20:35:48 harvest control rule
	if (depgen < 0.2)
		ftarg = 0.0;
	else if (depgen<0.35)
		ftarg = bm->RBCestimation.RBCspeciesParam[species][F40_id] * (depgen/0.2 -1.0);
	else
		ftarg = bm->RBCestimation.RBCspeciesParam[species][F48_id];

	/* Sally deleted code snippet BC was here */

	// assume 1 region
	yield = 0;
	for (s=1 ; s <= bm->K_num_sexes; s++){
		for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++){
			natm = bm->RBCestimation.RBCspeciesArray[species].Mnat[1][1][s][a][year+2];
			sf = agesel_bysex[s][a] * ftarg;
			yield += bm->RBCestimation.RBCspeciesArray[species].Num[1][1][s][a][year+2]
			         * bm->RBCestimation.RBCspeciesArray[species].MeanWtAge[1][s][a][year+2] * (1.0 - exp(-(natm+sf))) * sf/(natm+sf);
		}
	}

	bm->RBCestimation.RBCspeciesParam[species][RBCest_id] = yield;

	free2d(agesel_bysex);
	free2d(fval);
	free1d(agesel);
	free1d(mat);
	free1d(wt);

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
void TierThree_CC(MSEBoxModel *bm, int species, int year, double *propcatch, FILE *llogfp)
{
	int s, nf, a, region, i, iy, nz, ia, isum05, sumnum;
	double sumz, meanz;
	int nselage, this_nselage;
	int *propgt05;
	double *ages;
	double *numatage;
	double *z;
	double *discrate;
	double *wt;
	double *mat;
	double *agesel;

	double age, len, temp;
	int AgeSel95 = (int)(bm->RBCestimation.RBCspeciesParam[species][AgeSel95_id]);

	agesel = Util_Alloc_Init_1D_Double(FunctGroupArray[species].numCohorts, 0.0);
	mat = Util_Alloc_Init_1D_Double(FunctGroupArray[species].numCohorts, 0.0);
	wt = Util_Alloc_Init_1D_Double(FunctGroupArray[species].numCohorts, 0.0);


//	if (do_debug)
//		fprintf(llogfp,"Tier 3 catch curve calculations for %s assessment in year %d\n", FunctGroupArray[species].groupCode, year);

// This is the method Neil uses - use growth and selectivity params read in
	nselage = (int)(bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id] - bm->RBCestimation.RBCspeciesParam[species][AgeSel95_id]);
	region = 1;


//  calc Z values for fleets X years where agecomps exist, there are enough fully selected ages
//  to calculate slope and where proportion of total catch of that fleet in that year is >=.3
	nz = 0;
	numatage = Util_Alloc_Init_1D_Double(nselage, 0.0);
	ages = Util_Alloc_Init_1D_Double(nselage, 0.0);
	propgt05 = Util_Alloc_Init_1D_Double(nselage, 0.0);
	z = Util_Alloc_Init_1D_Double(bm->K_num_fisheries * 5);   // absolute max size needed

	for (iy=year-4;iy<=year;iy++){
		for (nf = 0; nf <bm->K_num_fisheries; nf++){
			if((bm->RBCestimation.RBCspeciesArray[species].AgeFltYr[1][nf][iy] > 0) && (propcatch[nf][iy] > 0.3) && (nselage > 2)) {

				//if (do_debug)
				//	fprintf(llogfp,"Assessment %s iy: %d fleet: %d\n", FunctGroupArray[species].groupCode, iy, nf);

				for (a = 0; a < nselage; a++) {
					numatage[a] = 0;
					ages[a] = 0;
					propgt05[a] = 0;
				}
				this_nselage = nselage;    //  sometimes use less ages

				// store numbers at age  - don't use values when get to a run of 3 values with < 5% total nos
				// this is to avoid having long tails in the regression
				ia = 0;
				sumnum = 0;
				for (a = AgeSel95; a <= bm->RBCestimation.RBCspeciesParam[species][Tier3_maxage_id]-1; a++){
					ia = ia + 1;
					// combine sexes
					for (s=1; s<= bm->K_num_sexes; s++){
						numatage[ia] += bm->RBCestimation.RBCspeciesArray[species].AgeComp[nf][s][iy][1][a];
					}
					// the following throws out the first nos at age if nos < nos at next age (to avoid -Z)
					//  make more comparable to doing this by eye
					if ((a==AgeSel95+1) && (numatage(1)<numatage(2)) )
					{
						ia = ia - 1;
						numatage(1) = numatage(2);
						numatage(2) = 0;
						sumnum = sumnum - numatage(1);
						this_nselage = nselage - 1;
					}
					sumnum = sumnum + numatage(ia);
					ages(ia) = a;
				}
				for (ia=1;ia<=this_nselage;ia++){
					if( (float) numatage(ia)/sumnum > 0.05)
						propgt05(ia) = 1;
				//	if (Debug) Tierfile<<setw(4)<<setprecision(0)<<ages(ia)<<
				//		                 setw(4)<<setprecision(0)<<numatage(ia)<<setw(3)<<propgt05(ia)<<endl;
				}

				ia = 1;
				do{
					ia = ia + 1;
					isum05 = propgt05(ia-1) + propgt05(ia) + propgt05(ia+1);
				}
				while (ia<=this_nselage-2 && isum05>0);  // change from ia<nselage-2 && isum05>0   14-8-08
				if (isum05==0) ia = ia - 1;   // include first value in run of <0.05
				if (ia > this_nselage-2) ia = this_nselage;  // use all selected ages if don't have run of <0.05

				if (ia > 2)
				{
					nz = nz + 1;
					z(nz) = -getSlope(ages,numatage,ia);
					//if (Debug) Tierfile<<"ia = "<<setw(3)<<ia<<"  Z = "<<setw(5)<<setprecision(2)<<z(nz)<<endl;
					// total mortality should be > natural mortality and positive
					if (z(nz) < Tier3_M || z(nz)<0) nz = nz - 1;
				}
			}
		}
	}

// average Z values over years and fleets
	sumz = 0.0;
	for (i=1;i<=nz;i++)
		sumz = sumz + z(i);
	if (nz>0)
	{
		meanz = sumz/nz;
		Fcurr =  meanz - Tier3_M ;
	}
	else
		bm->AssessFail = TRUE;

//	if (Debug) Tierfile<<"nz = "<<setw(3)<<nz<<"  mean Z ="<<setw(6)<<setprecision(2)<<meanz<<"  Fcurr = "<<
//						  setw(6)<<setprecision(2)<<Fcurr<<endl;

// calculate Freference values

// calculate weight, length, selectivity and maturity at age for females
	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
	{
		age = a+0.5;
		len = Tier3_Linf(FEMALE) * (1.0 - exp(-Tier3_k(FEMALE)*(age-Tier3_t0(FEMALE))));
		wt(a) = Tier3_a * pow(len,Tier3_b);                 // weight in kg
		if ( len > Tier3_matlen)
			mat(a) = 1.0;
		else
			mat(a) = 0.0;      // knife-edge maturity at length = matlen

		temp = (len - Tier3_S50)/(Tier3_S95 - Tier3_S50);

		agesel(a) = 1.0/(1.0 + exp(-log(19.0)*temp));
	}

	getF20_40_48(agesel, wt, mat, Tier3_M, Tier3_h);

	free1d(numatage);
	free1d(ages);
	free1d(propgt05);
	free1d(z);   // absolute max size needed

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
double getSlope(dvector &x, dvector &y, int n, FILE *llogfp)
{
	int i,ni;
	double z, sumx, sumy, sumxy, sumx2;

	sumx = sumy = sumxy = sumx2 = 0.0;

	ni = 0;       // number of non-zero obsns
	for (i=1;i<=n;i++)
	{
		if (y(i) != 0)
		{
			sumx = sumx + x(i);
			sumy = sumy + log(y(i));
			sumxy = sumxy + x(i)*log(y(i));
			sumx2 = sumx2 + x(i)*x(i);
			ni = ni + 1;
		}
	}

	z = (sumxy - sumx*sumy/ni)/(sumx2 - sumx*sumx/ni);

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
void TierThree_CCsel(MSEBoxModel *bm, int year, dmatrix &propcatch, FILE *llogfp)
{

	int s,f,a,iy,npar,iter,i,j,nF;
	double sumage,init_S95,init_S50;
	dmatrix xunit;
	dmatrix simplex;
	dvector xpar,fvals,func,scale;
	double ftol;
	double sumF, sumchi;
	double linf,kpar,t0;
	double age,len;
	dvector totnumatage(0,(FunctGroupArray[species].numCohorts-1));
	dmatrix sel(1,Nfleets,0,(FunctGroupArray[species].numCohorts-1));
	dvector wt(0,(FunctGroupArray[species].numCohorts-1));
	dvector mat(0,(FunctGroupArray[species].numCohorts-1));
	dvector agesel(0,(FunctGroupArray[species].numCohorts-1));
	dvector chi(1,Nfleets);

	Obsageprop.chaSize(1,CCsel_years,0,Tier3_(FunctGroupArray[species].numCohorts-1));
	fvals.chaSize(1,Nfleets);   // absolute max size needed
	sel.initialize();
	agesel.initialize();
	chi.initialize();

	if (Debug) Tierfile<<endl<<"Tier 3 equilibrium F calculations for assessment in year "<<
		                  setw(5)<<year<<endl;

// inputs for powell or downhill simplex
	npar = 3;
	xunit.chaSize(0,npar,0,npar);
	xpar.chaSize(0,npar);
	simplex.chaSize(1,npar+1,1,npar);
	scale.chaSize(1,npar);
	scale = 1.0;
	func.chaSize(1,npar+1);
	ftol = 1.0e-4;


// average growth parameters over sexes
	linf = 0.0;
	kpar = 0.0;
	t0 = 0.0;
	for (s=1;s<=Nsexes;s++)
	{
		linf = linf + Tier3_Linf(s);
		kpar = kpar + Tier3_k(s);
		t0 = t0 + Tier3_t0(s);
	}
	linf = linf/Nsexes;
	kpar = kpar/Nsexes;
	t0 = t0/Nsexes;

// calc initial age selectivity params from length selectivity and growth
	init_S50 = (-1.0 * log(1-Tier3_S50/linf)/kpar + t0);
	init_S95 = (-1.0 * log(1-Tier3_S95/linf)/kpar + t0);

	nF = 0;
	for (nf = 0; nf <bm->K_num_fisheries; nf++)
	{
		totnumatage.initialize();
		Obsageprop.initialize();
		Ncage = 0;
		for (iy=year-CCsel_years+1;iy<=year;iy++)
		{
			if(AgeFltYr(1,f,iy)>0 && propcatch(f,iy)>0.3)
			{
				Ncage = Ncage + 1;     // number of years of catch-at-age data for this fleet
				// store numbers at age
				sumage = 0;
				for (a=0;a<=Tier3_(FunctGroupArray[species].numCohorts-1);a++)
				{
					// calc num at age over all years used for this fleet
					totnumatage(a) = totnumatage(a) + AgeComp(f,FEMALE,iy,1,a);
					sumage = sumage + AgeComp(f,FEMALE,iy,1,a);
				}
				for (a=0;a<=Tier3_(FunctGroupArray[species].numCohorts-1);a++)
				{
					Obsageprop(Ncage,a) = AgeComp(f,FEMALE,iy,1,a)/sumage;
					if (Debug)
						Tierfile<<setw(2)<<f<<setw(5)<<iy<<setw(3)<<a<<setw(7)<<setprecision(3)<<Obsageprop(Ncage,a)<<endl;
				}
			}
		}

		if (Ncage > 0)    // only do the minimisation if have data from this fleet
		{
			// call powell to estimate, S50 and S95
			// xpar(1) = S50, xpar(2) = S95, xpar(3) = F
			//xpar(1) = init_S50;
			//xpar(2) = init_S95;
			//xpar(3) = TransformF(Tier3_F);  // transform to constrain F > 0.01
			simplex(1,1) = Transform(Tier3_F,0.01);
			simplex(1,2) = init_S95;
			simplex(1,3) = init_S50;

			xunit.initialize();
			for (i=1;i<=npar;i++)
				for (j=1;j<=npar;j++)
				{
					if (i==j) xunit(i,j) = 1.0;
					simplex(i+1,j) = simplex(1,j) + scale(j)*xunit(i,j);
				}
			for (i=1;i<=npar+1;i++)
			{
				for (j=1;j<=npar;j++)
					xpar(j) = simplex(i,j);
				func(i) = EquilF_Funk(xpar);
			}

			downhill_simplex(simplex,func,npar,ftol,EquilF_Funk,&iter);
			//powell(xpar,xunit,npar,ftol,&iter,&ss,EquilF_Funk);

			nF = nF + 1;
			fvals(nF) = UnTransform(simplex(1,1),0.01);

			if (fvals(nF) <0.05)
			{
				// restart with larger F to ensure not in local minimum
				// very brute-force method !!
				simplex(1,1) = Transform(Tier3_F+2.0,0.01);
				simplex(1,2) = init_S95;
				simplex(1,3) = init_S50;

				for (i=1;i<=npar;i++)
					for (j=1;j<=npar;j++)
					{
						simplex(i+1,j) = simplex(1,j) + scale(j)*xunit(i,j);
					}
				for (i=1;i<=npar+1;i++)
				{
					for (j=1;j<=npar;j++)
						xpar(j) = simplex(i,j);
					func(i) = EquilF_Funk(xpar);
				}
				downhill_simplex(simplex,func,npar,ftol,EquilF_Funk,&iter);
				fvals(nF) = UnTransform(simplex(1,1),0.01);
			}

			if (fvals(nF) > 7.0)
				fvals(nF) = 7.0;

			// calculate selectivity vector for this fleet
			for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
				sel(nF,a) = 1.0/(1.0 + exp(-log(19)*(a - simplex(1,3))/(simplex(1,2) - simplex(1,3))));

			for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
				if (sel(nF,a) != 0.0) chi(nF) = chi(nF) + totnumatage(a)/sel(nF,a);

			if (Debug) Tierfile<<endl<<" fleet = "<<setw(2)<<f<<
					        "  F = "<<setw(6)<<setprecision(3)<<fvals(nF)<<endl;
		}  // end - (if this fleet has data)
	}  // end (fleets)

// average F values over  fleets that have agecomp data (because each F is estimating same thing)
	sumF = 0.0;
	sumchi = 0.0;
	for (i=1;i<=nF;i++)
	{
		sumF = sumF + fvals(i);
		sumchi = sumchi + chi(i);
	}
	Fcurr = sumF/nF;

// combine selectivity vectors over fleets
	for (i=1;i<=nF;i++)
		chi(i) = chi(i)/sumchi;
	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
		for (i=1;i<=nF;i++)
			agesel(a) = agesel(a) + chi(i)*sel(i,a);


// calculate weight, length, and maturity at age for females
	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
	{
		age = a+0.5;
		len = Tier3_Linf(FEMALE) * (1.0 - exp(-Tier3_k(FEMALE)*(age-Tier3_t0(FEMALE))));
		wt(a) = Tier3_a * pow(len,Tier3_b);                 // weight in kg
		if ( len > Tier3_matlen)
			mat(a) = 1.0;
		else
			mat(a) = 0.0;      // knife-edge maturity at length = matlen
	}

// calculate Freference values
	getF20_40_48(agesel, wt, mat, Tier3_M, Tier3_h);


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

double EquilF_Funk(MSEBoxModel *bm, dvector &xpar, FILE *llogfp)
{
	int a,iy;
	dvector num,yield,exp_prop,z;
	double fmort,sumyield,sel,ss;
	double inF,inS95,inS50;

	num.chaSize(0,Tier3_(FunctGroupArray[species].numCohorts-1));
	yield.chaSize(0,Tier3_(FunctGroupArray[species].numCohorts-1));
	exp_prop.chaSize(0,Tier3_(FunctGroupArray[species].numCohorts-1));
	z.chaSize(0,Tier3_(FunctGroupArray[species].numCohorts-1));

	inF = xpar(1);
	inS95 = xpar(2);
	inS50 = xpar(3);


	fmort = UnTransform(inF,0.01);
	num(0) = 1.0;
	sumyield = 0.0;
	for (a=0;a<=Tier3_(FunctGroupArray[species].numCohorts-1);a++)
	{
		sel = 1.0/(1.0 + exp(-log(19)*(a - inS50)/(inS95 - inS50)));
		z(a) = Tier3_M + sel * fmort;
		if (a<Tier3_(FunctGroupArray[species].numCohorts-1) && a>0)
			num(a) = num(a-1) * exp(-z(a-1));
		else if (a==Tier3_(FunctGroupArray[species].numCohorts-1))
			num(a) = num(a-1) * exp(-z(a-1))/(1 - exp(-z(a-1)));  // the last z(a-1) should be z(a)
		yield(a) = num(a) * sel * fmort/z(a) * (1 - exp(-z(a)));  // will be equal anyway if fully-selected
//      catch nos a = numbers * fraction dead due to fishing * total no dead
		sumyield = sumyield + yield(a);
	}

	for (a=0;a<=Tier3_(FunctGroupArray[species].numCohorts-1);a++)
		exp_prop(a) = yield(a)/sumyield;

	ss = 0.0;
	for (iy=1;iy<=Ncage;iy++)
		for (a=0;a<=Tier3_(FunctGroupArray[species].numCohorts-1);a++)
		{
			if (Obsageprop(iy,a) != 0.0) ss = ss + Obsageprop(iy,a)* log(exp_prop(a)/Obsageprop(iy,a));
			//if (Debug) Tierfile<<setw(3)<<a<<setw(8)<<setprecision(4)<<exp_prop(a)<<
			 //                setw(8)<<setprecision(4)<<Obsageprop(iy,a)<<endl;
		}

	//if (Debug) Tierfile<<"s50 = "<<setw(6)<<setprecision(3)<<inS50<<
	//	                  " s95 = "<<setw(6)<<setprecision(3)<<inS95<<
	//					  " F = "<<setw(6)<<setprecision(4)<<fmort<<
	//					  " ss = "<<setw(8)<<setprecision(4)<<-ss<<endl;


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
double TierThree_trueF(MSEBoxModel *bm, int year, FILE *llogfp)
{
	int a;
	double fmax;
	dvector fval(0,(FunctGroupArray[species].numCohorts-1));
	dvector wt(0,(FunctGroupArray[species].numCohorts-1));
	dvector mat(0,(FunctGroupArray[species].numCohorts-1));
	dvector agesel(0,(FunctGroupArray[species].numCohorts-1));

	fmax = 0;
	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
	{
		fval(a) = -log(1.0 - Uage(1,0,FEMALE,a,year));    //harvest rate to F. Uage r=0 is combined over region and fleet
		if (fval(a) > fmax) fmax = fval(a);
	}

	//Fcurr = fmax;

	//  calculate F20, F40, F48
	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
	{
		wt(a) = MeanWtAge(1,FEMALE,a,year);
		mat(a) = Fecund(1,a,year);
		agesel(a) = fval(a)/fmax;   // this assumes that fish subject to fmax are fully-selected
		                            // but for whiting they aren't for trawl fleet so does this work ?
	}

	getF20_40_48(agesel, wt, mat, Mnat(1,1,1,1,year), Hsteep(1));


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
//******************************************************************************
void Tier3Rule(MSEBoxModel *bm, int year, double current_catch, FILE *llogfp)
{
	double p,r,mnat;

	mnat = Mnat(1,1,1,1,year);
	r = Fcurr/mnat;
	p = 1.2 + (-0.0295*r) + (0.2313*r*r) + (-1.209*r*r*r) + (1.0413*r*r*r*r) + (-0.283*r*r*r*r*r);
	if (p<0.0) p = 0.0;
	RBC = p*current_catch;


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
void newTier3Rule(MSEBoxModel *bm, int year, double current_catch, FILE *llogfp)
{
	double frbc;

	if (Fcurr>=F20)
		frbc = 0.0;
	else if (Fcurr<=F40)
		frbc = F48;
	else
		frbc = F48/(F40-F20) * (Fcurr - F20);


	Tier3_mult = (1.0-exp(-frbc))/(1.0-exp(-Fcurr));
	// maybe don't need these restrictions any more ?  2 April 2009
	if (Tier3_mult>3.0) Tier3_mult = 3.0;       // do need this one
//	if (Tier3_mult<0.25) Tier3_mult = 0.25;     // mincatch = 5% initial catch
	RBC = Tier3_mult * current_catch;


	if (Debug)
		Tierfile<<"F20 = "<<setw(8)<<setprecision(4)<<F20<<endl<<
		          "F40 = "<<setw(8)<<setprecision(4)<<F40<<endl<<
				  "F48 = "<<setw(8)<<setprecision(4)<<F48<<endl<<
				  "Fcurr = "<<setw(8)<<setprecision(4)<<Fcurr<<endl<<
		          "FRBC = "<<setw(8)<<setprecision(4)<<frbc<<endl<<
				  "RBC = "<<setw(8)<<setprecision(2)<<RBC<<endl<<
				  "current catch ="<<setw(8)<<setprecision(2)<<current_catch<<endl;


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
void getF20_40_48(MSEBoxModel *bm, dvector &agesel, dvector &wt, dvector &mat,
		double natM, double hsteep, FILE *llogfp)
{
	double alpha, beta;
	double fval,spbpr;
	int i,nfint,a;
	double spb0,spfrac,rec_phd,spbf,spbf0,rec_prog;

	alpha = (1.0 - hsteep)/(4.0*hsteep);    // this is (usual alpha)/B0
	beta = (5.0*hsteep - 1.0)/(4.0*hsteep);

	if (Debug)
	{
		Tierfile<<"Calculate F20, F40, F48"<<endl;
		Tierfile<<" steepness = "<<setw(10)<<setprecision(3)<<hsteep<<endl<<
			      "B-H stock-recruit alpha = "<<setw(10)<<setprecision(3)<<alpha<<endl<<
			      "B-H stock-recruit beta = "<<setw(10)<<setprecision(3)<<beta<<endl;
		Tierfile<<" age    F wt   F mat   F sel"<<endl;
		for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
			Tierfile<<setw(4)<<a<<setw(8)<<setprecision(3)<<wt(a)<<
			          setw(8)<<setprecision(3)<<mat(a)<<
			          setw(8)<<setprecision(3)<<agesel(a)<<endl;
//		Tierfile<<"      F     YPR   Rprog   R_Phd SPBprog SPB_Phd"<<endl;
	}


	fval = 0.0;

	nfint = (int) 1000 * Tier3_maxF;   // no of F's over which to calculate YPR

	for (i=1;i<=nfint;i++)  // f = i/1000  f goes from 0 to 2
	{
		YPR(fval,natM,&spbpr,wt,mat,agesel);

		if (i==1) spb0 = spbpr;
		spfrac = spbpr/spb0;

		rec_prog = spfrac/(alpha + beta*spfrac);
		// 2 Dec 2008  Neil says this should be rec_prog not rec_phd although not much different
		// for flathead and whiting. Used rec_phd in runs prior to 2 Dec 2008
		rec_phd = (spfrac - alpha)/(beta*spfrac);

		spbf = spbpr * rec_prog;
		//spbf = spbpr * rec_phd;

		if (i==1)
			spbf0 = spbf;

		// F20, F40 F48
		if (spbf > (spbf0*0.2)) F20 = fval;
		if (spbf > (spbf0*0.4)) F40 = fval;
		if (spbf > (spbf0*0.48)) F48 = fval;

//		if (Debug)
//			Tierfile<<setw(7)<<setprecision(3)<<fval<<setw(8)<<setprecision(3)<<yieldpr<<
//			          setw(8)<<setprecision(3)<<rec_prog<<setw(8)<<setprecision(3)<<rec_phd<<
//					  setw(8)<<setprecision(3)<<spbf_prog<<setw(8)<<setprecision(3)<<spbf_phd<<endl;
		//fval = i/(nfint/2.0);
		//fval = i/(double) nfint;
		fval = i/1000.0;
	}

	if (Debug)
			Tierfile<<"F20 = "<<setw(7)<<setprecision(3)<<F20<<endl<<
				  "F40 = "<<setw(7)<<setprecision(3)<<F40<<endl<<
				  "F48 = "<<setw(7)<<setprecision(3)<<F48<<endl;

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
void YPR(MSEBoxModel *bm, double fval, double natM, double *spbpr, dvector &wt, dvector &mat,
		dvector &sel, FILE *llogfp)
{

	int a;
	dvector num(0,(FunctGroupArray[species].numCohorts-1));
	dvector z(0,(FunctGroupArray[species].numCohorts-1));

	*spbpr = 0.0;

	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
		z(a) = natM + sel(a)*fval;

	num(0) = 1.0;

//  calculate numbers at age relative to age 0
	for (a=1;a<=(FunctGroupArray[species].numCohorts-1)-1;a++)
		num(a) = num(a-1) * exp(-z(a-1));
	// plus group
	num((FunctGroupArray[species].numCohorts-1)) = num((FunctGroupArray[species].numCohorts-1)-1) * exp(-z((FunctGroupArray[species].numCohorts-1)-1))/(1.0-exp(-z((FunctGroupArray[species].numCohorts-1))));

// YPR
	for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
		*spbpr = *spbpr + num(a) * wt(a) * mat(a);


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
void TierFour (MSEBoxModel *bm, int year, double current_catch, dvector &avprop, FILE *llogfp)
{
	int iy,f,maxfleet,ii;
	dvector xyear,ycpue;
	double  slope,  maxprop;


// which fleet has highest proportion of catch (av over last 5 years) ?
	// 17 May 2010 - should check whether CPUE exists for these years and fleets
	maxprop = avprop(1);
	maxfleet = 1;
	for (f=2;f<=Nfleets;f++)
		if (avprop(f)>maxprop)
		{
			maxprop = avprop(f);
			maxfleet = f;
		}

	xyear.chaSize(1,4);
	ycpue.chaSize(1,4);

// get slope of last 4 years Ln(CPUE)
	ii = 0;
	for (iy=year-3;iy<=year;iy++)
	{
		ii = ii+1;
		xyear(ii) = ii;
		ycpue(ii) = CPUEgen(maxfleet,1,iy);
	}
	slope = getSlope(xyear,ycpue,4);

	RBC = (1 + Tier4_alpha*slope)*current_catch;
/*
	if (Debug)
	{
		Tierfile<<"Fleet for cpue = "<<setw(3)<<maxfleet<<endl;
		for (ii=1;ii<=4;ii++)
			Tierfile<<setw(5)<<ii<<setw(9)<<setprecision(4)<<ycpue(ii)<<endl;
		Tierfile<<"Current catch = "<<setw(8)<<setprecision(2)<<current_catch<<endl<<
			      "cpue slope = "<<setw(8)<<setprecision(3)<<slope<<endl;
	}
	*/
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
void newTierFour (MSEBoxModel *bm, int year, double current_catch, dvector &avprop, FILE *llogfp)
{
	int iy,f,region,r;
	double cpuesum,maxprop,mult;

	region = 0;   // weighted sum over regions, assessment doesn't know about regions
	// which fleet has highest proportion of catch (av over last 5 years) ?
	// 22.3.2011 only do this at start of projection
	if (year==HistYrMax-1)
	{
		maxprop = 0;
		CPUEfleet = 0;
		for (nf = 0; nf <bm->K_num_fisheries; nf++)
			if (avprop(f)>maxprop)
			{
				maxprop = avprop(f);
				CPUEfleet = f;
			}
	}

	// calculate CPUE target and limit
	//if (Debug) Tierfile<<"CPUE target calcs"<<endl;
	cpuesum = 0.0;
	for (iy=Tier4_CPUEyrmin;iy<=Tier4_CPUEyrmax;iy++)
	{
		cpuesum = cpuesum + CPUEgen(CPUEfleet,region,iy);
		//if (Debug)
			//Tierfile<<setw(4)<<iy<<setw(6)<<setprecision(2)<<CPUEgen(CPUEfleet,1,iy)<<endl;
	}
	CPUEtarg = cpuesum/(Tier4_CPUEyrmax-Tier4_CPUEyrmin + 1);

	CPUElim = 0.4 * CPUEtarg;

	//CPUEmax = CPUEtarg*(1.0+Tier4_CPUEmaxmult);
	Cmax = current_catch*(1+Tier4_Cmaxmult);

	// calculate average CPUE over last m years
	//if (Debug) Tierfile<<"CPUE av calcs"<<endl;
	cpuesum = 0.0;
	for (iy=year-Tier4_m+1;iy<=year;iy++)
	{
		cpuesum = cpuesum + CPUEgen(CPUEfleet,region,iy);
		//if (Debug)
			//Tierfile<<setw(4)<<iy<<setw(6)<<setprecision(2)<<CPUEgen(CPUEfleet,1,iy)<<endl;
	}
	CPUEav = cpuesum/Tier4_m;

	// RBC
	if (CPUEav<CPUElim)
		mult = 0.0;
	else
		mult = (CPUEav-CPUElim)/(CPUEtarg-CPUElim);

	RBC = current_catch * mult;

	if (RBC > Cmax) RBC = Cmax;

	// write CPUE history for each region. region=0 is sum over regions
	if (year==HistYrMax-1)
		for (r=0;r<=Nregions;r++)
			WriteCPUE(r);


	// for log file
	Cmult = mult;
	CCcur = current_catch;

/*
	if (Debug)
		Tierfile<<setw(4)<<year<<setw(4)<<CPUEfleet<<
			     setw(7)<<setprecision(2)<<CPUElim<<setw(7)<<setprecision(2)<<CPUEtarg<<
				 setw(8)<<setprecision(1)<<Cmax<<setw(7)<<setprecision(2)<<CPUEav<<
				 setw(7)<<setprecision(2)<<mult<<setw(9)<<setprecision(2)<<current_catch<<
				 setw(9)<<setprecision(2)<<RBC<<endl;
*/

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
//******************************************************************************

void WriteCPUE(MSEBoxModel *bm, int region, FILE *llogfp)
{
	int iy;

	for (iy=Tier4_CPUEyrmin;iy<=HistYrMax;iy++)
		HistCPUEfile[region]<<setw(7)<<region<<setw(5)<<iy<<setw(7)<<setprecision(2)<<CPUEgen(CPUEfleet,region,iy)<<
			          setw(5)<<CPUEfleet<<setw(7)<<setprecision(2)<<CPUEtarg<<endl;
}


//******************************************************************************
//
// Name:  TierFive_SP
//      TierFive_SP:      do a tier 5 assessment - surplus production model - and get RBC for next year
// Description: do a tier 5 assessment - surplus production model
//              and get RBC for next year
//
//
// called by : DoAssessment
// calls :
// created  : Apr 2010 Sally
//
//******************************************************************************
void TierFive_SP(MSEBoxModel *bm, int year, FILE *llogfp)
{
	int i,j,npar,iter,iy,f,sumregion,minyr;
	BOOL ok;
	dmatrix xunit;
	dmatrix simplex;
	dvector xpar,func,scale;
	double ftol;
	double bstart,k,r,current_depletion,ftarg;
	double discy,catchy,funcy;

	sumregion = 0;
	CurrentYear = year;
// inputs for downhill simplex
// parameters are Bstart, K, r


	npar = 3;
	xunit.chaSize(0,npar,0,npar);
	xpar.chaSize(0,npar);
	simplex.chaSize(1,npar+1,1,npar);
	scale.chaSize(1,npar);
	scale(1) = 1000;
	scale(2) = 1000;
	scale(3) = 0.1;
	func.chaSize(1,npar+1);
	ftol = 1.0e-4;

// get total removals if first year of this simulation
// same within simulation, but can be different between sims because DiscData is generated
	if (CurrentYear==HistYrMax-1)
		minyr = HistYrMin;
	else
		minyr = CurrentYear+1;
	for (iy=minyr;iy<=CurrentYear+1;iy++)
	{
		// get total removals for this year
		catchy = 0;
		discy = 0;
		for (nf = 0; nf <bm->K_num_fisheries; nf++)
		{
			if (DiscType==1)      // discard data is biomass
				discy = discy + DiscData(f,iy);
			else if (DiscType==2)  // discard data is rate
				discy = discy + DiscData(f,iy)*Catches(f,sumregion,iy)/(1-DiscData(f,iy));
			catchy = catchy + Catches(f,sumregion,iy);
		}
		T5_removal(iy) = discy + catchy;
		if (Debug ) Debugfile<<setw(4)<<iy<<setw(10)<<setprecision(1)<<T5_removal(iy)<<
					setw(8)<<setprecision(3)<<CPUEgen(Tier5_flt,Tier5_reg,iy)<<endl;
	}

// set up initial values of parameters
	simplex(1,1) = Tier5_Bstart(1);
	//simplex(1,2) = Tier5_K;
	simplex(1,2) = Tier5_Bstart(1);
	simplex(1,3) = Transform(Tier5_r(1),0.0);     // transform to constrain r > 0
	xunit.initialize();
	for (i=1;i<=npar;i++)
		for (j=1;j<=npar;j++)
		{
			if (i==j) xunit(i,j) = 1.0;
			simplex(i+1,j) = simplex(1,j) + scale(j)*xunit(i,j);
		}
	for (i=1;i<=npar+1;i++)
	{
		for (j=1;j<=npar;j++)
			xpar(j) = simplex(i,j);
		func(i) = SurplusProduction(xpar);
	}


// call simplex to estimate Bstart, K, r
	downhill_simplex(simplex,func,npar,ftol,SurplusProduction,&iter,&ok);

	bstart = simplex(1,1);
	//k = simplex(1,2);
	k = simplex(1,1);
	r = UnTransform(simplex(1,3),0.0);

	xpar(1) = simplex(1,1);
	xpar(2) = simplex(1,1);
	xpar(3) = simplex(1,3);
	funcy = SurplusProduction(xpar);

	if (!ok || r<=Tier5_r(2) || r>=Tier5_r(3) || bstart<=Tier5_Bstart(2) || bstart>= Tier5_Bstart(3))
	{
		bm->AssessFail = TRUE;
	}

	current_depletion = BcurrSP/k;

	// calculate F20, F40 and F48
	get_T5_F20_40_48(bstart,k,r);

	// now apply the 20:35:48 harvest control rule
	if (current_depletion<0.2)
		ftarg = 0.0;
	else if (current_depletion<0.35)
		ftarg = F40*(current_depletion/0.2 -1.0);
	else
		ftarg = F48;

	// now calculate RBC
	RBC = BcurrSP * (1-exp(-ftarg));

//	if (Debug)  header written in ReadAssessSpecs
		Tierfile<<setw(3)<<Sim<<setw(6)<<year<<setw(6)<<year+2<<
		          setw(10)<<setprecision(2)<<bstart<<
		          setw(10)<<setprecision(2)<<k<<
				  setw(7)<<setprecision(4)<<r<<
				  setw(8)<<setprecision(2)<<current_depletion<<
				  setw(8)<<setprecision(3)<<F48<<
			      setw(8)<<setprecision(3)<<F40<<
			      setw(8)<<setprecision(3)<<F20<<
				  setw(8)<<setprecision(3)<<ftarg<<
				  setw(10)<<setprecision(2)<<BcurrSP<<
		          setw(10)<<setprecision(2)<<RBC<<endl;

}
//******************************************************************************
//
// Name:  SurplusProduction
//      SurplusProduction: the objective function for the Surplus production model
// Description: the objective function for the Surplus production model
//  can go to start of Currentyear+1 becuase know catch in Currentyear
//
//  xpar(1) = Bstart, xpar(2) = K, xpar(3) = r
//
// called by : powell or downhill_simplex from TierFive_SP
// calls :
// created: April 2010  Sally
//
//******************************************************************************
double SurplusProduction(MSEBoxModel *bm, dvector &xpar, FILE *llogfp)
{
	int iy,sumregion,nq;
	double in_Bstart, in_K, in_r;
	double bt,q,sigma,diff2,expect_cpue,sumq,ll;
	dvector remy, expectB, expectq;

	remy.chaSize(HistYrMin,CurrentYear+1);
	expectB.chaSize(HistYrMin,CurrentYear+2);
	expectq.chaSize(HistYrMin,CurrentYear+1);

	sumregion = 0;     // index for sum of catches over regions
	nq = 0;
	sumq = 0.0;
	sigma = 0.0;

	in_Bstart = xpar(1);
	//in_K = xpar(2);
	in_K = xpar(1);
	in_r = UnTransform(xpar(3),0);

//	if (Debug)
//	{
//		Debugfile<<"In Surplus Production"<<endl<<"Bstart = "<<setprecision(1)<<setw(8)<<in_Bstart<<endl<<
//			        "K = "<<setprecision(1)<<setw(8)<<in_K<<endl<<
//					"r = "<<setprecision(1)<<setw(8)<<in_r<<endl;
//		Debugfile<<" Year   catch      CPUE   expectB  expectCP   expectq"<<endl;
//	}

	// can only do this to CurrentYear because only have CPUE up to this year
	for (iy=HistYrMin;iy<=CurrentYear;iy++)
	{
		if (iy==HistYrMin)
			expectB(iy) = in_Bstart;
		else
		{
			bt = expectB(iy-1);
			expectB(iy) = bt + bt * in_r/Tier5_p * (1.0-exp(Tier5_p*log(bt/in_K))) - T5_removal(iy-1);
			//Debugfile<<" iy="<<setw(5)<<iy<<" bt = "<<setprecision(1)<<setw(10)<<bt<<
			//	" in_K ="<<setprecision(1)<<setw(10)<<in_K<<
            //   " in_r="<<setprecision(3)<<setw(8)<<in_r<<
			//   " Tier5_p="<<setprecision(3)<<setw(8)<<Tier5_p<<
			//   " T5_removal="<<setw(10)<<setprecision(1)<<T5_removal(iy-1)<<
			//   " expectB = "<<setprecision(1)<<setw(10)<<expectB(iy)<<endl;
			if (expectB(iy)<75.0) expectB(iy) = 75.0;
		}
		// if there is a cpue for this year
		if (CPUEyears(Tier5_flt,Tier5_reg,iy)==1)
		{
			expectq(iy) = log(CPUEgen(Tier5_flt,Tier5_reg,iy)/expectB(iy));
			sumq = sumq + expectq(iy);
			nq = nq + 1;
		}
	}

	// now calculate average of all the ln(cpue/B) and exponentiate to get q est
	q = exp(sumq/nq);

	// then can loop over years again and calc expected cpue , compare to obs cpue, calc ll
	for (iy=HistYrMin;iy<=CurrentYear;iy++)
	{
		if (CPUEyears(Tier5_flt,Tier5_reg,iy)==1)
		{
			expect_cpue = q*expectB(iy);
			diff2 = (log(CPUEgen(Tier5_flt,Tier5_reg,iy))-log(expect_cpue))*(log(CPUEgen(Tier5_flt,Tier5_reg,iy))-log(expect_cpue));
			sigma = sigma + diff2;
			//if (Debug )
				//Debugfile<<setw(5)<<iy<<
						//setprecision(1)<<setw(10)<<in_Bstart<<
					    //setprecision(1)<<setw(10)<<in_K<<
						//setprecision(3)<<setw(8)<<in_r<<
						//setw(8)<<setprecision(1)<<T5_removal(iy)<<
						//setw(10)<<setprecision(3)<<CPUEgen(Tier5_flt,Tier5_reg,iy)<<
						//setw(10)<<setprecision(1)<<expectB(iy)<<
						//setw(10)<<setprecision(3)<<expect_cpue<<
			            //setw(10)<<setprecision(4)<<expectq(iy)<<endl;
		}
	}

	sigma = sqrt(sigma/nq);


	ll = log(sigma);     // ignore constants and multipliers in ll

	// project biomass to start of year+2 (because know catch in year+1 (year of assessment)
	for (iy=CurrentYear+1;iy<=CurrentYear+2;iy++)
	{
		bt = expectB(iy-1);
		expectB(iy) = bt + bt * in_r/Tier5_p * (1.0-exp(Tier5_p*log(bt/in_K))) - T5_removal(iy-1);
		if (expectB(iy)<75.0) expectB(iy) = 75.0;
	}

	// BcurrSP is biomass at start of CurrentYear+2  (CurrentYear is last year of data, but do have catch for CurrentYear+1)
	BcurrSP = expectB(CurrentYear+2);    // save in global for use when solution found

//	if (Debug)
//		Debugfile<<" q = "<<setw(10)<<setprecision(6)<<q<<endl<<
//				   " sigma = "<<setw(10)<<setprecision(4)<<sigma<<endl<<
//				   " ll = "<<setw(10)<<setprecision(4)<<ll<<endl;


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
void get_T5_F20_40_48(MSEBoxModel *bm, double bstart, double k, double r, FILE *llogfp)
{
	double fval,bt,longterm_dep;
	int i,iy,nfint;
	dvector biomass(0,1000);

	F20 = 0.0;
	biomass(0) = bstart;

	nfint = (int) 1000 * Tier3_maxF;   // max no of F's over which to calculate YPR
	i = 0;

// loop over Fs until find F40 or get to max F
	do
	{
		i = i + 1;
		fval = i/1000.0;
		iy = 0;
		// project the population with this F until it stabilises
		do
		{
			iy = iy+1;
			bt = biomass(iy-1);
			biomass(iy) = bt + bt * r/Tier5_p * (1.0-exp(Tier5_p*log(bt/k))) - bt*(1.0-exp(-fval));
		}  while (abs(biomass(iy)-biomass(iy-1)) > 1.0 && iy<1000);


		longterm_dep = biomass(iy)/k;
		if (longterm_dep >= 0.48) F48 = fval;
		if (longterm_dep >= 0.40) F40 = fval;
		//if (longterm_dep >= 0.20) F20 = fval;

	}  while (longterm_dep>=0.40  && i<nfint);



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
void TierFive_AvLen(MSEBoxModel *bm, int year, FILE *llogfp)
{
	int i,it,l, nolen, fleet;
	double avlen,totlen,len,avlen1;


	it = 1;     // retained
	avlen = 0.0;
	nolen = totlen = 0;

	if (Species=="flat09" && Tier5_flt==0)  // average over fleets 2 & 3
		fleet = 2;
	else
		fleet = Tier5_flt;


// calculate female avlen (above given length) of chosen fleet if have data
	if (LengthFltYr(it,fleet,year) > 0)
	{
		for (l=1;l<=Nlen;l++)
		{
			len = LoLenBin(l)+Lbin/2.0;
			totlen = totlen + LenComp(fleet,FEMALE,year,it,l);
			//len = LoLenBin(l);
			if (len>=Tier5_length)
			{
				avlen = avlen + LenComp(fleet,FEMALE,year,it,l)*len;
				nolen = nolen +  LenComp(fleet,FEMALE,year,it,l);
				//if (Debug)
				//	Tierfile<<setw(3)<<Tier5_flt<<setw(5)<<setprecision(1)<<len<<
					         // setw(8)<<setprecision(1)<<avlen<<setw(5)<<nolen<<
					         // setw(5)<<LenComp(Tier5_flt,FEMALE,year,it,l)<<endl;
			}
		}
		if (nolen>0.00001)
			avlen = avlen/nolen;
		else
			avlen = 0.0;
	}
	else
	{
		cout<<"No length data for the chosen fleet"<<endl;
		exit(0);
	}

//  for flathead average lengths of both fleets since they catch about the same

	if (Species=="flat09" && Tier5_flt==0)
	{
		nolen = 0;
		avlen1 = 0.0;
		for (l=1;l<=Nlen;l++)
		{
			len = LenBin(l)+Lbin/2.0;
			if (len>=Tier5_length)
			{
				avlen1 = avlen1 + LenComp(fleet+1,FEMALE,year,it,l)*len;
				nolen = nolen +  LenComp(fleet+1,FEMALE,year,it,l);
				//if (Debug)
					//Tierfile<<setw(3)<<fleet+1<<setw(5)<<setprecision(1)<<len<<
					          //setw(8)<<setprecision(1)<<avlen1<<setw(5)<<nolen<<
					          //setw(5)<<LenComp(fleett+1,FEMALE,year,it,l)<<endl;
			}
		}
		avlen1 = avlen1/nolen;
		avlen = (avlen + avlen1)/2.0;
	}


// find the F that corresponds to this avlen
	i = 1;
	do
	{
		i = i+1;
	}
	while (avlen < T5_Avlen_atF(i) && i<Nfint);

	Avlen = avlen;
	Fcurr = T5_Fval(i-1);
	PropAvlen = nolen/totlen;    // proportion of catch > reference length

	//if (Debug)
		//Tierfile<<setw(5)<<year<<setw(8)<<setprecision(3)<<avlen<<setw(8)<<setprecision(3)<<Fcurr<<endl;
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
void Evaluation(MSEBoxModel *bm, int sim, int year, FILE *llogfp)
{
	int  r;
	time_t nowtime;
	string actualtime;
	double sb0;


	nowtime=time(NULL);
	actualtime = ctime(&nowtime);


	for (r=0;r<=Nregions;r++)
		WriteResults(r,sim,year);

	if (Regime_year>0)
		sb0 = SBioZero_shift[species][1][0];
	else
		sb0 = SBioZero[species][1][0];

	if (Tier == 1)
	{
		Logfile<<actualtime.SubStr(11,8)<<setw(4)<<sim<<setw(5)<<year<<setw(14)<<setprecision(4)<<MaxConvergCrit<<
		      setw(9)<<setprecision(1)<<sb0<<setw(9)<<setprecision(1)<<EstB0<<
		      setw(9)<<setprecision(1)<<SpawnBio(1,0,year)<<setw(9)<<setprecision(1)<<EstBcurr<<
			  setw(7)<<setprecision(3)<<SpawnBio(1,0,year)/sb0<<setw(7)<<setprecision(3)<<EstDepletion<<
		      setw(15)<<SaveIseedx<<setw(15)<<SaveIseedz<<endl;
	}

	else if (Tier == 3 )
	{
		Logfile<<actualtime.SubStr(11,8)<<setw(5)<<sim<<setw(6)<<year<<setw(7)<<setprecision(4)<<F20<<
			      setw(7)<<setprecision(4)<<F40<<setw(7)<<setprecision(4)<<F48<<setw(7)<<setprecision(4)<<Fcurr<<
			    	setw(7)<<setprecision(4)<<Tier3_mult<<
			     setw(7)<<MinCyr<<setw(7)<<MaxCyr<<endl;
	}
	else if (Tier==4)
	{
		Logfile<<actualtime.SubStr(11,8)<<setw(5)<<sim<<setw(6)<<year<<setw(4)<<CPUEfleet<<
			     setw(7)<<setprecision(2)<<CPUElim<<setw(7)<<setprecision(2)<<CPUEtarg<<
				 setw(9)<<setprecision(2)<<Cmax<<setw(7)<<setprecision(2)<<CPUEav<<
				 setw(7)<<setprecision(2)<<Cmult<<setw(9)<<setprecision(2)<<CCcur<<
				 setw(9)<<setprecision(2)<<RBC<<endl;
		for (r=0;r<=Nregions;r++)
			HistCPUEfile[r]<<setw(7)<<r<<setw(5)<<year<<setw(7)<<setprecision(2)<<CPUEgen(CPUEfleet,r,year)<<
			          setw(5)<<CPUEfleet<<setw(7)<<setprecision(2)<<CPUEtarg<<endl;
	}
	else if (Tier==5 && Tier5_type==2) //**********************************
	{
		Logfile<<actualtime.SubStr(11,8)<<setw(5)<<sim<<setw(6)<<year<<setw(7)<<setprecision(4)<<F20<<
			      setw(7)<<setprecision(4)<<F40<<setw(7)<<setprecision(4)<<F48<<setw(7)<<setprecision(2)<<Avlen<<
				  setw(7)<<setprecision(2)<<PropAvlen<<setw(7)<<setprecision(4)<<Fcurr<<
				  setw(7)<<setprecision(4)<<True_F<<
			      setw(7)<<setprecision(4)<<Tier3_mult<<
			      setw(7)<<MinCyr<<setw(7)<<MaxCyr<<endl;
		if (Debug && year==MaxYr)
		{
			//Tierfile<<endl<<"sim "<<setw(4)<<sim+1<<endl;
			Histfile<<endl<<"sim "<<setw(4)<<sim+1<<endl;
		}
	}

// calculate female avlen (above given length) to compare true avlen with sampled avlen (in absence of fishing)
/*
	double avlenp,avlens,len;
	int it,l,nolenp,nolens,s,j,a,r;
	dvector lenprops;

	lenprops.chaSize(1,Nlen);

	s = FEMALE;
	r = 1;
	f = 1;       // all fleets should be same since not applying selectivity
	it = 1;      // ret whole disc - this shouldn't matter since getting pop lens
	avlenp= avlens  = 0.0;
	nolenp = nolens = 0;

	for (l=1;l<=Nlen;l++)
	{
		lenprops(l) = 0.0;
		for (j=1;j<=Nstocks;j++)
			for (a=0;a<=(FunctGroupArray[species].numCohorts-1);a++)
			{
				lenprops(l) = lenprops(l) + FracLen(j,s,a,year,l)*Num(j,r,s,a,year)*exp(-0.5*Mnat(j,r,s,a,year));
			}
		lenprops(l) = lenprops(l) * SelLen(f,l,year) * LenRetain(f,l,year);

	}

	for (l=1;l<=Nlen;l++)
	{
		len = LenBin(l)+Lbin/2.0;
		//len = LenBin(l);

		if (len>=Tier5_length)
			{
				avlenp = avlenp + lenprops(l)*len;
				nolenp = nolenp +  lenprops(l);
				avlens = avlens + LenComp(f,s,year,it,l)*len;
				nolens = nolens +  LenComp(f,s,year,it,l);

				//if (Debug)
					//Tierfile<<setw(3)<<Tier5_flt<<setw(5)<<setprecision(1)<<len<<
					          //setw(8)<<setprecision(1)<<avlen<<setw(5)<<nolen<<
					          //setw(5)<<LenComp(Tier5_flt,FEMALE,year,it,l)<<endl;
			}
	}

	avlenp = avlenp/nolenp;
	avlens = avlens/nolens;

	//if (Debug)
	//Tierfile<<setw(5)<<year<<"  pop avlen = "<<setw(8)<<setprecision(3)<<avlenp<<
	//          "  sample avlen = "<<setw(8)<<setprecision(3)<<avlens<<endl;


	Tierfile<<setw(3)<<sim<<setw(5)<<year<<
			  setw(6)<<setprecision(3)<<SpawnBio(1,0,year)/SBioZero(1)<<
			  setw(9)<<setprecision(1)<<RBC<<
			  setw(8)<<setprecision(3)<<avlenp<<
	          setw(8)<<setprecision(3)<<avlens<<endl;
*/
}

//******************************************************************************
//
// Name:  WriteResults
    //      WriteResults:     write results by region for later evaluation
// Description: write results by region for later evaluation
//
//
// called by : Evaluation
// calls :
// created  : Nov 2010 Sally
//
//******************************************************************************

void WriteResults(MSEBoxModel *bm, int region, int sim, int year, FILE *llogfp)
{
	int f,r;
	double sb0;


	if (Regime_year>0)
		sb0 = SBioZero_shift[species][1][region];
	else
		sb0 = SBioZero[species][1][region];


    // where region subscript = 0, the value is summed over regions
	Evalfile[region]<<setw(3)<<sim<<setw(5)<<year<<
		      setw(9)<<setprecision(1)<<sb0<<
		      setw(9)<<setprecision(1)<<SpawnBio(1,region,year)<<
			  setw(6)<<setprecision(3)<<SpawnBio(1,region,year)/sb0<<
			  setw(5)<<AssessFail<<
			  setw(9)<<setprecision(1)<<RBC<<
			  setw(9)<<setprecision(1)<<TACdisc<<
			  setw(9)<<setprecision(1)<<TACpost<<
			  setw(9)<<setprecision(1)<<TAC;

	for (nf = 0; nf <bm->K_num_fisheries; nf++)
		Evalfile[region]<<setw(8)<<setprecision(1)<<Catches(f,region,year);

	for (nf = 0; nf <bm->K_num_fisheries; nf++)
		Evalfile[region]<<setw(8)<<setprecision(1)<<Discard(f,region,year);

	//if (Tier ==3) Evalfile[region]<<setw(9)<<setprecision(3)<<True_F/True_F48;

	Evalfile[region]<<endl;

}










