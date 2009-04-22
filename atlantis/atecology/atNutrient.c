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
void RefractoryDetritusROC(MSEBoxModel *bm, FILE *llogfp, int processType) {

    int guild;
    FPTYPE gain, loss;

    switch (processType) {
    case WC:
        gain = 0.0;
        loss = 0.0;
        
        for(guild = 0; guild < bm->K_num_tot_sp; guild++){
            if(FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == REF_DET || FunctGroupArray[guild].invert_type == PL_BACT){
                    gain += FunctGroupArray[guild].processProps[0].prodnDR;
                    loss += FunctGroupArray[guild].invertProps->remin 
                        + FunctGroupArray[guild].invertProps->solDON
                        + FunctGroupArray[guild].invertProps->uptakeDR;      
            }
        }
        bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]] 
            = gain - loss + bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[wc_id][DRdet_id];

        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = gain - loss;
        
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDR_id] = 
            bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
    
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][WC][gain_id]  = gain + bm->DetritusProd[wc_id][DRdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][WC][loss_id]  = loss + bm->DetritusLost[wc_id][DRdet_id];
        
        break;
    case SED:
        gain = 0.0;
        loss = 0.0;
        for(guild = 0; guild < bm->K_num_tot_sp; guild++){
            if(FunctGroupArray[guild].invert_type == LAB_DET || FunctGroupArray[guild].invert_type == REF_DET || FunctGroupArray[guild].invert_type == SED_BACT){
                    gain += FunctGroupArray[guild].processProps[0].prodnDR;
                    loss += FunctGroupArray[guild].invertProps->remin 
                        + FunctGroupArray[guild].invertProps->solDON
                        + FunctGroupArray[guild].invertProps->uptakeDR;
            }
        }        
        
        bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]] =
             gain - loss + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[SED][DRdet_id];
             
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = gain - loss;
        
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDRsed_id] = 
            bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
    
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][SED][gain_id] = 
            gain + bm->DetritusProd[sed_id][DRdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][SED][loss_id] = 
            loss + bm->DetritusLost[SED][DRdet_id];
 
        break;
    case EPIFAUNA:
    
        loss = 0.0;
        for(guild = 0; guild < bm->K_num_tot_sp; guild++){
            if(FunctGroupArray[guild].isVertebrate == FALSE){
                loss += FunctGroupArray[guild].invertProps->transDR;
            }
        }
    
        bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]]
                                        += bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[WC][DRdet_id]
                                        - loss / wcLayerThick;
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDR_id] = - loss / wcLayerThick;
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDR_id] = bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
    
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][WC][gain_id] = bm->DetritusProd[WC][DRdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][WC][loss_id] = bm->DetritusLost[WC][DRdet_id]
            + loss/ wcLayerThick;
    
    /**
    Refractory Detritus in the sediment. Material from discarded benthic invertebrate and primary
    producer bycatch is deposited in refractory detritus as little available biomass involved.
    **/
        bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]] += loss / smLayerThick
            + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[SED][DRdet_id];
    
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][epi_id][DiagnostDRsed_id] = loss / smLayerThick;
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDRsed_id] = bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->RefDetIndex].totNTracers[0]];
    
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][SED][gain_id] = bm->DetritusProd[sed_id][DRdet_id]
            + loss / smLayerThick;
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->RefDetIndex][SED][loss_id] = bm->DetritusLost[SED][DRdet_id];

        break;
    }
}


/**
 * \brief Calculate the Labile Detritus flux. 
 * 
 * 
 */
