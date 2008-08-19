/**************************************************************************//**
\file 
\brief C file for the main ecological subroutines

   File:	atecology.c
   Author:	Beth Fulton
   Created:	21/9/2004
   Purpose:	C file for the main ecological subroutines for south east
   Revisions: 8/8/2004 Created mseecom.c from the seecom.c file

              22/8/2004 Updated to match parameters now in bm->SP_prms

			  21/9/2004 Created atecology.c from mseecom.c. And renamed
 				   FSL, FSO, FSF, FST and FSG to generic names so apply to
 				   other models/generic case.
 				   FSL -> FDC  (Ling -> Demersal_DC_Fish)
 				   FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 				   FSF -> FDB  (Flathead -> Demersal_B_Fish)
 				   FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 				   FSG -> SHB  (Gummy_Shark -> Shark_B)

				22/9/2004 Replaced numbers in switch statements with id
				   guild numbers. Also added age structure to cephalopods.

                30/9/2004 Added extra trophic links to exiting groups so
				   they match the generic diet matrix (see comments in
				   atprocess.c) 

                1/10/2004 Reorganised variable declarations so easier to see what
				   variables are associated with what groups in WaterColumnBox(),
				   SedimentBox(), EpibenthicBox(). And moved all invertbrate
				   structural equivalency parameters (XX_sn) to core boxmodel
				   (e.g. CEP_sn is now bm->CEP_sn) so assessment library can
				   access them too.

				15/10/2004 Added BML and BFF.
			   
			    19/10/2004 Added Prawns

			    24/10/2004 Added soft sediments

			    26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG
			
				19/1/2005 Added Microphytobenthos (MB)

				8/4/2005 Added Invert_Activities() to handle mortality, growth,
				   assimilation and waste equations in a general way.

				9/4/2005 Added 	bm->INVERT_PREYeatenGlobal, bm->NutsProdGlobal,
				   bm->NutsLostGlobal, bm->DetritusProdGlobal, bm->DetritusLostGlobal,
				   bm->NutsProd, bm->NutsLost, bm->DetritusProd, bm->DetritusLost,
				   created to simplify handling of handlgin of values spanning the
				   it_count == 1 and subsequent iterations of the adaptive timestep.

			   10/4/2005 Added Primary_Production() to handle all primary production

			   19/7/2005 Added Extended catch and discards storage FstatPool entries

			   16/8/2005 Put in default case for all switch statements

			   1/9/2005 Added multiple stock structure (horizontal and vertical) and
					Catch per layer so can identify catch from vertical stocks

			   25/9/2005 Added bm->DebugFluxInfo so can track fluxes of a specific group
			        (defined by setting which_check to guild of choice)

			   11/5/2007 Initialisation of BDreleaseNH and BOreleaseNH added (so not
			        passing a memory address which effectively prevented denitrification
					in all but the very first pass of the adaptive timestep of each day).
			
				20/05/2008 Bec Gorton
				Fixed the code that sets DiagNETFLUX. The first cohort for a number of
				species was not being set.
				
				23/05/2008 Bec Gorton
				Using setInitalVertVectors(bm, Pool); in atbiolUtil to set the initial value of
				VERTinfo instead of setting the values for each functional group.
				Changed the code that sets the NETFLUX to loop over the species and cohorts.
				Added a new function setNETFLUX to complete this loop.

				29/05/2008 Bec Gorton
				Change the code to set the Pool values to use the indices stored in  
				FunctGroupArray[fgIndex].totNTracers[0[ instead of the old tracers like
                Planktiv_S_Fish_N_i.

				30/06/2008 Bec Gorton
				Changed the code that sets the Size/age distributions for catch, discards (and bycatch)
				to use the Catch and Discard tracer indices stored in the functional group array. 
				Also fixed a bug in WaterColumnBox and SedimentBox. Code was setting the DiagNGain_i to 0 in the DiagPool 
				instead of Pool. This was overwritting a number of tracers in the diagnostic pool.
                
                09-07-2008 Bec Gorton
                
                Changed the EpibenthicBox function to use a function updateCatch to update the catch and discard 
                arrays.

				18/06/2008 Beth Fulton
				Replaced DiagPool[DiagNGain], DiagPool[DiagNLoss] and DiagPool[DiagNFlux]
				with Pool[] etc.

				1/7/2008 Beth Fulton
				To make fisheries code simpler to carry about moved all dt and cell_vol 
				corrections on Catch and Discards to atharvest.c

				18/06/2008 Beth Fulton
				Replaced DiagPool[DiagNGain], DiagPool[DiagNLoss] and DiagPool[DiagNFlux]
				with Pool[] etc.

				1/7/2008 Beth Fulton
				To make fisheries code simpler to carry about moved all dt and cell_vol 
				corrections on Catch and Discards to atharvest.c

				01/08/2008 Bec Gorton
				Moved the update catch code into a new function which can then be called for a
				any functional group where the catch values need to be updated.
				Also moved the invertActivities and Eat code for the invertebrates into functions. 

				11/08/2008 Bec Gorton
				Moved the invert properties that are calculated in Primary_Production into the
				FuntGroup structure. This represents a more OO approach.


**************************************************************************************

  General Notes:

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
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include "attime.h"
#include "atlog.h"
#include "atecology.h"
#include "atecologyModule.h"

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

#include "atbiolUtil.h"

void setFStat(MSEBoxModel *bm, double *FstatPool, int fgIndex)
{
	int cohort;
	for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
	{
		FstatPool[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] * sec_in_tsz;
		FstatPool[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] * sec_in_tsz;
	}
}

double getAreaHab(MSEBoxModel *bm, int guild, int cohort)
{
	double sp_likeREEF, sp_likeFLAT, sp_likeSOFT;
	double area_hab;

	sp_likeREEF = bm->HABITATlike[guild][cohort][REEFcover_id];
	sp_likeFLAT = bm->HABITATlike[guild][cohort][FLATcover_id];
	sp_likeSOFT = bm->HABITATlike[guild][cohort][SOFTcover_id];

	area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] + 
		sp_likeFLAT * area_flat * BED_scale[flat_id] + 
		sp_likeSOFT * area_soft * BED_scale[soft_id];

	return area_hab;
}

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
void initialiseEcologyArrays(MSEBoxModel *bm, HABITAT_TYPES habitat_type, int it_count){
	
	int guild, kij, k;

	if(habitat_type == wc_id || habitat_type == epi_id){
		/* Set amount grown, dead or eaten to zero */
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			for(kij=0; kij< bm->K_num_cohorts; kij++){
				VERTdead[guild][kij] = 0.0;
				/* Initalise consumption, catch, detritus and nutrient flow arrays */
				bm->VERT_PREYeaten[guild][kij] = 0.0;
			}
		}
	}
	if(habitat_type == wc_id){
		/* Initialise diagnostic tracer */
		if(it_count == 1){
			em->localTracer[DiagNGain_i] = 0;
			em->localTracer[DiagNLoss_i] = 0;
			em->localTracer[DiagNFlux_i] = 0;
		}

		if(bm->which_check < not_tracking_flux){
			bm->DebugFluxInfo[bm->which_check][gain_id] = 0;
			bm->DebugFluxInfo[bm->which_check][loss_id] = 0;
		}

		 /* Set amount grown, dead or eaten to zero */
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			for(kij=0; kij<bm->K_num_cohorts; kij++){
				VERTgrazeLive[guild][kij] = 0;
				for(k=0; k<2; k++)
					VERTgrow[guild][kij][k] = 0;
				/* Initalise consumption, catch, detritus and nutrient flow arrays */
				for(k=0; k<bm->K_num_fisheries; k++){       
					bm->FCcaughttemp[guild][k][kij] = 0.0;
				}
			}
		}
	}
	if(habitat_type == sed_id){
		 if(it_count == 1){
			em->localSed[DiagNGain_i] = 0;
			em->localSed[DiagNLoss_i] = 0;
			em->localSed[DiagNFlux_i] = 0;
		}
	}

    for(guild=0; guild<nprey_id; guild++){
        PREYinfo[guild] = 0;
        bm->INVERT_PREYeaten[guild] = 0.0;
        if(it_count == 1)
            bm->INVERT_PREYeatenGlobal[habitat_type][guild] = 0.0;
    }

    if(it_count == 1){
        RecycledNHglobal = 0;
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProdGlobal[habitat_type][kij][guild] = 0.0;
                bm->NutsLostGlobal[habitat_type][kij][guild] = 0.0;
                bm->DetritusProdGlobal[habitat_type][kij][guild] = 0.0;
                bm->DetritusLostGlobal[habitat_type][kij][guild] = 0.0;
            }
        }
    }

    for(guild=0; guild<K_num_global_nonliving; guild++){
        for(kij=0; kij<epi_id; kij++){
            bm->NutsProd[kij][guild] = 0.0;
            bm->NutsLost[kij][guild] = 0.0;
            bm->DetritusProd[kij][guild] = 0.0;
            bm->DetritusLost[kij][guild] = 0.0;
        }
	}
}

/***************************************************************************//*
 * 
 * \brief Function used to update the catch and discard arrays.
 * 
 * 
 * ***************************************************************************/
void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, int maxdeep, int totaldeep, 
		int nz, double tracerValue, double *dead, double *globalDead, double divideValue, double multValue)
{
    double tracertoDL;
    double dummy;
    int flagimposecatch, guildcat, flag_sp;
    int nf;
   
    flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
    guildcat = bm->SPtoCATid[guild];
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);

    if(flag_sp && ((tracerValue > bm->min_pool) || flagimposecatch)){
        Fishing_And_Bycatch(bm, llogfp, guild, cohort, tracerValue, 0.0, 1.0, bm->FishingResults, 
            &dummy, &tracertoDL, maxdeep, totaldeep, nz);

        *dead = 0.0;
        for(nf=0; nf<bm->K_num_fisheries; nf++){
            if(nf != recfish_id){
                bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id];
            } else {
                bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id];
            }
       
            bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id];
            
            *dead += (bm->FishingResults[nf][Catch_result_id] * multValue / (bm->cell_vol * bm->dt));
            *dead += (bm->FishingResults[nf][Discards_result_id]  * multValue / (bm->cell_vol * bm->dt));   
        }

        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += tracertoDL / divideValue; 
    }
    else {
        *dead = 0.0;
    }

    if(globalDead != NULL)
        *globalDead = *dead;
}
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
void doPrimaryProduction(MSEBoxModel *bm, int guild, int lim_case, double biomass, 
			double DIN, double NH, double NO, double Si, double Fe, double IRR, FILE *llogfp)
{
	int flag_sp;

    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){		
		Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0, biomass, DIN, NH, NO, Si,
            Fe, IRR, 1.0, 0, 0, 0);

	
		bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
        bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
        bm->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
        bm->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->lysis;

        FunctGroupArray[guild].invertProps->chl = biomass;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->lysis;

    } 
}

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
void invertGraze(MSEBoxModel *bm, int guild, FILE *llogfp, int callFish, int eatenGlobal, 
				int addGrazeInfo, int cohort, double biomass, double c_sp, double mum,
				double KL, double KU, double vl, double ht, 
				double E1_SP, double E2_SP, 
				double EDL_SP, double EDR_SP, double bact_DL, double bact_DR,
				double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale,
				double mL_other,  double FDL_SP, 
				double DL, double DR, double DLsed, double DRsed, double *spPREYinfo, 
				double *spGRAZEinfo, double KDEP_sp,
				 double sp_sn, double ***spVERTinfo, double mat_pcnt, int spawn_now, int feed_while_spawn, int predcase_sp)
{
	int			sp;
	double		avail_fishfood = 0;
	double		grazeFISH = 0.0;
	

	if(bm->debug == debug_biology_process){
		fprintf(llogfp, "invertGraze parameters: guild = %d, callFish = %d, eatenGlobal = %d, addGrazeInfo = %d, cohort = %d, biomass = %e, c_sp = %e,  mum = %e, KL = %e, KU = %e, vl = %e, ht = %e, E1_SP = %e, E2_SP = %e, EDL_SP = %e, EDR_SP = %e, bact_DL = %e, bact_DR = %e, sedbact_DL = %e, sedbact_DR = %e,  PB_scale = %e,  BB_scale = %e, mL_other = %e, FDL_SP = %e, DL = %e, DR = %e, DLsed = %e, DRsed = %e, KDEP_sp = %e, sp_sn = %e, mat_pcnt = %e, spawn_now = %d, feed_while_spawn = %d, predcase_sp  = %d\n", 
				 guild, callFish, eatenGlobal, addGrazeInfo, cohort, biomass, c_sp,  mum,
				 KL, KU, vl,  ht, E1_SP, E2_SP, EDL_SP, EDR_SP, bact_DL, bact_DR, sedbact_DL, sedbact_DR,  PB_scale,  BB_scale,
				 mL_other, FDL_SP, DL, DR, DLsed, DRsed, KDEP_sp,
				 sp_sn, mat_pcnt, spawn_now, feed_while_spawn,predcase_sp);

	}

	/* All other feeding regimes */
	if(callFish == TRUE){
		Avail_Fish(bm, llogfp, guild, cohort, sp_sn, &avail_fishfood, spVERTinfo);
		PREYinfo[availfish_id] = avail_fishfood;
	}

    Eat(bm, llogfp, predcase_sp, guild, cohort, biomass, c_sp, mum, KL, KU, 
        vl, ht, E1_SP, E2_SP, EDL_SP, EDR_SP, 1.0, feed_while_spawn, spawn_now, 
        mat_pcnt, spPREYinfo, spGRAZEinfo);

	if(callFish == TRUE){
		grazeFISH = GRAZEinfo[availfish_id];
		Partition_grazed_fish(bm, guild, cohort, sp_sn, avail_fishfood, grazeFISH, spVERTinfo, llogfp);
	}
	
    for(sp=0; sp<nprey_id; sp++){
        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
		if(addGrazeInfo == TRUE){
			if(sp < DLinv_id || sp == MBwcinv_id)
				FunctGroupArray[guild].processProps->GrazeLive += spGRAZEinfo[sp];
		}
		if(eatenGlobal == TRUE)
			bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
    }

	Invert_Activities(bm, llogfp, guild, biomass, E1_SP, 
					   EDL_SP, EDR_SP, bact_DL, bact_DR, 
					   sedbact_DL, sedbact_DR, PB_scale, BB_scale,
					   mL_other, FDL_SP, 
					   DL, DR, DLsed, DRsed, spPREYinfo, 
					   spGRAZEinfo, KDEP_sp);
	
    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
    bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
    bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
    bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

	if(eatenGlobal == TRUE){
		bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
        bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
        bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
        bm->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

	}
    /* Diagnostic information storage */
    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLinv_id];
    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRinv_id];

}

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
void invertGrazeSed(MSEBoxModel *bm, int guild, FILE *llogfp, int callFish, int eatenGlobal, 
				int addGrazeInfo, int cohort, double eatBiomass, double biomass, double c_sp, double mum,
				double KL, double KU, double vl, double ht, 
				double E1_SP, double E2_SP, 
				double EDL_SP, double EDR_SP, double bact_DL, double bact_DR,
				double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale,
				double mL_other, double FDL_SP, 
				double DL, double DR, double DLsed, double DRsed, double *spPREYinfo, 
				double *spGRAZEinfo, double KDEP_sp,
				 double sp_sn, double ***spVERTinfo, double mat_pcnt, int feed_while_spawn, int spawn_now, int predcase_sp)
{
	int			sp;
	double		avail_fishfood = 0;
	double		grazeFISH = 0.0;
	
	/* All other feeding regimes */
	if(callFish == TRUE){
		Avail_Fish(bm, llogfp, guild, cohort, sp_sn, &avail_fishfood, spVERTinfo);
		PREYinfo[availfish_id] = avail_fishfood;
	}

    Eat(bm, llogfp, predcase_sp, guild, cohort, eatBiomass, c_sp, mum, KL, KU, 
        vl, ht, E1_SP, E2_SP, EDL_SP, EDR_SP, 1.0, feed_while_spawn, spawn_now, 
        mat_pcnt, spPREYinfo, spGRAZEinfo);

	if(callFish == TRUE){
		grazeFISH = GRAZEinfo[availfish_id];
		Partition_grazed_fish(bm, guild, cohort, sp_sn, avail_fishfood, grazeFISH, spVERTinfo, llogfp);
	}
	
    for(sp=0; sp<nprey_id; sp++){
        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
		if(eatenGlobal == TRUE)
			bm->INVERT_PREYeatenGlobal[sed_id][sp] += GRAZEinfo[sp];
	}

	if(eatenGlobal == TRUE)
		FunctGroupArray[guild].processProps->GrazeLive += GRAZEinfo[DCsedinv_id];

	Invert_Activities(bm, llogfp, guild, biomass, E1_SP, 
					   EDL_SP, EDR_SP, bact_DL, bact_DR, 
					   sedbact_DL, sedbact_DR, PB_scale, BB_scale,
					   mL_other, FDL_SP, 
					   DL, DR, DLsed, DRsed, spPREYinfo, 
					   spGRAZEinfo, KDEP_sp);

	bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
    bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
    bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
    bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
    bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
    bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

	if(eatenGlobal == TRUE){
		/* Update global fluxes */
        bm->INVERT_PREYeatenGlobal[sed_id][BBinv_id] += GRAZEinfo[BBinv_id];
        bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
        bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
        bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
        bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
        bm->NutsProdGlobal[sed_id][sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;
	}
                    
    /* Diagnostic information storage */
    bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
    bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
    bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id];
}

/*************************************************************************//*
 *  This module describes the local rate of change of Tracers due to 
 *  biogeochemical processes in the water column. 
 *  This routine is the ecological model for water column cell only.
 *
 *  Inputs:
 *  *Pool: pointer to a vector of initial variable values,
 *
 *  Outputs:
 *      *TracerFlux: pointer to a vector of derivative values of variables,
 *      *Yf: pointer to a vector of flux values
 *
 *  All model parameters are global variables of this subroutine.
 *
 *****************************************************************************/
void WaterColumnBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp){


/** Define local variables and data **/

  /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, DF = 0, ZG = 0, ZL = 0, ZM = 0, ZS = 0, PB = 0, DC = 0, DL = 0, 
      DR = 0, DON = 0, NH = 0, NO = 0, O2 = 0, IRR = 0, Si = 0, DSi = 0, jCEP = 0, aCEP = 0, CEP_biomass = 0,
      jPWN = 0, aPWN = 0, PWN_biomass = 0, Fe;

  /* Define nutrient and primary producer names */
  double   DIN = 0, IRR_DF = 0, DFphagotroph = 0, DFscale = 0, DFgrazeTot = 0, chl_DF = 0;  

  /* Define cephalopod names */
  double CEPgrazeTot = 0, jCEPgraze_eaten = 0, aCEPgraze_eaten = 0, CEP_mat_pcnt = 0;

  /* Define prawn names */
  double  jPWNgraze_eaten = 0, aPWNgraze_eaten = 0, PWNgrazeTot = 0, PWN_mat_pcnt = 0;
  
  /* Define fish activity names */
  double  Vmortality = 0, ProdDCchrt = 0;
      
  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DRsolDON = 0, DONremin = 0,
      DCbreak = 0, DCprodnDR = 0, DCprodnDL = 0, DLscale = 0, DRscale = 0, DCscale = 0;

  /* Define pelagic bacteria names */
  double   hO_PB = 0, PBnitrif = 0, PB_DL = 0, PB_DR = 0, potential_PB = 0;

  /* Define ecolofical indicators */
  double   PDratio = 0, FVFPratio = 0, DivHere = 0, PDdenom = 0, PDnum = 0, FVFPnum = 0, FVFPdenom = 0;

  /* Define pool = 0, flux and flag names */
  double   wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFishing = 0;

  /* Define spawning timing signals */
  int       spawnchrt = 0, sp_feed_while_spawn = 0, sp_spawn_now = 0, seperate_sp = 0, spawnguild = 0;

  int      guild = 0, guildcat = 0, cohort = 0, kij = 0,  predcase_sp = 0, active_sp = 0, flag_sp = 0,
      flagjuv_sp = 0, nf = 0, sp = 0, present_here = 0, spdem = 0, spplank = 0, spfish = 0, fished_chrt = 0,
      flagimposecatch = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int      inv_feed_while_spawn = 1;
  int      inv_spawn_now = 0;
  int      ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;
   int fgIndex;

  double   mL_sp = 0.0;

  double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools
//  
//	double **growth = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
//	double **grazeTot = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
//	double **mortality = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
//	double *CLEAR = AllocInit1DArrayDouble(bm->K_num_tot_sp, 0.0);
	double **dead = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	double *initialBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);

	int i;
    DCprodnDL = 0;
     DCbreak = 0;
    DCprodnDR = 0;
 
    if(verbose > 1)
        fprintf(llogfp,"Water column processes running now (it_count = %d)\n", it_count);

	/* Initialise the arrays */
	initialiseEcologyArrays(bm, wc_id, it_count);

/*******************************************************************************
Get initial values for fish vectors
*/
    setInitalVertVectors(bm);
    
    if(bm->debug && ((bm->debug > debug_biom) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->which_check < bm->K_num_vert_sp) && (bm->dayt > bm->checkstart))){
        fprintf(llogfp,"day: %e, box: %d, wclayer %d, ", bm->dayt, bm->current_box, bm->current_layer);
        for(guild=0; guild<bm->K_num_cohorts; guild++){
            fprintf(llogfp, "vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n", 
                guild, VERTinfo[bm->which_check][guild][SN_id], guild, VERTinfo[bm->which_check][guild][RN_id], guild, VERTinfo[bm->which_check][guild][DEN_id]);
        }
	}
/**
Transfer tracer values from array argument to local variables
(see Table above):
**/
	for(i = 0; i < bm->ntracer; i++)
		initialBiomass[i] = em->localTracer[i];

    PL  = em->localTracer[Diatom_N_i];
    PS  = em->localTracer[PicoPhytopl_N_i];
    DF  = em->localTracer[DinoFlag_N_i];
    MB  = em->localTracer[MicroPB_N_i];
    ZG  = em->localTracer[Gelat_Zoo_N_i];
    ZL  = em->localTracer[Carniv_Zoo_N_i];
    ZM  = em->localTracer[Zoo_N_i];
    ZS  = em->localTracer[MicroZoo_N_i];
    PB  = em->localTracer[Pelag_Bact_N_i];
    DC  = em->localTracer[Carrion_N_i];
    DL  = em->localTracer[Lab_Det_N_i];
    DR  = em->localTracer[Ref_Det_N_i];
    DON = em->localTracer[DON_i];
    NH  = em->localTracer[NH3_i];
    NO  = em->localTracer[NO3_i];
    O2  = em->localTracer[Oxygen_i];
    IRR = em->localTracer[Light_i];
    Si  = em->localTracer[Si_i];
    DSi = em->localTracer[Det_Si_i]; 
    Fe  = em->localTracer[MicroNut_i];
   
    jCEP  =em->localTracer[Cephalopod_N1_i];
    aCEP  =em->localTracer[Cephalopod_N2_i];

    CEP_biomass = jCEP + aCEP;
    
    jPWN  =em->localTracer[Prawn_N1_i];
    aPWN  =em->localTracer[Prawn_N2_i];

    PWN_biomass = jPWN + aPWN;

    for(guild = 0; guild < bm->K_num_tot_sp; guild++){
 
        if(FunctGroupArray[guild].isVertebrate == FALSE){
            InitInvertProperties(bm, guild); 
        }
    }

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].habitat_type == WC &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||  
				FunctGroupArray[guild].invert_type == LG_PHY || 
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					FunctGroupArray[guild].invertProps->SP_IRR = em->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
				}
	}
	
/**
Construct PREYinfo vector (for use in Eat()
**/
    PREYinfo[PLinv_id] = PL;
    PREYinfo[PSinv_id] = PS;
    PREYinfo[MBinv_id] = MB;
    PREYinfo[DFinv_id] = DF;
    PREYinfo[ZGinv_id] = ZG;
    PREYinfo[ZLinv_id] = ZL;
    PREYinfo[ZMinv_id] = ZM;
    PREYinfo[ZSinv_id] = ZS;
    PREYinfo[PBinv_id] = PB;
    PREYinfo[CEPinv_id] = CEP_biomass;
    PREYinfo[PWNinv_id] = PWN_biomass;
    PREYinfo[DCinv_id] = DC;

    for(guild=0; guild<availfish_id; guild++){
        if(!(_finite(PREYinfo[guild]))){
            fprintf(llogfp,"%e box%d-%d %s is %e in PREYinfo\n", 
                bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[spPREYid[guild]], PREYinfo[guild]);
        }
    }

/***
Determine detritus availability scaling
***/
    DLscale = min(1,k_refDL/(DL+small));
    DRscale = min(1,k_refDR/(DR+small));
    DCscale = 1.0;

    PREYinfo[DRinv_id] = DR * DRscale;
    PREYinfo[DLinv_id] = DL * DLscale;

/********************** FISHERIES PROCESSES ********************************/
/***
Fishing and induced incidental mortality on fish, invertebrates and benthic primary producers.
This is done first so that animals can steal from the catch (if appropriate). 
***/

    if(bm->flag_fisheries_on && (it_count == 1)){
/**
Pelagic invertebrate fisheries and bycatch (other invertebrates are dealt with in
EpibenthicBox().
**/
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
				if(FunctGroupArray[fgIndex].isHarvested == TRUE && FunctGroupArray[fgIndex].habitat_type == WC ){
                    
                    dead[fgIndex][cohort] = 0.0;
                    
					if(FunctGroupArray[fgIndex].groupType == AGE_STRUCTURED_BIOMASS){
						for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
							if((int)bm->SP_prms[FunctGroupArray[fgIndex].ageGroupGuilds[cohort]][flag_id] == TRUE)
								updateCatch(bm, llogfp, fgIndex, cohort, maxdeep, totaldeep, nz, initialBiomass[FunctGroupArray[fgIndex].totNTracers[cohort]], &dead[fgIndex][cohort], NULL, 1.0, 1.0);
						}
					}
					else{ /* ZG and ZL */
						updateCatch(bm, llogfp, fgIndex, 0,  maxdeep, totaldeep, nz, initialBiomass[FunctGroupArray[fgIndex].totNTracers[0]], &dead[fgIndex][adult_id], NULL, 1.0, 1.0);
					}
				}
			}
		}

/**
Vertebrate fisheries and bycatch
**/
        /* Fisheries on vertebrates */
        
        /* Note the the VERTdead array is initialised to 0 in initialiseEcologyArrays*/
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			flag_sp = (int)(bm->SP_prms[guild][flag_id]);
			flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
			if(flag_sp){
				for(cohort=ncohorts-1; cohort>=0; cohort--){
					if(flagimposecatch || ((VERTinfo[guild][cohort][SN_id] > bm->min_pool) && (VERTinfo[guild][cohort][DEN_id] > bm->min_dens))) {

						Fishing_And_Bycatch(bm, llogfp, guild, cohort, VERTinfo[guild][cohort][SN_id], 
							VERTinfo[guild][cohort][RN_id], VERTinfo[guild][cohort][DEN_id],  
							bm->FishingResults, &Vmortality, &ProdDCchrt, maxdeep, totaldeep, nz);

						for(nf=0; nf<bm->K_num_fisheries; nf++){
							if(nf != recfish_id){
								guildcat = bm->SPtoCATid[guild];

								bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id];

								bm->FCcaughttemp[guild][nf][cohort] += bm->FishingResults[nf][CatchAtAge_result_id];
								bm->SizeCatch[guild][cohort][nf][bm->current_box] += bm->FishingResults[nf][CatchAtAge_result_id];
								bm->SizeDiscard[guild][cohort][nf][bm->current_box] += bm->FishingResults[nf][DiscardsAtAge_result_id];
							} else {
								bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id];
							}
						
							bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id];
							bm->FCdiscard[guild][cohort] += bm->FishingResults[nf][DiscardsAtAge_result_id];

							VERTdead[guild][cohort] = Vmortality;
							bm->DetritusProd[wc_id][DCdet_id] += ProdDCchrt;
						
						}
					} 
				}
			} 
		}
	}

/********************** ECOLOGICAL INDICATORS *******************************/

    if(it_count == 1){
        PDratio = 0;
        FVFPratio = 0;
        DivHere = 0;
        PDdenom = 0;
        PDnum = 0;
        FVFPnum = 0;
        FVFPdenom = 0;
        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            present_here = 0;
            flag_sp = (int)(bm->SP_prms[guild][flag_id]);
            spdem = (int)(bm->SP_prms[guild][flagdem_id]);
            spplank = (int)(bm->SP_prms[guild][flagplankfish_id]);
            spfish = (int)(bm->SP_prms[guild][isfish_id]);
            for(cohort=0; cohort<ncohorts; cohort++){
                if( flag_sp && (VERTinfo[guild][cohort][SN_id] > bm->min_pool) && (VERTinfo[guild][cohort][DEN_id] > bm->min_dens) ) {
                    /* Pelagic / Demersal Biomass ratio */
                    if(spdem){
                        /* Demersal fish */
                        PDdenom += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);
                    } else {
                        /* Pelagic fish */
                        PDnum += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);

                        /* Piscivore / Planktivore ratio */
                        if(spplank){ 
                            /* Planktivorous fish biomass */
                            FVFPnum += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);
                        } else if(spfish){
                            /* Piscivorous fish biomass */
                            FVFPdenom += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);
                        }
                    }

                    present_here = 1;
                }
            }
            DivHere += present_here;
        }
        PDratio = PDnum / (PDdenom + small);
        FVFPratio = FVFPnum / (FVFPdenom + small);
        
        /* Local diversity proxy */
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
				if(FunctGroupArray[fgIndex].habitat_type == WC && FunctGroupArray[fgIndex].invert_type != LAB_DET && FunctGroupArray[fgIndex].invert_type != REF_DET){
					if(FunctGroupArray[fgIndex].groupType == AGE_STRUCTURED_BIOMASS){
						for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
							if((int)bm->SP_prms[FunctGroupArray[fgIndex].ageGroupGuilds[cohort]][flag_id] == TRUE && initialBiomass[FunctGroupArray[fgIndex].totNTracers[cohort]] > bm->min_pool)
								DivHere++;
						}
					}
					else{
						if((int)bm->SP_prms[fgIndex][flag_id] == TRUE && initialBiomass[FunctGroupArray[fgIndex].totNTracers[0]] > bm->min_pool)
							DivHere++;
					}
				}
			}
		}
    }

/********************** ECOLOGICAL PROCESSES ********************************/
/**
Pelagic Bacteria partitioning
**/
    guild = PBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
        PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);
    } else {
        PB_DL = 0.0;
        PB_DR = 0.0;
    }

