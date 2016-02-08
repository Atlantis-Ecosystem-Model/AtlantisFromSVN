/**
 \file
 \brief C file for vertebrate subroutines for south east ecological model
 \ingroup atecology

 File:	atvertprocesses.c
 Author:	Beth Fulton
 Created:	21/9/2004
 Purpose:	C file for vertebrate subroutines for south east ecological model
 Revisions: 8/8/2004 Created mseecomvert.c from the seecomvert.c file

 17/8/2004 Generalised and updated to reflect parameters now
 in bm->SP_prms and counters (e.g. bm->K_num_vert_sp) now
 in MSEBoxModel structure

 21/9/2004 Created atvertprocesses.c from mseecomvert.c. And renamed
 FSL, FSO, FSF, FST and FSG to generic names so apply to
 other models/generic case.
 FSL -> FDC  (Ling -> Demersal_DC_Fish)
 FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 FSF -> FDB  (Flathead -> Demersal_B_Fish)
 FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 FSG -> SHB  (Gummy_Shark -> Shark_B)

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers. Also added Ricker reproduction equation
 and replaced Beverton-Holt reproduction case with more
 conventional representation.

 15/10/2004 Added BML and BFF.

 19/10/2004 Added Prawns

 24/10/2004 Added soft sediments

 26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG

 27/10/2004 Added cohort distribution per age class (VERTpopratio)

 2/11/2004 Added standard Beverton Holt stock-recruitment curve

 7/12/2004 Added initialisation of RC and DEN entries in shiftVERT
 in Vert_Reproduction()

 25/3/2005 Added code so groups with age class < 1yr long don't get
 anomalously jagged growth curves (for record keeping purposes
 store last valid entry until new age class sweeps through that
 age record)

 7/4/2005 In Vertebrate_Reproduction() changed shiftVERT[] of youngest
 age class from 0 to a formula matching the shift for other age
 classes. Zero only works in the age classes are annual or less, if
 they span multiple years then the original formulation was acting like
 MASSIVE juvenile mortality

 1/9/2005 Added multiple stock structure (horizontal and vertical)

 2/9/2005 Moved KDENR to array to accomodate recruitment to multiple stocks

 22/9/2005 Added linear pupping (and calving) recruitment option for vertebrates

 25/9/2005 Added environmental forcing (from times series) option to vertebrate
 reproduction routine

 10/10/2005 Corrected typos to do with external reproduction code

 8/12/2005 Fixed error with "cohort within age class" aging. Basically
 the original version was updating after every layer so later layers
 were smooshed if earlier layers had no individuals in them (i.e.
 if strong depth stratification and strongly demersal). The fix was to
 add Update_Age_Distrib() and Update_RecAge_Distrib() so that the
 cohort distributions were recalculated at correct spatial scale.
 Also put in check so lowest age classes of single cohort
 year classes weren't emptied (as no recruits meant empty cohort meant
 a zero that then flowed through all cohorts). Lastly needed to add
 array so that cohort aging up to mature age classes is actually shifted
 in the Updated_Aged_Cohorts() (just before movement code is called).
 This was because in species with strong juvenile-adult splits that
 cohort was bing lost which then carried on in a ripple effect through
 the rest of the stock eventually. Use recruitRange and recruitRangeFlat
 to see steady transference of individuals to older age classes (this
 does dilute absolute strength of very high cohorts (year classes),
 but is justifiable given that the code is following the average size
 of the entire age phase/class and there can be a large variation in size
 across individuals of the same age.

 24/2/2006 Added code to Ecology_Update_Vertebrate_Cohorts() and Vertebrate_Reproduction()
 and agingMIG array to better handle aging when only part of the population
 is within the model domain (previous code only dealt with when both juveniles
 and adults were both outside or both inside the model domain at time of aging).

 11/4/2006 Corrected aging problem (shiftVERTON trigger mis-set so had been
 adding newly aged into next age, but not taking them away from the current
 age). Created Prepare_Age_Distrib() to handle distribution calculations
 ahead of time (because when the entire age class ages up there is nothing
 left to do the distributional calculations with!). Had to add AGEnewden and
 AGE_stock_struct_prop to allow for this information to be carried through
 until needed (probably could have overloaded newden and init_stock_struct_prop,
 but chose not to incase timing of events is rewritten in future and movement,
 which also uses newden etc happens between Prepare_age_Distrib() and
 Ecology_Update_Vertebrate_Cohorts().

 28/8/2006 Added recSTOCK array so that can have stock specific reproduction
 parameters.

 23/8/2007 Modified the plankton based recruitment equation from
 VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * PP_sp * (CHLa / ref_chl)
 to
 VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * PP_sp * bm->cell_vol * (CHLa / ref_chl)
 so the units of PP_sp are clearer (larvae support per unit chl)

 23/05/2008 Bec Gorton
 Using setInitalVertVectors(bm, Pool); in atbiolUtil to set the initial value of
 VERTinfo instead of setting the values for each functional group.

 26-05-2008 Bec Gorton
 Changed all references from bm->VERTind to the tracer arrays associated with
 each functional group.

 18/07/2008 Bec Gorton
 Changing the code within and called by Box_Bio_Process to use the temporary data
 stores in the EcologyModule instead of Pool and NetFLUX.

 20-01-2009 Bec Gorton
 Changed the DIET_check array to store habitat level information. This
 array is now in the atEcologyStruct and its contents are output to
 a seperate file called DietCheck.txt if the flagdietcheck flag is TRUE.

 21-01-2009 Bec Gorton
 Got rid of the jmQ_T15_id, jmL_T15_id and jmL_id and jmQ_id species parameters.
 These values are now stored in the juv_id slot in the cohortSpeciesParams array.

 03-02-2009 Bec Gorton
 Added additional debugging messages in Vert_Mortality.

 19-03-2009 Bec Gorton
 Changed the definition of the Do_Vertebrate_Living function to no longer
 expect the biomass of BO, BD, BC and MBsed - these were nor used anymore.

 10-06-2009 Bec Gorton
 Added some new debugging code to print out the spawning information for the
 which_check species if debugging is activated.

 10-06-2009 Bec Gorton
 Added the SEAGRASS invertebrate type.

 05-11-2009 Bec Gorton
 Trunk Merge 4064 - Changed the Vertebrate_Reproduction function to use the species specific
 value calculated in Parameter_Q10 instead of the general temp_influence.

 05-11-2009 Bec Gorton
 Trunk Merge 1126 - Added minimum size of reproduction for vertebrates

 14-12-2009 Bec Gorton
 Trunk merge 1425 - Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.

 02-02-2010 Bec Gorton
 Changed Do_Vertebrate_Living to return the total numbers instead of storing in totVert.

 01-03-2010 Bec Gorton
 Added code for vertebrate larval dispersion.

 04-05-2010 Bec Gorton
 Changed the Vertebrate_Assess_Enviro function to use the new Util_Get_Accumulative_Change_Scale to calculate the habitat
 scaling value for each habitat type. This could potentially change output as more than one scaling event can take
 place at any time.

 10-05-2010 Bec Gorton
 Got rid of the Ecology_Get_Species_LMort function. These calculation are now done in ParameterQ10.

 26-03-2011 Beth Fulton
 Added species specific starvation coefficients - mStarve

 13-07-2011 Beth Fulton
 Fixed a bug where there was an assignment of a value to current_layer rather than a test against the value of
 current_layer (i.e. used = instead of == on line 2098 in the vertebrate aging stuff)

 17-04-2013 Bec Gorton
 ATL-346 - Added support of tracking P:N:C ratios in groups.

 ***************************************************************************************

 Table 1. Summary of Model State Variables.

 Description	Symbol					Units
 ------------------              ------------
 Large phytoplankton				PL	mg N m-3
 Small phytoplankton	(pico)		PS	mg N m-3
 Dinoflagellates					DF	mg N m-3
 Seagrass						SG	mg N m-2
 Macroalgae						MA	mg N m-2
 Microphytobenthos				MB	mg N m-2
 Small planktivorous fish        FPS special
 Large planktivorous fish        FPL special
 Other planktivorous fish        FPO special
 Deep piscivorous fish           FVD special
 Vulnerable piscivorous fish     FVV special
 Shallow piscivorous fish        FVS special
 Other piscivorous fish          FVB special
 Large piscivorous fish (tuna)   FVT special
 Other tuna                      FVO special
 Migratory mesopelagics fish     FMM special
 Non-migratory mesopelagics fish FMN special
 Benthopelagics                  FBP special
 Herbivorous demersal fish       FDE special
 Shallow demersal fish           FDS special
 Other shallow demersal fish     FDB special
 Deep demersal fish              FDD special
 Other deep demersal fish        FDC special
 Longlived deep demersal fish    FDO special
 Flat deep demersal fish         FDF special
 Protected demersal fish         FDP special
 Miscellaneous demersal fish     FDM special
 Demersal sharks                 SHD special
 Dogfish                         SHC special
 Other demersal sharks           SHB special
 Pelagic sharks                  SHP special
 Reef sharks                     SHR special
 Skates and rays                 SSK special
 Seabirds                        SB  special
 Penguins                        SP  special
 Reptiles						REP special
 Pinnipeds                       PIN special
 Baleen whales                   WHB special
 Small toothed whales            WHS special
 Toothed whales                  WHT special
 Dugongs                         WDG special
 Prawns                          PWN mg N m-3
 Cephalopods                     CEP mg N m-3
 Gelatinous zooplankton			ZG	mg N m-3
 Large carnivorous zooplankton	ZL	mg N m-3
 Mesozooplankton					ZM	mg N m-3
 Small zooplankton				ZS	mg N m-3
 Pelagic associated bacteria		PB	mg N m-2
 Sedimentary bacteria			BB	mg N m-2
 Meiobenthos						BO	mg N m-2
 Deposit feeders					BD	mg N m-2
 Benthic infaunal carnivores		BC	mg N m-2
 Benthic grazers					BG	mg N m-2
 Benthic filter feeders shallow	BFS	mg N m-2
 Benthic filter feeders deep		BFD	mg N m-2
 Other benthic filter feeders	BFF	mg N m-2
 Macrozoobenthos	shallow			BMS	mg N m-2
 Macrozoobenthos	deep			BMD	mg N m-2
 Megazoobenthos      			BML	mg N m-2
 Labile detritus					DL	mg N m-3
 Refractory detritus				DR	mg N m-3
 Carrion							DC	mg N m-3
 Dissolved organic nitrogen		DON	mg N m-3
 Ammonia							NH	mg N m-3
 Nitrate							NO	mg N m-3
 Dissolved silica				Si	mg Si m-3
 Biogenic silica					DSi	mg Si m-3
 Dissolved oxygen				O2	mg O m-3
 Light							IRR	W m-2

 Those marked with a + also have Si pool too.
 Those marked special have three pools, a sructural N (mg N individual-1),
 reserve N (mg N individual-1) and numbers (per box)
 *************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"

static void Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp);
static void Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp);
static int Get_Cohort_Stage(MSEBoxModel *bm, int guildcase, int cohort);
static void Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, double SN, double RN, double *vl, double *ht);
static void Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double *availcatch, double ***SP, FILE *llogfp);
static void Partition_Grazed_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double availcatch, double grazedcatch, double ***SP, FILE *llogfp);
static void Fish_Respiration(MSEBoxModel *bm, int guildcase, double SN, double RN, double Dens, double *respire);
static void Partition_Weight(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp);
static void Vert_Mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens, double Wgt, double *mort, double *waste, FILE *llogfp);
static void Print_Diagnostic_Grazing(MSEBoxModel *bm, FILE *llogfp, int guildcase, double **spGRAZEinfo);
static void Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp);
static void Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp);

static void
		Vertebrate_Activities(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, FILE *llogfp, int guildcase, double SC, double RC, double NUMS, int predcase,
				int chrt, double E1_sp, double E2_sp, double E3_sp, double E4_sp, double PB_scale, double BB_scale, double **spPREYinfo, double **spGRAZEinfo,
				double ***spSPinfo, double *Growth, double *GrazeLive, double *FRCsp, double *Tot_sp, double *Mort, double *ReleaseNH, double *ProdnDL,
				double *ProdnDR);

/**
 *	\brief Vertebrate reproductive subroutines
 *
 *	@returns The amount (C) spawned by an individual
 */
double Ecology_Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp) {
	double WforS, Wgt, Spwn, Wgtcheck;

	WforS = (1.0 + X_RS) * SN;
	Wgt = SN + RN;
	Spwn = FSP_SP * WforS - KSPA_SP;
	Wgtcheck = FSPB_SP * RN;
	if (Wgt < WforS)
		Spwn = Spwn - (WforS - Wgt);
	if (Spwn < 0.0)
		Spwn = 0.0;
	if (Wgtcheck > RN) {
		/* This was adopted from ERSEM way back when, it should never actually happen
		 as FSPB_SP <= 1 (or should be at any rate!!!!) */
		if (FSPB_SP != 0)
			Spwn = RN / FSPB_SP;
		else
			Spwn = RN;
	}

	return (Spwn);
}

/**
 *	\brief Routine to handle aging (and subsequent distribution of individuals into new age class
 *	- do this before movement so matches existing distribution with no discontinuities.
 *
 */
