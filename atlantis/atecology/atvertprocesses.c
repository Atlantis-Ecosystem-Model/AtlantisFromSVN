/**************************************************************************//**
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

			 24/2/2006 Added code to Update_Aged_Cohorts() and Vertebrate_Reproduction()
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
				  Update_Aged_Cohorts().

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
                Changing the code within and called by BioProcess to use the temporary data
                stores in the EcologyModule instead of Pool and NetFLUX.

            03-02-2009 Bec Gorton
                Added additional debugging messages in Vert_mortality.

			16-08-2009 Bec Gorton
				Changed the Vertebrate_Reproduction function to use the species specific
				value calculated in ParameterQ10 instead of the general temp_influence.

			19/8/2009
				Added minimum size of reproduction for vertebrates

			10-11-2009 Bec Gorton
			Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.

			01-03-2010 Bec Gorton
			Added code for vertebrate larval dispersion.

			04-05-2010 Bec Gorton
			Changed the Vertebrate_Assess_Enviro function to use the new Get_Accumulative_Change_Scale to calculate the habitat
			scaling value for each habitat type. This could potentially change output as more than one scaling event can take
			place at any time.

			10-05-2010 Bec Gorton
			Got rid of the Ecology_Get_Species_LMort function. These calculation are now done in ParameterQ10.

			07-07-2010 Beth Fulton
			In Vertebrate_Reproduction() added mxs so not dividing by maxstick_id so get a double answer not an integer

			26-03-2011 Beth Fulton
			Added species specific starvation coefficients - mStarve

			13-07-2011 Beth Fulton
			Fixed a bug where there was an assignment of a value to current_layer rather than a test against the value of
			current_layer (i.e. used = instead of == on line 2098 in the vertebrate aging stuff)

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
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include "atbiology.h"
#include "atecologyModule.h"
#include "atbiolUtil.h"

/**************************************************************************//**
 *
 *	\brief Vertebrates assessing environment as refuge so can adjust availability
 *	parameters according during feeding.
 *
 *
 *	Pelagic fish, pelagic sharks, pinnipeds, whales and seabirds are assumed
 *	to be habitat independent, whereas some demersal fish and sharks have differing
 *	habitat requirements with maturity state
 *
 *****************************************************************************/
void Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, double **cover_info,
							  double cdepth, FILE *llogfp)
{
	double Kcov_juv = 0, Bcov_juv = 0, Kcov_ad = 0, Bcov_ad = 0, cover = 0;
	//double end_date = 0, BEDmultA = 0, BEDmultB = 0, BEDstart = 0, BEDperiod = 0;
	int sp_likeREEF = 0, sp_likeFLAT = 0, sp_likeCANYON = 0, sp_likeBFS = 0, sp_likeBFD = 0, sp_likeSG = 0,
		sp_likeMA = 0, stage = 0, kij = 0, sp_likeBFF = 0, sp_likeSOFT = 0,
		sp_likeMB = 0;

	int habitat_dependent = 0;

	habitat_dependent = (int)(bm->SP_prms[guildcase][habitat_dependent_id]);
	Kcov_juv = bm->SP_prms[guildcase][Kcov_juv_id];
	Bcov_juv = bm->SP_prms[guildcase][Bcov_juv_id];
	Kcov_ad = bm->SP_prms[guildcase][Kcov_ad_id];
	Bcov_ad = bm->SP_prms[guildcase][Bcov_ad_id];

	if(bm->flaghabdepend && habitat_dependent) {

		/* Determine coastal habitat degradation effects */

		for(kij=0; kij<bm->K_num_bed_types; kij++){
			if( Box_degradedi[boxin] && (cdepth < -250) && bm->flagdegrade){
				BED_scale[kij] = Get_Accumulative_Change_Scale(bm, BEDchange_max_num, BEDchange[kij]);
			}else{
				BED_scale[kij] = 1.0;
			}
		}
		//BED_scale[kij] = Get_Accumulative_Change_Scale(bm, BEDchange_max_num, BEDchange[kij]);

//		for(kij=0; kij<bm->K_num_bed_types; kij++){
//			if( Box_degradedi[boxin] && (cdepth < -250) && bm->flagdegrade && (bm->dayt >= BEDchange[kij][0][start_id]) && (BEDchange[kij][0][start_id] != 0) ){
//				for(i=0; i<BEDchange_max_num; i++){
//					if( bm->dayt >= BEDchange[kij][i][start_id])
//						now_change = i;
//				}
//				end_date = (BEDchange[kij][now_change][start_id] + BEDchange[kij][now_change][period_id]);
//				past_change = now_change - 1;
//				BEDmultA = BEDchange[kij][now_change][mult_id];
//				if(now_change > 0)
//					BEDmultB = BEDchange[kij][past_change][mult_id];
//				else
//					BEDmultB = 1;
//				BEDstart = BEDchange[kij][now_change][start_id];
//				BEDperiod = BEDchange[kij][now_change][period_id] + small_num;
//
//				if( end_date < bm->dayt ){
//					/* Change over */
//					BED_scale[kij] = BEDmultA;
//				} else {
//					/* Change still underway - calculate scaling based on time elapsed
//					since change started */
//					if( BEDmultA >= BEDmultB ){
//						BED_scale[kij] = BEDmultB + (BEDmultA - BEDmultB) * (bm->dayt - BEDstart) / BEDperiod;
//					} else {
//						BED_scale[kij] = BEDmultB - (BEDmultB - BEDmultA) * (bm->dayt - BEDstart) / BEDperiod;
//					}
//				}
//			} else {
//				BED_scale[kij] = 1.0;
//			}
//			fprintf(llogfp, "guildcase = %d, boxin = %d, BED_scale[kij] = %e\n", guildcase, boxin, BED_scale[kij]);
//		}
//

		for(stage=0; stage<2; stage++){

			/* Habitat preferences */
			sp_likeREEF = bm->HABITATlike[guildcase][stage][REEFcover_id];
			sp_likeFLAT = bm->HABITATlike[guildcase][stage][FLATcover_id];
			sp_likeSOFT = bm->HABITATlike[guildcase][stage][SOFTcover_id];
			sp_likeCANYON = bm->HABITATlike[guildcase][stage][CANYONcover_id];
			sp_likeBFS = bm->HABITATlike[guildcase][stage][BFScover_id];
			sp_likeBFF = bm->HABITATlike[guildcase][stage][BFFcover_id];
			sp_likeBFD = bm->HABITATlike[guildcase][stage][BFDcover_id];
			sp_likeSG = bm->HABITATlike[guildcase][stage][SGcover_id];
			sp_likeMA = bm->HABITATlike[guildcase][stage][MAcover_id];
			sp_likeMB = bm->HABITATlike[guildcase][stage][MBcover_id];

			/* For those groups which are habitat dependent, the habitat level is the sum
			of the habitats, but if canyon loving than cover effectiveness is enhanced the
			more canyons there are */
			cover = 0.0;
			if(sp_likeBFF)
				cover += cover_info[BFFcover_id][boxin];
			if(sp_likeBFS)
				cover += cover_info[BFScover_id][boxin];
			if(sp_likeBFD)
				cover += cover_info[BFDcover_id][boxin];
			if(sp_likeSG)
				cover += cover_info[SGcover_id][boxin];
			if(sp_likeMA)
				cover += cover_info[MAcover_id][boxin];
			if(sp_likeMB)
				cover += cover_info[MBcover_id][boxin];
			if(sp_likeREEF)
				cover += cover_info[REEFcover_id][boxin] * BED_scale[reef_id];
			if(sp_likeFLAT)
				cover += cover_info[FLATcover_id][boxin] * BED_scale[flat_id];
			if(sp_likeSOFT)
				cover += cover_info[SOFTcover_id][boxin] * BED_scale[soft_id];
			if(sp_likeCANYON)
				cover *= (1.0 + cover_info[CANYONcover_id][boxin]);

			if(stage)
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

/**************************************************************************//**
 * \brief Determine handling and search times for fish feeding
 *
 *****************************************************************************/
void Determine_Fish_Feeding_Prms(MSEBoxModel *bm, int guildcase, double SN, double RN, double *vl, double *ht)
{
	double Relative_reserve = 0, wgteffect = 0, vla = 0, vlb = 0, hta = 0, htb = 0;
	double numsec = 86400.0;		/* number of seconds a day */

	vla = bm->SP_prms[guildcase][vla_id];
	vlb = bm->SP_prms[guildcase][vlb_id];
	hta = bm->SP_prms[guildcase][hta_id];
	htb = bm->SP_prms[guildcase][htb_id];

	/* Condition of fish/vertebrate and its effect on ability to handle and find food */
	Relative_reserve = RN / (X_RS * SN);
	wgteffect = 1.0;
	if(Relative_reserve < Kthresh1)
		wgteffect = KHTD;
	if(Relative_reserve < Kthresh2)
		wgteffect = KHTI;

	/* Search volume - convert N to C here so can use existing parameter values */
	*vl = vla * pow(SN*bm->X_CN,vlb) / numsec;

	/* Handling time - convert N to C here so can use existing parameter values */
	*ht = wgteffect * hta * pow(SN*bm->X_CN, -htb) * numsec;

	return;

}

/**************************************************************************//**
 *	\brief Calculate amount of available forage from vertebrate prey
 *
 *****************************************************************************/
void Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SN,
				double *availfish, double ***SP)
{
	double eatthis = 0, step1 = 0, initavailfish = 0, initstep1 = 0, fish_available = 0, pHscalar = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, maxstock_id = 0, prey_stock_type = 0,
		preystock = 0, diff = 0, relk = 0, pHsensitive_sp = 0;

	 if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "Avail_Fish parameters: guildcase = %d, chrt = %d, SN = %.20e, KUP_id = %e, KLP_id = %e\n",
			guildcase, chrt, SN , bm->SP_prms[guildcase][KUP_id], bm->SP_prms[guildcase][KLP_id]);
	}

	boxin = bm->current_box;

	fish_available = 0.0;
	step1 = 0;

	if(guildcase < bm->K_num_vert_sp){
		if(chrt < bm->SP_prms[guildcase][age_mat_id])
			chrtstage = 0;
		else
			chrtstage = 1;
	} else
		chrtstage = chrt;

	for(preychrt=0; preychrt<bm->K_num_cohorts; preychrt++){
		for(prey=0; prey<bm->K_num_vert_sp; prey++){
			if(SP[prey][preychrt][DEN_id] > 0){
				if(preychrt < bm->SP_prms[prey][age_mat_id])
					preyage = 0;
				else
					preyage = 1;

				pHsensitive_sp = (int) (bm->SP_prms[prey][flagsensitive_id]);
				if(pHsensitive_sp){
					pHscalar = FunctGroupArray[prey].pHCorr;   // Positive as assume availability being higher as pH drops
				} else {
					pHscalar = 1.0;
				}

				maxstock_id = (int)(bm->SP_prms[prey][numstock_id]);
				prey_stock_type = (int)(bm->SP_prms[prey][stockstruct_type_id]);
				diff = bm->wcnz - bm->boxes[bm->current_box].nz;
				relk = bm->current_layer + diff;
				switch(prey_stock_type){
				case horiz_only:
					preystock = bm->stock_struct[bm->current_box][prey] - 1;
					break;
				case vert_only:
					preystock = bm->v_stock_struct[relk][prey] - 1;
					break;
				case mixed_stock:
					preystock = (bm->stock_struct[bm->current_box][prey] - 1) +
						(bm->v_stock_struct[relk][prey] - 1) * ((int)(bm->SP_prms[prey][hstockstruct_id]));
					break;
				default:
					quit("No such stock structure case (%d) defined. Recode\n", prey_stock_type);
					break;
				}

				/* Check to see if the prey will fit inside the mouth of the predator */
				if(bm->SP_prms[prey][flag_id] && (SP[prey][preychrt][DEN_id] > 0) && (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0)){
					if(SP[prey][preychrt][SN_id] >= bm->SP_prms[guildcase][KLP_id]*SN){
						if(SP[prey][preychrt][SN_id] <= bm->SP_prms[guildcase][KUP_id]*SN){

							initavailfish = (fish_available);

							step1 = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage] * bm->refuge_status[prey][boxin][preyage] * pHscalar;
							if(step1 > 1.0)
								step1 = 1.0;

							initstep1 = step1;

							/**
							if(_isnan(step1)){
								fprintf(llogfp, "pred: %s, availfish: %e, chrtstage: %d, prey: %s, preychrt: %d, step1: %e, p_SP: %e, pSTOCK[%s][%d][%d]: %e, refuge_status: %e, KLP: %e, KUP: %e\n",
									bm->spNAME[guildcase], fish_available, chrtstage, bm->spNAME[prey], preychrt, step1, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], bm->spNAME[prey], preystock, preyage, pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], bm->SP_prms[guildcase][KLP_id], bm->SP_prms[guildcase][KUP_id]);
								fprintf(llogfp,"preySN: %e, predSN: %e, KLPpredSC: %e, KUPpredSN: %e\n",
									SP[prey][preychrt][SN_id], SN, bm->SP_prms[guildcase][KLP_id]*SN, bm->SP_prms[guildcase][KUP_id]*SN);
							}
							**/

							/* The amount of fish available - this value is a biomass value */
							eatthis =  step1 * ((SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small_num));
							fish_available += eatthis;

							/**/
							assert((_finite(fish_available)));

							if(!(_finite(fish_available)) || ((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop))){
								fprintf(llogfp,"pred: %s, availfish: %e (%e), chrtstage: %d, prey: %s, preychrt: %d, bm->cell_vol: %e, preySN: %e, preyRN: %e, preyDEN: %e, preyBiom: %e\n",
									bm->spNAME[guildcase], fish_available, initavailfish, chrtstage, bm->spNAME[prey], preychrt, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id], ((SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small_num)));
								fprintf(llogfp,"(%s-%d vs %s-%d) bm->pSPVERTeat[%d][%d][%d][%d]: %e, eatthis: %e, step1: %e (%e), pSTOCK[%d][%d][%d]: %e, refuge_status[%d][%d][%d]: %e\n",
									bm->spNAME[guildcase], chrt, bm->spNAME[prey], preychrt, guildcase, prey, chrtstage, preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], eatthis, step1, initstep1, prey, preystock, preyage, pSTOCK[prey][preystock][preyage], prey, boxin, preyage, bm->refuge_status[prey][boxin][preyage]);
							}
							/**/
						}
					}
				}
			}
		}
	}

	(*availfish) = fish_available;

    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "Avail_Fish outcomes: guildcase = %d, chrt = %d, fish_available = %.20e\n",
			guildcase, chrt, fish_available );
	}

	return;

}


/**************************************************************************//**
 *	\brief Partition the total grazing of vertebrates amongst the prey cohorts
 *
 *****************************************************************************/
