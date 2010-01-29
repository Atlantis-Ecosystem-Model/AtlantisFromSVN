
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
 *	read in. This mean't the EpibenthicInvertProcess code had to be changed to multiple the min and max depths by -1 when they are
 *	compared to the depth of the current layer.
 *
 *	29-01-2010 Bec Gorton
 *	Updated code to correctly calculate the mortality values.
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include <atecology.h>
#include "atbiolUtil.h"

/**************************************************************************//**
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



******************************************************************************/

void updateDetritus(MSEBoxModel *bm, int processType, int guild,  int processGuild, int cohort)
{
	switch(processType){

	case WC:
		FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].processProps[0].preyEaten[wc_id] += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][wc_id];
		bm->calcMnumPerPred[bm->atEcologyModule->pelagicBactIndex][guild][current_id] += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][wc_id];

		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
		bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
		bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL + FunctGroupArray[guild].processProps[cohort].lysis;
		bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;


		bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
		bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
		bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
		bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){

			FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].processProps[0].preyEatenGlobal[wc_id][wc_id] += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][wc_id];
			bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
			bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
			bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			bm->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		break;
	case SED:

		FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].preyEaten[sed_id] += GRAZEinfo[bm->atEcologyModule->sedBactIndex][sed_id];
		bm->calcMnumPerPred[bm->atEcologyModule->sedBactIndex][guild][current_id] += GRAZEinfo[bm->atEcologyModule->sedBactIndex][sed_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
		bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;// + FunctGroupArray[guild].processProps[cohort].lysis;
		bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
		bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			/* Update global fluxes */
			FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].preyEatenGlobal[processType][sed_id] += GRAZEinfo[bm->atEcologyModule->sedBactIndex][sed_id];
			bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
			bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
			bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			bm->NutsProdGlobal[sed_id][sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		break;
	case EPIFAUNA:

		FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].processProps[0].preyEaten[wc_id] += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][wc_id];
		FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].preyEaten[sed_id] +=  GRAZEinfo[bm->atEcologyModule->sedBactIndex][sed_id];

		bm->calcMnumPerPred[bm->atEcologyModule->pelagicBactIndex][guild][current_id] += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][wc_id];
		bm->calcMnumPerPred[bm->atEcologyModule->sedBactIndex][guild][current_id] += GRAZEinfo[bm->atEcologyModule->sedBactIndex][sed_id];

		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
		if(FunctGroupArray[processGuild].invert_type == SED_EP_OTHER
				|| FunctGroupArray[processGuild].invert_type == SED_EP_FF
				|| FunctGroupArray[processGuild].invert_type == MOB_EP_OTHER
		){
			bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			if(FunctGroupArray[guild].diagTol == 2 && it_count == 1)
				bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			else
				bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

		}
		else{
			bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		/* Update global fluxes */
		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].processProps[0].preyEatenGlobal[epi_id][wc_id] += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][wc_id];
			FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].preyEatenGlobal[epi_id][sed_id] += GRAZEinfo[bm->atEcologyModule->sedBactIndex][sed_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
			if(FunctGroupArray[processGuild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[processGuild].invert_type == SED_EP_FF
					|| FunctGroupArray[processGuild].invert_type == MOB_EP_OTHER
			){
				bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
				bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
				bm->NutsProdGlobal[epi_id][sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;


			}else{
				bm->DetritusProdGlobal[epi_id][wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
				bm->DetritusProdGlobal[epi_id][wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
				bm->NutsProdGlobal[epi_id][wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			}
		}
		break;
	}
}
void updateDebugInfo(MSEBoxModel *bm, int processType, int guild, int cohort)
{
	switch(processType){

	case WC:
		/* Diagnostic information storage */
		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
			bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostNH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDL_id] += FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[bm->atEcologyModule->LabDetIndex][processType];
			bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDR_id] += FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[bm->atEcologyModule->RefDetIndex][processType];
		}
		else{
			bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[bm->atEcologyModule->LabDetIndex][processType];
			bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[bm->atEcologyModule->RefDetIndex][processType];
			}
		break;
	case SED:
	   /* Diagnostic information storage */
		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
			bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostNHsed_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] += FunctGroupArray[guild].processProps[cohort].prodnDL - FunctGroupArray[guild].invertProps->uptakeDL;
			bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDRsed_id] += FunctGroupArray[guild].processProps[cohort].prodnDR - FunctGroupArray[guild].invertProps->uptakeDR;
		}
		else{
			bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - FunctGroupArray[guild].invertProps->uptakeDL;
			bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - FunctGroupArray[guild].invertProps->uptakeDR;
	   }

	   if(FunctGroupArray[guild].invert_type != SED_BACT){
		   bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] += - GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
		   bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDRsed_id] += - GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
	   }
	   break;
	case EPIFAUNA:


	   if(FunctGroupArray[guild].invert_type == SED_EP_OTHER
	   				|| FunctGroupArray[guild].invert_type == SED_EP_FF
	   				|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
	   ){
		   /* Diagnostic information storage */
		   if(FunctGroupArray[guild].invert_type == SED_EP_OTHER){
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
		   }
		   else{
			   if(FunctGroupArray[guild].diagTol == 2 && it_count == 1)
				   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNHsed_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			   else
				   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;

		   }

		   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDL_id] = -GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
		   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDR_id] = -GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
		   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
		   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];

	   }else{
		   if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
			   /* Diagnostic information storage */
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDL_id] += FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDR_id] += FunctGroupArray[guild].processProps[cohort].prodnDR -GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDLsed_id] += - GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDRsed_id] += - GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
		   }
		   else{
			   /* Diagnostic information storage */
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH;
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].prodnDL - GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR -GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDLsed_id] = - GRAZEinfo[bm->atEcologyModule->LabDetIndex][sed_id];
			   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDRsed_id] = - GRAZEinfo[bm->atEcologyModule->RefDetIndex][sed_id];
		   }
	   }

	   if(!(FunctGroupArray[guild].diagTol == 2 && it_count == 1)){
		   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDR_id] += - FunctGroupArray[guild].invertProps->transDR / wcLayerThick;
		   bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDRsed_id] += FunctGroupArray[guild].invertProps->transDR / wcLayerThick;
	   }
	   break;
	}
}
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
FPTYPE *getTracerArray(MSEBoxModel *bm, int processType)
{
	FPTYPE *tracerArray = NULL;

	switch (processType) {
	case WC:
		tracerArray = bm->atEcologyModule->localTracer;
		break;
	case SED:
		tracerArray = bm->atEcologyModule->localSed;
		break;
	case EPIFAUNA:
		tracerArray = bm->atEcologyModule->localEpi;
		break;
	}
	return tracerArray;

}
FPTYPE *getFluxArray(MSEBoxModel *bm, int processType)
{
	FPTYPE *fluxArray = NULL;

	switch (processType) {
	case WC:
		fluxArray = bm->atEcologyModule->tracerFlux;
		break;
	case SED:
		fluxArray = bm->atEcologyModule->sedFlux;
		break;
	case EPIFAUNA:
		fluxArray = bm->atEcologyModule->epiFlux;
		break;
	}
	return fluxArray;
}

/***************************************************************************//*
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
 *****************************************************************************/
int PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
    FPTYPE NH, NO, Si, Fe, IRR;
    FPTYPE initialBiomass;
    FPTYPE *tracerArray;
    int flag_sp;
    int lim_case = one_nut_lim;
	FPTYPE mL_sp;
	FPTYPE area_hab;

    flag_sp = (int)(FunctGroupArray[guild].speciesParams[flag_id]);
    if(flag_sp){

		tracerArray = getTracerArray(bm, processType);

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

			Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0, initialBiomass,
				bm->atEcologyModule->DIN, NH, NO, Si,
				Fe, IRR, 1.0, 0, 0, 0);

			/* Zero out the mortality value so we can use generic rate of change equations later */
			FunctGroupArray[guild].processProps[0].mortality = 0.0;

			bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
			bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
			bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
			bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

            bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;

			FunctGroupArray[guild].invertProps->chl = initialBiomass;

			/* Diagnostic information storage */
			bm->atEcologyModule->DebugInfo[guild][processType][DiagnostNH_id]
					= -FunctGroupArray[guild].invertProps->uptakeNH;
			bm->atEcologyModule->DebugInfo[guild][processType][DiagnostDL_id]
					= FunctGroupArray[guild].processProps[cohort].lysis;

			break;
		case SED:

			if((int)(FunctGroupArray[guild].speciesParams[flag_id])){

				//TODO: Comment why this is different.
                if(FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)
                {
                	/*
                	 * Microphytobenthos growth.
					 * The specific growth rate mu is the product of a maximum growth rate, mum, a
					 * light-limitation factor hI, and a nutrient limitation factor, hN.
					 */
                	/* Nutrient limitation allows for N or Si limitation and calculate uptake of NO3, NH4
                	 */
                    Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, initialBiomass,
                    	bm->atEcologyModule->DIN, NH, NO, Si,
                     	Fe, IRR, 1.0, 0, 0, 0);

                    bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
                    bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
                    bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
                    bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;
                    bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;

                    FunctGroupArray[guild].invertProps->chl = initialBiomass;

                     /* Diagnostic information storage */
                    bm->atEcologyModule->DebugInfo[guild][processType][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
                    bm->atEcologyModule->DebugInfo[guild][processType][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

                }
                else{
                	/*Phytoplankton suffer natural mortality in the sediment */
                	FunctGroupArray[guild].processProps[cohort].growth = 0;

                	mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];

    				FunctGroupArray[guild].processProps[cohort].mortality = mL_sp * initialBiomass;
    				bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality;
    				FunctGroupArray[guild].invertProps->chl = initialBiomass;

    				/* Diagnostic information storage */
    				bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality;
                    }

			} else {
				FunctGroupArray[guild].processProps[cohort].mortality = 0.0;
				FunctGroupArray[guild].invertProps->chl = 0.0;
			}
			break;
		case EPIFAUNA:
			IRR = bm->atEcologyModule->localSed[Light_i];

			//TODO: Need to find out why this is so different/.
			if(FunctGroupArray[guild].invert_type == SEAGRASS){

				NH = bm->atEcologyModule->localSed[NH3_i];
				NO = bm->atEcologyModule->localSed[NO3_i];

				area_hab = getAreaHab(bm, guild, 0);

				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, initialBiomass,
					bm->atEcologyModule->DINs, NH, NO, 0, 0,
					IRR, 1.0, FunctGroupArray[guild].speciesParams[mS_id] * bm->atEcologyModule->DIN,
					FunctGroupArray[guild].speciesParams[max_id], area_hab);

				bm->NutsLost[sed_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH / (smLayerThick * sporosity);
				bm->NutsLost[sed_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO / (smLayerThick * sporosity);
				bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality / smLayerThick;

				/* Diagnostic information storage */
				bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNHsed_id]
						= -FunctGroupArray[guild].invertProps->uptakeNH
								/ (smLayerThick * sporosity);
				bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDLsed_id]
						= FunctGroupArray[guild].processProps[cohort].mortality
								/ smLayerThick;
			} else {
				NH = bm->atEcologyModule->localTracer[NH3_i];
				NO = bm->atEcologyModule->localTracer[NO3_i];
				area_hab = getAreaHab(bm, guild, 0);

				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, initialBiomass,
					bm->atEcologyModule->DIN, NH, NO, 0, 0,
					IRR, 1.0, FunctGroupArray[guild].speciesParams[mS_id] * surf_stress,
					FunctGroupArray[guild].speciesParams[max_id], area_hab);

				bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH / wcLayerThick;
				bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO / wcLayerThick;
				bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality / wcLayerThick;

                /* Diagnostic information storage */
				bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH / wcLayerThick;
				bm->atEcologyModule->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].mortality / wcLayerThick;
			}

			break;
		default:
			quit("Process type %d not recognised.\n", processType);
		}
	}
	return TRUE;
}

/***************************************************************************//*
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
 *****************************************************************************/
