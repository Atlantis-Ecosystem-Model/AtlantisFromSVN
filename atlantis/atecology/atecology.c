/**************************************************************************//**
\file
\brief C file for the main ecological subroutines
\ingroup atecology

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

				02-02-2009 Beth Fulton
				Got rid of the use of wc_id, sed_id and epi_id - these have been replaced with WC,
				SED and EPIFAUNA. Also change the variable called small to small_num.


				03-02-2009 Bec Gorton
				Changed the diag and fish tracer equations to always use += as these tracers
				are reset at the start of each iteration. Also removed some old commented out code.

				06-04-2009 Bec Gorton
				Changed the order of the flux calculations at the end of each function to add the
				flux values in the same order as the 'new' code.

				17-04-2009 Bec Gorton
				Changed the order of the ReminNet and Turbatn_contribs calculations so that the order is
				the same as the new code.
                Changed the order of the DR, DL rate of change calculations so the different functional group
                components are done in the same order as the new code - thus the same ans

				21-07-2009 Bec Gorton
				Fixed a couple of bugs in the sp_IRR value calculations. These are not used at present but needed to be fixed
				to stop valgrind warnings.

				17-09-2009 Bec Gorton
				Added support for getting mortality and detritus flux values back from the EwE model.
				These are then stored in the new linkage arrays in the atEcologyModule and included in the
				group rate of change equations.
				I have yet to include these values in the calcM mortality calculations as these need to be fixed first.

				26-04-2010 Bec Gorton
				Fixed a bug in the code that calculated bm->calcFnum. This was taking into account the bm->VERT_PREYeaten value
				for the group but it should only be mortality due to fishing.

				04-05-2010 Bec Gorton
				Change the habitat scaling code to use the new generic Get_Accumulative_Change_Scale function
				to calculate the level of scaling on a habitat. This will also change the way that the scaling is done -
				its now accummulative so more than one scaling event can take place at any given timestep.

				16-08-2011 Beth Fulton
				Added DependDiscardsTot so that discards dependent on catch could be represented without the
				full harvest model being used

				14-05-2012 Beth Fulton
				Added stuff for Savina seagrass model - including totagepop so can get age structured overall output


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

extern int *COVERid;

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
void initialiseEcologyArrays(MSEBoxModel *bm, HABITAT_TYPES habitat_type, int it_count){

	int guild, kij, k;

	if(habitat_type == WC || habitat_type == EPIFAUNA){
		/* Set amount grown, dead or eaten to zero */
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			for(kij=0; kij< bm->K_num_cohorts; kij++){
				//VERTdead[guild][kij] = 0.0;
				FunctGroupArray[guild].processProps[kij].dead = 0.0;
				/* Initalise consumption, catch, detritus and nutrient flow arrays */
				bm->VERT_PREYeaten[guild][kij] = 0.0;
			}
		}
	}
	if(bm->which_check < not_tracking_flux){
		bm->DebugFluxInfo[bm->which_check][gain_id] = 0;
		bm->DebugFluxInfo[bm->which_check][loss_id] = 0;
	}

	if(habitat_type == WC){
		/* Initialise diagnostic tracer */
		if(it_count == 1){
			bm->atEcologyModule->localTracer[DiagNGain_i] = 0;
			bm->atEcologyModule->localTracer[DiagNLoss_i] = 0;
			bm->atEcologyModule->localTracer[DiagNFlux_i] = 0;
		}

		if(bm->which_check < not_tracking_flux){
			bm->DebugFluxInfo[bm->which_check][gain_id] = 0;
			bm->DebugFluxInfo[bm->which_check][loss_id] = 0;
		}

		 /* Set amount grown, dead or eaten to zero */
		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			for(kij=0; kij<bm->K_num_cohorts; kij++){
				FunctGroupArray[guild].processProps[kij].GrazeLive = 0;
				for(k=0; k<2; k++)
                    FunctGroupArray[guild].processProps[kij].grow[k] = 0.0;
				/* Initalise consumption, catch, detritus and nutrient flow arrays */
				for(k=0; k<bm->K_num_fisheries; k++){
					bm->FCcaughttemp[guild][k][kij] = 0.0;
				}
			}
		}
	}
	if(habitat_type == SED){
		 if(it_count == 1){
			bm->atEcologyModule->localSed[DiagNGain_i] = 0;
			bm->atEcologyModule->localSed[DiagNLoss_i] = 0;
			bm->atEcologyModule->localSed[DiagNFlux_i] = 0;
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
            for(kij=0; kij<EPIFAUNA; kij++){
                bm->NutsProdGlobal[habitat_type][kij][guild] = 0.0;
                bm->NutsLostGlobal[habitat_type][kij][guild] = 0.0;
                bm->DetritusProdGlobal[habitat_type][kij][guild] = 0.0;
                bm->DetritusLostGlobal[habitat_type][kij][guild] = 0.0;
            }
        }
    }

    for(guild=0; guild<K_num_global_nonliving; guild++){
        for(kij=0; kij<EPIFAUNA; kij++){
            bm->NutsProd[kij][guild] = 0.0;
            bm->NutsLost[kij][guild] = 0.0;
            bm->DetritusProd[kij][guild] = 0.0;
            bm->DetritusLost[kij][guild] = 0.0;
        }
	}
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

  /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, DF = 0, ZG = 0, ZL = 0, ZM = 0, ZS = 0, PB = 0, DC = 0, DL = 0,
      DR = 0, DON = 0, NH = 0, NO = 0, O2 = 0, IRR = 0, Si = 0, DSi = 0, jCEP = 0, aCEP = 0, CEP_biomass = 0,
      jPWN = 0, aPWN = 0, PWN_biomass = 0, Fe;

  /* Define cephalopod names */
  double jCEPgraze_eaten = 0, aCEPgraze_eaten = 0;

  /* Define prawn names */
  double  jPWNgraze_eaten = 0, aPWNgraze_eaten = 0;

  /* Define fish activity names */
  double  Vmortality = 0, ProdDCchrt = 0;

  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DRsolDON = 0, DONremin = 0,
      DCbreak = 0, DCprodnDR = 0, DCprodnDL = 0, DLscale = 0, DRscale = 0, DCscale = 0;

  /* Define pelagic bacteria names */
  //double   hO_PB = 0,  potential_PB = 0;

  /* Define ecolofical indicators */
  double   PDratio = 0, FVFPratio = 0, DivHere = 0, PDdenom = 0, PDnum = 0, FVFPnum = 0, FVFPdenom = 0;

  /* Define pool = 0, flux and flag names */
  double   wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFishing = 0;

  /* Define spawning timing signals */
  int       spawnchrt = 0, sp_feed_while_spawn = 0, sp_spawn_now = 0, seperate_sp = 0, spawnguild = 0;

  int      guild = 0, guildcat = 0, cohort = 0, kij = 0,  predcase_sp = 0, active_sp = 0, flag_sp = 0,
      flagjuv_sp = 0, nf = 0, present_here = 0, spdem = 0, spplank = 0, spfish = 0, fished_chrt = 0,
      flagimposecatch = 0;
  int stock_type = 0, stock_id = 0;
  int diff = bm->wcnz - bm->boxes[bm->current_box].nz;
  int relk = bm->current_layer + diff;

  double sp_scalar = 0.0, Wgt = 1.0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int	   flux_sp = -1;
  int      fluxnum = -1;
  int      ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;
   int fgIndex;

	double **dead = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	double *initialBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);

	int i;

    DCprodnDL = 0;
     DCbreak = 0;
    DCprodnDR = 0;

	bm->atEcologyModule->PB_DL = 0.0;
	bm->atEcologyModule->PB_DR = 0.0;
	bm->atEcologyModule->BB_DL = 0.0;
	bm->atEcologyModule->BB_DR = 0.0;
    if(verbose > 1)
        fprintf(llogfp,"Water column processes running now (it_count = %d), t = %e\n", it_count, bm->dayt);


	/* Initialise the arrays */
	initialiseEcologyArrays(bm, WC, it_count);


/*******************************************************************************
Get initial values for fish vectors
*/
    setInitalVertVectors(bm, llogfp);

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
		initialBiomass[i] = bm->atEcologyModule->localTracer[i];

    PL  = bm->atEcologyModule->localTracer[FunctGroupArray[PLguild_id].totNTracers[0]];
    PS  = bm->atEcologyModule->localTracer[FunctGroupArray[PSguild_id].totNTracers[0]];
    DF  = bm->atEcologyModule->localTracer[FunctGroupArray[DFguild_id].totNTracers[0]];
    MB  = bm->atEcologyModule->localTracer[FunctGroupArray[MBguild_id].totNTracers[0]];
    ZG  = bm->atEcologyModule->localTracer[FunctGroupArray[ZGguild_id].totNTracers[0]];
    ZL  = bm->atEcologyModule->localTracer[FunctGroupArray[ZLguild_id].totNTracers[0]];
    ZM  = bm->atEcologyModule->localTracer[FunctGroupArray[ZMguild_id].totNTracers[0]];
    ZS  = bm->atEcologyModule->localTracer[FunctGroupArray[ZSguild_id].totNTracers[0]];
    PB  = bm->atEcologyModule->localTracer[FunctGroupArray[PBguild_id].totNTracers[0]];
    DC  = bm->atEcologyModule->localTracer[FunctGroupArray[DCguild_id].totNTracers[0]];
    DL  = bm->atEcologyModule->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
    DR  = bm->atEcologyModule->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
    DON = bm->atEcologyModule->localTracer[DON_i];
    NH  = bm->atEcologyModule->localTracer[NH3_i];
    NO  = bm->atEcologyModule->localTracer[NO3_i];
    O2  = bm->atEcologyModule->localTracer[Oxygen_i];
    IRR = bm->atEcologyModule->localTracer[Light_i];
    Si  = bm->atEcologyModule->localTracer[Si_i];
    DSi = bm->atEcologyModule->localTracer[Det_Si_i];
    Fe  = bm->atEcologyModule->localTracer[MicroNut_i];

    jCEP  =bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]];
    aCEP  =bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]];

    CEP_biomass = jCEP + aCEP;

    jPWN  =bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]];
    aPWN  =bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]];
    PWN_biomass = jPWN + aPWN;

    for(guild = 0; guild < bm->K_num_tot_sp; guild++){

        if(FunctGroupArray[guild].isVertebrate == FALSE){
            InitInvertProperties(bm, guild);
        }
    }

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
		if(FunctGroupArray[guild].isVertebrate == FALSE && (FunctGroupArray[guild].habitat_type == WC || FunctGroupArray[guild].habitat_type == SED) &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||
				FunctGroupArray[guild].invert_type == LG_PHY ||
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					FunctGroupArray[guild].invertProps->SP_IRR = bm->atEcologyModule->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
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


    if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        printEatDiagnostics(bm, llogfp, 0, WC, 0);
        printEatDiagnostics(bm, llogfp, 0, WC, 1);
    }

    for(guild=0; guild<availfish_id; guild++){
        if(!(_finite(PREYinfo[guild]))){
            fprintf(llogfp,"%e box%d-%d %s is %e in PREYinfo\n",
                bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[spPREYid[guild]], PREYinfo[guild]);
        }
    }

/***
Determine detritus availability scaling
***/
    DLscale = min(1,k_refDL/(DL+small_num));
    DRscale = min(1,k_refDR/(DR+small_num));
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
    	for(fgIndex = 0; fgIndex < bm->K_num_impacted_sp; fgIndex++){
    		// Zero bm->DependDiscardsTot array - for density dependent discard calculation
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(cohort=0; cohort<ncohorts; cohort++){
					bm->DependDiscardsTot[nf][fgIndex][cohort] = 0.0;
				}
			}
    	}
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){

            // Do invertebrate fishing
			if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
				if(FunctGroupArray[fgIndex].isHarvested == TRUE && FunctGroupArray[fgIndex].habitat_type == WC ){

                    switch(FunctGroupArray[fgIndex].groupType){
                        case AGE_STRUCTURED:
                        	/* Do Nothing - handled below */

                            break;
                        case AGE_STRUCTURED_BIOMASS:
                        	for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        		dead[fgIndex][cohort] = 0.0;
                        		if((int)bm->SP_prms[FunctGroupArray[fgIndex].ageGroupGuilds[cohort]][flag_id] == TRUE){
									updateCatch(bm, llogfp, fgIndex, cohort, maxdeep, totaldeep, nz, initialBiomass[FunctGroupArray[fgIndex].totNTracers[cohort]],
											&dead[fgIndex][cohort], NULL, 1.0, 1.0);
                            	}
                    		}
                            break;
                         case BIOMASS:
                            /* ZG and ZL */
                            dead[fgIndex][adult_id] = 0.0;
							updateCatch(bm, llogfp, fgIndex, 0,  maxdeep, totaldeep, nz, initialBiomass[FunctGroupArray[fgIndex].totNTracers[0]], &dead[fgIndex][adult_id], NULL, 1.0, 1.0);
                            break;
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

                        FunctGroupArray[guild].processProps[cohort].dead = Vmortality; // This used to be in the loop, but to no erroneous effect as it is an = not a +=
                        bm->DetritusProd[WC][DCdet_id] += ProdDCchrt; // This differs to the original code, which added it with each fishery but that was a bug

                        diff = bm->wcnz - bm->boxes[bm->current_box].nz;
                        relk = bm->current_layer + diff;
            			stock_type = (int)(bm->SP_prms[guild][stockstruct_type_id]);
            			switch(stock_type){
            			case horiz_only:
            				stock_id = bm->stock_struct[bm->current_box][guild] - 1;
            				break;
            			case vert_only:
            				stock_id = bm->v_stock_struct[relk][guild] - 1;
            				break;
            			case mixed_stock:
            				stock_id = (bm->stock_struct[bm->current_box][guild] - 1) +
            					(bm->v_stock_struct[relk][guild] - 1) * ((int)(bm->SP_prms[guild][hstockstruct_id]));
            				break;
            			default:
            				quit("No such stock structure case (%d) defined. Recode\n", stock_type);
            				break;
            			}
            			bm->calcTrackedMort[guild][cohort][stock_id][ongoingF_id] += (Vmortality * bm->dt);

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
                        }
                    }
                }
            }
        }


        // Update dead and discards
        if(bm->flagdepend_dis){

        	Harvest_Update_CatchSum(bm);

			for(guild=0; guild<bm->K_num_impacted_sp; guild++){
				flag_sp = (int)(bm->SP_prms[guild][flag_id]);
				if(flag_sp){
					Wgt = 1.0;
					for(cohort=0; cohort<FunctGroupArray[guild].numCohorts; cohort++){
						/* Determine local biomass for vertebrates (invertebrates assume SC entry = Biomass */
						if(guild < bm->K_num_vert_sp){
							Wgt = VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id];
							if(Wgt < small_num)
								Wgt = small_num;     /* To avoid divide by zero problems */
						}

						sp_scalar = 1 / (bm->dt * Wgt);
						for(nf=0; nf<bm->K_num_fisheries; nf++){

							bm->Discards[bm->current_box][guild][nf] += (bm->DependDiscardsTot[nf][guild][cohort] * bm->dt * bm->cell_vol);
							if(guild < bm->K_num_vert_sp){
								bm->SizeDiscard[guild][cohort][nf][bm->current_box] += (bm->DependDiscardsTot[nf][guild][cohort] * bm->dt * bm->cell_vol);
								bm->FCdiscard[guild][cohort] += (bm->DependDiscardsTot[nf][guild][cohort] * bm->dt * bm->cell_vol);
							}
							bm->DetritusProd[WC][DCdet_id] += bm->DependDiscardsTot[nf][guild][cohort];
							FunctGroupArray[guild].processProps[cohort].dead += (bm->DependDiscardsTot[nf][guild][cohort] * sp_scalar);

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
        PDratio = PDnum / (PDdenom + small_num);
        FVFPratio = FVFPnum / (FVFPdenom + small_num);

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
        bm->atEcologyModule->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small_num);
        bm->atEcologyModule->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small_num);
    } else {
        bm->atEcologyModule->PB_DL = 0.0;
        bm->atEcologyModule->PB_DR = 0.0;
    }

/**
Phytoplankton growth:
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN. The
formulation is identical for large and small phytoplankton, and suspended
microphytobenthos, but the parameters vary.
**/
    bm->atEcologyModule->DIN = NO + NH;

    if(!bm->atEcologyModule->DIN){
        bm->atEcologyModule->DIN = bm->min_pool;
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
	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{

		/* This needs to be simplified */
		if(FunctGroupArray[guild].isVertebrate == FALSE && (FunctGroupArray[guild].habitat_type == WC  || FunctGroupArray[guild].habitat_type == SED)
			&& strcmp(FunctGroupArray[guild].groupCode, "DF") !=0 &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||
				FunctGroupArray[guild].invert_type == LG_PHY ||
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					switch(FunctGroupArray[guild].invert_type){
						case PHYTOBEN:
							PhytoPlanktonProcess(bm, llogfp, WC, guild, 0);
							break;
						case LG_PHY:	/* Intentional follow through */
						case SM_PHY:
							if(guild != DFguild_id){	/* DF handled below */
								PhytoPlanktonProcess(bm, llogfp, WC, guild, 0);
							}
							break;
						default:
							/* Handled elsewhere */
							break;
					}
                }
	}

    /** Dinoflagellates **/
    guild = DFguild_id;
    DinoFlagProcess(bm, llogfp, WC, guild, 0);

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
    ZooPlanktonProcess(bm, llogfp, WC, guild, 0);

/**
Mesozooplankton. These feed on large phytoplankton, PL.
**/
    guild = ZMguild_id;
    ZooPlanktonProcess(bm, llogfp, WC, guild, 0);

    if(it_count == 1){
/**
Large zooplankton. These are crustacea (e.g. krill) and other large non-gelatinous plankton.
**/
        guild = ZLguild_id;
        ZooPlanktonProcess(bm, llogfp, WC, guild, 0);

/**
Gelatinous zooplankton.
**/
        guild = ZGguild_id;
        ZooPlanktonProcess(bm, llogfp, WC, guild, 0);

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

			for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
				ZooPlanktonProcess(bm, llogfp, WC, guild, cohort);
			}

			/* Now apply the rate of change equations */
			for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){

                bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]] =
                	FunctGroupArray[guild].processProps[cohort].growth
                	- FunctGroupArray[guild].processProps[cohort].mortality
                	- bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

                bm->DebugFluxInfo[ FunctGroupArray[guild].ageGroupGuilds[cohort]][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;

                bm->DebugFluxInfo[ FunctGroupArray[guild].ageGroupGuilds[cohort]][loss_id] =
                	FunctGroupArray[guild].processProps[cohort].mortality
                	+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

            }
        }else{
            for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
                bm->DebugFluxInfo[ FunctGroupArray[guild].ageGroupGuilds[cohort]][gain_id] = 0;
                bm->DebugFluxInfo[ FunctGroupArray[guild].ageGroupGuilds[cohort]][loss_id] = 0;
            }
        }

        for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
            bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]] += -dead[guild][cohort];
            bm->DebugFluxInfo[FunctGroupArray[guild].ageGroupGuilds[cohort]][loss_id] += dead[guild][cohort];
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

			for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
				ZooPlanktonProcess(bm, llogfp, WC, guild, cohort);

//				if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
//                    printEatDiagnostics(bm, logfp, guild, WC, 1);
//				}
            }
        }
        for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){

            bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]] =
            	FunctGroupArray[guild].processProps[cohort].growth
            	- FunctGroupArray[guild].processProps[cohort].mortality
            	- bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort]
            	- dead[guild][cohort];

            bm->DebugFluxInfo[ FunctGroupArray[guild].ageGroupGuilds[cohort]][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
            bm->DebugFluxInfo[ FunctGroupArray[guild].ageGroupGuilds[cohort]][loss_id] =
            	FunctGroupArray[guild].processProps[cohort].mortality
            	+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort]
            	+ dead[guild][cohort];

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
        	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        	if(flag_sp){
				Do_Vertebrate_Living(bm, llogfp, guild, WC, bm->atEcologyModule->PB_DL, bm->atEcologyModule->PB_DR, 0.0, 0.0,
						DLscale, DRscale, DCscale, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
						TotVERT, PREYinfo, GRAZEinfo, VERTinfo);
        	}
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
    PelagicBactProcess(bm, llogfp, WC, guild, 0);
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);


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
        bm->DebugInfo[DRguild_id][WC][DiagnostNH_id] = DRremin;
        bm->DebugInfo[DLguild_id][WC][DiagnostNH_id] = DLremin;
        bm->DebugInfo[DLguild_id][WC][DiagnostDL_id] = - DLbreak;
        bm->DebugInfo[DLguild_id][WC][DiagnostDR_id] = DLprodnDR;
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

        bm->DetritusProd[WC][DRdet_id] += DCprodnDR;
        bm->DetritusProd[WC][DLdet_id] += DCprodnDL;


        /* Update global fluxes */
        bm->DetritusProdGlobal[WC][WC][DRdet_id] += DCprodnDR;
        bm->DetritusProdGlobal[WC][WC][DLdet_id] += DCprodnDL;

        /* Diagnostic information storage */
        bm->DebugInfo[DCguild_id][WC][DiagnostDL_id] = DCprodnDL;
        bm->DebugInfo[DCguild_id][WC][DiagnostDR_id] = DCprodnDR;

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
            bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[WC][guild];
        }
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<EPIFAUNA; kij++){
                bm->NutsProd[kij][guild] += bm->NutsProdGlobal[WC][kij][guild];
                bm->NutsLost[kij][guild] += bm->NutsLostGlobal[WC][kij][guild];
                bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[WC][kij][guild];
                bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[WC][kij][guild];
			}
        }
    }

/*******************************************************************************************
The equations for rate of change are therefore:

Large Phytoplankton in the water column
**/
    PhytoPlanktonChangeEqn(bm, llogfp, WC, PLguild_id, 0);
    bm->atEcologyModule->tracerFlux[Diatom_S_i] = bm->atEcologyModule->tracerFlux[FunctGroupArray[PLguild_id].totNTracers[0]] * X_SiN;

/**
Small Phytoplankton in the water column
**/
    PhytoPlanktonChangeEqn(bm, llogfp, WC, PSguild_id, 0);

/**
Microphytobenthos in the water column
**/

    PhytoPlanktonChangeEqn(bm, llogfp, WC, MBguild_id, 0);
    bm->atEcologyModule->tracerFlux[MicroPB_S_i] = bm->atEcologyModule->tracerFlux[FunctGroupArray[MBguild_id].totNTracers[0]] * X_SiN;

/**
Dinoflagellates in the water column
**/
    DinoFlagChangeEqn(bm, llogfp, WC, DFguild_id, 0);
/**
Small zooplankton in the water column
**/
    ZooPlanktonChangeEqn(bm, llogfp, WC, ZSguild_id, 0);

	/**
Mesoooplankton in the water column
**/

    ZooPlanktonChangeEqn(bm, llogfp, WC, ZMguild_id, 0);

/**
Pelagic attached bacteria in the water column
**/

    PelagicBactChangeEqn(bm, llogfp, WC, PBguild_id, 0);

/**
Ammonium in water column
**/
    bm->atEcologyModule->tracerFlux[NH3_i] = DONremin + DLremin + DRremin
		+ FunctGroupArray[PBguild_id].invertProps->releaseNH
		- FunctGroupArray[PBguild_id].invertProps->nitrif
        + bm->NutsProd[WC][NH_id] - bm->NutsLost[WC][NH_id];

    bm->DebugInfo[bm->K_num_tot_sp][WC][DiagnostNH_id] = DONremin + DLremin + DRremin + FunctGroupArray[PBguild_id].invertProps->releaseNH - FunctGroupArray[PBguild_id].invertProps->nitrif;
    bm->DebugInfo[bm->K_num_tot_sp+1][WC][DiagnostNH_id] = bm->atEcologyModule->tracerFlux[NH3_i];

    bm->DebugFluxInfo[NHwcguild_id][gain_id] = DONremin + DLremin + DRremin + FunctGroupArray[PBguild_id].invertProps->releaseNH + bm->NutsProd[WC][NH_id];
    bm->DebugFluxInfo[NHwcguild_id][loss_id] = FunctGroupArray[PBguild_id].invertProps->nitrif + bm->NutsLost[WC][NH_id];
