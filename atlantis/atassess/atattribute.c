/**
 \file
 \brief Routines to calculate true value of attributes.
 \ingroup atassess

 File:           atattribute.c

 Created:        8/8/2004

 Author:         Beth Fulton

 Purpose:        Routines to calculate true value of attributes.
 Modified from general bay version of sampling model

 Arguments:      bm    - Pointer to box model.

 Returns:        void

 Revisions:      8/8/2004 Created from southeast attribute.c

 12/9/2004 Adding annual_sample to reduce code for
 calculating attributes

 21/9/2004 Created atecology.c from mseecom.c. And renamed
 FSL, FSO, FSF, FST and FSG to generic names so apply to
 other models/generic case.
 FDC -> FSL  (Ling -> Demersal_DC_Fish)
 FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 FSF -> FDB  (Flathead -> Demersal_B_Fish)
 FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 FSG -> SHB  (Gummy_Shark -> Shark_B)

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers.

 7/10/2004 Added write out for additional bioloigcal groups
 (PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

 16/8/2005 Put in default case for all switch statements

 5/9/2006 Reset parameters so all fisheries can access all fished groups.
 Output still restricted however.

 27/5/2008 Added sample_now so could allow for continuous sampling

 29/5/2008 Added attrib_id entry to sampling arrays so that can allow
 for continuous sampling rather than annual only

 28/11/2008 Bec Gorton
 Moved the attribute files into the atAssessStructure so they
 can be correctly closed at the end of the model run. Functions associated with
 the atAssessStrcture can be found in atAssessStrcuture.c


 *********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

void InitAttribArray(MSEBoxModel *bm, FILE *ofp) {
	int b, k, j, sp;
	int detIndex;

	/* Only initialise at the start of the year - otherwise skip ahead */
	if (bm->annual_sample)
		return;

	for (b = 0; b < bm->nfzones; b++) {
		for (k = 0; k < 3; k++) {
			sampleprocess[k][b][attrib_id] = 0.0;
			samplephys[k][b][attrib_id] = 0.0;
		}
		for (k = 3; k < 6; k++) {
			samplephys[k][b][attrib_id] = 0.0;
		}
		for (k = 0; k < bm->K_num_tot_sp; k++) {
			if (FunctGroupArray[k].isVertebrate == FALSE) {
				if (FunctGroupArray[k].isDetritus == TRUE) {
					detIndex = k + bm->K_num_detritus - bm->K_num_tot_sp;
					sampledetbiom[detIndex][WC][b][attrib_id] = 0.0;
					sampledetbiom[detIndex][SED][b][attrib_id] = 0.0;
				} else {
					samplebiom[k][b][attrib_id] = 0.0;
				}
			}
		}

		for (k = 0; k < bm->K_num_prod; k++) {
			sampleprod[k][b][attrib_id] = 0.0;
		}
		for (k = 0; k < bm->K_num_eat; k++) {
			sampleeat[k][b][attrib_id] = 0.0;
		}
		for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
			for (k = 0; k < bm->K_num_size; k++) {
				for (j = 0; j < 7; j++) {
					individVERTinfo[j][k][sp][b][attrib_id] = 0.0;
				}
			}
		}
		for (k = 0; k < bm->K_num_vert_sp; k++)
			for (j = 0; j < 11; j++)
				stockinfo[j][k][b][attrib_id] = 0.0;
		for (k = 0; k < bm->K_num_invfished; k++)
			for (j = 0; j < 3; j++)
				invstockinfo[j][k][b][attrib_id] = 0.0;
		for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
			for (k = 0; k < bm->maxage; k++)
				for (j = 0; j < bm->K_num_size; j++)
					agelengthkey[j][k][sp][b][attrib_id] = 0.0;
		}
	}

	return;
}

void AtrributeValues(MSEBoxModel *bm, FILE *ofp)
/* Calculates true values of the attributes that the indices supposedly proxy */
{
	int b = 0, k = 0, sp = 0, charindx = 0, jj = 0, matage = 0, nt = 0;
	FPTYPE step1 = 0, newnums = 0, scalarsum = 0;

	nt = (int) (bm->dt / 86400.0);

	if (verbose)
		fprintf(stderr, "Calculating true attribute values\n");

	/* Save old numbers of babies (young of the year) */
	for (b = 0; b < bm->nfzones; b++) {
		charindx = 0;
		for (sp = 0; sp < bm->K_num_vert_sp; sp++) {

			if (FunctGroupArray[sp].speciesParams[isbird_id] > 1) {
				/* Seabirds and penguins */
				oldbaby[charindx][b][attrib_id] = stockinfo[sstocknums_id][sp][b][attrib_id] * individVERTinfo[istocknums_id][0][sp][b][attrib_id];
				charindx++;
			}
			if (FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
				/* Mammals */
				step1 = minpool;
				/* Note: Using year classes so use agemat * age classsize */
				matage = (int) (FunctGroupArray[sp].speciesParams[age_mat_id] * FunctGroupArray[sp].speciesParams[AgeClassSize_id]);
				if (matage > bm->maxage)
					matage = bm->maxage;

				for (jj = 0; jj < matage; jj++) {
					scalarsum = 0;
					for (k = 0; k < bm->K_num_size; k++) {
						newnums = stockinfo[sstocknums_id][sp][b][attrib_id] * individVERTinfo[istocknums_id][k][sp][b][attrib_id]
								* agelengthkey[k][jj][sp][b][attrib_id];
						scalarsum += individVERTinfo[istocknums_id][k][sp][b][attrib_id] * agelengthkey[k][jj][sp][b][attrib_id];
						step1 += newnums;
					}
				}
				oldbaby[charindx][b][attrib_id] = step1;
				charindx++;
			}
		}
	}

	/* Now that the the number of babies has been recorded reset the data flag
	 Actually dropped the reset so that got results more typical of real data,
	 i.e. data not lagged.
	 firstdata = 0;
	 */

	/* Initialise arrays */
	InitAttribArray(bm, ofp);

	/* Invertebrate attributes */
	InvertebrateAttributes(bm);

	/* mammal attributes */
	CharismaticAttributes(bm, ofp);

	/* Fisheries attributes */
	FisheriesAttributes(bm, ofp);

	/* Fish attributes */
	FishAttributes(bm, ofp);

	/* Calculate Indices */
	TrueValues(bm, ofp);

	/* Write output files */
	if (bm->annual_assess)
		WriteAttributes(bm, nt);

	return;
}

