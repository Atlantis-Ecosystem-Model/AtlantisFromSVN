/**
 \file
 \brief C file for process subroutines dealing with mangroves (copied across from Sabah CORSA model)
 \ingroup atEcology

 File:	atlanduse.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with land use (derived from St Lucia model and Sabah netlogo) by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <atIndustryStruct.h>
#include "atIndustry.h"

/****************************************************************************************************************************************************/
// Prototypes

static FILE *landusefp;
static FILE * Init_LandUse_Stats_File(MSEBoxModel *bm);
static void Write_LandUse_Indices(FILE *fid, MSEBoxModel *bm);

/*************************************************************************//**/

/*
 * \brief Annual land-use activities
 *
 */
void Annual_LandUse_Steps(MSEBoxModel *bm, FILE *llogfp){
    
    // Annually sort out what to do where
    set_suitabilities(bm, llogfp);
    do_use_transition(bm, llogfp);

    return;
}

/*
 * \brief Main land use routine
 *
 */
void LandUse_Boxes(MSEBoxModel *bm, FILE *llogfp) {
    int b;
    
    // Suitabilities

    // Initialise
    Init_Land_Values(bm, llogfp);
    
    // Get forcing
    do_climate_economic_forcing(bm, llogfp);

    // Do human demography
    do_demography(bm, llogfp);
    
    // Do actual activities
    do_shipping(bm, llogfp);
    do_energy_substitution(bm, llogfp);
    for ( b = 0; b < bm->nbox; b++ ) {
        do_vegetation(bm, b, llogfp);
        do_farming(bm, b, llogfp);
        do_forestry(bm, b, llogfp);
        do_logo_aquaculture(bm, b, llogfp);
        do_logo_fishing(bm, b, llogfp);
        do_tourism(bm, b, llogfp);
        do_mining(bm, b, llogfp);
        do_energy(bm, b, llogfp);
        do_oil_prod(bm, b, llogfp);
        do_heavy_industry(bm, b, llogfp);
        do_services(bm, b, llogfp);
        do_development(bm, b, llogfp);
    
        // Update reporting
        get_C(bm, b, llogfp);
    }
    do_macro_econ(bm, llogfp);
    do_urban_decay(bm, llogfp);
    
    // Deal with economic components
    do_gdp(bm, llogfp);

    // Output
    calc_new_indicators(bm, llogfp);
    write_output(bm, llogfp);
    
    return;
}

/*
 * \brief Initialise land use tracking values
 *
 */
void Init_Land_Values(MSEBoxModel *bm, FILE *llogfp) {
    int njobs, b, sp, n;
    int this_recnf = TerrestrialPrms.logo_recfishery_id;

    // Initialise production per sector
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        IndustryArray[njobs].sector_prod = 0.0;
        IndustryArray[njobs].sector_profit = 0.0;
        IndustryArray[njobs].sector_demand = 0.0;
        IndustryArray[njobs].params[old_demand_id] = IndustryArray[njobs].params[demand_id];
    }

    TerrestrialPrms.num_water = 0;
    for ( b = 0; b < bm->nbox; b++ ) {
        if(bm->boxes[bm->current_box].type != LAND) {
            // Marine values
            bm->boxes[b].land.fishing_effort = 0.0;
            bm->boxes[b].land.foregone_effort = 0.0;
            TerrestrialPrms.num_water++;
        } else {
            // Initialise the land trackers
            bm->boxes[b].land.foregone_logging = 0.0;
            bm->boxes[b].land.new_city = FALSE;
            bm->mean_npp /= bm->num_land_boxes;
        }
        bm->boxes[b].land.coastal_protection = 0.0;
        
        // Reiniitalise any industry generated deaths and damage
        for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
            for (n = 0; n < FunctGroupArray[sp].numCohortsXnumGenes; n++) {
                FunctGroupArray[sp].indust_dead[n][b] = 0.0;
            }
        }
        
        // Initalise recreational fishing pressure
        bm->Effort[b][this_recnf] = 0.0;
    }

    return;
}

/***************************************************************************************************************************************************/
/*
 * Human population related
 */


/*
 * \brief Populate the new settlements (e.g. due to urban sprawl)
 *
 */
void populate_sprawl(MSEBoxModel *bm, int this_city, FILE *llogfp, int new_sprawl) {
    double unemployment_to_fill = 0.0;
    double new_local_pop = 0.0;
    double move_pop, step1, step2, step3, prop_jobless, number_jobless;
    int njobs;
    
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        // Initialise
        Settlements[this_city].job[njobs].unemployed = 0.0;
        Settlements[this_city].job[njobs].employed = 0.0;

        if (new_sprawl) {
            // Start with employed
            move_pop = Settlements[this_city].transfer_pop[njobs][employed_id];
            Settlements[this_city].job[njobs].employed += move_pop;
        
            // Now the unemployed
            move_pop = Settlements[this_city].transfer_pop[njobs][jobless_id];
            Settlements[this_city].job[njobs].unemployed += move_pop;
        }
        
        step1 = Settlements[this_city].job[njobs].employed;
        step2 = 1.0 - IndustryArray[njobs].tot_rel_employment_orig;
        prop_jobless = drandom (0.0, step2);
        number_jobless = (step1 * prop_jobless) / ( 1.0 - prop_jobless); // Bring in potential drifters
        // Sanity check vs who said would come
        if (number_jobless > Settlements[this_city].job[njobs].unemployed)  // Who said move in populate_sprawl()
            step3 = number_jobless - Settlements[this_city].job[njobs].unemployed;  // So difference = extra drifters coming in
        else
            step3 = Settlements[this_city].job[njobs].unemployed;  // So not inconstent with actions in populate_sprawl()
        
        Settlements[this_city].job[njobs].income = IndustryArray[njobs].avg_income * bm->humandt;
        Settlements[this_city].job[njobs].unemployed = step3;
        Settlements[this_city].tot_employed += step1;
        unemployment_to_fill += Settlements[this_city].job[njobs].unemployed;
        new_local_pop += Settlements[this_city].job[njobs].employed + Settlements[this_city].job[njobs].unemployed;
        
    }

    Settlements[this_city].tot_unemployment_to_fill = unemployment_to_fill;
    Settlements[this_city].population += new_local_pop;
    
    // Get rest of the family
    Settlements[this_city].population += extended_family;
    
    return;
}

/*
 * \brief Do development - originally in demographics code - part of doing urban sprawl
 *
 */
void do_development(MSEBoxModel *bm, int b, FILE *llogfp) {
    int ethnic_grp, this_city, nid, njobs, nops, nt, age_grp;
    //double ratio_settling;
    double step1, step2, step3;
    
    if ( verbose > 2 )
        printf("Do development\n");
    
    // Expansion of urban areas
    if ( bm->boxes[b].type == LAND ) {
        if (bm->boxes[b].land.new_city == TRUE) {
            ethnic_grp = bm->K_max_num_ethnic_groups;
            bm->boxes[b].land.urban = TRUE;
            bm->boxes[b].land.new_city = FALSE;
            this_city = bm->boxes[b].land.city_id;
            nid = bm->boxes[b].land.num_city_influence;
            bm->boxes[b].land.influencing_cities[nid] = this_city;
            bm->boxes[b].land.num_city_influence++;
            bm->boxes[b].land.city_id = this_city;
                
            // Start new businesses so new residents can get a job
            Settlements[this_city].tot_jobs_avail = 0;
            Settlements[this_city].box_id = b;

            // Bring in those moving from elsewhere
            populate_sprawl(bm, this_city, llogfp, 1);
                
            // Allocate to ethnic groups
            if ( Settlements[this_city].population  > HumanPopPrms->max_pop_density) {
                Settlements[this_city].population = HumanPopPrms->max_pop_density;
                
                //ratio_settling = HumanPopPrms->max_pop_density / Settlements[this_city].population ;
                    
                HumanPopPrms->estab_pop[ethnic_grp] -= HumanPopPrms->max_pop_density;
            } else {
                Settlements[this_city].population = HumanPopPrms->estab_pop[ethnic_grp];
            }
                
            if (Settlements[this_city].population <= 0.0) {
                Settlements[this_city].population = 0.0;
                //return;
            }
                
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    Settlements[this_city].pop_segments[ethnic_grp][age_grp] = Settlements[this_city].pop_prop[ethnic_grp] * Settlements[this_city].population * HumanPopPrms->AgeStruct[ethnic_grp][age_grp];
                }
            }

                
            // Allocate to operators
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                
                // Get operators moving in from elsewhere
                IndustryArray[njobs].num_operators[this_city] += Settlements[this_city].transfer_pop[njobs][num_ops_id];
                nops = IndustryArray[njobs].num_operators[this_city];
                
                // Allocate previously employed first
                for (nt = 0; nt < nops; nt++) {
                    step1 = IndustryArray[njobs].operations[this_city][nt].crew;
                    step2 = IndustryArray[njobs].params[std_crew_id];
                    if (step2 > Settlements[this_city].transfer_pop[njobs][employed_id])
                        step2 = Settlements[this_city].transfer_pop[njobs][employed_id];
                    step3 = IndustryArray[njobs].params[std_crew_id] - step1;
                    if (step3 > step2)
                        step3 = step2;
                    
                    if (step1 < IndustryArray[njobs].params[std_crew_id])
                        IndustryArray[njobs].operations[this_city][nt].crew += step3;
                        
                    // Take away allocated from general ones moving
                    Settlements[this_city].transfer_pop[njobs][employed_id] -= step3;
                        
                    // Sanity check
                    if ( Settlements[this_city].transfer_pop[njobs][employed_id] < 0.0)
                        Settlements[this_city].transfer_pop[njobs][employed_id] = 0.0;
                }
                // Those who can't find a job join the jobless list
                Settlements[this_city].transfer_pop[njobs][jobless_id] += Settlements[this_city].transfer_pop[njobs][employed_id];
                Settlements[this_city].transfer_pop[njobs][employed_id] = 0.0;
                
                // Allocate unemployed
                for (nt = 0; nt < nops; nt++) {
                    step1 = IndustryArray[njobs].operations[this_city][nt].crew;
                    step2 = IndustryArray[njobs].params[std_crew_id];
                    if (step2 > Settlements[this_city].transfer_pop[njobs][jobless_id])
                        step2 = Settlements[this_city].transfer_pop[njobs][jobless_id];
                    step3 = IndustryArray[njobs].params[std_crew_id] - step1;
                    if (step3 > step2)
                        step3 = step2;
                    
                    if (step1 < IndustryArray[njobs].params[std_crew_id])
                        IndustryArray[njobs].operations[this_city][nt].crew += step3;
                    
                    // Take away allocated from general ones moving
                    Settlements[this_city].transfer_pop[njobs][employed_id] -= step3;
                    
                    // Sanity check
                    if ( Settlements[this_city].transfer_pop[njobs][jobless_id] < 0.0)
                        Settlements[this_city].transfer_pop[njobs][jobless_id] = 0.0;
                    
                }
                // Still no jobs so join the unemployment queue
                Settlements[this_city].job[njobs].unemployed += Settlements[this_city].transfer_pop[njobs][jobless_id];
            }
                
            // Initialise the other properties
            Settlements[this_city].tot_out_migration = 0.0;
                
            // Initialise area of influence of this settlement
            area_of_influence(bm, this_city, llogfp);
            
        } else {
            this_city = bm->boxes[b].land.city_id;
            populate_sprawl(bm, this_city, llogfp, 1);
        }
        
        // If settlements shrink allow for forest regeneration - unlikely to occur
        // Allow for intentional regenerational/replanting too
        if (((bm->boxes[b].land.is_crop == TRUE) && (!bm->boxes[b].land.num_city_influence)) || (bm->boxes[b].land.reforest)) {
            bm->boxes[b].land.is_crop = FALSE;
        }
        if(bm->boxes[b].land.city_edgepatch == TRUE) {
            bm->boxes[b].land.ag_yield = TerrestrialPrms.edge_prod * bm->boxes[b].area;
        }


    }
    
    return;
}

/*
 * \brief Do urba decay - originally in demographics code - part of doing urban sprawl and decline
 *
 */
void do_urban_decay(MSEBoxModel *bm, FILE *llogfp) {
    int this_city, njobs, b;
    
    // Decay of urban areas
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        if (Settlements[this_city].population < HumanPopPrms->min_pop_density) {
            Settlements[this_city].population = 0.0;
            
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                Settlements[this_city].job[njobs].unemployed = 0.0;
                Settlements[this_city].job[njobs].employed = 0.0;
                Settlements[this_city].job_adds[njobs] = 0;
            }
            
            Settlements[this_city].tot_employed = 0.0;
            Settlements[this_city].tot_unemployment_to_fill = 0.0;
            for (b=0; b < bm->nbox; b++) {
                if (bm->boxes[b].land.city_id == this_city) {
                    bm->boxes[b].land.city_id = -1;
                    bm->boxes[b].land.urban = FALSE;
                    bm->boxes[b].land.is_vacant = TRUE;
                    break;
                }
            }
        }
    // Renew mapping
        area_of_influence(bm, this_city, llogfp);
    }

    return;
}

/*
 * \brief Areas of influnce for urban areas
 *
 */
void area_of_influence(MSEBoxModel *bm, int this_city, FILE *llogfp) {
    int this_box = Settlements[this_city].box_id;
    double pop_scaled_dist = (Settlements[this_city].population / HumanPopPrms->pop_grad_denom);
    double edge_pop_scaled_dist;
    //int local_city;
    int b, found_it, nid, nn;
    double dist;
    
    if (pop_scaled_dist > HumanPopPrms->influence_dist) {
        pop_scaled_dist = HumanPopPrms->influence_dist;
    }
    if (pop_scaled_dist < 1.0) {
        pop_scaled_dist = sqrt(bm->boxes[this_box].area);
    }
    
    edge_pop_scaled_dist = HumanPopPrms->prop_edge;
    if (edge_pop_scaled_dist < 1.0)
        edge_pop_scaled_dist = 1.0;
    
    // Population gradient
    for (b=0; b < bm->nbox; b++) {
        // Re-initialise
        bm->boxes[b].land.pop_gradient = 0.0;
        bm->boxes[b].land.local_enviro = 0.0;

        //local_city = bm->boxes[b].land.city_id;   // this is already set in this_city  (TODO: check this)
        dist = bm->Inter_Box_distance[this_box][b];
        found_it = 0;
        if (dist < pop_scaled_dist) {
            bm->boxes[b].land.pop_gradient += (Settlements[this_city].population / (dist + 1.0)) / HumanPopPrms->pop_grad_denom;
            for (nid = 0; nid < bm->boxes[b].land.num_city_influence; nid++) {
                if(bm->boxes[b].land.influencing_cities[nid] == this_city) {
                    found_it = 1;
                }
            }
            if(!found_it) {  // Not found so add to the list as in the zone of influence
                nid = bm->boxes[b].land.num_city_influence;
                bm->boxes[b].land.influencing_cities[nid] = this_city;
                bm->boxes[b].land.num_city_influence++;
            }
            bm->boxes[b].land.local_enviro += bm->boxes[b].land.ecosystem_state;

        } else {
            for (nid = 0; nid < bm->boxes[b].land.num_city_influence; nid++) {
                if(bm->boxes[b].land.influencing_cities[nid] == this_city) { // Found even though no longer in zone of influence so remove it
                    for (nn = nid; nn < bm->boxes[b].land.num_city_influence-1; nn++) {
                        bm->boxes[b].land.influencing_cities[nn] = bm->boxes[b].land.influencing_cities[nn+1]; // Shuffle everything up one spot in queue
                    }
                    bm->boxes[b].land.num_city_influence--;
                }
            }
        }
        
        // Find edge patches
        if (dist < edge_pop_scaled_dist) {
            bm->boxes[b].land.city_edgepatch = TRUE;
        }
        
        // Check mining footprint
        if (dist < TerrestrialPrms.mining_truck_radius) {
            if(bm->boxes[b].land.num_mine_present > 0) {
                Settlements[this_city].mining_town = TRUE;
            }
        }
    }
    
    return;
    
}



/******************************************************************************************************************************************************/
/*
 * Suitability related
 *
 *****************************************************************************/

/*
 * \brief Get slope-index based on slope
 *
 */
int get_slope_index (MSEBoxModel *bm, double slope) {
    int ans = 0;
    int done_it = 0;
    int ij;
    
    for (ij = 0; ij < bm->K_num_suit_slopes; ij++ ){
        if(!ij) {
            if (slope < SuitabilityArray->slope_thresh[ij]) {
                ans = SuitabilityArray->slope_index[ij];
                done_it = 1;
                break;
            }
        } else {
            if ((slope >= SuitabilityArray->slope_thresh[ij-1]) && (slope < SuitabilityArray->slope_thresh[ij])){
                ans = SuitabilityArray->slope_index[ij];
                done_it = 1;
                break;
            }
        }
    }
    
    // One last check
    ij = bm->K_num_suit_slopes - 1;
    if (!done_it) {
        if (slope >= SuitabilityArray->slope_thresh[ij]) {
            ans = SuitabilityArray->slope_index[ij];
        }
    }
    
    // Water also gets its own value so do that check
    if(bm->boxes[bm->current_box].type != LAND) {
        ij = bm->K_num_suit_slopes;
        ans = SuitabilityArray->slope_index[ij];
    }

    return ans;
}

/*
 * \brief Get rain_index based on rainfall
 *
 */
int get_rain_index(MSEBoxModel *bm, int b, FILE *llogfp) {
    int done_it = 0;
    int ij;
    double rainfall = bm->boxes[b].land.avg_annual_rain;
    int ans = 0;
    
    for (ij = 0; ij < bm->K_num_suit_rain_class; ij++ ){
        if(!ij) {
            if (rainfall < SuitabilityArray->rain_thresh[ij]) {
                ans = SuitabilityArray->rain_index[ij];
                done_it = 1;
                break;
            }
        } else {
            if ((rainfall >= SuitabilityArray->rain_thresh[ij-1]) && (rainfall < SuitabilityArray->rain_thresh[ij])){
                ans = SuitabilityArray->rain_index[ij];
                done_it = 1;
                break;
            }
        }
    }
    
    // One last check
    ij = bm->K_num_suit_slopes - 1;
    if (!done_it) {
        if (rainfall >= SuitabilityArray->rain_thresh[ij]) {
            ans = SuitabilityArray->rain_index[ij];
        }
    }
    
    if(bm->boxes[bm->current_box].type != LAND) {
        ij = bm->K_num_suit_rain_class;
        ans = SuitabilityArray->rain_index[ij];
    }

    return ans;
}


/*
 * \brief Get elev_index based on elevation
 *
 */
int get_elev_index(MSEBoxModel *bm, int b, FILE *llogfp) {
    double dcounter = 1.0;
    int done_it = 0;
    int ij;
    int ans = 0;
    double elev_test;
    
    for (ij = 0; ij < SuitabilityArray->num_elev_levels; ij++ ){
        elev_test = ( 0.0 + (dcounter - 1.0) * SuitabilityArray->elev_bands );
        if ( (-1.0 * bm->boxes[b].botz) < elev_test ) {
            ans = ij;
            done_it = 1;
            break;
        }
        dcounter += 1.0;
    }
    
    if (!done_it) {
        ans = SuitabilityArray->num_elev_levels - 1; // to highest level if not by the last iteration
    }
    
    return ans;
}

/*
 * \brief Get weights for each cell based on activities in neighbourhood
 * This is based on influence curves so can have "attraction" as well as "repulsion"
 *  There are four influence equation types at present - linear, logistic, exponential and lognormal
 *
 */
void get_weights(MSEBoxModel *bm, int b, FILE *llogfp) {
    int otherb, curve_type, nu;
    double dist, wgt, step1, step2, step3, curve_a, curve_b, curve_c, curve_d;

    for ( otherb = 0; otherb < bm->nbox; otherb++ ) {
        if ( b == otherb )
            continue;  // Don't count self in the neighbourhood
        
        dist = bm->Inter_Box_distance[b][otherb] + 1.0;
        
        if ( dist < SuitabilityArray->neighbour_radius ) {
            if ( bm->boxes[otherb].type != LAND ) {  // water
                SuitabilityArray->suit_weights[land_water_id] = 1.0;
            }
            if (bm->boxes[otherb].land.coastal == TRUE) {
                SuitabilityArray->suit_weights[land_beach_id] = 1.0;
                SuitabilityArray->suit_weights[land_wetland_id] = 1.0;
            }
            
            for (nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
                curve_type = SuitabilityArray->suit_curve_type;
                curve_a = SuitabilityArray->suit_curve_a;
                curve_b = SuitabilityArray->suit_curve_b;
                curve_c = SuitabilityArray->suit_curve_c;
                curve_d = SuitabilityArray->suit_curve_d;
                                   
                wgt = 1.0;
                switch (curve_type) {
                    case wgt_linear_id:
                        wgt = curve_a + dist * curve_b;
                        break;
                    case wgt_logistic_id:
                        wgt = curve_c + curve_d * (curve_a / (curve_a + ( 1.0 - curve_a ) * exp(-1.0 * curve_b * dist)));
                        break;
                    case wgt_exponential_id:
                        wgt = curve_a + curve_b * exp(curve_c * dist);
                        break;
                    case wgt_lognormal_id:
                        step1 = log(dist) - curve_b;
                        step2 = -1.0 * pow(step1, 2.0);
                        step3 = pow((2.0 * curve_a), 2.0);
                        step1 = step2 / step3;
                        wgt = curve_c * exp(step1) / (dist * curve_a * sqrt(2.0 * 3.1415926));
                        break;
                }
                SuitabilityArray->suit_weights[nu] = wgt;
            }
        }
    }
    
    return;
}

/*
 * \brief Get distances to roads and ocean transport routes for industry use
 *
 */
void get_access(MSEBoxModel *bm, int b, FILE *llogfp, double *road_accessibility, double *dist_to_sea, int *ramp_id ){
    double min_dist_road = MAXDOUBLE;
    double min_dist_sea = MAXDOUBLE;
    double min_dist_ramp = MAXDOUBLE;
    int this_ramp = -1;
    int otherb;
    
    if (!TerrestrialPrms.sealevel_change && !TerrestrialPrms.road_change)
        return;
    
    if (bm->boxes[b].type != LAND)
        min_dist_sea = 0.5;
    if (bm->boxes[b].land.road == TRUE)
        min_dist_road = 0.5;
    if (bm->boxes[b].land.ramp == TRUE) {
        min_dist_ramp = 0.5;
        this_ramp = b;
    }
    
    for ( otherb = 0; otherb < bm->nbox; otherb++ ) {
        if (( bm->boxes[otherb].type != LAND ) && ( bm->Inter_Box_distance[b][otherb] < min_dist_sea )) {
            min_dist_sea = bm->Inter_Box_distance[b][otherb];
        }
        if ((bm->boxes[otherb].land.road == TRUE) && ( bm->Inter_Box_distance[b][otherb] < min_dist_road )) {
            min_dist_road = bm->Inter_Box_distance[b][otherb];
        }
        if ((bm->boxes[otherb].land.ramp == TRUE) && ( bm->Inter_Box_distance[b][otherb] < min_dist_ramp )) {
            min_dist_ramp = bm->Inter_Box_distance[b][otherb];
            this_ramp = otherb;
        }
    }
    // Rezero responses so no divide by zero errors
    if ( min_dist_sea == 0.0 )
        min_dist_sea = 0.5;
    if ( min_dist_road == 0.0 )
        min_dist_road = 0.5;
    if ( min_dist_ramp == 0.0 ){
        this_ramp = -1;
    }
    
    *road_accessibility = 1.0 + bm->boxes[b].cell_width * min_dist_road;
    *dist_to_sea = 1.0 + bm->boxes[b].cell_width * min_dist_sea;
    *ramp_id = this_ramp;

    return;
}

/*
 * \brief Get distances to roads and ocean transport routes for industry use
 *
 */
void get_access_land(MSEBoxModel *bm, int b, FILE *llogfp, double *dist_to_land ){
    double min_dist_land = MAXDOUBLE;
    int otherb;
    
    if (!TerrestrialPrms.sealevel_change)
        return;
    
    if (bm->boxes[b].type == LAND)
        min_dist_land = 0.5;
    
    for ( otherb = 0; otherb < bm->nbox; otherb++ ) {
        if (( bm->boxes[otherb].type != LAND ) && ( bm->boxes[otherb].type == LAND ) && ( bm->Inter_Box_distance[b][otherb] < min_dist_land )) {
            min_dist_land = bm->Inter_Box_distance[b][otherb];
        }
    }
    // Rezero responses so no divide by zero errors
    if ( min_dist_land == 0.0 )
        min_dist_land = 1.0;
    
    *dist_to_land = 1.0 + bm->boxes[b].cell_width * min_dist_land;
    
    return;
}


/*
 * \brief Get local harvestable_resources
 *
 */
double get_harvestable(MSEBoxModel *bm, int b, FILE *llogfp){
    int sp, n, k;
    double harvestable_resources = 0.0;
    
    for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
        if (FunctGroupArray[sp].isFished == TRUE) {
            for (n = 0; n < FunctGroupArray[sp].numCohortsXnumGenes; n++) {
                if (FunctGroupArray[sp].habitatType == WC) {
                    for (k = 0; k < bm->boxes[b].nz; k++) {
                        harvestable_resources += bm->boxes[b].tr[k][FunctGroupArray[sp].totNTracers[n]];
                    }
                }
                if (FunctGroupArray[sp].habitatType == SED) {
                    for (k = 0; k < bm->boxes[b].sm.nz; k++) {
                        harvestable_resources += bm->boxes[b].sm.tr[k][FunctGroupArray[sp].totNTracers[n]];
                    }
                }
                if (FunctGroupArray[sp].habitatType == EPIFAUNA) {
                    harvestable_resources += bm->boxes[b].epi[FunctGroupArray[sp].totNTracers[n]] ;
                }
            }
        }
    }

    return harvestable_resources;
}

/*
 * \brief Get suitability of this cell for each activity type given the current state, altitude, slope,
 * rainfall, temperature, distance to road, distance to settlement (influence zone), distance to water
 *
 * Don't bother doing water, beach and wetlands as they're determined in other ways
 *
 */
void get_suitability(MSEBoxModel *bm, int b, FILE *llogfp) {
    double crop_scale, urban_scale, beach_scale, wetland_scale, forest_scale, plant_scale,aquacult_scale, tourism_scale, mining_scale, services_scale, current_suit, tenure_suit, compliance_check, cap_scale, zone_suit, rain_suit, slope_suit, elev_suit;
    double atlas_scale, actual_scale, tenure_scale, zone_scale, rain_scale, slope_scale, elev_scale, suit_value, atlas_suit, cap_suit;
    int nu, zone_index, cap_index, precip_index;

    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
    // Atlas based component
        forest_scale = 1.0;
        if (bm->boxes[b].land.forest_state <= crop_state_id) {
            forest_scale = SuitabilityArray->suit_atlas[nu][atlas_grass_id];   // grassland
        } else if (bm->boxes[b].land.forest_state <= shrub_state_id) {
            forest_scale = SuitabilityArray->suit_atlas[nu][atlas_shrub_id];  // early forest
        } else if (bm->boxes[b].land.forest_state <= tree_state_id) {
            forest_scale = SuitabilityArray->suit_atlas[nu][atlas_tree_id];   // mature forest
        }
        crop_scale = SuitabilityArray->suit_atlas[nu][atlas_crop_id];
        urban_scale = SuitabilityArray->suit_atlas[nu][atlas_urban_id];
        atlas_suit = ( bm->boxes[b].land.forest_cover * forest_scale + bm->boxes[b].land.crop_cover * crop_scale + bm->boxes[b].land.urban_cover * urban_scale );
                       
     // Current state based contributions
        beach_scale = SuitabilityArray->suit_actual[nu][land_beach_id];
        wetland_scale = SuitabilityArray->suit_actual[nu][land_wetland_id];
        forest_scale = SuitabilityArray->suit_actual[nu][land_forest_id];
        plant_scale = SuitabilityArray->suit_actual[nu][land_plantation_id];
        crop_scale = SuitabilityArray->suit_actual[nu][land_crop_id];
        aquacult_scale = SuitabilityArray->suit_actual[nu][land_aquaculture_id];
        urban_scale = SuitabilityArray->suit_actual[nu][land_urban_id];
        tourism_scale = SuitabilityArray->suit_actual[nu][land_tourism_id];
        mining_scale = SuitabilityArray->suit_actual[nu][land_mining_id];
        services_scale = SuitabilityArray->suit_actual[nu][land_services_id];
        current_suit = ( beach_scale * bm->boxes[b].land.beach_cover + wetland_scale * bm->boxes[b].land.wetland_cover + forest_scale * bm->boxes[b].land.forest_cover + plant_scale * bm->boxes[b].land.plantation_cover + crop_scale * bm->boxes[b].land.crop_cover + aquacult_scale * bm->boxes[b].land.aquacult_cover + urban_scale * bm->boxes[b].land.urban_cover + tourism_scale * bm->boxes[b].land.num_tourism_present + mining_scale * bm->boxes[b].land.num_mine_present + services_scale * bm->boxes[b].land.num_service_present );

     // Tenure based contribution (from planning zones fixed throughout run)
        zone_index = bm->boxes[b].land.zoning_index;
        tenure_suit = SuitabilityArray->suit_tenure[nu][zone_index];
        compliance_check = drandom(0.0, 1.0);
        if (compliance_check > SuitabilityArray->prop_comply)
            tenure_suit = SuitabilityArray->max_suitability;
                       
     // Capacity based ontribution (from anthropogenic capacity index fixed throughout run)
        cap_index = bm->boxes[b].land.capacity_index;
        cap_suit = SuitabilityArray->suit_cap[nu][cap_index];
                       
     // Zoning based contribution
        forest_scale = SuitabilityArray->suit_biozone[nu][forest_biosuit_id];
        wetland_scale = SuitabilityArray->suit_biozone[nu][wetland_biosuit_id];
        urban_scale= SuitabilityArray->suit_biozone[nu][urban_biosuit_id];
        zone_suit = ( bm->boxes[b].land.forest_cover * forest_scale + bm->boxes[b].land.wetland_cover * wetland_scale + bm->boxes[b].land.urban_cover * urban_scale );
                       
     // Rainfall based contribution
        precip_index = bm->boxes[b].land.rain_index;
        rain_suit = SuitabilityArray->suit_rain[nu][precip_index];
        
     // Slope based contribution
        slope_suit = SuitabilityArray->suit_slope[nu];
                       
     // Elevation based contribution
        elev_suit = SuitabilityArray->suit_elev[nu];
                       
     // Factor weights
        atlas_scale = SuitabilityArray->suit_factor[nu][wgt_atlas_id];
        actual_scale = SuitabilityArray->suit_factor[nu][wgt_actual_id];
        tenure_scale = SuitabilityArray->suit_factor[nu][wgt_tenure_id];
        cap_scale = SuitabilityArray->suit_factor[nu][wgt_cap_id];
        zone_scale = SuitabilityArray->suit_factor[nu][wgt_zone_id];
        rain_scale = SuitabilityArray->suit_factor[nu][wgt_rain_id];
        slope_scale = SuitabilityArray->suit_factor[nu][wgt_slope_id];
        elev_scale = SuitabilityArray->suit_factor[nu][wgt_elev_id];
        suit_value = ( atlas_scale * atlas_suit + actual_scale * current_suit + tenure_scale * tenure_suit + cap_scale * cap_suit + zone_scale * zone_suit + rain_scale * rain_suit + slope_scale * slope_suit + elev_scale * elev_suit );
        SuitabilityArray->suit_combo[nu] = suit_value;
                       
    }
    
    return;
}

