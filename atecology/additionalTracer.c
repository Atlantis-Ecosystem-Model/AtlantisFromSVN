/*
 * additionalTracer.c
 *
 *  Created on: Jul 30, 2012
 *      Author: bec
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "string.h"
#include "atecology.h"

static void Update_Ratio_Tracers(MSEBoxModel *bm, int tracerIndex);


/*
 * 	Allocate the atomic ratio structure.
 *
 * 	Also sets up the names of the additional tracers for debugging purposes.
 *
 *
 */
void Ecology_Initialise_Atomic_Info(MSEBoxModel *bm){
	bm->atomicRatioInfo = (AtomicRatioStructure *)malloc(sizeof(AtomicRatioStructure));

	bm->atomicRatioInfo->atomicName = (char **) c_alloc2d(25, num_atomic_id);
	bm->atomicRatioInfo->C_decomp = 0;
	bm->atomicRatioInfo->C_trans = 0;
	bm->atomicRatioInfo->C_respiration = 0;
	bm->atomicRatioInfo->RTOP = 0;
	bm->atomicRatioInfo->PCM_respiration = 0;
	bm->atomicRatioInfo->TOP_respiration = 0;
	bm->atomicRatioInfo->PCM_excretion = 0;
	bm->atomicRatioInfo->TOP_excretion = 0;
	bm->atomicRatioInfo->P_trans = 0;
	bm->atomicRatioInfo->TOP_death = 0;
	bm->atomicRatioInfo->K_Lc = 0;

	sprintf(bm->atomicRatioInfo->atomicName[p_id], "Phosphorus");
	sprintf(bm->atomicRatioInfo->atomicName[c_id], "Carbon");
}

/**
 * Free up the atomic info structure. Called on model shutdown.
 *
 */
void Ecology_Free_Atomic_Info(MSEBoxModel *bm){

	c_free2d(bm->atomicRatioInfo->atomicName);
	free(bm->atomicRatioInfo);
}

/**
 *  Calculate P uptake in phytoplankton.
 *
 *	dPSA(l)/dt = boundary contribution + net uptake - gross production.
 *
 *	where:
 *	net uptake = R1PM(l) * FT(l) * FL(l) (0.322 x 10^-4) (moles P/mg P) * ( 1/(1 + PK1(l)*PCA(l)) - 1 / (1 + PK1(l)*PCM(l)))
 *
 *	gross production = PSA(l) * SPGR(l)
 *
 *	boundary contribution = Q/V * ABD(l) (PSABD(l) - PSA(l) ) / A(l) - handled by hydro code.
 *
 *
 *	where R1PM(l) = max phosphorus uptake rate per day = value per group.
 *		  FT(l) = temp limitation
 *		  FL(l) = light limitation
 *		  PK1(l) = affinity coefficient for phosphorus uptake mechanism in liter.mole. - value per group.
 *		  PCA(l) = intracellular available phosphorus concentrations
 *		  		= PSA/CONCP
 *		  		where CONCP = value per group.
 *		  PCM(l) = concentration of phosphorus in water column in moles/L.
 *
 *		  SPGR(l) = phytoplankton specific growth rate per day.
 *		  PSA = current cell concentration.
 *
 *	Really need to be calculating the flux in the ratio of P:N.
 *
 **/