// InvertConsumers - change name.
int ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
    FPTYPE DL = 0.0;
    FPTYPE DR = 0.0;
    FPTYPE initialBiomass;
    int addGrazeInfo = FALSE;
    FPTYPE mat_pcnt = 0.0;
	FPTYPE DL_DRSplit = FDL_wc;
	int feed_while_spawn = 1;
	int			sp;
	FPTYPE		avail_fishfood = 0;

	int spawn_now = 0;

	FPTYPE PB_scale = p_PBwc;
	FPTYPE BB_scale = 0.0;
	FPTYPE mL_other = 0.0;
	FPTYPE DLsed = 0.0;
	FPTYPE DRsed = 0.0;
	//FPTYPE KDEP_sp = wcLayerThick;
	FPTYPE *tracerArray = getTracerArray(bm, processType);
	FPTYPE hO_SP;
	FPTYPE O2;
	FPTYPE E2_sp, E3_sp, E4_sp;
	FPTYPE bact_DL, bact_DR, sedbact_DL, sedbact_DR;
	FPTYPE eatBiomass = -1;
	//FPTYPE sDLscale;
    int hab;
    int preyID;

	hO_SP = 1.0;
	O2 = tracerArray[Oxygen_i];

	DL = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	DR = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	DLsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	DRsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];

	if(processType == EPIFAUNA)
		initialBiomass = bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
	else
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];

	E2_sp = FunctGroupArray[guild].speciesParams[E2_id];
	E3_sp = FunctGroupArray[guild].speciesParams[E3_id];
	E4_sp = FunctGroupArray[guild].speciesParams[E4_id];

	bact_DL = bm->atEcologyModule->PB_DL * FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];
	bact_DR = bm->atEcologyModule->PB_DR * FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];

    sedbact_DL = bm->atEcologyModule->BB_DL * FunctGroupArray[guild].invertProps->SedBactCoeff[processType];
    sedbact_DR = bm->atEcologyModule->BB_DR * FunctGroupArray[guild].invertProps->SedBactCoeff[processType];

    DL = DL * FunctGroupArray[guild].invertProps->DetCoeff[processType];
    DR = DR  * FunctGroupArray[guild].invertProps->DetCoeff[processType];
    DLsed = DLsed * FunctGroupArray[guild].invertProps->sedDetCoeff[processType];
    DRsed = DRsed* FunctGroupArray[guild].invertProps->sedDetCoeff[processType];

    spawn_now  = (int)(FunctGroupArray[guild].speciesParams[spawn_now_id]);

    /* Calculate the linear mortality due to oxygen */
	hO_SP = Oxygen(bm->O2case, O2,
			FunctGroupArray[guild].speciesParams[KO2_id],
			FunctGroupArray[guild].speciesParams[KO2LIM_id],
			FunctGroupArray[guild].speciesParams[mD_id]);

	/* The mL_other value will be added to the groups linear mortality value FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id]
	 * in Imvertebrate_activites*/
	mL_other = (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id];

	if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
		DL_DRSplit = FDL_benth;
		feed_while_spawn = (int)(FunctGroupArray[guild].speciesParams[feed_while_spawn_id]);

		/* Getting rid of this results in a huge change to output - worried this is a big bug in the original code.
		 * Turning this on effectively add the grazeLive values twice - the are added once in vertebrate activities.
		 *
		 * */
		if(guild == PWNguild_id && cohort == adult_id && processType != EPIFAUNA)
			addGrazeInfo = TRUE;
	}
    if((int)(FunctGroupArray[guild].speciesParams[flag_id]) == TRUE  && (int)(FunctGroupArray[guild].speciesParams[active_id]) == TRUE){
        if( (int)(FunctGroupArray[guild].speciesParams[predcase_id]) == 3 )
            quit("Invalid predcase for %s\n", FunctGroupArray[guild].groupCode);


        if( FunctGroupArray[guild].invertProps->flagLim)
			eatBiomass = max(small_num, initialBiomass * (1.0 - initialBiomass / (FunctGroupArray[guild].speciesParams[max_id] * (area_flat + area_soft) + small_num)));
		else
			eatBiomass = initialBiomass;

        /* All other feeding regimes */
		switch(processType)
		{
			case WC:
				/* Do nothing */
				break;

			case SED:
                addGrazeInfo = FALSE;
				DL_DRSplit = FDL_benth;


//				Prey_Avail(bm, llogfp, guild, FunctGroupArray[guild].speciesParams[KDEP_id], sDLscale, 1.0, 1.0,
//															 PREYinfo, &FunctGroupArray[guild].invertProps->availBB);
//
				/* Availability of sediment fauna */
//				Prey_Avail(bm, llogfp, guild,
//						FunctGroupArray[guild].speciesParams[KDEP_id],
//						bm->atEcologyModule->sDLscale,
//						bm->atEcologyModule->sDRscale,
//						bm->atEcologyModule->sDCscale,
//						PREYinfo,
//						&avail_BB);

				//BB_scale = avail_BB * p_BBben;
				BB_scale = calculateBBScale(bm, llogfp, guild);
				PB_scale = 0;
				E2_sp = 0.0;
				break;

			case EPIFAUNA:

				//sDLscale = min(1,k_refsDL/(DLsed+small_num));

				// Plant efficiency set to 0 for large groups?
				// This because the are handled in water column box?
				if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
					E2_sp = 0.0;
					//spawn_now = (int)(FunctGroupArray[guild].speciesParams[spawn_now_id]);
				}




				// Temp in to test other change.
				if(guild == CEPguild_id){
					BB_scale = 0.0;
				}else{
					BB_scale = calculateBBScale(bm, llogfp, guild);
				}

//				Prey_Avail(bm, llogfp, guild,
//					FunctGroupArray[guild].speciesParams[KDEP_id],
//					bm->atEcologyModule->sDLscale,
//					bm->atEcologyModule->sDRscale,
//					bm->atEcologyModule->sDCscale, PREYinfo,
//					&avail_BB);



				//				Prey_Avail(bm, llogfp, guild, FunctGroupArray[guild].speciesParams[KDEP_id], sDLscale, 1.0, 1.0,
				//															 PREYinfo, &FunctGroupArray[guild].invertProps->availBB);

				// Get rid of the special case - will change output but differences should be small. - they are quite large
				if(guild == PWNguild_id){

					/* The prey availability value has already been scaled by sDLscale in atecology.
					 * Multiplying here actually results in a cancelling of the value when used in the calculations
					 * in invertebrate_activites.
					 */
					DLsed = DLsed * bm->atEcologyModule->sDLscale;

					// Should this always be used for all epibenthic groups?
					// Perhaps this should be a parameter?
					// Think it should be dependent in where the species sits in the water column?
					// Perhaps dependence on the location of the prey? If eating sediment groups then this value
					// should be used else should be using the water column value.
					PB_scale = p_PBben;
					//BB_scale = FunctGroupArray[guild].invertProps->availBB * p_BBben;
					//BB_scale = avail_BB * p_BBben;
				}
				break;
		}

        if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS && cohort == adult_id)
        {
            if((int)(FunctGroupArray[guild].speciesParams[spawn_now_id] == TRUE))
                mat_pcnt = FunctGroupArray[guild].INVpopratio[juv_id][adult_id];
        }

        Avail_Fish(bm, llogfp, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, &avail_fishfood, VERTinfo);

		PREYinfo[availfish_id][wc_id] = avail_fishfood;

		Eat(bm, llogfp, (int)FunctGroupArray[guild].speciesParams[predcase_id], guild, cohort, eatBiomass,
            FunctGroupArray[guild].processProps[cohort].SP_C*hO_SP,
            FunctGroupArray[guild].processProps[cohort].mum,
			FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id],
			FunctGroupArray[guild].speciesParams[vl_id], FunctGroupArray[guild].speciesParams[ht_id],
			FunctGroupArray[guild].speciesParams[E1_id],
			E2_sp, E3_sp, E4_sp, feed_while_spawn, spawn_now,
			mat_pcnt, PREYinfo, GRAZEinfo);

	    Partition_grazed_fish(bm, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, avail_fishfood, GRAZEinfo[availfish_id][wc_id], VERTinfo, llogfp);


		//fprintf(llogfp, "After eat - FunctGroupArray[%d].processProps[%d].GrazeLive = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].GrazeLive);


	    /**
	     * Add up the grazeLive values in the eat order.
	     */
	    for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
	    	sp = groupEatOrder[preyID];

            if(FunctGroupArray[sp].isPrey == TRUE){

				for(hab = wc_id; hab <= epi_id; hab++){
					/* Update the amount of the prey eaten so that groups biomass will reflect how much of it has been eaten */
					FunctGroupArray[sp].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab];
					bm->calcMnumPerPred[sp][guild][current_id] += GRAZEinfo[sp][hab];

					/* If this is done the grazeLive values will have been calculated twice  - the grazelive values are added in eat?*/
					if(addGrazeInfo == TRUE){
						if(FunctGroupArray[sp].invert_type != LAB_DET && FunctGroupArray[sp].invert_type != REF_DET && FunctGroupArray[sp].invert_type != CARRION){
							FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[sp][hab];
						}
					}

					if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){

						//TODO: Get rid of the special case - value should just be added to the process type - might change output.
					//	FunctGroupArray[sp].processProps[0].preyEatenGlobal[processType][hab] += GRAZEinfo[sp][hab];

						if(FunctGroupArray[guild].invert_type == CEP)
							FunctGroupArray[sp].processProps[0].preyEatenGlobal[wc_id][hab] += GRAZEinfo[sp][hab];
						else
							FunctGroupArray[sp].processProps[0].preyEatenGlobal[processType][hab] += GRAZEinfo[sp][hab];
					}
				}
            }
		}

	   // if (addGrazeInfo == TRUE) {
			//fprintf(llogfp, "before Invert_Activities - FunctGroupArray[%d].processProps[%d].GrazeLive = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].GrazeLive);
		//}

	    /*
	     *  Should this be added?
	     *	When calculating the living prey carrion is added
	     *	But when updating grazeLive carrion not added in eat - but its added below?
	     *
	     * */
        if(FunctGroupArray[guild].diagTol == 2 && it_count == 1 && processType == SED){
        	//fprintf(llogfp, "before adding DC Sed - FunctGroupArray[%d].processProps[%d].GrazeLive = %.20e, GRAZEinfo[DCguild_id][sed_id] = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].GrazeLive, GRAZEinfo[DCguild_id][sed_id]);

			FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[DCguild_id][sed_id];

			//fprintf(llogfp, "ater adding DC Sed - FunctGroupArray[%d].processProps[%d].GrazeLive = %.20e, GRAZEinfo[DCguild_id][sed_id] = %.20e\n", guild, cohort, FunctGroupArray[guild].processProps[cohort].GrazeLive, GRAZEinfo[DCguild_id][sed_id]);

        }


		Invert_Activities(bm, llogfp, guild, cohort, initialBiomass, FunctGroupArray[guild].speciesParams[E1_id],
						FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
						bact_DL, bact_DR,
						sedbact_DL, sedbact_DR, PB_scale, BB_scale,
						mL_other, DL_DRSplit,
						DL, DR, DLsed, DRsed, GRAZEinfo);


		//TODO: Replace below with this.
		//updateDetritus(bm, processType, guild, guild, cohort);
		//updateDebugInfo(bm, processType, guild, cohort);

		// TODO: Get rid of the special case.
        if(processType == WC || FunctGroupArray[guild].invert_type == CEP){
        	updateDetritus(bm, WC, guild, guild, cohort);
        	updateDebugInfo(bm, WC, guild, cohort);

        }
        else if(processType == SED){
        	updateDetritus(bm, SED, guild, guild, cohort);
        	updateDebugInfo(bm, SED, guild, cohort);
        }
        else{
        	updateDetritus(bm, EPIFAUNA, guild, guild, cohort);
        	updateDebugInfo(bm, EPIFAUNA, guild, cohort);
        }

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1 && FunctGroupArray[guild].groupType != AGE_STRUCTURED_BIOMASS)
			RecycledNHglobal += FunctGroupArray[guild].processProps[cohort].releaseNH;
    }

    if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        printEatDiagnostics(bm, llogfp, guild, processType, 1);
        /* Print out diagnostic values */
        printEatDiagnostics(bm, llogfp, guild, processType, 4);
        fprintf(llogfp, "ZooPlanktonProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e, bm->NutsProd[sed_id][NH_id] = %.10e\n",
        bm->DetritusProd[sed_id][DLdet_id], bm->NutsProd[sed_id][NH_id]);
    }
    return TRUE;
}
/***************************************************************************//*
 *
 *  /brief The DinoFlag functional groups process function.
 */

