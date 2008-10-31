/**************************************************************************//**
\file
\brief The invertebrate process and rate of change functions.


******************************************************************************/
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
 *
 * This function is called before each proecc function.
 *
 *
 */
//void preProcessFunction(MSEBoxModel *bm, int processType, int guild, int cohort)
//{
//	int i;
//
//	for(i = 0; i < bm->K_num_tot_sp; i++){
//		spGRAZEinfo[i][wc_id] = 0.0;
//		spGRAZEinfo[i][sed_id] = 0.0;
//		spGRAZEinfo[i][epi_id] = 0.0;
//	}
//
//
//}
void updateDetritus(MSEBoxModel *bm, int processType, int guild,  int processGuild, int cohort)
{
	switch(processType){

	case WC:
		FunctGroupArray[PBguild_id].processProps[0].preyEaten[wc_id] += GRAZEinfo[PBguild_id][wc_id];
		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRguild_id][wc_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLguild_id][wc_id];
		bm->DetritusProd[wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
		bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL + FunctGroupArray[guild].processProps[cohort].lysis;
		bm->NutsProd[wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

		bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
		bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
		bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
		bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){

			FunctGroupArray[PBguild_id].processProps[0].preyEatenGlobal[wc_id][wc_id] += GRAZEinfo[PBguild_id][wc_id];
			bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRguild_id][wc_id];
			bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLguild_id][wc_id];
			bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			bm->NutsProdGlobal[wc_id][wc_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		break;
	case SED:

		FunctGroupArray[BBguild_id].processProps[0].preyEaten[sed_id] += GRAZEinfo[BBguild_id][sed_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRguild_id][sed_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLguild_id][sed_id];
		bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;// + FunctGroupArray[guild].processProps[cohort].lysis;
		bm->DetritusProd[sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
		bm->NutsProd[sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;

//		bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
//		bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
//		bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
//		bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;


		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			/* Update global fluxes */
			FunctGroupArray[BBguild_id].processProps[0].preyEatenGlobal[processType][sed_id] += GRAZEinfo[BBguild_id][sed_id];
			bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[DRguild_id][sed_id];
			bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[DLguild_id][sed_id];
			bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDL;
			bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += FunctGroupArray[guild].processProps[cohort].prodnDR;
			bm->NutsProdGlobal[sed_id][sed_id][NH_id] += FunctGroupArray[guild].processProps[cohort].releaseNH;
		}

		break;
	case EPIFAUNA:

		FunctGroupArray[PBguild_id].processProps[0].preyEaten[wc_id] += GRAZEinfo[PBguild_id][wc_id];
		FunctGroupArray[BBguild_id].processProps[0].preyEaten[sed_id] +=  GRAZEinfo[BBguild_id][sed_id];

		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRguild_id][wc_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLguild_id][wc_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRguild_id][sed_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLguild_id][sed_id];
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
			FunctGroupArray[PBguild_id].processProps[0].preyEatenGlobal[epi_id][wc_id] += GRAZEinfo[PBguild_id][wc_id];
			FunctGroupArray[BBguild_id].processProps[0].preyEatenGlobal[epi_id][sed_id] += GRAZEinfo[BBguild_id][sed_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRguild_id][wc_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLguild_id][wc_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id] += GRAZEinfo[DRguild_id][sed_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id] += GRAZEinfo[DLguild_id][sed_id];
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


void updateDebugInfo(MSEBoxModel *bm, int processType, int guild)
{
	switch(processType){

	case WC:
		/* Diagnostic information storage */
		bm->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
		bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLguild_id][processType];
		bm->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRguild_id][processType];
		break;
	case SED:
	   /* Diagnostic information storage */
	   bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = FunctGroupArray[guild].invertProps->releaseNH;
	   bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLguild_id][sed_id] - FunctGroupArray[guild].invertProps->uptakeDL;
	   bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRguild_id][sed_id] - FunctGroupArray[guild].invertProps->uptakeDR;
	   break;
	case EPIFAUNA:
	   /* Diagnostic information storage */
	   bm->DebugInfo[guild][epi_id][DiagnostNH_id] = FunctGroupArray[guild].invertProps->releaseNH;
	   if(FunctGroupArray[guild].invert_type == SED_EP_OTHER
	   				|| FunctGroupArray[guild].invert_type == SED_EP_FF
	   				|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
	   ){
		   bm->DebugInfo[guild][epi_id][DiagnostDL_id] = - GRAZEinfo[DLguild_id][processType];
		   bm->DebugInfo[guild][epi_id][DiagnostDR_id] = -GRAZEinfo[DRguild_id][processType];
		   bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLguild_id][sed_id];
		   bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = FunctGroupArray[guild].invertProps->prodnDR - GRAZEinfo[DRguild_id][sed_id];

	   }else{


		   bm->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].invertProps->prodnDL - GRAZEinfo[DLguild_id][processType];
		   bm->DebugInfo[guild][epi_id][DiagnostDR_id] = FunctGroupArray[guild].invertProps->prodnDR -GRAZEinfo[DRguild_id][processType];
		   bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = - GRAZEinfo[DLguild_id][sed_id];
		   bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] = - GRAZEinfo[DRguild_id][sed_id];
	   }

	   if(!(FunctGroupArray[guild].diagTol == 2 && it_count == 1)){
		   bm->DebugInfo[guild][epi_id][DiagnostDL_id] += - FunctGroupArray[guild].invertProps->transDR / wcLayerThick;
		   bm->DebugInfo[guild][epi_id][DiagnostDRsed_id] += FunctGroupArray[guild].invertProps->transDR / wcLayerThick;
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

FPTYPE *getFluxArray(MSEBoxModel *bm, int processType)
{
	FPTYPE *fluxArray = NULL;

	switch(processType)
    {
        case WC:
			fluxArray = em->tracerFlux;
			break;
        case  SED:
			fluxArray = em->sedFlux;
            break;
        case EPIFAUNA:
			fluxArray = em->epiFlux;
            break;
    }
	return fluxArray;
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
        Fe  = tracerArray[MicroNut_i];
        initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		switch(processType)
		{
		case WC:
			if(FunctGroupArray[guild].invert_type == LG_PHY)
				lim_case = bm->flagnut;

			Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0, initialBiomass, em->DIN, NH, NO, Si,
				Fe, IRR, 1.0, 0, 0, 0);

			//updateDetritus(bm, WC, guild, guild, cohort);

			bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
			bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
			bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
			bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

            bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;


			FunctGroupArray[guild].invertProps->chl = initialBiomass;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][processType][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
			bm->DebugInfo[guild][processType][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

			break;
		case SED:

			if((int)(FunctGroupArray[guild].speciesParams[flag_id])){

                if(guild == MBguild_id)
                {
                    Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0, initialBiomass, em->DIN, NH, NO, Si,
                     Fe, IRR, 1.0, 0, 0, 0);

                   // updateDetritus(bm, SED, guild, guild, cohort);

                    bm->NutsLost[processType][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
                    bm->NutsLost[processType][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
                    bm->NutsLost[processType][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
                    bm->NutsLost[processType][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;
                    bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;


                    FunctGroupArray[guild].invertProps->chl = initialBiomass;

                     /* Diagnostic information storage */
                    bm->DebugInfo[guild][processType][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
                    bm->DebugInfo[guild][processType][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;

                }
                else{
                	mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];

    				FunctGroupArray[guild].processProps[cohort].mortality = mL_sp * initialBiomass;
    				bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality;
    				FunctGroupArray[guild].invertProps->chl = initialBiomass;

    				/* Diagnostic information storage */
    				bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality;
                    }
			} else {
				FunctGroupArray[guild].processProps[cohort].mortality = 0.0;
				FunctGroupArray[guild].invertProps->chl = 0.0;
			}
			break;
		case EPIFAUNA:
			IRR = em->localSed[Light_i];

			if(guild == SGguild_id){

				NH = em->localSed[NH3_i];
				NO = em->localSed[NO3_i];

				area_hab = getAreaHab(bm, guild, 0);
				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, initialBiomass, em->DINs, NH, NO, 0, 0,
					IRR, 1.0, FunctGroupArray[guild].invertProps->mS * em->DIN, FunctGroupArray[guild].invertProps->max, area_hab);

				bm->NutsLost[sed_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH / (smLayerThick * sporosity);
				bm->NutsLost[sed_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO / (smLayerThick * sporosity);
				bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality / smLayerThick;

				/* Diagnostic information storage */
				bm->DebugInfo[guild][epi_id][DiagnostNHsed_id] = -FunctGroupArray[guild].invertProps->uptakeNH / (smLayerThick * sporosity);
				bm->DebugInfo[guild][epi_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality / smLayerThick;

			}
			else
			{
				NH = em->localTracer[NH3_i];
				NO = em->localTracer[NO3_i];

				area_hab = getAreaHab(bm, guild, 0);
				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1, initialBiomass, em->DIN, NH, NO, 0, 0,
					IRR, 1.0, FunctGroupArray[guild].invertProps->mS * surf_stress, FunctGroupArray[guild].invertProps->max, area_hab);

				bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH / wcLayerThick;
				bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO / wcLayerThick;
				bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality / wcLayerThick;

                /* Diagnostic information storage */
				bm->DebugInfo[guild][epi_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH / wcLayerThick;
				bm->DebugInfo[guild][epi_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].mortality / wcLayerThick;
			}

			break;
		default:
			quit("Process type %d not recognised.\n", processType);

		}
    }

    return TRUE;
}

/*

NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]] = PSgrowth - PSlysis - bm->INVERT_PREYeaten[PSinv_id];


    bm->DebugFluxInfo[PSguild_id][gain_id] = PSgrowth;
    bm->DebugFluxInfo[PSguild_id][loss_id] = PSlysis - FunctGroupArray[PSguild_id].processProps[0].preyEaten[habitat_type];

	NETFLUX[Diatom_N_i] = - PLmortality -FunctGroupArray[PLguild_id].processProps[0].preyEaten[habitat_type];
	NETFLUX[Diatom_S_i] = - (PLmortality +FunctGroupArray[PLguild_id].processProps[0].preyEaten[habitat_type]) * X_SiN;

	bm->DebugFluxInfo[PLguild_id][loss_id] = PLmortality +FunctGroupArray[PLguild_id].processProps[0].preyEaten[habitat_type];

    */
/***************************************************************************//*
 *
 *  \brief The PhytoPlankton rate of change equations.
 *
 *
 *
 *****************************************************************************/
int PhytoPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE *fluxTracer;
	int hab;
    fluxTracer = getFluxArray(bm, processType);


	switch(processType)
	{
		case WC:
			fluxTracer[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth - FunctGroupArray[guild].processProps[cohort].lysis - FunctGroupArray[guild].processProps[0].preyEaten[processType];
			bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
			bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[cohort].lysis - FunctGroupArray[guild].processProps[0].preyEaten[processType];

			em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth;

			break;
		case SED:
			fluxTracer[FunctGroupArray[guild].totNTracers[0]] = -FunctGroupArray[guild].processProps[cohort].mortality - FunctGroupArray[guild].processProps[0].preyEaten[processType];
			bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality + FunctGroupArray[guild].processProps[0].preyEaten[processType];

			break;
		case EPIFAUNA:

            for(hab = wc_id; hab <= epi_id; hab++)
            {
                em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].processProps[0].preyEaten[hab];
                bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[0].preyEaten[hab];
            }

            em->sedFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].invertProps->BGgrazeSed;
            bm->DebugFluxInfo[guild][loss_id] += FunctGroupArray[guild].invertProps->BGgrazeSed;

			break;
	}
   return 0;
}
/***************************************************************************//*
 *
 *  \brief The Zooplankton process calculations.
 *
 *
 *
 *****************************************************************************/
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
	FPTYPE KDEP_sp = wcLayerThick;
	FPTYPE *tracerArray = getTracerArray(bm, processType);
	FPTYPE hO_BO;
	FPTYPE BO, O2, BC, BD, DC, MB;
	FPTYPE avail_BB;
	FPTYPE E2_sp, E3_sp, E4_sp, eat_KDEP_sp = 1.0;
	FPTYPE bact_DL, bact_DR, sedbact_DL, sedbact_DR;
	FPTYPE eatBiomass = -1;
	FPTYPE sDLscale;
    int hab;
    int preyID;

	hO_BO = 1.0;

	BO = tracerArray[FunctGroupArray[BOguild_id].totNTracers[0]];
	O2 = tracerArray[Oxygen_i];
	BD = tracerArray[FunctGroupArray[BDguild_id].totNTracers[0]];
    BC = tracerArray[FunctGroupArray[BCguild_id].totNTracers[0]];
    DC = tracerArray[FunctGroupArray[DCguild_id].totNTracers[0]];
	MB = tracerArray[FunctGroupArray[MBguild_id].totNTracers[0]];

    DL = em->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
    DR = em->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
    DLsed = em->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
    DRsed = em->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];

	initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];

	E2_sp = FunctGroupArray[guild].speciesParams[E1_id];
	E3_sp = FunctGroupArray[guild].speciesParams[E3_id];
	E4_sp = FunctGroupArray[guild].speciesParams[E4_id];

    bact_DL = em->PB_DL * FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];
    bact_DR = em->PB_DR  * FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];

    sedbact_DL = em->BB_DL * FunctGroupArray[guild].invertProps->SedBactCoeff[processType];
    sedbact_DR = em->BB_DR * FunctGroupArray[guild].invertProps->SedBactCoeff[processType];

    DL = DL * FunctGroupArray[guild].invertProps->DetCoeff[processType];
    DR = DR  * FunctGroupArray[guild].invertProps->DetCoeff[processType];
    DLsed = DLsed * FunctGroupArray[guild].invertProps->sedDetCoeff[processType];
    DRsed = DRsed* FunctGroupArray[guild].invertProps->sedDetCoeff[processType];

	if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
		DL_DRSplit = FDL_benth;
		feed_while_spawn = (int)(FunctGroupArray[guild].speciesParams[feed_while_spawn_id]);
		if(guild == PWNguild_id && cohort == adult_id && processType != EPIFAUNA)
			addGrazeInfo = TRUE;
	}

    if((int)(FunctGroupArray[guild].speciesParams[flag_id]) == TRUE  && (int)(FunctGroupArray[guild].speciesParams[active_id]) == TRUE){
        if( (int)(FunctGroupArray[guild].speciesParams[predcase_id]) == 3 )

            quit("Invalid predcase for %s\n", bm->spNAME[guild]);

        /* All other feeding regimes */
		switch(processType)
		{
			case WC:
				eatBiomass = initialBiomass;
				break;

			case SED:
                addGrazeInfo = FALSE;
				DL_DRSplit = FDL_benth;

				if( FunctGroupArray[guild].invertProps->flagLim)
					eatBiomass = max(small, initialBiomass * (1.0 - initialBiomass / (FunctGroupArray[guild].invertProps->max * (area_flat + area_soft) + small)));
				else
					eatBiomass = initialBiomass;

				hO_BO = Oxygen(bm->O2case, O2, FunctGroupArray[guild].invertProps->KO2, FunctGroupArray[guild].invertProps->KO2LIM, FunctGroupArray[guild].invertProps->mD);
				Prey_Avail(bm, llogfp, guild, BO, BD, BC, MB, DLsed, DRsed, DC, FunctGroupArray[guild].invertProps->KDEP, 1.0, 1.0, 1.0, PREYinfo, &avail_BB, processType);
				BB_scale = avail_BB * p_BBben;
				PB_scale = 0;
				mL_other = (1.0 - hO_BO) * FunctGroupArray[guild].invertProps->mO;
				E2_sp = 0.0;
				break;

			case EPIFAUNA:
				initialBiomass = em->localTracer[FunctGroupArray[guild].totNTracers[cohort]];

                BD = em->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
                BC = em->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
                BO = em->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];

				sDLscale = min(1,k_refsDL/(DLsed+small));

				if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
                    E2_sp = 0.0;
					spawn_now = (int)(FunctGroupArray[guild].speciesParams[spawn_now_id]);
				}
				eatBiomass = initialBiomass;

				if(guild == PWNguild_id){
					DLsed = DLsed * sDLscale;

					PB_scale = p_PBben;
					BB_scale = FunctGroupArray[guild].invertProps->availBB * p_BBben;
					mL_other = 0;

					if(cohort == juv_id)
                        eat_KDEP_sp = FunctGroupArray[guild].invertProps->KDEP;
				}
				break;
		}

        if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS && cohort == adult_id)
        {
            if((int)(FunctGroupArray[guild].speciesParams[spawn_now_id] == TRUE))
                mat_pcnt = INVpopratio[FunctGroupArray[guild].spawnID][juv_id][adult_id];
        }

        Avail_Fish(bm, llogfp, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, &avail_fishfood, VERTinfo);

		PREYinfo[availfish_id][wc_id] = avail_fishfood;

		Eat(bm, llogfp, (int)FunctGroupArray[guild].speciesParams[predcase_id], guild, cohort, eatBiomass,
            FunctGroupArray[guild].processProps[cohort].SP_C*hO_BO, FunctGroupArray[guild].processProps[cohort].mum,
			FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id],
			FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, FunctGroupArray[guild].speciesParams[E1_id],
			E2_sp, E3_sp, E4_sp, eat_KDEP_sp, feed_while_spawn, spawn_now,
			mat_pcnt, PREYinfo, GRAZEinfo);

	    Partition_grazed_fish(bm, guild, cohort, FunctGroupArray[guild].processProps[cohort].sn, avail_fishfood, GRAZEinfo[availfish_id][wc_id], VERTinfo, llogfp);

	    /**
	     * Add up the grazeLive values in the eat order.
	     */
	    for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
	    	sp = groupEatOrder[preyID];

            if(FunctGroupArray[sp].isPrey == TRUE){

				for(hab = wc_id; hab <= epi_id; hab++){
					FunctGroupArray[sp].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab];


					if(addGrazeInfo == TRUE){
						if(FunctGroupArray[sp].invert_type != LAB_DET && FunctGroupArray[sp].invert_type != REF_DET){
							FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[sp][hab];
						}
					}

					if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
						if(FunctGroupArray[guild].invert_type == CEP)
							FunctGroupArray[sp].processProps[0].preyEatenGlobal[wc_id][hab] += GRAZEinfo[sp][hab];
						else
							FunctGroupArray[sp].processProps[0].preyEatenGlobal[processType][hab] += GRAZEinfo[sp][hab];
					}
				}
			}
		}

        if(FunctGroupArray[guild].diagTol == 2 && it_count == 1 && processType == SED)
			FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[DCguild_id][sed_id];

		Invert_Activities(bm, llogfp, guild, cohort, initialBiomass, FunctGroupArray[guild].speciesParams[E1_id],
						FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id], bact_DL, bact_DR,
						sedbact_DL, sedbact_DR, PB_scale, BB_scale,
						mL_other, DL_DRSplit,
						DL, DR, DLsed, DRsed, PREYinfo,
						GRAZEinfo, KDEP_sp);

        if(processType == WC || FunctGroupArray[guild].invert_type == CEP){
        	updateDetritus(bm, WC, guild, guild, cohort);
        	updateDebugInfo(bm, WC, guild);
        }
        else if(processType == SED){
        	updateDetritus(bm, SED, guild, guild, cohort);
        	updateDebugInfo(bm, SED, guild);
        }
        else{
        	updateDetritus(bm, EPIFAUNA, guild, guild, cohort);
        	updateDebugInfo(bm, EPIFAUNA, guild);

        }

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1 && FunctGroupArray[guild].groupType != AGE_STRUCTURED_BIOMASS)
			RecycledNHglobal += FunctGroupArray[guild].processProps[cohort].releaseNH;
    }
    if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        printEatDiagnostics(bm, logfp, guild, processType, 1);
        fprintf(llogfp, "ZooPlanktonProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e\n", bm->DetritusProd[sed_id][DLdet_id]);
    }
    return TRUE;
}