/**
Phytoplankton growth:
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN. The
formulation is identical for large and small phytoplankton, and suspended
microphytobenthos, but the parameters vary.
**/
    DIN = NO + NH;

    if(!DIN){
        DIN = bm->min_pool;
        fprintf(llogfp,"Time: %e, box: %d, layer: %d had to reset DIN in watercolumn to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
        warn("Time: %e, box: %d, layer: %d had to reset DIN in watercolumn to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
    }


//
//    for(guild = 0; guild< bm->K_num_tot_sp; guild++){
//        if(FunctGroupArray[guild].isVertebrate == FALSE){
//       
//            switch(FunctGroupArray[guild].groupType){
//                
//                case AGE_STRUCTURED_BIOMASS:
//                break;
//                case BIOMASS:
//                
//                    /* If the functional group isn't 'on' then skip this*/
//                    if( (int)(bm->SP_prms[guild][flag_id]) == FALSE)
//                        continue;
//                        
//                    
//                    switch(FunctGroupArray[guild].invert_type){
//                        
//                         case -1: /* Ignore for now */
//                            break;
//                        case LG_PHY:
//                        
//                            if(strcmp(FunctGroupArray[guild].groupCode, "DF") !=0){
//                                
//                                /**
//                                Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
//                                NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.
//                                
//                                Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
//                                the sediment
//                                **/
//
//                                doPrimaryProduction(bm, guild, bm->flagnut, initialBiomass[FunctGroupArray[guild].totNTracers[0]], DIN, NH, NO, Si, Fe, IRR, llogfp);
//                                em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis;
//
//                                bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
//                                bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->lysis;
//
//                                em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
//                            }
//                            else{
//                                
//                                /** Dinoflagellates **/                                    
//                                predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
//                                if( predcase_sp == 3 )  
//                                    quit("Invalid predcase for DF\n");
//
//                                /* Photosynthetic growth - as per the other phototrophs, though there is
//                                some increase in efficiency at low light levels, represented here by 
//                                increasing effective light available */
//                        
//                                if( ((IRR / FunctGroupArray[guild].invertProps->KI) < 0.1) && IRR != 0.0 )
//                                    FunctGroupArray[guild].invertProps->SP_IRR = FunctGroupArray[guild].invertProps->KI * (0.01 * IRR + 0.018);
//                                else
//                                    FunctGroupArray[guild].invertProps->SP_IRR = IRR;
//                        
//                                Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, initialBiomass[FunctGroupArray[guild].totNTracers[0]], DIN, NH, NO, Si,
//                                    Fe, IRR_DF, bm->SP_prms[guild][E1_id], 0, 0, 0);
//                        
//                                /* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
//                                The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
//                                First determine potential grazing - dinoflagellates ae reported to feed on-
//                                flagellates, diatoms, bacteria and cryptophytes */
//                                               
//                                Eat(bm, llogfp, predcase_sp, guild, 0, DF, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum, bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], 
//                                    FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], 0.0, bm->SP_prms[guild][E1_id], 1.0, inv_feed_while_spawn, inv_spawn_now, 
//                                      inv_mat_pcnt, PREYinfo, GRAZEinfo);
//                        
//                                GRAZEinfo[PBinv_id] = (GRAZEinfo[DLinv_id] * PB_DL / (DL + small) + GRAZEinfo[DRinv_id] * PB_DR / (DR + small)) * p_PBwc;
//                                FunctGroupArray[guild].processProps->GrazeLive += GRAZEinfo[PBinv_id] + GRAZEinfo[DLinv_id] + GRAZEinfo[DRinv_id];
//                        
//                                /* Phagotrophic growth tops photosynthetic growth up to the maximum possible
//                                if nutrients non-limiting unless this is more than could be physically grazed
//                                (as that's where the extra nutrient is coming from) and then grazing sets the
//                                addition growth.*/
//                                DFphagotroph = min(FunctGroupArray[guild].processProps->GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
//                                FunctGroupArray[guild].invertProps->growth += bm->SP_prms[guild][E1_id] * DFphagotroph;
//                               
//                                /* Scale grazing to match what is actually required if could graze more than
//                                is needed to match potential nutrient non-limited phototrophic growth */
//                                DFscale = DFphagotroph / (FunctGroupArray[guild].processProps->GrazeLive + small);
//                        
//                                for(sp=0; sp<nprey_id; sp++){
//                                    bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp] * DFscale;
//                                }
//                        
//                                DFgrazeTot = FunctGroupArray[guild].processProps->GrazeLive * DFscale;
//                                        
//                                /* Must modify nutrient stress related lysis of dinoflagellates to take
//                                into account mitigating effects of phagotrophy) - if grazing more than
//                                what's needed to garner nutrients for photosynthesis then as if hN = 1.0
//                                otherwise have contribution of hN = the proportion of photosynthetic nutrient
//                                need made up by the grazing. */
//                                FunctGroupArray[guild].invertProps->lysis = FunctGroupArray[guild].invertProps->KLYS * DF / (FunctGroupArray[guild].invertProps->hN + DFscale * (1.0 - FunctGroupArray[guild].invertProps->hN) + 0.1);
//                        
//                                /* Unlike other consumers there is no excretion (production of NH) as 
//                                assimilation efficiency not growth was used in determining N obtained by
//                                phagotrophy. */
//                        
//                                bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
//                                bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
//                                bm->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
//                                bm->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;
//                        
//                                bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
//                                bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
//                                bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->lysis;
//                        
//                                FunctGroupArray[guild].invertProps->chl = DF;
//                        
//                                /* Diagnostic information storage */
//                                bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
//                                bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->lysis;
//        
//                            }
//                    
//                            break;
//                        case SM_PHY:
//                        case PHYTOBEN:
//                        
//                             /**
//                                Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
//                                NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.
//                                
//                                Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
//                                the sediment
//                                **/
//                            if(FunctGroupArray[guild].habitat_type == WC  || FunctGroupArray[guild].habitat_type == SED){
//                                doPrimaryProduction(bm, guild, one_nut_lim, initialBiomass[FunctGroupArray[guild].totNTracers[0]], DIN, NH, NO, Si, Fe, IRR, llogfp);
//    
//                                em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis;
//    
//                                bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
//                                bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->lysis;
//    
//                                em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
//                            }
//                            break;
//                            
//                        case SM_ZOO:
//                        case LG_ZOO:
//                             if((int)(bm->SP_prms[guild][active_id]) == TRUE){
//                                 if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
//                                    quit("Invalid predcase for %s\n", bm->spNAME[guild]);
//    
//                                if((FunctGroupArray[guild].diagTol == 0) || (FunctGroupArray[guild].diagTol == 2 && it_count == 1)){
//                                    invertGraze(bm, guild,llogfp, FALSE, FALSE, FALSE, 0, initialBiomass[FunctGroupArray[guild].totNTracers[0]], 
//                                        FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
//                                        bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],FunctGroupArray[guild].invertProps->vl, 
//                                        FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
//                                        bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
//                                        0.0, 0.0, p_PBwc, 0.0,
//                                        0.0, FDL_wc,
//                                        DL, DR, 0.0, 0.0, PREYinfo,
//                                        GRAZEinfo,  wcLayerThick, 
//                                        FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);
//                            
//                                    /* These will be updated again later once the eaten values are calculated */  
//                                    em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality;
//                            
//                                    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
//                                    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->mortality;                            
//                                    
//                                    em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
//                                    em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;
//                                    
//                                    if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
//                                        RecycledNHglobal += FunctGroupArray[guild].invertProps->releaseNH;
//                                    }
//                                }
//                             }
//                            break;
//                        case CEP:
//                        case PWN:
//                        case PL_BACT:
//                        case SED_BACT:
//                        case SM_INF:
//                        case LG_INF:
//                        case SED_EP_FF:
//                        case SED_EP_OTHER:
//                        case MOB_EP_OTHER:
//                        
//                        case LAB_DET:
//                        case REF_DET:
//                        break;
//                        default:
//                            quit("%d is not a recognised invertebrate type\n", FunctGroupArray[guild].invert_type);                       
//                        
//                    }         
//                
//                    break;
//                default:
//                    quit("AGE_STRUCTURED invertebrates are not supported at present\n");  
//                
//            }
//            
//            
//        }
//        else{
//            
//        }    
//        
//        
//    }    


/**
Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.

Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
the sediment
**/
    /** Large phytoplankton **/

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{

		/* This needs to be simplified */
		if(FunctGroupArray[guild].isVertebrate == FALSE && (FunctGroupArray[guild].habitat_type == WC  || FunctGroupArray[guild].habitat_type == SED) 
			&& strcmp(FunctGroupArray[guild].groupCode, "DF") !=0 &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||  
				FunctGroupArray[guild].invert_type == LG_PHY || 
				FunctGroupArray[guild].invert_type == SM_PHY				
				)
				){
					if(FunctGroupArray[guild].invert_type == LG_PHY)
						doPrimaryProduction(bm, guild, bm->flagnut, initialBiomass[FunctGroupArray[guild].totNTracers[0]], DIN, NH, NO, Si, Fe, IRR, llogfp);
					else
						doPrimaryProduction(bm, guild, one_nut_lim, initialBiomass[FunctGroupArray[guild].totNTracers[0]], DIN, NH, NO, Si, Fe, IRR, llogfp);

					em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis;

					bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
					bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->lysis;

					em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
				}
	}

    /** Dinoflagellates **/
    guild = DFguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    
    if(flag_sp){
         predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);

        /* Photosynthetic growth - as per the other phototrophs, though there is
        some increase in efficiency at low light levels, represented here by 
        increasing effective light available */

        if( ((IRR / FunctGroupArray[guild].invertProps->KI) < 0.1) && IRR != 0.0 )
            FunctGroupArray[guild].invertProps->SP_IRR = FunctGroupArray[guild].invertProps->KI * (0.01 * IRR + 0.018);
        else
            FunctGroupArray[guild].invertProps->SP_IRR = IRR;

        Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, initialBiomass[FunctGroupArray[guild].totNTracers[0]], DIN, NH, NO, Si,
            Fe, IRR_DF, bm->SP_prms[guild][E1_id], 0, 0, 0);

        /* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
        The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
        First determine potential grazing - dinoflagellates ae reported to feed on-
        flagellates, diatoms, bacteria and cryptophytes */

        if( predcase_sp == 3 )  
            quit("Invalid predcase for DF\n");
        else  /* All other feeding regimes */

            Eat(bm, llogfp, predcase_sp, guild, 0, DF, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum, bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], 
			FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], 0.0, bm->SP_prms[guild][E1_id], 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo);

        GRAZEinfo[PBinv_id] = (GRAZEinfo[DLinv_id] * PB_DL / (DL + small) + GRAZEinfo[DRinv_id] * PB_DR / (DR + small)) * p_PBwc;
        FunctGroupArray[guild].processProps->GrazeLive += GRAZEinfo[PBinv_id] + GRAZEinfo[DLinv_id] + GRAZEinfo[DRinv_id];

        /* Phagotrophic growth tops photosynthetic growth up to the maximum possible
        if nutrients non-limiting unless this is more than could be physically grazed
        (as that's where the extra nutrient is coming from) and then grazing sets the
        addition growth.*/
		DFphagotroph = min(FunctGroupArray[guild].processProps->GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
		FunctGroupArray[guild].invertProps->growth += bm->SP_prms[guild][E1_id] * DFphagotroph;
       
        /* Scale grazing to match what is actually required if could graze more than
        is needed to match potential nutrient non-limited phototrophic growth */
        DFscale = DFphagotroph / (FunctGroupArray[guild].processProps->GrazeLive + small);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp] * DFscale;
        }

        DFgrazeTot = FunctGroupArray[guild].processProps->GrazeLive * DFscale;
                
        /* Must modify nutrient stress related lysis of dinoflagellates to take
        into account mitigating effects of phagotrophy) - if grazing more than
        what's needed to garner nutrients for photosynthesis then as if hN = 1.0
        otherwise have contribution of hN = the proportion of photosynthetic nutrient
        need made up by the grazing. */
		FunctGroupArray[guild].invertProps->lysis = FunctGroupArray[guild].invertProps->KLYS * DF / (FunctGroupArray[guild].invertProps->hN + DFscale * (1.0 - FunctGroupArray[guild].invertProps->hN) + 0.1);

        /* Unlike other consumers there is no excretion (production of NH) as 
        assimilation efficiency not growth was used in determining N obtained by
        phagotrophy. */

		bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
        bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
        bm->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
        bm->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->lysis;

		FunctGroupArray[guild].invertProps->chl = DF;

        /* Diagnostic information storage */
		bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->lysis;

    } 

/**
Zooplankton grazing:

The underlying grazing function is Holling Type 2, or hyperbolic, in form.
This function is specified by two parameters: the maximum specific clearance
rate, C, and the maximum ingestion rate. However, the maximum ingestion rate
in the model is related to the grazer's maximum growth rate mum by a
constant growth efficiency, E. The simplest case occurs for the small
zooplankton, which feed on only one food type:
**/
//
//      for(guild = 0; guild< bm->K_num_tot_sp; guild++){
//        if(FunctGroupArray[guild].isVertebrate == FALSE){
//       
//            switch(FunctGroupArray[guild].groupType){
//                
//                case AGE_STRUCTURED_BIOMASS:
//                break;
//                case BIOMASS:
//                
//                    /* If the functional group isn't 'on' then skip this*/
//                    if( (int)(bm->SP_prms[guild][flag_id]) == FALSE)
//                        continue;
//                        
//                    
//                    if(FunctGroupArray[guild].invert_type == SM_ZOO || FunctGroupArray[guild].invert_type == LG_ZOO){
//                          if((int)(bm->SP_prms[guild][active_id]) == TRUE){
//                                 if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
//                                    quit("Invalid predcase for %s\n", bm->spNAME[guild]);
//    
//                                if((FunctGroupArray[guild].diagTol == 0) || (FunctGroupArray[guild].diagTol == 2 && it_count == 1)){
//                                    
//                                    printf("calling inverGraze for %d\n", guild);
//                                    printf("it_count = %d\n\n", it_count);
//                                
//                                    invertGraze(bm, guild,llogfp, FALSE, FALSE, FALSE, 0, initialBiomass[FunctGroupArray[guild].totNTracers[0]], 
//                                        FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
//                                        bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],FunctGroupArray[guild].invertProps->vl, 
//                                        FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
//                                        bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
//                                        0.0, 0.0, p_PBwc, 0.0,
//                                        0.0, FDL_wc,
//                                        DL, DR, 0.0, 0.0, PREYinfo,
//                                        GRAZEinfo,  wcLayerThick, 
//                                        FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);
//                            
//                                    /* These will be updated again later once the eaten values are calculated */  
//                                    em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality;
//                            
//                                    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
//                                    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->mortality;                            
//                                    
//                                    em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
//                                    em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;
//                                    
//                                    if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
//                                        RecycledNHglobal += FunctGroupArray[guild].invertProps->releaseNH;
//                                    }
//                                }
//                             }
//                        }
//                       break;
//                default:
//                    quit("AGE_STRUCTURED invertebrates are not supported at present\n");  
//            }
//        }
   // }

                       
    /** Small zooplankton **/
    guild = ZSguild_id;
	if((int)(bm->SP_prms[guild][flag_id]) == TRUE  && (int)(bm->SP_prms[guild][active_id]) == TRUE){
        if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);


		invertGraze(bm, guild,llogfp, FALSE, FALSE, FALSE, 0, ZS, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
			bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
			bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
			0.0, 0.0, p_PBwc, 0.0,
			0.0, FDL_wc,
			DL, DR, 0.0, 0.0, PREYinfo,
			GRAZEinfo,  wcLayerThick, 
			FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);


		/* These will be updated again later once the eaten values are calculated */

		em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality;

		bm->DebugFluxInfo[ZSguild_id][gain_id] = FunctGroupArray[guild].invertProps->growth;
		bm->DebugFluxInfo[ZSguild_id][loss_id] = FunctGroupArray[guild].invertProps->mortality;
	
		em->diagFlux[FunctGroupArray[ZSguild_id].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
		em->diagFlux[FunctGroupArray[ZSguild_id].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;
       
	}

/**
Mesozooplankton. These feed on large phytoplankton, PL.
**/
    guild = ZMguild_id;
	if((int)(bm->SP_prms[guild][flag_id]) == TRUE  && (int)(bm->SP_prms[guild][active_id]) == TRUE){
        if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);


		invertGraze(bm, guild,llogfp, FALSE, FALSE, FALSE, 0, ZM, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
			bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
			bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
			0.0, 0.0, p_PBwc, 0.0,
			0.0, FDL_wc,
			DL, DR, 0.0, 0.0, PREYinfo,
			GRAZEinfo, wcLayerThick, 
            FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);

		em->tracerFlux[FunctGroupArray[guild].totNTracers[0]]  = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality;

		bm->DebugFluxInfo[ZMguild_id][gain_id] = FunctGroupArray[guild].invertProps->growth;
		bm->DebugFluxInfo[ZMguild_id][loss_id] = FunctGroupArray[guild].invertProps->mortality;

		em->diagFlux[FunctGroupArray[ZMguild_id].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
		em->diagFlux[FunctGroupArray[ZMguild_id].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;
	}

    if(it_count == 1){
/**
Large zooplankton. These are crustacea (e.g. krill) and other large non-gelatinous plankton.
**/
        guild = ZLguild_id;
		if((int)(bm->SP_prms[guild][flag_id]) == TRUE  && (int)(bm->SP_prms[guild][active_id]) == TRUE){
			if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
				quit("Invalid predcase for %s\n", bm->spNAME[guild]);

			invertGraze(bm, guild,llogfp, FALSE, TRUE, FALSE, 0, ZL, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
				bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
				0.0, 0.0, p_PBwc, 0.0,
				0.0, FDL_wc,
				DL, DR, 0.0, 0.0, PREYinfo,
				GRAZEinfo, wcLayerThick, 
				FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);


			em->tracerFlux[FunctGroupArray[guild].totNTracers[0]]  = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality - dead[ZLguild_id][adult_id];

			bm->DebugFluxInfo[ZLguild_id][gain_id] = FunctGroupArray[guild].invertProps->growth;
			bm->DebugFluxInfo[ZLguild_id][loss_id] = FunctGroupArray[guild].invertProps->mortality + dead[ZLguild_id][adult_id];

			em->diagFlux[FunctGroupArray[ZLguild_id].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
			em->diagFlux[FunctGroupArray[ZLguild_id].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;

			RecycledNHglobal += FunctGroupArray[guild].invertProps->releaseNH;
		}
	
/**
Gelatinous zooplankton. 
**/
        guild = ZGguild_id;
		if((int)(bm->SP_prms[guild][flag_id]) == TRUE  && (int)(bm->SP_prms[guild][active_id]) == TRUE){
			if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
				quit("Invalid predcase for %s\n", bm->spNAME[guild]);

			em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = 0;

			invertGraze(bm, guild,llogfp, TRUE, TRUE, FALSE, 0, ZG,  FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
				bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
				0.0, 0.0, p_PBwc, 0.0,
				0.0, FDL_wc,
				DL, DR, 0.0, 0.0, PREYinfo,
				GRAZEinfo, wcLayerThick, 
				FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);


			em->tracerFlux[FunctGroupArray[guild].totNTracers[0]]  = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality - dead[ZGguild_id][adult_id];

			bm->DebugFluxInfo[ZGguild_id][gain_id] = FunctGroupArray[guild].invertProps->growth;
			bm->DebugFluxInfo[ZGguild_id][loss_id] = FunctGroupArray[guild].invertProps->mortality + dead[ZGguild_id][adult_id];

			em->diagFlux[FunctGroupArray[ZGguild_id].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
			em->diagFlux[FunctGroupArray[ZGguild_id].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;

			RecycledNHglobal += FunctGroupArray[guild].invertProps->releaseNH;
		}
/**
Cephalopods (squid)
**/
        guild = CEPguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        sp_feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]); 
        seperate_sp = (int)(bm->SP_prms[guild][flagseperate_id]);
        spawnchrt = 0;
        spawnguild = CEPspawn_id;
        sp_spawn_now = (int)(bm->SP_prms[guild][spawn_now_id]);
		//em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = 0;

        if((flag_sp || flagjuv_sp) && active_sp && ((bm->current_layer != 0) || waterboundary)){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for CEP\n");
            
			/* All other feeding regimes */

            /* Juvenile squid */
            if(flagjuv_sp){
                guild = jCEPguild_id;
                CEP_mat_pcnt = 0.0;

				invertGraze(bm, guild,llogfp, TRUE, TRUE, FALSE, 0, jCEP, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
					bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
					0.0, 0.0, p_PBwc, 0.0,
					0.0,  FDL_benth,
					DL, DR, 0.0, 0.0, PREYinfo,
					GRAZEinfo, wcLayerThick, 
					FunctGroupArray[guild].invertProps->sn, VERTinfo, CEP_mat_pcnt, sp_spawn_now, sp_feed_while_spawn, predcase_sp);

            } 
            /* Adult squid */

            if(flag_sp){
                guild = CEPguild_id;
                if(sp_spawn_now)
                    CEP_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
                else
                    CEP_mat_pcnt = 0.0;

				invertGraze(bm, guild,llogfp, TRUE, TRUE, FALSE, 1, aCEP, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
					bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
					0.0, 0.0, p_PBwc, 0.0,
					0.0,  FDL_benth,
					DL, DR, 0.0, 0.0, PREYinfo,
					GRAZEinfo, wcLayerThick, 
					FunctGroupArray[guild].invertProps->sn, VERTinfo, CEP_mat_pcnt, sp_spawn_now, sp_feed_while_spawn, predcase_sp);


            }
            CEPgrazeTot = FunctGroupArray[CEPguild_id].invertProps->grazing + FunctGroupArray[jCEPguild_id].invertProps->grazing;
            
			em->tracerFlux[Cephalopod_N1_i] = FunctGroupArray[jCEPguild_id].invertProps->growth - FunctGroupArray[jCEPguild_id].invertProps->mortality;
			em->tracerFlux[Cephalopod_N2_i] = FunctGroupArray[CEPguild_id].invertProps->growth - FunctGroupArray[CEPguild_id].invertProps->mortality;

			bm->DebugFluxInfo[CEPguild_id][gain_id] = FunctGroupArray[CEPguild_id].invertProps->growth;
			bm->DebugFluxInfo[CEPguild_id][loss_id] = FunctGroupArray[CEPguild_id].invertProps->mortality;

			bm->DebugFluxInfo[jCEPguild_id][gain_id] = FunctGroupArray[jCEPguild_id].invertProps->growth;
			bm->DebugFluxInfo[jCEPguild_id][loss_id] = FunctGroupArray[jCEPguild_id].invertProps->mortality;

        } 

		em->tracerFlux[Cephalopod_N1_i] += -dead[CEPguild_id][juv_id];
		em->tracerFlux[Cephalopod_N2_i] += -dead[CEPguild_id][adult_id];

		bm->DebugFluxInfo[CEPguild_id][loss_id] += dead[CEPguild_id][adult_id];
		bm->DebugFluxInfo[jCEPguild_id][loss_id] += dead[CEPguild_id][juv_id];
	     
/**
Prawns
**/
        guild = PWNguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
        sp_feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]); 
        seperate_sp = (int)(bm->SP_prms[guild][flagseperate_id]);
        spawnchrt = 0;
        spawnguild = PWNspawn_id;
        sp_spawn_now = (int)(bm->SP_prms[guild][spawn_now_id]);
		//em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = 0;

        if((flag_sp || flagjuv_sp) && active_sp && ((bm->current_layer != 0) || waterboundary)){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for PWN\n");
            else { /* All other feeding regimes */

                /* Juvenile prawns */
                if(flagjuv_sp){
                    guild = jPWNguild_id;
                    PWN_mat_pcnt = 0.0;


					invertGraze(bm, guild,llogfp, TRUE, TRUE, FALSE, 0, jPWN, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
						bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
						bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
						0.0, 0.0, p_PBwc, 0.0,
						0.0, FDL_benth,
						DL, DR, 0.0, 0.0, PREYinfo,
						GRAZEinfo, wcLayerThick, 
						FunctGroupArray[guild].invertProps->sn, VERTinfo, PWN_mat_pcnt, sp_spawn_now, sp_feed_while_spawn, predcase_sp);
   
                } 

                /* Adult squid */
                if(flag_sp){
                    guild = PWNguild_id;
                    if(sp_spawn_now)
                        PWN_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
                    else
                        PWN_mat_pcnt = 0.0;


					invertGraze(bm, guild,llogfp, TRUE, TRUE, TRUE, 1, aPWN, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
						bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],

						bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR,
						0.0, 0.0, p_PBwc, 0.0,
						0.0, FDL_benth,
						DL, DR, 0.0, 0.0, PREYinfo,
						GRAZEinfo, wcLayerThick, 
						FunctGroupArray[guild].invertProps->sn, VERTinfo, PWN_mat_pcnt, sp_spawn_now, sp_feed_while_spawn, predcase_sp);



                } 
                PWNgrazeTot = FunctGroupArray[PWNguild_id].invertProps->grazing + FunctGroupArray[jPWNguild_id].invertProps->grazing;
            }
        } 
		
		bm->DebugFluxInfo[PWNguild_id][loss_id] += dead[PWNguild_id][adult_id];
		bm->DebugFluxInfo[jPWNguild_id][loss_id] += dead[PWNguild_id][juv_id];

		em->tracerFlux[Prawn_N1_i] = FunctGroupArray[jPWNguild_id].invertProps->growth - FunctGroupArray[jPWNguild_id].invertProps->mortality - dead[PWNguild_id][juv_id];
		em->tracerFlux[Prawn_N2_i] = FunctGroupArray[PWNguild_id].invertProps->growth - FunctGroupArray[PWNguild_id].invertProps->mortality - dead[PWNguild_id][adult_id];

		bm->DebugFluxInfo[PWNguild_id][gain_id] = FunctGroupArray[PWNguild_id].invertProps->growth;
		bm->DebugFluxInfo[PWNguild_id][loss_id] = FunctGroupArray[PWNguild_id].invertProps->mortality + dead[PWNguild_id][adult_id];
		bm->DebugFluxInfo[jPWNguild_id][gain_id] = FunctGroupArray[jPWNguild_id].invertProps->growth;
		bm->DebugFluxInfo[jPWNguild_id][loss_id] = FunctGroupArray[jPWNguild_id].invertProps->mortality + dead[PWNguild_id][juv_id];
        
/** Vertebrates

Note that for those groups that can be up in the water column or down in the demersal layer
they will get called here if in water column layers, but down in the EpibenthicBox() when in
the demersal layer.

Pelagic fish - planktivores are assumed to avoid anoxic waters, piscivores less so
(as may follow food down there).

All vertbrate activities now handled via Do_Vertebrate_Living() which loops over the
cohorts calling Vertebrate_Activities()
**/
	
        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            
            Do_Vertebrate_Living(bm, llogfp, guild, wc_id, PB_DL, PB_DR, 0.0, 0.0, 
                    DLscale, DRscale, DCscale, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 
                    TotVERT, PREYinfo, GRAZEinfo, VERTinfo, VERTgrazeLive, 
                    VERTgrow, VERTdead);
        }   
    }

/** 
Pelagic bacteria

Use available nutrients, DON and detritus as growth substrate. Perform some
nitrification and detrital breakdown. There are two kinds of pelagic bacteria here, 
the first is nitrifying which use detritus as their resource base (as in ERSEM) and 
the second is free bacteria (not associated with detritus) as of Fasham. 

Pelagic bacteria - Parslow and Fulton
Assume the bacteria are attached to and colonise detritus (with set maximum biomass of bacteria per
biomass of detritus - this may be logistic, k_PB = 1, or growth rates may on fall off
when PB is close to maximum, then k_PB = 3). Under this scheme the steady state breakdown
of DL works out to be 

  max(0.0, m_PB * ( 1 - m_PB / mum_PB)) * X_PB_DL * DL / EDL_PB

where m_PB is total specific mortality rate (i.e due to natural, oxygen and grazing mortality )
**/
    guild = PBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        hO_PB = Oxygen(2, O2, KO2_PB, 0.0, 0.0);
        potential_PB = FunctGroupArray[guild].invertProps->mum * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
            + XPB_DR * DR + small))), k_PB);
        PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
        PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);
        if(flagkdrop)
            potential_PB = FunctGroupArray[guild].invertProps->mum * (PB_DL * (1.0 - pow(PB_DL/(XPB_DL * DL),3.0)) 
                + PB_DR * (1.0 - pow(PB_DR/(XPB_DR * DR),3.0)));
        FunctGroupArray[guild].invertProps->growth = max(0.0, potential_PB);
		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].invertProps->growth * PB_DL / (PB * bm->SP_prms[PBguild_id][E3_id] + small);
        FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].invertProps->growth * PB_DR / (PB * bm->SP_prms[PBguild_id][E4_id] + small);
        FunctGroupArray[guild].invertProps->mortality = (mL_sp + (1.0 - hO_PB) * mO_PB) * PB;
		FunctGroupArray[guild].invertProps->prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - bm->SP_prms[PBguild_id][E3_id]) +  FunctGroupArray[guild].invertProps->mortality * bm->SP_prms[PBguild_id][FDMort_id]) * FPB_DR;
        
        FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - bm->SP_prms[PBguild_id][E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - bm->SP_prms[PBguild_id][E4_id]) 
            +  FunctGroupArray[guild].invertProps->mortality * bm->SP_prms[PBguild_id][FDMort_id]) * FPB_DON * (1.0 - FPB_DR); 
        
        FunctGroupArray[guild].invertProps->releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - bm->SP_prms[PBguild_id][E3_id])) * (1.0 - FPB_DR - FPB_DON * (1.0 - FPB_DR))
            + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - bm->SP_prms[PBguild_id][E4_id]) * (1.0 - FPB_DON * (1.0 - FPB_DR))
            +  FunctGroupArray[guild].invertProps->mortality * (1.0 - bm->SP_prms[PBguild_id][FDMort_id] * FPB_DR - bm->SP_prms[PBguild_id][FDMort_id] * FPB_DON * (1.0 - FPB_DR));
        
        PBnitrif = K_nit * NH * Susp_Sed / (K_conc + small);    

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH - PBnitrif;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = - FunctGroupArray[guild].invertProps->uptakeDL;
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - FunctGroupArray[guild].invertProps->uptakeDR;

		em->tracerFlux[Pelag_Bact_N_i] = FunctGroupArray[guild].invertProps->growth -  FunctGroupArray[guild].invertProps->mortality;

		bm->DebugFluxInfo[PBguild_id][gain_id] = FunctGroupArray[guild].invertProps->growth;
		bm->DebugFluxInfo[PBguild_id][loss_id] = FunctGroupArray[guild].invertProps->mortality;


    } else {
        PBnitrif = 0.0;
    }

/**
Remineralization of detritus.- only used when pelagic bacteria disabled (off).

Labile detritus breaks down at a fixed specific rate r_DL. However, a
fraction FDON_D is converted to DON, and a fraction FDR_DL to refractory
detritus, DR, with the remainder released as ammonia, NH. Thus:
**/ 
    if( flag_sp ){
        DLbreak = 0.0;
        DLremin = 0.0;
        DLsolDON = 0.0;
        DLprodnDR = 0.0;
        DRremin = 0.0;
        DRsolDON = 0.0;
                
    } else {
        DLbreak = r_DL * DL;
        DLremin = DLbreak * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));
        DLsolDON = DLbreak * FDON_D * (1.0 - FDR_DL);
        DLprodnDR = DLbreak * FDR_DL;

		/**
		Refractory detritus breaks down at a rate r_DR, and a proportion FDSON_D is
		solubilised to DON, so:
		**/

        DRremin = r_DR * DR * (1.0 - FDON_D);
        DRsolDON = r_DR * DR * FDON_D;

        /* Diagnostic information storage */
        bm->DebugInfo[DRguild_id][wc_id][DiagnostNH_id] = DRremin;
        bm->DebugInfo[DLguild_id][wc_id][DiagnostNH_id] = DLremin;
        bm->DebugInfo[DLguild_id][wc_id][DiagnostDL_id] = - DLbreak;
        bm->DebugInfo[DLguild_id][wc_id][DiagnostDR_id] = DLprodnDR;

    }

	/**
	Carrion is assumed to be the whole carcasses before action of bacteria.
	Once the carrion has disintegrated into labile detritus (happens on the order of a day)
	then it is available to bacteria (not exactly right, but is easier to handle and
	doesn't introduce a great lag). Here carrion break down from big chunks (carcasses)
	to labile and refractory detritus.
	**/
    if(it_count == 1){
        DCbreak = r_DC * DC;
        DCprodnDR = DCbreak * FDR_DC;
        DCprodnDL = DCbreak * (1.0 - FDR_DC);

        bm->DetritusProd[wc_id][DRdet_id] += DCprodnDR;
        bm->DetritusProd[wc_id][DLdet_id] += DCprodnDL;

        /* Update global fluxes */
        bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += DCprodnDR;
        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += DCprodnDL;

        /* Diagnostic information storage */
        bm->DebugInfo[DCguild_id][wc_id][DiagnostDL_id] = DCprodnDL;
        bm->DebugInfo[DCguild_id][wc_id][DiagnostDR_id] = DCprodnDR;

    }