/*
 * brief\ Find coastal boxes - dynamic in case of sealevel change
 *
 */
void Find_Coastal_Boxes(MSEBoxModel *bm, int b) {
    int adbox, chkbox;
    int seacount = 0;
    
    if (TerrestrialPrms.sealevel_change) {
        seacount = 0;
        bm->boxes[b].land.num_wetlands = 0;
        bm->boxes[b].land.num_beach = 0;
        for (adbox = 0; adbox < bm->boxes[b].nconn; adbox++) {
            chkbox = bm->boxes[b].ibox[adbox];
            if(bm->boxes[chkbox].type != LAND) {
                seacount++;
            }
            if(bm->boxes[chkbox].land.wetland_cover > 0.0) {
                bm->boxes[b].land.num_wetlands++;
            }
            if(bm->boxes[chkbox].land.beach_cover > 0.0) {
                bm->boxes[b].land.num_beach++;
            }
        }
        if ((seacount) && (bm->boxes[b].type != LAND)) {
            bm->boxes[b].land.coastal = TRUE;
        } else {
            bm->boxes[b].land.coastal = FALSE;
        }
    }

    return;
}


/*
 * \brief Renew suitabilities before doing anything else
 *
 * assumes prob_transition = (stochastic_scalar + road_accessibility * suitability * zoning * neighbour_influence)
 *
 */
void set_suitabilities (MSEBoxModel *bm, FILE *llogfp) {
    int b, adbox, porti, nu;
    double dist, dist_effect, dist_settlement, harvestable_resources, min_access, rand_element, wgt, suit_combo, access;
    
    if (verbose > 2)
        printf("suitabilities\n");

    for ( b=0; b < bm->nbox; b++ ){
        // Assume that sea-level handled elsewhere and boxes appropriately marked as land or sea
        
        // Find coastal boxes
        Find_Coastal_Boxes(bm, b);
        
        // Find boxes transitioning to mangrove (or from mangrove to beach)
        if (bm->boxes[b].land.coastal == TRUE) {
            if (bm->boxes[b].land.urban == FALSE) {
                if (((-1.0 * bm->boxes[b].botz) <= SuitabilityArray->wetland_thresh_depth) && (!SuitabilityArray->suitability[land_wetland_id][b])){
                    if(bm->boxes[b].land.num_wetlands > bm->boxes[b].land.num_beach) {
                        SuitabilityArray->suitability[land_wetland_id][b] = 1.0;
                    } else {
                        SuitabilityArray->suitability[land_wetland_id][b] = 0.0;
                        bm->boxes[b].land.beach_cover = 1.0;     // i.e. it is a beach now
                    }
                }
            }
        }

        /* Get marine (fisheries) suitability */
        if(bm->boxes[b].type != LAND) {
            dist = MAXDOUBLE;
            
            // Find distance to port
            for (porti = 0; porti < bm->K_num_ports; porti++) {
                if ( bm->Port_distance[porti][b] < dist ) {
                    dist = bm->Port_distance[porti][b];
                }
            }
            
            dist_settlement = MAXDOUBLE;
            for (adbox = 0; adbox < bm->boxes[b].nconn; adbox++) {
                if(bm->boxes[adbox].land.city_id > -1) {
                    if (bm->Inter_Box_distance[b][adbox] < dist_settlement) {
                        dist_settlement = bm->Inter_Box_distance[b][adbox];
                    }
                }
            }
            
            dist_effect = 1.0 + dist_settlement;
            
            // Find local harvestable resources
            harvestable_resources = get_harvestable(bm, b, llogfp);
            SuitabilityArray->suitability[land_fish_id][b] = harvestable_resources * dist_effect;
            
            // Also land activities to zero if marine
            SuitabilityArray->suitability[land_wetland_id][b] = 0.0;
            SuitabilityArray->suitability[land_forest_id][b] = 0.0;
            SuitabilityArray->suitability[land_plantation_id][b] = 0.0;
            SuitabilityArray->suitability[land_crop_id][b] = 0.0;
            SuitabilityArray->suitability[land_urban_id][b] = 0.0;
            SuitabilityArray->suitability[land_services_id][b] = 0.0;
            SuitabilityArray->suitability[land_other_id][b] = 0.0;
            
            get_access_land(bm, b, llogfp, &bm->boxes[b].land.distance_to_land);
        } else {
            /* Suitability for different land uses (marine associated are above already)
             Forest (natural, state1 = grassland), plantation (forest), crop, aquaculture, urban, tourism, mining, other
            
             Calculation uses the following characters:
             altitude, slope, rainfall, temperature, distance to road,
             distance to settlement (influence zone), distance to water */
            
            // First get rainfall and elevation indices so can use it later
            bm->boxes[b].land.rain_index = get_rain_index(bm, b, llogfp);
            get_elev_index(bm, b, llogfp);
            
            /* Probability transition between landuses calculated from
             
             prob_transition = ( suitability * accessibility * weights + random_element  )
             
             where weights dictated on distance of cell with type x land use (to a max radius of y, if beyond y then then weight to 0
             weights can be negative (repulsive) depending on the influence curves
             get suitability term (basically suitability to each activity type given
             the current state, temperature, rainfall etc) */
            get_suitability(bm, b, llogfp);
            
            // Get weights terms (sum of factor-x * influence-curve) where influence-curve is based on distance-to-cell-of-type-x
            get_weights(bm, b, llogfp);
            
            // Get accessibility term (for now just assume accessibility to road and water are ony features of concern)
            get_access(bm, b, llogfp, &bm->boxes[b].land.road_accessibility, &bm->boxes[b].land.distance_to_sea, &bm->boxes[b].land.ramp_id );

            min_access = bm->boxes[b].land.road_accessibility;
            if(TerrestrialPrms.prefer_marine_transport) {
                if ( min_access < bm->boxes[b].land.distance_to_sea)
                    min_access = bm->boxes[b].land.distance_to_sea;
            }
            
            /* Get final new ranked potential states */
            for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
                
                if (nu == land_wetland_id)
                    continue; // as done above
            
                // Stochastic terms (if appropriate) - one per land type to be dealt with
                if (HumanPopPrms->flag_stochastic) {
                    rand_element = drandom(0.0, 1000.0);
                    rand_element = (1.0 - 1.0 * log(rand_element));
                }

                // Get access
                switch (nu) {
                    case land_fish_id:
                    case land_water_id:
                    case land_beach_id:
                        access = 0.0;
                        break;
                    case land_aquaculture_id:
                        if (bm->boxes[b].land.distance_to_sea < (bm->boxes[b].cell_width + 0.01))
                            access = 1.0;
                        else
                            access = 0.0;
                        break;
                    case land_forest_id:
                    case land_wetland_id:
                        access = 1.0;
                        break;
                    case land_plantation_id:
                    case land_crop_id:
                        if (!bm->boxes[b].land.road_accessibility)
                            access = 0.000001;
                        else
                            access = (bm->boxes[b].cell_width / bm->boxes[b].land.road_accessibility);
                        break;
                    case land_urban_id:
                    case land_tourism_id:
                    case land_mining_id:
                    case land_services_id:
                    case land_other_id:
                        access = (bm->boxes[b].cell_width / (min_access + small_num));
                        break;
                }
            
                // Get suitability per land use
                suit_combo = SuitabilityArray->suit_combo[nu];
                wgt = SuitabilityArray->suit_weights[nu];
                SuitabilityArray->suitability[nu][b] = suit_combo * wgt * access + rand_element;
            }
            
            // Now for areas that are already urban make sure to zero out incompatible land use types
            if (bm->boxes[b].land.urban == TRUE) {
                SuitabilityArray->suitability[land_wetland_id][b] = 0.0;
                SuitabilityArray->suitability[land_forest_id][b] = 0.0;
                SuitabilityArray->suitability[land_plantation_id][b] = 0.0;
                SuitabilityArray->suitability[land_crop_id][b] = 0.0;
                SuitabilityArray->suitability[land_fish_id][b] = 0.0;
                SuitabilityArray->suitability[land_aquaculture_id][b] = 0.0;
                
            }
        }
    }
    
    find_tot_suitability(bm, llogfp);
    
    return;
}


/*
 * \brief Find total suitability for each activity - used in the landuse macroeconomic model
 *
 */

 void find_tot_suitability(MSEBoxModel *bm, FILE *llogfp) {
     int nu, b;

     // Re-initialise
     for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
         SuitabilityArray->tot_suitability[nu][expect_id] = 0.0;
     }
     
     // Get new values
     for ( b=0; b < bm->nbox; b++ ){
         for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
             
             // Get access
             switch (nu) {
                 case land_water_id:
                     if(bm->boxes[b].type != LAND)
                         SuitabilityArray->tot_suitability[nu][expect_id] += 1.0;
                     break;
                 case land_beach_id:
                     if (bm->boxes[b].land.beach_cover > 0.0)
                         SuitabilityArray->tot_suitability[nu][expect_id] += bm->boxes[b].land.beach_cover;
                     break;
                 case land_wetland_id:
                     if (bm->boxes[b].land.wetland_cover > 0.0)
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     break;
                 case land_forest_id:
                     if ((bm->boxes[b].land.forest_state == shrub_state_id) || (bm->boxes[b].land.forest_state == tree_state_id))
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     break;
                 case land_plantation_id:
                     if (bm->boxes[b].land.forest_state == plantation_state_id)
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     break;
                 case land_crop_id:
                     if (bm->boxes[b].land.forest_state == crop_state_id)
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     break;
                 case land_urban_id:
                 case land_services_id:
                 case land_other_id:
                     if (bm->boxes[b].land.urban == TRUE) {
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     }
                     break;
                 case land_aquaculture_id:
                     if (bm->boxes[b].land.aquacult_present == TRUE) {
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     }
                     break;
                 case land_tourism_id:
                     if (bm->boxes[b].land.num_tourism_present == TRUE) {
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     }
                     break;
                 case land_mining_id:
                     if (bm->boxes[b].land.num_mine_present == TRUE) {
                         SuitabilityArray->tot_suitability[nu][expect_id] += SuitabilityArray->suitability[nu][b];
                     }
                     break;
                 case land_fish_id:
                     break;
             }
             
             // initial year's values
             if (bm->dayt < 1.0) {
                 SuitabilityArray->tot_suitability[nu][hist_id] = SuitabilityArray->tot_suitability[nu][expect_id];
             }
         }
     }
     
     return;
}

/******************************************************************************************************************************************************/
/*
 * Environment and external time series routines
 *
 *****************************************************************************/

/*
 * \brief Add in climate/weather shift for land and load land use perturbations and economic updates
 *
 */
void do_climate_economic_forcing(MSEBoxModel *bm, FILE *llogfp) {
    int b, nu, key_id, ts_id;
    //int k;
    double ask_t, x, y, num_pts, storm_freq_step, gross_temp_change, num_marine_spot,
        temp_effect, denom, rain_effect, storm_effect;
    double temp_step = 0.0;
    double numYear = bm->dayt / 365.0;
    int tour_id = TerrestrialPrms.IndustryIds[job_tourism_id];
    double this_avg_rainfall = 0.0;
    
    if (bm->ts_on_hydro_time)
        ask_t = bm->hd.t;
    else
        ask_t = bm->t;
    
    if (verbose > 2)
        printf("Do climate forcing\n");

    num_pts = 0.0;
    if (bm->flag_simple_climate) {
        // Simple climate model from SimLucia, relating temperature change, precipitation and sea-level rise
        // temperature (AIRtemp) handled in Properties_At_Depth()
        temp_step = ( bm->humandt * (TerrestrialPrms.tot_temp_inc / bm->tstop));
        
        for (b = 0; b < bm->nbox; b++) {
            //k = bm->boxes[b].nz - 1;
            x = bm->boxes[b].inside.x;
            y = bm->boxes[b].inside.y;
            
            if (bm->boxes[b].type != BOUNDARY) {
                // Get air temperature
                if (!bm->airtemp)
                    bm->boxes[b].land.temp = TerrestrialPrms.base_airtemp;  // As no dynamic airtemp recorded
                else
                    bm->boxes[b].land.temp = tsEvalXY(bm->airtemp, bm->airtemp_id, ask_t, x, y);  // Assumed to be in celcius
                
                // Get local rainfall
                if (!bm->precip)
                    bm->boxes[b].rainfall = TerrestrialPrms.base_rainfall;
                else
                    bm->boxes[b].rainfall = tsEvalXY(bm->precip, bm->precip_id, ask_t, x, y);  // Assumed to be mm per day
            
                storm_freq_step = TerrestrialPrms.Rain_coefftA * temp_step * temp_step + TerrestrialPrms.Rain_coefftB * temp_step + TerrestrialPrms.Rain_coefftC;
                bm->boxes[b].rainfall += storm_freq_step * TerrestrialPrms.avg_rain_per_storm;
                this_avg_rainfall += bm->boxes[b].rainfall;
                num_pts += 1.0;
            }
        }
        TerrestrialPrms.avg_rainfall = this_avg_rainfall / num_pts;
    } else {
        // Allow for spatial environmental forcing file
        for (b = 0; b < bm->nbox; b++) {
            int boxkey_id = bm->BoxKeyMap[b][raints_key_id];
            FisheryTimeSeries *this_tsRain = &bm->tsIndust[boxkey_id];
            
            ts_id = bm->tsIndustid[raints_id];
        
            if (bm->tsIndusttype == interpolate_id)
                bm->boxes[b].rainfall = tsEval(&this_tsRain->ts, ts_id, bm->t);
            else
                bm->boxes[b].rainfall = tsEvalEx(&this_tsRain->ts, ts_id, bm->t);
        }
        
    }
    gross_temp_change = temp_step * numYear;

    /* Load disturbance forcing file for land use and economics */
    TerrestrialPrms.disturb_rate_climate = tsEval(bm->terrestrialts, TerrestrialPrms.perturb_id, ask_t);
    TerrestrialPrms.food_cost = tsEval(bm->terrestrialts, TerrestrialPrms.foodcost_id, ask_t);
    TerrestrialPrms.C_price = tsEval(bm->terrestrialts, TerrestrialPrms.Cprice_id, ask_t);
    TerrestrialPrms.interest_rate = tsEval(bm->terrestrialts, TerrestrialPrms.interest_rate_id, ask_t);

    // Update economic values
    TerrestrialPrms.blue_econ_thresh *= (1.0 + TerrestrialPrms.interest_rate);
    TerrestrialPrms.blue_econ_opt *= (1.0 + TerrestrialPrms.interest_rate);

    for ( nu = 0; nu < bm->K_max_num_occupations; nu++ ) {
        key_id = TerrestrialPrms.demand_key[nu];
        TerrestrialPrms.external_demand[nu] = tsEval(bm->terrestrialts, key_id, ask_t);
    }
    
    // Update tourism demand
    // Start with tourism
    num_marine_spot = 0.0;
    for (b = 0; b < bm->nbox; b++){
        if (bm->boxes[b].land.beach_cover > 0.0)
            num_marine_spot += 1.0;
    }
    if (!TerrestrialPrms.num_spot_saved) {
        TerrestrialPrms.num_marine_spot_orig = num_marine_spot;
        TerrestrialPrms.num_spot_saved = 1;
    }
    
    // Params for tourism demand equations
    // Tour_temp_Const = 1.0
    // Tour_temp_Coefft = 0.001
    // Tour_temp_Exp = 0.033
    // Tour_rain_thresh = 695.0
    // Tour_rain_pow = 1.0 / 0.95
    // Tour_rain_effectA = 0.2
    // Tour_rain_effectB = 0.2
    // Tour_rain_effectC = 0.2
    temp_effect = gross_temp_change * IndustryArray[tour_id].params[temp_coefft_id];
    denom = TerrestrialPrms.Tour_temp_Const + TerrestrialPrms.Tour_temp_Coefft * exp(-1.0 * TerrestrialPrms.Tour_temp_Exp * (TerrestrialPrms.avg_rainfall - TerrestrialPrms.Tour_rain_thresh));
    denom = pow(denom, TerrestrialPrms.Tour_rain_pow);
    rain_effect = TerrestrialPrms.Tour_rain_effectA / ( TerrestrialPrms.Tour_rain_effectB + (( 1.0 - TerrestrialPrms.Tour_rain_effectC ) / denom ));  // This is based on rainfall in XX vs rainfall in Cairns in combo with data from Coghlan & Prideaux (2009) Cairns tourism-weather data
    storm_effect = 1.0;   // Currently covered in rain_effect, but may want to bring in cyclones here
    IndustryArray[tour_id].params[demand_id] = TerrestrialPrms.base_tourism * ((1.0 - TerrestrialPrms.beach_beta * exp(-1.0 * TerrestrialPrms.beach_alpha * num_marine_spot) ) / (1.0 - exp (-1.0 * TerrestrialPrms.beach_alpha * TerrestrialPrms.num_marine_spot_orig))) * (1.0 + temp_effect + rain_effect + storm_effect);


    return;
}


/******************************************************************************************************************************************************/
/*
 * Human demography
 *
 *****************************************************************************/
/*
 * \brief Demographic routines
 * Base migration on available jobs (if < 0 then they leave)
 */
void do_demography(MSEBoxModel *bm, FILE *llogfp) {
    double migration_rate = 1.0;
    double tot_indig_death_rate = 0.0;
    int indig_id = HumanPopPrms->indigenous_id;
    double overall_population = 0.0;
    int mig_ethnic_group = HumanPopPrms->rural_ethnic_id;
    int ethnic_grp, this_city, njobs, nops, nt, b, comm_id, age_grp;
    double death_rate = 0.0;
    double out_migration, in_migration, pop_change, new_in_town, rel_unemployed, unemployed_migration, those_leaving, people_leaving, old_pop, this_estab_pop, scale_members, prop_urban_step, new_rural_migrants, pop_to_allocate, general_community, finished_training, this_birthrate, tot_pop, prop_aging, additions, this_unemployed_migration, rand_element, ethnic_skew;
    double tot_unemployment = 0.0;
    double step1 = 0.0;
    double old_urban_pop = 0.0;
    double new_urban_pop = 0.0;
    
    if (verbose > 2)
        printf("Do demography\n");

    // Reinitialise as needed
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        HumanPopPrms->tot_population[ethnic_grp] = 0.0;
    }
    
    // Human population calculations
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        Settlements[this_city].population = 0.0;
        Settlements[this_city].tot_unemployment_to_fill = 0.0;
        
        // Starting sanity check
        if (Settlements[this_city].population < 0.0)
            Settlements[this_city].population = 0.0;

        // Population per ethnic group
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            Settlements[this_city].ethnic_pop[ethnic_grp] = 0.0;
            
            if (HumanPopPrms->flag_leslie_matrix) {
                this_birthrate += 0.0;
                for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    this_birthrate += Settlements[this_city].pop_segments[ethnic_grp][age_grp] * HumanPopPrms->leslie_fecund_rate[ethnic_grp][age_grp];
                }
            } else {
                tot_pop = 0.0;
                for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    tot_pop += Settlements[this_city].pop_segments[ethnic_grp][age_grp];
                }
                this_birthrate = HumanPopPrms->birthrate[ethnic_grp] * tot_pop;
            }
            
            for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                if( HumanPopPrms->exp_pop == TRUE ) {
                    death_rate = 0.5 * HumanPopPrms->max_death_rate[ethnic_grp] * ( 1.0 + exp (-1.0 * HumanPopPrms->min_death_rate[ethnic_grp] * (HumanPopPrms->gdp_per_cap[ethnic_grp] - HumanPopPrms->gdp_per_cap_orig[ethnic_grp])));
                    migration_rate = HumanPopPrms->min_mig_rate + ((1.0 - HumanPopPrms->max_mig_rate * exp(HumanPopPrms->gdp_per_cap[ethnic_grp] - HumanPopPrms->gdp_per_cap_orig[ethnic_grp])) / (1.0 - HumanPopPrms->max_mig_rate)) - 1.0;
                } else {
                    // Death rate and proportional aging
                    if (HumanPopPrms->flag_leslie_matrix) {
                        death_rate = HumanPopPrms->leslie_death_rate[ethnic_grp][age_grp];
                        prop_aging = 1.0 / HumanPopPrms->leslie_ageclass_size;
                    } else {
                        prop_aging = 1.0;
                        death_rate = -1.0 * ((HumanPopPrms->max_death_rate[ethnic_grp] - HumanPopPrms->min_death_rate[ethnic_grp]) / 1.0) * HumanPopPrms->gdp_per_cap[ethnic_grp] + HumanPopPrms->max_death_rate[ethnic_grp];
                        if ( death_rate < HumanPopPrms->min_death_rate[ethnic_grp] )
                            death_rate = HumanPopPrms->min_death_rate[ethnic_grp];
                        if ( death_rate > HumanPopPrms->max_death_rate[ethnic_grp] )
                            death_rate = HumanPopPrms->max_death_rate[ethnic_grp];
                    }
                    if ( ethnic_grp == indig_id )
                        tot_indig_death_rate += death_rate;
                    
                    // Migration rate
                    migration_rate = -1.0 * ((HumanPopPrms->max_mig_rate - HumanPopPrms->min_mig_rate) / 1.0) * HumanPopPrms->gdp_per_cap[ethnic_grp] + HumanPopPrms->max_mig_rate;
                    migration_rate *= HumanPopPrms->AgeMigScalar[age_grp];
                    
                    if (migration_rate > HumanPopPrms->max_mig_rate)
                        migration_rate = HumanPopPrms->max_mig_rate;
                    if (migration_rate < 0.0)
                        migration_rate = 0.0;  // no minium migration rate (beyond a zero bound) for the indigenous population
                
                    if (( Settlements[this_city].tot_jobs_avail <= 0.0 ) || (HumanPopPrms->gdp_per_cap[ethnic_grp] < TerrestrialPrms.food_cost )) {
                        migration_rate = migration_rate * HumanPopPrms->starve_scalar;
                    }
                    out_migration = migration_rate * Settlements[this_city].pop_segments[ethnic_grp][age_grp];     // migration out of model domain
                    in_migration = HumanPopPrms->in_migration[ethnic_grp][age_grp] * HumanPopPrms->econ_multiplier;  // migration in from outside of model domain
            
                }
                if (!age_grp)
                    additions = this_birthrate;
                else
                    additions = Settlements[this_city].pop_segments[ethnic_grp][age_grp - 1] * prop_aging;
                
                pop_change = additions - death_rate - migration_rate * Settlements[this_city].pop_segments[ethnic_grp][age_grp] + in_migration;
                Settlements[this_city].pop_segments[ethnic_grp][age_grp] += pop_change;
                Settlements[this_city].population += Settlements[this_city].pop_segments[ethnic_grp][age_grp];
                Settlements[this_city].tot_out_migration += out_migration;
                new_in_town += in_migration;
                HumanPopPrms->tot_population[ethnic_grp] += Settlements[this_city].pop_segments[ethnic_grp][age_grp];
                Settlements[this_city].ethnic_pop[ethnic_grp] += Settlements[this_city].pop_segments[ethnic_grp][age_grp];
            }
        }
        overall_population += Settlements[this_city].population;
        if( Settlements[this_city].population > HumanPopPrms->urban_thresh )
            old_urban_pop += Settlements[this_city].population;
        
        if (Settlements[this_city].population > 0.0) {
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].pop_segments[ethnic_grp][age_grp] / Settlements[this_city].population;
                }
            }
        }
        
        // Lose long term unemployed
        tot_unemployment = 0.0;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            tot_unemployment += Settlements[this_city].job[njobs].unemployed;
        }
        rel_unemployed = 0.0;
        if (Settlements[this_city].population > 0.0) {
            rel_unemployed = tot_unemployment / Settlements[this_city].population;
        }
        unemployed_migration = 0.0;
        those_leaving = 0.0;
        if (rel_unemployed > HumanPopPrms->max_unemployment) {    // Allow for differential exit rates for the different ethnic groups
            unemployed_migration = Settlements[this_city].pop_prop[ethnic_grp] * tot_unemployment * HumanPopPrms->max_unemployed_mig_rate[ethnic_grp];
            for (age_grp =  HumanPopPrms->age_mat; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                
                if(!unemployed_migration)
                    break;
                
                if (age_grp < bm->K_max_num_human_ages - 1)
                    this_unemployed_migration = drandom(0.0, unemployed_migration);
                else
                    this_unemployed_migration = unemployed_migration;

                Settlements[this_city].pop_segments[ethnic_grp][age_grp] -= this_unemployed_migration;
                those_leaving += this_unemployed_migration;
                Settlements[this_city].tot_out_migration += this_unemployed_migration;
                unemployed_migration -= this_unemployed_migration;
                if (unemployed_migration < 0.0)
                    unemployed_migration = 0.0;
            }
        }
        rel_unemployed = those_leaving / tot_unemployment;
        tot_unemployment = 0.0;
        Settlements[this_city].tot_employed = 0.0;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            Settlements[this_city].job[njobs].unemployed *= (1.0 - rel_unemployed);
            tot_unemployment += Settlements[this_city].job[njobs].unemployed;
            Settlements[this_city].tot_employed += Settlements[this_city].job[njobs].employed;
        }
        Settlements[this_city].tot_unemployment_to_fill = tot_unemployment;
        
        // See who leaves
        people_leaving = Settlements[this_city].tot_out_migration - unemployed_migration;   // as already sorted unemployed_migration above
        if (HumanPopPrms->flag_stochastic) {
            rand_element = drandom(0.0, 2.0);       // Making the unemployed_migration more stochastic
            people_leaving *= rand_element;
        }

        if (people_leaving > 0.0) {
            see_who_leaves( bm, this_city, llogfp, people_leaving );
        }
                 
        // Deal with migrant workers and families
        if (new_in_town < 0.0)
            new_in_town = 0.0;
        if (new_in_town > 0.0)
            allocate_jobs( bm, this_city, llogfp, new_in_town );
                 
        // Get ready for urban sprawl - for now once over crowded assume pro-rata sprawl
        if ( Settlements[this_city].population > HumanPopPrms->max_pop_density ) {
            old_pop = Settlements[this_city].population;
            this_estab_pop = old_pop - HumanPopPrms->max_pop_density;
            ethnic_grp = bm->K_max_num_ethnic_groups;
            HumanPopPrms->estab_pop[ethnic_grp] += this_estab_pop;
            ethnic_skew = 1.0;
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                if (HumanPopPrms->flag_stochastic) {
                    ethnic_skew = drandom(0.0, 2.0) + HumanPopPrms->sprawl_skew;
                }
                HumanPopPrms->estab_pop[ethnic_grp] += (this_estab_pop * Settlements[this_city].pop_prop[ethnic_grp] * ethnic_skew);
            }
            scale_members = this_estab_pop / old_pop;
            
        // Update other settlement to update its stats
            Settlements[this_city].population *= scale_members;
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    Settlements[this_city].pop_segments[ethnic_grp][age_grp] *= scale_members;
                }
            }
                  
        // Get population to transfer
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                HumanPopPrms->PopToMove[njobs][jobless_id] = scale_members * Settlements[this_city].job[njobs].unemployed;
                HumanPopPrms->PopToMove[njobs][employed_id] = scale_members * Settlements[this_city].job[njobs].employed;
            }
            nops = IndustryArray[njobs].num_operators[this_city];
            for (nt = 0; nt < nops; nt++) {
                IndustryArray[njobs].operations[this_city][nt].crew *= (1.0 - scale_members);
            }
            
         // Create new city
            b = Settlements[this_city].box_id;
            do_sprawl( bm, b, llogfp );
        }
    }

    // some overall values
    prop_urban_step = bm->humandt * HumanPopPrms->tot_prop_urban_inc / bm->tstop;
    HumanPopPrms->prop_urban += prop_urban_step;
    if( HumanPopPrms->flag_ethnic_migration )
        new_urban_pop += HumanPopPrms->prop_urban * HumanPopPrms->tot_population[mig_ethnic_group];
    else
        new_urban_pop = HumanPopPrms->prop_urban * overall_population;
    new_rural_migrants = new_urban_pop - old_urban_pop;
    if (new_rural_migrants < 0.0)
        new_rural_migrants = 0.0;
    new_rural_migrants = ceil(new_rural_migrants);
    
    /* Find new workers - either migrants or newly trained */
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        // Migration in/out of domain plus between settlements (especially rural/small -> large) dictated by changing proportion of population being rural
        // Start with rural -> urban migration
        if (new_rural_migrants > 0.0) {
            new_in_town = floor(drandom(0.0,new_rural_migrants));
            pop_to_allocate = new_in_town;
            new_rural_migrants -= new_in_town;
            Settlements[this_city].population += new_in_town;
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                for (age_grp =  HumanPopPrms->age_mat; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    if(( Settlements[this_city].pop_segments[ethnic_grp][age_grp] > 0.0) && pop_to_allocate ){
                        // Add new immigrants tot population tally
                        if (ethnic_grp < (bm->K_max_num_ethnic_groups - 1))
                            step1 = floor(drandom(0.0,pop_to_allocate));
                        else
                            step1 = pop_to_allocate;
                        Settlements[this_city].pop_segments[ethnic_grp][age_grp] += step1;
                        Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].pop_segments[ethnic_grp][age_grp] / Settlements[this_city].population;
                        pop_to_allocate -= step1;
                        if (pop_to_allocate < 0.0)
                            pop_to_allocate = 0.0;
                    }
                }
            }
            allocate_jobs( bm, this_city, llogfp, new_in_town );
        }
        // Educate general populace into skilled workers
        comm_id = HumanPopPrms->community_id;
        general_community = Settlements[this_city].job[comm_id].unemployed;
        finished_training = drandom(0.0, HumanPopPrms->prop_maturing);
        new_in_town = ceil(finished_training * general_community);
        Settlements[this_city].job[comm_id].unemployed -= new_in_town;
        if( Settlements[this_city].job[comm_id].unemployed < 0.0 )
            Settlements[this_city].job[comm_id].unemployed = 0.0;
        allocate_jobs( bm, this_city, llogfp, new_in_town );
    }

    // Sanity check on the settlement scale
    //sort_over_pop(bm, llogfp);

    // Get final overall values
    HumanPopPrms->overall_tot_population = 0.0;
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        HumanPopPrms->overall_tot_population += HumanPopPrms->tot_population[ethnic_grp];
    }


    // Update relative employment per sector
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        IndustryArray[njobs].tot_employed = 0.0;
        IndustryArray[njobs].tot_unemployed = 0.0;
        
        for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
            IndustryArray[njobs].tot_unemployed += Settlements[this_city].job[njobs].unemployed;
            IndustryArray[njobs].tot_employed += Settlements[this_city].job[njobs].employed;
        }

        IndustryArray[njobs].tot_rel_employment = IndustryArray[njobs].tot_employed / (IndustryArray[njobs].tot_employed + IndustryArray[njobs].tot_unemployed);
    }


}

