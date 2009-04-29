#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <sjwlib.h>
#include <<netcdf.h>
#include atlantisboxmodel.h>
#include "atlantisutil.h"

/**
 *  Want to read in the total catch per box from TOTCATCH and also read in the value per cohort
 *  from CATCH.nc and make sure the values add up.
 *
 * Want to loop over the functional groups and check each CATCH value first.
 * The TOTCATCH tracers have different names.
 *
 *
 *
 *
 */
void testCatchOutput(MSEBoxModel *bm)
{
    int TotCatchFile, CohortCatchFile;
    FPTYPE **totalCatch;
    FPTYPE **totalDiscard;
    FPTYPE **cohortCatch;
    FPTYPE **cohortDiscard;
    FPTYPE **summedCohortCatch;
    FPTYPE **summedCohortDiscard;

    FPTYPE *valtime;
    long start[2];
    long count[2];
    int fgIndex;
    int cohort;
    char str[50];
    int b;
    long bt;
    long dt;
    long startt[1];
    long countt[1];
    int t;
    FPTYPE catchTotal;
    FPTYPE catchCohortTotal;
    FPTYPE catchGrandTotal;
    FPTYPE catchCohortGrandTotal;
    FPTYPE discardTotal;
    FPTYPE discardCohortTotal;
    FPTYPE discardGrandTotal;
    FPTYPE discardCohortGrandTotal;


    TotCatchFile = ncopen(bm->ncOFishfname,NC_NOWRITE);
    CohortCatchFile = ncopen(bm->ncODetFishfname,NC_NOWRITE);


    ncdiminq(TotCatchFile,ncdimid(TotCatchFile,"b"),NULL,&bt);
    ncdiminq(TotCatchFile,ncdimid(TotCatchFile,"t"),NULL,&dt);

    if(bt != bm->nbox)
        quit("testCatchOutput b dimensions are not the expected values \n");

    /* Set netCDF library error handling */
    ncopts = NC_VERBOSE | NC_FATAL;

    /* Allocate temporary storage for one statistics */
	totalCatch = (FPTYPE **)alloc2d(bm->nbox, dt);
	totalDiscard = (FPTYPE **)alloc2d(bm->nbox, dt);
	cohortCatch = (FPTYPE **)alloc2d(bm->nbox, dt);
	cohortDiscard = (FPTYPE **)alloc2d(bm->nbox, dt);
	summedCohortCatch = (FPTYPE **)alloc2d(bm->nbox, dt);
	summedCohortDiscard = (FPTYPE **)alloc2d(bm->nbox, dt);
	valtime = (FPTYPE *)alloc1d(dt);

    /* Set indices for writing statistics */
   // start[0] = 0;
    //count[0] = bm->nbox;

    start[0] = 0;
    start[1] = 0;
    count[0] =  dt;
    count[1] =  bm->nbox;

    startt[0] = 0;
    countt[0] = dt;

   // count[1] = bm->nbox;

    ncvarget(TotCatchFile,ncdimid(TotCatchFile,"t"),startt,countt,valtime);

    /* Loop over each functional group */
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
        if(FunctGroupArray[fgIndex].isVertebrate){

            catchGrandTotal = 0;
            discardGrandTotal = 0;

            catchCohortGrandTotal = 0;
            discardCohortGrandTotal = 0;


            /* Get the total value from the TOTCATCH.nc file */
            sprintf(str, "Tot_%s_Catch", FunctGroupArray[fgIndex].groupCode);

            /* Read data */
            ncvarget(TotCatchFile,ncvarid(TotCatchFile,str),start,count, (void*)totalCatch[0]);

            /* Now get the discard values as well */

            /* Get the total value from the TOTCATCH.nc file */
            sprintf(str, "Tot_%s_Discards", FunctGroupArray[fgIndex].groupCode);

            /* Read data */
            ncvarget(TotCatchFile,ncvarid(TotCatchFile,str),start,count, (void*)totalDiscard[0]);


            /* Init the summed value */
            for(t = 0; t< dt; t++)
                for(b = 0; b < bm->nbox; b++){
                    summedCohortCatch[t][b] = 0;
                    summedCohortDiscard[t][b] = 0;
                }


            /* For each cohort in this functional group */
            for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

                /* Read in the catch values */
                sprintf(str, "%s%d_Catch", FunctGroupArray[fgIndex].name, cohort + 1);
                ncvarget(CohortCatchFile,ncvarid(CohortCatchFile,str),start,count, (void*)cohortCatch[0]);

                /* Read in the discard values */
                sprintf(str, "%s%d_Discards", FunctGroupArray[fgIndex].name, cohort + 1);
                ncvarget(CohortCatchFile,ncvarid(CohortCatchFile,str),start,count, (void*)cohortDiscard[0]);

                /* Now add them up for each time and box combination */
                for(t = 0; t< dt; t++)
                    for(b = 0; b < bm->nbox; b++){
                        summedCohortCatch[t][b] += cohortCatch[t][b];
                        summedCohortDiscard[t][b] += cohortDiscard[t][b];
                    }

            }

            /* Now check that the value for each box is equal to the value in the TOTCATCH.nc file.
            */
            for(t = 0; t< dt; t++){

                catchTotal = 0;
                discardTotal = 0;
                catchCohortTotal = 0;
                discardCohortTotal = 0;

                for(b = 0; b < bm->nbox; b++){


                    /* Add the values from this box to the total */
                    discardTotal += totalDiscard[t][b];
                    catchTotal += totalCatch[t][b];

                    catchCohortTotal += summedCohortCatch[t][b];
                    discardCohortTotal += summedCohortDiscard[t][b];


//                    if(fabs(summedCohortCatch[t][b] - totalCatch[t][b]) > small_num)
//                        printf("testCatchOutput-catch- TOTCATCH.nc (%e) != the sum of the cohort values in CATCH.nc (%e) for (%d) %s, t = %d, b = %d\n", totalCatch[t][b], summedCohortCatch[t][b], fgIndex, FunctGroupArray[fgIndex].fullName, t, b);
//
//
//                    if(fabs(summedCohortDiscard[t][b] - totalDiscard[t][b]) > small_num)
//                        printf("testCatchOutput-discard- TOTCATCH.nc (%e) != the sum of the cohort values in CATCH.nc (%e) for (%d) %s, t = %d, b = %d\n", totalDiscard[t][b], summedCohortDiscard[t][b], fgIndex, FunctGroupArray[fgIndex].fullName, t, b);
//

                }
//                printf("%s catchTotal at %d = %e\n", FunctGroupArray[fgIndex].fullName, t, catchTotal);
//                printf("%s catchCohortTotal at %d = %e\n", FunctGroupArray[fgIndex].fullName, t, catchCohortTotal);
//                printf("%s discardTotal at %d = %e\n", FunctGroupArray[fgIndex].fullName, t, discardTotal);
//                printf("%s discardCohortTotal at %d = %e\n", FunctGroupArray[fgIndex].fullName, t, discardCohortTotal);
//
                /* Add the total for this timestep to the grand total */
                catchGrandTotal += catchTotal;
                discardGrandTotal += discardTotal;

                catchCohortGrandTotal += catchCohortTotal;
                discardCohortGrandTotal += discardCohortTotal;
            }

            printf("%s catch grand total = %e\n", FunctGroupArray[fgIndex].fullName, catchGrandTotal);
            printf("%s catch cohort grand total = %e\n", FunctGroupArray[fgIndex].fullName, catchCohortGrandTotal);
            printf("%s discard grand total = %e\n", FunctGroupArray[fgIndex].fullName, discardGrandTotal);
            printf("%s discard cohort grand total = %e\n", FunctGroupArray[fgIndex].fullName, discardCohortGrandTotal);

        }//if
    } //for


    /* Free temporary storage */
	free2d((FPTYPE**)totalCatch);
	free2d((FPTYPE**)totalDiscard);
	free2d((FPTYPE**)cohortCatch);
	free2d((FPTYPE**)cohortDiscard);
	free2d((FPTYPE**)summedCohortCatch);
	free2d((FPTYPE**)summedCohortDiscard);
	free1d((FPTYPE*)valtime);

    ncclose(TotCatchFile);
    ncclose(CohortCatchFile);

}