/**
DON breaks down at a fixed rate r_DON, so
**/
    DONremin = r_DON * DON;

/** Benthic returns needed for open lower boundary in offshore (deep water) boxes 
would be needed if model runs were on scale of 1000 years otherwise too negligible
to worry about (on advice of John Parslow) **/

/*******************************************************************************************
Reconcile global consumption, and detritus and nutrient flows for adaptive timestep
*/
    if(it_count != 1){
        for(guild=0; guild<nprey_id; guild++){
            bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[wc_id][guild];
        }
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProd[kij][guild] += bm->NutsProdGlobal[wc_id][kij][guild];
                bm->NutsLost[kij][guild] += bm->NutsLostGlobal[wc_id][kij][guild];
                bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[wc_id][kij][guild];
                bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[wc_id][kij][guild];
            }
        }
    }

/*******************************************************************************************
The equations for rate of change are therefore:

Large Phytoplankton in the water column
**/
	em->tracerFlux[Diatom_N_i] += - bm->INVERT_PREYeaten[PLinv_id];
    em->tracerFlux[Diatom_S_i] = em->tracerFlux[Diatom_N_i] * X_SiN;

    bm->DebugFluxInfo[PLguild_id][loss_id] += - bm->INVERT_PREYeaten[PLinv_id];
/**
Small Phytoplankton in the water column
**/
  	em->tracerFlux[PicoPhytopl_N_i] += - bm->INVERT_PREYeaten[PSinv_id]; 
    bm->DebugFluxInfo[PSguild_id][loss_id] += - bm->INVERT_PREYeaten[PSinv_id];

/**
Microphytobenthos in the water column
**/
	em->tracerFlux[MicroPB_N_i] += - bm->INVERT_PREYeaten[MBinv_id];
    em->tracerFlux[MicroPB_S_i] = em->tracerFlux[MicroPB_N_i] * X_SiN;

    bm->DebugFluxInfo[MBguild_id][loss_id] += - bm->INVERT_PREYeaten[MBinv_id];

/**
Dinoflagellates in the water column
**/
	em->tracerFlux[DinoFlag_N_i] += - bm->INVERT_PREYeaten[DFinv_id];

    bm->DebugFluxInfo[DFguild_id][gain_id] = FunctGroupArray[DFguild_id].invertProps->growth;
	bm->DebugFluxInfo[DFguild_id][loss_id] = FunctGroupArray[DFguild_id].invertProps->lysis - bm->INVERT_PREYeaten[DFinv_id];

/**
Small zooplankton in the water column
**/
//    printf("calling biologicalChangeEqnFunction\n");
//    
//    if(FunctGroupArray[ZSguild_id].biologicalChangeEqnFunction == NULL)
//        quit("FunctGroupArray[ZSguild_id].biologicalChangeEqnFunction is null\n");
//    
//    (*FunctGroupArray[ZSguild_id].biologicalChangeEqnFunction)(bm, llogfp, ZSguild_id, 0);
    
	em->tracerFlux[MicroZoo_N_i] += - bm->INVERT_PREYeaten[ZSinv_id];
    bm->DebugFluxInfo[ZSguild_id][loss_id] +=  - bm->INVERT_PREYeaten[ZSinv_id];

	/**
Mesoooplankton in the water column
**/
	em->tracerFlux[Zoo_N_i] +=  - bm->INVERT_PREYeaten[ZMinv_id];
    bm->DebugFluxInfo[ZMguild_id][loss_id] += - bm->INVERT_PREYeaten[ZMinv_id];
	
/**
Pelagic attached bacteria in the water column
**/
	em->tracerFlux[Pelag_Bact_N_i] += - bm->INVERT_PREYeaten[PBinv_id];
    bm->DebugFluxInfo[PBguild_id][loss_id] +=  - bm->INVERT_PREYeaten[PBinv_id];
/**
Ammonium in water column
**/
    em->tracerFlux[NH3_i] = DONremin + DLremin + DRremin + FunctGroupArray[PBguild_id].invertProps->releaseNH - PBnitrif 
        + bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];
    
    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostNH_id] = DONremin + DLremin + DRremin + FunctGroupArray[PBguild_id].invertProps->releaseNH - PBnitrif;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostNH_id] = em->tracerFlux[NH3_i];
    
    bm->DebugFluxInfo[NHwcguild_id][gain_id] = DONremin + DLremin + DRremin + FunctGroupArray[PBguild_id].invertProps->releaseNH + bm->NutsProd[wc_id][NH_id];
    bm->DebugFluxInfo[NHwcguild_id][loss_id] = PBnitrif + bm->NutsLost[wc_id][NH_id];
/**
Nitrate in water column
**/
    em->tracerFlux[NO3_i] = PBnitrif - bm->NutsLost[wc_id][NO_id]; 

    bm->DebugFluxInfo[NOwcguild_id][gain_id] = PBnitrif;
    bm->DebugFluxInfo[NOwcguild_id][loss_id] = bm->NutsLost[wc_id][NO_id];
/**
Micronutrient in water column - dependent on N flux minus takeup due to primary production
**/
    if(bm->flagmicro){
        em->tracerFlux[MicroNut_i] = (em->tracerFlux[NH3_i] + PBnitrif + bm->NutsLost[wc_id][NH_id]) * X_FeN
            - bm->NutsLost[wc_id][Fe_id];

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = (em->tracerFlux[NH3_i] + PBnitrif + bm->NutsLost[wc_id][NH_id]) * X_FeN;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = bm->NutsLost[wc_id][Fe_id];
    } else {
        em->tracerFlux[MicroNut_i] = 0.0;

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
    }
/**                     
Labile detritus in the water column
**/
    em->tracerFlux[Lab_Det_N_i] = bm->DetritusProd[wc_id][DLdet_id] - bm->DetritusLost[wc_id][DLdet_id]
        - DLbreak - FunctGroupArray[PBguild_id].invertProps->uptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = - DLbreak - FunctGroupArray[PBguild_id].invertProps->uptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDL_id] = em->tracerFlux[Lab_Det_N_i];

    bm->DebugFluxInfo[DLguild_id][gain_id] = bm->DetritusProd[wc_id][DLdet_id];
    bm->DebugFluxInfo[DLguild_id][loss_id] = bm->DetritusLost[wc_id][DLdet_id] + DLbreak + FunctGroupArray[PBguild_id].invertProps->uptakeDL;
/**     
Refractory detritus in water column
**/
    em->tracerFlux[Ref_Det_N_i] = DLprodnDR - DRremin - DRsolDON - FunctGroupArray[PBguild_id].invertProps->uptakeDR
        + FunctGroupArray[PBguild_id].invertProps->prodnDR + bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[wc_id][DRdet_id];
  
    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = DLprodnDR - DRremin - DRsolDON - FunctGroupArray[PBguild_id].invertProps->uptakeDR + FunctGroupArray[PBguild_id].invertProps->prodnDR;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDR_id] = em->tracerFlux[Ref_Det_N_i];

    bm->DebugFluxInfo[DRguild_id][gain_id] = DLprodnDR + FunctGroupArray[PBguild_id].invertProps->prodnDR + bm->DetritusProd[wc_id][DRdet_id];
    bm->DebugFluxInfo[DRguild_id][loss_id] = DRremin + DRsolDON + FunctGroupArray[PBguild_id].invertProps->uptakeDR + bm->DetritusLost[wc_id][DRdet_id];
/**
DON in water column
**/
    em->tracerFlux[DON_i] = DLsolDON + DRsolDON - DONremin + FunctGroupArray[PBguild_id].invertProps->prodnDON;

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + FunctGroupArray[PBguild_id].invertProps->prodnDON;
    bm->DebugFluxInfo[DONguild_id][loss_id] = DONremin;
/**
Oxygen in water column
**/
    em->tracerFlux[Oxygen_i] = - X_ON * ( em->tracerFlux[NH3_i] + em->tracerFlux[NO3_i] );

    bm->DebugFluxInfo[O2guild_id][loss_id] = X_ON * (em->tracerFlux[NH3_i] + em->tracerFlux[NO3_i]);
/**
Dissolved Silica in water column
**/
    em->tracerFlux[Si_i] = r_DSi * DSi - bm->NutsLost[wc_id][Si_id];

    bm->DebugFluxInfo[Siwcguild_id][gain_id] = r_DSi * DSi;
    bm->DebugFluxInfo[Siwcguild_id][loss_id] = bm->NutsLost[wc_id][Si_id];
/**
Detrital Silica in water colun
**/
    em->tracerFlux[Det_Si_i] = (FunctGroupArray[PLguild_id].invertProps->lysis + bm->INVERT_PREYeaten[PLinv_id]
	+ FunctGroupArray[MBguild_id].invertProps->lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi * DSi;

    bm->DebugFluxInfo[DSiguild_id][gain_id] = (FunctGroupArray[PLguild_id].invertProps->lysis + bm->INVERT_PREYeaten[PLinv_id]
        + FunctGroupArray[MBguild_id].invertProps->lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
    bm->DebugFluxInfo[DSiguild_id][loss_id] = r_DSi * DSi;

    
    if(it_count == 1){
/**
Carcasses in the water column
**/
        em->tracerFlux[Carrion_N_i] = bm->DetritusProd[wc_id][DCdet_id] - DCbreak - bm->INVERT_PREYeaten[DCinv_id];

        bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
        bm->DebugFluxInfo[DCguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCinv_id];
/**     
Gelatinous Zooplankton in the water column
**/
		em->tracerFlux[Gelat_Zoo_N_i] += - bm->INVERT_PREYeaten[ZGinv_id];
        bm->DebugFluxInfo[ZGguild_id][loss_id] +=  bm->INVERT_PREYeaten[ZGinv_id];

/**     
Large Carnivorous Zooplankton in the water column
**/
 		em->tracerFlux[Carniv_Zoo_N_i] += - bm->INVERT_PREYeaten[ZLinv_id];
        bm->DebugFluxInfo[ZLguild_id][loss_id] += bm->INVERT_PREYeaten[ZLinv_id];
/**
Cephalopods
**/ 
        flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        
        if(flagjuv_sp && !flag_sp){
            jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id];
            aCEPgraze_eaten = 0;
        } else if(flag_sp && !flagjuv_sp){
            aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id];
            jCEPgraze_eaten = 0;
        } else {
            jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * jCEP / (jCEP + aCEP + small);
            aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * aCEP / (jCEP + aCEP + small);
        }
     
		em->tracerFlux[Cephalopod_N1_i] += - jCEPgraze_eaten;
        em->tracerFlux[Cephalopod_N2_i] += - aCEPgraze_eaten;

        bm->DebugFluxInfo[CEPguild_id][loss_id] += aCEPgraze_eaten;
        bm->DebugFluxInfo[jCEPguild_id][loss_id] += jCEPgraze_eaten;

	
/**
Prawns
**/ 

        flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
        
        if(flagjuv_sp && !flag_sp){
            jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id];
            aPWNgraze_eaten = 0;
        } else if(flag_sp && !flagjuv_sp){
            aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id];
            jPWNgraze_eaten = 0;
        } else {
            jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * jPWN / (jPWN + aPWN + small);
            aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * aPWN / (jPWN + aPWN + small);
        }

		em->tracerFlux[Prawn_N1_i] += - jPWNgraze_eaten;
        em->tracerFlux[Prawn_N2_i] += - aPWNgraze_eaten;

        bm->DebugFluxInfo[PWNguild_id][loss_id] += aPWNgraze_eaten;
        bm->DebugFluxInfo[jPWNguild_id][loss_id] += jPWNgraze_eaten;

/** 
Vertebrates - if in lowest watercolumn layer than this will all actually happen
 in EpibenthicBox()
**/

        if((bm->current_layer != 0) || waterboundary){

            for(guild=0; guild<nvertsp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->DebugFluxInfo[guild][gain_id] = VERTgrow[guild][kij][SN_id] + VERTgrow[guild][kij][RN_id];
                    bm->DebugFluxInfo[guild][loss_id] = VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij];

                    if(!(_finite(VERTgrow[guild][kij][RN_id])) || !(_finite(VERTgrow[guild][kij][SN_id])) || !(_finite(VERTdead[guild][kij])) || !(_finite(bm->VERT_PREYeaten[guild][kij]))){
                        quit("day: %e box-%d-%d %s-%d has growSN: %e, growRN: %e dead: %e, eaten: %e\n",
                            bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guild], kij, VERTgrow[guild][kij][SN_id], VERTgrow[guild][kij][RN_id], VERTdead[guild][kij], bm->VERT_PREYeaten[guild][kij]);
                    }
                }
            }

            if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
                fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
                for(guild=0; guild<bm->K_num_cohorts; guild++){
                    fprintf(llogfp, " %s grow-SN%d %e growRN%d %e dead-%d %e eaten-%d %e\n", 
                        bm->spNAME[bm->which_check], guild, VERTgrow[bm->which_check][guild][SN_id], guild, VERTgrow[bm->which_check][guild][RN_id], guild, VERTdead[bm->which_check][guild], guild, bm->VERT_PREYeaten[bm->which_check][guild]);
                }
            }

            /* Set the TracerFlux values */
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        em->tracerFlux[FunctGroupArray[fgIndex].structNTracers[cohort]] = VERTgrow[fgIndex][cohort][SN_id];
                        em->tracerFlux[FunctGroupArray[fgIndex].resNTracers[cohort]] = VERTgrow[fgIndex][cohort][RN_id];
                        em->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] =  -(VERTdead[fgIndex][cohort] + bm->VERT_PREYeaten[fgIndex][cohort]);
                    }
                }
            }

        } else {

            /* If in bottom of water column update eaten only as rest will occur in EpibenthicBox() */
            for(guild=0; guild<nvertsp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->DebugFluxInfo[guild][loss_id] = VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij];
                }
            }

            if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
                fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
                for(guild=0; guild<bm->K_num_cohorts; guild++){
                    fprintf(llogfp, "%s dead-%d %e eaten-%d %e\n", 
                        bm->spNAME[bm->which_check], guild, VERTdead[bm->which_check][guild], guild, bm->VERT_PREYeaten[bm->which_check][guild]);
                }
            }

            /* Set the TracerFlux values */
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        em->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] =  -(VERTdead[fgIndex][cohort] + bm->VERT_PREYeaten[fgIndex][cohort]);
                    }
                }
            }           
        }

/**
Vertebrate biomasses
**/
        for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
            if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
               em->localTracer[FunctGroupArray[fgIndex].totNTracers[0]] = TotVERT[fgIndex];
            }
        }

/** Update overall catch at age distributions with those from the current
water column layer
**/
        for(guild=0; guild<nvertsp; guild++){
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->FCcaught[guild][kij] += bm->FCcaughttemp[guild][nf][kij];
                }
            }
        }

