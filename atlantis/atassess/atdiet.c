/**
 \file
 \brief Routines to calculate diet matrices
 \ingroup atassess

 File:           atdiet.c

 Created:        8/8/2004

 Author:         Beth Fulton

 Purpose:        Routines to calculate diet matrices

 Arguments:      bm    - Pointer to box model.

 Returns:        void

 Revisions:      8/8/2004 Created from southeast diet.c

 21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to
 generic names so apply to other models/generic case.
 FSL -> FDC  (Ling -> Demersal_DC_Fish)
 FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 FSF -> FDB  (Flathead -> Demersal_B_Fish)
 FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 FSG -> SHB  (Gummy_Shark -> Shark_B)

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers.

 1/10/2004 Removed switch case for KLP_XX, KUP_XX (replaced with read
 from bm->SP_prms array and moved YY_sc parameters to core boxmodel
 (this shift was done so	assessment and ecology libraries can both
 access this parameters with duplication)

 7/10/2004 Added diet preference read-in for bioloigcal groups
 (PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

 22/10/2004 Replaced K_num_tot with K_num_tot_assess

 17/11/2004 Replaced use of read in preferences with call to
 operating model feeding parameter arrays

 12/09/2008 Bec Gorton
 Moved the species eat array data SPeat into the functional group array for
 each group.

 09-03-2010 Bec Gorton
 Resized the dietpref array.
 Removed the food array - this is not longer needed.
 *********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

static void Multinomial(int n, FPTYPE **p, int **count, int m, int numStages);

static void Sample_Diet(MSEBoxModel *bm, FPTYPE ****targetArray) {
	int pred, predStage, prey, preyStage;
	int K_num_stomaches_small = (int) (ceil(K_num_stomaches / 100.0));

	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
			for (predStage = 0; predStage < K_num_invageclass; predStage++) {
				//			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				//				if (FunctGroupArray[prey].isAssessed == TRUE) {
				//					for (predStage = 0; predStage < K_num_invageclass; predStage++)
				//						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
				//							fooditems[prey][preyStage] = availfood[pred][predStage][prey][preyStage];
				//				}
				//			}
				Multinomial(K_num_stomaches, availfood[pred][predStage], stomachs, bm->K_num_tot_sp, K_num_invageclass);

				//			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				//				if (FunctGroupArray[prey].isAssessed == TRUE) {
				//					for (predStage = 0; predStage < K_num_invageclass; predStage++)
				//						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
				//							fooditems[prey][preyStage] = altavailfood[pred][predStage][prey][preyStage];
				//				}
				//			}
				Multinomial(K_num_stomaches_small, altavailfood[pred][predStage], stomachs, bm->K_num_tot_sp, K_num_invageclass);

				for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
					if (FunctGroupArray[prey].isAssessed == TRUE) {

						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
							targetArray[pred][predStage][prey][preyStage] += stomachs[prey][preyStage];
					}
				}
			}

		}
	}

	//
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		if (CON[pred]) {
	//			for (j = 0; j < bm->K_num_tot_assess; j++)
	//				fooditems[j] = availfood[pred][j];
	//			Multinomial(K_num_stomaches, fooditems, stomachs, bm->K_num_tot_assess, pred);
	//			for (j = 0; j < bm->K_num_tot_assess; j++)
	//				fooditems[j] = altavailfood[pred][j];
	//			Multinomial(K_num_stomaches_small, fooditems, stomachs, bm->K_num_tot_assess, pred);
	//			/* Enter data into diet matrix */
	//			for (j = 0; j < bm->K_num_tot_assess; j++)
	//				inshorediet[pred][j] += stomachs[pred][j];
	//		}
	//	}
}
/* This routine calculates the diet matrices */
void YearOfStomach(MSEBoxModel *bm, FILE *ofp) {
	int bb = 0, b = 0;
	FPTYPE d = 0;

	if (verbose)
		fprintf(stderr, "Calculating diet matrix\n");

	/* Intialise diets */
	Init4DArrayDouble(intruediet, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);
	Init4DArrayDouble(offtruediet, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);
	Init4DArrayDouble(tottruediet, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);

	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++)
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			inshorediet[pred][j] = 0.0;
	//			offshorediet[pred][j] = 0.0;
	//			totareadiet[pred][j] = 0.0;
	//		}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		d = phys[wc_depth_id][b];

		/* Intialise stomachs */
		Init2DArrayInt(stomachs, bm->K_num_tot_sp, 2, 0);

		//		for (pred = 0; pred < bm->K_num_tot_assess; pred++)
		//			for (j = 0; j < bm->K_num_tot_assess; j++)
		//				stomachs[pred][j] = 0;

		SetupAvailfood(bm, b, ofp);

		if (d < bm->cdz) {
			/* Inshore diets */
			Sample_Diet(bm, inshorediet);
			//for (pred = 0; pred < bm->K_num_tot_assess; pred++) {


			//				if (CON[pred]) {
			//					for (j = 0; j < bm->K_num_tot_assess; j++)
			//						fooditems[j] = availfood[pred][j];
			//					Multinomial(K_num_stomaches, fooditems, stomachs, bm->K_num_tot_assess, pred);
			//					for (j = 0; j < bm->K_num_tot_assess; j++)
			//						fooditems[j] = altavailfood[pred][j];
			//					Multinomial(K_num_stomaches_small, fooditems, stomachs, bm->K_num_tot_assess, pred);
			//					/* Enter data into diet matrix */
			//					for (j = 0; j < bm->K_num_tot_assess; j++)
			//						inshorediet[pred][j] += stomachs[pred][j];
			//				}
			//}
		} else {
			/* Offshore diets */
			Sample_Diet(bm, offshorediet);
			//			for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
			//
			//
			//				if (CON[pred]) {
			//					for (j = 0; j < bm->K_num_tot_assess; j++)
			//						fooditems[j] = availfood[pred][j];
			//					Multinomial(K_num_stomaches, fooditems, stomachs, bm->K_num_tot_assess, pred);
			//					for (j = 0; j < bm->K_num_tot_assess; j++)
			//						fooditems[j] = altavailfood[pred][j];
			//					Multinomial(K_num_stomaches_small, fooditems, stomachs, bm->K_num_tot_assess, pred);
			//
			//					/* Enter data into diet matrix */
			//					for (j = 0; j < bm->K_num_tot_assess; j++)
			//						offshorediet[pred][j] += stomachs[pred][j];
			//				}
			//			}
		}

		/* Overall diet composition */
		Calculate_Overall_Diet_Composition(bm);
		//		for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
		//			for (j = 0; j < bm->K_num_tot_assess; j++)
		//				totareadiet[pred][j] += offshorediet[pred][j] * bm->offshorearea + inshorediet[pred][j] * bm->inshorearea;
		//		}
	}

	quit("");
	/* Normalise diet composition */
	Normalise_AvailFood(bm, inshorediet);
	Normalise_AvailFood(bm, offshorediet);
	Normalise_AvailFood(bm, totareadiet);

	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		sumin = 0.0;
	//		sumoff = 0.0;
	//		sumtot = 0.0;
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			sumin += inshorediet[pred][j];
	//			sumoff += offshorediet[pred][j];
	//			sumtot += totareadiet[pred][j];
	//		}
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			inshorediet[pred][j] *= CON[pred] / (sumin + TINY);
	//			offshorediet[pred][j] *= CON[pred] / (sumoff + TINY);
	//			totareadiet[pred][j] *= CON[pred] / (sumtot + TINY);
	//		}
	//	}

	CalculateTrophicLevels(bm, TL[0], inshorediet, 0, ofp);
	CalculateTrophicLevels(bm, TL[1], offshorediet, 1, ofp);
	CalculateTrophicLevels(bm, TL[2], totareadiet, 2, ofp);

	return;

}
/**
 * \brief Set the invertebrate availfood array values for the given predator and stage.
 * This is called for consumer groups.
 */