void InvertebrateAttributes(MSEBoxModel *bm)
/* This reads in the value of the tracer at each timestep
 */
{
	int sp;
	int bb = 0, b = 0, i = 0, z = 0;
	FPTYPE sample = 0, min = 0;
	int detIndex;

	/* Scientific sampling */

	if (verbose)
		fprintf(stderr, "Invert attributes\n");

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;

		/* Physical characteristics */
		sample = phys[salinity_id][b];
		samplephys[0][z][attrib_id] += sample * samplearea[bb];
		for (i = light_wc_id; i < don_wc_id; i++) {
			sample = phys[i][b];
			samplephys[i - 2][z][attrib_id] += sample * samplearea[bb];
		}
		/* Processes */
		for (i = 0; i < 3; i++) {
			sample = physprocess[i][b];
			sampleprocess[i][z][attrib_id] += sample * samplearea[bb];
		}
		/* Biomass */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == FALSE) {

				if (FunctGroupArray[sp].isDetritus == TRUE) {
					detIndex = sp + bm->K_num_detritus - bm->K_num_tot_sp;

					sample = biolbiom[sp][b][WC];
					sampledetbiom[detIndex][WC][z][attrib_id] += sample * samplearea[bb];

					sample = biolbiom[sp][b][SED];
					sampledetbiom[detIndex][SED][z][attrib_id] += sample * samplearea[bb];

				} else {
					sample = biolbiom[sp][b][WC];
					samplebiom[sp][z][attrib_id] += sample * samplearea[bb];
				}
			}
		}
		//		for (i = PLinv_id; i < bm->K_num_invert + bm->K_num_detritus; i++) {
		//			sample = biolbiom[i][b];
		//			samplebiom[i][z][attrib_id] += sample * samplearea[bb];
		//		}

		/* Production */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].isDetritus == FALSE) {
				sample = biolprod[i][b];
				sampleprod[i][z][attrib_id] += sample * samplearea[bb];
			}
		}

		/* Consumption */
		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == FALSE && (FunctGroupArray[i].isPredator == TRUE || FunctGroupArray[i].isBacteria == TRUE)) {
				sample = bioleat[i][b];
				sampleeat[i][z][attrib_id] += sample * samplearea[bb];
			}
		}
		//		for (i = ZSeat_id; i < bm->K_num_eat; i++) {
		//			sample = bioleat[i][b];
		//			sampleeat[i][z][attrib_id] += sample * samplearea[bb];
		//		}

	}

	/* Get minimum consumption term for inverts */
	for (z = 0; z < bm->nfzones; z++) {
		min = MAXDOUBLE;
		for (i = 0; i < bm->K_num_eat; i++)
			if ((sampleeat[i][z][attrib_id] > 0.0) && (sampleeat[i][z][attrib_id] < min))
				min = sampleeat[i][z][attrib_id];
		mineat[z][attrib_id] = min;
	}

	return;

}

/* Fisheries independent sampling and also estimates of biomass etc based on catch for the
 mammal groups (mammals and birds) */
