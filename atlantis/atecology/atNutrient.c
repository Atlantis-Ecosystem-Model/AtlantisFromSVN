/**
 *	\file This file contains rate of change functions for nutrients.
 *
 *
 *	Revision History:
 *
 *  21-04-2009 Bec Gorton
 *  Added the Refractory_Detritus_ROC function to calculate the DR rate of change.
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
void Refractory_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, BoxLayerValues *boxLayerInfo) {

	int guild, cohort;
	FPTYPE gain, loss;

	switch (processType) {
	case WC:
		gain = 0.0;
		loss = 0.0;

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == REF_DET || FunctGroupArray[guild].invert_type == PL_BACT) {
				gain += FunctGroupArray[guild].processProps[0].prodnDR;
				loss += FunctGroupArray[guild].invertProps->remin + FunctGroupArray[guild].invertProps->solDON + FunctGroupArray[guild].invertProps->uptakeDR;
				//fprintf(bm->logFile, "DLprodnDR = %.20e\n", FunctGroupArray[guild].processProps[0].prodnDR);
			}
		}

		boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] = gain - loss + boxLayerInfo->DetritusProd[wc_id][DRdet_id]
				- boxLayerInfo->DetritusLost[wc_id][DRdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = gain - loss;

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostDR_id] = boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][gain_id] = gain + boxLayerInfo->DetritusProd[wc_id][DRdet_id];
		boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][loss_id] = loss + boxLayerInfo->DetritusLost[wc_id][DRdet_id];
//		fprintf(bm->logFile, "boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][gain_id] = %.20e\n", boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][gain_id]);
//		fprintf(bm->logFile, "boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][loss_id] = %.20e\n", boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][loss_id]);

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

		boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] = gain - loss + boxLayerInfo->DetritusProd[sed_id][DRdet_id]
				- boxLayerInfo->DetritusLost[SED][DRdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = gain - loss;

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostDRsed_id] = boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][gain_id] = gain + boxLayerInfo->DetritusProd[sed_id][DRdet_id];
		boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][loss_id] = loss + boxLayerInfo->DetritusLost[SED][DRdet_id];

		break;
	case EPIFAUNA:

		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == FALSE) {
				for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++)
					loss += FunctGroupArray[guild].processProps[cohort].transDR;
			}
		}

		boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] += boxLayerInfo->DetritusProd[wc_id][DRdet_id]
				- boxLayerInfo->DetritusLost[WC][DRdet_id] - loss / wcLayerThick;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDR_id] = -loss / wcLayerThick;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDR_id] = boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][gain_id] = boxLayerInfo->DetritusProd[WC][DRdet_id];
		boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][loss_id] = boxLayerInfo->DetritusLost[WC][DRdet_id] + loss / wcLayerThick;

		/**
		 Refractory Detritus in the sediment. Material from discarded benthic invertebrate and primary
		 producer bycatch is deposited in refractory detritus as little available biomass involved.
		 **/
		boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] += loss / smLayerThick + boxLayerInfo->DetritusProd[sed_id][DRdet_id]
				- boxLayerInfo->DetritusLost[SED][DRdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDRsed_id] = loss / smLayerThick;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDRsed_id] = boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][gain_id] = boxLayerInfo->DetritusProd[sed_id][DRdet_id] + loss / smLayerThick;
		boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][loss_id] = boxLayerInfo->DetritusLost[SED][DRdet_id];

		break;
	}
}

/**
 * \brief Calculate the Labile Detritus flux.
 *
 *
 */