/*
 * \brief Do urban sprawl
 *
 */
void do_sprawl( MSEBoxModel *bm, int b, FILE *llogfp ) {
    int chkbox, nb, ethnic_grp, other_city, njobs;
    double min_pop = MAXDOUBLE;
    int village_id = -1;
    
    for (chkbox = 0; chkbox < bm->boxes[b].nconn; chkbox++) {
        nb = bm->boxes[b].ibox[chkbox];
        if (bm->boxes[nb].land.urban == FALSE) {
            bm->boxes[nb].land.new_city = TRUE;
            other_city = bm->K_max_active_cities;
            bm->K_max_active_cities++;
            bm->boxes[nb].land.city_id = other_city;
            Settlements[other_city].population = 0.0;
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                Settlements[other_city].population += HumanPopPrms->estab_pop[ethnic_grp];
            }
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                Settlements[other_city].transfer_pop[njobs][employed_id] = HumanPopPrms->PopToMove[njobs][employed_id];
                Settlements[other_city].transfer_pop[njobs][jobless_id] = HumanPopPrms->PopToMove[njobs][jobless_id];
            }
        } else {
            other_city = bm->boxes[nb].land.city_id;
            if (Settlements[other_city].population < min_pop) {
                min_pop = Settlements[other_city].population;
                village_id = other_city;
            }

        }
    }
    
    // If not a new city then just migrate the excess using transfer_pop
    if(village_id > -1) {
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            Settlements[village_id].transfer_pop[njobs][employed_id] = HumanPopPrms->PopToMove[njobs][employed_id];
            Settlements[village_id].transfer_pop[njobs][jobless_id] = HumanPopPrms->PopToMove[njobs][jobless_id];
        }
    }

    return;
}


/*
 * \brief Allocate job seekers to the different sectors
 *
 */
void allocate_jobs( MSEBoxModel *bm, int this_city, FILE *llogfp, double new_in_town ) {
    double step1, prop_family, type_check, job_seekers, sum_prop, tot_adds, this_add;
    double positions_avail, p_job, cum_p_job, jobs_assigned, this_extended_family;
    int comm_id = HumanPopPrms->community_id;
    int done_it, ethnic_grp, nj_filled, njobs, nj, nnj, new_job_sector, new_id, age_grp;
    
    if (verbose > 3)
        printf("Allocating jobs\n");

    step1 = 1.0 - 1.0 / HumanPopPrms->avg_family_size;
    prop_family = drandom(0.0, step1);
    extended_family = new_in_town * prop_family;
    job_seekers = new_in_town - extended_family;
    if ( job_seekers < 0.0 )
        job_seekers = 0.0;
    new_in_town -= extended_family;
    
    // Add on the extended family
    Settlements[this_city].job[comm_id].unemployed += extended_family;
    type_check = drandom(0.0, 1.0);
    done_it = 0;
    ethnic_grp = 0;
    while ((done_it < 1) && (ethnic_grp < bm->K_max_num_ethnic_groups)){
        sum_prop = Settlements[this_city].pop_prop[ethnic_grp];
        if (sum_prop > type_check) {
            done_it = 1;
        }
        ethnic_grp++;
    }
    if (ethnic_grp >= bm->K_max_num_ethnic_groups)
        ethnic_grp = bm->K_max_num_ethnic_groups - 1;
    for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
        this_extended_family = floor(drandom(0.0, extended_family));
        Settlements[this_city].pop_segments[ethnic_grp][age_grp] += this_extended_family;
    }
    Settlements[this_city].population += extended_family;
    for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
        Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].pop_segments[ethnic_grp][age_grp] / Settlements[this_city].population;
    }

    // Allocate to a new job - if none available just all add to community member pool
    if ( Settlements[this_city].tot_jobs_avail <= 0.0 ) {
        Settlements[this_city].job[comm_id].unemployed += job_seekers;
        new_in_town = 0.0;
        job_seekers = 0.0;
    } else {
    /* Get job sector - just fill as many jobs as can in one step to speed things up
       Sort job list and assign appropriately - hopefully current
       sort steps aren't slower than repeated calls */
        
        while (job_seekers > 0.0) {
            // Create list of jobs
            Util_Init_1D_Double(local_adds,  bm->K_max_num_occupations, 0.0);
            nj_filled = 0;
            tot_adds = 0.0;
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                this_add = Settlements[this_city].job_adds[njobs];
                tot_adds += this_add;
            
                if (this_add > 0) {
                    if (!nj_filled) {
                        local_adds[0] = this_add;
                        local_addindex[0] = njobs;
                        nj_filled = 1;
                    } else {
                        // Sort based on descending (find spot in the list and shuffle the rest out of the way)
                        for (nj = 0; nj < nj_filled; nj++) {
                            if (this_add > local_adds[nj]) {
                                for (nnj = nj; nnj < nj_filled; nnj++) {
                                    local_adds[nnj+1] = local_adds[nnj];
                                    local_addindex[nnj+1] = local_addindex[nnj];
                                }
                                local_adds[nj] = this_add;
                                local_addindex[nj] = njobs;
                                nj_filled++;
                                break;
                            }
                        }
                    }
                }
            }
    
            new_job_sector = -1;
            if ( HumanPopPrms->flag_stochastic ) {
                // Assign migrants individually - this could be slow
                positions_avail = 1.0;
                p_job = drandom(0.0,1.0);
                cum_p_job = 0.0;
                if (tot_adds <= 1.0) {
                    nj_filled = 0;  // As don't want the loop to occur and new_job_sector remains as -1 so exit the while loop
                }
                for (nj = 0; nj < nj_filled; nj++) {
                    cum_p_job += local_adds[nj] / tot_adds;
                    if ( p_job < cum_p_job) {
                        new_job_sector = local_addindex[nj];
                        local_addindex[nj] -= 1.0;
                        tot_adds -= 1.0;
                        if (local_addindex[nj] <= 0.0) {
                            // Resort necessary - shuffle everything up a step to fill the hole and reduce nj_filled accordingly
                            for (njobs = nj; njobs < nj_filled-1; njobs++) {
                                local_adds[njobs] = local_adds[njobs+1];
                                local_addindex[njobs] = local_addindex[njobs+1];
                            }
                            nj_filled--;
                        }
                        break;
                    }
                }
            } else {
                // Assign clumps of migrants to the same job
                new_id = (int)(floor(drandom(0.0,nj_filled)));  // get ID to check
                new_job_sector = local_addindex[new_id];        // get matching sector ID
                positions_avail = Settlements[this_city].job_adds[new_job_sector];  // get actual jobs available as total from this sector
            }
            
            if (new_job_sector > -1) {
                jobs_assigned = 0.0;
                if( positions_avail < job_seekers ) {
                    Settlements[this_city].job_adds[new_job_sector] = 0.0;
                    jobs_assigned = positions_avail;
                } else {
                    Settlements[this_city].job_adds[new_job_sector] -= job_seekers;
                    jobs_assigned = job_seekers;
                }
                Settlements[this_city].population += jobs_assigned;
                Settlements[this_city].job[new_job_sector].employed += jobs_assigned;
                Settlements[this_city].tot_jobs_avail -= jobs_assigned;
                job_seekers -= jobs_assigned;
            } else {
                job_seekers = 0.0;
            }
        
            if (job_seekers < 1.0)
                job_seekers = 0.0;    // otherwise get caught in small deciimal places
        }
    }
    
    return;
}

/*
 * \brief See who are the employed that leave
 *
 */
void see_who_leaves( MSEBoxModel *bm, int this_city, FILE *llogfp, double people_leaving ) {
    int num_iterations = 0;
    int comm_id = HumanPopPrms->community_id;
    int njobs, new_job_sector;
    double step1, prop_family, family_leaving, job_leavers, cum_p, this_check, jobs_assigned, tot_pop_to_alloc, this_alloc;

    if (verbose > 3 )
        printf("Dealing with migrants");

    while (people_leaving > 0.0){
        step1 = (1.0 - 1.0 / (HumanPopPrms->avg_family_size * HumanPopPrms->prop_family_travelling));
        prop_family = drandom(0.0, step1);
        if ( prop_family < 0.0)
            prop_family = 0.0;
        family_leaving = people_leaving * prop_family;
        job_leavers = people_leaving - family_leaving;
        if ( job_leavers < 0.0)
            job_leavers = 0.0;
        Settlements[this_city].job[comm_id].unemployed -= family_leaving;
        
        // Find who leaves - get job sector, if no unemployed leave a job (for a better offer presumably)
        
        if ( HumanPopPrms->flag_stochastic ) {
            // Work it out a job at a time - this coud be slow
            if ( Settlements[this_city].tot_unemployment_to_fill <= 0 ) {
                // Draw from the employed pool
                cum_p = 0.0;
                this_check = drandom(0.0,1.0);
                for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                    cum_p += Settlements[this_city].job[njobs].employed / Settlements[this_city].tot_employed;
                    if ( cum_p > this_check ) {
                        new_job_sector = njobs;
                        break;
                    }
                }
                Settlements[this_city].job[new_job_sector].employed -= 1.0;
                Settlements[this_city].tot_employed -= 1.0;
            }  else {
                // Draw from the unemployed pool
                cum_p = 0.0;
                this_check = drandom(0.0,1.0);
                for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                    cum_p += Settlements[this_city].job[njobs].unemployed / Settlements[this_city].tot_unemployment_to_fill;
                    if ( cum_p > this_check ) {
                        new_job_sector = njobs;
                        break;
                    }
                }
                Settlements[this_city].job[new_job_sector].unemployed -= 1.0;
                Settlements[this_city].tot_unemployment_to_fill -= 1.0;
            }
            Settlements[this_city].population -= 1.0;
            people_leaving -= 1.0;
        } else {
            // Just fill as many jobs as can in one step to speed things up
            new_job_sector = (int)(floor(drandom(0.0, 6.0)));
            jobs_assigned = 0.0;
            if ( Settlements[this_city].tot_unemployment_to_fill <= 0 ) {
                // Leave from employed pool
                if ( Settlements[this_city].job[new_job_sector].employed > job_leavers) {
                    Settlements[this_city].job[new_job_sector].employed -= job_leavers;
                    jobs_assigned = job_leavers;
                } else {
                    jobs_assigned = Settlements[this_city].job[new_job_sector].employed;
                    Settlements[this_city].job[new_job_sector].employed = 0.0;
                }
                Settlements[this_city].population -= jobs_assigned;
            } else {
                // Leave from unemployed pool
                if ( Settlements[this_city].job[new_job_sector].unemployed > job_leavers) {
                    Settlements[this_city].job[new_job_sector].unemployed -= job_leavers;
                    jobs_assigned = job_leavers;
                } else {
                    jobs_assigned = Settlements[this_city].job[new_job_sector].unemployed;
                    Settlements[this_city].job[new_job_sector].employed = 0.0;
                }
                Settlements[this_city].population -= jobs_assigned;
            }
            Settlements[this_city].tot_unemployment_to_fill -= jobs_assigned;
            people_leaving -= jobs_assigned;
        }
        
        // Can't wait around forever so allocate proportionally
        if (num_iterations > HumanPopPrms->max_iterations ) {
            tot_pop_to_alloc = 0.0;
            this_alloc = 0.0;
            Settlements[this_city].drifters = 0.0;
            Settlements[this_city].population -= people_leaving;
            if (Settlements[this_city].tot_unemployment_to_fill < people_leaving ) {
                Settlements[this_city].drifters = people_leaving - Settlements[this_city].tot_unemployment_to_fill;
                tot_pop_to_alloc = 0.0;
                // All unemployed leave
                for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                    Settlements[this_city].job[njobs].unemployed = 0.0;
                    tot_pop_to_alloc += Settlements[this_city].job[njobs].employed;
                }
                
                // Rest from employed - do it proportionally
                if (tot_pop_to_alloc > 0.0) {
                    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                        this_alloc = Settlements[this_city].drifters * (Settlements[this_city].job[njobs].employed) / tot_pop_to_alloc;
                        Settlements[this_city].job[njobs].employed -= this_alloc;
                    }
                }
            } else {
                // All from un-employed - do it proportionally
                Settlements[this_city].drifters = Settlements[this_city].tot_unemployment_to_fill;
                for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                    tot_pop_to_alloc += Settlements[this_city].job[njobs].unemployed;
                }
                if (tot_pop_to_alloc > 0.0) {
                    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                        this_alloc = Settlements[this_city].drifters * (Settlements[this_city].job[njobs].unemployed) / tot_pop_to_alloc;
                        Settlements[this_city].job[njobs].unemployed -= this_alloc;
                    }
                }
            }
            people_leaving = 0.0;
        }
        num_iterations++;
        if (people_leaving < 1.0)
            people_leaving = 0.0;  // otherwise get caught in small deciimal places
    }
    
    return;
}

/*
 * \brief Employment per sector - for each settlement see if local employment can support the labour force
 * Note: to minimise numbers of agents there are 2 of each human occupation per settlement
 * - one employed, one unemployed and members are shuffled between them as jobs turn over
 *
 */

void do_employment(MSEBoxModel *bm, FILE *llogfp) {
    int this_city, njobs, nops, nt, comm_id;
    double new_jobs, skilled_workers, max_active_occupations, this_jobs_avail, tot_skilled, num_employed, new_positions, job_diff, pop_diff;
    
    if (verbose > 2)
        printf("Do employment\n");
    
    HumanPopPrms->tot_unemployment = 0.0;
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        new_jobs = 0.0;
        skilled_workers = 0.0;
        
        // Deal with new jobs
        max_active_occupations = bm->K_max_num_occupations;
        if ( max_active_occupations > job_gen_commmunity_id )
            max_active_occupations = job_gen_commmunity_id;
        
        Settlements[this_city].tot_jobs_avail = 0.0;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            this_jobs_avail = 0.0;
            nops = IndustryArray[njobs].num_operators[this_city];
            for (nt = 0; nt < nops; nt++) {
                this_jobs_avail += IndustryArray[njobs].operations[this_city][nt].crew; // number of jobs in active businesses based on demand
            }
            tot_skilled = Settlements[this_city].job[njobs].employed + Settlements[this_city].job[njobs].unemployed;  // number of people with the skill
            num_employed = Settlements[this_city].job[njobs].employed;
            
            if ( this_jobs_avail >  num_employed ) {
                // More employment occurs
                if ( this_jobs_avail > tot_skilled ) {  // Compared all that have the skill need to cap who can be employed
                    Settlements[this_city].job[njobs].employed += Settlements[this_city].job[njobs].unemployed;
                    Settlements[this_city].job[njobs].unemployed = 0.0;
                    new_positions = this_jobs_avail - tot_skilled;
                    Settlements[this_city].job_adds[njobs] = new_positions;
                    Settlements[this_city].tot_jobs_avail += new_positions;
                    new_jobs += new_positions;  // ; total number of jobs  (to drive migration)
                } else {
                    job_diff = this_jobs_avail - num_employed; // Simple draw from unemployment pool
                    Settlements[this_city].job[njobs].employed += job_diff;
                    Settlements[this_city].job[njobs].unemployed -= job_diff;
                }
            } else {
                // Jobs lost
                job_diff = num_employed - this_jobs_avail;
                Settlements[this_city].job[njobs].employed -= job_diff;
                Settlements[this_city].job[njobs].unemployed += job_diff;
            }
            HumanPopPrms->tot_unemployment += Settlements[this_city].job[njobs].unemployed;
            skilled_workers += tot_skilled;
            
            // Sanity check
            if ( Settlements[this_city].job[njobs].employed < 0.0 )
                Settlements[this_city].job[njobs].employed = 0.0;
            if ( Settlements[this_city].job[njobs].unemployed < 0.0 )
                Settlements[this_city].job[njobs].unemployed = 0.0;
        }
        
        // Find other community members - those without skills
        comm_id = HumanPopPrms->community_id;
        pop_diff = (Settlements[this_city].population - skilled_workers);
        Settlements[this_city].job[comm_id].unemployed = pop_diff;
    }
    
    return;
}


/*
 * \brief Sort out if population in turtles in cellular automata get out of whack
 *
 */
void sort_over_pop(MSEBoxModel *bm, FILE *llogfp) {
    int this_city, njobs, comm_id, ethnic_grp, age_grp;
    double local_listed_pop, diff, pop_scalar;
    
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        // Check if a difference exists
        local_listed_pop = 0.0;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            local_listed_pop += Settlements[this_city].job[njobs].employed;
            local_listed_pop += Settlements[this_city].job[njobs].unemployed;
        }
        comm_id = HumanPopPrms->community_id;
        local_listed_pop += Settlements[this_city].job[comm_id].unemployed;
        diff = fabs(local_listed_pop - Settlements[this_city].population);
        if (diff > buffer_rounding){
            if( Settlements[this_city].population > 0.0 ) {
                pop_scalar = local_listed_pop / Settlements[this_city].population;
                for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                    for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                        Settlements[this_city].pop_segments[ethnic_grp][age_grp] *= pop_scalar;
                    }
                }
            } else {
                quit("Had a major population issue in city %d\n", this_city);
            }
        }
    
    }

    return;
}

/*
 * \brief Check out whether resident workers match the employed list
 *
 * Also allow new live_local to be split into temporary and permanent residents 
 * to reflect the phenomenon of peak housing demand flowing away as trough 
 * in construction occurs (also the kind of housing for temporary is different
 * to permanents - reflected in rentals and tourist accommodation (later matches
 * rentals during that construction period). 
 *
 * Track demand for rental vs permanent housing (and investment) and account for 
 * operational phase vs construction phase.
 *
 */
void check_residency(MSEBoxModel *bm, int indust_id, double live_local, int this_city) {
    double diff = 0.0;
    double new_entrants = 0.0;
    int ethnic_grp, age_grp;
    double resident_pop, current_residents, new_fifo; 
    //double current_fifo;
    double construct_scalar = 1.0;
    
    if (Settlements[this_city].construct[indust_id]) {
        construct_scalar = TerrestrialPrms.construct_job_scalar;
    }
    
    // Deal with residents
    resident_pop = IndustryArray[indust_id].prop_bed_per_region[this_city] * live_local * construct_scalar;
    current_residents = Settlements[this_city].job[indust_id].employed;
    if (current_residents > resident_pop) {
        diff = current_residents - resident_pop;
        Settlements[this_city].job[indust_id].employed -= diff;
        Settlements[this_city].job[indust_id].unemployed += diff;
    }
    if (current_residents < resident_pop) {
        diff = resident_pop - current_residents;
        if ( Settlements[this_city].job[indust_id].unemployed < diff ) {
            new_entrants = diff - Settlements[this_city].job[indust_id].unemployed;
            Settlements[this_city].job[indust_id].unemployed = 0.0;
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    Settlements[this_city].pop_segments[ethnic_grp][age_grp] += new_entrants * Settlements[this_city].pop_prop[ethnic_grp];
                }
            }
            Settlements[this_city].population += new_entrants;
        } else {
            Settlements[this_city].job[indust_id].unemployed -= diff;
        }
        Settlements[this_city].job[indust_id].employed += diff;
    }
        
    // Deal with fly-in-fly-out workers (fifo)
    //current_fifo = Settlements[this_city].job[indust_id].fifo;
    new_fifo = live_local - resident_pop;
    Settlements[this_city].job[indust_id].fifo = new_fifo;
        
    if (new_fifo > IndustryArray[indust_id].dorm_beds[this_city]){
        IndustryArray[indust_id].rent_beds[this_city] = new_fifo - IndustryArray[indust_id].dorm_beds[this_city];
    } else {
        IndustryArray[indust_id].rent_beds[this_city] = 0.0;
    }
    
    return;
}
/******************************************************************************************************************************************************/
/*
 * Land use mapping - macro economy based
 *
 *****************************************************************************/

/*
 * \brief Do ranking and transition to new state
 * then in following routines actually do the economic, manufacturing etc associated with that land use
 * this assumes prob_transition (stochastic_scalar * road_accessibility * suitability * zoning * neighbour_influence)
 * which is calculated in set_suitabilities
 *
 * Order of checking in code indicates imperative
 *  with order checked:
 *  (1) aquaculture (as doesn't compete with other "land uses" really), also num-fisheries
 *  (2) urban
 *  (3) mangrove (as nature can't be resisted in this case - aquaculture can over rule it but nothing else land use wise except perhaps urban)
 *  (4) plantation (legacy of first use in Borneo, where it was a major new use - and government controlled)
 *  (5) crop - and num_farms simultaneously
 *  (6) tourism/mining/other - as don't preclude other uses
 *  (7) anything left over gets to be native forest - and num-forestry accordingly
 *
 * Rank cells based on suitabilities and then look for transitions
 * then working from max to min likelihood of transition convert x cells worth
 * (where x is the number of new cells of type y based on external econ demand)
 * 
 * Also note that tot_num_farming on land boxes is not currently needed as covered by num_crop instead.
 */
