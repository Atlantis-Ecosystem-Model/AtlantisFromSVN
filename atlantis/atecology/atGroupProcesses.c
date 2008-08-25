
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

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
double *getTracerArray(MSEBoxModel *bm, int processType)
{
	double *tracerArray = NULL;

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
	return tracerArray;

}
 /**
       
*/        
/***************************************************************************//*
 *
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
    double NH, NO, Si, Fe, IRR;
    double initialBiomass;
    double *tracerArray;
    int flag_sp;
    int lim_case = one_nut_lim;
    
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){        

		tracerArray = getTracerArray(bm, processType);
    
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
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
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
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
int ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
    double DL = em->localTracer[Lab_Det_N_i];
    double DR = em->localTracer[Ref_Det_N_i];
    double initialBiomass = em->localTracer[FunctGroupArray[guild].totNTracers[cohort]];
    int addGrazeInfo = FALSE;
    double mat_pcnt = 0.0;
	int processGuild = guild;    
	double DL_DRSplit = FDL_wc;
	int feed_while_spawn = 1;
	int globalEaten = TRUE;
	int callFish = TRUE;
	int			sp;
	double		avail_fishfood = 0;
	double		grazeFISH = 0.0;
	int spawn_now = 0;
	double sedbact_DL = 0.0;
	double sedbact_DR = 0.0;
	double PB_scale = p_PBwc;
	double BB_scale = 0.0;
	double mL_other = 0.0;
	double DLsed = 0.0;
	double DRsed = 0.0;
	double KDEP_sp = wcLayerThick;

	if(guild == ZMguild_id || guild == ZSguild_id){
		callFish = FALSE;
		globalEaten = FALSE;
	}
	if(guild == ZLguild_id){
		globalEaten = TRUE;
		callFish = FALSE;
	}
	
	if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
		processGuild = FunctGroupArray[guild].ageGroupGuilds[cohort];
		DL_DRSplit = FDL_benth;
		feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]);
	}

	if(processGuild == PWNguild_id)
        addGrazeInfo = TRUE;

    if((int)(bm->SP_prms[guild][flag_id]) == TRUE  && (int)(bm->SP_prms[guild][active_id]) == TRUE){
        if( (int)(bm->SP_prms[guild][predcase_id]) == 3 )  
            quit("Invalid predcase for %s\n", bm->spNAME[guild]);
            
        if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS && cohort == adult_id)
        {
            if((int)(bm->SP_prms[guild][spawn_now_id] == TRUE))
                mat_pcnt = INVpopratio[FunctGroupArray[guild].spawnID][juv_id][adult_id];
        }        
           
	   if(bm->debug == debug_biology_process){
			fprintf(llogfp, "invertGraze parameters: guild = %d, callFish = %d, eatenGlobal = %d, addGrazeInfo = %d, cohort = %d, biomass = %.10e, c_sp = %.10e,  mum = %.10e, KL = %.10e, KU = %.10e, vl = %.10e, ht = %.10e, E1_SP = %.10e, E2_SP = %.10e, EDL_SP = %.10e, EDR_SP = %.10e, bact_DL = %.10e, bact_DR = %.10e, sedbact_DL = %.10e, sedbact_DR = %.10e,  PB_scale = %.10e,  BB_scale = %.10e, mL_other = %.10e, FDL_SP = %.10e, DL = %.10e, DR = %.10e, DLsed = %.10e, DRsed = %.10e, KDEP_sp = %.10e, sp_sn = %.10e, mat_pcnt = %.10e, spawn_now = %d, feed_while_spawn = %d, predcase_sp  = %d\n", 
				 processGuild, callFish, globalEaten, 
				 addGrazeInfo, cohort, initialBiomass, FunctGroupArray[processGuild].invertProps->SP_C,  FunctGroupArray[processGuild].invertProps->mum,
				 bm->SP_prms[processGuild][KL_id], bm->SP_prms[processGuild][KU_id], FunctGroupArray[processGuild].invertProps->vl, FunctGroupArray[processGuild].invertProps->ht, bm->SP_prms[processGuild][E1_id],
				 bm->SP_prms[processGuild][E1_id], bm->SP_prms[processGuild][E3_id], bm->SP_prms[processGuild][E4_id], 
				 em->PB_DL, em->PB_DR, 0.0, 0.0, p_PBwc, 0.0,
				 0.0, DL_DRSplit, DL, DR, 0.0, 0.0, KDEP_sp,
				 FunctGroupArray[processGuild].invertProps->sn, mat_pcnt, spawn_now, feed_while_spawn, (int)bm->SP_prms[processGuild][predcase_id]);

		}

		/* All other feeding regimes */
		if(callFish == TRUE){
			Avail_Fish(bm, llogfp, processGuild, cohort, FunctGroupArray[processGuild].invertProps->sn, &avail_fishfood, VERTinfo);
			PREYinfo[availfish_id] = avail_fishfood;
		}

		Eat(bm, llogfp, (int)bm->SP_prms[processGuild][predcase_id], processGuild, cohort, initialBiomass, FunctGroupArray[processGuild].invertProps->SP_C, FunctGroupArray[processGuild].invertProps->mum, 
			bm->SP_prms[processGuild][KL_id], bm->SP_prms[processGuild][KU_id],
			FunctGroupArray[processGuild].invertProps->vl, FunctGroupArray[processGuild].invertProps->ht, bm->SP_prms[processGuild][E1_id],
			bm->SP_prms[processGuild][E1_id], bm->SP_prms[processGuild][E3_id], bm->SP_prms[processGuild][E4_id], 1.0, feed_while_spawn, spawn_now, 
			mat_pcnt, PREYinfo, GRAZEinfo);

		if(callFish == TRUE){
			grazeFISH = GRAZEinfo[availfish_id];
			Partition_grazed_fish(bm, processGuild, cohort, FunctGroupArray[processGuild].invertProps->sn, avail_fishfood, grazeFISH, VERTinfo, llogfp);
		}
		
		for(sp=0; sp<nprey_id; sp++){
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
			if(addGrazeInfo == TRUE){
				if(sp < DLinv_id || sp == MBwcinv_id)
					FunctGroupArray[processGuild].processProps->GrazeLive += GRAZEinfo[sp];
			}
			if(globalEaten == TRUE)
				bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
		}

		Invert_Activities(bm, llogfp, processGuild, initialBiomass, bm->SP_prms[processGuild][E1_id], bm->SP_prms[processGuild][E3_id], bm->SP_prms[processGuild][E4_id],
						em->PB_DL, em->PB_DR,
						sedbact_DL, sedbact_DR, PB_scale, BB_scale,
						mL_other, DL_DRSplit, 
						DL, DR, DLsed, DRsed, PREYinfo, 
						GRAZEinfo, KDEP_sp);
		

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[processGuild].invertProps->prodnDL;
		bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[processGuild].invertProps->prodnDR;
		bm->NutsProd[wc_id][NH_id] += FunctGroupArray[processGuild].invertProps->releaseNH;

		if(globalEaten == TRUE){
			bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[processGuild].invertProps->prodnDL;
			bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[processGuild].invertProps->prodnDR;
			bm->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[processGuild].invertProps->releaseNH;

		}
		/* Diagnostic information storage */
		bm->DebugInfo[processGuild][wc_id][DiagnostNH_id] = FunctGroupArray[processGuild].invertProps->releaseNH;
		bm->DebugInfo[processGuild][wc_id][DiagnostDL_id] = FunctGroupArray[processGuild].invertProps->prodnDL - GRAZEinfo[DLinv_id];
		bm->DebugInfo[processGuild][wc_id][DiagnostDR_id] = FunctGroupArray[processGuild].invertProps->prodnDR - GRAZEinfo[DRinv_id];

     
		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1 && FunctGroupArray[guild].groupType != AGE_STRUCTURED_BIOMASS)
			RecycledNHglobal += FunctGroupArray[processGuild].invertProps->releaseNH;         
    }
}


