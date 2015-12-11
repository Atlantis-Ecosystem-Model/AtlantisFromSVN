/*******************************************************************//**
\file
\brief Routines which deal with annual age pecific tracer data files. These files are in netCDF format
and should be read, written and created using the routines below.

File:           atagetracerIO.c

Created:        Sat Dec 5 08:26:00 EST 2015

Author:         Beth Fulton
                CSIRO Oceans & Atmosphere

Purpose:        Routines which deal with tracer data files. 
                These files are in netCDF format and should be read, 
                written and created using the routines below.

Arguments:      See each routine below

Returns:        See each routine below

Revisions:

*********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>

/*************//**
Routine to create general data summary file
****************/
int createBMAnnualAgeDataFile(char *destFolder, char *name, MSEBoxModel *bm, int dtype) {
    int fid;
    char fileName[BMSLEN];
    
    sprintf(fileName, "%s%s", destFolder, name);
    /* Set netCDF error handling */
    ncopts = NC_VERBOSE | NC_FATAL;
    
    /* Create new netCDF file */
    if (bm->flagreusefile == 2)
        fid = nccreate(fileName, NC_CLOBBER);
    else
        fid = nccreate(fileName, NC_NOCLOBBER);
    
    /* Define dimensions */
    ncdimdef(fid, "t", NC_UNLIMITED);
    ncdimdef(fid, "b", bm->nbox);
    ncdimdef(fid, "z", bm->wcnz + bm->sednz);  // Note used in the file, but socan be read by Olive
    if (bm->ice_on){
        ncdimdef(fid, "icenz", bm->icenz);
        ncdimdef(fid, "iz", bm->wcnz + bm->sednz + bm->icenz);
    }
    
    /* Global attributes */
    ncattput(fid, NC_GLOBAL, "title", NC_CHAR, (int) strlen(bm->title) + 1, bm->title);
    ncattput(fid, NC_GLOBAL, "geometry", NC_CHAR, (int) strlen(bm->geomIfname) + 1, bm->geomIfname);
    ncattput(fid, NC_GLOBAL, "parameters", NC_CHAR, (int) strlen(bm->params) + 1, bm->params);
    ncattput(fid, NC_GLOBAL, "wcnz", NC_LONG, 1, &bm->wcnz);
    ncattput(fid, NC_GLOBAL, "sednz", NC_LONG, 1, &bm->sednz);
    
    /* Variables and their attributes
     Note that dtype streaming will mean appropriate data entered in
     each case
     */
    writeBMAnnualAgeInfo(fid, bm, dtype);

    /* Exit from netCDF define mode */
    ncendef(fid);
    ncsync(fid);
    
    return (fid);
}