double Calculate_Phosphorus_Uptake(MSEBoxModel *bm, int guild, double hN_sp, double hI_sp, double PCM, double PRatio, double biomass) {

	double PSA, PCA;
	double production, uptake, flux;

	/* Calculate the existing amount of phosphorus, value calculated is P in mg/m^3. */
	PSA = PRatio * biomass;

	/* intracellular available phosphorus concentrations - this might not be right.*/
	PCA = (PSA * 0.25e6) / FunctGroupArray[guild].speciesParams[P_concp_id];
	PCA = (PSA ) / FunctGroupArray[guild].speciesParams[P_concp_id];

	/* Calculate gross production - TODO: may need to add the ability to have multiple genetypes here */
	production = PSA * FunctGroupArray[guild].mum[0] * hN_sp * hI_sp * eddy_strength * bm->eddy_scale;	/* Maybe this should be max growth rate */

	/* Calculate uptake */
	uptake = FunctGroupArray[guild].speciesParams[P_max_uptake_id] * hN_sp * hI_sp * (0.322e-4)
			* ((1.0 / (1.0 + FunctGroupArray[guild].speciesParams[P_uptake_scale_id] * PCA))
					- (1.0 / (1.0 + FunctGroupArray[guild].speciesParams[P_uptake_scale_id] * PCM)));


	/* Calculate the change in the P value */
	flux = uptake - production;

	/* Store change in P value - will be used in Integrate_Ratio_Tracers to calculate the new ratio */
	FunctGroupArray[guild].addRatioFluxes[0][p_id] = flux;///(biomass + small_num);

	if ((bm->debug == debug_atomic)
			&& (bm->dayt >= bm->checkstart)
			&& (bm->dayt < bm->checkstop)
			&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
			&& (guild == bm->which_check)){
		fprintf(bm->logFile, "%d:%d, it_count = %d, - %s PSA = %e, PCA = %e, PRatio = %e, uptake = %e, prod = %e, Pflux = %e, biomass = %e, hN_sp = %e, hI_sp = %e, eddy_strength = %e, eddy_scale = %e \n",
				bm->current_box, bm->current_layer, it_count, FunctGroupArray[guild].groupCode,
				PSA, PCA, PRatio, uptake, production, flux, biomass, hN_sp, hI_sp, eddy_strength, bm->eddy_scale);
	}

	/* Save the uptake value for later */
	FunctGroupArray[guild].uptakeP = uptake;

	return uptake;
}


/**
 *  Calculate C uptake in phytoplankton.
 *
 *	Using same formulation as that used for P.
 *
 **/
double Calculate_Carbon_Uptake(MSEBoxModel *bm, int guild, double hN_sp, double hI_sp, double CCM, double CRatio, double biomass) {

	double CSA, CCA;
	double production, uptake, flux;

	/* Calculate the existing amount of carbon, value calculated is C in mg/m^3. */
	CSA = CRatio * biomass;

	/* intracellular available carbon concentrations - this might not be right.*/
	CCA = (CSA * 0.25e6) / FunctGroupArray[guild].speciesParams[C_concp_id];
	CCA = (CSA ) / FunctGroupArray[guild].speciesParams[C_concp_id];

	/* Calculate gross production - TODO: may need to add the ability to have multiple genetypes here*/
	production = CCA * FunctGroupArray[guild].mum[0] * hN_sp * hI_sp * eddy_strength * bm->eddy_scale;	/* Maybe this should be max growth rate */

	/* Calculate uptake */
	uptake = FunctGroupArray[guild].speciesParams[C_max_uptake_id] * hN_sp * hI_sp * (0.322e-4)
			* ((1.0 / (1.0 + FunctGroupArray[guild].speciesParams[C_uptake_scale_id] * CCA))
					- (1.0 / (1.0 + FunctGroupArray[guild].speciesParams[C_uptake_scale_id] * CCM)));


	/* Calculate the change in the C value */
	flux = uptake - production;

	/* Store change in C value - will be used in Integrate_Ratio_Tracers to calculate the new ratio */
	FunctGroupArray[guild].addRatioFluxes[0][c_id] = flux;

	if ((bm->debug == debug_atomic)
			&& (bm->dayt >= bm->checkstart)
			&& (bm->dayt < bm->checkstop)
			&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
			&& (guild == bm->which_check)){
		fprintf(bm->logFile, "%d:%d, it_count = %d, - %s CSA = %e, CCA = %e, CRatio = %e, uptake = %e, prod = %e, Cflux = %e, biomass = %e, hN_sp = %e, hI_sp = %e, eddy_strength = %e, eddy_scale = %e \n",
				bm->current_box, bm->current_layer, it_count, FunctGroupArray[guild].groupCode,
				CSA, CCA, CRatio, uptake, production, flux, biomass, hN_sp, hI_sp, eddy_strength, bm->eddy_scale);
	}

	/* Save the uptake value for later */
	FunctGroupArray[guild].uptakeC = uptake;

	return uptake;
}

/**
 * 	Respiration of Phosphorus
 *
 *  = sum over each phytoplankton
 *
 *  	A * (PSA - PSAMIN) * RRESP * 1.08 ^(T - 20)
 *
 *
 * 	where
 * 		PSA = actual total phosphorus in phytoplankton cells in moles / mg dry weight.
 * 		PSAMIN = minimum quota of phosphorus in phytoplankton cells in moles / mg dry weight.
 * 		RRESP = photoplankton respiration rate in day-1.
 * 		T = temperature in deg C
 * 		A = phytoplankton concentration in mg dry wt/L
 *
 * 		1L = 1000m^3.
 *
 */
