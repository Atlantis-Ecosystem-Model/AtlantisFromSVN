/**
 *
 *  Contaminants within Atlantis.
 *
 *  Load the contaminants using the 'use_force_tracers' option in the forcing file.
 *  Atlantis will check to make sure that this option is set to true and values are provided for these tracers
 *  or it will quit.
 *
 *	Values of contaminants in the environment due to the following:
 *	 - concentration in the water etc - due to values read in from forcing netcdf files.
 *	 - dispersal, which comes for free with Hydro routines already
 *
 *
 *	Values in groups change due to the following:
 *
 *	- Update in groups due to contact with contaminants.
 *	- Transmission through food web
 *
 *	Impact of contaminants on groups
 *  - chronic effects on metabolic rates (as ill), which we can do in the same way as for Tcorr and pHcorr etc (i.e Q10 part of code).
 *  - mortality
 *
 *
 *
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"

static FILE *contaminantContactFile;
/**
 * Free up the contaminant structure.
 *
 *
 *
 */
void Free_Contaiminants(MSEBoxModel *bm) {
	int cIndex;

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
        
        free4d(bm->contaminantStructure[cIndex]->expose_time);
        
        free(bm->contaminantStructure[cIndex]->sp_uptake_rate);
        free(bm->contaminantStructure[cIndex]->sp_uptake_option);
        free2d(bm->contaminantStructure[cIndex]->sp_amount_decayed);
        free3d(bm->contaminantStructure[cIndex]->sp_uptake);
        free3d(bm->contaminantStructure[cIndex]->sp_transfer);
        free4d(bm->contaminantStructure[cIndex]->sp_transfer_global);
        
        free(bm->contaminantStructure[cIndex]->interact_coefft);
        free(bm->contaminantStructure[cIndex]->sp_LD50);
        free(bm->contaminantStructure[cIndex]->sp_LD100);
        free(bm->contaminantStructure[cIndex]->sp_LDChronic);
        free(bm->contaminantStructure[cIndex]->sp_LDslope);
        free(bm->contaminantStructure[cIndex]->sp_EC50);
        free(bm->contaminantStructure[cIndex]->sp_ECslope);
        free2d(bm->contaminantStructure[cIndex]->gainedGlobal);
        free(bm->contaminantStructure[cIndex]->sp_maxConcentration);
        
        free(bm->contaminantStructure[cIndex]->gained);
        free4d(bm->contaminantStructure[cIndex]->sp_point);
        
        free(bm->contaminantStructure[cIndex]->sp_GrowthThresh);
        free(bm->contaminantStructure[cIndex]->sp_GrowthEffect);
        free1d(bm->contaminantStructure[cIndex]->sp_MoveEffect);
        free(bm->contaminantStructure[cIndex]->sp_ReprodEffect);
        free(bm->contaminantStructure[cIndex]->sp_ContamScalar);
        
        free(bm->contaminantStructure[cIndex]->sp_instantDoseMortality);
        free4d(bm->contaminantStructure[cIndex]->sp_maxDoseToDate);
        free(bm->contaminantStructure[cIndex]->sp_maxLethalConc);
        free(bm->contaminantStructure[cIndex]->sp_maxChronicConc);
        
        free(bm->contaminantStructure[cIndex]->sp_TimeToLD50);
        free(bm->contaminantStructure[cIndex]->sp_Cx);
        free(bm->contaminantStructure[cIndex]->sp_Cy);
        
        free(bm->contaminantStructure[cIndex]->interact_coefft);
        
        free2d(bm->contaminantStructure[cIndex]->speciesMort);
        
        free(bm->contaminantStructure[cIndex]);

	}
	free(bm->contaminantStructure);
    
    return;
}

/**
 * Allocate the contaminant structure.
 *
 *
 *
 */
void Allocate_Contaiminants(MSEBoxModel *bm) {

    int cIndex;
    int max_chrt = bm->K_num_max_genetypes * bm->K_num_max_cohort;

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
		bm->contaminantStructure[cIndex]->sp_uptake_rate = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_uptake_option = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, 0);
		bm->contaminantStructure[cIndex]->sp_uptake = Util_Alloc_Init_3D_Double(bm->num_active_habitats, max_chrt, bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_transfer = Util_Alloc_Init_3D_Double(bm->num_active_habitats, max_chrt, bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_transfer_global = Util_Alloc_Init_4D_Double(bm->num_active_habitats, bm->num_active_habitats, max_chrt, bm->K_num_tot_sp, 0.0);

        bm->contaminantStructure[cIndex]->expose_time =  Util_Alloc_Init_4D_Double((bm->wcnz+bm->sednz), bm->nbox, max_chrt, bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_amount_decayed = Util_Alloc_Init_2D_Double(max_chrt, bm->K_num_tot_sp, 0.0);
        
        bm->contaminantStructure[cIndex]->sp_ContamScalar = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        
        bm->contaminantStructure[cIndex]->sp_EC50 = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_ECslope = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        
        bm->contaminantStructure[cIndex]->interact_coefft = Util_Alloc_Init_1D_Double(bm->num_contaminants, 0.0);
        
		bm->contaminantStructure[cIndex]->sp_LD50 = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_LD100 = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_LDChronic = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_LDslope = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        
		bm->contaminantStructure[cIndex]->gained = Util_Alloc_Init_1D_Double(bm->num_active_habitats, 0.0);
        
        bm->contaminantStructure[cIndex]->sp_maxConcentration = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_maxChronicConc = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_maxLethalConc = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        
		bm->contaminantStructure[cIndex]->gainedGlobal = Util_Alloc_Init_2D_Double(bm->num_active_habitats, bm->num_active_habitats, 0.0);
		bm->contaminantStructure[cIndex]->sp_point = Util_Alloc_Init_4D_Double((bm->wcnz+bm->sednz), bm->nbox, max_chrt, bm->K_num_tot_sp, 0.0);
        
		bm->contaminantStructure[cIndex]->sp_GrowthThresh = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_GrowthEffect = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        
        bm->contaminantStructure[cIndex]->sp_instantDoseMortality = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0);
		bm->contaminantStructure[cIndex]->sp_maxDoseToDate = Util_Alloc_Init_4D_Double((bm->wcnz+bm->sednz), bm->nbox, max_chrt, bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_MoveEffect = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_ReprodEffect = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);

		bm->contaminantStructure[cIndex]->sp_TimeToLD50 = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_Cx = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
		bm->contaminantStructure[cIndex]->sp_Cy = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_L = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_A = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
        bm->contaminantStructure[cIndex]->sp_B = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);

		bm->contaminantStructure[cIndex]->speciesMort = Util_Alloc_Init_2D_Double(3, bm->K_num_tot_sp, 0.0);

	}
	Init_Contaminants(bm);
}
/**
 * Initialise the contaminants.
 *
 *
 */
void Init_Contaminants(MSEBoxModel *bm) {

	int found = FALSE;
	int cIndex, tracerIndex;

	/* Check that the netcdf files are provided for the contaminant tracers */

	if (bm->use_forceTracers) {

		for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
			/* Check each forcing tracers */
			for (tracerIndex = 0; tracerIndex < bm->numForceTracers; tracerIndex++) {
				if (strcmp(bm->forceTracerInput[tracerIndex].variableName, bm->contaminantStructure[cIndex]->contaminant_name) == 0) {
					found = TRUE;
				}
			}

			if (found == FALSE) {
				quit("You have defined a contaminant tracer '%s' but you have provided no forcing files for this tracer. See the wiki for more information. \n",
						bm->contaminantStructure[cIndex]->contaminant_name);

			}
		}
	} else {
		quit("You have defined some contaminant tracers but you have provided no forcing files. You need to provide forcing data for each contaminant tracer. See the wiki for more information. \n");
	}
}

/**************************************************************************************************************************************************************
 * Functions associated with the changes in contaminant levels within the water column or the sediment.
 ***************************************************************************************************************************************************************/