/**
Nitrate in water column
**/
    bm->atEcologyModule->tracerFlux[NO3_i] = FunctGroupArray[PBguild_id].invertProps->nitrif - bm->NutsLost[WC][NO_id];

    bm->DebugFluxInfo[NOwcguild_id][gain_id] = FunctGroupArray[PBguild_id].invertProps->nitrif;
    bm->DebugFluxInfo[NOwcguild_id][loss_id] = bm->NutsLost[WC][NO_id];
/**
Micronutrient in water column - dependent on N flux minus takeup due to primary production
**/
    if(bm->flagmicro){
        bm->atEcologyModule->tracerFlux[MicroNut_i] = (bm->atEcologyModule->tracerFlux[NH3_i] + FunctGroupArray[PBguild_id].invertProps->nitrif + bm->NutsLost[WC][NH_id]) * X_FeN
            - bm->NutsLost[WC][Fe_id];

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = (bm->atEcologyModule->tracerFlux[NH3_i] + FunctGroupArray[PBguild_id].invertProps->nitrif + bm->NutsLost[WC][NH_id]) * X_FeN;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = bm->NutsLost[WC][Fe_id];
    } else {
        bm->atEcologyModule->tracerFlux[MicroNut_i] = 0.0;

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
    }
/**
Labile detritus in the water column
**/

    bm->atEcologyModule->tracerFlux[FunctGroupArray[DLguild_id].totNTracers[0]] =
        bm->DetritusProd[WC][DLdet_id] + bm->atEcologyModule->linkageWCDetritusFlux[bm->current_box][bm->current_layer][DLguild_id]
        - bm->DetritusLost[WC][DLdet_id] - DLbreak - FunctGroupArray[PBguild_id].invertProps->uptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][WC][DiagnostDL_id] = - DLbreak - FunctGroupArray[PBguild_id].invertProps->uptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][WC][DiagnostDL_id] = bm->atEcologyModule->tracerFlux[FunctGroupArray[DLguild_id].totNTracers[0]];

    bm->DebugFluxInfo[DLguild_id][gain_id] = bm->DetritusProd[WC][DLdet_id] + + bm->atEcologyModule->linkageWCDetritusFlux[bm->current_box][bm->current_layer][DLguild_id];
    bm->DebugFluxInfo[DLguild_id][loss_id] = bm->DetritusLost[WC][DLdet_id] + DLbreak + FunctGroupArray[PBguild_id].invertProps->uptakeDL;
/**
Refractory detritus in water column
**/

//    gain = 0;
//    loss = 0;
//
//    gain = FunctGroupArray[PBguild_id].invertProps->prodnDR + DLprodnDR;
//    loss = FunctGroupArray[PBguild_id].invertProps->uptakeDR + DRremin + DRsolDON;

    bm->atEcologyModule->tracerFlux[FunctGroupArray[DRguild_id].totNTracers[0]] =
         + FunctGroupArray[PBguild_id].invertProps->prodnDR
         + bm->atEcologyModule->linkageWCDetritusFlux[bm->current_box][bm->current_layer][DRguild_id]
        - FunctGroupArray[PBguild_id].invertProps->uptakeDR
        + DLprodnDR
        - DRremin - DRsolDON
        + bm->DetritusProd[WC][DRdet_id] - bm->DetritusLost[WC][DRdet_id];


    // Not sure if i should add the dr change to here as well
    bm->DebugInfo[bm->K_num_tot_sp][WC][DiagnostDR_id] =
        - FunctGroupArray[PBguild_id].invertProps->uptakeDR
        + FunctGroupArray[PBguild_id].invertProps->prodnDR
        + DLprodnDR
        - DRremin
        - DRsolDON;


    bm->DebugInfo[bm->K_num_tot_sp+1][WC][DiagnostDR_id] =
    bm->atEcologyModule->tracerFlux[FunctGroupArray[DRguild_id].totNTracers[0]];

    bm->DebugFluxInfo[DRguild_id][gain_id] =
         FunctGroupArray[PBguild_id].invertProps->prodnDR + DLprodnDR + bm->DetritusProd[WC][DRdet_id];
    bm->DebugFluxInfo[DRguild_id][loss_id] = FunctGroupArray[PBguild_id].invertProps->uptakeDR + DRremin + DRsolDON + bm->DetritusLost[WC][DRdet_id];
/**
DON in water column
**/
    bm->atEcologyModule->tracerFlux[DON_i] = DLsolDON + DRsolDON - DONremin + FunctGroupArray[PBguild_id].invertProps->prodnDON;

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + FunctGroupArray[PBguild_id].invertProps->prodnDON;
    bm->DebugFluxInfo[DONguild_id][loss_id] = DONremin;
/**
Oxygen in water column
**/
    bm->atEcologyModule->tracerFlux[Oxygen_i] = - X_ON * ( bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i] );

    bm->DebugFluxInfo[O2guild_id][loss_id] = X_ON * (bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i]);
/**
Dissolved Silica in water column
**/

    bm->atEcologyModule->tracerFlux[Si_i] = r_DSi * DSi - bm->NutsLost[WC][Si_id];

    bm->DebugFluxInfo[Siwcguild_id][gain_id] = r_DSi * DSi;
    bm->DebugFluxInfo[Siwcguild_id][loss_id] = bm->NutsLost[WC][Si_id];
/**
Detrital Silica in water colun
**/

    bm->atEcologyModule->tracerFlux[Det_Si_i] = ((FunctGroupArray[MBguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[MBinv_id])
    + (FunctGroupArray[PLguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[PLinv_id])) * X_SiN - r_DSi * DSi;

    bm->DebugFluxInfo[DSiguild_id][gain_id] = (FunctGroupArray[PLguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[PLinv_id]
        + FunctGroupArray[MBguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;

    bm->DebugFluxInfo[DSiguild_id][loss_id] = r_DSi * DSi;

    if(it_count == 1){
/**
Carcasses in the water column
**/
        bm->atEcologyModule->tracerFlux[FunctGroupArray[DCguild_id].totNTracers[0]] =
        	bm->DetritusProd[WC][DCdet_id]
        	+ bm->atEcologyModule->linkageWCDetritusFlux[bm->current_box][bm->current_layer][DCguild_id]
        	- DCbreak - bm->INVERT_PREYeaten[DCinv_id];

        bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[WC][DCdet_id];
        bm->DebugFluxInfo[DCguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCinv_id];
/**
Gelatinous Zooplankton in the water column
**/
        ZooPlanktonChangeEqn(bm, llogfp, WC, ZGguild_id, 0);
		 bm->atEcologyModule->tracerFlux[FunctGroupArray[ZGguild_id].totNTracers[0]]  +=  - dead[ZGguild_id][adult_id];

/**
Large Carnivorous Zooplankton in the water column
**/
		 ZooPlanktonChangeEqn(bm, llogfp, WC, ZLguild_id, 0);
		 bm->atEcologyModule->tracerFlux[FunctGroupArray[ZLguild_id].totNTracers[0]]  +=  - dead[ZLguild_id][adult_id];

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
            jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * jCEP / (jCEP + aCEP + small_num);
            aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * aCEP / (jCEP + aCEP + small_num);
        }

        guild = CEPguild_id;

		bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[0]] += - jCEPgraze_eaten;
		bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[1]] += - aCEPgraze_eaten;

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
            jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * jPWN / (jPWN + aPWN + small_num);
            aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * aPWN / (jPWN + aPWN + small_num);
        }

        guild = PWNguild_id;
		bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[0]] += - jPWNgraze_eaten;
        bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[1]] += - aPWNgraze_eaten;

        bm->DebugFluxInfo[PWNguild_id][loss_id] += aPWNgraze_eaten;
        bm->DebugFluxInfo[jPWNguild_id][loss_id] += jPWNgraze_eaten;



/**
Vertebrates - if in lowest watercolumn layer than this will all actually happen
 in EpibenthicBox()
**/

        if((bm->current_layer != 0) || waterboundary){

            for(guild=0; guild<nvertsp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].processProps[kij].grow[RN_id] + FunctGroupArray[guild].processProps[kij].grow[SN_id];
                    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[kij].dead + bm->VERT_PREYeaten[guild][kij];

                    if(!(_finite(FunctGroupArray[guild].processProps[kij].grow[RN_id])) || !(_finite(FunctGroupArray[guild].processProps[kij].grow[SN_id])) || !(_finite(FunctGroupArray[guild].processProps[kij].dead)) || !(_finite(bm->VERT_PREYeaten[guild][kij]))){
                        quit("day: %e box-%d-%d %s-%d has growSN: %e, growRN: %e dead: %e, eaten: %e\n",
                            bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guild], kij, FunctGroupArray[guild].processProps[kij].grow[SN_id], FunctGroupArray[guild].processProps[kij].grow[RN_id], FunctGroupArray[guild].processProps[kij].dead, bm->VERT_PREYeaten[guild][kij]);
                    }
                }
            }

            if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
                fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
                for(guild=0; guild<bm->K_num_cohorts; guild++){
                    fprintf(llogfp, "wc %s grow-SN%d %e growRN%d %e dead-%d %e eaten-%d %e\n",
                        bm->spNAME[bm->which_check], guild, FunctGroupArray[bm->which_check].processProps[guild].grow[SN_id], guild, FunctGroupArray[bm->which_check].processProps[guild].grow[RN_id], guild, FunctGroupArray[bm->which_check].processProps[guild].dead, guild, bm->VERT_PREYeaten[bm->which_check][guild]);
                }
            }

            /* Set the TracerFlux values */
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].structNTracers[cohort]] = FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id];
                        bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].resNTracers[cohort]] = FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];
                        bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] =
                        	-(FunctGroupArray[fgIndex].processProps[cohort].dead
                        			+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort]
                        			+ bm->VERT_PREYeaten[fgIndex][cohort]);

                        /*
						if(bm->newmonth && (bm->which_check == fgIndex)){
							fprintf(llogfp, "Time: %e box%d-%d %s-%d totnumdead: %e (dead: %e, eaten: %e)\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[fgIndex], cohort,
								(FunctGroupArray[fgIndex].processProps[cohort].dead + bm->VERT_PREYeaten[fgIndex][cohort]),
								FunctGroupArray[fgIndex].processProps[cohort].dead, bm->VERT_PREYeaten[fgIndex][cohort]);
						}
						*/

                    }
                }
            }

        } else {

            /* If in bottom of water column update eaten only as rest will occur in EpibenthicBox() */
            for(guild=0; guild<nvertsp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[kij].dead + bm->VERT_PREYeaten[guild][kij];
                }
            }

            if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
                fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
                for(guild=0; guild<bm->K_num_cohorts; guild++){
                    fprintf(llogfp, "%s dead-%d %e eaten-%d %e\n",
                        bm->spNAME[bm->which_check], guild, FunctGroupArray[bm->which_check].processProps[guild].dead, guild, bm->VERT_PREYeaten[bm->which_check][guild]);
                }
            }

            /* Set the TracerFlux values */
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] =
                        	-(FunctGroupArray[fgIndex].processProps[cohort].dead
                        			+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][fgIndex][cohort]
                        			+ bm->VERT_PREYeaten[fgIndex][cohort]);

                        // fprintf(llogfp, "wc, bm->atEcologyModule->tracerFlux[FunctGroupArray[%d].NumsTracers[%d]] = %.20e\n", fgIndex, cohort, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]]);


						//if(bm->newmonth && (bm->which_check == fgIndex)){
						/*
						if(bm->newmonth && (bm->which_check == fgIndex)){
							fprintf(llogfp, "Time: %e box%d-%d %s-%d totnumdead: %e (dead: %e, eaten: %e)\n",
								bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[fgIndex], cohort, (FunctGroupArray[fgIndex].processProps[cohort].dead + bm->VERT_PREYeaten[fgIndex][cohort]), FunctGroupArray[fgIndex].processProps[cohort].dead, bm->VERT_PREYeaten[fgIndex][cohort]);
						}
						*/

                    }
                }
            }
        }