void Ecology_Update_Vertebrate_Cohorts(MSEBoxModel *bm, FILE *llogfp) {
	int ij, k, stock_id, diff, relk, sp, cohort, age_mat, sn, rn, den, maxstock, need_update, sp_mignum, fished_chrt, juv_mig_status, adult_mig_status, wk,
			do_debug, pred, pid;
	double dennow, denup, snnow, rnnow, nextden, sp_AgeSize, oldden, oldSN, oldRN, finalmig, avgsn, avgrn, totmig;
	double *tot_new_mat;
	double *totprop_mig;
	double totalDen = 0.0;

	tot_new_mat = (double *) alloc1d(bm->K_num_max_cohort);
	totprop_mig = Util_Alloc_Init_1D_Double(bm->K_num_max_cohort, 0.0);

	if (((bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->dayt > bm->checkstart))
		do_debug = 1;
	else
		do_debug = 0;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE && FunctGroupArray[sp].isVertebrate == TRUE) {

			need_update = (int) (FunctGroupArray[sp].speciesParams[need_matupdate_id]);
			sp_AgeSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
			maxstock = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
			sp_mignum = (int) (FunctGroupArray[sp].speciesParams[num_migrate_id]);
			age_mat = (int) (FunctGroupArray[sp].speciesParams[age_mat_id]);

			if (need_update) {
				/* Store last year's records in case they're needed in the assessment */
				bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
				bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
				bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
				FunctGroupArray[sp].speciesParams[calcupdate_date_id] = bm->TofY;

				for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
					bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
					bm->calcMnumPerPred[sp][pred][expect_id] = 0;
				}

				/* Done once at point of reproduction so no need for an update here
				 for(pred=0; pred < bm->K_num_tot_sp; pred++){
				 bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				 bm->calcMnumPerPred[sp][pred][expect_id] = 0;
				 }
				 */

				/* Get starting numbers for pseduo assessment */
				fished_chrt = (int) (FunctGroupArray[sp].speciesParams[Age95pcntV_id]);
				if (fished_chrt < (FunctGroupArray[sp].numCohorts / 2))
					fished_chrt = (FunctGroupArray[sp].numCohorts / 2);

				if (fished_chrt > 0) {
					bm->calcNstart[sp][expect_id] = 0;
					for (k = 0; k < maxstock; k++) {
						bm->calcNstart[sp][expect_id] += FunctGroupArray[sp].agingVERT[fished_chrt][k][DEN_id];
					}
					fprintf(llogfp, "%s has startN = %e. Fished cohort = %d\n", FunctGroupArray[sp].groupCode, bm->calcNstart[sp][expect_id], fished_chrt);
				}

				/* For purposes of PerPred calculations sum on all these new individuals too */
				for (k = 0; k < maxstock; k++) {
					bm->calcNstartPerPred[sp][expect_id] += FunctGroupArray[sp].agingVERT[fished_chrt][k][DEN_id];

					/* Sort out the mortality estimates and initialise for next year */
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						
						/* if this is the first year then we have probably under recorded fishing. Scale accordingly */
						if(bm->useOldMFC == FALSE){
							if(bm->thisyear == 0){
								bm->calcTrackedMort[sp][cohort][k][ongoingF_id]*= 365.0/bm->dayt;
							}
						}

						bm->calcTrackedMort[sp][cohort][k][finalM1_id] = bm->calcTrackedMort[sp][cohort][k][ongoingM1_id] / (bm->calcTrackedMort[sp][cohort][k][start_id] + small_num);
						bm->calcTrackedMort[sp][cohort][k][finalM2_id] = bm->calcTrackedMort[sp][cohort][k][ongoingM2_id] / (bm->calcTrackedMort[sp][cohort][k][start_id] + small_num);
						bm->calcTrackedMort[sp][cohort][k][finalF_id] = bm->calcTrackedMort[sp][cohort][k][ongoingF_id] / (bm->calcTrackedMort[sp][cohort][k][start_id] + small_num);
						for(pred=0; pred < bm->K_num_tot_sp; pred++){
							bm->calcTrackedPredMort[sp][cohort][k][pred][final_id] = bm->calcTrackedPredMort[sp][cohort][k][pred][ongoing_id] / (bm->calcTrackedMort[sp][cohort][k][start_id] + small_num);
							bm->calcTrackedPredMort[sp][cohort][k][pred][ongoing_id] = 0.0;
						}

						bm->calcTrackedMort[sp][cohort][k][ongoingM1_id] = 0.0;
						bm->calcTrackedMort[sp][cohort][k][ongoingM2_id] = 0.0;
						bm->calcTrackedMort[sp][cohort][k][ongoingF_id] = 0.0;
						
						if(bm->useOldMFC == TRUE){
							if(cohort > 0)// Recruits done in reproduction step
								bm->calcTrackedMort[sp][cohort][k][start_id] = (FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] + bm->agingMIG[sp][cohort]);
					
						}else{
							bm->calcTrackedMort[sp][cohort][k][start_id] = 0;
						}

					}
				}


				/* Initialise mortality trackers for pseudo assessment */
				bm->calcMnum[sp][expect_id] = 0;
				bm->calcFnum[sp][expect_id] = 0;

				/* Initialise */
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
					tot_new_mat[cohort] = 0;
					for (k = 0; k < maxstock; k++) {

						/* tot_new_mat = sum of vertebrates aging in this cohort */
						tot_new_mat[cohort] += FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];

						/* Correct SN and RN to average rather than cumulative value */
						FunctGroupArray[sp].agingVERT[cohort][k][SN_id] /= (FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] + small_num);
						FunctGroupArray[sp].agingVERT[cohort][k][RN_id] /= (FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] + small_num);

						/**/
						 if(do_debug && (bm->which_check == sp)){
							 fprintf(llogfp,"Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n",
									 bm->dayt, FunctGroupArray[sp].groupCode, cohort, k, FunctGroupArray[sp].agingVERT[cohort][k][DEN_id], FunctGroupArray[sp].agingVERT[cohort][k][SN_id], FunctGroupArray[sp].agingVERT[cohort][k][RN_id]);
						 }
						/* */
					}

					if (!tot_new_mat[cohort])
						tot_new_mat[cohort] = small_num;
				}

				/* Get stock structure */
				for (k = 0; k < maxstock; k++) {
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						/* proportion of aging vertebrates aging in this stock */
						/* Proportion of total vertebrates aging into this cohort that are in this stock */
						spSTOCKprop[k][cohort] = FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] / tot_new_mat[cohort];
					}
				}

				/* Determine proportion of the population that is currently outside the model domain */
				if (sp_mignum) {
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts - 1; cohort++) {
						totprop_mig[cohort] = 0.0;
						finalmig = 0;
						avgsn = 0;
						avgrn = 0;
						// For each migration group?
						for (ij = 0; ij < sp_mignum; ij++) {
							prop_mig[sp][cohort][ij] = Migration[sp][ij][cohort + 1][DEN_id] / (totden[sp][cohort] + Migration[sp][ij][cohort + 1][DEN_id]
									+ small_num);
							totprop_mig[cohort] += prop_mig[sp][cohort][ij];

							/*
							 if(do_debug && (bm->which_check == species)){
							 fprintf(llogfp,"Time: %e, %s-%d had prop_mig %e (Migration: %e, totden: %e)\n",
							 bm->dayt, FunctGroupArray[sp].groupCode, cohort, prop_mig[sp][cohort][ij], Migration[sp][ij][cohort+1][DEN_id], totden[sp][cohort]);
							 }
							 */

							/* Allocate those who would age-up into an age class outside the model domain
							 to the Migration array. Only do this if juveniles becoming adults and one away
							 while the other isn't */
							if ((cohort < age_mat) && (cohort + 1 >= age_mat)) {
								/* Juvenile migration status (currently outside model domain?) */
								if ((MigrateIO[sp][juv_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][juv_id][sp]) && (bm->TofY
										<= (MigrateBack[ij][juv_id][sp] + MigrateIO[sp][juv_id][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
									juv_mig_status = 1;
								} else
									juv_mig_status = 0;
								/* Adult migration status (currently outside model domain?) */
								if ((MigrateIO[sp][adult_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][adult_id][sp]) && (bm->TofY
										<= (MigrateBack[ij][adult_id][sp] + MigrateIO[sp][adult_id][ij][Period_id])) && (bm->t / 86400.0 > 0.0)) {
									adult_mig_status = 1;
								} else
									adult_mig_status = 0;

								/*
								 if(do_debug && (bm->which_check == species)){
								 fprintf(llogfp,"Time: %e, %s-%d had juv_mig_status %d, adult_mig_status: %d\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, cohort, juv_mig_status, adult_mig_status);
								 }
								 */

								/* Do allocation of aging into Migration array only when appropriate
								 - i.e. juveniles in model domain and adults not. If both outside model
								 domain then code in Vertebrate_Reproduction() will handle it. Also if
								 juveniles are outside the domain and the adults are inside then this
								 is dealt with in Vertebrate_Reproduction() */

								/*
								 if(do_debug && (bm->which_check == species)){
								 fprintf(llogfp, "Time: %e, Looking at %s-%d, with juvstat %d and adstat: %d\n",
								 bm->dayt, FunctGroupArray[sp].groupCode, cohort, juv_mig_status, adult_mig_status);

								 }
								 */

								if (!juv_mig_status && adult_mig_status) {
									for (k = 0; k < maxstock; k++) {
										oldden = Migration[sp][ij][cohort + 1][DEN_id];
										oldSN = Migration[sp][ij][cohort + 1][SN_id];
										oldRN = Migration[sp][ij][cohort + 1][RN_id];
										Migration[sp][ij][cohort + 1][DEN_id] += prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];
										Migration[sp][ij][cohort + 1][SN_id] += (oldden * oldSN + prop_mig[sp][cohort][ij]
												* FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] * FunctGroupArray[sp].agingVERT[cohort][k][SN_id])
												/ (Migration[sp][ij][cohort + 1][DEN_id] + small_num);
										Migration[sp][ij][cohort + 1][RN_id] += (oldden * oldRN + prop_mig[sp][cohort][ij]
												* FunctGroupArray[sp].agingVERT[cohort][k][DEN_id] * FunctGroupArray[sp].agingVERT[cohort][k][RN_id])
												/ (Migration[sp][ij][cohort + 1][DEN_id] + small_num);
										totmig = prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];
										finalmig += prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id];
										avgsn = (avgsn * (finalmig - totmig) + Migration[sp][ij][cohort + 1][SN_id] * totmig) / (finalmig + small_num);
										avgrn = (avgrn * (finalmig - totmig) + Migration[sp][ij][cohort + 1][RN_id] * totmig) / (finalmig + small_num);

										if(bm->ecotest > 1){
											if(!_finite(finalmig)){
												quit("Final migration numbers are infinite");
											}
										}
										/**
										 if(do_debug && (bm->which_check == sp)){
											fprintf(llogfp,"Time: %e, %s-%d aged up: %e (prop: %e, agingVERT[%s][%d][%d]: %e)\n",
											bm->dayt, FunctGroupArray[sp].groupCode, cohort, (prop_mig[sp][cohort][ij] * FunctGroupArray[sp].agingVERT[cohort][k][DEN_id]), prop_mig[sp][cohort][ij], FunctGroupArray[sp].groupCode, cohort, k, FunctGroupArray[sp].agingVERT[cohort][k][DEN_id]);
										 }
										 **/
									}
								}
							}
							/* Update box zero so have record of actions in cdf */
							sn = FunctGroupArray[sp].structNTracers[cohort + 1];
							rn = FunctGroupArray[sp].resNTracers[cohort + 1];
							den = FunctGroupArray[sp].NumsTracers[cohort + 1];

							for (wk = 0; wk < bm->boxes[0].nz; wk++) {
								bm->boxes[0].tr[wk][sn] = avgsn;
								bm->boxes[0].tr[wk][rn] = avgrn;
								bm->boxes[0].tr[wk][den] = finalmig;
							}
						}
						if(bm->useOldMFC == FALSE){
							/* Update the start biomass so we get an accurate fishing rate for the MFC code - Cohort 0 is updated in */
							for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
								for (ij = 0; ij < sp_mignum; ij++) {
									/* See if even migrating at present */
									if (cohort < age_mat)
										pid = 0;
									else
										pid = 1;
									stock_id = (int) (MigrateIO[sp][pid][ij][returnstock_id]) - 1;
									if (stock_id < 0){
										/* Homogeneously spread across stocks */
										for (k = 0; k < maxstock; k++) {
											bm->calcTrackedMort[sp][cohort][k][start_id] += (Migration[sp][ij][cohort][DEN_id]/maxstock);
										}
									}else{
										bm->calcTrackedMort[sp][cohort][stock_id][start_id] += Migration[sp][ij][cohort][DEN_id];
									}
								}
							}
						}

						if (do_debug && (bm->which_check == sp)) {
							fprintf(llogfp, "Time: %e, %s-%d had prop %e of population update to migration box\n", bm->dayt, FunctGroupArray[sp].groupCode,
									cohort, totprop_mig[cohort]);
						}

					}
				} else {
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
						totprop_mig[cohort] = 0.0;
						for (ij = 0; ij < FunctGroupArray[sp].speciesParams[num_migrate_id]; ij++) {
							prop_mig[sp][cohort][ij] = 0.0;
						}
					}

				}

				/* Apply newly mature individuals accordingly */
				for (cohort = 1; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

					sn = FunctGroupArray[sp].structNTracers[cohort];
					rn = FunctGroupArray[sp].resNTracers[cohort];
					den = FunctGroupArray[sp].NumsTracers[cohort];

					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								/* Update relevant pool values - needn't do youngest age class as can't age up
								 into it	(their settlement is all handed back in Vertebrate_Reproduction()).
								 Note that totprop_mig is the proportion of the updated ages that need
								 to go into the Migration Array instead of these boxes here */

								/*
								 * 	FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id] = number of vertebrates in this stock that are aging into
								 *  the this cohort.
								 *
								 *
								 *  FunctGroupArray[sp].AGEnewden[cohort][k][ij] = proportion of the vertebrates in this box/layer.
								 *
								 *  spSTOCKprop[stock_id][cohort] =  Proportion of total vertebrates aging into this cohort that are in this stock
								 *
								 *
								 *  AGE_stock_struct_prop = total number of vertebrates in cohort ageclass that are in this stock.
								 *
								 *
								 */
								denup = (1.0 - totprop_mig[cohort]) * FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id]
										* FunctGroupArray[sp].AGEnewden[cohort][k][ij] * spSTOCKprop[stock_id][cohort]
										/ AGE_stock_struct_prop[sp][cohort][stock_id];

								nextden = bm->boxes[ij].tr[k][den] + denup + small_num;
								dennow = bm->boxes[ij].tr[k][den];
								snnow = bm->boxes[ij].tr[k][sn];
								rnnow = bm->boxes[ij].tr[k][rn];

								if (nextden > 0 && totprop_mig[cohort] < 0.99) {
									bm->boxes[ij].tr[k][sn] = (dennow * snnow + FunctGroupArray[sp].agingVERT[cohort][stock_id][SN_id] * denup) / nextden;
									bm->boxes[ij].tr[k][rn] = (dennow * rnnow + FunctGroupArray[sp].agingVERT[cohort][stock_id][RN_id] * denup) / nextden;
								}
								bm->boxes[ij].tr[k][den] = nextden;

								if(bm->useOldMFC == FALSE){
									bm->calcTrackedMort[sp][cohort][stock_id][start_id] += nextden;
								}

								if(bm->ecotest > 1){
									if(!_finite(nextden)){
										printf("denup = %e\n", denup);
										printf("totprop_mig[cohort] = %e\n", totprop_mig[cohort]);
										printf("FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id] %e\n", FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id]);
										printf("FunctGroupArray[sp].AGEnewden[cohort][k][ij] = %e\n",  FunctGroupArray[sp].AGEnewden[cohort][k][ij]);
										printf("AGE_stock_struct_prop[%d][%d][%d] = %e\n", sp, cohort, stock_id, AGE_stock_struct_prop[sp][cohort][stock_id]);
										printf("spSTOCKprop[stock_id][cohort] = %e\n", spSTOCKprop[stock_id][cohort]);
										warn("Ecology_Update_Vertebrate_Cohorts - Final nextden numbers are infinite for group %s:%d", FunctGroupArray[sp].groupCode, cohort);
										abort();
									}
								}


								if (do_debug && (bm->which_check == sp)) {
									fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, dennow: %e, snnow: %e, aging-stock%d-SN: %e, denup: %e, nextden: %e\n",
											bm->dayt, ij, k, FunctGroupArray[sp].groupCode, cohort, dennow, snnow, stock_id,
											FunctGroupArray[sp].agingVERT[cohort][stock_id][SN_id], denup, nextden);
									fprintf(llogfp, "Time: %e, box: %d-%d %s-chrt%d den: %e (dennow: %e, agingDEN: %e, AGEnewden: %e, stockratio: %e)\n",
											bm->dayt, ij, k, FunctGroupArray[sp].groupCode, cohort, bm->boxes[ij].tr[k][den], dennow,
											FunctGroupArray[sp].agingVERT[cohort][stock_id][DEN_id], FunctGroupArray[sp].AGEnewden[cohort][k][ij],
											spSTOCKprop[stock_id][cohort] / AGE_stock_struct_prop[sp][cohort][stock_id]);
									fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, denratio: %e, snratio: %e, rnratio: %e\n", bm->dayt, ij, k,
											FunctGroupArray[sp].groupCode, cohort, bm->boxes[ij].tr[k][den] / (dennow + small_num), bm->boxes[ij].tr[k][sn]
													/ snnow, bm->boxes[ij].tr[k][rn] / rnnow);
								}

								/* For those groups where the age class is less than a year long, for
								 those age records where there would be a "zero" entry (the individuals
								 aging out to the next phase already) keep the structural and reserve
								 weights of the previous members for record keeping purposes (avoid
								 zigzag netcdf files). This should have little effect on the aging calcs
								 as multiple by density (very close to zero) so negligible effect
								 when are actually aging things rather than "fiddling with zeros" */
								if (sp_AgeSize < 1 && bm->boxes[ij].tr[k][sn] < bm->min_pool * 10.0)
									bm->boxes[ij].tr[k][sn] = snnow;
								if (sp_AgeSize < 1 && bm->boxes[ij].tr[k][rn] < bm->min_pool * 10.0)
									bm->boxes[ij].tr[k][rn] = rnnow;

								/* Note that age distributions have already been updated in Vertebrate_Reproduction */
							}

						}
					}
				}

				if (sp == bm->which_check) {
					double grandTotal = 0.0;
					for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

						totalDen = 0.0;
						den = FunctGroupArray[sp].NumsTracers[cohort];

						for (ij = 0; ij < bm->nbox; ij++) {
							if (bm->boxes[ij].type != BOUNDARY) {
								diff = bm->wcnz - bm->boxes[ij].nz;
								for (k = 0; k < bm->boxes[ij].nz; k++) {
									totalDen += bm->boxes[ij].tr[k][den];
								}
							}
						}

						grandTotal += totalDen;
						//fprintf(llogfp, "Update_Aged_Cohort %s;%d = %e\n", FunctGroupArray[sp].groupCode, cohort, totalDen);
					}

					//fprintf(llogfp, "Update_Aged_Cohort %s = %e\n", FunctGroupArray[sp].groupCode, grandTotal);
				}

				/* Reset update */
				FunctGroupArray[sp].speciesParams[need_matupdate_id] = 0;
			}
		}
	}
	free1d(tot_new_mat);
	free1d(totprop_mig);

	if (do_debug)
		Check_Gape(bm, llogfp);

	return;
}

/**
 *
 *	\brief Vertebrates assessing environment as refuge so can adjust availability
 *	parameters according during feeding.
 *
 *
 *	Pelagic fish, pelagic sharks, pinnipeds, whales and seabirds are assumed
 *	to be habitat independent, whereas some demersal fish and sharks have differing
 *	habitat requirements with maturity state
 *
 */
void Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, double **cover_info, double cdepth, FILE *llogfp) {

	double Kcov_juv, Bcov_juv, Acov_juv, Kcov_ad, Bcov_ad, Acov_ad, cover;
	double sp_num_biogen_hab_juv, sp_num_biogen_hab_ad, sp_num_biogen_hab, geo_habitats, tot_habitats;
	int sp_likeREEF, sp_likeFLAT, sp_likeCANYON, stage, kij, sp_likeSOFT;
	int habitat_dependent;
	int sp;
	int sp_like;

	habitat_dependent = (int) (FunctGroupArray[guildcase].speciesParams[habitat_dependent_id]);
	Kcov_juv = FunctGroupArray[guildcase].speciesParams[Kcov_juv_id];
	Bcov_juv = FunctGroupArray[guildcase].speciesParams[Bcov_juv_id];
	Acov_juv = FunctGroupArray[guildcase].speciesParams[Acov_juv_id];
	Kcov_ad = FunctGroupArray[guildcase].speciesParams[Kcov_ad_id];
	Bcov_ad = FunctGroupArray[guildcase].speciesParams[Bcov_ad_id];
	Acov_ad = FunctGroupArray[guildcase].speciesParams[Acov_ad_id];
	sp_num_biogen_hab_ad = FunctGroupArray[guildcase].speciesParams[K_num_biogen_habad_id];
	sp_num_biogen_hab_juv = FunctGroupArray[guildcase].speciesParams[K_num_biogen_habjuv_id];

	if (bm->flaghabdepend && habitat_dependent) {

		/* Determine coastal habitat degradation effects */
		for (kij = 0; kij < bm->K_num_bed_types; kij++) {
			if (Box_degradedi[boxin] && (cdepth < -250) && bm->flagdegrade) {
				BED_scale[kij] = Util_Get_Accumulative_Change_Scale(bm, BEDchange_max_num, BEDchange[kij]);
			} else {
				BED_scale[kij] = 1.0;
			}
		}

		for (stage = 0; stage < 2; stage++) {
			if(stage)
				sp_num_biogen_hab = sp_num_biogen_hab_ad;
			else
				sp_num_biogen_hab = sp_num_biogen_hab_juv;

			/* For those groups which are habitat dependent, the habitat level is the sum
			 of the habitats, but if canyon loving than cover effectiveness is enhanced the
			 more canyons there are */
			cover = 0.0;

			/* Habitat preferences */
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isCover == TRUE) {
					//if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE) {
						sp_like = bm->HABITATlike[guildcase][stage][FunctGroupArray[sp].coverID];

						if (sp_like) {
							cover += (sp_like * cover_info[FunctGroupArray[sp].coverID][boxin]);
						}
					//}
				}
			}

			sp_likeREEF = bm->HABITATlike[guildcase][stage][bm->REEFcover_id];
			sp_likeFLAT = bm->HABITATlike[guildcase][stage][bm->FLATcover_id];
			sp_likeSOFT = bm->HABITATlike[guildcase][stage][bm->SOFTcover_id];
			sp_likeCANYON = bm->HABITATlike[guildcase][stage][bm->CANYONcover_id];

			geo_habitats = 0;
			if (sp_likeREEF){
				cover += (sp_likeREEF * cover_info[bm->REEFcover_id][boxin] * BED_scale[reef_id]);
				geo_habitats++;
			}
			if (sp_likeFLAT){
				cover += (sp_likeFLAT * cover_info[bm->FLATcover_id][boxin] * BED_scale[flat_id]);
				geo_habitats++;
			}
			if (sp_likeSOFT){
				cover += (sp_likeSOFT * cover_info[bm->SOFTcover_id][boxin] * BED_scale[soft_id]);
				geo_habitats++;
			}
			if (sp_likeCANYON)
				cover *= (1.0 + sp_likeCANYON * cover_info[bm->CANYONcover_id][boxin]);

			tot_habitats = geo_habitats + sp_num_biogen_hab;

			if(bm->flag_rel_cover)
				cover /= (tot_habitats + small_num);


			if(bm->ice_on){
				// If use other habitat make ice a scalar
				if(sp_likeREEF || sp_likeFLAT || sp_likeSOFT || sp_likeCANYON)
					cover *= Get_Ice_Vertebrate_Habitat_Rating(bm, guildcase, stage, boxin);
				else // Otherwise ice only
					cover = Get_Ice_Vertebrate_Habitat_Rating(bm, guildcase, stage, boxin);
			}


			if (stage)
				bm->refuge_status[guildcase][boxin][stage] = Acov_ad * (exp(-Kcov_ad * cover + Bcov_ad) + 1.0 / Kcov_ad);
			else
				bm->refuge_status[guildcase][boxin][stage] = Acov_juv * (exp(-Kcov_juv * cover + Bcov_juv) + 1.0 / Kcov_juv);

		}
	} else {
		bm->refuge_status[guildcase][boxin][0] = 1.0;
		bm->refuge_status[guildcase][boxin][1] = 1.0;
	}
	return;
}

/**
 *	\brief Calculate amount of available forage from vertebrate prey
 *
 */
void Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SN, double *availfish, double ***SP) {
	double eatthis, step1, fish_available, pHscalar = 1.0;
	int prey, preyage, boxin, chrtstage, preychrt, /*maxstock_id, */preystock, diff, relk, pHsensitive_sp;
	char code[100];
	double KLP_SN, KUP_SN, rel_size, Kmax_coefft, sizeScalar;
	int do_test = 0;

	if (bm->debug == debug_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		if (FunctGroupArray[guildcase].groupAgeType == AGE_STRUCTURED_BIOMASS && chrt == 0)
			sprintf(code, "j%s", FunctGroupArray[guildcase].groupCode);
		else
			sprintf(code, "%s", FunctGroupArray[guildcase].groupCode);

		fprintf(llogfp, "Avail_Fish parameters: guildcase = %s, chrt = %d, SN = %.20e, KUP_id = %e, KLP_id = %e\n", code, chrt, SN,
				FunctGroupArray[guildcase].speciesParams[KUP_id], FunctGroupArray[guildcase].speciesParams[KLP_id]);
	}

	boxin = bm->current_box;
	KLP_SN = FunctGroupArray[guildcase].speciesParams[KLP_id] * SN;
	KUP_SN = FunctGroupArray[guildcase].speciesParams[KUP_id] * SN;

	fish_available = 0.0;
	step1 = 0;

	if (FunctGroupArray[guildcase].speciesParams[overwintering_id] > 0) {
		/* Don't do anything as overwintering and in status */
		(*availfish) = fish_available;
		return;

	}

	/* Get the cohort value = either adult or juv depending on the maturity age of the group */
	chrtstage = Get_Cohort_Stage(bm, guildcase, chrt);

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		for (preychrt = 0; preychrt < bm->K_num_max_cohort; preychrt++) {
			if (FunctGroupArray[prey].isVertebrate == TRUE && FunctGroupArray[prey].speciesParams[flag_id]) {

				/* Have to leave loop order as is for now to match original code */
				if(preychrt > FunctGroupArray[prey].numCohorts )
					continue;

				if (SP[prey][preychrt][DEN_id] > 0) {
					if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
						preyage = 0;
					else
						preyage = 1;

					if (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0) {


						do_test = 1;
						if ( bm->UseHardFeedingWindow ){
							if (SP[prey][preychrt][SN_id] >= KLP_SN && SP[prey][preychrt][SN_id] <= KUP_SN) {
								do_test = 1;
							} else {
								do_test = 0;
							}
						}

						if (do_test) {

							//initavailfish = (fish_available);   // needed for commented out bits below
							diff = bm->wcnz - bm->boxes[bm->current_box].nz;
							relk = bm->current_layer + diff;
							preystock = Util_Get_Current_Stock_Index(bm, prey, bm->current_box, relk);

							if ( bm->UseHardFeedingWindow ){
									sizeScalar = 1.0;
							} else {
								Kmax_coefft = FunctGroupArray[guildcase].speciesParams[Kmax_coefft_id];
								rel_size = SP[prey][preychrt][SN_id] / (SN * KUP_SN);
								sizeScalar = rel_size * exp(Kmax_coefft * (1.0 - rel_size));
								if(sizeScalar > 1.0)
									sizeScalar = 1.0;
								if(sizeScalar < 0.0)
									sizeScalar = 0.0;
							}

							if(bm->use_pHfiles){
								pHsensitive_sp = (int) (FunctGroupArray[prey].speciesParams[flagpHsensitive_id]);
								if(pHsensitive_sp){
									pHscalar = FunctGroupArray[prey].pHcorr;   // Positive as assume availability being higher as pH drops
								} else {
									pHscalar = 1.0;
								}
							}


							step1 = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage]
									* bm->refuge_status[prey][boxin][preyage] * pHscalar * sizeScalar;



							if (!bm->flag_olddiet && (step1 > 1.0))
								step1 = 1.0;

							/* The amount of fish available - this value is a biomass value */
							eatthis = step1 * ((SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol
									+ small_num));
							fish_available += eatthis;

							/**
							//if((guildcase == bm->which_check) && (bm->checkbox == bm->current_box)) {
							if((guildcase == bm->which_check) || (prey == bm->which_check)) {
								fprintf(llogfp,
										"pred: %s, availfish: %.20e, chrtstage: %d, prey: %s, preychrt: %d, bm->cell_vol: %e, preySN: %.20e, preyRN: %.20e, preyDEN: %.20e, preyBiom: %.20e\n",
										FunctGroupArray[guildcase].groupCode, fish_available, chrtstage, FunctGroupArray[prey].groupCode,
										preychrt, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id],
										((SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small_num)));
								fprintf(llogfp,
										"(%s-%d vs %s-%d) bm->pSPVERTeat[%s][%s][%d][%d]: %.20e, eatthis: %.20e, step1: %.20e, pSTOCK[%d][%d][%d]: %.20e, refuge_status[%d][%d][%d]: %.20e\n",
										FunctGroupArray[guildcase].groupCode, chrt, FunctGroupArray[prey].groupCode, preychrt,
										FunctGroupArray[guildcase].groupCode, FunctGroupArray[prey].groupCode, chrtstage,
										preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], eatthis, step1, prey, preystock, preyage,
										pSTOCK[prey][preystock][preyage], prey, boxin, preyage, bm->refuge_status[prey][boxin][preyage]);
								//assert((_finite(fish_available)));
							}
							**/
						}
					}
				}
			}
		}
	}

	(*availfish) = fish_available;

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Avail_Fish outcomes: guildcase = %s, chrt = %d, fish_available = %.20e\n", FunctGroupArray[guildcase].groupCode, chrt, fish_available);
	}

	return;

}

/**
 *	\brief Partition the total grazing of vertebrates amongst the prey cohorts
 *
 */