static int Calculate_Phosphorus_Respiration(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, double *PCM_respiration, double *TOP_respiration) {

	int sp;
	double PSA, PRatio, biomass, PSAMIN;
	double *tracerArray = getTracerArray(boxLayerInfo, habitatType);
	double resp, RRESP, top_resp;
	double T, Tcorr;

	PRatio = -1;

	resp = 0, top_resp = 0;

	T = tracerArray[Temp_i];
	Tcorr = pow(1.08, T - 20);

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			if(FunctGroupArray[sp].isPrimaryProducer == TRUE){

				biomass = tracerArray[FunctGroupArray[sp].totNTracers[main_biomass_id]];
				PRatio = tracerArray[FunctGroupArray[sp].addRatioTracers[0][p_id]];

				/* Calculate the existing amount of phosphorus */
				PSA = PRatio * biomass; /* amount in mg/m^3 */

				PSAMIN = FunctGroupArray[sp].speciesParams[Psa_min_id];

				/* Respiration rate per second */
				RRESP = FunctGroupArray[sp].speciesParams[phyto_resp_rate_id];

				resp += (biomass * (PSA - PSAMIN) * RRESP * Tcorr) * 1/1000.0;

				/*
				//if(strcmp(FunctGroupArray[sp].groupCode, "PL") == 0 &&
						if(bm->current_box == 5 && bm->current_layer == 5){
					fprintf(bm->logFile, "%s - resp = %e, biomass = %e, PRatio= %e, PSA= %e, PSAMIN= %e, RRESP= %e, Tcorr = %e\n",
						FunctGroupArray[sp].groupCode, resp, biomass, PRatio, PSA, PSAMIN,RRESP, Tcorr);
				}*/
				top_resp += (biomass * PSAMIN * RRESP * Tcorr) * 1/1000.0;
			}
		}
	}

	*PCM_respiration = resp;
	*TOP_respiration = top_resp;

	return 0;
}

/**
 * Carbon Respiration..
 *
 *	Not at all sure about this.
 *
 *
 */

static int Calculate_Carbon_Respiration(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, double *C_respiration) {

	int sp;
	double PSA, PRatio, biomass, PSAMIN;
	double *tracerArray = getTracerArray(boxLayerInfo, habitatType);
	double resp, RRESP;
	double T, Tcorr;

	PRatio = -1;

	resp = 0;

	T = tracerArray[Temp_i];
	Tcorr = pow(1.08, T - 20);

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE) {
			if(FunctGroupArray[sp].isPrimaryProducer == TRUE){

				biomass = tracerArray[FunctGroupArray[sp].totNTracers[main_biomass_id]];
				PRatio = tracerArray[FunctGroupArray[sp].addRatioTracers[0][c_id]];

				/* Calculate the existing amount of Carbon */
				PSA = PRatio * biomass; /* amount in mg/m^3 */

				PSAMIN = FunctGroupArray[sp].speciesParams[C_min_id];

				/* Respiration rate per second */
				RRESP = FunctGroupArray[sp].speciesParams[phyto_resp_rate_id];

				resp += (biomass * (PSA - PSAMIN) * RRESP * Tcorr) * 1/1000.0;

				/*
				//if(strcmp(FunctGroupArray[sp].groupCode, "PL") == 0 &&
						if(bm->current_box == 5 && bm->current_layer == 5){
					fprintf(bm->logFile, "%s - resp = %e, biomass = %e, PRatio= %e, PSA= %e, PSAMIN= %e, RRESP= %e, Tcorr = %e\n",
						FunctGroupArray[sp].groupCode, resp, biomass, PRatio, PSA, PSAMIN,RRESP, Tcorr);
				}*/
			}
		}
	}

	*C_respiration = resp;

	return 0;
}


/**
 * 		Decomposition of Phosphorus
 *
 * 	= TCROP * 1.08^(T - 20)  * sum over each phytoplankton ( A * (PSA - PSAMIN) * RLYS
 *
 * 	where
 *
 * 		TCROP = total phytoplankton concentration in mg dry weight/L.
 * 		T = temperature in deg C.
 * 		A = phytoplankton concentration in mg dry weight/L.
 * 		PSA = actual total phosphorus in phytoplankton cells in moles / mg dry weight.
 * 		PSAMIN = minimum quota of phosphorus in phytoplankton cells in moles / mg dry weight.
 * 		RLYS = phytoplankton decomposition rate in liter /mg day.
 *
 */
