/**
 * \defgroup atIndustryLib atIndustryLib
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
typedef enum {
    land_water_id = 0,
    land_beach_id,
    land_wetland_id,
    land_forest_id,
    land_plantation_id,
    land_crop_id,
    land_aquaculture_id,
    land_urban_id,
    land_tourism_id,
    land_mining_id,
    land_oil_id,
    land_energy_id,
    land_port_id,
    land_heavyindustry_id,
    land_services_id,
    land_other_id,
    land_fish_id,
    tot_num_land_uses
} LANDUSE_TYPES;

/* Industry types */
typedef enum {
    job_tourism_id = 0,
    job_fisheries_id,
    job_agricult_id,
    job_aquacult_id,
    job_forestry_id,
    job_plantation_id,
    job_mining_id,
    job_oil_id,
    job_energy_id,
    job_heavyindustry_id,
    job_shipping_id,
    job_services_id,
    job_govt_id,
    job_gen_commmunity_id,   // extra slot on top of actual occupations so = K_max_num_occupations if all occupations on
    tot_num_job_types
} JOB_TYPES;
    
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
#define tot_atlas_id 5

#define forest_biosuit_id 0
#define wetland_biosuit_id 1
#define urban_biosuit_id 2
#define tot_biosuit_id 3

#define wgt_atlas_id 0
#define wgt_actual_id 1
#define wgt_tenure_id 2
#define wgt_cap_id 3
#define wgt_zone_id 4
#define wgt_rain_id 5
#define wgt_slope_id 6
#define wgt_elev_id 7
#define wgt_tot_suit_id 8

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
#define transport_id 5  // Must be higher than noise_rate_id
#define channel_id 6
#define num_ship_change_id 7

/* Spill model types */
#define no_spills 0
#define linear_spill_scalar 1
#define power_spill_scalar 2

/** Prototypes **/
/* Initialisation routines */
void Close_Industry_Output_Files(MSEBoxModel *bm);
void Open_Industry_Output_Files(MSEBoxModel *bm);
void Set_Industry_Index_Names(MSEBoxModel *bm);

void Read_Shipping_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, int *rid, void(*err)(char *format, ...));

int Read_Industry_Parameters(MSEBoxModel *bm, char *filename);
void Setup_Ship_IDs(MSEBoxModel *bm, TimeSeries *ts);
void Setup_Channel_info(MSEBoxModel *bm);
void Industry_Free(MSEBoxModel *bm);

void Do_Simple_Shipping(MSEBoxModel *bm, double ***newwc, double ***newsed);
void Do_Simple_Dredging(MSEBoxModel *bm, double ***newwc, double ***newsed);

void Do_Land_Reclaimation(MSEBoxModel *bm, double ***newwc, double ***newsed);

void area_of_influence(MSEBoxModel *bm, int this_city, FILE *llogfp);
void calc_new_indicators(MSEBoxModel *bm, FILE *llogfp);

void get_access(MSEBoxModel *bm, int b, FILE *llogfp, double *road_accessibility, double *dist_to_sea, int *ramp_id );
void get_access_land(MSEBoxModel *bm, int b, FILE *llogfp, double *dist_to_land );
void get_C(MSEBoxModel *bm, int b, FILE *llogfp);
int get_slope_index (MSEBoxModel *bm, double  slope);

void Find_Coastal_Boxes(MSEBoxModel *bm, int b);

void SetTransitionMatrix(MSEBoxModel *bm);

#endif /*ATINDUSTRYLIB_H_*/
