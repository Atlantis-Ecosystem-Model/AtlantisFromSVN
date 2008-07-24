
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

/***************************************************************************//*
 * 
 * \brief Function used to update the catch and discard arrays.
 * 
 * 
 * ***************************************************************************/
void updateCatchNew(MSEBoxModel *bm, FILE *llogfp,int guild, int maxdeep, int totaldeep, int nz, double tracerValue, double *dead,double *globalDead,double divideValue )
{
    
    double tracertoDL;
    double dummy;
    int flagimposecatch, guildcat, flag_sp;
    int nf;
    
    
    flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
    guildcat = bm->SPtoCATid[guild];
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp && ((tracerValue > bm->min_pool) || flagimposecatch)){
        Fishing_And_Bycatch(bm, llogfp, guild, 0, tracerValue, 0.0, 1.0, bm->FishingResults, 
            &dummy, &tracertoDL, maxdeep, totaldeep, nz);

        *dead = 0.0;
        for(nf=0; nf<bm->K_num_fisheries; nf++){
            if(nf != recfish_id){
                guildcat = bm->SPtoCATid[guild];
                bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
            } else {
                bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
            }
        
            bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
            
            *dead += bm->FishingResults[nf][Catch_result_id];
            *dead += bm->FishingResults[nf][Discards_result_id];              
        }

        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += tracertoDL / divideValue; 
    }
    else {
        *dead = 0.0;
    }

    if(globalDead != NULL)
        *globalDead = *dead;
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
    //int cohort;
/** Define local variables and data **/

  /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, DF = 0, ZG = 0, ZL = 0, ZM = 0, ZS = 0, PB = 0, DC = 0, DL = 0, 
      DR = 0, DON = 0, NH = 0, NO = 0, O2 = 0, IRR = 0, Si = 0, DSi = 0, jCEP = 0, aCEP = 0, CEP = 0,
      jPWN = 0, aPWN = 0, PWN = 0, Fe;

  /* Define nutrient and primary producer names */
  double   DIN = 0, PLgrowth = 0, PSgrowth = 0, PLlysis = 0, PSlysis = 0, PLuptakeNH = 0,
      PLuptakeNO = 0, PSuptakeNH = 0, PSuptakeNO = 0, MBlysis = 0, MBgrowth = 0, PLuptakeSi = 0,
      OPT_IRR_PL = 0, OPT_IRR_PS = 0, chl_PL = 0, chl_PS = 0, chl_MB = 0, OPT_IRR_MB = 0,
      MBuptakeNH = 0, MBuptakeNO = 0, MBuptakeSi = 0, PSuptakeSi = 0, mum_MB_wc = 0,
      OPT_IRR_DF = 0, PLuptakeFe = 0, PSuptakeFe = 0, MBuptakeFe = 0, DFuptakeFe = 0, IRR_DF = 0, DFgrowth = 0,
      DFuptakeNH = 0, DFuptakeNO = 0, DFuptakeSi = 0, DFlysis = 0, DFmaxPhagotrophy = 0, hN_DF = 0, DF_CLEAR = 0,
      DFmaxGraze = 0, DFphagotroph = 0, DFscale = 0, DFgrazeTot = 0, chl_DF = 0;  

  /* Define zooplankton names */
  double   ZSgrowth = 0, ZSgrazeLive = 0, ZSgrazeTot = 0, ZMgrazeTot = 0, ZS_CLEAR = 0, ZM_CLEAR = 0, ZMgrazeLive = 0, 
      ZMgrowth = 0, ZMmortality = 0, ZSmortality = 0, ZMreleaseNH = 0, ZMprodnDL = 0, ZMprodnDR = 0,
      ZSreleaseNH = 0, ZSprodnDL = 0, ZL_CLEAR = 0, ZLgrazeTot = 0, ZGgrazeTot = 0, ZSprodnDR = 0,
      ZLgrazeLive = 0, ZLgrowth = 0, ZLmortality = 0, ZLreleaseNH = 0, ZLprodnDL = 0, ZLtoDL = 0, ZLprodnDR = 0,
      ZLdead = 0, ZGdead = 0, ZG_CLEAR = 0, ZGgrazeLive = 0, ZGgrazeFISH = 0,
      ZGgrowth = 0, ZGmortality = 0, ZGreleaseNH = 0, ZGprodnDL = 0, ZGtoDL = 0, ZGprodnDR = 0;

  /* Define cephalopod names */
  double   jCEPgrazeTot = 0, aCEPgrazeTot = 0, CEPgrazeTot = 0, CEP_CLEAR = 0, jCEPprodnDL = 0,
      jCEPgrazeLive = 0, jCEPgrowth = 0, jCEPmortality = 0, aCEPgrazeLive = 0, aCEPgrowth = 0, aCEPmortality = 0, 
      jCEPgrazeFISH = 0, aCEPdead = 0, aCEPgrazeFISH = 0, jCEPdead = 0, jCEPtoDC = 0, aCEPtoDC = 0,
      jCEPgraze_eaten = 0, aCEPgraze_eaten = 0, jCEPreleaseNH = 0, jCEPprodnDR = 0,aCEPreleaseNH = 0,
      aCEPprodnDL = 0, aCEPprodnDR = 0, CEP_mat_pcnt = 0;

  /* Define prawn names */
  double   jPWNtoDC = 0, jPWNdead = 0, aPWNtoDC = 0, aPWNdead = 0, jPWNgrazeLive = 0, aPWNgrazeLive = 0, 
      aPWNgrazeFISH = 0, jPWNgrowth = 0, jPWNmortality = 0, aPWNgrowth = 0, aPWNmortality = 0, jPWNgraze_eaten = 0,
      jPWNgrazeFISH = 0, aPWNgraze_eaten = 0, jPWNgrazeTot = 0, aPWNgrazeTot = 0, PWNgrazeTot = 0, PWN_CLEAR = 0,
      jPWNreleaseNH = 0, jPWNprodnDL = 0, jPWNprodnDR = 0, aPWNreleaseNH = 0, aPWNprodnDL = 0, aPWNprodnDR = 0, 
      PWN_mat_pcnt = 0;
  
  /* Define fish activity names */
  double   avail_fishfood = 0, Vmortality = 0, ProdDCchrt = 0;
      
  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DRsolDON = 0, DONremin = 0,
      DCbreak = 0, DCprodnDR = 0, DCprodnDL = 0, DLscale = 0, DRscale = 0, DCscale = 0;

  /* Define pelagic bacteria names */
  double   hO_PB = 0, PBgrowth = 0, PBmortality = 0, PBuptakeDL = 0, PBuptakeDR = 0, PBprodnDON = 0,
      PBreleaseNH = 0, PBprodnDR = 0, PBnitrif = 0, PB_DL = 0, PB_DR = 0, potential_PB = 0;

  /* Define ecolofical indicators */
  double   PDratio = 0, FVFPratio = 0, DivHere = 0, PDdenom = 0, PDnum = 0, FVFPnum = 0, FVFPdenom = 0;

  /* Define pool = 0, flux and flag names */
 // double   *em->localDiag = 0, *DiagFlux = 0, *em->localFish = 0, *FishFlux = 0;
  double   wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFishing = 0;

  /* Define spawning timing signals */
  int       spawnchrt = 0, sp_feed_while_spawn = 0, sp_spawn_now = 0, seperate_sp = 0, spawnguild = 0;

  int      guild = 0, guildcat = 0, cohort = 0, kij = 0, k = 0, predcase_sp = 0, active_sp = 0, flag_sp = 0,
      flagjuv_sp = 0, nf = 0, sp = 0, present_here = 0, spdem = 0, spplank = 0, spfish = 0, fished_chrt = 0,
      flagimposecatch = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int      inv_feed_while_spawn = 1;
  int      inv_spawn_now = 0;
  int      ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;
    int fgIndex;//, i;

  double   mL_sp = 0, dummy = 0;
  //int totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;

  double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools
  
  DCprodnDL = 0;
  DCbreak = 0;
  DCprodnDR = 0;
 
        
    if(verbose > 1)
        fprintf(llogfp,"Water column processes running now (it_count = %d)\n", it_count);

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
    for(guild=0; guild<nvertsp; guild++){
        for(kij=0; kij<ncohorts; kij++){
            VERTdead[guild][kij] = 0.0;
            VERTgrazeLive[guild][kij] = 0;
            for(k=0; k<2; k++){
                VERTgrow[guild][kij][k] = 0;
            }

        /* Initalise consumption, catch, detritus and nutrient flow arrays */
            for(k=0; k<bm->K_num_fisheries; k++){       
                bm->FCcaughttemp[guild][k][kij] = 0.0;
            }
            bm->VERT_PREYeaten[guild][kij] = 0.0;
        }
    }

    for(guild=0; guild<nprey_id; guild++){
        PREYinfo[guild] = 0;
        bm->INVERT_PREYeaten[guild] = 0.0;
        if(it_count == 1)
            bm->INVERT_PREYeatenGlobal[wc_id][guild] = 0.0;
    }

    if(it_count == 1){
        RecycledNHglobal = 0;
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProdGlobal[wc_id][kij][guild] = 0.0;
                bm->NutsLostGlobal[wc_id][kij][guild] = 0.0;
                bm->DetritusProdGlobal[wc_id][kij][guild] = 0.0;
                bm->DetritusLostGlobal[wc_id][kij][guild] = 0.0;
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

/*******************************************************************************
Get initial values for fish vectors
*/
    setInitalVertVectorsNew(bm);
    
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
    PL  =em->localTracer[Diatom_N_i];

	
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

    CEP = jCEP + aCEP;
    
    jPWN  =em->localTracer[Prawn_N1_i];
    aPWN  =em->localTracer[Prawn_N2_i];

    PWN = jPWN + aPWN;

    OPT_IRR_PL =em->localTracer[Light_Adaptn_PL_i];
    OPT_IRR_PS =em->localTracer[Light_Adaptn_PS_i];
    OPT_IRR_DF =em->localTracer[Light_Adaptn_DF_i];
    OPT_IRR_MB =em->localTracer[Light_Adaptn_MB_i];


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
    PREYinfo[CEPinv_id] = CEP;
    PREYinfo[PWNinv_id] = PWN;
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
        /* Cephalopods */
        guild = CEPguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        guildcat = bm->SPtoCATid[guild];
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        if(flagjuv_sp && ((jCEP > bm->min_pool) || flagimposecatch)){
            /* Juvenile cephalopods */
            Fishing_And_Bycatch(bm, llogfp, guild, 0, jCEP, 0.0, 1.0, bm->FishingResults,
                &dummy, &jCEPtoDC, maxdeep, totaldeep, nz);

            jCEPdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                    
                jCEPdead += bm->FishingResults[nf][Catch_result_id];
                jCEPdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += jCEPtoDC;
        } else {
            jCEPdead = 0.0;
        }
        
        if(flag_sp && ((CEP > bm->min_pool) || flagimposecatch)){
            /* Adult cephalopods */
            Fishing_And_Bycatch(bm, llogfp, guild, 1, aCEP, 0.0, 1.0, bm->FishingResults,
                &dummy, &aCEPtoDC, maxdeep, totaldeep, nz);

            aCEPdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                aCEPdead += bm->FishingResults[nf][Catch_result_id];
                aCEPdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += aCEPtoDC;
        } else {
            aCEPdead = 0.0;
        }
        
        /* Prawns - put in WaterColumnBox() not EpibenthicBox() to allow for
        oceanic fishing of royal red prawns and other deep water shrimp */
        guild = PWNguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        guildcat = bm->SPtoCATid[guild];
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        if(flagjuv_sp && ((jPWN > bm->min_pool) || flagimposecatch)){
            /* Juvenile prawns */
            Fishing_And_Bycatch(bm, llogfp, guild, 0, jPWN, 0.0, 1.0, bm->FishingResults,
                &dummy, &jPWNtoDC, maxdeep, totaldeep, nz);

            jPWNdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                jPWNdead += bm->FishingResults[nf][Catch_result_id];
                jPWNdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += jPWNtoDC;
        } else {
            jPWNdead = 0.0;
        }   
        
        if(flag_sp && ((PWN > bm->min_pool) || flagimposecatch)){
            /* Adult prawns */
            Fishing_And_Bycatch(bm, llogfp, guild, 1, aPWN, 0.0, 1.0, bm->FishingResults,
                &dummy, &aPWNtoDC, maxdeep, totaldeep, nz);

            aPWNdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                aPWNdead += bm->FishingResults[nf][Catch_result_id];
                aPWNdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += aPWNtoDC;
        }
        else {
            aPWNdead = 0.0;
        }
        
        /* Gelatinous zooplankton */
        guild = ZGguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        if(flag_sp && ((ZG > bm->min_pool) || flagimposecatch)){
            Fishing_And_Bycatch(bm, llogfp, guild, 0, ZG, 0.0, 1.0, bm->FishingResults,
                &dummy, &ZGtoDL, maxdeep, totaldeep, nz);
            
            ZGdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                ZGdead += bm->FishingResults[nf][Catch_result_id];
                ZGdead += bm->FishingResults[nf][Discards_result_id];               
            }


            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZGtoDL;

        }
        else {
            ZGdead = 0.0;
        }

        /* Large zooplankton */
        guild = ZLguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        guildcat = bm->SPtoCATid[guild];
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        if(flag_sp && ((ZL > bm->min_pool) || flagimposecatch)){
            Fishing_And_Bycatch(bm, llogfp, guild, 0, ZL, 0.0, 1.0, bm->FishingResults,
                &dummy, &ZLtoDL, maxdeep, totaldeep, nz);
            
            ZLdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                ZLdead += bm->FishingResults[nf][Catch_result_id];
                ZLdead += bm->FishingResults[nf][Discards_result_id];               
            }

            
            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZLtoDL;
        }
        else {
            ZLdead = 0.0;
        }

/**
Vertebrate fisheries and bycatch
**/
        /* Fisheries on vertebrates */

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

                                bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;

                                bm->FCcaughttemp[guild][nf][cohort] += bm->FishingResults[nf][CatchAtAge_result_id];
                                bm->SizeCatch[guild][cohort][nf][bm->current_box] += bm->FishingResults[nf][CatchAtAge_result_id];
                                bm->SizeDiscard[guild][cohort][nf][bm->current_box] += bm->FishingResults[nf][DiscardsAtAge_result_id];
                            } else {
                                bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                            }
                        
                            bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                            bm->FCdiscard[guild][cohort] += bm->FishingResults[nf][DiscardsAtAge_result_id];

                            VERTdead[guild][cohort] = Vmortality;
                            bm->DetritusProd[wc_id][DCdet_id] += ProdDCchrt;
                        
                        }
                    } else {
                        VERTdead[guild][cohort] = 0.0;
                    }
                }
            } else {
                for(cohort=0; cohort<ncohorts; cohort++)
                    VERTdead[guild][cohort] = 0.0;
            }
        }

    } else {

        /* Reset if no fishing on or at finer time scale */
        jCEPdead = 0.0;
        aCEPdead = 0.0;
        jPWNdead = 0.0;
        aPWNdead = 0.0;
        ZGdead = 0.0;
        ZLdead = 0.0;
        
        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            for(cohort=0; cohort<ncohorts; cohort++){
                VERTdead[guild][cohort] = 0.0;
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
        if(bm->SP_prms[PLguild_id][flag_id] && (PL > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[PSguild_id][flag_id] && (PS > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[DFguild_id][flag_id] && (DF > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZGguild_id][flag_id] && (ZG > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZLguild_id][flag_id] && (ZL > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZMguild_id][flag_id] && (ZM > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZSguild_id][flag_id] && (ZS > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[PBguild_id][flag_id] && (PB > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[jCEPguild_id][flag_id] && (jCEP > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[CEPguild_id][flag_id] && (aCEP > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[jPWNguild_id][flag_id] && (jPWN > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[PWNguild_id][flag_id] && (aPWN > bm->min_pool))
            DivHere ++;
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

/**
Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.

Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
the sediment
**/
    /** Large phytoplankton **/
    guild = PLguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, PL, DIN, NH, NO, Si,
            Fe, KN_PL, KS_PL, KF_PL, IRR, KI_PL, OPT_IRR_PL, mum_PL, 1.0, KLYS_PL, 0, 0, 0, 
            &PLgrowth, &PLuptakeNH, &PLuptakeNO, &PLuptakeSi, &PLuptakeFe, &PLlysis, &dummy, &dummy, &dummy);
        bm->NutsLost[wc_id][NH_id] += PLuptakeNH;
        bm->NutsLost[wc_id][NO_id] += PLuptakeNO;
        bm->NutsLost[wc_id][Si_id] += PLuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += PLuptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += PLlysis;

        chl_PL = PL;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -PLuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = PLlysis;

    } else {
        PLgrowth = 0.0;
        PLuptakeNH = 0.0;
        PLuptakeNO = 0.0;
        PLuptakeSi = 0.0;
        PLuptakeFe = 0.0;
        PLlysis = 0.0;
        chl_PL = 0.0;
    }

    /** Small phytoplankton **/
    guild = PSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, PS, DIN, NH, NO, Si,
            Fe, KN_PS, KS_PS, KF_PS, IRR, KI_PS, OPT_IRR_PS, mum_PS, 1.0, KLYS_PS, 0, 0, 0, 
            &PSgrowth, &PSuptakeNH, &PSuptakeNO, &PSuptakeSi, &PSuptakeFe, &PSlysis, &dummy, &dummy, &dummy);
        bm->NutsLost[wc_id][NH_id] += PSuptakeNH;
        bm->NutsLost[wc_id][NO_id] += PSuptakeNO;
        bm->NutsLost[wc_id][Si_id] += PSuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += PSuptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += PSlysis;

        chl_PS = PS;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -PSuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = PSlysis;

    } else {
        PSgrowth = 0.0;
        PSuptakeNH = 0.0;
        PSuptakeNO = 0.0;
        PSuptakeFe = 0.0;
        PSlysis = 0.0;
        chl_PS = 0.0;
    }

    /** Microphytobenthos **/
    guild = MBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        mum_MB_wc = mum_MB * MB_wc;
        Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, MB, DIN, NH, NO, Si,
            Fe, KN_MB, KS_MB, KF_MB, IRR, KI_MB, OPT_IRR_MB, mum_MB_wc, 1.0, KLYS_MB, 0, 0, 0, 
            &MBgrowth, &MBuptakeNH, &MBuptakeNO, &MBuptakeSi, &MBuptakeFe, &MBlysis, &dummy, &dummy, &dummy);
        bm->NutsLost[wc_id][NH_id] += MBuptakeNH;
        bm->NutsLost[wc_id][NO_id] += MBuptakeNO;
        bm->NutsLost[wc_id][Si_id] += MBuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += MBuptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += MBlysis;

        chl_MB = MB;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -MBuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = MBlysis;

    } else {
        MBgrowth = 0.0;
        MBuptakeNH = 0.0;
        MBuptakeNO = 0.0;
        MBuptakeSi = 0.0;
        MBuptakeFe = 0.0;
        MBlysis = 0.0;
        chl_MB = 0.0;
    }

    /** Dinoflagellates **/
    guild = DFguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);

    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp){
        /* Photosynthetic growth - as per the other phototrophs, though there is
        some increase in efficiency at low light levels, represented here by 
        increasing effective light available */

        if( ((IRR / KI_DF) < 0.1) && IRR != 0.0 )
            IRR_DF = KI_DF * (0.01 * IRR + 0.018);
        else
            IRR_DF = IRR;

        Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, DF, DIN, NH, NO, Si,
            Fe, KN_DF, KS_DF, KF_DF, IRR_DF, KI_DF, OPT_IRR_DF, mum_DF, E_DF, KLYS_DF, 0, 0, 0, 
            &DFgrowth, &DFuptakeNH, &DFuptakeNO, &DFuptakeSi, &DFuptakeFe, &DFlysis, &dummy,
            &DFmaxPhagotrophy, &hN_DF);

        /* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
        The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
        First determine potential grazing - dinoflagellates ae reported to feed on
        flagellates, diatoms, bacteria and cryptophytes */

        if( predcase_sp == 3 )  
            quit("Invalid predcase for DF\n");
        else  /* All other feeding regimes */
            Eat(bm, llogfp, predcase_sp, guild, 0, DF, &DF_CLEAR, C_DF, mum_DF, KL_DF, KU_DF, 
              vl_DF, ht_DF, E_DF, E_DF, 0.0, E_DF, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &DFmaxGraze);

        GRAZEinfo[PBinv_id] = (GRAZEinfo[DLinv_id] * PB_DL / (DL + small) + GRAZEinfo[DRinv_id] * PB_DR / (DR + small)) * p_PBwc;
        DFmaxGraze += GRAZEinfo[PBinv_id] + GRAZEinfo[DLinv_id] + GRAZEinfo[DRinv_id];

        /* Phagotrophic growth tops photosynthetic growth up to the maximum possible
        if nutrients non-limiting unless this is more than could be physically grazed
        (as that's where the extra nutrient is coming from) and then grazing sets the
        addition growth.*/
        DFphagotroph = min(DFmaxGraze, DFmaxPhagotrophy);
        DFgrowth = DFgrowth + E_DF * DFphagotroph;
        
        /* Scale grazing to match what is actually required if could graze more than
        is needed to match potential nutrient non-limited phototrophic growth */
        DFscale = DFphagotroph / (DFmaxGraze + small);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp] * DFscale;
        }

        DFgrazeTot = DFmaxGraze * DFscale;
                
        /* Must modify nutrient stress related lysis of dinoflagellates to take
        into account mitigating effects of phagotrophy) - if grazing more than
        what's needed to garner nutrients for photosynthesis then as if hN = 1.0
        otherwise have contribution of hN = the proportion of photosynthetic nutrient
        need made up by the grazing. */
        DFlysis = KLYS_DF * DF / (hN_DF + DFscale * (1.0 - hN_DF) + 0.1);

        /* Unlike other consumers there is no excretion (production of NH) as 
        assimilation efficiency not growth was used in determining N obtained by
        phagotrophy. */

        bm->NutsLost[wc_id][NH_id] += DFuptakeNH;
        bm->NutsLost[wc_id][NO_id] += DFuptakeNO;
        bm->NutsLost[wc_id][Si_id] += DFuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += DFuptakeFe;

        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProd[wc_id][DLdet_id] += DFlysis;

        chl_DF = DF;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -DFuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = DFlysis;

    } else { 
        DFgrowth = 0.0;
        DFuptakeNH = 0.0;
        DFuptakeNO = 0.0;
        DFuptakeFe = 0.0;
        DFlysis = 0.0;
        DFgrazeTot = 0.0;
        chl_DF = 0.0;
        DFphagotroph = 0.0;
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
    /** Small zooplankton **/
    guild = ZSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    active_sp = (int)(bm->SP_prms[guild][active_id]);
    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);

    if(flag_sp && active_sp){
        if( predcase_sp == 3 )  
            quit("Invalid predcase for ZS\n");
        else  /* All other feeding regimes */
            Eat(bm, llogfp, predcase_sp, guild, 0, ZS, &ZS_CLEAR, C_ZS, mum_ZS, KL_ZS, KU_ZS, 
              vl_ZS, ht_ZS, E_ZS, E_ZS, 0.0, EDR_ZS, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZSgrazeLive);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
        }

        Invert_Activities(bm, llogfp, guild, ZS, E_ZS, EDL_ZS, EDR_ZS, PB_DL, PB_DR, 0, 0,
            p_PBwc, 0, 0, ZSgrazeLive, FDM_ZS, FDG_ZS, FDGDL_ZS, FDGDR_ZS, FDL_wc,
            DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZSgrazeTot, &ZSgrowth, &ZSreleaseNH, 
            &ZSprodnDL, &ZSprodnDR, &ZSmortality, wcLayerThick);

        bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProd[wc_id][DLdet_id] += ZSprodnDL;
        bm->DetritusProd[wc_id][DRdet_id] += ZSprodnDR;
        bm->NutsProd[wc_id][NH_id] += ZSreleaseNH;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZSreleaseNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZSprodnDL - GRAZEinfo[DLinv_id];
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZSprodnDR - GRAZEinfo[DRinv_id];

    } else {
        ZSgrazeTot = 0.0;
        ZSgrowth = 0.0;
        ZSmortality = 0.0;
    }

