/**
 *	\brief The process functions for each of the functional group types.
 *	\ingroup atecology
 *
 *
 *
 *	Revisions:

		02-02-2009 Beth Fulton
		Changed the calcMnumPerPred calculations in the FilterFeeder process function to add the
		amount grazed to the current calcMnumPerPred value.
		Also change the variable called small to small_num.

		03-02-2009 Bec Gorton
		Added debugging output to the PelagicBactProcess function.
		Also change the use of the diagflux tracer to always use += as these are reset to zero at the start
		of each iteration through the water column.

		10-03-2009 Bec Gorton
		Changed the FilterFeederProcess to EpibenthicInvertProcess.

		07-09-2009 Bec Gorton
		Added the additional linkageMortality values to the rate of change equations.
		Also changed some of the loss debug values to sum the lost biomass values together.

		28-04-2010 Bec Gorton
		Changed the group process functions to use the new Ecology_Get_Species_LMort function
		to get the linear mortality of a group - this function will calculate apply any scaling that should occur.

		10-05-2010 Bec Gorton
		Got rid of the Ecology_Get_Species_LMort function. These calculation are now done in ParameterQ10.

		14-05-2012 Beth Fulton
		Added stuff for Savina seagrass model


 */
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
double *getTracerArray(MSEBoxModel *bm, int processType) {
	double *tracerArray = NULL;

	switch (processType) {
	case WC:
		tracerArray = bm->atEcologyModule->localTracer;
		break;
	case SED:
		tracerArray = bm->atEcologyModule->localSed;
		break;
	case EPIFAUNA:
		tracerArray = bm->atEcologyModule->localEpi;
		break;
	}
	return tracerArray;

}

double *getFluxArray(MSEBoxModel *bm, int processType) {
	double *fluxArray = NULL;

	switch (processType) {
	case WC:
		fluxArray = bm->atEcologyModule->tracerFlux;
		break;
	case SED:
		fluxArray = bm->atEcologyModule->sedFlux;
		break;
	case EPIFAUNA:
		fluxArray = bm->atEcologyModule->epiFlux;
		break;
	}
	return fluxArray;
}
/**

 */
/***************************************************************************//*
 *	\brief The process function for group where the invertType is defined as
 *	either LG_PHY or SM_PHY and its not a dinoflag group.
 *
 *
 *	Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
 *	NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.
 *
 *	Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
 *  the sediment
 *
 *****************************************************************************/
int PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	double NH, NO, Si, Fe, IRR, NHs, NOs;
	double initialBiomass, initialSedBiomass, initialEpiPhyteBiomass;
	double *tracerArray;
	int flag_sp;
	int lim_case = one_nut_lim;
	double mL_sp;
	double area_hab;
	double FDL = 1.0;
	double mum = FunctGroupArray[guild].invertProps->mum;

	flag_sp = (int) (bm->SP_prms[guild][flag_id]);
	if (flag_sp) {

		tracerArray = getTracerArray(bm, processType);

		NH = tracerArray[NH3_i];
		NO = tracerArray[NO3_i];
		IRR = tracerArray[Light_i];

		Si = tracerArray[Si_i];
		Fe = tracerArray[MicroNut_i];

		if (bm->flag_macro_model && guild == SGguild_id) {
			initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[main_biomass_id]];
			initialSedBiomass = tracerArray[FunctGroupArray[guild].totNTracers[below_ground_biomass_id]];
			initialEpiPhyteBiomass = tracerArray[FunctGroupArray[guild].totNTracers[epiphyte_biomass_id]];
		} else {
			initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];
			initialSedBiomass = 0.0;
			initialEpiPhyteBiomass = 0.0;
		}

		// Get avgTcorr
		if((initialBiomass > bm->min_pool) && bm->flag_avgTcorr_output)
			TrackTcorr(bm, llogfp, guild);

		switch (processType) {
		case WC:
			if (FunctGroupArray[guild].invert_type == LG_PHY || guild == MBguild_id)
				lim_case = bm->flagnut;

			if(guild == MBguild_id)
				mum = mum * MB_wc;
			Primary_Production(bm, llogfp, guild, bm->flagmicro, lim_case, 0,
					initialBiomass, bm->atEcologyModule->DIN, NH, NO, Si, Fe, IRR, mum, 1.0, 0, 0, 0);

			bm->NutsLost[processType][NH_id]
					+= FunctGroupArray[guild].invertProps->uptakeNH;
			bm->NutsLost[processType][NO_id]
					+= FunctGroupArray[guild].invertProps->uptakeNO;
			bm->NutsLost[processType][Si_id]
					+= FunctGroupArray[guild].invertProps->uptakeSi;
			bm->NutsLost[processType][Fe_id]
					+= FunctGroupArray[guild].invertProps->uptakeFe;
			//bm->DetritusProd[processType][DLdet_id] += FunctGroupArray[guild].invertProps->lysis;
			bm->DetritusProd[processType][DLdet_id]
					+= FunctGroupArray[guild].processProps[cohort].lysis;

			FunctGroupArray[guild].invertProps->chl = initialBiomass;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][processType][DiagnostNH_id]
					= -FunctGroupArray[guild].invertProps->uptakeNH;
			bm->DebugInfo[guild][processType][DiagnostDL_id]
					= FunctGroupArray[guild].processProps[cohort].lysis;

			break;
		case SED:

			if ((int) (bm->SP_prms[guild][flag_id])) {
				if (guild == MBguild_id) {
					Primary_Production(bm, llogfp, guild, bm->flagmicro,
							bm->flagnut, 0, initialBiomass, bm->atEcologyModule->DIN, NH, NO, Si,
							Fe, IRR, FunctGroupArray[guild].invertProps->mum, 1.0, 0, 0, 0);

					bm->NutsLost[processType][NH_id]
							+= FunctGroupArray[guild].invertProps->uptakeNH;
					bm->NutsLost[processType][NO_id]
							+= FunctGroupArray[guild].invertProps->uptakeNO;
					bm->NutsLost[processType][Si_id]
							+= FunctGroupArray[guild].invertProps->uptakeSi;
					bm->NutsLost[processType][Fe_id]
							+= FunctGroupArray[guild].invertProps->uptakeFe;
					bm->DetritusProd[processType][DLdet_id]
							+= FunctGroupArray[guild].processProps[cohort].lysis;

					FunctGroupArray[guild].invertProps->chl = initialBiomass;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][processType][DiagnostNH_id]
							= -FunctGroupArray[guild].invertProps->uptakeNH;
					bm->DebugInfo[guild][processType][DiagnostDL_id]
							= FunctGroupArray[guild].processProps[cohort].lysis;

				} else {
					mL_sp = bm->SP_prms[guild][mL_id];

					FunctGroupArray[guild].processProps[cohort].mortality
							= mL_sp * initialBiomass;
					bm->DetritusProd[sed_id][DLdet_id]
							+= FunctGroupArray[guild].processProps[cohort].mortality;

					//bm->calcTrackedMort[guild][0][0][ongoingM1_id] += (mL_sp * initialBiomass) * bm->SP_prms[guild][Mdt_id]); - won't count this now as confusing when trying to get estimates for the active component

					FunctGroupArray[guild].invertProps->chl = initialBiomass;

					/* Diagnostic information storage */
					bm->DebugInfo[guild][sed_id][DiagnostDLsed_id]
							= FunctGroupArray[guild].processProps[cohort].mortality;
				}
			} else {
				FunctGroupArray[guild].processProps[cohort].mortality = 0.0;
				FunctGroupArray[guild].invertProps->chl = 0.0;
			}
			break;
		case EPIFAUNA:
			IRR = bm->atEcologyModule->localSed[Light_i];

			if (guild == SGguild_id) {

				NHs = bm->atEcologyModule->localSed[NH3_i];
				NOs = bm->atEcologyModule->localSed[NO3_i];
				NH = bm->atEcologyModule->localTracer[NH3_i];
				NO = bm->atEcologyModule->localTracer[NO3_i];

				area_hab = getAreaHab(bm, guild, 0);

				if (bm->flag_macro_model) {
					Grow_Macrophytes(bm, llogfp, guild, cohort, 0, one_nut_lim, 1,
							initialBiomass, initialSedBiomass, initialEpiPhyteBiomass,
							bm->atEcologyModule->DINs, NHs, NOs, bm->atEcologyModule->DIN, NH, NO, Si, Fe, IRR, 1.0,
							FunctGroupArray[guild].invertProps->mS * bm->atEcologyModule->DIN,
							FunctGroupArray[guild].invertProps->max, area_hab);

					switch(cohort){
						case main_biomass_id:
							FDL = FDL_SG_leaves;
							break;
						case epiphyte_biomass_id:
							FDL = 1.0;
							break;
						case below_ground_biomass_id:
							FDL = FDL_SG_roots;
							break;
					}
				} else {
					Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1,
							initialBiomass, bm->atEcologyModule->DINs, NH, NO, 0, 0, IRR, FunctGroupArray[guild].invertProps->mum, 1.0,
							FunctGroupArray[guild].invertProps->mS * bm->atEcologyModule->DIN,
							FunctGroupArray[guild].invertProps->max, area_hab);
				}
				bm->NutsLost[sed_id][NH_id]
						+= FunctGroupArray[guild].invertProps->uptakeNH
								/ (smLayerThick * sporosity);
				bm->NutsLost[sed_id][NO_id]
						+= FunctGroupArray[guild].invertProps->uptakeNO
								/ (smLayerThick * sporosity);

				bm->DetritusProd[sed_id][DLdet_id]
						+= (FDL * FunctGroupArray[guild].processProps[cohort].mortality
								/ smLayerThick);

				bm->DetritusProd[sed_id][DRdet_id]
										+= ((1 - FDL) * FunctGroupArray[guild].processProps[cohort].mortality
												/ smLayerThick);

				/* Diagnostic information storage */
				bm->DebugInfo[guild][epi_id][DiagnostNHsed_id]
						= -FunctGroupArray[guild].invertProps->uptakeNH
								/ (smLayerThick * sporosity);
				bm->DebugInfo[guild][epi_id][DiagnostDLsed_id]
						= FunctGroupArray[guild].processProps[cohort].mortality
								/ smLayerThick;

			} else {
				NH = bm->atEcologyModule->localTracer[NH3_i];
				NO = bm->atEcologyModule->localTracer[NO3_i];
				area_hab = getAreaHab(bm, guild, 0);
				Primary_Production(bm, llogfp, guild, 0, one_nut_lim, 1,
						initialBiomass, bm->atEcologyModule->DIN, NH, NO, 0, 0, IRR, FunctGroupArray[guild].invertProps->mum, 1.0,
						FunctGroupArray[guild].invertProps->mS * surf_stress,
						FunctGroupArray[guild].invertProps->max, area_hab);

				bm->NutsLost[wc_id][NH_id]
						+= FunctGroupArray[guild].invertProps->uptakeNH
								/ wcLayerThick;
				bm->NutsLost[wc_id][NO_id]
						+= FunctGroupArray[guild].invertProps->uptakeNO
								/ wcLayerThick;
				bm->DetritusProd[wc_id][DLdet_id]
						+= FunctGroupArray[guild].processProps[cohort].mortality
								/ wcLayerThick;

				/* Diagnostic information storage */
				bm->DebugInfo[guild][epi_id][DiagnostNH_id]
						= -FunctGroupArray[guild].invertProps->uptakeNH
								/ wcLayerThick;
				bm->DebugInfo[guild][epi_id][DiagnostDL_id]
						= FunctGroupArray[guild].processProps[cohort].mortality
								/ wcLayerThick;
			}

			break;
		default:
			quit("Process type %d not recognised.\n", processType);

		}
	}
	return TRUE;
}

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
int PhytoPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	int n;
	double thisBiomass = 0.0, thistotBiomass = 0.0, ratio = 0.0;
	double *fluxTracer;
	double *tracerArray;
	fluxTracer = getFluxArray(bm, processType);
	tracerArray = getTracerArray(bm, processType);

	switch (processType) {
	case WC:

	   fluxTracer[FunctGroupArray[guild].totNTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth
						- FunctGroupArray[guild].processProps[cohort].lysis
						- bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort]
						- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

		bm->DebugFluxInfo[guild][gain_id]
				= FunctGroupArray[guild].processProps[cohort].growth;

		bm->DebugFluxInfo[guild][loss_id]
				= FunctGroupArray[guild].processProps[cohort].lysis
						+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
						+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth;

		break;
	case SED:
		fluxTracer[FunctGroupArray[guild].totNTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth
						- FunctGroupArray[guild].processProps[cohort].lysis
						- FunctGroupArray[guild].processProps[cohort].mortality
						- bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
						- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
		bm->DebugFluxInfo[guild][loss_id]
				= FunctGroupArray[guild].processProps[cohort].mortality
				+ bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
						+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

		bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
				+= FunctGroupArray[guild].processProps[cohort].growth;

		break;
	case EPIFAUNA:

		if ((bm->flag_macro_model) && (guild == SGguild_id)) {
			thisBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
			thistotBiomass = 0.0;
			for (n = 0; n < FunctGroupArray[guild].numCohorts; n++) {
				thistotBiomass += tracerArray[FunctGroupArray[guild].totNTracers[n]];
			}
			if(!thistotBiomass) thistotBiomass = small_num;
			ratio = thisBiomass / thistotBiomass;

			bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[cohort]]
					+= -bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
					   - bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][cohort];

			bm->DebugFluxInfo[guild][loss_id]
					= bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
					  + bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][cohort];;

			bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[cohort]]
					+= -FunctGroupArray[guild].invertProps->BGgrazeSed * ratio;
			bm->DebugFluxInfo[guild][loss_id]
					+= FunctGroupArray[guild].invertProps->BGgrazeSed * ratio;
		} else {
			bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
					+= -bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
					   - bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][cohort];

			bm->DebugFluxInfo[guild][loss_id]
					= bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
					  + bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][cohort];;

			bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
					+= -FunctGroupArray[guild].invertProps->BGgrazeSed;
			bm->DebugFluxInfo[guild][loss_id]
					+= FunctGroupArray[guild].invertProps->BGgrazeSed;

		}
		break;
	}
	return 0;
}
/***************************************************************************//*
 *
 * Despite the name this actually refers to any biomass pool consumer
 *
 *
 *
 *****************************************************************************/
int ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	double DL = 0.0;
	double DR = 0.0;
	double initialBiomass;
	double biomass_correction = 0.0;
	int addGrazeInfo = FALSE;
	double mat_pcnt = 0.0;
	int processGuild = guild;
	double DL_DRSplit = FDL_wc;
	int feed_while_spawn = 1;
	int sp;
	int prey = 0;
	double avail_fishfood = 0;
	int spawn_now = 0;
	double PB_scale = p_PBwc;
	double BB_scale = 0.0;
	double mL_other = 0.0;
	double DLsed = 0.0;
	double DRsed = 0.0;
	double KDEP_sp = wcLayerThick;
	double *tracerArray = getTracerArray(bm, processType);
	double hO_BO;
	double BO, O2, BC, BD, DC, MB;
	double avail_BB;
	double E2_sp, E3_sp, E4_sp, eat_KDEP_sp = 1.0;
	double bact_DL, bact_DR, sedbact_DL, sedbact_DR;
	double eatBiomass = -1;
	double sDLscale;

	//printEatDiagnostics(bm, logfp, guild, processType, 1);

	hO_BO = 1.0;
	BO = tracerArray[FunctGroupArray[BOguild_id].totNTracers[0]];
	O2 = tracerArray[Oxygen_i];
	BD = tracerArray[FunctGroupArray[BDguild_id].totNTracers[0]];
	BC = tracerArray[FunctGroupArray[BCguild_id].totNTracers[0]];
	DC = tracerArray[FunctGroupArray[DCguild_id].totNTracers[0]];
	MB = tracerArray[FunctGroupArray[MBguild_id].totNTracers[0]];

	DL = bm->atEcologyModule->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
	DR = bm->atEcologyModule->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
	DLsed = bm->atEcologyModule->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
	DRsed = bm->atEcologyModule->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];

	initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
	E2_sp = bm->SP_prms[processGuild][E1_id];
	E3_sp = bm->SP_prms[processGuild][E3_id];
	E4_sp = bm->SP_prms[processGuild][E4_id];

	bact_DL = bm->atEcologyModule->PB_DL
			* FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];
	bact_DR = bm->atEcologyModule->PB_DR
			* FunctGroupArray[guild].invertProps->PelagicBactCoeff[processType];

	sedbact_DL = bm->atEcologyModule->BB_DL
			* FunctGroupArray[guild].invertProps->SedBactCoeff[processType];
	sedbact_DR = bm->atEcologyModule->BB_DR
			* FunctGroupArray[guild].invertProps->SedBactCoeff[processType];

	DL = DL * FunctGroupArray[guild].invertProps->DetCoeff[processType];
	DR = DR * FunctGroupArray[guild].invertProps->DetCoeff[processType];
	DLsed = DLsed
			* FunctGroupArray[guild].invertProps->sedDetCoeff[processType];
	DRsed = DRsed
			* FunctGroupArray[guild].invertProps->sedDetCoeff[processType];


	if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
		processGuild = FunctGroupArray[guild].ageGroupGuilds[cohort];
		DL_DRSplit = FDL_benth;
		feed_while_spawn = (int) (bm->SP_prms[guild][feed_while_spawn_id]);
		spawn_now = (int) (bm->SP_prms[guild][spawn_now_id]);
		if (processGuild == PWNguild_id && processType != EPIFAUNA)
			addGrazeInfo = TRUE;
	}

	// Get avgTcorr
	if((initialBiomass > bm->min_pool) && bm->flag_avgTcorr_output)
		TrackTcorr(bm, llogfp, guild);

	if ((int) (bm->SP_prms[guild][flag_id]) == TRUE
			&& (int) (bm->SP_prms[guild][active_id]) == TRUE) {
		if ((int) (bm->SP_prms[guild][predcase_id]) == 3)
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);

		/* All other feeding regimes */
		switch (processType) {
		case WC:
			eatBiomass = initialBiomass;

			break;
		case SED:
			addGrazeInfo = FALSE;
			DL_DRSplit = FDL_benth;

			if (FunctGroupArray[guild].invertProps->flagLim)
				eatBiomass
						= max(small_num, initialBiomass * (1.0 - initialBiomass / (FunctGroupArray[guild].invertProps->max * (area_flat + area_soft) + small_num)));
			else
				eatBiomass = initialBiomass;

			hO_BO = Oxygen(bm->O2case, O2,
					FunctGroupArray[guild].invertProps->KO2,
					FunctGroupArray[guild].invertProps->KO2LIM,
					FunctGroupArray[guild].invertProps->mD);
			Prey_Avail(bm, llogfp, guild, BO, BD, BC, MB, DLsed, DRsed, DC,
					bm->SP_prms[guild][KDEP_id], 1.0, 1.0, 1.0, PREYinfo,
					&avail_BB);
			BB_scale = avail_BB * p_BBben;
			PB_scale = 0;
			mL_other = (1.0 - hO_BO) * FunctGroupArray[guild].invertProps->mO;
			E2_sp = 0.0;
			break;

		case EPIFAUNA:
			initialBiomass
					= bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]];

			BD = bm->atEcologyModule->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
			BC = bm->atEcologyModule->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
			BO = bm->atEcologyModule->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];

			sDLscale = min(1,k_refsDL/(DLsed+small_num));

			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
				E2_sp = 0.0;
			}

			eatBiomass = initialBiomass;

			if (guild == PWNguild_id) {
				DLsed = DLsed * sDLscale;

				PB_scale = p_PBben;
				BB_scale = FunctGroupArray[guild].invertProps->availBB
						* p_BBben;
				mL_other = 0;

				if (cohort == juv_id)
					eat_KDEP_sp = bm->SP_prms[guild][KDEP_id];
			}
			break;
		}

		/*
		if ((FunctGroupArray[guild].invert_type == CEP) && (bm->current_box == 6) && (bm->current_layer == 4)) {
			fprintf(llogfp, "Day: %e, box %d-%d starting CEP biom: %e\n", bm->dayt, bm->current_box, bm->current_layer, bm->atEcologyModule->localTracer[FunctGroupArray[guild].totNTracers[cohort]]);			
		}
		*/

		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS
				&& cohort == adult_id) {
			if ((int) (bm->SP_prms[guild][spawn_now_id] == TRUE))
				mat_pcnt
						= INVpopratio[FunctGroupArray[guild].spawnID][juv_id][adult_id];
		}

		Avail_Fish(bm, llogfp, processGuild, cohort,
				FunctGroupArray[processGuild].invertProps->sn, &avail_fishfood,
				VERTinfo);
		PREYinfo[availfish_id] = avail_fishfood;

		Eat(bm, llogfp, (int) bm->SP_prms[processGuild][predcase_id],
				processGuild, guild, cohort, eatBiomass,
				FunctGroupArray[processGuild].invertProps->SP_C * hO_BO,
				FunctGroupArray[processGuild].invertProps->mum,
				bm->SP_prms[processGuild][KL_id],
				bm->SP_prms[processGuild][KU_id],
				FunctGroupArray[processGuild].invertProps->vl,
				FunctGroupArray[processGuild].invertProps->ht,
				bm->SP_prms[processGuild][E1_id], E2_sp, E3_sp, E4_sp,
				eat_KDEP_sp, feed_while_spawn, spawn_now, mat_pcnt, PREYinfo,
				GRAZEinfo);

		Partition_grazed_fish(bm, processGuild, cohort,
				FunctGroupArray[processGuild].invertProps->sn, avail_fishfood,
				GRAZEinfo[availfish_id], VERTinfo, llogfp);

		for (sp = 0; sp < nprey_id; sp++) {
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
			if(sp < availfish_id){
				prey = spPREYid[sp];

				switch(processType) {
					case WC:
			            biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[WC];
						break;
					case SED:
						biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[SED];
						break;
					case EPIFAUNA:
						biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[EPIFAUNA];
						break;
				}
				bm->calcMnumPerPred[prey][guild][current_id] += (GRAZEinfo[sp] * biomass_correction);
				bm->calcTrackedMort[prey][0][0][ongoingM2_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);
				bm->calcTrackedPredMort[prey][0][0][guild][ongoing_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);
			}

			/**
			if((bm->dayt > 100.0)& (bm->current_box == 7)){
				fprintf(llogfp,"Time: %e, it_count: %d, calcM-%s-pred%s: %e, GRAZEinfo: %e bm->INVERT_PREYeaten: %e (sp: %d, availfish: %d)\n",
					bm->dayt, it_count, bm->spNAME[prey], bm->spNAME[guild], bm->calcMnumPerPred[prey][guild][current_id], GRAZEinfo[sp], bm->INVERT_PREYeaten[sp], sp, availfish_id);
			}
			**/
			if (addGrazeInfo == TRUE) {
				if (sp < DLinv_id || sp == MBwcinv_id)
					FunctGroupArray[guild].processProps[cohort].GrazeLive
							+= GRAZEinfo[sp];
			}

			if ((FunctGroupArray[guild].isOncePerDt == TRUE) && (it_count == 1)){
				if (FunctGroupArray[guild].invert_type == CEP)
					bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
				else
					bm->INVERT_PREYeatenGlobal[processType][sp] += GRAZEinfo[sp];

			}
		}

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1 && processType
				== SED){

			FunctGroupArray[guild].processProps[cohort].GrazeLive += GRAZEinfo[DCsedinv_id];
		}

		Invert_Activities(bm, llogfp, processGuild, guild, cohort,
				initialBiomass, bm->SP_prms[processGuild][E1_id],
				bm->SP_prms[processGuild][E3_id],
				bm->SP_prms[processGuild][E4_id], bact_DL, bact_DR, sedbact_DL,
				sedbact_DR, PB_scale, BB_scale, mL_other, DL_DRSplit, DL, DR,
				DLsed, DRsed, PREYinfo, GRAZEinfo, KDEP_sp);

		if (processType == WC || FunctGroupArray[guild].invert_type == CEP) {

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->calcMnumPerPred[PBguild_id][guild][current_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC]);
			bm->calcTrackedMort[PBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[PBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);

			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusProd[wc_id][DLdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDL;
			bm->DetritusProd[wc_id][DRdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDR;

			bm->NutsProd[wc_id][NH_id]
					+= FunctGroupArray[processGuild].invertProps->releaseNH;

			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
				bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id]
						+= GRAZEinfo[PBinv_id];
				bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id]
						+= GRAZEinfo[DRinv_id];
				bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id]
						+= GRAZEinfo[DLinv_id];
				bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id]
						+= FunctGroupArray[processGuild].invertProps->prodnDL;
				bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id]
						+= FunctGroupArray[processGuild].invertProps->prodnDR;
				bm->NutsProdGlobal[wc_id][wc_id][NH_id]
						+= FunctGroupArray[processGuild].invertProps->releaseNH;
			}
			/* Diagnostic information storage */
			bm->DebugInfo[processGuild][wc_id][DiagnostNH_id]
					= FunctGroupArray[processGuild].invertProps->releaseNH;
			bm->DebugInfo[processGuild][wc_id][DiagnostDL_id]
					= FunctGroupArray[processGuild].invertProps->prodnDL
							- GRAZEinfo[DLinv_id];
			bm->DebugInfo[processGuild][wc_id][DiagnostDR_id]
					= FunctGroupArray[processGuild].invertProps->prodnDR
							- GRAZEinfo[DRinv_id];

		} else if (processType == SED) {
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->calcMnumPerPred[BBguild_id][guild][current_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED]);
			bm->calcTrackedMort[BBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[BBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);

			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDL;

			bm->DetritusProd[sed_id][DRdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDR;
			bm->NutsProd[sed_id][NH_id]
					+= FunctGroupArray[processGuild].invertProps->releaseNH;

			if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
				/* Update global fluxes */
				bm->INVERT_PREYeatenGlobal[sed_id][BBinv_id]
						+= GRAZEinfo[BBinv_id];
				bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id]
						+= GRAZEinfo[DRsedinv_id];
				bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id]
						+= GRAZEinfo[DLsedinv_id];
				bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id]
						+= FunctGroupArray[processGuild].invertProps->prodnDL;
				bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id]
						+= FunctGroupArray[processGuild].invertProps->prodnDR;
				bm->NutsProdGlobal[sed_id][sed_id][NH_id]
						+= FunctGroupArray[processGuild].invertProps->releaseNH;
			}

			/* Diagnostic information storage */
			bm->DebugInfo[processGuild][sed_id][DiagnostNHsed_id]
					= FunctGroupArray[processGuild].invertProps->releaseNH;
			bm->DebugInfo[processGuild][sed_id][DiagnostDLsed_id]
					= FunctGroupArray[processGuild].invertProps->prodnDL
							- GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[processGuild][sed_id][DiagnostDRsed_id]
					= FunctGroupArray[processGuild].invertProps->prodnDR
							- GRAZEinfo[DRsedinv_id];
		} else {
			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->calcMnumPerPred[PBguild_id][guild][current_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC]);
			bm->calcMnumPerPred[BBguild_id][guild][current_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED]);
			bm->calcTrackedMort[PBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedMort[BBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[PBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[BBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);

			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[wc_id][DLdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDL;
			bm->DetritusProd[wc_id][DRdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDR;

			bm->NutsProd[wc_id][NH_id]
					+= FunctGroupArray[processGuild].invertProps->releaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id]
					+= GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id]
					+= GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id]
					+= GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id]
					+= GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][wc_id][DLdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDL;
			bm->DetritusProdGlobal[epi_id][wc_id][DRdet_id]
					+= FunctGroupArray[processGuild].invertProps->prodnDR;
			bm->NutsProdGlobal[epi_id][wc_id][NH_id]
					+= FunctGroupArray[processGuild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[processGuild][epi_id][DiagnostNH_id]
					= FunctGroupArray[processGuild].invertProps->releaseNH;
			bm->DebugInfo[processGuild][epi_id][DiagnostDL_id]
					= FunctGroupArray[processGuild].invertProps->prodnDL
							- GRAZEinfo[DLinv_id];
			bm->DebugInfo[processGuild][epi_id][DiagnostDR_id]
					= FunctGroupArray[processGuild].invertProps->prodnDR
							- GRAZEinfo[DRinv_id];
			bm->DebugInfo[processGuild][epi_id][DiagnostDLsed_id]
					= -GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[processGuild][epi_id][DiagnostDRsed_id]
					= -GRAZEinfo[DRsedinv_id];


		}

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1
				&& FunctGroupArray[guild].groupType != AGE_STRUCTURED_BIOMASS)
			RecycledNHglobal
					+= FunctGroupArray[processGuild].invertProps->releaseNH;
	}
	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart
			&& bm->dayt < bm->checkstop) {
		printEatDiagnostics(bm, llogfp, guild, processType, 1);
		/* Print out diagnostic values */
		printEatDiagnostics(bm, llogfp, guild, processType, 4);
		fprintf(
						llogfp,
						"Invert_Consumers_Process %s, eatBiomass = %.20e, - outcome DetritusProd[sed_id][DLdet_id = %.20e, NutsProd[sed_id][NH_id] = %.20e\n",
						FunctGroupArray[guild].groupCode,eatBiomass, bm->DetritusProd[sed_id][DLdet_id], bm->NutsProd[sed_id][NH_id]);
	}
	return TRUE;
}

