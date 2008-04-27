/************************************************************************************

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


/**************************************************************************
Vertebrates assessing environment as refuge so can adjust availability
parameters according during feeding. 

Pelagic fish, pelagic sharks, pinnipeds, whales and seabirds are assumed
to be habitat independent, whereas some demersal fish and sharks have differing 
habitat requirements with maturity state
**/

void Vertebrate_Assess_Enviro(MSEBoxModel *bm, int guildcase, int boxin, double **cover_info, 
							  double cdepth, FILE *llogfp)
{
	double Kcov_juv = 0, Bcov_juv = 0, Kcov_ad = 0, Bcov_ad = 0, cover = 0, end_date = 0, BEDmultA = 0, BEDmultB = 0, 
		BEDstart = 0, BEDperiod = 0;
	int sp_likeREEF = 0, sp_likeFLAT = 0, sp_likeCANYON = 0, sp_likeBFS = 0, sp_likeBFD = 0, sp_likeSG = 0, 
		sp_likeMA = 0, stage = 0, kij = 0, i = 0, now_change = 0, past_change = 0, sp_likeBFF = 0, sp_likeSOFT = 0,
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
			if( Box_degradedi[boxin] && (cdepth < -250) && bm->flagdegrade && (bm->dayt >= BEDchange[kij][0][start_id]) && (BEDchange[kij][0][start_id] != 0) ){
				for(i=0; i<BEDchange_max_num; i++){
					if( bm->dayt >= BEDchange[kij][i][start_id])
						now_change = i;
				}
				end_date = (BEDchange[kij][now_change][start_id] + BEDchange[kij][now_change][period_id]);
				past_change = now_change - 1;
				BEDmultA = BEDchange[kij][now_change][mult_id];
				if(now_change > 0)
					BEDmultB = BEDchange[kij][past_change][mult_id];
				else
					BEDmultB = 1;
				BEDstart = BEDchange[kij][now_change][start_id];
				BEDperiod = BEDchange[kij][now_change][period_id] + small;
				
				if( end_date < bm->dayt ){
					/* Change over */
					BED_scale[kij] = BEDmultA;
				} else {
					/* Change still underway - calculate scaling based on time elapsed
					since change started */
					if( BEDmultA >= BEDmultB ){
						BED_scale[kij] = BEDmultB + (BEDmultA - BEDmultB) * (bm->dayt - BEDstart) / BEDperiod;
					} else {
						BED_scale[kij] = BEDmultB - (BEDmultB - BEDmultA) * (bm->dayt - BEDstart) / BEDperiod;
					}
				} 
			} else {
				BED_scale[kij] = 1.0;
			}
		}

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

/*******************************************************************************************
Determine handling and search times for fish feeding
*/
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

/********************************************
Calculate amount of available forage from vertebrate prey 
*/
void Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SN, 
				double *availfish, double ***SP)
{
	double eatthis = 0, step1 = 0, initavailfish = 0, initstep1 = 0, fish_available = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, maxstock_id = 0, prey_stock_type = 0,
		preystock = 0, diff = 0, relk = 0; 
	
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

				if(bm->SP_prms[prey][flag_id] && (SP[prey][preychrt][DEN_id] > 0) && (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0)){
					if(SP[prey][preychrt][SN_id] >= bm->SP_prms[guildcase][KLP_id]*SN){
						if(SP[prey][preychrt][SN_id] <= bm->SP_prms[guildcase][KUP_id]*SN){
							
							initavailfish = (fish_available);

							step1 = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage] * bm->refuge_status[prey][boxin][preyage];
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

							eatthis =  step1 * ((SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small));
							fish_available += eatthis;

							/**/
							assert((_finite(fish_available)));				

							if(!(_finite(fish_available))){
								fprintf(llogfp,"pred: %s, availfish: %e (%e), chrtstage: %d, prey: %s, preychrt: %d, bm->cell_vol: %e, preySN: %e, preyRN: %e, preyDEN: %e, preyBiom: %e\n",
									bm->spNAME[guildcase], fish_available, initavailfish, chrtstage, bm->spNAME[prey], preychrt, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id], ((SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small)));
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

	return;

}

					
/*********************************************
Partition the total grazing of vertebrates amongst the prey cohorts 
*/
void Partition_grazed_fish(MSEBoxModel *bm, int guildcase, int chrt, double SN, 
						   double availfish, double grazedfish, double ***SP, FILE *llogfp)
{
	double ratio = 0, eatthis = 0, step1 = 0, initval_eaten = 0, initratio = 0, initeatthis = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, maxstock_id = 0, prey_stock_type = 0,
		preystock = 0, diff = 0, relk = 0;
	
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
				quit("No such stock structure case (%d) defined. Recode\n");
				break;
			}


			if(bm->SP_prms[prey][flag_id] && (SP[prey][preychrt][DEN_id] > 0.0) && (bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] > 0.0)){
				if(SP[prey][preychrt][SN_id] >= bm->SP_prms[guildcase][KLP_id]*SN){
					if(SP[prey][preychrt][SN_id] <= bm->SP_prms[guildcase][KUP_id]*SN){

						initval_eaten = bm->VERT_PREYeaten[prey][preychrt];

						eatthis = bm->pSPVERTeat[guildcase][prey][chrtstage][preyage] * pSTOCK[prey][preystock][preyage] * bm->refuge_status[prey][boxin][preyage] * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) * SP[prey][preychrt][DEN_id] / (bm->cell_vol + small);

						if(!(_finite(eatthis))){
							printf("Time: %e, box-%d-%d %s-%d eating %e %s-%d (pEAT: %e, pSTOCK: %e, refuge_status: %e, sn: %e, rn: %e, den: %e, vol: %e, small: %e\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrtstage, eatthis, bm->spNAME[prey], preyage, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id], bm->cell_vol, small);
						}
						assert((_finite(eatthis)));				
						
						initeatthis = eatthis;

						ratio = eatthis / (availfish + small);					
						
						initratio = ratio;

						step1 = grazedfish * ratio * bm->cell_vol / (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id] + small);
						
						bm->VERT_PREYeaten[prey][preychrt] += step1;

						/**/
						if(!(_finite(bm->VERT_PREYeaten[prey][preychrt]))){
							fprintf(llogfp,"t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e (%e), availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e (%e), bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n", 
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrt, preychrt, step1, bm->spNAME[prey], preychrt,
								bm->VERT_PREYeaten[prey][preychrt], initval_eaten, eatthis, initeatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, initratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
							quit("t: %e, b: %d, l: %d, pred: %s, chrt: %d, preychrt: %d, eats: %e of %seaten[%d]: %e (%e), eatthis: %e, availfish: %e, pSPVERTeat: %e, pSTOCK: %e, refuge_status: %e, grazedfish: %e, ratio: %e, bm->cell_vol: %e, SN: %e, RN: %e, DEN: %e\n", 
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guildcase], chrt, preychrt, step1, bm->spNAME[prey], preychrt,
								bm->VERT_PREYeaten[prey][preychrt], initval_eaten, eatthis, availfish, bm->pSPVERTeat[guildcase][prey][chrtstage][preyage], pSTOCK[prey][preystock][preyage], bm->refuge_status[prey][boxin][preyage], grazedfish, ratio, bm->cell_vol, SP[prey][preychrt][SN_id], SP[prey][preychrt][RN_id], SP[prey][preychrt][DEN_id]);
						}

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

/********************************************
Calculate amount of available catch from vertebrate prey 
*/
void Avail_Catch(MSEBoxModel *bm, int guildcase, int chrt, double SN, double *availcatch, double ***SP, FILE *llogfp)
{
	double eatthis = 0, step1 = 0, catch_available = 0;
	int prey = 0, preyage = 0, boxin = 0, chrtstage = 0, preychrt = 0, fleet = 0;
	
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
						eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) / (bm->cell_vol + small);
						catch_available += eatthis;

						/**/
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
	
	return;

}

					
/*********************************************
Partition the total grazing of vertebrates on catch amongst the species caughttemp 
*/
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
						eatthis = step1 * (SP[prey][preychrt][SN_id] + SP[prey][preychrt][RN_id]) / (bm->cell_vol + small);
						ratio = eatthis / (availcatch + small);
						for(fleet=0; fleet<bm->K_num_fisheries; fleet++){
							ratioA[fleet] = bm->FCcaughttemp[prey][fleet][preychrt] * bm->pFLEET[guildcase][fleet] / (step1 + small);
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

/**********************************
Respiration (basal) for vertebrates 
*/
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
	*respire = restresp * Dens;

	return;
		
}

/************************************************
Partition vertebrate weight between reserve and structural pools
*/
void Partition_wgt(int sp, double pR_SP, double SN, double RN, double *FRC_sp, FILE *llogfp)
{
/* Calculates fraction of net weight change to be assigned to structural 
weight change. The larger pR_SP the more fish "concentrates" on
replenishing reserves rather than structural growth when underweight. */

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

/***************************************************
Natural and implicit predation mortality for vertebrates
*/
void Vert_mortality(MSEBoxModel *bm, int guildcase, int chrt, double SN, double Biom, double Dens, 
					double Wgt, double *mort, double *waste, FILE *llogfp)
{
	double mL = 0, mQ = 0, FSBDR = 0, loadFSB = 0, loadFFDS = 0, SPtoSB = 0, SPtoFDS = 0, SBtoDR = 0, FDStoDR = 0, 
		opt_cond = 0, starving = 0, nat_mort = 0, pred_mort = 0, nums = 0;
	int age_mat = (int)(bm->SP_prms[guildcase][age_mat_id]);

	FSBDR = bm->SP_prms[guildcase][FSBDR_id];
	
	if(chrt < age_mat){
		mL = bm->SP_prms[guildcase][jmL_id];
		mQ = bm->SP_prms[guildcase][jmQ_id];
	} else {
		mL = bm->SP_prms[guildcase][mL_id];
		mQ = bm->SP_prms[guildcase][mQ_id];
	}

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
	starving = mStarve * (Kthreshm * opt_cond - Wgt) / opt_cond;
	if(starving < 0.0)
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

	/*if(guildcase == SHD_id)
		fprintf(llogfp, "time: %e, sp: %d, nat_mort (st: %e, mL: %e, mQ: %e): %e, pred_mort: %e\n", 
			bm->dayt, guildcase, starving* nums, mL*nums, mQ*nums*nums, nat_mort, pred_mort);
	*/
	return;

}		 	
							  
/**************************************************************************
Top level handling of vertebrates - putting all repetitive calls and assignments here
instead of WaterColumnBox and EpibenthicBox()
*/
void Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id,
						  double PB_DL, double PB_DR, double BB_DL, double BB_DR, 
						  double sDLscale, double sDRscale, double sDCscale, 
						  double BO, double BD, double BC, double MBsed, 
						  double DLsed, double DRsed, double DCsed, double *totSP, 
						  double *spPREYinfo, double *spGRAZEinfo, double ***spSPinfo, 
						  double **spSPgrazeLive, double ***spSPgrow, double **spSPdead)
{
	double TotSP = 0, E1_sp = 0, E2_sp = 0, E3_sp = 0, E4_sp = 0, avail_BB = 0, KDEP_sp = 0, PB_scale = 0, BB_scale = 0,
		VGrowth = 0, VGrazelive = 0, FRC_V = 0, Vtotchrt = 0, Vmortality = 0, VreleaseNHchrt = 0, VprodDLchrt = 0,
		VprodDRchrt = 0;
	int flag_sp = 0, active_sp = 0, predcase_sp = 0, cohort = 0, sp;
	int do_level = 0;
	int	ncohorts = bm->K_num_cohorts;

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
			Prey_Avail(guildcase, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_sp, sDLscale, 
				sDRscale, sDCscale, spPREYinfo, &avail_BB);		
		else
			avail_BB = 0.0;
				
		/* Do fish feeding and mortality processes */
		for(cohort=0; cohort<ncohorts; cohort++) {
			if( (spSPinfo[guildcase][cohort][SN_id] > bm->min_pool) && (spSPinfo[guildcase][cohort][DEN_id] > bm->min_dens) ) {

				/* Note that only non-vertebrate prey read in here, vertebrate prey
				dealt with directly in the Vertebrate_Activities() subroutine */

				Vertebrate_Activities(bm, llogfp, guildcase, spSPinfo[guildcase][cohort][SN_id], 
					spSPinfo[guildcase][cohort][RN_id],	spSPinfo[guildcase][cohort][DEN_id], 
					predcase_sp, cohort, E1_sp, E2_sp, E3_sp, E4_sp, KDEP_sp, PB_scale, avail_BB * BB_scale, 
					PB_DL, PB_DR, BB_DL, BB_DR, spPREYinfo, spGRAZEinfo, spSPinfo, &VGrowth, &VGrazelive,
					&FRC_V, &Vtotchrt, &Vmortality, &VreleaseNHchrt, &VprodDLchrt, &VprodDRchrt);
				spSPgrazeLive[guildcase][cohort] = VGrazelive;
				spSPgrow[guildcase][cohort][SN_id] = FRC_V * VGrowth;
				spSPgrow[guildcase][cohort][RN_id] = VGrowth - FRC_V * VGrowth;
				spSPdead[guildcase][cohort] += Vmortality;
				TotSP += Vtotchrt;
				
				bm->DetritusProd[wc_id][DLdet_id] += VprodDLchrt;
				bm->DetritusProd[wc_id][DRdet_id] += VprodDRchrt;
				bm->NutsProd[wc_id][NH_id] += VreleaseNHchrt;
				
				/* Update global fluxes */
				bm->DetritusProdGlobal[level_id][wc_id][DLdet_id] += VprodDLchrt;
				bm->DetritusProdGlobal[level_id][wc_id][DRdet_id] += VprodDRchrt;
				bm->NutsProdGlobal[level_id][wc_id][NH_id] += VreleaseNHchrt;

				for(sp=0; sp<nprey_id; sp++){
					bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
					bm->INVERT_PREYeatenGlobal[level_id][sp] += GRAZEinfo[sp];
				}

				/* Diagnostic information storage */
				bm->DebugInfo[guildcase][level_id][DiagnostNH_id] += VreleaseNHchrt;
				bm->DebugInfo[guildcase][level_id][DiagnostDL_id] += VprodDLchrt - spGRAZEinfo[DLinv_id];
				bm->DebugInfo[guildcase][level_id][DiagnostDR_id] += VprodDRchrt - spGRAZEinfo[DRinv_id];
				bm->DebugInfo[guildcase][level_id][DiagnostDLsed_id] += - spGRAZEinfo[DLsedinv_id];
				bm->DebugInfo[guildcase][level_id][DiagnostDRsed_id] += - spGRAZEinfo[DRsedinv_id];
			} else {
				spSPgrow[guildcase][cohort][SN_id] = 0.0;
				spSPgrow[guildcase][cohort][RN_id] = 0.0;
				spSPdead[guildcase][cohort] += 0.0;
				spSPgrazeLive[guildcase][cohort] = 0.0;
			}
		}
	} else {
		TotSP = 0.0;
		
		for(cohort=0; cohort<ncohorts; cohort++) {
			spSPgrow[guildcase][cohort][SN_id] = 0.0;
			spSPgrow[guildcase][cohort][RN_id] = 0.0;
			spSPdead[guildcase][cohort] += 0.0;
			spSPgrazeLive[guildcase][cohort] = 0.0;

			if(flag_sp)
				TotSP += (spSPinfo[guildcase][cohort][SN_id]+spSPinfo[guildcase][cohort][RN_id]) * 
					spSPinfo[guildcase][cohort][DEN_id] / bm->cell_vol;
		}			
	}

	totSP[guildcase] = TotSP;

	return;

}

/***************************************************************************
Vertebrate activity routine (i.e. growth, feeding, mortality etc)
*/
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
		sp_CLEAR = 0, eatfish = 0, FDGDR_sp = 0, eatrefdet = 0, eatBact = 0, sp_GrazeLive = 0,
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
		C_sp = bm->C_spVERT[guildcase][chrt]/86400.0;
		mum_sp = bm->mum_spVERT[guildcase][chrt]/86400.0;
	} else {
		C_sp = (SN + RN) * bm->C_spVERT[guildcase][chrt]/86400.0;
		mum_sp = (SN + RN) * bm->mum_spVERT[guildcase][chrt]/86400.0;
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

	if(sp_spawn_now)
		sp_mat_pcnt = bm->FSPB[guildcase][chrt];
	else
		sp_mat_pcnt = 0.0;
	
	/* Local biomass for the cohort */
	Weight = SN + RN;
	Density = NUMS / bm->cell_vol;
	Biomass = Weight * Density;

	//fprintf(llogfp, "%s, in box: %d, SN: %e, RN: %e, NUMS: %e, bm->cell_vol: %e, Density: %e, Biomass: %e, Weight: %e, Density: %e\n",
	// bm->spNAME[guildcase], bm->current_box, SN, RN, NUMS, bm->cell_vol, Density, Biomass, Weight, Density);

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

	Eat(bm, llogfp, predcase, guildcase, chrt, Density, &sp_CLEAR, C_sp, mum_sp, KL_sp, KU_sp, 
		vl_sp, ht_sp, E1_sp, E2_sp, E3_sp, E4_sp, KDEP_sp, sp_feed_while_spawn, sp_spawn_now, 
		sp_mat_pcnt, spPREYinfo, spGRAZEinfo, &sp_GrazeLive);

	eatfish = GRAZEinfo[availfish_id];
	eatcatch = GRAZEinfo[availcatch_id];

	if(fisheater)
		Partition_grazed_fish(bm, guildcase, chrt, SN, preyfish, eatfish, spSPinfo, llogfp);
	if(catcheater)
		Partition_grazed_catch(bm, guildcase, chrt, SN, preycatch, eatcatch, spSPinfo, llogfp);

	eatBactPB = (spGRAZEinfo[DLinv_id] * bact_DL / (spPREYinfo[DLinv_id] + small)
		+ spGRAZEinfo[DRinv_id] * bact_DR / (spPREYinfo[DRinv_id] + small)) * PB_scale;
	eatBactBB = (spGRAZEinfo[DLsedinv_id] * sedbact_DL / (spPREYinfo[DLsedinv_id] + small)
		+ spGRAZEinfo[DRsedinv_id] * sedbact_DR / (spPREYinfo[DRsedinv_id] + small)) * BB_scale;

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

	sp_GrazeLive += eatBact;

	/**/
	if(_isnan(sp_GrazeLive)){
		fprintf(llogfp, "%s, sp_GrazeLive: %e, spGRAZEinfo[DCsedinv_id]: %e, spGRAZEinfo[DCinv_id]: %e, eatfish: %e, eatcatch: %e, eatBact: %e\n",
			bm->spNAME[guildcase], sp_GrazeLive, spGRAZEinfo[DCsedinv_id], spGRAZEinfo[DCinv_id], eatfish, eatcatch, eatBact);
		for(i=0; i<nprey_id; i++)
			fprintf(llogfp,"%s grazes on %s = %e\n", bm->spNAME[guildcase], bm->spNAME[i], spGRAZEinfo[i]);
	}
	/**/

	eatlabdet = spGRAZEinfo[DLsedinv_id] + spGRAZEinfo[DLinv_id];
	eatrefdet = spGRAZEinfo[DRsedinv_id] + spGRAZEinfo[DRinv_id];

	*GrazeLive = sp_GrazeLive;
	sp_Growth = E1_sp * (sp_GrazeLive - sp_GrazePlant) + E2_sp * sp_GrazePlant + E3_sp * eatlabdet + E4_sp * eatrefdet;
					
	if(flagresp){
		Fish_respiration(bm, guildcase, SN, RN, Density, &Resp);
	} else {
		Resp = 0.0; /* Turning off respiration means the fish model
					is essentially/very similar to a Deriso-Schnute */
	}
				
	*Growth = (sp_Growth - Resp) / (Density + small);
	Partition_wgt(guildcase, pR_sp, SN, RN, &FRC_sp, llogfp);
	*FRCsp = FRC_sp;

	/**/
	assert((_finite(*Growth)));
	if(!(_finite(*Growth))){
		fprintf(llogfp, "%s, Growth: %e, Resp: %e, Density: %e\n", bm->spNAME[guildcase], sp_Growth, Resp, Density);
		for(i=0; i<nprey_id; i++)
			fprintf(llogfp,"%s grazes on %s = %e\n", bm->spNAME[guildcase], bm->spNAME[i], spGRAZEinfo[i]);
	}
	/**/

	Vert_mortality(bm, guildcase, chrt, SN, Biomass, Density, Weight, &sp_Mortality, &sp_Wastes, llogfp);
	Mort_biomass = sp_Mortality * Weight / bm->cell_vol;

	*Mort = sp_Mortality;
	*ReleaseNH = Mort_biomass * (1.0 - FDM_sp) + sp_GrazeLive * (1.0 - E1_sp) * (1.0 - FDG_sp) 
		+ sp_GrazePlant * (1.0 - E2_sp) * (1.0 - FDG_sp) + eatlabdet * (1.0 - E3_sp) * (1.0 - FDGDL_sp) 
		+ eatrefdet * (1.0 - E4_sp) * (1.0 - FDGDR_sp) + Resp;
	*ProdnDL = (sp_GrazeLive * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp
		+ eatlabdet * (1.0 - E3_sp) * FDGDL_sp + eatrefdet * (1.0 - E4_sp) * FDGDR_sp 
		+ Mort_biomass * FDM_sp) * FDL_sp;
	*ProdnDR = (sp_GrazeLive * (1.0 - E1_sp) * FDG_sp + sp_GrazePlant * (1.0 - E2_sp) * FDG_sp
		+ eatlabdet * (1.0 - E3_sp) * FDGDL_sp + eatrefdet * (1.0 - E4_sp) * FDGDR_sp 
		+ Mort_biomass * FDM_sp) * (1.0 - FDL_sp) + sp_Wastes;

	/**/
	assert((_finite(*ReleaseNH)));
	if(!(_finite(*ReleaseNH)) || !(_finite(*Mort))){
		fprintf(llogfp, "%s, Growth: %e, GrazeLive: %e, FRCsp: %e, Tot_sp: %e, Mort: %e (%e), ReleaseNH: %e, ProdnDL: %e, ProdnDR: %e\n",
			bm->spNAME[guildcase], *Growth, *GrazeLive, *FRCsp, *Tot_sp, *Mort, Mort_biomass, *ReleaseNH, *ProdnDL, *ProdnDR);
		fprintf(llogfp, "%s Density: %e, sp_Growth: %e, E1_sp: %e, sp_GrazeLive: %e, E2_sp: %e, sp_GrazePlant: %e, E3_sp: %e, eatlabdet: %e, E4_sp: %e, eatrefdet: %e, Resp: %e\n",
			bm->spNAME[guildcase], Density, sp_Growth, E1_sp, sp_GrazeLive, E2_sp, sp_GrazePlant, E3_sp, eatlabdet, E4_sp, eatrefdet, Resp);
		for(i=0; i<nprey_id; i++)
			fprintf(llogfp,"%s grazes on %s = %e\n", bm->spNAME[guildcase], bm->spNAME[i], spGRAZEinfo[i]);
	}
	/**/

	return;
}