static int Calculate_Phosphorus_Decomposition(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, double *PCM_decomp, double *TOP_decomp) {

	double decomp;

	decomp = (double)boxLayerInfo->NutsProd[habitatType][P_id];

	*PCM_decomp = decomp;
	*TOP_decomp = 0;

	return 0;

}

static int Calculate_Carbon_Decomposition(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, double *C_decomp) {

	double decomp;

	decomp = (double)boxLayerInfo->NutsProd[habitatType][C_id];

	*C_decomp = decomp;

	return 0;
}

/**
 * 		Transformation of Phosphorus
 *
 *
 * 	= RTOP * TOP * 1.08^(T-20)
 *
 * 	where
 * 		RTOP = rates of transformation from available nutrient forms to available forms in days-1. - input parameter.
 * 		TOP = concentration of unavailable nutrient forms in moles/L.
 * 		T = temperature in deg C.
 */
static int Calculate_Phosphorus_Transformation(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, double *trans) {

	double *tracerArray = getTracerArray(boxLayerInfo, habitatType);
	double RTOP, TOP, T;

	tracerArray = getTracerArray(boxLayerInfo, habitatType);
	T = tracerArray[Temp_i];
	TOP = tracerArray[TOP_i];

	RTOP = bm->atomicRatioInfo->RTOP / 86400.0; /* divide to get rate per second */

	*trans = RTOP * TOP * pow(1.08, T - 20);

	return 0;
}


/**
 * Transfer of Carbon to and from atmosphere.
 *
 *
 *
 *
 *	Reaeration = A_sur * K_lc (CO2_sat - CO2)
 *
 *
 *	Where:
 *
 *	A_sur = surface area m^2
 *	K_lc = carbon exchange rate m/s. Not 100% sure about this.
 *	CO2_sat = CO2 saturation concentration
 *	CO2 = CO2 concentration
 *
 *
 *
 *	where
 *
 *
 *	CO2_sat = 0.286e(-0.0314* T_s) * P_a
 *
 *
 *	where:
 *
 *	T_s = water temperature deg C
 *	P_a = altitude correction factor due to height above sea level - not sure if we know this in Atlantis.
 *
 */
static int Calculate_Carbon_Transformation(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, double *trans) {

	double *tracerArray = getTracerArray(boxLayerInfo, habitatType);
	double P_a, T, CO2_sat,  CO2;
	double A_sur;


	/* If this is the top layer */
	if(bm->current_layer == bm->boxes[bm->current_box].nz){
		T = tracerArray[Temp_i];
		P_a = 1.0;
		A_sur = bm->boxes[bm->current_box].area;

		CO2_sat = 0.286 * exp(-0.0314 * T * P_a);
		CO2 = tracerArray[CO2_i];


		*trans = A_sur * bm->atomicRatioInfo->K_Lc * (CO2_sat - CO2);
	}


	return 0;
}

/**
 * Overall Phosphorus flux equation
 *
 * dPCM/dt = boundary contribution - net uptake + respiration + zooplankton excretion +
 * 				decomposition + transformation + external loading.
 *
 *
 *	This is called after all functional group activities are done.
 *	So eating and dying is all done so can calculate the new ratios of all groups other than primary producers.
 *
 *  Excretion and death are handled elsewhere.
 */

int Calculate_Phosphorus(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType) {

	/*
	if(bm->current_box == 5 && bm->current_layer == 5){
		fprintf(bm->logFile, "\nCalculate_Phosphorus = box:%d:%d, habitatType= %d\n", bm->current_box, bm->current_layer, habitatType);
	}*/

	/* Uptake - already done in phytoplankton calculations */

	/* Respiration */
	Calculate_Phosphorus_Respiration(bm, boxLayerInfo, habitatType, &bm->atomicRatioInfo->PCM_respiration, &bm->atomicRatioInfo->TOP_respiration);

	/* Decomposition */
	Calculate_Phosphorus_Decomposition(bm, boxLayerInfo, habitatType, &bm->atomicRatioInfo->PCM_decomp, &bm->atomicRatioInfo->TOP_decomp);

	/* Transformation */
	Calculate_Phosphorus_Transformation(bm, boxLayerInfo, habitatType, &bm->atomicRatioInfo->P_trans);


	Update_Ratio_Tracers(bm, p_id);

	return 0;
}

/**
 *	Overall Carbon flux calculations.
 *
 *	Called in atecology.c at the end of each water column, sediment or epibenthic layer.
 *
 *
 *
 *
 */
