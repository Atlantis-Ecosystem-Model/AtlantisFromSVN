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

FPTYPE **k_cover;
FPTYPE k_pattern;
FPTYPE k_patches;
FPTYPE k_mismatch;

FPTYPE ***selectivity;
FPTYPE ***FFCDR;
FPTYPE ***SELchange;
FPTYPE ***Pchange;
FPTYPE ****Qchange;
FPTYPE ***SWEPTchange;
FPTYPE ****mFCchange;

FPTYPE ****DISCRDchange;
FPTYPE **CatchSum;
int *checkedBox;
FPTYPE **TotCumCatch;
int **BoxKeyMap;

int **FisherySpeciesCatchFlags; /* Array to hold a flag for each fishery/species combinations to indicate which species are fished by which fisheries */

int Q_max_num_changes, mFC_max_num_changes;

#endif /* ATHARVESTPRIVATE_H_ */