void Partition_grazed_fish(MSEBoxModel *bm, int guildcase, int chrt, double SN,
						   double availfish, double grazedfish, double ***SP, FILE *llogfp)
{
	double ratio = 0, eatthis = 0, step1 = 0, initval_eaten = 0, initratio = 0, initeatthis = 0, pHscalar = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, maxstock_id = 0, prey_stock_type = 0,
		preystock = 0, diff = 0, relk = 0, pHsensitive_sp = 0;

	 if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		 fprintf(llogfp, "Partition_Grazed_Fish parameters: guildcase = %d, chrt = %d, SN = %.10e, availfish = %.10e, grazedfish = %.10e\n",  guildcase, chrt, SN, availfish, grazedfish);
	 }
	// If something has gone wrong with the grazing term don't go any further here
	if(grazedfish < 0)
		return;

	boxin = bm->current_box;

	if(guildcase < bm->K_num_vert_sp){
		if(chrt < bm->SP_prms[guildcase][age_mat_id])
			chrtstage = 0;
		else
			chrtstage = 1;
	} else
		chrtstage = chrt;

	for(preychrt=0; preychrt<bm->K_num_cohorts; preychrt++){
		for(prey=0; prey<bm->K_num_vert_sp; prey++){
			if(preychrt < bm->SP_prms[prey][age_mat_id])
				preyage = 0;
			else
				preyage = 1;

			pHsensitive_sp = (int) (bm->SP_prms[prey][flagfecundsensitive_id]);
			if(pHsensitive_sp){
				// Inverse as assume declines as pH drops but that pHCorr will
				// be higher for vertebrates as their availability to predators
				// will be higher
				pHscalar = (1.0 / FunctGroupArray[prey].pHCorr);
			} else {
				pHscalar = 1.0;
			}

			maxstock_id = (int)(bm->SP_prms[prey][numstock_id]);
			prey_stock_type = (int)(bm->SP_prms[prey][stockstruct_type_id]);
			diff = bm->wcnz - bm->boxes[bm->current_box].nz;
			relk = bm->current_layer + diff;
			switch(prey_stock_type){
			case horiz_only:
				preystock = bm->stock_struct[bm->current_box][prey] - 1;
				break;
			case vert_only:
				preystock = bm->v_stock_struct[relk][prey] - 1;
				break;
			case mixed_stock:
				preystock = (bm->stock_struct[bm->current_box][prey] - 1) +
					(bm->v_stock_struct[relk][prey] - 1) * ((int)(bm->SP_prms[prey][hstockstruct_id]));
				break;
			default:
				quit("No such stock structure case (%d) defined. Recode\n", prey_stock_type);
				break;
			}

			if(bm->SP_prms[prey][flag_id] && (SP[prey][preychrt][DEN_id] > 0.0) && (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0)){
				if(SP[prey][preychrt][SN_id] >= bm->SP_prms[guildcase][KLP_id]*SN){
					if(SP[prey][preychrt][SN_id] <= bm->SP_prms[guildcase][KUP_id]*SN){

						initval_eaten = bm->VERT_PREYeaten[prey][preychrt];
						step1 = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage] * bm->refuge_status[prey][boxin][preyage] * pHscalar;

						if((!bm->flagasta) && (step1 > 1.0))
							step1 = 1.0;

						eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small_num);

						if(!(_finite(eatthis))){
							printf("Time: %e, box-%d-%d %s-%d eating %e %s-%d (pEAT: %e, pSTOCK: %e, refuge_status: %e, sn: %e, rn: %e, den: %e, vol: %e, small_num: %e\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrtstage, eatthis, bm->spNAME[prey], preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id], bm->cell_vol, small_num);
						}
						assert((_finite(eatthis)));

						initeatthis = eatthis;

						ratio = eatthis / (availfish + small_num);

						initratio = ratio;

						/* Calculate the number eaten */
						step1 = grazedfish * ratio * bm->cell_vol / (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id] + small_num);

						bm->VERT_PREYeaten[prey][preychrt] += step1;
						bm->calcMnumPerPred[prey][guildcase][current_id] += step1;
						bm->calcTrackedMort[prey][preychrt][preystock][ongoingM2_id] += (step1 * bm->SP_prms[prey][Mdt_id]);
						bm->calcTrackedPredMort[prey][preychrt][preystock][guildcase][ongoing_id] += (step1 * bm->SP_prms[prey][Mdt_id]);

						/**/
						if(!(_finite(bm->VERT_PREYeaten[prey][preychrt]))){
							fprintf(llogfp,"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e (%e), availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e (%e), bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrt, preychrt, step1, bm->spNAME[prey], preychrt,
								bm->VERT_PREYeaten[prey][preychrt], initval_eaten, eatthis, initeatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, initratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
							quit("t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e, availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e, bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrt, preychrt, step1, bm->spNAME[prey], preychrt,
								bm->VERT_PREYeaten[prey][preychrt], initval_eaten, eatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
						}

						/*
						if((prey == REP_id) && (preychrt == 9) && (step1 > 0)){
								fprintf(llogfp,"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e (%e), availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e (%e), bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrt, preychrt, step1, bm->spNAME[prey], preychrt,
								bm->VERT_PREYeaten[prey][preychrt], initval_eaten, eatthis, initeatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, initratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
						}
						*/

						/**/
						if(bm->VERT_PREYeaten[prey][preychrt] > 0){
							DIET_check[guildcase][prey] = 1;
						}
					}
				}
			}
		}
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Calculate amount of available catch from vertebrate prey
 *
 *****************************************************************************/
void Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double *availcatch, double ***SP, FILE *llogfp)
{
	double eatthis = 0, step1 = 0, catch_available = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, fleet = 0;

    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
        fprintf(llogfp, "Avail_Catch parameters: guildcase = %d, chrt = %d, SN = %.10e\n",
            guildcase, chrt, SN);
    }

	boxin = bm->current_box;

	catch_available = 0.0;

	if(guildcase < bm->K_num_vert_sp){
		if(chrt < bm->SP_prms[guildcase][age_mat_id])
			chrtstage = 0;
		else
			chrtstage = 1;
	} else
		chrtstage = chrt;

	for(preychrt=0; preychrt<bm->K_num_cohorts; preychrt++){
		for(prey=0; prey<bm->K_num_vert_sp; prey++){
			if(preychrt < bm->SP_prms[prey][age_mat_id])
				preyage = 0;
			else
				preyage = 1;
			if(bm->SP_prms[prey][flag_id] && (bm->pSPFCeat[guildcase][prey][chrtstage][preyage] > 0.0)){
				if(SP[prey][preychrt][SN_id] >= bm->SP_prms[guildcase][KLP_id]*SN){
					if(SP[prey][preychrt][SN_id] <= bm->SP_prms[guildcase][KUP_id]*SN){
						step1 = 0;
						for(fleet=0; fleet < bm->K_num_fisheries; fleet++){
							step1 += bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet];

							/*
							if((_isnan(step1))){
								fprintf(llogfp,"step1: %e, FCcaughttemp[%s][%s][%d]: %e, pFLEET[%s][%s]: %e\n",
									step1, bm->spNAME[prey], bm->fisheryNAME[fleet], preychrt, bm->FCcaughttemp[prey][fleet][preychrt], bm->spNAME[guildcase], bm->fisheryNAME[fleet], bm->pFLEET[guildcase][fleet]);
							}
							*/
						}

						eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) / (bm->cell_vol + small_num);
						catch_available += eatthis;

						if(!(_finite(*availcatch))){

							fprintf(llogfp,"availcatch: %e, prey: %s, preychrt: %d, step1: %e, bm->cell_vol: %e, preySN: %e, preyRN: %e\n",
								*availcatch, bm->spNAME[prey], preychrt, step1, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id]);
						}
						/**/
					}
				}
			}
		}
	}

	(*availcatch) = catch_available;

    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
        fprintf(llogfp, "Avail_Catch outcomes: guildcase = %d, chrt = %d,  catch_available = %.20e\n",
            guildcase, chrt, catch_available);
    }

	return;

}


/**************************************************************************//**
 *	\brief Partition the total grazing of vertebrates on catch amongst the
 *	species caughttemp
 *
 *****************************************************************************/
void Partition_grazed_catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double availcatch,
						   double grazedcatch, double ***SP, FILE *llogfp)
{
	double ratio = 0, eatthis = 0, step1 = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, fleet = 0;

	// If something has gone wrong with the grazing term don't go any further here
	if(grazedcatch < 0)
		return;

	boxin = bm->current_box;

	if(guildcase < bm->K_num_vert_sp){
		if(chrt < bm->SP_prms[guildcase][age_mat_id])
			chrtstage = 0;
		else
			chrtstage = 1;
	} else
		chrtstage = chrt;

	for(prey=0; prey<bm->K_num_vert_sp; prey++){
		for(preychrt=0; preychrt<bm->K_num_cohorts; preychrt++){
			if(preychrt < bm->SP_prms[prey][age_mat_id])
				preyage = 0;
			else
				preyage = 1;
			if(bm->SP_prms[prey][flag_id] && (bm->pSPFCeat[guildcase][prey][chrtstage][preyage] > 0.0)){
				if(SP[prey][preychrt][SN_id] >= bm->SP_prms[guildcase][KLP_id]*SN){
					if(SP[prey][preychrt][SN_id] <= bm->SP_prms[guildcase][KUP_id]*SN){
						step1 = 0;
						for(fleet=0; fleet<bm->K_num_fisheries; fleet++){
							step1 += bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet];
						}
						eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) / (bm->cell_vol + small_num);
						ratio = eatthis / (availcatch + small_num);
						for(fleet=0; fleet<bm->K_num_fisheries; fleet++){
							ratioA[fleet] = bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet] / (step1 + small_num);
							bm->FCcaughttemp[prey][fleet][preychrt] -= grazedcatch * ratio * ratioA[fleet]
								* bm->cell_vol / (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]);
							if(bm->FCcaughttemp[prey][fleet][preychrt] < 0.0)
								bm->FCcaughttemp[prey][fleet][preychrt] = 0.0;
						}
					}
				}
			}
		}
	}

	return;
}

/**************************************************************************//**
 * \brief Respiration (basal) for vertebrates
 *
 *****************************************************************************/
void Fish_respiration(MSEBoxModel *bm, int guildcase, double SN, double RN, double Dens, double *respire)
{
	double restresp = 0, KA = 0, KB = 0, KST = 0, relres = 0, Ktmp = 0;

	KA = bm->SP_prms[guildcase][KA_id];
	KB = bm->SP_prms[guildcase][KB_id];
	KST = bm->SP_prms[guildcase][KST_id];
	Ktmp = bm->SP_prms[guildcase][Ktmp_id];

/* Calculate relative reserves */
	relres = RN / (X_RS * SN);

/* Calculate rest respiration */
	restresp = exp(Ktmp * H2Otemp) * KA * pow((SN+RN)*bm->X_CN,KB) / 86400.0;
	if(relres < Kthresh2 )
		restresp = KST * restresp;

/* Individual rate now taken to level of the population as doing growth at population level */
	*respire = restresp * Dens;

	return;

}

/**************************************************************************//**
 *	\brief Partition vertebrate weight between reserve and structural pools
 *
 *	Calculates fraction of net weight change to be assigned to structural
 *	weight change. The larger pR_SP the more fish "concentrates" on
 *	replenishing reserves rather than structural growth when underweight.
 *
 *****************************************************************************/
void Partition_wgt(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp)
{
	double temp0 = 0, temp1 = 0, temp2 = 0;

	temp0 = RN / (X_RS * SN);
	temp1 = (1.0 / X_RS) + pR_SP*(temp0 - 1.0);
	if( temp1 < 0.0 )
		temp1 = 0.0;
	temp2 = (1.0 / X_RS) + RN / (X_RS*SN);
	*FRC_sp = temp1 / temp2;
	if( *FRC_sp < 0.0 )
		*FRC_sp = 0.0;
	if( *FRC_sp > 1.0 )
		*FRC_sp = 1.0;

	//if(sp == WHT_id)
	//	fprintf(llogfp,"SN: %e, RN: %e, pR_SP: %e, X_RS: %e, temp0: %e, temp1: %e, temp2: %e, FRC_sp: %e\n",
	//		SN, RN, pR_SP, X_RS, temp0, temp1, temp2, *FRC_sp);


	return;
}

/**************************************************************************//**
 *	\brief Natural and implicit predation mortality for vertebrates
 *
 *****************************************************************************/
void Vert_mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens,
					double Wgt, double *mort, double *waste, FILE *llogfp)
{
	double mL = 0, mQ = 0, FSBDR = 0, loadFSB = 0, loadFFDS = 0, SPtoSB = 0, SPtoFDS = 0, SBtoDR = 0, FDStoDR = 0,
		opt_cond = 0, starving = 0, nat_mort = 0, pred_mort = 0, nums = 0, mStarve = 0;
	int stock_id = 0;
	int age_mat = (int)(bm->SP_prms[guildcase][age_mat_id]);
	int stock_type = (int)(bm->SP_prms[guildcase][stockstruct_type_id]);
	int diff = bm->wcnz - bm->boxes[bm->current_box].nz;
	int relk = bm->current_layer + diff;

	FSBDR = bm->SP_prms[guildcase][FSBDR_id];

	if(chrt < age_mat){
		mL = bm->SP_prms[guildcase][jmL_id];
		mQ = bm->SP_prms[guildcase][jmQ_id];
	} else {
		mL = bm->SP_prms[guildcase][mL_id];
		mQ = bm->SP_prms[guildcase][mQ_id];
	}
	mStarve = bm->SP_prms[guildcase][mStarve_id];

	/* Pressures due to fish and seabirds not represented explicitly in the model*/
	loadFSB = bm->HowFar * (bm->mS[guildcase][bm->NextQofY][0] - bm->mS[guildcase][bm->QofY][0])
		+ bm->mS[guildcase][bm->QofY][0];
	loadFFDS = bm->HowFar * (bm->mS[guildcase][bm->NextQofY][1] - bm->mS[guildcase][bm->QofY][1])
		+ bm->mS[guildcase][bm->QofY][1];


	loadFSB = loadFSB / 86400.0;
	loadFFDS = loadFFDS / 86400.0;

	/* Fluxes to implicit birds, mammals */
	SPtoSB = loadFSB * Biom;
	SPtoFDS = loadFFDS * Biom;

	/* Returns from predators to detritus through sloppy eating, and other waste */
	SBtoDR = FSBDR * SPtoSB;
	FDStoDR = FFDDR * SPtoFDS;

	*waste = SBtoDR + FDStoDR;

	/* Natural mortality (disease, starvation, implicit predation) */
	opt_cond = (1.0+X_RS) * SN;

	if(mStarve > 0){
		starving = mStarve * (Kthreshm * opt_cond - Wgt) / opt_cond;
	}else{
		starving = 0;
	}

	if(starving <= 0.0)
		starving = 0.0;
	else{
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
			(bm->v_stock_struct[relk][guildcase] - 1) * ((int)(bm->SP_prms[guildcase][hstockstruct_id]));
		break;
	default:
		quit("No such stock structure case (%d) defined. Recode\n", stock_type);
		break;
	}

	bm->calcTrackedMort[guildcase][chrt][stock_id][ongoingM1_id] += ((nat_mort + pred_mort) * bm->SP_prms[guildcase][Mdt_id]);

	/**
	if((bm->dayt > bm->checkstart) && ((guildcase == FMM_id) || (guildcase == FMN_id)) && bm->newweek){
		fprintf(llogfp, "time: %e, sp: %d, nat_mort (st: %e, mL: %e, mQ: %e): %e, pred_mort: %e\n",
			bm->dayt, guildcase, starving* nums, mL*nums, mQ*nums*nums, nat_mort, pred_mort);
	}
	**/

	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "Vert_Mortality outcomes: guildcase = %d, chrt = %d, age_mat = %d, mL = %e, mQ = %e, pred_mort = %e, nat_mort = %e, mortality = %e, SBtoDR = %.20e, FDStoDR = %.20e, waste = %.20e\n",
			guildcase,
			chrt,
			age_mat,
			mL,
			mQ,
			pred_mort,
			nat_mort,
			*mort,
			SBtoDR,
			FDStoDR,
			*waste);
	}

	return;

}

/**************************************************************************//**
 *	\brief Top level handling of vertebrates - putting all repetitive calls and
 *assignments here instead of WaterColumnBox and EpibenthicBox()
 *
 *****************************************************************************/
void Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id,
						  double PB_DL, double PB_DR, double BB_DL, double BB_DR,
						  double sDLscale, double sDRscale, double sDCscale,
						  double BO, double BD, double BC, double MBsed,
						  double DLsed, double DRsed, double DCsed, double *totSP,
						  double *spPREYinfo, double *spGRAZEinfo, double ***spSPinfo)
{
	double TotSP = 0, E1_sp = 0, E2_sp = 0, E3_sp = 0, E4_sp = 0, avail_BB = 0, KDEP_sp = 0, PB_scale = 0, BB_scale = 0,
		VGrowth = 0, VGrazelive = 0, FRC_V = 0, Vtotchrt = 0, Vmortality = 0, VreleaseNHchrt = 0, VprodDLchrt = 0,
		VprodDRchrt = 0, biomass_correction = 0;
	int flag_sp = 0, active_sp = 0, predcase_sp = 0, cohort = 0, sp = 0, prey = 0;
	int do_level = 0;
	int	ncohorts = bm->K_num_cohorts;

	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
		fprintf(llogfp, "Do_Vertebrate_Living parameters: guildcase = %d, level_id = %d, PB_DL = %.10e, PB_DR = %.10e, BB_DL = %.10e, BB_DR = %.10e, DLsed = %.10e, DRsed = %.10e, DCsed = %.10e\n",
		guildcase, level_id, PB_DL, PB_DR, BB_DL, BB_DR, DLsed, DRsed, DCsed);
	}

	if(level_id == epi_id) do_level = 1;
	else if((bm->current_layer != 0) || waterboundary) do_level = 1;

	flag_sp = (int)(bm->SP_prms[guildcase][flag_id]);
	active_sp = (int)(bm->SP_prms[guildcase][active_id]);
	predcase_sp = (int)(bm->SP_prms[guildcase][predcase_id]);

	TotSP = 0.0;

	if(flag_sp && active_sp && do_level){
		/* Initialise cumulative quantities */

		E1_sp = bm->SP_prms[guildcase][E1_id];
		E2_sp = bm->SP_prms[guildcase][E2_id];
		E3_sp = bm->SP_prms[guildcase][E3_id];
		E4_sp = bm->SP_prms[guildcase][E4_id];

		KDEP_sp = bm->SP_prms[guildcase][KDEP_id];
		PB_scale = bm->SP_prms[guildcase][PBscale_id];
		BB_scale = bm->SP_prms[guildcase][BBscale_id];

		/* Diagnostic information storage */
		bm->DebugInfo[guildcase][level_id][DiagnostNH_id] = 0.0;
		bm->DebugInfo[guildcase][level_id][DiagnostDL_id] = 0.0;
		bm->DebugInfo[guildcase][level_id][DiagnostDR_id] = 0.0;
		bm->DebugInfo[guildcase][level_id][DiagnostDLsed_id] = 0.0;
		bm->DebugInfo[guildcase][level_id][DiagnostDRsed_id] = 0.0;

		/* If in epibenthic layer find availability of benthic groups in sediment */
		if(level_id != wc_id)
			Prey_Avail(bm, llogfp, guildcase, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_sp, sDLscale,
				sDRscale, sDCscale, spPREYinfo, &avail_BB);
		else
			avail_BB = 0.0;

		/* Do fish feeding and mortality processes */
		for(cohort=0; cohort<ncohorts; cohort++) {
			if( (spSPinfo[guildcase][cohort][SN_id] > bm->min_pool) && (spSPinfo[guildcase][cohort][DEN_id] > bm->min_dens) ) {

				// Get avgTcorr
				if(bm->flag_avgTcorr_output)
					TrackTcorr(bm, llogfp, guildcase);

				/* Note that only non-vertebrate prey read in here, vertebrate prey
				dealt with directly in the Vertebrate_Activities() subroutine */

				Vertebrate_Activities(bm, llogfp, guildcase, spSPinfo[guildcase][cohort][SN_id],
					spSPinfo[guildcase][cohort][RN_id],	spSPinfo[guildcase][cohort][DEN_id],
					predcase_sp, cohort, E1_sp, E2_sp, E3_sp, E4_sp, KDEP_sp, PB_scale, avail_BB * BB_scale,
					PB_DL, PB_DR, BB_DL, BB_DR, spPREYinfo, spGRAZEinfo, spSPinfo, &VGrowth, &VGrazelive,
					&FRC_V, &Vtotchrt, &Vmortality, &VreleaseNHchrt, &VprodDLchrt, &VprodDRchrt);

				FunctGroupArray[guildcase].processProps[cohort].GrazeLive = VGrazelive;
				FunctGroupArray[guildcase].processProps[cohort].grow[SN_id] = FRC_V * VGrowth;
				FunctGroupArray[guildcase].processProps[cohort].grow[RN_id] = VGrowth - FRC_V * VGrowth;
				FunctGroupArray[guildcase].processProps[cohort].dead += Vmortality;
				TotSP += Vtotchrt;

				/**
				//if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
				if(guildcase == FPL_id) {
					fprintf(llogfp, "Time: %e, box%d-%d, guildcase = %d, cohort = %d, Vmortality: %e, dead: %e, GrazeLive: %e, growSN: %e (FRC_V:%e, VGrowth: %e)\n",
					bm->dayt, bm->current_box, bm->current_layer, guildcase, cohort, Vmortality, FunctGroupArray[guildcase].processProps[cohort].dead, VGrazelive, FunctGroupArray[guildcase].processProps[cohort].grow[SN_id], FRC_V, VGrowth);
				}
				**/

				bm->DetritusProd[wc_id][DLdet_id] += VprodDLchrt;
				bm->DetritusProd[wc_id][DRdet_id] += VprodDRchrt;
				bm->NutsProd[wc_id][NH_id] += VreleaseNHchrt;

				/* Update global fluxes */
				bm->DetritusProdGlobal[level_id][wc_id][DLdet_id] += VprodDLchrt;
				bm->DetritusProdGlobal[level_id][wc_id][DRdet_id] += VprodDRchrt;
				bm->NutsProdGlobal[level_id][wc_id][NH_id] += VreleaseNHchrt;


				/* Update the invertebrate eaten values  - the vertebrates have already been handled in Partition_grazed_fish. */
				for(sp=0; sp<nprey_id; sp++){
					bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
					bm->INVERT_PREYeatenGlobal[level_id][sp] += GRAZEinfo[sp];

					if(sp<availfish_id){
						prey = spPREYid[sp];
						switch(level_id) {
							case WC:
								biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[WC];
								break;
							case SED:
								/* shouldn't get into here */
								 break;
							case EPIFAUNA:
								biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[EPIFAUNA];
								break;
						}

						bm->calcMnumPerPred[prey][guildcase][current_id] += (GRAZEinfo[sp] * biomass_correction);
						bm->calcTrackedMort[prey][0][0][ongoingM2_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);
						bm->calcTrackedPredMort[prey][0][0][guildcase][ongoing_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);

					}

					/**
					if(prey == CEPguild_id){
						fprintf(llogfp,"Time: %e, it_count: %d, calcM-%s-pred%s: %e, GRAZEinfo: %e bm->INVERT_PREYeaten: %e bm->INVERT_PREYeatenGlobal: %e (sp: %d, availfish: %d)\n",
							bm->dayt, it_count, bm->spNAME[prey], bm->spNAME[guildcase], bm->calcMnumPerPred[prey][guildcase][current_id], GRAZEinfo[sp], bm->INVERT_PREYeaten[sp], bm->INVERT_PREYeatenGlobal[level_id][sp], sp, availfish_id);
					}
					**/

				}
				//printf("GRAZEinfo[PBinv_id] = %.10e\n", GRAZEinfo[PBinv_id]);
				//printf("bm->INVERT_PREYeaten[PBinv_id] = %.10e\n", bm->INVERT_PREYeaten[PBinv_id]);

				/* Diagnostic information storage */
				bm->DebugInfo[guildcase][level_id][DiagnostNH_id] += VreleaseNHchrt;
				bm->DebugInfo[guildcase][level_id][DiagnostDL_id] += VprodDLchrt - spGRAZEinfo[DLinv_id];
				bm->DebugInfo[guildcase][level_id][DiagnostDR_id] += VprodDRchrt - spGRAZEinfo[DRinv_id];
				bm->DebugInfo[guildcase][level_id][DiagnostDLsed_id] += - spGRAZEinfo[DLsedinv_id];
				bm->DebugInfo[guildcase][level_id][DiagnostDRsed_id] += - spGRAZEinfo[DRsedinv_id];
			} else {
				FunctGroupArray[guildcase].processProps[cohort].grow[SN_id] = 0.0;
				FunctGroupArray[guildcase].processProps[cohort].grow[RN_id] = 0.0;
				FunctGroupArray[guildcase].processProps[cohort].dead += 0.0;
				FunctGroupArray[guildcase].processProps[cohort].GrazeLive = 0.0;
			}
		}
	} else {
		TotSP = 0.0;

		for(cohort=0; cohort<ncohorts; cohort++) {
			FunctGroupArray[guildcase].processProps[cohort].grow[SN_id] = 0.0;
			FunctGroupArray[guildcase].processProps[cohort].grow[RN_id] = 0.0;
			FunctGroupArray[guildcase].processProps[cohort].dead += 0.0;
			FunctGroupArray[guildcase].processProps[cohort].GrazeLive = 0.0;

			if(flag_sp)
				TotSP += (spSPinfo[guildcase][cohort][SN_id]+spSPinfo[guildcase][cohort][RN_id]) *
					spSPinfo[guildcase][cohort][DEN_id] / bm->cell_vol;
		}
	}
    if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "Do_Vertebrate_Living %d\n", guildcase);
        printEatDiagnostics(bm, logfp, guildcase, level_id, 2);
        printEatDiagnostics(bm, logfp, guildcase, level_id, 1);
    }
	totSP[guildcase] = TotSP * bm->X_CN * mg_2_tonne;

	return;

}