/*
 *  NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]] = ZSgrowth - ZSmortality - FunctGroupArray[ZSguild_id].processProps[0].preyEaten[habitat_type];

    bm->DebugFluxInfo[ZSguild_id][gain_id] = ZSgrowth;
    bm->DebugFluxInfo[ZSguild_id][loss_id] = ZSmortality - FunctGroupArray[ZSguild_id].processProps[0].preyEaten[habitat_type];

	NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]] = ZLgrowth - ZLmortality - ZLdead
			- FunctGroupArray[ZLguild_id].processProps[0].preyEaten[habitat_type];

		bm->DebugFluxInfo[ZLguild_id][gain_id] = ZLgrowth;
		bm->DebugFluxInfo[ZLguild_id][loss_id] = ZLmortality + ZLdead + FunctGroupArray[ZLguild_id].processProps[0].preyEaten[habitat_type];

    */
/***************************************************************************//*
 *
 *  /brief The Zooplankton change equations.
 *
 *
 *
 *****************************************************************************/
int ZooPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{

    FPTYPE *fluxArray = getFluxArray(bm, processType);
    int hab;

	switch(processType)
	{
		case WC:
			em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth - FunctGroupArray[guild].processProps[cohort].mortality
				- FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

			bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
			bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

			em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth;
			em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] = FunctGroupArray[guild].processProps[cohort].grazing;
			break;
		case SED:

			if(FunctGroupArray[guild].diagTol < 2 || (FunctGroupArray[guild].diagTol == 2 && it_count == 1)){
				fluxArray[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth - FunctGroupArray[guild].processProps[cohort].mortality
					- FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

				bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
				bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality + FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

				em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth;
				em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] =  FunctGroupArray[guild].processProps[cohort].grazing;
			}
            break;
        case EPIFAUNA:

            bm->DebugFluxInfo[guild][loss_id] = 0.0;
            for(hab = wc_id; hab <= epi_id; hab++){
                em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].processProps[0].preyEaten[hab];
                bm->DebugFluxInfo[guild][loss_id] += FunctGroupArray[guild].processProps[0].preyEaten[hab];
            }

			break;
	}
    return 0;
}