/**
Vertebrate biomasses
**/
        for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
            if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
               bm->atEcologyModule->localTracer[FunctGroupArray[fgIndex].totNTracers[0]] = TotVERT[fgIndex];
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
			bm->atEcologyModule->localFish[CEP_Catch_FC1_i] += bm->Catch[bm->current_box][CEPcat_id][CEPmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Catch_FC2_i] += bm->Catch[bm->current_box][CEPcat_id][CEPjig_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Catch_FC13_i] += bm->Catch[bm->current_box][CEPcat_id][CEPtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Catch_FC10_i] += bm->Catch[bm->current_box][PWNcat_id][PWNtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Catch_FC25_i] += bm->Catch[bm->current_box][PWNcat_id][PWNmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Catch_FC26_i] += bm->Catch[bm->current_box][PWNcat_id][PWNptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Catch_FC28_i] += bm->Catch[bm->current_box][ZLcat_id][ZLmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC3_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC9_i] += bm->Catch[bm->current_box][FPLcat_id][FPLpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC17_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC27_i] += bm->Catch[bm->current_box][FPLcat_id][FPLtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC3_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC9_i] += bm->Catch[bm->current_box][FPScat_id][FPSpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC17_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC27_i] += bm->Catch[bm->current_box][FPScat_id][FPStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC3_i] += bm->Catch[bm->current_box][FPOcat_id][FPOmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC9_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC14_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC15_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC18_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC23_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC27_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC29_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC30_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC31_i] += bm->Catch[bm->current_box][FPOcat_id][FPOnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC5_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC11_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC14_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC17_i] += bm->Catch[bm->current_box][FDDcat_id][FDDmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC19_i] += bm->Catch[bm->current_box][FDDcat_id][FDDdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC29_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC31_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC1_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC5_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC14_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC15_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC16_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC17_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC18_i] += bm->Catch[bm->current_box][FDScat_id][FDSdseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC19_i] += bm->Catch[bm->current_box][FDScat_id][FDSline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC23_i] += bm->Catch[bm->current_box][FDScat_id][FDSpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC29_i] += bm->Catch[bm->current_box][FDScat_id][FDStrap3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC30_i] += bm->Catch[bm->current_box][FDScat_id][FDSline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC31_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC14_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC15_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC18_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC23_i] += bm->Catch[bm->current_box][FDBcat_id][FDBpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC29_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC30_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC31_i] += bm->Catch[bm->current_box][FDBcat_id][FDBnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC5_i] += bm->Catch[bm->current_box][FDCcat_id][FDCnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC11_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC14_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC19_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Catch_FC14_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Catch_FC16_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC3_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC9_i] += bm->Catch[bm->current_box][FDEcat_id][FDEseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC14_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC15_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC17_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC27_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC29_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC30_i] += bm->Catch[bm->current_box][FDEcat_id][FDEline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC31_i] += bm->Catch[bm->current_box][FDEcat_id][FDEnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC5_i] += bm->Catch[bm->current_box][FDFcat_id][FDFnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC14_i] += bm->Catch[bm->current_box][FDFcat_id][FDFtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC19_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC30_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC1_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC6_i] += bm->Catch[bm->current_box][FDPcat_id][FDPnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC10_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC11_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC14_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC15_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC16_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC17_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC20_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC23_i] += bm->Catch[bm->current_box][FDPcat_id][FDPpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC26_i] += bm->Catch[bm->current_box][FDPcat_id][FDPptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC29_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC30_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC1_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC14_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC16_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC17_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC29_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC11_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC14_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC16_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC30_i] += bm->Catch[bm->current_box][FMNcat_id][FMNline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC3_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC9_i] += bm->Catch[bm->current_box][FBPcat_id][FBPpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC17_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC27_i] += bm->Catch[bm->current_box][FBPcat_id][FBPtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC6_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC7_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC8_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC12_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC15_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC31_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC14_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC15_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC16_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl4_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC17_i] += bm->Catch[bm->current_box][FVDcat_id][FVDmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC19_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC20_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC29_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC14_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC15_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC16_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC19_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC20_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC14_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC16_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC20_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC23_i] += bm->Catch[bm->current_box][FVScat_id][FVSpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC30_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC3_i] += bm->Catch[bm->current_box][FVBcat_id][FVBmidwc_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC8_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC9_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC14_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC20_i] += bm->Catch[bm->current_box][FVBcat_id][FVBline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC23_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC27_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl6_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC29_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC31_i] += bm->Catch[bm->current_box][FVBcat_id][FVBnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC7_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC8_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC12_i] += bm->Catch[bm->current_box][FVTcat_id][FVTtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC23_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Catch_FC24_i] += bm->Catch[bm->current_box][PINcat_id][PINcull_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Catch_FC3_i] += bm->Catch[bm->current_box][SPcat_id][SPmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Catch_FC9_i] += bm->Catch[bm->current_box][SPcat_id][SPseine2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Catch_FC27_i] += bm->Catch[bm->current_box][SPcat_id][SPtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC6_i] += bm->Catch[bm->current_box][SHBcat_id][SHBnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC15_i] += bm->Catch[bm->current_box][SHBcat_id][SHBtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC17_i] += bm->Catch[bm->current_box][SHBcat_id][SHBmidwc2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC21_i] += bm->Catch[bm->current_box][SHBcat_id][SHBdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC6_i] += bm->Catch[bm->current_box][SHDcat_id][SHDnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC7_i] += bm->Catch[bm->current_box][SHDcat_id][SHDpline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC8_i] += bm->Catch[bm->current_box][SHDcat_id][SHDseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC21_i] += bm->Catch[bm->current_box][SHDcat_id][SHDdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Catch_FC6_i] += bm->Catch[bm->current_box][SHCcat_id][SHCnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Catch_FC21_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Catch_FC30_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC5_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC7_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC19_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC21_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC23_i] += bm->Catch[bm->current_box][SHPcat_id][SHPseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC6_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC14_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC16_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl3_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC21_i] += bm->Catch[bm->current_box][SHRcat_id][SHRline_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC23_i] += bm->Catch[bm->current_box][SHRcat_id][SHRseine_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC31_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet2_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Catch_FC14_i] += bm->Catch[bm->current_box][SSKcat_id][SSKtrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Catch_FC24_i] += bm->Catch[bm->current_box][WHBcat_id][WHBcull_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Catch_FC24_i] += bm->Catch[bm->current_box][WHTcat_id][WHTcull_id][bm->current_layer] * bm->X_CN * mg_2_tonne;

			/* Store discards */
			bm->atEcologyModule->localFish[CEP_Discards_FC1_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC2_i] += bm->Discards[bm->current_box][CEPguild_id][CEPjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC3_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC4_i] += bm->Discards[bm->current_box][CEPguild_id][CEPdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC9_i] += bm->Discards[bm->current_box][CEPguild_id][CEPseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC10_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC12_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC13_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC14_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC15_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC16_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC17_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC25_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC26_i] += bm->Discards[bm->current_box][CEPguild_id][CEPptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC29_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC32_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC1_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC3_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC4_i] += bm->Discards[bm->current_box][PWNguild_id][PWNdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC10_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC13_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC14_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC15_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC16_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC17_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC25_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC26_i] += bm->Discards[bm->current_box][PWNguild_id][PWNptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC29_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC32_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC1_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC2_i] += bm->Discards[bm->current_box][ZGguild_id][ZGjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC9_i] += bm->Discards[bm->current_box][ZGguild_id][ZGseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC12_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC14_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC15_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC16_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC17_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC26_i] += bm->Discards[bm->current_box][ZGguild_id][ZGptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC29_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC32_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC1_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC2_i] += bm->Discards[bm->current_box][ZLguild_id][ZLjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC3_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC4_i] += bm->Discards[bm->current_box][ZLguild_id][ZLdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC9_i] += bm->Discards[bm->current_box][ZLguild_id][ZLseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC14_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC15_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC16_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC17_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC25_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC26_i] += bm->Discards[bm->current_box][ZLguild_id][ZLptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC28_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC29_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC32_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC1_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC2_i] += bm->Discards[bm->current_box][FPL_id][FPLjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC3_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC8_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC9_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC12_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC14_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC15_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC17_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC18_i] += bm->Discards[bm->current_box][FPL_id][FPLdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC25_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC27_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC1_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC2_i] += bm->Discards[bm->current_box][FPS_id][FPSjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC3_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC9_i] += bm->Discards[bm->current_box][FPS_id][FPSpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC12_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC14_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC15_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC17_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC25_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC26_i] += bm->Discards[bm->current_box][FPS_id][FPSptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC27_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC1_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC2_i] += bm->Discards[bm->current_box][FPO_id][FPOjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC3_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC9_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC12_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC14_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC15_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC17_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC18_i] += bm->Discards[bm->current_box][FPO_id][FPOdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC23_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC25_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC26_i] += bm->Discards[bm->current_box][FPO_id][FPOptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC27_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC29_i] += bm->Discards[bm->current_box][FPO_id][FPOtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC30_i] += bm->Discards[bm->current_box][FPO_id][FPOdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC31_i] += bm->Discards[bm->current_box][FPO_id][FPOnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC5_i] += bm->Discards[bm->current_box][FDD_id][FDDnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC10_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC11_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC13_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC14_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC16_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC17_i] += bm->Discards[bm->current_box][FDD_id][FDDmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC19_i] += bm->Discards[bm->current_box][FDD_id][FDDdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC26_i] += bm->Discards[bm->current_box][FDD_id][FDDptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC29_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC30_i] += bm->Discards[bm->current_box][FDD_id][FDDdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC31_i] += bm->Discards[bm->current_box][FDD_id][FDDnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC1_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC5_i] += bm->Discards[bm->current_box][FDS_id][FDSnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC6_i] += bm->Discards[bm->current_box][FDS_id][FDSnet3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC10_i] += bm->Discards[bm->current_box][FDS_id][FDStrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC11_i] += bm->Discards[bm->current_box][FDS_id][FDStrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC12_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC13_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC14_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC15_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC16_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC17_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC18_i] += bm->Discards[bm->current_box][FDS_id][FDSdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC19_i] += bm->Discards[bm->current_box][FDS_id][FDSline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC20_i] += bm->Discards[bm->current_box][FDS_id][FDSline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC23_i] += bm->Discards[bm->current_box][FDS_id][FDSpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC26_i] += bm->Discards[bm->current_box][FDS_id][FDSptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC29_i] += bm->Discards[bm->current_box][FDS_id][FDStrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC30_i] += bm->Discards[bm->current_box][FDS_id][FDSline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC31_i] += bm->Discards[bm->current_box][FDS_id][FDSnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC32_i] += bm->Discards[bm->current_box][FDS_id][FDSmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC1_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC3_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC13_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC14_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC15_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC16_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC17_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC18_i] += bm->Discards[bm->current_box][FDB_id][FDBdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC20_i] += bm->Discards[bm->current_box][FDB_id][FDBdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC23_i] += bm->Discards[bm->current_box][FDB_id][FDBpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC25_i] +=bm->Discards[bm->current_box][FDB_id][FDBmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC26_i] += bm->Discards[bm->current_box][FDB_id][FDBptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC27_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC29_i] += bm->Discards[bm->current_box][FDB_id][FDBtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC30_i] += bm->Discards[bm->current_box][FDB_id][FDBdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC31_i] += bm->Discards[bm->current_box][FDB_id][FDBnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC32_i] += bm->Discards[bm->current_box][FDB_id][FDBmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC4_i] += bm->Discards[bm->current_box][FDC_id][FDCdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC5_i] += bm->Discards[bm->current_box][FDC_id][FDCnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC10_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC11_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC13_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC14_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC15_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC16_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC19_i] += bm->Discards[bm->current_box][FDC_id][FDCdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC26_i] += bm->Discards[bm->current_box][FDC_id][FDCptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC27_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC29_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC32_i] += bm->Discards[bm->current_box][FDC_id][FDCmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC5_i] += bm->Discards[bm->current_box][FDO_id][FDOnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC14_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC16_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC26_i] += bm->Discards[bm->current_box][FDO_id][FDOptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC29_i] += bm->Discards[bm->current_box][FDO_id][FDOtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC1_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC3_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC9_i] += bm->Discards[bm->current_box][FDE_id][FDEseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC14_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC15_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC17_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC18_i] += bm->Discards[bm->current_box][FDE_id][FDEdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC25_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC26_i] += bm->Discards[bm->current_box][FDE_id][FDEptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC27_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC29_i] += bm->Discards[bm->current_box][FDE_id][FDEtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC30_i] += bm->Discards[bm->current_box][FDE_id][FDEline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC31_i] += bm->Discards[bm->current_box][FDE_id][FDEnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC32_i] += bm->Discards[bm->current_box][FDE_id][FDEmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC4_i] += bm->Discards[bm->current_box][FDF_id][FDFdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC5_i] += bm->Discards[bm->current_box][FDF_id][FDFnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC6_i] += bm->Discards[bm->current_box][FDF_id][FDFnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC10_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC11_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC13_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC14_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC15_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC16_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC19_i] += bm->Discards[bm->current_box][FDF_id][FDFline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC20_i] += bm->Discards[bm->current_box][FDF_id][FDFline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC26_i] += bm->Discards[bm->current_box][FDF_id][FDFptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC29_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC30_i] += bm->Discards[bm->current_box][FDF_id][FDFline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC32_i] += bm->Discards[bm->current_box][FDF_id][FDFmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC10_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC14_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC15_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC16_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC18_i] += bm->Discards[bm->current_box][FDM_id][FDMdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC23_i] += bm->Discards[bm->current_box][FDM_id][FDMpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC29_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC30_i] += bm->Discards[bm->current_box][FDM_id][FDMdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC31_i] += bm->Discards[bm->current_box][FDM_id][FDMnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC1_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC6_i] += bm->Discards[bm->current_box][FDP_id][FDPnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC10_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC11_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC14_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC15_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC16_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC17_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC20_i] += bm->Discards[bm->current_box][FDP_id][FDPline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC23_i] += bm->Discards[bm->current_box][FDP_id][FDPpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC26_i] += bm->Discards[bm->current_box][FDP_id][FDPptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC29_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC30_i] += bm->Discards[bm->current_box][FDP_id][FDPline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC1_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC3_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC9_i] += bm->Discards[bm->current_box][FMM_id][FMMseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC10_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC11_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC13_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC14_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC16_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC17_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC26_i] += bm->Discards[bm->current_box][FMM_id][FMMptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC29_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC1_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC10_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC11_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC14_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC15_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC16_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC17_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC20_i] += bm->Discards[bm->current_box][FMN_id][FMNline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC26_i] += bm->Discards[bm->current_box][FMN_id][FMNptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC29_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC30_i] += bm->Discards[bm->current_box][FMN_id][FMNline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC1_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC3_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC5_i] += bm->Discards[bm->current_box][FBP_id][FBPnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC9_i] += bm->Discards[bm->current_box][FBP_id][FBPpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC13_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC14_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC16_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC17_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC25_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC26_i] += bm->Discards[bm->current_box][FBP_id][FBPptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC27_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC3_i] += bm->Discards[bm->current_box][FVO_id][FVOmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC5_i] += bm->Discards[bm->current_box][FVO_id][FVOnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC6_i] += bm->Discards[bm->current_box][FVO_id][FVOnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC7_i] += bm->Discards[bm->current_box][FVO_id][FVOpline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC8_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC12_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC14_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC23_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC29_i] += bm->Discards[bm->current_box][FVO_id][FVOtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC31_i] += bm->Discards[bm->current_box][FVO_id][FVOnet3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC5_i] += bm->Discards[bm->current_box][FVD_id][FVDnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC13_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC14_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC15_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC16_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC17_i] += bm->Discards[bm->current_box][FVD_id][FVDmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC19_i] += bm->Discards[bm->current_box][FVD_id][FVDdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC20_i] += bm->Discards[bm->current_box][FVD_id][FVDdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC26_i] += bm->Discards[bm->current_box][FVD_id][FVDptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC29_i] += bm->Discards[bm->current_box][FVD_id][FVDtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC30_i] += bm->Discards[bm->current_box][FVD_id][FVDdline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC32_i] += bm->Discards[bm->current_box][FVD_id][FVDmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC13_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC14_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC15_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC16_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC19_i] += bm->Discards[bm->current_box][FVV_id][FVVdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC20_i] += bm->Discards[bm->current_box][FVV_id][FVVdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC26_i] += bm->Discards[bm->current_box][FVV_id][FVVptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC3_i] += bm->Discards[bm->current_box][FVS_id][FVSmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC6_i] += bm->Discards[bm->current_box][FVS_id][FVSnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC9_i] += bm->Discards[bm->current_box][FVS_id][FVSseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC11_i] += bm->Discards[bm->current_box][FVS_id][FVStrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC14_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC15_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC16_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC18_i] += bm->Discards[bm->current_box][FVS_id][FVSdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC20_i] += bm->Discards[bm->current_box][FVS_id][FVSdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC23_i] += bm->Discards[bm->current_box][FVS_id][FVSpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC26_i] += bm->Discards[bm->current_box][FVS_id][FVSptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC27_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC29_i] += bm->Discards[bm->current_box][FVS_id][FVStrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC30_i] += bm->Discards[bm->current_box][FVS_id][FVSdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC31_i] += bm->Discards[bm->current_box][FVS_id][FVSnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC1_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC2_i] += bm->Discards[bm->current_box][FVB_id][FVBjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC3_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC4_i] += bm->Discards[bm->current_box][FVB_id][FVBdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC5_i] += bm->Discards[bm->current_box][FVB_id][FVBnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC8_i] += bm->Discards[bm->current_box][FVB_id][FVBseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC9_i] += bm->Discards[bm->current_box][FVB_id][FVBseine3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC12_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC13_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC14_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC15_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC16_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC17_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC19_i] += bm->Discards[bm->current_box][FVB_id][FVBline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC20_i] += bm->Discards[bm->current_box][FVB_id][FVBline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC23_i] += bm->Discards[bm->current_box][FVB_id][FVBseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC26_i] += bm->Discards[bm->current_box][FVB_id][FVBptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC27_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC29_i] += bm->Discards[bm->current_box][FVB_id][FVBtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC31_i] += bm->Discards[bm->current_box][FVB_id][FVBnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC3_i] += bm->Discards[bm->current_box][FVT_id][FVTmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC5_i] += bm->Discards[bm->current_box][FVT_id][FVTnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC7_i] += bm->Discards[bm->current_box][FVT_id][FVTpline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC8_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC12_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC19_i] += bm->Discards[bm->current_box][FVT_id][FVTdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC23_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC27_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC29_i] += bm->Discards[bm->current_box][FVT_id][FVTtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC3_i] += bm->Discards[bm->current_box][PIN_id][PINmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC5_i] += bm->Discards[bm->current_box][PIN_id][PINnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC13_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC14_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC15_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC24_i] += bm->Discards[bm->current_box][PIN_id][PINcull_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC26_i] += bm->Discards[bm->current_box][PIN_id][PINptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC27_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC3_i] += bm->Discards[bm->current_box][SB_id][SBmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC5_i] += bm->Discards[bm->current_box][SB_id][SBnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC7_i] += bm->Discards[bm->current_box][SB_id][SBline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC8_i] += bm->Discards[bm->current_box][SB_id][SBseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC12_i] += bm->Discards[bm->current_box][SB_id][SBtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC19_i] += bm->Discards[bm->current_box][SB_id][SBline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC20_i] += bm->Discards[bm->current_box][SB_id][SBline4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC21_i] += bm->Discards[bm->current_box][SB_id][SBline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC23_i] += bm->Discards[bm->current_box][SB_id][SBseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC27_i] += bm->Discards[bm->current_box][SB_id][SBtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC29_i] += bm->Discards[bm->current_box][SB_id][SBtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC30_i] += bm->Discards[bm->current_box][SB_id][SBline5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC1_i] += bm->Discards[bm->current_box][SP_id][SPmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC2_i] += bm->Discards[bm->current_box][SP_id][SPjig_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC3_i] += bm->Discards[bm->current_box][SP_id][SPmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC5_i] += bm->Discards[bm->current_box][SP_id][SPnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC6_i] += bm->Discards[bm->current_box][SP_id][SPnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC8_i] += bm->Discards[bm->current_box][SP_id][SPseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC9_i] += bm->Discards[bm->current_box][SP_id][SPseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC12_i] += bm->Discards[bm->current_box][SP_id][SPtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC16_i] += bm->Discards[bm->current_box][SP_id][SPtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC17_i] += bm->Discards[bm->current_box][SP_id][SPmidwc3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC23_i] += bm->Discards[bm->current_box][SP_id][SPseine3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC27_i] += bm->Discards[bm->current_box][SP_id][SPtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC29_i] += bm->Discards[bm->current_box][SP_id][SPtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC31_i] += bm->Discards[bm->current_box][SP_id][SPnet3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC3_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC5_i] += bm->Discards[bm->current_box][SHB_id][SHBnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC6_i] += bm->Discards[bm->current_box][SHB_id][SHBnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC10_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC11_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC13_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC14_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC15_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC16_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC17_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC18_i] += bm->Discards[bm->current_box][SHB_id][SHBdseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC19_i] += bm->Discards[bm->current_box][SHB_id][SHBdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC20_i] += bm->Discards[bm->current_box][SHB_id][SHBdline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC21_i] += bm->Discards[bm->current_box][SHB_id][SHBdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC26_i] += bm->Discards[bm->current_box][SHB_id][SHBptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC27_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC29_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC30_i] += bm->Discards[bm->current_box][SHB_id][SHBdline4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC5_i] += bm->Discards[bm->current_box][SHD_id][SHDnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC6_i] += bm->Discards[bm->current_box][SHD_id][SHDnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC7_i] += bm->Discards[bm->current_box][SHD_id][SHDpline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC8_i] += bm->Discards[bm->current_box][SHD_id][SHDseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC12_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC14_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC15_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC16_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC19_i] += bm->Discards[bm->current_box][SHD_id][SHDdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC20_i] += bm->Discards[bm->current_box][SHD_id][SHDdline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC21_i] += bm->Discards[bm->current_box][SHD_id][SHDdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC26_i] += bm->Discards[bm->current_box][SHD_id][SHDptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC27_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC29_i] += bm->Discards[bm->current_box][SHD_id][SHDtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC30_i] += bm->Discards[bm->current_box][SHD_id][SHDdline4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC5_i] += bm->Discards[bm->current_box][SHC_id][SHCnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC6_i] += bm->Discards[bm->current_box][SHC_id][SHCnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC12_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC14_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC15_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC16_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC19_i] += bm->Discards[bm->current_box][SHC_id][SHCdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC21_i] += bm->Discards[bm->current_box][SHC_id][SHCdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC27_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC30_i] += bm->Discards[bm->current_box][SHC_id][SHCdline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC3_i] += bm->Discards[bm->current_box][SHP_id][SHPmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC5_i] += bm->Discards[bm->current_box][SHP_id][SHPnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC6_i] += bm->Discards[bm->current_box][SHP_id][SHPnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC7_i] += bm->Discards[bm->current_box][SHP_id][SHPline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC12_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC19_i] += bm->Discards[bm->current_box][SHP_id][SHPline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC21_i] += bm->Discards[bm->current_box][SHP_id][SHPline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC23_i] += bm->Discards[bm->current_box][SHP_id][SHPseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC26_i] += bm->Discards[bm->current_box][SHP_id][SHPptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC27_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC1_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC6_i] += bm->Discards[bm->current_box][SHR_id][SHRnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC14_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC15_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC16_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC17_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC20_i] += bm->Discards[bm->current_box][SHR_id][SHRline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC21_i] += bm->Discards[bm->current_box][SHR_id][SHRline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC23_i] += bm->Discards[bm->current_box][SHR_id][SHRseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC27_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC29_i] += bm->Discards[bm->current_box][SHR_id][SHRtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC31_i] += bm->Discards[bm->current_box][SHR_id][SHRnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC32_i] += bm->Discards[bm->current_box][SHR_id][SHRmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC5_i] +=  bm->Discards[bm->current_box][SSK_id][SSKnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC6_i] += bm->Discards[bm->current_box][SSK_id][SSKnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC10_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC11_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC12_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC13_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC14_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC15_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC16_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC18_i] += bm->Discards[bm->current_box][SSK_id][SSKseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC19_i] += bm->Discards[bm->current_box][SSK_id][SSKdline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC20_i] += bm->Discards[bm->current_box][SSK_id][SSKdline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC23_i] += bm->Discards[bm->current_box][SSK_id][SSKseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC26_i] += bm->Discards[bm->current_box][SSK_id][SSKptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC27_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC29_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC30_i] += bm->Discards[bm->current_box][SSK_id][SSKdline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC5_i] += bm->Discards[bm->current_box][WHB_id][WHBnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC6_i] += bm->Discards[bm->current_box][WHB_id][WHBnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC7_i] += bm->Discards[bm->current_box][WHB_id][WHBline_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC10_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC14_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC19_i] += bm->Discards[bm->current_box][WHB_id][WHBline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC24_i] += bm->Discards[bm->current_box][WHB_id][WHBcull_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC27_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC29_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC5_i] += bm->Discards[bm->current_box][WHT_id][WHTnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC6_i] += bm->Discards[bm->current_box][WHT_id][WHTnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC8_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC9_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC24_i] += bm->Discards[bm->current_box][WHT_id][WHTcull_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC26_i] += bm->Discards[bm->current_box][WHT_id][WHTptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC29_i] += bm->Discards[bm->current_box][WHT_id][WHTtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHS_Discards_FC5_i] += bm->Discards[bm->current_box][WHS_id][WHSnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHS_Discards_FC6_i] += bm->Discards[bm->current_box][WHS_id][WHSnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHS_Discards_FC29_i] += bm->Discards[bm->current_box][WHS_id][WHStrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC5_i] += bm->Discards[bm->current_box][WDG_id][WDGnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC6_i] += bm->Discards[bm->current_box][WDG_id][WDGnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC10_i] += bm->Discards[bm->current_box][WDG_id][WDGtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC26_i] += bm->Discards[bm->current_box][WDG_id][WDGptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC5_i] += bm->Discards[bm->current_box][REP_id][REPnet_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC6_i] += bm->Discards[bm->current_box][REP_id][REPnet2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC15_i] += bm->Discards[bm->current_box][REP_id][REPtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC19_i] += bm->Discards[bm->current_box][REP_id][REPline4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC20_i] += bm->Discards[bm->current_box][REP_id][REPline3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC21_i] += bm->Discards[bm->current_box][REP_id][REPline2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC26_i] += bm->Discards[bm->current_box][REP_id][REPptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC29_i] += bm->Discards[bm->current_box][REP_id][REPtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC30_i] += bm->Discards[bm->current_box][REP_id][REPline_id] * bm->X_CN * mg_2_tonne;

			/* Recreational Catches */
			bm->atEcologyModule->localFish[Tot_CEP_RecCatch_i] += bm->RecCatch[bm->current_box][CEPguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PWN_RecCatch_i] += bm->RecCatch[bm->current_box][PWNguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZG_RecCatch_i] += bm->RecCatch[bm->current_box][ZGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZL_RecCatch_i] += bm->RecCatch[bm->current_box][ZLguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPL_RecCatch_i] += bm->RecCatch[bm->current_box][FPL_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPS_RecCatch_i] += bm->RecCatch[bm->current_box][FPS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPO_RecCatch_i] += bm->RecCatch[bm->current_box][FPO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVD_RecCatch_i] += bm->RecCatch[bm->current_box][FVD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVV_RecCatch_i] += bm->RecCatch[bm->current_box][FVV_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVS_RecCatch_i] += bm->RecCatch[bm->current_box][FVS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVB_RecCatch_i] += bm->RecCatch[bm->current_box][FVB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVT_RecCatch_i] += bm->RecCatch[bm->current_box][FVT_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVO_RecCatch_i] += bm->RecCatch[bm->current_box][FVO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMM_RecCatch_i] += bm->RecCatch[bm->current_box][FMM_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMN_RecCatch_i] += bm->RecCatch[bm->current_box][FMN_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FBP_RecCatch_i] += bm->RecCatch[bm->current_box][FBP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDD_RecCatch_i] += bm->RecCatch[bm->current_box][FDD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDS_RecCatch_i] += bm->RecCatch[bm->current_box][FDS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDB_RecCatch_i] += bm->RecCatch[bm->current_box][FDB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDC_RecCatch_i] += bm->RecCatch[bm->current_box][FDC_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDE_RecCatch_i] += bm->RecCatch[bm->current_box][FDE_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDF_RecCatch_i] += bm->RecCatch[bm->current_box][FDF_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDM_RecCatch_i] += bm->RecCatch[bm->current_box][FDM_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDO_RecCatch_i] += bm->RecCatch[bm->current_box][FDO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDP_RecCatch_i] += bm->RecCatch[bm->current_box][FDP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHB_RecCatch_i] += bm->RecCatch[bm->current_box][SHB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHD_RecCatch_i] += bm->RecCatch[bm->current_box][SHD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHC_RecCatch_i] += bm->RecCatch[bm->current_box][SHC_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHP_RecCatch_i] += bm->RecCatch[bm->current_box][SHP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHR_RecCatch_i] += bm->RecCatch[bm->current_box][SHR_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SSK_RecCatch_i] += bm->RecCatch[bm->current_box][SSK_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SB_RecCatch_i] += bm->RecCatch[bm->current_box][SB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SP_RecCatch_i] += bm->RecCatch[bm->current_box][SP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_REP_RecCatch_i] += bm->RecCatch[bm->current_box][REP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PIN_RecCatch_i] += bm->RecCatch[bm->current_box][PIN_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WDG_RecCatch_i] += bm->RecCatch[bm->current_box][WDG_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHB_RecCatch_i] += bm->RecCatch[bm->current_box][WHB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHT_RecCatch_i] += bm->RecCatch[bm->current_box][WHT_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHS_RecCatch_i] += bm->RecCatch[bm->current_box][WHS_id] * bm->X_CN * mg_2_tonne;

			/* Total Catches */
			bm->atEcologyModule->localFish[Tot_CEP_Catch_i] += bm->totcatch[CEPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PWN_Catch_i] += bm->totcatch[PWNcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZL_Catch_i] += bm->totcatch[ZLcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPL_Catch_i] += bm->totcatch[FPLcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPS_Catch_i] += bm->totcatch[FPScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPO_Catch_i] += bm->totcatch[FPOcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVD_Catch_i] += bm->totcatch[FVDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVV_Catch_i] += bm->totcatch[FVVcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVS_Catch_i] += bm->totcatch[FVScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVB_Catch_i] += bm->totcatch[FVBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVT_Catch_i] += bm->totcatch[FVTcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVO_Catch_i] += bm->totcatch[FVOcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMM_Catch_i] += bm->totcatch[FMMcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMN_Catch_i] += bm->totcatch[FMNcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FBP_Catch_i] += bm->totcatch[FBPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDD_Catch_i] += bm->totcatch[FDDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDS_Catch_i] += bm->totcatch[FDScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDB_Catch_i] += bm->totcatch[FDBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDC_Catch_i] += bm->totcatch[FDCcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDE_Catch_i] += bm->totcatch[FDEcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDF_Catch_i] += bm->totcatch[FDFcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDM_Catch_i] += bm->totcatch[FDMcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDO_Catch_i] += bm->totcatch[FDOcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDP_Catch_i] += bm->totcatch[FDPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHB_Catch_i] += bm->totcatch[SHBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHD_Catch_i] += bm->totcatch[SHDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHC_Catch_i] += bm->totcatch[SHCcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHP_Catch_i] += bm->totcatch[SHPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHR_Catch_i] += bm->totcatch[SHRcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SSK_Catch_i] += bm->totcatch[SSKcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SB_Catch_i] += bm->totcatch[SBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SP_Catch_i] += bm->totcatch[SPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_REP_Catch_i] += bm->totcatch[REPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PIN_Catch_i] += bm->totcatch[PINcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WDG_Catch_i] += bm->totcatch[WDGcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHB_Catch_i] += bm->totcatch[WHBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHT_Catch_i] += bm->totcatch[WHTcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHS_Catch_i] += bm->totcatch[WHScat_id] * bm->X_CN * mg_2_tonne;

			/* Total Discards */
			bm->atEcologyModule->localFish[Tot_CEP_Discards_i] += bm->totdiscards[CEPguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PWN_Discards_i] += bm->totdiscards[PWNguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZG_Discards_i] += bm->totdiscards[ZGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZL_Discards_i] += bm->totdiscards[ZLguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPL_Discards_i] += bm->totdiscards[FPL_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPS_Discards_i] += bm->totdiscards[FPS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPO_Discards_i] += bm->totdiscards[FPO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVD_Discards_i] += bm->totdiscards[FVD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVV_Discards_i] += bm->totdiscards[FVV_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVS_Discards_i] += bm->totdiscards[FVS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVB_Discards_i] += bm->totdiscards[FVB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVT_Discards_i] += bm->totdiscards[FVT_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVO_Discards_i] += bm->totdiscards[FVO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMM_Discards_i] += bm->totdiscards[FMM_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMN_Discards_i] += bm->totdiscards[FMN_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FBP_Discards_i] += bm->totdiscards[FBP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDD_Discards_i] += bm->totdiscards[FDD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDS_Discards_i] += bm->totdiscards[FDS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDB_Discards_i] += bm->totdiscards[FDB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDC_Discards_i] += bm->totdiscards[FDC_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDE_Discards_i] += bm->totdiscards[FDE_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDF_Discards_i] += bm->totdiscards[FDF_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDM_Discards_i] += bm->totdiscards[FDM_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDO_Discards_i] += bm->totdiscards[FDO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDP_Discards_i] += bm->totdiscards[FDP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHB_Discards_i] += bm->totdiscards[SHB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHD_Discards_i] += bm->totdiscards[SHD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHC_Discards_i] += bm->totdiscards[SHC_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHP_Discards_i] += bm->totdiscards[SHP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHR_Discards_i] += bm->totdiscards[SHR_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SSK_Discards_i] += bm->totdiscards[SSK_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SB_Discards_i] += bm->totdiscards[SB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SP_Discards_i] += bm->totdiscards[SP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_REP_Discards_i] += bm->totdiscards[REP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PIN_Discards_i] += bm->totdiscards[PIN_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WDG_Discards_i] += bm->totdiscards[WDG_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHB_Discards_i] += bm->totdiscards[WHB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHT_Discards_i] += bm->totdiscards[WHT_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHS_Discards_i] += bm->totdiscards[WHS_id] * bm->X_CN * mg_2_tonne;

			/* Total Effort - already per day so no need to scale by timestep size */
			bm->atEcologyModule->localFish[Tot_Effort_FC1_i] += bm->Effort[bm->current_box][midwcCEP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC2_i] += bm->Effort[bm->current_box][jigCEP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC3_i] += bm->Effort[bm->current_box][midwcFP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC4_i] += bm->Effort[bm->current_box][dredgeBFS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC5_i] += bm->Effort[bm->current_box][netFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC6_i] += bm->Effort[bm->current_box][netSH_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC7_i] += bm->Effort[bm->current_box][plineFVO_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC8_i] += bm->Effort[bm->current_box][pseineFVO_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC9_i] += bm->Effort[bm->current_box][pseineFP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC10_i] += bm->Effort[bm->current_box][trapBMS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC11_i] += bm->Effort[bm->current_box][trapFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC12_i] += bm->Effort[bm->current_box][dtrawlBMS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC13_i] += bm->Effort[bm->current_box][dtrawlCEP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC14_i] += bm->Effort[bm->current_box][dtrawlFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC15_i] += bm->Effort[bm->current_box][dtrawlFDB_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC16_i] += bm->Effort[bm->current_box][dtrawlFDO_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC17_i] += bm->Effort[bm->current_box][midwcFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC18_i] += bm->Effort[bm->current_box][dseineFDB_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC19_i] += bm->Effort[bm->current_box][dlineFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC20_i] += bm->Effort[bm->current_box][dlineFVS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC21_i] += bm->Effort[bm->current_box][dlineSH_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC22_i] += bm->Effort[bm->current_box][diveBG_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC23_i] += bm->Effort[bm->current_box][pseineFVS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC24_i] += bm->Effort[bm->current_box][cullPIN_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC25_i] += bm->Effort[bm->current_box][midwcPWN_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC26_i] += bm->Effort[bm->current_box][ptrawlPWN_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC27_i] += bm->Effort[bm->current_box][dtrawlFBP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC28_i] += bm->Effort[bm->current_box][midwcZL_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC29_i] += bm->Effort[bm->current_box][trapFDE_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC30_i] += bm->Effort[bm->current_box][dlineFDE_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC31_i] += bm->Effort[bm->current_box][netFDE_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC32_i] += bm->Effort[bm->current_box][mowMA_id];
			bm->atEcologyModule->localFish[Tot_Effort_Recfish_i] += bm->Effort[bm->current_box][recfish_id];