void Partition_Grazed_Fish(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, int guildcase, int chrt, double SN, double availfish, double grazedfish, double ***SP, FILE *llogfp) {
	double ratio, eatthis, step1, mortality_scalar;
	int prey, preyage, boxin, chrtstage, preychrt, /*maxstock_id, */prey_stock_type, preystock, diff, relk;
	char code[100];
	int isGlobal = (FunctGroupArray[guildcase].diagTol == 2 && it_count == 1);


	if (FunctGroupArray[guildcase].groupAgeType == AGE_STRUCTURED_BIOMASS && chrt == 0)
		sprintf(code, "j%s", FunctGroupArray[guildcase].groupCode);
	else
		sprintf(code, "%s", FunctGroupArray[guildcase].groupCode);

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Partition_Grazed_Fish parameters: guildcase = %s, chrt = %d, SN = %.20e, availfish = %.20e, grazedfish = %.20e\n",
				code, chrt, SN, availfish, grazedfish);

	}
	// If something has gone wrong with the grazing term don't go any further here
	if (grazedfish <= 0)
		return;

	if (FunctGroupArray[guildcase].speciesParams[overwintering_id] > 0) {
		/* Don't do anything as overwintering and in status */
		return;
	}

	boxin = bm->current_box;

	/* Get the cohort value = either adult or juv depending on the maturity age of the group */
	chrtstage = Get_Cohort_Stage(bm, guildcase, chrt);

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].isVertebrate == TRUE && FunctGroupArray[prey].speciesParams[flag_id]) {
			for (preychrt = 0; preychrt < FunctGroupArray[prey].numCohorts; preychrt++) {
				if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
					preyage = 0;
				else
					preyage = 1;

				if ((SP[prey][preychrt][DEN_id] > 0.0) && (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0)) {
					if (SP[prey][preychrt][SN_id] >= FunctGroupArray[guildcase].speciesParams[KLP_id] * SN) {
						if (SP[prey][preychrt][SN_id] <= FunctGroupArray[guildcase].speciesParams[KUP_id] * SN) {

							prey_stock_type = (int) (FunctGroupArray[prey].speciesParams[stockstruct_type_id]);
							diff = bm->wcnz - bm->boxes[bm->current_box].nz;
							relk = bm->current_layer + diff;
							preystock = 0;

							switch (prey_stock_type) {
							case horiz_only:
								preystock = bm->stock_struct[bm->current_box][prey] - 1;
								break;
							case vert_only:
								preystock = bm->v_stock_struct[relk][prey] - 1;
								break;
							case mixed_stock:
								preystock = (bm->stock_struct[bm->current_box][prey] - 1) + (bm->v_stock_struct[relk][prey] - 1)
										* ((int) (FunctGroupArray[prey].speciesParams[hstockstruct_id]));
								break;
							default:
								quit("No such stock structure case (%d) defined. Recode\n", prey_stock_type);
								break;
							}

							step1 = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage]
									* bm->refuge_status[prey][boxin][preyage];

							if (!bm->flag_olddiet && (step1 > 1.0))
								step1 = 1.0;

							eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id])
									* SP[prey][preychrt][DEN_id] / (bm->cell_vol + small_num);

							ratio = eatthis / (availfish + small_num);

							/* If there is a scalar to apply then grab it now */
							if(bm->scale_all_mortality == TRUE){
								mortality_scalar = Ecology_Get_Mortality_Scalar(bm, prey, preychrt);
							}else{
								mortality_scalar = 1.0;
							}


							/* Calculate the number eaten */
							step1 = mortality_scalar * (grazedfish * ratio * bm->cell_vol / (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id] + small_num));

							FunctGroupArray[prey].preyEaten[preychrt][wc_id] += step1;
							bm->calcMnumPerPred[prey][guildcase][current_id] += step1;
							bm->calcTrackedMort[prey][preychrt][preystock][ongoingM2_id] += (step1 * FunctGroupArray[prey].speciesParams[Mdt_id]);
							bm->calcTrackedPredMort[prey][preychrt][preystock][guildcase][ongoing_id] += (step1 * FunctGroupArray[prey].speciesParams[Mdt_id]);

							/**
							if(prey == bm->which_check){
								fprintf(llogfp,"Time: %e box%d-%d %s-%d had %e eaten by %s-%d step1: %e grazedfish: %e ratio: %e cell_vol: %e, SN: %e, RN: %e\n",
									bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[prey].groupCode, preychrt, step1, FunctGroupArray[guildcase].groupCode, chrt,
									step1, grazedfish, ratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id]);
							}
							**/

							/*if(guildcase == 25 && chrt == 0 && bm->current_box == 14 && bm->current_layer == 0){
								fprintf(bm->logFile, "prey = %s, preychrt = %d, availfish = %e, eatthis = %e, ratio= %e, grazedfish= %e\n", FunctGroupArray[prey].groupCode, preychrt, availfish, eatthis,ratio, grazedfish);
							}*/
							if(bm->track_atomic_ratio == TRUE){// && step1 > 0){


#if	!defined(VERTS_TURN_OFF_GROWTH) && !defined(TURN_OFF_EATING_VERTS)

								if(FunctGroupArray[guildcase].isVertebrate == TRUE){
									Gain_Fish_Element(bm, boxLayerInfo, WC, prey, preychrt, guildcase, chrt,  (grazedfish * ratio), habitatType, isGlobal);


								}else{
									/* Gain in predator */
									Gain_Fish_Element(bm, boxLayerInfo, WC, prey, preychrt, guildcase, chrt,  (grazedfish * ratio), habitatType, isGlobal);
								}
#endif
							}

							/**
							if (!(_finite(FunctGroupArray[prey].preyEaten[preychrt][wc_id]))) {
								initval_eaten = FunctGroupArray[prey].preyEaten[preychrt][wc_id];

								fprintf(
										llogfp,
										"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %Le (%e), eatthis: %e (%e), availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e (%e), bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, preychrt, step1,
										FunctGroupArray[prey].groupCode, preychrt, FunctGroupArray[prey].preyEaten[preychrt][wc_id],
										initval_eaten, eatthis, initeatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage],
										pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, initratio, bm->cell_vol,
										SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
								quit(
										"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e, availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e, bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, preychrt, step1,
										FunctGroupArray[prey].groupCode, preychrt, FunctGroupArray[prey].preyEaten[preychrt][wc_id],
										initval_eaten, eatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage],
										pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, bm->cell_vol,
										SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
							}

							**/
							if (FunctGroupArray[prey].preyEaten[preychrt][wc_id] > 0) {
								DIET_check[guildcase][prey][wc_id] += FunctGroupArray[prey].preyEaten[preychrt][wc_id];
							}
						}
					}
				}
			}
		}
	}

	return;
}

/**
 *
 *	\brief Calculate amount of available catch from vertebrate prey
 *
 */
void Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double *availcatch, double ***SP, FILE *llogfp) {
	double eatthis, step1, catch_available;
	int prey, preyage, chrtstage, preychrt, fleet;

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Avail_Catch parameters: guildcase = %d, chrt = %d, SN = %.20e\n", guildcase, chrt, SN);
	}
	catch_available = 0.0;

	if (FunctGroupArray[guildcase].speciesParams[overwintering_id] > 0) {
		/* Don't do anything as overwintering and in status */
		(*availcatch) = catch_available;
		return;

	}

	/* Get the cohort value = either adult or juv depending on the maturity age of the group */
	chrtstage = Get_Cohort_Stage(bm, guildcase, chrt);

	for (preychrt = 0; preychrt < bm->K_num_max_cohort; preychrt++) {
		for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
			if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE && FunctGroupArray[prey].isVertebrate == TRUE) {
				if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
					preyage = 0;
				else
					preyage = 1;
				if (FunctGroupArray[prey].speciesParams[flag_id] && (bm->pSPFCeat[guildcase][prey][chrtstage][preyage] > 0.0)) {
					if (SP[prey][preychrt][SN_id] >= FunctGroupArray[guildcase].speciesParams[KLP_id] * SN) {
						if (SP[prey][preychrt][SN_id] <= FunctGroupArray[guildcase].speciesParams[KUP_id] * SN) {
							step1 = 0;
							for (fleet = 0; fleet < bm->K_num_fisheries; fleet++) {
								step1 += bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet];

								/*
								 if((_isnan(step1))){
								 fprintf(llogfp,"step1: %e, FCcaughttemp[%s][%s][%d]: %e, pFLEET[%s][%s]: %e\n",
								 step1, FunctGroupArray[prey].groupCode, FisheryArray[fleet].fisheryCode, preychrt, bm->FCcaughttemp[prey][fleet][preychrt], FunctGroupArray[guildcase].groupCode, FisheryArray[fleet].fisheryCode, bm->pFLEET[guildcase][fleet]);
								 }
								 */
							}

							eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) / (bm->cell_vol + small_num);
							catch_available += eatthis;

							/**
							if (!(_finite(catch_available))) {
								fprintf(llogfp, "availcatch: %.20e, prey: %s, preychrt: %d, step1: %.20e, bm->cell_vol: %.20e, preySN: %.20e, preyRN: %.20e\n",
										catch_available, FunctGroupArray[prey].groupCode, preychrt, step1, bm->cell_vol, SP[prey][preychrt][SN_id],
										SP[prey][preychrt][RN_id]);
							}
							**/
						}
					}
				}
			}
		}
	}

	(*availcatch) = catch_available;

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Avail_Catch outcomes: guildcase = %d, chrt = %d,  catch_available = %.20e\n", guildcase, chrt, catch_available);
	}

	return;

}

/**
 *	\brief Partition vertebrate weight between reserve and structural pools
 *
 *	Calculates fraction of net weight change to be assigned to structural
 *	weight change. The larger pR_SP the more fish "concentrates" on
 *	replenishing reserves rather than structural growth when underweight.
 *
 */
void Partition_Weight(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp) {
	double temp0, temp1, temp2;

	temp0 = RN / (X_RS * SN);
	temp1 = (1.0 / X_RS) + pR_SP * (temp0 - 1.0);
	if (temp1 < 0.0)
		temp1 = 0.0;
	temp2 = (1.0 / X_RS) + RN / (X_RS * SN);
	*FRC_sp = temp1 / temp2;
	if (*FRC_sp < 0.0)
		*FRC_sp = 0.0;
	if (*FRC_sp > 1.0)
		*FRC_sp = 1.0;

	//if(sp == WHT_id)
	//	fprintf(llogfp,"SN: %e, RN: %e, pR_SP: %e, X_RS: %e, temp0: %e, temp1: %e, temp2: %e, FRC_sp: %e\n",
	//		SN, RN, pR_SP, X_RS, temp0, temp1, temp2, *FRC_sp);


	return;
}

/**
 *	\brief Natural and implicit predation mortality for vertebrates
 *
 */
void Vert_Mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens, double Wgt, double *mort, double *waste, FILE *llogfp) {
	double mL, mQ, mE, FSBDR, loadFSB, loadFFDS, SPtoSB, SPtoFDS, SBtoDR, FDStoDR, opt_cond, starving, nat_mort, pred_mort, nums, mStarve;
	int age_mat = (int) (FunctGroupArray[guildcase].speciesParams[age_mat_id]);
	int stock_id = 0;
	int stock_type = (int)(FunctGroupArray[guildcase].speciesParams[stockstruct_type_id]);
	int diff = bm->wcnz - bm->boxes[bm->current_box].nz;
	int relk = bm->current_layer + diff;
	double mortality_scalar;

	FSBDR = FunctGroupArray[guildcase].speciesParams[FSBDR_id];

	if (chrt < age_mat) {
		mL = Ecology_Get_Linear_Mortality(bm, guildcase, chrt, juv_id);
		mQ = FunctGroupArray[guildcase].cohortSpeciesParams[juv_id][mQ_id];
		mE = FunctGroupArray[guildcase].cohortSpeciesParams[juv_id][mE_id];
	} else {
		mL = Ecology_Get_Linear_Mortality(bm, guildcase, chrt, adult_id);
		mQ = FunctGroupArray[guildcase].cohortSpeciesParams[adult_id][mQ_id];
		mE = FunctGroupArray[guildcase].cohortSpeciesParams[adult_id][mE_id];
	}


	mStarve = FunctGroupArray[guildcase].speciesParams[mStarve_id];

	/* Pressures due to fish and seabirds not represented explicitly in the model*/
	//	loadImplicitMortality = bm->HowFar * (bm->mS[guildcase][bm->NextQofY] - bm->mS[guildcase][bm->QofY])
	//	+ bm->mS[guildcase][bm->QofY];

	loadFSB = bm->HowFar * (bm->mS[guildcase][bm->NextQofY][0] - bm->mS[guildcase][bm->QofY][0]) + bm->mS[guildcase][bm->QofY][0];
	loadFFDS = bm->HowFar * (bm->mS[guildcase][bm->NextQofY][1] - bm->mS[guildcase][bm->QofY][1]) + bm->mS[guildcase][bm->QofY][1];

	//loadImplicitMortality = loadImplicitMortality/86400.0;

	loadFSB = loadFSB / 86400.0;
	loadFFDS = loadFFDS / 86400.0;

	/* Fluxes to implicit birds, mammals */
	//SPtoImplicitMortality = loadImplicitMortality * Biom;

	SPtoSB = loadFSB * Biom;
	SPtoFDS = loadFFDS * Biom;

	/* Returns from predators to detritus through sloppy eating, and other waste */
	//ImplicitMortalitytoDR =
	SBtoDR = FSBDR * SPtoSB;
	FDStoDR = FFDDR * SPtoFDS;

	*waste = SBtoDR + FDStoDR;

	/* Natural mortality (disease, starvation, implicit predation) */
	opt_cond = (1.0 + X_RS) * SN;
	if(mStarve > 0){
		starving = mStarve * (Kthreshm * opt_cond - Wgt) / opt_cond;
	}else{
		starving = 0;
	}

	if (starving <= 0.0)
		starving = 0.0;
	else {
		starve_vert[guildcase][bm->current_box] = 1;

	}

	nums = Dens * bm->cell_vol;
	nat_mort = (starving + mL + mE + mQ * nums) * nums;

	/* Explicit static predation (due to seabirds and mammals,
	 fishing and large demersal fish) */
	pred_mort = (SPtoSB + SPtoFDS) * bm->cell_vol / Wgt;

	/* If there is a scalar to apply then grab it now */
	if(bm->scale_all_mortality == TRUE){
		mortality_scalar = Ecology_Get_Mortality_Scalar(bm, guildcase, chrt);
	}else{
		mortality_scalar = 1.0;
	}


	/* Total mortality */
	*mort = (mortality_scalar * (nat_mort + pred_mort));


	/* Update the linear mortality, quad mortality and mortality due to explict birds and mammals */
	bm->calcMLinearMort[guildcase][current_id] += (mortality_scalar * (mL * nums));
	bm->calcELinearMort[guildcase][current_id] += (mortality_scalar * (mE * nums));
	bm->calcMQuadMort[guildcase][current_id] += (mortality_scalar * (mQ * nums * nums));
	bm->calcMPredMort[guildcase][current_id] += (mortality_scalar * (pred_mort));

	/* Get the specific mort to be tracked - which involves knowing the stock */
	switch(stock_type){
	case horiz_only:
		stock_id = bm->stock_struct[bm->current_box][guildcase] - 1;
		break;
	case vert_only:
		stock_id = bm->v_stock_struct[relk][guildcase] - 1;
		break;
	case mixed_stock:
		stock_id = (bm->stock_struct[bm->current_box][guildcase] - 1) +
			(bm->v_stock_struct[relk][guildcase] - 1) * ((int)(FunctGroupArray[guildcase].speciesParams[hstockstruct_id]));
		break;
	default:
		quit("No such stock structure case (%d) defined. Recode\n", stock_type);
		break;
	}

	bm->calcTrackedMort[guildcase][chrt][stock_id][ongoingM1_id] += (mortality_scalar * ((nat_mort + pred_mort) * FunctGroupArray[guildcase].speciesParams[Mdt_id]));

	/**
	 if((bm->dayt > bm->checkstart) && ((guildcase == FMM_id) || (guildcase == FMN_id)) && bm->newweek){
	 fprintf(llogfp, "time: %e, sp: %d, nat_mort (st: %e, mL: %e, mQ: %e): %e, pred_mort: %e\n",
	 bm->dayt, guildcase, starving* nums, mL*nums, mQ*nums*nums, nat_mort, pred_mort);
	 }
	 **/

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(
				llogfp,
				"Vert_Mortality outcomes: guildcase = %d, chrt = %d, age_mat = %d, nums = %e, starving = %e, mL = %e, mQ = %e, pred_mort = %e, nat_mort = %e, mortality = %e, SBtoDR = %.20e, FDStoDR = %.20e, waste = %.20e\n",
				guildcase, chrt, age_mat, nums, starving, mL, mQ, pred_mort, nat_mort, *mort, SBtoDR, FDStoDR, *waste);
	}


	return;

}

/**
 *	\brief Top level handling of vertebrates - putting all repetitive calls and
 *assignments here instead of Water_Column_Box and Epibenthic_Box()
 *
 */
double Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id, BoxLayerValues *boxLayerInfo, double DLsed, double DRsed, double DCsed,
		double **spPREYinfo, double **spGRAZEinfo, double ***spSPinfo) {
	double TotSP, E1_sp, E2_sp, E3_sp, E4_sp, avail_BB, PB_scale, BB_scale, VGrowth, VGrazelive, FRC_V, Vtotchrt, Vmortality, VreleaseNHchrt,
			VprodDLchrt, VprodDRchrt, biomass_correction;
	int flag_sp, active_sp, predcase_sp, cohort, sp;
	int do_level = 0;
	int habitat;
	int isGlobal = (FunctGroupArray[guildcase].diagTol == 2 && it_count == 1);
	double avail_Ice_Bact;

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(
				llogfp,
				"Do_Vertebrate_Living parameters: guildcase = %d, level_id = %d, PB_DL = %.20e, PB_DR = %.20e, BB_DL = %.20e, BB_DR = %.20e, DLsed = %.20e, DRsed = %.20e, DCsed = %.20e\n",
				guildcase, level_id, boxLayerInfo->PB_DL, boxLayerInfo->PB_DR, boxLayerInfo->BB_DL, boxLayerInfo->BB_DR, DLsed, DRsed, DCsed);
	}

	if (level_id == epi_id)
		do_level = 1;
	else if ((bm->current_layer != 0) || waterboundary)
		do_level = 1;

	flag_sp = (int) (FunctGroupArray[guildcase].speciesParams[flag_id]);
	active_sp = (int) (FunctGroupArray[guildcase].speciesParams[active_id]);
	predcase_sp = (int) (FunctGroupArray[guildcase].speciesParams[predcase_id]);

	TotSP = 0.0;

	if (flag_sp && active_sp && do_level) {
		/* Initialise cumulative quantities */

		E1_sp = FunctGroupArray[guildcase].speciesParams[E1_id];
		E2_sp = FunctGroupArray[guildcase].speciesParams[E2_id];
		E3_sp = FunctGroupArray[guildcase].speciesParams[E3_id];
		E4_sp = FunctGroupArray[guildcase].speciesParams[E4_id];

		PB_scale = FunctGroupArray[guildcase].speciesParams[PBscale_id];
		BB_scale = FunctGroupArray[guildcase].speciesParams[BBscale_id];

		/* Diagnostic information storage */
		boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostNH_id] = 0.0;
		boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDL_id] = 0.0;
		boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDR_id] = 0.0;
		boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDLsed_id] = 0.0;
		boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDRsed_id] = 0.0;

		/* If in epibenthic layer find availability of benthic groups in sediment */
		if (level_id != wc_id)
			Calculate_Sediment_Prey_Avail(bm, boxLayerInfo, guildcase, spPREYinfo, &avail_BB);
		else
			avail_BB = 0.0;

		/* If this is the top layer and ice is active allow grazing into the ice layer */
		if(bm->ice_on == TRUE){
			if(level_id == WC && bm->current_layer == bm->boxes[bm->current_box].nz - 1){
				Calculate_Ice_Prey_Avail(bm, boxLayerInfo, guildcase, spPREYinfo, &avail_Ice_Bact);
				/* for now ignoring the amount of ice bacteria available in ice - we are not scaling based on nutrient depth  so the avail_Ice_Bact value is ignore */
			}
		}

		/* Do fish feeding and mortality processes */
		for (cohort = 0; cohort < FunctGroupArray[guildcase].numCohorts; cohort++) {
			if ((spSPinfo[guildcase][cohort][SN_id] > bm->min_pool) && (spSPinfo[guildcase][cohort][DEN_id] > bm->min_dens)) {


				/* Note that only non-vertebrate prey read in here, vertebrate prey
				 dealt with directly in the Vertebrate_Activities() subroutine */

				Vertebrate_Activities(bm, boxLayerInfo, level_id, llogfp, guildcase, spSPinfo[guildcase][cohort][SN_id], spSPinfo[guildcase][cohort][RN_id],
						spSPinfo[guildcase][cohort][DEN_id], predcase_sp, cohort, E1_sp, E2_sp, E3_sp, E4_sp, PB_scale, avail_BB * BB_scale, spPREYinfo,
						spGRAZEinfo, spSPinfo, &VGrowth, &VGrazelive, &FRC_V, &Vtotchrt, &Vmortality, &VreleaseNHchrt, &VprodDLchrt, &VprodDRchrt);

				FunctGroupArray[guildcase].GrazeLive[cohort] = VGrazelive;
				FunctGroupArray[guildcase].grow[cohort][SN_id] = FRC_V * VGrowth;
				FunctGroupArray[guildcase].grow[cohort][RN_id] = VGrowth - FRC_V * VGrowth;
				FunctGroupArray[guildcase].dead[cohort] += Vmortality;
				TotSP += Vtotchrt;

				boxLayerInfo->DetritusProd[wc_id][DLdet_id] += VprodDLchrt;
				boxLayerInfo->DetritusProd[wc_id][DRdet_id] += VprodDRchrt;

				/* Bec add - check with Beth */
//				boxLayerInfo->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
//				boxLayerInfo->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];
//				boxLayerInfo->DetritusLost[SED][DRdet_id] += GRAZEinfo[RefDetIndex][SED];
//				boxLayerInfo->DetritusLost[SED][DLdet_id] += GRAZEinfo[LabDetIndex][SED];

				if(bm->track_atomic_ratio == TRUE){

					/* Keep track of P ratio in DR and DL */
					Gain_Element(bm, boxLayerInfo, wc_id, RefDetIndex, 0, guildcase, cohort, VprodDRchrt, level_id, isGlobal);
					Gain_Element(bm, boxLayerInfo, wc_id, LabDetIndex, 0, guildcase, cohort, VprodDLchrt, level_id, isGlobal);

					/* P release due to respiration and excretion*/
					//Calculate_Element_Release(bm, boxLayerInfo, guildcase, VreleaseNHchrt, wc_id, level_id);
				}


				boxLayerInfo->NutsProd[wc_id][NH_id] += VreleaseNHchrt;

				/* Update global fluxes */
				boxLayerInfo->DetritusProdGlobal[level_id][wc_id][DLdet_id] += VprodDLchrt;
				boxLayerInfo->DetritusProdGlobal[level_id][wc_id][DRdet_id] += VprodDRchrt;

//				boxLayerInfo->DetritusLostGlobal[level_id][wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
//				boxLayerInfo->DetritusLostGlobal[level_id][wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];
//
//				boxLayerInfo->DetritusLostGlobal[level_id][SED][DRdet_id] += GRAZEinfo[RefDetIndex][SED];
//				boxLayerInfo->DetritusLostGlobal[level_id][SED][DLdet_id] += GRAZEinfo[LabDetIndex][SED];

				boxLayerInfo->NutsProdGlobal[level_id][wc_id][NH_id] += VreleaseNHchrt;

				/* Update the invertebrate eaten values  - the vertebrates have already been handled in Partition_Grazed_Fish. */
				for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++) {
					for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
						if(GRAZEinfo[sp][habitat] > 0){
							if (FunctGroupArray[sp].isVertebrate == FALSE) {
								FunctGroupArray[sp].preyEaten[0][habitat] += GRAZEinfo[sp][habitat];
								FunctGroupArray[sp].preyEatenGlobal[0][level_id][habitat] += GRAZEinfo[sp][habitat];


								/**
								if((sp == bm->which_check) && (GRAZEinfo[sp][habitat] > 0)){
									fprintf(llogfp,"box%d-%d guildcase %s-%d eating %s-%d habitat: %d preyEaten: %Le, preyEatenGlobal: %Le grazeinfo: %.20e\n",
											bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, cohort, FunctGroupArray[sp].groupCode, 0,
											habitat, FunctGroupArray[sp].preyEaten[0][habitat],
											FunctGroupArray[sp].preyEatenGlobal[0][level_id][habitat],
											GRAZEinfo[sp][habitat]);
								}
								**/


								if(bm->track_atomic_ratio == TRUE && FunctGroupArray[sp].groupType != LAB_DET && FunctGroupArray[sp].groupType != REF_DET){

									/* Only account for loss of element in prey - gain in predator is handled when we calculate the growth value. */
									Loose_Element_From_Prey(bm, boxLayerInfo, habitat, sp, 0, GRAZEinfo[sp][habitat], level_id, isGlobal);
								}

							}
							biomass_correction = Get_Biomass_Correction(bm, sp, level_id);
							bm->calcMnumPerPred[sp][guildcase][current_id] += (GRAZEinfo[sp][habitat] * biomass_correction);
							bm->calcTrackedMort[sp][0][0][ongoingM2_id] += (GRAZEinfo[sp][habitat] * biomass_correction * FunctGroupArray[sp].speciesParams[Mdt_id]);
							bm->calcTrackedPredMort[sp][0][0][guildcase][ongoing_id] += (GRAZEinfo[sp][habitat] * biomass_correction * FunctGroupArray[sp].speciesParams[Mdt_id]);

							/*
							 if((bm->dayt > 100.0)& (bm->current_box == 7)){
							 fprintf(llogfp,"Time: %e, it_count: %d, calcM-%s-pred%s: %e, GRAZEinfo: %e bm->INVERT_PREYeaten: %e bm->INVERT_PREYeatenGlobal: %e (sp: %d, availfish: %d)\n",
							 bm->dayt, it_count, FunctGroupArray[guild].groupCode[prey], FunctGroupArray[guildcase].groupCode, bm->calcMnumPerPred[prey][guildcase][current_id], GRAZEinfo[sp], bm->INVERT_PREYeaten[sp], bm->INVERT_PREYeatenGlobal[level_id][sp], sp, availfish_id);
							 }
							 */

						}
					}
				}

				/* Diagnostic information storage */
				boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostNH_id] += VreleaseNHchrt;
				boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDL_id] += VprodDLchrt - spGRAZEinfo[LabDetIndex][wc_id];
				boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDR_id] += VprodDRchrt - spGRAZEinfo[RefDetIndex][wc_id];
				boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDLsed_id] += -spGRAZEinfo[LabDetIndex][sed_id];
				boxLayerInfo->DebugInfo[guildcase][level_id][DiagnostDRsed_id] += -spGRAZEinfo[RefDetIndex][sed_id];
			} else {
				FunctGroupArray[guildcase].grow[cohort][SN_id] = 0.0;
				FunctGroupArray[guildcase].grow[cohort][RN_id] = 0.0;
				FunctGroupArray[guildcase].dead[cohort] += 0.0;
				FunctGroupArray[guildcase].GrazeLive[cohort] = 0.0;
			}

		}
	} else {
		TotSP = 0.0;

		for (cohort = 0; cohort < FunctGroupArray[guildcase].numCohorts; cohort++) {
			FunctGroupArray[guildcase].grow[cohort][SN_id] = 0.0;
			FunctGroupArray[guildcase].grow[cohort][RN_id] = 0.0;
			FunctGroupArray[guildcase].dead[cohort] += 0.0;
			FunctGroupArray[guildcase].GrazeLive[cohort] = 0.0;

			if (flag_sp)
				TotSP += (spSPinfo[guildcase][cohort][SN_id] + spSPinfo[guildcase][cohort][RN_id]) * spSPinfo[guildcase][cohort][DEN_id] / bm->cell_vol;
		}
	}

	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		fprintf(llogfp, "Do_Vertebrate_Living %d\n", guildcase);
		Print_Eat_Diagnostics(bm, logfp, guildcase, level_id, 2);
		Print_Eat_Diagnostics(bm, logfp, guildcase, level_id, 1);
	}

	/* Calculate the total numbers to return */
	TotSP = TotSP * bm->X_CN * mg_2_tonne;
	return TotSP;
}