/**
Mesozooplankton. These feed on large phytoplankton, PL.
**/
    guild = ZMguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    active_sp = (int)(bm->SP_prms[guild][active_id]);
    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp && active_sp){
        if( predcase_sp == 3 )  
            quit("Invalid predcase for ZM\n");
        else  /* All other feeding regimes */
            Eat(bm, llogfp, predcase_sp, guild, 0, ZM, &ZM_CLEAR, C_ZM, mum_ZM, KL_ZM, KU_ZM, 
              vl_ZM, ht_ZM, E_ZM, E_ZM, EDL_ZM, EDR_ZM, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZMgrazeLive);
        
        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
        }

        Invert_Activities(bm, llogfp, guild, ZM, E_ZM, EDL_ZM, EDR_ZM, PB_DL, PB_DR, 0, 0,
            p_PBwc, 0, 0, ZMgrazeLive, FDM_ZM, FDG_ZM, FDGDL_ZM, FDGDR_ZM, FDL_wc,
            DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZMgrazeTot, &ZMgrowth, &ZMreleaseNH, 
            &ZMprodnDL, &ZMprodnDR, &ZMmortality, wcLayerThick);

        bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProd[wc_id][DLdet_id] += ZMprodnDL;
        bm->DetritusProd[wc_id][DRdet_id] += ZMprodnDR;
        bm->NutsProd[wc_id][NH_id] += ZMreleaseNH;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZMreleaseNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZMprodnDL - GRAZEinfo[DLinv_id];
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZMprodnDR - GRAZEinfo[DRinv_id];

    } else {
        ZMgrazeTot = 0.0;
        ZMgrowth = 0.0;
        ZMmortality = 0.0;
    }

    if(it_count == 1){
/**
Large zooplankton. These are crustacea (e.g. krill) and other large non-gelatinous plankton.
**/
        guild = ZLguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for ZL\n");
            else  /* All other feeding regimes */
                Eat(bm, llogfp, predcase_sp, guild, 0, ZL, &ZL_CLEAR, C_ZL, mum_ZL, KL_ZL, KU_ZL, 
                    vl_ZL, ht_ZL, E_ZL, E_ZL, 0.0, EDR_ZL, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZLgrazeLive);
        
            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
            }


            Invert_Activities(bm, llogfp, guild, ZL, E_ZL, EDL_ZL, EDR_ZL, PB_DL, PB_DR, 0, 0,
                p_PBwc, 0, 0, ZLgrazeLive, FDM_ZL, FDG_ZL, FDGDL_ZL, FDGDR_ZL, FDL_wc,
                DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZLgrazeTot, &ZLgrowth, &ZLreleaseNH, 
                &ZLprodnDL, &ZLprodnDR, &ZLmortality, wcLayerThick);

            bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProd[wc_id][DLdet_id] += ZLprodnDL;
            bm->DetritusProd[wc_id][DRdet_id] += ZLprodnDR;
            bm->NutsProd[wc_id][NH_id] += ZLreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZLprodnDL;
            bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += ZLprodnDR;
            bm->NutsProdGlobal[wc_id][wc_id][NH_id] += ZLreleaseNH;

            RecycledNHglobal += ZLreleaseNH;

            /* Diagnostic information storage */
            bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZLreleaseNH;
            bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZLprodnDL - GRAZEinfo[DLinv_id];
            bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZLprodnDR - GRAZEinfo[DRinv_id];

        } else {
            ZLgrazeTot = 0.0;
            ZLgrowth = 0.0;
            ZLmortality = 0.0;
        }

/**
Gelatinous zooplankton. 
**/
        guild = ZGguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for ZG\n");
            else {  /* All other feeding regimes */
                Avail_Fish(bm, llogfp, guild, 0, bm->ZG_sn, &avail_fishfood, VERTinfo);
                PREYinfo[availfish_id] = avail_fishfood;

                Eat(bm, llogfp, predcase_sp, guild, 0, ZG, &ZG_CLEAR, C_ZG, mum_ZG, KL_ZG, KU_ZG, 
                    vl_ZG, ht_ZG, E_ZG, E_ZG, EDL_ZG, EDR_ZG, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZGgrazeLive);

                ZGgrazeFISH = GRAZEinfo[availfish_id];
                Partition_grazed_fish(bm, guild, 0, bm->ZG_sn, avail_fishfood, ZGgrazeFISH, VERTinfo, llogfp);
            }
        
            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
            }

            Invert_Activities(bm, llogfp, guild, ZG, E_ZG, EDL_ZG, EDR_ZG, PB_DL, PB_DR, 0, 0,
                p_PBwc, 0, 0, ZGgrazeLive, FDM_ZG, FDG_ZG, FDGDL_ZG, FDGDR_ZG, FDL_wc,
                DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZGgrazeTot, &ZGgrowth, &ZGreleaseNH, 
                &ZGprodnDL, &ZGprodnDR, &ZGmortality, wcLayerThick);

            bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProd[wc_id][DLdet_id] += ZGprodnDL;
            bm->DetritusProd[wc_id][DRdet_id] += ZGprodnDR;
            bm->NutsProd[wc_id][NH_id] += ZGreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZGprodnDL;
            bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += ZGprodnDR;
            bm->NutsProdGlobal[wc_id][wc_id][NH_id] += ZGreleaseNH;

            RecycledNHglobal += ZGreleaseNH;

            /* Diagnostic information storage */
            bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZGreleaseNH;
            bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZGprodnDL - GRAZEinfo[DLinv_id];
            bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZGprodnDR - GRAZEinfo[DRinv_id];

        } else {
            ZGgrazeTot = 0.0;
            ZGgrowth = 0.0;
            ZGmortality = 0.0;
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

        if((flag_sp || flagjuv_sp) && active_sp && ((bm->current_layer != 0) || waterboundary)){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for CEP\n");
            else { /* All other feeding regimes */

                /* Juvenile squid */
                if(flagjuv_sp){
                    guild = jCEPguild_id;
                    CEP_mat_pcnt = 0.0;
                    
                    Avail_Fish(bm, llogfp, guild, 0, bm->jCEP_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 0, jCEP, &CEP_CLEAR, C_jCEP, mum_jCEP, KL_CEP, KU_CEP, 
                        vl_CEP, ht_CEP, E_CEP, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        CEP_mat_pcnt, PREYinfo, GRAZEinfo, &jCEPgrazeLive);

                    jCEPgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 0, bm->jCEP_sn, avail_fishfood, jCEPgrazeFISH, VERTinfo, llogfp);

                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                    }

                    Invert_Activities(bm, llogfp, guild, jCEP, E_CEP, EDL_CEP, EDR_CEP, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, jCEPgrazeLive, FDM_CEP, FDG_CEP, FDGDL_CEP, FDGDR_CEP, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &jCEPgrazeTot, 
                        &jCEPgrowth, &jCEPreleaseNH, &jCEPprodnDL, &jCEPprodnDR, &jCEPmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += jCEPprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += jCEPprodnDR;
                    bm->NutsProd[wc_id][NH_id] += jCEPreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += jCEPprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += jCEPprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += jCEPreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = jCEPreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = jCEPprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = jCEPprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    jCEPgrazeTot = 0.0;
                    jCEPgrowth = 0.0;
                    jCEPmortality = 0.0;
                }
    
                /* Adult squid */

                if(flag_sp){
                    guild = CEPguild_id;
                    if(sp_spawn_now)
                        CEP_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
                    else
                        CEP_mat_pcnt = 0.0;
                    Avail_Fish(bm, llogfp, guild, 1, bm->CEP_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 1, aCEP, &CEP_CLEAR, C_CEP, mum_CEP, KL_CEP, KU_CEP, 
                        vl_CEP, ht_CEP, E_CEP, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        CEP_mat_pcnt, PREYinfo, GRAZEinfo, &aCEPgrazeLive);

                    aCEPgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 1, bm->CEP_sn, avail_fishfood, aCEPgrazeFISH, VERTinfo, llogfp);

                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                    }
					
                    Invert_Activities(bm, llogfp, guild, aCEP, E_CEP, EDL_CEP, EDR_CEP, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, aCEPgrazeLive, FDM_CEP, FDG_CEP, FDGDL_CEP, FDGDR_CEP, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &aCEPgrazeTot, 
                        &aCEPgrowth, &aCEPreleaseNH, &aCEPprodnDL, &aCEPprodnDR, &aCEPmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += aCEPprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += aCEPprodnDR;
                    bm->NutsProd[wc_id][NH_id] += aCEPreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += aCEPprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += aCEPprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += aCEPreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = aCEPreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = aCEPprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = aCEPprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    aCEPgrazeTot = 0.0;
                    aCEPgrowth = 0.0;
                    aCEPmortality = 0.0;
                }

                CEPgrazeTot = aCEPgrazeTot + jCEPgrazeTot;
            }
        } else {
            jCEPgrazeTot = 0.0;
            jCEPgrowth = 0.0;
            jCEPmortality = 0.0;

            aCEPgrazeTot = 0.0;
            aCEPgrowth = 0.0;
            aCEPmortality = 0.0;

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

        if((flag_sp || flagjuv_sp) && active_sp && ((bm->current_layer != 0) || waterboundary)){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for PWN\n");
            else { /* All other feeding regimes */

                /* Juvenile prawns */
                if(flagjuv_sp){
                    guild = jPWNguild_id;
                    PWN_mat_pcnt = 0.0;

                    Avail_Fish(bm, llogfp, guild, 0, bm->jPWN_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 0, jPWN, &PWN_CLEAR, C_jPWN, mum_jPWN, KL_PWN, KU_PWN, 
                        vl_PWN, ht_PWN, E_PWN, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        PWN_mat_pcnt, PREYinfo, GRAZEinfo, &jPWNgrazeLive);

                    jPWNgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 0, bm->jPWN_sn, avail_fishfood, jPWNgrazeFISH, VERTinfo, llogfp);
                    
                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                    }
                    Invert_Activities(bm, llogfp, guild, jPWN, E_PWN, EDL_PWN, EDR_PWN, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, jPWNgrazeLive, FDM_PWN, FDG_PWN, FDGDL_PWN, FDGDR_PWN, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &jPWNgrazeTot, 
                        &jPWNgrowth, &jPWNreleaseNH, &jPWNprodnDL, &jPWNprodnDR, &jPWNmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += jPWNprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += jPWNprodnDR;
                    bm->NutsProd[wc_id][NH_id] += jPWNreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += jPWNprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += jPWNprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += jPWNreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = jPWNreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = jPWNprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = jPWNprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    jPWNgrazeTot = 0.0;
                    jPWNgrowth = 0.0;
                    jPWNmortality = 0.0;                    
                }

                /* Adult squid */
                if(flag_sp){
                    guild = PWNguild_id;
                    if(sp_spawn_now)
                        PWN_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
                    else
                        PWN_mat_pcnt = 0.0;

                    Avail_Fish(bm, llogfp, guild, 1, bm->PWN_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 1, aPWN, &PWN_CLEAR, C_PWN, mum_PWN, KL_PWN, KU_PWN, 
                        vl_PWN, ht_PWN, E_PWN, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        PWN_mat_pcnt, PREYinfo, GRAZEinfo, &aPWNgrazeLive);

                    aPWNgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 1, bm->PWN_sn, avail_fishfood, aPWNgrazeFISH, VERTinfo, llogfp);
                    
                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                        if(sp < DLinv_id || sp == MBwcinv_id)
                            aPWNgrazeLive += GRAZEinfo[sp];
                    }
            
                    Invert_Activities(bm, llogfp, guild, aPWN, E_PWN, EDL_PWN, EDR_PWN, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, aPWNgrazeLive, FDM_PWN, FDG_PWN, FDGDL_PWN, FDGDR_PWN, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &aPWNgrazeTot, 
                        &aPWNgrowth, &aPWNreleaseNH, &aPWNprodnDL, &aPWNprodnDR, &aPWNmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += aPWNprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += aPWNprodnDR;
                    bm->NutsProd[wc_id][NH_id] += aPWNreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += aPWNprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += aPWNprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += aPWNreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = aPWNreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = aPWNprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = aPWNprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    aPWNgrazeTot = 0.0;
                    aPWNgrowth = 0.0;
                    aPWNmortality = 0.0;    
                }   
                
                PWNgrazeTot = aPWNgrazeTot + jPWNgrazeTot;
            }
                
        
        } else {
            jPWNgrazeTot = 0.0;
            jPWNgrowth = 0.0;
            jPWNmortality = 0.0;

            aPWNgrazeTot = 0.0;
            aPWNgrowth = 0.0;
            aPWNmortality = 0.0;

            PWNgrazeTot = 0.0;
        }
        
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
        potential_PB = mum_PB * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
            + XPB_DR * DR + small))), k_PB);
        PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
        PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);
        if(flagkdrop)
            potential_PB = mum_PB * (PB_DL * (1.0 - pow(PB_DL/(XPB_DL * DL),3.0)) 
                + PB_DR * (1.0 - pow(PB_DR/(XPB_DR * DR),3.0)));
        PBgrowth = max(0.0, potential_PB);
        PBuptakeDL = PBgrowth * PB_DL / (PB * EDL_PB + small);
        PBuptakeDR = PBgrowth * PB_DR / (PB * EDR_PB + small);
        PBmortality = (mL_sp + (1.0 - hO_PB) * mO_PB) * PB;
        PBprodnDR = (PBuptakeDL * (1.0 - EDL_PB) + PBmortality * FDM_PB) * FPB_DR;
        PBprodnDON = (PBuptakeDL * (1.0 - EDL_PB) + PBuptakeDR * (1.0 - EDR_PB) 
            + PBmortality * FDM_PB) * FPB_DON * (1.0 - FPB_DR); 
        PBreleaseNH = (PBuptakeDL * (1.0 - EDL_PB)) * (1.0 - FPB_DR - FPB_DON * (1.0 - FPB_DR))
            + PBuptakeDR * (1.0 - EDR_PB) * (1.0 - FPB_DON * (1.0 - FPB_DR))
            + PBmortality * (1.0 - FDM_PB * FPB_DR - FDM_PB * FPB_DON * (1.0 - FPB_DR));
        PBnitrif = K_nit * NH * Susp_Sed / (K_conc + small);    

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = PBreleaseNH - PBnitrif;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = - PBuptakeDL;
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = PBprodnDR - PBuptakeDR;

    } else {
        PBgrowth = 0.0;
        PBuptakeDL = 0.0;
        PBuptakeDR = 0.0;
        PBmortality = 0.0;
        PBprodnDR = 0.0;
        PBprodnDON = 0.0;
        PBreleaseNH = 0.0;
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
    em->tracerFlux[Diatom_N_i] = PLgrowth - PLlysis - bm->INVERT_PREYeaten[PLinv_id];
    em->tracerFlux[Diatom_S_i] = (PLgrowth - PLlysis - bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;

    bm->DebugFluxInfo[PLguild_id][gain_id] = PLgrowth;
    bm->DebugFluxInfo[PLguild_id][loss_id] = PLlysis - bm->INVERT_PREYeaten[PLinv_id];
/**
Small Phytoplankton in the water column
**/
    em->tracerFlux[PicoPhytopl_N_i] = PSgrowth - PSlysis - bm->INVERT_PREYeaten[PSinv_id]; 

    bm->DebugFluxInfo[PSguild_id][gain_id] = PSgrowth;
    bm->DebugFluxInfo[PSguild_id][loss_id] = PSlysis - bm->INVERT_PREYeaten[PSinv_id];
/**
Microphytobenthos in the water column
**/
    em->tracerFlux[MicroPB_N_i] = MBgrowth - MBlysis - bm->INVERT_PREYeaten[MBinv_id];
    em->tracerFlux[MicroPB_S_i] = (MBgrowth - MBlysis - bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;

    bm->DebugFluxInfo[MBguild_id][gain_id] = MBgrowth;
    bm->DebugFluxInfo[MBguild_id][loss_id] = MBlysis - bm->INVERT_PREYeaten[MBinv_id];
/**
Dinoflagellates in the water column
**/
    em->tracerFlux[DinoFlag_N_i] = DFgrowth - DFlysis - bm->INVERT_PREYeaten[DFinv_id];

    bm->DebugFluxInfo[DFguild_id][gain_id] = DFgrowth;
    bm->DebugFluxInfo[DFguild_id][loss_id] = DFlysis - bm->INVERT_PREYeaten[DFinv_id];
/**
Small zooplankton in the water column
**/
    em->tracerFlux[MicroZoo_N_i] = ZSgrowth - ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];

    bm->DebugFluxInfo[ZSguild_id][gain_id] = ZSgrowth;
    bm->DebugFluxInfo[ZSguild_id][loss_id] = ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];
/**
Mesoooplankton in the water column
**/
    em->tracerFlux[Zoo_N_i] = ZMgrowth - ZMmortality - bm->INVERT_PREYeaten[ZMinv_id];

    bm->DebugFluxInfo[ZMguild_id][gain_id] = ZMgrowth;
    bm->DebugFluxInfo[ZMguild_id][loss_id] = ZMmortality - bm->INVERT_PREYeaten[ZMinv_id];
/**
Pelagic attached bacteria in the water column
**/
    em->tracerFlux[Pelag_Bact_N_i] = PBgrowth - PBmortality - bm->INVERT_PREYeaten[PBinv_id];

    bm->DebugFluxInfo[PBguild_id][gain_id] = PBgrowth;
    bm->DebugFluxInfo[PBguild_id][loss_id] = PBmortality - bm->INVERT_PREYeaten[PBinv_id];
/**
Ammonium in water column
**/
    em->tracerFlux[NH3_i] = DONremin + DLremin + DRremin + PBreleaseNH - PBnitrif 
        + bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostNH_id] = DONremin + DLremin + DRremin + PBreleaseNH - PBnitrif;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostNH_id] = em->tracerFlux[NH3_i];
    
    bm->DebugFluxInfo[NHwcguild_id][gain_id] = DONremin + DLremin + DRremin + PBreleaseNH + bm->NutsProd[wc_id][NH_id];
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
        - DLbreak - PBuptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = - DLbreak - PBuptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDL_id] = em->tracerFlux[Lab_Det_N_i];

    bm->DebugFluxInfo[DLguild_id][gain_id] = bm->DetritusProd[wc_id][DLdet_id];
    bm->DebugFluxInfo[DLguild_id][loss_id] = bm->DetritusLost[wc_id][DLdet_id] + DLbreak + PBuptakeDL;
