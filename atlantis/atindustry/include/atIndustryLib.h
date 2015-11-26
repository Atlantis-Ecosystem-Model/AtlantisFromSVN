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

/* Employment indices */
#define employed_id 0
#define jobless_id 1
#define num_ops_id 2
#define num_employment_trackid 3

/* Other (change related ids */
#define transport_id 4  // Must be higher than liquidwaste_rate_id
#define channel_id 5

/* Parameter IDs */
typedef enum {
    vesselsize_id,          // These must be first as indices reused in change array for painting scenarios
    emission_rate_id,       // These must be first as indices reused in change array
    solidwaste_rate_id,     // These must be first as indices reused in change array
    liquidwaste_rate_id,    // These must be first as indices reused in change array
    old_demand_id,
    demand_id,
    temp_coefft_id,
    infrastructure_invest_id,
    infrastruct_invest_orig_id,
    op_per_area_id,
    resource_price_id,
    infrastruct_cost_id,
    extraction_rate_id,
    cost_id,
    op_per_worker_id,
    degrade_rate_id,
    site_area_id,
    op_capacity_id,
    constA_id,
    constB_id,
    stocking_rate_id,
    prop_waste_id,
    max_op_per_box_id,
    visits_per_op_eco_id,
    crowding_factor_eco_id,
    emissions_eco_id,
    landfill_eco_id,
    sewage_eco_id,
    visits_per_op_van_id,
    crowding_factor_van_id,
    emissions_van_id,
    landfill_van_id,
    sewage_van_id,
    emissions_mass_id,
    visits_per_op_mass_id,
    crowding_factor_mass_id,
    landfill_mass_id,
    sewage_mass_id,
    depreciation_rate_id,
    env_coefft_id,
    infrastruct_coefft_id,
    env_expectation_id,
    infrastruct_expectation_id,
    CV_id,
    competition_coefft_id,
    state_change_id,
    reserve_coefft_id,
    reserve_explore_coefft_id,
    price_coefft_id,
    short_run_coefft_id,
    var_id,
    operational_coefft_id,
    adjust_speed_id,
    base_op_cost_id,
    prod_coefft_id,
    explore_cost_id,
    damage_cost_id,
    crew_per_prod_id,
    avg_annual_salary_id,
    prop_localhousing_id,
    reserve_prod_coefft_id,
    export_ts_id,
    init_demand_id,
    market_coefft_id,
    consume_coefft_id,
    prop_national_demand_id,
    demand_growth_rate_id,
    tech_effeciency_rate_id,
    bias_id,
    flag_tradeable_id,
    prop_capacity_util_id,
    avg_life_capital_id,
    noise_rate_id,
    domestic_k_id,
    wealth_coeffts_id,
    domestic_coeffts_id,
    max_econ_growrate_id,
    import_coefft_id,
    sector_import_id,
    tot_imports_id,
    employ_coefft_id,
    tot_num_jobs_id,
    tot_employed_id,
    tot_jobs_avail_id,
    landuse_id,
    max_tot_suit_id,
    use_density_id,
    tot_industry_prms
} INDUSTRY_PRMS;

/** Globals **/


/** Prototypes **/
void Industry_Processes(MSEBoxModel *bm, FILE *llogfp);

#endif /*ATINDUSTRYLIB_H_*/