/**
 *	\brief Vertebrate activity routine (i.e. growth, feeding, mortality etc)
 *
 */
void Vertebrate_Activities(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, FILE *llogfp, int guildcase, double SN, double RN, double NUMS, int predcase,
		int chrt, double E1_sp, double E2_sp, double E3_sp, double E4_sp, double PB_scale, double BB_scale, double **spPREYinfo, double **spGRAZEinfo,
		double ***spSPinfo, double *Growth, double *GrazeLive, double *FRCsp, double *Tot_sp, double *Mort, double *ReleaseNH, double *ProdnDL, double *ProdnDR) {
	int fisheater, catcheater, flagdem, i, sp_feed_while_spawn, sp_spawn_now;
	double C_sp, mum_sp, KL_sp, KU_sp, pR_sp, FDM_sp, FDG_sp, FDL_sp, Weight, FDGDL_sp, Density, Biomass, vl_sp = 1.0, ht_sp = 1.0, preyfish, eatfish, FDGDR_sp, eatBact,
			sp_Growth, Resp, FRC_sp, sp_Mortality, sp_Wastes, Mort_biomass, preycatch, eatcatch, sp_GrazePlant, SPgrazeDR, SPgrazeDL, eatBactBB, eatBactPB,
			sp_mat_pcnt;
	int habitat, preyID, h;
	double dummy = MAXDOUBLE;
	double overwinter_leave = 0.0;
	double overwinter_return = 0.0;
	double growth_scalar = Ecology_Get_Growth_Scalar(bm, guildcase, chrt);
	double eatIceBact;

	*Growth = 0;
	*GrazeLive = 0;
	*FRCsp = 0;
	*Tot_sp = 0;
	*Mort = 0;
	*ReleaseNH = 0;
	*ProdnDL = 0;
	*ProdnDR = 0;
	preycatch = 0;

	if (!bm->flagfishrates) {
		C_sp = FunctGroupArray[guildcase].SP_C[chrt];
		mum_sp = FunctGroupArray[guildcase].scaled_mum[chrt];
	} else {
		C_sp = (SN + RN) * FunctGroupArray[guildcase].SP_C[chrt];
		mum_sp = (SN + RN) * FunctGroupArray[guildcase].scaled_mum[chrt];
	}

	/* Apply growth scalar */
	mum_sp = mum_sp * growth_scalar;

	KL_sp = FunctGroupArray[guildcase].speciesParams[KL_id];
	KU_sp = FunctGroupArray[guildcase].speciesParams[KU_id];
	pR_sp = FunctGroupArray[guildcase].speciesParams[pR_id];
	FDM_sp = FunctGroupArray[guildcase].speciesParams[FDMort_id];
	FDL_sp = FunctGroupArray[guildcase].speciesParams[FDL_id];
	FDG_sp = FunctGroupArray[guildcase].speciesParams[FDG_id];
	FDGDL_sp = FunctGroupArray[guildcase].speciesParams[FDGDL_id];
	FDGDR_sp = FunctGroupArray[guildcase].speciesParams[FDGDR_id];
	flagdem = (int) (FunctGroupArray[guildcase].speciesParams[flagdem_id]);
	fisheater = (int) (FunctGroupArray[guildcase].speciesParams[fisheater_id]);
	catcheater = (int) (FunctGroupArray[guildcase].speciesParams[catcheater_id]);
	sp_feed_while_spawn = (int) (FunctGroupArray[guildcase].speciesParams[feed_while_spawn_id]);
	sp_spawn_now = (int) (FunctGroupArray[guildcase].speciesParams[spawn_now_id]);

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Vertebrate_Activities: guildcase = %d, chrt = %d, C_sp = %e, mum_sp = %e, sp_spawn_now = %d, E1_sp = %e, E2_sp = %e, E3_sp = %e, E4_sp = %e, FDG_sp = %e\n",
				guildcase, chrt, C_sp, mum_sp, sp_spawn_now, E1_sp, E2_sp, E3_sp, E4_sp, FDG_sp );
	}

	if (sp_spawn_now)
		sp_mat_pcnt = FunctGroupArray[guildcase].scaled_FSPB[chrt];
	else
		sp_mat_pcnt = 0.0;

	//	/fprintf(llogfp, "sp_mat_pcnt = %e\n", sp_mat_pcnt);

	/* Local biomass for the cohort */
	Weight = SN + RN;
	Density = NUMS / bm->cell_vol;
	Biomass = Weight * Density;

	if (Biomass < 0)
		quit(
				"biomass of vertebrate group %d, cohort %d is negative on day %e, in box %d with weight = %e (sn = %e, rn = %e) and density = %e (nums = %e, vol = %e) \n",
				guildcase, chrt, bm->dayt, bm->current_box, Weight, SN, RN, Density, NUMS, bm->cell_vol);
	*Tot_sp = Biomass;

	/* Feeding */
	if (predcase > 4)
		Determine_Fish_Feeding_Prms(bm, guildcase, SN, RN, &vl_sp, &ht_sp);
	else if (predcase == 3) {
		quit("Invalid predcase for a vertebrate\n");
	} else {
		vl_sp = 1.0;
		ht_sp = 1.0;
	}

	if (flagdem)
		vl_sp = vl_sp * 0.5;

	//TODO: Change this so a fish and catch eaten is calculated per species.
	if (fisheater)
		Avail_Fish(bm, llogfp, guildcase, chrt, SN, &preyfish, spSPinfo);
	else
		preyfish = 0.0;

	/* Work out how much catch this group will steal */
	if (catcheater && bm->flag_fisheries_on)
		Avail_Catch(bm, guildcase, chrt, SN, &preycatch, spSPinfo, llogfp);
	else
		preycatch = 0.0;

	PREYinfo[availfish_id][wc_id] = preyfish;
	PREYinfo[availcatch_id][wc_id] = preycatch;

	Eat(bm, llogfp, predcase, guildcase, chrt, Density, C_sp, mum_sp, KL_sp, KU_sp, vl_sp, ht_sp, E1_sp, E2_sp, E3_sp, E4_sp, sp_feed_while_spawn,
			sp_spawn_now, sp_mat_pcnt, spPREYinfo, spGRAZEinfo);

	eatfish = spGRAZEinfo[availfish_id][wc_id];
	eatcatch = spGRAZEinfo[availcatch_id][wc_id];

	/**
	if(guildcase == 16 && chrt == 0)
		 fprintf(llogfp,"Time: %e box%d-%d %s-%d, preyfish: %e eatfish: %e, eatcatch= %e\n",
		bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, preyfish, eatfish, eatcatch);
	**/

	if (fisheater)
		Partition_Grazed_Fish(bm, boxLayerInfo, habitatType, guildcase, chrt, SN, preyfish, eatfish, spSPinfo, llogfp);
	if (catcheater)
		Partition_Grazed_Catch(bm, guildcase, chrt, SN, preycatch, eatcatch, spSPinfo, llogfp);

	eatBactPB = 0;
	eatBactBB = 0.0;
	eatIceBact = 0.0;

	/* Add labile det */
	eatBactPB += spGRAZEinfo[LabDetIndex][wc_id] * boxLayerInfo->PB_DL / (spPREYinfo[LabDetIndex][wc_id] + small_num);
	eatBactBB += spGRAZEinfo[LabDetIndex][sed_id] * boxLayerInfo->BB_DL / (spPREYinfo[LabDetIndex][sed_id] + small_num);

	if(bm->ice_on == TRUE){

		/* Should we check the other habitats? Can ice bacteria be in the water column? What happens when we get melt? */
		eatIceBact += spGRAZEinfo[LabDetIndex][ice_id] * boxLayerInfo->ICEB_DL / (spPREYinfo[LabDetIndex][ice_id] + small_num);
		eatIceBact += spGRAZEinfo[RefDetIndex][ice_id] * boxLayerInfo->ICEB_DR / (spPREYinfo[RefDetIndex][ice_id] + small_num);
	}

	/* Add ref det */
	eatBactPB += spGRAZEinfo[RefDetIndex][wc_id] * boxLayerInfo->PB_DR / (spPREYinfo[RefDetIndex][wc_id] + small_num);
	eatBactBB += spGRAZEinfo[RefDetIndex][sed_id] * boxLayerInfo->BB_DR / (spPREYinfo[RefDetIndex][sed_id] + small_num);

	eatBactPB = eatBactPB * PB_scale;
	eatBactBB = eatBactBB * BB_scale;

	SPgrazeDR = 0.0;
	SPgrazeDL = 0.0;

	for (habitat = wc_id; habitat <  bm->num_active_habitats; habitat++) {
		SPgrazeDR += spGRAZEinfo[RefDetIndex][habitat];
		SPgrazeDL += spGRAZEinfo[LabDetIndex][habitat];
	}

	spGRAZEinfo[pelagicBactIndex][wc_id] = eatBactPB;
	spGRAZEinfo[SedBactIndex][sed_id] = eatBactBB;
	eatBact = eatBactPB + eatBactBB;

	sp_GrazePlant = 0.0;

	for (i = 0; i < bm->K_num_tot_sp; i++) {
#ifdef ORIGINAL_GROUP_ORDER
	preyID = groupEatOrder[i];
	if(preyID == -1)
	continue;
#else
	preyID = i;
#endif
		if (FunctGroupArray[preyID].isPrimaryProducer == TRUE) {
			for (h = wc_id; h <  bm->num_active_habitats; h++) {


				/* so so fuggly  - In for testing with original code.*/
				if(strcmp(FunctGroupArray[preyID].groupCode, "MB") == 0){
					if(h == wc_id)
						habitat = sed_id;
					else if(h == sed_id){
						habitat = wc_id;
					}
					else{
						habitat = h;
					}
				}
				else{
					habitat = h;
				}

				/* if this prey is epibenthic scale to get units in m^2 not m^3*/
				if (FunctGroupArray[preyID].habitatType == EPIFAUNA){
					sp_GrazePlant += spGRAZEinfo[preyID][habitat] / smLayerThick;

				}else{
					sp_GrazePlant += spGRAZEinfo[preyID][habitat];
				}
			}
		}
	}


	FunctGroupArray[guildcase].GrazeLive[chrt] += eatBact;

	/**/
	if (_isnan(FunctGroupArray[guildcase].GrazeLive[chrt])) {
		fprintf(llogfp, "%s, sp_GrazeLive: %Le, spGRAZEinfo[DC][sed_id]: %e, spGRAZEinfo[DC][wc_id]: %e, eatfish: %e, eatcatch: %e, eatBact: %e\n",
				FunctGroupArray[guildcase].groupCode, FunctGroupArray[guildcase].GrazeLive[chrt], spGRAZEinfo[CarrionIndex][sed_id],
				spGRAZEinfo[CarrionIndex][wc_id], eatfish, eatcatch, eatBact);

		/* Print the diagnostic grazing information to the log file */
		Print_Diagnostic_Grazing(bm, llogfp, guildcase, spGRAZEinfo);
	}
	/**/


	*GrazeLive = FunctGroupArray[guildcase].GrazeLive[chrt];

#ifndef VERTS_TURN_OFF_GROWTH

	sp_Growth = growth_scalar * (E1_sp * (FunctGroupArray[guildcase].GrazeLive[chrt] - sp_GrazePlant)
			+ E2_sp * sp_GrazePlant
			+ E3_sp * SPgrazeDL
			+ E4_sp * SPgrazeDR);


	/* Track growth due to non-vertebrates - vertebrates are handled in Partition_Grazed_fish */
	if(bm->track_atomic_ratio == TRUE){
		Vertebrates_Transfer_To_Pred(bm, boxLayerInfo, spGRAZEinfo, guildcase, chrt, growth_scalar, E1_sp, E2_sp, E3_sp, E4_sp, SPgrazeDL, SPgrazeDR, WC, Density);
	}
#else
	sp_Growth = growth_scalar *  0;

#endif
	/*
	//if(strcmp(FunctGroupArray[guildcase].groupCode, "FMM") == 0){
	//if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
	if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox) && (chrt < 1)) {
		fprintf(bm->logFile, "%s:%d Vert Activities. GrazeLive = %.20Le, grazePlant = %.20e, grazeDL = %.20e, grazeDR = %.20e\n", FunctGroupArray[guildcase].groupCode,
				chrt, FunctGroupArray[guildcase].GrazeLive[chrt], sp_GrazePlant, SPgrazeDL, SPgrazeDR);
	}
	*/

	if (flagresp) {
		Fish_Respiration(bm, guildcase, SN, RN, Density, &Resp);
	} else {
		Resp = 0.0; /* Turning off respiration means the fish model
		 is essentially/very similar to a Deriso-Schnute */
	}

	*Growth = (sp_Growth - Resp) / (Density + small_num);
	Partition_Weight(guildcase, pR_sp, SN, RN, &FRC_sp, llogfp);
	*FRCsp = FRC_sp;

	/**/
	if (!(_finite(*Growth))) {
		fprintf(llogfp, "%s, Growth: %e, Resp: %e, Density: %e\n", FunctGroupArray[guildcase].groupCode, sp_Growth, Resp, Density);
		/* Print the diagnostic grazing information to the log file */
		Print_Diagnostic_Grazing(bm, llogfp, guildcase, spGRAZEinfo);
	}

	/*
	if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox) && (chrt < 1)) {
		fprintf(llogfp, "Time: %e, %s-%d, Growth: %e, Resp: %e, Density: %e\n",
			bm->dayt, FunctGroupArray[guildcase].groupCode, chrt, sp_Growth, Resp, Density);
	}

	*/
	assert((_finite(*Growth)));

	Vert_Mortality(bm, guildcase, chrt, SN, Biomass, Density, Weight, &sp_Mortality, &sp_Wastes, llogfp);
	Mort_biomass = sp_Mortality * Weight / bm->cell_vol;

	/**
	 if((bm->newmonth) && (bm->which_check == guildcase)){
		 fprintf(llogfp,"Time: %e, box%d-%d, %s-%d, sp_mort: %e, Mort_biomass = %e\n",
				 bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, sp_Mortality, Mort_biomass);
	 }
	 **/

	/* Check whether overwintering or not */
	FunctGroupArray[guildcase].speciesParams[overwintering_id] = Check_OverWintering(bm, llogfp, guildcase);
	if(FunctGroupArray[guildcase].speciesParams[overwintering_id] > 0)
		Encystment(bm, llogfp, guildcase, NUMS, dummy, &overwinter_return, &overwinter_leave);  // Enter nutrients as MAXDOUBLE as invertebrate consumers don't trigger on this
	else {
		overwinter_return = 0.0;
		overwinter_leave = 0.0;
	}

	*Mort = sp_Mortality + overwinter_leave - overwinter_return;  /* Returning animals would lead to negative mortality
	 (so potential bug source if things go awry and overwintering not really happening, will need to keep an eye on this */

	/*
	if((guildcase == bm->which_check) && (bm->checkbox == bm->current_box)) {
		fprintf(llogfp,"Time: %e box%d-%d %s-%d, NUMS: %e, Mort: %e, sp_Mort: %e, leave: %e, return: %e\n",
			bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, NUMS, (*Mort), sp_Mortality, overwinter_leave, overwinter_return);
	}
	*/

	*ReleaseNH = Mort_biomass * (1.0 - FDM_sp) + FunctGroupArray[guildcase].GrazeLive[chrt] * (1.0 - E1_sp) * (1.0 - FDG_sp) + sp_GrazePlant
			* (1.0 - E2_sp) * (1.0 - FDG_sp) + SPgrazeDL * (1.0 - E3_sp) * (1.0 - FDGDL_sp) + SPgrazeDR * (1.0 - E4_sp) * (1.0 - FDGDR_sp) + Resp;
	*ProdnDL = (FunctGroupArray[guildcase].GrazeLive[chrt] * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp + SPgrazeDL * (1.0
			- E3_sp) * FDGDL_sp + SPgrazeDR * (1.0 - E4_sp) * FDGDR_sp + Mort_biomass * FDM_sp) * FDL_sp;
	*ProdnDR = (FunctGroupArray[guildcase].GrazeLive[chrt] * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp + SPgrazeDL * (1.0
			- E3_sp) * FDGDL_sp + SPgrazeDR * (1.0 - E4_sp) * FDGDR_sp + Mort_biomass * FDM_sp) * (1.0 - FDL_sp) + sp_Wastes;

	/**
	assert((_finite(*ReleaseNH)));
	//if(!(_finite(*ReleaseNH)) || !(_finite(*Mort))){
	if ((bm->dayt > bm->checkstart) && (bm->debug == debug_deposit) && ((strcmp(FunctGroupArray[guildcase].groupCode, "FMM") == 0) || (strcmp(
		FunctGroupArray[guildcase].groupCode, "FMN") == 0))) {
		fprintf(llogfp, "Time: %e Box%d-%d %s, Growth: %.20e, GrazeLive: %.20e, FRCsp: %.20e, Tot_sp: %.20e, Mort: %.20e (%.20e), ReleaseNH: %.20e, ProdnDL: %.20e, ProdnDR: %.20e\n",
				bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, *Growth, *GrazeLive, *FRCsp, *Tot_sp, *Mort, Mort_biomass,
				*ReleaseNH, *ProdnDL, *ProdnDR);
		fprintf(
				llogfp,
				"%s Density: %.20e, sp_Growth: %.20e, E1_sp: %.20e, sp_GrazeLive: %Le, E2_sp: %.20e, sp_GrazePlant: %.20e, E3_sp: %.20e, eatlabdet: %.20e, E4_sp: %.20e, eatrefdet: %.20e, Resp: %.20e\n",
				FunctGroupArray[guildcase].groupCode, Density, sp_Growth, E1_sp, FunctGroupArray[guildcase].GrazeLive[chrt], E2_sp, sp_GrazePlant,
				E3_sp, SPgrazeDL, E4_sp, SPgrazeDR, Resp);
		// Print the diagnostic grazing information to the log file
		//Print_Diagnostic_Grazing(bm, llogfp, guildcase, spGRAZEinfo);

	}
	**/

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp,
				"Vertebrate_Activities outcomes: guildcase = %d, chrt = %d, eatBactPB = %.20e, eatBactBB = %.20e, GrazeLive = %.20e, Growth = %.20e, FRCsp = %.20e, Mort = %.20e, ReleaseNH = %.20e, ProdnDL = %.20e, ProdnDR = %.20e\n",
				guildcase, chrt, eatBactPB, eatBactBB, *GrazeLive, *Growth, *FRCsp, *Mort, *ReleaseNH, *ProdnDL, *ProdnDR);
	}

	return;
}