/**     
Refractory detritus in water column
**/
    em->tracerFlux[Ref_Det_N_i] = DLprodnDR - DRremin - DRsolDON - PBuptakeDR
        + PBprodnDR + bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[wc_id][DRdet_id];

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = DLprodnDR - DRremin - DRsolDON - PBuptakeDR + PBprodnDR;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDR_id] = em->tracerFlux[Ref_Det_N_i];

    bm->DebugFluxInfo[DRguild_id][gain_id] = DLprodnDR + PBprodnDR + bm->DetritusProd[wc_id][DRdet_id];
    bm->DebugFluxInfo[DRguild_id][loss_id] = DRremin + DRsolDON + PBuptakeDR + bm->DetritusLost[wc_id][DRdet_id];
/**
DON in water column
**/
    em->tracerFlux[DON_i] = DLsolDON + DRsolDON - DONremin + PBprodnDON;

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + PBprodnDON;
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
    em->tracerFlux[Det_Si_i] = (PLlysis + bm->INVERT_PREYeaten[PLinv_id]
        + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi * DSi;

    bm->DebugFluxInfo[DSiguild_id][gain_id] = (PLlysis + bm->INVERT_PREYeaten[PLinv_id]
        + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
    bm->DebugFluxInfo[DSiguild_id][loss_id] = r_DSi * DSi;

    
    if(it_count == 1){
/**
Carcasses in the water column
**/
        em->tracerFlux[Carrion_N_i] = bm->DetritusProd[wc_id][DCdet_id] - DCbreak 
            - bm->INVERT_PREYeaten[DCinv_id];

        bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
        bm->DebugFluxInfo[DCguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCinv_id];
/**     
Gelatinous Zooplankton in the water column
**/
        em->tracerFlux[Gelat_Zoo_N_i] = ZGgrowth - ZGmortality - ZGdead 
            - bm->INVERT_PREYeaten[ZGinv_id];

        bm->DebugFluxInfo[ZGguild_id][gain_id] = ZGgrowth;
        bm->DebugFluxInfo[ZGguild_id][loss_id] = ZGmortality + ZGdead + bm->INVERT_PREYeaten[ZGinv_id];
/**     
Large Carnivorous Zooplankton in the water column
**/
        em->tracerFlux[Carniv_Zoo_N_i] = ZLgrowth - ZLmortality - ZLdead
            - bm->INVERT_PREYeaten[ZLinv_id];

        bm->DebugFluxInfo[ZLguild_id][gain_id] = ZLgrowth;
        bm->DebugFluxInfo[ZLguild_id][loss_id] = ZLmortality + ZLdead + bm->INVERT_PREYeaten[ZLinv_id];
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
        
        em->tracerFlux[Cephalopod_N1_i] = jCEPgrowth - jCEPmortality - jCEPdead - jCEPgraze_eaten;
        em->tracerFlux[Cephalopod_N2_i] = aCEPgrowth - aCEPmortality - aCEPdead - aCEPgraze_eaten;

        bm->DebugFluxInfo[CEPguild_id][gain_id] = aCEPgrowth;
        bm->DebugFluxInfo[CEPguild_id][loss_id] = aCEPmortality + aCEPdead + aCEPgraze_eaten;
        bm->DebugFluxInfo[jCEPguild_id][gain_id] = jCEPgrowth;
        bm->DebugFluxInfo[jCEPguild_id][loss_id] = jCEPmortality + jCEPdead + jCEPgraze_eaten;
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
        
        em->tracerFlux[Prawn_N1_i] = jPWNgrowth - jPWNmortality - jPWNdead - jPWNgraze_eaten;
        em->tracerFlux[Prawn_N2_i] = aPWNgrowth - aPWNmortality - aPWNdead - aPWNgraze_eaten;

        bm->DebugFluxInfo[PWNguild_id][gain_id] = aPWNgrowth;
        bm->DebugFluxInfo[PWNguild_id][loss_id] = aPWNmortality + aPWNdead + aPWNgraze_eaten;
        bm->DebugFluxInfo[jPWNguild_id][gain_id] = jPWNgrowth;
        bm->DebugFluxInfo[jPWNguild_id][loss_id] = jPWNmortality + jPWNdead + jPWNgraze_eaten;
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
            em->localFish[CEP_Catch_FC1_i] += bm->Catch[bm->current_box][CEPcat_id][CEPmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[CEP_Catch_FC2_i] += bm->Catch[bm->current_box][CEPcat_id][CEPjig_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[CEP_Catch_FC13_i] += bm->Catch[bm->current_box][CEPcat_id][CEPtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[PWN_Catch_FC10_i] += bm->Catch[bm->current_box][PWNcat_id][PWNtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[PWN_Catch_FC25_i] += bm->Catch[bm->current_box][PWNcat_id][PWNmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[PWN_Catch_FC26_i] += bm->Catch[bm->current_box][PWNcat_id][PWNptrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[ZL_Catch_FC28_i] += bm->Catch[bm->current_box][ZLcat_id][ZLmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC3_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC9_i] += bm->Catch[bm->current_box][FPLcat_id][FPLpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC17_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC27_i] += bm->Catch[bm->current_box][FPLcat_id][FPLtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC3_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC9_i] += bm->Catch[bm->current_box][FPScat_id][FPSpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC17_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC27_i] += bm->Catch[bm->current_box][FPScat_id][FPStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC3_i] += bm->Catch[bm->current_box][FPOcat_id][FPOmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC9_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC14_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC15_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC18_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC23_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC27_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC29_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC30_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC31_i] += bm->Catch[bm->current_box][FPOcat_id][FPOnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC5_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC11_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC14_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC17_i] += bm->Catch[bm->current_box][FDDcat_id][FDDmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC19_i] += bm->Catch[bm->current_box][FDDcat_id][FDDdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC29_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC31_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC1_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC5_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC14_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC15_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC16_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC17_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC18_i] += bm->Catch[bm->current_box][FDScat_id][FDSdseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC19_i] += bm->Catch[bm->current_box][FDScat_id][FDSline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC23_i] += bm->Catch[bm->current_box][FDScat_id][FDSpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC29_i] += bm->Catch[bm->current_box][FDScat_id][FDStrap3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC30_i] += bm->Catch[bm->current_box][FDScat_id][FDSline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC31_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDB_Catch_FC14_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC15_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC18_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC23_i] += bm->Catch[bm->current_box][FDBcat_id][FDBpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC29_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC30_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC31_i] += bm->Catch[bm->current_box][FDBcat_id][FDBnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC5_i] += bm->Catch[bm->current_box][FDCcat_id][FDCnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC11_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC14_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC19_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Catch_FC14_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Catch_FC16_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC3_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC9_i] += bm->Catch[bm->current_box][FDEcat_id][FDEseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC14_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC15_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC17_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC27_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC29_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC30_i] += bm->Catch[bm->current_box][FDEcat_id][FDEline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC31_i] += bm->Catch[bm->current_box][FDEcat_id][FDEnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC5_i] += bm->Catch[bm->current_box][FDFcat_id][FDFnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC14_i] += bm->Catch[bm->current_box][FDFcat_id][FDFtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC19_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC30_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC1_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC6_i] += bm->Catch[bm->current_box][FDPcat_id][FDPnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC10_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC11_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC14_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC15_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC16_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC17_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC20_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC23_i] += bm->Catch[bm->current_box][FDPcat_id][FDPpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC26_i] += bm->Catch[bm->current_box][FDPcat_id][FDPptrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC29_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC30_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC1_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC14_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC16_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC17_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC29_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC11_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC14_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC16_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC30_i] += bm->Catch[bm->current_box][FMNcat_id][FMNline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC3_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC9_i] += bm->Catch[bm->current_box][FBPcat_id][FBPpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC17_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC27_i] += bm->Catch[bm->current_box][FBPcat_id][FBPtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC6_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC7_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC8_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC12_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC15_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC31_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC14_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC15_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC16_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC17_i] += bm->Catch[bm->current_box][FVDcat_id][FVDmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC19_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC20_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC29_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC14_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC15_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC16_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC19_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC20_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC14_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC16_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC20_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC23_i] += bm->Catch[bm->current_box][FVScat_id][FVSpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC30_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC3_i] += bm->Catch[bm->current_box][FVBcat_id][FVBmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC8_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC9_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC14_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC20_i] += bm->Catch[bm->current_box][FVBcat_id][FVBline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC23_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC27_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl6_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC29_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC31_i] += bm->Catch[bm->current_box][FVBcat_id][FVBnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC7_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC8_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC12_i] += bm->Catch[bm->current_box][FVTcat_id][FVTtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC23_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Catch_FC24_i] += bm->Catch[bm->current_box][PINcat_id][PINcull_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Catch_FC3_i] += bm->Catch[bm->current_box][SPcat_id][SPmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Catch_FC9_i] += bm->Catch[bm->current_box][SPcat_id][SPseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Catch_FC27_i] += bm->Catch[bm->current_box][SPcat_id][SPtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC6_i] += bm->Catch[bm->current_box][SHBcat_id][SHBnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC15_i] += bm->Catch[bm->current_box][SHBcat_id][SHBtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC17_i] += bm->Catch[bm->current_box][SHBcat_id][SHBmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC21_i] += bm->Catch[bm->current_box][SHBcat_id][SHBdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC6_i] += bm->Catch[bm->current_box][SHDcat_id][SHDnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC7_i] += bm->Catch[bm->current_box][SHDcat_id][SHDpline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC8_i] += bm->Catch[bm->current_box][SHDcat_id][SHDseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC21_i] += bm->Catch[bm->current_box][SHDcat_id][SHDdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Catch_FC6_i] += bm->Catch[bm->current_box][SHCcat_id][SHCnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Catch_FC21_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Catch_FC30_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC5_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC7_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC19_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC21_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC23_i] += bm->Catch[bm->current_box][SHPcat_id][SHPseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC6_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC14_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC16_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC21_i] += bm->Catch[bm->current_box][SHRcat_id][SHRline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC23_i] += bm->Catch[bm->current_box][SHRcat_id][SHRseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC31_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Catch_FC14_i] += bm->Catch[bm->current_box][SSKcat_id][SSKtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Catch_FC24_i] += bm->Catch[bm->current_box][WHBcat_id][WHBcull_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Catch_FC24_i] += bm->Catch[bm->current_box][WHTcat_id][WHTcull_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 

            /* Store discards */
            em->localFish[CEP_Discards_FC1_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[CEP_Discards_FC2_i] += bm->Discards[bm->current_box][CEPguild_id][CEPjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC3_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC4_i] += bm->Discards[bm->current_box][CEPguild_id][CEPdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC9_i] += bm->Discards[bm->current_box][CEPguild_id][CEPseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[CEP_Discards_FC10_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[CEP_Discards_FC12_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC13_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC14_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC15_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC16_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC17_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC25_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC26_i] += bm->Discards[bm->current_box][CEPguild_id][CEPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC29_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC32_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PWN_Discards_FC1_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC3_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC4_i] += bm->Discards[bm->current_box][PWNguild_id][PWNdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC10_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[PWN_Discards_FC13_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC14_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC15_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC16_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC17_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC25_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC26_i] += bm->Discards[bm->current_box][PWNguild_id][PWNptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC29_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC32_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC1_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZG_Discards_FC2_i] += bm->Discards[bm->current_box][ZGguild_id][ZGjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC9_i] += bm->Discards[bm->current_box][ZGguild_id][ZGseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZG_Discards_FC12_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC14_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC15_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZG_Discards_FC16_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC17_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC26_i] += bm->Discards[bm->current_box][ZGguild_id][ZGptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC29_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZG_Discards_FC32_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[ZL_Discards_FC1_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC2_i] += bm->Discards[bm->current_box][ZLguild_id][ZLjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC3_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC4_i] += bm->Discards[bm->current_box][ZLguild_id][ZLdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC9_i] += bm->Discards[bm->current_box][ZLguild_id][ZLseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZL_Discards_FC14_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC15_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC16_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC17_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC25_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC26_i] += bm->Discards[bm->current_box][ZLguild_id][ZLptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC28_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC29_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZL_Discards_FC32_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPL_Discards_FC1_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPL_Discards_FC2_i] += bm->Discards[bm->current_box][FPL_id][FPLjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC3_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPL_Discards_FC8_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC9_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPL_Discards_FC12_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC14_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC15_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC17_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC18_i] += bm->Discards[bm->current_box][FPL_id][FPLdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC25_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC27_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC1_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC2_i] += bm->Discards[bm->current_box][FPS_id][FPSjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC3_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPS_Discards_FC9_i] += bm->Discards[bm->current_box][FPS_id][FPSpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC12_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC14_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC15_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC17_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC25_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC26_i] += bm->Discards[bm->current_box][FPS_id][FPSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC27_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC1_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC2_i] += bm->Discards[bm->current_box][FPO_id][FPOjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC3_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPO_Discards_FC9_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC12_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC14_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC15_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC17_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC18_i] += bm->Discards[bm->current_box][FPO_id][FPOdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC23_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FPO_Discards_FC25_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC26_i] += bm->Discards[bm->current_box][FPO_id][FPOptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC27_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC29_i] += bm->Discards[bm->current_box][FPO_id][FPOtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPO_Discards_FC30_i] += bm->Discards[bm->current_box][FPO_id][FPOdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC31_i] += bm->Discards[bm->current_box][FPO_id][FPOnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDD_Discards_FC5_i] += bm->Discards[bm->current_box][FDD_id][FDDnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC10_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC11_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDD_Discards_FC13_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC14_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC16_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC17_i] += bm->Discards[bm->current_box][FDD_id][FDDmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC19_i] += bm->Discards[bm->current_box][FDD_id][FDDdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC26_i] += bm->Discards[bm->current_box][FDD_id][FDDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC29_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC30_i] += bm->Discards[bm->current_box][FDD_id][FDDdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC31_i] += bm->Discards[bm->current_box][FDD_id][FDDnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC1_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC5_i] += bm->Discards[bm->current_box][FDS_id][FDSnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC6_i] += bm->Discards[bm->current_box][FDS_id][FDSnet3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDS_Discards_FC10_i] += bm->Discards[bm->current_box][FDS_id][FDStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC11_i] += bm->Discards[bm->current_box][FDS_id][FDStrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC12_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC13_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC14_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC15_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC16_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC17_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC18_i] += bm->Discards[bm->current_box][FDS_id][FDSdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC19_i] += bm->Discards[bm->current_box][FDS_id][FDSline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC20_i] += bm->Discards[bm->current_box][FDS_id][FDSline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC23_i] += bm->Discards[bm->current_box][FDS_id][FDSpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC26_i] += bm->Discards[bm->current_box][FDS_id][FDSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC29_i] += bm->Discards[bm->current_box][FDS_id][FDStrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC30_i] += bm->Discards[bm->current_box][FDS_id][FDSline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC31_i] += bm->Discards[bm->current_box][FDS_id][FDSnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC32_i] += bm->Discards[bm->current_box][FDS_id][FDSmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDB_Discards_FC1_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC3_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDB_Discards_FC13_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC14_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC15_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC16_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC17_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC18_i] += bm->Discards[bm->current_box][FDB_id][FDBdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC20_i] += bm->Discards[bm->current_box][FDB_id][FDBdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC23_i] += bm->Discards[bm->current_box][FDB_id][FDBpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC25_i] +=bm->Discards[bm->current_box][FDB_id][FDBmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC26_i] += bm->Discards[bm->current_box][FDB_id][FDBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC27_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC29_i] += bm->Discards[bm->current_box][FDB_id][FDBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDB_Discards_FC30_i] += bm->Discards[bm->current_box][FDB_id][FDBdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC31_i] += bm->Discards[bm->current_box][FDB_id][FDBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDB_Discards_FC32_i] += bm->Discards[bm->current_box][FDB_id][FDBmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDC_Discards_FC4_i] += bm->Discards[bm->current_box][FDC_id][FDCdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC5_i] += bm->Discards[bm->current_box][FDC_id][FDCnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC10_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC11_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDC_Discards_FC13_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC14_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC15_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC16_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC19_i] += bm->Discards[bm->current_box][FDC_id][FDCdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC26_i] += bm->Discards[bm->current_box][FDC_id][FDCptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC27_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC29_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC32_i] += bm->Discards[bm->current_box][FDC_id][FDCmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDO_Discards_FC5_i] += bm->Discards[bm->current_box][FDO_id][FDOnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Discards_FC14_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Discards_FC16_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDO_Discards_FC26_i] += bm->Discards[bm->current_box][FDO_id][FDOptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Discards_FC29_i] += bm->Discards[bm->current_box][FDO_id][FDOtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC1_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDE_Discards_FC3_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC9_i] += bm->Discards[bm->current_box][FDE_id][FDEseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC14_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC15_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDE_Discards_FC17_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC18_i] += bm->Discards[bm->current_box][FDE_id][FDEdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC25_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC26_i] += bm->Discards[bm->current_box][FDE_id][FDEptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC27_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC29_i] += bm->Discards[bm->current_box][FDE_id][FDEtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC30_i] += bm->Discards[bm->current_box][FDE_id][FDEline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC31_i] += bm->Discards[bm->current_box][FDE_id][FDEnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDE_Discards_FC32_i] += bm->Discards[bm->current_box][FDE_id][FDEmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDF_Discards_FC4_i] += bm->Discards[bm->current_box][FDF_id][FDFdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC5_i] += bm->Discards[bm->current_box][FDF_id][FDFnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC6_i] += bm->Discards[bm->current_box][FDF_id][FDFnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDF_Discards_FC10_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDF_Discards_FC11_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC13_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC14_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC15_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC16_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC19_i] += bm->Discards[bm->current_box][FDF_id][FDFline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDF_Discards_FC20_i] += bm->Discards[bm->current_box][FDF_id][FDFline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC26_i] += bm->Discards[bm->current_box][FDF_id][FDFptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC29_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC30_i] += bm->Discards[bm->current_box][FDF_id][FDFline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC32_i] += bm->Discards[bm->current_box][FDF_id][FDFmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDM_Discards_FC10_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDM_Discards_FC14_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDM_Discards_FC15_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC16_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC18_i] += bm->Discards[bm->current_box][FDM_id][FDMdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC23_i] += bm->Discards[bm->current_box][FDM_id][FDMpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC29_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDM_Discards_FC30_i] += bm->Discards[bm->current_box][FDM_id][FDMdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDM_Discards_FC31_i] += bm->Discards[bm->current_box][FDM_id][FDMnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDP_Discards_FC1_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDP_Discards_FC6_i] += bm->Discards[bm->current_box][FDP_id][FDPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC10_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDP_Discards_FC11_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDP_Discards_FC14_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDP_Discards_FC15_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC16_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC17_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC20_i] += bm->Discards[bm->current_box][FDP_id][FDPline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDP_Discards_FC23_i] += bm->Discards[bm->current_box][FDP_id][FDPpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC26_i] += bm->Discards[bm->current_box][FDP_id][FDPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC29_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDP_Discards_FC30_i] += bm->Discards[bm->current_box][FDP_id][FDPline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC1_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC3_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC9_i] += bm->Discards[bm->current_box][FMM_id][FMMseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FMM_Discards_FC10_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC11_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC13_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Discards_FC14_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC16_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Discards_FC17_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC26_i] += bm->Discards[bm->current_box][FMM_id][FMMptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Discards_FC29_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FMN_Discards_FC1_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC10_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC11_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FMN_Discards_FC14_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC15_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Discards_FC16_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Discards_FC17_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC20_i] += bm->Discards[bm->current_box][FMN_id][FMNline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC26_i] += bm->Discards[bm->current_box][FMN_id][FMNptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Discards_FC29_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC30_i] += bm->Discards[bm->current_box][FMN_id][FMNline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FBP_Discards_FC1_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FBP_Discards_FC3_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FBP_Discards_FC5_i] += bm->Discards[bm->current_box][FBP_id][FBPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC9_i] += bm->Discards[bm->current_box][FBP_id][FBPpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FBP_Discards_FC13_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC14_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC16_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC17_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC25_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC26_i] += bm->Discards[bm->current_box][FBP_id][FBPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC27_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVO_Discards_FC3_i] += bm->Discards[bm->current_box][FVO_id][FVOmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVO_Discards_FC5_i] += bm->Discards[bm->current_box][FVO_id][FVOnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVO_Discards_FC6_i] += bm->Discards[bm->current_box][FVO_id][FVOnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Discards_FC7_i] += bm->Discards[bm->current_box][FVO_id][FVOpline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVO_Discards_FC8_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVO_Discards_FC12_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVO_Discards_FC14_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Discards_FC23_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVO_Discards_FC29_i] += bm->Discards[bm->current_box][FVO_id][FVOtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVO_Discards_FC31_i] += bm->Discards[bm->current_box][FVO_id][FVOnet3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVD_Discards_FC5_i] += bm->Discards[bm->current_box][FVD_id][FVDnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC13_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC14_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVD_Discards_FC15_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC16_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC17_i] += bm->Discards[bm->current_box][FVD_id][FVDmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVD_Discards_FC19_i] += bm->Discards[bm->current_box][FVD_id][FVDdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVD_Discards_FC20_i] += bm->Discards[bm->current_box][FVD_id][FVDdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC26_i] += bm->Discards[bm->current_box][FVD_id][FVDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC29_i] += bm->Discards[bm->current_box][FVD_id][FVDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVD_Discards_FC30_i] += bm->Discards[bm->current_box][FVD_id][FVDdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC32_i] += bm->Discards[bm->current_box][FVD_id][FVDmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVV_Discards_FC13_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC14_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVV_Discards_FC15_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC16_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC19_i] += bm->Discards[bm->current_box][FVV_id][FVVdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVV_Discards_FC20_i] += bm->Discards[bm->current_box][FVV_id][FVVdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC26_i] += bm->Discards[bm->current_box][FVV_id][FVVptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC3_i] += bm->Discards[bm->current_box][FVS_id][FVSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVS_Discards_FC6_i] += bm->Discards[bm->current_box][FVS_id][FVSnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVS_Discards_FC9_i] += bm->Discards[bm->current_box][FVS_id][FVSseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVS_Discards_FC11_i] += bm->Discards[bm->current_box][FVS_id][FVStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVS_Discards_FC14_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVS_Discards_FC15_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC16_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC18_i] += bm->Discards[bm->current_box][FVS_id][FVSdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC20_i] += bm->Discards[bm->current_box][FVS_id][FVSdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVS_Discards_FC23_i] += bm->Discards[bm->current_box][FVS_id][FVSpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC26_i] += bm->Discards[bm->current_box][FVS_id][FVSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC27_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC29_i] += bm->Discards[bm->current_box][FVS_id][FVStrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVS_Discards_FC30_i] += bm->Discards[bm->current_box][FVS_id][FVSdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC31_i] += bm->Discards[bm->current_box][FVS_id][FVSnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVB_Discards_FC1_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC2_i] += bm->Discards[bm->current_box][FVB_id][FVBjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC3_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVB_Discards_FC4_i] += bm->Discards[bm->current_box][FVB_id][FVBdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC5_i] += bm->Discards[bm->current_box][FVB_id][FVBnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVB_Discards_FC8_i] += bm->Discards[bm->current_box][FVB_id][FVBseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC9_i] += bm->Discards[bm->current_box][FVB_id][FVBseine3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC12_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC13_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC14_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC15_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC16_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC17_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC19_i] += bm->Discards[bm->current_box][FVB_id][FVBline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC20_i] += bm->Discards[bm->current_box][FVB_id][FVBline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVB_Discards_FC23_i] += bm->Discards[bm->current_box][FVB_id][FVBseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC26_i] += bm->Discards[bm->current_box][FVB_id][FVBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC27_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC29_i] += bm->Discards[bm->current_box][FVB_id][FVBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVB_Discards_FC31_i] += bm->Discards[bm->current_box][FVB_id][FVBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVT_Discards_FC3_i] += bm->Discards[bm->current_box][FVT_id][FVTmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVT_Discards_FC5_i] += bm->Discards[bm->current_box][FVT_id][FVTnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Discards_FC7_i] += bm->Discards[bm->current_box][FVT_id][FVTpline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVT_Discards_FC8_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVT_Discards_FC12_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVT_Discards_FC19_i] += bm->Discards[bm->current_box][FVT_id][FVTdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVT_Discards_FC23_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVT_Discards_FC27_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Discards_FC29_i] += bm->Discards[bm->current_box][FVT_id][FVTtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PIN_Discards_FC3_i] += bm->Discards[bm->current_box][PIN_id][PINmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PIN_Discards_FC5_i] += bm->Discards[bm->current_box][PIN_id][PINnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC13_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC14_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC15_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[PIN_Discards_FC24_i] += bm->Discards[bm->current_box][PIN_id][PINcull_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PIN_Discards_FC26_i] += bm->Discards[bm->current_box][PIN_id][PINptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC27_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC3_i] += bm->Discards[bm->current_box][SB_id][SBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SB_Discards_FC5_i] += bm->Discards[bm->current_box][SB_id][SBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SB_Discards_FC7_i] += bm->Discards[bm->current_box][SB_id][SBline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SB_Discards_FC8_i] += bm->Discards[bm->current_box][SB_id][SBseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SB_Discards_FC12_i] += bm->Discards[bm->current_box][SB_id][SBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SB_Discards_FC19_i] += bm->Discards[bm->current_box][SB_id][SBline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC20_i] += bm->Discards[bm->current_box][SB_id][SBline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC21_i] += bm->Discards[bm->current_box][SB_id][SBline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC23_i] += bm->Discards[bm->current_box][SB_id][SBseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SB_Discards_FC27_i] += bm->Discards[bm->current_box][SB_id][SBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC29_i] += bm->Discards[bm->current_box][SB_id][SBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SB_Discards_FC30_i] += bm->Discards[bm->current_box][SB_id][SBline5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC1_i] += bm->Discards[bm->current_box][SP_id][SPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SP_Discards_FC2_i] += bm->Discards[bm->current_box][SP_id][SPjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC3_i] += bm->Discards[bm->current_box][SP_id][SPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC5_i] += bm->Discards[bm->current_box][SP_id][SPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC6_i] += bm->Discards[bm->current_box][SP_id][SPnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SP_Discards_FC8_i] += bm->Discards[bm->current_box][SP_id][SPseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SP_Discards_FC9_i] += bm->Discards[bm->current_box][SP_id][SPseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC12_i] += bm->Discards[bm->current_box][SP_id][SPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC16_i] += bm->Discards[bm->current_box][SP_id][SPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC17_i] += bm->Discards[bm->current_box][SP_id][SPmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC23_i] += bm->Discards[bm->current_box][SP_id][SPseine3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC27_i] += bm->Discards[bm->current_box][SP_id][SPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC29_i] += bm->Discards[bm->current_box][SP_id][SPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SP_Discards_FC31_i] += bm->Discards[bm->current_box][SP_id][SPnet3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC3_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHB_Discards_FC5_i] += bm->Discards[bm->current_box][SHB_id][SHBnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHB_Discards_FC6_i] += bm->Discards[bm->current_box][SHB_id][SHBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC10_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHB_Discards_FC11_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC13_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC14_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC15_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC16_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC17_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC18_i] += bm->Discards[bm->current_box][SHB_id][SHBdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC19_i] += bm->Discards[bm->current_box][SHB_id][SHBdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC20_i] += bm->Discards[bm->current_box][SHB_id][SHBdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC21_i] += bm->Discards[bm->current_box][SHB_id][SHBdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC26_i] += bm->Discards[bm->current_box][SHB_id][SHBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC27_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC29_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC30_i] += bm->Discards[bm->current_box][SHB_id][SHBdline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC5_i] += bm->Discards[bm->current_box][SHD_id][SHDnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHD_Discards_FC6_i] += bm->Discards[bm->current_box][SHD_id][SHDnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC7_i] += bm->Discards[bm->current_box][SHD_id][SHDpline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHD_Discards_FC8_i] += bm->Discards[bm->current_box][SHD_id][SHDseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHD_Discards_FC12_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC14_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHD_Discards_FC15_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC16_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC19_i] += bm->Discards[bm->current_box][SHD_id][SHDdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC20_i] += bm->Discards[bm->current_box][SHD_id][SHDdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC21_i] += bm->Discards[bm->current_box][SHD_id][SHDdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHD_Discards_FC26_i] += bm->Discards[bm->current_box][SHD_id][SHDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC27_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC29_i] += bm->Discards[bm->current_box][SHD_id][SHDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHD_Discards_FC30_i] += bm->Discards[bm->current_box][SHD_id][SHDdline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC5_i] += bm->Discards[bm->current_box][SHC_id][SHCnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHC_Discards_FC6_i] += bm->Discards[bm->current_box][SHC_id][SHCnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC12_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC14_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHC_Discards_FC15_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC16_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC19_i] += bm->Discards[bm->current_box][SHC_id][SHCdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC21_i] += bm->Discards[bm->current_box][SHC_id][SHCdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHC_Discards_FC27_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC30_i] += bm->Discards[bm->current_box][SHC_id][SHCdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC3_i] += bm->Discards[bm->current_box][SHP_id][SHPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHP_Discards_FC5_i] += bm->Discards[bm->current_box][SHP_id][SHPnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHP_Discards_FC6_i] += bm->Discards[bm->current_box][SHP_id][SHPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC7_i] += bm->Discards[bm->current_box][SHP_id][SHPline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHP_Discards_FC12_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC19_i] += bm->Discards[bm->current_box][SHP_id][SHPline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHP_Discards_FC21_i] += bm->Discards[bm->current_box][SHP_id][SHPline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHP_Discards_FC23_i] += bm->Discards[bm->current_box][SHP_id][SHPseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHP_Discards_FC26_i] += bm->Discards[bm->current_box][SHP_id][SHPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC27_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC1_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC6_i] += bm->Discards[bm->current_box][SHR_id][SHRnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC14_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC15_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC16_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC17_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC20_i] += bm->Discards[bm->current_box][SHR_id][SHRline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC21_i] += bm->Discards[bm->current_box][SHR_id][SHRline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC23_i] += bm->Discards[bm->current_box][SHR_id][SHRseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC27_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC29_i] += bm->Discards[bm->current_box][SHR_id][SHRtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC31_i] += bm->Discards[bm->current_box][SHR_id][SHRnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC32_i] += bm->Discards[bm->current_box][SHR_id][SHRmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SSK_Discards_FC5_i] +=  bm->Discards[bm->current_box][SSK_id][SSKnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SSK_Discards_FC6_i] += bm->Discards[bm->current_box][SSK_id][SSKnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SSK_Discards_FC10_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SSK_Discards_FC11_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC12_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC13_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC14_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC15_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC16_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC18_i] += bm->Discards[bm->current_box][SSK_id][SSKseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC19_i] += bm->Discards[bm->current_box][SSK_id][SSKdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC20_i] += bm->Discards[bm->current_box][SSK_id][SSKdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC23_i] += bm->Discards[bm->current_box][SSK_id][SSKseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC26_i] += bm->Discards[bm->current_box][SSK_id][SSKptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC27_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC29_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC30_i] += bm->Discards[bm->current_box][SSK_id][SSKdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Discards_FC5_i] += bm->Discards[bm->current_box][WHB_id][WHBnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHB_Discards_FC6_i] += bm->Discards[bm->current_box][WHB_id][WHBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Discards_FC7_i] += bm->Discards[bm->current_box][WHB_id][WHBline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHB_Discards_FC10_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHB_Discards_FC14_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHB_Discards_FC19_i] += bm->Discards[bm->current_box][WHB_id][WHBline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHB_Discards_FC24_i] += bm->Discards[bm->current_box][WHB_id][WHBcull_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHB_Discards_FC27_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Discards_FC29_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHT_Discards_FC5_i] += bm->Discards[bm->current_box][WHT_id][WHTnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHT_Discards_FC6_i] += bm->Discards[bm->current_box][WHT_id][WHTnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Discards_FC8_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Discards_FC9_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHT_Discards_FC24_i] += bm->Discards[bm->current_box][WHT_id][WHTcull_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHT_Discards_FC26_i] += bm->Discards[bm->current_box][WHT_id][WHTptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Discards_FC29_i] += bm->Discards[bm->current_box][WHT_id][WHTtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHS_Discards_FC5_i] += bm->Discards[bm->current_box][WHS_id][WHSnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHS_Discards_FC6_i] += bm->Discards[bm->current_box][WHS_id][WHSnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHS_Discards_FC29_i] += bm->Discards[bm->current_box][WHS_id][WHStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WDG_Discards_FC5_i] += bm->Discards[bm->current_box][WDG_id][WDGnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WDG_Discards_FC6_i] += bm->Discards[bm->current_box][WDG_id][WDGnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WDG_Discards_FC10_i] += bm->Discards[bm->current_box][WDG_id][WDGtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WDG_Discards_FC26_i] += bm->Discards[bm->current_box][WDG_id][WDGptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[REP_Discards_FC5_i] += bm->Discards[bm->current_box][REP_id][REPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[REP_Discards_FC6_i] += bm->Discards[bm->current_box][REP_id][REPnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[REP_Discards_FC15_i] += bm->Discards[bm->current_box][REP_id][REPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC19_i] += bm->Discards[bm->current_box][REP_id][REPline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC20_i] += bm->Discards[bm->current_box][REP_id][REPline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC21_i] += bm->Discards[bm->current_box][REP_id][REPline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC26_i] += bm->Discards[bm->current_box][REP_id][REPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[REP_Discards_FC29_i] += bm->Discards[bm->current_box][REP_id][REPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[REP_Discards_FC30_i] += bm->Discards[bm->current_box][REP_id][REPline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   

            /* Recreational Catches */
            em->localFish[Tot_CEP_RecCatch_i] += bm->RecCatch[bm->current_box][CEPguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PWN_RecCatch_i] += bm->RecCatch[bm->current_box][PWNguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZG_RecCatch_i] += bm->RecCatch[bm->current_box][ZGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZL_RecCatch_i] += bm->RecCatch[bm->current_box][ZLguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPL_RecCatch_i] += bm->RecCatch[bm->current_box][FPL_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPS_RecCatch_i] += bm->RecCatch[bm->current_box][FPS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPO_RecCatch_i] += bm->RecCatch[bm->current_box][FPO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVD_RecCatch_i] += bm->RecCatch[bm->current_box][FVD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVV_RecCatch_i] += bm->RecCatch[bm->current_box][FVV_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVS_RecCatch_i] += bm->RecCatch[bm->current_box][FVS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVB_RecCatch_i] += bm->RecCatch[bm->current_box][FVB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVT_RecCatch_i] += bm->RecCatch[bm->current_box][FVT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVO_RecCatch_i] += bm->RecCatch[bm->current_box][FVO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMM_RecCatch_i] += bm->RecCatch[bm->current_box][FMM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMN_RecCatch_i] += bm->RecCatch[bm->current_box][FMN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FBP_RecCatch_i] += bm->RecCatch[bm->current_box][FBP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDD_RecCatch_i] += bm->RecCatch[bm->current_box][FDD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDS_RecCatch_i] += bm->RecCatch[bm->current_box][FDS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDB_RecCatch_i] += bm->RecCatch[bm->current_box][FDB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDC_RecCatch_i] += bm->RecCatch[bm->current_box][FDC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDE_RecCatch_i] += bm->RecCatch[bm->current_box][FDE_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDF_RecCatch_i] += bm->RecCatch[bm->current_box][FDF_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDM_RecCatch_i] += bm->RecCatch[bm->current_box][FDM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDO_RecCatch_i] += bm->RecCatch[bm->current_box][FDO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDP_RecCatch_i] += bm->RecCatch[bm->current_box][FDP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHB_RecCatch_i] += bm->RecCatch[bm->current_box][SHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHD_RecCatch_i] += bm->RecCatch[bm->current_box][SHD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHC_RecCatch_i] += bm->RecCatch[bm->current_box][SHC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHP_RecCatch_i] += bm->RecCatch[bm->current_box][SHP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHR_RecCatch_i] += bm->RecCatch[bm->current_box][SHR_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SSK_RecCatch_i] += bm->RecCatch[bm->current_box][SSK_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SB_RecCatch_i] += bm->RecCatch[bm->current_box][SB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SP_RecCatch_i] += bm->RecCatch[bm->current_box][SP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_REP_RecCatch_i] += bm->RecCatch[bm->current_box][REP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PIN_RecCatch_i] += bm->RecCatch[bm->current_box][PIN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WDG_RecCatch_i] += bm->RecCatch[bm->current_box][WDG_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHB_RecCatch_i] += bm->RecCatch[bm->current_box][WHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHT_RecCatch_i] += bm->RecCatch[bm->current_box][WHT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHS_RecCatch_i] += bm->RecCatch[bm->current_box][WHS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            
            /* Total Catches */
            em->localFish[Tot_CEP_Catch_i] += bm->totcatch[CEPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PWN_Catch_i] += bm->totcatch[PWNcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZL_Catch_i] += bm->totcatch[ZLcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPL_Catch_i] += bm->totcatch[FPLcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPS_Catch_i] += bm->totcatch[FPScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPO_Catch_i] += bm->totcatch[FPOcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVD_Catch_i] += bm->totcatch[FVDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVV_Catch_i] += bm->totcatch[FVVcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVS_Catch_i] += bm->totcatch[FVScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVB_Catch_i] += bm->totcatch[FVBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVT_Catch_i] += bm->totcatch[FVTcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVO_Catch_i] += bm->totcatch[FVOcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMM_Catch_i] += bm->totcatch[FMMcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMN_Catch_i] += bm->totcatch[FMNcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FBP_Catch_i] += bm->totcatch[FBPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDD_Catch_i] += bm->totcatch[FDDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDS_Catch_i] += bm->totcatch[FDScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDB_Catch_i] += bm->totcatch[FDBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDC_Catch_i] += bm->totcatch[FDCcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDE_Catch_i] += bm->totcatch[FDEcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDF_Catch_i] += bm->totcatch[FDFcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDM_Catch_i] += bm->totcatch[FDMcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDO_Catch_i] += bm->totcatch[FDOcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDP_Catch_i] += bm->totcatch[FDPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHB_Catch_i] += bm->totcatch[SHBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHD_Catch_i] += bm->totcatch[SHDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHC_Catch_i] += bm->totcatch[SHCcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHP_Catch_i] += bm->totcatch[SHPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHR_Catch_i] += bm->totcatch[SHRcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SSK_Catch_i] += bm->totcatch[SSKcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SB_Catch_i] += bm->totcatch[SBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SP_Catch_i] += bm->totcatch[SPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_REP_Catch_i] += bm->totcatch[REPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PIN_Catch_i] += bm->totcatch[PINcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WDG_Catch_i] += bm->totcatch[WDGcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHB_Catch_i] += bm->totcatch[WHBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHT_Catch_i] += bm->totcatch[WHTcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHS_Catch_i] += bm->totcatch[WHScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            
            /* Total Discards */
            em->localFish[Tot_CEP_Discards_i] += bm->totdiscards[CEPguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PWN_Discards_i] += bm->totdiscards[PWNguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZG_Discards_i] += bm->totdiscards[ZGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZL_Discards_i] += bm->totdiscards[ZLguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPL_Discards_i] += bm->totdiscards[FPL_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPS_Discards_i] += bm->totdiscards[FPS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FPO_Discards_i] += bm->totdiscards[FPO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVD_Discards_i] += bm->totdiscards[FVD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVV_Discards_i] += bm->totdiscards[FVV_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVS_Discards_i] += bm->totdiscards[FVS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVB_Discards_i] += bm->totdiscards[FVB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVT_Discards_i] += bm->totdiscards[FVT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVO_Discards_i] += bm->totdiscards[FVO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FMM_Discards_i] += bm->totdiscards[FMM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FMN_Discards_i] += bm->totdiscards[FMN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FBP_Discards_i] += bm->totdiscards[FBP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDD_Discards_i] += bm->totdiscards[FDD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDS_Discards_i] += bm->totdiscards[FDS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDB_Discards_i] += bm->totdiscards[FDB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDC_Discards_i] += bm->totdiscards[FDC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDE_Discards_i] += bm->totdiscards[FDE_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDF_Discards_i] += bm->totdiscards[FDF_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDM_Discards_i] += bm->totdiscards[FDM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDO_Discards_i] += bm->totdiscards[FDO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDP_Discards_i] += bm->totdiscards[FDP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHB_Discards_i] += bm->totdiscards[SHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHD_Discards_i] += bm->totdiscards[SHD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHC_Discards_i] += bm->totdiscards[SHC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHP_Discards_i] += bm->totdiscards[SHP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHR_Discards_i] += bm->totdiscards[SHR_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SSK_Discards_i] += bm->totdiscards[SSK_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SB_Discards_i] += bm->totdiscards[SB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SP_Discards_i] += bm->totdiscards[SP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_REP_Discards_i] += bm->totdiscards[REP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_PIN_Discards_i] += bm->totdiscards[PIN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WDG_Discards_i] += bm->totdiscards[WDG_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WHB_Discards_i] += bm->totdiscards[WHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WHT_Discards_i] += bm->totdiscards[WHT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WHS_Discards_i] += bm->totdiscards[WHS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            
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
     
        em->diagFlux[FunctGroupArray[ZGguild_id].prodnTracers[0]] = ZGgrowth;
        em->diagFlux[FunctGroupArray[ZLguild_id].prodnTracers[0]] = ZLgrowth;
        em->diagFlux[FunctGroupArray[ZSguild_id].prodnTracers[0]] = ZSgrowth;
        em->diagFlux[FunctGroupArray[CEPguild_id].prodnTracers[0]]= jCEPgrowth + aCEPgrowth;
        em->diagFlux[FunctGroupArray[PWNguild_id].prodnTracers[0]] = jPWNgrowth + aPWNgrowth;
        
        em->diagFlux[FunctGroupArray[ZSguild_id].GrazingTracers[0]] = ZSgrazeTot;
        em->diagFlux[FunctGroupArray[ZLguild_id].GrazingTracers[0]] = ZLgrazeTot;
        em->diagFlux[FunctGroupArray[ZGguild_id].GrazingTracers[0]] = ZGgrazeTot;
        em->diagFlux[FunctGroupArray[CEPguild_id].GrazingTracers[0]]= jCEPgrazeTot + aCEPgrazeTot;
        em->diagFlux[FunctGroupArray[PWNguild_id].GrazingTracers[0]] = jPWNgrazeTot + aPWNgrazeTot;
        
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
    
    em->diagFlux[FunctGroupArray[PLguild_id].prodnTracers[0]] = PLgrowth;
  
    em->diagFlux[FunctGroupArray[PSguild_id].prodnTracers[0]]  = PSgrowth;
    em->diagFlux[FunctGroupArray[MBguild_id].prodnTracers[0]] = MBgrowth;

    em->diagFlux[FunctGroupArray[DFguild_id].prodnTracers[0]]= DFgrowth;
    em->diagFlux[FunctGroupArray[DFguild_id].GrazingTracers[0]] = DFphagotroph;
    
    em->diagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]] = PBgrowth;
    em->diagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]] = PBuptakeDL + PBuptakeDR;

    em->diagFlux[FunctGroupArray[ZMguild_id].prodnTracers[0]] = ZMgrowth;
    em->diagFlux[FunctGroupArray[ZMguild_id].GrazingTracers[0]] = ZMgrazeTot; 


/* Temperature */
   em->localTracer[Temp_i] = H2Otemp;

/* Chl_a  */
   em->localTracer[Chl_a_i] = (chl_PL + chl_PS + chl_MB + chl_DF)/X_CHLN;

/* Recyc_N */
    em->diagFlux[Recyc_N_i] = ZMreleaseNH + ZSreleaseNH + RecycledNHglobal + 
        DLremin + DRremin + DONremin + PBreleaseNH;
    
/* MPB_PProd */
    em->diagFlux[Don_Prod_i] = DLsolDON + DRsolDON - DONremin + PBprodnDON;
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
                        wcFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol + small);
                    } else {
                        wcFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol + small);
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
  double   DIN = 0, PLmortality = 0, PSmortality = 0, chl_PL = 0, chl_PS = 0, MBgrowth = 0, OPT_IRR_MB = 0, chl_MB = 0, 
      MBmortality = 0, MBuptakeNH = 0, MBuptakeNO = 0, MBuptakeSi = 0, MBlysis = 0, DFmortality = 0, chl_DF = 0, 
      MBuptakeFe = 0;
  
  /* Define infauna names */
  double   hO_BO = 0,  BO_CLEAR = 0, BOgrazeTot = 0, BOgrazeLive = 0, BOgrowth = 0, BOmortality = 0, 
      BOreleaseNH = 0, BOprodnDL = 0, BOprodnDR = 0, hO_BD = 0, BD_CLEAR = 0, BDgrazeLive = 0, BDgrowth = 0, 
      BDmortality = 0, BDreleaseNH = 0, BDprodnDL = 0, BDprodnDR = 0, hO_BC = 0, BDgrazeTot = 0,
      BCgrazeLive = 0, BCgrowth = 0, BC_CLEAR = 0, BCmortality = 0, BCprodnDL = 0, BCprodnDR = 0, 
      BCreleaseNH = 0, BDpopn = 0, BOpopn = 0, BDgrazeDC = 0, BCgrazeTot = 0, BCgrazeDC = 0;
  
  /* Define benthic bacteria names */
  double   avail_BB = 0, hO_BB = 0, BBgrowth = 0, BBuptakeDL = 0, BBuptakeDR = 0, BBmortality = 0, BBreleaseNH = 0,
      BBprodnDR = 0, BB_DL = 0, BB_DR = 0, Adsorp_NH = 0, potential_BB = 0, BBprodnDON = 0;
  
  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DONremin = 0, DCbreak = 0, 
      DCprodnDR = 0, DCprodnDL = 0;
  
  /* Define nitrification-denitrification names */
  double   Remin = 0, ReminNet = 0, Nitrification = 0, Nitrific_eff = 0,  Denitrific_eff = 0,  
      Denitrification = 0, DRsolDON = 0; 
  
  /* Define pool = 0, flux and flag names */
  double   smFlux = 0;

  double   dummy = 0, flux_correct = 0, mL_sp = 0, DivHere = 0;

  int guild = 0, flag_sp = 0, active_sp = 0, predcase_sp = 0, sp = 0, kij = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int      inv_feed_while_spawn = 1;
  int      inv_spawn_now = 0;

  double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools

  // Added by bec to stop run time errors.
  DCprodnDL = 0;
  DCbreak = 0;
  DCprodnDR = 0;


  /* Initialise diagnostic tracer */
  if(it_count == 1){
        em->localSed[DiagNGain_i] = 0;
        em->localSed[DiagNLoss_i] = 0;
        em->localSed[DiagNFlux_i] = 0;
  }

  /* Initalise consumption, catch, detritus and nutrient flow arrays */
  for(guild=0; guild<nprey_id; guild++){
        PREYinfo[guild] = 0;
        bm->INVERT_PREYeaten[guild] = 0.0;
        if(it_count == 1)
            bm->INVERT_PREYeatenGlobal[sed_id][guild] = 0.0;
  }

  if(it_count == 1){
    for(guild=0; guild<K_num_global_nonliving; guild++){
        for(kij=0; kij<epi_id; kij++){
            bm->NutsProdGlobal[sed_id][kij][guild] = 0.0;
            bm->NutsLostGlobal[sed_id][kij][guild] = 0.0;
            bm->DetritusProdGlobal[sed_id][kij][guild] = 0.0;
            bm->DetritusLostGlobal[sed_id][kij][guild] = 0.0;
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

    OPT_IRR_MB = em->localSed[Light_Adaptn_MB_i];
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
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, MB, DIN, NH, NO, Si,
            Fe, KN_MB, KS_MB, KF_MB, IRR, KI_MB, OPT_IRR_MB, mum_MB, 1.0, KLYS_MB, 0, 0, 0,
            &MBgrowth, &MBuptakeNH, &MBuptakeNO, &MBuptakeSi, &MBuptakeFe, &MBlysis, &MBmortality, &dummy, &dummy);
        bm->NutsLost[sed_id][NH_id] += MBuptakeNH;
        bm->NutsLost[sed_id][NO_id] += MBuptakeNO;
        bm->NutsLost[sed_id][Si_id] += MBuptakeSi;
        bm->NutsLost[sed_id][Fe_id] += MBuptakeFe;
        bm->DetritusProd[sed_id][DLdet_id] += MBmortality + MBlysis;

        chl_MB = MB;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = -MBuptakeNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = MBlysis + MBmortality;

    } else {
        MBgrowth = 0.0;
        MBuptakeNH = 0.0;
        MBuptakeNO = 0.0;
        MBuptakeSi = 0.0;
        MBuptakeFe = 0.0;
        MBmortality = 0.0;
        MBlysis = 0.0;
        chl_MB = 0.0;
    }

/**
Natural Mortality
Phytoplankton suffer natural mortality in the sediment:
**/
    guild = PLguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        PLmortality = mL_sp * PL;
        bm->DetritusProd[sed_id][DLdet_id] += PLmortality;
        chl_PL = PL;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = PLmortality;

    } else {
        PLmortality = 0.0;
        chl_PL = 0.0;
    }

    guild = PSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        PSmortality = mL_sp * PS;
        bm->DetritusProd[sed_id][DLdet_id] += PSmortality;
        chl_PS = PS;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = PSmortality;

    } else {
        PSmortality = 0.0;
        chl_PS = 0.0;
    }

    guild = DFguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        DFmortality = mL_sp * DF;
        bm->DetritusProd[sed_id][DLdet_id] += DFmortality;
        chl_DF = DF;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = DFmortality;

    } else { 
        DFmortality = 0.0;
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
        if( flagBOlim )
            BOpopn = max(small, BO * (1.0 - BO / (BOmax * (area_flat + area_soft) + small)));
        else
            BOpopn = BO;

        hO_BO = Oxygen(bm->O2case, O2, KO2_BO, KO2LIM_BO, mD_BO);
        
        Prey_Avail(guild, BO, BD, BC, MB, DL, DR, DC, KDEP_BO, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
                
        if( predcase_sp == 3 )  
            quit("Invalid predcase for BO\n");
        else  /* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
            the total population size that benthic deposit feeders can grow to, as they are
            restricted to the oxygenated zone and so have a limited habitat */
            Eat(bm, llogfp, predcase_sp, guild, 0, BOpopn, &BO_CLEAR, C_BO*hO_BO, mum_BO, KL_BO, KU_BO, 
              vl_BO, ht_BO, E_BO, 0.0, EDL_BO, EDR_BO, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &BOgrazeLive);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
        }

        Invert_Activities(bm, llogfp, guild, BO, E_BO, EDL_BO, EDR_BO, 0, 0, BB_DL, BB_DR,
            0, avail_BB * p_BBben, (1.0 - hO_BO) * mO_BO, BOgrazeLive, 
            FDM_BO, FDG_BO, FDGDL_BO, FDGDR_BO, FDL_benth, 0.0, 0.0, DL, DR, PREYinfo, GRAZEinfo,
            &BOgrazeTot, &BOgrowth, &BOreleaseNH, &BOprodnDL, &BOprodnDR, &BOmortality, smLayerThick);

        bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
        bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
        bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
        bm->DetritusProd[sed_id][DLdet_id] += BOprodnDL;
        bm->DetritusProd[sed_id][DRdet_id] += BOprodnDR;
        bm->NutsProd[sed_id][NH_id] += BOreleaseNH;
                        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BOreleaseNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = BOprodnDL - GRAZEinfo[DLsedinv_id];
        bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BOprodnDR - GRAZEinfo[DRsedinv_id];

    } else {
        BOgrazeTot = 0.0;
        BOgrowth = 0.0;
        BOmortality = 0.0;
        BOreleaseNH = 0.0;
    }

    /** Benthic deposit feeders **/
    if(it_count == 1){
        guild = BDguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){
            if( flagBDlim )
                BDpopn = max(small, BD * (1.0 - BD / (BDmax * (area_flat + area_soft) + small)));
            else
                BDpopn = BD;

            hO_BD = Oxygen(bm->O2case, O2, KO2_BD, KO2LIM_BD, mD_BD);
            Prey_Avail(guild, BO, BD, BC, MB, DL, DR, DC, KDEP_BD, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
        
            if( predcase_sp == 3 )  
                quit("Invalid predcase for BD\n");
            else  /* All other feeding regimes. The term (1. - BD / BDmax) is a crowding term to limit
                the total population size that benthic deposit feeders can grow to, as they are
                restricted to the oxygenated zone and so have a limited habitat */
                Eat(bm, llogfp, predcase_sp, guild, 0, BDpopn, &BD_CLEAR, C_BD*hO_BD, mum_BD, KL_BD, KU_BD, 
                    vl_BD, ht_BD, E_BD, 0.0, EDL_BD, EDR_BD, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &BDgrazeLive);

            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[sed_id][sp] += GRAZEinfo[sp];
            }

            BDgrazeDC = GRAZEinfo[DCsedinv_id];
            BDgrazeLive += BDgrazeDC;

            Invert_Activities(bm, llogfp, guild, BD, E_BD, EDL_BD, EDR_BD, 0, 0, BB_DL, BB_DR,
                0, avail_BB * p_BBben, (1.0 - hO_BD) * mO_BD, BDgrazeLive, 
                FDM_BD, FDG_BD, FDGDL_BD, FDGDR_BD, FDL_benth, 0.0, 0.0, DL, DR, PREYinfo, 
                GRAZEinfo, &BDgrazeTot, &BDgrowth, &BDreleaseNH, &BDprodnDL, &BDprodnDR, &BDmortality, smLayerThick);

            bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProd[sed_id][DLdet_id] += BDprodnDL;
            bm->DetritusProd[sed_id][DRdet_id] += BDprodnDR;
            bm->NutsProd[sed_id][NH_id] += BDreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[sed_id][BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += BDprodnDL;
            bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += BDprodnDR;
            bm->NutsProdGlobal[sed_id][sed_id][NH_id] += BDreleaseNH;
                        
            /* Diagnostic information storage */
            bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BDreleaseNH;
            bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = BDprodnDL - GRAZEinfo[DLsedinv_id];
            bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BDprodnDR - GRAZEinfo[DRsedinv_id];

        } else {
            BDgrazeTot = 0.0;
            BDgrowth = 0.0;
            BDmortality = 0.0;
            BDreleaseNH = 0.0;
        }

        /** Carnivorous infauna **/
        guild = BCguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);

        if(flag_sp && active_sp){

            hO_BC = Oxygen(bm->O2case, O2, KO2_BC, KO2LIM_BC, mD_BC);
            Prey_Avail(guild, BO, BD, BC, MB, DL, DR, DC, KDEP_BC, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
        
            if( predcase_sp == 3 )  
                quit("Invalid predcase for BC\n");
            else  /* All other feeding regimes */
                Eat(bm, llogfp, predcase_sp, guild, 0, BC, &BC_CLEAR, C_BC*hO_BC, mum_BC, KL_BC, KU_BC, 
                    vl_BC, ht_BC, E_BC, 0.0, 0.0, 0.0, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &BCgrazeLive);

            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[sed_id][sp] += GRAZEinfo[sp];
            }

            BCgrazeDC = GRAZEinfo[DCsedinv_id];
            BCgrazeLive += BCgrazeDC;

            Invert_Activities(bm, llogfp, guild, BC, E_BC, EDL_BC, EDR_BC, 0, 0, BB_DL, BB_DR,
                0, avail_BB * p_BBben, (1.0 - hO_BC) * mO_BC, BCgrazeLive, 
                FDM_BC, FDG_BC, FDGDL_BC, FDGDR_BC, FDL_benth, 0.0, 0.0, DL, DR, PREYinfo, 
                GRAZEinfo, &BCgrazeTot, &BCgrowth, &BCreleaseNH, &BCprodnDL, &BCprodnDR, &BCmortality, smLayerThick);

            bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProd[sed_id][DLdet_id] += BCprodnDL;
            bm->DetritusProd[sed_id][DRdet_id] += BCprodnDR;
            bm->NutsProd[sed_id][NH_id] += BCreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[sed_id][BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += BCprodnDL;
            bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += BCprodnDR;
            bm->NutsProdGlobal[sed_id][sed_id][NH_id] += BCreleaseNH;
                            
            /* Diagnostic information storage */
            bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BCreleaseNH;
            bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = BCprodnDL - GRAZEinfo[DLsedinv_id];
            bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BCprodnDR - GRAZEinfo[DRsedinv_id];

        } else {
            BCgrazeTot = 0.0;
            BCgrowth = 0.0;
            BCmortality = 0.0;
        }
        
/**
Bioturbation and Bioiirigation effects of feeding 
**/
        Turbatn_contribs = KTUR_BC * BCgrazeTot + KTUR_BD * BDgrazeTot;
        Irrig_contribs = KIRR_BD * BDgrazeTot + KIRR_BC * BCgrazeTot + KIRR_BO * BOgrazeTot;
    } else {
        BDgrazeTot = 0.0;
        BDgrowth = 0.0;
        BDmortality = 0.0;
        BDreleaseNH = 0.0;
        BCgrazeTot = 0.0;
        BCgrowth = 0.0;
        BCmortality = 0.0;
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
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        hO_BB = Oxygen(1, O2, 0.0, 0.0, mD_BB);
        potential_BB = BB * mum_BB 
            * pow(max(0.0,(1.0 - BB / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small))), k_BB);
        BB_DL = BB * Bact_stim * XBB_DL * DL * hO_BB 
            / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
        BB_DR = BB * Bact_stim * XBB_DR * DR * hO_BB 
            / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
        if(flagkdrop)
            potential_BB = mum_BB * (BB_DL * (1.0 - pow(BB_DL/(XBB_DL * DL),3.0)) 
                + BB_DR * (1.0 - pow(BB_DR/(XBB_DR * DR),3.0)));
        BBgrowth = max(0.0, potential_BB);
        BBuptakeDL = BBgrowth * BB_DL / (BB * EDL_BB);
        BBuptakeDR = BBgrowth * BB_DR / (BB * EDR_BB);
        BBmortality = (mL_sp + (1.0 - hO_BB) * mO_BB) * BB;
        BBprodnDR = (BBuptakeDL * (1.0 - EDL_BB) + BBmortality * FDM_BB) * FBB_DR;  
        BBprodnDON = (BBuptakeDL * (1.0 - EDL_BB) + BBuptakeDR * (1.0 - EDR_BB) 
            + BBmortality * FDM_BB) * FBB_DON * (1.0 - FBB_DR);
        BBreleaseNH = (BBuptakeDL * (1.0 - EDL_BB)) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR))
            + BBuptakeDR * (1.0 - EDR_BB) * (1.0 - FBB_DON * (1.0 - FBB_DR))
            + BBmortality * (1.0 - FDM_BB * FBB_DR - FDM_BB * FBB_DON * (1.0 - FBB_DR));
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BBreleaseNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = - BBuptakeDL;
        bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BBprodnDR - BBuptakeDR;

    } else {
        BBgrowth = 0.0;
        BBmortality = 0.0;
        BBuptakeDL = 0.0;
        BBuptakeDR = 0.0;
        BBreleaseNH = 0.0;
        BBprodnDON = 0.0;
        BBprodnDR = 0.0;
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

    ReminNet = max((Remin + BBreleaseNH + Fben_den * (BOreleaseNH + BDreleaseNH) - MBuptakeNH), 0.0);

    Nitrific_eff = Dmax * max ( (1.0 - ReminNet * smLayerThick / R_0), 0);

    /** Nitrification = Remin * Nitrific_eff;     **/
    Nitrification = ReminNet* Nitrific_eff;

    Denitrific_eff = min (ReminNet * smLayerThick/ R_D, 1.0);

    Denitrification = Nitrification * Denitrific_eff;

    ReminNet = Remin - MBgrowth;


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
    em->sedFlux[Diatom_N_i] = - PLmortality - bm->INVERT_PREYeaten[PLinv_id];
    em->sedFlux[Diatom_S_i] = - (PLmortality + bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;

    bm->DebugFluxInfo[PLguild_id][loss_id] = PLmortality + bm->INVERT_PREYeaten[PLinv_id];

/**
Small phytoplankton in sediment
**/
    em->sedFlux[PicoPhytopl_N_i] = - PSmortality - bm->INVERT_PREYeaten[PSinv_id];

    bm->DebugFluxInfo[PSguild_id][loss_id] = PSmortality + bm->INVERT_PREYeaten[PSinv_id];

/**
Dinoflagellates in sediment
**/ 
    em->sedFlux[DinoFlag_N_i] = - DFmortality - bm->INVERT_PREYeaten[DFinv_id];

    bm->DebugFluxInfo[DFguild_id][loss_id] = DFmortality + bm->INVERT_PREYeaten[DFinv_id];

/**
Microphytobenthos in sediment
**/
    em->sedFlux[MicroPB_N_i] = MBgrowth - MBlysis - MBmortality - bm->INVERT_PREYeaten[MBinv_id];
    em->sedFlux[MicroPB_S_i] = (MBgrowth - MBlysis - MBmortality - bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;

    bm->DebugFluxInfo[MBguild_id][gain_id] = MBgrowth;
    bm->DebugFluxInfo[MBguild_id][loss_id] = MBlysis + MBmortality + bm->INVERT_PREYeaten[MBinv_id];
/**
Bacteria in the sediment
**/
    em->sedFlux[Sed_Bact_N_i] = BBgrowth - BBmortality - bm->INVERT_PREYeaten[BBinv_id];

    if( em->sedFlux[Sed_Bact_N_i] > BBthresh)
        em->sedFlux[Sed_Bact_N_i] = em->sedFlux[Sed_Bact_N_i] * BBdamp;

    bm->DebugFluxInfo[BBguild_id][gain_id] = BBgrowth;
    bm->DebugFluxInfo[BBguild_id][loss_id] = BBmortality + bm->INVERT_PREYeaten[BBinv_id];

/**
Meiobenthos in the sediment
**/
    em->sedFlux[Meiobenth_N_i] = BOgrowth - BOmortality - bm->INVERT_PREYeaten[BOinv_id];

    bm->DebugFluxInfo[BOguild_id][gain_id] = BOgrowth;
    bm->DebugFluxInfo[BOguild_id][loss_id] = BOmortality + bm->INVERT_PREYeaten[BOinv_id];

/**
Deposit feeders in the sediment
**/
    if(it_count == 1){
        em->sedFlux[Deposit_Feeder_N_i] = BDgrowth - BDmortality - bm->INVERT_PREYeaten[BDinv_id];

        bm->DebugFluxInfo[BDguild_id][gain_id] = BDgrowth;
        bm->DebugFluxInfo[BDguild_id][loss_id] = BDmortality + bm->INVERT_PREYeaten[BDinv_id];

/**
Infaunal carnivores in the sediment
**/
        em->sedFlux[Benthic_Carniv_N_i] = BCgrowth - BCmortality - bm->INVERT_PREYeaten[BCinv_id];

        bm->DebugFluxInfo[BCguild_id][gain_id] = BCgrowth;
        bm->DebugFluxInfo[BCguild_id][loss_id] = BCmortality + bm->INVERT_PREYeaten[BCinv_id];
    }
/**
Ammonium in sediment
**/
    em->sedFlux[NH3_i] =  Remin - Nitrification + BBreleaseNH 
        + bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = Remin - Nitrification + BBreleaseNH;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostNHsed_id] = em->sedFlux[NH3_i];

    bm->DebugFluxInfo[NHsedguild_id][gain_id] = Remin + BBreleaseNH + bm->NutsProd[sed_id][NH_id];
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
        - bm->DetritusLost[sed_id][DLdet_id] - DLbreak - BBuptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = - DLbreak - BBuptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDLsed_id] = em->sedFlux[Lab_Det_N_i];

    bm->DebugFluxInfo[DLsedguild_id][gain_id] = bm->DetritusProd[sed_id][DLdet_id];
    bm->DebugFluxInfo[DLsedguild_id][loss_id] = bm->DetritusLost[sed_id][DLdet_id] + DLbreak + BBuptakeDL;

/**
Carrion in sediment
**/
    if(it_count == 1)
        em->sedFlux[Carrion_N_i] = - DCbreak - bm->INVERT_PREYeaten[DCsedinv_id];

    bm->DebugFluxInfo[DCsedguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCsedinv_id];
/**
Refractory detritus in sediment
**/
    em->sedFlux[Ref_Det_N_i] = DLprodnDR - DRremin - DRsolDON - BBuptakeDR
        + BBprodnDR + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[sed_id][DRdet_id];

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = DLprodnDR - DRremin - DRsolDON - BBuptakeDR + BBprodnDR;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDRsed_id] = em->sedFlux[Ref_Det_N_i];

    bm->DebugFluxInfo[DRsedguild_id][gain_id] = DLprodnDR + BBprodnDR + bm->DetritusProd[sed_id][DRdet_id];
    bm->DebugFluxInfo[DRsedguild_id][loss_id] = DRremin + DRsolDON + BBuptakeDR + bm->DetritusLost[sed_id][DRdet_id];

/**
DON in water or sediment
**/
    em->sedFlux[DON_i] = DLsolDON + DRsolDON - DONremin + BBprodnDON;   

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + BBprodnDON;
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
    em->sedFlux[Det_Si_i] = (PLmortality + bm->INVERT_PREYeaten[PLinv_id]
        + MBmortality + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi*DSi;

    bm->DebugFluxInfo[DSisedguild_id][gain_id] = (PLmortality + bm->INVERT_PREYeaten[PLinv_id]
        + MBmortality + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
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
    em->localSed[Chl_a_i] = (chl_PL + chl_PS + chl_MB + chl_DF) / X_CHLN;

    if(it_count == 1){
        em->localDiag[DivCount_i] += DivHere;
    }

    em->localDiag[PercentDenitri_i] =  Nitrific_eff * Denitrific_eff * 100.0;
    em->localDiag[Nitrif_eff_i] = Nitrific_eff;
    em->localDiag[Denitrif_eff_i] = Denitrific_eff;

    em->diagFlux[Don_Prod_i] = DLsolDON + DRsolDON - DONremin;  


    
    em->diagFlux[FunctGroupArray[MBguild_id].prodnTracers[0]] = MBgrowth;
    em->diagFlux[FunctGroupArray[BBguild_id].prodnTracers[0]] = BBgrowth;
    em->diagFlux[FunctGroupArray[BBguild_id].GrazingTracers[0]] = BBuptakeDL + BBuptakeDR;
    em->diagFlux[FunctGroupArray[BOguild_id].prodnTracers[0]] = BOgrowth;
    em->diagFlux[FunctGroupArray[BOguild_id].GrazingTracers[0]] = BOgrazeTot;
    
    if( it_count == 1 ){        
        em->diagFlux[FunctGroupArray[BDguild_id].prodnTracers[0]] = BDgrowth;
        em->diagFlux[FunctGroupArray[BDguild_id].GrazingTracers[0]] = BDgrazeTot;        
        em->diagFlux[FunctGroupArray[BCguild_id].prodnTracers[0]] = BCgrowth;
        em->diagFlux[FunctGroupArray[BCguild_id].GrazingTracers[0]] = BCgrazeTot;        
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
	  DRsed = 0, DCsed = 0, BFS = 0, BFD = 0, DINs = 0, BFF = 0, jPWN = 0, aPWN = 0, PWN = 0, BO = 0, 
	  MBsed = 0, PLsed = 0, PSsed = 0, DF = 0, DFsed = 0, Fe = 0;

  /* Define nutrient and primary producer names */
  double   SGgrowth = 0, SGuptakeNH = 0, SGuptakeNO = 0, MAmortality = 0, SGmortality = 0, 
	  p_MAcover = 0, p_SGcover = 0, MAtoDL = 0, MAdead = 0, SGtoDL = 0, SGdead = 0, MBtoDL = 0, MBdead = 0, 
	  MAgrowth = 0, MAuptakeNH = 0, MAuptakeNO = 0, p_MBcover = 0, avail_PS = 0, avail_PL = 0, avail_DF = 0;

  /* Define Filter feeder names */
  double   Crwd_Effect = 0, BFStoDL = 0, BFSdead = 0, BFSgrazeTot = 0, BFSgrazeLive = 0, BFStransDR = 0, NumBFS = 0, 
	   BFSgrowth = 0, BFSmortality = 0, x_BFS = 0, BFSreleaseNH = 0, BFSprodnDL = 0, hO_BFS = 0, BFSprodnDR = 0, 
	   BFDgrazeLive = 0, BFDtransDR = 0, BFD_CLEAR = 0, BFDgrazeTot = 0, NumBFD = 0, BFDgrowth = 0, BFDmortality = 0, 
	   x_BFD = 0, BFDreleaseNH = 0, BFDprodnDL = 0, BFS_CLEAR = 0, hO_BFD = 0, BFDtoDL = 0, BFDdead = 0, BFDprodnDR = 0, 
	   p_BFScover = 0, p_BFDcover = 0, p_BFFcover = 0, BFFtoDL = 0, BFFdead = 0, NumBFF = 0, x_BFF = 0,
	   BFFgrazeLive = 0, BFFtransDR = 0, BFFgrazeTot = 0, BFFgrowth = 0, BFFmortality = 0, BFFreleaseNH = 0, 
	   BFFprodnDL = 0, BFFprodnDR = 0, BFSpopn = 0, BFFpopn = 0, BFDpopn = 0;
  
  /* Define macro- and mega-zoobenthos names */
  double   BMDtoDL = 0, BMDdead = 0, hO_BMS = 0, hO_BMD = 0, BMSgrazeLive = 0, BMSgrowth = 0, BMSgrazeTot = 0,
	   BMSmortality = 0, BMSreleaseNH = 0, BMSprodnDL = 0, BMSprodnDR = 0, BMStoDL = 0, BMDgrazeFISH = 0,
	   BMLmortality = 0, BMLgrazeTot = 0, BMSdead = 0, BMLgrazeLive = 0, BMLgrowth = 0, 
	   hO_BML = 0, BMLreleaseNH = 0, BMLprodnDL = 0, BMLprodnDR = 0, BMLtoDL = 0, BMLdead = 0, 
	   BMDgrazeLive = 0, BMDgrowth = 0, BMDmortality = 0, BMDgrazeTot = 0,
	   BMDreleaseNH = 0, BMDprodnDL = 0, BMDprodnDR = 0, BMDgrazeDCsed = 0,
	   BMD_CLEAR = 0, BMS_CLEAR = 0, BML_CLEAR = 0, BMLgrazeFISH = 0, BMSgrazeFISH = 0;

  /* Define prawn names */
  double   PWN_CLEAR = 0, jPWNgrazeLive = 0, aPWNgrazeLive = 0, jPWNgrowth = 0, jPWNmortality = 0, PWNgrazeTot = 0,
	  jPWNreleaseNH = 0, jPWNprodnDL = 0, jPWNprodnDR = 0, aPWNgrowth = 0, aPWNmortality = 0, aPWNreleaseNH = 0, 
	  aPWNprodnDR = 0, aPWNprodnDL = 0, jPWNgraze_eaten = 0, aPWNgraze_eaten = 0, jPWNgrazeTot = 0, aPWNgrazeTot = 0,
	  PWN_mat_pcnt = 0, jPWNgrazeFISH = 0, aPWNgrazeFISH = 0;

  /* Define cephalopod names */
  double   jCEPgrazeTot = 0, aCEPgrazeTot = 0, CEPgrazeTot = 0, CEP_CLEAR = 0, jCEPprodnDL = 0,
	  jCEPgrazeLive = 0, jCEPgrowth = 0, jCEPmortality = 0, aCEPgrazeLive = 0, aCEPgrowth = 0, aCEPmortality = 0, 
	  jCEPgrazeFISH = 0, aCEPgrazeFISH = 0, jCEPgraze_eaten = 0, aCEPgraze_eaten = 0, jCEPreleaseNH = 0, 
	  jCEPprodnDR = 0, aCEPreleaseNH = 0, aCEPprodnDL = 0, aCEPprodnDR = 0, CEP_mat_pcnt = 0;

  /* Define herbivorous grazer names */
  double   BG_CLEAR = 0, hO_BG = 0, BGgrazeLive = 0, BGgrowth = 0, BGmortality = 0, BGreleaseNH = 0, BGprodnDL = 0, 
	  BGprodnDR = 0, BGtoDL = 0, BGdead = 0, BGgrazeTot = 0, BGpopn = 0, BGgrazePSsed = 0, 
	  BGgrazePLsed = 0, BGgrazeDFsed = 0;
  
  /* Define infauna names */
  double   BCtoDL = 0, BCdead = 0, BDtoDL = 0, BDdead = 0;

  /* Define fish and eating activity names */
  double   avail_fishfood = 0;

  /* Define bacteria names */
  double   PB_DL = 0, PB_DR = 0, BB_DL = 0, BB_DR = 0, hO_BB = 0, avail_BB = 0;
  
  /* Define detritus names */
  double   DLscale = 0, DRscale = 0, sDLscale = 0, sDRscale = 0, sDCscale = 0;
  
  /* Define habitat modification names */
  double   end_date = 0, BEDmultA = 0, BEDmultB = 0, BEDstart = 0, BEDperiod = 0, dummy = 0,
	  depth_scalar = 0, area_hab = 0, sp_likeREEF = 0, sp_likeFLAT = 0, sp_likeSOFT = 0;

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
	  fished_chrt = 0, flagimposecatch = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int	   ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;
  //int	   smdiagstartvar = diagstartvar - numwcvar;

  int	   inv_feed_while_spawn = 1;
  int	   inv_spawn_now = 0;

  double   inv_mat_pcnt = 0.0;	// As want all to spawn as included in growth for invertebrate pools
  int 		fgIndex, cohort;

	/* Set pointers to sediment and epibenthic cells */
	
/*******************************************************************************/
	/* Set initial tracer values - note vertebrate values are set when
	   WaterColumnBox are called 
	*/
	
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

	/* run water column bottom cell */
	WaterColumnBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	/* run top sediment cell */
	SedimentBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	if(verbose > 1)
		fprintf(llogfp,"Epibenthic processes running now (it_count = %d)\n", it_count);
	
	for(guild=0; guild<nvertsp; guild++){
		for(kij=0; kij<bm->K_num_cohorts; kij++){
		  	/* Set amount eaten to zero for fish groups (as already used in WaterColumnBox()*/
			VERTdead[guild][kij] = 0.0;
			/* Initalise consumption, catch, detritus and nutrient flow arrays */
			bm->VERT_PREYeaten[guild][kij] = 0.0;
		}
	}

	for(guild=0; guild<nprey_id; guild++){
		PREYinfo[guild] = 0;
		bm->INVERT_PREYeaten[guild] = 0.0;
		if(it_count == 1)
			bm->INVERT_PREYeatenGlobal[epi_id][guild] = 0.0;
	}

	if(it_count == 1){
		for(guild=0; guild<K_num_global_nonliving; guild++){
			for(kij=0; kij<epi_id; kij++){
				bm->NutsProdGlobal[epi_id][kij][guild] = 0.0;
				bm->NutsLostGlobal[epi_id][kij][guild] = 0.0;
				bm->DetritusProdGlobal[epi_id][kij][guild] = 0.0;
				bm->DetritusLostGlobal[epi_id][kij][guild] = 0.0;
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
		/* Shallow benthic filter feeders */
		guild = BFSguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BFS, &BFSdead, &BFSdeadglobal, smLayerThick);

		/* Other benthic filter feeders */
		guild = BFFguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BFF, &BFFdead, &BFFdeadglobal, smLayerThick);

		/* Deep benthic filter feeders */
		guild = BFDguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BFD, &BFDdead, &BFDdeadglobal, smLayerThick);

		/* Benthic grazers */
		guild = BGguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BG, &BGdead,  NULL, smLayerThick);
		
		/* Megazoobenthos */
		guild = BMLguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BML, &BMLdead, NULL, smLayerThick);
		
		/* Shallow macrozoobenthos */
		guild = BMSguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BMS, &BMSdead, NULL, smLayerThick);
        
		/* Deep macrozoobenthos */
		guild = BMDguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BMD, &BMDdead,  NULL, smLayerThick);
		
		/* Microphytobenthos */
		guild = MBguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, MB, &MBdead, NULL, 1.0);

		/* Carnivorous infauna */
		guild = BCguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BC, &BCdead, NULL, 1.0);

		/* Deposit feeders */
		guild = BDguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, BD, &BDdead, NULL, 1.0);

		/* Macroalgae */
		guild = MAguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, MA, &MAdead, &MAdeadglobal, smLayerThick);

		/* Seagrass */
		guild = SGguild_id;
        updateCatchNew(bm, llogfp, guild, maxdeep, totaldeep, nz, SG, &SGdead, &SGdeadglobal, smLayerThick);

	} else {

		/* Reset if no fishing on or at finer time scale */
		BFSdead = 0.0;
		BFFdead = 0.0;
		BFDdead = 0.0;
		BGdead = 0.0;
		BMLdead = 0.0;
		BMSdead = 0.0;
		BMDdead = 0.0;
		MBdead = 0.0;
		BCdead = 0.0;
		BDdead = 0.0;
		MAdead = 0.0;
		SGdead = 0.0;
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
		sp_likeREEF = bm->HABITATlike[guild][0][REEFcover_id];
		sp_likeFLAT = bm->HABITATlike[guild][0][FLATcover_id];
		sp_likeSOFT = bm->HABITATlike[guild][0][SOFTcover_id];

		area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] + 
			sp_likeFLAT * area_flat * BED_scale[flat_id] + 
			sp_likeSOFT * area_soft * BED_scale[soft_id];

		Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, MA, DIN, NH, NO, 0, 0,
			KN_MA, 1, 1, IRR, KI_MA, 1, mum_MA, 1.0, 0, mS_MA * surf_stress, MAmax, 
			area_hab, &MAgrowth, &MAuptakeNH, &MAuptakeNO, &dummy, &dummy, &dummy, &MAmortality, &dummy, &dummy);
		bm->NutsLost[wc_id][NH_id] += MAuptakeNH / wcLayerThick;
		bm->NutsLost[wc_id][NO_id] += MAuptakeNO / wcLayerThick;
		bm->DetritusProd[wc_id][DLdet_id] += MAmortality / wcLayerThick;

		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = -MAuptakeNH / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = MAmortality / wcLayerThick;
	
	} else {
		MAgrowth = 0.0;
		MAuptakeNH = 0.0;
		MAuptakeNO = 0.0;
		MAmortality = 0.0;
	}

/**
Seagrass get nutrients from the top sediment layer:
**/
	DINs = NOs + NHs + small; // Note add small so as notm dividing by zero at any point
/**
Nutrient limitation allows for N limitation and calculate uptake of NO3, NH4.
Seagrasses are thought to be adversely affected by high nutrient levels,
possibly through the growth of epiphytic algae. This is represented simply
here by including a mortality term proportional to water column DIN.
**/
	guild = SGguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	if(flag_sp){
		sp_likeREEF = bm->HABITATlike[guild][0][REEFcover_id];
		sp_likeFLAT = bm->HABITATlike[guild][0][FLATcover_id];
		sp_likeSOFT = bm->HABITATlike[guild][0][SOFTcover_id];

		area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] + 
			sp_likeFLAT * area_flat * BED_scale[flat_id] + 
			sp_likeSOFT * area_soft * BED_scale[soft_id];

		Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, SG, DINs, NHs, NOs, 0, 0, 
			KN_SG, 1, 1, IRR, KI_SG, 1, mum_SG, 1.0, 0, mS_SG * DIN, SGmax, 
			area_hab, &SGgrowth, &SGuptakeNH, &SGuptakeNO, &dummy, &dummy, &dummy, &SGmortality, &dummy, &dummy);
		bm->NutsLost[sed_id][NH_id] += SGuptakeNH / (smLayerThick * sporosity);
		bm->NutsLost[sed_id][NO_id] += SGuptakeNO / (smLayerThick * sporosity);
		bm->DetritusProd[sed_id][DLdet_id] += SGmortality / smLayerThick;

		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = -SGuptakeNH / (smLayerThick * sporosity);
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = SGmortality / smLayerThick;
					
	} else {
		SGgrowth = 0.0;
		SGuptakeNH = 0.0;
		SGuptakeNO = 0.0;
		SGmortality = 0.0;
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
		sp_likeREEF = bm->HABITATlike[guild][0][REEFcover_id];
		sp_likeFLAT = bm->HABITATlike[guild][0][FLATcover_id];
		sp_likeSOFT = bm->HABITATlike[guild][0][SOFTcover_id];

		area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] + 
			sp_likeFLAT * area_flat * BED_scale[flat_id] + 
			sp_likeSOFT * area_soft * BED_scale[soft_id];

		if(!flagBFlim){
			BFSpopn = max(small, BFS * (1.0 - BFS / (BFSmax * area_hab + small)));
		} else {
			NumBFS = BFS - BFS_low * area_hab;
			if( NumBFS > 0.0 ) {
				x_BFS = NumBFS*MichMent(NumBFS, BFS_sat * area_hab);
				Crwd_Effect = 1.0 - MichMent(x_BFS, BFSthresh * area_hab);
			} else
				Crwd_Effect = 1.0;
			BFSpopn = BFS;
		}
		
		hO_BFS = Oxygen(bm->O2case, O2, KO2_BFS, KO2LIM_BFS, mD_BFS);
		Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BFS, sDLscale, 1.0, 1.0, 
			PREYinfo, &avail_BB);
		
		if( predcase_sp == 3 )  
			quit("Invalid predcase for BFS\n");
		else  /* All other feeding regimes */
			Eat(bm, llogfp, predcase_sp, guild, 0, BFSpopn, &BFS_CLEAR, C_BFS*hO_BFS*Crwd_Effect, mum_BFS, 
				KL_BFS, KU_BFS, vl_BFS, ht_BFS, E_BFS, E_BFS, EDL_BFS, 0.0, KDEP_BFS, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BFSgrazeLive);

		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
		}

		/** BFS also take up DR, leading to transfer to the bay bed  **/
		BFStransDR  = DR * BFS_CLEAR * k_trans;

		/**
		Natural mortality.- Benthic filter feeders suffer quadratic mortality:
		Production of detritus, release of NH3 - Benthic feeders produce both NH3 and
		labile detritus. There are different fractions for feeding on labile detritus.
		**/

		Invert_Activities(bm, llogfp, guild, BFS, E_BFS, EDL_BFS, EDR_BFS, PB_DL, PB_DR, BB_DL, BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_BFS) * mO_BFS, BFSgrazeLive,
			FDM_BFS, FDG_BFS, FDGDL_BFS, FDGDR_BFS, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, &BFSgrazeTot, &BFSgrowth, &BFSreleaseNH, &BFSprodnDL, 
			&BFSprodnDR, &BFSmortality, KDEP_BFS);

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id] += BFSprodnDL;
		bm->DetritusProd[sed_id][DRdet_id] += BFSprodnDR;
		bm->NutsProd[wc_id][NH_id] += BFSreleaseNH;
	
		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = BFSreleaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id] - BFStransDR / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BFSprodnDL - GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BFSprodnDR - GRAZEinfo[DRsedinv_id] + BFStransDR / wcLayerThick;

	} else {
		BFSgrazeTot = 0.0;
		BFSgrowth = 0.0;		
		BFSmortality = 0.0;
		BFStransDR = 0.0;
	}

	/** Other filter feeders **/
	guild = BFFguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	active_sp = (int)(bm->SP_prms[guild][active_id]);
	predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
	if(flag_sp && active_sp && (current_depth <= Bmindepth)){
		sp_likeREEF = bm->HABITATlike[guild][0][REEFcover_id];
		sp_likeFLAT = bm->HABITATlike[guild][0][FLATcover_id];
		sp_likeSOFT = bm->HABITATlike[guild][0][SOFTcover_id];

		area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] + 
			sp_likeFLAT * area_flat * BED_scale[flat_id] + 
			sp_likeSOFT * area_soft * BED_scale[soft_id];

		if(!flagBFlim){
			BFFpopn = max(small, BFF * (1.0 - BFF / (BFFmax * area_hab + small)));
		} else {
			NumBFF = BFF - BFF_low * area_hab;
			if( NumBFF > 0.0 ) {
				x_BFF = NumBFF*MichMent(NumBFF, BFF_sat * area_hab);
				Crwd_Effect = 1.0 - MichMent(x_BFF, BFFthresh * area_hab);
			} else
				Crwd_Effect = 1.0;
			BFFpopn = BFF;
		}

		hO_BFF = Oxygen(bm->O2case, O2, KO2_BFF, KO2LIM_BFF, mD_BFF);
		Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BFF, sDLscale, 1.0, 1.0, 
			PREYinfo, &avail_BB);
		
		if( predcase_sp == 3 )  
			quit("Invalid predcase for BFF\n");
		else  /* All other feeding regimes */
			Eat(bm, llogfp, predcase_sp, guild, 0, BFFpopn, &BFF_CLEAR, C_BFF*hO_BFF*Crwd_Effect, mum_BFF, 
				KL_BFF, KU_BFF, vl_BFF, ht_BFF, E_BFF, E_BFF, EDL_BFF, 0.0, KDEP_BFF, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BFFgrazeLive);

		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
		}

		/** BFF also take up DR, leading to transfer to the sediment bed  **/
		BFFtransDR  = DR * BFF_CLEAR;

		Invert_Activities(bm, llogfp, guild, BFF, E_BFF, EDL_BFF, EDR_BFF, PB_DL, PB_DR, BB_DL, BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_BFF) * mO_BFF, BFFgrazeLive,
			FDM_BFF, FDG_BFF, FDGDL_BFF, FDGDR_BFF, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, &BFFgrazeTot, &BFFgrowth, &BFFreleaseNH, &BFFprodnDL, 
			&BFFprodnDR, &BFFmortality, KDEP_BFF);

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id] += BFFprodnDL;
		bm->DetritusProd[sed_id][DRdet_id] += BFFprodnDR;
		bm->NutsProd[wc_id][NH_id] += BFFreleaseNH;
	
		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = BFFreleaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id] - BFFtransDR / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BFFprodnDL - GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BFFprodnDR - GRAZEinfo[DRsedinv_id] + BFFtransDR / wcLayerThick;
	

	} else {
		BFFgrazeTot = 0.0;
		BFFgrowth = 0.0;		
		BFFmortality = 0.0;
		BFFtransDR = 0.0;
	}	

	/** Deep water filter feeders **/
	guild = BFDguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	active_sp = (int)(bm->SP_prms[guild][active_id]);
	predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
	if(flag_sp && active_sp && (current_depth <= Bmindepth)){
		sp_likeREEF = bm->HABITATlike[guild][0][REEFcover_id];
		sp_likeFLAT = bm->HABITATlike[guild][0][FLATcover_id];
		sp_likeSOFT = bm->HABITATlike[guild][0][SOFTcover_id];

		area_hab = sp_likeREEF * area_reef * BED_scale[reef_id] + 
			sp_likeFLAT * area_flat * BED_scale[flat_id] + 
			sp_likeSOFT * area_soft * BED_scale[soft_id];

		if(!flagBFlim){
			BFDpopn = max(small, BFD * (1.0 - BFD / (BFDmax * area_hab + small)));
		} else {
			NumBFD = BFD - BFD_low * area_hab;
			if( NumBFD > 0.0 ) {
				x_BFD = NumBFD*MichMent(NumBFD, BFD_sat * area_hab);
				Crwd_Effect = 1.0 - MichMent(x_BFD, BFDthresh * area_hab);
			} else
				Crwd_Effect = 1.0;
			BFDpopn = BFD;
		}

		hO_BFD = Oxygen(bm->O2case, O2, KO2_BFD, KO2LIM_BFD, mD_BFD);
		Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BFD, sDLscale, 1.0, 1.0, 
			PREYinfo, &avail_BB);
		
		if( predcase_sp == 3 )  
			quit("Invalid predcase for BFD\n");
		else  /* All other feeding regimes */
			Eat(bm, llogfp, predcase_sp, guild, 0, BFDpopn, &BFD_CLEAR, C_BFD*hO_BFD*Crwd_Effect, mum_BFD, 
				KL_BFD, KU_BFD, vl_BFD, ht_BFD, E_BFD, E_BFD, EDL_BFD, 0.0, KDEP_BFD, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BFDgrazeLive);

		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
		}

		/** BFD also take up DR, leading to transfer to the sediment bed  **/
		BFDtransDR  = DR * BFD_CLEAR;

		Invert_Activities(bm, llogfp, guild, BFD, E_BFD, EDL_BFD, EDR_BFD, PB_DL, PB_DR, BB_DL, BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_BFD) * mO_BFD, BFDgrazeLive,
			FDM_BFD, FDG_BFD, FDGDL_BFD, FDGDR_BFD, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, &BFDgrazeTot, &BFDgrowth, &BFDreleaseNH, &BFDprodnDL, 
			&BFDprodnDR, &BFDmortality, KDEP_BFD);

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id] += BFDprodnDL;
		bm->DetritusProd[sed_id][DRdet_id] += BFDprodnDR;
		bm->NutsProd[wc_id][NH_id] += BFDreleaseNH;
	
		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNH_id] = BFDreleaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id] - BFDtransDR / wcLayerThick;
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BFDprodnDL - GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BFDprodnDR - GRAZEinfo[DRsedinv_id] + BFDtransDR / wcLayerThick;

	} else {
		BFDgrazeTot = 0.0;
		BFDgrowth = 0.0;		
		BFDmortality = 0.0;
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
			Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BML, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);

			if( predcase_sp == 3 )  
				quit("Invalid predcase for BML\n");
			else { /* All other feeding regimes */
				Avail_Fish(bm, llogfp, guild, 0, bm->BML_sn, &avail_fishfood, VERTinfo);
				PREYinfo[availfish_id] = avail_fishfood;

				Eat(bm, llogfp, predcase_sp, guild, 0, BML, &BML_CLEAR, C_BML*hO_BML, mum_BML, 
					KL_BML, KU_BML, vl_BML, ht_BML, E_BML, 0.0, EDL_BML, 0.0, KDEP_BML, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BMLgrazeLive);

				BMLgrazeFISH = GRAZEinfo[availfish_id];
				Partition_grazed_fish(bm, guild, 0, bm->BML_sn, avail_fishfood, BMLgrazeFISH, VERTinfo, llogfp);

			}

			for(sp=0; sp<nprey_id; sp++){
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
			}

			Invert_Activities(bm, llogfp, guild, BML, E_BML, EDL_BML, EDR_BML, PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BML) * mO_BML, BMLgrazeLive,
				FDM_BML, FDG_BML, FDGDL_BML, FDGDR_BML, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, &BMLgrazeTot, &BMLgrowth, &BMLreleaseNH, &BMLprodnDL, 
				&BMLprodnDR, &BMLmortality, KDEP_BML);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += BMLprodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += BMLprodnDR;
			bm->NutsProd[sed_id][NH_id] += BMLreleaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += BMLprodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += BMLprodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += BMLreleaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = BMLreleaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BMLprodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BMLprodnDR - GRAZEinfo[DRsedinv_id];
		
		} else {
			BMLgrazeTot = 0.0;
			BMLgrowth = 0.0;
			BMLmortality = 0.0;
		}

		/** Shallow water macrozoobenthos **/
		guild = BMSguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp && (current_depth >= Bmaxdepth)){   
			hO_BMS = Oxygen(bm->O2case, O2, KO2_BMS, KO2LIM_BMS, mD_BMS);
			Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BMS, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);
		
			if( predcase_sp == 3 )  
				quit("Invalid predcase for BMS\n");
			else  { /* All other feeding regimes */
				Avail_Fish(bm, llogfp, guild, 0, bm->BMS_sn, &avail_fishfood, VERTinfo);
				PREYinfo[availfish_id] = avail_fishfood;

				Eat(bm, llogfp, predcase_sp, guild, 0, BMS, &BMS_CLEAR, C_BMS*hO_BMS, mum_BMS, 
					KL_BMS, KU_BMS, vl_BMS, ht_BMS, E_BMS, E_BMS, EDL_BMS, 0.0, KDEP_BMS, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BMSgrazeLive);

				BMSgrazeFISH = GRAZEinfo[availfish_id];
				Partition_grazed_fish(bm, guild, 0, bm->BMS_sn, avail_fishfood, BMSgrazeFISH, VERTinfo, llogfp);

			}
			
			for(sp=0; sp<nprey_id; sp++){
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
			}

			Invert_Activities(bm, llogfp, guild, BMS, E_BMS, EDL_BMS, EDR_BMS, PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BMS) * mO_BMS, BMSgrazeLive,
				FDM_BMS, FDG_BMS, FDGDL_BMS, FDGDR_BMS, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, &BMSgrazeTot, &BMSgrowth, &BMSreleaseNH, &BMSprodnDL, 
				&BMSprodnDR, &BMSmortality, KDEP_BMS);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += BMSprodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += BMSprodnDR;
			bm->NutsProd[sed_id][NH_id] += BMSreleaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += BMSprodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += BMSprodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += BMSreleaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = BMSreleaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BMSprodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BMSprodnDR - GRAZEinfo[DRsedinv_id];

		} else {
			BMSgrazeTot = 0.0;
			BMSgrowth = 0.0;
			BMSmortality = 0.0;
		}

		/** Deep water macrozoobenthos **/
		guild = BMDguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp && (current_depth <= Bmindepth)){
			hO_BMD = Oxygen(bm->O2case, O2, KO2_BMD, KO2LIM_BMD, mD_BMD);
			Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BMD, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);

			if( predcase_sp == 3 )  
				quit("Invalid predcase for BMD\n");
			else {  /* All other feeding regimes */
				Avail_Fish(bm, llogfp, guild, 0, bm->BMD_sn, &avail_fishfood, VERTinfo);
				PREYinfo[availfish_id] = avail_fishfood;

				Eat(bm, llogfp, predcase_sp, guild, 0, BMD, &BMD_CLEAR, C_BMD*hO_BMD, mum_BMD, 
					KL_BMD, KU_BMD, vl_BMD, ht_BMD, E_BMD, E_BMD, EDL_BMD, 0.0, KDEP_BMD, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BMDgrazeLive);

				BMDgrazeFISH = GRAZEinfo[availfish_id];
				Partition_grazed_fish(bm, guild, 0, bm->BMD_sn, avail_fishfood, BMDgrazeFISH, VERTinfo, llogfp);
			}

			for(sp=0; sp<nprey_id; sp++){
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
			}

			BMDgrazeDCsed = GRAZEinfo[DCsedinv_id];
			BMDgrazeLive += BMDgrazeDCsed;
			
			Invert_Activities(bm, llogfp, guild, BMD, E_BMD, EDL_BMD, EDR_BMD, PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BMD) * mO_BMD, BMDgrazeLive,
				FDM_BMD, FDG_BMD, FDGDL_BMD, FDGDR_BMD, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, &BMDgrazeTot, &BMDgrowth, &BMDreleaseNH, &BMDprodnDL, 
				&BMDprodnDR, &BMDmortality, KDEP_BMD);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += BMDprodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += BMDprodnDR;
			bm->NutsProd[sed_id][NH_id] += BMDreleaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += BMDprodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += BMDprodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += BMDreleaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = BMDreleaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BMDprodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BMDprodnDR - GRAZEinfo[DRsedinv_id];

		} else {
			BMDgrazeTot = 0.0;
			BMDgrowth = 0.0;
			BMDmortality = 0.0;
		}

		/** Benthic herbivorous grazers **/
		guild = BGguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		if(flag_sp && active_sp){		
			if( flagBGlim )
				BGpopn = max(small, BG * (1.0 - BG / BGmax));
			else
				BGpopn = BG;

			hO_BG = Oxygen(bm->O2case, O2, KO2_BG, KO2LIM_BG, mD_BG);
			Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_BG, sDLscale, 1.0, 1.0, 
				PREYinfo, &avail_BB);

			/* BG can access PS and PL in the sediiment */
			Avail(0, PSsed, KDEP_BG, &avail_PS);
			Avail(0, DFsed, KDEP_BG, &avail_DF);
			Avail(0, PLsed, KDEP_BG, &avail_PL);

			/* Depth correct */
			if(KDEP_BG < O2depth){
				depth_scalar = (O2depth - KDEP_BG)/(O2depth + small);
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
				Eat(bm, llogfp, predcase_sp, guild, 0, BGpopn, &BG_CLEAR, C_BG*hO_BG, mum_BG, 
					KL_BG, KU_BG, vl_BG, ht_BG, 0.0, E_BG, EDL_BG, 0.0, KDEP_BG, 
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo, &BGgrazeLive);

			for(sp=0; sp<nprey_id; sp++){
				if(sp != PSinv_id && sp != DFinv_id && sp != PLinv_id){
					bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
					bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
				}
			}
		
			BGgrazePSsed = GRAZEinfo[PSinv_id];
			BGgrazeDFsed = GRAZEinfo[DFinv_id];
			BGgrazePLsed = GRAZEinfo[PLinv_id];
			BGgrazeLive += BGgrazePSsed + BGgrazeDFsed + BGgrazePLsed;
			
			Invert_Activities(bm, llogfp, guild, BG, E_BG, EDL_BG, EDR_BG, PB_DL, PB_DR, BB_DL, BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_BG) * mO_BG, BGgrazeLive,
				FDM_BG, FDG_BG, FDGDL_BG, FDGDR_BG, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, &BGgrazeTot, &BGgrowth, &BGreleaseNH, &BGprodnDL, 
				&BGprodnDR, &BGmortality, KDEP_BG);

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id] += BGprodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += BGprodnDR;
			bm->NutsProd[sed_id][NH_id] += BGreleaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += BGprodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += BGprodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id] += BGreleaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = BGreleaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = - GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = BGprodnDL - GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = BGprodnDR - GRAZEinfo[DRsedinv_id];

		} else {
			BGgrazeTot = 0.0;
			BGgrowth = 0.0;
			BGmortality = 0.0;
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
		Turbatn_contribs = Turbatn_contribs + KTUR_BMS * BMSgrazeTot + KTUR_BMD * BMDgrazeTot
			+ KTUR_BML * BMLgrazeTot + KTUR_BG * BGgrazeTot;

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

					Avail_Fish(bm, llogfp, guild, 0, bm->jCEP_sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 0, jCEP, &CEP_CLEAR, C_jCEP, mum_jCEP, KL_CEP, KU_CEP, 
						vl_CEP, ht_CEP, E_CEP, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
						CEP_mat_pcnt, PREYinfo, GRAZEinfo, &jCEPgrazeLive);

					jCEPgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 0, bm->jCEP_sn, avail_fishfood, jCEPgrazeFISH, VERTinfo, llogfp);

					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
						bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
					}

					Invert_Activities(bm, llogfp, guild, jCEP, E_CEP, EDL_CEP, EDR_CEP, PB_DL, PB_DR, 0, 0,
						p_PBwc, 0, 0, jCEPgrazeLive, FDM_CEP, FDG_CEP, FDGDL_CEP, FDGDR_CEP, 
						FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &jCEPgrazeTot, 
						&jCEPgrowth, &jCEPreleaseNH, &jCEPprodnDL, &jCEPprodnDR, &jCEPmortality, wcLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += jCEPprodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += jCEPprodnDR;
					bm->NutsProd[wc_id][NH_id] += jCEPreleaseNH;
					
					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += jCEPprodnDL;
					bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += jCEPprodnDR;
					bm->NutsProdGlobal[wc_id][wc_id][NH_id] += jCEPreleaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][wc_id][DiagnostNH_id] = jCEPreleaseNH;
					bm->DebugInfo[guild][wc_id][DiagnostDL_id] = jCEPprodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][wc_id][DiagnostDR_id] = jCEPprodnDR - GRAZEinfo[DRinv_id];

				} else {
					jCEPgrazeTot = 0.0;
					jCEPgrowth = 0.0;
					jCEPmortality = 0.0;
				}

				/* Adult squid */
				if(flag_sp){
					guild = CEPguild_id;
					if(sp_spawn_now)
						CEP_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
					else
						CEP_mat_pcnt = 0.0;

					Avail_Fish(bm, llogfp, guild, 1, bm->CEP_sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 1, aCEP, &CEP_CLEAR, C_CEP, mum_CEP, KL_CEP, KU_CEP, 
						vl_CEP, ht_CEP, E_CEP, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
						CEP_mat_pcnt, PREYinfo, GRAZEinfo, &aCEPgrazeLive);

					aCEPgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 1, bm->CEP_sn, avail_fishfood, aCEPgrazeFISH, VERTinfo, llogfp);

					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
						bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
					}

					Invert_Activities(bm, llogfp, guild, aCEP, E_CEP, EDL_CEP, EDR_CEP, PB_DL, PB_DR, 0, 0,
						p_PBwc, 0, 0, aCEPgrazeLive, FDM_CEP, FDG_CEP, FDGDL_CEP, FDGDR_CEP, 
						FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &aCEPgrazeTot, 
						&aCEPgrowth, &aCEPreleaseNH, &aCEPprodnDL, &aCEPprodnDR, &aCEPmortality, wcLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += aCEPprodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += aCEPprodnDR;
					bm->NutsProd[wc_id][NH_id] += aCEPreleaseNH;
					
					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += aCEPprodnDL;
					bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += aCEPprodnDR;
					bm->NutsProdGlobal[wc_id][wc_id][NH_id] += aCEPreleaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][wc_id][DiagnostNH_id] = aCEPreleaseNH;
					bm->DebugInfo[guild][wc_id][DiagnostDL_id] = aCEPprodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][wc_id][DiagnostDR_id] = aCEPprodnDR - GRAZEinfo[DRinv_id];

				} else {
					aCEPgrazeTot = 0.0;
					aCEPgrowth = 0.0;
					aCEPmortality = 0.0;
				}

				CEPgrazeTot = aCEPgrazeTot + jCEPgrazeTot;
			}
		} else {
			jCEPgrazeTot = 0.0;
			jCEPgrowth = 0.0;
			jCEPmortality = 0.0;

			aCEPgrazeTot = 0.0;
			aCEPgrowth = 0.0;
			aCEPmortality = 0.0;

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

				Prey_Avail(guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, KDEP_PWN, sDLscale, 1.0, 1.0, 
					PREYinfo, &avail_BB);
				
				/* Juvenile prawns */
				if(flagjuv_sp){
					guild = jPWNguild_id;
					PWN_mat_pcnt = 0.0;
					
					Avail_Fish(bm, llogfp, guild, 0, bm->jPWN_sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 0, jPWN, &PWN_CLEAR, C_jPWN, mum_jPWN, KL_PWN, KU_PWN, 
						vl_PWN, ht_PWN, E_PWN, 0.0, 0.0, 0.0, KDEP_PWN, sp_feed_while_spawn, sp_spawn_now, 
						PWN_mat_pcnt, PREYinfo, GRAZEinfo, &jPWNgrazeLive);

					jPWNgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 0, bm->jPWN_sn, avail_fishfood, jPWNgrazeFISH, VERTinfo, llogfp);

					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
						bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
					}
	
					Invert_Activities(bm, llogfp, guild, jPWN, E_PWN, EDL_PWN, EDR_PWN, PB_DL, PB_DR, BB_DL, BB_DR,
						p_PBben, avail_BB * p_BBben, 0, jPWNgrazeLive,
						FDM_PWN, FDG_PWN, FDGDL_PWN, FDGDR_PWN, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
						PREYinfo, GRAZEinfo, &jPWNgrazeTot, &jPWNgrowth, &jPWNreleaseNH, 
						&jPWNprodnDL, &jPWNprodnDR, &jPWNmortality, smLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += jPWNprodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += jPWNprodnDR;
					bm->NutsProd[wc_id][NH_id] += jPWNreleaseNH;

					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProdGlobal[epi_id][wc_id][DLdet_id] += jPWNprodnDL;
					bm->DetritusProdGlobal[epi_id][wc_id][DRdet_id] += jPWNprodnDR;
					bm->NutsProdGlobal[epi_id][wc_id][NH_id] += jPWNreleaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][epi_id][DiagnostNH_id] = jPWNreleaseNH;
					bm->DebugInfo[guild][epi_id][DiagnostDL_id] = jPWNprodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDR_id] = jPWNprodnDR - GRAZEinfo[DRinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = - GRAZEinfo[DLsedinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = - GRAZEinfo[DRsedinv_id];

				} else {
					jPWNgrazeTot = 0.0;
					jPWNgrowth = 0.0;
					jPWNmortality = 0.0;
				}

				/* Adult prawns */
				if(flag_sp){
					guild = PWNguild_id;
					if(sp_spawn_now)
						PWN_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
					else
						PWN_mat_pcnt = 0.0;
					
					Avail_Fish(bm, llogfp, guild, 1, bm->PWN_sn, &avail_fishfood, VERTinfo);
					PREYinfo[availfish_id] = avail_fishfood;

					Eat(bm, llogfp, predcase_sp, guild, 1, aPWN, &PWN_CLEAR, C_PWN, mum_PWN, KL_PWN, KU_PWN, 
						vl_PWN, ht_PWN, E_PWN, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
						PWN_mat_pcnt, PREYinfo, GRAZEinfo, &aPWNgrazeLive);

					aPWNgrazeFISH = GRAZEinfo[availfish_id];
					Partition_grazed_fish(bm, guild, 1, bm->PWN_sn, avail_fishfood, aPWNgrazeFISH, VERTinfo, llogfp);
					
					for(sp=0; sp<nprey_id; sp++){
						bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp]; 
						bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
					}

					Invert_Activities(bm, llogfp, guild, aPWN, E_PWN, EDL_PWN, EDR_PWN, PB_DL, PB_DR, BB_DL, BB_DR,
						p_PBben, avail_BB * p_BBben, 0, aPWNgrazeLive,
						FDM_PWN, FDG_PWN, FDGDL_PWN, FDGDR_PWN, FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
						PREYinfo, GRAZEinfo, &aPWNgrazeTot, &aPWNgrowth, &aPWNreleaseNH, 
						&aPWNprodnDL, &aPWNprodnDR, &aPWNmortality, smLayerThick);

					bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProd[wc_id][DLdet_id] += aPWNprodnDL;
					bm->DetritusProd[wc_id][DRdet_id] += aPWNprodnDR;
					bm->NutsProd[wc_id][NH_id] += aPWNreleaseNH;

					/* Update global fluxes */
					bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
					bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
					bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
					bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
					bm->DetritusProdGlobal[epi_id][wc_id][DLdet_id] += aPWNprodnDL;
					bm->DetritusProdGlobal[epi_id][wc_id][DRdet_id] += aPWNprodnDR;
					bm->NutsProdGlobal[epi_id][wc_id][NH_id] += aPWNreleaseNH;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][epi_id][DiagnostNH_id] = aPWNreleaseNH;
					bm->DebugInfo[guild][epi_id][DiagnostDL_id] = aPWNprodnDL - GRAZEinfo[DLinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDR_id] = aPWNprodnDR - GRAZEinfo[DRinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = - GRAZEinfo[DLsedinv_id];
					bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = - GRAZEinfo[DRsedinv_id];

				} else {
					aPWNgrazeTot = 0.0;
					aPWNgrowth = 0.0;
					aPWNmortality = 0.0;
				}

				PWNgrazeTot = aPWNgrazeTot + jPWNgrazeTot;
		
			}		
		
		} else {
			jPWNgrazeTot = 0.0;
			jPWNgrowth = 0.0;
			jPWNmortality = 0.0;

			aPWNgrazeTot = 0.0;
			aPWNgrowth = 0.0;
			aPWNmortality = 0.0;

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
	em->epiFlux[Macroalgae_N_i] = MAgrowth - MAmortality - MAdeadglobal 
		- bm->INVERT_PREYeaten[MAinv_id];

	bm->DebugFluxInfo[MAguild_id][gain_id] = MAgrowth;
	bm->DebugFluxInfo[MAguild_id][loss_id] = MAmortality + MAdeadglobal 
		+ bm->INVERT_PREYeaten[MAinv_id];

/**
Seagrass
**/
	em->epiFlux[Seagrass_N_i] = SGgrowth - SGmortality - SGdeadglobal
		- bm->INVERT_PREYeaten[SGinv_id];

	bm->DebugFluxInfo[SGguild_id][gain_id] = SGgrowth;
	bm->DebugFluxInfo[SGguild_id][loss_id] = SGmortality + SGdeadglobal 
		+ bm->INVERT_PREYeaten[SGinv_id];

/**
Microphytobenthos in the sediment
**/
	em->sedFlux[MicroPB_N_i] += - MBdead - bm->INVERT_PREYeaten[MBinv_id];
	em->sedFlux[MicroPB_S_i] += - MBdead - bm->INVERT_PREYeaten[MBinv_id] * X_SiN;

	bm->DebugFluxInfo[MBguild_id][loss_id] = MBdead + bm->INVERT_PREYeaten[MBinv_id];

/**
Bacteria in the sediment
**/
	em->sedFlux[Sed_Bact_N_i] += - bm->INVERT_PREYeaten[BBinv_id];

	bm->DebugFluxInfo[BBguild_id][loss_id] = bm->INVERT_PREYeaten[BBinv_id];

/**
Shallow benthic filter feeders
**/
	em->epiFlux[Filter_Shallow_N_i] = BFSgrowth - BFSmortality - BFSdeadglobal 
		- bm->INVERT_PREYeaten[BFSinv_id];

	bm->DebugFluxInfo[BFSguild_id][gain_id] = BFSgrowth;
	bm->DebugFluxInfo[BFSguild_id][loss_id] = BFSmortality + BFSdeadglobal + bm->INVERT_PREYeaten[BFSinv_id];

/**
Other benthic filter feeders
**/
	em->epiFlux[Filter_Other_N_i] = BFFgrowth - BFFmortality - BFFdeadglobal 
		- bm->INVERT_PREYeaten[BFFinv_id];

	bm->DebugFluxInfo[BFFguild_id][gain_id] = BFFgrowth;
	bm->DebugFluxInfo[BFFguild_id][loss_id] = BFFmortality + BFFdeadglobal + bm->INVERT_PREYeaten[BFFinv_id];

/**
Deep benthic filter feeders
**/
	em->epiFlux[Filter_Deep_N_i] = BFDgrowth - BFDmortality - BFDdeadglobal
		- bm->INVERT_PREYeaten[BFDinv_id];

	bm->DebugFluxInfo[BFDguild_id][gain_id] = BFDgrowth;
	bm->DebugFluxInfo[BFDguild_id][loss_id] = BFDmortality + BFDdeadglobal + bm->INVERT_PREYeaten[BFDinv_id];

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
		+ bm->INVERT_PREYeaten[MBwcinv_id] + MBdead) * X_SiN;

	bm->DebugFluxInfo[DSisedguild_id][gain_id] = (bm->INVERT_PREYeaten[PLinv_id] + bm->INVERT_PREYeaten[MBinv_id] 
		+ bm->INVERT_PREYeaten[MBwcinv_id] + MBdead) * X_SiN;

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

		em->tracerFlux[Cephalopod_N1_i] += jCEPgrowth - jCEPmortality - jCEPgraze_eaten;
		em->tracerFlux[Cephalopod_N2_i] += aCEPgrowth - aCEPmortality - aCEPgraze_eaten;

		bm->DebugFluxInfo[jCEPguild_id][gain_id] = jCEPgrowth;
		bm->DebugFluxInfo[jCEPguild_id][loss_id] = jCEPmortality + jCEPgraze_eaten;

		bm->DebugFluxInfo[CEPguild_id][gain_id] = aCEPgrowth;
		bm->DebugFluxInfo[CEPguild_id][loss_id] = aCEPmortality + aCEPgraze_eaten;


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
		
		em->tracerFlux[Prawn_N1_i] += jPWNgrowth - jPWNmortality - jPWNgraze_eaten;
		em->tracerFlux[Prawn_N2_i] += aPWNgrowth - aPWNmortality - aPWNgraze_eaten;

		bm->DebugFluxInfo[jPWNguild_id][gain_id] = jPWNgrowth;
		bm->DebugFluxInfo[jPWNguild_id][loss_id] = jPWNmortality + jPWNgraze_eaten;

		bm->DebugFluxInfo[PWNguild_id][gain_id] = aPWNgrowth;
		bm->DebugFluxInfo[PWNguild_id][loss_id] = aPWNmortality + aPWNgraze_eaten;

