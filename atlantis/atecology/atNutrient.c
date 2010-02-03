/**
 *	\file This file contains rate of change functions for nutrients.
 *
 *
 *	Revision History:
 *
 *  21-04-2009 Bec Gorton
 *  Added the RefractoryDetritusROC function to calculate the DR rate of change.
 *  Added the rest of the nutrient flux calculations.
 *
 *	@author Bec Gorton 20/April/2009
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"

/**
 * \brief Calculate the Refractory Detritus flux.
 *
 *
 */
void RefractoryDetritusROC(MSEBoxModel *bm, FILE *llogfp, int processType, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	int guild;
	FPTYPE gain, loss;

	switch (processType) {
	case WC:
		gain = 0.0;
		loss = 0.0;

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == REF_DET || FunctGroupArray[guild].invert_type == PL_BACT) {
				gain += FunctGroupArray[guild].processProps[0].prodnDR;
				loss += FunctGroupArray[guild].invertProps->remin + FunctGroupArray[guild].invertProps->solDON + FunctGroupArray[guild].invertProps->uptakeDR;
			}
		}
		localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] = gain - loss + bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[wc_id][DRdet_id];

		DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = gain - loss;

		DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostDR_id] = localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		DebugFluxInfo[RefDetIndex][WC][gain_id] = gain + bm->DetritusProd[wc_id][DRdet_id];
		DebugFluxInfo[RefDetIndex][WC][loss_id] = loss + bm->DetritusLost[wc_id][DRdet_id];

		break;
	case SED:
		gain = 0.0;
		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == REF_DET || FunctGroupArray[guild].invert_type
					== SED_BACT) {
				gain += FunctGroupArray[guild].processProps[0].prodnDR;
				loss += FunctGroupArray[guild].invertProps->remin + FunctGroupArray[guild].invertProps->solDON + FunctGroupArray[guild].invertProps->uptakeDR;
			}
		}

		localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] = gain - loss + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[SED][DRdet_id];

		DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = gain - loss;

		DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostDRsed_id] = localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		DebugFluxInfo[RefDetIndex][SED][gain_id] = gain + bm->DetritusProd[sed_id][DRdet_id];
		DebugFluxInfo[RefDetIndex][SED][loss_id] = loss + bm->DetritusLost[SED][DRdet_id];

		break;
	case EPIFAUNA:

		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == FALSE) {
				loss += FunctGroupArray[guild].invertProps->transDR;
			}
		}

		localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] += bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[WC][DRdet_id] - loss / wcLayerThick;
		DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDR_id] = -loss / wcLayerThick;
		DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDR_id] = localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		DebugFluxInfo[RefDetIndex][WC][gain_id] = bm->DetritusProd[WC][DRdet_id];
		DebugFluxInfo[RefDetIndex][WC][loss_id] = bm->DetritusLost[WC][DRdet_id] + loss / wcLayerThick;

		/**
		 Refractory Detritus in the sediment. Material from discarded benthic invertebrate and primary
		 producer bycatch is deposited in refractory detritus as little available biomass involved.
		 **/
		localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] += loss / smLayerThick + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[SED][DRdet_id];

		DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDRsed_id] = loss / smLayerThick;
		DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDRsed_id] = localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		DebugFluxInfo[RefDetIndex][SED][gain_id] = bm->DetritusProd[sed_id][DRdet_id] + loss / smLayerThick;
		DebugFluxInfo[RefDetIndex][SED][loss_id] = bm->DetritusLost[SED][DRdet_id];

		break;
	}
}

/**
 * \brief Calculate the Labile Detritus flux.
 *
 *
 */
