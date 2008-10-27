/**************************************************************************//**
\file
\brief C file for process subroutines for south east ecological model

Temperature dependence
All rate parameters p are assumed to depend on temperature T, according to a
prescribed Q10. The prescribed value is assumed to apply at 15 C, so that
the correction factor is
	
Tcorr = Q10**((T-15)/10.)

The default Q10 for all parameters is 2.0. We only compute Tcorr once, and
apply it to all parameters by default. We treat parameters for which Q10 is
not 2 as a special case.

   File:	atq10.c
   Author:	Beth Fulton
   Created:	21/9/2004
   Purpose:	C file for process subroutines for south east ecological model
   Revisions: 8/8/2004 Created mseq10.c from the seecomproc.c file
				
			  21/9/2004 Created atq10.c from mseq10.c

			  22/9/2004 Added calculation of temp_influence for temperature
			  effects on spawning (particularly of invertebrates)
			  
			  15/10/2004 Added BML and BFF.
		   
		      19/10/2004 Added Prawns

			  26/4/2005 Added Dinoflagellates

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include "atbiology.h"


/**************************************************************************//**
 * \brief Computing temperature sensitive parameters based on time
 *
 *****************************************************************************/

void  ParameterQ10(MSEBoxModel *bm, Box *pBox, FPTYPE dayt, int numwclayer, FPTYPE cdepth, 
				   int clayer, FPTYPE midpoint, int flagmodel, FILE *llogfp)
{
	int guild;
	int sp = 0, sp_q10eff = 0;
    FPTYPE  current_temp = 0, Tcorr = 0, current_corr = 0;

	current_temp = 15.0;
	TemperatureAtDepth(bm, pBox, dayt, numwclayer, cdepth, clayer, midpoint, flagmodel, &current_temp, llogfp);

    if (bm->flagq10){
		current_corr = (current_temp - 15.0) / 10.0;
	    Tcorr = pow(Q10, current_corr);
	} else
		Tcorr = 1.0;


	/*
	if(verbose)
		fprintf(llogfp,"Checking for temperature corrections in box: %d, (day: %e) with temp %e\n",
			bm->current_box, bm->dayt, current_temp);

	*/
	/* Temperature influence on recruitment */
	bm->temp_influence = Tcorr;

	/** Parameter corrections **/
	/* Invertebrate parameters */
//	KI_PL = KI_PL_T15 * Tcorr;
//	KI_PS = KI_PS_T15 * Tcorr;
//	KI_DF = KI_DF_T15 * Tcorr;
//	KI_MA = KI_MA_T15 * Tcorr;
//	KI_SG = KI_SG_T15 * Tcorr;
//	KI_MB = KI_SG_T15 * Tcorr;
    
    
    for(guild = 0; guild < bm->K_num_tot_sp; guild++)   {
        if(FunctGroupArray[guild].isVertebrate == FALSE &&
            (FunctGroupArray[guild].invert_type == PHYTOBEN ||  
                FunctGroupArray[guild].invert_type == LG_PHY || 
                FunctGroupArray[guild].invert_type == SM_PHY
                )
                ){
                    FunctGroupArray[guild].invertProps->KI = FunctGroupArray[guild].invertProps->KI_T15 * Tcorr;
                }
    }
                    
	
	/*mum_ZM = mum_ZM_T15 * Tcorr;
	mum_ZS = mum_ZS_T15 * Tcorr;
	mum_ZL = mum_ZL_T15 * Tcorr;
	mum_ZG = mum_ZG_T15 * Tcorr;
	mum_CEP = mum_CEP_T15 * Tcorr;
	mum_jCEP = mum_jCEP_T15 * Tcorr;
	mum_PWN = mum_PWN_T15 * Tcorr;
	mum_jPWN = mum_jPWN_T15 * Tcorr;
	mum_BFS = mum_BFS_T15 * Tcorr;
	mum_BFF = mum_BFF_T15 * Tcorr;
	mum_BFD = mum_BFD_T15 * Tcorr;
	mum_BO = mum_BO_T15 * Tcorr;
	mum_BD = mum_BD_T15 * Tcorr;
	mum_BC = mum_BC_T15 * Tcorr;
	mum_BG = mum_BG_T15 * Tcorr;
	mum_BMS = mum_BMS_T15 * Tcorr;
	mum_BML = mum_BML_T15 * Tcorr;
	mum_BMD = mum_BMD_T15 * Tcorr;
	mum_PB = mum_PB_T15 * Tcorr;
	mum_BB = mum_BB_T15 * Tcorr; 
	mum_PL = mum_PL_T15 * Tcorr;
	mum_PS = mum_PS_T15 * Tcorr;
	mum_DF = mum_DF_T15 * Tcorr;
	mum_MB = mum_MB_T15 * Tcorr;
	mum_MA = mum_MA_T15 * Tcorr;
	mum_SG = mum_SG_T15 * Tcorr;*/

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)	{
			if(FunctGroupArray[guild].isVertebrate == FALSE && 
			(
				FunctGroupArray[guild].isGrazer == TRUE || 
				FunctGroupArray[guild].invert_type == PHYTOBEN ||  
				FunctGroupArray[guild].invert_type == LG_PHY || 
				FunctGroupArray[guild].invert_type == SM_PHY
			)
			)
		{
			FunctGroupArray[guild].invertProps->SP_C = FunctGroupArray[guild].invertProps->C_T15 * Tcorr;
			FunctGroupArray[guild].invertProps->mum = FunctGroupArray[guild].invertProps->mum_T15 * Tcorr;
		}
	}


	/*C_DF = C_DF_T15 * Tcorr;
	C_ZM = C_ZM_T15 * Tcorr;
	C_ZS = C_ZS_T15 * Tcorr;
	C_BFS = C_BFS_T15 * Tcorr;
	C_BFF = C_BFF_T15 * Tcorr;
	C_BFD = C_BFD_T15 * Tcorr;
	C_ZL = C_ZL_T15 * Tcorr;
	C_ZG = C_ZG_T15 * Tcorr;
	C_BO = C_BO_T15 * Tcorr;
	C_BD = C_BD_T15 * Tcorr;
	C_BC = C_BC_T15 * Tcorr;
	C_BG = C_BG_T15 * Tcorr;
	C_BMS = C_BMS_T15 * Tcorr;
	C_BML = C_BML_T15 * Tcorr;
	C_BMD = C_BMD_T15 * Tcorr;
	C_CEP = C_CEP_T15 * Tcorr;
	C_jCEP = C_jCEP_T15 * Tcorr;
	C_PWN = C_PWN_T15 * Tcorr;
	C_jPWN = C_jPWN_T15 * Tcorr;*/

	/* Invertebrate mortality */
	FunctGroupArray[MAguild_id].invertProps->mS = mS_MA_T15 * Tcorr;
	FunctGroupArray[SGguild_id].invertProps->mS = mS_SG_T15 * Tcorr;

	for(sp=CEPguild_id; sp<DLguild_id; sp++){
		bm->SP_prms[sp][mL_id] = bm->SP_prms[sp][mL_T15_id] * Tcorr; 
		bm->SP_prms[sp][mQ_id] = bm->SP_prms[sp][mQ_T15_id] * Tcorr; 
		bm->SP_prms[sp][jmL_id] = bm->SP_prms[sp][jmL_T15_id] * Tcorr; 
		bm->SP_prms[sp][jmQ_id] = bm->SP_prms[sp][jmQ_T15_id] * Tcorr; 
	}

	/* Update juvenile prawns and cephalopods */
	bm->SP_prms[jCEPguild_id][jmL_id] = bm->SP_prms[jCEPguild_id][jmL_T15_id] * Tcorr; 
	bm->SP_prms[jCEPguild_id][jmQ_id] = bm->SP_prms[jCEPguild_id][jmQ_T15_id] * Tcorr; 
	bm->SP_prms[jPWNguild_id][jmL_id] = bm->SP_prms[jPWNguild_id][jmL_T15_id] * Tcorr; 
	bm->SP_prms[jPWNguild_id][jmQ_id] = bm->SP_prms[jPWNguild_id][jmQ_T15_id] * Tcorr; 
	
	/* Vertebrate parameters */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		bm->SP_prms[sp][mL_id] = bm->SP_prms[sp][mL_T15_id] * Tcorr; 
		bm->SP_prms[sp][mQ_id] = bm->SP_prms[sp][mQ_T15_id] * Tcorr; 
		bm->SP_prms[sp][jmL_id] = bm->SP_prms[sp][jmL_T15_id] * Tcorr; 
		bm->SP_prms[sp][jmQ_id] = bm->SP_prms[sp][jmQ_T15_id] * Tcorr; 
		bm->SP_prms[sp][vla_id] = bm->SP_prms[sp][vla_T15_id] * Tcorr; 
		
		sp_q10eff = (int)bm->SP_prms[sp][flagq10eff_id];
		if(sp_q10eff == 1){
			bm->SP_prms[sp][E1_id] = bm->SP_prms[sp][E1orig_id] * Tcorr; 
			bm->SP_prms[sp][E2_id] = bm->SP_prms[sp][E2orig_id] * Tcorr; 
			bm->SP_prms[sp][E3_id] = bm->SP_prms[sp][E3orig_id] * Tcorr; 
			bm->SP_prms[sp][E4_id] = bm->SP_prms[sp][E4orig_id] * Tcorr; 
		} else if(sp_q10eff == 2) {
			bm->SP_prms[sp][E1_id] = bm->SP_prms[sp][E1orig_id] / Tcorr; 
			bm->SP_prms[sp][E2_id] = bm->SP_prms[sp][E2orig_id] / Tcorr; 
			bm->SP_prms[sp][E3_id] = bm->SP_prms[sp][E3orig_id] / Tcorr; 
			bm->SP_prms[sp][E4_id] = bm->SP_prms[sp][E4orig_id] / Tcorr; 
		} 
	}

	/* Physical parameters */
	r_DL  = r_DL_T15 * Tcorr;
	r_DC  = r_DC_T15 * Tcorr;
	r_DR  = r_DR_T15 * Tcorr;
	r_DON = r_DON_T15 * Tcorr;
	r_DSi = r_DSi_T15 * Tcorr;

	K_nit = K_nit_T15 * Tcorr;

	R_0  = R_0_T15;
	R_D  = R_D_T15;

    return;
}
