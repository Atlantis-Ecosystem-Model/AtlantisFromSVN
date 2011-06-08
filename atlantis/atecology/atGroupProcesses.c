/**
 *	\brief The process functions for each of the functional group types.
 *	\ingroup atecology
 *
 *
 *	28-01-2008 Bec Gorton
 *	Changed the calls to Oxygen to always use the relevant species parameters as these are now always loaded.
 *	Conversion to XML code sets values to 0 for all relevant groups before overwriting with values found in the
 *	original input file. The results should be the same just more generic.
 *
 * 	02-02-2009 Beth Fulton
 *	Changed the calcMnumPerPred calculations in the FilterFeeder process function to add the
 *	amount grazed to the current calcMnumPerPred value.
 *	Also change the variable called small to small_num.
 *
 * 	03-03-2009 Bec Gorton
 * 	Added the process function for the DR, DL and DC groups.
 *
 *	10-06-2009 Bec Gorton
 *	Added the seagrass invertebrate group.
 *
 *	15-06-2009 Bec Gorton
 *	Added EPLANT values to the input files for invertebrates.
 *
 *	07-09-2009 Bec Gorton
 *	Added the additional linkageMortality values to the rate of change equations.
 *	Also changed some of the loss debug values to sum the lost biomass values together.
 *
 *	14-12-2009 Bec Gorton
 *	As the mindepth_id and maxdepth_id values are now used by all functional groups - these are no longer multipled by -1 when they are
 *	read in. This mean't the Epibenthic_Invert_Process code had to be changed to multiple the min and max depths by -1 when they are
 *	compared to the depth of the current layer.
 *
 *	29-01-2010 Bec Gorton
 *	Updated code to correctly calculate the mortality values.
 *
 *	26-02-2010 Bec Gorton
 *	Got rid of the atEcologyModule and moved all variables in this structure into the BoxLayerValues structure.
 *	Also moved the debug, detritus and nutrient arrays out of the box model and into the BoxLayerValues structure as well.
 *
 *	8-04-2010 Bec Gorton
 *	Changed the group process functions to use the new Ecology_Get_Species_LMort function
 * 	to get the linear mortality of a group - this function will calculate apply any scaling that should occur.
 *
 * 	10-05-2010 Bec Gorton
 * 	Got rid of the Ecology_Get_Species_LMort function. These calculation are now done in ParameterQ10.
 *
 *
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <atecology.h>

/**
 \file
 \brief The invertebrate process and rate of change functions.



 Zooplankton Grazing:

 The underlying grazing function is Holling Type 2, or hyperbolic, in form.
 This function is specified by two parameters: the maximum specific clearance
 rate, C, and the maximum ingestion rate. However, the maximum ingestion rate
 in the model is related to the grazer's maximum growth rate mum by a
 constant growth efficiency, E. The simplest case occurs for the small
 zooplankton, which feed on only one food type:

 Large zooplankton. These are crustacea (e.g. krill) and other large non-gelatinous plankton.

 Mesozooplankton. These feed on large phytoplankton, PL



 **/

static void Update_Detritus(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int processType, int guild, int processGuild, int cohort) {
	switch (processType) {

	case WC:
		FunctGroupArray[pelagicBactIndex].processProps[0].preyEaten[wc_id] += GRAZEinfo[pelagicBactIndex][wc_id];
		bm->calcMnumPerPred[pelagicBactIndex][guild][current_id] += (GRAZEinfo[pelagicBactIndex][wc_id]* bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[guild].habitatCoeffs[WC]);

		boxLayerInfo->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
		boxLayerInfo->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];

		boxLayerInfo->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
		boxLayerInfo->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL + FunctGroupArray[guild].processProps[cohort].lysis;
		boxLayerInfo->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;


//		fprintf(bm->logFile, "After %s bm->NutsProd[wc_id][NH_id] = %e\n", FunctGroupArray[guild].groupCode,
//						boxLayerInfo->NutsProd[wc_id][NH_id]);

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {

			FunctGroupArray[pelagicBactIndex].processProps[0].preyEatenGlobal[wc_id][wc_id] += GRAZEinfo[pelagicBactIndex][wc_id];
			boxLayerInfo->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
			boxLayerInfo->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];
			boxLayerInfo->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			boxLayerInfo->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			boxLayerInfo->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		break;
	case SED:

		FunctGroupArray[SedBactIndex].processProps[0].preyEaten[sed_id] += GRAZEinfo[SedBactIndex][sed_id];
		bm->calcMnumPerPred[SedBactIndex][guild][current_id] += (GRAZEinfo[SedBactIndex][sed_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[guild].habitatCoeffs[SED]);
		boxLayerInfo->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[RefDetIndex][sed_id];
		boxLayerInfo->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[LabDetIndex][sed_id];
		boxLayerInfo->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;// + FunctGroupArray[guild].processProps[cohort].lysis;
		boxLayerInfo->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
		boxLayerInfo->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
			/* Update global fluxes */
			FunctGroupArray[SedBactIndex].processProps[0].preyEatenGlobal[processType][sed_id] += GRAZEinfo[SedBactIndex][sed_id];
			boxLayerInfo->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[RefDetIndex][sed_id];
			boxLayerInfo->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[LabDetIndex][sed_id];
			boxLayerInfo->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			boxLayerInfo->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			boxLayerInfo->NutsProdGlobal[sed_id][sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		break;
	case EPIFAUNA:

		FunctGroupArray[pelagicBactIndex].processProps[0].preyEaten[wc_id] += (GRAZEinfo[pelagicBactIndex][wc_id]  * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[guild].habitatCoeffs[WC]);
		FunctGroupArray[SedBactIndex].processProps[0].preyEaten[sed_id] += (GRAZEinfo[SedBactIndex][sed_id]  * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[guild].habitatCoeffs[SED]);

		bm->calcMnumPerPred[pelagicBactIndex][guild][current_id] += GRAZEinfo[pelagicBactIndex][wc_id];
		bm->calcMnumPerPred[SedBactIndex][guild][current_id] += GRAZEinfo[SedBactIndex][sed_id];

		boxLayerInfo->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
		boxLayerInfo->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];

		boxLayerInfo->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[RefDetIndex][sed_id];
		boxLayerInfo->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[LabDetIndex][sed_id];
		if (FunctGroupArray[processGuild].invert_type == SED_EP_OTHER || FunctGroupArray[processGuild].invert_type == SED_EP_FF
				|| FunctGroupArray[processGuild].invert_type == MOB_EP_OTHER) {
			boxLayerInfo->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			boxLayerInfo->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;

			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1)
				boxLayerInfo->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			else
				boxLayerInfo->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

		} else {
			boxLayerInfo->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			boxLayerInfo->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			boxLayerInfo->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

//		fprintf(bm->logFile, "After %s bm->NutsProd[wc_id][NH_id] = %e, releaseNH = %e\n", FunctGroupArray[guild].groupCode,
//								boxLayerInfo->NutsProd[wc_id][NH_id], FunctGroupArray[guild].processProps[cohort].releaseNH);

		/* Update global fluxes */
		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
			FunctGroupArray[pelagicBactIndex].processProps[0].preyEatenGlobal[epi_id][wc_id] += GRAZEinfo[pelagicBactIndex][wc_id];
			FunctGroupArray[SedBactIndex].processProps[0].preyEatenGlobal[epi_id][sed_id] += GRAZEinfo[SedBactIndex][sed_id];
			boxLayerInfo->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
			boxLayerInfo->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];
			boxLayerInfo->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[RefDetIndex][sed_id];
			boxLayerInfo->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[LabDetIndex][sed_id];
			if (FunctGroupArray[processGuild].invert_type == SED_EP_OTHER || FunctGroupArray[processGuild].invert_type == SED_EP_FF
					|| FunctGroupArray[processGuild].invert_type == MOB_EP_OTHER) {
				boxLayerInfo->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
				boxLayerInfo->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
				boxLayerInfo->NutsProdGlobal[epi_id][sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

			} else {
				boxLayerInfo->DetritusProdGlobal[epi_id][wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
				boxLayerInfo->DetritusProdGlobal[epi_id][wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
				boxLayerInfo->NutsProdGlobal[epi_id][wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			}
		}
		break;
	}
}
void Update_Debug_Info(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int processType, int guild, int cohort) {
	switch (processType) {

	case WC:
		/* Diagnostic information storage */
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostNH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDL_id] += FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[LabDetIndex][processType];
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDR_id] += FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[RefDetIndex][processType];
		} else {
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[LabDetIndex][processType];
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[RefDetIndex][processType];
		}
		break;
	case SED:
		/* Diagnostic information storage */
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostNHsed_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] += FunctGroupArray[guild].processProps[cohort].prodnDL
					- FunctGroupArray[guild].invertProps->uptakeDL;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDRsed_id] += FunctGroupArray[guild].processProps[cohort].prodnDR
					- FunctGroupArray[guild].invertProps->uptakeDR;
		} else {
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDL
					- FunctGroupArray[guild].invertProps->uptakeDL;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDR
					- FunctGroupArray[guild].invertProps->uptakeDR;
		}

		if (FunctGroupArray[guild].invert_type != SED_BACT) {
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] += -GRAZEinfo[LabDetIndex][sed_id];
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDRsed_id] += -GRAZEinfo[RefDetIndex][sed_id];
		}
		break;
	case EPIFAUNA:

		if (FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type
				== MOB_EP_OTHER) {
			/* Diagnostic information storage */
			if (FunctGroupArray[guild].invert_type == SED_EP_OTHER) {
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			} else {
				if (FunctGroupArray[guild].diagTol == 2 && it_count == 1)
					boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
				else
					boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;

			}

			boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDL_id] = -GRAZEinfo[LabDetIndex][wc_id];
			boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDR_id] = -GRAZEinfo[RefDetIndex][wc_id];
			boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[LabDetIndex][sed_id];
			boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[RefDetIndex][sed_id];

		} else {
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
				/* Diagnostic information storage */
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDL_id] += FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[LabDetIndex][wc_id];
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDR_id] += FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[RefDetIndex][wc_id];
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDLsed_id] += -GRAZEinfo[LabDetIndex][sed_id];
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDRsed_id] += -GRAZEinfo[RefDetIndex][sed_id];
			} else {
				/* Diagnostic information storage */
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[LabDetIndex][wc_id];
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[RefDetIndex][wc_id];
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDLsed_id] = -GRAZEinfo[LabDetIndex][sed_id];
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDRsed_id] = -GRAZEinfo[RefDetIndex][sed_id];
			}
		}

		if (!(FunctGroupArray[guild].diagTol == 2 && it_count == 1)) {
			boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDR_id] += -FunctGroupArray[guild].processProps[cohort].transDR / wcLayerThick;
			boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDRsed_id] += FunctGroupArray[guild].processProps[cohort].transDR / wcLayerThick;
		}
		break;
	}
}
/**
 *
 *
 *
 *
 *
 */