/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
int ZooPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {

	double *fluxArray = getFluxArray(bm, processType);

	switch (processType) {
	case WC:
		bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth
						- FunctGroupArray[guild].processProps[cohort].mortality
						- bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort]
						- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];


		bm->DebugFluxInfo[guild][gain_id]
				= FunctGroupArray[guild].processProps[cohort].growth;
		bm->DebugFluxInfo[guild][loss_id]
				= FunctGroupArray[guild].processProps[cohort].mortality
						+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
						+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth;
		bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].grazing;

		break;
	case SED:

		if (FunctGroupArray[guild].diagTol < 2
				|| (FunctGroupArray[guild].diagTol == 2 && it_count == 1)) {
			fluxArray[FunctGroupArray[guild].totNTracers[0]]
					= FunctGroupArray[guild].processProps[cohort].growth
							- FunctGroupArray[guild].processProps[cohort].mortality
							- bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
							- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
			bm->DebugFluxInfo[guild][gain_id]
					= FunctGroupArray[guild].processProps[cohort].growth;
			bm->DebugFluxInfo[guild][loss_id]
					= FunctGroupArray[guild].processProps[cohort].mortality
							+ bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
							+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

			bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
					= FunctGroupArray[guild].processProps[cohort].growth;
			bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]
					= FunctGroupArray[guild].processProps[cohort].grazing;
		}
		break;
	case EPIFAUNA:
		bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
				+= (-bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
				   - bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][cohort]);

		bm->DebugFluxInfo[guild][loss_id]
				= bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
				  + bm->atEcologyModule->linkageEPIMortality[bm->current_box][guild][cohort];

		break;
	}
	return 0;
}

int DinoFlagChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	double *fluxArray = getFluxArray(bm, processType);

	switch (processType) {
	case WC:
		bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth
						- FunctGroupArray[guild].processProps[cohort].lysis
						- bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort]
						- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

		bm->DebugFluxInfo[DFguild_id][gain_id]
				= FunctGroupArray[guild].processProps[cohort].growth;
		bm->DebugFluxInfo[DFguild_id][loss_id]
				= FunctGroupArray[guild].processProps[cohort].lysis
						+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID]
						+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		bm->atEcologyModule->diagFlux[FunctGroupArray[guild].prodnTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth;
		bm->atEcologyModule->diagFlux[FunctGroupArray[guild].GrazingTracers[0]]
				= FunctGroupArray[guild].invertProps->maxPhagotrophy;
		break;
	case SED:
		fluxArray[FunctGroupArray[guild].totNTracers[0]] = 0
				- FunctGroupArray[guild].processProps[cohort].mortality
				- bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
				- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];
		bm->DebugFluxInfo[guild][loss_id]
				= FunctGroupArray[guild].processProps[cohort].mortality
				+ bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
						+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

		break;
	}
	return TRUE;
}
/***************************************************************************//*
 *
 *
 *
 *
 *
 *****************************************************************************/
int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild,
		int cohort) {
	double NH, NO, Si, Fe, IRR, initialBiomass, DL, DR, DF;
	double DFscale, DFphagotroph, DFgrazeTot;
	double *tracerArray;
	int sp, predcase_sp, inv_feed_while_spawn = 1, inv_spawn_now = 0, prey = 0;
	double inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	double biomass_correction = 0.0;

	if ((int) (bm->SP_prms[guild][flag_id])) {

		tracerArray = getTracerArray(bm, processType);
		initialBiomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		// Get avgTcorr
		if((initialBiomass > bm->min_pool) && bm->flag_avgTcorr_output)
			TrackTcorr(bm, llogfp, guild);

		switch (processType) {
		case WC:
			predcase_sp = (int) (bm->SP_prms[guild][predcase_id]);
			if (predcase_sp == 3)
				quit("Invalid predcase for %s\n", bm->spNAME[guild]);

			NH = tracerArray[NH3_i];
			NO = tracerArray[NO3_i];
			IRR = tracerArray[Light_i];
			Si = tracerArray[Si_i];
			Fe = tracerArray[MicroNut_i];
			DL = tracerArray[FunctGroupArray[DLguild_id].totNTracers[0]];
			DR = tracerArray[FunctGroupArray[DRguild_id].totNTracers[0]];
			DF = tracerArray[FunctGroupArray[DFguild_id].totNTracers[0]];

			/* Photosynthetic growth - as per the other phototrophs, though there is
			 some increase in efficiency at low light levels, represented here by
			 increasing effective light available */

			if (((IRR / FunctGroupArray[guild].invertProps->KI) < 0.1) && IRR
					!= 0.0)
				FunctGroupArray[guild].invertProps->SP_IRR
						= FunctGroupArray[guild].invertProps->KI * (0.01 * IRR
								+ 0.018);
			else
				FunctGroupArray[guild].invertProps->SP_IRR = IRR;

			Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim,
					0, initialBiomass, bm->atEcologyModule->DIN, NH, NO, Si, Fe,
					FunctGroupArray[guild].invertProps->SP_IRR, FunctGroupArray[guild].invertProps->mum,
					bm->SP_prms[guild][E1_id], 0, 0, 0);

			/* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
			 The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
			 First determine potential grazing - dinoflagellates ae reported to feed on-
			 flagellates, diatoms, bacteria and cryptophytes */

			if (predcase_sp == 3)
				quit("Invalid predcase for DF\n");
			else {
				/* All other feeding regimes */

				Eat(bm, llogfp, predcase_sp, guild, guild, 0, initialBiomass,
						FunctGroupArray[guild].invertProps->SP_C,
						FunctGroupArray[guild].invertProps->mum,
						bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
						FunctGroupArray[guild].invertProps->vl,
						FunctGroupArray[guild].invertProps->ht,
						bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E1_id],
						0.0, bm->SP_prms[guild][E1_id], 1.0,
						inv_feed_while_spawn, inv_spawn_now, inv_mat_pcnt,
						PREYinfo, GRAZEinfo);
			}

			GRAZEinfo[PBinv_id] = (GRAZEinfo[DLinv_id] * bm->atEcologyModule->PB_DL / (DL
					+ small_num) + GRAZEinfo[DRinv_id] * bm->atEcologyModule->PB_DR / (DR + small_num))
					* p_PBwc;
			FunctGroupArray[guild].processProps[cohort].GrazeLive
					+= GRAZEinfo[PBinv_id] + GRAZEinfo[DLinv_id]
							+ GRAZEinfo[DRinv_id];

			/* Phagotrophic growth tops photosynthetic growth up to the maximum possible
			 if nutrients non-limiting unless this is more than could be physically grazed
			 (as that's where the extra nutrient is coming from) and then grazing sets the
			 addition growth.*/
			DFphagotroph
					= min(FunctGroupArray[guild].processProps[cohort].GrazeLive, FunctGroupArray[guild].invertProps->maxPhagotrophy);
			FunctGroupArray[guild].processProps[cohort].growth
					+= bm->SP_prms[guild][E1_id] * DFphagotroph;

			/* Scale grazing to match what is actually required if could graze more than
			 is needed to match potential nutrient non-limited phototrophic growth */
			DFscale = DFphagotroph
					/ (FunctGroupArray[guild].processProps[cohort].GrazeLive
							+ small_num);

			for (sp = 0; sp < nprey_id; sp++) {
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp] * DFscale;
				if(sp < availfish_id){
					prey = spPREYid[sp];

					switch(processType) {
						case WC:
							biomass_correction = bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[WC];
							break;
						case SED:

							biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[SED];
							break;
						case EPIFAUNA:
							biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[EPIFAUNA];
							break;
					}
					bm->calcMnumPerPred[prey][guild][current_id] += (GRAZEinfo[sp] * DFscale * biomass_correction);
					bm->calcTrackedMort[prey][0][0][ongoingM2_id] += (GRAZEinfo[sp] * DFscale * biomass_correction * bm->SP_prms[prey][Mdt_id]);
					bm->calcTrackedPredMort[prey][0][0][guild][ongoing_id] += (GRAZEinfo[sp] * DFscale * biomass_correction * bm->SP_prms[prey][Mdt_id]);

				}

				/**
				if((bm->dayt > 100.0)& (bm->current_box == 7)){
					fprintf(llogfp,"Time: %e, it_count: %d, calcM-%s-pred%s: %e, GRAZEinfo: %e bm->INVERT_PREYeaten: %e (sp: %d, availfish: %d)\n",
						bm->dayt, it_count, bm->spNAME[prey], bm->spNAME[guild], bm->calcMnumPerPred[prey][guild][current_id], bm->INVERT_PREYeaten[sp], GRAZEinfo[sp], sp, availfish_id);
				}
				**/
			}

			DFgrazeTot = FunctGroupArray[guild].processProps[cohort].GrazeLive
					* DFscale;

			/* Must modify nutrient stress related lysis of dinoflagellates to take
			 into account mitigating effects of phagotrophy) - if grazing more than
			 what's needed to garner nutrients for photosynthesis then as if hN = 1.0
			 otherwise have contribution of hN = the proportion of photosynthetic nutrient
			 need made up by the grazing. */
			FunctGroupArray[guild].processProps[cohort].lysis
					= FunctGroupArray[guild].invertProps->KLYS * DF
							/ (FunctGroupArray[guild].invertProps->hN
									+ DFscale
											* (1.0
													- FunctGroupArray[guild].invertProps->hN)
									+ 0.1);

			/* Unlike other consumers there is no excretion (production of NH) as
			 assimilation efficiency not growth was used in determining N obtained by
			 phagotrophy. */

			bm->NutsLost[wc_id][NH_id]
					+= FunctGroupArray[guild].invertProps->uptakeNH;
			bm->NutsLost[wc_id][NO_id]
					+= FunctGroupArray[guild].invertProps->uptakeNO;
			bm->NutsLost[wc_id][Si_id]
					+= FunctGroupArray[guild].invertProps->uptakeSi;
			bm->NutsLost[wc_id][Fe_id]
					+= FunctGroupArray[guild].invertProps->uptakeFe;

			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusProd[wc_id][DLdet_id]
					+= FunctGroupArray[guild].processProps[cohort].lysis;

			FunctGroupArray[guild].invertProps->chl = DF;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][wc_id][DiagnostNH_id]
					= -FunctGroupArray[guild].invertProps->uptakeNH;
			bm->DebugInfo[guild][wc_id][DiagnostDL_id]
					= FunctGroupArray[guild].processProps[cohort].lysis;

			break;
		case SED:

			FunctGroupArray[guild].processProps[cohort].mortality
					=  bm->SP_prms[guild][mL_id]  * initialBiomass;

			bm->DetritusProd[sed_id][DLdet_id]
					+= FunctGroupArray[guild].processProps[cohort].mortality;
			FunctGroupArray[guild].invertProps->chl = initialBiomass;
			/* Diagnostic information storage */
			bm->DebugInfo[guild][sed_id][DiagnostDLsed_id]
					= FunctGroupArray[guild].processProps[cohort].mortality;

			break;

		}
		if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart
				&& bm->dayt < bm->checkstop) {
			fprintf(
					llogfp,
					"DinoFlagProcess outcome DetritusProd[sed_id][DLdet_id = %.10e\n",
					bm->DetritusProd[sed_id][DLdet_id]);
			printEatDiagnostics(bm, logfp, guild, processType, 1);
		}
	}
	return TRUE;
}
/***************************************************************************//*
 *  \brief The process function for the PelagicBacteria functional group.
 *
 *
 *
 *
 *****************************************************************************/
int PelagicBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	double *tracerArray;
	double NH, NO, Si, Fe, IRR, PB, DL, DR, DF, O2;
	double mL_sp = bm->SP_prms[guild][mL_id];
	double hO_PB;
	double potential_PB;

	if ((int) (bm->SP_prms[guild][flag_id])) {

		tracerArray = getTracerArray(bm, processType);
		O2 = tracerArray[Oxygen_i];
		NH = tracerArray[NH3_i];
		NO = tracerArray[NO3_i];
		IRR = tracerArray[Light_i];
		Si = tracerArray[Si_i];
		Fe = tracerArray[MicroNut_i];
		DL = tracerArray[FunctGroupArray[DLguild_id].totNTracers[0]];
		DR = tracerArray[FunctGroupArray[DRguild_id].totNTracers[0]];
		DF = tracerArray[FunctGroupArray[DFguild_id].totNTracers[0]];
		PB = tracerArray[FunctGroupArray[guild].totNTracers[0]];

		// Get avgTcorr
		if((PB > bm->min_pool) && bm->flag_avgTcorr_output)
			TrackTcorr(bm, llogfp, guild);

		if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
			fprintf(llogfp, "Pelagic_Bacteria_Process parameters: mL_sp = %e, FunctGroupArray[guild].speciesParams[mO_id] = %e, FunctGroupArray[PBguild_id].speciesParams[E3_id] = %e, FunctGroupArray[PBguild_id].speciesParams[FDMort_id] = %e\n",
				mL_sp,
				FunctGroupArray[guild].invertProps->mO,
				bm->SP_prms[PBguild_id][E3_id],
				bm->SP_prms[PBguild_id][FDMort_id]
			);
		}


		hO_PB
				= Oxygen(2, O2, FunctGroupArray[guild].invertProps->KO2, 0.0,
						0.0);

		potential_PB = FunctGroupArray[guild].invertProps->mum * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
								+ XPB_DR * DR + small_num))), k_PB);
		bm->atEcologyModule->PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small_num);
		bm->atEcologyModule->PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small_num);

		if (flagkdrop)
			potential_PB = FunctGroupArray[guild].invertProps->mum * (bm->atEcologyModule->PB_DL
					* (1.0 - pow(bm->atEcologyModule->PB_DL / (XPB_DL * DL), 3.0)) + bm->atEcologyModule->PB_DR
					* (1.0 - pow(bm->atEcologyModule->PB_DR / (XPB_DR * DR), 3.0)));
		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_PB);
		FunctGroupArray[guild].invertProps->uptakeDL
				= FunctGroupArray[guild].processProps[cohort].growth
						* bm->atEcologyModule->PB_DL / (PB * bm->SP_prms[PBguild_id][E3_id]
						+ small_num);
		FunctGroupArray[guild].invertProps->uptakeDR
				= FunctGroupArray[guild].processProps[cohort].growth
						* bm->atEcologyModule->PB_DR / (PB * bm->SP_prms[PBguild_id][E4_id]
						+ small_num);
		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0
				- hO_PB) * FunctGroupArray[guild].invertProps->mO) * PB;

		FunctGroupArray[guild].invertProps->prodnDR
				= (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
						- bm->SP_prms[PBguild_id][E3_id])
						+ FunctGroupArray[guild].processProps[cohort].mortality
								* bm->SP_prms[PBguild_id][FDMort_id]) * FPB_DR;

		FunctGroupArray[guild].invertProps->prodnDON
				= (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
						- bm->SP_prms[PBguild_id][E3_id])
						+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0
								- bm->SP_prms[PBguild_id][E4_id])
						+ FunctGroupArray[guild].processProps[cohort].mortality
								* bm->SP_prms[PBguild_id][FDMort_id]) * FPB_DON
						* (1.0 - FPB_DR);

		FunctGroupArray[guild].invertProps->releaseNH
				= (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
						- bm->SP_prms[PBguild_id][E3_id])) * (1.0 - FPB_DR
						- FPB_DON * (1.0 - FPB_DR))
						+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0
								- bm->SP_prms[PBguild_id][E4_id]) * (1.0
								- FPB_DON * (1.0 - FPB_DR))
						+ FunctGroupArray[guild].processProps[cohort].mortality
								* (1.0 - bm->SP_prms[PBguild_id][FDMort_id]
										* FPB_DR
										- bm->SP_prms[PBguild_id][FDMort_id]
												* FPB_DON * (1.0 - FPB_DR));

		FunctGroupArray[guild].invertProps->nitrif = K_nit * NH * Susp_Sed
				/ (K_conc + small_num);

		/* Diagnostic information storage */
		bm->DebugInfo[guild][wc_id][DiagnostNH_id]
				= FunctGroupArray[guild].invertProps->releaseNH
						- FunctGroupArray[guild].invertProps->nitrif;
		bm->DebugInfo[guild][wc_id][DiagnostDL_id]
				= -FunctGroupArray[guild].invertProps->uptakeDL;
		bm->DebugInfo[guild][wc_id][DiagnostDR_id]
				= FunctGroupArray[guild].invertProps->prodnDR
						- FunctGroupArray[guild].invertProps->uptakeDR;

		bm->atEcologyModule->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]]
				= FunctGroupArray[guild].processProps[cohort].growth
						- FunctGroupArray[guild].processProps[cohort].mortality
						- bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		bm->DebugFluxInfo[PBguild_id][gain_id]
				= FunctGroupArray[guild].processProps[cohort].growth;
		bm->DebugFluxInfo[PBguild_id][loss_id]
				= FunctGroupArray[guild].processProps[cohort].mortality
				+ bm->atEcologyModule->linkageWCMortality[bm->current_box][bm->current_layer][guild][cohort];

		if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
			fprintf(llogfp, "Pelagic_Bacteria_Process outcomes: growth = %e, uptakeDL = %e, uptakeDR = %e, mortality = %e, prodnDR = %e, prodnDON = %e, releaseNH = %e, nitrif = %e \n",
					FunctGroupArray[guild].processProps[cohort].growth,
					FunctGroupArray[guild].invertProps->uptakeDL,
					FunctGroupArray[guild].invertProps->uptakeDR,
					FunctGroupArray[guild].processProps[cohort].mortality,
					FunctGroupArray[guild].invertProps->prodnDR,
					FunctGroupArray[guild].invertProps->prodnDON,
					FunctGroupArray[guild].invertProps->releaseNH,
					FunctGroupArray[guild].invertProps->nitrif
					);		}


	}
	return TRUE;
}
/****************************************************************************//*
 *  \brief The change equations function for the PelagicBacteria functional group.
 *
 *  Relaces the following code:
 *
 *  bm->atEcologyModule->tracerFlux[FunctGroupArray[PBguild_id].totNTracers[0]] += - bm->INVERT_PREYeaten[PBinv_id];
 *  bm->DebugFluxInfo[PBguild_id][loss_id] +=  - bm->INVERT_PREYeaten[PBinv_id];
 *
 *  bm->atEcologyModule->diagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]] = FunctGroupArray[PBguild_id].processProps[cohort].growth;
 *  bm->atEcologyModule->diagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]] = FunctGroupArray[PBguild_id].invertProps->uptakeDL +
 *      FunctGroupArray[PBguild_id].invertProps->uptakeDR;
 *
 *****************************************************************************/
int PelagicBactChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	bm->atEcologyModule->tracerFlux[FunctGroupArray[guild].totNTracers[0]]
			+= -bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

	bm->DebugFluxInfo[guild][loss_id]
			+= -bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

	bm->atEcologyModule->diagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]]
			= FunctGroupArray[PBguild_id].processProps[cohort].growth;
	bm->atEcologyModule->diagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]]
			= FunctGroupArray[PBguild_id].invertProps->uptakeDL
					+ FunctGroupArray[PBguild_id].invertProps->uptakeDR;
	return TRUE;

}
/***************************************************************************//*
 *  \brief The process function for the SedimentBacteria functional group.
 *
 *
 *
 *
 *****************************************************************************/
int SedBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild,
		int cohort) {
	double mL_sp;
	double hO_BB, BB_DL, BB_DR, potential_BB, DL, DR, O2;
	double *tracerArray = getTracerArray(bm, processType);
	double biomass;

	if ((int) (bm->SP_prms[guild][flag_id])) {

		mL_sp = bm->SP_prms[guild][mL_id];
		DL = tracerArray[FunctGroupArray[DLguild_id].totNTracers[0]];
		DR = tracerArray[FunctGroupArray[DRguild_id].totNTracers[0]];
		O2 = tracerArray[Oxygen_i];
		biomass = tracerArray[FunctGroupArray[guild].totNTracers[0]];
		tracerArray = getTracerArray(bm, processType);

		// Get avgTcorr
		if((biomass > bm->min_pool) && bm->flag_avgTcorr_output)
			TrackTcorr(bm, llogfp, guild);


		hO_BB = Oxygen(1, O2, 0.0, 0.0, FunctGroupArray[guild].invertProps->mD);
		potential_BB
				= biomass * FunctGroupArray[guild].invertProps->mum
						* pow(
								max(0.0,(1.0 - biomass / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small_num))),
								k_BB);


		BB_DL = biomass * Bact_stim * XBB_DL * DL * hO_BB / (Bact_stim * XBB_DL
				* DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small_num);
		BB_DR = biomass * Bact_stim * XBB_DR * DR * hO_BB / (Bact_stim * XBB_DL
				* DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small_num);
		if (flagkdrop)
			potential_BB = FunctGroupArray[guild].invertProps->mum * (BB_DL
					* (1.0 - pow(BB_DL / (XBB_DL * DL), 3.0)) + BB_DR * (1.0
					- pow(BB_DR / (XBB_DR * DR), 3.0)));
		FunctGroupArray[guild].processProps[cohort].growth = max(0.0, potential_BB);

		FunctGroupArray[guild].invertProps->uptakeDL
				= FunctGroupArray[guild].processProps[cohort].growth * BB_DL
						/ (biomass * bm->SP_prms[BBguild_id][E3_id]);
		FunctGroupArray[guild].invertProps->uptakeDR
				= FunctGroupArray[guild].processProps[cohort].growth * BB_DR
						/ (biomass * bm->SP_prms[BBguild_id][E4_id]);
		FunctGroupArray[guild].processProps[cohort].mortality = (mL_sp + (1.0
				- hO_BB) * FunctGroupArray[guild].invertProps->mO) * biomass;

		bm->calcTrackedMort[guild][cohort][0][ongoingM1_id] += (FunctGroupArray[guild].processProps[cohort].mortality * bm->SP_prms[guild][Mdt_id]);

		FunctGroupArray[guild].invertProps->prodnDR
				= (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
						- bm->SP_prms[BBguild_id][E3_id])
						+ FunctGroupArray[guild].processProps[cohort].mortality
								* bm->SP_prms[BBguild_id][FDMort_id]) * FBB_DR;
		FunctGroupArray[guild].invertProps->prodnDON
				= (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
						- bm->SP_prms[BBguild_id][E3_id])
						+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0
								- bm->SP_prms[BBguild_id][E4_id])
						+ FunctGroupArray[guild].processProps[cohort].mortality
								* bm->SP_prms[BBguild_id][FDMort_id]) * FBB_DON
						* (1.0 - FBB_DR);
		FunctGroupArray[guild].invertProps->releaseNH
				= (FunctGroupArray[guild].invertProps->uptakeDL * (1.0
						- bm->SP_prms[BBguild_id][E3_id])) * (1.0 - FBB_DR
						- FBB_DON * (1.0 - FBB_DR))
						+ FunctGroupArray[guild].invertProps->uptakeDR * (1.0
								- bm->SP_prms[BBguild_id][E4_id]) * (1.0
								- FBB_DON * (1.0 - FBB_DR))
						+ FunctGroupArray[guild].processProps[cohort].mortality
								* (1.0 - bm->SP_prms[BBguild_id][FDMort_id]
										* FBB_DR
										- bm->SP_prms[BBguild_id][FDMort_id]
												* FBB_DON * (1.0 - FBB_DR));

		/* Diagnostic information storage */
		bm->DebugInfo[guild][sed_id][DiagnostNHsed_id]
				= FunctGroupArray[guild].invertProps->releaseNH;
		bm->DebugInfo[guild][sed_id][DiagnostDLsed_id]
				= -FunctGroupArray[guild].invertProps->uptakeDL;
		bm->DebugInfo[guild][sed_id][DiagnostDRsed_id]
				= FunctGroupArray[guild].invertProps->prodnDR
						- FunctGroupArray[guild].invertProps->uptakeDR;

	}
	return TRUE;
}
int SedBactChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild,
		int cohort) {
	bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
			= FunctGroupArray[guild].processProps[cohort].growth
					- FunctGroupArray[guild].processProps[cohort].mortality
					- bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
					- bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

	if (bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]] > BBthresh)
		bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]
				= bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]] * BBdamp;

	bm->DebugFluxInfo[guild][gain_id]
			= FunctGroupArray[guild].processProps[cohort].growth;
	bm->DebugFluxInfo[guild][loss_id]
			= FunctGroupArray[guild].processProps[cohort].mortality
			+ bm->atEcologyModule->linkageSEDMortality[bm->current_box][bm->current_layer][guild][cohort]
					+ bm->INVERT_PREYeaten[FunctGroupArray[guild].preyID];

	bm->atEcologyModule->diagFlux[FunctGroupArray[BBguild_id].prodnTracers[0]]
			= FunctGroupArray[BBguild_id].processProps[cohort].growth;
	bm->atEcologyModule->diagFlux[FunctGroupArray[BBguild_id].GrazingTracers[0]]
			= FunctGroupArray[BBguild_id].invertProps->uptakeDL
					+ FunctGroupArray[BBguild_id].invertProps->uptakeDR;

	//    if(bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
	//        fprintf(llogfp, "SedBactChangeEqn outcomes bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]] = %.10e\n", bm->atEcologyModule->sedFlux[FunctGroupArray[guild].totNTracers[0]]);
	//    }

	return TRUE;
}