/**************************************************************************//**
 *	\brief Vertebrate activity routine (i.e. growth, feeding, mortality etc)
 *
 *****************************************************************************/
void Vertebrate_Activities(MSEBoxModel *bm, FILE *llogfp, int guildcase, double SN, double RN,
						   double NUMS, int predcase, int chrt, double E1_sp,
						   double E2_sp, double E3_sp, double E4_sp, double KDEP_sp,
						   double PB_scale, double BB_scale, double bact_DL, double bact_DR,
						   double sedbact_DL, double sedbact_DR,
						   double *spPREYinfo, double *spGRAZEinfo, double ***spSPinfo,
						   double *Growth, double *GrazeLive, double *FRCsp, double *Tot_sp,
						   double *Mort, double *ReleaseNH, double *ProdnDL, double *ProdnDR)
{
	int fisheater = 0, catcheater = 0, flagdem = 0, i = 0, sp_feed_while_spawn = 0, sp_spawn_now;
	double C_sp = 0, mum_sp = 0, KL_sp = 0, KU_sp = 0, pR_sp = 0, FDM_sp = 0, FDG_sp = 0, FDL_sp = 0,
		Weight = 0, FDGDL_sp = 0, Density = 0, Biomass = 0, vl_sp = 0, ht_sp = 0, preyfish = 0,
		eatfish = 0, FDGDR_sp = 0, eatrefdet = 0, eatBact = 0,
		sp_Growth = 0, Resp = 0, FRC_sp = 0, sp_Mortality = 0, sp_Wastes = 0, Mort_biomass = 0,
		preycatch = 0, eatcatch = 0, sp_GrazePlant = 0, eatlabdet = 0, eatBactPB = 0,
		eatBactBB = 0, sp_mat_pcnt = 0;


	*Growth = 0;
	*GrazeLive = 0;
	*FRCsp = 0;
	*Tot_sp = 0;
	*Mort = 0;
	*ReleaseNH = 0;
	*ProdnDL = 0;
	*ProdnDR = 0;

	if(!bm->flagfishrates){
		C_sp = bm->scaled_C_spVERT[guildcase][chrt]/86400.0;
		mum_sp = bm->scaled_mum_spVERT[guildcase][chrt]/86400.0;
	} else {
		C_sp = (SN + RN) * bm->scaled_C_spVERT[guildcase][chrt]/86400.0;
		mum_sp = (SN + RN) * bm->scaled_mum_spVERT[guildcase][chrt]/86400.0;
	}

	KL_sp = bm->SP_prms[guildcase][KL_id];
	KU_sp = bm->SP_prms[guildcase][KU_id];
	pR_sp = bm->SP_prms[guildcase][pR_id];
	FDM_sp = bm->SP_prms[guildcase][FDMort_id];
	FDL_sp = bm->SP_prms[guildcase][FDL_id];
	FDG_sp = bm->SP_prms[guildcase][FDG_id];
	FDGDL_sp = bm->SP_prms[guildcase][FDGDL_id];
	FDGDR_sp = bm->SP_prms[guildcase][FDGDR_id];
	flagdem = (int)(bm->SP_prms[guildcase][flagdem_id]);
	fisheater = (int)(bm->SP_prms[guildcase][fisheater_id]);
	catcheater = (int)(bm->SP_prms[guildcase][catcheater_id]);
	sp_feed_while_spawn = (int)(bm->SP_prms[guildcase][feed_while_spawn_id]);
	sp_spawn_now = (int)(bm->SP_prms[guildcase][spawn_now_id]);

	if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
	//if(guildcase == 9 && chrt == 0)
		fprintf(llogfp, "Vertebrate_Activities: guildcase = %d, chrt = %d, C_sp = %e, mum_sp = %e, sp_spawn_now = %d\n",
			guildcase,
			chrt,
			C_sp,
			mum_sp,
			sp_spawn_now);
	}

	if(sp_spawn_now)
		sp_mat_pcnt = bm->scaled_FSPB[guildcase][chrt];
	else
		sp_mat_pcnt = 0.0;

	/* Local biomass for the cohort */
	Weight = SN + RN;
	Density = NUMS / bm->cell_vol;
	Biomass = Weight * Density;

	if(Biomass < 0)
		quit("biomass of vertebrate group %d, cohort %d is negative on day %e, in box %d with weight = %e (sn = %e, rn = %e) and density = %e (nums = %e, vol = %e) \n", guildcase, chrt, bm->dayt, bm->current_box, Weight, SN, RN, Density, NUMS, bm->cell_vol);
	*Tot_sp = Biomass;

	/* Feeding */
	if( predcase > 4)
		Determine_Fish_Feeding_Prms(bm, guildcase, SN, RN, &vl_sp, &ht_sp);
	else if( predcase == 3 ){
		quit("Invalid predcase for a vertebrate\n");
	} else {
		vl_sp = 1.0;
		ht_sp = 1.0;
	}

	if( flagdem )
		vl_sp = vl_sp * 0.5;

	if(fisheater)
		Avail_Fish(bm, llogfp, guildcase, chrt, SN, &preyfish, spSPinfo);
	else
		preyfish = 0.0;

	if(catcheater && bm->flag_fisheries_on)
		Avail_Catch(bm, guildcase, chrt, SN, &preycatch, spSPinfo, llogfp);
	else
		preycatch = 0.0;

	PREYinfo[availfish_id] = preyfish;
	PREYinfo[availcatch_id] = preycatch;

	Eat(bm, llogfp, predcase, guildcase, guildcase, chrt, Density, C_sp, mum_sp, KL_sp, KU_sp,
		vl_sp, ht_sp, E1_sp, E2_sp, E3_sp, E4_sp, KDEP_sp, sp_feed_while_spawn, sp_spawn_now,
		sp_mat_pcnt, spPREYinfo, spGRAZEinfo);


	eatfish = spGRAZEinfo[availfish_id];
	eatcatch = spGRAZEinfo[availcatch_id];


	if(fisheater)
		Partition_grazed_fish(bm, guildcase, chrt, SN, preyfish, eatfish, spSPinfo, llogfp);
	if(catcheater)
		Partition_grazed_catch(bm, guildcase, chrt, SN, preycatch, eatcatch, spSPinfo, llogfp);

	eatBactPB = (spGRAZEinfo[DLinv_id] * bact_DL / (spPREYinfo[DLinv_id] + small_num)
		+ spGRAZEinfo[DRinv_id] * bact_DR / (spPREYinfo[DRinv_id] + small_num)) * PB_scale;
	eatBactBB = (spGRAZEinfo[DLsedinv_id] * sedbact_DL / (spPREYinfo[DLsedinv_id] + small_num)
		+ spGRAZEinfo[DRsedinv_id] * sedbact_DR / (spPREYinfo[DRsedinv_id] + small_num)) * BB_scale;

	spGRAZEinfo[PBinv_id] = eatBactPB;
	spGRAZEinfo[BBinv_id] = eatBactBB;
	eatBact = eatBactPB + eatBactBB;

	sp_GrazePlant = 0.0;
	for(i=PLinv_id; i<ZSinv_id; i++)
		sp_GrazePlant += spGRAZEinfo[i];
	for(i=MAinv_id; i<MBinv_id; i++)
		sp_GrazePlant += spGRAZEinfo[i] / smLayerThick;
	for(i=MBinv_id; i<DLinv_id; i++)
		sp_GrazePlant += spGRAZEinfo[i];
	sp_GrazePlant += spGRAZEinfo[MBwcinv_id];

    FunctGroupArray[guildcase].processProps[chrt].GrazeLive += eatBact;

	/**/
	if(_isnan(FunctGroupArray[guildcase].processProps[chrt].GrazeLive)){
		fprintf(llogfp, "%s, sp_GrazeLive: %e, spGRAZEinfo[DCSed]: %e, spGRAZEinfo[DCWC]: %e, eatfish: %e, eatcatch: %e, eatBact: %e\n",
			bm->spNAME[guildcase], FunctGroupArray[guildcase].processProps[chrt].GrazeLive, spGRAZEinfo[DCsedinv_id], spGRAZEinfo[DCinv_id], eatfish, eatcatch, eatBact);
		for(i=0; i<nprey_id; i++)
			fprintf(llogfp,"%s grazes on %s = %e\n", bm->spNAME[guildcase], bm->spNAME[i], spGRAZEinfo[i]);
	}
	/**/

	eatlabdet = spGRAZEinfo[DLsedinv_id] + spGRAZEinfo[DLinv_id];
	eatrefdet = spGRAZEinfo[DRsedinv_id] + spGRAZEinfo[DRinv_id];

	*GrazeLive = FunctGroupArray[guildcase].processProps[chrt].GrazeLive;
	sp_Growth = E1_sp * (FunctGroupArray[guildcase].processProps[chrt].GrazeLive - sp_GrazePlant) + E2_sp * sp_GrazePlant + E3_sp * eatlabdet + E4_sp * eatrefdet;

	if(flagresp){
		Fish_respiration(bm, guildcase, SN, RN, Density, &Resp);
	} else {
		Resp = 0.0; /* Turning off respiration means the fish model
					is essentially/very similar to a Deriso-Schnute */
	}

	*Growth = (sp_Growth - Resp) / (Density + small_num);
	Partition_wgt(guildcase, pR_sp, SN, RN, &FRC_sp, llogfp);
	*FRCsp = FRC_sp;

	/**/

	if(!(_finite(*Growth))){
		fprintf(llogfp, "%s, Growth: %e, Resp: %e, Density: %e\n", bm->spNAME[guildcase], sp_Growth, Resp, Density);
		for(i=0; i<nprey_id; i++)
			fprintf(llogfp,"%s grazes on %s = %e\n", bm->spNAME[guildcase], bm->spNAME[i], spGRAZEinfo[i]);
	}
	/**/
	assert((_finite(*Growth)));


	Vert_mortality(bm, guildcase, chrt, SN, Biomass, Density, Weight, &sp_Mortality, &sp_Wastes, llogfp);
	Mort_biomass = sp_Mortality * Weight / bm->cell_vol;

	/*
	if((bm->newmonth) && (bm->which_check == guildcase)){
		fprintf(llogfp,"Time: %e, box%d-%d, %s-%d, sp_mort: %e\n",
			bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrt, sp_Mortality);
	}
	*/

	*Mort = sp_Mortality;

	*ReleaseNH = Mort_biomass * (1.0 - FDM_sp) + FunctGroupArray[guildcase].processProps[chrt].GrazeLive * (1.0 - E1_sp) * (1.0 - FDG_sp)
		+ sp_GrazePlant * (1.0 - E2_sp) * (1.0 - FDG_sp) + eatlabdet * (1.0 - E3_sp) * (1.0 - FDGDL_sp)
		+ eatrefdet * (1.0 - E4_sp) * (1.0 - FDGDR_sp) + Resp;
	*ProdnDL = (FunctGroupArray[guildcase].processProps[chrt].GrazeLive * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp
		+ eatlabdet * (1.0 - E3_sp) * FDGDL_sp + eatrefdet * (1.0 - E4_sp) * FDGDR_sp
		+ Mort_biomass * FDM_sp) * FDL_sp;
	*ProdnDR = (FunctGroupArray[guildcase].processProps[chrt].GrazeLive * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp
		+ eatlabdet * (1.0 - E3_sp) * FDGDL_sp + eatrefdet * (1.0 - E4_sp) * FDGDR_sp
		+ Mort_biomass * FDM_sp) * (1.0 - FDL_sp) + sp_Wastes;

	/**
	assert((_finite(*ReleaseNH)));
	//if(!(_finite(*ReleaseNH)) || !(_finite(*Mort))){
	//if((bm->dayt > bm->checkstart) && (bm->debug == debug_deposit) && ((guildcase == FMM_id) || (guildcase == FMN_id))){
	if(guildcase == FPL_id) {
		fprintf(llogfp, "Time: %e Box%d-%d %s, C_sp: %e, mum_sp: %e, Growth: %e, GrazeLive: %e, FRCsp: %e, Tot_sp: %e, Mort: %e (%e), ReleaseNH: %e, ProdnDL: %e, ProdnDR: %e\n",
			bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], C_sp, mum_sp, *Growth, *GrazeLive, *FRCsp, *Tot_sp, *Mort, Mort_biomass, *ReleaseNH, *ProdnDL, *ProdnDR);
		fprintf(llogfp, "%s Density: %e, sp_Growth: %e, E1_sp: %e, sp_GrazeLive: %e, E2_sp: %e, sp_GrazePlant: %e, E3_sp: %e, eatlabdet: %e, E4_sp: %e, eatrefdet: %e, Resp: %e\n",
			bm->spNAME[guildcase], Density, sp_Growth, E1_sp, FunctGroupArray[guildcase].processProps[chrt].GrazeLive, E2_sp, sp_GrazePlant, E3_sp, eatlabdet, E4_sp, eatrefdet, Resp);
		//for(i=0; i<nprey_id; i++)
		//	fprintf(llogfp,"%s grazes on %s = %e\n", bm->spNAME[guildcase], bm->spNAME[i], spGRAZEinfo[i]);
	}
	**/


    if((bm->debug == debug_biology_process) && (bm->dayt >= bm->checkstart) && (bm->dayt < bm->checkstop)){
        fprintf(llogfp, "Vertebrate_Activities outcomes: guildcase = %d, chrt = %d, eatBactPB = %.10e, eatBactBB = %.10e, GrazeLive = %.10e, Growth = %.10e, FRCsp = %.10e, Mort = %.10e, ReleaseNH = %.10e, ProdnDL = %.10e, ProdnDR = %.10e\n", guildcase, chrt, eatBactPB, eatBactBB, *GrazeLive, *Growth, *FRCsp, *Mort, *ReleaseNH, *ProdnDL, *ProdnDR);
    }
	return;
}

/**************************************************************************//**
 *	\brief Vertebrate reproductive subroutines
 *
 *	@returns The amount (C) spawned by an individual
 *****************************************************************************/
double Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp)
{
	double WforS = 0, Wgt = 0, Spwn = 0, Wgtcheck = 0;

	WforS = (1.0 + X_RS)*SN;
	Wgt = SN + RN;
	Spwn = FSP_SP*WforS - KSPA_SP;
	Wgtcheck = FSPB_SP*RN;
	if( Wgt < WforS)
		Spwn = Spwn - (WforS - Wgt);
	if( Spwn < 0.0 )
		Spwn = 0.0;
	if( Wgtcheck > RN){
		/* This was adopted from ERSEM way back when, it should never actually happen
		as FSPB_SP <= 1 (or should be at any rate!!!!) */
		if(FSPB_SP != 0)
			Spwn = RN / FSPB_SP;
		else
			Spwn = RN;
	}

	return( Spwn );
}