void do_use_transition(MSEBoxModel *bm, FILE *llogfp) {
    int num_aquacult = 0;
    int num_urban = 0;
    int num_crop = 0;
    int num_plantation = 0;
    int num_forest = 0;
    int tour_id = TerrestrialPrms.IndustryIds[job_tourism_id];
    int nu, b, nf, sp, this_city;
    //double urban_demand;
    double stochastic_scalar, step1, step2, num_new_op, time_diff;
    int tot_num_tourism = 0;
    int tot_num_mining = 0;
    int tot_num_forestry = 0;
    int tot_num_other = 0;
    int tot_num_fisheries = 0;
    int check_this_box, this_start, inu;
                                       
    if ( verbose > 2 )
        printf("Do use mapping\n");
    
    // Find demand (originally based on tot-sector-demand, but switched to cells_required as allocating cells in reality
    // Industry values stored in HumanPopPrms->IndustryDemand[industry_type_id]
    //urban_demand = HumanPopPrms->tot_population_orig * ( HumanPopPrms->overall_tot_population / HumanPopPrms->max_pop_density);
   
    // Re-initialise
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        SuitabilityArray->current_use[nu] = 0;
    }
    
    // Retransition check
    for ( b = 0; b < bm->nbox; b++ ) {
        bm->boxes[b].land.transition_done = 0;
        bm->boxes[b].land.reforest = 0;
   
    // Check how many cells of each type needed and if enough of that already exist
        num_aquacult += bm->boxes[b].land.num_pens;
        if (bm->boxes[b].land.urban == TRUE)
            num_urban++;
        if (bm->boxes[b].land.forest_state == crop_state_id)
            num_crop++;
        if (bm->boxes[b].land.forest_state == plantation_state_id)
            num_plantation++;
        if ((bm->boxes[b].land.forest_state == shrub_state_id) || (bm->boxes[b].land.forest_state == tree_state_id))
            num_forest++;

        tot_num_tourism += bm->boxes[b].land.num_tourism_present;        // As recorded at place of activities/resorts
        tot_num_mining += bm->boxes[b].land.num_mine_present;            // Assume terrestrial mining for now
        tot_num_forestry += bm->boxes[b].land.num_forestry;
        tot_num_other += bm->boxes[b].land.num_service_present;
        // For fisheries look at effort or fishing mortality applied - as recorded at place of activities/port
        for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
            for (nf = 0; nf < bm->K_num_fisheries; nf++) {
                if (bm->SP_FISHERYprms[sp][nf][flagF_id] > 0.0) {        // Fishing mortality based case
                    tot_num_fisheries += 1.0 - bm->MPA[b][nf];
                } else { // Effort based case
                    tot_num_fisheries += bm->Effort[b][nf];
                }
            }
        }
    }
    // Assign thresholds
    SuitabilityArray->current_use[land_aquaculture_id] = num_aquacult;
    SuitabilityArray->current_use[land_crop_id] = num_crop;
    SuitabilityArray->current_use[land_plantation_id] = num_plantation;
    SuitabilityArray->current_use[land_forest_id] = tot_num_forestry;
    SuitabilityArray->current_use[land_tourism_id] = tot_num_tourism;
    SuitabilityArray->current_use[land_urban_id] = num_urban;
    SuitabilityArray->current_use[land_mining_id] = tot_num_mining;
    SuitabilityArray->current_use[land_services_id] = tot_num_other;
    SuitabilityArray->current_use[land_fish_id] = tot_num_fisheries;
    
    // Update tourism infrastructure investment
    if (SuitabilityArray->current_use[land_tourism_id] < SuitabilityArray->suit_demand[land_tourism_id]) {
        IndustryArray[tour_id].params[infrastructure_invest_id] = IndustryArray[tour_id].params[infrastruct_invest_orig_id];
    } else {
        IndustryArray[tour_id].params[infrastructure_invest_id] = 0.0;
    }
    
    // Rank and assign each use type
    if (SuitabilityArray->sort_by_price)
        this_start = 0;
    else
        this_start = land_forest_id;
        
    for ( inu = this_start; inu < tot_num_land_uses; inu++ ) {
        if (SuitabilityArray->sort_by_price)
            nu = SuitabilityArray->suit_sortid[inu];
        else
            nu = inu;
        
        sort_1darray_descending(SuitabilityArray->suitability[nu], bm->nbox);
        // Running over the boxes ordered in descending order based on suitability for this land use test for transition
        // Theoretically should allocate native forests too - but will they just "grow"?
        for ( b = 0; b < bm->nbox; b++ ) {
            check_this_box = 0;
            
            // First check to see if construction over
            time_diff = bm->dayt - Settlements[this_city].construct_start[nu];
            this_city = bm->boxes[b].land.city_id;
            if (Settlements[this_city].construct[nu] && (time_diff > IndustryArray[nu].params[construct_period_id])) {
                Settlements[this_city].construct[nu] = 0;
            }
            
            switch ( nu ) {
                case land_aquaculture_id:
                    if ((bm->boxes[b].land.coastal == TRUE) || ( bm->boxes[b].type != LAND ))
                        check_this_box = 1;
                    break;
                case land_urban_id:
                case land_plantation_id:
                case land_crop_id:
                case land_forest_id:
                case land_tourism_id:
                case land_mining_id:
                case land_services_id:
                    if ( bm->boxes[b].type == LAND )
                        check_this_box = 1;
                    break;
                case land_fish_id:
                    check_this_box = 0;  // As fisheries handled in another way
                    break;
                case land_port_id:
                    if (bm->boxes[b].land.coastal == TRUE)
                        check_this_box = 1;
                    break;
             }
            
            if ( !check_this_box )  // Don't check this box so skip ahead
                continue;
            
            if (( SuitabilityArray->current_use[nu] < SuitabilityArray->suit_demand[nu]) && (bm->boxes[b].land.transition_done < 1)) {
                stochastic_scalar = drandom(0.0,1.0);
                if (stochastic_scalar < SuitabilityArray->suitability[nu][b]) {
                    SuitabilityArray->current_use[nu] += 1;
                    bm->boxes[b].land.transition_done = 1;
                    
                    if (IndustryArray[nu].params[construct_alloc_id]) {
                        Settlements[this_city].construct[nu] = 1;
                        Settlements[this_city].construct_start[nu] = bm->dayt;
                        IndustryArray[nu].params[construct_alloc_id] -= 1.0;
                    }
                    
                    switch ( nu ) {
                        case land_aquaculture_id:
                            bm->boxes[b].land.num_pens += 1;
                            bm->boxes[b].land.aquacult_present = TRUE;
                            break;
                        case land_urban_id:
                            bm->boxes[b].land.urban = TRUE;
                            break;
                        case land_plantation_id:
                            bm->boxes[b].land.forest_state = plantation_state_id;
                            break;
                        case land_crop_id:
                            bm->boxes[b].land.forest_state = crop_state_id;
                            bm->boxes[b].land.num_farms += 1;
                            bm->boxes[b].land.is_crop = 1;
                            break;
                        case land_tourism_id:
                            step1 = ceil(SuitabilityArray->suit_demand[nu] - SuitabilityArray->current_use[nu]);
                            if (step1 < 1.0)
                                step1 = 1.0;
                            num_new_op = drandom(0.0,step1);
                            bm->boxes[b].land.num_tourism_present += num_new_op;
                            step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                            if(step2 < 0)
                                step2 = 0;
                            SuitabilityArray->current_use[nu] += step2;
                            break;
                        case land_mining_id:
                            step1 = ceil(SuitabilityArray->suit_demand[nu] - SuitabilityArray->current_use[nu]);
                            if (step1 < 1.0)
                                step1 = 1.0;
                            num_new_op = drandom(0.0,step1);
                            bm->boxes[b].land.num_mine_present += num_new_op;
                            step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                            if(step2 < 0)
                                step2 = 0;
                            SuitabilityArray->current_use[nu] += step2;
                            break;
                        case land_services_id:
                            step1 = ceil(SuitabilityArray->suit_demand[nu] - SuitabilityArray->current_use[nu]);
                            if (step1 < 1.0)
                                step1 = 1.0;
                            num_new_op = drandom(0.0,step1);
                            bm->boxes[b].land.num_service_present += num_new_op;
                            step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                            if(step2 < 0)
                                step2 = 0;
                            SuitabilityArray->current_use[nu] += step2;
                            break;
                        case land_forest_id:
                            if ((bm->boxes[b].land.forest_state == shrub_state_id) || (bm->boxes[b].land.forest_state == tree_state_id)) {
                                step1 = ceil(SuitabilityArray->suit_demand[nu] - SuitabilityArray->current_use[nu]);
                                if (step1 < 1.0)
                                    step1 = 1.0;
                                num_new_op = drandom(0.0,step1);
                                bm->boxes[b].land.num_forestry += num_new_op;
                                step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                                if(step2 < 0)
                                    step2 = 0;
                                SuitabilityArray->current_use[nu] += step2;
                            } else {
                                // If not already a forest then do reforestation
                                bm->boxes[b].land.forest_state = shrub_state_id;
                                bm->boxes[b].land.reforest = 1;
                            }
                            
                            break;
                        case land_port_id:
                            if ((bm->boxes[b].land.coastal == TRUE) && (bm->boxes[b].land.road == TRUE) && (!bm->boxes[b].land.port_cover))
                                bm->boxes[b].land.port_cover = 0.01; // Initialise the build
                    }
                }
            }
        }
    }
   
   
    // Do degradation if demand < what's already present
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        
        if (nu == land_fish_id)  // Handled elsewhere
            continue;
        
        while ( SuitabilityArray->suit_demand[nu] < SuitabilityArray->current_use[nu]){
            b = (int)(floor(drandom(0.0, SuitabilityArray->num_suitable_boxes[nu])));
            SuitabilityArray->current_use[nu] -= 1;
            
            switch ( nu ) {
                case land_aquaculture_id:
                    bm->boxes[b].land.num_pens -= 1;
                    if (bm->boxes[b].land.num_pens <= 0)
                        bm->boxes[b].land.aquacult_present = FALSE;
                    break;
                case land_urban_id:
                    bm->boxes[b].land.urban = TRUE;
                    break;
                case land_plantation_id:
                    bm->boxes[b].land.forest_state = shrub_state_id;
                    break;
                case land_crop_id:
                    bm->boxes[b].land.forest_state = crop_state_id;
                    bm->boxes[b].land.num_farms -= 1;
                    if (bm->boxes[b].land.num_farms <= 0) {
                        bm->boxes[b].land.forest_state = no_vege_id;
                        bm->boxes[b].land.is_crop = 0;
                    }
                    break;
                case land_tourism_id:
                    bm->boxes[b].land.num_tourism_present -= 1;
                    break;
                case land_mining_id:
                    bm->boxes[b].land.num_mine_present -= 1;
                    break;
                case land_services_id:
                    bm->boxes[b].land.num_service_present -= 1;
                    break;
                case land_forest_id:
                    bm->boxes[b].land.num_forestry -= 1;
                    break;
                case land_fish_id:
                    break;
            }
        }
    }
    
    return;
}

/******************************************************************************************************************************************************/
/*
 * Terrestrial land use
 *
 *****************************************************************************/

/*
 * \brief Terrestrial habitat routines (e.g. growth in native forest_cover, succession and disturbance) - taken from/based on MayaSim)
 *
 */
   
void do_vegetation(MSEBoxModel *bm, int b, FILE *llogfp) {
    int neighbour_count, chkbox, nb, njobs;
    double npp_temp, npp_rain, this_disturb_rate_pop, real_disturb_rate, disturb_check, tot_damage_rate, forest_degrade;
    
    if(verbose > 2)
       printf("Do land use\n");
   
   // Primary production on land (non-wetland forests, crops and grasslands)
    if ( bm->boxes[b].type == LAND ) {
        npp_rain = TerrestrialPrms.npp_rain_const * ( 1 - exp( -1.0 * TerrestrialPrms.npp_rain_coefft * bm->boxes[b].rainfall));
        npp_temp = TerrestrialPrms.npp_temp_const / ( 1 + exp( TerrestrialPrms.npp_tempA - (TerrestrialPrms.npp_tempB * bm->boxes[b].land.temp)));
        if (npp_rain < npp_temp)
            bm->boxes[b].land.npp = npp_rain;
        else
            bm->boxes[b].land.npp = npp_temp;
        if ( bm->boxes[b].land.npp < TerrestrialPrms.npp_thresh )
            bm->boxes[b].land.npp = TerrestrialPrms.npp_thresh;
        bm->mean_npp += bm->boxes[b].land.npp;

   // Forest succession
        if (bm->boxes[b].land.forest_state == no_vege_id) {
            bm->boxes[b].land.forest_state = crop_state_id;  // naturally transition to grassland before trees re-establish
            bm->boxes[b].land.is_crop = 1;
        } else if( (bm->boxes[b].land.forest_state == crop_state_id) && (bm->boxes[b].land.crop_cover > 0.0)) {
            bm->boxes[b].land.succession_counter = 1;
        } else if ( bm->boxes[b].land.forest_state > 0 ) {
            // Forest cover
            bm->boxes[b].land.succession_counter += 1;
            bm->boxes[b].land.npp_multiplier = bm->boxes[b].land.npp / bm->mean_npp;
          
            // Catastrophic disturbance due to population actions or storms
            real_disturb_rate = 0.0;
            this_disturb_rate_pop = TerrestrialPrms.disturb_rate_pop * (bm->boxes[b].land.pop_gradient * 2.0 + 1.0 );
            if (real_disturb_rate < TerrestrialPrms.disturb_rate_climate) {
                real_disturb_rate = TerrestrialPrms.disturb_rate_climate;
            }
            if (real_disturb_rate < TerrestrialPrms.disturb_rate_pop) {
                real_disturb_rate = this_disturb_rate_pop;
            }
            disturb_check = drandom(0.0,100.0);
            if (disturb_check < real_disturb_rate) {
                if (bm->boxes[b].land.forest_state == shrub_state_id) {
                    bm->boxes[b].land.succession_counter = ceil( bm->boxes[b].land.succession_counter * (disturb_check / real_disturb_rate));
                }
                if ( bm->boxes[b].land.succession_counter < TerrestrialPrms.forest_state_change2 ) {
                    bm->boxes[b].land.forest_state = crop_state_id;
                    bm->boxes[b].land.crop_cover = bm->boxes[b].land.forest_cover;
                }
                if ( bm->boxes[b].land.forest_state == tree_state_id ) {
                    bm->boxes[b].land.succession_counter = ceil( bm->boxes[b].land.succession_counter * (disturb_check / real_disturb_rate));
                    if ( bm->boxes[b].land.succession_counter < TerrestrialPrms.forest_state_change3 ) {
                        bm->boxes[b].land.forest_state = tree_state_id;
                    }
                    if ( bm->boxes[b].land.succession_counter < TerrestrialPrms.forest_state_change2 ) {
                        bm->boxes[b].land.forest_state = crop_state_id;
                        bm->boxes[b].land.crop_cover = bm->boxes[b].land.forest_cover;
                    }
                }
        
            }
          
            // Do growth succession
            bm->boxes[b].land.plantation_cover = 0.0;
            if ((bm->boxes[b].land.forest_state == crop_state_id) && (TerrestrialPrms.forest_state_change2 <= bm->boxes[b].land.succession_counter * TerrestrialPrms.npp_multiplier)) {
                bm->boxes[b].land.forest_state = shrub_state_id;
                bm->boxes[b].land.forest_cover = bm->boxes[b].land.crop_cover;
                if (bm->boxes[b].land.forest_cover == 0.0) {
                    bm->boxes[b].land.forest_cover = TerrestrialPrms.min_forest_cover;
                }
                bm->boxes[b].land.succession_counter = TerrestrialPrms.forest_state_change2;
            }
            if (bm->boxes[b].land.forest_state > 1) {
                // Grow forest
                bm->boxes[b].land.forest_cover += ((1.0 - bm->boxes[b].land.forest_cover) * TerrestrialPrms.forest_growth_rate - TerrestrialPrms.forest_mort_rate) * bm->humandt;
                if (bm->boxes[b].land.forest_cover > 1.0)
                    bm->boxes[b].land.forest_cover = 1.0;
            } else {
                // Grow meadow instead - as distinct from crops
                bm->boxes[b].land.crop_cover = (TerrestrialPrms.ag_suit_npp * bm->boxes[b].land.npp / TerrestrialPrms.max_ag_suit);
            }
          
            // Older forests don't grow spatially just vertically - i.e. to later succession stage
            if ((bm->boxes[b].land.forest_state == shrub_state_id) && (TerrestrialPrms.forest_state_change3 <= bm->boxes[b].land.succession_counter * TerrestrialPrms.npp_multiplier )) {
                // Count neighbors with forest_state = tree_state_id
                neighbour_count = 0;
                for (chkbox = 0; chkbox < bm->boxes[b].nconn; chkbox++) {
                    nb = bm->boxes[b].ibox[chkbox];
                    if (bm->boxes[nb].land.forest_state == tree_state_id)
                        neighbour_count++;
                    }
                if( neighbour_count >= TerrestrialPrms.state3_num_neigh_thresh )
                    bm->boxes[b].land.forest_state = tree_state_id;
            }
            if (bm->boxes[b].land.forest_state == plantation_state_id) {
                bm->boxes[b].land.plantation_cover = bm->boxes[b].land.forest_cover;
            }
          
            // Damage due to tourism
            tot_damage_rate = 0.0;
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                tot_damage_rate += bm->boxes[b].land.damage_rate[njobs];
            }
            forest_degrade = tot_damage_rate * bm->humandt;
            bm->boxes[b].land.forest_cover -= forest_degrade;
            if (bm->boxes[b].land.forest_cover < 0.0){
                bm->boxes[b].land.forest_cover = 0.0;
                bm->boxes[nb].land.forest_state = no_vege_id;
            }
            bm->boxes[nb].land.succession_counter = floor( bm->boxes[nb].land.succession_counter - forest_degrade );
            if (bm->boxes[nb].land.succession_counter < 1)
                    bm->boxes[nb].land.succession_counter = 1;
        }
   
   // soil state
        if (bm->boxes[b].land.city_edgepatch == TRUE ) {
            bm->boxes[b].land.use_impact += TerrestrialPrms.soil_deg_rate;
        }
        if (bm->boxes[b].land.forest_state > 2) {
            bm->boxes[b].land.use_impact -= TerrestrialPrms.soil_regen_rate;
        }
        if (bm->boxes[b].land.use_impact < TerrestrialPrms.min_use_impact) {   // was 0.01
            bm->boxes[b].land.use_impact = TerrestrialPrms.min_use_impact;
        }
 
   // Calculate ecosystem services and flow values
        bm->boxes[b].land.flow = bm->boxes[b].rainfall * bm->boxes[b].land.flow_rate;
        bm->boxes[b].land.env_degrade = bm->boxes[b].land.pop_gradient * TerrestrialPrms.ecoservice_deg_factor;
        bm->boxes[b].land.water_value = TerrestrialPrms.water_value_param * bm->boxes[b].land.flow;
        bm->boxes[b].land.rain_value = bm->boxes[b].rainfall;
       
        /*
        if (bm->boxes[b].land.ecoservices_value > TerrestrialPrms.max_ecoservice_value) // was 200
            bm->boxes[b].land.ecoservices_value = TerrestrialPrms.max_ecoservice_value;
        if (bm->boxes[b].land.ecoservices_value < TerrestrialPrms.min_ecoservice_value)  // was 1
            bm->boxes[b].land.ecoservices_value = TerrestrialPrms.min_ecoservice_value ;
        */
        
    // Sanity check
        bm->boxes[b].land.forest_state = floor(bm->boxes[b].land.forest_state);
    }
   
    return;
   
}

/*
 * \brief Do agriculture
 *
 */