void Labile_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, BoxLayerValues *boxLayerInfo) {

	int guild;
	FPTYPE loss;

	switch (processType) {
	case WC:
		loss = FunctGroupArray[LabDetIndex].invertProps->brokenDown + FunctGroupArray[pelagicBactIndex].invertProps->uptakeDL;

		boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] = boxLayerInfo->DetritusProd[wc_id][DLdet_id]
				- boxLayerInfo->DetritusLost[wc_id][DLdet_id] - loss;

		/* The remin value */
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = -loss;

		/* The DL flux */
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostDL_id] = boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][gain_id] = boxLayerInfo->DetritusProd[wc_id][DLdet_id];
		boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][loss_id] = boxLayerInfo->DetritusLost[wc_id][DLdet_id] + loss;

		break;
	case SED:
		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == SED_BACT) {
				loss += FunctGroupArray[guild].invertProps->brokenDown + FunctGroupArray[guild].invertProps->uptakeDL;
			}
		}
		boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] = boxLayerInfo->DetritusProd[sed_id][DLdet_id]
				- boxLayerInfo->DetritusLost[SED][DLdet_id] - loss;

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = -loss;

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostDLsed_id] = boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][gain_id] = boxLayerInfo->DetritusProd[sed_id][DLdet_id];
		boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][loss_id] = boxLayerInfo->DetritusLost[SED][DLdet_id] + loss;

		break;
	case EPIFAUNA:
		/**
		 Labile detritus in the water column
		 **/
		boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] += boxLayerInfo->DetritusProd[wc_id][DLdet_id]
				- boxLayerInfo->DetritusLost[WC][DLdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDL_id] = boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][gain_id] = boxLayerInfo->DetritusProd[WC][DLdet_id];
		boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][loss_id] = boxLayerInfo->DetritusLost[WC][DLdet_id];

		/**
		 Labile detritus in sediment.
		 **/
		boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] += boxLayerInfo->DetritusProd[sed_id][DLdet_id]
				- boxLayerInfo->DetritusLost[SED][DLdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostDLsed_id] = boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][gain_id] = boxLayerInfo->DetritusProd[SED][DLdet_id];
		boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][loss_id] = boxLayerInfo->DetritusLost[SED][DLdet_id];

		break;
	}
}

/**
 * \brief Calculate the Carrion flux.
 *
 *
 */
void Carrion_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, BoxLayerValues *boxLayerInfo) {

	switch (processType) {
	case WC:
		boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = boxLayerInfo->DetritusProd[wc_id][DCdet_id]
				- FunctGroupArray[CarrionIndex].invertProps->brokenDown - FunctGroupArray[CarrionIndex].processProps[0].preyEaten[WC];

		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][gain_id] = boxLayerInfo->DetritusProd[wc_id][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][loss_id] = FunctGroupArray[CarrionIndex].invertProps->brokenDown
				+ FunctGroupArray[CarrionIndex].processProps[0].preyEaten[WC];

		break;
	case SED:
		boxLayerInfo->localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = -FunctGroupArray[CarrionIndex].invertProps->brokenDown
				- FunctGroupArray[CarrionIndex].processProps[0].preyEaten[SED];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][SED][loss_id] = FunctGroupArray[CarrionIndex].invertProps->brokenDown
				+ FunctGroupArray[CarrionIndex].processProps[0].preyEaten[SED];

		break;
	case EPIFAUNA:
		/**
		 Carrion in the water column (settling from above usually)
		 **/

		boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += -FunctGroupArray[CarrionIndex].processProps[0].preyEaten[wc_id]
				+ boxLayerInfo->DetritusProd[wc_id][DCdet_id] - boxLayerInfo->DetritusLost[WC][DCdet_id];

		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][gain_id] = boxLayerInfo->DetritusProd[wc_id][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][loss_id] = FunctGroupArray[CarrionIndex].processProps[0].preyEaten[WC]
				+ boxLayerInfo->DetritusLost[WC][DCdet_id];

		/**
		 Carrion in the sediments carcasses of discarded vertebrate and cephalopod bycatch is
		 deposited here as sink quickly.
		 **/
		boxLayerInfo->localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += -FunctGroupArray[CarrionIndex].processProps[0].preyEaten[sed_id]
				+ boxLayerInfo->DetritusProd[sed_id][DCdet_id] - boxLayerInfo->DetritusLost[SED][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][SED][gain_id] = boxLayerInfo->DetritusProd[SED][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][SED][loss_id] = boxLayerInfo->DetritusLost[SED][DCdet_id]
				+ FunctGroupArray[CarrionIndex].processProps[0].preyEaten[sed_id];

		break;
	}
}

/**
 *  \brief The Ammonium tracer flux calculation function.
 *
 */