/**
Size/age distributions for catch, discards (and bycatch)
**/
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        bm->atEcologyModule->localFish[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] *  bm->dt;
                        bm->atEcologyModule->localFish[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] *  bm->dt;
                    }
                }
            }
        }

/**
Diagnostic variables and ecological indicators
**/
        if(bm->current_layer == (bm->boxes[bm->current_box].nz - 1)){
            /* If top layer just set global average for this box to the value for this layer */
            bm->atEcologyModule->localDiag[PelDem_ratio_i] = PDratio;
            bm->atEcologyModule->localDiag[PiscPlank_ratio_i] = FVFPratio;
            bm->atEcologyModule->localDiag[DivCount_i] = DivHere;
        } else {
            /* Else increment the global average values */
            bm->atEcologyModule->localDiag[PelDem_ratio_i] = PDratio / bm->boxes[bm->current_box].nz;
            bm->atEcologyModule->localDiag[PiscPlank_ratio_i] = FVFPratio / bm->boxes[bm->current_box].nz;
            bm->atEcologyModule->localDiag[PelDem_ratio_i] = PDratio / bm->boxes[bm->current_box].nz;
            if(DivHere > bm->atEcologyModule->localDiag[DivCount_i])
                bm->atEcologyModule->localDiag[DivCount_i] = DivHere;
        }

        /* Save growth and grazing values */
        for(guild = 0; guild < bm->K_num_tot_sp; guild++){

            if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
                for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
                	bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]] += FunctGroupArray[guild].processProps[cohort].growth;
                    bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]+= FunctGroupArray[guild].processProps[cohort].grazing;
                }
            }
        }
        /* For bottom water column layer save this info in EpibenthicBox() */
        if(bm->current_layer){

            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){

                	for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

                        bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] += FunctGroupArray[fgIndex].processProps[cohort].GrazeLive;
                        bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] +=  FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id] +  FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];

                    }
                }
            }
        }
	}

	/* Update mortality estimates - these will be multipled by dt during the integration step of the code */
    for(guild=0; guild<bm->K_num_vert_sp; guild++){

        /* For use in pseudo F estimate */
        fished_chrt = (int)(bm->SP_prms[guild][Age95pcntV_id]);
        if(fished_chrt < (bm->K_num_cohorts/2))
            fished_chrt = (bm->K_num_cohorts/2);

        /* This value will also take into account other forms of mortality - linear + quadratic. Think that
         * theF value should just be loss due to fishing.
         * Question is if the M value should include the other forms of mortality
         * - might need to break the dead into fished and naturalDead.
         *
         * */


        bm->calcFnum[guild][current_id] = (FunctGroupArray[guild].processProps[fished_chrt].dead);// - bm->VERT_PREYeaten[guild][fished_chrt]);

        /* For use in pseudo M estimate */
        bm->calcMnum[guild][current_id] += bm->VERT_PREYeaten[guild][fished_chrt];

//        for(n = 0; n < FunctGroupArray[guild].numCohorts; n++)
//            bm->calcMnum[guild][current_id] += bm->VERT_PREYeaten[guild][n];

        //+ add the vertebrate linked mortality
    }

	/* Now do invertebrates */
    for(guild=bm->K_num_vert_sp; guild<bm->K_num_tot_sp; guild++){

		//fished_chrt = (FunctGroupArray[guild].numCohorts/2);
		fished_chrt = 0;
        bm->calcFnum[guild][current_id] = dead[guild][fished_chrt];
        bm->calcTrackedMort[guild][0][0][ongoingF_id] += (dead[guild][fished_chrt] * bm->dt);

		/* For use in pseudo M estimate */
		if(FunctGroupArray[guild].isPrey == TRUE){
       		bm->calcMnum[guild][current_id] +=
       			(bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
       			 + FunctGroupArray[guild].processProps[fished_chrt].mortality
       			 + bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][0]);

		}else{
	        bm->calcMnum[guild][current_id] += (FunctGroupArray[guild].processProps[fished_chrt].mortality
				+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][0]);
		}
	}

/* Temperature */
   bm->atEcologyModule->localTracer[Temp_i] = H2Otemp;

/* Chl_a  */

   bm->atEcologyModule->localTracer[Chl_a_i] = (FunctGroupArray[PLguild_id].invertProps->chl + FunctGroupArray[PSguild_id].invertProps->chl
	   + FunctGroupArray[MBguild_id].invertProps->chl + FunctGroupArray[DFguild_id].invertProps->chl)/X_CHLN;

/* Recyc_N */
    bm->atEcologyModule->diagFlux[Recyc_N_i] += FunctGroupArray[ZMguild_id].invertProps->releaseNH + FunctGroupArray[ZSguild_id].invertProps->releaseNH + RecycledNHglobal +
        DLremin + DRremin + DONremin + FunctGroupArray[PBguild_id].invertProps->releaseNH;

/* MPB_PProd */

    bm->atEcologyModule->diagFlux[Don_Prod_i] += DLsolDON + DRsolDON - DONremin
    	+ FunctGroupArray[PBguild_id].invertProps->prodnDON;

    bm->atEcologyModule->tracerFlux[Nitrification_i] = FunctGroupArray[PBguild_id].invertProps->nitrif;

/* check diagnostics */
    if(bm->which_check < not_tracking_flux){
        if(it_count == 1){
           bm->atEcologyModule->localTracer[DiagNGain_i] = bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
           bm->atEcologyModule->localTracer[DiagNLoss_i] = bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
           bm->atEcologyModule->localTracer[DiagNFlux_i] = (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;

        } else {
           bm->atEcologyModule->localTracer[DiagNGain_i] += bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
           bm->atEcologyModule->localTracer[DiagNLoss_i] += bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
           bm->atEcologyModule->localTracer[DiagNFlux_i] += (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;
        }
    }


    if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart))
        Call_Diagnostics(bm,WC,llogfp,0);

    if(bm->checkbiom && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart)){
		fprintf(llogfp, "Watercolumnbox\n");
        TotalAbundance(bm, bm->dt, 1, llogfp);
    }

/* test flux balance */
    wcFlux = 0;
    wcFlux1 = 0;
    wcFlux2 = 0;
    wcFlux3 = 0;
    wcFishing = 0;
    if (bm->ecotest > 1) {
       wcFlux1 =
    	   bm->atEcologyModule->tracerFlux[NH3_i] +
    	   bm->atEcologyModule->tracerFlux[NO3_i] +
    	   bm->atEcologyModule->tracerFlux[DON_i] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[MBguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[PLguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[DFguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[PSguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[ZSguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[DLguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[DRguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->tracerFlux[FunctGroupArray[DCguild_id].totNTracers[0]];

       if( it_count == 1 ){
           wcFlux2global = 0.0;
           wcFlux2 = 0.0;

           for(guild=0; guild<bm->K_num_vert_sp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    wcFlux2 += ( FunctGroupArray[guild].processProps[kij].grow[SN_id] +  FunctGroupArray[guild].processProps[kij].grow[RN_id])*VERTinfo[guild][kij][DEN_id] / bm->cell_vol
                   + (FunctGroupArray[guild].processProps[kij].dead + bm->VERT_PREYeaten[guild][kij])*(VERTinfo[guild][kij][SN_id] + VERTinfo[guild][kij][RN_id]) / bm->cell_vol;
                }
           }

            wcFlux3 =
            	bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[0]] +
            	bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[1]] +
            	bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[0]] +
            	bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[1]] +
            	bm->atEcologyModule->tracerFlux[FunctGroupArray[ZLguild_id].totNTracers[0]]  +
            	bm->atEcologyModule->tracerFlux[FunctGroupArray[ZGguild_id].totNTracers[0]]  +
                bm->atEcologyModule->tracerFlux[FunctGroupArray[ZMguild_id].totNTracers[0]];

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
                        wcFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol * bm->dt + small_num);
                    } else {
                        wcFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol * bm->dt + small_num);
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

            MaxFluxCheck(bm, VERTinfo, WC, &flux_sp, &max_flux_id, &flux_model_id, &fluxnum, llogfp);
			if(flux_model_id > -1){
				switch(flux_model_id){
				case WC:
					fprintf(llogfp,"WaterColumnBox: biggest watercolumn flux was wcFlux[%s] = %e\n", bm->spNAME[flux_sp], bm->atEcologyModule->tracerFlux[max_flux_id]);
					break;
				case SED:
				case EPIFAUNA:
					fprintf(llogfp,"WaterColumnBox: Can't give details of imbalance as flux location mis-set\n");
					break;
				case growth_id:
					fprintf(llogfp,"WaterColumnBox: biggest flux is due to the growth of %s-%d\n", bm->spNAME[flux_sp], fluxnum);
					break;
				case death_id:
					fprintf(llogfp,"WaterColumnBox: biggest flux is due to the death of %s-%d\n", bm->spNAME[flux_sp], fluxnum);
					break;
				default:
					quit("No such flux_model defined - how did it get here in the EpibenthicBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");

            /* Check diagnostic terms */
            if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart))
                Call_Diagnostics(bm,WC,llogfp,0);

            /* List all figures */
			fprintf(llogfp, "WaterColumnBox\n");

            PrintFlux(bm, WC, VERTinfo, noqnan_n_fail, wcFlux, wcFlux1, wcFlux2, wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);

            printf("\nbox: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e)\n",
                bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3);

            Textfile_Dump(bm, llogfp);
            quit("Error on flux balance in water column cell on day: %e, in box: %d, layer: %d, wcFlux: %e\n",
                bm->dayt, bm->current_box, bm->current_layer, wcFlux);

       }
      if ( ((verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)) || (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop))){
            /* List all figures */
		   fprintf(llogfp, "debug Water_Column_Box, bm->current_box = %d, currentLayer = %d, it_count = %d\n", bm->current_box, bm->current_layer, it_count);
           PrintFlux(bm, WC, VERTinfo, noqnanverbose, wcFlux, wcFlux1, wcFlux2, wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);

           if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
                fprintf(llogfp, "Prey eaten values at end of water column box \n");
                printEatDiagnostics(bm, llogfp, 0, WC, 1);
            }
      }
    }

   if(!(_finite( bm->atEcologyModule->tracerFlux[NH3_i] ))){

       fprintf(llogfp, "WC Box debug\n");
        /* Check diagnostic terms */
        Call_Diagnostics(bm,WC,llogfp,1);

        /* List all figures */
        PrintFlux(bm, WC, VERTinfo, qnancheck, wcFlux, wcFlux1, wcFlux2, wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);

        Textfile_Dump(bm, llogfp);
        quit("Got an QNAN result box: %d, layer: %d on day: %e wcFlux: %e, volume = %e\n",
            bm->current_box, bm->current_layer, bm->dayt, wcFlux, bm->boxes[bm->current_box].volume[bm->current_layer]);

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
  double   DIN = 0;


  /* Define benthic bacteria names */
  double   hO_BB = 0,Adsorp_NH = 0;

  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DONremin = 0, DCbreak = 0,
      DCprodnDR = 0, DCprodnDL = 0;

  /* Define nitrification-denitrification names */
  double   Remin = 0, ReminNet = 0, Nitrification = 0, Nitrific_eff = 0,  Denitrific_eff = 0,
      Denitrification = 0, DRsolDON = 0;

  /* Define pool = 0, flux and flag names */
  double   smFlux = 0;

  double   flux_correct = 0, DivHere = 0;

  int guild = 0, flag_sp = 0, kij = 0, fished_chrt = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int      flux_sp = -1;
  int      fluxnum = -1;

  FPTYPE Si_Flux =  0.0;

  // Added by bec to stop run time errors.
  DCprodnDL = 0;
  DCbreak = 0;
  DCprodnDR = 0;

  /* Initialise diagnostic tracer */
  initialiseEcologyArrays(bm, SED, it_count);

  if(verbose > 1)
        fprintf(llogfp,"Sediment processes running now (it_count = %d), box = %d, layer = %d, t = %e\n", it_count, bm->current_box, bm->current_layer, bm->dayt);


/**
Begin by transferring tracer values from array argument to local variables
(see Table above):
**/
    PL  = bm->atEcologyModule->localSed[FunctGroupArray[PLguild_id].totNTracers[0]];
    PS  = bm->atEcologyModule->localSed[FunctGroupArray[PSguild_id].totNTracers[0]];
    DF  = bm->atEcologyModule->localSed[FunctGroupArray[DFguild_id].totNTracers[0]];
    BB  = bm->atEcologyModule->localSed[FunctGroupArray[BBguild_id].totNTracers[0]];
    MB  = bm->atEcologyModule->localSed[FunctGroupArray[MBguild_id].totNTracers[0]];
    BO  = bm->atEcologyModule->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];
    BD  = bm->atEcologyModule->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
    BC  = bm->atEcologyModule->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
    DL  = bm->atEcologyModule->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
    DC  = bm->atEcologyModule->localSed[FunctGroupArray[DCguild_id].totNTracers[0]];
    DR  = bm->atEcologyModule->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];

    DON = bm->atEcologyModule->localSed[DON_i];
    NH  = bm->atEcologyModule->localSed[NH3_i];
    NO  = bm->atEcologyModule->localSed[NO3_i];
    O2  = bm->atEcologyModule->localSed[Oxygen_i];
    IRR = bm->atEcologyModule->localSed[Light_i];
    Si  = bm->atEcologyModule->localSed[Si_i];
    DSi = bm->atEcologyModule->localSed[Det_Si_i];
    Fe  = bm->atEcologyModule->localSed[MicroNut_i];


	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].habitat_type == SED &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||
				FunctGroupArray[guild].invert_type == LG_PHY ||
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					FunctGroupArray[guild].invertProps->SP_IRR = bm->atEcologyModule->localSed[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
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

    if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        printEatDiagnostics(bm, llogfp, 0, SED, 0);
        printEatDiagnostics(bm, llogfp, 0, SED, 1);
    }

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
    PhytoPlanktonProcess(bm, llogfp, SED, guild, 0);
/**
Natural Mortality
Phytoplankton suffer natural mortality in the sediment:
**/
    guild = PLguild_id;
    PhytoPlanktonProcess(bm, llogfp, SED, guild, 0);

    guild = PSguild_id;
    PhytoPlanktonProcess(bm, llogfp, SED, guild, 0);

    guild = DFguild_id;
    DinoFlagProcess(bm, llogfp, SED, guild, 0);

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
        hO_BB = Oxygen(1, O2, 0.0, 0.0, FunctGroupArray[guild].invertProps->mD);
        bm->atEcologyModule->BB_DL = BB * Bact_stim * XBB_DL * hO_BB
            / (Bact_stim * XBB_DL * hO_BB + Bact_stim * XBB_DR * hO_BB + small_num);
        bm->atEcologyModule->BB_DR = BB * Bact_stim * XBB_DR * hO_BB
            / (Bact_stim * XBB_DL * hO_BB + Bact_stim * XBB_DR * hO_BB + small_num);
    } else {
        bm->atEcologyModule->BB_DL = 0.0;
        bm->atEcologyModule->BB_DR = 0.0;
    }

    /** Meiofauna **/
    guild = BOguild_id;
    ZooPlanktonProcess(bm, llogfp, SED, guild, 0);

    /** Benthic deposit feeders **/
    if(it_count == 1){
        guild = BDguild_id;
        ZooPlanktonProcess(bm, llogfp, SED, guild, 0);

        /** Carnivorous infauna **/
        guild = BCguild_id;
        ZooPlanktonProcess(bm, llogfp, SED, guild, 0);

/**
Bioturbation and Bioiirigation effects of feeding
**/
        Turbatn_contribs = KTUR_BC * FunctGroupArray[BCguild_id].processProps[0].grazing + KTUR_BD * FunctGroupArray[BDguild_id].processProps[0].grazing;
        Irrig_contribs = KIRR_BD * FunctGroupArray[BDguild_id].processProps[0].grazing + KIRR_BC * FunctGroupArray[BCguild_id].processProps[0].grazing + KIRR_BO * FunctGroupArray[BOguild_id].processProps[0].grazing;

        if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
        	fprintf(llogfp, "WC - Turbatn_contribs = %.20e\n", Turbatn_contribs);
		}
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
    SedBactProcess(bm, llogfp, SED, guild, 0);
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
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
        bm->DebugInfo[DRsedguild_id][SED][DiagnostNHsed_id] = DRremin;
        bm->DebugInfo[DLsedguild_id][SED][DiagnostNHsed_id] = DLremin;
        bm->DebugInfo[DLsedguild_id][SED][DiagnostDLsed_id] = - DLbreak;
        bm->DebugInfo[DLsedguild_id][SED][DiagnostDRsed_id] = DLprodnDR;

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

        bm->DetritusProd[SED][DRdet_id] += DCprodnDR;
        bm->DetritusProd[SED][DLdet_id] += DCprodnDL;
        bm->DetritusProdGlobal[SED][SED][DRdet_id] += DCprodnDR;
        bm->DetritusProdGlobal[SED][SED][DLdet_id] += DCprodnDL;

        /* Diagnostic information storage */
        bm->DebugInfo[DCsedguild_id][SED][DiagnostDRsed_id] = DCprodnDR;
        bm->DebugInfo[DCsedguild_id][SED][DiagnostDLsed_id] = DCprodnDL;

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

    ReminNet = max((
    		Remin
    		+ Fben_den * FunctGroupArray[BDguild_id].invertProps->releaseNH
    		- FunctGroupArray[MBguild_id].invertProps->uptakeNH
    		+ FunctGroupArray[BBguild_id].invertProps->releaseNH
    		+ Fben_den * FunctGroupArray[BOguild_id].invertProps->releaseNH)
    		, 0.0);


//    ReminNet = max((Remin + FunctGroupArray[BBguild_id].invertProps->releaseNH + Fben_den * (FunctGroupArray[BOguild_id].invertProps->releaseNH + FunctGroupArray[BDguild_id].invertProps->releaseNH) - FunctGroupArray[MBguild_id].invertProps->uptakeNH), 0.0);

    Nitrific_eff = Dmax * max ( (1.0 - ReminNet * smLayerThick / R_0), 0);

    /** Nitrification = Remin * Nitrific_eff;     **/
    Nitrification = ReminNet* Nitrific_eff;

    Denitrific_eff = min (ReminNet * smLayerThick/ R_D, 1.0);

    Denitrification = Nitrification * Denitrific_eff;

	//ReminNet = Remin - FunctGroupArray[MBguild_id].processProps[0].growth;
    ReminNet = Remin - FunctGroupArray[MBguild_id].processProps[0].growth;

    /* Diagnostic information storage */
    bm->DebugInfo[DRsedguild_id][SED][DiagnostNHsed_id] = Remin - Nitrification;

/*******************************************************************************************
Reconcile global consumption for adaptive timestep
*/
    if(it_count != 1){
        for(guild=0; guild<nprey_id; guild++){
            bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[SED][guild];
        }
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<EPIFAUNA; kij++){
                bm->NutsProd[kij][guild] += bm->NutsProdGlobal[SED][kij][guild];
                bm->NutsLost[kij][guild] += bm->NutsLostGlobal[SED][kij][guild];
                bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[SED][kij][guild];
                bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[SED][kij][guild];
            }
        }
    }

/**********************************************************************************
The equations for rate of change of tracers are:

Large Phytoplankton in sediment
**/
    PhytoPlanktonChangeEqn(bm, llogfp, SED, PLguild_id, 0);
    bm->atEcologyModule->sedFlux[Diatom_S_i] = bm->atEcologyModule->sedFlux[FunctGroupArray[PLguild_id].totNTracers[0]] * X_SiN;

/**
Small phytoplankton in sediment
**/
    PhytoPlanktonChangeEqn(bm, llogfp, SED, PSguild_id, 0);

/**
Dinoflagellates in sediment
**/
    DinoFlagChangeEqn(bm, llogfp, SED, DFguild_id, 0);

/**
Microphytobenthos in sediment
**/

	guild = MBguild_id;
	PhytoPlanktonChangeEqn(bm, llogfp, SED, MBguild_id, 0);
	bm->atEcologyModule->sedFlux[MicroPB_S_i] = bm->atEcologyModule->sedFlux[FunctGroupArray[MBguild_id].totNTracers[0]] * X_SiN;

/**
Bacteria in the sediment
**/
	guild = BBguild_id;
	SedBactChangeEqn(bm, llogfp, SED, guild, 0);

/**
Meiobenthos in the sediment
**/
	guild = BOguild_id;
	ZooPlanktonChangeEqn(bm, llogfp, SED, guild, 0);
/**
Deposit feeders in the sediment
**/
    if(it_count == 1){
		guild = BDguild_id;
		ZooPlanktonChangeEqn(bm, llogfp, SED, guild, 0);

/**
Infaunal carnivores in the sediment
**/
		guild = BCguild_id;
		ZooPlanktonChangeEqn(bm, llogfp, SED, guild, 0);
    }
/**
Ammonium in sediment
**/
	bm->atEcologyModule->sedFlux[NH3_i] =  Remin - Nitrification + FunctGroupArray[BBguild_id].invertProps->releaseNH
        + bm->NutsProd[SED][NH_id] - bm->NutsLost[SED][NH_id];

    bm->DebugInfo[bm->K_num_tot_sp][SED][DiagnostNHsed_id] = Remin - Nitrification + FunctGroupArray[BBguild_id].invertProps->releaseNH;
    bm->DebugInfo[bm->K_num_tot_sp+1][SED][DiagnostNHsed_id] = bm->atEcologyModule->sedFlux[NH3_i];

    bm->DebugFluxInfo[NHsedguild_id][gain_id] = Remin + FunctGroupArray[BBguild_id].invertProps->releaseNH + bm->NutsProd[SED][NH_id];
    bm->DebugFluxInfo[NHsedguild_id][loss_id] = Nitrification + bm->NutsLost[SED][NH_id];

/**
Nitrate in sediment
**/
    bm->atEcologyModule->sedFlux[NO3_i] = Nitrification - Denitrification - bm->NutsLost[SED][NO_id];

    bm->DebugFluxInfo[NOsedguild_id][gain_id] = Nitrification;
    bm->DebugFluxInfo[NOsedguild_id][loss_id] = Denitrification + bm->NutsLost[SED][NO_id];

/**
Micronutrient in sediment - dependent on N flux minus takeup due to primary production
**/
    if(bm->flagmicro){
        bm->atEcologyModule->sedFlux[MicroNut_i] = (bm->atEcologyModule->sedFlux[NH3_i] + Nitrification + bm->NutsLost[SED][NH_id]) * X_FeN
            - bm->NutsLost[SED][Fe_id];

        bm->DebugFluxInfo[Fesedguild_id][gain_id] = (bm->atEcologyModule->sedFlux[NH3_i] + Nitrification + bm->NutsLost[SED][NH_id]) * X_FeN;
        bm->DebugFluxInfo[Fesedguild_id][loss_id] = bm->NutsLost[SED][Fe_id];
    } else {
        bm->atEcologyModule->sedFlux[MicroNut_i] = 0.0;

        bm->DebugFluxInfo[Fesedguild_id][gain_id] = 0.0;
        bm->DebugFluxInfo[Fesedguild_id][loss_id] = 0.0;
    }