void do_farming(MSEBoxModel *bm, int b, FILE *llogfp) {
    int this_city = bm->boxes[b].land.city_id;
    int crop_id = TerrestrialPrms.IndustryIds[job_agricult_id];
    int logging_id = TerrestrialPrms.IndustryIds[job_forestry_id];
    double area_per_farmer = (1.0 / IndustryArray[crop_id].params[op_per_area_id]);
    int ethnic_grp = bm->K_max_num_ethnic_groups, nops;
    double farm_workers, live_local;
    //double this_flow;
    int nt;
    
    if (verbose > 2)
        printf("Do forestry and farming\n");
   
    // Eco-services
    bm->boxes[b].land.cropping_value = IndustryArray[crop_id].params[resource_price_id] * bm->boxes[b].land.ag_suit - bm->boxes[b].land.use_impact;
    bm->boxes[b].land.forest_value = IndustryArray[logging_id].params[resource_price_id] * (bm->boxes[b].land.forest_state - 1.0);
    bm->boxes[b].land.ecoservices_value = bm->boxes[b].land.cropping_value + bm->boxes[b].land.rain_value + bm->boxes[b].land.water_value + bm->boxes[b].land.forest_value - bm->boxes[b].land.env_degrade;
    Settlements[this_city].ecoserv_GDP[ethnic_grp] = bm->boxes[b].land.ecoservices_value * TerrestrialPrms.ecoserv_value;
    
    // Agriculture - need to tend crops so don't transition into forest
    // Get local farming population
    
    farm_workers = 0.0;
    nops = IndustryArray[crop_id].num_operators[this_city];
    for (nt = 0; nt < nops; nt++) {
        farm_workers += IndustryArray[crop_id].operations[this_city][nt].crew;
    }
    live_local = farm_workers * IndustryArray[crop_id].params[prop_localhousing_id];
    check_residency(bm, crop_id, live_local, this_city);
    bm->boxes[b].land.indust_profit[crop_id] = 0.0;
    
    if ( bm->boxes[b].land.is_crop == TRUE) {
        bm->boxes[b].land.forest_state = crop_state_id;
        bm->boxes[b].land.flow = bm->boxes[b].rainfall / 30.0; // Flow based on average daily rainfall
        //this_flow = bm->boxes[b].land.flow;   // TODO: Check this being used appropriately
        
        bm->boxes[b].land.ag_suit = bm->boxes[b].land.ag_suit_npp * bm->boxes[b].land.npp - TerrestrialPrms.ag_suit_slope * bm->boxes[b].land.slope - TerrestrialPrms.ag_suit_flow * bm->boxes[b].land.flow + bm->boxes[b].land.ag_soil_suit * bm->boxes[b].land.soil_prod - bm->boxes[b].land.use_impact;
        if (bm->boxes[b].land.ag_suit > TerrestrialPrms.max_ag_suit)
            bm->boxes[b].land.ag_suit = TerrestrialPrms.max_ag_suit;
        if ( bm->boxes[b].land.ag_suit < 0.0 )
            bm->boxes[b].land.ag_suit = 0.0;
        bm->boxes[b].land.crop_cover = (bm->boxes[b].land.ag_suit / TerrestrialPrms.max_ag_suit) * area_per_farmer * farm_workers / bm->boxes[b].area;
        if (bm->boxes[b].land.crop_cover > 1.0)
            bm->boxes[b].land.crop_cover = 1.0;
        bm->boxes[b].land.indust_prod[crop_id] = TerrestrialPrms.max_yield * bm->boxes[b].land.crop_cover * TerrestrialPrms.prop_land_harvested * ( 1.0 - TerrestrialPrms.processing_loss ) * (1.0 - TerrestrialPrms.origin_shift * ( exp(TerrestrialPrms.slope_yield * bm->boxes[b].land.ag_suit)));
        if (bm->boxes[b].land.indust_prod[crop_id] < 0.0)
            bm->boxes[b].land.indust_prod[crop_id] = 0.0;
        bm->boxes[b].land.indust_profit[crop_id] = bm->boxes[b].land.cropping_value * bm->boxes[b].land.indust_prod[crop_id] - IndustryArray[crop_id].params[infrastruct_cost_id];   // infrastruct_cost was called estab_cost before simplifcation of parameters
    } else {
        if ( bm->boxes[b].land.forest_state > 1 )
            bm->boxes[b].land.crop_cover = 0.0;
        bm->boxes[b].land.indust_prod[crop_id] = 0.0;
        bm->boxes[b].land.indust_profit[crop_id] = 0.0;
    }
    
    // Get emissions from land use
    bm->boxes[b].land.atm_emissions[crop_id] = bm->boxes[b].land.indust_prod[crop_id] * IndustryArray[crop_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[crop_id] = bm->boxes[b].land.indust_prod[crop_id] * IndustryArray[crop_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[crop_id] = bm->boxes[b].land.indust_prod[crop_id] * IndustryArray[crop_id].params[liquidwaste_rate_id];

    return;
}

/*
 * \brief Do forestry
 *
 */
void do_forestry(MSEBoxModel *bm, int b, FILE *llogfp) {
    int this_city = bm->boxes[b].land.city_id;
    int do_harvest = TRUE;
    int logging_id = TerrestrialPrms.IndustryIds[job_forestry_id];
    int treefarm_id = TerrestrialPrms.IndustryIds[job_plantation_id];
    int crop_id = TerrestrialPrms.IndustryIds[job_agricult_id];
    double forestry_workers = 0.0;
    int nops, nt, otherb, sp, sp_id, nc;
    double mangrove_cover, mangrove_biom, dist, blueC_footprint, harvest_check, harvest_area, needed_loggers, area_reduction, prod_per_area, live_local;
    double h_per_wood;
    //double old_cover;
    // mangrove_harvest;
    int forest_guild = bm->forest_guild_id;
    double marsh_biom = 0.0;
    
    if (bm->flag_explict_forest)
        h_per_wood = FunctGroupArray[forest_guild].speciesParams[harvest_per_area_wood_id];
    else
        h_per_wood = TerrestrialPrms.harvest_per_area_wood;

    // Forestry of native forests - only harvest if stage 3 (stage 2 immature)
    bm->boxes[b].land.indust_prod[logging_id] = 0.0;
    nops = IndustryArray[logging_id].num_operators[this_city];
    for (nt = 0; nt < nops; nt++) {
        forestry_workers += IndustryArray[logging_id].operations[this_city][nt].crew;
    }
    live_local = forestry_workers * IndustryArray[logging_id].params[prop_localhousing_id];
    check_residency(bm, logging_id, live_local, this_city);
    
    if ((bm->boxes[b].land.forest_state == tree_state_id) && (bm->boxes[b].land.forest_cover > 0.0)) {
        bm->boxes[b].land.blue_econ =  0.0;
        mangrove_cover = 0.0;
        mangrove_biom = 0.0;
        marsh_biom = 0.0;
        if(bm->containsMangroves) {
            for (otherb = 0; otherb < bm->nbox; otherb++) {
                dist = bm->Inter_Box_distance[b][otherb];
                if ( dist <= TerrestrialPrms.cruise_distance ){
                    for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
                        if (FunctGroupArray[sp].groupType == MANGROVES){
                            sp_id = (int)(FunctGroupArray[sp].speciesParams[mangroveID_id]);
                            for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                                mangrove_cover += MangrovePrm[sp_id].forest_cover[nc];
                                mangrove_biom += MangrovePrm[sp_id].forest_cover[nc] * FunctGroupArray[sp].speciesParams[mass_per_area_wood_id];
                            }
                        }
                        if (FunctGroupArray[sp].groupType == MARSHES){
                            for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                                sp_id = FunctGroupArray[sp].totNTracers[nc];
                                marsh_biom += bm->boxes[b].epi[sp_id];
                            }
                        }
                    }
                }
            }
            blueC_footprint = mangrove_biom / 1000000000.0;
            bm->boxes[b].land.blue_econ = blueC_footprint * TerrestrialPrms.C_value;
            bm->boxes[b].land.tot_mangrove_cover = mangrove_cover;
            bm->boxes[b].land.wetland_cover = bm->boxes[b].land.tot_mangrove_cover + marsh_biom;
        }
        
        //old_cover = bm->boxes[b].land.forest_cover;
        harvest_check =drandom(0.0,1.0);
        if (TerrestrialPrms.blue_econ_on == TRUE) {
            if ((bm->boxes[b].land.blue_econ / TerrestrialPrms.used_blue_econ_thresh) > 1.0) {
                harvest_check *= bm->boxes[b].land.blue_econ / TerrestrialPrms.used_blue_econ_opt;
                bm->boxes[b].land.foregone_logging += bm->boxes[b].land.blue_econ / TerrestrialPrms.used_blue_econ_opt;
            }
        }

        if (TerrestrialPrms.stochastic_harvest == TRUE) {
            if (harvest_check <= TerrestrialPrms.prop_harvest) {
                do_harvest = TRUE;
            } else {
                do_harvest = FALSE;
            }
        }
                      
        if (do_harvest == TRUE){
            harvest_area = bm->boxes[b].area;
            needed_loggers = IndustryArray[logging_id].params[op_per_area_id] * bm->boxes[b].area * bm->boxes[b].land.forest_cover;  // op_per_area = loggers_per_area before simplified parameters
            if ( forestry_workers >= needed_loggers ) {
                harvest_area = bm->boxes[b].area;
            } else {
                harvest_area = bm->boxes[b].area * forestry_workers / (needed_loggers + small_num);
            }
            area_reduction = harvest_area / bm->boxes[b].area;
            //mangrove_harvest = 0.0;
            bm->boxes[b].land.indust_prod[logging_id] = harvest_area * IndustryArray[logging_id].params[extraction_rate_id] * bm->boxes[b].land.forest_cover * TerrestrialPrms.rel_trunk_density;  // extraction_rate = harvest_per_area_wood before parameter simplification
            if ( TerrestrialPrms.selective_logging == FALSE) {
                bm->boxes[b].land.indust_profit[logging_id] = bm->boxes[b].land.indust_prod[logging_id] * IndustryArray[logging_id].params[resource_price_id] - IndustryArray[logging_id].params[cost_id] * bm->boxes[b].land.forest_cover;
                bm->boxes[b].land.forest_state = crop_state_id;
                bm->boxes[b].land.succession_counter = 1;
            } else {
                bm->boxes[b].land.indust_prod[logging_id] *= TerrestrialPrms.prop_selective;
                bm->boxes[b].land.indust_profit[logging_id] = IndustryArray[logging_id].params[resource_price_id] * bm->boxes[b].land.indust_prod[logging_id] - IndustryArray[logging_id].params[cost_id] * bm->boxes[b].land.forest_cover * TerrestrialPrms.prop_selective;
                bm->boxes[b].land.forest_state = shrub_state_id;
                area_reduction *= TerrestrialPrms.prop_selective;
                bm->boxes[b].land.succession_counter = TerrestrialPrms.forest_state_change2;
            }
            bm->boxes[b].land.forest_cover -= area_reduction;
            if (bm->boxes[b].land.forest_cover < 0.0)
                bm->boxes[b].land.forest_cover = 0.0;
            //mangrove_harvest = area_reduction;
        }
    }

    // Plantation forestry
    if ((bm->boxes[b].land.forest_state == plantation_state_id) && (bm->boxes[b].land.forest_cover > 0.0)) {
        bm->boxes[b].land.indust_prod[treefarm_id] = 0.0;
        if (TerrestrialPrms.non_lethal_harvest == TRUE ) {
            // Collecting rubber or palm oil
            if ( bm->boxes[b].land.forest_use_age > TerrestrialPrms.age_harvest ) {
                prod_per_area = TerrestrialPrms.min_prod_per_area + bm->boxes[b].land.forest_use_age * (TerrestrialPrms.max_prod_per_area - TerrestrialPrms.min_prod_per_area) / ( TerrestrialPrms.age_fully_mature - TerrestrialPrms.age_harvest + small_num);
                if (prod_per_area > TerrestrialPrms.max_prod_per_area)
                    prod_per_area = TerrestrialPrms.max_prod_per_area;
                bm->boxes[b].land.indust_prod[treefarm_id] = bm->boxes[b].area * prod_per_area * bm->boxes[b].land.forest_cover * TerrestrialPrms.processing_efficiency;
                bm->boxes[b].land.indust_profit[treefarm_id] = IndustryArray[treefarm_id].params[resource_price_id] * bm->boxes[b].land.indust_prod[treefarm_id] - IndustryArray[treefarm_id].params[cost_id] * bm->boxes[b].land.indust_prod[treefarm_id];
            }
        } else {
            // Logging plantations
            if ( bm->boxes[b].land.forest_use_age > TerrestrialPrms.age_harvest ) {
                bm->boxes[b].land.forest_use_age = 0;  // as all just cut down
                bm->boxes[b].land.indust_prod[treefarm_id] = bm->boxes[b].area * h_per_wood * bm->boxes[b].land.forest_cover * TerrestrialPrms.rel_trunk_density;
                bm->boxes[b].land.indust_profit[treefarm_id] = IndustryArray[treefarm_id].params[resource_price_id] * bm->boxes[b].land.indust_prod[treefarm_id] - IndustryArray[logging_id].params[cost_id] * bm->boxes[b].land.forest_cover;  // forestry cost not plantation as doing logging of plantation not oil production
                bm->boxes[b].land.forest_cover = 0.0;
                bm->boxes[b].land.plantation_cover = 0.0;

            }
        }
        bm->boxes[b].land.forest_use_age += bm->humandt;
    }
    
    // Save totals
    IndustryArray[logging_id].sector_prod += bm->boxes[b].land.indust_prod[logging_id];
    IndustryArray[logging_id].sector_profit += bm->boxes[b].land.indust_profit[logging_id];
    IndustryArray[treefarm_id].sector_prod += bm->boxes[b].land.indust_prod[treefarm_id];
    IndustryArray[treefarm_id].sector_profit += bm->boxes[b].land.indust_profit[treefarm_id];
    IndustryArray[crop_id].sector_prod += bm->boxes[b].land.indust_prod[crop_id];
    IndustryArray[crop_id].sector_profit += bm->boxes[b].land.indust_profit[crop_id];

    // Get emissions from land use
    bm->boxes[b].land.atm_emissions[logging_id] = bm->boxes[b].land.indust_prod[logging_id] * IndustryArray[logging_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[logging_id] = bm->boxes[b].land.indust_prod[logging_id] * IndustryArray[logging_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[logging_id] = bm->boxes[b].land.indust_prod[logging_id] * IndustryArray[logging_id].params[liquidwaste_rate_id];

    bm->boxes[b].land.atm_emissions[treefarm_id] = bm->boxes[b].land.indust_prod[treefarm_id] * IndustryArray[treefarm_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[treefarm_id] = bm->boxes[b].land.indust_prod[treefarm_id] * IndustryArray[treefarm_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[treefarm_id] = bm->boxes[b].land.indust_prod[treefarm_id] * IndustryArray[treefarm_id].params[liquidwaste_rate_id];

    return;
}

/*
 * \brief Do aquaculture (unless using explicit harvest model)
 *
 */

void do_logo_aquaculture(MSEBoxModel *bm, int b, FILE *llogfp) {
    int this_city = bm->boxes[b].land.city_id;
    int fishfarm_id = TerrestrialPrms.IndustryIds[job_aquacult_id];
    double orig_pens = bm->boxes[b].land.num_pens;
    double FFworkers, new_num_pens, pen_loss, step1, step2, this_pen_capacity, farmedfish_biomass, FFmort, FFstock, waste_gen, live_local;
    //double startff;
    int nops, nt, sp, k, nc, sn, rn, den, pid;
    int is_harvested;
    int ethnic_grp = HumanPopPrms->fishfarm_ethnic_id;
    double FFgrow = 0.0;
    
    if (!TerrestrialPrms.logo_aquaculture) {
        bm->boxes[b].land.num_pens = 0.0;  // So can be included in suitability calculations
        return;
    }
    if (bm->boxes[b].land.aquacult_present == FALSE) {
        bm->boxes[b].land.indust_prod[fishfarm_id] = 0.0;
        // Just to be careful - helps degrade old pens
        bm->boxes[b].land.num_pens = 0.0;
        return;
    }
   
    // Aquaculture here nad flag says using nlogo approach so continue
    if ( TerrestrialPrms.logo_aquaculture ){
         // Use logistic growth function to represent grow out pond production - with fixed cost of feed
        FFworkers = 0;
        nops = IndustryArray[fishfarm_id].num_operators[this_city];
        for (nt = 0; nt < nops; nt++) {
            FFworkers += IndustryArray[fishfarm_id].operations[this_city][nt].crew;
        }
        live_local = FFworkers * IndustryArray[fishfarm_id].params[prop_localhousing_id];
        check_residency(bm, fishfarm_id, live_local, this_city);
        
        new_num_pens = FFworkers * IndustryArray[fishfarm_id].params[op_per_worker_id];  // op_per_worker was originally pens_per_worker
        pen_loss = bm->boxes[b].land.num_pens * IndustryArray[fishfarm_id].params[degrade_rate_id] * bm->humandt;
        if (new_num_pens >= bm->boxes[b].land.num_pens) {
            bm->boxes[b].land.num_pens = new_num_pens - pen_loss;
        } else {
            bm->boxes[b].land.num_pens -= pen_loss;
        }
        bm->boxes[b].land.aquacult_cover = bm->boxes[b].land.num_pens * IndustryArray[fishfarm_id].params[site_area_id] / bm->boxes[b].area; // site area here = pen_area
        if (bm->boxes[b].land.aquacult_cover > 1.0) {  // As can't exceed the available area
            bm->boxes[b].land.aquacult_cover = 1.0;
            step1 = bm->boxes[b].land.num_pens * IndustryArray[fishfarm_id].params[site_area_id] / bm->boxes[b].area;
            step2 = bm->boxes[b].land.aquacult_cover / step1;
            bm->boxes[b].land.num_pens *= step2;
        }
        this_pen_capacity = IndustryArray[fishfarm_id].params[op_capacity_id] * bm->boxes[b].land.aquacult_cover;  // op_capacity was pen_capacity
        farmedfish_biomass = 0.0;
        for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
            if(FunctGroupArray[sp].isCultured) {
                for (k=0; k<bm->boxes[b].nz; k++) {
                    for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                        switch (FunctGroupArray[sp].groupAgeType) {
                            case AGE_STRUCTURED:
                                sn = FunctGroupArray[sp].structNTracers[nc];
                                rn = FunctGroupArray[sp].resNTracers[nc];
                                den = FunctGroupArray[sp].NumsTracers[nc];
                                farmedfish_biomass += (bm->boxes[b].tr[k][sn] + bm->boxes[b].tr[k][rn]) * bm->boxes[b].tr[k][den];
                                break;
                            case AGE_STRUCTURED_BIOMASS:
                            case BIOMASS:
                                pid = FunctGroupArray[sp].totNTracers[nc];
                                farmedfish_biomass += bm->boxes[b].tr[k][pid] * bm->boxes[b].dz[k] * bm->boxes[b].area;
                                break;
                        }
                    }
                }
            }
        }
        
        if ((this_pen_capacity > 0.0) && (!farmedfish_biomass))
            bm->boxes[b].land.pen_use_age = 0;
         
        FFgrow = 0.0;
        if (bm->boxes[b].land.aquacult_cover > 0.0) {
            step1 = drandom(0.0,0.6);
            FFgrow = farmedfish_biomass * TerrestrialPrms.growrate_farmedfish * ( 1.0 - farmedfish_biomass / this_pen_capacity)  * ( IndustryArray[fishfarm_id].params[constA_id] + step1 );
        }
        if ( FFgrow < 0.0)
            FFgrow = 0.0;
        step2 =drandom(0.0,0.2);
        FFmort = (TerrestrialPrms.farmedfish_mort * farmedfish_biomass ) * ( IndustryArray[fishfarm_id].params[constB_id] + step2 );
        FFstock = 0.0;
        if (!bm->boxes[b].land.pen_use_age)
            FFstock = IndustryArray[fishfarm_id].params[stocking_rate_id]; // not a per time rate as once off event
         
        farmedfish_biomass += ( FFgrow - FFmort ) * bm->humandt + FFstock;
        if (farmedfish_biomass < 0.0)
            farmedfish_biomass = 0.0;
        //startff = farmedfish_biomass;
         
        is_harvested = FALSE;
        if (bm->boxes[b].land.pen_use_age >= TerrestrialPrms.age_harvest_pen) { // ready to harvest
            bm->boxes[b].land.indust_prod[fishfarm_id] = farmedfish_biomass * (1.0 - TerrestrialPrms.prop_guts);
            bm->boxes[b].land.indust_profit[fishfarm_id] = IndustryArray[fishfarm_id].params[resource_price_id] * farmedfish_biomass - IndustryArray[fishfarm_id].params[cost_id] * bm->boxes[b].land.num_pens;
            bm->boxes[b].land.pen_use_age = 0;
            farmedfish_biomass = 0.0;
            is_harvested = TRUE;
        } else {
            bm->boxes[b].land.indust_prod[fishfarm_id] = 0.0;
            bm->boxes[b].land.indust_profit[fishfarm_id] = 0.0;
            bm->boxes[b].land.pen_use_age += bm->humandt;
        }
        
        if (is_harvested == FALSE ) {
            if (farmedfish_biomass >= (TerrestrialPrms.harvest_buffer * this_pen_capacity)) { // ready to harvest
                bm->boxes[b].land.indust_prod[fishfarm_id] = (farmedfish_biomass - this_pen_capacity) * (1.0 - IndustryArray[fishfarm_id].params[prop_waste_id]); // prop_waste = prop_guts in original before simplifed parameters
                bm->boxes[b].land.indust_profit[fishfarm_id] = IndustryArray[fishfarm_id].params[resource_price_id] * farmedfish_biomass - IndustryArray[fishfarm_id].params[cost_id] * bm->boxes[b].land.num_pens;
                farmedfish_biomass = this_pen_capacity;
                bm->boxes[b].land.pen_use_age += bm->humandt;
                is_harvested = TRUE;
            } else {
                bm->boxes[b].land.indust_prod[fishfarm_id] = 0.0;
                bm->boxes[b].land.indust_profit[fishfarm_id] = 0.0;
                bm->boxes[b].land.pen_use_age += bm->humandt;
            }
        }
    }
        
    // Save totals
    IndustryArray[fishfarm_id].sector_prod += bm->boxes[b].land.indust_prod[fishfarm_id];
    IndustryArray[fishfarm_id].sector_profit += bm->boxes[b].land.indust_profit[fishfarm_id];
    Settlements[this_city].blue_GDP[ethnic_grp] += bm->boxes[b].land.indust_profit[fishfarm_id];
    
    // Emission rates
    waste_gen = bm->boxes[b].land.num_pens - orig_pens; // Contribution due to infrastructure creation
    if(waste_gen < 0.0)
        waste_gen = 0.0;
    waste_gen += bm->boxes[b].land.indust_prod[fishfarm_id];  // Operational waste of harvest etc
    waste_gen += FFgrow; // Feed waste
    
    bm->boxes[b].land.atm_emissions[fishfarm_id] = waste_gen * IndustryArray[fishfarm_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[fishfarm_id] = waste_gen * IndustryArray[fishfarm_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[fishfarm_id] = waste_gen * IndustryArray[fishfarm_id].params[liquidwaste_rate_id];

    if (bm->boxes[b].land.num_pens == 0.0) {
        // Abandoned pens mean no local aquaculture
        bm->boxes[b].land.aquacult_present = FALSE;
    }
   
    return;
    
}
   
/*
 * \brief Do fishing and work out fishing effort levels to apply on fish stocks (unless using explicit harvest model)
 *
 */

void do_logo_fishing(MSEBoxModel *bm, int b, FILE *llogfp) {
    double total_catch = 0.0;
    double total_value = 0.0;
    double mgmt_scalar = 1.0;
    double numwater = (double)(TerrestrialPrms.num_water);
    double val_prod = 0.0;
    double this_val_prod = 0.0;
    int this_city = bm->boxes[b].land.city_id;
    int this_nf = TerrestrialPrms.logo_fishery_id;
    int fisher_group = HumanPopPrms->fisher_ethnic_id;
    int fishing_id = TerrestrialPrms.IndustryIds[job_fisheries_id];
    int ethnic_grp = bm->K_max_num_ethnic_groups;
    int otherb, sp, k, nc, sn, rn, den, pid, nops, nt, num_boats_lost, num_boats_added, age_grp;
    double dist, catch_profit, Cmsy, scalar, cpue, effort_scalar, this_num_fishers, lost_fishers, crew_leaving, gain_fishers, extra_present, pop_diff, start_effort, end_effort, crew_coming, live_local, this_pop_diff;
    //double Bmsy;
    double tot_fishing_effort = 0.0;
    double fish_biomass = 0.0;
    //double step1;
    //double step2;
    
    if (verbose > 2)
        printf("Do logo fishing\n");
    
    if (!TerrestrialPrms.logo_fishing) {
        return;
    }
    
    // Deal with last time step's effort
    for (otherb = 0; otherb < bm->nbox; otherb++) {
        dist = bm->Inter_Box_distance[b][otherb];
        if ( dist <= TerrestrialPrms.cruise_distance ){
            for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
                if(FunctGroupArray[sp].isFished) {
                    for (k=0; k<bm->boxes[b].nz; k++) {
                        val_prod += bm->Catch[otherb][sp][this_nf][k];
                        if( b == otherb )
                            this_val_prod += bm->Catch[otherb][sp][this_nf][k] * bm->SP_FISHERYprms[sp][this_nf][saleprice_id];
                    }
                }
            }
            tot_fishing_effort += bm->Effort[otherb][this_nf];
        }
    }
    
    // Sum up past catch and profit
    bm->boxes[b].land.indust_prod[fishing_id] = val_prod;
    catch_profit = val_prod - tot_fishing_effort * IndustryArray[job_fisheries_id].params[cost_id];  // was effort_cost
    bm->boxes[b].land.indust_profit[fishing_id] = catch_profit;

    // Tally up last catch
    for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
        total_catch += bm->totcatch[sp];
        total_value += bm->totcatch[sp] * bm->SP_FISHERYprms[sp][this_nf][saleprice_id];
        if(FunctGroupArray[sp].isFished) {
            for (k=0; k<bm->boxes[b].nz; k++) {
                for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                    switch (FunctGroupArray[sp].groupAgeType) {
                        case AGE_STRUCTURED:
                            sn = FunctGroupArray[sp].structNTracers[nc];
                            rn = FunctGroupArray[sp].resNTracers[nc];
                            den = FunctGroupArray[sp].NumsTracers[nc];
                            fish_biomass += (bm->boxes[b].tr[k][sn] + bm->boxes[b].tr[k][rn]) * bm->boxes[b].tr[k][den];
                            break;
                        case AGE_STRUCTURED_BIOMASS:
                        case BIOMASS:
                            pid = FunctGroupArray[sp].totNTracers[nc];
                            fish_biomass += bm->boxes[b].tr[k][pid] * bm->boxes[b].dz[k] * bm->boxes[b].area;
                        break;
                    }
                }
            }
        }
    }
    
    // Check management actions - if in place
    if (TerrestrialPrms.logo_use_quota == TRUE) {
        //step1 = ( 1.0 / ( 1.0 + TerrestrialPrms.fish_production_mu));
        //step2 = ( 1.0 / TerrestrialPrms.fish_production_mu);
        //Bmsy = pow(step1, step2) * TerrestrialPrms.carrying_capacity * numwater;   // TODO: How use this with Bmsy
        Cmsy = (TerrestrialPrms.fish_growth_rate * TerrestrialPrms.carrying_capacity * numwater) / 4.0;  // analytic solution for yield y = F(B) at maximum (turning point) F'(B) = 0 assuming schafer logistic model for population form
        scalar = 1.0;
        if ( total_catch > 0.0 ) {
            // Trying to get to a sustainable point
            scalar = ( Cmsy / total_catch );
        }
        if ( scalar > 1.0 )
            scalar = 1.0;
        if ((!total_catch) && (fish_biomass > 0.0))
            scalar = 1.0;   // In case the fishery was closed previously
        mgmt_scalar = scalar;
    }
    
    //+= bm->Catch[bm->current_box][guild][nf][bm->current_layer];
    // Get cpue
    cpue = 0.0;
    if (tot_fishing_effort > 0.0)
        cpue = bm->boxes[b].land.indust_prod[fishing_id]/ tot_fishing_effort;
    effort_scalar = 1.0;
    if (cpue < TerrestrialPrms.logo_min_cpue)
        effort_scalar = 1.0 - TerrestrialPrms.prop_effort_shift;
    if (cpue > TerrestrialPrms.logo_max_cpue)
        effort_scalar = 1.0 + TerrestrialPrms.prop_effort_shift;
    bm->Effort[b][this_nf] *= effort_scalar;
                     
    // Do new effort calculations
    this_num_fishers = 0;
    nops = IndustryArray[fishing_id].num_operators[this_city];
    for (nt = 0; nt < nops; nt++) {
        this_num_fishers += IndustryArray[fishing_id].operations[this_city][nt].crew;
    }
    if (this_num_fishers > 0) {
        live_local = this_num_fishers * IndustryArray[fishing_id].params[prop_localhousing_id];
        check_residency(bm, fishing_id, live_local, this_city);

        Settlements[this_city].fishing_village = TRUE;
        // Find base fishing effort level
        for (otherb = 0; otherb < bm->nbox; otherb++) {
            dist = bm->Inter_Box_distance[b][otherb];
            if ( dist <= TerrestrialPrms.cruise_distance ){
                dist += 1.0;
                bm->Effort[otherb][this_nf] += (IndustryArray[fishing_id].params[effort_per_operator_id] * this_num_fishers * effort_scalar / (dist * TerrestrialPrms.fuel_effect));  // so effort decays with distance from home settlement
 
                // Down scale effort if have other options
                if ((TerrestrialPrms.blue_econ_on == TRUE) && ( bm->boxes[b].land.blue_econ > TerrestrialPrms.used_blue_econ_thresh)) {
                    start_effort = bm->Effort[otherb][this_nf];
                    bm->Effort[otherb][this_nf] *= (1.0 - bm->boxes[b].land.blue_econ / TerrestrialPrms.used_blue_econ_opt);
                    if (bm->Effort[otherb][this_nf] < 0.0)
                        bm->Effort[otherb][this_nf] = 0.0;
                    end_effort = bm->Effort[otherb][this_nf];
                    TerrestrialPrms.foregone_effort += (start_effort - end_effort);
                }
 
                //Take into account fisheries management (quotas)
                if (TerrestrialPrms.logo_use_quota == TRUE) {
                    bm->Effort[otherb][this_nf] *= mgmt_scalar;
                }
            }
        }
    } else {
        Settlements[this_city].fishing_village =  FALSE;
    }
                     
    // Recognise the adjustment in fishers
    if (effort_scalar < 1.0) {
        lost_fishers = this_num_fishers * TerrestrialPrms.prop_effort_shift;
        if (lost_fishers < this_num_fishers) {
            Settlements[this_city].job[fishing_id].employed -= lost_fishers;  // As only losing some of them
            Settlements[this_city].job[fishing_id].unemployed += lost_fishers;
            
            // Now remove boats and crew
            num_boats_lost = (int)(floor(lost_fishers / IndustryArray[fishing_id].params[max_op_employees_id]));
            nops = IndustryArray[fishing_id].num_operators[this_city];
            for (nt = nops - num_boats_lost; nt < nops; nt++) {
                IndustryArray[fishing_id].operations[this_city][nt].crew = 0.0;
            }
            IndustryArray[fishing_id].num_operators[this_city] -= num_boats_lost;
            crew_leaving = lost_fishers / IndustryArray[fishing_id].params[max_op_employees_id] - floor(lost_fishers / IndustryArray[fishing_id].params[max_op_employees_id]);
            nops = IndustryArray[fishing_id].num_operators[this_city] - 1;
            IndustryArray[fishing_id].operations[this_city][nops].crew -= crew_leaving;
            
        } else {
            Settlements[this_city].job[fishing_id].employed = 0.0;  // As losing all of them
            Settlements[this_city].job[fishing_id].unemployed += this_num_fishers;
            
            // Zero all boats and crew
            nops = IndustryArray[fishing_id].num_operators[this_city];
            for (nt = 0; nt < nops; nt++) {
                IndustryArray[fishing_id].operations[this_city][nt].crew = 0.0;
            }
            IndustryArray[fishing_id].num_operators[this_city] = 0.0;

        }
        if (effort_scalar > 1.0) {
            gain_fishers = this_num_fishers * TerrestrialPrms.prop_effort_shift;
            extra_present = Settlements[this_city].job[fishing_id].unemployed;
            Settlements[this_city].job[fishing_id].unemployed += gain_fishers;
            if (extra_present >= gain_fishers) {
                Settlements[this_city].job[fishing_id].unemployed -= gain_fishers;
            } else {
                Settlements[this_city].job[fishing_id].unemployed = 0.0;
                pop_diff = gain_fishers - extra_present;
                Settlements[this_city].population += pop_diff;
                for (age_grp =  HumanPopPrms->age_mat; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                    if(age_grp < bm->K_max_num_human_ages - 1)
                        this_pop_diff = ceil(drandom(0.0, pop_diff));
                    else
                        this_pop_diff = pop_diff;
                    
                    Settlements[this_city].pop_segments[fisher_group][age_grp] += pop_diff;
                    pop_diff -= this_pop_diff;
                }
            }
            
            // Add entire boats
            num_boats_added = (int)(floor(gain_fishers / IndustryArray[fishing_id].params[max_op_employees_id]));
            nops = IndustryArray[fishing_id].num_operators[this_city] + num_boats_added;
            IndustryArray[fishing_id].num_operators[this_city] += (int)(num_boats_added);
            if ( nops >= (IndustryArray[fishing_id].params[max_op_per_area_id] * bm->boxes[b].area) ){  // before generalising params was max_boats_per_box
                quit("Run out of boats in box %d - recode\n", b);
            }
            
            for (nt = 0; nt < nops; nt++) {
                IndustryArray[fishing_id].operations[this_city][nt].crew = IndustryArray[fishing_id].params[max_op_employees_id];
            }
            
            // Add miscellaneous extra crea
            crew_coming = gain_fishers / IndustryArray[fishing_id].params[max_op_employees_id] - floor(gain_fishers / IndustryArray[fishing_id].params[max_op_employees_id]);
            IndustryArray[fishing_id].num_operators[this_city] += 1;  // Extra boat for the crew to be on
            if ( nops >= (IndustryArray[fishing_id].params[max_op_per_area_id] * bm->boxes[b].area)){
                quit("Run out of boats in box %d - recode\n", b);
            }
            nops = IndustryArray[fishing_id].num_operators[this_city] - 1;
            IndustryArray[fishing_id].operations[this_city][nops].crew += crew_coming;

        }
    }

    // Save totals
    IndustryArray[fishing_id].sector_prod += bm->boxes[b].land.indust_prod[fishing_id];
    IndustryArray[fishing_id].sector_profit += bm->boxes[b].land.indust_profit[fishing_id];
    Settlements[this_city].blue_GDP[ethnic_grp] += bm->boxes[b].land.indust_profit[fishing_id];
    
    // Get emissions
    bm->boxes[b].land.atm_emissions[fishing_id] = bm->Effort[b][this_nf] * IndustryArray[fishing_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[fishing_id] = bm->boxes[b].land.indust_prod[fishing_id] * IndustryArray[fishing_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[fishing_id] = bm->boxes[b].land.indust_prod[fishing_id] * IndustryArray[fishing_id].params[liquidwaste_rate_id];

    return;
    
}

/*
 * \brief Do recfishing and work out recfishing effort levels to apply on fish stocks (unless using explicit harvest model)
 *
 */
void do_logo_recfishing(MSEBoxModel *bm, int b, FILE *llogfp) {
    int k = 1.0;  // the effect on tithe for a single person when the distance to fish is 0 = k
    double ONE_YEAR = 365.0; // Assumes humandt is in days
    double dist_ramp_to_port = 0.0;
    double dist_to_access_pt = 0.0;
    double step1 = 0.0;
    int this_recnf = TerrestrialPrms.logo_recfishery_id;
    int this_city = bm->boxes[b].land.city_id;
    double this_pop;
    int this_ramp, otherb;
    
    if (verbose > 2)
        printf("Do logo recfishing\n");
    
    if (!TerrestrialPrms.logo_fishing) {
        return;
    }
    
    if (this_city > -1) {
        // Find the population for this city
        this_pop = Settlements[this_city].population;
        
        // Find the closest ramp
        this_ramp = bm->boxes[b].land.ramp_id;
        if (this_ramp > -1) {
            step1 = bm->Inter_Box_distance[b][this_ramp];
            if (!step1)
                step1 = 1.0;
            
            dist_ramp_to_port = step1 / 1000.0; // correcting from distance in metres to distance in kilometres
            
        // If have access to a ramp then find relative effort for each marine cell accessible from there (based on linear distance)
        // Assumes effort is initialised elsewhere
            for (otherb = 0; otherb < bm->nbox; otherb++) {
                dist_to_access_pt = bm->Inter_Box_distance[this_ramp][otherb] / 1000.0;
                
                if (TerrestrialPrms.logo_fishing) {
                    bm->Effort[otherb][this_recnf] += TerrestrialPrms.tithe * TerrestrialPrms.prop_recfish * this_pop / (dist_to_access_pt * dist_ramp_to_port + k);
                } else {
                    bm->Effort[otherb][this_recnf] += this_pop * TerrestrialPrms.prop_recfish * (bm->humandt / ONE_YEAR) * TerrestrialPrms.rec_q * exp(-1.0 * TerrestrialPrms.spatialCatchFactor * (dist_to_access_pt + dist_ramp_to_port));
                }
            }
        }
    }
    
    return;
}

/*
 * \brief Do tourism activities (and pressure on living resources as a result). 
 * Based on tourism NetLogo model of Casagrandi, R. and S. Rinaldi. 2002. (by Fabio Boschetti and Nicky Grigg)
 *
 */
void do_tourism(MSEBoxModel *bm, int b, FILE *llogfp) {
    int this_city = bm->boxes[b].land.city_id;
    int tour_id = TerrestrialPrms.IndustryIds[job_tourism_id];
    int this_num_tourops = 0;
    int nops, nt, otherb;
    double dist = 0.0;
    double visits_per_operator, crowding_factor, em_rate, landfill_rate, sewage_rate, depreciate, invest, incoming_tourists, crowding, scalar1, scalar2, random_factor, live_local;
    IndustryArray[tour_id].tourism_effort = 0.0;
    
    if (verbose > 2)
        printf("Do tourism\n");
    
    // Get local environmental state (so if in good condition then attractive to look at)
    
   
    // Deal with tourism numbers, infrastructure and economics
    // Do damage from visitors
    nops = IndustryArray[tour_id].num_operators[this_city];
    for (nt = 0; nt < nops; nt++) {
        this_num_tourops += IndustryArray[tour_id].operations[this_city][nt].crew;
    }
    live_local = this_num_tourops * IndustryArray[tour_id].params[prop_localhousing_id];
    check_residency(bm, tour_id, live_local, this_city);

    if (this_num_tourops > 0) {
        for (otherb = 0; otherb < bm->nbox; otherb++) {
            dist = bm->Inter_Box_distance[b][otherb];
            if ( dist <= TerrestrialPrms.tour_distance ){
                dist += 1.0;  // so don't divide by 0.0
                IndustryArray[tour_id].tourism_effort += IndustryArray[tour_id].params[effort_per_operator_id] * this_num_tourops / dist; // so effort decays with distance from home settlement
            }
        }
    }
    bm->boxes[b].land.damage_rate[tour_id] = IndustryArray[tour_id].params[infrastruct_damage_rate_id] * bm->boxes[b].land.infrastruct[tour_id] + IndustryArray[tour_id].params[op_damage_rate_id] * bm->boxes[b].land.tourism_effort + IndustryArray[tour_id].params[activity_damage_rate_id] * bm->boxes[b].land.tourism_visits;

    switch (bm->boxes[b].land.tourism_state) {
        case no_tourist_id:  // No tourists (though locals coud swing by )
            visits_per_operator = 0.0;
            crowding_factor = 0.0;
            em_rate = 0.0;
            landfill_rate = 0.0;
            sewage_rate = 0.0;
            break;
        case eco_tourist_id:
            visits_per_operator = IndustryArray[tour_id].params[visits_per_op_eco_id];
            crowding_factor = IndustryArray[tour_id].params[crowding_factor_eco_id];
            em_rate = IndustryArray[tour_id].params[emissions_eco_id];
            landfill_rate = IndustryArray[tour_id].params[landfill_eco_id];
            sewage_rate = IndustryArray[tour_id].params[sewage_eco_id];
            break;
        case van_tourist_id:
            visits_per_operator = IndustryArray[tour_id].params[visits_per_op_van_id];
            crowding_factor = IndustryArray[tour_id].params[crowding_factor_van_id];
            em_rate = IndustryArray[tour_id].params[emissions_van_id];
            landfill_rate = IndustryArray[tour_id].params[landfill_van_id];
            sewage_rate = IndustryArray[tour_id].params[sewage_van_id];
            break;
        case mass_tourist_id:
            visits_per_operator = IndustryArray[tour_id].params[visits_per_op_mass_id];
            crowding_factor = IndustryArray[tour_id].params[crowding_factor_mass_id];
            em_rate = IndustryArray[tour_id].params[emissions_mass_id];
            landfill_rate = IndustryArray[tour_id].params[landfill_mass_id];
            sewage_rate = IndustryArray[tour_id].params[sewage_mass_id];
            break;
    }

    // Adjust investment and infrastructure
    depreciate = IndustryArray[tour_id].params[depreciation_rate_id] * bm->boxes[b].land.tourism_infrastructure * bm->humandt;
    invest = IndustryArray[tour_id].params[infrastructure_invest_id] * bm->boxes[b].land.tourism_visits * bm->humandt;
    incoming_tourists = (bm->boxes[b].land.tourism_visits * (IndustryArray[tour_id].params[env_coefft_id] * bm->boxes[b].land.local_enviro / (bm->boxes[b].land.local_enviro + IndustryArray[tour_id].params[env_expectation_id]) + IndustryArray[tour_id].params[infrastruct_coefft_id] * bm->boxes[b].land.tourism_infrastructure / (bm->boxes[b].land.tourism_infrastructure + IndustryArray[tour_id].params[infrastruct_expectation_id] * bm->boxes[b].land.tourism_visits + IndustryArray[tour_id].params[infrastruct_expectation_id]))) * bm->humandt;
    crowding = bm->boxes[b].land.tourism_visits * (IndustryArray[tour_id].params[competition_coefft_id] - bm->boxes[b].land.tourism_visits * crowding_factor) * bm->humandt;
    if (crowding < 0.0)
        crowding = 0.0;
                         
    // Update stock values
    bm->boxes[b].land.tourism_infrastructure -= (depreciate + invest);
    bm->boxes[b].land.tourism_visits += (incoming_tourists - crowding);
    scalar1 = drandom(0.0,IndustryArray[tour_id].params[CV_id]);
    scalar2 = drandom(-1.0 * IndustryArray[tour_id].params[CV_id],0.0);
    random_factor = (scalar1 + scalar2);
    
    if (bm->boxes[b].land.tourism_visits > (visits_per_operator * this_num_tourops * bm->humandt * 365.0 * random_factor)) { // Going from per night to per bm->humandt
        bm->boxes[b].land.tourism_visits = visits_per_operator * this_num_tourops;
        bm->boxes[b].land.max_beds_hit++;
    }
    if (bm->boxes[b].land.tourism_visits < 0.0)
        bm->boxes[b].land.tourism_visits = 0.0;
                    
    if ((bm->boxes[b].land.tourism_state < mass_tourist_id) && (bm->boxes[b].land.max_beds_hit >= IndustryArray[tour_id].params[state_change_id] )) {
        bm->boxes[b].land.max_beds_hit = 0;
        bm->boxes[b].land.tourism_state += 1;
    }
                         
    // Get emissions
    bm->boxes[b].land.atm_emissions[tour_id] = bm->boxes[b].land.tourism_visits * em_rate;
    bm->boxes[b].land.solid_waste[job_tourism_id] = bm->boxes[b].land.tourism_visits * landfill_rate;
    bm->boxes[b].land.liquid_waste[tour_id] = bm->boxes[b].land.tourism_visits * sewage_rate;

    bm->boxes[b].land.indust_prod[tour_id] += bm->boxes[b].land.tourism_visits;
    IndustryArray[tour_id].sector_prod += bm->boxes[b].land.tourism_visits;
    IndustryArray[tour_id].sector_profit += bm->boxes[b].land.indust_profit[tour_id];
   
    return;
}

/*
 * \brief Do industrial activity (mining). At present this assumed fixed extraction rates, prices and costs
 *  To be more dynamic would need to link extraction rate and costs to technological efficiency and prices to demand etc.
 */
void do_mining(MSEBoxModel *bm, int b, FILE *llogfp) {
    double potential_prod = 0.0;
    double step3 = 0.0;
    double resource_use_rate = 0.0;
    int mining_id = TerrestrialPrms.IndustryIds[job_mining_id];
    double mine_workers = 0;
    int nops, nt, adbox, chkbox, new_site;
    int this_city = bm->boxes[b].land.city_id;
    double reserve_contrib, value_contrib, step1, step2, mining_prod, mine_extent, num_options, live_local;
    double tech_effeciency_rate = 1.0;
    
    if ( TerrestrialPrms.dynamic_indust_params ) {
        tech_effeciency_rate = IndustryArray[mining_id].params[tech_efficiency_rate_id];
        IndustryArray[mining_id].params[resource_price_id] = IndustryArray[mining_id].params[market_coefft_id] * IndustryArray[mining_id].params[cost_id] / tech_effeciency_rate;
    }

    if (verbose > 2)
        printf("Do mining\n");
    
    nops = IndustryArray[mining_id].num_operators[this_city];
    for (nt = 0; nt < nops; nt++) {
        mine_workers += IndustryArray[mining_id].operations[this_city][nt].crew;
    }
    live_local = mine_workers * IndustryArray[mining_id].params[prop_localhousing_id];
    check_residency(bm, mining_id, live_local, this_city);
    
    if (mine_workers > 0.0) {
        resource_use_rate = mine_workers * IndustryArray[mining_id].params[extraction_rate_id] * tech_effeciency_rate * bm->humandt / bm->boxes[b].land.num_indust_sites[mining_id];
        reserve_contrib = pow(bm->boxes[b].land.nonrenewable_resources, IndustryArray[mining_id].params[reserve_coefft_id]);
        value_contrib = pow(IndustryArray[mining_id].params[resource_price_id], IndustryArray[mining_id].params[price_coefft_id]);
        step1 = IndustryArray[mining_id].params[short_run_coefft_id];
        potential_prod = exp(step1) * reserve_contrib * value_contrib;
        if (resource_use_rate > potential_prod)
            resource_use_rate = potential_prod;
        step1 = drandom(0.0,1.0);
        step2 = drandom(0.0,1.0);
        step3 = sqrt(-2.0 * log(step1) * cos(2.0 * 3.1415926 * step2));
        mining_prod = step3 * sqrt(IndustryArray[mining_id].params[var_id]) + potential_prod;
        bm->boxes[b].land.nonrenewable_resources -= mining_prod;
        if (bm->boxes[b].land.nonrenewable_resources < 0.0)
            bm->boxes[b].land.nonrenewable_resources = 0.0;
        bm->boxes[b].land.indust_profit[mining_id] = mining_prod * IndustryArray[mining_id].params[resource_price_id] -  IndustryArray[mining_id].params[cost_id] * mining_prod / tech_effeciency_rate;
        bm->boxes[b].land.indust_prod[mining_id] = mining_prod;
        IndustryArray[mining_id].sector_prod += mining_prod;
        IndustryArray[mining_id].sector_profit += bm->boxes[b].land.indust_profit[mining_id];
        
        // Emission rates
        bm->boxes[b].land.atm_emissions[mining_id] = mining_prod * IndustryArray[mining_id].params[emission_rate_id];
        bm->boxes[b].land.solid_waste[mining_id] = mining_prod * IndustryArray[mining_id].params[solidwaste_rate_id];
        bm->boxes[b].land.liquid_waste[mining_id] = mining_prod * IndustryArray[mining_id].params[liquidwaste_rate_id];

    } else {
        potential_prod = 0.0;
        step3 = 0.0;
        resource_use_rate = 0.0;
    }
   
   // Spread of mining as resources dwindle
    if ( bm->boxes[b].land.num_indust_sites[mining_id] > 0 ){
        if (bm->boxes[b].land.nonrenewable_resources < (TerrestrialPrms.dwindling_mineral_level * bm->boxes[b].land.init_nonrenewable_resources)) {
            mine_extent = 0;
            num_options = 0.0;
            for (adbox = 0; adbox < bm->boxes[b].nconn; adbox++) {
                chkbox = bm->boxes[b].ibox[adbox];
                if ( bm->boxes[chkbox].land.nonrenewable_resources > bm->boxes[b].land.nonrenewable_resources ) {
                    mine_extent += bm->boxes[chkbox].land.num_indust_sites[mining_id];
                    num_options++;
                }
            }
            
            // Find new site
            if (!mine_extent) {
                step1 = (double)(num_options);
                new_site = (int)(floor(drandom(0.0, step1)));
                num_options = 0;
                chkbox = -1;
                for (adbox = 0; adbox < bm->boxes[b].nconn; adbox++) {
                    if ( bm->boxes[chkbox].land.nonrenewable_resources > bm->boxes[b].land.nonrenewable_resources ) {
                        num_options++;
                        if (num_options == new_site) {
                            chkbox = bm->boxes[b].ibox[adbox];
                            break;
                        }
                    }
                }
                // Assign new operation
                if (chkbox > -1) {
                    bm->boxes[chkbox].land.num_indust_sites[mining_id] += 1;
                }
            }
        }
    }

    return;
}

/*
 * \brief Do energy sector - oil production
 *
 */
void do_oil_prod(MSEBoxModel *bm, int b, FILE *llogfp) {
    int oilprod_id = TerrestrialPrms.IndustryIds[job_oil_id];
    int export_ts;
    double num_years = bm->dayt / 365.0;
    //double reserve_contrib;
    double days_operating, new_reserve;
    //double value;
    //double reserve_coefft = IndustryArray[oilprod_id].params[reserve_coefft_id];
    double operational_coefft = IndustryArray[oilprod_id].params[operational_coefft_id];
    double adjust_speed = IndustryArray[oilprod_id].params[adjust_speed_id];
    double short_run_coefft = IndustryArray[oilprod_id].params[short_run_coefft_id];
    double reserve_explore_coefft = IndustryArray[oilprod_id].params[reserve_explore_coefft_id];
    double prop_yr_producing, inertia, potential_prod, stochastic_component;
    double base_prod_cost, prod_unit_cost, step1, explore_cost_scalar, cost_of_exploration, damage_cleanup_cost, jobs, wages, live_local, tot_cost, tot_unit_cost, whole_sale_price, tot_exports, demand_grow_rate, national_demand, demand, revenue, market_consumption_of_product, prop_discovered;
    double bias = IndustryArray[oilprod_id].params[bias_id];
    double cv = IndustryArray[oilprod_id].params[CV_id];
    int this_city = bm->boxes[b].land.city_id;
    
    // Get production by existing industry
    double last_production = bm->boxes[b].land.indust_prod[oilprod_id];
    
    // Get crude production (being aware of depletion possibly cutting this short)
    // int i = bm->boxes[b].land.oil_op_id;
    // reserve_contrib = pow(OilCo[i].reserve,reserve_coefft);   // TODO: How is this supposed to be used?
    //value = pow(TerrestrialPrms.well_head_price,IndustryArray[oilprod_id].params[price_coefft_id]);   // TODO: check why value not used in the economics side of oil production

    // Base days operational and closed based on volume of product coming in
    days_operating = (bm->boxes[b].land.hvyindust_days_op - bm->boxes[b].land.hvyindust_period_closed) * bm->boxes[b].land.num_indust_sites[oilprod_id];
    if(days_operating < 0.0)
        days_operating = 0.0;
    prop_yr_producing = pow(days_operating, operational_coefft);
    inertia = pow(last_production,adjust_speed);
    potential_prod = exp(short_run_coefft) * bm->boxes[b].land.demand[oilprod_id] * IndustryArray[oilprod_id].params[resource_price_id] * prop_yr_producing * inertia;
    stochastic_component = random_variance(bm->flag_land_rnd_type, potential_prod, bias, cv);
    bm->boxes[b].land.indust_prod[oilprod_id] = stochastic_component * potential_prod;
    IndustryArray[oilprod_id].sector_prod += bm->boxes[b].land.indust_prod[oilprod_id];
    IndustryArray[oilprod_id].sector_profit += bm->boxes[b].land.indust_profit[oilprod_id];
    
    // Deplete the reserve
    bm->boxes[b].land.reserve -= bm->boxes[b].land.indust_prod[oilprod_id];
    if ( bm->boxes[b].land.reserve < 0.0 )
        bm->boxes[b].land.reserve = 0.0;
    
    // Production costs
    base_prod_cost = IndustryArray[oilprod_id].params[base_op_cost_id];
    if(potential_prod)
        prod_unit_cost = base_prod_cost * IndustryArray[oilprod_id].params[prod_coefft_id] / potential_prod;
    else
        prod_unit_cost = base_prod_cost;  // as includes capital and offsets etc can't turn off even if stop production for a while
    
    step1 = max(bm->boxes[b].land.prop_undiscovered,TerrestrialPrms.thresh_undiscovered);
    explore_cost_scalar = pow(step1,reserve_explore_coefft);
    cost_of_exploration = explore_cost_scalar * IndustryArray[oilprod_id].params[explore_cost_id];

    // Emission and waste rates
    bm->boxes[b].land.atm_emissions[oilprod_id] = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[oilprod_id] = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[oilprod_id] = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[liquidwaste_rate_id];
    
    // Damage clean up costs
    bm->boxes[b].land.damage_rate[oilprod_id] = IndustryArray[oilprod_id].params[infrastruct_damage_rate_id] * bm->boxes[b].land.infrastruct[oilprod_id] + IndustryArray[oilprod_id].params[op_damage_rate_id] * bm->boxes[b].land.days_operating;
    damage_cleanup_cost = bm->boxes[b].land.damage_rate[oilprod_id] * IndustryArray[oilprod_id].params[damage_cost_id] * bm->humandt;
    
    // Calculate workers involved and how many live in region
    jobs = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[crew_per_prod_id];
    wages = jobs * IndustryArray[oilprod_id].params[avg_annual_salary_id];
    live_local = jobs * IndustryArray[oilprod_id].params[prop_localhousing_id];
    
    // Update local demography - allocate those who are resident in the system to the relevant urban component
    check_residency(bm, oilprod_id, live_local, this_city);

    // Update costs
    tot_cost = prod_unit_cost * (cost_of_exploration + bm->boxes[b].land.indust_prod[oilprod_id]) + wages + damage_cleanup_cost;
    tot_unit_cost = cost_of_exploration + prod_unit_cost * bm->boxes[b].land.indust_prod[oilprod_id];

    // New prices
    whole_sale_price = IndustryArray[oilprod_id].params[resource_price_id];
    if ( TerrestrialPrms.dynamic_indust_params ) {
        step1 = IndustryArray[oilprod_id].params[reserve_prod_coefft_id];
        whole_sale_price = IndustryArray[oilprod_id].params[price_coefft_id] * tot_unit_cost * pow(bm->boxes[b].land.reserve_demand, step1);
        IndustryArray[oilprod_id].params[resource_price_id] = whole_sale_price;
    }

    /* Look at demand - from Chi et al 2009 Technological Forecasting & Social Change paper */
    tot_exports = 0.0;
    export_ts = (int)(IndustryArray[oilprod_id].params[export_ts_id]);
    if (export_ts > -1) {
		tot_exports = tsEval(bm->export_ts_file, IndustryArray[oilprod_id].params[export_ts_id], bm->t); // time series read
	}
    demand_grow_rate = IndustryArray[oilprod_id].params[demand_growth_rate_id];
    national_demand = IndustryArray[oilprod_id].params[init_demand_id] * exp(num_years * demand_grow_rate);  // could also do a time series read here too
    market_consumption_of_product = IndustryArray[oilprod_id].params[market_coefft_id] * pow(whole_sale_price, IndustryArray[oilprod_id].params[consume_coefft_id]) * IndustryArray[oilprod_id].params[prop_national_demand_id] * (national_demand + tot_exports);
    demand = market_consumption_of_product; // Use this for now until corrected by a different model
    IndustryArray[oilprod_id].sector_demand += demand;

    // Update total revenue to the company from sales
    revenue = whole_sale_price * min(market_consumption_of_product, bm->boxes[b].land.indust_prod[oilprod_id]);
    bm->boxes[b].land.indust_profit[oilprod_id] = revenue - IndustryArray[oilprod_id].params[cost_id] * tot_cost;

    // Emission rates
    bm->boxes[b].land.atm_emissions[oilprod_id] = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[oilprod_id] = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[oilprod_id] = bm->boxes[b].land.indust_prod[oilprod_id] * IndustryArray[oilprod_id].params[liquidwaste_rate_id];

    // Release contaminants - from spills (either operational or catastrophic)
    if(bm->track_contaminants){
        Gain_Spill_Contaminants(bm, b, oilprod_id);
    }
    
    // Update proved reserves - use explore_cost_scalar as discovery_rate
    new_reserve = explore_cost_scalar * bm->boxes[b].land.prop_undiscovered * bm->boxes[b].land.reserve; // new discoveries
    if (new_reserve > bm->boxes[b].land.reserve * bm->boxes[b].land.prop_undiscovered)
        new_reserve = bm->boxes[b].land.reserve * bm->boxes[b].land.prop_undiscovered;
    prop_discovered = new_reserve / bm->boxes[b].land.reserve * bm->boxes[b].land.prop_undiscovered;
    bm->boxes[b].land.prop_undiscovered *= (1.0 - prop_discovered);
    IndustryArray[oilprod_id].params[proved_reserves_id] += new_reserve;
    
    // Update overall reserve demand ratio records
    if(b == bm->last_land_box) {
        IndustryArray[oilprod_id].reserve_demand_ratio[bm->land_memory_period] = IndustryArray[oilprod_id].params[proved_reserves_id] / (IndustryArray[oilprod_id].sector_demand + small_num);
        IndustryArray[oilprod_id].production_ratio[bm->land_memory_period] = IndustryArray[oilprod_id].params[proved_reserves_id] / (IndustryArray[oilprod_id].sector_prod + small_num);
    }
    
    return;
}

/*
 * \brief Get energy prices - oil and renewables (based on Chi et al 2009 Technological Forecasting & Social Change paper)
 *
 */
void do_energy_substitution(MSEBoxModel *bm, FILE *llogfp) {
    int energygen_id = TerrestrialPrms.IndustryIds[job_energy_id];
    int oilprod_id = TerrestrialPrms.IndustryIds[job_oil_id];
    double step1;
    double time_term = floor(bm->dayt / 365.0);
    
    if (!TerrestrialPrms.flag_dynamic_energy)
        return;
    
    // First find substitutions
    step1 = IndustryArray[oilprod_id].params[price_subcoefft_id] * log(IndustryArray[oilprod_id].sector_prod) + IndustryArray[oilprod_id].params[ptime_coefft_id] * time_term + IndustryArray[oilprod_id].params[price_const_id] + IndustryArray[oilprod_id].params[cross_coefft_id] * log(IndustryArray[energygen_id].sector_prod);
    
    IndustryArray[oilprod_id].params[prop_national_demand_id] = exp(step1);
    if (IndustryArray[oilprod_id].params[prop_national_demand_id] < 0.0)
        IndustryArray[oilprod_id].params[prop_national_demand_id] = 0.0;
    if (IndustryArray[oilprod_id].params[prop_national_demand_id] > 0.0)
        IndustryArray[oilprod_id].params[prop_national_demand_id] = 1.0;
    
    step1 = IndustryArray[energygen_id].params[price_coefft_id] * log(IndustryArray[energygen_id].sector_prod) + IndustryArray[energygen_id].params[ptime_coefft_id] * time_term + IndustryArray[energygen_id].params[price_const_id] + IndustryArray[energygen_id].params[cross_coefft_id] * log(IndustryArray[oilprod_id].sector_prod);
    
    IndustryArray[energygen_id].params[prop_national_demand_id] = exp(step1);
    if (IndustryArray[energygen_id].params[prop_national_demand_id] < 0.0)
        IndustryArray[energygen_id].params[prop_national_demand_id] = 0.0;
    if (IndustryArray[energygen_id].params[prop_national_demand_id] > 0.0)
        IndustryArray[energygen_id].params[prop_national_demand_id] = 1.0;
    
    return;
}

/*
 * \brief Do energy sector - renewables (refineries in heavy industry routine)
 * TODO: in FUTURE - distinguish types (wind vs solar vs hydro etc)
 */
void do_energy(MSEBoxModel *bm, int b, FILE *llogfp) {
    int energygen_id = TerrestrialPrms.IndustryIds[job_energy_id];
    double tech_effeciency_rate = IndustryArray[energygen_id].params[tech_efficiency_rate_id];
    
    // Degrade what is there due to industrial decay
    bm->boxes[b].land.num_indust_sites[energygen_id] *= (1.0 - IndustryArray[energygen_id].params[degrade_rate_id]);
    
    // Do any new builds
    bm->boxes[b].land.num_indust_sites[energygen_id] += IndustryArray[energygen_id].params[infrastructure_invest_id] * bm->boxes[b].land.demand[energygen_id] * bm->humandt;
    
    // Get production
    bm->boxes[b].land.indust_prod[energygen_id] = IndustryArray[energygen_id].params[extraction_rate_id] * tech_effeciency_rate * bm->boxes[b].land.num_indust_sites[energygen_id];
    bm->boxes[b].land.indust_profit[energygen_id] =  bm->boxes[b].land.indust_prod[energygen_id] * IndustryArray[energygen_id].params[resource_price_id] - IndustryArray[energygen_id].params[cost_id] * bm->boxes[b].land.indust_prod[energygen_id];

    IndustryArray[energygen_id].sector_prod += bm->boxes[b].land.indust_prod[energygen_id];
    IndustryArray[energygen_id].sector_profit += bm->boxes[b].land.indust_profit[energygen_id];
    
    // Get emissions
    bm->boxes[b].land.atm_emissions[energygen_id] = bm->boxes[b].land.indust_prod[energygen_id] * IndustryArray[energygen_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[energygen_id] = bm->boxes[b].land.indust_prod[energygen_id] * IndustryArray[energygen_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[energygen_id] = bm->boxes[b].land.indust_prod[energygen_id] * IndustryArray[energygen_id].params[liquidwaste_rate_id];
    
    return;
}

/*
 * \brief Do heavy industry - based on simple oil production model for now
 *
 */
void do_heavy_industry(MSEBoxModel *bm, int b, FILE *llogfp) {
    int refinery_id = TerrestrialPrms.IndustryIds[job_heavyindustry_id];
    double operational_coefft = IndustryArray[refinery_id].params[operational_coefft_id];
    double bias = IndustryArray[refinery_id].params[bias_id];
    double cv = IndustryArray[refinery_id].params[CV_id];
    double adjust_speed = IndustryArray[refinery_id].params[adjust_speed_id];
    double potential_prod;
    double short_run_coefft = IndustryArray[refinery_id].params[short_run_coefft_id];
    double base_prod_cost, prod_unit_cost, damage_cleanup_cost, jobs, wages, live_local, inertia, stochastic_component, tot_cost, prop_yr_producing;
    int this_city = bm->boxes[b].land.city_id;
    
    // Get production by existing industry
    double last_production = bm->boxes[b].land.indust_prod[refinery_id];
    
    // Base days operational and closed based on volume of product coming in
    double days_operating = (bm->boxes[b].land.hvyindust_days_op - bm->boxes[b].land.hvyindust_period_closed) * bm->boxes[b].land.num_indust_sites[refinery_id];
    if(days_operating < 0.0)
        days_operating = 0.0;
    prop_yr_producing = pow(days_operating, operational_coefft);
    inertia = pow(last_production,adjust_speed);
    potential_prod = exp(short_run_coefft) * bm->boxes[b].land.demand[refinery_id] * IndustryArray[refinery_id].params[resource_price_id] * prop_yr_producing * inertia;
    stochastic_component = random_variance(bm->flag_land_rnd_type, potential_prod, bias, cv);
    bm->boxes[b].land.indust_prod[refinery_id] = stochastic_component * potential_prod;
    IndustryArray[refinery_id].sector_prod += bm->boxes[b].land.indust_prod[refinery_id];
    IndustryArray[refinery_id].sector_profit += bm->boxes[b].land.indust_profit[refinery_id];

    // Production costs
    base_prod_cost = IndustryArray[refinery_id].params[base_op_cost_id];
    if(potential_prod)
        prod_unit_cost = base_prod_cost * IndustryArray[refinery_id].params[prod_coefft_id] / potential_prod;
    else
        prod_unit_cost = base_prod_cost;  // as includes capital and offsets etc can't turn off even if stop production for a while
    
    // Emission and waste rates
    bm->boxes[b].land.atm_emissions[refinery_id] = bm->boxes[b].land.indust_prod[refinery_id] * IndustryArray[refinery_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[refinery_id] = bm->boxes[b].land.indust_prod[refinery_id] * IndustryArray[refinery_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[refinery_id] = bm->boxes[b].land.indust_prod[refinery_id] * IndustryArray[refinery_id].params[liquidwaste_rate_id];
    
    // Release contaminants
    if(bm->track_contaminants){
        Gain_Spill_Contaminants(bm, b, refinery_id);
        Gain_Chronic_Contaminants(bm, b, refinery_id);
    }
    
    // Damage clean up costs
    bm->boxes[b].land.damage_rate[refinery_id] = IndustryArray[refinery_id].params[infrastruct_damage_rate_id] * bm->boxes[b].land.infrastruct[refinery_id] + IndustryArray[refinery_id].params[op_damage_rate_id] * bm->boxes[b].land.days_operating;
    damage_cleanup_cost = bm->boxes[b].land.damage_rate[refinery_id] * IndustryArray[refinery_id].params[damage_cost_id] * bm->humandt;
    
    // Calculate workers involved and how many live in region
    jobs = bm->boxes[b].land.indust_prod[refinery_id] * IndustryArray[refinery_id].params[crew_per_prod_id];
    wages = jobs * IndustryArray[refinery_id].params[avg_annual_salary_id];
    live_local = jobs * IndustryArray[refinery_id].params[prop_localhousing_id];
    
    // Update local demography - allocate those who are resident in the system to the relevant urban component
    check_residency(bm, refinery_id, live_local, this_city);
    
    // Update costs
    tot_cost = prod_unit_cost * bm->boxes[b].land.indust_prod[refinery_id] + wages + damage_cleanup_cost;
    bm->boxes[b].land.indust_profit[refinery_id] = bm->boxes[b].land.indust_prod[refinery_id] * IndustryArray[refinery_id].params[resource_price_id] - IndustryArray[refinery_id].params[cost_id] * tot_cost;
    
    return;
}
                         
/*
* \brief Do service industries
*
*/
void do_services(MSEBoxModel *bm, int b, FILE *llogfp) {
    double local_indust_prod = 0.0;
    //double tradeable_indust_prod = 0.0;
    //double local_income = 0.0;
    int this_city = bm->boxes[b].land.city_id;
    int services_id = TerrestrialPrms.IndustryIds[job_services_id];
    //int crop_id = TerrestrialPrms.IndustryIds[job_agricult_id];
    //int tour_id = TerrestrialPrms.IndustryIds[job_tourism_id];
    //int fishfarm_id = TerrestrialPrms.IndustryIds[job_aquacult_id];
    //int fishing_id = TerrestrialPrms.IndustryIds[job_fisheries_id];
    int ethnic_grp = bm->K_max_num_ethnic_groups;
    int njobs;
    double this_prod, this_profit, service_capital_invest, service_capital_depreciation, service_output;
    
    // Find local production and GDP
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        this_prod = bm->boxes[b].land.indust_prod[njobs];
        this_profit = bm->boxes[b].land.indust_profit[njobs];
        local_indust_prod += this_prod;
        
        // GDP components - update for later
        Settlements[this_city].tot_GDP[ethnic_grp] += (IndustryArray[njobs].params[resource_price_id] * this_prod);
        Settlements[this_city].trade_GDP[ethnic_grp] += (IndustryArray[njobs].params[resource_price_id] * this_prod * IndustryArray[njobs].params[flag_tradeable_id]);
        Settlements[this_city].tot_income += this_profit;
        Settlements[this_city].indust_income += (this_profit * IndustryArray[njobs].params[flag_tradeable_id] * IndustryArray[njobs].params[trades_weighting_id]);
    }
    
    // Do service activities
    service_capital_depreciation = bm->boxes[b].land.service_capital / IndustryArray[services_id].params[avg_life_capital_id];
    service_capital_invest = local_indust_prod * IndustryArray[services_id].params[prop_indust_2_services_id];
    bm->boxes[b].land.service_capital += ( service_capital_invest - service_capital_depreciation ) * bm->humandt;
    service_output = bm->boxes[b].land.service_capital * IndustryArray[services_id].params[prop_capacity_util_id] / IndustryArray[services_id].params[service_cap_ratio_id];  // was service_capital_output_ratio
    if ( service_output < 0.0 ) {
        service_output = 0.0;
    }
    bm->boxes[b].land.indust_prod[services_id] = service_output;
    IndustryArray[services_id].sector_prod += service_output;
    Settlements[this_city].service_GDP[ethnic_grp] += service_output * IndustryArray[services_id].params[resource_price_id];
    
    // Emission and waste rates
    bm->boxes[b].land.atm_emissions[services_id] = bm->boxes[b].land.indust_prod[services_id] * IndustryArray[services_id].params[emission_rate_id];
    bm->boxes[b].land.solid_waste[services_id] = bm->boxes[b].land.indust_prod[services_id] * IndustryArray[services_id].params[solidwaste_rate_id];
    bm->boxes[b].land.liquid_waste[services_id] = bm->boxes[b].land.indust_prod[services_id] * IndustryArray[services_id].params[liquidwaste_rate_id];
    
    return;
}

/*
 * \brief Do ports for and industry sectors - size of ports and employment
 * TODO: in FUTURE - allow for Port closure
 *
 */
void do_ports(MSEBoxModel *bm, int b, FILE *llogfp) {
    int this_city = bm->boxes[b].land.city_id;
    double jobs_scalar, live_local, jobs;
    int port_id = TerrestrialPrms.IndustryIds[job_shipping_id];
    
    // Upscale existing ports
    if ((TerrestrialPrms.tot_ship_moves > TerrestrialPrms.shipload_thresh_inc) && (bm->boxes[b].land.port_cover > 0.0) && (bm->boxes[b].land.port_cover < 1.0)) {
        bm->boxes[b].land.port_cover = IndustryArray[land_port_id].params[infrastructure_invest_id] * bm->humandt * TerrestrialPrms.tot_ship_moves / TerrestrialPrms.shipload_thresh_inc;
        
        if (bm->boxes[b].land.port_cover > 1.0)
            bm->boxes[b].land.port_cover = 1.0;
        
        jobs_scalar = TerrestrialPrms.tot_ship_moves / TerrestrialPrms.shipload_thresh_inc;
    }
    
    // Record coastal infrastructure - coastal hardening
    bm->boxes[b].land.coastal_protection += bm->boxes[b].land.port_cover * TerrestrialPrms.hardening_scalar;
    
    // Look at jobs
    if ((TerrestrialPrms.tot_ship_moves >= TerrestrialPrms.port_minthresh) && (TerrestrialPrms.tot_ship_moves < TerrestrialPrms.shipload_thresh_inc))
        jobs_scalar = 1.0;
    else if (TerrestrialPrms.tot_ship_moves < TerrestrialPrms.port_minthresh)
        jobs_scalar = TerrestrialPrms.port_minthresh;
         
    jobs = bm->boxes[b].land.port_cover * jobs_scalar * IndustryArray[port_id].params[op_per_area_id];
    live_local = jobs * IndustryArray[port_id].params[prop_localhousing_id];
    check_residency(bm, port_id, live_local, this_city);

    
    return;
}

/*
 * \brief Do shipping sector - movements, impacts and management actions
 *
 */
void do_shipping(MSEBoxModel *bm, FILE *llogfp) {
    int shipping_id = TerrestrialPrms.IndustryIds[job_shipping_id];
    int b, sz, otherb, num_ships, sp, cohort, sz_hit, nt, draught_sz;
    double shipping_area, tot_emmissions, tot_litter, tot_leakage, tot_noise;
    
    // Initialise transits
    TerrestrialPrms.tot_ship_moves = 0.0;
    for ( b = 0; b < bm->nbox; b++ ) {
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            bm->boxes[b].land.ship_num[sz] = bm->boxes[b].land.new_ship_num[sz];
            bm->boxes[b].land.ship_transits[sz] = 0.0;
            bm->boxes[b].land.new_ship_num[sz] = 0.0;
            
        }
        
        if(bm->humandt > (86400.0 * 0.25))
            bm->boxes[b].land.ship_num[0] = 0.0;  // As ones from last time have all gone home (and assume rec boats are only of the smallest size class)

    }
    
    // Calculate shipping load
    Calculate_Ship_Load(bm, llogfp);
    
    // Find transits
    for ( b = 0; b < bm->nbox; b++ ) {
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            num_ships = bm->boxes[b].land.ship_num[sz];
            // Mark transit beginnings
            bm->boxes[b].land.ship_transits[sz] = num_ships;
            for ( otherb = 0; otherb < bm->nbox; otherb++ ) {
                bm->boxes[b].land.ship_transits[sz] += ShippingArray.TransitMatrix[sz][otherb][b] * num_ships; // Mark transit end-points
                bm->boxes[otherb].land.new_ship_num[sz] += ShippingArray.TransitMatrix[sz][b][otherb] * num_ships; // Assign starting ships to their end points
            }
            TerrestrialPrms.tot_ship_moves += (bm->boxes[b].land.ship_transits[sz] - num_ships); // As don't want to
        } // TODO: Transits intentionally smeared so do not need to track route, but do we end up with holes on ship routes?
    }

    // Have to wait to the end so that all end-point moves done
    for ( b = 0; b < bm->nbox; b++ ) {
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            num_ships = bm->boxes[b].land.ship_num[sz];
            TerrestrialPrms.tot_ship_moves += (bm->boxes[b].land.ship_transits[sz] - num_ships); // As don't want to double count ships
        }
    }

    // Once have all the transits then do impacts and get emissions (except for invading species which done via invasion code instead)
    for ( b = 0; b < bm->nbox; b++ ) {
        // Get vessel transits
        shipping_area = 0.0;
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            shipping_area += bm->boxes[b].land.ship_transits[sz] * ShippingArray.vessel_size[sz];
        }

        // Impacts - physical benthic damage from propellers (scouring and the resuspension of sediment) and anchors
        Find_Shipping_Resuspension(bm, b, shipping_area, llogfp);
        
        for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
            for(cohort=0; cohort<FunctGroupArray[sp].numCohortsXnumGenes; cohort++){

        // Impacts - physical benthic damage from propellers (scouring and the resuspension of sediment) and anchors
                Find_Shipping_Damage(bm, sp, cohort, b, shipping_area, llogfp);
                
        // Vessel strike - on turtles, whales, dugong and other mammals
                Vessel_Strikes(bm, sp, cohort, b, shipping_area, llogfp);
        
        // Disturbance due to noise and light
                Vessel_Disturbance(bm, sp, cohort, b, shipping_area, llogfp);

            }
        }
        
        // Collision with other boats and ships
        sz_hit = Collision_Risk(bm, b, shipping_area, &draught_sz, llogfp);

        /* Contaminant injections - release of coal dust, rubbish, sewage, anti-fouling agents and non-synthetic compounds such as oil and heavy metals */
        if(bm->track_contaminants){
        // Contaminant injection from spills and collisions
            if (sz_hit > -1)
                Gain_Collision_Contaminants(bm, b, sz_hit, draught_sz);
            
        // Loading spills
            Gain_Spill_Contaminants(bm, b, shipping_id);
        
        // Anti-fouling release
            Gain_Chronic_Contaminants(bm, b, shipping_id);
        
        }
        
        // Emissions
        tot_emmissions = 0.0;
        tot_litter = 0.0;
        tot_leakage = 0.0;
        tot_noise = 0.0;
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            tot_emmissions += bm->boxes[b].land.ship_transits[sz] * IndustryArray[shipping_id].transport_emissions[sz];
            tot_litter += bm->boxes[b].land.ship_transits[sz] * IndustryArray[shipping_id].params[solidwaste_rate_id];
            tot_leakage += bm->boxes[b].land.ship_transits[sz] * IndustryArray[shipping_id].params[liquidwaste_rate_id];
            tot_noise += bm->boxes[b].land.ship_transits[sz] * IndustryArray[shipping_id].params[noise_rate_id];
        }
        bm->boxes[b].land.atm_emissions[shipping_id] = tot_emmissions;
        bm->boxes[b].land.solid_waste[shipping_id] = tot_litter;
        bm->boxes[b].land.liquid_waste[shipping_id] = tot_leakage;
        bm->boxes[b].land.noise[shipping_id] = tot_noise;
    }
    
    /* Management mitigation
     Introduction of vessels that are wider and shallower (result in less environmental impact than existing deep draught ships).
     Integrated monitoring program near major shipping routes, to measure the chronic impacts of shipping on species and habitats.
     Implement the proposed vessel strike and noise level controls to minimise harm to marine wildlife.
    */
    
    // Change vessel types so less bottom impact
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        ShippingArray.vessel_size[sz] = Shipping_Scalar(bm, vesselsize_id, 1, sz, llogfp);
    }
    
    // Change vessel characteritstics so less emissions
    IndustryArray[shipping_id].params[solidwaste_rate_id] = Shipping_Scalar(bm, solidwaste_rate_id, 0, 0, llogfp);  // litter
    IndustryArray[shipping_id].params[liquidwaste_rate_id] = Shipping_Scalar(bm, liquidwaste_rate_id, 0, 0, llogfp);  // low level leakage
    IndustryArray[shipping_id].params[noise_rate_id] = Shipping_Scalar(bm, noise_rate_id, 0, 0, llogfp);
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        IndustryArray[shipping_id].transport_emissions[sz] = Shipping_Scalar(bm, transport_id, 1, sz, llogfp);
    }
    
    // Additional shipping channels and port infrastructure to reduce collision risks
    for ( nt = 0; nt < ShippingArray.numchange[channel_id]; nt++) {
        if (ShippingArray.change_done[channel_id][nt] == FALSE) {
            if (( bm->dayt + bm->humandt) > ShippingArray.changeStart[channel_id][nt]) {  // Not gradual as just have an opening day
                
                // Activate the change
                for ( b = 0; b < bm->nbox; b++ )
                    bm->boxes[b].channel_type += ShippingArray.channel_changes[nt][b];
                
                SetTransitionMatrix(bm);
                ShippingArray.change_done[channel_id][nt] = TRUE;
            }
        }
    }


    return;
}