/*********//**
 Routine to write age structured tracer info to general data file
***********/
void writeBMAnnualAgeInfo(int fid, MSEBoxModel *bm, int dtype) {
    int sp = 0;
    nc_type dt;
    int dim[2];
    int icedim[2];
    int vid;
    doubleINPUT value;
    char *pdest;
    char *pdestsp;
    char denstr[] = "_Nums";
    int found_partial_match = 0;
    int use_this_sp = 0;
    int vid;
    
    /* set netCDF data type */
    dt = NC_DOUBLE;
    
    /* Get dimension ids */
    dim[0] = ncdimid(fid, "t");
    dim[1] = ncdimid(fid, "b");
    
    if(bm->ice_on){
        icedim[0] = ncdimid(fid, "t");
        icedim[1] = ncdimid(fid, "b");
    }
    
    /* Loop over the tracers */
    for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
        if (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED) { // Used to be a test on FunctGroupArray[sp].isVertebrate
            if ( (int)(FunctGroupArray[sp].speciesParams[flag_id])){
                this_cohort = 0;
                for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes * FunctGroupArray[sp].numStocks * FunctGroupArray[sp].ageClassSize; cohort++) {
                    for (propit = 0; propit < 5; propit++) {

                        switch (propit) {
                            case 0:
                                sprintf(ann_name, "%s%d_Nums", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(ann_longname, "Numbers of %s annual age class %d", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(unitstr, "Numbers");
                                break;
                            case 1:
                                sprintf(ann_name, "%s%d_ResN", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(ann_longname, "Individ reserve N for %s annual age class %d", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(unitstr, "mg N");
                                break;
                            case 2:
                                sprintf(ann_name, "%s%d_StructN", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(ann_longname, "Individ structural N for %s annual age class %d", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(unitstr, "mg N");
                                break;
                            case 3:
                                sprintf(ann_name, "%s%d_Catch", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(ann_longname, "Catch of %s annual age class %d", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(unitstr, "t km-2");
                                break;
                            case 4:
                                sprintf(ann_name, "%s%d_Discard", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(ann_longname, "Discards of %s annual age class %d", FunctGroupArray[sp].name, this_cohort+1);
                                sprintf(unitstr, "t km-2");
                                break;
                            default:
                                quit("writeBMAgeInfo: How did you get this value as only 3 classes (propit: %d)\n", propit);
                                break;
                        }
                        
                        if (!bm->flag_fisheries_on && (propit > 2))
                            continue;
                        
                        /* Define the variable */
                        if (verbose > 1)
                            printf("doing age data file creation for %s annual age class %d\n", FunctGroupArray[sp].name, this_cohort);
                        
                        if(bm->ice_on == TRUE){
                            if(bm->tinfo[i].inice == TRUE){
                                vid = ncvardef(fid, ann_name, dt, 2, icedim);
                            }else{
                                vid = ncvardef(fid, ann_name, dt, 2, dim);
                            }
                        }else{
                            vid = ncvardef(fid, ann_name, dt, 2, dim);
                        }
                        
                        /* Set the attributes */
                        ncattput(fid, vid, "units", NC_CHAR, (int) strlen(unitstr) + 1, unitstr);
                        ncattput(fid, vid, "long_name", NC_CHAR, (int) strlen(ann_longname) + 1, ann_longname);
                        
                        if (verbose > 1)
                            fprintf(stderr, "writeBMAgeInfo: %s info written\n", FunctGroupArray[sp].name);
                    }
                    
                    this_cohort++;
                }
            }
        }
    }

}

/*******************************************************************//**
Routine to write the annual age structured tracer data to a netCDF file. 
This routine assumes that the tracer information in the MSEBoxModel is valid and
corresponds with the netCDF file. Minimal checking for consistency
is done here. Does check to see if going to correct output file, depending
on whether fisheries or general data type.
*********************************************************************/
void writeBMAnnualAgeData(int fid, int dump, MSEBoxModel *bm, int dtype) {
    int i = 0;
    doubleINPUT *val;
    long start[2];
    long count[2];
    
    if (verbose > 0)
        fprintf(stderr, "Entering writeBMAnnualAgeData\n");
    
    /* Set netCDF library error handling */
    ncopts = NC_VERBOSE | NC_FATAL;
    
    /* Allocate temporary storage for one epi variable */
    val = (doubleINPUT *) alloc1dInput(bm->nbox);
    
    /* Set indices for writing epis */
    start[0] = dump;
    start[1] = 0;
    count[0] = 1;
    count[1] = bm->nbox;
    
    /* Loop over the tracers */
    for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
        int vid;
        int b;
        int n;
        if (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED) { // Used to be a test on FunctGroupArray[sp].isVertebrate
            if ( (int)(FunctGroupArray[sp].speciesParams[flag_id])){
                this_cohort = 0;
                for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes * FunctGroupArray[sp].numStocks; cohort++) {
                    for (ai = 0; ai < FunctGroupArray[sp].ageClassSize; ai++) {
                        for (propit = 0; propit < 5; propit++) {
                            sprintf(numchkname, "%s%d_Nums", FunctGroupArray[sp].name, cohort+1);
                            switch (propit) {
                                case 0:
                                    sprintf(strname, "%s%d_Nums", FunctGroupArray[sp].name, this_cohort+1);
                                    break;
                                case 1:
                                    sprintf(strname, "%s%d_ResN", FunctGroupArray[sp].name, this_cohort+1);
                                    sprintf(chkname, "%s%d_ResN", FunctGroupArray[sp].name, cohort+1);
                                    break;
                                case 2:
                                    sprintf(strname, "%s%d_StructN", FunctGroupArray[sp].name, this_cohort+1);
                                    sprintf(chkname, "%s%d_StructN", FunctGroupArray[sp].name, cohort+1);
                                    break;
                                case 3:
                                
                                    /* Do units conversion - assuming units are t/km2 (= g/m2) */
                                    //for (b = 0; b < bm->nbox; b++)
                                    //    val[b] *= (bm->X_CN * mg_2_g);
                                
                                    sprintf(strname, "%s%d_Catch", FunctGroupArray[sp].name, this_cohort+1);
                                    break;
                                case 4:
                                    sprintf(strname, "%s%d_Discard", FunctGroupArray[sp].name, this_cohort+1);
                                    break;
                                default:
                                    quit("writeBMAgeInfo: How did you get this value as only 3 classes (propit: %d)\n", propit);
                                    break;
                            }
                        
                            if (!bm->flag_fisheries_on && (propit > 2))
                                continue;

                        
                            /* Find match based on sting name and then get data */
                            if (!propit) {  // Numbers case
                                for (i = 0; i < bm->ntracer; i++) {
                                    if (strcmp(bm->tinfo[i].name, numchkname) == 0) {
                                        for (b = 0; b < bm->nbox; b++) {
                                            val[b] = 0.0;
                                            for (k = 0; k < bm->wcnz; k++) {
                                                stock_id = bm->group_stock[sp][b][k];
                                                val[b] += bm->wctr[b][k][i] * bm->tempPopRatio[stock_id][sp][cohort][ai];
                                            }
                                        }
                                    }
                                }
                            }

                            /* Get netCDF variable id */
                            vid = ncvarid(fid, strname);
            
                            /* Check double compatibility */
                            if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
                                quit("writeBMAnnualAgeData: %s has %d bytes per value in file, code compiled with %d\n", strname, n, sizeof(doubleINPUT));
            
                            /* Write data */
                            ncvarput(fid, vid, start, count, val);
                            
                            // Update counter
                            this_cohort++;
                        }
                    }
                }
            }
        }
    }
    
    /* Free temporary storage */
    free1dInput((doubleINPUT *) val);
    
}