/*
 
 
 
 */

void Change_Contaminant_Levels(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitat, double dtsz) {
    int cIndex;
    double cLevel;
    double *tracerArray = getTracerArray(boxLayerInfo, habitat);

    for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
        /* Grab the level in the water column or the sediment */
        cLevel = tracerArray[bm->contaminantStructure[cIndex]->contaminant_tracer];
        
        Calculate_Species_Contaminant_Decay(bm, boxLayerInfo, habitat, dtsz, cIndex, cLevel);
        Species_Contaminant_Uptake(bm, boxLayerInfo, habitat, dtsz, cIndex);
        Degrade_Contaminants(bm, boxLayerInfo, habitat, dtsz, cIndex, cLevel);
    }
    Calculate_Contaminants_Flux(bm, boxLayerInfo, habitat);
    
    return;
}

/**
 * Degrade the contaiminants in the water colummn and the sediment.
 *
 *
 */
int Degrade_Contaminants(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitat, double dtsz, int cIndex, double cLevel) {
	double newValue;

	newValue = cLevel * pow(0.5, dtsz / bm->contaminantStructure[cIndex]->half_life);
    bm->contaminantStructure[cIndex]->amount_decayed = (cLevel - newValue) / dtsz;

	/**/
    if(bm->contaminantStructure[cIndex]->amount_decayed > 0) {
        fprintf(bm->logFile, "Box %d, layer %d, amount_decayed  = %e, cLevel= %e, habitat= %d\n", bm->current_box, bm->current_layer, bm->contaminantStructure[cIndex]->amount_decayed, cLevel, habitat);
    }

    return 0;
}

/**
 * Calculate the flux in the given habitat. This is called by Calculate_Contaminants_Flux().
 *
 *
 */
static void Calculate_Containinant_Flux_Habitat(MSEBoxModel *bm, double *fluxArray, HABITAT_TYPES habitat, int add){

	int cIndex, groupIndex, cohort;
	double flux, uptakeSum;

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {

		uptakeSum = 0;

		/* loss of flux is sum of decay and all the uptake groups */
		for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {
			for (cohort = 0; cohort < FunctGroupArray[groupIndex].numCohortsXnumGenes; cohort++) {
				if (FunctGroupArray[groupIndex].speciesParams[flag_id] == TRUE) {
					uptakeSum += bm->contaminantStructure[cIndex]->sp_uptake[groupIndex][cohort][habitat];
				}
			}
		}

		flux = bm->contaminantStructure[cIndex]->gained[habitat] - (bm->contaminantStructure[cIndex]->amount_decayed + uptakeSum);

		if(add)
			fluxArray[bm->contaminantStructure[cIndex]->contaminant_tracer] += flux;
		else
			fluxArray[bm->contaminantStructure[cIndex]->contaminant_tracer] = flux;

		/**/
        if(flux != 0) {
			fprintf(bm->logFile, "Time: %e %s flux in Box %d, layer %d, habitat == %d,  = %e, uptakeSum = %e, gained = %e, amount_decays = %e\n", bm->dayt, bm->contaminantStructure[cIndex]->contaminant_name, bm->current_box, bm->current_layer, habitat, fluxArray[bm->contaminantStructure[cIndex]->contaminant_tracer], uptakeSum, bm->contaminantStructure[cIndex]->gained[habitat], bm->contaminantStructure[cIndex]->amount_decayed );
        }
        /**/

		bm->contaminantStructure[cIndex]->gained[habitat] = 0;

	}
}

/**
 * Calculate the flux of each contaminant in the current layer and the flux in each group.
 *
 *	For Epi layers we calculate the flux in both the water column and the sediment layer as normal.
 *
 */
int Calculate_Contaminants_Flux(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType){

	double *groupFluxArray = NULL;
	double flux;
	int cIndex, groupIndex, cohort;

	switch(habitatType){

	case WC:
		Calculate_Containinant_Flux_Habitat(bm, boxLayerInfo->localWCFlux, WC, 0);
		groupFluxArray = boxLayerInfo->localWCFlux;
		break;
	case SED:
		Calculate_Containinant_Flux_Habitat(bm, boxLayerInfo->localSEDFlux, SED, 0);
		groupFluxArray = boxLayerInfo->localSEDFlux;

		break;
	case EPIFAUNA:
		Calculate_Containinant_Flux_Habitat(bm, boxLayerInfo->localWCFlux, WC, 1);
		Calculate_Containinant_Flux_Habitat(bm, boxLayerInfo->localSEDFlux, SED, 1);
		groupFluxArray = boxLayerInfo->localEPIFlux;
		break;
	case ICE_BASED:
		quit("Calculate_Contaminants_Flux not yet handling ICE\n");
		break;
	case LAND_BASED:
		quit("Calculate_Contaminants_Flux not yet handling Land\n");
		break;
    default:
        quit("Got to default case with no entry in Contaminats_Flux");
        break;
	}

	/* Now do each group */
	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
		for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {
			if (FunctGroupArray[groupIndex].speciesParams[flag_id] == TRUE && FunctGroupArray[groupIndex].habitatCoeffs[habitatType] > 0) {

				if ((FunctGroupArray[groupIndex].isOncePerDt == FALSE || (it_count == 1 && FunctGroupArray[groupIndex].isOncePerDt == TRUE))) {


					for (cohort = 0; cohort < FunctGroupArray[groupIndex].numCohortsXnumGenes; cohort++) {
						flux = bm->contaminantStructure[cIndex]->sp_uptake[groupIndex][cohort][habitatType] +
								bm->contaminantStructure[cIndex]->sp_transfer[groupIndex][cohort][habitatType] -
								bm->contaminantStructure[cIndex]->sp_amount_decayed[groupIndex][cohort];

						if (isnan(flux)) {
							fprintf(bm->logFile, "Calculate_Contaminants_Flux - Group %s, cohort %d, in box %d, layer %d, contaiminant %s flux is nan (uptake = %e, transfer = %e)\n",
									FunctGroupArray[groupIndex].groupCode, cohort, bm->current_box, bm->current_layer,
									bm->contaminantStructure[cIndex]->contaminant_name, bm->contaminantStructure[cIndex]->sp_uptake[groupIndex][cohort][habitatType],
									bm->contaminantStructure[cIndex]->sp_transfer[groupIndex][cohort][habitatType]);
							fprintf(stderr, "Calculate_Contaminants_Flux - Group %s, cohort %d, in box %d, layer %d, contaiminant %s flux is nan (uptake = %e, transfer = %e)\n",
									FunctGroupArray[groupIndex].groupCode, cohort, bm->current_box, bm->current_layer,
									bm->contaminantStructure[cIndex]->contaminant_name, bm->contaminantStructure[cIndex]->sp_uptake[groupIndex][cohort][habitatType],
									bm->contaminantStructure[cIndex]->sp_transfer[groupIndex][cohort][habitatType]);
							quit("Flux is nan");
						}
						groupFluxArray[FunctGroupArray[groupIndex].contaminantTracers[cohort][cIndex]] = flux;

						/**/
                        if(flux != 0.0) {
                            fprintf(bm->logFile, "Time %e box %d-%d %s-%d for %s flux %e uptake: %e Transfer: %e amt_decayed: %e\n", bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[groupIndex].groupCode, cohort, bm->contaminantStructure[cIndex]->contaminant_name, groupFluxArray[FunctGroupArray[groupIndex].contaminantTracers[cohort][cIndex]],  bm->contaminantStructure[cIndex]->sp_uptake[groupIndex][cohort][habitatType], bm->contaminantStructure[cIndex]->sp_transfer[groupIndex][cohort][habitatType], bm->contaminantStructure[cIndex]->sp_amount_decayed[groupIndex][cohort]);
                        }
						/**/
					}

				}
			}
		}
	}

	return 0;
}

