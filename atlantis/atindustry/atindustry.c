/**
 \file
 \brief C file for process subroutines dealing with land use
 \ingroup atEcology

 File:	atland.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with land use (derived from St Lucia model and Sabah netlogo) by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "atIndustry.h"

/*************************************************************************/
// Prototypes


/*************************************************************************//**/

void Industry_Processes(MSEBoxModel *bm, FILE *llogfp) {

    LandUse_Boxes(bm, llogfp);
    
    return;
}


/**************************************************************************

 Simple Industry models 

**/

/**************************************************************************//**
 *	\brief Reads a list of time series of vessel numbers per shipping size class from a ts file.
 *
 *	@param bm Pointer to box model
 *	@param key Pointer to name of series to read
 *	@param ts Pointer to array of TimeSeries structures to populate - not yet allocated.
 *	@param t_units Pointer to time units used by the hydrological model
 *	@param err Pointer to the error function to be called if there is an error.                                                                             
 *****************************************************************************/
void Read_Shipping_TS(MSEBoxModel *bm, char *key, TimeSeries **ts,
                          char *t_units, void(*err)(char *format, ...)) {
    FILE *fp;
    char buf[BMSLEN];
    printf("Reading in Shipping time series forcing file with units %s\n", t_units);
    if (verbose > 1)
        fprintf(bm->logFile, "Reading in shipping time series forcing file\n");
    
    /* Open the file */
    if ((fp = Open_Input_File(bm->inputFolder,bm->forceIfname, "r")) == NULL)
        quit("Read_Shipping_TS: Can't open %s%s\n", bm->inputFolder, bm->forceIfname);
    
    /** Get time series **/
    /* Find time series name in parameter file */
    set_keyprm_errfn(err);
    if (!readkeyprm_s(fp, key, buf)) {
        fclose(fp);
        return;
    }
    
    if (verbose)
        fprintf(stderr, "Read_Shipping_TS: reading from %s\n", key);
    
    /* Allocate space for time series */
    if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries))) == NULL)
        quit("Read_Shipping_TS: Can't allocate memory for %s time series\n", key);
    
    /* Read time series data */
    tsRead(bm->inputFolder, buf, *ts);
    
    /* Check data time units */
    if (strcmp(t_units, (*ts)->t_units) != 0)
        tsNewTimeUnits(*ts, t_units);
    
    /* Close the file */
    fclose(fp);
    
}

/* Initialise ids for vessel classes in the time series files */
void Setup_Ship_IDs(MSEBoxModel *bm, TimeSeries *ts) {    
    int sz, b;
    char str[50];

    /* Now initialise the indices */
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        bm->ship_id[sz] = -1;
    }

    if(ts != NULL){
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            sprintf(str, "vessel_class_%d", sz);
            for (b = 0; b < ts->nv; b++) {
                if (strcmp(str, ts->varname[b]) == 0){
                    bm->ship_id[sz] = b;
                }
            }
        }
    }
    
}


/**************************************************************************//**
                                                                             
 Simple shipping movement and stirring model

 *****************************************************************************/
                                                                             
void Do_Simple_Shipping(MSEBoxModel *bm, double ***newwc, double ***newsed) {
    double stress_inc;
    int sz, b;
    double num_ships;
    
    /* Load latest number of ships - check once per day */
    if (bm->first_daylight_dt > 0) {
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            // Get total ships in the model domain
            num_ships = tsEval(bm->ships, bm->ship_id[sz], bm->t);
        
            // Allocate across shipping channels - assume ships can only go in channels classed as same size or deeper
            
        }
    }
    
    /* Loop over each box and apply resuspension scalar if appropriate otherwise just update the vertical mixing contribution */
    for(b=0; b<bm->nbox; b++) {
        stress_inc = 1.0;
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            stress_inc += bm->ship_mixing_rate[sz] * bm->boxes[b].land.ship_transits[sz];
        }

        bm->boxes[b].land.ship_mix = stress_inc;
        
        if (bm->resuspension) {
            bm->boxes[b].stress = bm->boxes[b].init_stress * stress_inc;
        }
    }
    
    return;
    
}
    
/**************************************************************************//**
                                                                                 
 Simple dredge model - reads in spoil release from ts file and moves release point along a queue
                                                                                 
*****************************************************************************/
    

void Do_Simple_Dredging(MSEBoxModel *bm, double ***newwc, double ***newsed) {
    
    
    
}