/***************************************************************************//*
 *
 *  /brief The DinoFlag functional groups change equations.
 *
 *
 *
 *****************************************************************************/

int DinoFlagChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE *fluxArray = getFluxArray(bm, processType);

	switch(processType)
	{
		case WC:
			em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth - FunctGroupArray[guild].processProps[cohort].lysis - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

			bm->DebugFluxInfo[DFguild_id][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
			bm->DebugFluxInfo[DFguild_id][loss_id] = FunctGroupArray[guild].processProps[cohort].lysis - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

			em->diagFlux[FunctGroupArray[guild].prodnTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth;
			em->diagFlux[FunctGroupArray[guild].GrazingTracers[0]] = FunctGroupArray[guild].invertProps->maxPhagotrophy;
		break;
		case SED:
			fluxArray[FunctGroupArray[guild].totNTracers[0]] = - FunctGroupArray[guild].processProps[cohort].mortality - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];
			bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality + FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

			break;
         case EPIFAUNA:
            /**
            Dinoflagellates in the water column
            **/
            em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].processProps[0].preyEaten[wc_id];
            bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[DFguild_id].processProps[0].preyEaten[wc_id];

            /**
            Dinoflagellates in the sediment
            **/

            em->sedFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].invertProps->BGgrazeSed;
            bm->DebugFluxInfo[guild][loss_id] += FunctGroupArray[guild].invertProps->BGgrazeSed;


            break;
	}
    return TRUE;

}
/***************************************************************************//*
 *
 *  /brief The DinoFlag functional groups process function.
 *
 *
 *
 *****************************************************************************/
