/**************************************************************************//**
 \file
 \brief C file for process subroutines for south east ecological model
 \ingroup atecology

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

 16-08-2009 Bec Gorton
 Added support to calculate temperature correction value for each functional
 group separately. A new species parameter is read in from the input biology file and stored
 in the q10_id slot in the speciesParams array. This is used in the tcorr calulation. The tcorr value
 for each functional group is stored in the FunctGroupArray structure - this value is used in the
 reproduction calculations if the species reproduction corrected for temperature.

 05-05-2010 Bec Gorton
 Added code for Gary Griffiths new temperature correction algorithm. See the wiki
 for information about how this works.

 10-05-2010 Bec Gorton
 Added the Scale_Linear_Mortality function to scale the linear mortality values.

 14-05-2012 Beth Fulton
 Added stuff for Savina seagrass model - including totagepop so can get age structured overall output

 19-06-2012 Beth Fulton
 Made temp_coefftA a species specific parameter not a global

 31=08-2012 - adjusted the temperature model based on Griffith, had the scalar outside the exp(), which was wrong.
 Had reversed current_temp vs coefficient in pow() in step 1 too, but reversed it as was correct originally.
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include "atbiology.h"

static void Scale_Cohort_Linear_Mortality(MSEBoxModel *bm, FILE *llogfp,
		int speciesIndex, int ageClass, int boxID) {
	int mL_scale_index = -1;
	double environScaler, scalingFactor, scaledmL;
	double *mL;

	if (ageClass == juv_id) {
		mL = &bm->SP_prms[speciesIndex][jmL_id];
		mL_scale_index = bm->SP_prms[speciesIndex][jmL_scale_id];
	} else {
		mL = &bm->SP_prms[speciesIndex][mL_id];
		mL_scale_index = bm->SP_prms[speciesIndex][mL_scale_id];
	}

	/* Apply environmental forcing to this group */
	if (mL_scale_index != -1) {
		environScaler = tsEval(bm->tslinearMort, mL_scale_index, bm->t);

		//if((bm->dayt > bm->checkstart) && (environScaler != 1.0)){
		if((bm->dayt > bm->checkstart) && (bm->debug == debug_mL)){
			fprintf(
					llogfp,
					"%.10g: Environmental Scaling %s:%d in box %d linear Mort. Original value = %e, scaling factor = %e, scaled ml = %e, mL_scale_index = %d\n",
					bm->t / 86400.0, FunctGroupArray[speciesIndex].groupCode,
					ageClass, boxID, *mL, environScaler, (*mL * environScaler),
					mL_scale_index);
		}
		*mL = *mL * environScaler;
	}

	/* Now get the scaling factor to apply */
	if (numMortChanges[speciesIndex][ageClass][boxID] > 0) {
		scalingFactor = Get_Accumulative_Change_Scale(bm,
				numMortChanges[speciesIndex][ageClass][boxID],
				LinearMortChange[speciesIndex][ageClass][boxID]);

		scaledmL = *mL * scalingFactor;
		/*if (bm->debug == clam_debug) {
			fprintf(
					llogfp,
					"Scaling %s:%d in box %d linear Mort. Original value = %e, scaling factor = %e, scaled ml = %e\n",
					FunctGroupArray[speciesIndex].groupCode, ageClass, boxID,
					*mL, scalingFactor, scaledmL);
		}
		*/
		*mL = scaledmL;
	}
}
/**
 * \brief Scale the linear mortality based on either values in the LinearMortChange array or values
 * in the time series ts file.
 *
 *
 */
static void Scale_Linear_Mortality(MSEBoxModel *bm, FILE *llogfp, int boxID) {
	int speciesIndex;

	/* Now also allow for other factors that effect mortality such as changes due to environmental forcing
	 * and any changes specified in the change array
	 */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

		if (FunctGroupArray[speciesIndex].groupType == BIOMASS) {
			Scale_Cohort_Linear_Mortality(bm, llogfp, speciesIndex, adult_id,
					boxID);
		} else {
			Scale_Cohort_Linear_Mortality(bm, llogfp, speciesIndex, juv_id,
					boxID);
			Scale_Cohort_Linear_Mortality(bm, llogfp, speciesIndex, adult_id,
					boxID);
		}
	}

}
/**************************************************************************//**
 * \brief Computing temperature sensitive parameters based on time
 *
 *****************************************************************************/

