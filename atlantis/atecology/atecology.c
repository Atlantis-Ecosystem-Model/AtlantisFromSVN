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

 25/9/2005 Added bm->atEcologyModule->DebugFluxInfo so can track fluxes of a specific group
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

 03/10/2008 Bec Gorton
 Removed the  bm->INVERT_PREYeaten and bm->INVERT_PREYeatenGlobal arrays. These values
 have been moved into the funct group structure.

 03/11/2008 Bec Gorton
 Removed the dead arrays from WaterColumnBox and EpibenthicBox. These dead values
 are now stored in the processProps structure. This has also removed the need to store
 the global dead values.

 02-02-2009 Beth Fulton
 Got rid of the use of wc_id, sed_id and epi_id - these have been replaced with WC,
 SED and EPIFAUNA. Also change the variable called small to small_num.


 04-03-2009 Bec Gorton
 Added the following variables to the atEcologyModule:

 int pelagicBactIndex;
 int sedBactIndex;
 int LabDetIndex;
 int CarrionIndex;

 these are used to replace the direct references to the DR, DL and PB groups. these indices
 are set in setEcologyFunctionPointers.

 Created process functions for each of these groups.

 23-03-2009 Bec Gorton
 Rewrote the ReminNet calculations. Removed many of the local variables from the
 SedimentBox code.

 10-06-2009 Bec Gorton
 Added the SEAGRASS invertebrate type.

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
#include "atecology.h"
#include "atbiolUtil.h"
#include "atNutrient.h"

void updateVertebrateTracers(MSEBoxModel *bm, FILE *llogfp, int processType) {

	int guild, cohort;
	/**
	 Vertebrates - if in lowest watercolumn layer than this will all actually happen
	 in EpibenthicBox()
	 **/

	if (processType == EPIFAUNA || (processType == WC && (bm->current_layer
			!= 0 || waterboundary))) {

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == TRUE) {
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					bm->atEcologyModule->DebugFluxInfo[guild][WC][gain_id]
							= FunctGroupArray[guild].processProps[cohort].grow[RN_id]
									+ FunctGroupArray[guild].processProps[cohort].grow[SN_id];
					bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id]
							= FunctGroupArray[guild].processProps[cohort].dead
									+ bm->VERT_PREYeaten[guild][cohort];

					if (!(_finite(
							FunctGroupArray[guild].processProps[cohort].grow[RN_id]))
							|| !(_finite(
									FunctGroupArray[guild].processProps[cohort].grow[SN_id]))
							|| !(_finite(
									FunctGroupArray[guild].processProps[cohort].dead))
							|| !(_finite(bm->VERT_PREYeaten[guild][cohort]))) {
						quit(
								"day: %e box-%d-%d %s-%d has growSN: %e, growRN: %e dead: %e, eaten: %e\n",
								bm->dayt,
								bm->current_box,
								bm->current_layer,
								bm->spNAME[guild],
								cohort,
								FunctGroupArray[guild].processProps[cohort].grow[SN_id],
								FunctGroupArray[guild].processProps[cohort].grow[RN_id],
								FunctGroupArray[guild].processProps[cohort].dead,
								bm->VERT_PREYeaten[guild][cohort]);
					}

					/* Set the TracerFlux values */
					bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].structNTracers[cohort]]
							= FunctGroupArray[guild].processProps[cohort].grow[SN_id];
					bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].resNTracers[cohort]]
							= FunctGroupArray[guild].processProps[cohort].grow[RN_id];

					if (processType == WC) {
						bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].NumsTracers[cohort]]
								= -(FunctGroupArray[guild].processProps[cohort].dead
										+ bm->VERT_PREYeaten[guild][cohort]);

					} else {
						bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].NumsTracers[cohort]]
								+= -(FunctGroupArray[guild].processProps[cohort].dead
										+ bm->VERT_PREYeaten[guild][cohort]);
					}

				}
			}
		}

		if (bm->debug && ((bm->debug > debug_biom) && (bm->which_check
				< bm->K_num_tot_sp) && (bm->current_box == bm->checkbox
				|| bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))) {
			/* Check that we are interested in a vertebrate group */
			if(FunctGroupArray[bm->which_check].isVertebrate == TRUE){
				fprintf(llogfp, "day: %e, box: %d, layer %d, ", bm->dayt,
						bm->current_box, bm->current_layer);
				for (guild = 0; guild < bm->K_num_cohorts; guild++) {
					fprintf(
							llogfp,
							"%s %s grow-SN%d %e growRN%d %e dead-%d %e eaten-%d %e\n",
							((processType == WC) ? "wc" : "epi"),
							bm->spNAME[bm->which_check],
							guild,
							FunctGroupArray[bm->which_check].processProps[guild].grow[SN_id],
							guild,
							FunctGroupArray[bm->which_check].processProps[guild].grow[RN_id],
							guild,
							FunctGroupArray[bm->which_check].processProps[guild].dead,
							guild, bm->VERT_PREYeaten[bm->which_check][guild]);
				}
			}
		}
	} else {

		/* If in bottom of water column update eaten only as rest will occur in EpibenthicBox() when this function is called.*/
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == TRUE) {
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					bm->atEcologyModule->DebugFluxInfo[guild][processType][loss_id]
							= FunctGroupArray[guild].processProps[cohort].dead
									+ bm->VERT_PREYeaten[guild][cohort];

					/* Set the TracerFlux values */
					bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].NumsTracers[cohort]]
							= -(FunctGroupArray[guild].processProps[cohort].dead
									+ bm->VERT_PREYeaten[guild][cohort]);

				}
			}
		}

		if (bm->debug && ((bm->debug > debug_biom) && (bm->which_check
				< bm->K_num_tot_sp) && FunctGroupArray[bm->which_check].isVertebrate == TRUE && (bm->current_box == bm->checkbox
				|| bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))) {
			fprintf(llogfp, "day: %e, box: %d, layer %d, ", bm->dayt,
					bm->current_box, bm->current_layer);
			for (guild = 0; guild < bm->K_num_cohorts; guild++) {
				fprintf(
						llogfp,
						"%s dead-%d %e eaten-%d %e\n",
						bm->spNAME[bm->which_check],
						guild,
						FunctGroupArray[bm->which_check].processProps[guild].dead,
						guild, bm->VERT_PREYeaten[bm->which_check][guild]);
			}
		}
	}

	/**
	 Vertebrate biomasses
	 **/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[0]]
					= TotVERT[guild];
		}
	}
}
/*
 * \brief Reconcile global consumption, and detritus and nutrient flows for adaptive timestep
 */
void ReconcileGlobalValues(MSEBoxModel *bm, int processType) {
	int guild, hab, kij;

	if (it_count != 1) {
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isPrey == TRUE) {
				for (hab = wc_id; hab <= epi_id; hab++) {
					FunctGroupArray[guild].processProps[0].preyEaten[hab]
							+= FunctGroupArray[guild].processProps[0].preyEatenGlobal[processType][hab];
				}
			}
		}
		for (guild = 0; guild < K_num_global_nonliving; guild++) {
			for (kij = 0; kij < epi_id; kij++) {
				bm->NutsProd[kij][guild]
						+= bm->NutsProdGlobal[processType][kij][guild];
				bm->NutsLost[kij][guild]
						+= bm->NutsLostGlobal[processType][kij][guild];
				bm->DetritusProd[kij][guild]
						+= bm->DetritusProdGlobal[processType][kij][guild];
				bm->DetritusLost[kij][guild]
						+= bm->DetritusLostGlobal[processType][kij][guild];
			}
		}
	}
}

/**
 * \brief Function to check that the current values in PreyINFo are finite.
 * If any values are not finite a warning message is printed to the given log file.
 *
 */
