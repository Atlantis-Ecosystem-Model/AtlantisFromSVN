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
#include "atecology.h"

/****************************************************************************************************************************************************/
// Prototypes


/*************************************************************************//**/

/*
 * \brief Main land use routine
 *
 */
void Land_Boxes(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    
    /* ;; Update environment and foodweb
     do-climate-n-forcing
     do-plumes
     do-landuse
     do-mangroves
     do-ecology
     do-sanity-checks
     get-C
     
     ;; Update human activities
     do-employment
     do-demography
     do-forestry-farming
     do-fishing
     do-tourism
     do-industries
     do-development
     do-macro-econ
     
     ;; Update reporting
     calc-new-indicators
     write-output
     update-view

     */
    
    return;
}

/***************************************************************************************************************************************************/
/*
 * Human population related
 */

/*
 * \brief Create popualtions for brand new settlements
 *
 */
void create_populations(MSEBoxModel *bm, FILE *llogfp) {
    double num_in_work = 0.0;
    int this_city = bm->max_active_cities;
    bm->max_active_cities++;
    
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        step1 = 0.0;
        nops = IndustryArray[njobs].num_operators[this_city];
        for (nt = 0; nt < nops; nt++) {
            step1 += IndustryArray[njobs][this_city].operations[nt].crew;
        }
        
        step2 = 1.0 - IndustryArray[njobs].tot-rel-employment-orig;
        prop_jobless = drandom (0.0, step2);
        number_jobless = (step1 * prop_jobless) / ( 1.0 - prop_jobless)
        
        Settlements[this_city].job[njobs].income = IndustryArrays[njobs].avg_income * bm->humandt;
        Settlements[this_city].job[njobs].employed = step1;
        Settlements[this_city].job[njobs].unemployed = step3;
        Settlements[this_city].tot_employment += step1;
    }
    
    return;
}

/*
 * \brief Get sprawling population from nearby settlement - so that new populations make sense
 * So handling "sub-city" inside broader city area, but so can get creep spatially
 *
 */
