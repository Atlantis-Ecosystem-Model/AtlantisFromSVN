/**
 \file
 \brief The main routine calls a subroutine biology(...) with a pointer pBox
 to a C structure Box, which is defined in boxm.h.
 All tracer data are saved in the structure Box.
 \ingroup atecology

 File:		atbiology.c
 Created:	21/9/2004
 Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
 Based on work by Ouyang and Fulton for Port Phillip Bay
 Purpose:	C file for running the ecological models in south east.

 The main routine calls a subroutine biology(...)
 with a pointer pBox to a C structure Box, which is
 defined in boxm.h. All tracer data are saved in
 the structure Box.

 Note:
 1. Some names of variables or subroutines are self-explaining.
 2. In the names or comments, WC means Water Column, Sm Sediment.

 Revisions: 	8/8/2004 Created msebiol.c file from sebiol.c

 14/8/2004 Moved annual events from biology() to Annual_biology()

 15/8/2004 Moved time check routines from biology() to Time_Check(),
 which is called from the main loop in msebm.c

 21/9/2004 Created atbiology.c from msebiol.c. And renamed
 FSL, FSO, FSF, FST and FSG to generic names so apply to
 other models/generic case.
 FSL -> FDC  (Ling -> Demersal_DC_Fish)
 FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 FSF -> FDB  (Flathead -> Demersal_B_Fish)
 FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 FSG -> SHB  (Gummy_Shark -> Shark_B)

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers.

 15/10/2004 Added BML and BFF.

 19/10/2004 Added Prawns

 24/10/2004 Added soft sediments

 26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG

 5/12/2004 Added hemisphere check to TemperatureAtDepth() and option to
 use actual rather than crudely represented temperatures

 7/12/2004 Added Check_Gape()

 19/1/2005 Added Microphytobenthos (MB)

 28/3/2005 Added checks using bm->do_availflag (global flag indicating
 whether this option is on at all) Bioflag[ij] (indicating whether
 the variable is one that may be switched off and so should be set
 to 0.0 non min_pool) and Activeflag[ij] (flag indicating
 whether the variable is active or not) so that can better handle
 groups that aen't active, so that avoid rounding errors in
 backwaters where the 1e-8 min_pools can accumulate through
 advection to be a problem.

 30/3/2005 Added baseline temperature for cases where not using the
 regression and not feeding in temperature time series

 31/3/2005 Redid TemperatureAtDepth() so better use of temperature
 in Q10 calculations rather than just assuming baseline of 15degC
 always

 16/8/2005 Put in default case for all switch statements

 1/9/2005 Added multiple stock structure (horizontal and vertical)

 5/10/2005 Moved Annual_biology() to atannualbiology.c and
 LightProcess(), O2DepthProcess() and TemperatureAtDepth()
 to atbiophysics.c

 14/06/2008 Bec Gorton

 Fixed a bug in AdapDiffMethod. The third loop that transfers values to
 the local pool was overwriting some of the diagnostic values.

 15/6/2008 Bec Gorton
 Caught the goof in the counter for the loop dealing with the
 initialisaiton of the fisheries statistics in AdapDiffMethod()

 16/7/2008 Bec Gorton
 Changed the BioProcess code to store the resulting tracer values straight into
 newwctr and newsedtr instead of Yp. This means Yp is no longer needed.
 This also means that the values of Yp do not need to be copied back to newwctr and
 newsedtr in the main loop.

 18/07/2008 Bec Gorton
 Changing the code within and called by BioProcess to use the temporary data
 stores in the EcologyModule instead of Pool and NetFLUX.

 02-02-2009 Beth Fulton
 Changed the getTimeChange to try to fix the issue of not showing the
 epibenthic or sediment tracer issues.
 Also change the small value to now be called small_num.

 03-02-3009 Bec Gorton
 Added code in AdaptDiffMethod to reset the fishFlux and diagFlux tracer values to zero.
 This means we can always use += when using these tracers.

 14-12-2009 Bec Gorton
 Added additional checking in case the tracer value is infinite. Also removed redundant
 checks on the tracer values in AdapDiffMethod.

 15-12-2009 Bec Gorton
 Trunk merge 1427 - Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.

 29-01-2010 Bec Gorton
 Updated the code to use the renamed harvest library functions. Also reformatted the code.
 **************************************************************************

 Table 1. Summary of Model State Variables.

 Description	Symbol					Units
 ------------------              ------------
 Large phytoplankton				PL	mg N m-3
 Small phytoplankton (pico)		PS	mg N m-3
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
 Pinnipeds                       PIN special
 Reptiles						REP special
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
 Macrozoobenthos shallow			BMS	mg N m-2
 Macrozoobenthos deep			BMD	mg N m-2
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
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include <malloc.h>
#include <sjwlib.h>
#include "atecology.h"
#include "atbiology.h"
#include <atHarvestLib.h>

static void UpdateMortEsts(MSEBoxModel *bm, double dtsz, FILE *llogfp);
static void BioProcess(MSEBoxModel *bm, Box *pBox, FPTYPE dt, FILE *llogfp);
static void AdapDiffMethod(MSEBoxModel *bm, int flagModel, FPTYPE tsz, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localDiagTracers, FPTYPE *localFishTracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE *localDiagFlux, FPTYPE *localFishFlux,FILE *llogfp);

/**
 *
 *	\brief This routine is the main procedure in the ecological module.
 *
 *	It is called by main() in the transport module.
 *
 *	@input	Box	*pBox :  pointer to a Box structure
 *	@input	FPTYPE	t     :  current time  (seconds)
 *	@input	FPTYPE  dt    :  time range
 *	@input	FPTYPE	**Yp  :  vector of pointers to tracers at time t+dt
 *
 */
void Ecology_Box_Biology(MSEBoxModel *bm, Box *pBox, FPTYPE dt, FILE *llogfp) {
	FPTYPE midpoint = pBox->inside.y;

	if (verbose > 0)
		printf("processing box %d\n", pBox->n);

	/* Set current box */
	bm->current_box = pBox->n;

	/* Calculate temperature sensitive parameters of models */
	ParameterQ10(bm, pBox, bm->dayt, 1, 0, pBox->nz - 1, midpoint, wc_id, llogfp);

	/* Calculate  light intensity on surfaces or bottoms of water column cells */
	LightProcess(bm, pBox, llogfp);

	/* Calculate oxygen depth */
	O2DepthProcess(bm, pBox);

	//	/* Update overlap between group and fisheries distributions */
	//	if (bm->flag_fisheries_on) {
	//		Harvest_Update_Habitat_Overlap(bm, pBox->n);
	//	}

	/* Run biological process */
	BioProcess(bm, pBox, dt, llogfp);

	return;
}