/*** Update total catch and discards ***/
        if(bm->flag_fisheries_on && (it_count == 1)){
            for(guild=0; guild<bm->K_num_impacted_sp; guild++){
                bm->totdiscards[guild] = 0;
                for(nf=0; nf<bm->K_num_fisheries; nf++){
                    bm->totdiscards[guild] += bm->Discards[bm->current_box][guild][nf];
                }
            }
            for(guild=0; guild<bm->K_num_fished_sp; guild++){
                bm->totcatch[guild] = 0;
                for(nf=0; nf<bm->K_num_fisheries; nf++){
                    bm->totcatch[guild] += bm->Catch[bm->current_box][guild][nf][bm->current_layer];
                }
            }
/**
Fishery landings - record catch, discards and bycatch and age profiles here for CEP, PWN, ZG, ZL and vertebrates.
All the rest are done in epibenthic layer (as sediment associated).

Accumulate total catch and effort for the record period.

Some of these use to be stored in the sediments or overloaded, but now promoted many to individual
entries so get output data of correct resolution

All weights converted from mg N to t.           
*/
				
			/* Store catch - FIX Need to do this generically and dump the hardwired version of reporting done here 
			(so can dump all the CEPmidwc_id etc as only used here now) */
			em->localFish[CEP_Catch_FC1_i] += bm->Catch[bm->current_box][CEPcat_id][CEPmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[CEP_Catch_FC2_i] += bm->Catch[bm->current_box][CEPcat_id][CEPjig_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[CEP_Catch_FC13_i] += bm->Catch[bm->current_box][CEPcat_id][CEPtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[PWN_Catch_FC10_i] += bm->Catch[bm->current_box][PWNcat_id][PWNtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[PWN_Catch_FC25_i] += bm->Catch[bm->current_box][PWNcat_id][PWNmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[PWN_Catch_FC26_i] += bm->Catch[bm->current_box][PWNcat_id][PWNptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[ZL_Catch_FC28_i] += bm->Catch[bm->current_box][ZLcat_id][ZLmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPL_Catch_FC3_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPL_Catch_FC9_i] += bm->Catch[bm->current_box][FPLcat_id][FPLpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPL_Catch_FC17_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPL_Catch_FC27_i] += bm->Catch[bm->current_box][FPLcat_id][FPLtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPS_Catch_FC3_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPS_Catch_FC9_i] += bm->Catch[bm->current_box][FPScat_id][FPSpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPS_Catch_FC17_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPS_Catch_FC27_i] += bm->Catch[bm->current_box][FPScat_id][FPStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC3_i] += bm->Catch[bm->current_box][FPOcat_id][FPOmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC9_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC14_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC15_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC18_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC23_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC27_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC29_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC30_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FPO_Catch_FC31_i] += bm->Catch[bm->current_box][FPOcat_id][FPOnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC5_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC11_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC14_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC17_i] += bm->Catch[bm->current_box][FDDcat_id][FDDmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC19_i] += bm->Catch[bm->current_box][FDDcat_id][FDDdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC29_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDD_Catch_FC31_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC1_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC5_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC14_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC15_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC16_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC17_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC18_i] += bm->Catch[bm->current_box][FDScat_id][FDSdseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC19_i] += bm->Catch[bm->current_box][FDScat_id][FDSline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC23_i] += bm->Catch[bm->current_box][FDScat_id][FDSpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC29_i] += bm->Catch[bm->current_box][FDScat_id][FDStrap3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC30_i] += bm->Catch[bm->current_box][FDScat_id][FDSline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDS_Catch_FC31_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[FDB_Catch_FC14_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDB_Catch_FC15_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDB_Catch_FC18_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDB_Catch_FC23_i] += bm->Catch[bm->current_box][FDBcat_id][FDBpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDB_Catch_FC29_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDB_Catch_FC30_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDB_Catch_FC31_i] += bm->Catch[bm->current_box][FDBcat_id][FDBnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDC_Catch_FC5_i] += bm->Catch[bm->current_box][FDCcat_id][FDCnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDC_Catch_FC11_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDC_Catch_FC14_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDC_Catch_FC19_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl4_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDO_Catch_FC14_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDO_Catch_FC16_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC3_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC9_i] += bm->Catch[bm->current_box][FDEcat_id][FDEseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC14_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC15_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC17_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC27_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC29_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC30_i] += bm->Catch[bm->current_box][FDEcat_id][FDEline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDE_Catch_FC31_i] += bm->Catch[bm->current_box][FDEcat_id][FDEnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDF_Catch_FC5_i] += bm->Catch[bm->current_box][FDFcat_id][FDFnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDF_Catch_FC14_i] += bm->Catch[bm->current_box][FDFcat_id][FDFtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDF_Catch_FC19_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDF_Catch_FC30_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC1_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC6_i] += bm->Catch[bm->current_box][FDPcat_id][FDPnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC10_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC11_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC14_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC15_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC16_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC17_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC20_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC23_i] += bm->Catch[bm->current_box][FDPcat_id][FDPpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC26_i] += bm->Catch[bm->current_box][FDPcat_id][FDPptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC29_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FDP_Catch_FC30_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMM_Catch_FC1_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMM_Catch_FC14_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMM_Catch_FC16_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMM_Catch_FC17_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMM_Catch_FC29_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMN_Catch_FC11_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMN_Catch_FC14_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMN_Catch_FC16_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FMN_Catch_FC30_i] += bm->Catch[bm->current_box][FMNcat_id][FMNline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FBP_Catch_FC3_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FBP_Catch_FC9_i] += bm->Catch[bm->current_box][FBPcat_id][FBPpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FBP_Catch_FC17_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc4_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FBP_Catch_FC27_i] += bm->Catch[bm->current_box][FBPcat_id][FBPtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVO_Catch_FC6_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVO_Catch_FC7_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVO_Catch_FC8_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVO_Catch_FC12_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVO_Catch_FC15_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVO_Catch_FC31_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC14_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC15_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC16_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl4_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC17_i] += bm->Catch[bm->current_box][FVDcat_id][FVDmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC19_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC20_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVD_Catch_FC29_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVV_Catch_FC14_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVV_Catch_FC15_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVV_Catch_FC16_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVV_Catch_FC19_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVV_Catch_FC20_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVS_Catch_FC14_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVS_Catch_FC16_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVS_Catch_FC20_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVS_Catch_FC23_i] += bm->Catch[bm->current_box][FVScat_id][FVSpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVS_Catch_FC30_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC3_i] += bm->Catch[bm->current_box][FVBcat_id][FVBmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC8_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC9_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC14_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC20_i] += bm->Catch[bm->current_box][FVBcat_id][FVBline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC23_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC27_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl6_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC29_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVB_Catch_FC31_i] += bm->Catch[bm->current_box][FVBcat_id][FVBnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVT_Catch_FC7_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVT_Catch_FC8_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVT_Catch_FC12_i] += bm->Catch[bm->current_box][FVTcat_id][FVTtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[FVT_Catch_FC23_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[PIN_Catch_FC24_i] += bm->Catch[bm->current_box][PINcat_id][PINcull_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SP_Catch_FC3_i] += bm->Catch[bm->current_box][SPcat_id][SPmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SP_Catch_FC9_i] += bm->Catch[bm->current_box][SPcat_id][SPseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SP_Catch_FC27_i] += bm->Catch[bm->current_box][SPcat_id][SPtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHB_Catch_FC6_i] += bm->Catch[bm->current_box][SHBcat_id][SHBnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHB_Catch_FC15_i] += bm->Catch[bm->current_box][SHBcat_id][SHBtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHB_Catch_FC17_i] += bm->Catch[bm->current_box][SHBcat_id][SHBmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHB_Catch_FC21_i] += bm->Catch[bm->current_box][SHBcat_id][SHBdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHD_Catch_FC6_i] += bm->Catch[bm->current_box][SHDcat_id][SHDnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHD_Catch_FC7_i] += bm->Catch[bm->current_box][SHDcat_id][SHDpline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHD_Catch_FC8_i] += bm->Catch[bm->current_box][SHDcat_id][SHDseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHD_Catch_FC21_i] += bm->Catch[bm->current_box][SHDcat_id][SHDdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHC_Catch_FC6_i] += bm->Catch[bm->current_box][SHCcat_id][SHCnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHC_Catch_FC21_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHC_Catch_FC30_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHP_Catch_FC5_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHP_Catch_FC7_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHP_Catch_FC19_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHP_Catch_FC21_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHP_Catch_FC23_i] += bm->Catch[bm->current_box][SHPcat_id][SHPseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHR_Catch_FC6_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHR_Catch_FC14_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHR_Catch_FC16_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHR_Catch_FC21_i] += bm->Catch[bm->current_box][SHRcat_id][SHRline_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHR_Catch_FC23_i] += bm->Catch[bm->current_box][SHRcat_id][SHRseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SHR_Catch_FC31_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[SSK_Catch_FC14_i] += bm->Catch[bm->current_box][SSKcat_id][SSKtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[WHB_Catch_FC24_i] += bm->Catch[bm->current_box][WHBcat_id][WHBcull_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 
			em->localFish[WHT_Catch_FC24_i] += bm->Catch[bm->current_box][WHTcat_id][WHTcull_id][bm->current_layer] * bm->X_CN * mg_2_tonne; 

			/* Store discards */
			em->localFish[CEP_Discards_FC1_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC2_i] += bm->Discards[bm->current_box][CEPguild_id][CEPjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC3_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC4_i] += bm->Discards[bm->current_box][CEPguild_id][CEPdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC9_i] += bm->Discards[bm->current_box][CEPguild_id][CEPseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC10_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC12_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC13_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC14_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC15_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC16_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC17_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC25_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC26_i] += bm->Discards[bm->current_box][CEPguild_id][CEPptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC29_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[CEP_Discards_FC32_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC1_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC3_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC4_i] += bm->Discards[bm->current_box][PWNguild_id][PWNdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC10_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC13_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC14_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC15_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC16_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC17_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC25_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC26_i] += bm->Discards[bm->current_box][PWNguild_id][PWNptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC29_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PWN_Discards_FC32_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC1_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC2_i] += bm->Discards[bm->current_box][ZGguild_id][ZGjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC9_i] += bm->Discards[bm->current_box][ZGguild_id][ZGseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC12_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC14_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC15_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC16_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC17_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC26_i] += bm->Discards[bm->current_box][ZGguild_id][ZGptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC29_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZG_Discards_FC32_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC1_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC2_i] += bm->Discards[bm->current_box][ZLguild_id][ZLjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC3_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC4_i] += bm->Discards[bm->current_box][ZLguild_id][ZLdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC9_i] += bm->Discards[bm->current_box][ZLguild_id][ZLseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC14_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC15_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC16_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC17_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC25_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC26_i] += bm->Discards[bm->current_box][ZLguild_id][ZLptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC28_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC29_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[ZL_Discards_FC32_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC1_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC2_i] += bm->Discards[bm->current_box][FPL_id][FPLjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC3_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC8_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC9_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC12_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC14_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC15_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC17_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC18_i] += bm->Discards[bm->current_box][FPL_id][FPLdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC25_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPL_Discards_FC27_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC1_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC2_i] += bm->Discards[bm->current_box][FPS_id][FPSjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC3_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC9_i] += bm->Discards[bm->current_box][FPS_id][FPSpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC12_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC14_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC15_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC17_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC25_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC26_i] += bm->Discards[bm->current_box][FPS_id][FPSptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPS_Discards_FC27_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC1_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC2_i] += bm->Discards[bm->current_box][FPO_id][FPOjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC3_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC9_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC12_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC14_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC15_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC17_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC18_i] += bm->Discards[bm->current_box][FPO_id][FPOdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC23_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC25_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC26_i] += bm->Discards[bm->current_box][FPO_id][FPOptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC27_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC29_i] += bm->Discards[bm->current_box][FPO_id][FPOtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC30_i] += bm->Discards[bm->current_box][FPO_id][FPOdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FPO_Discards_FC31_i] += bm->Discards[bm->current_box][FPO_id][FPOnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC5_i] += bm->Discards[bm->current_box][FDD_id][FDDnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC10_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC11_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC13_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC14_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC16_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC17_i] += bm->Discards[bm->current_box][FDD_id][FDDmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC19_i] += bm->Discards[bm->current_box][FDD_id][FDDdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC26_i] += bm->Discards[bm->current_box][FDD_id][FDDptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC29_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC30_i] += bm->Discards[bm->current_box][FDD_id][FDDdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDD_Discards_FC31_i] += bm->Discards[bm->current_box][FDD_id][FDDnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC1_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC5_i] += bm->Discards[bm->current_box][FDS_id][FDSnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC6_i] += bm->Discards[bm->current_box][FDS_id][FDSnet3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC10_i] += bm->Discards[bm->current_box][FDS_id][FDStrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC11_i] += bm->Discards[bm->current_box][FDS_id][FDStrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC12_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC13_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC14_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC15_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC16_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC17_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC18_i] += bm->Discards[bm->current_box][FDS_id][FDSdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC19_i] += bm->Discards[bm->current_box][FDS_id][FDSline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC20_i] += bm->Discards[bm->current_box][FDS_id][FDSline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC23_i] += bm->Discards[bm->current_box][FDS_id][FDSpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC26_i] += bm->Discards[bm->current_box][FDS_id][FDSptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC29_i] += bm->Discards[bm->current_box][FDS_id][FDStrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC30_i] += bm->Discards[bm->current_box][FDS_id][FDSline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC31_i] += bm->Discards[bm->current_box][FDS_id][FDSnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDS_Discards_FC32_i] += bm->Discards[bm->current_box][FDS_id][FDSmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC1_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC3_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC13_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC14_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC15_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC16_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC17_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC18_i] += bm->Discards[bm->current_box][FDB_id][FDBdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC20_i] += bm->Discards[bm->current_box][FDB_id][FDBdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC23_i] += bm->Discards[bm->current_box][FDB_id][FDBpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC25_i] +=bm->Discards[bm->current_box][FDB_id][FDBmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC26_i] += bm->Discards[bm->current_box][FDB_id][FDBptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC27_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC29_i] += bm->Discards[bm->current_box][FDB_id][FDBtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC30_i] += bm->Discards[bm->current_box][FDB_id][FDBdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC31_i] += bm->Discards[bm->current_box][FDB_id][FDBnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDB_Discards_FC32_i] += bm->Discards[bm->current_box][FDB_id][FDBmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC4_i] += bm->Discards[bm->current_box][FDC_id][FDCdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC5_i] += bm->Discards[bm->current_box][FDC_id][FDCnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC10_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC11_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC13_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC14_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC15_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC16_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC19_i] += bm->Discards[bm->current_box][FDC_id][FDCdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC26_i] += bm->Discards[bm->current_box][FDC_id][FDCptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC27_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC29_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDC_Discards_FC32_i] += bm->Discards[bm->current_box][FDC_id][FDCmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDO_Discards_FC5_i] += bm->Discards[bm->current_box][FDO_id][FDOnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDO_Discards_FC14_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDO_Discards_FC16_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDO_Discards_FC26_i] += bm->Discards[bm->current_box][FDO_id][FDOptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDO_Discards_FC29_i] += bm->Discards[bm->current_box][FDO_id][FDOtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC1_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC3_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC9_i] += bm->Discards[bm->current_box][FDE_id][FDEseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC14_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC15_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC17_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC18_i] += bm->Discards[bm->current_box][FDE_id][FDEdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC25_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC26_i] += bm->Discards[bm->current_box][FDE_id][FDEptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC27_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC29_i] += bm->Discards[bm->current_box][FDE_id][FDEtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC30_i] += bm->Discards[bm->current_box][FDE_id][FDEline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC31_i] += bm->Discards[bm->current_box][FDE_id][FDEnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDE_Discards_FC32_i] += bm->Discards[bm->current_box][FDE_id][FDEmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC4_i] += bm->Discards[bm->current_box][FDF_id][FDFdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC5_i] += bm->Discards[bm->current_box][FDF_id][FDFnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC6_i] += bm->Discards[bm->current_box][FDF_id][FDFnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC10_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC11_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC13_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC14_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC15_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC16_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC19_i] += bm->Discards[bm->current_box][FDF_id][FDFline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC20_i] += bm->Discards[bm->current_box][FDF_id][FDFline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC26_i] += bm->Discards[bm->current_box][FDF_id][FDFptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC29_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC30_i] += bm->Discards[bm->current_box][FDF_id][FDFline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDF_Discards_FC32_i] += bm->Discards[bm->current_box][FDF_id][FDFmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC10_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC14_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC15_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC16_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC18_i] += bm->Discards[bm->current_box][FDM_id][FDMdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC23_i] += bm->Discards[bm->current_box][FDM_id][FDMpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC29_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC30_i] += bm->Discards[bm->current_box][FDM_id][FDMdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDM_Discards_FC31_i] += bm->Discards[bm->current_box][FDM_id][FDMnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC1_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC6_i] += bm->Discards[bm->current_box][FDP_id][FDPnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC10_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC11_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC14_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC15_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC16_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC17_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC20_i] += bm->Discards[bm->current_box][FDP_id][FDPline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC23_i] += bm->Discards[bm->current_box][FDP_id][FDPpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC26_i] += bm->Discards[bm->current_box][FDP_id][FDPptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC29_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FDP_Discards_FC30_i] += bm->Discards[bm->current_box][FDP_id][FDPline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC1_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC3_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC9_i] += bm->Discards[bm->current_box][FMM_id][FMMseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC10_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC11_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC13_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC14_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC16_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC17_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC26_i] += bm->Discards[bm->current_box][FMM_id][FMMptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMM_Discards_FC29_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC1_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC10_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC11_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC14_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC15_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC16_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC17_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC20_i] += bm->Discards[bm->current_box][FMN_id][FMNline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC26_i] += bm->Discards[bm->current_box][FMN_id][FMNptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC29_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FMN_Discards_FC30_i] += bm->Discards[bm->current_box][FMN_id][FMNline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC1_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC3_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC5_i] += bm->Discards[bm->current_box][FBP_id][FBPnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC9_i] += bm->Discards[bm->current_box][FBP_id][FBPpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC13_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC14_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC16_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC17_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC25_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC26_i] += bm->Discards[bm->current_box][FBP_id][FBPptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FBP_Discards_FC27_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC3_i] += bm->Discards[bm->current_box][FVO_id][FVOmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC5_i] += bm->Discards[bm->current_box][FVO_id][FVOnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC6_i] += bm->Discards[bm->current_box][FVO_id][FVOnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC7_i] += bm->Discards[bm->current_box][FVO_id][FVOpline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC8_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC12_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC14_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC23_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC29_i] += bm->Discards[bm->current_box][FVO_id][FVOtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVO_Discards_FC31_i] += bm->Discards[bm->current_box][FVO_id][FVOnet3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC5_i] += bm->Discards[bm->current_box][FVD_id][FVDnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC13_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC14_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC15_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC16_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC17_i] += bm->Discards[bm->current_box][FVD_id][FVDmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC19_i] += bm->Discards[bm->current_box][FVD_id][FVDdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC20_i] += bm->Discards[bm->current_box][FVD_id][FVDdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC26_i] += bm->Discards[bm->current_box][FVD_id][FVDptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC29_i] += bm->Discards[bm->current_box][FVD_id][FVDtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC30_i] += bm->Discards[bm->current_box][FVD_id][FVDdline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVD_Discards_FC32_i] += bm->Discards[bm->current_box][FVD_id][FVDmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC13_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC14_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC15_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC16_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC19_i] += bm->Discards[bm->current_box][FVV_id][FVVdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC20_i] += bm->Discards[bm->current_box][FVV_id][FVVdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVV_Discards_FC26_i] += bm->Discards[bm->current_box][FVV_id][FVVptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC3_i] += bm->Discards[bm->current_box][FVS_id][FVSmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC6_i] += bm->Discards[bm->current_box][FVS_id][FVSnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC9_i] += bm->Discards[bm->current_box][FVS_id][FVSseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC11_i] += bm->Discards[bm->current_box][FVS_id][FVStrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC14_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC15_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC16_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC18_i] += bm->Discards[bm->current_box][FVS_id][FVSdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC20_i] += bm->Discards[bm->current_box][FVS_id][FVSdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC23_i] += bm->Discards[bm->current_box][FVS_id][FVSpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC26_i] += bm->Discards[bm->current_box][FVS_id][FVSptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC27_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC29_i] += bm->Discards[bm->current_box][FVS_id][FVStrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC30_i] += bm->Discards[bm->current_box][FVS_id][FVSdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVS_Discards_FC31_i] += bm->Discards[bm->current_box][FVS_id][FVSnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC1_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC2_i] += bm->Discards[bm->current_box][FVB_id][FVBjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC3_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC4_i] += bm->Discards[bm->current_box][FVB_id][FVBdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC5_i] += bm->Discards[bm->current_box][FVB_id][FVBnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC8_i] += bm->Discards[bm->current_box][FVB_id][FVBseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC9_i] += bm->Discards[bm->current_box][FVB_id][FVBseine3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC12_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC13_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC14_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC15_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC16_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC17_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC19_i] += bm->Discards[bm->current_box][FVB_id][FVBline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC20_i] += bm->Discards[bm->current_box][FVB_id][FVBline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC23_i] += bm->Discards[bm->current_box][FVB_id][FVBseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC26_i] += bm->Discards[bm->current_box][FVB_id][FVBptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC27_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC29_i] += bm->Discards[bm->current_box][FVB_id][FVBtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVB_Discards_FC31_i] += bm->Discards[bm->current_box][FVB_id][FVBnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC3_i] += bm->Discards[bm->current_box][FVT_id][FVTmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC5_i] += bm->Discards[bm->current_box][FVT_id][FVTnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC7_i] += bm->Discards[bm->current_box][FVT_id][FVTpline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC8_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC12_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC19_i] += bm->Discards[bm->current_box][FVT_id][FVTdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC23_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC27_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[FVT_Discards_FC29_i] += bm->Discards[bm->current_box][FVT_id][FVTtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC3_i] += bm->Discards[bm->current_box][PIN_id][PINmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC5_i] += bm->Discards[bm->current_box][PIN_id][PINnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC13_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC14_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC15_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC24_i] += bm->Discards[bm->current_box][PIN_id][PINcull_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC26_i] += bm->Discards[bm->current_box][PIN_id][PINptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[PIN_Discards_FC27_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC3_i] += bm->Discards[bm->current_box][SB_id][SBmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC5_i] += bm->Discards[bm->current_box][SB_id][SBnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC7_i] += bm->Discards[bm->current_box][SB_id][SBline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC8_i] += bm->Discards[bm->current_box][SB_id][SBseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC12_i] += bm->Discards[bm->current_box][SB_id][SBtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC19_i] += bm->Discards[bm->current_box][SB_id][SBline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC20_i] += bm->Discards[bm->current_box][SB_id][SBline4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC21_i] += bm->Discards[bm->current_box][SB_id][SBline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC23_i] += bm->Discards[bm->current_box][SB_id][SBseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC27_i] += bm->Discards[bm->current_box][SB_id][SBtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC29_i] += bm->Discards[bm->current_box][SB_id][SBtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SB_Discards_FC30_i] += bm->Discards[bm->current_box][SB_id][SBline5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC1_i] += bm->Discards[bm->current_box][SP_id][SPmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC2_i] += bm->Discards[bm->current_box][SP_id][SPjig_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC3_i] += bm->Discards[bm->current_box][SP_id][SPmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC5_i] += bm->Discards[bm->current_box][SP_id][SPnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC6_i] += bm->Discards[bm->current_box][SP_id][SPnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC8_i] += bm->Discards[bm->current_box][SP_id][SPseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC9_i] += bm->Discards[bm->current_box][SP_id][SPseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC12_i] += bm->Discards[bm->current_box][SP_id][SPtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC16_i] += bm->Discards[bm->current_box][SP_id][SPtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC17_i] += bm->Discards[bm->current_box][SP_id][SPmidwc3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC23_i] += bm->Discards[bm->current_box][SP_id][SPseine3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC27_i] += bm->Discards[bm->current_box][SP_id][SPtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC29_i] += bm->Discards[bm->current_box][SP_id][SPtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SP_Discards_FC31_i] += bm->Discards[bm->current_box][SP_id][SPnet3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC3_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC5_i] += bm->Discards[bm->current_box][SHB_id][SHBnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC6_i] += bm->Discards[bm->current_box][SHB_id][SHBnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC10_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC11_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC13_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC14_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC15_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC16_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC17_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC18_i] += bm->Discards[bm->current_box][SHB_id][SHBdseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC19_i] += bm->Discards[bm->current_box][SHB_id][SHBdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC20_i] += bm->Discards[bm->current_box][SHB_id][SHBdline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC21_i] += bm->Discards[bm->current_box][SHB_id][SHBdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC26_i] += bm->Discards[bm->current_box][SHB_id][SHBptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC27_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC29_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHB_Discards_FC30_i] += bm->Discards[bm->current_box][SHB_id][SHBdline4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC5_i] += bm->Discards[bm->current_box][SHD_id][SHDnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC6_i] += bm->Discards[bm->current_box][SHD_id][SHDnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC7_i] += bm->Discards[bm->current_box][SHD_id][SHDpline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC8_i] += bm->Discards[bm->current_box][SHD_id][SHDseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC12_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC14_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC15_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC16_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC19_i] += bm->Discards[bm->current_box][SHD_id][SHDdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC20_i] += bm->Discards[bm->current_box][SHD_id][SHDdline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC21_i] += bm->Discards[bm->current_box][SHD_id][SHDdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC26_i] += bm->Discards[bm->current_box][SHD_id][SHDptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC27_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC29_i] += bm->Discards[bm->current_box][SHD_id][SHDtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHD_Discards_FC30_i] += bm->Discards[bm->current_box][SHD_id][SHDdline4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC5_i] += bm->Discards[bm->current_box][SHC_id][SHCnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC6_i] += bm->Discards[bm->current_box][SHC_id][SHCnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC12_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC14_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC15_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC16_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC19_i] += bm->Discards[bm->current_box][SHC_id][SHCdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC21_i] += bm->Discards[bm->current_box][SHC_id][SHCdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC27_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHC_Discards_FC30_i] += bm->Discards[bm->current_box][SHC_id][SHCdline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC3_i] += bm->Discards[bm->current_box][SHP_id][SHPmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC5_i] += bm->Discards[bm->current_box][SHP_id][SHPnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC6_i] += bm->Discards[bm->current_box][SHP_id][SHPnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC7_i] += bm->Discards[bm->current_box][SHP_id][SHPline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC12_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC19_i] += bm->Discards[bm->current_box][SHP_id][SHPline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC21_i] += bm->Discards[bm->current_box][SHP_id][SHPline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC23_i] += bm->Discards[bm->current_box][SHP_id][SHPseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC26_i] += bm->Discards[bm->current_box][SHP_id][SHPptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHP_Discards_FC27_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC1_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC6_i] += bm->Discards[bm->current_box][SHR_id][SHRnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC14_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC15_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC16_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC17_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC20_i] += bm->Discards[bm->current_box][SHR_id][SHRline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC21_i] += bm->Discards[bm->current_box][SHR_id][SHRline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC23_i] += bm->Discards[bm->current_box][SHR_id][SHRseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC27_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC29_i] += bm->Discards[bm->current_box][SHR_id][SHRtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC31_i] += bm->Discards[bm->current_box][SHR_id][SHRnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SHR_Discards_FC32_i] += bm->Discards[bm->current_box][SHR_id][SHRmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC5_i] +=  bm->Discards[bm->current_box][SSK_id][SSKnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC6_i] += bm->Discards[bm->current_box][SSK_id][SSKnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC10_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC11_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC12_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC13_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC14_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC15_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC16_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC18_i] += bm->Discards[bm->current_box][SSK_id][SSKseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC19_i] += bm->Discards[bm->current_box][SSK_id][SSKdline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC20_i] += bm->Discards[bm->current_box][SSK_id][SSKdline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC23_i] += bm->Discards[bm->current_box][SSK_id][SSKseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC26_i] += bm->Discards[bm->current_box][SSK_id][SSKptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC27_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC29_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SSK_Discards_FC30_i] += bm->Discards[bm->current_box][SSK_id][SSKdline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC5_i] += bm->Discards[bm->current_box][WHB_id][WHBnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC6_i] += bm->Discards[bm->current_box][WHB_id][WHBnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC7_i] += bm->Discards[bm->current_box][WHB_id][WHBline_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC10_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC14_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC19_i] += bm->Discards[bm->current_box][WHB_id][WHBline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC24_i] += bm->Discards[bm->current_box][WHB_id][WHBcull_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC27_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHB_Discards_FC29_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC5_i] += bm->Discards[bm->current_box][WHT_id][WHTnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC6_i] += bm->Discards[bm->current_box][WHT_id][WHTnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC8_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC9_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC24_i] += bm->Discards[bm->current_box][WHT_id][WHTcull_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC26_i] += bm->Discards[bm->current_box][WHT_id][WHTptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHT_Discards_FC29_i] += bm->Discards[bm->current_box][WHT_id][WHTtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHS_Discards_FC5_i] += bm->Discards[bm->current_box][WHS_id][WHSnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHS_Discards_FC6_i] += bm->Discards[bm->current_box][WHS_id][WHSnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WHS_Discards_FC29_i] += bm->Discards[bm->current_box][WHS_id][WHStrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WDG_Discards_FC5_i] += bm->Discards[bm->current_box][WDG_id][WDGnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WDG_Discards_FC6_i] += bm->Discards[bm->current_box][WDG_id][WDGnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WDG_Discards_FC10_i] += bm->Discards[bm->current_box][WDG_id][WDGtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[WDG_Discards_FC26_i] += bm->Discards[bm->current_box][WDG_id][WDGptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC5_i] += bm->Discards[bm->current_box][REP_id][REPnet_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC6_i] += bm->Discards[bm->current_box][REP_id][REPnet2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC15_i] += bm->Discards[bm->current_box][REP_id][REPtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC19_i] += bm->Discards[bm->current_box][REP_id][REPline4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC20_i] += bm->Discards[bm->current_box][REP_id][REPline3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC21_i] += bm->Discards[bm->current_box][REP_id][REPline2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC26_i] += bm->Discards[bm->current_box][REP_id][REPptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC29_i] += bm->Discards[bm->current_box][REP_id][REPtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[REP_Discards_FC30_i] += bm->Discards[bm->current_box][REP_id][REPline_id] * bm->X_CN * mg_2_tonne;	

			/* Recreational Catches */
			em->localFish[Tot_CEP_RecCatch_i] += bm->RecCatch[bm->current_box][CEPguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_PWN_RecCatch_i] += bm->RecCatch[bm->current_box][PWNguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_ZG_RecCatch_i] += bm->RecCatch[bm->current_box][ZGguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_ZL_RecCatch_i] += bm->RecCatch[bm->current_box][ZLguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPL_RecCatch_i] += bm->RecCatch[bm->current_box][FPL_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPS_RecCatch_i] += bm->RecCatch[bm->current_box][FPS_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPO_RecCatch_i] += bm->RecCatch[bm->current_box][FPO_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVD_RecCatch_i] += bm->RecCatch[bm->current_box][FVD_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVV_RecCatch_i] += bm->RecCatch[bm->current_box][FVV_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVS_RecCatch_i] += bm->RecCatch[bm->current_box][FVS_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVB_RecCatch_i] += bm->RecCatch[bm->current_box][FVB_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVT_RecCatch_i] += bm->RecCatch[bm->current_box][FVT_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVO_RecCatch_i] += bm->RecCatch[bm->current_box][FVO_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FMM_RecCatch_i] += bm->RecCatch[bm->current_box][FMM_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FMN_RecCatch_i] += bm->RecCatch[bm->current_box][FMN_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FBP_RecCatch_i] += bm->RecCatch[bm->current_box][FBP_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDD_RecCatch_i] += bm->RecCatch[bm->current_box][FDD_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDS_RecCatch_i] += bm->RecCatch[bm->current_box][FDS_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDB_RecCatch_i] += bm->RecCatch[bm->current_box][FDB_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDC_RecCatch_i] += bm->RecCatch[bm->current_box][FDC_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDE_RecCatch_i] += bm->RecCatch[bm->current_box][FDE_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDF_RecCatch_i] += bm->RecCatch[bm->current_box][FDF_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDM_RecCatch_i] += bm->RecCatch[bm->current_box][FDM_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDO_RecCatch_i] += bm->RecCatch[bm->current_box][FDO_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDP_RecCatch_i] += bm->RecCatch[bm->current_box][FDP_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHB_RecCatch_i] += bm->RecCatch[bm->current_box][SHB_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHD_RecCatch_i] += bm->RecCatch[bm->current_box][SHD_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHC_RecCatch_i] += bm->RecCatch[bm->current_box][SHC_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHP_RecCatch_i] += bm->RecCatch[bm->current_box][SHP_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHR_RecCatch_i] += bm->RecCatch[bm->current_box][SHR_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SSK_RecCatch_i] += bm->RecCatch[bm->current_box][SSK_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SB_RecCatch_i] += bm->RecCatch[bm->current_box][SB_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SP_RecCatch_i] += bm->RecCatch[bm->current_box][SP_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_REP_RecCatch_i] += bm->RecCatch[bm->current_box][REP_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_PIN_RecCatch_i] += bm->RecCatch[bm->current_box][PIN_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WDG_RecCatch_i] += bm->RecCatch[bm->current_box][WDG_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WHB_RecCatch_i] += bm->RecCatch[bm->current_box][WHB_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WHT_RecCatch_i] += bm->RecCatch[bm->current_box][WHT_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WHS_RecCatch_i] += bm->RecCatch[bm->current_box][WHS_id] * bm->X_CN * mg_2_tonne;
			
			/* Total Catches */
			em->localFish[Tot_CEP_Catch_i] += bm->totcatch[CEPcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_PWN_Catch_i] += bm->totcatch[PWNcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_ZL_Catch_i] += bm->totcatch[ZLcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPL_Catch_i] += bm->totcatch[FPLcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPS_Catch_i] += bm->totcatch[FPScat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPO_Catch_i] += bm->totcatch[FPOcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVD_Catch_i] += bm->totcatch[FVDcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVV_Catch_i] += bm->totcatch[FVVcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVS_Catch_i] += bm->totcatch[FVScat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVB_Catch_i] += bm->totcatch[FVBcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVT_Catch_i] += bm->totcatch[FVTcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVO_Catch_i] += bm->totcatch[FVOcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FMM_Catch_i] += bm->totcatch[FMMcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FMN_Catch_i] += bm->totcatch[FMNcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FBP_Catch_i] += bm->totcatch[FBPcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDD_Catch_i] += bm->totcatch[FDDcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDS_Catch_i] += bm->totcatch[FDScat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDB_Catch_i] += bm->totcatch[FDBcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDC_Catch_i] += bm->totcatch[FDCcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDE_Catch_i] += bm->totcatch[FDEcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDF_Catch_i] += bm->totcatch[FDFcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDM_Catch_i] += bm->totcatch[FDMcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDO_Catch_i] += bm->totcatch[FDOcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FDP_Catch_i] += bm->totcatch[FDPcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHB_Catch_i] += bm->totcatch[SHBcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHD_Catch_i] += bm->totcatch[SHDcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHC_Catch_i] += bm->totcatch[SHCcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHP_Catch_i] += bm->totcatch[SHPcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SHR_Catch_i] += bm->totcatch[SHRcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SSK_Catch_i] += bm->totcatch[SSKcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SB_Catch_i] += bm->totcatch[SBcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SP_Catch_i] += bm->totcatch[SPcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_REP_Catch_i] += bm->totcatch[REPcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_PIN_Catch_i] += bm->totcatch[PINcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WDG_Catch_i] += bm->totcatch[WDGcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WHB_Catch_i] += bm->totcatch[WHBcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WHT_Catch_i] += bm->totcatch[WHTcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_WHS_Catch_i] += bm->totcatch[WHScat_id] * bm->X_CN * mg_2_tonne;
			
			/* Total Discards */
			em->localFish[Tot_CEP_Discards_i] += bm->totdiscards[CEPguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_PWN_Discards_i] += bm->totdiscards[PWNguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_ZG_Discards_i] += bm->totdiscards[ZGguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_ZL_Discards_i] += bm->totdiscards[ZLguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPL_Discards_i] += bm->totdiscards[FPL_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FPS_Discards_i] += bm->totdiscards[FPS_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FPO_Discards_i] += bm->totdiscards[FPO_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_FVD_Discards_i] += bm->totdiscards[FVD_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FVV_Discards_i] += bm->totdiscards[FVV_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FVS_Discards_i] += bm->totdiscards[FVS_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FVB_Discards_i] += bm->totdiscards[FVB_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FVT_Discards_i] += bm->totdiscards[FVT_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FVO_Discards_i] += bm->totdiscards[FVO_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FMM_Discards_i] += bm->totdiscards[FMM_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FMN_Discards_i] += bm->totdiscards[FMN_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FBP_Discards_i] += bm->totdiscards[FBP_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDD_Discards_i] += bm->totdiscards[FDD_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDS_Discards_i] += bm->totdiscards[FDS_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDB_Discards_i] += bm->totdiscards[FDB_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDC_Discards_i] += bm->totdiscards[FDC_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDE_Discards_i] += bm->totdiscards[FDE_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDF_Discards_i] += bm->totdiscards[FDF_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDM_Discards_i] += bm->totdiscards[FDM_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDO_Discards_i] += bm->totdiscards[FDO_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_FDP_Discards_i] += bm->totdiscards[FDP_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SHB_Discards_i] += bm->totdiscards[SHB_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SHD_Discards_i] += bm->totdiscards[SHD_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SHC_Discards_i] += bm->totdiscards[SHC_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SHP_Discards_i] += bm->totdiscards[SHP_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SHR_Discards_i] += bm->totdiscards[SHR_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SSK_Discards_i] += bm->totdiscards[SSK_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SB_Discards_i] += bm->totdiscards[SB_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_SP_Discards_i] += bm->totdiscards[SP_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_REP_Discards_i] += bm->totdiscards[REP_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_PIN_Discards_i] += bm->totdiscards[PIN_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_WDG_Discards_i] += bm->totdiscards[WDG_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_WHB_Discards_i] += bm->totdiscards[WHB_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_WHT_Discards_i] += bm->totdiscards[WHT_id] * bm->X_CN * mg_2_tonne; 
			em->localFish[Tot_WHS_Discards_i] += bm->totdiscards[WHS_id] * bm->X_CN * mg_2_tonne; 
			
			/* Total Effort - already per day so no need to scale by timestep size */
			em->localFish[Tot_Effort_FC1_i] += bm->Effort[bm->current_box][midwcCEP_id];
			em->localFish[Tot_Effort_FC2_i] += bm->Effort[bm->current_box][jigCEP_id];
			em->localFish[Tot_Effort_FC3_i] += bm->Effort[bm->current_box][midwcFP_id];
			em->localFish[Tot_Effort_FC4_i] += bm->Effort[bm->current_box][dredgeBFS_id];
			em->localFish[Tot_Effort_FC5_i] += bm->Effort[bm->current_box][netFD_id];
			em->localFish[Tot_Effort_FC6_i] += bm->Effort[bm->current_box][netSH_id];
			em->localFish[Tot_Effort_FC7_i] += bm->Effort[bm->current_box][plineFVO_id];
			em->localFish[Tot_Effort_FC8_i] += bm->Effort[bm->current_box][pseineFVO_id];
			em->localFish[Tot_Effort_FC9_i] += bm->Effort[bm->current_box][pseineFP_id];
			em->localFish[Tot_Effort_FC10_i] += bm->Effort[bm->current_box][trapBMS_id];
			em->localFish[Tot_Effort_FC11_i] += bm->Effort[bm->current_box][trapFD_id];
			em->localFish[Tot_Effort_FC12_i] += bm->Effort[bm->current_box][dtrawlBMS_id];
			em->localFish[Tot_Effort_FC13_i] += bm->Effort[bm->current_box][dtrawlCEP_id];
			em->localFish[Tot_Effort_FC14_i] += bm->Effort[bm->current_box][dtrawlFD_id];
			em->localFish[Tot_Effort_FC15_i] += bm->Effort[bm->current_box][dtrawlFDB_id];
			em->localFish[Tot_Effort_FC16_i] += bm->Effort[bm->current_box][dtrawlFDO_id];
			em->localFish[Tot_Effort_FC17_i] += bm->Effort[bm->current_box][midwcFD_id];
			em->localFish[Tot_Effort_FC18_i] += bm->Effort[bm->current_box][dseineFDB_id];
			em->localFish[Tot_Effort_FC19_i] += bm->Effort[bm->current_box][dlineFD_id];
			em->localFish[Tot_Effort_FC20_i] += bm->Effort[bm->current_box][dlineFVS_id];
			em->localFish[Tot_Effort_FC21_i] += bm->Effort[bm->current_box][dlineSH_id];
			em->localFish[Tot_Effort_FC22_i] += bm->Effort[bm->current_box][diveBG_id];
			em->localFish[Tot_Effort_FC23_i] += bm->Effort[bm->current_box][pseineFVS_id];
			em->localFish[Tot_Effort_FC24_i] += bm->Effort[bm->current_box][cullPIN_id];
			em->localFish[Tot_Effort_FC25_i] += bm->Effort[bm->current_box][midwcPWN_id];
			em->localFish[Tot_Effort_FC26_i] += bm->Effort[bm->current_box][ptrawlPWN_id];
			em->localFish[Tot_Effort_FC27_i] += bm->Effort[bm->current_box][dtrawlFBP_id];
			em->localFish[Tot_Effort_FC28_i] += bm->Effort[bm->current_box][midwcZL_id];
			em->localFish[Tot_Effort_FC29_i] += bm->Effort[bm->current_box][trapFDE_id];
			em->localFish[Tot_Effort_FC30_i] += bm->Effort[bm->current_box][dlineFDE_id];
			em->localFish[Tot_Effort_FC31_i] += bm->Effort[bm->current_box][netFDE_id];
			em->localFish[Tot_Effort_FC32_i] += bm->Effort[bm->current_box][mowMA_id];
			em->localFish[Tot_Effort_Recfish_i] += bm->Effort[bm->current_box][recfish_id];

/**
Size/age distributions for catch, discards (and bycatch)
**/
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        em->localFish[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] * sec_in_tsz;
                        em->localFish[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] * sec_in_tsz;
                    }
                }
            }       
        }

/** 
Diagnostic variables and ecological indicators
**/
    
    
        if(bm->current_layer == (bm->boxes[bm->current_box].nz - 1)){
            /* If top layer just set global average for this box to the value for this layer */
            em->localDiag[PelDem_ratio_i] = PDratio;
            em->localDiag[PiscPlank_ratio_i] = FVFPratio;
            em->localDiag[DivCount_i] = DivHere;
        } else {
            /* Else increment the global average values */
            em->localDiag[PelDem_ratio_i] = PDratio / bm->boxes[bm->current_box].nz;
            em->localDiag[PiscPlank_ratio_i] = FVFPratio / bm->boxes[bm->current_box].nz;
            em->localDiag[PelDem_ratio_i] = PDratio / bm->boxes[bm->current_box].nz;
            if(DivHere > em->localDiag[DivCount_i])
                em->localDiag[DivCount_i] = DivHere;
        }

        /* Save growth and grazing values */
        em->diagFlux[FunctGroupArray[CEPguild_id].prodnTracers[0] ]= FunctGroupArray[jCEPguild_id].invertProps->growth + FunctGroupArray[CEPguild_id].invertProps->growth;
        em->diagFlux[FunctGroupArray[PWNguild_id].prodnTracers[0]] = FunctGroupArray[jPWNguild_id].invertProps->growth + FunctGroupArray[PWNguild_id].invertProps->growth;
     
        em->diagFlux[FunctGroupArray[CEPguild_id].GrazingTracers[0]] = FunctGroupArray[jCEPguild_id].invertProps->grazing + FunctGroupArray[CEPguild_id].invertProps->grazing;
        em->diagFlux[FunctGroupArray[PWNguild_id].GrazingTracers[0]] = FunctGroupArray[jPWNguild_id].invertProps->grazing + FunctGroupArray[PWNguild_id].invertProps->grazing;;
        
        fprintf(llogfp, "em->diagFlux[FunctGroupArray[CEPguild_id].prodnTracers[0]] = %e\n", em->diagFlux[FunctGroupArray[CEPguild_id].prodnTracers[0]]);
        
        /* For bottom water column layer save this info in EpibenthicBox() */
        if(bm->current_layer){
        
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                       
                        em->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] = VERTgrazeLive[fgIndex][cohort];
                        em->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] = VERTgrow[fgIndex][cohort][SN_id] + VERTgrow[fgIndex][cohort][RN_id];

                    }
                }
            }
        }

        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            /* For use in pseudo F estimate */
            fished_chrt = (int)(bm->SP_prms[guild][Age95pcntV_id]);
            if(fished_chrt < (bm->K_num_cohorts/2))
                fished_chrt = (bm->K_num_cohorts/2);        
            bm->calcFnum[guild][expect_id] += VERTdead[guild][fished_chrt] - bm->VERT_PREYeaten[guild][fished_chrt] * sec_in_tsz;

            /* For use in pseudo M estimate */
            bm->calcMnum[guild][expect_id] += bm->VERT_PREYeaten[guild][fished_chrt] * sec_in_tsz;
        }
    }
    
    em->diagFlux[FunctGroupArray[DFguild_id].prodnTracers[0]] = FunctGroupArray[DFguild_id].invertProps->growth;
    em->diagFlux[FunctGroupArray[DFguild_id].GrazingTracers[0]] = DFphagotroph;
    
    em->diagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]] = FunctGroupArray[PBguild_id].invertProps->growth;
    em->diagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]] = FunctGroupArray[PBguild_id].invertProps->uptakeDL + FunctGroupArray[PBguild_id].invertProps->uptakeDR;


/* Temperature */
   em->localTracer[Temp_i] = H2Otemp;

/* Chl_a  */
  
   em->localTracer[Chl_a_i] = (FunctGroupArray[PLguild_id].invertProps->chl + FunctGroupArray[PSguild_id].invertProps->chl 
	   + FunctGroupArray[MBguild_id].invertProps->chl + chl_DF)/X_CHLN;

  
/* Recyc_N */
    em->diagFlux[Recyc_N_i] = FunctGroupArray[ZMguild_id].invertProps->releaseNH + FunctGroupArray[ZSguild_id].invertProps->releaseNH + RecycledNHglobal + 
        DLremin + DRremin + DONremin + FunctGroupArray[PBguild_id].invertProps->releaseNH;
    
/* MPB_PProd */
    em->diagFlux[Don_Prod_i] = DLsolDON + DRsolDON - DONremin + FunctGroupArray[PBguild_id].invertProps->prodnDON;
    em->tracerFlux[Nitrification_i] = PBnitrif;


/* check diagnostics */
    if(bm->which_check < not_tracking_flux){
        if(it_count == 1){
           em->localTracer[DiagNGain_i] = bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
           em->localTracer[DiagNLoss_i] = bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
           em->localTracer[DiagNFlux_i] = (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;

        } else {
           em->localTracer[DiagNGain_i] += bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
           em->localTracer[DiagNLoss_i] += bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
           em->localTracer[DiagNFlux_i] += (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;
        }
    }

    if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt >= bm->checkstart) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))))
        Call_Diagnostics(bm,wc_id,llogfp,0);

    if(bm->checkbiom && bm->current_box == bm->checkbox)
        TotalAbundance(bm, bm->dt, 1, llogfp);

/* test flux balance */
    wcFlux = 0;
    wcFlux1 = 0;
    wcFlux2 = 0;
    wcFlux3 = 0;
    wcFishing = 0;
    if (bm->ecotest > 1) {
       wcFlux1 = em->tracerFlux[Diatom_N_i] + em->tracerFlux[PicoPhytopl_N_i] + em->tracerFlux[MicroPB_N_i]
        + em->tracerFlux[DinoFlag_N_i] + em->tracerFlux[MicroZoo_N_i] + em->tracerFlux[Pelag_Bact_N_i] 
        + em->tracerFlux[NH3_i] + em->tracerFlux[NO3_i] + em->tracerFlux[Lab_Det_N_i] 
        + em->tracerFlux[Ref_Det_N_i] + em->tracerFlux[DON_i] + em->tracerFlux[Carrion_N_i];

       if( it_count == 1 ){
           wcFlux2global = 0.0;
           wcFlux2 = 0.0;

           for(guild=0; guild<bm->K_num_vert_sp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    wcFlux2 += (VERTgrow[guild][kij][SN_id] + VERTgrow[guild][kij][RN_id])*VERTinfo[guild][kij][DEN_id] / bm->cell_vol
                   + (VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij])*(VERTinfo[guild][kij][SN_id] + VERTinfo[guild][kij][RN_id]) / bm->cell_vol;
                }
           }

            wcFlux3 = em->tracerFlux[Gelat_Zoo_N_i] + em->tracerFlux[Carniv_Zoo_N_i]
                + em->tracerFlux[Zoo_N_i] + em->tracerFlux[Cephalopod_N1_i] + em->tracerFlux[Cephalopod_N2_i]
                + em->tracerFlux[Prawn_N1_i] + em->tracerFlux[Prawn_N2_i]; 
            wcFlux2global = wcFlux2;
            wcFlux3global = wcFlux3;

            /* Amount removed from the system by fishing */
            wcFishing = 0;
            for(guild=0; guild<bm->K_num_impacted_sp; guild++){
                /* Skip over those done in EpibenthicBox() */
                if(((guild >= BFSguild_id) && (guild < PWNguild_id)) || ((guild >= BDguild_id) && (guild < ZGguild_id)))
                    continue;

                guildcat = bm->SPtoCATid[guild];
                for(nf=0; nf<bm->K_num_fisheries; nf++){
                    if(nf != recfish_id){
                        wcFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol * bm->dt + small);
                    } else {
                        wcFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol * bm->dt + small);
                    }
                }
            }
            wcFishingGlobal = wcFishing;

       } else {
           wcFlux2 = wcFlux2global;
           wcFlux3 = wcFlux3global;
           wcFishing = wcFishingGlobal;
       }
        
       wcFlux = wcFlux1 + wcFlux2 + wcFlux3 - wcFishing;
       
       if (fabs(wcFlux) > Flux_tol){
            /* Figure out the culprit */
            MaxFluxCheck(bm, em->tracerFlux, 0, 0, 1, &max_flux_id, &flux_model_id, bm->K_num_cohorts);
            if(flux_model_id > 0){
                switch(flux_model_id){
                case 1:
                    fprintf(llogfp,"biggest watercolumn flux was em->tracerFlux[%d] = %e\n", max_flux_id, em->tracerFlux[max_flux_id]);
                    break;
                case 2:
                    fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");
                    break;
                case 3:
                    fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");
                    break;
                case 4: 
                    fprintf(llogfp,"biggest flux is due to the growth of id num %d\n", -max_flux_id);
                    break;
                case 5:
                    fprintf(llogfp,"biggest flux is due to the death of id num %d\n", -max_flux_id);
                    break;
                case 6:
                    fprintf(llogfp,"biggest flux is due to the preying on id num %d\n", -max_flux_id);
                    break;
                default:
                    quit("No such flux_model defined - how did it get here in the WaterColumnBox calculations?\n");
                    break;
                }
            } else
                fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");
    
            /* Check diagnostic terms */
            if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->current_box == bm->checkbox) || (bm->dayt >= bm->checkstart)))
                Call_Diagnostics(bm,epi_id,llogfp,0);

            /* List all figures */
			fprintf(llogfp, "WaterColumnBox\n");

            PrintFlux(bm, wc_id, em->tracerFlux, 0, 0, noqnan_n_fail, wcFlux, wcFlux1, wcFlux2, wcFlux3, 
                0, 0, 0, wcFlux, wcFishing, llogfp);

            printf("\nbox: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e)\n", 
                bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3);

            Textfile_Dump(bm, llogfp);
            quit("Error on flux balance in water column cell on day: %e, in box: %d, layer: %d, wcFlux: %e\n", 
                bm->dayt, bm->current_box, bm->current_layer, wcFlux);
            
       }
       if ( verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)){
            /* List all figures */
		   fprintf(llogfp, "debug WaterColumnBox\n");
           PrintFlux(bm, wc_id, em->tracerFlux, 0, 0, noqnanverbose, wcFlux, wcFlux1, wcFlux2, 
               wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);
       }
    }

   if(!(_finite( em->tracerFlux[NH3_i] ))){
        /* Check diagnostic terms */
        Call_Diagnostics(bm,wc_id,llogfp,1);

        /* List all figures */
        PrintFlux(bm, wc_id, em->tracerFlux, 0, 0, qnancheck, wcFlux, wcFlux1, wcFlux2, wcFlux3, 
                0, 0, 0, wcFlux, wcFishing, llogfp);

        Textfile_Dump(bm, llogfp);
        quit("Got an QNAN result box: %d, layer: %d on day: %e wcFlux: %e\n", 
            bm->current_box, bm->current_layer, bm->dayt, wcFlux);

   }

	/* Free up the arrays used in this function */
	d_free2d(dead);
	d_free1d(initialBiomass);

    return;
}

