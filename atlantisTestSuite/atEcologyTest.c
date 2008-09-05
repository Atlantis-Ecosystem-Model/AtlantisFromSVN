
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include <atlantisboxmodel.h>
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atecologyModule.h"
#include "atbiolUtil.h"
#include "atlantisTest.h"
#include "Cunit/Basic.h"


static MSEBoxModel bm;

/* The suite initialization function.
 * Opens the temporary file used by the tests.
 * Returns zero on success, non-zero otherwise.
 */
int init_EcologySuite(void)
{
	setupBoxModel(&bm);
    
     /* Allocate memory for new values at each time step */
    /* Need to keep these */
    switch ( sizeof(FPTYPE) ) {
    case sizeof(float):
        newwctr = (FPTYPE ***)f_alloc3d(bm.ntracer,bm.wcnz,bm.nbox);
        newsedtr = (FPTYPE ***)f_alloc3d(bm.ntracer,bm.sednz,bm.nbox);
        break;
    case sizeof(double):
        newwctr = (FPTYPE ***)d_alloc3d(bm.ntracer,bm.wcnz,bm.nbox);
        newsedtr = (FPTYPE ***)d_alloc3d(bm.ntracer,bm.sednz,bm.nbox);
        break;
    default:
        quit("main: Unknown size for FPTYPE\n");
        break;
    }
    
    
    printf("Call migration of vertebrates\n");
    bm.debug = debug_general;
    bm.move_check = 40;
    verbose = 2;
    
    TimeCheck(&bm, bm.t, bm.dt, logfp);
    
    
    /* Copy MSEBoxModel values to new values - I can use memcpy
     * here as the arrays are allocated with my routines which
     * guarantee contiguous memory
     */
    memcpy(newwctr[0][0],bm.wctr[0][0],
            sizeof(FPTYPE)*bm.nbox*bm.wcnz*bm.ntracer);
    memcpy(newsedtr[0][0],bm.sedtr[0][0],
            sizeof(FPTYPE)*bm.nbox*bm.sednz*bm.ntracer);
            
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

FILE *openOutputFile(char *filename)
{
    FILE *inputFP;
    
    if ( ( inputFP = fopen ( filename, "w" ) ) == NULL ) {
        fprintf ( stderr, "Cannot open test output file %s. \n", filename);
        quit("Cannot open test output file %s. \n", filename);
    }
    return inputFP;
    
}




void testUpdateInvertCohorts(void)
{
                 
    FILE *outputFile = openOutputFile("outputFiles/InvertCohorts.txt");
                     
             
    /* Do any maturity updating */
    Update_Invert_Cohorts(&bm, logfp);
    
    if(INVpopratio == NULL)
    quit("INVpopratio is null\n");
   output3DArrayDouble(outputFile,  INVpopratio  , "INVpopratio");
}


/**
 *  This is used to test each chunk of the biology process code. 
 *  Between each of the function calls the state is checked.
 * 
 */
void testBiologyProcess(void)
{
   int b;
   char keystrname[BMSLEN];
  
                 

    testUpdateInvertCohorts();
    /* Do any maturity updating */
  //  Update_Invert_Cohorts(&bm, logfp);
  //  Update_Aged_Cohorts(&bm, logfp);
//
//    /* Calculate total vertebrates for the area and perform migrations */
//    if(bm.fishmove)
//        Total_Verts_And_Migration(&bm, bm.dt, logfp);
//
//
//    if(fishtest){
//        TestFishTotal(&bm, newwctr, use_bm, "After vertebrate movement", logfp);
//    }
//
//    TotalAbundance(&bm, bm.dt, 0, logfp);      
//
//    printf("Call migration of invertebrates\n");
//
//    /* Perform invertebrate migrations */
//    Invert_Migration(&bm, bm.dt, logfp);
//
//    printf("Call ecology\n");
//
//    /* Do biological processes - step through biology for each box */
//    for(b=0; b<bm.nbox; b++) {
//        if( bm.boxes[b].type != BOUNDARY ) {
//
//            biology(&bm, &bm.boxes[b], bm.t, bm.dt, logfp);
//            
//            /* Check fish abundance */
//            if(fishtest && bm.checkbox){
//                sprintf(keystrname,"After box %d", b);
//                TestFishTotal(&bm, newwctr, use_tr, keystrname, logfp);
//
//            }
//        }
//    }
//    Starve_Notice(&bm, logfp);

}

/* Simple test of fprintf().
 * Writes test data to the temporary file and checks
 * whether the expected number of bytes were written.
 */
void testDoPrimaryProduction(void)
{
	FILE *outputFile = openOutputFile("outputFiles/primaryProduction.txt");
    
    saveEcologyModule(em, outputFile);
      
	return;

}