static void SetSpeciesAvailFood(MSEBoxModel *bm, int b, int pred, int predStage) {
	int prey;
	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].isVertebrate == FALSE && FunctGroupArray[prey].isAssessed == TRUE) {
			if (FunctGroupArray[prey].isDetritus == TRUE) {
				availfood[pred][predStage][prey][WC] = biolbiom[prey][b][WC] * dietpref[pred][predStage][prey][WC];
				availfood[pred][predStage][prey][SED] = biolbiom[prey][b][SED] * dietpref[pred][predStage][prey][SED];
			} else {
				availfood[pred][predStage][prey][WC] = biolbiom[prey][b][WC] * dietpref[pred][predStage][prey][WC];
			}
		}
	}
}

/**
 * \brief Normalise the given foodavail array.
 */
void Normalise_AvailFood(MSEBoxModel *bm, FPTYPE ****availfoodArray) {
	int pred, predStage, prey, preyStage;
	FPTYPE sum;

	/* Normalise the array so each column sums to one */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {

		/* Only bother with this if the group is a consumer else the avail food values should all be 0 anyway so no
		 * point normalising
		 */
		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
			sum = 0;
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				if (FunctGroupArray[prey].isAssessed == TRUE) {

					/* Add the possible combinations to allow for adult and juv vertebrate predators as well
					 * adult and juv prey and sediment and water column invertebrate prey
					 *
					 * If the values are not relevant then they will be 0 anyway.
					 */
					for (predStage = 0; predStage < K_num_invageclass; predStage++)
						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
							sum += availfoodArray[pred][predStage][prey][preyStage];
				}
			}

			/* Now normalise the values */
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				if (FunctGroupArray[prey].isAssessed == TRUE) {
					for (predStage = 0; predStage < K_num_invageclass; predStage++)
						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
							availfoodArray[pred][predStage][prey][preyStage] *= 1 / (sum + TINY);

				}
			}
		}
	}

}
/* This sets up matrices of available food
 availfood = probabiltity of encounter based on prey biomass in the ecosystem
 altavailfood = probability of encountering rare prey is increased
 */