/*****SEDIMENT MODULE.******************************************************************//**

\brief This module calculates rate of change of tracers due to biogeochemical
processes in sediments.

This routine is the ecological model for sediment cells only.

Inputs:
    *Pool: pointer to a vector of initial variable values,

Outputs:
    *NETFLUX: pointer to a vector of derivative values of variables,
    *Yf: pointer to a vector of flux values

    All model parameters are global data to this subroutine.

****************************************************************************************/
void  SedimentBox(MSEBoxModel *bm,  int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp){

    /** Define local variables and data **/

    /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, DF = 0, DL = 0, DR = 0, DC = 0, DON = 0, NH = 0, NO = 0, O2 = 0,
      IRR = 0, Si = 0, DSi = 0, BB = 0, BO = 0, BD = 0, BC = 0, Fe = 0;
  
  /* Define nutrient and primary producer names */
  double   DIN = 0, chl_PL = 0, chl_PS = 0, chl_DF = 0;
  
  /* Define infauna names */
  double   hO_BO = 0, hO_BD = 0, hO_BC = 0, BDpopn = 0, BOpopn = 0;
  
  /* Define benthic bacteria names */
  double   avail_BB = 0, hO_BB = 0, BB_DL = 0, BB_DR = 0, Adsorp_NH = 0, potential_BB = 0;
  
  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DONremin = 0, DCbreak = 0, 
      DCprodnDR = 0, DCprodnDL = 0;
  
  /* Define nitrification-denitrification names */
  double   Remin = 0, ReminNet = 0, Nitrification = 0, Nitrific_eff = 0,  Denitrific_eff = 0,  
      Denitrification = 0, DRsolDON = 0; 
  
  /* Define pool = 0, flux and flag names */
  double   smFlux = 0;

  double   flux_correct = 0, mL_sp = 0, DivHere = 0;

  int guild = 0, flag_sp = 0, active_sp = 0, predcase_sp = 0, kij = 0;

	int      max_flux_id = -1;
	int      flux_model_id = -1;
	double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools
	int		inv_feed_while_spawn = 1;
	int		inv_spawn_now = 0;


  // Added by bec to stop run time errors.
  DCprodnDL = 0;
  DCbreak = 0;
  DCprodnDR = 0;

  /* Initialise diagnostic tracer */
  initialiseEcologyArrays(bm, sed_id, it_count);

  if(verbose > 1)
        fprintf(llogfp,"Sediment processes running now (it_count = %d)\n", it_count);

/**
Begin by transferring tracer values from array argument to local variables
(see Table above):
**/
    PL  = em->localSed[Diatom_N_i];
    PS  = em->localSed[PicoPhytopl_N_i];
    DF  = em->localSed[DinoFlag_N_i];
    BB  = em->localSed[Sed_Bact_N_i];
    MB  = em->localSed[MicroPB_N_i];
    BO  = em->localSed[Meiobenth_N_i];
    BD  = em->localSed[Deposit_Feeder_N_i];
    BC  = em->localSed[Benthic_Carniv_N_i];
    DL  = em->localSed[Lab_Det_N_i];
    DC  = em->localSed[Carrion_N_i];
    DR  = em->localSed[Ref_Det_N_i];
    DON = em->localSed[DON_i];
    NH  = em->localSed[NH3_i];
    NO  = em->localSed[NO3_i];
    O2  = em->localSed[Oxygen_i];
    IRR = em->localSed[Light_i];
    Si  = em->localSed[Si_i];
    DSi = em->localSed[Det_Si_i];
    Fe  = em->localSed[MicroNut_i];
   

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].habitat_type == SED &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||  
				FunctGroupArray[guild].invert_type == LG_PHY || 
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					FunctGroupArray[guild].invertProps->SP_IRR = em->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
				}
	}
/**
Construct PREYinfo vector (for use in Eat()
**/
    PREYinfo[PLinv_id] = PL;
    PREYinfo[PSinv_id] = PS;
    PREYinfo[DFinv_id] = DF;
    PREYinfo[MBinv_id] = MB;
    PREYinfo[BBinv_id] = BB;
    PREYinfo[BOinv_id] = BO;
    PREYinfo[BDinv_id] = BD;
    PREYinfo[BCinv_id] = BC;
    PREYinfo[DLsedinv_id] = DL;
    PREYinfo[DCsedinv_id] = DC;
    PREYinfo[DRsedinv_id] = DR;

    for(guild=0; guild<availfish_id; guild++){
        if(!(_finite(PREYinfo[guild]))){
            fprintf(llogfp,"%e box%d-%d %s is %e in PREYinfo\n", 
                bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[spPREYid[guild]], PREYinfo[guild]);
        }
    }


/***
Note: no detritus availability scaling as all detritvores here are specialised for it,
not supplementing omnivorous diet
***/

/****************************** ECOLOGICAL INDICATORS *******************************/
    if(it_count == 1){
        DivHere = 0;

        /* Local diversity proxy */
        if(bm->SP_prms[MBguild_id][flag_id] && (MB > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BBguild_id][flag_id] && (BB > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BCguild_id][flag_id] && (BC > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BDguild_id][flag_id] && (BD > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BOguild_id][flag_id] && (BO > bm->min_pool))
            DivHere ++;
    }

     for(guild = 0; guild < bm->K_num_tot_sp; guild++){
 
        if(FunctGroupArray[guild].isVertebrate == FALSE)
            InitInvertProperties(bm, guild); 
    }
    
/****************************** ECOLOGICAL PROCESSES *********************************/
/**
Microphytobenthos growth.
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN.
**/
    DIN = NO + NH;

    if(!DIN){
        DIN = bm->min_pool;
        fprintf(llogfp,"Time: %e, box: %d, layer: %d had to reset DIN in sediment to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
        warn("Time: %e, box: %d, layer: %d had to reset DIN in sediment to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
    }

/**
Nutrient limitation allows for N or Si limitation and calculate uptake of NO3, NH4
**/
    guild = MBguild_id;
	doPrimaryProduction(bm, MBguild_id,bm->flagnut, MB, DIN, NH, NO, Si, Fe, IRR, llogfp);

	em->sedFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis - FunctGroupArray[guild].invertProps->mortality;

    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
	bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->lysis + FunctGroupArray[guild].invertProps->mortality;

	em->diagFlux[FunctGroupArray[MBguild_id].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;

/**
Natural Mortality
Phytoplankton suffer natural mortality in the sediment:
**/
    guild = PLguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
		FunctGroupArray[guild].invertProps->mortality = mL_sp * PL;
        bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->mortality;
        chl_PL = PL;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->mortality;


    } else {
		FunctGroupArray[guild].invertProps->mortality = 0.0;
        chl_PL = 0.0;
    }


    guild = PSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        FunctGroupArray[guild].invertProps->mortality = mL_sp * PS;
        bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->mortality;
        chl_PS = PS;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->mortality;

    } else {
        FunctGroupArray[guild].invertProps->mortality = 0.0;
        chl_PS = 0.0;
    }

    guild = DFguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        FunctGroupArray[guild].invertProps->mortality = mL_sp * DF;
        bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->mortality;
        chl_DF = DF;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->mortality;

    } else { 
        FunctGroupArray[guild].invertProps->mortality = 0.0;
        chl_DF = 0.0;
    }

/**
(All this mortality goes to labile detritus).

Infaunal benthic groups.
Formulations are as for other consumers (say zooplankton), but can only 
exploit resources within the sediment and die off if below the oxygen
depth or oxygen is too low. 
**/
    guild = BBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    
    if(flag_sp){
        hO_BB = Oxygen(1, O2, 0.0, 0.0, mD_BB);
        BB_DL = BB * Bact_stim * XBB_DL * hO_BB 
            / (Bact_stim * XBB_DL * hO_BB + Bact_stim * XBB_DR * hO_BB + small);
        BB_DR = BB * Bact_stim * XBB_DR * hO_BB 
            / (Bact_stim * XBB_DL * hO_BB + Bact_stim * XBB_DR * hO_BB + small);
    } else {
        BB_DL = 0.0;
        BB_DR = 0.0;
    }
    
    /** Meiofauna **/
    guild = BOguild_id;    
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    active_sp = (int)(bm->SP_prms[guild][active_id]);
    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp && active_sp){

		 if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);

        if( flagBOlim )
            BOpopn = max(small, BO * (1.0 - BO / (FunctGroupArray[guild].invertProps->max * (area_flat + area_soft) + small)));
        else
            BOpopn = BO;

        hO_BO = Oxygen(bm->O2case, O2, KO2_BO, KO2LIM_BO, mD_BO);
        Prey_Avail(bm, llogfp, guild, BO, BD, BC, MB, DL, DR, DC, FunctGroupArray[guild].invertProps->KDEP, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);



		invertGrazeSed(bm, guild,llogfp, FALSE, FALSE, FALSE, 0, BOpopn, BO, FunctGroupArray[guild].invertProps->SP_C*hO_BO, FunctGroupArray[guild].invertProps->mum,
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],

					0.0, bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], 0, 0,
					BB_DL, BB_DR, 0, avail_BB * p_BBben,
					(1.0 - hO_BO) * mO_BO, FDL_benth,
					0, 0, DL, DR,  PREYinfo,
					GRAZEinfo,  smLayerThick, 
					FunctGroupArray[guild].invertProps->sn, VERTinfo, inv_mat_pcnt, inv_feed_while_spawn, inv_spawn_now, predcase_sp);
    }

    /** Benthic deposit feeders **/   
    if(it_count == 1){
        guild = BDguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){

			if( predcase_sp == 3 )  
                quit("Invalid predcase for BD\n");

            if( flagBDlim )
                BDpopn = max(small, BD * (1.0 - BD / (FunctGroupArray[guild].invertProps->max * (area_flat + area_soft) + small)));
            else
                BDpopn = BD;

            hO_BD = Oxygen(bm->O2case, O2, KO2_BD, KO2LIM_BD, mD_BD);

            Prey_Avail(bm, llogfp, guild, BO, BD, BC, MB, DL, DR, DC, FunctGroupArray[guild].invertProps->KDEP, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);

			invertGrazeSed(bm, guild, llogfp, FALSE, TRUE, FALSE, 0, BDpopn, BD, FunctGroupArray[guild].invertProps->SP_C*hO_BD, FunctGroupArray[guild].invertProps->mum,
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
					0.0, bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], 0, 0,
					BB_DL, BB_DR, 0, avail_BB * p_BBben, 
					(1.0 - hO_BD) * mO_BD,  FDL_benth,
					0, 0, DL, DR,  PREYinfo,
					GRAZEinfo, smLayerThick, 
					FunctGroupArray[guild].invertProps->sn, VERTinfo, inv_mat_pcnt, inv_feed_while_spawn, inv_spawn_now, predcase_sp);

        }

        /** Carnivorous infauna **/
        guild = BCguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);

        if(flag_sp && active_sp){
			if( predcase_sp == 3 )  
                quit("Invalid predcase for BC\n");

            hO_BC = Oxygen(bm->O2case, O2, KO2_BC, KO2LIM_BC, mD_BC);

            Prey_Avail(bm, llogfp, guild, BO, BD, BC, MB, DL, DR, DC, FunctGroupArray[guild].invertProps->KDEP, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
            

			invertGrazeSed(bm, guild, llogfp, FALSE, TRUE, FALSE, 0, BC, BC, FunctGroupArray[guild].invertProps->SP_C*hO_BC, FunctGroupArray[guild].invertProps->mum,
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
					0.0, bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], 0, 0,
					BB_DL, BB_DR, 0, avail_BB * p_BBben, 
					(1.0 - hO_BC) * mO_BC, FDL_benth,
					0, 0, DL, DR,  PREYinfo,

					GRAZEinfo,   smLayerThick, 
					FunctGroupArray[guild].invertProps->sn, VERTinfo, inv_mat_pcnt, inv_feed_while_spawn, inv_spawn_now, predcase_sp);

		}
        
/**
Bioturbation and Bioiirigation effects of feeding 
**/
        Turbatn_contribs = KTUR_BC * FunctGroupArray[BCguild_id].invertProps->grazing + KTUR_BD * FunctGroupArray[BDguild_id].invertProps->grazing;
        Irrig_contribs = KIRR_BD * FunctGroupArray[BDguild_id].invertProps->grazing + KIRR_BC * FunctGroupArray[BCguild_id].invertProps->grazing + KIRR_BO * FunctGroupArray[BOguild_id].invertProps->grazing;
    }
/** 
Sedimentary bacteria

Use available nutrients and detritus as growth substrate. Perform some
detrital breakdown - but other chemical breakdown and nitrification still retained
explicitly below. There are two kinds of bacteria here, the first is aerobic and the
second is anaerobic (or very top part of that community as most will be
below that part of the sediment represented by the model). 
Assumes all unassimilated material is excreted (unlike other consumers where
split across ammonia and detritus), though products of
mortality are split across DL and NH in the usual way.
**/
    Adsorp_NH = p_NH_anad + 1.0;

    guild = BBguild_id;
//    InitInvertEatProperties(bm, guild);
//    InitInvertActivitiesProperties(bm, guild);
    
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        hO_BB = Oxygen(1, O2, 0.0, 0.0, mD_BB);
        potential_BB = BB * FunctGroupArray[guild].invertProps->mum 
            * pow(max(0.0,(1.0 - BB / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small))), k_BB);
        BB_DL = BB * Bact_stim * XBB_DL * DL * hO_BB 
            / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
        BB_DR = BB * Bact_stim * XBB_DR * DR * hO_BB 
            / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
        if(flagkdrop)
            potential_BB = FunctGroupArray[guild].invertProps->mum * (BB_DL * (1.0 - pow(BB_DL/(XBB_DL * DL),3.0)) 
                + BB_DR * (1.0 - pow(BB_DR/(XBB_DR * DR),3.0)));
        FunctGroupArray[guild].invertProps->growth = max(0.0, potential_BB);
        FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].invertProps->growth * BB_DL / (BB * bm->SP_prms[BBguild_id][E3_id]);
        FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].invertProps->growth * BB_DR / (BB * bm->SP_prms[BBguild_id][E4_id]);
        FunctGroupArray[guild].invertProps->mortality = (mL_sp + (1.0 - hO_BB) * mO_BB) * BB;
        FunctGroupArray[guild].invertProps->prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - bm->SP_prms[BBguild_id][E3_id]) + FunctGroupArray[guild].invertProps->mortality * bm->SP_prms[BBguild_id][FDMort_id]) * FBB_DR;  
        FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - bm->SP_prms[BBguild_id][E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - bm->SP_prms[BBguild_id][E4_id]) 
            + FunctGroupArray[guild].invertProps->mortality * bm->SP_prms[BBguild_id][FDMort_id]) * FBB_DON * (1.0 - FBB_DR);
        FunctGroupArray[guild].invertProps->releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - bm->SP_prms[BBguild_id][E3_id])) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR))
            + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - bm->SP_prms[BBguild_id][E4_id]) * (1.0 - FBB_DON * (1.0 - FBB_DR))
            + FunctGroupArray[guild].invertProps->mortality * (1.0 - bm->SP_prms[BBguild_id][FDMort_id] * FBB_DR - bm->SP_prms[BBguild_id][FDMort_id] * FBB_DON * (1.0 - FBB_DR));
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = - FunctGroupArray[guild].invertProps->uptakeDL;
        bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - FunctGroupArray[guild].invertProps->uptakeDR;

    } 
    
/**
Remineralization of detritus.- only used when bacteria off.
(This is identical to the water column formulation)
Labile detritus breaks down at a fixed specific rate r_DL. A fraction FDSON_D
is converted to DON, and a fraction FDR_DL to refractory detritus, DR, with
the remainder released as ammonia, NH. Thus:
**/
    if(flag_sp){
        DLbreak = 0.0;
        DLremin = 0.0;          
        DLsolDON = 0.0;
        DLprodnDR = 0.0;
        DRremin = 0.0;
        DRsolDON = 0.0;

    } else {
        DLbreak = r_DL * DL;
        DLremin = DLbreak * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));           
        DLsolDON = DLbreak * FDON_D*(1.0 - FDR_DL);
        DLprodnDR = DLbreak * FDR_DL;
/**
Refractory detritus breaks down at a rate r_DR, and a proportion FDON_D is
solubilised to DON, so:
**/
        DRremin = r_DR * DR * (1.0 - FDON_D);                   
        DRsolDON = r_DR * DR * FDON_D;

        /* Diagnostic information storage */
        bm->DebugInfo[DRsedguild_id][sed_id][DiagnostNHsed_id] = DRremin;
        bm->DebugInfo[DLsedguild_id][sed_id][DiagnostNHsed_id] = DLremin;
        bm->DebugInfo[DLsedguild_id][sed_id][DiagnostDLsed_id] = - DLbreak;
        bm->DebugInfo[DLsedguild_id][sed_id][DiagnostDRsed_id] = DLprodnDR;

    }
/**
Carrion is assumed to be the whole carcasses before action of bacteria.
Once the carrion has disintegrated into labile detritus (happens on the order of a day)
then it is available to bacteria (not exactly right, but is easier to habdle and
doesn't introduce a great lag). Here carrion break down from big chunks (carcasses)
to labile and refractory detritus.
**/
    if(it_count == 1){
        DCbreak = r_DC * DC;
        DCprodnDR = DCbreak * FDR_DC;
        DCprodnDL = DCbreak * (1.0 - FDR_DC);

        bm->DetritusProd[sed_id][DRdet_id] += DCprodnDR;
        bm->DetritusProd[sed_id][DLdet_id] += DCprodnDL;
        bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += DCprodnDR;
        bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += DCprodnDL;

        /* Diagnostic information storage */
        bm->DebugInfo[DCsedguild_id][sed_id][DiagnostDRsed_id] = DCprodnDR;
        bm->DebugInfo[DCsedguild_id][sed_id][DiagnostDLsed_id] = DCprodnDL;

    }
/**
DON breaks down at a fixed rate r_DON. All other fluxes are calculated per
unit volume of sediment, but DON breakdown is calculated per unit pore water
volume. This is corrected by multiplying by sediment porosity:
**/
    DONremin = r_DON * DON * sporosity;
/**
Nitrification and denitrification.

In the sediment, ammonia produced through remineralization of detritus or
DON is subject to nitrification and denitrification. The proportions of the
ammonia produced which are nitrified and denitrified are assumed to depend
on the net ammonia production (respiration) rate, given by total respiration
- MPB production. The nitrification efficiency is assumed to fall off from a
maximum of Dmax at zero respiration to zero beyond a cut-off respiration
rate, R_0. The denitrification efficiency is assumed to increase from zero
at zero respiration rate, to 100% at a threshold respiration rate R_D. Both
R_0 and R_D are rates per m2, and respiration has to be corrected for layer
depth. Thus, in the sediment:
**/
    Remin = DLremin + DONremin + DRremin;

    ReminNet = max((Remin + FunctGroupArray[BBguild_id].invertProps->releaseNH + Fben_den * (FunctGroupArray[BOguild_id].invertProps->releaseNH + FunctGroupArray[BDguild_id].invertProps->releaseNH) - FunctGroupArray[MBguild_id].invertProps->uptakeNH), 0.0);
    
    Nitrific_eff = Dmax * max ( (1.0 - ReminNet * smLayerThick / R_0), 0);

    /** Nitrification = Remin * Nitrific_eff;     **/
    Nitrification = ReminNet* Nitrific_eff;

    Denitrific_eff = min (ReminNet * smLayerThick/ R_D, 1.0);

    Denitrification = Nitrification * Denitrific_eff;

	ReminNet = Remin - FunctGroupArray[MBguild_id].invertProps->growth;

    /* Diagnostic information storage */
    bm->DebugInfo[DRsedguild_id][sed_id][DiagnostNHsed_id] = Remin - Nitrification;
    
/*******************************************************************************************
Reconcile global consumption for adaptive timestep
*/
    if(it_count != 1){
        for(guild=0; guild<nprey_id; guild++){
            bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[sed_id][guild];
        }
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProd[kij][guild] += bm->NutsProdGlobal[sed_id][kij][guild];
                bm->NutsLost[kij][guild] += bm->NutsLostGlobal[sed_id][kij][guild];
                bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[sed_id][kij][guild];
                bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[sed_id][kij][guild];
            }
        }
    }

/**********************************************************************************
The equations for rate of change of tracers are:

Large Phytoplankton in sediment
**/
	em->sedFlux[Diatom_N_i] = - FunctGroupArray[PLguild_id].invertProps->mortality - bm->INVERT_PREYeaten[PLinv_id];
    em->sedFlux[Diatom_S_i] = - (FunctGroupArray[PLguild_id].invertProps->mortality + bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;

    bm->DebugFluxInfo[PLguild_id][loss_id] = FunctGroupArray[PLguild_id].invertProps->mortality + bm->INVERT_PREYeaten[PLinv_id];


/**
Small phytoplankton in sediment
**/
    em->sedFlux[PicoPhytopl_N_i] = - FunctGroupArray[PSguild_id].invertProps->mortality - bm->INVERT_PREYeaten[PSinv_id];

    bm->DebugFluxInfo[PSguild_id][loss_id] = FunctGroupArray[PSguild_id].invertProps->mortality + bm->INVERT_PREYeaten[PSinv_id];

/**
Dinoflagellates in sediment
**/ 
    em->sedFlux[DinoFlag_N_i] = - FunctGroupArray[DFguild_id].invertProps->mortality - bm->INVERT_PREYeaten[DFinv_id];

    bm->DebugFluxInfo[DFguild_id][loss_id] = FunctGroupArray[DFguild_id].invertProps->mortality + bm->INVERT_PREYeaten[DFinv_id];

/**
Microphytobenthos in sediment
**/
	em->sedFlux[MicroPB_N_i] += - bm->INVERT_PREYeaten[MBinv_id];
    em->sedFlux[MicroPB_S_i] = em->sedFlux[MicroPB_N_i] * X_SiN;

    bm->DebugFluxInfo[MBguild_id][loss_id] += bm->INVERT_PREYeaten[MBinv_id];

/**
Bacteria in the sediment
**/
    em->sedFlux[Sed_Bact_N_i] = FunctGroupArray[BBguild_id].invertProps->growth - FunctGroupArray[BBguild_id].invertProps->mortality - bm->INVERT_PREYeaten[BBinv_id];

    if( em->sedFlux[Sed_Bact_N_i] > BBthresh)
        em->sedFlux[Sed_Bact_N_i] = em->sedFlux[Sed_Bact_N_i] * BBdamp;

    bm->DebugFluxInfo[BBguild_id][gain_id] = FunctGroupArray[BBguild_id].invertProps->growth;
    bm->DebugFluxInfo[BBguild_id][loss_id] = FunctGroupArray[BBguild_id].invertProps->mortality + bm->INVERT_PREYeaten[BBinv_id];

/**
Meiobenthos in the sediment
**/
    em->sedFlux[Meiobenth_N_i] = FunctGroupArray[BOguild_id].invertProps->growth - FunctGroupArray[BOguild_id].invertProps->mortality - bm->INVERT_PREYeaten[BOinv_id];

    bm->DebugFluxInfo[BOguild_id][gain_id] = FunctGroupArray[BOguild_id].invertProps->growth;
    bm->DebugFluxInfo[BOguild_id][loss_id] = FunctGroupArray[BOguild_id].invertProps->mortality + bm->INVERT_PREYeaten[BOinv_id];

/**
Deposit feeders in the sediment
**/
    if(it_count == 1){
        em->sedFlux[Deposit_Feeder_N_i] = FunctGroupArray[BDguild_id].invertProps->growth - FunctGroupArray[BDguild_id].invertProps->mortality - bm->INVERT_PREYeaten[BDinv_id];

        bm->DebugFluxInfo[BDguild_id][gain_id] = FunctGroupArray[BDguild_id].invertProps->growth;
        bm->DebugFluxInfo[BDguild_id][loss_id] = FunctGroupArray[BDguild_id].invertProps->mortality + bm->INVERT_PREYeaten[BDinv_id];

/**
Infaunal carnivores in the sediment
**/
        em->sedFlux[Benthic_Carniv_N_i] = FunctGroupArray[BCguild_id].invertProps->growth - FunctGroupArray[BCguild_id].invertProps->mortality - bm->INVERT_PREYeaten[BCinv_id];

        bm->DebugFluxInfo[BCguild_id][gain_id] = FunctGroupArray[BCguild_id].invertProps->growth;
        bm->DebugFluxInfo[BCguild_id][loss_id] = FunctGroupArray[BCguild_id].invertProps->mortality + bm->INVERT_PREYeaten[BCinv_id];
    }
/**
Ammonium in sediment
**/
    em->sedFlux[NH3_i] =  Remin - Nitrification + FunctGroupArray[BBguild_id].invertProps->releaseNH 
        + bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id]; 

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = Remin - Nitrification + FunctGroupArray[BBguild_id].invertProps->releaseNH;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostNHsed_id] = em->sedFlux[NH3_i];

    bm->DebugFluxInfo[NHsedguild_id][gain_id] = Remin + FunctGroupArray[BBguild_id].invertProps->releaseNH + bm->NutsProd[sed_id][NH_id];
    bm->DebugFluxInfo[NHsedguild_id][loss_id] = Nitrification + bm->NutsLost[sed_id][NH_id];

/**
Nitrate in sediment
**/
    em->sedFlux[NO3_i] = Nitrification - Denitrification - bm->NutsLost[sed_id][NO_id];

    bm->DebugFluxInfo[NOsedguild_id][gain_id] = Nitrification;
    bm->DebugFluxInfo[NOsedguild_id][loss_id] = Denitrification + bm->NutsLost[sed_id][NO_id];

/**
Micronutrient in sediment - dependent on N flux minus takeup due to primary production
**/
    if(bm->flagmicro){
        em->sedFlux[MicroNut_i] = (em->sedFlux[NH3_i] + Nitrification + bm->NutsLost[sed_id][NH_id]) * X_FeN
            - bm->NutsLost[sed_id][Fe_id];

        bm->DebugFluxInfo[Fesedguild_id][gain_id] = (em->sedFlux[NH3_i] + Nitrification + bm->NutsLost[sed_id][NH_id]) * X_FeN;
        bm->DebugFluxInfo[Fesedguild_id][loss_id] = bm->NutsLost[sed_id][Fe_id];
    } else {
        em->sedFlux[MicroNut_i] = 0.0;

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
    }

/**
Labile detritus in sediment
**/
    em->sedFlux[Lab_Det_N_i] =  bm->DetritusProd[sed_id][DLdet_id] 
        - bm->DetritusLost[sed_id][DLdet_id] - DLbreak - FunctGroupArray[BBguild_id].invertProps->uptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = - DLbreak - FunctGroupArray[BBguild_id].invertProps->uptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDLsed_id] = em->sedFlux[Lab_Det_N_i];

    bm->DebugFluxInfo[DLsedguild_id][gain_id] = bm->DetritusProd[sed_id][DLdet_id];
    bm->DebugFluxInfo[DLsedguild_id][loss_id] = bm->DetritusLost[sed_id][DLdet_id] + DLbreak + FunctGroupArray[BBguild_id].invertProps->uptakeDL;

/**
Carrion in sediment
**/
    if(it_count == 1)
        em->sedFlux[Carrion_N_i] = - DCbreak - bm->INVERT_PREYeaten[DCsedinv_id];

    bm->DebugFluxInfo[DCsedguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCsedinv_id];
/**
Refractory detritus in sediment
**/
    em->sedFlux[Ref_Det_N_i] = DLprodnDR - DRremin - DRsolDON - FunctGroupArray[BBguild_id].invertProps->uptakeDR
        + FunctGroupArray[BBguild_id].invertProps->prodnDR + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[sed_id][DRdet_id];

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = DLprodnDR - DRremin - DRsolDON - FunctGroupArray[BBguild_id].invertProps->uptakeDR + FunctGroupArray[BBguild_id].invertProps->prodnDR;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDRsed_id] = em->sedFlux[Ref_Det_N_i];

    bm->DebugFluxInfo[DRsedguild_id][gain_id] = DLprodnDR + FunctGroupArray[BBguild_id].invertProps->prodnDR + bm->DetritusProd[sed_id][DRdet_id];
    bm->DebugFluxInfo[DRsedguild_id][loss_id] = DRremin + DRsolDON + FunctGroupArray[BBguild_id].invertProps->uptakeDR + bm->DetritusLost[sed_id][DRdet_id];

