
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
*/        
void PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
    double NH, NO, Si, Fe, IRR;
    double initialBiomass;
    double *tracerArray;
    int flag_sp;
    int lim_case = one_nut_lim;
    
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){        
        
         switch(processType)
        {
            case WC:
                tracerArray = em->localTracer;
            break;
            case  SED:
                tracerArray = em->localSed;
                break;
            case EPIFAUNA:
                tracerArray = em->localEpi;
                break;
        }
    
        NH = tracerArray[NH3_i];
        NO = tracerArray[NO3_i];
        IRR = tracerArray[Light_i];
        Si = tracerArray[Si_i];
        Fe  = tracerArray[MicroNut_i];
        initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];
    
        if(FunctGroupArray[guild].invert_type == LG_PHY)
            lim_case = bm->flagnut;
             
        Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0, initialBiomass, em->DIN, NH, NO, Si,
            Fe, IRR, 1.0, 0, 0, 0);

    
        bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
        bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
        bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
        bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;
        bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].invertProps->lysis;

        FunctGroupArray[guild].invertProps->chl = initialBiomass;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][processType][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
        bm->DebugInfo[guild][processType][DiagnostDL_id] = FunctGroupArray[guild].invertProps->lysis;

    }        
}

/*
NETFLUX[PicoPhytopl_N_i] = PSgrowth - PSlysis - bm->INVERT_PREYeaten[PSinv_id]; 

    bm->DebugFluxInfo[PSguild_id][gain_id] = PSgrowth;
    bm->DebugFluxInfo[PSguild_id][loss_id] = PSlysis - bm->INVERT_PREYeaten[PSinv_id];
    */
int PhytoPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
    switch(processType)
    {
        case WC:
            em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
        break;
        case  SED:
            em->sedFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
        break;
        case EPIFAUNA:
            em->epiFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->lysis - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
        break;
        
    }
 
   bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
   bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->lysis - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

   em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
   
   return 0;
}



void ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
    double DL = em->localTracer[Lab_Det_N_i];
    double DR = em->localTracer[Ref_Det_N_i];
    double initialBiomass = em->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
    int addGrazeInfo = FALSE;
    double mat_pcnt = 0.0;
   
    
    if(guild == jPWNguild_id)
        addGrazeInfo = TRUE;
    
    if((int)(bm->SP_prms[guild][flag_id]) == TRUE  && (int)(bm->SP_prms[guild][active_id]) == TRUE){
        if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
            quit("Invalid predcase for %s\n", bm->spNAME[guild]);
            
        if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS && cohort == adult_id)
        {
            if((int)(bm->SP_prms[guild][spawn_now_id] == TRUE))
                mat_pcnt = INVpopratio[FunctGroupArray[guild].spawnID][juv_id][adult_id];
        }        
            
        invertGraze(bm, guild,llogfp, TRUE, TRUE, addGrazeInfo, cohort, initialBiomass, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum,
                bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id],
                bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], bm->SP_prms[guild][E4_id], 
                0.0, 0.0, p_PBwc, 0.0,
                0.0, FDL_wc,
                DL, DR, 0.0, 0.0, 
                GRAZEinfo, wcLayerThick, 
                FunctGroupArray[guild].invertProps->sn, VERTinfo, mat_pcnt, 0, 1, (int)bm->SP_prms[guild][predcase_id]);
                
                
         if(FunctGroupArray[guild].diagTol == 2 && it_count == 1)
            RecycledNHglobal += FunctGroupArray[guild].invertProps->releaseNH;         
    }
}

/*
 *  NETFLUX[MicroZoo_N_i] = ZSgrowth - ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];

    bm->DebugFluxInfo[ZSguild_id][gain_id] = ZSgrowth;
    bm->DebugFluxInfo[ZSguild_id][loss_id] = ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];
    */
int ZooPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
//    
//   if(bm->debug == debug_biology_process){
//        fprintf(llogfp, "ZooPlanktonChangeEqn parameters: guild = %d, cohort = %d, growth = %e, mortality = %e, INVERT_PREYeaten = %e, grazing = %e\n", 
//            guild, cohort, FunctGroupArray[guild].invertProps->growth,  FunctGroupArray[guild].invertProps->mortality, bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID],
//            FunctGroupArray[guild].invertProps->grazing); 
//   }
//   
    em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].invertProps->growth - FunctGroupArray[guild].invertProps->mortality
        - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
        
    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].invertProps->growth;
    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].invertProps->mortality - bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
              
    em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].invertProps->growth;
    em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->grazing;   
    
    return 0;    
}