/**
 * Contaminants are released from groups back into the pools.
 *
 *
 */
int Gain_Contaminants(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES globalHabitat, HABITAT_TYPES habitat, int species, int cohort,
		double amountLost, double ***spSPinfo) {

	int cIndex;
	double *tracerArray = getTracerArray(boxLayerInfo, globalHabitat);
	double cGroupLevel, transfer, totalBiomass, propLost;
	int isGlobal = (FunctGroupArray[species].diagTol == 2 && it_count == 1);

    if(!amountLost)
        return 0;
    
	/* Work out the proportion eaten */
	if (FunctGroupArray[species].groupAgeType == AGE_STRUCTURED) {
		totalBiomass = (spSPinfo[species][cohort][SN_id] + spSPinfo[species][cohort][RN_id]) * spSPinfo[species][cohort][DEN_id] / bm->cell_vol;
		propLost = amountLost / (totalBiomass + small_num);
	} else {
		totalBiomass = tracerArray[FunctGroupArray[species].totNTracers[cohort]];
		propLost = amountLost / (totalBiomass + small_num);
	}

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
		/* The current concentration in the group */
		cGroupLevel = tracerArray[FunctGroupArray[species].contaminantTracers[cohort][cIndex]];

		transfer = cGroupLevel * propLost;

		bm->contaminantStructure[cIndex]->gained[habitat] += transfer;

		/**/
        if(transfer > 0.0){
			fprintf(bm->logFile, "transfer due to %s:%d box %d, layer %d, habitat %d, transfer = %e\n", FunctGroupArray[species].groupCode, cohort, bm->current_box, bm->current_layer, habitat, transfer);
		}
        /**/

		if (isGlobal == TRUE) {
			bm->contaminantStructure[cIndex]->gainedGlobal[globalHabitat][habitat] += transfer;
		}
	}

	return 0;
}

/**************************************************************************************************************************************************************
 * Functions associated with a change in contaminant levels in a group.
 ***************************************************************************************************************************************************************/

/**
 * When a species is exposed to a contaminant there is an uptake.
 * The value is stored for the habitat. This contact can occur in all actives groups not just primary producers.
 *
 */
int Species_Contaminant_Uptake(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitat, double dtsz, int cIndex) {

	int sp, cohort = 0;
	double cLevel, uptake_rate, cUptake = 0, cGroupLevel, Cnew;
	double *tracerArray;
	CONTAMINANT_UPTAKE_OPTION uptake_option;

	if (habitat == EPIFAUNA) {
		tracerArray = getTracerArray(boxLayerInfo, WC);
	} else {
		tracerArray = getTracerArray(boxLayerInfo, habitat);
	}

	/* For each contaminant calculate the uptake */
	
    /* Grab the level in the water column or the sediment */
    cLevel = tracerArray[bm->contaminantStructure[cIndex]->contaminant_tracer];
    if(cLevel > bm->min_pool){
        //fprintf(bm->logFile, "time %e, box %d, layer %d, cLevel = %e\n", bm->dayt, bm->current_box, bm->current_layer, cLevel);
        for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

            /* Contact can occur for all active groups that are present in this habitat */
            if ((FunctGroupArray[sp].speciesParams[flag_id] == TRUE) && (FunctGroupArray[sp].isDetritus == FALSE) && (FunctGroupArray[sp].habitatCoeffs[habitat] > 0)) {
                if ((FunctGroupArray[sp].isOncePerDt == FALSE || (it_count == 1 && FunctGroupArray[sp].isOncePerDt == TRUE))) {
                    uptake_option = (CONTAMINANT_UPTAKE_OPTION)bm->contaminantStructure[cIndex]->sp_uptake_option[sp];
                    uptake_rate = bm->contaminantStructure[cIndex]->sp_uptake_rate[sp];

                    for(cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++){
                        /* The current concentration in the group */
                        cGroupLevel = tracerArray[FunctGroupArray[sp].contaminantTracers[cohort][cIndex]];
                        cUptake = 0;
                            
                        switch (uptake_option) {
                        /* The linear contaminant formula */
                        case linear_contaminant_uptake_id:
                            cUptake = uptake_rate * cLevel;
                            break;

                            /* The sigmoidal uptake formula */
                        case sigmoidal_uptake_id:

                            /* Have the calculate the actual new tracer value and from this we calculate the flux values */
                            Cnew = cLevel / (cGroupLevel + (cLevel - cGroupLevel) * exp(-uptake_rate * dtsz));
                            cUptake = (Cnew - cGroupLevel) / dtsz;
                            //cUptake = 0;
                            break;

                        case piecewise_linear_id:
                            quit("No idea what the Invitro code did here. Doco doesn't make much sense. Code if required.");
                            break;
                        default:
                            quit("Unrecognised uptake option %d for group %s", uptake_option, FunctGroupArray[sp].groupCode);
                            break;
                        }

                        bm->contaminantStructure[cIndex]->sp_uptake[sp][cohort][habitat] = cUptake;
                            
                        if (!cGroupLevel && cUptake) {
                            bm->contaminantStructure[cIndex]->expose_time[sp][cohort][bm->current_box][bm->current_layer] = bm->dayt;
                        }

						fprintf(bm->logFile, "%s uptake = %e, box %d, layer %d, cGroupLevel= %e, uptake_option= %d, uptake_rate= %e, it_count = %d\n", FunctGroupArray[sp].groupCode, bm->contaminantStructure[cIndex]->sp_uptake[sp][cohort][habitat], bm->current_box, bm->current_layer, cGroupLevel, uptake_option, uptake_rate, it_count);
					}
				}
			}
		}
	}
	return 0;
}

/**
 * Initialise the contaminant values at the start of each timestep.
 *
 *
 */
int Init_Contaminant_Transfer_Values(MSEBoxModel *bm) {
	int cIndex, sp, hab, cohort, globalHab;

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {

		for(sp = 0; sp < bm->K_num_tot_sp; sp++){
			for(hab = 0; hab < bm->num_active_habitats; hab++){
				for(cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++){
					bm->contaminantStructure[cIndex]->sp_uptake[sp][cohort][hab] = 0;
					bm->contaminantStructure[cIndex]->sp_transfer[sp][cohort][hab] = 0;
					for(globalHab = 0; globalHab < bm->num_active_habitats; globalHab++){
						bm->contaminantStructure[cIndex]->sp_transfer_global[sp][cohort][hab][globalHab] = 0;

					}
				}
			}
		}
	}

	return 0;
}

/**
 * Transfer contaminant to the predator or detritus group - used instead of Group_Loose_Contaminant and Group_Gain_Contaminant.
 *
 */
