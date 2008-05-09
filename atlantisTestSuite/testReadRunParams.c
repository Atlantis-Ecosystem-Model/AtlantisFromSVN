
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atbiology.h"
#include "hash.h"
#include "regex.h"
#include "regExUtil.h"

#include "atlantisutil.h"
#include "Cunit/Basic.h"
#include "atlantisTest.h"


/* The suite initialization function.
 * Opens the temporary file used by the tests.
 * Returns zero on success, non-zero otherwise.
 */
int init_suite1(void)
{
	bm = (MSEBoxModel *)malloc(sizeof(MSEBoxModel));

	strncpy(bm->runprmIfname,"ams71_run_2000_best.prm",BMSLEN);
	printf("%s\n", bm->runprmIfname);

    return 0;
}

/* The suite cleanup function.
 * Closes the temporary file used by the tests.
 * Returns zero on success, non-zero otherwise.
 */
int clean_suite1(void)
{
   return 0;
}

int fileCompare(char *file1, char*file2)
{
	FILE *fp1, *fp2;
	char ch1, ch2, same;
	unsigned long l;


	/* open first file */
	if((fp1 = fopen(file1, "rb"))==NULL) {
		printf("Cannot open first file %s.\n", file1);
		return(1);
	 }

	/* open second file */
	if((fp2 = fopen(file2, "rb"))==NULL) {
		printf("Cannot open second file %s.\n", file2);
		return(1);
	}

	l = 0;
	same = 1;
	/* compare the files */
	while(!feof(fp1)) {

		ch1 = fgetc(fp1);
		if(ferror(fp1)) {
			printf("Error reading first file.\n");
			return -1;
		}
		ch2 = fgetc(fp2);

		if(ferror(fp2)) {
			printf("Error reading second file.\n");
			return -1;
		}
		if(ch1 != ch2) {
			printf("Files differ at byte number %lu\n", l);
			printf("ch1 = '%c'\n", ch1);
			printf("ch2 = '%c'\n", ch2);
			fflush(stdout);
			same = 0;
			break;
		}
		l++;
	}
	if(same)
		printf("Files are the same.\n");

	if(fclose( fp1 ) == EOF) {
		printf("Error closing first file.\n");
		return -1;
	}

	if(fclose( fp2 ) == EOF) {
		printf("Error closing second file.\n");
		return -1;
	}

	// Now return -1 if the files are not the same.
	if(same != 1)
	{
		fflush(stdout);
		return -1;
	}

	return 0;
}


/* Simple test of fprintf().
 * Writes test data to the temporary file and checks
 * whether the expected number of bytes were written.
 */
int testSetupBoxModel(void)
{
	int recreateFiles = TRUE;
	char *argv[] = {
		"atlantis",
		"-i", "init_vmpa80.nc","0",
		"-o", "vmpaoutputLow.nc",
		"-r", "VMPA80_run_2000.prm",
		"-f", "VMPA80_force_dyn.prm",
		"-p", "VMPA80_physics.prm",
		"-b", "VMPA_biollow.prm",
		"-h", "VMPA_harvestlow_F.prm",
		"-a", "VMPA80_sampling.prm",
		"-e", "VMPA80_economics.prm"
	};

	/*char *argv[] = {
		"atlantis",
		"-i", "inams71_2000.nc","0",
		"-o", "ams71_DynoutputRules.nc",
		"-r", "ams71_run_2000_rules.prm",
		"-f", "ams71_force_dyn.prm",
		"-p", "ams71_physics.prm",
		"-b", "ams71_biol_dynND.prm",
		"-h", "ams71_harvest_rules_fishing.prm",
		"-a", "ams71_assess.prm",
		"-e", "ams71_economics_rules.prm"
	};*/


	int argc = 20;
	double execTime;

	if(recreateFiles)
	{
		setupMSEBoxModel(argc, argv, bm);
	}
	// Check that the data loaded into the arrays was correct.
	// Check that the data loaded into the arrays was correct.
	execTime = clock()/ (double)CLOCKS_PER_SEC;
	printf("execTime  = %f\n", execTime );

	checkEcologyData(bm);
	/*checkEconomicData(bm);
	checkManageData(bm);
	checkAssessData(bm);

	checkBMData(bm);*/

	return 0;

}
