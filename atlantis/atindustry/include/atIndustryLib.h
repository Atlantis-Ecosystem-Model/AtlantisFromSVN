/**
 * \defgroup atIndustry atIndustry
 * \brief The land based industries library of the Atlantis ecosystem model.
 *
 * Revisions:
 *
 *
 *
 */
#ifndef ATINDUSTRYLIB_H_
#define ATINDUSTRYLIB_H_

/* Land use type indices */

#define land_water_id 0     // not possible on land patches
#define land_beach_id 1         // only coastal
#define land_wetland_id 2       // only coastal
#define land_forest_id 3        // natural forests, state 1 = grassland
#define land_plantation_id 4    // forest (state 4)
#define land_crop_id 5          // forest state 1
#define land_aquaculture_id 6   // assumed to only occur in marine or coastal locations
#define land_urban_id 7
#define land_tourism_id 8
#define land_mining_id 9
#define land_oil_id 10
#define land_energy_id 11
#define land_port_id 12
#define land_heavyindustry_id 13
#define land_services_id 14
#define land_other_id 15
#define land_fish_id 16

#define tot_num_land_uses 17

/* Industry types */

#define job_tourism_id 0
#define job_fisheries_id 1
#define job_agricult_id 2
#define job_aquacult_id 3
#define job_forestry_id 4
#define job_plantation_id 5
#define job_mining_id 6
#define job_oil_id 7
#define job_energy_id 8
#define job_heavyindustry_id 9
#define job_shipping_id 10
#define job_services_id 11
#define job_govt_id 12

#define job_gen_commmunity 13   // extra slot on top of actual occupations so = K_max_num_occupations if all occupations on

/* Tourism types */
#define no_tourist_id 0
#define eco_tourist_id 1
#define van_tourist_id 2
#define mass_tourist_id 3

/* Vegetation state */
#define no_vege_id 0
#define crop_state_id 1
#define shrub_state_id 2
#define tree_state_id 3
#define plantation_state_id 4

/* Suitability related indices */
#define atlas_grass_id 0
#define atlas_shrub_id 1
#define atlas_tree_id 2
#define atlas_crop_id 3
#define atlas_urban_id 4

#define forest_biosuit_id 0
#define wetland_biosuit_id 1
#define urban_biosuit_id 2

#define wgt_atlas_id 0
#define wgt_actual_id 1
#define wgt_tenure_id 2
#define wgt_cap_id 3
#define wgt_zone_id 4
#define wgt_rain_id 5
#define wgt_slope_id 6
#define wgt_elev_id 7

#define wgt_linear_id 0
#define wgt_logistic_id 1
#define wgt_exponential_id 2
#define wgt_lognormal_id 3

#endif /*ATINDUSTRYLIB_H_*/
