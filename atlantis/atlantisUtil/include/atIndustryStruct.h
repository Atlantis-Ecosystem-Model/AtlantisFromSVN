/**
 * \defgroup atUtil atUtil
 *
 * The utility module of Atlantis
 *
 */

/*
 * atIndustryStruct.h
 *
 *
 * The structure that holds the info about the land based industries
 *
 *
 *  Created on: 27/04/2015
 *      Author: Beth
 */

#ifndef ATINDUSTRYSTRUCT_H_
#define ATINDUSTRYSTRUCT_H_


/**
 *	The structure that is used to store city information in the model.
 */
typedef struct {
    
    double employed;
    double unemployed;
    double income;
    
}JobStruct;

/**
 *	The structure that is used to store city information in the model.
 */
typedef struct {
	char name[200];						/**< The verbose name */
	int box_id;
    
    int mining_town;
    
    double **transfer_pop;
    double *pop_prop;
    double *pop_segments;
    double *tot_GDP;
    double *trade_GDP;
    double *service_GDP;
    double *ecoserv_GDP;
    double *blue_GDP;
    double *gdp_per_cap;

    int *job_adds;

    int fishing_village;
    
    double employed;
    double unemployed;
    double tot_employed;
    double tot_unemployment_to_fill;
    double population;
    double tot_jobs_avail;
    double tot_out_migration;
    double tot_income;
    double indust_income;
    double drifters;
    double tot_gdp_per_cap;
    
    JobStruct *job;
    
}SettlementStruct;
SettlementStruct *Settlements;


/**
 *	The structure that is used to store information about land use suitabilities
 *	in the model.
 */
typedef struct {
    char useCode[20];					/**< The code used to identify this fishery in the input files */
	char name[200];						/**< The verbose name */
	int index;
    
    int num_slopes;
    int num_rain_class;
    int num_elev_levels;
    int elev_bands;
    int suit_curve_type;
    
    // Suitability matrices
    double **suitability_atlas;
    double **suitability_actual;
    double **suitability_tenure;
    double **suitability_cap;
    double **suitability_biozone;
    double **suitability_rainfall;
    double **suitability_slope;
    double **suitability_elev;
    double **suitability_factor;
    double **tot_suitability;
    double **suitability_curve;
    double **suitability;
    
    double **suit_factor;
    double **suit_atlas;
    double **suit_actual;
    double **suit_tenure;
    double **suit_cap;
    double **suit_biozone;
    double *suit_slope;
    double *suit_elev;
    double *suit_combo;
    
    double *slope_thresh;
    double *slope_index;
    double *rain_thresh;
    double *rain_index;
    double *suit_weights;
    double *current_use;
    double *suitability_demand;
    double *num_suitable_boxes;
    double *land_density_sensitivity;
    double *land_qual_sensitivity;
    double *sector_use_density;
    double **cells_required;
    
    double suit_curve_a;
    double suit_curve_b;
    double suit_curve_c;
    double suit_curve_d;
    double neighbour_radius;
    double max_suitability;
    double prop_comply;
    double wetland_thresh_depth;
    
} SuitabilityStruct;
SuitabilityStruct *SuitabilityArray;

/**
 *	The structure that is used to store shipping data
 */
typedef struct {
    
    double ***TransitMatrix;
    double ***DestMatrix;
    double **changes;
    double **changeStart;
    double **changePeriod;
    double *vessel_size;
    double *avoid_animal_scalar;
    double *light_pollute;
    double *vessel_noise;
    double **damage_rate;
    double *mixing_rate;
    
    int *changing_prms;
    int *new_ship_num;
    int *numchange;
    int **change_done;

    int num_vessel_size;
    
    double collision_scalar;
    double avoid_scalar;
    
} ShippingStruct;
ShippingStruct *ShippingArray;


/**
 *	The structure that is used to store information about terrestrial landuse
 *	in the model.
 */