/**************************************************************************//**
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
 *****************************************************************************/
void Vertebrate_Reproduction(MSEBoxModel *bm, int wclayer, int maxdeep, int totaldeep, int nz,
                             FILE *llogfp)
{
    int Dayj = 0, cohort = 0, num_cohorts = 0, species = 0, flagSP = 0, recruit_sp = 0, spmig = 0, ij = 0, migi = 0,
        sp_active = 0, layerk = 0, diffdeep = 0, k = 0, i = 0, sp_need_update = 0, need_update = 0, fished_chrt = 0,
        flagdem = 0, localised_recruit = 0, flagmother = 0, stock_id = 0, maxstock_id = 0, do_debug = 0, nc = 0,
        sp_stock_type = 0, this_none_left = 0, last_none_left = 0, diff = 0, relk = 0, pid = 0, recruit_outside = 0,
        envforceid = 0, tsrecruitid = 0, vids = 0, vidr = 0, vidd = 0, age_mat = 0, need_recupdate = 0, sp_ddepend_move = 0,
        senesce_on = 0, recruiting_now = 0, need_matupdate = 0, spmigrate = 0, ok_to_go_on = 0, sp_q10eff = 0, pHsensitive_sp = 0,
        juv_mig_status = 0, adult_mig_status = 0, update_as_normal = 0, migstock_id = 0, mxk = 0, pred = 0, allowed_to_spawn = 0;
    double TotSpawn = 0, lostden = 0, dennow = 0, CHLa = 0, KSPA_sp = 0, FSP_sp = 0, enviro_force = 0,coming_SPden = 0,
        BHalpha_sp = 0, temprec = 0, BHbeta_sp = 0, KWSR_sp = 0, KWRR_sp = 0, recover_mult_sp = 0, recover_start_sp = 0,
        PP_sp = 0, sp_log_mult = 0, p_ageup = 0, recruitSPden = 0, recruitSPsn = 0, recruitSPrn = 0, plankton = 0,
        step1 = 0, step2 = 0, KDENR_sp = 0, sumnzj1 = 0, sumnzj2 = 0, vertdistrib = 0, temp_sensitive_sp = 0, yoysum = 0,
        Ralpha_sp = 0, Rbeta_sp = 0, starting_num = 0, new_num = 0, sp_AgeSize = 0, mignum = 0, MigIndSpawn = 0, amt = 0,
        mignum_actual = 0, sp_AgeClassSize = 0, min_spawntemp_sp = 0, max_spawntemp_sp = 0, li_a = 0, li_b = 0,
		wi = 0, w_on_a = 0, li = 0, Wgt = 0, mxs = 0, current_corr = 0, opt_temp = 0, Tscalar = 0, pHscalar = 0;

    int nvertsp = bm->K_num_vert_sp;
    int ncohorts = bm->K_num_cohorts;

    if(verbose > 1)
        printf("Doing vertebrate reproduction\n");

/*******************************************************************************
Get initial values for vertebrate vectors
*/
    setInitalVertVectors(bm, llogfp);

    CHLa = bm->atEcologyModule->localTracer[Chl_a_i];

    if(bm->debug && ((bm->which_check < bm->K_num_vert_sp) && ((bm->debug == debug_general) || ((bm->debug == debug_age) && (bm->TofY >= Age_Now[bm->which_check]-1) && (bm->TofY <= Age_Now[bm->which_check]+1)) || (bm->debug == debug_spawn) || (bm->debug == debug_recruit)) && (bm->dayt >= bm->checkstart)))
        do_debug = 1;
    else
        do_debug = 0;

    if(do_debug && (bm->debug != debug_recruit) && ((bm->current_box == bm->checkbox) || (bm->checkbox > bm->nbox))){
        fprintf(llogfp,"day: %e, box: %d, layer %d\n", bm->dayt, bm->current_box, bm->current_layer);
        for(species=0; species<bm->K_num_cohorts; species++){
            fprintf(llogfp, "%s reprod vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n",
                bm->spNAME[bm->which_check], species, VERTinfo[bm->which_check][species][SN_id], species, VERTinfo[bm->which_check][species][RN_id], species, VERTinfo[bm->which_check][species][DEN_id]);
        }
    }

    /* Plankton in this sense represents the plankton groups that are really
    fish larvae or feed on by fish larvae */

	plankton = bm->atEcologyModule->localTracer[FunctGroupArray[PLguild_id].totNTracers[0]] + bm->atEcologyModule->localTracer[FunctGroupArray[ZSguild_id].totNTracers[0]] + bm->atEcologyModule->localTracer[FunctGroupArray[ZMguild_id].totNTracers[0]];

    // BEC - added ZL and ZG - commented out.
//    plankton = bm->atEcologyModule->localTracer[FunctGroupArray[PLguild_id].totNTracers[0]]
             //  + bm->atEcologyModule->localTracer[FunctGroupArray[ZLguild_id].totNTracers[0]]
               //+ bm->atEcologyModule->localTracer[FunctGroupArray[ZGguild_id].totNTracers[0]]
//               + bm->atEcologyModule->localTracer[FunctGroupArray[ZSguild_id].totNTracers[0]]
//               + bm->atEcologyModule->localTracer[FunctGroupArray[ZMguild_id].totNTracers[0]];

   // fprintf(llogfp, "plankton = %.20e\n", plankton);
    for(species=0; species<nvertsp; species++){
        for(cohort=0; cohort<ncohorts; cohort++){
            for(i=0; i<3; i++)
                shiftVERT[species][cohort][i] = 0.0;
        }
        shiftVERTON[species] = 0;
    }

    recruitSPsn = 0;
    recruitSPrn = 0;
    recruitSPden = 0;
/* Define num_cohorts = bm->K_num_cohorts so that when use it as index to call
value from vector have already corrected for the fact index starts at 0 not 1.
*/
    num_cohorts = ncohorts - 1;

    for(species=0; species<bm->K_num_vert_sp; species++){

/* Parameter values */
        spmig = species;

        spmigrate = (int)(bm->SP_prms[species][num_migrate_id]);
        flagSP = (int)(bm->SP_prms[species][flag_id]);
        sp_active = (int)(bm->SP_prms[species][flagactive_id]);
        temp_sensitive_sp = (int)(bm->SP_prms[species][flagtempsensitive_id]);
        sp_q10eff = (int)bm->SP_prms[species][flagq10eff_id];
        min_spawntemp_sp = bm->SP_prms[species][min_spawn_temp_id];
        max_spawntemp_sp = bm->SP_prms[species][max_spawn_temp_id];
        KSPA_sp = bm->SP_prms[species][KSPA_id];
        FSP_sp = bm->SP_prms[species][FSP_id];
        recruit_sp = (int)(bm->SP_prms[species][flagrecruit_id]);
        BHalpha_sp = bm->SP_prms[species][BHalpha_id];
        BHbeta_sp = bm->SP_prms[species][BHbeta_id];
        recover_mult_sp = bm->SP_prms[species][recover_mult_id];
        recover_start_sp = bm->SP_prms[species][recover_start_id];
        KWSR_sp = bm->SP_prms[species][KWSR_id];
        KWRR_sp = bm->SP_prms[species][KWRR_id];
        PP_sp = bm->SP_prms[species][PP_id];
        sp_log_mult = bm->SP_prms[species][log_mult_id];
        Ralpha_sp = bm->SP_prms[species][Ralpha_id];
        Rbeta_sp = bm->SP_prms[species][Rbeta_id];
        sp_AgeClassSize = bm->SP_prms[species][AgeClassSize_id];
        sp_AgeSize = bm->SP_prms[species][AgeClassSize_id];
        sp_need_update = (int)(bm->SP_prms[species][need_update_id]);
        flagdem = (int)(bm->SP_prms[species][flagdem_id]);
        localised_recruit = (int)(bm->SP_prms[species][flaglocalrecruit_id]);
        flagmother = (int)(bm->SP_prms[species][flagmother_id]);
        maxstock_id = (int)(bm->SP_prms[species][numstock_id]);
        envforceid = (int)(bm->SP_prms[species][envforce_id]);
        tsrecruitid = (int)(bm->SP_prms[species][tsrecruit_id]);
        age_mat = (int)(bm->SP_prms[species][age_mat_id]);
        sp_ddepend_move = (int)(bm->SP_prms[species][ddepend_move_id]);

        /* ID stock recruits to enter - assume stock fidelity (i.e. add to adult stock
            that spawned them */
        sp_stock_type = (int)(bm->SP_prms[species][stockstruct_type_id]);
        diff = bm->wcnz - bm->boxes[bm->current_box].nz;
        relk = bm->current_layer + diff;
        switch(sp_stock_type){
        case horiz_only:
            stock_id = bm->stock_struct[bm->current_box][species] - 1;
            break;
        case vert_only:
            stock_id = bm->v_stock_struct[relk][species] - 1;
            break;
        case mixed_stock:
            stock_id = (bm->stock_struct[bm->current_box][species] - 1) +
                (bm->v_stock_struct[relk][species] - 1) * ((int)(bm->SP_prms[species][hstockstruct_id]));
            break;
        default:
            quit("No such stock structure case (%d) defined. Recode\n");
            break;
        }

        KDENR_sp = KDENR[species][stock_id];

        /* If species has no temporal preference then spawn and age update in day */
        if(sp_active == 2){
            if(bm->flagday)
                sp_active = 1;
            else
                sp_active = 0;
        } else if((sp_active == bm->flagday) || (bm->dt >= 86400.0)){
            sp_active = 1;
        } else {
            sp_active = 0;
        }

        need_update = 0;
        need_matupdate = 0;
        need_recupdate = 0;
        if(flagSP && sp_active){

            recruiting_now = 0;
            shiftVERTON[species] = 0;
            recruitSPsn = 0.0;
            recruitSPrn = 0.0;
            recruitSPden = 0.0;

            /** Spawning **/

            /* If no embryos there can be no recruits */
            this_none_left = 1;
            last_none_left = 1;
            for(i=0; i<maxstock_id; i++){
                if(VERTembryo[species][i] > 0.0)
                    this_none_left = 0;
                if(VERTembryoOld[species][i] > 0.0)
                    last_none_left = 0;
            }
            if(this_none_left)
                num_recruits[bm->current_box][wclayer][species] = 0.0;
            if(last_none_left){
                num_recruits_old[bm->current_box][wclayer][species] = 0.0;
            }

            /* Reset larval values */
            if( bm->TofY == Spawn_Now[species] - 2 ) {
                if(readytospawn[species] > 1)
                    readytospawn[species] = 1;
            }
            if( bm->TofY == Spawn_Now[species] - 1 ) {
                if(readytospawn[species] == 1){
                    for(i=0; i<maxstock_id; i++){
                        VERTembryo[species][i] = 0.0;
                        totrecruit[species][i] = 0.0;
                    }
                }
            }

            if(do_debug && (bm->which_check == species)){
            	fprintf(llogfp, "Spawn_Now[%s] = %d, Wrap[%d] = %d\n", FunctGroupArray[species].groupCode, Spawn_Now[species], species, Wrap[species]);
            }

            if( bm->TofY == Spawn_Now[species]) {
                TotSpawn = 0.0;

                /* If spawn outside model and in first dynamic box then add
                    in spawning due to migrants */
                if((localised_recruit == external_reprod) && ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer))){
                    for(ij=0; ij <3; ij++){
                        for(cohort=num_cohorts; cohort>=0; cohort--){
							allowed_to_spawn = 1;

							/* for those species with size-based age of maturity, check teh age class is big enough to spawn */
							Wgt = Migration[spmig][ij][cohort][SN_id] + Migration[spmig][ij][cohort][RN_id];
							li_a = bm->SP_prms[species][li_a_id];
							li_b = 1.0 / (bm->SP_prms[species][li_b_id] + small_num);
							wi = (Wgt * k_wetdry * bm->X_CN) / 1000.0;
							w_on_a = wi / (li_a + small_num);
							li = pow(w_on_a, li_b);
							if(li < (bm->SP_prms[species][min_li_mat_id]))
								allowed_to_spawn = 0;

							if(!allowed_to_spawn)  // If not big enough to spawn skip ahead
								continue;

                            MigIndSpawn = bm->scaled_FSPB[species][cohort] * Spawn(species, KSPA_sp, FSP_sp,
                                Migration[spmig][ij][cohort][SN_id], Migration[spmig][ij][cohort][RN_id],
                                bm->scaled_FSPB[species][cohort], llogfp);
                            TotSpawn += MigIndSpawn * Migration[species][ij][cohort][DEN_id];
                            Migration[species][ij][cohort][RN_id] -= MigIndSpawn;

                            /* If semelparous reproduction */
                            if(flagmother < 0)
                                Migration[species][ij][cohort][DEN_id] *= (1.0 - bm->scaled_FSPB[species][cohort]);
                        }

                        /**/
                        if(do_debug && (bm->which_check == species)){
                            fprintf(llogfp,"Time: %e, %s spawned (%e)\n", bm->dayt, bm->spNAME[species], TotSpawn);
                        }
                        /**/
                    }
                }

                for(cohort=num_cohorts; cohort>=0; cohort--){
 					allowed_to_spawn = 1;

					/* for those species with size-based age of maturity, check teh age class is big enough to spawn */
					Wgt = VERTinfo[species][cohort][SN_id] + VERTinfo[species][cohort][RN_id];
					li_a = bm->SP_prms[species][li_a_id];
					li_b = 1.0 / (bm->SP_prms[species][li_b_id] + small_num);
					wi = (Wgt * k_wetdry * bm->X_CN) / 1000.0;
					w_on_a = wi / (li_a + small_num);
					li = pow(w_on_a, li_b);
					if(li < (bm->SP_prms[species][min_li_mat_id]))
						allowed_to_spawn = 0;

					if(!allowed_to_spawn)  // If not big enough to spawn skip ahead
						continue;

					/* Animals in this box spawn */
                    IndSpawn[cohort] = bm->scaled_FSPB[species][cohort] * Spawn(species, KSPA_sp, FSP_sp,
                        VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id],
                        bm->scaled_FSPB[species][cohort], llogfp);
                    TotSpawn += IndSpawn[cohort] * VERTinfo[species][cohort][DEN_id];

                    if(do_debug && (bm->which_check == species)){
                        fprintf(llogfp,"Time: %e, %s TotSpawn: %e, IndSpawn[%d]: %e, DEN: %e, FSPB: %e, SN: %e, RN: %e, FSP: %e, KSPA: %e\n",
                            bm->dayt, bm->spNAME[species], TotSpawn, cohort, IndSpawn[cohort], VERTinfo[species][cohort][DEN_id], bm->scaled_FSPB[species][cohort], VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id], FSP_sp, KSPA_sp);
                    }

                    /* If semelparous reproduction */
                    if(flagmother < 0){
                        /* In case need to do aging correct adult abundance directly */
                        VERTinfo[species][cohort][DEN_id] *= (1.0 - bm->scaled_FSPB[species][cohort]);

                        /* If not at same time aging then need to update the shift values */
                        shiftVERT[species][cohort][DEN_id] = (1.0 - bm->scaled_FSPB[species][cohort]) * VERTinfo[species][cohort][DEN_id];
                        shiftVERTON[species]++;
                    }
                }

                /* Determine number of embryoes created */
                switch(recruit_sp){
                case no_recruit:
                    quit("No such flagrecruit defined (i.e. value must be > 0)\n");
                    break;
                case const_recruit: /* Fixed set of constants */
                    if(readytospawn[species] == 1)
                        VERTembryo[species][stock_id] = KDENR_sp;
                    break;
                case chl_recruit: /* Proportional to primary productivity */
                    VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * PP_sp * bm->cell_vol * (CHLa / ref_chl);
                    break;
                case rand_recruit: /* Random - follows lognormal */
                    if(readytospawn[species] == 1)
                        VERTembryo[species][stock_id] = recSTOCK[species][stock_id] * sp_log_mult * logx_result(-lognorm_mu, lognorm_sigma);
                    break;
                case plank_recruit: /* Spawn is based on plankton levels (not just CHLa) */
                    VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * PP_sp * plankton / ref_chl;
                    break;
                case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship - so uses
                    spawn calculated above */
                case BevHolt_rand_recruit:  /* Spawn is based on Beverton Holt with lognormal variation and
                        dependence on plankton levels  - so uses spawn calculated above */
                case recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
                    spawn calculated above */
                case force_recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
                    spawn calculated above */
                case Ricker_recruit: /* Ricker - so uses    spawn calculated above */
                case SSB_BevHolt_recruit:/* Standard Beverton Holt */
                case linear_recruit:/* Pupping or calving linearly dependent on maternal condition */
                    VERTembryo[species][stock_id] += TotSpawn;
                    break;
                case fixed_linear_recruit:/* Pupping or calving a fixed number per adult spawning */
                    for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
                        VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * KDENR_sp * bm->scaled_FSPB[species][cohort] * VERTinfo[species][cohort][DEN_id];

                        /**/
                        if(do_debug && (bm->which_check == species)){
						//if(species == REP_id){
							fprintf(llogfp,"Time: %e box%d species %s, case: %d, VERTembryo[%d][%d]: %e, recSTOCK: %e, KDENR_sp: %e, FSPB-%d: %e, den-%d: %e\n",
                                bm->dayt, bm->current_box, bm->spNAME[species], recruit_sp, species, stock_id, VERTembryo[species][stock_id], recSTOCK[species][stock_id], KDENR_sp, cohort, bm->scaled_FSPB[species][cohort], cohort, VERTinfo[species][cohort][DEN_id]);
                        }
                        /**/
                    }
                    break;
                case ts_recruit:/* Read in timeseries of recruitment */
                    if(readytospawn[species] == 1){
                        VERTembryo[species][stock_id] = tsEval(bm->tsRecruit, tsrecruitid, bm->t);
                    }
                    break;
                default:
                    quit("No such flagrecruit defined for vertebrates (i.e. value must be between 1 ands 10 at present)\n");
                    break;
                }

                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp,"species %s, case: %d, VERTembryo[%d][%d]: %e, totspawn: %e\n",
                        bm->spNAME[species], recruit_sp, species, stock_id, VERTembryo[species][stock_id], TotSpawn);
                }

                /* Now spawning is started turn the switch off */
                readytospawn[species] = 0;

            } else {
                for(cohort=num_cohorts; cohort>=0; cohort--){
                    IndSpawn[cohort] = 0;
                }
            }

            /* Reset spawning readiness - can't do it at the time due to multiple layer handling */
            if( bm->TofY == Spawn_Now[species] + 1){
                readytospawn[species] = 2;

                /* Determine population spawning */
                Determine_Stock_Prop(bm, species, maxstock_id, 1, &amt, llogfp);

                /* Calculate spatial distribution of arrivals */
                switch(recruit_sp){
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
                    temprec = VERTembryo[species][stock_id];
                    break;
                case BevHolt_recruit: /* Beverton-Holt stock-recruit relationship */
                    temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species] * stock_prop[species][stock_id]));
                    break;
                case BevHolt_rand_recruit:  /* Spawn is based on Beverton Holt with lognormal variation and
                        dependence on plankton levels */
                    step1 = logx_result(-lognorm_mu, lognorm_sigma);
                    step2 = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species] * stock_prop[species][stock_id])) * (plankton / ref_chl);
                    temprec = step2 * step1;
                    break;
                case recover_recruit: /* Spawn is allowed a recovery encouraging boost of recruits
                        after "recovery_span" years of depressed stock levels */
                    temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species] * stock_prop[species][stock_id]));

                    if(recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))){
                        temprec *= recover_mult_sp;
                        if(recover_help[species][1]){
                            fprintf(llogfp,"Time: %e, species %s has had a recovery event (temprec = %f)\n",
                                bm->dayt, bm->spNAME[species], temprec);
                            recover_help[species][1] = 0;
                        }
                    }
                    break;
                case force_recover_recruit: /* Spawn has a pre-specified recovery encouraging boost of recruits */
                    temprec = (recSTOCK[species][stock_id] * BHalpha_sp * VERTembryo[species][stock_id] / (BHbeta_sp + bm->totfishpop[species] * stock_prop[species][stock_id]));

                    if((bm->dayt >= recover_start_sp) && (bm->dayt <= (recover_start_sp + recover_subseq))){
                        temprec *= recover_mult_sp;
                        fprintf(llogfp,"Time: %e, species %s has had a prescribed recovery event (temprec = %f)\n",
                            bm->dayt, bm->spNAME[species], temprec);
                    }
                    break;
                case Ricker_recruit: /* Ricker */
                    temprec = bm->totfishpop[species] * stock_prop[species][stock_id] * exp(recSTOCK[species][stock_id] * Ralpha_sp * (1.0 - bm->totfishpop[species] * stock_prop[species][stock_id] / Rbeta_sp));
                    break;
                case SSB_BevHolt_recruit: /* Standard Beverton-Holt stock-recruit relationship */
                    temprec = (recSTOCK[species][stock_id] * BHalpha_sp * bm->totfishpop[species] * stock_prop[species][stock_id] / (BHbeta_sp + bm->totfishpop[species] * stock_prop[species][stock_id]));
                    break;
                default:
                    quit("No such flagrecruit defined for vertebrates (%d) - value must be between 0 and 10 currently\n", recruit_sp);
                    break;
                }

               /* if(do_debug && (bm->which_check == species)){
				if(species == FPL_id) {
                    fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec: %e\n",
                        bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, temprec);
                }
				*/

                /* pH sensitivity */
            	pHsensitive_sp = (int) (bm->SP_prms[species][flagfecundsensitive_id]);
            	if(pHsensitive_sp){
            		// Inverse as assume declines as pH drops but that pHCorr will
            		// be higher for vertebrates as their availability to predators
            		// will be higher
            		pHscalar = (1.0 / FunctGroupArray[species].pHCorr);
            	} else {
            		pHscalar = 1.0;
            	}

                /* Temperature effects */
                if(temp_sensitive_sp){
//                    if(sp_q10eff == 1){
//                        temprec *= bm->temp_influence;
//                    } else if(sp_q10eff == 2) {
//                        temprec /= bm->temp_influence;
//                    }

					if (bm->SP_prms[species][q10_method_id] > 0){
						opt_temp = (double) bm->SP_prms[species][q10_optimal_temp_id];
					} else
						opt_temp = 15.0;
					current_corr = H2Otemp - opt_temp;

					if((FunctGroupArray[species].Tcorr * pHscalar) < 1.0)
						Tscalar = (FunctGroupArray[species].Tcorr * pHscalar);
					else
						Tscalar = 1.0 / (FunctGroupArray[species].Tcorr * pHscalar);

                    if((sp_q10eff == 1) && (current_corr < 0.0)){
						temprec *= Tscalar;
                    } else if ((sp_q10eff == 2) && (current_corr > 0.0)) {
						temprec *= Tscalar;
                    }

                    if(H2Otemp < min_spawntemp_sp){
                        temprec *= 0.0;
                        //fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec set to 0.0 H2Otemp = %e, min_spawntemp_sp = %e\n",
                        //		bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, H2Otemp, min_spawntemp_sp);

                    }else if(H2Otemp > max_spawntemp_sp){
                        temprec *= 0.0;
                       // fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec set to 0.0 H2Otemp = %e, max_spawntemp_sp = %e\n",
                       // 	bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, H2Otemp, max_spawntemp_sp);
                    }
                }

				/*
				if(species == FPL_id) {
                    fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, new temprec: %e\n",
                        bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, temprec);
                }
				*/


                /* Environmental forcing */
                if(bm->flagtsforcerecruit){
                    enviro_force = tsEval(bm->env_force, envforceid, bm->t);
                    temprec *= enviro_force;

                    if(do_debug && (bm->which_check == species)){
                        fprintf(llogfp, "Time: %e, box%d-%d, species %s, temprec: %e, enviro_force: %e\n",
                            bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], temprec, enviro_force);
                    }

                }

                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, after temp correction - temprec: %e\n",
                        bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, temprec);
                }

                /* If considering a vertebrate group in an area that is too shallow to have
                all the water column layers present rescale */
                if(totaldeep < maxdeep){
                    diffdeep = maxdeep - totaldeep;
                    sumnzj1 = 0.0;
                    sumnzj2 = 0.0;
                    for(k=0; k<nz; k++){
                        layerk = k + diffdeep;
                        sumnzj1 += recruit_vdistrib[layerk][species];
                        sumnzj2 += recruit_vdistrib[k][species];
                    }
                    if(sumnzj1 < sumnzj2){
                        vertdistrib = recruit_vdistrib[wclayer][species] / sumnzj2;
                    } else if(!sumnzj1){
                        if(flagdem && (wclayer == 0)){
                        /* If demersal and on the bottom */
                            vertdistrib = 1;
                        } else if (!flagdem && (wclayer == totaldeep - 1)){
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

                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec: %e, vertdistrib: %e, recruit_hdistrib[%d][%s]: %e, localised_recruit: %d (VERTembryo[%s][%d]: %e)\n",
                        bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, temprec, vertdistrib, bm->current_box, bm->spNAME[species], bm->recruit_hdistrib[bm->current_box][species], localised_recruit, bm->spNAME[species], stock_id, VERTembryo[species][stock_id]);
                }

                switch(localised_recruit){
                case independent_recruit_distrib:
                case at_parent_location:
                    /* If recruitment occurs within the model domain, assign final values
                    - checks to make sure distributions don't lead to artifical reseeding are
                    done on model initialisation on whenever the're reset (e.g. by movement, if
                    have localised recruitment) */
                    num_recruits[bm->current_box][wclayer][species] = temprec *
                        vertdistrib * bm->recruit_hdistrib[bm->current_box][species];

					/*
					if(species == REP_id)
						fprintf(llogfp,"Time: %e, %s box%d-%d num_rec: %e (temprec: %e, vdistrib: %e, hdistrib: %e)\n",
							bm->dayt, bm->spNAME[species], bm->current_box, wclayer, num_recruits[bm->current_box][wclayer][species], temprec, vertdistrib, bm->recruit_hdistrib[bm->current_box][species]);
					*/

                    totrecruit[species][stock_id] += num_recruits[bm->current_box][wclayer][species];
                    break;
                case external_reprod:
                    if((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){
                        /* If recruit outside model area and in first dynamic box then update
                           the Migration array */
                        for(ij=0; ij <3; ij++){
                            recruit_outside = 0;
                            for(pid=0; pid<adult_id+1; pid++){
                                /* Migrate away and back within same calendar year */
                                if((MigrateBack[ij][pid][species] >= Spawn_Now[species]) && (MigrateAway[ij][pid][species] <= Spawn_Now[species])){
                                    recruit_outside = 1;
                                }
                                /* Migrate away one year and return the next */
                                if((MigrateAway[ij][pid][species] > MigrateBack[ij][pid][species]) && (MigrateBack[ij][pid][species] >= Spawn_Now[species])){
                                    recruit_outside = 1;
                                }
                            }
                            if(recruit_outside) {
                                Migration[species][ij][0][DEN_id] += temprec;
                                MIGrecruit[species][ij] = temprec;

                                fprintf(llogfp,"Time: %e, %s had %e recruits arrive in Migration array\n",
                                    bm->dayt, bm->spNAME[species], temprec);

                                fprintf(llogfp,"At %e species %s has %e migYOY (biom = %e) which should arrive %d to %d (wrap? %d wrapold: %d)\n",
                                    bm->dayt, bm->spNAME[species], yoysum, yoysum * (KWRR_sp+KWSR_sp) * bm->X_CN * mg_2_tonne, StartDay[species], EndDay[species], Wrap[species], WrapOld[species]);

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

                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp,"species %s: totrecruit[%d][%d]: %e\n",
                        bm->spNAME[species], species, stock_id, totrecruit[species][stock_id]);
                }

            }

            if(bm->TofY == Spawn_Now[species] + 2) {
                VERTembryo[species][stock_id] = totrecruit[species][stock_id];

                if(recover_help[species][0] && (recover_help_set[species] <= bm->dayt - (recover_span * recover_subseq))){
                    /* Reset the helper indicator so don't keep getting "help" */
                    recover_help[species][0] = 0;
                }

                if((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){

                	/* yoy = young of the year */
                    yoysum = 0;
                    for(i=0; i<maxstock_id; i++){
                        yoysum += VERTembryo[species][i];
                        tot_yoy[species][i] = VERTembryo[species][i];
						bm->calcTrackedMort[species][0][i][start_id] = VERTembryo[species][i];
                    }
                    //fprintf(llogfp,"At %e species %s has %e YOY (biom = %e) which should arrive %d to %d (wrap? %d wrapold: %d)\n",
                    //    bm->dayt, bm->spNAME[species], yoysum, yoysum * (KWRR_sp+KWSR_sp) * bm->X_CN * mg_2_tonne, StartDay[species], EndDay[species], Wrap[species], WrapOld[species]);

					/* Update numbers to use for per pred calculations */
					bm->calcNstartPerPred[species][hist_id] = bm->calcNstartPerPred[species][expect_id];
					bm->calcNstartPerPred[species][expect_id] = yoysum;

					for(pred=0; pred < bm->K_num_tot_sp; pred++){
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

					bm->SP_prms[species][calcPerPredupdate_date_id] = bm->TofY;

					/* Update Pseudo assessment estimates */
                    fished_chrt = (int)(bm->SP_prms[species][Age95pcntV_id]);
                    if(fished_chrt < (bm->K_num_cohorts/2))
                        fished_chrt = (bm->K_num_cohorts/2);

                    /* If the fished cohort for this group is the first cohort then we want to
                     * count the young of year (yoy) as the start numbers
                     * Don't think this can ever happen due to check above!
                     */
                    if(fished_chrt == 0){
                        /* Store last year's records in case they're needed in the assessment */
                        bm->calcMnum[species][hist_id] = bm->calcMnum[species][expect_id];
                        bm->calcFnum[species][hist_id] = bm->calcFnum[species][expect_id];
                        bm->calcNstart[species][hist_id] = bm->calcNstart[species][expect_id];
						bm->SP_prms[species][calcupdate_date_id] = bm->TofY;

                        /* Initialise mortality trackers for pseudo assessment */
                        bm->calcMnum[species][expect_id] = 0;
                        bm->calcFnum[species][expect_id] = 0;

                        /* Set starting cohort size for pseduo assessment */
                        bm->calcNstart[species][expect_id] = yoysum;

                        fprintf(llogfp,"%s set startN to %e\n", bm->spNAME[species], yoysum);
                    }
                }
            }

            /* If recruit within the same year do so now */
            if(!Wrap[species]){
                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp,"Time: %e, %s startday: %d, endday: %d, tofy: %d\n",
                        bm->dayt, bm->spNAME[species], StartDay[species], EndDay[species], bm->TofY);
                }
                if( (bm->TofY >= StartDay[species]) && (bm->TofY < EndDay[species]) ) {

                    Dayj = bm->TofY - StartDay[species];
                    /* Flat recruitment distribution through recruitment period */
                    if(flagtrecruitdistrib){
                        recruitSPden = num_recruits[bm->current_box][wclayer][species] / RecruitPeriod[species];
                        temprec = 1.0;
                    } else {
                    /* Humped recruitment distribution through recruitment period */
                        step1 = Dayj/RecruitPeriod[species];
                        temprec = lognorm_distrib(rec_m, rec_sigma, step1);
                        recruitSPden = num_recruits[bm->current_box][wclayer][species] * temprec;
                    }

                    /* Update numbers of recruits yet to settle */
                    if(recruitSPden > 0){
                        VERTembryo[species][stock_id] -= recruitSPden;
                    }

                    if(VERTembryo[species][stock_id] < 0.0)
                        VERTembryo[species][stock_id] = 0.0;

                    /*
                    if(do_debug && (bm->which_check == species)){
                        fprintf(llogfp,"Time: %e, %s nowrap recruitSPden: %e, num_recruits%d-%d: %e, temprec: %e, RecruitPeriod: %d\n",
                            bm->dayt, bm->spNAME[species], recruitSPden, bm->current_box, wclayer, num_recruits[bm->current_box][wclayer][species], temprec, RecruitPeriod[species]);
                    }
                    */

                    if(bm->SP_prms[species][firstrecday_id])
                        recruiting_now = 1;
                } else {
                    bm->SP_prms[species][firstrecday_id] = 1;
                }
            }

            /* Do any recruitment due to spawning in previous year */
            if(WrapOld[species]){
                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp,"Time: %e, %s startdayold: %d, enddayold: %d, tofy: %d\n",
                        bm->dayt, bm->spNAME[species], StartDayOld[species], EndDayOld[species], bm->TofY);
                       fprintf(llogfp, "num_recruits_old[bm->current_box][wclayer][species] = %e\n", num_recruits_old[bm->current_box][wclayer][species]);
                }
                if( ((StartDayOld[species] > EndDayOld[species]) && ((bm->TofY >= StartDayOld[species]) || (bm->TofY < EndDayOld[species]))) || ((StartDayOld[species] < EndDayOld[species]) && (bm->TofY >= StartDayOld[species]) && (bm->TofY < EndDayOld[species])) ){

                    if(StartDayOld[species] > EndDayOld[species])
                        Dayj = bm->TofY + 364 - StartDayOld[species];
                    else
                        Dayj = bm->TofY - StartDayOld[species];
                    if(Dayj >= 0){
                        /* Flat recruitment distribution through recruitment period */
                        if(flagtrecruitdistrib){
                            recruitSPden = num_recruits_old[bm->current_box][wclayer][species] / RecruitPeriodOld[species];
                            temprec = 1.0;
                        } else {
                        /* Humped recruitment distribution through recruitment period */
                            step1 = Dayj/RecruitPeriodOld[species];
                            temprec = lognorm_distrib(rec_m, rec_sigma, step1);
                            recruitSPden = num_recruits_old[bm->current_box][wclayer][species] * temprec;
                        }

                        /* Update numbres of recruits yet to settle */
                        if(recruitSPden > 0){
                            VERTembryoOld[species][stock_id] -= recruitSPden;
                        }

                        if(VERTembryoOld[species][stock_id] < 0.0)
                            VERTembryoOld[species][stock_id] = 0.0;
                    }

                    /**/
                    if(do_debug && (bm->which_check == species)){
                        fprintf(llogfp,"Time: %e, %s wrap recruitSPden: %e, num_recruits_old%d-%d: %e, temprec: %e, RecruitPeriodOld: %d, flagtrecruit: %d\n",
                            bm->dayt, bm->spNAME[species], recruitSPden, bm->current_box, wclayer, num_recruits_old[bm->current_box][wclayer][species], temprec, RecruitPeriodOld[species], flagtrecruitdistrib);
                    }
                    /**/

                    if(bm->SP_prms[species][firstrecday_id])
                        recruiting_now = 1;
                } else {
                    bm->SP_prms[species][firstrecday_id] = 1;
                }
            }


            /* Aging */
            if((sp_AgeSize < 1) && (bm->TofY == (Age_Now[species] + 1))){
                Age_Now[species] = (int)(Age_Now[species] + 364.0 * sp_AgeSize);
            }

            lostden = 0.0;

            if(do_debug && (bm->which_check == species)){
                fprintf(llogfp,"Time: %e, box%d, %d, %s Age_Now: %d\n",
                    bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], Age_Now[species]);
            }

            if( bm->TofY == Age_Now[species]) {
                /* Initialise aging arrays - once if no site attachment, per box if there is site_attachment */
                if((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){
                    for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
                        for(i=0; i<maxstock_id; i++){
                            bm->agingVERT[species][cohort][i][DEN_id] = 0.0;
                            bm->agingVERT[species][cohort][i][SN_id] = 0.0;
                            bm->agingVERT[species][cohort][i][RN_id] = 0.0;

                            if(sp_ddepend_move != 1){
                                for(nc=0; nc<sp_AgeClassSize; nc++){
                                    bm->tempVERTpopratio[i][species][cohort][nc] = 0.0;
                                }
                            }
                        }
                        bm->agingMIG[species][cohort] = 0.0;
                    }


                    /* Prepare for update of age distributions */
                    if(bm->flagagestruct){
                        Prepare_Age_Distrib(bm, species, llogfp);
                    }
                }

                if((sp_ddepend_move == 1) && (bm->current_layer == bm->boxes[bm->current_box].nz - 1)){
                    for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
                        for(nc=0; nc<sp_AgeClassSize; nc++){
                            bm->tempVERTpopratio[stock_id][species][cohort][nc] = 0.0;
                        }
                    }
                }

                /* Proportion to age on, uniform distribution case */
                if(!bm->flagagestruct){
                    p_ageup = 1.0 / sp_AgeSize;
                    if(p_ageup > 1.0)
                        p_ageup = 1.0;
                }

                /* Turn switch on to let groups age */
                shiftVERTON[species]++;

                if(bm->flagsenesce && (sp_AgeSize >= 1)){
                    /* If assuming senescence - not necessary if each age phase represents < 1 year */
                    senesce_on = 1;
                } else {
                    /* The oldest age group doesn't age up. */
                    senesce_on = 0;
                }

                /* Iterate of cohorts and calculate number aging up */
                for(cohort=num_cohorts; cohort>=0; cohort--){

                    if(!senesce_on && (cohort == num_cohorts)){
                        /* Skip to next cohort as oldest don't age away in this option */
                        continue;
                    }

                    if(bm->flagagestruct){
                        /* If non-homogeneous distribution, determine proportion to age-up */
                        i = (int)(sp_AgeClassSize-1);
                        if(i < 0)
                        	i = 0;
                        p_ageup = boxVERTpopratio[bm->current_box][bm->current_layer][species][cohort][i];

                        if(p_ageup < 0) {
                            fprintf(llogfp,"p_ageup: %e, sp: %s, cohort: %d, i: %d is NEGATIVE?! (boxVERTpopratio: %e)\n",
                                p_ageup, bm->spNAME[species], cohort, i, boxVERTpopratio[bm->current_box][bm->current_layer][species][cohort][i]);
                            quit("p_ageup: %e, sp: %s, cohort: %d, i: %d is NEGATIVE?!  (boxVERTpopratio: %e)\n",
                                p_ageup, bm->spNAME[species], cohort, i, boxVERTpopratio[bm->current_box][bm->current_layer][species][cohort][i]);
                        }
                    }


                    /* Shift numbers lost - ones added done in aging update */
                    shiftVERT[species][cohort][DEN_id] = (1.0 - p_ageup) * VERTinfo[species][cohort][DEN_id];
                    dennow = p_ageup * VERTinfo[species][cohort][DEN_id];


                    if(do_debug && (bm->which_check == species)){
                        fprintf(llogfp, "Time: %e, %s-%d shiftVERT[den]: %e, p_ageup: %e, VERTinfo[den]: %e (shiftVERTON: %d)\n",
                            bm->dayt, bm->spNAME[species], cohort, shiftVERT[species][cohort][DEN_id], p_ageup, VERTinfo[species][cohort][DEN_id], shiftVERTON[species]);
                    }

                    if(bm->flagagestruct){
                        /* If non-homogeneous distribution, update local distribution - youngest group (i=0)
                           already zeroed */
                        for(i=(int)(sp_AgeClassSize-1); i>0; i--){
                            bm->tempVERTpopratio[stock_id][species][cohort][i] += VERTinfo[species][cohort][DEN_id]
                                * boxVERTpopratio[bm->current_box][bm->current_layer][species][cohort][i-1];
                        }
                        if(cohort < num_cohorts){
                            bm->tempVERTpopratio[stock_id][species][cohort+1][0] += dennow;
                        }
                    }

                    /* Store numbers and sizes to carry over in aging updating of stocks */
                    if(cohort < num_cohorts){
                        bm->agingVERT[species][cohort+1][stock_id][SN_id] += VERTinfo[species][cohort][SN_id] * dennow;
                        bm->agingVERT[species][cohort+1][stock_id][RN_id] += (VERTinfo[species][cohort][RN_id] - IndSpawn[cohort]) * dennow;
                        bm->agingVERT[species][cohort+1][stock_id][DEN_id] += dennow;

                        if(do_debug && (bm->which_check == species)){
                            fprintf(llogfp,"Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n",
                                bm->dayt, bm->spNAME[species], cohort+1, stock_id, bm->agingVERT[species][cohort+1][stock_id][DEN_id], bm->agingVERT[species][cohort+1][stock_id][SN_id], bm->agingVERT[species][cohort+1][stock_id][RN_id]);
                        }
                    }

                    /* Store numbers lost so can be used in calculate size after new recruits arrive */
                    lostden = dennow;

                    /** Update Migration array **/
                    if(spmigrate && (bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){
                        for(ij=0; ij <3; ij++){
                            if(cohort < num_cohorts){
                                mignum = p_ageup * Migration[spmig][ij][cohort][DEN_id];

                                /* If nothing aging don't bother with the rest of the calculations */
                                if(!mignum)
                                    continue;

                                /* See if even migrating at present */
                                if( cohort < age_mat )
                                    pid = 0;
                                else
                                    pid = 1;

                                if((MigrateIO[species][pid][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][pid][species]) && (bm->TofY <= (MigrateBack[ij][pid][species]+MigrateIO[species][pid][ij][Period_id])) && (bm->t/86400.0 > 0.0) ){
                                    ok_to_go_on = 1;
                                } else
                                    ok_to_go_on = 0;

                                if(!ok_to_go_on)
                                    continue;

                                if((cohort < age_mat) && (cohort+1 >= age_mat)){
                                    /* Juvenile migration status (currently outside model domain?) */
                                    if((MigrateIO[species][juv_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][juv_id][species]) && (bm->TofY <= (MigrateBack[ij][juv_id][species]+MigrateIO[species][juv_id][ij][Period_id])) && (bm->t/86400.0 > 0.0) ){
                                        juv_mig_status = 1;
                                    } else
                                        juv_mig_status = 0;
                                    /* Adult migration status (currently outside model domain?) */
                                    if((MigrateIO[species][adult_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][adult_id][species]) && (bm->TofY <= (MigrateBack[ij][adult_id][species]+MigrateIO[species][adult_id][ij][Period_id])) && (bm->t/86400.0 > 0.0) ){
                                        adult_mig_status = 1;
                                    } else
                                        adult_mig_status = 0;

                                    if((!juv_mig_status && !adult_mig_status) || (juv_mig_status && adult_mig_status)){
                                        /* If both adults and juveniles away then update as normal */
                                        update_as_normal = 1;
                                    } else if(juv_mig_status && !adult_mig_status){
                                        /* If juveniles away and adults not then add to agingVERT */
                                        update_as_normal = 0;
                                    } else {
                                        /* If adults away and juveniles not then use code in Update_Aged_Cohorts() */
                                        update_as_normal = -1;
                                    }
                                } else {
                                    /* Both this cohort and the next are in the same migration state pattern
                                    - i.e. both present or both away as both juvenile or both adult */
                                    update_as_normal = 1;
                                }

                                if(do_debug && (bm->which_check == species)){
                                    fprintf(llogfp,"Time: %e, %s has update_as_normal (chrt %d to %d) = %d\n",
                                        bm->dayt, bm->spNAME[species], cohort, cohort+1, update_as_normal);
                                }

                                if(update_as_normal > 0){
                                    /* Both in same state */
                                    /* Age up migrants - adjusting their average sizes */

                                    if(do_debug && (bm->which_check == species)){
                                        fprintf(llogfp,"Time: %e, %s-%d Migration%d oldDEN = %e (oldMigSN: %e, oldMigRN: %e), addDEN: %e (addMigSN: %e, addMigRN: %e)\n",
                                            bm->dayt, bm->spNAME[species], cohort+1, ij, Migration[spmig][ij][cohort+1][DEN_id], Migration[spmig][ij][cohort+1][SN_id], Migration[spmig][ij][cohort+1][RN_id], mignum, Migration[spmig][ij][cohort][SN_id], Migration[spmig][ij][cohort][RN_id]);
                                    }

                                    Migration[spmig][ij][cohort+1][SN_id] = (Migration[spmig][ij][cohort+1][SN_id] * Migration[spmig][ij][cohort+1][DEN_id]
                                        + mignum * Migration[spmig][ij][cohort][SN_id])
                                        / (Migration[spmig][ij][cohort+1][DEN_id] + mignum + small_num);
                                    Migration[spmig][ij][cohort+1][RN_id] = (Migration[spmig][ij][cohort+1][RN_id] * Migration[spmig][ij][cohort+1][DEN_id]
                                        + mignum * Migration[spmig][ij][cohort][RN_id])
                                        / (Migration[spmig][ij][cohort+1][DEN_id] + mignum + small_num);

                                    Migration[spmig][ij][cohort+1][DEN_id] += mignum; // Going to...

                                    if(do_debug && (bm->which_check == species)){
                                        fprintf(llogfp,"Time: %e, %s-%d Migration%d DEN = %e (MigSN: %e, MigRN: %e)\n",
                                            bm->dayt, bm->spNAME[species], cohort+1, ij, mignum, Migration[spmig][ij][cohort+1][SN_id], Migration[spmig][ij][cohort+1][RN_id]);
                                    }

                                    /* Store numbers aging so can update age distribution */
                                    bm->agingMIG[species][cohort+1] += mignum;
                                } else if(!update_as_normal){
                                    /* Juveniles away and adults not */
                                    /* Split across stocks - Going too... */
                                    migstock_id = (int)(MigrateIO[species][pid][ij][returnstock_id]) - 1;
                                    if(migstock_id < 0){
                                        /* Homogeneously spread across stocks */
                                        for(mxk=0; mxk<maxstock_id; mxk++){
                                            mignum_actual = (mignum / maxstock_id);
                                            bm->agingVERT[species][cohort+1][mxk][DEN_id] += mignum_actual;
                                            bm->agingVERT[species][cohort+1][mxk][SN_id] += Migration[spmig][ij][cohort][SN_id] * mignum_actual;
                                            bm->agingVERT[species][cohort+1][mxk][RN_id] += Migration[spmig][ij][cohort][RN_id] * mignum_actual;
                                        }
                                    } else {
                                        /* Directed to a specific stock */
                                        bm->agingVERT[species][cohort+1][migstock_id][DEN_id] += mignum;
                                        bm->agingVERT[species][cohort+1][migstock_id][SN_id] += Migration[spmig][ij][cohort][SN_id] * mignum;
                                        bm->agingVERT[species][cohort+1][migstock_id][RN_id] += Migration[spmig][ij][cohort][RN_id] * mignum;
                                    }

                                    if(do_debug && (bm->which_check == species)){
                                        fprintf(llogfp,"Time: %e, %s-%d agingVERT[stock%d] DEN = %e (addSN: %e, addRN: %e)\n",
                                            bm->dayt, bm->spNAME[species], cohort+1, migstock_id, mignum, Migration[spmig][ij][cohort][SN_id], Migration[spmig][ij][cohort][RN_id]);
                                    }

                                } else {
                                    /* Adults away and juveniles not */
                                    // Going to...
                                    quit("The code path should not have got here as if not away when age then should get error trapped earlier - see Vertebrate_Reproduction() code for %s\n",bm->spNAME[species]);
                                }

                                /* Update losses from migration ageclass aging up */
                                Migration[spmig][ij][cohort][DEN_id] -= mignum;   // Coming from...
                                if(Migration[spmig][ij][cohort][DEN_id] < 0){
                                    Migration[spmig][ij][cohort][DEN_id] = 0.0;

                                    if(do_debug && (bm->which_check == species)){
                                        fprintf(llogfp,"Time: %e, %s-%d had Migration%d DEN reset to zero\n",
                                            bm->dayt, bm->spNAME[species], cohort, ij);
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
            if(recruiting_now){
                /* If non-homogeneous distribution, update distribution for new recruits */
                i = 0;
                cohort = 0;
                coming_SPden = 0;

                /* Get total settlers that are in the process of arriving */
                if(!Wrap[species])
                    coming_SPden += num_recruits[bm->current_box][wclayer][species];

                if(WrapOld[species])
                    coming_SPden += num_recruits_old[bm->current_box][wclayer][species];

                starting_num = VERTinfo[species][cohort][DEN_id] - lostden; // lostden is due to aging up
                new_num = starting_num + coming_SPden + small_num;

                /* If not already in terms of absolute numbers make it so */
                if(!need_update){
                    /* Initialise in first cell */
                    if((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){
                        for(nc=0; nc<sp_AgeClassSize; nc++){
                            recVERTpopratio[stock_id][species][nc] = 0.0;
                        }
                    }

                    for(i=(int)(sp_AgeClassSize-1); i>=0; i--){
                        recVERTpopratio[stock_id][species][i] += VERTinfo[species][cohort][DEN_id]  * boxVERTpopratio[bm->current_box][bm->current_layer][species][cohort][i];
                    }

                    recVERTpopratio[stock_id][species][0] += coming_SPden;

                } else {
                    bm->tempVERTpopratio[stock_id][species][cohort][0] += coming_SPden;

                }
                /* Add any recruits due to arrival in migration array */
                if((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){
                    for(migi=0; migi<3; migi++){
                        if(MIGrecruit[species][migi] > 0){
                            /* Split across stocks */
                            migstock_id = (int)(MigrateIO[species][pid][ij][returnstock_id]) - 1;
                            if(migstock_id < 0){
                                /* Homogeneously spread across stocks */
                                for(mxk=0; mxk<maxstock_id; mxk++){
                                	mxs = (double)(maxstock_id);
                                    bm->tempVERTpopratio[mxk][species][cohort][0] += (MIGrecruit[species][migi] / mxs);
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
                if(bm->current_box == bm->last_box && !bm->current_layer)
                    bm->SP_prms[species][firstrecday_id] = 0;

            }


            /* Update flags */
            bm->SP_prms[species][need_update_id] = need_update;
            bm->SP_prms[species][need_recupdate_id] = need_recupdate;
            bm->SP_prms[species][need_matupdate_id] = need_matupdate;

            /* Update sizes of smallest age class - calculate new sn and rn */
            cohort = 0;
            starting_num = VERTinfo[species][cohort][DEN_id] - lostden; // lostden is due to aging up
            new_num = starting_num + recruitSPden + small_num;
            shiftVERT[species][cohort][SN_id] = (KWSR_sp * recruitSPden + VERTinfo[species][cohort][SN_id] * starting_num) / new_num;
            shiftVERT[species][cohort][RN_id] = (KWRR_sp * recruitSPden + (VERTinfo[species][cohort][RN_id] - IndSpawn[cohort]) * starting_num) / new_num;

            /**/
            if((recruitSPden > 0) && do_debug && (bm->which_check == species)){
			//if((recruitSPden > 0) && (species == REP_id)){
                fprintf(llogfp,"Time: %e, box%d %s shiftVERT-SN: %e, KWSR_sp: %e, recruitSPden: %e, VERTinfo-SN: %e, starting_num: %e, new_num: %e, lostden: %e\n",
                    bm->dayt, bm->current_box, bm->spNAME[species], shiftVERT[species][cohort][SN_id], KWSR_sp, recruitSPden,
                    VERTinfo[species][cohort][SN_id], starting_num, new_num, lostden);
            }
            /**/

            /* Debugging check of shifts and recruitment */
            if((need_update || need_recupdate) && (do_debug && (species == bm->which_check) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox))){
                for(i=0; i<bm->K_num_cohorts; i++){
                    if(shiftVERT[species][i][DEN_id] > 0){
                        fprintf(llogfp, "day: %e, box: %d, layer %d, shiftDEN-%d %e\n",
                            bm->dayt, bm->current_box, wclayer, i, shiftVERT[species][i][DEN_id]);
                    }
                }
                if(recruitSPden > 0){
                    fprintf(llogfp,"recruitSPden: %e\n", recruitSPden);
              	}
            }
            /**/

            /* Update local dPools */
            for(i=0; i<bm->K_num_cohorts; i++){

                vids = FunctGroupArray[species].structNTracers[i];
                vidr = FunctGroupArray[species].resNTracers[i];
                vidd = FunctGroupArray[species].NumsTracers[i];

                /* Update any loses due to spawning */
                bm->atEcologyModule->localTracer[vidr] -= IndSpawn[i];

                /* Update numbers remaining after aging up - numbers added occurs in update */
                if( shiftVERTON[species] > 0 ){
                    bm->atEcologyModule->localTracer[vidd] = shiftVERT[species][i][DEN_id];

                }

                /* For the youngest age class update all characteristics */
                if(!i){
                    bm->atEcologyModule->localTracer[vids] = shiftVERT[species][i][SN_id];
                    bm->atEcologyModule->localTracer[vidr] = shiftVERT[species][i][RN_id];
                    bm->atEcologyModule->localTracer[vidd] += recruitSPden;

                    /**/
                    if((recruitSPden > 0) && do_debug && (species == bm->which_check)){
					//if((recruitSPden > 0) && (species == REP_id)){
                        fprintf(llogfp, "Time: %e, box%d %s-%d newden: %e, recruitSPden: %e\n",
                            bm->dayt, bm->current_box, bm->spNAME[species], cohort, bm->atEcologyModule->localTracer[vidd], recruitSPden);
                    }
                    /**/
                }

                if(do_debug && (bm->which_check == species)){
                    fprintf(llogfp, "Time: %e, %s-%d newPool: %e\n",
                        bm->dayt, bm->spNAME[species], i, bm->atEcologyModule->localTracer[vidd]);
                }
            }

            /* Update age distributions - only do at end for typical group, but do it every box for site attached */
            if(bm->flagagestruct && need_update && (((bm->current_box == bm->last_box) && !bm->current_layer) || ((sp_ddepend_move == 1) && !bm->current_layer))){

                if(species == bm->which_check)
                    fprintf(llogfp,"Time: %e entering update\n", bm->dayt);

                Update_Age_Distrib(bm, species, stock_id, sp_ddepend_move, VERTinfo, llogfp);
            }

            /* If no general aging but only new recruits still do update but of more limited extent (if general
            aging occuring here too then skip this step as update already done */
            need_update = (int)(bm->SP_prms[species][need_update_id]);
            if(bm->flagagestruct && (need_update > -1) && need_recupdate && (((bm->current_box == bm->last_box) && !bm->current_layer) || ((sp_ddepend_move == 1) && !bm->current_layer))){
                Update_RecAge_Distrib(bm, species, stock_id, sp_ddepend_move, VERTinfo, llogfp);
            }

        }
    }

    return;
}

/**************************************************************************//**
 *	\brief Routine to update overall population age distribution arrays,
 *	for homogeneous populations that smoothes local variations and
 *	resets for the coming year
 *
 *****************************************************************************/
void Update_Age_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp)
{

	int cohort = 0, k = 0, classize = 0, maxstock_id = 0, need_recupdate = 0, i = 0, ij = 0, diff = 0, relk = 0,
		sp_stock_type = 0, s_id = 0, b = 0, sp_recruitpeak = 0;
	double totsum = 0, totksum = 0, maxvalue = 0, sp_recruitRange = 0, sp_AgeClassSize = 0;

	sp_AgeClassSize = bm->SP_prms[sp][AgeClassSize_id];
	maxstock_id = (int)(bm->SP_prms[sp][numstock_id]);
	need_recupdate = (int)(bm->SP_prms[sp][need_recupdate_id]);
	sp_recruitpeak = (int)(bm->SP_prms[sp][flagrecpeak_id]);

	if(sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;

	if(verbose > 1)
		printf("Updating age distribution\n");

	if((int)(sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int)(sp_AgeClassSize);

	if(classize == 1 ){
		/* If an age class is a year class then should always just have a transference ratio of 1.0 */
		for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
			for(i=0; i<maxstock_id; i++){
				bm->tempVERTpopratio[i][sp][cohort][0] = 1.0;
			}
			if(sp_ddepend_move == 1){
				/* If site attached just update one box - doesn't effect calculations, but done for speed
				(remove redundant loops)
				*/
				boxVERTpopratio[bm->current_box][bm->current_layer][sp][cohort][0] = 1.0;
			} else {
				for(ij=0; ij<bm->nbox; ij++){
					for(k=0; k<bm->boxes[ij].nz; k++){
						boxVERTpopratio[ij][k][sp][cohort][0] = 1.0;
					}
				}
			}
		}
	} else {
		/* Check to see if animal has site attachment and non homogeneous populations */
		if(!bm->flaghomog_sp){
			/* Nothing to do as want to keep local distributions unchanged */
		} else if(sp_ddepend_move == 1){
			/* Site attached case done box by box */
			for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
				totsum = 0;
				for(k=0; k<classize; k++){
					totsum += bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				if(!totsum)
					quit("%s-%d had ltotsum = 0\n", bm->spNAME[sp], cohort);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for(k=0; k<classize; k++){
					bm->tempVERTpopratio[stock_id][sp][cohort][k] /= (totsum + small_num);

					if(bm->tempVERTpopratio[stock_id][sp][cohort][k] > maxvalue)
						maxvalue = bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				cohorts are disproportinately lost and that not all individuals grow
				equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for(k=0; k<classize; k++){
					if((cohort || (!cohort && k)) && (bm->tempVERTpopratio[stock_id][sp][cohort][k] < (maxvalue / sp_recruitRange))){
						bm->tempVERTpopratio[stock_id][sp][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				/*
				if(do_debug && (bm->which_check == species)){
					fprintf(llogfp,"Time: %e, %s-%d stock: %d, ltotksum: %e\n",
						bm->dayt, bm->spNAME[sp], cohort, stock_id, totksum);
				}
				*/

				if(totksum != 1){
					/* Renormalise */
					for(k=0; k<classize; k++){
						bm->tempVERTpopratio[stock_id][sp][cohort][k] /= totksum;
					}
				}


				/* If site attached update local age distribution */
				for(k=0; k<classize; k++){
					boxVERTpopratio[bm->current_box][bm->current_layer][sp][cohort][k] = bm->tempVERTpopratio[stock_id][sp][cohort][k];
				}

				/* If last box then save average value for the entire stock */
				if(bm->current_box == bm->last_box && !bm->current_layer){
					for(i=0; i<maxstock_id; i++){
						for(k=0; k<classize; k++){
							sumSTOCK[i][k] = 0;
							nSTOCK[i][k] = 0;
						}
					}

					for(ij=0; ij<bm->nbox; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							diff = bm->wcnz - bm->boxes[ij].nz;
							for(k=0; k<bm->boxes[ij].nz; k++){
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
								switch(sp_stock_type){
								case horiz_only:
									s_id = bm->stock_struct[ij][sp] - 1;
									break;
								case vert_only:
									s_id = bm->v_stock_struct[relk][sp] - 1;
									break;
								case mixed_stock:
									s_id = (bm->stock_struct[ij][sp] - 1) +
										(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
									break;
								default:
									quit("No such stock structure case (%d) defined. Recode\n");
									break;
								}

								for(b=0; b<classize; b++){
									sumSTOCK[s_id][b] += boxVERTpopratio[ij][k][sp][cohort][b];
									nSTOCK[s_id][b]++;
								}
							}
						}
					}

					for(i=0; i<maxstock_id; i++){
						for(k=0; k<classize; k++){
							bm->tempVERTpopratio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small_num);
						}
					}
				}
			}
		} else {
			/* Global population done simultaneously */
			for(i=0; i<maxstock_id; i++){
				for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
					totsum = 0;
					for(k=0; k<classize; k++){
						totsum += bm->tempVERTpopratio[i][sp][cohort][k] + bm->agingMIG[sp][cohort];
					}

					if(!totsum)
						quit("%s-%d had totsum = 0\n", bm->spNAME[sp], cohort);

					/* Normalise and find maximum entry */
					maxvalue = -MAXDOUBLE;
					for(k=0; k<classize; k++){

						if(!k){
							/* If first slice of the ageclass then may have entrants from
							the Migration array to consider */
							bm->tempVERTpopratio[i][sp][cohort][k] = (bm->tempVERTpopratio[i][sp][cohort][k] + bm->agingMIG[sp][cohort]) / (totsum + small_num);
						} else
							bm->tempVERTpopratio[i][sp][cohort][k] /= (totsum + small_num);

						if(bm->tempVERTpopratio[i][sp][cohort][k] > maxvalue)
							maxvalue = bm->tempVERTpopratio[i][sp][cohort][k];
					}

					/* Re-adjust (if necessary) - assuming that very populus
					cohorts are disproportinately lost and that not all individuals grow
					equally fast so some will sneak ahead/lag behind anyway */
					totksum = 0;
					for(k=0; k<classize; k++){
						if((cohort || (!cohort && k)) && (bm->tempVERTpopratio[i][sp][cohort][k] < (maxvalue / sp_recruitRange))){
							bm->tempVERTpopratio[i][sp][cohort][k] = maxvalue / sp_recruitRange;
						}

						totksum += bm->tempVERTpopratio[i][sp][cohort][k];
					}

					/*
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s-%d stock: %d, totksum: %e\n",
							bm->dayt, bm->spNAME[sp], cohort, i, totksum);
					}
					*/

					if(totksum != 1){
						/* Renormalise */
						for(k=0; k<classize; k++){
							bm->tempVERTpopratio[i][sp][cohort][k] /= totksum;
						}
					}

					/* Update local age distribution */
					for(ij=0; ij<bm->nbox; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							diff = bm->wcnz - bm->boxes[ij].nz;
							for(k=0; k<bm->boxes[ij].nz; k++){
								/* Determine relative depth */
								relk = k + diff;

								/* Identify the stock under consideration */
								sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
								switch(sp_stock_type){
								case horiz_only:
									s_id = bm->stock_struct[ij][sp] - 1;
									break;
								case vert_only:
									s_id = bm->v_stock_struct[relk][sp] - 1;
									break;
								case mixed_stock:
									s_id = (bm->stock_struct[ij][sp] - 1) +
										(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
									break;
								default:
									quit("No such stock structure case (%d) defined. Recode\n");
									break;
								}

								if(s_id == i){
									/* If in box matching current stock id then update local age distribution with
									overall stock value */
									for(b=0; b<classize; b++){
										boxVERTpopratio[ij][k][sp][cohort][b] = bm->tempVERTpopratio[i][sp][cohort][b];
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
	if(need_recupdate)
		bm->SP_prms[sp][need_update_id] = -1;
	else
		bm->SP_prms[sp][need_update_id] = 0;

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to update population age distribution for only the youngest entry,
 *	for homogeneous populations that smoothes local variations and
 *	resets for the coming year
 *
 *****************************************************************************/
void Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp)
{

	int cohort = 0, k = 0, classize = 0, maxstock_id = 0, i = 0, ij = 0, diff = 0, relk = 0,
		sp_stock_type = 0, s_id = 0, b = 0,	sp_recruitpeak = 0;
	double totsum = 0, totksum = 0, maxvalue = 0, sp_recruitRange = 0, sp_AgeClassSize = 0;

	if(verbose > 1)
		printf("Updating recage distribution for %s\n", bm->spNAME[sp]);

	sp_AgeClassSize = bm->SP_prms[sp][AgeClassSize_id];
	maxstock_id = (int)(bm->SP_prms[sp][numstock_id]);
	sp_recruitpeak = (int)(bm->SP_prms[sp][flagrecpeak_id]);

	if(sp_recruitpeak)
		sp_recruitRange = bm->recruitRange;
	else
		sp_recruitRange = bm->recruitRangeFlat;

	cohort = 0; // As only the youngest age class being dealt with

	if((int)(sp_AgeClassSize) == 0)
		classize = 1;
	else
		classize = (int)(sp_AgeClassSize);

	if(classize == 1){
		/* If an age class is a year class then should always just have a transference ratio of 1.0 */
		for(i=0; i<maxstock_id; i++){
			bm->tempVERTpopratio[stock_id][sp][cohort][0] = 1.0;
		}

		if(sp_ddepend_move == 1){
			/* If site attached just update one box - doesn't effect calculations, but done for speed
			(remove redundant loops)
			*/
			boxVERTpopratio[bm->current_box][bm->current_layer][sp][cohort][0] = 1.0;
		} else {
			for(ij=0; ij<bm->nbox; ij++){
				for(k=0; k<bm->boxes[ij].nz; k++){
					boxVERTpopratio[ij][k][sp][cohort][0] = 1.0;
				}
			}
		}
	} else {
		/* Check to see if animal has site attachment and non homogeneous populations */
		if(!bm->flaghomog_sp){
			/* Nothing to do as want to keep local distributions unchanged */
		} else if(sp_ddepend_move == 1){
			/* Site attached case done box by box */
			totsum = 0;
			for(k=0; k<classize; k++){
				totsum += recVERTpopratio[stock_id][sp][k];
			}

			if(!totsum)
				quit("%s-0 had lrectotsum = 0\n", bm->spNAME[sp]);

			/* Normalise and find maximum entry */
			maxvalue = -MAXDOUBLE;
			for(k=0; k<classize; k++){
				bm->tempVERTpopratio[stock_id][sp][cohort][k] = recVERTpopratio[stock_id][sp][k] / (totsum + small_num);

				if(bm->tempVERTpopratio[stock_id][sp][cohort][k] > maxvalue)
					maxvalue = bm->tempVERTpopratio[stock_id][sp][cohort][k];
			}

			/* Re-adjust (if necessary) - assuming that very populus
			cohorts are disproportinately lost and that not all individuals grow
			equally fast so some will sneak ahead/lag behind anyway */
			totksum = 0;
			for(k=0; k<classize; k++){
				if(bm->tempVERTpopratio[stock_id][sp][cohort][k] < (maxvalue / sp_recruitRange)){
					bm->tempVERTpopratio[stock_id][sp][cohort][k] = maxvalue / sp_recruitRange;
				}

				totksum += bm->tempVERTpopratio[stock_id][sp][cohort][k];
			}

			/*
			if(do_debug && (bm->which_check == species)){
				fprintf(llogfp,"Time: %e, %s-%d stock: %d, lrectotksum: %e\n",
					bm->dayt, bm->spNAME[sp], cohort, stock_id, totksum);
			}
			*/

			if(totksum != 1){
				/* Renormalise */
				for(k=0; k<classize; k++){
					bm->tempVERTpopratio[stock_id][sp][cohort][k] /= totksum;
				}
			}


			/* If site attached update local age distribution */
			for(k=0; k<classize; k++){
				boxVERTpopratio[bm->current_box][bm->current_layer][sp][cohort][k] = bm->tempVERTpopratio[stock_id][sp][cohort][k];
			}

			/* If last box then save average value for the entire stock */
			if(bm->current_box == bm->last_box && !bm->current_layer){
				for(i=0; i<maxstock_id; i++){
					for(k=0; k<classize; k++){
						sumSTOCK[i][k] = 0;
						nSTOCK[i][k] = 0;
					}
				}

				for(ij=0; ij<bm->nbox; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						diff = bm->wcnz - bm->boxes[ij].nz;
						for(k=0; k<bm->boxes[ij].nz; k++){
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
							switch(sp_stock_type){
							case horiz_only:
								s_id = bm->stock_struct[ij][sp] - 1;
								break;
							case vert_only:
								s_id = bm->v_stock_struct[relk][sp] - 1;
								break;
							case mixed_stock:
								s_id = (bm->stock_struct[ij][sp] - 1) +
									(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
								break;
							default:
								quit("No such stock structure case (%d) defined. Recode\n");
								break;
							}

							for(b=0; b<classize; b++){
								sumSTOCK[s_id][b] += boxVERTpopratio[ij][k][sp][cohort][b];
								nSTOCK[s_id][b]++;
							}
						}
					}
				}

				for(i=0; i<maxstock_id; i++){
					for(k=0; k<classize; k++){
						bm->tempVERTpopratio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small_num);
						//fprintf(llogfp, ",bm->tempVERTpopratio[i][sp][cohort][k] = %e\n", bm->tempVERTpopratio[i][sp][cohort][k]);
					}
				}
			}
		} else {
			/* Global population done simultaneously */
			for(i=0; i<maxstock_id; i++){
				totsum = 0;
				for(k=0; k<classize; k++){
					totsum += recVERTpopratio[i][sp][k];
				}

				if(!totsum)
					quit("%s-0 had rectotsum = 0\n", bm->spNAME[sp]);

				/* Normalise and find maximum entry */
				maxvalue = -MAXDOUBLE;
				for(k=0; k<classize; k++){
					bm->tempVERTpopratio[i][sp][cohort][k] = recVERTpopratio[i][sp][k] / (totsum + small_num);

					if(bm->tempVERTpopratio[i][sp][cohort][k] > maxvalue)
						maxvalue = bm->tempVERTpopratio[i][sp][cohort][k];
				}

				/* Re-adjust (if necessary) - assuming that very populus
				cohorts are disproportinately lost and that not all individuals grow
				equally fast so some will sneak ahead/lag behind anyway */
				totksum = 0;
				for(k=0; k<classize; k++){
					if(bm->tempVERTpopratio[i][sp][cohort][k] < (maxvalue / sp_recruitRange)){
						bm->tempVERTpopratio[i][sp][cohort][k] = maxvalue / sp_recruitRange;
					}

					totksum += bm->tempVERTpopratio[i][sp][cohort][k];
				}

				/*
				if(do_debug && (bm->which_check == species)){
					fprintf(llogfp,"Time: %e, %s-%d stock: %d, rectotksum: %e\n",
						bm->dayt, bm->spNAME[sp], cohort, i, totksum);
				}
				*/

				if(totksum != 1){
					/* Renormalise */
					for(k=0; k<classize; k++){
						bm->tempVERTpopratio[i][sp][cohort][k] /= totksum;
					}
				}

				/* Update local age distribution */
				for(ij=0; ij<bm->nbox; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						diff = bm->wcnz - bm->boxes[ij].nz;
						for(k=0; k<bm->boxes[ij].nz; k++){
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
							switch(sp_stock_type){
							case horiz_only:
								s_id = bm->stock_struct[ij][sp] - 1;
								break;
							case vert_only:
								s_id = bm->v_stock_struct[relk][sp] - 1;
								break;
							case mixed_stock:
								s_id = (bm->stock_struct[ij][sp] - 1) +
									(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
								break;
							default:
								quit("No such stock structure case (%d) defined. Recode\n");
								break;
							}

							if(s_id == i){
								/* If in box matching current stock id then update local age distribution with
								overall stock value */
								for(b=0; b<classize; b++){
									boxVERTpopratio[ij][k][sp][cohort][b] = bm->tempVERTpopratio[i][sp][cohort][b];
								}
							}
						}
					}
				}
			}
		}
	}

	/* Reset the update flags */
	bm->SP_prms[sp][need_update_id] = 0;
	bm->SP_prms[sp][need_recupdate_id] = 0;

	return;
}

/**************************************************************************//**
 *	\brief Routine to handle aging (and subsequent distribution of individuals into new age class
 *	- do this before movement so matches existing distribution with no discontinuities.
 *
 *****************************************************************************/
void Update_Aged_Cohorts(MSEBoxModel *bm, FILE *llogfp)
{
	int ij = 0, k = 0, stock_id = 0, diff = 0, relk = 0, sp_stock_type = 0, sp = 0, cohort = 0, age_mat = 0,
		sn = 0, rn = 0, den = 0, maxstock = 0, need_update = 0, sp_mignum = 0, fished_chrt = 0,
		juv_mig_status = 0, adult_mig_status = 0, wk = 0, do_debug = 0, pred = 0;
	double dennow = 0, denup = 0, snnow = 0, rnnow = 0, totsum = 0, nextden = 0, sp_AgeSize = 0,
		sp_AgeClassSize = 0, oldden = 0, oldSN = 0, oldRN = 0, finalmig = 0, avgsn = 0, avgrn = 0, totmig = 0;

	double totalDen = 0.0;
	if(((bm->debug == debug_age) || (bm->debug == debug_general)) && (bm->dayt > bm->checkstart))
		do_debug = 1;
	else
		do_debug = 0;

	for(sp=0; sp<bm->K_num_vert_sp; sp++){

		need_update = (int)(bm->SP_prms[sp][need_matupdate_id]);
		sp_AgeClassSize = bm->SP_prms[sp][AgeClassSize_id];
		sp_AgeSize = bm->SP_prms[sp][AgeClassSize_id];
		maxstock = (int)(bm->SP_prms[sp][numstock_id]);
		sp_mignum = (int)(bm->SP_prms[sp][num_migrate_id]);
		age_mat = (int)(bm->SP_prms[sp][age_mat_id]);

		if(need_update){
			/* Store last year's records in case they're needed in the assessment */
			bm->calcMnum[sp][hist_id] = bm->calcMnum[sp][expect_id];
			bm->calcFnum[sp][hist_id] = bm->calcFnum[sp][expect_id];
			bm->calcNstart[sp][hist_id] = bm->calcNstart[sp][expect_id];
			bm->SP_prms[sp][calcupdate_date_id] = bm->TofY;

			/* Done once at point of reproduction so no need for an update here
			for(pred=0; pred < bm->K_num_tot_sp; pred++){
				bm->calcMnumPerPred[sp][pred][hist_id] = bm->calcMnumPerPred[sp][pred][expect_id];
				bm->calcMnumPerPred[sp][pred][expect_id] = 0;
			}
			*/

			/* Get starting numbers for pseduo assessment */
			fished_chrt = (int)(bm->SP_prms[sp][Age95pcntV_id]);
			if(fished_chrt < (bm->K_num_cohorts/2))
				fished_chrt = (bm->K_num_cohorts/2);

			if(fished_chrt > 0){
				bm->calcNstart[sp][expect_id] = 0;
				for(k=0; k<maxstock; k++){
					bm->calcNstart[sp][expect_id] += bm->agingVERT[sp][fished_chrt][k][DEN_id];
				}
				fprintf(llogfp,"%s has startN = %e. Fished cohort = %d\n", bm->spNAME[sp], bm->calcNstart[sp][expect_id], fished_chrt);
			}

			//fprintf(llogfp,"Update_Aged_Cohorts - before adding older cohorts %s has bm->calcNstartPerPred = %e\n", bm->spNAME[sp], bm->calcNstartPerPred[sp][expect_id]);

			/* For purposes of PerPred calculations sum on all these new individuals too */
			for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
				for(k=0; k<maxstock; k++){
					bm->calcNstartPerPred[sp][expect_id] += bm->agingVERT[sp][cohort][k][DEN_id];

					/* Sort out the mortality estimates and initialise for next year */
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
					if(cohort > 0)  // Recruits done in reproduction step
						bm->calcTrackedMort[sp][cohort][k][start_id] = bm->agingVERT[sp][cohort][k][DEN_id];
					//fprintf(llogfp, "bm->agingVERT[%d][%d][%d][DEN_id] = %e\n", sp, cohort, k, bm->agingVERT[sp][cohort][k][DEN_id]);
				}
			}
			//fprintf(llogfp,"Update_Aged_Cohorts - %s has bm->calcNstartPerPred = %e\n", bm->spNAME[sp], bm->calcNstartPerPred[sp][expect_id]);

			/* Initialise mortality trackers for pseudo assessment */
			bm->calcMnum[sp][expect_id] = 0;
			bm->calcFnum[sp][expect_id] = 0;

			/* Initialise */
			for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
				tot_new_mat[cohort] = 0;
				for(k=0; k<maxstock; k++){

					/* tot_new_mat = sum of vertebrates aging in this cohort */
					tot_new_mat[cohort] += bm->agingVERT[sp][cohort][k][DEN_id];

					/* Correct SN and RN to average rather than cumulative value */
					bm->agingVERT[sp][cohort][k][SN_id] /= (bm->agingVERT[sp][cohort][k][DEN_id] + small_num);
					bm->agingVERT[sp][cohort][k][RN_id] /= (bm->agingVERT[sp][cohort][k][DEN_id] + small_num);

					/*
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n",
							bm->dayt, bm->spNAME[sp], cohort, k, bm->agingVERT[sp][cohort][k][DEN_id], bm->agingVERT[sp][cohort][k][SN_id], bm->agingVERT[sp][cohort][k][RN_id]);
					}
					*/
				}

				if(!tot_new_mat[cohort])
					tot_new_mat[cohort] = small_num;
			}

			/* Get stock structure */
			for(k=0; k<maxstock; k++){
				for(cohort=0; cohort<bm->K_num_cohorts; cohort++){

					/* proportion of aging vertebrates aging in this stock */
					/* Proportion of total vertebrates aging into this cohort that are in this stock */
					spSTOCKprop[k][cohort] = bm->agingVERT[sp][cohort][k][DEN_id] / tot_new_mat[cohort];
				}
			}

			/* Determine proportion of the population that is currently outside the model domain */
			if(sp_mignum){
				for(cohort=0; cohort<bm->K_num_cohorts-1; cohort++){
					totprop_mig[sp][cohort] = 0.0;
					finalmig = 0;
					avgsn = 0;
					avgrn = 0;
					// For each migration group?
					for(ij=0; ij<3; ij++){
						prop_mig[sp][cohort][ij] = Migration[sp][ij][cohort+1][DEN_id] / (totden[sp][cohort] + Migration[sp][ij][cohort+1][DEN_id] + small_num);
						totprop_mig[sp][cohort] += prop_mig[sp][cohort][ij];

						/*
						if(do_debug && (bm->which_check == species)){
							fprintf(llogfp,"Time: %e, %s-%d had prop_mig %e (Migration: %e, totden: %e)\n",
								bm->dayt, bm->spNAME[sp], cohort, prop_mig[sp][cohort][ij], Migration[sp][ij][cohort+1][DEN_id], totden[sp][cohort]);
						}
						*/

						/* Allocate those who would age-up into an age class outside the model domain
					      to the Migration array. Only do this if juveniles becoming adults and one away
						  while the other isn't */
						if((cohort < age_mat) && (cohort+1 >= age_mat)){
							/* Juvenile migration status (currently outside model domain?) */
							if(
								(MigrateIO[sp][juv_id][ij][Period_id] > 0) &&
								(bm->TofY >= MigrateBack[ij][juv_id][sp]) &&
								(bm->TofY <= (MigrateBack[ij][juv_id][sp]+MigrateIO[sp][juv_id][ij][Period_id])) &&
								(bm->t/86400.0 > 0.0)
							 ){
								juv_mig_status = 1;
							} else
								juv_mig_status = 0;
							/* Adult migration status (currently outside model domain?) */
							if(
								(MigrateIO[sp][adult_id][ij][Period_id] > 0) &&
								(bm->TofY >= MigrateBack[ij][adult_id][sp]) &&
								(bm->TofY <= (MigrateBack[ij][adult_id][sp]+MigrateIO[sp][adult_id][ij][Period_id])) &&
								(bm->t/86400.0 > 0.0)
								){
								adult_mig_status = 1;
							} else
								adult_mig_status = 0;

							/*
							if(do_debug && (bm->which_check == species)){
								fprintf(llogfp,"Time: %e, %s-%d had juv_mig_status %d, adult_mig_status: %d\n",
									bm->dayt, bm->spNAME[sp], cohort, juv_mig_status, adult_mig_status);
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
									bm->dayt, bm->spNAME[sp], cohort, juv_mig_status, adult_mig_status);

							}
							*/

							if(!juv_mig_status && adult_mig_status){
								for(k=0; k<maxstock; k++){
									oldden = Migration[sp][ij][cohort+1][DEN_id];
									oldSN = Migration[sp][ij][cohort+1][SN_id];
									oldRN = Migration[sp][ij][cohort+1][RN_id];
									Migration[sp][ij][cohort+1][DEN_id] += prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id];
									Migration[sp][ij][cohort+1][SN_id] += (oldden * oldSN + prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id] * bm->agingVERT[sp][cohort][k][SN_id]) / (Migration[sp][ij][cohort+1][DEN_id] + small_num);
									Migration[sp][ij][cohort+1][RN_id] += (oldden * oldRN + prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id] * bm->agingVERT[sp][cohort][k][RN_id]) / (Migration[sp][ij][cohort+1][DEN_id] + small_num);
									totmig = prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id];
									finalmig += prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id];
									avgsn = (avgsn * (finalmig - totmig) + Migration[sp][ij][cohort+1][SN_id] * totmig) / (finalmig + small_num);
									avgrn = (avgrn * (finalmig - totmig) + Migration[sp][ij][cohort+1][RN_id] * totmig) / (finalmig + small_num);

									/*
									if(do_debug && (bm->which_check == species)){
										fprintf(llogfp,"Time: %e, %s-%d aged up: %e (prop: %e, agingVERT[%s][%d][%d]: %e)\n",
											bm->dayt, bm->spNAME[sp], cohort, (prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id]), prop_mig[sp][cohort][ij], bm->spNAME[sp], cohort, k, bm->agingVERT[sp][cohort][k][DEN_id]);
									}
									*/
								}
							}
						}
						/* Update box zero so have record of actions in cdf */
						sn = FunctGroupArray[sp].structNTracers[cohort+1];
						rn = FunctGroupArray[sp].resNTracers[cohort+1];
						den = FunctGroupArray[sp].NumsTracers[cohort+1];

						for(wk=0; wk<bm->boxes[0].nz; wk++){
							bm->boxes[0].tr[wk][sn] = avgsn;
							bm->boxes[0].tr[wk][rn] = avgrn;
							bm->boxes[0].tr[wk][den] = finalmig;
						}
					}


					if(do_debug && (bm->which_check == sp)){
						fprintf(llogfp,"Time: %e, %s-%d had prop %e of population update to migration box\n",
							bm->dayt, bm->spNAME[sp], cohort, totprop_mig[sp][cohort]);
					}

				}
			} else {
				for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
					totprop_mig[sp][cohort] = 0.0;
					for(ij=0; ij<3; ij++){
						prop_mig[sp][cohort][ij] = 0.0;
					}
				}

			}

			/* Apply newly mature individuals accordingly */
			totsum = 0;
			for(cohort=1; cohort<bm->K_num_cohorts; cohort++){


				sn = FunctGroupArray[sp].structNTracers[cohort];
				rn = FunctGroupArray[sp].resNTracers[cohort];
				den = FunctGroupArray[sp].NumsTracers[cohort];

				for(ij=0; ij<bm->nbox; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						diff = bm->wcnz - bm->boxes[ij].nz;
						for(k=0; k<bm->boxes[ij].nz; k++){
							/* Determine relative depth */
							relk = k + diff;

							/* Identify the stock under consideration */
							//TODO: Move this code into a function - performed often.
							sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
							switch(sp_stock_type){
							case horiz_only:
								stock_id = bm->stock_struct[ij][sp] - 1;
								break;
							case vert_only:
								stock_id = bm->v_stock_struct[relk][sp] - 1;
								break;
							case mixed_stock:
								stock_id = (bm->stock_struct[ij][sp] - 1) +
									(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
								break;
							default:
								quit("No such stock structure case (%d) defined. Recode\n");
								break;
							}

							/* Update relevant pool values - needn't do youngest age class as can't age up
							into it	(their settlement is all handed back in Vertebrate_Reproduction()).
							Note that totprop_mig is the proportion of the updated ages that need
							to go into the Migration Array instead of these boxes here */

							/*
							 * 	bm->agingVERT[sp][cohort][stock_id][DEN_id] = number of vertebrates in this stock that are aging into
							 *  the this cohort.
							 *
							 *
							 *  AGEnewden[sp][cohort][k][ij] = proportion of the vertebrates in this box/layer.
							 *
							 *  spSTOCKprop[stock_id][cohort] =  Proportion of total vertebrates aging into this cohort that are in this stock
							 *
							 *
							 *  AGE_stock_struct_prop = total number of vertebrates in cohort ageclass that are in this stock.
							 *
							 *
							 */
							denup = (1.0 - totprop_mig[sp][cohort]) * bm->agingVERT[sp][cohort][stock_id][DEN_id]
							                                                                              * AGEnewden[sp][cohort][k][ij] * spSTOCKprop[stock_id][cohort] / AGE_stock_struct_prop[sp][cohort][stock_id];

							nextden = bm->boxes[ij].tr[k][den] + denup + small_num;
							dennow = bm->boxes[ij].tr[k][den];
							snnow = bm->boxes[ij].tr[k][sn];
							rnnow = bm->boxes[ij].tr[k][rn];

							if(nextden > 0 && totprop_mig[sp][cohort] < 0.99){
								bm->boxes[ij].tr[k][sn] = (dennow * snnow + bm->agingVERT[sp][cohort][stock_id][SN_id] * denup) / nextden;
								bm->boxes[ij].tr[k][rn] = (dennow * rnnow + bm->agingVERT[sp][cohort][stock_id][RN_id] * denup) / nextden;
							}
							bm->boxes[ij].tr[k][den] = nextden;


							if(do_debug && (bm->which_check == sp)){
								fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, dennow: %e, snnow: %e, aging-stock%d-SN: %e, denup: %e, nextden: %e\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, dennow, snnow, stock_id, bm->agingVERT[sp][cohort][stock_id][SN_id], denup, nextden);
								fprintf(llogfp, "Time: %e, box: %d-%d %s-chrt%d den: %e (dennow: %e, agingDEN: %e, AGEnewden: %e, stockratio: %e)\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, bm->boxes[ij].tr[k][den], dennow, bm->agingVERT[sp][cohort][stock_id][DEN_id], AGEnewden[sp][cohort][k][ij], spSTOCKprop[stock_id][cohort] / AGE_stock_struct_prop[sp][cohort][stock_id]);
								fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, denratio: %e, snratio: %e, rnratio: %e\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, bm->boxes[ij].tr[k][den] / (dennow + small_num), bm->boxes[ij].tr[k][sn] / snnow, bm->boxes[ij].tr[k][rn] / rnnow);
							}


							/* For those groups where the age class is less than a year long, for
							those age records where there would be a "zero" entry (the individuals
							aging out to the next phase already) keep the structural and reserve
							weights of the previous members for record keeping purposes (avoid
							zigzag netcdf files). This should have little effect on the aging calcs
							as multiple by density (very close to zero) so negligible effect
							when are actually aging things rather than "fiddling with zeros" */
							if(sp_AgeSize < 1 && bm->boxes[ij].tr[k][sn] < bm->min_pool * 10.0)
								bm->boxes[ij].tr[k][sn] = snnow;
							if(sp_AgeSize < 1 && bm->boxes[ij].tr[k][rn]< bm->min_pool * 10.0)
								bm->boxes[ij].tr[k][rn] = rnnow;

							/* Note that age distributions have already been updated in Vertebrate_Reproduction */
						}

					}
				}
			}


			if(sp == bm->which_check){
				double grandTotal = 0.0;
				for(cohort=0; cohort<bm->K_num_cohorts; cohort++){

					totalDen = 0.0;
					den = FunctGroupArray[sp].NumsTracers[cohort];

					for(ij=0; ij<bm->nbox; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							diff = bm->wcnz - bm->boxes[ij].nz;
							for(k=0; k<bm->boxes[ij].nz; k++){
								totalDen += bm->boxes[ij].tr[k][den];
							}
						}
					}

					grandTotal += totalDen;
					//fprintf(llogfp, "Update_Aged_Cohort %s;%d = %e\n", bm->spNAME[sp], cohort, totalDen);
				}

				//fprintf(llogfp, "Update_Aged_Cohort %s = %e\n", bm->spNAME[sp], grandTotal);
			}

			/* Reset update */
			bm->SP_prms[sp][need_matupdate_id] = 0;
		}
	}

	if(do_debug)
		Check_Gape(bm,llogfp);

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to prepare for aging (if done after process is begun then can
 *	have zero entries so update fails as not completed again up so can't
 *	determine correct distribution.
 *
 *****************************************************************************/
void Prepare_Age_Distrib(MSEBoxModel *bm, int sp, FILE *llogfp)
{
	int ij = 0, k = 0, stock_id = 0, diff = 0, relk = 0, sp_stock_type = 0, cohort = 0, age_mat = 0,
		den = 0, maxstock = 0, sp_mignum = 0;
	double sp_AgeSize = 0, sp_AgeClassSize = 0;

	sp_AgeClassSize = bm->SP_prms[sp][AgeClassSize_id];
	sp_AgeSize = bm->SP_prms[sp][AgeClassSize_id];
	maxstock = (int)(bm->SP_prms[sp][numstock_id]);
	sp_mignum = (int)(bm->SP_prms[sp][num_migrate_id]);
	age_mat = (int)(bm->SP_prms[sp][age_mat_id]);

	/* Initialise */
	for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
		totden[sp][cohort] = 0;
		for(k=0; k<maxstock; k++){
			AGE_stock_struct_prop[sp][cohort][k] = 0;
		}
		for(k=0; k<bm->wcnz; k++){
			for(ij=0; ij<bm->nbox; ij++){
				AGEnewden[sp][cohort][k][ij] = 0.0;
			}
		}
	}

	/* Get spatial distributions */
	for(ij=0; ij<bm->nbox; ij++){
		if(bm->boxes[ij].type != BOUNDARY){
			diff = bm->wcnz - bm->boxes[ij].nz;
			for(k=0; k<bm->boxes[ij].nz; k++){
				/* Determine relative depth */
				relk = k + diff;

				/* Identify the stock under consideration */
				sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
				switch(sp_stock_type){
				case horiz_only:
					stock_id = bm->stock_struct[ij][sp] - 1;
					break;
				case vert_only:
					stock_id = bm->v_stock_struct[relk][sp] - 1;
					break;
				case mixed_stock:
					stock_id = (bm->stock_struct[ij][sp] - 1) +
						(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
					break;
				default:
					quit("No such stock structure case (%d) defined. Recode\n");
					break;
				}

				/* Update density and current stock distribution */
				for(cohort=0; cohort<bm->K_num_cohorts; cohort++){

					den = FunctGroupArray[sp].NumsTracers[cohort];

					totden[sp][cohort] += bm->boxes[ij].tr[k][den];
					AGE_stock_struct_prop[sp][cohort][stock_id] += bm->boxes[ij].tr[k][den];

					/* Begin constructing spatial distribution */
					AGEnewden[sp][cohort][k][ij] = bm->boxes[ij].tr[k][den];
				}
			}
		}
	}

//	for(cohort = 0; cohort < bm->K_num_cohorts; cohort++){
//		fprintf(llogfp, "Prepare_Age_Distrib. %s:%d, totden[%d][%d] = %e\n",bm->spNAME[sp], cohort, sp, cohort, totden[sp][cohort]);
//	}

	/* Normalise distributions */
	for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
		for(ij=0; ij<bm->nbox; ij++){
			for(k=0; k<bm->boxes[ij].nz; k++){
				AGEnewden[sp][cohort][k][ij] /= totden[sp][cohort];
			}
		}
	}

	/* Get stock structure */
	for(k=0; k<maxstock; k++){
		for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
			AGE_stock_struct_prop[sp][cohort][k] /= totden[sp][cohort];
			if(!AGE_stock_struct_prop[sp][cohort][k])
				AGE_stock_struct_prop[sp][cohort][k] = small_num;
		}
	}

	return;
}

/**************************************************************************//**
 *	Routine to calculate spawning stock size when multiple stocks per group
 *
 *****************************************************************************/
void Determine_Stock_Prop(MSEBoxModel *bm, int sp, int maxstock_id, int who_call, double *remnant, FILE *llogfp)
{
	int n = 0, stock_id = 0;
	double scale = 0, amt = 0;

	for(n=0; n<maxstock_id; n++)
		stock_prop[sp][n] = 0.0;

	for(n=0; n<bm->K_num_cohorts; n++){
		/* If spawning return only spawners in population */
		if(!who_call)
			scale = 1.0;
		else
			scale = bm->scaled_FSPB[sp][n];

		for(stock_id=0; stock_id<maxstock_id; stock_id++){
			stock_prop[sp][stock_id] += bm->stock_struct_prop[sp][n][stock_id] * scale;
		}
	}

	/* Find total amount */
	amt = 0;
	for(n=0; n<maxstock_id; n++)
		amt+= stock_prop[sp][n];

	*remnant = amt;

	/* Error tracking *
	if((bm->debug == debug_age) && ((sp == bm->which_check) || (sp == bm->move_check)) && (bm->dayt > bm->checkstart)){
		for(n=0; n<maxstock_id; n++){
			fprintf(llogfp,"%s stock%d %e\n",
				bm->spNAME[sp], n, stock_prop[sp][n]);
		}
	}
	*/
	return;
}