void LabileDetritusROC(MSEBoxModel *bm, FILE *llogfp, int processType, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	int guild;
	FPTYPE loss;

	switch (processType) {
	case WC:
		loss = FunctGroupArray[LabDetIndex].invertProps->brokenDown + FunctGroupArray[pelagicBactIndex].invertProps->uptakeDL;

		localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] = bm->DetritusProd[wc_id][DLdet_id] - bm->DetritusLost[wc_id][DLdet_id] - loss;

		/* The remin value */
		DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = -loss;

		/* The DL flux */
		DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostDL_id] = localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		DebugFluxInfo[LabDetIndex][WC][gain_id] = bm->DetritusProd[wc_id][DLdet_id];
		DebugFluxInfo[LabDetIndex][WC][loss_id] = bm->DetritusLost[wc_id][DLdet_id] + loss;

		break;
	case SED:
		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == SED_BACT) {
				loss += FunctGroupArray[guild].invertProps->brokenDown + FunctGroupArray[guild].invertProps->uptakeDL;
			}
		}
		localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] = bm->DetritusProd[sed_id][DLdet_id] - bm->DetritusLost[SED][DLdet_id] - loss;

		DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = -loss;

		DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostDLsed_id] = localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		DebugFluxInfo[LabDetIndex][SED][gain_id] = bm->DetritusProd[sed_id][DLdet_id];
		DebugFluxInfo[LabDetIndex][SED][loss_id] = bm->DetritusLost[SED][DLdet_id] + loss;

		break;
	case EPIFAUNA:
		/**
		 Labile detritus in the water column
		 **/

		localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] += bm->DetritusProd[wc_id][DLdet_id] - bm->DetritusLost[WC][DLdet_id];

		DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDL_id] = localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		DebugFluxInfo[LabDetIndex][WC][gain_id] = bm->DetritusProd[WC][DLdet_id];
		DebugFluxInfo[LabDetIndex][WC][loss_id] = bm->DetritusLost[WC][DLdet_id];

		/**
		 Labile detritus in sediment.
		 **/
		localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] += bm->DetritusProd[sed_id][DLdet_id] - bm->DetritusLost[SED][DLdet_id];

		DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDLsed_id] = localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		DebugFluxInfo[LabDetIndex][SED][gain_id] = bm->DetritusProd[SED][DLdet_id];
		DebugFluxInfo[LabDetIndex][SED][loss_id] = bm->DetritusLost[SED][DLdet_id];

		break;
	}
}

/**
 * \brief Calculate the Carrion flux.
 *
 *
 */
void CarrionROC(MSEBoxModel *bm, FILE *llogfp, int processType, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers, FPTYPE *localWCFlux,
		FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	switch (processType) {
	case WC:
		localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = bm->DetritusProd[wc_id][DCdet_id] - FunctGroupArray[CarrionIndex].invertProps->brokenDown
				- FunctGroupArray[CarrionIndex].processProps[0].preyEaten[WC];

		DebugFluxInfo[CarrionIndex][WC][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
		DebugFluxInfo[CarrionIndex][WC][loss_id] = FunctGroupArray[CarrionIndex].invertProps->brokenDown
				+ FunctGroupArray[CarrionIndex].processProps[0].preyEaten[WC];

		break;
	case SED:
		localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = -FunctGroupArray[CarrionIndex].invertProps->brokenDown
				- FunctGroupArray[CarrionIndex].processProps[0].preyEaten[SED];
		DebugFluxInfo[CarrionIndex][SED][loss_id] = FunctGroupArray[CarrionIndex].invertProps->brokenDown
				+ FunctGroupArray[CarrionIndex].processProps[0].preyEaten[SED];

		break;
	case EPIFAUNA:
		/**
		 Carrion in the water column (settling from above usually)
		 **/

		localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += -FunctGroupArray[CarrionIndex].processProps[0].preyEaten[wc_id]
				+ bm->DetritusProd[wc_id][DCdet_id] - bm->DetritusLost[WC][DCdet_id];

		DebugFluxInfo[CarrionIndex][WC][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
		DebugFluxInfo[CarrionIndex][WC][loss_id] = FunctGroupArray[CarrionIndex].processProps[0].preyEaten[WC]
				+ bm->DetritusLost[WC][DCdet_id];

		/**
		 Carrion in the sediments carcasses of discarded vertebrate and cephalopod bycatch is
		 deposited here as sink quickly.
		 **/
		localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += -FunctGroupArray[CarrionIndex].processProps[0].preyEaten[sed_id]
				+ bm->DetritusProd[sed_id][DCdet_id] - bm->DetritusLost[SED][DCdet_id];
		DebugFluxInfo[CarrionIndex][SED][gain_id] = bm->DetritusProd[SED][DCdet_id];
		DebugFluxInfo[CarrionIndex][SED][loss_id] = bm->DetritusLost[SED][DCdet_id]
				+ FunctGroupArray[CarrionIndex].processProps[0].preyEaten[sed_id];

		break;
	}
}

/**
 *  \brief The Ammonium tracer flux calculation function.
 *
 */

void AmmoniumROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	FPTYPE gain, loss;

	switch (processType) {
	case WC:

		gain = bm->atEcologyModule->DONremin + FunctGroupArray[LabDetIndex].invertProps->remin + FunctGroupArray[RefDetIndex].invertProps->remin
				+ FunctGroupArray[pelagicBactIndex].processProps[0].releaseNH;
		loss = FunctGroupArray[pelagicBactIndex].invertProps->nitrif;

		localWCFlux[*PhysioChemArray[index].tracerIndex] = gain - loss + bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];

		DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostNH_id] = gain - loss;
		DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostNH_id] = localWCFlux[NH3_i];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain + bm->NutsProd[wc_id][NH_id];
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = loss + bm->NutsLost[wc_id][NH_id];

		break;
	case SED:
		/**
		 Ammonium in sediment
		 **/
		localSEDFlux[*PhysioChemArray[index].tracerIndex] = bm->atEcologyModule->Remin - bm->atEcologyModule->Nitrification
				+ FunctGroupArray[SedBactIndex].processProps[0].releaseNH + bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];

		DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = bm->atEcologyModule->Remin - bm->atEcologyModule->Nitrification
				+ FunctGroupArray[SedBactIndex].processProps[0].releaseNH;
		DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostNHsed_id] = localSEDFlux[NH3_i];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = bm->atEcologyModule->Remin
				+ FunctGroupArray[SedBactIndex].processProps[0].releaseNH + bm->NutsProd[sed_id][NH_id];
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->atEcologyModule->Nitrification + bm->NutsLost[sed_id][NH_id];

		break;
	case EPIFAUNA:
		/* Water Column*/
		localWCFlux[*PhysioChemArray[index].tracerIndex] += bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];

		DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostNH_id] = localWCFlux[NH3_i];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = bm->NutsProd[wc_id][NH_id];
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][NH_id];

		/* Sediment */
		localSEDFlux[NH3_i] += bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];
		DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostNHsed_id] = localSEDFlux[NH3_i];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = bm->NutsProd[sed_id][NH_id];
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][NH_id];

		break;
	}

}