/**
DON in water or sediment
**/
    em->sedFlux[DON_i] = DLsolDON + DRsolDON - DONremin + FunctGroupArray[BBguild_id].invertProps->prodnDON;   

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + FunctGroupArray[BBguild_id].invertProps->prodnDON;
    bm->DebugFluxInfo[DONguild_id][loss_id] = DONremin;

/**
Oxygen in sediment
**/
    em->sedFlux[Oxygen_i] = - X_ON * ( em->sedFlux[NH3_i] + em->sedFlux[NO3_i] );

    bm->DebugFluxInfo[O2sedguild_id][loss_id] = X_ON * (em->sedFlux[NH3_i] + em->sedFlux[NO3_i]);

/**
Dissolved silica in sediment
**/
    em->sedFlux[Si_i] = r_DSi*DSi - bm->NutsLost[sed_id][Si_id];

    bm->DebugFluxInfo[Sisedguild_id][gain_id] = r_DSi * DSi;
    bm->DebugFluxInfo[Sisedguild_id][loss_id] = bm->NutsLost[sed_id][Si_id];

/**
Detrital Silica in sediment
**/
    em->sedFlux[Det_Si_i] = (FunctGroupArray[PLguild_id].invertProps->mortality + bm->INVERT_PREYeaten[PLinv_id]
        + FunctGroupArray[MBguild_id].invertProps->mortality + FunctGroupArray[MBguild_id].invertProps->lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi*DSi;

    bm->DebugFluxInfo[DSisedguild_id][gain_id] = (FunctGroupArray[PLguild_id].invertProps->mortality + bm->INVERT_PREYeaten[PLinv_id]
        + FunctGroupArray[MBguild_id].invertProps->mortality + FunctGroupArray[MBguild_id].invertProps->lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
    bm->DebugFluxInfo[DSisedguild_id][loss_id] = r_DSi * DSi;

/**
Correct dissolved tracer fluxes for pore water volume:
**/
    em->sedFlux[NH3_i] = em->sedFlux[NH3_i] / sporosity;
    em->sedFlux[NO3_i] = em->sedFlux[NO3_i] / sporosity;
    em->sedFlux[DON_i] = em->sedFlux[DON_i] / sporosity;
    em->sedFlux[Oxygen_i] = em->sedFlux[Oxygen_i] / sporosity;
    em->sedFlux[Si_i] = em->sedFlux[Si_i]/ sporosity;
    
/**
Temperature 
**/
    em->localSed[Temp_i] = H2Otemp;

/** 
Diagnostic variables and ecological indicators
**/
	em->localSed[Chl_a_i] = (FunctGroupArray[MBguild_id].invertProps->chl + chl_PS + chl_PL + chl_DF) / X_CHLN;
	
    if(it_count == 1){
        em->localDiag[DivCount_i] += DivHere;
    }

    em->localDiag[PercentDenitri_i] =  Nitrific_eff * Denitrific_eff * 100.0;
    em->localDiag[Nitrif_eff_i] = Nitrific_eff;
    em->localDiag[Denitrif_eff_i] = Denitrific_eff;

    em->diagFlux[Don_Prod_i] = DLsolDON + DRsolDON - DONremin;  
    
    em->diagFlux[FunctGroupArray[BBguild_id].prodnTracers[0]] = FunctGroupArray[BBguild_id].invertProps->growth;
    em->diagFlux[FunctGroupArray[BBguild_id].GrazingTracers[0]] = FunctGroupArray[BBguild_id].invertProps->uptakeDL + FunctGroupArray[BBguild_id].invertProps->uptakeDR;
    em->diagFlux[FunctGroupArray[BOguild_id].prodnTracers[0]] = FunctGroupArray[BOguild_id].invertProps->growth;
    em->diagFlux[FunctGroupArray[BOguild_id].GrazingTracers[0]] =  FunctGroupArray[BOguild_id].invertProps->grazing;
    
    if( it_count == 1 ){        
        em->diagFlux[FunctGroupArray[BDguild_id].prodnTracers[0]] = FunctGroupArray[BDguild_id].invertProps->growth;
        em->diagFlux[FunctGroupArray[BDguild_id].GrazingTracers[0]] = FunctGroupArray[BDguild_id].invertProps->grazing;        
        em->diagFlux[FunctGroupArray[BCguild_id].prodnTracers[0]] = FunctGroupArray[BCguild_id].invertProps->growth;
        em->diagFlux[FunctGroupArray[BCguild_id].GrazingTracers[0]] = FunctGroupArray[BCguild_id].invertProps->grazing;        
    }

    em->diagFlux[Recyc_N_i] = ReminNet;
    em->sedFlux[Denitrification_i] = Denitrification;
    em->sedFlux[Nitrification_i] = Nitrification;

/* check diagnostics */
    if((bm->which_check > DSiguild_id) && (bm->which_check < not_tracking_flux)){
        flux_correct = sporosity;  // Correct nutrient fluxes in the sediment for sediment porosity
    } else
        flux_correct = 1.0;

    if(bm->which_check < not_tracking_flux){
	
        if(it_count == 1){
            em->localSed[DiagNGain_i] = ((bm->DebugFluxInfo[bm->which_check][gain_id]) / flux_correct) * dtsz;
            em->localSed[DiagNLoss_i] = ((bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
            em->localSed[DiagNFlux_i] = ((bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
        } else {
            em->localSed[DiagNGain_i] += ((bm->DebugFluxInfo[bm->which_check][gain_id]) / flux_correct) * dtsz;
            em->localSed[DiagNLoss_i] += ((bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
            em->localSed[DiagNFlux_i] += ((bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
        }
    } 

    if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt >= bm->checkstart) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))))
        Call_Diagnostics(bm,sed_id,llogfp,0);

    if(bm->checkbiom && bm->current_box == bm->checkbox)
        TotalAbundance(bm, bm->dt, 1, llogfp);


/* test flux balance */
    if (bm->ecotest > 1) {

       smFlux = em->sedFlux[Diatom_N_i] + em->sedFlux[PicoPhytopl_N_i] + em->sedFlux[DinoFlag_N_i] 
        + em->sedFlux[Gelat_Zoo_N_i] + em->sedFlux[Carniv_Zoo_N_i] + em->sedFlux[Zoo_N_i] 
        + em->sedFlux[MicroZoo_N_i] + em->sedFlux[Pelag_Bact_N_i] 
        + em->sedFlux[Deposit_Feeder_N_i] + em->sedFlux[Benthic_Carniv_N_i]
        + em->sedFlux[Meiobenth_N_i] + em->sedFlux[Sed_Bact_N_i] + em->sedFlux[MicroPB_N_i]
        + em->sedFlux[NH3_i]*sporosity + em->sedFlux[NO3_i]*sporosity 
        + em->sedFlux[Lab_Det_N_i] + em->sedFlux[Ref_Det_N_i] + em->sedFlux[Carrion_N_i]
        + em->sedFlux[DON_i]*sporosity + em->sedFlux[Denitrification_i];

       if (fabs(smFlux) > Flux_tol){

            /* Figure out the culprit */
            MaxFluxCheck(bm, 0, em->sedFlux, 0, 2, &max_flux_id, &flux_model_id, bm->K_num_cohorts);
            if(flux_model_id == 2){
                fprintf(llogfp,"biggest sediment flux was NETFLUX[%d] = %e\n", max_flux_id, em->sedFlux[max_flux_id]);
            } else
                fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");

            /* Check diagnostic terms */
            if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->current_box == bm->checkbox) || (bm->dayt >= bm->checkstart)))
                Call_Diagnostics(bm,epi_id,llogfp,0);

            /* List all figures */
			fprintf(llogfp, "SedimentBox\n");

            PrintFlux(bm, sed_id, em->sedFlux, 0, 0, noqnan_n_fail, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);           
            Textfile_Dump(bm, llogfp);
            quit("Error of flux balance in sediment box: %d on day: %e, smflux: %e\n", 
                bm->current_box, bm->dayt, smFlux);
       }

       if ( verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)){
            /* List all figures */
		   fprintf(llogfp, "debug SedimentBox\n");
            PrintFlux(bm, sed_id, em->sedFlux, 0, 0, noqnanverbose, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);
       }
    }


   if(!(_finite( em->sedFlux[NH3_i] ))){
        /* Check diagnostic terms */
        Call_Diagnostics(bm,sed_id,llogfp,1);

        /* List all figures */
        PrintFlux(bm, sed_id, em->sedFlux, 0, 0, qnancheck, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);

        Textfile_Dump(bm, llogfp);
        quit("Got an QNAN result box: %d, layer: %d on day: %e, smflux: %e\n", 
            bm->current_box, bm->current_layer, bm->dayt, smFlux);
   }
}

/************ EPIBENTHIC MODULE***************************************************************

This module calculates rate of change of tracers due to biogeochemical
processes associated with epibenthos in the adjacent water column and
sediment cells.

Begin by transferring tracer values from array argument to local variables
(see Table above). We must now distinguish between water column tracers and
sediment tracers in the local variables. We add an s to denote sediment tracers:

Need to correct for thickness of water column layer wcLayerThick, 
and sediment layer smLayerThick.

*********/

void EpibenthicBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp){

	/** local variables and data **/

  /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, SG = 0, MA = 0, ZS = 0, DL = 0, DR = 0, NH = 0, NO = 0, IRR = 0, 
	  BB = 0, BD = 0, BC = 0, BG = 0, BMS = 0, BMD = 0, O2 = 0, ZM = 0, ZL = 0, ZG = 0,
	  PB = 0, CEP = 0, jCEP = 0, aCEP = 0, DC = 0, BML = 0, DIN = 0, NHs = 0, NOs = 0, DLsed = 0, 
	  DRsed = 0, DCsed = 0, BFS = 0, BFD = 0, DINs = 0, jPWN = 0, aPWN = 0, PWN = 0, BO = 0, 
	  MBsed = 0, PLsed = 0, PSsed = 0, DF = 0, DFsed = 0, Fe = 0, BFF = 0;

  /* Define nutrient and primary producer names */
  double p_MAcover = 0, p_SGcover = 0,
	 p_MBcover = 0, avail_PS = 0, avail_PL = 0, avail_DF = 0;

  /* Define Filter feeder names */
  double   Crwd_Effect = 0,  BFStransDR = 0, NumBFS = 0, 
	   x_BFS = 0, hO_BFS = 0,
	   BFDtransDR = 0, NumBFD = 0,
	   x_BFD = 0, hO_BFD = 0,
	   p_BFScover = 0, p_BFDcover = 0, p_BFFcover = 0,  NumBFF = 0, x_BFF = 0,
	   BFFtransDR = 0, BFSpopn = 0, BFFpopn = 0, BFDpopn = 0;
  
  /* Define macro- and mega-zoobenthos names */
  double   hO_BMS = 0, hO_BMD = 0,  BMDgrazeFISH = 0,
	   hO_BML = 0, BMDgrazeDCsed = 0,
	   BMLgrazeFISH = 0, BMSgrazeFISH = 0;

  /* Define prawn names */
  double  PWNgrazeTot = 0, jPWNgraze_eaten = 0, aPWNgraze_eaten = 0, PWN_mat_pcnt = 0, jPWNgrazeFISH = 0, aPWNgrazeFISH = 0;

  /* Define cephalopod names */
  double   CEPgrazeTot = 0, jCEPgrazeFISH = 0, aCEPgrazeFISH = 0, jCEPgraze_eaten = 0, aCEPgraze_eaten = 0, CEP_mat_pcnt = 0;

  /* Define herbivorous grazer names */
  double   hO_BG = 0, BGpopn = 0, BGgrazePSsed = 0, BGgrazePLsed = 0, BGgrazeDFsed = 0;


  /* Define fish and eating activity names */
  double   avail_fishfood = 0;

  /* Define bacteria names */
  double   PB_DL = 0, PB_DR = 0, BB_DL = 0, BB_DR = 0, hO_BB = 0, avail_BB = 0;
  
  /* Define detritus names */
  double   DLscale = 0, DRscale = 0, sDLscale = 0, sDRscale = 0, sDCscale = 0;
  
  /* Define habitat modification names */
  double   end_date = 0, BEDmultA = 0, BEDmultB = 0, BEDstart = 0, BEDperiod = 0, depth_scalar = 0, area_hab = 0;

  /* Define ecological indicators */
  double   DivHere = 0, InfEpiRatio = 0;

  /* Define pool = 0, flux and flag names */
  double   wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFlux4 = 0, 
	  smFlux = 0, smFlux1 = 0, smFlux2 = 0, epiFlux = 0, epiFlux1 = 0,
	  epiFlux2 = 0, epiFishing = 0, TotFlux = 0;

  /* Define spawning timing signals */
  int		spawnchrt = 0, sp_feed_while_spawn = 0, sp_spawn_now = 0, seperate_sp = 0, spawnguild = 0;

  int      guild = 0, guildcat = 0, kij = 0, i = 0, now_change = 0, past_change = 0,
	  flag_sp = 0, active_sp = 0, predcase_sp = 0, sp = 0, nf = 0, flagjuv_sp = 0,
	  fished_chrt = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int	   ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;
  //int	   smdiagstartvar = diagstartvar - numwcvar;

  int	   inv_feed_while_spawn = 1;
  int	   inv_spawn_now = 0;

  double   inv_mat_pcnt = 0.0;	// As want all to spawn as included in growth for invertebrate pools
  int 		fgIndex, cohort;

  double **dead = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
  double *initialTracerBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);
  double *initialSedBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);
  double *initialEpiBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);
  

	/* Set pointers to sediment and epibenthic cells */
	
/*******************************************************************************/
	/* Set initial tracer values - note vertebrate values are set when
	   WaterColumnBox are called 
	*/

  for(i = 0; i < bm->ntracer; i++){
	initialTracerBiomass[i] = em->localTracer[i];
	initialSedBiomass[i] = em->localSed[i];
	initialEpiBiomass[i] = em->localEpi[i];
  }

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].habitat_type == EPIFAUNA &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||  
				FunctGroupArray[guild].invert_type == LG_PHY || 
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					FunctGroupArray[guild].invertProps->SP_IRR = em->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
				}
	}
	
	PL = em->localTracer[Diatom_N_i];
	PS = em->localTracer[PicoPhytopl_N_i];
	DF = em->localTracer[DinoFlag_N_i];
	ZS = em->localTracer[MicroZoo_N_i];
	ZM = em->localTracer[Zoo_N_i];
	ZL = em->localTracer[Carniv_Zoo_N_i];
	ZG = em->localTracer[Gelat_Zoo_N_i];
	DC = em->localTracer[Carrion_N_i];
	DL = em->localTracer[Lab_Det_N_i];
	DR = em->localTracer[Ref_Det_N_i];
	NH = em->localTracer[NH3_i];
	NO = em->localTracer[NO3_i];
	O2 = em->localTracer[Oxygen_i];
	PB = em->localTracer[Pelag_Bact_N_i];
	MB = em->localTracer[MicroPB_N_i];
	Fe = em->localTracer[MicroNut_i];

	jCEP = em->localTracer[Cephalopod_N1_i];
	aCEP = em->localTracer[Cephalopod_N2_i];
	CEP = jCEP + aCEP;
	
	jPWN = em->localTracer[Prawn_N1_i];
	aPWN = em->localTracer[Prawn_N2_i];
	PWN = jPWN + aPWN;

	NHs = em->localSed[NH3_i];
	NOs = em->localSed[NO3_i];
	IRR = em->localSed[Light_i];
	DCsed = em->localSed[Carrion_N_i];
	DLsed = em->localSed[Lab_Det_N_i];
	DRsed = em->localSed[Ref_Det_N_i];
	BB = em->localSed[Sed_Bact_N_i];
	BD = em->localSed[Deposit_Feeder_N_i];
	BC = em->localSed[Benthic_Carniv_N_i];
	BO = em->localSed[Meiobenth_N_i];
	MBsed = em->localSed[MicroPB_N_i];
	PLsed = em->localSed[Diatom_N_i];
	PSsed = em->localSed[PicoPhytopl_N_i];
	DFsed = em->localSed[DinoFlag_N_i];

	SG = em->localEpi[Seagrass_N_i];
	MA = em->localEpi[Macroalgae_N_i];
	BFS = em->localEpi[Filter_Shallow_N_i];
	BFF = em->localEpi[Filter_Other_N_i];
	BFD = em->localEpi[Filter_Deep_N_i];
	BG = em->localEpi[Benthic_grazer_N_i];
	BMS = em->localEpi[Macrobenth_Shallow_N_i];
	BML = em->localEpi[Megazoobenthos_N_i];
	BMD = em->localEpi[Macrobenth_Deep_N_i];

	p_SGcover = em->localEpi[Seagrass_Cover_i];
	p_MAcover = em->localEpi[Macroalgae_Cover_i];
	p_MBcover = em->localEpi[MicroPB_Cover_i];
	p_BFScover = em->localEpi[Filter_Shallow_Cover_i];
	p_BFFcover = em->localEpi[Filter_Other_Cover_i];
	p_BFDcover = em->localEpi[Filter_Deep_Cover_i];

    fprintf(llogfp, "em->localSed[NH3_i] = %e\n", em->localSed[NH3_i]);
    fprintf(llogfp, "em->localSed[NO3_i] = %e\n", em->localSed[NO3_i]);
    
	/* run water column bottom cell */
	WaterColumnBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	/* run top sediment cell */
	SedimentBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	if(verbose > 1)
		fprintf(llogfp,"Epibenthic processes running now (it_count = %d)\n", it_count);
	
	initialiseEcologyArrays(bm, epi_id, it_count);
    for(guild = 0; guild < bm->K_num_tot_sp; guild++){
 
        if(FunctGroupArray[guild].isVertebrate == FALSE)
            InitInvertProperties(bm, guild); 
    }
    

	if(bm->debug && ((bm->debug > debug_biom) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->which_check < bm->K_num_vert_sp) && (bm->dayt > bm->checkstart))){
		fprintf(llogfp,"day: %e, box: %d, wclayer %d, ", bm->dayt, bm->current_box, bm->current_layer);
		for(guild=0; guild<bm->K_num_cohorts; guild++){
			fprintf(llogfp, "vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n", 
				guild, VERTinfo[bm->which_check][guild][SN_id], guild, VERTinfo[bm->which_check][guild][RN_id], guild, VERTinfo[bm->which_check][guild][DEN_id]);
		}
	}

/**************************************************************************
Determine detritus availability scaling
***/
	DLscale = min(1,k_refDL/(DL+small));
	DRscale = min(1,k_refDR/(DR+small));
	sDLscale = min(1,k_refsDL/(DLsed+small));
	sDRscale = 1.0;
	sDCscale = 1.0;

/**
Construct PREYinfo vector (for use in Eat()
**/
	PREYinfo[PLinv_id] = PL;
	PREYinfo[MBinv_id] = MBsed;
	PREYinfo[MBwcinv_id] = MB;
	PREYinfo[PSinv_id] = PS;
	PREYinfo[DFinv_id] = DF;
	PREYinfo[ZGinv_id] = ZG;
	PREYinfo[ZLinv_id] = ZL;
	PREYinfo[ZMinv_id] = ZM;
	PREYinfo[ZSinv_id] = ZS;
	PREYinfo[PBinv_id] = PB;
	PREYinfo[CEPinv_id] = CEP;
	PREYinfo[PWNinv_id] = PWN;
	PREYinfo[PBinv_id] = PB;
	PREYinfo[BBinv_id] = BB;
	PREYinfo[BDinv_id] = BD;
	PREYinfo[BCinv_id] = BC;
	PREYinfo[SGinv_id] = SG;
	PREYinfo[MAinv_id] = MA;
	PREYinfo[BFSinv_id] = BFS;
	PREYinfo[BFFinv_id] = BFF;
	PREYinfo[BFDinv_id] = BFD;
	PREYinfo[BGinv_id] = BG;
	PREYinfo[BMSinv_id] = BMS;
	PREYinfo[BMLinv_id] = BML;
	PREYinfo[BMDinv_id] = BMD;
	PREYinfo[DCinv_id] = DC;
	PREYinfo[DLinv_id] = DLscale * DL;
	PREYinfo[DRinv_id] = DRscale * DR;
	PREYinfo[DLsedinv_id] = sDLscale * DLsed;
	PREYinfo[DRsedinv_id] = DRsed;
	PREYinfo[DCsedinv_id] = DCsed;
	
	p_SGcover = em->localEpi[Seagrass_Cover_i];
	p_MAcover = em->localEpi[Macroalgae_Cover_i];
	p_MBcover = em->localEpi[MicroPB_Cover_i];
	p_BFScover = em->localEpi[Filter_Shallow_Cover_i];
	p_BFFcover = em->localEpi[Filter_Other_Cover_i];
	p_BFDcover = em->localEpi[Filter_Deep_Cover_i];

	for(guild=0; guild<availfish_id; guild++){
		if(!(_finite(PREYinfo[guild]))){
			fprintf(llogfp,"%e box%d-%d %s is %e in PREYinfo\n", 
				bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[spPREYid[guild]], PREYinfo[guild]);
		}
	}

/********************** FISHERIES PROCESSES ********************************/
/***
Fishing and induced incidental mortality on invertebrates and benthic primary producers.
This is done first so that animals can steal from the catch (if appropriate). 
Note that pelagic invertebrates and all vertebrate fisheries and bycatch are dealt 
with in WaterColumn(). 
***/
	if(bm->flag_fisheries_on && (it_count == 1)){

		/**
		Pelagic invertebrate fisheries and bycatch
		**/
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
				if(FunctGroupArray[fgIndex].isHarvested == TRUE){
					
					switch(FunctGroupArray[fgIndex].habitat_type){
						case SED:
							updateCatch(bm, llogfp, fgIndex, 0, maxdeep, totaldeep, nz, initialSedBiomass[FunctGroupArray[fgIndex].totNTracers[0]], 
								&dead[fgIndex][adult_id], &em->deadGlobal[fgIndex][adult_id],  1.0, 1.0);
							break;
						case EPIFAUNA:
							updateCatch(bm, llogfp, fgIndex, 0, maxdeep, totaldeep, nz, initialEpiBiomass[FunctGroupArray[fgIndex].totNTracers[0]], 
								&dead[fgIndex][adult_id], &em->deadGlobal[fgIndex][adult_id], smLayerThick, wcLayerThick);
							break;

						case WC:
							//do nothing.
							break;
					}					
				}
			}
		}
    }

/****************************** ECOLOGICAL INDICATORS *******************************/
	if(it_count == 1){
		DivHere = 0;

		/* Local diversity proxy */
		if(bm->SP_prms[SGguild_id][flag_id] && (SG > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[MAguild_id][flag_id] && (MA > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BFSguild_id][flag_id] && (BFS > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BFFguild_id][flag_id] && (BFF > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BFDguild_id][flag_id] && (BFD > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BGguild_id][flag_id] && (BG > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BMSguild_id][flag_id] && (BMS > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BMDguild_id][flag_id] && (BMD > bm->min_pool))
			DivHere ++;
		if(bm->SP_prms[BMLguild_id][flag_id] && (BML > bm->min_pool))
			DivHere ++;

		/* Infauna vs Epifauna ratio - convert infauna to m-2 from m-3 first.
		   Note that MB count as epifauna here as live on sediment surface
		*/
		InfEpiRatio = (BD + BO + BC) * smLayerThick / (MA + SG + BFS + BFF + BFD + BG + BMS + BMD + BML + MB * smLayerThick + small);
	}

/****************************** ECOLOGICAL PROCESSES *********************************/
/**
Determine habitat degradation scalar. For those cases where coastal development
and pollution have degraded the base available habitat for biogenic habitat
constituents such as the macrophytes and filter feeders.
**/
	for(kij=0; kij<bm->K_num_bed_types; kij++){
		if( Box_degradedi[bm->current_box] && bm->flagdegrade && (bm->dayt >= BEDchange[kij][0][start_id]) && (BEDchange[kij][0][start_id] != 0) ){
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

/**
Macrophytobenthos growth.
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN. IRR is now
the light intensity at the sediment water interface.

Macroalgae get nutrients from water column:
**/
	DIN = NO + NH + small;	// Note add small so as notm dividing by zero at any point

	if(!DIN){
		DIN = bm->min_pool;
		fprintf(llogfp,"Time: %e, box: %d, layer: %d had to reset DIN in epibenthic to minpool as was = 0\n",
			bm->dayt, bm->current_box, bm->current_layer);
		warn("Time: %e, box: %d, layer: %d had to reset DIN in epibenthic to minpool as was = 0\n",
			bm->dayt, bm->current_box, bm->current_layer);
	}

/**
Nutrient limitation allows for N limitation and calculate uptake of NO3, NH4.
There is also a maximum biomass, MAmax.

In the case of macroalgae and seagrasses, additional mortality processes
have been represented. The most important component of macroalgae are
filamentous loosely attached or unattached algae. These are not found in
shallow exposed areas in bays, even under conditions of high light and
nutients, because of the effects of wave action and turbulence. To represent
these effects, a mortality term related to bottom stress has been included.
Use global surf_stress as proxy containing errosion rates.
**/
	guild = MAguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	if(flag_sp){

		area_hab = getAreaHab(bm, guild, 0);
		Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, MA, DIN, NH, NO, 0, 0,
			IRR, 1.0, mS_MA * surf_stress, FunctGroupArray[guild].invertProps->max, area_hab);
            
		bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH / wcLayerThick;
		bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO / wcLayerThick;
		bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->mortality / wcLayerThick;

		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->mortality / wcLayerThick;
	
	} 

/**
Seagrass get nutrients from the top sediment layer:
**/
	DINs = NOs + NHs + small; // Note add small so as not dividing by zero at any point
/**
Nutrient limitation allows for N limitation and calculate uptake of NO3, NH4.
Seagrasses are thought to be adversely affected by high nutrient levels,
possibly through the growth of epiphytic algae. This is represented simply
here by including a mortality term proportional to water column DIN.
**/
   
	guild = SGguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	if(flag_sp){
		
		area_hab = getAreaHab(bm, guild, 0);
		Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, SG, DINs, NHs, NOs, 0, 0, 
			IRR, 1.0, mS_SG * DIN, FunctGroupArray[guild].invertProps->max, area_hab);

		bm->NutsLost[sed_id][NH_id] += FunctGroupArray[SGguild_id].invertProps->uptakeNH / (smLayerThick * sporosity);
		bm->NutsLost[sed_id][NO_id] += FunctGroupArray[SGguild_id].invertProps->uptakeNO / (smLayerThick * sporosity);
		bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[SGguild_id].invertProps->mortality / smLayerThick;

		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = -FunctGroupArray[SGguild_id].invertProps->uptakeNH / (smLayerThick * sporosity);
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[SGguild_id].invertProps->mortality / smLayerThick;
					
	} 
/**
All macroalgae and seagrass mortality goes to labile detritus.

Benthic filter-feeder grazing.
The benthic filter feeders feed on large and small phytoplankton, suspended
microphytobenthos, small zooplankton and labile detritus. They are assumed
to have the same clearance rate for all food types, but a lower growth
efficiency on detritus. It follows that:
**/
	guild = PBguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	if(flag_sp){
		PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
		PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);
	} else {
		PB_DL = 0.0;
		PB_DR = 0.0;
	}
	guild = BBguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	if(flag_sp){
		hO_BB = Oxygen(1, O2, 0.0, 0.0, mD_BB);
		BB_DL = BB * Bact_stim * XBB_DL * hO_BB 
			/ (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small);
		BB_DR = BB * Bact_stim * XBB_DR * hO_BB 
			/ (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small);
	} else {
		BB_DL = 0.0;
		BB_DR = 0.0;
	}

	/** Shallow water filter feeders **/
	guild = BFSguild_id;    
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	active_sp = (int)(bm->SP_prms[guild][active_id]);
	predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
	if(flag_sp && active_sp && (current_depth >= Bmaxdepth)){

		area_hab = getAreaHab(bm, guild, 0);

		if(!flagBFlim){
			BFSpopn = max(small, BFS * (1.0 - BFS / (FunctGroupArray[guild].invertProps->max * area_hab + small)));
		} else {
			NumBFS = BFS - FunctGroupArray[guild].invertProps->low * area_hab;
			if( NumBFS > 0.0 ) {
				x_BFS = NumBFS*MichMent(NumBFS, FunctGroupArray[guild].invertProps->sat * area_hab);
				Crwd_Effect = 1.0 - MichMent(x_BFS, FunctGroupArray[guild].invertProps->thresh * area_hab);
			} else
				Crwd_Effect = 1.0;
			BFSpopn = BFS;
		}
		
		hO_BFS = Oxygen(bm->O2case, O2, KO2_BFS, KO2LIM_BFS, mD_BFS);
		Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
			PREYinfo, &avail_BB);
		
		if( predcase_sp == 3 )  
			quit("Invalid predcase for BFS\n");
		else  /* All other feeding regimes */

			Eat(bm, llogfp, predcase_sp, guild, 0, BFSpopn, FunctGroupArray[guild].invertProps->SP_C*hO_BFS*Crwd_Effect, FunctGroupArray[guild].invertProps->mum, 
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
		}

		/** BFS also take up DR, leading to transfer to the bay bed  **/
		BFStransDR  = DR * FunctGroupArray[guild].processProps->CLEAR * k_trans;

		/**
		Natural mortality.- Benthic filter feeders suffer quadratic mortality:
		Production of detritus, release of NH3 - Benthic feeders produce both NH3 and
		labile detritus. There are different fractions for feeding on labile detritus.
		**/

		Invert_Activities(bm, llogfp, guild, BFS, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_BFS) * mO_BFS, 
			FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);


		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
		bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
		bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;
	
		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id] - BFStransDR / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id] + BFStransDR / wcLayerThick;

	} else {
	
		BFStransDR = 0.0;
	}

	/** Other filter feeders **/
	guild = BFFguild_id;    
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	active_sp = (int)(bm->SP_prms[guild][active_id]);
	predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
	if(flag_sp && active_sp && (current_depth <= Bmindepth)){

		area_hab = getAreaHab(bm, guild, 0);

		if(!flagBFlim){
			BFFpopn = max(small, BFF * (1.0 - BFF / (FunctGroupArray[guild].invertProps->max * area_hab + small)));
		} else {
			NumBFF = BFF - FunctGroupArray[guild].invertProps->low * area_hab;
			if( NumBFF > 0.0 ) {
				x_BFF = NumBFF*MichMent(NumBFF, FunctGroupArray[guild].invertProps->sat * area_hab);
				Crwd_Effect = 1.0 - MichMent(x_BFF, FunctGroupArray[guild].invertProps->thresh * area_hab);
			} else
				Crwd_Effect = 1.0;
			BFFpopn = BFF;
		}

		hO_BFF = Oxygen(bm->O2case, O2, KO2_BFF, KO2LIM_BFF, mD_BFF);

		Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
			PREYinfo, &avail_BB);
		
		if( predcase_sp == 3 )  
			quit("Invalid predcase for BFF\n");
		else  /* All other feeding regimes */

			Eat(bm, llogfp, predcase_sp, guild, 0, BFFpopn, FunctGroupArray[guild].invertProps->SP_C*hO_BFF*Crwd_Effect, FunctGroupArray[guild].invertProps->mum, 
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
		}

		/** BFF also take up DR, leading to transfer to the sediment bed  **/
		BFFtransDR  = DR * FunctGroupArray[guild].processProps->CLEAR;

		Invert_Activities(bm, llogfp, guild, BFF, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_BFF) * mO_BFF, 
			FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
		bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
		bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;
	
		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id] - BFFtransDR / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id] + BFFtransDR / wcLayerThick;
	

	} else {
		BFFtransDR = 0.0;
	}	

	/** Deep water filter feeders **/
	guild = BFDguild_id;    
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	active_sp = (int)(bm->SP_prms[guild][active_id]);
	predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
	if(flag_sp && active_sp && (current_depth <= Bmindepth)){

		area_hab = getAreaHab(bm, guild, 0);

		if(!flagBFlim){
			BFDpopn = max(small, BFD * (1.0 - BFD / (FunctGroupArray[guild].invertProps->max * area_hab + small)));
		} else {
			NumBFD = BFD - FunctGroupArray[guild].invertProps->low * area_hab;
			if( NumBFD > 0.0 ) {
				x_BFD = NumBFD*MichMent(NumBFD, FunctGroupArray[guild].invertProps->sat * area_hab);
				Crwd_Effect = 1.0 - MichMent(x_BFD, FunctGroupArray[guild].invertProps->thresh * area_hab);
			} else
				Crwd_Effect = 1.0;
			BFDpopn = BFD;
		}

		hO_BFD = Oxygen(bm->O2case, O2, KO2_BFD, KO2LIM_BFD, mD_BFD);

		Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
			PREYinfo, &avail_BB);
		
		if( predcase_sp == 3 )  
			quit("Invalid predcase for BFD\n");
		else  /* All other feeding regimes */
			Eat(bm, llogfp, predcase_sp, guild, 0, BFDpopn, FunctGroupArray[guild].invertProps->SP_C*hO_BFD*Crwd_Effect, FunctGroupArray[guild].invertProps->mum, 
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
		}

		/** BFD also take up DR, leading to transfer to the sediment bed  **/
		BFDtransDR  = DR * FunctGroupArray[guild].processProps->CLEAR;

		Invert_Activities(bm, llogfp, guild, BFD, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_BFD) * mO_BFD,
			FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
		bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
		bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;
	
		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id] - BFDtransDR / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id] + BFDtransDR / wcLayerThick;

	} else {
		BFDtransDR = 0.0;
	}	

	if( it_count == 1){
		
		/** Megazoobenthos **/
		guild = BMLguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp && (current_depth >= Bmaxdepth)){   
			hO_BML = Oxygen(bm->O2case, O2, KO2_BML, KO2LIM_BML, mD_BML);

			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);

			if( predcase_sp == 3 )  
				quit("Invalid predcase for BML\n");
			else { /* All other feeding regimes */
				Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
				PREYinfo[availfish_id] = avail_fishfood;

				Eat(bm, llogfp, predcase_sp, guild, 0, BML, FunctGroupArray[guild].invertProps->SP_C*hO_BML, FunctGroupArray[guild].invertProps->mum, 
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], 0.0,  bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

				BMLgrazeFISH = GRAZEinfo[availfish_id];
				Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].invertProps->sn, avail_fishfood, BMLgrazeFISH, VERTinfo, llogfp);
			}

			for(sp=0; sp<nprey_id; sp++){
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
			}

			Invert_Activities(bm, llogfp, guild, BML, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BML) * mO_BML,
				FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id];
		
		} 

		/** Shallow water macrozoobenthos **/
		guild = BMSguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp && (current_depth >= Bmaxdepth)){   
			hO_BMS = Oxygen(bm->O2case, O2, KO2_BMS, KO2LIM_BMS, mD_BMS);
			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);
		
			if( predcase_sp == 3 )  
				quit("Invalid predcase for BMS\n");
			else  { /* All other feeding regimes */
				Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
				PREYinfo[availfish_id] = avail_fishfood;

				Eat(bm, llogfp, predcase_sp, guild, 0, BMS, FunctGroupArray[guild].invertProps->SP_C*hO_BMS, FunctGroupArray[guild].invertProps->mum, 
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

				BMSgrazeFISH = GRAZEinfo[availfish_id];
				Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].invertProps->sn, avail_fishfood, BMSgrazeFISH, VERTinfo, llogfp);

			}
			
			for(sp=0; sp<nprey_id; sp++){
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
			}

			Invert_Activities(bm, llogfp, guild, BMS, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BMS) * mO_BMS,
				FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id];

		} 

		/** Deep water macrozoobenthos **/
		guild = BMDguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp && (current_depth <= Bmindepth)){
			hO_BMD = Oxygen(bm->O2case, O2, KO2_BMD, KO2LIM_BMD, mD_BMD);

			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);

			if( predcase_sp == 3 )  
				quit("Invalid predcase for BMD\n");
			else {  /* All other feeding regimes */
				Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
				PREYinfo[availfish_id] = avail_fishfood;


				Eat(bm, llogfp, predcase_sp, guild, 0, BMD, FunctGroupArray[guild].invertProps->SP_C*hO_BMD, FunctGroupArray[guild].invertProps->mum, 
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

				BMDgrazeFISH = GRAZEinfo[availfish_id];
				Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].invertProps->sn, avail_fishfood, BMDgrazeFISH, VERTinfo, llogfp);
			}

			for(sp=0; sp<nprey_id; sp++){
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
			}

			BMDgrazeDCsed = GRAZEinfo[DCsedinv_id];
			FunctGroupArray[guild].processProps->GrazeLive += BMDgrazeDCsed;
			
			Invert_Activities(bm, llogfp, guild, BMD, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BMD) * mO_BMD,
				FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo,  FunctGroupArray[guild].invertProps->KDEP);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id];

		} 

		/** Benthic herbivorous grazers **/
		guild = BGguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp){		
			if( flagBGlim )
				BGpopn = max(small, BG * (1.0 - BG / FunctGroupArray[guild].invertProps->max));
			else
				BGpopn = BG;

			hO_BG = Oxygen(bm->O2case, O2, KO2_BG, KO2LIM_BG, mD_BG);

			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);

			/* BG can access PS and PL in the sediiment */
			Avail(0, PSsed, FunctGroupArray[guild].invertProps->KDEP, &avail_PS);
			Avail(0, DFsed, FunctGroupArray[guild].invertProps->KDEP, &avail_DF);
			Avail(0, PLsed, FunctGroupArray[guild].invertProps->KDEP, &avail_PL);

			/* Depth correct */
			if(FunctGroupArray[guild].invertProps->KDEP < O2depth){
				depth_scalar = (O2depth - FunctGroupArray[guild].invertProps->KDEP)/(O2depth + small);
				avail_PL = avail_PL * depth_scalar;
				avail_PS = avail_PS * depth_scalar;
				avail_DF = avail_DF * depth_scalar;
			}
		
			/* Update prey availability */
			PREYinfo[PSinv_id] = avail_PS;
			PREYinfo[DFinv_id] = avail_DF;
			PREYinfo[PLinv_id] = avail_PL;
	
			if( predcase_sp == 3 )  
				quit("Invalid predcase for BG\n");
			else  /* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
			the total population size that benthic deposit feeders can grow to, as they are
			restricted to the oxygenated zone and so have a limited habitat  */
				Eat(bm, llogfp, predcase_sp, guild, 0, BGpopn, FunctGroupArray[guild].invertProps->SP_C*hO_BG, FunctGroupArray[guild].invertProps->mum, 
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, 0.0, bm->SP_prms[guild][E1_id],  bm->SP_prms[guild][E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

			for(sp=0; sp<nprey_id; sp++){
				if(sp != PSinv_id && sp != DFinv_id && sp != PLinv_id){
					bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
					bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
				}
			}
		
			BGgrazePSsed = GRAZEinfo[PSinv_id];
			BGgrazeDFsed = GRAZEinfo[DFinv_id];
			BGgrazePLsed = GRAZEinfo[PLinv_id];
			FunctGroupArray[guild].processProps->GrazeLive += BGgrazePSsed + BGgrazeDFsed + BGgrazePLsed;
			
			Invert_Activities(bm, llogfp, guild, BG, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BG) * mO_BG,
				FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRsedinv_id];

		} else {
			BGgrazePSsed = 0.0;
			BGgrazeDFsed = 0.0;
			BGgrazePLsed = 0.0;
		}

		BGgrazePSsedGlobal = BGgrazePSsed;
		BGgrazeDFsedGlobal = BGgrazeDFsed;
		BGgrazePLsedGlobal = BGgrazePLsed;	

		/* Reset to planktonic groups */
		PREYinfo[PLinv_id] = PL;
		PREYinfo[PSinv_id] = PS;
		PREYinfo[DFinv_id] = DF;

