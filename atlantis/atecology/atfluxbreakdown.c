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

		03-02-2009 Bec Gorton
		Changed the age structured biomass tracer output to show the adult and juv tracer values.

		11-04-5009 Bec Gorton
		Changed the printFlux code to use the PhysioChem tracer array to print
		out the physic chem tracer information to the log file.

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include "atecology.h"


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
			flagsp = (int)(FunctGroupArray[fgIndex].speciesParams[flag_id]);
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
			flagsp = (int)(FunctGroupArray[fgIndex].speciesParams[flag_id]);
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
			flagsp = (int)(FunctGroupArray[fgIndex].speciesParams[flag_id]);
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

	if(level_id == wc_id)
		location = loc1;
	else if(level_id == sed_id)
		location = loc2;
	else
		location = loc3;

	if(bm->checkNH || qnancall){
		/* Output NH */
		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %swcFluxNH: %e (it_count %d)\n",
			bm->dayt, bm->current_box, bm->current_layer, location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostNH_id], it_count);

		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_wcFluxNH: %e\n",
				location, FunctGroupArray[i].groupCode, bm->atEcologyModule->DebugInfo[i][level_id][DiagnostNH_id]);
		}
		fprintf(llogfp,"%sRemin_wcFluxNH: %e\n", location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostNH_id]);

		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %ssedFluxNH: %e (it_count %d)\n",
			bm->dayt, bm->current_box, bm->current_layer, location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostNHsed_id], it_count);

		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_sedFluxNH: %e\n",
				location, FunctGroupArray[i].groupCode, bm->atEcologyModule->DebugInfo[i][level_id][DiagnostNHsed_id]);
		}
		fprintf(llogfp,"%sRemin_sedFluxNH: %e\n", location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostNHsed_id]);

	}

	if(bm->checkDL || qnancall){
		/* Output DL */
		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %swcFluxDL: %e (it_count %d)\n",
			bm->dayt, bm->current_box, bm->current_layer, location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDL_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_wcFluxDL: %e\n",
				location, FunctGroupArray[i].groupCode, bm->atEcologyModule->DebugInfo[i][level_id][DiagnostDL_id]);
		}
		fprintf(llogfp,"%sRemin_wcFluxDL: %e\n", location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDL_id]);

		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %ssedFluxDL: %e (it_count %d)\n",
			bm->dayt, bm->current_box, bm->current_layer, location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDLsed_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_sedFluxDL: %e\n",
				location, FunctGroupArray[i].groupCode, bm->atEcologyModule->DebugInfo[i][level_id][DiagnostDLsed_id]);
		}
		fprintf(llogfp,"%sRemin_sedFluxDL: %e\n", location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDLsed_id]);

	}

	if(bm->checkDR || qnancall){
		/* Output DR */
		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %swcFluxDR: %e (it_count %d)\n",
			bm->dayt, bm->current_box, bm->current_layer, location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDR_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_wcFluxDR: %e\n",
				location, FunctGroupArray[i].groupCode, bm->atEcologyModule->DebugInfo[i][level_id][DiagnostDR_id]);
		}
		fprintf(llogfp,"%sRemin_wcFluxDR: %e\n", location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDR_id]);

		fprintf(llogfp,"\nTime: %e, box%d-layer%d, %ssedFluxDR: %e (it_count %d)\n",
			bm->dayt, bm->current_box, bm->current_layer, location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp+1][level_id][DiagnostDRsed_id], it_count);
		for(i=0; i<bm->K_num_tot_sp; i++){
			fprintf(llogfp,"%s%s_sedFluxDR: %e\n",
				location, FunctGroupArray[i].groupCode, bm->atEcologyModule->DebugInfo[i][level_id][DiagnostDRsed_id]);
		}
		fprintf(llogfp,"%sRemin_sedFluxDR: %e\n", location, bm->atEcologyModule->DebugInfo[bm->K_num_tot_sp][level_id][DiagnostDRsed_id]);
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
	int fgIndex, index;
	int flagsp;
	int vert_note = 0;

	switch(level_id){
	case WC:
		fprintf(llogfp,"\n");
		fprintf(llogfp,"day: %.6e, box: %d, layer: %d\n", bm->dayt, bm->current_box, bm->current_layer);

		for(fgIndex = bm->K_num_tot_sp-1; fgIndex > -1; fgIndex--){
			flagsp = (int)(FunctGroupArray[fgIndex].speciesParams[flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[WC] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						if(it_count == 1){
							for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
								fprintf(llogfp,"%s-%d growth flux: %.20e\n", FunctGroupArray[fgIndex].fullName, n, (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*spSPinfo[fgIndex][n][DEN_id] / bm->cell_vol);
								fprintf(llogfp,"%s-%d mortality flux: %.20e (eaten: %.20e)\n", FunctGroupArray[fgIndex].fullName, n,
									(FunctGroupArray[fgIndex].processProps[n].dead + bm->VERT_PREYeaten[fgIndex][n])*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol,
									bm->VERT_PREYeaten[fgIndex][n]*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol);

								fprintf(llogfp,"%s-%d flux: %.20e\n", FunctGroupArray[fgIndex].fullName, n, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[n]]);

							}
						} else {
							vert_note = 1;
						}
						break;
					case AGE_STRUCTURED_BIOMASS:

						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"%s-%d (%s-%d) N flux: %.20e\n",  FunctGroupArray[fgIndex].fullName, n, FunctGroupArray[fgIndex].groupCode, n, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						break;
					case BIOMASS:
						fprintf(llogfp,"%s (%s) N flux: %.20e\n",  FunctGroupArray[fgIndex].fullName, FunctGroupArray[fgIndex].groupCode, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			}
		}

        for(index = 0; index < bm->K_num_physiochem; index++){
            fprintf(llogfp,"%s N flux: %.20e\n", PhysioChemArray[index].name,  bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex]);
        }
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
			flagsp = (int)(FunctGroupArray[fgIndex].speciesParams[flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[SED] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						/* Nothing to do here as yet */
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"sed%s-%d (%s-%d) N sedflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, n, FunctGroupArray[fgIndex].groupCode, n, bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						fprintf(llogfp,"WARNING: Could be any of the %d cohorts doing this\n",FunctGroupArray[fgIndex].numCohorts);
						break;
					case BIOMASS:
						fprintf(llogfp,"sed%s (%s) N sedflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, FunctGroupArray[fgIndex].groupCode, bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			}
		}


        for(index = 0; index < bm->K_num_physiochem; index++){
            fprintf(llogfp,"%s N sedflux: %.20e, %s*spor = %.20e\n", PhysioChemArray[index].name,  bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex], PhysioChemArray[index].name, bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex]*sporosity);
        }

		fprintf(llogfp,"sporosity: %.20e\n", sporosity);
		fprintf(llogfp,"Denitrification flux: %.20e\n", bm->atEcologyModule->sedFlux[Denitrification_i]);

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
			flagsp = (int)(FunctGroupArray[fgIndex].speciesParams[flag_id]);
			if(flagsp && FunctGroupArray[fgIndex].habitatCoeffs[WC] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:

						if(it_count == 1){
							for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
								fprintf(llogfp,"%s-%d growth epiflux: %.20e\n", FunctGroupArray[fgIndex].fullName, n, (FunctGroupArray[fgIndex].processProps[n].grow[SN_id] + FunctGroupArray[fgIndex].processProps[n].grow[RN_id])*spSPinfo[fgIndex][n][DEN_id] / bm->cell_vol);
								fprintf(llogfp,"%s-%d mortality epiflux: %.20e (eaten: %.20e)\n", FunctGroupArray[fgIndex].fullName, n,
									(FunctGroupArray[fgIndex].processProps[n].dead + bm->VERT_PREYeaten[fgIndex][n])*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol,
									bm->VERT_PREYeaten[fgIndex][n]*(spSPinfo[fgIndex][n][SN_id] + spSPinfo[fgIndex][n][RN_id]) / bm->cell_vol);

								fprintf(llogfp,"%s-%d flux: %.20e\n", FunctGroupArray[fgIndex].fullName, n, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].NumsTracers[n]]);

							}
						} else {
							vert_note = 1;
						}
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"%s-%d (%s-%d) N epiflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, n, FunctGroupArray[fgIndex].groupCode, n, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}

						break;
					case BIOMASS:

						fprintf(llogfp,"%s (%s) N epiflux: %.20e\n", FunctGroupArray[fgIndex].fullName, FunctGroupArray[fgIndex].groupCode, bm->atEcologyModule->tracerFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			} else if(FunctGroupArray[fgIndex].habitatCoeffs[SED] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						/* Nothing to do here as yet */
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"sed%s-%d (%s-%d) N epiflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, n, FunctGroupArray[fgIndex].groupCode, n, bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}

						break;
					case BIOMASS:

						fprintf(llogfp,"sed%s (%s) N epiflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, FunctGroupArray[fgIndex].groupCode, bm->atEcologyModule->sedFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			} else if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
				switch(FunctGroupArray[fgIndex].groupType){
					case AGE_STRUCTURED:
						/* Nothing to do here as yet */
						fprintf(llogfp,"No 2D age structured groups allowed as yet - check and rewrite this code if now untrue\n");
						break;
					case AGE_STRUCTURED_BIOMASS:
						for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
							fprintf(llogfp,"sed%s-%d (%s-%d) N epiflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, n, FunctGroupArray[fgIndex].groupCode, n, bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[n]]);
 						}
						break;
					case BIOMASS:
						fprintf(llogfp,"sed%s (%s) N epiflux: %.20e\n",  FunctGroupArray[fgIndex].fullName, FunctGroupArray[fgIndex].groupCode, bm->atEcologyModule->epiFlux[FunctGroupArray[fgIndex].totNTracers[0]]);
						break;
				}
			}
		}

		 for(index = 0; index < bm->K_num_physiochem; index++){
            fprintf(llogfp,"epi %s N flux: %.20e\n", PhysioChemArray[index].name,  bm->atEcologyModule->tracerFlux[*PhysioChemArray[index].tracerIndex]);
        }

        for(index = 0; index < bm->K_num_physiochem; index++){
            fprintf(llogfp,"epi %s N sedflux: %.20e, %s*spor = %.20e\n", PhysioChemArray[index].name,  bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex], PhysioChemArray[index].name, bm->atEcologyModule->sedFlux[*PhysioChemArray[index].tracerIndex]*sporosity);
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
 *  Print the GRAZEInfo values for diagnostic purposes.
 *
 */