int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE	NH, NO, Si, Fe, IRR,initialBiomass, DL, DR;//, DF;
	FPTYPE	DFscale, DFphagotroph, DFgrazeTot;
	FPTYPE *tracerArray;
	int    sp, predcase_sp, inv_feed_while_spawn = 1, inv_spawn_now = 0;
	FPTYPE inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools
    int hab;

    if((int)(FunctGroupArray[guild].speciesParams[flag_id])){


		tracerArray = getTracerArray(bm, processType);
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		switch(processType){
			case WC:
				predcase_sp = (int)(FunctGroupArray[guild].speciesParams[predcase_id]);
				if( predcase_sp == 3 )
					quit("Invalid predcase for %s\n", FunctGroupArray[guild].groupCode);

				NH = tracerArray[NH3_i];
				NO = tracerArray[NO3_i];
				IRR = tracerArray[Light_i];
				Si = tracerArray[Si_i];
				Fe  = tracerArray[MicroNut_i];
				DL  = tracerArray[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
				DR  = tracerArray[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];

				/* Photosynthetic growth - as per the other phototrophs, though there is
				 some increase in efficiency at low light levels, represented here by
				 increasing effective light available */

				if (((IRR / FunctGroupArray[guild].speciesParams[KI_id]) < 0.1) && IRR
						!= 0.0)
					FunctGroupArray[guild].invertProps->SP_IRR
							= FunctGroupArray[guild].speciesParams[KI_id] * (0.01 * IRR
									+ 0.018);
				else
					FunctGroupArray[guild].invertProps->SP_IRR = IRR;

				Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, initialBiomass, bm->atEcologyModule->DIN, NH, NO, Si,
					Fe, FunctGroupArray[guild].invertProps->SP_IRR,
					FunctGroupArray[guild].speciesParams[E1_id], 0, 0, 0);

				/* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
				The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
				First determine potential grazing - dinoflagellates ae reported to feed on-
				flagellates, diatoms, bacteria and cryptophytes */

				if( predcase_sp == 3 )
					quit("Invalid predcase for DF\n");
				else  /* All other feeding regimes */

//					Eat(bm, llogfp, predcase_sp, guild, 0, initialBiomass,
//						FunctGroupArray[guild].processProps[cohort].SP_C,
//						FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id],
//						FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].speciesParams[vl_id],
//						FunctGroupArray[guild].speciesParams[ht_id], FunctGroupArray[guild].speciesParams[E1_id],
//						FunctGroupArray[guild].speciesParams[E1_id], 0.0, FunctGroupArray[guild].speciesParams[E1_id],
//						inv_feed_while_spawn, inv_spawn_now,
//						inv_mat_pcnt, PREYinfo, GRAZEinfo);
					Eat(bm, llogfp, predcase_sp, guild, cohort, initialBiomass,
						FunctGroupArray[guild].processProps[cohort].SP_C,
						FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id],
						FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].speciesParams[vl_id],
						FunctGroupArray[guild].speciesParams[ht_id], FunctGroupArray[guild].speciesParams[E1_id],
						FunctGroupArray[guild].speciesParams[E2_id], FunctGroupArray[guild].speciesParams[E3_id],
						FunctGroupArray[guild].speciesParams[E4_id],
						inv_feed_while_spawn, inv_spawn_now,
						inv_mat_pcnt, PREYinfo, GRAZEinfo);



				GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][processType] = (GRAZEinfo[bm->atEcologyModule->LabDetIndex][processType] * bm->atEcologyModule->PB_DL / (DL + small_num)
				+ GRAZEinfo[bm->atEcologyModule->RefDetIndex][processType] * bm->atEcologyModule->PB_DR / (DR + small_num)) * p_PBwc;

				FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[bm->atEcologyModule->pelagicBactIndex][processType] + GRAZEinfo[bm->atEcologyModule->LabDetIndex][processType] + GRAZEinfo[bm->atEcologyModule->RefDetIndex][processType];

				/* Phagotrophic growth tops photosynthetic growth up to the maximum possible
				if nutrients non-limiting unless this is more than could be physically grazed
				(as that's where the extra nutrient is coming from) and then grazing sets the
				addition growth.*/
				DFphagotroph = min(FunctGroupArray[guild].processProps[cohort].GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
				FunctGroupArray[guild].processProps[cohort].growth += FunctGroupArray[guild].speciesParams[E1_id] * DFphagotroph;

				/* Scale grazing to match what is actually required if could graze more than
				is needed to match potential nutrient non-limited phototrophic growth */
				DFscale = DFphagotroph / (FunctGroupArray[guild].processProps[cohort].GrazeLive + small_num);

				for(sp = 0; sp < bm->K_num_tot_sp; sp++){
					if(FunctGroupArray[guild].isPrey == TRUE){
						for(hab = wc_id; hab <= epi_id; hab++){
							FunctGroupArray[guild].processProps[0].preyEaten[hab] +=  GRAZEinfo[sp][hab] * DFscale;
							bm->calcMnumPerPred[sp][guild][current_id] += GRAZEinfo[sp][hab] * DFscale;
						}
					}
				}

				DFgrazeTot = FunctGroupArray[guild].processProps[cohort].GrazeLive * DFscale;

				/* Must modify nutrient stress related lysis of dinoflagellates to take
				into account mitigating effects of phagotrophy) - if grazing more than
				what's needed to garner nutrients for photosynthesis then as if hN = 1.0
				otherwise have contribution of hN = the proportion of photosynthetic nutrient
				need made up by the grazing. */
				FunctGroupArray[guild].processProps[cohort].lysis = FunctGroupArray[guild].speciesParams[KLYS_id] * initialBiomass / (FunctGroupArray[guild].invertProps->hN + DFscale * (1.0 - FunctGroupArray[guild].invertProps->hN) + 0.1);

				/* Unlike other consumers there is no excretion (production of NH) as
				assimilation efficiency not growth was used in determining N obtained by
				phagotrophy. */

				bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
				bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
				bm->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
				bm->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

				bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[bm->atEcologyModule->RefDetIndex][wc_id];
				bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[bm->atEcologyModule->LabDetIndex][wc_id];
				bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;

				FunctGroupArray[guild].invertProps->chl = initialBiomass;

				/* Diagnostic information storage */
				bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
				bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

				break;
			case SED:
				FunctGroupArray[guild].processProps[cohort].mortality = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id] * initialBiomass;
				bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality;
				FunctGroupArray[guild].invertProps->chl = initialBiomass;

				/* Diagnostic information storage */
				bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality;
				break;
		}

    }
    if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "DinoFlagProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e\n", bm->DetritusProd[sed_id][DLdet_id]);
        printEatDiagnostics(bm, logfp, guild, processType, 1);
    }
    return TRUE;
}
/***************************************************************************//*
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
 *****************************************************************************/
int PelagicBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE *tracerArray;
	FPTYPE NH, NO, Si, Fe, IRR, PB, DL, DR,  O2;
    FPTYPE mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];
	FPTYPE hO_SP;
	FPTYPE potential_PB;
    if((int)(FunctGroupArray[guild].speciesParams[flag_id])){

		tracerArray = getTracerArray(bm, processType);

		 O2 = tracerArray[Oxygen_i];
		 NH = tracerArray[NH3_i];
         NO = tracerArray[NO3_i];
         IRR = tracerArray[Light_i];
         Si = tracerArray[Si_i];
         Fe  = tracerArray[MicroNut_i];
		 DL  = tracerArray[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
		 DR  = tracerArray[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
         PB = tracerArray[FunctGroupArray[guild].totNTracers[0]];

         if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
			fprintf(llogfp, "PelagicBactProcess parameters: mL_sp = %e, FunctGroupArray[guild].speciesParams[mO_id] = %e, FunctGroupArray[PBguild_id].speciesParams[E3_id] = %e, FunctGroupArray[PBguild_id].speciesParams[FDMort_id] = %e\n",
					mL_sp,
					FunctGroupArray[guild].speciesParams[mO_id],
					FunctGroupArray[guild].speciesParams[E3_id],
					FunctGroupArray[guild].speciesParams[FDMort_id]
					                                          );
		}


         hO_SP = Oxygen(2, O2,
				FunctGroupArray[guild].speciesParams[KO2_id],
				FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);


        potential_PB = FunctGroupArray[guild].processProps[cohort].mum * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
            + XPB_DR * DR + small_num))), k_PB);

       // bm->atEcologyModule->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small_num);
       // bm->atEcologyModule->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small_num);

        if(flagkdrop)
            potential_PB = FunctGroupArray[guild].processProps[cohort].mum * (bm->atEcologyModule->PB_DL * (1.0 - pow(bm->atEcologyModule->PB_DL/(XPB_DL * DL),3.0))
                + bm->atEcologyModule->PB_DR * (1.0 - pow(bm->atEcologyModule->PB_DR/(XPB_DR * DR),3.0)));

        FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_PB);
		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * bm->atEcologyModule->PB_DL / (PB * FunctGroupArray[guild].speciesParams[E3_id] + small_num);
        FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * bm->atEcologyModule->PB_DR / (PB * FunctGroupArray[guild].speciesParams[E4_id] + small_num);
        FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id]) * PB;

		FunctGroupArray[guild].processProps[cohort].prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id])
				+  FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[guild].speciesParams[FDMort_id]) * FPB_DR;

        FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id])
            +  FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[guild].speciesParams[FDMort_id]) * FPB_DON * (1.0 - FPB_DR);

        FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id])) * (1.0 - FPB_DR - FPB_DON * (1.0 - FPB_DR))
            + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id]) * (1.0 - FPB_DON * (1.0 - FPB_DR))
            +  FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[guild].speciesParams[FDMort_id] * FPB_DR - FunctGroupArray[guild].speciesParams[FDMort_id] * FPB_DON * (1.0 - FPB_DR));

        FunctGroupArray[guild].invertProps->nitrif = K_nit * NH * Susp_Sed / (K_conc + small_num);

        /* Diagnostic information storage */
        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH - FunctGroupArray[guild].invertProps->nitrif;
        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDL_id] = - FunctGroupArray[guild].invertProps->uptakeDL;
        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - FunctGroupArray[guild].invertProps->uptakeDR;

		bm->atEcologyModule->DebugFluxInfo[guild][processType][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
		bm->atEcologyModule->DebugFluxInfo[guild][processType][loss_id] =
			FunctGroupArray[guild].processProps[cohort].mortality
			+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
			fprintf(llogfp, "PelagicBactProcess outcomes: growth = %e, uptakeDL = %e, uptakeDR = %e, mortality = %e, prodnDR = %e, prodnDON = %e, releaseNH = %e, nitrif = %e \n",
					FunctGroupArray[guild].processProps[cohort].growth,
					FunctGroupArray[guild].invertProps->uptakeDL,
					FunctGroupArray[guild].invertProps->uptakeDR,
					FunctGroupArray[guild].processProps[cohort].mortality,
					FunctGroupArray[guild].processProps[cohort].prodnDR,
					FunctGroupArray[guild].invertProps->prodnDON,
					FunctGroupArray[guild].processProps[cohort].releaseNH,
					FunctGroupArray[guild].invertProps->nitrif
					);		}


	}
	return TRUE;
}

/***************************************************************************//*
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
 *****************************************************************************/
int SedBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE mL_sp;
	FPTYPE hO_SP, BB_DL, BB_DR, potential_BB, DL, DR, O2;
	FPTYPE *tracerArray = getTracerArray(bm, processType);
	FPTYPE biomass;

    if((int)(FunctGroupArray[guild].speciesParams[flag_id])){

		mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];
		DL  = tracerArray[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
		DR  = tracerArray[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
		O2 = tracerArray[Oxygen_i];
		biomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];
		tracerArray = getTracerArray(bm, processType);

		//TODO: See if i can merge this code with the code in calculateSedBactScale().
		hO_SP = Oxygen(1, O2, FunctGroupArray[guild].speciesParams[KO2_id],
				FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);

		BB_DL = biomass * Bact_stim * XBB_DL * DL * hO_SP
			/ (Bact_stim * XBB_DL * DL * hO_SP + Bact_stim * XBB_DR * DR * hO_SP + small_num);
		BB_DR = biomass * Bact_stim * XBB_DR * DR * hO_SP
			/ (Bact_stim * XBB_DL * DL * hO_SP + Bact_stim * XBB_DR * DR * hO_SP + small_num);

		if(flagkdrop){
			potential_BB = FunctGroupArray[guild].processProps[cohort].mum * (BB_DL * (1.0 - pow(BB_DL/(XBB_DL * DL),3.0))
				+ BB_DR * (1.0 - pow(BB_DR/(XBB_DR * DR),3.0)));
		}else{
			potential_BB = biomass * FunctGroupArray[guild].processProps[cohort].mum
				* pow(max(0.0,(1.0 - biomass / (Bact_stim * XBB_DL * DL * hO_SP + Bact_stim * XBB_DR * DR * hO_SP + small_num))), k_BB);
		}

		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_BB);
		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * BB_DL / (biomass * FunctGroupArray[guild].speciesParams[E3_id]);
		FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * BB_DR / (biomass * FunctGroupArray[guild].speciesParams[E4_id]);
		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id]) * biomass;
		FunctGroupArray[guild].processProps[cohort].prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id]) + FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[guild].speciesParams[FDMort_id]) * FBB_DR;
		FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id])
			+ FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[guild].speciesParams[FDMort_id]) * FBB_DON * (1.0 - FBB_DR);
		FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[guild].speciesParams[E3_id])) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR))
			+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[guild].speciesParams[E4_id]) * (1.0 - FBB_DON * (1.0 - FBB_DR))
			+ FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[guild].speciesParams[FDMort_id] * FBB_DR - FunctGroupArray[guild].speciesParams[FDMort_id] * FBB_DON * (1.0 - FBB_DR));

		/* Diagnostic information storage */
		//updateDebugInfo(bm, guild, processType, cohort);
		/* Diagnostic information storage */
		bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostNHsed_id]
				= FunctGroupArray[guild].processProps[cohort].releaseNH;
		bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id]
				= -FunctGroupArray[guild].invertProps->uptakeDL;
		bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDRsed_id]
				= FunctGroupArray[guild].processProps[cohort].prodnDR
						- FunctGroupArray[guild].invertProps->uptakeDR;
    }
    return TRUE;
}
/***************************************************************************//*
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
 *****************************************************************************/
int EpibenthicInvertProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	int preyID;
	FPTYPE *tracerArray = getTracerArray(bm, processType);
	FPTYPE biomass;
	FPTYPE eatBiomass;
	FPTYPE hO_SP;
	FPTYPE area_hab;
	FPTYPE NumSp, x_Sp;
	FPTYPE Crwd_Effect = 1.0;
	FPTYPE O2 = bm->atEcologyModule->localTracer[Oxygen_i];
	FPTYPE DR = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	FPTYPE DL = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	FPTYPE DLsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	FPTYPE DRsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	int	   inv_feed_while_spawn = 1;
    int	   inv_spawn_now = 0;
	FPTYPE   inv_mat_pcnt = 0.0;	// As want all to spawn as included in growth for invertebrate pools
	FPTYPE BB_scale;
	int sp;
	FPTYPE avail_fishfood = 0.0, grazeFISH;