void ParameterQ10(MSEBoxModel *bm, Box *pBox, double dayt, int numwclayer,
		double cdepth, int clayer, double midpoint, int flagmodel, FILE *llogfp) {
	int chrt;
	int temp_sensitive_sp = 0, pHsensitive_sp = 0, pH_sensitivity_model = 0;
	int sp = 0, sp_q10eff = 0;
	double current_temp = 0, Tcorr = 0, current_corr = 0, opt_temp = 0;
	double step1 = 0, step2 = 0;
	double KN_pH = 0, opt_pH = 0, pH_const_A = 0, pH_const_B = 0;
	double Tscalar = 1.0;
	double temp_coefftA = 1.0;
	double pHCorr = 1.0;
	double pHscalar = 1.0;

	current_temp = 15.0;

	/* Get the temperature at this depth */
	TemperatureAtDepth(bm, pBox, dayt, numwclayer, cdepth, clayer, midpoint,
			flagmodel, &current_temp, llogfp);

	/* Calculate the default Tcorr value and current temperature for the species Tcorr calculations*/
	if (bm->flagq10) {
		current_corr = (current_temp - 15.0) / 10.0;
		Tcorr = pow(Q10, current_corr);
	} else
		Tcorr = 1.0;

	/* Get pHCorr value - to apply to the nitrification - from Huesemann et al 2002 */
	if(bm->flagmodelpH != disable_pH)  // For now only assume want this with the pCO2 forced version
		pHCorr = -1.5 + 0.3 * current_PH;

	/**
	 if(verbose)
	 fprintf(llogfp,"Checking for temperature corrections in box: %d, (day: %e) with temp %e\n",
	 bm->current_box, bm->dayt, current_temp);

	 **/
	/* Temperature influence on recruitment */
	bm->temp_influence = Tcorr;

	/* Calculate the TCorr value for each group */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

		//printf("bm->SP_prms[%d][q10_id] = %e\n", sp, bm->SP_prms[sp][q10_id]);
		if (bm->flagq10) {
			/* Now check the type of q10 correction that we are doing for this group */
			if (bm->SP_prms[sp][q10_method_id] > 0) {

				// Equation from Gary G - Tdep_di=log(2)*0.851*(1.066.^T_i).*exp(-((abs(T_i-T_opt_nitzschia)).^3)./1000);
				opt_temp = (double) bm->SP_prms[sp][q10_optimal_temp_id];
				temp_coefftA = (double) bm->SP_prms[sp][temp_coefftA_id];
				step1 = log(2) * temp_coefftA * pow(temp_coefftB, current_temp);
				step2 = exp(-temp_coefftC * (pow(fabs(current_temp - opt_temp), temp_exp) / bm->SP_prms[sp][q10_correction_id]));
				current_corr = current_temp - opt_temp;

				FunctGroupArray[sp].Tcorr = step1 * step2;

				//if((sp == FVD_id) && bm->newmonth)
				//	fprintf(llogfp, "ParameterQ10 - %s box%d-%d Tcorr  = %e, opt_temp = %e, current_temp, = %e, step1 = %e, step2 = %e\n", FunctGroupArray[sp].fullName, bm->current_box, bm->current_layer, FunctGroupArray[sp].Tcorr, opt_temp, current_temp, step1, step2);

			} else {
				FunctGroupArray[sp].Tcorr = pow(bm->SP_prms[sp][q10_id],
						current_corr);

				//if((sp == FVD_id) && bm->newmonth)
				//	fprintf(llogfp, "ParameterQ10 - %s box%d-%d Tcorr  = %e, current_temp, = %e, current_corr = %e, q10 = %e\n",  FunctGroupArray[sp].fullName, bm->current_box, bm->current_layer, FunctGroupArray[sp].Tcorr, current_temp, current_corr, bm->SP_prms[sp][q10_id]);

			}
		} else {
			FunctGroupArray[sp].Tcorr = 1.0;
		}

	/** pH Scalar **/
		pH_sensitivity_model = (int) (bm->SP_prms[sp][pHsensitive_model_id]);
		switch(pH_sensitivity_model){
		case no_pH_effect_id:
			FunctGroupArray[sp].pHCorr = 1.0;
			break;
		case monod_pH_id:
			pH_const_A = bm->SP_prms[sp][pH_constA_id];
			pH_const_B = bm->SP_prms[sp][pH_constB_id];
			KN_pH = bm->SP_prms[sp][KN_pH_id];
			if(current_PH < pH_const_A)
				step1 = 0.0;
			else
				step1 = pH_const_B * (current_PH - pH_const_A) / ((KN_pH - pH_const_A) + (current_PH - pH_const_A));

			FunctGroupArray[sp].pHCorr = step1;
			break;
		case nonlin_pH_id:
			// Equation from Hinga
			opt_pH = bm->SP_prms[sp][optimal_pH_id];
			pH_const_A = bm->SP_prms[sp][pH_constA_id];
			pH_const_B = bm->SP_prms[sp][pH_constB_id];
			step1 = log10(2) * pH_const_A * pow(pH_const_B,current_PH);
			step2 = exp(-1.0 * (pow(fabs(current_PH - opt_pH), 3.0) / bm->SP_prms[sp][pH_correction_id]));
			FunctGroupArray[sp].pHCorr = step1 * step2;
			break;
		case lin_pH_id:
			// Equation based on meta-analysis results of acidification
			pH_const_A = bm->SP_prms[sp][pH_constA_id];
			pH_const_B = bm->SP_prms[sp][pH_constB_id];
			FunctGroupArray[sp].pHCorr = pH_const_A + current_PH * pH_const_B;
			break;
		default:
			quit("No such pH model type (%d vs monod: %d, nonlinear: %d or linear: %d)\n", pH_sensitivity_model, monod_pH_id, nonlin_pH_id, lin_pH_id);
			break;
		}

		// Always has to be non-negative, but don't make it zero as have to divide by it
		if((FunctGroupArray[sp].pHCorr < 0.0) || (!FunctGroupArray[sp].pHCorr))
			FunctGroupArray[sp].pHCorr = small_num;

		// Check if growth or non-predation mortality effected
		pHsensitive_sp = (int) (bm->SP_prms[sp][flagsensitive_id]);
		if(pHsensitive_sp) {
			pHscalar = FunctGroupArray[sp].pHCorr;
		} else {
			pHscalar = 1.0;
		}

		//printf("Time: %e, box:%d, layer: %d, %s has pHscalar: %e\n", bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[sp], pHscalar);

	/** Parameter corrections **/
	/* Invertebrate parameters */
		if (FunctGroupArray[sp].isVertebrate == FALSE
				&& (FunctGroupArray[sp].invert_type == PHYTOBEN
						|| FunctGroupArray[sp].invert_type == LG_PHY
						|| FunctGroupArray[sp].invert_type == SM_PHY)) {
			FunctGroupArray[sp].invertProps->KI
					= FunctGroupArray[sp].invertProps->KI_T15
							* FunctGroupArray[sp].Tcorr * pHscalar;
			FunctGroupArray[sp].invertProps->KI_L
					= FunctGroupArray[sp].invertProps->KI_L_T15
							* FunctGroupArray[sp].Tcorr * pHscalar;
		}

		if (FunctGroupArray[sp].isVertebrate == FALSE
				&& (FunctGroupArray[sp].isGrazer == TRUE
						|| FunctGroupArray[sp].invert_type == PHYTOBEN
						|| FunctGroupArray[sp].invert_type == LG_PHY
						|| FunctGroupArray[sp].invert_type == SM_PHY)) {
			FunctGroupArray[sp].invertProps->SP_C
					= FunctGroupArray[sp].invertProps->C_T15
							* FunctGroupArray[sp].Tcorr * pHscalar;
			FunctGroupArray[sp].invertProps->mum
					= FunctGroupArray[sp].invertProps->mum_T15
							* FunctGroupArray[sp].Tcorr * pHscalar;
			FunctGroupArray[sp].invertProps->mumEpi
					= FunctGroupArray[sp].invertProps->mumEpi_T15
							* FunctGroupArray[sp].Tcorr * pHscalar;
		}

	/* Mortality values */
		bm->SP_prms[sp][mL_id] = bm->SP_prms[sp][mL_T15_id]
				* FunctGroupArray[sp].Tcorr * (1.0 / pHscalar);
		bm->SP_prms[sp][mQ_id] = bm->SP_prms[sp][mQ_T15_id]
				* FunctGroupArray[sp].Tcorr * (1.0 / pHscalar);

		bm->SP_prms[sp][jmL_id] = bm->SP_prms[sp][jmL_T15_id]
				* FunctGroupArray[sp].Tcorr * (1.0 / pHscalar);
		bm->SP_prms[sp][jmQ_id] = bm->SP_prms[sp][jmQ_T15_id]
				* FunctGroupArray[sp].Tcorr * (1.0 / pHscalar);

		bm->SP_prms[sp][mL3_id] = bm->SP_prms[sp][mL3_T15_id]
				* FunctGroupArray[sp].Tcorr * (1.0 / pHscalar);

		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			bm->SP_prms[sp][vla_id] = bm->SP_prms[sp][vla_T15_id]
					* FunctGroupArray[sp].Tcorr * pHscalar;

			/* Efficiencies */
			sp_q10eff = (int) bm->SP_prms[sp][flagq10eff_id];
			if((FunctGroupArray[sp].Tcorr * pHscalar) < 1.0)
				Tscalar = FunctGroupArray[sp].Tcorr * pHscalar;
			else
				Tscalar = 1.0 / (FunctGroupArray[sp].Tcorr * pHscalar);

			if ((sp_q10eff == 1) && (current_corr < 0.0)) {
				bm->SP_prms[sp][E1_id] = bm->SP_prms[sp][E1orig_id] * Tscalar;
				bm->SP_prms[sp][E2_id] = bm->SP_prms[sp][E2orig_id] * Tscalar;
				bm->SP_prms[sp][E3_id] = bm->SP_prms[sp][E3orig_id] * Tscalar;
				bm->SP_prms[sp][E4_id] = bm->SP_prms[sp][E4orig_id] * Tscalar;
			} else if ((sp_q10eff == 2) && (current_corr > 0.0)) {
				bm->SP_prms[sp][E1_id] = bm->SP_prms[sp][E1orig_id] * Tscalar;
				bm->SP_prms[sp][E2_id] = bm->SP_prms[sp][E2orig_id] * Tscalar;
				bm->SP_prms[sp][E3_id] = bm->SP_prms[sp][E3orig_id] * Tscalar;
				bm->SP_prms[sp][E4_id] = bm->SP_prms[sp][E4orig_id] * Tscalar;
			}

			temp_sensitive_sp = (int)(bm->SP_prms[sp][flagtempsensitive_id]);
			if(temp_sensitive_sp) {
				if(bm->tsGrowthRateChange != NULL){
					quit("Code can't do this as yet (temperature sensitive species and changing growth rate, contact Atlantis coding team\n");
				}


				for(chrt = 0; chrt < bm->K_num_cohorts; chrt++) {

					/*
					if(sp == FPL_id) {
						fprintf(bm->logFile, "Time: %e, Growth Rate %s:%d starts %e ",
							bm->dayt, FunctGroupArray[sp].groupCode, chrt, bm->scaled_mum_spVERT[sp][chrt]);
					}
					*/

					bm->scaled_C_spVERT[sp][chrt] = bm->C_spVERT[sp][chrt] * FunctGroupArray[sp].Tcorr * pHscalar;
					bm->scaled_mum_spVERT[sp][chrt] = bm->mum_spVERT[sp][chrt] * FunctGroupArray[sp].Tcorr * pHscalar;

					/*
					if(sp == FPL_id) {
						fprintf(bm->logFile, "then Tcorr %e. Final growth rate = %e\n",
							FunctGroupArray[sp].Tcorr, bm->scaled_mum_spVERT[sp][chrt]);
					}
					*/
				}
			} else {
				for(chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
					bm->scaled_C_spVERT[sp][chrt] = bm->C_spVERT[sp][chrt];
				}
			}

		}

		/**
		if((sp == FPL_id) && bm->newmonth)
			fprintf(llogfp, "ParameterQ10 - %s box%d-%d Tcorr: %e, mL = %e, jmL = %e, mQ = %e, jmQ = %e, E1 = %e, E2 = %e, E3 = %e, E4 = %e\n",  
				FunctGroupArray[sp].fullName, bm->current_box, bm->current_layer, FunctGroupArray[sp].Tcorr, bm->SP_prms[sp][mL_id], bm->SP_prms[sp][jmL_id], bm->SP_prms[sp][mQ_id], bm->SP_prms[sp][jmQ_id], bm->SP_prms[sp][E1_id], bm->SP_prms[sp][E2_id], bm->SP_prms[sp][E3_id], bm->SP_prms[sp][E4_id]);
		**/
	}
	// Additional special mortality
	FunctGroupArray[MAguild_id].invertProps->mS = mS_MA_T15
			* FunctGroupArray[MAguild_id].Tcorr * (1.0 / pHscalar);
	FunctGroupArray[SGguild_id].invertProps->mS = mS_SG_T15
			* FunctGroupArray[SGguild_id].Tcorr * (1.0 / pHscalar);

	/* Physical parameters */
	r_DL = r_DL_T15 * Tcorr;
	r_DC = r_DC_T15 * Tcorr;
	r_DR = r_DR_T15 * Tcorr;
	r_DON = r_DON_T15 * Tcorr;
	r_DSi = r_DSi_T15 * Tcorr;

	K_nit = K_nit_T15 * Tcorr * pHCorr;

	R_0 = R_0_T15;
	R_D = R_D_T15;

	/* Now also allow for other factors that effect mortality such as changes due to environmental forcing
	 * and any changes specified in the change array
	 */
	Scale_Linear_Mortality(bm, llogfp, pBox->n);
	return;
}