/**
 *
 *	\brief This subroutine determines which consumer groups and fisheries
 *	are active, light limitation prevents the primary producers from being
 *	active at night. A 2 indicates no preference, 1 = day and 0 = night.
 *
 */
void BioActive(MSEBoxModel *bm, FILE *llogfp)

{
	int nsp = 0, flag_sp_day = 0, do_anyway = 0;

	if (verbose > 1)
		printf("Activity patterns determined\n");

	if (bm->dt == 86400.0)
		do_anyway = 1;

	for (nsp = 0; nsp < bm->K_num_tot_sp; nsp++) {
		flag_sp_day = (int) (FunctGroupArray[nsp].speciesParams[flagactive_id]);
		if ((flag_sp_day == 2) || (bm->flagday == flag_sp_day) || do_anyway)
			FunctGroupArray[nsp].speciesParams[active_id] = 1;
		else
			FunctGroupArray[nsp].speciesParams[active_id] = 0;
	}

	return;

}

/**
 *	\brief BioProcess
 *
 */
static void BioProcess(MSEBoxModel *bm, Box *pBox, FPTYPE dt, FILE *llogfp) {
	int ij = 0, FlagModel = 0, k = 0, oceanic_only = 0, stopij = 0;
	FPTYPE midpoint = pBox->inside.y;
	FPTYPE sedC = 0, ratioC = 0, next_cell_depth = 0;
	int maxdeep = bm->wcnz;
	int totaldeep = pBox->nz;
	int numwclayer = pBox->nz; /* Number of cells in WC */
	int numsmlayer = pBox->sm.nz; /* Number of cells in Sm */
	FPTYPE *localWCTracers;
	FPTYPE *localSEDTracers;
	FPTYPE *localEPITracers;
	FPTYPE *localWCFlux;
	FPTYPE *localSEDFlux;
	FPTYPE *localEPIFlux;
	FPTYPE *localDiagTracers;
	FPTYPE *localDiagFlux;
	FPTYPE *localFishTracers;
	FPTYPE *localFishFlux;

	/** Allocate storage for the local copies of the tracers and flux values */
	//localWCTracers = (FPTYPE *)malloc(2* numwcvar + numepivar * sizeof(FPTYPE));
	//localWCTracers = AllocInit1DArrayDouble(2* numwcvar + numepivar, 0.0);
//	localWCFlux = AllocInit1DArrayDouble(2* numwcvar + numepivar, 0.0);
//
//	localSEDTracers = AllocInit1DArrayDouble(numwcvar, 0.0);
//	localSEDFlux = AllocInit1DArrayDouble(numwcvar, 0.0);
//
//	localEPITracers = AllocInit1DArrayDouble(numwcvar, 0.0);
//	localEPIFlux = AllocInit1DArrayDouble(numwcvar, 0.0);
//
//	localDiagTracers = AllocInit1DArrayDouble(numdiagvar, 0.0);
//	localDiagFlux = AllocInit1DArrayDouble(numdiagvar, 0.0);
//
//	localFishTracers = AllocInit1DArrayDouble(numfstatvar, 0.0);
//	localFishFlux = AllocInit1DArrayDouble(numfstatvar, 0.0);

	localWCTracers = (FPTYPE *)malloc((2* numwcvar + numepivar) * sizeof(FPTYPE));
	localWCFlux = (FPTYPE *)malloc((2* numwcvar + numepivar) * sizeof(FPTYPE));

	localSEDTracers = (FPTYPE *)malloc(numwcvar * sizeof(FPTYPE));
	localSEDFlux = (FPTYPE *)malloc(numwcvar * sizeof(FPTYPE));

	localEPITracers = (FPTYPE *)malloc(numwcvar * sizeof(FPTYPE));
	localEPIFlux = (FPTYPE *)malloc(numwcvar * sizeof(FPTYPE));

	localDiagTracers = (FPTYPE *)malloc(numdiagvar * sizeof(FPTYPE));
	localDiagFlux = (FPTYPE *)malloc(numdiagvar * sizeof(FPTYPE));

	localFishTracers = (FPTYPE *)malloc(numfstatvar * sizeof(FPTYPE));
	localFishFlux = (FPTYPE *)malloc(numfstatvar * sizeof(FPTYPE));

	//	int den, cohort;
	bm->max_depth = bm->maxwcbotz;

	/** Identify the current box */
	bm->current_box = pBox->n;

	/** Identify current bottom depth */
	current_depth = pBox->botz;

	/** Set extra bioirrigation enhancement to one */
	BioirrigEnh = 1.0;

	/** Set extra bioturbation enhancement to one */
	BioturbEnh = 1.0;

	/** Set maximum depth of detritus */
	DRdepth = bm->boxes[bm->current_box].sm.detdepth;

	/** Reset waterboundary **/
	waterboundary = 0;

	/** Determine local substrate type */
	area_reef = bm->boxes[bm->current_box].reef;
	area_flat = bm->boxes[bm->current_box].flat;
	area_soft = bm->boxes[bm->current_box].soft;
	area_box = bm->boxes[bm->current_box].area;
	eddy_strength = bm->boxes[bm->current_box].eddy;

	/** Initialise catch, discard and bycatch arrays for the box **/
	Harvest_Init_Box_Arrays(bm, bm->current_box, llogfp);

	/** Check for spawning groups **/
	if (bm->current_box == bm->first_box)
		Check_For_Spawning(bm, llogfp);

	/** If in open ocean pelagic only*/
	if (current_depth < bm->max_depth) {
		oceanic_only = 1;
		stopij = -1;
	} else {
		oceanic_only = 0;
		stopij = 0;
	}

	/** Process layers **/
	Susp_Sed = 1.0;
	cell_depth = 0.0;
	next_cell_depth = cell_depth - pBox->dz[numwclayer - 1];

	/** First, process water column layers not in contact with sediment: **/
	/* From top cell to the second last cell in WC */

	FlagModel = 1;

	for (ij = numwclayer - 1; ij > stopij; ij--) {
		if (verbose > 1)
			fprintf(llogfp, "processing water column layer %d\n", ij);

		/* Get layer's physical characteristics */
		bm->current_layer = ij;
		cell_depth = cell_depth - pBox->dz[ij];
		wcLayerThick = pBox->dz[ij];
		bm->cell_vol = pBox->area * pBox->dz[ij];

		assert((_finite(bm->cell_vol)));

		if (!wcLayerThick) {
			fprintf(llogfp, "WARNING box %d layer %d has water depth of %e\n", bm->current_box, bm->current_layer, wcLayerThick);
			wcLayerThick += small_num;
		}

		/* If need be determine depth specific biological parameters */
		if (numwclayer > 1)
			ParameterQ10(bm, pBox, bm->dayt, numwclayer, current_depth, bm->current_layer, midpoint, wc_id, llogfp);

		Harvest_Init_Layer_Arrays(bm, bm->current_box, bm->current_layer, llogfp);

		/* Get sediment depth in case need it for fisheries statistics calculations */
		smLayerThick = -pBox->sm.dz[0];

		/* Give index of amount of suspended sediment in the water column */
		if (oceanic_only || !bm->resuspension || bm->cell_vol / pBox->area > 25)
			Susp_Sed = 1.0;
		else
			Susp_Sed = pBox->stress * pBox->area / bm->cell_vol;

		/* Run Adaptive Difference Method */
		AdapDiffMethod(bm, 1, dt, localWCTracers, localSEDTracers, localEPITracers, localDiagTracers, localFishTracers,
				localWCFlux, localSEDFlux, localEPIFlux, localDiagFlux, localFishFlux, llogfp);

		/* Spawning */
		Vertebrate_Reproduction(bm, ij, maxdeep, totaldeep, numwclayer, localWCTracers, llogfp);

		Invertebrate_Reproduction(bm, localWCTracers, llogfp);

		/* Transfer all the temporary values back to their final locations */
		for (k = 0; k < numwcvar; k++)
			newwctr[bm->current_box][ij][k] = localWCTracers[k]; /* To WC */
		for (k = 0; k < numdiagvar; k++)
			pBox->diagnost[k] = localDiagTracers[k]; /* To diagnostics */
		for (k = 0; k < numfstatvar; k++)
			pBox->fishstat[k] = localFishTracers[k]; /* To fisheries statistics */

	}

	/** Now process sediment layers not in contact with water. **/
	if (!oceanic_only) {
		FlagModel = 2;

		/* Get depth of sediment surface and then
		 if need be determine depth specific biological parameters */
		cell_depth = cell_depth - pBox->dz[0];
		if (numwclayer > 1)
			ParameterQ10(bm, pBox, bm->dayt, numwclayer, current_depth, 0, midpoint, sed_id, llogfp);

		/* From the second top cell to the last cell */
		for (ij = pBox->sm.topk + 1; ij < numsmlayer; ij++) {

			if (verbose > 1)
				fprintf(llogfp, "processing sediment layer ij, %d\n", ij);

			bm->current_layer = ij;
			sporosity = (FPTYPE) pBox->sm.porosity[ij];

			fprintf(llogfp, "sporosity = %.20e\n", sporosity);
			/** Set benthos stimulation of bacteria - compound of current
			 bioturbation levels and sediment porosity effect, the
			 porosity effect is from Fig 7 (bottom plot) in
			 Blackburn, 1987. Microbial food webs in sediments. In:
			 Sleigh (ed), Microbes in the sea. Ellis Horwood:New York. pp 39
			 **/
			sedC = (sporosity - 0.225) / 0.004;
			ratioC = sedC / 193.75;
			if (flagbactstim)
				Bact_stim = bm->boxes[bm->current_box].sm.turbenh * ratioC;
			else
				Bact_stim = 1.0; // Originally introduced while model being balanced

			current_layer_sed = ij;

			/* Run Adaptive Difference Method */
			AdapDiffMethod(bm, 2, dt, localWCTracers, localSEDTracers, localEPITracers, localDiagTracers, localFishTracers,
					localWCFlux, localSEDFlux, localEPIFlux, localDiagFlux, localFishFlux, llogfp);

			/* Transfer all of the values back to the final locations */
			for (k = 0; k < numwcvar; k++)
				newsedtr[bm->current_box][ij - numwclayer][k] = localSEDTracers[k]; /* To WC */
			for (k = 0; k < numdiagvar; k++)
				pBox->diagnost[k] = localDiagTracers[k]; /* To diagnostics */
			for (k = 0; k < numfstatvar; k++)
				pBox->fishstat[k] = localFishTracers[k]; /* To fisheries statistics */
		}

		/** Now process epibenthic layer and adjacent water and sediment layers. **/
		FlagModel = 3;

		/** Get data at the bottom cell in water column **/
		bm->current_layer = 0;
		bm->cell_vol = pBox->area * pBox->dz[bm->current_layer];

		if (verbose > 1)
			fprintf(llogfp, "processing epibenthic layer %d\n", 0);

		/* Get depth of sediment surface and then
		 if need be determine depth specific biological parameters */
		cell_depth = cell_depth - pBox->dz[bm->current_layer];
		if (numwclayer > 1)
			ParameterQ10(bm, pBox, bm->dayt, numwclayer, current_depth, bm->current_layer, midpoint, wc_id, llogfp);

		Harvest_Init_Layer_Arrays(bm, bm->current_box, bm->current_layer, llogfp);

		/** Get data at the top cell in sediment **/
		ij = pBox->sm.topk;
		current_layer_sed = ij;
		sporosity = (FPTYPE) pBox->sm.porosity[ij];

		if (!bm->supplied_stress)
			surf_stress = (FPTYPE) pBox->stress / 1000.0;
		else
			surf_stress = (FPTYPE) pBox->stress;

		/* Note pBox->stress are the surface stresses from the hydrodunamic model
		 and the division by 1000 just gets them into the correct
		 units (i.e. its a unit conversion constant) - based on the
		 same conversion made in the transport model. */
		/*   surf_stress = pBox->stress * pBox->sm.er[ij]; */

		/*  Use this if want to use erosion rate as a measure
		 of stress on the sediment and want absolute consistency
		 with the transport library. If want to use actual
		 hydrodynamic stresses (from hydrodynamic model) then use
		 line above instead. (i.e. surf_stress = (FPTYPE) pBox->stress / 1000) */

		/* Give index of amount of suspended sediment in the water column */
		/* If no resuspension inmodel then this means no nitrifcation potential
		 in the watercolumn sogive a default valueof 1.0 inthat case */
		if (!bm->resuspension)
			Susp_Sed = 1.0;
		else
			Susp_Sed = pBox->stress * pBox->area / bm->cell_vol;

		/** Set benthos stimulation of bacteria - compound of current
		 bioturbation levels and sediment porosity effect, the
		 porosity effect is from Fig 7 (bottom plot) in
		 Blackburn, 1987. Microbial food webs in sediments. In:
		 Sleigh (ed), Microbes in the sea. Ellis Horwood:New York. pp 39*/
		sedC = (sporosity - 0.225) / 0.004;
		ratioC = sedC / 193.75;
		if (flagbactstim)
			Bact_stim = bm->boxes[bm->current_box].sm.turbenh * ratioC;
		else
			Bact_stim = 1.0; // Originally introduced while model being balanced

		/* Get layer thicknesses */
		smLayerThick = -pBox->sm.gridz[1];
		wcLayerThick = -pBox->gridz[0] - (-pBox->gridz[1]);
		/* Use this if get model anomalies with nutrients in water <1m due to epibenthos */
		if (bm->constrain_wc)
			wcLayerThick = max(wcLayerThick, 1.0);

		if (!wcLayerThick) {
			fprintf(llogfp, "WARNING box %d layer %d has water depth of %e\n", bm->current_box, bm->current_layer, wcLayerThick);
			wcLayerThick += small_num;
		}

		if (!smLayerThick) {
			fprintf(llogfp, "WARNING box %d layer %d has sediment depth of %e\n", bm->current_box, bm->current_layer, smLayerThick);
			smLayerThick += small_num;
		}

		/* Run Adaptive Difference Method */
		AdapDiffMethod(bm, 3, dt, localWCTracers, localSEDTracers, localEPITracers, localDiagTracers, localFishTracers,
				localWCFlux, localSEDFlux, localEPIFlux, localDiagFlux, localFishFlux, llogfp);

		/* Spawning */
		Vertebrate_Reproduction(bm, 0, maxdeep, totaldeep, numwclayer, localWCTracers, llogfp);
		Invertebrate_Reproduction(bm, localWCTracers, llogfp);

		/* Transfer all values in localWCTracers and bm->atEcologyModule->localSed to the appropriate variables and
		 reset pointers Y1 and Y2 to newwctr and newsed tr pointing to returned value space
		 (rest straight update stored values) */

		for (ij = 0; ij < numwcvar; ij++) {
			newwctr[bm->current_box][0][ij] = localWCTracers[ij]; /* To bottom cell in WC */
			newsedtr[bm->current_box][0][ij] = localSEDTracers[ij]; /* To top cell in sediment*/
		}

		for (ij = 0; ij < numepivar; ij++) /* To epibenthic variables*/
			pBox->epi[ij] = localEPITracers[ij];
		for (k = 0; k < numdiagvar; k++)
			pBox->diagnost[k] = localDiagTracers[k]; /* To diagnostics */
		for (k = 0; k < numfstatvar; k++)
			pBox->fishstat[k] = localFishTracers[k]; /* To fisheries statistics */
	}

	/* Calculate bioirrigation and bioturbation enhancements */
	Irrig_and_Turb(bm, &BioirrigEnh, &BioturbEnh);

	/* Update bioirrigation and bioturbation enhancement */
	bm->boxes[bm->current_box].sm.irrigenh = BioirrigEnh;
	bm->boxes[bm->current_box].sm.turbenh = BioturbEnh;

	/* Calculate new detrital depth */
	bm->boxes[bm->current_box].sm.detdepth = bm->boxes[bm->current_box].sm.detdepth + Enviro_turb * BioturbEnh / DRdepth * (1.0 - exp(-K_TUR_DEP / (DRdepth
			+ small_num)));

	/* Free up the allocated memory */
	d_free1d(localWCTracers);
	d_free1d(localSEDTracers);
	d_free1d(localEPITracers);
	d_free1d(localWCFlux);
	d_free1d(localSEDFlux);
	d_free1d(localEPIFlux);
	d_free1d(localDiagFlux);
	d_free1d(localDiagTracers);
	d_free1d(localFishFlux);
	d_free1d(localFishTracers);

	return;
}