void CharismaticAttributes(MSEBoxModel *bm, FILE *ofp) {

	int chrt = 0, b = 0, z = 0, i = 0, j = 0, k = 0, indx = 0, bb = 0, nraw = 0, sp = 0, naa = 0, nsubages = 0, ninsubage = 0, ltc = 0, cage = 0, fishery_id =
			0;
	FPTYPE wgt = 0, lngth = 0, raw = 0, rawN = 0, rawW = 0, sum = 0, vol = 0;

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	if (verbose)
		fprintf(stderr, "mammal attributes\n");

	/* Initialise the local arrays */

	for (z = 0; z < bm->nfzones; z++) {
		for (k = 0; k < 4; k++) {
			for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
				totnums[k][sp][z] = 0.0;
			}
		}
	}

	/* Initialise the bins */
	for (i = 0; i < bm->K_num_size; i++)
		for (b = 0; b < bm->nfzones; b++)
			for (k = 0; k < bm->K_num_vert_sp; k++)
				if ((FunctGroupArray[k].speciesParams[isbird_id] > 0) || (FunctGroupArray[k].speciesParams[ismammal_id] > 0)) {

					for (j = 0; j < 5; j++)
						sizebins[j][k][b][i][0][attrib_id] = 0.0;
				}

	for (k = 0; k < bm->K_num_vert_sp; k++)
		if ((FunctGroupArray[k].speciesParams[isbird_id] > 0) || (FunctGroupArray[k].speciesParams[ismammal_id] > 0)) {
			for (b = 0; b < bm->nfzones; b++)
				for (j = 0; j < bm->maxage; j++)
					for (i = 0; i < bm->K_num_size; i++)
						agebins[k][b][j][i][attrib_id] = 0.0;
		}

	for (b = 0; b < bm->nfzones; b++)
		for (j = 0; j < bm->K_num_charis; j++)
			oldbaby[j][b][attrib_id] = 0;

	for (b = 0; b < bm->nbox; b++) {
		if (bm->boxes[b].type != BOUNDARY) {
			z = bm->boxes[b].zone - 1;

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[isbird_id] > 0) {
					for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
						if (chrt < 2) {
							/* Get juvenile and newly fledged bird information */
							/* Weights */
							raw = biolVERTinfo[bstruct_id][SP_id][chrt][b] + biolVERTinfo[bres_id][SP_id][chrt][b];
							rawW = raw;
							individVERTinfo[iweight_id][chrt][SP_id][z][attrib_id] += raw;

							/* Numbers in stock */
							raw = biolVERTinfo[bstocknums_id][SP_id][chrt][b];
							rawN = raw;
							individVERTinfo[istocknums_id][chrt][SP_id][z][attrib_id] += raw;
							if (chrt)
								oldbaby[SPchar_id][z][attrib_id] += raw;

							/* Numbers in catch*/
							raw = biolVERTinfo[bcatchnums_id][SP_id][chrt][b];
							individVERTinfo[icatchnums_id][0][SP_id][z][attrib_id] += raw;

							/* Biomass */
							individVERTinfo[ibiomass_id][chrt][SP_id][z][attrib_id] += rawW * rawN / (bm->boxes[b].area + TINY);

							/* Discards */
							raw = biolVERTinfo[bdiscards_id][SP_id][chrt][b];
							individVERTinfo[idiscards_id][chrt][SP_id][z][attrib_id] += raw;

						} else {
							/* Get Adult bird information */
							/* Weights */
							raw = biolVERTinfo[bstruct_id][SP_id][chrt][b] + biolVERTinfo[bres_id][SP_id][chrt][b];
							rawW = raw;
							individVERTinfo[iweight_id][2][SP_id][z][attrib_id] += raw;

							/* Numbers in stock */
							raw = biolVERTinfo[bstocknums_id][SP_id][chrt][b];
							rawN = raw;
							individVERTinfo[istocknums_id][2][SP_id][z][attrib_id] += raw;

							/* Numbers in catch*/
							raw = biolVERTinfo[bcatchnums_id][SP_id][chrt][b];
							individVERTinfo[idiscards_id][2][SP_id][z][attrib_id] += raw;

							/* Biomass */
							individVERTinfo[ibiomass_id][2][SP_id][z][attrib_id] += rawW * rawN / (bm->boxes[b].area + TINY);

							/* Discards */
							raw = biolVERTinfo[bdiscards_id][SP_id][chrt][b];
							individVERTinfo[idiscards_id][2][SP_id][z][attrib_id] += raw;
						}
					}
				}
			}
			/* Total mammal stock numbers */
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
					for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
						raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
						stockinfo[sstocknums_id][sp][z][attrib_id] += raw;
					}
				}
			}
		}
	}
	for (z = 0; z < bm->nfzones; z++) {
		for (sp = 0; sp < bm->K_num_to_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[isbird_id] > 0) {
				for (chrt = 0; chrt < 3; chrt++) {
					/* Bird stock biomasses */
					stockinfo[sbiomass_id][sp][z][attrib_id] += individVERTinfo[ibiomass_id][chrt][sp][z][attrib_id];

					/* Bird stock numbers */
					stockinfo[sstocknums_id][sp][z][attrib_id] += individVERTinfo[istocknums_id][chrt][sp][z][attrib_id];

					/* Bird catch numbers */
					stockinfo[scatchnums_id][sp][z][attrib_id] += individVERTinfo[icatchnums_id][chrt][sp][z][attrib_id];
				}
				for (chrt = 0; chrt < 3; chrt++) {
					/* Normalise individual bird numbers */
					individVERTinfo[istocknums_id][chrt][sp][z][attrib_id] /= (stockinfo[sstocknums_id][sp][z][attrib_id] + TINY);
					individVERTinfo[icatchnums_id][chrt][sp][z][attrib_id] /= (stockinfo[scatchnums_id][sp][z][attrib_id] + TINY);
				}
			}
		}
	}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		vol = phys[vol_id][b];

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
				indx = sp;
				fishery_id = (int) (FunctGroupArray[sp].speciesParams[primary_fishery_id]);
				/* Sampling mammal size structure per zone */
				for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
					/* Size and weight */
					wgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
					lngth = GetLength(wgt, indx);

					/* Stock */
					raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
					nraw = (int) (ceil(raw));
					SortLengthWeight(0, 1, sizestocknums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);
					nsubages = (int) (ceil(FunctGroupArray[sp].speciesParams[AgeClassSize_id] + 0.5));
					for (naa = 0; naa < nsubages; naa++) {
						/* Assume animal uniformly distributed in age class - may not be right! */
						cage = (int) (floor((chrt + drandom(0.0, 1.0)) * FunctGroupArray[sp].speciesParams[AgeClassSize_id] + 0.5));
						ninsubage = nraw / nsubages;
						LengthAgeKey(z, indx, cmaxsize, lngth, cage, cmaxage, ninsubage, attrib_id);
					}

					/* Catch */
					raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
					nraw = (int) (ceil(raw));
					SortLengthWeight(0, 1, sizecatchnums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);

					/* Discards */
					raw = biolVERTinfo[bdiscards_id][sp][chrt][b];
					nraw = (int) (ceil(raw));
					SortLengthWeight(0, 1, sizediscardnums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);

					if (bm->sample_now) {

						/* Mammal Production */
						raw = biolVERTinfo[bprod_id][sp][chrt][b];

						stockinfo[sprod_id][sp][z][attrib_id] += raw * samplearea[bb] * ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

						/* Mammal Consumption */
						raw = biolVERTinfo[beat_id][sp][chrt][b];
						stockinfo[seat_id][sp][z][attrib_id] += raw * samplearea[bb];
					}
				}
			}
		}

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[isbird_id] > 0) {
				for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
					/* Bird production */
					raw = biolVERTinfo[bprod_id][sp][chrt][b];
					stockinfo[sprod_id][sp][z][attrib_id] += raw * samplearea[bb] * ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

					/* Bird consumption */
					raw = biolVERTinfo[beat_id][sp][chrt][b];
					stockinfo[seat_id][sp][z][attrib_id] += raw * samplearea[bb];
				}
			}
		}
	}

	/* Scaling size structure per zone so it sums to one */
	for (z = 0; z < bm->nfzones; z++) {
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
				indx = sp;
				for (i = 0; i < bm->K_num_size; i++) {
					for (j = 1; j < 4; j++) {
						totnums[j][indx][z] += sizebins[j][indx][z][i][0][attrib_id];
					}
				}
			}
		}
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
				indx = sp;
				for (i = 0; i < bm->K_num_size; i++) {
					/* Size distribution */
					individVERTinfo[istocknums_id][i][sp][z][attrib_id] = sizebins[sizestocknums_id][indx][z][i][0][attrib_id]
							/ (totnums[totstocknums_id][indx][z] + TINY);

					/* Average weight of individual in that size bin */
					individVERTinfo[iweight_id][i][sp][z][attrib_id] = sizebins[sizeweight_id][indx][z][i][0][attrib_id] / (totnums[totstocknums_id][indx][z]
							+ totnums[totcatchnums_id][indx][z] + totnums[totdiscardnums_id][indx][z] + TINY);

					/* Biomass */
					individVERTinfo[ibiomass_id][i][sp][z][attrib_id] = stockinfo[sstocknums_id][indx][z][attrib_id]
							* individVERTinfo[istocknums_id][i][sp][z][attrib_id] * individVERTinfo[iweight_id][i][sp][z][attrib_id];

					/* Stock biomass */
					stockinfo[sbiomass_id][sp][z][attrib_id] += individVERTinfo[ibiomass_id][i][sp][z][attrib_id];

					/* Size distribution of catch */
					individVERTinfo[icatchnums_id][i][sp][z][attrib_id] = sizebins[sizecatchnums_id][indx][z][i][0][attrib_id]
							/ (totnums[totcatchnums_id][indx][z] + TINY);

					/* Size distribution of discards */
					individVERTinfo[idiscards_id][i][sp][z][attrib_id] = sizebins[sizediscardnums_id][indx][z][i][0][attrib_id]
							/ (totnums[totdiscardnums_id][indx][z] + TINY);

					/* Age-length keys */
					sum = 0.0;
					for (j = 0; j < bm->maxage; j++) {
						agelengthkey[i][j][sp][z][attrib_id] = agebins[sp][z][j][i][attrib_id];
						/* Normalise so each length bin adds up to one across the ages */
						sum += agelengthkey[i][j][sp][z][attrib_id];
					}
					for (j = 0; j < bm->maxage; j++)
						agelengthkey[i][j][sp][z][attrib_id] /= (sum + TINY);
				}
			}
		}
	}

	return;

}