int Group_Transfer_Contaminant(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES globalHabitat, HABITAT_TYPES habitat, int toGuild, int toCohort,
		int fromGuild, int fromCohort, double amountEaten, double ***spSPinfo) {

	int cIndex;
	double *tracerArray;
	double cGroupLevel, transfer, totalBiomass, propEaten;
	int isGlobal = (FunctGroupArray[toGuild].diagTol == 2 && it_count == 1);

	/* If the amount eaten is zero don't do anything
	 * Not ideal to do this check inside the function - for speed purposes we should do it outside the function but that results in a huge amount of additional code.
	 */
	if (amountEaten == 0.0)
		return 0;
    
    if(FunctGroupArray[fromGuild].habitatType == EPIFAUNA)
        tracerArray = getTracerArray(boxLayerInfo, EPIFAUNA);
    else
        tracerArray = getTracerArray(boxLayerInfo, habitat);

	/* Work out the proportion eaten */
	if (FunctGroupArray[fromGuild].groupAgeType == AGE_STRUCTURED) {
        
        if(!spSPinfo)
            quit("Group_Transfer_Contaminant - for %s tried to call zeroed spSPinfo\n", FunctGroupArray[fromGuild].groupCode);
        
		totalBiomass = (spSPinfo[fromGuild][fromCohort][SN_id] + spSPinfo[fromGuild][fromCohort][RN_id]) * spSPinfo[fromGuild][fromCohort][DEN_id] / bm->cell_vol;
		propEaten = amountEaten / (totalBiomass + small_num);
	} else {
		totalBiomass = tracerArray[FunctGroupArray[fromGuild].totNTracers[fromCohort]];
		propEaten = amountEaten / (totalBiomass + small_num);
	}

	if (isnan(propEaten)) {
		fprintf(stderr,
				"Group_Transfer_Contaminant group propEaten level is NAN - Group %s, cohort %d, in box %d, layer %d, amountEaten = %e, totalBiomass = %e\n",
				FunctGroupArray[fromGuild].groupCode, fromGuild, bm->current_box, bm->current_layer, amountEaten, totalBiomass);
		quit("");
	}
    
    if (propEaten > 1.0) {
        fprintf(bm->logFile, "Group_Transfer_Contaminant group propEaten level is > 1 - From %s, cohort %d, in box %d, layer %d, amountEaten = %e, totalBiomass = %e\n", FunctGroupArray[fromGuild].groupCode, fromGuild, bm->current_box, bm->current_layer, amountEaten, totalBiomass);
    }

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
		/* The current concentration in the group */
		cGroupLevel = tracerArray[FunctGroupArray[fromGuild].contaminantTracers[fromCohort][cIndex]];

		if (cGroupLevel > bm->min_pool){

			if (isnan(cGroupLevel)) {
				fprintf(stderr, "Group_Transfer_Contaminant group contaminant level is NAN - Group %s, cohort %d, in box %d, layer %d contaminant %s\n",
						FunctGroupArray[fromGuild].groupCode, fromCohort, bm->current_box, bm->current_layer, bm->contaminantStructure[cIndex]->contaminant_name);
				quit("");
			}
			transfer = cGroupLevel * propEaten;

			if(isnan(transfer)){
				quit("Group_Transfer_Contaminant - to group %s-%d, from group %s-%d, transfer is nan, cGroupLevel= %e, propEaten= %e\n",
						FunctGroupArray[fromGuild].groupCode, fromCohort, FunctGroupArray[toGuild].groupCode, toCohort, cGroupLevel, propEaten);
			}

			bm->contaminantStructure[cIndex]->sp_transfer[toGuild][toCohort][habitat] += transfer;
			bm->contaminantStructure[cIndex]->sp_transfer[fromGuild][fromCohort][habitat] -= transfer;
			
            /**/
            if(bm->contaminantStructure[cIndex]->sp_transfer[toGuild][toCohort][habitat] > 0.0){
                fprintf(bm->logFile, "prey = %s, to %s-%d gaining %e, cGroupLevel= %e, propEaten= %e, totalTransfer = %e amountEaten = %e, totalBiomass= %e\n", FunctGroupArray[fromGuild].groupCode, FunctGroupArray[toGuild].groupCode, toCohort, transfer, cGroupLevel, propEaten, bm->contaminantStructure[cIndex]->sp_transfer[toGuild][toCohort][habitat], amountEaten, totalBiomass);
            }
            /**/

			if (isGlobal == TRUE) {
				bm->contaminantStructure[cIndex]->sp_transfer_global[toGuild][toCohort][globalHabitat][habitat] += transfer;
				bm->contaminantStructure[cIndex]->sp_transfer_global[fromGuild][fromCohort][globalHabitat][habitat] -= transfer;

			}
		}
	}

	return 0;
}

/**
 * 	As the group dies the contaminant is also 'lost'. This function only deals with loosing the contaminant value in the first group
 * 	- not gaining in detritus etc.
 *
 */
int Group_Loose_Contaminant(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES globalHabitat, HABITAT_TYPES habitat, int fromSpecies, int fromCohort,
		int toSpecies, int toCohort, double amountLost, double ***spSPinfo) {
	int cIndex;
	double *tracerArray;
	double cGroupLevel, transfer, totalBiomass, propEaten;
	int isGlobal = (FunctGroupArray[fromSpecies].diagTol == 2 && it_count == 1);

    if (!amountLost)
        return 0;
    
    if(FunctGroupArray[fromSpecies].habitatType == EPIFAUNA)
        tracerArray = getTracerArray(boxLayerInfo, EPIFAUNA);
    else
        tracerArray = getTracerArray(boxLayerInfo, habitat);

	/* Work out the proportion eaten */
    if (FunctGroupArray[fromSpecies].groupAgeType == AGE_STRUCTURED) {
        totalBiomass = (spSPinfo[fromSpecies][fromCohort][SN_id] + spSPinfo[fromSpecies][fromCohort][RN_id]) * spSPinfo[fromSpecies][fromCohort][DEN_id] / bm->cell_vol;
        propEaten = amountLost / totalBiomass;
    } else {
        totalBiomass = tracerArray[FunctGroupArray[fromSpecies].totNTracers[fromCohort]];
        propEaten = amountLost / totalBiomass;
    }

	if (isnan(propEaten)) {
		fprintf(stderr, "Group_Loose_Contaminant group propEaten level is NAN - Group %s, cohort %d, in box %d, layer %d, amountLost = %e, totalBiomass = %e\n",
				FunctGroupArray[fromSpecies].groupCode, fromCohort, bm->current_box, bm->current_layer, amountLost, totalBiomass);
		quit("");
	}

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
		/* The current concentration in the group */
		cGroupLevel = tracerArray[FunctGroupArray[fromSpecies].contaminantTracers[fromCohort][cIndex]];

		if (isnan(cGroupLevel)) {
			fprintf(stderr, "Group_Loose_Contaminant group contaminant level is NAN - Group %s, cohort %d, in box %d, layer %d contaminant %s\n",
					FunctGroupArray[fromSpecies].groupCode, fromCohort, bm->current_box, bm->current_layer, bm->contaminantStructure[cIndex]->contaminant_name);
			quit("");
		}

		transfer = cGroupLevel * propEaten;

		bm->contaminantStructure[cIndex]->sp_transfer[toSpecies][toCohort][habitat] -= transfer;

		if(isnan(transfer)){
			quit("Group_Loose_Contaminant - fromSpecies group %s, fromSpecies cohort %d, toSpecies group %s, toSpecies cohort %d, transfer is nan\n",
					FunctGroupArray[fromSpecies].groupCode, fromSpecies, FunctGroupArray[toSpecies].groupCode, toSpecies);
		}

		if (isGlobal == TRUE) {
			bm->contaminantStructure[cIndex]->sp_transfer_global[toSpecies][toCohort][globalHabitat][habitat] -= transfer;
		}
        
        if (transfer > 0.0) {
            fprintf(bm->logFile, "Time: %e Group_Loose_Contaminant toSpecies = %s,toCohort %d losing %e, cGroupLevel= %e, propEaten= %e\n", bm->dayt, FunctGroupArray[toSpecies].groupCode, toCohort, transfer, cGroupLevel, propEaten);
        }

	}
    
	return 0;
}

/**
 * 	As the group dies the contaminant is also 'lost' This is then transferred to another group - probably detritus. This function only deals with gaining the contaminant value in the first group
 * 	- not loosing the contaminants etc.
 *
 */
