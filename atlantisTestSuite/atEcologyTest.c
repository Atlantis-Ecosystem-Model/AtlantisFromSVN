
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atbiology.h"
#include "Cunit/Basic.h"
#include "atlantisTest.h"


static MSEBoxModel *bm;

/* The suite initialization function.
 * Opens the temporary file used by the tests.
 * Returns zero on success, non-zero otherwise.
 */
int init_EcologySuite(void)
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
int clean_EcologySuite(void)
{
   return 0;
}

/* Simple test of fprintf().
 * Writes test data to the temporary file and checks
 * whether the expected number of bytes were written.
 */
void testDoPrimaryProduction(void)
{
	
	

	return;

}