void FisheriesAttributes(MSEBoxModel *bm, FILE *ofp)
/* Sums over the sample timestep so you have total fisheries catch (etc) for the period
 as the collected records */
{
	int b = 0, i = 0, k = 0, z = 0, chrt = 0, j = 0, bb = 0, nraw = 0, indx = 0, nf = 0, ij = 0, sp_id = 0, fishery_id = 0, done_already = 0, sp = 0, ltc = 0;
	FPTYPE raw = 0, wgt = 0, lngth = 0, correct_size = 0;
	int cmaxsize = bm->K_num_size - 1;

	if (verbose) {
		fprintf(stderr, "Fisheries attributes\n");
		fprintf(ofp, "Fisheries attributes\n");
	}

	/* Reset the totals to zero */
	if (!bm->annual_sample) {
		for (b = 0; b < bm->nbox; b++) {
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isImpacted == TRUE) {
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						for (k = 0; k < 3; k++)
							fishery[k][nf][i][b][attrib_id] = 0.0;
					}
				}
			}
		}

		/* Get totals since last raw period (e.g. sum over the year)
		 */
		for (b = 0; b < bm->nbox; b++) {
			if (bm->boxes[b].type != BOUNDARY) {
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isFished == TRUE) {
						for (nf = 0; nf < bm->K_num_fisheries; nf++) {
							/* Assign values */
							for (ij = 0; ij < bm->boxes[b].nz; ij++)
								fishery[fcatch_id][nf][k][b][attrib_id] += bm->CumCatch[k][nf][b][ij];
							fishery[feffort_id][nf][k][b][attrib_id] += bm->CumEffort[nf][b];
							fishery[fdiscards_id][nf][k][b][attrib_id] += bm->CumDiscards[k][nf][b];
						}
					}
				}

				for (k = 0; k < bm->K_num_impacted_sp; k++) {

					/* Check whether already done in loop above, if they have skip to next k */
					done_already = 0;
					switch (k) {
					case FPL_id:
					case FPO_id:
					case FPS_id:
					case FVD_id:
					case FVV_id:
					case FVS_id:
					case FVB_id:
					case FVT_id:
					case FVO_id:
					case FMM_id:
					case FMN_id:
					case FBP_id:
					case FDD_id:
					case FDE_id:
					case FDS_id:
					case FDB_id:
					case FDC_id:
					case FDO_id:
					case FDF_id:
					case FDM_id:
					case FDP_id:
					case SHB_id:
					case SHD_id:
					case SHC_id:
					case SHP_id:
					case SHR_id:
					case SSK_id:
					case PIN_id:
					case WHB_id:
					case WHT_id:
						done_already = 1;
						break;
					case SB_id:
					case SP_id:
					case REP_id:
					case WDG_id:
					case WHS_id:
						done_already = 0;
						break;
					case CEPguild_id:
					case BFSguild_id:
					case BFFguild_id:
					case BFDguild_id:
					case BGguild_id:
					case PWNguild_id:
					case BMDguild_id:
					case BMLguild_id:
					case BMSguild_id:
					case ZLguild_id:
						done_already = 1;
						break;
					case BCguild_id:
					case MAguild_id:
					case ZGguild_id:
					case BDguild_id:
					case SGguild_id:
					case MBguild_id:
						done_already = 0;
						break;
					default:
						quit("No such species_id (%d) defined - how did it get here in the attribute calculation?\n", k);
						break;
					}

					if (done_already)
						continue;

					/* Collect data for discard groups */
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						/* Asign values */
						fishery[feffort_id][nf][k][b][attrib_id] += bm->CumEffort[nf][b];
						fishery[fdiscards_id][nf][k][b][attrib_id] += bm->CumDiscards[k][nf][b];
					}
				}
			}
		}

		/* Aggregate by zone */
		for (b = 0; b < bm->nbox; b++) {
			if (bm->boxes[b].type != BOUNDARY) {
				z = bm->boxes[b].zone - 1;
				/* Aggregate by zone */
				/* Invertebrates - replace with invstockinfo */
				for (k = 0; k < bm->K_num_invfished; k++) {
					sp_id = CEPguild_id + k;
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						invstockinfo[fcatch_id][k][z][attrib_id] += fishery[fcatch_id][nf][sp_id][b][attrib_id];
						invstockinfo[feffort_id][k][z][attrib_id] += fishery[feffort_id][nf][sp_id][b][attrib_id];
						invstockinfo[fdiscards_id][k][z][attrib_id] += fishery[fdiscards_id][nf][sp_id][b][attrib_id];
					}
				}
				/* Vertebrates */
				for (k = 0; k < bm->K_num_vert_sp; k++) {
					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
						stockinfo[stotcatch_id][k][z][attrib_id] += fishery[fcatch_id][nf][k][b][attrib_id];
						stockinfo[stoteffort_id][k][z][attrib_id] += fishery[feffort_id][nf][k][b][attrib_id];
						stockinfo[sdiscards_id][k][z][attrib_id] += fishery[fdiscards_id][nf][k][b][attrib_id];
					}
				}
			}
		}
	}

	/* Size based data */
	if (verbose)
		fprintf(stderr, "Fisheries sizes\n");

	/* Initialise the bins */
	if (!bm->annual_sample) {
		for (i = 0; i < bm->K_num_size; i++) {
			for (b = 0; b < bm->nfzones; b++) {
				for (k = 0; k < bm->K_num_vert_sp; k++) {
					for (j = 0; j < 5; j++) {
						sizebins[j][k][b][i][1][attrib_id] = 0.0;
					}
				}
			}
		}
	}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[sp].speciesParams[isbird_id] < 1)
					&& (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)) {
				indx = sp;
				fishery_id = (int) (FunctGroupArray[sp].speciesParams[primary_fishery_id]);
				for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
					wgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
					lngth = GetLength(wgt, indx);
					raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
					nraw = (int) (ceil(raw));
					SortLengthWeight(1, 1, sizecatchnums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);

					raw = biolVERTinfo[bdiscards_id][sp][chrt][b] / (wgt + TINY);
					nraw = (int) (ceil(raw));
					SortLengthWeight(1, 1, sizediscardnums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);
				}
			}
		}
	}

	/* Scaling size structure per zone so it sums to one - only do this annually (i.e. when sampling complete) */
	if (bm->annual_sample == numsteps) {
		for (z = 0; z < bm->nfzones; z++) {
			for (i = 0; i < bm->K_num_size; i++) {
				for (b = 0; b < bm->K_num_tot_sp; b++) {
					if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[b].speciesParams[isbird_id] < 1)
							&& (FunctGroupArray[b].speciesParams[ismammal_id] < 1)) {
						for (j = 2; j < 4; j++) {
							totnums[j][b][z] += sizebins[j][b][z][i][1][attrib_id];
						}
					}
				}
			}
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[isbird_id] < 1) {
					for (i = 0; i < bm->K_num_size; i++) {
						if (FunctGroupArray[sp].speciesParams[ismammal_id] < 1) {
							/* Store fish info */
							/* In case never get a fisheries independent estimate for this use caught and
							 discarded fish to give an average weight of individual in that size bin,
							 this value will be replaced by a fisheries independent one if it is collected */

							individVERTinfo[iweight_id][i][sp][z][attrib_id] = sizebins[sizeweight_id][sp][z][i][1][attrib_id]
									/ (sizebins[sizecatchnums_id][sp][z][i][1][attrib_id] + sizebins[sizediscardnums_id][sp][z][i][1][attrib_id] + TINY);

							/* Size distribution of catch */
							individVERTinfo[icatchnums_id][i][sp][z][attrib_id] = sizebins[sizecatchnums_id][sp][z][i][1][attrib_id]
									/ (totnums[totcatchnums_id][sp][z] + TINY);

							/* Size distribution of discards */
							individVERTinfo[idiscards_id][i][sp][z][attrib_id] = sizebins[sizediscardnums_id][sp][z][i][1][attrib_id]
									/ (totnums[totdiscardnums_id][sp][z] + TINY);
						} else {
							/* Store mammal mammal info */
							/* Total number of mammals caught */
							stockinfo[scatchnums_id][sp][z][attrib_id] += stockinfo[stotcatch_id][sp][z][attrib_id]
									* individVERTinfo[icatchnums_id][i][sp][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);

							/* Total number of mammals in discards */
							stockinfo[sdiscardnums_id][sp][z][attrib_id] += stockinfo[sdiscards_id][sp][z][attrib_id]
									* individVERTinfo[idiscards_id][i][sp][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);
						}
					}
				} else {
					for (i = 0; i < 3; i++) {
						/* Total number of seabirds caught */
						stockinfo[scatchnums_id][sp][z][attrib_id] += stockinfo[stotcatch_id][sp][z][attrib_id]
								* individVERTinfo[icatchnums_id][i][sp][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);

						/* Total number of seabirds in discards */
						stockinfo[sdiscardnums_id][sp][z][attrib_id] += stockinfo[sdiscards_id][sp][z][attrib_id]
								* individVERTinfo[idiscards_id][i][sp][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);
					}
				}
			}
		}

		/* Correct vertebrate estimates for number of samples in the year */
		correct_size = numsteps + 1.0;
		for (z = 0; z < bm->nfzones; z++) {
			for (sp = 0; sp < bm->K_num_invfished; sp++) {
				for (j = 0; j < (fdiscards_id + 1); j++) {
					invstockinfo[j][sp][z][attrib_id] /= correct_size;
				}
			}
		}
	}

	return;

}