static FPTYPE *getTracerArray(BoxLayerValues *boxLayerInfo, int processType) {
	FPTYPE *tracerArray = NULL;

	switch (processType) {
	case WC:
		tracerArray = boxLayerInfo->localWCTracers;
		break;
	case SED:
		tracerArray = boxLayerInfo->localSEDTracers;
		break;
	case EPIFAUNA:
		tracerArray = boxLayerInfo->localEPITracers;
		break;
	}
	return tracerArray;

}
/**
 *
 * Phytoplankton growth:
 * The specific growth rate mu is the product of a maximum growth rate, mum, a
 * light-limitation factor hI, and a nutrient limitation factor, hN. The
 * formulation is identical for large and small phytoplankton, and suspended
 * microphytobenthos, but the parameters vary.
 *	\brief The process function for group where the invertType is defined as
 *	either LG_PHY or SM_PHY.
 *
 *
 *	Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
 *	NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.
 *
 *	Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
 *  the sediment
 *
 */
int Phytoplankton_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE NH, NO, Si, Fe, IRR, initialBiomass, mL_sp, area_hab;
	FPTYPE *tracerArray;
	int flag_sp, lim_case = one_nut_lim;
	FPTYPE uptakeNO, uptakeSi, uptakeFe, hN;

	flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
	if (flag_sp) {

		tracerArray = getTracerArray(boxLayerInfo, processType);

		NH = tracerArray[NH3_i];
		NO = tracerArray[NO3_i];
		IRR = tracerArray[Light_i];
		Si = tracerArray[Si_i];
		Fe = tracerArray[MicroNut_i];
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		switch (processType) {
		case WC:
			if (FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)
				lim_case = bm->flagnut;

			Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0, initialBiomass, boxLayerInfo->DIN, NH, NO, Si, Fe, IRR, 1.0, 0, 0, 0, &uptakeNO,
					&uptakeSi, &uptakeFe, &hN);

			/* Zero out the mortality value so we can use generic rate of change equations later */
			FunctGroupArray[guild].processProps[0].mortality = 0.0;

			boxLayerInfo->NutsLost[processType][NH_id] += FunctGroupArray[guild].processProps[cohort].uptakeNH;
			boxLayerInfo->NutsLost[processType][NO_id] += uptakeNO; //FunctGroupArray[guild].processProps[cohort].uptakeNO;
			boxLayerInfo->NutsLost[processType][Si_id] += uptakeSi;// FunctGroupArray[guild].processProps[cohort].uptakeSi;
			boxLayerInfo->NutsLost[processType][Fe_id] += uptakeFe; //FunctGroupArray[guild].invertProps->uptakeFe;

			boxLayerInfo->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;
			FunctGroupArray[guild].invertProps->chl = initialBiomass;

			/* Diagnostic information storage */
			boxLayerInfo->DebugInfo[guild][processType][DiagnostNH_id] = -FunctGroupArray[guild].processProps[cohort].uptakeNH;
			boxLayerInfo->DebugInfo[guild][processType][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

			break;
		case SED:

			if ((int) (FunctGroupArray[guild].speciesParams[flag_id])) {

				//TODO: Comment why this is different.
				if (FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS) {
					/*
					 * Microphytobenthos growth.
					 * The specific growth rate mu is the product of a maximum growth rate, mum, a
					 * light-limitation factor hI, and a nutrient limitation factor, hN.
					 */
					/* Nutrient limitation allows for N or Si limitation and calculate uptake of NO3, NH4
					 */
					Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, initialBiomass, boxLayerInfo->DIN, NH, NO, Si, Fe, IRR, 1.0, 0, 0, 0,
							&uptakeNO, &uptakeSi, &uptakeFe, &hN);

					boxLayerInfo->NutsLost[processType][NH_id] += FunctGroupArray[guild].processProps[cohort].uptakeNH;
					boxLayerInfo->NutsLost[processType][NO_id] += uptakeNO;//FunctGroupArray[guild].processProps[cohort].uptakeNO;

					boxLayerInfo->NutsLost[processType][Si_id] += uptakeSi;//FunctGroupArray[guild].processProps[cohort].uptakeSi;

					boxLayerInfo->NutsLost[processType][Fe_id] += uptakeFe;// FunctGroupArray[guild].invertProps->uptakeFe;
					boxLayerInfo->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;

					FunctGroupArray[guild].invertProps->chl = initialBiomass;

					/* Diagnostic information storage */
					boxLayerInfo->DebugInfo[guild][processType][DiagnostNH_id] = -FunctGroupArray[guild].processProps[cohort].uptakeNH;
					boxLayerInfo->DebugInfo[guild][processType][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

				} else {
					/*Phytoplankton suffer natural mortality in the sediment */
					FunctGroupArray[guild].processProps[cohort].growth = 0;

					mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];

					FunctGroupArray[guild].processProps[cohort].mortality = mL_sp * initialBiomass;
					boxLayerInfo->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality;
					FunctGroupArray[guild].invertProps->chl = initialBiomass;

					/* Diagnostic information storage */
					boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality;
				}

			} else {
				FunctGroupArray[guild].processProps[cohort].mortality = 0.0;
				FunctGroupArray[guild].invertProps->chl = 0.0;
			}
			break;
		case EPIFAUNA:
			IRR = boxLayerInfo->localSEDTracers[Light_i];

			//TODO: Need to find out why this is so different/.
			if (FunctGroupArray[guild].invert_type == SEAGRASS) {

				NH = boxLayerInfo->localSEDTracers[NH3_i];
				NO = boxLayerInfo->localSEDTracers[NO3_i];

				area_hab = Get_Species_Area_Hab(bm, guild, 0);

				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, initialBiomass, boxLayerInfo->DINs, NH, NO, 0, 0, IRR, 1.0,
						FunctGroupArray[guild].speciesParams[mS_id] * boxLayerInfo->DIN, FunctGroupArray[guild].speciesParams[max_id], area_hab, &uptakeNO,
						&uptakeSi, &uptakeFe, &hN);

				boxLayerInfo->NutsLost[sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].uptakeNH / (smLayerThick * sporosity);
				//boxLayerInfo->NutsLost[sed_id][NO_id] += FunctGroupArray[guild].processProps[cohort].uptakeNO / (smLayerThick * sporosity);
				boxLayerInfo->NutsLost[sed_id][NO_id] += uptakeNO / (smLayerThick * sporosity);

				boxLayerInfo->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality / smLayerThick;

				/* Diagnostic information storage */
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNHsed_id] = -FunctGroupArray[guild].processProps[cohort].uptakeNH / (smLayerThick * sporosity);
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality / smLayerThick;
			} else {
				NH = boxLayerInfo->localWCTracers[NH3_i];
				NO = boxLayerInfo->localWCTracers[NO3_i];
				area_hab = Get_Species_Area_Hab(bm, guild, 0);

				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, initialBiomass, boxLayerInfo->DIN, NH, NO, 0, 0, IRR, 1.0,
						FunctGroupArray[guild].speciesParams[mS_id] * surf_stress, FunctGroupArray[guild].speciesParams[max_id], area_hab, &uptakeNO,
						&uptakeSi, &uptakeFe, &hN);

				boxLayerInfo->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].uptakeNH / wcLayerThick;
				//boxLayerInfo->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].processProps[cohort].uptakeNO / wcLayerThick;
				boxLayerInfo->NutsLost[wc_id][NO_id] += uptakeNO / wcLayerThick;

				boxLayerInfo->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality / wcLayerThick;

				/* Diagnostic information storage */
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostNH_id] = -FunctGroupArray[guild].processProps[cohort].uptakeNH / wcLayerThick;
				boxLayerInfo->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].mortality / wcLayerThick;
			}

			break;
		default:
			quit("Process type %d not recognised.\n", processType);
		}
	}
	return TRUE;
}