int Group_Gain_Contaminant(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES globalHabitat, HABITAT_TYPES habitat, int fromSpecies, int fromCohort,
		int toSpecies, int toCohort, double amountGain) {
	int cIndex;
	double *tracerArray;
	double cGroupLevel, transfer, totalBiomass, propEaten;
	int isGlobal = (FunctGroupArray[fromSpecies].diagTol == 2 && it_count == 1);
    
    if (!amountGain)
        return 0;

    if(FunctGroupArray[fromSpecies].habitatType == EPIFAUNA)
        tracerArray = getTracerArray(boxLayerInfo, EPIFAUNA);
    else
        tracerArray = getTracerArray(boxLayerInfo, habitat);

	/* Work out the proportion eaten */
	if (FunctGroupArray[fromSpecies].groupAgeType == AGE_STRUCTURED) {
		totalBiomass = (VERTinfo[fromSpecies][fromCohort][SN_id] + VERTinfo[fromSpecies][fromCohort][RN_id]) * VERTinfo[fromSpecies][fromCohort][DEN_id] / bm->cell_vol;
		propEaten = amountGain / totalBiomass;
	} else {
		totalBiomass = tracerArray[FunctGroupArray[fromSpecies].totNTracers[fromCohort]];
		propEaten = amountGain / totalBiomass;
	}

	if (isnan(propEaten)) {
		fprintf(stderr, "Group_Gain_Contaminant group propEaten level is NAN - Group %s, cohort %d, in box %d, layer %d, amountGain = %e, totalBiomass = %e\n",
				FunctGroupArray[fromSpecies].groupCode, fromCohort, bm->current_box, bm->current_layer, amountGain, totalBiomass);
		quit("");
	}

	for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
		/* The current concentration in the group */
		cGroupLevel = tracerArray[FunctGroupArray[fromSpecies].contaminantTracers[fromCohort][cIndex]];

		transfer = cGroupLevel * propEaten;

		bm->contaminantStructure[cIndex]->sp_transfer[toSpecies][toCohort][habitat] += transfer;

		if(isnan(transfer)){
			quit("Group_Gain_Contaminant - fromSpecies group %s, fromSpecies cohort %d, toSpecies group %s, toSpecies cohort %d, transfer is nan\n",
					FunctGroupArray[fromSpecies].groupCode, fromSpecies, FunctGroupArray[toSpecies].groupCode, toSpecies);
		}

		if (isGlobal == TRUE) {
			bm->contaminantStructure[cIndex]->sp_transfer_global[toSpecies][toCohort][globalHabitat][habitat] += transfer;
		}
        
        if (transfer > 0.0) {
            fprintf(bm->logFile, "Time: %e, Group_Gain_Contaminant toSpecies = %s,toCohort %d gaining %e, cGroupLevel= %e, propEaten= %e\n", bm->dayt, FunctGroupArray[toSpecies].groupCode, toCohort, transfer, cGroupLevel, propEaten);
        }

	}
	return 0;
}

/**
 * Transfer the global values across.
 *
 *
 */

int Reconcile_Global_Contaminant_Values(MSEBoxModel *bm, HABITAT_TYPES habitatType) {

	int cIndex, pred, pred_chrt, hab;

	for (hab = WC; hab < bm->num_active_habitats; hab++) {

		for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
			for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
				for (pred_chrt = 0; pred_chrt < FunctGroupArray[pred].numCohortsXnumGenes; pred_chrt++) {
					bm->contaminantStructure[cIndex]->sp_transfer[pred][pred_chrt][hab] =
							bm->contaminantStructure[cIndex]->sp_transfer_global[pred][pred_chrt][habitatType][hab];
				}
			}
		}
	}

	return 0;
}
/**
 * Calculate the contaminant decay in this timestep.
 *
 *
 */
int Calculate_Species_Contaminant_Decay(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitat, double dtsz, int cIndex, double cGroupLevel) {
	int cohort, sp;
	double newValue;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

		/* Contact can occur for all active groups that are present in this habitat */
		if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE && FunctGroupArray[sp].habitatCoeffs[habitat] > 0) {

			if ((FunctGroupArray[sp].isOncePerDt == FALSE || (it_count == 1 && FunctGroupArray[sp].isOncePerDt == TRUE))) {
				for(cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++){

					/* The current concentration in the group */
                    newValue = cGroupLevel * pow(0.5, dtsz / bm->contaminantStructure[cIndex]->half_life);

                    bm->contaminantStructure[cIndex]->sp_amount_decayed[sp][cohort] = (cGroupLevel - newValue) / dtsz;
                        
                    /**/
                    if(bm->contaminantStructure[cIndex]->amount_decayed > 0) {
                        fprintf(bm->logFile, "Box %d, layer %d, amount_decayed  = %e, cLevel= %e, habitat= %d\n", bm->current_box, bm->current_layer, bm->contaminantStructure[cIndex]->amount_decayed, cGroupLevel, habitat);
                    }
                    /**/
				}
			}
		}
	}
	return 0;

}

/**************************************************************************************************************************************************************
 * Functions associated the impact a contaminant has on a group.
 ***************************************************************************************************************************************************************/

//#define Tmortality(conc, ld, mc, ldt, dt) min(1.0, max(((log(ld/mc)/ldt)*(dt)/(2.0*log(conc/mc))), 0.0))

/**
 * Conc = Concentration in environment or group.
 * ld = LD50
 * mc = Max concentration - LD100
 * ldt = time to LD50
 * dt = current dt
 *
 */

double Tmortality(MSEBoxModel *bm, double conc, double ld, double mc, double ldt, double dt){
	double x;

	dt = 1.0;	/* We want mortality per second */

	x =  max((log(ld/mc)/ldt)*(dt)/(2.0*log(conc/mc)), 0.0);

	//fprintf(bm->logFile, "x = %e, dt = %e, ldt= %e\n", x, dt, ldt);

	return min(1.0, x);
	//return min(1.0, max(((log(ld/mc)/ldt)*(dt)/(2.0*log(conc/mc))), 0.0));
}

/**
 *
 * Get the current population - gets the current multiple contaminantion point of the species in this location
 *
 */
double CurrentPopContam(MSEBoxModel *bm, int species, int cohort) {
    double r = 1;
    int i = 0;
    
    for (i = 0; i < bm->num_contaminants; i++) {
        r *= (1.0 - bm->contaminantStructure[i]->sp_point[species][cohort][bm->current_box][bm->current_layer]);
    }
    
    return r;
}


/***
 *
 * Calculate the mortality due to contaminants.
 * The acute mortality is due to water column values.
 * The chronic mortality is due to levels in the group - not the values in the environment.
 *
 * Mortality sources across multiple contaminants if InVitro.
 
 *
 */