/**
Labile detritus in sediment
**/
	bm->atEcologyModule->sedFlux[FunctGroupArray[DLguild_id].totNTracers[0]] =  bm->DetritusProd[SED][DLdet_id]
	    + bm->atEcologyModule->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][DLguild_id]
        - bm->DetritusLost[SED][DLdet_id] - DLbreak - FunctGroupArray[BBguild_id].invertProps->uptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][SED][DiagnostDLsed_id] = - DLbreak - FunctGroupArray[BBguild_id].invertProps->uptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][SED][DiagnostDLsed_id] = bm->atEcologyModule->sedFlux[FunctGroupArray[DLguild_id].totNTracers[0]];

    bm->DebugFluxInfo[DLsedguild_id][gain_id] = bm->DetritusProd[SED][DLdet_id] +bm->atEcologyModule->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][DLguild_id];
    bm->DebugFluxInfo[DLsedguild_id][loss_id] = bm->DetritusLost[SED][DLdet_id] + DLbreak + FunctGroupArray[BBguild_id].invertProps->uptakeDL;

/**
Carrion in sediment
**/
    if(it_count == 1){
        bm->atEcologyModule->sedFlux[FunctGroupArray[DCguild_id].totNTracers[0]] =
        	bm->atEcologyModule->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][DCguild_id]
          - DCbreak - bm->INVERT_PREYeaten[DCsedinv_id];

        bm->DebugFluxInfo[DCsedguild_id][gain_id] = bm->atEcologyModule->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][DCguild_id];
        bm->DebugFluxInfo[DCsedguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCsedinv_id];
    }
/**
Refractory detritus in sediment
**/
    bm->atEcologyModule->sedFlux[FunctGroupArray[DRguild_id].totNTracers[0]] =
        bm->atEcologyModule->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][DRguild_id]
        - FunctGroupArray[BBguild_id].invertProps->uptakeDR
        + FunctGroupArray[BBguild_id].invertProps->prodnDR
        + DLprodnDR
        - DRremin
        - DRsolDON
        + bm->DetritusProd[SED][DRdet_id] - bm->DetritusLost[SED][DRdet_id];

    bm->DebugInfo[bm->K_num_tot_sp][SED][DiagnostDRsed_id] =
        - FunctGroupArray[BBguild_id].invertProps->uptakeDR
        + FunctGroupArray[BBguild_id].invertProps->prodnDR
        + DLprodnDR - DRremin - DRsolDON;
    bm->DebugInfo[bm->K_num_tot_sp+1][SED][DiagnostDRsed_id] =
        bm->atEcologyModule->sedFlux[FunctGroupArray[DRguild_id].totNTracers[0]];

    bm->DebugFluxInfo[DRsedguild_id][gain_id] =
        bm->atEcologyModule->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][DRguild_id] +
        FunctGroupArray[BBguild_id].invertProps->prodnDR +
        DLprodnDR + bm->DetritusProd[SED][DRdet_id];
    bm->DebugFluxInfo[DRsedguild_id][loss_id] =
        FunctGroupArray[BBguild_id].invertProps->uptakeDR +
        DRremin + DRsolDON + bm->DetritusLost[SED][DRdet_id];

/**
DON in water or sediment
**/
    bm->atEcologyModule->sedFlux[DON_i] = DLsolDON + DRsolDON - DONremin + FunctGroupArray[BBguild_id].invertProps->prodnDON;

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + FunctGroupArray[BBguild_id].invertProps->prodnDON;
    bm->DebugFluxInfo[DONguild_id][loss_id] = DONremin;

/**
Oxygen in sediment
**/
    bm->atEcologyModule->sedFlux[Oxygen_i] = - X_ON * ( bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i] );

    bm->DebugFluxInfo[O2sedguild_id][loss_id] = X_ON * (bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i]);

/**
Dissolved silica in sediment
**/
    bm->atEcologyModule->sedFlux[Si_i] = r_DSi*DSi - bm->NutsLost[SED][Si_id];

    bm->DebugFluxInfo[Sisedguild_id][gain_id] = r_DSi * DSi;
    bm->DebugFluxInfo[Sisedguild_id][loss_id] = bm->NutsLost[SED][Si_id];

/**
Detrital Silica in sediment
**/
//    bm->atEcologyModule->sedFlux[Det_Si_i] = (FunctGroupArray[PLguild_printf("Remin = %e\n", Remin);
//        + FunctGroupArray[MBguild_id].processProps[0].mortality + FunctGroupArray[MBguild_id].invertProps->lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi*DSi;
//
//    bm->DebugFluxInfo[DSisedguild_id][gain_id] = (FunctGroupArray[PLguild_id].processProps[0].mortality + bm->INVERT_PREYeaten[PLinv_id]
//        + FunctGroupArray[MBguild_id].processProps[0].mortality+ FunctGroupArray[MBguild_id].invertProps->lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
//

//    bm->atEcologyModule->sedFlux[Det_Si_i] = (FunctGroupArray[PLguild_id].processProps[0].mortality + bm->INVERT_PREYeaten[PLinv_id]
//        + FunctGroupArray[MBguild_id].processProps[0].mortality + FunctGroupArray[MBguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi*DSi;


    /* Changed so calculations are the same order and structure as the new code */
    Si_Flux =  0.0;
    Si_Flux += FunctGroupArray[MBguild_id].processProps[0].mortality + FunctGroupArray[MBguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[MBinv_id];
    Si_Flux += (FunctGroupArray[PLguild_id].processProps[0].mortality + FunctGroupArray[PLguild_id].processProps[0].lysis + bm->INVERT_PREYeaten[PLinv_id]);


    bm->atEcologyModule->sedFlux[Det_Si_i] =  Si_Flux * X_SiN - r_DSi*DSi;
    bm->DebugFluxInfo[DSisedguild_id][gain_id] = Si_Flux * X_SiN;
    bm->DebugFluxInfo[DSisedguild_id][loss_id] = r_DSi * DSi;

/**
Correct dissolved tracer fluxes for pore water volume:
**/

    bm->atEcologyModule->sedFlux[NH3_i] = bm->atEcologyModule->sedFlux[NH3_i] / sporosity;
    bm->atEcologyModule->sedFlux[NO3_i] = bm->atEcologyModule->sedFlux[NO3_i] / sporosity;
    bm->atEcologyModule->sedFlux[DON_i] = bm->atEcologyModule->sedFlux[DON_i] / sporosity;
    bm->atEcologyModule->sedFlux[Oxygen_i] = bm->atEcologyModule->sedFlux[Oxygen_i] / sporosity;
    bm->atEcologyModule->sedFlux[Si_i] = bm->atEcologyModule->sedFlux[Si_i]/ sporosity;

/**
Temperature
**/
    bm->atEcologyModule->localSed[Temp_i] = H2Otemp;

/**
Diagnostic variables and ecological indicators
**/
	bm->atEcologyModule->localSed[Chl_a_i] = (FunctGroupArray[MBguild_id].invertProps->chl + FunctGroupArray[PSguild_id].invertProps->chl + FunctGroupArray[PLguild_id].invertProps->chl + FunctGroupArray[DFguild_id].invertProps->chl) / X_CHLN;

    if(it_count == 1){
        bm->atEcologyModule->localDiag[DivCount_i] += DivHere;
    }

    bm->atEcologyModule->localDiag[PercentDenitri_i] =  Nitrific_eff * Denitrific_eff * 100.0;
    bm->atEcologyModule->localDiag[Nitrif_eff_i] = Nitrific_eff;
    bm->atEcologyModule->localDiag[Denitrif_eff_i] = Denitrific_eff;

    bm->atEcologyModule->diagFlux[Don_Prod_i] += DLsolDON + DRsolDON - DONremin;

    bm->atEcologyModule->diagFlux[Recyc_N_i] += ReminNet;
    bm->atEcologyModule->sedFlux[Denitrification_i] = Denitrification;
    bm->atEcologyModule->sedFlux[Nitrification_i] = Nitrification;

	/* Update mortality estimates for sediment invertebrates */
    for(guild=bm->K_num_vert_sp; guild<bm->K_num_tot_sp; guild++){

		//fished_chrt = (FunctGroupArray[guild].numCohorts/2);
		fished_chrt = 0;

		/* For use in pseudo M estimate */
		if(FunctGroupArray[guild].isPrey == TRUE)
       		bm->calcMnum[guild][current_id] += (bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
                 + FunctGroupArray[guild].processProps[fished_chrt].mortality
                 + bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][fished_chrt]);
		else
	        bm->calcMnum[guild][current_id] += (FunctGroupArray[guild].processProps[fished_chrt].mortality
	        		 + bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][fished_chrt]);
	}

/* check diagnostics */
    if((bm->which_check > DSiguild_id) && (bm->which_check < not_tracking_flux)){
        flux_correct = sporosity;  // Correct nutrient fluxes in the sediment for sediment porosity
    } else
        flux_correct = 1.0;

    if(bm->which_check < not_tracking_flux){

        if(it_count == 1){
            bm->atEcologyModule->localSed[DiagNGain_i] = ((bm->DebugFluxInfo[bm->which_check][gain_id]) / flux_correct) * dtsz;
            bm->atEcologyModule->localSed[DiagNLoss_i] = ((bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
            bm->atEcologyModule->localSed[DiagNFlux_i] = ((bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
        } else {
            bm->atEcologyModule->localSed[DiagNGain_i] += ((bm->DebugFluxInfo[bm->which_check][gain_id]) / flux_correct) * dtsz;
            bm->atEcologyModule->localSed[DiagNLoss_i] += ((bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
            bm->atEcologyModule->localSed[DiagNFlux_i] += ((bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
        }
    }

    if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart))
        Call_Diagnostics(bm,SED,llogfp,0);

    if(bm->checkbiom && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart)){
		fprintf(llogfp, "SedimentBox\n");
        TotalAbundance(bm, bm->dt, 1, llogfp);
    }


/* test flux balance */
    if (bm->ecotest > 1) {

       smFlux =
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[ZLguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[BDguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[MBguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[BCguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[ZGguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[PLguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[DFguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[PSguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[ZMguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[ZSguild_id].totNTracers[0]] +
    	   bm->atEcologyModule->sedFlux[FunctGroupArray[PBguild_id].totNTracers[0]] +
           bm->atEcologyModule->sedFlux[FunctGroupArray[BBguild_id].totNTracers[0]] +
           bm->atEcologyModule->sedFlux[FunctGroupArray[BOguild_id].totNTracers[0]] +
           bm->atEcologyModule->sedFlux[FunctGroupArray[DLguild_id].totNTracers[0]] +
           bm->atEcologyModule->sedFlux[FunctGroupArray[DRguild_id].totNTracers[0]] +
           bm->atEcologyModule->sedFlux[FunctGroupArray[DCguild_id].totNTracers[0]] +
           bm->atEcologyModule->sedFlux[NH3_i]*sporosity + bm->atEcologyModule->sedFlux[NO3_i]*sporosity +
           bm->atEcologyModule->sedFlux[DON_i]*sporosity + bm->atEcologyModule->sedFlux[Denitrification_i];

       if (fabs(smFlux) > Flux_tol){

            /* Figure out the culprit */
            MaxFluxCheck(bm, VERTinfo, SED, &flux_sp, &max_flux_id, &flux_model_id, &fluxnum, llogfp);
			if(flux_model_id > -1){
				switch(flux_model_id){
				case SED:
					fprintf(llogfp,"SedimentBox: biggest sediment flux was sedFlux[%s] = %e\n", bm->spNAME[flux_sp], bm->atEcologyModule->sedFlux[max_flux_id]);
					break;
				case WC:
				case EPIFAUNA:
				case growth_id:
				case death_id:
					fprintf(llogfp,"SedimentBox: Can't give details of imbalance as flux location mis-set\n");
					break;
				default:
					quit("No such flux_model defined - how did it get here in the SedimentBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");

            /* Check diagnostic terms */
            if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart))
                Call_Diagnostics(bm,SED,llogfp,0);

            /* List all figures */
			fprintf(llogfp, "SedimentBox\n");

            PrintFlux(bm, SED, VERTinfo, noqnan_n_fail, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);
            Textfile_Dump(bm, llogfp);
            quit("Error of flux balance in sediment box: %d on day: %e, smflux: %e\n",
                bm->current_box, bm->dayt, smFlux);
       }

       	if ( (verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)) || (bm->debug == debug_prey_biology_process&& bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) ){
            /* List all figures */
		   fprintf(llogfp, "debug Sediment_Box\n");
            PrintFlux(bm, SED, VERTinfo, noqnanverbose, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);

             fprintf(llogfp, "Prey eaten values at end of sediment column box \n");
           // printEatDiagnostics(bm, llogfp, 0, WC, 1);
            printEatDiagnostics(bm, llogfp, 0, SED, 1);
            //printEatDiagnostics(bm, llogfp, 0, EPIFAUNA, 1);
       }
    }


   if(!(_finite( bm->atEcologyModule->sedFlux[NH3_i] ))){
        /* Check diagnostic terms */
        Call_Diagnostics(bm,SED,llogfp,1);

        /* List all figures */
        PrintFlux(bm, SED, VERTinfo, qnancheck, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);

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
	  PB = 0, CEP = 0, jCEP = 0, aCEP = 0, DC = 0, BML = 0, NHs = 0, NOs = 0, DLsed = 0,
	  DRsed = 0, DCsed = 0, BFS = 0, BFD = 0, jPWN = 0, aPWN = 0, PWN = 0, BO = 0,
	  MBsed = 0, PLsed = 0, PSsed = 0, DF = 0, DFsed = 0, Fe = 0, BFF = 0, SGe = 0, SGr = 0;

  double thisBiomass = 0, thistotBiomass = 0;


  /* Define nutrient and primary producer names */
  double p_MAcover = 0, p_SGcover = 0, p_MBcover = 0;

  /* Define Filter feeder names */
  double p_BFScover = 0, p_BFDcover = 0, p_BFFcover = 0;

  /* Define prawn names */
  double jPWNgraze_eaten = 0, aPWNgraze_eaten = 0;

  /* Define cephalopod names */
  double   jCEPgraze_eaten = 0, aCEPgraze_eaten = 0;

  /* Define bacteria names */
  double   hO_BB = 0;

  /* Define detritus names */
  double   DLscale = 0, DRscale = 0, sDLscale = 0, sDRscale = 0, sDCscale = 0;

  /* Define habitat modification names */
  //double   end_date = 0, BEDmultA = 0, BEDmultB = 0, BEDstart = 0, BEDperiod = 0;

  /* Define ecological indicators */
  double   DivHere = 0, InfEpiRatio = 0;

  /* Define pool = 0, flux and flag names */
  double   wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFlux4 = 0,
	  smFlux = 0, smFlux1 = 0, smFlux2 = 0, epiFlux = 0, epiFlux1 = 0,
	  epiFlux2 = 0, epiFishing = 0, TotFlux = 0;
  double sp_scalar = 0.0, Wgt = 1.0;

  //int now_change = 0, past_change = 0;

  int      guild = 0, guildcat = 0, kij = 0, i = 0,
	  flag_sp = 0, active_sp = 0,   nf = 0, flagjuv_sp = 0,
	  fished_chrt = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int	   flux_sp = -1;
  int      fluxnum = -1;
  int	   ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;

  int 		fgIndex, cohort;

  double **dead = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
  double *initialSedBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);
  double *initialEpiBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);


	/* Set pointers to sediment and epibenthic cells */

/*******************************************************************************/
	/* Set initial tracer values - note vertebrate values are set when
	   WaterColumnBox are called
	*/

  for(i = 0; i < bm->ntracer; i++){
	initialSedBiomass[i] = bm->atEcologyModule->localSed[i];
	initialEpiBiomass[i] = bm->atEcologyModule->localEpi[i];
  }

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].habitat_type == EPIFAUNA &&
			(FunctGroupArray[guild].invert_type == PHYTOBEN ||
				FunctGroupArray[guild].invert_type == LG_PHY ||
				FunctGroupArray[guild].invert_type == SM_PHY
				)
				){
					FunctGroupArray[guild].invertProps->SP_IRR = bm->atEcologyModule->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
				}
	}

	PL = bm->atEcologyModule->localTracer[FunctGroupArray[PLguild_id].totNTracers[0]];
	PS = bm->atEcologyModule->localTracer[FunctGroupArray[PSguild_id].totNTracers[0]];
	DF = bm->atEcologyModule->localTracer[FunctGroupArray[DFguild_id].totNTracers[0]];
	ZS = bm->atEcologyModule->localTracer[FunctGroupArray[ZSguild_id].totNTracers[0]];
	ZM = bm->atEcologyModule->localTracer[FunctGroupArray[ZMguild_id].totNTracers[0]];
	ZL = bm->atEcologyModule->localTracer[FunctGroupArray[ZLguild_id].totNTracers[0]];
	ZG = bm->atEcologyModule->localTracer[FunctGroupArray[ZGguild_id].totNTracers[0]];
	DC = bm->atEcologyModule->localTracer[FunctGroupArray[DCguild_id].totNTracers[0]];
	DL = bm->atEcologyModule->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
	DR = bm->atEcologyModule->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
	NH = bm->atEcologyModule->localTracer[NH3_i];
	NO = bm->atEcologyModule->localTracer[NO3_i];
	O2 = bm->atEcologyModule->localTracer[Oxygen_i];
	PB = bm->atEcologyModule->localTracer[FunctGroupArray[PBguild_id].totNTracers[0]];
	MB = bm->atEcologyModule->localTracer[FunctGroupArray[MBguild_id].totNTracers[0]];
	Fe = bm->atEcologyModule->localTracer[MicroNut_i];

	jCEP = bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[0]];
	aCEP = bm->atEcologyModule->localTracer[FunctGroupArray[CEPguild_id].totNTracers[1]];
	CEP = jCEP + aCEP;

	jPWN = bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[0]];
	aPWN = bm->atEcologyModule->localTracer[FunctGroupArray[PWNguild_id].totNTracers[1]];
	PWN = jPWN + aPWN;

	NHs = bm->atEcologyModule->localSed[NH3_i];
	NOs = bm->atEcologyModule->localSed[NO3_i];
	IRR = bm->atEcologyModule->localSed[Light_i];
	DCsed = bm->atEcologyModule->localSed[FunctGroupArray[DCguild_id].totNTracers[0]];
	DLsed = bm->atEcologyModule->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
	DRsed = bm->atEcologyModule->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];
	BB = bm->atEcologyModule->localSed[FunctGroupArray[BBguild_id].totNTracers[0]];
	BD = bm->atEcologyModule->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
	BC = bm->atEcologyModule->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
	BO = bm->atEcologyModule->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];
	MBsed = bm->atEcologyModule->localSed[FunctGroupArray[MBguild_id].totNTracers[0]];
	PLsed = bm->atEcologyModule->localSed[FunctGroupArray[PLguild_id].totNTracers[0]];
	PSsed = bm->atEcologyModule->localSed[FunctGroupArray[PSguild_id].totNTracers[0]];
	DFsed = bm->atEcologyModule->localSed[FunctGroupArray[DFguild_id].totNTracers[0]];


	SG = bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].totNTracers[main_biomass_id]];
	//SG += bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].totNTracers[epiphyte_biomass_id]];
	SGe = bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].totNTracers[epiphyte_biomass_id]];	/* epi */
	SGr = bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].totNTracers[below_ground_biomass_id]];	/* roots */

	MA = bm->atEcologyModule->localEpi[FunctGroupArray[MAguild_id].totNTracers[0]];
	BFS = bm->atEcologyModule->localEpi[FunctGroupArray[BFSguild_id].totNTracers[0]];
	BFF = bm->atEcologyModule->localEpi[FunctGroupArray[BFFguild_id].totNTracers[0]];
	BFD = bm->atEcologyModule->localEpi[FunctGroupArray[BFDguild_id].totNTracers[0]];
	BG = bm->atEcologyModule->localEpi[FunctGroupArray[BGguild_id].totNTracers[0]];
	BMS = bm->atEcologyModule->localEpi[FunctGroupArray[BMSguild_id].totNTracers[0]];
	BML = bm->atEcologyModule->localEpi[FunctGroupArray[BMLguild_id].totNTracers[0]];
	BMD = bm->atEcologyModule->localEpi[FunctGroupArray[BMDguild_id].totNTracers[0]];


    p_SGcover = bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].CoverTracer];
    p_MAcover = bm->atEcologyModule->localEpi[FunctGroupArray[MAguild_id].CoverTracer];
    p_MBcover = bm->atEcologyModule->localEpi[FunctGroupArray[MBguild_id].CoverTracer];
    p_BFScover = bm->atEcologyModule->localEpi[FunctGroupArray[BFSguild_id].CoverTracer];
    p_BFFcover = bm->atEcologyModule->localEpi[FunctGroupArray[BFFguild_id].CoverTracer];
    p_BFDcover = bm->atEcologyModule->localEpi[FunctGroupArray[BFDguild_id].CoverTracer];

	/* run water column bottom cell */
	WaterColumnBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	/* run top sediment cell */
	SedimentBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);


	if(verbose > 1)
		fprintf(llogfp,"Epibenthic processes running now (it_count = %d), box = %d, layer = %d, t = %e\n", it_count, bm->current_box, bm->current_layer, bm->dayt);

	initialiseEcologyArrays(bm, EPIFAUNA, it_count);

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
	DLscale = min(1,k_refDL/(DL+small_num));
	DRscale = min(1,k_refDR/(DR+small_num));
	sDLscale = min(1,k_refsDL/(DLsed+small_num));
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
	PREYinfo[CEPinv_id] = CEP;
	PREYinfo[PWNinv_id] = PWN;
	PREYinfo[PBinv_id] = PB;
	PREYinfo[BBinv_id] = BB;
	PREYinfo[BDinv_id] = BD;
	PREYinfo[BCinv_id] = BC;
	//PREYinfo[SGinv_id] = SG + SGe + SGr;
	PREYinfo[SGinv_id] = SG;
	PREYinfo[SGepi_id] = SGe;
	PREYinfo[SGroots_id] = SGr;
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

	 if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        printEatDiagnostics(bm, llogfp, 0, EPIFAUNA, 0);
        printEatDiagnostics(bm, llogfp, 0, EPIFAUNA, 1);
	 }


    p_SGcover = bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].CoverTracer];
    p_MAcover = bm->atEcologyModule->localEpi[FunctGroupArray[MAguild_id].CoverTracer];
    p_MBcover = bm->atEcologyModule->localEpi[FunctGroupArray[MBguild_id].CoverTracer];
    p_BFScover = bm->atEcologyModule->localEpi[FunctGroupArray[BFSguild_id].CoverTracer];
    p_BFFcover = bm->atEcologyModule->localEpi[FunctGroupArray[BFFguild_id].CoverTracer];
    p_BFDcover = bm->atEcologyModule->localEpi[FunctGroupArray[BFDguild_id].CoverTracer];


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
		for(fgIndex = 0; fgIndex < bm->K_num_impacted_sp; fgIndex++){

			// Zero bm->DependDiscardsTot array - for density dependent discard calculation
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				for(cohort=0; cohort<ncohorts; cohort++){
					bm->DependDiscardsTot[nf][fgIndex][cohort] = 0.0;
				}
			}
		}
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
            // Do invertebrate fishing
			if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
				if(FunctGroupArray[fgIndex].isHarvested == TRUE){

					switch(FunctGroupArray[fgIndex].habitat_type){
						case SED:
							updateCatch(bm, llogfp, fgIndex, 0, maxdeep, totaldeep, nz, bm->atEcologyModule->localSed[FunctGroupArray[fgIndex].totNTracers[0]],
								&dead[fgIndex][adult_id], &bm->atEcologyModule->deadGlobal[fgIndex][adult_id],  1.0, 1.0);
							break;
						case EPIFAUNA:
							if ((bm->flag_macro_model) && (fgIndex == SGguild_id)) {
								for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
									dead[fgIndex][cohort] = 0.0;
									updateCatch(bm, llogfp, fgIndex, cohort, maxdeep, totaldeep, nz, initialEpiBiomass[FunctGroupArray[fgIndex].totNTracers[cohort]],
										&dead[fgIndex][cohort], &bm->atEcologyModule->deadGlobal[fgIndex][cohort], smLayerThick, wcLayerThick);
								}
							} else {
								updateCatch(bm, llogfp, fgIndex, 0, maxdeep, totaldeep, nz, initialEpiBiomass[FunctGroupArray[fgIndex].totNTracers[0]],
									&dead[fgIndex][adult_id], &bm->atEcologyModule->deadGlobal[fgIndex][adult_id], smLayerThick, wcLayerThick);
							}
							break;

						case WC:
							//do nothing.
							break;
					}
				}
			}
		}

		// Update dead and discards
        if(bm->flagdepend_dis){
        	Harvest_Update_CatchSum(bm);
			for(guild=0; guild<bm->K_num_impacted_sp; guild++){
				flag_sp = (int)(bm->SP_prms[guild][flag_id]);
				if(flag_sp){
					Wgt = 1.0;
					for(cohort=0; cohort<FunctGroupArray[guild].numCohorts; cohort++){
						/* Determine local biomass for vertebrates (invertebrates assume SC entry = Biomass */
						if(guild < bm->K_num_vert_sp){
							Wgt = VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id];
							if(Wgt < small_num)
								Wgt = small_num;     /* To avoid divide by zero problems */
						}

						sp_scalar = 1 / (bm->dt * Wgt);
						for(nf=0; nf<bm->K_num_fisheries; nf++){

							bm->Discards[bm->current_box][guild][nf] += bm->DependDiscardsTot[nf][guild][cohort];
							bm->DetritusProd[SED][DCdet_id] += bm->DependDiscardsTot[nf][guild][cohort];

							if(guild < bm->K_num_vert_sp){
								bm->SizeDiscard[guild][cohort][nf][bm->current_box] += bm->DependDiscardsTot[nf][guild][cohort];
								bm->FCdiscard[guild][cohort] += bm->DependDiscardsTot[nf][guild][cohort];
							}

							FunctGroupArray[guild].processProps[cohort].dead += bm->DependDiscardsTot[nf][guild][cohort] * sp_scalar;

						}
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
		InfEpiRatio = (BD + BO + BC) * smLayerThick / (MA + SG + BFS + BFF + BFD + BG + BMS + BMD + BML + MB * smLayerThick + small_num);
	}

/****************************** ECOLOGICAL PROCESSES *********************************/
/**
Determine habitat degradation scalar. For those cases where coastal development
and pollution have degraded the base available habitat for biogenic habitat
constituents such as the macrophytes and filter feeders.
**/

	for(kij=0; kij<bm->K_num_bed_types; kij++){
		if( Box_degradedi[bm->current_box] && bm->flagdegrade){
			BED_scale[kij] = Get_Accumulative_Change_Scale(bm, BEDchange_max_num, BEDchange[kij]);
			if(bm->debug == clam_debug){
				fprintf(llogfp, "Habitat Scaling %d in box %d scaling factor = %e\n", kij, bm->current_box, BED_scale[kij]);
			}
		}else{
			BED_scale[kij] = 1.0;
		}
	}

//	for(kij=0; kij<bm->K_num_bed_types; kij++){
//		if( Box_degradedi[bm->current_box] && bm->flagdegrade && (bm->dayt >= BEDchange[kij][0][start_id]) && (BEDchange[kij][0][start_id] != 0) ){
//			for(i=0; i<BEDchange_max_num; i++){
//				if( bm->dayt >= BEDchange[kij][i][start_id])
//					now_change = i;
//			}
//			end_date = (BEDchange[kij][now_change][start_id] + BEDchange[kij][now_change][period_id]);
//			past_change = now_change - 1;
//			BEDmultA = BEDchange[kij][now_change][mult_id];
//			if(now_change > 0)
//				BEDmultB = BEDchange[kij][past_change][mult_id];
//			else
//				BEDmultB = 1;
//			BEDstart = BEDchange[kij][now_change][start_id];
//			BEDperiod = BEDchange[kij][now_change][period_id] + small_num;
//
//			if( end_date < bm->dayt ){
//				/* Change over */
//				BED_scale[kij] = BEDmultA;
//			} else {
//				/* Change still underway - calculate scaling based on time elapsed
//				since change started */
//				if( BEDmultA >= BEDmultB ){
//					BED_scale[kij] = BEDmultB + (BEDmultA - BEDmultB) * (bm->dayt - BEDstart) / BEDperiod;
//				} else {
//					BED_scale[kij] = BEDmultB - (BEDmultB - BEDmultA) * (bm->dayt - BEDstart) / BEDperiod;
//				}
//			}
//		} else {
//			BED_scale[kij] = 1.0;
//		}
//		if(BED_scale[kij] > 1.0)
//			fprintf(llogfp, "Habitat Scaling %d in box %d scaling factor = %e\n",
//					kij, bm->current_box, BED_scale[kij]);
//	}

/**
Macrophytobenthos growth.
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN. IRR is now
the light intensity at the sediment water interface.

Macroalgae get nutrients from water column:
**/
	bm->atEcologyModule->DIN = NO + NH + small_num;	// Note add small_num so as notm dividing by zero at any point

	if(!bm->atEcologyModule->DIN){
		bm->atEcologyModule->DIN = bm->min_pool;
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
	PhytoPlanktonProcess(bm, llogfp, EPIFAUNA, guild, 0);

/**
Seagrass get nutrients from the top sediment layer:
**/
	bm->atEcologyModule->DINs = NOs + NHs + small_num; // Note add small_num so as not dividing by zero at any point
/**
Nutrient limitation allows for N limitation and calculate uptake of NO3, NH4.
Seagrasses are thought to be adversely affected by high nutrient levels,
possibly through the growth of epiphytic algae. This is represented simply
here by including a mortality term proportional to water column DIN.
**/

	guild = SGguild_id;
	for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
		PhytoPlanktonProcess(bm, llogfp, EPIFAUNA, guild, cohort);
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
		bm->atEcologyModule->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small_num);
		bm->atEcologyModule->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small_num);
	} else {
		bm->atEcologyModule->PB_DL = 0.0;
		bm->atEcologyModule->PB_DR = 0.0;
	}

	guild = BBguild_id;
	flag_sp = (int)(bm->SP_prms[guild][flag_id]);
	if(flag_sp){
		hO_BB = Oxygen(1, O2, 0.0, 0.0, FunctGroupArray[guild].invertProps->mD);
		bm->atEcologyModule->BB_DL = BB * Bact_stim * XBB_DL * hO_BB
			/ (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small_num);
		bm->atEcologyModule->BB_DR = BB * Bact_stim * XBB_DR * hO_BB
			/ (Bact_stim * XBB_DL * DLsed * hO_BB + Bact_stim * XBB_DR * DRsed * hO_BB + small_num);
	} else {
		bm->atEcologyModule->BB_DL = 0.0;
		bm->atEcologyModule->BB_DR = 0.0;
	}

    /*
     *  The filter feeder groups.
     *
     *  BFS - Shallow water filter feeders
     *  BFF - Other filter feeders
     *  BFD - Deep water filter feeders
     */

	guild = BFSguild_id;
	EpibenthicInvertProcess(bm, llogfp, EPIFAUNA, guild, 0);


	/** Other filter feeders **/
	guild = BFFguild_id;
	EpibenthicInvertProcess(bm, llogfp, EPIFAUNA, guild, 0);

	/** Deep water filter feeders **/
	guild = BFDguild_id;
	EpibenthicInvertProcess(bm, llogfp, EPIFAUNA, guild, 0);

	if( it_count == 1){

        /**
         *  Megazoobenthos groups.
         *
         *  BML - Megazoobenthos
         *  BMS - Shallow water macrozoobenthos
         *  BMD - Deep water macrozoobenthos
         */
		/** Megazoobenthos **/
		guild = BMLguild_id;
		EpibenthicInvertProcess(bm, llogfp, EPIFAUNA, guild, 0);

		/** Shallow water macrozoobenthos **/
		guild = BMSguild_id;
		EpibenthicInvertProcess(bm, llogfp, EPIFAUNA, guild, 0);

		/** Deep water macrozoobenthos **/
		guild = BMDguild_id;
		EpibenthicInvertProcess(bm, llogfp, EPIFAUNA, guild, 0);

		/** Benthic herbivorous grazers **/
		guild = BGguild_id;
		SedEpOtherProcess(bm, llogfp, EPIFAUNA, guild, 0);

		/* Reset to planktonic groups */
		PREYinfo[PLinv_id] = PL;
		PREYinfo[PSinv_id] = PS;
		PREYinfo[DFinv_id] = DF;




/**
Cephalopods (squid)
**/

      guild = CEPguild_id;

      flag_sp = (int)(bm->SP_prms[guild][flag_id]);
      active_sp = (int)(bm->SP_prms[guild][active_id]);
      flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);

      if((flag_sp || flagjuv_sp) && active_sp){
          for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
              ZooPlanktonProcess(bm, llogfp, EPIFAUNA, guild, cohort);
          }

      }