/**
 * \brief Find the most unstable variable and its maximum change rate.
 *
 *
 **/
static void getMaxChange(MSEBoxModel *bm, FPTYPE *tracerArray, FPTYPE *fluxArray, int numVariables, int offset, FPTYPE del, FPTYPE *max_del,
		int *ind_unstable_var, FILE *llogfp) {
	int ij;

	for (ij = 0; ij < numVariables; ij++) {
		//fprintf(llogfp, "tracerArray[ij] = %e, flux = %e\n", tracerArray[ij], fluxArray[ij]);
		//printf("tracerArray[ij] = %e, flux = %e\n", tracerArray[ij], fluxArray[ij]);

		/* List fluxs and pools of every variable */
		if (bm->ecotest == 5)
			fprintf(llogfp, "Box: %d-%d (it_count: %d) Vari ij: %d (%s) has Netflux %e and local pool is %e\n", bm->current_box, bm->current_layer, it_count,
					ij, Varname[ij + offset], fluxArray[ij], tracerArray[ij]);

		/* Find the most unstable variable and its maximum change rate */
		if ((Tolflag[ij + offset] == 1) && (tracerArray[ij] > 0.01)) {
			del = fabs(fluxArray[ij] / tracerArray[ij]);
		}

		if (del > *max_del) {
			*max_del = del;
			*ind_unstable_var = ij;
		}
	}
}

