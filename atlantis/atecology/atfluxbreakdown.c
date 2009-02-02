/**************************************************************************//**
\file
\brief C file for handling diagnostic printouts
\ingroup atecology

   File:	atfluxbreakdown.c
   Author:	Beth Fulton
   Created:	8/9/2005
   Purpose:	C file for handling diagnostic printouts
   Revisions: 8/9/2004 Created flux printout routines

		5/12/2008 Beth Fulton
			Tried to bring the flux printouts into line with the new FunctGroupArray usage and loops

		02-02-2009 Beth Fulton
		Changed all use of wc_id, sed_id and epi_id to WC, SED and EPIFAUNA.
		Changed the MaxFluxCheck and PrintFlux functions to no longer expect the NETflux, Sedflux and epiflux arrays
		and to use the bm->atEcologyModule tracer arrays instead.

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
void MaxFluxCheck(MSEBoxModel *bm, double ***spSPinfo, int callerid, int *fluxsp, int *fluxid, int *fluxpool, int *fluxn, FILE *llogfp)
{
	int ans = 0, fluxnum = 0, fcnum = 0, flux_sp = 0, flagsp = 0;
	double maxflux = -MAXDOUBLE, valcheck = 0;
	int fgIndex, n;

	ans = -1;
	fluxnum = -1;
	fcnum = 0;

	switch(callerid){
	case WC:		/* Watercolumn box */

		/* Check to see if ecological group responsible for maxflux */
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			flagsp = (int)(bm->SP_prms[fgIndex][flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[WC] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							valcheck = (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*VERTinfo[fgIndex][n][DEN_id] / bm->cell_vol;
                			if(fabs(valcheck) > maxflux) {
								ans = FunctGroupArray[fgIndex].totNTracers[n];
								maxflux = valcheck;
								flux_sp = fgIndex;
								fluxnum = WC;
								fcnum = n;
							}
							valcheck = (FunctGroupArray[fgIndex].processProps[n].dead + bm->VERT_PREYeaten[fgIndex][n])*(VERTinfo[fgIndex][n][SN_id] + VERTinfo[fgIndex][n][RN_id]) / bm->cell_vol;
							if(fabs(valcheck) > maxflux) {
								ans = -fgIndex;
								maxflux = valcheck;
								flux_sp = fgIndex;
								fluxnum = death_id;
								fcnum = n;
							}
							valcheck = (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*VERTinfo[fgIndex][n][DEN_id] / bm->cell_vol;
							if(fabs(valcheck) > maxflux){
								ans = -fgIndex;
								maxflux = valcheck;
								flux_sp = fgIndex;
								fluxnum = growth_id;
								fcnum = n;
							}
						}
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
                			if(fabs(bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]]) > maxflux) {
								ans = FunctGroupArray[fgIndex].totNTracers[n];
								maxflux = bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]];
								flux_sp = fgIndex;
								fluxnum = WC;
								fcnum = n;
							}
						}
						break;
					case BIOMASS:
						if(fabs(bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]) > maxflux) {
							ans = FunctGroupArray[fgIndex].totNTracers[0];
							maxflux = bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]];
							flux_sp = fgIndex;
							fluxnum = WC;
						}
						break;
				}
			}
		}
		/* If it wasn't one of those then it'll be a nutrient - base it on N, but may need to include Si */
		if(fabs(bm->atEcologyModule->tracerFlux[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = bm->atEcologyModule->tracerFlux[NH3_i];
			fluxnum = WC;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->tracerFlux[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = bm->atEcologyModule->tracerFlux[NO3_i];
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->tracerFlux[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = bm->atEcologyModule->tracerFlux[DON_i];
			flux_sp = bm->K_num_tot_sp;
		}
		break;
	case SED:		/* Sediment box */

		/* Check to see if ecological group responsible for maxflux */
		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			flagsp = (int)(bm->SP_prms[fgIndex][flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[SED] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						quit("Currently no age structured groups allowed inside the sediments (at least in maxflux) - if this is allowed now recode this fluxcheck\n");
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
                			if(fabs(bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]]) > maxflux) {
								ans = FunctGroupArray[fgIndex].totNTracers[n];
								maxflux = bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]];
								flux_sp = fgIndex;
								fluxnum = SED;
								fcnum = n;
							}
						}
						break;
					case BIOMASS:
						if(fabs(bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]) > maxflux) {
							ans = FunctGroupArray[fgIndex].totNTracers[0];
							maxflux = bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]];
							flux_sp = fgIndex;
							fluxnum = SED;
						}
						break;
				}
			}
		}
		/* If it wasn't one of those then it'll be a nutrient - base it on N, but may need to include Si  */
		if(fabs(bm->atEcologyModule->sedFlux[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = bm->atEcologyModule->sedFlux[NH3_i];
			fluxnum = SED;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->sedFlux[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = bm->atEcologyModule->sedFlux[NO3_i];
			fluxnum = SED;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->sedFlux[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = bm->atEcologyModule->sedFlux[DON_i];
			fluxnum = SED;
			flux_sp = bm->K_num_tot_sp;
		}
		break;
	case EPIFAUNA:		/* Epibenthic box */

		for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			flagsp = (int)(bm->SP_prms[fgIndex][flag_id]);
			if(flagsp){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
							quit("Currently no age structured 2D epibenthos allowed as yet - if this is allowed now recode this fluxcheck\n");
						} else if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[SED] > 0){
							quit("Currently no age structured groups allowed inside the sediments (at least in maxflux) - if this is allowed now recode this fluxcheck\n");
						} else {
                			for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
								valcheck = (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*VERTinfo[fgIndex][n][DEN_id] / bm->cell_vol;
								if(fabs(valcheck) > maxflux) {
									ans = FunctGroupArray[fgIndex].totNTracers[0];
									maxflux = valcheck;
									flux_sp = fgIndex;
									fluxnum = WC;
									fcnum = 0;
								}
								valcheck = (FunctGroupArray[fgIndex].processProps[n].dead + bm->VERT_PREYeaten[fgIndex][n])*(VERTinfo[fgIndex][n][SN_id] + VERTinfo[fgIndex][n][RN_id]) / bm->cell_vol;
								if(fabs(valcheck) > maxflux) {
									ans = -fgIndex;
									maxflux = valcheck;
									flux_sp = fgIndex;
									fluxnum = death_id;
									fcnum = n;
								}
								valcheck = (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*VERTinfo[fgIndex][n][DEN_id] / bm->cell_vol;
								if(fabs(valcheck) > maxflux){
									ans = -fgIndex;
									maxflux = valcheck;
									flux_sp = fgIndex;
									fluxnum = growth_id;
									fcnum = n;
								}
							}
						}
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
								if(fabs(bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[n]]) > maxflux) {
									ans = FunctGroupArray[fgIndex].totNTracers[n];
									maxflux = bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[n]];
									flux_sp = fgIndex;
									fluxnum = EPIFAUNA;
								}
							} else {
                				if(fabs(bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]]) > maxflux) {
									ans = FunctGroupArray[fgIndex].totNTracers[n];
									maxflux = bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]];
									fluxnum = WC;
									flux_sp = fgIndex;
									fcnum = n;
								}
                				if(fabs(bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]]) > maxflux) {
									ans = FunctGroupArray[fgIndex].totNTracers[n];
									maxflux = bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]];
									fluxnum = SED;
									flux_sp = fgIndex;
									fcnum = n;
								}
							}
						}
						break;
					case BIOMASS:
						if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
							if(fabs(bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[0]]) > maxflux) {
								ans = FunctGroupArray[fgIndex].totNTracers[0];
								maxflux = bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[0]];
								flux_sp = fgIndex;
								fluxnum = EPIFAUNA;
							}
						} else {
							if(fabs(bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]) > maxflux) {
								ans = FunctGroupArray[fgIndex].totNTracers[0];
								maxflux = bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]];
								fluxnum = WC;
								flux_sp = fgIndex;
							}
							if(fabs(bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]) > maxflux) {
								ans = FunctGroupArray[fgIndex].totNTracers[0];
								maxflux = bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]];
								fluxnum = SED;
								flux_sp = fgIndex;
							}
						}
						break;
				}
			}
		}

		/* If it wasn't one of those then it'll be a nutrient - base it on N, but may need to include Si */
		if(fabs(bm->atEcologyModule->tracerFlux[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = bm->atEcologyModule->tracerFlux[NH3_i];
			fluxnum = WC;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->tracerFlux[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = bm->atEcologyModule->tracerFlux[NO3_i];
			fluxnum = WC;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->tracerFlux[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = bm->atEcologyModule->tracerFlux[DON_i];
			fluxnum = WC;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->sedFlux[NH3_i]) > maxflux) {
			ans = NH3_i;
			maxflux = bm->atEcologyModule->sedFlux[NH3_i];
			fluxnum = SED;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->sedFlux[NO3_i]) > maxflux) {
			ans = NO3_i;
			maxflux = bm->atEcologyModule->sedFlux[NO3_i];
			fluxnum = SED;
			flux_sp = bm->K_num_tot_sp;
		}
		if(fabs(bm->atEcologyModule->sedFlux[DON_i]) > maxflux) {
			ans = DON_i;
			maxflux = bm->atEcologyModule->sedFlux[DON_i];
			fluxnum = SED;
			flux_sp = bm->K_num_tot_sp;
		}
		break;
	default:
		quit("No such callerid defined for MaxFluxCheck - how did it get here?\n");
		break;

	}

	*fluxid = ans;
	*fluxpool = fluxnum;
	*fluxn = fcnum;
	*fluxsp = flux_sp;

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

	if(level_id == WC)
		location = loc1;
	else if(level_id == SED)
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
void PrintFlux(MSEBoxModel *bm, int level_id, double ***spSPinfo, int qnancheck_id, double wcFlux, double wcFlux1,
			   double wcFlux2, double wcFlux3, double wcFlux4, double smFlux, double epiFlux,
			   double TotFlux, double FishingFlux, FILE *llogfp)
{
	int n = 0;
	int fgIndex;
	int flagsp;
	int vert_note = 0;

	switch(level_id){
	case WC:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"day: %.6e, box: %d, layer: %d\n", bm->dayt, bm->current_box, bm->current_layer);

		for(fgIndex = bm->K_num_tot_sp-1; fgIndex > -1; fgIndex--){
			flagsp = (int)(bm->SP_prms[fgIndex][flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[WC] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						if(it_count == 1){
							for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
								fprintf(llogfp,"%s-%d growth flux: %.6e\n", FunctGroupArray[fgIndex].fullName, n, (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*spSPinfo[fgIndex][n][DEN_id] / bm->cell_vol);
								fprintf(llogfp,"%s-%d mortality flux: %.6e (eaten: %.6e)\n", FunctGroupArray[fgIndex].fullName, n,
									(FunctGroupArray[fgIndex].processProps[n].dead + bm->VERT_PREYeaten[fgIndex][n])*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol,
									bm->VERT_PREYeaten[fgIndex][n]*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol);
							}
						} else {
							vert_note = 1;
						}
						break;
					case AGE_STRUCTURED_BIOMASS:
						/*
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"%s-%d (%s-%d) N flux: %.6e\n",  FunctGroupArray[fgIndex].fullName, n, bm->spNAME[fgIndex], n, NETFLUX[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						*/
						fprintf(llogfp,"%s (%s) N flux: %.6e\n", FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						fprintf(llogfp,"WARNING: Could be any of the %d cohorts doing this\n",FunctGroupArray[fgIndex].numCohorts);
						break;
					case BIOMASS:
						fprintf(llogfp,"%s (%s) N flux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			}
		}
		fprintf(llogfp,"Ammonium N flux: %.6e\n", bm->atEcologyModule->tracerFlux[NH3_i]);
		fprintf(llogfp,"Nitrate N flux: %.6e\n", bm->atEcologyModule->tracerFlux[NO3_i]);
		fprintf(llogfp,"DON flux: %.6e\n", bm->atEcologyModule->tracerFlux[DON_i]);

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, layer: %d, on day: %.6e, wcFlux: %.6e (wcFlux1: %.6e, wcFlux2: %.6e, wcFlux3: %.6e, wcFishing: %.6e)\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, layer: %d, on day: %.6e, wcFlux: %.6e (wcFlux1: %.6e, wcFlux2: %.6e, wcFlux3: %.6e, wcFishing: %.6e)\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, layer: %d, on day: %.6e, wcFlux: %.6e (wcFlux1: %.6e, wcFlux2: %.6e, wcFlux3: %.6e, wcFishing: %.6e)\n",
				bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, FishingFlux);
		}
		fprintf(llogfp,"where wcFlux1 is nutrients and small plankton, wcFlux2 is vertebrates and wcFlux3 is large zooplankton, cephalopods and prawns\n");
		break;
	case SED:

		fprintf(llogfp,"\n");
		fprintf(llogfp,"day: %.6e, box: %d\n", bm->dayt, bm->current_box);

		for(fgIndex = bm->K_num_tot_sp-1; fgIndex > -1; fgIndex--){
			flagsp = (int)(bm->SP_prms[fgIndex][flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[SED] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						/* Nothing to do here as yet */
						break;
					case AGE_STRUCTURED_BIOMASS:
						/*
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"sed%s-%d (%s-%d) N sedflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, n, bm->spNAME[fgIndex], n, bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						*/
						fprintf(llogfp,"sed%s (%s) N sedflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						fprintf(llogfp,"WARNING: Could be any of the %d cohorts doing this\n",FunctGroupArray[fgIndex].numCohorts);
						break;
					case BIOMASS:
						fprintf(llogfp,"sed%s (%s) N sedflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			}
		}

		fprintf(llogfp,"Ammonium N sedflux: %.6e, NH*spor: %.6e\n", bm->atEcologyModule->sedFlux[NH3_i], bm->atEcologyModule->sedFlux[NH3_i]*sporosity);
		fprintf(llogfp,"Nitrate N sedflux: %.6e, NO*spor: %.6e\n", bm->atEcologyModule->sedFlux[NO3_i], bm->atEcologyModule->sedFlux[NO3_i]*sporosity);
		fprintf(llogfp,"DON sedflux: %.6e, DON*spor: %.6e\n", bm->atEcologyModule->sedFlux[DON_i], bm->atEcologyModule->sedFlux[DON_i]*sporosity);
		fprintf(llogfp,"sporosity: %.6e\n", sporosity);
		fprintf(llogfp,"Denitrification flux: %.6e\n", bm->atEcologyModule->sedFlux[Denitrification_i]);

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, layer: %d on day: %.6e, smflux: %.6e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, layer: %d on day: %.6e, smflux: %.6e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, layer: %d on day: %.6e, smflux: %.6e\n",
				bm->current_box, bm->current_layer, bm->dayt, smFlux);
		}
		break;
	case EPIFAUNA:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"day: %.6e, box: %d\n", bm->dayt, bm->current_box);

		for(fgIndex = bm->K_num_tot_sp-1; fgIndex > -1; fgIndex--){
			flagsp = (int)(bm->SP_prms[fgIndex][flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[WC] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						if(it_count == 1){
							for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
								fprintf(llogfp,"%s-%d growth epiflux: %.6e\n", FunctGroupArray[fgIndex].fullName, n, (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*spSPinfo[fgIndex][n][DEN_id] / bm->cell_vol);
								fprintf(llogfp,"%s-%d mortality epiflux: %.6e (eaten: %.6e)\n", FunctGroupArray[fgIndex].fullName, n,
									(FunctGroupArray[fgIndex].processProps[n].dead + bm->VERT_PREYeaten[fgIndex][n])*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol,
									bm->VERT_PREYeaten[fgIndex][n]*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol);
							}
						} else {
							vert_note = 1;
						}
						break;
					case AGE_STRUCTURED_BIOMASS:
						/*
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"%s-%d (%s-%d) N epiflux: %.6se\n",  FunctGroupArray[fgIndex].fullName, n, bm->spNAME[fgIndex], n, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						*/
						fprintf(llogfp,"%s (%s) N epiflux: %.6e\n", FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						fprintf(llogfp,"WARNING: Could be any of the %d cohorts doing this\n",FunctGroupArray[fgIndex].numCohorts);
						break;
					case BIOMASS:
						fprintf(llogfp,"%s (%s) N epiflux: %.6e\n", FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			} else if(FunctGroupArray[fgIndex].habitatCoeffs[SED] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						/* Nothing to do here as yet */
						break;
					case AGE_STRUCTURED_BIOMASS:
						/*
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"sed%s-%d (%s-%d) N epiflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, n, bm->spNAME[fgIndex], n, bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						*/
						fprintf(llogfp,"sed%s (%s) N epiflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						fprintf(llogfp,"WARNING: Could be any of the %d cohorts doing this\n",FunctGroupArray[fgIndex].numCohorts);
						break;
					case BIOMASS:
						fprintf(llogfp,"sed%s (%s) N epiflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			} else if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						/* Nothing to do here as yet */
						fprintf(llogfp,"No 2D age structured groups allowed as yet - check and rewrite this code if now untrue\n");
						break;
					case AGE_STRUCTURED_BIOMASS:
						/*
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"sed%s-%d (%s-%d) N epiflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, n, bm->spNAME[fgIndex], n, bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						*/
						fprintf(llogfp,"sed%s (%s) N epiflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						fprintf(llogfp,"WARNING: Could be any of the %d cohorts doing this\n",FunctGroupArray[fgIndex].numCohorts);
						break;
					case BIOMASS:
						fprintf(llogfp,"sed%s (%s) N epiflux: %.6e\n",  FunctGroupArray[fgIndex].fullName, bm->spNAME[fgIndex], bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			}
		}

		if(vert_note){
			fprintf(llogfp,"Imbalance did not include vertebrates in this case\n");
		}

		if(qnancheck_id == qnancheck){
			fprintf(llogfp,"Got an QNAN result box: %d, on day: %.6e, wcflux: %.6e, smflux: %.6e, epiflux: %.6e, Totflux: %.6e (with wcFishing: %.6e)\n",
					bm->current_box, bm->dayt, wcFlux, smFlux, epiFlux, TotFlux, FishingFlux);
		} else if(qnancheck_id == noqnanverbose){
			fprintf(llogfp,"box: %d, on day: %.6e, wcflux: %.6e (wcFlux1: %.6e, wcFlux2: %.6e, wcFlux3: %.6e, wcFlux4: %.6e), smflux: %.6e, epiflux: %.6e (epiFishing: %.6e), Totflux: %.6e\n",
				bm->current_box, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3, wcFlux4, smFlux, epiFlux, FishingFlux, TotFlux);
		} else {
			fprintf(llogfp,"balance check fail box: %d, on day: %.6e, wcflux: %.6e (wcFlux1: %.6e, wcFlux2: %.6e, wcFlux3: %.6e, wcFlux4: %.6e), smflux: %.6e, epiflux: %.6e (epiFishing: %.6e), Totflux: %.6e\n",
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
			case WC:
				for(prey = 0; prey <= DCguild_id; prey++)
					fprintf(llogfp, "wc %s, %s, spEat[%d][%d] = %e\n", FunctGroupArray[printGuild].groupCode, FunctGroupArray[prey].groupCode, printGuild, prey, bm->pSPeat[printGuild][prey]);
				break;
			case SED:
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
			case EPIFAUNA:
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
        case WC:
            fprintf(llogfp, "preyEaten %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeaten[guild]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeatenGlobal[processType][guild]);
            break;
        case SED:
            fprintf(llogfp, "preyEaten %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeaten[guild]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], bm->INVERT_PREYeatenGlobal[processType][guild]);
            break;
        case EPIFAUNA:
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
        case WC:
            fprintf(llogfp, "grazeInfo %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], GRAZEinfo[guild]);
            break;
        case SED:
            fprintf(llogfp, "grazeInfo %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], GRAZEinfo[guild]);
            break;
        case EPIFAUNA:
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
        case WC:
            fprintf(llogfp, "preyValue %s (%d) wc %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], PREYinfo[guild]);
            break;
        case SED:
            fprintf(llogfp, "preyValue %s (%d) sed %.14e\n", FunctGroupArray[spPREYid[printGuild]].groupCode, spPREYid[printGuild], PREYinfo[guild]);
            break;
        case EPIFAUNA:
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
        case WC:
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

        case SED:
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

        case EPIFAUNA:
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
            case WC:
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

            case SED:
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

            case EPIFAUNA:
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