int Calculate_Carbon(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType) {

	Calculate_Carbon_Respiration(bm, boxLayerInfo, habitatType, &bm->atomicRatioInfo->C_respiration);
	Calculate_Carbon_Decomposition(bm, boxLayerInfo, habitatType, &bm->atomicRatioInfo->C_decomp);
	Calculate_Carbon_Transformation(bm, boxLayerInfo, habitatType, &bm->atomicRatioInfo->C_trans);

	/* And finally update the ratios of C for each group */
	Update_Ratio_Tracers(bm, c_id);

	return 0;

}

/**
 *  For each additional tracer we need to work out how the prey eaten will effect the C:N:P ratios of predators.
 *
 *	Returns the weighted ratio of P:N (or C:N - determined by additionTracerIndex value) based on the prey of a group.
 *
 */
static int Calculate_Tracer_Transfer(MSEBoxModel *bm, int guild, int cohort,  int additionTracerIndex, double *tracerProp) {

	int returnValue = 0;


	*tracerProp = small_num;

	if( FunctGroupArray[guild].totalSum[cohort][additionTracerIndex] > 0){
		*tracerProp = FunctGroupArray[guild].weightedRatio[cohort][additionTracerIndex] / FunctGroupArray[guild].totalSum[cohort][additionTracerIndex] ;
		returnValue = 1;
	}

	if(!_finite(*tracerProp) || *tracerProp > 1e8){
		fprintf(bm->logFile, "it_count = %d, %s:%d - tracerProp = %e, totalPrey= %e, weightedRatio = %e\n",
				it_count, FunctGroupArray[guild].groupCode, cohort, *tracerProp,  FunctGroupArray[guild].totalSum[cohort][additionTracerIndex], FunctGroupArray[guild].weightedRatio[cohort][additionTracerIndex]);
		printf("it_count = %d, %s:%d - tracerProp = %e, totalPrey= %e, weightedRatio = %e\n",
						it_count, FunctGroupArray[guild].groupCode, cohort, *tracerProp,  FunctGroupArray[guild].totalSum[cohort][additionTracerIndex],
						FunctGroupArray[guild].weightedRatio[cohort][additionTracerIndex]);
		abort();
	}
	return returnValue;
}
/**
 *  Update the non primary producer ratio values for the additional tracers based on actual amount eaten.
 *
 *  Called by Calculate_Phosphorus() or Calculate_Carbon() which is called each adaptive timestep.
 */

static void Update_Ratio_Tracers(MSEBoxModel *bm, int tracerIndex) {

	int guild, cohort;
	double tracerProp;
	double flux;

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].speciesParams[flag_id]) {
			if (FunctGroupArray[guild].isPrimaryProducer == FALSE){

				if (FunctGroupArray[guild].isOncePerDt == FALSE || (it_count == 1 && FunctGroupArray[guild].isOncePerDt == TRUE)) {

					for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts * FunctGroupArray[guild].numGeneTypes; cohort++){
						/* Should we weight the ratio from eating based on gained weight vs existing weight? */
						/* The weighted ratio of the P:N ratio of prey eaten */
						if( Calculate_Tracer_Transfer(bm, guild, cohort, tracerIndex, &tracerProp) > 0){

							flux = tracerProp;

							if (!(_finite(flux))){
								fprintf(bm->logFile, "flux = %e\n", flux);
								abort();
							}

							FunctGroupArray[guild].addRatioFluxes[cohort][tracerIndex] = flux;

							if ((bm->debug == debug_atomic)
									&& (bm->dayt >= bm->checkstart)
									&& (bm->dayt < bm->checkstop)
									&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
									&& (guild == bm->which_check)){
								fprintf(bm->logFile, "%s:%d in box %d:%d, flux = %e, tracerProp= %e, totalSum = %e\n",
										FunctGroupArray[guild].groupCode, cohort, bm->current_box, bm->current_layer, flux, tracerProp,
										FunctGroupArray[guild].totalSum[cohort][tracerIndex]);
							}
						}

						/* Now zero the weight sum value */
						FunctGroupArray[guild].weightedRatio[cohort][tracerIndex] = 0.0;
						FunctGroupArray[guild].totalSum[cohort][tracerIndex] = 0.0;

						/*if(strcmp(FunctGroupArray[guild].groupCode, "FPS") == 0 ){//&& bm->current_box == 5 && bm->current_layer == 5){
							fprintf(bm->logFile, "flux = %e\n",boxLayerInfo->localWCFlux[FunctGroupArray[guild].addRatioTracers[cohort][tracerIndex]]);
						}*/
					}
				}
			}
		}
	}
}