/**
 *
 *	<b>Sediment</b>
 *  Infaunal benthic groups in the sediment:
 *	Formulations are as for other consumers (say zooplankton), but can only
 *	exploit resources within the sediment and die off if below the oxygen
 *  depth or oxygen is too low.
 *
 *  Nutrient limitation allows for N limitation and calculate uptake of NO3, NH4.
 * 	There is also a maximum biomass, MAmax.
 *
 *	<b>Epibenthic</b>
 *	In the case of macroalgae and seagrasses, additional mortality processes
 *	have been represented. The most important component of macroalgae are
 *	filamentous loosely attached or unattached algae. These are not found in
 *	shallow exposed areas in bays, even under conditions of high light and
 *	nutients, because of the effects of wave action and turbulence. To represent
 *	these effects, a mortality term related to bottom stress has been included.
 *	Use global surf_stress as proxy containing errosion rates.
 *
 *	Nutrient limitation allows for N limitation and calculate uptake of NO3, NH4.
 *	Seagrasses are thought to be adversely affected by high nutrient levels,
 *	possibly through the growth of epiphytic algae. This is represented simply
 *	here by including a mortality term proportional to water column DIN.
 *
 */
int Invert_Consumers_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE DL = 0.0, DR = 0.0, mat_pcnt = 0.0, avail_fishfood = 0.0;
	FPTYPE initialBiomass;
	int feed_while_spawn = 1, preyID, sp, hab;
	int addGrazeInfo = FALSE;
	int spawn_now = (int) (FunctGroupArray[guild].speciesParams[spawn_now_id]);
	FPTYPE PB_scale = p_PBwc;
	FPTYPE BB_scale = 0.0, mL_other = 0.0, DLsed = 0.0, DRsed = 0.0;
	FPTYPE *tracerArray = getTracerArray(boxLayerInfo, processType);
	FPTYPE hO_SP = 1.0;
	FPTYPE O2 = tracerArray[Oxygen_i];
	FPTYPE E2_sp = FunctGroupArray[guild].speciesParams[E2_id];
	FPTYPE bact_DL = 0, bact_DR = 0, sedbact_DL = 0, sedbact_DR = 0;
	FPTYPE eatBiomass = -1;
	double biomass_correction = 0;

//	DL = boxLayerInfo->localWCTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
//	DR = boxLayerInfo->localWCTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
//	DLsed = boxLayerInfo->localSEDTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
//	DRsed = boxLayerInfo->localSEDTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];

	switch(processType){
	case WC:
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
		bact_DL = boxLayerInfo->PB_DL;
		bact_DR = boxLayerInfo->PB_DR;
		DL = boxLayerInfo->localWCTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DR = boxLayerInfo->localWCTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
		break;
	case SED:
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
		sedbact_DL = boxLayerInfo->BB_DL;
		sedbact_DR = boxLayerInfo->BB_DR;
		DLsed = boxLayerInfo->localSEDTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DRsed = boxLayerInfo->localSEDTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
		break;
	case EPIFAUNA:
		initialBiomass = boxLayerInfo->localWCTracers[FunctGroupArray[guild].totNTracers[cohort]];
		bact_DL = boxLayerInfo->PB_DL;
		bact_DR = boxLayerInfo->PB_DR;
		if(FunctGroupArray[guild].invert_type == PWN){
			sedbact_DL = boxLayerInfo->BB_DL;
			sedbact_DR = boxLayerInfo->BB_DR;
			DLsed = boxLayerInfo->localSEDTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
			DRsed = boxLayerInfo->localSEDTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
		}
		DL = boxLayerInfo->localWCTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DR = boxLayerInfo->localWCTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
		break;
	}
//	if (processType == EPIFAUNA)
//		initialBiomass = boxLayerInfo->localWCTracers[FunctGroupArray[guild].totNTracers[cohort]];
//	else
//		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];

//	if(processType == WC || processType == EPIFAUNA){
//		bact_DL = boxLayerInfo->PB_DL;
//		bact_DR = boxLayerInfo->PB_DR;
//	}else{
//		bact_DL = 0;
//		bact_DR = 0;
//	}
	//bact_DL = boxLayerInfo->PB_DL * FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];
	//bact_DR = boxLayerInfo->PB_DR * FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];
	//sedbact_DL = boxLayerInfo->BB_DL * FunctGroupArray[guild].invertProps->SedBactCoeff[processType];
	//sedbact_DR = boxLayerInfo->BB_DR * FunctGroupArray[guild].invertProps->SedBactCoeff[processType];