/**
 * \brief Get the time change.
 *
 *	Find the max change in the water column, sediment and/or epibenthic tracers/fluxes.
 *
 *	The time change is returned in the dtsz variable and the time_left variable will
 *	be the time left.
 *
 *	The time step is dependant on the maximum change in the tracers as returned
 *	by getMaxChange().
 *
 *	The doWC, doSed and doEpi specify is the water column, sediment layer
 *	and/or epibenthic layers are checked.
 *
 *
 */
static void getTimeChange(MSEBoxModel *bm, FILE *llogfp, int doWC, int doSed, int doEpi, FPTYPE *dtsz, FPTYPE *time_left, FPTYPE *localWCTracers,
		FPTYPE *localSEDTracers, FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux) {
	FPTYPE maxTracer_del, maxSed_del, maxEpi_del;
	int tracer_ind_unstable_var, sed_ind_unstable_var, epi_ind_unstable_var;
	FPTYPE fluxValue = 0.0, tracerValue = 0.0;
	FPTYPE del, max_del;
	FPTYPE old_time_left;
	int ind_unstable_var;
	int offset_int;

	/* Check integration results */
	del = RelTol / *dtsz;
	max_del = del;
	maxTracer_del = max_del;
	maxSed_del = max_del;
	maxEpi_del = max_del;

	if (doWC == TRUE) {
		/* Get the max change in the tracer variables */
		getMaxChange(bm, localWCTracers, localWCFlux, bm->ntracer, 0, del, &maxTracer_del, &tracer_ind_unstable_var, llogfp);
		offset_int = 0;
		if (maxTracer_del > max_del) {
			max_del = maxTracer_del;
			ind_unstable_var = tracer_ind_unstable_var;
			tracerValue = localWCTracers[ind_unstable_var];
			fluxValue = localWCFlux[ind_unstable_var];
		}
	}
	if (doSed == TRUE) {
		/* Get the max change in the sediment variables */
		getMaxChange(bm, localSEDTracers, localSEDFlux, bm->ntracer, bm->ntracer, del, &maxSed_del, &sed_ind_unstable_var, llogfp);
		offset_int = bm->ntracer;
		if (maxSed_del > max_del) {
			max_del = maxSed_del;
			ind_unstable_var = sed_ind_unstable_var;
			tracerValue = localSEDTracers[ind_unstable_var];
			fluxValue = localSEDFlux[ind_unstable_var];
		}
	}

	if (doEpi == TRUE) {
		/* Get the max change in the epibenthic variables */
		getMaxChange(bm, localEPITracers, localEPIFlux, bm->nepi, 2* bm ->ntracer, del, &maxEpi_del, &epi_ind_unstable_var, llogfp);
		offset_int = 2 * bm->ntracer;
		if (maxEpi_del > max_del) {
			max_del = maxEpi_del;
			ind_unstable_var = epi_ind_unstable_var;
			tracerValue = localEPITracers[ind_unstable_var];
			fluxValue = localEPIFlux[ind_unstable_var];
		}
	}
//
//	fprintf(llogfp, "tracerValue = %e, fluxValue = %e\n", tracerValue, fluxValue);
//	printf("tracerValue = %e, fluxValue = %e\n", tracerValue, fluxValue);

	/* Set a new time step size */
	*dtsz = RelTol / max_del;

	/* Check if the new step size (unit: second) is too small_num, or not. */
	/* minimum time step reduced */
	if (*dtsz < 0.1) {
		fprintf(llogfp, "Time step size %e (seconds) is too small.\n", *dtsz);

		fprintf(llogfp, "Time: %e The UNstable vari. %d is %s (offset: %d %s), its  Pool = %g, Netflux =%g on day: %e in box: %d layer %d\n", bm->dayt,
				ind_unstable_var, Varname[ind_unstable_var + offset_int], offset_int, Varname[ind_unstable_var], tracerValue, fluxValue, bm->dayt,
				bm->current_box, bm->current_layer);

		printf("Time: %e The UNstable vari. %d is %s (offset: %d %s), its  Pool = %g, Netflux =%g on day: %e in box: %d layer %d\n", bm->dayt,
				ind_unstable_var, Varname[ind_unstable_var + offset_int], offset_int, Varname[ind_unstable_var], tracerValue, fluxValue, bm->dayt,
				bm->current_box, bm->current_layer);

		fflush(llogfp);
		Textfile_Dump(bm, llogfp);

		/* This quit is broken go for something simpler
		 quit("Time step size %e (seconds) is too small due to UNstable vari. %s in box %d-%d\n",
		 *dtsz, Varname[ind_unstable_var].name, bm->current_box, bm->current_layer);
		 */
		quit(" ");
	}

	/* deduct the time left (if <0.1 second remaining include it also) */
	old_time_left = *time_left;
	*time_left = *time_left - *dtsz;
	if (*time_left < 0.1) {
		*dtsz = old_time_left;
		*time_left = 0.0;
	}
	fprintf(llogfp, "*time_left = %e\n", *time_left);
}
/**
 * \brief Dynamic integeration - use one-step method to integrate all dynamic
 *	variables
 *
 *	Integrate the specified tracerArray and fluxArray numVariables variables.
 *	The offset indicates the offset of these variables in the Activeflag, Tolflag
 *	and Bioflag arrays.
 *
 *
 */