void FishAttributes(MSEBoxModel *bm, FILE *ofp)
/* Fisheries independent sampling and also estimates of biomass etc based on catch */
{
	int chrt = 0, z = 0, b = 0, bb = 0, i = 0, j = 0, k = 0, indx = 0, nraw = 0, naa = 0, sp = 0, ltc = 0, nsubages = 0, cage = 0, ninsubage = 0, matage = 0,
			fishery_id = 0;
	FPTYPE lngth = 0, bioms = 0, raw = 0, wgt = 0, sum = 0, step1 = 0, eaten = 0, min = 0, raw1 = 0, raw2 = 0, contrib1 = 0, contrib2 = 0, vol = 0,
			correct_size = 0;

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	if (verbose)
		fprintf(stderr, "Fish attributes\n");

	/* Initialise the bins */
	if (!bm->annual_sample) {
		for (i = 0; i < bm->K_num_size; i++)
			for (b = 0; b < bm->nfzones; b++)
				for (k = 0; k < bm->K_num_tot_sp; k++)
					if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[k].speciesParams[isbird_id] < 1)
							&& (FunctGroupArray[k].speciesParams[ismammal_id] < 1)) {
						for (j = 0; j < 5; j++)
							sizebins[j][k][b][i][0][attrib_id] = 0.0;
					}

		for (k = 0; k < bm->K_num_tot_sp; k++)
			if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[k].speciesParams[isbird_id] < 1) && (FunctGroupArray[k].speciesParams[ismammal_id]
					< 1)) {
				for (b = 0; b < bm->nfzones; b++)
					for (j = 0; j < bm->maxage; j++)
						for (i = 0; i < bm->K_num_size; i++)
							agebins[k][b][j][i][attrib_id] = 0.0;
			}

		for (j = 0; j < bm->nfzones; j++)
			for (b = 0; b < bm->K_num_tot_sp; b++)
				if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[b].speciesParams[isbird_id] < 1)
						&& (FunctGroupArray[b].speciesParams[ismammal_id] < 1)) {
					biom[b][j][attrib_id] = 0.0;
				}

		for (i = 0; i < bm->K_num_tot_sp; i++)
			if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[i].speciesParams[isbird_id] < 1) && (FunctGroupArray[i].speciesParams[ismammal_id]
					< 1)) {
				for (z = 0; z < bm->nfzones; z++)
					for (j = 0; j < bm->K_num_size; j++)
						nsq[i][z][j][attrib_id] = 0;
			}
	}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		vol = phys[vol_id][b];

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[sp].speciesParams[isbird_id] < 1)
					&& (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)) {
				indx = sp;
				fishery_id = (int) (FunctGroupArray[sp].speciesParams[primary_fishery_id]);
				for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
					wgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
					lngth = GetLength(wgt, indx);
					raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
					bioms = raw * wgt;
					biom[indx][z][attrib_id] += bioms;
					nraw = (int) (floor(raw));
					SortLengthWeight(0, 1, sizestocknums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);
					nsubages = (int) (ceil(FunctGroupArray[sp].speciesParams[AgeClassSize_id] + 0.5));
					for (naa = 0; naa < nsubages; naa++) {
						/* Assume animal uniformly distributed in age class - may not be right! */
						cage = (int) (floor((chrt + drandom(0.0, 1.0)) * FunctGroupArray[sp].speciesParams[AgeClassSize_id] + 0.5));
						ninsubage = nraw / nsubages;
						LengthAgeKey(z, indx, cmaxsize, lngth, cage, cmaxage, ninsubage, attrib_id);
					}
					/* Get estimate of catchability */
					SortLengthWeight(0, 2, sizeselectnums_id, z, indx, fishery_id, lngth, nraw, wgt, cmaxsize, attrib_id, &ltc, ofp);

					if (bm->sample_now) {
						/* Production */
						raw = biolVERTinfo[bprod_id][sp][chrt][b];
						stockinfo[sprod_id][indx][z][attrib_id] += raw * samplearea[bb]

						* ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

						/* Consumption */
						raw = biolVERTinfo[beat_id][sp][chrt][b];
						stockinfo[seat_id][indx][z][attrib_id] += raw * samplearea[bb];
					}
				}
			}
		}
	}

	/* Scaling size structure per zone so it sums to one - only do this annually (i.e. once all sampling complete) */
	if (bm->annual_sample == numsteps) {
		for (z = 0; z < bm->nfzones; z++) {
			for (i = 0; i < bm->K_num_size; i++) {
				totnums[totstocknums_id][sp][z] = 0.0;
				for (b = 0; b < bm->K_num_tot_sp; b++) {
					if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[b].speciesParams[isbird_id] < 1)
							&& (FunctGroupArray[b].speciesParams[ismammal_id] < 1)) {
						totnums[totstocknums_id][b][z] += sizebins[sizestocknums_id][b][z][i][0][attrib_id];
					}
				}
			}

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE && (FunctGroupArray[sp].speciesParams[isbird_id] < 1)
						&& (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)) {
					totnums[totstocknums_id][sp][z] = 0.0;

					/* Stock biomass */
					stockinfo[sbiomass_id][sp][z][attrib_id] = biom[sp][z][attrib_id] / 2.0;

					for (i = 0; i < bm->K_num_size; i++) {
						/* Catchability */
						individVERTinfo[iq_id][i][sp][z][attrib_id] = sizebins[sizeselectnums_id][sp][z][i][0][attrib_id] / (nsq[sp][z][i][attrib_id] + TINY);

						/* Size distribution of stock */
						individVERTinfo[istocknums_id][i][sp][z][attrib_id] = sizebins[sizestocknums_id][sp][z][i][0][attrib_id]
								/ (totnums[totstocknums_id][sp][z] + TINY);

						/* Average weight of individual in that size bin */
						step1 = sizebins[sizeweight_id][sp][z][i][0][attrib_id] / (sizebins[sizestocknums_id][sp][z][i][0][attrib_id] + TINY);
						if (step1 > 0)
							individVERTinfo[iweight_id][i][sp][z][attrib_id] = step1;

						/* Numbers in the catch */
						stockinfo[scatchnums_id][sp][z][attrib_id] += stockinfo[stotcatch_id][sp][z][attrib_id]
								* individVERTinfo[icatchnums_id][sp][i][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);

						/* Numbers in the discards */
						stockinfo[sdiscardnums_id][sp][z][attrib_id] += stockinfo[sdiscards_id][sp][z][attrib_id]
								* individVERTinfo[idiscards_id][i][sp][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);

						/* Age-length keys */
						sum = 0.0;
						for (j = 0; j < bm->maxage; j++) {
							agelengthkey[i][j][sp][z][attrib_id] = agebins[sp][z][j][i][attrib_id];
							/* Normalise so each length bin adds up to one across the ages */
							sum += agelengthkey[i][j][sp][z][attrib_id];
						}
						for (j = 0; j < bm->maxage; j++)
							agelengthkey[i][j][sp][z][attrib_id] /= (sum + TINY);

						/* Total numbers */
						totnums[totstocknums_id][sp][z] += individVERTinfo[istocknums_id][i][sp][z][attrib_id];
					}

					/* Rescale size distribution so it sums to one */
					for (i = 0; i < bm->K_num_size; i++) {
						individVERTinfo[istocknums_id][i][sp][z][attrib_id] = individVERTinfo[istocknums_id][i][sp][z][attrib_id]
								/ (totnums[totstocknums_id][sp][z] + TINY);

						/* Do stuff that was dependent on rescaled size distribution */
						/* Biomass per size bin - corrected for selectivity */
						individVERTinfo[ibiomass_id][i][sp][z][attrib_id] = stockinfo[sbiomass_id][sp][z][attrib_id]
								* individVERTinfo[iweight_id][i][sp][z][attrib_id];

						/* Numbers in the stock */
						stockinfo[sstocknums_id][sp][z][attrib_id] += stockinfo[sbiomass_id][sp][z][attrib_id]
								* individVERTinfo[istocknums_id][i][sp][z][attrib_id] / (individVERTinfo[iweight_id][i][sp][z][attrib_id] + TINY);
					}
				}
			}
		}

		/* Calculate minimum consumption and population make-up for vertebbrates */
		for (z = 0; z < bm->nfzones; z++) {
			min = MAXDOUBLE;

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE && FunctGroupArray[sp].speciesParams[isbird_id] < 1) {

					/* Initialise */
					raw1 = 0.0;
					raw2 = 0.0;

					/* Get data */
					/* Note: Using year classes so use agemat * age classsize */
					matage = (int) (FunctGroupArray[sp].speciesParams[age_mat_id] * FunctGroupArray[sp].speciesParams[AgeClassSize_id]);
					if (matage > bm->maxage)
						matage = bm->maxage;
					for (chrt = 0; chrt < matage; chrt++) {
						for (i = 0; i < bm->K_num_size; i++) {
							contrib1 = individVERTinfo[istocknums_id][i][sp][z][attrib_id] * agelengthkey[i][chrt][sp][z][attrib_id];
							raw1 += contrib1;
							contrib2 = individVERTinfo[icatchnums_id][i][sp][z][attrib_id] * agelengthkey[i][chrt][sp][z][attrib_id];
							raw2 += contrib2;
						}
					}
					/* Percentage of the stock that are juveniles */
					pop_fraction[0][sp][z] = max(0, raw1);
					/* Percentage of the catch that are juveniles */
					pop_fraction[1][sp][z] = max(0, raw2);
					/* Minimum consumption - test juveniles then adult population components */
					eaten = stockinfo[seat_id][sp][z][attrib_id] * raw1;
					if ((eaten > 0.0) && (eaten < min))
						min = eaten;
					raw = 1.0 - pop_fraction[0][sp][z];
					eaten = stockinfo[seat_id][sp][z][attrib_id] * raw;
					if ((eaten > 0.0) && (eaten < min))
						min = eaten;
				} else {
					/* Birds */
					if ((stockinfo[seat_id][sp][z][attrib_id] > 0.0) && (stockinfo[seat_id][sp][z][attrib_id] < min))
						min = stockinfo[seat_id][sp][z][attrib_id];
				}
			}
			/* Store result for the zone */
			if (min < mineat[z][attrib_id])
				mineat[z][attrib_id] = min;
		}

		/* Correct vertebrate estimates for number of samples in the year */
		correct_size = numsteps + 1.0;
		for (z = 0; z < bm->nfzones; z++) {
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					for (j = 0; j < (sdiscards_id + 1); j++) { // As sizemat and scondn calculated as indicators
						stockinfo[j][sp][z][attrib_id] /= correct_size;
					}
				}
			}
			for (sp = 0; sp < bm->K_num_charis; sp++) {
				oldbaby[sp][z][attrib_id] /= correct_size;
			}
		}
	}
	return;
}