//	FPTYPE E2_sp = FunctGroupArray[guild].speciesParams[E1_id];
	//FPTYPE E2_sp = FunctGroupArray[guild].speciesParams[E2_id];
	int hab;

	int predcase_sp = (int)(FunctGroupArray[guild].speciesParams[predcase_id]);

    /* Check that we are within the acceptable depth range for this group */
    if((int)(FunctGroupArray[guild].speciesParams[flag_id]) && (int)(FunctGroupArray[guild].speciesParams[active_id])
        && (current_depth <= (-1*FunctGroupArray[guild].speciesParams[mindepth_id])
        && current_depth >= (-1*FunctGroupArray[guild].speciesParams[maxdepth_id]))){

		if( predcase_sp == 3 )
			quit("Invalid predcase for %s\n", FunctGroupArray[guild].groupCode);

		biomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
		eatBiomass = biomass;
		area_hab = getAreaHab(bm, guild, 0);

        if(FunctGroupArray[guild].diagTol < 2){
    		if(!FunctGroupArray[guild].invertProps->flagLim){
    			eatBiomass = max(small_num, biomass * (1.0 - biomass / (FunctGroupArray[guild].speciesParams[max_id] * area_hab + small_num)));

    		} else {
    			NumSp = biomass - FunctGroupArray[guild].speciesParams[low_id] * area_hab;
    			if( NumSp > 0.0 ) {
    				x_Sp = NumSp*MichMent(NumSp, FunctGroupArray[guild].speciesParams[sat_id] * area_hab);
    				Crwd_Effect = 1.0 - MichMent(x_Sp, FunctGroupArray[guild].speciesParams[thresh_id] * area_hab);
    			} else{
    				Crwd_Effect = 1.0;
    			}
    			eatBiomass = biomass;
    		}
        }

        /* Calculate the oxygen limitation */
		hO_SP = Oxygen(bm->O2case, O2,
				FunctGroupArray[guild].speciesParams[KO2_id],
				FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);

		if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
			fprintf(llogfp, "EpibenthicInvert process: hO_SP = %e, Crwd_Effect = %e, low = %e, area_hab = %e, sat = %e, thresh = %e\n",
					hO_SP, Crwd_Effect, FunctGroupArray[guild].speciesParams[low_id], area_hab,
					FunctGroupArray[guild].speciesParams[sat_id],
					 FunctGroupArray[guild].speciesParams[thresh_id]
					);

		}

		/* Calculate the availability of sediment fauna and thus the BB_scale value */
		BB_scale = calculateBBScale(bm, llogfp, guild);


		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].processProps[cohort].sn, &avail_fishfood, VERTinfo);
			PREYinfo[availfish_id][processType] = avail_fishfood;
		}

		/* All other feeding regimes */
		Eat(bm, llogfp, predcase_sp, guild,  0, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C*hO_SP*Crwd_Effect,
				FunctGroupArray[guild].processProps[cohort].mum,
				FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].speciesParams[vl_id],
				FunctGroupArray[guild].speciesParams[ht_id], FunctGroupArray[guild].speciesParams[E1_id],
				FunctGroupArray[guild].speciesParams[E2_id], FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
				inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			grazeFISH = GRAZEinfo[availfish_id][processType];
			Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].processProps[cohort].sn, avail_fishfood, grazeFISH, VERTinfo, llogfp);
		}

		/* Update the prey eaten arrays so the prey biomass values can be adjusted accordingly */
		for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
			sp = groupEatOrder[preyID];

            if(FunctGroupArray[sp].isPrey == TRUE){

               for(hab = wc_id; hab <= epi_id; hab++){
	                FunctGroupArray[sp].processProps[cohort].preyEaten[hab] += GRAZEinfo[sp][hab];
	                bm->calcMnumPerPred[sp][guild][current_id] += GRAZEinfo[sp][hab];
	                if(FunctGroupArray[guild].diagTol == 2 && it_count == 1)
	                    FunctGroupArray[sp].processProps[cohort].preyEatenGlobal[epi_id][hab] += GRAZEinfo[sp][hab];

            	}
            }
        }

		if (FunctGroupArray[guild].diagTol < 2) {
			/** BFS also take up DR, leading to transfer to the bay bed  **/
			// TODO: This should be any BF values - make k_trans species specific. Add to the species param input stuff.
//			if (guild == BFFguild_id || guild == BFDguild_id)
//				FunctGroupArray[guild].invertProps->transDR = DR
//						* FunctGroupArray[guild].processProps[cohort].CLEAR;
//			else
				FunctGroupArray[guild].invertProps->transDR = DR
						* FunctGroupArray[guild].processProps[cohort].CLEAR
						* FunctGroupArray[guild].speciesParams[k_trans_id];
		} else {
			FunctGroupArray[guild].invertProps->transDR = 0.0;
		}

		/**
		Natural mortality.- Benthic filter feeders suffer quadratic mortality:
		Production of detritus, release of NH3 - Benthic feeders produce both NH3 and
		labile detritus. There are different fractions for feeding on labile detritus.
		**/
		Invert_Activities(bm, llogfp, guild, cohort, biomass, FunctGroupArray[guild].speciesParams[E1_id],
			FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
			bm->atEcologyModule->PB_DL, bm->atEcologyModule->PB_DR, bm->atEcologyModule->BB_DL,
			bm->atEcologyModule->BB_DR,
			p_PBben, BB_scale, (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id],
			FDL_benth, DL, DR, DLsed * bm->atEcologyModule->sDLscale, DRsed, GRAZEinfo);

		/* Update the detritus arrays */
		updateDetritus(bm, EPIFAUNA, guild, guild, cohort);
		updateDebugInfo(bm, EPIFAUNA, guild, cohort);

	} else {
		FunctGroupArray[guild].invertProps->transDR = 0.0;
	}
	if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
       printEatDiagnostics(bm, logfp, guild, processType, 1);
	   fprintf(llogfp, "EpibenthicInvertProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e, bm->NutsProd[sed_id][NH_id] = %.10e\n",
	   bm->DetritusProd[sed_id][DLdet_id], bm->NutsProd[sed_id][NH_id]);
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
int SedEpOtherProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	int preyID;
	FPTYPE depth_scalar = 1.0;
	int flag_sp, active_sp, predcase_sp;
	FPTYPE biomass, eatBiomass;
	FPTYPE hO_SP;
	FPTYPE O2 = bm->atEcologyModule->localTracer[Oxygen_i];
	FPTYPE DL = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	FPTYPE DR = bm->atEcologyModule->localTracer[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	FPTYPE DLsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
	FPTYPE DRsed = bm->atEcologyModule->localSed[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
	//FPTYPE sDLscale = min(1,k_refsDL/(DLsed+small_num));
	FPTYPE BB_scale;
	int inv_feed_while_spawn = 1;
	int inv_spawn_now = 0;
	double inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	int sp;
	int hab;
	int prey;


	FPTYPE prey_avail = 0.0;

	flag_sp = (int)(FunctGroupArray[guild].speciesParams[flag_id]);
	biomass = bm->atEcologyModule->localEpi[FunctGroupArray[guild].totNTracers[cohort]];
	active_sp = (int)(FunctGroupArray[guild].speciesParams[active_id]);
	predcase_sp = (int)(FunctGroupArray[guild].speciesParams[predcase_id]);
	if(flag_sp && active_sp){

		if( FunctGroupArray[guild].invertProps->flagLim )
			eatBiomass = max(small_num, biomass * (1.0 - biomass / FunctGroupArray[guild].speciesParams[max_id]));
		else
			eatBiomass = biomass;

		hO_SP = Oxygen(bm->O2case, O2,
				FunctGroupArray[guild].speciesParams[KO2_id],
				FunctGroupArray[guild].speciesParams[KO2LIM_id],
				FunctGroupArray[guild].speciesParams[mD_id]);

		BB_scale = calculateBBScale(bm, llogfp, guild);
//
//		Prey_Avail(bm, llogfp, guild,
//			FunctGroupArray[guild].speciesParams[KDEP_id],
//			bm->atEcologyModule->sDLscale,
//			bm->atEcologyModule->sDRscale,
//			bm->atEcologyModule->sDCscale,
//			PREYinfo,
//			&avail_BB);

//		Prey_Avail(bm, llogfp, guild, FunctGroupArray[guild].speciesParams[KDEP_id], bm->atEcologyModule->sDLscale, 1.0, 1.0,
//			PREYinfo, &avail_BB);


		/* BG can access PS and PL in the sediment */
		if(FunctGroupArray[guild].speciesParams[KDEP_id] < O2depth){
			/* Calculate the depeth scalar - otherwise it will just be 1.0 */
			depth_scalar = (O2depth - FunctGroupArray[guild].speciesParams[KDEP_id])/(O2depth + small_num);
		}

		for(prey = 0; prey < bm->K_num_tot_sp; prey++){
			if(		FunctGroupArray[prey].invert_type == LG_PHY ||
					FunctGroupArray[prey].invert_type == SM_PHY  ||
					FunctGroupArray[prey].invert_type == DINOFLAG
				){
				Avail(0, bm->atEcologyModule->localSed[FunctGroupArray[prey].totNTracers[0]],
						FunctGroupArray[guild].speciesParams[KDEP_id], &prey_avail);

				prey_avail = prey_avail * depth_scalar;
				/* Update prey availability */
				PREYinfo[prey][sed_id] = prey_avail;

			}
		}


		if( predcase_sp == 3 )
			quit("Invalid predcase for %s\n", FunctGroupArray[guild].groupCode);

		/* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
		the total population size that benthic deposit feeders can grow to, as they are
		restricted to the oxygenated zone and so have a limited habitat  */
//		Eat(bm, llogfp, predcase_sp, guild, 0, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C *hO_SP, FunctGroupArray[guild].processProps[cohort].mum,
//				FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].speciesParams[vl_id],
//				FunctGroupArray[guild].speciesParams[ht_id],
//				0.0, FunctGroupArray[guild].speciesParams[E1_id],  FunctGroupArray[guild].speciesParams[E3_id], 0.0,
//				inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);



//		printf("FunctGroupArray[guild].speciesParams[E1_id] = %e, FunctGroupArray[guild].speciesParams[E2_id] = %e,FunctGroupArray[guild].speciesParams[E3_id]= %e, FunctGroupArray[guild].speciesParams[E4_id] = %e\n",
//				FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E2_id],
//				FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id]);
//
//		quit("");

		Eat(bm, llogfp, predcase_sp, guild, 0, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C *hO_SP, FunctGroupArray[guild].processProps[cohort].mum,
				FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].speciesParams[vl_id],
				FunctGroupArray[guild].speciesParams[ht_id],
				FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E2_id],
				FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
				inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);


		for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
			sp = groupEatOrder[preyID];
			if(FunctGroupArray[sp].isPrey == TRUE){
				for(hab = 0; hab <= epi_id; hab++){
				  if(	FunctGroupArray[sp].invert_type != LG_PHY &&
						FunctGroupArray[sp].invert_type != DINOFLAG &&
						FunctGroupArray[sp].invert_type != SM_PHY){
						FunctGroupArray[sp].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab];
						FunctGroupArray[sp].processProps[0].preyEatenGlobal[epi_id][hab] += GRAZEinfo[sp][hab];

						bm->calcMnumPerPred[sp][guild][current_id] += GRAZEinfo[sp][hab];

				  }
				}
			}
			if(	FunctGroupArray[sp].invert_type == LG_PHY ||
				FunctGroupArray[sp].invert_type == DINOFLAG ||
				FunctGroupArray[sp].invert_type == SM_PHY){
				FunctGroupArray[guild].processProps[cohort].GrazeLive += FunctGroupArray[sp].processProps[0].preyEaten[sed_id];
			}

		}

		Invert_Activities(bm, llogfp, guild, cohort, biomass, FunctGroupArray[guild].speciesParams[E2_id],
			FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id],
			bm->atEcologyModule->PB_DL, bm->atEcologyModule->PB_DR, bm->atEcologyModule->BB_DL,
			bm->atEcologyModule->BB_DR,
			p_PBben, BB_scale, (1.0 - hO_SP) * FunctGroupArray[guild].speciesParams[mO_id],
			FDL_benth, DL, DR, DLsed * bm->atEcologyModule->sDLscale, DRsed, GRAZEinfo);

		updateDetritus(bm, EPIFAUNA, guild, guild, cohort);
		/* Diagnostic information storage */
		updateDebugInfo(bm, EPIFAUNA, guild, cohort);
	}
	if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
	   printEatDiagnostics(bm, logfp, guild, processType, 1);
	   fprintf(llogfp, "SedEpOtherProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e, bm->NutsProd[sed_id][NH_id] = %.10e\n",
	   bm->DetritusProd[sed_id][DLdet_id], bm->NutsProd[sed_id][NH_id]);
	}
	return TRUE;
}
/***************************************************************************//*
 *  \brief The process function for the Lab det functional group.
 *
 * 	Remineralization of detritus.- only used when bacteria off.
 *
 *	Labile detritus breaks down at a fixed specific rate r_DL. A fraction FDSON_D
 *  is converted to DON, and a fraction FDR_DL to refractory detritus, DR, with
 *	the remainder released as ammonia, NH.
 *
 *****************************************************************************/
int LabileDetritusProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE DL;

	if(processType == WC)
		DL = bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
	else
		DL = bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[cohort]];

	if(((int)(FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].speciesParams[flag_id]) && processType == WC) ||
		((int)(FunctGroupArray[bm->atEcologyModule->sedBactIndex].speciesParams[flag_id]) && processType == SED)){
		FunctGroupArray[guild].invertProps->brokenDown = 0.0;
		FunctGroupArray[guild].invertProps->remin = 0.0;
		FunctGroupArray[guild].invertProps->solDON = 0.0;
		FunctGroupArray[guild].processProps[0].prodnDR = 0.0;
	}
	else {

//		  DLbreak = r_DL * DL;
//        DLremin = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->brokenDown * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));
//        DLsolDON = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->brokenDown * FDON_D*(1.0 - FDR_DL);
//        DLprodnDR = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->brokenDown * FDR_DL;

		FunctGroupArray[guild].invertProps->brokenDown = r_DL * DL;
		FunctGroupArray[guild].invertProps->remin = FunctGroupArray[guild].invertProps->brokenDown * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));
        FunctGroupArray[guild].invertProps->solDON = FunctGroupArray[guild].invertProps->brokenDown * FDON_D * (1.0 - FDR_DL);
        FunctGroupArray[guild].processProps[0].prodnDR = FunctGroupArray[guild].invertProps->brokenDown * FDR_DL;
        if(processType == WC){
	        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostNH_id] =  FunctGroupArray[guild].invertProps->remin;
	        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDL_id] = -FunctGroupArray[guild].invertProps->brokenDown;
	        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[0].prodnDR;
        }else{
	        bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->remin;
	        bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] = - FunctGroupArray[guild].invertProps->brokenDown;
	        bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].processProps[0].prodnDR;
        }
	}

    return TRUE;
}


/***************************************************************************//*
 *  \brief The process function for the Lab det functional group.
 *
 * Refractory detritus breaks down at a rate r_DR, and a proportion FDSON_D is
 * solubilised to DON, so:
 *	This only happens if pelagic bacteria is not turned on.
 *
 *****************************************************************************/
int RefractoryDetritusProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE DR;

	if(processType == WC)
		DR = bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
	else
		DR = bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[cohort]];

	if(((int)(FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].speciesParams[flag_id]) && processType == WC) ||
		((int)(FunctGroupArray[bm->atEcologyModule->sedBactIndex].speciesParams[flag_id]) && processType == SED)){
		FunctGroupArray[guild].invertProps->remin = 0.0;
		FunctGroupArray[guild].invertProps->solDON = 0.0;
	}
	else {
		//DRremin = r_DR * DR * (1.0 - FDON_D);
        //DRsolDON = r_DR * DR * FDON_D;
        FunctGroupArray[guild].invertProps->remin = r_DR * DR * (1.0 - FDON_D);
        FunctGroupArray[guild].invertProps->solDON = r_DR * DR * FDON_D;
   		//bm->atEcologyModule->DebugInfo[bm->atEcologyModule->RefDetIndex][wc_id][DiagnostNH_id] = DRremin;
   		if(processType == WC)
        	bm->atEcologyModule->DebugInfo[guild][processType][DiagnostNH_id] = FunctGroupArray[guild].invertProps->remin;
        else
        	bm->atEcologyModule->DebugInfo[guild][processType][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->remin;
	}
	return TRUE;
}


/***************************************************************************//*
 *  \brief The process function for the Lab det functional group.
 *
 * 	Carrion is assumed to be the whole carcasses before action of bacteria.
 * 	Once the carrion has disintegrated into labile detritus (happens on the order of a day
 *	then it is available to bacteria (not exactly right, but is easier to handle and
 *	doesn't introduce a great lag). Here carrion break down from big chunks (carcasses)
 *	to labile and refractory detritus.
 *
 *****************************************************************************/
int CarrionProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE DC;

	if(processType == WC)
		DC = bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
	else
		DC = bm->atEcologyModule->localSed[FunctGroupArray[guild].totNTracers[cohort]];

    if(it_count == 1){
        FunctGroupArray[guild].invertProps->brokenDown = r_DC * DC;
        FunctGroupArray[guild].processProps[0].prodnDR = FunctGroupArray[guild].invertProps->brokenDown * FDR_DC;
        FunctGroupArray[guild].processProps[0].prodnDL = FunctGroupArray[guild].invertProps->brokenDown * (1.0 - FDR_DC);

		bm->DetritusProd[processType][DRdet_id] += FunctGroupArray[guild].processProps[0].prodnDR;
        bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[0].prodnDL;

        /* Update global fluxes */
        bm->DetritusProdGlobal[processType][processType][DRdet_id] += FunctGroupArray[guild].processProps[0].prodnDR;
        bm->DetritusProdGlobal[processType][processType][DLdet_id] += FunctGroupArray[guild].processProps[0].prodnDL;

		if(processType == WC){

	        /* Diagnostic information storage */
	        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[0].prodnDL;
	        bm->atEcologyModule->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[0].prodnDR;
		}
		else{

	        /* Diagnostic information storage */
            bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].prodnDR;
            bm->atEcologyModule->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].prodnDL;

		}

    }
	return TRUE;
}