static void DynamicIntegration(MSEBoxModel *bm, FPTYPE *tracerArray, FPTYPE *fluxArray, int numVariables, int offset, FPTYPE tsz, FPTYPE dtsz, FILE *llogfp) {
	int ij;
	FPTYPE old_local_pool;
	FPTYPE dtstep, startval;

	/** Dynamic integration **/
	/* Use one-step method to integrate all dynamic variables */
	for (ij = 0; ij < numVariables; ij++) {

		/* Check for those groups notactive */
		if (bm->do_availflag && Bioflag[offset + ij]) {

			if (!Activeflag[offset + ij]) {
				/* Checkif non-zero flux */
				if (fluxArray[ij] != 0) {
					quit("Non-zero flux of %s in box %d layer %d on day %e, it_count = %d\n", Varname[ij], bm->current_box, bm->current_layer, bm->dayt,
							it_count);
				}
				/* Reset pool */
				tracerArray[ij] = 0.0;
				/* Skip to next variable */
				continue;
			}
		}

		/* Do once per day first */
		old_local_pool = tracerArray[ij];
		if (it_count == 1) {
			if (Tolflag[offset + ij] >= 2) {

				startval = tracerArray[ij];

				tracerArray[ij] = tracerArray[ij] + fluxArray[ij] * tsz;
				dtstep = tsz;

				/*
				 if(ij == FunctGroupArray[REP_id].NumsTracers[9]){
				 fprintf(llogfp,"Time: %e, box%d-%d %s REP nums: %e, start: %e, flux: %e\n",
				 bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, tracerArray[ij], startval, fluxArray[ij]*tsz);
				 }
				 */
			}
		}

		/* Do sensitive ones that are used to determine adaptive times step */
		if (Tolflag[offset + ij] < 2) {
			tracerArray[ij] = tracerArray[ij] + fluxArray[ij] * dtsz;
			dtstep = dtsz;
		}

		if (!(_finite(tracerArray[ij]))) {
			fprintf(llogfp, "day: %e, box: %d, layer: %d %s localpool set to: %e (old_pool: %e, flux: %e, dt: %e)\n", bm->dayt, bm->current_box,
					bm->current_layer, Varname[ij], tracerArray[ij], old_local_pool, fluxArray[ij], dtstep);
		}

		/* If pool is less than minimum value then set it to the minimum value */
		if (tracerArray[ij] < bm->min_pool) {

			if (!bm->do_availflag || !Bioflag[offset + ij] || (bm->do_availflag && Bioflag[offset + ij] && Activeflag[offset + ij])) {
				if ((Tolflag[offset + ij] > 0) && (Tolflag[offset + ij] < 3))
					tracerArray[ij] = bm->min_pool; // Most pools just bounded below by minpool
				else if (Tolflag[offset + ij] == 3)
					tracerArray[ij] = bm->min_pool / 100000000.0;
				/* Vertebrate densities and carrion (discards) should be able to reach zero, but due to divide by
				 zero issues elsewhere in the code pull them up a wee bit short of zero */
			}
		}

		if (!Tolflag[offset + ij] && !Fluxflag[offset + ij]) {
			if (tracerArray[ij] < 0)
				tracerArray[ij] = bm->min_pool;
		}

		/*Check the tracers */
		if (!(_finite(fluxArray[ij])) || !(_finite(tracerArray[ij]))) {
			quit("day %e, box %d-%d %s: local_pool:%.10f, netflux:%.10f, (it_count %d, old_pool: %e, flux: %e, dt: %e)\n", bm->dayt, bm->current_box,
					bm->current_layer, Varname[ij], tracerArray[ij], fluxArray[ij], it_count, old_local_pool, fluxArray[ij], dtstep);
		}
	}
}
/**
 *	\brief Set the localWCTracers and bm->atEcologyModule->tracerFlux values.
 *
 */