/**
 *  \brief The Detrital Silica tracer flux calculation function.
 *
 */
void DetritalSilicaROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	int guild;
	FPTYPE Si_Flux, DSi;

	switch (processType) {
	case WC:
		DSi = localWCTracers[Det_Si_i];

		Si_Flux = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
				Si_Flux += (FunctGroupArray[guild].processProps[0].mortality + FunctGroupArray[guild].processProps[0].lysis
						+ FunctGroupArray[guild].processProps[0].preyEaten[processType]);
			}
		}

		localWCFlux[*PhysioChemArray[index].tracerIndex] = Si_Flux * X_SiN - r_DSi * DSi;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = Si_Flux * X_SiN;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = r_DSi * DSi;
		break;
	case SED:

		DSi = localSEDTracers[*PhysioChemArray[index].tracerIndex];
		Si_Flux = 0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
				Si_Flux += (FunctGroupArray[guild].processProps[0].mortality + FunctGroupArray[guild].processProps[0].lysis
						+ FunctGroupArray[guild].processProps[0].preyEaten[processType]);
			}
		}

		localSEDFlux[*PhysioChemArray[index].tracerIndex] = Si_Flux * X_SiN - r_DSi * DSi;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = Si_Flux * X_SiN;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = r_DSi * DSi;

		break;
	case EPIFAUNA:
		Si_Flux = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
				Si_Flux += (FunctGroupArray[guild].processProps[0].preyEaten[WC] + FunctGroupArray[guild].processProps[0].preyEaten[EPIFAUNA]
						+ FunctGroupArray[guild].processProps[0].dead);
			}
		}

		localSEDFlux[*PhysioChemArray[index].tracerIndex] += (Si_Flux * X_SiN);
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = (Si_Flux * X_SiN);
		break;
	}
}
/**
 *  \brief The Nitrate tracer flux calculation function.
 *
 */
void NitrateROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	switch (processType) {
	case WC:
		localWCFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[pelagicBactIndex].invertProps->nitrif - bm->NutsLost[wc_id][NO_id];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[pelagicBactIndex].invertProps->nitrif;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][NO_id];
		break;
	case SED:
		localSEDFlux[*PhysioChemArray[index].tracerIndex] = bm->atEcologyModule->Nitrification - bm->atEcologyModule->Denitrification
				- bm->NutsLost[sed_id][NO_id];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = bm->atEcologyModule->Nitrification;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->atEcologyModule->Denitrification
				+ bm->NutsLost[sed_id][NO_id];
		break;
	case EPIFAUNA:
		localWCFlux[*PhysioChemArray[index].tracerIndex] += -bm->NutsLost[wc_id][NO_id];
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][NO_id];

		localSEDFlux[*PhysioChemArray[index].tracerIndex] += -bm->NutsLost[sed_id][NO_id];
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][NO_id];
		break;
	}
}
/**
 *  \brief The Micronutrient tracer flux calculation function.
 *
 *  Micronutrient flux is dependant on N flux minus uptake due to primary producers.
 *
 */
void MicronutrientROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	FPTYPE gain = 0.0;

	if (bm->flagmicro) {
		switch (processType) {
		case WC:
			gain = (localWCFlux[NH3_i] + FunctGroupArray[pelagicBactIndex].invertProps->nitrif + bm->NutsLost[wc_id][NH_id]) * X_FeN;

			localWCFlux[*PhysioChemArray[index].tracerIndex] = gain - bm->NutsLost[wc_id][Fe_id];

			DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain;
			DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][Fe_id];

			break;
		case SED:
			gain = (localSEDFlux[NH3_i] + bm->atEcologyModule->Nitrification + bm->NutsLost[sed_id][NH_id]) * X_FeN;

			localSEDFlux[*PhysioChemArray[index].tracerIndex] = gain - bm->NutsLost[sed_id][Fe_id];

			DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = gain;
			DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][Fe_id];

			break;
		case EPIFAUNA:

			gain = bm->NutsProd[wc_id][NH_id] * X_FeN;
			localWCFlux[*PhysioChemArray[index].tracerIndex] += gain - bm->NutsLost[wc_id][Fe_id];

			DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain;
			DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][Fe_id];

			gain = bm->NutsProd[sed_id][NH_id] * X_FeN;
			localSEDFlux[*PhysioChemArray[index].tracerIndex] += gain - bm->NutsLost[sed_id][Fe_id];

			DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = gain;
			DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][Fe_id];

			break;
		}
	} else {
		/* Set all the tracers and debug values to 0 */
		localWCFlux[*PhysioChemArray[index].tracerIndex] = 0.0;
		localSEDFlux[*PhysioChemArray[index].tracerIndex] = 0.0;

		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = 0.0;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = 0.0;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = 0.0;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = 0.0;
	}

}
/**
 *  \brief The DON tracer flux calculation function.
 *
 */
void DONROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	switch (processType) {
	case WC:
		localWCFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[LabDetIndex].invertProps->solDON + FunctGroupArray[RefDetIndex].invertProps->solDON
				- bm->atEcologyModule->DONremin + FunctGroupArray[pelagicBactIndex].invertProps->prodnDON;

		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[LabDetIndex].invertProps->solDON
				+ FunctGroupArray[RefDetIndex].invertProps->solDON + FunctGroupArray[pelagicBactIndex].invertProps->prodnDON;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->atEcologyModule->DONremin;

		break;
	case SED:
		localSEDFlux[DON_i] = FunctGroupArray[LabDetIndex].invertProps->solDON + FunctGroupArray[RefDetIndex].invertProps->solDON
				- bm->atEcologyModule->DONremin + FunctGroupArray[SedBactIndex].invertProps->prodnDON;

		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = FunctGroupArray[LabDetIndex].invertProps->solDON
				+ FunctGroupArray[RefDetIndex].invertProps->solDON + FunctGroupArray[SedBactIndex].invertProps->prodnDON;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->atEcologyModule->DONremin;

		break;
	case EPIFAUNA:
		/* Do nothing */
		break;
	}
}
/**
 *  \brief The Oxygen tracer flux calculation function.
 *
 */
void OxygenROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	switch (processType) {
	case WC:
		localWCFlux[Oxygen_i] = -X_ON * (localWCFlux[NH3_i] + localWCFlux[NO3_i]);
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = X_ON * (localWCFlux[NH3_i] + localWCFlux[NO3_i]);

		break;
	case SED:
		localSEDFlux[Oxygen_i] = -X_ON * (localSEDFlux[NH3_i] + localSEDFlux[NO3_i]);
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = X_ON * (localSEDFlux[NH3_i] + localSEDFlux[NO3_i]);

		break;
	case EPIFAUNA:

		localWCFlux[Oxygen_i] += -X_ON * (localWCFlux[NH3_i] + localWCFlux[NO3_i]);
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = X_ON * (localWCFlux[NH3_i] + localWCFlux[NO3_i]);

		localSEDFlux[Oxygen_i] += -X_ON * (localSEDFlux[NH3_i] + localSEDFlux[NO3_i]);
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = X_ON * (localSEDFlux[NH3_i] + localSEDFlux[NO3_i]);

		break;
	}

}
/**
 *  \brief The Dissolved Silica tracer flux calculation function.
 *
 */
void DissolvedSilicaROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux, FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo) {

	FPTYPE DSi;

	switch (processType) {
	case WC:
		DSi = localWCTracers[Det_Si_i];
		localWCFlux[Si_i] = r_DSi * DSi - bm->NutsLost[wc_id][Si_id];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = r_DSi * DSi;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][Si_id];
		break;
	case SED:
		DSi = localSEDTracers[Det_Si_i];

		localSEDFlux[Si_i] = r_DSi * DSi - bm->NutsLost[sed_id][Si_id];

		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = r_DSi * DSi;
		DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][Si_id];
		break;
	case EPIFAUNA:

		break;
	}
}