void Get_ContamMortEffects(MSEBoxModel *bm, double cEnvLevel, double cGroupLevel, int species, int cohort, int cIndex, double cPop, double dtsz) {
    double contam_survivor_prop = 1.0;
    double LC50 = bm->contaminantStructure[cIndex]->sp_LD50[species];
    double maxLevel, step1, step2, chronicLevel, contam_pt, contamDelta, ci, cj;
    double final_mort_rate_mod = 0.0;
    double epsilon, exposure_time;
    
    // If LD50 is temperature and exposure time dependent then update it here - from French-McCay et al 2004 (Environ. Toxicol. Chem.)
    if ( bm->contaminantStructure[cIndex]->contam_temp_depend ) {
        epsilon = 0.5 * bm->contam_tau * H2Otemp * H2Otemp;
        exposure_time = bm->dayt - bm->contaminantStructure[cIndex]->expose_time[species][cohort][bm->current_box][bm->current_layer];
        LC50 = bm->contaminantStructure[cIndex]->sp_LD50[species] * (1.0 - exp(-1.0 * epsilon * exposure_time));
    }
    
    if ( bm->flag_contamMortModel ) {
        /* Simple model from Laender et al 2008 (Chemosphere) and French-McCay et al 2004 (Environ. Toxicol. Chem.) */
        
        if ((FunctGroupArray[species].groupType == BIRD) || (FunctGroupArray[species].groupType == MAMMAL) || (FunctGroupArray[species].groupType == CORAL)
            || (FunctGroupArray[species].groupType == SPONGE) || (FunctGroupArray[species].groupType == SED_EP_FF)) {
            
            // Smothering = main source of mortality - as of French-McCay et al 2004
            maxLevel = bm->contaminantStructure[cIndex]->sp_maxLethalConc[species];  // lethal level
            if (cEnvLevel >= maxLevel) {
                FunctGroupArray[species].contaminantSpMort[cohort] += bm->contaminantStructure[cIndex]->sp_instantDoseMortality[species];  // Probability of mortality once covered with the contaminant (like oil)
                
                if(!(_finite(FunctGroupArray[species].contaminantSpMort[cohort]))) {
                    fflush(bm->logFile);
                    quit("Time: %e %s-%d contaminantSpMor: %e sp_instantDoseMortality: %e\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, FunctGroupArray[species].contaminantSpMort[cohort], bm->contaminantStructure[cIndex]->sp_instantDoseMortality[species]);
                }
            }
        } else {
            // Internal tissue content is the killer and uses LC_50 - from Laender et al 2008
            step1 = cGroupLevel / LC50;
            step2 = pow(step1, bm->contaminantStructure[cIndex]->sp_LDslope[species]);
            
            FunctGroupArray[species].contaminantSpMort[cohort] += log(1.0 + step2) / bm->contaminantStructure[cIndex]->sp_TimeToLD50[species];
            
            if(!(_finite(FunctGroupArray[species].contaminantSpMort[cohort]))) {
                fflush(bm->logFile);
                quit("Time: %e %s-%d contaminantSpMor: %e step2: %e step1: %e LC50: %e sp_LDslope: %e cGroupLevel: %e\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, FunctGroupArray[species].contaminantSpMort[cohort], step2, step1, LC50, bm->contaminantStructure[cIndex]->sp_LDslope[species], cGroupLevel);
            }

            
        }
        
        fprintf(bm->logFile,"Time: %e %s-%d contaminantSpMor: %e\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, FunctGroupArray[species].contaminantSpMort[cohort]);
        
    } else {
        /** InVitro multiple contaminant model **/
        
        /* The current concentration in the group */
        maxLevel = bm->contaminantStructure[cIndex]->sp_maxLethalConc[species];  // lethal level
        chronicLevel = bm->contaminantStructure[cIndex]->sp_maxChronicConc[species];  // chronic level
        
        // if(cEnvLevel > 0 && cGroupLevel > 0)
        //fprintf(bm->logFile, "Group %s, cGroupLevel = %e, cEnvLevel= %e, habitatType= %d, maxLevel= %e\n", FunctGroupArray[species].groupCode, cGroupLevel, cEnvLevel, habitatType, maxLevel);
        
        /* Get acute mortality due to what's in the water column */
        if (cEnvLevel >= maxLevel) {
            // First look at contaminant level equivalents responding to (note actual uptake handled elsewhere)
            contam_pt = bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer] + cEnvLevel * (1.0 - bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer]);
            
            if (contam_pt > 1.0)
                contam_pt = 1.0;
            
            contam_survivor_prop *= (1.0 - contam_pt);
        } else if (cEnvLevel > 0) {
            step1 = Tmortality(bm, cEnvLevel, LC50, maxLevel, bm->contaminantStructure[cIndex]->sp_TimeToLD50[species], dtsz) - bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer];
            if (step1 < 0.0)
                step1 = 0.0;
            contam_survivor_prop *= (1.0 - step1);
        }
        
        
        /* Chronic mortality due to tissue level -- chronic effects occur when tissue level exceeds water level */
        contamDelta = 0;
        if (cGroupLevel > chronicLevel) {
            if (cGroupLevel > maxLevel) {
                contamDelta = 1.0 - bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer];
            } else if (cGroupLevel > 0){
                contamDelta = Tmortality(bm, cGroupLevel, LC50, maxLevel, bm->contaminantStructure[cIndex]->sp_TimeToLD50[species], dtsz) - bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer];
            } else {
                contamDelta = 0;
            }
        }
        
        if (contamDelta < 0)
            contamDelta = 0.0;
        
        // This means that plonking a thing in the ld50 concentration will give you the correct number of dead in ldT, and exponentially decaying  death rates
        contamDelta *= (1.0 - bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer]);
        
        /* Also update the internal dose levels so ready for future chronic effects */
        if (bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer] > 1.0) {
            bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer] = 1.0;
        } else {
            ci = cGroupLevel /maxLevel;
            
            if (cGroupLevel > bm->contaminantStructure[cIndex]->sp_maxDoseToDate[species][cohort][bm->current_box][bm->current_layer]) {
                bm->contaminantStructure[cIndex]->sp_maxDoseToDate[species][cohort][bm->current_box][bm->current_layer] = cGroupLevel;
                // do the two part piecewise interpolation here -- this defaults to a simple linear mortality
                //piecewise(ci, Cx, Cy) = ((Cx >= 1.0 ? Cy : (ci >= Cx ? (1-Cy)/(1-Cx) * (ci - Cx) + Cy : (Cy/Cx * ci))))
                // cj is the portion of the axis that lC[i] represents.
                if (bm->contaminantStructure[cIndex]->sp_Cx[species] >= 1.0) {
                    cj = bm->contaminantStructure[cIndex]->sp_Cy[species];
                } else {
                    if(ci >= bm->contaminantStructure[cIndex]->sp_Cx[species]){
                        cj = (1 - bm->contaminantStructure[cIndex]->sp_Cy[species]) / (1 - bm->contaminantStructure[cIndex]->sp_Cx[species]) * (ci - bm->contaminantStructure[cIndex]->sp_Cx[species]) +  bm->contaminantStructure[cIndex]->sp_Cy[species];
                    } else {
                        cj= ( bm->contaminantStructure[cIndex]->sp_Cy[species] / bm->contaminantStructure[cIndex]->sp_Cx[species] * ci);
                    }
                }
                
                bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer] = max(bm->contaminantStructure[cIndex]->sp_point[species][cohort][bm->current_box][bm->current_layer], cj);
            }
        }
        
        final_mort_rate_mod = (1.0 - contam_survivor_prop) + contamDelta;
        FunctGroupArray[species].contaminantSpMort[cohort] += final_mort_rate_mod;
        
    }
    
}

/**
 *
 * Calculate growth effects
 *
 */
