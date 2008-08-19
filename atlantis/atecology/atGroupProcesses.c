
/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include "attime.h"
#include "atlog.h"
#include "atecology.h"
#include "atbiolUtil.h"
#include "atecologyModule.h"
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

 /**
        Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
        NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.
        
        Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
        the sediment
//**/        
//void PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int guild)
//{
//    
//    double DL = newwctr[bm->current_box][bm->current_layer][Lab_Det_N_i];
//    double DR = newwctr[bm->current_box][bm->current_layer][Ref_Det_N_i];
//    double initialBiomass = newwctr[bm->current_box][bm->current_layer][FunctGroupArray[guild].totNTracers[0]];
//     
//
//    doPrimaryProduction(bm, guild, bm->flagnut, initialBiomass, DIN, NH, NO, Si, Fe, IRR, llogfp);
//        
//        em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis;
//
//        bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
//        bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->lysis;
//
//        em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
//}
//
//void PhytoPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort)
//{
//    /*
//     * NETFLUX[Diatom_N_i] = PLgrowth - PLlysis - bm->INVERT_PREYeaten[PLinv_id];
//    NETFLUX[Diatom_S_i] = (PLgrowth - PLlysis - bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;
//
//    bm->DebugFluxInfo[PLguild_id][gain_id] = PLgrowth;
//    bm->DebugFluxInfo[PLguild_id][loss_id] = PLlysis - bm->INVERT_PREYeaten[PLinv_id];
//    */
//    
//    
//}

void ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int guild, double *PB_DL, double *PB_DR, double *PREYinfo, 
    double *GRAZEinfo, double  ***VERTinfo)
{
    double DL = newwctr[bm->current_box][bm->current_layer][Lab_Det_N_i];
    double DR = newwctr[bm->current_box][bm->current_layer][Ref_Det_N_i];
    double initialBiomass = newwctr[bm->current_box][bm->current_layer][FunctGroupArray[guild].totNTracers[0]];
    
    
    invertGraze(bm, guild,llogfp, FALSE, FALSE, FALSE, 0, initialBiomass, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
            bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
            bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], *PB_DL, *PB_DR,
            0.0, 0.0, p_PBwc, 0.0,
            0.0, FDL_wc,
            DL, DR, 0.0, 0.0, PREYinfo,
            GRAZEinfo, wcLayerThick, 
            FunctGroupArray[guild].invertProps->sn, VERTinfo, 0.0, 0, 1, (int)bm->SP_prms[guild][predcase_id]);

   
        em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality;

        bm->DebugFluxInfo[ZMguild_id][gain_id] = FunctGroupArray[guild].invertProps->growth;
        bm->DebugFluxInfo[ZMguild_id][loss_id] = FunctGroupArray[guild].invertProps->mortality;

        em->diagFlux[FunctGroupArray[ZMguild_id].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
        em->diagFlux[FunctGroupArray[ZMguild_id].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;
}

/*
 *  NETFLUX[MicroZoo_N_i] = ZSgrowth - ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];

    bm->DebugFluxInfo[ZSguild_id][gain_id] = ZSgrowth;
    bm->DebugFluxInfo[ZSguild_id][loss_id] = ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];
    */
int ZooPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort)
{
    
   if(bm->debug == debug_biology_process){
        fprintf(llogfp, "ZooPlanktonChangeEqn parameters: guild = %d, cohort = %d, growth = %e, mortality = %e, INVERT_PREYeaten = %e, grazing = %e\n", 
            guild, cohort, FunctGroupArray[guild].invertProps->growth,  FunctGroupArray[guild].invertProps->mortality, bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID],
            FunctGroupArray[guild].invertProps->grazing); 
   }
   
   fflush(llogfp);
   fprintf(llogfp, "FunctGroupArray[guild].preyID = %d\n", FunctGroupArray[guild].preyID);
 
   
   
    em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality
        - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
        
    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->mortality - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
              
    em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
    em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;   
    
    return 0;    
}