/**
Prawns
**/
		guild = PWNguild_id;
		flag_sp = (int)(bm->SP_prms[guild][flag_id]);
		active_sp = (int)(bm->SP_prms[guild][active_id]);
		flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);

		if((flag_sp || flagjuv_sp) && active_sp){

			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, bm->SP_prms[guild][KDEP_id], sDLscale, 1.0, 1.0,
                 PREYinfo, &FunctGroupArray[guild].invertProps->availBB);

	       for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
	    	   ZooPlanktonProcess(bm, llogfp, EPIFAUNA, guild, cohort);
	       }

		}

/** Vertebrates	**
Pelagic fish which access the bottom layers where they can - as in epibenthic model
then know already that bm->current_layer == 0 (by definition) so no test required

All vertbrate activities now handled via Do_Vertebrate_Living() which loops over the
cohorts calling Vertebrate_Activities()
**/

		for(guild=0; guild<bm->K_num_vert_sp; guild++){
			flag_sp = (int)(bm->SP_prms[guild][flag_id]);
			if(flag_sp){
				Do_Vertebrate_Living(bm, llogfp, guild, EPIFAUNA, bm->atEcologyModule->PB_DL, bm->atEcologyModule->PB_DR,
						  bm->atEcologyModule->BB_DL, bm->atEcologyModule->BB_DR, sDLscale, sDRscale, sDCscale,
						  BO, BD, BC, MBsed, DLsed, DRsed, DCsed,
						  TotVERT, PREYinfo, GRAZEinfo, VERTinfo);
			}

		}

        /* Bioturbation effects of feeding*/
         Turbatn_contribs = Turbatn_contribs + KTUR_BG *FunctGroupArray[BGguild_id].processProps[0].grazing +
            KTUR_BMD * FunctGroupArray[BMDguild_id].processProps[0].grazing +
            KTUR_BML * FunctGroupArray[BMLguild_id].processProps[0].grazing
            + KTUR_BMS * FunctGroupArray[BMSguild_id].processProps[0].grazing;

         if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
        	 fprintf(llogfp, "SED - Turbatn_contribs = %.20e\n", Turbatn_contribs);
         }
	}


/*******************************************************************************************
Reconcile global consumption for adaptive timestep
*/

	if(it_count != 1){
		for(guild=0; guild<nprey_id; guild++){
			bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[EPIFAUNA][guild];

			if(guild == ZSguild_id){
				fprintf(llogfp,"Time: %e, it_count: %d, %s bm->INVERT_PREYeaten: %e, EPIglobal: %e)\n",
					bm->dayt, it_count, bm->spNAME[guild], bm->INVERT_PREYeaten[guild], bm->INVERT_PREYeatenGlobal[EPIFAUNA][guild]);
			}
		}
		for(guild=0; guild<K_num_global_nonliving; guild++){
			for(kij=0; kij<EPIFAUNA; kij++){
				bm->NutsProd[kij][guild] += bm->NutsProdGlobal[EPIFAUNA][kij][guild];
				bm->NutsLost[kij][guild] += bm->NutsLostGlobal[EPIFAUNA][kij][guild];
				bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[EPIFAUNA][kij][guild];
				bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[EPIFAUNA][kij][guild];
			}
		}

	}


/***********************************************************************************
Equations for rate of change of tracers:

Large Phytoplankton in the water column
**/
    guild = PLguild_id;

    PhytoPlanktonChangeEqn(bm, llogfp, EPIFAUNA, guild, 0);
	//bm->atEcologyModule->tracerFlux[FunctGroupArray[PLguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[PLinv_id];
	bm->atEcologyModule->tracerFlux[Diatom_S_i] += - bm->INVERT_PREYeaten[PLinv_id] * X_SiN;
//	bm->DebugFluxInfo[PLguild_id][loss_id] = bm->INVERT_PREYeaten[PLinv_id];

/**
Large Phytoplankton in the sediment
**/
	//bm->atEcologyModule->sedFlux[FunctGroupArray[PLguild_id].totNTracers[0]] += -  FunctGroupArray[PLguild_id].invertProps->BGgrazeSed;
	bm->atEcologyModule->sedFlux[Diatom_S_i] += - FunctGroupArray[PLguild_id].invertProps->BGgrazeSed * X_SiN;
	//bm->DebugFluxInfo[PLguild_id][loss_id] += FunctGroupArray[PLguild_id].invertProps->BGgrazeSed;