/*
 * \brief Determine shipping loads from ships already present in the system
 *
 */
void Calculate_Ship_Load(MSEBoxModel *bm, FILE *llogfp) {
    int rec_boat_sz = 0; // Assume rec boats are only of the smallest size class
    int njobs, ship_sz, b, sz, this_ramp, this_city, ethnic_grp;
    double amt_exported, amt_imported, exportships, importships, tot_port_cover;
    
    // Reinitialise ship vectors
    Util_Init_1D_Double(ShippingArray.ship_at_sea, bm->K_num_vessel_sizes, 0.0);
    Util_Init_1D_Double(ShippingArray.ship_at_port, bm->K_num_vessel_sizes, 0.0);
    
    // Set volume of shipping dependent on production levels in other industries - and imports
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        amt_exported = IndustryArray[njobs].sector_prod * IndustryArray[njobs].params[prop_export_id];
        amt_imported = tsEval(bm->indust_imports, bm->industry_id[njobs], bm->t);
        
        exportships = amt_exported / IndustryArray[njobs].params[cargo_size_id];
        importships = amt_imported / IndustryArray[njobs].params[cargo_size_id];
        
        ship_sz = IndustryArray[njobs].params[ship_size_id];

        ShippingArray.ship_at_sea[ship_sz] += importships;
        ShippingArray.ship_at_port[ship_sz] += exportships;
    }
    
    
    /* Assign ships to ports and entry points */
    // First find relative port size
    tot_port_cover = 0.0;
    for ( b = 0; b < bm->nbox; b++ ) {
        tot_port_cover += bm->boxes[b].land.port_cover;
        
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            bm->boxes[b].land.ship_num[sz] = 0.0;
        }
    }
    for ( b = 0; b < bm->nbox; b++ ) {
        // Now assign non-recreational boats to ports - pro-rata
        if (bm->boxes[b].land.port_cover ) {
            for ( sz = rec_boat_sz + 1; sz < bm->K_num_vessel_sizes; sz++ ) {
                bm->boxes[b].land.ship_num[sz] += bm->boxes[b].land.port_cover * ShippingArray.ship_at_port[sz] / tot_port_cover;
            }
        }
        
        // Assign non-recreational boats to entry points
        if (bm->boxes[b].land.entry_point == TRUE ) {
            for ( sz = rec_boat_sz + 1; sz < bm->K_num_vessel_sizes; sz++ ) {
                bm->boxes[b].land.ship_num[sz] = ceil(ShippingArray.ship_at_sea[ship_sz] / ShippingArray.num_entry_points);
            }
        }
        
        // Load recreational boating load
        this_ramp =  bm->boxes[b].land.ramp_id;
        if (this_ramp > -1) {
            this_city = bm->boxes[b].land.city_id;
            for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                bm->boxes[b].land.ship_num[rec_boat_sz] += Settlements[this_city].ethnic_pop[ethnic_grp] * ShippingArray.boat_ownership[ethnic_grp];
            }
        }
    }
    
    return;
}