int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE	NH, NO, Si, Fe, IRR,initialBiomass, DL, DR, DF;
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
					quit("Invalid predcase for %s\n", bm->spNAME[guild]);

				NH = tracerArray[NH3_i];
				NO = tracerArray[NO3_i];
				IRR = tracerArray[Light_i];
				Si = tracerArray[Si_i];
				Fe  = tracerArray[MicroNut_i];
				DL  = tracerArray[FunctGroupArray[DLguild_id].totNTracers[0]];
				DR  = tracerArray[FunctGroupArray[DRguild_id].totNTracers[0]];
				DF  = tracerArray[FunctGroupArray[DFguild_id].totNTracers[0]];

				/* Photosynthetic growth - as per the other phototrophs, though there is
				some increase in efficiency at low light levels, represented here by
				increasing effective light available */

				if( ((IRR / FunctGroupArray[guild].invertProps->KI) < 0.1) && IRR != 0.0 )
					FunctGroupArray[guild].invertProps->SP_IRR = FunctGroupArray[guild].invertProps->KI * (0.01 * IRR + 0.018);
				else
					FunctGroupArray[guild].invertProps->SP_IRR = IRR;

				Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, initialBiomass, em->DIN, NH, NO, Si,
					Fe, FunctGroupArray[guild].invertProps->SP_IRR, FunctGroupArray[guild].speciesParams[E1_id], 0, 0, 0);

				/* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
				The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
				First determine potential grazing - dinoflagellates ae reported to feed on-
				flagellates, diatoms, bacteria and cryptophytes */

				if( predcase_sp == 3 )
					quit("Invalid predcase for DF\n");
				else  /* All other feeding regimes */

					Eat(bm, llogfp, predcase_sp, guild, 0, initialBiomass, FunctGroupArray[guild].processProps[cohort].SP_C, FunctGroupArray[guild].processProps[cohort].mum, FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id],
					FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E1_id], 0.0, FunctGroupArray[guild].speciesParams[E1_id], 1.0, inv_feed_while_spawn, inv_spawn_now,
					inv_mat_pcnt, PREYinfo, GRAZEinfo);

				GRAZEinfo[PBguild_id][processType] = (GRAZEinfo[DLguild_id][processType] * em->PB_DL / (DL + small) + GRAZEinfo[DRguild_id][processType] * em->PB_DR / (DR + small)) * p_PBwc;
				FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[PBguild_id][processType] + GRAZEinfo[DLguild_id][processType] + GRAZEinfo[DRguild_id][processType];

				/* Phagotrophic growth tops photosynthetic growth up to the maximum possible
				if nutrients non-limiting unless this is more than could be physically grazed
				(as that's where the extra nutrient is coming from) and then grazing sets the
				addition growth.*/
				DFphagotroph = min(FunctGroupArray[guild].processProps[cohort].GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
				FunctGroupArray[guild].processProps[cohort].growth += FunctGroupArray[guild].speciesParams[E1_id] * DFphagotroph;

				/* Scale grazing to match what is actually required if could graze more than
				is needed to match potential nutrient non-limited phototrophic growth */
				DFscale = DFphagotroph / (FunctGroupArray[guild].processProps[cohort].GrazeLive + small);

                for(sp = 0; sp < bm->K_num_tot_sp; sp++){
                    if(FunctGroupArray[guild].isPrey == TRUE){
                        for(hab = wc_id; hab <= epi_id; hab++)
                            FunctGroupArray[sp].processProps[0].preyEaten[hab] +=  GRAZEinfo[sp][hab] * DFscale;
                    }
                }

				DFgrazeTot = FunctGroupArray[guild].processProps[cohort].GrazeLive * DFscale;

				/* Must modify nutrient stress related lysis of dinoflagellates to take
				into account mitigating effects of phagotrophy) - if grazing more than
				what's needed to garner nutrients for photosynthesis then as if hN = 1.0
				otherwise have contribution of hN = the proportion of photosynthetic nutrient
				need made up by the grazing. */
				FunctGroupArray[guild].processProps[cohort].lysis = FunctGroupArray[guild].invertProps->KLYS * DF / (FunctGroupArray[guild].invertProps->hN + DFscale * (1.0 - FunctGroupArray[guild].invertProps->hN) + 0.1);

				/* Unlike other consumers there is no excretion (production of NH) as
				assimilation efficiency not growth was used in determining N obtained by
				phagotrophy. */

				bm->NutsLost[wc_id][NH_id] += FunctGroupArray[guild].invertProps->uptakeNH;
				bm->NutsLost[wc_id][NO_id] += FunctGroupArray[guild].invertProps->uptakeNO;
				bm->NutsLost[wc_id][Si_id] += FunctGroupArray[guild].invertProps->uptakeSi;
				bm->NutsLost[wc_id][Fe_id] += FunctGroupArray[guild].invertProps->uptakeFe;

				bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRguild_id][wc_id];
				bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLguild_id][wc_id];
				bm->DetritusProd[wc_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].lysis;

				FunctGroupArray[guild].invertProps->chl = DF;

				/* Diagnostic information storage */
				bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -FunctGroupArray[guild].invertProps->uptakeNH;
				bm->DebugInfo[guild][wc_id][DiagnostDL_id] = FunctGroupArray[guild].processProps[cohort].lysis;
                if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)
                    printEatDiagnostics(bm, logfp, guild, processType, 1);
				break;
			case SED:
				FunctGroupArray[guild].processProps[cohort].mortality = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id] * initialBiomass;
				bm->DetritusProd[sed_id][DLdet_id] += FunctGroupArray[guild].processProps[cohort].mortality;
				FunctGroupArray[guild].invertProps->chl = initialBiomass;

				/* Diagnostic information storage */
				bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = FunctGroupArray[guild].processProps[cohort].mortality;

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
	FPTYPE NH, NO, Si, Fe, IRR, PB, DL, DR, DF, O2;
    FPTYPE mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];
	FPTYPE hO_PB;
	FPTYPE potential_PB;

    if((int)(FunctGroupArray[guild].speciesParams[flag_id])){

		tracerArray = getTracerArray(bm, processType);
		 O2 = tracerArray[Oxygen_i];
		 NH = tracerArray[NH3_i];
         NO = tracerArray[NO3_i];
         IRR = tracerArray[Light_i];
         Si = tracerArray[Si_i];
         Fe  = tracerArray[MicroNut_i];
		 DL  = tracerArray[FunctGroupArray[DLguild_id].totNTracers[0]];
		 DR  = tracerArray[FunctGroupArray[DRguild_id].totNTracers[0]];
		 DF  = tracerArray[FunctGroupArray[DFguild_id].totNTracers[0]];
         PB = tracerArray[FunctGroupArray[guild].totNTracers[0]];


        hO_PB = Oxygen(2, O2, FunctGroupArray[guild].invertProps->KO2, 0.0, 0.0);

        potential_PB = FunctGroupArray[guild].processProps[cohort].mum * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
            + XPB_DR * DR + small))), k_PB);
        em->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
        em->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);

        if(flagkdrop)

            potential_PB = FunctGroupArray[guild].processProps[cohort].mum * (em->PB_DL * (1.0 - pow(em->PB_DL/(XPB_DL * DL),3.0))
                + em->PB_DR * (1.0 - pow(em->PB_DR/(XPB_DR * DR),3.0)));
        FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_PB);
		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * em->PB_DL / (PB * FunctGroupArray[PBguild_id].speciesParams[E3_id] + small);
        FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * em->PB_DR / (PB * FunctGroupArray[PBguild_id].speciesParams[E4_id] + small);
        FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_PB) * FunctGroupArray[guild].invertProps->mO) * PB;

		FunctGroupArray[guild].processProps[cohort].prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[PBguild_id].speciesParams[E3_id]) +  FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[PBguild_id].speciesParams[FDMort_id]) * FPB_DR;

        FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[PBguild_id].speciesParams[E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[PBguild_id].speciesParams[E4_id])
            +  FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[PBguild_id].speciesParams[FDMort_id]) * FPB_DON * (1.0 - FPB_DR);

        FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[PBguild_id].speciesParams[E3_id])) * (1.0 - FPB_DR - FPB_DON * (1.0 - FPB_DR))
            + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[PBguild_id].speciesParams[E4_id]) * (1.0 - FPB_DON * (1.0 - FPB_DR))
            +  FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[PBguild_id].speciesParams[FDMort_id] * FPB_DR - FunctGroupArray[PBguild_id].speciesParams[FDMort_id] * FPB_DON * (1.0 - FPB_DR));

        FunctGroupArray[guild].invertProps->nitrif = K_nit * NH * Susp_Sed / (K_conc + small);

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = FunctGroupArray[guild].processProps[cohort].releaseNH - FunctGroupArray[guild].invertProps->nitrif;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = - FunctGroupArray[guild].invertProps->uptakeDL;
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = FunctGroupArray[guild].processProps[cohort].prodnDR - FunctGroupArray[guild].invertProps->uptakeDR;

		em->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth -  FunctGroupArray[guild].processProps[cohort].mortality;

		bm->DebugFluxInfo[PBguild_id][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
		bm->DebugFluxInfo[PBguild_id][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality;

	}
    return TRUE;
}
/****************************************************************************//*
 *  \brief The change equations function for the PelagicBacteria functional group.
 *
 *  Relaces the following code:
 *
 *  em->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]] += - FunctGroupArray[PBguild_id].processProps[0].preyEaten[habitat_type];
 *  bm->DebugFluxInfo[PBguild_id][loss_id] +=  - FunctGroupArray[PBguild_id].processProps[0].preyEaten[habitat_type];
 *

 *  em->diagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]] = FunctGroupArray[PBguild_id].processProps[cohort].growth;
 *  em->diagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]] = FunctGroupArray[PBguild_id].invertProps->uptakeDL +
 *      FunctGroupArray[PBguild_id].invertProps->uptakeDR;
 *
 *****************************************************************************/
int PelagicBactChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	 int hab;

    switch(processType){
        case WC:
            em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];
            bm->DebugFluxInfo[guild][loss_id] +=  - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

            em->diagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]] = FunctGroupArray[PBguild_id].processProps[cohort].growth;
            em->diagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]] = FunctGroupArray[PBguild_id].invertProps->uptakeDL + FunctGroupArray[PBguild_id].invertProps->uptakeDR;
            break;
        case EPIFAUNA:
             bm->DebugFluxInfo[guild][loss_id]  = 0.0;
            for(hab = wc_id; hab <= epi_id; hab++){
                em->tracerFlux[FunctGroupArray[guild].totNTracers[0]] += - FunctGroupArray[guild].processProps[0].preyEaten[hab];
                bm->DebugFluxInfo[guild][loss_id] += FunctGroupArray[guild].processProps[0].preyEaten[hab];
            }
            break;
    }
    return TRUE;

}
/***************************************************************************//*
 *  \brief The process function for the SedimentBacteria functional group.
 *
 *
 *
 *
 *****************************************************************************/
int SedBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	FPTYPE mL_sp;
	FPTYPE hO_BB, BB_DL, BB_DR, potential_BB, DL, DR, O2;
	FPTYPE *tracerArray = getTracerArray(bm, processType);
	FPTYPE biomass;

    if((int)(FunctGroupArray[guild].speciesParams[flag_id])){

		mL_sp = FunctGroupArray[guild].cohortSpeciesParams[cohort][mL_id];
		DL  = tracerArray[FunctGroupArray[DLguild_id].totNTracers[0]];
		DR  = tracerArray[FunctGroupArray[DRguild_id].totNTracers[0]];
		O2 = tracerArray[Oxygen_i];
		biomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];
		tracerArray = getTracerArray(bm, processType);

		hO_BB = Oxygen(1, O2, 0.0, 0.0, FunctGroupArray[guild].invertProps->mD);
		potential_BB = biomass * FunctGroupArray[guild].processProps[cohort].mum
			* pow(max(0.0,(1.0 - biomass / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small))), k_BB);
		BB_DL = biomass * Bact_stim * XBB_DL * DL * hO_BB
			/ (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
		BB_DR = biomass * Bact_stim * XBB_DR * DR * hO_BB
			/ (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
		if(flagkdrop)
			potential_BB = FunctGroupArray[guild].processProps[cohort].mum * (BB_DL * (1.0 - pow(BB_DL/(XBB_DL * DL),3.0))
				+ BB_DR * (1.0 - pow(BB_DR/(XBB_DR * DR),3.0)));

		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_BB);
		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * BB_DL / (biomass * FunctGroupArray[BBguild_id].speciesParams[E3_id]);
		FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * BB_DR / (biomass * FunctGroupArray[BBguild_id].speciesParams[E4_id]);
		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_BB) * FunctGroupArray[guild].invertProps->mO) * biomass;
		FunctGroupArray[guild].processProps[cohort].prodnDR = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E3_id]) + FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[BBguild_id].speciesParams[FDMort_id]) * FBB_DR;
		FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E4_id])
			+ FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[BBguild_id].speciesParams[FDMort_id]) * FBB_DON * (1.0 - FBB_DR);
		FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E3_id])) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR))
			+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E4_id]) * (1.0 - FBB_DON * (1.0 - FBB_DR))
			+ FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[BBguild_id].speciesParams[FDMort_id] * FBB_DR - FunctGroupArray[BBguild_id].speciesParams[FDMort_id] * FBB_DON * (1.0 - FBB_DR));