/**
Small phytoplankton in the water column
**/
	bm->atEcologyModule->tracerFlux[FunctGroupArray[PSguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[PSinv_id];

	bm->DebugFluxInfo[PSguild_id][loss_id] = bm->INVERT_PREYeaten[PSinv_id];
/**
Small phytoplankton in the sediment
**/

	bm->atEcologyModule->sedFlux[FunctGroupArray[PSguild_id].totNTracers[0]] += - FunctGroupArray[PSguild_id].invertProps->BGgrazeSed;

	bm->DebugFluxInfo[PSguild_id][loss_id] += FunctGroupArray[PSguild_id].invertProps->BGgrazeSed;

/**
Dinoflagellates in the water column
**/
	bm->atEcologyModule->tracerFlux[FunctGroupArray[DFguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[DFinv_id];

	bm->DebugFluxInfo[DFguild_id][loss_id] = bm->INVERT_PREYeaten[DFinv_id];



/**
Dinoflagellates in the sediment
**/
	bm->atEcologyModule->sedFlux[FunctGroupArray[DFguild_id].totNTracers[0]] += - FunctGroupArray[DFguild_id].invertProps->BGgrazeSed;

	bm->DebugFluxInfo[DFguild_id][loss_id] += FunctGroupArray[DFguild_id].invertProps->BGgrazeSed;

/**
Microphtyobenthos in the water column
**/

	bm->atEcologyModule->tracerFlux[FunctGroupArray[MBguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[MBwcinv_id];
	bm->atEcologyModule->tracerFlux[MicroPB_S_i] += - bm->INVERT_PREYeaten[MBwcinv_id] * X_SiN;

	bm->DebugFluxInfo[MBguild_id][loss_id] = bm->INVERT_PREYeaten[MBwcinv_id];


/**
Small zooplankton in the water column
**/

	bm->atEcologyModule->tracerFlux[FunctGroupArray[ZSguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[ZSinv_id];

	bm->DebugFluxInfo[ZSguild_id][loss_id] = bm->INVERT_PREYeaten[ZSinv_id];


/**
Mesozooplankton in the water column
**/

	bm->atEcologyModule->tracerFlux[FunctGroupArray[ZMguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[ZMinv_id];
	bm->DebugFluxInfo[ZMguild_id][loss_id] = bm->INVERT_PREYeaten[ZMinv_id];

/**
Pelagic attached bacteria in the water column
**/
	bm->atEcologyModule->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[PBinv_id];
	bm->DebugFluxInfo[PBguild_id][loss_id] = bm->INVERT_PREYeaten[PBinv_id];


/**
Macroalgae
**/

//	bm->atEcologyModule->epiFlux[Macroalgae_N_i] = FunctGroupArray[MAguild_id].processProps[0].growth - FunctGroupArray[MAguild_id].processProps[0].mortality -  bm->atEcologyModule->deadGlobal[MAguild_id][adult_id]
//		- bm->INVERT_PREYeaten[MAinv_id];

    bm->atEcologyModule->epiFlux[FunctGroupArray[MAguild_id].totNTracers[0]] =
    	FunctGroupArray[MAguild_id].processProps[0].growth
		- FunctGroupArray[MAguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][MAguild_id][0]
		- bm->atEcologyModule->deadGlobal[MAguild_id][adult_id] - bm->INVERT_PREYeaten[MAinv_id];

	bm->DebugFluxInfo[MAguild_id][gain_id] = FunctGroupArray[MAguild_id].processProps[0].growth;
	bm->DebugFluxInfo[MAguild_id][loss_id] =
		FunctGroupArray[MAguild_id].processProps[0].mortality
		+ bm->atEcologyModule->linkageEPIMortality[bm->current_box][MAguild_id][0] + bm->atEcologyModule->deadGlobal[MAguild_id][adult_id] + bm->INVERT_PREYeaten[MAinv_id];

/**
Seagrass
**/

	guild = SGguild_id;
	if ((bm->flag_macro_model) && (guild == SGguild_id)) {
		thisBiomass = SG;
		thistotBiomass = SG + SGr + SGe;
		if(!thistotBiomass) thistotBiomass = small_num;
		//ratio = thisBiomass / thistotBiomass;

		for (cohort = 0; cohort < FunctGroupArray[SGguild_id].numCohorts; cohort++) {

			bm->atEcologyModule->epiFlux[FunctGroupArray[SGguild_id].totNTracers[cohort]] =
				FunctGroupArray[SGguild_id].processProps[cohort].growth
				- FunctGroupArray[SGguild_id].processProps[cohort].mortality
				- bm->atEcologyModule->linkageEPIMortality[bm->current_box][SGguild_id][cohort]
				- bm->atEcologyModule->deadGlobal[SGguild_id][cohort]
				- bm->INVERT_PREYeaten[SGcohortid[cohort]];

			bm->DebugFluxInfo[SGguild_id][gain_id] = FunctGroupArray[SGguild_id].processProps[cohort].growth;
			bm->DebugFluxInfo[SGguild_id][loss_id] = FunctGroupArray[SGguild_id].processProps[cohort].mortality
				+ bm->atEcologyModule->linkageEPIMortality[bm->current_box][SGguild_id][cohort]
				+ bm->atEcologyModule->deadGlobal[SGguild_id][cohort]
				+ bm->INVERT_PREYeaten[SGcohortid[cohort]];

		}
	} else {
		bm->atEcologyModule->epiFlux[FunctGroupArray[SGguild_id].totNTracers[0]] =
			FunctGroupArray[SGguild_id].processProps[0].growth
			- FunctGroupArray[SGguild_id].processProps[0].mortality
			- bm->atEcologyModule->linkageEPIMortality[bm->current_box][SGguild_id][0]
			- bm->atEcologyModule->deadGlobal[SGguild_id][adult_id]
			- bm->INVERT_PREYeaten[SGinv_id];

		bm->DebugFluxInfo[SGguild_id][gain_id] = FunctGroupArray[SGguild_id].processProps[0].growth;
		bm->DebugFluxInfo[SGguild_id][loss_id] = FunctGroupArray[SGguild_id].processProps[0].mortality
			+ bm->atEcologyModule->linkageEPIMortality[bm->current_box][SGguild_id][0]
			+ bm->atEcologyModule->deadGlobal[SGguild_id][0]
			+ bm->INVERT_PREYeaten[SGinv_id];
	}

/**
Microphytobenthos in the sediment
**/
	bm->atEcologyModule->sedFlux[FunctGroupArray[MBguild_id].totNTracers[0]] += - dead[MBguild_id][adult_id] - bm->INVERT_PREYeaten[MBinv_id];
	bm->atEcologyModule->sedFlux[MicroPB_S_i] += - dead[MBguild_id][adult_id] - bm->INVERT_PREYeaten[MBinv_id] * X_SiN;

	bm->DebugFluxInfo[MBguild_id][loss_id] = dead[MBguild_id][adult_id] + bm->INVERT_PREYeaten[MBinv_id];

/**
Bacteria in the sediment
**/

	bm->atEcologyModule->sedFlux[FunctGroupArray[BBguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[BBinv_id];

	bm->DebugFluxInfo[BBguild_id][loss_id] = bm->INVERT_PREYeaten[BBinv_id];

/**
Shallow benthic filter feeders
**/

	bm->atEcologyModule->epiFlux[FunctGroupArray[BFSguild_id].totNTracers[0]] =
		FunctGroupArray[BFSguild_id].processProps[0].growth
		- FunctGroupArray[BFSguild_id].processProps[0].mortality
		- bm->atEcologyModule->linkageEPIMortality[bm->current_box][BFSguild_id][0]
		- bm->atEcologyModule->deadGlobal[BFSguild_id][adult_id]
		- bm->INVERT_PREYeaten[BFSinv_id];

//    bm->atEcologyModule->epiFlux[Filter_Shallow_N_i] = FunctGroupArray[BFSguild_id].processProps[0].growth - FunctGroupArray[BFSguild_id].processProps[0].mortality - bm->atEcologyModule->deadGlobal[BFSguild_id][adult_id]
//        - bm->INVERT_PREYeaten[BFSinv_id];


	bm->DebugFluxInfo[BFSguild_id][gain_id] = FunctGroupArray[BFSguild_id].processProps[0].growth;
	bm->DebugFluxInfo[BFSguild_id][loss_id] =
		FunctGroupArray[BFSguild_id].processProps[0].mortality + bm->atEcologyModule->linkageEPIMortality[bm->current_box][BFSguild_id][0] + bm->atEcologyModule->deadGlobal[BFSguild_id][adult_id] + bm->INVERT_PREYeaten[BFSinv_id];

/**
Other benthic filter feeders
**/
//	bm->atEcologyModule->epiFlux[Filter_Other_N_i] = FunctGroupArray[BFFguild_id].processProps[0].growth - FunctGroupArray[BFFguild_id].processProps[0].mortality - bm->atEcologyModule->deadGlobal[BFFguild_id][adult_id]
//		- bm->INVERT_PREYeaten[BFFinv_id];

    bm->atEcologyModule->epiFlux[FunctGroupArray[BFFguild_id].totNTracers[0]] = FunctGroupArray[BFFguild_id].processProps[0].growth - FunctGroupArray[BFFguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][BFFguild_id][0] - bm->atEcologyModule->deadGlobal[BFFguild_id][adult_id]
        - bm->INVERT_PREYeaten[BFFinv_id];



	bm->DebugFluxInfo[BFFguild_id][gain_id] = FunctGroupArray[BFFguild_id].processProps[0].growth;
	bm->DebugFluxInfo[BFFguild_id][loss_id] = FunctGroupArray[BFFguild_id].processProps[0].mortality + bm->atEcologyModule->linkageEPIMortality[bm->current_box][BFFguild_id][0] + bm->atEcologyModule->deadGlobal[BFFguild_id][adult_id] + bm->INVERT_PREYeaten[BFFinv_id];

/**
Deep benthic filter feeders
**/
//	bm->atEcologyModule->epiFlux[Filter_Deep_N_i] = FunctGroupArray[BFDguild_id].processProps[0].growth - FunctGroupArray[BFDguild_id].processProps[0].mortality - bm->atEcologyModule->deadGlobal[BFDguild_id][adult_id]
//		- bm->INVERT_PREYeaten[BFDinv_id];

    bm->atEcologyModule->epiFlux[FunctGroupArray[BFDguild_id].totNTracers[0]] = FunctGroupArray[BFDguild_id].processProps[0].growth - FunctGroupArray[BFDguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][BFDguild_id][0] - bm->atEcologyModule->deadGlobal[BFDguild_id][adult_id]
        - bm->INVERT_PREYeaten[BFDinv_id];


	bm->DebugFluxInfo[BFDguild_id][gain_id] = FunctGroupArray[BFDguild_id].processProps[0].growth;
	bm->DebugFluxInfo[BFDguild_id][loss_id] = FunctGroupArray[BFDguild_id].processProps[0].mortality + bm->atEcologyModule->linkageEPIMortality[bm->current_box][BFDguild_id][0] + bm->atEcologyModule->deadGlobal[BFDguild_id][adult_id] + bm->INVERT_PREYeaten[BFDinv_id];

/**
Ammonium in water column
**/
	bm->atEcologyModule->tracerFlux[NH3_i] += bm->NutsProd[WC][NH_id] - bm->NutsLost[WC][NH_id];

	bm->DebugInfo[bm->K_num_tot_sp+1][EPIFAUNA][DiagnostNH_id] = bm->atEcologyModule->tracerFlux[NH3_i];

	bm->DebugFluxInfo[NHwcguild_id][gain_id] = bm->NutsProd[WC][NH_id];
	bm->DebugFluxInfo[NHwcguild_id][loss_id] = bm->NutsLost[WC][NH_id];

/**
Ammonium in sediment
**/
	bm->atEcologyModule->sedFlux[NH3_i] += bm->NutsProd[SED][NH_id] - bm->NutsLost[SED][NH_id];
	bm->DebugInfo[bm->K_num_tot_sp+1][EPIFAUNA][DiagnostNHsed_id] = bm->atEcologyModule->sedFlux[NH3_i];

	bm->DebugFluxInfo[NHsedguild_id][gain_id] = bm->NutsProd[SED][NH_id];
	bm->DebugFluxInfo[NHsedguild_id][loss_id] = bm->NutsLost[SED][NH_id];

/**
Nitrate in water column
**/
	bm->atEcologyModule->tracerFlux[NO3_i] += - bm->NutsLost[WC][NO_id];
	bm->DebugFluxInfo[NOwcguild_id][loss_id] = bm->NutsLost[WC][NO_id];

/**
Nitrate in sediment
**/
	bm->atEcologyModule->sedFlux[NO3_i] += - bm->NutsLost[SED][NO_id];
	bm->DebugFluxInfo[NOsedguild_id][loss_id] = bm->NutsLost[SED][NO_id];

/**
Micronutrient in water column - dependent on N flux minus takeup due to primary production
**/
	if(bm->flagmicro){
		bm->atEcologyModule->tracerFlux[MicroNut_i] += bm->NutsProd[WC][NH_id] * X_FeN - bm->NutsLost[WC][Fe_id];

		bm->DebugFluxInfo[Fewcguild_id][gain_id] = bm->NutsProd[WC][NH_id] * X_FeN;
		bm->DebugFluxInfo[Fewcguild_id][loss_id] = bm->NutsLost[WC][Fe_id];

/**
Micronutrient in sediment - dependent on N flux minus takeup due to primary production
**/
		bm->atEcologyModule->sedFlux[MicroNut_i] += bm->NutsProd[SED][NH_id] * X_FeN - bm->NutsLost[SED][Fe_id];

		bm->DebugFluxInfo[Fesedguild_id][gain_id] = bm->NutsProd[SED][NH_id] * X_FeN;
		bm->DebugFluxInfo[Fesedguild_id][loss_id] = bm->NutsLost[SED][Fe_id];
	} else {
		bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
		bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
		bm->DebugFluxInfo[Fesedguild_id][gain_id] = 0.0;
		bm->DebugFluxInfo[Fesedguild_id][loss_id] = 0.0;
	}
/**
Labile detritus in the water column
**/

	bm->atEcologyModule->tracerFlux[FunctGroupArray[DLguild_id].totNTracers[0]] += bm->DetritusProd[WC][DLdet_id]
		- bm->DetritusLost[WC][DLdet_id];

	bm->DebugInfo[bm->K_num_tot_sp+1][EPIFAUNA][DiagnostDL_id] = bm->atEcologyModule->tracerFlux[FunctGroupArray[DLguild_id].totNTracers[0]];

	bm->DebugFluxInfo[DLguild_id][gain_id] = bm->DetritusProd[WC][DLdet_id];
	bm->DebugFluxInfo[DLguild_id][loss_id] = bm->DetritusLost[WC][DLdet_id];

/**
Labile detritus in sediment.
**/
	bm->atEcologyModule->sedFlux[FunctGroupArray[DLguild_id].totNTracers[0]] += bm->DetritusProd[SED][DLdet_id]
		- bm->DetritusLost[SED][DLdet_id];

	bm->DebugInfo[bm->K_num_tot_sp+1][EPIFAUNA][DiagnostDLsed_id] = bm->atEcologyModule->sedFlux[FunctGroupArray[DLguild_id].totNTracers[0]];

	bm->DebugFluxInfo[DLsedguild_id][gain_id] = bm->DetritusProd[SED][DLdet_id];
	bm->DebugFluxInfo[DLsedguild_id][loss_id] = bm->DetritusLost[SED][DLdet_id];

/**
Refractory Detritus in the water column
**/

	bm->atEcologyModule->tracerFlux[FunctGroupArray[DRguild_id].totNTracers[0]] += bm->DetritusProd[WC][DRdet_id] - bm->DetritusLost[WC][DRdet_id]
	- (FunctGroupArray[BFFguild_id].invertProps->transDR + FunctGroupArray[BFSguild_id].invertProps->transDR + FunctGroupArray[BFDguild_id].invertProps->transDR) / wcLayerThick;

	bm->DebugInfo[bm->K_num_tot_sp][EPIFAUNA][DiagnostDR_id] = - (FunctGroupArray[BFFguild_id].invertProps->transDR + FunctGroupArray[BFSguild_id].invertProps->transDR + FunctGroupArray[BFDguild_id].invertProps->transDR) / wcLayerThick;
	bm->DebugInfo[bm->K_num_tot_sp+1][EPIFAUNA][DiagnostDR_id] = bm->atEcologyModule->tracerFlux[FunctGroupArray[DRguild_id].totNTracers[0]];


	bm->DebugFluxInfo[DRguild_id][gain_id] = bm->DetritusProd[WC][DRdet_id];
	bm->DebugFluxInfo[DRguild_id][loss_id] = bm->DetritusLost[WC][DRdet_id]
		+ (FunctGroupArray[BFFguild_id].invertProps->transDR + FunctGroupArray[BFSguild_id].invertProps->transDR + FunctGroupArray[BFDguild_id].invertProps->transDR) / wcLayerThick;

/**
Refractory Detritus in the sediment. Material from discarded benthic invertebrate and primary
producer bycatch is deposited in refractory detritus as little available biomass involved.
**/
	bm->atEcologyModule->sedFlux[FunctGroupArray[DRguild_id].totNTracers[0]] += (FunctGroupArray[BFFguild_id].invertProps->transDR + FunctGroupArray[BFSguild_id].invertProps->transDR + FunctGroupArray[BFDguild_id].invertProps->transDR) / smLayerThick
		+ bm->DetritusProd[SED][DRdet_id] - bm->DetritusLost[SED][DRdet_id];

	bm->DebugInfo[bm->K_num_tot_sp][EPIFAUNA][DiagnostDRsed_id] = (FunctGroupArray[BFFguild_id].invertProps->transDR + FunctGroupArray[BFSguild_id].invertProps->transDR + FunctGroupArray[BFDguild_id].invertProps->transDR) / smLayerThick;
	bm->DebugInfo[bm->K_num_tot_sp+1][EPIFAUNA][DiagnostDRsed_id] = bm->atEcologyModule->sedFlux[FunctGroupArray[DRguild_id].totNTracers[0]];

	bm->DebugFluxInfo[DRsedguild_id][gain_id] = bm->DetritusProd[SED][DRdet_id]
		+ (FunctGroupArray[BFFguild_id].invertProps->transDR + FunctGroupArray[BFSguild_id].invertProps->transDR + FunctGroupArray[BFDguild_id].invertProps->transDR) / smLayerThick;
	bm->DebugFluxInfo[DRsedguild_id][loss_id] = bm->DetritusLost[SED][DRdet_id];

/*	if(bm->current_box == bm->checkbox){
		fprintf(llogfp," DetritusProdDR: %e, BFFtransDR: %e, BFStransDR: %e, BFDtransDR: %e, smLayerThick: %e\n",
			bm->DetritusProd[sed_id][DRdet_id], FunctGroupArray[BFFguild_id].invertProps->transDR, FunctGroupArray[BFSguild_id].invertProps->transDR, FunctGroupArray[BFDguild_id].invertProps->transDR, smLayerThick);
	}
*/
/**
Oxygen in water column
*/
	bm->atEcologyModule->tracerFlux[Oxygen_i] += - X_ON * (bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i]);

	bm->DebugFluxInfo[O2guild_id][loss_id] = X_ON * (bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i]);

/**
Oxygen in sediment - added here not in PPBIM
**/
	bm->atEcologyModule->sedFlux[Oxygen_i] += - X_ON * ( bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i] );

	bm->DebugFluxInfo[O2sedguild_id][loss_id] = X_ON * (bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i]);

/**
Detrital Si in Sediment
**/
	bm->atEcologyModule->sedFlux[Det_Si_i] += (bm->INVERT_PREYeaten[MBinv_id]
		+ bm->INVERT_PREYeaten[MBwcinv_id] + dead[MBguild_id][adult_id] + bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;

	bm->DebugFluxInfo[DSisedguild_id][gain_id] = (bm->INVERT_PREYeaten[MBinv_id]
		+ bm->INVERT_PREYeaten[MBwcinv_id] + dead[MBguild_id][adult_id] + bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;


	if( it_count == 1){
/**
Carrion in the water column (settling from above usually)
**/
		bm->atEcologyModule->tracerFlux[FunctGroupArray[DCguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[DCinv_id]
			+ bm->DetritusProd[WC][DCdet_id] - bm->DetritusLost[WC][DCdet_id];

		bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[WC][DCdet_id];
		bm->DebugFluxInfo[DCguild_id][loss_id] = bm->DetritusLost[WC][DCdet_id]	+ bm->INVERT_PREYeaten[DCinv_id];

/**
Carrion in the sediments carcasses of discarded vertebrate and cephalopod bycatch is
deposited here as sink quickly.
**/
		bm->atEcologyModule->sedFlux[FunctGroupArray[DCguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[DCsedinv_id]
			+ bm->DetritusProd[SED][DCdet_id] - bm->DetritusLost[SED][DCdet_id];;

		bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[SED][DCdet_id];
		bm->DebugFluxInfo[DCguild_id][loss_id] = bm->DetritusLost[SED][DCdet_id] + bm->INVERT_PREYeaten[DCsedinv_id];

/**
Large carnivorous zooplankton in the water column
**/
    	bm->atEcologyModule->tracerFlux[FunctGroupArray[ZLguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[ZLinv_id];

		bm->DebugFluxInfo[ZLguild_id][loss_id] = bm->INVERT_PREYeaten[ZLinv_id];

/**
Gelatinous zooplankton in the water column
**/

		bm->atEcologyModule->tracerFlux[FunctGroupArray[ZGguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[ZGinv_id];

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
			jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * jCEP / (jCEP + aCEP + small_num);
			aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * aCEP / (jCEP + aCEP + small_num);
		}

//        for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
//            bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]] += FunctGroupArray[guild].processProps[cohort].growth -  FunctGroupArray[guild].processProps[cohort].mortality - jCEPgraze_eaten;
//        }
//


		//bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[0]] += FunctGroupArray[jCEPguild_id].processProps[0].growth -  FunctGroupArray[jCEPguild_id].processProps[0].mortality - jCEPgraze_eaten;
		//bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[1]] += FunctGroupArray[CEPguild_id].processProps[1].growth -  FunctGroupArray[CEPguild_id].processProps[1].mortality - aCEPgraze_eaten;

//        bm->DebugFluxInfo[jCEPguild_id][gain_id] = FunctGroupArray[jCEPguild_id].processProps[0].growth;
//        bm->DebugFluxInfo[jCEPguild_id][loss_id] = FunctGroupArray[jCEPguild_id].processProps[0].mortality + jCEPgraze_eaten;
//
//        bm->DebugFluxInfo[CEPguild_id][gain_id] = FunctGroupArray[CEPguild_id].processProps[1].growth;
//        bm->DebugFluxInfo[CEPguild_id][loss_id] =  FunctGroupArray[CEPguild_id].processProps[1].mortality + aCEPgraze_eaten;

        bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[0]] += FunctGroupArray[CEPguild_id].processProps[0].growth -  FunctGroupArray[CEPguild_id].processProps[0].mortality - bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][CEPguild_id][0] - jCEPgraze_eaten;
        bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[1]] += FunctGroupArray[CEPguild_id].processProps[1].growth -  FunctGroupArray[CEPguild_id].processProps[1].mortality - bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][CEPguild_id][1] - aCEPgraze_eaten;


		bm->DebugFluxInfo[jCEPguild_id][gain_id] = FunctGroupArray[CEPguild_id].processProps[0].growth;
		bm->DebugFluxInfo[jCEPguild_id][loss_id] = FunctGroupArray[CEPguild_id].processProps[0].mortality + bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][CEPguild_id][0] + jCEPgraze_eaten;

		bm->DebugFluxInfo[CEPguild_id][gain_id] = FunctGroupArray[CEPguild_id].processProps[1].growth;
		bm->DebugFluxInfo[CEPguild_id][loss_id] =  FunctGroupArray[CEPguild_id].processProps[1].mortality + bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][CEPguild_id][1] + aCEPgraze_eaten;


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
			jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * jPWN / (jPWN + aPWN + small_num);
			aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * aPWN / (jPWN + aPWN + small_num);
		}

//		bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[0]] += FunctGroupArray[jPWNguild_id].processProps[0].growth - FunctGroupArray[jPWNguild_id].processProps[0].mortality - jPWNgraze_eaten;
//		bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[1]] += FunctGroupArray[PWNguild_id].processProps[1].growth - FunctGroupArray[PWNguild_id].processProps[1].mortality - aPWNgraze_eaten;
//
//		bm->DebugFluxInfo[jPWNguild_id][gain_id] = FunctGroupArray[jPWNguild_id].processProps[0].growth;
//		bm->DebugFluxInfo[jPWNguild_id][loss_id] = FunctGroupArray[jPWNguild_id].processProps[0].mortality + jPWNgraze_eaten;
//
//		bm->DebugFluxInfo[PWNguild_id][gain_id] = FunctGroupArray[PWNguild_id].processProps[1].growth;
//		bm->DebugFluxInfo[PWNguild_id][loss_id] = FunctGroupArray[PWNguild_id].processProps[1].mortality + aPWNgraze_eaten;

        bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[0]] += FunctGroupArray[PWNguild_id].processProps[0].growth - FunctGroupArray[PWNguild_id].processProps[0].mortality - bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][PWNguild_id][0] - jPWNgraze_eaten;
        bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[1]] += FunctGroupArray[PWNguild_id].processProps[1].growth - FunctGroupArray[PWNguild_id].processProps[1].mortality - bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][PWNguild_id][1] - aPWNgraze_eaten;

        bm->DebugFluxInfo[jPWNguild_id][gain_id] = FunctGroupArray[PWNguild_id].processProps[0].growth;
        bm->DebugFluxInfo[jPWNguild_id][loss_id] = FunctGroupArray[PWNguild_id].processProps[0].mortality + bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][PWNguild_id][0] + jPWNgraze_eaten;

        bm->DebugFluxInfo[PWNguild_id][gain_id] = FunctGroupArray[PWNguild_id].processProps[1].growth;
        bm->DebugFluxInfo[PWNguild_id][loss_id] = FunctGroupArray[PWNguild_id].processProps[1].mortality + bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][PWNguild_id][1] + aPWNgraze_eaten;

/**
Benthic grazers (epifauna)
**/

		//bm->atEcologyModule->epiFlux[Benthic_grazer_N_i] = FunctGroupArray[BGguild_id].processProps[0].growth - FunctGroupArray[BGguild_id].processProps[0].mortality - dead[BGguild_id][adult_id] - bm->INVERT_PREYeaten[BGinv_id];
        bm->atEcologyModule->epiFlux[FunctGroupArray[BGguild_id].totNTracers[0]] = FunctGroupArray[BGguild_id].processProps[0].growth - FunctGroupArray[BGguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][BGguild_id][0] - dead[BGguild_id][adult_id] - bm->INVERT_PREYeaten[BGinv_id];


		bm->DebugFluxInfo[BGguild_id][gain_id] = FunctGroupArray[BGguild_id].processProps[0].growth;
		bm->DebugFluxInfo[BGguild_id][loss_id] = FunctGroupArray[BGguild_id].processProps[0].mortality + bm->atEcologyModule->linkageEPIMortality[bm->current_box][BGguild_id][0] + dead[BGguild_id][adult_id] + bm->INVERT_PREYeaten[BGinv_id];

/**
Megazoobenthos (epifaunal carnivores)
**/

		guild = BMLguild_id;
		bm->atEcologyModule->epiFlux[FunctGroupArray[BMLguild_id].totNTracers[0]] = FunctGroupArray[BMLguild_id].processProps[0].growth - FunctGroupArray[BMLguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][BMLguild_id][0] - dead[BMLguild_id][adult_id]
			- bm->INVERT_PREYeaten[BMLinv_id];

        //bm->atEcologyModule->epiFlux[Megazoobenthos_N_i] = FunctGroupArray[BMLguild_id].processProps[0].growth - FunctGroupArray[BMLguild_id].processProps[0].mortality - dead[BMLguild_id][adult_id]
        //    - bm->INVERT_PREYeaten[BMLinv_id];

		bm->DebugFluxInfo[BMLguild_id][gain_id] = FunctGroupArray[BMLguild_id].processProps[0].growth;
		bm->DebugFluxInfo[BMLguild_id][loss_id] = FunctGroupArray[BMLguild_id].processProps[0].mortality +  bm->atEcologyModule->linkageEPIMortality[bm->current_box][BMLguild_id][0] + dead[BMLguild_id][adult_id] + bm->INVERT_PREYeaten[BMLinv_id];

/**
Shallow macrozoobenthos (epifaunal carnivores)
**/
		//bm->atEcologyModule->epiFlux[Macrobenth_Shallow_N_i] = FunctGroupArray[BMSguild_id].processProps[0].growth - FunctGroupArray[BMSguild_id].processProps[0].mortality - dead[BMSguild_id][adult_id]
		//	- bm->INVERT_PREYeaten[BMSinv_id];

        bm->atEcologyModule->epiFlux[FunctGroupArray[BMSguild_id].totNTracers[0]] = FunctGroupArray[BMSguild_id].processProps[0].growth - FunctGroupArray[BMSguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][BMSguild_id][0] - dead[BMSguild_id][adult_id]
            - bm->INVERT_PREYeaten[BMSinv_id];


		bm->DebugFluxInfo[BMSguild_id][gain_id] = FunctGroupArray[BMSguild_id].processProps[0].growth;
		bm->DebugFluxInfo[BMSguild_id][loss_id] = FunctGroupArray[BMSguild_id].processProps[0].mortality + bm->atEcologyModule->linkageEPIMortality[bm->current_box][BMSguild_id][0] + dead[BMSguild_id][adult_id] + bm->INVERT_PREYeaten[BMSinv_id];

/**
Deep macrozoobenthos (epifaunal carnivores)
**/
		//bm->atEcologyModule->epiFlux[Macrobenth_Deep_N_i] = FunctGroupArray[BMDguild_id].processProps[0].growth - FunctGroupArray[BMDguild_id].processProps[0].mortality - dead[BMDguild_id][adult_id]
		//	- bm->INVERT_PREYeaten[BMDinv_id];

        bm->atEcologyModule->epiFlux[FunctGroupArray[BMDguild_id].totNTracers[0]] = FunctGroupArray[BMDguild_id].processProps[0].growth - FunctGroupArray[BMDguild_id].processProps[0].mortality - bm->atEcologyModule->linkageEPIMortality[bm->current_box][BMDguild_id][0] - dead[BMDguild_id][adult_id]
            - bm->INVERT_PREYeaten[BMDinv_id];

		bm->DebugFluxInfo[BMDguild_id][gain_id] = FunctGroupArray[BMDguild_id].processProps[0].growth;
		bm->DebugFluxInfo[BMDguild_id][loss_id] = FunctGroupArray[BMDguild_id].processProps[0].mortality + bm->atEcologyModule->linkageEPIMortality[bm->current_box][BMDguild_id][0] + dead[BMDguild_id][adult_id] + bm->INVERT_PREYeaten[BMDinv_id];

/**
Meiobenthos in the sediment
**/

		bm->atEcologyModule->sedFlux[FunctGroupArray[BOguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[BOinv_id];

		bm->DebugFluxInfo[BOguild_id][loss_id] = bm->INVERT_PREYeaten[BOinv_id];

/**
Deposit feeders in the sediment
**/
		bm->atEcologyModule->sedFlux[FunctGroupArray[BDguild_id].totNTracers[0]] += - dead[BDguild_id][adult_id] - bm->INVERT_PREYeaten[BDinv_id];

		bm->DebugFluxInfo[BDguild_id][loss_id] = bm->INVERT_PREYeaten[BDinv_id];

/**
Infaunal carnivores in the sediment
**/
		bm->atEcologyModule->sedFlux[FunctGroupArray[BCguild_id].totNTracers[0]] += - dead[BCguild_id][adult_id] - bm->INVERT_PREYeaten[BCinv_id];

		bm->DebugFluxInfo[BCguild_id][loss_id] = bm->INVERT_PREYeaten[BCinv_id];

/**
Vertebrate fluxes
**/

		for(guild=0; guild<nvertsp; guild++){
			for(kij=0; kij<ncohorts; kij++){
				bm->DebugFluxInfo[guild][gain_id] =  FunctGroupArray[guild].processProps[kij].grow[SN_id] + FunctGroupArray[guild].processProps[kij].grow[RN_id];
				bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[kij].dead + bm->VERT_PREYeaten[guild][kij];

				if(!(_finite(FunctGroupArray[guild].processProps[kij].grow[RN_id])) || !(_finite(FunctGroupArray[guild].processProps[kij].grow[SN_id])) || !(_finite(FunctGroupArray[guild].processProps[kij].dead)) || !(_finite(bm->VERT_PREYeaten[guild][kij]))){
					quit("day: %e box-%d-%d %s-%d has growSN: %e, growRN: %e dead: %e, eaten: %e\n",
						bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guild], kij, FunctGroupArray[guild].processProps[kij].grow[SN_id], FunctGroupArray[guild].processProps[kij].grow[RN_id], FunctGroupArray[guild].processProps[kij].dead, bm->VERT_PREYeaten[guild][kij]);
				}

			}
		}

		if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
			fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
			for(guild=0; guild<bm->K_num_cohorts; guild++){
				fprintf(llogfp, "epi %s grow-SN%d %e growRN%d %e dead-%d %e eaten-%d %e\n",
					bm->spNAME[bm->which_check], guild, FunctGroupArray[bm->which_check].processProps[guild].grow[SN_id], guild, FunctGroupArray[bm->which_check].processProps[guild].grow[RN_id], guild, FunctGroupArray[bm->which_check].processProps[guild].dead, guild, bm->VERT_PREYeaten[bm->which_check][guild]);
			}
		}

		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
					bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].structNTracers[cohort]] = FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id];
					bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].resNTracers[cohort]] = FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];
					bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] +=
						-(FunctGroupArray[fgIndex].processProps[cohort].dead + bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][fgIndex][cohort]
								+ bm->VERT_PREYeaten[fgIndex][cohort]);


					//if(bm->newmonth && (bm->which_check == fgIndex)){
					/*
					if(bm->newmonth && (bm->which_check == fgIndex)){
						fprintf(llogfp, "Time: %e box%d-%d %s-%d totnumdead: %e (dead: %e, eaten: %e)\n",
							bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[fgIndex], cohort, (FunctGroupArray[fgIndex].processProps[cohort].dead + bm->VERT_PREYeaten[fgIndex][cohort]), FunctGroupArray[fgIndex].processProps[cohort].dead, bm->VERT_PREYeaten[fgIndex][cohort]);
					}
					*/
				}
			}
		}
