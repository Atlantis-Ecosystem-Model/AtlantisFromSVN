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

 ******************************************************************************/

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
	int guild;
	int sp = 0, sp_q10eff = 0;
	double current_temp = 0, Tcorr = 0, current_corr = 0;
	double step1, step2;
	double opt_temp;

	current_temp = 15.0;

	/* get the temperature at this depth */
	TemperatureAtDepth(bm, pBox, dayt, numwclayer, cdepth, clayer, midpoint,
			flagmodel, &current_temp, llogfp);

	/* Calculate the default Tcorr value and current temperature for the species Tcorr calculations*/
	if (bm->flagq10) {

		current_corr = (current_temp - 15.0) / 10.0;
		Tcorr = pow(Q10, current_corr);
	} else
		Tcorr = 1.0;

	/**
	 if(verbose)
	 fprintf(llogfp,"Checking for temperature corrections in box: %d, (day: %e) with temp %e\n",
	 bm->current_box, bm->dayt, current_temp);

	 **/
	/* Temperature influence on recruitment */
	bm->temp_influence = Tcorr;

	/* Calculate the TCorr value for each group */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		//printf("bm->SP_prms[%d][q10_id] = %e\n", guild, bm->SP_prms[guild][q10_id]);
		if (bm->flagq10) {
			/* Now check the type of q10 correction that we are doing for this group */
			if (bm->SP_prms[guild][q10_method_id] > 0) {

				// Equation from Gary G - Tdep_di=log(2)*0.851*(1.066.^T_i).*exp(-((abs(T_i-T_opt_nitzschia)).^3)./1000);
				opt_temp = (double) bm->SP_prms[guild][q10_optimal_temp_id];
				step1 = log(2) * 0.851 * pow(1.066, current_temp);
				step2 = exp(-1.0 * (pow(fabs(current_temp - opt_temp), 3.0))
						/ bm->SP_prms[guild][q10_correction_id]);

				FunctGroupArray[guild].Tcorr = step1 * step2;

				//fprintf(llogfp, "ParameterQ10 - opt_temp = %e, current_temp, = %e, FunctGroupArray[%d].Tcorr  = %e, step1 = %e, step2 = %e\n",opt_temp, current_temp, guild, FunctGroupArray[guild].Tcorr, step1, step2);

			} else {
				FunctGroupArray[guild].Tcorr = pow(bm->SP_prms[guild][q10_id],
						current_corr);
			}
		} else {
			FunctGroupArray[guild].Tcorr = 1.0;
		}
	}

	/** Parameter corrections **/
	/* Invertebrate parameters */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE
				&& (FunctGroupArray[guild].invert_type == PHYTOBEN
						|| FunctGroupArray[guild].invert_type == LG_PHY
						|| FunctGroupArray[guild].invert_type == SM_PHY)) {
			FunctGroupArray[guild].invertProps->KI
					= FunctGroupArray[guild].invertProps->KI_T15
							* FunctGroupArray[guild].Tcorr;
			FunctGroupArray[guild].invertProps->KIepi
					= FunctGroupArray[guild].invertProps->KIepi_T15
							* FunctGroupArray[guild].Tcorr;

		}
	}

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE
				&& (FunctGroupArray[guild].isGrazer == TRUE
						|| FunctGroupArray[guild].invert_type == PHYTOBEN
						|| FunctGroupArray[guild].invert_type == LG_PHY
						|| FunctGroupArray[guild].invert_type == SM_PHY)) {
			FunctGroupArray[guild].invertProps->SP_C
					= FunctGroupArray[guild].invertProps->C_T15
							* FunctGroupArray[guild].Tcorr;
			FunctGroupArray[guild].invertProps->mum
					= FunctGroupArray[guild].invertProps->mum_T15
							* FunctGroupArray[guild].Tcorr;
			FunctGroupArray[guild].invertProps->mumEpi
					= FunctGroupArray[guild].invertProps->mumEpi_T15
							* FunctGroupArray[guild].Tcorr;
			FunctGroupArray[guild].invertProps->mumRoot
					= FunctGroupArray[guild].invertProps->mumRoot_T15
							* FunctGroupArray[guild].Tcorr;
		}
	}

	/* Mortality values */
	FunctGroupArray[MAguild_id].invertProps->mS = mS_MA_T15
			* FunctGroupArray[MAguild_id].Tcorr;
	FunctGroupArray[SGguild_id].invertProps->mS = mS_SG_T15
			* FunctGroupArray[SGguild_id].Tcorr;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		bm->SP_prms[sp][mL_id] = bm->SP_prms[sp][mL_T15_id]
				* FunctGroupArray[sp].Tcorr;
		bm->SP_prms[sp][mQ_id] = bm->SP_prms[sp][mQ_T15_id]
				* FunctGroupArray[sp].Tcorr;

		bm->SP_prms[sp][jmL_id] = bm->SP_prms[sp][jmL_T15_id]
				* FunctGroupArray[sp].Tcorr;
		bm->SP_prms[sp][jmQ_id] = bm->SP_prms[sp][jmQ_T15_id]
				* FunctGroupArray[sp].Tcorr;

		bm->SP_prms[sp][mL3_id] = bm->SP_prms[sp][mL3_T15_id]
				* FunctGroupArray[sp].Tcorr;

		if (FunctGroupArray[sp].isVertebrate == TRUE) {

			bm->SP_prms[sp][vla_id] = bm->SP_prms[sp][vla_T15_id]
					* FunctGroupArray[sp].Tcorr;

			sp_q10eff = (int) bm->SP_prms[sp][flagq10eff_id];
			if (sp_q10eff == 1) {
				bm->SP_prms[sp][E1_id] = bm->SP_prms[sp][E1orig_id]
						* FunctGroupArray[sp].Tcorr;
				bm->SP_prms[sp][E2_id] = bm->SP_prms[sp][E2orig_id]
						* FunctGroupArray[sp].Tcorr;
				bm->SP_prms[sp][E3_id] = bm->SP_prms[sp][E3orig_id]
						* FunctGroupArray[sp].Tcorr;
				bm->SP_prms[sp][E4_id] = bm->SP_prms[sp][E4orig_id]
						* FunctGroupArray[sp].Tcorr;
			} else if (sp_q10eff == 2) {
				bm->SP_prms[sp][E1_id] = bm->SP_prms[sp][E1orig_id]
						/ FunctGroupArray[sp].Tcorr;
				bm->SP_prms[sp][E2_id] = bm->SP_prms[sp][E2orig_id]
						/ FunctGroupArray[sp].Tcorr;
				bm->SP_prms[sp][E3_id] = bm->SP_prms[sp][E3orig_id]
						/ FunctGroupArray[sp].Tcorr;
				bm->SP_prms[sp][E4_id] = bm->SP_prms[sp][E4orig_id]
						/ FunctGroupArray[sp].Tcorr;
			}
		}

	}

	/* Physical parameters */
	r_DL = r_DL_T15 * Tcorr;
	r_DC = r_DC_T15 * Tcorr;
	r_DR = r_DR_T15 * Tcorr;
	r_DON = r_DON_T15 * Tcorr;
	r_DSi = r_DSi_T15 * Tcorr;

	K_nit = K_nit_T15 * Tcorr;

	R_0 = R_0_T15;
	R_D = R_D_T15;

	/* Now also allow for other factors that effect mortality such as changes due to environmental forcing
	 * and any changes specified in the change array
	 */
	Scale_Linear_Mortality(bm, llogfp, pBox->n);
	return;
}
