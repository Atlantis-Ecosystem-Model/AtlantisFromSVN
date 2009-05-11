#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atlantisboxmodel.h"
#include "atlantisutil.h"


/**
 *  Want to read in the total catch per box from TOT and also read in the value per cohort
 *  from the main output .nc file and make sure the values add up.
 *
 * Want to loop over the functional groups and check each main.nc value first.
 * The TOT tracers have different names.
 *
 *
 *
 *
 */

//  TotFile = ncopen(bm->ncOSumfname,NC_NOWRITE);
//    CohortFile = ncopen(bm->ncOfname,NC_NOWRITE);
void testTracerOutput
(
    MSEBoxModel *bm,
    char *totalFileName,
    char *cohortFileName,
    void (*getTotalString)(MSEBoxModel *bm, int fgIndex, char *str),
    void (*getCohortString)(MSEBoxModel *bm, int fgIndex, int cohort, char *str)

)
{
    int TotFile, CohortFile;
    FPTYPE **totalVals;
    FPTYPE **cohortVals;
    FPTYPE **summedCohortVals;

    FPTYPE *valtime;
    long start[2];
    long count[2];
    int fgIndex;
    int cohort;
    char str[50];
    int b;
    long bt;
    long dt;
   // long startt[1];
   // long countt[1];
    int t;
    FPTYPE total;
    FPTYPE cohortTotal;
    FPTYPE grandTotal;
    FPTYPE cohortGrandTotal;

    TotFile = ncopen(totalFileName,NC_NOWRITE);
    CohortFile = ncopen(cohortFileName,NC_NOWRITE);

    ncdiminq(TotFile,ncdimid(TotFile,"b"),NULL,&bt);
    ncdiminq(TotFile,ncdimid(TotFile,"t"),NULL,&dt);


    if(bt != bm->nbox)
        quit("testCatchOutput b dimensions are not the expected values \n");

    /* Set netCDF library error handling */
    ncopts = NC_VERBOSE | NC_FATAL;

    /* Allocate temporary storage for one statistics */
	totalVals = (FPTYPE **)alloc2d(bm->nbox, dt);
	cohortVals = (FPTYPE **)alloc2d(bm->nbox, dt);
	summedCohortVals = (FPTYPE **)alloc2d(bm->nbox, dt);
	valtime = (FPTYPE *)alloc1d(dt);


    /* Set indices for writing statistics */
   // start[0] = 0;
    //count[0] = bm->nbox;

    start[0] = 0;
    start[1] = 0;
    count[0] =  dt;
    count[1] =  bm->nbox;

    /* Loop over each functional group */
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
        if(FunctGroupArray[fgIndex].isVertebrate){

            grandTotal = 0;

            cohortGrandTotal = 0;


            /* Get the total value*/
            //sprintf(str, "Tot_%s_Catch", FunctGroupArray[fgIndex].groupCode);
            getTotalString(bm, fgIndex,  str);

            /* Read data */
            ncvarget(TotFile,ncvarid(TotFile,str),start,count, (void*)totalVals[0]);

            /* Init the summed value */
            for(t = 0; t< dt; t++)
                for(b = 0; b < bm->nbox; b++)
                    summedCohortVals[t][b] = 0;


            /* For each cohort in this functional group */
            for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

                /* Read in the cohort values */
                getCohortString(bm, fgIndex, cohort, str);

               // sprintf(str, "%s%d_Catch", FunctGroupArray[fgIndex].name, cohort + 1);
                ncvarget(CohortFile,ncvarid(CohortFile,str),start,count, (void*)cohortVals[0]);

                /* Now add them up for each time and box combination */
                for(t = 0; t< dt; t++)
                    for(b = 0; b < bm->nbox; b++)
                        summedCohortVals[t][b] += cohortVals[t][b];


            }

            /* Now check that the value for each box is equal to the value in the TOTCATCH.nc file.
            */
            for(t = 0; t< dt; t++){

                total = 0;
                cohortTotal = 0;

                for(b = 0; b < bm->nbox; b++){


                    /* Add the values from this box to the total */
                    total += totalVals[t][b];

                    cohortTotal += summedCohortVals[t][b];


                    if(fabs(summedCohortVals[t][b] - totalVals[t][b]) > small_num)
                        printf("testTracerOutput - %s (%e) != the sum of the cohort values in %s (%e) for (%d) %s, t = %d, b = %d\n", totalFileName, totalVals[t][b], cohortFileName, summedCohortVals[t][b], fgIndex, FunctGroupArray[fgIndex].fullName, t, b);

                }
                printf("%s Total at %d = %e\n", FunctGroupArray[fgIndex].fullName, t, total);
                printf("%s CohortTotal at %d = %e\n", FunctGroupArray[fgIndex].fullName, t, cohortTotal);

                /* Add the total for this timestep to the grand total */
                grandTotal += total;
                cohortGrandTotal += cohortTotal;
            }

            printf("%s grand total = %e\n", FunctGroupArray[fgIndex].fullName, grandTotal);
            printf("%s cohort grand total = %e\n", FunctGroupArray[fgIndex].fullName, cohortGrandTotal);

        }//if
    } //for


    /* Free temporary storage */
	free2d((FPTYPE**)totalVals);
	free2d((FPTYPE**)cohortVals);
	free2d((FPTYPE**)summedCohortVals);
	free1d((FPTYPE*)valtime);

    ncclose(TotFile);
    ncclose(CohortFile);

}

void getCatchTotalString(MSEBoxModel *bm, int fgIndex, char *str)
{
     sprintf(str, "Tot_%s_Catch", FunctGroupArray[fgIndex].groupCode);
}

void getCatchCohortString(MSEBoxModel *bm, int fgIndex, int cohort, char *str)
{
    sprintf(str, "%s%d_Catch", FunctGroupArray[fgIndex].name, cohort + 1);
}


void getDiscardTotalString(MSEBoxModel *bm, int fgIndex, char *str)
{
     sprintf(str, "Tot_%s_Discards", FunctGroupArray[fgIndex].groupCode);
}

void getDiscardCohortString(MSEBoxModel *bm, int fgIndex, int cohort, char *str)
{
    sprintf(str, "%s%d_Discards", FunctGroupArray[fgIndex].name, cohort + 1);
}

void getStructNTotalString(MSEBoxModel *bm, int fgIndex, char *str)
{
     sprintf(str, "%s_N", FunctGroupArray[fgIndex].groupCode);
}

void getStructNCohortString(MSEBoxModel *bm, int fgIndex, int cohort, char *str)
{
    sprintf(str, "%s%d_StructN", FunctGroupArray[fgIndex].name, cohort+1);
}

void testCatchTracers(MSEBoxModel *bm)
{
    /* Check the CATCH tracers */
    testTracerOutput(bm, bm->ncOFishfname, bm->ncODetFishfname, getCatchTotalString, getCatchCohortString);
    /* Check the DISCARD tracers */
    testTracerOutput(bm, bm->ncOFishfname, bm->ncODetFishfname, getDiscardTotalString, getDiscardCohortString);


    /* Check the structN tracers */

}