//	DL = DL * FunctGroupArray[guild].invertProps->DetCoeff[processType];
//	DR = DR * FunctGroupArray[guild].invertProps->DetCoeff[processType];
//	DLsed = DLsed * FunctGroupArray[guild].invertProps->sedDetCoeff[processType];
//	DRsed = DRsed * FunctGroupArray[guild].invertProps->sedDetCoeff[processType];

	/* Calculate the linear mortality due to oxygen */
	hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].speciesParams[KO2_id], FunctGroupArray[guild].speciesParams[KO2LIM_id],
			FunctGroupArray[guild].speciesParams[mD_id]);

	/* The mL_other value will be added to the groups linear mortality value FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id]
	 * in Imvertebrate_activites*/
	mL_other = (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id];

	if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
		feed_while_spawn = (int) (FunctGroupArray[guild].speciesParams[feed_while_spawn_id]);

		/* Getting rid of this results in a huge change to output - worried this is a big bug in the original code.
		 * Turning this on effectively add the grazeLive values twice - the are added once in vertebrate activities.
		 *
		 * */

		// TODO: Get rid of this - pretty sure its a bug in the orginal code.
		if (FunctGroupArray[guild].invert_type == PWN && cohort == adult_id && processType != EPIFAUNA)
			addGrazeInfo = TRUE;
	}
	if ((int) (FunctGroupArray[guild].speciesParams[flag_id]) == TRUE && (int) (FunctGroupArray[guild].speciesParams[active_id]) == TRUE) {

		//if (FunctGroupArray[guild].invertProps->flagLim && processType == SED)
		if (FunctGroupArray[guild].speciesParams[flag_lim_id] && processType == SED)
			eatBiomass
					= max(small_num, initialBiomass * (1.0 - initialBiomass / (FunctGroupArray[guild].speciesParams[max_id] * (area_flat + area_soft) + small_num)));
		else
			eatBiomass = initialBiomass;

		/* All other feeding regimes */
		switch (processType) {
		case WC:
			/* Do nothing */
			break;

		case SED:
			//addGrazeInfo = FALSE;

			/* Availability of sediment fauna */
			BB_scale = calculateBBScale(bm, llogfp, guild, boxLayerInfo);
			PB_scale = 0;
			//E2_sp = 0.0;
			break;

		case EPIFAUNA:

			//sDLscale = min(1,k_refsDL/(DLsed+small_num));

			// Plant efficiency set to 0 for large groups?
			// This because the are handled in water column box?
			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
				E2_sp = 0.0;
			}

			// TODO - get rid of this Temp in to test other change.
			if (FunctGroupArray[guild].invert_type == CEP) {
				BB_scale = 0.0;
			} else {
				BB_scale = calculateBBScale(bm, llogfp, guild, boxLayerInfo);
			}

			//TODO -  Get rid of the special case - will change output but differences should be small. - they are quite large
			if (FunctGroupArray[guild].invert_type == PWN) {

				/* The prey availability value has already been scaled by sDLscale in atecology.
				 * Multiplying here actually results in a cancelling of the value when used in the calculations
				 * in invertebrate_activites.
				 */
				DLsed = DLsed * boxLayerInfo->sDLscale;

				// Should this always be used for all epibenthic groups?
				// Perhaps this should be a parameter?
				// Think it should be dependent in where the species sits in the water column?
				// Perhaps dependence on the location of the prey? If eating sediment groups then this value
				// should be used else should be using the water column value.
				PB_scale = p_PBben;
			}
			break;
		}

		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS && cohort == adult_id) {
			if ((int) (FunctGroupArray[guild].speciesParams[spawn_now_id] == TRUE))
				mat_pcnt = FunctGroupArray[guild].INVpopratio[juv_id][adult_id];
		}

		Avail_Fish(bm, llogfp, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, &avail_fishfood, VERTinfo);

		PREYinfo[availfish_id][wc_id] = avail_fishfood;

		Eat(bm, llogfp, (int) FunctGroupArray[guild].speciesParams[predcase_id], guild, cohort, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C
				* hO_SP, FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id],
				FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].speciesParams[vl_id], FunctGroupArray[guild].speciesParams[ht_id],
				FunctGroupArray[guild].speciesParams[E1_id], E2_sp, FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
				feed_while_spawn, spawn_now, mat_pcnt, PREYinfo, GRAZEinfo);

		Partition_Grazed_Fish(bm, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, avail_fishfood, GRAZEinfo[availfish_id][wc_id], VERTinfo,
				llogfp);

		/**
		 * Add up the grazeLive values in the eat order.
		 */
		for (preyID = 0; preyID < bm->K_num_tot_sp; preyID++) {
#ifdef ORIGINAL_GROUP_ORDER
			sp = groupEatOrder[preyID];
			if(sp == -1)
			continue;
#else
			sp = preyID;
#endif

			if (FunctGroupArray[sp].isVertebrate == FALSE) {

				for (hab = wc_id; hab <= epi_id; hab++) {
					/* Update the amount of the prey eaten so that groups biomass will reflect how much of it has been eaten */
					FunctGroupArray[sp].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab];

					switch(processType) {
						case WC:
				            biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC];
							break;
						case SED:
							biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED];
							break;
						case EPIFAUNA:
							biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
							break;
					}

					bm->calcMnumPerPred[sp][guild][current_id] += (GRAZEinfo[sp][hab] * biomass_correction);

					/* If this is done the grazeLive values will have been calculated twice  - the grazelive values are added in eat?*/
					if (addGrazeInfo == TRUE) {
						if (FunctGroupArray[sp].invert_type != LAB_DET && FunctGroupArray[sp].invert_type != REF_DET && FunctGroupArray[sp].invert_type
								!= CARRION) {
							FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[sp][hab];
						}
					}

					if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {

						//TODO: Get rid of the special case - value should just be added to the process type - might change output.
						//	FunctGroupArray[sp].processProps[0].preyEatenGlobal[processType][hab] += GRAZEinfo[sp][hab];

						if (FunctGroupArray[guild].invert_type == CEP)
							FunctGroupArray[sp].processProps[0].preyEatenGlobal[wc_id][hab] += GRAZEinfo[sp][hab];
						else
							FunctGroupArray[sp].processProps[0].preyEatenGlobal[processType][hab] += GRAZEinfo[sp][hab];
					}
				}
			}
		}
		/*
		 *  Should this be added?
		 *	When calculating the living prey carrion is added
		 *	But when updating grazeLive carrion not added in eat - but its added below?
		 *
		 * */
		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1 && processType == SED) {
			FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[CarrionIndex][sed_id];
		}

		Invert_Activities(bm, llogfp, guild, cohort, initialBiomass, FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E3_id],
				FunctGroupArray[guild].speciesParams[E4_id], bact_DL, bact_DR, sedbact_DL, sedbact_DR, PB_scale, BB_scale, mL_other,
				FunctGroupArray[guild].speciesParams[FDL_id], DL, DR, DLsed, DRsed, GRAZEinfo);

		//TODO: Replace below with this.
		//Update_Detritus(bm, boxLayerInfo, processType, guild, guild, cohort);
		//Update_Debug_Info(bm, processType, guild, cohort);

		// TODO: Get rid of the special case.
		if (processType == WC || FunctGroupArray[guild].invert_type == CEP) {
			Update_Detritus(bm, boxLayerInfo, WC, guild, guild, cohort);
			Update_Debug_Info(bm, boxLayerInfo, WC, guild, cohort);
		} else if (processType == SED) {
			Update_Detritus(bm, boxLayerInfo, SED, guild, guild, cohort);
			Update_Debug_Info(bm, boxLayerInfo, SED, guild, cohort);
		} else {
			Update_Detritus(bm, boxLayerInfo, EPIFAUNA, guild, guild, cohort);
			Update_Debug_Info(bm, boxLayerInfo, EPIFAUNA, guild, cohort);
		}

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1 && FunctGroupArray[guild].groupType != AGE_STRUCTURED_BIOMASS)
			RecycledNHglobal += FunctGroupArray[guild].processProps[cohort].releaseNH;
	}

	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		Print_Eat_Diagnostics(bm, llogfp, guild, processType, 1);
		/* Print out diagnostic values */
		Print_Eat_Diagnostics(bm, llogfp, guild, processType, 4);
		fprintf(llogfp,
				"Invert_Consumers_Process outcome DetritusProd[sed_id][DLdet_id = %.20e, NutsProd[sed_id][NH_id] = %.20e\n",
				boxLayerInfo->DetritusProd[sed_id][DLdet_id], boxLayerInfo->NutsProd[sed_id][NH_id]);
	}
	return TRUE;
}
/**
 *
 *  /brief The DinoFlag functional groups process function.
 */