int EpibenthicInvertProcess(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	double *tracerArray = getTracerArray(bm, processType);
	double biomass;
	double eatBiomass;
	double hO_SP;
	double DR = bm->atEcologyModule->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
	double area_hab;
	double NumSp, x_Sp;
	double BD = bm->atEcologyModule->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
	double BC = bm->atEcologyModule->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
	double Crwd_Effect = 1.0;
	double O2 = bm->atEcologyModule->localTracer[Oxygen_i];
	double BO = bm->atEcologyModule->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];
	double DL = bm->atEcologyModule->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
	double DCsed = bm->atEcologyModule->localSed[FunctGroupArray[DCguild_id].totNTracers[0]];
	double DLsed = bm->atEcologyModule->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
	double DRsed = bm->atEcologyModule->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];
	double MBsed = bm->atEcologyModule->localSed[FunctGroupArray[MBguild_id].totNTracers[0]];
	double sDLscale = min(1,k_refsDL/(DLsed+small_num));
	double avail_BB = 0.0;
	double biomass_correction = 0.0;
	int inv_feed_while_spawn = 1;
	int inv_spawn_now = 0;
	double inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	int sp = 0, prey = 0;
	double avail_fishfood = 0.0, grazeFISH;
	double E2_sp = bm->SP_prms[guild][E1_id];

	int predcase_sp = (int) (bm->SP_prms[guild][predcase_id]);

	if ((int) (bm->SP_prms[guild][flag_id])
			&& (int) (bm->SP_prms[guild][active_id]) && (((guild == BFFguild_id
			|| guild == BFDguild_id || guild == BMDguild_id) && (current_depth
			<= Bmindepth)) || ((guild == BFSguild_id || guild == BMLguild_id
			|| guild == BMSguild_id) && (current_depth >= Bmaxdepth)))) {

		if (predcase_sp == 3)
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);

		biomass = tracerArray[FunctGroupArray[guild].totNTracers[cohort]];
		eatBiomass = biomass;
		area_hab = getAreaHab(bm, guild, 0);

		// Get avgTcorr
		if((biomass > bm->min_pool) && bm->flag_avgTcorr_output)
			TrackTcorr(bm, llogfp, guild);


		if (FunctGroupArray[guild].diagTol < 2) {
			if (!FunctGroupArray[guild].invertProps->flagLim) {
				eatBiomass
						= max(small_num, biomass * (1.0 - biomass / (FunctGroupArray[guild].invertProps->max * area_hab + small_num)));

			} else {
				NumSp = biomass - FunctGroupArray[guild].invertProps->low
						* area_hab;
				if (NumSp > 0.0) {
					x_Sp = NumSp * MichMent(NumSp,
							FunctGroupArray[guild].invertProps->sat * area_hab);
					Crwd_Effect = 1.0 - MichMent(x_Sp,
							FunctGroupArray[guild].invertProps->thresh
									* area_hab);
				} else {
					Crwd_Effect = 1.0;
				}
				eatBiomass = biomass;
			}
		}

		hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].invertProps->KO2,
				FunctGroupArray[guild].invertProps->KO2LIM,
				FunctGroupArray[guild].invertProps->mD);

		if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop){
					fprintf(llogfp, "EpibenthicInvert process: hO_SP = %e, Crwd_Effect = %e, low = %e, area_hab = %e, sat = %e, thresh = %e\n",
							hO_SP, Crwd_Effect, FunctGroupArray[guild].invertProps->low, area_hab,
							FunctGroupArray[guild].invertProps->sat,
							FunctGroupArray[guild].invertProps->thresh);
				}

		Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed,
				bm->SP_prms[guild][KDEP_id], sDLscale, 1.0, 1.0, PREYinfo,
				&avail_BB);

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
			Avail_Fish(bm, llogfp, guild, 0,
					FunctGroupArray[guild].invertProps->sn, &avail_fishfood,
					VERTinfo);
			PREYinfo[availfish_id] = avail_fishfood;
		}else{
			PREYinfo[availfish_id] = 0;
		}

		if (guild == BMLguild_id)
			E2_sp = 0.0;

		/* All other feeding regimes */
		Eat(bm, llogfp, predcase_sp, guild, guild, 0, eatBiomass,
				FunctGroupArray[guild].invertProps->SP_C * hO_SP * Crwd_Effect,
				FunctGroupArray[guild].invertProps->mum,
				bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
				FunctGroupArray[guild].invertProps->vl,
				FunctGroupArray[guild].invertProps->ht,
				bm->SP_prms[guild][E1_id], E2_sp, bm->SP_prms[guild][E3_id],
				0.0, bm->SP_prms[guild][KDEP_id], inv_feed_while_spawn,
				inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {
			grazeFISH = GRAZEinfo[availfish_id];
			Partition_grazed_fish(bm, guild, 0,
					FunctGroupArray[guild].invertProps->sn, avail_fishfood,
					grazeFISH, VERTinfo, llogfp);
		}

		for (sp = 0; sp < nprey_id; sp++) {
			bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
			if(sp < availfish_id){
				prey = spPREYid[sp];

				switch(processType) {
					case WC:
			            biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[WC];
						break;
					case SED:
						biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[SED];
						break;
					case EPIFAUNA:
						biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[EPIFAUNA];
						break;
				}
				bm->calcMnumPerPred[prey][guild][current_id] += (GRAZEinfo[sp] * biomass_correction);
				bm->calcTrackedMort[prey][0][0][ongoingM2_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);
				bm->calcTrackedPredMort[prey][0][0][guild][ongoing_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);
			}

			/**
			if((bm->dayt > 100.0)& (bm->current_box == 7)){
				fprintf(llogfp,"Time: %e, it_count: %d, calcM-%s-pred%s: %e, GRAZEinfo: %e bm->INVERT_PREYeaten: %e (sp: %d, availfish: %d)\n",
					bm->dayt, it_count, bm->spNAME[prey], bm->spNAME[guild], bm->calcMnumPerPred[prey][guild][current_id], GRAZEinfo[sp], bm->INVERT_PREYeaten[sp], sp, availfish_id);
			}
			**/

			if ((FunctGroupArray[guild].isOncePerDt == TRUE) && (it_count == 1))
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];
		}

		if (FunctGroupArray[guild].diagTol < 2) {
			/** BFS also take up DR, leading to transfer to the bay bed  **/
			if (guild == BFFguild_id || guild == BFDguild_id)
				FunctGroupArray[guild].invertProps->transDR = DR
						* FunctGroupArray[guild].processProps[cohort].CLEAR;
			else
				FunctGroupArray[guild].invertProps->transDR = DR
						* FunctGroupArray[guild].processProps[cohort].CLEAR
						* k_trans;
		} else {
			FunctGroupArray[guild].invertProps->transDR = 0.0;
		}

		/**
		 Natural mortality.- Benthic filter feeders suffer quadratic mortality:
		 Production of detritus, release of NH3 - Benthic feeders produce both NH3 and
		 labile detritus. There are different fractions for feeding on labile detritus.
		 **/
		Invert_Activities(bm, llogfp, guild, guild, cohort, biomass,
				bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id],
				bm->SP_prms[guild][E4_id], bm->atEcologyModule->PB_DL, bm->atEcologyModule->PB_DR, bm->atEcologyModule->BB_DL,
				bm->atEcologyModule->BB_DR, p_PBben, avail_BB * p_BBben, (1.0 - hO_SP)
						* FunctGroupArray[guild].invertProps->mO, FDL_benth,
				DL, DR, DLsed * sDLscale, DRsed, PREYinfo, GRAZEinfo,
				bm->SP_prms[guild][KDEP_id]);

		if (FunctGroupArray[guild].diagTol == 2 && it_count == 1) {

			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->calcMnumPerPred[PBguild_id][guild][current_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC]);
			bm->calcMnumPerPred[BBguild_id][guild][current_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED]);
			bm->calcTrackedMort[PBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedMort[BBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[PBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[BBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);

			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id]
					+= FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProd[sed_id][DRdet_id]
					+= FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProd[sed_id][NH_id]
					+= FunctGroupArray[guild].invertProps->releaseNH;

			/* Update global fluxes */
			bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id]
					+= GRAZEinfo[DRinv_id];
			bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id]
					+= GRAZEinfo[DLinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id]
					+= GRAZEinfo[DRsedinv_id];
			bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id]
					+= GRAZEinfo[DLsedinv_id];
			bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id]
					+= FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id]
					+= FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProdGlobal[epi_id][sed_id][NH_id]
					+= FunctGroupArray[guild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNHsed_id]
					= FunctGroupArray[guild].invertProps->releaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = -GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = -GRAZEinfo[DRinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id]
					= FunctGroupArray[guild].invertProps->prodnDL
							- GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id]
					= FunctGroupArray[guild].invertProps->prodnDR
							- GRAZEinfo[DRsedinv_id];

		} else {
			bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
			bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
			bm->calcMnumPerPred[PBguild_id][guild][current_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC]);
			bm->calcMnumPerPred[BBguild_id][guild][current_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED]);
			bm->calcTrackedMort[PBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedMort[BBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[PBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
			bm->calcTrackedPredMort[BBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);

			bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
			bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
			bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
			bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
			bm->DetritusProd[sed_id][DLdet_id]
					+= FunctGroupArray[guild].invertProps->prodnDL;
			bm->DetritusProd[sed_id][DRdet_id]
					+= FunctGroupArray[guild].invertProps->prodnDR;
			bm->NutsProd[wc_id][NH_id]
					+= FunctGroupArray[guild].invertProps->releaseNH;

			/* Diagnostic information storage */
			bm->DebugInfo[guild][epi_id][DiagnostNH_id]
					= FunctGroupArray[guild].invertProps->releaseNH;
			bm->DebugInfo[guild][epi_id][DiagnostDL_id] = -GRAZEinfo[DLinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDR_id] = -GRAZEinfo[DRinv_id]
					- FunctGroupArray[guild].invertProps->transDR
							/ wcLayerThick;
			bm->DebugInfo[guild][epi_id][DiagnostDLsed_id]
					= FunctGroupArray[guild].invertProps->prodnDL
							- GRAZEinfo[DLsedinv_id];
			bm->DebugInfo[guild][epi_id][DiagnostDRsed_id]
					= FunctGroupArray[guild].invertProps->prodnDR
							- GRAZEinfo[DRsedinv_id]
							+ FunctGroupArray[guild].invertProps->transDR
									/ wcLayerThick;
		}

		if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart
				&& bm->dayt < bm->checkstop) {
			printEatDiagnostics(bm, logfp, guild, processType, 1);
			fprintf(
					llogfp,
					"Epibenthic_Invert_Process outcome DetritusProd[sed_id][DLdet_id = %.20e, NutsProd[sed_id][NH_id] = %.20e\n",
					bm->DetritusProd[sed_id][DLdet_id], bm->NutsProd[sed_id][NH_id]);
		}
	} else {

		FunctGroupArray[guild].invertProps->transDR = 0.0;
	}


	return TRUE;
}