/*
 * \brief Calculate TransitMatrix from shipping lanes
 *
 * TODO: in FUTURE - could read in from ts or 2D map AND also allow for navigation where small boats shouldn't be in deep water etc (due to risk)
 */
void SetTransitionMatrix(MSEBoxModel *bm) {
    int b, nroute, sz, otherb, dist_scalar;
    int num_max_routes = -1;
    double total_connectivity;
    double *route_num_boxes;
    
    if (bm->flagindustry_on < dyn_industry_model)
        return;
    
    // Reinitialise the transition matrix
    Util_Init_3D_Double(ShippingArray.TransitMatrix, bm->K_num_vessel_sizes, bm->nbox, bm->nbox, 0.0);
    
    for (b = 0; b < bm->nbox; b++) {
    // Find entry points
        if (!bm->boxes[b].ship_route)
            bm->boxes[b].land.entry_point = TRUE;

    // Find maximum number of routes
        if ( bm->boxes[b].ship_route > num_max_routes )
            num_max_routes = bm->boxes[b].ship_route;
    }
    route_num_boxes = Util_Alloc_Init_1D_Double(num_max_routes, 0.0);
    
    // Now find number boxes per route and then do allocation
    for (nroute=0; nroute < num_max_routes; nroute++){
        for (b = 0; b < bm->nbox; b++) {
            if ( bm->boxes[b].ship_route == nroute )
                route_num_boxes[nroute] += 1.0;
        }
    }
    
    /* Summation of distance weighted transfers (assume equally likely to go from
       any one part of route to any other part so don't have to track
       individual ships and direction of travel) */

    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        for (b = 0; b < bm->nbox; b++) {
            // Get initial distributions
            for (otherb = 0; otherb < bm->nbox; otherb++) {
                if( bm->Inter_Box_distance[b][otherb] <= bm->humandt * ShippingArray.ship_speed )
                    dist_scalar = 1.0;
                else
                    dist_scalar = bm->humandt * ShippingArray.ship_speed / (bm->Inter_Box_distance[b][otherb] + small_num);
                
                // Assume can use routes with id of same value as size or higher
                if ((bm->boxes[b].ship_route >= sz) && (bm->boxes[otherb].ship_route == bm->boxes[b].ship_route)){
                    if (route_num_boxes[bm->boxes[b].ship_route])
                        ShippingArray.TransitMatrix[sz][b][otherb] += dist_scalar / route_num_boxes[bm->boxes[b].ship_route];
                }
            }
            
            // Normalise
            total_connectivity = 0.0;
            for (otherb = 0; otherb < bm->nbox; otherb++) {
                total_connectivity += ShippingArray.TransitMatrix[sz][b][otherb];
            }
            if (total_connectivity) {
                for (otherb = 0; otherb < bm->nbox; otherb++) {
                    ShippingArray.TransitMatrix[sz][b][otherb] /= total_connectivity;
                }
            }
        }
    }
    
    free1d(route_num_boxes);
    
    return;
    
}



/*
 * \brief Find physical sediment scouring and the resuspension
 *
 */
void Find_Shipping_Resuspension(MSEBoxModel *bm, int b, double shipping_area, FILE *llogfp) {
    double stress_inc = 1.0;
    int sz;
    
    if (bm->resuspension) {
        for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
            stress_inc += ShippingArray.mixing_rate[sz] * bm->boxes[b].land.ship_transits[sz];
        }
        bm->boxes[b].stress = bm->boxes[b].init_stress * stress_inc;
    }
}

/*
 * \brief Find physical benthic damage from propellers and anchors
 *
 */
void Find_Shipping_Damage(MSEBoxModel *bm, int sp, int cohort, int b, double shipping_area, FILE *llogfp) {
    double damage_done = 0.0;
    int den, sz;
    double abundance;
    double num_steps = bm->humandt / bm->dt;

    // Abundance of animal
    if (FunctGroupArray[sp].groupAgeType == AGE_STRUCTURED) {
        den = FunctGroupArray[sp].NumsTracers[cohort];
        abundance = bm->boxes[b].tr[0][den];  // Assume all in the bottom layer
    } else {
        den = FunctGroupArray[sp].totNTracers[cohort];
        abundance = bm->boxes[b].epi[den];
    }
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        damage_done += ShippingArray.damage_rate[sz][sp] * bm->boxes[b].land.ship_transits[sz] * ShippingArray.vessel_size[sz] * abundance / bm->boxes[b].area;
    }

    FunctGroupArray[sp].indust_dead[cohort][b] += damage_done / num_steps;   // Smoothly over the humandt not all in one hit in first dt of each humandt
    
}

/*
 * \brief Find vessel strike - on turtles, whales, dugong and other mammals
 *
 */
void Vessel_Strikes(MSEBoxModel *bm, int sp, int cohort, int b, double shipping_area, FILE *llogfp) {
    double crash_chance = shipping_area * ShippingArray.collision_scalar / bm->boxes[b].area;
    double crash_test = drandom(0.0,1.0);
    int num_steps = ceil(bm->humandt / bm->dt);
    double strike_mort, animal_area, avoid_chance, avoid_test;
    int test_step, anim_sz;
    
    if ( crash_test < crash_chance ) {  // Potential collision due to area covered by shipping movements
        if (FunctGroupArray[sp].isCollisionRisk == TRUE) {
            strike_mort = 0.0;
            for (test_step = 0 ; test_step < num_steps; test_step++) {
                // Use sn to get size to see if bother dodging
                animal_area = FunctGroupArray[sp].speciesParams[influence_area_id];  // effective swept area by the animal exposing it to the collision
                anim_sz = Get_animal_collision_size(bm, sp, cohort, b, llogfp);
                avoid_chance = bm->boxes[b].area / (animal_area * ShippingArray.avoid_animal_scalar[anim_sz] + small_num);
                avoid_test = drandom(0.0,1.0);
                if ( avoid_test > avoid_chance ) { // Vessel strike hits
                    strike_mort += min(1.0, (avoid_test - 1.0));
                }
            }
            // Now spread mortality over humandt so don't get "mortality shock"
            FunctGroupArray[sp].indust_dead[cohort][b] += (strike_mort / num_steps);
        }
    }
    
}


/*
 * \brief Get general size class of the animal for collision purposes
 *
 */
int Get_animal_collision_size(MSEBoxModel *bm, int sp, int cohort, int b, FILE *llogfp){
    int anim_sz = -1;
    int sn = FunctGroupArray[sp].structNTracers[cohort];
    int rn = FunctGroupArray[sp].resNTracers[cohort];
    int topk = bm->boxes[b].nz;
    int shipping_id = TerrestrialPrms.IndustryIds[job_shipping_id];
    double Wgt = bm->boxes[b].tr[topk][sn] + bm->boxes[b].tr[topk][rn];
    double li = Ecology_Get_Size(bm, sp, Wgt, cohort);
    double last_sz = 0.0;
    int li_sz;
    double this_sz_thresh;
    
    for (li_sz = 0; li_sz < IndustryArray[shipping_id].K_num_hitclass; li_sz++) {
        this_sz_thresh = IndustryArray[shipping_id].hitclass_thresh[li_sz];
        if ((li > last_sz) && (li <= this_sz_thresh )) {
            anim_sz = li_sz;
            break;
        }
        last_sz = this_sz_thresh;
    }
    if ((li > last_sz) && (anim_sz < 0))
        anim_sz = IndustryArray[shipping_id].K_num_hitclass - 1;
    
    // Sanity check
    if (anim_sz < 0)
        quit ("Can not have an animal < 0.0 in size - something wrong in Get_animal_collision_size\n");
    
    return anim_sz;
    
}

/*
 * \brief Find disturbance due to noise and light
 *
 */
void Vessel_Disturbance(MSEBoxModel *bm, int sp, int cohort, int b, double shipping_area, FILE *llogfp) {
    double noise_footprint = 0.0;
    double light_footprint = 0.0;
    int sz;
    
    if (!FunctGroupArray[sp].isNoiseEffected && !FunctGroupArray[sp].isLightEffected)
        return;
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
    // Noise induced effects
        noise_footprint += bm->boxes[b].land.ship_transits[sz] * ShippingArray.vessel_noise[sz];
    
    // Light effects
        light_footprint += bm->boxes[b].land.ship_transits[sz] * ShippingArray.light_pollute[sz];
    }
    
    // Apply noise and light effects on biota - noise and light to condition movement or create stress effects on metabolic rates
    if (FunctGroupArray[sp].isNoiseEffected) {
        FunctGroupArray[sp].noise_effect[bm->current_box] = noise_footprint;
    }
    if (FunctGroupArray[sp].isLightEffected) {
        FunctGroupArray[sp].light_effect[bm->current_box] = light_footprint;
    }

}

/*
 * \brief Find potential collisions between vessels (of all sizes)
 *
 */
int Collision_Risk(MSEBoxModel *bm, int b, double shipping_area, int *draught_sz, FILE *llogfp) {
    int sz_hit = -1;
    double crash_chance = shipping_area * ShippingArray.collision_scalar / bm->boxes[b].area;
    double crash_test = drandom(0.0,1.0);
    double avoid_chance, avoid_test, cum_sz_prop, this_sz_prop;
    int collision_done = 0;
    int sz;
    int avg_hull_sz = 0;
    int num_hit = 0;
    
    if ( crash_test < crash_chance ) {  // Potential collision
        bm->boxes[b].land.near_miss++;
        avoid_chance = bm->boxes[b].area / (shipping_area * ShippingArray.avoid_scalar + small_num);
        avoid_test = drandom(0.0,1.0);
        if ( avoid_test > avoid_chance ) { // Collision occurs as avoidance fails
            bm->boxes[b].land.num_collision++;
            // Find size of ships colliding - starting with largest vessel sizes, as they are most likely to be involved
            // Assumes triangular array of probabilities (so don't repeat match-ups that have already failed in reverse order (i.e. don't do medium-large as means large-medium already failed)
            collision_done = 0;
            sz = (bm->K_num_vessel_sizes - 1);
            cum_sz_prop = 0.0;
            avg_hull_sz += sz; // Record size of ships hit so can get final average for calculating depth of spills
            num_hit++;
            while (collision_done < 1) {
                // Look at chance vessel of size sz hits a ship of the other sizes - do probabilisitc draw to see what happen
                this_sz_prop = bm->boxes[b].land.ship_transits[sz] * ShippingArray.vessel_size[sz] / shipping_area;
                cum_sz_prop += this_sz_prop;
                crash_test = drandom(0.0,1.0);
                if (crash_test < cum_sz_prop) {
                    sz_hit = sz; // Size of the largest ship, now find the size of the other ship
                    sz = (bm->K_num_vessel_sizes - 1);
                    cum_sz_prop = 0.0;
                    while (collision_done < 1) {
                        this_sz_prop = bm->boxes[b].land.ship_transits[sz] * ShippingArray.vessel_size[sz] / shipping_area;
                        cum_sz_prop += this_sz_prop;
                        crash_test = drandom(0.0,1.0);
                        if (crash_test < cum_sz_prop) {
                            sz_hit += sz;  // So the final size of the accident = sum of the size of the vessels involved
                            avg_hull_sz += sz;
                            num_hit++;
                        }
                    }
                    collision_done = 1;
                }
            
                // All other options done so must have been two small vessels
                if (!sz && !collision_done) {
                    collision_done = 1;
                    sz_hit = 0;
                }
                sz--;
            }
        }
    }
    
    if (num_hit)
        avg_hull_sz /= num_hit;
    
    *draught_sz = avg_hull_sz;
    
    return sz_hit;
}


/*
 *
 * \brief Get modification of shipping parameters
 *
 * TODO: in FUTURE - may make this depth specific (currently effectively a 2D model so no depth differentiation included)
 *
 */
double Shipping_Scalar(MSEBoxModel *bm, int change_id, int size_based_case, int sz, FILE *llogfp){
	double X_scale = 1.0;
	int nt;
	int now_change = 0;
	double end_date, XmultA, XmultB, Xstart, Xperiod;
    int X_may_change = ShippingArray.changing_prms[change_id];
    double ans = 0.0;
    int shipping_id = TerrestrialPrms.IndustryIds[job_shipping_id];
    
    if ( size_based_case ) {
        switch (change_id) {
            case vesselsize_id:
                ans = ShippingArray.vessel_size[sz];
                break;
            case solidwaste_rate_id:
                ans  = IndustryArray[shipping_id].params[solidwaste_rate_id];
                break;
            case liquidwaste_rate_id:
                ans = IndustryArray[shipping_id].params[liquidwaste_rate_id];
                break;
            case noise_rate_id:
                ans = IndustryArray[shipping_id].params[noise_rate_id];
                break;
            case emission_rate_id:
                ans = IndustryArray[shipping_id].transport_emissions[sz];
                break;
            default:
                quit("No such case\n");
                break;
        }
        
    } else {
        ans = IndustryArray[shipping_id].orig_params[change_id];
    }
    
	if ( X_may_change ) {
        for ( nt = 0; nt < ShippingArray.numchange[change_id]; nt++) {
            if ((ShippingArray.change_done[change_id][nt] == FALSE) && (( bm->dayt + bm->humandt) > ShippingArray.changeStart[change_id][nt])) {
                end_date = (ShippingArray.changeStart[change_id][nt] + ShippingArray.changePeriod[change_id][nt]);
                XmultA = ShippingArray.changes[change_id][nt];
                Xstart = ShippingArray.changeStart[change_id][nt];
                Xperiod = ShippingArray.changePeriod[change_id][nt] + small_num;
                if (now_change > 0)
                    XmultB = ShippingArray.changes[change_id][nt-1];
                else
                    XmultB = 1.0;

                if (end_date < bm->dayt) {
                    /* Change over */
                    X_scale = XmultA;
                } else {
                    /* Change still underway - calculate scaling based on time elapsed
                     since change started */
                    if (XmultA >= XmultB) {
                        X_scale = XmultB + (XmultA - XmultB) * (bm->dayt - Xstart) / Xperiod;
                    } else {
                        X_scale = XmultB - (XmultB - XmultA) * (bm->dayt - Xstart) / Xperiod;
                    }
                }
            } else {
                X_scale = 1.0;
            }
        }
    }
    ans *= X_scale;
    
    return ans;
    
}

/******************************************************************************************************************************************************/
/*
 * Development and Macro-economics
 *
 *****************************************************************************/
/*
 * \brief Do economics and GDP
 *
 */
void do_gdp(MSEBoxModel *bm, FILE *llogfp) {
    int ethnic_grp = bm->K_max_num_ethnic_groups;
    int this_city;
    int services_id = TerrestrialPrms.IndustryIds[job_services_id];
    double local_service_GDP, local_blue_GDP, local_ecoserv_GDP, local_GDP, local_trade_GDP, weight_contribution, step1;
    
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        Settlements[this_city].tot_gdp_per_cap = 0.0;
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            local_service_GDP = Settlements[this_city].service_GDP[ethnic_grp];
            local_blue_GDP = Settlements[this_city].blue_GDP[ethnic_grp];
            local_ecoserv_GDP = Settlements[this_city].ecoserv_GDP[ethnic_grp];
            local_GDP = Settlements[this_city].tot_GDP[ethnic_grp];
            local_trade_GDP = Settlements[this_city].trade_GDP[ethnic_grp];
            if ( Settlements[this_city].population > 0.0 ) {
                Settlements[this_city].tot_gdp_per_cap += ( local_GDP + local_service_GDP + local_blue_GDP + local_ecoserv_GDP )  / Settlements[this_city].population;
            }
            
        // Allocate GDP contributions
            weight_contribution = IndustryArray[services_id].params[indust_grp_weighting_id] * Settlements[this_city].pop_prop[ethnic_grp];
            //if (weight_contribution > 1.0) [ weight_contribution 1.0 ]
            Settlements[this_city].trade_GDP[ethnic_grp] = weight_contribution * local_trade_GDP;
            Settlements[this_city].service_GDP[ethnic_grp] = weight_contribution * local_service_GDP;
            Settlements[this_city].tot_GDP[ethnic_grp] = weight_contribution * (local_GDP + local_service_GDP);
            Settlements[this_city].ecoserv_GDP[ethnic_grp] = HumanPopPrms->C_payout[ethnic_grp] * local_ecoserv_GDP;
            step1 = HumanPopPrms->C_payout[ethnic_grp] * local_ecoserv_GDP;
            Settlements[this_city].gdp_per_cap[ethnic_grp] = weight_contribution * (local_GDP + local_service_GDP + step1) / (Settlements[this_city].ethnic_pop[ethnic_grp] + small_num);
        }
    }
    
    return;
}

/*
 * \brief Do macroeconomic demand and economics
 *
 */