//		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_BB);
//		FunctGroupArray[guild].invertProps->uptakeDL = FunctGroupArray[guild].processProps[cohort].growth * BB_DL / (biomass * FunctGroupArray[BBguild_id].speciesParams[E3_id]);
//		FunctGroupArray[guild].invertProps->uptakeDR = FunctGroupArray[guild].processProps[cohort].growth * BB_DR / (biomass * FunctGroupArray[BBguild_id].speciesParams[E4_id]);
//		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0 - hO_BB) * FunctGroupArray[guild].invertProps->mO) * biomass;
//		FunctGroupArray[guild].processProps[cohort].prodnDR  = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E3_id]) + FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[BBguild_id].speciesParams[FDMort_id]) * FBB_DR;
//		FunctGroupArray[guild].invertProps->prodnDON = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E3_id]) + FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E4_id])
//			+ FunctGroupArray[guild].processProps[cohort].mortality * FunctGroupArray[BBguild_id].speciesParams[FDMort_id]) * FBB_DON * (1.0 - FBB_DR);
//		FunctGroupArray[guild].processProps[cohort].releaseNH = (FunctGroupArray[guild].invertProps->uptakeDL * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E3_id])) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR))
//			+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0 - FunctGroupArray[BBguild_id].speciesParams[E4_id]) * (1.0 - FBB_DON * (1.0 - FBB_DR))
//			+ FunctGroupArray[guild].processProps[cohort].mortality * (1.0 - FunctGroupArray[BBguild_id].speciesParams[FDMort_id] * FBB_DR - FunctGroupArray[BBguild_id].speciesParams[FDMort_id] * FBB_DON * (1.0 - FBB_DR));

		/* Diagnostic information storage */
		updateDebugInfo(bm, SED, guild);

    }
    return TRUE;
}

/***************************************************************************//*
 *  \brief The change equation function for the SedimentBacteria functional group.
 *
 *
 *
 *
 *****************************************************************************/
int SedBactChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	em->sedFlux[FunctGroupArray[guild].totNTracers[0]] = FunctGroupArray[guild].processProps[cohort].growth - FunctGroupArray[guild].processProps[cohort].mortality - FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

    if( em->sedFlux[FunctGroupArray[guild].totNTracers[0]] > BBthresh)
        em->sedFlux[FunctGroupArray[guild].totNTracers[0]] = em->sedFlux[FunctGroupArray[guild].totNTracers[0]] * BBdamp;

    bm->DebugFluxInfo[guild][gain_id] = FunctGroupArray[guild].processProps[cohort].growth;
    bm->DebugFluxInfo[guild][loss_id] = FunctGroupArray[guild].processProps[cohort].mortality + FunctGroupArray[guild].processProps[cohort].preyEaten[processType];

	em->diagFlux[FunctGroupArray[BBguild_id].prodnTracers[0]] = FunctGroupArray[BBguild_id].processProps[cohort].growth;
    em->diagFlux[FunctGroupArray[BBguild_id].GrazingTracers[0]] = FunctGroupArray[BBguild_id].invertProps->uptakeDL + FunctGroupArray[BBguild_id].invertProps->uptakeDR;

    if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
        fprintf(llogfp, "SedBactChangeEqn outcomes em->sedFlux[FunctGroupArray[guild].totNTracers[0]] = %.10e\n", em->sedFlux[FunctGroupArray[guild].totNTracers[0]]);
    }
    return TRUE;

}

