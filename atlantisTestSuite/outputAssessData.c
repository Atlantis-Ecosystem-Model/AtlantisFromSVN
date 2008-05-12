#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atsample.h"
#include "regex.h"
#include "hash.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#include "Cunit/Basic.h"
#include "atlantisTest.h"


void checkAssessData(MSEBoxModel *bm)
{
	int recreateFiles = TRUE;
	FILE *fp;
	char fileName[] = "assessParams.txt";
	char originalFileName[] = "C:\\atlantisOutputFiles\\assessParams.txt";

	int nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));

	printf("output assess data \n");

	if(recreateFiles)
	{
		// Write out misc bm data.
		if ((fp = fopen(fileName, "w")) == NULL)
		{
			CU_FAIL( "Cannot open checkAssessData params output. \n");
			return;
		}

		//aprm = (double **)d_alloc2d(bm->K_num_fisheries,bm->K_num_vert_sp);
		output2DArray(fp, aprm,  bm->K_num_fisheries,bm->K_num_vert_sp, "aprm");

		//bm->rand = (double ***)d_alloc3d(numyears,nrand_id,bm->K_num_fished_sp);
		output3DArray(fp, bm->rand,  nyears, nrand_id, bm->K_num_fished_sp, "bm->rand");

		// Check that this file is the same as the orginal file.
		fclose(fp);

		CU_ASSERT(fileCompare(fileName, originalFileName) == 0);
	}
}
