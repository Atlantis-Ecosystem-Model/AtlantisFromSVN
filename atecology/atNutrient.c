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
 *  05-07-2012 Bec Gorton
 *	Wrapped the broker linkage code in a define to simply the build process for those who don't need to link.
 *
 *	@author Bec Gorton 20/April/2009
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include "atecology.h"





/**
 * \brief Calculate the Refractory Detritus flux.
 *
 *
 */
void Refractory_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo) {

	int guild, cohort;
	double gain, loss;

	switch (habitatType) {
	case WC:
		gain = 0.0;
		loss = 0.0;

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].groupType == LAB_DET || FunctGroupArray[guild].groupType == REF_DET || FunctGroupArray[guild].groupType == PL_BACT) {
				gain += FunctGroupArray[guild].prodnDR[0] ;
				loss += FunctGroupArray[guild].remin + FunctGroupArray[guild].solDON + FunctGroupArray[guild].uptakeDR;
			}
		}

		boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] = gain - loss + boxLayerInfo->DetritusProd[wc_id][DRdet_id]
				- boxLayerInfo->DetritusLost[wc_id][DRdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = gain - loss;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostDR_id] = boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][gain_id] = gain + boxLayerInfo->DetritusProd[wc_id][DRdet_id];
		boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][loss_id] = loss + boxLayerInfo->DetritusLost[wc_id][DRdet_id];

#ifdef BROKER_LINK_ENABLED
		if(do_BrokerLinkage){
			boxLayerInfo->localWCFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] +=
				bm->linkageInterface->linkageWCDetritusFlux[bm->current_box][bm->current_layer][RefDetIndex];

			boxLayerInfo->DebugFluxInfo[RefDetIndex][WC][gain_id]
				+= bm->linkageInterface->linkageWCDetritusFlux[bm->current_box][bm->current_layer][RefDetIndex];
		}
#endif

		break;
	case SED:
		gain = 0.0;
		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].groupType == LAB_DET || FunctGroupArray[guild].groupType == REF_DET || FunctGroupArray[guild].groupType
					== SED_BACT) {
				gain += FunctGroupArray[guild].prodnDR[0] ;
				loss += FunctGroupArray[guild].remin + FunctGroupArray[guild].solDON + FunctGroupArray[guild].uptakeDR;
			}
		}

		boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] = gain - loss + boxLayerInfo->DetritusProd[sed_id][DRdet_id]
				- boxLayerInfo->DetritusLost[SED][DRdet_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = gain - loss;
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostDRsed_id] = boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][gain_id] = gain + boxLayerInfo->DetritusProd[sed_id][DRdet_id];

		boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][loss_id] = loss + boxLayerInfo->DetritusLost[SED][DRdet_id];

#ifdef BROKER_LINK_ENABLED
		if(do_BrokerLinkage){
			boxLayerInfo->localSEDFlux[FunctGroupArray[RefDetIndex].totNTracers[0]] +=
				bm->linkageInterface->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][RefDetIndex];
			boxLayerInfo->DebugFluxInfo[RefDetIndex][SED][gain_id] += bm->linkageInterface->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][RefDetIndex];
		}
#endif
		break;
	case EPIFAUNA:

		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isVertebrate == FALSE) {
				for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++)
					loss += FunctGroupArray[guild].transDR[cohort];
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
void Labile_Detritus_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo) {

	int guild;
	double loss;

	switch (habitatType) {
	case WC:
		loss = FunctGroupArray[LabDetIndex].brokenDown + FunctGroupArray[pelagicBactIndex].uptakeDL;

		boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] = boxLayerInfo->DetritusProd[wc_id][DLdet_id]
				- boxLayerInfo->DetritusLost[wc_id][DLdet_id] - FunctGroupArray[LabDetIndex].brokenDown - FunctGroupArray[pelagicBactIndex].uptakeDL;

		/* The remin value */
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = -loss;

		/* The DL flux */
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][wc_id][DiagnostDL_id] = boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][gain_id] = boxLayerInfo->DetritusProd[wc_id][DLdet_id];
		boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][loss_id] = boxLayerInfo->DetritusLost[wc_id][DLdet_id] + loss;

#ifdef BROKER_LINK_ENABLED
		if(do_BrokerLinkage){
			boxLayerInfo->localWCFlux[FunctGroupArray[LabDetIndex].totNTracers[0]]
				+= bm->linkageInterface->linkageWCDetritusFlux[bm->current_box][bm->current_layer][LabDetIndex];
			boxLayerInfo->DebugFluxInfo[LabDetIndex][WC][gain_id]
				+= + bm->linkageInterface->linkageWCDetritusFlux[bm->current_box][bm->current_layer][LabDetIndex];
		}