static void setTracerArray(MSEBoxModel *bm, FPTYPE *localWCTracers, FPTYPE *localWCFlux) {
	int i;

	for (i = 0; i < bm->ntracer; i++) {

		/* If this is a diagnostic tracer then set to 0 - this means the values written to the output files is
		 * actually the flux in this timestep
		 */
		if (Fluxflag[i] == 1)
			localWCTracers[i] = 0.0;
		else
			localWCTracers[i] = bm->boxes[bm->current_box].tr[bm->current_layer][i];

		if (!(_finite(localWCTracers[i]))) {
			quit("setTracerArray - day: %e, box: %d, layer: %d %s localpool set to: %e.\n", bm->dayt, bm->current_box, bm->current_layer, Varname[i],
					localWCTracers[i]);
		}

		localWCFlux[i] = 0;
	}
}
/**
 *	\brief Set the bm->atEcologyModule->localSed and bm->atEcologyModule->sedFlux values.
 *
 **/
static void setSedimentArray(MSEBoxModel *bm, FPTYPE *localTracers, FPTYPE *localFlux) {
	int i;
	for (i = 0; i < bm->ntracer; i++) {
		if (Fluxflag[i + bm->ntracer] == 1)
			localTracers[i] = 0.0;
		else
			localTracers[i] = bm->boxes[bm->current_box].sm.tr[bm->current_layer][i];
		localFlux[i] = 0;

		if (!(_finite(localTracers[i]))) {
			quit("setSedimentArray - day: %e, box: %d, layer: %d %s localpool set to: %e.\n", bm->dayt, bm->current_box, bm->current_layer, Varname[i],
					localTracers[i]);
		}

	}
}
/**
 *	\brief Set the bm->atEcologyModule->localEpi and bm->atEcologyModule->epiFlux values.
 *
 */
static void setEpiArray(MSEBoxModel *bm, FPTYPE *localTracers, FPTYPE *localFlux) {
	int i;
	for (i = 0; i < bm->nepi; i++) {
		if (Fluxflag[i + 2* bm ->ntracer] == 1)
			localTracers[i] = 0.0;
		else
			localTracers[i] = bm->boxes[bm->current_box].epi[i];
		localFlux[i] = 0;

		if (!(_finite(localTracers[i]))) {
			quit("setEpiArray - day: %e, box: %d, layer: %d %s localpool set to: %e.\n", bm->dayt, bm->current_box, bm->current_layer, Varname[i],
					localTracers[i]);
		}

	}
}
/**
 *	\brief Set the localDiagTracers and localDiagFlux values.
 *
 */
static void setDiagArray(MSEBoxModel *bm, FPTYPE *localTracers, FPTYPE *localFlux) {
	int i;
	for (i = 0; i < bm->ndiag; i++) {
		if ((DiagFluxflag[i] == 1) || (bm->flagday && (!DiagFluxflag[i]) && (bm->current_layer > (bm->boxes[bm->current_box].nz - 2))))
			localTracers[i] = 0.0;
		else
			localTracers[i] = bm->boxes[bm->current_box].diagnost[i];
		localFlux[i] = 0;
	}
}
/**
 *	\brief Set the localFishTracers and localFishFlux values.
 *
 */
static void setFishStatArray(MSEBoxModel *bm, FPTYPE *localTracers, FPTYPE *localFlux) {
	int i;
	for (i = 0; i < bm->nfstat; i++) {
		localTracers[i] = bm->boxes[bm->current_box].fishstat[i];
		localFlux[i] = 0;
	}
}
/**
 *	\brief Check the tracer values in localWCTracers and
 *	bm->boxes[bm->current_box].tr[bm->current_layer].
 *
 *	If any values in either of these two arrays are not finite then an error
 *	message is written to the log file.
 *
 */
static void checkTracerValues(MSEBoxModel *bm, FPTYPE *localTracer, FILE *llogfp) {
	int i;
	for (i = 0; i < bm->ntracer; i++)
		if (!(_finite(localTracer[i])) || !(_finite(bm->boxes[bm->current_box].tr[bm->current_layer][i])))
			fprintf(llogfp, "day %e, box %d-%d %s (%d) starts:%.10f (%.16f)\n", bm->dayt, bm->current_box, bm->current_layer, Varname[i], i, localTracer[i],
					bm->boxes[bm->current_box].tr[bm->current_layer][i]);
}
/**
 *	\brief Check the tracer values in bm->atEcologyModule->localSed and
 *	bm->boxes[bm->current_box].sm.tr[bm->current_layer]
 *
 *	If any values in either of these two arrays are not finite then an error
 *	message is written to the log file.
 *
 */
static void checkSedimentValues(MSEBoxModel *bm, FPTYPE *localTracer, FILE *llogfp) {
	int i;

	for (i = 0; i < bm->ntracer; i++)
		if (!(_finite(localTracer[i])) || !(_finite(bm->boxes[bm->current_box].sm.tr[bm->current_layer][i])))
			fprintf(llogfp, "day %e, box %d-%d %s (%d) starts:%.10f (%.16f)\n", bm->dayt, bm->current_box, bm->current_layer, Varname[i], i, localTracer[i],
					bm->boxes[bm->current_box].sm.tr[bm->current_layer][i]);
}
/**
 *	\brief Check the tracer values in bm->atEcologyModule->localEpi and
 *	bm->boxes[bm->current_box].epi
 *
 *	If any values in either of these two arrays are not finite then an error
 *	message is written to the log file.
 *
 */
static void checkEpiValues(MSEBoxModel *bm, FPTYPE *localTracer, FILE *llogfp) {
	int i;

	for (i = 0; i < bm->nepi; i++)
		if (!(_finite(localTracer[i])) || !(_finite(bm->boxes[bm->current_box].epi[i])))
			fprintf(llogfp, "day %e, box %d-%d %s (%d) starts:%.10f (%.16f)\n", bm->dayt, bm->current_box, bm->current_layer, Varname[i], i, localTracer[i],
					bm->boxes[bm->current_box].epi[i]);
}
/**
 *	\brief Diagnostic integration. Use one-step method to integrate all diagnostic variables
 *
 */
static void IntegrateDynamicVariables(MSEBoxModel *bm, FPTYPE *tracerArray, FPTYPE *fluxArray, int numVariables, int offset, FPTYPE tsz, FPTYPE dtsz) {
	int i;

	for (i = 0; i < numVariables; i++) {
		/* Check for those groups notactive */
		if (bm->do_availflag && DiagBioflag[i + offset])
			if (!DiagActiveflag[i + offset])
				/* Skip to next variable */
				continue;

		/* Do once per day first */
		if (it_count == 1)
			if (DiagTolflag[i + offset] >= 2)
				tracerArray[i] = tracerArray[i] + fluxArray[i] * tsz;

		/* Do finer scale ones */
		if (DiagTolflag[i + offset] < 2)
			tracerArray[i] = tracerArray[i] + fluxArray[i] * dtsz;
	}
}