int Dinoflag_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE NH, NO, Si, Fe, IRR, initialBiomass, DL, DR, DFscale, DFphagotroph, DFgrazeTot;
	FPTYPE *tracerArray;
	int sp, predcase_sp, inv_feed_while_spawn = 1, inv_spawn_now = 0, hab;
	FPTYPE inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	FPTYPE mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];
	FPTYPE uptakeNO, uptakeSi, uptakeFe, hN;
	double biomass_correction = 0.0;

	if ((int) (FunctGroupArray[guild].speciesParams[flag_id])) {

		tracerArray = getTracerArray(boxLayerInfo, processType);
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		switch (processType) {
		case WC:
			predcase_sp = (int) (FunctGroupArray[guild].speciesParams[predcase_id]);

			NH = tracerArray[NH3_i];
			NO = tracerArray[NO3_i];
			IRR = tracerArray[Light_i];
			Si = tracerArray[Si_i];
			Fe = tracerArray[MicroNut_i];
			DL = tracerArray[FunctGroupArray[LabDetIndex].totNTracers[0]];
			DR = tracerArray[FunctGroupArray[RefDetIndex].totNTracers[0]];

			/* Photosynthetic growth - as per the other phototrophs, though there is
			 some increase in efficiency at low light levels, represented here by
			 increasing effective light available */

			if (((IRR / FunctGroupArray[guild].speciesParams[KI_id]) < 0.1) && IRR != 0.0)
				FunctGroupArray[guild].invertProps->SP_IRR = FunctGroupArray[guild].speciesParams[KI_id] * (0.01 * IRR + 0.018);
			else
				FunctGroupArray[guild].invertProps->SP_IRR = IRR;

			Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, initialBiomass, boxLayerInfo->DIN, NH, NO, Si, Fe,
					FunctGroupArray[guild].invertProps->SP_IRR, FunctGroupArray[guild].speciesParams[E1_id], 0, 0, 0, &uptakeNO, &uptakeSi, &uptakeFe, &hN);

			/* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
			 The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
			 First determine potential grazing - dinoflagellates ae reported to feed on-
			 flagellates, diatoms, bacteria and cryptophytes */

			/* All other feeding regimes */
			Eat(bm, llogfp, predcase_sp, guild, cohort, initialBiomass, FunctGroupArray[guild].processProps[cohort].SP_C,
					FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id],
					FunctGroupArray[guild].speciesParams[vl_id], FunctGroupArray[guild].speciesParams[ht_id], FunctGroupArray[guild].speciesParams[E1_id],
					FunctGroupArray[guild].speciesParams[E2_id], FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

			GRAZEinfo[pelagicBactIndex][processType] = (GRAZEinfo[LabDetIndex][processType] * boxLayerInfo->PB_DL / (DL + small_num)
					+ GRAZEinfo[RefDetIndex][processType] * boxLayerInfo->PB_DR / (DR + small_num)) * p_PBwc;

			FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[pelagicBactIndex][processType] + GRAZEinfo[LabDetIndex][processType]
					+ GRAZEinfo[RefDetIndex][processType];

			/* Phagotrophic growth tops photosynthetic growth up to the maximum possible
			 if nutrients non-limiting unless this is more than could be physically grazed
			 (as that's where the extra nutrient is coming from) and then grazing sets the
			 addition growth.*/
			DFphagotroph = min(FunctGroupArray[guild].processProps[cohort].GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
			FunctGroupArray[guild].processProps[cohort].growth += FunctGroupArray[guild].speciesParams[E1_id] * DFphagotroph;

			/* Scale grazing to match what is actually required if could graze more than
			 is needed to match potential nutrient non-limited phototrophic growth */
			DFscale = DFphagotroph / (FunctGroupArray[guild].processProps[cohort].GrazeLive + small_num);

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					for (hab = wc_id; hab <= epi_id; hab++) {
						FunctGroupArray[guild].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab] * DFscale;

						switch(processType) {
							case WC:
								biomass_correction = bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC];
								break;
							case SED:
								biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED];
								break;
							case EPIFAUNA:
								biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
								break;
						}

						bm->calcMnumPerPred[sp][guild][current_id] += (GRAZEinfo[sp][hab] * DFscale * biomass_correction);
					}
				}
			}

			DFgrazeTot = FunctGroupArray[guild].processProps[cohort].GrazeLive * DFscale;

			/* Must modify nutrient stress related lysis of dinoflagellates to take
			 into account mitigating effects of phagotrophy) - if grazing more than
			 what's needed to garner nutrients for photosynthesis then as if hN = 1.0
			 otherwise have contribution of hN = the proportion of photosynthetic nutrient
			 need made up by the grazing. */
			FunctGroupArray[guild].processProps[cohort].lysis = FunctGroupArray[guild].speciesParams[KLYS_id] * initialBiomass / (hN + DFscale * (1.0 - hN)
					+ 0.1);

			/* Unlike other consumers there is no excretion (production of NH) as
			 assimilation efficiency not growth was used in determining N obtained by
			 phagotrophy. */

			boxLayerInfo->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].uptakeNH;
			//	boxLayerInfo->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].processProps[cohort].uptakeNO;
			boxLayerInfo->NutsLost[wc_id][NO_id] += uptakeNO;

			//			fprintf(bm->logFile, "After %s boxLayerInfo->NutsLost[processType][NO_id] = %.20e\n",FunctGroupArray[guild].groupCode,boxLayerInfo->NutsLost[wc_id][NO_id]);
			//			fprintf(bm->logFile, "FunctGroupArray[guild].processProps[cohort].uptakeNO = %.20e\n",FunctGroupArray[guild].processProps[cohort].uptakeNO);


			//boxLayerInfo->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].processProps[cohort].uptakeSi;
			//boxLayerInfo->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;
			boxLayerInfo->NutsLost[wc_id][Si_id] += uptakeSi;

			boxLayerInfo->NutsLost[wc_id][Fe_id] += uptakeFe;

			boxLayerInfo->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[RefDetIndex][wc_id];
			boxLayerInfo->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[LabDetIndex][wc_id];

			boxLayerInfo->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;

			FunctGroupArray[guild].invertProps->chl = initialBiomass;

			/* Diagnostic information storage */
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].processProps[cohort].uptakeNH;
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

			break;
		case SED:
			FunctGroupArray[guild].processProps[cohort].mortality = mL_sp * initialBiomass;
			boxLayerInfo->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality;
			FunctGroupArray[guild].invertProps->chl = initialBiomass;

			/* Diagnostic information storage */
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality;
			break;
		}

	}
	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		fprintf(llogfp, "Dinoflag_Process outcome DetritusProd[sed_id][DLdet_id = %.20e\n", boxLayerInfo->DetritusProd[sed_id][DLdet_id]);
		Print_Eat_Diagnostics(bm, logfp, guild, processType, 1);
	}
	return TRUE;
}
/**
 *  \brief The process function for the PelagicBacteria functional group.
 *
 *
 ***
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
 **
 *
 *
 */
int Pelagic_Bacteria_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE *tracerArray;
	FPTYPE NH, NO, Si, Fe, IRR, PB, DL, DR, O2, hO_SP, potential_PB;
	FPTYPE mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];

	if ((int) (FunctGroupArray[guild].speciesParams[flag_id])) {

		tracerArray = getTracerArray(boxLayerInfo, processType);

		O2 = tracerArray[Oxygen_i];
		NH = tracerArray[NH3_i];
		NO = tracerArray[NO3_i];
		IRR = tracerArray[Light_i];
		Si = tracerArray[Si_i];
		Fe = tracerArray[MicroNut_i];
		DL = tracerArray[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DR = tracerArray[FunctGroupArray[RefDetIndex].totNTracers[0]];
		PB = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
			fprintf(
					llogfp,
					"Pelagic_Bacteria_Process parameters: mL_sp = %e, FunctGroupArray[guild].speciesParams[mO_id] = %e, FunctGroupArray[guild].speciesParams[E3_id] = %e, FunctGroupArray[guild].speciesParams[FDMort_id] = %e\n",
					mL_sp, FunctGroupArray[guild].speciesParams[mO_id], FunctGroupArray[guild].speciesParams[E3_id],
					FunctGroupArray[guild].speciesParams[FDMort_id]);
		}

		hO_SP = Oxygen(2, O2, FunctGroupArray[guild].speciesParams[KO2_id], FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);


		if (flagkdrop)
			potential_PB = FunctGroupArray[guild].processProps[cohort].mum * (boxLayerInfo->PB_DL * (1.0 - pow(boxLayerInfo->PB_DL / (XPB_DL * DL), 3.0))
					+ boxLayerInfo->PB_DR * (1.0 - pow(boxLayerInfo->PB_DR / (XPB_DR * DR), 3.0)));
		else {
			potential_PB = FunctGroupArray[guild].processProps[cohort].mum * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
									+ XPB_DR * DR + small_num))), k_PB);
		}

		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_PB);

		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * boxLayerInfo->PB_DL / (PB
				* FunctGroupArray[guild].speciesParams[E3_id] + small_num);
		FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * boxLayerInfo->PB_DR / (PB
				* FunctGroupArray[guild].speciesParams[E4_id] + small_num);
		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id]) * PB;

		FunctGroupArray[guild].processProps[cohort].prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
				- FunctGroupArray[guild].speciesParams[E3_id]) + FunctGroupArray[guild].processProps[cohort].mortality
				* FunctGroupArray[guild].speciesParams[FDMort_id]) * FPB_DR;

		FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id])
				+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id])
				+ FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[guild].speciesParams[FDMort_id]) * FPB_DON * (1.0 - FPB_DR);

		FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
				- FunctGroupArray[guild].speciesParams[E3_id])) * (1.0 - FPB_DR - FPB_DON * (1.0 - FPB_DR))
				+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id]) * (1.0 - FPB_DON * (1.0 - FPB_DR))
				+ FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[guild].speciesParams[FDMort_id] * FPB_DR
						- FunctGroupArray[guild].speciesParams[FDMort_id] * FPB_DON * (1.0 - FPB_DR));

		FunctGroupArray[guild].invertProps->nitrif = K_nit * NH * Susp_Sed / (K_conc + small_num);

		/* Diagnostic information storage */
		boxLayerInfo->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH
				- FunctGroupArray[guild].invertProps->nitrif;
		boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDL_id] = -FunctGroupArray[guild].invertProps->uptakeDL;
		boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR
				- FunctGroupArray[guild].invertProps->uptakeDR;

		boxLayerInfo->DebugFluxInfo[guild][processType][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
		boxLayerInfo->DebugFluxInfo[guild][processType][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality
				+ linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
			fprintf(
					llogfp,
					"Pelagic_Bacteria_Process outcomes: growth = %e, uptakeDL = %e, uptakeDR = %e, mortality = %e, prodnDR = %e, prodnDON = %e, releaseNH = %e, nitrif = %e \n",
					FunctGroupArray[guild].processProps[cohort].growth, FunctGroupArray[guild].invertProps->uptakeDL,
					FunctGroupArray[guild].invertProps->uptakeDR, FunctGroupArray[guild].processProps[cohort].mortality,
					FunctGroupArray[guild].processProps[cohort].prodnDR, FunctGroupArray[guild].invertProps->prodnDON,
					FunctGroupArray[guild].processProps[cohort].releaseNH, FunctGroupArray[guild].invertProps->nitrif);
		}

	}
	return TRUE;
}