/**************************************************************************
Vertebrate reproductive subroutines
*/

double Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp)
{
/* Returns the amount (C) spawned by an individual */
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


void Vertebrate_Reproduction(MSEBoxModel *bm, double *Pool, int wclayer, int maxdeep, int totaldeep, int nz, 
							 FILE *llogfp)
{
/* Note that spawning and recruitment are envisaged as working like:
1. Is date = to date spawn/mate? (Time_Spawn)
2  Young spend Recruit_Time days in gestation + weaning or as larvae in the plankton
3  After day (Time_Spawn + Recruit_Time) then for the next Recruit_Period days 
recruits come in with a density from vector KDENR (one entry for each day of
the recruit period) - i.e. at the very least those represented explicitly 
are the young individuals with almsot adult behvaiour adult like behaviour 
(so born or settled etc etc no zygotes etc).

  Note: that also added a little variation to this by adding random number
  to Time_Spawn (+/-14days) and Recruit_Time (+/- 5 days)
*/

	int Dayj = 0, cohort = 0, num_cohorts = 0, species = 0, flagSP = 0, recruit_sp = 0, spmig = 0, ij = 0, migi = 0, 
		sp_active = 0, layerk = 0, diffdeep = 0, k = 0, i = 0, sp_need_update = 0, need_update = 0, fished_chrt = 0,
		flagdem = 0, localised_recruit = 0, flagmother = 0, stock_id = 0, maxstock_id = 0, do_debug = 0, nc = 0,
		sp_stock_type = 0, this_none_left = 0, last_none_left = 0, diff = 0, relk = 0, pid = 0, recruit_outside = 0,
		envforceid = 0, tsrecruitid = 0, vids = 0, vidr = 0, vidd = 0, age_mat = 0, need_recupdate = 0, sp_ddepend_move = 0,
		senesce_on = 0, recruiting_now = 0, need_matupdate = 0, spmigrate = 0, ok_to_go_on = 0, sp_q10eff = 0,
		juv_mig_status = 0, adult_mig_status = 0, update_as_normal = 0, migstock_id = 0, mxk = 0;
	double TotSpawn = 0, lostden = 0, dennow = 0, CHLa = 0, KSPA_sp = 0, FSP_sp = 0, enviro_force = 0,coming_SPden = 0,
		BHalpha_sp = 0, temprec = 0, BHbeta_sp = 0, KWSR_sp = 0, KWRR_sp = 0, recover_mult_sp = 0, recover_start_sp = 0,
		PP_sp = 0, sp_log_mult = 0,	p_ageup = 0, recruitSPden = 0, recruitSPsn = 0, recruitSPrn = 0, plankton = 0,
		step1 = 0, step2 = 0, KDENR_sp = 0, sumnzj1 = 0, sumnzj2 = 0, vertdistrib = 0, temp_sensitive_sp = 0, yoysum = 0,
		Ralpha_sp = 0, Rbeta_sp = 0, starting_num = 0, new_num = 0, sp_AgeSize = 0, mignum = 0, MigIndSpawn = 0, amt = 0,
		mignum_actual = 0, sp_AgeClassSize = 0, min_spawntemp_sp = 0, max_spawntemp_sp = 0;
	
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;

	if(verbose > 1)
		printf("Doing vertebrate reproduction\n");
	
/*******************************************************************************
Get initial values for vertebrate vectors
*/
	VERTinfo[FPL_id][0][SN_id] = Pool[Planktiv_L_Fish1_StructN_i];
	VERTinfo[FPL_id][1][SN_id] = Pool[Planktiv_L_Fish2_StructN_i];
	VERTinfo[FPL_id][2][SN_id] = Pool[Planktiv_L_Fish3_StructN_i];
	VERTinfo[FPL_id][3][SN_id] = Pool[Planktiv_L_Fish4_StructN_i];
	VERTinfo[FPL_id][4][SN_id] = Pool[Planktiv_L_Fish5_StructN_i];
	VERTinfo[FPL_id][5][SN_id] = Pool[Planktiv_L_Fish6_StructN_i];
	VERTinfo[FPL_id][6][SN_id] = Pool[Planktiv_L_Fish7_StructN_i];
	VERTinfo[FPL_id][7][SN_id] = Pool[Planktiv_L_Fish8_StructN_i];
	VERTinfo[FPL_id][8][SN_id] = Pool[Planktiv_L_Fish9_StructN_i];
	VERTinfo[FPL_id][9][SN_id] = Pool[Planktiv_L_Fish10_StructN_i];
	VERTinfo[FPL_id][0][RN_id] = Pool[Planktiv_L_Fish1_ResN_i];
	VERTinfo[FPL_id][1][RN_id] = Pool[Planktiv_L_Fish2_ResN_i];
	VERTinfo[FPL_id][2][RN_id] = Pool[Planktiv_L_Fish3_ResN_i];
	VERTinfo[FPL_id][3][RN_id] = Pool[Planktiv_L_Fish4_ResN_i];
	VERTinfo[FPL_id][4][RN_id] = Pool[Planktiv_L_Fish5_ResN_i];
	VERTinfo[FPL_id][5][RN_id] = Pool[Planktiv_L_Fish6_ResN_i];
	VERTinfo[FPL_id][6][RN_id] = Pool[Planktiv_L_Fish7_ResN_i];
	VERTinfo[FPL_id][7][RN_id] = Pool[Planktiv_L_Fish8_ResN_i];
	VERTinfo[FPL_id][8][RN_id] = Pool[Planktiv_L_Fish9_ResN_i];
	VERTinfo[FPL_id][9][RN_id] = Pool[Planktiv_L_Fish10_ResN_i];
	VERTinfo[FPL_id][0][DEN_id] = Pool[Planktiv_L_Fish1_Nums_i];
	VERTinfo[FPL_id][1][DEN_id] = Pool[Planktiv_L_Fish2_Nums_i];
	VERTinfo[FPL_id][2][DEN_id] = Pool[Planktiv_L_Fish3_Nums_i];
	VERTinfo[FPL_id][3][DEN_id] = Pool[Planktiv_L_Fish4_Nums_i];
	VERTinfo[FPL_id][4][DEN_id] = Pool[Planktiv_L_Fish5_Nums_i];
	VERTinfo[FPL_id][5][DEN_id] = Pool[Planktiv_L_Fish6_Nums_i];
	VERTinfo[FPL_id][6][DEN_id] = Pool[Planktiv_L_Fish7_Nums_i];
	VERTinfo[FPL_id][7][DEN_id] = Pool[Planktiv_L_Fish8_Nums_i];
	VERTinfo[FPL_id][8][DEN_id] = Pool[Planktiv_L_Fish9_Nums_i];
	VERTinfo[FPL_id][9][DEN_id] = Pool[Planktiv_L_Fish10_Nums_i];
	
	VERTinfo[FPS_id][0][SN_id] = Pool[Planktiv_S_Fish1_StructN_i];
	VERTinfo[FPS_id][1][SN_id] = Pool[Planktiv_S_Fish2_StructN_i];
	VERTinfo[FPS_id][2][SN_id] = Pool[Planktiv_S_Fish3_StructN_i];
	VERTinfo[FPS_id][3][SN_id] = Pool[Planktiv_S_Fish4_StructN_i];
	VERTinfo[FPS_id][4][SN_id] = Pool[Planktiv_S_Fish5_StructN_i];
	VERTinfo[FPS_id][5][SN_id] = Pool[Planktiv_S_Fish6_StructN_i];
	VERTinfo[FPS_id][6][SN_id] = Pool[Planktiv_S_Fish7_StructN_i];
	VERTinfo[FPS_id][7][SN_id] = Pool[Planktiv_S_Fish8_StructN_i];
	VERTinfo[FPS_id][8][SN_id] = Pool[Planktiv_S_Fish9_StructN_i];
	VERTinfo[FPS_id][9][SN_id] = Pool[Planktiv_S_Fish10_StructN_i];
	VERTinfo[FPS_id][0][RN_id] = Pool[Planktiv_S_Fish1_ResN_i];
	VERTinfo[FPS_id][1][RN_id] = Pool[Planktiv_S_Fish2_ResN_i];
	VERTinfo[FPS_id][2][RN_id] = Pool[Planktiv_S_Fish3_ResN_i];
	VERTinfo[FPS_id][3][RN_id] = Pool[Planktiv_S_Fish4_ResN_i];
	VERTinfo[FPS_id][4][RN_id] = Pool[Planktiv_S_Fish5_ResN_i];
	VERTinfo[FPS_id][5][RN_id] = Pool[Planktiv_S_Fish6_ResN_i];
	VERTinfo[FPS_id][6][RN_id] = Pool[Planktiv_S_Fish7_ResN_i];
	VERTinfo[FPS_id][7][RN_id] = Pool[Planktiv_S_Fish8_ResN_i];
	VERTinfo[FPS_id][8][RN_id] = Pool[Planktiv_S_Fish9_ResN_i];
	VERTinfo[FPS_id][9][RN_id] = Pool[Planktiv_S_Fish10_ResN_i];
	VERTinfo[FPS_id][0][DEN_id] = Pool[Planktiv_S_Fish1_Nums_i];
	VERTinfo[FPS_id][1][DEN_id] = Pool[Planktiv_S_Fish2_Nums_i];
	VERTinfo[FPS_id][2][DEN_id] = Pool[Planktiv_S_Fish3_Nums_i];
	VERTinfo[FPS_id][3][DEN_id] = Pool[Planktiv_S_Fish4_Nums_i];
	VERTinfo[FPS_id][4][DEN_id] = Pool[Planktiv_S_Fish5_Nums_i];
	VERTinfo[FPS_id][5][DEN_id] = Pool[Planktiv_S_Fish6_Nums_i];
	VERTinfo[FPS_id][6][DEN_id] = Pool[Planktiv_S_Fish7_Nums_i];
	VERTinfo[FPS_id][7][DEN_id] = Pool[Planktiv_S_Fish8_Nums_i];
	VERTinfo[FPS_id][8][DEN_id] = Pool[Planktiv_S_Fish9_Nums_i];
	VERTinfo[FPS_id][9][DEN_id] = Pool[Planktiv_S_Fish10_Nums_i];
	
	VERTinfo[FPO_id][0][SN_id] = Pool[Planktiv_O_Fish1_StructN_i];
	VERTinfo[FPO_id][1][SN_id] = Pool[Planktiv_O_Fish2_StructN_i];
	VERTinfo[FPO_id][2][SN_id] = Pool[Planktiv_O_Fish3_StructN_i];
	VERTinfo[FPO_id][3][SN_id] = Pool[Planktiv_O_Fish4_StructN_i];
	VERTinfo[FPO_id][4][SN_id] = Pool[Planktiv_O_Fish5_StructN_i];
	VERTinfo[FPO_id][5][SN_id] = Pool[Planktiv_O_Fish6_StructN_i];
	VERTinfo[FPO_id][6][SN_id] = Pool[Planktiv_O_Fish7_StructN_i];
	VERTinfo[FPO_id][7][SN_id] = Pool[Planktiv_O_Fish8_StructN_i];
	VERTinfo[FPO_id][8][SN_id] = Pool[Planktiv_O_Fish9_StructN_i];
	VERTinfo[FPO_id][9][SN_id] = Pool[Planktiv_O_Fish10_StructN_i];
	VERTinfo[FPO_id][0][RN_id] = Pool[Planktiv_O_Fish1_ResN_i];
	VERTinfo[FPO_id][1][RN_id] = Pool[Planktiv_O_Fish2_ResN_i];
	VERTinfo[FPO_id][2][RN_id] = Pool[Planktiv_O_Fish3_ResN_i];
	VERTinfo[FPO_id][3][RN_id] = Pool[Planktiv_O_Fish4_ResN_i];
	VERTinfo[FPO_id][4][RN_id] = Pool[Planktiv_O_Fish5_ResN_i];
	VERTinfo[FPO_id][5][RN_id] = Pool[Planktiv_O_Fish6_ResN_i];
	VERTinfo[FPO_id][6][RN_id] = Pool[Planktiv_O_Fish7_ResN_i];
	VERTinfo[FPO_id][7][RN_id] = Pool[Planktiv_O_Fish8_ResN_i];
	VERTinfo[FPO_id][8][RN_id] = Pool[Planktiv_O_Fish9_ResN_i];
	VERTinfo[FPO_id][9][RN_id] = Pool[Planktiv_O_Fish10_ResN_i];
	VERTinfo[FPO_id][0][DEN_id] = Pool[Planktiv_O_Fish1_Nums_i];
	VERTinfo[FPO_id][1][DEN_id] = Pool[Planktiv_O_Fish2_Nums_i];
	VERTinfo[FPO_id][2][DEN_id] = Pool[Planktiv_O_Fish3_Nums_i];
	VERTinfo[FPO_id][3][DEN_id] = Pool[Planktiv_O_Fish4_Nums_i];
	VERTinfo[FPO_id][4][DEN_id] = Pool[Planktiv_O_Fish5_Nums_i];
	VERTinfo[FPO_id][5][DEN_id] = Pool[Planktiv_O_Fish6_Nums_i];
	VERTinfo[FPO_id][6][DEN_id] = Pool[Planktiv_O_Fish7_Nums_i];
	VERTinfo[FPO_id][7][DEN_id] = Pool[Planktiv_O_Fish8_Nums_i];
	VERTinfo[FPO_id][8][DEN_id] = Pool[Planktiv_O_Fish9_Nums_i];
	VERTinfo[FPO_id][9][DEN_id] = Pool[Planktiv_O_Fish10_Nums_i];

	VERTinfo[FVD_id][0][SN_id] = Pool[Pisciv_D_Fish1_StructN_i];
	VERTinfo[FVD_id][1][SN_id] = Pool[Pisciv_D_Fish2_StructN_i];
	VERTinfo[FVD_id][2][SN_id] = Pool[Pisciv_D_Fish3_StructN_i];
	VERTinfo[FVD_id][3][SN_id] = Pool[Pisciv_D_Fish4_StructN_i];
	VERTinfo[FVD_id][4][SN_id] = Pool[Pisciv_D_Fish5_StructN_i];
	VERTinfo[FVD_id][5][SN_id] = Pool[Pisciv_D_Fish6_StructN_i];
	VERTinfo[FVD_id][6][SN_id] = Pool[Pisciv_D_Fish7_StructN_i];
	VERTinfo[FVD_id][7][SN_id] = Pool[Pisciv_D_Fish8_StructN_i];
	VERTinfo[FVD_id][8][SN_id] = Pool[Pisciv_D_Fish9_StructN_i];
	VERTinfo[FVD_id][9][SN_id] = Pool[Pisciv_D_Fish10_StructN_i];
	VERTinfo[FVD_id][0][RN_id] = Pool[Pisciv_D_Fish1_ResN_i];
	VERTinfo[FVD_id][1][RN_id] = Pool[Pisciv_D_Fish2_ResN_i];
	VERTinfo[FVD_id][2][RN_id] = Pool[Pisciv_D_Fish3_ResN_i];
	VERTinfo[FVD_id][3][RN_id] = Pool[Pisciv_D_Fish4_ResN_i];
	VERTinfo[FVD_id][4][RN_id] = Pool[Pisciv_D_Fish5_ResN_i];
	VERTinfo[FVD_id][5][RN_id] = Pool[Pisciv_D_Fish6_ResN_i];
	VERTinfo[FVD_id][6][RN_id] = Pool[Pisciv_D_Fish7_ResN_i];
	VERTinfo[FVD_id][7][RN_id] = Pool[Pisciv_D_Fish8_ResN_i];
	VERTinfo[FVD_id][8][RN_id] = Pool[Pisciv_D_Fish9_ResN_i];
	VERTinfo[FVD_id][9][RN_id] = Pool[Pisciv_D_Fish10_ResN_i];
	VERTinfo[FVD_id][0][DEN_id] = Pool[Pisciv_D_Fish1_Nums_i];
	VERTinfo[FVD_id][1][DEN_id] = Pool[Pisciv_D_Fish2_Nums_i];
	VERTinfo[FVD_id][2][DEN_id] = Pool[Pisciv_D_Fish3_Nums_i];
	VERTinfo[FVD_id][3][DEN_id] = Pool[Pisciv_D_Fish4_Nums_i];
	VERTinfo[FVD_id][4][DEN_id] = Pool[Pisciv_D_Fish5_Nums_i];
	VERTinfo[FVD_id][5][DEN_id] = Pool[Pisciv_D_Fish6_Nums_i];
	VERTinfo[FVD_id][6][DEN_id] = Pool[Pisciv_D_Fish7_Nums_i];
	VERTinfo[FVD_id][7][DEN_id] = Pool[Pisciv_D_Fish8_Nums_i];
	VERTinfo[FVD_id][8][DEN_id] = Pool[Pisciv_D_Fish9_Nums_i];
	VERTinfo[FVD_id][9][DEN_id] = Pool[Pisciv_D_Fish10_Nums_i];

	VERTinfo[FVV_id][0][SN_id] = Pool[Pisciv_V_Fish1_StructN_i];
	VERTinfo[FVV_id][1][SN_id] = Pool[Pisciv_V_Fish2_StructN_i];
	VERTinfo[FVV_id][2][SN_id] = Pool[Pisciv_V_Fish3_StructN_i];
	VERTinfo[FVV_id][3][SN_id] = Pool[Pisciv_V_Fish4_StructN_i];
	VERTinfo[FVV_id][4][SN_id] = Pool[Pisciv_V_Fish5_StructN_i];
	VERTinfo[FVV_id][5][SN_id] = Pool[Pisciv_V_Fish6_StructN_i];
	VERTinfo[FVV_id][6][SN_id] = Pool[Pisciv_V_Fish7_StructN_i];
	VERTinfo[FVV_id][7][SN_id] = Pool[Pisciv_V_Fish8_StructN_i];
	VERTinfo[FVV_id][8][SN_id] = Pool[Pisciv_V_Fish9_StructN_i];
	VERTinfo[FVV_id][9][SN_id] = Pool[Pisciv_V_Fish10_StructN_i];
	VERTinfo[FVV_id][0][RN_id] = Pool[Pisciv_V_Fish1_ResN_i];
	VERTinfo[FVV_id][1][RN_id] = Pool[Pisciv_V_Fish2_ResN_i];
	VERTinfo[FVV_id][2][RN_id] = Pool[Pisciv_V_Fish3_ResN_i];
	VERTinfo[FVV_id][3][RN_id] = Pool[Pisciv_V_Fish4_ResN_i];
	VERTinfo[FVV_id][4][RN_id] = Pool[Pisciv_V_Fish5_ResN_i];
	VERTinfo[FVV_id][5][RN_id] = Pool[Pisciv_V_Fish6_ResN_i];
	VERTinfo[FVV_id][6][RN_id] = Pool[Pisciv_V_Fish7_ResN_i];
	VERTinfo[FVV_id][7][RN_id] = Pool[Pisciv_V_Fish8_ResN_i];
	VERTinfo[FVV_id][8][RN_id] = Pool[Pisciv_V_Fish9_ResN_i];
	VERTinfo[FVV_id][9][RN_id] = Pool[Pisciv_V_Fish10_ResN_i];
	VERTinfo[FVV_id][0][DEN_id] = Pool[Pisciv_V_Fish1_Nums_i];
	VERTinfo[FVV_id][1][DEN_id] = Pool[Pisciv_V_Fish2_Nums_i];
	VERTinfo[FVV_id][2][DEN_id] = Pool[Pisciv_V_Fish3_Nums_i];
	VERTinfo[FVV_id][3][DEN_id] = Pool[Pisciv_V_Fish4_Nums_i];
	VERTinfo[FVV_id][4][DEN_id] = Pool[Pisciv_V_Fish5_Nums_i];
	VERTinfo[FVV_id][5][DEN_id] = Pool[Pisciv_V_Fish6_Nums_i];
	VERTinfo[FVV_id][6][DEN_id] = Pool[Pisciv_V_Fish7_Nums_i];
	VERTinfo[FVV_id][7][DEN_id] = Pool[Pisciv_V_Fish8_Nums_i];
	VERTinfo[FVV_id][8][DEN_id] = Pool[Pisciv_V_Fish9_Nums_i];
	VERTinfo[FVV_id][9][DEN_id] = Pool[Pisciv_V_Fish10_Nums_i];

	VERTinfo[FVS_id][0][SN_id] = Pool[Pisciv_S_Fish1_StructN_i];
	VERTinfo[FVS_id][1][SN_id] = Pool[Pisciv_S_Fish2_StructN_i];
	VERTinfo[FVS_id][2][SN_id] = Pool[Pisciv_S_Fish3_StructN_i];
	VERTinfo[FVS_id][3][SN_id] = Pool[Pisciv_S_Fish4_StructN_i];
	VERTinfo[FVS_id][4][SN_id] = Pool[Pisciv_S_Fish5_StructN_i];
	VERTinfo[FVS_id][5][SN_id] = Pool[Pisciv_S_Fish6_StructN_i];
	VERTinfo[FVS_id][6][SN_id] = Pool[Pisciv_S_Fish7_StructN_i];
	VERTinfo[FVS_id][7][SN_id] = Pool[Pisciv_S_Fish8_StructN_i];
	VERTinfo[FVS_id][8][SN_id] = Pool[Pisciv_S_Fish9_StructN_i];
	VERTinfo[FVS_id][9][SN_id] = Pool[Pisciv_S_Fish10_StructN_i];
	VERTinfo[FVS_id][0][RN_id] = Pool[Pisciv_S_Fish1_ResN_i];
	VERTinfo[FVS_id][1][RN_id] = Pool[Pisciv_S_Fish2_ResN_i];
	VERTinfo[FVS_id][2][RN_id] = Pool[Pisciv_S_Fish3_ResN_i];
	VERTinfo[FVS_id][3][RN_id] = Pool[Pisciv_S_Fish4_ResN_i];
	VERTinfo[FVS_id][4][RN_id] = Pool[Pisciv_S_Fish5_ResN_i];
	VERTinfo[FVS_id][5][RN_id] = Pool[Pisciv_S_Fish6_ResN_i];
	VERTinfo[FVS_id][6][RN_id] = Pool[Pisciv_S_Fish7_ResN_i];
	VERTinfo[FVS_id][7][RN_id] = Pool[Pisciv_S_Fish8_ResN_i];
	VERTinfo[FVS_id][8][RN_id] = Pool[Pisciv_S_Fish9_ResN_i];
	VERTinfo[FVS_id][9][RN_id] = Pool[Pisciv_S_Fish10_ResN_i];
	VERTinfo[FVS_id][0][DEN_id] = Pool[Pisciv_S_Fish1_Nums_i];
	VERTinfo[FVS_id][1][DEN_id] = Pool[Pisciv_S_Fish2_Nums_i];
	VERTinfo[FVS_id][2][DEN_id] = Pool[Pisciv_S_Fish3_Nums_i];
	VERTinfo[FVS_id][3][DEN_id] = Pool[Pisciv_S_Fish4_Nums_i];
	VERTinfo[FVS_id][4][DEN_id] = Pool[Pisciv_S_Fish5_Nums_i];
	VERTinfo[FVS_id][5][DEN_id] = Pool[Pisciv_S_Fish6_Nums_i];
	VERTinfo[FVS_id][6][DEN_id] = Pool[Pisciv_S_Fish7_Nums_i];
	VERTinfo[FVS_id][7][DEN_id] = Pool[Pisciv_S_Fish8_Nums_i];
	VERTinfo[FVS_id][8][DEN_id] = Pool[Pisciv_S_Fish9_Nums_i];
	VERTinfo[FVS_id][9][DEN_id] = Pool[Pisciv_S_Fish10_Nums_i];

	VERTinfo[FVT_id][0][SN_id] = Pool[Pisciv_T_Fish1_StructN_i];
	VERTinfo[FVT_id][1][SN_id] = Pool[Pisciv_T_Fish2_StructN_i];
	VERTinfo[FVT_id][2][SN_id] = Pool[Pisciv_T_Fish3_StructN_i];
	VERTinfo[FVT_id][3][SN_id] = Pool[Pisciv_T_Fish4_StructN_i];
	VERTinfo[FVT_id][4][SN_id] = Pool[Pisciv_T_Fish5_StructN_i];
	VERTinfo[FVT_id][5][SN_id] = Pool[Pisciv_T_Fish6_StructN_i];
	VERTinfo[FVT_id][6][SN_id] = Pool[Pisciv_T_Fish7_StructN_i];
	VERTinfo[FVT_id][7][SN_id] = Pool[Pisciv_T_Fish8_StructN_i];
	VERTinfo[FVT_id][8][SN_id] = Pool[Pisciv_T_Fish9_StructN_i];
	VERTinfo[FVT_id][9][SN_id] = Pool[Pisciv_T_Fish10_StructN_i];
	VERTinfo[FVT_id][0][RN_id] = Pool[Pisciv_T_Fish1_ResN_i];
	VERTinfo[FVT_id][1][RN_id] = Pool[Pisciv_T_Fish2_ResN_i];
	VERTinfo[FVT_id][2][RN_id] = Pool[Pisciv_T_Fish3_ResN_i];
	VERTinfo[FVT_id][3][RN_id] = Pool[Pisciv_T_Fish4_ResN_i];
	VERTinfo[FVT_id][4][RN_id] = Pool[Pisciv_T_Fish5_ResN_i];
	VERTinfo[FVT_id][5][RN_id] = Pool[Pisciv_T_Fish6_ResN_i];
	VERTinfo[FVT_id][6][RN_id] = Pool[Pisciv_T_Fish7_ResN_i];
	VERTinfo[FVT_id][7][RN_id] = Pool[Pisciv_T_Fish8_ResN_i];
	VERTinfo[FVT_id][8][RN_id] = Pool[Pisciv_T_Fish9_ResN_i];
	VERTinfo[FVT_id][9][RN_id] = Pool[Pisciv_T_Fish10_ResN_i];
	VERTinfo[FVT_id][0][DEN_id] = Pool[Pisciv_T_Fish1_Nums_i];
	VERTinfo[FVT_id][1][DEN_id] = Pool[Pisciv_T_Fish2_Nums_i];
	VERTinfo[FVT_id][2][DEN_id] = Pool[Pisciv_T_Fish3_Nums_i];
	VERTinfo[FVT_id][3][DEN_id] = Pool[Pisciv_T_Fish4_Nums_i];
	VERTinfo[FVT_id][4][DEN_id] = Pool[Pisciv_T_Fish5_Nums_i];
	VERTinfo[FVT_id][5][DEN_id] = Pool[Pisciv_T_Fish6_Nums_i];
	VERTinfo[FVT_id][6][DEN_id] = Pool[Pisciv_T_Fish7_Nums_i];
	VERTinfo[FVT_id][7][DEN_id] = Pool[Pisciv_T_Fish8_Nums_i];
	VERTinfo[FVT_id][8][DEN_id] = Pool[Pisciv_T_Fish9_Nums_i];
	VERTinfo[FVT_id][9][DEN_id] = Pool[Pisciv_T_Fish10_Nums_i];

	VERTinfo[FVO_id][0][SN_id] = Pool[Pisciv_O_Fish1_StructN_i];
	VERTinfo[FVO_id][1][SN_id] = Pool[Pisciv_O_Fish2_StructN_i];
	VERTinfo[FVO_id][2][SN_id] = Pool[Pisciv_O_Fish3_StructN_i];
	VERTinfo[FVO_id][3][SN_id] = Pool[Pisciv_O_Fish4_StructN_i];
	VERTinfo[FVO_id][4][SN_id] = Pool[Pisciv_O_Fish5_StructN_i];
	VERTinfo[FVO_id][5][SN_id] = Pool[Pisciv_O_Fish6_StructN_i];
	VERTinfo[FVO_id][6][SN_id] = Pool[Pisciv_O_Fish7_StructN_i];
	VERTinfo[FVO_id][7][SN_id] = Pool[Pisciv_O_Fish8_StructN_i];
	VERTinfo[FVO_id][8][SN_id] = Pool[Pisciv_O_Fish9_StructN_i];
	VERTinfo[FVO_id][9][SN_id] = Pool[Pisciv_O_Fish10_StructN_i];
	VERTinfo[FVO_id][0][RN_id] = Pool[Pisciv_O_Fish1_ResN_i];
	VERTinfo[FVO_id][1][RN_id] = Pool[Pisciv_O_Fish2_ResN_i];
	VERTinfo[FVO_id][2][RN_id] = Pool[Pisciv_O_Fish3_ResN_i];
	VERTinfo[FVO_id][3][RN_id] = Pool[Pisciv_O_Fish4_ResN_i];
	VERTinfo[FVO_id][4][RN_id] = Pool[Pisciv_O_Fish5_ResN_i];
	VERTinfo[FVO_id][5][RN_id] = Pool[Pisciv_O_Fish6_ResN_i];
	VERTinfo[FVO_id][6][RN_id] = Pool[Pisciv_O_Fish7_ResN_i];
	VERTinfo[FVO_id][7][RN_id] = Pool[Pisciv_O_Fish8_ResN_i];
	VERTinfo[FVO_id][8][RN_id] = Pool[Pisciv_O_Fish9_ResN_i];
	VERTinfo[FVO_id][9][RN_id] = Pool[Pisciv_O_Fish10_ResN_i];
	VERTinfo[FVO_id][0][DEN_id] = Pool[Pisciv_O_Fish1_Nums_i];
	VERTinfo[FVO_id][1][DEN_id] = Pool[Pisciv_O_Fish2_Nums_i];
	VERTinfo[FVO_id][2][DEN_id] = Pool[Pisciv_O_Fish3_Nums_i];
	VERTinfo[FVO_id][3][DEN_id] = Pool[Pisciv_O_Fish4_Nums_i];
	VERTinfo[FVO_id][4][DEN_id] = Pool[Pisciv_O_Fish5_Nums_i];
	VERTinfo[FVO_id][5][DEN_id] = Pool[Pisciv_O_Fish6_Nums_i];
	VERTinfo[FVO_id][6][DEN_id] = Pool[Pisciv_O_Fish7_Nums_i];
	VERTinfo[FVO_id][7][DEN_id] = Pool[Pisciv_O_Fish8_Nums_i];
	VERTinfo[FVO_id][8][DEN_id] = Pool[Pisciv_O_Fish9_Nums_i];
	VERTinfo[FVO_id][9][DEN_id] = Pool[Pisciv_O_Fish10_Nums_i];

	VERTinfo[FVB_id][0][SN_id] = Pool[Pisciv_B_Fish1_StructN_i];
	VERTinfo[FVB_id][1][SN_id] = Pool[Pisciv_B_Fish2_StructN_i];
	VERTinfo[FVB_id][2][SN_id] = Pool[Pisciv_B_Fish3_StructN_i];
	VERTinfo[FVB_id][3][SN_id] = Pool[Pisciv_B_Fish4_StructN_i];
	VERTinfo[FVB_id][4][SN_id] = Pool[Pisciv_B_Fish5_StructN_i];
	VERTinfo[FVB_id][5][SN_id] = Pool[Pisciv_B_Fish6_StructN_i];
	VERTinfo[FVB_id][6][SN_id] = Pool[Pisciv_B_Fish7_StructN_i];
	VERTinfo[FVB_id][7][SN_id] = Pool[Pisciv_B_Fish8_StructN_i];
	VERTinfo[FVB_id][8][SN_id] = Pool[Pisciv_B_Fish9_StructN_i];
	VERTinfo[FVB_id][9][SN_id] = Pool[Pisciv_B_Fish10_StructN_i];
	VERTinfo[FVB_id][0][RN_id] = Pool[Pisciv_B_Fish1_ResN_i];
	VERTinfo[FVB_id][1][RN_id] = Pool[Pisciv_B_Fish2_ResN_i];
	VERTinfo[FVB_id][2][RN_id] = Pool[Pisciv_B_Fish3_ResN_i];
	VERTinfo[FVB_id][3][RN_id] = Pool[Pisciv_B_Fish4_ResN_i];
	VERTinfo[FVB_id][4][RN_id] = Pool[Pisciv_B_Fish5_ResN_i];
	VERTinfo[FVB_id][5][RN_id] = Pool[Pisciv_B_Fish6_ResN_i];
	VERTinfo[FVB_id][6][RN_id] = Pool[Pisciv_B_Fish7_ResN_i];
	VERTinfo[FVB_id][7][RN_id] = Pool[Pisciv_B_Fish8_ResN_i];
	VERTinfo[FVB_id][8][RN_id] = Pool[Pisciv_B_Fish9_ResN_i];
	VERTinfo[FVB_id][9][RN_id] = Pool[Pisciv_B_Fish10_ResN_i];
	VERTinfo[FVB_id][0][DEN_id] = Pool[Pisciv_B_Fish1_Nums_i];
	VERTinfo[FVB_id][1][DEN_id] = Pool[Pisciv_B_Fish2_Nums_i];
	VERTinfo[FVB_id][2][DEN_id] = Pool[Pisciv_B_Fish3_Nums_i];
	VERTinfo[FVB_id][3][DEN_id] = Pool[Pisciv_B_Fish4_Nums_i];
	VERTinfo[FVB_id][4][DEN_id] = Pool[Pisciv_B_Fish5_Nums_i];
	VERTinfo[FVB_id][5][DEN_id] = Pool[Pisciv_B_Fish6_Nums_i];
	VERTinfo[FVB_id][6][DEN_id] = Pool[Pisciv_B_Fish7_Nums_i];
	VERTinfo[FVB_id][7][DEN_id] = Pool[Pisciv_B_Fish8_Nums_i];
	VERTinfo[FVB_id][8][DEN_id] = Pool[Pisciv_B_Fish9_Nums_i];
	VERTinfo[FVB_id][9][DEN_id] = Pool[Pisciv_B_Fish10_Nums_i];

	VERTinfo[FBP_id][0][SN_id] = Pool[Benthopel_Fish1_StructN_i];
	VERTinfo[FBP_id][1][SN_id] = Pool[Benthopel_Fish2_StructN_i];
	VERTinfo[FBP_id][2][SN_id] = Pool[Benthopel_Fish3_StructN_i];
	VERTinfo[FBP_id][3][SN_id] = Pool[Benthopel_Fish4_StructN_i];
	VERTinfo[FBP_id][4][SN_id] = Pool[Benthopel_Fish5_StructN_i];
	VERTinfo[FBP_id][5][SN_id] = Pool[Benthopel_Fish6_StructN_i];
	VERTinfo[FBP_id][6][SN_id] = Pool[Benthopel_Fish7_StructN_i];
	VERTinfo[FBP_id][7][SN_id] = Pool[Benthopel_Fish8_StructN_i];
	VERTinfo[FBP_id][8][SN_id] = Pool[Benthopel_Fish9_StructN_i];
	VERTinfo[FBP_id][9][SN_id] = Pool[Benthopel_Fish10_StructN_i];
	VERTinfo[FBP_id][0][RN_id] = Pool[Benthopel_Fish1_ResN_i];
	VERTinfo[FBP_id][1][RN_id] = Pool[Benthopel_Fish2_ResN_i];
	VERTinfo[FBP_id][2][RN_id] = Pool[Benthopel_Fish3_ResN_i];
	VERTinfo[FBP_id][3][RN_id] = Pool[Benthopel_Fish4_ResN_i];
	VERTinfo[FBP_id][4][RN_id] = Pool[Benthopel_Fish5_ResN_i];
	VERTinfo[FBP_id][5][RN_id] = Pool[Benthopel_Fish6_ResN_i];
	VERTinfo[FBP_id][6][RN_id] = Pool[Benthopel_Fish7_ResN_i];
	VERTinfo[FBP_id][7][RN_id] = Pool[Benthopel_Fish8_ResN_i];
	VERTinfo[FBP_id][8][RN_id] = Pool[Benthopel_Fish9_ResN_i];
	VERTinfo[FBP_id][9][RN_id] = Pool[Benthopel_Fish10_ResN_i];
	VERTinfo[FBP_id][0][DEN_id] = Pool[Benthopel_Fish1_Nums_i];
	VERTinfo[FBP_id][1][DEN_id] = Pool[Benthopel_Fish2_Nums_i];
	VERTinfo[FBP_id][2][DEN_id] = Pool[Benthopel_Fish3_Nums_i];
	VERTinfo[FBP_id][3][DEN_id] = Pool[Benthopel_Fish4_Nums_i];
	VERTinfo[FBP_id][4][DEN_id] = Pool[Benthopel_Fish5_Nums_i];
	VERTinfo[FBP_id][5][DEN_id] = Pool[Benthopel_Fish6_Nums_i];
	VERTinfo[FBP_id][6][DEN_id] = Pool[Benthopel_Fish7_Nums_i];
	VERTinfo[FBP_id][7][DEN_id] = Pool[Benthopel_Fish8_Nums_i];
	VERTinfo[FBP_id][8][DEN_id] = Pool[Benthopel_Fish9_Nums_i];
	VERTinfo[FBP_id][9][DEN_id] = Pool[Benthopel_Fish10_Nums_i];

	VERTinfo[FMM_id][0][SN_id] = Pool[Mesopel_M_Fish1_StructN_i];
	VERTinfo[FMM_id][1][SN_id] = Pool[Mesopel_M_Fish2_StructN_i];
	VERTinfo[FMM_id][2][SN_id] = Pool[Mesopel_M_Fish3_StructN_i];
	VERTinfo[FMM_id][3][SN_id] = Pool[Mesopel_M_Fish4_StructN_i];
	VERTinfo[FMM_id][4][SN_id] = Pool[Mesopel_M_Fish5_StructN_i];
	VERTinfo[FMM_id][5][SN_id] = Pool[Mesopel_M_Fish6_StructN_i];
	VERTinfo[FMM_id][6][SN_id] = Pool[Mesopel_M_Fish7_StructN_i];
	VERTinfo[FMM_id][7][SN_id] = Pool[Mesopel_M_Fish8_StructN_i];
	VERTinfo[FMM_id][8][SN_id] = Pool[Mesopel_M_Fish9_StructN_i];
	VERTinfo[FMM_id][9][SN_id] = Pool[Mesopel_M_Fish10_StructN_i];
	VERTinfo[FMM_id][0][RN_id] = Pool[Mesopel_M_Fish1_ResN_i];
	VERTinfo[FMM_id][1][RN_id] = Pool[Mesopel_M_Fish2_ResN_i];
	VERTinfo[FMM_id][2][RN_id] = Pool[Mesopel_M_Fish3_ResN_i];
	VERTinfo[FMM_id][3][RN_id] = Pool[Mesopel_M_Fish4_ResN_i];
	VERTinfo[FMM_id][4][RN_id] = Pool[Mesopel_M_Fish5_ResN_i];
	VERTinfo[FMM_id][5][RN_id] = Pool[Mesopel_M_Fish6_ResN_i];
	VERTinfo[FMM_id][6][RN_id] = Pool[Mesopel_M_Fish7_ResN_i];
	VERTinfo[FMM_id][7][RN_id] = Pool[Mesopel_M_Fish8_ResN_i];
	VERTinfo[FMM_id][8][RN_id] = Pool[Mesopel_M_Fish9_ResN_i];
	VERTinfo[FMM_id][9][RN_id] = Pool[Mesopel_M_Fish10_ResN_i];
	VERTinfo[FMM_id][0][DEN_id] = Pool[Mesopel_M_Fish1_Nums_i];
	VERTinfo[FMM_id][1][DEN_id] = Pool[Mesopel_M_Fish2_Nums_i];
	VERTinfo[FMM_id][2][DEN_id] = Pool[Mesopel_M_Fish3_Nums_i];
	VERTinfo[FMM_id][3][DEN_id] = Pool[Mesopel_M_Fish4_Nums_i];
	VERTinfo[FMM_id][4][DEN_id] = Pool[Mesopel_M_Fish5_Nums_i];
	VERTinfo[FMM_id][5][DEN_id] = Pool[Mesopel_M_Fish6_Nums_i];
	VERTinfo[FMM_id][6][DEN_id] = Pool[Mesopel_M_Fish7_Nums_i];
	VERTinfo[FMM_id][7][DEN_id] = Pool[Mesopel_M_Fish8_Nums_i];
	VERTinfo[FMM_id][8][DEN_id] = Pool[Mesopel_M_Fish9_Nums_i];
	VERTinfo[FMM_id][9][DEN_id] = Pool[Mesopel_M_Fish10_Nums_i];

	VERTinfo[FMN_id][0][SN_id] = Pool[Mesopel_N_Fish1_StructN_i];
	VERTinfo[FMN_id][1][SN_id] = Pool[Mesopel_N_Fish2_StructN_i];
	VERTinfo[FMN_id][2][SN_id] = Pool[Mesopel_N_Fish3_StructN_i];
	VERTinfo[FMN_id][3][SN_id] = Pool[Mesopel_N_Fish4_StructN_i];
	VERTinfo[FMN_id][4][SN_id] = Pool[Mesopel_N_Fish5_StructN_i];
	VERTinfo[FMN_id][5][SN_id] = Pool[Mesopel_N_Fish6_StructN_i];
	VERTinfo[FMN_id][6][SN_id] = Pool[Mesopel_N_Fish7_StructN_i];
	VERTinfo[FMN_id][7][SN_id] = Pool[Mesopel_N_Fish8_StructN_i];
	VERTinfo[FMN_id][8][SN_id] = Pool[Mesopel_N_Fish9_StructN_i];
	VERTinfo[FMN_id][9][SN_id] = Pool[Mesopel_N_Fish10_StructN_i];
	VERTinfo[FMN_id][0][RN_id] = Pool[Mesopel_N_Fish1_ResN_i];
	VERTinfo[FMN_id][1][RN_id] = Pool[Mesopel_N_Fish2_ResN_i];
	VERTinfo[FMN_id][2][RN_id] = Pool[Mesopel_N_Fish3_ResN_i];
	VERTinfo[FMN_id][3][RN_id] = Pool[Mesopel_N_Fish4_ResN_i];
	VERTinfo[FMN_id][4][RN_id] = Pool[Mesopel_N_Fish5_ResN_i];
	VERTinfo[FMN_id][5][RN_id] = Pool[Mesopel_N_Fish6_ResN_i];
	VERTinfo[FMN_id][6][RN_id] = Pool[Mesopel_N_Fish7_ResN_i];
	VERTinfo[FMN_id][7][RN_id] = Pool[Mesopel_N_Fish8_ResN_i];
	VERTinfo[FMN_id][8][RN_id] = Pool[Mesopel_N_Fish9_ResN_i];
	VERTinfo[FMN_id][9][RN_id] = Pool[Mesopel_N_Fish10_ResN_i];
	VERTinfo[FMN_id][0][DEN_id] = Pool[Mesopel_N_Fish1_Nums_i];
	VERTinfo[FMN_id][1][DEN_id] = Pool[Mesopel_N_Fish2_Nums_i];
	VERTinfo[FMN_id][2][DEN_id] = Pool[Mesopel_N_Fish3_Nums_i];
	VERTinfo[FMN_id][3][DEN_id] = Pool[Mesopel_N_Fish4_Nums_i];
	VERTinfo[FMN_id][4][DEN_id] = Pool[Mesopel_N_Fish5_Nums_i];
	VERTinfo[FMN_id][5][DEN_id] = Pool[Mesopel_N_Fish6_Nums_i];
	VERTinfo[FMN_id][6][DEN_id] = Pool[Mesopel_N_Fish7_Nums_i];
	VERTinfo[FMN_id][7][DEN_id] = Pool[Mesopel_N_Fish8_Nums_i];
	VERTinfo[FMN_id][8][DEN_id] = Pool[Mesopel_N_Fish9_Nums_i];
	VERTinfo[FMN_id][9][DEN_id] = Pool[Mesopel_N_Fish10_Nums_i];
	
	VERTinfo[FDD_id][0][SN_id] = Pool[Demersal_D_Fish1_StructN_i];
	VERTinfo[FDD_id][1][SN_id] = Pool[Demersal_D_Fish2_StructN_i];
	VERTinfo[FDD_id][2][SN_id] = Pool[Demersal_D_Fish3_StructN_i];
	VERTinfo[FDD_id][3][SN_id] = Pool[Demersal_D_Fish4_StructN_i];
	VERTinfo[FDD_id][4][SN_id] = Pool[Demersal_D_Fish5_StructN_i];
	VERTinfo[FDD_id][5][SN_id] = Pool[Demersal_D_Fish6_StructN_i];
	VERTinfo[FDD_id][6][SN_id] = Pool[Demersal_D_Fish7_StructN_i];
	VERTinfo[FDD_id][7][SN_id] = Pool[Demersal_D_Fish8_StructN_i];
	VERTinfo[FDD_id][8][SN_id] = Pool[Demersal_D_Fish9_StructN_i];
	VERTinfo[FDD_id][9][SN_id] = Pool[Demersal_D_Fish10_StructN_i];
	VERTinfo[FDD_id][0][RN_id] = Pool[Demersal_D_Fish1_ResN_i];
	VERTinfo[FDD_id][1][RN_id] = Pool[Demersal_D_Fish2_ResN_i];
	VERTinfo[FDD_id][2][RN_id] = Pool[Demersal_D_Fish3_ResN_i];
	VERTinfo[FDD_id][3][RN_id] = Pool[Demersal_D_Fish4_ResN_i];
	VERTinfo[FDD_id][4][RN_id] = Pool[Demersal_D_Fish5_ResN_i];
	VERTinfo[FDD_id][5][RN_id] = Pool[Demersal_D_Fish6_ResN_i];
	VERTinfo[FDD_id][6][RN_id] = Pool[Demersal_D_Fish7_ResN_i];
	VERTinfo[FDD_id][7][RN_id] = Pool[Demersal_D_Fish8_ResN_i];
	VERTinfo[FDD_id][8][RN_id] = Pool[Demersal_D_Fish9_ResN_i];
	VERTinfo[FDD_id][9][RN_id] = Pool[Demersal_D_Fish10_ResN_i];
	VERTinfo[FDD_id][0][DEN_id] = Pool[Demersal_D_Fish1_Nums_i];
	VERTinfo[FDD_id][1][DEN_id] = Pool[Demersal_D_Fish2_Nums_i];
	VERTinfo[FDD_id][2][DEN_id] = Pool[Demersal_D_Fish3_Nums_i];
	VERTinfo[FDD_id][3][DEN_id] = Pool[Demersal_D_Fish4_Nums_i];
	VERTinfo[FDD_id][4][DEN_id] = Pool[Demersal_D_Fish5_Nums_i];
	VERTinfo[FDD_id][5][DEN_id] = Pool[Demersal_D_Fish6_Nums_i];
	VERTinfo[FDD_id][6][DEN_id] = Pool[Demersal_D_Fish7_Nums_i];
	VERTinfo[FDD_id][7][DEN_id] = Pool[Demersal_D_Fish8_Nums_i];
	VERTinfo[FDD_id][8][DEN_id] = Pool[Demersal_D_Fish9_Nums_i];
	VERTinfo[FDD_id][9][DEN_id] = Pool[Demersal_D_Fish10_Nums_i];

	VERTinfo[FDS_id][0][SN_id] = Pool[Demersal_S_Fish1_StructN_i];
	VERTinfo[FDS_id][1][SN_id] = Pool[Demersal_S_Fish2_StructN_i];
	VERTinfo[FDS_id][2][SN_id] = Pool[Demersal_S_Fish3_StructN_i];
	VERTinfo[FDS_id][3][SN_id] = Pool[Demersal_S_Fish4_StructN_i];
	VERTinfo[FDS_id][4][SN_id] = Pool[Demersal_S_Fish5_StructN_i];
	VERTinfo[FDS_id][5][SN_id] = Pool[Demersal_S_Fish6_StructN_i];
	VERTinfo[FDS_id][6][SN_id] = Pool[Demersal_S_Fish7_StructN_i];
	VERTinfo[FDS_id][7][SN_id] = Pool[Demersal_S_Fish8_StructN_i];
	VERTinfo[FDS_id][8][SN_id] = Pool[Demersal_S_Fish9_StructN_i];
	VERTinfo[FDS_id][9][SN_id] = Pool[Demersal_S_Fish10_StructN_i];
	VERTinfo[FDS_id][0][RN_id] = Pool[Demersal_S_Fish1_ResN_i];
	VERTinfo[FDS_id][1][RN_id] = Pool[Demersal_S_Fish2_ResN_i];
	VERTinfo[FDS_id][2][RN_id] = Pool[Demersal_S_Fish3_ResN_i];
	VERTinfo[FDS_id][3][RN_id] = Pool[Demersal_S_Fish4_ResN_i];
	VERTinfo[FDS_id][4][RN_id] = Pool[Demersal_S_Fish5_ResN_i];
	VERTinfo[FDS_id][5][RN_id] = Pool[Demersal_S_Fish6_ResN_i];
	VERTinfo[FDS_id][6][RN_id] = Pool[Demersal_S_Fish7_ResN_i];
	VERTinfo[FDS_id][7][RN_id] = Pool[Demersal_S_Fish8_ResN_i];
	VERTinfo[FDS_id][8][RN_id] = Pool[Demersal_S_Fish9_ResN_i];
	VERTinfo[FDS_id][9][RN_id] = Pool[Demersal_S_Fish10_ResN_i];
	VERTinfo[FDS_id][0][DEN_id] = Pool[Demersal_S_Fish1_Nums_i];
	VERTinfo[FDS_id][1][DEN_id] = Pool[Demersal_S_Fish2_Nums_i];
	VERTinfo[FDS_id][2][DEN_id] = Pool[Demersal_S_Fish3_Nums_i];
	VERTinfo[FDS_id][3][DEN_id] = Pool[Demersal_S_Fish4_Nums_i];
	VERTinfo[FDS_id][4][DEN_id] = Pool[Demersal_S_Fish5_Nums_i];
	VERTinfo[FDS_id][5][DEN_id] = Pool[Demersal_S_Fish6_Nums_i];
	VERTinfo[FDS_id][6][DEN_id] = Pool[Demersal_S_Fish7_Nums_i];
	VERTinfo[FDS_id][7][DEN_id] = Pool[Demersal_S_Fish8_Nums_i];
	VERTinfo[FDS_id][8][DEN_id] = Pool[Demersal_S_Fish9_Nums_i];
	VERTinfo[FDS_id][9][DEN_id] = Pool[Demersal_S_Fish10_Nums_i];

	VERTinfo[FDB_id][0][SN_id] = Pool[Demersal_B_Fish1_StructN_i];
	VERTinfo[FDB_id][1][SN_id] = Pool[Demersal_B_Fish2_StructN_i];
	VERTinfo[FDB_id][2][SN_id] = Pool[Demersal_B_Fish3_StructN_i];
	VERTinfo[FDB_id][3][SN_id] = Pool[Demersal_B_Fish4_StructN_i];
	VERTinfo[FDB_id][4][SN_id] = Pool[Demersal_B_Fish5_StructN_i];
	VERTinfo[FDB_id][5][SN_id] = Pool[Demersal_B_Fish6_StructN_i];
	VERTinfo[FDB_id][6][SN_id] = Pool[Demersal_B_Fish7_StructN_i];
	VERTinfo[FDB_id][7][SN_id] = Pool[Demersal_B_Fish8_StructN_i];
	VERTinfo[FDB_id][8][SN_id] = Pool[Demersal_B_Fish9_StructN_i];
	VERTinfo[FDB_id][9][SN_id] = Pool[Demersal_B_Fish10_StructN_i];
	VERTinfo[FDB_id][0][RN_id] = Pool[Demersal_B_Fish1_ResN_i];
	VERTinfo[FDB_id][1][RN_id] = Pool[Demersal_B_Fish2_ResN_i];
	VERTinfo[FDB_id][2][RN_id] = Pool[Demersal_B_Fish3_ResN_i];
	VERTinfo[FDB_id][3][RN_id] = Pool[Demersal_B_Fish4_ResN_i];
	VERTinfo[FDB_id][4][RN_id] = Pool[Demersal_B_Fish5_ResN_i];
	VERTinfo[FDB_id][5][RN_id] = Pool[Demersal_B_Fish6_ResN_i];
	VERTinfo[FDB_id][6][RN_id] = Pool[Demersal_B_Fish7_ResN_i];
	VERTinfo[FDB_id][7][RN_id] = Pool[Demersal_B_Fish8_ResN_i];
	VERTinfo[FDB_id][8][RN_id] = Pool[Demersal_B_Fish9_ResN_i];
	VERTinfo[FDB_id][9][RN_id] = Pool[Demersal_B_Fish10_ResN_i];
	VERTinfo[FDB_id][0][DEN_id] = Pool[Demersal_B_Fish1_Nums_i];
	VERTinfo[FDB_id][1][DEN_id] = Pool[Demersal_B_Fish2_Nums_i];
	VERTinfo[FDB_id][2][DEN_id] = Pool[Demersal_B_Fish3_Nums_i];
	VERTinfo[FDB_id][3][DEN_id] = Pool[Demersal_B_Fish4_Nums_i];
	VERTinfo[FDB_id][4][DEN_id] = Pool[Demersal_B_Fish5_Nums_i];
	VERTinfo[FDB_id][5][DEN_id] = Pool[Demersal_B_Fish6_Nums_i];
	VERTinfo[FDB_id][6][DEN_id] = Pool[Demersal_B_Fish7_Nums_i];
	VERTinfo[FDB_id][7][DEN_id] = Pool[Demersal_B_Fish8_Nums_i];
	VERTinfo[FDB_id][8][DEN_id] = Pool[Demersal_B_Fish9_Nums_i];
	VERTinfo[FDB_id][9][DEN_id] = Pool[Demersal_B_Fish10_Nums_i];

	VERTinfo[FDC_id][0][SN_id] = Pool[Demersal_DC_Fish1_StructN_i];
	VERTinfo[FDC_id][1][SN_id] = Pool[Demersal_DC_Fish2_StructN_i];
	VERTinfo[FDC_id][2][SN_id] = Pool[Demersal_DC_Fish3_StructN_i];
	VERTinfo[FDC_id][3][SN_id] = Pool[Demersal_DC_Fish4_StructN_i];
	VERTinfo[FDC_id][4][SN_id] = Pool[Demersal_DC_Fish5_StructN_i];
	VERTinfo[FDC_id][5][SN_id] = Pool[Demersal_DC_Fish6_StructN_i];
	VERTinfo[FDC_id][6][SN_id] = Pool[Demersal_DC_Fish7_StructN_i];
	VERTinfo[FDC_id][7][SN_id] = Pool[Demersal_DC_Fish8_StructN_i];
	VERTinfo[FDC_id][8][SN_id] = Pool[Demersal_DC_Fish9_StructN_i];
	VERTinfo[FDC_id][9][SN_id] = Pool[Demersal_DC_Fish10_StructN_i];
	VERTinfo[FDC_id][0][RN_id] = Pool[Demersal_DC_Fish1_ResN_i];
	VERTinfo[FDC_id][1][RN_id] = Pool[Demersal_DC_Fish2_ResN_i];
	VERTinfo[FDC_id][2][RN_id] = Pool[Demersal_DC_Fish3_ResN_i];
	VERTinfo[FDC_id][3][RN_id] = Pool[Demersal_DC_Fish4_ResN_i];
	VERTinfo[FDC_id][4][RN_id] = Pool[Demersal_DC_Fish5_ResN_i];
	VERTinfo[FDC_id][5][RN_id] = Pool[Demersal_DC_Fish6_ResN_i];
	VERTinfo[FDC_id][6][RN_id] = Pool[Demersal_DC_Fish7_ResN_i];
	VERTinfo[FDC_id][7][RN_id] = Pool[Demersal_DC_Fish8_ResN_i];
	VERTinfo[FDC_id][8][RN_id] = Pool[Demersal_DC_Fish9_ResN_i];
	VERTinfo[FDC_id][9][RN_id] = Pool[Demersal_DC_Fish10_ResN_i];
	VERTinfo[FDC_id][0][DEN_id] = Pool[Demersal_DC_Fish1_Nums_i];
	VERTinfo[FDC_id][1][DEN_id] = Pool[Demersal_DC_Fish2_Nums_i];
	VERTinfo[FDC_id][2][DEN_id] = Pool[Demersal_DC_Fish3_Nums_i];
	VERTinfo[FDC_id][3][DEN_id] = Pool[Demersal_DC_Fish4_Nums_i];
	VERTinfo[FDC_id][4][DEN_id] = Pool[Demersal_DC_Fish5_Nums_i];
	VERTinfo[FDC_id][5][DEN_id] = Pool[Demersal_DC_Fish6_Nums_i];
	VERTinfo[FDC_id][6][DEN_id] = Pool[Demersal_DC_Fish7_Nums_i];
	VERTinfo[FDC_id][7][DEN_id] = Pool[Demersal_DC_Fish8_Nums_i];
	VERTinfo[FDC_id][8][DEN_id] = Pool[Demersal_DC_Fish9_Nums_i];
	VERTinfo[FDC_id][9][DEN_id] = Pool[Demersal_DC_Fish10_Nums_i];

	VERTinfo[FDO_id][0][SN_id] = Pool[Demersal_O_Fish1_StructN_i];
	VERTinfo[FDO_id][1][SN_id] = Pool[Demersal_O_Fish2_StructN_i];
	VERTinfo[FDO_id][2][SN_id] = Pool[Demersal_O_Fish3_StructN_i];
	VERTinfo[FDO_id][3][SN_id] = Pool[Demersal_O_Fish4_StructN_i];
	VERTinfo[FDO_id][4][SN_id] = Pool[Demersal_O_Fish5_StructN_i];
	VERTinfo[FDO_id][5][SN_id] = Pool[Demersal_O_Fish6_StructN_i];
	VERTinfo[FDO_id][6][SN_id] = Pool[Demersal_O_Fish7_StructN_i];
	VERTinfo[FDO_id][7][SN_id] = Pool[Demersal_O_Fish8_StructN_i];
	VERTinfo[FDO_id][8][SN_id] = Pool[Demersal_O_Fish9_StructN_i];
	VERTinfo[FDO_id][9][SN_id] = Pool[Demersal_O_Fish10_StructN_i];
	VERTinfo[FDO_id][0][RN_id] = Pool[Demersal_O_Fish1_ResN_i];
	VERTinfo[FDO_id][1][RN_id] = Pool[Demersal_O_Fish2_ResN_i];
	VERTinfo[FDO_id][2][RN_id] = Pool[Demersal_O_Fish3_ResN_i];
	VERTinfo[FDO_id][3][RN_id] = Pool[Demersal_O_Fish4_ResN_i];
	VERTinfo[FDO_id][4][RN_id] = Pool[Demersal_O_Fish5_ResN_i];
	VERTinfo[FDO_id][5][RN_id] = Pool[Demersal_O_Fish6_ResN_i];
	VERTinfo[FDO_id][6][RN_id] = Pool[Demersal_O_Fish7_ResN_i];
	VERTinfo[FDO_id][7][RN_id] = Pool[Demersal_O_Fish8_ResN_i];
	VERTinfo[FDO_id][8][RN_id] = Pool[Demersal_O_Fish9_ResN_i];
	VERTinfo[FDO_id][9][RN_id] = Pool[Demersal_O_Fish10_ResN_i];
	VERTinfo[FDO_id][0][DEN_id] = Pool[Demersal_O_Fish1_Nums_i];
	VERTinfo[FDO_id][1][DEN_id] = Pool[Demersal_O_Fish2_Nums_i];
	VERTinfo[FDO_id][2][DEN_id] = Pool[Demersal_O_Fish3_Nums_i];
	VERTinfo[FDO_id][3][DEN_id] = Pool[Demersal_O_Fish4_Nums_i];
	VERTinfo[FDO_id][4][DEN_id] = Pool[Demersal_O_Fish5_Nums_i];
	VERTinfo[FDO_id][5][DEN_id] = Pool[Demersal_O_Fish6_Nums_i];
	VERTinfo[FDO_id][6][DEN_id] = Pool[Demersal_O_Fish7_Nums_i];
	VERTinfo[FDO_id][7][DEN_id] = Pool[Demersal_O_Fish8_Nums_i];
	VERTinfo[FDO_id][8][DEN_id] = Pool[Demersal_O_Fish9_Nums_i];
	VERTinfo[FDO_id][9][DEN_id] = Pool[Demersal_O_Fish10_Nums_i];

	VERTinfo[FDE_id][0][SN_id] = Pool[Demersal_E_Fish1_StructN_i];
	VERTinfo[FDE_id][1][SN_id] = Pool[Demersal_E_Fish2_StructN_i];
	VERTinfo[FDE_id][2][SN_id] = Pool[Demersal_E_Fish3_StructN_i];
	VERTinfo[FDE_id][3][SN_id] = Pool[Demersal_E_Fish4_StructN_i];
	VERTinfo[FDE_id][4][SN_id] = Pool[Demersal_E_Fish5_StructN_i];
	VERTinfo[FDE_id][5][SN_id] = Pool[Demersal_E_Fish6_StructN_i];
	VERTinfo[FDE_id][6][SN_id] = Pool[Demersal_E_Fish7_StructN_i];
	VERTinfo[FDE_id][7][SN_id] = Pool[Demersal_E_Fish8_StructN_i];
	VERTinfo[FDE_id][8][SN_id] = Pool[Demersal_E_Fish9_StructN_i];
	VERTinfo[FDE_id][9][SN_id] = Pool[Demersal_E_Fish10_StructN_i];
	VERTinfo[FDE_id][0][RN_id] = Pool[Demersal_E_Fish1_ResN_i];
	VERTinfo[FDE_id][1][RN_id] = Pool[Demersal_E_Fish2_ResN_i];
	VERTinfo[FDE_id][2][RN_id] = Pool[Demersal_E_Fish3_ResN_i];
	VERTinfo[FDE_id][3][RN_id] = Pool[Demersal_E_Fish4_ResN_i];
	VERTinfo[FDE_id][4][RN_id] = Pool[Demersal_E_Fish5_ResN_i];
	VERTinfo[FDE_id][5][RN_id] = Pool[Demersal_E_Fish6_ResN_i];
	VERTinfo[FDE_id][6][RN_id] = Pool[Demersal_E_Fish7_ResN_i];
	VERTinfo[FDE_id][7][RN_id] = Pool[Demersal_E_Fish8_ResN_i];
	VERTinfo[FDE_id][8][RN_id] = Pool[Demersal_E_Fish9_ResN_i];
	VERTinfo[FDE_id][9][RN_id] = Pool[Demersal_E_Fish10_ResN_i];
	VERTinfo[FDE_id][0][DEN_id] = Pool[Demersal_E_Fish1_Nums_i];
	VERTinfo[FDE_id][1][DEN_id] = Pool[Demersal_E_Fish2_Nums_i];
	VERTinfo[FDE_id][2][DEN_id] = Pool[Demersal_E_Fish3_Nums_i];
	VERTinfo[FDE_id][3][DEN_id] = Pool[Demersal_E_Fish4_Nums_i];
	VERTinfo[FDE_id][4][DEN_id] = Pool[Demersal_E_Fish5_Nums_i];
	VERTinfo[FDE_id][5][DEN_id] = Pool[Demersal_E_Fish6_Nums_i];
	VERTinfo[FDE_id][6][DEN_id] = Pool[Demersal_E_Fish7_Nums_i];
	VERTinfo[FDE_id][7][DEN_id] = Pool[Demersal_E_Fish8_Nums_i];
	VERTinfo[FDE_id][8][DEN_id] = Pool[Demersal_E_Fish9_Nums_i];
	VERTinfo[FDE_id][9][DEN_id] = Pool[Demersal_E_Fish10_Nums_i];

	VERTinfo[FDF_id][0][SN_id] = Pool[Demersal_F_Fish1_StructN_i];
	VERTinfo[FDF_id][1][SN_id] = Pool[Demersal_F_Fish2_StructN_i];
	VERTinfo[FDF_id][2][SN_id] = Pool[Demersal_F_Fish3_StructN_i];
	VERTinfo[FDF_id][3][SN_id] = Pool[Demersal_F_Fish4_StructN_i];
	VERTinfo[FDF_id][4][SN_id] = Pool[Demersal_F_Fish5_StructN_i];
	VERTinfo[FDF_id][5][SN_id] = Pool[Demersal_F_Fish6_StructN_i];
	VERTinfo[FDF_id][6][SN_id] = Pool[Demersal_F_Fish7_StructN_i];
	VERTinfo[FDF_id][7][SN_id] = Pool[Demersal_F_Fish8_StructN_i];
	VERTinfo[FDF_id][8][SN_id] = Pool[Demersal_F_Fish9_StructN_i];
	VERTinfo[FDF_id][9][SN_id] = Pool[Demersal_F_Fish10_StructN_i];
	VERTinfo[FDF_id][0][RN_id] = Pool[Demersal_F_Fish1_ResN_i];
	VERTinfo[FDF_id][1][RN_id] = Pool[Demersal_F_Fish2_ResN_i];
	VERTinfo[FDF_id][2][RN_id] = Pool[Demersal_F_Fish3_ResN_i];
	VERTinfo[FDF_id][3][RN_id] = Pool[Demersal_F_Fish4_ResN_i];
	VERTinfo[FDF_id][4][RN_id] = Pool[Demersal_F_Fish5_ResN_i];
	VERTinfo[FDF_id][5][RN_id] = Pool[Demersal_F_Fish6_ResN_i];
	VERTinfo[FDF_id][6][RN_id] = Pool[Demersal_F_Fish7_ResN_i];
	VERTinfo[FDF_id][7][RN_id] = Pool[Demersal_F_Fish8_ResN_i];
	VERTinfo[FDF_id][8][RN_id] = Pool[Demersal_F_Fish9_ResN_i];
	VERTinfo[FDF_id][9][RN_id] = Pool[Demersal_F_Fish10_ResN_i];
	VERTinfo[FDF_id][0][DEN_id] = Pool[Demersal_F_Fish1_Nums_i];
	VERTinfo[FDF_id][1][DEN_id] = Pool[Demersal_F_Fish2_Nums_i];
	VERTinfo[FDF_id][2][DEN_id] = Pool[Demersal_F_Fish3_Nums_i];
	VERTinfo[FDF_id][3][DEN_id] = Pool[Demersal_F_Fish4_Nums_i];
	VERTinfo[FDF_id][4][DEN_id] = Pool[Demersal_F_Fish5_Nums_i];
	VERTinfo[FDF_id][5][DEN_id] = Pool[Demersal_F_Fish6_Nums_i];
	VERTinfo[FDF_id][6][DEN_id] = Pool[Demersal_F_Fish7_Nums_i];
	VERTinfo[FDF_id][7][DEN_id] = Pool[Demersal_F_Fish8_Nums_i];
	VERTinfo[FDF_id][8][DEN_id] = Pool[Demersal_F_Fish9_Nums_i];
	VERTinfo[FDF_id][9][DEN_id] = Pool[Demersal_F_Fish10_Nums_i];

	VERTinfo[FDP_id][0][SN_id] = Pool[Demersal_P_Fish1_StructN_i];
	VERTinfo[FDP_id][1][SN_id] = Pool[Demersal_P_Fish2_StructN_i];
	VERTinfo[FDP_id][2][SN_id] = Pool[Demersal_P_Fish3_StructN_i];
	VERTinfo[FDP_id][3][SN_id] = Pool[Demersal_P_Fish4_StructN_i];
	VERTinfo[FDP_id][4][SN_id] = Pool[Demersal_P_Fish5_StructN_i];
	VERTinfo[FDP_id][5][SN_id] = Pool[Demersal_P_Fish6_StructN_i];
	VERTinfo[FDP_id][6][SN_id] = Pool[Demersal_P_Fish7_StructN_i];
	VERTinfo[FDP_id][7][SN_id] = Pool[Demersal_P_Fish8_StructN_i];
	VERTinfo[FDP_id][8][SN_id] = Pool[Demersal_P_Fish9_StructN_i];
	VERTinfo[FDP_id][9][SN_id] = Pool[Demersal_P_Fish10_StructN_i];
	VERTinfo[FDP_id][0][RN_id] = Pool[Demersal_P_Fish1_ResN_i];
	VERTinfo[FDP_id][1][RN_id] = Pool[Demersal_P_Fish2_ResN_i];
	VERTinfo[FDP_id][2][RN_id] = Pool[Demersal_P_Fish3_ResN_i];
	VERTinfo[FDP_id][3][RN_id] = Pool[Demersal_P_Fish4_ResN_i];
	VERTinfo[FDP_id][4][RN_id] = Pool[Demersal_P_Fish5_ResN_i];
	VERTinfo[FDP_id][5][RN_id] = Pool[Demersal_P_Fish6_ResN_i];
	VERTinfo[FDP_id][6][RN_id] = Pool[Demersal_P_Fish7_ResN_i];
	VERTinfo[FDP_id][7][RN_id] = Pool[Demersal_P_Fish8_ResN_i];
	VERTinfo[FDP_id][8][RN_id] = Pool[Demersal_P_Fish9_ResN_i];
	VERTinfo[FDP_id][9][RN_id] = Pool[Demersal_P_Fish10_ResN_i];
	VERTinfo[FDP_id][0][DEN_id] = Pool[Demersal_P_Fish1_Nums_i];
	VERTinfo[FDP_id][1][DEN_id] = Pool[Demersal_P_Fish2_Nums_i];
	VERTinfo[FDP_id][2][DEN_id] = Pool[Demersal_P_Fish3_Nums_i];
	VERTinfo[FDP_id][3][DEN_id] = Pool[Demersal_P_Fish4_Nums_i];
	VERTinfo[FDP_id][4][DEN_id] = Pool[Demersal_P_Fish5_Nums_i];
	VERTinfo[FDP_id][5][DEN_id] = Pool[Demersal_P_Fish6_Nums_i];
	VERTinfo[FDP_id][6][DEN_id] = Pool[Demersal_P_Fish7_Nums_i];
	VERTinfo[FDP_id][7][DEN_id] = Pool[Demersal_P_Fish8_Nums_i];
	VERTinfo[FDP_id][8][DEN_id] = Pool[Demersal_P_Fish9_Nums_i];
	VERTinfo[FDP_id][9][DEN_id] = Pool[Demersal_P_Fish10_Nums_i];

	VERTinfo[FDM_id][0][SN_id] = Pool[Demersal_M_Fish1_StructN_i];
	VERTinfo[FDM_id][1][SN_id] = Pool[Demersal_M_Fish2_StructN_i];
	VERTinfo[FDM_id][2][SN_id] = Pool[Demersal_M_Fish3_StructN_i];
	VERTinfo[FDM_id][3][SN_id] = Pool[Demersal_M_Fish4_StructN_i];
	VERTinfo[FDM_id][4][SN_id] = Pool[Demersal_M_Fish5_StructN_i];
	VERTinfo[FDM_id][5][SN_id] = Pool[Demersal_M_Fish6_StructN_i];
	VERTinfo[FDM_id][6][SN_id] = Pool[Demersal_M_Fish7_StructN_i];
	VERTinfo[FDM_id][7][SN_id] = Pool[Demersal_M_Fish8_StructN_i];
	VERTinfo[FDM_id][8][SN_id] = Pool[Demersal_M_Fish9_StructN_i];
	VERTinfo[FDM_id][9][SN_id] = Pool[Demersal_M_Fish10_StructN_i];
	VERTinfo[FDM_id][0][RN_id] = Pool[Demersal_M_Fish1_ResN_i];
	VERTinfo[FDM_id][1][RN_id] = Pool[Demersal_M_Fish2_ResN_i];
	VERTinfo[FDM_id][2][RN_id] = Pool[Demersal_M_Fish3_ResN_i];
	VERTinfo[FDM_id][3][RN_id] = Pool[Demersal_M_Fish4_ResN_i];
	VERTinfo[FDM_id][4][RN_id] = Pool[Demersal_M_Fish5_ResN_i];
	VERTinfo[FDM_id][5][RN_id] = Pool[Demersal_M_Fish6_ResN_i];
	VERTinfo[FDM_id][6][RN_id] = Pool[Demersal_M_Fish7_ResN_i];
	VERTinfo[FDM_id][7][RN_id] = Pool[Demersal_M_Fish8_ResN_i];
	VERTinfo[FDM_id][8][RN_id] = Pool[Demersal_M_Fish9_ResN_i];
	VERTinfo[FDM_id][9][RN_id] = Pool[Demersal_M_Fish10_ResN_i];
	VERTinfo[FDM_id][0][DEN_id] = Pool[Demersal_M_Fish1_Nums_i];
	VERTinfo[FDM_id][1][DEN_id] = Pool[Demersal_M_Fish2_Nums_i];
	VERTinfo[FDM_id][2][DEN_id] = Pool[Demersal_M_Fish3_Nums_i];
	VERTinfo[FDM_id][3][DEN_id] = Pool[Demersal_M_Fish4_Nums_i];
	VERTinfo[FDM_id][4][DEN_id] = Pool[Demersal_M_Fish5_Nums_i];
	VERTinfo[FDM_id][5][DEN_id] = Pool[Demersal_M_Fish6_Nums_i];
	VERTinfo[FDM_id][6][DEN_id] = Pool[Demersal_M_Fish7_Nums_i];
	VERTinfo[FDM_id][7][DEN_id] = Pool[Demersal_M_Fish8_Nums_i];
	VERTinfo[FDM_id][8][DEN_id] = Pool[Demersal_M_Fish9_Nums_i];
	VERTinfo[FDM_id][9][DEN_id] = Pool[Demersal_M_Fish10_Nums_i];

/*
Get initial values for top predator vectors
*/
	VERTinfo[SHB_id][0][SN_id] = Pool[Shark_B1_StructN_i];
	VERTinfo[SHB_id][1][SN_id] = Pool[Shark_B2_StructN_i];
	VERTinfo[SHB_id][2][SN_id] = Pool[Shark_B3_StructN_i];
	VERTinfo[SHB_id][3][SN_id] = Pool[Shark_B4_StructN_i];
	VERTinfo[SHB_id][4][SN_id] = Pool[Shark_B5_StructN_i];
	VERTinfo[SHB_id][5][SN_id] = Pool[Shark_B6_StructN_i];
	VERTinfo[SHB_id][6][SN_id] = Pool[Shark_B7_StructN_i];
	VERTinfo[SHB_id][7][SN_id] = Pool[Shark_B8_StructN_i];
	VERTinfo[SHB_id][8][SN_id] = Pool[Shark_B9_StructN_i];
	VERTinfo[SHB_id][9][SN_id] = Pool[Shark_B10_StructN_i];
	VERTinfo[SHB_id][0][RN_id] = Pool[Shark_B1_ResN_i];
	VERTinfo[SHB_id][1][RN_id] = Pool[Shark_B2_ResN_i];
	VERTinfo[SHB_id][2][RN_id] = Pool[Shark_B3_ResN_i];
	VERTinfo[SHB_id][3][RN_id] = Pool[Shark_B4_ResN_i];
	VERTinfo[SHB_id][4][RN_id] = Pool[Shark_B5_ResN_i];
	VERTinfo[SHB_id][5][RN_id] = Pool[Shark_B6_ResN_i];
	VERTinfo[SHB_id][6][RN_id] = Pool[Shark_B7_ResN_i];
	VERTinfo[SHB_id][7][RN_id] = Pool[Shark_B8_ResN_i];
	VERTinfo[SHB_id][8][RN_id] = Pool[Shark_B9_ResN_i];
	VERTinfo[SHB_id][9][RN_id] = Pool[Shark_B10_ResN_i];
	VERTinfo[SHB_id][0][DEN_id] = Pool[Shark_B1_Nums_i];
	VERTinfo[SHB_id][1][DEN_id] = Pool[Shark_B2_Nums_i];
	VERTinfo[SHB_id][2][DEN_id] = Pool[Shark_B3_Nums_i];
	VERTinfo[SHB_id][3][DEN_id] = Pool[Shark_B4_Nums_i];
	VERTinfo[SHB_id][4][DEN_id] = Pool[Shark_B5_Nums_i];
	VERTinfo[SHB_id][5][DEN_id] = Pool[Shark_B6_Nums_i];
	VERTinfo[SHB_id][6][DEN_id] = Pool[Shark_B7_Nums_i];
	VERTinfo[SHB_id][7][DEN_id] = Pool[Shark_B8_Nums_i];
	VERTinfo[SHB_id][8][DEN_id] = Pool[Shark_B9_Nums_i];
	VERTinfo[SHB_id][9][DEN_id] = Pool[Shark_B10_Nums_i];

	VERTinfo[SHD_id][0][SN_id] = Pool[Shark_D1_StructN_i];
	VERTinfo[SHD_id][1][SN_id] = Pool[Shark_D2_StructN_i];
	VERTinfo[SHD_id][2][SN_id] = Pool[Shark_D3_StructN_i];
	VERTinfo[SHD_id][3][SN_id] = Pool[Shark_D4_StructN_i];
	VERTinfo[SHD_id][4][SN_id] = Pool[Shark_D5_StructN_i];
	VERTinfo[SHD_id][5][SN_id] = Pool[Shark_D6_StructN_i];
	VERTinfo[SHD_id][6][SN_id] = Pool[Shark_D7_StructN_i];
	VERTinfo[SHD_id][7][SN_id] = Pool[Shark_D8_StructN_i];
	VERTinfo[SHD_id][8][SN_id] = Pool[Shark_D9_StructN_i];
	VERTinfo[SHD_id][9][SN_id] = Pool[Shark_D10_StructN_i];
	VERTinfo[SHD_id][0][RN_id] = Pool[Shark_D1_ResN_i];
	VERTinfo[SHD_id][1][RN_id] = Pool[Shark_D2_ResN_i];
	VERTinfo[SHD_id][2][RN_id] = Pool[Shark_D3_ResN_i];
	VERTinfo[SHD_id][3][RN_id] = Pool[Shark_D4_ResN_i];
	VERTinfo[SHD_id][4][RN_id] = Pool[Shark_D5_ResN_i];
	VERTinfo[SHD_id][5][RN_id] = Pool[Shark_D6_ResN_i];
	VERTinfo[SHD_id][6][RN_id] = Pool[Shark_D7_ResN_i];
	VERTinfo[SHD_id][7][RN_id] = Pool[Shark_D8_ResN_i];
	VERTinfo[SHD_id][8][RN_id] = Pool[Shark_D9_ResN_i];
	VERTinfo[SHD_id][9][RN_id] = Pool[Shark_D10_ResN_i];
	VERTinfo[SHD_id][0][DEN_id] = Pool[Shark_D1_Nums_i];
	VERTinfo[SHD_id][1][DEN_id] = Pool[Shark_D2_Nums_i];
	VERTinfo[SHD_id][2][DEN_id] = Pool[Shark_D3_Nums_i];
	VERTinfo[SHD_id][3][DEN_id] = Pool[Shark_D4_Nums_i];
	VERTinfo[SHD_id][4][DEN_id] = Pool[Shark_D5_Nums_i];
	VERTinfo[SHD_id][5][DEN_id] = Pool[Shark_D6_Nums_i];
	VERTinfo[SHD_id][6][DEN_id] = Pool[Shark_D7_Nums_i];
	VERTinfo[SHD_id][7][DEN_id] = Pool[Shark_D8_Nums_i];
	VERTinfo[SHD_id][8][DEN_id] = Pool[Shark_D9_Nums_i];
	VERTinfo[SHD_id][9][DEN_id] = Pool[Shark_D10_Nums_i];

	VERTinfo[SHC_id][0][SN_id] = Pool[Shark_C1_StructN_i];
	VERTinfo[SHC_id][1][SN_id] = Pool[Shark_C2_StructN_i];
	VERTinfo[SHC_id][2][SN_id] = Pool[Shark_C3_StructN_i];
	VERTinfo[SHC_id][3][SN_id] = Pool[Shark_C4_StructN_i];
	VERTinfo[SHC_id][4][SN_id] = Pool[Shark_C5_StructN_i];
	VERTinfo[SHC_id][5][SN_id] = Pool[Shark_C6_StructN_i];
	VERTinfo[SHC_id][6][SN_id] = Pool[Shark_C7_StructN_i];
	VERTinfo[SHC_id][7][SN_id] = Pool[Shark_C8_StructN_i];
	VERTinfo[SHC_id][8][SN_id] = Pool[Shark_C9_StructN_i];
	VERTinfo[SHC_id][9][SN_id] = Pool[Shark_C10_StructN_i];
	VERTinfo[SHC_id][0][RN_id] = Pool[Shark_C1_ResN_i];
	VERTinfo[SHC_id][1][RN_id] = Pool[Shark_C2_ResN_i];
	VERTinfo[SHC_id][2][RN_id] = Pool[Shark_C3_ResN_i];
	VERTinfo[SHC_id][3][RN_id] = Pool[Shark_C4_ResN_i];
	VERTinfo[SHC_id][4][RN_id] = Pool[Shark_C5_ResN_i];
	VERTinfo[SHC_id][5][RN_id] = Pool[Shark_C6_ResN_i];
	VERTinfo[SHC_id][6][RN_id] = Pool[Shark_C7_ResN_i];
	VERTinfo[SHC_id][7][RN_id] = Pool[Shark_C8_ResN_i];
	VERTinfo[SHC_id][8][RN_id] = Pool[Shark_C9_ResN_i];
	VERTinfo[SHC_id][9][RN_id] = Pool[Shark_C10_ResN_i];
	VERTinfo[SHC_id][0][DEN_id] = Pool[Shark_C1_Nums_i];
	VERTinfo[SHC_id][1][DEN_id] = Pool[Shark_C2_Nums_i];
	VERTinfo[SHC_id][2][DEN_id] = Pool[Shark_C3_Nums_i];
	VERTinfo[SHC_id][3][DEN_id] = Pool[Shark_C4_Nums_i];
	VERTinfo[SHC_id][4][DEN_id] = Pool[Shark_C5_Nums_i];
	VERTinfo[SHC_id][5][DEN_id] = Pool[Shark_C6_Nums_i];
	VERTinfo[SHC_id][6][DEN_id] = Pool[Shark_C7_Nums_i];
	VERTinfo[SHC_id][7][DEN_id] = Pool[Shark_C8_Nums_i];
	VERTinfo[SHC_id][8][DEN_id] = Pool[Shark_C9_Nums_i];
	VERTinfo[SHC_id][9][DEN_id] = Pool[Shark_C10_Nums_i];

	VERTinfo[SHP_id][0][SN_id] = Pool[Shark_P1_StructN_i];
	VERTinfo[SHP_id][1][SN_id] = Pool[Shark_P2_StructN_i];
	VERTinfo[SHP_id][2][SN_id] = Pool[Shark_P3_StructN_i];
	VERTinfo[SHP_id][3][SN_id] = Pool[Shark_P4_StructN_i];
	VERTinfo[SHP_id][4][SN_id] = Pool[Shark_P5_StructN_i];
	VERTinfo[SHP_id][5][SN_id] = Pool[Shark_P6_StructN_i];
	VERTinfo[SHP_id][6][SN_id] = Pool[Shark_P7_StructN_i];
	VERTinfo[SHP_id][7][SN_id] = Pool[Shark_P8_StructN_i];
	VERTinfo[SHP_id][8][SN_id] = Pool[Shark_P9_StructN_i];
	VERTinfo[SHP_id][9][SN_id] = Pool[Shark_P10_StructN_i];
	VERTinfo[SHP_id][0][RN_id] = Pool[Shark_P1_ResN_i];
	VERTinfo[SHP_id][1][RN_id] = Pool[Shark_P2_ResN_i];
	VERTinfo[SHP_id][2][RN_id] = Pool[Shark_P3_ResN_i];
	VERTinfo[SHP_id][3][RN_id] = Pool[Shark_P4_ResN_i];
	VERTinfo[SHP_id][4][RN_id] = Pool[Shark_P5_ResN_i];
	VERTinfo[SHP_id][5][RN_id] = Pool[Shark_P6_ResN_i];
	VERTinfo[SHP_id][6][RN_id] = Pool[Shark_P7_ResN_i];
	VERTinfo[SHP_id][7][RN_id] = Pool[Shark_P8_ResN_i];
	VERTinfo[SHP_id][8][RN_id] = Pool[Shark_P9_ResN_i];
	VERTinfo[SHP_id][9][RN_id] = Pool[Shark_P10_ResN_i];
	VERTinfo[SHP_id][0][DEN_id] = Pool[Shark_P1_Nums_i];
	VERTinfo[SHP_id][1][DEN_id] = Pool[Shark_P2_Nums_i];
	VERTinfo[SHP_id][2][DEN_id] = Pool[Shark_P3_Nums_i];
	VERTinfo[SHP_id][3][DEN_id] = Pool[Shark_P4_Nums_i];
	VERTinfo[SHP_id][4][DEN_id] = Pool[Shark_P5_Nums_i];
	VERTinfo[SHP_id][5][DEN_id] = Pool[Shark_P6_Nums_i];
	VERTinfo[SHP_id][6][DEN_id] = Pool[Shark_P7_Nums_i];
	VERTinfo[SHP_id][7][DEN_id] = Pool[Shark_P8_Nums_i];
	VERTinfo[SHP_id][8][DEN_id] = Pool[Shark_P9_Nums_i];
	VERTinfo[SHP_id][9][DEN_id] = Pool[Shark_P10_Nums_i];

	VERTinfo[SHR_id][0][SN_id] = Pool[Shark_R1_StructN_i];
	VERTinfo[SHR_id][1][SN_id] = Pool[Shark_R2_StructN_i];
	VERTinfo[SHR_id][2][SN_id] = Pool[Shark_R3_StructN_i];
	VERTinfo[SHR_id][3][SN_id] = Pool[Shark_R4_StructN_i];
	VERTinfo[SHR_id][4][SN_id] = Pool[Shark_R5_StructN_i];
	VERTinfo[SHR_id][5][SN_id] = Pool[Shark_R6_StructN_i];
	VERTinfo[SHR_id][6][SN_id] = Pool[Shark_R7_StructN_i];
	VERTinfo[SHR_id][7][SN_id] = Pool[Shark_R8_StructN_i];
	VERTinfo[SHR_id][8][SN_id] = Pool[Shark_R9_StructN_i];
	VERTinfo[SHR_id][9][SN_id] = Pool[Shark_R10_StructN_i];
	VERTinfo[SHR_id][0][RN_id] = Pool[Shark_R1_ResN_i];
	VERTinfo[SHR_id][1][RN_id] = Pool[Shark_R2_ResN_i];
	VERTinfo[SHR_id][2][RN_id] = Pool[Shark_R3_ResN_i];
	VERTinfo[SHR_id][3][RN_id] = Pool[Shark_R4_ResN_i];
	VERTinfo[SHR_id][4][RN_id] = Pool[Shark_R5_ResN_i];
	VERTinfo[SHR_id][5][RN_id] = Pool[Shark_R6_ResN_i];
	VERTinfo[SHR_id][6][RN_id] = Pool[Shark_R7_ResN_i];
	VERTinfo[SHR_id][7][RN_id] = Pool[Shark_R8_ResN_i];
	VERTinfo[SHR_id][8][RN_id] = Pool[Shark_R9_ResN_i];
	VERTinfo[SHR_id][9][RN_id] = Pool[Shark_R10_ResN_i];
	VERTinfo[SHR_id][0][DEN_id] = Pool[Shark_R1_Nums_i];
	VERTinfo[SHR_id][1][DEN_id] = Pool[Shark_R2_Nums_i];
	VERTinfo[SHR_id][2][DEN_id] = Pool[Shark_R3_Nums_i];
	VERTinfo[SHR_id][3][DEN_id] = Pool[Shark_R4_Nums_i];
	VERTinfo[SHR_id][4][DEN_id] = Pool[Shark_R5_Nums_i];
	VERTinfo[SHR_id][5][DEN_id] = Pool[Shark_R6_Nums_i];
	VERTinfo[SHR_id][6][DEN_id] = Pool[Shark_R7_Nums_i];
	VERTinfo[SHR_id][7][DEN_id] = Pool[Shark_R8_Nums_i];
	VERTinfo[SHR_id][8][DEN_id] = Pool[Shark_R9_Nums_i];
	VERTinfo[SHR_id][9][DEN_id] = Pool[Shark_R10_Nums_i];

	VERTinfo[SSK_id][0][SN_id] = Pool[SkateRay1_StructN_i];
	VERTinfo[SSK_id][1][SN_id] = Pool[SkateRay2_StructN_i];
	VERTinfo[SSK_id][2][SN_id] = Pool[SkateRay3_StructN_i];
	VERTinfo[SSK_id][3][SN_id] = Pool[SkateRay4_StructN_i];
	VERTinfo[SSK_id][4][SN_id] = Pool[SkateRay5_StructN_i];
	VERTinfo[SSK_id][5][SN_id] = Pool[SkateRay6_StructN_i];
	VERTinfo[SSK_id][6][SN_id] = Pool[SkateRay7_StructN_i];
	VERTinfo[SSK_id][7][SN_id] = Pool[SkateRay8_StructN_i];
	VERTinfo[SSK_id][8][SN_id] = Pool[SkateRay9_StructN_i];
	VERTinfo[SSK_id][9][SN_id] = Pool[SkateRay10_StructN_i];
	VERTinfo[SSK_id][0][RN_id] = Pool[SkateRay1_ResN_i];
	VERTinfo[SSK_id][1][RN_id] = Pool[SkateRay2_ResN_i];
	VERTinfo[SSK_id][2][RN_id] = Pool[SkateRay3_ResN_i];
	VERTinfo[SSK_id][3][RN_id] = Pool[SkateRay4_ResN_i];
	VERTinfo[SSK_id][4][RN_id] = Pool[SkateRay5_ResN_i];
	VERTinfo[SSK_id][5][RN_id] = Pool[SkateRay6_ResN_i];
	VERTinfo[SSK_id][6][RN_id] = Pool[SkateRay7_ResN_i];
	VERTinfo[SSK_id][7][RN_id] = Pool[SkateRay8_ResN_i];
	VERTinfo[SSK_id][8][RN_id] = Pool[SkateRay9_ResN_i];
	VERTinfo[SSK_id][9][RN_id] = Pool[SkateRay10_ResN_i];
	VERTinfo[SSK_id][0][DEN_id] = Pool[SkateRay1_Nums_i];
	VERTinfo[SSK_id][1][DEN_id] = Pool[SkateRay2_Nums_i];
	VERTinfo[SSK_id][2][DEN_id] = Pool[SkateRay3_Nums_i];
	VERTinfo[SSK_id][3][DEN_id] = Pool[SkateRay4_Nums_i];
	VERTinfo[SSK_id][4][DEN_id] = Pool[SkateRay5_Nums_i];
	VERTinfo[SSK_id][5][DEN_id] = Pool[SkateRay6_Nums_i];
	VERTinfo[SSK_id][6][DEN_id] = Pool[SkateRay7_Nums_i];
	VERTinfo[SSK_id][7][DEN_id] = Pool[SkateRay8_Nums_i];
	VERTinfo[SSK_id][8][DEN_id] = Pool[SkateRay9_Nums_i];
	VERTinfo[SSK_id][9][DEN_id] = Pool[SkateRay10_Nums_i];

	VERTinfo[SB_id][0][SN_id] = Pool[Seabird1_StructN_i];
	VERTinfo[SB_id][1][SN_id] = Pool[Seabird2_StructN_i];
	VERTinfo[SB_id][2][SN_id] = Pool[Seabird3_StructN_i];
	VERTinfo[SB_id][3][SN_id] = Pool[Seabird4_StructN_i];
	VERTinfo[SB_id][4][SN_id] = Pool[Seabird5_StructN_i];
	VERTinfo[SB_id][5][SN_id] = Pool[Seabird6_StructN_i];
	VERTinfo[SB_id][6][SN_id] = Pool[Seabird7_StructN_i];
	VERTinfo[SB_id][7][SN_id] = Pool[Seabird8_StructN_i];
	VERTinfo[SB_id][8][SN_id] = Pool[Seabird9_StructN_i];
	VERTinfo[SB_id][9][SN_id] = Pool[Seabird10_StructN_i];
	VERTinfo[SB_id][0][RN_id] = Pool[Seabird1_ResN_i];
	VERTinfo[SB_id][1][RN_id] = Pool[Seabird2_ResN_i];
	VERTinfo[SB_id][2][RN_id] = Pool[Seabird3_ResN_i];
	VERTinfo[SB_id][3][RN_id] = Pool[Seabird4_ResN_i];
	VERTinfo[SB_id][4][RN_id] = Pool[Seabird5_ResN_i];
	VERTinfo[SB_id][5][RN_id] = Pool[Seabird6_ResN_i];
	VERTinfo[SB_id][6][RN_id] = Pool[Seabird7_ResN_i];
	VERTinfo[SB_id][7][RN_id] = Pool[Seabird8_ResN_i];
	VERTinfo[SB_id][8][RN_id] = Pool[Seabird9_ResN_i];
	VERTinfo[SB_id][9][RN_id] = Pool[Seabird10_ResN_i];
	VERTinfo[SB_id][0][DEN_id] = Pool[Seabird1_Nums_i];
	VERTinfo[SB_id][1][DEN_id] = Pool[Seabird2_Nums_i];
	VERTinfo[SB_id][2][DEN_id] = Pool[Seabird3_Nums_i];
	VERTinfo[SB_id][3][DEN_id] = Pool[Seabird4_Nums_i];
	VERTinfo[SB_id][4][DEN_id] = Pool[Seabird5_Nums_i];
	VERTinfo[SB_id][5][DEN_id] = Pool[Seabird6_Nums_i];
	VERTinfo[SB_id][6][DEN_id] = Pool[Seabird7_Nums_i];
	VERTinfo[SB_id][7][DEN_id] = Pool[Seabird8_Nums_i];
	VERTinfo[SB_id][8][DEN_id] = Pool[Seabird9_Nums_i];
	VERTinfo[SB_id][9][DEN_id] = Pool[Seabird10_Nums_i];
	
	VERTinfo[SP_id][0][SN_id] = Pool[Penguin1_StructN_i];
	VERTinfo[SP_id][1][SN_id] = Pool[Penguin2_StructN_i];
	VERTinfo[SP_id][2][SN_id] = Pool[Penguin3_StructN_i];
	VERTinfo[SP_id][3][SN_id] = Pool[Penguin4_StructN_i];
	VERTinfo[SP_id][4][SN_id] = Pool[Penguin5_StructN_i];
	VERTinfo[SP_id][5][SN_id] = Pool[Penguin6_StructN_i];
	VERTinfo[SP_id][6][SN_id] = Pool[Penguin7_StructN_i];
	VERTinfo[SP_id][7][SN_id] = Pool[Penguin8_StructN_i];
	VERTinfo[SP_id][8][SN_id] = Pool[Penguin9_StructN_i];
	VERTinfo[SP_id][9][SN_id] = Pool[Penguin10_StructN_i];
	VERTinfo[SP_id][0][RN_id] = Pool[Penguin1_ResN_i];
	VERTinfo[SP_id][1][RN_id] = Pool[Penguin2_ResN_i];
	VERTinfo[SP_id][2][RN_id] = Pool[Penguin3_ResN_i];
	VERTinfo[SP_id][3][RN_id] = Pool[Penguin4_ResN_i];
	VERTinfo[SP_id][4][RN_id] = Pool[Penguin5_ResN_i];
	VERTinfo[SP_id][5][RN_id] = Pool[Penguin6_ResN_i];
	VERTinfo[SP_id][6][RN_id] = Pool[Penguin7_ResN_i];
	VERTinfo[SP_id][7][RN_id] = Pool[Penguin8_ResN_i];
	VERTinfo[SP_id][8][RN_id] = Pool[Penguin9_ResN_i];
	VERTinfo[SP_id][9][RN_id] = Pool[Penguin10_ResN_i];
	VERTinfo[SP_id][0][DEN_id] = Pool[Penguin1_Nums_i];
	VERTinfo[SP_id][1][DEN_id] = Pool[Penguin2_Nums_i];
	VERTinfo[SP_id][2][DEN_id] = Pool[Penguin3_Nums_i];
	VERTinfo[SP_id][3][DEN_id] = Pool[Penguin4_Nums_i];
	VERTinfo[SP_id][4][DEN_id] = Pool[Penguin5_Nums_i];
	VERTinfo[SP_id][5][DEN_id] = Pool[Penguin6_Nums_i];
	VERTinfo[SP_id][6][DEN_id] = Pool[Penguin7_Nums_i];
	VERTinfo[SP_id][7][DEN_id] = Pool[Penguin8_Nums_i];
	VERTinfo[SP_id][8][DEN_id] = Pool[Penguin9_Nums_i];
	VERTinfo[SP_id][9][DEN_id] = Pool[Penguin10_Nums_i];
	
	VERTinfo[REP_id][0][SN_id] = Pool[Reptile1_StructN_i];
	VERTinfo[REP_id][1][SN_id] = Pool[Reptile2_StructN_i];
	VERTinfo[REP_id][2][SN_id] = Pool[Reptile3_StructN_i];
	VERTinfo[REP_id][3][SN_id] = Pool[Reptile4_StructN_i];
	VERTinfo[REP_id][4][SN_id] = Pool[Reptile5_StructN_i];
	VERTinfo[REP_id][5][SN_id] = Pool[Reptile6_StructN_i];
	VERTinfo[REP_id][6][SN_id] = Pool[Reptile7_StructN_i];
	VERTinfo[REP_id][7][SN_id] = Pool[Reptile8_StructN_i];
	VERTinfo[REP_id][8][SN_id] = Pool[Reptile9_StructN_i];
	VERTinfo[REP_id][9][SN_id] = Pool[Reptile10_StructN_i];
	VERTinfo[REP_id][0][RN_id] = Pool[Reptile1_ResN_i];
	VERTinfo[REP_id][1][RN_id] = Pool[Reptile2_ResN_i];
	VERTinfo[REP_id][2][RN_id] = Pool[Reptile3_ResN_i];
	VERTinfo[REP_id][3][RN_id] = Pool[Reptile4_ResN_i];
	VERTinfo[REP_id][4][RN_id] = Pool[Reptile5_ResN_i];
	VERTinfo[REP_id][5][RN_id] = Pool[Reptile6_ResN_i];
	VERTinfo[REP_id][6][RN_id] = Pool[Reptile7_ResN_i];
	VERTinfo[REP_id][7][RN_id] = Pool[Reptile8_ResN_i];
	VERTinfo[REP_id][8][RN_id] = Pool[Reptile9_ResN_i];
	VERTinfo[REP_id][9][RN_id] = Pool[Reptile10_ResN_i];
	VERTinfo[REP_id][0][DEN_id] = Pool[Reptile1_Nums_i];
	VERTinfo[REP_id][1][DEN_id] = Pool[Reptile2_Nums_i];
	VERTinfo[REP_id][2][DEN_id] = Pool[Reptile3_Nums_i];
	VERTinfo[REP_id][3][DEN_id] = Pool[Reptile4_Nums_i];
	VERTinfo[REP_id][4][DEN_id] = Pool[Reptile5_Nums_i];
	VERTinfo[REP_id][5][DEN_id] = Pool[Reptile6_Nums_i];
	VERTinfo[REP_id][6][DEN_id] = Pool[Reptile7_Nums_i];
	VERTinfo[REP_id][7][DEN_id] = Pool[Reptile8_Nums_i];
	VERTinfo[REP_id][8][DEN_id] = Pool[Reptile9_Nums_i];
	VERTinfo[REP_id][9][DEN_id] = Pool[Reptile10_Nums_i];
	
	VERTinfo[PIN_id][0][SN_id] = Pool[Pinniped1_StructN_i];
	VERTinfo[PIN_id][1][SN_id] = Pool[Pinniped2_StructN_i];
	VERTinfo[PIN_id][2][SN_id] = Pool[Pinniped3_StructN_i];
	VERTinfo[PIN_id][3][SN_id] = Pool[Pinniped4_StructN_i];
	VERTinfo[PIN_id][4][SN_id] = Pool[Pinniped5_StructN_i];
	VERTinfo[PIN_id][5][SN_id] = Pool[Pinniped6_StructN_i];
	VERTinfo[PIN_id][6][SN_id] = Pool[Pinniped7_StructN_i];
	VERTinfo[PIN_id][7][SN_id] = Pool[Pinniped8_StructN_i];
	VERTinfo[PIN_id][8][SN_id] = Pool[Pinniped9_StructN_i];
	VERTinfo[PIN_id][9][SN_id] = Pool[Pinniped10_StructN_i];
	VERTinfo[PIN_id][0][RN_id] = Pool[Pinniped1_ResN_i];
	VERTinfo[PIN_id][1][RN_id] = Pool[Pinniped2_ResN_i];
	VERTinfo[PIN_id][2][RN_id] = Pool[Pinniped3_ResN_i];
	VERTinfo[PIN_id][3][RN_id] = Pool[Pinniped4_ResN_i];
	VERTinfo[PIN_id][4][RN_id] = Pool[Pinniped5_ResN_i];
	VERTinfo[PIN_id][5][RN_id] = Pool[Pinniped6_ResN_i];
	VERTinfo[PIN_id][6][RN_id] = Pool[Pinniped7_ResN_i];
	VERTinfo[PIN_id][7][RN_id] = Pool[Pinniped8_ResN_i];
	VERTinfo[PIN_id][8][RN_id] = Pool[Pinniped9_ResN_i];
	VERTinfo[PIN_id][9][RN_id] = Pool[Pinniped10_ResN_i];
	VERTinfo[PIN_id][0][DEN_id] = Pool[Pinniped1_Nums_i];
	VERTinfo[PIN_id][1][DEN_id] = Pool[Pinniped2_Nums_i];
	VERTinfo[PIN_id][2][DEN_id] = Pool[Pinniped3_Nums_i];
	VERTinfo[PIN_id][3][DEN_id] = Pool[Pinniped4_Nums_i];
	VERTinfo[PIN_id][4][DEN_id] = Pool[Pinniped5_Nums_i];
	VERTinfo[PIN_id][5][DEN_id] = Pool[Pinniped6_Nums_i];
	VERTinfo[PIN_id][6][DEN_id] = Pool[Pinniped7_Nums_i];
	VERTinfo[PIN_id][7][DEN_id] = Pool[Pinniped8_Nums_i];
	VERTinfo[PIN_id][8][DEN_id] = Pool[Pinniped9_Nums_i];
	VERTinfo[PIN_id][9][DEN_id] = Pool[Pinniped10_Nums_i];

	VERTinfo[WDG_id][0][SN_id] = Pool[Dugong1_StructN_i];
	VERTinfo[WDG_id][1][SN_id] = Pool[Dugong2_StructN_i];
	VERTinfo[WDG_id][2][SN_id] = Pool[Dugong3_StructN_i];
	VERTinfo[WDG_id][3][SN_id] = Pool[Dugong4_StructN_i];
	VERTinfo[WDG_id][4][SN_id] = Pool[Dugong5_StructN_i];
	VERTinfo[WDG_id][5][SN_id] = Pool[Dugong6_StructN_i];
	VERTinfo[WDG_id][6][SN_id] = Pool[Dugong7_StructN_i];
	VERTinfo[WDG_id][7][SN_id] = Pool[Dugong8_StructN_i];
	VERTinfo[WDG_id][8][SN_id] = Pool[Dugong9_StructN_i];
	VERTinfo[WDG_id][9][SN_id] = Pool[Dugong10_StructN_i];
	VERTinfo[WDG_id][0][RN_id] = Pool[Dugong1_ResN_i];
	VERTinfo[WDG_id][1][RN_id] = Pool[Dugong2_ResN_i];
	VERTinfo[WDG_id][2][RN_id] = Pool[Dugong3_ResN_i];
	VERTinfo[WDG_id][3][RN_id] = Pool[Dugong4_ResN_i];
	VERTinfo[WDG_id][4][RN_id] = Pool[Dugong5_ResN_i];
	VERTinfo[WDG_id][5][RN_id] = Pool[Dugong6_ResN_i];
	VERTinfo[WDG_id][6][RN_id] = Pool[Dugong7_ResN_i];
	VERTinfo[WDG_id][7][RN_id] = Pool[Dugong8_ResN_i];
	VERTinfo[WDG_id][8][RN_id] = Pool[Dugong9_ResN_i];
	VERTinfo[WDG_id][9][RN_id] = Pool[Dugong10_ResN_i];
	VERTinfo[WDG_id][0][DEN_id] = Pool[Dugong1_Nums_i];
	VERTinfo[WDG_id][1][DEN_id] = Pool[Dugong2_Nums_i];
	VERTinfo[WDG_id][2][DEN_id] = Pool[Dugong3_Nums_i];
	VERTinfo[WDG_id][3][DEN_id] = Pool[Dugong4_Nums_i];
	VERTinfo[WDG_id][4][DEN_id] = Pool[Dugong5_Nums_i];
	VERTinfo[WDG_id][5][DEN_id] = Pool[Dugong6_Nums_i];
	VERTinfo[WDG_id][6][DEN_id] = Pool[Dugong7_Nums_i];
	VERTinfo[WDG_id][7][DEN_id] = Pool[Dugong8_Nums_i];
	VERTinfo[WDG_id][8][DEN_id] = Pool[Dugong9_Nums_i];
	VERTinfo[WDG_id][9][DEN_id] = Pool[Dugong10_Nums_i];

	VERTinfo[WHB_id][0][SN_id] = Pool[Whale_Baleen1_StructN_i];
	VERTinfo[WHB_id][1][SN_id] = Pool[Whale_Baleen2_StructN_i];
	VERTinfo[WHB_id][2][SN_id] = Pool[Whale_Baleen3_StructN_i];
	VERTinfo[WHB_id][3][SN_id] = Pool[Whale_Baleen4_StructN_i];
	VERTinfo[WHB_id][4][SN_id] = Pool[Whale_Baleen5_StructN_i];
	VERTinfo[WHB_id][5][SN_id] = Pool[Whale_Baleen6_StructN_i];
	VERTinfo[WHB_id][6][SN_id] = Pool[Whale_Baleen7_StructN_i];
	VERTinfo[WHB_id][7][SN_id] = Pool[Whale_Baleen8_StructN_i];
	VERTinfo[WHB_id][8][SN_id] = Pool[Whale_Baleen9_StructN_i];
	VERTinfo[WHB_id][9][SN_id] = Pool[Whale_Baleen10_StructN_i];
	VERTinfo[WHB_id][0][RN_id] = Pool[Whale_Baleen1_ResN_i];
	VERTinfo[WHB_id][1][RN_id] = Pool[Whale_Baleen2_ResN_i];
	VERTinfo[WHB_id][2][RN_id] = Pool[Whale_Baleen3_ResN_i];
	VERTinfo[WHB_id][3][RN_id] = Pool[Whale_Baleen4_ResN_i];
	VERTinfo[WHB_id][4][RN_id] = Pool[Whale_Baleen5_ResN_i];
	VERTinfo[WHB_id][5][RN_id] = Pool[Whale_Baleen6_ResN_i];
	VERTinfo[WHB_id][6][RN_id] = Pool[Whale_Baleen7_ResN_i];
	VERTinfo[WHB_id][7][RN_id] = Pool[Whale_Baleen8_ResN_i];
	VERTinfo[WHB_id][8][RN_id] = Pool[Whale_Baleen9_ResN_i];
	VERTinfo[WHB_id][9][RN_id] = Pool[Whale_Baleen10_ResN_i];
	VERTinfo[WHB_id][0][DEN_id] = Pool[Whale_Baleen1_Nums_i];
	VERTinfo[WHB_id][1][DEN_id] = Pool[Whale_Baleen2_Nums_i];
	VERTinfo[WHB_id][2][DEN_id] = Pool[Whale_Baleen3_Nums_i];
	VERTinfo[WHB_id][3][DEN_id] = Pool[Whale_Baleen4_Nums_i];
	VERTinfo[WHB_id][4][DEN_id] = Pool[Whale_Baleen5_Nums_i];
	VERTinfo[WHB_id][5][DEN_id] = Pool[Whale_Baleen6_Nums_i];
	VERTinfo[WHB_id][6][DEN_id] = Pool[Whale_Baleen7_Nums_i];
	VERTinfo[WHB_id][7][DEN_id] = Pool[Whale_Baleen8_Nums_i];
	VERTinfo[WHB_id][8][DEN_id] = Pool[Whale_Baleen9_Nums_i];
	VERTinfo[WHB_id][9][DEN_id] = Pool[Whale_Baleen10_Nums_i];

	VERTinfo[WHT_id][0][SN_id] = Pool[Whale_Tooth1_StructN_i];
	VERTinfo[WHT_id][1][SN_id] = Pool[Whale_Tooth2_StructN_i];
	VERTinfo[WHT_id][2][SN_id] = Pool[Whale_Tooth3_StructN_i];
	VERTinfo[WHT_id][3][SN_id] = Pool[Whale_Tooth4_StructN_i];
	VERTinfo[WHT_id][4][SN_id] = Pool[Whale_Tooth5_StructN_i];
	VERTinfo[WHT_id][5][SN_id] = Pool[Whale_Tooth6_StructN_i];
	VERTinfo[WHT_id][6][SN_id] = Pool[Whale_Tooth7_StructN_i];
	VERTinfo[WHT_id][7][SN_id] = Pool[Whale_Tooth8_StructN_i];
	VERTinfo[WHT_id][8][SN_id] = Pool[Whale_Tooth9_StructN_i];
	VERTinfo[WHT_id][9][SN_id] = Pool[Whale_Tooth10_StructN_i];
	VERTinfo[WHT_id][0][RN_id] = Pool[Whale_Tooth1_ResN_i];
	VERTinfo[WHT_id][1][RN_id] = Pool[Whale_Tooth2_ResN_i];
	VERTinfo[WHT_id][2][RN_id] = Pool[Whale_Tooth3_ResN_i];
	VERTinfo[WHT_id][3][RN_id] = Pool[Whale_Tooth4_ResN_i];
	VERTinfo[WHT_id][4][RN_id] = Pool[Whale_Tooth5_ResN_i];
	VERTinfo[WHT_id][5][RN_id] = Pool[Whale_Tooth6_ResN_i];
	VERTinfo[WHT_id][6][RN_id] = Pool[Whale_Tooth7_ResN_i];
	VERTinfo[WHT_id][7][RN_id] = Pool[Whale_Tooth8_ResN_i];
	VERTinfo[WHT_id][8][RN_id] = Pool[Whale_Tooth9_ResN_i];
	VERTinfo[WHT_id][9][RN_id] = Pool[Whale_Tooth10_ResN_i];
	VERTinfo[WHT_id][0][DEN_id] = Pool[Whale_Tooth1_Nums_i];
	VERTinfo[WHT_id][1][DEN_id] = Pool[Whale_Tooth2_Nums_i];
	VERTinfo[WHT_id][2][DEN_id] = Pool[Whale_Tooth3_Nums_i];
	VERTinfo[WHT_id][3][DEN_id] = Pool[Whale_Tooth4_Nums_i];
	VERTinfo[WHT_id][4][DEN_id] = Pool[Whale_Tooth5_Nums_i];
	VERTinfo[WHT_id][5][DEN_id] = Pool[Whale_Tooth6_Nums_i];
	VERTinfo[WHT_id][6][DEN_id] = Pool[Whale_Tooth7_Nums_i];
	VERTinfo[WHT_id][7][DEN_id] = Pool[Whale_Tooth8_Nums_i];
	VERTinfo[WHT_id][8][DEN_id] = Pool[Whale_Tooth9_Nums_i];
	VERTinfo[WHT_id][9][DEN_id] = Pool[Whale_Tooth10_Nums_i];

	VERTinfo[WHS_id][0][SN_id] = Pool[Whale_Small1_StructN_i];
	VERTinfo[WHS_id][1][SN_id] = Pool[Whale_Small2_StructN_i];
	VERTinfo[WHS_id][2][SN_id] = Pool[Whale_Small3_StructN_i];
	VERTinfo[WHS_id][3][SN_id] = Pool[Whale_Small4_StructN_i];
	VERTinfo[WHS_id][4][SN_id] = Pool[Whale_Small5_StructN_i];
	VERTinfo[WHS_id][5][SN_id] = Pool[Whale_Small6_StructN_i];
	VERTinfo[WHS_id][6][SN_id] = Pool[Whale_Small7_StructN_i];
	VERTinfo[WHS_id][7][SN_id] = Pool[Whale_Small8_StructN_i];
	VERTinfo[WHS_id][8][SN_id] = Pool[Whale_Small9_StructN_i];
	VERTinfo[WHS_id][9][SN_id] = Pool[Whale_Small10_StructN_i];
	VERTinfo[WHS_id][0][RN_id] = Pool[Whale_Small1_ResN_i];
	VERTinfo[WHS_id][1][RN_id] = Pool[Whale_Small2_ResN_i];
	VERTinfo[WHS_id][2][RN_id] = Pool[Whale_Small3_ResN_i];
	VERTinfo[WHS_id][3][RN_id] = Pool[Whale_Small4_ResN_i];
	VERTinfo[WHS_id][4][RN_id] = Pool[Whale_Small5_ResN_i];
	VERTinfo[WHS_id][5][RN_id] = Pool[Whale_Small6_ResN_i];
	VERTinfo[WHS_id][6][RN_id] = Pool[Whale_Small7_ResN_i];
	VERTinfo[WHS_id][7][RN_id] = Pool[Whale_Small8_ResN_i];
	VERTinfo[WHS_id][8][RN_id] = Pool[Whale_Small9_ResN_i];
	VERTinfo[WHS_id][9][RN_id] = Pool[Whale_Small10_ResN_i];
	VERTinfo[WHS_id][0][DEN_id] = Pool[Whale_Small1_Nums_i];
	VERTinfo[WHS_id][1][DEN_id] = Pool[Whale_Small2_Nums_i];
	VERTinfo[WHS_id][2][DEN_id] = Pool[Whale_Small3_Nums_i];
	VERTinfo[WHS_id][3][DEN_id] = Pool[Whale_Small4_Nums_i];
	VERTinfo[WHS_id][4][DEN_id] = Pool[Whale_Small5_Nums_i];
	VERTinfo[WHS_id][5][DEN_id] = Pool[Whale_Small6_Nums_i];
	VERTinfo[WHS_id][6][DEN_id] = Pool[Whale_Small7_Nums_i];
	VERTinfo[WHS_id][7][DEN_id] = Pool[Whale_Small8_Nums_i];
	VERTinfo[WHS_id][8][DEN_id] = Pool[Whale_Small9_Nums_i];
	VERTinfo[WHS_id][9][DEN_id] = Pool[Whale_Small10_Nums_i];

	CHLa = Pool[Chl_a_i];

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
	plankton = Pool[Diatom_N_i] + Pool[MicroZoo_N_i] + Pool[Zoo_N_i];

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

			if( bm->TofY == Spawn_Now[species]) {
				TotSpawn = 0.0;

				/* If spawn outside model and in first dynamic box then add 
					in spawning due to migrants */
				if((localised_recruit == external_reprod) && ((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer))){
					for(ij=0; ij <3; ij++){
						for(cohort=num_cohorts; cohort>=0; cohort--){		
							MigIndSpawn = bm->FSPB[species][cohort] * Spawn(species, KSPA_sp, FSP_sp, 
								Migration[spmig][ij][cohort][SN_id], Migration[spmig][ij][cohort][RN_id],
								bm->FSPB[species][cohort], llogfp);
							TotSpawn += MigIndSpawn * Migration[species][ij][cohort][DEN_id];
							Migration[species][ij][cohort][RN_id] -= MigIndSpawn;
							
							/* If semelparous reproduction */
							if(flagmother < 0)
								Migration[species][ij][cohort][DEN_id] *= (1.0 - bm->FSPB[species][cohort]);
						}

						/**/
						if(do_debug && (bm->which_check == species)){
							fprintf(llogfp,"Time: %e, %s spawned (%e)\n", bm->dayt, bm->spNAME[species], TotSpawn);
						}
						/**/
					}
				}

				for(cohort=num_cohorts; cohort>=0; cohort--){		
					/* Animals in this box spawn */
					IndSpawn[cohort] = bm->FSPB[species][cohort] * Spawn(species, KSPA_sp, FSP_sp, 
						VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id],
						bm->FSPB[species][cohort], llogfp);
					TotSpawn += IndSpawn[cohort] * VERTinfo[species][cohort][DEN_id];

					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s TotSpawn: %e, IndSpawn[%d]: %e, DEN: %e, FSPB: %e, SN: %e, RN: %e, FSP: %e, KSPA: %e\n",
							bm->dayt, bm->spNAME[species], TotSpawn, cohort, IndSpawn[cohort], VERTinfo[species][cohort][DEN_id], bm->FSPB[species][cohort], VERTinfo[species][cohort][SN_id], VERTinfo[species][cohort][RN_id], FSP_sp, KSPA_sp);
					}
					
					/* If semelparous reproduction */
					if(flagmother < 0){
						/* In case need to do aging correct adult abundance directly */
						VERTinfo[species][cohort][DEN_id] *= (1.0 - bm->FSPB[species][cohort]);
						
						/* If not at same time aging then need to update the shift values */
						shiftVERT[species][cohort][DEN_id] = (1.0 - bm->FSPB[species][cohort]) * VERTinfo[species][cohort][DEN_id];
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
				case BevHolt_rand_recruit:	/* Spawn is based on Beverton Holt with lognormal variation and 
						dependence on plankton levels  - so uses spawn calculated above */
				case recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
					spawn calculated above */
				case force_recover_recruit: /* Beverton-Holt stock-recruit relationship - so uses
					spawn calculated above */
				case Ricker_recruit: /* Ricker - so uses	spawn calculated above */
				case SSB_BevHolt_recruit:/* Standard Beverton Holt */
				case linear_recruit:/* Pupping or calving linearly dependent on maternal condition */
					VERTembryo[species][stock_id] += TotSpawn;
					break;
				case fixed_linear_recruit:/* Pupping or calving a fixed number per adult spawning */
					for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
						VERTembryo[species][stock_id] += recSTOCK[species][stock_id] * KDENR_sp * bm->FSPB[species][cohort] * VERTinfo[species][cohort][DEN_id];

						/*
						if(do_debug && (bm->which_check == species)){
							fprintf(llogfp,"species %s, case: %d, VERTembryo[%d][%d]: %e, KDENR_sp: %e, FSPB-%d: %e, den-%d: %e\n", 
								bm->spNAME[species], recruit_sp, species, stock_id, VERTembryo[species][stock_id], KDENR_sp, cohort, bm->FSPB[species][cohort], cohort, VERTinfo[species][cohort][DEN_id]);
						}
						*/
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
				case BevHolt_rand_recruit:	/* Spawn is based on Beverton Holt with lognormal variation and 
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

				if(do_debug && (bm->which_check == species)){
					fprintf(llogfp,"Time: %e, box%d-%d, species %s, case: %d, temprec: %e\n", 
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], recruit_sp, temprec);
				}

				/* Temperature effects */
				if(temp_sensitive_sp){
					if(sp_q10eff == 1){
						temprec *= bm->temp_influence;
					} else if(sp_q10eff == 2) {
						temprec /= bm->temp_influence;
					} 

					if(H2Otemp < min_spawntemp_sp)
						temprec *= 0.0;
					else if(H2Otemp > max_spawntemp_sp)
						temprec *= 0.0;
				}

				/* Environmental forcing */
				if(bm->flagtsforcerecruit){
					enviro_force = tsEval(bm->env_force, envforceid, bm->t);
					temprec *= enviro_force;

					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp, "Time: %e, box%d-%d, species %s, temprec: %e, enviro_force: %e\n",
							bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[species], temprec, enviro_force);
					}

				}

				/* If considering a vertebrate group in an area that is too shallow to have 
				all the water column layers present	rescale */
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
					quit("No code for this yet\n");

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
					yoysum = 0;
					for(i=0; i<maxstock_id; i++){
						yoysum += VERTembryo[species][i];
						tot_yoy[species][i] = VERTembryo[species][i];
					}
					fprintf(llogfp,"At %e species %s has %e YOY (biom = %e) which should arrive %d to %d (wrap? %d wrapold: %d)\n", 
						bm->dayt, bm->spNAME[species], yoysum, yoysum * (KWRR_sp+KWSR_sp) * bm->X_CN * mg_2_tonne, StartDay[species], EndDay[species], Wrap[species], WrapOld[species]);
					
					fished_chrt = (int)(bm->SP_prms[species][Age95pcntV_id]);
					if(fished_chrt < (bm->K_num_cohorts/2))
						fished_chrt = (bm->K_num_cohorts/2);
						
					if(!fished_chrt){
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

					/**/
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s nowrap recruitSPden: %e, num_recruits%d-%d: %e, temprec: %e, RecruitPeriod: %d\n",
							bm->dayt, bm->spNAME[species], recruitSPden, bm->current_box, wclayer, num_recruits[bm->current_box][wclayer][species], temprec, RecruitPeriod[species]);
					}
					/**/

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

					/*
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s wrap recruitSPden: %e, num_recruits_old%d-%d: %e, temprec: %e, RecruitPeriodOld: %d, flagtrecruit: %d\n",
							bm->dayt, bm->spNAME[species], recruitSPden, bm->current_box, wclayer, num_recruits_old[bm->current_box][wclayer][species], temprec, RecruitPeriodOld[species], flagtrecruitdistrib);
					}
					*/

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

				if((sp_ddepend_move == 1) && (bm->current_layer = bm->boxes[bm->current_box].nz - 1)){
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
						if(i < 0) i = 0;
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
										/ (Migration[spmig][ij][cohort+1][DEN_id] + mignum + small);
									Migration[spmig][ij][cohort+1][RN_id] = (Migration[spmig][ij][cohort+1][RN_id] * Migration[spmig][ij][cohort+1][DEN_id]
										+ mignum * Migration[spmig][ij][cohort][RN_id]) 
										/ (Migration[spmig][ij][cohort+1][DEN_id] + mignum + small);
									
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

				starting_num = VERTinfo[species][cohort][DEN_id] - lostden;	// lostden is due to aging up
				new_num = starting_num + coming_SPden + small;

				/* If not already in terms of absolute numbers make it so */
				if(!need_update){
					/* Initialise in first cell */
					if((bm->current_box == bm->first_box) && (bm->current_layer == bm->top_layer)){
						for(nc=0; nc<sp_AgeClassSize; nc++){
							recVERTpopratio[stock_id][species][nc] = 0.0;
						}
					}			

					for(i=(int)(sp_AgeClassSize-1); i>=0; i--){
						recVERTpopratio[stock_id][species][i] += VERTinfo[species][cohort][DEN_id]	* boxVERTpopratio[bm->current_box][bm->current_layer][species][cohort][i];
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
									bm->tempVERTpopratio[mxk][species][cohort][0] += (MIGrecruit[species][migi] / maxstock_id);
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
				so don't need to update	age distribution */
				if(bm->current_box == bm->last_box && !bm->current_layer)
					bm->SP_prms[species][firstrecday_id] = 0;

			}


			/* Update flags */
			bm->SP_prms[species][need_update_id] = need_update;
			bm->SP_prms[species][need_recupdate_id] = need_recupdate;
			bm->SP_prms[species][need_matupdate_id] = need_matupdate;

			/* Update sizes of smallest age class - calculate new sn and rn */
			cohort = 0;
			starting_num = VERTinfo[species][cohort][DEN_id] - lostden;	// lostden is due to aging up
			new_num = starting_num + recruitSPden + small;
			shiftVERT[species][cohort][SN_id] = (KWSR_sp * recruitSPden + VERTinfo[species][cohort][SN_id] * starting_num) / new_num;
			shiftVERT[species][cohort][RN_id] = (KWRR_sp * recruitSPden + (VERTinfo[species][cohort][RN_id] - IndSpawn[cohort]) * starting_num) / new_num;

			/**/
			if((recruitSPden > 0) && do_debug && (bm->which_check == species)){
				fprintf(llogfp,"Time: %e, %s shiftVERT-SN: %e, KWSR_sp: %e, recruitSPden: %e, VERTinfo-SN: %e, starting_num: %e, new_num: %e\n",
					bm->dayt, bm->spNAME[species], shiftVERT[species][cohort][SN_id], KWSR_sp, recruitSPden, VERTinfo[species][cohort][SN_id], starting_num, new_num);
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
				vids = bm->VERTind[species][i][SN_id];
				vidr = bm->VERTind[species][i][RN_id];
				vidd = bm->VERTind[species][i][DEN_id];

				/* Update any loses due to spawning */
				Pool[vidr] -= IndSpawn[i]; 

				/* Update numbers remaining after aging up - numbers added occurs in update */
				if( shiftVERTON[species] > 0 ){
					Pool[vidd] = shiftVERT[species][i][DEN_id];

					/*
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp, "Time: %e, %s-%d newPool: %e\n",
							bm->dayt, bm->spNAME[species], cohort, Pool[vidd]);
					}
					*/
				}

				/* For the youngest age class update all characteristics */
				if(!i){
					Pool[vids] = shiftVERT[species][i][SN_id];
					Pool[vidr] = shiftVERT[species][i][RN_id];
					Pool[vidd] += recruitSPden;

					/*
					if((recruitSPden > 0) && do_debug && (species == bm->which_check)){
						fprintf(llogfp, "Time: %e, %s-%d Pool[vidd]: %e, recruitSPden: %e\n",
							bm->dayt, bm->spNAME[species], cohort, Pool[vidd], recruitSPden);
					}
					*/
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

/*******************************************************************************************
Routine to update overall population age distribution arrays,
for homogeneous populations that smoothes local variations and
resets for the coming year 
*/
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
					bm->tempVERTpopratio[stock_id][sp][cohort][k] /= (totsum + small);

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
							bm->tempVERTpopratio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small);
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
							bm->tempVERTpopratio[i][sp][cohort][k] = (bm->tempVERTpopratio[i][sp][cohort][k] + bm->agingMIG[sp][cohort]) / (totsum + small);
						} else
							bm->tempVERTpopratio[i][sp][cohort][k] /= (totsum + small);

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


/*******************************************************************************************
Routine to update population age distribution for only the youngest entry,
for homogeneous populations that smoothes local variations and
resets for the coming year 
*/
void Update_RecAge_Distrib(MSEBoxModel *bm, int sp, int stock_id, int sp_ddepend_move, double ***SPinfo, FILE *llogfp)
{

	int cohort = 0, k = 0, classize = 0, maxstock_id = 0, i = 0, ij = 0, diff = 0, relk = 0,
		sp_stock_type = 0, s_id = 0, b = 0,	sp_recruitpeak = 0;
	double totsum = 0, totksum = 0, maxvalue = 0, sp_recruitRange = 0, sp_AgeClassSize = 0;
	
	if(verbose > 1)
		printf("Updating recage distribution for %s\n", bm->spNAME[sp]);

	fprintf(llogfp,"Updating recage distribution for %s\n", bm->spNAME[sp]);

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
				bm->tempVERTpopratio[stock_id][sp][cohort][k] = recVERTpopratio[stock_id][sp][k] / (totsum + small);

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
						bm->tempVERTpopratio[i][sp][cohort][k] = sumSTOCK[i][k] / (nSTOCK[i][k] + small);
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
					bm->tempVERTpopratio[i][sp][cohort][k] = recVERTpopratio[i][sp][k] / (totsum + small);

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

/********************************************************************************************
Routine to handle aging (and subsequent distribution of individuals into new age class 
- do this before movement so matches existing distribution with no discontinuities.
*/
void Update_Aged_Cohorts(MSEBoxModel *bm, FILE *llogfp)
{
	int ij = 0, k = 0, stock_id = 0, diff = 0, relk = 0, sp_stock_type = 0, sp = 0, cohort = 0, age_mat = 0,
		sn = 0, rn = 0, den = 0, maxstock = 0, need_update = 0, sp_mignum = 0, fished_chrt = 0,
		juv_mig_status = 0, adult_mig_status = 0, wk = 0, do_debug = 0;
	double dennow = 0, denup = 0, snnow = 0, rnnow = 0, totsum = 0, nextden = 0, sp_AgeSize = 0, 
		sp_AgeClassSize = 0, oldden = 0, oldSN = 0, oldRN = 0, finalmig = 0, avgsn = 0, avgrn = 0, totmig = 0;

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
						
			/* Get starting numbers for pseduo assessment */
			fished_chrt = (int)(bm->SP_prms[sp][Age95pcntV_id]);
			if(fished_chrt < (bm->K_num_cohorts/2))
				fished_chrt = (bm->K_num_cohorts/2);
						
			if(fished_chrt > 0){
				bm->calcNstart[sp][expect_id] = 0;
				for(k=0; k<maxstock; k++){
					bm->calcNstart[sp][expect_id] += bm->agingVERT[sp][fished_chrt][k][DEN_id];
				}
				fprintf(llogfp,"%s has startN = %e\n", bm->spNAME[sp], bm->calcNstart[sp][expect_id]);
			}

			/* Initialise mortality trackers for pseudo assessment */
			bm->calcMnum[sp][expect_id] = 0;
			bm->calcFnum[sp][expect_id] = 0;

			/* Initialise */
			for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
				tot_new_mat[cohort] = 0;
				for(k=0; k<maxstock; k++){
					tot_new_mat[cohort] += bm->agingVERT[sp][cohort][k][DEN_id];

					/* Correct SN and RN to average rather than cumulative value */
					bm->agingVERT[sp][cohort][k][SN_id] /= (bm->agingVERT[sp][cohort][k][DEN_id] + small);
					bm->agingVERT[sp][cohort][k][RN_id] /= (bm->agingVERT[sp][cohort][k][DEN_id] + small);

					/*
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s-chrt_aged_into%d stock: %d, agingDEN: %e, agingSN: %e, agingRN: %e\n",
							bm->dayt, bm->spNAME[sp], cohort, k, bm->agingVERT[sp][cohort][k][DEN_id], bm->agingVERT[sp][cohort][k][SN_id], bm->agingVERT[sp][cohort][k][RN_id]);
					}
					*/
				}

				if(!tot_new_mat[cohort])
					tot_new_mat[cohort] = small;
			}

			/* Get stock structure */
			for(k=0; k<maxstock; k++){
				for(cohort=0; cohort<bm->K_num_cohorts; cohort++){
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
					for(ij=0; ij<3; ij++){
						prop_mig[sp][cohort][ij] = Migration[sp][ij][cohort+1][DEN_id] / (totden[sp][cohort] + Migration[sp][ij][cohort+1][DEN_id] + small);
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
							if((MigrateIO[sp][juv_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][juv_id][sp]) && (bm->TofY <= (MigrateBack[ij][juv_id][sp]+MigrateIO[sp][juv_id][ij][Period_id])) && (bm->t/86400.0 > 0.0) ){
								juv_mig_status = 1;
							} else
								juv_mig_status = 0;
							/* Adult migration status (currently outside model domain?) */
							if((MigrateIO[sp][adult_id][ij][Period_id] > 0) && (bm->TofY >= MigrateBack[ij][adult_id][sp]) && (bm->TofY <= (MigrateBack[ij][adult_id][sp]+MigrateIO[sp][adult_id][ij][Period_id])) && (bm->t/86400.0 > 0.0) ){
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
									Migration[sp][ij][cohort+1][SN_id] += (oldden * oldSN + prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id] * bm->agingVERT[sp][cohort][k][SN_id]) / (Migration[sp][ij][cohort+1][DEN_id] + small);
									Migration[sp][ij][cohort+1][RN_id] += (oldden * oldRN + prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id] * bm->agingVERT[sp][cohort][k][RN_id]) / (Migration[sp][ij][cohort+1][DEN_id] + small);
									totmig = prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id];
									finalmig += prop_mig[sp][cohort][ij] * bm->agingVERT[sp][cohort][k][DEN_id];
									avgsn = (avgsn * (finalmig - totmig) + Migration[sp][ij][cohort+1][SN_id] * totmig) / (finalmig + small);
									avgrn = (avgrn * (finalmig - totmig) + Migration[sp][ij][cohort+1][RN_id] * totmig) / (finalmig + small);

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
						sn = bm->VERTind[sp][cohort+1][SN_id];
						rn = bm->VERTind[sp][cohort+1][RN_id];
						den = bm->VERTind[sp][cohort+1][DEN_id];
						for(wk=0; wk<bm->boxes[0].nz; wk++){
							bm->boxes[0].tr[wk][sn] = avgsn;
							bm->boxes[0].tr[wk][rn] = avgrn;
							bm->boxes[0].tr[wk][den] = finalmig;
						}
					}

					/*
					if(do_debug && (bm->which_check == species)){
						fprintf(llogfp,"Time: %e, %s-%d had prop %e of population update to migration box\n",
							bm->dayt, bm->spNAME[sp], cohort, totprop_mig[sp][cohort]);
					}
					*/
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
				den = bm->VERTind[sp][cohort][DEN_id];
				sn = bm->VERTind[sp][cohort][SN_id];
				rn = bm->VERTind[sp][cohort][RN_id];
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
							
							/* Update relevant pool values - needn't do youngest age class as can't age up
							into it	(their settlement is all handed back in Vertebrate_Reproduction()).
							Note that totprop_mig is the proportion of the updated ages that need
							to go into the Migration Array instead of these boxes here */
							denup = (1.0 - totprop_mig[sp][cohort]) * bm->agingVERT[sp][cohort][stock_id][DEN_id] * AGEnewden[sp][cohort][k][ij] * spSTOCKprop[stock_id][cohort] / AGE_stock_struct_prop[sp][cohort][stock_id];
							
							nextden = bm->boxes[ij].tr[k][den] + denup + small;
							dennow = bm->boxes[ij].tr[k][den];
							snnow = bm->boxes[ij].tr[k][sn];
							rnnow = bm->boxes[ij].tr[k][rn];

							if(nextden > 0 && totprop_mig[sp][cohort] < 0.99){
								bm->boxes[ij].tr[k][sn] = (dennow * snnow + bm->agingVERT[sp][cohort][stock_id][SN_id] * denup) / nextden;
								bm->boxes[ij].tr[k][rn] = (dennow * rnnow + bm->agingVERT[sp][cohort][stock_id][RN_id] * denup) / nextden;
							}
							bm->boxes[ij].tr[k][den] = nextden;

							/*
							if(do_debug && (bm->which_check == species)){
								fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, dennow: %e, snnow: %e, aging-stock%d-SN: %e, denup: %e, nextden: %e\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, dennow, snnow, stock_id, bm->agingVERT[sp][cohort][stock_id][SN_id], denup, nextden);
								fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, dennow: %e, rnnow: %e, aging-stock%d-RN: %e, denup: %e, nextden: %e\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, dennow, rnnow, stock_id, bm->agingVERT[sp][cohort][stock_id][RN_id], denup, nextden);
								fprintf(llogfp, "Time: %e, box: %d-%d %s-chrt%d den: %e (dennow: %e, agingDEN: %e, AGEnewden: %e, stockratio: %e)\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, bm->boxes[ij].tr[k][den], dennow, bm->agingVERT[sp][cohort][stock_id][DEN_id], AGEnewden[sp][cohort][k][ij], spSTOCKprop[stock_id][cohort] / AGE_stock_struct_prop[sp][cohort][stock_id]);
								fprintf(llogfp, "Time: %e, box%d-%d %s-chrt%d, denratio: %e, snratio: %e, rnratio: %e\n",
									bm->dayt, ij, k, bm->spNAME[sp], cohort, bm->boxes[ij].tr[k][den] / (dennow + small), bm->boxes[ij].tr[k][sn] / snnow, bm->boxes[ij].tr[k][rn] / rnnow);
							}
							*/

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

			/* Reset update */
			bm->SP_prms[sp][need_matupdate_id] = 0;
		}
	}

	if(do_debug)
		Check_Gape(bm,llogfp);

	return;
}

/*******************************************************************************************
Routine to prepare for aging (if done after process is begun then can have zero entries so
update fails as not completed again up so can't determine correct distribution.
*/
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
					den = bm->VERTind[sp][cohort][DEN_id];
					totden[sp][cohort] += bm->boxes[ij].tr[k][den];
					AGE_stock_struct_prop[sp][cohort][stock_id] += bm->boxes[ij].tr[k][den];

					/* Begin constructing spatial distribution */
					AGEnewden[sp][cohort][k][ij] = bm->boxes[ij].tr[k][den];
				}
			}
		}
	}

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
				AGE_stock_struct_prop[sp][cohort][k] = small;
		}
	}

	return;
}

/*******************************************************************************************
Routine to calculate spawning stock size when multiple stocks per group
*/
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
			scale = bm->FSPB[sp][n];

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