/**
 *
 *	\brief The time-step size controlling routine. This routine calls models of
 *	water-column, sediment or epibenthos and then determines a time step
 *	size to retain model stability.
 *
 *	This routine numerically integrates the dynamic model over 1 time step.
 *	An adaptive one-step difference method is used.
 *
 *	The ecologyModule structure is used to store the temporary tracer and
 *	flux values. The final values are then copied back to the final destinations
 *	in BioProcess after this function is called.
 *
 *	Inputs:
 *		FlagModel:	Flag of three ecological models,
 *		tsz:		Time step size,
 *		maxdeep:   Maximum number of water column layers in the model
 *		totaldeep: Maximum number of water column layers in this box
 *
 */
static void AdapDiffMethod(MSEBoxModel *bm, int flagModel, FPTYPE tsz, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localDiagTracers, FPTYPE *localFishTracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE *localDiagFlux,
		FPTYPE *localFishFlux, FILE *llogfp) {
	FPTYPE dtsz = 0, time_left = 0, old_time_left = 0;
	FPTYPE dzz = 0, numsec = 86400.0;
	int i;

	if (verbose > 1) {
		printf("Doing adaptive timestep for box: %d, layer %d (Water Column(\n", bm->current_box, bm->current_layer);
		fprintf(llogfp, "\nDoing adaptive timestep for box: %d, layer %d (Water Column(\n", bm->current_box, bm->current_layer);
	}

	/* Initialize adaptive time step dtsz, time_left*/
	dtsz = tsz;
	time_left = dtsz;
	old_time_left = time_left;

	/* Assign initial values to local vectors in EcologyModule and check the tracer values.
	 * This set the bm->atEcologyModule tracer array to the tracer values stored in the
	 * bm->boxes.tr arrays. In effect these are the values that were calculated at the
	 * end of the previous time step.
	 */
	setTracerArray(bm, localWCTracers, localWCFlux);

	if (flagModel > 1) {
		setSedimentArray(bm, localSEDTracers, localSEDFlux);
	}
	if (flagModel > 2) {
		setEpiArray(bm, localEPITracers, localEPIFlux);
		/** Get NO3 & NH3 values from atmosphare on the surface cell **/
		dzz = bm->boxes[bm->current_box].dz[0];
		if (dzz != 0.0) {
			localWCTracers[NO3_i] = localWCTracers[NO3_i] + 0.685 / dzz * tsz / numsec;
			localWCTracers[NH3_i] = localWCTracers[NH3_i] + 0.685 / dzz * tsz / numsec;
		}
	}

	setDiagArray(bm, localDiagTracers, localDiagFlux);
	setFishStatArray(bm, localFishTracers, localFishFlux);

	it_count = 0;

	/* Loop for testing model results */
	while (time_left > 0) {
		it_count = it_count + 1;

		/* Check the tracer values */
		checkTracerValues(bm, localWCTracers, llogfp);
		if (flagModel > 1)
			checkSedimentValues(bm, localSEDTracers, llogfp);

		if (flagModel > 2) {
			checkEpiValues(bm, localEPITracers, llogfp);
		}

		/* Run the box and get the next time step */
		switch (flagModel) {
		case 1:

			WaterColumnBox(bm, dtsz, localWCTracers, localSEDTracers, localEPITracers, localDiagTracers, localFishTracers,
					localWCFlux, localSEDFlux, localEPIFlux, localDiagFlux, localFishFlux, llogfp);
			getTimeChange(bm, llogfp, TRUE, FALSE, FALSE, &dtsz, &time_left, localWCTracers, localSEDTracers, localEPITracers, localWCFlux, localSEDFlux,
					localEPIFlux);
			break;
		case 2:
			SedimentBox(bm, dtsz, localWCTracers, localSEDTracers, localEPITracers, localDiagTracers, localFishTracers,
					localWCFlux, localSEDFlux, localEPIFlux, localDiagFlux, localFishFlux, llogfp);
			getTimeChange(bm, llogfp, TRUE, TRUE, FALSE, &dtsz, &time_left, localWCTracers, localSEDTracers, localEPITracers, localWCFlux, localSEDFlux,
					localEPIFlux);
			break;
		case 3:
			EpibenthicBox(bm, dtsz, localWCTracers, localSEDTracers, localEPITracers, localDiagTracers, localFishTracers,
					localWCFlux, localSEDFlux, localEPIFlux, localDiagFlux, localFishFlux, llogfp);
			for (i = 0; i < bm->nepi; i++) {
				fprintf(llogfp, "localEPITracers[i] = %e, localEPIFlux[i] = %e\n", localEPITracers[i], localEPIFlux[i]);
			}
			getTimeChange(bm, llogfp, TRUE, TRUE, TRUE, &dtsz, &time_left, localWCTracers, localSEDTracers, localEPITracers, localWCFlux, localSEDFlux,
					localEPIFlux);
			break;
		default:
			quit("FlagModel %d not recognised in AdapDiffMethod\n", flagModel);
		}

		if (verbose > 1)
			fprintf(llogfp, "dtsz: %e, time_left: %e\n", dtsz, time_left);

		/** Update mortality estimates */
		UpdateMortEsts(bm, dtsz, llogfp);

		/** Dynamic variable integration **/
		switch (flagModel) {
		case 1:
			DynamicIntegration(bm, localWCTracers, localWCFlux, bm->ntracer, 0, tsz, dtsz, llogfp);
			break;
		case 2:
			DynamicIntegration(bm, localSEDTracers, localSEDFlux, bm->ntracer, bm->ntracer, tsz, dtsz, llogfp);
			break;
		case 3:
			DynamicIntegration(bm, localWCTracers, localWCFlux, bm->ntracer, 0, tsz, dtsz, llogfp);
			DynamicIntegration(bm, localSEDTracers, localSEDFlux, bm->ntracer, bm->ntracer, tsz, dtsz, llogfp);
			DynamicIntegration(bm, localEPITracers, localEPIFlux, bm->nepi, 2 * bm->ntracer, tsz, dtsz, llogfp);

			break;
		}

		/** Diagnostic integration **/
		IntegrateDynamicVariables(bm, localDiagTracers, localDiagFlux, numdiagvar, 0, tsz, dtsz);
		IntegrateDynamicVariables(bm, localFishTracers, localFishFlux, numfstatvar, numdiagvar, tsz, dtsz);

		/* setup dtsz for next iteration */
		if (time_left > 100.0)
			dtsz = time_left;

		/* Degugging aids */
		if (bm->ecotest == 5) {
			quit("One iteration done. Current time_left is %e\n", time_left);
		}
		/* Reset the fishFlux and diagFlux tracer values to zero */
		for (i = 0; i < numdiagvar; i++)
			localDiagFlux[i] = 0.0;
		for (i = 0; i < numfstatvar; i++)
			localFishFlux[i] = 0.0;

		/* Reset the fishFlux and diagFlux tracer values to zero */
		for (i = 0; i < bm->ndiag; i++) {
			localDiagFlux[i] = 0.0;
		}
		for (i = 0; i < numfstatvar; i++)
			localFishFlux[i] = 0.0;

	} /* End of while loop */

	if (bm->debug_it)
		fprintf(llogfp, "Time: %e, box:%d-%d it_count: %d\n", bm->dayt, bm->current_box, bm->current_layer, it_count);

	return;
}

