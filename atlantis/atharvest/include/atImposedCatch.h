/*
 * atImposedCatch.h
 *
 *  Created on: 25/01/2010
 *      Author: bec
 */

#ifndef ATIMPOSEDCATCH_H_
#define ATIMPOSEDCATCH_H_

/**
 * Imposed catch and discard time series information.
 */
extern int tsCatchwarned;
extern int ntsCatch; /**< Number of catch time series (should match one per box at most,
 but keep this int as check) */
extern int tsCatchtype; /**< Whether to use interpolated or last valid entries from time-series */
extern int *tscatchid; /**< Array matching boxmodel species ids to catch time series entry ids */
extern FisheryTimeSeries *tsCatch; /**< List of catch time series (one per box) */

extern int ntsDiscard; /**< Number of discard time series (should match one per box at most,
 but keep this int as check) */
extern int tsDiscardtype; /**< Whether to use interpolated or last valid entries from time-series */
extern int *tsdiscardid; /**< Array matching boxmodel species ids to discard time series entry ids */
FisheryTimeSeries *tsDiscard; /**< List of discard time series (one per box) */

FPTYPE Get_Imposed_Catch(MSEBoxModel *bm, int guildcase, int chrt, int stage, int nf, int do_debug, FPTYPE vert_scale, FPTYPE Biom, int boxkey_id,
		FPTYPE *mpa_losses, FILE *llogfp);

int Load_Imposed_Catch(MSEBoxModel *bm, FILE *llogfp);
int Load_Imposed_Discards(MSEBoxModel *bm);

#endif /* ATIMPOSEDCATCH_H_ */