/**
Benthic grazers (epifauna)
**/
		em->epiFlux[Benthic_grazer_N_i] = BGgrowth - BGmortality - BGdead 
			- bm->INVERT_PREYeaten[BGinv_id];

		bm->DebugFluxInfo[BGguild_id][gain_id] = BGgrowth;
		bm->DebugFluxInfo[BGguild_id][loss_id] = BGmortality + BGdead + bm->INVERT_PREYeaten[BGinv_id];

/**
Megazoobenthos (epifaunal carnivores)
**/
		em->epiFlux[Megazoobenthos_N_i] = BMLgrowth - BMLmortality - BMLdead
			- bm->INVERT_PREYeaten[BMLinv_id];

		bm->DebugFluxInfo[BMLguild_id][gain_id] = BMLgrowth;
		bm->DebugFluxInfo[BMLguild_id][loss_id] = BMLmortality + BMLdead + bm->INVERT_PREYeaten[BMLinv_id];

/**
Shallow macrozoobenthos (epifaunal carnivores)
**/
		em->epiFlux[Macrobenth_Shallow_N_i] = BMSgrowth - BMSmortality - BMSdead
			- bm->INVERT_PREYeaten[BMSinv_id];

		bm->DebugFluxInfo[BMSguild_id][gain_id] = BMSgrowth;
		bm->DebugFluxInfo[BMSguild_id][loss_id] = BMSmortality + BMSdead + bm->INVERT_PREYeaten[BMSinv_id];

