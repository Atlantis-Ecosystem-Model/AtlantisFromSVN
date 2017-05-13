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

/**************************************************************************//**
*	\brief Resets depth of box to reflect land reclamation.
*
*	@param bm Pointer to box model
*	@param newwc array of water column variable for the model domain
*	@param newsed array of sediment variables for the model domain
*****************************************************************************/

void Do_Land_Reclaimation(MSEBoxModel *bm, double ***newwc, double ***newsed) {
    int b, k, n;
    
    
    /* Loop over each box */
    for(b=0; b<bm->nbox; b++) {
        Box *bp = &bm->boxes[b];
        
        if( bp->type != LAND ) {
            
            if ((bp->land.day_reclaim >= bm->dayt) && (bp->land.day_reclaim < (bm->tstop / 86400.0))){
                /* Do land reclamation as day of action has arrived */
                
                // Clear out entries in newwc
                for (k = 0; k < bp->nz; k++) {
                    for (n = 0; n < bm->ntracer; n++) {
                        newwc[b][k][n] = 0.0;
                    }
                }
                
                // Reset layer info
                bp->botz = bm->reclaim_land_dz;
                bp->numlayers = 1;
                bp->nz = 1;
                
                bp->land.day_reclaim = MAXDOUBLE;  // So never triggered again
                bp->type = LAND;

            }
        }
    }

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
                          char *t_units, int *rid, void(*err)(char *format, ...)) {
    
    FILE *fp;
    char buf[BMSLEN];
    char keyid[BMSLEN];
    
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

    /* Read the rewind_id */
    sprintf(keyid, "%s_rewind", key);
    readkeyprm_i(fp, keyid, rid);
        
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
            
            fprintf(bm->logFile,"Looking for vessel_class_%d\n", sz);

            for (b = 0; b < ts->nv; b++) {
                if (strcmp(str, ts->varname[b]) == 0){
                    bm->ship_id[sz] = b;
                    
                    //fprintf(bm->logFile,"Setting shipid for vessel_class_%d to %d\n", sz, bm->ship_id[sz]);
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
    int sz, b, box_loc, sp, cohort, k, den, pid;
    double num_ships;
    double num_entries, shipping_area, prob_hit;
    int box_iteration, num_assign;
    int iteration_count = 0;
    int tot_num_ships = 0;
    
    /* Load latest number of ships - check once per day */
    if (bm->first_daylight_dt > 0) {
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            num_entries = (double)(bm->num_per_channel_type[sz]);
            
            // Reinitialise ship transits
            for ( b = 0; b < bm->nbox; b++ ) {
                bm->boxes[b].land.ship_transits[sz] = 0;
            }
            
            // Get total ships in the model domain
            num_ships = tsEvalR(bm->ships, bm->ship_id[sz], bm->t, bm->ships_rewind);
            tot_num_ships += (int)(num_ships);
            
            //fprintf(bm->logFile,"Time: %e vessel size %d num_ships %e, tot_num_ships: %d with num_entries: %e\n", bm->dayt, sz, num_ships, tot_num_ships, num_entries);
            
            if (!num_ships)
                continue;
        
            // Allocate across shipping channels - assume ships can only go in channels classed as same size or deeper
            box_iteration = 0;
            num_assign = (int)(num_ships);
            while (num_assign > 0) {
                box_loc = (int)ceil(drandom(0.0, num_entries));
                b = bm->ts_channel_ids[sz][box_loc];
                
                if (bm->boxes[b].land.ship_transits[sz] <= box_iteration){ // Found a box so assign
                    bm->boxes[b].land.ship_transits[sz] += 1;
                    
                    //fprintf(bm->logFile, "Time: %e ship size %d assigned to box: %d\n", bm->dayt, sz, b);
                    
                    num_assign--;
                }
                iteration_count++;
                if (iteration_count >= bm->num_per_channel_type[sz]) {  // Tried many boxes so allow for multiple ships per box as no easy to find space left
                    box_iteration++;
                    iteration_count = 0;
                }
            }
        }
    
        if(!tot_num_ships)  // No ships so nothing else to do
            return;
    
        /* Do shipping related processes */
        for(b=0; b<bm->nbox; b++) {
            if (bm->boxes[b].type != BOUNDARY) {
                // Loop over each box and apply resuspension scalar if appropriate otherwise just update the vertical mixing contribution
                stress_inc = 1.0;
                for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
                    stress_inc += bm->ship_mixing_rate[sz] * bm->boxes[b].land.ship_transits[sz];
                }

                bm->boxes[b].land.ship_mix = stress_inc;
        
                if (bm->resuspension) {
                    bm->boxes[b].stress = bm->boxes[b].init_stress * stress_inc;
                }
        
                // Get vessel transits
                shipping_area = 0.0;
                for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
                    shipping_area += bm->boxes[b].land.ship_transits[sz] * bm->vessel_size[sz];
                }
                // Store ship coverage
                for (k = 0; k < bm->boxes[b].nz; k++) {
                    newwc[b][k][shipAct_i] = shipping_area;
                
                    //if(!k)
                    //    fprintf(bm->logFile, "Time: %e box %d setting shipAct: %e\n", bm->dayt, b, newwc[b][k][shipAct_i]);
                }
        
                // Get probabilty of vessel strike
                prob_hit = shipping_area / bm->boxes[b].area;
                if (prob_hit > 1.0)
                    prob_hit = 1.0;
        
                // Get hits
                for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
                
                    if (FunctGroupArray[sp].isCollisionRisk) {
                        if (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED) {
                            for (cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++) {
                                den = FunctGroupArray[sp].NumsTracers[cohort];
                                for (k = 0; k < bm->boxes[b].nz; k++) {
                                    FunctGroupArray[sp].indust_dead[cohort][bm->current_box] = prob_hit * bm->boxes[b].tr[k][den] * bm->strike_mort_scalar;
                                
                                    //fprintf(bm->logFile, "Time: %e box %d %s-%d prob_hit: %e den: %e indust_dead: %e\n", bm->dayt, bm->current_box, FunctGroupArray[sp].groupCode, cohort, prob_hit, bm->boxes[b].tr[k][den], FunctGroupArray[sp].indust_dead[cohort][bm->current_box]);

                                }
                            }
                        } else {
                            for (cohort = 0; cohort < FunctGroupArray[sp].numCohortsXnumGenes; cohort++) {
                                pid = FunctGroupArray[sp].totNTracers[cohort];
                                for (k = 0; k < bm->boxes[b].nz; k++) {
                                    FunctGroupArray[sp].indust_dead[cohort][bm->current_box] = prob_hit * bm->boxes[b].tr[k][pid];
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        
    }
    
    return;
    
}
    
/**************************************************************************//**
                                                                                 
 Simple dredge model - reads in spoil release from ts file and moves release point along a queue
                                                                                 
*****************************************************************************/
    

void Do_Simple_Dredging(MSEBoxModel *bm, double ***newwc, double ***newsed) {
    double dredge_spill, prop_spill, prop_spill_A, prop_spill_B, spill_mass, sed_level, step1, smother_effect,
        mass_dredged, newwcvol, particle_size_scalar, diff_dz, diff_day;
    int time_operating, b, n, k;
    
    // Read in material to dribble - maintenance and capital - assumed to be in kg s-1
    dredge_spill = tsEvalR(bm->dredge, bm->dredge_id, bm->t, bm->dredge_rewind);
    
    //fprintf(bm->logFile, "Time: %e dredge_spill: %e\n", bm->dayt, dredge_spill);
    
    if (!dredge_spill) {
        bm->dredge_started = -1;  // Reset for next time
        for(b=0; b<bm->nbox; b++) {
            diff_day = bm->dayt - bm->boxes[b].smother_start;
            bm->boxes[b].smother_mort = bm->boxes[b].orig_smother_mort * exp( -1.0 * bm->smother_coefft * diff_day);
            
            //fprintf(bm->logFile, "Time: %e box: %d smother_mort: %e, orig_smother_mort: %e exp: %e coefft: %e diff_day: %e thresh: %e\n", bm->dayt, b, bm->boxes[b].smother_mort, bm->boxes[b].orig_smother_mort, exp( -1.0 * bm->smother_coefft * diff_day), bm->smother_coefft, diff_day, bm->smother_thresh);
            
            if (bm->boxes[b].smother_mort < bm->smother_thresh) {
                bm->boxes[b].smother_mort = 0.0;
                bm->boxes[b].orig_smother_mort = 0.0;
            }
            if (newwc[b][0][dredgeAct_i]) { // If values are still stored then re-initialise for next-time
                for (k = 0; k < bm->boxes[b].nz; k++) {
                    newwc[b][k][dredgeAct_i] = 0.0;
                }
            }
        }
        
        return;
    }
    
    // Start dredge
    if (dredge_spill && (bm->dredge_started < 0)) {
        bm->dredge_started = bm->dayt;
    }

    // Increment dredge step along queue and release material at latest site
    time_operating = ((int)(bm->dayt) - bm->dredge_started) / bm->dredge_dt;   // Intentional integer division
    
    if (time_operating > bm->dredge_period) {
        fprintf(bm->logFile,"Dredging time series (%d) execeeds path length (%d), reset time series or path\n", time_operating, bm->dredge_period);
        time_operating = bm->dredge_period;
    }

    //fprintf(bm->logFile, "Time: %e dredge_spill: %e time_operating: %d, dredge_started: %d, bm->dredge_dt: %d\n", bm->dayt, dredge_spill, time_operating, bm->dredge_started, bm->dredge_dt);
    
    spill_mass = dredge_spill * 1000.0 * bm->dt/86400.0;  // so now in mg per time-step = max mass that can be dredged
    for(b=0; b<bm->nbox; b++) {
        if (bm->boxes[b].type != BOUNDARY) {
            /* Initialise dredge activity and smothering */
            for (k = 0; k < bm->boxes[b].nz; k++) {
                newwc[b][k][dredgeAct_i] = 0.0;
            }
            bm->boxes[b].smother_mort = 0.0;

           //fprintf(bm->logFile, "Time: %e box %d dredge_path: %d time_operating: %d\n", bm->dayt, b, bm->boxes[b].dredge_path, time_operating);
            
            if (bm->boxes[b].dredge_path == time_operating){  // i.e. if point in path defined on map = time elapsed so should be at that spot now
                Box *bp = &bm->boxes[b];
                SedModel *sm = &bm->boxes[b].sm;  // Following code is modified from resuspendBM();
                
                /* Get sediment surface index */
                int tk = sm->topk;
                
                /* Depth dredged - assuming per day rate provided */
                double dredge_dz = min(bm->dredge_rate * bm->dt/86400.0, sm->dz[tk]);
                
                /* See relative proportion escaping dredged based on spoil */
                double dredged_footprint = bm->dredge_area * bm->dt/86400.0;  // Assumed to be in m2
                
                /* Volume removed */
                double dredge_vol = dredge_dz * dredged_footprint;
                
                /* Pore water volume */
                double pwvol = dredge_vol * sm->porosity[tk];
                
                if (dredge_vol > pwvol) // So don't accidently amplify the materials as injected into the water column
                    dredge_vol = pwvol;
                
                // Check based on area dredged
                prop_spill_A = dredged_footprint / bm->boxes[b].area;
                if(prop_spill_A > 1.0)
                    prop_spill_A = 1.0;
                
                 // Now check based on mass displaced
                mass_dredged = bm->dredge_fines_mass * dredged_footprint;   // So mass now in mg per time-step)
                prop_spill_B = spill_mass / mass_dredged;
                if(prop_spill_B > 1.0)
                    prop_spill_B = 1.0;
                
                (prop_spill_A > prop_spill_B) ? (prop_spill = prop_spill_B) : (prop_spill = prop_spill_A);  // So taking the minimum prop_spill value
                
                /* Store dredge activity */
                for (k = 0; k < bm->boxes[b].nz; k++) {
                    newwc[b][k][dredgeAct_i] += mass_dredged * prop_spill;
                }
                //newwc[b][0][dredgeAct_i] += mass_dredged * prop_spill;
                
                //fprintf(bm->logFile, "Time: %e box %d has dregeAct: %e (mass %e prop_spill %e)\n", bm->dayt, b, newwc[b][0][dredgeAct_i], mass_dredged, prop_spill);

                
                /* New bottom water layer volume */
                newwcvol = bp->volume[0] + dredge_vol * prop_spill;
                
                /* Erode tracers and calculate new water column concentrations */
                for(n=0; n<sm->ntr; n++) {
                    if( bm->tinfo[n].insed && bm->tinfo[n].partic && bm->tinfo[n].can_be_moved && !bm->tinfo[n].isabs) {
                        
                        //fprintf(bm->logFile, "Time: %e box %d has dregeAct: %e (mass %e prop_spill %e) and %s partic wc starts: %e sed amt starts: %e\n", bm->dayt, b, newwc[b][0][dredgeAct_i], mass_dredged, prop_spill, bm->tinfo[n].name, newwc[b][0][n], newsed[b][tk][n]);
                        
                        /* Particulate  tracers - assuming that heavier particles aren't resuspended as easily as the dredge fines */
                        particle_size_scalar = bm->dredge_fines_psize / (bm->tinfo[n].psize + small_num);
                        if (particle_size_scalar > 1.0)
                            particle_size_scalar = 1.0;
                        newwc[b][0][n] = (newwc[b][0][n] * bp->volume[0] + particle_size_scalar * prop_spill * newsed[b][tk][n] * dredge_vol) / newwcvol;  // Only spilled material enters the water column
                        newsed[b][tk][n] -= (prop_spill * newsed[b][tk][n] * dredge_vol) / (sm->dz[tk] * bp->area);  // Adjust the sediment values accordingly - to remove the entire dredged material content (notice that don't include particle_size_scalar as its not been spilt its actually been removed to the dredge barge
                        
                        //fprintf(bm->logFile, "Time: %e box %d %s now has wc amt: %e sed amt : %e vol: %e dredge_vol: %e newwcvol: %e sed_dz: %e area: %e prop_spill: %e particle_size_scalar: %e\n", bm->dayt, b, bm->tinfo[n].name, newwc[b][0][n], newsed[b][tk][n], bp->volume[0], dredge_vol, newwcvol, sm->dz[tk], bp->area, prop_spill, particle_size_scalar);
                        
                    } else if( bm->tinfo[n].insed && bm->tinfo[n].dissol && bm->tinfo[n].can_be_moved && !bm->tinfo[n].isabs) {

                        /* Pore water content adjustments */
                        newwc[b][0][n] = (newwc[b][0][n] * bp->volume[0] + prop_spill * newsed[b][tk][n] * pwvol) / newwcvol;  // Only let spilled material enter the water column
                        newsed[b][tk][n] -= prop_spill * newsed[b][tk][n] * pwvol / (sm->dz[tk] * bp->area);  // Adjust the sediment values accordingly for pore water losses
                        
                    }
                }
                
                /* Adjust water column volume */
                diff_dz = bp->dz[0];
                bp->volume[0] = newwcvol;
                
                bp->dz[0] = bp->volume[0] / bp->area;
                diff_dz -= bp->dz[0];
                
                /* Adjust sediment thickness and total bottom depth */
                sm->dz[tk] += diff_dz; // += as diff_dz should be < 0
                sm->volume[tk] = sm->dz[tk] * bp->area;
                bp->botz -= diff_dz;  // botz a negative number so need to -= "diff_dz" to increase depth
             
                /* Get mortality effect of smothering */
                newwc[b][0][SED_i] += mass_dredged / bp->volume[0];
                sed_level = newwc[b][0][SED_i];

                /* Check for sediment smothering - energy going to cleaning self instead */
                if(sed_level > 0.0) {
                    step1 = -1.0 * bm->Ksmother_coefft * log10(sed_level) - bm->Ksmother_const;
                    smother_effect = 1.0 + step1;
                    if (smother_effect > 1.0)
                        smother_effect = 1.0;
                    if (smother_effect < 0.0)
                        smother_effect = 0.0;
                    
                    // Final mortality contribution
                    bp->smother_mort = 1.0 - smother_effect;
                    bp->orig_smother_mort = bp->smother_mort;
                    bp->smother_start = bm->dayt;
                    
                }
                
                /* Identify the site as having had a catastrophic event */
                bp->catastrophic_location = 1;
                bp->catastrophic_date = bm->dayt;
            }
        }
    }
    
    
    
    return;
}