void SetupAvailfood(MSEBoxModel *bm, int b, FILE *ofp) {
	int pred = 0, j = 0, chrt = 0, prey = 0, sp = 0;
	int predChrt;
	FPTYPE contrib = 0, KLP_sp = 0, KUP_sp;
	int predStage, preyStage;
	FPTYPE **contribvert;
	FPTYPE thisarea = bm->boxes[b].area;

	/* Initialise the food arrays */
	Init4DArrayDouble(availfood, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);
	Init4DArrayDouble(altavailfood, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);

	/* Could possibly just allocate this here instead of it being a global */
	contribvert = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);

	//
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++)
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			availfood[pred][j] = 0.0;
	//			altavailfood[pred][j] = 0.0;
	//		}

	//	for (j = 0; j < bm->K_num_eweinvert + bm->K_num_detritus - 1; j++)
	//		food[j] = 0.0;

	//	for (j = 0; j < bm->K_num_vert_sp * 2; j++)
	//		contribvert[j] = 0.0;

	//	/* Setup food vector - invertebrate prey and detritus */
	//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
	//		if (FunctGroupArray[sp].isVertebrate == FALSE) {
	//			food[i][WC] = biolbiom[i][b][WC];
	//			if (FunctGroupArray[sp].isDetritus == TRUE) {
	//				food[i][SED] = biolbiom[i][b][SED];
	//			}
	//		}
	//		//food[i] = biolbiom[i][b];
	//	}
	//	for (i = 0; i < PBinv_id; i++) {
	//		food[i] = biolbiom[i][b];
	//	}
	//	for (i = BDpred_id; i < bm->K_num_eweinvert; i++) {
	//		sp = SPpreyid[i];
	//		food[i] = biolbiom[sp][b];
	//	}
	//	for (i = DLpred_id; i < bm->K_num_tot_assess; i++) {
	//		sp = SPpreyid[i];
	//		ix = i - DLpred_id + bm->K_num_eweinvert;
	//		food[ix] = biolbiom[sp][b];
	//	}

	/* Determine vertebrate biomass */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isVertebrate == TRUE) {
			for (chrt = 0; chrt < FunctGroupArray[pred].numCohorts; chrt++) {
				/* Note: Working with operating model-type age classes so use agemat */
				if (chrt < FunctGroupArray[pred].speciesParams[age_mat_id])
					predStage = 0;
				else
					predStage = 1;

				contribvert[sp][predStage] += biolVERTinfo[bstocknums_id][pred][chrt][b];

			}
		}
	}

	/* Set up usual case where encounter matches relative biomass in the ecosystem */
	/* Those predator-prey interactions where gape size is ignored */

	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE) {
			/* Don't bother with groups that aren't consumers - the array is set to 0 by default above */
			if (FunctGroupArray[pred].isConsumer == TRUE) {

				/* If the consumer is a vertebrate then we need to set the diet preference for adult and juv, else just set the first slot */
				/* This will just set the values for the invertebrates - vertebrates are handled below */
				if (FunctGroupArray[pred].isVertebrate == TRUE) {
					SetSpeciesAvailFood(bm, b, pred, juv_id);
					SetSpeciesAvailFood(bm, b, pred, adult_id);
				} else {
					SetSpeciesAvailFood(bm, b, pred, 0);
				}
			}
		}
	}
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		if (!CON[pred]) {
	//			for (j = 0; j < bm->K_num_tot_assess; j++)
	//				availfood[pred][j] = 0.0;
	//		} else {
	//
	//			/* Invertebrates as prey */
	//			for (j = 0; j < bm->K_num_eweinvert; j++) {
	//				availfood[pred][j] = food[j] * dietpref[pred][j];
	//			}
	//
	//			/* Detritus in the diet */
	//			for (j = DLpred_id; j < bm->K_num_tot_assess; j++) {
	//				i = j - DLpred_id + bm->K_num_eweinvert;
	//				availfood[pred][j] = food[i] * dietpref[pred][j];
	//			}
	//		}
	//	}

	/* Those predator-prey interactions where gape size is taken into account
	 - vertebrates as prey */

	for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
		if (FunctGroupArray[prey].isVertebrate == TRUE) {
			for (chrt = 0; chrt < FunctGroupArray[prey].numCohorts; chrt++) {

				/* Note: Working with operating model-type age classes so use agemat */
				if (chrt < FunctGroupArray[j].speciesParams[age_mat_id])
					preyStage = 0;
				else
					preyStage = 1;

				/* Now look at the various predators */
				for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
					if (FunctGroupArray[pred].isVertebrate == FALSE) {

						// TODO - remove this hard coding once i have tested that the new code is working ok */

						if (pred == ZGguild_id || pred == CEPguild_id || pred == PWNguild_id || pred == BMSguild_id || pred == BMDguild_id || pred
								== BMLguild_id) {
							if (biolVERTinfo[bstruct_id][prey][chrt][b] >= FunctGroupArray[prey].processProps[0].sn
									* FunctGroupArray[prey].speciesParams[KLP_id]) {
								if (biolVERTinfo[bstruct_id][prey][chrt][b] <= FunctGroupArray[prey].processProps[0].sn
										* FunctGroupArray[prey].speciesParams[KUP_id]) {
									availfood[pred][0][prey][preyStage] += (biolVERTinfo[bstruct_id][prey][chrt][b] + biolVERTinfo[bres_id][prey][chrt][b])
											* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[pred][0][prey][preyStage] / (thisarea + TINY);
								}
							}
						}
					} else {
						/* Vertebrate food - skip planktivores and start with first piscivores */
						if (FunctGroupArray[pred].speciesParams[flagplankfish_id] < 1) {

							/* Set the gap limitations to the default and re-set
							 where necessary using the swtich statement */
							KLP_sp = FunctGroupArray[pred].speciesParams[KLP_id];
							KUP_sp = FunctGroupArray[pred].speciesParams[KUP_id];

							for (predChrt = 0; predChrt < FunctGroupArray[pred].numCohorts; predChrt++) {
								/* Note: Working with operating model-type age classes so use agemat */
								if (predChrt < FunctGroupArray[pred].speciesParams[age_mat_id])
									predStage = 0;
								else
									predStage = 1;

								contrib = biolVERTinfo[bstocknums_id][pred][predChrt][b] / (contribvert[pred][predStage] + TINY);

								/* Determine biomass (m-2) of available food */
								if (biolVERTinfo[bstruct_id][prey][chrt][b] >= biolVERTinfo[bstruct_id][pred][predChrt][b] * KLP_sp) {
									if (biolVERTinfo[bstruct_id][prey][chrt][b] <= biolVERTinfo[bstruct_id][pred][predChrt][b] * KUP_sp) {
										availfood[pred][predStage][prey][preyStage] += (biolVERTinfo[bstruct_id][pred][chrt][b]
												+ biolVERTinfo[bres_id][prey][chrt][b]) * biolVERTinfo[bstocknums_id][prey][chrt][b]
												* dietpref[pred][predStage][prey][preyStage] * contrib / (thisarea + TINY);
									}
								}
							}
						}
					}
				}
			}
		}
	}
	//
	//	for (j = 0; j < bm->K_num_vert_sp; j++) {
	//		for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
	//			/* Note: Working with operating model-type age classes so use agemat */
	//			if (chrt < FunctGroupArray[j].speciesParams[age_mat_id])
	//				k = 0;
	//			else
	//				k = 1;
	//
	//			prey = j * 2 + k + bm->K_num_eweinvert;
	//
	//			/* Gelatinous zooplankton (biomass m-2) */
	//			if (biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[ZGguild_id].processProps[0].sn * FunctGroupArray[ZGguild_id].speciesParams[KLP_id]) {
	//				if (biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[ZGguild_id].processProps[0].sn * FunctGroupArray[ZGguild_id].speciesParams[KUP_id]) {
	//					availfood[ZGpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] + biolVERTinfo[bres_id][j][chrt][b])
	//							* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[ZGpred_id][prey] / (thisarea + TINY);
	//				}
	//			}
	//
	//			/* Cephalopod food (biomass m-2) */
	//			if (biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[CEPguild_id].processProps[0].sn * FunctGroupArray[CEPguild_id].speciesParams[KLP_id]) {
	//				if (biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[CEPguild_id].processProps[0].sn
	//						* FunctGroupArray[CEPguild_id].speciesParams[KUP_id]) {
	//					availfood[CEPpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] + biolVERTinfo[bres_id][j][chrt][b])
	//							* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[CEPpred_id][prey] / (thisarea + TINY);
	//				}
	//			}
	//
	//			/* Prawn food (biomass m-2) */
	//			if (biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[PWNguild_id].processProps[0].sn * FunctGroupArray[PWNguild_id].speciesParams[KLP_id]) {
	//				if (biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[PWNguild_id].processProps[0].sn
	//						* FunctGroupArray[PWNguild_id].speciesParams[KUP_id]) {
	//					availfood[PWNpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] + biolVERTinfo[bres_id][j][chrt][b])
	//							* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[PWNpred_id][prey] / (thisarea + TINY);
	//				}
	//			}
	//
	//			/* Macrozoobenthos food (biomass m-2) */
	//			if (biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[BMSguild_id].processProps[0].sn * FunctGroupArray[BMSguild_id].speciesParams[KLP_id]) {
	//				if (biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[BMSguild_id].processProps[0].sn
	//						* FunctGroupArray[BMSguild_id].speciesParams[KUP_id]) {
	//					availfood[BMSpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b]
	//
	//					+ biolVERTinfo[bres_id][j][chrt][b]) * biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[BMSpred_id][prey] / (thisarea + TINY);
	//				}
	//			}
	//			if (biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[BMDguild_id].processProps[0].sn * FunctGroupArray[BMDguild_id].speciesParams[KLP_id]) {
	//				if (biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[BMDguild_id].processProps[0].sn
	//						* FunctGroupArray[BMDguild_id].speciesParams[KUP_id]) {
	//					availfood[BMDpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] + biolVERTinfo[bres_id][j][chrt][b])
	//							* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[BMDpred_id][prey] / (thisarea + TINY);
	//				}
	//			}
	//
	//			/* Megabenthos food (biomass m-2) */
	//			if (biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[BMLguild_id].processProps[0].sn * FunctGroupArray[BMLguild_id].speciesParams[KLP_id]) {
	//				if (biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[BMLguild_id].processProps[0].sn
	//						* FunctGroupArray[BMLguild_id].speciesParams[KUP_id]) {
	//					availfood[BMLpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] + biolVERTinfo[bres_id][j][chrt][b])
	//							* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[BMLpred_id][prey] / (thisarea + TINY);
	//				}
	//			}
	//
	//			/* Vertebrate food - skip planktivores and start with first piscivores */
	//			for (ix = 0; ix < bm->K_num_vert_sp; ix++) {
	//				if (FunctGroupArray[ix].speciesParams[flagplankfish_id] < 1) {
	//
	//					/* Set the gap limitations to the default and re-set
	//					 where necessary using the swtich statement */
	//					KLP_sp = FunctGroupArray[ix].speciesParams[KLP_id];
	//					KUP_sp = FunctGroupArray[ix].speciesParams[KUP_id];
	//
	//					for (i = 0; i < bm->K_num_cohorts; i++) {
	//						/* Note: Working with operating model-type age classes so use agemat */
	//						if (i < FunctGroupArray[ix].speciesParams[age_mat_id])
	//							kk = 0;
	//						else
	//							kk = 1;
	//
	//						pred = bm->K_num_eweinvert + ix * 2 + kk;
	//						sp = ix * 2 + kk;
	//
	//						contrib = biolVERTinfo[bstocknums_id][ix][i][b] / (contribvert[sp] + TINY);
	//
	//						/* Determine biomass (m-2) of available food */
	//						if (biolVERTinfo[bstruct_id][j][chrt][b] >= biolVERTinfo[bstruct_id][ix][i][b] * KLP_sp) {
	//							if (biolVERTinfo[bstruct_id][j][chrt][b] <= biolVERTinfo[bstruct_id][ix][i][b] * KUP_sp) {
	//								availfood[pred][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] + biolVERTinfo[bres_id][j][chrt][b])
	//										* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[pred][prey] * contrib / (thisarea + TINY);
	//							}
	//						}
	//					}
	//				}
	//			}
	//		}
	//	}

	/* Normalise the array so each column sums to one */
	Normalise_AvailFood(bm, availfood);

	//	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
	//
	//		/* Only bother with this if the group is a consumer else the avail food values should all be 0 anyway so no
	//		 * point normalising
	//		 */
	//		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
	//			sum = 0;
	//			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
	//				if (FunctGroupArray[prey].isAssessed == TRUE) {
	//
	//					/* Add the possible combinations to allow for adult and juv vertebrate predators as well
	//					 * adult and juv prey and sediment and water column invertebrate prey
	//					 *
	//					 * If the values are not relevant then they will be 0 anyway.
	//					 */
	//					sum += availfood[pred][0][prey][0];
	//					sum += availfood[pred][0][prey][1];
	//					sum += availfood[pred][1][prey][0];
	//					sum += availfood[pred][1][prey][1];
	//				}
	//			}
	//
	//			/* Now normalise the values */
	//			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
	//				if (FunctGroupArray[prey].isAssessed == TRUE) {
	//					availfood[pred][0][prey][0] *= 1 / (sum + TINY);
	//					availfood[pred][0][prey][1] *= 1 / (sum + TINY);
	//					availfood[pred][1][prey][0] *= 1 / (sum + TINY);
	//					availfood[pred][1][prey][1] *= 1 / (sum + TINY);
	//				}
	//			}
	//		}
	//	}

	/* Set up case where rare dietary components are encountered more often */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {

		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				if (FunctGroupArray[prey].isAssessed == TRUE) {
					for (predStage = 0; predStage < K_num_invageclass; predStage++)
						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
							if ((availfood[pred][predStage][prey][preyStage] < 0.01) && (availfood[pred][predStage][prey][preyStage] > 0.0))
								altavailfood[pred][predStage][prey][preyStage] = 0.1;
							else
								altavailfood[pred][predStage][prey][preyStage] = availfood[pred][predStage][prey][preyStage];
				}
			}
		}
	}

	/* Now normalise the altavailfood array */
	Normalise_AvailFood(bm, altavailfood);

	/* Set up case where rare dietary components are encountered more often */
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++)
	//		for (j = 0; j < bm->K_num_tot_assess; j++)
	//			if ((availfood[pred][j] < 0.01) && (availfood[pred][j] > 0.0))
	//				altavailfood[pred][j] = 0.1;
	//			else
	//				altavailfood[pred][j] = availfood[pred][j];
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		sum = 0.0;
	//		for (j = 0; j < bm->K_num_tot_assess; j++)
	//			sum += altavailfood[pred][j];
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			altavailfood[pred][j] /= (sum + TINY);
	//			altavailfood[pred][j] *= CON[pred];
	//		}
	//	}

	//	/* Normalise the array so each column sums to one */
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		sum = 0.0;
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			sum += availfood[pred][j];
	//		}
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			availfood[pred][j] *= CON[pred] / (sum + TINY);
	//		}
	//	}

	/* Set up case where rare dietary components are encountered more often */
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++)
	//		for (j = 0; j < bm->K_num_tot_assess; j++)
	//			if ((availfood[pred][j] < 0.01) && (availfood[pred][j] > 0.0))
	//				altavailfood[pred][j] = 0.1;
	//			else
	//				altavailfood[pred][j] = availfood[pred][j];
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		sum = 0.0;
	//		for (j = 0; j < bm->K_num_tot_assess; j++)
	//			sum += altavailfood[pred][j];
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			altavailfood[pred][j] /= (sum + TINY);
	//			altavailfood[pred][j] *= CON[pred];
	//		}
	//	}

	if (verbose > 1) {
		for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
			if (FunctGroupArray[pred].isAssessed == TRUE) {
				for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
					if (FunctGroupArray[prey].isAssessed == TRUE) {
						for (predStage = 0; predStage < K_num_invageclass; predStage++)
							for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
								fprintf(ofp, "availfood[%s][%d][%s][%d]: %e, altavailfood[%d][%d][%d][%d]: %e\n", spNetName[pred], predStage, spNetName[prey],
										predStage, availfood[pred][predStage][prey][predStage], pred, predStage, prey, preyStage,
										altavailfood[pred][predStage][prey][predStage]);
					}
				}
			}
		}
	}

	//		if (verbose > 1) {
	//			for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//				for (j = 0; j < bm->K_num_tot_assess; j++) {
	//					fprintf(ofp, "availfood[%s][%s]: %e, altavailfood[%d][%d]: %e\n", spNetName[pred], spNetName[j], availfood[pred][j], pred, j,
	//							altavailfood[pred][j]);
	//				}
	//			}
	//		}

	/* Free up local memory */
	d_free2d(contribvert);
	return;

}
/* generating a sample from a multinomial */
static void Multinomial(int n, FPTYPE **p, int **count, int m, int numStages) {

	int i = 0, bin = 0, j;
	FPTYPE u = 0, lower = 0, upper = 0;

	/* Generate n uniform variates in the interval [0,1] */
	for (i = 0; i < n; i++) {

		u = drandom(0.0, 1.0);

		lower = 0.0;
		upper = 0.0;

		for (bin = 0; bin < m; bin++) {
			for (j = 0; j < numStages; j++) {

				/* Locate subinterval, of length p[bin], that contains the variate
				 and increment the number in that bin */
				lower = upper;
				upper += p[bin][j];
				if ((lower <= u) && (u < upper)) {
					count[bin][j]++;
					break;
				}
			}
		}
	}

	return;
}
//
///* Routine to calculate trophic levels for the various groups
//calculated as TLi = 1+sum_over_j(DCij .* TLj)
//Note TLplant = 1, TLdetrit = 1
//
//Assumes lhsmat[pred][prey] and diet[pred][prey]
//*/
//void CalculateTrophicLevels(MSEBoxModel *bm, double **tl, double ****calcdiet, int tlzone, FILE *llogfp)
//{
//	int i = 0, j = 0, num_to_check = 0, fgIndex = 0;
//	double ans = 0;
//
//	if( verbose )
//		fprintf(stderr,"Calculating trophic levels\n");
//
//	/** Set up matrices **/
//	/* Initialise matrices */
//	for(i=1; i<=bm->K_num_tot_assess; i++){
//		fgIndex = SPmappreyid[i-1]; // Get the guild.
//
//		/* Initialise everything */
//		tl[tlzone][i-1] = 1.0;
//
//		/* Start the LU decomposition by setting up Ax = b */
//		rhsmat[i] = 1.0;
//		for(j=1; j<=bm->K_num_tot_assess; j++)
//			lhsmat[i][j] = 0.0;
//		sumDiet[i] = 0.0;
//		for(j=1; j<=bm->K_num_tot_assess; j++)
//			sumDiet[i] += calcdiet[i][j];
//
//		if( sumDiet[i] != 1.0 )
//			fprintf(llogfp,"Warning: diet for %s doesn't add to 1.0\n", bm->spNAME[fgIndex]);
//
//	}
//
//	/* Set up the matrix */
//	for(i=1; i<=bm->K_num_tot_assess; i++){
//		for(j=1; j<=bm->K_num_tot_assess; j++){
//			fgIndex = SPmappreyid[i-1]; // Get the guild.
//			if(FunctGroupArray[fgIndex].invert_type == PHYTOBEN ||
//				FunctGroupArray[fgIndex].invert_type == LG_PHY ||
//				FunctGroupArray[fgIndex].invert_type == SM_PHY
//				){
//				/* For primary producers */
//				lhsmat[i][j] = 0.0;
//			} else {
//				/* For living groups */
//				lhsmat[i][j] = -calcdiet[i][j];
//			}
//		}
//		lhsmat[i][i] = 1.0 - calcdiet[i][i];
//	}
//
//	for(i=1; i<=bm->K_num_tot_assess; i++){
//		for(j=1; j<=bm->K_num_tot_assess; j++){
//			fgIndex = SPmappreyid[i-1]; // Get the guild.
//			if(FunctGroupArray[fgIndex].invert_type == LAB_DET ||
//				FunctGroupArray[fgIndex].invert_type == REF_DET
//				){
//				/* For detritus */
//				lhsmat[i][j] = 0.0;
//			}
//		}
//		lhsmat[i][i] = 1.0;
//	}
//
//	/* Find the solution */
//	num_to_check = bm->K_num_tot_assess;
//	Ludecomp(lhsmat,num_to_check,permpivot,&ans);
//	Lubacksub(lhsmat,num_to_check,permpivot,rhsmat);
//
//	/* Copy back the solution */
//	for(i=0; i<bm->K_num_tot_assess; i++)
//		tl[tlzone][i] = rhsmat[i+1];
//
//	return;
//}