/**
 *
 *	Note that spawning and recruitment are envisaged as working like:
 *	1. Is date = to date spawn/mate? (Time_Spawn)
 *	2  Young spend Recruit_Time days in gestation + weaning or as larvae in the plankton
 *	3  After day (Time_Spawn + Recruit_Time) then for the next Recruit_Period days
 *	recruits come in with a density from vector KDENR (one entry for each day of
 *	the recruit period) - i.e. at the very least those represented explicitly
 *	are the young individuals with almsot adult behvaiour adult like behaviour
 *	(so born or settled etc etc no zygotes etc).
 *
 *	Note: that also added a little variation to this by adding random number
 *	to Time_Spawn (+/-14days) and Recruit_Time (+/- 5 days)
 *
 */
void Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz, double *localWCTracers, FILE *llogfp) {

	int Dayj, cohort, num_cohorts, species, flagSP, recruit_sp, spmig, ij, migi, sp_active, layerk, diffdeep, k, i, need_update, fished_chrt,
			flagdem, localised_recruit, flagmother, stock_id, maxstock_id, do_debug, nc, this_none_left, last_none_left, diff, relk, pid, recruit_outside,
			envforceid, tsrecruitid, vids, vidr, vidd, age_mat, need_recupdate, sp_ddepend_move, senesce_on, recruiting_now, need_matupdate, spmigrate,
			ok_to_go_on, sp_q10eff, juv_mig_status, adult_mig_status, update_as_normal, migstock_id, mxk, allowed_to_spawn, boxkey_id;
	double TotSpawn, lostden, dennow, CHLa, KSPA_sp, FSP_sp, enviro_force, coming_SPden, BHalpha_sp, temprec = 0, BHbeta_sp, KWSR_sp, KWRR_sp, recover_mult_sp,
			recover_start_sp, PP_sp, sp_log_mult, p_ageup = 0, recruitSPden, plankton, step1, step2, KDENR_sp, sumnzj1, sumnzj2,
			vertdistrib, temp_sensitive_sp, yoysum = 0, Ralpha_sp, Rbeta_sp, starting_num, new_num, sp_AgeSize, mignum, MigIndSpawn, amt, mignum_actual,
			sp_AgeClassSize, min_spawntemp_sp, max_spawntemp_sp, li_a, li_b, wi, w_on_a, li, Wgt, jack_SSB, jack_B, jack_a, recruitment_scalar;

	double *IndSpawn = Util_Alloc_Init_1D_Double(bm->K_num_max_cohort, 0.0);
	int pred;
    int stocking_sp;

	if (verbose > 1)
		printf("Doing vertebrate reproduction\n");

	/*******************************************************************************
	 Get initial values for vertebrate vectors
	 */
	Set_VERTinfo(bm, localWCTracers, llogfp);

	CHLa = localWCTracers[Chl_a_i];

	if (bm->debug && bm->which_check < bm->K_num_tot_sp && ((FunctGroupArray[bm->which_check].isVertebrate == TRUE) && ((bm->debug == debug_general)
			|| ((bm->debug == debug_age) && (bm->TofY >= Age_Now[bm->which_check] - 1) && (bm->TofY <= Age_Now[bm->which_check] + 1)) || (bm->debug
			== debug_spawn) || (bm->debug == debug_recruit)) && (bm->dayt >= bm->checkstart)))
		do_debug = 1;
	else
		do_debug = 0;
	//do_debug = 1;

	if (do_debug && (bm->debug != debug_recruit) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox))) {
		fprintf(llogfp, "day: %e, box: %d, layer %d\n", bm->dayt, bm->current_box, bm->current_layer);
		for (cohort = 0; cohort < FunctGroupArray[bm->which_check].numCohorts; cohort++) {
			fprintf(llogfp, "%s reprod vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n", FunctGroupArray[bm->which_check].groupCode, cohort,
					VERTinfo[bm->which_check][cohort][SN_id], cohort, VERTinfo[bm->which_check][cohort][RN_id], cohort,
					VERTinfo[bm->which_check][cohort][DEN_id]);
		}
	}



	/* Plankton in this sense represents the plankton groups that are really
	 fish larvae or feed on by fish larvae */
	//TODO Check with beth about generalising this.


	plankton = 0.0;

	for (species = 0; species < bm->K_num_tot_sp; species++) {
		if(FunctGroupArray[species].speciesParams[flag_id] == TRUE){
			if (FunctGroupArray[species].isVertebrate == TRUE) {
				for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
					for (i = 0; i < 3; i++)
						shiftVERT[species][cohort][i] = 0.0;
				}
				shiftVERTON[species] = 0;
			}

			/* Calculate the plankton value */
			if (FunctGroupArray[species].groupType == LG_PHY ||
					FunctGroupArray[species].groupType == LG_ZOO ||
					FunctGroupArray[species].groupType == MED_ZOO ||
					FunctGroupArray[species].groupType == SM_ZOO) {
				plankton += localWCTracers[FunctGroupArray[species].totNTracers[0]];
			}
		}
	}

	recruitSPden = 0;

	for (species = 0; species < bm->K_num_tot_sp; species++) {
		if (FunctGroupArray[species].speciesParams[flag_id] == TRUE && FunctGroupArray[species].isVertebrate == TRUE) {

			if ((bm->which_check == species) && (bm->current_box == bm->checkbox))
				do_debug = 1;
			else
				do_debug = 0;

			/* Define num_cohorts = FunctGroupArray[species].numCohorts so that when use it as index to call
			 value from vector have already corrected for the fact index starts at 0 not 1.
			 */

			num_cohorts = FunctGroupArray[species].numCohorts - 1;
			/* Parameter values */
			spmig = species;

			spmigrate = (int) (FunctGroupArray[species].speciesParams[num_migrate_id]);
			flagSP = (int) (FunctGroupArray[species].speciesParams[flag_id]);
			sp_active = (int) (FunctGroupArray[species].speciesParams[flagactive_id]);
			temp_sensitive_sp = (int) (FunctGroupArray[species].speciesParams[flagtempsensitive_id]);
			sp_q10eff = (int) FunctGroupArray[species].speciesParams[flagq10eff_id];
			min_spawntemp_sp = FunctGroupArray[species].speciesParams[min_spawn_temp_id];
			max_spawntemp_sp = FunctGroupArray[species].speciesParams[max_spawn_temp_id];
			KSPA_sp = FunctGroupArray[species].speciesParams[KSPA_id];
			FSP_sp = FunctGroupArray[species].speciesParams[FSP_id];
			recruit_sp = (int) (FunctGroupArray[species].speciesParams[flagrecruit_id]);
			BHalpha_sp = FunctGroupArray[species].speciesParams[BHalpha_id];
			BHbeta_sp = FunctGroupArray[species].speciesParams[BHbeta_id];
			recover_mult_sp = FunctGroupArray[species].speciesParams[recover_mult_id];
			recover_start_sp = FunctGroupArray[species].speciesParams[recover_start_id];
			KWSR_sp = FunctGroupArray[species].speciesParams[KWSR_id];
			KWRR_sp = FunctGroupArray[species].speciesParams[KWRR_id];
			PP_sp = FunctGroupArray[species].speciesParams[PP_id];
			sp_log_mult = FunctGroupArray[species].speciesParams[log_mult_id];
			Ralpha_sp = FunctGroupArray[species].speciesParams[Ralpha_id];
			Rbeta_sp = FunctGroupArray[species].speciesParams[Rbeta_id];
			sp_AgeClassSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];
			sp_AgeSize = FunctGroupArray[species].speciesParams[AgeClassSize_id];
			flagdem = (int) (FunctGroupArray[species].speciesParams[flagdem_id]);
			localised_recruit = (int) (FunctGroupArray[species].speciesParams[flaglocalrecruit_id]);
			flagmother = (int) (FunctGroupArray[species].speciesParams[flagmother_id]);
			maxstock_id = (int) (FunctGroupArray[species].speciesParams[numstock_id]);
			envforceid = (int) (FunctGroupArray[species].speciesParams[envforce_id]);
			tsrecruitid = (int) (FunctGroupArray[species].speciesParams[tsrecruit_id]);
			age_mat = (int) (FunctGroupArray[species].speciesParams[age_mat_id]);
			sp_ddepend_move = (int) (FunctGroupArray[species].speciesParams[ddepend_move_id]);

			/* ID stock recruits to enter - assume stock fidelity (i.e. add to adult stock
			 that spawned them */
			diff = bm->wcnz - bm->boxes[bm->current_box].nz;
			relk = bm->current_layer + diff;
			stock_id = Util_Get_Current_Stock_Index(bm, species, bm->current_box, relk);

			KDENR_sp = KDENR[species][stock_id];

			/* If species has no temporal preference then spawn and age update in day */
			if (sp_active == 2) {
				if (bm->flagday)
					sp_active = 1;
				else
					sp_active = 0;
			} else if ((sp_active == bm->flagday) || (bm->dt >= 86400.0)) {
				sp_active = 1;
			} else {
				sp_active = 0;
			}

			need_update = 0;
			need_matupdate = 0;
			need_recupdate = 0;
			if (flagSP && sp_active) {

				recruiting_now = 0;
				shiftVERTON[species] = 0;
				recruitSPden = 0.0;

				/** Spawning **/

				/* If no embryos there can be no recruits */
				this_none_left = 1;
				last_none_left = 1;
				for (i = 0; i < maxstock_id; i++) {
					if (VERTembryo[species][i] > 0.0)
						this_none_left = 0;
					if (VERTembryoOld[species][i] > 0.0)
						last_none_left = 0;
				}
				if (this_none_left)
					num_recruits[bm->current_box][wclayer][species] = 0.0;
				if (last_none_left) {
					num_recruits_old[bm->current_box][wclayer][species] = 0.0;
				}

				/* Reset larval values */
				if (bm->TofY == Spawn_Now[species] - 2) {
					if (readytospawn[species] > 1)
						readytospawn[species] = 1;
				}
				if (bm->TofY == Spawn_Now[species] - 1) {
					if (readytospawn[species] == 1) {
						for (i = 0; i < maxstock_id; i++) {
							VERTembryo[species][i] = 0.0;
							totrecruit[species][i] = 0.0;
						}
					}
				}

				if (do_debug && (bm->which_check == species)) {
					fprintf(llogfp, "Spawn_Now[%s] = %d, Wrap[%d] = %d\n", FunctGroupArray[species].groupCode, Spawn_Now[species], species, Wrap[species]);
				}

				if (bm->TofY == Spawn_Now[species]) {
					TotSpawn = 0.0;

					/* If spawn outside model and in first dynamic box then add
					 in spawning due to migrants */
					if ((localised_recruit == external_reprod) && ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer))) {
						for (ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
							for (cohort = num_cohorts; cohort >= 0; cohort--) {

								allowed_to_spawn = 1;

								/* for those species with size-based age of maturity, check teh age class is big enough to spawn */
								Wgt = Migration[spmig][ij][cohort][SN_id] + Migration[spmig][ij][cohort][RN_id];
								li_a = FunctGroupArray[species].speciesParams[li_a_id];
								li_b = 1.0 / (FunctGroupArray[species].speciesParams[li_b_id] + small_num);
								wi = (Wgt * k_wetdry * bm->X_CN) / 1000.0;
								w_on_a = wi / (li_a + small_num);
								li = pow(w_on_a, li_b);
								if (li < FunctGroupArray[species].speciesParams[min_li_mat_id]) {
									allowed_to_spawn = 0;
								}

								if (!allowed_to_spawn) // If not big enough to spawn skip ahead
									continue;

								MigIndSpawn = FunctGroupArray[species].scaled_FSPB[cohort]
										* Ecology_Spawn(species, KSPA_sp, FSP_sp, Migration[spmig][ij][cohort][SN_id], Migration[spmig][ij][cohort][RN_id],
												FunctGroupArray[species].scaled_FSPB[cohort], llogfp);
								TotSpawn += MigIndSpawn * Migration[species][ij][cohort][DEN_id];
								Migration[species][ij][cohort][RN_id] -= MigIndSpawn;

								/* If semelparous reproduction */
								if (flagmother < 0)
									Migration[species][ij][cohort][DEN_id] *= (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]);

							}

							/**/
							if (do_debug && (bm->which_check == species)) {
								fprintf(llogfp, "Time: %e, %s spawned (%e)\n", bm->dayt, FunctGroupArray[species].groupCode, TotSpawn);
							}
							/**/
						}
					}

					for (cohort = num_cohorts; cohort >= 0; cohort--) {
						allowed_to_spawn = 1;

						/* for those species with size-based age of maturity, check teh age class is big enough to spawn */
						Wgt = VERTinfo[species][cohort][SN_id] + VERTinfo[species][cohort][RN_id];
						li_a = FunctGroupArray[species].speciesParams[li_a_id];
						li_b = 1.0 / (FunctGroupArray[species].speciesParams[li_b_id] + small_num);
						wi = (Wgt * k_wetdry * bm->X_CN) / 1000.0;
						w_on_a = wi / (li_a + small_num);
						li = pow(w_on_a, li_b);
						if (li < FunctGroupArray[species].speciesParams[min_li_mat_id]) {
							allowed_to_spawn = 0;
						}

						if (!allowed_to_spawn) // If not big enough to spawn skip ahead
							continue;

						/* Animals in this box spawn */
						IndSpawn[cohort] = FunctGroupArray[species].scaled_FSPB[cohort] * Ecology_Spawn(species, KSPA_sp, FSP_sp, VERTinfo[species][cohort][SN_id],
								VERTinfo[species][cohort][RN_id], FunctGroupArray[species].scaled_FSPB[cohort], llogfp);
						TotSpawn += IndSpawn[cohort] * VERTinfo[species][cohort][DEN_id];

						if (do_debug && (bm->which_check == species)) {
							fprintf(llogfp, "Time: %e, %s TotSpawn: %e, IndSpawn[%d]: %e, DEN: %e, FSPB: %e, SN: %e, RN: %e, FSP: %e, KSPA: %e\n", bm->dayt,
									FunctGroupArray[species].groupCode, TotSpawn, cohort, IndSpawn[cohort], VERTinfo[species][cohort][DEN_id],
									FunctGroupArray[species].scaled_FSPB[cohort], VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id], FSP_sp, KSPA_sp);
						}

						/* If semelparous reproduction */
						if (flagmother < 0) {
							/* In case need to do aging correct adult abundance directly */
							VERTinfo[species][cohort][DEN_id] *= (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]);

							/* If not at same time aging then need to update the shift values */
							shiftVERT[species][cohort][DEN_id] = (1.0 - FunctGroupArray[species].scaled_FSPB[cohort]) * VERTinfo[species][cohort][DEN_id];
							shiftVERTON[species]++;
						}
					}

					/* Determine number of embryoes created */
					switch (recruit_sp) {
					case no_recruit:
						quit("No such flagrecruit defined (i.e. value must be > 0)\n");
						break;
					case const_recruit: /* Fixed set of constants */
						if (readytospawn[species] == 1)
							VERTembryo[species][stock_id] = KDENR_sp;
						break;
					case chl_recruit: /* Proportional to primary productivity */
						VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * PP_sp * bm->cell_vol * (CHLa / ref_chl);
						break;
					case rand_recruit: /* Random - follows lognormal */
						if (readytospawn[species] == 1)
							VERTembryo[species][stock_id] = recSTOCK[species][stock_id] * sp_log_mult * Util_Logx_Result(-lognorm_mu, lognorm_sigma);
						break;
					case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
						VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * PP_sp * plankton / ref_chl;
						break;
					case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship - so uses
					 spawn calculated above */
					case BevHolt_num_recruit: /* Beverton-Holt stock-recruit relationship - so uses
										 spawn calculated above */
					case BevHolt_rand_recruit: /* Spawn is based on Beverton Holt with lognormal variation and
					 dependence on plankton levels  - so uses spawn calculated above */
					case recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
					 spawn calculated above */
					case force_recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
					 spawn calculated above */
					case Ricker_recruit: /* Ricker - so uses    spawn calculated above */
					case SSB_BevHolt_recruit:/* Standard Beverton Holt */
					case baltic_ricker: /* Baltic version of the ricker */
					case linear_recruit:/* Pupping or calving linearly dependent on maternal condition */
						VERTembryo[species][stock_id] += TotSpawn;
						break;
					case fixed_linear_recruit:/* Pupping or calving a fixed number per adult spawning */
						for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
							VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * KDENR_sp * FunctGroupArray[species].scaled_FSPB[cohort]
									* VERTinfo[species][cohort][DEN_id];

							/**/
							if (do_debug && (bm->which_check == species)) {

								fprintf(llogfp,"Time: %e box%d species %s, case: %d, VERTembryo[%d][%d]: %e, recSTOCK: %e, KDENR_sp: %e, FSPB-%d: %e, den-%d: %e\n",
									 bm->dayt, bm->current_box, FunctGroupArray[species].groupCode, recruit_sp, species, stock_id, VERTembryo[species][stock_id], recSTOCK[species][stock_id],
									 KDENR_sp, cohort, FunctGroupArray[species].scaled_FSPB[cohort], cohort, VERTinfo[species][cohort][DEN_id]);

//								fprintf(llogfp, "species %s, case: %d, VERTembryo[%d][%d]: %e, recSTOCK: %e, KDENR_sp: %e, FSPB-%d: %e, den-%d: %e\n",
//										FunctGroupArray[species].groupCode, recruit_sp, species, stock_id, VERTembryo[species][stock_id],
//										recSTOCK[species][stock_id], KDENR_sp, cohort,
//										FunctGroupArray[species].scaled_FSPB[cohort], cohort, VERTinfo[species][cohort][DEN_id]);
							}
							/* */
						}
						break;
					case ts_recruit:/* Read in timeseries of recruitment */
						if (readytospawn[species] == 1) {
							VERTembryo[species][stock_id] = tsEval(bm->tsRecruit, tsrecruitid, bm->t);
						}
						break;
					case jackknife_recruit: /* Jackknife spawning function - sum up spawning stock biomass */
						for (cohort = num_cohorts; cohort >= 0; cohort--) {
							VERTembryo[species][stock_id] += VERTinfo[species][cohort][DEN_id] * FunctGroupArray[species].scaled_FSPB[cohort] * (VERTinfo[species][cohort][SN_id] + VERTinfo[species][cohort][RN_id]) * bm->X_CN * mg_2_tonne;
						}
						break;
			        case multiple_ts_recruit: /* Read in timeseries of recruitment - assume all genotypes get the same number of recruits */
			            boxkey_id = bm->BoxKeyMap[bm->current_box][rects_key_id];
			            VERTembryo[species][stock_id] +=  Get_Imposed_MultRecruits(bm, species, do_debug, boxkey_id, llogfp);
			            break;
					default:
						quit("Group %s - No such flagrecruit (%d) defined for vertebrates (i.e. value must be between 1 ands 10 at present)\n",
								FunctGroupArray[species].groupCode, recruit_sp);
						break;
					}

			        stocking_sp = (int) (FunctGroupArray[species].speciesParams[flagstocking_id]);
			        if (stocking_sp) {
			            /* Read in timeseries of number of recruits added due to stocking - assume all genotypes get the same number of recruits */
			            boxkey_id = bm->BoxKeyMap[bm->current_box][rects_key_id];
			            VERTembryo[species][stock_id] +=  Get_Imposed_MultRecruits(bm, species, do_debug, boxkey_id, llogfp);

			        }

					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "species %s, case: %d, VERTembryo[%d][%d]: %e, totspawn: %e\n", FunctGroupArray[species].groupCode, recruit_sp,
								species, stock_id, VERTembryo[species][stock_id], TotSpawn);
					}

					/* Now spawning is started turn the switch off */
					readytospawn[species] = 0;



				} else {
					for (cohort = num_cohorts; cohort >= 0; cohort--) {
						IndSpawn[cohort] = 0;
					}
				}

				/* Reset spawning readiness - can't do it at the time due to multiple layer handling */
				if (bm->TofY == Spawn_Now[species] + 1) {
					readytospawn[species] = 2;

					/* Determine population spawning */
					Determine_Stock_Prop(bm, species, maxstock_id, 1, &amt, llogfp);

					/* Calculate spatial distribution of arrivals */
					switch (recruit_sp) {
					case no_recruit:
						quit("No such flagrecruit defined (i.e. value must be > 0)\n");
						break;
					case const_recruit: /* Fixed set of constants */
					case chl_recruit: /* Proportional to primary productivity */
					case rand_recruit: /* Random - follows lognormal */
					case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
					case linear_recruit:/* Pupping or calving linearly dependent on maternal condition */
					case fixed_linear_recruit:/* Pupping or calving a fixed number per adult spawning */
					case ts_recruit:/* Read in timeseries of recruitment */
					case multiple_ts_recruit: /* Read in timeseries of recruitment */
						temprec = VERTembryo[species][stock_id];
						break;
					case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship */
						temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species]
								* stock_prop[species][stock_id]));
						break;
					case BevHolt_rand_recruit: /* Spawn is based on Beverton Holt with lognormal variation and
					 dependence on plankton levels */
						step1 = Util_Logx_Result(-lognorm_mu, lognorm_sigma);
						step2 = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species]
								* stock_prop[species][stock_id])) * (plankton / ref_chl);
						temprec = step2 * step1;
						break;
					case recover_recruit: /* Spawn is allowed a recovery encouraging boost of recruits
					 after "recovery_span" years of depressed stock levels */
						temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species]
								* stock_prop[species][stock_id]));

						if (recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))) {
							temprec *= recover_mult_sp;
							if (recover_help[species][1]) {
								fprintf(llogfp, "Time: %e, species %s has had a recovery event (temprec = %e)\n", bm->dayt, FunctGroupArray[species].groupCode,
										temprec);
								recover_help[species][1] = 0;
							}
						}
						break;
					case force_recover_recruit: /* Spawn has a pre-specified recovery encouraging boost of recruits */
						temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species]
								* stock_prop[species][stock_id]));

						if ((bm->dayt >= recover_start_sp) && (bm->dayt <= (recover_start_sp + recover_subseq))) {
							temprec *= recover_mult_sp;
							fprintf(llogfp, "Time: %e, species %s has had a prescribed recovery event (temprec = %e)\n", bm->dayt,
									FunctGroupArray[species].groupCode, temprec);
						}
						break;
					case Ricker_recruit: /* Ricker */
						temprec = bm->totfishpop[species] * stock_prop[species][stock_id] * exp(recSTOCK[species][stock_id] * Ralpha_sp * (1.0
								- bm->totfishpop[species] * stock_prop[species][stock_id] / Rbeta_sp));
						break;
					case SSB_BevHolt_recruit: /* Standard Beverton-Holt stock-recruit relationship */
						temprec = (recSTOCK[species][stock_id] * BHalpha_sp * bm->totfishpop[species] * stock_prop[species][stock_id] / (BHbeta_sp
								+ bm->totfishpop[species] * stock_prop[species][stock_id]));
						break;
					case jackknife_recruit: /* Jackknife spawning function - sum up spawning stock biomass */
						jack_SSB = VERTembryo[species][stock_id];
						jack_B = FunctGroupArray[species].speciesParams[jack_b_id];
						jack_a = FunctGroupArray[species].speciesParams[jack_a_id];

						if (jack_SSB <  jack_B)
							temprec = jack_a * jack_SSB;
						else
							temprec = jack_a * jack_B;
						break;
					case baltic_ricker: /* Baltic version of the ricker */
                            temprec = 1000 * recSTOCK[species][stock_id] * Ralpha_sp * bm->totfishpop[species] * bm->X_CN * mg_2_tonne
                                * stock_prop[species][stock_id] * exp( -1.0 * Rbeta_sp * bm->totfishpop[species] * bm->X_CN * mg_2_tonne * stock_prop[species][stock_id]);
						break;
					case BevHolt_num_recruit: /* Beverton-Holt stock-recruit relationship */
						//similar to BevHolt_recruit but turns beta into numbers and makes the whole denominator numbers instead
						temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp* (KWRR_sp + KWSR_sp) * bm->X_CN * mg_2_tonne + recSTOCK[species][stock_id] * VERTembryo[species][stock_id]));
						break;
					default:
						quit("Group %s - No such flagrecruit (%d) defined for vertebrates (i.e. value must be between 1 ands 10 at present)\n",
														FunctGroupArray[species].groupCode, recruit_sp);						break;
					}



					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, box%d-%d, species %s, case: %d, temprec: %e\n", bm->dayt, bm->current_box, bm->current_layer,
								FunctGroupArray[species].groupCode, recruit_sp, temprec);
					}

					/* Temperature effects */
					if (temp_sensitive_sp) {

						if (sp_q10eff == 1) {
							temprec *= FunctGroupArray[species].Tcorr;
						} else if (sp_q10eff == 2) {
							temprec /= FunctGroupArray[species].Tcorr;
						}

	                    if(H2Otemp < min_spawntemp_sp){
	                        temprec *= 0.0;
	                        fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec set to 0.0 H2Otemp = %e, min_spawntemp_sp = %e\n",
	                        		bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode, recruit_sp, H2Otemp, min_spawntemp_sp);

	                    }else if(H2Otemp > max_spawntemp_sp){
	                        temprec *= 0.0;
	                        fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec set to 0.0 H2Otemp = %e, max_spawntemp_sp = %e\n",
	                        	bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode, recruit_sp, H2Otemp, max_spawntemp_sp);
	                    }
					}

					/* Environmental forcing */
					if (bm->flagtsforcerecruit) {
						if(envforceid != -1){
							enviro_force = tsEval(bm->env_force, envforceid, bm->t);
							temprec *= enviro_force;

							if (do_debug && (bm->which_check == species)) {
								fprintf(llogfp, "Time: %e, box%d-%d, species %s, temprec: %e, enviro_force: %e\n", bm->dayt, bm->current_box, bm->current_layer,
										FunctGroupArray[species].groupCode, temprec, enviro_force);
							}
						}

					}

					/* Recruitment scaling due to external files - added for Cam for the GOC model */
					recruitment_scalar = Ecology_Get_Recruitment_Scalar(bm, species);
					if (bm->debug == debug_external_scaling && (bm->which_check == species)) {
						fprintf(bm->logFile, "Time: %e, External recruitment scaling of group %s in box %d:%d. Scaling - %e. Spawning numbers before scaling = %e, after = %e\n",
								bm->dayt, FunctGroupArray[species].groupCode, bm->current_box, bm->current_layer, recruitment_scalar, temprec, temprec * recruitment_scalar );
					}
					temprec *= recruitment_scalar;


	                if(do_debug && (bm->which_check == species)){
	                    fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, after temp correction - temprec: %e\n",
	                        bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode, recruit_sp, temprec);
	                }

					/* If considering a vertebrate group in an area that is too shallow to have
					 all the water column layers present rescale */
					if (totaldeep < maxdeep) {
						diffdeep = maxdeep - totaldeep;
						sumnzj1 = 0.0;
						sumnzj2 = 0.0;
						for (k = 0; k < nz; k++) {
							layerk = k + diffdeep;
							sumnzj1 += recruit_vdistrib[layerk][species];
							sumnzj2 += recruit_vdistrib[k][species];
						}
						if (sumnzj1 < sumnzj2) {
							vertdistrib = recruit_vdistrib[wclayer][species] / sumnzj2;
						} else if (!sumnzj1) {
							if (flagdem && (wclayer == 0)) {
								/* If demersal and on the bottom */
								vertdistrib = 1;
							} else if (!flagdem && (wclayer == totaldeep - 1)) {
								/* If pelagic and at the surface */
								vertdistrib = 1;
							} else
								vertdistrib = 0;
						} else {
							layerk = wclayer + diffdeep;
							vertdistrib = recruit_vdistrib[layerk][species] / sumnzj1;
						}
					} else
						vertdistrib = recruit_vdistrib[wclayer][species];

					if (do_debug && (bm->which_check == species)) {
						fprintf(
								llogfp,
								"Time: %e, box%d-%d, species %s, case: %d, temprec: %e, vertdistrib: %e, recruit_hdistrib[%d][%s]: %e, localised_recruit: %d (VERTembryo[%s][%d]: %e)\n",
								bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode, recruit_sp, temprec, vertdistrib,
								bm->current_box, FunctGroupArray[species].groupCode, bm->recruit_hdistrib[bm->current_box][species], localised_recruit,
								FunctGroupArray[species].groupCode, stock_id, VERTembryo[species][stock_id]);
					}

					switch (localised_recruit) {
					case independent_recruit_distrib:
					case at_parent_location:
						/* If recruitment occurs within the model domain, assign final values
						 - checks to make sure distributions don't lead to artifical reseeding are
						 done on model initialisation on whenever the're reset (e.g. by movement, if
						 have localised recruitment) */
						num_recruits[bm->current_box][wclayer][species] = temprec * vertdistrib * bm->recruit_hdistrib[bm->current_box][species];

						/**/
						 if(do_debug && (species == bm->which_check))
							 fprintf(llogfp,"Time: %e, %s box%d-%d num_rec: %e (temprec: %e, vdistrib: %e, hdistrib: %e)\n",
									 bm->dayt, FunctGroupArray[species].groupCode, bm->current_box, bm->current_layer,
									 num_recruits[bm->current_box][bm->current_layer][species], temprec,
									 vertdistrib, bm->recruit_hdistrib[bm->current_box][species]);
						 /**/

						totrecruit[species][stock_id] += num_recruits[bm->current_box][wclayer][species];
						break;
					case external_reprod:
						if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
							/* If recruit outside model area and in first dynamic box then update
							 the Migration array */
							for (ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
								recruit_outside = 0;
								for (pid = 0; pid < adult_id + 1; pid++) {
									/* Migrate away and back within same calendar year */
									if ((MigrateBack[ij][pid][species] >= Spawn_Now[species]) && (MigrateAway[ij][pid][species] <= Spawn_Now[species])) {
										recruit_outside = 1;
									}
									/* Migrate away one year and return the next */
									if ((MigrateAway[ij][pid][species] > MigrateBack[ij][pid][species])
											&& (MigrateBack[ij][pid][species] >= Spawn_Now[species])) {
										recruit_outside = 1;
									}
								}

								if (recruit_outside) {
									Migration[species][ij][0][DEN_id] += temprec;
									MIGrecruit[species][ij] = temprec;

									fprintf(llogfp, "Time: %e, %s had %e recruits arrive in Migration array\n", bm->dayt, FunctGroupArray[species].groupCode,
											temprec);

									fprintf(llogfp, "At %e species %s has %e migYOY (biom = %e) which should arrive %d to %d (wrap? %d wrapold: %d)\n",
											bm->dayt, FunctGroupArray[species].groupCode, yoysum, yoysum * (KWRR_sp + KWSR_sp) * bm->X_CN * mg_2_tonne,
											StartDay[species], EndDay[species], Wrap[species], WrapOld[species]);

								} else
									MIGrecruit[species][ij] = 0;
							}
							totrecruit[species][stock_id] = 0.0;
						}
						break;
					case larval_dispersal:
						num_recruits[bm->current_box][wclayer][species] = temprec * vertdistrib * bm->larvaldistrib[bm->current_box][species];

						totrecruit[species][stock_id] += num_recruits[bm->current_box][wclayer][species];

						//quit("No code for this yet\n");

						/* Takes larvae and distributes based on read in time series of distributions (updated in physical library)
						 num_recruits[bm->current_box][wclayer][species] = temprec * bm->larvaldistrib[bm->current_box][wclayer][d]

						 where temprec = totspawn * array_survivourship (conditioned on plankton and time in watercolumn to get from site A to B)
						 and larvaldistrib is proportion of spawn starting at site A that reaches site B after recruit period of time

						 For expanded case of larval_dispersal don't sum over layers and boxes to get temprec,
						 do num_recruits iterative allocation at time calc TotSpawn

						 May also want to include super expanded case where have Larvae as life history stage
						 and explicitly consider mortality and growth at each time step (so predation and
						 temperature dependent mortality explicitly represented)

						 totrecruit[species][stock_id] += num_recruits[bm->current_box][wclayer][species];
						 */
						break;
					default:
						quit("No such flaglocalrecruit defined for vertebrates (%d) - value must be between 0 and 3 currently\n", localised_recruit);
						break;
					}

					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "species %s: totrecruit[%d][%d]: %e\n", FunctGroupArray[species].groupCode, species, stock_id,
								totrecruit[species][stock_id]);
					}

				}


				if (bm->TofY == Spawn_Now[species] + 2) {

					VERTembryo[species][stock_id] = totrecruit[species][stock_id];


					if (recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))) {
						/* Reset the helper indicator so don't keep getting "help" */
						recover_help[species][0] = 0;
					}

					if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {

						/* yoy = young of the year */
						yoysum = 0;
						for (i = 0; i < maxstock_id; i++) {
							yoysum += VERTembryo[species][i];
							tot_yoy[species][i] = (VERTembryo[species][i] * (KWRR_sp + KWSR_sp));
						}

//						fprintf(llogfp, "At %e species %s has %e YOY (biom = %e) which should arrive %d to %d (wrap? %d wrapold: %d)\n", bm->dayt,
//								FunctGroupArray[species].groupCode, yoysum, yoysum * (KWRR_sp + KWSR_sp) * bm->X_CN * mg_2_tonne, StartDay[species],
//								EndDay[species], Wrap[species], WrapOld[species]);

						/* Update numbers to use for per pred calculations */
						bm->calcNstartPerPred[species][hist_id] = bm->calcNstartPerPred[species][expect_id];
						bm->calcNstartPerPred[species][expect_id] = yoysum;
						for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
							bm->calcMnumPerPred[species][pred][hist_id] = bm->calcMnumPerPred[species][pred][expect_id];
							bm->calcMnumPerPred[species][pred][expect_id] = 0;
						}

						/* Update the linear mortality, quad mortality and mortality due to explict birds and mammals */
						bm->calcMLinearMort[species][hist_id] = bm->calcMLinearMort[species][expect_id];
						bm->calcMLinearMort[species][expect_id] = 0;

						bm->calcMQuadMort[species][hist_id] = bm->calcMQuadMort[species][expect_id];
						bm->calcMQuadMort[species][expect_id] = 0;

						bm->calcMPredMort[species][hist_id] = bm->calcMPredMort[species][expect_id];
						bm->calcMPredMort[species][expect_id] = 0;

						FunctGroupArray[species].speciesParams[calcPerPredupdate_date_id] = bm->TofY;

						/* Update Pseudo assessment estimates */
						fished_chrt = (int) (FunctGroupArray[species].speciesParams[Age95pcntV_id]);
						if (fished_chrt < (FunctGroupArray[species].numCohorts / 2))
							fished_chrt = (FunctGroupArray[species].numCohorts / 2);

						/* If the fished cohort for this group is the first cohort then we want to
						 * count the young of year (yoy) as the start numbers
						 * Don't think this can ever happen due to check above!
						 */

						if (fished_chrt == 0) {
							/* Store last year's records in case they're needed in the assessment */
							bm->calcMnum[species][hist_id] = bm->calcMnum[species][expect_id];
							bm->calcFnum[species][hist_id] = bm->calcFnum[species][expect_id];
							bm->calcNstart[species][hist_id] = bm->calcNstart[species][expect_id];
							FunctGroupArray[species].speciesParams[calcupdate_date_id] = bm->TofY;

							/* Initialise mortality trackers for pseudo assessment */
							bm->calcMnum[species][expect_id] = 0;
							bm->calcFnum[species][expect_id] = 0;

							for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
								bm->calcMnumPerPred[species][pred][hist_id] = bm->calcMnumPerPred[species][pred][expect_id];
								bm->calcMnumPerPred[species][pred][expect_id] = 0;
							}

							/* Set starting cohort size for pseduo assessment */
							bm->calcNstart[species][expect_id] = yoysum;

							fprintf(llogfp, "%s set startN to %e\n", FunctGroupArray[species].groupCode, yoysum);
						}
					}
				}

				/* If recruit within the same year do so now */
				if (!Wrap[species]) {
					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s startday: %d, endday: %d, tofy: %d\n", bm->dayt, FunctGroupArray[species].groupCode, StartDay[species],
								EndDay[species], bm->TofY);
					}
					if ((bm->TofY >= StartDay[species]) && (bm->TofY < EndDay[species])) {

						Dayj = bm->TofY - StartDay[species];
						/* Flat recruitment distribution through recruitment period */
						if (flagtrecruitdistrib) {
							recruitSPden = num_recruits[bm->current_box][wclayer][species] / RecruitPeriod[species];
							temprec = 1.0;
						} else {
							/* Humped recruitment distribution through recruitment period */
							step1 = Dayj / RecruitPeriod[species];
							temprec = Util_Lognorm_Distrib(rec_m, rec_sigma, step1);
							recruitSPden = num_recruits[bm->current_box][wclayer][species] * temprec;
						}

						/* Update numbers of recruits yet to settle */
						if (recruitSPden > 0) {
							VERTembryo[species][stock_id] -= recruitSPden;
						}

						if (VERTembryo[species][stock_id] < 0.0)
							VERTembryo[species][stock_id] = 0.0;
	                						/**/
						 if(do_debug && (bm->which_check == species)){
							 fprintf(llogfp,"Time: %e, %s nowrap recruitSPden: %e, num_recruits%d-%d: %e, temprec: %e, RecruitPeriod: %d\n",
									 bm->dayt, FunctGroupArray[species].groupCode, recruitSPden, bm->current_box, wclayer, num_recruits[bm->current_box][wclayer][species], temprec, RecruitPeriod[species]);
						 }
						 /**/

						if (FunctGroupArray[species].speciesParams[firstrecday_id])
							recruiting_now = 1;
					} else {
						FunctGroupArray[species].speciesParams[firstrecday_id] = 1;
					}
				}

				/* Do any recruitment due to spawning in previous year */
				if (WrapOld[species]) {
					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s startdayold: %d, enddayold: %d, tofy: %d\n", bm->dayt, FunctGroupArray[species].groupCode,
								StartDayOld[species], EndDayOld[species], bm->TofY);
						fprintf(llogfp, "num_recruits_old[bm->current_box][wclayer][species] = %e\n", num_recruits_old[bm->current_box][wclayer][species]);
					}
					if (((StartDayOld[species] > EndDayOld[species]) && ((bm->TofY >= StartDayOld[species]) || (bm->TofY < EndDayOld[species])))
							|| ((StartDayOld[species] < EndDayOld[species]) && (bm->TofY >= StartDayOld[species]) && (bm->TofY < EndDayOld[species]))) {

						if (StartDayOld[species] > EndDayOld[species])
							Dayj = bm->TofY + 364 - StartDayOld[species];
						else
							Dayj = bm->TofY - StartDayOld[species];
						if (Dayj >= 0) {
							/* Flat recruitment distribution through recruitment period */
							if (flagtrecruitdistrib) {
								recruitSPden = num_recruits_old[bm->current_box][wclayer][species] / RecruitPeriodOld[species];
								temprec = 1.0;
							} else {
								/* Humped recruitment distribution through recruitment period */
								step1 = Dayj / RecruitPeriodOld[species];
								temprec = Util_Lognorm_Distrib(rec_m, rec_sigma, step1);
								recruitSPden = num_recruits_old[bm->current_box][wclayer][species] * temprec;
							}

							/* Update numbres of recruits yet to settle */
							if (recruitSPden > 0) {
								VERTembryoOld[species][stock_id] -= recruitSPden;
							}

							if (VERTembryoOld[species][stock_id] < 0.0)
								VERTembryoOld[species][stock_id] = 0.0;
						}

						/**/
						if (do_debug && (bm->which_check == species)) {
							fprintf(llogfp,
									"Time: %e, %s wrap recruitSPden: %e, num_recruits_old%d-%d: %e, temprec: %e, RecruitPeriodOld: %d, flagtrecruit: %d\n",
									bm->dayt, FunctGroupArray[species].groupCode, recruitSPden, bm->current_box, wclayer,
									num_recruits_old[bm->current_box][wclayer][species], temprec, RecruitPeriodOld[species], flagtrecruitdistrib);
						}
						/* */

						if (FunctGroupArray[species].speciesParams[firstrecday_id])
							recruiting_now = 1;
					} else {
						FunctGroupArray[species].speciesParams[firstrecday_id] = 1;
					}
				}

				/* Aging */
				if ((sp_AgeSize < 1) && (bm->TofY == (Age_Now[species] + 1))) {
					Age_Now[species] = (int) (Age_Now[species] + 364.0 * sp_AgeSize);
				}

				lostden = 0.0;

				if (do_debug && (bm->which_check == species)) {
					fprintf(llogfp, "Time: %e, box%d, %d, %s Age_Now: %d\n", bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[species].groupCode,
							Age_Now[species]);
				}

				if (bm->TofY == Age_Now[species]) {
					/* Initialise aging arrays - once if no site attachment, per box if there is site_attachment */
					if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
						for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
							for (i = 0; i < maxstock_id; i++) {
								FunctGroupArray[species].agingVERT[cohort][i][DEN_id] = 0.0;
								FunctGroupArray[species].agingVERT[cohort][i][SN_id] = 0.0;
								FunctGroupArray[species].agingVERT[cohort][i][RN_id] = 0.0;

								if (sp_ddepend_move != 1) {
									for (nc = 0; nc < sp_AgeClassSize; nc++) {
										bm->tempVERTpopratio[i][species][cohort][nc] = 0.0;
									}
								}
							}
							bm->agingMIG[species][cohort] = 0.0;
						}

						/* Prepare for update of age distributions */
						if (bm->flagagestruct) {
							Prepare_Age_Distrib(bm, species, llogfp);
						}
					}

					if ((sp_ddepend_move == 1) && (bm->current_layer == bm->boxes[bm->current_box].nz - 1)) {
						for (cohort = 0; cohort < FunctGroupArray[species].numCohorts; cohort++) {
							for (nc = 0; nc < sp_AgeClassSize; nc++) {
								bm->tempVERTpopratio[stock_id][species][cohort][nc] = 0.0;
							}
						}
					}

					/* Proportion to age on, uniform distribution case */
					if (!bm->flagagestruct) {
						p_ageup = 1.0 / sp_AgeSize;
						if (p_ageup > 1.0)
							p_ageup = 1.0;
					}

					/* Turn switch on to let groups age */
					shiftVERTON[species]++;

					if (bm->flagsenesce && (sp_AgeSize >= 1)) {
						/* If assuming senescence - not necessary if each age phase represents < 1 year */
						senesce_on = 1;
					} else {
						/* The oldest age group doesn't age up. */
						senesce_on = 0;
					}

					/* Iterate of cohorts and calculate number aging up */
					for (cohort = num_cohorts; cohort >= 0; cohort--) {

						if (!senesce_on && (cohort == num_cohorts)) {
							/* Skip to next cohort as oldest don't age away in this option */
							continue;
						}

						if (bm->flagagestruct) {
							/* If non-homogeneous distribution, determine proportion to age-up */
							i = (int) (sp_AgeClassSize - 1);
							if (i < 0)
								i = 0;
							p_ageup = FunctGroupArray[species].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][i];

							if (do_debug && (bm->which_check == species)) {
								fprintf(bm->logFile, "FunctGroupArray[%d].boxVERTpopratio[%d][%d][%d][%d] = %e\n",
										species, bm->current_box, bm->current_layer, cohort, i, FunctGroupArray[species].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][i]);
							}

							if (p_ageup < 0) {
								fprintf(llogfp, "p_ageup: %e, sp: %s, cohort: %d, i: %d is NEGATIVE?! (boxVERTpopratio: %e)\n", p_ageup,
										FunctGroupArray[species].groupCode, cohort, i, FunctGroupArray[species].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][i]);
								quit("p_ageup: %e, sp: %s, cohort: %d, i: %d is NEGATIVE?!  (boxVERTpopratio: %e)\n", p_ageup,
										FunctGroupArray[species].groupCode, cohort, i, FunctGroupArray[species].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][i]);
							}
						}

						/* Shift numbers lost - ones added done in aging update */
						shiftVERT[species][cohort][DEN_id] = (1.0 - p_ageup) * VERTinfo[species][cohort][DEN_id];
						dennow = p_ageup * VERTinfo[species][cohort][DEN_id];

						if (do_debug && (bm->which_check == species)) {
							fprintf(llogfp, "Time: %e, %s-%d shiftVERT[den]: %e, p_ageup: %e, VERTinfo[den]: %e (shiftVERTON: %d)\n", bm->dayt,
									FunctGroupArray[species].groupCode, cohort, shiftVERT[species][cohort][DEN_id], p_ageup, VERTinfo[species][cohort][DEN_id],
									shiftVERTON[species]);
						}

						if (bm->flagagestruct) {
							/* If non-homogeneous distribution, update local distribution - youngest group (i=0)
							 already zeroed */
							for (i = (int) (sp_AgeClassSize - 1); i > 0; i--) {
								bm->tempVERTpopratio[stock_id][species][cohort][i] += VERTinfo[species][cohort][DEN_id]
										* FunctGroupArray[species].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][i - 1];
							}
							if (cohort < num_cohorts) {
								bm->tempVERTpopratio[stock_id][species][cohort + 1][0] += dennow;
							}

						}

						/* Store numbers and sizes to carry over in aging updating of stocks */
						if (cohort < num_cohorts) {
							FunctGroupArray[species].agingVERT[cohort + 1][stock_id][SN_id] += VERTinfo[species][cohort][SN_id] * dennow;
							FunctGroupArray[species].agingVERT[cohort + 1][stock_id][RN_id] += (VERTinfo[species][cohort][RN_id] - IndSpawn[cohort]) * dennow;
							FunctGroupArray[species].agingVERT[cohort + 1][stock_id][DEN_id] += dennow;

							if (do_debug && (bm->which_check == species)) {
								fprintf(llogfp, "Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n", bm->dayt,
										FunctGroupArray[species].groupCode, cohort + 1, stock_id,
										FunctGroupArray[species].agingVERT[cohort + 1][stock_id][DEN_id],
										FunctGroupArray[species].agingVERT[cohort + 1][stock_id][SN_id],
										FunctGroupArray[species].agingVERT[cohort + 1][stock_id][RN_id]);
							}
						}

						/* Store numbers lost so can be used in calculate size after new recruits arrive */
						lostden = dennow;

						/** Update Migration array **/
						if (spmigrate && (bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
							for (ij = 0; ij < FunctGroupArray[species].speciesParams[num_migrate_id]; ij++) {
								if (cohort < num_cohorts) {
									mignum = p_ageup * Migration[spmig][ij][cohort][DEN_id];

									/* If nothing aging don't bother with the rest of the calculations */
									if (!mignum)
										continue;

									/* See if even migrating at present */
									if (cohort < age_mat)
										pid = 0;
									else
										pid = 1;

									ok_to_go_on = 0;

									if(MigrateIO[species][pid][ij][Period_id] > 0){
										if((MigrateAway[ij][pid][species] + MigrateIO[species][pid][ij][Period_id]) < 365){
											if ((bm->TofY >= MigrateAway[ij][pid][species]) &&  (bm->TofY <= (MigrateBack[ij][pid][species] + MigrateIO[species][pid][ij][Period_id])))
												ok_to_go_on = 1;
										}else{
											if(bm->TofY >= MigrateAway[i][pid][species] || bm->TofY < (MigrateBack[i][pid][species] + MigrateIO[species][pid][i][Period_id] - 365.0))
												ok_to_go_on = 1;
										}
									}

									if (!ok_to_go_on)
										continue;

									if ((cohort < age_mat) && (cohort + 1 >= age_mat)) {
										/* Juvenile migration status (currently outside model domain?) */
										juv_mig_status = 0;
										if(MigrateIO[species][juv_id][ij][Period_id] > 0){
											if((MigrateAway[ij][juv_id][species] + MigrateIO[species][juv_id][ij][Period_id]) < 365){
												if ((bm->TofY >= MigrateAway[ij][juv_id][species]) &&  (bm->TofY <= (MigrateBack[ij][juv_id][species] + MigrateIO[species][juv_id][ij][Period_id])))
													juv_mig_status = 1;
											}else{
												if(bm->TofY >= MigrateAway[i][juv_id][species] || bm->TofY < (MigrateBack[i][juv_id][species] + MigrateIO[species][juv_id][i][Period_id] - 365.0))
													juv_mig_status = 1;
											}
										}

										adult_mig_status = 0;
										if(MigrateIO[species][adult_id][ij][Period_id] > 0){
											if((MigrateAway[ij][adult_id][species] + MigrateIO[species][adult_id][ij][Period_id]) < 365){
												if ((bm->TofY >= MigrateAway[ij][adult_id][species]) &&  (bm->TofY <= (MigrateBack[ij][adult_id][species] + MigrateIO[species][adult_id][ij][Period_id])))
													adult_mig_status = 1;
											}else{
												if(bm->TofY >= MigrateAway[i][adult_id][species] || bm->TofY < (MigrateBack[i][adult_id][species] + MigrateIO[species][adult_id][i][Period_id] - 365.0))
													adult_mig_status = 1;
											}
										}
										if ((!juv_mig_status && !adult_mig_status) || (juv_mig_status && adult_mig_status)) {
											/* If both adults and juveniles away then update as normal */
											update_as_normal = 1;
										} else if (juv_mig_status && !adult_mig_status) {
											/* If juveniles away and adults not then add to agingVERT */
											update_as_normal = 0;
										} else {
											/* If adults away and juveniles not then use code in Ecology_Update_Vertebrate_Cohorts() */
											update_as_normal = -1;
										}
									} else {
										/* Both this cohort and the next are in the same migration state pattern
										 - i.e. both present or both away as both juvenile or both adult */
										update_as_normal = 1;
									}

									if (do_debug && (bm->which_check == species)) {
										fprintf(llogfp, "Time: %e, %s has update_as_normal (chrt %d to %d) = %d\n", bm->dayt,
												FunctGroupArray[species].groupCode, cohort, cohort + 1, update_as_normal);
									}

									if (update_as_normal > 0) {
										/* Both in same state */
										/* Age up migrants - adjusting their average sizes */

										if (do_debug && (bm->which_check == species)) {
											fprintf(
													llogfp,
													"Time: %e, %s-%d Migration%d oldDEN = %e (oldMigSN: %e, oldMigRN: %e), addDEN: %e (addMigSN: %e, addMigRN: %e)\n",
													bm->dayt, FunctGroupArray[species].groupCode, cohort + 1, ij, Migration[spmig][ij][cohort + 1][DEN_id],
													Migration[spmig][ij][cohort + 1][SN_id], Migration[spmig][ij][cohort + 1][RN_id], mignum,
													Migration[spmig][ij][cohort][SN_id], Migration[spmig][ij][cohort][RN_id]);
										}

										Migration[spmig][ij][cohort + 1][SN_id] = (Migration[spmig][ij][cohort + 1][SN_id]
												* Migration[spmig][ij][cohort + 1][DEN_id] + mignum * Migration[spmig][ij][cohort][SN_id])
												/ (Migration[spmig][ij][cohort + 1][DEN_id] + mignum + small_num);
										Migration[spmig][ij][cohort + 1][RN_id] = (Migration[spmig][ij][cohort + 1][RN_id]
												* Migration[spmig][ij][cohort + 1][DEN_id] + mignum * Migration[spmig][ij][cohort][RN_id])
												/ (Migration[spmig][ij][cohort + 1][DEN_id] + mignum + small_num);

										Migration[spmig][ij][cohort + 1][DEN_id] += mignum; // Going to...

										if (do_debug && (bm->which_check == species)) {
											fprintf(llogfp, "Time: %e, %s-%d Migration%d DEN = %e (MigSN: %e, MigRN: %e)\n", bm->dayt,
													FunctGroupArray[species].groupCode, cohort + 1, ij, mignum, Migration[spmig][ij][cohort + 1][SN_id],
													Migration[spmig][ij][cohort + 1][RN_id]);
										}

										/* Store numbers aging so can update age distribution */
										bm->agingMIG[species][cohort + 1] += mignum;
									} else if (!update_as_normal) {
										/* Juveniles away and adults not */
										/* Split across stocks - Going too... */
										migstock_id = (int) (MigrateIO[species][pid][ij][returnstock_id]) - 1;
										if (migstock_id < 0) {
											/* Homogeneously spread across stocks */
											for (mxk = 0; mxk < maxstock_id; mxk++) {
												mignum_actual = (mignum / maxstock_id);
												FunctGroupArray[species].agingVERT[cohort + 1][mxk][DEN_id] += mignum_actual;
												FunctGroupArray[species].agingVERT[cohort + 1][mxk][SN_id] += Migration[spmig][ij][cohort][SN_id]
														* mignum_actual;
												FunctGroupArray[species].agingVERT[cohort + 1][mxk][RN_id] += Migration[spmig][ij][cohort][RN_id]
														* mignum_actual;
											}
										} else {
											/* Directed to a specific stock */
											FunctGroupArray[species].agingVERT[cohort + 1][migstock_id][DEN_id] += mignum;
											FunctGroupArray[species].agingVERT[cohort + 1][migstock_id][SN_id] += Migration[spmig][ij][cohort][SN_id] * mignum;
											FunctGroupArray[species].agingVERT[cohort + 1][migstock_id][RN_id] += Migration[spmig][ij][cohort][RN_id] * mignum;
										}

										if (do_debug && (bm->which_check == species)) {
											fprintf(llogfp, "Time: %e, %s-%d agingVERT[stock%d] DEN = %e (addSN: %e, addRN: %e)\n", bm->dayt,
													FunctGroupArray[species].groupCode, cohort + 1, migstock_id, mignum, Migration[spmig][ij][cohort][SN_id],
													Migration[spmig][ij][cohort][RN_id]);
										}

									} else {
										/* Adults away and juveniles not */
										// Going to...
										quit( "The code path should not have got here as if not away when age then should get error trapped earlier - see Vertebrate_Reproduction() code for %s\n",
												FunctGroupArray[species].groupCode);
									}

									/* Update losses from migration ageclass aging up */
									Migration[spmig][ij][cohort][DEN_id] -= mignum; // Coming from...
									if (Migration[spmig][ij][cohort][DEN_id] < 0) {
										Migration[spmig][ij][cohort][DEN_id] = 0.0;

										if (do_debug && (bm->which_check == species)) {
											fprintf(llogfp, "Time: %e, %s-%d had Migration%d DEN reset to zero\n", bm->dayt,
													FunctGroupArray[species].groupCode, cohort, ij);
										}
									}
								} else {
									Migration[spmig][ij][cohort][DEN_id] *= (1.0 - p_ageup);
								}
							}
						}

					}

					/* Set flag to indicate need age distribution update */
					need_update = 1;

					/* Set flag to indicate need to update general spatial distribution and
					 age-structured information due to aging */
					need_matupdate = 1;

				}

				/* If first day that recruits arriving calculate new age distribution
				 (anticipating all future arrivals so working with static figures not
				 moving target - not 100% correct probably but much easier to deal with) */
				if (recruiting_now) {
					/* If non-homogeneous distribution, update distribution for new recruits */
					i = 0;
					cohort = 0;
					coming_SPden = 0;

					/* Get total settlers that are in the process of arriving */
					if (!Wrap[species])
						coming_SPden += num_recruits[bm->current_box][wclayer][species];

					if (WrapOld[species])
						coming_SPden += num_recruits_old[bm->current_box][wclayer][species];

					starting_num = VERTinfo[species][cohort][DEN_id] - lostden; // lostden is due to aging up
					new_num = starting_num + coming_SPden + small_num;

					/* If not already in terms of absolute numbers make it so */
					if (!need_update) {
						/* Initialise in first cell */
						if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
							for (nc = 0; nc < sp_AgeClassSize; nc++) {
								recVERTpopratio[stock_id][species][nc] = 0.0;
							}
						}

						for (i = (int) (sp_AgeClassSize - 1); i >= 0; i--) {
							recVERTpopratio[stock_id][species][i] += VERTinfo[species][cohort][DEN_id]
									* FunctGroupArray[species].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][i];
						}

						recVERTpopratio[stock_id][species][0] += coming_SPden;

					} else {
						bm->tempVERTpopratio[stock_id][species][cohort][0] += coming_SPden;
					}
					/* Add any recruits due to arrival in migration array */
					if ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)) {
						for (migi = 0; migi < FunctGroupArray[species].speciesParams[num_migrate_id]; migi++) {
							if (MIGrecruit[species][migi] > 0) {
								/* Split across stocks */
								migstock_id = (int) (MigrateIO[species][cohort][migi][returnstock_id]) - 1;
								if (migstock_id < 0) {
									/* Homogeneously spread across stocks */
									for (mxk = 0; mxk < maxstock_id; mxk++) {
										bm->tempVERTpopratio[mxk][species][cohort][0] += (MIGrecruit[species][migi] / (double) maxstock_id);
									}
								} else {
									/* Directed to a specific stock */
									bm->tempVERTpopratio[migstock_id][species][cohort][0] += MIGrecruit[species][migi];
								}
							}

							/* Reset MIGrecruit */
							MIGrecruit[species][migi] = 0;
						}
					}
					/* Set flag to indicate need to update distributions due to recruitment */
					need_recupdate = 1;

					/* Set flag so know recruitment has been running sometime
					 so don't need to update age distribution */
					if (bm->current_box == bm->last_box && !bm->current_layer)
						FunctGroupArray[species].speciesParams[firstrecday_id] = 0;

				}

				/* Update flags */
				FunctGroupArray[species].speciesParams[need_update_id] = need_update;
				FunctGroupArray[species].speciesParams[need_recupdate_id] = need_recupdate;
				FunctGroupArray[species].speciesParams[need_matupdate_id] = need_matupdate;

				/* Update sizes of smallest age class - calculate new sn and rn */
				cohort = 0;
				starting_num = VERTinfo[species][cohort][DEN_id] - lostden; // lostden is due to aging up
				new_num = starting_num + recruitSPden + small_num;
				shiftVERT[species][cohort][SN_id] = (KWSR_sp * recruitSPden + VERTinfo[species][cohort][SN_id] * starting_num) / new_num;
				shiftVERT[species][cohort][RN_id] = (KWRR_sp * recruitSPden + (VERTinfo[species][cohort][RN_id] - IndSpawn[cohort]) * starting_num) / new_num;

				/**/
				if (do_debug && (bm->which_check == species)) {
					//fprintf(bm->logFile, "VERTinfo[species][cohort][DEN_id] = %e\n", VERTinfo[species][cohort][DEN_id]);

					fprintf(llogfp,
							"Time: %e, box%d %s shiftVERT-SN: %e, KWSR_sp: %e, recruitSPden: %e, VERTinfo-SN: %e, starting_num: %e, new_num: %e, lostden: %e\n",
							bm->dayt, bm->current_box, FunctGroupArray[species].groupCode, shiftVERT[species][cohort][SN_id], KWSR_sp, recruitSPden,
							VERTinfo[species][cohort][SN_id], starting_num, new_num, lostden);
				}
				/**/

				/* Debugging check of shifts and recruitment */
				if ((need_update || need_recupdate) && (do_debug && (species == bm->which_check)
						&& (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox))) {
					for (i = 0; i < FunctGroupArray[species].numCohorts; i++) {
						if (shiftVERT[species][i][DEN_id] > 0) {
							fprintf(llogfp, "day: %e, box: %d, layer %d, shiftDEN-%d %e\n", bm->dayt, bm->current_box, wclayer, i,
									shiftVERT[species][i][DEN_id]);
						}
					}
					if (recruitSPden > 0) {
						fprintf(llogfp, "recruitSPden: %e\n", recruitSPden);
					}
				}
				/**/

				/* Update local dPools */
				for (i = 0; i < FunctGroupArray[species].numCohorts; i++) {

					vids = FunctGroupArray[species].structNTracers[i];
					vidr = FunctGroupArray[species].resNTracers[i];
					vidd = FunctGroupArray[species].NumsTracers[i];

					if (do_debug && (bm->which_check == species) && (shiftVERT[species][i][DEN_id] > 0)) {
						fprintf(llogfp, "Time: %e, %s-%d starting Pool: %e with SN: %e, RN: %e with shiftden: %e\n", bm->dayt, FunctGroupArray[species].groupCode, i,
							localWCTracers[vidd], localWCTracers[vids], localWCTracers[vidr], shiftVERT[species][cohort][DEN_id]);
					}


					/* Update any loses due to spawning */
					localWCTracers[vidr] -= IndSpawn[i];

					/* Update numbers remaining after aging up - numbers added occurs in update
					 * Need to do the shift here if shiftVERTON > 0 (not just when shiftVERT[species][i][DEN_id] > 0)
					 * even if this empties the local pool as the biological steps this time step are over
					 * and the ones aged up arrive before the next time step in Ecology_Update_Vertebrate_Cohorts()
					 * If don't do it this way we end up with double the biomass as the ones leaving are
					 * not removed - at least under the current code process.
					 */
					if (shiftVERTON[species] > 0) {
						localWCTracers[vidd] = shiftVERT[species][i][DEN_id];
					}


					/* For the youngest age class update all characteristics */
					if (!i) {

						if(recruitSPden > 0){
							localWCTracers[vids] = shiftVERT[species][i][SN_id];
							localWCTracers[vidr] = shiftVERT[species][i][RN_id];
							localWCTracers[vidd] += recruitSPden;
						}


						if(bm->ecotest > 1){
							if(!_finite(localWCTracers[vidd])){
								warn("Final localWCTracers[vidd] numbers are infinite");
								quit("");
							}
						}

						/* */
						if ((recruitSPden > 0) && do_debug && (species == bm->which_check)) {

							fprintf(llogfp, "Time: %e, box%d %s-%d newden: %e, recruitSPden: %e\n", bm->dayt, bm->current_box,
									FunctGroupArray[species].groupCode, i, localWCTracers[vidd], recruitSPden);

						}
						/**/
					}
					if (do_debug && (bm->which_check == species)) {
						fprintf(llogfp, "Time: %e, %s-%d newPool: %e (shiftVERT: %e) with SN: %e, RN: %e\n", bm->dayt,
							FunctGroupArray[species].groupCode, i, localWCTracers[vidd], shiftVERT[species][i][DEN_id], localWCTracers[vids], localWCTracers[vidr]);
					}
				}

				/* Update age distributions - only do at end for typical group, but do it every box for site attached */
				if (bm->flagagestruct && need_update && (((bm->current_box == bm->last_box) && !bm->current_layer) || ((sp_ddepend_move == 1)
						&& !bm->current_layer))) {

					if (species == bm->which_check)
						fprintf(llogfp, "Time: %e entering update\n", bm->dayt);

					Update_Age_Distrib(bm, species, stock_id, sp_ddepend_move, llogfp);
				}

				/* If no general aging but only new recruits still do update but of more limited extent (if general
				 aging occuring here too then skip this step as update already done */
				need_update = (int) (FunctGroupArray[species].speciesParams[need_update_id]);
				if (bm->flagagestruct && (need_update > -1) && need_recupdate && (((bm->current_box == bm->last_box) && !bm->current_layer)
						|| ((sp_ddepend_move == 1) && !bm->current_layer))) {
					Update_RecAge_Distrib(bm, species, stock_id, sp_ddepend_move, llogfp);
				}

			}
		}
	}
	free1d(IndSpawn);

	return;
}