/**
 * Update_Weighted_Ratios
 *
 * Keeps track of P/C ratio due to consumption or P/C in detritus due to breakdown.
 *
 * These running totals are then used in Update_Ratio_Tracers() to work out the actual flux for this timestep.
 *
 *
 */
_inline void Update_Weighted_Ratios(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, int pred, int predchrt,
		int prey, int preychrt, double eaten, HABITAT_TYPES globalHabitatType){

	double pRatio;
	double *tracerArray = getTracerArray(boxLayerInfo, habitatType);
	double runningRatio ;
	int tracerIndex;

	if(eaten > 0){

		for(tracerIndex = 0; tracerIndex < num_atomic_id; tracerIndex++){
			pRatio = tracerArray[FunctGroupArray[prey].addRatioTracers[preychrt][tracerIndex]];

			/* Add the weighted ratio */
			FunctGroupArray[pred].weightedRatio[predchrt][tracerIndex] += (pRatio * eaten);

			/* Keep track of the total value so we can later work out the final ratio of biomass eaten or broken down */
			FunctGroupArray[pred].totalSum[predchrt][tracerIndex] += (eaten);


			/* Handle global values for later use */
			if (FunctGroupArray[pred].diagTol == 2 && it_count == 1) {
				FunctGroupArray[pred].weightedRatioGlobal[globalHabitatType][predchrt][tracerIndex] += (pRatio * eaten);
				FunctGroupArray[pred].totalSumGlobal[globalHabitatType][predchrt][tracerIndex] += (eaten);
			}

			/* bit of debug clutter */
			if ((bm->debug == debug_atomic)
				&& (bm->dayt >= bm->checkstart)
				&& (bm->dayt < bm->checkstop)
				&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
				&& (pred == bm->which_check)){
				fprintf(bm->logFile, "Predator group %s eating. Prey = %s, prey ratio = %e, eaten= %e\n",
								FunctGroupArray[pred].groupCode, FunctGroupArray[prey].groupCode,pRatio, eaten);

				runningRatio = FunctGroupArray[pred].weightedRatio[predchrt][tracerIndex]/ FunctGroupArray[pred].totalSum[predchrt][tracerIndex];

				fprintf(bm->logFile,"it_count = %d, weightedRatio = %e, totalEaten = %e, runningRatio= %e\n\n",
						it_count, FunctGroupArray[pred].weightedRatio[predchrt][tracerIndex], FunctGroupArray[pred].totalSum[predchrt][tracerIndex], runningRatio);
			}
		}
	}
}

/**
 * 
 * Get the old value for the give tracer.
 * 
 */

static double Get_Old_Tracer_Value(MSEBoxModel *bm, int tracerIndex, HABITAT_TYPES habitat){

	switch(habitat){
	case WC:
		return bm->boxes[bm->current_box].tr[bm->current_layer][tracerIndex];
		break;
	case SED:
		return bm->boxes[bm->current_box].sm.tr[bm->current_layer][tracerIndex];
		break;
	case EPIFAUNA:
		return bm->boxes[bm->current_box].epi[tracerIndex];
		break;
	}
	return 0;
}

/**
 * Called from Adapt_Diff_Method to calculate the new tracer values for the ratio tracers.
 *
 *
 *
 *
 */