void printGrazeInfoValues(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{

    switch(habitat)
    {
        case wc_id:
            fprintf(llogfp, "grazeInfo %s (%d) wc %.14e\n", FunctGroupArray[guild].groupCode, guild, GRAZEinfo[guild][habitat]);
            break;
        case sed_id:
            fprintf(llogfp, "grazeInfo %s (%d) sed %.14e\n", FunctGroupArray[guild].groupCode, guild, GRAZEinfo[guild][habitat]);
            break;
        case epi_id:
            fprintf(llogfp, "grazeInfo %s (%d) epi %.14e\n", FunctGroupArray[guild].groupCode, guild, GRAZEinfo[guild][habitat]);
            break;
    }
}

/**
 * Print the spEat values
 *
 *
 */
void printSPEATValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
	int prey;
	int cohort;

	for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
		switch(habitat)
		{
			case wc_id:
				for(prey = 0; prey < bm->K_num_tot_sp; prey++)
					if(strcmp(FunctGroupArray[prey].name, "")!=0)
						fprintf(llogfp, "wc %s-%d, %s, spEat[%d][%d] = %e\n", FunctGroupArray[guild].groupCode,
								cohort, FunctGroupArray[prey].groupCode, guild, prey, FunctGroupArray[guild].pSPEat[cohort][prey][wc_id]);
				break;
			case sed_id:
				for(prey = 0; prey < bm->K_num_tot_sp; prey++)
					if(strcmp(FunctGroupArray[prey].name, "")!=0)
						fprintf(llogfp, "sed %s-%d, %s, spEat[%d][%d] = %e\n", FunctGroupArray[guild].groupCode,
								cohort, FunctGroupArray[prey].groupCode, guild, prey, FunctGroupArray[guild].pSPEat[cohort][prey][sed_id]);

				break;
			case epi_id:
				for(prey = 0; prey < bm->K_num_tot_sp; prey++){
					if(strcmp(FunctGroupArray[prey].name, "")!=0)
						fprintf(llogfp, "epi %s-%d, %s, spEat[%d][%d] = %e\n", FunctGroupArray[guild].groupCode,
								cohort, FunctGroupArray[prey].groupCode, guild, prey, FunctGroupArray[guild].pSPEat[cohort][prey][epi_id]);
				}
				break;
		}
	}
}

