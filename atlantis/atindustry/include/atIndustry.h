/**
 * \defgroup atIndustry atIndustry
 * \brief The land based industries library of the Atlantis ecosystem model.
 *
 * Revisions:
 *
 *
 *
 */
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atHarvestLib.h>
#include <atEcologyLib.h>
#include <atIndustryLib.h>
#include <atUtilLib.h>

/** GLobals **/
double extended_family;
double *local_adds;
int *local_addindex;

/** Prototypes **/

/* Model routines */
int Get_animal_collision_size(MSEBoxModel *bm, int sp, int cohort, int b, FILE *llogfp);
int Collision_Risk(MSEBoxModel *bm, int b, double shipping_area, FILE *llogfp);
int get_elev_index(MSEBoxModel *bm, int b, FILE *llogfp);
int get_rain_index(MSEBoxModel *bm, int b, FILE *llogfp);
int get_slope_index (MSEBoxModel *bm, double  slope);

double get_harvestable(MSEBoxModel *bm, int b, FILE *llogfp);
double Shipping_Scalar(MSEBoxModel *bm, int change_id, int size_based_case, int sz, FILE *llogfp);
double random_variance(int rnd_type, double m, double bias, double cv);

void allocate_jobs( MSEBoxModel *bm, int this_city, FILE *llogfp, double new_in_town );
void area_of_influence(MSEBoxModel *bm, int this_city, FILE *llogfp);
void calc_new_indicators(MSEBoxModel *bm, FILE *llogfp);
void check_residency(MSEBoxModel *bm, int indust_id, double live_local);
void Close_Landuse_Output_Files(MSEBoxModel *bm);
void do_climate_economic_forcing(MSEBoxModel *bm, FILE *llogfp);
void do_demography(MSEBoxModel *bm, FILE *llogfp);
void do_employment(MSEBoxModel *bm, FILE *llogfp);
void do_energy(MSEBoxModel *bm, int b, FILE *llogfp);
void do_farming(MSEBoxModel *bm, int b, FILE *llogfp);
void do_gdp(MSEBoxModel *bm, FILE *llogfp);
void do_forestry(MSEBoxModel *bm, int b, FILE *llogfp);
void do_heavy_industry(MSEBoxModel *bm, int b, FILE *llogfp);
void do_logo_aquaculture(MSEBoxModel *bm, int b, FILE *llogfp);
void do_logo_fishing(MSEBoxModel *bm, int b, FILE *llogfp);
void do_macro_econ(MSEBoxModel *bm, FILE *llogfp) ;
void do_mining(MSEBoxModel *bm, int b, FILE *llogfp);
void do_oil_prod(MSEBoxModel *bm, int b, FILE *llogfp);
void do_ports(MSEBoxModel *bm, int b, FILE *llogfp);
void do_services(MSEBoxModel *bm, int b, FILE *llogfp);
void do_shipping(MSEBoxModel *bm, FILE *llogfp);
void do_sprawl( MSEBoxModel *bm, int b, FILE *llogfp );
void do_tourism(MSEBoxModel *bm, int b, FILE *llogfp);
void do_use_transition(MSEBoxModel *bm, FILE *llogfp);
void do_vegetation(MSEBoxModel *bm, int b, FILE *llogfp);
void do_urban_decay(MSEBoxModel *bm, FILE *llogfp);
void Find_Shipping_Damage(MSEBoxModel *bm, int sp, int cohort, int b, double shipping_area, FILE *llogfp);
void Find_Shipping_Resuspension(MSEBoxModel *bm, int b, double shipping_area, FILE *llogfp);
void find_tot_suitability(MSEBoxModel *bm, FILE *llogfp);
void Gain_Collision_Contaminants(MSEBoxModel *bm, int b, int sz_hit);
void Gain_Spill_Contaminants(MSEBoxModel *bm, int b);
void Gain_Chronic_Contaminants(MSEBoxModel *bm, int b);
void get_access(MSEBoxModel *bm, int b, FILE *llogfp, double *road_accessibility, double *dist_to_sea );
void get_C(MSEBoxModel *bm, int b, FILE *llogfp);
void get_suitability(MSEBoxModel *bm, int b, FILE *llogfp);
void do_development(MSEBoxModel *bm, int b, FILE *llogfp);
void get_weights(MSEBoxModel *bm, int b, FILE *llogfp);
void Init_Land_Values(MSEBoxModel *bm, FILE *llogfp);
void LandUse_Boxes(MSEBoxModel *bm, FILE *llogfp);
void populate_sprawl(MSEBoxModel *bm, int this_city, FILE *llogfp, int new_sprawl);
void see_who_leaves( MSEBoxModel *bm, int this_city, FILE *llogfp, double people_leaving );
void set_suitabilities (MSEBoxModel *bm, FILE *llogfp);
void set_up_output_landfile(MSEBoxModel *bm, FILE *llogfp);
void sort_over_pop(MSEBoxModel *bm, FILE *llogfp);
void Vessel_Disturbance(MSEBoxModel *bm, int sp, int cohort, int b, double shipping_area, FILE *llogfp);
void Vessel_Strikes(MSEBoxModel *bm, int sp, int cohort, int b, double shipping_area, FILE *llogfp);
void write_output(MSEBoxModel *bm, FILE *llogfp);

/*ATINDUSTRYLIB_H_*/