/**
 * \brief Add the values in the dietArray to the targetArray.
 */
static void Add_Diet_Info(MSEBoxModel *bm, FPTYPE ****targetArray, FPTYPE ****dietArray) {
	int prey, preyStage, pred, predStage;

	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				if (FunctGroupArray[prey].isAssessed == TRUE) {
					for (predStage = 0; predStage < K_num_invageclass; predStage++)
						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
							targetArray[pred][predStage][prey][preyStage] += targetArray[pred][predStage][prey][preyStage];
				}
			}
		}
	}
}
/**
 *  \brief Calculate the overall diet composition matrix.
 */
void Calculate_Overall_Diet_Composition(MSEBoxModel *bm) {

	int pred, predStage, prey, preyStage;
	/* Overall diet composition */
	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
				if (FunctGroupArray[prey].isAssessed == TRUE) {
					for (predStage = 0; predStage < K_num_invageclass; predStage++)
						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
							tottruediet[pred][predStage][prey][preyStage] += offtruediet[pred][predStage][prey][preyStage] * bm->offshorearea
									+ intruediet[pred][predStage][prey][preyStage] * bm->inshorearea;
				}
			}
		}
	}
}
/* This routine calculates the diet matrices */
void RealStomachs(MSEBoxModel *bm, FILE *ofp) {
	int bb, b, pred, j, z;
	int predStage, prey, preyStage;
	FPTYPE d = 0, sumin = 0, sumoff = 0, sumtot = 0;

	if (verbose)
		fprintf(stderr, "Calculating true diet matrix\n");

	/* Intialise diets */
	Init4DArrayDouble(intruediet, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);
	Init4DArrayDouble(offtruediet, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);
	Init4DArrayDouble(tottruediet, bm->K_num_tot_sp, 2, bm->K_num_tot_sp, 2, 0.0);

	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++)
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			intruediet[pred][j] = 0.0;
	//			offtruediet[pred][j] = 0.0;
	//			tottruediet[pred][j] = 0.0;
	//		}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		d = phys[wc_depth_id][b];
		z = bm->boxes[b].zone - 1;

		SetupAvailfood(bm, b, ofp);

		if (d < bm->cdz) {
			/* Inshore diets */
			Add_Diet_Info(bm, intruediet, availfood);

			//			for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
			//				/* Enter data into diet matrix */
			//				for (j = 0; j < bm->K_num_tot_assess; j++)
			//					intruediet[pred][j] += availfood[pred][j];
			//			}
		} else {
			/* Offshore diets */
			Add_Diet_Info(bm, offtruediet, availfood);
			//			for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
			//				/* Enter data into diet matrix */
			//				for (j = 0; j < bm->K_num_tot_assess; j++)
			//					offtruediet[pred][j] += availfood[pred][j];
			//			}
		}
	}

	/* Overall diet composition */
	Calculate_Overall_Diet_Composition(bm);

	//	for (pred = 0; pred < bm->K_num_tot_sp; pred++) {
	//		if (FunctGroupArray[pred].isAssessed == TRUE && FunctGroupArray[pred].isConsumer == TRUE) {
	//			for (prey = 0; prey < bm->K_num_tot_sp; prey++) {
	//				if (FunctGroupArray[prey].isAssessed == TRUE) {
	//					for (predStage = 0; predStage < K_num_invageclass; predStage++)
	//						for (preyStage = 0; preyStage < K_num_invageclass; preyStage++)
	//							tottruediet[pred][predStage][prey][preyStage] += offtruediet[pred][predStage][prey][preyStage] * bm->offshorearea
	//							+ intruediet[pred][predStage][prey][preyStage] * bm->inshorearea;
	//				}
	//			}
	//		}
	//	}
	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		for (j = 0; j < bm->K_num_tot_assess; j++)
	//			tottruediet[pred][j] += offtruediet[pred][j] * bm->offshorearea + intruediet[pred][j] * bm->inshorearea;
	//	}

	/* Normalise diet composition */
	Normalise_AvailFood(bm, intruediet);
	Normalise_AvailFood(bm, offtruediet);
	Normalise_AvailFood(bm, tottruediet);

	//	for (pred = 0; pred < bm->K_num_tot_assess; pred++) {
	//		sumin = 0.0;
	//		sumoff = 0.0;
	//		sumtot = 0.0;
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			sumin += intruediet[pred][j];
	//			sumoff += offtruediet[pred][j];
	//			sumtot += tottruediet[pred][j];
	//		}
	//		for (j = 0; j < bm->K_num_tot_assess; j++) {
	//			intruediet[pred][j] /= (sumin + TINY);
	//			offtruediet[pred][j] /= (sumoff + TINY);
	//			tottruediet[pred][j] /= (sumtot + TINY);
	//			intruediet[pred][j] *= CON[pred];
	//			offtruediet[pred][j] *= CON[pred];
	//			tottruediet[pred][j] *= CON[pred];
	//		}
	//	}

	CalculateTrophicLevels(bm, trueTL, intruediet, offtruediet, tottruediet, ofp);

	return;

}