/**
Vertebrate biomasses
**/
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
				bm->atEcologyModule->localTracer[FunctGroupArray[fgIndex].totNTracers[0]] = TotVERT[fgIndex];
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
			bm->atEcologyModule->localFish[BD_Catch_FC4_i] += bm->Catch[bm->current_box][BDcat_id][BDdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Catch_FC22_i] += bm->Catch[bm->current_box][BDcat_id][BDdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Catch_FC4_i] += bm->Catch[bm->current_box][BFScat_id][BFSdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Catch_FC4_i] += bm->Catch[bm->current_box][BFFcat_id][BFFdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Catch_FC22_i] += bm->Catch[bm->current_box][BFFcat_id][BFFdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Catch_FC4_i] += bm->Catch[bm->current_box][BGcat_id][BGdredge_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Catch_FC22_i] += bm->Catch[bm->current_box][BGcat_id][BGdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC10_i] += bm->Catch[bm->current_box][BMScat_id][BMStrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC12_i] += bm->Catch[bm->current_box][BMScat_id][BMStrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC22_i] += bm->Catch[bm->current_box][BMScat_id][BMSdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC26_i] += bm->Catch[bm->current_box][BMScat_id][BMSptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Catch_FC10_i] += bm->Catch[bm->current_box][BMLcat_id][BMLtrap_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Catch_FC22_i] += bm->Catch[bm->current_box][BMLcat_id][BMLdive_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Catch_FC26_i] += bm->Catch[bm->current_box][BMLcat_id][BMLptrawl_id][bm->current_layer] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Catch_FC32_i] += bm->Catch[bm->current_box][MAcat_id][MAmow_id][bm->current_layer] * bm->X_CN * mg_2_tonne;


			/* Store discards */
			bm->atEcologyModule->localFish[BC_Discards_FC12_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC14_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC15_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC16_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC26_i] += bm->Discards[bm->current_box][BCguild_id][BCptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC27_i] += bm->Discards[bm->current_box][BCguild_id][BCtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC29_i] += bm->Discards[bm->current_box][BCguild_id][BCtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC4_i] += bm->Discards[bm->current_box][BDguild_id][BDdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC10_i] += bm->Discards[bm->current_box][BDguild_id][BDtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC12_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC13_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC14_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC15_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC16_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC22_i] += bm->Discards[bm->current_box][BDguild_id][BDdive_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC26_i] += bm->Discards[bm->current_box][BDguild_id][BDptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC27_i] += bm->Discards[bm->current_box][BDguild_id][BDtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC29_i] += bm->Discards[bm->current_box][BDguild_id][BDtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC32_i] += bm->Discards[bm->current_box][BDguild_id][BDmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC4_i] += bm->Discards[bm->current_box][BFSguild_id][BFSdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC12_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC13_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC14_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC15_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC16_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC26_i] += bm->Discards[bm->current_box][BFSguild_id][BFSptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC27_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC29_i] += bm->Discards[bm->current_box][BFSguild_id][BFStrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC4_i] += bm->Discards[bm->current_box][BFFguild_id][BFFdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC12_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC13_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC14_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC15_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC16_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC22_i] += bm->Discards[bm->current_box][BFFguild_id][BFFdive_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC26_i] += bm->Discards[bm->current_box][BFFguild_id][BFFptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC27_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC29_i] += bm->Discards[bm->current_box][BFFguild_id][BFFtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC32_i] += bm->Discards[bm->current_box][BFFguild_id][BFFmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC4_i] += bm->Discards[bm->current_box][BFDguild_id][BFDdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC12_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC13_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC14_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC15_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC16_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC26_i] += bm->Discards[bm->current_box][BFDguild_id][BFDptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC27_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC29_i] += bm->Discards[bm->current_box][BFDguild_id][BFDtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC4_i] += bm->Discards[bm->current_box][BGguild_id][BGdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC10_i] += bm->Discards[bm->current_box][BGguild_id][BGtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC12_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC13_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC14_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC15_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC16_i] += bm->Discards[bm->current_box][BGguild_id][BGtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC22_i] += bm->Discards[bm->current_box][BGguild_id][BGdive_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC26_i] += bm->Discards[bm->current_box][BGguild_id][BGptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC29_i] += bm->Discards[bm->current_box][BGguild_id][BGtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC4_i] += bm->Discards[bm->current_box][BMDguild_id][BMDdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC10_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC11_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC12_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC13_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC14_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC15_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC16_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC26_i] += bm->Discards[bm->current_box][BMDguild_id][BMDptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC29_i] += bm->Discards[bm->current_box][BMDguild_id][BMDtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC4_i] += bm->Discards[bm->current_box][BMSguild_id][BMSdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC10_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC11_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC12_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC13_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC14_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC15_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC16_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl6_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC22_i] += bm->Discards[bm->current_box][BMSguild_id][BMSdive_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC26_i] += bm->Discards[bm->current_box][BMSguild_id][BMSptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC27_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC29_i] += bm->Discards[bm->current_box][BMSguild_id][BMStrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC4_i] += bm->Discards[bm->current_box][BMLguild_id][BMLdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC10_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC11_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC12_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC13_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC14_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC15_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC16_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC22_i] += bm->Discards[bm->current_box][BMLguild_id][BMLdive_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC26_i] += bm->Discards[bm->current_box][BMLguild_id][BMLptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC29_i] += bm->Discards[bm->current_box][BMLguild_id][BMLtrap3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC32_i] += bm->Discards[bm->current_box][BMLguild_id][BMLmow_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC4_i] += bm->Discards[bm->current_box][MAguild_id][MAdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC12_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC14_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC15_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC16_i] += bm->Discards[bm->current_box][MAguild_id][MAtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC26_i] += bm->Discards[bm->current_box][MAguild_id][MAptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC29_i] += bm->Discards[bm->current_box][MAguild_id][MAtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC12_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC14_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC15_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC16_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC26_i] += bm->Discards[bm->current_box][MBguild_id][MBptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC27_i] += bm->Discards[bm->current_box][MBguild_id][MBtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC29_i] += bm->Discards[bm->current_box][MBguild_id][MBtrap_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC4_i] += bm->Discards[bm->current_box][SGguild_id][SGdredge_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC12_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl2_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC14_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl4_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC15_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC16_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl5_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC26_i] += bm->Discards[bm->current_box][SGguild_id][SGptrawl_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC27_i] += bm->Discards[bm->current_box][SGguild_id][SGtrawl3_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC29_i] += bm->Discards[bm->current_box][SGguild_id][SGtrap_id] * bm->X_CN * mg_2_tonne;

			/* Recreational Catches */
			bm->atEcologyModule->localFish[Tot_BC_RecCatch_i] += bm->RecCatch[bm->current_box][BCguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BD_RecCatch_i] += bm->RecCatch[bm->current_box][BDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFS_RecCatch_i] += bm->RecCatch[bm->current_box][BFSguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFF_RecCatch_i] += bm->RecCatch[bm->current_box][BFFguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFD_RecCatch_i] += bm->RecCatch[bm->current_box][BFDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BG_RecCatch_i] += bm->RecCatch[bm->current_box][BGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMD_RecCatch_i] += bm->RecCatch[bm->current_box][BMDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMS_RecCatch_i] += bm->RecCatch[bm->current_box][BMSguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BML_RecCatch_i] += bm->RecCatch[bm->current_box][BMLguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MA_RecCatch_i] += bm->RecCatch[bm->current_box][MAguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SG_RecCatch_i] += bm->RecCatch[bm->current_box][SGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MB_RecCatch_i] += bm->RecCatch[bm->current_box][MBguild_id] * bm->X_CN * mg_2_tonne;

			/* Total Catches */
			bm->atEcologyModule->localFish[Tot_BD_Catch_i] += bm->totcatch[BDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFS_Catch_i] += bm->totcatch[BFScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFF_Catch_i] += bm->totcatch[BFFcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BG_Catch_i] += bm->totcatch[BGcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMS_Catch_i] += bm->totcatch[BMScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BML_Catch_i] += bm->totcatch[BMLcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MA_Catch_i] += bm->totcatch[MAcat_id] * bm->X_CN * mg_2_tonne;


			/* Total Discards */
			bm->atEcologyModule->localFish[Tot_BC_Discards_i] += bm->totdiscards[BCguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BD_Discards_i] += bm->totdiscards[BDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFS_Discards_i] += bm->totdiscards[BFSguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFF_Discards_i] += bm->totdiscards[BFFguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFD_Discards_i] += bm->totdiscards[BFDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BG_Discards_i] += bm->totdiscards[BGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMD_Discards_i] += bm->totdiscards[BMDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMS_Discards_i] += bm->totdiscards[BMSguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BML_Discards_i] += bm->totdiscards[BMLguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MA_Discards_i] += bm->totdiscards[MAguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SG_Discards_i] += bm->totdiscards[SGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MB_Discards_i] += bm->totdiscards[MBguild_id] * bm->X_CN * mg_2_tonne;

		}
/**
Diagnostic variables
**/

		/* Begin with those that remain unchanged whether there is
		   a single watercolumn layer or this is the bottom of
		   many layers. That is the epibenthic values which will
		   have zero values for overlying watercolumn anyway
		*/

        for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
        {
            switch(FunctGroupArray[fgIndex].groupType){
                case AGE_STRUCTURED:
                    /* If not in surface layer then add to whats already there don't overwrite it */
                    if(bm->current_layer < bm->boxes[bm->current_box].nz - 1){
                        for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                            bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] += FunctGroupArray[fgIndex].processProps[cohort].GrazeLive;
                            bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] += FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id] + FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];
                        }
                    }
                    else
                    {

                        /* In the surface layer begin the record (nothing to append) */
                         for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

                            bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] += FunctGroupArray[fgIndex].processProps[cohort].GrazeLive;
                            bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] += FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id] + FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];
                        }
                    }
                    break;
                case AGE_STRUCTURED_BIOMASS:
                    if(fgIndex != CEPguild_id){
                         for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
                        {
                            bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrazingTracers[0]] += FunctGroupArray[fgIndex].processProps[cohort].grazing;
                            bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].prodnTracers[0]] += FunctGroupArray[fgIndex].processProps[cohort].growth;
                        }
                    }

                    break;
                case BIOMASS:
                    if(FunctGroupArray[fgIndex].invert_type == SED_EP_OTHER || FunctGroupArray[fgIndex].invert_type == MOB_EP_OTHER){
                        bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrazingTracers[0]] += FunctGroupArray[fgIndex].processProps[0].grazing;
                        bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].prodnTracers[0]] += FunctGroupArray[fgIndex].processProps[0].growth;
                    }

                    break;

            }
        }
	}

	/* Do the mortality estimates */
	for(guild=0; guild<bm->K_num_vert_sp; guild++){
	    int n;

		/* For use in pseudo M estimate */
		fished_chrt = (int)(bm->SP_prms[guild][Age95pcntV_id]);
		if(fished_chrt < (bm->K_num_cohorts/2))
			fished_chrt = (bm->K_num_cohorts/2);

		//bm->calcMnum[guild][current_id] += bm->VERT_PREYeaten[guild][fished_chrt]; // Summation here as have already been through WaterColumn

		for(n = 0; n < FunctGroupArray[guild].numCohorts; n++)
		    bm->calcMnum[guild][current_id] += bm->VERT_PREYeaten[guild][n]; // Summation here as have already been through WaterColumn
	}

	/* Now do invertebrates */
    for(guild=bm->K_num_vert_sp; guild<bm->K_num_tot_sp; guild++){


		fished_chrt = (FunctGroupArray[guild].numCohorts/2);

        /* For use in pseudo M estimate */

		/* Take into account both the water column and sediment linkage mortality. Most values should be 0 so will have no effect */
		if(FunctGroupArray[guild].habitat_type == EPIFAUNA){
			if(FunctGroupArray[guild].isPrey == TRUE){
				bm->calcMnum[guild][current_id] += (
						bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
						+ FunctGroupArray[guild].processProps[fished_chrt].mortality
						+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][fished_chrt]
						+ bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][fished_chrt]);
			}else{
				bm->calcMnum[guild][current_id] +=
				    (FunctGroupArray[guild].processProps[fished_chrt].mortality
						+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][fished_chrt]
						+ bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][fished_chrt]);
			}

		} else{// Summation here as have already been through WaterColumn and Sediment model calls
			bm->calcMnum[guild][current_id] += FunctGroupArray[guild].processProps[fished_chrt].mortality
						+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][fished_chrt]
						+ bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][fished_chrt];

		}
	}

/**
Determine habitat coverage
**/

    bm->atEcologyModule->localEpi[FunctGroupArray[MAguild_id].CoverTracer] = min(1.0, MA / FunctGroupArray[MAguild_id].invertProps->max);
    bm->atEcologyModule->localEpi[FunctGroupArray[SGguild_id].CoverTracer] = min(1.0, SG / FunctGroupArray[SGguild_id].invertProps->max);
    bm->atEcologyModule->localEpi[FunctGroupArray[MBguild_id].CoverTracer] = min(1.0, MBsed / FunctGroupArray[MBguild_id].invertProps->max);
    if(!FunctGroupArray[BFSguild_id].invertProps->flagLim){
        bm->atEcologyModule->localEpi[FunctGroupArray[BFSguild_id].CoverTracer] = min(1.0, BFS / FunctGroupArray[BFSguild_id].invertProps->max);
        bm->atEcologyModule->localEpi[FunctGroupArray[BFDguild_id].CoverTracer] = min(1.0, BFD / FunctGroupArray[BFDguild_id].invertProps->max);
        bm->atEcologyModule->localEpi[FunctGroupArray[BFFguild_id].CoverTracer] = min(1.0, BFF / FunctGroupArray[BFFguild_id].invertProps->max);
    } else {
        bm->atEcologyModule->localEpi[FunctGroupArray[BFSguild_id].CoverTracer] = min(1.0, BFS / (50.0 * FunctGroupArray[BFSguild_id].invertProps->thresh));
        bm->atEcologyModule->localEpi[FunctGroupArray[BFDguild_id].CoverTracer] = min(1.0, BFD / (50.0 * FunctGroupArray[BFDguild_id].invertProps->thresh));
        bm->atEcologyModule->localEpi[FunctGroupArray[BFFguild_id].CoverTracer] = min(1.0, BFF / (50.0 * FunctGroupArray[BFFguild_id].invertProps->thresh));
    }


/**
Diagnostic variables and ecological indicators
**/

   	if(it_count == 1){
		bm->atEcologyModule->localDiag[DivCount_i] += DivHere;
		bm->atEcologyModule->localDiag[InfEpi_ratio_i] += InfEpiRatio;
	}

   	//TODO - update these with the new seagrass cohorts.

    bm->atEcologyModule->diagFlux[FunctGroupArray[BFSguild_id].GrazingTracers[0]] += FunctGroupArray[BFSguild_id].processProps[0].grazing;
    bm->atEcologyModule->diagFlux[FunctGroupArray[BFSguild_id].prodnTracers[0]] += FunctGroupArray[BFSguild_id].processProps[0].growth;

    bm->atEcologyModule->diagFlux[FunctGroupArray[BFDguild_id].GrazingTracers[0]] += FunctGroupArray[BFDguild_id].processProps[0].grazing;
    bm->atEcologyModule->diagFlux[FunctGroupArray[BFDguild_id].prodnTracers[0]] +=  FunctGroupArray[BFDguild_id].processProps[0].growth;

    bm->atEcologyModule->diagFlux[FunctGroupArray[BFFguild_id].GrazingTracers[0]] += FunctGroupArray[BFFguild_id].processProps[0].grazing;
    bm->atEcologyModule->diagFlux[FunctGroupArray[BFFguild_id].prodnTracers[0]] +=  FunctGroupArray[BFFguild_id].processProps[0].growth;

    bm->atEcologyModule->diagFlux[FunctGroupArray[SGguild_id].prodnTracers[0]] += FunctGroupArray[SGguild_id].processProps[0].growth;
    bm->atEcologyModule->diagFlux[FunctGroupArray[MAguild_id].prodnTracers[0]] += FunctGroupArray[MAguild_id].processProps[0].growth;

	bm->atEcologyModule->localSed[Stress_i] = surf_stress;

/** check diagnostics **/
	if(bm->which_check < not_tracking_flux){

		/* Only += here as done basic assignment (=) in WaterColumnBox() or SedimentBox() */
		bm->atEcologyModule->localTracer[DiagNGain_i] += bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
		bm->atEcologyModule->localTracer[DiagNLoss_i] += bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
		bm->atEcologyModule->localTracer[DiagNFlux_i] += (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;
	}

	if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart))
		Call_Diagnostics(bm,EPIFAUNA,llogfp,0);

	if(bm->checkbiom && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart)){
		fprintf(llogfp, "EpibenthicBox\n");
		TotalAbundance(bm, bm->dt, 1, llogfp);
	}
/** test balance **/

    if (bm->ecotest > 1) {


		wcFlux1 = bm->atEcologyModule->tracerFlux[NH3_i]
		 + bm->atEcologyModule->tracerFlux[NO3_i]
		 + bm->atEcologyModule->tracerFlux[DON_i]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[MBguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[PLguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[DFguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[PSguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[ZMguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[ZSguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[BBguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[BOguild_id].totNTracers[0]]
	     + bm->atEcologyModule->tracerFlux[FunctGroupArray[DLguild_id].totNTracers[0]]
		 + bm->atEcologyModule->tracerFlux[FunctGroupArray[DRguild_id].totNTracers[0]];

		smFlux1 = (bm->atEcologyModule->sedFlux[NH3_i]+ bm->atEcologyModule->sedFlux[NO3_i]
		         + bm->atEcologyModule->sedFlux[DON_i] ) * sporosity
		         + bm->atEcologyModule->sedFlux[Denitrification_i]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[MBguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[PLguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[DFguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[PSguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[ZMguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[ZSguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[PBguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[BBguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[BOguild_id].totNTracers[0]]
			     + bm->atEcologyModule->sedFlux[FunctGroupArray[DLguild_id].totNTracers[0]]
				 + bm->atEcologyModule->sedFlux[FunctGroupArray[DRguild_id].totNTracers[0]];

        epiFlux1 = bm->atEcologyModule->epiFlux[FunctGroupArray[BFSguild_id].totNTracers[0]]
                 + bm->atEcologyModule->epiFlux[FunctGroupArray[BFFguild_id].totNTracers[0]]
                 + bm->atEcologyModule->epiFlux[FunctGroupArray[BFDguild_id].totNTracers[0]]
                 + bm->atEcologyModule->epiFlux[FunctGroupArray[MAguild_id].totNTracers[0]];

        if(bm->flag_macro_model){
        	for(cohort = 0; cohort < FunctGroupArray[SGguild_id].numCohorts; cohort++){
        		epiFlux1+= bm->atEcologyModule->epiFlux[FunctGroupArray[SGguild_id].totNTracers[cohort]];
        	}

        }else{
        	 epiFlux1 += bm->atEcologyModule->epiFlux[FunctGroupArray[SGguild_id].totNTracers[0]];
        }


		epiFlux1 = epiFlux1 / smLayerThick;

		if( it_count == 1 ){
			wcFlux2 = 0.0;
			for(guild=0; guild<bm->K_num_vert_sp; guild++){
				for(kij=0; kij<ncohorts; kij++){
					wcFlux2 += (FunctGroupArray[guild].processProps[kij].grow[SN_id] + FunctGroupArray[guild].processProps[kij].grow[RN_id])*VERTinfo[guild][kij][DEN_id] / bm->cell_vol
				   + (FunctGroupArray[guild].processProps[kij].dead + bm->VERT_PREYeaten[guild][kij])*(VERTinfo[guild][kij][SN_id] + VERTinfo[guild][kij][RN_id]) / bm->cell_vol;
				}
			}

			wcFlux3 = bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[0]] + bm->atEcologyModule->tracerFlux[FunctGroupArray[CEPguild_id].totNTracers[1]]
				+ bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[0]] + bm->atEcologyModule->tracerFlux[FunctGroupArray[PWNguild_id].totNTracers[1]];

			wcFlux4 = bm->atEcologyModule->tracerFlux[FunctGroupArray[ZLguild_id].totNTracers[0]]
			    + bm->atEcologyModule->tracerFlux[FunctGroupArray[BDguild_id].totNTracers[0]]
			  + bm->atEcologyModule->tracerFlux[FunctGroupArray[BCguild_id].totNTracers[0]]
				+ bm->atEcologyModule->tracerFlux[FunctGroupArray[ZGguild_id].totNTracers[0]]
			  + bm->atEcologyModule->tracerFlux[FunctGroupArray[DCguild_id].totNTracers[0]];

			smFlux2 = bm->atEcologyModule->sedFlux[FunctGroupArray[ZLguild_id].totNTracers[0]]
			    + bm->atEcologyModule->sedFlux[FunctGroupArray[BDguild_id].totNTracers[0]]
			    + bm->atEcologyModule->sedFlux[FunctGroupArray[BCguild_id].totNTracers[0]]
				+ bm->atEcologyModule->sedFlux[FunctGroupArray[ZGguild_id].totNTracers[0]]
				+ bm->atEcologyModule->sedFlux[FunctGroupArray[DCguild_id].totNTracers[0]];

            epiFlux2 = bm->atEcologyModule->epiFlux[FunctGroupArray[BGguild_id].totNTracers[0]]
                + bm->atEcologyModule->epiFlux[FunctGroupArray[BMDguild_id].totNTracers[0]]
                + bm->atEcologyModule->epiFlux[FunctGroupArray[BMLguild_id].totNTracers[0]]
                + bm->atEcologyModule->epiFlux[FunctGroupArray[BMSguild_id].totNTracers[0]];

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
						epiFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol * bm->dt + small_num);
					} else {
						epiFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol * bm->dt + small_num);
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

			/*Figure out the culprit */
			MaxFluxCheck(bm, VERTinfo, epi_id, &flux_sp, &max_flux_id, &flux_model_id, &fluxnum, llogfp);
			if(flux_model_id > 0){
				switch(flux_model_id){
				case WC:
					fprintf(llogfp,"EpibenthicBox: biggest watercolumn flux was wcFlux[%s] = %e\n", bm->spNAME[flux_sp], bm->atEcologyModule->tracerFlux[max_flux_id]);
					break;
				case SED:
					fprintf(llogfp,"EpibenthicBox: biggest sediment flux was sedFlux[%s] = %e\n", bm->spNAME[flux_sp], bm->atEcologyModule->sedFlux[max_flux_id]);
					break;
				case EPIFAUNA:
					fprintf(llogfp,"EpibenthicBox: biggest epibenthic flux was epiFlux[%s] = %e\n", bm->spNAME[flux_sp], bm->atEcologyModule->epiFlux[max_flux_id]);
					break;
				case growth_id:
					fprintf(llogfp,"EpibenthicBox: biggest flux is due to the growth of %s-%d\n", bm->spNAME[flux_sp], fluxnum);
					break;
				case death_id:
					fprintf(llogfp,"EpibenthicBox: biggest flux is due to the death of %s-%d\n", bm->spNAME[flux_sp], fluxnum);
					break;
				default:
					quit("No such flux_model defined - how did it get here in the EpibenthicBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");

		  	/* Check diagnostic terms */
   			if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt >= bm->checkstart))
				Call_Diagnostics(bm,EPIFAUNA,llogfp,0);

			/* List all figures */
			fprintf(llogfp, "EpibenthicBox\n");
			PrintFlux(bm, EPIFAUNA, VERTinfo, noqnan_n_fail, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

			Textfile_Dump(bm, llogfp);
			quit("Error of flux balance in Epibenthic box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n",
				bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
		}
	}

	if ( (verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)) || (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)){
		/* Print out each flux */
        fprintf(llogfp, "debug Epibenthic_Box\n");
		PrintFlux(bm, EPIFAUNA, VERTinfo, noqnanverbose, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

		fprintf(llogfp,"Flux results box: %d, layer: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);


         fprintf(llogfp, "Prey eaten values at end of epibenthic column box \n");

        printEatDiagnostics(bm, llogfp, 0, EPIFAUNA, 1);
	}

	if(!(_finite( bm->atEcologyModule->tracerFlux[NH3_i] )) || !(_finite( bm->atEcologyModule->sedFlux[NH3_i] )) || !(_finite( bm->atEcologyModule->sedFlux[FunctGroupArray[BBguild_id].totNTracers[0]] ))){
		/* Check diagnostic terms */
   		Call_Diagnostics(bm,EPIFAUNA,llogfp,1);

		/* Print out each flux */
		PrintFlux(bm, EPIFAUNA, VERTinfo, qnancheck, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

		Textfile_Dump(bm, llogfp);
		quit("Got an QNAN result box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n",
				bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
	}
	/* Free up the arrays used in this function */
	d_free2d(dead);
	d_free1d(initialSedBiomass);
	d_free1d(initialEpiBiomass);

}