void Get_ContamGrowthEffects(MSEBoxModel *bm, double cGroupLevel, int species, int cohort, int cIndex) {
    double step1, L_sp, a_sp, b_sp;
    
    switch (bm->flag_contamGrowthModel){
        case NoGrowthEffects: // No growth effects
            FunctGroupArray[species].C_growth_corr[cohort] = 1.0;
            break;
        case InVitro_model:  // Growth effects as of InVitro
            if (cGroupLevel > bm->contaminantStructure[cIndex]->sp_GrowthThresh[species]) {
                if ((FunctGroupArray[species].isPrimaryProducer == TRUE) && (FunctGroupArray[species].isMicroFauna == TRUE)){
                    step1 = 1.0 + pow((cGroupLevel / bm->contaminantStructure[cIndex]->sp_EC50[species]), bm->contaminantStructure[cIndex]->sp_ECslope[species]);
                    FunctGroupArray[species].C_growth_corr[cohort] *= 1.0 / step1; // As of Laender et al 2008
                } else {
                    FunctGroupArray[species].C_growth_corr[cohort] *= bm->contaminantStructure[cIndex]->sp_GrowthEffect[species]; // As of Invitro and French-McCay et al 2004
                }
            }
            break;
        case Salmon_logistic_model: // Growth effects defined using a logistic (as defined for salmon work)
            L_sp = bm->contaminantStructure[cIndex]->sp_L[species];
            b_sp = bm->contaminantStructure[cIndex]->sp_B[species];
            a_sp = bm->contaminantStructure[cIndex]->sp_A[species];
            FunctGroupArray[species].C_growth_corr[cohort] = 1.0 - L_sp / (1.0 + exp(-1.0 * a_sp * (cGroupLevel - b_sp)));
            
            break;
    }
    
    fprintf(bm->logFile,"Time: %e %s-%d C_growth_corr: %e\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, FunctGroupArray[species].C_growth_corr[cohort]);

    
    return;
    
}

/**
 *
 * Reproduction effects - calculating the scalar to apply to settlers to take into account effect of contaminants
 * on the number of settlers.
 *
 * The contaiminant effects are due to the level of contaminant levels in the animal not the level
 * in the surrounding water columns.
 *
 */
void Get_ContamReproductionEffects(MSEBoxModel *bm, double cGroupLevel, int species, int cohort, int cIndex) {
    double chronicLevel = bm->contaminantStructure[cIndex]->sp_maxChronicConc[species];  // chronic level
    int age_mat = (int) (FunctGroupArray[species].speciesParams[age_mat_id]);
    double step1, step2;
    
    if ( cohort < age_mat ) // To young for it to matter.
        return;
    
    if (cGroupLevel > chronicLevel) {
        step1 = bm->contaminantStructure[cIndex]->sp_ReprodEffect[species] * cGroupLevel;
        if (step1 > 1.0)
            step1 = 1.0;
        step2 = 1.0 - step1;
        
        if (step2 < FunctGroupArray[species].C_reprod_corr) // As taking the minimum value only
            FunctGroupArray[species].C_reprod_corr *= step2;
        
    }
    
    fprintf(bm->logFile,"Time: %e %s C_growth_corr: %e\n", bm->dayt, FunctGroupArray[species].groupCode, FunctGroupArray[species].C_reprod_corr);

    
    return;
}

/**
 *
 * Movement effects - based on comments in Dell'Omo 2002 (Behavioural Ecotoxicology)
 * animals effected by contaminants can't move as well
 *
 */
void Get_ContamMoveEffects(MSEBoxModel *bm, double cGroupLevel, int species, int cohort, int cIndex) {
    double step1, step2;
    double chronicLevel = bm->contaminantStructure[cIndex]->sp_maxChronicConc[species];  // chronic level
    
    if (cGroupLevel > chronicLevel) {
        step1 = bm->contaminantStructure[cIndex]->sp_MoveEffect[species] * cGroupLevel;
        if (step1 > 1.0)
            step1 = 1.0;
        step2 = 1.0 - step1;
        
        FunctGroupArray[species].C_move_corr[cohort] *= step2;
        
    }
    
    fprintf(bm->logFile,"Time: %e %s-%d C_move_corr: %e\n", bm->dayt, FunctGroupArray[species].groupCode, cohort, FunctGroupArray[species].C_move_corr[cohort]);

    
    return;
}

/**
 *
 * Cross contaminant interactions and amplification - simple matrix of interaction coefficients, assumed to be multiplicative/cumulative
 *
 */

double Get_Contam_Amplification(MSEBoxModel *bm, int species, int cohort, int cIndex, double *tracerArray) {
    double cum_contam_scalar = 1.0;
    int contamIndex;
    double contam_interaction_coefft, contam_scalar;
    
    if (!bm->flag_contamInteractModel)
        return cum_contam_scalar;  // As no interaction scalar is set to 1.0
    
    // Loop over other contaminants to check for interactions
    for (contamIndex = 0; contamIndex < bm->num_contaminants; contamIndex++) {
        contam_interaction_coefft = bm->contaminantStructure[cIndex]->interact_coefft[contamIndex];
        contam_scalar = contam_interaction_coefft * tracerArray[FunctGroupArray[species].contaminantTracers[cohort][contamIndex]];
        
        switch (bm->flag_contamInteractModel) {
            case no_contam_interact:
                // Nothing to do - code should never get here
                break;
            case additive_contam_interact:
                cum_contam_scalar += contam_scalar;
                break;
            case mult_contam_interact:
                cum_contam_scalar *= contam_scalar;
                break;
            case most_lim_contam_interact:
                if (contam_scalar < cum_contam_scalar)
                    cum_contam_scalar = contam_scalar;
                break;
            default:
                quit("No such contaminant interaction option (%d), must be no interaciton (0), additive (1), multiplicative (2), most limiting (3)\n");
                break;
        }
        
        if (cum_contam_scalar > 10) {
            fprintf(bm->logFile,"Time: %e  box%d-%d %s vs %s cum_contam_scalar: %e contam_scalar: %e contam_interaction_coefft: %e %s tracer: %e tracerID %d\n", bm->dayt, bm->current_box, bm->current_layer, bm->contaminantStructure[cIndex]->contaminant_name, bm->contaminantStructure[contamIndex]->contaminant_name, cum_contam_scalar, contam_scalar, contam_interaction_coefft, bm->contaminantStructure[contamIndex]->contaminant_name, tracerArray[FunctGroupArray[species].contaminantTracers[cohort][contamIndex]], FunctGroupArray[species].contaminantTracers[cohort][cIndex]);
        }
    }
    
    return cum_contam_scalar;
}

/**
 *
 * Not yet tested. Issues with the Invitro way of working - that was a value per agent - we really need to keep track of these values per box/layer as well and then
 * there are issues with movement - be better if we can calculate an instant mortality rather than having to keep track of past mortality values as per the sp_point code.
 *
 *
 *
 */

int Calculate_Species_Contaminant_Effects(MSEBoxModel *bm, int box, int clayer, double dtsz, HABITAT_TYPES habitatType) {

	int cIndex, species, cohort;
	double *tracerArray = NULL;
	double *elementTracerArray = NULL;
    //double step1, step2;
    double cGroupLevel = 0, cEnvLevel, chronicLevel, conc_amplif, cPop;
    
    // Reinit the scalars
    for (species = 0; species < bm->K_num_tot_sp; species++) {
        FunctGroupArray[species].C_reprod_corr = 1.0; // Assumed multiplicative effects
        for(cohort = 0; cohort < FunctGroupArray[species].numCohortsXnumGenes; cohort++){
            FunctGroupArray[species].C_growth_corr[cohort] = 1.0; // Assumed multiplicative effects
            FunctGroupArray[species].C_move_corr[cohort] = 1.0; // Assumed multiplicative effects
            FunctGroupArray[species].contaminantSpMort[cohort] = 0.0;  // So zeroed with each new layer and box and calculated fresh in each case - assumed additive effects.
        }
    }
    
    switch (habitatType) {
	case WC:
		tracerArray = (double*) bm->boxes[box].tr[clayer];
		elementTracerArray = tracerArray;
		break;
	case SED:
		tracerArray = (double*) bm->boxes[box].sm.tr[clayer];
		elementTracerArray = tracerArray;

		break;
	case EPIFAUNA:
		tracerArray = (double*) bm->boxes[box].epi;
		//tracerArray = (double*) bm->boxes[box].tr[0];
		elementTracerArray = (double*) bm->boxes[box].tr[0];
		break;
	default:
		abort();
		break;
	}
    
    for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
        
        //printf("Doing contam %s (%d vs %d)\n", bm->contaminantStructure[cIndex]->contaminant_name, cIndex, bm->num_contaminants);
        
        for (species = 0; species < bm->K_num_tot_sp; species++) {
            
            //printf("Doing %s (%d vs %d)\n", FunctGroupArray[species].groupCode, species,bm->K_num_tot_sp);
            
    
            if ((FunctGroupArray[species].speciesParams[flag_id] == TRUE) && (FunctGroupArray[species].isDetritus == FALSE) && (FunctGroupArray[species].habitatCoeffs[habitatType] > 0)) {
                
                for(cohort = 0; cohort < FunctGroupArray[species].numCohortsXnumGenes; cohort++){
                    /* Get amplification factor due to interaction of contaminants */
                    
                    //printf("Doing %s-%d contam %s - A\n", FunctGroupArray[species].groupCode, cohort, bm->contaminantStructure[cIndex]->contaminant_name);
                    
                    conc_amplif = Get_Contam_Amplification(bm, species, cohort, cIndex, tracerArray);
                    
                    cPop = CurrentPopContam(bm, species, cohort);
                    
                    /* Grab the level in the water column or the sediment */
                    cEnvLevel = elementTracerArray[bm->contaminantStructure[cIndex]->contaminant_tracer];
                    
                    /* The current concentration in the group */
                    cGroupLevel = tracerArray[FunctGroupArray[species].contaminantTracers[cohort][cIndex]];
                    cGroupLevel *= conc_amplif;  // Amplification due to interaction with other contaminants (such as marine debris allowing for higher concentrations of contaminants than seawater or tissues
                    
                    if(cGroupLevel > 1e10) {
                        fprintf(bm->logFile, "Time: %e box %d layer %d doing %s-%d contam %s - cGroupLevel: %e (tracer %e) tracerID: %d, conc_amplif: %e tracer %s, cEnvLevel: %e cPop: %e\n", bm->dayt, box, clayer, FunctGroupArray[species].groupCode, cohort, bm->contaminantStructure[cIndex]->contaminant_name, cGroupLevel, tracerArray[FunctGroupArray[species].contaminantTracers[cohort][cIndex]],  FunctGroupArray[species].contaminantTracers[cohort][cIndex], conc_amplif, bm->tinfo[FunctGroupArray[species].contaminantTracers[cohort][cIndex]].name, cEnvLevel, cPop);
                    }
                    
                    if (cGroupLevel == 0)  // Nothing to worry about
                        continue;
                    
                    // Growth effects
                    Get_ContamGrowthEffects(bm, cGroupLevel, species, cohort, cIndex);
                    
                    // Reproduction effects
                    Get_ContamReproductionEffects(bm, cGroupLevel, species, cohort, cIndex);
                    
                    // Movement effects
                    Get_ContamMoveEffects(bm, cGroupLevel, species, cohort, cIndex);
                    
                    // Mortality effects
                    Get_ContamMortEffects(bm, cEnvLevel, cGroupLevel, species, cohort, cIndex, cPop, dtsz);
                    
                    //printf("Doing %s-%d contam %s - B2\n", FunctGroupArray[species].groupCode, cohort, bm->contaminantStructure[cIndex]->contaminant_name);

                }
            }
            
            // Generic effects of contaminants on other physiological parameters - TODO: Make this contaminant effect more than just a linear equation
            chronicLevel = bm->contaminantStructure[cIndex]->sp_maxChronicConc[species];  // chronic level
            /*
            if (cGroupLevel > chronicLevel) {
                step1 = bm->contaminantStructure[cIndex]->sp_ContamScalar[species] * cGroupLevel;
                if (step1 > 1.0)
                    step1 = 1.0;
                step2 = 1.0 - step1;
                
                FunctGroupArray[species].Ccorr *= step2;
                
            }
            */
            //printf("Doing %s contam %s - C\n", FunctGroupArray[species].groupCode,  bm->contaminantStructure[cIndex]->contaminant_name);

        }
    }
    
    // Sanity check on mortality
    for (species = 0; species < bm->K_num_tot_sp; species++) {
        for(cohort = 0; cohort < FunctGroupArray[species].numCohortsXnumGenes; cohort++){
            if (FunctGroupArray[species].contaminantSpMort[cohort] > 1.0)
                FunctGroupArray[species].contaminantSpMort[cohort] = 1.0;
        }
    }
    
    return 0;
}