void Integrate_Ratio_Variables(MSEBoxModel *bm, double *tracerArray, double *fluxArray, double tsz, double dtsz, HABITAT_TYPES habitat) {

	int sp, cohort, tracerIndex;
	double ratio, elementflux, elementValue, B, Bflux = 0;
	double  oldB, oldRatio;
	double BFluxPercent;
	double newValue;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		Bflux = 0;
		if ((int) (FunctGroupArray[sp].speciesParams[flag_id]) == TRUE	&& (int) (FunctGroupArray[sp].speciesParams[active_id]) == TRUE) {

			if(FunctGroupArray[sp].habitatCoeffs[habitat] > 0){
				if (FunctGroupArray[sp].isOncePerDt == FALSE || (it_count == 1 && FunctGroupArray[sp].isOncePerDt == TRUE)) {
					for(tracerIndex = 0; tracerIndex < num_atomic_id; tracerIndex++){

						if(FunctGroupArray[sp].isPrimaryProducer == TRUE){

							/* Get the new ratio for this group */
							oldRatio = tracerArray[FunctGroupArray[sp].addRatioTracers[0][tracerIndex]];
							oldB = Get_Old_Tracer_Value(bm, FunctGroupArray[sp].totNTracers[0], habitat);

							elementValue = oldRatio * oldB;

							B = tracerArray[FunctGroupArray[sp].totNTracers[0]];

							Bflux =  fluxArray[FunctGroupArray[sp].totNTracers[0]];
							elementflux = FunctGroupArray[sp].addRatioFluxes[0][tracerIndex] ;

							/* Calculate the new ratio */
							ratio = ( elementValue + (elementflux * dtsz)) / (B + small_num);

							newValue = elementValue + (elementflux * dtsz);

							tracerArray[FunctGroupArray[sp].addRatioTracers[0][tracerIndex]] = ratio;

							if ((bm->debug == debug_atomic)
									&& (bm->dayt >= bm->checkstart)
									&& (bm->dayt < bm->checkstop)
									&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
									&& (sp == bm->which_check)){

								fprintf(bm->logFile, "Bflux = %e, B = %e, oldB = %e, blux*T = %e\n", Bflux, B, oldB, oldB + Bflux * dtsz);
								fprintf(bm->logFile, "oldPRatio = %e\n", oldRatio);


								fprintf(bm->logFile, "Element %s, %s, box %d:%d, Ratio = %e, element = %e, (newP = %e), B = %e, flux = %e. Bflux = %e, T = %e\n\n\n",
										bm->atomicRatioInfo->atomicName[tracerIndex], FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, ratio, elementValue, newValue, B, elementflux, Bflux, dtsz);
							}

						}else if (FunctGroupArray[sp].groupType == LAB_DET || FunctGroupArray[sp].groupType == REF_DET){
							B = (tracerArray[FunctGroupArray[sp].totNTracers[0]]);
							Bflux = fluxArray[FunctGroupArray[sp].totNTracers[0]];

							oldRatio = tracerArray[FunctGroupArray[sp].addRatioTracers[0][tracerIndex]];

							BFluxPercent = (Bflux * dtsz)/B;
							elementflux = FunctGroupArray[sp].addRatioFluxes[0][tracerIndex];

							if(fabs(elementflux)> 0){
								ratio = (BFluxPercent * elementflux) + ((1 - BFluxPercent) * oldRatio);
							}else{
								ratio = oldRatio;
							}

							tracerArray[FunctGroupArray[sp].addRatioTracers[0][tracerIndex]] = ratio;

							/*Check the tracers */
							if (!(_finite(tracerArray[FunctGroupArray[sp].addRatioTracers[0][tracerIndex]]))) {
								printf("Integrate_Ratio_Variables tracer is infinite. Group %s, cohort %d, B= %e, elementValue = %e, elementflux= %e, newValue= %e, ratio = %e\n",
										FunctGroupArray[sp].groupCode, 0, B, elementValue, elementflux, newValue, ratio);
								abort();
							}


							if ((bm->debug == debug_atomic) && (bm->dayt >= bm->checkstart)
									&& (bm->dayt < bm->checkstop)
									&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
									&& (sp == bm->which_check)){

								fprintf(bm->logFile, "Element %s, %s in box %d:%d, ratio = %e, BFluxPercent = %e (Bluf = %e, t = %e, B = %e), elementflux = %e, oldRatio= %e\n",
										bm->atomicRatioInfo->atomicName[tracerIndex], FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, ratio, BFluxPercent, Bflux ,
									dtsz, B, elementflux, oldRatio);
							}



						}else{
							for(cohort = 0; cohort < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; cohort++){

								/* Get current biomass value */
								if(FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED){
									B = (tracerArray[FunctGroupArray[sp].structNTracers[cohort]]
									  + tracerArray[FunctGroupArray[sp].resNTracers[cohort]]);

									Bflux = (fluxArray[FunctGroupArray[sp].structNTracers[cohort]]
									  + fluxArray[FunctGroupArray[sp].resNTracers[cohort]]);

									if ((bm->debug == debug_atomic) && (bm->dayt >= bm->checkstart)
											&& (bm->dayt < bm->checkstop)
											&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
											&& (sp == bm->which_check)){
										fprintf(bm->logFile, "structN flux = %e, resN flux = %e, nums flux = %e\n",
												fluxArray[FunctGroupArray[sp].structNTracers[cohort]], fluxArray[FunctGroupArray[sp].resNTracers[cohort]],
												fluxArray[FunctGroupArray[sp].NumsTracers[cohort]]);
									}

								}else{
									B = (tracerArray[FunctGroupArray[sp].totNTracers[cohort]]);
									Bflux = fluxArray[FunctGroupArray[sp].totNTracers[cohort]];
								}

								if(B > 0){

									oldRatio = tracerArray[FunctGroupArray[sp].addRatioTracers[cohort][tracerIndex]];
									BFluxPercent = (Bflux * dtsz)/B;
									elementflux = FunctGroupArray[sp].addRatioFluxes[cohort][tracerIndex];

									if(fabs(elementflux)> 0){
										ratio = (BFluxPercent * elementflux) + ((1 - BFluxPercent) * oldRatio);
									}else{
										ratio = oldRatio;
									}

									tracerArray[FunctGroupArray[sp].addRatioTracers[cohort][tracerIndex]] = ratio;

									if (!(_finite(tracerArray[FunctGroupArray[sp].addRatioTracers[cohort][tracerIndex]]))){
										fprintf(stderr, "group %d, cohort %d, ratio = %e\n", sp, cohort, tracerArray[FunctGroupArray[sp].addRatioTracers[cohort][tracerIndex]]);
										abort();
									}

									if ((bm->debug == debug_atomic) && (bm->dayt >= bm->checkstart)
											&& (bm->dayt < bm->checkstop)
											&& ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))
											&& (sp == bm->which_check)){

										fprintf(bm->logFile, "Element %s, %s in box %d:%d, ratio = %e, BFluxPercent = %e (Bluf = %e, t = %e, B = %e), elementflux = %e, oldRatio= %e\n",
												bm->atomicRatioInfo->atomicName[tracerIndex], FunctGroupArray[sp].groupCode, bm->current_box, bm->current_layer, ratio, BFluxPercent, Bflux ,
											dtsz, B, elementflux, oldRatio);
									}

									if (ratio > 1.0) {
										fprintf(stderr, "B = %e, Bflux = %e\n", B, Bflux);

										printf("\n\nElement %s, %s:%d, box %d:%d, it_count = %d, habitat = %d, oldRatio = %e, newRatio = %e, elementFlux = %.20e, element = %e, (newElementValue = %e), Biomass = %e, Bflux = %e, T = %e\n",
												bm->atomicRatioInfo->atomicName[tracerIndex], FunctGroupArray[sp].groupCode, cohort, bm->current_box,
												bm->current_layer, it_count, habitat, oldRatio, ratio, elementflux, elementValue, newValue, B, Bflux, dtsz);

										printf("Bflux = %.20e, B = %.20e, oldB = %.20e, oldB + Bflux*T = %.20e\n", Bflux, B, oldB, oldB + Bflux * dtsz);


										quit("Integrate_Ratio_Variables - Other - Box %d:%d - Group %s:%d pRatio is greater than 1.0 (%e)\n", bm->current_box, bm->current_layer,
												FunctGroupArray[sp].groupCode, cohort, ratio);
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

/**
 * Keep track of elements that are broken down by a group. The brokenDown value given is assumed to be the N value so we need to multiply this by the ratio
 * for each additional tracer to get the actual amount broken down.
 *
 * This is then stored in the boxLayerInfo->NutsProd array for later use.
 *
 *
 *
 *
 */
void Calculate_Element_Release(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, double brokenDown, HABITAT_TYPES habitat, HABITAT_TYPES globalHabitat){

	int tracerIndex;
	double tracerValue, changeValue;
	double *tracerArray = getTracerArray(boxLayerInfo, habitat);

	for (tracerIndex = 0; tracerIndex <= p_id; tracerIndex++) {

		tracerValue =  tracerArray[FunctGroupArray[guild].addRatioTracers[0][tracerIndex]];
		changeValue = tracerValue * brokenDown;

		switch(tracerIndex){
		case p_id:	/* P */

			boxLayerInfo->NutsProd[habitat][P_id] += changeValue; /* proportion that breaks down */

			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
				boxLayerInfo->NutsProdGlobal[globalHabitat][habitat][P_id] += changeValue;
			}
			break;
		case c_id:	/* C */

			boxLayerInfo->NutsProd[habitat][C_id] += changeValue; /* proportion that breaks down */

			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
				boxLayerInfo->NutsProdGlobal[globalHabitat][habitat][C_id] += changeValue;
			}
			break;
		default:
			/* do nothing for now */
			break;

		}
	}
}
