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

void outputFunctionalGroupStruct(MSEBoxModel *bm)
{
	int index;
	FILE *fp;
	char fileName[] = "functionalGroups.txt";
	char originalFileName[] = "C:\\atlantisOutputFiles\\functionalGroups.txt";

	// Write out misc bm data.
	if ((fp = fopen(fileName, "w")) == NULL)
	{
		CU_FAIL( "Cannot open checkAssessData params output. \n");
		return;
	}

	for(index = 0; index < bm->K_num_tot_sp; index++)
	{
		fprintf(fp,
			"%s %d %d\n",
			FunctGroupArray[index].groupCode,
			FunctGroupArray[index].index,
			FunctGroupArray[index].isVertebrate);
	}
	// Check that this file is the same as the orginal file.
	fclose(fp);

}