/**
 * Calculate the impact the species current contaminant level has a spawning etc.
 *
 * This has to be done differently to how the temperature and salinity effects are calculated.
 * The contaiminant effects are due to the level of contaminant levels in the animal not the level in the surrounding water columns.
 *
 * So it needs to be calculated based on tracer values.
 */


void Calculate_Contaminant_Q10_Corrections(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitat) {
	int sp;
    int cohort;
	double sum;

	/* Update parameters */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

		/* Set the default value to 1.0 in case we don't set it otherwise. */
		FunctGroupArray[sp].Ccorr = 1.0;

		/* check group is active and present in this habitat.*/
		if (FunctGroupArray[sp].speciesParams[flag_id] == TRUE && FunctGroupArray[sp].habitatCoeffs[habitat] > 0 ){

			// TODO: Finish this as mortality and growth already added directly so what else to do?
            FunctGroupArray[sp].Ccorr = 1.0;

			sum = 0;
			/* don't think this is going to work - need to work out a better way to do this */
			for(cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++){
				sum = sum + FunctGroupArray[sp].contaminantSpMort[cohort];
			}
			FunctGroupArray[sp].Ccorr = sum/FunctGroupArray[sp].numCohortsXnumGenes;
			FunctGroupArray[sp].Ccorr = 1.0;
		}
	}
}

/**
 * Placeholder for calculating the scalar to apply to settlers to take into account effect of contaminants
 * on the number of settlers.
 *
 * This might be a function that returns the scalar for a given group or we could calculate it for all groups.
 *
 */
void Calculate_Contaminant_Repro_Scalar(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitat) {

}
/**************************************************************************************************************************************************************
 *
 *
 * Functions to record contact and deaths associated with a contaminant
 *
 *
 *
 ***************************************************************************************************************************************************************/

/**
 * Record a a death in a group due to a contaminant.
 *
 *
 *
 */
void Contaminant_Record_Death(MSEBoxModel *bm, int sp, int cohort, double amount){


	FunctGroupArray[sp].calcCLinearMort[cohort][ongoingC_id] += FunctGroupArray[sp].contaminantSpMort[cohort] * amount * FunctGroupArray[sp].speciesParams[Mdt_id];

//	if(FunctGroupArray[sp].calcCLinearMort[cohort][ongoingC_id] > 0 && sp == 41)
//		fprintf(bm->logFile, "%s - current = %e, amount = %e\n",
//			FunctGroupArray[sp].groupCode, FunctGroupArray[sp].calcCLinearMort[cohort][ongoingC_id], amount);

}

void Contaminant_Update_ContactMort_Record(MSEBoxModel *bm, int sp, int cohort){
    int k;
    int maxstock = FunctGroupArray[sp].numStocks;
    double totstock = small_num;

    for(k = 0; k < maxstock; k++){
        totstock += (bm->calcTrackedMort[sp][cohort][k][start_id]);
    }

    FunctGroupArray[sp].calcCLinearMort[cohort][finalC_id] += (FunctGroupArray[sp].calcCLinearMort[cohort][ongoingC_id]/totstock);
    FunctGroupArray[sp].calcCLinearMort[cohort][ongoingC_id] = 0.0;

}

void Contaminant_Init_Contact_Record(MSEBoxModel *bm){

	char fname[STRLEN];
	int sp, cohort;

	/** Create filename **/
	sprintf(fname, "%sContamContact.txt", bm->startfname);

    if(verbose)
        printf("Doing Contaminant_Init_Contact_Record for file %s\n", fname);
    
	/** Create file **/
	if ( (contaminantContactFile=Util_fopen(bm, fname, "w")) == NULL )
		quit("Contaminant_Init_Contact_Record: Can't open %s\n",fname);

	/** Column definitions **/
	fprintf(contaminantContactFile, "Time");

	/* Each group that is turned on.
	 */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flag_id]) {
			for(cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++){
				fprintf(contaminantContactFile, " %s-%d", FunctGroupArray[sp].groupCode, cohort);
			}
		}
	}

	fprintf(contaminantContactFile, "\n");

}


void Contaminant_Write_Contact_Record(MSEBoxModel *bm){
	int sp, cohort;

    if(verbose)
        printf("Doing Contaminant_Write_Contact_Record\n");
    
	if(!contaminantContactFile)
		Contaminant_Init_Contact_Record(bm);

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flag_id]) {
			for(cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++){
				fprintf(contaminantContactFile, " %e", FunctGroupArray[sp].calcCLinearMort[cohort][finalC_id]);
			}

		}
	}
	fprintf(contaminantContactFile, "\n");
}

/**
 * Close the contaminant file.
 */
void Contaminant_Close_Contact_Record(MSEBoxModel *bm){
	Util_Close_Output_File(contaminantContactFile);

}
