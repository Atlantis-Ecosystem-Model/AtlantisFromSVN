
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


/* Simple test of fprintf().
 * Writes test data to the temporary file and checks
 * whether the expected number of bytes were written.
 */
void setupBoxModel(MSEBoxModel *bm)
{
    int recreateFiles = TRUE;
    
    char *argv[] = {
        "atlantis",
        "-i", "inams71_2000.nc","0",
        "-o", "ams71_DynoutputRules.nc",
        "-r", "ams71_run_2000_rules.prm",
        "-f", "ams71_force_dyn.prm",
        "-p", "ams71_physics.prm",
        "-b", "ams71_biol_dynND.prm",
        "-h", "ams71_harvest_rules_fishing.prm",
        "-a", "ams71_assess.prm",
        "-e", "ams71_economics_rules.prm",
        "-s", "functionalGroups.csv"
    };  
  
    int argc = 22;

    
    if(recreateFiles)
    {
        printf("calling setup model\n");
        setupMSEBoxModel(argc, argv, bm);
    }
    
    return;

}
