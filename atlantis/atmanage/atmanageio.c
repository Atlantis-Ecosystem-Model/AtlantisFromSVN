/************************************************************************************
\ingroup atmanage
   File:	atmanageio.c
   Author:	Beth Fulton
   Created:	20/7/2006
   Purpose:	C file for fisheries management summary output
   Revisions: 20/7/2006 Created from the write routines once stored in atannualmanage.c file


	28/11/2008 Bec Gorton
	Moved the static files into the manageModule so that they can be freed at the
	end of the model run.

	02-11-2009 Bec Gorton
	 Removed references to the K_num_impacted_sp and K_num_fished_sp variables.

	 03-11-2009 Bec Gorton
	 Removed functions that were comments out that have been moved into the harvest or managementImplement
	 libs.
******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"


void writeAnnTAC(FILE *fid, MSEBoxModel *bm, FILE *llogfp);



/*******************************************************************************************
A routine to report the annual TACs set
*/
void Report_TACs(MSEBoxModel *bm, FILE *llogfp){

	if( verbose )
		fprintf(stderr,"Writing annual TACs as output (instead of puting it in a logfile)\n");

	/* Initialise files if necessary */
	if( !bm->atManageModule->anntacfp )
		bm->atManageModule->anntacfp = initAnnTACFile(bm);

	/* Write output */
	writeAnnTAC(bm->atManageModule->anntacfp,bm, llogfp);

	return;

}

void writeAnnTAC(FILE *fid, MSEBoxModel *bm, FILE *llogfp)
{
    int sp = 0, flag_sp = 0, nf = 0, flagrecfish = 0, in_quota = 0;
	FPTYPE totTAC = 0;

	if( verbose > 1)
		fprintf(stderr,"Write tac information\n");

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write TAC values */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){
			flag_sp = (int)(FunctGroupArray[sp].speciesParams[flag_id]);
			if(flag_sp){
				totTAC = 0;
				for(nf=0; nf<bm->K_num_fisheries; nf++){
					flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
					in_quota = bm->inQuota[nf][sp];
					if(!flagrecfish && in_quota){
						/* Don't include recfishing in quota allocation for now (as often not quota-ed)
						FIX - may have to change this if recfishing becomes quota allocated group
						*/
						/* Convert kg to tonnes */
						totTAC += bm->TACamt[sp][nf][now_id] / 1000.0;

						fprintf(llogfp,"%s TAC on %s is %e\n", bm->fisheryNAME[nf], bm->spNAME[sp], bm->TACamt[sp][nf][now_id] / 1000.0);

					}
				}
				if(totTAC < 0)
					totTAC = 0;
				fprintf(fid," %f", totTAC);		/* No conversion necessary as already in tonnes */
			}
		}
	}
	fprintf(fid,"\n");

	return;
}

