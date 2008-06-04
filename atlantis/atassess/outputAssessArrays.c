/**************************************************************************//**
 * \file
 * \brief Output the assessment arrays to the given file pointer
 *
 *
 *****************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>

#include "atsample.h"
#include "regex.h"
#include "hash.h"
#include "regExUtil.h"
#include "atlantisutil.h"

void outputAssessData(MSEBoxModel *bm, FILE *fp)
{
	int nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));
	
	//aprm = (double **)d_alloc2d(bm->K_num_fisheries,bm->K_num_vert_sp);
	output2DArray(fp, aprm,  bm->K_num_fisheries,bm->K_num_vert_sp, "aprm");

	//bm->rand = (double ***)d_alloc3d(numyears,nrand_id,bm->K_num_fished_sp);
	output3DArray(fp, bm->rand,  nyears, nrand_id, bm->K_num_fished_sp, "bm->rand");
	
}