typedef struct {
    char useCode[20];					/**< The code used to identify this fishery in the input files */
    char name[200];						/**< The verbose name */
    int index;

    int *IndustryIds;
    int *demand_key;
    
    double *external_demand;
    
    double base_tourism;
    double beach_alpha;
    double beach_beta;
    double edge_prod;
    double rel_trunk_density;
    double prop_selective;
    double ag_suit_npp;
    double ag_suit_slope;
    double ag_suit_flow;
    double ag_suit_soils;
    double max_ag_suit;
    double npp_temp_const;
    double npp_tempA;
    double npp_tempB;
    double npp_thresh;
    double disturb_rate_pop;
    double growrate_farmedfish;
    double forest_growth_rate;
    double forest_mort_rate;
    double ecoservice_deg_factor;
    double water_value_param;
    double max_ecoservice_value;
    double min_ecoservice_value;
    double prop_land_harvested;
    double processing_loss;
    double origin_shift;
    double slope_yield;
    double C_value;
    double prop_C;
    double used_blue_econ_thresh;
    double used_blue_econ_opt;
    double max_prod_per_area;
    double min_prod_per_area;
    double age_fully_mature;
    double age_harvest;
    double shipload_thresh_inc;
    double tot_mangrove_cover;
    double avg_mangrove_cover;
    double avg_coastal_protection;
    double tot_C_bluebiom;
    double tot_C_forest;
    double tot_C_soil;
    double tot_C;
    double tot_blueC_value;
    double tot_forestC_value;
    double tot_C_value;
    double foregone_effort;
    double foregone_logging;
    double foregone_indust;
    double urban_cells_required;
    double mining_truck_radius;
    double tot_temp_inc;
    double Rain_coefftA;
    double Rain_coefftB;
    double Rain_coefftC;
    double avg_rain_per_storm;
    double avg_rainfall;
    double disturb_rate_climate;
    double food_cost;
    double C_price;
    double interest_rate;
    double blue_econ_thresh;
    double blue_econ_opt;
    double Tour_temp_Const;
    double Tour_temp_Coefft;
    double Tour_temp_Exp;
    double Tour_rain_thresh;
    double Tour_rain_pow;
    double Tour_rain_effectA;
    double Tour_rain_effectB;
    double Tour_rain_effectC;
    double npp_rain_const;
    double npp_rain_coefft;
    double npp_multiplier;
    double min_forest_cover;
    double state3_num_neigh_thresh;
    double soil_deg_rate;
    double soil_regen_rate;
    double min_use_impact;
    double ecoserv_value;
    double max_yield;
    double cruise_distance;
    double prop_harvest;
    double processing_efficiency;
    double harvest_per_area_wood;
    double farmedfish_mort;
    double age_harvest_pen;
    double prop_guts;
    double harvest_buffer;
    double fish_growth_rate;
    double carrying_capacity;
    double fish_production_mu;
    double logo_min_cpue;
    double logo_max_cpue;
    double prop_effort_shift;
    double effort_per_fisher;
    double fuel_effect;
    double tour_distance;
    double dwindling_mineral_level;
    double well_head_price;
    double thresh_undiscovered;
    double avg_biodiversity;
    double max_density_inc_rate;
    double harvestable;
    double tot_harvest;

    int tot_ship_moves;
    int forest_state_change;
    int forest_state_change2;
    int forest_state_change3;
    int num_marine_spot_orig;
    int num_water;
    int perturb_id;
    int foodcost_id;
    int Cprice_id;
    int interest_rate_id;
    int num_spot_saved;
    int blue_econ_on;
    int stochastic_harvest;
    int selective_logging;
    int non_lethal_harvest;
    int logo_aquaculture;
    int logo_fishery_id;
    int logo_use_quota;
    int memory_period;
    int gdp_demand;
    
}LandUseStruct;
LandUseStruct TerrestrialPrms;

/**
 *	The structure that is used to store operator info in the model.
 */
typedef struct {
    char **group_name;
    
    double *gdp_per_cap;
    double *gdp_per_cap_orig;
    double *max_death_rate;
    double *min_death_rate;
    double *tot_population;
    double *estab_pop;
    double *in_migration;
    double *birthrate;
    double *max_unemployed_mig_rate;
    double *C_payout;
    double *employed;
    double *unemployed;
    double *rel_employed;
    double **PopToMove;
    
    double max_pop_density;
    double min_pop_density;
    double pop_grad_denom;
    double influence_dist;
    double prop_edge;
    double exp_pop;
    double min_mig_rate;
    double max_mig_rate;
    double starve_scalar;
    double econ_multiplier;
    double max_unemployment;
    double prop_urban;
    double overall_tot_population;
    double tot_population_orig;
    double avg_family_size;
    double prop_family_travelling;
    double tot_unemployment;
    double tot_employment;
    double local_income;
    double indust_income;
    double avg_rel_employed;
    double tot_prop_urban_inc;
    double prop_maturing;
    double urban_thresh;
    double urban_use_density;

    int flag_stochastic;
    int indigenous_id;
    int rural_ethnic_id;
    int fisher_ethnic_id;
    int fishfarm_ethnic_grp;
    int flag_ethnic_migration;
    int community_id;
    int max_iterations;
    int mig_ethnic_grp;
    
}HumanPopStruct;
HumanPopStruct HumanPopPrms;


/**
 *	The structure that is used to store operator info in the model.
 */
typedef struct {
    double *external_demand;
    double *rel_employed;
    
    int crew;
    
}OperatorStruct;

/**
 * The structure that is used to store the industry related information in the model
 */
typedef struct {
    char name[200];						/**< The verbose name */

    OperatorStruct **operations;

    int *num_operators;

    double sector_prod;
    double sector_profit;
    double sector_demand;
    double proved_reserves;
    double tot_rel_employment_orig;
    double tot_rel_employment;
    double tot_employed;
    double tot_unemployed;
    double avg_income;
    double std_crew;
    double max_op_employees;
    double effort_per_operator;
    double infrastruct_damage_rate;
    double op_damage_rate;
    double tourism_effort;
    double activity_damage_rate;
    double trades_weighting;
    double prop_indust_2_services;
    double service_cap_ratio;
    double indust_grp_weighting;
    
    int tot_num_operators;
    int K_num_hitclass;
    
    double *params;
    double *orig_params;
    double *prop_bed_per_region;
    double *reserve_demand_ratio;
    double *production_ratio;
    double *transport_emissions;
    double *hitclass_thresh;
    double *demand_coeff;
    double *consump_coefft;
    double *demand_coefft;

}IndustryStruct;
IndustryStruct *IndustryArray;

/**
 * The structure that is used to store the oil industry related information in the model
 */
typedef struct {
    
    double reserve;
    
}OilStruct;
OilStruct *OilCo;

#endif /* ATINDUSTRYSTRUCT_H_ */