void Ammonium_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	FPTYPE gain, loss;

	switch (processType) {
	case WC:

//		fprintf(bm->logFile, "boxLayerInfo->DONremin = %.20e\n",boxLayerInfo->DONremin);
//		fprintf(bm->logFile, "FunctGroupArray[LabDetIndex].invertProps->remin  = %.20e\n",FunctGroupArray[LabDetIndex].invertProps->remin );
//		fprintf(bm->logFile, "FunctGroupArray[RefDetIndex].invertProps->remin = %.20e\n", FunctGroupArray[RefDetIndex].invertProps->remin);
//
//		fprintf(bm->logFile, "FunctGroupArray[pelagicBactIndex].processProps[0].releaseNH= %.20e\n", FunctGroupArray[pelagicBactIndex].processProps[0].releaseNH);
//		fprintf(bm->logFile, " FunctGroupArray[pelagicBactIndex].invertProps->nitrif = %.20e\n",  FunctGroupArray[pelagicBactIndex].invertProps->nitrif);
//
//		fprintf(bm->logFile, "WC - boxLayerInfo->NutsProd[wc_id][NH_id] = %.20e\n", boxLayerInfo->NutsProd[wc_id][NH_id]);
//		fprintf(bm->logFile, "boxLayerInfo->NutsLost[wc_id][NH_id] = %.20e\n", boxLayerInfo->NutsLost[wc_id][NH_id]);

		gain = boxLayerInfo->DONremin + FunctGroupArray[LabDetIndex].invertProps->remin + FunctGroupArray[RefDetIndex].invertProps->remin
				+ FunctGroupArray[pelagicBactIndex].processProps[0].releaseNH;
		loss = FunctGroupArray[pelagicBactIndex].invertProps->nitrif;

		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = gain - loss + boxLayerInfo->NutsProd[wc_id][NH_id]
				- boxLayerInfo->NutsLost[wc_id][NH_id];

		//fprintf(bm->logFile, "NH3 = %.20e\n",boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex]);
//		abort();
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostNH_id] = gain - loss;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostNH_id] = boxLayerInfo->localWCFlux[NH3_i];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain + boxLayerInfo->NutsProd[wc_id][NH_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = loss + boxLayerInfo->NutsLost[wc_id][NH_id];

		break;
	case SED:
		/**
		 Ammonium in sediment
		 **/

		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] = boxLayerInfo->Remin - boxLayerInfo->Nitrification
				+ FunctGroupArray[SedBactIndex].processProps[0].releaseNH + boxLayerInfo->NutsProd[sed_id][NH_id] -
				boxLayerInfo->NutsLost[sed_id][NH_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = boxLayerInfo->Remin - boxLayerInfo->Nitrification
				+ FunctGroupArray[SedBactIndex].processProps[0].releaseNH;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostNHsed_id] = boxLayerInfo->localSEDFlux[NH3_i];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = boxLayerInfo->Remin
				+ FunctGroupArray[SedBactIndex].processProps[0].releaseNH + boxLayerInfo->NutsProd[sed_id][NH_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->Nitrification + boxLayerInfo->NutsLost[sed_id][NH_id];

		break;
	case EPIFAUNA:
		/* Water Column*/

		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] += boxLayerInfo->NutsProd[wc_id][NH_id] - boxLayerInfo->NutsLost[wc_id][NH_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostNH_id] = boxLayerInfo->localWCFlux[NH3_i];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = boxLayerInfo->NutsProd[wc_id][NH_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->NutsLost[wc_id][NH_id];

		/* Sediment */
		boxLayerInfo->localSEDFlux[NH3_i] += boxLayerInfo->NutsProd[sed_id][NH_id] - boxLayerInfo->NutsLost[sed_id][NH_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][epi_id][DiagnostNHsed_id] = boxLayerInfo->localSEDFlux[NH3_i];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = boxLayerInfo->NutsProd[sed_id][NH_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->NutsLost[sed_id][NH_id];

		break;
	}

}

/**
 *  \brief The Detrital Silica tracer flux calculation function.
 *
 */
