/**************************************************************************//**
\file
\brief C file for handling diagnostic printouts
\ingroup atecology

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
	int fgIndex;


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
			for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
				if(fabs((FunctGroupArray[fgIndex].processProps[kij].dead + bm->VERT_PREYeaten[fgIndex][kij])*(VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol) > maxflux) {
					ans = -FPS_id;
					maxflux = (FunctGroupArray[fgIndex].processProps[kij].dead + bm->VERT_PREYeaten[fgIndex][kij])*(VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol;
					fluxnum = 5;
				}

				if(fabs((FunctGroupArray[fgIndex].processProps[kij].grow[SN_id] + FunctGroupArray[fgIndex].processProps[kij].grow[RN_id])*VERTinfo[fgIndex][kij][DEN_id] / bm->cell_vol) > maxflux){
					ans = -fgIndex;
					maxflux = (FunctGroupArray[fgIndex].processProps[kij].grow[SN_id] + FunctGroupArray[fgIndex].processProps[kij].grow[RN_id])*VERTinfo[fgIndex][kij][DEN_id] / bm->cell_vol;
					fluxnum = 4;
				}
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

			for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
			{
				if(fabs((FunctGroupArray[fgIndex].processProps[kij].grow[SN_id] + FunctGroupArray[fgIndex].processProps[kij].grow[RN_id])*VERTinfo[fgIndex][kij][DEN_id] / bm->cell_vol) > maxflux){
					ans = -fgIndex;
					maxflux = (FunctGroupArray[fgIndex].processProps[kij].grow[SN_id] + FunctGroupArray[fgIndex].processProps[kij].grow[RN_id])*VERTinfo[fgIndex][kij][DEN_id] / bm->cell_vol;
					fluxnum = 4;
				}

				if(fabs((FunctGroupArray[fgIndex].processProps[kij].dead + bm->VERT_PREYeaten[fgIndex][kij]) * (VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol) > maxflux) {
					ans = -fgIndex;
					maxflux = (FunctGroupArray[fgIndex].processProps[kij].dead + bm->VERT_PREYeaten[fgIndex][kij]) * (VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol;
					fluxnum = 5;
				}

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
	int fgIndex;

	switch(level_id){
	case wc_id:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"Diatom N flux: %.20e\n", NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Diatom S flux: %.20e\n", NETFLUX[FunctGroupArray[PLguild_id].invertProps->secondNutrientTracerIndex]);
		fprintf(llogfp,"Pico-phytoplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N flux: %.20e\n", NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphytobenthos N flux: %.20e\n", NETFLUX[FunctGroupArray[MBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphytobenthos S flux: %.20e\n", NETFLUX[MicroPB_S_i]);
		fprintf(llogfp,"Microzooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic Bacteria N flux: %.20e\n", NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N flux: %.20e\n", NETFLUX[NH3_i]);
		fprintf(llogfp,"Nitrate N flux: %.20e\n", NETFLUX[NO3_i]);
		fprintf(llogfp,"Labile detritus N flux: %.20e\n", NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N flux: %.20e\n", NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N flux: %.20e\n", NETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON flux: %.20e\n", NETFLUX[DON_i]);

		fprintf(llogfp,"Cephalopod juv flux: %.20e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]]);
		fprintf(llogfp,"Cephalopod adult flux: %.20e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]]);
		fprintf(llogfp,"Prawn juv flux: %.20e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]]);
		fprintf(llogfp,"Prawn adult flux: %.20e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]]);
		fprintf(llogfp,"Gelatinous zooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		for(kij=0; kij<bm->K_num_cohorts; kij++){
			for(fgIndex = 0; fgIndex < bm->K_num_vert_sp; fgIndex++)
			{
				fprintf(llogfp,"%s growth flux for cohort %d : %.20e\n", FunctGroupArray[fgIndex].fullName,
					kij, (FunctGroupArray[fgIndex].processProps[kij].grow[SN_id] + FunctGroupArray[fgIndex].processProps[kij].grow[RN_id])*VERTinfo[fgIndex][kij][DEN_id] / bm->cell_vol);
			}

			for(fgIndex = 0; fgIndex < bm->K_num_vert_sp; fgIndex++)
			{
				fprintf(llogfp,"%s mortality flux for cohort %d : %.20e (eaten: %.20e)\n", FunctGroupArray[fgIndex].fullName,
					kij, (FunctGroupArray[fgIndex].processProps[kij].dead + bm->VERT_PREYeaten[fgIndex][kij])*(VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol,
					bm->VERT_PREYeaten[fgIndex][kij]*(VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol);

			}
		}
		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, layer: %d, on day: %.20e, wcFlux: %.20e (wcFlux1: %.20e, wcFlux2: %.20e, wcFlux3: %.20e, wcFishing: %.20e)\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, layer: %d, on day: %.20e, wcFlux: %.20e (wcFlux1: %.20e, wcFlux2: %.20e, wcFlux3: %.20e, wcFishing: %.20e)\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, layer: %d, on day: %.20e, wcFlux: %.20e (wcFlux1: %.20e, wcFlux2: %.20e, wcFlux3: %.20e, wcFishing: %.20e)\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		}
		fprintf(llogfp,"where wcFlux1 is nutrients and small plankton, wcFlux2 is vertebrates and wcFlux3 is large zooplankton, cephalopods and prawns\n");
		break;
	case sed_id:

		fprintf(llogfp,"\n");
		fprintf(llogfp,"day: %.20e, box: %d\n", bm->dayt, bm->current_box);
		fprintf(llogfp,"Diatom N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Diatom S sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PLguild_id].invertProps->secondNutrientTracerIndex]);
		fprintf(llogfp,"Pico-phytoplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Gelatinous zooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic Bacteria N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Sediment Bacteria N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Meiobenthos N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]);
		fprintf(llogfp,"Deposit Feeder N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphtybenthos N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[MBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphytobenthos S sedflux: %.20e\n", sedNETFLUX[MicroPB_S_i]);
		fprintf(llogfp,"Benthic Carnivore N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N sedflux: %.20e, NH*spor: %.20e\n", sedNETFLUX[NH3_i], sedNETFLUX[NH3_i]*sporosity);
		fprintf(llogfp,"Nitrate N sedflux: %.20e, NO*spor: %.20e\n", sedNETFLUX[NO3_i], sedNETFLUX[NO3_i]*sporosity);
		fprintf(llogfp,"Labile detritus N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON sedflux: %.20e, DON*spor: %.20e\n", sedNETFLUX[DON_i], sedNETFLUX[DON_i]*sporosity);
		fprintf(llogfp,"sporosity: %.20e\n", sporosity);
		fprintf(llogfp,"Denitrification flux: %.20e\n", sedNETFLUX[Denitrification_i]);

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, layer: %d on day: %.20e, smflux: %.20e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, layer: %d on day: %.20e, smflux: %.20e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, layer: %d on day: %.20e, smflux: %.20e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		}
		break;
	case epi_id:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"Diatom N flux: %.20e\n", NETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Diatom S flux: %.20e\n", NETFLUX[FunctGroupArray[PLguild_id].invertProps->secondNutrientTracerIndex]);
		fprintf(llogfp,"Pico-phytoplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N flux: %.20e\n", NETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Gelatinous zooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N flux: %.20e\n", NETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic bacteria N flux: %.20e\n", NETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Cephalopod juv flux: %.20e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[0]]);
		fprintf(llogfp,"Cephalopod adult flux: %.20e\n", NETFLUX[FunctGroupArray[CEPguild_id].totNTracers[1]]);
		fprintf(llogfp,"Prawn juv flux: %.20e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[0]]);
		fprintf(llogfp,"Prawn adult flux: %.20e\n", NETFLUX[FunctGroupArray[PWNguild_id].totNTracers[1]]);

		fprintf(llogfp,"Sediment bacteria N flux: %.20e\n", NETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Meiobenthos N flux: %.20e\n", NETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]);
		fprintf(llogfp,"Deposit feeder N flux: %.20e\n", NETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]);
		fprintf(llogfp,"Benthic carnivore N flux: %.20e\n", NETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphytobenthos N flux: %.20e\n", NETFLUX[FunctGroupArray[MBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microphytobenthos S flux: %.20e\n", NETFLUX[MicroPB_S_i]);
		fprintf(llogfp,"Ammonium N flux: %.20e\n", NETFLUX[NH3_i]);
		fprintf(llogfp,"Nitrate N flux: %.20e\n", NETFLUX[NO3_i]);
		fprintf(llogfp,"Labile detritus N flux: %.20e\n", NETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N flux: %.20e\n", NETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N flux: %.20e\n", NETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON flux: %.20e\n", NETFLUX[DON_i]);

		fprintf(llogfp,"Diatom N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Diatom S sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PLguild_id].invertProps->secondNutrientTracerIndex]);
		fprintf(llogfp,"Pico-phytoplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Dinoflagellates N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DFguild_id].totNTracers[0]]);
		fprintf(llogfp,"Gelatinous zooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZGguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carnivorous zooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Mesozooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZMguild_id].totNTracers[0]]);
		fprintf(llogfp,"Microzooplankton N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[ZSguild_id].totNTracers[0]]);
		fprintf(llogfp,"Pelagic bacteria N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[PBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Sediment bacteria N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BBguild_id].totNTracers[0]]);
		fprintf(llogfp,"Meiobenthos N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BOguild_id].totNTracers[0]]);
		fprintf(llogfp,"Deposit feeder N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BDguild_id].totNTracers[0]]);
		fprintf(llogfp,"Benthic carnivore N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[BCguild_id].totNTracers[0]]);
		fprintf(llogfp,"Ammonium N sedflux: %.20e\n", sedNETFLUX[NH3_i]);
		fprintf(llogfp,"Nitrate N sedflux: %.20e\n", sedNETFLUX[NO3_i]);
		fprintf(llogfp,"Labile detritus N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DLguild_id].totNTracers[0]]);
		fprintf(llogfp,"Refractory detritus N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DRguild_id].totNTracers[0]]);
		fprintf(llogfp,"Carrion N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[DCguild_id].totNTracers[0]]);
		fprintf(llogfp,"DON sedflux: %.20e\n", sedNETFLUX[DON_i]);

        fprintf(llogfp,"Seagrass N epiflux: %.20e\n", epiNETFLUX[FunctGroupArray[SGguild_id].totNTracers[0]]);
        fprintf(llogfp,"Macroalgae N epiflux: %.20e\n", epiNETFLUX[FunctGroupArray[MAguild_id].totNTracers[0]]);
        fprintf(llogfp,"Shallow macrozoobenthos N epiflux: %.20e\n", epiNETFLUX[FunctGroupArray[BMSguild_id].totNTracers[0]]);
        fprintf(llogfp,"Deep macrozoobenthos N epiflux: %.20e\n", epiNETFLUX[FunctGroupArray[BMDguild_id].totNTracers[0]]);
        fprintf(llogfp,"Megazoobenthos N epiflux: %.20e\n", epiNETFLUX[FunctGroupArray[BMLguild_id].totNTracers[0]]);
        fprintf(llogfp,"Benthic grazer N epiflux: %.20e\n", epiNETFLUX[FunctGroupArray[BGguild_id].totNTracers[0]]);
        fprintf(llogfp,"Shallow benthic filter feeder: %.20e\n", epiNETFLUX[FunctGroupArray[BFSguild_id].totNTracers[0]]);
        fprintf(llogfp,"Other benthic filter feeder: %.20e\n", epiNETFLUX[FunctGroupArray[BFFguild_id].totNTracers[0]]);
        fprintf(llogfp,"Deep benthic filter feeder: %.20e\n", epiNETFLUX[FunctGroupArray[BFDguild_id].totNTracers[0]]);
        fprintf(llogfp,"Microphtybenthos N sedflux: %.20e\n", sedNETFLUX[FunctGroupArray[MBguild_id].totNTracers[0]]);
        fprintf(llogfp,"Microphytobenthos S sedflux: %.20e\n", sedNETFLUX[MicroPB_S_i]);

		for(kij=0; kij<bm->K_num_cohorts; kij++){
			for(fgIndex = 0; fgIndex < bm->K_num_vert_sp; fgIndex++){
				fprintf(llogfp,"%s growth flux for cohort %d : %.20e\n", FunctGroupArray[fgIndex].fullName,
					kij, (FunctGroupArray[fgIndex].processProps[kij].grow[SN_id] + FunctGroupArray[fgIndex].processProps[kij].grow[RN_id])*VERTinfo[fgIndex][kij][DEN_id] / bm->cell_vol);
  			}

			for(fgIndex = 0; fgIndex < bm->K_num_vert_sp; fgIndex++){
				fprintf(llogfp,"%s mortality flux for cohort %d : %.20e (eaten: %.20e)\n", FunctGroupArray[fgIndex].fullName,
					kij, (FunctGroupArray[fgIndex].processProps[kij].dead + bm->VERT_PREYeaten[fgIndex][kij])*(VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol,
					bm->VERT_PREYeaten[fgIndex][kij]*(VERTinfo[fgIndex][kij][SN_id] + VERTinfo[fgIndex][kij][RN_id]) / bm->cell_vol);
			}
		}

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, on day: %.20e, wcflux: %.20e, smflux: %.20e, epiflux: %.20e, Totflux: %.20e (with wcFishing: %.20e)\n",
					bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux, FishingFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, on day: %.20e, wcflux: %.20e (wcFlux1: %.20e, wcFlux2: %.20e, wcFlux3: %.20e, wcFlux4: %.20e), smflux: %.20e, epiflux: %.20e (epiFishing: %.20e), Totflux: %.20e\n",
				bm->current_box, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, FishingFlux, TotFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, on day: %.20e, wcflux: %.20e (wcFlux1: %.20e, wcFlux2: %.20e, wcFlux3: %.20e, wcFlux4: %.20e), smflux: %.20e, epiflux: %.20e (epiFishing: %.20e), Totflux: %.20e\n",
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


/**
 * Print the spEat values
 *
 *
 */
void printSPEATValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
	int prey;
	int printGuild = guild;
	int cohort;
	int value;

	for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
		printGuild = guild;
		if(guild == PWNguild_id && cohort == juv_id)
			printGuild = jPWNguild_id;

		if(guild == CEPguild_id && cohort == juv_id)
			printGuild = jCEPguild_id;


		switch(habitat)
		{
			case wc_id:
				for(prey = 0; prey <= DCguild_id; prey++)
					fprintf(llogfp, "wc %s, %s, spEat[%d][%d] = %e\n", FunctGroupArray[printGuild].groupCode, FunctGroupArray[prey].groupCode, printGuild, prey, bm->pSPeat[printGuild][prey]);
				break;
			case sed_id:
				for(prey = 0; prey  <= DCguild_id; prey++){
					value = prey;
					 if(prey == DLguild_id)
						 value = DLsedguild_id;

					if(prey == DRguild_id)
						value = DRsedguild_id;

					if(prey == DCguild_id)
						value = DCsedguild_id;

					fprintf(llogfp, "sed %s, %s, spEat[%d][%d] = %e\n", FunctGroupArray[printGuild].groupCode, FunctGroupArray[prey].groupCode, printGuild, prey, bm->pSPeat[printGuild][value]);
				}
				break;
			case epi_id:
				for(prey = 0; prey  <= DCguild_id; prey++){
					value = prey;
					 if(prey == DLguild_id)
						 value = DLsedguild_id;

					if(prey == DRguild_id)
						value = DRsedguild_id;

					if(prey == DCguild_id)
						value = DCsedguild_id;

					fprintf(llogfp, "epi %s, %s, spEat[%d][%d] = %e\n", FunctGroupArray[printGuild].groupCode, FunctGroupArray[prey].groupCode, printGuild, prey, bm->pSPeat[printGuild][value]);
				}
				break;
		}
	}
}

void printPreyEatenValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
    int printGuild = guild;

    if(guild == DLsedinv_id)
        printGuild = DLinv_id;

    if(guild == DRsedinv_id)
        printGuild = DRinv_id;

    if(guild == DCsedinv_id)
        printGuild = DCinv_id;

    switch(habitat)
    {
        case wc_id:
            fprintf(llogfp, "preyEaten %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeaten[guild]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeatenGlobal[processType][guild]);
            break;
        case sed_id:
            fprintf(llogfp, "preyEaten %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeaten[guild]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeatenGlobal[processType][guild]);
            break;
        case epi_id:
            fprintf(llogfp, "preyEaten %s (%d) epi %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeaten[guild]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) epi %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeatenGlobal[processType][guild]);
            break;
    }
}

void printGrazeInfoValues(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
    int printGuild = guild;

    if(guild == DLsedinv_id)
        printGuild = DLinv_id;

    if(guild == DRsedinv_id)
        printGuild = DRinv_id;

    if(guild == DCsedinv_id)
        printGuild = DCinv_id;

    switch(habitat)
    {
        case wc_id:
            fprintf(llogfp, "grazeInfo %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], GRAZEinfo[guild]);
            break;
        case sed_id:
            fprintf(llogfp, "grazeInfo %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], GRAZEinfo[guild]);
            break;
        case epi_id:
            fprintf(llogfp, "grazeInfo %s (%d) epi %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], GRAZEinfo[guild]);
            break;
    }
}



void printPreyInfoValue(MSEBoxModel *bm, FILE *llogfp,  int guild, int habitat, int processType)
{
    int printGuild = guild;

    if(guild == DLsedinv_id)
        printGuild = DLinv_id;

    if(guild == DRsedinv_id)
        printGuild = DRinv_id;

    if(guild == DCsedinv_id)
        printGuild = DCinv_id;

    switch(habitat)
    {
        case wc_id:
            fprintf(llogfp, "preyValue %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], PREYinfo[guild]);
            break;
        case sed_id:
            fprintf(llogfp, "preyValue %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], PREYinfo[guild]);
            break;
        case epi_id:
            fprintf(llogfp, "preyValue %s (%d) epi %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], PREYinfo[guild]);
            break;
    }
}



void printEatValues(MSEBoxModel *bm, FILE *llogfp, int guild, int processType, int diagType)
{
	void       (*fp)(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType);        // Function pointer
	fp = printSPEATValue;
	fprintf(logfp, "spEat values\n");


    switch(processType){
        case wc_id:
           fp(bm, llogfp, PLguild_id, wc_id, processType);
           fp(bm, llogfp, PSguild_id, wc_id, processType);
           fp(bm, llogfp, MBguild_id, wc_id, processType);
           fp(bm, llogfp, DFguild_id, wc_id, processType);
           fp(bm, llogfp, ZGguild_id, wc_id, processType);
           fp(bm, llogfp, ZLguild_id, wc_id, processType);
           fp(bm, llogfp, ZMguild_id, wc_id, processType);
           fp(bm, llogfp, ZSguild_id, wc_id, processType);
           fp(bm, llogfp, PBguild_id, wc_id, processType);
           fp(bm, llogfp, CEPguild_id, wc_id, processType);
           fp(bm, llogfp, PWNguild_id, wc_id, processType);
           fp(bm, llogfp, DCguild_id, wc_id, processType);

        break;

        case sed_id:
           fp(bm, llogfp, PLguild_id, sed_id, processType);
           fp(bm, llogfp, PSguild_id, sed_id, processType);
           fp(bm, llogfp, DFguild_id, sed_id, processType);
           fp(bm, llogfp, MBguild_id, sed_id, processType);
           fp(bm, llogfp, BBguild_id, sed_id, processType);
           fp(bm, llogfp, BOguild_id, sed_id, processType);
           fp(bm, llogfp, BDguild_id, sed_id, processType);
           fp(bm, llogfp, BCguild_id, sed_id, processType);
           fp(bm, llogfp, DLguild_id, sed_id, processType);
           fp(bm, llogfp, DCguild_id, sed_id, processType);
           fp(bm, llogfp, DRguild_id, sed_id, processType);
        break;

        case epi_id:
            fp(bm, llogfp, PLguild_id, wc_id, processType);
            fp(bm, llogfp, MBguild_id, sed_id, processType);
           fp(bm, llogfp, MBguild_id, wc_id, processType);
           fp(bm, llogfp, PSguild_id, wc_id, processType);
           fp(bm, llogfp, DFguild_id, wc_id, processType);
           fp(bm, llogfp, ZGguild_id, wc_id, processType);
           fp(bm, llogfp, ZLguild_id, wc_id, processType);
           fp(bm, llogfp, ZMguild_id, wc_id, processType);
           fp(bm, llogfp, ZSguild_id, wc_id, processType);
           fp(bm, llogfp, PBguild_id, wc_id, processType);
           fp(bm, llogfp, CEPguild_id, wc_id, processType);
           fp(bm, llogfp, PWNguild_id, wc_id, processType);

           fp(bm, llogfp, BBguild_id, sed_id, processType);
           fp(bm, llogfp, BOguild_id, sed_id, processType);
           fp(bm, llogfp, BDguild_id, sed_id, processType);
           fp(bm, llogfp, BCguild_id, sed_id, processType);
           fp(bm, llogfp, SGguild_id, epi_id, processType);
           fp(bm, llogfp, MAguild_id, epi_id, processType);
           fp(bm, llogfp, BFSguild_id, epi_id, processType);
           fp(bm, llogfp, BFFguild_id, epi_id, processType);
           fp(bm, llogfp, BFDguild_id, epi_id, processType);
           fp(bm, llogfp, BGguild_id, epi_id, processType);
           fp(bm, llogfp, BMSguild_id, epi_id, processType);
           fp(bm, llogfp, BMLguild_id, epi_id, processType);
           fp(bm, llogfp, BMDguild_id, epi_id, processType);

           fp(bm, llogfp, DCguild_id, wc_id, processType);
           fp(bm, llogfp, DLguild_id, wc_id, processType);
           fp(bm, llogfp, DRguild_id, wc_id, processType);

           fp(bm, llogfp, DLguild_id, sed_id, processType);
           fp(bm, llogfp, DRguild_id, sed_id, processType);
           fp(bm, llogfp, DCguild_id, sed_id, processType);

        break;
    }
}


/**
 *  Print the prey eaten values for each invert group.
 *
 *
 */
void printEatDiagnostics(MSEBoxModel *bm, FILE *llogfp, int guild, int processType, int diagType)
{
    void       (*fp)(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType);        // Function pointer

     if(diagType == 0){
        fp = printPreyInfoValue;
        fprintf(logfp, "Prey info values\n");
     }else if(diagType == 1){
        fp = printPreyEatenValue;
        fprintf(logfp, "Prey eaten values after %d, %s\n", guild, FunctGroupArray[guild].groupCode);
     }else if(diagType == 2){
         fp = printGrazeInfoValues;
         fprintf(logfp, "GrazeInfo values after %d, %s\n", guild, FunctGroupArray[guild].groupCode);
     }else if(diagType == 3){
    	 printEatValues(bm, llogfp, guild, processType, diagType);


		return;
	}

        switch(processType){
            case wc_id:
               fp(bm, llogfp, PLinv_id, wc_id, processType);
               fp(bm, llogfp, PSinv_id, wc_id, processType);
               fp(bm, llogfp, MBinv_id, wc_id, processType);
               fp(bm, llogfp, DFinv_id, wc_id, processType);
               fp(bm, llogfp, ZGinv_id, wc_id, processType);
               fp(bm, llogfp, ZLinv_id, wc_id, processType);
               fp(bm, llogfp, ZMinv_id, wc_id, processType);
               fp(bm, llogfp, ZSinv_id, wc_id, processType);
               fp(bm, llogfp, PBinv_id, wc_id, processType);
               fp(bm, llogfp, CEPinv_id, wc_id, processType);
               fp(bm, llogfp, PWNinv_id, wc_id, processType);
               fp(bm, llogfp, DCinv_id, wc_id, processType);

            break;

            case sed_id:
               fp(bm, llogfp, PLinv_id, sed_id, processType);
               fp(bm, llogfp, PSinv_id, sed_id, processType);
               fp(bm, llogfp, DFinv_id, sed_id, processType);
               fp(bm, llogfp, MBinv_id, sed_id, processType);
               fp(bm, llogfp, BBinv_id, sed_id, processType);
               fp(bm, llogfp, BOinv_id, sed_id, processType);
               fp(bm, llogfp, BDinv_id, sed_id, processType);
               fp(bm, llogfp, BCinv_id, sed_id, processType);
               fp(bm, llogfp, DLsedinv_id, sed_id, processType);
               fp(bm, llogfp, DCsedinv_id, sed_id, processType);
               fp(bm, llogfp, DRsedinv_id, sed_id, processType);
            break;

            case epi_id:
                fp(bm, llogfp, PLinv_id, wc_id, processType);
                fp(bm, llogfp, MBinv_id, sed_id, processType);
               fp(bm, llogfp, MBwcinv_id, wc_id, processType);
               fp(bm, llogfp, PSinv_id, wc_id, processType);
               fp(bm, llogfp, DFinv_id, wc_id, processType);
               fp(bm, llogfp, ZGinv_id, wc_id, processType);
               fp(bm, llogfp, ZLinv_id, wc_id, processType);
               fp(bm, llogfp, ZMinv_id, wc_id, processType);
               fp(bm, llogfp, ZSinv_id, wc_id, processType);
               fp(bm, llogfp, PBinv_id, wc_id, processType);
               fp(bm, llogfp, CEPinv_id, wc_id, processType);
               fp(bm, llogfp, PWNinv_id, wc_id, processType);

               fp(bm, llogfp, BBinv_id, sed_id, processType);
               fp(bm, llogfp, BOinv_id, sed_id, processType);
               fp(bm, llogfp, BDinv_id, sed_id, processType);
               fp(bm, llogfp, BCinv_id, sed_id, processType);
               fp(bm, llogfp, SGinv_id, epi_id, processType);
               fp(bm, llogfp, MAinv_id, epi_id, processType);
               fp(bm, llogfp, BFSinv_id, epi_id, processType);
               fp(bm, llogfp, BFFinv_id, epi_id, processType);
               fp(bm, llogfp, BFDinv_id, epi_id, processType);
               fp(bm, llogfp, BGinv_id, epi_id, processType);
               fp(bm, llogfp, BMSinv_id, epi_id, processType);
               fp(bm, llogfp, BMLinv_id, epi_id, processType);
               fp(bm, llogfp, BMDinv_id, epi_id, processType);

               fp(bm, llogfp, DCinv_id, wc_id, processType);
               fp(bm, llogfp, DLinv_id, wc_id, processType);
               fp(bm, llogfp, DRinv_id, wc_id, processType);

               fp(bm, llogfp, DLsedinv_id, sed_id, processType);
               fp(bm, llogfp, DRsedinv_id, sed_id, processType);
               fp(bm, llogfp, DCsedinv_id, sed_id, processType);


            break;
        }
}