int SedEpOtherProcess(MSEBoxModel *bm, FILE *llogfp, int processType,
		int guild, int cohort) {
	double depth_scalar;
	int flag_sp, active_sp, predcase_sp;
	double avail_BB = 0.0, avail_PS = 0.0, avail_DF = 0.0, avail_PL = 0.0;
	double biomass, eatBiomass;
	double biomass_correction = 0.0;
	double hO_SP;
	double BD = bm->atEcologyModule->localSed[FunctGroupArray[BDguild_id].totNTracers[0]];
	double BC = bm->atEcologyModule->localSed[FunctGroupArray[BCguild_id].totNTracers[0]];
	double O2 = bm->atEcologyModule->localTracer[Oxygen_i];
	double BO = bm->atEcologyModule->localSed[FunctGroupArray[BOguild_id].totNTracers[0]];
	double DL = bm->atEcologyModule->localTracer[FunctGroupArray[DLguild_id].totNTracers[0]];
	double DR = bm->atEcologyModule->localTracer[FunctGroupArray[DRguild_id].totNTracers[0]];
	double DCsed = bm->atEcologyModule->localSed[FunctGroupArray[DCguild_id].totNTracers[0]];
	double DLsed = bm->atEcologyModule->localSed[FunctGroupArray[DLguild_id].totNTracers[0]];
	double DRsed = bm->atEcologyModule->localSed[FunctGroupArray[DRguild_id].totNTracers[0]];
	double sDLscale = min(1,k_refsDL/(DLsed+small_num));
	int inv_feed_while_spawn = 1;
	int inv_spawn_now = 0;
	double inv_mat_pcnt = 0.0; // As want all to spawn as included in growth for invertebrate pools
	int sp, prey = 0;
	double PLsed = bm->atEcologyModule->localSed[FunctGroupArray[PLguild_id].totNTracers[0]];
	double PSsed = bm->atEcologyModule->localSed[FunctGroupArray[PSguild_id].totNTracers[0]];
	double DFsed = bm->atEcologyModule->localSed[FunctGroupArray[DFguild_id].totNTracers[0]];
	double MBsed = bm->atEcologyModule->localSed[FunctGroupArray[MBguild_id].totNTracers[0]];

	flag_sp = (int) (bm->SP_prms[guild][flag_id]);
	biomass = bm->atEcologyModule->localEpi[FunctGroupArray[guild].totNTracers[cohort]];

	// Get avgTcorr
	if((biomass > bm->min_pool) && bm->flag_avgTcorr_output)
		TrackTcorr(bm, llogfp, guild);

	active_sp = (int) (bm->SP_prms[guild][active_id]);
	predcase_sp = (int) (bm->SP_prms[guild][predcase_id]);
	if (flag_sp && active_sp) {
		if (FunctGroupArray[BGguild_id].invertProps->flagLim)
			eatBiomass
					= max(small_num, biomass * (1.0 - biomass / FunctGroupArray[guild].invertProps->max));
		else
			eatBiomass = biomass;

		hO_SP = Oxygen(bm->O2case, O2, FunctGroupArray[guild].invertProps->KO2,
				FunctGroupArray[guild].invertProps->KO2LIM,
				FunctGroupArray[guild].invertProps->mD);

		Prey_Avail(bm, llogfp, guild, BO, BD, BC, MBsed, DLsed, DRsed, DCsed,
				bm->SP_prms[guild][KDEP_id], sDLscale, 1.0, 1.0, PREYinfo,
				&avail_BB);

		/* BG can access PS and PL in the sediiment */
		Avail(0, PSsed, bm->SP_prms[guild][KDEP_id], &avail_PS);
		Avail(0, DFsed, bm->SP_prms[guild][KDEP_id], &avail_DF);
		Avail(0, PLsed, bm->SP_prms[guild][KDEP_id], &avail_PL);

		/* Depth correct */
		if (bm->SP_prms[guild][KDEP_id] < O2depth) {
			depth_scalar = (O2depth - bm->SP_prms[guild][KDEP_id]) / (O2depth
					+ small_num);
			avail_PL = avail_PL * depth_scalar;
			avail_PS = avail_PS * depth_scalar;
			avail_DF = avail_DF * depth_scalar;
		}

		/* Update prey availability */
		PREYinfo[PSinv_id] = avail_PS;
		PREYinfo[DFinv_id] = avail_DF;
		PREYinfo[PLinv_id] = avail_PL;

		if (predcase_sp == 3)
			quit("Invalid predcase for %s\n", bm->spNAME[guild]);
		else {
			/* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
			 the total population size that benthic deposit feeders can grow to, as they are
			 restricted to the oxygenated zone and so have a limited habitat  */
			Eat(bm, llogfp, predcase_sp, guild, guild, 0,
					eatBiomass,
					FunctGroupArray[guild].invertProps->SP_C * hO_SP,
					FunctGroupArray[guild].invertProps->mum,
					bm->SP_prms[guild][KL_id], bm->SP_prms[guild][KU_id],
					FunctGroupArray[guild].invertProps->vl,
					FunctGroupArray[guild].invertProps->ht, 0.0,
					bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id], 0.0,
					bm->SP_prms[guild][KDEP_id], inv_feed_while_spawn,
					inv_spawn_now, inv_mat_pcnt, PREYinfo, GRAZEinfo);
		}

		for (sp = 0; sp < nprey_id; sp++) {
			// BUG FIX.
			prey = spPREYid[sp];
			if (FunctGroupArray[prey].isWCActiveOnly == FALSE) {
			//	if (sp != PSinv_id && sp != DFinv_id && sp != PLinv_id) {
				bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
				bm->INVERT_PREYeatenGlobal[epi_id][sp] += GRAZEinfo[sp];

				if(sp < availfish_id){
					prey = spPREYid[sp];
					switch(processType) {
						case WC:
							biomass_correction =  bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[WC];
							break;
						case SED:
							biomass_correction = bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[SED];
							break;
						case EPIFAUNA:
							biomass_correction = bm->boxes[bm->current_box].area * FunctGroupArray[prey].habitatCoeffs[EPIFAUNA];
							break;
					}

					bm->calcMnumPerPred[prey][guild][current_id] += (GRAZEinfo[sp] * biomass_correction);
					bm->calcTrackedMort[prey][0][0][ongoingM2_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);
					bm->calcTrackedPredMort[prey][0][0][guild][ongoing_id] += (GRAZEinfo[sp] * biomass_correction * bm->SP_prms[prey][Mdt_id]);

				}

				/**
				if((bm->dayt > 100.0)& (bm->current_box == 7)){
					fprintf(llogfp,"Time: %e, it_count: %d, calcM-%s-pred%s: %e, GRAZEinfo: %e bm->INVERT_PREYeaten: %e (sp: %d, availfish: %d)\n",
						bm->dayt, it_count, bm->spNAME[prey], bm->spNAME[guild], bm->calcMnumPerPred[prey][guild][current_id], GRAZEinfo[sp], bm->INVERT_PREYeaten[sp], sp, availfish_id);
				}
				**/
			}
		}

		FunctGroupArray[PSguild_id].invertProps->BGgrazeSed
				= GRAZEinfo[PSinv_id];
		FunctGroupArray[DFguild_id].invertProps->BGgrazeSed
				= GRAZEinfo[DFinv_id];
		FunctGroupArray[PLguild_id].invertProps->BGgrazeSed
				= GRAZEinfo[PLinv_id];

		FunctGroupArray[guild].processProps[cohort].GrazeLive
				+= FunctGroupArray[PSguild_id].invertProps->BGgrazeSed
						+ FunctGroupArray[DFguild_id].invertProps->BGgrazeSed
						+ FunctGroupArray[PLguild_id].invertProps->BGgrazeSed;

		Invert_Activities(bm, llogfp, guild, guild, cohort, biomass,
				bm->SP_prms[guild][E1_id], bm->SP_prms[guild][E3_id],
				bm->SP_prms[guild][E4_id], bm->atEcologyModule->PB_DL, bm->atEcologyModule->PB_DR, bm->atEcologyModule->BB_DL,
				bm->atEcologyModule->BB_DR, p_PBben, avail_BB * p_BBben, (1.0 - hO_SP)
						* FunctGroupArray[guild].invertProps->mO, FDL_benth,
				DL, DR, DLsed * sDLscale, DRsed, PREYinfo, GRAZEinfo,
				bm->SP_prms[guild][KDEP_id]);

		bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
		bm->calcMnumPerPred[PBguild_id][guild][current_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC]);
		bm->calcMnumPerPred[BBguild_id][guild][current_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED]);
		bm->calcTrackedMort[PBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
		bm->calcTrackedMort[BBguild_id][0][0][ongoingM2_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);
		bm->calcTrackedPredMort[PBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[PBinv_id] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[WC] * bm->SP_prms[PBguild_id][Mdt_id]);
		bm->calcTrackedPredMort[BBguild_id][0][0][guild][ongoing_id] += (GRAZEinfo[BBinv_id] * bm->boxes[bm->current_box].sm.dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[sp].habitatCoeffs[SED] * bm->SP_prms[BBguild_id][Mdt_id]);

		bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
		bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
		bm->DetritusProd[sed_id][DLdet_id]
				+= FunctGroupArray[guild].invertProps->prodnDL;
		bm->DetritusProd[sed_id][DRdet_id]
				+= FunctGroupArray[guild].invertProps->prodnDR;
		bm->NutsProd[sed_id][NH_id]
				+= FunctGroupArray[guild].invertProps->releaseNH;

		/* Update global fluxes */
		bm->INVERT_PREYeatenGlobal[epi_id][PBinv_id] += GRAZEinfo[PBinv_id];
		bm->INVERT_PREYeatenGlobal[epi_id][BBinv_id] += GRAZEinfo[BBinv_id];
		bm->DetritusLostGlobal[epi_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
		bm->DetritusLostGlobal[epi_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
		bm->DetritusLostGlobal[epi_id][sed_id][DRdet_id]
				+= GRAZEinfo[DRsedinv_id];
		bm->DetritusLostGlobal[epi_id][sed_id][DLdet_id]
				+= GRAZEinfo[DLsedinv_id];
		bm->DetritusProdGlobal[epi_id][sed_id][DLdet_id]
				+= FunctGroupArray[guild].invertProps->prodnDL;
		bm->DetritusProdGlobal[epi_id][sed_id][DRdet_id]
				+= FunctGroupArray[guild].invertProps->prodnDR;
		bm->NutsProdGlobal[epi_id][sed_id][NH_id]
				+= FunctGroupArray[guild].invertProps->releaseNH;

		/* Diagnostic information storage */
		bm->DebugInfo[guild][epi_id][DiagnostNHsed_id]
				= FunctGroupArray[guild].invertProps->releaseNH;
		bm->DebugInfo[guild][epi_id][DiagnostDL_id] = -GRAZEinfo[DLinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDR_id] = -GRAZEinfo[DRinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDLsed_id]
				= FunctGroupArray[guild].invertProps->prodnDL
						- GRAZEinfo[DLsedinv_id];
		bm->DebugInfo[guild][epi_id][DiagnostDRsed_id]
				= FunctGroupArray[guild].invertProps->prodnDR
						- GRAZEinfo[DRsedinv_id];

	} else {
		FunctGroupArray[PSguild_id].invertProps->BGgrazeSed = 0.0;
		FunctGroupArray[DFguild_id].invertProps->BGgrazeSed = 0.0;
		FunctGroupArray[PLguild_id].invertProps->BGgrazeSed = 0.0;
	}
	if (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart
			&& bm->dayt < bm->checkstop) {
		printEatDiagnostics(bm, logfp, guild, processType, 1);
		fprintf(
				llogfp,
				"Sediment_Epi_Other_Process outcome DetritusProd[sed_id][DLdet_id = %.20e, NutsProd[sed_id][NH_id] = %.20e\n",
				bm->DetritusProd[sed_id][DLdet_id], bm->NutsProd[sed_id][NH_id]);
	}
	return TRUE;
}
