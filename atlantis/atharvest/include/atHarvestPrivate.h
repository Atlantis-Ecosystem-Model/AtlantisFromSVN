/**
 * \ingroup atHarvestLib
 * \file atHarvestPrivate.h
 *
 *  Created on: 01/02/2010
 *      Author: bec
 */

#ifndef ATHARVESTPRIVATE_H_
#define ATHARVESTPRIVATE_H_


/*
 * Variables that are public to the atHarvest library.
 **/

double **k_cover;
double k_pattern;
double k_patches;
double k_mismatch;

double ***selectivity;
double ***FFCDR;
double ***SELchange;
double ***Pchange;
double ****Qchange;
double ***SWEPTchange;
double ****mFCchange;

double ****DISCRDchange;
double **CatchSum;
double **OldCatchSum;
int *checkedBox;
double ***TotCumCatch;
int **BoxKeyMap;

int **FisherySpeciesCatchFlags; /* Array to hold a flag for each fishery/species combinations to indicate which species are fished by which fisheries */

int Q_max_num_changes, mFC_max_num_changes;

#endif /* ATHARVESTPRIVATE_H_ */