/**
 *  \brief The process function for the SedimentBacteria functional group.
 *
 *	Use available nutrients and detritus as growth substrate. Perform some
 detrital breakdown - but other chemical breakdown and nitrification still retained
 explicitly below. There are two kinds of bacteria here, the first is aerobic and the
 second is anaerobic (or very top part of that community as most will be
 below that part of the sediment represented by the model).
 Assumes all unassimilated material is excreted (unlike other consumers where
 split across ammonia and detritus), though products of
 mortality are split across DL and NH in the usual way.
 *
 *
 */
int Sediment_Bacterica_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE mL_sp, biomass, hO_SP, BB_DL, BB_DR, potential_BB, DL, DR, O2;
	FPTYPE *tracerArray = getTracerArray(boxLayerInfo, processType);

	if ((int) (FunctGroupArray[guild].speciesParams[flag_id])) {

		mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];
		DL = tracerArray[FunctGroupArray[LabDetIndex].totNTracers[0]];
		DR = tracerArray[FunctGroupArray[RefDetIndex].totNTracers[0]];
		O2 = tracerArray[Oxygen_i];
		biomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];
		tracerArray = getTracerArray(boxLayerInfo, processType);

		//TODO: See if i can merge this code with the code in Calculate_SedBact_Scale().
		hO_SP = Oxygen(1, O2, FunctGroupArray[guild].speciesParams[KO2_id], FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);

		BB_DL = biomass * Bact_stim * XBB_DL * DL * hO_SP / (Bact_stim * XBB_DL * DL * hO_SP + Bact_stim * XBB_DR * DR * hO_SP + small_num);
		BB_DR = biomass * Bact_stim * XBB_DR * DR * hO_SP / (Bact_stim * XBB_DL * DL * hO_SP + Bact_stim * XBB_DR * DR * hO_SP + small_num);

		if (flagkdrop) {
			potential_BB = FunctGroupArray[guild].processProps[cohort].mum * (BB_DL * (1.0 - pow(BB_DL / (XBB_DL * DL), 3.0)) + BB_DR * (1.0 - pow(BB_DR
					/ (XBB_DR * DR), 3.0)));
		} else {
			potential_BB = biomass * FunctGroupArray[guild].processProps[cohort].mum * pow(
					max(0.0,(1.0 - biomass / (Bact_stim * XBB_DL * DL * hO_SP + Bact_stim * XBB_DR * DR * hO_SP + small_num))), k_BB);
		}

		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_BB);
		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * BB_DL / (biomass
				* FunctGroupArray[guild].speciesParams[E3_id]);
		FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * BB_DR / (biomass
				* FunctGroupArray[guild].speciesParams[E4_id]);
		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id]) * biomass;
		FunctGroupArray[guild].processProps[cohort].prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
				- FunctGroupArray[guild].speciesParams[E3_id]) + FunctGroupArray[guild].processProps[cohort].mortality
				* FunctGroupArray[guild].speciesParams[FDMort_id]) * FBB_DR;
		FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id])
				+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id])
				+ FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[guild].speciesParams[FDMort_id]) * FBB_DON * (1.0 - FBB_DR);
		FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
				- FunctGroupArray[guild].speciesParams[E3_id])) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR)) + FunctGroupArray[guild].invertProps->uptakeDR
				* (1.0 - FunctGroupArray[guild].speciesParams[E4_id]) * (1.0 - FBB_DON * (1.0 - FBB_DR))
				+ FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[guild].speciesParams[FDMort_id] * FBB_DR
						- FunctGroupArray[guild].speciesParams[FDMort_id] * FBB_DON * (1.0 - FBB_DR));

		/* Diagnostic information storage */
		//Update_Debug_Info(bm, guild, processType, cohort);
		/* Diagnostic information storage */
		boxLayerInfo->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
		boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] = -FunctGroupArray[guild].invertProps->uptakeDL;
		boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDR
				- FunctGroupArray[guild].invertProps->uptakeDR;
	}
	return TRUE;
}
/**
 *  \brief The process function for the FilterFeeder (SED_EP_FF or MOB_EP_OTHER)
 * functional groups.
 *
 *
 *  The filter feeder groups.
 *
 *  BFS - Shallow water filter feeders
 *  BFF - Other filter feeders
 *  BFD - Deep water filter feeders
 *
 */