/**
 * Print the preyEaten and preyEatenGlobal values.
 *
 *
 */
void printPreyEatenValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
    switch(habitat)
    {
        case wc_id:
        	fprintf(llogfp, "preyEaten %s (%d) wc %.14e\n", FunctGroupArray[guild].groupCode, guild, FunctGroupArray[guild].processProps[0].preyEaten[habitat]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) wc %.14e\n", FunctGroupArray[guild].groupCode, guild, FunctGroupArray[guild].processProps[0].preyEatenGlobal[processType][habitat]);
            break;
        case sed_id:
        	fprintf(llogfp, "preyEaten %s (%d) sed %.14e\n", FunctGroupArray[guild].groupCode, guild, FunctGroupArray[guild].processProps[0].preyEaten[habitat]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) sed %.14e\n", FunctGroupArray[guild].groupCode, guild, FunctGroupArray[guild].processProps[0].preyEatenGlobal[processType][habitat]);
            break;
        case epi_id:
        	fprintf(llogfp, "preyEaten %s (%d) epi %.14e\n", FunctGroupArray[guild].groupCode, guild, FunctGroupArray[guild].processProps[0].preyEaten[habitat]);
            fprintf(llogfp, "preyEatenGlobal %s (%d) epi %.14e\n", FunctGroupArray[guild].groupCode, guild, FunctGroupArray[guild].processProps[0].preyEatenGlobal[processType][habitat]);
            break;
    }
}