void TrueValues(MSEBoxModel *bm, FILE *ofp)
/* This calculates true values of some indices based
 on real values not samples*/
{
	int z = 0;
	int id = attrib_id;

	if (verbose)
		fprintf(stderr, "Calculating true indices\n");

	/* Initialise globals and bm->nfzones entries for index arrays */
	InitGlobalsAndArrays(bm);

	/* Calculate Indices */
	for (z = 0; z < bm->nfzones + 1; z++) {
		CalcNetworkInfo(bm, z, attrib_id);
		CalcSOI(bm, z, id, ofp);

		/* If this is the overall model area case then finish here */
		if (z == bm->nfzones)
			break;

		CalcSizeMatureAndCondn(bm, z, attrib_id, ofp);
		CalcSizeSpectra(bm, z, attrib_id);
		CalcCV(bm, z);
	}

	CalcDiv(bm, ofp);

	/* Calculate Diet based Indices */
	CalcAvgtl(bm, trueTL, attrib_id, ofp);
	CalcTrophicSpectra(bm, trueTL, attrib_id);

	return;
}

void TrueDietIndices(MSEBoxModel *bm)
/* This calculates the diet based indices being trialled
 */
{
	if (verbose)
		fprintf(stderr, "Calculating true omnivory\n");

	/* Calculate Indices */
	CalcOI(bm, trueTL, intruediet, offtruediet, tottruediet);

	return;

}
/* This writes out all the attribute output
 */