#endif

		break;
	case SED:
		loss = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].groupType == LAB_DET || FunctGroupArray[guild].groupType == SED_BACT) {
				loss += FunctGroupArray[guild].brokenDown + FunctGroupArray[guild].uptakeDL;
			}
		}
		boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] = boxLayerInfo->DetritusProd[sed_id][DLdet_id]
				- boxLayerInfo->DetritusLost[SED][DLdet_id] - loss;

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = -loss;

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostDLsed_id] = boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]];

		boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][gain_id] = boxLayerInfo->DetritusProd[sed_id][DLdet_id];
		boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][loss_id] = boxLayerInfo->DetritusLost[SED][DLdet_id] + loss;

#ifdef BROKER_LINK_ENABLED
		if(do_BrokerLinkage){
			boxLayerInfo->localSEDFlux[FunctGroupArray[LabDetIndex].totNTracers[0]] +=
					bm->linkageInterface->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][LabDetIndex];
			boxLayerInfo->DebugFluxInfo[LabDetIndex][SED][gain_id] += bm->linkageInterface->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][LabDetIndex];
		}
#endif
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
void Carrion_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, BoxLayerValues *boxLayerInfo) {

	switch (habitatType) {
	case WC:
		boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = boxLayerInfo->DetritusProd[wc_id][DCdet_id]
				- FunctGroupArray[CarrionIndex].brokenDown - FunctGroupArray[CarrionIndex].preyEaten[0][WC];

		//fprintf(bm->logFile, "boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = %e\n",boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]]);

		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][gain_id] = boxLayerInfo->DetritusProd[wc_id][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][loss_id] = FunctGroupArray[CarrionIndex].brokenDown
				+ FunctGroupArray[CarrionIndex].preyEaten[0][WC];

#ifdef BROKER_LINK_ENABLED
		if(do_BrokerLinkage){
			boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += bm->linkageInterface->linkageWCDetritusFlux[bm->current_box][bm->current_layer][CarrionIndex];
			boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][gain_id] += bm->linkageInterface->linkageWCDetritusFlux[bm->current_box][bm->current_layer][CarrionIndex];
		}
#endif

		break;
	case SED:
		boxLayerInfo->localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] = -FunctGroupArray[CarrionIndex].brokenDown
				- FunctGroupArray[CarrionIndex].preyEaten[0][SED];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][SED][loss_id] = FunctGroupArray[CarrionIndex].brokenDown
				+ FunctGroupArray[CarrionIndex].preyEaten[0][SED];

#ifdef BROKER_LINK_ENABLED
		if(do_BrokerLinkage){
			boxLayerInfo->localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] +=
					bm->linkageInterface->linkageSEDDetritusFlux[bm->current_box][bm->current_layer][CarrionIndex];
		}
#endif
		break;
	case EPIFAUNA:
		/**
		 Carrion in the water column (settling from above usually)
		 **/

		boxLayerInfo->localWCFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += -FunctGroupArray[CarrionIndex].preyEaten[0][wc_id]
				+ boxLayerInfo->DetritusProd[wc_id][DCdet_id] - boxLayerInfo->DetritusLost[WC][DCdet_id];

		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][gain_id] = boxLayerInfo->DetritusProd[wc_id][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][WC][loss_id] = FunctGroupArray[CarrionIndex].preyEaten[0][WC]
				+ boxLayerInfo->DetritusLost[WC][DCdet_id];

		/**
		 Carrion in the sediments carcasses of discarded vertebrate and cephalopod bycatch is
		 deposited here as sink quickly.
		 **/
		boxLayerInfo->localSEDFlux[FunctGroupArray[CarrionIndex].totNTracers[0]] += -FunctGroupArray[CarrionIndex].preyEaten[0][sed_id]
				+ boxLayerInfo->DetritusProd[sed_id][DCdet_id] - boxLayerInfo->DetritusLost[SED][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][SED][gain_id] = boxLayerInfo->DetritusProd[SED][DCdet_id];
		boxLayerInfo->DebugFluxInfo[CarrionIndex][SED][loss_id] = boxLayerInfo->DetritusLost[SED][DCdet_id]
				+ FunctGroupArray[CarrionIndex].preyEaten[0][sed_id];

		break;
	}
}

/**
 *  \brief The Ammonium tracer flux calculation function.
 *  	NH3
 *
 */

