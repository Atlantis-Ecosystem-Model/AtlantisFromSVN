/**************************************************************************//**
\file
\brief C file for handling diagnostic printouts 

   File:	atfluxbreakdown.c
   Author:	Beth Fulton
   Created:	8/9/2005
   Purpose:	C file for handling diagnostic printouts 
   Revisions: 8/9/2004 Created flux printout routines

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
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/**************************************************************************//**
 *	\brief Flux checking routines
 *
 *	Routine to check for largest flux 
 *	- FIX need to update this so it really works
 *****************************************************************************/
void MaxFluxCheck(MSEBoxModel *bm, double *NETFLUX, double *sedNETFLUX, double *epiNETFLUX, int callerid, 
				  int *fluxid, int *fluxpool, int ncohorts)
{
	int ans = 0, fluxnum = 0, kij = 0;
	double maxflux = -MAXDOUBLE;


	ans = -1;
	fluxnum = -1;

	switch(callerid){
	case 1:		/* Watercolumn box */
		if(fabs(NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PLguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PSguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DFguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZSguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PBguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		
		if(fabs(NETFLUX[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = NETFLUX[NH3_i];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = NETFLUX[NO3_i];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DLguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DRguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = NETFLUX[DON_i];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZGguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZLguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZMguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[CEPguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]]) > maxflux) {
			ans = FunctGroupArray[CEPguild_id].totNTracers[1];
			maxflux = NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PWNguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]]) > maxflux) {
			ans = FunctGroupArray[PWNguild_id].totNTracers[1];
			maxflux = NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]];
			fluxnum = 1;
		}
		
		for(kij=0; kij<ncohorts; kij++){
			if(fabs((VERTgrow[FPS_id][kij][SN_id] + VERTgrow[FPS_id][kij][RN_id])*VERTinfo[FPS_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FPS_id;
				maxflux = (VERTgrow[FPS_id][kij][SN_id] + VERTgrow[FPS_id][kij][RN_id])*VERTinfo[FPS_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FPS_id][kij] + bm->VERT_PREYeaten[FPS_id][kij])*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FPS_id;
				maxflux = (VERTdead[FPS_id][kij] + bm->VERT_PREYeaten[FPS_id][kij])*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FPL_id][kij][SN_id] + VERTgrow[FPL_id][kij][RN_id])*VERTinfo[FPL_id][kij][DEN_id]) > maxflux){
				ans = -FPL_id;
				maxflux = (VERTgrow[FPL_id][kij][SN_id] + VERTgrow[FPL_id][kij][RN_id])*VERTinfo[FPL_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FPL_id][kij] + bm->VERT_PREYeaten[FPL_id][kij])*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FPL_id;
				maxflux = (VERTdead[FPL_id][kij] + bm->VERT_PREYeaten[FPL_id][kij])*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FPO_id][kij][SN_id] + VERTgrow[FPO_id][kij][RN_id])*VERTinfo[FPO_id][kij][DEN_id]) > maxflux){
				ans = -FPO_id;
				maxflux = (VERTgrow[FPO_id][kij][SN_id] + VERTgrow[FPO_id][kij][RN_id])*VERTinfo[FPO_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FPO_id][kij] + bm->VERT_PREYeaten[FPO_id][kij])*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FPO_id;
				maxflux = (VERTdead[FPO_id][kij] + bm->VERT_PREYeaten[FPO_id][kij])*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVS_id][kij][SN_id] + VERTgrow[FVS_id][kij][RN_id])*VERTinfo[FVS_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVS_id;
				maxflux = (VERTgrow[FVS_id][kij][SN_id] + VERTgrow[FVS_id][kij][RN_id])*VERTinfo[FVS_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVS_id][kij] + bm->VERT_PREYeaten[FVS_id][kij])*(VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id])) > maxflux) {
				ans = -FVS_id;
				maxflux = (VERTdead[FVS_id][kij] + bm->VERT_PREYeaten[FVS_id][kij])*(VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVD_id][kij][SN_id] + VERTgrow[FVD_id][kij][RN_id])*VERTinfo[FVD_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVD_id;
				maxflux = (VERTgrow[FVD_id][kij][SN_id] + VERTgrow[FVD_id][kij][RN_id])*VERTinfo[FVD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVD_id][kij] + bm->VERT_PREYeaten[FVD_id][kij])*(VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVD_id;
				maxflux = (VERTdead[FVD_id][kij] + bm->VERT_PREYeaten[FVD_id][kij])*(VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVV_id][kij][SN_id] + VERTgrow[FVV_id][kij][RN_id])*VERTinfo[FVV_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVV_id;
				maxflux = (VERTgrow[FVV_id][kij][SN_id] + VERTgrow[FVV_id][kij][RN_id])*VERTinfo[FVV_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVV_id][kij] + bm->VERT_PREYeaten[FVV_id][kij])*(VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVV_id;
				maxflux = (VERTdead[FVV_id][kij] + bm->VERT_PREYeaten[FVV_id][kij])*(VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVT_id][kij][SN_id] + VERTgrow[FVT_id][kij][RN_id])*VERTinfo[FVT_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVT_id;
				maxflux = (VERTgrow[FVT_id][kij][SN_id] + VERTgrow[FVT_id][kij][RN_id])*VERTinfo[FVT_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVT_id][kij] + bm->VERT_PREYeaten[FVT_id][kij])*(VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVT_id;
				maxflux = (VERTdead[FVT_id][kij] + bm->VERT_PREYeaten[FVT_id][kij])*(VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVO_id][kij][SN_id] + VERTgrow[FVO_id][kij][RN_id])*VERTinfo[FVO_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVO_id;
				maxflux = (VERTgrow[FVO_id][kij][SN_id] + VERTgrow[FVO_id][kij][RN_id])*VERTinfo[FVO_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVO_id][kij] + bm->VERT_PREYeaten[FVO_id][kij])*(VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVO_id;
				maxflux = (VERTdead[FVO_id][kij] + bm->VERT_PREYeaten[FVO_id][kij])*(VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVB_id][kij][SN_id] + VERTgrow[FVB_id][kij][RN_id])*VERTinfo[FVB_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVB_id;
				maxflux = (VERTgrow[FVB_id][kij][SN_id] + VERTgrow[FVB_id][kij][RN_id])*VERTinfo[FVB_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVB_id][kij] + bm->VERT_PREYeaten[FVB_id][kij])*(VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVB_id;
				maxflux = (VERTdead[FVB_id][kij] + bm->VERT_PREYeaten[FVB_id][kij])*(VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FMM_id][kij][SN_id] + VERTgrow[FMM_id][kij][RN_id])*VERTinfo[FMM_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FMM_id;
				maxflux = (VERTgrow[FMM_id][kij][SN_id] + VERTgrow[FMM_id][kij][RN_id])*VERTinfo[FMM_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FMM_id][kij] + bm->VERT_PREYeaten[FMM_id][kij])*(VERTinfo[FMM_id][kij][SN_id] + VERTinfo[FMM_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FMM_id;
				maxflux = (VERTdead[FMM_id][kij] + bm->VERT_PREYeaten[FMM_id][kij])*(VERTinfo[FMM_id][kij][SN_id] + VERTinfo[FMM_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FMN_id][kij][SN_id] + VERTgrow[FMN_id][kij][RN_id])*VERTinfo[FMN_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FMN_id;
				maxflux = (VERTgrow[FMN_id][kij][SN_id] + VERTgrow[FMN_id][kij][RN_id])*VERTinfo[FMN_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FMN_id][kij] + bm->VERT_PREYeaten[FMN_id][kij])*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FMN_id;
				maxflux = (VERTdead[FMN_id][kij] + bm->VERT_PREYeaten[FMN_id][kij])*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FBP_id][kij][SN_id] + VERTgrow[FBP_id][kij][RN_id])*VERTinfo[FBP_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FBP_id;
				maxflux = (VERTgrow[FBP_id][kij][SN_id] + VERTgrow[FBP_id][kij][RN_id])*VERTinfo[FBP_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FBP_id][kij] + bm->VERT_PREYeaten[FBP_id][kij])*(VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FBP_id;
				maxflux = (VERTdead[FBP_id][kij] + bm->VERT_PREYeaten[FBP_id][kij])*(VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SHP_id][kij][SN_id] + VERTgrow[SHP_id][kij][RN_id])*VERTinfo[SHP_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -SHP_id;
				maxflux = (VERTgrow[SHP_id][kij][SN_id] + VERTgrow[SHP_id][kij][RN_id])*VERTinfo[SHP_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SHP_id][kij] + bm->VERT_PREYeaten[SHP_id][kij])*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHP_id;
				maxflux = (VERTdead[SHP_id][kij] + bm->VERT_PREYeaten[SHP_id][kij])*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SB_id][kij][SN_id] + VERTgrow[SB_id][kij][RN_id])*VERTinfo[SB_id][kij][DEN_id]  / bm->cell_vol) > maxflux){
				ans = -SB_id;
				maxflux = (VERTgrow[SB_id][kij][SN_id] + VERTgrow[SB_id][kij][RN_id])*VERTinfo[SB_id][kij][DEN_id]  / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SB_id][kij] + bm->VERT_PREYeaten[SB_id][kij])*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SB_id;
				maxflux = (VERTdead[SB_id][kij] + bm->VERT_PREYeaten[SB_id][kij])*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SP_id][kij][SN_id] + VERTgrow[SP_id][kij][RN_id])*VERTinfo[SP_id][kij][DEN_id]  / bm->cell_vol) > maxflux){
				ans = -SP_id;
				maxflux = (VERTgrow[SP_id][kij][SN_id] + VERTgrow[SP_id][kij][RN_id])*VERTinfo[SP_id][kij][DEN_id]  / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SP_id][kij] + bm->VERT_PREYeaten[SP_id][kij])*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SP_id;
				maxflux = (VERTdead[SP_id][kij] + bm->VERT_PREYeaten[SP_id][kij])*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[PIN_id][kij][SN_id] + VERTgrow[PIN_id][kij][RN_id])*VERTinfo[PIN_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -PIN_id;
				maxflux = (VERTgrow[PIN_id][kij][SN_id] + VERTgrow[PIN_id][kij][RN_id])*VERTinfo[PIN_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij])*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -PIN_id;
				maxflux = (VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij])*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[WHB_id][kij][SN_id] + VERTgrow[WHB_id][kij][RN_id])*VERTinfo[WHB_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -WHB_id;
				maxflux = (VERTgrow[WHB_id][kij][SN_id] + VERTgrow[WHB_id][kij][RN_id])*VERTinfo[WHB_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[WHB_id][kij] + bm->VERT_PREYeaten[WHB_id][kij])*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WHB_id;
				maxflux = (VERTdead[WHB_id][kij] + bm->VERT_PREYeaten[WHB_id][kij])*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[WHT_id][kij][SN_id] + VERTgrow[WHT_id][kij][RN_id])*VERTinfo[WHT_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -WHT_id;
				maxflux = (VERTgrow[WHT_id][kij][SN_id] + VERTgrow[WHT_id][kij][RN_id])*VERTinfo[WHT_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[WHT_id][kij] + bm->VERT_PREYeaten[WHT_id][kij])*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WHT_id;
				maxflux = (VERTdead[WHT_id][kij] + bm->VERT_PREYeaten[WHT_id][kij])*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[WHS_id][kij][SN_id] + VERTgrow[WHS_id][kij][RN_id])*VERTinfo[WHS_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -WHS_id;
				maxflux = (VERTgrow[WHS_id][kij][SN_id] + VERTgrow[WHS_id][kij][RN_id])*VERTinfo[WHS_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[WHS_id][kij] + bm->VERT_PREYeaten[WHS_id][kij])*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WHS_id;
				maxflux = (VERTdead[WHS_id][kij] + bm->VERT_PREYeaten[WHS_id][kij])*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs(bm->VERT_PREYeaten[FDD_id][kij]*(VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDD_id;
				maxflux = bm->VERT_PREYeaten[FDD_id][kij]*(VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FDS_id][kij]*(VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDS_id;
				maxflux = bm->VERT_PREYeaten[FDS_id][kij]*(VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FDB_id][kij]*(VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDB_id;
				maxflux = bm->VERT_PREYeaten[FDB_id][kij]*(VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FDC_id][kij]*(VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDC_id;
				maxflux = bm->VERT_PREYeaten[FDC_id][kij]*(VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FDO_id][kij]*(VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDO_id;
				maxflux = bm->VERT_PREYeaten[FDO_id][kij]*(VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FDE_id][kij]*(VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDE_id;
				maxflux = bm->VERT_PREYeaten[FDE_id][kij]*(VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FDF_id][kij]*(VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDF_id;
				maxflux = bm->VERT_PREYeaten[FDF_id][kij]*(VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SHB_id][kij]*(VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHB_id;
				maxflux = bm->VERT_PREYeaten[SHB_id][kij]*(VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id])  / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SHD_id][kij]*(VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHD_id;
				maxflux = bm->VERT_PREYeaten[SHD_id][kij]*(VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SHC_id][kij]*(VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHC_id;
				maxflux = bm->VERT_PREYeaten[SHC_id][kij]*(VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SHR_id][kij]*(VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHR_id;
				maxflux = bm->VERT_PREYeaten[SHR_id][kij]*(VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SSK_id][kij]*(VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SSK_id;
				maxflux = bm->VERT_PREYeaten[SSK_id][kij]*(VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[REP_id][kij]*(VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -REP_id;
				maxflux = bm->VERT_PREYeaten[REP_id][kij]*(VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[WDG_id][kij]*(VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WDG_id;
				maxflux = bm->VERT_PREYeaten[WDG_id][kij]*(VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
		}
		break;
	case 2:		/* Sediment box */
		if(fabs(sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PLguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PSguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DFguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZSguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PBguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BBguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BOguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = sedNETFLUX[NH3_i];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = sedNETFLUX[NO3_i];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DLguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DRguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = sedNETFLUX[DON_i];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZGguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZLguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZMguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BDguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BCguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[Denitrification_i]) > maxflux) {
			ans = Denitrification_i;
			maxflux = sedNETFLUX[Denitrification_i];
			fluxnum = 2;
		}
		break;
	case 3:		/* Epibenthic box */
		if(fabs(NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PLguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PSguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DFguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZSguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PBguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BBguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BOguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = NETFLUX[NH3_i];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = NETFLUX[NO3_i];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DLguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DRguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = NETFLUX[DON_i];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZGguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZLguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZMguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BDguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BCguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[CEPguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]]) > maxflux) {
			ans = FunctGroupArray[CEPguild_id].totNTracers[1];
			maxflux = NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PWNguild_id].totNTracers[0];
			maxflux = NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]];
			fluxnum = 1;
		}
		if(fabs(NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]]) > maxflux) {
			ans = FunctGroupArray[PWNguild_id].totNTracers[1];
			maxflux = NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]];
			fluxnum = 1;
		}
		
		for(kij=0; kij<ncohorts; kij++){
			if(fabs((VERTgrow[FVD_id][kij][SN_id] + VERTgrow[FVD_id][kij][RN_id])*VERTinfo[FVD_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVD_id;
				maxflux = (VERTgrow[FVD_id][kij][SN_id] + VERTgrow[FVD_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVD_id][kij] + bm->VERT_PREYeaten[FVD_id][kij]) * (VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVD_id;
				maxflux = (VERTdead[FVD_id][kij] + bm->VERT_PREYeaten[FVD_id][kij]) * (VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVV_id][kij][SN_id] + VERTgrow[FVV_id][kij][RN_id])*VERTinfo[FVV_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVV_id;
				maxflux = (VERTgrow[FVV_id][kij][SN_id] + VERTgrow[FVV_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVV_id][kij] + bm->VERT_PREYeaten[FVV_id][kij]) * (VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVV_id;
				maxflux = (VERTdead[FVV_id][kij] + bm->VERT_PREYeaten[FVV_id][kij]) * (VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVS_id][kij][SN_id] + VERTgrow[FVS_id][kij][RN_id])*VERTinfo[FVS_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVS_id;
				maxflux = (VERTgrow[FVS_id][kij][SN_id] + VERTgrow[FVS_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVS_id][kij] + bm->VERT_PREYeaten[FVS_id][kij]) * (VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVS_id;
				maxflux = (VERTdead[FVS_id][kij] + bm->VERT_PREYeaten[FVS_id][kij]) * (VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVT_id][kij][SN_id] + VERTgrow[FVT_id][kij][RN_id])*VERTinfo[FVT_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVT_id;
				maxflux = (VERTgrow[FVT_id][kij][SN_id] + VERTgrow[FVT_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVT_id][kij] + bm->VERT_PREYeaten[FVT_id][kij]) * (VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVT_id;
				maxflux = (VERTdead[FVT_id][kij] + bm->VERT_PREYeaten[FVT_id][kij]) * (VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVO_id][kij][SN_id] + VERTgrow[FVO_id][kij][RN_id])*VERTinfo[FVO_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVO_id;
				maxflux = (VERTgrow[FVO_id][kij][SN_id] + VERTgrow[FVO_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVO_id][kij] + bm->VERT_PREYeaten[FVO_id][kij]) * (VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVO_id;
				maxflux = (VERTdead[FVO_id][kij] + bm->VERT_PREYeaten[FVO_id][kij]) * (VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FVB_id][kij][SN_id] + VERTgrow[FVB_id][kij][RN_id])*VERTinfo[FVB_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FVB_id;
				maxflux = (VERTgrow[FVB_id][kij][SN_id] + VERTgrow[FVB_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FVB_id][kij] + bm->VERT_PREYeaten[FVB_id][kij]) * (VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FVB_id;
				maxflux = (VERTdead[FVB_id][kij] + bm->VERT_PREYeaten[FVB_id][kij]) * (VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FMM_id][kij][SN_id] + VERTgrow[FMM_id][kij][RN_id])*VERTinfo[FMM_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FMM_id;
				maxflux = (VERTgrow[FMM_id][kij][SN_id] + VERTgrow[FMM_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FMM_id][kij] + bm->VERT_PREYeaten[FMM_id][kij]) * (VERTinfo[FMM_id][kij][SN_id] + VERTinfo[FMM_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FMM_id;
				maxflux = (VERTdead[FMM_id][kij] + bm->VERT_PREYeaten[FMM_id][kij]) * (VERTinfo[FMM_id][kij][SN_id] + VERTinfo[FMM_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FBP_id][kij][SN_id] + VERTgrow[FBP_id][kij][RN_id])*VERTinfo[FBP_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FBP_id;
				maxflux = (VERTgrow[FBP_id][kij][SN_id] + VERTgrow[FBP_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FBP_id][kij] + bm->VERT_PREYeaten[FBP_id][kij]) * (VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FBP_id;
				maxflux = (VERTdead[FBP_id][kij] + bm->VERT_PREYeaten[FBP_id][kij]) * (VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDD_id][kij][SN_id] + VERTgrow[FDD_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDD_id;
				maxflux = (VERTgrow[FDD_id][kij][SN_id] + VERTgrow[FDD_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDD_id][kij] + bm->VERT_PREYeaten[FDD_id][kij]) * (VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDD_id;
				maxflux = (VERTdead[FDD_id][kij] + bm->VERT_PREYeaten[FDD_id][kij]) * (VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDS_id][kij][SN_id] + VERTgrow[FDS_id][kij][RN_id])*VERTinfo[FDS_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDS_id;
				maxflux = (VERTgrow[FDS_id][kij][SN_id] + VERTgrow[FDS_id][kij][RN_id])*VERTinfo[FDS_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDS_id][kij] + bm->VERT_PREYeaten[FDS_id][kij]) * (VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDS_id;
				maxflux = (VERTdead[FDS_id][kij] + bm->VERT_PREYeaten[FDS_id][kij]) * (VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDB_id][kij][SN_id] + VERTgrow[FDB_id][kij][RN_id])*VERTinfo[FDB_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDB_id;
				maxflux = (VERTgrow[FDB_id][kij][SN_id] + VERTgrow[FDB_id][kij][RN_id])*VERTinfo[FDB_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDB_id][kij] + bm->VERT_PREYeaten[FDB_id][kij]) * (VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDB_id;
				maxflux = (VERTdead[FDB_id][kij] + bm->VERT_PREYeaten[FDB_id][kij]) * (VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDC_id][kij][SN_id] + VERTgrow[FDC_id][kij][RN_id])*VERTinfo[FDC_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDC_id;
				maxflux = (VERTgrow[FDC_id][kij][SN_id] + VERTgrow[FDC_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDC_id][kij] + bm->VERT_PREYeaten[FDC_id][kij]) * (VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDC_id;
				maxflux = (VERTdead[FDC_id][kij] + bm->VERT_PREYeaten[FDC_id][kij]) * (VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDO_id][kij][SN_id] + VERTgrow[FDO_id][kij][RN_id])*VERTinfo[FDO_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDO_id;
				maxflux = (VERTgrow[FDO_id][kij][SN_id] + VERTgrow[FDO_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDO_id][kij] + bm->VERT_PREYeaten[FDO_id][kij]) * (VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDO_id;
				maxflux = (VERTdead[FDO_id][kij] + bm->VERT_PREYeaten[FDO_id][kij]) * (VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDE_id][kij][SN_id] + VERTgrow[FDE_id][kij][RN_id])*VERTinfo[FDE_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDE_id;
				maxflux = (VERTgrow[FDE_id][kij][SN_id] + VERTgrow[FDE_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDE_id][kij] + bm->VERT_PREYeaten[FDE_id][kij]) * (VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDE_id;
				maxflux = (VERTdead[FDE_id][kij] + bm->VERT_PREYeaten[FDE_id][kij]) * (VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDF_id][kij][SN_id] + VERTgrow[FDF_id][kij][RN_id])*VERTinfo[FDF_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDF_id;
				maxflux = (VERTgrow[FDF_id][kij][SN_id] + VERTgrow[FDF_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDF_id][kij] + bm->VERT_PREYeaten[FDF_id][kij]) * (VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDF_id;
				maxflux = (VERTdead[FDF_id][kij] + bm->VERT_PREYeaten[FDF_id][kij]) * (VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDP_id][kij][SN_id] + VERTgrow[FDP_id][kij][RN_id])*VERTinfo[FDP_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDP_id;
				maxflux = (VERTgrow[FDP_id][kij][SN_id] + VERTgrow[FDP_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDP_id][kij] + bm->VERT_PREYeaten[FDP_id][kij]) * (VERTinfo[FDP_id][kij][SN_id] + VERTinfo[FDP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDP_id;
				maxflux = (VERTdead[FDP_id][kij] + bm->VERT_PREYeaten[FDP_id][kij]) * (VERTinfo[FDP_id][kij][SN_id] + VERTinfo[FDP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[FDM_id][kij][SN_id] + VERTgrow[FDM_id][kij][RN_id])*VERTinfo[FDM_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -FDM_id;
				maxflux = (VERTgrow[FDM_id][kij][SN_id] + VERTgrow[FDM_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[FDM_id][kij] + bm->VERT_PREYeaten[FDM_id][kij]) * (VERTinfo[FDM_id][kij][SN_id] + VERTinfo[FDM_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FDM_id;
				maxflux = (VERTdead[FDM_id][kij] + bm->VERT_PREYeaten[FDM_id][kij]) * (VERTinfo[FDM_id][kij][SN_id] + VERTinfo[FDM_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SHB_id][kij][SN_id] + VERTgrow[SHB_id][kij][RN_id])*VERTinfo[SHB_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -SHB_id;
				maxflux = (VERTgrow[SHB_id][kij][SN_id] + VERTgrow[SHB_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SHB_id][kij] + bm->VERT_PREYeaten[SHB_id][kij]) * (VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHB_id;
				maxflux = (VERTdead[SHB_id][kij] + bm->VERT_PREYeaten[SHB_id][kij]) * (VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SHD_id][kij][SN_id] + VERTgrow[SHD_id][kij][RN_id])*VERTinfo[SHD_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -SHD_id;
				maxflux = (VERTgrow[SHD_id][kij][SN_id] + VERTgrow[SHD_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SHD_id][kij] + bm->VERT_PREYeaten[SHD_id][kij]) * (VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHD_id;
				maxflux = (VERTdead[SHD_id][kij] + bm->VERT_PREYeaten[SHD_id][kij]) * (VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SHC_id][kij][SN_id] + VERTgrow[SHC_id][kij][RN_id])*VERTinfo[SHC_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -SHC_id;
				maxflux = (VERTgrow[SHC_id][kij][SN_id] + VERTgrow[SHC_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SHC_id][kij] + bm->VERT_PREYeaten[SHC_id][kij]) * (VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHC_id;
				maxflux = (VERTdead[SHC_id][kij] + bm->VERT_PREYeaten[SHC_id][kij]) * (VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SHR_id][kij][SN_id] + VERTgrow[SHR_id][kij][RN_id])*VERTinfo[SHR_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -SHR_id;
				maxflux = (VERTgrow[SHR_id][kij][SN_id] + VERTgrow[SHR_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SHR_id][kij] + bm->VERT_PREYeaten[SHR_id][kij]) * (VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHR_id;
				maxflux = (VERTdead[SHR_id][kij] + bm->VERT_PREYeaten[SHR_id][kij]) * (VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[SSK_id][kij][SN_id] + VERTgrow[SSK_id][kij][RN_id])*VERTinfo[SSK_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -SSK_id;
				maxflux = (VERTgrow[SSK_id][kij][SN_id] + VERTgrow[SSK_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[SSK_id][kij] + bm->VERT_PREYeaten[SSK_id][kij]) * (VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SSK_id;
				maxflux = (VERTdead[SSK_id][kij] + bm->VERT_PREYeaten[SSK_id][kij]) * (VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[REP_id][kij][SN_id] + VERTgrow[REP_id][kij][RN_id])*VERTinfo[REP_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -REP_id;
				maxflux = (VERTgrow[REP_id][kij][SN_id] + VERTgrow[REP_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[REP_id][kij] + bm->VERT_PREYeaten[REP_id][kij]) * (VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -REP_id;
				maxflux = (VERTdead[REP_id][kij] + bm->VERT_PREYeaten[REP_id][kij]) * (VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[PIN_id][kij][SN_id] + VERTgrow[PIN_id][kij][RN_id])*VERTinfo[PIN_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -PIN_id;
				maxflux = (VERTgrow[PIN_id][kij][SN_id] + VERTgrow[PIN_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij]) * (VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -PIN_id;
				maxflux = (VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij]) * (VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs((VERTgrow[WDG_id][kij][SN_id] + VERTgrow[WDG_id][kij][RN_id])*VERTinfo[WDG_id][kij][DEN_id] / bm->cell_vol) > maxflux){
				ans = -WDG_id;
				maxflux = (VERTgrow[WDG_id][kij][SN_id] + VERTgrow[WDG_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol;
				fluxnum = 4;
			}
			if(fabs((VERTdead[WDG_id][kij] + bm->VERT_PREYeaten[WDG_id][kij]) * (VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WDG_id;
				maxflux = (VERTdead[WDG_id][kij] + bm->VERT_PREYeaten[WDG_id][kij]) * (VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 5;
			}
			if(fabs(bm->VERT_PREYeaten[FPS_id][kij]*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FPS_id;
				maxflux = bm->VERT_PREYeaten[FPS_id][kij]*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FPL_id][kij]*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FPL_id;
				maxflux = bm->VERT_PREYeaten[FPL_id][kij]*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FPO_id][kij]*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FPO_id;
				maxflux = bm->VERT_PREYeaten[FPO_id][kij]*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[FMN_id][kij]*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -FMN_id;
				maxflux = bm->VERT_PREYeaten[FMN_id][kij]*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id])  / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SHP_id][kij]*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SHP_id;
				maxflux = bm->VERT_PREYeaten[SHP_id][kij]*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SB_id][kij]*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SB_id;
				maxflux = bm->VERT_PREYeaten[SB_id][kij]*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[SP_id][kij]*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -SP_id;
				maxflux = bm->VERT_PREYeaten[SP_id][kij]*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[WHB_id][kij]*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WHB_id;
				maxflux = bm->VERT_PREYeaten[WHB_id][kij]*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[WHT_id][kij]*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WHT_id;
				maxflux = bm->VERT_PREYeaten[WHT_id][kij]*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
			if(fabs(bm->VERT_PREYeaten[WHS_id][kij]*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol) > maxflux) {
				ans = -WHS_id;
				maxflux = bm->VERT_PREYeaten[WHS_id][kij]*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol;
				fluxnum = 6;
			}
		}

		if(fabs(sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PLguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PSguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DFguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZSguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[PBguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BBguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BOguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = sedNETFLUX[NH3_i];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = sedNETFLUX[NO3_i];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DLguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[DRguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = sedNETFLUX[DON_i];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZGguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZLguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[ZMguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BDguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		if(fabs(sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]) > maxflux) {
			ans = FunctGroupArray[BCguild_id].totNTracers[0];
			maxflux = sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]];
			fluxnum = 2;
		}
		
         
         
//		if(fabs(epiNETFLUX[Seagrass_N_i]) > maxflux) {
//			ans = Seagrass_N_i;
//			maxflux = epiNETFLUX[Seagrass_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Macroalgae_N_i]) > maxflux) {
//			ans = Macroalgae_N_i;
//			maxflux = epiNETFLUX[Macroalgae_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Macrobenth_Shallow_N_i]) > maxflux) {
//			ans = Macrobenth_Shallow_N_i;
//			maxflux = epiNETFLUX[Macrobenth_Shallow_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Megazoobenthos_N_i]) > maxflux) {
//			ans = Megazoobenthos_N_i;
//			maxflux = epiNETFLUX[Megazoobenthos_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Macrobenth_Deep_N_i]) > maxflux) {
//			ans = Macrobenth_Deep_N_i;
//			maxflux = epiNETFLUX[Macrobenth_Deep_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Benthic_grazer_N_i]) > maxflux) {
//			ans = Benthic_grazer_N_i;
//			maxflux = epiNETFLUX[Benthic_grazer_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Filter_Shallow_N_i]) > maxflux) {
//			ans = Filter_Shallow_N_i;
//			maxflux = epiNETFLUX[Filter_Shallow_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Filter_Deep_N_i]) > maxflux) {
//			ans = Filter_Deep_N_i;
//			maxflux = epiNETFLUX[Filter_Deep_N_i];
//			fluxnum = 3;
//		}
//		if(fabs(epiNETFLUX[Filter_Other_N_i]) > maxflux) {
//			ans = Filter_Other_N_i;
//			maxflux = epiNETFLUX[Filter_Other_N_i];
//			fluxnum = 3;
//		}
//        
            if(fabs(epiNETFLUX[FunctGroupArray[SGguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[SGguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[SGguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[MAguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[MAguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[MAguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BMSguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BMSguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BMSguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BMLguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BMLguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BMLguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BMDguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BMDguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BMDguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BGguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BGguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BGguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BFSguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BFSguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BFSguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BFDguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BFDguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BFDguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        if(fabs(epiNETFLUX[FunctGroupArray[BFFguild_id].totNTracers[0]]) > maxflux) {
            ans = FunctGroupArray[BFFguild_id].totNTracers[0];
            maxflux = epiNETFLUX[FunctGroupArray[BFFguild_id].totNTracers[0]];
            fluxnum = 3;
        }
        
		break;
	default:
		quit("No such callerid defined for MaxFluxCheck - how did it get here?\n");
		break;

	}

	*fluxid = ans;
	*fluxpool = fluxnum;

	return;


}

/**************************************************************************//**
 *	\brief Diagnostic outputs 
 *	- gives breakdown of what terms make up the NH, DL and DR fluxes
 *
 *****************************************************************************/
void Call_Diagnostics(MSEBoxModel *bm, int level_id, FILE *llogfp, int qnancall)
{
	int i = 0;
	char *loc1 = "wc";
	char *loc2 = "sed";
	char *loc3 = "epi";
	char *location;

	if(level_id == wc_id) 
		location = loc1;
	else if(level_id == sed_id)
		location = loc2;
	else
		location = loc3;

	if(bm->checkNH || qnancall){
		/* Output NH */
		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %swcFluxNH: %e (it_count %d)\n", 
			bm->dayt, bm->current_box, bm->current_layer, location, bm->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostNH_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_wcFluxNH: %e\n", 
				location, bm->spNAME[i], bm->DebugInfo[i][level_id][DiagnostNH_id]);
		}
		fprintf(llogfp,"%sRemin_wcFluxNH: %e\n", location, bm->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostNH_id]);

		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %ssedFluxNH: %e (it_count %d)\n", 
			bm->dayt, bm->current_box, bm->current_layer, location, bm->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostNHsed_id], it_count);		
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_sedFluxNH: %e\n", 
				location, bm->spNAME[i], bm->DebugInfo[i][level_id][DiagnostNHsed_id]);
		}
		fprintf(llogfp,"%sRemin_sedFluxNH: %e\n", location, bm->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostNH_id]);

	}

	if(bm->checkDL || qnancall){
		/* Output DL */
		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %swcFluxDL: %e (it_count %d)\n", 
			bm->dayt, bm->current_box, bm->current_layer, location, bm->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDL_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_wcFluxDL: %e\n", 
				location, bm->spNAME[i], bm->DebugInfo[i][level_id][DiagnostDL_id]);
		}
		fprintf(llogfp,"%sRemin_wcFluxDL: %e\n", location, bm->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDL_id]);

		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %ssedFluxDL: %e (it_count %d)\n", 
			bm->dayt, bm->current_box, bm->current_layer, location, bm->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDLsed_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_sedFluxDL: %e\n", 
				location, bm->spNAME[i], bm->DebugInfo[i][level_id][DiagnostDLsed_id]);
		}
		fprintf(llogfp,"%sRemin_sedFluxDL: %e\n", location, bm->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDLsed_id]);

	}

	if(bm->checkDR || qnancall){
		/* Output DR */
		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %swcFluxDR: %e (it_count %d)\n", 
			bm->dayt, bm->current_box, bm->current_layer, location, bm->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDR_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_wcFluxDR: %e\n", 
				location, bm->spNAME[i], bm->DebugInfo[i][level_id][DiagnostDR_id]);
		}
		fprintf(llogfp,"%sRemin_wcFluxDR: %e\n", location, bm->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDR_id]);

		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %ssedFluxDR: %e (it_count %d)\n", 
			bm->dayt, bm->current_box, bm->current_layer, location, bm->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDRsed_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_sedFluxDR: %e\n", 
				location, bm->spNAME[i], bm->DebugInfo[i][level_id][DiagnostDRsed_id]);
		}
		fprintf(llogfp,"%sRemin_sedFluxDR: %e\n", location, bm->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDRsed_id]);
	}

	return;
}

/**************************************************************************//**
 * \brief Routine to print out fluxes to log file
 *
 *****************************************************************************/
void PrintFlux(MSEBoxModel *bm, int level_id, double *NETFLUX, double *sedNETFLUX, 
			   double *epiNETFLUX, int qnancheck_id, double wcFlux, double wcFlux1, 
			   double wcFlux2, double wcFlux3, double wcFlux4, double smFlux, double epiFlux, 
			   double TotFlux, double FishingFlux, FILE *llogfp)
{
	int kij = 0;

	switch(level_id){
	case wc_id:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"Diatom N flux: %e\n", NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pico-phytoplankton N flux: %e\n", NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N flux: %e\n", NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphytobenthos N flux: %e\n", NETFLUX[FunctGroupArray[MBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic Bacteria N flux: %e\n", NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N flux: %e\n", NETFLUX[NH3_i]);
		fprintf(llogfp,"Nitrate N flux: %e\n", NETFLUX[NO3_i]);
		fprintf(llogfp,"Labile detritus N flux: %e\n", NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N flux: %e\n", NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N flux: %e\n", NETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON flux: %e\n", NETFLUX[DON_i]);
		
		fprintf(llogfp,"Cephalopod juv flux: %e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]]);
		fprintf(llogfp,"Cephalopod adult flux: %e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]]);
		fprintf(llogfp,"Prawn juv flux: %e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]]);
		fprintf(llogfp,"Prawn adult flux: %e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]]);
		fprintf(llogfp,"Gelatinous zooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		for(kij=0; kij<bm->K_num_cohorts; kij++){
			fprintf(llogfp,"Small planktivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FPS_id][kij][SN_id] + VERTgrow[FPS_id][kij][RN_id])*VERTinfo[FPS_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Large planktivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FPL_id][kij][SN_id] + VERTgrow[FPL_id][kij][RN_id])*VERTinfo[FPL_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other planktivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FPO_id][kij][SN_id] + VERTgrow[FPO_id][kij][RN_id])*VERTinfo[FPO_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Shallow piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVS_id][kij][SN_id] + VERTgrow[FVS_id][kij][RN_id])*VERTinfo[FVS_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Deep piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVD_id][kij][SN_id] + VERTgrow[FVD_id][kij][RN_id])*VERTinfo[FVD_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Vulnerable piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVV_id][kij][SN_id] + VERTgrow[FVV_id][kij][RN_id])*VERTinfo[FVV_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Large piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVT_id][kij][SN_id] + VERTgrow[FVT_id][kij][RN_id])*VERTinfo[FVT_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVB_id][kij][SN_id] + VERTgrow[FVB_id][kij][RN_id])*VERTinfo[FVB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other tuna growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVO_id][kij][SN_id] + VERTgrow[FVO_id][kij][RN_id])*VERTinfo[FVO_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Benthopelagic fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FBP_id][kij][SN_id] + VERTgrow[FBP_id][kij][RN_id])*VERTinfo[FBP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Migratory mesopelagics growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FMM_id][kij][SN_id] + VERTgrow[FMM_id][kij][RN_id])*VERTinfo[FMM_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Non-migratory mesopelagics growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FMN_id][kij][SN_id] + VERTgrow[FMN_id][kij][RN_id])*VERTinfo[FMN_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDD_id][kij][SN_id] + VERTgrow[FDD_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Shallow demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDS_id][kij][SN_id] + VERTgrow[FDS_id][kij][RN_id])*VERTinfo[FDS_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other shallow demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDB_id][kij][SN_id] + VERTgrow[FDB_id][kij][RN_id])*VERTinfo[FDB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDC_id][kij][SN_id] + VERTgrow[FDC_id][kij][RN_id])*VERTinfo[FDC_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Longlived deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDO_id][kij][SN_id] + VERTgrow[FDO_id][kij][RN_id])*VERTinfo[FDO_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Herbivorous/estuarine demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDE_id][kij][SN_id] + VERTgrow[FDE_id][kij][RN_id])*VERTinfo[FDE_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Flat deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDF_id][kij][SN_id] + VERTgrow[FDF_id][kij][RN_id])*VERTinfo[FDF_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Protected demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDP_id][kij][SN_id] + VERTgrow[FDP_id][kij][RN_id])*VERTinfo[FDP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Miscellaneous demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDM_id][kij][SN_id] + VERTgrow[FDM_id][kij][RN_id])*VERTinfo[FDM_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other demersal shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHB_id][kij][SN_id] + VERTgrow[SHB_id][kij][RN_id])*VERTinfo[SHB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Demersal shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHD_id][kij][SN_id] + VERTgrow[SHD_id][kij][RN_id])*VERTinfo[SHD_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Dogfish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHC_id][kij][SN_id] + VERTgrow[SHC_id][kij][RN_id])*VERTinfo[SHC_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Pelagic shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHP_id][kij][SN_id] + VERTgrow[SHP_id][kij][RN_id])*VERTinfo[SHP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Reef shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHR_id][kij][SN_id] + VERTgrow[SHR_id][kij][RN_id])*VERTinfo[SHR_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Skates and rays growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SSK_id][kij][SN_id] + VERTgrow[SSK_id][kij][RN_id])*VERTinfo[SSK_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Seabird growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SB_id][kij][SN_id] + VERTgrow[SB_id][kij][RN_id])*VERTinfo[SB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Penguin growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SP_id][kij][SN_id] + VERTgrow[SP_id][kij][RN_id])*VERTinfo[SP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Pinniped growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[PIN_id][kij][SN_id] + VERTgrow[PIN_id][kij][RN_id])*VERTinfo[PIN_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Dugong growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WDG_id][kij][SN_id] + VERTgrow[WDG_id][kij][RN_id])*VERTinfo[WDG_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Reptile growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[REP_id][kij][SN_id] + VERTgrow[REP_id][kij][RN_id])*VERTinfo[REP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Baleen whale growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WHB_id][kij][SN_id] + VERTgrow[WHB_id][kij][RN_id])*VERTinfo[WHB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Toothed whale growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WHT_id][kij][SN_id] + VERTgrow[WHT_id][kij][RN_id])*VERTinfo[WHT_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Small toothed whale growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WHS_id][kij][SN_id] + VERTgrow[WHS_id][kij][RN_id])*VERTinfo[WHS_id][kij][DEN_id] / bm->cell_vol);
			
			fprintf(llogfp,"Small planktivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FPS_id][kij] + bm->VERT_PREYeaten[FPS_id][kij])*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPS_id][kij]*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Large planktivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FPL_id][kij] + bm->VERT_PREYeaten[FPL_id][kij])*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPL_id][kij]*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other planktivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FPO_id][kij] + bm->VERT_PREYeaten[FPO_id][kij])*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPO_id][kij]*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Shallow piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVS_id][kij] + bm->VERT_PREYeaten[FVS_id][kij])*(VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVS_id][kij]*(VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Deep piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVD_id][kij] + bm->VERT_PREYeaten[FVD_id][kij])*(VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVD_id][kij]*(VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Vulnerable piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVV_id][kij] + bm->VERT_PREYeaten[FVV_id][kij])*(VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVV_id][kij]*(VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Large piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVT_id][kij] + bm->VERT_PREYeaten[FVT_id][kij])*(VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVT_id][kij]*(VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVB_id][kij] + bm->VERT_PREYeaten[FVB_id][kij])*(VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVB_id][kij]*(VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other tuna mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVO_id][kij] + bm->VERT_PREYeaten[FVO_id][kij])*(VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVO_id][kij]*(VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Migratory mesopelagics mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FMM_id][kij] + bm->VERT_PREYeaten[FMM_id][kij])*(VERTinfo[FMM_id][kij][SN_id] + VERTinfo[FMM_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPS_id][kij]*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Non-migratory mesopelagics mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FMN_id][kij] + bm->VERT_PREYeaten[FMN_id][kij])*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FMN_id][kij]*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Benthopelagic fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FBP_id][kij] + bm->VERT_PREYeaten[FBP_id][kij])*(VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FBP_id][kij]*(VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDD_id][kij] + bm->VERT_PREYeaten[FDD_id][kij])* (VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDD_id][kij]*(VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Shallow demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDS_id][kij] + bm->VERT_PREYeaten[FDS_id][kij])* (VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDS_id][kij]*(VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other shallow demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDB_id][kij] + bm->VERT_PREYeaten[FDB_id][kij])* (VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDB_id][kij]*(VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDC_id][kij] + bm->VERT_PREYeaten[FDC_id][kij])* (VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDC_id][kij]*(VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Longlived deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDO_id][kij] + bm->VERT_PREYeaten[FDO_id][kij])* (VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDO_id][kij]*(VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Herbivorous/estuarine demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDE_id][kij] + bm->VERT_PREYeaten[FDE_id][kij])* (VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDE_id][kij]*(VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Flat deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDF_id][kij] + bm->VERT_PREYeaten[FDF_id][kij])* (VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDF_id][kij]*(VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Protected demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDP_id][kij] + bm->VERT_PREYeaten[FDP_id][kij])* (VERTinfo[FDP_id][kij][SN_id] + VERTinfo[FDP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDP_id][kij]*(VERTinfo[FDP_id][kij][SN_id] + VERTinfo[FDP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Miscellaneous demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDM_id][kij] + bm->VERT_PREYeaten[FDM_id][kij])* (VERTinfo[FDM_id][kij][SN_id] + VERTinfo[FDM_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDM_id][kij]*(VERTinfo[FDM_id][kij][SN_id] + VERTinfo[FDM_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other demersal shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHB_id][kij] + bm->VERT_PREYeaten[SHB_id][kij])* (VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHB_id][kij]*(VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Demersal shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHD_id][kij] + bm->VERT_PREYeaten[SHD_id][kij])* (VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHD_id][kij]*(VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Dogfish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHC_id][kij] + bm->VERT_PREYeaten[SHC_id][kij])* (VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHC_id][kij]*(VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Pelagic shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHP_id][kij] + bm->VERT_PREYeaten[SHP_id][kij])*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHP_id][kij]*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Reef shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHR_id][kij] + bm->VERT_PREYeaten[SHR_id][kij])* (VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHR_id][kij]*(VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Skates and rays mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SSK_id][kij] + bm->VERT_PREYeaten[SSK_id][kij])* (VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SSK_id][kij]*(VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Pinniped mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij])* (VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[PIN_id][kij]*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Dugong mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WDG_id][kij] + bm->VERT_PREYeaten[WDG_id][kij])* (VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WDG_id][kij]*(VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Reptile mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[REP_id][kij] + bm->VERT_PREYeaten[REP_id][kij])* (VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[REP_id][kij]*(VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol);				
			fprintf(llogfp,"Seabird mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SB_id][kij] + bm->VERT_PREYeaten[SB_id][kij])*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SB_id][kij]*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Penguin mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SP_id][kij] + bm->VERT_PREYeaten[SP_id][kij])*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SP_id][kij]*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Pinniped mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij])*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[PIN_id][kij]*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Baleen whale mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WHB_id][kij] + bm->VERT_PREYeaten[WHB_id][kij])*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WHB_id][kij]*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Toothed whale mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WHT_id][kij] + bm->VERT_PREYeaten[WHT_id][kij])*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WHT_id][kij]*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Small toothed whale mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WHS_id][kij] + bm->VERT_PREYeaten[WHS_id][kij])*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WHS_id][kij]*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol);
		}
		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e, wcFishing: %e)\n", 
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e, wcFishing: %e)\n", 
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e, wcFishing: %e)\n", 
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		}
		fprintf(llogfp,"where wcFlux1 is nutrients and small plankton, wcFlux2 is vertebrates and wcFlux3 is large zooplankton, cephalopods and prawns\n");
		break;
	case sed_id:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"day: %e, box: %d\n", bm->dayt, bm->current_box);
		fprintf(llogfp,"Diatom N sedflux: %e\n", sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pico-phytoplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Gelatinous zooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic Bacteria N sedflux: %e\n", sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Sediment Bacteria N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Meiobenthos N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]);
		fprintf(llogfp,"Deposit Feeder N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphtybenthos N sedflux: %e\n", sedNETFLUX[FunctGroupArray[MBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Benthic Carnivore N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N sedflux: %e, NH*spor: %e\n", sedNETFLUX[NH3_i], sedNETFLUX[NH3_i]*sporosity);
		fprintf(llogfp,"Nitrate N sedflux: %e, NO*spor: %e\n", sedNETFLUX[NO3_i], sedNETFLUX[NO3_i]*sporosity);
		fprintf(llogfp,"Labile detritus N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON sedflux: %e, DON*spor: %e\n", sedNETFLUX[DON_i], sedNETFLUX[DON_i]*sporosity);
		fprintf(llogfp,"sporosity: %e\n", sporosity);
		fprintf(llogfp,"Denitrification flux: %e\n", sedNETFLUX[Denitrification_i]);

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, layer: %d on day: %e, smflux: %e\n", 
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, layer: %d on day: %e, smflux: %e\n", 
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, layer: %d on day: %e, smflux: %e\n", 
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		}
		break;
	case epi_id:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"Diatom N flux: %e\n", NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pico-phytoplankton N flux: %e\n", NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N flux: %e\n", NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Gelatinous zooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N flux: %e\n", NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic bacteria N flux: %e\n", NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Cephalopod juv flux: %e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]]);
		fprintf(llogfp,"Cephalopod adult flux: %e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]]);
		fprintf(llogfp,"Prawn juv flux: %e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]]);
		fprintf(llogfp,"Prawn adult flux: %e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]]);

		fprintf(llogfp,"Sediment bacteria N flux: %e\n", NETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Meiobenthos N flux: %e\n", NETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]);
		fprintf(llogfp,"Deposit feeder N flux: %e\n", NETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]);
		fprintf(llogfp,"Benthic carnivore N flux: %e\n", NETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N flux: %e\n", NETFLUX[NH3_i]);
		fprintf(llogfp,"Nitrate N flux: %e\n", NETFLUX[NO3_i]);
		fprintf(llogfp,"Labile detritus N flux: %e\n", NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N flux: %e\n", NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N flux: %e\n", NETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON flux: %e\n", NETFLUX[DON_i]);

		fprintf(llogfp,"Diatom N sedflux: %e\n", sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pico-phytoplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Gelatinous zooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N sedflux: %e\n", sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic bacteria N sedflux: %e\n", sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Sediment bacteria N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Meiobenthos N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]);
		fprintf(llogfp,"Deposit feeder N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]);
		fprintf(llogfp,"Benthic carnivore N sedflux: %e\n", sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N sedflux: %e\n", sedNETFLUX[NH3_i]);
		fprintf(llogfp,"Nitrate N sedflux: %e\n", sedNETFLUX[NO3_i]);
		fprintf(llogfp,"Labile detritus N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N sedflux: %e\n", sedNETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON sedflux: %e\n", sedNETFLUX[DON_i]);


        
//		fprintf(llogfp,"Seagrass N epiflux: %e\n", epiNETFLUX[Seagrass_N_i]);
//		fprintf(llogfp,"Macroalgae N epiflux: %e\n", epiNETFLUX[Macroalgae_N_i]);
//		fprintf(llogfp,"Shallow macrozoobenthos N epiflux: %e\n", epiNETFLUX[Macrobenth_Shallow_N_i]);
//		fprintf(llogfp,"Deep macrozoobenthos N epiflux: %e\n", epiNETFLUX[Macrobenth_Deep_N_i]);
//		fprintf(llogfp,"Megazoobenthos N epiflux: %e\n", epiNETFLUX[Megazoobenthos_N_i]);
//		fprintf(llogfp,"Benthic grazer N epiflux: %e\n", epiNETFLUX[Benthic_grazer_N_i]);
//		fprintf(llogfp,"Shallow benthic filter feeder: %e\n", epiNETFLUX[Filter_Shallow_N_i]);
//		fprintf(llogfp,"Other benthic filter feeder: %e\n", epiNETFLUX[Filter_Other_N_i]);
//		fprintf(llogfp,"Deep benthic filter feeder: %e\n", epiNETFLUX[Filter_Deep_N_i]);
        
        
        fprintf(llogfp,"Seagrass N epiflux: %e\n", epiNETFLUX[FunctGroupArray[SGguild_id].totNTracers[0]]);
        fprintf(llogfp,"Macroalgae N epiflux: %e\n", epiNETFLUX[FunctGroupArray[MAguild_id].totNTracers[0]]);
        fprintf(llogfp,"Shallow macrozoobenthos N epiflux: %e\n", epiNETFLUX[FunctGroupArray[BMSguild_id].totNTracers[0]]);
        fprintf(llogfp,"Deep macrozoobenthos N epiflux: %e\n", epiNETFLUX[FunctGroupArray[BMDguild_id].totNTracers[0]]);
        fprintf(llogfp,"Megazoobenthos N epiflux: %e\n", epiNETFLUX[FunctGroupArray[BMLguild_id].totNTracers[0]]);
        fprintf(llogfp,"Benthic grazer N epiflux: %e\n", epiNETFLUX[FunctGroupArray[BGguild_id].totNTracers[0]]);
        fprintf(llogfp,"Shallow benthic filter feeder: %e\n", epiNETFLUX[FunctGroupArray[BFSguild_id].totNTracers[0]]);
        fprintf(llogfp,"Other benthic filter feeder: %e\n", epiNETFLUX[FunctGroupArray[BFFguild_id].totNTracers[0]]);
        fprintf(llogfp,"Deep benthic filter feeder: %e\n", epiNETFLUX[FunctGroupArray[BFDguild_id].totNTracers[0]]);
        

		for(kij=0; kij<bm->K_num_cohorts; kij++){
			fprintf(llogfp,"Small planktivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FPS_id][kij][SN_id] + VERTgrow[FPS_id][kij][RN_id])*VERTinfo[FPS_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Large planktivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FPL_id][kij][SN_id] + VERTgrow[FPL_id][kij][RN_id])*VERTinfo[FPL_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other planktivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FPO_id][kij][SN_id] + VERTgrow[FPO_id][kij][RN_id])*VERTinfo[FPO_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Shallow piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVS_id][kij][SN_id] + VERTgrow[FVS_id][kij][RN_id])*VERTinfo[FVS_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Deep piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVD_id][kij][SN_id] + VERTgrow[FVD_id][kij][RN_id])*VERTinfo[FVD_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Vulnerable piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVV_id][kij][SN_id] + VERTgrow[FVV_id][kij][RN_id])*VERTinfo[FVV_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Large piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVT_id][kij][SN_id] + VERTgrow[FVT_id][kij][RN_id])*VERTinfo[FVT_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other piscivorous fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVB_id][kij][SN_id] + VERTgrow[FVB_id][kij][RN_id])*VERTinfo[FVB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other tuna growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FVO_id][kij][SN_id] + VERTgrow[FVO_id][kij][RN_id])*VERTinfo[FVO_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Benthopelagic fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FBP_id][kij][SN_id] + VERTgrow[FBP_id][kij][RN_id])*VERTinfo[FBP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Migratory mesopelagics growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FMM_id][kij][SN_id] + VERTgrow[FMM_id][kij][RN_id])*VERTinfo[FMM_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Non-migratory mesopelagics growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FMN_id][kij][SN_id] + VERTgrow[FMN_id][kij][RN_id])*VERTinfo[FMN_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDD_id][kij][SN_id] + VERTgrow[FDD_id][kij][RN_id])*VERTinfo[FDD_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Shallow demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDS_id][kij][SN_id] + VERTgrow[FDS_id][kij][RN_id])*VERTinfo[FDS_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other shallow demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDB_id][kij][SN_id] + VERTgrow[FDB_id][kij][RN_id])*VERTinfo[FDB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDC_id][kij][SN_id] + VERTgrow[FDC_id][kij][RN_id])*VERTinfo[FDC_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Longlived deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDO_id][kij][SN_id] + VERTgrow[FDO_id][kij][RN_id])*VERTinfo[FDO_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Herbivorous/estuarine demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDE_id][kij][SN_id] + VERTgrow[FDE_id][kij][RN_id])*VERTinfo[FDE_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Flat deep demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDF_id][kij][SN_id] + VERTgrow[FDF_id][kij][RN_id])*VERTinfo[FDF_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Protected demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDP_id][kij][SN_id] + VERTgrow[FDP_id][kij][RN_id])*VERTinfo[FDP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Miscellaneous demersal fish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[FDM_id][kij][SN_id] + VERTgrow[FDM_id][kij][RN_id])*VERTinfo[FDM_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Other demersal shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHB_id][kij][SN_id] + VERTgrow[SHB_id][kij][RN_id])*VERTinfo[SHB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Demersal shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHD_id][kij][SN_id] + VERTgrow[SHD_id][kij][RN_id])*VERTinfo[SHD_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Dogfish growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHC_id][kij][SN_id] + VERTgrow[SHC_id][kij][RN_id])*VERTinfo[SHC_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Pelagic shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHP_id][kij][SN_id] + VERTgrow[SHP_id][kij][RN_id])*VERTinfo[SHP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Reef shark growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SHR_id][kij][SN_id] + VERTgrow[SHR_id][kij][RN_id])*VERTinfo[SHR_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Skates and rays growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SSK_id][kij][SN_id] + VERTgrow[SSK_id][kij][RN_id])*VERTinfo[SSK_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Seabird growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SB_id][kij][SN_id] + VERTgrow[SB_id][kij][RN_id])*VERTinfo[SB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Penguin growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[SP_id][kij][SN_id] + VERTgrow[SP_id][kij][RN_id])*VERTinfo[SP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Pinniped growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[PIN_id][kij][SN_id] + VERTgrow[PIN_id][kij][RN_id])*VERTinfo[PIN_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Dugong growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WDG_id][kij][SN_id] + VERTgrow[WDG_id][kij][RN_id])*VERTinfo[WDG_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Reptile growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[REP_id][kij][SN_id] + VERTgrow[REP_id][kij][RN_id])*VERTinfo[REP_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Baleen whale growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WHB_id][kij][SN_id] + VERTgrow[WHB_id][kij][RN_id])*VERTinfo[WHB_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Toothed whale growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WHT_id][kij][SN_id] + VERTgrow[WHT_id][kij][RN_id])*VERTinfo[WHT_id][kij][DEN_id] / bm->cell_vol);
			fprintf(llogfp,"Small toothed whale growth flux for cohort %d : %e\n", 
				kij, (VERTgrow[WHS_id][kij][SN_id] + VERTgrow[WHS_id][kij][RN_id])*VERTinfo[WHS_id][kij][DEN_id] / bm->cell_vol);
			
			fprintf(llogfp,"Small planktivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FPS_id][kij] + bm->VERT_PREYeaten[FPS_id][kij])*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPS_id][kij]*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Large planktivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FPL_id][kij] + bm->VERT_PREYeaten[FPL_id][kij])*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPL_id][kij]*(VERTinfo[FPL_id][kij][SN_id] + VERTinfo[FPL_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other planktivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FPO_id][kij] + bm->VERT_PREYeaten[FPO_id][kij])*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPO_id][kij]*(VERTinfo[FPO_id][kij][SN_id] + VERTinfo[FPO_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Shallow piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVS_id][kij] + bm->VERT_PREYeaten[FVS_id][kij])*(VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVS_id][kij]*(VERTinfo[FVS_id][kij][SN_id] + VERTinfo[FVS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Deep piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVD_id][kij] + bm->VERT_PREYeaten[FVD_id][kij])*(VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVD_id][kij]*(VERTinfo[FVD_id][kij][SN_id] + VERTinfo[FVD_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Vulnerable piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVV_id][kij] + bm->VERT_PREYeaten[FVV_id][kij])*(VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVV_id][kij]*(VERTinfo[FVV_id][kij][SN_id] + VERTinfo[FVV_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Large piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVT_id][kij] + bm->VERT_PREYeaten[FVT_id][kij])*(VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVT_id][kij]*(VERTinfo[FVT_id][kij][SN_id] + VERTinfo[FVT_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other piscivorous fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVB_id][kij] + bm->VERT_PREYeaten[FVB_id][kij])*(VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVB_id][kij]*(VERTinfo[FVB_id][kij][SN_id] + VERTinfo[FVB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other tuna mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FVO_id][kij] + bm->VERT_PREYeaten[FVO_id][kij])*(VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FVO_id][kij]*(VERTinfo[FVO_id][kij][SN_id] + VERTinfo[FVO_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Migratory mesopelagics mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FMM_id][kij] + bm->VERT_PREYeaten[FMM_id][kij])*(VERTinfo[FMM_id][kij][SN_id] + VERTinfo[FMM_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FPS_id][kij]*(VERTinfo[FPS_id][kij][SN_id] + VERTinfo[FPS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Non-migratory mesopelagics mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FMN_id][kij] + bm->VERT_PREYeaten[FMN_id][kij])*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FMN_id][kij]*(VERTinfo[FMN_id][kij][SN_id] + VERTinfo[FMN_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Benthopelagic fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FBP_id][kij] + bm->VERT_PREYeaten[FBP_id][kij])*(VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FBP_id][kij]*(VERTinfo[FBP_id][kij][SN_id] + VERTinfo[FBP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDD_id][kij] + bm->VERT_PREYeaten[FDD_id][kij])* (VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDD_id][kij]*(VERTinfo[FDD_id][kij][SN_id] + VERTinfo[FDD_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Shallow demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDS_id][kij] + bm->VERT_PREYeaten[FDS_id][kij])* (VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDS_id][kij]*(VERTinfo[FDS_id][kij][SN_id] + VERTinfo[FDS_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other shallow demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDB_id][kij] + bm->VERT_PREYeaten[FDB_id][kij])* (VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDB_id][kij]*(VERTinfo[FDB_id][kij][SN_id] + VERTinfo[FDB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDC_id][kij] + bm->VERT_PREYeaten[FDC_id][kij])* (VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDC_id][kij]*(VERTinfo[FDC_id][kij][SN_id] + VERTinfo[FDC_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Longlived deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDO_id][kij] + bm->VERT_PREYeaten[FDO_id][kij])* (VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDO_id][kij]*(VERTinfo[FDO_id][kij][SN_id] + VERTinfo[FDO_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Herbivorous/estuarine demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDE_id][kij] + bm->VERT_PREYeaten[FDE_id][kij])* (VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDE_id][kij]*(VERTinfo[FDE_id][kij][SN_id] + VERTinfo[FDE_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Flat deep demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDF_id][kij] + bm->VERT_PREYeaten[FDF_id][kij])* (VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDF_id][kij]*(VERTinfo[FDF_id][kij][SN_id] + VERTinfo[FDF_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Protected demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDP_id][kij] + bm->VERT_PREYeaten[FDP_id][kij])* (VERTinfo[FDP_id][kij][SN_id] + VERTinfo[FDP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDP_id][kij]*(VERTinfo[FDP_id][kij][SN_id] + VERTinfo[FDP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Miscellaneous demersal fish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[FDM_id][kij] + bm->VERT_PREYeaten[FDM_id][kij])* (VERTinfo[FDM_id][kij][SN_id] + VERTinfo[FDM_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[FDM_id][kij]*(VERTinfo[FDM_id][kij][SN_id] + VERTinfo[FDM_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Other demersal shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHB_id][kij] + bm->VERT_PREYeaten[SHB_id][kij])* (VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHB_id][kij]*(VERTinfo[SHB_id][kij][SN_id] + VERTinfo[SHB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Demersal shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHD_id][kij] + bm->VERT_PREYeaten[SHD_id][kij])* (VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHD_id][kij]*(VERTinfo[SHD_id][kij][SN_id] + VERTinfo[SHD_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Dogfish mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHC_id][kij] + bm->VERT_PREYeaten[SHC_id][kij])* (VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHC_id][kij]*(VERTinfo[SHC_id][kij][SN_id] + VERTinfo[SHC_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Pelagic shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHP_id][kij] + bm->VERT_PREYeaten[SHP_id][kij])*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHP_id][kij]*(VERTinfo[SHP_id][kij][SN_id] + VERTinfo[SHP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Reef shark mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SHR_id][kij] + bm->VERT_PREYeaten[SHR_id][kij])* (VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SHR_id][kij]*(VERTinfo[SHR_id][kij][SN_id] + VERTinfo[SHR_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Skates and rays mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SSK_id][kij] + bm->VERT_PREYeaten[SSK_id][kij])* (VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SSK_id][kij]*(VERTinfo[SSK_id][kij][SN_id] + VERTinfo[SSK_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Pinniped mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij])* (VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[PIN_id][kij]*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Dugong mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WDG_id][kij] + bm->VERT_PREYeaten[WDG_id][kij])* (VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WDG_id][kij]*(VERTinfo[WDG_id][kij][SN_id] + VERTinfo[WDG_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Reptile mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[REP_id][kij] + bm->VERT_PREYeaten[REP_id][kij])* (VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[REP_id][kij]*(VERTinfo[REP_id][kij][SN_id] + VERTinfo[REP_id][kij][RN_id]) / bm->cell_vol);				
			fprintf(llogfp,"Seabird mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SB_id][kij] + bm->VERT_PREYeaten[SB_id][kij])*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SB_id][kij]*(VERTinfo[SB_id][kij][SN_id] + VERTinfo[SB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Penguin mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[SP_id][kij] + bm->VERT_PREYeaten[SP_id][kij])*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[SP_id][kij]*(VERTinfo[SP_id][kij][SN_id] + VERTinfo[SP_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Pinniped mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[PIN_id][kij] + bm->VERT_PREYeaten[PIN_id][kij])*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[PIN_id][kij]*(VERTinfo[PIN_id][kij][SN_id] + VERTinfo[PIN_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Baleen whale mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WHB_id][kij] + bm->VERT_PREYeaten[WHB_id][kij])*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WHB_id][kij]*(VERTinfo[WHB_id][kij][SN_id] + VERTinfo[WHB_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Toothed whale mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WHT_id][kij] + bm->VERT_PREYeaten[WHT_id][kij])*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WHT_id][kij]*(VERTinfo[WHT_id][kij][SN_id] + VERTinfo[WHT_id][kij][RN_id]) / bm->cell_vol);
			fprintf(llogfp,"Small toothed whale mortality flux for cohort %d : %e (eaten: %e)\n", 
				kij, (VERTdead[WHS_id][kij] + bm->VERT_PREYeaten[WHS_id][kij])*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol,
				bm->VERT_PREYeaten[WHS_id][kij]*(VERTinfo[WHS_id][kij][SN_id] + VERTinfo[WHS_id][kij][RN_id]) / bm->cell_vol);
		}

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, on day: %e, wcflux: %e, smflux: %e, epiflux: %e, Totflux: %e (with wcFishing: %e)\n", 
					bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux, FishingFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, on day: %e, wcflux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e, wcFlux4: %e), smflux: %e, epiflux: %e (epiFishing: %e), Totflux: %e\n", 
				bm->current_box, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, FishingFlux, TotFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, on day: %e, wcflux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e, wcFlux4: %e), smflux: %e, epiflux: %e (epiFishing: %e), Totflux: %e\n", 
				bm->current_box, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, FishingFlux, TotFlux);
		}
		fprintf(llogfp,"where wcFlux1 is nutrients and small plankton, wcFlux2 is vertebrates, wcFlux3 is cephalopods and prawns, wcFlux4 is large zooplankton\n");
		fprintf(llogfp,"and smFlux1 is nutrients and small plankton, smFlux2 is infauna, epiFlux1 is macrophytes and epiFlux2 is epibenthos\n");
		break;
	}

	/* Close the log file if failed balance check or failed qnan check - moved to atlantismain.c as other things to do first.
	if(qnancheck_id != noqnanverbose){
		fclose(llogfp);
	}
	*/

	return;
}