void do_macro_econ(MSEBoxModel *bm, FILE *llogfp) {
    double num_points = 0.0;
    int tour_id = TerrestrialPrms.IndustryIds[job_tourism_id];
    int fishfarm_id = TerrestrialPrms.IndustryIds[job_aquacult_id];
    int njobs, ethnic_grp, this_city, otherjobs, land_use_id;
    double tot_demand, wealth_influences, domestic_k, domestic_demand, step1, outside_demand, demand_change, this_consump_coefft, rel_demand_change, import_k,
        sector_imports, new_imports, job_k, new_jobs, final_jobs, tot_jobs, tot_new_jobs, rel_construct, time_diff,
        land_dens_sensitive, land_qual_sensitive, use_density, cells_required_orig,
        this_cells_required, tot_suit, tot_suit_orig, step2, step3, step4, tot_natforest_suit;
    
    if(verbose > 2)
       printf("Do macroeconomics\n");
   
   // Get overall existing employment and joblessness
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        HumanPopPrms->employed[njobs] = 0.0;
        HumanPopPrms->unemployed[njobs] = 0.0;
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            HumanPopPrms->gdp_per_cap[ethnic_grp] = 0.0;
        }
        IndustryArray[njobs].params[tot_employed_id] = 0.0;
        for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
            HumanPopPrms->employed[njobs] += Settlements[this_city].job[njobs].employed;
            HumanPopPrms->unemployed[njobs] += Settlements[this_city].job[njobs].unemployed;
            IndustryArray[njobs].params[tot_employed_id] += Settlements[this_city].job[njobs].employed;
            if(!njobs ){ // As only need this done once per settlement type not for every job type
                for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
                    HumanPopPrms->gdp_per_cap[ethnic_grp] += Settlements[this_city].gdp_per_cap[ethnic_grp];
                }
            }
        }
        HumanPopPrms->rel_employed[njobs] = HumanPopPrms->employed[njobs] / (HumanPopPrms->employed[njobs] + HumanPopPrms->unemployed[njobs] + small_num);
    }
    HumanPopPrms->gdp_per_cap[ethnic_grp] /= num_points;
   
    /* Get new demand for the different industries
       Start with doing the overall/regional economics for tourism, fisheries, forestry, farming, mining, and other industries */
    
    tot_natforest_suit = SuitabilityArray->tot_suitability[land_wetland_id][expect_id] + SuitabilityArray->tot_suitability[land_forest_id ][expect_id];

   for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
    // Inter sector demand (like value add)
       tot_demand = 0.0;
       for (otherjobs = 0; otherjobs < bm->K_max_num_occupations; otherjobs++) {
           tot_demand += IndustryArray[njobs].demand_coefft[otherjobs] * IndustryArray[otherjobs].sector_prod;
        }
       wealth_influences = IndustryArray[njobs].params[wealth_coeffts_id];
       domestic_k = IndustryArray[njobs].params[domestic_coeffts_id];
       domestic_demand = 0.0;
       if (TerrestrialPrms.gdp_demand == FALSE) {
           domestic_demand = domestic_k * exp(wealth_influences * ( IndustryArray[njobs].tot_rel_employment - IndustryArray[njobs].tot_rel_employment_orig )) * HumanPopPrms->overall_tot_population;
       } else {
           for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
               this_consump_coefft = IndustryArray[njobs].consump_coefft[ethnic_grp];
               step1 = IndustryArray[njobs].params[domestic_k_id] * exp( this_consump_coefft * (HumanPopPrms->gdp_per_cap[ethnic_grp] - HumanPopPrms->gdp_per_cap_orig[ethnic_grp])) * HumanPopPrms->tot_population[ethnic_grp];
               domestic_demand += step1;
           }
       }
       
       outside_demand = TerrestrialPrms.external_demand[njobs];
       tot_demand += domestic_demand + outside_demand;
       
       if(njobs == tour_id)
           tot_demand = IndustryArray[njobs].params[demand_id];
       
       demand_change = tot_demand - IndustryArray[njobs].params[old_demand_id];
       rel_demand_change = demand_change / (IndustryArray[njobs].params[old_demand_id] + small_num);
       if (rel_demand_change > IndustryArray[njobs].params[max_econ_growrate_id]) {
           rel_construct = floor(rel_demand_change / IndustryArray[njobs].params[max_econ_growrate_id]);
           tot_demand = (1.0 + IndustryArray[njobs].params[max_econ_growrate_id]) * IndustryArray[njobs].params[old_demand_id];  // constrain growth to plausible levels
           demand_change = tot_demand - IndustryArray[njobs].params[old_demand_id];  // recalculate resulting new demand

           // However start construction phase for industry expansion
           if (!IndustryArray[njobs].params[construct_phase_id]) {
               IndustryArray[njobs].params[construct_phase_id] = 1;
               IndustryArray[njobs].params[construct_phase_start_id] = bm->dayt;
               IndustryArray[njobs].params[construct_alloc_id] = rel_construct;
           }
       }
       IndustryArray[njobs].params[demand_id] = tot_demand;

       import_k = IndustryArray[njobs].params[import_coefft_id];
       sector_imports = IndustryArray[njobs].params[sector_import_id];
       new_imports = import_k * demand_change;
       IndustryArray[njobs].params[tot_imports_id] = sector_imports + new_imports;
           
       job_k = IndustryArray[njobs].params[employ_coefft_id];
       tot_jobs = IndustryArray[njobs].params[tot_num_jobs_id];
       new_jobs = demand_change * job_k;
       final_jobs = tot_jobs + new_jobs;
       if (final_jobs < 0.0)
           final_jobs = 0.0;

       tot_new_jobs = final_jobs - IndustryArray[njobs].params[tot_employed_id];
       if ( tot_new_jobs > 0.0 )
           IndustryArray[njobs].params[tot_jobs_avail_id] = tot_new_jobs;
       IndustryArray[njobs].params[tot_num_jobs_id] = final_jobs;
  
       // land-use densities
       land_use_id = IndustryArray[njobs].params[landuse_id];
       land_dens_sensitive = SuitabilityArray->land_dens_sensitivity[land_use_id];
       land_qual_sensitive = SuitabilityArray->land_qual_sensitivity[land_use_id];
       use_density = SuitabilityArray->sector_use_density[land_use_id];
       cells_required_orig = SuitabilityArray->cells_required[land_use_id][hist_id];
       this_cells_required = cells_required_orig;
       if (use_density > 0){
           this_cells_required = final_jobs / use_density;
       }
       
       tot_suit = SuitabilityArray->tot_suitability[land_use_id][expect_id];
       tot_suit_orig = SuitabilityArray->tot_suitability[land_use_id][hist_id];
       if (tot_suit > IndustryArray[njobs].params[max_tot_suit_id]) {
           if ( njobs != fishfarm_id )
               tot_suit = IndustryArray[njobs].params[max_tot_suit_id];
           else
               tot_suit = 0.0;
       }
       if (tot_suit_orig > IndustryArray[njobs].params[max_tot_suit_id]) {
           tot_suit_orig = IndustryArray[njobs].params[max_tot_suit_id];
       }

       step3 = tot_suit * tot_suit_orig;
       if ( step3 == 0.0 )
           step3 = 1.0;
       step4 = this_cells_required * tot_suit_orig;
       if ( step4 == 0.0 )
           step4 = 1.0;
  
       step1 = pow(((tot_suit * tot_natforest_suit) / step3), land_dens_sensitive);
       step2 = pow(((tot_suit * cells_required_orig) / step4), land_qual_sensitive);
       if ((step1 * step2) > (1.0 + TerrestrialPrms.max_density_inc_rate)) {
           step1 = 1.0;
           step2 = 1.0 + TerrestrialPrms.max_density_inc_rate;
           // TODO: in FUTURE - bound step1 and step2 so can't get ridiculous numbers, then can remove kludge based on max_density_inc_rate
       }
       use_density = 1.0;
       if (this_cells_required > 0.0) {
           use_density = ( final_jobs / this_cells_required ) * step1 * step2;
       }
  
       IndustryArray[njobs].params[use_density_id] = use_density;
       SuitabilityArray->cells_required[land_use_id][expect_id] = this_cells_required;
       
       // Check to see if construction phase ends
       time_diff = bm->dayt - IndustryArray[njobs].params[construct_phase_start_id];
       if (IndustryArray[njobs].params[construct_phase_id] && (time_diff > IndustryArray[njobs].params[construct_period_id])) {
           IndustryArray[njobs].params[construct_phase_id] = 0;
       }
  
    }
    TerrestrialPrms.urban_cells_required = HumanPopPrms->overall_tot_population / HumanPopPrms->urban_use_density;

    return;
}
   
/******************************************************************************************************************************************************/
/*
 * Calculate indicators for output
 *
 *****************************************************************************/
/*
 * \brief Get Blue carbon indices
 *
 */
void get_C(MSEBoxModel *bm, int b, FILE *llogfp) {
    int forest_guild = bm->forest_guild_id;
    int sp, sp_id, nc, nf, stage;
    int mangrove_guild = bm->mangrove_guild_id, sel_curve;
    double mass_tree, max_mangrove_level, fish_biomass, this_fish_biom, li, sel, cover_biomass_C, forest_step, plantation_step;
    double mangrove_biom = 0.0;
    double fish_step = 0.0;
    double max_sel = 0.0;
    double max_li = 0.0;

    /*    // TODO: CHECK how this param is supposed go be used
    double h_per_wood;
    
    if (bm->flag_explict_forest)
        h_per_wood = FunctGroupArray[forest_guild].speciesParams[harvest_per_area_wood_id];
    else
        h_per_wood = TerrestrialPrms.harvest_per_area_wood;
    */
    
    if(verbose > 2)
       printf("Calculate C\n");
   
    mass_tree = 0.0;
    if (mangrove_guild >= 0) {
        max_mangrove_level = bm->boxes[b].area * FunctGroupArray[mangrove_guild].speciesParams[mass_per_area_wood_id];
   
        if ( bm->boxes[b].land.forest_state == shrub_state_id ) {
            mass_tree = FunctGroupArray[mangrove_guild].speciesParams[mass_per_area_wood_id] * FunctGroupArray[mangrove_guild].speciesParams[rel_small_tree_size_id];
        }
        if ( bm->boxes[b].land.forest_state == tree_state_id ) {
            mass_tree = FunctGroupArray[mangrove_guild].speciesParams[mass_per_area_wood_id];
        }
    }
    
    // Biomass C-pool - mobile living biomass too volatile so don't count toward the Blue-C pool (except for corals, seagrass, mangroves, forest etc)
    for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
        if (FunctGroupArray[sp].groupType == MANGROVES){
            sp_id = (int)(FunctGroupArray[sp].speciesParams[mangroveID_id]);
            for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                mangrove_biom += MangrovePrm[sp_id].forest_cover[nc] * FunctGroupArray[sp].speciesParams[mass_per_area_wood_id];
            }
        } else if (FunctGroupArray[sp].isFished == TRUE) {
            // Get individual size for selectivity call and local biomass
            max_sel = 0.0;
            max_li = 0.0;
            fish_biomass = 0.0;
            for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                this_fish_biom = 0.0;
                Get_LocalBio_and_Size(bm, sp, nc, b, &this_fish_biom, &li);
                if (li > max_li)
                    max_li = li;
                fish_biomass += this_fish_biom;
            }

            // Get selectivity
            for (nf = 0; nf < bm->K_num_fisheries; nf++) {
                stage = FunctGroupArray[sp].numStages - 1;
                sel_curve = (int) (bm->FISHERYprms[nf][selcurve_id]);
                sel = Get_Selectivity(bm, sp, stage, nf, max_li, sel_curve, 0.0, 0.0);
                if (sel > max_sel)
                    max_sel = sel;
            }
            
            fish_step += (fish_biomass * max_sel);
        }
    }

    bm->boxes[b].land.bluebiom_C = (mg_2_tonne * mangrove_biom / TerrestrialPrms.prop_C) / 1000000.0; // So now in in t/km2
    bm->boxes[b].land.forest_C = (( bm->boxes[b].area * mass_tree * bm->boxes[b].land.forest_cover * TerrestrialPrms.rel_trunk_density) / TerrestrialPrms.prop_C) / 1000000.0;
    cover_biomass_C = bm->boxes[b].land.bluebiom_C + bm->boxes[b].land.forest_C;
    
    // Other ecologically related indicators
    bm->boxes[b].land.coastal_protection += mangrove_biom / (max_mangrove_level + small_num);
    forest_step = 0.0;
    if ((bm->boxes[b].land.forest_state == shrub_state_id) || (bm->boxes[b].land.forest_state == tree_state_id)) {
        forest_step = bm->boxes[b].area * mass_tree * bm->boxes[b].land.forest_cover * TerrestrialPrms.rel_trunk_density;
    }
    plantation_step = 0.0;
    if ((bm->boxes[b].land.forest_state == plantation_state_id) && (bm->flag_explict_forest)){
        plantation_step = FunctGroupArray[forest_guild].speciesParams[harvest_per_area_wood_id] * bm->boxes[b].area * bm->boxes[b].land.forest_cover * TerrestrialPrms.rel_trunk_density;
        bm->boxes[b].land.plantation_C = bm->boxes[b].land.forest_C;
        
    }
    bm->boxes[b].land.harvestable_resources = forest_step + plantation_step + fish_step;
    bm->boxes[b].land.blueC_value = bm->boxes[b].land.bluebiom_C * TerrestrialPrms.C_value;
    bm->boxes[b].land.forestC_value = bm->boxes[b].land.forest_C * TerrestrialPrms.C_value;
    bm->boxes[b].land.harvestable_forest = forest_step;
    
    bm->boxes[b].land.ecosystem_state = cover_biomass_C + fish_biomass;  // as these are the groups important to tourists
    bm->boxes[b].land.total_C = bm->boxes[b].land.soil_C + bm->boxes[b].land.bluebiom_C + bm->boxes[b].land.forest_C + bm->boxes[b].land.plantation_C;
     
    return;
}

/*
 * \brief Calculating indicators
 *
 */
void calc_new_indicators(MSEBoxModel *bm, FILE *llogfp) {
    double max_num_jobs = (double)(bm->K_max_num_occupations);
    double nboxes = (double)(bm->nbox);
    int this_city, njobs, b;
    int fishing_id = TerrestrialPrms.IndustryIds[job_fisheries_id];
    int logging_id = TerrestrialPrms.IndustryIds[job_forestry_id]; 
   
    if (verbose > 2)
        printf("Calculate new indicators\n");
   
    // Find relative total employment
    HumanPopPrms->tot_employment = 0.0;
    HumanPopPrms->local_income = 0.0;
    HumanPopPrms->indust_income = 0.0;
    
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        IndustryArray[njobs].tot_num_operators = 0.0;
    }
    
    for ( this_city = 0; this_city < bm->K_max_active_cities; this_city++ ) {
        HumanPopPrms->tot_employment += Settlements[this_city].tot_employed;
        HumanPopPrms->local_income += Settlements[this_city].tot_income;
        HumanPopPrms->indust_income += Settlements[this_city].indust_income;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            IndustryArray[njobs].tot_num_operators += IndustryArray[njobs].num_operators[this_city];
        }
    }
    HumanPopPrms->avg_rel_employed = 0.0;
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        HumanPopPrms->avg_rel_employed += HumanPopPrms->rel_employed[njobs];
    }
    HumanPopPrms->avg_rel_employed /= max_num_jobs;

    TerrestrialPrms.avg_biodiversity = 0.0;
    TerrestrialPrms.avg_mangrove_cover = 0.0;
    TerrestrialPrms.avg_coastal_protection = 0.0;
    TerrestrialPrms.harvestable = 0.0;
    TerrestrialPrms.tot_C_bluebiom = 0.0;
    TerrestrialPrms.tot_C_forest = 0.0;
    TerrestrialPrms.tot_C_soil = 0.0;
    TerrestrialPrms.tot_blueC_value = 0.0;
    TerrestrialPrms.tot_forestC_value = 0.0;
    TerrestrialPrms.tot_C_value = 0.0;
    TerrestrialPrms.foregone_effort = 0.0;
    TerrestrialPrms.foregone_logging = 0.0;
    TerrestrialPrms.foregone_indust = 0.0;
    for ( b = 0; b < bm->nbox; b++ ) {
        TerrestrialPrms.avg_biodiversity += (bm->boxes[b].land.biodiversity / nboxes); // TODO: in FUTURE - use relationship building off patch diversity to give overall diversity (beta or gamma or something)
        TerrestrialPrms.avg_mangrove_cover += (bm->boxes[b].land.tot_mangrove_cover / nboxes);
        TerrestrialPrms.avg_coastal_protection += (bm->boxes[b].land.coastal_protection / nboxes);  // This reflects mangroves + built infrastructure
        TerrestrialPrms.harvestable += bm->boxes[b].land.harvestable_resources;
        // Overall carbon tracking
        TerrestrialPrms.tot_C_bluebiom += bm->boxes[b].land.bluebiom_C;
        TerrestrialPrms.tot_C_forest += bm->boxes[b].land.forest_C;
        TerrestrialPrms.tot_C_soil += bm->boxes[b].land.soil_C;
        TerrestrialPrms.tot_C += bm->boxes[b].land.total_C;
        TerrestrialPrms.tot_blueC_value += bm->boxes[b].land.blueC_value;
        TerrestrialPrms.tot_forestC_value += bm->boxes[b].land.forestC_value;
        TerrestrialPrms.tot_C_value += bm->boxes[b].land.total_C * TerrestrialPrms.C_value;
        TerrestrialPrms.foregone_effort += bm->boxes[b].land.foregone_effort;
        TerrestrialPrms.foregone_logging += bm->boxes[b].land.foregone_logging;
        TerrestrialPrms.foregone_indust += bm->boxes[b].land.foregone_indust;
    }
    TerrestrialPrms.tot_harvest = IndustryArray[fishing_id].sector_prod + IndustryArray[logging_id].sector_prod;
   
    return;
}

/******************************************************************************************************************************************************/
/*
 * \brief - Sediment plumes due to land clearing and deforestation
 *
 *****************************************************************************/
 
void do_plumes(MSEBoxModel *bm, int b, FILE *llogfp) {
    int this_shed = bm->boxes[b].land.watershed_id;
    double current_cover = 0.0;
    double mindist = MAXDOUBLE;
    double cover_scalar, new_sed, xdiff, ydiff, dist;
    int surface_layer = 0;
    int deposit_box = 0;
    int otherb, chkbox, nb;
    
    if (!bm->flagIsEstuary)  // Don't do it unless the SED_i tracer exists
        return;
    
    if (bm->boxes[b].land.river_mouth) {
        for (otherb = 0; otherb < bm->nbox; otherb++) {
            if (bm->boxes[b].land.watershed_id == this_shed)
                current_cover += bm->boxes[b].land.forest_cover;
        }
        cover_scalar = bm->boxes[b].land.orig_cover / (current_cover + small_num);
        new_sed = bm->boxes[b].land.orig_flow * cover_scalar;
        bm->boxes[b].land.sed_flow = new_sed;
        
        /* Dope sediment of neighbouring river or coastal watercolumn box - at the surface */
        
        // First of all find place to deposit
        for (chkbox = 0; chkbox < bm->boxes[b].nconn; chkbox++) {
            nb = bm->boxes[b].ibox[chkbox];
            xdiff = bm->boxes[b].inside.x - bm->boxes[nb].inside.x;
            ydiff = bm->boxes[b].inside.y - bm->boxes[nb].inside.y;
            dist = sqrt(xdiff * xdiff + ydiff * ydiff);
            if (dist < mindist) {
                mindist = dist;
                deposit_box = nb;
                surface_layer = bm->boxes[nb].nz - 1;
            }
        }

        bm->boxes[deposit_box].tr[surface_layer][SED_i] += new_sed;
    }
     
    return;
 
}


/******************************************************************************************************************************************************/
/*
 * Output routines
 *
 *****************************************************************************/
/*
 * \brief Set up output file
 *
 */
void set_up_output_landfile(MSEBoxModel *bm, FILE *llogfp) {
   
   // Create output file
	landusefp = Init_LandUse_Stats_File(bm);
    
    return;
}

void Close_Landuse_Output_Files(MSEBoxModel *bm) {
    
    Util_Close_Output_File(landusefp);
 
    return;
}

/**
 *	\brief Routines to initialise the land use indicators output file
 *
 */
static FILE * Init_LandUse_Stats_File(MSEBoxModel *bm) {
	FILE *fid;
	char fname[BMSLEN];
	int njobs, ethnic_grp;
    
	/** Create filename **/
	sprintf(fname, "%sLandUseIndx.txt", bm->startfname);
    
    /** Create file **/
    if ( (fid=Util_fopen(bm, fname, "w")) == NULL )
        quit("Init_LandUse_Stats_File: Can't open %s\n",fname);
    
	/** Column definitions **/
	fprintf(fid, "Time ");
    
    // C related
	fprintf(fid, "total_C total_C_soil tot_C_forest tot_C_bluebiom ");

    // Production related
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "%s_prod ", IndustryArray[njobs].name);
    }
    
    // Ecological
	fprintf(fid, "Biodiversity ");

    // Social and economic
	fprintf(fid, "Employment ");
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        fprintf(fid, "%s_pop ", HumanPopPrms->name[ethnic_grp]);
    }
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        fprintf(fid, "%s_GDP ", HumanPopPrms->name[ethnic_grp]);
    }
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "Num_%s ", IndustryArray[njobs].name);
    }
	fprintf(fid, "Unemployed ");
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "Num_ops_%s ", IndustryArray[njobs].name);
    }

    // Profit related
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "%s_profit ", IndustryArray[njobs].name);
    }
    fprintf(fid, "BlueEconC ");
    
    // Other - foregone activities
    fprintf(fid, "Foregone_fishing Foregone_logging Foregone_Indust ");
    
	/* Return file pointer */
    fprintf(fid,"\n");
	return (fid);
}


/*
 * \brief Update output file
 *
 */
void write_output(MSEBoxModel *bm, FILE *llogfp) {
    
    // Write the output
    Write_LandUse_Indices(landusefp, bm);

    return;
}

/**
 *	\brief Routines to write data to the V Biomass information file
 *
 */
static void Write_LandUse_Indices(FILE *fid, MSEBoxModel *bm) {
    int ethnic_grp, njobs;
    
    /** Put in latest values **/
    /* Write time */
	fprintf(fid, "%e ", bm->dayt);
   
    // C related
    fprintf(fid, "%e ", TerrestrialPrms.tot_C / per_km2_from_per_m2);
    fprintf(fid, "%e ", TerrestrialPrms.tot_C_soil / per_km2_from_per_m2);
    fprintf(fid, "%e ", TerrestrialPrms.tot_C_forest / per_km2_from_per_m2);
    fprintf(fid, "%e ", TerrestrialPrms.tot_C_bluebiom / per_km2_from_per_m2);
   
    // Sector production
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "%e ", IndustryArray[njobs].sector_prod);
    }
    
    // Ecological
    fprintf(fid, "%e ", TerrestrialPrms.avg_biodiversity);
   
    // Social and economic
    fprintf(fid, "%e ", HumanPopPrms->tot_employment);
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        fprintf(fid, "%e ", HumanPopPrms->tot_population[ethnic_grp]);
    }
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        fprintf(fid, "%e ", HumanPopPrms->gdp_per_cap[ethnic_grp]);
    }
    
    // Population and labour force breakdown
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "%d ", IndustryArray[njobs].tot_num_operators);
    }
	fprintf(fid, "%e ", HumanPopPrms->tot_unemployment);
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "%d ", IndustryArray[njobs].tot_num_operators);
    }
    
    // Profit related
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        fprintf(fid, "%e ", IndustryArray[njobs].sector_profit);
    }
    fprintf(fid, "%e ", TerrestrialPrms.tot_blueC_value);
    
    // Other - foregone activities
    fprintf(fid, "%e %e %e ", TerrestrialPrms.foregone_effort, TerrestrialPrms.foregone_logging, TerrestrialPrms.foregone_indust);

	// End
    fprintf(fid, "\n");

    return;
   
}

/*
 * \brief Get stochastic component
 *
 */
double random_variance(int rnd_type, double m, double bias, double cv) {
    double ans = 0.0, step1, step2, step3;
    
    switch (rnd_type) {
        case uniform_err: /* Uniform */
            step1 = -1.0 * bias * m;
            step2 = bias * m;
            ans = m + drandom(step1, step2);
            break;
        case normal_err: /* Normal */
            step1 = drandom(0.0, 1.0);
            step2 = drandom(0.0, 1.0);
            step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
            ans = step3 * sqrt(cv) + m * bias;
            break;
        case lognorm_err: /* Lognormal - note - cv/2 is the bias correction term
                           needed when generating lognormal by exponentiating a standard normal */
            step1 = drandom(0.0, 1.0);
            step2 = drandom(0.0, 1.0);
            step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
            ans = exp(step3 * sqrt(cv) - cv / 2.0) * (m * bias);
            break;
        default:
            quit("No such error case defined - how did it get here?\n");
            break;
    }

    
    return ans;
}


/******************************** CONTAMINANT ROUTINES ***************************
 *
 * \brief Release of contaminants due to collision - size of release based on size of collision
 *
 *
 */
void Gain_Collision_Contaminants(MSEBoxModel *bm, int b, int sz_hit, int draught_sz) {
    double tot_dz, start_depth, add_contam, final_contam, orig_contam;
    double hit_size = (double)(sz_hit);
    //double hull_depth = ShippingArray.HullDepth[draught_sz];
    int botk, num_dz, k, cIndex, pid;
    
    if (TerrestrialPrms.flag_spill_spread) {
        start_depth = 0.0;
        tot_dz = 0.0;
        num_dz = 0;
        for (k = bm->boxes[b].nz; k > -1; k--) {
            start_depth -= bm->boxes[b].dz[k];
            num_dz++;
            tot_dz += bm->boxes[b].dz[k];
            
            if (start_depth < 0)
                break;
            
        }
        botk = bm->boxes[b].nz - num_dz;
    } else {
        botk = bm->boxes[b].nz - 1;
        tot_dz = bm->boxes[b].dz[botk];
    }
    
    for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
        
        pid = bm->contaminantStructure[cIndex]->contaminant_tracer;
        
        switch (TerrestrialPrms.flag_spill_model) {
            case no_spills: // No spills being modelled
                return;
                break;
            case linear_spill_scalar: // Spill size scales with collision size
                add_contam = ShippingArray.Contam_ShipHit[cIndex] * hit_size;
                break;
            case power_spill_scalar: // Spill size follows a power curve - has effect below instead
                add_contam = pow(ShippingArray.Contam_ShipHit[cIndex], hit_size);
                break;
        }
        
        for ( k = botk; k < bm->boxes[b].nz; k++ ) {
            orig_contam = bm->boxes[b].tr[k][pid];
            final_contam = orig_contam + add_contam;
            bm->boxes[b].tr[k][pid] += final_contam * bm->boxes[b].dz[k] / tot_dz;  // Amount spilled here is weighted for the size of this layer vs all layers effected
        }
        
    }
    
    
    return;
}

/*
* \brief Loading spills - must handle both operational (small scale) or catastrophic
*
*/
void Gain_Spill_Contaminants(MSEBoxModel *bm, int b, int indust_id){
    double tot_risk;
    int rec_boat_sz = 0; // Assume rec boats are only of the smallest size class
    int ship_id = TerrestrialPrms.IndustryIds[job_shipping_id];
    int layerk = bm->boxes[b].n - 1;
    int cIndex, sz, pid;
    double activity_level, spill_test, spill_chance;
    
    /*
    double ask_t;     // TODO: This has come across from physics ts read, check whether needed here or not
    if (bm->ts_on_hydro_time)
        ask_t = bm->hd.t;
    else
        ask_t = bm->t;
    */

    for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
        int cts_key_id = cIndex + num_boxts_ids; // Always assumes that contaminants are last on the list
        int c_id = bm->BoxKeyMap[0][cts_key_id];
        FisheryTimeSeries *this_tsContam = &bm->tsIndust[c_id];
        double base_amt_spilt = tsEval(&this_tsContam->ts, c_id, bm->t);
        double tot_amt_split = 0.0;
        int spill_id = TerrestrialPrms.contam_ts_id[cIndex];
        double spill_scalar = tsEval(bm->spill, spill_id, bm->t);

        if (indust_id == ship_id) {
            tot_risk = 0.0;
            for ( sz = rec_boat_sz + 1; sz < bm->K_num_vessel_sizes; sz++ ) {
                tot_risk += bm->boxes[b].land.indust_prod[indust_id] * bm->boxes[b].land.ship_transits[sz] * IndustryArray[indust_id].params[rel_spill_rate_id];
            }
        } else {
            tot_risk = bm->boxes[b].land.indust_prod[indust_id] * IndustryArray[indust_id].params[rel_spill_rate_id];
        }
        activity_level = tot_risk / IndustryArray[indust_id].params[risk_thresh_id];
        
        // See if spill occurs
        spill_test = spill_scalar * activity_level;
        
        // If spill occurs execute it
        spill_chance = drandom(0.0,1.0);
        if (spill_chance < spill_test) {
            tot_amt_split = base_amt_spilt * spill_scalar;
            pid = bm->contaminantStructure[cIndex]->contaminant_tracer;
            bm->boxes[b].tr[layerk][pid] += tot_amt_split;
        }

    }
    
    return;
}

/*
 * \brief Anti-fouling and other chronic contaminant release - scales based on level of shipping (or other chronic release activity, like heavy industry)
 *
 */
void Gain_Chronic_Contaminants(MSEBoxModel *bm, int b, int indust_id){
    int ship_id = TerrestrialPrms.IndustryIds[job_shipping_id];
    int cIndex, sz;

    /*
    double ask_t;      // TODO: This has come across from physics ts read, check whether needed here or not
    
    if (bm->ts_on_hydro_time)
        ask_t = bm->hd.t;
    else
        ask_t = bm->t;
    */
    
    for (cIndex = 0; cIndex < bm->num_contaminants; cIndex++) {
        int cts_key_id = cIndex + num_boxts_ids; // Always assumes that contaminants are last on the list
        int c_id = bm->BoxKeyMap[0][cts_key_id];
        FisheryTimeSeries *this_tsContam = &bm->tsIndust[c_id];
        double base_amt_spilt = tsEval(&this_tsContam->ts, c_id, bm->t);
        double tot_amt_split = 0.0;
        
        // Do loading spills for ships at wharves (chronic low scale)
        if ((indust_id == ship_id) && (bm->boxes[b].land.port_cover > 0.0)) {
            for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
                tot_amt_split += base_amt_spilt * (bm->boxes[b].land.ship_num[sz] + bm->boxes[b].land.new_ship_num[sz]) * IndustryArray[indust_id].params[rel_spill_rate_id];
            }
        }
        
        /* Do other spills - based on scenario ts file and production rate based likelihood of an event occuring
         (more activity translates into an increased likelihood of a spill, but this can be mitigated by management)
         */
        if (indust_id == ship_id) {
            for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
                tot_amt_split += base_amt_spilt * bm->boxes[b].land.ship_transits[sz] * IndustryArray[indust_id].params[rel_spill_rate_id];
            }
        } else {
            tot_amt_split += base_amt_spilt * bm->boxes[b].land.indust_prod[indust_id] * IndustryArray[indust_id].params[rel_spill_rate_id];
        }
        
    }
    
    return;
}