int Epibenthic_Invert_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	int preyID, sp, hab;
	FPTYPE *tracerArray = getTracerArray(boxLayerInfo, processType);
	FPTYPE biomass, eatBiomass, hO_SP, area_hab, NumSp, x_Sp, BB_scale, avail_fishfood = 0.0;
	FPTYPE Crwd_Effect = 1.0;
	FPTYPE O2 = boxLayerInfo->localWCTracers[Oxygen_i];
	FPTYPE DR = boxLayerInfo->localWCTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
	FPTYPE DL = boxLayerInfo->localWCTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
	FPTYPE DLsed = boxLayerInfo->localSEDTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
	FPTYPE DRsed = boxLayerInfo->localSEDTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
	int inv_feed_while_spawn = 1;
	int inv_spawn_now = 0;
	FPTYPE inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	int predcase_sp = (int) (FunctGroupArray[guild].speciesParams[predcase_id]);
	double biomass_correction = 0.0;


	/* Check that we are within the acceptable depth range for this group */
	if ((int) (FunctGroupArray[guild].speciesParams[flag_id]) && (int) (FunctGroupArray[guild].speciesParams[active_id]) && (current_depth <= (-1
			* FunctGroupArray[guild].speciesParams[mindepth_id]) && current_depth >= (-1 * FunctGroupArray[guild].speciesParams[maxdepth_id]))) {

		biomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
		eatBiomass = biomass;
		area_hab = Get_Species_Area_Hab(bm, guild, cohort);

		if (FunctGroupArray[guild].diagTol < 2) {
			//if (!FunctGroupArray[guild].invertProps->flagLim) {
			if (!FunctGroupArray[guild].speciesParams[flag_lim_id]) {
				eatBiomass = max(small_num, biomass * (1.0 - biomass / (FunctGroupArray[guild].speciesParams[max_id] * area_hab + small_num)));

			} else {
				NumSp = biomass - FunctGroupArray[guild].speciesParams[low_id] * area_hab;
				if (NumSp > 0.0) {
					x_Sp = NumSp * Util_Mich_Ment(NumSp, FunctGroupArray[guild].speciesParams[sat_id] * area_hab);
					Crwd_Effect = 1.0 - Util_Mich_Ment(x_Sp, FunctGroupArray[guild].speciesParams[thresh_id] * area_hab);
				} else {
					Crwd_Effect = 1.0;
				}
				eatBiomass = biomass;
			}
		}

		/* Calculate the oxygen limitation */
		hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].speciesParams[KO2_id], FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);

		if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
			fprintf(llogfp, "EpibenthicInvert process: hO_SP = %e, Crwd_Effect = %e, low = %e, area_hab = %e, sat = %e, thresh = %e\n", hO_SP, Crwd_Effect,
					FunctGroupArray[guild].speciesParams[low_id], area_hab, FunctGroupArray[guild].speciesParams[sat_id],
					FunctGroupArray[guild].speciesParams[thresh_id]);

		}

		/* Calculate the availability of sediment fauna and thus the BB_scale value */
		BB_scale = calculateBBScale(bm, llogfp, guild, boxLayerInfo);

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
			Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].processProps[cohort].sn, &avail_fishfood, VERTinfo);
			PREYinfo[availfish_id][wc_id] = avail_fishfood;
		} else {
			PREYinfo[availfish_id][wc_id] = 0;
		}

		/* All other feeding regimes */
		Eat(bm, llogfp, predcase_sp, guild, cohort, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C * hO_SP * Crwd_Effect,
				FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id],
				FunctGroupArray[guild].speciesParams[vl_id], FunctGroupArray[guild].speciesParams[ht_id], FunctGroupArray[guild].speciesParams[E1_id],
				FunctGroupArray[guild].speciesParams[E2_id], FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
				inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
			Partition_Grazed_Fish(bm, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, avail_fishfood, GRAZEinfo[availfish_id][wc_id], VERTinfo,
					llogfp);
		}

		/* Update the prey eaten arrays so the prey biomass values can be adjusted accordingly */
		for (preyID = 0; preyID < bm->K_num_tot_sp; preyID++) {
#ifdef ORIGINAL_GROUP_ORDER
			sp = groupEatOrder[preyID];
			if(sp == -1)
			continue;
#else
			sp = preyID;
#endif

			if (FunctGroupArray[sp].isVertebrate == FALSE) {

				for (hab = wc_id; hab <= epi_id; hab++) {
					FunctGroupArray[sp].processProps[cohort].preyEaten[hab] += GRAZEinfo[sp][hab];

					switch(processType) {
						case WC:
				            biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC];
							break;
						case SED:
							biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED];
							break;
						case EPIFAUNA:
							biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
							break;
					}
					bm->calcMnumPerPred[sp][guild][current_id] += (GRAZEinfo[sp][hab] * biomass_correction);

					if (FunctGroupArray[guild].diagTol == 2 && it_count == 1)
						FunctGroupArray[sp].processProps[cohort].preyEatenGlobal[epi_id][hab] += GRAZEinfo[sp][hab];

				}
			}
		}

		if (FunctGroupArray[guild].diagTol < 2) {
			/** BFS also take up DR, leading to transfer to the bay bed  **/
			FunctGroupArray[guild].processProps[cohort].transDR = DR * FunctGroupArray[guild].processProps[cohort].CLEAR
					* FunctGroupArray[guild].speciesParams[k_trans_id];
		} else {
			FunctGroupArray[guild].processProps[cohort].transDR = 0.0;
		}

		/**
		 Natural mortality.- Benthic filter feeders suffer quadratic mortality:
		 Production of detritus, release of NH3 - Benthic feeders produce both NH3 and
		 labile detritus. There are different fractions for feeding on labile detritus.
		 **/
		Invert_Activities(bm, llogfp, guild, cohort, biomass, FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E3_id],
				FunctGroupArray[guild].speciesParams[E4_id], boxLayerInfo->PB_DL, boxLayerInfo->PB_DR, boxLayerInfo->BB_DL, boxLayerInfo->BB_DR, p_PBben,
				BB_scale, (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id], FunctGroupArray[guild].speciesParams[FDL_id], DL, DR, DLsed
						* boxLayerInfo->sDLscale, DRsed, GRAZEinfo);

		/* Update the detritus arrays */
		Update_Detritus(bm, boxLayerInfo, EPIFAUNA, guild, guild, cohort);
		Update_Debug_Info(bm, boxLayerInfo, EPIFAUNA, guild, cohort);

	} else {
		FunctGroupArray[guild].processProps[cohort].transDR = 0.0;
	}
	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		Print_Eat_Diagnostics(bm, logfp, guild, processType, 1);
		fprintf(llogfp, "Epibenthic_Invert_Process outcome DetritusProd[sed_id][DLdet_id = %.20e, NutsProd[sed_id][NH_id] = %.20e\n",
				boxLayerInfo->DetritusProd[sed_id][DLdet_id], boxLayerInfo->NutsProd[sed_id][NH_id]);
	}

	return TRUE;
}

/**
 * \brief The Function to perform the process calculations for the SED_EP_OTHER functional groups.
 *
 *
 *
 *
 */
int Sediment_Epi_Other_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	int preyID, flag_sp, active_sp, predcase_sp, sp, hab, prey;
	FPTYPE biomass, eatBiomass, BB_scale, hO_SP, depth_scalar, prey_avail = 0.0;
	int inv_feed_while_spawn = 1;
	int inv_spawn_now = 0;
	FPTYPE inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	FPTYPE b;
	double biomass_correction = 0.0;

	FPTYPE O2 = boxLayerInfo->localWCTracers[Oxygen_i];
	FPTYPE DL = boxLayerInfo->localWCTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
	FPTYPE DR = boxLayerInfo->localWCTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];
	FPTYPE DLsed = boxLayerInfo->localSEDTracers[FunctGroupArray[LabDetIndex].totNTracers[0]];
	FPTYPE DRsed = boxLayerInfo->localSEDTracers[FunctGroupArray[RefDetIndex].totNTracers[0]];

	flag_sp = (int) (FunctGroupArray[guild].speciesParams[flag_id]);
	biomass = boxLayerInfo->localEPITracers[FunctGroupArray[guild].totNTracers[cohort]];
	active_sp = (int) (FunctGroupArray[guild].speciesParams[active_id]);
	predcase_sp = (int) (FunctGroupArray[guild].speciesParams[predcase_id]);

	if (flag_sp && active_sp) {

		//if (FunctGroupArray[guild].invertProps->flagLim)
		if (FunctGroupArray[guild].speciesParams[flag_lim_id])
			eatBiomass = max(small_num, biomass * (1.0 - biomass / FunctGroupArray[guild].speciesParams[max_id]));
		else
			eatBiomass = biomass;

		hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].speciesParams[KO2_id], FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);

		BB_scale = calculateBBScale(bm, llogfp, guild, boxLayerInfo);

		/* BG can access PS and PL in the sediment */
		if (FunctGroupArray[guild].speciesParams[KDEP_id] < O2depth) {
			/* Calculate the depth scalar - otherwise it will just be 1.0 */
			depth_scalar = (O2depth - FunctGroupArray[guild].speciesParams[KDEP_id]) / (O2depth + small_num);
		}

		for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
			if (FunctGroupArray[prey].invert_type == LG_PHY || FunctGroupArray[prey].invert_type == SM_PHY || FunctGroupArray[prey].invert_type == DINOFLAG) {
				Avail(0, boxLayerInfo->localSEDTracers[FunctGroupArray[prey].totNTracers[0]], FunctGroupArray[guild].speciesParams[KDEP_id], &prey_avail);

				prey_avail = prey_avail * depth_scalar;

				/* Update prey availability */
				PREYinfo[prey][wc_id] = prey_avail;
				PREYinfo[prey][sed_id] = 0;
			}
		}

		/* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
		 the total population size that benthic deposit feeders can grow to, as they are
		 restricted to the oxygenated zone and so have a limited habitat  */
		Eat(bm, llogfp, predcase_sp, guild, cohort, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C * hO_SP,
				FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id],
				FunctGroupArray[guild].speciesParams[vl_id], FunctGroupArray[guild].speciesParams[ht_id], FunctGroupArray[guild].speciesParams[E1_id],
				FunctGroupArray[guild].speciesParams[E2_id], FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
				inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