/**
 * \bried Calculate the trophic levels of the given diet matrix.
 *
 * Note the coefftmat matrix is bit different to how the other data is stored. Its done this way to allow use of the
 * Ludecomp and Lubacksub functions without them having to be written to deal with additional dimensions.
 *
 *
 * Routine to calculate trophic levels for the various groups
 * calculated as TLi = 1+sum_over_j(DCij .* TLj)
 * Note TLplant = 1, TLdetrit = 1
 * Assumes coefftmat[pred][prey] and diet[pred][prey]
 *
 */
void CalculateTrophicLevels(MSEBoxModel *bm, double **tl, double ****diet, int tlzone, FILE *llogfp){
	int pred, predStage, prey, preyStage;
	FPTYPE ans = 0;
	FPTYPE *rhsmat;
	FPTYPE **sumDiet;
	FPTYPE **lhsmat;
	int num_to_check;


	/* Allocate and init the local arrays */
	rhsmat = AllocInit1DArrayDouble(2 * bm->K_num_tot_sp, 0.0);
	lhsmat = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);

	/* Really need to change this to be like the old array so we can use the solve functions without having to change them too much */
	sumDiet = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);

	/** Set up matrices **/
	/* Initialise matrices */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE) {
			for (predStage = 0; predStage < K_num_invageclass; predStage++) {
				/* Initialise everything */
				tl[pred][predStage] = 1.0;

				/* Start the LU decomposition by setting up Ax = b */
				rhsmat[pred * 2 + predStage] = 1.0;

				/* Check the diet sums to 1.0 */
				sumDiet[pred][predStage] = 0.0;
				for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
					if (FunctGroupArray[prey].isAssessed == TRUE) {
						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++) {
							sumDiet[pred][predStage] = diet[pred][predStage][prey][preyStage];
						}
					}
				}
				if(sumDiet[pred][predStage] != 1.0)
					fprintf(llogfp,"Warning: diet for %s doesn't add to 1.0\n", FunctGroupArray[pred].groupCode);
			}
		}
	}

	/* Set up the matrix */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE) {
			if (FunctGroupArray[pred].isDetritus == FALSE) {
				for (predStage = 0; predStage < K_num_invageclass; predStage++) {
					for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
						if (FunctGroupArray[prey].isAssessed == TRUE) {
							for (preyStage = 0; preyStage < K_num_invageclass; preyStage++) {

								if(FunctGroupArray[pred].invert_type == PHYTOBEN ||
												FunctGroupArray[pred].invert_type == LG_PHY ||
												FunctGroupArray[pred].invert_type == SM_PHY
												){
										/* For primary producers */
										lhsmat[(pred * 2) + predStage][prey * 2 + preyStage] = 0.0;
									}
								else{
									/* For living groups */
									lhsmat[(pred * 2) + predStage][prey * 2 + preyStage] = -diet[pred][predStage][prey][preyStage];
								}
							}
						}
					}
					lhsmat[(pred * 2) + predStage][pred * 2 + predStage] = 1.0 - diet[pred][predStage][prey][preyStage];
				}
			}
		}
	}

	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isDetritus == FALSE) {
			for (predStage = 0; predStage < K_num_invageclass; predStage++) {
				for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
					for (preyStage = 0; preyStage < K_num_invageclass; preyStage++) {
						/* For detritus */
						if (FunctGroupArray[pred].isDetritus == TRUE) {
							lhsmat[(pred * 2) + predStage][prey * 2 + preyStage]  = 0.0;
						}
					}
				}
				lhsmat[(pred * 2) + predStage][pred * 2 + predStage] = 1.0;
			}
		}
	}


	/* Find the solution */
	num_to_check = bm->K_num_tot_sp * 2;
	Ludecomp(lhsmat, bm->K_num_tot_sp * 2, permpivot, &ans);
	Lubacksub(lhsmat, bm->K_num_tot_sp * 2, permpivot, rhsmat);

	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE) {

			for (predStage = 0; predStage < K_num_invageclass; predStage++) {
				tl[pred][predStage] = rhsmat[pred * 2 + predStage];
			}
		}
	}

	d_free2d(lhsmat);
	d_free1d(rhsmat);
	d_free2d(sumDiet);

}
//
///* Routine to calculate trophic levels for the various groups
// calculated as TLi = 1+sum_over_j(DCij .* TLj)
// Note TLplant = 1, TLdetrit = 1
//
// Assumes coefftmat[pred][prey] and diet[pred][prey]
// */
//void CalculateTrophicLevels(MSEBoxModel *bm, FPTYPE ***tl, FPTYPE ****indiet, FPTYPE ****offdiet, FPTYPE ****totdiet, FILE *ofp) {
//
//	if (verbose)
//		fprintf(stderr, "Calculating inshore trophic levels\n");
//
//	/* Inshore */
//	Calculate_Location_Trophic_Levels(bm, tl[0], indiet);
//
//	//	for (i = 0; i < bm->K_num_tot_assess; i++) {
//	//		rhsmat[i] = 1.0;
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = 0.0;
//	//	}
//	//	for (i = 0; i < bm->K_num_live; i++) {
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = -indiet[i][j];
//	//		coefftmat[i][i] = 1.0 - indiet[i][i];
//	//	}
//	//
//	//	for (i = bm->K_num_live; i < bm->K_num_tot_assess; i++) {
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = 0.0;
//	//		coefftmat[i][i] = 1.0;
//	//	}
//	//
//	//	Ludecomp(coefftmat, bm->K_num_tot_assess, permpivot, &ans);
//	//	Lubacksub(coefftmat, bm->K_num_tot_assess, permpivot, rhsmat);
//	//
//	//	for (i = 0; i < bm->K_num_tot_assess; i++)
//	//		tl[0][i] = rhsmat[i];
//
//	if (verbose)
//		fprintf(stderr, "Calculating offdiet trophic levels\n");
//
//	/* Offshore */
//	Calculate_Location_Trophic_Levels(bm, tl[1], offdiet);
//
//	//	for (i = 0; i < bm->K_num_tot_assess; i++) {
//	//		rhsmat[i] = 1.0;
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = 0.0;
//	//	}
//	//	for (i = 0; i < bm->K_num_live; i++) {
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = -offdiet[i][j];
//	//		coefftmat[i][i] = 1.0 - offdiet[i][i];
//	//	}
//	//
//	//	for (i = bm->K_num_live; i < bm->K_num_tot_assess; i++) {
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = 0.0;
//	//		coefftmat[i][i] = 1.0;
//	//	}
//	//
//	//	Ludecomp(coefftmat, bm->K_num_tot_assess, permpivot, &ans);
//	//	Lubacksub(coefftmat, bm->K_num_tot_assess, permpivot, rhsmat);
//	//
//	//	for (i = 0; i < bm->K_num_tot_assess; i++)
//	//		tl[1][i] = rhsmat[i];
//
//	if (verbose)
//		fprintf(stderr, "Calculating totdiet trophic levels\n");
//
//	/* Total area */
//	Calculate_Location_Trophic_Levels(bm, tl[2], totdiet);
//
//	//	for (i = 0; i < bm->K_num_tot_assess; i++) {
//	//		rhsmat[i] = 1.0;
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = 0.0;
//	//	}
//	//	for (i = 0; i < bm->K_num_live; i++) {
//	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
//	//			coefftmat[i][j] = -totdiet[i][j];
//	//		}
//	//		coefftmat[i][i] = 1.0 - totdiet[i][i];
//	//	}
//	//
//	//	for (i = bm->K_num_live; i < bm->K_num_tot_assess; i++) {
//	//		for (j = 0; j < bm->K_num_tot_assess; j++)
//	//			coefftmat[i][j] = 0.0;
//	//		coefftmat[i][i] = 1.0;
//	//	}
//	//
//	//	Ludecomp(coefftmat, bm->K_num_tot_assess, permpivot, &ans);
//	//	Lubacksub(coefftmat, bm->K_num_tot_assess, permpivot, rhsmat);
//	//
//	//	for (i = 0; i < bm->K_num_tot_assess; i++) {
//	//		tl[2][i] = rhsmat[i];
//	//	}
//
//	return;
//}