/* Bioturbation effects of feeding*/
		Turbatn_contribs = Turbatn_contribs + KTUR_BMS * FunctGroupArray[BMSguild_id].invertProps->grazing + 
        KTUR_BMD * FunctGroupArray[BMDguild_id].invertProps->grazing
			+ KTUR_BML * FunctGroupArray[BMLguild_id].invertProps->grazing
            + KTUR_BG *FunctGroupArray[BGguild_id].invertProps->grazing;

/**
Cephalopods (squid)
**/
		guild = CEPguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
		sp_feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]); 
		seperate_sp = (int)(bm->SP_prms[guild][flagseperate_id]);
		spawnchrt = 0;
		spawnguild = CEPspawn_id;
		sp_spawn_now = (int)(bm->SP_prms[guild][spawn_now_id]);

		if((flag_sp || flagjuv_sp) && active_sp){
			if( predcase_sp == 3 )  
				quit("Invalid predcase for CEP\n");
			else { /* All other feeding regimes */

				/* Juvenile squid */
				if(flagjuv_sp){
					guild = jCEPguild_id;
					CEP_mat_pcnt = 0.0;

					Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 0, jCEP, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum, bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
						FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
						CEP_mat_pcnt, PREYinfo, GRAZEinfo);

					jCEPgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].invertProps->sn, avail_fishfood, jCEPgrazeFISH, VERTinfo, llogfp);

					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
						bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
					}

					Invert_Activities(bm, llogfp, guild, jCEP, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, 0, 0,
						p_PBwc, 0, 0,  
						FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo,  wcLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;
					
					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
					bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRinv_id];
                }
				

				/* Adult squid */
				if(flag_sp){
					guild = CEPguild_id;
					if(sp_spawn_now)
						CEP_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
					else
						CEP_mat_pcnt = 0.0;

					Avail_Fish(bm, llogfp, guild, 1, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 1, aCEP, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
						FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
						CEP_mat_pcnt, PREYinfo, GRAZEinfo);

					aCEPgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 1, FunctGroupArray[guild].invertProps->sn, avail_fishfood, aCEPgrazeFISH, VERTinfo, llogfp);

					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
						bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
					}

					Invert_Activities(bm, llogfp, guild, aCEP, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, 0, 0,
						p_PBwc, 0, 0, 
						FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, wcLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;
					
					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
					bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRinv_id];

				} 

				CEPgrazeTot = FunctGroupArray[jCEPguild_id].invertProps->grazing + FunctGroupArray[CEPguild_id].invertProps->grazing;
			}
		} else {

			CEPgrazeTot = 0.0;
		}

/**
Prawns
**/
		guild = PWNguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
		sp_feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]); 
		seperate_sp = (int)(bm->SP_prms[guild][flagseperate_id]);
		spawnchrt = 0;
		spawnguild = PWNspawn_id;
		sp_spawn_now = (int)(bm->SP_prms[guild][spawn_now_id]);

		if((flag_sp || flagjuv_sp) && active_sp){
			if( predcase_sp == 3 )  
				quit("Invalid predcase for PWN\n");
			else { /* All other feeding regimes */


				Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0, 
					PREYinfo, &avail_BB);
				
				/* Juvenile prawns */
				if(flagjuv_sp){
					guild = jPWNguild_id;
					PWN_mat_pcnt = 0.0;
					
					Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 0, jPWN, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum, bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
						FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], 0.0, 0.0, 0.0, FunctGroupArray[guild].invertProps->KDEP, sp_feed_while_spawn, sp_spawn_now, 
						PWN_mat_pcnt, PREYinfo, GRAZEinfo);

					jPWNgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].invertProps->sn, avail_fishfood, jPWNgrazeFISH, VERTinfo, llogfp);

					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
						bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
					}
	
					Invert_Activities(bm, llogfp, guild, jPWN, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
						p_PBben, avail_BB * p_BBben, 0, 
						FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
						PREYinfo, GRAZEinfo, smLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProdGlobal[epi_id][wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProdGlobal[epi_id][wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProdGlobal[epi_id][wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
					bm->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = - GRAZEinfo[DLsedinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = - GRAZEinfo[DRsedinv_id];

				}

				/* Adult prawns */
				if(flag_sp){
					guild = PWNguild_id;
					if(sp_spawn_now)
						PWN_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
					else
						PWN_mat_pcnt = 0.0;
					
					Avail_Fish(bm, llogfp, guild, 1, FunctGroupArray[guild].invertProps->sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 1, aPWN, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum, bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
						FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
						PWN_mat_pcnt, PREYinfo, GRAZEinfo);

					aPWNgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 1, FunctGroupArray[guild].invertProps->sn, avail_fishfood, aPWNgrazeFISH, VERTinfo, llogfp);
					
					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
						bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
					}

					Invert_Activities(bm, llogfp, guild, aPWN, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], PB_DL, PB_DR, BB_DL, BB_DR,
						p_PBben, avail_BB * p_BBben, 0,
						FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
						PREYinfo, GRAZEinfo,  smLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProdGlobal[epi_id][wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->prodnDL;
					bm->DetritusProdGlobal[epi_id][wc_id][DRdet_id] += FunctGroupArray[guild].invertProps->prodnDR;
					bm->NutsProdGlobal[epi_id][wc_id][NH_id] += FunctGroupArray[guild].invertProps->releaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
					bm->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = - GRAZEinfo[DLsedinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = - GRAZEinfo[DRsedinv_id];

				} 

				PWNgrazeTot = FunctGroupArray[jPWNguild_id].invertProps->grazing + FunctGroupArray[PWNguild_id].invertProps->grazing;
		
			}		
		
		} else {
			PWNgrazeTot = 0.0;
		}

/** Vertebrates	**
Pelagic fish which access the bottom layers where they can - as in epibenthic model
then know already that bm->current_layer == 0 (by definition) so no test required

All vertbrate activities now handled via Do_Vertebrate_Living() which loops over the
cohorts calling Vertebrate_Activities()
**/
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			
			Do_Vertebrate_Living(bm, llogfp, guild, epi_id, PB_DL, PB_DR, 
						  BB_DL, BB_DR, sDLscale, sDRscale, sDCscale, 
						  BO, BD, BC, MBsed, DLsed, DRsed, DCsed, 
						  TotVERT, PREYinfo, GRAZEinfo, VERTinfo, VERTgrazeLive, 
						  VERTgrow, VERTdead);
		}	
	}
		
/*******************************************************************************************
Reconcile global consumption for adaptive timestep
*/
	if(it_count != 1){
		for(guild=0; guild<nprey_id; guild++){
			bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[epi_id][guild];
		}
		for(guild=0; guild<K_num_global_nonliving; guild++){
			for(kij=0; kij<epi_id; kij++){
				bm->NutsProd[kij][guild] += bm->NutsProdGlobal[epi_id][kij][guild];
				bm->NutsLost[kij][guild] += bm->NutsLostGlobal[epi_id][kij][guild];
				bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[epi_id][kij][guild];
				bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[epi_id][kij][guild];
			}
		}
	}

/***********************************************************************************
Equations for rate of change of tracers:

Large Phytoplankton in the water column
**/
	em->tracerFlux[Diatom_N_i] += - bm->INVERT_PREYeaten[PLinv_id];
	em->tracerFlux[Diatom_S_i] += - bm->INVERT_PREYeaten[PLinv_id] * X_SiN;

	bm->DebugFluxInfo[PLguild_id][loss_id] = bm->INVERT_PREYeaten[PLinv_id];

/**
Large Phytoplankton in the sediment
**/
	em->sedFlux[Diatom_N_i] += - BGgrazePLsedGlobal;
	em->sedFlux[Diatom_S_i] += - BGgrazePLsedGlobal * X_SiN;

	bm->DebugFluxInfo[PLguild_id][loss_id] += BGgrazePLsedGlobal;

/**	
Small phytoplankton in the water column
**/
	em->tracerFlux[PicoPhytopl_N_i] += - bm->INVERT_PREYeaten[PSinv_id];

	bm->DebugFluxInfo[PSguild_id][loss_id] = bm->INVERT_PREYeaten[PSinv_id];

/**	
Small phytoplankton in the sediment
**/
	em->sedFlux[PicoPhytopl_N_i] += - BGgrazePSsedGlobal;	

	bm->DebugFluxInfo[PSguild_id][loss_id] += BGgrazePSsedGlobal;

/**	
Dinoflagellates in the water column
**/
	em->tracerFlux[DinoFlag_N_i] += - bm->INVERT_PREYeaten[DFinv_id];

	bm->DebugFluxInfo[DFguild_id][loss_id] = bm->INVERT_PREYeaten[DFinv_id];

/**	
Dinoflagellates in the sediment
**/
	em->sedFlux[DinoFlag_N_i] += - BGgrazeDFsedGlobal;	

	bm->DebugFluxInfo[DFguild_id][loss_id] += BGgrazeDFsedGlobal;

/**
Microphtyobenthos in the water column
**/

	em->tracerFlux[MicroPB_N_i] += - bm->INVERT_PREYeaten[MBwcinv_id];
	em->tracerFlux[MicroPB_S_i] += - bm->INVERT_PREYeaten[MBwcinv_id] * X_SiN;

	bm->DebugFluxInfo[MBguild_id][loss_id] = bm->INVERT_PREYeaten[MBwcinv_id];

/**
Small zooplankton in the water column
**/

	em->tracerFlux[MicroZoo_N_i] += - bm->INVERT_PREYeaten[ZSinv_id];

	bm->DebugFluxInfo[ZSguild_id][loss_id] = bm->INVERT_PREYeaten[ZSinv_id];

/**
Mesozooplankton in the water column
**/

	em->tracerFlux[Zoo_N_i] += - bm->INVERT_PREYeaten[ZMinv_id];

	bm->DebugFluxInfo[ZMguild_id][loss_id] = bm->INVERT_PREYeaten[ZMinv_id];

/**
Pelagic attached bacteria in the water column
**/
	em->tracerFlux[Pelag_Bact_N_i] += - bm->INVERT_PREYeaten[PBinv_id];

	bm->DebugFluxInfo[PBguild_id][loss_id] = bm->INVERT_PREYeaten[PBinv_id];

/**
Macroalgae 
**/

	em->epiFlux[Macroalgae_N_i] = FunctGroupArray[MAguild_id].invertProps->growth - FunctGroupArray[MAguild_id].invertProps->mortality -  em->deadGlobal[MAguild_id][adult_id]
		- bm->INVERT_PREYeaten[MAinv_id];
        

	bm->DebugFluxInfo[MAguild_id][gain_id] = FunctGroupArray[MAguild_id].invertProps->growth;
	bm->DebugFluxInfo[MAguild_id][loss_id] = FunctGroupArray[MAguild_id].invertProps->mortality + em->deadGlobal[MAguild_id][adult_id] + bm->INVERT_PREYeaten[MAinv_id];

/**
Seagrass
**/
	em->epiFlux[Seagrass_N_i] = FunctGroupArray[SGguild_id].invertProps->growth - FunctGroupArray[SGguild_id].invertProps->mortality - em->deadGlobal[SGguild_id][adult_id]
		- bm->INVERT_PREYeaten[SGinv_id];
        
	bm->DebugFluxInfo[SGguild_id][gain_id] = FunctGroupArray[SGguild_id].invertProps->growth;
	bm->DebugFluxInfo[SGguild_id][loss_id] = FunctGroupArray[SGguild_id].invertProps->mortality + em->deadGlobal[SGguild_id][adult_id] + bm->INVERT_PREYeaten[SGinv_id];

/**
Microphytobenthos in the sediment
**/
	em->sedFlux[MicroPB_N_i] += - dead[MBguild_id][adult_id] - bm->INVERT_PREYeaten[MBinv_id];
	em->sedFlux[MicroPB_S_i] += - dead[MBguild_id][adult_id] - bm->INVERT_PREYeaten[MBinv_id] * X_SiN;

	bm->DebugFluxInfo[MBguild_id][loss_id] = dead[MBguild_id][adult_id] + bm->INVERT_PREYeaten[MBinv_id];

/**
Bacteria in the sediment
**/
	em->sedFlux[Sed_Bact_N_i] += - bm->INVERT_PREYeaten[BBinv_id];

	bm->DebugFluxInfo[BBguild_id][loss_id] = bm->INVERT_PREYeaten[BBinv_id];

/**
Shallow benthic filter feeders
**/

	em->epiFlux[Filter_Shallow_N_i] = FunctGroupArray[BFSguild_id].invertProps->growth - FunctGroupArray[BFSguild_id].invertProps->mortality - em->deadGlobal[BFSguild_id][adult_id] 
		- bm->INVERT_PREYeaten[BFSinv_id];

	bm->DebugFluxInfo[BFSguild_id][gain_id] = FunctGroupArray[BFSguild_id].invertProps->growth;
	bm->DebugFluxInfo[BFSguild_id][loss_id] = FunctGroupArray[BFSguild_id].invertProps->mortality + em->deadGlobal[BFSguild_id][adult_id] + bm->INVERT_PREYeaten[BFSinv_id];

/**
Other benthic filter feeders
**/
	em->epiFlux[Filter_Other_N_i] = FunctGroupArray[BFFguild_id].invertProps->growth - FunctGroupArray[BFFguild_id].invertProps->mortality - em->deadGlobal[BFFguild_id][adult_id]
		- bm->INVERT_PREYeaten[BFFinv_id];


	bm->DebugFluxInfo[BFFguild_id][gain_id] = FunctGroupArray[BFFguild_id].invertProps->growth;
	bm->DebugFluxInfo[BFFguild_id][loss_id] = FunctGroupArray[BFFguild_id].invertProps->mortality + em->deadGlobal[BFFguild_id][adult_id] + bm->INVERT_PREYeaten[BFFinv_id];

/**
Deep benthic filter feeders
**/
	em->epiFlux[Filter_Deep_N_i] = FunctGroupArray[BFDguild_id].invertProps->growth - FunctGroupArray[BFDguild_id].invertProps->mortality - em->deadGlobal[BFDguild_id][adult_id]
		- bm->INVERT_PREYeaten[BFDinv_id];


	bm->DebugFluxInfo[BFDguild_id][gain_id] = FunctGroupArray[BFDguild_id].invertProps->growth;
	bm->DebugFluxInfo[BFDguild_id][loss_id] = FunctGroupArray[BFDguild_id].invertProps->mortality + em->deadGlobal[BFDguild_id][adult_id] + bm->INVERT_PREYeaten[BFDinv_id];

/**
Ammonium in water column
**/
	em->tracerFlux[NH3_i] += bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];

	bm->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostNH_id] = em->tracerFlux[NH3_i];

	bm->DebugFluxInfo[NHwcguild_id][gain_id] = bm->NutsProd[wc_id][NH_id];
	bm->DebugFluxInfo[NHwcguild_id][loss_id] = bm->NutsLost[wc_id][NH_id];

/**
Ammonium in sediment
**/
	em->sedFlux[NH3_i] += bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];
    
	bm->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostNHsed_id] = em->sedFlux[NH3_i];

	bm->DebugFluxInfo[NHsedguild_id][gain_id] = bm->NutsProd[sed_id][NH_id];
	bm->DebugFluxInfo[NHsedguild_id][loss_id] = bm->NutsLost[sed_id][NH_id];

/**
Nitrate in water column
**/
	em->tracerFlux[NO3_i] += - bm->NutsLost[wc_id][NO_id];
	bm->DebugFluxInfo[NOwcguild_id][loss_id] = bm->NutsLost[wc_id][NO_id];

/**
Nitrate in sediment
**/
	em->sedFlux[NO3_i] += - bm->NutsLost[sed_id][NO_id];					
	bm->DebugFluxInfo[NOsedguild_id][loss_id] = bm->NutsLost[sed_id][NO_id];
	
/**
Micronutrient in water column - dependent on N flux minus takeup due to primary production
**/
	if(bm->flagmicro){
		em->tracerFlux[MicroNut_i] += bm->NutsProd[wc_id][NH_id] * X_FeN - bm->NutsLost[wc_id][Fe_id];

		bm->DebugFluxInfo[Fewcguild_id][gain_id] = bm->NutsProd[wc_id][NH_id] * X_FeN;
		bm->DebugFluxInfo[Fewcguild_id][loss_id] = bm->NutsLost[wc_id][Fe_id];
	
/**
Micronutrient in sediment - dependent on N flux minus takeup due to primary production
**/
		em->sedFlux[MicroNut_i] += bm->NutsProd[sed_id][NH_id] * X_FeN - bm->NutsLost[sed_id][Fe_id];

		bm->DebugFluxInfo[Fesedguild_id][gain_id] = bm->NutsProd[sed_id][NH_id] * X_FeN;
		bm->DebugFluxInfo[Fesedguild_id][loss_id] = bm->NutsLost[sed_id][Fe_id];
	} else {
		bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
		bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
		bm->DebugFluxInfo[Fesedguild_id][gain_id] = 0.0;
		bm->DebugFluxInfo[Fesedguild_id][loss_id] = 0.0;
	}
/**
Labile detritus in the water column
**/

	em->tracerFlux[Lab_Det_N_i] += bm->DetritusProd[wc_id][DLdet_id] 
		- bm->DetritusLost[wc_id][DLdet_id];

	bm->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDL_id] = em->tracerFlux[Lab_Det_N_i];

	bm->DebugFluxInfo[DLguild_id][gain_id] = bm->DetritusProd[wc_id][DLdet_id];
	bm->DebugFluxInfo[DLguild_id][loss_id] = bm->DetritusLost[wc_id][DLdet_id];

/**
Labile detritus in sediment. 
**/
	em->sedFlux[Lab_Det_N_i] += bm->DetritusProd[sed_id][DLdet_id] 
		- bm->DetritusLost[sed_id][DLdet_id];

	bm->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDLsed_id] = em->sedFlux[Lab_Det_N_i];

	bm->DebugFluxInfo[DLsedguild_id][gain_id] = bm->DetritusProd[sed_id][DLdet_id];
	bm->DebugFluxInfo[DLsedguild_id][loss_id] = bm->DetritusLost[sed_id][DLdet_id];

/**
Refractory Detritus in the water column
**/
	em->tracerFlux[Ref_Det_N_i] += bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[wc_id][DRdet_id]
		- (BFFtransDR + BFStransDR + BFDtransDR) / wcLayerThick;

	bm->DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDR_id] = - (BFFtransDR + BFStransDR + BFDtransDR) / wcLayerThick;
	bm->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDR_id] = em->tracerFlux[Ref_Det_N_i];

	bm->DebugFluxInfo[DRguild_id][gain_id] = bm->DetritusProd[wc_id][DRdet_id];
	bm->DebugFluxInfo[DRguild_id][loss_id] = bm->DetritusLost[wc_id][DRdet_id] 
		+ (BFFtransDR + BFStransDR + BFDtransDR) / wcLayerThick;

/**
Refractory Detritus in the sediment. Material from discarded benthic invertebrate and primary 
producer bycatch is deposited in refractory detritus as little available biomass involved.
**/
	em->sedFlux[Ref_Det_N_i] += (BFFtransDR + BFStransDR + BFDtransDR) / smLayerThick
		+ bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[sed_id][DRdet_id];

	bm->DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDRsed_id] = (BFFtransDR + BFStransDR + BFDtransDR) / smLayerThick;
	bm->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDRsed_id] = em->sedFlux[Ref_Det_N_i];

	bm->DebugFluxInfo[DRsedguild_id][gain_id] = bm->DetritusProd[sed_id][DRdet_id]
		+ (BFFtransDR + BFStransDR + BFDtransDR) / smLayerThick;
	bm->DebugFluxInfo[DRsedguild_id][loss_id] = bm->DetritusLost[sed_id][DRdet_id];

/*	if(bm->current_box == bm->checkbox){
		fprintf(llogfp," DetritusProdDR: %e, BFFtransDR: %e, BFStransDR: %e, BFDtransDR: %e, smLayerThick: %e\n",
			bm->DetritusProd[sed_id][DRdet_id], BFFtransDR, BFStransDR, BFDtransDR, smLayerThick);
	}
*/
/**
Oxygen in water column
*/
	em->tracerFlux[Oxygen_i] += - X_ON * (em->tracerFlux[NH3_i] + em->tracerFlux[NO3_i]);

	bm->DebugFluxInfo[O2guild_id][loss_id] = X_ON * (em->tracerFlux[NH3_i] + em->tracerFlux[NO3_i]);

/**
Oxygen in sediment - added here not in PPBIM
**/
	em->sedFlux[Oxygen_i] += - X_ON * ( em->sedFlux[NH3_i] + em->sedFlux[NO3_i] );

	bm->DebugFluxInfo[O2sedguild_id][loss_id] = X_ON * (em->sedFlux[NH3_i] + em->sedFlux[NO3_i]);

/**
Detrital Si in Sediment
**/
	em->sedFlux[Det_Si_i] += (bm->INVERT_PREYeaten[PLinv_id] + bm->INVERT_PREYeaten[MBinv_id] 
		+ bm->INVERT_PREYeaten[MBwcinv_id] + dead[MBguild_id][adult_id]) * X_SiN;

	bm->DebugFluxInfo[DSisedguild_id][gain_id] = (bm->INVERT_PREYeaten[PLinv_id] + bm->INVERT_PREYeaten[MBinv_id] 
		+ bm->INVERT_PREYeaten[MBwcinv_id] + dead[MBguild_id][adult_id]) * X_SiN;

	if( it_count == 1){
/**
Carrion in the water column (settling from above usually)
**/
		em->tracerFlux[Carrion_N_i] += - bm->INVERT_PREYeaten[DCinv_id] 
			+ bm->DetritusProd[wc_id][DCdet_id] - bm->DetritusLost[wc_id][DCdet_id];

		bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
		bm->DebugFluxInfo[DCguild_id][loss_id] = bm->DetritusLost[wc_id][DCdet_id] 
			+ bm->INVERT_PREYeaten[DCinv_id];

/**
Carrion in the sediments carcasses of discarded vertebrate and cephalopod bycatch is 
deposited here as sink quickly.
**/
		em->sedFlux[Carrion_N_i] += - bm->INVERT_PREYeaten[DCsedinv_id]
			+ bm->DetritusProd[sed_id][DCdet_id] - bm->DetritusLost[sed_id][DCdet_id];;

		bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[sed_id][DCdet_id];
		bm->DebugFluxInfo[DCguild_id][loss_id] = bm->DetritusLost[sed_id][DCdet_id] 
			+ bm->INVERT_PREYeaten[DCsedinv_id];

/**
Large carnivorous zooplankton in the water column
**/
		em->tracerFlux[Carniv_Zoo_N_i] += - bm->INVERT_PREYeaten[ZLinv_id];

		bm->DebugFluxInfo[ZLguild_id][loss_id] = bm->INVERT_PREYeaten[ZLinv_id]; 

/**
Gelatinous zooplankton in the water column
**/

		em->tracerFlux[Gelat_Zoo_N_i] += - bm->INVERT_PREYeaten[ZGinv_id];

		bm->DebugFluxInfo[ZGguild_id][loss_id] = bm->INVERT_PREYeaten[ZGinv_id];

/**
Cephalopods
**/	
		flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
		flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
		
		if(flagjuv_sp && !flag_sp){
			jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id];
			aCEPgraze_eaten = 0;
		} else if(flag_sp && !flagjuv_sp){
			aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id];
			jCEPgraze_eaten = 0;
		} else {
			jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * jCEP / (jCEP + aCEP + small);
			aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * aCEP / (jCEP + aCEP + small);
		}

		em->tracerFlux[Cephalopod_N1_i] += FunctGroupArray[jCEPguild_id].invertProps->growth -  FunctGroupArray[jCEPguild_id].invertProps->mortality - jCEPgraze_eaten;
		em->tracerFlux[Cephalopod_N2_i] += FunctGroupArray[CEPguild_id].invertProps->growth -  FunctGroupArray[CEPguild_id].invertProps->mortality - aCEPgraze_eaten;

		bm->DebugFluxInfo[jCEPguild_id][gain_id] = FunctGroupArray[jCEPguild_id].invertProps->growth;
		bm->DebugFluxInfo[jCEPguild_id][loss_id] = FunctGroupArray[jCEPguild_id].invertProps->mortality + jCEPgraze_eaten;

		bm->DebugFluxInfo[CEPguild_id][gain_id] = FunctGroupArray[CEPguild_id].invertProps->growth;
		bm->DebugFluxInfo[CEPguild_id][loss_id] =  FunctGroupArray[CEPguild_id].invertProps->mortality + aCEPgraze_eaten;