//		if(guild == BGguild_id){
//			fprintf(bm->logFile, "After eat - GRAZEinfo[DLinv_id] = %.20e\n", GRAZEinfo[LabDetIndex][wc_id]);
//		}

		b = 0;
		for (preyID = 0; preyID < bm->K_num_tot_sp; preyID++) {
#ifdef ORIGINAL_GROUP_ORDER
			sp = groupEatOrder[preyID];
			if(sp == -1)
			continue;
#else
			sp = preyID;
#endif
			if (FunctGroupArray[sp].isVertebrate == FALSE) {
				for (hab = 0; hab <= epi_id; hab++) {
					//TODO: - See if we cna use this?
					//if (FunctGroupArray[sp].isWCActiveOnly == FALSE) {
					if (FunctGroupArray[sp].invert_type != LG_PHY && FunctGroupArray[sp].invert_type != DINOFLAG && FunctGroupArray[sp].invert_type != SM_PHY) {
						FunctGroupArray[sp].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab];
						FunctGroupArray[sp].processProps[0].preyEatenGlobal[epi_id][hab] += GRAZEinfo[sp][hab];

						switch(processType) {
							case WC:
								biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC];
								break;
							case SED:
								biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED];
								break;
							case EPIFAUNA:
								biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[EPIFAUNA];
								break;
						}


						bm->calcMnumPerPred[sp][guild][current_id] += (GRAZEinfo[sp][hab] * biomass_correction);

					}
				}
			}
			if (FunctGroupArray[sp].invert_type == LG_PHY || FunctGroupArray[sp].invert_type == DINOFLAG || FunctGroupArray[sp].invert_type == SM_PHY) {
				b += GRAZEinfo[sp][wc_id];
				FunctGroupArray[sp].processProps[0].preyEaten[sed_id] += GRAZEinfo[sp][wc_id];
				FunctGroupArray[sp].processProps[0].preyEatenGlobal[epi_id][sed_id] += GRAZEinfo[sp][wc_id];
				//fprintf(bm->logFile, "FunctGroupArray[%s].processProps[0].preyEaten[sed_id] = %e\n",FunctGroupArray[sp].groupCode, FunctGroupArray[sp].processProps[0].preyEaten[sed_id]);
			}
		}

		/* Done this way so we get the same result as the orginal code */
		FunctGroupArray[guild].processProps[cohort].GrazeLive += b;

		Invert_Activities(bm, llogfp, guild, cohort, biomass, FunctGroupArray[guild].speciesParams[E2_id], FunctGroupArray[guild].speciesParams[E3_id],
				FunctGroupArray[guild].speciesParams[E4_id], boxLayerInfo->PB_DL, boxLayerInfo->PB_DR, boxLayerInfo->BB_DL, boxLayerInfo->BB_DR, p_PBben,
				BB_scale, (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id], FunctGroupArray[guild].speciesParams[FDL_id], DL, DR, DLsed
						* boxLayerInfo->sDLscale, DRsed, GRAZEinfo);

		Update_Detritus(bm, boxLayerInfo, EPIFAUNA, guild, guild, cohort);
		/* Diagnostic information storage */
		Update_Debug_Info(bm, boxLayerInfo, EPIFAUNA, guild, cohort);
	}
	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
		Print_Eat_Diagnostics(bm, logfp, guild, processType, 1);
		fprintf(llogfp, "Sediment_Epi_Other_Process outcome DetritusProd[sed_id][DLdet_id = %.20e, NutsProd[sed_id][NH_id] = %.20e\n",
				boxLayerInfo->DetritusProd[sed_id][DLdet_id], boxLayerInfo->NutsProd[sed_id][NH_id]);
	}

	/* reset planktonic groups */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].invert_type == LG_PHY || FunctGroupArray[sp].invert_type == DINOFLAG || FunctGroupArray[sp].invert_type == SM_PHY) {
			PREYinfo[sp][wc_id] = boxLayerInfo->localWCTracers[FunctGroupArray[sp].totNTracers[0]];
		}
	}

	return TRUE;
}
/**
 *  \brief The process function for the Lab det functional group.
 *
 * 	Remineralization of detritus.- only used when bacteria off.
 *
 *	Labile detritus breaks down at a fixed specific rate r_DL. A fraction FDSON_D
 *  is converted to DON, and a fraction FDR_DL to refractory detritus, DR, with
 *	the remainder released as ammonia, NH.
 *
 */
int Labile_Detritus_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE DL;

	if (processType == WC)
		DL = boxLayerInfo->localWCTracers[FunctGroupArray[guild].totNTracers[cohort]];
	else
		DL = boxLayerInfo->localSEDTracers[FunctGroupArray[guild].totNTracers[cohort]];

	if (((int) (FunctGroupArray[pelagicBactIndex].speciesParams[flag_id]) && processType == WC)
			|| ((int) (FunctGroupArray[SedBactIndex].speciesParams[flag_id]) && processType == SED)) {
		FunctGroupArray[guild].invertProps->brokenDown = 0.0;
		FunctGroupArray[guild].invertProps->remin = 0.0;
		FunctGroupArray[guild].invertProps->solDON = 0.0;
		FunctGroupArray[guild].processProps[0].prodnDR = 0.0;
	} else {

		FunctGroupArray[guild].invertProps->brokenDown = r_DL * DL;
		FunctGroupArray[guild].invertProps->remin = FunctGroupArray[guild].invertProps->brokenDown * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));
		FunctGroupArray[guild].invertProps->solDON = FunctGroupArray[guild].invertProps->brokenDown * FDON_D * (1.0 - FDR_DL);
		FunctGroupArray[guild].processProps[0].prodnDR = FunctGroupArray[guild].invertProps->brokenDown * FDR_DL;
		if (processType == WC) {
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->remin;
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDL_id] = -FunctGroupArray[guild].invertProps->brokenDown;
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[0].prodnDR;
		} else {
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->remin;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] = -FunctGroupArray[guild].invertProps->brokenDown;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[0].prodnDR;
		}
	}

	return TRUE;
}

/**
 *  \brief The process function for the Lab det functional group.
 *
 * Refractory detritus breaks down at a rate r_DR, and a proportion FDSON_D is
 * solubilised to DON, so:
 *	This only happens if pelagic bacteria is not turned on.
 *
 */
int Refractory_Detritus_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE DR;

	if (processType == WC)
		DR = boxLayerInfo->localWCTracers[FunctGroupArray[guild].totNTracers[cohort]];
	else
		DR = boxLayerInfo->localSEDTracers[FunctGroupArray[guild].totNTracers[cohort]];

	if (((int) (FunctGroupArray[pelagicBactIndex].speciesParams[flag_id]) && processType == WC)
			|| ((int) (FunctGroupArray[SedBactIndex].speciesParams[flag_id]) && processType == SED)) {
		FunctGroupArray[guild].invertProps->remin = 0.0;
		FunctGroupArray[guild].invertProps->solDON = 0.0;
	} else {
		FunctGroupArray[guild].invertProps->remin = r_DR * DR * (1.0 - FDON_D);
		FunctGroupArray[guild].invertProps->solDON = r_DR * DR * FDON_D;

		if (processType == WC)
			boxLayerInfo->DebugInfo[guild][processType][DiagnostNH_id] = FunctGroupArray[guild].invertProps->remin;
		else
			boxLayerInfo->DebugInfo[guild][processType][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->remin;
	}
	return TRUE;
}

/**
 *  \brief The process function for the Lab det functional group.
 *
 * 	Carrion is assumed to be the whole carcasses before action of bacteria.
 * 	Once the carrion has disintegrated into labile detritus (happens on the order of a day
 *	then it is available to bacteria (not exactly right, but is easier to handle and
 *	doesn't introduce a great lag). Here carrion break down from big chunks (carcasses)
 *	to labile and refractory detritus.
 *
 */
int Carrion_Process(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, BoxLayerValues *boxLayerInfo) {
	FPTYPE DC;

	if (processType == WC)
		DC = boxLayerInfo->localWCTracers[FunctGroupArray[guild].totNTracers[cohort]];
	else
		DC = boxLayerInfo->localSEDTracers[FunctGroupArray[guild].totNTracers[cohort]];

	if (it_count == 1) {
		FunctGroupArray[guild].invertProps->brokenDown = r_DC * DC;
		FunctGroupArray[guild].processProps[0].prodnDR = FunctGroupArray[guild].invertProps->brokenDown * FDR_DC;
		FunctGroupArray[guild].processProps[0].prodnDL = FunctGroupArray[guild].invertProps->brokenDown * (1.0 - FDR_DC);

		boxLayerInfo->DetritusProd[processType][DRdet_id] += FunctGroupArray[guild].processProps[0].prodnDR;
		boxLayerInfo->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[0].prodnDL;

		/* Update global fluxes */
		boxLayerInfo->DetritusProdGlobal[processType][processType][DRdet_id] += FunctGroupArray[guild].processProps[0].prodnDR;
		boxLayerInfo->DetritusProdGlobal[processType][processType][DLdet_id] += FunctGroupArray[guild].processProps[0].prodnDL;

		if (processType == WC) {

			/* Diagnostic information storage */
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[0].prodnDL;
			boxLayerInfo->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[0].prodnDR;
		} else {

			/* Diagnostic information storage */
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[CarrionIndex].processProps[0].prodnDR;
			boxLayerInfo->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[CarrionIndex].processProps[0].prodnDL;

		}

	}
	return TRUE;
}