void WriteAttributes(MSEBoxModel *bm, int ij) {
	if (verbose)
		fprintf(stderr, "Writing attribute output\n");

	/* Initialise files if necessary */
	if (!bm->atAssessModule->stnumsfp)
		bm->atAssessModule->stnumsfp = initStNumsFile(bm);
	if (!bm->atAssessModule->stepfp)
		bm->atAssessModule->stepfp = initStEPFile(bm);
	if (!bm->atAssessModule->stszfp)
		bm->atAssessModule->stszfp = initStSzFile(bm);
	if (!bm->atAssessModule->stffp)
		bm->atAssessModule->stffp = initStFFile(bm);
	if (!bm->atAssessModule->ifp)
		bm->atAssessModule->ifp = initIFile(bm);
	//if( !afp )
	//	afp = initAFile(bm);
	if (!bm->atAssessModule->phfp)
		bm->atAssessModule->phfp = initPhFile(bm);
	if (!bm->atAssessModule->bfp)
		bm->atAssessModule->bfp = initBFile(bm);
	if (!bm->atAssessModule->cfp)
		bm->atAssessModule->cfp = initCFile(bm);
	if (!bm->atAssessModule->pfp)
		bm->atAssessModule->pfp = initPFile(bm);
	if (!bm->atAssessModule->efp)
		bm->atAssessModule->efp = initEFile(bm);
	if (!bm->atAssessModule->bbfp)
		bm->atAssessModule->bbfp = initBbFile(bm);
	if (!bm->atAssessModule->bafp)
		bm->atAssessModule->bafp = initBaFile(bm);
	if (!bm->atAssessModule->dfp)
		bm->atAssessModule->dfp = initDFile(bm);
	if (!bm->atAssessModule->atlfp)
		bm->atAssessModule->atlfp = initAtlFile(bm);
	if (!bm->atAssessModule->tlsfp)
		bm->atAssessModule->tlsfp = initTLSFile(bm);
	//if( !rtfp )				Currently not calculating residence time
	//	rtfp = initRtFile(bm);
	if (!bm->atAssessModule->TL2fp)
		bm->atAssessModule->TL2fp = initTFile(bm);
	if (!bm->atAssessModule->sofp)
		bm->atAssessModule->sofp = initSoFile(bm);
	if (!bm->atAssessModule->popfp)
		bm->atAssessModule->popfp = initPopFile(bm);
	if (!bm->atAssessModule->netfp)
		bm->atAssessModule->netfp = initNetFile(bm);

	/* Write files */
	writeStockNums(bm->atAssessModule->stnumsfp, bm, ij, attrib_id);
	writeStockEP(bm->atAssessModule->stepfp, bm, ij, attrib_id);
	writeStockSize(bm->atAssessModule->stszfp, bm, ij, attrib_id);
	writeStockF(bm->atAssessModule->stffp, bm, ij, attrib_id);
	writeIndivids(bm->atAssessModule->ifp, bm, ij, attrib_id);
	writePhyss(bm->atAssessModule->phfp, bm, ij, attrib_id);
	writeBioms(bm->atAssessModule->bfp, bm, ij, attrib_id);
	writeCatchs(bm->atAssessModule->cfp, bm, ij, attrib_id);
	writeProds(bm->atAssessModule->pfp, bm, ij, attrib_id);
	writeEats(bm->atAssessModule->efp, bm, ij, attrib_id);
	writeBinbioms(bm->atAssessModule->bbfp, bm, ij);
	writeBinabunds(bm->atAssessModule->bafp, bm, ij);
	writeDivs(bm->atAssessModule->dfp, bm, ij);
	writeAvgtls(bm->atAssessModule->atlfp, bm, ij);
	writeTrophSpec(bm->atAssessModule->tlsfp, bm, ij);
	writeTLs(bm->atAssessModule->TL2fp, bm, ij, trueTL);
	writeSois(bm->atAssessModule->sofp, bm, ij);
	writePopFracts(bm->atAssessModule->popfp, bm, ij);
	writeNetwkInfos(bm->atAssessModule->netfp, bm, ij);

	return;
}

void WriteTrueDietOut(MSEBoxModel *bm, int ij)
/* This writes out all the attribute output
 */
{
	//	static FILE *indfp = NULL;
	//	static FILE *offdfp = NULL;
	//	static FILE *oofp = NULL;

	if (verbose)
		fprintf(stderr, "Writing attribute diet output\n");

	/* Initialise files if necessary */
	if (!bm->atAssessModule->indfp)
		bm->atAssessModule->indfp = initinDFile(bm);
	if (!bm->atAssessModule->offdfp)
		bm->atAssessModule->offdfp = initoffDFile(bm);
	if (!bm->atAssessModule->oofp)
		bm->atAssessModule->oofp = initOFile(bm);

	/* Write files */
	writeinDiets(bm->atAssessModule->indfp, bm, ij, intruediet);
	writeoffDiets(bm->atAssessModule->offdfp, bm, ij, offtruediet);
	writeOis(bm->atAssessModule->oofp, bm, ij);

	return;
}

/******************* Files ***********************/
FILE * initStNumsFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stocknumattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStNumsFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Biom ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_NumStock ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_NumCatch ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Discards ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initStEPFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stockprodattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStEPFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Prod ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Eat ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initStSzFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stocksizeattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStSzFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Sizemat ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Condn ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initStFFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stockcatchattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStFFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Catch ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Discards ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Effort ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_CPUE ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE *
initIFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "individattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initIFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Species Bin Weight NumStock NumCatch Biom Discards q #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initAFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "ageattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initAFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Species Age Bin0 Bin1 Bin2 Bin3 Bin4 Bin5 Bin6 Bin7 Bin8 Bin9 Bin10 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initBFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "biomattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initBFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = PLinv_id; i < DRsedinv_id; i++) {
		fprintf(fid, "%s ", spInvName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initCFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i, sp;
	FILE *fid;
	char *fname = "catchattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initCFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "Catch%s ", spNetName[sp]);
	}
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "Eff%s ", spNetName[sp]);
	}
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "Dis%s ", spNetName[sp]);
	}
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "CPUE%s ", spNetName[sp]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initPFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "prodattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = PLinv_id; i < DLinv_id; i++) {
		fprintf(fid, "%sp ", spInvName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initEFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "eatattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initEFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = ZSinv_id; i < MAinv_id; i++) {
		fprintf(fid, "%se ", spInvName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initinDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "indietattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initinDFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");
	for (i = PLpred_id; i < DCsedpred_id + 1; i++) {
		fprintf(fid, "%s ", spNetName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initoffDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "offdietattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initoffDFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");
	for (i = PLpred_id; i < DCsedpred_id + 1; i++) {
		fprintf(fid, "%s ", spNetName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initTFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "TLattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initTFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");
	for (i = PLpred_id; i < DCsedpred_id + 1; i++) {
		fprintf(fid, "%s ", spNetName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initBbFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "biombinattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initBbFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid,
			"#Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 s0 s1 s2 s3 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initBaFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "abundbinattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initBaFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid,
			"#Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "divattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initDFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone GroupDiv FnDiv #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initAtlFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "avgtlattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initAtlFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone avgtlcat avgtl avgtlcatstat avgtlstat avgtlcatvert avgtlcatvertstat avgtlvert avgtlvertstat #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initTLSFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "trophspecattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initTLSFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone StaticTL bin1 bin15 bin2 bin25 bin3 bin35 bin4 bin45 bin5 bin55 bin6 bin65 bin7 bin75 bin8 bin85 bin9 bin95 bin10 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initSoFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "soiattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initSoFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone soi #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initOFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "oiattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initTLFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");
	for (i = PLinv_id; i < DLpred_id; i++) {
		fprintf(fid, "%s ", spNetName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initRtFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "restimeattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initRtFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Resid_Time #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initPhFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "physattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPhFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Salt LightWc LightSed O2 DON DIN Chla nitrif denitrif #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initPopFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "popfractattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPopFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_stock ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initNetFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "netwkattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initNetFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone totcons totprod totbiom totex totresp totpp totim #\n");

	/* Return file pointer */
	return (fid);
}