/*************************** Model Set-up Routines ****************************/
/* This routine constructs the preference matrix used to calculate
 the diet matrices (order of prey inverts_pred_id, juvenile and adult of each
 vertebrate group and then the detritus groups. Note: for vertebrates there
 is a diet entry for adults and another for juveniles
 */
void setPreferenceMatrix(MSEBoxModel *bm, FILE *ofp) {
	double sum;
	int pred, predStage, prey, preyStage;
	int habitat;

	/* Initialise */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		for (predStage = 0; predStage < 2; predStage++) {
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				for (preyStage = 0; preyStage < 2; preyStage++) {
					dietpref[pred][predStage][prey][preyStage] = 0.0;
				}
			}
		}
	}

	/* Consumer diets */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		switch (FunctGroupArray[pred].groupType) {

		case AGE_STRUCTURED:
			for (predStage = 0; predStage <= 1; predStage++) {
				for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
					switch (FunctGroupArray[prey].groupType) {
					case AGE_STRUCTURED: /* intentional follow through */
					case AGE_STRUCTURED_BIOMASS:
						for (preyStage = 0; preyStage <= 1; preyStage++) {
							dietpref[pred][predStage][prey][preyStage] = bm->pSPVERTeat[pred][prey][predStage][preyStage];
						}
						break;
					case BIOMASS:
						preyStage = 0;
						dietpref[pred][predStage][prey][0] = bm->pSPVERTeat[pred][prey][predStage][0];
						break;
					}
				}
			}
			break;

		case AGE_STRUCTURED_BIOMASS:

			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				switch (FunctGroupArray[prey].groupType) {
				case AGE_STRUCTURED: /* intentional follow through */
				case AGE_STRUCTURED_BIOMASS:
					for (preyStage = 0; preyStage <= 1; preyStage++) {
						/* Get the summation of the cohorts for this age structured biomass group */
						sum = 0.0;
						for (predStage = 0; predStage <= 1; predStage++) {
							sum += FunctGroupArray[pred].pSPEat[predStage][prey][wc_id];
						}
						dietpref[pred][0][prey][preyStage] = sum / 2;
					}

					break;
				case BIOMASS:
					sum = 0.0;

					if (FunctGroupArray[prey].isDetritus == TRUE) {
						/* allow for the sediment and wc values */
						for (habitat = wc_id; habitat <= sed_id; habitat++) {
							sum = 0.0;
							/* Need to allow for the adult and juv age_sturctured_biomass prey values */
							for (predStage = 0; predStage <= 1; predStage++) {
								sum += FunctGroupArray[pred].pSPEat[predStage][prey][habitat];
							}
							dietpref[pred][0][prey][habitat] = sum / 2;
						}
					} else {
						sum = 0.0;
						for (predStage = 0; predStage <= 1; predStage++) {
							sum += FunctGroupArray[pred].pSPEat[predStage][prey][WC];
						}
						dietpref[pred][0][prey][0] = sum / 2;
					}

					break;
				}

			}

			break;
		case BIOMASS:
			/* Need to remember that detritus will not be a predator so we don't need to worry about the
			 * location of the detritus predators.
			 */
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				/* If this is a detritus group then we need to allow for sediment and water column values */

				switch (FunctGroupArray[prey].groupType) {

				case AGE_STRUCTURED: /* intentional follow through */
				case AGE_STRUCTURED_BIOMASS:
					dietpref[pred][0][prey][preyStage] = FunctGroupArray[pred].pSPEat[0][prey][wc_id];
					break;
				case BIOMASS:
					if (FunctGroupArray[prey].isDetritus == TRUE) {
						/* allow for the sediment and wc values */
						for (habitat = wc_id; habitat <= sed_id; habitat++) {
							dietpref[pred][0][prey][habitat] = FunctGroupArray[pred].pSPEat[0][prey][habitat];
						}
					} else {
						dietpref[pred][0][prey][0] = FunctGroupArray[pred].pSPEat[0][prey][wc_id];
					}
					break;
				}
			}
			break;

		}
	}
	//
	//	/* Consumer diets */
	//	for (j = 0; j < bm->K_num_tot_assess; j++) {
	//		prey = SPmappreyid[j]; // Get the guild.
	//
	//		if (j >= FPLeatj_id && j < DLpred_id) {
	//			ix = (j - FPLeatj_id) / 2;
	//			if (ix - floor(ix) < 0.4) {
	//				/* So odd numbers idenitifed as difference = 0.5
	//				 not set to 0.5 here incase of rounding error putting
	//				 it as 0.49999 etc
	//				 */
	//				stage = 0;
	//			} else {
	//				stage = 1;
	//			}
	//
	//			dietpref[FPLeatj_id][j] = bm->pSPVERTeat[FPL_id][prey][0][stage];
	//			dietpref[FPLeata_id][j] = bm->pSPVERTeat[FPL_id][prey][1][stage];
	//			dietpref[FPOeatj_id][j] = bm->pSPVERTeat[FPO_id][prey][0][stage];
	//			dietpref[FPOeata_id][j] = bm->pSPVERTeat[FPO_id][prey][1][stage];
	//			dietpref[FPSeatj_id][j] = bm->pSPVERTeat[FPS_id][prey][0][stage];
	//			dietpref[FPSeata_id][j] = bm->pSPVERTeat[FPS_id][prey][1][stage];
	//			dietpref[FVDeatj_id][j] = bm->pSPVERTeat[FVD_id][prey][0][stage];
	//			dietpref[FVDeata_id][j] = bm->pSPVERTeat[FVD_id][prey][1][stage];
	//			dietpref[FVVeatj_id][j] = bm->pSPVERTeat[FVV_id][prey][0][stage];
	//			dietpref[FVVeata_id][j] = bm->pSPVERTeat[FVV_id][prey][1][stage];
	//			dietpref[FVSeatj_id][j] = bm->pSPVERTeat[FVS_id][prey][0][stage];
	//			dietpref[FVSeata_id][j] = bm->pSPVERTeat[FVS_id][prey][1][stage];
	//			dietpref[FVTeatj_id][j] = bm->pSPVERTeat[FVT_id][prey][0][stage];
	//			dietpref[FVTeata_id][j] = bm->pSPVERTeat[FVT_id][prey][1][stage];
	//			dietpref[FVOeatj_id][j] = bm->pSPVERTeat[FVO_id][prey][0][stage];
	//			dietpref[FVOeata_id][j] = bm->pSPVERTeat[FVO_id][prey][1][stage];
	//			dietpref[FVBeatj_id][j] = bm->pSPVERTeat[FVB_id][prey][0][stage];
	//			dietpref[FVBeata_id][j] = bm->pSPVERTeat[FVB_id][prey][1][stage];
	//			dietpref[FBPeatj_id][j] = bm->pSPVERTeat[FBP_id][prey][0][stage];
	//			dietpref[FBPeata_id][j] = bm->pSPVERTeat[FBP_id][prey][1][stage];
	//			dietpref[FMMeatj_id][j] = bm->pSPVERTeat[FMM_id][prey][0][stage];
	//			dietpref[FMMeata_id][j] = bm->pSPVERTeat[FMM_id][prey][1][stage];
	//			dietpref[FMNeatj_id][j] = bm->pSPVERTeat[FMN_id][prey][0][stage];
	//			dietpref[FMNeata_id][j] = bm->pSPVERTeat[FMN_id][prey][1][stage];
	//			dietpref[FDDeatj_id][j] = bm->pSPVERTeat[FDD_id][prey][0][stage];
	//			dietpref[FDDeata_id][j] = bm->pSPVERTeat[FDD_id][prey][1][stage];
	//			dietpref[FDSeatj_id][j] = bm->pSPVERTeat[FDS_id][prey][0][stage];
	//			dietpref[FDSeata_id][j] = bm->pSPVERTeat[FDS_id][prey][1][stage];
	//			dietpref[FDBeatj_id][j] = bm->pSPVERTeat[FDB_id][prey][0][stage];
	//			dietpref[FDBeata_id][j] = bm->pSPVERTeat[FDB_id][prey][1][stage];
	//			dietpref[FDCeatj_id][j] = bm->pSPVERTeat[FDC_id][prey][0][stage];
	//			dietpref[FDCeata_id][j] = bm->pSPVERTeat[FDC_id][prey][1][stage];
	//			dietpref[FDOeatj_id][j] = bm->pSPVERTeat[FDO_id][prey][0][stage];
	//			dietpref[FDOeata_id][j] = bm->pSPVERTeat[FDO_id][prey][1][stage];
	//			dietpref[FDFeatj_id][j] = bm->pSPVERTeat[FDF_id][prey][0][stage];
	//			dietpref[FDFeata_id][j] = bm->pSPVERTeat[FDF_id][prey][1][stage];
	//			dietpref[FDEeatj_id][j] = bm->pSPVERTeat[FDE_id][prey][0][stage];
	//			dietpref[FDEeata_id][j] = bm->pSPVERTeat[FDE_id][prey][1][stage];
	//			dietpref[FDMeatj_id][j] = bm->pSPVERTeat[FDM_id][prey][0][stage];
	//			dietpref[FDMeata_id][j] = bm->pSPVERTeat[FDM_id][prey][1][stage];
	//			dietpref[FDPeatj_id][j] = bm->pSPVERTeat[FDP_id][prey][0][stage];
	//			dietpref[FDPeata_id][j] = bm->pSPVERTeat[FDP_id][prey][1][stage];
	//			dietpref[SHBeatj_id][j] = bm->pSPVERTeat[SHB_id][prey][0][stage];
	//			dietpref[SHBeata_id][j] = bm->pSPVERTeat[SHB_id][prey][1][stage];
	//			dietpref[SHDeatj_id][j] = bm->pSPVERTeat[SHD_id][prey][0][stage];
	//			dietpref[SHDeata_id][j] = bm->pSPVERTeat[SHD_id][prey][1][stage];
	//			dietpref[SHCeatj_id][j] = bm->pSPVERTeat[SHC_id][prey][0][stage];
	//			dietpref[SHCeata_id][j] = bm->pSPVERTeat[SHC_id][prey][1][stage];
	//			dietpref[SHPeatj_id][j] = bm->pSPVERTeat[SHP_id][prey][0][stage];
	//			dietpref[SHPeata_id][j] = bm->pSPVERTeat[SHP_id][prey][1][stage];
	//			dietpref[SHReatj_id][j] = bm->pSPVERTeat[SHR_id][prey][0][stage];
	//			dietpref[SHReata_id][j] = bm->pSPVERTeat[SHR_id][prey][1][stage];
	//			dietpref[SSKeatj_id][j] = bm->pSPVERTeat[SSK_id][prey][0][stage];
	//			dietpref[SSKeata_id][j] = bm->pSPVERTeat[SSK_id][prey][1][stage];
	//			dietpref[SBeatj_id][j] = bm->pSPVERTeat[SB_id][prey][0][stage];
	//			dietpref[SBeata_id][j] = bm->pSPVERTeat[SB_id][prey][1][stage];
	//			dietpref[SPeatj_id][j] = bm->pSPVERTeat[SP_id][prey][0][stage];
	//			dietpref[SPeata_id][j] = bm->pSPVERTeat[SP_id][prey][1][stage];
	//			dietpref[REPeatj_id][j] = bm->pSPVERTeat[REP_id][prey][0][stage];
	//			dietpref[REPeata_id][j] = bm->pSPVERTeat[REP_id][prey][1][stage];
	//			dietpref[PINeatj_id][j] = bm->pSPVERTeat[PIN_id][prey][0][stage];
	//			dietpref[PINeata_id][j] = bm->pSPVERTeat[PIN_id][prey][1][stage];
	//			dietpref[WDGeatj_id][j] = bm->pSPVERTeat[WDG_id][prey][0][stage];
	//			dietpref[WDGeata_id][j] = bm->pSPVERTeat[WDG_id][prey][1][stage];
	//			dietpref[WHBeatj_id][j] = bm->pSPVERTeat[WHB_id][prey][0][stage];
	//			dietpref[WHBeata_id][j] = bm->pSPVERTeat[WHB_id][prey][1][stage];
	//			dietpref[WHSeatj_id][j] = bm->pSPVERTeat[WHS_id][prey][0][stage];
	//			dietpref[WHSeata_id][j] = bm->pSPVERTeat[WHS_id][prey][1][stage];
	//			dietpref[WHTeatj_id][j] = bm->pSPVERTeat[WHT_id][prey][0][stage];
	//			dietpref[WHTeata_id][j] = bm->pSPVERTeat[WHT_id][prey][1][stage];
	//		} else { /* Invertebrate prey and vertebrate pred*/
	//			//TODO: there must be a better way of doing this.
	//			for (sp = FPLeatj_id; sp <= WDGeata_id; sp++) {
	//				printf("SPpreyid[%d]  %d\n", sp, SPpreyid[sp]);
	//				printf("FunctGroupArray[SPpreyid[sp]].pSPEat[0][prey][wc_id] = %e\n", FunctGroupArray[SPpreyid[sp]].pSPEat[0][prey][wc_id]);
	//				dietpref[sp][j] = FunctGroupArray[SPpreyid[sp]].pSPEat[0][prey][wc_id];
	//			}
	//		}
	//
	//		/* Now deal with the invertebrate prey  */
	//		for (sp = ZSpred_id; sp < BMDpred_id; sp++) {
	//
	//			guild = SPpreyid[sp];
	//			switch (FunctGroupArray[guild].groupType) {
	//			case AGE_STRUCTURED_BIOMASS:
	//				sum = 0.0;
	//				for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++)
	//					sum += FunctGroupArray[guild].pSPEat[cohort][prey][wc_id];
	//				dietpref[sp][j] = sum;
	//				break;
	//			case BIOMASS:
	//				dietpref[sp][j] = FunctGroupArray[guild].pSPEat[0][prey][wc_id];
	//				break;
	//			case AGE_STRUCTURED:
	//				/* Do nothing - handled above */
	//				break;
	//			}
	//		}
	//	}

	//	free1d(CONii);
	return;
}