/**
Deep macrozoobenthos (epifaunal carnivores)
**/
		em->epiFlux[Macrobenth_Deep_N_i] = BMDgrowth - BMDmortality - BMDdead
			- bm->INVERT_PREYeaten[BMDinv_id];

		bm->DebugFluxInfo[BMDguild_id][gain_id] = BMDgrowth;
		bm->DebugFluxInfo[BMDguild_id][loss_id] = BMDmortality + BMDdead + bm->INVERT_PREYeaten[BMDinv_id];

/**
Meiobenthos in the sediment
**/
		em->sedFlux[Meiobenth_N_i] += - bm->INVERT_PREYeaten[BOinv_id];

		bm->DebugFluxInfo[BOguild_id][loss_id] = bm->INVERT_PREYeaten[BOinv_id];

/**
Deposit feeders in the sediment
**/
		em->sedFlux[Deposit_Feeder_N_i] += - BDdead - bm->INVERT_PREYeaten[BDinv_id];

		bm->DebugFluxInfo[BDguild_id][loss_id] = bm->INVERT_PREYeaten[BDinv_id];

/**
Infaunal carnivores in the sediment
**/
		em->sedFlux[Benthic_Carniv_N_i] += - BCdead - bm->INVERT_PREYeaten[BCinv_id];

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
			em->localFish[BD_Catch_FC4_i] += bm->Catch[bm->current_box][BDcat_id][BDdredge_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BD_Catch_FC22_i] += bm->Catch[bm->current_box][BDcat_id][BDdive_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BFS_Catch_FC4_i] += bm->Catch[bm->current_box][BFScat_id][BFSdredge_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BFF_Catch_FC4_i] += bm->Catch[bm->current_box][BFFcat_id][BFFdredge_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BFF_Catch_FC22_i] += bm->Catch[bm->current_box][BFFcat_id][BFFdive_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BG_Catch_FC4_i] += bm->Catch[bm->current_box][BGcat_id][BGdredge_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BG_Catch_FC22_i] += bm->Catch[bm->current_box][BGcat_id][BGdive_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC10_i] += bm->Catch[bm->current_box][BMScat_id][BMStrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC12_i] += bm->Catch[bm->current_box][BMScat_id][BMStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC22_i] += bm->Catch[bm->current_box][BMScat_id][BMSdive_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BMS_Catch_FC26_i] += bm->Catch[bm->current_box][BMScat_id][BMSptrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BML_Catch_FC10_i] += bm->Catch[bm->current_box][BMLcat_id][BMLtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BML_Catch_FC22_i] += bm->Catch[bm->current_box][BMLcat_id][BMLdive_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[BML_Catch_FC26_i] += bm->Catch[bm->current_box][BMLcat_id][BMLptrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[MA_Catch_FC32_i] += bm->Catch[bm->current_box][MAcat_id][MAmow_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			
			/* Store discards */
			em->localFish[BC_Discards_FC12_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC14_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC15_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC16_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC26_i] += bm->Discards[bm->current_box][BCguild_id][BCptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC27_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BC_Discards_FC29_i] += bm->Discards[bm->current_box][BCguild_id][BCtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC4_i] += bm->Discards[bm->current_box][BDguild_id][BDdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC10_i] += bm->Discards[bm->current_box][BDguild_id][BDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC12_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC13_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC14_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC15_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC16_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC22_i] += bm->Discards[bm->current_box][BDguild_id][BDdive_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC26_i] += bm->Discards[bm->current_box][BDguild_id][BDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC27_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC29_i] += bm->Discards[bm->current_box][BDguild_id][BDtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BD_Discards_FC32_i] += bm->Discards[bm->current_box][BDguild_id][BDmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC4_i] += bm->Discards[bm->current_box][BFSguild_id][BFSdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC12_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC13_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC14_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC15_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC16_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC26_i] += bm->Discards[bm->current_box][BFSguild_id][BFSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC27_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFS_Discards_FC29_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC4_i] += bm->Discards[bm->current_box][BFFguild_id][BFFdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC12_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC13_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC14_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC15_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC16_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC22_i] += bm->Discards[bm->current_box][BFFguild_id][BFFdive_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC26_i] += bm->Discards[bm->current_box][BFFguild_id][BFFptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC27_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC29_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFF_Discards_FC32_i] += bm->Discards[bm->current_box][BFFguild_id][BFFmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC4_i] += bm->Discards[bm->current_box][BFDguild_id][BFDdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC12_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC13_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC14_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC15_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC16_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC26_i] += bm->Discards[bm->current_box][BFDguild_id][BFDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC27_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BFD_Discards_FC29_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC4_i] += bm->Discards[bm->current_box][BGguild_id][BGdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC10_i] += bm->Discards[bm->current_box][BGguild_id][BGtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC12_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC13_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC14_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC15_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC16_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC22_i] += bm->Discards[bm->current_box][BGguild_id][BGdive_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC26_i] += bm->Discards[bm->current_box][BGguild_id][BGptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BG_Discards_FC29_i] += bm->Discards[bm->current_box][BGguild_id][BGtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC4_i] += bm->Discards[bm->current_box][BMDguild_id][BMDdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC10_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC11_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC12_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC13_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC14_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC15_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC16_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC26_i] += bm->Discards[bm->current_box][BMDguild_id][BMDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMD_Discards_FC29_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC4_i] += bm->Discards[bm->current_box][BMSguild_id][BMSdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC10_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC11_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC12_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC13_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC14_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC15_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC16_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC22_i] += bm->Discards[bm->current_box][BMSguild_id][BMSdive_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC26_i] += bm->Discards[bm->current_box][BMSguild_id][BMSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC27_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BMS_Discards_FC29_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC4_i] += bm->Discards[bm->current_box][BMLguild_id][BMLdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC10_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC11_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC12_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC13_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC14_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC15_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC16_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC22_i] += bm->Discards[bm->current_box][BMLguild_id][BMLdive_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC26_i] += bm->Discards[bm->current_box][BMLguild_id][BMLptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC29_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[BML_Discards_FC32_i] += bm->Discards[bm->current_box][BMLguild_id][BMLmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC4_i] += bm->Discards[bm->current_box][MAguild_id][MAdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC12_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC14_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC15_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC16_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC26_i] += bm->Discards[bm->current_box][MAguild_id][MAptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MA_Discards_FC29_i] += bm->Discards[bm->current_box][MAguild_id][MAtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC12_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC14_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC15_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC16_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC26_i] += bm->Discards[bm->current_box][MBguild_id][MBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC27_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[MB_Discards_FC29_i] += bm->Discards[bm->current_box][MBguild_id][MBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC4_i] += bm->Discards[bm->current_box][SGguild_id][SGdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC12_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC14_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC15_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC16_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC26_i] += bm->Discards[bm->current_box][SGguild_id][SGptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC27_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			em->localFish[SG_Discards_FC29_i] += bm->Discards[bm->current_box][SGguild_id][SGtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;	
			
			/* Recreational Catches */
			em->localFish[Tot_BC_RecCatch_i] += bm->RecCatch[bm->current_box][BCguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BD_RecCatch_i] += bm->RecCatch[bm->current_box][BDguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFS_RecCatch_i] += bm->RecCatch[bm->current_box][BFSguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFF_RecCatch_i] += bm->RecCatch[bm->current_box][BFFguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFD_RecCatch_i] += bm->RecCatch[bm->current_box][BFDguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BG_RecCatch_i] += bm->RecCatch[bm->current_box][BGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMD_RecCatch_i] += bm->RecCatch[bm->current_box][BMDguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMS_RecCatch_i] += bm->RecCatch[bm->current_box][BMSguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BML_RecCatch_i] += bm->RecCatch[bm->current_box][BMLguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MA_RecCatch_i] += bm->RecCatch[bm->current_box][MAguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SG_RecCatch_i] += bm->RecCatch[bm->current_box][SGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MB_RecCatch_i] += bm->RecCatch[bm->current_box][MBguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			
			/* Total Catches */
			em->localFish[Tot_BD_Catch_i] += bm->totcatch[BDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFS_Catch_i] += bm->totcatch[BFScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFF_Catch_i] += bm->totcatch[BFFcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BG_Catch_i] += bm->totcatch[BGcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMS_Catch_i] += bm->totcatch[BMScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BML_Catch_i] += bm->totcatch[BMLcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MA_Catch_i] += bm->totcatch[MAcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			
			/* Total Discards */
			em->localFish[Tot_BC_Discards_i] += bm->totdiscards[BCguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BD_Discards_i] += bm->totdiscards[BDguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFS_Discards_i] += bm->totdiscards[BFSguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFF_Discards_i] += bm->totdiscards[BFFguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BFD_Discards_i] += bm->totdiscards[BFDguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BG_Discards_i] += bm->totdiscards[BGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMD_Discards_i] += bm->totdiscards[BMDguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BMS_Discards_i] += bm->totdiscards[BMSguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_BML_Discards_i] += bm->totdiscards[BMLguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MA_Discards_i] += bm->totdiscards[MAguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_SG_Discards_i] += bm->totdiscards[SGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
			em->localFish[Tot_MB_Discards_i] += bm->totdiscards[MBguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;			
		}	
/**
Diagnostic variables
**/

		/* Begin with those that remain unchanged whether there is
		   a single watercolumn layer or this is the bottom of
		   many layers. That is the epibenthic values which will
		   have zero values for overlying watercolumn anyway
		*/
   
        em->diagFlux[FunctGroupArray[PWNguild_id].GrazingTracers[0]] += jPWNgrazeTot + aPWNgrazeTot;
        em->diagFlux[FunctGroupArray[PWNguild_id].prodnTracers[0]] += jPWNgrowth + aPWNgrowth;

        em->diagFlux[FunctGroupArray[BGguild_id].GrazingTracers[0]] = BGgrazeTot;
        em->diagFlux[FunctGroupArray[BGguild_id].prodnTracers[0]] = BGgrowth;
        
        em->diagFlux[FunctGroupArray[BMSguild_id].GrazingTracers[0]] = BMSgrazeTot;
        em->diagFlux[FunctGroupArray[BMSguild_id].prodnTracers[0]] = BMSgrowth;
        
        em->diagFlux[FunctGroupArray[BMLguild_id].GrazingTracers[0]] = BMLgrazeTot;
        em->diagFlux[FunctGroupArray[BMLguild_id].prodnTracers[0]] = BMLgrowth;
        
        em->diagFlux[FunctGroupArray[BMDguild_id].GrazingTracers[0]] = BMDgrazeTot;
        em->diagFlux[FunctGroupArray[BMDguild_id].prodnTracers[0]] = BMDgrowth;
        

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
	em->localEpi[Macroalgae_Cover_i] = min(1.0, MA / MAmax);
	em->localEpi[Seagrass_Cover_i] = min(1.0, SG / SGmax);
	em->localEpi[MicroPB_Cover_i] = min(1.0, MBsed / MBmax);
	if(!flagBFlim){
		em->localEpi[Filter_Shallow_Cover_i] = min(1.0, BFS / BFSmax);
		em->localEpi[Filter_Deep_Cover_i] = min(1.0, BFD / BFDmax);
		em->localEpi[Filter_Other_Cover_i] = min(1.0, BFF / BFFmax);
	} else {
		em->localEpi[Filter_Shallow_Cover_i] = min(1.0, BFS / (50.0 * BFSthresh));
		em->localEpi[Filter_Deep_Cover_i] = min(1.0, BFD / (50.0 * BFDthresh));
		em->localEpi[Filter_Other_Cover_i] = min(1.0, BFF / (50.0 * BFFthresh));
	}
/** 
Diagnostic variables and ecological indicators
**/
	
	if(it_count == 1){
		em->localDiag[DivCount_i] += DivHere;
		em->localDiag[InfEpi_ratio_i] = InfEpiRatio;
	}


    em->diagFlux[FunctGroupArray[BFSguild_id].GrazingTracers[0]] = BFSgrazeTot;
    em->diagFlux[FunctGroupArray[BFSguild_id].prodnTracers[0]] = BFSgrowth;
    
    em->diagFlux[FunctGroupArray[BFDguild_id].GrazingTracers[0]] = BFDgrazeTot;
    em->diagFlux[FunctGroupArray[BFDguild_id].prodnTracers[0]] = BFDgrowth;

    em->diagFlux[FunctGroupArray[BFFguild_id].GrazingTracers[0]] = BFFgrazeTot;
    em->diagFlux[FunctGroupArray[BFFguild_id].prodnTracers[0]] = BFFgrowth;

    em->diagFlux[FunctGroupArray[SGguild_id].prodnTracers[0]] = SGgrowth;
    em->diagFlux[FunctGroupArray[MAguild_id].prodnTracers[0]] = MAgrowth;
    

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
						epiFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol + small);
					} else {
						epiFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol + small);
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
}