/**
 * Static Functions.
 *
 */

/**
 *	\brief Routine to update overall population age distribution arrays,
 *	for homogeneous populations that smoothes local variations and
 *	resets for the coming year
 *
 */
static void Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp) {

	int cohort, k, classize, maxstock_id, need_recupdate, i, ij, diff, relk, b, sp_recruitpeak;
	double totsum, totksum, maxvalue, sp_recruitRange, sp_AgeClassSize;
	int s_id;

	sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	maxstock_id = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
	need_recupdate = (int) (FunctGroupArray[sp].speciesParams[need_recupdate_id]);
	sp_recruitpeak = (int) (FunctGroupArray[sp].speciesParams[flagrecpeak_id]);

	if (sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;

	if (verbose > 1)
		printf("Updating age distribution\n");


	if ((int) (sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int) (sp_AgeClassSize);

	if (classize == 1) {
		/* If an age class is a year class then should always just have a transference ratio of 1.0 */
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
			for (i = 0; i < maxstock_id; i++) {
				bm->tempVERTpopratio[i][sp][cohort][0] = 1.0;
			}
			if (sp_ddepend_move == 1) {
				/* If site attached just update one box - doesn't effect calculations, but done for speed
				 (remove redundant loops)
				 */
				FunctGroupArray[sp].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][0] = 1.0;
			} else {
				for (ij = 0; ij < bm->nbox; ij++) {
					for (k = 0; k < bm->boxes[ij].nz; k++) {
						FunctGroupArray[sp].boxVERTpopratio[ij][k][cohort][0] = 1.0;
					}
				}
			}
		}
	} else {
		/* Check to see if animal has site attachment and non homogeneous populations */
		if (!bm->flaghomog_sp) {
			/* Nothing to do as want to keep local distributions unchanged */
		} else if (sp_ddepend_move == 1) {
			/* Site attached case done box by box */
			for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
				totsum = 0;
				for (k = 0; k < classize; k++) {
					totsum += bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				if (!totsum)
					quit("%s-%d had ltotsum = 0\n", FunctGroupArray[sp].groupCode, cohort);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for (k = 0; k < classize; k++) {
					bm->tempVERTpopratio[stock_id][sp][cohort][k] /= (totsum + small_num);

					if (bm->tempVERTpopratio[stock_id][sp][cohort][k] > maxvalue)
						maxvalue = bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				 cohorts are disproportinately lost and that not all individuals grow
				 equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for (k = 0; k < classize; k++) {
					if ((cohort || (!cohort && k)) && (bm->tempVERTpopratio[stock_id][sp][cohort][k] < (maxvalue / sp_recruitRange))) {
						bm->tempVERTpopratio[stock_id][sp][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				/*
				 if(do_debug && (bm->which_check == species)){
				 fprintf(llogfp,"Time: %e, %s-%d stock: %d, ltotksum: %e\n",
				 bm->dayt, FunctGroupArray[sp].groupCode, cohort, stock_id, totksum);
				 }
				 */

				if (totksum != 1) {
					/* Renormalise */
					for (k = 0; k < classize; k++) {
						bm->tempVERTpopratio[stock_id][sp][cohort][k] /= totksum;
					}
				}

				/* If site attached update local age distribution */
				for (k = 0; k < classize; k++) {
					FunctGroupArray[sp].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][k] = bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				/* If last box then save average value for the entire stock */
				if (bm->current_box == bm->last_box && !bm->current_layer) {
					for (i = 0; i < maxstock_id; i++) {
						for (k = 0; k < classize; k++) {
							sumSTOCK[i][k] = 0;
							nSTOCK[i][k] = 0;
						}
					}

					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								s_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								for (b = 0; b < classize; b++) {
									sumSTOCK[s_id][b] += FunctGroupArray[sp].boxVERTpopratio[ij][k][cohort][b];
									nSTOCK[s_id][b]++;

								}
							}
						}
					}

					for (i = 0; i < maxstock_id; i++) {
						for (k = 0; k < classize; k++) {
							bm->tempVERTpopratio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small_num);
						}
					}
				}
			}
		} else {
			/* Global population done simultaneously */
			for (i = 0; i < maxstock_id; i++) {
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
					totsum = 0;
					for (k = 0; k < classize; k++) {
						totsum += bm->tempVERTpopratio[i][sp][cohort][k] + bm->agingMIG[sp][cohort];
					}

					if (!totsum)
						quit("%s-%d had totsum = 0\n", FunctGroupArray[sp].groupCode, cohort);

					/* Normalise and find maximum entry */
					maxvalue = -MAXDOUBLE;
					for (k = 0; k < classize; k++) {

						if (!k) {
							/* If first slice of the ageclass then may have entrants from
							 the Migration array to consider */
							bm->tempVERTpopratio[i][sp][cohort][k] = (bm->tempVERTpopratio[i][sp][cohort][k] + bm->agingMIG[sp][cohort]) / (totsum + small_num);
						} else
							bm->tempVERTpopratio[i][sp][cohort][k] /= (totsum + small_num);

						if (bm->tempVERTpopratio[i][sp][cohort][k] > maxvalue)
							maxvalue = bm->tempVERTpopratio[i][sp][cohort][k];
					}

					/* Re-adjust (if necessary) - assuming that very populus
					 cohorts are disproportinately lost and that not all individuals grow
					 equally fast so some will sneak ahead/lag behind anyway */
					totksum = 0;
					for (k = 0; k < classize; k++) {
						if ((cohort || (!cohort && k)) && (bm->tempVERTpopratio[i][sp][cohort][k] < (maxvalue / sp_recruitRange))) {
							bm->tempVERTpopratio[i][sp][cohort][k] = maxvalue / sp_recruitRange;
						}

						totksum += bm->tempVERTpopratio[i][sp][cohort][k];
					}

					/*
					 if(do_debug && (bm->which_check == species)){
					 fprintf(llogfp,"Time: %e, %s-%d stock: %d, totksum: %e\n",
					 bm->dayt, FunctGroupArray[sp].groupCode, cohort, i, totksum);
					 }
					 */

					if (totksum != 1) {
						/* Renormalise */
						for (k = 0; k < classize; k++) {
							bm->tempVERTpopratio[i][sp][cohort][k] /= totksum;
						}
					}

					/* Update local age distribution */
					for (ij = 0; ij < bm->nbox; ij++) {
						if (bm->boxes[ij].type != BOUNDARY) {
							diff = bm->wcnz - bm->boxes[ij].nz;
							for (k = 0; k < bm->boxes[ij].nz; k++) {
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

								if (stock_id == i) {
									/* If in box matching current stock id then update local age distribution with
									 overall stock value */
									for (b = 0; b < classize; b++) {
										FunctGroupArray[sp].boxVERTpopratio[ij][k][cohort][b] = bm->tempVERTpopratio[i][sp][cohort][b];
									}
								}
							}
						}
					}
				}
			}
		}
	}

	/* If aging alone then ended, if has to recruit also then set flag to -1 to signal already
	 done age distribution recalculation */
	if (need_recupdate)
		FunctGroupArray[sp].speciesParams[need_update_id] = -1;
	else
		FunctGroupArray[sp].speciesParams[need_update_id] = 0;

	return;
}