/***************************************************************************//*
 *  \brief The process function for the FilterFeeder (SED_EP_FF or MOB_EP_OTHER)
 * functional groups.
 *
 *
 *
 *
 *****************************************************************************/
int FilterFeederProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort)
{
	int preyID;
	FPTYPE *tracerArray = getTracerArray(bm, processType);
	FPTYPE biomass;
	FPTYPE eatBiomass;
	FPTYPE hO_SP;
	FPTYPE DR = em->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
	FPTYPE area_hab;
	FPTYPE NumSp, x_Sp;
	FPTYPE BD = em->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
	FPTYPE BC = em->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
	FPTYPE Crwd_Effect = 1.0;
	FPTYPE O2 = em->localTracer[Oxygen_i];
	FPTYPE BO = em->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];
	FPTYPE DL = em->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
	FPTYPE DCsed = em->localSed[FunctGroupArray[DCguild_id].totNTracers[0]];
	FPTYPE DLsed = em->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
	FPTYPE DRsed = em->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];
	FPTYPE MBsed = em->localSed[FunctGroupArray[MBguild_id].totNTracers[0]];
	FPTYPE sDLscale = min(1,k_refsDL/(DLsed+small));
	FPTYPE avail_BB = 0.0;
	int	   inv_feed_while_spawn = 1;
    int	   inv_spawn_now = 0;
	FPTYPE   inv_mat_pcnt = 0.0;	// As want all to spawn as included in growth for invertebrate pools
	int sp;
	FPTYPE avail_fishfood = 0.0, grazeFISH;
	FPTYPE E2_sp = FunctGroupArray[guild].speciesParams[E1_id];
	int hab;


	int predcase_sp = (int)(FunctGroupArray[guild].speciesParams[predcase_id]);

	if((int)(FunctGroupArray[guild].speciesParams[flag_id]) && (int)(FunctGroupArray[guild].speciesParams[active_id])
		&& (((guild == BFFguild_id || guild == BFDguild_id || guild == BMDguild_id) && (current_depth <= Bmindepth)) || ((guild == BFSguild_id || guild == BMLguild_id || guild == BMSguild_id) && (current_depth >= Bmaxdepth)))){


		if( predcase_sp == 3 )
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);

		biomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
        eatBiomass = biomass;
		area_hab = getAreaHab(bm, guild, 0);

        if(FunctGroupArray[guild].diagTol < 2){
    		if(!FunctGroupArray[guild].invertProps->flagLim){
    			eatBiomass = max(small, biomass * (1.0 - biomass / (FunctGroupArray[guild].invertProps->max * area_hab + small)));

    		} else {
    			NumSp = biomass - FunctGroupArray[guild].invertProps->low * area_hab;
    			if( NumSp > 0.0 ) {
    				x_Sp = NumSp*MichMent(NumSp, FunctGroupArray[guild].invertProps->sat * area_hab);
    				Crwd_Effect = 1.0 - MichMent(x_Sp, FunctGroupArray[guild].invertProps->thresh * area_hab);
    			} else{
    				Crwd_Effect = 1.0;
    			}
    			eatBiomass = biomass;
    		}
        }

		hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].invertProps->KO2, FunctGroupArray[guild].invertProps->KO2LIM, FunctGroupArray[guild].invertProps->mD);

		Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0,
			PREYinfo, &avail_BB, processType);

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			Avail_Fish(bm, llogfp, guild, 0, FunctGroupArray[guild].processProps[cohort].sn, &avail_fishfood, VERTinfo);
			PREYinfo[availfish_id][processType] = avail_fishfood;

		}

		if(guild == BMLguild_id)
			E2_sp = 0.0;


		/* All other feeding regimes */
		Eat(bm, llogfp, predcase_sp, guild,  0, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C*hO_SP*Crwd_Effect, FunctGroupArray[guild].processProps[cohort].mum,
				FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht, FunctGroupArray[guild].speciesParams[E1_id],
				E2_sp, FunctGroupArray[guild].speciesParams[E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP, inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		if(FunctGroupArray[guild].diagTol == 2 && it_count == 1){
			grazeFISH = GRAZEinfo[availfish_id][processType];
			Partition_grazed_fish(bm, guild, 0, FunctGroupArray[guild].processProps[cohort].sn, avail_fishfood, grazeFISH, VERTinfo, llogfp);
		}

		for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
			sp = groupEatOrder[preyID];

            if(FunctGroupArray[sp].isPrey == TRUE){
               for(hab = wc_id; hab <= epi_id; hab++){
	                FunctGroupArray[sp].processProps[cohort].preyEaten[hab] += GRAZEinfo[sp][hab];
	                if(FunctGroupArray[guild].diagTol == 2 && it_count == 1)
	                    FunctGroupArray[sp].processProps[cohort].preyEatenGlobal[epi_id][hab] += GRAZEinfo[sp][hab];


            	}
            }
        }

     	if(FunctGroupArray[guild].diagTol < 2){
			/** BFS also take up DR, leading to transfer to the bay bed  **/
			if(guild == BFFguild_id || guild == BFDguild_id)
				FunctGroupArray[guild].invertProps->transDR  = DR * FunctGroupArray[guild].processProps[cohort].CLEAR;
			else
				FunctGroupArray[guild].invertProps->transDR  = DR * FunctGroupArray[guild].processProps[cohort].CLEAR * k_trans;
		}
		else{
			FunctGroupArray[guild].invertProps->transDR  = 0.0;
		}

		/**
		Natural mortality.- Benthic filter feeders suffer quadratic mortality:
		Production of detritus, release of NH3 - Benthic feeders produce both NH3 and
		labile detritus. There are different fractions for feeding on labile detritus.
		**/
		Invert_Activities(bm, llogfp, guild, cohort, biomass, FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id], em->PB_DL, em->PB_DR, em->BB_DL, em->BB_DR,
			p_PBben, avail_BB * p_BBben, (1.0 - hO_SP) * FunctGroupArray[guild].invertProps->mO,
			FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
			PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

		updateDetritus(bm, EPIFAUNA, guild, guild, cohort);
		updateDebugInfo(bm, EPIFAUNA, guild);

	} else {
		FunctGroupArray[guild].invertProps->transDR = 0.0;
	}
	if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
       printEatDiagnostics(bm, logfp, guild, processType, 1);
	   fprintf(llogfp, "FilterFeederProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e\n", bm->DetritusProd[sed_id][DLdet_id]);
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
	FPTYPE depth_scalar;
	int flag_sp, active_sp, predcase_sp;
	FPTYPE avail_BB = 0.0, avail_PS = 0.0, avail_DF = 0.0, avail_PL = 0.0;
	FPTYPE biomass, eatBiomass;
	FPTYPE hO_SP;
	FPTYPE BD = em->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
	FPTYPE BC = em->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
	FPTYPE O2 = em->localTracer[Oxygen_i];
	FPTYPE BO = em->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];
	FPTYPE DL = em->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
	FPTYPE DR = em->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
	FPTYPE DCsed = em->localSed[FunctGroupArray[DCguild_id].totNTracers[0]];
	FPTYPE DLsed = em->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
	FPTYPE DRsed = em->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];
	FPTYPE sDLscale = min(1,k_refsDL/(DLsed+small));
	int	   inv_feed_while_spawn = 1;
    int	   inv_spawn_now = 0;
	FPTYPE   inv_mat_pcnt = 0.0;	// As want all to spawn as included in growth for invertebrate pools
	int sp;
	FPTYPE PLsed = em->localSed[FunctGroupArray[PLguild_id].totNTracers[0]];
	FPTYPE PSsed = em->localSed[FunctGroupArray[PSguild_id].totNTracers[0]];
	FPTYPE DFsed = em->localSed[FunctGroupArray[DFguild_id].totNTracers[0]];
	FPTYPE MBsed = em->localSed[FunctGroupArray[MBguild_id].totNTracers[0]];
	int hab;


	flag_sp = (int)(FunctGroupArray[guild].speciesParams[flag_id]);
		biomass = em->localEpi[FunctGroupArray[guild].totNTracers[cohort]];
		active_sp = (int)(FunctGroupArray[guild].speciesParams[active_id]);
		predcase_sp = (int)(FunctGroupArray[guild].speciesParams[predcase_id]);
		if(flag_sp && active_sp){

			if( FunctGroupArray[BGguild_id].invertProps->flagLim )
				eatBiomass = max(small, biomass * (1.0 - biomass / FunctGroupArray[guild].invertProps->max));
			else
				eatBiomass = biomass;

			hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].invertProps->KO2, FunctGroupArray[guild].invertProps->KO2LIM, FunctGroupArray[guild].invertProps->mD);

			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed, FunctGroupArray[guild].invertProps->KDEP, sDLscale, 1.0, 1.0,
				PREYinfo, &avail_BB, processType);

			/* BG can access PS and PL in the sediiment */
			Avail(0, PSsed, FunctGroupArray[guild].invertProps->KDEP, &avail_PS);
			Avail(0, DFsed, FunctGroupArray[guild].invertProps->KDEP, &avail_DF);
			Avail(0, PLsed, FunctGroupArray[guild].invertProps->KDEP, &avail_PL);

			/* Depth correct */
			if(FunctGroupArray[guild].invertProps->KDEP < O2depth){
				depth_scalar = (O2depth - FunctGroupArray[guild].invertProps->KDEP)/(O2depth + small);
				avail_PL = avail_PL * depth_scalar;
				avail_PS = avail_PS * depth_scalar;
				avail_DF = avail_DF * depth_scalar;
			}

			/* Update prey availability */
			PREYinfo[PSguild_id][wc_id] = avail_PS;
			PREYinfo[DFguild_id][wc_id] = avail_DF;
			PREYinfo[PLguild_id][wc_id] = avail_PL;

			if( predcase_sp == 3 )
				quit("Invalid predcase for %s\n", bm->spNAME[guild]);
			else  /* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
			the total population size that benthic deposit feeders can grow to, as they are
			restricted to the oxygenated zone and so have a limited habitat  */
				Eat(bm, llogfp, predcase_sp, guild, 0, eatBiomass, FunctGroupArray[guild].processProps[cohort].SP_C *hO_SP, FunctGroupArray[guild].processProps[cohort].mum,
					FunctGroupArray[guild].speciesParams[KL_id], FunctGroupArray[guild].speciesParams[KU_id], FunctGroupArray[guild].invertProps->vl, FunctGroupArray[guild].invertProps->ht,
					0.0, FunctGroupArray[guild].speciesParams[E1_id],  FunctGroupArray[guild].speciesParams[E3_id], 0.0, FunctGroupArray[guild].invertProps->KDEP,
					inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

			for(preyID = 0; preyID < bm->K_num_tot_sp; preyID++){
				sp = groupEatOrder[preyID];
                if(FunctGroupArray[sp].isPrey == TRUE){
                    for(hab = 0; hab <= epi_id; hab++){
	                  //  if(FunctGroupArray[sp].invert_type != LG_PHY && FunctGroupArray[sp].invert_type != SM_PHY){
                      if(sp != PSguild_id && sp != DFguild_id && sp != PLguild_id){
	                 		FunctGroupArray[sp].processProps[0].preyEaten[hab] += GRAZEinfo[sp][hab];
                     	      FunctGroupArray[sp].processProps[0].preyEatenGlobal[epi_id][hab] += GRAZEinfo[sp][hab];
                         }
                    }
                }
            }

			FunctGroupArray[PSguild_id].invertProps->BGgrazeSed = GRAZEinfo[PSguild_id][wc_id];
			FunctGroupArray[DFguild_id].invertProps->BGgrazeSed = GRAZEinfo[DFguild_id][wc_id];
			FunctGroupArray[PLguild_id].invertProps->BGgrazeSed = GRAZEinfo[PLguild_id][wc_id];


			FunctGroupArray[guild].processProps[cohort].GrazeLive += FunctGroupArray[PSguild_id].invertProps->BGgrazeSed + FunctGroupArray[DFguild_id].invertProps->BGgrazeSed + FunctGroupArray[PLguild_id].invertProps->BGgrazeSed;

			Invert_Activities(bm, llogfp, guild, cohort, biomass, FunctGroupArray[guild].speciesParams[E1_id], FunctGroupArray[guild].speciesParams[E3_id], FunctGroupArray[guild].speciesParams[E4_id], em->PB_DL, em->PB_DR, em->BB_DL, em->BB_DR,
				p_PBben, avail_BB * p_BBben, (1.0 - hO_SP) * FunctGroupArray[guild].invertProps->mO,
				FDL_benth, DL, DR, DLsed * sDLscale, DRsed,
				PREYinfo, GRAZEinfo, FunctGroupArray[guild].invertProps->KDEP);

			updateDetritus(bm, EPIFAUNA, guild, guild, cohort);
			/* Diagnostic information storage */
			updateDebugInfo(bm, EPIFAUNA, guild);
		}
		if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
           printEatDiagnostics(bm, logfp, guild, processType, 1);
	       fprintf(llogfp, "SedEpOtherProcess outcome bm->DetritusProd[sed_id][DLdet_id = %.10e\n", bm->DetritusProd[sed_id][DLdet_id]);
        }
        return TRUE;
}