void Detrital_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	int guild;
	FPTYPE Si_Flux, DSi;

	switch (processType) {
	case WC:
		DSi = boxLayerInfo->localWCTracers[Det_Si_i];

		Si_Flux = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
				Si_Flux += (FunctGroupArray[guild].processProps[0].mortality + FunctGroupArray[guild].processProps[0].lysis
						+ FunctGroupArray[guild].processProps[0].preyEaten[processType]);
			}
		}

		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = Si_Flux * X_SiN - r_DSi * DSi;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = Si_Flux;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = r_DSi * DSi;
		break;
	case SED:

		DSi = boxLayerInfo->localSEDTracers[*PhysioChemArray[index].tracerIndex];
		Si_Flux = 0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
				Si_Flux += (FunctGroupArray[guild].processProps[0].mortality + FunctGroupArray[guild].processProps[0].lysis
						+ FunctGroupArray[guild].processProps[0].preyEaten[processType]);
			}
		}

		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] = Si_Flux * X_SiN - r_DSi * DSi;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = Si_Flux * X_SiN;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = r_DSi * DSi;

		break;
	case EPIFAUNA:
		Si_Flux = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
				Si_Flux += (FunctGroupArray[guild].processProps[0].preyEaten[WC] + FunctGroupArray[guild].processProps[0].preyEaten[EPIFAUNA]
						+ FunctGroupArray[guild].processProps[0].dead);
			}
		}

		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] += (Si_Flux * X_SiN);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = (Si_Flux * X_SiN);
		break;
	}
}
/**
 *  \brief The Nitrate tracer flux calculation function.
 *
 */
void Nitrate_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	switch (processType) {
	case WC:

//		fprintf(bm->logFile, "FunctGroupArray[pelagicBactIndex].invertProps->nitrif = %.20e\n",FunctGroupArray[pelagicBactIndex].invertProps->nitrif);
//
//		fprintf(bm->logFile, "boxLayerInfo->NutsLost[wc_id][NO_id] = %.20e\n",boxLayerInfo->NutsLost[wc_id][NO_id]);

		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[pelagicBactIndex].invertProps->nitrif
				- boxLayerInfo->NutsLost[wc_id][NO_id];

		 //fprintf(bm->logFile, "bm->atEcologyModule->tracerFlux[NO3_i] = %.20e\n",boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex]);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[pelagicBactIndex].invertProps->nitrif;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->NutsLost[wc_id][NO_id];
		break;
	case SED:
		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] = boxLayerInfo->Nitrification - boxLayerInfo->Denitrification
				- boxLayerInfo->NutsLost[sed_id][NO_id];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = boxLayerInfo->Nitrification;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->Denitrification + boxLayerInfo->NutsLost[sed_id][NO_id];
		break;
	case EPIFAUNA:
		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] += -boxLayerInfo->NutsLost[wc_id][NO_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->NutsLost[wc_id][NO_id];

		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] += -boxLayerInfo->NutsLost[sed_id][NO_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->NutsLost[sed_id][NO_id];
		break;
	}
}
/**
 *  \brief The Micronutrient tracer flux calculation function.
 *
 *  Micronutrient flux is dependant on N flux minus uptake due to primary producers.
 *
 */
void Micronutrient_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	FPTYPE gain = 0.0;

	if (bm->flagmicro) {
		switch (processType) {
		case WC:
			gain = (boxLayerInfo->localWCFlux[NH3_i] + FunctGroupArray[pelagicBactIndex].invertProps->nitrif + boxLayerInfo->NutsLost[wc_id][NH_id]) * X_FeN;

			boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = gain - boxLayerInfo->NutsLost[wc_id][Fe_id];

			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain;
			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->NutsLost[wc_id][Fe_id];

			break;
		case SED:
			gain = (boxLayerInfo->localSEDFlux[NH3_i] + boxLayerInfo->Nitrification + boxLayerInfo->NutsLost[sed_id][NH_id]) * X_FeN;

			boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] = gain - boxLayerInfo->NutsLost[sed_id][Fe_id];

			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = gain;
			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->NutsLost[sed_id][Fe_id];

			break;
		case EPIFAUNA:

			gain = boxLayerInfo->NutsProd[wc_id][NH_id] * X_FeN;
			boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] += gain - boxLayerInfo->NutsLost[wc_id][Fe_id];

			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain;
			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->NutsLost[wc_id][Fe_id];

			gain = boxLayerInfo->NutsProd[sed_id][NH_id] * X_FeN;
			boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] += gain - boxLayerInfo->NutsLost[sed_id][Fe_id];

			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = gain;
			boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->NutsLost[sed_id][Fe_id];

			break;
		}
	} else {
		/* Set all the tracers and debug values to 0 */
		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = 0.0;
		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] = 0.0;

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = 0.0;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = 0.0;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = 0.0;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = 0.0;
	}

}
/**
 *  \brief The DON tracer flux calculation function.
 *
 */