/**
 * Print the preyInfo array.
 *
 *
 */
void printPreyInfoValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
    switch(habitat)
    {
        case wc_id:
            fprintf(llogfp, "preyValue %s (%d) wc %.14e\n", FunctGroupArray[guild].groupCode, guild, PREYinfo[guild][habitat]);
            break;
        case sed_id:
            fprintf(llogfp, "preyValue %s (%d) sed %.14e\n", FunctGroupArray[guild].groupCode, guild, PREYinfo[guild][habitat]);
            break;
        case epi_id:
            fprintf(llogfp, "preyValue %s (%d) epi %.14e\n", FunctGroupArray[guild].groupCode, guild, PREYinfo[guild][habitat]);
            break;
    }
}


/**
 * Print the vertebrate prey information - this is the data stored in the VERTinfo array.
 *
 *
 */
void printVertPreyInfoValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
	int cohort;

	for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
		switch(habitat)
		{
			case wc_id:
				fprintf(llogfp, "preyValue %s (%d:%d) wc %.14e\n", FunctGroupArray[guild].groupCode, guild, cohort, VERTinfo[guild][cohort][habitat]);
				break;
			case sed_id:
				fprintf(llogfp, "preyValue %s (%d:%d) sed %.14e\n", FunctGroupArray[guild].groupCode, guild, cohort, VERTinfo[guild][cohort][habitat]);
				break;
			case epi_id:
				fprintf(llogfp, "preyValue %s (%d:%d) epi %.14e\n", FunctGroupArray[guild].groupCode, guild, cohort, VERTinfo[guild][cohort][habitat]);
				break;
		}
	}
}