void Ammonium_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	double gain, loss;

	switch (habitatType) {
	case WC:
		gain = boxLayerInfo->DONremin + FunctGroupArray[LabDetIndex].remin + FunctGroupArray[RefDetIndex].remin
				+ FunctGroupArray[pelagicBactIndex].releaseNH[0];
		loss = FunctGroupArray[pelagicBactIndex].nitrif;

		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = gain - loss + boxLayerInfo->NutsProd[wc_id][NH_id]
				- boxLayerInfo->NutsLost[wc_id][NH_id];
		/* Check the values are finite */
		if(!_finite(boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex])){
			printf("boxLayerInfo->DONremin = %e\n", boxLayerInfo->DONremin);
			printf("FunctGroupArray[LabDetIndex].reminc = %e\n", FunctGroupArray[LabDetIndex].remin);
			printf("FunctGroupArray[RefDetIndex].remin = %e\n", FunctGroupArray[RefDetIndex].remin);
			printf("FunctGroupArray[pelagicBactIndex].releaseNH[0] = %e\n", FunctGroupArray[pelagicBactIndex].releaseNH[0]);
			printf("boxLayerInfo->NutsProd[wc_id][NH_id] = %Le\n",boxLayerInfo->NutsProd[wc_id][NH_id]);
			printf("boxLayerInfo->NutsLost[wc_id][NH_id] = %Le\n", boxLayerInfo->NutsLost[wc_id][NH_id]);
			quit("ERROR: NH3 flux is infinite\n");

		}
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
				+ FunctGroupArray[SedBactIndex].releaseNH[0] + boxLayerInfo->NutsProd[sed_id][NH_id] -
				boxLayerInfo->NutsLost[sed_id][NH_id];

		boxLayerInfo->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = boxLayerInfo->Remin - boxLayerInfo->Nitrification
				+ FunctGroupArray[SedBactIndex].releaseNH[0];
		boxLayerInfo->DebugInfo[bm->K_num_tot_sp + 1][sed_id][DiagnostNHsed_id] = boxLayerInfo->localSEDFlux[NH3_i];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = boxLayerInfo->Remin
				+ FunctGroupArray[SedBactIndex].releaseNH[0] + boxLayerInfo->NutsProd[sed_id][NH_id];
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
 *  Det_Si
 *
 */
void Detrital_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	int guild;
	double Si_Flux, DSi;

	switch (habitatType) {
	case WC:
		DSi = boxLayerInfo->localWCTracers[Det_Si_i];

		Si_Flux = 0.0;
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].isSiliconDependant) {
//				Si_Flux += (FunctGroupArray[guild].mortality[0] + FunctGroupArray[guild].lysis[0]
//						+ FunctGroupArray[guild].preyEaten[0][habitatType]);

				Si_Flux += (FunctGroupArray[guild].lysis[0]
										+ FunctGroupArray[guild].preyEaten[0][habitatType]);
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
				Si_Flux += (FunctGroupArray[guild].mortality[0] + FunctGroupArray[guild].lysis[0]
						+ FunctGroupArray[guild].preyEaten[0][habitatType]);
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

				if(FunctGroupArray[guild].groupType == MICROPHTYBENTHOS){
					Si_Flux += FunctGroupArray[guild].dead[0];
					Si_Flux += (FunctGroupArray[guild].preyEaten[0][WC] + FunctGroupArray[guild].preyEaten[0][SED]);

				}else{
					Si_Flux += (FunctGroupArray[guild].preyEaten[0][WC]);
				}
			}
		}

		boxLayerInfo->localSEDFlux[*PhysioChemArray[index].tracerIndex] += (Si_Flux * X_SiN);
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = (Si_Flux * X_SiN);
		break;
	}
}
/**
 *  \brief The Nitrate tracer flux calculation function.
 *  NO3_i
 *
 */
void Nitrate_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	switch (habitatType) {
	case WC:

		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[pelagicBactIndex].nitrif
				- boxLayerInfo->NutsLost[wc_id][NO_id];

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[pelagicBactIndex].nitrif;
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
void Micronutrient_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	double gain = 0.0;

	if (bm->flagmicro) {
		switch (habitatType) {
		case WC:
			gain = (boxLayerInfo->localWCFlux[NH3_i] + FunctGroupArray[pelagicBactIndex].nitrif + boxLayerInfo->NutsLost[wc_id][NH_id]) * X_FeN;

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
void DON_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	switch (habitatType) {
	case WC:
		boxLayerInfo->localWCFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[LabDetIndex].solDON
				+ FunctGroupArray[RefDetIndex].solDON - boxLayerInfo->DONremin + FunctGroupArray[pelagicBactIndex].prodnDON;

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[LabDetIndex].solDON
				+ FunctGroupArray[RefDetIndex].solDON + FunctGroupArray[pelagicBactIndex].prodnDON;
		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = boxLayerInfo->DONremin;

		break;
	case SED:
		boxLayerInfo->localSEDFlux[DON_i] = FunctGroupArray[LabDetIndex].solDON + FunctGroupArray[RefDetIndex].solDON
				- boxLayerInfo->DONremin + FunctGroupArray[SedBactIndex].prodnDON;

		boxLayerInfo->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = FunctGroupArray[LabDetIndex].solDON
				+ FunctGroupArray[RefDetIndex].solDON + FunctGroupArray[SedBactIndex].prodnDON;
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
void Oxygen_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	switch (habitatType) {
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
void Dissolved_Silica_ROC(MSEBoxModel *bm, FILE *llogfp, HABITAT_TYPES habitatType, int index, BoxLayerValues *boxLayerInfo) {

	double DSi;

	switch (habitatType) {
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