/**
 *
 *	\brief Routine to update population age distribution for only the youngest entry,
 *	for homogeneous populations that smoothes local variations and
 *	resets for the coming year
 *
 */
static void Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, FILE *llogfp) {

	int cohort, k, classize, maxstock_id, i, ij, diff, relk, s_id, b, sp_recruitpeak;
	double totsum, totksum, maxvalue, sp_recruitRange, sp_AgeClassSize;

	if (verbose > 1)
		printf("Updating recage distribution for %s\n", FunctGroupArray[sp].groupCode);

	sp_AgeClassSize = FunctGroupArray[sp].speciesParams[AgeClassSize_id];
	maxstock_id = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);
	sp_recruitpeak = (int) (FunctGroupArray[sp].speciesParams[flagrecpeak_id]);

	if (sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;

	cohort = 0; // As only the youngest age class being dealt with

	if ((int) (sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int) (sp_AgeClassSize);

	if (classize == 1) {
		/* If an age class is a year class then should always just have a transference ratio of 1.0 */
		for (i = 0; i < maxstock_id; i++) {
			bm->tempVERTpopratio[stock_id][sp][cohort][0] = 1.0;
		}

		if (sp_ddepend_move == 1) {
			/* If site attached just update one box - doesn't effect calculations, but done for speed
			 (remove redundant loops)
			 */
			FunctGroupArray[sp].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][0] = 1.0;
		} else {
			for (ij = 0; ij < bm->nbox; ij++) {
				for (k = 0; k < bm->boxes[ij].nz; k++) {
					FunctGroupArray[sp].boxVERTpopratio[ij][k][cohort][0] = 1.0;
				}
			}
		}
	} else {
		/* Check to see if animal has site attachment and non homogeneous populations */
		if (!bm->flaghomog_sp) {
			/* Nothing to do as want to keep local distributions unchanged */
		} else if (sp_ddepend_move == 1) {
			/* Site attached case done box by box */
			totsum = 0;
			for (k = 0; k < classize; k++) {
				totsum += recVERTpopratio[stock_id][sp][k];
			}

			if (!totsum)
				quit("%s-0 had lrectotsum = 0\n", FunctGroupArray[sp].groupCode);

			/* Normalise and find maximum entry */
			maxvalue = -MAXDOUBLE;
			for (k = 0; k < classize; k++) {
				bm->tempVERTpopratio[stock_id][sp][cohort][k] = recVERTpopratio[stock_id][sp][k] / (totsum + small_num);
				if (bm->tempVERTpopratio[stock_id][sp][cohort][k] > maxvalue)
					maxvalue = bm->tempVERTpopratio[stock_id][sp][cohort][k];
			}

			/* Re-adjust (if necessary) - assuming that very populus
			 cohorts are disproportinately lost and that not all individuals grow
			 equally fast so some will sneak ahead/lag behind anyway */
			totksum = 0;
			for (k = 0; k < classize; k++) {
				if (bm->tempVERTpopratio[stock_id][sp][cohort][k] < (maxvalue / sp_recruitRange)) {
					bm->tempVERTpopratio[stock_id][sp][cohort][k] = maxvalue / sp_recruitRange;
				}

				totksum += bm->tempVERTpopratio[stock_id][sp][cohort][k];
			}

			/*
			 if(do_debug && (bm->which_check == species)){
			 fprintf(llogfp,"Time: %e, %s-%d stock: %d, lrectotksum: %e\n",
			 bm->dayt, FunctGroupArray[sp].groupCode, cohort, stock_id, totksum);
			 }
			 */

			if (totksum != 1) {
				/* Renormalise */
				for (k = 0; k < classize; k++) {
					bm->tempVERTpopratio[stock_id][sp][cohort][k] /= totksum;
				}
			}

			/* If site attached update local age distribution */
			for (k = 0; k < classize; k++) {
				FunctGroupArray[sp].boxVERTpopratio[bm->current_box][bm->current_layer][cohort][k] = bm->tempVERTpopratio[stock_id][sp][cohort][k];
			}

			/* If last box then save average value for the entire stock */
			if (bm->current_box == bm->last_box && !bm->current_layer) {
				for (i = 0; i < maxstock_id; i++) {
					for (k = 0; k < classize; k++) {
						sumSTOCK[i][k] = 0;
						nSTOCK[i][k] = 0;
					}
				}

				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						diff = bm->wcnz - bm->boxes[ij].nz;
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							s_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

							for (b = 0; b < classize; b++) {
								sumSTOCK[s_id][b] += FunctGroupArray[sp].boxVERTpopratio[ij][k][cohort][b];
								nSTOCK[s_id][b]++;
							}
						}
					}
				}

				for (i = 0; i < maxstock_id; i++) {
					for (k = 0; k < classize; k++) {
						bm->tempVERTpopratio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small_num);
					}
				}
			}
		} else {
			/* Global population done simultaneously */
			for (i = 0; i < maxstock_id; i++) {
				totsum = 0;
				for (k = 0; k < classize; k++) {
					totsum += recVERTpopratio[i][sp][k];
				}

				if (!totsum)
					quit("%s-0 had rectotsum = 0\n", FunctGroupArray[sp].groupCode);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for (k = 0; k < classize; k++) {
					bm->tempVERTpopratio[i][sp][cohort][k] = recVERTpopratio[i][sp][k] / (totsum + small_num);

					if (bm->tempVERTpopratio[i][sp][cohort][k] > maxvalue)
						maxvalue = bm->tempVERTpopratio[i][sp][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				 cohorts are disproportinately lost and that not all individuals grow
				 equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for (k = 0; k < classize; k++) {
					if (bm->tempVERTpopratio[i][sp][cohort][k] < (maxvalue / sp_recruitRange)) {
						bm->tempVERTpopratio[i][sp][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempVERTpopratio[i][sp][cohort][k];
				}

				/*
				 if(do_debug && (bm->which_check == species)){
				 fprintf(llogfp,"Time: %e, %s-%d stock: %d, rectotksum: %e\n",
				 bm->dayt, FunctGroupArray[sp].groupCode, cohort, i, totksum);
				 }
				 */

				if (totksum != 1) {
					/* Renormalise */
					for (k = 0; k < classize; k++) {
						bm->tempVERTpopratio[i][sp][cohort][k] /= totksum;
					}
				}

				/* Update local age distribution */
				for (ij = 0; ij < bm->nbox; ij++) {
					if (bm->boxes[ij].type != BOUNDARY) {
						diff = bm->wcnz - bm->boxes[ij].nz;
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							s_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

							if (s_id == i) {
								/* If in box matching current stock id then update local age distribution with
								 overall stock value */
								for (b = 0; b < classize; b++) {
									FunctGroupArray[sp].boxVERTpopratio[ij][k][cohort][b] = bm->tempVERTpopratio[i][sp][cohort][b];
								}
							}
						}
					}
				}
			}
		}
	}

	/* Reset the update flags */
	FunctGroupArray[sp].speciesParams[need_update_id] = 0;
	FunctGroupArray[sp].speciesParams[need_recupdate_id] = 0;

	return;
}

/**
 *
 *	\brief Routine to prepare for aging (if done after process is begun then can
 *	have zero entries so update fails as not completed again up so can't
 *	determine correct distribution.
 *
 */
static void Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp) {
	int ij, k, stock_id, diff, relk, cohort, den, maxstock;

	maxstock = (int) (FunctGroupArray[sp].speciesParams[numstock_id]);

	/* Initialise */
	for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
		totden[sp][cohort] = 0;
		for (k = 0; k < maxstock; k++) {
			AGE_stock_struct_prop[sp][cohort][k] = 0;
		}
		for (k = 0; k < bm->wcnz; k++) {
			for (ij = 0; ij < bm->nbox; ij++) {
				FunctGroupArray[sp].AGEnewden[cohort][k][ij] = 0.0;
			}
		}
	}

	/* Get spatial distributions */
	for (ij = 0; ij < bm->nbox; ij++) {
		if (bm->boxes[ij].type != BOUNDARY) {
			diff = bm->wcnz - bm->boxes[ij].nz;
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				/* Determine relative depth */
				relk = k + diff;

				/* Identify the stock under consideration */
				stock_id = Util_Get_Current_Stock_Index(bm, sp, ij, relk);

				/* Update density and current stock distribution */
				for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

					den = FunctGroupArray[sp].NumsTracers[cohort];

					totden[sp][cohort] += bm->boxes[ij].tr[k][den];
					AGE_stock_struct_prop[sp][cohort][stock_id] += bm->boxes[ij].tr[k][den];

					/* Begin constructing spatial distribution */
					FunctGroupArray[sp].AGEnewden[cohort][k][ij] = bm->boxes[ij].tr[k][den];
					/* Check the vakues */
					if(bm->ecotest > 1){
						if(!_finite(AGE_stock_struct_prop[sp][cohort][k])){
							fprintf(stderr, "AGE_stock_struct_prop[%s][%d][%d] is nan\n", FunctGroupArray[sp].groupCode, cohort, k);
							fprintf(stderr, "bm->boxes[%d].tr[%d][%d] = %e\n", ij, k, den, bm->boxes[ij].tr[k][den]);
							quit("ERROR\n");
						}
					}

				}
			}
		}
	}

	/* Normalise distributions */
	for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
		for (ij = 0; ij < bm->nbox; ij++) {
			for (k = 0; k < bm->boxes[ij].nz; k++) {
				if(totden[sp][cohort] == 0){
					FunctGroupArray[sp].AGEnewden[cohort][k][ij] = small_num;
				}else{
					FunctGroupArray[sp].AGEnewden[cohort][k][ij] /= totden[sp][cohort];
				}
			}
		}
	}

	/* Get stock structure */
	for (k = 0; k < maxstock; k++) {
		for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
			if(totden[sp][cohort] == 0){
				AGE_stock_struct_prop[sp][cohort][k] = small_num;
			}else{
				AGE_stock_struct_prop[sp][cohort][k] /= totden[sp][cohort];
				if (!AGE_stock_struct_prop[sp][cohort][k])
					AGE_stock_struct_prop[sp][cohort][k] = small_num;
			}
			/* Check the vakues */
			if(bm->ecotest > 1){
				if(!_finite(AGE_stock_struct_prop[sp][cohort][k])){
					fprintf(stderr, "totden[%d][%d] = %e\n", sp, cohort, totden[sp][cohort]);
					fprintf(stderr, "AGE_stock_struct_prop[%s][%d][%d] is nan\n", FunctGroupArray[sp].groupCode, cohort, k);
					quit("ERROR\n");
				}
			}
		}
	}

	return;
}