void populate_sprawl(MSEBoxModel *bm, int this_city, FILE *llogfp) {

    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        // Start with employed
        move_pop = Settlements[this_city].transfer_pop[njobs][employed_id];
        Settlements[this_city].job[njobs].employed += move_pop;
        
        // Now the unemployed
        move_pop = Settlements[this_city].transfer_pop[njobs][jobless_id];
        Settlements[this_city].job[njobs].employed += move_pop;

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
int get_slope_index (MSEBoxModel *bm, double  slope) {
    int ans = 0;
    int done_it = 0;
    int ij;
    
    for (ij = 0 < ij < SuitabilityArray.num_slopes; ij++ ){
        if(!ij) {
            if (slope < SuitabilityArray.slope_thresh[ij]) {
                ans = SuitabilityArray.slope_index[ij];
                done_it = 1;
                break;
            }
        } else {
            if ((slope >= SuitabilityArray.slope_thresh[ij-1]) && (slope < SuitabilityArray.slope_thresh[ij])){
                ans = SuitabilityArray.slope_index[ij];
                done_it = 1;
                break;
            }
        }
    }
    
    // One last check
    ij = SuitabilityArray.num_slopes - 1;
    if (!done_it) {
        if (slope >= SuitabilityArray.slope_thresh[ij]) {
            ans = SuitabilityArray.slope_index[ij];
        }
    }
    
    // Water also gets its own value so do that check
    if(bm->boxes[bm->current_box].type != LAND) {
        ij = SuitabilityArray.num_slopes;
        ans = SuitabilityArray.slope_index[ij];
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
    
    for (ij = 0; ij < SuitabilityArray.num_rain_class; ij++ ){
        if(!ij) {
            if (rainfall < SuitabilityArray.rain_thresh[ij]) {
                ans = SuitabilityArray.rain_index[ij];
                done_it = 1;
                break;
            }
        } else {
            if ((rainfall >= SuitabilityArray.rain_thresh[ij-1]) && (rainfall < SuitabilityArray.rain_thresh[ij])){
                ans = SuitabilityArray.rain_index[ij];
                done_it = 1;
                break;
            }
        }
    }
    
    // One last check
    ij = SuitabilityArray.num_slopes - 1;
    if (!done_it) {
        if (rainfall >= SuitabilityArray.rain_thresh[ij]) {
            ans = SuitabilityArray.rain_index[ij];
        }
    }
    
    if(bm->boxes[bm->current_box].type != LAND) {
        ij = SuitabilityArray.num_rain_class;
        ans = SuitabilityArray.rain_index[ij];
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
    
    for (ij = 0; ij < SuitabilityArray.num_elev_levels; ij++ ){
        elev_test = ( 0.0 + (dcounter - 1.0) * SuitabilityArray.elev_bands );
        if ( -1.0 * bm->boxes[b].botz < elev_test ) {
            ans = ij;
            done_it = 1;
            break:
        }
        dcounter += 1.0;
    }
    
    if (!done_it) {
        ans = SuitabilityArray.num_elev_levels - 1; // Set to highest level if not set by the last iteration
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
    int otherb, curve_type;
    double dist, wgt, step1, step2, step3, curve_a, curve_b, curve_c, curve_d;

    for ( otherb = 0; otherb < bm->nbox; otherb++ ) {
        if ( b == otherb )
            continue;  // Don't count self in the neighbourhood
        
        dist = bm->Inter_Box_distance[b][otherb];
        
        if ( dist < SuitabilityArray.neighbour_radius ) {
            if ( bm->boxes[otherb].type type != LAND ) {  // water
                SuitabilityArray.suit_weights[land_water_id] = 1.0;
            }
            if (bm->boxes[otherb].land.coastal = TRUE) {
                SuitabilityArray.suit_weights[land_beach_id] = 1.0;
                SuitabilityArray.suit_weights[land_wetland_id] = 1.0;
            }
            
            for (nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
                curve_type = SuitabilityArray.suit_curve_type;
                curve_a = SuitabilityArray.suit_curve_a;
                curve_b = SuitabilityArray.suit_curve_b;
                curve_c = SuitabilityArray.suit_curve_c;
                curve_d = SuitabilityArray.suit_curve_d;
                                   
                wgt = 1.0;
                switch (curve_type) {
                    case wgt_linear_id:
                        wgt = curve_a + dist * curve_b;
                        break;
                    case wgt_logistic_id:
                        wgt = curve_c + curve_d * (curve_a / (curve_a + ( 1.0 - curve_a ) * exp(-1.0 * curve_b * dist)));
                        break;
                    case wgt_exponential_id:
                        wgt = curve_a + curve_b * exp(curve+c * dist);
                        break;
                    case wgt_lognormal_id:
                        step1 = log(dist) - curve_b;
                        step2 = -1.0 * pow(step1, 2.0);
                        step3 = pow((2.0 * curve_a), 2.0);
                        step1 = step2 / step3;
                        wgt = curve_c * exp(step1) / (dist * curve_a * sqrt(2.0 * 3.1415926));
                        break;
                }
                SuitabilityArray.suit_weights[nu] = wgt;
            }
        }
    }
    
    return;
}

/*
 * \brief Get distances to roads and ocean transport routes for industry use
 *
 */
void get_access(MSEBoxModel *bm, int b, FILE *llogfp, double *road_accessibility, double *dist_to_sea ){
    double min_dist_road = MAXDOUBLE;
    double min_dist_sea = MAXDOUBLE;
    
    for ( otherb = 0; otherb < bm->nbox; otherb++ ) {
        if (( bm->boxes[otherb].type type != LAND ) && ( bm->Inter_Box_distance[b][otherb] < min_dist_sea )) {
            min_dist_sea = bm->Inter_Box_distance[b][otherb];
        }
        if ((bm->boxes[otherb].land.road == TRUE) && ( bm->Inter_Box_distance[b][otherb] < min_dist_road )) {
            min_dist_road = bm->Inter_Box_distance[b][otherb];
        }
    }
    // Reset zero responses so no divide by zero errors
    if ( min_dist_sea == 0.0 )
        min_dist_sea = 1.0;
    if ( min_dist_road == 0.0 )
        min_dist_road = 1.0;
    
    *road_accessibility = 1.0 + bm->boxes[b].cell_width * min_dist_road;
    *dist_to_sea = 1.0 + bm->boxes[b].cell_width * min_dist_sea;

    return;
}


/*
 * \brief Get local harvestable_resources
 *
 */
double get_harvestable(MSEBoxModel *bm, int b, FILE *llogfp){

    for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
        if (FunctGroupArray[sp].isFished == TRUE) {
            //harvestable_resources +=
            for (n = 0; n < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; n++) {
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

    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
    // Atlas based component
        forest_scale = 1.0
        if (bm->boxes[b].land.forest_state <= crop_state_id) {
            forest_scale = SuitabilityArray.suit_atlas[nu][atlas_grass_id];   // grassland
        } else if (bm->boxes[b].land.forest_state <= shrub_state_id) {
            forest_scale = SuitabilityArray.suit_atlas[nu][atlas_shrub_id];  // early forest
        } else if (bm->boxes[b].land.forest_state <= tree_state_id) {
            forest_scale = SuitabilityArray.suit_atlas[nu][atlas_tree_id];   // mature forest
        }
        crop_scale = SuitabilityArray.suit_atlas[nu][atlas_crop_id];
        urban_scale = SuitabilityArray.suit_atlas[nu][atlas_urban_id];
        atlas_suit = ( bm->boxes[b].land.forest_cover * forest_scale + bm->boxes[b].land.crop_cover * crop_scale + bm->boxes[b].land.urban_cover * urban_scale );
                       
     // Current state based contributions
        beach_scale = SuitabilityArray.suit_actual[nu][land_beach_id];
        wetland_scale = SuitabilityArray.suit_actual[nu][land_wetland_id];
        forest_scale = SuitabilityArray.suit_actual[nu][land_forest_id];
        plant_scale = SuitabilityArray.suit_actual[nu][land_plantation_id];
        crop_scale = SuitabilityArray.suit_actual[nu][land_crop_id];
        aquacult_scale = SuitabilityArray.suit_actual[nu][land_aquaculture_id];
        urban_scale = SuitabilityArray.suit_actual[nu][land_urban_id];
        tourism_scale = SuitabilityArray.suit_actual[nu][land_tourism_id];
        mining_scale = SuitabilityArray.suit_actual[nu][land_mining_id];
        services_scale = SuitabilityArray.suit_actual[nu][land_services_id];
        current_suit = ( beach_scale * bm->boxes[b].land.beach_cover + wetland_scale * bm->boxes[b].land.wetland_cover + forest_scale * bm->boxes[b].land.forest_cover + plant_scale * bm->boxes[b].land.plantation_cover + crop_scale * bm->boxes[b].land.crop_cover + aquacult_scale * bm->boxes[b].land.aquacult_cover + urban_scale * bm->boxes[b].land.urban_cover + tourism_scale * bm->boxes[b].num_tourism_present + mining_scale * bm->boxes[b].land.num_mine_present + services_scale * bm->boxes[b].land.num_service_present );

     // Tenure based contribution (from planning zones fixed throughout run)
        zone_index = bm->boxes[b].land.zoning_index;
        tenure_suit = SuitabilityArray.suit_tenure[nu][zone_index];
        compliance_check = drandom(0.0, 1.0);
        if (compliance-check > SuitabilityArray.prop_comply)
            tenure_suit = SuitabilityArray.max_suitability;
                       
     // Capacity based ontribution (from anthropogenic capacity index fixed throughout run)
        cap_index = bm->boxes[b].land.capacity_index;
        cap_suit = SuitabilityArray.suit_cap[nu][cap_index];
                       
     // Zoning based contribution
        forest_scale = SuitabilityArray.suit_biozone[nu][forest_biosuit_id];
        wetland_scale = SuitabilityArray.suit_biozone[nu][wetland_biosuit_id];
        urban_scale= SuitabilityArray.suit_biozone[nu][urban_biosuit_id];
        zone_suit = ( bm->boxes[b].land.forest_cover * forest_scale + bm->boxes[b].land.wetland_cover * wetland_scale + bm->boxes[b].land.urban_cover * urban_scale );
                       
     // Rainfall based contribution
        precip_index = bm->boxes[b].land.rain_index;
        rain_suit = SuitabilityArray.suit_cap[nu][precip_index];
        
     // Slope based contribution
        slope_suit = SuitabilityArray.suit_slope[nu][slope_index_id];
                       
     // Elevation based contribution
        elev_suit = SuitabilityArray.suit_elev[nu][elev_index_id];
                       
     // Factor weights
        atlas_scale = SuitabilityArray.suit_factor[nu][wgt_atlas_id];
        actual_scale = SuitabilityArray.suit_factor[nu][wgt_actual_id];
        tenure_scale = SuitabilityArray.suit_factor[nu][wgt_tenure_id];
        cap_scale = SuitabilityArray.suit_factor[nu][wgt_cap_id];
        zone_scale = SuitabilityArray.suit_factor[nu][wgt_zone_id];
        rain_scale = SuitabilityArray.suit_factor[nu][wgt_rain_id];
        slope_scale = SuitabilityArray.suit_factor[nu][wgt_slope_id];
        elev_scale = SuitabilityArray.suit_factor[nu][wgt_elev_id];
        suit_value = ( atlas_scale * atlas_suit + actual_scale * current_suit + tenure_scale * tenure_suit + cap_scale * cap_suit + zone_scale * zone_suit + rain_scale * rain_suit + slope_scale * slope_suit + elev_scale * elev_suit );
        SuitabilityArray.suit_combo[nu] = suit_value;
                       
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

    if (verbose > 2)
        printf("Set suitabilities\n");

    for ( b=0; b < bm->nbox; b++ ){
        // Assume that sea-level handled elsewhere and boxes appropriately marked as land or sea
        
        // Find coastal boxes
        seacount = 0;
        num_wetlands = 0;
        num_beach = 0;
        bm->boxes[b].soil_prod_orig = 1.0;
        for (adbox = 0; adbox < bm->boxes[b].nconn; adbox++) {
            chkbox = bm->boxes[b].ibox[adbox];
            if(bm->boxes[chkbox].type != LAND) {
                seacount++;
            }
            if(bm->boxes[chkbox].land.wetland_cover > 0.0) {
                num_wetlands++;
            }
            if(bm->boxes[chkbox].land.beach_cover > 0.0) {
                num_beach++;
            }
        }
        if ((seacount) && (bm->boxes[b].type != LAND)) {
            bm->boxes[b].land.coastal = TRUE;
        } else {
            bm->boxes[b].land.coastal = FALSE;
        }
        
        // Find boxes transitioning to mangrove (or from mangrove to beach)
        if (bm->boxes[b].land.coastal == TRUE) {
            if (bm->boxes[b].land.urban == FALSE) {
                if (((-1.0 * bm->boxes[b].botz) <= SuitabilityArray.wetland_thresh_depth) && (!SuitabilityArray.suitability[b][land_wetland_id])){
                    if(num_wetlands > num_beach) {
                        SuitabilityArray.suitability[b][land_wetland_id] = 1.0;
                    } else {
                        SuitabilityArray.suitability[b][land_wetland_id] = 0.0;
                        bm->boxes[b].land.beach_cover = 1.0     // i.e. it is a beach now
                    }
                }
            }
        }

        /* Get marine (fisheries) suitability */
        if(bm->boxes[b].type != LAND) {
            dist_set = MAXDOUBLE;
            
            // Find distance to port
            for (porti = 0; porti < bm->K_num_ports; porti++) {
                if ( bm->Port_distance[porti][b] < dist_set ) {
                    dist_set = bm->Port_distance[porti][b];
                }
            }
            dist_effect = 1.0 + dist_set;
            
            // Find local harvestable resources
            harvestable_resources = get_harvestable(bm, b);
            SuitabilityArray.suitability[b][land_fish_id] = harvestable_resources * dist_effect;
            
            // Also set land activities to zero if marine
            SuitabilityArray.suitability[b][land_wetland_id] = 0.0;
            SuitabilityArray.suitability[b][land_forest_id] = 0.0;
            SuitabilityArray.suitability[b][land_plantation_id] = 0.0;
            SuitabilityArray.suitability[b][land_crop_id] = 0.0;
            SuitabilityArray.suitability[b][land_urban_id] = 0.0;
            SuitabilityArray.suitability[b][land_services_id] = 0.0;
            SuitabilityArray.suitability[b][land_other_id] = 0.0;
        } else {
            /* Suitability for different land uses (marine associated are set above already)
             Forest (natural, state1 = grassland), plantation (forest), crop, aquaculture, urban, tourism, mining, other
            
             Calculation uses the following characters:
             altitude, slope, rainfall, temperature, distance to road,
             distance to settlement (influence zone), distance to water */
            
            // First get rainfall and elevation indices so can use it later
            bm->boxes[b].land.rain_index = get_rain_index(bm, b);
            get_elev_index(bm, b, llogfp);
            
            /* Probability transition between landuses calculated from
             
             prob_transition = ( suitability * accessibility * weights + random_element  )
             
             where weights dictated on distance of cell with type x land use (to a max radius of y, if beyond y then then set weight to 0
             weights can be negative (repulsive) depending on the influence curves
             get suitability term (basically suitability to each activity type given
             the current state, temperature, rainfall etc) */
            get_suitability(bm, b, llogfp);
            
            // Get weights terms (sum of factor-x * influence-curve) where influence-curve is based on distance-to-cell-of-type-x
            get_weights(bm, b, llogfp);
            
            // Get accessibility term (for now just assume accessibility to road and water are ony features of concern)
            get_access(bm, b, llogfp, &road_accessibility, &dist_to_sea );
            
            min_access = 0.0;
            if ( road_accessibility < dist_to_sea) {
                min_access = road_accessibility;
            } else {
                min_access = dist_to_sea;
            }
            
            /* Get final new ranked potential states */
            for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
                
                if (nu == land_wetland_id)
                    continue; // as done above
            
                // Stochastic terms (if appropriate) - one per land type to be dealt with
                if (HumanPopPrms.flag_stochastic) {
                    rand_element = drandom(0.0, 1000.0)
                    rand_element = (1.0 - 1.0 * log(cell_value));
                }

                // Get access
                switch (nu) {
                    case land_fish_id:
                    case land_water_id:
                    case land_beach_id:
                        access = 0.0;
                        break;
                    case land_aquaculture_id:
                        if (dist_to_sea < (bm_boxes[b].cell_width + 0.01))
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
                        if (!road_accessibility)
                            access = 0.000001;
                        else
                            access = (cell_width / road_accessibility);
                        break;
                    case land_urban_id:
                    case land_tourism_id:
                    case land_mining_id:
                    case land_services_id:
                    case land_other_id:
                        access = (bm_boxes[b].cell_width / (min-access + small_num));
                        break;
                }
            
                // Get suitability per land use
                suit_combo = SuitabilityArray.suit_combo[nu];
                wgt = SuitabilityArray.suit_weights[nu];
                SuitabilityArray.suitability[b][nu] = suit_combo * wgt * access + rand_element;
            }
            
            // Now for areas that are already urban make sure to zero out incompatible land use types
            if (bm->boxes[b].land.urban == TRUE) {
                SuitabilityArray.suitability[b][land_wetland_id] = 0.0;
                SuitabilityArray.suitability[b][land_forest_id] = 0.0;
                SuitabilityArray.suitability[b][land_plantation_id] = 0.0;
                SuitabilityArray.suitability[b][land_crop_id] = 0.0;
                SuitabilityArray.suitability[b][land_fish_id] = 0.0;
                SuitabilityArray.suitability[b][land_aquaculture_id] = 0.0;
                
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

     // Re-initialise
     for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
         SuitabilityArray.tot_suitability[nu] = 0.0;
     }
     
     // Get new values
     for ( b=0; b < bm->nbox; b++ ){
         for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
             
             // Get access
             switch (nu) {
                 case land_water_id:
                     if(bm->boxes[b].type != LAND)
                         SuitabilityArray.tot_suitability[nu][expect_id] += 1.0;
                     break;
                 case land_beach_id:
                     if (bm->boxes[b].land.beach_cover > 0.0)
                         SuitabilityArray.tot_suitability[nu][expect_id] += bm->boxes[b].beach_cover;
                     break;
                 case land_wetland_id:
                     if (bm->boxes[b].land.wetland_cover > 0.0)
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     break;
                 case land_forest_id:
                     if ((bm->boxes[b].land.forest_state == shrub_state) || (bm->boxes[b].land.forest_state == tree_state))
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     break;
                 case land_plantation_id:
                     if (bm->boxes[b].land.forest_state == plantation_state)
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     break;
                 case land_crop_id:
                     if (bm->boxes[b].land.forest_state == crop_state_id)
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     break;
                 case land_urban_id:
                 case land_services_id:
                 case land_other_id:
                     if (bm->boxes[b].land.urban == TRUE) {
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     }
                     break;
                 case land_aquaculture_id:
                     if (bm->boxes[b].land.aquacult_present == TRUE) {
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     }
                     break;
                 case land_tourism_id:
                     if (bm->boxes[b].land.num_tourism_present == TRUE) {
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     }
                     break;
                 case land_mining_id:
                     if (bm->boxes[b].land.num_mine_present == TRUE) {
                         SuitabilityArray.tot_suitability[nu][expect_id] += SuitabilityArray.suitability[b][nu];
                     }
                     break;
                 case land_fish_id:
                     break;
             }
             
             // Set initial year's values
             if (bm->dayt < 1.0) {
                 SuitabilityArray.tot_suitability[nu][hist_id] = SuitabilityArray.tot_suitability[nu][expect_id];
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
    int b, k, n;
    double ask_t, x, y, num_pts;
    Box *bp;
    
    if (bm->ts_on_hydro_time)
        ask_t = bm->hd.t;
    else
        ask_t = bm->t;
    
    if (verbose > 2)
        printf("Do climate forcing\n");

    this_avg_rainfall = 0.0;
    num_pts = 0.0;
    if (bm->flag_simple_climate) {
        // Simple climate model from SimLucia, relating temperature change, precipitation and sea-level rise
        // temperature (AIRtemp) handled in Properties_At_Depth()
        temp_step = ( bm->humandt * (TerrestrialPrms.tot_temp_inc / bm->tstop));
        
        for (b = 0; b < bm->nbox; b++) {
            *bp = &bm->boxes[b];
            k = bp->nz - 1;
            x = bp->inside.x;
            y = bp->inside.y;
            
            if (bm->boxes[b].type != BOUNDARY) {
            
                // Get local rainfall
                if (!bm->precip)
                    bm->boxes[b].rainfall = 0.0;  // As no rainfall recorded
                else
                    bm->boxes[b].rainfall = tsEvalXY(bm->precip, bm->precip_id, ask_t, x, y);  // Assumed to be mm per day
            
                storm_freq_step = TerrestrialPrms.Rain_coefftA * temp_step * temp_step + TerrestrialPrms.Rain_coefftB * temp_step + TerrestrialPrms.Rain_coefftC;
                bm->boxes[b].rainfall += TerrestrialPrms.storm_freq_step * TerrestrialPrms.avg_rain_per_storm;
                this_avg_rainfall += bm->boxes[b].rainfall;
                num_pts += 1.0;
            }
        }
        TerrestrialPrms.avg_rainfall = this_avg_rainfall / num_pts;
    } else {
        // TO DO: allow for spatial environmental forcing file
        printf("The version that reads in time varying file is not ready yet - recode and remove stop command\n");
    }

    /* Load disturbance forcing file for land use and economics */
    TerrestrialPrms.disturb_rate_climate = tsEval(bm->terrestrialts, TerrestrialPrms.perturb_id, askt);
    TerrestrialPrms.food_cost = tsEval(bm->terrestrialts, TerrestrialPrms.foodcost_id, askt);
    TerrestrialPrms.c_price = tsEval(bm->terrestrialts, TerrestrialPrms.Cprice_id, askt);
    TerrestrialPrms.interest_rate = tsEval(bm->terrestrialts, TerrestrialPrms.interest_rate_id, askt);

    // Update economic values
    TerrestrialPrms.blue_econ_thresh *= (1.0 + TerrestrialPrms.interest-rate);
    TerrestrialPrms.blue_econ_opt *= (1.0 + TerrestrialPrms.interest-rate);

    for ( nu = 0; nu < tot_num_land_uses; nu++ ) {
        key_id = TerrestrialPrms.demand_key[nu];
        TerrestrialPrms.external_demand[nu] = tsEval(bm->terrestrialts, key_id, askt);
    }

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
    double tot_indig = 0.0;
    double old_urban_pop;
    double tot_indig_death_rate = 0.0;
    int indig_id = HumanPopPrms.indigenous_id;
    double overall_population = 0.0;
    int mig_ethnic_group = HumanPopPrms.rural_ethnic_id;
    
    if (verbose > 2)
        printf("Do demography\n");

    // Reinitialise as needed
    for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
        HumanPopPrms.tot_population[ethnic_grp] = 0.0;
    }
    
    // Human population calculations
    for (this_city = 0; this_city < bm->max_active_cities; this_city++) {
        Settlements[this_city].population = 0.0;
        Settlements[this_city].tot_unemployment_to_fill = 0.0;
        
        // Starting sanity check
        if (Settlements[this_city].population < 0.0)
            Settlements[this_city].population = 0.0;

        // Indigenous population
        for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
            
            if( TerrestrialPrms.exp_pop = TRUE ) {
                death_rate = 0.5 * HumanPopPrms.max_death_rate[ethnic_grp] * ( 1.0 + exp (-1.0 * HumanPopPrms.min_death_rate[ethnic_grp] * (HumanPopPrms.gdp_per_cap[ethnic_grp] - HumanPopPrms.gdp_per_cap_orig[ethnic_grp])));
                migration_rate = HumanPopPrms.min_mig_rate + ((1.0 - HumanPopPrms.max_mig_rate * exp(HumanPopPrms.gdp_per_cap[ethnic_grp] - HumanPopPrms.gdp_per_cap_orig[ethnic_grp])) / (1.0 - HumanPopPrms.max_mig_rate)) - 1.0;
            } else {
                death_rate = -1.0 * ((HumanPopPrms.max_death_rate[ethnic_grp] - HumanPopPrms.min_death_rate[ethnic_grp]) / 1.0) * HumanPopPrms.gdp_per_cap[ethnic_grp] + HumanPopPrms.max_death_rate[ethnic_grp];
                if ( death_rate < HumanPopPrms.min_death_rate[ethnic_grp] )
                    death_rate = HumanPopPrms.min_death_rate[ethnic_grp];
                if ( death_rate > HumanPopPrms.max_death_rate[ethnic_grp] )
                    death_rate = HumanPopPrms.max_death_rate[ethnic_grp];
                if ( ethnic_grp == indig_id )
                    tot_indig_death_rate += death_rate;
                migration_rate = -1.0 * ((HumanPopPrms.max_mig_rate - HumanPopPrms.min_mig_rate) / 1.0) * HumanPopPrms.gdp_per_cap[ethnic_grp] + HumanPopPrms.max_mig_rate;
                if (migration_rate > HumanPopPrms.max_mig_rate)
                    migration_rate = HumanPopPrms.max_mig_rate;
                if (migration_rate < 0.0)
                    migration_rate = 0.0;  // no minium migration rate (beyond a zero bound) for the indigenous population
                
                if (( Settlements[this_city].tot_jobs_avail <= 0.0 ) || (HumanPopPrms.gdp_per_cap[ethnic_grp] < HumanPopPrms.food_costs )) {
                    migration_rate = migration_rate * HumanPopPrms.starve_scalar;
                }
                out_migration = migration_rate * Settlements[this_city].pop_segments[ethnic_grp];              // migration out of model domain
                in_migration = HumanPopPrms.in_migration[ethnic_grp] * HumanPopPrms.econ_multiplier;           // migration in from outside of model domain
            
                pop_change = HumanPopPrms.birthrate[ethnic_grp] - death_rate - migration_rate * Settlements[this_city].pop_segments[indig_id] + in_migration;
                Settlements[this_city].pop_segments[ethnic_grp] += pop_change;
                Settlements[this_city].population += Settlements[this_city].pop_segments[ethnic_grp];
                Settlements[this_city].tot_out_migration += out_migration;
                new_in_town += in_migration;
            }
            HumanPopPrms.tot_population[ethnic_grp] += Settlements[this_city].pop_segments[ethnic_grp];
        }
        overall_population += Settlements[this_city].population;
        
        if (Settlements[this_city].population > 0.0) {
            for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
                Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].pop_segments[ethnic_grp] / Settlements[this_city].population;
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
        if (rel_unemployed > HumanPopPrms.max_unemployment) {    // Allow for differential exit rates for the different ethnic groups
            unemployed_migration = Settlements[this_city].pop_prop[ethnic_grp] * tot_unemployment * HumanPopPrms.max_unemployed_mig_rate[ethnic_grp];
            Settlements[this_city].pop_segments[ethnic_grp] -= unemployed_migration;
            those_leaving += unemployed_migration;
            Settlements[this_city].tot_out_migration += unemployed_migration;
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
        people_leaving = Settlements[this_city].tot_out_migration - unemployed_migration;   // as already sorted unemployed_migration above - TODO IN FUTURE make the unemployed_migration more stochastic
        if (people_leaving > 0.0) {
            see_who_leaves( bm, this_city, llogp, people_leaving );
        }
                 
        // Deal with migrant workers and families
        if (new_in_town < 0.0)
            new_in_town = 0.0;
        if (new_in_town > 0.0)
            allocate_jobs( bm, this_city, llogp, new_in_town );
                 
        // Get ready for urban sprawl
        if ( population > HumanPopPrms.max_pop_density ) {
            old_pop = Settlements[this_city].population;
            estab_pop = old_pop - HumanPopPrms.max_pop_density;
            scale_members = estab_pop / old_pop;
            
        // Update other settlement to update its stats
            Settlements[this_city].population *= scale_members;
            for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
                Settlements[this_city].pop_segments[ethnic_grp] *= scale_members;
            }
                  
        // Get population to transfer
            for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                PopToMove[njobs] = scale_members * Settlements[this_city].job[njobs].unemployed;
                PopToMove[njobs] = scale_members * Settlements[this_city].job[njobs].employed;
            }
            nops = IndustryArray[njobs].num_operators[this_city];
            for (nt = 0; nt < nops; nt++) {
                IndustryArray[njobs][this_city].operations[nt].crew *= (1.0 - scale_members);
            }
         // Create new city
            do_sprawl( bm, this_city, llogp );
        }
    }

    // Set some overall values
    prop_urban_step = bm->humandt * tot_prop_urban_inc / bm->tstop;
    HumanPopPrms.prop_urban += prop_urban_step;
    if( HumanPopPrms.flag_ethnic_migration )
        new_urban_pop += HumanPopPrms.prop_urban * HumanPopPrms.tot_population[mig_ethnic_grp];
    else
        new_urban_pop = HumanPopPrms.prop_urban * overall_population;
    new_rural_migrants = new_urban_pop - old_urban_pop;
    if (new_rural_migrants < 0.0)
        new_rural_migrants 0.0;
    new_rural_migrants = ceil(new_rural_migrants);
    
    /* Find new workers - either migrants or newly trained */
    for (this_city = 0; this_city < bm->max_active_cities; this_city++) {
        // Migration in/out of domain plus between settlements (especially rural/small -> large) dictated by changing proportion of population being rural
        // Start with rural -> urban migration
        if (new_rural_migrants > 0.0) {
            new_in_town = floor(drandom(0.0,new_rural_migrants));
            pop_to_allocate = new_in_town;
            new_rural_migrants -= new_in_town;
            Settlements[this_city].population += new_in_town;
            for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
                if(( Settlements[this_city].pop_segments[ethnic_grp] > 0.0) && pop_to_allocate ){
                    // Add new immigrants tot population tally
                    if (ethnic_grp < (bm->max_num_ethnic_groups - 1))
                        step1 += floor(drandom(0.0,pop_to_allocate));
                    else
                        step1 += pop_to_allocate;
                    Settlements[this_city].pop_segments[ethnic_grp] += step1;
                    Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].pop_segments[ethnic_grp] / Settlements[this_city].population;
                    pop_to_allocate -= step1;
                    if (pop_to_allocate < 0.0)
                        pop_to_allocate = 0.0;
                }
            }
            allocate_jobs( bm, this_city, llogp, new_in_town );
        }
        // Educate general populace into skilled workers
        comm_id = HumanPopPrms.community_id;
        general_community = Settlements[this_city].job[comm_id].unemployed;
        finished_training = drandom(0.0, prop_maturing);
        new_in_town = ceil(finished_training * general_community);
        Settlements[this_city].job[comm_id].unemployed -= new_in_town;
        if( Settlements[this_city].job[comm_id].unemployed < 0.0 )
            Settlements[this_city].job[comm_id].unemployed = 0.0;
        allocate_jobs( bm, this_city, llogp, new_in_town );
    }

    // Sanity check on the settlement scale
    //sort_over_pop(bm, llogp);

    // Get final overall values
    HumanPopPrms.overall_tot_population = 0.0;
    for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
        HumanPopPrms.overall_tot_population += HumanPopPrms.tot_population[ethnic_grp];
    }


}

/*
 * \brief Allocate job seekers to the different sectors
 *
 */
void allocate_jobs( MSEBoxModel *bm, int this_city, FILE *llogfp, double new_in_town ) {
    double step1;
    int comm_id = HumanPopPrms.community_id;
    
    if (verbose > 3)
        printf("Allocating jobs\n");

    step1 = 1.0 - 1.0 / HumanPopPrms.avg_family_size;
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
    while ((done_it < 1) && (ethnic_grp < bm->max_num_ethnic_groups)){
        sum_prop = Settlements[this_city].pop_prop[ethnic_grp];
        if (sum_prop > type_check) {
            done_it = 1;
        }
        ethnic_grp++;
    }
    if (ethnic_grp >= bm->max_num_ethnic_groups)
        ethnic_grp = bm->max_num_ethnic_groups - 1;
    Settlements[this_city].pop_segments[ethnic_grp] += extended_family;
    Settlements[this_city].population += extended_family;
    Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].pop_segments[ethnic_grp] / Settlements[this_city].population;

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
            if ( HumanPopPrms.flag_stochastic ) {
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
                    jobs_assigned = job_seekers:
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
    int comm_id = HumanPopPrms.community_id;

    if (verbose > 3 )
        printf("Dealing with migrants");

    while (people_leaving > 0.0){
        step1 = (1.0 - 1.0 / (HumanPopPrms.avg_family_size * HumanPopPrms.prop_family_travelling));
        prop_family = drandom(0.0, step);
        if ( prop_family < 0.0)
            prop_family = 0.0;
        family_leaving = people_leaving * prop_family;
        job_leavers = people_leaving - family_leaving;
        if ( job_leavers < 0.0)
            job_leavers = 0.0;
        Settlements[this_city].job[comm_id].unemployed -= family_leaving;
        
        // Find who leaves - get job sector, if no unemployed leave a job (for a better offer presumably)
        
        if ( HumanPopPrms.flag_stochastic ) {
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
        if (num_iterations > HumanPopPrms.max_iterations ) {
            tot_pop_to_alloc = 0.0;
            this_alloc = 0.0;
            drifters = 0.0;
            Settlements[this_city].population -= people_leaving;
            if (Settlements[this_city].tot_unemployment_to_fill < people_leaving ) {
                drifters = people_leaving - Settlements[this_city].tot_unemployment_to_fill;
                tot_pop_to_alloc = 0.0;
                // All unemployed leave
                for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                    Settlements[this_city].job[njobs].unemployed = 0.0;
                    tot_pop_to_alloc += Settlements[this_city].job[njobs].employed;
                }
                
                // Rest from employed - do it proportionally
                if (tot_pop_to_alloc > 0.0) {
                    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                        this_alloc = drifters * (Settlements[this_city].job[njobs].employed) / tot_pop_to_alloc);
                        Settlements[this_city].job[njobs].employed -= this_alloc;
                    }
                }
            } else {
                // All from un-employed - do it proportionally
                Settlements[this_city].drifters = tot_unemployment_to_fill;
                for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                    tot_pop_to_alloc += Settlements[this_city].job[njobs].unemployed;
                }
                if (tot_pop_to_alloc > 0.0) {
                    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
                        this_alloc = drifters * (Settlements[this_city].job[njobs].unemployed) / tot_pop_to_alloc);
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

void do_employment(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    
    if (verbose > 2)
        printf("Do employment\n");
    
    for (this_city = 0; this_city < bm->max_active_cities; this_city++) {
        new_jobs = 0.0;
        skilled_workers = 0.0;
        tot_unemployment = 0.0;
        
        // Deal with new jobs
        max_active_occupations = bm->K_max_num_occupations;
        if ( max_active_occupations > job_gen_commmunity )
            max_active_occupations = job_gen_commmunity;
        
        Settlements[this_city].tot_jobs_avail = 0.0;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            this_jobs_avail = 0.0;
            nops = IndustryArray[njobs].num_operators[this_city];
            for (nt = 0; nt < nops; nt++) {
                this_jobs_avail += IndustryArray[njobs][this_city].operations[nt].crew; // number of jobs in active businesses based on demand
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
            tot_unemployment += Settlements[this_city].job[njobs].unemployed;
            skilled_workers += tot_skilled;
            
            // Sanity check
            if ( Settlements[this_city].job[njobs].employed < 0.0 )
                Settlements[this_city].job[njobs].employed = 0.0;
            if ( Settlements[this_city].job[njobs].unemployed < 0.0 )
                Settlements[this_city].job[njobs].unemployed = 0.0;
        }
        
        // Find other community members - those without skills
        comm_id = HumanPopPrms.community_id;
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
    int this_city;
    
    for (this_city = 0; this_city < bm->max_active_cities; this_city++) {
        // Check if a difference exists
        local_listed_pop = 0.0;
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            local_listed_pop += Settlements[this_city].job[njobs].employed;
            local_listed_pop += Settlements[this_city].job[njobs].unemployed;
        }
        comm_id = HumanPopPrms.community_id;
        local_listed_pop += Settlements[this_city].job[comm_id].unemployed;
        diff = fabs(local_listed_pop - Settlements[this_city].population);
        if (diff > buffer_rounding){
            if( Settlements[this_city].population > 0.0 ) {
                pop_scalar = local_listed_pop / Settlements[this_city].population;
                for ( ethnic_grp = 0; ethnic_grp < bm->max_num_ethnic_groups; ethnic_grp++ ) {
                    Settlements[this_city].pop_segments[ethnic_grp] *= pop_scalar;
                }
            } else {
                quit("Had a major population issue in city %d\n", this_city);
            }
        }
    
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
 * which is calculated in set-suitabilities
 *
 * Order of checking in code indicates imperative - TO DO: make dynamic based on realtive value or something
 *  with order checked:
 *  (1) aquaculture (as doesn't compete with other "land uses" really), also set num-fisheries
 *  (2) urban
 *  (3) mangrove (as nature can't be resisted in this case - aquaculture can over rule it but nothing else land use wise except perhaps urban)
 *  (4) plantation (legacy of first use in Borneo, where it was a major new use - and government controlled)
 *  (5) crop - and set num-farming simultaneously
 *  (6) tourism/mining/other - as don't preclude other uses
 *  (7) anything left over gets to be native forest - and set num-forestry accordingly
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
                                       
    if ( verbose > 2 )
        printf("Do use mapping\n");
    
    // Find demand (originally based on tot-sector-demand, but switched to cells_required as allocating cells in reality
    // Industry values stored in HumanPopPrms.IndustryDemand[land_use_type_id]
    urban-demand = HumanPopPrms.tot_population_orig * ( HumanPopPrms.overall_tot_population / HumanPopPrms.max-pop-density);
   
    // Re-initialise
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        SuitabilityArray.current_use[nu] = 0;
    }
    
    // Reset transition check
    for ( b = 0; b < bm->nbox; b++ ) {
        bm->boxes[b].transition_done = 0;
   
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

        tot_num_tourism += bm->boxes[b].num_tourism_present;        // As recorded at place of activities/resorts
        tot_num_mining += bm->boxes[b].land.num_mine_present;       // Assume terrestrial mining for now - TO DO IN FUTURE allow marine mining
        tot_num_forestry += bm->boxes[b].land.num_forestry;
        tot_num_other += bm->boxes[b].land.num_service_present;
        // For fisheries look at effort or fishing mortality applied - as recorded at place of activities/port
        for (nf = 0; nf < bm->K_num_fisheries; nf++) {
            if (bm->SP_FISHERYprms[sp][nf][flagF_id] > 0.0) { // Fishing mortality based case
                tot_num_fisheries += 1.0 - bm->MPA[b][nf];
            } else { // Effort based case
                tot_num_fisheries += bm->Effort[b][nf];
            }
        }
    }
    // Assign thresholds
    SuitabilityArray.current_use[land_aquaculture_id] = num_aquacult;
    SuitabilityArray.current_use[land_crop_id] = num_crop;
    SuitabilityArray.current_use[land_plantation_id] = num_plantation;
    SuitabilityArray.current_use[land_forest_id] = tot_num_forestry;
    SuitabilityArray.current_use[land_tourism_id] = tot_num_tourism;
    SuitabilityArray.current_use[land_urban_id] = num_urban;
    SuitabilityArray.current_use[land_mining_id] = tot_num_mining;
    SuitabilityArray.current_use[land_services_id] = tot_num_other;
    SuitabilityArray.current_use[land_fish_id] = tot_num_fisheries;
    
    // Update tourism infrastructure investment
    if (SuitabilityArray.current_use[land_tourism_id] < SuitabilityArray.suitability_demand[land_tourism_id]) {
        HumanPopPrms.tourism_infrastructure_invest = HumanPopPrms.tourism_infrastructure_invest_orig;
    } else {
        HumanPopPrms.tourism_infrastructure_invest = 0.0;
    }
    
    // Rank and assign each use type
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        sort_2darray_descending(SuitabilityArray.suitability, bm->nbox, nu);
        // Running over the boxes ordered in descending order based on suitability for this land use test for transition
        // Theoretically should allocate native forests too - but will they just "grow"?
        // TO DO: check this assumption
        for ( b = 0; b < bm->nbox; b++ ) {
            check_this_box = 0;
            switch ( nu ) {
                case land_aquaculture_id:
                    if ((bm->boxes[otherb].land.coastal = TRUE) || ( bm->boxes[otherb].type type != LAND ))
                        check_this_box = 1;
                    break;
                case land_urban_id:
                case land_plantation_id:
                case land_crop_id:
                case land_forest_id:
                case land_tourism_id:
                case land_mining_id:
                case land_services_id:
                    if ( bm->boxes[otherb].type type == LAND )
                        check_this_box = 1;
                    break;
                case land_fish_id:
                    check_this_box = 0;  // As fisheries handled in another way
             }
            
            if ( !check_this_box )  // Don't check this box so skip ahead
                continue;
            
            if (( SuitabilityArray.current_use[nu] < SuitabilityArray.suitability_demand[nu]) && (bm->boxes[b].transition_done < 1)) {
                stochastic_scalar = drandom(0.0,1.0);
                if (stochastic_scalar < SuitabilityArray.suitability[b][nu]) {
                    SuitabilityArray.current_use[nu] += 1;
                    bm->boxes[b].transition_done = 1;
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
                            break;
                        case land_tourism_id:
                            step1 = ceil(SuitabilityArray.suitability_demand[nu] - SuitabilityArray.current_use[nu]);
                            if (step1 < 1.0)
                                set step1 = 1.0;
                            num_new_op = drandom(0.0,step1);
                            bm->boxes[b].num_tourism_present += num_new_op;
                            step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                            if(step2 < 0)
                                step2 = 0;
                            SuitabilityArray.current_use[nu] += step2;
                            break;
                        case land_mining_id:
                            step1 = ceil(SuitabilityArray.suitability_demand[nu] - SuitabilityArray.current_use[nu]);
                            if (step1 < 1.0)
                                set step1 = 1.0;
                            num_new_op = drandom(0.0,step1);
                            bm->boxes[b].land.num_mine_present += num_new_op;
                            step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                            if(step2 < 0)
                                step2 = 0;
                            SuitabilityArray.current_use[nu] += step2;
                            break;
                        case land_services_id:
                            step1 = ceil(SuitabilityArray.suitability_demand[nu] - SuitabilityArray.current_use[nu]);
                            if (step1 < 1.0)
                                set step1 = 1.0;
                            num_new_op = drandom(0.0,step1);
                            bm->boxes[b].land.num_service_present += num_new_op;
                            step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                            if(step2 < 0)
                                step2 = 0;
                            SuitabilityArray.current_use[nu] += step2;
                            break;
                        case land_forest_id:
                            if ((bm->boxes[b].land.forest_state == shrub_state_id) || (bm->boxes[b].land.forest_state == tree_state_id)) {
                                step1 = ceil(SuitabilityArray.suitability_demand[nu] - SuitabilityArray.current_use[nu]);
                                if (step1 < 1.0)
                                    set step1 = 1.0;
                                num_new_op = drandom(0.0,step1);
                                bm->boxes[b].land.num_forestry += num_new_op;
                                step2 = (int)(num_new_op - 1.0);  // As already added 1 above
                                if(step2 < 0)
                                    step2 = 0;
                                SuitabilityArray.current_use[nu] += step2;
                            }
                            break;
                    }
                }
            }
        }
    }
   
   
    // Do degradation if demand < what's already present
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        
        if (nu == land_fish_id)  // Handled elsewhere
            continue;
        
        while ( SuitabilityArray.suitability_demand[nu] < SuitabilityArray.current_use[nu]){
            b = (int)(floor(drandom(0.0, SuitabilityArray.num_suitable_boxes[nu])));
            SuitabilityArray.current_use[nu] -= 1;
            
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
                    if (bm->boxes[b].land.num_farms <= 0)
                        bm->boxes[b].land.forest_state = no_vege_id;
                    break;
                case land_tourism_id:
                    bm->boxes[b].num_tourism_present -= 1;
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
   
void do_landuse(MSEBoxModel *bm, FILE *llogfp) {
    double mean_npp = 0.0;
    double num_land_boxes = 0.0;

    if(verbose > 2)
       printf("Do land use\n");
   
   // Primary production on land (non-wetland forests, crops and grasslands)
   for ( b = 0; b < bm->nbox; b++ ) {
       if ( bm->boxes[otherb].type type == LAND ) {
           npp_rain = TerrestrialPrms.npp_rain_const * ( 1 - exp( -1.0 * TerrestrialPrms.npp_rain_coefft * bm->boxes[b].rainfall));
           npp_temp = TerrestrialPrms.npp_temp_const / ( 1 + exp( TerrestrialPrms.npp_tempA - (TerrestrialPrms.npp_tempB * bm->boxes[b].land.temp)));
           if (npp_rain < npp_temp)
               bm->boxes[b].land.npp = npp_rain;
           else
               bm->boxes[b].land.npp = npp_temp;
           if ( npp < TerrestrialPrms.npp_thresh )
               bm->boxes[b].land.npp = TerrestrialPrms.npp_thresh;
           mean_npp +=  bm->boxes[b].land.npp;
           num_land_boxes += 1.0;
       }
    }
    mean_npp /= num_land_boxes;
    
   
   // Forest succession
    for ( b = 0; b < bm->nbox; b++ ) {
        if ( bm->boxes[otherb].type type == LAND ) {
            if (bm->boxes[b].land.forest_state == no_vege_id) {
                bm->boxes[b].land.forest_state = crop_state_id;  // naturally transition to grassland before trees re-establish
            } else if( bm->boxes[b].land.forest_state == crop_state_id) {
                bm->boxes[b].land.succession_counter = 1;
            } else if ( bm->boxes[b].land.forest_state > 0 ) {
                // Forest cover
                bm->boxes[b].land.succession_counter += 1;
                bm->boxes[b].land.npp_multiplier = npp / mean-npp )
          
                // Catastrophic disturbance due to population actions or storms
                real_disturb_rate = 0.0;
                this_disturb_rate_pop = TerrestrialPrms.disturb_rate_pop * (bm->boxes[b].land.pop_gradient * 2.0 + 1.0 ));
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
                    }
                    if ( bm->boxes[b].land.forest_state == tree_state_id ) {
                        bm->boxes[b].land.succession_counter = ceil( bm->boxes[b].land.succession_counter * (disturb_check / real_disturb_rate));
                        if ( bm->boxes[b].land.succession_counter < TerrestrialPrms.forest_state_change3 ) {
                            bm->boxes[b].land.forest_state = tree_state_id;
                        }
                        if ( bm->boxes[b].land.succession_counter < TerrestrialPrms.forest_state_change2 ) {
                            bm->boxes[b].land.forest_state = crop_state_id;
                        }
                    }
                                                  
                }
          
                // Do growth succession
                bm->boxes[b].land.plantation_cover = 0.0;
                if ((bm->boxes[b].land.forest_state == crop_state_id) && (TerrestrialPrms.forest_state_change2 <= bm->boxes[b].land.succession_counter * TerrestrialPrms.npp_multiplier)) {
                    bm->boxes[b].land.forest_state = shrub_state_id;
                    if (bm->boxes[b].land.forest_cover == 0.0) {
                        bm->boxes[b].land.forest_cover = TerrestrialPrms.min_forest_cover;
                    }
                    bm->boxes[b].land.succession_counter = TerrestrialPrms.orest_state_change2;
                }
                if (bm->boxes[b].land.forest_state > 1) {
                    // Grow forest
                    bm->boxes[b].land.forest_cover += ((1.0 - bm->boxes[b].land.forest_cover) * TerrestrialPrms.forest_growth_rate - TerrestrialPrms.forest_mort_rate) * bm->humandt);
                    if (bm->boxes[b].land.forest_cover > 1.0)
                        bm->boxes[b].land.forest_cover = 1.0;
                } else {
                    // Grow meadow instead - as distinct from crops
                    bm->boxes[b].land.crop-cover = (TerrestrialPrms.ag_suit_npp * bm->boxes[b].land.npp / TerrestrialPrms.max_ag_suit);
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
                    if( neighbour_count >= TerrestrialPrms.state3-num-neigh-thresh )
                        bm->boxes[b].land.forest_state = tree_state_id;
                }
                if (bm->boxes[b].land.forest_state == plantation_state_id) {
                    bm->boxes[b].land.plantation_cover = bm->boxes[b].land.forest_cover;
                }
          
                // Damage due to tourism
                forest_degrade = bm->boxes[b].land.tourism_damage_rate * bm->humandt;
                bm->boxes[b].land.forest_cover -= forest_degrade;
                if (bm->boxes[b].land.forest_cover < 0.0){
                    bm->boxes[b].land.forest_cover = 0.0;
                    bm->boxes[nb].land.forest_state = no_vege_id;
                }
                bm->boxes[nb].succession_counter = floor( bm->boxes[nb].succession_counter - forest_degrade );
                if (bm->boxes[nb].succession_counter < 1)
                    bm->boxes[nb].succession_counter = 1;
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
 
   // Calculate ecosystem services and indictors
            bm->boxes[b].land.flow = bm->boxes[b].rainfall * bm->boxes[b].land.flow_rate; // TO DO: In systems where don't get saturating rains then make this meaningful (was 1.0)
            bm->boxes[b].land.cropping_value = (TerrestrialPrms.ag_value * bm->boxes[b].land.ag_suit - bm->boxes[b].land.use_impact)
            bm->boxes[b].land.forest_value = (TerrestrialPrms.wood_value * (bm->boxes[b].land.forest_state - 1));
            bm->boxes[b].land.env_degrade = (bm->boxes[b].land.pop_gradient * TerrestrialPrms.ecoservice_deg_factor);
            bm->boxes[b].land.water_value = TerrestrialPrms.water_value_param * bm->boxes[b].land.flow;
            bm->boxes[b].land.rain_value = bm->boxes[b].rainfall  // TO DO: in systems where don't get saturating rains then make this meaningful
            bm->boxes[b].land.ecoservices_value = (  bm->boxes[b].land.cropping_value +  bm->boxes[b].land.rain_value +  bm->boxes[b].land.water_value +  bm->boxes[b].land.forest_value -  bm->boxes[b].land.env_degrade );
            /*
            if (bm->boxes[b].land.ecoservices_value > TerrestrialPrms.max_ecoservice_value) // was 200
                bm->boxes[b].land.ecoservices_value = TerrestrialPrms.max_ecoservice_value;
            if (bm->boxes[b].land.ecoservices_value < TerrestrialPrms.min_ecoservice_value)  // was 1
                bm->boxes[b].land.ecoservices_value = TerrestrialPrms.min_ecoservice_value ;
            */
        }
    }
   
    return;
   
}
   
   ;;------------------------------------------------------------------------------------
   ;; Do living human industries
   ;; which in this case are cropping, plantation forestry and aquaculture/fish farming
   to do-forestry-farming
   
   ;print "Do forestry and farming"
   
   let area_per_farmer (1 / farmers-per-area)
   ask land-patches 
   [ set foregone-logging 0.0 
    set restore_num 0.0 ] ; initialise the trackers
   
   ask land-patches [  
                     set forest_state round forest_state ;; So forest_state is an integer value to test against
                     
                     ;; Agriculture - need to tend crops so don't transition into forest
                     ; get local farming population
                     let farm-workers (count farmers with [ home-settlement = my-settlement ])
                     set agricult_profit 0
                     ifelse ( is-crop? = true) 
                     [ set forest_state 1
                      let flow rainfall / 30.0  ;; may want to replace this with actual water flow as in original Maya model - so now just doing it based on averagedaily rainfall
                      set ag-suit ( ag-suit-npp * npp - ag-suit-slope * slope - ag-suit-flow * flow + ag-suit-soils * soil-prod - use-impact)  
                      if (ag-suit > max-ag-suit) [ set ag-suit max-ag-suit]
                      if ( ag-suit < 0.0 ) [ set ag-suit 0.0 ]
                      set crop-cover ((ag-suit / max-ag-suit) * area_per_farmer * farm-workers / cell_area)
                      if (crop-cover > 1.0) [ set crop-cover 1.0 ]
                      set ag-yield (max-yield * crop-cover * prop_land_harvested * ( 1 - processing_loss ) * (1 - origin-shift * ( exp (slope-yield * ag-suit)  )))
                      if (ag-yield < 0) [set ag-yield 0]
                      set agricult_profit (cropping-value * ag-yield - estab-cost)
                      ]
                     [ if ( forest_state > 1 ) [ set crop-cover 0 ]
                      set ag-yield 0
                      set agricult_profit 0
                      ]
                     
                     ;type "Time " type ticks type " x " type pxcor type " y " type pycor type " 4th forest_cover " type forest_cover type " forest_state " print forest_state
                     
                     ;; Forestry of native forests - only harvest if stage 3 (stage 2 immature)
                     set logging-prod 0.0     
                     let forestry-workers (count loggers with [ home-settlement = my-settlement ])
                     if ((forest_state = 3) and (forest_cover > 0.0))
                     [ let blue-econ 0.0
                      if ( mangrove-cover > 0.0 ) [   
                 let blueC-footprint (sum [mangrove-above-biom] of water-patches with [distance myself <= cruise_distance ])
                 set blueC-footprint (blueC-footprint / (10 ^ 9))
                 set blue-econ (blueC-footprint * C-value)
                 ]
                      let old-cover forest_cover
                      let harvest_check random-float 1.0
                      if (blue-econ-on = true) 
                      [ if ((blue-econ / used-blue-econ-thresh) > 1.0) 
                       [ set harvest_check ( harvest_check * blue-econ / used-blue-econ-opt ) 
                        set foregone-logging (foregone-logging + (blue-econ / used-blue-econ-opt))]
                       ]   
                      
                      let do_harvest? true
                      if (stochastic_harvest? = true) [
                     ifelse (harvest_check <= prop_harvest) 
                     [ set do_harvest? true ]
                     [ set do_harvest? false ]
                     ]
                      
                      if (do_harvest? = true) 
                      [
                       let harvest_area cell_area
                       let needed_loggers ( loggers-per-area * cell_area * forest_cover )
                       ifelse ( forestry-workers >= needed_loggers ) 
                       [ set harvest_area cell_area ]
                       [ set harvest_area ( cell_area * forestry-workers / needed_loggers) ]
                       let area_reduction ( harvest_area / cell_area )
                       let hr 0.0
                       ifelse ( selective_logging? = false)
                       [ set logging-prod ( harvest_area * harvest_per_area_wood * forest_cover * rel_trunk_density )
                        set loggging-profit (logging-prod * wood-value - logging-cost * forest_cover)
                        set forest_state 1
                        set succession_counter 1
                        set forest_cover (forest_cover - area_reduction)
                        if (forest_cover < 0.0) [ set forest_cover 0.0 ]
                        set hr area_reduction
                        
                        ;type "Time " type ticks type " logging-prod " type logging-prod type " harvest_area " type harvest_area
                        ;type " harvest_per_area_wood " type  harvest_per_area_wood type " forest_cover " type forest_cover type " rel_density " print rel_trunk_density
                        
                        ]
                       [ set logging-prod ( harvest_area * harvest_per_area_wood * forest_cover * rel_trunk_density * prop_selective )
                        set loggging-profit (wood-value * logging-prod - logging-cost * forest_cover * prop_selective)
                        set forest_state  2  
                        set area_reduction ( area_reduction * prop_selective )
                        set succession_counter forest_state_change2
                        set forest_cover (forest_cover - area_reduction)
                        if (forest_cover < 0.0) [ set forest_cover 0.0 ]
                        set hr area_reduction
                        ]
                       set mangrove-harvest hr
                       ]            
                      ]
                     
                     ;; Plantation forestry
                     if (forest_state = 4) 
                     [ set plantation-prod 0.0 
                      ifelse (non_lethal_harvest = true )
                      [  ; Collecting rubber or palm oil
                       if ( forest-use-age > age_harvest ) 
                       [ let prod_per_area (min-prod-per-area + forest-use-age * (max-prod-per-area - min-prod-per-area) / ( age-fully-mature - age_harvest))
                        if (prod_per_area > max-prod-per-area) [ set prod_per_area max-prod-per-area ]
                        set plantation-prod ( cell_area * prod_per_area * forest_cover * processing_efficiency )
                        set plantation-profit (plantation-value * plantation-prod - oil-prod-cost * plantation-prod)
                        ]
                       ]
                      [ ; Logging plantations
                       if ( forest-use-age > age_harvest ) 
                       [ set forest-use-age 0  ; as all just cut down 
                        set plantation-prod ( cell_area * harvest_per_area_wood * forest_cover * rel_trunk_density )
                        set plantation-profit (plantation-value * plantation-prod - logging-cost * forest_cover)
                        set forest_cover 0.0
                        ]]
                      set forest-use-age (forest-use-age + bm->humandt)    
                      
                      ;file-open "log.txt"
                      ;file-type "Time: " file-type Year file-type " x: " file-type pxcor file-type " y: " file-type pycor file-type " plantation-prod " file-type plantation-prod
                      ;file-type " cell_area " file-type cell_area file-type " harvest_per_area_wood " file-type harvest_per_area_wood file-type " forest_cover " file-type forest_cover
                      ;file-type " rel_density " file-type rel_density file-type " forest_state " file-type forest_state file-type " forest-use-age " file-type forest-use-age 
                      ;file-type " age_harvest " file-print age_harvest
                      ;file-close
                      
                      ]       
                     ] 
   matrix:set sector-prod 0 0 (sum [logging-prod] of land-patches)
   matrix:set sector-prod 1 0 (sum [plantation-prod] of land-patches)
   matrix:set sector-prod 2 0 (sum [ag-yield] of land-patches)
   
   ;; Aquaculture
   ask patches with [is-aquacult? = false] [ set aquacult-prod 0.0 ]
   ask patches with [is-aquacult? = true] [
         ;; Use logistic growth function to represent grow out pond production - with fixed cost of feed 
         let FFworkers (sum [members] of fishfarmers with [ (home-settlement = my-settlement) and (income > 0.0) ])
         let new-num-pens (FFworkers * pen_per_worker)
         let pen-loss (num-pens * pen-degrade-rate * bm->humandt)
         ifelse (new-num-pens >= num-pens) 
         [ set num-pens new-num-pens - pen-loss ]
         [ set num-pens (num-pens - pen-loss) ]
         set aquacult-cover ( num-pens * pen-area / cell_area )
         if (aquacult-cover > 1.0)  ;; As can't exceed the available area
         [ set aquacult-cover 1.0
          let step1 ( num-pens * pen-area / cell_area )
          let step2 aquacult-cover / step1
          set num-pens (num-pens * step2)
          ]
         let this_pen_capacity (pen_capacity * aquacult-cover)     
         if ((this_pen_capacity > 0.0) and (farmedfish-biomass = 0)) [ set pen-use-age 0 ]
         
         let FFgrow 0.0
         if (aquacult-cover > 0.0) [ set FFgrow ( farmedfish-biomass * growrate_farmedfish * ( 1.0 - farmedfish-biomass / this_pen_capacity)  * ( 0.6 + random-float 0.6)) ]
         if ( FFgrow < 0.0) [ set FFgrow 0.0 ]
         let FFmort ( farmedfish_mort * farmedfish-biomass ) * ( 0.8 + random-float 0.2)
         let FFstock 0.0
         if (pen-use-age = 0) 
         [ set FFstock stocking_rate ] ; not a per time rate as once off event
         
         set farmedfish-biomass (farmedfish-biomass + ( FFgrow - FFmort ) * bm->humandt + FFstock)
         if (farmedfish-biomass < 0) [ set farmedfish-biomass 0 ]    
         let startff farmedfish-biomass 
         
         let harvested? false     
         
         ifelse (pen-use-age >= age_harvest_pen) ; ready to harvest
         [ set aquacult-prod (farmedfish-biomass * (1.0 - prop_guts))
          set aquacult-profit (aquacult-value * farmedfish-biomass - aquacult-cost * num-pens)
          set pen-use-age 0
          set farmedfish-biomass 0.0
          set harvested? true
          ]
         [ set aquacult-prod 0.0
          set aquacult-profit 0.0
          set pen-use-age (pen-use-age + bm->humandt)
          ]
         
         if (harvested? = false ) [
                                   ifelse (farmedfish-biomass >= (harvest_buffer * this_pen_capacity))  ; ready to harvest
                                   [ set aquacult-prod ((farmedfish-biomass - this_pen_capacity) * (1.0 - prop_guts))
                                    set aquacult-profit (aquacult-value * farmedfish-biomass - aquacult-cost * num-pens)
                                    set farmedfish-biomass this_pen_capacity
                                    set pen-use-age (pen-use-age + bm->humandt)
                                    set harvested? true
                                    ]
                                   [ set aquacult-prod 0.0
                                    set aquacult-profit 0.0
                                    set pen-use-age (pen-use-age + bm->humandt)
                                    ]
                                   ]       
         ]
   matrix:set sector-prod 3 0 (sum [aquacult-prod] of patches)
   
   ask patches with [is-aquacult? = false] [ ; just to be careful - helps degrade old pens
          set num-pens 0.0
          ]
   
   ask patches with [num-pens = 0.0] [  ; abandoned pens mean no local aquaculture
    set is-aquacult? false
    ]
   
   
   
   end
   
   ;;------------------------------------------------------------------------------------
   ;; Do tourism activities (and pressure on living resources as a result). Based on tourism NetLogo model of Casagrandi, R. and S. Rinaldi. 2002. (by Fabio Boschetti and Nicky Grigg)
   to do-tourism
   
   ;print "Do tourism"
   
   ask patches [ set tourism_effort 0.0 ]
   
   ;; Deal with tourism numbers, infrastructure and economics
   ask settlements [
                    set current-place self
                    ;; do damage from visitors
                    let this_num_tourops (sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0) ])
                    if (this_num_tourops > 0) [
             ask patches with [distance current-place <= tour_distance ][ 
                     let home_dist distance current-place
                     if (home_dist = 0) [ set home_dist 1 ]
                     set tourism_effort ( tourism_effort + effort_per_operator * this_num_tourops / home_dist )  ;; so effort decays with distance from home settlement
                     ]
             ]
                    set tourism-damage-rate (tourism_infrastruct_damage_rate * tourism-infrastructure + tour_op_damage_rate * tourism_effort + tourism_damage_rate * tourism-visits)
                    
                    let visits-per-operator 0.0
                    let crowding_factor 0.0
                    if (tourism-state = 1) 
                    [ set visits-per-operator visits-per-op-eco
                     set crowding_factor crowding_factor_eco ] 
                    if (tourism-state = 2) 
                    [ set visits-per-operator visits-per-op-van
                     set crowding_factor crowding_factor_van ] 
                    if (tourism-state = 3) 
                    [ set visits-per-operator visits-per-op-mass
                     set crowding_factor crowding_factor_mass ] 
                    
                    ;; adjust investment and infrastructure
                    let depreciate (depreciation_rate * tourism-infrastructure * bm->humandt)
                    let invest ( tourism_infrastructure_invest * tourism-visits * bm->humandt)
                    let incoming_tourists (( tourism-visits * (tourism_env_coefft * local-enviro / (local-enviro + expectation_on_env) + tourism_infrastruct_coefft * tourism-infrastructure / (tourism-infrastructure + expectation_on_infrastruct * tourism-visits + expectation_on_infrastruct))) * bm->humandt)
                    let crowding ( tourism-visits * (tourism_competition_coefft - tourism-visits * crowding_factor) * bm->humandt)
                    if (crowding < 0.0) [ set crowding 0.0 ]
                    
                    ;; update stock values
                    set tourism-infrastructure (tourism-infrastructure - depreciate + invest )
                    set tourism-visits ( tourism-visits + incoming_tourists - crowding )
                    
                    let scalar1 (random-float tourism_CV)
                    let scalar2 random-float (-1.0 * tourism_CV)
                    let random_factor (scalar1 + scalar2)    
                    if (tourism-visits > (visits-per-operator * this_num_tourops * bm->humandt * 365.0 * random_factor)) ;; Going from per night to per bm->humandt
                    [ set tourism-visits (visits-per-operator * this_num_tourops) 
                     set max_beds_hit max_beds_hit + 1 ]
                    if (tourism-visits < 0.0) [ set tourism-visits 0.0 ]
                    
                    if ((tourism-state < 3) and (max_beds_hit >= tourism-state-change ))
                    [ set max_beds_hit 0
                     set tourism-state (tourism-state + 1)]
                    ]
   set total_visits (sum [tourism-visits] of settlements)
   matrix:set sector-prod 4 0 total_visits  
   
   end
   
   ;;------------------------------------------------------------------------------------
   ;; Work out fishing effort levels to apply on fish stocks
   to do-fishing
   
   ;print "Do fishing"
   
   ;; Tally up last catch
   set total_catch (sum [ fishcatch ] of patches)
   set total_value ( total_catch * fish_price )
   let mgmt_scalar 1.0
   
   ; Check management actions - if in place
   if (Use_quota? = true) [
                           let num_water count (patches with [is-land? = false])
                           let Bmsy ((( 1.0 / ( 1.0 + fish_production_mu)) ^ ( 1.0 / fish_production_mu)) * carrying_capacity * num_water)
                           let Cmsy ((fish_growth_rate * carrying_capacity * num_water) / 4.0)  ; analytic solution for yield y = F(B) at maximum (turning point) F'(B) = 0 assuming schafer logistic model for population form
                           let scalar 1.0
                           if ( total_catch > 0 ) [  ; Trying to get to a sustainable point
                 set scalar ( Cmsy / total_catch )
                 ]
                           if ( scalar > 1.0 ) [ set scalar 1.0 ]
                           if (( total_catch = 0 ) and ( sum ([fish-biomass] of water-patches) > 0.0)) [ set scalar 1.0 ]   ; In case the fishery was closed previously
                           set mgmt_scalar scalar
                           ]
   
   
   ; Deal with last time steps efforts
   ask settlements [
                    set catch-prod 0.0
                    set current-place self
                    ; Sum up past catch and profit
                    let val-prod (sum [fishcatch] of water-patches with [distance current-place <= cruise_distance ]) 
                    let fished_cells (count water-patches with [distance current-place <= cruise_distance ]) 
                    let tot_fishing_effort (sum [fishing_effort] of water-patches with [distance current-place <= cruise_distance ])
                    set catch-prod ( val-prod )
                    ask patch-here [ set patch-catch-prod ([catch-prod] of current-place) ]
                    set catch-profit (( val-prod * fish_price ) - (tot_fishing_effort * effort_cost))
                    set cpue 0.0
                    if (tot_fishing_effort > 0.0) [ set cpue (catch-prod / tot_fishing_effort) ]
                    ]
   
   ; Re-initialise
   ask water-patches 
   [ set fishing_effort 0.0 
    set foregone_effort 0.0 ]
   
   ask settlements [
                    set current-place self
                    let effort_scalar 1.0
                    if (cpue < min_cpue) [ set effort_scalar (1.0 - prop_effort_shift)]
                    if (cpue > max_cpue) [ set effort_scalar (1.0 + prop_effort_shift)]   
                    
                    ; Do new effort calculations
                    let this_num_fishers (sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ])
                    ifelse (this_num_fishers > 0) 
                    [ set fishing_village? true
                     ; Find potential blue C value
                     let blueC-footprint 1.0  ;; TO DO - mangrove-cover?
                     let blue-econ (C-value * ((blueC-footprint * C-value) / 10 ^ 4))
                     
                     ; Find base fishing effort level
                     ask water-patches with [distance current-place <= cruise_distance ][ 
   let home_dist distance current-place
   if (home_dist = 0) [ set home_dist 1 ]
   set fishing_effort ( fishing_effort + effort_per_fisher * this_num_fishers * effort_scalar / (home_dist * fuel_effect))  ;; so effort decays with distance from home settlement
   
   ; Down scale effort if have other options
   if ((blue-econ-on = true) and ( blue-econ > used-blue-econ-thresh)) [ 
                                      let start_effort fishing_effort
                                      set fishing_effort (fishing_effort * (1.0 - blue-econ / used-blue-econ-opt)) 
                                      if (fishing_effort < 0.0) [ set fishing_effort 0.0]
                                      let end_effort fishing_effort
                                      set foregone_effort (foregone_effort + (start_effort - end_effort))
                                      ]
   
   ; Take into account fisheries management (quotas)
   if (Use_quota? = true) [ set fishing_effort ( fishing_effort * mgmt_scalar )  ]         
   ]  
                     ]
                    [ set fishing_village? false ]
                    
                    ;; Recognise the adjustment in fishers
                    if (effort_scalar < 1.0) 
                    [ let lost_fishers (this_num_fishers * prop_effort_shift)
                     let fishers_present (sum ([members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ]))
                     ifelse (lost_fishers < fishers_present) 
                     [ ask fishers with [ (home-settlement = current-place) and (income > 0.0) ] [ set members (members - lost_fishers) ]  ;; As only losing some of them
                      ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members (members + lost_fishers) ]] 
                     [ ask fishers with [ (home-settlement = current-place) and (income > 0.0) ] [ set members 0.0 ]  ;; As losing all of them
                      ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members (members + fishers_present) ]]
                     ]
                    if (effort_scalar > 1.0) 
                    [ let gain_fishers (this_num_fishers * prop_effort_shift)
                     let extra_present (sum([members] of fishers with [ (home-settlement = current-place) and (income = 0.0) ]))
                     ask fishers with [ (home-settlement = current-place) and (income > 0.0) ] [ set members (members + gain_fishers) ]
                     ifelse (extra_present >= gain_fishers) 
                     [ ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members (members - gain_fishers) ]]
                     [ ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members 0.0 ]
                      let pop_diff (gain_fishers - extra_present)
                      set worker_population (worker_population + pop_diff)
                      set population (population + pop_diff) ]
                     ]  
                    
                    ]
   matrix:set sector-prod 7 0 (sum [catch-prod] of settlements)
   
   end
   
   ;;------------------------------------------------------------------------------------
   ;; Do industrial activity
   to do-industries
   let potential_prod 0.0
   let step3 0.0
   let resource_use_rate 0.0
   
   ;print "Do mining"
   
   ;; mining - TO DO IN FUTURE allow for variable extraction_rate, prices and costs
   ask settlements [
                    set current-place self
                    let mine_workers (sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0) ])
                    let num_sites (count patches with [ mining-town = current-place])
                    let mine_check (sum [num-mining] of patches)    
                    ifelse (mine_workers > 0.0) [
               ask patches with [ mining-town = current-place] [
            set resource_use_rate (mine_workers * extraction_rate * bm->humandt / num_sites)        
            let reserve_contrib (nonrenewable_resources ^ mine_reserve_coefft)
            let value_contrib (resource_price ^ mine_price_coefft)
            set potential_prod (exp(short_run_coefft) * reserve_contrib * value_contrib)
            if (resource_use_rate > potential_prod) [ set resource_use_rate potential_prod ]
            let step1 random-float 1.0
            let step2 random-float 1.0
            set step3 (sqrt(-2.0 * (log step1 10 )) * cos(2.0 * 3.1415926 * step2))
            set mining-prod (step3 * sqrt(mining-var) + potential_prod)
            set nonrenewable_resources ( nonrenewable_resources -  mining-prod )
            if (nonrenewable_resources < 0.0) [ set nonrenewable_resources 0.0 ]
            set mining-profit (mining-prod * resource_price - mining-cost * mining-prod)
            ]
               ]
                    [ set potential_prod 0.0
                     set step3 0.0
                     set resource_use_rate 0.0 ]    
                    ]    
   matrix:set sector-prod 5 0 (sum [mining-prod] of patches)
   
   ;; do spread of mining of resources dwindle
   ask patches with [ num-mining > 0 ][ 
     if (nonrenewable_resources < (dwindling_mineral_level * init_nonrenewable_resources)) 
     [ let mine-extent (sum [ num-mining ] of neighbors)
      if (mine-extent = 0) [ ask one-of neighbors 
                            [ set num-mining ( num-mining + 1) ]
                            set mining-town current-place ]
      ]
     ]
   
   ;; Other industries
   ask settlements [
                    set current-place self
                    set prop_indig 0.0
                    if ( population > 0.0 ) [ set prop_indig (indigenous_population / population) ]
                    
                    set indust-prod ( sum [logging-prod] of patches with [my-settlement = current-place])
                    set indust-prod ( indust-prod + (sum [plantation-prod] of patches with [my-settlement = current-place]))
                    set indust-prod ( indust-prod + (sum [mining-prod] of patches with [my-settlement = current-place])) 
                    set indust-prod ( indust-prod + (sum [aquacult-prod] of patches with [my-settlement = current-place])) 
                    set indust-prod ( indust-prod + catch-prod) 
                    
                    let service_capital_depreciation ( service_capital / avg_life_service_capital )
                    let service_capital_invest ( indust-prod * prop_indust_output_alloc_services )
                    set service_capital ( service_capital + bm->humandt * ( service_capital_invest - service_capital_depreciation ))
                    set service_output ( service_capital * prop_capacity_util / service_capital_output_ratio )
                    if ( service_output < 0.0 ) [ set service_output 0.0 ]
                    
                    ;file-open "log.txt"
                    ;file-type "Time: " file-type Year file-type " settlement: " file-type self file-type " service_output " file-type service_output
                    ;file-type " service_capital " file-type service_capital file-type " prop_capacity_util " file-type prop_capacity_util 
                    ;file-type " service_capital_output_ratio " file-print service_capital_output_ratio
                    ;file-close
                    
                    ;; GDP / GPI     
                    let weight_contribution (trades_weighting * (1.0 - prop_indig))
                    if (weight_contribution > 1.0) [ set weight_contribution 1.0 ]
                    set indust-prod ( sum [logging-prod] of patches with [my-settlement = current-place])
                    set indust-prod ( indust-prod + (sum [plantation-prod] of patches with [my-settlement = current-place]))
                    set indust-prod ( indust-prod + (sum [mining-prod] of patches with [mining-town = current-place])) ; indust is in charge of logging, plantations and mining
                    
                    set trade-GDP (wood-value * ( sum [logging-prod] of patches with [my-settlement = current-place]))
                    set trade-GDP ( trade-GDP + (plantation-value * (sum [plantation-prod] of patches with [my-settlement = current-place])))
                    set trade-GDP ( trade-GDP + (resource_price * (sum [mining-prod] of patches with [mining-town = current-place])))
                    let indig-trade-GDP ((1.0 - weight_contribution) * trade-GDP)
                    let worker-trade-GDP (weight_contribution * trade-GDP)
                    
                    let service-GDP service_output * service-value
                    let indig-service-GDP ((1.0 - weight_contribution) * service-GDP)
                    let worker-service-GDP (weight_contribution * service-GDP)   
                    
                    set ecoserv-benefit (mean [ecosystem-services-value] of my-influence-patches )
                    set ecoserv-GDP ecoserv-benefit * ecoserv-value 
                    let indig-ecoserv-GDP indig-C-payout
                    let worker-ecoserv-GDP worker-C-payout
                    let realised-ecoserv-GDP (indig-ecoserv-GDP + worker-ecoserv-GDP)
                    
                    set ag-yield-GDP settlement-ag-yield * ag-value
                    set tourism-GDP tourism-visits * visit-value 
                    
                    let indig-tourism-GDP ((1.0 - weight_contribution) * tourism-GDP)
                    let worker-tourism-GDP (weight_contribution * tourism-GDP)
                    
                    let aquacult-GDP (aquacult-value * (sum [farmedfish-biomass] of patches with [my-settlement = current-place]))
                    let val-prod (sum [fishcatch] of water-patches with [distance current-place <= cruise_distance ]) 
                    let fishing-GDP ( val-prod * fish_price )
                    set blue-GDP (aquacult-GDP + fishing-GDP)
                    
                    ifelse ( population = 0 ) [ set gdp-per-cap 0.0 ]
                    [ set gdp-per-cap (( ag-yield-GDP + trade-GDP + tourism-GDP + blue-GDP + realised-ecoserv-GDP )  / population ) ]
                    ifelse ( indigenous_population = 0 ) [ set indigenous-gdp-per-cap 0.0 ]
                    [ set indigenous-gdp-per-cap  (( ag-yield-GDP + fishing-GDP + indig-tourism-GDP + indig-service-GDP + indig-trade-GDP + indig-ecoserv-GDP ) / indigenous_population ) ]
                    ifelse ( worker_population = 0 ) [ set worker-gdp-per-cap 0.0 ]
                    [ set worker-gdp-per-cap (( aquacult-GDP + worker-tourism-GDP + worker-service-GDP + worker-trade-GDP + worker-ecoserv-GDP) / worker_population) ]
                    
                    ;file-open "log.txt"
                    ;file-type "Time: " file-type Year file-type " settlement " file-type current-place file-type " indigenous-gdp-per-cap " file-type indigenous-gdp-per-cap file-type " ag-yield-GDP " file-type ag-yield-GDP
                    ;file-type " fishing-GDP " file-type fishing-GDP file-type " indig-tourism-GDP " file-type indig-tourism-GDP file-type " indig-service-GDP " file-type indig-service-GDP
                    ;file-type " indig-trade-GDP " file-type indig-trade-GDP file-type " indig-ecoserv-GDP " file-type indig-ecoserv-GDP file-type " indigenous_population " file-print indigenous_population
                    ;file-type "Time: " file-type Year file-type " settlement " file-type current-place file-type " worker-gdp-per-cap " file-type worker-gdp-per-cap
                    ;file-type " aquacult-GDP " file-type aquacult-GDP file-type " worker-tourism-GDP " file-type worker-tourism-GDP file-type " worker-service-GDP " file-type worker-service-GDP
                    ;file-type " worker-trade-GDP " file-type worker-trade-GDP file-type " worker-ecoserv-GDP " file-type worker-ecoserv-GDP file-type " worker_population " file-print worker_population
                    ;file-close
                    
                    set local-income (catch-profit + (sum [agricult_profit] of land-patches with [my-settlement = current-place]))  ; locals focus on fishing and farming
                    set indust-income (sum [aquacult-profit] of land-patches with [my-settlement = current-place])  ; incoming migrants focus on aquaculture and share plantations, forestry, mining, services and tourism
                    set local-income (local-income + (1.0 - weight_contribution) * (service_output * service-value + tourism-GDP + (sum [loggging-profit] of land-patches with [my-settlement = current-place]))) ; tourism, services and logging split between them
                    set indust-income (indust-income + weight_contribution * (service_output * service-value + tourism-GDP + (sum [loggging-profit] of land-patches with [my-settlement = current-place])))
                    set indust-income (indust-income + weight_contribution * ((sum [plantation-profit] of land-patches with [my-settlement = current-place]) + (sum [mining-profit] of land-patches with [mining-town = current-place])))  ; locals focus on plantations, aquaculture and mining
                    ]  
   matrix:set sector-prod 6 0 (sum [service_output] of settlements)
   
   end
   
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;; DEVELOPMENT AND MACRO-ECONOMICS
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;------------------------------------------------------------------------------------
   ;; Do urban areas
   
   to do-development
   
   ;print "Do development"
   
   ;; Urban 
   ; Expansion of urban areas
   ask land-patches [ 
                     if (new_city? = true) [
          set is-urban? true 
          set new_city? false
          set num_cities (num_cities + 1)          
          set human-population new_pop
          let local_new_pop new_pop
          let local_prop_indig new_prop_indig
          
          // originally in demogrpahics code - part of doing urban sprawl
                                            ask patch-here [
        let nearby one-of neighbors with [is-urban? = false ]
        if (nearby != nobody) [
                               ask nearby [
                                           set new_city? true
                                           set new_pop estab-pop
                                           set new_prop_indig estab_prop_indig
                                           
                                           matrix:set transfer_pop 0 0 move_tpop1
                                           matrix:set transfer_pop 0 1 move_tpop2
                                           matrix:set transfer_pop 1 0 move_fpop1
                                           matrix:set transfer_pop 1 1 move_fpop2
                                           matrix:set transfer_pop 2 0 move_frpop1
                                           matrix:set transfer_pop 2 1 move_frpop2
                                           matrix:set transfer_pop 3 0 move_ffpop1
                                           matrix:set transfer_pop 3 1 move_ffpop2
                                           matrix:set transfer_pop 4 0 move_lpop1
                                           matrix:set transfer_pop 4 1 move_lpop2
                                           matrix:set transfer_pop 5 0 move_mpop1
                                           matrix:set transfer_pop 5 1 move_mpop2
                                           matrix:set transfer_pop 6 0 move_ppop1
                                           matrix:set transfer_pop 6 1 move_ppop2
                                           matrix:set transfer_pop 7 0 move_kpop1
                                           matrix:set transfer_pop 7 1 move_kpop2
                                           matrix:set transfer_pop 8 0 move_cpop
                                           ]]]

                                            
          ; Create urban sprawl
          sprout-settlements 1 [
                                set color grey 
                                set jobs_avail 0
                                set tot_unemployment 0
                                set jobs_avail_to_fill 0
                                set tot_unemployment_to_fill 0
                                set out-migration 0
                                set in-migration 0           
                                set job-adds matrix:make-constant 8 1 0.0
                                
                                set population local_new_pop
                                set prop_indig local_prop_indig
                                set indigenous_population (prop_indig * population)
                                set worker_population ((1.0 - prop_indig) * population)
                                
                                set current-place self
                                area-of-influence
                                create-populations
                                populate-sprawl             
                                
                                ]
          ] 
                     ]
   ; Initialise for next time step 
   ask land-patches [ set new_city? false ]
   
   ; Decay of urban areas
   ask settlements with [population < min_pop_density][ 
                     set current-place self
                     ask patch-here 
                     [set human-population 0.0
                      set is-vacant? true ]
                     ask patches with [my-settlement = current-place] 
                     [ set my-settlement 0
                      set mapped? false ]
                     
                     ; All leave the ghost town
                     ask community-here [ die ]
                     ask farmers-here [ die ]
                     ask fishers-here [ die ]
                     ask fishfarmers-here [ die ]
                     ask tourops-here [ die ]
                     ask loggers-here [ die ]
                     ask plantworkers-here [ die ]
                     ask miners-here [ die ]
                     ask keepers-here [ die ]    
                     
                     ]
   
   ; Renew mapping  
   ask settlements [ 
                    set current-place self
                    area-of-influence  
                    set settlement-ag-yield (( sum [ag-yield] of my-edge-patches ) * cell_area )   
                    ask my-influence-patches [
            set is-vacant? false
            let dist (sqrt cell_area * distance current-place)
            set pop-gradient (pop-gradient + [population] of current-place / (dist + 1) / pop-grad-denom )
            if (pop-gradient > influence_dist) [set pop-gradient influence_dist]
            ]
                    ]
   
   ask land-patches with [(is-crop? = true) and (my-settlement = 0)] [set is-crop? false ]  ;; So if settlements shrink can allow for forest regeneration - unlikely to occur, need to allow for intention release too
   
   end  
   
   ;;------------------------------------------------------------------------------------
   ; Areas of influnce for urban areas
   to area-of-influence
   let pop-scaled-dist (population / pop-grad-denom)  
   if (pop-scaled-dist > influence_dist) [set pop-scaled-dist influence_dist] 
   if (pop-scaled-dist < 1) [ set pop-scaled-dist sqrt cell_area ]
   set my-influence-patches ( patches with [ sqrt cell_area * distance current-place <= pop-scaled-dist]) 
   ask my-influence-patches 
   [ set my-settlement current-place
    set mapped? true ]
   set pop-scaled-dist (pop-scaled-dist * prop_edge)
   if (pop-scaled-dist < 1) [ set pop-scaled-dist 1 ]
   set my-edge-patches ( land-patches with [ sqrt cell_area * distance current-place <= pop-scaled-dist]) 
   
   ask patches with [distance current-place <= mining-truck-radius ][ 
                                   if (num-mining > 0) [ set mining-town current-place ]    
                                   ]
   
   end  
   
   ;;------------------------------------------------------------------------------------
   ;; Do macroeconomic demand and economics
   ;   0 = forestry
   ;   1 = plantations
   ;   2 = crops
   ;   3 = aquaculture
   ;   4 = tourism
   ;   5 = mining
   ;   6 = other (services/industries in urban areas)
   ;   7 = fisheries
   to do-macro-econ
   
   ;print "Do macroeconomics"
   
   let tot-population ( tot-indigenous-population + tot-worker-population )
   
   ;; do existing employment
   let step1 (count loggers)
   ifelse (step1 = 0) [ matrix:set rel-employed 0 0 0 ]
   [ matrix:set rel-employed 0 0 ((count loggers with [income > 0.0]) / step1) ]
   set step1 (count plantworkers)
   ifelse (step1 = 0) [ matrix:set rel-employed 1 0 0 ]
   [ matrix:set rel-employed 1 0 ((count plantworkers with [income > 0.0]) / step1) ]
   set step1 (count farmers)
   ifelse (step1 = 0) [ matrix:set rel-employed 2 0 0 ]
   [ matrix:set rel-employed 2 0 ((count farmers with [income > 0.0]) / step1) ]
   set step1 (count fishfarmers)
   ifelse (step1 = 0) [ matrix:set rel-employed 3 0 0 ]
   [ matrix:set rel-employed 3 0 ((count fishfarmers with [income > 0.0]) / step1) ]
   set step1 (count tourops)
   ifelse (step1 = 0) [ matrix:set rel-employed 4 0 0 ]
   [ matrix:set rel-employed 4 0 ((count tourops with [income > 0.0]) / step1) ]
   set step1 (count miners)
   ifelse (step1 = 0) [ matrix:set rel-employed 5 0 0 ]
   [ matrix:set rel-employed 5 0 ((count miners with [income > 0.0]) / step1) ]
   set step1 (count community)
   ifelse (step1 = 0) [ matrix:set rel-employed 6 0 0 ]
   [ matrix:set rel-employed 6 0 ((count community with [income > 0.0]) / step1) ]
   set step1 (count fishers)
   ifelse (step1 = 0) [ matrix:set rel-employed 7 0 0 ]
   [ matrix:set rel-employed 7 0 ((count fishers with [income > 0.0]) / step1) ]
   set tot-indigenous-gdp-per-cap (mean [indigenous-gdp-per-cap] of settlements)
   set tot-worker-gdp-per-cap (mean [worker-gdp-per-cap] of settlements)
   
   ;; tourism
   set num_marine_spot (count patches with [beach-cover > 0])
   let gross_temp_change ( temp_step * Year )
   let temp_effect (gross_temp_change * tourism_temp_coefft)
   let denom ( 1.0 + 0.001 * exp(-0.033 * (avg_rainfall - 695.0)))  
   set denom ( denom ^ (1.0 / 0.95 ))
   let rain_effect ( 0.2 / ( 0.2 + (( 1.0 - 0.2 ) / denom )) ) ;; this is based on rainfall in Sabah vs rainfall in Cairns in combo with data from Coghlan & Prideaux (2009) Cairns tourism-weather data
   let storm_effect ( 1.0 ) ;; currently covered in rain_effect, but may want to bring in cyclones here
   let tourism-demand (base_tourism * ((1.0 - beach_beta * exp(-1.0 * beach_alpha * num_marine_spot) ) / (1.0 - exp (-1.0 * beach_alpha * num_marine_spot_orig))) * (1.0 + temp_effect + rain_effect + storm_effect))  
   
   ;; do overall/regional economics
   ;; for tourism, fisheries, forestry, farming, mining, other-indust where
   set tot_nf matrix:get tot_suitability 3 0
   set tot_nf_orig matrix:get tot_suitability 3 1
   if (tot_nf > max-tot-suit) [ set tot_nf 0.0 ]
   
   let num_sectors 7
   let counter1 0
   while [ counter1 < num_sectors ][
  let counter2 0
  let tot-demand 0.0
  while [ counter2 < num_sectors ][
                                   let demand-coefft matrix:get econ-coeffts counter1 counter2
                                   let sector-output matrix:get sector-prod counter2 0
                                   set tot-demand (tot-demand + demand-coefft * sector-output )
                                   set counter2 (counter2 + 1) 
                                   ]    
  let wealth-influences matrix:get wealth-coeffts counter1 0
  let domestic_k matrix:get domestic-coeffts counter1 0
  let domestic-demand 0.0
  ifelse (gdp_demand = false)
  [ set domestic-demand (domestic_k * exp(wealth-influences * ( tot-rel-employment - tot-rel-employment-orig )) * tot-population) ]
  [ let indig-consump-coefft matrix:get indig-consumption-coefft counter1 0
   let worker-consump-coefft matrix:get worker-consumption-coefft counter1 0
   let indig-domestic-demand ( domestic_k * exp( indig-consump-coefft * (tot-indigenous-gdp-per-cap - tot-indigenous-gdp-per-cap-orig)) * tot-indigenous-population )
   let worker-domestic-demand ( domestic_k * exp( worker-consump-coefft * (tot-worker-gdp-per-cap - tot-worker-gdp-per-cap-orig)) * tot-worker-population )
   set domestic-demand (indig-domestic-demand + worker-domestic-demand)
   ]
  
  let outside-demand matrix:get external-demand counter1 0
  set tot-demand (tot-demand + domestic-demand + outside-demand)   
  if (counter1 = 4) [ set tot-demand tourism-demand]
  let tot-demand-old matrix:get tot-sector-demand counter1 0
  let demand-change (tot-demand - tot-demand-old)
  let rel_demand_change demand-change / tot-demand-old
  if (rel_demand_change > max-econ-growth-rate) 
  [ set tot-demand ((1.0 + max-econ-growth-rate) * tot-demand-old)  ; constrain growth to plausible levels
   set demand-change (tot-demand - tot-demand-old) ]               ; recalculate resulting new demand
  matrix:set tot-sector-demand counter1 0 tot-demand    
  let import_k matrix:get import-coeffts counter1 0
  let sector_imports matrix:get tot-imports counter1 0
  let new_imports (import_k * demand-change)
  let tot_sector_imports (sector_imports + new_imports)
  
  let job_k matrix:get employment-coeffts counter1 0
  let tot_jobs matrix:get num-jobs counter1 0
  let new_jobs (demand-change * job_k)
  let final_jobs (tot_jobs + new_jobs)
  if (final_jobs < 0.0) [ set final_jobs 0.0 ]
  
  matrix:set tot-sector-demand counter1 0 tot-demand
  matrix:set tot-imports counter1 0 tot_sector_imports
  matrix:set avail-jobs counter1 0 new_jobs
  matrix:set num-jobs counter1 0 final_jobs
  
  ;; land-use densities
  let this_sectorid matrix:get sectorid counter1 0
  let tot_suit_orig matrix:get tot_suitability this_sectorid 1
  let land_density_sensitivity matrix:get sector_land_density_sensitivity counter1 0
  let land_qual_sensitivity matrix:get sector_land_qual_sensitivity counter1 0
  let use-density matrix:get sector-use-density counter1 0
  let cells_required_orig matrix:get cells_required counter1 0
  let this_cells_required cells_required_orig
  if (use-density > 0) [ set this_cells_required ( final_jobs / use-density )]
  let this-tot-suit matrix:get tot_suitability this_sectorid 0
  if ( tot_suit_orig > max-tot-suit) [set tot_suit_orig max-tot-suit ] 
  if ( this-tot-suit > max-tot-suit) [set this-tot-suit max-tot-suit ]
  let step3 (tot_nf * tot_suit_orig)
  if ( step3 = 0.0 ) [ set step3 1.0 ]
  let step4 ( this_cells_required * tot_suit_orig )
  if ( step4 = 0.0 ) [ set step4 1.0 ]
  
  set step1 (( (this-tot-suit * tot_nf_orig) / step3) ^ land_density_sensitivity)  ;; TO DO FIX - bound this explicitly so can't get ridiculous numbers - then can remove kludge catch based on max-density-inc-rate
  let step2 (( (this-tot-suit * cells_required_orig) / step4) ^ land_qual_sensitivity)  ;; TO DO FIX - bound this so can't get ridiculous numbers - then can remove kludge catch based on max-density-inc-rate
  if ((step1 * step2) > (1.0 + max-density-inc-rate)) 
  [ set step1 1.0 
   set step2 (1.0 + max-density-inc-rate) ]
  set use-density 1.0
  if (this_cells_required > 0.0) [ set use-density ( final_jobs / this_cells_required ) * step1 * step2 ]
  
  matrix:set sector-use-density counter1 0 use-density
  matrix:set cells_required counter1 1 this_cells_required
  
  set counter1 (counter1 + 1) 
  ]
   set urban_cells_required ( tot-population / urban-use-density)
   
   end
   
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;; CALCULATE INDICATORS FOR OUTPUT
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   
   ;;------------------------------------------------------------------------------------
   ;; Get Blue carbon indices
   to get-C
   ;print "Calculate C"
   
   let max_mangrove_level (cell_area * mass_per_area_wood * 10000000000) ; converting from cm-2 to km-2
   let mass_tree 0.0
   
   ask patches [
                if ( forest_state = 2 ) [ set mass_tree (mass_per_area_wood * rel_small_tree_size) ]
                if ( forest_state = 3 ) [ set mass_tree mass_per_area_wood ]
                
                ;; biomass C-pool - mobile living biomass too volatile so don't count toward the Blue-C pool (except for corals, seagrass, mangroves, forest etc)
                set bluebiom-C (mangrove-above-biom / prop_C)
                set bluebiom-C (bluebiom-C / 1000)  ; so in t/km2
                set forest-C ((( forest_cover * mass_tree * rel_trunk_density) / prop_C) / 1000)  ; so in t/km2
                set plantation-C (( plantation-cover * mass_per_area_wood * rel_trunk_density) / prop_C)
                let cover-biomass ((( bluebiom-C + forest-C ) * prop_C) / 1000)  ; so in t/km2
                
                ;; piggy back on some other ecoloigically related indicators
                set coastal-protection-rating ((mangrove-above-biom / max_mangrove_level))  
                let forest-step 0.0
                if ((forest_state = 2) or (forest_state = 3)) [ set forest-step ( forest_cover * mass_tree * rel_trunk_density ) ]
                let plantation-step 0.0
                if (forest_state = 4) [ set plantation-step (harvest_per_area_wood * forest_cover * rel_trunk_density ) ]
                let fish-step ( fish-biomass * sel_fish )
                set harvestable-resources (forest-step + plantation-step + fish-step )
                set blueC-value ( bluebiom-C * C-value)
                set harvestable-forest forest-step
                
                set ecosystem-state (cover-biomass + fish-biomass )  ;; as these are the groups important to tourists
                
                ]
   set total_C (sum [soil-C] of patches)
   set total_C ( total_C + sum [bluebiom-C] of patches) 
   set total_C ( total_C + sum [forest-C] of patches) 
   set total_C ( total_C + sum [plantation-C] of patches) 
   
   end
   
   ;;------------------------------------------------------------------------------------
   ;; Reporting routines
   to calc-new-indicators
   
   ;print "Calculate new indicators"
   
   ;; find relative totoal emplyment
   let sum_emplyment 0.0
   let counter 0
   while [counter < 8][
                       let employ_increment matrix:get rel-employed counter 0
                       set sum_emplyment (sum_emplyment + employ_increment)
                       set counter (counter + 1)
                       ]
   set sum_emplyment (sum_emplyment / 8.0)  ;; normalise
   set tot-rel-employment sum_emplyment
   
   set tot_biodiversity (mean [biodiversity] of patches) ;; TO DO in FUTURE - use relationship building off patch diversity to give overall diversity (beta or gamma or something)
   set tot_mangrove (mean [mangrove-cover] of patches)
   
   set tot_coastal-protection (mean [coastal-protection-rating] of water-patches)
   set tot_coastal-protection (tot_coastal-protection + mean [coastal-protection-rating] of coast-patches)
   
   set tot_harvest (sum [catch-prod] of settlements)
   set tot_harvest (tot_harvest + (sum [logging-prod] of land-patches))
   set tot_harvestable (sum [harvestable-resources] of patches)
   set tot_local-income (sum [local-income] of settlements)
   set tot_indust-income (sum [indust-income] of settlements)
   
   set tot-C-bluebiom (sum [bluebiom-C] of patches)
   set tot-C-forest (sum [forest-C] of patches)
   set tot-C-plantation (sum [plantation-C] of patches)
   set tot-C-soil (sum [soil-C] of patches)
   
   set tot_blueC-value (tot-C-bluebiom * C-value)
   set tot_forestC-value (tot-C-forest * C-value)
   set tot_plantationC-value (tot-C-plantation * C-value)
   set tot_C-value ( total_C * C-value)
   
   end
   
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;; OUTPUT VISUALISATION ROUTINES
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
   
   ;------------------------------------------------------------------------------------------------
   ;; Handle output file
   to set-up-output-file
   
   ;; Create output file
   ; First delete it if it already exists
   if (file-exists? output-filename)
   [ carefully [
                file-close
                file-delete output-filename ]
    [print error-message] ]
   file-open output-filename    ;; create the file
   
   ;; put in headers
   ; time
   file-type "time " 
   ; C related
   file-type "total_C " file-type "total-C-soil " file-type "tot-C-plantation " file-type "tot-C-forest " file-type "tot-C-bluebiom "
   ; Production related
   file-type "Logging " file-type "Plantations " file-type "Crops " file-type "Aquaculture " file-type "Fisheries " file-type "Tourism " file-type "Mining " file-type "Services "
   ; Ecological
   file-type "Fish " file-type "Mangroves " file-type "Biodiversity "
   ; Social and economic
   file-type "Employment " file-type "Indigenous_Pop " file-type "Worker_Pop " file-type "Indigenous_GDP " file-type "Worker_GDP "
   file-type "Num_TourOps " file-type "Num_Fishers " file-type "Num_Farmers " file-type "Num_FishFarmers " file-type "Num_Miners " 
   file-type "Num_Loggers " file-type "Num_Plantation_Workers " file-type "Num_Grocers " file-type "Community " file-type "Unemployed "
   file-type "Tot_Tourism " file-type "Tot_Fisheries " file-type "Tot_Crops " file-type "Tot_Pens " file-type "Tot_Mines " 
   file-type "Tot_Loggers " file-type "Tot_Plantations " file-type "Tot_services "
   ; Other indicators
   file-type "Tot-in-mig "
   file-type "Tot-out-mig "
   file-type "Avg_Aquacult_Cover "
   file-type "Avg_CPUE "
   file-type "Tot_Val_Catch "
   file-type "NonRenewables "
   file-type "ForegoneLogging "
   file-type "ForegoneFishing "
   ; Profit related
   file-type "ProfitLogging " file-type "ProfitPlantations " file-type "ProfitCrops " file-type "ProfitAquaculture " 
   file-type "ProfitFisheries " file-type "ProfitTourism " file-type "ProfitMining " file-type "ProfitServices "
   file-print "BlueEconC " 
   file-close
   
   end
   
   to set-up-log-file
   ;; Initialise log file
   if (file-exists? "log.txt")
   [ carefully [
                file-close
                file-delete output-filename ]
    [print error-message] ]
   file-open "log.txt"
   file-type "Log file for CORSA run " file-print date-and-time
   file-close
   
   end
   
   ;------------------------------------------------
   ;; Update output file - per cell write out ice state, biomass per group, catch and effort
   to write-output
   
   ; Write the value of corridor-width
   file-open output-filename
   
   ; Put in latest values
   file-type Year file-type " "
   ; C related
   file-type (total_C / (10 ^ 6)) file-type " " file-type (tot-C-soil / (10 ^ 6)) file-type " " file-type (tot-C-plantation  / (10 ^ 6)) file-type " " file-type (tot-C-forest  / (10 ^ 6))  file-type " " file-type (tot-C-bluebiom  / (10 ^ 6))
   ; Sector production
   file-type " " file-type matrix:get sector-prod 0 0 file-type " " file-type matrix:get sector-prod 1 0 file-type " " file-type matrix:get sector-prod 2 0 file-type " " file-type matrix:get sector-prod 3 0
   file-type " " file-type matrix:get sector-prod 7 0 file-type " " file-type matrix:get sector-prod 4 0 file-type " " file-type matrix:get sector-prod 5 0 file-type " " file-type matrix:get sector-prod 6 0
   ; Biomasses
   file-type " " file-type (sum [fish-biomass] of water-patches) / 1000000 file-type " " file-type tot_mangrove file-type " " file-type tot_biodiversity
   ; Social and economic
   file-type " " file-type (tot-rel-employment * ( tot-indigenous-population + tot-worker-population))
   file-type " " file-type tot-indigenous-population file-type " " file-type tot-worker-population 
   file-type " " file-type tot-indigenous-gdp-per-cap file-type " " file-type tot-worker-gdp-per-cap
   ; Population and labour force breakdown
   file-type " " file-type (sum [members] of tourops with [income > 0.0])
   file-type " " file-type (sum [members] of fishers with [income > 0.0])
   file-type " " file-type (sum [members] of farmers with [income > 0.0])
   file-type " " file-type (sum [members] of fishfarmers with [income > 0.0])
   file-type " " file-type (sum [members] of miners with [income > 0.0])
   file-type " " file-type (sum [members] of loggers with [income > 0.0]) 
   file-type " " file-type (sum [members] of plantworkers with [income > 0.0])
   file-type " " file-type (sum [members] of keepers with [income > 0.0]) 
   file-type " " file-type (sum [members] of community)
   file-type " " file-type (sum [members] of turtles with [income = 0.0]) 
   file-type " " file-type (sum [num-tourism] of patches)
   file-type " " file-type (sum [num-fisheries] of patches)
   file-type " " file-type (count patches with [forest_state = 1])
   file-type " " file-type (sum [num-pens] of patches)
   file-type " " file-type (sum [num-mining] of patches)
   file-type " " file-type (sum [num-forestry] of patches)
   file-type " " file-type (count patches with [forest_state = 4])
   file-type " " file-type (sum [num-other] of patches)  
   ; Other indicators
   file-type " " file-type (sum [in-migration] of settlements)
   file-type " " file-type (sum [out-migration] of settlements)
   file-type " " file-type (mean [aquacult-cover] of patches with [aquacult-cover > 0])
   file-type " " file-type (mean [cpue] of settlements with [fishing_village? = true])
   file-type " " file-type (sum [fishcatch] of water-patches)
   file-type " " file-type (sum [nonrenewable_resources] of patches)
   file-type " " file-type (sum [foregone-logging] of land-patches)
   file-type " " file-type (sum [foregone_effort] of water-patches)
   ; Profit related
   file-type " " file-type (sum [loggging-profit] of land-patches)
   file-type " " file-type (sum [plantation-profit] of land-patches)
   file-type " " file-type (sum [agricult_profit] of land-patches)
   file-type " " file-type (sum [aquacult-profit] of patches)
   file-type " " file-type (sum [catch-profit] of settlements) 
   file-type " " file-type ((sum [tourism-visits] of settlements) * visit-value)
   file-type " " file-type (sum [mining-profit] of patches)
   file-type " " file-type ((sum [service_output] of settlements) * service-value)
   file-type " " file-print tot_blueC-value
   
   ; CLose the file
   file-close
   end