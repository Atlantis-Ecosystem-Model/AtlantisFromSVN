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

 08-12-2012 Beth Fulton
 Replaced agingMIG with MIGRATION[sp].aging[cohort]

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

static void Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, double SN, double RN, double *vl, double *ht);
static void Fish_Respiration(MSEBoxModel *bm, int guildcase, double SN, double RN, double Dens, double *respire);
static void Partition_Weight(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp);
static void Vert_Mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens, double Wgt, double *mort, double *waste, FILE *llogfp);
static void Print_Diagnostic_Grazing(MSEBoxModel *bm, FILE *llogfp, int guildcase, double **spGRAZEinfo);
static void Vertebrate_Activities(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, FILE *llogfp, int guildcase, double SC, double RC, double NUMS, int predcase,
				int chrt, double E1_sp, double E2_sp, double E3_sp, double E4_sp, double PB_scale, double BB_scale, double **spPREYinfo, double **spGRAZEinfo,
				double ***spSPinfo, double *Growth, double *GrazeLive, double *FRCsp, double *Tot_sp, double *Mort, double *ReleaseNH, double *ProdnDL,
				double *ProdnDR);


/**
 *	\brief Vertebrate size subroutine
 *
 *	@returns The length (li) of an individual of weight Wgt
 */
double Ecology_Get_Size(MSEBoxModel *bm, int species, double Wgt) {
	double li = 0.0;

	double li_a = FunctGroupArray[species].speciesParams[li_a_id];
	double li_b = 1.0 / (FunctGroupArray[species].speciesParams[li_b_id] + small_num);
	double wi = (Wgt * k_wetdry * bm->X_CN) / 1000.0;
	double w_on_a = wi / (li_a + small_num);
	li = pow(w_on_a, li_b);

	return li;
}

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

	double Kcov_juv, Bcov_juv, Kcov_ad, Bcov_ad, cover;
	int sp_likeREEF, sp_likeFLAT, sp_likeCANYON, stage, kij, sp_likeSOFT;
	int habitat_dependent;
	int sp;
	int sp_like;

	habitat_dependent = (int) (FunctGroupArray[guildcase].speciesParams[habitat_dependent_id]);
	Kcov_juv = FunctGroupArray[guildcase].speciesParams[Kcov_juv_id];
	Bcov_juv = FunctGroupArray[guildcase].speciesParams[Bcov_juv_id];
	Kcov_ad = FunctGroupArray[guildcase].speciesParams[Kcov_ad_id];
	Bcov_ad = FunctGroupArray[guildcase].speciesParams[Bcov_ad_id];

	if (bm->flaghabdepend && habitat_dependent) {

		/* Determine coastal habitat degradation effects */

		for (kij = 0; kij < bm->K_num_bed_types; kij++) {
			if (Box_degradedi[boxin] && (cdepth < -250) && bm->flagdegrade) {
				BED_scale[kij] = Util_Get_Accumulative_Change_Scale(bm, BEDchange_max_num, BEDchange[kij]);
			} else {
				BED_scale[kij] = 1.0;
			}
		}

		for (stage = 0; stage < FunctGroupArray[guildcase].numStages; stage++) {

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
							cover += cover_info[FunctGroupArray[sp].coverID][boxin];
						}
					//}
				}
			}

			sp_likeREEF = bm->HABITATlike[guildcase][stage][bm->REEFcover_id];
			sp_likeFLAT = bm->HABITATlike[guildcase][stage][bm->FLATcover_id];
			sp_likeSOFT = bm->HABITATlike[guildcase][stage][bm->SOFTcover_id];
			sp_likeCANYON = bm->HABITATlike[guildcase][stage][bm->CANYONcover_id];

			if (sp_likeREEF)
				cover += cover_info[bm->REEFcover_id][boxin] * BED_scale[reef_id];
			if (sp_likeFLAT)
				cover += cover_info[bm->FLATcover_id][boxin] * BED_scale[flat_id];
			if (sp_likeSOFT)
				cover += cover_info[bm->SOFTcover_id][boxin] * BED_scale[soft_id];
			if (sp_likeCANYON)
				cover *= (1.0 + cover_info[bm->CANYONcover_id][boxin]);

			if (stage)
				bm->refuge_status[guildcase][boxin][stage] = exp(-Kcov_ad * cover + Bcov_ad) + 1.0 / Kcov_ad;
			else
				bm->refuge_status[guildcase][boxin][stage] = exp(-Kcov_juv * cover + Bcov_juv) + 1.0 / Kcov_juv;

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
	double eatthis, step1, initavailfish, initstep1, fish_available;
	int prey, preyage, boxin, chrtstage, preychrt, /*maxstock_id, */preystock, diff, relk, pHsensitive_sp, bpreychrt;
	char code[100];
	double KLP_SN, KUP_SN, pHscalar;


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
		for (bpreychrt = 0; bpreychrt < FunctGroupArray[prey].numCohorts * FunctGroupArray[prey].numGeneTypes; bpreychrt++) {
			preychrt = bpreychrt / FunctGroupArray[prey].numGeneTypes;
			if (FunctGroupArray[prey].isVertebrate == TRUE && FunctGroupArray[prey].speciesParams[flag_id]) {

				/* Have to leave loop order as is for now to match original code */
				if(preychrt > FunctGroupArray[prey].numCohorts )
					continue;

				if (SP[prey][bpreychrt][DEN_id] > 0) {
					if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
						preyage = 0;
					else
						preyage = 1;

					pHsensitive_sp = (int) (FunctGroupArray[prey].speciesParams[flagpHsensitive_id]);
					if(pHsensitive_sp){
						pHscalar = FunctGroupArray[prey].pHcorr;   // Positive as assume availability being higher as pH drops
					} else {
						pHscalar = 1.0;
					}
					
					/**/
					if((guildcase == bm->which_check) && (bm->checkbox == bm->current_box)) {
						fprintf(llogfp,"Time: %e box%d-%d %s-%d vs %s-%d (preySN: %e, KLP_SN: %e, KUP_SN: %e, pSPVERTeat[%s][%s][%d][%d]: %e\n",
							bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, 
							FunctGroupArray[prey].groupCode, preychrt, SP[prey][preychrt][SN_id], KLP_SN, KUP_SN, 
							FunctGroupArray[guildcase].groupCode, FunctGroupArray[prey].groupCode, 
							chrtstage, preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage]); 
					}
					/**/

					if (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0) {
						if (SP[prey][bpreychrt][SN_id] >= KLP_SN && SP[prey][bpreychrt][SN_id] <= KUP_SN) {

							initavailfish = (fish_available);
							diff = bm->wcnz - bm->boxes[bm->current_box].nz;
							relk = bm->current_layer + diff;
							preystock = Util_Get_Current_Stock_Index(bm, prey, bm->current_box, relk);

							step1 = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage]
									* bm->refuge_status[prey][boxin][preyage] * pHscalar;
							
							if (!bm->flag_olddiet && (step1 > 1.0))
								step1 = 1.0;

							initstep1 = step1;
							/**
							 if(_isnan(step1)){

							 fprintf(llogfp, "pred: %s, availfish: %e, chrtstage: %d, prey: %s, preychrt: %d, step1: %e, p_SP: %e, pSTOCK[%s][%d][%d]: %e, refuge_status: %e, KLP: %e, KUP: %e\n",
							 FunctGroupArray[guildcase].groupCode, fish_available, chrtstage, FunctGroupArray[prey].groupCode, preychrt, step1, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], FunctGroupArray[prey].groupCode, preystock, preyage, pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], FunctGroupArray[guildcase].speciesParams[KLP_id], FunctGroupArray[guildcase].speciesParams[KUP_id]);
							 fprintf(llogfp,"preySN: %e, predSN: %e, KLPpredSC: %e, KUPpredSN: %e\n",
							 SP[prey][preychrt][SN_id], SN, FunctGroupArray[guildcase].speciesParams[KLP_id]*SN, FunctGroupArray[guildcase].speciesParams[KUP_id]*SN);
							 }
							 **/

							/* The amount of fish available - this value is a biomass value */
							eatthis = step1 * ((SP[prey][bpreychrt][SN_id] + SP[prey][bpreychrt][RN_id]) * SP[prey][bpreychrt][DEN_id] / (bm->cell_vol
									+ small_num));
							fish_available += eatthis;

							/**/
							//assert((_finite(fish_available)));

							//if (!(_finite(fish_available))) {//|| ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))){
							/**/
							//if((guildcase == bm->which_check) && (bm->checkbox == bm->current_box)) {
							if((bm->checkbox == bm->current_box)) {
								fprintf(llogfp,
									"Time %e, box%d-%d, pred: %s, availfish: %.20e (%e), chrtstage: %d, prey: %s, preychrt: %d (bpreychrt: %d), bm->cell_vol: %e, preySN: %.20e, preyRN: %.20e, preyDEN: %.20e, preyBiom: %.20e\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, fish_available, initavailfish, chrtstage, FunctGroupArray[prey].groupCode,
										preychrt, bpreychrt, bm->cell_vol, SP[prey][bpreychrt][SN_id], SP[prey][bpreychrt][RN_id], SP[prey][bpreychrt][DEN_id],
										((SP[prey][bpreychrt][SN_id] + SP[prey][bpreychrt][RN_id]) * SP[prey][bpreychrt][DEN_id] / (bm->cell_vol + small_num)));
								fprintf(llogfp,
										"(%s-%d vs %s-%d) bm->pSPVERTeat[%s][%s][%d][%d]: %.20e, eatthis: %.20e, step1: %.20e (%.20e), pSTOCK[%d][%d][%d]: %.20e, refuge_status[%d][%d][%d]: %.20e\n",
										FunctGroupArray[guildcase].groupCode, chrt, FunctGroupArray[prey].groupCode, preychrt,
										FunctGroupArray[guildcase].groupCode, FunctGroupArray[prey].groupCode, chrtstage,
										preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], eatthis, step1, initstep1, prey, preystock, preyage,
										pSTOCK[prey][preystock][preyage], prey, boxin, preyage, bm->refuge_status[prey][boxin][preyage]);
							//	assert((_finite(fish_available)));
							}
							/**/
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
	double ratio, eatthis, step1, initval_eaten, initratio, initeatthis, pHscalar;
	int prey, preyage, boxin, chrtstage, preychrt, bpreychrt, /*maxstock_id, */prey_stock_type, preystock, diff, relk, pHsensitive_sp;
	char code[100];

	if (FunctGroupArray[guildcase].groupAgeType == AGE_STRUCTURED_BIOMASS && chrt == 0)
		sprintf(code, "j%s", FunctGroupArray[guildcase].groupCode);
	else
		sprintf(code, "%s", FunctGroupArray[guildcase].groupCode);

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Partition_Grazed_Fish parameters: guildcase = %s, chrt = %d, SN = %.20e, availfish = %.20e, grazedfish = %.20e\n",
				code, chrt, SN, availfish, grazedfish);

	}
	// If something has gone wrong with the grazing term don't go any further here
	if (grazedfish < 0)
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
			for (bpreychrt = 0; bpreychrt < FunctGroupArray[prey].numCohorts * FunctGroupArray[prey].numGeneTypes; bpreychrt++) {
				preychrt = bpreychrt / FunctGroupArray[prey].numGeneTypes;
				if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
					preyage = 0;
				else
					preyage = 1;

				pHsensitive_sp = (int) (FunctGroupArray[prey].speciesParams[flagpHsensitive_id]);
				if(pHsensitive_sp){
					pHscalar = FunctGroupArray[prey].pHcorr;   // Positive as assume availability being higher as pH drops
				} else {
					pHscalar = 1.0;
				}

				if ((SP[prey][bpreychrt][DEN_id] > 0.0) && (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0)) {
					if (SP[prey][bpreychrt][SN_id] >= FunctGroupArray[guildcase].speciesParams[KLP_id] * SN) {
						if (SP[prey][bpreychrt][SN_id] <= FunctGroupArray[guildcase].speciesParams[KUP_id] * SN) {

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
							        * bm->refuge_status[prey][boxin][preyage] * pHscalar;
							
							if(!bm->flag_olddiet && (step1 > 1.0))
								step1 = 1.0;

							eatthis = step1 * (SP[prey][bpreychrt][SN_id] + SP[prey][bpreychrt][RN_id])
									* SP[prey][bpreychrt][DEN_id] / (bm->cell_vol + small_num);


							//if (!(_finite(eatthis))) {
							/**/
							if((prey == bm->which_check) && (bm->checkbox == bm->current_box)) {
								fprintf(llogfp,
									"Time: %e, box-%d-%d %s-%d eating %.20e %s-%d (step1: %.20e, pEAT: %.20e, pSTOCK: %.20e, refuge_status: %.20e, sn: %.20e, rn: %.20e, den: %.20e, vol: %.20e, small: %.20e, step1: %.20e)\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrtstage, eatthis,
										FunctGroupArray[prey].groupCode, preyage, step1, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage],
										pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], SP[prey][bpreychrt][SN_id],
										SP[prey][bpreychrt][RN_id], SP[prey][bpreychrt][DEN_id], bm->cell_vol, (double) small_num, step1);
							}
							/**/
							assert((_finite(eatthis)));

							/*
							if(guildcase == 0){
								fprintf(llogfp,
									"Time: %e, box-%d-%d %s-%d eating %e %s-%d (pEAT: %e, pSTOCK: %e, refuge_status: %e, sn: %e, rn: %e, den: %e, vol: %e, small: %e, step1: %e)\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrtstage, eatthis,
										FunctGroupArray[prey].groupCode, preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage],
										pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], SP[prey][preychrt][SN_id],
										SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id], bm->cell_vol, (double) small_num, step1);
							}
							*/

							initeatthis = eatthis;

							ratio = eatthis / (availfish + small_num);

							/**/
							if((prey == bm->which_check) && (bm->checkbox == bm->current_box)) {
								fprintf(llogfp,"Time: %e box%d-%d %s-%d, ratio: %.20e eatthis: %.20e availfish: %.20e\n",
									bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[prey].groupCode, preychrt, ratio, eatthis, availfish);
							}
							/**/

							initratio = ratio;

							/* Calculate the number eaten */
							step1 = grazedfish * ratio * bm->cell_vol / (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id] + small_num);

							FunctGroupArray[prey].preyEaten[preychrt][wc_id] += step1;
							bm->calcMnumPerPred[prey][guildcase][current_id] += step1;
							bm->calcTrackedMort[prey][preychrt][preystock][ongoingM2_id] += (step1 * FunctGroupArray[prey].speciesParams[Mdt_id]);
							bm->calcTrackedPredMort[prey][preychrt][preystock][guildcase][ongoing_id] += (step1 * FunctGroupArray[prey].speciesParams[Mdt_id]);

							/**/
							if((prey == bm->which_check) && (bm->checkbox == bm->current_box)) {
								fprintf(llogfp,"Time: %e box%d-%d %s-%d, had %.20e eaten by %s-%d (step1: %.20e grazedfish: %.20e ratio: %.20e cell_vol: %.20e, SN: %.20e, RN: %.20e)\n",
									bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[prey].groupCode, preychrt, step1, FunctGroupArray[guildcase].groupCode, chrt,
									step1, grazedfish, ratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id]);
							}
							/**/


							if(bm->track_atomic_ratio == TRUE && step1 > 0){
								Update_Weighted_Ratios(bm, boxLayerInfo, habitatType, guildcase, chrt,  prey, preychrt, step1, habitatType);
							}

							/**/
							if (!(_finite(FunctGroupArray[prey].preyEaten[preychrt][wc_id]))) {

								initval_eaten = FunctGroupArray[prey].preyEaten[preychrt][wc_id];

								fprintf(
										llogfp,
										"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %Le (%e), eatthis: %e (%e), availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e (%e), bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, preychrt, step1,
										FunctGroupArray[prey].groupCode, preychrt, FunctGroupArray[prey].preyEaten[preychrt][wc_id],
										initval_eaten, eatthis, initeatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage],
										pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, initratio, bm->cell_vol,
										SP[prey][bpreychrt][SN_id], SP[prey][bpreychrt][RN_id], SP[prey][bpreychrt][DEN_id]);
								quit(
										"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e, availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e, bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
										bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, preychrt, step1,
										FunctGroupArray[prey].groupCode, preychrt, FunctGroupArray[prey].preyEaten[preychrt][wc_id],
										initval_eaten, eatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage],
										pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, bm->cell_vol,
										SP[prey][bpreychrt][SN_id], SP[prey][bpreychrt][RN_id], SP[prey][bpreychrt][DEN_id]);
							}

							/**/
							if (FunctGroupArray[prey].preyEaten[preychrt][wc_id] > 0) {
								DIET_check[guildcase][prey][wc_id] = 1;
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
	int prey, preyage, chrtstage, preychrt, fleet, bpreychrt;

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

	for (bpreychrt = 0; bpreychrt < bm->K_num_max_cohort * bm->K_num_max_genetypes; bpreychrt++) {
		preychrt = bpreychrt / bm->K_num_max_genetypes;
		for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
			if (FunctGroupArray[prey].speciesParams[flag_id] == TRUE && FunctGroupArray[prey].isVertebrate == TRUE) {
				if (preychrt < FunctGroupArray[prey].speciesParams[age_mat_id])
					preyage = 0;
				else
					preyage = 1;
				if (FunctGroupArray[prey].speciesParams[flag_id] && (bm->pSPFCeat[guildcase][prey][chrtstage][preyage] > 0.0)) {
					if (SP[prey][bpreychrt][SN_id] >= FunctGroupArray[guildcase].speciesParams[KLP_id] * SN) {
						if (SP[prey][bpreychrt][SN_id] <= FunctGroupArray[guildcase].speciesParams[KUP_id] * SN) {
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

							eatthis = step1 * (SP[prey][bpreychrt][SN_id] + SP[prey][bpreychrt][RN_id]) / (bm->cell_vol + small_num);
							catch_available += eatthis;

							if (!(_finite(catch_available))) {

								fprintf(llogfp, "availcatch: %.20e, prey: %s, preychrt: %d, step1: %.20e, bm->cell_vol: %.20e, preySN: %.20e, preyRN: %.20e\n",
										catch_available, FunctGroupArray[prey].groupCode, bpreychrt, step1, bm->cell_vol, SP[prey][bpreychrt][SN_id],
										SP[prey][bpreychrt][RN_id]);
							}
							/**/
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
	double mL, mQ, FSBDR, loadFSB, loadFFDS, SPtoSB, SPtoFDS, SBtoDR, FDStoDR, opt_cond, starving, nat_mort, pred_mort, nums, mStarve;
	int age_mat = (int) (FunctGroupArray[guildcase].speciesParams[age_mat_id]);
	int stock_id;
	int stock_type = (int)(FunctGroupArray[guildcase].speciesParams[stockstruct_type_id]);
	int diff = bm->wcnz - bm->boxes[bm->current_box].nz;
	int relk = bm->current_layer + diff;

	FSBDR = FunctGroupArray[guildcase].speciesParams[FSBDR_id];

	if (chrt < age_mat) {
		mL = FunctGroupArray[guildcase].cohortSpeciesParams[juv_id][mL_id];
		mQ = FunctGroupArray[guildcase].cohortSpeciesParams[juv_id][mQ_id];
	} else {
		mL = FunctGroupArray[guildcase].cohortSpeciesParams[adult_id][mL_id];
		mQ = FunctGroupArray[guildcase].cohortSpeciesParams[adult_id][mQ_id];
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
	nat_mort = (starving + mL + mQ * nums) * nums;

	/* Explicit static predation (due to seabirds and mammals,
	 fishing and large demersal fish) */
	pred_mort = (SPtoSB + SPtoFDS) * bm->cell_vol / Wgt;

	/* Total mortality */
	*mort = nat_mort + pred_mort;

	/* Update the linear mortality, quad mortality and mortality due to explict birds and mammals */
	bm->calcMLinearMort[guildcase][current_id] += (mL * nums);
	bm->calcMQuadMort[guildcase][current_id] += (mQ * nums * nums);
	bm->calcMPredMort[guildcase][current_id] += (pred_mort);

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

	bm->calcTrackedMort[guildcase][chrt][stock_id][ongoingM1_id] += ((nat_mort + pred_mort) * FunctGroupArray[guildcase].speciesParams[Mdt_id]);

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
	double TotSP, E1_sp, E2_sp, E3_sp, E4_sp, avail_BB, KDEP_sp, PB_scale, BB_scale, VGrowth, VGrazelive, FRC_V, Vtotchrt, Vmortality, VreleaseNHchrt,
			VprodDLchrt, VprodDRchrt, biomass_correction;
	int flag_sp, active_sp, predcase_sp, cohort, sp;
	int do_level = 0;
	int habitat;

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

		KDEP_sp = FunctGroupArray[guildcase].speciesParams[KDEP_id];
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
			Calculate_Sediment_Prey_Avail(bm, boxLayerInfo, llogfp, guildcase, KDEP_sp, spPREYinfo, &avail_BB);
		else
			avail_BB = 0.0;

		/* Do fish feeding and mortality processes */
		for (cohort = 0; cohort < FunctGroupArray[guildcase].numCohorts * FunctGroupArray[guildcase].numGeneTypes; cohort++) {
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

				if(bm->track_atomic_ratio == TRUE){
					/* Keep track of P ratio in DR and DL */
					Update_Weighted_Ratios(bm, boxLayerInfo, level_id, RefDetIndex, 0, guildcase, cohort, VprodDRchrt, level_id);
					Update_Weighted_Ratios(bm, boxLayerInfo, level_id, LabDetIndex, 0, guildcase, cohort, VprodDLchrt, level_id);

					/* P release due to respiration and excretion*/
					Calculate_Element_Release(bm, boxLayerInfo, guildcase, VreleaseNHchrt, wc_id, level_id);
				}

				boxLayerInfo->NutsProd[wc_id][NH_id] += VreleaseNHchrt;

				/* Update global fluxes */
				boxLayerInfo->DetritusProdGlobal[level_id][wc_id][DLdet_id] += VprodDLchrt;
				boxLayerInfo->DetritusProdGlobal[level_id][wc_id][DRdet_id] += VprodDRchrt;
				boxLayerInfo->NutsProdGlobal[level_id][wc_id][NH_id] += VreleaseNHchrt;

				/* Update the invertebrate eaten values  - the vertebrates have already been handled in Partition_Grazed_Fish. */
				for (habitat = wc_id; habitat <= epi_id; habitat++) {
					for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
						if (FunctGroupArray[sp].isVertebrate == FALSE) {
							FunctGroupArray[sp].preyEaten[0][habitat] += GRAZEinfo[sp][habitat];
							FunctGroupArray[sp].preyEatenGlobal[0][level_id][habitat] += GRAZEinfo[sp][habitat];

							//fprintf(llogfp,"guildcase %s-%d eating %s habitat: %d preyEaten: %e grazeinfo: %e\n", FunctGroupArray[guildcase].groupCode, cohort, FunctGroupArray[sp].groupCode, habitat, FunctGroupArray[sp].preyEaten[0][habitat], GRAZEinfo[sp][habitat]);

							if(bm->track_atomic_ratio == TRUE && GRAZEinfo[sp][habitat] > 0){
								Update_Weighted_Ratios(bm, boxLayerInfo, level_id, guildcase, cohort, sp, 0, GRAZEinfo[sp][habitat], level_id);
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

		for (cohort = 0; cohort < FunctGroupArray[guildcase].numCohorts * FunctGroupArray[guildcase].numGeneTypes; cohort++) {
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
	int fisheater, catcheater, flagdem, i, sp_feed_while_spawn, sp_spawn_now, spawn_period, spawn_date;
	double C_sp, mum_sp, KL_sp, KU_sp, pR_sp, FDM_sp, FDG_sp, FDL_sp, Weight, FDGDL_sp, Density, Biomass, vl_sp = 1.0, ht_sp = 1.0, preyfish, eatfish, FDGDR_sp, eatBact,
			sp_Growth, Resp, FRC_sp, sp_Mortality, sp_Wastes, Mort_biomass, preycatch, eatcatch, sp_GrazePlant, SPgrazeDR, SPgrazeDL, eatBactBB, eatBactPB,
			sp_mat_pcnt;
	int habitat, preyID, h;
	int overall_checkday = (int) (floor(bm->dayt));
	double dummy = MAXDOUBLE;
	double overwinter_leave = 0.0;
	double overwinter_return = 0.0;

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
		C_sp = FunctGroupArray[guildcase].scaled_C[chrt];
		mum_sp = FunctGroupArray[guildcase].scaled_mum[chrt];
	} else {
		C_sp = (SN + RN) * FunctGroupArray[guildcase].scaled_C[chrt];
		mum_sp = (SN + RN) * FunctGroupArray[guildcase].scaled_mum[chrt];
	}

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

	spawn_date = EMBRYO[guildcase].Spawn_Now[chrt][expect_id];
	spawn_period = (int) (FunctGroupArray[guildcase].speciesParams[spawn_period_id]);

	if((overall_checkday >= spawn_date) && (overall_checkday <= (spawn_date + spawn_period))){
		sp_spawn_now = 1;
	} else {
		sp_spawn_now = 0;
	}

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(llogfp, "Vertebrate_Activities: guildcase = %d, chrt = %d, C_sp = %e, mum_sp = %e, sp_spawn_now = %d, E1_sp = %e, E2_sp = %e, E3_sp = %e, E4_sp = %e, FDG_sp = %e\n",
				guildcase, chrt, C_sp, mum_sp, sp_spawn_now, E1_sp, E2_sp, E3_sp, E4_sp, FDG_sp );
	}

	if (sp_spawn_now)
		sp_mat_pcnt = FunctGroupArray[guildcase].scaled_FSPB[chrt];
	else
		sp_mat_pcnt = 0.0;

	//fprintf(llogfp, "%s-%d sp_mat_pcnt = %e\n", FunctGroupArray[guildcase].groupCode, chrt, sp_mat_pcnt);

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

	/*
	fprintf(llogfp,"Time: %e box%d-%d %s-%d, preyfish: %e eatfish: %e\n",
		bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, preyfish, eatfish);
	*/

	if (fisheater)
		Partition_Grazed_Fish(bm, boxLayerInfo, habitatType, guildcase, chrt, SN, preyfish, eatfish, spSPinfo, llogfp);
	if (catcheater)
		Partition_Grazed_Catch(bm, guildcase, chrt, SN, preycatch, eatcatch, spSPinfo, llogfp);

	eatBactPB = 0;
	eatBactBB = 0.0;

	/* Add labile det */
	eatBactPB += spGRAZEinfo[LabDetIndex][wc_id] * boxLayerInfo->PB_DL / (spPREYinfo[LabDetIndex][wc_id] + small_num);
	eatBactBB += spGRAZEinfo[LabDetIndex][sed_id] * boxLayerInfo->BB_DL / (spPREYinfo[LabDetIndex][sed_id] + small_num);

	/* Add ref det */
	eatBactPB += spGRAZEinfo[RefDetIndex][wc_id] * boxLayerInfo->PB_DR / (spPREYinfo[RefDetIndex][wc_id] + small_num);
	eatBactBB += spGRAZEinfo[RefDetIndex][sed_id] * boxLayerInfo->BB_DR / (spPREYinfo[RefDetIndex][sed_id] + small_num);

	eatBactPB = eatBactPB * PB_scale;
	eatBactBB = eatBactBB * BB_scale;

	SPgrazeDR = 0.0;
	SPgrazeDL = 0.0;

	for (habitat = wc_id; habitat <= epi_id; habitat++) {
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
			for (h = wc_id; h <= epi_id; h++) {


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
	//if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox) && (chrt == 0)) {
		fprintf(llogfp, "%s, sp_GrazeLive: %Le, spGRAZEinfo[DC][sed_id]: %.20e, spGRAZEinfo[DC][wc_id]: %.20e, eatfish: %.20e, eatcatch: %.20e, eatBact: %.20e\n",
				FunctGroupArray[guildcase].groupCode, FunctGroupArray[guildcase].GrazeLive[chrt], spGRAZEinfo[CarrionIndex][sed_id],
				spGRAZEinfo[CarrionIndex][wc_id], eatfish, eatcatch, eatBact);

		/* Print the diagnostic grazing information to the log file */
		Print_Diagnostic_Grazing(bm, llogfp, guildcase, spGRAZEinfo);
	}
	/**/

	*GrazeLive = FunctGroupArray[guildcase].GrazeLive[chrt];
	sp_Growth = E1_sp * (FunctGroupArray[guildcase].GrazeLive[chrt] - sp_GrazePlant) + E2_sp * sp_GrazePlant + E3_sp * SPgrazeDL + E4_sp
			* SPgrazeDR;

	/**
	//if(strcmp(FunctGroupArray[guildcase].groupCode, "FMM") == 0){
	//if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
	if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox) && (chrt == 0)) {
		fprintf(bm->logFile, "%s:%d Vert Activities. GrazeLive = %.20Le, grazePlant = %.20e, grazeDL = %.20e, grazeDR = %.20e\n", FunctGroupArray[guildcase].groupCode,
				chrt, FunctGroupArray[guildcase].GrazeLive[chrt], sp_GrazePlant, SPgrazeDL, SPgrazeDR);
	}
	**/
//	if(strcmp(FunctGroupArray[guildcase].groupCode, "FMM") == 0)
//		abort();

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

	/**
	if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox) && (chrt == 0)) {
		fprintf(llogfp, "Time: %e, %s-%d, Growth: %.20e, Resp: %.20e, Density: %.20e\n", 
			bm->dayt, FunctGroupArray[guildcase].groupCode, chrt, sp_Growth, Resp, Density);
	}
	**/

	assert((_finite(*Growth)));

	Vert_Mortality(bm, guildcase, chrt, SN, Biomass, Density, Weight, &sp_Mortality, &sp_Wastes, llogfp);
	Mort_biomass = sp_Mortality * Weight / bm->cell_vol;

	/**
	if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox)) {
		 fprintf(llogfp,"Time: %e, box%d-%d, %s-%d, sp_mort: %.20e, Mort_biomass = %.20e\n",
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

	/**
	if ((bm->which_check == guildcase) && (bm->current_box == bm->checkbox)) {
		fprintf(llogfp,"Time: %e box%d-%d %s-%d, NUMS: %.20e, Mort: %.20e, sp_Mort: %.20e, leave: %.20e, return: %.20e\n",
			bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guildcase].groupCode, chrt, NUMS, (*Mort), sp_Mortality, overwinter_leave, overwinter_return);
	}
	**/

	*ReleaseNH = Mort_biomass * (1.0 - FDM_sp) + FunctGroupArray[guildcase].GrazeLive[chrt] * (1.0 - E1_sp) * (1.0 - FDG_sp) + sp_GrazePlant
			* (1.0 - E2_sp) * (1.0 - FDG_sp) + SPgrazeDL * (1.0 - E3_sp) * (1.0 - FDGDL_sp) + SPgrazeDR * (1.0 - E4_sp) * (1.0 - FDGDR_sp) + Resp;
	*ProdnDL = (FunctGroupArray[guildcase].GrazeLive[chrt] * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp + SPgrazeDL * (1.0
			- E3_sp) * FDGDL_sp + SPgrazeDR * (1.0 - E4_sp) * FDGDR_sp + Mort_biomass * FDM_sp) * FDL_sp;
	*ProdnDR = (FunctGroupArray[guildcase].GrazeLive[chrt] * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp + SPgrazeDL * (1.0
			- E3_sp) * FDGDL_sp + SPgrazeDR * (1.0 - E4_sp) * FDGDR_sp + Mort_biomass * FDM_sp) * (1.0 - FDL_sp) + sp_Wastes;

	/**/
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
		/* Print the diagnostic grazing information to the log file */
		//Print_Diagnostic_Grazing(bm, llogfp, guildcase, spGRAZEinfo);

	}
	/**/

	if ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)) {
		fprintf(
				llogfp,
				"Vertebrate_Activities outcomes: guildcase = %d, chrt = %d, eatBactPB = %.20e, eatBactBB = %.20e, GrazeLive = %.20e, Growth = %.20e, FRCsp = %.20e, Mort = %.20e, ReleaseNH = %.20e, ProdnDL = %.20e, ProdnDR = %.20e\n",
				guildcase, chrt, eatBactPB, eatBactBB, *GrazeLive, *Growth, *FRCsp, *Mort, *ReleaseNH, *ProdnDL, *ProdnDR);
	}

	return;
}

/**
 * Static Functions.
 *
 */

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
void Partition_Grazed_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double availcatch, double grazedcatch, double ***SP, FILE *llogfp) {
	double ratio, eatthis, step1;
	int prey, preyage, chrtstage, preychrt, fleet, bpreychrt;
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
			for (bpreychrt = 0; bpreychrt < FunctGroupArray[prey].numCohorts * FunctGroupArray[prey].numGeneTypes; bpreychrt++) {
				preychrt = bpreychrt / FunctGroupArray[prey].numGeneTypes;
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
							eatthis = step1 * (SP[prey][bpreychrt][SN_id] + SP[prey][bpreychrt][RN_id]) / (bm->cell_vol + small_num);
							ratio = eatthis / (availcatch + small_num);
							for (fleet = 0; fleet < bm->K_num_fisheries; fleet++) {
								ratioA = bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet] / (step1 + small_num);
								bm->FCcaughttemp[prey][fleet][preychrt] -= grazedcatch * ratio * ratioA * bm->cell_vol / (SP[prey][bpreychrt][SN_id]
										+ SP[prey][bpreychrt][RN_id]);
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

	for (habitat = wc_id; habitat <= epi_id; habitat++) {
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

