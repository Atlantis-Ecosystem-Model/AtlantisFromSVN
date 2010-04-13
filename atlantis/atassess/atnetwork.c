/**
 \file
 \brief Routine to calculate network based indices
 \ingroup atassess

 File:           atnetwork.c

 Created:        20/12/2003

 Author:         Beth Fulton

 Purpose:        Routine to calculate network based indices. Much of	the code is adapted
 from Villy Christensen's Ecopath with Ecosim visual basic code
 Modified from general bay version of sampling model

 Arguments:      bm - Pointer to box model.

 Returns:        void

 Revisions:      8/8/2004 Created from southeast network.c

 11/9/2004 Removed Ecopath routines

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers.

 22/10/2004 Replaced K_num_tot with K_num_tot_assess

 16/8/2005 Put in default case for all switch statements


 *********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

/* This calculates the network information for use by network indices
 Assumes no immigration, emigration for all groups despite the fact fish move around
 and plankton are advected as the production, consumption etc estimates come from within
 the main biological calculations in Atlantis and the advection etc terms aren't recorded there.
 */
void CalcNetworkInfo(MSEBoxModel *bm, int z, int id) {
	int k, sp, j, detIndex;
	FPTYPE eatsum, exsum, imsum, prodsum, biomsum, respsum, u, pcalc, ge, aprop, afprop;
	int maxStage, stage;

	for (j = 0; j < K_netwk_properties; j++)
		netwkindx[j][z] = 0.0;

	if (verbose > 1)
		fprintf(stderr, "Calculating network info\n");

	eatnetwk[0][0][z] = 0;
	prodnetwk[0][0][z] = 0.0;
	biomnetwk[0][0][z] = 0.0;
	exportnetwk[0][0][z] = 0;
	respnetwk[0][0][z] = 0;
	importnetwk[0][0][z] = 0.0;
	mortnetwk[0][0][z] = 0.0;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		/* Work out the max stage (or location index */
		if (FunctGroupArray[sp].isVertebrate == TRUE || FunctGroupArray[sp].isDetritus == TRUE) {
			maxStage = adult_id;
		} else {
			maxStage = juv_id;
		}

		for (stage = 0; stage <= maxStage; stage++) {
			if (z != bm->nfzones) {

				if (FunctGroupArray[sp].isVertebrate == TRUE) {

					if (stage == juv_id) {
						aprop = 1.0 - pop_fraction[0][sp][z];
						afprop = 1.0 - pop_fraction[1][sp][z];
					} else {
						aprop = pop_fraction[0][sp][z];
						afprop = pop_fraction[1][sp][z];
					}

					eatnetwk[sp + 1][stage][z] = stockinfo[seat_id][sp][z][id] * aprop;
					prodnetwk[sp + 1][stage][z] = stockinfo[sprod_id][sp][z][id] * aprop;
					u = drandom(1.0, 3.0);
					ge = u / 10.0;
					pcalc = ge * eatnetwk[sp + 1][stage][z];
					if (pcalc < prodnetwk[sp + 1][stage][z])
						prodnetwk[sp + 1][stage][z] = pcalc;
					biomnetwk[sp + 1][stage][z] = stockinfo[sbiomass_id][sp][z][id] * aprop / (zonearea[z] + TINY);
					exportnetwk[sp + 1][stage][z] = stockinfo[stotcatch_id][sp][z][id] * afprop / (zonearea[z] + TINY);
					importnetwk[sp + 1][stage][z] = 0.0;

				} else {
					if (FunctGroupArray[sp].isBacteria == FALSE) {
						switch (FunctGroupArray[sp].invert_type) {
						case LG_PHY:
						case SM_PHY:
						case MICROPHTYBENTHOS:
						case DINOFLAG: /* Phytoplankton and Microphytobenthos */

							eatnetwk[sp + 1][stage][z] = 0;
							prodnetwk[sp + 1][stage][z] = sampleprod[sp][z][id];
							biomnetwk[sp + 1][stage][z] = samplebiom[sp][z][id];
							exportnetwk[sp + 1][stage][z] = 0;
							importnetwk[sp + 1][stage][z] = 0.0;
							break;
						case SM_ZOO:
						case LG_ZOO: /* Zooplankton */
							eatnetwk[sp + 1][stage][z] = sampleeat[sp][z][id];
							prodnetwk[sp + 1][stage][z] = sampleprod[sp][z][id];
							u = drandom(1.0, 3.0);
							ge = u / 10.0;
							pcalc = ge * eatnetwk[sp + 1][stage][z];
							if (pcalc < prodnetwk[sp + 1][stage][z])
								prodnetwk[sp + 1][stage][z] = pcalc;
							biomnetwk[sp + 1][stage][z] = samplebiom[sp][z][id];
							exportnetwk[sp + 1][stage][z] = 0;
							importnetwk[sp + 1][stage][z] = 0.0;
							break;

						case CEP: /* Cephalopods */
						case PWN: /* and Squid */
						case LG_INF:
						case SED_EP_FF:
						case SED_EP_OTHER:
						case MOB_EP_OTHER: /* and benthos */
							eatnetwk[j + 1][stage][z] = sampleeat[sp][z][id];
							prodnetwk[j + 1][stage][z] = sampleprod[sp][z][id];
							u = drandom(1.0, 3.0);
							ge = u / 10.0;
							pcalc = ge * eatnetwk[j + 1][stage][z];
							if (pcalc < prodnetwk[j + 1][stage][z])
								prodnetwk[j + 1][stage][z] = pcalc;
							biomnetwk[j + 1][stage][z] = samplebiom[sp][z][id];
							sp = SPAguildid[j] - CEPguild_id;
							exportnetwk[j + 1][stage][z] = invstockinfo[fcatch_id][sp][z][id] / (zonearea[z] + TINY);
							importnetwk[j + 1][stage][z] = 0.0;
							break;

						case PHYTOBEN: /* Macrophytes */
						case SEAGRASS:

							break;
						case LAB_DET:
						case REF_DET:

							detIndex = k + bm->K_num_detritus - bm->K_num_tot_sp;

							eatnetwk[j + 1][stage][z] = 0;
							prodnetwk[j + 1][stage][z] = 0;
							biomnetwk[j + 1][stage][z] = sampledetbiom[detIndex][stage][z][id] + DiscardFate[(detIndex * 2) + stage]
									* samplebiom[DCinv_id][z][id];
							exportnetwk[j + 1][stage][z] = 0;
							importnetwk[j + 1][stage][z] = detrit_import[(detIndex * 2) + stage][z];
							respnetwk[j + 1][stage][z] = 0;

							break;

						case CARRION:
							break;
						default:
							/* Do nothing */
							break;

						}

					}
				}

				mortnetwk[sp + 1][stage][z] = prodnetwk[sp + 1][stage][z] / (biomnetwk[sp + 1][stage][z] + TINY);
				netwkindx[netwk_cons_id][z] += eatnetwk[sp + 1][stage][z];
				netwkindx[netwk_prod_id][z] += prodnetwk[sp + 1][stage][z];
				netwkindx[netwk_biom_id][z] += biomnetwk[sp + 1][stage][z];
				netwkindx[netwk_ex_id][z] += exportnetwk[sp + 1][stage][z];
				netwkindx[netwk_imm_req_id][z] += importnetwk[sp + 1][stage][z];
			} else {
				/* For system as a whole */
				eatsum = 0;
				prodsum = 0;
				biomsum = 0;
				exsum = 0;
				imsum = 0;
				respsum = 0;
				for (k = 0; k < bm->nfzones; k++) {
					eatsum += eatnetwk[sp + 1][stage][k];
					prodsum += prodnetwk[sp + 1][stage][k];
					biomsum += biomnetwk[sp + 1][stage][k];
					exsum += exportnetwk[sp + 1][stage][k];
					imsum += importnetwk[sp + 1][stage][k];
					respsum += respnetwk[sp + 1][stage][k];
				}
				eatnetwk[sp + 1][stage][z] = eatsum;
				prodnetwk[sp + 1][stage][z] = prodsum;
				biomnetwk[sp + 1][stage][z] = biomsum;
				exportnetwk[sp + 1][stage][z] = exsum;
				importnetwk[sp + 1][stage][z] = imsum;
				respnetwk[sp + 1][stage][z] = respsum;

				mortnetwk[sp + 1][stage][z] = prodsum / (biomsum + TINY);
				netwkindx[netwk_cons_id][z] += eatnetwk[sp + 1][stage][z];
				netwkindx[netwk_prod_id][z] += prodnetwk[sp + 1][stage][z];
				netwkindx[netwk_biom_id][z] += biomnetwk[sp + 1][stage][z];
				netwkindx[netwk_ex_id][z] += exportnetwk[sp + 1][stage][z];
				netwkindx[netwk_imm_req_id][z] += importnetwk[sp + 1][stage][z];

				/* For ECOPATH calculation purposes, make sure there is an entry
				 for each group in each zone. Where a group is missing set the
				 biomass to minpool and the production etc estimates to the level
				 matching the average per biomass unit from the areas with the
				 group present. Assume no export or import for these "missing"
				 groups in the zone they're missing from */
				for (k = 0; k < bm->nfzones; k++) {
					if (!biomnetwk[sp + 1][stage][k]) {
						biomnetwk[sp + 1][stage][k] = minpool;
						eatnetwk[sp + 1][stage][k] = eatsum * biomnetwk[sp + 1][stage][k] / (biomsum + TINY);
						prodnetwk[sp + 1][stage][k] = prodsum * biomnetwk[sp + 1][stage][k] / (biomsum + TINY);
						respnetwk[sp + 1][stage][k] = respsum * biomnetwk[sp + 1][stage][k] / (biomsum + TINY);
					}
				}
			}
		}
	}

	//
	//	for (j = 0; j < bm->K_num_tot_assess; j++) {
	//
	//		sp = SPpreyid[j];
	//
	//		switch (j) {
	//		case PLpred_id:
	//		case DFpred_id:
	//		case PSpred_id:
	//		case MBpred_id: /* Phytoplankton and Microphytobenthos */
	//			eatnetwk[j + 1][z] = 0;
	//			prodnetwk[j + 1][z] = sampleprod[sp][z][id];
	//			biomnetwk[j + 1][z] = samplebiom[sp][z][id];
	//			exportnetwk[j + 1][z] = 0;
	//			importnetwk[j + 1][z] = 0.0;
	//			break;
	//		case ZSpred_id:
	//		case ZMpred_id:
	//		case ZLpred_id:
	//		case ZGpred_id: /* Zooplankton */
	//			eatnetwk[j + 1][z] = sampleeat[sp - 3][z][id];
	//			prodnetwk[j + 1][z] = sampleprod[sp][z][id];
	//			u = drandom(1.0, 3.0);
	//			ge = u / 10.0;
	//			pcalc = ge * eatnetwk[j + 1][z];
	//			if (pcalc < prodnetwk[j + 1][z])
	//				prodnetwk[j + 1][z] = pcalc;
	//			biomnetwk[j + 1][z] = samplebiom[sp][z][id];
	//			exportnetwk[j + 1][z] = 0;
	//			importnetwk[j + 1][z] = 0.0;
	//			break;
	//		case CEPpred_id: /* Cephalopods */
	//		case PWNpred_id: /* and Squid */
	//		case BDpred_id:
	//		case BCpred_id:
	//		case BFSpred_id:
	//		case BFFpred_id:
	//		case BFDpred_id:
	//		case BGpred_id:
	//		case BMSpred_id:
	//		case BMLpred_id:
	//		case BMDpred_id: /* and benthos */
	//			eatnetwk[j + 1][z] = sampleeat[sp - 3][z][id];
	//			prodnetwk[j + 1][z] = sampleprod[sp][z][id];
	//			u = drandom(1.0, 3.0);
	//			ge = u / 10.0;
	//			pcalc = ge * eatnetwk[j + 1][z];
	//			if (pcalc < prodnetwk[j + 1][z])
	//				prodnetwk[j + 1][z] = pcalc;
	//			biomnetwk[j + 1][z] = samplebiom[sp][z][id];
	//			sp = SPAguildid[j] - CEPguild_id;
	//			exportnetwk[j + 1][z] = invstockinfo[fcatch_id][sp][z][id] / (zonearea[z] + TINY);
	//			importnetwk[j + 1][z] = 0.0;
	//			break;
	//		case MApred_id:
	//		case SGpred_id: /* Macrophytes */
	//			eatnetwk[j + 1][z] = 0;
	//			prodnetwk[j + 1][z] = sampleprod[j - 3][z][id];
	//			biomnetwk[j + 1][z] = samplebiom[j][z][id];
	//			exportnetwk[j + 1][z] = invstockinfo[fcatch_id][sp][z][id] / (zonearea[z] + TINY);
	//			importnetwk[j + 1][z] = 0.0;
	//			break;
	//		case FPLeatj_id:
	//		case FPLeata_id:
	//		case FPOeatj_id:
	//		case FPOeata_id:
	//		case FPSeatj_id:
	//		case FPSeata_id:
	//		case FVDeatj_id:
	//		case FVDeata_id:
	//		case FVVeatj_id:
	//		case FVVeata_id:
	//		case FVSeatj_id:
	//		case FVSeata_id:
	//		case FVBeatj_id:
	//		case FVBeata_id:
	//		case FVTeatj_id:
	//		case FVTeata_id:
	//		case FVOeatj_id:
	//		case FVOeata_id:
	//		case FMMeatj_id:
	//		case FMMeata_id:
	//		case FMNeatj_id:
	//		case FMNeata_id:
	//		case FBPeatj_id:
	//		case FBPeata_id:
	//		case FDDeatj_id:
	//		case FDDeata_id:
	//		case FDEeatj_id:
	//		case FDEeata_id:
	//		case FDSeatj_id:
	//		case FDSeata_id:
	//		case FDBeatj_id:
	//		case FDBeata_id:
	//		case FDCeatj_id:
	//		case FDCeata_id:
	//		case FDOeatj_id:
	//		case FDOeata_id:
	//		case FDFeatj_id:
	//		case FDFeata_id:
	//		case FDMeatj_id:
	//		case FDMeata_id:
	//		case FDPeatj_id:
	//		case FDPeata_id:
	//		case SHBeatj_id:
	//		case SHBeata_id:
	//		case SHDeatj_id:
	//		case SHDeata_id:
	//		case SHCeatj_id:
	//		case SHCeata_id:
	//		case SHPeatj_id:
	//		case SHPeata_id:
	//		case SHReatj_id:
	//		case SHReata_id:
	//		case SSKeatj_id:
	//		case SSKeata_id:
	//		case SBeatj_id:
	//		case SBeata_id:
	//		case SPeatj_id:
	//		case SPeata_id:
	//		case PINeatj_id:
	//		case PINeata_id:
	//		case REPeatj_id:
	//		case REPeata_id:
	//		case WHBeatj_id:
	//		case WHBeata_id:
	//		case WHSeatj_id:
	//		case WHSeata_id:
	//		case WHTeatj_id:
	//		case WHTeata_id:
	//		case WDGeatj_id:
	//		case WDGeata_id: /* Vertebrates */
	//			if (j / 2.0 - floor(j / 2.0) > 0) {
	//				aprop = 1.0 - pop_fraction[0][sp][z];
	//				afprop = 1.0 - pop_fraction[1][sp][z];
	//			} else {
	//				aprop = pop_fraction[0][sp][z];
	//				afprop = pop_fraction[1][sp][z];
	//			}
	//			eatnetwk[j + 1][z] = stockinfo[seat_id][sp][z][id] * aprop;
	//			prodnetwk[j + 1][z] = stockinfo[sprod_id][sp][z][id] * aprop;
	//			u = drandom(1.0, 3.0);
	//			ge = u / 10.0;
	//			pcalc = ge * eatnetwk[j + 1][z];
	//			if (pcalc < prodnetwk[j + 1][z])
	//				prodnetwk[j + 1][z] = pcalc;
	//			biomnetwk[j + 1][z] = stockinfo[sbiomass_id][sp][z][id] * aprop / (zonearea[z] + TINY);
	//			exportnetwk[j + 1][z] = stockinfo[stotcatch_id][sp][z][id] * afprop / (zonearea[z] + TINY);
	//			importnetwk[j + 1][z] = 0.0;
	//			break;
	//		case DLpred_id:
	//		case DLsedpred_id:
	//		case DRpred_id:
	//		case DRsedpred_id: /* Detritus - spreads carrion across the other detritus types */
	//			eatnetwk[j + 1][z] = 0;
	//			prodnetwk[j + 1][z] = 0;
	//			biomnetwk[j + 1][z] = samplebiom[sp][z][id] + DiscardFate[sp - DLinv_id] * samplebiom[DCinv_id][z][id];
	//			exportnetwk[j + 1][z] = 0;
	//			importnetwk[j + 1][z] = detrit_import[sp - DLinv_id][z];
	//			respnetwk[j + 1][z] = 0;
	//			break;
	//		case DCpred_id:
	//		case DCsedpred_id:
	//			/* Nothing to do as carrion spread across the other detritus groups */
	//			break;
	//		default:
	//			quit("No such species network id defined (%d) - how did it get here?\n", j);
	//			break;
	//		}
	//
	//		mortnetwk[j + 1][z] = prodnetwk[j + 1][z] / (biomnetwk[j + 1][z] + TINY);
	//		netwkindx[netwk_cons_id][z] += eatnetwk[j + 1][z];
	//		netwkindx[netwk_prod_id][z] += prodnetwk[j + 1][z];
	//		netwkindx[netwk_biom_id][z] += biomnetwk[j + 1][z];
	//		netwkindx[netwk_ex_id][z] += exportnetwk[j + 1][z];
	//		netwkindx[netwk_imm_req_id][z] += importnetwk[j + 1][z];
	//	}
	//else {
	//	/* For system as a whole */
	//	eatsum = 0;
	//	prodsum = 0;
	//	biomsum = 0;
	//	exsum = 0;
	//	imsum = 0;
	//	respsum = 0;
	//	for (k = 0; k < bm->nfzones; k++) {
	//		eatsum += eatnetwk[j + 1][k];
	//		prodsum += prodnetwk[j + 1][k];
	//		biomsum += biomnetwk[j + 1][k];
	//		exsum += exportnetwk[j + 1][k];
	//		imsum += importnetwk[j + 1][k];
	//		respsum += respnetwk[j + 1][k];
	//	}
	//	eatnetwk[j + 1][z] = eatsum;
	//	prodnetwk[j + 1][z] = prodsum;
	//	biomnetwk[j + 1][z] = biomsum;
	//	exportnetwk[j + 1][z] = exsum;
	//	importnetwk[j + 1][z] = imsum;
	//	respnetwk[j + 1][z] = respsum;
	//
	//	mortnetwk[j + 1][z] = prodsum / (biomsum + TINY);
	//	netwkindx[netwk_cons_id][z] += eatnetwk[j + 1][z];
	//	netwkindx[netwk_prod_id][z] += prodnetwk[j + 1][z];
	//	netwkindx[netwk_biom_id][z] += biomnetwk[j + 1][z];
	//	netwkindx[netwk_ex_id][z] += exportnetwk[j + 1][z];
	//	netwkindx[netwk_imm_req_id][z] += importnetwk[j + 1][z];
	//
	//	/* For ECOPATH calculation purposes, make sure there is an entry
	//	 for each group in each zone. Where a group is missing set the
	//	 biomass to minpool and the production etc estimates to the level
	//	 matching the average per biomass unit from the areas with the
	//	 group present. Assume no export or import for these "missing"
	//	 groups in the zone they're missing from */
	//	for (k = 0; k < bm->nfzones; k++) {
	//		if (!biomnetwk[j + 1][k]) {
	//			biomnetwk[j + 1][k] = minpool;
	//			eatnetwk[j + 1][k] = eatsum * biomnetwk[j + 1][k] / (biomsum + TINY);
	//			prodnetwk[j + 1][k] = prodsum * biomnetwk[j + 1][k] / (biomsum + TINY);
	//			respnetwk[j + 1][k] = respsum * biomnetwk[j + 1][k] / (biomsum + TINY);
	//		}
	//	}
	//}

	CalcTotalPP(bm, z);

	return;

}

void CalcTotalPP(MSEBoxModel *bm, int z)
/* Calculates total primary production */
{
	int sp;
	FPTYPE totPP = 0;

	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isAssessed == TRUE && FunctGroupArray[sp].isDetritus == FALSE){
			if(FunctGroupArray[sp].isConsumer == FALSE){
					totPP += prodnetwk[sp][0][z];
			}
		}
	}
//	for (i = 0; i < bm->K_num_live + 1; i++)
//		if (!CON[i])
//			totPP += prodnetwk[i][z];

	netwkindx[netwk_pprod_id][z] = totPP;

	return;

}