void LabileDetritusROC(MSEBoxModel *bm, FILE *llogfp, int processType) {

    int guild;
    FPTYPE loss;

    switch (processType) {
    case WC:
        loss = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->brokenDown + 
            FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->uptakeDL;
        
        bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]] = 
            bm->DetritusProd[wc_id][DLdet_id] - bm->DetritusLost[wc_id][DLdet_id]
            - loss;

        /* The remin value */
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = -loss;

        /* The DL flux */
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDL_id] = 
            bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];

        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][WC][gain_id] = bm->DetritusProd[wc_id][DLdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][WC][loss_id] = bm->DetritusLost[wc_id][DLdet_id] + loss;
        
       
        break;
    case SED:
        loss = 0.0;
        for(guild = 0; guild < bm->K_num_tot_sp; guild++){ 
            if(FunctGroupArray[guild].invert_type == LAB_DET 
                || FunctGroupArray[guild].invert_type == SED_BACT){
                loss +=  FunctGroupArray[guild].invertProps->brokenDown +
                    FunctGroupArray[guild].invertProps->uptakeDL;
                }
        }
        bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]] =  
            bm->DetritusProd[sed_id][DLdet_id]
            - bm->DetritusLost[SED][DLdet_id] 
            - loss;

        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = -loss;
       
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDLsed_id] = bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];

        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][SED][gain_id] = bm->DetritusProd[sed_id][DLdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][SED][loss_id] = bm->DetritusLost[SED][DLdet_id] + loss;

        break;
    case EPIFAUNA:
        /**
        Labile detritus in the water column
        **/
        
        bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]] 
            += bm->DetritusProd[wc_id][DLdet_id]
            - bm->DetritusLost[WC][DLdet_id];
    
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDL_id] = 
            bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
    
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][WC][gain_id] = bm->DetritusProd[WC][DLdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][WC][loss_id] = bm->DetritusLost[WC][DLdet_id];
    
        /**
        Labile detritus in sediment.
        **/
        bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]] 
            += bm->DetritusProd[sed_id][DLdet_id]
            - bm->DetritusLost[SED][DLdet_id];
    
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostDLsed_id] = bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->LabDetIndex].totNTracers[0]];
    
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][SED][gain_id] = bm->DetritusProd[SED][DLdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->LabDetIndex][SED][loss_id] = bm->DetritusLost[SED][DLdet_id];
       
        break;
    }
}


/**
 * \brief Calculate the Carrion flux. 
 * 
 * 
 */
void CarrionROC(MSEBoxModel *bm, FILE *llogfp, int processType) {


    switch (processType) {
    case WC:
        bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->CarrionIndex].totNTracers[0]] = bm->DetritusProd[wc_id][DCdet_id] 
            - FunctGroupArray[bm->atEcologyModule->CarrionIndex].invertProps->brokenDown 
            - FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[WC];

        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][WC][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][WC][loss_id] = FunctGroupArray[bm->atEcologyModule->CarrionIndex].invertProps->brokenDown 
            + FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[WC];
        
        break;
    case SED:
        bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->CarrionIndex].totNTracers[0]] = - FunctGroupArray[bm->atEcologyModule->CarrionIndex].invertProps->brokenDown - FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[SED];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][SED][loss_id] = FunctGroupArray[bm->atEcologyModule->CarrionIndex].invertProps->brokenDown + FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[SED];
   
        break;
    case EPIFAUNA:
        /**
        Carrion in the water column (settling from above usually)
        **/

        bm->atEcologyModule->tracerFlux[FunctGroupArray[bm->atEcologyModule->CarrionIndex].totNTracers[0]] += - FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[wc_id]
            + bm->DetritusProd[wc_id][DCdet_id] - bm->DetritusLost[WC][DCdet_id];

        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][WC][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][WC][loss_id] = FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[WC]
            + bm->DetritusLost[WC][DCdet_id];


        /**
        Carrion in the sediments carcasses of discarded vertebrate and cephalopod bycatch is
        deposited here as sink quickly.
        **/
        bm->atEcologyModule->sedFlux[FunctGroupArray[bm->atEcologyModule->CarrionIndex].totNTracers[0]] += - FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[sed_id]
            + bm->DetritusProd[sed_id][DCdet_id] - bm->DetritusLost[SED][DCdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][SED][gain_id] = bm->DetritusProd[SED][DCdet_id];
        bm->atEcologyModule->DebugFluxInfo[bm->atEcologyModule->CarrionIndex][SED][loss_id] = bm->DetritusLost[SED][DCdet_id]
            + FunctGroupArray[bm->atEcologyModule->CarrionIndex].processProps[0].preyEaten[sed_id];
        
        
        break;
    }
}

/**
 *  \brief The Ammonium tracer flux calculation function.
 *  
 */ 

void AmmoniumROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    FPTYPE gain, loss;

    switch (processType) {
    case WC:
         
        gain = bm->atEcologyModule->DONremin + FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->remin 
            + FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->remin 
            + FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].processProps[0].releaseNH ;
        loss = FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->nitrif;
        
        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] = gain - loss
            + bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];
    
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostNH_id] = gain - loss;
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostNH_id] = bm->atEcologyModule->tracerFlux[NH3_i];
    
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain + bm->NutsProd[wc_id][NH_id];
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = loss + bm->NutsLost[wc_id][NH_id];
            
        break;
    case SED:      
        /**
        Ammonium in sediment
        **/
        bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] =  bm->atEcologyModule->Remin 
        - bm->atEcologyModule->Nitrification + FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].releaseNH
            + bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];
    
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = bm->atEcologyModule->Remin - bm->atEcologyModule->Nitrification + FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].releaseNH;
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostNHsed_id] = bm->atEcologyModule->sedFlux[NH3_i];
    
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = bm->atEcologyModule->Remin + FunctGroupArray[bm->atEcologyModule->sedBactIndex].processProps[0].releaseNH + bm->NutsProd[sed_id][NH_id];
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->atEcologyModule->Nitrification + bm->NutsLost[sed_id][NH_id];
         

        break;
    case EPIFAUNA:
        /* Water Column*/
        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] += bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];
    
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostNH_id] = bm->atEcologyModule->tracerFlux[NH3_i];
    
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = bm->NutsProd[wc_id][NH_id];
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][NH_id];
        
        /* Sediment */
        bm->atEcologyModule->sedFlux[NH3_i] += bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];
        bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][epi_id][DiagnostNHsed_id] = bm->atEcologyModule->sedFlux[NH3_i];
    
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = bm->NutsProd[sed_id][NH_id];
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][NH_id];
        
        break;
    }

}
   
/**
 *  \brief The Detrital Silica tracer flux calculation function.
 *  
 */ 
void DetritalSilicaROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    int guild;
    FPTYPE Si_Flux, DSi;

    switch (processType) {
    case WC:
        DSi = bm->atEcologyModule->localTracer[Det_Si_i];

        Si_Flux = 0.0;
        for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
            if (FunctGroupArray[guild].isSiliconDependant) {
                Si_Flux += (FunctGroupArray[guild].processProps[0].mortality + FunctGroupArray[guild].processProps[0].lysis
                        + FunctGroupArray[guild].processProps[0].preyEaten[processType]);
            }
        }

        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] = Si_Flux * X_SiN - r_DSi * DSi;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = Si_Flux * X_SiN;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = r_DSi * DSi;
        break;
    case SED:

        DSi = bm->atEcologyModule->localSed[*PhysioChemArray[index].tracerIndex];
        Si_Flux = 0;
        for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
            if (FunctGroupArray[guild].isSiliconDependant) {
                Si_Flux += (FunctGroupArray[guild].processProps[0].mortality + FunctGroupArray[guild].processProps[0].lysis
                        + FunctGroupArray[guild].processProps[0].preyEaten[processType]);
            }
        }

        bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] = Si_Flux * X_SiN - r_DSi * DSi;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = Si_Flux * X_SiN;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = r_DSi * DSi;

        break;
    case EPIFAUNA:
        Si_Flux = 0.0;
        for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
            if (FunctGroupArray[guild].isSiliconDependant) {
                Si_Flux += (FunctGroupArray[guild].processProps[0].preyEaten[WC] + FunctGroupArray[guild].processProps[0].preyEaten[EPIFAUNA]
                        + FunctGroupArray[guild].processProps[0].dead);
            }
        }

        bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] += (Si_Flux * X_SiN);
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = (Si_Flux * X_SiN);
        break;
    }
}
/**
 *  \brief The Nitrate tracer flux calculation function.
 *  
 */  
void NitrateROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    switch (processType) {
    case WC:
        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->nitrif - bm->NutsLost[wc_id][NO_id];

        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->nitrif;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][NO_id];
        break;
    case SED:     
        bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] = bm->atEcologyModule->Nitrification - bm->atEcologyModule->Denitrification - bm->NutsLost[sed_id][NO_id];

        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = bm->atEcologyModule->Nitrification;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->atEcologyModule->Denitrification + bm->NutsLost[sed_id][NO_id];
        break;
    case EPIFAUNA:
        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] += - bm->NutsLost[wc_id][NO_id];
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][NO_id];
        
        bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] += - bm->NutsLost[sed_id][NO_id];
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][NO_id];
        break;
    }
}
/**
 *  \brief The Micronutrient tracer flux calculation function.
 * 
 *  Micronutrient flux is dependant on N flux minus uptake due to primary producers.
 *  
 */
void MicronutrientROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    FPTYPE gain = 0.0;
    FPTYPE loss = 0.0;
        
    if(bm->flagmicro){
        switch (processType) {
            case WC:
                gain = (
                    bm->atEcologyModule->tracerFlux[NH3_i] 
                    + FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->nitrif 
                    + bm->NutsLost[wc_id][NH_id]
                ) * X_FeN;
                
                bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] = gain- bm->NutsLost[wc_id][Fe_id];
        
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain;
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][Fe_id];
            
                break;
            case SED:  
                gain  = (bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->Nitrification + bm->NutsLost[sed_id][NH_id]) * X_FeN;
                
                bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] = gain - bm->NutsLost[sed_id][Fe_id];
        
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = gain;
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][Fe_id];
           
                break;
            case EPIFAUNA:
          
                gain = bm->NutsProd[wc_id][NH_id] * X_FeN;
                bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] += gain - bm->NutsLost[wc_id][Fe_id];
            
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = gain;
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][Fe_id];
    
                gain = bm->NutsProd[sed_id][NH_id] * X_FeN;
                bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] += gain - bm->NutsLost[sed_id][Fe_id];
        
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = gain;
                bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][Fe_id];
           
                break;
        }
    }else{
        /* Set all the tracers and debug values to 0 */
        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] = 0.0;
        bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex] = 0.0;
        
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = 0.0;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = 0.0;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = 0.0;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = 0.0;
    }
        
}
/**
 *  \brief The DON tracer flux calculation function.
 * 
 */
void DONROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    int guild;

    switch (processType) {
        case WC:
        bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex] = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->solDON + FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->solDON 
            - bm->atEcologyModule->DONremin + FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->prodnDON;
    
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->solDON + FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->solDON + FunctGroupArray[bm->atEcologyModule->pelagicBactIndex].invertProps->prodnDON;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->atEcologyModule->DONremin;

        break;
    case SED:    
        bm->atEcologyModule->sedFlux[DON_i] = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->solDON + FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->solDON - bm->atEcologyModule->DONremin + FunctGroupArray[bm->atEcologyModule->sedBactIndex].invertProps->prodnDON;

        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = FunctGroupArray[bm->atEcologyModule->LabDetIndex].invertProps->solDON + FunctGroupArray[bm->atEcologyModule->RefDetIndex].invertProps->solDON + FunctGroupArray[bm->atEcologyModule->sedBactIndex].invertProps->prodnDON;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->atEcologyModule->DONremin;
       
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
void OxygenROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    switch (processType) {
    case WC:
        bm->atEcologyModule->tracerFlux[Oxygen_i] = - X_ON * ( bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i] );
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = X_ON * (bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i]);
           
        break;
    case SED:  
        bm->atEcologyModule->sedFlux[Oxygen_i] = - X_ON * ( bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i] );
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = X_ON * (bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i]);
        
        break;
    case EPIFAUNA:
        
        bm->atEcologyModule->tracerFlux[Oxygen_i] += - X_ON * (bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i]);
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = X_ON * (bm->atEcologyModule->tracerFlux[NH3_i] + bm->atEcologyModule->tracerFlux[NO3_i]);
        
        bm->atEcologyModule->sedFlux[Oxygen_i] += - X_ON * ( bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i] );
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = X_ON * (bm->atEcologyModule->sedFlux[NH3_i] + bm->atEcologyModule->sedFlux[NO3_i]);
                
        break;
    }

}
/**
 *  \brief The Dissolved Silica tracer flux calculation function.
 * 
 */
void DissolvedSilicaROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index) {

    FPTYPE DSi;

    switch (processType) {
    case WC:
        DSi = bm->atEcologyModule->localTracer[Det_Si_i];
        bm->atEcologyModule->tracerFlux[Si_i] = r_DSi * DSi - bm->NutsLost[wc_id][Si_id];

        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][gain_id] = r_DSi * DSi;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][WC][loss_id] = bm->NutsLost[wc_id][Si_id];
        break;
    case SED:       
        DSi = bm->atEcologyModule->localSed[Det_Si_i];
    
        bm->atEcologyModule->sedFlux[Si_i] = r_DSi*DSi - bm->NutsLost[sed_id][Si_id];

        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][gain_id] = r_DSi * DSi;
        bm->atEcologyModule->DebugFluxInfo[PhysioChemArray[index].debugIndex][SED][loss_id] = bm->NutsLost[sed_id][Si_id];
        break;
    case EPIFAUNA:
        
        break;
    }
}