/**
 *	Routine to calculate spawning stock size when multiple stocks per group
 *
 */
static void Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp) {
	int n, stock_id;
	double scale, amt;

	for (n = 0; n < maxstock_id; n++)
		stock_prop[sp][n] = 0.0;

	for (n = 0; n < FunctGroupArray[sp].numCohorts; n++) {
		/* If spawning return only spawners in population */
		if (!who_call)
			scale = 1.0;
		else
			scale = FunctGroupArray[sp].scaled_FSPB[n];

		for (stock_id = 0; stock_id < maxstock_id; stock_id++) {
			stock_prop[sp][stock_id] += bm->stock_struct_prop[sp][n][stock_id] * scale;
		}
	}

	/* Find total amount */
	amt = 0;
	for (n = 0; n < maxstock_id; n++)
		amt += stock_prop[sp][n];

	*remnant = amt;

	/* Error tracking *
	 if((bm->debug == debug_age) && ((sp == bm->which_check) || (sp == bm->move_check)) && (bm->dayt > bm->checkstart)){
	 for(n=0; n<maxstock_id; n++){
	 fprintf(llogfp,"%s stock%d %e\n",
	 FunctGroupArray[sp].groupCode, n, stock_prop[sp][n]);
	 }
	 }
	 */
	return;
}

/**
 * \brief Get The cohort stage of this group.
 *
 * If this group is a vertebrate group then compare the given cohort value to the age when
 * the group matures. If its greater than this age then its a adult else its a jub.
 * For the rest of the groups just return the given cohort value.
 *
 */
static int Get_Cohort_Stage(MSEBoxModel *bm, int guildcase, int cohort) {
	int chrtstage;

	if (FunctGroupArray[guildcase].isVertebrate == TRUE) {
		if (cohort < FunctGroupArray[guildcase].speciesParams[age_mat_id])
			chrtstage = 0;
		else
			chrtstage = 1;
	} else {
		chrtstage = cohort;
	}
	return chrtstage;
}

/**
 * \brief Determine handling and search times for fish feeding
 *
 */
static void Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, double SN, double RN, double *vl, double *ht) {
	double Relative_reserve, wgteffect, vla, vlb, hta, htb;
	double numsec = 86400.0; /* number of seconds a day */

	vla = FunctGroupArray[guildcase].speciesParams[vla_id];
	vlb = FunctGroupArray[guildcase].speciesParams[vlb_id];
	hta = FunctGroupArray[guildcase].speciesParams[hta_id];
	htb = FunctGroupArray[guildcase].speciesParams[htb_id];

	/* Condition of fish/vertebrate and its effect on ability to handle and find food */
	Relative_reserve = RN / (X_RS * SN);
	wgteffect = 1.0;
	if (Relative_reserve < Kthresh1)
		wgteffect = KHTD;
	if (Relative_reserve < Kthresh2)
		wgteffect = KHTI;

	/* Search volume - convert N to C here so can use existing parameter values */
	*vl = vla * pow(SN * bm->X_CN, vlb) / numsec;

	/* Handling time - convert N to C here so can use existing parameter values */
	*ht = wgteffect * hta * pow(SN * bm->X_CN, -htb) * numsec;

	return;
}

/**
 *	\brief Partition the total grazing of vertebrates on catch amongst the
 *	species caught
 *
 */
static void Partition_Grazed_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double availcatch, double grazedcatch, double ***SP, FILE *llogfp) {
	double ratio, eatthis, step1;
	int prey, preyage, chrtstage, preychrt, fleet;
	double ratioA;
	// If something has gone wrong with the grazing term don't go any further here
	if (grazedcatch < 0)
		return;

	if (FunctGroupArray[guildcase].speciesParams[overwintering_id] > 0) {
		/* Don't do anything as overwintering and in status */
		return;

	}

	/* Get the cohort value = either adult or juv depending on the maturity age of the group */
	chrtstage = Get_Cohort_Stage(bm, guildcase, chrt);

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].speciesParams[flag_id] && FunctGroupArray[prey].isVertebrate == TRUE) {
			for (preychrt = 0; preychrt < FunctGroupArray[prey].numCohorts; preychrt++) {
				if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
					preyage = 0;
				else
					preyage = 1;
				if ((bm->pSPFCeat[guildcase][prey][chrtstage][preyage] > 0.0)) {
					if (SP[prey][preychrt][SN_id] >= FunctGroupArray[guildcase].speciesParams[KLP_id] * SN) {
						if (SP[prey][preychrt][SN_id] <= FunctGroupArray[guildcase].speciesParams[KUP_id] * SN) {
							step1 = 0;
							for (fleet = 0; fleet < bm->K_num_fisheries; fleet++) {
								step1 += bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet];
							}
							eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) / (bm->cell_vol + small_num);
							ratio = eatthis / (availcatch + small_num);
							for (fleet = 0; fleet < bm->K_num_fisheries; fleet++) {
								ratioA = bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet] / (step1 + small_num);
								bm->FCcaughttemp[prey][fleet][preychrt] -= grazedcatch * ratio * ratioA * bm->cell_vol / (SP[prey][preychrt][SN_id]
										+ SP[prey][preychrt][RN_id]);
								if (bm->FCcaughttemp[prey][fleet][preychrt] < 0.0)
									bm->FCcaughttemp[prey][fleet][preychrt] = 0.0;
							}
						}
					}
				}
			}
		}
	}

	return;
}

/**
 * \brief Respiration (basal) for vertebrates
 *
 */
static void Fish_Respiration(MSEBoxModel *bm, int guildcase, double SN, double RN, double Dens, double *respire) {
	double restresp, KA, KB, KST, relres, Ktmp;

	KA = FunctGroupArray[guildcase].speciesParams[KA_id];
	KB = FunctGroupArray[guildcase].speciesParams[KB_id];
	KST = FunctGroupArray[guildcase].speciesParams[KST_id];
	Ktmp = FunctGroupArray[guildcase].speciesParams[Ktmp_id];

	/* Calculate relative reserves */
	relres = RN / (X_RS * SN);

	/* Calculate rest respiration */
	restresp = exp(Ktmp * H2Otemp) * KA * pow((SN + RN) * bm->X_CN, KB) / 86400.0;
	if (relres < Kthresh2)
		restresp = KST * restresp;


	/* Individual rate now taken to level of the population as doing growth at population level */
	*respire = restresp * Dens;

	return;

}

static void Print_Diagnostic_Grazing(MSEBoxModel *bm, FILE *llogfp, int guildcase, double **spGRAZEinfo) {
	int habitat, i;

	for (habitat = wc_id; habitat < bm->num_active_habitats; habitat++) {
		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				fprintf(llogfp, "%s grazes on %s = %e\n", FunctGroupArray[guildcase].groupCode, FunctGroupArray[i].groupCode, spGRAZEinfo[i][habitat]);
			}
		}
		fprintf(llogfp, "%s grazes on %s = %e\n", FunctGroupArray[guildcase].groupCode, FunctGroupArray[availfish_id].groupCode,
				spGRAZEinfo[availfish_id][habitat]);
		fprintf(llogfp, "%s grazes on %s = %e\n", FunctGroupArray[guildcase].groupCode, FunctGroupArray[availcatch_id].groupCode,
				spGRAZEinfo[availcatch_id][habitat]);
	}
}