/*
 *  NETFLUX[MicroZoo_N_i] = ZSgrowth - ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];

    bm->DebugFluxInfo[ZSguild_id][gain_id] = ZSgrowth;
    bm->DebugFluxInfo[ZSguild_id][loss_id] = ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];

	NETFLUX[Carniv_Zoo_N_i] = ZLgrowth - ZLmortality - ZLdead
			- bm->INVERT_PREYeaten[ZLinv_id];

		bm->DebugFluxInfo[ZLguild_id][gain_id] = ZLgrowth;
		bm->DebugFluxInfo[ZLguild_id][loss_id] = ZLmortality + ZLdead + bm->INVERT_PREYeaten[ZLinv_id];

    */
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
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
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	int predcase_sp;
	double NH, NO, Si, Fe, IRR,initialBiomass, DL, DR, DF;
	double DFscale;
	double DFphagotroph;
	double DFgrazeTot;
	double *tracerArray;
	int      inv_feed_while_spawn = 1;
	int      inv_spawn_now = 0;
	double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools
	int sp;

    if((int)(bm->SP_prms[guild][flag_id])){
         predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
		  if( predcase_sp == 3 )  
			  quit("Invalid predcase for %s\n", bm->spNAME[guild]);

		 tracerArray = getTracerArray(bm, processType);
		 NH = tracerArray[NH3_i];
         NO = tracerArray[NO3_i];
         IRR = tracerArray[Light_i];
         Si = tracerArray[Si_i];
         Fe  = tracerArray[MicroNut_i];
		 DL  = tracerArray[Lab_Det_N_i];
		 DR  = tracerArray[Ref_Det_N_i];
		 DF  = tracerArray[DinoFlag_N_i];
         initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];


        /* Photosynthetic growth - as per the other phototrophs, though there is
        some increase in efficiency at low light levels, represented here by 
        increasing effective light available */

        if( ((IRR / FunctGroupArray[guild].invertProps->KI) < 0.1) && IRR != 0.0 )
            FunctGroupArray[guild].invertProps->SP_IRR = FunctGroupArray[guild].invertProps->KI * (0.01 * IRR + 0.018);
        else
            FunctGroupArray[guild].invertProps->SP_IRR = IRR;

        Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, initialBiomass, em->DIN, NH, NO, Si,
            Fe, FunctGroupArray[guild].invertProps->SP_IRR, bm->SP_prms[guild][E1_id], 0, 0, 0);

        /* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
        The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
        First determine potential grazing - dinoflagellates ae reported to feed on-
        flagellates, diatoms, bacteria and cryptophytes */

        if( predcase_sp == 3 )  
            quit("Invalid predcase for DF\n");
        else  /* All other feeding regimes */

            Eat(bm, llogfp, predcase_sp, guild, 0, initialBiomass, FunctGroupArray[guild].invertProps->SP_C, FunctGroupArray[guild].invertProps->mum, bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id], 
			FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id], 0.0, bm->SP_prms[guild][E1_id], 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo);

        GRAZEinfo[PBinv_id] = (GRAZEinfo[DLinv_id] * em->PB_DL / (DL + small) + GRAZEinfo[DRinv_id] * em->PB_DR / (DR + small)) * p_PBwc;
        FunctGroupArray[guild].processProps->GrazeLive += GRAZEinfo[PBinv_id] + GRAZEinfo[DLinv_id] + GRAZEinfo[DRinv_id];

        /* Phagotrophic growth tops photosynthetic growth up to the maximum possible
        if nutrients non-limiting unless this is more than could be physically grazed
        (as that's where the extra nutrient is coming from) and then grazing sets the
        addition growth.*/
		DFphagotroph = min(FunctGroupArray[guild].processProps->GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
		FunctGroupArray[guild].invertProps->growth += bm->SP_prms[guild][E1_id] * DFphagotroph;
       
        /* Scale grazing to match what is actually required if could graze more than
        is needed to match potential nutrient non-limited phototrophic growth */
        DFscale = DFphagotroph / (FunctGroupArray[guild].processProps->GrazeLive + small);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp] * DFscale;
        }

        DFgrazeTot = FunctGroupArray[guild].processProps->GrazeLive * DFscale;
                
        /* Must modify nutrient stress related lysis of dinoflagellates to take
        into account mitigating effects of phagotrophy) - if grazing more than
        what's needed to garner nutrients for photosynthesis then as if hN = 1.0
        otherwise have contribution of hN = the proportion of photosynthetic nutrient
        need made up by the grazing. */
		FunctGroupArray[guild].invertProps->lysis = FunctGroupArray[guild].invertProps->KLYS * DF / (FunctGroupArray[guild].invertProps->hN + DFscale * (1.0 - FunctGroupArray[guild].invertProps->hN) + 0.1);

        /* Unlike other consumers there is no excretion (production of NH) as 
        assimilation efficiency not growth was used in determining N obtained by
        phagotrophy. */

		bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
        bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
        bm->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
        bm->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].invertProps->lysis;

		FunctGroupArray[guild].invertProps->chl = DF;

        /* Diagnostic information storage */
		bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->lysis;

    } 
}