void DON_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	switch (processType) {
	case WC:
		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[LabDetIndex].invertProps->solDON
				+ FunctGroupArray[RefDetIndex].invertProps->solDON - boxLayerInfo->DONremin + FunctGroupArray[pelagicBactIndex].invertProps->prodnDON;

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[LabDetIndex].invertProps->solDON
				+ FunctGroupArray[RefDetIndex].invertProps->solDON + FunctGroupArray[pelagicBactIndex].invertProps->prodnDON;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->DONremin;

		break;
	case SED:
		boxLayerInfo->localSEDFlux[DON_i] = FunctGroupArray[LabDetIndex].invertProps->solDON + FunctGroupArray[RefDetIndex].invertProps->solDON
				- boxLayerInfo->DONremin + FunctGroupArray[SedBactIndex].invertProps->prodnDON;

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = FunctGroupArray[LabDetIndex].invertProps->solDON
				+ FunctGroupArray[RefDetIndex].invertProps->solDON + FunctGroupArray[SedBactIndex].invertProps->prodnDON;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->DONremin;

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
void Oxygen_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	switch (processType) {
	case WC:
		boxLayerInfo->localWCFlux[Oxygen_i] = -X_ON * (boxLayerInfo->localWCFlux[NH3_i] + boxLayerInfo->localWCFlux[NO3_i]);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = X_ON * (boxLayerInfo->localWCFlux[NH3_i]
				+ boxLayerInfo->localWCFlux[NO3_i]);

		break;
	case SED:
		boxLayerInfo->localSEDFlux[Oxygen_i] = -X_ON * (boxLayerInfo->localSEDFlux[NH3_i] + boxLayerInfo->localSEDFlux[NO3_i]);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = X_ON * (boxLayerInfo->localSEDFlux[NH3_i]
				+ boxLayerInfo->localSEDFlux[NO3_i]);

		break;
	case EPIFAUNA:

		boxLayerInfo->localWCFlux[Oxygen_i] += -X_ON * (boxLayerInfo->localWCFlux[NH3_i] + boxLayerInfo->localWCFlux[NO3_i]);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = X_ON * (boxLayerInfo->localWCFlux[NH3_i]
				+ boxLayerInfo->localWCFlux[NO3_i]);

		boxLayerInfo->localSEDFlux[Oxygen_i] += -X_ON * (boxLayerInfo->localSEDFlux[NH3_i] + boxLayerInfo->localSEDFlux[NO3_i]);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = X_ON * (boxLayerInfo->localSEDFlux[NH3_i]
				+ boxLayerInfo->localSEDFlux[NO3_i]);

		break;
	}

}
/**
 *  \brief The Dissolved Silica tracer flux calculation function.
 *
 */
void Dissolved_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo) {

	FPTYPE DSi;

	switch (processType) {
	case WC:
		DSi = boxLayerInfo->localWCTracers[Det_Si_i];
		boxLayerInfo->localWCFlux[Si_i] = r_DSi * DSi - boxLayerInfo->NutsLost[wc_id][Si_id];
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = r_DSi * DSi;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->NutsLost[wc_id][Si_id];
		break;
	case SED:
		DSi = boxLayerInfo->localSEDTracers[Det_Si_i];

		boxLayerInfo->localSEDFlux[Si_i] = r_DSi * DSi - boxLayerInfo->NutsLost[sed_id][Si_id];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = r_DSi * DSi;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = boxLayerInfo->NutsLost[sed_id][Si_id];
		break;
	case EPIFAUNA:

		break;
	}
}