void checkPreyIsFinite(MSEBoxModel *bm, FILE *llogfp, int habitat_type) {
	int hab, guild;

	for (hab = 0; hab <= epi_id; hab++) {
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (!(_finite(PREYinfo[guild][hab]))) {
				fprintf(llogfp, "%e box%d-%d %s is %e in PREYinfo\n", bm->dayt,
						bm->current_box, bm->current_layer, bm->spNAME[guild],
						PREYinfo[guild][hab]);
			}
		}
	}
	/* Check that the fish available and catch avail values are finite */
	if (!(_finite(PREYinfo[availfish_id][wc_id]))) {
		fprintf(llogfp, "%e box%d-%d availfish_id is %e in PREYinfo\n",
				bm->dayt, bm->current_box, bm->current_layer,
				PREYinfo[availfish_id][wc_id]);
	}
	if (!(_finite(PREYinfo[availcatch_id][wc_id]))) {
		fprintf(llogfp, "%e box%d-%d availcatch_id is %e in PREYinfo\n",
				bm->dayt, bm->current_box, bm->current_layer,
				PREYinfo[availcatch_id][wc_id]);
	}

	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart
			&& bm->dayt < bm->checkstop) {
		printEatDiagnostics(bm, llogfp, 0, habitat_type, 0);
		printEatDiagnostics(bm, llogfp, 0, habitat_type, 1);
	}

}
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
void initialiseEcologyArrays(MSEBoxModel *bm, HABITAT_TYPES habitat_type,
		int it_count) {

	int guild, kij, k;
	int hab;
	//int flag_sp, active_sp, do_level;

	if (habitat_type == wc_id || habitat_type == epi_id) {
		/* Set amount grown, dead or eaten to zero */
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if(FunctGroupArray[guild].isVertebrate == TRUE){
				for (kij = 0; kij < bm->K_num_cohorts; kij++) {
					FunctGroupArray[guild].processProps[kij].dead = 0.0;
					/* Initalise consumption, catch, detritus and nutrient flow arrays */
					bm->VERT_PREYeaten[guild][kij] = 0.0;
				}
			}
		}
	}

	if (bm->which_check < not_tracking_flux) {
		bm->atEcologyModule->DebugFluxInfo[bm->which_check][habitat_type][gain_id]
				= 0;
		bm->atEcologyModule->DebugFluxInfo[bm->which_check][habitat_type][loss_id]
				= 0;
	}

	if (habitat_type == wc_id) {
		/* Initialise diagnostic tracer */
		if (it_count == 1) {
			bm->atEcologyModule->localTracer[DiagNGain_i] = 0;
			bm->atEcologyModule->localTracer[DiagNLoss_i] = 0;
			bm->atEcologyModule->localTracer[DiagNFlux_i] = 0;
		}

		/* Set amount grown, dead or eaten to zero */
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if(FunctGroupArray[guild].isVertebrate == TRUE){
				for (kij = 0; kij < bm->K_num_cohorts; kij++) {
					FunctGroupArray[guild].processProps[kij].GrazeLive = 0;
					for (k = 0; k < 2; k++)
						FunctGroupArray[guild].processProps[kij].grow[k] = 0.0;
					/* Initalise consumption, catch, detritus and nutrient flow arrays */
					for (k = 0; k < bm->K_num_fisheries; k++) {
						bm->FCcaughttemp[guild][k][kij] = 0.0;
					}
				}
			}
		}
	}
	if (habitat_type == sed_id) {
		if (it_count == 1) {
			bm->atEcologyModule->localSed[DiagNGain_i] = 0;
			bm->atEcologyModule->localSed[DiagNLoss_i] = 0;
			bm->atEcologyModule->localSed[DiagNFlux_i] = 0;
		}
	}

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		for (hab = 0; hab <= epi_id; hab++) {
			FunctGroupArray[guild].processProps[0].preyEaten[hab] = 0.0;
			/* Set the global value to zero on the first iteration in this time step */
			if (it_count == 1)
				FunctGroupArray[guild].processProps[0].preyEatenGlobal[habitat_type][hab]
						= 0.0;
		}
		PREYinfo[guild][wc_id] = 0.0;
		PREYinfo[guild][sed_id] = 0.0;
		PREYinfo[guild][epi_id] = 0.0;

	}

	if (it_count == 1) {
		RecycledNHglobal = 0;
		for (guild = 0; guild < K_num_global_nonliving; guild++) {
			for (kij = 0; kij < epi_id; kij++) {
				bm->NutsProdGlobal[habitat_type][kij][guild] = 0.0;
				bm->NutsLostGlobal[habitat_type][kij][guild] = 0.0;
				bm->DetritusProdGlobal[habitat_type][kij][guild] = 0.0;
				bm->DetritusLostGlobal[habitat_type][kij][guild] = 0.0;
			}
		}
	}

	for (guild = 0; guild < K_num_global_nonliving; guild++) {
		for (kij = 0; kij < epi_id; kij++) {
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
void WaterColumnBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz,
		FPTYPE dtsz, FILE *llogfp) {

	/** Define local variables and data **/

	/* Define biomass names */
	FPTYPE DON = 0, NH = 0, NO = 0, O2 = 0, IRR = 0, Si = 0, DSi = 0, Fe, DR =
			0, DL = 0, DC = 0;

	/* Define nutrient and primary producer names */
	FPTYPE totalBiomass = 0, grazeEaten = 0;

	/* Define fish activity names */
	FPTYPE Vmortality = 0, ProdDCchrt = 0;

	/* Define detritus names */
	//FPTYPE /*DONremin = 0, */DLscale = 0, DRscale = 0, DCscale = 0;

	/* Define ecolofical indicators */
	FPTYPE PDratio = 0, FVFPratio = 0, DivHere = 0, PDdenom = 0, PDnum = 0,
			FVFPnum = 0, FVFPdenom = 0;

	/* Define pool = 0, flux and flag names */
	FPTYPE wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFishing = 0;

	int guild = 0, guildcat = 0, cohort = 0, kij = 0, active_sp = 0, flag_sp =
			0, nf = 0, present_here = 0, spdem = 0, spplank = 0, spfish = 0,
			fished_chrt = 0, flagimposecatch = 0;

	int max_flux_id = -1;
	int flux_model_id = -1;
	int flux_sp = -1;
	int fluxnum = -1;
	int fgIndex;
	int habitat_type = WC;
	int hab;
	int index;

	FPTYPE *initialBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);

	int i;

	bm->atEcologyModule->PB_DL = 0.0;
	bm->atEcologyModule->PB_DR = 0.0;
	bm->atEcologyModule->BB_DL = 0.0;
	bm->atEcologyModule->BB_DR = 0.0;


	bm->atEcologyModule->DLscale = 0.0;
	bm->atEcologyModule->DRscale = 0.0;
	bm->atEcologyModule->DCscale = 0.0;

	if (verbose > 1)
		fprintf(llogfp,
				"Water column processes running now (it_count = %d), t = %e\n",
				it_count, bm->dayt);

	/* Initialise the arrays */
	initialiseEcologyArrays(bm, WC, it_count);

	/*******************************************************************************
	 Get initial values for fish vectors
	 */
	setInitalVertVectors(bm, llogfp);

	if (bm->debug && ((bm->debug > debug_biom) && (bm->current_box
			== bm->checkbox || bm->checkbox > bm->nbox) && (bm->which_check
			< bm->K_num_tot_sp) && FunctGroupArray[bm->which_check].isVertebrate == TRUE && (bm->dayt > bm->checkstart))) {
		fprintf(llogfp, "day: %e, box: %d, wclayer %d, ", bm->dayt,
				bm->current_box, bm->current_layer);
		for (guild = 0; guild < bm->K_num_cohorts; guild++) {
			fprintf(llogfp, "vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n",
					guild, VERTinfo[bm->which_check][guild][SN_id], guild,
					VERTinfo[bm->which_check][guild][RN_id], guild,
					VERTinfo[bm->which_check][guild][DEN_id]);
		}
	}

	/**
	 Transfer tracer values from array argument to local variables
	 (see Table above):
	 **/
	for (i = 0; i < bm->ntracer; i++)
		initialBiomass[i] = bm->atEcologyModule->localTracer[i];

	DC
			= bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->CarrionIndex].totNTracers[0]];
	DL
			= bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	DR
			= bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];

	DON = bm->atEcologyModule->localTracer[DON_i];
	NH = bm->atEcologyModule->localTracer[NH3_i];
	NO = bm->atEcologyModule->localTracer[NO3_i];
	O2 = bm->atEcologyModule->localTracer[Oxygen_i];
	IRR = bm->atEcologyModule->localTracer[Light_i];
	Si = bm->atEcologyModule->localTracer[Si_i];
	DSi = bm->atEcologyModule->localTracer[Det_Si_i];
	Fe = bm->atEcologyModule->localTracer[MicroNut_i];

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			InitInvertProperties(bm, guild);
		}
	}

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE
				&& FunctGroupArray[guild].habitat_type == WC
				&& (FunctGroupArray[guild].invert_type == PHYTOBEN
						|| FunctGroupArray[guild].invert_type == SEAGRASS
						|| FunctGroupArray[guild].invert_type
								== MICROPHTYBENTHOS
						|| FunctGroupArray[guild].invert_type == LG_PHY
						|| FunctGroupArray[guild].invert_type == DINOFLAG
						|| FunctGroupArray[guild].invert_type == SM_PHY)) {
			if (FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID > 0)
				FunctGroupArray[guild].invertProps->SP_IRR
						= bm->atEcologyModule->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
			else
				FunctGroupArray[guild].invertProps->SP_IRR = 0;

		}
	}

	/**
	 Construct PREYinfo vector (for use in Eat()

	 The PreyInfo array stores the biomass of each prey group.
	 **/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isPrey == TRUE) {
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
				PREYinfo[guild][wc_id] = 0.0;

				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					PREYinfo[guild][wc_id]
							+= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]]
									* FunctGroupArray[guild].habitatCoeffs[wc_id];
				}
			} else {
				if ((FunctGroupArray[guild].invert_type != LAB_DET
						&& FunctGroupArray[guild].invert_type != REF_DET)) {
					PREYinfo[guild][wc_id]
							= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[0]]
									* FunctGroupArray[guild].habitatCoeffs[wc_id];

				}
			}
		}
	}

	/* Check that they prey values are finite */
	checkPreyIsFinite(bm, llogfp, habitat_type);

	/***
	 Determine detritus availability scaling
	 ***/
	bm->atEcologyModule->DLscale = min(1,k_refDL/(DL+small_num));
	bm->atEcologyModule->DRscale = min(1,k_refDR/(DR+small_num));
	bm->atEcologyModule->DCscale = 1.0;

	PREYinfo[bm->atEcologyModule->RefDetIndex][wc_id] = DR * bm->atEcologyModule->DRscale;
	PREYinfo[bm->atEcologyModule->LabDetIndex][wc_id] = DL * bm->atEcologyModule->DLscale;

	/********************** FISHERIES PROCESSES ********************************/
	/***
	 Fishing and induced incidental mortality on fish, invertebrates and benthic primary producers.
	 This is done first so that animals can steal from the catch (if appropriate).
	 ***/

	if (bm->flag_fisheries_on && (it_count == 1)) {
		/**
		 Pelagic invertebrate fisheries and bycatch (other invertebrates are dealt with in
		 EpibenthicBox().
		 **/
		for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
			if (FunctGroupArray[fgIndex].isVertebrate == FALSE) {
				if (FunctGroupArray[fgIndex].isImpacted == TRUE
						&& FunctGroupArray[fgIndex].habitat_type == WC) {

					switch (FunctGroupArray[fgIndex].groupType) {
					case AGE_STRUCTURED:
						/* Do Nothing - handled below */

						break;
					case AGE_STRUCTURED_BIOMASS:
						if ((int) FunctGroupArray[fgIndex].speciesParams[flag_id]
								== TRUE) {
							for (cohort = 0; cohort
									< FunctGroupArray[fgIndex].numCohorts; cohort++) {
								updateCatch(
										bm,
										llogfp,
										fgIndex,
										cohort,
										maxdeep,
										totaldeep,
										nz,
										initialBiomass[FunctGroupArray[fgIndex].totNTracers[cohort]],
										1.0, 1.0);
							}
						}
						break;
					case BIOMASS:
						/* ZG and ZL */
						updateCatch(
								bm,
								llogfp,
								fgIndex,
								0,
								maxdeep,
								totaldeep,
								nz,
								initialBiomass[FunctGroupArray[fgIndex].totNTracers[0]],
								1.0, 1.0);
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

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == TRUE) {

				flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
				flagimposecatch
						= (int) (FunctGroupArray[guild].speciesParams[flagimpose_id]);
				if (flag_sp) {
					for (cohort = FunctGroupArray[guild].numCohorts - 1; cohort
							>= 0; cohort--) {
						if (flagimposecatch || ((VERTinfo[guild][cohort][SN_id]
								> bm->min_pool)
								&& (VERTinfo[guild][cohort][DEN_id]
										> bm->min_dens))) {

							Fishing_And_Bycatch(bm, llogfp, guild, cohort,
									VERTinfo[guild][cohort][SN_id],
									VERTinfo[guild][cohort][RN_id],
									VERTinfo[guild][cohort][DEN_id],
									bm->FishingResults, &Vmortality,
									&ProdDCchrt, maxdeep, totaldeep, nz);

							for (nf = 0; nf < bm->K_num_fisheries; nf++) {
								if (nf != recfish_id) {
									guildcat = bm->SPtoCATid[guild];

									bm->Catch[bm->current_box][guildcat][nf][bm->current_layer]
											+= bm->FishingResults[nf][Catch_result_id];

									bm->FCcaughttemp[guild][nf][cohort]
											+= bm->FishingResults[nf][CatchAtAge_result_id];
									bm->SizeCatch[guild][cohort][nf][bm->current_box]
											+= bm->FishingResults[nf][CatchAtAge_result_id];
									bm->SizeDiscard[guild][cohort][nf][bm->current_box]
											+= bm->FishingResults[nf][DiscardsAtAge_result_id];
								} else {
									bm->RecCatch[bm->current_box][guild]
											+= bm->FishingResults[nf][Catch_result_id];
								}

								bm->Discards[bm->current_box][guild][nf]
										+= bm->FishingResults[nf][Discards_result_id];
								bm->FCdiscard[guild][cohort]
										+= bm->FishingResults[nf][DiscardsAtAge_result_id];

								FunctGroupArray[guild].processProps[cohort].dead
										= Vmortality;
								bm->DetritusProd[WC][DCdet_id] += ProdDCchrt;
							}
						}
					}
				}
			}
		}
	}

	/********************** ECOLOGICAL INDICATORS *******************************/

	if (it_count == 1) {
		PDratio = 0;
		FVFPratio = 0;
		DivHere = 0;
		PDdenom = 0;
		PDnum = 0;
		FVFPnum = 0;
		FVFPdenom = 0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == TRUE) {

				present_here = 0;
				flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
				spdem
						= (int) (FunctGroupArray[guild].speciesParams[flagdem_id]);
				spplank
						= (int) (FunctGroupArray[guild].speciesParams[flagplankfish_id]);
				spfish
						= (int) (FunctGroupArray[guild].speciesParams[isfish_id]);

				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					if (flag_sp && (VERTinfo[guild][cohort][SN_id]
							> bm->min_pool) && (VERTinfo[guild][cohort][DEN_id]
							> bm->min_dens)) {
						/* Pelagic / Demersal Biomass ratio */
						if (spdem) {
							/* Demersal fish */
							PDdenom += (VERTinfo[guild][cohort][SN_id]
									+ VERTinfo[guild][cohort][RN_id])
									* (VERTinfo[guild][cohort][DEN_id]);
						} else {
							/* Pelagic fish */
							PDnum += (VERTinfo[guild][cohort][SN_id]
									+ VERTinfo[guild][cohort][RN_id])
									* (VERTinfo[guild][cohort][DEN_id]);

							/* Piscivore / Planktivore ratio */
							if (spplank) {
								/* Planktivorous fish biomass */
								FVFPnum += (VERTinfo[guild][cohort][SN_id]
										+ VERTinfo[guild][cohort][RN_id])
										* (VERTinfo[guild][cohort][DEN_id]);
							} else if (spfish) {
								/* Piscivorous fish biomass */
								FVFPdenom += (VERTinfo[guild][cohort][SN_id]
										+ VERTinfo[guild][cohort][RN_id])
										* (VERTinfo[guild][cohort][DEN_id]);
							}
						}

						present_here = 1;

					}
				}
				DivHere += present_here;
			}
		}

		PDratio = PDnum / (PDdenom + small_num);

		FVFPratio = FVFPnum / (FVFPdenom + small_num);

		/* Local diversity proxy */
		for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
			if (FunctGroupArray[fgIndex].isVertebrate == FALSE) {
				if (FunctGroupArray[fgIndex].habitat_type == WC
						&& FunctGroupArray[fgIndex].invert_type != LAB_DET
						&& FunctGroupArray[fgIndex].invert_type != REF_DET
						&& FunctGroupArray[fgIndex].invert_type != CARRION) {
					if (FunctGroupArray[fgIndex].groupType
							== AGE_STRUCTURED_BIOMASS) {
						for (cohort = 0; cohort
								< FunctGroupArray[fgIndex].numCohorts; cohort++) {
							if ((int) FunctGroupArray[fgIndex].speciesParams[flag_id]
									== TRUE
									&& initialBiomass[FunctGroupArray[fgIndex].totNTracers[cohort]]
											> bm->min_pool)
								DivHere++;
						}
					} else {
						if ((int) FunctGroupArray[fgIndex].speciesParams[flag_id]
								== TRUE
								&& initialBiomass[FunctGroupArray[fgIndex].totNTracers[0]]
										> bm->min_pool)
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
	calculatePelagicBactScale(bm);

	/**
	 Phytoplankton growth:
	 The specific growth rate mu is the product of a maximum growth rate, mum, a
	 light-limitation factor hI, and a nutrient limitation factor, hN. The
	 formulation is identical for large and small phytoplankton, and suspended
	 microphytobenthos, but the parameters vary.
	 **/
	bm->atEcologyModule->DIN = NO + NH;

	if (!bm->atEcologyModule->DIN) {
		bm->atEcologyModule->DIN = bm->min_pool;
		fprintf(
				llogfp,
				"Time: %e, box: %d, layer: %d had to reset DIN in watercolumn to minpool as was = 0\n",
				bm->dayt, bm->current_box, bm->current_layer);
		warn(
				"Time: %e, box: %d, layer: %d had to reset DIN in watercolumn to minpool as was = 0\n",
				bm->dayt, bm->current_box, bm->current_layer);
	}

	/**
	 Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
	 NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.

	 Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
	 the sediment
	 **/

	for (index = 0; index < bm->K_num_tot_sp; index++) {
		guild = wcOrder[index];
		if (guild != -1) {
			flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
			active_sp = (int) (FunctGroupArray[guild].speciesParams[active_id]);

			if (flag_sp && (FunctGroupArray[guild].isOncePerDt == FALSE
					|| (it_count == 1 && FunctGroupArray[guild].isOncePerDt
							== TRUE))) {
				switch (FunctGroupArray[guild].groupType) {

				case BIOMASS:
					if (FunctGroupArray[guild].habitatCoeffs[WC] > 0
							&& (FunctGroupArray[guild].invert_type == PHYTOBEN
									|| FunctGroupArray[guild].invert_type
											== SEAGRASS
									|| FunctGroupArray[guild].invert_type
											== MICROPHTYBENTHOS
									|| FunctGroupArray[guild].invert_type
											== LG_PHY
									|| FunctGroupArray[guild].invert_type
											== DINOFLAG
									|| FunctGroupArray[guild].invert_type
											== LG_ZOO
									|| FunctGroupArray[guild].invert_type
											== SM_ZOO
									|| FunctGroupArray[guild].invert_type
											== SM_PHY
									|| FunctGroupArray[guild].invert_type
											== PL_BACT
									|| FunctGroupArray[guild].invert_type
											== LAB_DET
									|| FunctGroupArray[guild].invert_type
											== REF_DET
									|| FunctGroupArray[guild].invert_type
											== CARRION)) {

						FunctGroupArray[guild].biologicalProcessFunction(bm,
								llogfp, WC, guild, 0);
					}

					break;
				case AGE_STRUCTURED_BIOMASS:
					if (active_sp
							&& ((bm->current_layer != 0) || waterboundary)) {

						bm->atEcologyModule->DebugInfo[guild][habitat_type][DiagnostNH_id]
								= 0;
						bm->atEcologyModule->DebugInfo[guild][habitat_type][DiagnostDL_id]
								= 0;
						bm->atEcologyModule->DebugInfo[guild][habitat_type][DiagnostDR_id]
								= 0;
						bm->atEcologyModule->DebugInfo[guild][habitat_type][DiagnostNHsed_id]
								= 0;
						bm->atEcologyModule->DebugInfo[guild][habitat_type][DiagnostDLsed_id]
								= 0;
						bm->atEcologyModule->DebugInfo[guild][habitat_type][DiagnostDRsed_id]
								= 0;

						for (cohort = 0; cohort
								< FunctGroupArray[guild].numCohorts; cohort++)
							FunctGroupArray[guild].biologicalProcessFunction(
									bm, llogfp, WC, guild, cohort);
					}
					break;
				case AGE_STRUCTURED:

					/** Vertebrates

					 Note that for those groups that can be up in the water column or down in the demersal layer
					 they will get called here if in water column layers, but down in the EpibenthicBox() when in
					 the demersal layer.

					 Pelagic fish - planktivores are assumed to avoid anoxic waters, piscivores less so
					 (as may follow food down there).

					 All vertbrate activities now handled via Do_Vertebrate_Living() which loops over the
					 cohorts calling Vertebrate_Activities()
					 **/
					Do_Vertebrate_Living(bm, llogfp, guild, wc_id,
							bm->atEcologyModule->PB_DL,
							bm->atEcologyModule->PB_DR, 0.0, 0.0,
							bm->atEcologyModule->DLscale,
							bm->atEcologyModule->DRscale,
							bm->atEcologyModule->DCscale,
							0.0, 0.0, 0.0, TotVERT, PREYinfo,
							GRAZEinfo, VERTinfo);
					break;
				}
			}
		}
	}

	/**
	 DON breaks down at a fixed rate r_DON, so
	 **/
	bm->atEcologyModule->DONremin = r_DON * DON;

	/** Benthic returns needed for open lower boundary in offshore (deep water) boxes
	 would be needed if model runs were on scale of 1000 years otherwise too negligible
	 to worry about (on advice of John Parslow) **/

	/*******************************************************************************************
	 Reconcile global consumption, and detritus and nutrient flows for adaptive timestep
	 */
	ReconcileGlobalValues(bm, WC);

	/*******************************************************************************************
	 The equations for rate of change are therefore:
	 */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		switch (FunctGroupArray[guild].groupType) {
		case AGE_STRUCTURED:

			/* the rest of the vertebrate tracers are updated in updateVertebrateTracers()*/
			/* For bottom water column layer save this info in EpibenthicBox() */
			if (bm->current_layer) {
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {

					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].EatTracers[cohort]]
							+= FunctGroupArray[guild].processProps[cohort].GrazeLive;
					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrowthTracers[cohort]]
							+= FunctGroupArray[guild].processProps[cohort].grow[SN_id]
									+ FunctGroupArray[guild].processProps[cohort].grow[RN_id];

				}
			}
			break;
		case AGE_STRUCTURED_BIOMASS:
			/**
			 Age structured biomass groups - prawns and ceps
			 **/
			flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
			if (flag_sp == TRUE && it_count == 1) {
				/* Get the total biomss */
				totalBiomass = 0.0;
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					totalBiomass
							+= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
				}
				totalBiomass += small_num;

				/* Now divide the prey eaten values between the cohorts based on the initial biomass proportion */
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					grazeEaten
							= (FunctGroupArray[guild].processProps[0].preyEaten[habitat_type]
									* bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]])
									/ totalBiomass;

					bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]]
							= FunctGroupArray[guild].processProps[cohort].growth
									- FunctGroupArray[guild].processProps[cohort].mortality
									- FunctGroupArray[guild].processProps[cohort].dead
									- grazeEaten;

					bm->atEcologyModule->DebugFluxInfo[FunctGroupArray[guild].ageGroupGuilds[cohort]][WC][gain_id]
							= FunctGroupArray[guild].processProps[cohort].growth;
					bm->atEcologyModule->DebugFluxInfo[FunctGroupArray[guild].ageGroupGuilds[cohort]][WC][loss_id]
							= FunctGroupArray[guild].processProps[cohort].mortality
									+ FunctGroupArray[guild].processProps[cohort].dead
									+ grazeEaten;

					/* Save growth and grazing values */
					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
							+= FunctGroupArray[guild].processProps[cohort].growth;
					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]
							+= FunctGroupArray[guild].processProps[cohort].grazing;
				}
			}
			break;
		case BIOMASS:
			/*
			 * tracerFlux = growth - lysis - mortality - dead - preyEaten - lysis
			 *
			 */
			if (FunctGroupArray[guild].habitatCoeffs[WC] > 0) {

				if (FunctGroupArray[guild].isOncePerDt == FALSE || (it_count
						== 1 && FunctGroupArray[guild].isOncePerDt == TRUE)) {
					FPTYPE dead = 0.0;

					/* Get the dead due to fishing - If this is a finer scale group - use the global values else use the values that were calculated in this time step. */
					if (FunctGroupArray[guild].isOncePerDt == FALSE)
						dead
								= FunctGroupArray[guild].processProps[0].deadGlobal;
					else
						dead = FunctGroupArray[guild].processProps[0].dead;

					bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
							= FunctGroupArray[guild].processProps[0].growth
									- FunctGroupArray[guild].processProps[0].lysis
									- FunctGroupArray[guild].processProps[0].mortality
									- dead
									- FunctGroupArray[guild].processProps[0].preyEaten[habitat_type];

					bm->atEcologyModule->DebugFluxInfo[guild][WC][gain_id]
							= FunctGroupArray[guild].processProps[0].growth;
					bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id]
							= FunctGroupArray[guild].processProps[0].mortality
									+ FunctGroupArray[guild].processProps[0].lysis
									- FunctGroupArray[guild].processProps[0].preyEaten[habitat_type];

					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
							+= FunctGroupArray[guild].processProps[0].growth;
					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]
							+= FunctGroupArray[guild].invertProps->uptakeDL
									+ FunctGroupArray[guild].invertProps->uptakeDR
									+ FunctGroupArray[guild].processProps[0].grazing
									+ FunctGroupArray[guild].invertProps->maxPhagotrophy;

					/* if this group has a second flux update that as well*/
					if (FunctGroupArray[guild].secondNutrientTracerIndex > 0) {
						bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].secondNutrientTracerIndex]
								= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
										* FunctGroupArray[guild].secondNutrient;
					}
				}
			}
			break;
		}
	}

	/**
	 Labile detritus in the water column
	 **/

	LabileDetritusROC(bm, llogfp, WC);

	/**
	 Refractory detritus in water column
	 **/

	RefractoryDetritusROC(bm, llogfp, WC);


	/**
	 *  Nutrients in the water column
	 *
	 **/
	for (index = 0; index < bm->K_num_physiochem; index++) {
		if (PhysioChemArray[index].ROCFunction != NULL) {
			PhysioChemArray[index].ROCFunction(bm, llogfp, WC, index);
		}
	}

	if (it_count == 1) {
		/**
		 Carcasses in the water column
		 **/
		CarrionROC(bm, llogfp, WC);
		/**

		 Vertebrates - if in lowest watercolumn layer than this will all actually happen
		 in EpibenthicBox()
		 **/
		updateVertebrateTracers(bm, llogfp, WC);

		/** Update overall catch at age distributions with those from the current
		 water column layer
		 **/
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == TRUE) {
				for (nf = 0; nf < bm->K_num_fisheries; nf++) {
					for (kij = 0; kij < FunctGroupArray[guild].numCohorts; kij++) {
						bm->FCcaught[guild][kij]
								+= bm->FCcaughttemp[guild][nf][kij];
					}
				}
			}
		}

		/*** Update total catch and discards ***/
		if (bm->flag_fisheries_on && (it_count == 1)) {
			for (guild = 0; guild < bm->K_num_impacted_sp; guild++) {
				bm->totdiscards[guild] = 0;
				for (nf = 0; nf < bm->K_num_fisheries; nf++) {
					bm->totdiscards[guild]
							+= bm->Discards[bm->current_box][guild][nf];
				}
			}
			for (guild = 0; guild < bm->K_num_fished_sp; guild++) {
				bm->totcatch[guild] = 0;
				for (nf = 0; nf < bm->K_num_fisheries; nf++) {
					bm->totcatch[guild]
							+= bm->Catch[bm->current_box][guild][nf][bm->current_layer];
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
			bm->atEcologyModule->localFish[CEP_Catch_FC1_i]
					+= bm->Catch[bm->current_box][CEPcat_id][CEPmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Catch_FC2_i]
					+= bm->Catch[bm->current_box][CEPcat_id][CEPjig_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Catch_FC13_i]
					+= bm->Catch[bm->current_box][CEPcat_id][CEPtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Catch_FC10_i]
					+= bm->Catch[bm->current_box][PWNcat_id][PWNtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Catch_FC25_i]
					+= bm->Catch[bm->current_box][PWNcat_id][PWNmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Catch_FC26_i]
					+= bm->Catch[bm->current_box][PWNcat_id][PWNptrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Catch_FC28_i]
					+= bm->Catch[bm->current_box][ZLcat_id][ZLmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC3_i]
					+= bm->Catch[bm->current_box][FPLcat_id][FPLmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC9_i]
					+= bm->Catch[bm->current_box][FPLcat_id][FPLpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FPLcat_id][FPLmidwc4_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Catch_FC27_i]
					+= bm->Catch[bm->current_box][FPLcat_id][FPLtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC3_i]
					+= bm->Catch[bm->current_box][FPScat_id][FPSmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC9_i]
					+= bm->Catch[bm->current_box][FPScat_id][FPSpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FPScat_id][FPSmidwc4_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Catch_FC27_i]
					+= bm->Catch[bm->current_box][FPScat_id][FPStrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC3_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC9_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOtrawl4_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC18_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOdseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOpseine2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC27_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FPOcat_id][FPOnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC5_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC11_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC19_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDtrap2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FDDcat_id][FDDnet2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC1_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC5_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDStrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDStrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDStrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSmidwc2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC18_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSdseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC19_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDStrap3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSline3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FDScat_id][FDSnet2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBtrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC18_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBdseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FDBcat_id][FDBnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC5_i]
					+= bm->Catch[bm->current_box][FDCcat_id][FDCnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC11_i]
					+= bm->Catch[bm->current_box][FDCcat_id][FDCtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDCcat_id][FDCtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Catch_FC19_i]
					+= bm->Catch[bm->current_box][FDCcat_id][FDCtrawl4_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDOcat_id][FDOtrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FDOcat_id][FDOtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC3_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC9_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEmidwc2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC27_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEtrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FDEcat_id][FDEnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC5_i]
					+= bm->Catch[bm->current_box][FDFcat_id][FDFnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDFcat_id][FDFtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC19_i]
					+= bm->Catch[bm->current_box][FDFcat_id][FDFline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FDFcat_id][FDFline3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC1_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC6_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC10_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC11_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPtrap2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPtrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPmidwc2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC20_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC26_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPptrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPtrap3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FDPcat_id][FDPline2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC1_i]
					+= bm->Catch[bm->current_box][FMMcat_id][FMMmidwc2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FMMcat_id][FMMtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FMMcat_id][FMMtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FMMcat_id][FMMmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FMMcat_id][FMMtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC11_i]
					+= bm->Catch[bm->current_box][FMNcat_id][FMNtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FMNcat_id][FMNtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FMNcat_id][FMNtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FMNcat_id][FMNline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC3_i]
					+= bm->Catch[bm->current_box][FBPcat_id][FBPmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC9_i]
					+= bm->Catch[bm->current_box][FBPcat_id][FBPpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FBPcat_id][FBPmidwc4_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Catch_FC27_i]
					+= bm->Catch[bm->current_box][FBPcat_id][FBPtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC6_i]
					+= bm->Catch[bm->current_box][FVOcat_id][FVOnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC7_i]
					+= bm->Catch[bm->current_box][FVOcat_id][FVOpline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC8_i]
					+= bm->Catch[bm->current_box][FVOcat_id][FVOpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC12_i]
					+= bm->Catch[bm->current_box][FVOcat_id][FVOtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FVOcat_id][FVOtrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FVOcat_id][FVOnet3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDtrawl4_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC17_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC19_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC20_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDdline2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FVDcat_id][FVDtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FVVcat_id][FVVtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC15_i]
					+= bm->Catch[bm->current_box][FVVcat_id][FVVtrawl2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FVVcat_id][FVVtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC19_i]
					+= bm->Catch[bm->current_box][FVVcat_id][FVVdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Catch_FC20_i]
					+= bm->Catch[bm->current_box][FVVcat_id][FVVdline2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FVScat_id][FVStrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC16_i]
					+= bm->Catch[bm->current_box][FVScat_id][FVStrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC20_i]
					+= bm->Catch[bm->current_box][FVScat_id][FVSdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FVScat_id][FVSpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Catch_FC30_i]
					+= bm->Catch[bm->current_box][FVScat_id][FVSdline2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC3_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBmidwc_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC8_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBseine2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC9_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBseine3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC14_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC20_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC27_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBtrawl6_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC29_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Catch_FC31_i]
					+= bm->Catch[bm->current_box][FVBcat_id][FVBnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC7_i]
					+= bm->Catch[bm->current_box][FVTcat_id][FVTpline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC8_i]
					+= bm->Catch[bm->current_box][FVTcat_id][FVTpseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC12_i]
					+= bm->Catch[bm->current_box][FVTcat_id][FVTtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Catch_FC23_i]
					+= bm->Catch[bm->current_box][FVTcat_id][FVTpseine2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Catch_FC24_i]
					+= bm->Catch[bm->current_box][PINcat_id][PINcull_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Catch_FC3_i]
					+= bm->Catch[bm->current_box][SPcat_id][SPmidwc2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Catch_FC9_i]
					+= bm->Catch[bm->current_box][SPcat_id][SPseine2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Catch_FC27_i]
					+= bm->Catch[bm->current_box][SPcat_id][SPtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC6_i]
					+= bm->Catch[bm->current_box][SHBcat_id][SHBnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC15_i]
					+= bm->Catch[bm->current_box][SHBcat_id][SHBtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC17_i]
					+= bm->Catch[bm->current_box][SHBcat_id][SHBmidwc2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Catch_FC21_i]
					+= bm->Catch[bm->current_box][SHBcat_id][SHBdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC6_i]
					+= bm->Catch[bm->current_box][SHDcat_id][SHDnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC7_i]
					+= bm->Catch[bm->current_box][SHDcat_id][SHDpline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC8_i]
					+= bm->Catch[bm->current_box][SHDcat_id][SHDseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Catch_FC21_i]
					+= bm->Catch[bm->current_box][SHDcat_id][SHDdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Catch_FC6_i]
					+= bm->Catch[bm->current_box][SHCcat_id][SHCnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Catch_FC21_i]
					+= bm->Catch[bm->current_box][SHCcat_id][SHCdline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Catch_FC30_i]
					+= bm->Catch[bm->current_box][SHCcat_id][SHCdline3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC5_i]
					+= bm->Catch[bm->current_box][SHPcat_id][SHPnet2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC7_i]
					+= bm->Catch[bm->current_box][SHPcat_id][SHPnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC19_i]
					+= bm->Catch[bm->current_box][SHPcat_id][SHPline2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC21_i]
					+= bm->Catch[bm->current_box][SHPcat_id][SHPline3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Catch_FC23_i]
					+= bm->Catch[bm->current_box][SHPcat_id][SHPseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC6_i]
					+= bm->Catch[bm->current_box][SHRcat_id][SHRnet_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC14_i]
					+= bm->Catch[bm->current_box][SHRcat_id][SHRtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC16_i]
					+= bm->Catch[bm->current_box][SHRcat_id][SHRtrawl3_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC21_i]
					+= bm->Catch[bm->current_box][SHRcat_id][SHRline_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC23_i]
					+= bm->Catch[bm->current_box][SHRcat_id][SHRseine_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Catch_FC31_i]
					+= bm->Catch[bm->current_box][SHRcat_id][SHRnet2_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Catch_FC14_i]
					+= bm->Catch[bm->current_box][SSKcat_id][SSKtrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Catch_FC24_i]
					+= bm->Catch[bm->current_box][WHBcat_id][WHBcull_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Catch_FC24_i]
					+= bm->Catch[bm->current_box][WHTcat_id][WHTcull_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;

			/* Store discards */
			bm->atEcologyModule->localFish[CEP_Discards_FC1_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC2_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC3_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC4_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC9_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC10_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC12_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC13_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC14_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC15_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC16_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC17_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC25_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC26_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC29_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[CEP_Discards_FC32_i]
					+= bm->Discards[bm->current_box][CEPguild_id][CEPmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC1_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC3_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC4_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC10_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC13_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC14_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC15_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC16_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC17_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC25_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC26_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC29_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PWN_Discards_FC32_i]
					+= bm->Discards[bm->current_box][PWNguild_id][PWNmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC1_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC2_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC9_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC12_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC14_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC15_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC16_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC17_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC26_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC29_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZG_Discards_FC32_i]
					+= bm->Discards[bm->current_box][ZGguild_id][ZGmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC1_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC2_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC3_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC4_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC9_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC14_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC15_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC16_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC17_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLmidwc5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC25_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC26_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC28_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC29_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[ZL_Discards_FC32_i]
					+= bm->Discards[bm->current_box][ZLguild_id][ZLmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC2_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC8_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLpseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC25_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPL_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FPL_id][FPLtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC2_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FPS_id][FPStrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FPS_id][FPStrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC25_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FPS_id][FPSptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPS_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FPS_id][FPStrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC2_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOpseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC25_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FPO_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FPO_id][FPOnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDD_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FDD_id][FDDnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC6_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSnet3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDS_id][FDStrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDS_Discards_FC32_i]
					+= bm->Discards[bm->current_box][FDS_id][FDSmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC25_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDB_Discards_FC32_i]
					+= bm->Discards[bm->current_box][FDB_id][FDBmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC4_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDC_Discards_FC32_i]
					+= bm->Discards[bm->current_box][FDC_id][FDCmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FDO_id][FDOnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDO_id][FDOtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDO_id][FDOtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDO_id][FDOptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDO_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDO_id][FDOtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC25_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDE_Discards_FC32_i]
					+= bm->Discards[bm->current_box][FDE_id][FDEmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC4_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC6_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDF_Discards_FC32_i]
					+= bm->Discards[bm->current_box][FDF_id][FDFmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDM_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FDM_id][FDMnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC6_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FDP_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FDP_id][FDPline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMM_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FMM_id][FMMtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC10_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FMN_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FMN_id][FMNline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPmidwc4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC25_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FBP_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FBP_id][FBPtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC6_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC7_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOpline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC8_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOpseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVO_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FVO_id][FVOnet3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDdline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVD_Discards_FC32_i]
					+= bm->Discards[bm->current_box][FVD_id][FVDmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVV_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FVV_id][FVVptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC6_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC11_i]
					+= bm->Discards[bm->current_box][FVS_id][FVStrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FVS_id][FVStrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FVS_id][FVStrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FVS_id][FVStrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC18_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FVS_id][FVStrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FVS_id][FVStrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC30_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVS_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FVS_id][FVSnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC1_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC2_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC4_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC8_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC9_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBseine3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC13_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC14_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC15_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC16_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC17_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC20_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC26_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVB_Discards_FC31_i]
					+= bm->Discards[bm->current_box][FVB_id][FVBnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC3_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC5_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC7_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTpline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC8_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC12_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC19_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC23_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTpseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC27_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[FVT_Discards_FC29_i]
					+= bm->Discards[bm->current_box][FVT_id][FVTtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC3_i]
					+= bm->Discards[bm->current_box][PIN_id][PINmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC5_i]
					+= bm->Discards[bm->current_box][PIN_id][PINnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC13_i]
					+= bm->Discards[bm->current_box][PIN_id][PINtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC14_i]
					+= bm->Discards[bm->current_box][PIN_id][PINtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC15_i]
					+= bm->Discards[bm->current_box][PIN_id][PINtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC24_i]
					+= bm->Discards[bm->current_box][PIN_id][PINcull_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC26_i]
					+= bm->Discards[bm->current_box][PIN_id][PINptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[PIN_Discards_FC27_i]
					+= bm->Discards[bm->current_box][PIN_id][PINtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC3_i]
					+= bm->Discards[bm->current_box][SB_id][SBmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SB_id][SBnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC7_i]
					+= bm->Discards[bm->current_box][SB_id][SBline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC8_i]
					+= bm->Discards[bm->current_box][SB_id][SBseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SB_id][SBtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC19_i]
					+= bm->Discards[bm->current_box][SB_id][SBline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC20_i]
					+= bm->Discards[bm->current_box][SB_id][SBline4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC21_i]
					+= bm->Discards[bm->current_box][SB_id][SBline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC23_i]
					+= bm->Discards[bm->current_box][SB_id][SBseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SB_id][SBtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SB_id][SBtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SB_Discards_FC30_i]
					+= bm->Discards[bm->current_box][SB_id][SBline5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC1_i]
					+= bm->Discards[bm->current_box][SP_id][SPmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC2_i]
					+= bm->Discards[bm->current_box][SP_id][SPjig_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC3_i]
					+= bm->Discards[bm->current_box][SP_id][SPmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SP_id][SPnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SP_id][SPnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC8_i]
					+= bm->Discards[bm->current_box][SP_id][SPseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC9_i]
					+= bm->Discards[bm->current_box][SP_id][SPseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SP_id][SPtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SP_id][SPtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC17_i]
					+= bm->Discards[bm->current_box][SP_id][SPmidwc3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC23_i]
					+= bm->Discards[bm->current_box][SP_id][SPseine3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SP_id][SPtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SP_id][SPtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SP_Discards_FC31_i]
					+= bm->Discards[bm->current_box][SP_id][SPnet3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC3_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC10_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC11_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC13_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC14_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC15_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC17_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC18_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBdseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC19_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC20_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBdline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC21_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC26_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHB_Discards_FC30_i]
					+= bm->Discards[bm->current_box][SHB_id][SHBdline4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC7_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDpline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC8_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC14_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC15_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDtrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC19_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC20_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDdline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC21_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC26_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHD_Discards_FC30_i]
					+= bm->Discards[bm->current_box][SHD_id][SHDdline4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC14_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC15_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC19_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC21_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHC_Discards_FC30_i]
					+= bm->Discards[bm->current_box][SHC_id][SHCdline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC3_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC7_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC19_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC21_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC23_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC26_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHP_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SHP_id][SHPtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC1_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRmidwc_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC14_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC15_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC17_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRmidwc2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC20_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC21_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC23_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC31_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SHR_Discards_FC32_i]
					+= bm->Discards[bm->current_box][SHR_id][SHRmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC5_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC6_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC10_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC11_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC13_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC14_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC15_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC18_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC19_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKdline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC20_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKdline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC23_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC26_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SSK_Discards_FC30_i]
					+= bm->Discards[bm->current_box][SSK_id][SSKdline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC5_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC6_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC7_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBline_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC10_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC14_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC19_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC24_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBcull_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC27_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHB_Discards_FC29_i]
					+= bm->Discards[bm->current_box][WHB_id][WHBtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC5_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC6_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC8_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTpseine2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC9_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTpseine_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC24_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTcull_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC26_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHT_Discards_FC29_i]
					+= bm->Discards[bm->current_box][WHT_id][WHTtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHS_Discards_FC5_i]
					+= bm->Discards[bm->current_box][WHS_id][WHSnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHS_Discards_FC6_i]
					+= bm->Discards[bm->current_box][WHS_id][WHSnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WHS_Discards_FC29_i]
					+= bm->Discards[bm->current_box][WHS_id][WHStrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC5_i]
					+= bm->Discards[bm->current_box][WDG_id][WDGnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC6_i]
					+= bm->Discards[bm->current_box][WDG_id][WDGnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC10_i]
					+= bm->Discards[bm->current_box][WDG_id][WDGtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[WDG_Discards_FC26_i]
					+= bm->Discards[bm->current_box][WDG_id][WDGptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC5_i]
					+= bm->Discards[bm->current_box][REP_id][REPnet_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC6_i]
					+= bm->Discards[bm->current_box][REP_id][REPnet2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC15_i]
					+= bm->Discards[bm->current_box][REP_id][REPtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC19_i]
					+= bm->Discards[bm->current_box][REP_id][REPline4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC20_i]
					+= bm->Discards[bm->current_box][REP_id][REPline3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC21_i]
					+= bm->Discards[bm->current_box][REP_id][REPline2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC26_i]
					+= bm->Discards[bm->current_box][REP_id][REPptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC29_i]
					+= bm->Discards[bm->current_box][REP_id][REPtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[REP_Discards_FC30_i]
					+= bm->Discards[bm->current_box][REP_id][REPline_id]
							* bm->X_CN * mg_2_tonne;

			/* Recreational Catches */
			bm->atEcologyModule->localFish[Tot_CEP_RecCatch_i]
					+= bm->RecCatch[bm->current_box][CEPguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PWN_RecCatch_i]
					+= bm->RecCatch[bm->current_box][PWNguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZG_RecCatch_i]
					+= bm->RecCatch[bm->current_box][ZGguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZL_RecCatch_i]
					+= bm->RecCatch[bm->current_box][ZLguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPL_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FPL_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPS_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FPS_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPO_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FPO_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVD_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FVD_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVV_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FVV_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVS_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FVS_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVB_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FVB_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVT_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FVT_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVO_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FVO_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMM_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FMM_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMN_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FMN_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FBP_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FBP_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDD_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDD_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDS_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDS_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDB_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDB_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDC_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDC_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDE_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDE_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDF_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDF_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDM_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDM_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDO_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDO_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDP_RecCatch_i]
					+= bm->RecCatch[bm->current_box][FDP_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHB_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SHB_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHD_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SHD_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHC_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SHC_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHP_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SHP_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHR_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SHR_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SSK_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SSK_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SB_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SB_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SP_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SP_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_REP_RecCatch_i]
					+= bm->RecCatch[bm->current_box][REP_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PIN_RecCatch_i]
					+= bm->RecCatch[bm->current_box][PIN_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WDG_RecCatch_i]
					+= bm->RecCatch[bm->current_box][WDG_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHB_RecCatch_i]
					+= bm->RecCatch[bm->current_box][WHB_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHT_RecCatch_i]
					+= bm->RecCatch[bm->current_box][WHT_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHS_RecCatch_i]
					+= bm->RecCatch[bm->current_box][WHS_id] * bm->X_CN
							* mg_2_tonne;

			/* Total Catches */
			bm->atEcologyModule->localFish[Tot_CEP_Catch_i]
					+= bm->totcatch[CEPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PWN_Catch_i]
					+= bm->totcatch[PWNcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZL_Catch_i]
					+= bm->totcatch[ZLcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPL_Catch_i]
					+= bm->totcatch[FPLcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPS_Catch_i]
					+= bm->totcatch[FPScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPO_Catch_i]
					+= bm->totcatch[FPOcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVD_Catch_i]
					+= bm->totcatch[FVDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVV_Catch_i]
					+= bm->totcatch[FVVcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVS_Catch_i]
					+= bm->totcatch[FVScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVB_Catch_i]
					+= bm->totcatch[FVBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVT_Catch_i]
					+= bm->totcatch[FVTcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVO_Catch_i]
					+= bm->totcatch[FVOcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMM_Catch_i]
					+= bm->totcatch[FMMcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMN_Catch_i]
					+= bm->totcatch[FMNcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FBP_Catch_i]
					+= bm->totcatch[FBPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDD_Catch_i]
					+= bm->totcatch[FDDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDS_Catch_i]
					+= bm->totcatch[FDScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDB_Catch_i]
					+= bm->totcatch[FDBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDC_Catch_i]
					+= bm->totcatch[FDCcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDE_Catch_i]
					+= bm->totcatch[FDEcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDF_Catch_i]
					+= bm->totcatch[FDFcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDM_Catch_i]
					+= bm->totcatch[FDMcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDO_Catch_i]
					+= bm->totcatch[FDOcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDP_Catch_i]
					+= bm->totcatch[FDPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHB_Catch_i]
					+= bm->totcatch[SHBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHD_Catch_i]
					+= bm->totcatch[SHDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHC_Catch_i]
					+= bm->totcatch[SHCcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHP_Catch_i]
					+= bm->totcatch[SHPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHR_Catch_i]
					+= bm->totcatch[SHRcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SSK_Catch_i]
					+= bm->totcatch[SSKcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SB_Catch_i]
					+= bm->totcatch[SBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SP_Catch_i]
					+= bm->totcatch[SPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_REP_Catch_i]
					+= bm->totcatch[REPcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PIN_Catch_i]
					+= bm->totcatch[PINcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WDG_Catch_i]
					+= bm->totcatch[WDGcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHB_Catch_i]
					+= bm->totcatch[WHBcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHT_Catch_i]
					+= bm->totcatch[WHTcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHS_Catch_i]
					+= bm->totcatch[WHScat_id] * bm->X_CN * mg_2_tonne;

			/* Total Discards */
			bm->atEcologyModule->localFish[Tot_CEP_Discards_i]
					+= bm->totdiscards[CEPguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PWN_Discards_i]
					+= bm->totdiscards[PWNguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZG_Discards_i]
					+= bm->totdiscards[ZGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_ZL_Discards_i]
					+= bm->totdiscards[ZLguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPL_Discards_i]
					+= bm->totdiscards[FPL_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPS_Discards_i]
					+= bm->totdiscards[FPS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FPO_Discards_i]
					+= bm->totdiscards[FPO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVD_Discards_i]
					+= bm->totdiscards[FVD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVV_Discards_i]
					+= bm->totdiscards[FVV_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVS_Discards_i]
					+= bm->totdiscards[FVS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVB_Discards_i]
					+= bm->totdiscards[FVB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVT_Discards_i]
					+= bm->totdiscards[FVT_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FVO_Discards_i]
					+= bm->totdiscards[FVO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMM_Discards_i]
					+= bm->totdiscards[FMM_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FMN_Discards_i]
					+= bm->totdiscards[FMN_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FBP_Discards_i]
					+= bm->totdiscards[FBP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDD_Discards_i]
					+= bm->totdiscards[FDD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDS_Discards_i]
					+= bm->totdiscards[FDS_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDB_Discards_i]
					+= bm->totdiscards[FDB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDC_Discards_i]
					+= bm->totdiscards[FDC_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDE_Discards_i]
					+= bm->totdiscards[FDE_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDF_Discards_i]
					+= bm->totdiscards[FDF_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDM_Discards_i]
					+= bm->totdiscards[FDM_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDO_Discards_i]
					+= bm->totdiscards[FDO_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_FDP_Discards_i]
					+= bm->totdiscards[FDP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHB_Discards_i]
					+= bm->totdiscards[SHB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHD_Discards_i]
					+= bm->totdiscards[SHD_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHC_Discards_i]
					+= bm->totdiscards[SHC_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHP_Discards_i]
					+= bm->totdiscards[SHP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SHR_Discards_i]
					+= bm->totdiscards[SHR_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SSK_Discards_i]
					+= bm->totdiscards[SSK_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SB_Discards_i]
					+= bm->totdiscards[SB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SP_Discards_i]
					+= bm->totdiscards[SP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_REP_Discards_i]
					+= bm->totdiscards[REP_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_PIN_Discards_i]
					+= bm->totdiscards[PIN_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WDG_Discards_i]
					+= bm->totdiscards[WDG_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHB_Discards_i]
					+= bm->totdiscards[WHB_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHT_Discards_i]
					+= bm->totdiscards[WHT_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_WHS_Discards_i]
					+= bm->totdiscards[WHS_id] * bm->X_CN * mg_2_tonne;

			/* Total Effort - already per day so no need to scale by timestep size */
			bm->atEcologyModule->localFish[Tot_Effort_FC1_i]
					+= bm->Effort[bm->current_box][midwcCEP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC2_i]
					+= bm->Effort[bm->current_box][jigCEP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC3_i]
					+= bm->Effort[bm->current_box][midwcFP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC4_i]
					+= bm->Effort[bm->current_box][dredgeBFS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC5_i]
					+= bm->Effort[bm->current_box][netFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC6_i]
					+= bm->Effort[bm->current_box][netSH_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC7_i]
					+= bm->Effort[bm->current_box][plineFVO_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC8_i]
					+= bm->Effort[bm->current_box][pseineFVO_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC9_i]
					+= bm->Effort[bm->current_box][pseineFP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC10_i]
					+= bm->Effort[bm->current_box][trapBMS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC11_i]
					+= bm->Effort[bm->current_box][trapFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC12_i]
					+= bm->Effort[bm->current_box][dtrawlBMS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC13_i]
					+= bm->Effort[bm->current_box][dtrawlCEP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC14_i]
					+= bm->Effort[bm->current_box][dtrawlFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC15_i]
					+= bm->Effort[bm->current_box][dtrawlFDB_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC16_i]
					+= bm->Effort[bm->current_box][dtrawlFDO_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC17_i]
					+= bm->Effort[bm->current_box][midwcFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC18_i]
					+= bm->Effort[bm->current_box][dseineFDB_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC19_i]
					+= bm->Effort[bm->current_box][dlineFD_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC20_i]
					+= bm->Effort[bm->current_box][dlineFVS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC21_i]
					+= bm->Effort[bm->current_box][dlineSH_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC22_i]
					+= bm->Effort[bm->current_box][diveBG_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC23_i]
					+= bm->Effort[bm->current_box][pseineFVS_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC24_i]
					+= bm->Effort[bm->current_box][cullPIN_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC25_i]
					+= bm->Effort[bm->current_box][midwcPWN_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC26_i]
					+= bm->Effort[bm->current_box][ptrawlPWN_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC27_i]
					+= bm->Effort[bm->current_box][dtrawlFBP_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC28_i]
					+= bm->Effort[bm->current_box][midwcZL_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC29_i]
					+= bm->Effort[bm->current_box][trapFDE_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC30_i]
					+= bm->Effort[bm->current_box][dlineFDE_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC31_i]
					+= bm->Effort[bm->current_box][netFDE_id];
			bm->atEcologyModule->localFish[Tot_Effort_FC32_i]
					+= bm->Effort[bm->current_box][mowMA_id];
			bm->atEcologyModule->localFish[Tot_Effort_Recfish_i]
					+= bm->Effort[bm->current_box][recfish_id];

			/**
			 Size/age distributions for catch, discards (and bycatch)
			 **/
			for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
				if (FunctGroupArray[fgIndex].isVertebrate) {
					for (cohort = 0; cohort
							< FunctGroupArray[fgIndex].numCohorts; cohort++) {
						bm->atEcologyModule->localFish[FunctGroupArray[fgIndex].CatchTracers[cohort]]
								+= bm->FCcaught[fgIndex][cohort] * bm->dt;
						bm->atEcologyModule->localFish[FunctGroupArray[fgIndex].DiscardTracers[cohort]]
								+= bm->FCdiscard[fgIndex][cohort] * bm->dt;
					}
				}
			}
		}

		/**
		 Diagnostic variables and ecological indicators
		 **/
		if (bm->current_layer == (bm->boxes[bm->current_box].nz - 1)) {
			/* If top layer just set global average for this box to the value for this layer */
			bm->atEcologyModule->localDiag[PelDem_ratio_i] = PDratio;
			bm->atEcologyModule->localDiag[PiscPlank_ratio_i] = FVFPratio;
			bm->atEcologyModule->localDiag[DivCount_i] = DivHere;
		} else {
			/* Else increment the global average values */
			bm->atEcologyModule->localDiag[PelDem_ratio_i] = PDratio
					/ bm->boxes[bm->current_box].nz;
			bm->atEcologyModule->localDiag[PiscPlank_ratio_i] = FVFPratio
					/ bm->boxes[bm->current_box].nz;
			bm->atEcologyModule->localDiag[PelDem_ratio_i] = PDratio
					/ bm->boxes[bm->current_box].nz;
			if (DivHere > bm->atEcologyModule->localDiag[DivCount_i])
				bm->atEcologyModule->localDiag[DivCount_i] = DivHere;
		}
	}

	//TODO: Rewrite to allow for age structured biomass groups.
	/* Update mortality estimates - Start with vertebrates */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			/* For use in pseudo F estimate */
			fished_chrt
					= (int) (FunctGroupArray[guild].speciesParams[Age95pcntV_id]);
			if (fished_chrt < (bm->K_num_cohorts / 2))
				fished_chrt = (bm->K_num_cohorts / 2);
			bm->calcFnum[guild][current_id]
					+= FunctGroupArray[guild].processProps[fished_chrt].dead
							- bm->VERT_PREYeaten[guild][fished_chrt];

			/* For use in pseudo M estimate */
			bm->calcMnum[guild][current_id]
					+= bm->VERT_PREYeaten[guild][fished_chrt];
		}else{
			fished_chrt = 0;
			bm->calcFnum[guild][current_id]
					+= FunctGroupArray[guild].processProps[0].dead;

			/* For use in pseudo M estimate */
			for (hab = wc_id; hab <= epi_id; hab++) {
				bm->calcMnum[guild][current_id]
						+= FunctGroupArray[guild].processProps[0].preyEaten[hab];
			}
			bm->calcMnum[guild][current_id]
					+= FunctGroupArray[guild].processProps[fished_chrt].mortality;

		}
	}

	/* Temperature */
	bm->atEcologyModule->localTracer[Temp_i] = H2Otemp;

	/*Update the nutrient tracers Chl_a, Recyc_N and MPB_PProd*/
	bm->atEcologyModule->localTracer[Chl_a_i] = 0.0;
	bm->atEcologyModule->diagFlux[Recyc_N_i] += RecycledNHglobal
			+ bm->atEcologyModule->DONremin;

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			/* Chl_a  */
			bm->atEcologyModule->localTracer[Chl_a_i]
					+= FunctGroupArray[guild].invertProps->chl;

			/* Recyc_N */
			/* only add the smaller groups - the rest are added to the global value */
			if (FunctGroupArray[guild].isOncePerDt == FALSE)
				bm->atEcologyModule->diagFlux[Recyc_N_i]
						+= FunctGroupArray[guild].processProps[0].releaseNH;
			bm->atEcologyModule->diagFlux[Recyc_N_i]
					+= FunctGroupArray[guild].invertProps->remin;
		}
	}
	bm->atEcologyModule->localTracer[Chl_a_i]
			= bm->atEcologyModule->localTracer[Chl_a_i] / X_CHLN;

	/* MPB_PProd */
	bm->atEcologyModule->diagFlux[Don_Prod_i]
			+= FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->solDON
					+ FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->solDON
					- bm->atEcologyModule->DONremin
					+ FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->prodnDON;

	bm->atEcologyModule->tracerFlux[Nitrification_i]
			= FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->nitrif;

	/* check diagnostics */
	if (bm->which_check < not_tracking_flux) {

		if (it_count == 1) {
			bm->atEcologyModule->localTracer[DiagNGain_i]
					= bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
							* dtsz;
			bm->atEcologyModule->localTracer[DiagNLoss_i]
					= bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id]
							* dtsz;
			bm->atEcologyModule->localTracer[DiagNFlux_i]
					= (bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
							- bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
							* dtsz;

		} else {
			bm->atEcologyModule->localTracer[DiagNGain_i]
					+= bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
							* dtsz;
			bm->atEcologyModule->localTracer[DiagNLoss_i]
					+= bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id]
							* dtsz;
			bm->atEcologyModule->localTracer[DiagNFlux_i]
					+= (bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
							- bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
							* dtsz;
		}
	}

	if ((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt
			>= bm->checkstart) && ((bm->checkbox > bm->nbox)
			|| (bm->current_box == bm->checkbox))))
		Call_Diagnostics(bm, wc_id, llogfp, 0);

	if (bm->checkbiom && ((bm->checkbox > bm->nbox) || (bm->current_box
			== bm->checkbox)) && (bm->dayt >= bm->checkstart)) {
		fprintf(llogfp, "Watercolumnbox\n");
		TotalAbundance(bm, bm->dt, 1, llogfp);
	}

	/* test flux balance */
	wcFlux = 0;
	wcFlux1 = 0;
	wcFlux2 = 0;
	wcFlux3 = 0;
	wcFishing = 0; /* Amount removed from the system by fishing */
	if (bm->ecotest > 1) {

		wcFlux1 = bm->atEcologyModule->tracerFlux[NH3_i]
				+ bm->atEcologyModule->tracerFlux[NO3_i]
				+ bm->atEcologyModule->tracerFlux[DON_i];

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].habitatCoeffs[WC] > 0) {
				switch (FunctGroupArray[guild].groupType) {
				case AGE_STRUCTURED_BIOMASS:
					if (it_count == 1) {
						for (cohort = 0; cohort
								< FunctGroupArray[guild].numCohorts; cohort++)
							wcFlux3
									+= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]];

					}
					break;
				case BIOMASS:
					if (FunctGroupArray[guild].invert_type == LG_ZOO) {
						if (it_count == 1) {
							wcFlux3
									+= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]];
						}
					} else {
						wcFlux1
								+= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]];
					}
					break;
				case AGE_STRUCTURED:
					if (it_count == 1) {
						for (cohort = 0; cohort
								< FunctGroupArray[guild].numCohorts; cohort++)
							wcFlux2
									+= (FunctGroupArray[guild].processProps[cohort].grow[SN_id]
											+ FunctGroupArray[guild].processProps[cohort].grow[RN_id])
											* VERTinfo[guild][cohort][DEN_id]
											/ bm->cell_vol
											+ (FunctGroupArray[guild].processProps[cohort].dead
													+ bm->VERT_PREYeaten[guild][cohort])
													* (VERTinfo[guild][cohort][SN_id]
															+ VERTinfo[guild][cohort][RN_id])
													/ bm->cell_vol;
					}
					break;

				}
			}

			if (FunctGroupArray[guild].isFished == TRUE) {
				/* Skip over those done in EpibenthicBox() */
				/* select the vertebrate, age structured groups and large zooplankton */
				if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS
						|| FunctGroupArray[guild].groupType == AGE_STRUCTURED
						|| FunctGroupArray[guild].invert_type == LG_ZOO) {

					guildcat = bm->SPtoCATid[guild];
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						if (nf != recfish_id) {
							wcFishing
									+= bm->Catch[bm->current_box][guildcat][nf][bm->current_layer]
											/ (bm->cell_vol * bm->dt
													+ small_num);
						} else {
							wcFishing += bm->RecCatch[bm->current_box][guild]
									/ (bm->cell_vol * bm->dt + small_num);
						}
					}
				}
			}
		}

		if (it_count == 1) {
			wcFlux2global = wcFlux2;
			wcFlux3global = wcFlux3;
			wcFishingGlobal = wcFishing;
		} else {
			wcFlux2 = wcFlux2global;
			wcFlux3 = wcFlux3global;
			wcFishing = wcFishingGlobal;
		}

		wcFlux = wcFlux1 + wcFlux2 + wcFlux3 - wcFishing;

		if (fabs(wcFlux) > Flux_tol) {
			/* Figure out the culprit */

			MaxFluxCheck(bm, VERTinfo, WC, &flux_sp, &max_flux_id,
					&flux_model_id, &fluxnum, llogfp);

			if (flux_model_id > 0) {
				switch (flux_model_id) {
				case wc_id:
					fprintf(
							llogfp,
							"WaterColumnBox: biggest watercolumn flux was wcFlux[%s] = %e\n",
							bm->spNAME[flux_sp],
							bm->atEcologyModule->tracerFlux[max_flux_id]);
					break;
				case sed_id:
				case epi_id:
					fprintf(llogfp,
							"WaterColumnBox: Can't give details of imbalance as flux location mis-set\n");
					break;
				case growth_id:
					fprintf(
							llogfp,
							"WaterColumnBox: biggest flux is due to the growth of %s-%d\n",
							bm->spNAME[flux_sp], fluxnum);
					break;
				case death_id:
					fprintf(
							llogfp,
							"WaterColumnBox: biggest flux is due to the death of %s-%d\n",
							bm->spNAME[flux_sp], fluxnum);
					break;
				default:
					quit(
							"No such flux_model defined - how did it get here in the EpibenthicBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,
						"Can't give details of imbalance as flux location mis-set\n");

			/* Check diagnostic terms */
			if ((bm->checkNH || bm->checkDL || bm->checkDR)
					&& ((bm->current_box == bm->checkbox) || (bm->dayt
							>= bm->checkstart)))
				Call_Diagnostics(bm, epi_id, llogfp, 0);

			/* List all figures */
			fprintf(llogfp, "WaterColumnBox\n");

			PrintFlux(bm, WC, VERTinfo, noqnan_n_fail, wcFlux, wcFlux1,
					wcFlux2, wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);

			printf(
					"\nbox: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e)\n",
					bm->current_box, bm->current_layer, bm->dayt, wcFlux,
					wcFlux1, wcFlux2, wcFlux3);

			Textfile_Dump(bm, llogfp);
			quit(
					"Error on flux balance in water column cell on day: %e, in box: %d, layer: %d, wcFlux: %e\n",
					bm->dayt, bm->current_box, bm->current_layer, wcFlux);

		}

		if (((verbose && (bm->current_box == bm->checkbox) && (bm->dayt
				>= bm->checkstart)) || (bm->debug == debug_prey_biology_process
				&& bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop))) {
			/* List all figures */

			fprintf(
					llogfp,
					"debug WaterColumnBox, bm->current_box = %d, currentLayer = %d, it_count = %d\n",
					bm->current_box, bm->current_layer, it_count);
			PrintFlux(bm, WC, VERTinfo, noqnanverbose, wcFlux, wcFlux1,
					wcFlux2, wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);

			if (bm->debug == debug_prey_biology_process && bm->dayt
					>= bm->checkstart && bm->dayt < bm->checkstop) {
				fprintf(llogfp,
						"Prey eaten values at end of water column box \n");
				printEatDiagnostics(bm, llogfp, 0, wc_id, 1);
			}
		}
	}

	if (!(_finite(bm->atEcologyModule->tracerFlux[NH3_i]))) {
		/* Check diagnostic terms */
		Call_Diagnostics(bm, wc_id, llogfp, 1);

		/* List all figures */
		//PrintFlux(bm, wc_id, bm->atEcologyModule->tracerFlux, 0, 0, qnancheck, wcFlux, wcFlux1, wcFlux2, wcFlux3,
		//       0, 0, 0, wcFlux, wcFishing, llogfp);

		PrintFlux(bm, WC, VERTinfo, noqnan_n_fail, wcFlux, wcFlux1, wcFlux2,
				wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);

		Textfile_Dump(bm, llogfp);
		quit("Got an QNAN result box: %d, layer: %d on day: %e wcFlux: %e\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux);

	}

	/* Free up the arrays used in this function */
	free1d(initialBiomass);
	//quit("");

	return;
}

/*****SEDIMENT MODULE.******************************************************************//**

 \brief This module calculates rate of change of tracers due to biogeochemical
 processes in sediments.

 This routine is the ecological model for sediment cells only.



 ****************************************************************************************/
void SedimentBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz,
		FPTYPE dtsz, FILE *llogfp) {

	/** Define local variables and data **/
	int cohort;
	/* Define biomass names */
	FPTYPE DON = 0, NH = 0, NO = 0, O2 = 0, IRR = 0, Si = 0, DSi = 0, Fe = 0;

	/* Define nutrient and primary producer names */
	FPTYPE DIN = 0;

	/* Define detritus names */
	//FPTYPE   DONremin = 0;

	/* Define nitrification-denitrification names */
	FPTYPE /*Remin = 0, */ReminNet = 0, /*Nitrification = 0, */
			Nitrific_eff = 0, Denitrific_eff = 0;
	//Denitrification = 0;

	/* Define pool = 0, flux and flag names */
	FPTYPE smFlux = 0;

	FPTYPE flux_correct = 0, DivHere = 0;

	int guild = 0, flag_sp = 0, fished_chrt = 0, index = 0;

	int max_flux_id = -1;
	int flux_model_id = -1;
	int flux_sp = -1;
	int fluxnum = -1;
	int habitat_type = sed_id;
	int i;
	FPTYPE *initialBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);

	bm->atEcologyModule->sDLscale = 1.0;
	bm->atEcologyModule->sDRscale = 1.0;
	bm->atEcologyModule->sDCscale = 1.0;


	/* Initialise diagnostic tracer */
	initialiseEcologyArrays(bm, sed_id, it_count);

	if (verbose > 1)
		fprintf(
				llogfp,
				"Sediment processes running now (it_count = %d), box = %d, layer = %d, t = %e\n",
				it_count, bm->current_box, bm->current_layer, bm->dayt);

	/**
	 Begin by transferring tracer values from array argument to local variables
	 (see Table above):
	 **/

	for (i = 0; i < bm->ntracer; i++)
		initialBiomass[i] = bm->atEcologyModule->localSed[i];

	DON = bm->atEcologyModule->localSed[DON_i];
	NH = bm->atEcologyModule->localSed[NH3_i];
	NO = bm->atEcologyModule->localSed[NO3_i];
	O2 = bm->atEcologyModule->localSed[Oxygen_i];
	IRR = bm->atEcologyModule->localSed[Light_i];
	Si = bm->atEcologyModule->localSed[Si_i];
	DSi = bm->atEcologyModule->localSed[Det_Si_i];
	Fe = bm->atEcologyModule->localSed[MicroNut_i];

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE
				&& FunctGroupArray[guild].habitat_type == SED
				&& (FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
						|| FunctGroupArray[guild].invert_type == LG_PHY
						|| FunctGroupArray[guild].invert_type == DINOFLAG
						|| FunctGroupArray[guild].invert_type == SM_PHY)) {
			if (FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID > 0)
				FunctGroupArray[guild].invertProps->SP_IRR
						= bm->atEcologyModule->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
			else
				FunctGroupArray[guild].invertProps->SP_IRR = 1.0;
		}
	}
	/**
	 Construct PREYinfo vector (for use in Eat()
	 **/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isPrey == TRUE) {
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
				PREYinfo[guild][sed_id] = 0.0;
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					PREYinfo[guild][sed_id]
							+= bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[cohort]]
									* FunctGroupArray[guild].habitatCoeffs[sed_id];
				}
			} else {
				PREYinfo[guild][sed_id]
						= bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[0]]
								* FunctGroupArray[guild].habitatCoeffs[sed_id];
			}
		}
	}

	/* Check that the prey values are finite */
	checkPreyIsFinite(bm, llogfp, habitat_type);

	/***
	 Note: no detritus availability scaling as all detritvores here are specialised for it,
	 not supplementing omnivorous diet
	 ***/

	/****************************** ECOLOGICAL INDICATORS *******************************/
	if (it_count == 1) {
		DivHere = 0;

		/* Local diversity proxy */
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].habitat_type == SED && strlen(
					FunctGroupArray[guild].name) > 0) {
				if (FunctGroupArray[guild].speciesParams[flag_id]
						&& (initialBiomass[FunctGroupArray[guild].totNTracers[0]]
								> bm->min_pool))
					DivHere++;
			}

		}
	}

	/**
	 * Initial the invertebrate variables.
	 */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE)
			InitInvertProperties(bm, guild);
	}

	/****************************** ECOLOGICAL PROCESSES *********************************/
	/**
	 DIN
	 **/
	DIN = NO + NH;

	if (!DIN) {
		DIN = bm->min_pool;
		fprintf(
				llogfp,
				"Time: %e, box: %d, layer: %d had to reset DIN in sediment to minpool as was = 0\n",
				bm->dayt, bm->current_box, bm->current_layer);
		warn(
				"Time: %e, box: %d, layer: %d had to reset DIN in sediment to minpool as was = 0\n",
				bm->dayt, bm->current_box, bm->current_layer);
	}

	/*
	 * Calculate the sediment bacteria partitioning.
	 */
	calculateSedBactScale(bm, SED);

	/* now call the process function for each group in the sediment */
	for (index = 0; index < bm->K_num_tot_sp; index++) {
		guild = sedOrder[index];
		if (guild != -1) {
			flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);

			if (flag_sp && (FunctGroupArray[guild].isOncePerDt == FALSE
					|| (it_count == 1 && FunctGroupArray[guild].isOncePerDt
							== TRUE))) {
				switch (FunctGroupArray[guild].groupType) {

				case BIOMASS:
					if (FunctGroupArray[guild].habitatCoeffs[SED] > 0) {
						FunctGroupArray[guild].biologicalProcessFunction(bm,
								llogfp, SED, guild, 0);
					}

					break;
				case AGE_STRUCTURED_BIOMASS:
					/* do nothing */
					break;
				case AGE_STRUCTURED:
					/* do nothing */
					break;
				}
			}
		}
	}

	if (it_count == 1) {

		/**
		 Bioturbation and Bioiirigation effects of feeding
		 **/
		Turbatn_contribs = 0.0;
		Irrig_contribs = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == FALSE) {
				Turbatn_contribs
						+= FunctGroupArray[guild].speciesParams[KTUR_id]
								* FunctGroupArray[guild].processProps[0].grazing;

				if (FunctGroupArray[guild].invert_type == LG_INF
						|| FunctGroupArray[guild].invert_type == SM_INF)
					Irrig_contribs
							+= FunctGroupArray[guild].speciesParams[KIRR_id]
									* FunctGroupArray[guild].processProps[0].grazing;
			}
		}
		if (bm->debug == debug_prey_biology_process && bm->dayt
				>= bm->checkstart && bm->dayt < bm->checkstop) {
			fprintf(llogfp, "Turbatn_contribs = %.20e\n", Turbatn_contribs);
		}

	}

	/**
	 DON breaks down at a fixed rate r_DON. All other fluxes are calculated per
	 unit volume of sediment, but DON breakdown is calculated per unit pore water
	 volume. This is corrected by multiplying by sediment porosity:
	 **/
	bm->atEcologyModule->DONremin = r_DON * DON * sporosity;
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
	bm->atEcologyModule->Remin
			= FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->remin
					+ bm->atEcologyModule->DONremin
					+ FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->remin;

	//    TODO: CHECK WHY BC IS IGNORED?
	/* Plan for this is to create a flag on setup to check to see if a group eats detritus
	 * If so then include this group in the following calculations
	 *
	 * - the only problem with this - BC does result in releaseNH - i would have
	 * thought it should be included if its not 0.
	 * - Check with beth about this again.
	 *
	 * So the only groups include here are infauna that eat detritus?
	 */
	ReminNet = bm->atEcologyModule->Remin;
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			if (FunctGroupArray[guild].isDetritusEater == TRUE && (FunctGroupArray[guild].invert_type == SM_INF
					|| FunctGroupArray[guild].invert_type == LG_INF))
				ReminNet += (FunctGroupArray[guild].processProps[0].releaseNH * Fben_den);
			else if(FunctGroupArray[guild].invert_type == SED_BACT)
				ReminNet += FunctGroupArray[guild].processProps[0].releaseNH;
			ReminNet -= FunctGroupArray[guild].invertProps->uptakeNH;
		}
	}

	//printf("ReminNet = %.20e\n",ReminNet);
	//quit("");

	//    ReminNet = max((
	//      		Remin
	//      		+ Fben_den * FunctGroupArray[BDguild_id].processProps[0].releaseNH
	//      		- FunctGroupArray[MBguild_id].invertProps->uptakeNH
	//      		+ FunctGroupArray[BBguild_id].processProps[0].releaseNH
	//      		+ Fben_den * FunctGroupArray[BOguild_id].processProps[0].releaseNH)
	//      		, 0.0);


	ReminNet = max(ReminNet, 0.0 );

	Nitrific_eff = Dmax * max ( (1.0 - ReminNet * smLayerThick / R_0), 0);

	/** Nitrification = Remin * Nitrific_eff;     **/
	bm->atEcologyModule->Nitrification = ReminNet * Nitrific_eff;

	Denitrific_eff = min (ReminNet * smLayerThick/ R_D, 1.0);

	bm->atEcologyModule->Denitrification = bm->atEcologyModule->Nitrification
			* Denitrific_eff;

	ReminNet = bm->atEcologyModule->Remin;
	/* Calculate the remaining */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)
			ReminNet += -FunctGroupArray[guild].processProps[0].growth;
	}

	/* Diagnostic information storage */
	bm->atEcologyModule->DebugInfo[bm->atEcologyModule->RefDetIndex][sed_id][DiagnostNHsed_id]
			= bm->atEcologyModule->Remin - bm->atEcologyModule->Nitrification;

	/*******************************************************************************************
	 Reconcile global consumption for adaptive timestep
	 */
	ReconcileGlobalValues(bm, SED);

	/**********************************************************************************
	 The equations for rate of change of tracers are:

	 */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		switch (FunctGroupArray[guild].groupType) {
		case AGE_STRUCTURED:
			/* Do nothing here */
			break;
		case AGE_STRUCTURED_BIOMASS:
			/* Do nothing here */
			break;
		case BIOMASS:
			/*
			 * tracerFlux = growth - lysis - mortality - dead - preyEaten - lysis
			 *
			 */
			if (FunctGroupArray[guild].habitatCoeffs[SED] > 0) {
				if (FunctGroupArray[guild].diagTol < 2 || (it_count == 1
						&& FunctGroupArray[guild].diagTol == 2)) {
					bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
							= FunctGroupArray[guild].processProps[0].growth
									- FunctGroupArray[guild].processProps[0].lysis
									- FunctGroupArray[guild].processProps[0].mortality
									- FunctGroupArray[guild].processProps[0].dead
									- FunctGroupArray[guild].processProps[0].preyEaten[habitat_type];

					/* If we are damping the biomass of this group then do so */
					if (FunctGroupArray[guild].speciesParams[flux_thresh_id]
							> 0) {
						/* If the biomass value is above the threshhold then limit */
						if (bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
								> FunctGroupArray[guild].speciesParams[flux_thresh_id]) {
							bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
									= bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
											* FunctGroupArray[guild].speciesParams[flux_damp_id];
						}
					}

					bm->atEcologyModule->DebugFluxInfo[guild][habitat_type][gain_id]
							= FunctGroupArray[guild].processProps[0].growth;
					bm->atEcologyModule->DebugFluxInfo[guild][habitat_type][loss_id]
							= FunctGroupArray[guild].processProps[0].mortality
									+ FunctGroupArray[guild].processProps[0].preyEaten[habitat_type];

					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
							+= FunctGroupArray[guild].processProps[0].growth;
					bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]
							+= FunctGroupArray[guild].invertProps->uptakeDL
									+ FunctGroupArray[guild].invertProps->uptakeDR
									+ FunctGroupArray[guild].processProps[0].grazing
									+ FunctGroupArray[guild].invertProps->maxPhagotrophy;

					if (FunctGroupArray[guild].secondNutrientTracerIndex > 0) {
						bm->atEcologyModule->sedFlux[FunctGroupArray[guild].secondNutrientTracerIndex]
								= bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
										* FunctGroupArray[guild].secondNutrient;
					}
				}
			}
			break;
		}
	}

	/**
	 Labile detritus in sediment
	 **/
	LabileDetritusROC(bm, llogfp, SED);

	/**
	 Carrion in sediment
	 **/
	if (it_count == 1) {
		CarrionROC(bm, llogfp, SED);
	}
	/**
	 Refractory detritus in sediment
	 **/
	RefractoryDetritusROC(bm, llogfp, SED);
	/**
	 *  Nutrients in the water column
	 *
	 **/
	for (index = 0; index < bm->K_num_physiochem; index++) {
		if (PhysioChemArray[index].ROCFunction != NULL) {
			PhysioChemArray[index].ROCFunction(bm, llogfp, SED, index);
		}
	}

	/**
	 Correct dissolved tracer fluxes for pore water volume:
	 **/
	bm->atEcologyModule->sedFlux[NH3_i] = bm->atEcologyModule->sedFlux[NH3_i]
			/ sporosity;
	bm->atEcologyModule->sedFlux[NO3_i] = bm->atEcologyModule->sedFlux[NO3_i]
			/ sporosity;
	bm->atEcologyModule->sedFlux[DON_i] = bm->atEcologyModule->sedFlux[DON_i]
			/ sporosity;
	bm->atEcologyModule->sedFlux[Oxygen_i]
			= bm->atEcologyModule->sedFlux[Oxygen_i] / sporosity;
	bm->atEcologyModule->sedFlux[Si_i] = bm->atEcologyModule->sedFlux[Si_i]
			/ sporosity;

	/**
	 Temperature
	 **/
	bm->atEcologyModule->localSed[Temp_i] = H2Otemp;

	/**
	 Diagnostic variables and ecological indicators
	 **/
	bm->atEcologyModule->localSed[Chl_a_i] = 0.0;
	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].isVertebrate == FALSE)
			bm->atEcologyModule->localSed[Chl_a_i]
					+= FunctGroupArray[guild].invertProps->chl;

	bm->atEcologyModule->localSed[Chl_a_i]
			= bm->atEcologyModule->localSed[Chl_a_i] / X_CHLN;

	if (it_count == 1) {
		bm->atEcologyModule->localDiag[DivCount_i] += DivHere;
	}

	bm->atEcologyModule->localDiag[PercentDenitri_i] = Nitrific_eff
			* Denitrific_eff * 100.0;
	bm->atEcologyModule->localDiag[Nitrif_eff_i] = Nitrific_eff;
	bm->atEcologyModule->localDiag[Denitrif_eff_i] = Denitrific_eff;

	bm->atEcologyModule->diagFlux[Don_Prod_i]
			+= FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->solDON
					+ FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->solDON
					- bm->atEcologyModule->DONremin;

	bm->atEcologyModule->diagFlux[Recyc_N_i] += ReminNet;
	bm->atEcologyModule->sedFlux[Denitrification_i]
			= bm->atEcologyModule->Denitrification;
	bm->atEcologyModule->sedFlux[Nitrification_i]
			= bm->atEcologyModule->Nitrification;

	/* Update mortality estimates for sediment invertebrates */
	for (guild = bm->K_num_tot_sp; guild < bm->K_num_tot_sp; guild++) {
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			//fished_chrt = (FunctGroupArray[guild].numCohorts/2);
			fished_chrt = 0;

			/* For use in pseudo M estimate */
			bm->calcMnum[guild][current_id]
					= (FunctGroupArray[guild].processProps[0].preyEaten[habitat_type]
							+ FunctGroupArray[guild].processProps[fished_chrt].mortality);
		}
	}

	/* check diagnostics */
	if (bm->habitat_check == SED && bm->which_check < not_tracking_flux) {
		flux_correct = sporosity; // Correct nutrient fluxes in the sediment for sediment porosity
	} else
		flux_correct = 1.0;

	if (bm->which_check < not_tracking_flux) {

		if (it_count == 1) {
			bm->atEcologyModule->localSed[DiagNGain_i]
					= ((bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id])
							/ flux_correct) * dtsz;
			bm->atEcologyModule->localSed[DiagNLoss_i]
					= ((bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
							/ flux_correct) * dtsz;
			bm->atEcologyModule->localSed[DiagNFlux_i]
					= ((bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
							- bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
							/ flux_correct) * dtsz;
		} else {
			bm->atEcologyModule->localSed[DiagNGain_i]
					+= ((bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id])
							/ flux_correct) * dtsz;
			bm->atEcologyModule->localSed[DiagNLoss_i]
					+= ((bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
							/ flux_correct) * dtsz;
			bm->atEcologyModule->localSed[DiagNFlux_i]
					+= ((bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
							- bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
							/ flux_correct) * dtsz;
		}
	}

	if ((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt
			>= bm->checkstart) && ((bm->checkbox > bm->nbox)
			|| (bm->current_box == bm->checkbox))))
		Call_Diagnostics(bm, sed_id, llogfp, 0);

	if (bm->checkbiom && ((bm->checkbox > bm->nbox) || (bm->current_box
			== bm->checkbox)) && (bm->dayt >= bm->checkstart)) {
		fprintf(llogfp, "SedimentBox\n");
		TotalAbundance(bm, bm->dt, 1, llogfp);
	}

	/* test flux balance */
	if (bm->ecotest > 1) {

		smFlux = 0.0;

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].habitatCoeffs[SED] > 0
					|| FunctGroupArray[guild].invert_type == SM_ZOO
					|| FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == PL_BACT) {
				smFlux
						+= bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]];
			}
		}

		smFlux += (bm->atEcologyModule->sedFlux[NH3_i] * sporosity);
		smFlux += (bm->atEcologyModule->sedFlux[NO3_i] * sporosity);
		smFlux += (bm->atEcologyModule->sedFlux[DON_i] * sporosity);
		smFlux += (bm->atEcologyModule->sedFlux[Denitrification_i]);

		if (fabs(smFlux) > Flux_tol) {

			/* Figure out the culprit */
			MaxFluxCheck(bm, VERTinfo, SED, &flux_sp, &max_flux_id,
					&flux_model_id, &fluxnum, llogfp);
			if (flux_model_id > 0) {
				switch (flux_model_id) {
				case sed_id:
					fprintf(
							llogfp,
							"SedimentBox: biggest sediment flux was sedFlux[%s] = %e\n",
							bm->spNAME[flux_sp],
							bm->atEcologyModule->sedFlux[max_flux_id]);
					break;
				case wc_id:
				case epi_id:
				case growth_id:
				case death_id:
					fprintf(llogfp,
							"SedimentBox: Can't give details of imbalance as flux location mis-set\n");
					break;
				default:
					quit(
							"No such flux_model defined - how did it get here in the SedimentBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,
						"Can't give details of imbalance as flux location mis-set\n");

			/* Check diagnostic terms */
			if ((bm->checkNH || bm->checkDL || bm->checkDR)
					&& ((bm->current_box == bm->checkbox) || (bm->dayt
							>= bm->checkstart)))
				Call_Diagnostics(bm, epi_id, llogfp, 0);

			/* List all figures */
			fprintf(llogfp, "SedimentBox\n");

			PrintFlux(bm, SED, VERTinfo, noqnan_n_fail, 0, 0, 0, 0, 0, smFlux,
					0, smFlux, 0, llogfp);
			Textfile_Dump(bm, llogfp);
			quit(
					"Error of flux balance in sediment box: %d on day: %e, smflux: %e\n",
					bm->current_box, bm->dayt, smFlux);
		}

		if ((verbose && (bm->current_box == bm->checkbox) && (bm->dayt
				>= bm->checkstart)) || (bm->debug == debug_prey_biology_process
				&& bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)) {
			/* List all figures */
			fprintf(llogfp, "debug SedimentBox\n");
			/* List all figures */
			PrintFlux(bm, SED, VERTinfo, noqnanverbose, 0, 0, 0, 0, 0, smFlux,
					0, smFlux, 0, llogfp);

			fprintf(llogfp,
					"Prey eaten values at end of sediment column box \n");
			printEatDiagnostics(bm, llogfp, 0, sed_id, 1);
			// printEatDiagnostics(bm, llogfp, 0, epi_id, 1);

		}
	}
	if (!(_finite(bm->atEcologyModule->sedFlux[NH3_i]))) {
		/* Check diagnostic terms */
		Call_Diagnostics(bm, sed_id, llogfp, 1);

		/* List all figures */
		PrintFlux(bm, SED, VERTinfo, qnancheck, 0, 0, 0, 0, 0, smFlux, 0,
				smFlux, 0, llogfp);

		Textfile_Dump(bm, llogfp);
		quit("Got an QNAN result box: %d, layer: %d on day: %e, smflux: %e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
	}

	d_free1d(initialBiomass);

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

void EpibenthicBox(MSEBoxModel *bm, int maxdeep, int totaldeep, int nz,
		FPTYPE dtsz, FILE *llogfp) {

	/* Define biomass names */
	FPTYPE NH = 0, NHs = 0, NO = 0, NOs = 0, DL = 0, DR = 0, DLsed = 0, DRsed =
			0, DCsed = 0;
	/* Define prawn names */
	FPTYPE totalBiomass = 0, grazeEaten = 0;

	/* Define detritus names */
	//FPTYPE DLscale = 0, DRscale = 0;

	/* Define habitat modification names */
	FPTYPE end_date = 0, BEDmultA = 0, BEDmultB = 0, BEDstart = 0, BEDperiod =
			0;

	/* Define ecological indicators */
	FPTYPE DivHere = 0, InfEpiRatio = 0;

	/* Define pool = 0, flux and flag names */
	FPTYPE wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFlux4 = 0,
			smFlux = 0, smFlux1 = 0, smFlux2 = 0, epiFlux = 0, epiFlux1 = 0,
			epiFlux2 = 0, epiFishing = 0, TotFlux = 0;

	int guild = 0, guildcat = 0, kij = 0, i = 0, now_change = 0, past_change =
			0, flag_sp = 0, active_sp = 0, nf = 0, fished_chrt = 0;

	int max_flux_id = -1;
	int flux_model_id = -1;
	int flux_sp = -1;
	int fluxnum = -1;
	int fgIndex, cohort;
	int habitat_type = epi_id;
	int hab;
	int index;
	FPTYPE Epifauna = 0, Infauna = 0;

	FPTYPE *initialSedBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);
	FPTYPE *initialEpiBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);
	FPTYPE *initialWaterBiomass = AllocInit1DArrayDouble(bm->ntracer, 0.0);

	/* Set pointers to sediment and epibenthic cells */

	/*******************************************************************************/
	/* Set initial tracer values - note vertebrate values are set when
	 WaterColumnBox are called
	 */

	for (i = 0; i < bm->ntracer; i++) {
		initialSedBiomass[i] = bm->atEcologyModule->localSed[i];
		initialEpiBiomass[i] = bm->atEcologyModule->localEpi[i];
		initialWaterBiomass[i] = bm->atEcologyModule->localTracer[i];
	}

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE
				&& FunctGroupArray[guild].habitat_type == EPIFAUNA
				&& (FunctGroupArray[guild].invert_type == PHYTOBEN
						|| FunctGroupArray[guild].invert_type == SEAGRASS
						|| FunctGroupArray[guild].invert_type
								== MICROPHTYBENTHOS
						|| FunctGroupArray[guild].invert_type == LG_PHY
						|| FunctGroupArray[guild].invert_type == DINOFLAG
						|| FunctGroupArray[guild].invert_type == SM_PHY)) {
			if (FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID > 0)
				FunctGroupArray[guild].invertProps->SP_IRR
						= bm->atEcologyModule->localTracer[FunctGroupArray[guild].invertProps->Light_Adaptn_TracerID];
			else
				FunctGroupArray[guild].invertProps->SP_IRR = 1.0;

		}
	}

	DL
			= bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	DR
			= bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	NH = bm->atEcologyModule->localTracer[NH3_i];
	NO = bm->atEcologyModule->localTracer[NO3_i];

	NHs = bm->atEcologyModule->localSed[NH3_i];
	NOs = bm->atEcologyModule->localSed[NO3_i];
	DCsed
			= bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->CarrionIndex].totNTracers[0]];
	DLsed
			= bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	DRsed
			= bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];

	/* run water column bottom cell */
	WaterColumnBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	/* run top sediment cell */
	SedimentBox(bm, maxdeep, totaldeep, nz, dtsz, llogfp);

	if (verbose > 1)
		fprintf(
				llogfp,
				"Epibenthic processes running now (it_count = %d), box = %d, layer = %d, t = %e\n",
				it_count, bm->current_box, bm->current_layer, bm->dayt);

	initialiseEcologyArrays(bm, epi_id, it_count);
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE)
			InitInvertProperties(bm, guild);
	}

	if (bm->debug && ((bm->debug > debug_biom) && (bm->current_box
			== bm->checkbox || bm->checkbox > bm->nbox) && (bm->which_check
			< bm->K_num_tot_sp) && FunctGroupArray[bm->which_check].isVertebrate == TRUE && (bm->dayt > bm->checkstart))) {
		fprintf(llogfp, "day: %e, box: %d, wclayer %d, ", bm->dayt,
				bm->current_box, bm->current_layer);
		for (guild = 0; guild < bm->K_num_cohorts; guild++) {
			fprintf(llogfp, "vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n",
					guild, VERTinfo[bm->which_check][guild][SN_id], guild,
					VERTinfo[bm->which_check][guild][RN_id], guild,
					VERTinfo[bm->which_check][guild][DEN_id]);
		}
	}

	/**************************************************************************
	 Determine detritus availability scaling
	 ***/
	bm->atEcologyModule->DLscale = min(1,k_refDL/(DL+small_num));
	bm->atEcologyModule->DRscale = min(1,k_refDR/(DR+small_num));
	bm->atEcologyModule->sDLscale = min(1,k_refsDL/(DLsed+small_num));
	bm->atEcologyModule->sDRscale = 1.0;
	bm->atEcologyModule->sDCscale = 1.0;

	/**
	 Construct PREYinfo vector (for use in Eat()
	 **/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isPrey == TRUE) {
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
				PREYinfo[guild][wc_id] = 0.0;
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					PREYinfo[guild][wc_id]
							+= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]]
									* FunctGroupArray[guild].habitatCoeffs[wc_id];
					PREYinfo[guild][sed_id]
							+= bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[cohort]]
									* FunctGroupArray[guild].habitatCoeffs[sed_id];
					PREYinfo[guild][epi_id]
							+= bm->atEcologyModule->localEpi[FunctGroupArray[guild].totNTracers[cohort]]
									* FunctGroupArray[guild].habitatCoeffs[epi_id];

				}
			} else {
				PREYinfo[guild][wc_id]
						+= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[0]]
								* FunctGroupArray[guild].habitatCoeffs[wc_id];
				if (FunctGroupArray[guild].invert_type != LG_PHY
						&& FunctGroupArray[guild].invert_type != SM_PHY
						&& FunctGroupArray[guild].invert_type != DINOFLAG
						&& FunctGroupArray[guild].invert_type != SM_INF)// &&
					//guild != BOguild_id)
					PREYinfo[guild][sed_id]
							+= bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[0]]
									* FunctGroupArray[guild].habitatCoeffs[sed_id];
				PREYinfo[guild][epi_id]
						+= bm->atEcologyModule->localEpi[FunctGroupArray[guild].totNTracers[0]]
								* FunctGroupArray[guild].habitatCoeffs[epi_id];

			}
		}
	}

	PREYinfo[bm->atEcologyModule->LabDetIndex][wc_id]
			= PREYinfo[bm->atEcologyModule->LabDetIndex][wc_id] * bm->atEcologyModule->DLscale;
	PREYinfo[bm->atEcologyModule->RefDetIndex][wc_id]
			= PREYinfo[bm->atEcologyModule->RefDetIndex][wc_id] * bm->atEcologyModule->DRscale;

	PREYinfo[bm->atEcologyModule->LabDetIndex][sed_id]
			= PREYinfo[bm->atEcologyModule->LabDetIndex][sed_id] * bm->atEcologyModule->sDLscale;

	/* Check that the prey values are finite */
	checkPreyIsFinite(bm, llogfp, habitat_type);

	/********************** FISHERIES PROCESSES ********************************/
	/***
	 Fishing and induced incidental mortality on invertebrates and benthic primary producers.
	 This is done first so that animals can steal from the catch (if appropriate).
	 Note that pelagic invertebrates and all vertebrate fisheries and bycatch are dealt
	 with in WaterColumn().
	 ***/
	if (bm->flag_fisheries_on && (it_count == 1)) {

		/**
		 Pelagic invertebrate fisheries and bycatch
		 **/
		for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
			if (FunctGroupArray[fgIndex].isVertebrate == FALSE) {
				if (FunctGroupArray[fgIndex].isImpacted == TRUE) {

					switch (FunctGroupArray[fgIndex].habitat_type) {
					case SED:
						updateCatch(
								bm,
								llogfp,
								fgIndex,
								0,
								maxdeep,
								totaldeep,
								nz,
								bm->atEcologyModule->localSed[FunctGroupArray[fgIndex].totNTracers[0]],
								1.0, 1.0);
						break;
					case EPIFAUNA:
						updateCatch(
								bm,
								llogfp,
								fgIndex,
								0,
								maxdeep,
								totaldeep,
								nz,
								initialEpiBiomass[FunctGroupArray[fgIndex].totNTracers[0]],
								smLayerThick, wcLayerThick);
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
	if (it_count == 1) {
		DivHere = 0;

		/* Local diversity proxy */
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].habitat_type == EPIFAUNA) {
				if (FunctGroupArray[guild].speciesParams[flag_id]
						&& (bm->atEcologyModule->localEpi[FunctGroupArray[guild].totNTracers[0]]
								> bm->min_pool)) {
					DivHere++;
				}
			}

			//TODO: Find a better way to do this. Super ugly.
			if (FunctGroupArray[guild].habitat_type == EPIFAUNA) {
				Epifauna
						+= initialEpiBiomass[FunctGroupArray[guild].totNTracers[0]];
			} else if (FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] > 0) {
				if (FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)
					Epifauna
							+= initialWaterBiomass[FunctGroupArray[guild].totNTracers[0]]
									* smLayerThick;
				else
					Epifauna
							+= initialEpiBiomass[FunctGroupArray[guild].totNTracers[0]];
			} else if (FunctGroupArray[guild].invert_type == SM_INF
					|| FunctGroupArray[guild].invert_type == LG_INF) {
				Infauna
						+= initialSedBiomass[FunctGroupArray[guild].totNTracers[0]];
			}
		}

		/* Infauna vs Epifauna ratio - convert infauna to m-2 from m-3 first.
		 Note that MB count as epifauna here as live on sediment surface
		 */

		InfEpiRatio = (Infauna * smLayerThick) / (Epifauna + small_num);
	}

	/****************************** ECOLOGICAL PROCESSES *********************************/
	/**
	 Determine habitat degradation scalar. For those cases where coastal development
	 and pollution have degraded the base available habitat for biogenic habitat
	 constituents such as the macrophytes and filter feeders.
	 **/
	for (kij = 0; kij < bm->K_num_bed_types; kij++) {
		if (Box_degradedi[bm->current_box] && bm->flagdegrade && (bm->dayt
				>= BEDchange[kij][0][start_id]) && (BEDchange[kij][0][start_id]
				!= 0)) {
			for (i = 0; i < BEDchange_max_num; i++) {
				if (bm->dayt >= BEDchange[kij][i][start_id])
					now_change = i;
			}
			end_date = (BEDchange[kij][now_change][start_id]
					+ BEDchange[kij][now_change][period_id]);
			past_change = now_change - 1;
			BEDmultA = BEDchange[kij][now_change][mult_id];
			if (now_change > 0)
				BEDmultB = BEDchange[kij][past_change][mult_id];
			else
				BEDmultB = 1;
			BEDstart = BEDchange[kij][now_change][start_id];
			BEDperiod = BEDchange[kij][now_change][period_id] + small_num;

			if (end_date < bm->dayt) {
				/* Change over */
				BED_scale[kij] = BEDmultA;
			} else {
				/* Change still underway - calculate scaling based on time elapsed
				 since change started */
				if (BEDmultA >= BEDmultB) {
					BED_scale[kij] = BEDmultB + (BEDmultA - BEDmultB)
							* (bm->dayt - BEDstart) / BEDperiod;
				} else {
					BED_scale[kij] = BEDmultB - (BEDmultB - BEDmultA)
							* (bm->dayt - BEDstart) / BEDperiod;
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
	bm->atEcologyModule->DIN = NO + NH + small_num; // Note add small so as notm dividing by zero at any point

	if (!bm->atEcologyModule->DIN) {
		bm->atEcologyModule->DIN = bm->min_pool;
		fprintf(
				llogfp,
				"Time: %e, box: %d, layer: %d had to reset DIN in epibenthic to minpool as was = 0\n",
				bm->dayt, bm->current_box, bm->current_layer);
		warn(
				"Time: %e, box: %d, layer: %d had to reset DIN in epibenthic to minpool as was = 0\n",
				bm->dayt, bm->current_box, bm->current_layer);
	}

	/**
	 Seagrass get nutrients from the top sediment layer:
	 **/
	bm->atEcologyModule->DINs = NOs + NHs + small_num; // Note add small so as not dividing by zero at any point

	calculatePelagicBactScale(bm);
	calculateSedBactScale(bm, EPIFAUNA);

	/* now call the process function for each group in the sediment */
	for (index = 0; index < bm->K_num_tot_sp; index++) {
		guild = epiOrder[index];
		if (guild != -1) {
			flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);

			if (flag_sp && (FunctGroupArray[guild].isOncePerDt == FALSE
					|| (it_count == 1 && FunctGroupArray[guild].isOncePerDt
							== TRUE))) {
				switch (FunctGroupArray[guild].groupType) {

				case BIOMASS:
					if (FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] > 0) {
						FunctGroupArray[guild].biologicalProcessFunction(bm,
								llogfp, EPIFAUNA, guild, 0);
					}

					break;
				case AGE_STRUCTURED_BIOMASS:
					active_sp
							= (int) (FunctGroupArray[guild].speciesParams[active_id]);
					if (active_sp) {

						// TODO: get rid of this special case - FunctGroupArray[guild].invertProps->availBB should default to 1.0
						//if(FunctGroupArray[guild].invert_type == PWN)
						/* Calculate the availability of sediment fauna */

//						Prey_Avail(bm, llogfp, guild,
//								FunctGroupArray[guild].speciesParams[KDEP_id],
//								bm->atEcologyModule->sDLscale, bm->atEcologyModule->sDRscale, bm->atEcologyModule->sDCscale, PREYinfo,
//								&FunctGroupArray[guild].invertProps->availBB);

						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++)
							FunctGroupArray[guild].biologicalProcessFunction(
									bm, llogfp, EPIFAUNA, guild, cohort);
					}
					break;
				case AGE_STRUCTURED:
					/** Vertebrates	**
					 Pelagic fish which access the bottom layers where they can - as in epibenthic model
					 then know already that bm->current_layer == 0 (by definition) so no test required

					 All vertbrate activities now handled via Do_Vertebrate_Living() which loops over the
					 cohorts calling Vertebrate_Activities()
					 **/
					Do_Vertebrate_Living(bm, llogfp, guild, epi_id,
							bm->atEcologyModule->PB_DL,
							bm->atEcologyModule->PB_DR,
							bm->atEcologyModule->BB_DL,
							bm->atEcologyModule->BB_DR,
							bm->atEcologyModule->sDLscale,
							bm->atEcologyModule->sDRscale,
							bm->atEcologyModule->sDCscale,
							DLsed, DRsed, DCsed, TotVERT, PREYinfo,
							GRAZEinfo, VERTinfo);
					break;
				}
			}
		}
	}

	if (it_count == 1) {
		/* Bioturbation effects of feeding*/
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == FALSE)
				Turbatn_contribs
						+= FunctGroupArray[guild].speciesParams[KTUR_id]
								* FunctGroupArray[guild].processProps[0].grazing;
		}
		if (bm->debug == debug_prey_biology_process && bm->dayt
				>= bm->checkstart && bm->dayt < bm->checkstop) {
			fprintf(llogfp, "Turbatn_contribs = %.20e\n", Turbatn_contribs);
		}
	}

	/*******************************************************************************************
	 Reconcile global consumption for adaptive timestep
	 */
	ReconcileGlobalValues(bm, EPIFAUNA);

	/***********************************************************************************
	 Equations for rate of change of tracers:

	 Basic equation is as per normal.

	 Flux = growth - mortality - dead - eaten.

	 Note: if it_count > 1 and the group is a finer scale group then the deadGlobal value is used. This value will have
	 been calculated for this box/layer when it_count == 1.

	 */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		switch (FunctGroupArray[guild].groupType) {
		case AGE_STRUCTURED:
			/* Do nothing here */
			break;
		case AGE_STRUCTURED_BIOMASS:
			/* Do nothing here */
			flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
			if (flag_sp == TRUE && (FunctGroupArray[guild].diagTol < 2
					|| (it_count == 1 && FunctGroupArray[guild].diagTol == 2))) {
				/* Get the total biomss */
				totalBiomass = 0.0;
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					totalBiomass
							+= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
				}
				totalBiomass += small_num;

				bm->atEcologyModule->DebugFluxInfo[guild][WC][gain_id] = 0.0;
				bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id] = 0.0;

				/* Now divide the prey eaten values between the cohorts based on the initial biomass proportion */
				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
					grazeEaten
							= (FunctGroupArray[guild].processProps[0].preyEaten[wc_id]
									* bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]])
									/ totalBiomass;

					bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]]
							+= FunctGroupArray[guild].processProps[cohort].growth
									- FunctGroupArray[guild].processProps[cohort].mortality
									- grazeEaten;

					//TODO: Check if these should just be WC
					bm->atEcologyModule->DebugFluxInfo[guild][WC][gain_id]
							+= FunctGroupArray[guild].processProps[cohort].growth;
					bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id]
							+= FunctGroupArray[guild].processProps[cohort].mortality
									+ grazeEaten;
				}
			}

			break;
		case BIOMASS:
			/*
			 * tracerFlux = growth - lysis - mortality - dead - preyEaten
			 *
			 */

			if (FunctGroupArray[guild].invert_type != LAB_DET
					&& FunctGroupArray[guild].invert_type != REF_DET
					&& FunctGroupArray[guild].invert_type != CARRION) {
				//TODO: Check with Beth about this - BO values are only updated when it_count ==1 but the diagTol value is 1 so it
				// should be updated for each adaptive timestep - perhaps a bug in the original code.
				if ((FunctGroupArray[guild].diagTol < 2 || (it_count == 1
						&& FunctGroupArray[guild].diagTol == 2)) && (!(guild
						== BOguild_id && it_count > 1))) {

					bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id] = 0;

					if (FunctGroupArray[guild].habitatCoeffs[WC] > 0) {

						bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
								+= -FunctGroupArray[guild].processProps[0].preyEaten[wc_id];
						if (FunctGroupArray[guild].secondNutrientTracerIndex
								> 0) {
							bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].secondNutrientTracerIndex]
									+= -(FunctGroupArray[guild].processProps[0].preyEaten[wc_id]
											* FunctGroupArray[guild].secondNutrient);
						}
					}

					if (FunctGroupArray[guild].habitatCoeffs[SED] > 0) {

						bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
								+= -FunctGroupArray[guild].processProps[0].preyEaten[sed_id];
						if (FunctGroupArray[guild].secondNutrientTracerIndex
								> 0) {
							bm->atEcologyModule->sedFlux[FunctGroupArray[guild].secondNutrientTracerIndex]
									+= -(FunctGroupArray[guild].processProps[0].preyEaten[sed_id]
											* FunctGroupArray[guild].secondNutrient);
						}
					}

					if (FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] > 0
							&& FunctGroupArray[guild].invert_type
									!= MICROPHTYBENTHOS) {
						FPTYPE dead;

						/* Get the dead due to fishing - If this is a finer scale group - use the global values else use the values that were calculated in this time step. */
						if (FunctGroupArray[guild].diagTol < 2)
							dead
									= FunctGroupArray[guild].processProps[0].deadGlobal;
						else
							dead = FunctGroupArray[guild].processProps[0].dead;

						bm->atEcologyModule->epiFlux[FunctGroupArray[guild].totNTracers[0]]
								= FunctGroupArray[guild].processProps[0].growth
										- FunctGroupArray[guild].processProps[0].mortality
										- dead
										- FunctGroupArray[guild].processProps[0].preyEaten[epi_id];

						bm->atEcologyModule->DebugFluxInfo[guild][WC][gain_id]
								= FunctGroupArray[guild].processProps[0].growth;
						bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id]
								= FunctGroupArray[guild].processProps[0].mortality
										+ dead;
					}
					for (hab = wc_id; hab <= epi_id; hab++)
						bm->atEcologyModule->DebugFluxInfo[guild][WC][loss_id]
								+= FunctGroupArray[guild].processProps[0].preyEaten[hab];
				}
			}
			break;
		}
	}

	/**
	 *  Nutrients in the water column
	 *
	 **/
	for (index = 0; index < bm->K_num_physiochem; index++) {
		if (PhysioChemArray[index].ROCFunction != NULL) {
			PhysioChemArray[index].ROCFunction(bm, llogfp, EPIFAUNA, index);
		}
	}

	/**
	 * Labile detritis in the water column and sediment.
	 **/
	LabileDetritusROC(bm, llogfp, EPIFAUNA);

	/**
	 Refractory Detritus in the water column
	 **/
	RefractoryDetritusROC(bm, llogfp, EPIFAUNA);


	if (it_count == 1) {

		CarrionROC(bm, llogfp, EPIFAUNA);

		/**
		 Vertebrate fluxes
		 **/
		updateVertebrateTracers(bm, llogfp, EPIFAUNA);

		/*** Update total catch and discards - for sediment and epibenthic groups only ***/
		if (bm->flag_fisheries_on && (it_count == 1)) {
			for (guild = BFSguild_id; guild < bm->K_num_impacted_sp; guild++) {
				if ((guild != ZLguild_id) && (guild != ZGguild_id) && (guild
						!= PWNguild_id)) {
					/* Guild test required so don't recount the three groups with IDs mixed in with benthic groups
					 (these groups are already dealt with in WaterColumnBox())
					 */
					bm->totdiscards[guild] = 0;
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						bm->totdiscards[guild]
								+= bm->Discards[bm->current_box][guild][nf];
					}
				}
			}
			for (guild = BFScat_id; guild < bm->K_num_fished_sp; guild++) {
				if ((guild != ZLcat_id) && (guild != ZGcat_id)) {
					/* Cat_id test required so don't recount the two groups with IDs mixed in with benthic groups
					 (these groups are already dealt with in WaterColumnBox())
					 */
					bm->totcatch[guild] = 0;
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						bm->totcatch[guild]
								+= bm->Catch[bm->current_box][guild][nf][bm->current_layer];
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
			bm->atEcologyModule->localFish[BD_Catch_FC4_i]
					+= bm->Catch[bm->current_box][BDcat_id][BDdredge_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Catch_FC22_i]
					+= bm->Catch[bm->current_box][BDcat_id][BDdive_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Catch_FC4_i]
					+= bm->Catch[bm->current_box][BFScat_id][BFSdredge_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Catch_FC4_i]
					+= bm->Catch[bm->current_box][BFFcat_id][BFFdredge_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Catch_FC22_i]
					+= bm->Catch[bm->current_box][BFFcat_id][BFFdive_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Catch_FC4_i]
					+= bm->Catch[bm->current_box][BGcat_id][BGdredge_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Catch_FC22_i]
					+= bm->Catch[bm->current_box][BGcat_id][BGdive_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC10_i]
					+= bm->Catch[bm->current_box][BMScat_id][BMStrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC12_i]
					+= bm->Catch[bm->current_box][BMScat_id][BMStrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC22_i]
					+= bm->Catch[bm->current_box][BMScat_id][BMSdive_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Catch_FC26_i]
					+= bm->Catch[bm->current_box][BMScat_id][BMSptrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Catch_FC10_i]
					+= bm->Catch[bm->current_box][BMLcat_id][BMLtrap_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Catch_FC22_i]
					+= bm->Catch[bm->current_box][BMLcat_id][BMLdive_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Catch_FC26_i]
					+= bm->Catch[bm->current_box][BMLcat_id][BMLptrawl_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Catch_FC32_i]
					+= bm->Catch[bm->current_box][MAcat_id][MAmow_id][bm->current_layer]
							* bm->X_CN * mg_2_tonne;

			/* Store discards */
			bm->atEcologyModule->localFish[BC_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC27_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BC_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BCguild_id][BCtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC10_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC22_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDdive_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC27_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BD_Discards_FC32_i]
					+= bm->Discards[bm->current_box][BDguild_id][BDmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFSdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFSptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC27_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFS_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BFSguild_id][BFStrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC22_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFdive_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC27_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFF_Discards_FC32_i]
					+= bm->Discards[bm->current_box][BFFguild_id][BFFmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC27_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BFD_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BFDguild_id][BFDtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC10_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC22_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGdive_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BG_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BGguild_id][BGtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC10_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC11_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMD_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BMDguild_id][BMDtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMSdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC10_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC11_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrawl6_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC22_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMSdive_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMSptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC27_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BMS_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BMSguild_id][BMStrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC4_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC10_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC11_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrap2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC12_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC13_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC14_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC15_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC16_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC22_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLdive_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC26_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC29_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLtrap3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[BML_Discards_FC32_i]
					+= bm->Discards[bm->current_box][BMLguild_id][BMLmow_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC4_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC12_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC14_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC15_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC16_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC26_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MA_Discards_FC29_i]
					+= bm->Discards[bm->current_box][MAguild_id][MAtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC12_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC14_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC15_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC16_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC26_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC27_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[MB_Discards_FC29_i]
					+= bm->Discards[bm->current_box][MBguild_id][MBtrap_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC4_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGdredge_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC12_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGtrawl2_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC14_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGtrawl4_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC15_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGtrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC16_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGtrawl5_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC26_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGptrawl_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC27_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGtrawl3_id]
							* bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[SG_Discards_FC29_i]
					+= bm->Discards[bm->current_box][SGguild_id][SGtrap_id]
							* bm->X_CN * mg_2_tonne;

			/* Recreational Catches */
			bm->atEcologyModule->localFish[Tot_BC_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BCguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BD_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BDguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFS_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BFSguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFF_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BFFguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFD_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BFDguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BG_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BGguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMD_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BMDguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMS_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BMSguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BML_RecCatch_i]
					+= bm->RecCatch[bm->current_box][BMLguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MA_RecCatch_i]
					+= bm->RecCatch[bm->current_box][MAguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SG_RecCatch_i]
					+= bm->RecCatch[bm->current_box][SGguild_id] * bm->X_CN
							* mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MB_RecCatch_i]
					+= bm->RecCatch[bm->current_box][MBguild_id] * bm->X_CN
							* mg_2_tonne;

			/* Total Catches */
			bm->atEcologyModule->localFish[Tot_BD_Catch_i]
					+= bm->totcatch[BDcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFS_Catch_i]
					+= bm->totcatch[BFScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFF_Catch_i]
					+= bm->totcatch[BFFcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BG_Catch_i]
					+= bm->totcatch[BGcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMS_Catch_i]
					+= bm->totcatch[BMScat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BML_Catch_i]
					+= bm->totcatch[BMLcat_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MA_Catch_i]
					+= bm->totcatch[MAcat_id] * bm->X_CN * mg_2_tonne;

			/* Total Discards */
			bm->atEcologyModule->localFish[Tot_BC_Discards_i]
					+= bm->totdiscards[BCguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BD_Discards_i]
					+= bm->totdiscards[BDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFS_Discards_i]
					+= bm->totdiscards[BFSguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFF_Discards_i]
					+= bm->totdiscards[BFFguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BFD_Discards_i]
					+= bm->totdiscards[BFDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BG_Discards_i]
					+= bm->totdiscards[BGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMD_Discards_i]
					+= bm->totdiscards[BMDguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BMS_Discards_i]
					+= bm->totdiscards[BMSguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_BML_Discards_i]
					+= bm->totdiscards[BMLguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MA_Discards_i]
					+= bm->totdiscards[MAguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_SG_Discards_i]
					+= bm->totdiscards[SGguild_id] * bm->X_CN * mg_2_tonne;
			bm->atEcologyModule->localFish[Tot_MB_Discards_i]
					+= bm->totdiscards[MBguild_id] * bm->X_CN * mg_2_tonne;

		}
	}
	/**
	 Diagnostic variables
	 **/

	/* Begin with those that remain unchanged whether there is
	 a single watercolumn layer or this is the bottom of
	 many layers. That is the epibenthic values which will
	 have zero values for overlying watercolumn anyway
	 */

	for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {

		if ((FunctGroupArray[fgIndex].isOncePerDt == TRUE && it_count == 1)
				|| FunctGroupArray[fgIndex].isOncePerDt == FALSE) {
			switch (FunctGroupArray[fgIndex].groupType) {
			case AGE_STRUCTURED:
				/* If not in surface layer then add to whats already there don't overwrite it */
				if (bm->current_layer < bm->boxes[bm->current_box].nz - 1) {
					for (cohort = 0; cohort
							< FunctGroupArray[fgIndex].numCohorts; cohort++) {
						bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]]
								+= FunctGroupArray[fgIndex].processProps[cohort].GrazeLive;
						bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]]
								+= FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id]
										+ FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];
					}
				} else {
					/* In the surface layer begin the record (nothing to append) */
					for (cohort = 0; cohort
							< FunctGroupArray[fgIndex].numCohorts; cohort++) {

						bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]]
								= FunctGroupArray[fgIndex].processProps[cohort].GrazeLive;
						bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]]
								= FunctGroupArray[fgIndex].processProps[cohort].grow[SN_id]
										+ FunctGroupArray[fgIndex].processProps[cohort].grow[RN_id];
					}
				}
				break;
			case AGE_STRUCTURED_BIOMASS:
				//TODO: Check with beth why this is ignored here.
				//BEC CHECK - THIS WILL CHANGE OUTPUT - change in output is only to debugging netcdf files.
				if(fgIndex != CEPguild_id){
				for (cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++) {
					bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrazingTracers[0]]
							+= FunctGroupArray[fgIndex].processProps[cohort].grazing;
					bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].prodnTracers[0]]
							+= FunctGroupArray[fgIndex].processProps[cohort].growth;
				}
				}

				break;
			case BIOMASS:
				bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].GrazingTracers[0]]
						+= FunctGroupArray[fgIndex].processProps[0].grazing;
				bm->atEcologyModule->diagFlux[FunctGroupArray[fgIndex].prodnTracers[0]]
						+= FunctGroupArray[fgIndex].processProps[0].growth;
				break;

			}
		}
	}

	/* Do the mortality estimates */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			/* For use in pseudo M estimate */
			fished_chrt
					= (int) (FunctGroupArray[guild].speciesParams[Age95pcntV_id]);
			if (fished_chrt < (bm->K_num_cohorts / 2))
				fished_chrt = (bm->K_num_cohorts / 2);
			bm->calcMnum[guild][current_id]
					+= bm->VERT_PREYeaten[guild][fished_chrt]; // Summation here as have already been through WaterColumn
		}else{
			fished_chrt = (FunctGroupArray[guild].numCohorts / 2);

			/* For use in pseudo M estimate */
			if (FunctGroupArray[guild].habitat_type == EPIFAUNA) {

				bm->calcMnum[guild][current_id]
						+= (FunctGroupArray[guild].processProps[0].preyEaten[hab]
								+ FunctGroupArray[guild].processProps[fished_chrt].mortality);

			}
		}
	}


	/**
	 Determine habitat coverage
	 **/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isCover == TRUE) {
			FPTYPE biomass;
			/* If the habitat type is epifauna use the that biomass - else if its sediment use sediment (covers the MB case) */
			switch (FunctGroupArray[guild].habitat_type) {
			case WC:
				biomass
						= initialWaterBiomass[FunctGroupArray[guild].totNTracers[0]];
				break;
			case SED:
				biomass
						= initialSedBiomass[FunctGroupArray[guild].totNTracers[0]];
				break;
			case EPIFAUNA:
				biomass
						= initialEpiBiomass[FunctGroupArray[guild].totNTracers[0]];
				break;
			}
			if (FunctGroupArray[guild].invertProps->flagLim == FALSE)
				bm->atEcologyModule->localEpi[FunctGroupArray[guild].CoverTracer]
						= min(1.0, biomass / FunctGroupArray[guild].speciesParams[max_id]);
			else
				bm->atEcologyModule->localEpi[FunctGroupArray[guild].CoverTracer]
						= min(1.0, biomass / (50.0 * FunctGroupArray[guild].speciesParams[thresh_id]));
		}
	}

	/**
	 Diagnostic variables and ecological indicators
	 **/

	if (it_count == 1) {
		bm->atEcologyModule->localDiag[DivCount_i] += DivHere;
		bm->atEcologyModule->localDiag[InfEpi_ratio_i] += InfEpiRatio;
	}

	bm->atEcologyModule->localSed[Stress_i] = surf_stress;

	/** check diagnostics **/
	if (bm->which_check < not_tracking_flux) {

		/* Only += here as done basic assignment (=) in WaterColumnBox() or SedimentBox() */
		bm->atEcologyModule->localTracer[DiagNGain_i]
				+= bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
						* dtsz;
		bm->atEcologyModule->localTracer[DiagNLoss_i]
				+= bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id]
						* dtsz;
		bm->atEcologyModule->localTracer[DiagNFlux_i]
				+= (bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][gain_id]
						- bm->atEcologyModule->DebugFluxInfo[bm->which_check][bm->habitat_check][loss_id])
						* dtsz;

	}

	if ((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox
			> bm->nbox) || (bm->current_box == bm->checkbox)) && (bm->dayt
			>= bm->checkstart))
		Call_Diagnostics(bm, EPIFAUNA, llogfp, 0);

	if (bm->checkbiom && ((bm->checkbox > bm->nbox) || (bm->current_box
			== bm->checkbox)) && (bm->dayt >= bm->checkstart)) {
		fprintf(llogfp, "EpibenthicBox\n");
		TotalAbundance(bm, bm->dt, 1, llogfp);
	}

	/** test balance **/

	if (bm->ecotest > 1) {

		wcFlux1 = bm->atEcologyModule->tracerFlux[NH3_i]
				+ bm->atEcologyModule->tracerFlux[NO3_i]
				+ bm->atEcologyModule->tracerFlux[DON_i];

		smFlux1 = (bm->atEcologyModule->sedFlux[NH3_i]
				+ bm->atEcologyModule->sedFlux[NO3_i]
				+ bm->atEcologyModule->sedFlux[DON_i]) * sporosity
				+ bm->atEcologyModule->sedFlux[Denitrification_i];

		epiFlux1 = 0.0;
		wcFlux2 = 0.0;
		wcFlux3 = 0.0;
		wcFlux4 = 0.0;
		smFlux2 = 0.0;

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (strlen(FunctGroupArray[guild].name) > 0) {
				switch (FunctGroupArray[guild].groupType) {
				case AGE_STRUCTURED_BIOMASS:
					if (it_count == 1) {
						for (cohort = 0; cohort
								< FunctGroupArray[guild].numCohorts; cohort++)
							wcFlux3
									+= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]];
					} else {
						wcFlux3 = wcFlux3aglobal;
					}
					break;
				case BIOMASS:
					if (FunctGroupArray[guild].isOncePerDt == TRUE) {

						if (it_count == 1) {

							if (FunctGroupArray[guild].habitat_type == EPIFAUNA) {
								epiFlux2
										+= bm->atEcologyModule->epiFlux[FunctGroupArray[guild].totNTracers[0]];
							} else {
								wcFlux4
										+= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]];
								smFlux2
										+= bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]];
							}
						} else {
							wcFlux4 = wcFlux4global;
							smFlux2 = smFlux2global;
							epiFlux2 = epiFlux2global;
						}
					} else {
						if (FunctGroupArray[guild].habitat_type == EPIFAUNA) {
							epiFlux1
									+= bm->atEcologyModule->epiFlux[FunctGroupArray[guild].totNTracers[0]];
						} else {
							wcFlux1
									+= bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]];
							smFlux1
									+= bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]];
						}

					}
					break;
				case AGE_STRUCTURED:
					if (it_count == 1) {
						for (cohort = 0; cohort
								< FunctGroupArray[guild].numCohorts; cohort++)
							wcFlux2
									+= (FunctGroupArray[guild].processProps[cohort].grow[SN_id]
											+ FunctGroupArray[guild].processProps[cohort].grow[RN_id])
											* VERTinfo[guild][cohort][DEN_id]
											/ bm->cell_vol
											+ (FunctGroupArray[guild].processProps[cohort].dead
													+ bm->VERT_PREYeaten[guild][cohort])
													* (VERTinfo[guild][cohort][SN_id]
															+ VERTinfo[guild][cohort][RN_id])
													/ bm->cell_vol;
					} else {
						wcFlux2 = wcFlux2aglobal;
					}
					break;

				}
			}

		}

		/* Now scale the epibenthic tracers */
		epiFlux1 = epiFlux1 / smLayerThick;

		if (it_count == 1) {

			epiFlux2 = epiFlux2 / smLayerThick;

			/* Amount removed from the system by fishing */
			epiFishing = 0;

			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
				if (FunctGroupArray[guild].isImpacted == TRUE) {
					/* Skip over those done in EpibenthicBox() */
					/* select the vertebrate, age structured groups and large zooplankton */
					if (FunctGroupArray[guild].habitat_type == EPIFAUNA
							|| FunctGroupArray[guild].invert_type == LG_INF
							|| FunctGroupArray[guild].invert_type
									== MICROPHTYBENTHOS) {
						guildcat = bm->SPtoCATid[guild];
						for (nf = 0; nf < bm->K_num_fisheries; nf++) {
							if (nf != recfish_id) {
								epiFishing
										+= bm->Catch[bm->current_box][guildcat][nf][bm->current_layer]
												/ (bm->cell_vol * bm->dt
														+ small_num);
							} else {
								epiFishing
										+= bm->RecCatch[bm->current_box][guild]
												/ (bm->cell_vol * bm->dt
														+ small_num);
							}
						}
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

		fgIndex = SB_id;

		if (fabs(TotFlux) > Flux_tol) {
			/*Figure out the culprit */
			MaxFluxCheck(bm, VERTinfo, epi_id, &flux_sp, &max_flux_id,
					&flux_model_id, &fluxnum, llogfp);
			if (flux_model_id > 0) {
				switch (flux_model_id) {
				case wc_id:
					fprintf(
							llogfp,
							"EpibenthicBox: biggest watercolumn flux was wcFlux[%s] = %e\n",
							bm->spNAME[flux_sp],
							bm->atEcologyModule->tracerFlux[max_flux_id]);
					break;
				case sed_id:
					fprintf(
							llogfp,
							"EpibenthicBox: biggest sediment flux was sedFlux[%s] = %e\n",
							bm->spNAME[flux_sp],
							bm->atEcologyModule->sedFlux[max_flux_id]);
					break;
				case epi_id:
					fprintf(
							llogfp,
							"EpibenthicBox: biggest epibenthic flux was epiFlux[%s] = %e\n",
							bm->spNAME[flux_sp],
							bm->atEcologyModule->epiFlux[max_flux_id]);
					break;
				case growth_id:
					fprintf(
							llogfp,
							"EpibenthicBox: biggest flux is due to the growth of %s-%d\n",
							bm->spNAME[flux_sp], fluxnum);
					break;
				case death_id:
					fprintf(
							llogfp,
							"EpibenthicBox: biggest flux is due to the death of %s-%d\n",
							bm->spNAME[flux_sp], fluxnum);
					break;
				default:
					quit(
							"No such flux_model defined - how did it get here in the EpibenthicBox calculations?\n");
					break;
				}
			} else
				fprintf(llogfp,
						"Can't give details of imbalance as flux location mis-set\n");

			/* Check diagnostic terms */
			if ((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->checkbox
					> bm->nbox) || (bm->current_box == bm->checkbox))
					&& (bm->dayt >= bm->checkstart))
				Call_Diagnostics(bm, EPIFAUNA, llogfp, 0);

			/* List all figures */
			fprintf(llogfp, "EpibenthicBox\n");
			PrintFlux(bm, EPIFAUNA, VERTinfo, noqnan_n_fail, wcFlux, wcFlux1,
					wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux,
					epiFishing, llogfp);

			Textfile_Dump(bm, llogfp);
			quit(
					"Error of flux balance in Epibenthic box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n",
					bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
		}
	}

	if ((verbose && (bm->current_box == bm->checkbox) && (bm->dayt
			>= bm->checkstart)) || (bm->debug == debug_prey_biology_process
			&& bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)) {
		/* Print out each flux */
		fprintf(llogfp, "debug EpibenthicBox\n");
		PrintFlux(bm, EPIFAUNA, VERTinfo, noqnanverbose, wcFlux, wcFlux1,
				wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux,
				epiFishing, llogfp);

		fprintf(
				llogfp,
				"Flux results box: %d, layer: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, smFlux,
				epiFlux, TotFlux);

		fprintf(llogfp, "Prey eaten values at end of epibenthic column box \n");

		printEatDiagnostics(bm, llogfp, 0, epi_id, 1);
	}

	if (!(_finite(bm->atEcologyModule->tracerFlux[NH3_i])) || !(_finite(
			bm->atEcologyModule->sedFlux[NH3_i]))
			|| !(_finite(
					bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->sedBactIndex].totNTracers[0]]))) {
		/* Check diagnostic terms */
		Call_Diagnostics(bm, EPIFAUNA, llogfp, 1);

		/* Print out each flux */
		PrintFlux(bm, EPIFAUNA, VERTinfo, qnancheck, wcFlux, wcFlux1, wcFlux2,
				wcFlux3, wcFlux4, smFlux, epiFlux, TotFlux, epiFishing, llogfp);

		Textfile_Dump(bm, llogfp);
		quit(
				"Got an QNAN result box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e\n",
				bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux);
	}

	/* Free up the arrays used in this function */
	free1d(initialSedBiomass);
	free1d(initialEpiBiomass);
	free1d(initialWaterBiomass);

}