/**
 *	\brief Updating of the predation per predator
 *
 */

void UpdateMortEsts(MSEBoxModel *bm, double dtsz, FILE *llogfp) {
	int prey = 0, pred = 0;

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if ((FunctGroupArray[prey].isOncePerDt == TRUE) && (it_count == 1)) {
			for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
				/* Add the current entry to the cumulative total - correcting for the period of time
				 the mortality has been calculated for (in most cases one time step, but in some it
				 will be one adaptive time step)

				 Also reset for next iteration.
				 */
				bm->calcMnumPerPred[prey][pred][expect_id] += (bm->calcMnumPerPred[prey][pred][current_id] * bm->dt);

				/*
				 if(pred == FVS_id)
				 fprintf(llogfp,"Time: %e, box: %d-%d, it_count: %d, calcM-%s by %s expect: %e, adding %e (current: %e, dt: %e)\n",
				 bm->dayt, bm->current_box, bm->current_layer, it_count, bm->spNAME[prey], bm->spNAME[pred], bm->calcMnumPerPred[prey][pred][expect_id], bm->calcMnumPerPred[prey][pred][current_id] * bm->dt, bm->calcMnumPerPred[prey][pred][current_id], bm->dt);
				 */
				bm->calcMnumPerPred[prey][pred][current_id] = 0;

			}
			/* Update the linear mortality, quad mortality and mortality due to explict birds and mammals */
			bm->calcMLinearMort[prey][expect_id] += bm->calcMLinearMort[prey][current_id] * bm->dt;
			bm->calcMQuadMort[prey][expect_id] += bm->calcMQuadMort[prey][current_id] * bm->dt;
			bm->calcMPredMort[prey][expect_id] += bm->calcMPredMort[prey][current_id] * bm->dt;

			bm->calcMLinearMort[prey][current_id] = 0;
			bm->calcMQuadMort[prey][current_id] = 0;
			bm->calcMPredMort[prey][current_id] = 0;

			/* Add a check to make sure things balance */
			//            if(abs(total - bm->calcMnum[prey][expect_id]) > small_num){
			//                fprintf(llogfp, "species = %s, calcMnum = %e, total = %e\n", FunctGroupArray[prey].groupCode, bm->calcMnum[prey][expect_id], total);
			//
			//
			//                for(pred=0; pred<bm->K_num_tot_sp; pred++){
			//                    fprintf(llogfp, "bm->calcMnumPerPred[%d][%d][expect_id] = %e\n", prey, pred, bm->calcMnumPerPred[prey][pred][expect_id]);
			//                }
			//            }

			bm->calcMnum[prey][expect_id] += bm->calcMnum[prey][current_id] * bm->dt;
			bm->calcMnum[prey][current_id] = 0;
			bm->calcFnum[prey][expect_id] += bm->calcFnum[prey][current_id] * bm->dt;
			bm->calcFnum[prey][current_id] = 0;
		} else {
			for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
				bm->calcMnumPerPred[prey][pred][expect_id] += bm->calcMnumPerPred[prey][pred][current_id] * dtsz;
				//total += bm->calcMnumPerPred[prey][pred][expect_id];
				/*
				 if(pred == BMSguild_id)
				 fprintf(llogfp,"Time: %e, box: %d-%d, it_count: %d, calcM-%s by %s expect: %e, adding %e (current: %e, dt: %e)\n",
				 bm->dayt, bm->current_box, bm->current_layer, it_count, bm->spNAME[prey], bm->spNAME[pred], bm->calcMnumPerPred[prey][pred][expect_id], bm->calcMnumPerPred[prey][pred][current_id] * dtsz, bm->calcMnumPerPred[prey][pred][current_id], dtsz);
				 */
				bm->calcMnumPerPred[prey][pred][current_id] = 0;
			}

			bm->calcMLinearMort[prey][current_id] = 0;
			bm->calcMQuadMort[prey][current_id] = 0;
			bm->calcMPredMort[prey][current_id] = 0;

			//			/* Add a check to make sure things balance */
			//			if(it_count == 1){
			//                if(abs(total - bm->calcMnum[prey][expect_id]) > small_num){
			//                    fprintf(llogfp, "species = %s, calcMnum = %e, total = %e\n", FunctGroupArray[prey].groupCode, bm->calcMnum[prey][expect_id], total);
			//                    fprintf(llogfp, "bm->calcMnum[prey][current_id] = %e\n", bm->calcMnum[prey][current_id]);
			//
			//
			//                    for(pred=0; pred<bm->K_num_tot_sp; pred++){
			//                        fprintf(llogfp, "bm->calcMnumPerPred[%d][%d][expect_id] = %e\n", prey, pred, bm->calcMnumPerPred[prey][pred][expect_id]);
			//                    }
			//
			//                }
			//			}

			bm->calcMnum[prey][expect_id] += bm->calcMnum[prey][current_id] * dtsz;
			bm->calcMnum[prey][current_id] = 0;
			if (it_count == 1) { /* Fishing only done once per timestep */
				bm->calcFnum[prey][expect_id] += bm->calcFnum[prey][current_id] * bm->dt;
				bm->calcFnum[prey][current_id] = 0;
			}
		}
	}

	/**
	 fprintf(llogfp,"Time: %e ", bm->dayt);
	 for(pred=0; pred<bm->K_num_tot_sp; pred++){
	 fprintf(llogfp,"%s ",FunctGroupArray[pred].groupCode);
	 }
	 fprintf(llogfp,"\n");
	 for(prey=0; prey<bm->K_num_tot_sp; prey++){
	 fprintf(llogfp,"%s ",FunctGroupArray[prey].groupCode);
	 for(pred=0; pred<bm->K_num_tot_sp; pred++){
	 fprintf(llogfp,"%e ", bm->calcMnumPerPred[prey][pred][expect_id]);
	 }
	 fprintf(llogfp,"\n");
	 }
	 fprintf(llogfp,"\n");
	 **/
	return;
}