/**
 * Print the EATINGinfo array.
 *
 *
 */
void printEATINGinfoValue(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType)
{
    switch(habitat)
    {
        case wc_id:
            fprintf(llogfp, "preyAvailValue %s (%d) wc %.14e\n", FunctGroupArray[guild].groupCode, guild, EATINGinfo[guild][habitat]);
            break;
        case sed_id:
            fprintf(llogfp, "preyAvailValue %s (%d) sed %.14e\n", FunctGroupArray[guild].groupCode, guild, EATINGinfo[guild][habitat]);
            break;
        case epi_id:
            fprintf(llogfp, "preyAvailValue %s (%d) epi %.14e\n", FunctGroupArray[guild].groupCode, guild, EATINGinfo[guild][habitat]);
            break;
    }
}

/**
 * \brief - diagnostic output.
 *
 *
 * diagType:
 *
 * 0 - print out the values in the PreyInfo array.
 * 1 - print out the values in the FunctGroupArray[guild].processProps[0].preyEaten[habitat].
 * 2 - print out the values in the GRAZEInfo array.
 * 3 - print out the values in the spEAT array.
 * 4 - print out the prey availability values.
 *
 *
 *
 *
 */
void printEatDiagnostics(MSEBoxModel *bm, FILE *llogfp, int guild, int processType, int diagType)
{
	int sp;
  	void       (*fp)(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType);        // Function pointer
	void       (*vertfp)(MSEBoxModel *bm, FILE *llogfp, int guild, int habitat, int processType);        // Function pointer
	vertfp = NULL;


     switch(diagType)
     {
     case 0:
    	 fp = printPreyInfoValue;
    	 vertfp = printVertPreyInfoValue;
    	 fprintf(logfp, "Prey info values\n");
    	 break;
     case 1:
    	 fp = printPreyEatenValue;
    	 fprintf(logfp, "Prey eaten values after %d, %s\n", guild, FunctGroupArray[guild].groupCode);
    	 break;
     case 2:
    	 fp = printGrazeInfoValues;
    	 fprintf(logfp, "GrazeInfo values after %d, %s\n", guild, FunctGroupArray[guild].groupCode);
    	 break;
     case 3:
    	 fp = printSPEATValue;
    	 fprintf(logfp, "spEat values\n");
    	 break;
     case 4:
    	 fp = printEATINGinfoValue;
    	 fprintf(logfp, "EATINGinfo values\n");
    	 break;

     }

     switch(processType){
        case wc_id:
        	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        		if(FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].habitatCoeffs[WC] > 0){
        			fp(bm, llogfp, sp, WC, processType);
        		}
        	}
			break;
        case sed_id:
        	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        		if(FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].habitatCoeffs[SED] > 0){
        			fp(bm, llogfp, sp, SED, processType);
        		}
        	}
        break;

        case epi_id:
			for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        		if(FunctGroupArray[sp].isVertebrate == FALSE){
        			if(FunctGroupArray[sp].habitatCoeffs[WC] > 0){
        				fp(bm, llogfp, sp, WC, processType);
        			}
        		}
			}
        	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        		if(FunctGroupArray[sp].isVertebrate == FALSE){
        			if(
								FunctGroupArray[sp].habitatCoeffs[SED] > 0 &&
								FunctGroupArray[sp].invert_type != LG_PHY &&
								FunctGroupArray[sp].invert_type != SM_PHY &&
								FunctGroupArray[sp].invert_type != DINOFLAG){
        				fp(bm, llogfp, sp, SED, processType);
        			}
        		}
        	}
        	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        		if(FunctGroupArray[sp].isVertebrate == FALSE){
        			if(FunctGroupArray[sp].habitatCoeffs[EPIFAUNA] > 0 && FunctGroupArray[sp].invert_type != MICROPHTYBENTHOS){
        				fp(bm, llogfp, sp, EPIFAUNA, processType);
        			}
        		}
        	}

        break;
    }

}