/**
Prawns
**/	
		flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
		flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
		
		if(flagjuv_sp && !flag_sp){
			jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id];
			aPWNgraze_eaten = 0;
		} else if(flag_sp && !flagjuv_sp){
			aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id];
			jPWNgraze_eaten = 0;
		} else {
			jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * jPWN / (jPWN + aPWN + small);
			aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * aPWN / (jPWN + aPWN + small);
		}
		
		em->tracerFlux[Prawn_N1_i] += FunctGroupArray[jPWNguild_id].invertProps->growth - FunctGroupArray[jPWNguild_id].invertProps->mortality - jPWNgraze_eaten;
		em->tracerFlux[Prawn_N2_i] += FunctGroupArray[PWNguild_id].invertProps->growth - FunctGroupArray[PWNguild_id].invertProps->mortality - aPWNgraze_eaten;

		bm->DebugFluxInfo[jPWNguild_id][gain_id] = FunctGroupArray[jPWNguild_id].invertProps->growth;
		bm->DebugFluxInfo[jPWNguild_id][loss_id] = FunctGroupArray[jPWNguild_id].invertProps->mortality + jPWNgraze_eaten;

		bm->DebugFluxInfo[PWNguild_id][gain_id] = FunctGroupArray[PWNguild_id].invertProps->growth;
		bm->DebugFluxInfo[PWNguild_id][loss_id] = FunctGroupArray[PWNguild_id].invertProps->mortality + aPWNgraze_eaten;

/**
Benthic grazers (epifauna)
**/

		em->epiFlux[Benthic_grazer_N_i] = FunctGroupArray[BGguild_id].invertProps->growth - FunctGroupArray[BGguild_id].invertProps->mortality - dead[BGguild_id][adult_id] - bm->INVERT_PREYeaten[BGinv_id];

		bm->DebugFluxInfo[BGguild_id][gain_id] = FunctGroupArray[BGguild_id].invertProps->growth;
		bm->DebugFluxInfo[BGguild_id][loss_id] = FunctGroupArray[BGguild_id].invertProps->mortality + dead[BGguild_id][adult_id] + bm->INVERT_PREYeaten[BGinv_id];

/**
Megazoobenthos (epifaunal carnivores)
**/

		em->epiFlux[Megazoobenthos_N_i] = FunctGroupArray[BMLguild_id].invertProps->growth - FunctGroupArray[BMLguild_id].invertProps->mortality - dead[BMLguild_id][adult_id]
			- bm->INVERT_PREYeaten[BMLinv_id];

		bm->DebugFluxInfo[BMLguild_id][gain_id] = FunctGroupArray[BMLguild_id].invertProps->growth;
		bm->DebugFluxInfo[BMLguild_id][loss_id] = FunctGroupArray[BMLguild_id].invertProps->mortality + dead[BMLguild_id][adult_id] + bm->INVERT_PREYeaten[BMLinv_id];

/**
Shallow macrozoobenthos (epifaunal carnivores)
**/
		em->epiFlux[Macrobenth_Shallow_N_i] = FunctGroupArray[BMSguild_id].invertProps->growth - FunctGroupArray[BMSguild_id].invertProps->mortality - dead[BMSguild_id][adult_id]
			- bm->INVERT_PREYeaten[BMSinv_id];

		bm->DebugFluxInfo[BMSguild_id][gain_id] = FunctGroupArray[BMSguild_id].invertProps->growth;
		bm->DebugFluxInfo[BMSguild_id][loss_id] = FunctGroupArray[BMSguild_id].invertProps->mortality + dead[BMSguild_id][adult_id] + bm->INVERT_PREYeaten[BMSinv_id];

/**
Deep macrozoobenthos (epifaunal carnivores)
**/
		em->epiFlux[Macrobenth_Deep_N_i] = FunctGroupArray[BMDguild_id].invertProps->growth - FunctGroupArray[BMDguild_id].invertProps->mortality - dead[BMDguild_id][adult_id]
			- bm->INVERT_PREYeaten[BMDinv_id];   

		bm->DebugFluxInfo[BMDguild_id][gain_id] = FunctGroupArray[BMDguild_id].invertProps->growth;
		bm->DebugFluxInfo[BMDguild_id][loss_id] = FunctGroupArray[BMDguild_id].invertProps->mortality + dead[BMDguild_id][adult_id] + bm->INVERT_PREYeaten[BMDinv_id];

/**
Meiobenthos in the sediment
**/
		em->sedFlux[Meiobenth_N_i] += - bm->INVERT_PREYeaten[BOinv_id];

		bm->DebugFluxInfo[BOguild_id][loss_id] = bm->INVERT_PREYeaten[BOinv_id];

/**
Deposit feeders in the sediment
**/
		em->sedFlux[Deposit_Feeder_N_i] += - dead[BDguild_id][adult_id] - bm->INVERT_PREYeaten[BDinv_id];

		bm->DebugFluxInfo[BDguild_id][loss_id] = bm->INVERT_PREYeaten[BDinv_id];

/**
Infaunal carnivores in the sediment
**/
		em->sedFlux[Benthic_Carniv_N_i] += - dead[BCguild_id][adult_id] - bm->INVERT_PREYeaten[BCinv_id];

		bm->DebugFluxInfo[BCguild_id][loss_id] = bm->INVERT_PREYeaten[BCinv_id];

/** 
Vertebrate fluxes
**/

		for(guild=0; guild<nvertsp; guild++){
			for(kij=0; kij<ncohorts; kij++){
				bm->DebugFluxInfo[guild][gain_id] = VERTgrow[guild][kij][SN_id] + VERTgrow[guild][kij][RN_id];
				bm->DebugFluxInfo[guild][loss_id] = VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij];

				if(!(_finite(VERTgrow[guild][kij][RN_id])) || !(_finite(VERTgrow[guild][kij][SN_id])) || !(_finite(VERTdead[guild][kij])) || !(_finite(bm->VERT_PREYeaten[guild][kij]))){
					quit("day: %e box-%d-%d %s-%d has growSN: %e, growRN: %e dead: %e, eaten: %e\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guild], kij, VERTgrow[guild][kij][SN_id], VERTgrow[guild][kij][RN_id], VERTdead[guild][kij], bm->VERT_PREYeaten[guild][kij]);
				}

			}
		}

		if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
			fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
			for(guild=0; guild<bm->K_num_cohorts; guild++){
				fprintf(llogfp, "epi %s grow-SN%d %e growRN%d %e dead-%d %e eaten-%d %e\n", 
					bm->spNAME[bm->which_check], guild, VERTgrow[bm->which_check][guild][SN_id], guild, VERTgrow[bm->which_check][guild][RN_id], guild, VERTdead[bm->which_check][guild], guild, bm->VERT_PREYeaten[bm->which_check][guild]);
			}
		}
		
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
					em->tracerFlux[FunctGroupArray[fgIndex].structNTracers[cohort]] = VERTgrow[fgIndex][cohort][SN_id];
					em->tracerFlux[FunctGroupArray[fgIndex].resNTracers[cohort]] = VERTgrow[fgIndex][cohort][RN_id];
					em->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] +=  -(VERTdead[fgIndex][cohort] + bm->VERT_PREYeaten[fgIndex][cohort]);
				}
			}
		}
/**
Vertebrate biomasses
**/
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
				em->localTracer[FunctGroupArray[fgIndex].totNTracers[0]] = TotVERT[fgIndex];
			}
		}

/*** Update total catch and discards - for sediment and epibenthic groups only ***/
		if(bm->flag_fisheries_on && (it_count == 1)){
			for(guild=BFSguild_id; guild<bm->K_num_impacted_sp; guild++){
				if((guild != ZLguild_id) && (guild != ZGguild_id) && (guild != PWNguild_id)){
					/* Guild test required so don't recount the three groups with IDs mixed in with benthic groups
					   (these groups are already dealt with in WaterColumnBox()) 
					*/
					bm->totdiscards[guild] = 0;
					for(nf=0; nf<bm->K_num_fisheries; nf++){
						bm->totdiscards[guild] += bm->Discards[bm->current_box][guild][nf];
					}
				}
			}
			for(guild=BFScat_id; guild<bm->K_num_fished_sp; guild++){
				if((guild != ZLcat_id) && (guild != ZGcat_id)){
					/* Cat_id test required so don't recount the two groups with IDs mixed in with benthic groups
					   (these groups are already dealt with in WaterColumnBox()) 
					*/
					bm->totcatch[guild] = 0;
					for(nf=0; nf<bm->K_num_fisheries; nf++){
						bm->totcatch[guild] += bm->Catch[bm->current_box][guild][nf][bm->current_layer];
					}
				}
			}
/**
Fishery landings - Accumulate total catch and discards of sediment and epibenthic groups for the record period 

Some of these use to be stored in the sediments or overloaded, but now promoted many to individual
entries so get output data of correct resolution 
			
All converted from mg N to t
*/
			
			/* Store catch */
			em->localFish[BD_Catch_FC4_i] += bm->Catch[bm->current_box][BDcat_id][BDdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BD_Catch_FC22_i] += bm->Catch[bm->current_box][BDcat_id][BDdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BFS_Catch_FC4_i] += bm->Catch[bm->current_box][BFScat_id][BFSdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BFF_Catch_FC4_i] += bm->Catch[bm->current_box][BFFcat_id][BFFdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BFF_Catch_FC22_i] += bm->Catch[bm->current_box][BFFcat_id][BFFdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BG_Catch_FC4_i] += bm->Catch[bm->current_box][BGcat_id][BGdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BG_Catch_FC22_i] += bm->Catch[bm->current_box][BGcat_id][BGdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC10_i] += bm->Catch[bm->current_box][BMScat_id][BMStrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC12_i] += bm->Catch[bm->current_box][BMScat_id][BMStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC22_i] += bm->Catch[bm->current_box][BMScat_id][BMSdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC26_i] += bm->Catch[bm->current_box][BMScat_id][BMSptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BML_Catch_FC10_i] += bm->Catch[bm->current_box][BMLcat_id][BMLtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BML_Catch_FC22_i] += bm->Catch[bm->current_box][BMLcat_id][BMLdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[BML_Catch_FC26_i] += bm->Catch[bm->current_box][BMLcat_id][BMLptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			em->localFish[MA_Catch_FC32_i] += bm->Catch[bm->current_box][MAcat_id][MAmow_id][bm->current_layer] * bm->X_CN * mg_2_tonne;

			
			/* Store discards */
			em->localFish[BC_Discards_FC12_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC14_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC15_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC16_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC26_i] += bm->Discards[bm->current_box][BCguild_id][BCptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC27_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC29_i] += bm->Discards[bm->current_box][BCguild_id][BCtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC4_i] += bm->Discards[bm->current_box][BDguild_id][BDdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC10_i] += bm->Discards[bm->current_box][BDguild_id][BDtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC12_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC13_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC14_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC15_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC16_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC22_i] += bm->Discards[bm->current_box][BDguild_id][BDdive_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC26_i] += bm->Discards[bm->current_box][BDguild_id][BDptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC27_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC29_i] += bm->Discards[bm->current_box][BDguild_id][BDtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC32_i] += bm->Discards[bm->current_box][BDguild_id][BDmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC4_i] += bm->Discards[bm->current_box][BFSguild_id][BFSdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC12_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC13_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC14_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC15_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC16_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC26_i] += bm->Discards[bm->current_box][BFSguild_id][BFSptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC27_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC29_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC4_i] += bm->Discards[bm->current_box][BFFguild_id][BFFdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC12_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC13_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC14_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC15_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC16_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC22_i] += bm->Discards[bm->current_box][BFFguild_id][BFFdive_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC26_i] += bm->Discards[bm->current_box][BFFguild_id][BFFptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC27_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC29_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC32_i] += bm->Discards[bm->current_box][BFFguild_id][BFFmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC4_i] += bm->Discards[bm->current_box][BFDguild_id][BFDdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC12_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC13_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC14_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC15_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC16_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC26_i] += bm->Discards[bm->current_box][BFDguild_id][BFDptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC27_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC29_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC4_i] += bm->Discards[bm->current_box][BGguild_id][BGdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC10_i] += bm->Discards[bm->current_box][BGguild_id][BGtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC12_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC13_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC14_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC15_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC16_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC22_i] += bm->Discards[bm->current_box][BGguild_id][BGdive_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC26_i] += bm->Discards[bm->current_box][BGguild_id][BGptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC29_i] += bm->Discards[bm->current_box][BGguild_id][BGtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC4_i] += bm->Discards[bm->current_box][BMDguild_id][BMDdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC10_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC11_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC12_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC13_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC14_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC15_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC16_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC26_i] += bm->Discards[bm->current_box][BMDguild_id][BMDptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC29_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC4_i] += bm->Discards[bm->current_box][BMSguild_id][BMSdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC10_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC11_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC12_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC13_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC14_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC15_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC16_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl6_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC22_i] += bm->Discards[bm->current_box][BMSguild_id][BMSdive_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC26_i] += bm->Discards[bm->current_box][BMSguild_id][BMSptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC27_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC29_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC4_i] += bm->Discards[bm->current_box][BMLguild_id][BMLdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC10_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC11_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC12_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC13_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC14_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC15_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC16_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC22_i] += bm->Discards[bm->current_box][BMLguild_id][BMLdive_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC26_i] += bm->Discards[bm->current_box][BMLguild_id][BMLptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC29_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC32_i] += bm->Discards[bm->current_box][BMLguild_id][BMLmow_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC4_i] += bm->Discards[bm->current_box][MAguild_id][MAdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC12_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC14_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC15_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC16_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC26_i] += bm->Discards[bm->current_box][MAguild_id][MAptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC29_i] += bm->Discards[bm->current_box][MAguild_id][MAtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC12_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC14_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC15_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC16_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC26_i] += bm->Discards[bm->current_box][MBguild_id][MBptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC27_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC29_i] += bm->Discards[bm->current_box][MBguild_id][MBtrap_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC4_i] += bm->Discards[bm->current_box][SGguild_id][SGdredge_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC12_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl2_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC14_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl4_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC15_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC16_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl5_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC26_i] += bm->Discards[bm->current_box][SGguild_id][SGptrawl_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC27_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl3_id] * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC29_i] += bm->Discards[bm->current_box][SGguild_id][SGtrap_id] * bm->X_CN * mg_2_tonne;	
			
			/* Recreational Catches */
			em->localFish[Tot_BC_RecCatch_i] += bm->RecCatch[bm->current_box][BCguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BD_RecCatch_i] += bm->RecCatch[bm->current_box][BDguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFS_RecCatch_i] += bm->RecCatch[bm->current_box][BFSguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFF_RecCatch_i] += bm->RecCatch[bm->current_box][BFFguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFD_RecCatch_i] += bm->RecCatch[bm->current_box][BFDguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BG_RecCatch_i] += bm->RecCatch[bm->current_box][BGguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMD_RecCatch_i] += bm->RecCatch[bm->current_box][BMDguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMS_RecCatch_i] += bm->RecCatch[bm->current_box][BMSguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BML_RecCatch_i] += bm->RecCatch[bm->current_box][BMLguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MA_RecCatch_i] += bm->RecCatch[bm->current_box][MAguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SG_RecCatch_i] += bm->RecCatch[bm->current_box][SGguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MB_RecCatch_i] += bm->RecCatch[bm->current_box][MBguild_id] * bm->X_CN * mg_2_tonne;
			
			/* Total Catches */
			em->localFish[Tot_BD_Catch_i] += bm->totcatch[BDcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFS_Catch_i] += bm->totcatch[BFScat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFF_Catch_i] += bm->totcatch[BFFcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BG_Catch_i] += bm->totcatch[BGcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMS_Catch_i] += bm->totcatch[BMScat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BML_Catch_i] += bm->totcatch[BMLcat_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MA_Catch_i] += bm->totcatch[MAcat_id] * bm->X_CN * mg_2_tonne;

			
			/* Total Discards */
			em->localFish[Tot_BC_Discards_i] += bm->totdiscards[BCguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BD_Discards_i] += bm->totdiscards[BDguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFS_Discards_i] += bm->totdiscards[BFSguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFF_Discards_i] += bm->totdiscards[BFFguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFD_Discards_i] += bm->totdiscards[BFDguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BG_Discards_i] += bm->totdiscards[BGguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMD_Discards_i] += bm->totdiscards[BMDguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMS_Discards_i] += bm->totdiscards[BMSguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BML_Discards_i] += bm->totdiscards[BMLguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MA_Discards_i] += bm->totdiscards[MAguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SG_Discards_i] += bm->totdiscards[SGguild_id] * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MB_Discards_i] += bm->totdiscards[MBguild_id] * bm->X_CN * mg_2_tonne;			

		}	
/**
Diagnostic variables
**/

		/* Begin with those that remain unchanged whether there is
		   a single watercolumn layer or this is the bottom of
		   many layers. That is the epibenthic values which will
		   have zero values for overlying watercolumn anyway
		*/
   
        em->diagFlux[FunctGroupArray[PWNguild_id].GrazingTracers[0]] += FunctGroupArray[jPWNguild_id].invertProps->grazing + FunctGroupArray[PWNguild_id].invertProps->grazing;
        em->diagFlux[FunctGroupArray[PWNguild_id].prodnTracers[0]] += FunctGroupArray[jPWNguild_id].invertProps->growth + FunctGroupArray[PWNguild_id].invertProps->growth;

        em->diagFlux[FunctGroupArray[BGguild_id].GrazingTracers[0]] = FunctGroupArray[BGguild_id].invertProps->grazing;
        em->diagFlux[FunctGroupArray[BGguild_id].prodnTracers[0]] = FunctGroupArray[BGguild_id].invertProps->growth;
        
        em->diagFlux[FunctGroupArray[BMSguild_id].GrazingTracers[0]] = FunctGroupArray[BMSguild_id].invertProps->grazing;
        em->diagFlux[FunctGroupArray[BMSguild_id].prodnTracers[0]] = FunctGroupArray[BMSguild_id].invertProps->growth;
        
        em->diagFlux[FunctGroupArray[BMLguild_id].GrazingTracers[0]] = FunctGroupArray[BMLguild_id].invertProps->grazing;
        em->diagFlux[FunctGroupArray[BMLguild_id].prodnTracers[0]] = FunctGroupArray[BMLguild_id].invertProps->growth;
        
        em->diagFlux[FunctGroupArray[BMDguild_id].GrazingTracers[0]] = FunctGroupArray[BMDguild_id].invertProps->grazing;
        em->diagFlux[FunctGroupArray[BMDguild_id].prodnTracers[0]] = FunctGroupArray[BMDguild_id].invertProps->growth;
        
		if(bm->current_layer < bm->boxes[bm->current_box].nz - 1){
			/* If not in surface layer then add to whats already there don't overwrite it */
			for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
				if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
					for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

						em->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] += VERTgrazeLive[fgIndex][cohort];
						em->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] += VERTgrow[fgIndex][cohort][SN_id] + VERTgrow[fgIndex][cohort][RN_id];
					}
				}
			}	
		} else {
			
			/* In the surface layer begin the record (nothing to append) */
			for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
				if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
					for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

						em->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] = VERTgrazeLive[fgIndex][cohort];
						em->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] = VERTgrow[fgIndex][cohort][SN_id] + VERTgrow[fgIndex][cohort][RN_id];
					}
				}
			}
            
             
		}
		
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			/* For use in pseudo M estimate */
			fished_chrt = (int)(bm->SP_prms[guild][Age95pcntV_id]);
			if(fished_chrt < (bm->K_num_cohorts/2))
				fished_chrt = (bm->K_num_cohorts/2);
			bm->calcMnum[guild][expect_id] += bm->VERT_PREYeaten[guild][fished_chrt] * sec_in_tsz;
		}
	}

/** 
Determine habitat coverage
**/
	em->localEpi[Macroalgae_Cover_i] = min(1.0, MA / FunctGroupArray[MAguild_id].invertProps->max);
	em->localEpi[Seagrass_Cover_i] = min(1.0, SG / FunctGroupArray[SGguild_id].invertProps->max);
	em->localEpi[MicroPB_Cover_i] = min(1.0, MBsed / FunctGroupArray[MBguild_id].invertProps->max);
	if(!flagBFlim){
		em->localEpi[Filter_Shallow_Cover_i] = min(1.0, BFS / FunctGroupArray[BFSguild_id].invertProps->max);
		em->localEpi[Filter_Deep_Cover_i] = min(1.0, BFD / FunctGroupArray[BFDguild_id].invertProps->max);
		em->localEpi[Filter_Other_Cover_i] = min(1.0, BFF / FunctGroupArray[BFFguild_id].invertProps->max);
	} else {
		em->localEpi[Filter_Shallow_Cover_i] = min(1.0, BFS / (50.0 * FunctGroupArray[BFSguild_id].invertProps->thresh));
		em->localEpi[Filter_Deep_Cover_i] = min(1.0, BFD / (50.0 * FunctGroupArray[BFDguild_id].invertProps->thresh));
		em->localEpi[Filter_Other_Cover_i] = min(1.0, BFF / (50.0 * FunctGroupArray[BFFguild_id].invertProps->thresh));
	}
/** 
Diagnostic variables and ecological indicators
**/
	
	if(it_count == 1){
		em->localDiag[DivCount_i] += DivHere;
		em->localDiag[InfEpi_ratio_i] = InfEpiRatio;
	}


    em->diagFlux[FunctGroupArray[BFSguild_id].GrazingTracers[0]] = FunctGroupArray[BFSguild_id].invertProps->grazing;
    em->diagFlux[FunctGroupArray[BFSguild_id].prodnTracers[0]] = FunctGroupArray[BFSguild_id].invertProps->growth;
    
    em->diagFlux[FunctGroupArray[BFDguild_id].GrazingTracers[0]] = FunctGroupArray[BFDguild_id].invertProps->grazing;
    em->diagFlux[FunctGroupArray[BFDguild_id].prodnTracers[0]] =  FunctGroupArray[BFDguild_id].invertProps->growth;

    em->diagFlux[FunctGroupArray[BFFguild_id].GrazingTracers[0]] = FunctGroupArray[BFFguild_id].invertProps->grazing;
    em->diagFlux[FunctGroupArray[BFFguild_id].prodnTracers[0]] =  FunctGroupArray[BFFguild_id].invertProps->growth;

    em->diagFlux[FunctGroupArray[SGguild_id].prodnTracers[0]] = FunctGroupArray[SGguild_id].invertProps->growth;
    em->diagFlux[FunctGroupArray[MAguild_id].prodnTracers[0]] = FunctGroupArray[MAguild_id].invertProps->growth;
    

	em->localSed[Stress_i] = surf_stress;

/** check diagnostics **/
	if(bm->which_check < not_tracking_flux){
		/* Only += here as done basic assignment (=) in WaterColumnBox() or SedimentBox() */
		em->localTracer[DiagNGain_i] += bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
		em->localTracer[DiagNLoss_i] += bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
		em->localTracer[DiagNFlux_i] += (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;
	}

	if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt >= bm->checkstart) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))))
		Call_Diagnostics(bm,epi_id,llogfp,0);

	if(bm->checkbiom && bm->current_box == bm->checkbox)
		TotalAbundance(bm, bm->dt, 1, llogfp);

/** test balance **/

    if (bm->ecotest > 1) {

		wcFlux1 = em->tracerFlux[Diatom_N_i] + em->tracerFlux[PicoPhytopl_N_i] 
			+ em->tracerFlux[MicroZoo_N_i] + em->tracerFlux[Pelag_Bact_N_i]
			+ em->tracerFlux[Meiobenth_N_i] + em->tracerFlux[Sed_Bact_N_i] 
			+ em->tracerFlux[NH3_i] + em->tracerFlux[NO3_i] + em->tracerFlux[Lab_Det_N_i] 
			+ em->tracerFlux[Ref_Det_N_i] + em->tracerFlux[DON_i] + em->tracerFlux[Carrion_N_i]; 

		smFlux1 = em->sedFlux[Diatom_N_i] + em->sedFlux[PicoPhytopl_N_i] 
			+ em->sedFlux[MicroZoo_N_i] + em->sedFlux[Pelag_Bact_N_i] 
			+ em->sedFlux[Meiobenth_N_i] + em->sedFlux[Sed_Bact_N_i] 
			+ em->sedFlux[Lab_Det_N_i] + em->sedFlux[Carrion_N_i]
			+ (em->sedFlux[NH3_i]+ em->sedFlux[NO3_i] + em->sedFlux[DON_i] ) * sporosity		  
			+ em->sedFlux[Ref_Det_N_i] + em->sedFlux[Denitrification_i];
		
		epiFlux1 = em->epiFlux[Seagrass_N_i] + em->epiFlux[Macroalgae_N_i];
		epiFlux1 = epiFlux1 / smLayerThick;
		
		if( it_count == 1 ){
			wcFlux2 = 0.0;
			for(guild=0; guild<bm->K_num_vert_sp; guild++){
				for(kij=0; kij<ncohorts; kij++){
					wcFlux2 += (VERTgrow[guild][kij][SN_id] + VERTgrow[guild][kij][RN_id])*VERTinfo[guild][kij][DEN_id] / bm->cell_vol
				   + (VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij])*(VERTinfo[guild][kij][SN_id] + VERTinfo[guild][kij][RN_id]) / bm->cell_vol;
				}
			}

			wcFlux3 = em->tracerFlux[Cephalopod_N1_i] + em->tracerFlux[Cephalopod_N2_i]
				+ em->tracerFlux[Prawn_N1_i] + em->tracerFlux[Prawn_N2_i];
			wcFlux4 = em->tracerFlux[Gelat_Zoo_N_i] + em->tracerFlux[Carniv_Zoo_N_i] + em->tracerFlux[Zoo_N_i] 
				+ em->tracerFlux[Deposit_Feeder_N_i] + em->tracerFlux[Benthic_Carniv_N_i];
			
			smFlux2 = em->sedFlux[Gelat_Zoo_N_i] + em->sedFlux[Carniv_Zoo_N_i] + em->sedFlux[Zoo_N_i] 
				+ em->sedFlux[Deposit_Feeder_N_i] + em->sedFlux[Benthic_Carniv_N_i];
			
			epiFlux2 = em->epiFlux[Filter_Shallow_N_i] + em->epiFlux[Filter_Deep_N_i] 
				+ em->epiFlux[Macrobenth_Shallow_N_i] + em->epiFlux[Macrobenth_Deep_N_i]
				+ em->epiFlux[Benthic_grazer_N_i] + em->epiFlux[Filter_Other_N_i]
				+ em->epiFlux[Megazoobenthos_N_i];
			epiFlux2 = epiFlux2 / smLayerThick;

			/* Amount removed from the system by fishing */
			epiFishing = 0;
			for(guild=BFSguild_id; guild<bm->K_num_impacted_sp; guild++){
				/* Skip over those done in WaterColumnBox() */
				if((guild == PWNguild_id) || (guild == ZLguild_id) || (guild == ZGguild_id))
					continue;

				guildcat = bm->SPtoCATid[guild];
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					if(nf != recfish_id){
						epiFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol * bm->dt + small);
					} else {
						epiFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol * bm->dt + small);
					}
				}
			}
			epiFishingGlobal = epiFishing;

			wcFlux2aglobal = wcFlux2;
			wcFlux3aglobal = wcFlux3;
			wcFlux4global = wcFlux4;
			smFlux2global = smFlux2;
			epiFlux2global = epiFlux2;
		} else {
			wcFlux2 = wcFlux2aglobal;
			wcFlux3 = wcFlux3aglobal;
			wcFlux4 = wcFlux4global;
			smFlux2 = smFlux2global;
			epiFlux2 = epiFlux2global;
			epiFishing = epiFishingGlobal;
		}

		/* Using wcFishingGlobal from WaterColumBox()- as all non-epibenthic fishing happens in WaterColumnBox() */
		wcFlux = wcFlux1 + wcFlux2 + wcFlux3 + wcFlux4 - wcFishingGlobal;
		smFlux = smFlux1 + smFlux2;
		epiFlux = epiFlux1 + epiFlux2 - epiFishingGlobal;
				
		TotFlux = wcFlux + smFlux + epiFlux;
		
		if ( fabs(TotFlux) > Flux_tol){

			/* Figure out the culprit */
			MaxFluxCheck(bm, em->tracerFlux, em->sedFlux, em->epiFlux, 3, &max_flux_id, &flux_model_id, bm->K_num_cohorts);
			if(flux_model_id > 0){
				switch(flux_model_id){
				case 1:
					fprintf(llogfp,"biggest watercolumn flux was NETFLUX[%d] = %e\n", max_flux_id, em->tracerFlux[max_flux_id]);
					break;
				case 2:
					fprintf(llogfp,"biggest sediment flux was em->sedFlux[%d] = %e\n", max_flux_id, em->sedFlux[max_flux_id]);
					break;
				case 3:
					fprintf(llogfp,"biggest epibenthic flux was em->epiFlux[%d] = %e\n", max_flux_id, em->epiFlux[max_flux_id]);
					break;
				case 4: 
					fprintf(llogfp,"biggest flux is due to the growth of id num %d\n", -max_flux_id);
					break;
				case 5:
					fprintf(llogfp,"biggest flux is due to the death of id num %d\n", -max_flux_id);
					break;
				case 6:
					fprintf(llogfp,"biggest flux is due to the preying on id num %d\n", -max_flux_id);
					break;
				default:
					quit("No such flux_model defined - how did it get here in the EpibenthicBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");

		  	/* Check diagnostic terms */
   			if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->current_box == bm->checkbox) || (bm->dayt >= bm->checkstart)))
				Call_Diagnostics(bm,epi_id,llogfp,0);
		
			/* List all figures */		
			fprintf(llogfp, "EpibenthicBox\n");
			PrintFlux(bm, epi_id, em->tracerFlux, em->sedFlux, em->epiFlux, noqnan_n_fail, wcFlux, wcFlux1, 
				wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

			Textfile_Dump(bm, llogfp);
			quit("Error of flux balance in Epibenthic box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n", 
				bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
		}
	}
	
	if ( verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)){
		/* Print out each flux */
		PrintFlux(bm, epi_id, em->tracerFlux, em->sedFlux, em->epiFlux, noqnanverbose, wcFlux, wcFlux1, 
				wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

		fprintf(llogfp,"Flux results box: %d, layer: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n", 
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
	}

	if(!(_finite( em->tracerFlux[NH3_i] )) || !(_finite( em->sedFlux[NH3_i] )) || !(_finite( em->sedFlux[Sed_Bact_N_i] ))){
		/* Check diagnostic terms */
   		Call_Diagnostics(bm,epi_id,llogfp,1);

		/* Print out each flux */
		PrintFlux(bm, epi_id, em->tracerFlux, em->sedFlux, em->epiFlux, qnancheck, wcFlux, wcFlux1, 
				wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

		Textfile_Dump(bm, llogfp);
		quit("Got an QNAN result box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n", 
				bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
	}

	/* Free up the arrays used in this function */
	d_free2d(dead);
	d_free1d(initialTracerBiomass);
	d_free1d(initialSedBiomass);
	d_free1d(initialEpiBiomass);


}