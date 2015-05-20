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

/*************************************************************************/
// Prototypes


/*************************************************************************//**/

/*
 * \brief Main mangrove routine (covers growth, aging, recruitment and mortality)
 *
 */
void Land_Boxes(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    
    
		return;
}

/***************************************************** History **********************************************************************/
/* Based on White et al cellular automata model developed for European cities, supplemented by ideas from URBANSIM by Waddell et al
 */

/***************************************************** Initialisation routines ******************************************************/

/* Initialise the class */
void Urban::zero()
{
	// Zero int parameters
	output_interval = 0;  // These two values will need to be saved & restored in the exciting bits
	last_output = 0;
	pxm_mode = -1;
	ptfile = 0;
	suppress_pt_output = 0;
	disable_output_image = 0;
	netcdf_output = 0;
	netcdf_output_ll = 0;
    
	CBD_loc = R3_0;
	cols = 0;
	rows = 0;
	xllcorner = 0.0;
	yllcorner = 0.0;
	cellx = 0.0;
	celly = 0.0;
    
	prop_homosexual = 0.0;
	prop_wage_var = 0.0;
	probab_married_with_children = 0.0;
	probab_married_without_children = 0.0;
	adt = 0.0;
    
	use_vensim = 0;
	dyn_tourism = 1;
	rigid_tick = 0;
	first_step = 1;
	first_jobstep = 1;
	dirty_cache_layer = -1;
	dyn_econ = -1;
	num_MajorDev = 0;
	num_Movers = 0;
	num_Moving_Family = 0;
	max_Movers = 0;
	max_Family_Size = 0;
	max_num_flats = 0;
	max_Moving_Family = 0;
	num_lost = 0;
	num_immlost = 0;
	num_divorce = 0;
	num_fledge = 0;
	tot_families_entering = 0;
	tot_families_settled = 0;
	jobless_count = 0;
	max_vacancies_remain = 0;
    
	do_desperate = 0;
	num_settled = 0;
	num_sparebeds = 0;
	num_placed = 0;
	infrastruct_cache_dirty = 1;  // so calculated on start-up
	neighbour_size = 0;
	base_rnd_type = 0;
	age_mature = 0;
	age_max_reprod = 0;
	age_school = 0;
	age_retirement = 0;
	max_life = 101;
	simple_econ_devmodel = 0;
	num_units_per_parcel = 0;
	vacancies_remain = 0;
	flag_govt_rules = 0;
	job_list = 0;
	max_job_list = 0;
	zoning_dist_bin = 0;
	max_zoning_dist = 0;
	memory_period = 0;
	tot_swingshift = 0;
	global_shortfall = 0;
	nutrient_id = 0;
	nutrient_layer = 0;
	econ_id = 0;
	tourism_id = 0;
	demand_layer = 0;
	nights_layer = 0;
	num_income_sets = 0;
	Output_Tot_Pop = 0;
	Output_Tot_Births = 0;
    
	Reset_Econ = 0;
	check_spare = 0;
    
	// Doubles
	damage_per_category_coefft = 0.0;
	damage_per_category_exp = 0.0;
	prop_max_movers = 0.0;
	num_year = 0.0;
	demand_threshold = 0.0;
	avg_growth_rate = 0.0;
	use_coefft_a = 0.0;
	use_coefft_b = 0.0;
	use_coefft_c = 0.0;
	density_thresh = 0.0;
	min_attractiveness = 0.0;
	area_per_bed = 0.0;
	area_per_job = 0.0;
	area_per_telecommuter = 0.0;
	memory_length = 0.0;
	tot_beds = 0.0;
	tot_oilbeds = 0.0;
	decision_pt = 0.0;
	base_bias = 0.0;
	base_variance = 0.0;
	govt_revenue = 0.0;
	init_never_pregnant = 0.0;
	time_between_children = 0.0;
	range_children = 0.0;
	mu_children = 0.0;
	sigma_children = 0.0;
	range_conception = 0.0;
	prop_single_birth = 0.0;
	demolition_costs_per_parcel = 0.0;
	min_childless_rating = 0.0;
	min_house_potential = 0.0;
	min_job_potential = 0.0;
	tot_jobs = 0.0;
	tot_pop = 0.0;
	working_age_adults = 0.0;
	tot_migrants = 0.0;
	Spare_Dump = 0.0;
	Tot_Dump = 0.0;
	Tot_Renewable_Generation = 0.0;
	next_rezoning = 0.0;
	rezoning_period = 0.0;
	default_count = 0.0;
	buffer_size = 0.0;
	area = 0.0;
	council_vote = 0.0;
	enviro_vote = 0.0;
	income_vote = 0.0;
	prop_IncomeUptake = 0.0;
	tot_prod = 0.0;
	tot_wages = 0.0;
	tot_beds = 0.0;
	km2_per_parcel = 0.0;
	probab_stay_home_mum = 0.0;
	probab_stay_home_schoolchildren = 0.0;
	probab_stay_home_always = 0.0;
	default_demand = 0.0;
	default_visitors = 0.0;
	beds_per_parcel = 0.0;
	local_use_rate = 0.0;
	tot_visitors = 0.0;
	Output_Avg_Income = 0.0;
	Output_Moving = 0.0;
    
	// Vectors
	NumAccommodation = 0;
	Output_rel_deaths = 0;
	Output_rel_family_type = 0;
	Output_rel_employment = 0;
	Output_rel_use = 0;
	max_family_rating = 0;
	max_job_rating = 0;
	max_home_rating = 0;
	income_counter = 0;
	IncomeThreshold = 0;
	Compulsory_Bury_Rate = 0;
	Mortality_Rate = 0;
	Divorce_Rate = 0;
	Share_Turnover_Rate = 0;
	Grown_Leave_Rate = 0;
	Marriage_Rate = 0;
	Marrying_Exit_Rate = 0;
	Uni_Exit_Rate = 0;
	Job_Turnover_Rate = 0;
	Production_Rates = 0;
	Cost_Rates = 0;
	Personal_Utility_Use_Rate = 0;
	Personal_Recycle_Rate = 0;
	Renovation_Cost = 0;
	House_Switch_Rate = 0;
	Sector_Utility_Use_Rate = 0;
	Sector_Recycle_Rate = 0;
	MaxSectorValue = 0;
	jobs_per_business = 0;
	act_amt_per_head = 0;
	pref_amt_per_head = 0;
	typical_income_profile = 0;
	typical_business_profile = 0;
	pref_num_per_site = 0;
	building_max_age = 0;
	pref_density = 0;
	pref_residential_density = 0;
	potential_employ = 0;
	Access_min_dist = 0;
	Access_min_transdist = 0;
	Access_minjob_dist = 0;
	Access_business_dist = 0;
	Access_employdist = 0;
	Access_enviro_zoning = 0;
	Access_public_opinion = 0;
	Access_council_zoning = 0;
	income_pref = 0;
	site_coefft = 0;
	council_pref = 0;
	typical_income_profile = 0;
	typical_business_profile = 0;
	enviro_pref = 0;
	Major_Construction = 0;
	Reg_BaseWeights = 0;
	Reg_Weights = 0;
	tot_struct_vacancy = 0;
	tot_current_vacancy = 0;
	snob_scalar = 0;
    
	output_cum_age_distrib = 0;
	cum_age_distrib = 0;
	cum_age_mature = 0;
	cum_age_menopause = 0;
	cum_age_retire = 0;
    
	vacancy_coefft = 0;
	take_mgmt_action = 0;
	house_class = 0;
	build_class = 0;
	building_important = 0;
	LandAquistionPriority = 0;
	build_types = 0;
	num_build_type = 0;
	job_types = 0;
	num_job_type = 0;
	dirty_cache = 0;
    
	migrant_jobs = 0;
	job_alloc = 0;
    
	tot_avail_land = 0;
	Building_Life = 0;
	Building_Strength = 0;
	Building_Pound = 0;
	NewIncomeType = 0;
    
	// Data structures
	Tot_Utilities = 0;
	RankThis = 0;
	RankIncomePlan = 0;
	RankDev = 0;
	RankJob = 0;
	RankHomes = 0;
	RankFamilyHomes = 0;
	RankCouncilPlan = 0;
	RankEnviroPlan = 0;
	Regs = 0;
	MajorDev = 0;
	LandUses = 0;
	Sectors = 0;
	Movers = 0;
	OverallZoning = 0;
    
	land_parcels = 0;
    
	// Node names
	SectorNames = 0;
	UtilNames = 0;
	IncomeNames = 0;
	LandUseNames = 0;
	BuildName = 0;
	ZoningDistNames = 0;
    
	llprj = 0;
	tblfile = 0;
	sumtblfile = 0;
	agetblfile = 0;
    
}

/* Begin initialisation by identifying the class */
void Urban::init()
{
	class_id = CLASS_URBAN;
	classname = GetCName(class_id);
	default_dt = tick = Times::YEAR;
    
	zero();
}

Urban::Urban()
{
	init();
}

/* This double definition means will call initialisation for RWEnvironment before
 * doing the Urban initialisation (so control order constructors called
 * and what they are called with).
 */
Urban::Urban(char *nm, char *prj, double x, double y, double csize,
             int ncols, int nrows) : RWEnvironment(nm, prj)
{
	init();
    
	xllcorner = x;
	yllcorner = y;
	cellx = csize;
	celly = csize;
	cols = ncols;
	rows = nrows;
    
	area = cellx * celly;
    
	CBD_loc.x = x + (cols / 2.0) * cellx;
	CBD_loc.y = y + (cols / 2.0) * celly;
    
	if(cellx < celly)
		cellsze = cellx;
	else
		cellsze = celly;
    
    
	printf("%s setting celly = %f\n", name, celly);
    
}

Urban::Urban(char *nm, char *prj, double xmin, double ymin, double xmax, double ymax,
             double cellsize) : RWEnvironment(nm, prj)
{
	init();
    
	assert(cellsize > 0);
	rows = (int)((ymax-ymin) /cellsize+1.0);
	cols = (int)((xmax-xmin) /cellsize+1.0);
	assert(cols > 0);
	assert(rows > 0);
	xllcorner = xmin;
	yllcorner = ymin;
	cellx = cellsize;
	celly = cellsize;
    
	area = cellx * celly;
    
	CBD_loc.x = (xmin + xmax) / 2.0;
	CBD_loc.y = (ymin + ymax) / 2.0;
    
	cellsze = cellsize;
}

/* This is the destructor to clean up dynamically allocated memory.
 * For info, llprj is the lat-long projection
 */
Urban::~Urban()
{
	if (llprj)
		delete llprj;
	free_stuff();
}

void Urban::init_Urban_grid()
{
    
}

/* This idenifies the taxon etc, the mask is the name being asked about */
int Urban::Isa(int mask)
{
	if ((mask & CLASS_MASK) == CLASS_URBAN) return 1;
	else if (Influence::Isa(mask)) return 1;
	else return RWEnvironment::Isa(mask);
}

void Urban::free_stuff(){
    
	int i, j, r, c;
    
	// Also reset any arrays
	if(NumAccommodation) Free(NumAccommodation);
	if(Reg_BaseWeights) Free(Reg_BaseWeights);
	if(Reg_Weights) Free(Reg_Weights);
	if(Compulsory_Bury_Rate) Free(Compulsory_Bury_Rate);
	if(Divorce_Rate) Free(Divorce_Rate);
	if(Share_Turnover_Rate) Free(Share_Turnover_Rate);
	if(Grown_Leave_Rate) Free(Grown_Leave_Rate);
	if(Marriage_Rate) Free(Marriage_Rate);
	if(Marrying_Exit_Rate) Free(Marrying_Exit_Rate);
	if(Uni_Exit_Rate) Free(Uni_Exit_Rate);
	if(Job_Turnover_Rate) Free(Job_Turnover_Rate);
	if(Production_Rates) Free(Production_Rates);
	if(Cost_Rates) Free(Cost_Rates);
	if(jobs_per_business) Free(jobs_per_business);
	if(pref_num_per_site) Free(pref_num_per_site);
	if(building_max_age) Free(building_max_age);
	if(pref_density) Free(pref_density);
	if(pref_residential_density) Free(pref_residential_density);
	if(potential_employ) Free(potential_employ);
	if(Access_min_dist) Free(Access_min_dist);
	if(Access_min_transdist) Free(Access_min_transdist);
	if(Access_minjob_dist) Free(Access_minjob_dist);
	if(Access_business_dist) Free(Access_business_dist);
	if(Access_employdist) Free(Access_employdist);
	if(building_important) Free(building_important);
	if(LandAquistionPriority) Free(LandAquistionPriority);
	if(take_mgmt_action) Free(take_mgmt_action);
	if(Access_enviro_zoning) Free(Access_enviro_zoning);
	if(Access_council_zoning) Free(Access_council_zoning);
	if(council_pref){
		for(j=0; j<max_zoning_dist; j++)
			if(council_pref[j]) Free(council_pref[j]);
		Free(council_pref);
	}
	if(enviro_pref){
		for(j=0; j<max_zoning_dist; j++)
			if(enviro_pref[j]) Free(enviro_pref[j]);
		Free(enviro_pref);
	}
    
	if(num_build_type) Free(num_build_type);
	if(num_job_type) Free(num_job_type);
	if(dirty_cache) Free(dirty_cache);
	if(migrant_jobs) Free(migrant_jobs);
	if(Building_Life) Free(Building_Life);
	if(Building_Strength) Free(Building_Strength);
	if(Building_Pound) Free(Building_Pound);
	if(max_home_rating) Free(max_home_rating);
	if(max_job_rating) Free(max_job_rating);
	if(max_family_rating) Free(max_family_rating);
	if(tot_avail_land) Free(tot_avail_land);
	if (LandUseNames) Free(LandUseNames);
    
	int max_decade = ceil(max_life/10) + 1;
	for(i=0; i<max_decade; i++){
		if(cum_age_distrib[i]) Free(cum_age_distrib[i]);
		if(output_cum_age_distrib[i]) Free(output_cum_age_distrib[i]);
	}
	if(cum_age_distrib) Free(cum_age_distrib);
	if(output_cum_age_distrib) Free(output_cum_age_distrib);
	if(cum_age_mature) Free(cum_age_mature);
	if(cum_age_menopause) Free(cum_age_menopause);
	if(cum_age_retire) Free(cum_age_retire);
    
	for(i=0; i<max_life; i++){
		if(Mortality_Rate[i]) Free(Mortality_Rate[i]);
	}
	if(Mortality_Rate) Free(Mortality_Rate);
	for(i=0; i<num_Utilities; i++){
		if(Personal_Utility_Use_Rate[i]) Free(Personal_Utility_Use_Rate[i]);
		if(Personal_Recycle_Rate[i]) Free(Personal_Recycle_Rate[i]);
	}
	if(Personal_Utility_Use_Rate) Free(Personal_Utility_Use_Rate);
	if(Personal_Recycle_Rate) Free(Personal_Recycle_Rate);
	if(MaxSectorValue) Free(MaxSectorValue);
	for(i=0; i<num_BuildingType; i++){
		if(Renovation_Cost[i]) Free(Renovation_Cost[i]);
	}
	if(Renovation_Cost) Free(Renovation_Cost);
	for(i=0; i<max_Family_Size + 1; i++){
		if(House_Switch_Rate[i]) Free(House_Switch_Rate[i]);
		if(house_class[i]) Free(house_class[i]);
		if(build_class[i]) Free(build_class[i]);
	}
	if(House_Switch_Rate) Free(House_Switch_Rate);
	if(house_class) Free(house_class);
	if(build_class) Free(build_class);
	for(i=0; i<num_Sectors; i++){
		if(Sector_Utility_Use_Rate[i]) Free(Sector_Utility_Use_Rate[i]);
		if(Sector_Recycle_Rate[i]) Free(Sector_Recycle_Rate[i]);
		if(typical_income_profile[i]) Free(typical_income_profile[i]);
		if(typical_business_profile[i]) Free(typical_business_profile[i]);
		if(Sectors[i].UnEmploymentMarket) Free(Sectors[i].UnEmploymentMarket);
	}
	for(i=0; i<num_Landuse; i++){
		if(job_types[i]) Free(job_types[i]);
		if(build_types[i]) Free(build_types[i]);
	}
	if(job_types) Free(job_types);
	if(build_types) Free(build_types);
    
	if(Sector_Utility_Use_Rate) Free(Sector_Utility_Use_Rate);
	if(Sector_Recycle_Rate) Free(Sector_Recycle_Rate);
	if(typical_income_profile) Free(typical_income_profile);
	if(typical_business_profile) Free(typical_business_profile);
    
	for(i=0; i<num_Incomes; i++){
		if(NewIncomeType[i]) Free(NewIncomeType[i]);
		if(RankHomes[i].potential) Free(RankHomes[i].potential);
		if(RankHomes[i].rank_type) Free(RankHomes[i].rank_type);
		if(RankHomes[i].rankid_r) Free(RankHomes[i].rankid_r);
		if(RankHomes[i].rankid_c) Free(RankHomes[i].rankid_c);
		if(RankFamilyHomes[i].potential) Free(RankFamilyHomes[i].potential);
		if(RankFamilyHomes[i].rank_type) Free(RankFamilyHomes[i].rank_type);
		if(RankFamilyHomes[i].rankid_r) Free(RankFamilyHomes[i].rankid_r);
		if(RankFamilyHomes[i].rankid_c) Free(RankFamilyHomes[i].rankid_c);
	}
	if(income_pref){
		for(j=0; j<num_Incomes; j++){
			for(i=0; i<max_zoning_dist; i++){
				if(income_pref[j][i]) Free(income_pref[j][i]);
			}
			if(income_pref[j]) Free(income_pref[j]);
		}
		Free(income_pref);
	}
	if(NewIncomeType) Free(NewIncomeType);
	if(RankHomes) Free(RankHomes);
	if(RankFamilyHomes) Free(RankFamilyHomes);
	for(i=0; i<memory_period+2; i++){
		if(tot_struct_vacancy[i]) Free(tot_struct_vacancy[i]);
	}
	if(tot_struct_vacancy) Free(tot_struct_vacancy);
	for(i=0; i<num_Landuse; i++){
		if(Access_public_opinion[i]) Free(Access_public_opinion[i]);
		if(act_amt_per_head[i]) Free(act_amt_per_head[i]);
		if(pref_amt_per_head[i]) Free(pref_amt_per_head[i]);
	}
	if(Access_public_opinion) Free(Access_public_opinion);
	if(act_amt_per_head) Free(act_amt_per_head);
	if(pref_amt_per_head) Free(pref_amt_per_head);
	for(j = 0; j<rows; j++){
		for(i=0; i<cols; i++){
			if(Major_Construction[j][i]) Free(Major_Construction[j][i]);
		}
		if(Major_Construction[j]) Free(Major_Construction[j]);
	}
	if(Major_Construction) Free(Major_Construction);
    
	if(Tot_Utilities) Free(Tot_Utilities);
	if(RankThis) Free(RankThis);
	if(Regs) Free(Regs);
	if(MajorDev) Free(MajorDev);
	if(Sectors) Free(Sectors);
	if (SectorNames) Free(SectorNames);
	if(Movers) Free(Movers);
    
	if(job_alloc) Free(job_alloc);
    
	for(j = 0; j<num_Landuse; j++){
		for(i = 0; i<num_Incomes; i++){
			if(RankIncomePlan[j].rankid_r[i]) Free(RankIncomePlan[j].rankid_r[i]);
			if(RankIncomePlan[j].rankid_c[i]) Free(RankIncomePlan[j].rankid_c[i]);
			if(RankIncomePlan[j].potential[i]) Free(RankIncomePlan[j].potential[i]);
		}
		if(RankIncomePlan[j].rankid_r) Free(RankIncomePlan[j].rankid_r);
		if(RankIncomePlan[j].rankid_c) Free(RankIncomePlan[j].rankid_c);
		if(RankIncomePlan[j].potential) Free(RankIncomePlan[j].potential);
		if(RankDev[j].rank_type) Free(RankDev[j].rank_type);
		if(RankDev[j].rankid_r) Free(RankDev[j].rankid_r);
		if(RankDev[j].rankid_c) Free(RankDev[j].rankid_c);
		if(RankDev[j].potential) Free(RankDev[j].potential);
		if(RankCouncilPlan[j].rank_type) Free(RankCouncilPlan[j].rank_type);
		if(RankCouncilPlan[j].rankid_r) Free(RankCouncilPlan[j].rankid_r);
		if(RankCouncilPlan[j].rankid_c) Free(RankCouncilPlan[j].rankid_c);
		if(RankCouncilPlan[j].potential) Free(RankCouncilPlan[j].potential);
		if(RankEnviroPlan[j].rank_type) Free(RankEnviroPlan[j].rank_type);
		if(RankEnviroPlan[j].rankid_r) Free(RankEnviroPlan[j].rankid_r);
		if(RankEnviroPlan[j].rankid_c) Free(RankEnviroPlan[j].rankid_c);
		if(RankEnviroPlan[j].potential) Free(RankEnviroPlan[j].potential);
		if(OverallZoning[j].public_rating) Free(OverallZoning[j].public_rating);
		if(LandUses[j].Can_Use) Free(LandUses[j].Can_Use);
		if(LandUses[j].use_interactions) Free(LandUses[j].use_interactions);
		if(LandUses[j].SectorMatch) Free(LandUses[j].SectorMatch);
		if(LandUses[j].HomeMatch) Free(LandUses[j].HomeMatch);
		if(LandUses[j].IncomeMatch) Free(LandUses[j].IncomeMatch);
	}
	if(RankIncomePlan) Free(RankIncomePlan);
	if(RankDev) Free(RankDev);
	if(RankCouncilPlan) Free(RankCouncilPlan);
	if(RankEnviroPlan) Free(RankEnviroPlan);
	if(OverallZoning) Free(OverallZoning);
	if(LandUses) Free(LandUses);
    
	for(j = 0; j<num_Sectors; j++){
		if(RankJob[j].potential) Free(RankJob[j].potential);
		if(RankJob[j].rank_type) Free(RankJob[j].rank_type);
		if(RankJob[j].rankid_r) Free(RankJob[j].rankid_r);
		if(RankJob[j].rankid_c) Free(RankJob[j].rankid_c);
	}
	if(RankJob) Free(RankJob);
    
	for(r=0; r<rows; r++){
		for(c=0; c<cols; c++){
			if(land_parcels[r][c].dev_possible) Free(land_parcels[r][c].dev_possible);
			if(land_parcels[r][c].land_use) Free(land_parcels[r][c].land_use);
			if(land_parcels[r][c].sector_present) Free(land_parcels[r][c].sector_present);
			if(land_parcels[r][c].new_dev_type) Free(land_parcels[r][c].new_dev_type);
			if(land_parcels[r][c].new_dev_jobtype) Free(land_parcels[r][c].new_dev_jobtype);
			if(land_parcels[r][c].new_dev_done) Free(land_parcels[r][c].new_dev_done);
			if(land_parcels[r][c].new_dev_build_type) Free(land_parcels[r][c].new_dev_build_type);
			if(land_parcels[r][c].value) Free(land_parcels[r][c].value);
			if(land_parcels[r][c].rel_value) Free(land_parcels[r][c].rel_value);
			if(land_parcels[r][c].rel_residential_value) Free(land_parcels[r][c].rel_residential_value);
			if(land_parcels[r][c].home_rating) Free(land_parcels[r][c].home_rating);
			if(land_parcels[r][c].family_rating) Free(land_parcels[r][c].family_rating);
			if(land_parcels[r][c].job_rating) Free(land_parcels[r][c].job_rating);
			if(land_parcels[r][c].potential_employee_pool) Free(land_parcels[r][c].potential_employee_pool);
			if(land_parcels[r][c].localisation) Free(land_parcels[r][c].localisation);
			if(land_parcels[r][c].income_profile) Free(land_parcels[r][c].income_profile);
			if(land_parcels[r][c].income_potential_profile) Free(land_parcels[r][c].income_potential_profile);
			if(land_parcels[r][c].business_profile) Free(land_parcels[r][c].business_profile);
			if(land_parcels[r][c].employment_opportunities) Free(land_parcels[r][c].employment_opportunities);
			if(land_parcels[r][c].tot_poss_jobs) Free(land_parcels[r][c].tot_poss_jobs);
			if(land_parcels[r][c].tot_vacant_jobs) Free(land_parcels[r][c].tot_vacant_jobs);
			if(land_parcels[r][c].new_vacancies) Free(land_parcels[r][c].new_vacancies);
			if(land_parcels[r][c].new_dev_time_open) Free(land_parcels[r][c].new_dev_time_open);
			if(land_parcels[r][c].dev_plan) Free(land_parcels[r][c].dev_plan);
			if(land_parcels[r][c].dev_value) Free(land_parcels[r][c].dev_value);
			if(land_parcels[r][c].exp_price) Free(land_parcels[r][c].exp_price);
			if(land_parcels[r][c].exp_cost) Free(land_parcels[r][c].exp_cost);
			if(land_parcels[r][c].gen_layout) Free(land_parcels[r][c].gen_layout);
			if(land_parcels[r][c].suitability) Free(land_parcels[r][c].suitability);
			if(land_parcels[r][c].accessibility) Free(land_parcels[r][c].accessibility);
			if(land_parcels[r][c].neighbours) Free(land_parcels[r][c].neighbours);
			if(land_parcels[r][c].output_rel_employment) Free(land_parcels[r][c].output_rel_employment);
			if(land_parcels[r][c].output_rel_income) Free(land_parcels[r][c].output_rel_income);
			if(land_parcels[r][c].output_rel_family_type) Free(land_parcels[r][c].output_rel_family_type);
			if(land_parcels[r][c].output_rel_use) Free(land_parcels[r][c].output_rel_use);
			for(i = 0; i<num_Landuse; i++){
				if(land_parcels[r][c].zoning[i].public_rating) Free(land_parcels[r][c].zoning[i].public_rating);
			}
			if(land_parcels[r][c].zoning) Free(land_parcels[r][c].zoning);
			if(land_parcels[r][c].enviro) Free(land_parcels[r][c].enviro);
			if(land_parcels[r][c].Buildings) Free(land_parcels[r][c].Buildings);
			if(land_parcels[r][c].Businesses) Free(land_parcels[r][c].Businesses);
			for(i = 0; i<land_parcels[r][c].num_houses; i++){
				if(land_parcels[r][c].Household[i].People) Free(land_parcels[r][c].Household[i].People);
			}
			if (land_parcels[r][c].Household) Free(land_parcels[r][c].Household);
			if(land_parcels[r][c].RankCell) Free(land_parcels[r][c].RankCell);
		}
		if(land_parcels[r]) Free(land_parcels[r]);
	}
	if(land_parcels) Free(land_parcels);
    
	if (UtilNames)	Free(UtilNames);
	/* Close the output files */
	delete gridNetCDF;
    
	if(tblfile) fclose(tblfile);
	if(sumtblfile) fclose(sumtblfile);
	if(agetblfile) fclose(agetblfile);
	if(ptfile)	fclose(ptfile);
    
	if(Output_rel_family_type) Free(Output_rel_family_type);
	if(Output_rel_employment) Free(Output_rel_employment);
	if(Output_rel_use) Free(Output_rel_use);
	if(Output_rel_deaths) Free(Output_rel_deaths);
	if(snob_scalar) Free(snob_scalar);
	if(income_counter) Free(income_counter);
	if(IncomeThreshold) Free(IncomeThreshold);
	if (BuildName)Free(BuildName);
	if (IncomeNames) Free(IncomeNames);
	if (site_coefft) Free(site_coefft);
	if(tot_current_vacancy) Free(tot_current_vacancy);
	if(vacancy_coefft) Free(vacancy_coefft);
    
}
/* Reset is to zero the dynamic array pointers of the agent (not freed just zeroed)
 * This is so when do restore it copies in the image, resets the pointers for new instance,
 * and then reinitialises the dynamic components
 */
void Urban::Reset()
{
	RWEnvironment::Reset();
	Influence::Reset();
	llprj = 0;
    
    
    /* These ought to be set to null rather than freed -- Reset() is used by the kernel when migrating the model or going into stasis */
    
	// Also reset any arrays
	free_stuff();
}

int Urban::ReInit(int attach)
{
	if (!RWEnvironment::ReInit(attach))
		return 0;
#ifdef USE_NEW_INFLUENCE
	if (!Influence::Init2(taxon))
		return 0;
#else
	if (!Influence::Init(taxon)) return 0;
#endif
    
	if (llprj)
		delete llprj;
	llprj = LoadStdProjection("ll");
	if (!llprj) {
		fprintf(stderr, "No llprj\n");
		abort();
	}
    
	return 1;
}

int Urban::init_env()
{
	if (!load_layer("nutrient", &nutrient_id, &nutrient_layer)) {
		VERBOSE("init_env", "Unable to find nutrient agent");
		InitError("Urban missing nutrient agent");
		return 0;
	}
	return 1;
}

/*----     int Urban::load_layer(char *var, int *xid, int *layer)  */
int Urban::load_layer(char *var, int *xid, int *layer)
{
	char *ename = PGetS(PARAM_NOR | PARAM_REQ, taxon, classname, var, "agent", NULL);
	*xid = SearchAgent::FindAgentByName(CLASS_ENVIRONMENT, ename);
	if (*xid < 0)
		return 0;
	char *lstr = PGetS(PARAM_NOR | PARAM_OPT, taxon, classname, var, "layer", NULL);
	if (lstr) {
		*layer = Environment::GetLayerNum(KID(*xid), lstr);
		if (*layer < 0)
			fatal(1, "%s cannot find layer %s in agent %s", name, lstr, ename);
		return 1;
	} else {
		double l = PGetN(PARAM_NOR | PARAM_REQ | PARAM_NOU, taxon, classname, var, "layer", NULL);
		if (l < 0 || l >= Environment::GetNumLayers(KID(*xid))) {
			fatal(1, "%s invalid layer in agent %s", name, ename);
		}
		*layer = (int) l;
		return 1;
	}
	abort();
	return 0;
}

/* Make sure that free any arrays as this may run multiple times during a single run */
int Urban::PostInit(int pass, double start_time, double end_time)
{
	if (!RWEnvironment::PostInit(pass, start_time, end_time))
		return 0;
	VERBOSE("PostInit", "RWEnvironment success");
#ifdef USE_NEW_INFLUENCE
	if (!Influence::Init2(taxon))
		return 0;
#else
	if (!Influence::Init(taxon)) return 0;
#endif
	VERBOSE("PostInit", "Influence success");
	if (llprj)
		delete llprj;
	llprj = LoadStdProjection("ll");
	if (!llprj) {
		fprintf(stderr, "No llprj\n");
		abort();
	}
    
	/** Load parameters **/
	first_step = 1;
	first_jobstep = 1;
	// rigid_tick default though may need to think of more flexible ones around catastrophes
	rigid_tick = PGetI(1, taxon, classname,"rigid_tick", NULL); // only do behaviour at default_dt steps
    
	/* Output related */
	netcdf_output = PGetI(0, taxon, classname, "netcdf_output", NULL);
	netcdf_output_ll = PGetI(1, taxon, classname, "netcdf_output_ll", NULL);
	pxm_mode = PGetI(-1, taxon, classname, "image_mode", NULL);
	output_interval = PGetN(PARAM_OPT|PARAM_NOR, taxon, classname, "output_interval", NULL);
	single_file = PGetI(0, taxon, classname, "single_file", NULL);
    
	/* Flags and parameters */
	do_desperate = PGetI(0, taxon, classname, "DoOnlyOneForJobSearch", NULL);
	use_vensim = PGetI(0, taxon, classname, "UsingVensim", NULL);
	min_attractiveness = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DefaultMinAttractiveness", NULL);
	density_thresh = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DensityThreshold", NULL);
	default_demand = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DefaultTourismDemand", NULL);
	default_visitors = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DefaultTourismNumbers", NULL);
	tot_visitors = default_visitors;
    
	neighbour_size = PGetI(1, taxon, classname, "NeighbourhoodSize", NULL);
	num_MajorDev = PGetI(1, taxon, classname, "NumMajorDevelopments", NULL);
	max_Movers = PGetI(1, taxon, classname, "NumEmergencyBeds", NULL);
	max_Family_Size = PGetI(1, taxon, classname, "NumBigFamily", NULL);
	max_num_flats = PGetI(1, taxon, classname, "NumFlatsPerHighRise", NULL);
	num_income_sets = PGetI(1, taxon, classname, "NumIncomeSets", NULL);
	prop_wage_var = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "PropWageVariance", NULL);
	prop_max_movers = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "PropMaxMovers", NULL);
    
	flag_govt_rules = PGetI(1, taxon, classname, "GovernmentRules", NULL);
    
	memory_period = PGetI(1, taxon, classname, "MemoryLength", NULL);
	memory_length = (double)(memory_period);
    
	base_rnd_type = PGetI(1, taxon, classname, "RandomNum", "Type", NULL);
	base_bias = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "RandomNum", "PropBias", NULL);
	base_variance = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "RandomNum", "PropVariance", NULL);
    
	prop_homosexual = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "PropHomosexual", NULL);
	probab_married_with_children = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "PropMarriedWithChildren", NULL);
	probab_married_without_children = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "PropMarriedWithoutChildren", NULL);
    
	max_life = 101;
	area_per_bed = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AreaPerBed", NULL);
	local_use_rate = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "LocalHotelMaxUseRate", NULL);
	age_school = PGetI(1, taxon, classname, "Demography", "AgeSchool", NULL);
	age_mature = PGetI(1, taxon, classname, "Demography", "AgeAdult", NULL);
	age_retirement = PGetI(1, taxon, classname, "Demography", "AgeRetire", NULL);
	age_max_reprod = PGetI(1, taxon, classname, "Demography", "AgeMenopause", NULL);
	time_between_children = PGetN(PARAM_REQ, taxon, classname, "Demography", "MaxTimeBetweenBirths", NULL);
	init_never_pregnant = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialPropChildless", NULL);
	range_children = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "MaxChildren", NULL);
	mu_children = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "MeanChildren", NULL);
	sigma_children = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "VarChildren", NULL);
	range_conception = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "MaxEmbryos", NULL);
	prop_single_birth = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "PropSingleBirths", NULL);
	age_variance = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AgeVariance", NULL);
    
	catastrophic_mort_rate = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "CatastrophicMortalityRate", NULL);
    
	area_per_job = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AreaPerJob", NULL);
	area_per_telecommuter = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AreaPerTelecommuter", NULL);
    
	damage_per_category_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "DamagePerCategoryCoefficient", NULL);
	damage_per_category_exp = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "DamagePerCategoryExponent", NULL);
	simple_econ_devmodel = PGetI(1, taxon, classname, "Development", "ModelType", NULL);
	demand_threshold = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "DemandThreshold", NULL);
	num_units_per_parcel = PGetI(1, taxon, classname, "Development", "LandUnitsPerParcel", NULL);
	km2_per_parcel = PGetI(1, taxon, classname, "Development", "KmPerParcel", NULL);
	demolition_costs_per_parcel = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "DemolitionCosts", NULL);
	use_coefft_a = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "UseCoefficientA", NULL);
	use_coefft_b = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "UseCoefficientB", NULL);
	use_coefft_c = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Development", "UseCoefficientC", NULL);
    
	beds_per_parcel = ((km2_per_parcel * 1000000) / num_units_per_parcel) / area_per_bed; // Get to square metres per block and then figure out beds per sub-unit on the block
    
	min_childless_rating = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Relocation", "MinChildNieghbourhoodRating", NULL);
	min_house_potential = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Relocation", "MinTolerableHouseCondition", NULL);
	min_job_potential = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Relocation", "MinTolerableJobMarket", NULL);
    
	council_vote = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "CouncilVote", NULL);
	enviro_vote = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "EnviroVote", NULL);
	income_vote = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "IncomeVote", NULL);
	default_count = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "TopSiteListLength", NULL);
	buffer_size = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "MaxPropCellsCounted", NULL);
	max_zoning_dist = PGetI(1, taxon, classname, "Voting", "MaxPreferenceRadius", NULL);
	zoning_dist_bin = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "SizeDistanceRings", NULL);
	rezoning_period = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "RezoningCycleLength", NULL);
    
	decision_pt = ceil((council_vote + enviro_vote + income_vote * num_Incomes)/2);
    
	suppress_pt_output = PGetI(1, name, classname, "suppress_pt_output", NULL);
	disable_output_image = PGetI(1, name, classname, "disable_output_image", NULL);
	netcdf_output = PGetI(1, name, classname, "netcdf_output", 0);
    
	// Set up parameter arrays
	init_arrays();
    
	// load inter-agent dependencies in first time step not here as no guarantee they are loaded yet
	dirty_cache_layer = 1;
	dyn_econ = 0;
    
	// check for new infrastructure - always need to do this on startup
	infrastruct_cache_dirty = 1;
    
	// Get output sorted
	init_outputfiles(start_time);
    
	ReInsertTick(1);
	return 1;
    
}

void Urban::init_outputfiles(double start_time)
{
	/* Load initial conditions into putput files */
	char *bfile = PGetS(PARAM_REQ, taxon, classname, "base_file", NULL);
	MTBL *tbl = new MTBL(bfile);
	if (!tbl) abort();
	process_parameters(tbl, taxon, classname, "tbl", NULL);
	tbl2grid(tbl);
    
	// Work out first step of output
	Update_Maps();
    
	tblfile = dump2tbl(tblfile, name, start_time);
	sum_name = PGetS(PARAM_REQ, taxon, classname, "summary_filename", NULL);
	sumtblfile = DumpSummary2tbl(sumtblfile, sum_name, start_time);
    
	age_name = PGetS(PARAM_REQ, taxon, classname, "age_filename", NULL);
	agetblfile = DumpAges2tbl(agetblfile, age_name, start_time);
    
	if(netcdf_output)
		init_netcdf(name);
    
	if(tbl) delete tbl;
	return;
}

/*----	   void Urban::init_arrays()
 * To create and initialise data structures
 */
void Urban::init_arrays()
{
	char key[256];
	int i = 0, j = 0, k = 0;
	int sid = 0, uid = 0;
	int ncount = 0;
	char *szename = 0;
    
	if(NumAccommodation) Free(NumAccommodation);
	NumAccommodation = (double *)Calloc(num_BuildingType,sizeof(double));
	if(!NumAccommodation) abort();
    
	if(tot_struct_vacancy) Free(tot_struct_vacancy);
	tot_struct_vacancy = (double **)Calloc(memory_period+2,sizeof(double *));
	if(!tot_struct_vacancy) abort();
    
	for(i = 0; i<memory_period+2; i++){
		if(tot_struct_vacancy[i]) Free(tot_struct_vacancy[i]);
		tot_struct_vacancy[i] = (double *)Calloc(num_Landuse,sizeof(double));
		if(!tot_struct_vacancy[i]) abort();
	}
    
	if(site_coefft) Free(site_coefft);
	site_coefft = (double *)Calloc(num_Landuse,sizeof(double));
	if(!site_coefft) abort();
    
	if(tot_current_vacancy) Free(tot_current_vacancy);
	tot_current_vacancy = (double *)Calloc(num_Landuse,sizeof(double));
	if(!tot_current_vacancy) abort();
    
	if(vacancy_coefft) Free(vacancy_coefft);
	vacancy_coefft = (double *)Calloc(num_Landuse,sizeof(double));
	if(!vacancy_coefft) abort();
    
	if(Access_min_dist) Free(Access_min_dist);
	Access_min_dist = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Access_min_dist) abort();
    
	if(Access_enviro_zoning) Free(Access_enviro_zoning);
	Access_enviro_zoning = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Access_enviro_zoning) abort();
    
	if(Access_public_opinion) Free(Access_public_opinion);
	Access_public_opinion = (double **)Calloc(num_Landuse,sizeof(double *));
	if(!Access_public_opinion) abort();
    
	if(Access_council_zoning) Free(Access_council_zoning);
	Access_council_zoning = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Access_council_zoning) abort();
    
	if(act_amt_per_head) Free(act_amt_per_head);
	act_amt_per_head = (double **)Calloc(num_Landuse,sizeof(double *));
	if(!act_amt_per_head) abort();
    
	if(pref_amt_per_head) Free(pref_amt_per_head);
	pref_amt_per_head = (double **)Calloc(num_Landuse,sizeof(double *));
	if(!pref_amt_per_head) abort();
    
	for(i = 0; i<num_Landuse; i++){
		Access_min_dist[i] = DBL_MAX;
		Access_enviro_zoning[i] = 0.0;;
		Access_council_zoning[i] = 0.0;
        
		if(Access_public_opinion[i]) Free(Access_public_opinion[i]);
		Access_public_opinion[i] = (double *)Calloc(num_Incomes,sizeof(double));
		if(!Access_public_opinion[i]) abort();
        
		if(act_amt_per_head[i]) Free(act_amt_per_head[i]);
		act_amt_per_head[i] = (double *)Calloc(num_Incomes,sizeof(double));
		if(!act_amt_per_head[i]) abort();
        
		if(pref_amt_per_head[i]) Free(pref_amt_per_head[i]);
		pref_amt_per_head[i] = (double *)Calloc(num_Incomes,sizeof(double));
		if(!pref_amt_per_head[i]) abort();
        
		for(j=0; j<num_Incomes; j++){
			Access_public_opinion[i][j] = 0.0;
			act_amt_per_head[i][j] = 0.0;
		}
	}
    
	// Utilities and sectors parameters
	if(Compulsory_Bury_Rate) Free (Compulsory_Bury_Rate);
	Compulsory_Bury_Rate = (double *)Calloc(num_Utilities,sizeof(double));
	if(!Compulsory_Bury_Rate) abort();
    
	if(Personal_Utility_Use_Rate) Free (Personal_Utility_Use_Rate);
	Personal_Utility_Use_Rate = (double **)Calloc(num_Utilities,sizeof(double *));
	if(!Personal_Utility_Use_Rate) abort();
    
	if(Personal_Recycle_Rate) Free (Personal_Recycle_Rate);
	Personal_Recycle_Rate = (double **)Calloc(num_Utilities,sizeof(double *));
	if(!Personal_Recycle_Rate) abort();
    
	if(MaxSectorValue) Free(MaxSectorValue);
	MaxSectorValue = (double *)Calloc(num_Sectors,sizeof(double));
	if(!MaxSectorValue) abort();
    
	if(max_job_rating) Free(max_job_rating);
	max_job_rating = (double *)Calloc(num_Sectors,sizeof(double));
	if(!max_job_rating) abort();
    
	if(Sector_Utility_Use_Rate) Free (Sector_Utility_Use_Rate);
	Sector_Utility_Use_Rate = (double **)Calloc(num_Sectors,sizeof(double *));
	if(!Sector_Utility_Use_Rate) abort();
    
	if(Sector_Recycle_Rate) Free (Sector_Recycle_Rate);
	Sector_Recycle_Rate = (double **)Calloc(num_Sectors,sizeof(double *));
	if(!Sector_Recycle_Rate) abort();
    
	if(Sectors) Free(Sectors);
	Sectors = (SectorInfo *)Calloc(num_Sectors,sizeof(SectorInfo));
	if(!Sectors) abort();
    
	if (SectorNames)
		Free(SectorNames);
	SectorNames = PGetNodes(taxon, classname, "Sectors", NULL);
	if (!SectorNames)
		fatal(1, "no Sectors types to evaluate for %s", name);
	for (ncount = 0; SectorNames[ncount]; ncount++);
	if(ncount != num_Sectors)
		fatal(1,"Mismatch in Sectors listed (%d) and needed for %s (%d)", ncount, name, num_Sectors);
    
	avg_growth_rate = 0.0;
	for(j=0; j<num_Sectors; j++){
		sid = Get_Sector_ID(SectorNames[j]);
		if(sid < -1)
			fatal(1,"Couldn't match sector %s for %s", SectorNames[j], name);
		if(Sector_Utility_Use_Rate[j]) Free (Sector_Utility_Use_Rate[j]);
		Sector_Utility_Use_Rate[j] = (double *)Calloc(num_Sectors,sizeof(double));
		if(!Sector_Utility_Use_Rate[j]) abort();
        
		if(Sector_Recycle_Rate[j]) Free (Sector_Recycle_Rate[j]);
		Sector_Recycle_Rate[j] = (double *)Calloc(num_Sectors,sizeof(double));
		if(!Sector_Recycle_Rate[j]) abort();
        
		Sectors[sid].growth_rate = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "GrowthRate", NULL);
		Sectors[sid].wage_rate = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "BaseWageRate", NULL);
		Sectors[sid].employ_current_level = PGetI(1|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "InitNumJob", NULL);
		Sectors[sid].overload_scalar= PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "OverloadScalar", NULL);
		Sectors[sid].job_adds = 0.0;
		Sectors[sid].housed = 0.0;
		Sectors[sid].immigrants = 0.0;
		Sectors[sid].tot_skilled = 0.0;
		Sectors[sid].employ_redundancy = 0.0;
		Sectors[sid].employ_need = 0.0;
		Sectors[sid].employ_spare = 0.0;
		Sectors[sid].booked_employ_current_level = Sectors[sid].employ_current_level;
		Sectors[sid].wages = 0.0;
		Sectors[sid].tot_jobs_avail = 0.0;
		Sectors[sid].tot_production = 0.0;
		Sectors[sid].tot_costs = 0.0;
        
		max_job_rating[j] = 0.0;
		avg_growth_rate += Sectors[sid].growth_rate;
        
		// Create initial unemplyment market, if need to will realloc in the future
		Sectors[j].max_Unemployment_Market = 1;
		Sectors[j].num_Unemployment_Market = 1;
		if(Sectors[j].UnEmploymentMarket) Free(Sectors[j].UnEmploymentMarket);
		Sectors[j].UnEmploymentMarket = (UnEmployInfo *)Calloc(Sectors[j].max_Unemployment_Market,sizeof(UnEmployInfo));
		if(!Sectors[j].UnEmploymentMarket) abort();
        
		for(i = 0; i<Sectors[j].max_Unemployment_Market; i++){
			Sectors[j].UnEmploymentMarket[i].home_r = -1;
			Sectors[j].UnEmploymentMarket[i].home_c = -1;
			Sectors[j].UnEmploymentMarket[i].nh = -1;
			Sectors[j].UnEmploymentMarket[i].np = -1;
		}
        
	}
	avg_growth_rate /= ((double)(num_Sectors));
    
	if (LandUseNames)
		Free(LandUseNames);
	LandUseNames = PGetNodes(taxon, classname, "LandUses", NULL);
	if (!LandUseNames)
		fatal(1, "no land use types to evaluate for %s", name);
	for (ncount = 0; LandUseNames[ncount]; ncount++);
	if(ncount != num_Landuse)
		fatal(1,"Mismatch in land uses listed and needed for %s", name);
    
	if (UtilNames)
		Free(UtilNames);
	UtilNames = PGetNodes(taxon, classname, "Utilities", NULL);
	if (!UtilNames)
		fatal(1, "no subUtilions types to evaluate for %s", name);
	for (ncount = 0; UtilNames[ncount]; ncount++);
	if(ncount != num_Utilities)
		fatal(1,"Mismatch in utilities listed and needed for %s", name);
    
	for(i=0; i<num_Utilities; i++){
		if(Personal_Utility_Use_Rate[i]) Free(Personal_Utility_Use_Rate[i]);
		Personal_Utility_Use_Rate[i] = (double *)Calloc(num_Incomes,sizeof(double));
		if(!Personal_Utility_Use_Rate[i]) abort();
        
		if(Personal_Recycle_Rate[i]) Free(Personal_Recycle_Rate[i]);
		Personal_Recycle_Rate[i] = (double *)Calloc(num_Incomes,sizeof(double));
		if(!Personal_Recycle_Rate[i]) abort();
        
	}
    
	for(i=0; i<num_Utilities; i++){
		uid = Get_Util_ID(UtilNames[i]);
		if(uid < -1)
			fatal(1,"Couldn't match utility %s for %s", UtilNames[i], name);
		Compulsory_Bury_Rate[uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Utilities", UtilNames[i], "DumpRate", NULL);
        
		Personal_Utility_Use_Rate[uid][low_id] = PGetN(PARAM_REQ, taxon, classname, "Utilities", UtilNames[i], "IncomeLevel", "Low", "ResidentialUseRate", NULL);
		Personal_Utility_Use_Rate[uid][med_id] = PGetN(PARAM_REQ, taxon, classname, "Utilities", UtilNames[i], "IncomeLevel", "Medium", "ResidentialUseRate", NULL);
		Personal_Utility_Use_Rate[uid][high_id] = PGetN(PARAM_REQ, taxon, classname, "Utilities", UtilNames[i], "IncomeLevel", "High", "ResidentialUseRate", NULL);
        
		Personal_Recycle_Rate[uid][low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Utilities", UtilNames[i], "IncomeLevel", "Low", "RecycleRate", NULL);
		Personal_Recycle_Rate[uid][med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Utilities", UtilNames[i], "IncomeLevel", "Medium", "RecycleRate", NULL);
		Personal_Recycle_Rate[uid][high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Utilities", UtilNames[i], "IncomeLevel", "High", "RecycleRate", NULL);
	}
    
	// Income based parameters
	if(max_home_rating) Free(max_home_rating);
	max_home_rating = (double *)Calloc(num_Incomes,sizeof(double));
	if(!max_home_rating) abort();
    
	if(max_family_rating) Free(max_family_rating);
	max_family_rating = (double *)Calloc(num_Incomes,sizeof(double));
	if(!max_family_rating) abort();
    
	if(typical_income_profile) Free(typical_income_profile);
	typical_income_profile = (double **)Calloc(num_Sectors,sizeof(double*));
	if(!typical_income_profile) abort();
    
	for(j=0; j<num_Sectors; j++){
		if(typical_income_profile[j]) Free(typical_income_profile[j]);
		typical_income_profile[j] = (double *)Calloc(num_Incomes,sizeof(double));
		if(!typical_income_profile[j]) abort();
	}
    
	if(pref_residential_density) Free(pref_residential_density);
	pref_residential_density = (double *)Calloc(num_Incomes,sizeof(double));
	if(!pref_residential_density) abort();
    
	if(NewIncomeType) Free(NewIncomeType);
	NewIncomeType = (int **)Calloc(num_Incomes,sizeof(int *));
	if(!NewIncomeType) abort();
    
	if(snob_scalar) Free(snob_scalar);
	snob_scalar = (double *)Calloc(num_Incomes,sizeof(double));
	if(!snob_scalar) abort();
    
	if(income_counter) Free(income_counter);
	income_counter = (double *)Calloc(num_Incomes,sizeof(double));
	if(!income_counter) abort();
    
	if(IncomeThreshold) Free(IncomeThreshold);
	IncomeThreshold = (double *)Calloc(num_Incomes,sizeof(double));
	if(!IncomeThreshold) abort();
    
	if(potential_employ) Free(potential_employ);
	potential_employ = (double *)Calloc(num_Incomes,sizeof(double));
	if(!potential_employ) abort();
    
	if(Access_employdist) Free(Access_employdist);
	Access_employdist = (double *)Calloc(num_Incomes,sizeof(double));
	if(!Access_employdist) abort();
    
	if(income_pref){
		for(j=0; j<num_Incomes; j++){
			for(i=0; i<max_zoning_dist; i++){
				if(income_pref[j][i]) Free(income_pref[j][i]);
			}
		}
		Free(income_pref);
	}
	income_pref = (double ***)Calloc(num_Incomes,sizeof(double **));
	if(!income_pref) abort();
    
	for(j=0; j<num_Incomes; j++){
		potential_employ[j] = 0.0;
		Access_employdist[j] = 0.0;
		max_home_rating[j] = 0.0;
		max_family_rating[j] = 0.0;
        
		if(NewIncomeType[j]) Free(NewIncomeType[j]);
		NewIncomeType[j] = (int *)Calloc(num_income_sets,sizeof(int));
		if(!NewIncomeType[j]) abort();
        
		if(income_pref[j]) Free(income_pref[j]);
		income_pref[j] = (double **)Calloc(max_zoning_dist,sizeof(double *));
		if(!income_pref[j]) abort();
        
		for(i=0; i<max_zoning_dist; i++){
			if(income_pref[j][i]) Free(income_pref[j][i]);
			income_pref[j][i] = (double *)Calloc(num_vote_subtype,sizeof(double));
			if(!income_pref[j][i]) abort();
		}
        
	}
    
	/* Load the utility use parameters from a tbl file - first open the input tbl file */
	char *secfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "Utilities", "UtilRate_file", NULL);
	MTBL *SUFile = new MTBL(secfile);
	if (!SUFile){
		fatal(1, "Failed to read-in %s", secfile);
	}
	char **SUCol = SUFile->GetCColumn(SUFile->GetColumnNum("SectorType"));
    
	for(i=0; i<num_Utilities; i++){
		uid = Get_Util_ID(UtilNames[i]);
		if(uid < -1)
			fatal(1,"Couldn't match utility %s for %s", UtilNames[i], name);
		int suindx = SUFile->GetColumnNum(UtilNames[i]);
		double *suweights = SUFile->GetFColumn(suindx);
		for(j=0; j<num_Sectors; j++){
			sid = Get_Sector_ID(SectorNames[j]);
			if(sid < -1)
				fatal(1,"Couldn't match sector %s for %s", SectorNames[j], name);
			int suindex = GetURowIndex(num_Sectors, SectorNames[j], SUCol);
			Sector_Utility_Use_Rate[sid][uid] = suweights[suindex];
			Sector_Recycle_Rate[sid][uid] = suweights[suindex];
		}
	}
    
	delete SUFile;
    
	for(j=0; j<num_Sectors; j++){
		sid = Get_Sector_ID(SectorNames[j]);
		if(sid < -1)
			fatal(1,"Couldn't match sector %s for %s", SectorNames[j], name);
		typical_income_profile[sid][low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "PropLowIncome", NULL);
		typical_income_profile[sid][med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "PropMedIncome", NULL);
		typical_income_profile[sid][high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "PropHighIncome", NULL);
        
		if(sid == homeduties_id){
			probab_stay_home_mum = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "ProbabStayHomeInfant", NULL);
			probab_stay_home_schoolchildren = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "ProbabStayHomeChild", NULL);
			probab_stay_home_always = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[j], "ProbabStayHomeAlways", NULL);
		}
        
	}
    
	IncomeThreshold[low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "Low", "IncomeThreshold", NULL);
	IncomeThreshold[med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "Medium", "IncomeThreshold", NULL);
	IncomeThreshold[high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "High", "IncomeThreshold", NULL);
    
	snob_scalar[low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "Low", "SnobScalar", NULL);
	snob_scalar[med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "Medium", "SnobScalar", NULL);
	snob_scalar[high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "High", "SnobScalar", NULL);
    
	pref_residential_density[low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "Low", "PrefResidentialDensity", NULL);
	pref_residential_density[med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "Medium", "PrefResidentialDensity", NULL);
	pref_residential_density[high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "IncomeClass", "High", "PrefResidentialDensity", NULL);
    
	double wage_var = 2.0 * prop_wage_var;
	for(j=0; j<num_Incomes; j++){
		for(i=0; i<num_income_sets; i++){
			NewIncomeType[j][i] = IncomeThreshold[j] * ( 1.0 - prop_wage_var + wage_var * kernel->urnd());
		}
	}
    
	// Zoning preferences
	if(council_pref){
		for(j=0; j<max_zoning_dist; j++){
			if(council_pref[j]) Free(council_pref[j]);
		}
		Free(council_pref);
	}
	council_pref = (double **)Calloc(max_zoning_dist,sizeof(double *));
	if(!council_pref) abort();
    
	if(enviro_pref){
		for(j=0; j<max_zoning_dist; j++){
			if(enviro_pref[j]) Free(enviro_pref[j]);
		}
		Free(enviro_pref);
	}
	enviro_pref = (double **)Calloc(max_zoning_dist,sizeof(double *));
	if(!enviro_pref) abort();
    
	/* Load the voting parameters from a tbl file - first open the input tbl file */
	char *vfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "Voting", "Distance_Prefs_tbl", NULL);
	MTBL *VoteFile = new MTBL(vfile);
	if (!VoteFile){
		fatal(1, "Failed to read-in %s", vfile);
	}
	//char **RVCol = VoteFile->GetFColumn(VoteFile->GetColumnNum("VoteDistance"));
    
	for(j=0; j<max_zoning_dist; j++){
		if(council_pref[j]) Free(council_pref[j]);
		council_pref[j] = (double *)Calloc(num_vote_subtype,sizeof(double));
		if(!council_pref[j]) abort();
		if(enviro_pref[j]) Free(enviro_pref[j]);
		enviro_pref[j] = (double *)Calloc(num_vote_subtype,sizeof(double));
		if(!enviro_pref[j]) abort();
	}
    
	for(i=0; i<num_vote_type; i++){
		char *voteName = GetVoteName(i);
		if(i < council_id){
			for(int vs=0; vs<num_vote_subtype; vs++){
				char *subVoteName = GetSubVoteName(vs);
				snprintf(key,256,"%s-%s",voteName,subVoteName);
				int vindx = VoteFile->GetColumnNum(key);
				double *vweights = VoteFile->GetFColumn(vindx);
				for(j=0; j<max_zoning_dist; j++){
					income_pref[i][j][vs] = vweights[j];
				}
				Free(subVoteName);
			}
		} else{
			for(int vs=0; vs<num_vote_subtype; vs++){
				char *subVoteName = GetSubVoteName(vs);
				snprintf(key,256,"%s-%s",voteName,subVoteName);
				int vindx = VoteFile->GetColumnNum(key);
				double *vweights = VoteFile->GetFColumn(vindx);
				for(j=0; j<max_zoning_dist; j++){
					if(i < enviro_id)
						council_pref[j][vs] = vweights[j];
					else
						enviro_pref[j][vs] = vweights[j];
				}
				Free(subVoteName);
			}
		}
		Free(voteName);
	}
	delete VoteFile;
    
	// Age based parameters
	if(Mortality_Rate) Free(Mortality_Rate);
	Mortality_Rate = (double **)Calloc(max_life, sizeof(double*));  // Track up to centenarians
	if(!Mortality_Rate) abort();
    
	if(Divorce_Rate) Free(Divorce_Rate);
	Divorce_Rate = (double *)Calloc(max_life, sizeof(double));  // Track up to centenarians
	if(!Divorce_Rate) abort();
    
	if(Share_Turnover_Rate) Free(Share_Turnover_Rate);
	Share_Turnover_Rate = (double *)Calloc(max_life, sizeof(double));  // Track up to centenarians
	if(!Share_Turnover_Rate) abort();
    
	if(Grown_Leave_Rate) Free(Grown_Leave_Rate);
	Grown_Leave_Rate = (double *)Calloc(max_life, sizeof(double));  // Track up to centenarians
	if(!Grown_Leave_Rate) abort();
    
	if(Marriage_Rate) Free(Marriage_Rate);
	Marriage_Rate = (double *)Calloc(max_life, sizeof(double));  // Track up to centenarians
	if(!Marriage_Rate) abort();
    
	if(Marrying_Exit_Rate) Free(Marrying_Exit_Rate);
	Marrying_Exit_Rate = (double *)Calloc(max_life, sizeof(double));  // Track up to centenarians
	if(!Marrying_Exit_Rate) abort();
    
	if(Uni_Exit_Rate) Free(Uni_Exit_Rate);
	Uni_Exit_Rate = (double *)Calloc(max_life, sizeof(double));  // Track up to centenarians
	if(!Uni_Exit_Rate) abort();
    
	int max_decade = ceil(max_life/10)+1;
	if(cum_age_distrib){
		for(i=0; i<max_decade; i++){
			if(cum_age_distrib[i]) Free(cum_age_distrib[i]);
		}
		Free(cum_age_distrib);
	}
	cum_age_distrib = (double **)Calloc(max_decade, sizeof(double *));
	if(!cum_age_distrib) abort();
	for(i=0; i<max_decade; i++){
		cum_age_distrib[i] = (double *)Calloc(2, sizeof(double));
		if(!cum_age_distrib[i]) abort();
		cum_age_distrib[i][female_id] = 0.0;
		cum_age_distrib[i][male_id] = 0.0;
	}
    
	if(output_cum_age_distrib){
		for(i=0; i<max_decade; i++){
			if(output_cum_age_distrib[i]) Free(output_cum_age_distrib[i]);
		}
		Free(output_cum_age_distrib);
	}
	output_cum_age_distrib = (double **)Calloc(max_decade, sizeof(double *));
	if(!output_cum_age_distrib) abort();
	for(i=0; i<max_decade; i++){
		output_cum_age_distrib[i] = (double *)Calloc(2, sizeof(double));
		if(!output_cum_age_distrib[i]) abort();
		output_cum_age_distrib[i][female_id] = 0.0;
		output_cum_age_distrib[i][male_id] = 0.0;
	}
    
	if(cum_age_mature) Free(cum_age_mature);
	cum_age_mature = (double *)Calloc(2,sizeof(double));
	if(!cum_age_mature) abort();
    
	if(cum_age_menopause) Free(cum_age_menopause);
	cum_age_menopause = (double *)Calloc(2,sizeof(double));
	if(!cum_age_menopause) abort();
    
	if(cum_age_retire)	Free(cum_age_retire);
	cum_age_retire = (double *)Calloc(2,sizeof(double));
	if(!cum_age_retire) abort();
    
	int decade = 0;
	for(i=0; i<max_life; i++){
		if(Mortality_Rate[i]) Free (Mortality_Rate[i]);
		Mortality_Rate[i] = (double *)Calloc(2,sizeof(double));
		if(!Mortality_Rate[i]) abort();
        
		decade = floor(i/10);
		switch(decade){
			case 0: // Child
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Child", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Child", "Male", NULL);
				Marriage_Rate[i] = 0.0;
				Divorce_Rate[i] = 0.0;
				Marrying_Exit_Rate[i] = 0.0;
				Uni_Exit_Rate[i] = 0.0;
				Share_Turnover_Rate[i] = 0.0;
				Grown_Leave_Rate[i] = 0.0;
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Child", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Child", NULL);
				break;
			case 1: // Teen
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Teen", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Teen", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Teen", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Teen", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Teen", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Teen", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Teen", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Teen", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Teen", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Teen", NULL);
				break;
			case 2: // Twenties
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Twenties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Twenties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Twenties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Twenties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Twenties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Twenties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Twenties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Twenties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Twenties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Twenties", NULL);
				break;
			case 3: // Thirty something
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Thirties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Thirties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Thirties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Thirties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Thirties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Thirties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Thirties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Thirties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Thirties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Thirties", NULL);
				break;
			case 4: // Forties
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Forties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Forties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Forties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Forties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Forties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Forties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Forties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Forties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Forties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Forties", NULL);
				break;
			case 5: // Fifties
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Fifties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Fifties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Fifties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Fifties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Fifties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Fifties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Fifties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Fifties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Fifties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Fifties", NULL);
				break;
			case 6: // Sixties
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Sixties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Sixties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Sixties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Sixties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Sixties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Sixties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Sixties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Sixties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Sixties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Sixties", NULL);
				break;
			case 7: // Seventies
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Seventies", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Seventies", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Seventies", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Seventies", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Seventies", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Seventies", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Seventies", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Seventies", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Seventies", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Seventies", NULL);
				break;
			case 8: // Eighties
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Eighties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Eighties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Eighties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Eighties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Eighties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Eighties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Eighties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Eighties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Eighties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Eighties", NULL);
				break;
			case 9: // Nineties
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Nineties", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Nineties", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Nineties", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Nineties", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Nineties", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Nineties", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Nineties", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Nineties", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Nineties", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Nineties", NULL);
				break;
			default:  // If 100+
				Mortality_Rate[i][0] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Centenarian", "Female", NULL);
				Mortality_Rate[i][1] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Mortality", "Centenarian", "Male", NULL);
				Marriage_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Marriage", "Centenarian", NULL);
				Divorce_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Divorce", "Centenarian", NULL);
				Marrying_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForLove", "Centenarian", NULL);
				Uni_Exit_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "Emigrate", "ForEducation", "Centenarian", NULL);
				Share_Turnover_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "ShareHouseTurnover", "Centenarian", NULL);
				Grown_Leave_Rate[i] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "AdultChildFledge", "Centenarian", NULL);
				cum_age_distrib[decade][female_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Female", "Centenarian", NULL);
				cum_age_distrib[decade][male_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Demography", "InitialAgeDistrib", "Male", "Centenarian", NULL);
				break;
		}
	}
	// Check the distributions add to 1.0
	double sum = 0.0;
	for(k=0; k<2; k++){
		sum = 0.0;
		for(i=0; i<max_decade; i++){
			sum += cum_age_distrib[i][k];
		}
		if(sum != 1.0){
			warning("Sum of cumulative age distribution for %s sex: %d is not equal to 1.0 (%f) so rescaling\n", name, k, sum);
			for(i=0; i<max_decade; i++){
				cum_age_distrib[i][k] /= sum;
			}
		}
	}
    
	// Calculate summary cumulative distributions
	int decade_mature = ceil(age_mature/10);
	int decade_menopause = ceil(age_max_reprod/10);
	int decade_retire = ceil(age_retirement/10);
	for(i=0; i<max_decade; i++){
		for(k=0; k<2; k++){
			if(i < decade_mature)
				cum_age_mature[k] += cum_age_distrib[i][k];
			if(i < decade_menopause)
				cum_age_menopause[k] += cum_age_distrib[i][k];
			if(i < decade_retire)
				cum_age_retire[k] += cum_age_distrib[i][k];
		}
	}
    
	// Related to building type
	if(Building_Life) Free(Building_Life);
	Building_Life = (double *)Calloc(num_BuildingType,sizeof(double));
	if(!Building_Life) abort();
    
	if(Building_Strength) Free(Building_Strength);
	Building_Strength = (double *)Calloc(num_BuildingType,sizeof(double));
	if(!Building_Strength) abort();
    
	if(Building_Pound) Free(Building_Pound);
	Building_Pound = (double *)Calloc(num_BuildingType,sizeof(double));
	if(!Building_Pound) abort();
    
	if(Renovation_Cost) Free(Renovation_Cost);
	Renovation_Cost = (double **)Calloc(num_BuildingType,sizeof(double *));
	if(!Renovation_Cost) abort();
    
	if(House_Switch_Rate) Free(House_Switch_Rate);
	House_Switch_Rate = (double **)Calloc(max_Family_Size+1,sizeof(double *));
	if(!House_Switch_Rate) abort();
    
	if(house_class) Free(house_class);
	house_class = (int **)Calloc(max_Family_Size+1,sizeof(int *));
	if(!house_class) abort();
    
	if(build_class) Free(build_class);
	build_class = (int **)Calloc(max_Family_Size+1,sizeof(int *));
	if(!build_class) abort();
    
	if(tot_avail_land) Free(tot_avail_land);
	tot_avail_land = (double *)Calloc((commerical_id - residential_dense_id), sizeof(double));
	if(!tot_avail_land) abort();
    
	for(k=0; k<max_Family_Size+1; k++){
		if(House_Switch_Rate[k]) Free(House_Switch_Rate[k]);
		House_Switch_Rate[k] = (double *)Calloc(num_BuildingType,sizeof(double));
		if(!House_Switch_Rate[k]) abort();
        
		if(house_class[k]) Free(house_class[k]);
		house_class[k] = (int *)Calloc(num_Landuse,sizeof(int));
		if(!house_class[k]) abort();
        
		if(build_class[k]) Free(build_class[k]);
		build_class[k] = (int *)Calloc(num_BuildingType,sizeof(int));
		if(!build_class[k]) abort();
	}
    
	for(i=0; i<num_BuildingType; i++){
		if(Renovation_Cost[i]) Free(Renovation_Cost[i]);
		Renovation_Cost[i] = (double *)Calloc(num_BuildingType,sizeof(double));
		if(!Renovation_Cost[i]) abort();
	}
    
	if (BuildName)
		Free(BuildName);
	BuildName = PGetNodes(taxon, classname, "Buildings", NULL);
	if (!BuildName)
		fatal(1, "no land use types to evaluate for %s", name);
	for (ncount = 0; BuildName[ncount]; ncount++);
	if(ncount != num_BuildingType)
		fatal(1,"Mismatch in build types (%d) listed and needed (%d) for %s", ncount, num_BuildingType, name);
    
	/* Load the renovation parameters from a tbl file - first open the input tbl file */
	char *cfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "Buildings", "Renovation_Costs_tbl", NULL);
	MTBL *CostFile = new MTBL(cfile);
	if (!CostFile){
		fatal(1, "Failed to read-in %s", cfile);
	}
	char **RecieveCol = CostFile->GetCColumn(CostFile->GetColumnNum("NewType"));
    
	for(i=0; i<num_BuildingType; i++){
		uid = Get_Build_ID(BuildName[i]);
		if(uid < -1)
			fatal(1,"Couldn't match building type %s for %s", BuildName[i], name);
		int cindx = CostFile->GetColumnNum(BuildName[i]);
		double *weights = CostFile->GetFColumn(cindx);
		for(j=0; j<num_BuildingType; j++){
			sid = Get_Build_ID(BuildName[j]);
			if(sid < -1)
				fatal(1,"Couldn't match building type %s for %s", BuildName[j], name);
			int rindex = GetURowIndex(num_BuildingType, BuildName[j], RecieveCol);
			Renovation_Cost[uid][sid] = weights[rindex];
		}
		// Building Parameters
		Building_Life[uid] = PGetN(PARAM_REQ, taxon, classname, "Buildings", BuildName[i], "Lifetime", NULL);
		Building_Strength[uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Buildings", BuildName[i], "Strength", NULL);
		Building_Pound[uid] = 0.0;
        
		// Housing parameters
		for(k=0; k<max_Family_Size; k++){
			if(uid<backpackers_id){
				// Residential - can also camp or be in caravans as a residence
				if(k < 3) szename = "small";
				else if(k > 5) szename = "large";
				else szename = "average";
                
				House_Switch_Rate[k][uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Buildings", BuildName[i], "FamilySize", szename, "MovingRate", NULL);
				build_class[k][uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Buildings", BuildName[i], "FamilySize", szename, "ReclassBuilding", NULL);
			} else {
				House_Switch_Rate[k][uid] = 0.0;
				build_class[k][uid] = -1;
			}
		}
	}
    
	delete CostFile;
    
	if(num_build_type) Free(num_build_type);
	num_build_type = (int *)Calloc(num_Landuse,sizeof(int));
	if(!num_build_type) abort();
    
	if(build_types){
		for(i=0; i<num_Landuse; i++)
			if(build_types[i]) Free(build_types[i]);
		Free(build_types);
	}
	build_types = (int **)Calloc(num_Landuse,sizeof(int *));
	if(!build_types) abort();
    
	if(num_job_type) Free(num_job_type);
	num_job_type = (int *)Calloc(num_Landuse,sizeof(int));
	if(!num_job_type) abort();
    
	if(job_types){
		for(i=0; i<num_Landuse; i++)
			if(job_types[i]) Free(job_types[i]);
		Free(job_types);
	}
	job_types = (int **)Calloc(num_Landuse,sizeof(int *));
	if(!job_types) abort();
    
	if(OverallZoning) Free(OverallZoning);
	OverallZoning = (ZoningScheme *)Calloc(num_Landuse,sizeof(ZoningScheme));
	if(!OverallZoning) abort();
    
	/* Load the development parameters from a tbl file - first open the input tbl file */
	char *bdfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "LandUses", "Build_Type_tbl", NULL);
	MTBL *BuildFile = new MTBL(bdfile);
	if (!BuildFile){
		fatal(1, "Failed to read-in %s", bdfile);
	}
	double *RBCol = BuildFile->GetFColumn(BuildFile->GetColumnNum("BuildEntry"));
    
	/* Load the jobs parameters from a tbl file - first open the input tbl file */
	char *jbfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "LandUses", "JobTypes_tbl", NULL);
	MTBL *JobFile = new MTBL(jbfile);
	if (!JobFile){
		fatal(1, "Failed to read-in %s", jbfile);
	}
	double *RJBCol = JobFile->GetFColumn(JobFile->GetColumnNum("JobEntry"));
    
	double jid = 0;
	for(i=0; i<num_Landuse; i++){
		if(build_types[i]) Free(build_types[i]);
		build_types[i] = (int *)Calloc(num_BuildingType,sizeof(int));
		if(!build_types[i]) abort();
        
		if(job_types[i]) Free(job_types[i]);
		job_types[i] = (int *)Calloc(num_Sectors,sizeof(int));
		if(!job_types[i]) abort();
	}
    
	for(i=0; i<num_Landuse; i++){
		uid = Get_Land_ID(LandUseNames[i]);
		if(uid < -1)
			fatal(1,"Couldn't match land use %s for %s", LandUseNames[i], name);
        
		int bdindx = BuildFile->GetColumnNum(LandUseNames[i]);
		double *bdweights = BuildFile->GetFColumn(bdindx);
		for(j=0; j<num_BuildingType; j++){
			jid = (double)(j);
			int bdindex = GetUDRowIndex(num_BuildingType, jid, RBCol);
			build_types[uid][j] = bdweights[bdindex];
		}
        
		int jbindx = JobFile->GetColumnNum(LandUseNames[i]);
		double *jbweights = JobFile->GetFColumn(jbindx);
		for(j=0; j<num_Sectors; j++){
			jid = (double)(j);
			int jbindex = GetUDRowIndex(num_Sectors, jid, RJBCol);
			job_types[uid][j] = jbweights[jbindex];
		}
        
		if((uid > sewagepipes_id) && (uid < commerical_id)){
			for(k=0; k<max_Family_Size; k++){
				if(k < 3) szename = "small";
				else if(k > 5) szename = "large";
				else szename = "average";
				// Residential
				house_class[k][uid] = PGetI(1|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[i], "ReclassHousingDensity", szename, NULL);
			}
		} else {
			for(k=0; k<max_Family_Size; k++){
				house_class[k][uid] = -1;
			}
		}
		num_build_type[uid] = PGetI(1, taxon, classname, "LandUses", LandUseNames[i], "NumBuildingTypes", NULL);
		num_job_type[uid] = PGetI(1, taxon, classname, "LandUses", LandUseNames[i], "NumJobTypes", NULL);
		site_coefft[uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[i], "SiteCoefficient", NULL);
        
		//printf("%s loading site_coefft for %s, value = %e\n", name, LandUseNames[i], site_coefft[uid]);
        
		OverallZoning[uid].desired_amt = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[i], "DesiredAmount", NULL);
		OverallZoning[uid].density_allowed = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[i], "MaxDensityAllowed", NULL);
		OverallZoning[uid].current_amt = 0.0; // Filled in once the grid land_parcels is loaded
        
		// These aren't really used
		OverallZoning[uid].interim_amt = 0;
		OverallZoning[uid].council_amt = 0;
		OverallZoning[uid].council_rating = 0.0;
		OverallZoning[uid].enviro_rating = 0.0;
        
		// Randall: Changed the sense of the test to only free if it *was* pointing to something, rather than only freeing a null pointer
		if(OverallZoning[uid].public_rating) Free(OverallZoning[uid].public_rating);
		OverallZoning[uid].public_rating = (double *)Calloc(num_Incomes,sizeof(double));
		if(!OverallZoning[uid].public_rating) abort();
		for(k=0; k<num_Incomes; k++){
			OverallZoning[uid].public_rating[k] = 0.0; // Note really using this but initialising the vector just in case
		}
        
		// Now read in from tbl file
		//pref_amt_per_head[uid][med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "PreferredAmounts", LandUseNames[i], "IncomeClass", "Medium", NULL);
		//pref_amt_per_head[uid][high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Voting", "PreferredAmounts", LandUseNames[i], "IncomeClass", "High", NULL);
        
		for(j = 0; j<memory_period+2; j++){
			tot_struct_vacancy[j][uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[i], "Vacancies", "DefaultRate", NULL);
		}
		vacancy_coefft[uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[i], "Vacancies", "Coefficient", NULL);
		tot_current_vacancy[uid] = 0.0;
	}
    
	delete BuildFile;
	delete JobFile;
    
	/* Load the voting parameters from a tbl file - first open the input tbl file */
	char *vvfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "Voting", "PreferredAmounts_tbl", NULL);
	MTBL *VVoteFile = new MTBL(vvfile);
	if (!VVoteFile){
		fatal(1, "Failed to read-in %s", vvfile);
	}
	char **RVVCol = VVoteFile->GetCColumn(VVoteFile->GetColumnNum("LandUseType"));
    
	if (IncomeNames)
		Free(IncomeNames);
	IncomeNames = PGetNodes(taxon, classname, "Utilities", UtilNames[0], "IncomeLevel", NULL);
	if (!IncomeNames)
		fatal(1, "no income types to evaluate for %s", name);
	for (ncount = 0; IncomeNames[ncount]; ncount++);
	if(ncount != num_Incomes)
		fatal(1,"Mismatch in incomes listed and needed for %s", name);
    
	for(j=0; j<num_Incomes; j++){
		int iid = Get_Income_ID(IncomeNames[j]);
		if(iid < -1)
			fatal(1,"Couldn't match income %s for %s", IncomeNames[j], name);
		int vindx = VVoteFile->GetColumnNum(IncomeNames[j]);
		double *vweights = VVoteFile->GetFColumn(vindx);
		for(i=0; i<num_Landuse; i++){
			uid = Get_Land_ID(LandUseNames[i]);
			if(uid < -1)
				fatal(1,"Couldn't match land use %s for %s", LandUseNames[i], name);
			int vindex = GetURowIndex(num_Landuse, LandUseNames[i], RVVCol);
			pref_amt_per_head[uid][iid] = vweights[vindex];
		}
	}
    
	delete VVoteFile;
    
	if(Job_Turnover_Rate) Free(Job_Turnover_Rate);
	Job_Turnover_Rate = (double *)Calloc(num_Sectors,sizeof(double));
	if(!Job_Turnover_Rate) abort();
    
	if(Production_Rates) Free(Production_Rates);
	Production_Rates = (double *)Calloc(num_Sectors,sizeof(double));
	if(!Production_Rates) abort();
    
	if(Cost_Rates) Free(Cost_Rates);
	Cost_Rates = (double *)Calloc(num_Sectors,sizeof(double));
	if(!Cost_Rates) abort();
    
	if(jobs_per_business) Free(jobs_per_business);
	jobs_per_business = (double *)Calloc(num_Sectors,sizeof(double));
	if(!jobs_per_business) abort();
    
	if(building_max_age) Free(building_max_age);
	building_max_age = (double *)Calloc(num_Sectors,sizeof(double));
	if(!building_max_age) abort();
    
	if(pref_density) Free(pref_density);
	pref_density = (double *)Calloc(num_Sectors,sizeof(double));
	if(!pref_density) abort();
    
	if(Access_minjob_dist) Free(Access_minjob_dist);
	Access_minjob_dist = (double *)Calloc(num_Sectors,sizeof(double));
	if(!Access_minjob_dist) abort();
    
	if(Access_business_dist) Free(Access_business_dist);
	Access_business_dist = (double *)Calloc(num_Sectors,sizeof(double));
	if(!Access_business_dist) abort();
    
	if(building_important) Free(building_important);
	building_important = (int *)Calloc(num_Sectors,sizeof(int));
	if(!building_important) abort();
    
	if(typical_business_profile) Free(typical_business_profile);
	typical_business_profile = (double **)Calloc(num_Sectors,sizeof(double *));
	if(!typical_business_profile) abort();
	for(i=0; i<num_Sectors; i++){
		if(typical_business_profile[i]) Free(typical_business_profile[i]);
		typical_business_profile[i] = (double *)Calloc(num_Sectors,sizeof(double));
		if(!typical_business_profile[i]) abort();
	}
	prop_IncomeUptake = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "AcceptRateHighIncomeJob", NULL);
    
	/* Load the business profiles from a tbl file - first open the input tbl file */
	char *bfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "Sectors", "BusinessProfile_tbl", NULL);
	MTBL *BAFile = new MTBL(bfile);
	if (!BAFile){
		fatal(1, "Failed to read-in %s", bfile);
	}
	char **RBACol = BAFile->GetCColumn(BAFile->GetColumnNum("NewType"));
    
	for(i=0; i<num_Sectors; i++){
		sid = Get_Sector_ID(SectorNames[i]);
		if(sid < -1)
			fatal(1,"Couldn't match sector %s for %s", SectorNames[i], name);
		jobs_per_business[sid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "JobsPerSector", NULL);
		building_max_age[sid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "BuildingMaxAge", NULL);
		pref_density[sid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "PrefferedDensity", NULL);
		Job_Turnover_Rate[sid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "JobsTurnoverRate", NULL);
		Production_Rates[sid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "ProductionRate", NULL);
		Cost_Rates[sid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "CostRate", NULL);
		building_important[sid] = PGetI(1|PARAM_NOU, taxon, classname, "Sectors", SectorNames[i], "BuildingImpt", NULL);
        
		Access_minjob_dist[sid] = 0;
		Access_business_dist[sid] = 0;
        
		int bindx = BAFile->GetColumnNum(SectorNames[i]);
		double *bweights = BAFile->GetFColumn(bindx);
		for(j=0; j<num_Sectors; j++){
			uid = Get_Sector_ID(SectorNames[j]);
			if(uid < -1)
				fatal(1,"Couldn't match sector %s for %s", SectorNames[j], name);
			int brindex = GetURowIndex(num_Sectors, SectorNames[j], RBACol);
			typical_business_profile[sid][uid] = bweights[brindex];
		}
	}
    
	delete BAFile;
    
	// num_LandUses
	if(LandUses) Free(LandUses);
	LandUses = (LandInfo *)Calloc(num_Landuse,sizeof(LandInfo));
	if(!LandUses) abort();
    
	if(Regs) Free(Regs);
	Regs = (RegInfo *)Calloc(num_Landuse,sizeof(RegInfo));
	if(!Regs) abort();
    
	if(take_mgmt_action) Free(take_mgmt_action);
	take_mgmt_action = (int *)Calloc(num_Landuse,sizeof(int));
	if(!take_mgmt_action) abort();
    
	if(dirty_cache) Free(dirty_cache);
	dirty_cache = (int *)Calloc(num_Landuse,sizeof(int));
	if(!dirty_cache) abort();
    
	if(LandAquistionPriority) Free(LandAquistionPriority);
	LandAquistionPriority = (int *)Calloc(num_Landuse,sizeof(int));
	if(!LandAquistionPriority) abort();
    
	if(Reg_Weights) Free(Reg_Weights);
	Reg_Weights = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Reg_Weights) abort();
    
	if(Reg_BaseWeights) Free(Reg_BaseWeights);
	Reg_BaseWeights = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Reg_BaseWeights) abort();
    
	if(pref_num_per_site) Free(pref_num_per_site);
	pref_num_per_site = (double *)Calloc(num_Landuse,sizeof(double));
	if(!pref_num_per_site) abort();
    
	if(Access_min_dist) Free(Access_min_dist);
	Access_min_dist = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Access_min_dist) abort();
    
	if(Access_min_transdist) Free(Access_min_transdist);
	Access_min_transdist = (double *)Calloc(num_Landuse,sizeof(double));
	if(!Access_min_transdist) abort();
    
	if(Major_Construction) Free(Major_Construction);
	Major_Construction = (double ***)Calloc(rows,sizeof(double**));
	if(!Major_Construction) abort();
    
	/* Load the match ups from tbl files - first open the input tbl files */
	char *sfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "LandUses", "SectorMatch_tbl", NULL);
	MTBL *SecFile = new MTBL(sfile);
	if (!SecFile){
		fatal(1, "Failed to read-in %s", sfile);
	}
	char **RSCol = SecFile->GetCColumn(SecFile->GetColumnNum("SectorType"));
	char *lfile = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "LandUses", "LandUseMatch_tbl", NULL);
	MTBL *LFile = new MTBL(lfile);
	if (!LFile){
		fatal(1, "Failed to read-in %s", lfile);
	}
	char **RLCol = LFile->GetCColumn(LFile->GetColumnNum("LandUseType"));
    
    
	for(j = 0; j<num_Landuse; j++){
		uid = Get_Land_ID(LandUseNames[j]);
		if(uid < -1)
			fatal(1,"Couldn't match land use %s for %s", LandUseNames[j], name);
		pref_num_per_site[uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "PrefNumPerSite", NULL);
		LandAquistionPriority[uid] = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "ForcedAquisitionOrder", NULL);
		Reg_BaseWeights[uid] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Management", "ReactionWeighting", NULL);
		Regs[uid].inverted_threshold = PGetI(1|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Management", "InvertedThreshold", NULL);
		Regs[uid].Thresholds = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Management", "Threshold", NULL);
		Regs[uid].Fees = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Management", "AnnualFees", NULL);
		Regs[uid].Construction_Tax = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Management", "ConstructionTaxes", NULL);
        
		dirty_cache[uid] = PGetI(0, taxon, classname, "LandUses", LandUseNames[j], "Construction", "ResetAccessMap", NULL);
        
		if(LandUses[uid].SectorMatch) Free(LandUses[uid].SectorMatch);
		LandUses[uid].SectorMatch = (double *)Calloc(num_Sectors,sizeof(double));
		if(!LandUses[uid].SectorMatch) abort();
        
		if(LandUses[uid].HomeMatch) Free(LandUses[uid].HomeMatch);
		LandUses[uid].HomeMatch = (double *)Calloc(num_Incomes,sizeof(double));
		if(!LandUses[uid].HomeMatch) abort();
        
		if(LandUses[uid].IncomeMatch) Free(LandUses[uid].IncomeMatch);
		LandUses[uid].IncomeMatch = (double *)Calloc(num_Incomes,sizeof(double));
		if(!LandUses[uid].IncomeMatch) abort();
        
		int lsindx = SecFile->GetColumnNum(LandUseNames[j]);
		double *sweights = SecFile->GetFColumn(lsindx);
		for(k=0; k<num_Sectors; k++){
			sid = Get_Sector_ID(SectorNames[k]);
			if(sid < -1)
				fatal(1,"Couldn't match sector %s for %s", SectorNames[k], name);
			int srindex = GetURowIndex(num_Sectors, SectorNames[k], RSCol);
			LandUses[uid].SectorMatch[sid] = sweights[srindex];
		}
        
		LandUses[uid].HomeMatch[low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Low", "HomeMatch", NULL);
		LandUses[uid].HomeMatch[med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Medium", "HomeMatch", NULL);
		LandUses[uid].HomeMatch[high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "High", "HomeMatch", NULL);
        
		LandUses[uid].IncomeMatch[low_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Low", "IncomeMatch", NULL);
		LandUses[uid].IncomeMatch[med_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "Medium", "IncomeMatch", NULL);
		LandUses[uid].IncomeMatch[high_id] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "LandUses", LandUseNames[j], "High", "IncomeMatch", NULL);
        
		if(LandUses[uid].use_interactions) Free(LandUses[uid].use_interactions);
		LandUses[uid].use_interactions = (double *)Calloc(num_Landuse,sizeof(double));
		if(!LandUses[uid].use_interactions) abort();
        
		int llindx = LFile->GetColumnNum(LandUseNames[j]);
		double *lweights = LFile->GetFColumn(llindx);
		for(k = 0; k<num_Landuse; k++){
			sid = Get_Land_ID(LandUseNames[k]);
			if(sid < -1)
				fatal(1,"Couldn't match land use %s for %s", LandUseNames[k], name);
			int rlindex = GetURowIndex(num_Landuse, LandUseNames[k], RLCol);
			LandUses[uid].use_interactions[sid] = lweights[rlindex];
		}
        
		if(LandUses[uid].Can_Use) Free(LandUses[uid].Can_Use);
		LandUses[uid].Can_Use = (int *)Calloc(num_BuildingType,sizeof(int));
		if(!LandUses[uid].Can_Use) abort();
        
		LandUses[uid].cares_about_mid_dist = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "CaresAboutMidDist", NULL);
		LandUses[uid].is_employer = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsEmployer", NULL);
		LandUses[uid].is_transport = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsTransport", NULL);
		LandUses[uid].is_amenity = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsAmenity", NULL);
		LandUses[uid].is_utility = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsUtility", NULL);
		LandUses[uid].is_residential = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsResidential", NULL);
		LandUses[uid].is_touristaccomodation = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsTouristAccommodation", NULL);
		LandUses[uid].is_business = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "IsBusiness", NULL);
		LandUses[uid].needs_building = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "NeedsBuilding", NULL);
		LandUses[uid].need_trans = PGetI(PARAM_REQ, taxon, classname, "LandUses", LandUseNames[j], "NeedsTransport", NULL);
		LandUses[uid].units_needed = PGetI(1, taxon, classname, "LandUses", LandUseNames[j], "LandUnitsNeeded", NULL);
        
		LandUses[uid].strength = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOU|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "Strength", NULL);
		LandUses[uid].construct_time = PGetN(PARAM_REQ|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "ConstructTime", NULL);
		LandUses[uid].construct_cost = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "ConstructCost", NULL);
		LandUses[uid].value = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "BaseValue", NULL);
		LandUses[uid].pref_density = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "LandUses", LandUseNames[j], "PreferredDensity", NULL);
		LandUses[uid].pref_density += small_num;
        
		LandUses[uid].num_demand = 0;
		LandUses[uid].num_alloc = 0;
		LandUses[uid].num_new_construct = 0;
		LandUses[uid].tot_area = 0.0;
		LandUses[uid].dev_value = 0.0;
		LandUses[uid].demand = 0.0;
        
		Access_min_dist[j] = DBL_MAX;
		Access_min_transdist[j] = DBL_MAX;
		Reg_Weights[j] = 0.0;
		take_mgmt_action[j] = 0;
        
	}
    
	delete SecFile;
	delete LFile;
    
	for(j = 0; j<rows; j++){
		if(Major_Construction[j]) Free(Major_Construction[j]);
		Major_Construction[j] = (double **)Calloc(cols,sizeof(double*));
		if(!Major_Construction[j]) abort();
		for(i = 0; i<cols; i++){
			if(Major_Construction[j][i]) Free(Major_Construction[j][i]);
			Major_Construction[j][i] = (double *)Calloc(num_Landuse,sizeof(double));
			if(!Major_Construction[j][i]) abort();
            
			for(k=0; k<num_Landuse; k++){
				Major_Construction[j][i][k] = 0.0;
			}
		}
	}
    
	// Data structures
	if(Tot_Utilities) Free(Tot_Utilities);
	Tot_Utilities = (UtilInfo *)Calloc(num_Utilities,sizeof(UtilInfo));
	if(!Tot_Utilities) abort();
    
	for(j = 0; j<num_Utilities; j++){
		uid = Get_Util_ID(UtilNames[j]);
		if(uid < -1)
			fatal(1,"Couldn't match utility %s for %s", UtilNames[i], name);
		Tot_Utilities[uid].tot_use = 0.0;
		Tot_Utilities[uid].tot_recycle = 0.0;
		Tot_Utilities[uid].tot_incinerate = 0.0;
		Tot_Utilities[uid].tot_landfill = 0.0;
		Tot_Utilities[uid].burn_cost = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Utilities", UtilNames[j], "BurnCost", NULL); ;
		Tot_Utilities[uid].bury_cost = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Utilities", UtilNames[j], "BuryCost", NULL);;
	}
    
	// Ranking arrays
	int num_cells = rows * cols;
    
	if(RankJob) Free(RankJob);
	RankJob = (RankDevInfo *)Calloc(num_Sectors,sizeof(RankDevInfo));
	if(!RankJob) abort();
    
	for(j = 0; j<num_Sectors; j++){
		if(RankJob[j].potential) Free(RankJob[j].potential);
		RankJob[j].potential = (double *)Calloc(num_cells,sizeof(double));
		if(!RankJob[j].potential) abort();
        
		if(RankJob[j].rank_type) Free(RankJob[j].rank_type);
		RankJob[j].rank_type = (int *)Calloc(num_cells,sizeof(int));
		if(!RankJob[j].rank_type) abort();
        
		if(RankJob[j].rankid_r) Free(RankJob[j].rankid_r);
		RankJob[j].rankid_r = (int *)Calloc(num_cells,sizeof(int));
		if(!RankJob[j].rankid_r) abort();
        
		if(RankJob[j].rankid_c) Free(RankJob[j].rankid_c);
		RankJob[j].rankid_c = (int *)Calloc(num_cells,sizeof(int));
		if(!RankJob[j].rankid_c) abort();
	}
    
	if(RankDev) Free(RankDev);
	RankDev = (RankDevInfo *)Calloc(num_Landuse,sizeof(RankDevInfo));
	if(!RankDev) abort();
    
	if(RankEnviroPlan) Free(RankEnviroPlan);
	RankEnviroPlan = (RankDevInfo *)Calloc(num_Landuse,sizeof(RankDevInfo));
	if(!RankEnviroPlan) abort();
    
	if(RankCouncilPlan) Free(RankCouncilPlan);
	RankCouncilPlan = (RankDevInfo *)Calloc(num_Landuse,sizeof(RankDevInfo));
	if(!RankCouncilPlan) abort();
    
	if(RankIncomePlan) Free(RankIncomePlan);
	RankIncomePlan = (RankArrayInfo *)Calloc(num_Landuse,sizeof(RankArrayInfo));
	if(!RankIncomePlan) abort();
    
	for(j = 0; j<num_Landuse; j++){
		if(RankDev[j].rank_type) Free(RankDev[j].rank_type);
		RankDev[j].rank_type = (int *)Calloc(num_cells,sizeof(int));
		if(!RankDev[j].rank_type) abort();
        
		if(RankDev[j].rankid_r) Free(RankDev[j].rankid_r);
		RankDev[j].rankid_r = (int *)Calloc(num_cells,sizeof(int));
		if(!RankDev[j].rankid_r) abort();
        
		if(RankDev[j].rankid_c) Free(RankDev[j].rankid_c);
		RankDev[j].rankid_c = (int *)Calloc(num_cells,sizeof(int));
		if(!RankDev[j].rankid_c) abort();
        
		if(RankDev[j].potential) Free(RankDev[j].potential);
		RankDev[j].potential = (double *)Calloc(num_cells,sizeof(double));
		if(!RankDev[j].potential) abort();
        
		if(RankCouncilPlan[j].rank_type) Free(RankCouncilPlan[j].rank_type);
		RankCouncilPlan[j].rank_type = (int *)Calloc(num_cells,sizeof(int));
		if(!RankCouncilPlan[j].rank_type) abort();
        
		if(RankCouncilPlan[j].rankid_r) Free(RankCouncilPlan[j].rankid_r);
		RankCouncilPlan[j].rankid_r = (int *)Calloc(num_cells,sizeof(int));
		if(!RankCouncilPlan[j].rankid_r) abort();
        
		if(RankCouncilPlan[j].rankid_c) Free(RankCouncilPlan[j].rankid_c);
		RankCouncilPlan[j].rankid_c = (int *)Calloc(num_cells,sizeof(int));
		if(!RankCouncilPlan[j].rankid_c) abort();
        
		if(RankCouncilPlan[j].potential) Free(RankCouncilPlan[j].potential);
		RankCouncilPlan[j].potential = (double *)Calloc(num_cells,sizeof(double));
		if(!RankCouncilPlan[j].potential) abort();
        
		if(RankEnviroPlan[j].rank_type) Free(RankEnviroPlan[j].rank_type);
		RankEnviroPlan[j].rank_type = (int *)Calloc(num_cells,sizeof(int));
		if(!RankEnviroPlan[j].rank_type) abort();
        
		if(RankEnviroPlan[j].rankid_r) Free(RankEnviroPlan[j].rankid_r);
		RankEnviroPlan[j].rankid_r = (int *)Calloc(num_cells,sizeof(int));
		if(!RankEnviroPlan[j].rankid_r) abort();
        
		if(RankEnviroPlan[j].rankid_c) Free(RankEnviroPlan[j].rankid_c);
		RankEnviroPlan[j].rankid_c = (int *)Calloc(num_cells,sizeof(int));
		if(!RankEnviroPlan[j].rankid_c) abort();
        
		if(RankEnviroPlan[j].potential) Free(RankEnviroPlan[j].potential);
		RankEnviroPlan[j].potential = (double *)Calloc(num_cells,sizeof(double));
		if(!RankEnviroPlan[j].potential) abort();
        
		if(RankIncomePlan[j].rankid_r) Free(RankIncomePlan[j].rankid_r);
		RankIncomePlan[j].rankid_r = (int **)Calloc(num_Incomes,sizeof(int *));
		if(!RankIncomePlan[j].rankid_r) abort();
        
		if(RankIncomePlan[j].rankid_c) Free(RankIncomePlan[j].rankid_c);
		RankIncomePlan[j].rankid_c = (int **)Calloc(num_Incomes,sizeof(int *));
		if(!RankIncomePlan[j].rankid_c) abort();
        
		if(RankIncomePlan[j].potential) Free(RankIncomePlan[j].potential);
		RankIncomePlan[j].potential = (double **)Calloc(num_Incomes,sizeof(double *));
		if(!RankIncomePlan[j].potential) abort();
        
		for(i = 0; i<num_Incomes; i++){
			if(RankIncomePlan[j].rankid_r[i]) Free(RankIncomePlan[j].rankid_r[i]);
			RankIncomePlan[j].rankid_r[i] = (int *)Calloc(num_cells,sizeof(int));
			if(!RankIncomePlan[j].rankid_r[i]) abort();
            
			if(RankIncomePlan[j].rankid_c[i]) Free(RankIncomePlan[j].rankid_c[i]);
			RankIncomePlan[j].rankid_c[i] = (int *)Calloc(num_cells,sizeof(int));
			if(!RankIncomePlan[j].rankid_c[i]) abort();
            
			if(RankIncomePlan[j].potential[i]) Free(RankIncomePlan[j].potential[i]);
			RankIncomePlan[j].potential[i] = (double *)Calloc(num_cells,sizeof(double));
			if(!RankIncomePlan[j].potential[i]) abort();
            
		}
	}
    
	if(RankHomes) Free(RankHomes);
	RankHomes = (RankDevInfo *)Calloc(num_Incomes,sizeof(RankDevInfo));
	if(!RankHomes) abort();
    
	if(RankFamilyHomes) Free(RankFamilyHomes);
	RankFamilyHomes = (RankDevInfo *)Calloc(num_Incomes,sizeof(RankDevInfo));
	if(!RankFamilyHomes) abort();
    
	for(j = 0; j<num_Incomes; j++){
		if(RankHomes[j].rank_type) Free(RankHomes[j].rank_type);
		RankHomes[j].rank_type = (int *)Calloc(num_cells,sizeof(int));
		if(!RankHomes[j].rank_type) abort();
        
		if(RankHomes[j].rankid_r) Free(RankHomes[j].rankid_r);
		RankHomes[j].rankid_r = (int *)Calloc(num_cells,sizeof(int));
		if(!RankHomes[j].rankid_r) abort();
        
		if(RankHomes[j].rankid_c) Free(RankHomes[j].rankid_c);
		RankHomes[j].rankid_c = (int *)Calloc(num_cells,sizeof(int));
		if(!RankHomes[j].rankid_c) abort();
        
		if(RankHomes[j].potential) Free(RankHomes[j].potential);
		RankHomes[j].potential = (double *)Calloc(num_cells,sizeof(double));
		if(!RankHomes[j].potential) abort();
        
		if(RankFamilyHomes[j].rank_type) Free(RankFamilyHomes[j].rank_type);
		RankFamilyHomes[j].rank_type = (int *)Calloc(num_cells,sizeof(int));
		if(!RankFamilyHomes[j].rank_type) abort();
        
		if(RankFamilyHomes[j].rankid_r) Free(RankFamilyHomes[j].rankid_r);
		RankFamilyHomes[j].rankid_r = (int *)Calloc(num_cells,sizeof(int));
		if(!RankFamilyHomes[j].rankid_r) abort();
        
		if(RankFamilyHomes[j].rankid_c) Free(RankFamilyHomes[j].rankid_c);
		RankFamilyHomes[j].rankid_c = (int *)Calloc(num_cells,sizeof(int));
		if(!RankFamilyHomes[j].rankid_c) abort();
        
		if(RankFamilyHomes[j].potential) Free(RankFamilyHomes[j].potential);
		RankFamilyHomes[j].potential = (double *)Calloc(num_cells,sizeof(double));
		if(!RankFamilyHomes[j].potential) abort();
        
	}
    
	/** Major developments **/
	if(MajorDev) Free(MajorDev);
	MajorDev = (MajorDevInfo *)Calloc(num_MajorDev,sizeof(MajorDevInfo));
	if(!MajorDev) abort();
    
	for(j=0; j<num_MajorDev; j++){
		snprintf(key,256, "MajorDev-%d", j);
		MajorDev[j].file = PGetS(PARAM_REQ, taxon, classname, key, "file", NULL);
		MajorDev[j].start_time = PGetN(PARAM_REQ, taxon, classname, key, "StartTime", NULL) + start_at;
		MajorDev[j].end_time = PGetN(PARAM_REQ, taxon, classname, key, "EndTime", NULL) + start_at;
		MajorDev[j].just_started = 1;
		MajorDev[j].done = 0;
	}
    
	/* Movers array - for those moving house */
	if(Movers) Free(Movers);
	Movers = (PeopleInfo *)Calloc(max_Movers,sizeof(PeopleInfo));
	if(!Movers) abort();
    
	/** Overall output statistics */
	Output_Avg_Income = 0.0;
	Output_Moving = 0.0;
	Output_Tot_Pop = 0;
	Output_Tot_Births = 0;
	num_lost = 0;
	num_settled = 0;
	num_sparebeds = 0;
	num_immlost = 0;
	num_divorce = 0;
	num_fledge = 0;
	num_placed = 0;
    
	if(Output_rel_family_type) Free(Output_rel_family_type);
	Output_rel_family_type = (double *)Calloc(Onum_families,sizeof(double));
	if(!Output_rel_family_type) abort();
	if(Output_rel_employment) Free(Output_rel_employment);
	Output_rel_employment = (double *)Calloc(Onum_jobs,sizeof(double));
	if(!Output_rel_employment) abort();
	if(Output_rel_use) Free(Output_rel_use);
	Output_rel_use = (double *)Calloc(Onum_uses,sizeof(double));
	if(!Output_rel_use) abort();
	if(Output_rel_deaths) Free(Output_rel_deaths);
	Output_rel_deaths = (double *)Calloc(Onum_families,sizeof(double));
	if(!Output_rel_deaths) abort();
    
	for(j=0; j<Onum_families; j++){
		Output_rel_deaths[j] = 0.0;
	}
    
	printf("Finished initing arrays for %s\n", name);
    
	return;
}

/*---   Get IDs for predefined lists from enums ---*/
int Urban::Get_Util_ID(char *strname)
{
	if(!strcmp(strname,"Water")) return water_id;
	else if(!strcmp(strname,"Power")) return power_id;
	else if(!strcmp(strname,"Sewage")) return sewage_id;
	else if(!strcmp(strname,"Solid")) return solid_id;
	else return -1;
}

int Urban::Get_Sector_ID(char *strname)
{
	if(!strcmp(strname,"Unemployed")) return unemployed_id;
	else if(!strcmp(strname,"Retired")) return retired_id;
	else if(!strcmp(strname,"Child")) return child_id;
	else if(!strcmp(strname,"Schoolchild")) return schoolchild_id;
	else if(!strcmp(strname,"TourismOp")) return tourism_op_id;
	else if(!strcmp(strname,"Horticulture")) return horticulture_id;
	else if(!strcmp(strname,"Construction")) return construction_id;
	else if(!strcmp(strname,"Industry")) return industry_id;
	else if(!strcmp(strname,"Warehousing")) return warehousing_id;
	else if(!strcmp(strname,"Sales")) return sales_id;
	else if(!strcmp(strname,"Office")) return office_id;
	else if(!strcmp(strname,"Publicservice")) return pubicservice_id;
	else if(!strcmp(strname,"Medical")) return medical_id;
	else if(!strcmp(strname,"Police")) return police_id;
	else if(!strcmp(strname,"Rigcrew")) return rigcrew_id;
	else if(!strcmp(strname,"HomeDuties")) return homeduties_id;
	else return -1;
    
}

int Urban::Get_Build_ID(char *strname)
{
	if(!strcmp(strname,"House")) return house_id;
	else if(!strcmp(strname,"Villas")) return villas_id;
	else if(!strcmp(strname,"Flats")) return flats_id;
	else if(!strcmp(strname,"Camp")) return camp_id;
	else if(!strcmp(strname,"Caravan")) return caravan_id;
	else if(!strcmp(strname,"Backpackers")) return backpackers_id;
	else if(!strcmp(strname,"Hotel")) return hotel_id;
	else if(!strcmp(strname,"Resort")) return resort_id;
	else if(!strcmp(strname,"Rental")) return rental_id;
	else if(!strcmp(strname,"Industrial")) return industrial_id;
	else if(!strcmp(strname,"Warehouse")) return warehouse_id;
	else if(!strcmp(strname,"Shop")) return shop_id;
	else if(!strcmp(strname,"Officeblock")) return officeblock_id;
	else if(!strcmp(strname,"Other")) return other_id;
	else if(!strcmp(strname,"None")) return none_id;
	else return -1;
}

int Urban::Get_Income_ID(char *strname)
{
	if(!strcmp(strname,"Low")) return low_id;
	else if(!strcmp(strname,"Medium")) return med_id;
	else if(!strcmp(strname,"High")) return high_id;
	else return -1;
}

int Urban::Get_Land_ID(char *strname)
{
	if(!strcmp(strname,"Road")) return road_id;
	else if(!strcmp(strname,"Highway")) return highway_id;
	else if(!strcmp(strname,"Airport")) return airport_id;
	else if(!strcmp(strname,"Port")) return port_id;
	else if(!strcmp(strname,"Public_transit")) return public_transit_id;
	else if(!strcmp(strname,"Mine")) return mine_id;
	else if(!strcmp(strname,"Dump")) return dump_id;
	else if(!strcmp(strname,"Pond")) return pond_id;
	else if(!strcmp(strname,"Park")) return park_id;
	else if(!strcmp(strname,"Pasture")) return pasture_id;
	else if(!strcmp(strname,"Arable")) return arable_id;
	else if(!strcmp(strname,"Agricult")) return agricult_id;
	else if(!strcmp(strname,"Forest")) return forest_id;
	else if(!strcmp(strname,"Wetlands")) return wetlands_id;
	else if(!strcmp(strname,"Bare_ground")) return bare_ground_id;
	else if(!strcmp(strname,"Waterpipes")) return waterpipes_id;
	else if(!strcmp(strname,"Electriclines")) return electriclines_id;
	else if(!strcmp(strname,"Sewagepipes")) return sewagepipes_id;
	else if(!strcmp(strname,"Residential_dense")) return residential_dense_id;
	else if(!strcmp(strname,"Residential_med")) return residential_med_id;
	else if(!strcmp(strname,"Suburban")) return suburban_id;
	else if(!strcmp(strname,"Sparse")) return sparse_id;
	else if(!strcmp(strname,"Commerical")) return commerical_id;
	else if(!strcmp(strname,"Retail")) return retail_id;
	else if(!strcmp(strname,"Service")) return service_id;
	else if(!strcmp(strname,"Sport")) return sport_id;
	else if(!strcmp(strname,"School")) return school_id;
	else if(!strcmp(strname,"Hospital")) return hospital_id;
	else if(!strcmp(strname,"Vacant")) return vacant_id;
	else if(!strcmp(strname,"Construction_site")) return construction_site_id;
	else return -1;
}

char *Urban::GetVoteName(int layer) {
    assert( layer >= 0 );
    assert( layer < num_vote_type);
	switch(layer) {
        case lowincome_id: return Strdup("LowIncome");
        case medincome_id: return Strdup("MedIncome");
        case highincome_id: return Strdup("HighIncome");
        case council_id: return Strdup("Council");
        case enviro_id: return Strdup("Enviro");
	}
	fatal (1, "Could not find valid vote type %d for %s", layer, name);
	return 0;
}

char *Urban::GetSubVoteName(int layer) {
    assert( layer >= 0 );
    assert( layer < num_vote_subtype);
	switch(layer) {
        case vresid_id: return Strdup("Residential");
        case vurban_id: return Strdup("HighDensity");
        case vagricult_id: return Strdup("Agricult");
        case vrecreate_id: return Strdup("Recreate");
        case vtransport_id: return Strdup("Transport");
        case vutil_id: return Strdup("Infrastruct");
        case vnature_id: return Strdup("Natural");
        case vindust_id: return Strdup("Industrial");
        case vbare_id: return Strdup("Bare");
	}
	fatal (1, "Could not find valid vote type %d for %s", layer, name);
	return 0;
}

int Urban::GetVoteSubTypeNum(int type) {
	switch(type) {
		case road_id: return vtransport_id;
		case highway_id: return vtransport_id;
		case airport_id: return vtransport_id;
		case port_id: return vtransport_id;
		case public_transit_id: return vtransport_id;
		case mine_id: return vindust_id;
		case dump_id: return vindust_id;
		case pond_id: return vnature_id;
		case park_id: return vrecreate_id;
		case pasture_id: return vagricult_id;
		case arable_id: return vagricult_id;
		case agricult_id: return vagricult_id;
		case forest_id: return vnature_id;
		case wetlands_id: return vnature_id;
		case bare_ground_id: return vbare_id;
		case waterpipes_id: return vutil_id;
		case electriclines_id: return vutil_id;
		case sewagepipes_id: return vutil_id;
		case residential_dense_id: return vurban_id;
		case residential_med_id: return vresid_id;
		case suburban_id: return vresid_id;
		case sparse_id: return vresid_id;
		case commerical_id: return vindust_id;
		case retail_id: return vurban_id;
		case service_id: return vurban_id;
		case sport_id: return vrecreate_id;
		case school_id: return vresid_id;
		case hospital_id: return vurban_id;
		case vacant_id: return vbare_id;
		case construction_site_id: return vindust_id;
		default:
			fatal(1,"Failed to find vote subtype %d for %s", type, name);
	}
    
	return 0;
}

/*--- Load Economic agent layer ids ---*/
void Urban::init_economy()
{
	int sid = 0;
    
	dyn_econ = 1;
    
	for(int j=0; j<num_Sectors; j++){
		sid = Get_Sector_ID(SectorNames[j]);
		if((sid < tourism_op_id) || (sid == homeduties_id)){
			Sectors[sid].sector_id = -1;
			Sectors[sid].wagelayer = -1;
			continue; // as not active economically
		}
		if(sid < -1)
			fatal(1,"Couldn't match sector %s for %s", SectorNames[j], name);
        
		if(!load_sector_layers("EconAgent", SectorNames[j], "wages", &econ_id, &Sectors[sid].sector_id, &Sectors[sid].wagelayer)){
			//warning("Failed to find wages layer for %s of economic agent for %s", SectorNames[j], name);
			printf("Failed to find wages layer for %s of economic agent for %s\n", SectorNames[j], name);
			dyn_econ = 0;
		}
		if(!load_sector_layers("EconAgent", SectorNames[j], "employment", &econ_id, &Sectors[sid].sector_id, &Sectors[sid].employlayer)){
			//warning("Failed to find wages layer for %s of economic agent for %s", SectorNames[j], name);
			printf("Failed to find wages layer for %s of economic agent for %s\n", SectorNames[j], name);
			dyn_econ = 0;
		}
	}
	char *rname = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, "EconAgent", "region", NULL);
	if(dyn_econ)
		region_id = get_region_id(rname, econ_id);
	else
		region_id = 0;
    
	// Now load tourism layers
	if(use_vensim){
		// Vensim tourism agent
		if(!load_tourism_layers("TourismAgent", "demand", &tourism_id, &demand_layer)){
			fatal(1,"Failed to find vensim demand layer for vensim agent for %s", name);
		}
		if(!load_tourism_layers("TourismAgent", "nights", &tourism_id, &nights_layer)){
			fatal(1,"Failed to find vensim nights layer for vensim agent for %s", name);
		}
	} else {
		// Individual tourism model
		if(!load_tourism_layers("TourismAgent", "demand", &tourism_id, &demand_layer)){
			warning("Failed to find demand layer for tourism agent for %s", name);
			dyn_tourism = 0;
		}
		if(!load_tourism_layers("TourismAgent", "nights", &tourism_id, &nights_layer)){
			warning("Failed to find nights layer for tourism agent for %s", name);
			dyn_tourism = 0;
		}
	}
    
	dirty_cache_layer = 0;
	return;
}

int Urban::get_region_id(char *var, int xid)
{
	int ilayer = -1;
    
	if (var) {
		ilayer = Economy::GetDetailLayerNum(KID(xid), var);
		if (ilayer < 0) fatal(1, "%s cannot find region %s in economy agent", name, var);
		return ilayer;
	}
	abort();
    
	return ilayer;
}


int Urban::load_sector_layers(char *varagent, char *det, char *var, int *xid, int *sec, int *layer)
{
	char *ename = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, varagent, "agent", NULL);
	*xid = SearchAgent::FindAgentByName(CLASS_ECONOMY, ename);
	if (*xid < 0) return 0;
	char *sstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, det, NULL);
	if (sstr) {
		*sec = Economy::GetSectorNum(KID(*xid), sstr);
		if (*sec < 0) fatal(1, "%s cannot find sector %s in agent %s", name, sstr, ename);
	}
	else {
		double s = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, det, NULL);
		if ( (s < 0) || (s >= Economy::GetNumSectors( KID( *xid )) )){
			fatal( 1, "%s invalid sector in agent %s", name, ename );
		}
		*sec = (int)s;
	}
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
	if (lstr) {
		//*layer = Economy::GetLayerNum(KID(*xid), lstr);
		*layer = Economy::GetDetailNum(KID(*xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, ename);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
		//if ( (l < 0) || (l >= Economy::GetNumLayers( KID( *xid )) )){
		if ( (l < 0) || (l >= Economy::GetNumDetailLayers( KID( *xid )) )){
			fatal( 1, "%s invalid layer in agent %s", name, ename );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
}

int Urban::load_tourism_layers(char *varagent, char *var, int *xid, int *layer)
{
	char *ename = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, varagent, "agent", NULL);
    
	if(use_vensim){
		*xid = SearchAgent::FindAgentByName(CLASS_VENSIMTOURISM, ename);
		if (*xid < 0) return 0;
		char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
		if (lstr) {
			*layer = VensimTourism::GetDetailNum(KID(*xid), lstr);
			if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, ename);
			return 1;
		}
		else {
			double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
			if ( (l < 0) || (l >= VensimTourism::GetNumDetails( KID( *xid )) )){
				fatal( 1, "%s invalid layer in agent %s", name, ename );
			}
			*layer = (int)l;
			return 1;
		}
	} else {
		*xid = SearchAgent::FindAgentByName(CLASS_TOURISTMANAGER, ename);
		if (*xid < 0) return 0;
		char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
		if (lstr) {
			*layer = TouristManager::GetLayerNum(KID(*xid), lstr);
			if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, ename);
			return 1;
		}
		else {
			double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
			if ( (l < 0) || (l >= TouristManager::GetNumLayers( KID( *xid )) )){
				fatal( 1, "%s invalid layer in agent %s", name, ename );
			}
			*layer = (int)l;
			return 1;
		}
	}
	abort();
	return 0;
    
}
/*----     void Urban::tbl2grid(Table *tbl)
 * Load TBL file of the initial grid of data and attributes
 */

void Urban::tbl2grid(Table *tbl)
{
	double midptx = 0.0;
	double midpty = 0.0;
	int ncount = num_units_per_parcel;
	int totbuild = 0;
	int tothouse = 0;
	int totbusiness = 0;
	int totnum_people = 0;
	int n = 0, z = 0, nn = 0;
	int uid = 0;
	//char key[256];
    
	init_grid();
    
	char *position = PGetS(PARAM_NOR|PARAM_REQ,	taxon, classname, "Blocks", "Positions", NULL);
	int pos_col = tbl->GetColumnNum(position);
    
	//printf("Urban loading column %s, pos_col: %d\n", position, pos_col);
    
	if (pos_col < 0) fatal(1, "%s position %s not found in tbl file", name, position);
	R3 *r3 = tbl->GetLColumn(pos_col);
	if (!r3) abort();
    
	//printf("Urban loading column %s\n", position);
    
	char *nhouse = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Houses", NULL);
	double *nh = tbl->GetFColumn(tbl->GetColumnNum(nhouse));
	if (!nh) abort();
    
	char *nbuild = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Buildings", NULL);
	double *nb = tbl->GetFColumn(tbl->GetColumnNum(nbuild));
	if (!nb) abort();
    
	char *nbusiness = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Business", NULL);
	double *nbb = tbl->GetFColumn(tbl->GetColumnNum(nbusiness));
	if (!nbb) abort();
    
	char *nvacant = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Vacancies", NULL);
	double *nvac = tbl->GetFColumn(tbl->GetColumnNum(nvacant));
	if (!nvac) abort();
    
	char *nbodies = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Residents", NULL);
	double *nbod = tbl->GetFColumn(tbl->GetColumnNum(nbodies));
	if (!nbod) abort();
    
	char *ngrad = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "HillSlope", NULL);
	double *grad = tbl->GetFColumn(tbl->GetColumnNum(ngrad));
	if (!grad) abort();
    
	char *nsink = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Wetland", NULL);
	double *sink = tbl->GetFColumn(tbl->GetColumnNum(nsink));
	if (!sink) abort();
    
	char *nflat = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", "Floodplain", NULL);
	double *flat = tbl->GetFColumn(tbl->GetColumnNum(nflat));
	if (!flat) abort();
    
	double **luse = (double **)Calloc(num_Landuse, sizeof(double*));
	if(!luse) abort();
	double **zuse = (double **)Calloc(num_Landuse, sizeof(double*));
	if(!zuse) abort();
	double **suit = (double **)Calloc(num_Landuse, sizeof(double*));
	if(!suit) abort();
	for (int j = 0; j < num_Landuse; j++) {
		char *lu = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", LandUseNames[j], "LocalLandUse", NULL);
		luse[j] = tbl->GetFColumn(tbl->GetColumnNum(lu));
		if(!luse[j]) abort();
        
		char *zu = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", LandUseNames[j], "Zoning", NULL);
		zuse[j] = tbl->GetFColumn(tbl->GetColumnNum(zu));
		if(!zuse[j]) abort();
        
		char *sut = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", LandUseNames[j], "Suitability", NULL);
		suit[j] = tbl->GetFColumn(tbl->GetColumnNum(sut));
		if(!suit[j]) abort();
	}
    
	double **secpres = (double **)Calloc(num_Sectors, sizeof(double*));
	if(!secpres) abort();
	for (int j = 0; j < num_Sectors; j++) {
		char *sp = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", SectorNames[j], NULL);
		secpres[j] = tbl->GetFColumn(tbl->GetColumnNum(sp));
		if(!secpres[j]) abort();
	}
    
	double **ip = (double **)Calloc(ncount, sizeof(double*));
	if(!ip) abort();
	for (int j = 0; j < num_Incomes; j++) {
		char *ipc = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", IncomeNames[j], NULL);
		ip[j] = tbl->GetFColumn(tbl->GetColumnNum(ipc));
		if(!ip[j]) abort();
	}
    
    
	int k;
	int GNR = tbl->GetNumRecords();
	//int GNC = tbl->GetNumColumns();
    
	for (k = 0; k < GNR; k++) {
		int i,j; // i corresponds to x ...
		xy2ij(r3[k].x, r3[k].y, &i, &j);
		if (i < 0 || i >= cols || j < 0 || j >= rows) {
			fatal(1, "%s location %e %e (%d %d) outside city limits (cols: %d, rows: %d)", name, r3[k].x, r3[k].y, i, j, cols, rows);
		}
        
		land_parcels[j][i].is_valid = 1;
		land_parcels[j][i].num_buildings = (int)(nb[k]);
		land_parcels[j][i].num_business = (int)(nbb[k]);
		land_parcels[j][i].num_houses = (int)(nh[k]);
		land_parcels[j][i].num_vacant = (int)(nvac[k]);
		land_parcels[j][i].num_inhabitants = (int)(nbod[k]);
        
		//printf("%s (%f,%f) land_parcels[%d][%d].num_buildings = %d\n", name, r3[k].x, r3[k].y, j, i, land_parcels[j][i].num_buildings);
        
		// Initialise the appropriate data structures
		if(land_parcels[j][i].Buildings) Free(land_parcels[j][i].Buildings);
		land_parcels[j][i].Buildings = (BuildingInfo *)Calloc(land_parcels[j][i].num_buildings,sizeof(BuildingInfo));
		if(!land_parcels[j][i].Buildings) abort();
        
		for(nn = 0; nn<land_parcels[j][i].num_buildings; nn++){
			land_parcels[j][i].Buildings[nn].num_poss_inhab = 0;
		}
        
		if(land_parcels[j][i].Businesses) Free(land_parcels[j][i].Businesses);
		land_parcels[j][i].Businesses = (BusinessInfo *)Calloc(land_parcels[j][i].num_business,sizeof(BusinessInfo));
		if(!land_parcels[j][i].Businesses) abort();
        
		if(land_parcels[j][i].Household) Free(land_parcels[j][i].Household);
		land_parcels[j][i].Household = (HouseInfo *)Calloc(land_parcels[j][i].num_houses,sizeof(HouseInfo));
		if(!land_parcels[j][i].Household) abort();
        
		for(nn = 0; nn<land_parcels[j][i].num_houses; nn++){
			if(land_parcels[j][i].Household[nn].People) Free(land_parcels[j][i].Household[nn].People);
			land_parcels[j][i].Household[nn].People = (PeopleInfo *)Calloc(max_Family_Size,sizeof(PeopleInfo));
			if(!land_parcels[j][i].Household[nn].People) abort();
		}
        
        
		totbuild += land_parcels[j][i].num_buildings;
		tothouse += land_parcels[j][i].num_houses;
		totbusiness += land_parcels[j][i].num_business;
		totnum_people += land_parcels[j][i].num_inhabitants;
        
		land_parcels[j][i].enviro[0].slope = grad[k];  // enviro[0] only for now as really only one entry for now, leave as an array in case want to include makor changes through time in the future
		land_parcels[j][i].enviro[0].wetland = sink[k];
		land_parcels[j][i].enviro[0].floodplain = flat[k]; // TODO: What do floodplain, wetland etc do?
        
		for(n = 0; n<num_Landuse; n++){
			uid = Get_Land_ID(LandUseNames[n]);
			land_parcels[j][i].value[uid] = LandUses[uid].value; // As defaults to this later on anyway
			land_parcels[j][i].dev_possible[uid] = 0;
			land_parcels[j][i].land_use[uid] = (int)(luse[n][k]);
			land_parcels[j][i].suitability[uid] = (int)(suit[n][k]);
			land_parcels[j][i].zoning[uid].current_amt = zuse[n][k];
			land_parcels[j][i].zoning[uid].desired_amt = zuse[n][k];
			OverallZoning[n].current_amt += luse[n][k];
            
			for(z=0; z<num_Incomes; z++){
				land_parcels[j][i].zoning[n].public_rating[z] = 0.0;
			}
		}
		land_parcels[j][i].landvalue = LandUses[vacant_id].value;
        
		for(n = 0; n<num_Sectors; n++){
			uid = Get_Sector_ID(SectorNames[n]);
			land_parcels[j][i].business_profile[uid] = (int)(secpres[n][k]);
			land_parcels[j][i].sector_present[uid] = (land_parcels[j][i].business_profile[uid] > 0) ? 1:0;
			land_parcels[j][i].rel_value[uid] = 1.0;  // So not zero on first timestep
		}
        
		for(n = 0; n<ncount; n++){
			land_parcels[j][i].new_dev_type[n] = vacant_id;
			land_parcels[j][i].new_dev_jobtype[n] = unemployed_id;
			land_parcels[j][i].new_dev_done[n] = 0;
			land_parcels[j][i].new_dev_build_type[n] = none_id;
		}
        
		land_parcels[j][i].income_profile_real = 0.0;
		for(n = 0; n<num_Incomes; n++){
			uid = Get_Income_ID(IncomeNames[n]);
			land_parcels[j][i].income_profile[uid] = (int)(ip[n][k]);
			land_parcels[j][i].income_profile_real += land_parcels[j][i].income_profile[uid];
		}
        
		// Get cell centroid
		ij2xy(i, j, &midptx, &midpty);
		land_parcels[j][i].location.x = midptx;
		land_parcels[j][i].location.y = midpty;
	}
    
	// Load other information
	load_buildings(totbuild);
	load_businesses(totbusiness);
	load_homes(tothouse, totnum_people);
    
	Free(luse);
	Free(zuse);
	Free(suit);
    
    
	if(secpres){
        //		for (int j = 0; j < num_Sectors; j++) {
        //			if(secpres[j]) Free(secpres[j]);
        //		}
		Free(secpres);
	}
	if(ip){
        //		for (int j = 0; j < num_Incomes; j++) {
        //			if(ip[j]) Free(ip[j]);
        //		}
		Free(ip);
	}
    
}

// Load buildings from its own tbl file
void Urban::load_buildings(int totbuild)
{
	int btype = 0, oldn = 0, nn = 0;
	double check_value = 0.0;
	double prof_val = (double)(num_Incomes);
	double prof_default_value = 1 / prof_val;
	prof_val = 0.0;
    
	char *file = PGetS(PARAM_REQ, taxon, classname, "Buildings", "building_file", NULL);
	MTBL *tbl = new MTBL(file);
	if (!tbl) abort();
	process_parameters(tbl, taxon, classname, "tbl", NULL);
    
	char *position = PGetS(PARAM_NOR|PARAM_REQ,	name, classname, "Buildings", "default_position", NULL);
	int pos_col = tbl->GetColumnNum(position);
	if (pos_col < 0) fatal(1, "position not found");
	R3 *r3 = tbl->GetLColumn(pos_col);
	if (!r3) abort();
    
	// Building specific info
	char *bn = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "NumOnBlock", NULL);
	double *buildnum = tbl->GetFColumn(tbl->GetColumnNum(bn));
    
	char *lt = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "LandUseType", NULL);
	double *landtype = tbl->GetFColumn(tbl->GetColumnNum(lt));
    
	char *bt = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "Type", NULL);
	double *buildtype = tbl->GetFColumn(tbl->GetColumnNum(bt));
    
	char *ir = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "ResidentialFlag", NULL);
	double *isres = tbl->GetFColumn(tbl->GetColumnNum(ir));
    
	char *ita = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "AccommodationFlag", NULL);
	double *istacc = tbl->GetFColumn(tbl->GetColumnNum(ita));
    
	char *isv = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "VacancyFlag", NULL);
	double *isvac = tbl->GetFColumn(tbl->GetColumnNum(isv));
    
	char *ag = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Buildings", "Age", NULL);
	double *ageb = tbl->GetFColumn(tbl->GetColumnNum(ag));
    
	int k, n, this_type, np;
	int GNR = tbl->GetNumRecords();
	//int GNC = tbl->GetNumColumns();
    
	for (k = 0; k < GNR; k++) {
		int i,j; // i corresponds to x ...
		xy2ij(r3[k].x, r3[k].y, &i, &j);
		if (i < 0 || i >= cols || j < 0 || j >= rows) {
			fatal(1, "location outside city limits");
		}
        
		n = buildnum[k];
        
		// Realloc if necessary
		if(n >= land_parcels[j][i].num_buildings){
			oldn = land_parcels[j][i].num_buildings;
			land_parcels[j][i].num_buildings = n+1;
			land_parcels[j][i].Buildings = (BuildingInfo *)Realloc( land_parcels[j][i].Buildings , sizeof(BuildingInfo)*(n+1));
			if(!land_parcels[j][i].Buildings) abort();
			for(nn = oldn; nn<land_parcels[j][i].num_buildings; nn++){
				land_parcels[j][i].Buildings[nn].num_poss_inhab = 0;
			}
		}
        
		land_parcels[j][i].Buildings[n].age = ageb[k];
		land_parcels[j][i].Buildings[n].landtype = (int)(landtype[k]);
		land_parcels[j][i].Buildings[n].type = (int)(buildtype[k]);
		this_type = land_parcels[j][i].Buildings[n].landtype;
		land_parcels[j][i].Buildings[n].size = (double)(LandUses[this_type].units_needed);
		land_parcels[j][i].units_used += land_parcels[j][i].Buildings[n].size;
        
		btype = land_parcels[j][i].Buildings[n].type;
		land_parcels[j][i].Buildings[n].lifetime = Building_Life[btype];
		land_parcels[j][i].Buildings[n].strength = Building_Strength[btype];
		land_parcels[j][i].Buildings[n].pound = 0.0;
        
		land_parcels[j][i].Buildings[n].is_residential = (int)(isres[k]);
		land_parcels[j][i].Buildings[n].is_touristaccomodation = (int)(istacc[k]);
		land_parcels[j][i].Buildings[n].is_vacant = (int)(isvac[k]);
        
		if(land_parcels[j][i].Buildings[n].is_residential){
			if(!land_parcels[j][i].Buildings[n].is_touristaccomodation){
				land_parcels[j][i].residential_area += land_parcels[j][i].Buildings[n].size;
				for(np=0; np<num_Incomes; np++){
					//	Init percieved house prices
					if(land_parcels[j][i].income_profile_real > 0.0)
						prof_val = land_parcels[j][i].income_profile[np];
					else // No existing profile so assume flat distribution
						prof_val = prof_default_value;
                    
					check_value = land_parcels[j][i].value[this_type] * prof_val * snob_scalar[np];
					land_parcels[j][i].rel_residential_value[np] = check_value;
                    
				}
			}
		} else {
			land_parcels[j][i].non_residential_area += land_parcels[j][i].Buildings[n].size;
		}
        
		Find_Potential_Income_Profile(j, i);
        
	}
    
	delete tbl;
}

// Load businesses from its own tbl file
void Urban::load_businesses(int totbusiness)
{
	char *file = PGetS(PARAM_REQ, taxon, classname, "Business", "business_file", NULL);
	MTBL *tbl = new MTBL(file);
	if (!tbl) abort();
	process_parameters(tbl, taxon, classname, "tbl", NULL);
    
	char *position = PGetS(PARAM_NOR|PARAM_REQ,	name, classname, "Business", "default_position", NULL);
	int pos_col = tbl->GetColumnNum(position);
	if (pos_col < 0) fatal(1, "position not found");
	R3 *r3 = tbl->GetLColumn(pos_col);
	if (!r3) abort();
    
	// Business specific info
	char *bs = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "NumOnBlock", NULL);
	double *busnum = tbl->GetFColumn(tbl->GetColumnNum(bs));
    
	char *bn = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "AddressNum", NULL);
	double *buildnum = tbl->GetFColumn(tbl->GetColumnNum(bn));
    
	char *bt = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Type", NULL);
	double *buildtype = tbl->GetFColumn(tbl->GetColumnNum(bt));
    
	char *jv = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "JobVacancies", NULL);
	double *jvac = tbl->GetFColumn(tbl->GetColumnNum(jv));
    
	char *ne = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Employees", NULL);
	double *emp = tbl->GetFColumn(tbl->GetColumnNum(ne));
    
	char *np = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Production", NULL);
	double *prod = tbl->GetFColumn(tbl->GetColumnNum(np));
    
	char *bcc = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Costs", NULL);
	double *bc = tbl->GetFColumn(tbl->GetColumnNum(bcc));
    
	char *bst = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Status", NULL);
	double *bstat = tbl->GetFColumn(tbl->GetColumnNum(bst));
    
	char *be = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Emissions", NULL);
	double *em = tbl->GetFColumn(tbl->GetColumnNum(be));
    
	char *bw = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Business", "Waste", NULL);
	double *w = tbl->GetFColumn(tbl->GetColumnNum(bw));
    
	int k, n, orign, nn, sec;
	int GNR = tbl->GetNumRecords();
	//int GNC = tbl->GetNumColumns();
    
	for (k = 0; k < GNR; k++) {
		int i,j; // i corresponds to x ...
		xy2ij(r3[k].x, r3[k].y, &i, &j);
		if (i < 0 || i >= cols || j < 0 || j >= rows) {
			fatal(1, "location outside city limits");
		}
        
		//printf("%s business entry %d - (%f, %f)->(%d,%d) with busnum: %d, buildnum: %d, buildtype: %d, jvac: %f, emp: %f, prod: %f, bc: %f, bstat: %f, em: %f, w: %f\n", name, k, r3[k].x, r3[k].y, j, i, (int)(busnum[k]), (int)(buildnum[k]), (int)(buildtype[k]), jvac[k], emp[k], prod[k], bc[k], bstat[k], em[k], w[k]);
        
		n = (int)(busnum[k]);
        
		// Realloc if necessary
		if(n >= land_parcels[j][i].num_business){
			orign = land_parcels[j][i].num_business;
			land_parcels[j][i].num_business = n+1;
			land_parcels[j][i].Businesses = (BusinessInfo *)Realloc( land_parcels[j][i].Businesses, sizeof(BusinessInfo)*(n+1));
			if(!land_parcels[j][i].Businesses) abort();
			for(nn=orign; nn<land_parcels[j][i].num_business; nn++){
				land_parcels[j][i].Businesses[nn].building_num = -1;
				land_parcels[j][i].Businesses[nn].industry_type = 0;
				land_parcels[j][i].Businesses[nn].jobs_vacant = 0;
				land_parcels[j][i].Businesses[nn].employees = 0;
				land_parcels[j][i].Businesses[nn].production = 0;
				land_parcels[j][i].Businesses[nn].costs = 0;
				land_parcels[j][i].Businesses[nn].status = 0;
				land_parcels[j][i].Businesses[nn].emissions = 0;
				land_parcels[j][i].Businesses[nn].waste = 0;
			}
            
		}
        
		land_parcels[j][i].Businesses[n].building_num = (int)(buildnum[k]);
        
		/* Check that the building is a valid number */
		if(land_parcels[j][i].Businesses[n].building_num >= land_parcels[j][i].num_buildings){
			fatal(1, "%s - The building allocated to business %d at %f %f is greater than the number of building (%d) at that location\n",
                  name, land_parcels[j][i].Businesses[n].building_num,r3[k]. x, r3[k].y, land_parcels[j][i].num_buildings);
			abort();
		}
        
		//printf("%s at (%f,%f) entry k-%d land_parcels[%d][%d].Businesses[%d].building_num = %d\n", name, r3[k].x, r3[k].y, k, j, i, n, land_parcels[j][i].Businesses[n].building_num);
        
        
        
		land_parcels[j][i].Businesses[n].industry_type = (int)(buildtype[k]);
		land_parcels[j][i].Businesses[n].jobs_vacant = jvac[k];
		land_parcels[j][i].Businesses[n].employees = emp[k];
		land_parcels[j][i].Businesses[n].employees_base = land_parcels[j][i].Businesses[n].employees;
		land_parcels[j][i].Businesses[n].production = prod[k];
		land_parcels[j][i].Businesses[n].costs = bc[k];
		land_parcels[j][i].Businesses[n].status = bstat[k];
		land_parcels[j][i].Businesses[n].emissions = em[k];
		land_parcels[j][i].Businesses[n].waste = w[k];
		sec = land_parcels[j][i].Businesses[n].industry_type;
		Sectors[sec].num_businesses += 1;
        
	}
    
	// Check overall number of jobs
	for(int ns=0; ns<num_Sectors; ns++){
		double total = 0.0;
		for(int r=0; r<rows; r++){
			for(int c=0; c<cols; c++){
				for(n=0; n<land_parcels[r][c].num_business; n++){
					if(land_parcels[r][c].Businesses[n].industry_type == ns){
						total += land_parcels[r][c].Businesses[n].employees;
					}
				}
			}
		}
		if((Sectors[ns].employ_current_level != total) && (ns > schoolchild_id)){
			warning("Note that the number of jobs for %s sector %d mismatch with loaded number (%f) per business and overall booked level (%f) - ignore this message for home duties\n", name, ns, total, Sectors[ns].employ_current_level);
		}
	}
    
	delete tbl;
    
}

// Load major developments
void Urban::tbl2devgrid(Table *tbl)
{
	int uid = 0;
	//char key[256];
    
	char *position = PGetS(PARAM_NOR|PARAM_REQ,	name, classname, "default_position", NULL);
	int pos_col = tbl->GetColumnNum(position);
	if (pos_col < 0) fatal(1, "position not found");
	R3 *r3 = tbl->GetLColumn(pos_col);
	if (!r3) abort();
    
	double **nd = (double **)Calloc(num_Landuse, sizeof(double*));
	if(!nd) abort();
	for (int j = 0; j < num_Landuse; j++) {
		char *ndt = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Blocks", LandUseNames[j], "LocalLandUse", NULL);
        
		//printf("%s Looking for %s for LandUseNames: %s\n", name, ndt, LandUseNames[j]);
        
		nd[j] = tbl->GetFColumn(tbl->GetColumnNum(ndt));
		if(!nd[j]) {
			printf("%s Failed looking for %s for LandUseNames: %s\n", name, ndt, LandUseNames[j]);
			abort();
		}
	}
    
	int k, n;
	int GNR = tbl->GetNumRecords();
	//int GNC = tbl->GetNumColumns();
    
	for (k = 0; k < GNR; k++) {
		int i,j; // i corresponds to x ...
		xy2ij(r3[k].x, r3[k].y, &i, &j);
		if (i < 0 || i >= cols || j < 0 || j >= rows) {
			fatal(1, "location outside city limits");
		}
        
		for(n = 0; n<num_Landuse; n++){
			uid = Get_Land_ID(LandUseNames[n]);
			Major_Construction[j][i][uid] = nd[n][k];
		}
	}
	return;
}

// Load homes from its own tbl file
void Urban::load_homes(int tothouse, int totnum_people)
{
	int oldn = 0, nn = 0;
	int play_mum = 0;
	int numad = 0;
	int min_childage = 0;
	int max_age = 0;
	int this_age = 0;
	int this_sex = 0;
	int partner_age = 0;
	double check_value = 0.0;
	double step1 = 0.0;
	double step2 = 0.0;
	double time_step = 1.0;
    
	char *file = PGetS(PARAM_REQ, taxon, classname, "Household", "household_file", NULL);
	MTBL *tbl = new MTBL(file);
	if (!tbl) abort();
	process_parameters(tbl, taxon, classname, "tbl", NULL);
    
	char *position = PGetS(PARAM_NOR|PARAM_REQ,	name, classname, "Household", "default_position", NULL);
	int pos_col = tbl->GetColumnNum(position);
	if (pos_col < 0) fatal(1, "position not found");
	R3 *r3 = tbl->GetLColumn(pos_col);
	if (!r3) abort();
    
	// Household specific info
	char *bih = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "NumOnBlock", NULL);
	double *bin = tbl->GetFColumn(tbl->GetColumnNum(bih));
    
	char *bn = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "AddressNum", NULL);
	double *buildnum = tbl->GetFColumn(tbl->GetColumnNum(bn));
    
	//char *bi = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "Income", NULL);
	//double *inc = tbl->GetFColumn(tbl->GetColumnNum(bi));
    
	char *ht = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "HouseholdType", NULL);
	double *htype = tbl->GetFColumn(tbl->GetColumnNum(ht));
    
	char *dwt = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "DwellingType", NULL);
	double *dwel = tbl->GetFColumn(tbl->GetColumnNum(dwt));
    
	char *is = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "VacancyFlag", NULL);
	double *isvac = tbl->GetFColumn(tbl->GetColumnNum(is));
    
	char *fs = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "NumInhab", NULL);
	double *fsz = tbl->GetFColumn(tbl->GetColumnNum(fs));
    
	char *nc = PGetS(PARAM_NOR|PARAM_REQ, taxon, classname, "Household", "NumChild", NULL);
	double *chd = tbl->GetFColumn(tbl->GetColumnNum(nc));
    
	int totp = 0;
	int totbp = 0;
	int k, n, np, nh, nchild, j, i;
	int npp = 0;
	int free_check = 0;
	int GNR = tbl->GetNumRecords();
	//int GNC = tbl->GetNumColumns();
    
	//printf("%s loading houses\n", name);
    
	Output_Tot_Pop = 0;
	tot_pop = 0.0;
	for (k = 0; k < GNR; k++) {
		// i corresponds to x ...
		xy2ij(r3[k].x, r3[k].y, &i, &j);
		if (i < 0 || i >= cols || j < 0 || j >= rows) {
			fatal(1, "location outside city limits");
		}
        
		n = bin[k];
        
		// Realloc if necessary
		if(n >= land_parcels[j][i].num_houses){
			oldn = land_parcels[j][i].num_houses;
			if(oldn < 0)
				oldn = 0;
			land_parcels[j][i].num_houses = n+1;
			land_parcels[j][i].Household = (HouseInfo *)Realloc(land_parcels[j][i].Household,sizeof(HouseInfo)*(land_parcels[j][i].num_houses));
			if(!land_parcels[j][i].Household) abort();
            
			for(nn = oldn; nn<land_parcels[j][i].num_houses; nn++){
				memset(&land_parcels[j][i].Household[nn], 0, sizeof(HouseInfo));
				land_parcels[j][i].Household[nn].People = (PeopleInfo *)Calloc(max_Family_Size,sizeof(PeopleInfo));
				if(!land_parcels[j][i].Household[nn].People) abort();
                
				// Initialise new entries
				land_parcels[j][i].Household[nn].building_num = -1;
				land_parcels[j][i].Household[nn].house_type = -1;
				land_parcels[j][i].Household[nn].dwelling_type = -1;
				land_parcels[j][i].Household[nn].is_vacant = 1;
				land_parcels[j][i].Household[nn].family_size = 1;
				land_parcels[j][i].Household[nn].children = 0;
				land_parcels[j][i].Household[nn].infants = 0;
				land_parcels[j][i].Household[nn].income = 0.0;
				land_parcels[j][i].Household[nn].age_head = 0.0;
				land_parcels[j][i].Household[nn].repair_costs = 0.0;
                
				for(npp = 0; npp<max_Family_Size; npp++){
					land_parcels[j][i].Household[nn].People[npp].age = -1;
					land_parcels[j][i].Household[nn].People[npp].job_type = unemployed_id;
					land_parcels[j][i].Household[nn].People[npp].sex = male_id;
					land_parcels[j][i].Household[nn].People[npp].income = 0;
					land_parcels[j][i].Household[nn].People[npp].job_r = j;
					land_parcels[j][i].Household[nn].People[npp].job_c = i;
					land_parcels[j][i].Household[nn].People[npp].pregnant = 0;
					land_parcels[j][i].Household[nn].People[npp].retired = 0;
					land_parcels[j][i].Household[nn].People[npp].partner = -1;
					land_parcels[j][i].Household[nn].People[npp].married = 0;
					land_parcels[j][i].Household[nn].People[npp].living_with_partner = 0;
					land_parcels[j][i].Household[nn].People[npp].income = 0.0;
					land_parcels[j][i].Household[nn].People[npp].family_group = n;
					land_parcels[j][i].Household[nn].People[npp].moved_in = 1;
				}
			}
		}
        
		land_parcels[j][i].Household[n].building_num = (int)(buildnum[k]);
        
		if(land_parcels[j][i].Household[n].building_num > land_parcels[j][i].num_buildings)
			fatal(1,"%s has tried to load a house with a postbox (%d) greater than the number of buildings on the block (%d) - typo in input data most likely\n", name, land_parcels[j][i].Household[n].building_num, land_parcels[j][i].num_buildings);
        
		//land_parcels[j][i].Household[n].income = inc[k];
		land_parcels[j][i].Household[n].house_type = (int)(htype[k]);
		land_parcels[j][i].Household[n].dwelling_type = (int)(dwel[k]);
		land_parcels[j][i].Household[n].is_vacant = (int)(isvac[k]);
		land_parcels[j][i].Household[n].family_size = (int)(fsz[k]);
		land_parcels[j][i].Household[n].children = (int)(chd[k]);
        
		// Need to keep family within the max constraints
		if(land_parcels[j][i].Household[n].family_size > max_Family_Size)
			land_parcels[j][i].Household[n].family_size = max_Family_Size;
		if(land_parcels[j][i].Household[n].children > (land_parcels[j][i].Household[n].family_size - 1))
			land_parcels[j][i].Household[n].children = land_parcels[j][i].Household[n].family_size - 1;
		if(land_parcels[j][i].Household[n].children < 0)
			land_parcels[j][i].Household[n].children = 0;
        
		//printf("%s (%d,%d) household %d has %d children\n", name, j, i, n, land_parcels[j][i].Household[n].children);
        
		land_parcels[j][i].num_children += (double)(land_parcels[j][i].Household[n].children);
        
		totp += land_parcels[j][i].Household[n].family_size;
        
		// Create people info - start with adults
		numad = land_parcels[j][i].Household[n].family_size - land_parcels[j][i].Household[n].children; // Number of adults in the household
        
		// First do the kids
		min_childage = age_mature;
		for(nchild=0; nchild<land_parcels[j][i].Household[n].children; nchild++){
			np = nchild + numad;
			if(np > (max_Family_Size - 1))
				fatal(1,"%s tried to load too many children (%d) in cell j: %d, i: %d (x: %f, y: %f)\n", name, land_parcels[j][i].Household[n].children, j, i, r3[k].x, r3[k].y);
            
			// Find the sex
			check_value = kernel->urnd();
			if(check_value < 0.5){
				land_parcels[j][i].Household[n].People[np].sex = female_id;
				land_parcels[j][i].Household[n].People[np].future_children = (int)(range_children * lognorm_distrib(mu_children, sigma_children));
				if(land_parcels[j][i].Household[n].People[np].future_children > (max_Family_Size - 2))
					land_parcels[j][i].Household[n].People[np].future_children = max_Family_Size - 2;
				this_sex = female_id;
			} else {
				land_parcels[j][i].Household[n].People[np].sex = male_id;
				this_sex = male_id;
			}
            
			// Find the age
			this_age = GetNewAge(1, 0, 0, 0, this_sex);
			land_parcels[j][i].Household[n].People[np].age = this_age;
            
			//land_parcels[j][i].Household[n].People[np].age = (int)(floor(kernel->urnd() * age_mature));
			//This was replaced by read-in age distribution call as getting erroneous age structure
			if(min_childage > land_parcels[j][i].Household[n].People[np].age)
				min_childage = land_parcels[j][i].Household[n].People[np].age;
			land_parcels[j][i].Household[n].People[np].time_next_birth = DBL_MAX;
            
			if (land_parcels[j][i].Household[n].People[np].age < 5){
				land_parcels[j][i].Household[n].People[np].job_type = child_id;
				land_parcels[j][i].Household[n].People[np].income = Sectors[child_id].wage_rate;
				land_parcels[j][i].Household[n].infants += 1.0;
			} else {
				land_parcels[j][i].Household[n].People[np].job_type = schoolchild_id;
				land_parcels[j][i].Household[n].People[np].income = Sectors[schoolchild_id].wage_rate;
			}
            
			// Zero everything else
			land_parcels[j][i].Household[n].People[np].job_r = j;
			land_parcels[j][i].Household[n].People[np].job_c = i;
			land_parcels[j][i].Household[n].People[np].pregnant = 0;
			land_parcels[j][i].Household[n].People[np].retired = 0;
			land_parcels[j][i].Household[n].People[np].partner = -1;
			land_parcels[j][i].Household[n].People[np].married = 0;
			land_parcels[j][i].Household[n].People[np].living_with_partner = 0;
			land_parcels[j][i].Household[n].People[np].income = 0.0;
			land_parcels[j][i].Household[n].People[np].family_group = n;
			land_parcels[j][i].Household[n].People[np].moved_in = 1;
		}
        
		// Now do the adults
		land_parcels[j][i].Household[n].income = 0.0;
		for(np=0; np<numad; np++){
			// Begin with parents and then deal with other adults
			switch(np){
                case 0: // First adult - primary parent if have children
                    free_check = 1;
                    if(land_parcels[j][i].Household[n].children){
                        // Constrain age based on age of youngest child
                        //land_parcels[j][i].Household[n].People[np].age = age_mature + kernel->urnd() * (max_reprod_length + min_childage);
                        //This was replaced by read-in age distribution call as getting erroneous age structure
                        this_age = GetNewAge(0, 0, 1, min_childage, this_sex);
                    } else {
                        //land_parcels[j][i].Household[n].People[np].age = age_mature + kernel->urnd() * max_life;
                        //This was replaced by read-in age distribution call as getting erroneous age structure
                        this_age = GetNewAge(0, 0, 0, 0, this_sex);
                    }
                    land_parcels[j][i].Household[n].People[np].age = this_age;
                    break;
                case 1: // Main partner (if there is one)
                    free_check = 1;
                    land_parcels[j][i].Household[n].People[np].partner = -1;
                    land_parcels[j][i].Household[n].People[np].married = 0;
                    land_parcels[j][i].Household[n].People[np].living_with_partner = 0;
                    
                    check_value = kernel->urnd();
                    if(land_parcels[j][i].Household[n].children){
                        if(check_value < probab_married_with_children){
                            free_check = 0;
                            land_parcels[j][i].Household[n].People[np].partner = 0; // First person in family list
                            land_parcels[j][i].Household[n].People[np].married = 1;
                            land_parcels[j][i].Household[n].People[np].living_with_partner = 1;
                        }
                    } else {
                        if(check_value < probab_married_without_children){
                            free_check = 0;
                            land_parcels[j][i].Household[n].People[np].partner = 0; // First person in family list
                            land_parcels[j][i].Household[n].People[np].married = 1;
                            land_parcels[j][i].Household[n].People[np].living_with_partner = 1;
                        }
                    }
                    
                    // If married then constrain age based on child otherwise, base it on the age of partner, else anything adult is ok
                    if(!free_check){
                        if(land_parcels[j][i].Household[n].children){
                            this_age = GetNewAge(0, 0, 1, min_childage, this_sex); // As for partner 0 above
                        } else {
                            partner_age = land_parcels[j][i].Household[n].People[0].age;
                            this_age = GetNewAge(0, partner_age, 1, min_childage, this_sex); // Constrained to be within age_variance of partner 0 above
                        }
                    } else {
                        //land_parcels[j][i].Household[n].People[np].age = age_mature + kernel->urnd() * max_life;
                        this_age = GetNewAge(0, 0, 0, 0, this_sex);
                    }
                    land_parcels[j][i].Household[n].People[np].age = this_age;
                    
                    break;
                default: // All other adults - assuming no additional married couples
                    free_check = 1;
                    land_parcels[j][i].Household[n].People[np].partner = -1;
                    land_parcels[j][i].Household[n].People[np].married = 0;
                    land_parcels[j][i].Household[n].People[np].living_with_partner = 0;
                    this_age = GetNewAge(0, 0, 0, 0, this_sex);
                    land_parcels[j][i].Household[n].People[np].age = this_age;
                    break;
			}
            
			// Find if retired or not
			if(land_parcels[j][i].Household[n].People[np].age > age_retirement){
				land_parcels[j][i].Household[n].People[np].retired = 1;
			}
            
			// Find max_age of the family
			if(land_parcels[j][i].Household[n].People[np].age > max_age){
				max_age = land_parcels[j][i].Household[n].People[np].age;
			}
            
			// Find sex and reproductive state
			check_value = kernel->urnd();
			play_mum = 0;
			if(free_check){
				// Could be either sex equally
				if(check_value < 0.5){
					land_parcels[j][i].Household[n].People[np].sex = female_id;
					play_mum = 1;
				} else
					land_parcels[j][i].Household[n].People[np].sex = male_id;
			} else {
				// Partially dependent on the sex of the partner - which is assumed to be stored in slot 0 (assumes one married couple per household)
				if(check_value < prop_homosexual)
					land_parcels[j][i].Household[n].People[np].sex = land_parcels[j][i].Household[n].People[0].sex;
				else
					land_parcels[j][i].Household[n].People[np].sex = abs(land_parcels[j][i].Household[n].People[0].sex - 1); // Given binary sex this will produce the opposite sex spouse
				play_mum = 1; // As one of the couple will act in "mother role" for now (numerical convenience, either adult could be the actual reproductive parent)
			}
            
			if(play_mum){
				check_value = kernel->urnd();
				// Only add extra children if not childless
				if(land_parcels[j][i].Household[n].People[np].age < age_max_reprod){
					land_parcels[j][i].Household[n].People[np].future_children = (int)(range_children * lognorm_distrib(mu_children, sigma_children)) - land_parcels[j][i].Household[n].children;
					if(land_parcels[j][i].Household[n].People[np].future_children > (max_Family_Size - 2))
						land_parcels[j][i].Household[n].People[np].future_children = max_Family_Size - 2;
					land_parcels[j][i].Household[n].People[np].future_children -= land_parcels[j][i].Household[n].children;
					if(land_parcels[j][i].Household[n].People[np].future_children <= 0) {
						land_parcels[j][i].Household[n].People[np].future_children = 0;
						land_parcels[j][i].Household[n].People[np].time_next_birth = DBL_MAX;
					}
                    
					if(land_parcels[j][i].Household[n].People[np].future_children > 0){
						step1 = (double)ceil(age_max_reprod - land_parcels[j][i].Household[n].People[np].age - land_parcels[j][i].Household[n].People[np].future_children); // So have space to have that many children (1 per reproductive year allowed for)
						if(land_parcels[j][i].Household[n].children > 0) // If already have children then don't want them too far apart
							check_value = time_between_children;
						else
							check_value = DBL_MAX;
						time_step = Min(check_value,step1);
						step2 = kernel->urnd() * time_step * Times::YEAR;	// As first step in years and now need to convert to model time units
						land_parcels[j][i].Household[n].People[np].time_next_birth = start_at + step2;
                        
						//if(!strcmp("carnarvon",name))
						//	printf("%s (%d,%d) house %d person %d has next birth at year %f - future_child: %d\n", name, j, i, n, np, step2 / Times::YEAR, land_parcels[j][i].Household[n].People[np].future_children);
                        
					}
					if(land_parcels[j][i].Household[n].People[np].time_next_birth < (start_at + Times::YEAR)){
						// Will give birth within the next year
						land_parcels[j][i].Household[n].People[np].pregnant = 1;
					}
				} else {
					land_parcels[j][i].Household[n].People[np].future_children = 0;
					land_parcels[j][i].Household[n].People[np].time_next_birth = DBL_MAX;
				}
			}
            
			land_parcels[j][i].Household[n].People[np].family_group = n;
			land_parcels[j][i].Household[n].People[np].moved_in = 1;
            
			land_parcels[j][i].Household[n].income += land_parcels[j][i].Household[n].People[np].income;
            
		}
		land_parcels[j][i].Household[n].age_head = max_age;
	}
    
	// Check numbers add up
	totbp = 0;
	if(totp != totnum_people){
		warning("In %s check your inhabitants per block vs number of people listed in households for each block, something is a miss", name);
		for(j=0; j<rows; j++){
			for(i=0; i<cols; i++){
				totbp = 0;
				for(nh=0; nh<land_parcels[j][i].num_houses; nh++){
					totbp += land_parcels[j][i].Household[nh].family_size;
				}
				if(totbp != land_parcels[j][i].num_inhabitants){
					//fatal(1,"Mismatch in cell (%d,%d) as sum families is %d and num_inhab given is %d", j, i, totbp, land_parcels[j][i].num_inhabitants);
					warning("Mismatch in cell (%d,%d) as sum families is %d and num_inhab given is %d - resetting num_inhab to %d", j, i, totbp, land_parcels[j][i].num_inhabitants, totbp);
					land_parcels[j][i].num_inhabitants = totbp;
				}
				tot_pop += (double)(land_parcels[j][i].num_inhabitants);
				//if(!strcmp("carnarvon",name))
				//	printf("%s has tot_pop: %f (inhab: %d)\n", name, tot_pop, land_parcels[j][i].num_inhabitants);
			}
		}
	}
    
	// Allocate jobs and load up spare beds before finish
	JobsPerHome();
	LoadBeds();
    
	delete tbl;
    
}

void Urban::init_grid()
{
	int ncount = num_units_per_parcel;
	int n = 0;
	int j = 0;
    
	// Init grid
	if (land_parcels) Free(land_parcels);
	land_parcels = (urban_grid**)Calloc(rows, sizeof(*land_parcels));
	if (!land_parcels) abort();
    
	for (int r = 0;r<rows;r++) {
		land_parcels[r] = (urban_grid*)Calloc(cols, sizeof(**land_parcels));
		if (!land_parcels[r]) abort();
		for (int c = 0;c<cols;c++) {
			land_parcels[r][c].is_valid = 0;
			land_parcels[r][c].num_dev = 0;
			land_parcels[r][c].num_type = 0;
			land_parcels[r][c].units_used = 0;
			land_parcels[r][c].residential_area = 0.0;
			land_parcels[r][c].non_residential_area = 0.0;
			land_parcels[r][c].num_children = 0.0;
			land_parcels[r][c].num_damaged = 0;
			land_parcels[r][c].damage_intensity = 0.0;
            
			// Development related - assume can only have one new development per unit of land in a parcel
			if(land_parcels[r][c].new_dev_type) Free(land_parcels[r][c].new_dev_type);
			land_parcels[r][c].new_dev_type = (int *)Calloc(ncount,sizeof(int));
			if(!land_parcels[r][c].new_dev_type) abort();
            
			if(land_parcels[r][c].new_dev_jobtype) Free(land_parcels[r][c].new_dev_jobtype);
			land_parcels[r][c].new_dev_jobtype = (int *)Calloc(ncount,sizeof(int));
			if(!land_parcels[r][c].new_dev_jobtype) abort();
            
			if(land_parcels[r][c].new_dev_done) Free(land_parcels[r][c].new_dev_done);
			land_parcels[r][c].new_dev_done = (int *)Calloc(ncount,sizeof(int));
			if(!land_parcels[r][c].new_dev_done) abort();
            
			if(land_parcels[r][c].new_dev_build_type) Free(land_parcels[r][c].new_dev_build_type);
			land_parcels[r][c].new_dev_build_type = (int *)Calloc(ncount,sizeof(int));
			if(!land_parcels[r][c].new_dev_build_type) abort();
            
			if(land_parcels[r][c].new_dev_time_open) Free(land_parcels[r][c].new_dev_time_open);
			land_parcels[r][c].new_dev_time_open = (double *)Calloc(ncount,sizeof(double));
			if(!land_parcels[r][c].new_dev_time_open) abort();
            
			// Sector related
			if(land_parcels[r][c].rel_value) Free(land_parcels[r][c].rel_value);
			land_parcels[r][c].rel_value = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].rel_value) abort();
            
			if(land_parcels[r][c].job_rating) Free(land_parcels[r][c].job_rating);
			land_parcels[r][c].job_rating = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].job_rating) abort();
            
			if(land_parcels[r][c].potential_employee_pool) Free(land_parcels[r][c].potential_employee_pool);
			land_parcels[r][c].potential_employee_pool = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].potential_employee_pool) abort();
            
			if(land_parcels[r][c].sector_present) Free(land_parcels[r][c].sector_present);
			land_parcels[r][c].sector_present = (int *)Calloc(num_Sectors,sizeof(int));
			if(!land_parcels[r][c].sector_present) abort();
            
			if(land_parcels[r][c].localisation) Free(land_parcels[r][c].localisation);
			land_parcels[r][c].localisation = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].localisation) abort();
            
			if(land_parcels[r][c].business_profile) Free(land_parcels[r][c].business_profile);
			land_parcels[r][c].business_profile = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].business_profile) abort();
            
			if(land_parcels[r][c].tot_vacant_jobs) Free(land_parcels[r][c].tot_vacant_jobs);
			land_parcels[r][c].tot_vacant_jobs = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].tot_vacant_jobs) abort();
            
			if(land_parcels[r][c].new_vacancies) Free(land_parcels[r][c].new_vacancies);
			land_parcels[r][c].new_vacancies = (double *)Calloc(num_Sectors,sizeof(double));
			if(!land_parcels[r][c].new_vacancies) abort();
            
			// Income related
			if(land_parcels[r][c].rel_residential_value) Free(land_parcels[r][c].rel_residential_value);
			land_parcels[r][c].rel_residential_value = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].rel_residential_value) abort();
            
			if(land_parcels[r][c].home_rating) Free(land_parcels[r][c].home_rating);
			land_parcels[r][c].home_rating = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].home_rating) abort();
            
			if(land_parcels[r][c].family_rating) Free(land_parcels[r][c].family_rating);
			land_parcels[r][c].family_rating = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].family_rating) abort();
            
			if(land_parcels[r][c].income_profile) Free(land_parcels[r][c].income_profile);
			land_parcels[r][c].income_profile = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].income_profile) abort();
            
			if(land_parcels[r][c].income_potential_profile) Free(land_parcels[r][c].income_potential_profile);
			land_parcels[r][c].income_potential_profile = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].income_potential_profile) abort();
            
			if(land_parcels[r][c].employment_opportunities) Free(land_parcels[r][c].employment_opportunities);
			land_parcels[r][c].employment_opportunities = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].employment_opportunities) abort();
            
			// Land use related
			if(land_parcels[r][c].land_use) Free(land_parcels[r][c].land_use);
			land_parcels[r][c].land_use = (int *)Calloc(num_Landuse,sizeof(int));
			if(!land_parcels[r][c].land_use) abort();
            
			if(land_parcels[r][c].dev_possible) Free(land_parcels[r][c].dev_possible);
			land_parcels[r][c].dev_possible = (int *)Calloc(num_Landuse,sizeof(int));
			if(!land_parcels[r][c].dev_possible) abort();
            
			if(land_parcels[r][c].dev_plan) Free(land_parcels[r][c].dev_plan);
			land_parcels[r][c].dev_plan = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].dev_plan) abort();
            
			if(land_parcels[r][c].dev_value) Free(land_parcels[r][c].dev_value);
			land_parcels[r][c].dev_value = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].dev_value) abort();
            
			if(land_parcels[r][c].exp_price) Free(land_parcels[r][c].exp_price);
			land_parcels[r][c].exp_price = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].exp_price) abort();
            
			if(land_parcels[r][c].exp_cost) Free(land_parcels[r][c].exp_cost);
			land_parcels[r][c].exp_cost = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].exp_cost) abort();
            
			if(land_parcels[r][c].gen_layout) Free(land_parcels[r][c].gen_layout);
			land_parcels[r][c].gen_layout = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].gen_layout) abort();
            
			if(land_parcels[r][c].suitability) Free(land_parcels[r][c].suitability);
			land_parcels[r][c].suitability = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].suitability) abort();
            
			if(land_parcels[r][c].accessibility) Free(land_parcels[r][c].accessibility);
			land_parcels[r][c].accessibility = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].accessibility) abort();
            
			if(land_parcels[r][c].neighbours) Free(land_parcels[r][c].neighbours);
			land_parcels[r][c].neighbours = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].neighbours) abort();
            
			if(land_parcels[r][c].value) Free(land_parcels[r][c].value);
			land_parcels[r][c].value = (double *)Calloc(num_Landuse,sizeof(double));
			if(!land_parcels[r][c].value) abort();
            
			// Output related
			if(land_parcels[r][c].output_rel_income) Free(land_parcels[r][c].output_rel_income);
			land_parcels[r][c].output_rel_income = (double *)Calloc(num_Incomes,sizeof(double));
			if(!land_parcels[r][c].output_rel_income) abort();
            
			if(land_parcels[r][c].output_rel_employment) Free(land_parcels[r][c].output_rel_employment);
			land_parcels[r][c].output_rel_employment = (double *)Calloc(Onum_jobs,sizeof(double));
			if(!land_parcels[r][c].output_rel_employment) abort();
            
			if(land_parcels[r][c].output_rel_family_type) Free(land_parcels[r][c].output_rel_family_type);
			land_parcels[r][c].output_rel_family_type = (double *)Calloc(Onum_families,sizeof(double));
			if(!land_parcels[r][c].output_rel_family_type) abort();
            
			if(land_parcels[r][c].output_rel_use) Free(land_parcels[r][c].output_rel_use);
			land_parcels[r][c].output_rel_use = (double *)Calloc(Onum_uses,sizeof(double));
			if(!land_parcels[r][c].output_rel_use) abort();
            
			// embedded data structures
			if(land_parcels[r][c].zoning) Free(land_parcels[r][c].zoning);
			land_parcels[r][c].zoning = (ZoningScheme *)Calloc(num_Landuse,sizeof(ZoningScheme));
			if(!land_parcels[r][c].zoning) abort();
            
			for(n = 0; n<num_Landuse; n++){
				if(land_parcels[r][c].zoning[n].public_rating) Free(land_parcels[r][c].zoning[n].public_rating);
				land_parcels[r][c].zoning[n].public_rating = (double *)Calloc(num_Incomes,sizeof(double));
				if(!land_parcels[r][c].zoning[n].public_rating) abort();
                
				land_parcels[r][c].zoning[n].interim_amt = 0;
				land_parcels[r][c].zoning[n].council_amt = 0;
				land_parcels[r][c].zoning[n].desired_amt = 0.0;
				land_parcels[r][c].zoning[n].current_amt = 0.0;
				land_parcels[r][c].zoning[n].density_allowed = 0.0;
				land_parcels[r][c].zoning[n].council_rating = 0.0;
				land_parcels[r][c].zoning[n].enviro_rating = 0.0;
                
				for(j=0; j<num_Incomes; j++){
					land_parcels[r][c].zoning[n].public_rating[j] = 0.0;
				}
			}
            
			if(land_parcels[r][c].enviro) Free(land_parcels[r][c].enviro);
			land_parcels[r][c].enviro = (EnviroInfo *)Calloc(1,sizeof(EnviroInfo));
			if(!land_parcels[r][c].enviro) abort();
            
			if(land_parcels[r][c].RankCell) Free(land_parcels[r][c].RankCell);
			land_parcels[r][c].RankCell = (RankInfo *)Calloc(num_Landuse,sizeof(RankInfo));
			if(!land_parcels[r][c].RankCell) abort();
		}
	}
    
	return;
}

/* What properties does the agent support, for example:
 * ATTR = have attributes
 * RESET = can be reset
 * REINIT = can be reinitialised
 * STATE = the system state can be saved and restored
 *
 * See documentation (Yes Roger must right that) for list of these properties
 */
int Urban::Compatibility()
{
	return RWEnvironment::Compatibility() & Influence::Compatibility() & (PRODATTR);
}

/***************************************************** Get and Set related ******************************************************/

/* Used to get an attribute value - decodes request and gets
 * attribute value locally if appropriate otherwise (as in this
 * case) it passes it to parent classes.
 */
void *Urban::Get(int attribute, void *args, int args_size, void *data, int *size)
{
    
	double d;
	double *da;
	R3 r3;
	R3 *rp;
	da = (double *)args;
    
	if (Influence::Isa(attribute))
		return Influence::Get(attribute, args, args_size, data, size);
    
	if (RWEnvironment::Isa(attribute))
		return RWEnvironment::Get(attribute, args, args_size, data, size);
    
	if (attribute & 0x01000) { // must be a getDetail... call
		double t;
		int detail, nprop;
		assert(args_size == sizeof(R3) + 2 * sizeof(int));
		t = *(double *)args;
		rp = (R3 *)((double *)args + 1);
		detail = ((int *)(rp+1))[0];
		nprop = ((int *)(rp+1))[1];
		d = getDetailValue(t, *rp, detail, nprop);
		return GetReturn(data, size, &d, sizeof(double));
	}
	else {
		switch(attribute) {
			case ATTR_URBAN_TOTPROD:
			case ATTR_URBAN_TOTEMPLOY:
			case ATTR_URBAN_TOTWAGES:
			case ATTR_URBAN_TOTVALADD:
			case ATTR_URBAN_TOTPOP:
			case ATTR_URBAN_TOTDUMP:
			case ATTR_URBAN_TOTRECYCLE:
			case ATTR_URBAN_TOTMIGRANT:
			case ATTR_URBAN_PROPINFRASTRUCT:
			case ATTR_URBAN_PROPNATURE:
			case ATTR_URBAN_PROPRESID:
			case ATTR_URBAN_PROPCOMM:
			case ATTR_URBAN_PROPCONST:
			case ATTR_URBAN_PROPVAC:
			case ATTR_URBAN_OILPOP:
				assert(args_size == sizeof(R3));
				d = subjective_time;
				d = getValue(d, *(R3 *)args, attribute);
				return GetReturn(data, size, &d, sizeof(double));
				assert(args_size == 2 * sizeof(int));
			default:
				/* As no extra attributes defined should be able
				 to pick up info needed from calls above
				 */
				fprintf(stderr, "Trying to call %s for attribute %d\n", name, attribute);
				abort();
		}
	}
    
	/* Should never really get here so abort if you do */
	fprintf(stderr, "How did I get here in Get call for %s\n", name);
	abort();
    
	return 0;
    
}

/*--   int Urban::Set(int attribute, void *data, int size)  */
/* Used to set an attribute value - decodes request and sets
 * attribute locally if appropriate otherwise (as in this
 * case) it passes it to parent classes. See Animal for an example.
 */

int Urban::Set(int attribute, void *data, int size)
{
	if (Influence::Isa(attribute))
		return Influence::Set(attribute, data, size);
	else
		return RWEnvironment::Set(attribute, data, size);
}


#warning is more required of GetState and SetState for Urban given it has things RWEnvironment doesnt

/* This routine creates a static copy of the agent for other things to integrate
 * (this can be used to create a dynamic agent from the info, but the actual
 * copy can not be executed as is though); its how info about the agent can be
 * passed around.
 */
void *Urban::GetState(int *sz)
{
	void *v[2];
	int l[2];
    
	v[0] = RWEnvironment::GetState(&l[0]);
	if (llprj)
		v[1] = llprj->GetState(&l[1]);
	else
		v[1] = 0, l[1] = 0;
    
	void *d = pack_mem(v, l, 2, sz);
	if (v[0])
		Free(v[0]);
	if (v[1])
		Free(v[1]);
	return d;
}

/* This takes structure output from GetState and makes the running agent
 * (agent calling for the state) have those properties (i.e. that's how it
 * populates its data structure).
 */
void Urban::SetState(void *d, int sz)
{
	void **v;
	int *l;
    
	int n = unpack_mem(d, sz, &v, &l);
	assert(n == 2);
	RWEnvironment::SetState(v[0], l[0]);
	if (llprj)
		delete llprj;
	llprj = 0;
	if (v[1])
		llprj = new CS(v[1], l[1]);
	Free(v);
	Free(l);
}

/*---------------------------- Get and Set Oil and gas industry residents -----------------*/
double Urban::GetResidents(KID2(xid), double t)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) getResidents( t );
#else
	abort();
#endif
}

double Urban::getResidents(double t)
{
	double ans = 0.0;
    
	if(!tot_oilbeds) ans = (double)(tot_swingshift);
	else ans = tot_oilbeds;
    
	return ans;
}


int Urban::SetResidents(KID2(xid), double t, double value, int check)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) setResidents( t, value, check );
#else
	abort();
#endif
}

int Urban::setResidents(double t, double d, int check)
{
	if(!check)
		tot_swingshift = d;  // First oil company so initialise the value
	else
		tot_swingshift += d; // Otherwise add to it
    
	return 1;
}

/*---------------------------- Get Layer information --------------------------------------*/

int Urban::GetNumLayers(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getNumLayers();
#else
	abort();
#endif
}

int Urban::getNumLayers(){ return 15; }


double Urban::getValue(double t, R3 loc, int layer)
{
	int r, c;
	xy2ij(loc.x, loc.y, &c, &r);
    
	if ((r < 0) || (c < 0)) {
		fprintf(stderr, "Invalid col or row id - too small\n");
		abort();
	} else if ((r >= rows) || (c >= cols)) {
		fprintf(stderr, "Invalid col or row id - too large\n");
		abort();
	} else if (layer < 0 || layer >= getNumLayers()) {
		fprintf(stderr, "Invalid number of layers\n");
		abort();
	}
    
	switch (layer) {
		case ATTR2LAYER(ATTR_URBAN_TOTPROD):
			return tot_prod;
		case ATTR2LAYER(ATTR_URBAN_TOTEMPLOY):
			return tot_jobs;
		case ATTR2LAYER(ATTR_URBAN_TOTWAGES):
			return tot_wages;
		case ATTR2LAYER(ATTR_URBAN_TOTVALADD):
			return 0.0; // Nothing to do for now
		case ATTR2LAYER(ATTR_URBAN_TOTPOP):
			return tot_pop;
		case ATTR2LAYER(ATTR_URBAN_TOTDUMP):
			return Tot_Utilities[solid_id].tot_landfill;
		case ATTR2LAYER(ATTR_URBAN_TOTRECYCLE):
			return Tot_Utilities[solid_id].tot_recycle;
		case ATTR2LAYER(ATTR_URBAN_TOTMIGRANT):
			return tot_migrants;
		case ATTR2LAYER(ATTR_URBAN_PROPINFRASTRUCT):
			return land_parcels[r][c].output_rel_use[Oinfrast_use_id];
		case ATTR2LAYER(ATTR_URBAN_PROPNATURE):
			return land_parcels[r][c].output_rel_use[Onat_use_id];
		case ATTR2LAYER(ATTR_URBAN_PROPRESID):
			return land_parcels[r][c].output_rel_use[Ores_use_id];
		case ATTR2LAYER(ATTR_URBAN_PROPCOMM):
			return land_parcels[r][c].output_rel_use[Ocomm_use_id];
		case ATTR2LAYER(ATTR_URBAN_PROPCONST):
			return land_parcels[r][c].output_rel_use[Oconstruct_id];
		case ATTR2LAYER(ATTR_URBAN_PROPVAC):
			return land_parcels[r][c].output_rel_use[Ovac_id];
		case ATTR2LAYER(ATTR_URBAN_OILPOP):
			return tot_swingshift;
		default:
			abort();
	}
}

double Urban::GetValue(KID2(xid), double t,  R3 l, int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) getValue(t, l, layer);
#else
	abort();
#endif
}

int Urban::setValue(double t, R3 loc, int layer, double d)
{
	int r, c;
	xy2ij(loc.x, loc.y, &c, &r);
    
	if ((r < 0) || (c < 0)) {
		fprintf(stderr, "Invalid col or row id - too small\n");
		abort();
	} else if ((r >= rows) || (c >= cols)) {
		fprintf(stderr, "Invalid col or row id - too large\n");
		abort();
	} else if (layer < 0 || layer >= getNumLayers()) {
		fprintf(stderr, "Invalid number of layers\n");
		abort();
	}
    
	switch (layer) {
		case ATTR2LAYER(ATTR_URBAN_TOTPROD):
			tot_prod = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTEMPLOY):
			tot_jobs = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTWAGES):
			tot_wages = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTVALADD):
			// Nothing to do for now
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTPOP):
			tot_pop = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTDUMP):
			Tot_Utilities[solid_id].tot_landfill = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTRECYCLE):
			Tot_Utilities[solid_id].tot_recycle = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_TOTMIGRANT):
			tot_migrants = d;
			break;
		case ATTR2LAYER(ATTR_URBAN_PROPINFRASTRUCT):
		case ATTR2LAYER(ATTR_URBAN_PROPNATURE):
		case ATTR2LAYER(ATTR_URBAN_PROPRESID):
		case ATTR2LAYER(ATTR_URBAN_PROPCOMM):
		case ATTR2LAYER(ATTR_URBAN_PROPCONST):
		case ATTR2LAYER(ATTR_URBAN_PROPVAC):
			fatal(1,"For now don't set what are output tracking variables - if do want to use it for dynamic development pathways add code");
			break;
		case ATTR2LAYER(ATTR_URBAN_OILPOP):
			tot_swingshift = (int)(d);
			break;
		default:
			abort();
			break;
	}
    
	return 0;
}

int Urban::SetValue( KID2( xid ), double t, R3 loc,
                    int layer, double value )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) setValue( t, loc, layer, value );
#else
	abort();
#endif
}

char *Urban::getLayerName (int layer) {
    assert( layer >= 0 );
    assert( layer < getNumLayers());
	switch(layer) {
        case ATTR2LAYER(ATTR_URBAN_TOTPROD): return Strdup("production");
        case ATTR2LAYER(ATTR_URBAN_TOTEMPLOY): return Strdup("employment");
        case ATTR2LAYER(ATTR_URBAN_TOTWAGES): return Strdup("wages");
        case ATTR2LAYER(ATTR_URBAN_TOTVALADD): return Strdup("valueadded");
        case ATTR2LAYER(ATTR_URBAN_TOTPOP): return Strdup("population");
        case ATTR2LAYER(ATTR_URBAN_TOTDUMP): return Strdup("landfill");
        case ATTR2LAYER(ATTR_URBAN_TOTRECYCLE): return Strdup("recycling");
        case ATTR2LAYER(ATTR_URBAN_TOTMIGRANT): return Strdup("migrants");
        case ATTR2LAYER(ATTR_URBAN_PROPINFRASTRUCT): return Strdup("prop_infrastruct");
        case ATTR2LAYER(ATTR_URBAN_PROPNATURE): return Strdup("prop_natureland");
        case ATTR2LAYER(ATTR_URBAN_PROPRESID): return Strdup("prop_residential");
        case ATTR2LAYER(ATTR_URBAN_PROPCOMM): return Strdup("prop_commercial");
        case ATTR2LAYER(ATTR_URBAN_PROPCONST): return Strdup("prop_construct");
        case ATTR2LAYER(ATTR_URBAN_PROPVAC): return Strdup("prop_vacant");
        case ATTR2LAYER(ATTR_URBAN_OILPOP): return Strdup("swingshift");
	}
	return 0;
}

char *Urban::GetLayerName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getLayerName(layer);
#else
	abort();
#endif
}

int Urban::getLayerNum(char *layername) {
	if (!strcmp(layername, "production")) return ATTR2LAYER(ATTR_URBAN_TOTPROD);
	else if (!strcmp(layername, "employment")) return ATTR2LAYER(ATTR_URBAN_TOTEMPLOY);
	else if (!strcmp(layername, "wages")) return ATTR2LAYER(ATTR_URBAN_TOTWAGES);
	else if (!strcmp(layername, "valueadded")) return ATTR2LAYER(ATTR_URBAN_TOTVALADD);
	else if (!strcmp(layername, "population")) return ATTR2LAYER(ATTR_URBAN_TOTPOP);
	else if (!strcmp(layername, "landfill")) return ATTR2LAYER(ATTR_URBAN_TOTDUMP);
	else if (!strcmp(layername, "recycling")) return ATTR2LAYER(ATTR_URBAN_TOTRECYCLE);
	else if (!strcmp(layername, "migrants")) return ATTR2LAYER(ATTR_URBAN_TOTMIGRANT);
	else if (!strcmp(layername, "prop_infrastruct")) return ATTR2LAYER(ATTR_URBAN_PROPINFRASTRUCT);
	else if (!strcmp(layername, "prop_natureland")) return ATTR2LAYER(ATTR_URBAN_PROPNATURE);
	else if (!strcmp(layername, "prop_residential")) return ATTR2LAYER(ATTR_URBAN_PROPRESID);
	else if (!strcmp(layername, "prop_commercial")) return ATTR2LAYER(ATTR_URBAN_PROPCOMM);
	else if (!strcmp(layername, "prop_construct")) return ATTR2LAYER(ATTR_URBAN_PROPCONST);
	else if (!strcmp(layername, "prop_vacant")) return ATTR2LAYER(ATTR_URBAN_PROPVAC);
	else if (!strcmp(layername, "swingshift")) return ATTR2LAYER(ATTR_URBAN_OILPOP);
	else return -1;
	abort();
}

int Urban::GetLayerNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getLayerNum(layername);
#else
	abort();
#endif
}

/*---    Need to return x, y back to anotehr agent  */

int Urban::Getij2xy(KID2 (xid), int c, int r, double *x, double *y)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getij2xy(c, r, x, y);
#else
	abort();
#endif
}

/*---    void Urban::ij2xy(int c, int r, double *x, double *y)  */

int Urban::getij2xy(int c, int r, double *x, double *y)
{
	ij2xy(c,r,x,y);
	return 1;
}

int Urban::ResetEconCounters(KID2( xid ))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)resetEconCounters();
#else
	abort();
#endif
}

int Urban::resetEconCounters()
{
	// Set flags so reset economic counters
	Reset_Econ = 1;
	return 1;
}

/*------------------------ Indicative location -------------------------------------*/

R3 Urban::GetLocation( KID2( xid ) )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getLocation();
#else
	abort();
#endif
}

R3 Urban::getLocation()
{
	return CBD_loc;
}

/*---------------------------- Get Layer details --------------------------------------*/
/*---    int Urban::getNumDetailLayers()   */

int Urban::getNumDetailLayers() { return num_Sectors; }

int Urban::GetNumDetailLayers(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getNumDetailLayers();
#else
	abort();
#endif
}

/*---    int Urban::getNumDetails()   */

int Urban::getNumDetails() { return 5; }

int Urban::GetNumDetails(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getNumDetails();
#else
	abort();
#endif
}

/*---	  double Urban::GetDetailValue(KID2(xid), double t,  R3 l, int detail, int layer)	*/

double Urban::GetDetailValue(KID2(xid), double t,  R3 l, int detail, int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) getDetailValue(t, l, detail, layer);
#else
	abort();
#endif
}

/*---    double Urban::getDetailValue(double t, R3 loc, int detail, int nprop)   */

double Urban::getDetailValue(double t, R3 loc, int detail, int nprop)
{
	int r, c;
	xy2ij(loc.x, loc.y, &c, &r);
    
	if ((r < 0) || (c < 0)) return DNaN;
	else if ((r >= rows) || (c >= cols)) return DNaN;
	else if (nprop < 0 || nprop >= getNumDetailLayers()) abort();
	else if (detail < 0 || detail >= getNumDetails()) abort();
    
	switch(detail) {
        case ATTR_URBAN_SECPROD:
            return Sectors[nprop].tot_production;
        case ATTR_URBAN_SECEMPLOY:
            return Sectors[nprop].tot_jobs_avail;
        case ATTR_URBAN_SECVALADD:
            return 0; // Nothing to do here as yet
        case ATTR_URBAN_SECWAGES:
            return Sectors[nprop].wages;
        case ATTR_URBAN_SECVACANT:
            return Sectors[nprop].employ_spare;
        case ATTR_URBAN_CAMPING:
        case ATTR_URBAN_CARAVAN:
        case ATTR_URBAN_BACKPACKER:
        case ATTR_URBAN_HOTEL:
        case ATTR_URBAN_RENTAL:
        case ATTR_URBAN_OTHER:
            return getAccomValue(t, detail);
        default:
            abort();
	}
}

/*---    int Urban::SetDetailValue(double t, R3 loc, int detail, int nprop, double d)   */

int Urban::SetDetailValue( KID2( xid ), double t, R3 loc, int detail, int layer, double value )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) setDetailValue( t, loc, detail, layer, value );
#else
	abort();
#endif
}


/*---    int Urban::setDetailValue(double t, R3 loc, int detail, int nprop, double d)   */

int Urban::setDetailValue(double t, R3 loc, int detail, int nprop, double d) {
	int r, c;
	xy2ij(loc.x, loc.y, &c, &r);
    
	if ((r < 0) || (c < 0)) return DNaN;
	else if ((r >= rows) || (c >= cols)) return DNaN;
	else if (nprop < 0 || nprop >= getNumDetailLayers()) abort();
	else if (detail < 0 || detail >= getNumDetails()) abort();
    
	switch(detail) {
		case ATTR_URBAN_SECPROD:
			Sectors[nprop].tot_production = d;
			break;
		case ATTR_URBAN_SECEMPLOY:
			Sectors[nprop].tot_jobs_avail = d;
			break;
		case ATTR_URBAN_SECVALADD:
            // Nothing to do here as yet
		case ATTR_URBAN_SECWAGES:
			Sectors[nprop].wages = d;
			break;
		case ATTR_URBAN_SECVACANT:
			Sectors[nprop].employ_spare = d;
			break;
		case ATTR_URBAN_CAMPING:
		case ATTR_URBAN_CARAVAN:
		case ATTR_URBAN_BACKPACKER:
		case ATTR_URBAN_HOTEL:
		case ATTR_URBAN_RENTAL:
		case ATTR_URBAN_OTHER:
            setAccomValue(t, detail, d);
            break;
		default:
			abort();
            break;
	}
    
	return 0;
}

/*---    char *Urban::getDetailName (int layer)   */

char *Urban::getDetailName (int layer) {
	switch(layer) {
        case ATTR_URBAN_SECPROD: return Strdup("sector_production");
        case ATTR_URBAN_SECEMPLOY: return Strdup("sector_employment");
        case ATTR_URBAN_SECVALADD: return Strdup("sector_valueadded");
        case ATTR_URBAN_SECWAGES: return Strdup("sector_wages");
        case ATTR_URBAN_SECVACANT: return Strdup("sector_vacancies");
	}
	return 0;
}

char *Urban::GetDetailName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getDetailName(layer);
#else
	abort();
#endif
}

/*---    int Urban::getDetailNum(char *layername)   */

int Urban::getDetailNum(char *layername)
{
	if (!strcmp(layername, "sector_production")) return ATTR_URBAN_SECPROD;
	else if (!strcmp(layername, "sector_employment")) return ATTR_URBAN_SECEMPLOY;
	else if (!strcmp(layername, "sector_valueadded")) return ATTR_URBAN_SECVALADD;
	else if (!strcmp(layername, "sector_wages")) return ATTR_URBAN_SECWAGES;
	else if (!strcmp(layername, "sector_vacancies")) return ATTR_URBAN_SECVACANT;
	else return -1;
	abort();
}

int Urban::GetDetailNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getDetailNum(layername);
#else
	abort();
#endif
}

/*---    char *Urban::getDetailLayerName (int layer)   */

char *Urban::getDetailLayerName (int layer)
{
	return SectorNames[layer];
}


/*---    char *Urban::GetLayerName(KID2(xid), int layer)   */

char *Urban::GetDetailLayerName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getDetailLayerName(layer);
#else
	abort();
#endif
}


/*---    int Urban::getDetailLayerNum(char *layername)   */

int Urban::getDetailLayerNum(char *layername)
{
	for (int n = 0; n<num_Sectors; n++) {
		if (!strcmp(layername, SectorNames[n]))
			return n;
	}
    
	abort();
	return 0;
}

/*---    int Urban::GetNumLayers(KID2 (xid), char *layername)   */

int Urban::GetDetailLayerNum(KID2 (xid), char *layername)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getDetailLayerNum(layername);
#else
	abort();
#endif
}

/*-------------------------------Addition get calls needed for environment class inheritance, aborting as need extra coding (or just inappropriate) in most instances -----------*/
/*---    double *Urban::getValues(double t, R3 *l, int layer, int n)  */
double *Urban::getValues(double t, R3 *l, int layer, int n)
{	double *da = (double*)Calloc(n, sizeof(double));
	if (!da) abort();
	for (int i = 0;i<n;i++) da[i] = getValue(t, l[i], layer);
	return da;
}

/*---    double *Urban::getValues(double t, R3 l, int *layers, int n)  */
double *Urban::getValues(double t, R3 l, int *layers, int n)
{
	double *da = (double*)Calloc(n, sizeof(double));
	if (!da) abort();
	for (int i = 0;i<n;i++) da[i] = getValue(t, l, layers[i]);
	return da;
}

double Urban::getPrecision() {return Min(cellx,celly); }
double Urban::getMinMaxValue(double t, R3 location, int layer, double radius, int maximum) { fatal(1, "nyi - Urban doesn't know how to deal with MinMax as yet"); }
double Urban::getMinValue(double t , R3 location, int layer, double radius) {return getMinMaxValue(t, location, layer, radius, 0);}
double Urban::getMaxValue(double t , R3 location, int layer, double radius) {return getMinMaxValue(t, location, layer, radius, 1);}
double Urban::getMinValue(double, R3, int, Polygon*) { fatal(1, "nyi - Urban doesn't know how to deal with polygons as yet"); }
double Urban::getMaxValue(double, R3, int, Polygon*) { fatal(1, "nyi - Urban doesn't know how to deal with polygons as yet"); }
R3 Urban::getDirection(double t , R3 location, int layer, int maximum, double radius) { fatal(1, "nyi - Urban doesn't know about directional information yet");}
char *Urban::getString(double t, R3 location, int layer) { fatal(1, "nyi - Urban doesn't know about returning strings as yet"); }
double *Urban::getExtent() { fatal(1, "nyi - Urban doesn't know how to handle its extent as yet, maybe via returning total area?"); }
int Urban::setBiomass(double newval, double dt, R3 location, double radius) { fatal(1, "nyi - Urban doesn't know about biomass, though one day maybe divert this to the parks or people?"); }

/***************************************************** Guts of agent dynamics routines ******************************************************/

/* This does all the major updating and new calculations of cell state. There are a lot of loops, but it should only execute once per year (roughly). */
double Urban::Behaviour(double t, double dt)
{
	int r = 0, c = 0;
	int i = 0;
    
	//printf("Time: %e, %s executing\n", t, name);
    
	// Load any interagent dependencies
	if(dirty_cache_layer){
		init_economy();
		dirty_cache_layer = 0;
	}
    
	num_year += 1.0;  // Update yeary counter (so can adjust starting wage rates)
    
	double uset = t;
	double usedt = dt;
	if (dt != default_dt) {
		//warning("Urban short dt expected %g given %g", default_dt, dt);
		if (rigid_tick) {
			assert(adt + dt <= default_dt);
			if (adt + dt == default_dt) {
				uset = t - adt;
				usedt = default_dt;
				adt = 0;
			} else {
				VERBOSE("Urban", "Deferred behaviour");
				if (!SyncWith(t - adt + default_dt, id))
					fatal(1, "sync failure");
				adt += dt;
			}
		}
	}
    
	VERBOSE("UrbanSpecificBehaviour", "doing specifically Urban things");
    
	/* Recalculate accessibility - if needed (major change to the infrastructure network should be rare) */
	if(infrastruct_cache_dirty){
		ReCalc_Accessibility();
	}
    
	/** Reinit max settings **/
	for(int i=0; i<num_Incomes; i++){
		max_home_rating[i] = 0.0;
		max_family_rating[i] = 0.0;
	}
	for(int j = 0; j<num_Sectors; j++){
		max_job_rating[j] = 0.0;
	}
	working_age_adults = 0.0;
    
	/** Events - including major infrastructure construction **/
	Check_For_Events(t);
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check1 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/** MacroEconomics **/
	Update_Economy();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check2 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/** Allocate new employees homes - movers already have
	 *  jobs they take with them and migrants have jobs allocated
	 *  when they are defined
	 **/
	JobsPerHome();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check3 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/** Update Demand - for roads, services and other land use types that may have changed during last time step **/
	Update_Demand();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check4 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/* Update the individual habitat grid cells
	 *
	 * Location choice and transition of types from White et al cellular automata
	 * Demand for change from Urbansim (driven exogenously in White et al).
	 *
	 * First pass to set up site attractiveness and find current state of the demographics
	 */
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			if(!land_parcels[r][c].is_valid) //  If not valid skip ahead
				continue;
            
			// Update Building ages
			for (i=0; i<land_parcels[r][c].num_buildings; i++){
				land_parcels[r][c].Buildings[i].age += 1;
			}
            
			/** Check for damage from catastrophe **/
			if(land_parcels[r][c].num_damaged){
				Do_Damage(r, c, t);
			}
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check5 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			/** Neighbour hood state (for all land types)
			 * - influences mobility models **/
			Get_Neighbour_Weighting(r,c);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check6 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			/** Find vacant Land, development suitability - for use in development model **/
			Potential_Development_Weighting(r,c);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check7 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			/** Find job vacancy and business suitability - for use
			 * in location choice and job relocation routines.
			 *
			 * Also find residential places to buy or rent
			 *
			 * Then do basic planning prep for later zoning decisions
			 *
			 * This will miss any new projects opening up at the end
			 * of this time step, but will pick up any newly opened
			 * developments from the end of last time step
			 **/
			Potential_Weightings(t,r,c);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check8 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			/** Production, consumption and waste **/
			Resource_Use(r,c);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check9 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			/** Update Job Turnover **/
			Job_Turnover(r,c);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check9a (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			Check_Job_Adds(0, 1);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check10 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
			/** Demographics **/
			Update_Demographics(r,c);
            
			//if(!strcmp(name,"coralbay"))
			//	printf("Time: %f %s check11 (doing %d,%d) pub_rating: %f\n", subjective_time, name, r, c, land_parcels[0][4].zoning[0].public_rating[0]);
            
		}
	}
    
	/* Rank job and housing opportunities */
	Rank_Options();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check12 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/** Household and Employment Mobility (including applying redundancies) **/
	FillUp_Dole_Queue();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check13 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	Place_Unemployed();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check14 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	Families_MoveIn();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check15 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/** Development and Real Estate **/
	// First Rank cells per land-use type
	Rank_Dev_Potential();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check16 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	// Find which developments possible and then start them
	Get_Council_Approval(t);
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check17 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	// Find resulting land prices
	Land_Prices();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check18 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	/** Update Government Regulations
	 * This includes construction taxes, changes to zoning around thresholds and system state
	 * and level of recycling, renewable energy generation and compulsory land fill levels
	 **/
	Check_Zoning();
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check19 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	Do_Planning_Finalisation(t);
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check20 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	// As sanity check printout the unemployment role and the job adds
	//if(!strcmp(name,"carnarvon"))
	//	CompareRoles(t);
    
	/* Output if necessary */
	do_behaviour(uset, usedt);
    
	//if(!strcmp(name,"coralbay"))
    //		printf("Time: %f %s check21 pub_rating: %f\n", subjective_time, name, land_parcels[0][4].zoning[0].public_rating[0]);
    
	// So mark first time step as over - so econ will run and jobs won't be reinitialised
	first_step = 0;
    
	return dt;
    
}

/*------------------------------------------------- Major (forced) developments and catastrophe related routines ------------------------------------*/
/** Check for Events - such as catastrophes, major policy changes or substantial developments **/
void Urban::Check_For_Events(double t)
{
	int nd = 0, r = 0, c = 0, i = 0;
	double step1 = 0.0;
    
	//printf("Time: %e, %s checking for events\n", subjective_time, name);
    
	for(nd=0; nd<num_MajorDev; nd++){
        
		//printf("%s looking at major dev t: %e vs start: %e\n", name, t, MajorDev[nd].start_time);
        
		if((MajorDev[nd].start_time < t) && (MajorDev[nd].just_started)){
            
			// Load tbl file of the development
			MTBL *tbl = new MTBL(MajorDev[nd].file);
			if (!tbl) abort();
			process_parameters(tbl, taxon, classname, "tbl", NULL);
			tbl2devgrid(tbl);
			delete tbl;
            
			// Start construction - add it here otherwise it will (erroneously) get re-added every step
			for (r = 0; r < rows; r++) {
				for (c = 0; c < cols; c++) {
					for(i = 0; i<construction_site_id; i++){
						step1 = (double)(LandUses[i].units_needed);
						land_parcels[r][c].land_use[construction_site_id] += Major_Construction[r][c][i] * step1;
						if((!land_parcels[r][c].is_valid) && (Major_Construction[r][c][i] > 0))
							land_parcels[r][c].is_valid = 1;
                        
						//printf("Time %f %s major construction r: %d, c: %d, j: %d, means construction land use: %f\n", subjective_time, name, r, c, i, land_parcels[r][c].land_use[construction_site_id]);
                        
					}
				}
			}
			MajorDev[nd].just_started = 0;
			MajorDev[nd].done = 0;
		}
		if((MajorDev[nd].end_time < t) && (!MajorDev[nd].done)){
			// Construction done
			MajorDev[nd].done = 1;
		}
	}
    
	return;
}

void Urban::Do_Damage(int r, int c, double t)
{
	int hit_id = 0;
	int j = 0, np = 0, nd = 0, k = 0;
	int ltype = 0, sec = 0;
	int ndead = 0;
	int this_type = 0;
	int check_mort = 0;
	double check_build = 0.0;
	double check_dead = 0.0;
	double fsze = 0.0;
	double effective_strength = 0.0;
	double nb = (double)(land_parcels[r][c].num_buildings);
    
	//printf("Time: %e, %s doing damage for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	// Knock down buildings first
	int ndamage = land_parcels[r][c].num_damaged;
	if(!land_parcels[r][c].num_buildings) ndamage = 0; // No buildings to hurt
    
	int ndone = 0;
	while(ndone < ndamage){
		check_build = kernel->urnd() * nb; // Yes this means some buildings get hit more than once (captures non-uniform damage events)
		hit_id = (int)(floor(check_build));
        
		land_parcels[r][c].Buildings[hit_id].pound += land_parcels[r][c].damage_intensity;
		ndone++; // Iterate counter
	}
    
	// Check to see if any buildings crumble
	for(int i=0; i<land_parcels[r][c].num_buildings; i++){
		effective_strength = (1.0 - land_parcels[r][c].Buildings[i].age / land_parcels[r][c].Buildings[i].lifetime) * land_parcels[r][c].Buildings[i].strength;
		if(land_parcels[r][c].Buildings[i].pound > effective_strength){
			// Building collapse
			// Check businesses
			for(j=0; j<land_parcels[r][c].num_business; j++){
				if(land_parcels[r][c].Businesses[j].building_num == i){
					// Staff move on - for now assume deaths due to catastrophe only happen in the home as people rush there rather than work when it hits
					sec = land_parcels[r][c].Businesses[j].industry_type;
					land_parcels[r][c].tot_vacant_jobs[sec] += land_parcels[r][c].Businesses[i].employees;
					// Remove business from the list
					Sectors[sec].num_businesses -= 1;
					for(k=j+1; k<land_parcels[r][c].num_business; k++){
						land_parcels[r][c].Businesses[k-1].industry_type = land_parcels[r][c].Businesses[k].industry_type;
						land_parcels[r][c].Businesses[k-1].building_num = land_parcels[r][c].Businesses[k].building_num;
						land_parcels[r][c].Businesses[k-1].jobs_vacant = land_parcels[r][c].Businesses[k].jobs_vacant;
						land_parcels[r][c].Businesses[k-1].employees = land_parcels[r][c].Businesses[k].employees;
						land_parcels[r][c].Businesses[k-1].employees_base = land_parcels[r][c].Businesses[k].employees_base;
						land_parcels[r][c].Businesses[k-1].production = land_parcels[r][c].Businesses[k].production;
						land_parcels[r][c].Businesses[k-1].costs = land_parcels[r][c].Businesses[k].costs;
						land_parcels[r][c].Businesses[k-1].repair_costs = land_parcels[r][c].Businesses[k].repair_costs;
						land_parcels[r][c].Businesses[k-1].status = land_parcels[r][c].Businesses[k].status;
						land_parcels[r][c].Businesses[k-1].emissions = land_parcels[r][c].Businesses[k].emissions;
						land_parcels[r][c].Businesses[k-1].waste = land_parcels[r][c].Businesses[k].waste;
					}
					land_parcels[r][c].num_business -= 1;
				}
			}
            
			// Check households
			for(j=0; j<land_parcels[r][c].num_houses; j++){
				if(land_parcels[r][c].Household[j].building_num == i){
					// Check for deaths
					check_dead = kernel->urnd() * land_parcels[r][c].Buildings[hit_id].pound * catastrophic_mort_rate;
					ndead = 0;
					if(land_parcels[r][c].Household[j].family_size > max_Family_Size)
						land_parcels[r][c].Household[j].family_size = max_Family_Size;
					fsze = (double)(land_parcels[r][c].Household[j].family_size);
					while(ndead < check_dead){
						check_mort = (int)(floor(kernel->urnd() * fsze));
						land_parcels[r][c].Household[j].People[check_mort].age = -1.0;
						ndead++;
					}
					// Surviving family members moves out
					for(np=0; np<land_parcels[r][c].Household[j].family_size; np++){
						if(land_parcels[r][c].Household[j].People[np].age > -1.0){
							Movers[num_Movers].age = land_parcels[r][c].Household[j].People[np].age;
							Movers[num_Movers].sex = land_parcels[r][c].Household[j].People[np].sex;
							Movers[num_Movers].job_type = land_parcels[r][c].Household[j].People[np].job_type;
							Movers[num_Movers].job_creds = land_parcels[r][c].Household[j].People[np].job_creds;
							Movers[num_Movers].job_r = land_parcels[r][c].Household[j].People[np].job_r;
							Movers[num_Movers].job_c = land_parcels[r][c].Household[j].People[np].job_c;
							Movers[num_Movers].income = land_parcels[r][c].Household[j].People[np].income;
							Movers[num_Movers].pregnant = land_parcels[r][c].Household[j].People[np].pregnant;
							Movers[num_Movers].future_children = land_parcels[r][c].Household[j].People[np].future_children;
							Movers[num_Movers].time_next_birth = land_parcels[r][c].Household[j].People[np].time_next_birth;
							Movers[num_Movers].retired = land_parcels[r][c].Household[j].People[np].retired;
							Movers[num_Movers].partner = land_parcels[r][c].Household[j].People[np].partner;
							Movers[num_Movers].married = land_parcels[r][c].Household[j].People[np].married;
							Movers[num_Movers].living_with_partner = land_parcels[r][c].Household[j].People[np].living_with_partner;
							Movers[num_Movers].moved_in = 0;
							Movers[num_Movers].family_group = num_Moving_Family;
							Movers[num_Movers].family_size = land_parcels[r][c].Household[j].family_size;
							num_Movers++;
                            
							//printf("Time: %f %s doing damage so got movement num_Movers: %d, family_group: %d\n", subjective_time, name, num_Movers, Movers[num_Movers].family_group);
                            
							if(num_Movers >= max_Movers){
								//warning("Family members leaving %s as no emergency accommodation left", name);
								//printf("Family members leaving %s as home damaged and no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
								num_lost += 1;
								num_Movers = max_Movers-1;
							}
						}
						land_parcels[r][c].num_inhabitants -= 1;
                        
						//if(!strcmp("carnarvon",name))
						//	printf("Time: %f person moving %s from r: %d, c: %d\n", subjective_time, name, r, c);
                        
					}
					num_Moving_Family++;
				}
			}
            
			// Remove the building - check if need to reset infrastructure suitability surface as a result
			ltype = land_parcels[r][c].Buildings[i].landtype;
			if(dirty_cache[ltype])
				infrastruct_cache_dirty = 1;
            
			for(int j=i+1; j<land_parcels[r][c].num_buildings; j++){
				land_parcels[r][c].Buildings[j-1].is_vacant = land_parcels[r][c].Buildings[j].is_vacant;
				land_parcels[r][c].Buildings[j-1].type = land_parcels[r][c].Buildings[j].type;
				land_parcels[r][c].Buildings[j-1].landtype = land_parcels[r][c].Buildings[j].landtype;
				land_parcels[r][c].Buildings[j-1].is_residential = land_parcels[r][c].Buildings[j].is_residential;
				land_parcels[r][c].Buildings[j-1].is_touristaccomodation = land_parcels[r][c].Buildings[j].is_touristaccomodation;
				land_parcels[r][c].Buildings[j-1].lifetime = land_parcels[r][c].Buildings[j].lifetime;
				land_parcels[r][c].Buildings[j-1].strength = land_parcels[r][c].Buildings[j].strength;
				land_parcels[r][c].Buildings[j-1].pound = land_parcels[r][c].Buildings[j].pound;
				land_parcels[r][c].Buildings[j-1].size = land_parcels[r][c].Buildings[j].size;
				land_parcels[r][c].Buildings[j-1].age = land_parcels[r][c].Buildings[j].age;
				land_parcels[r][c].Buildings[j-1].num_poss_inhab = land_parcels[r][c].Buildings[j].num_poss_inhab;
			}
		} else {
			// Renovations required
			this_type = land_parcels[r][c].Buildings[j].type;
			for(j=0; j<land_parcels[r][c].num_business; j++){
				if(land_parcels[r][c].Businesses[j].building_num == i)
					land_parcels[r][c].Businesses[j].repair_costs += Renovation_Cost[this_type][this_type];
			}
			for(j=0; j<land_parcels[r][c].num_houses; j++){
				if(land_parcels[r][c].Household[j].building_num == i)
					land_parcels[r][c].Household[j].repair_costs += Renovation_Cost[this_type][this_type];
			}
		}
        
        
	}
    
	// Now check other infrastructure
	for(int i=0; i<construction_site_id; i++){
		if(land_parcels[r][c].land_use[i]){
			// If land use present check to see if resilient
			if(!LandUses[i].needs_building){ // Don't bother doing buildings that happened above
				if(land_parcels[r][c].damage_intensity > LandUses[i].strength){
					land_parcels[r][c].land_use[i] -= 1;
					land_parcels[r][c].units_used -= land_parcels[r][c].land_use[i] * LandUses[i].units_needed;
                    
					// Sanity check
					if(land_parcels[r][c].land_use[i] < 0)
						land_parcels[r][c].land_use[i] = 0;
					if(land_parcels[r][c].units_used < 0)
						land_parcels[r][c].units_used = 0;
                    
					if(LandUses[i].is_transport || LandUses[i].is_utility){
						// Rebuilding of transport networks and utilities guaranteed
						nd = land_parcels[r][c].num_dev;
						land_parcels[r][c].new_dev_time_open[nd] = t + (LandUses[i].construct_time * Times::YEAR); // time new development will open
						land_parcels[r][c].new_dev_type[nd] = i;
						land_parcels[r][c].new_dev_done[nd] = 0;
						land_parcels[r][c].num_dev += 1;
						land_parcels[r][c].land_use[construction_site_id] += LandUses[i].units_needed; // as development being constructed
						LandUses[i].num_new_construct += 1;
                        
						//printf("Time: %f, %s r: %d, c: %d, new infrastruct construct: %d\n", subjective_time, name, r, c, LandUses[i].units_needed);
                        
					}
					if(dirty_cache[i])
						infrastruct_cache_dirty = 1;
				}
			}
		}
	}
    
	// Reinitialise
	land_parcels[r][c].num_damaged = 0;
	land_parcels[r][c].damage_intensity = 0.0;
    
	return;
}
/*------------------------------------------------- Resource use related routines -----------------------------------------------------------*/
/** Calculate production, consumption and waste generation **/
void Urban::Resource_Use(int r, int c)
{
	double gen = 0.0;
	double recycle = 0.0;
	double bury_rate = 0.0;
	double incoming = 0.0;
	double outgoing = 0.0;
	double income_base = 0.0;
	double job_scalar = 0.0;
	int income_type = med_id;
	int sec = -1;
	int j = 0;
    
	//printf("Time: %e, %s using resources for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	// Businesses - calculate amount generated and then calculate recycling (possible for general waste and grey water)
	for(int i=0; i<land_parcels[r][c].num_business; i++){
		income_type = med_id;
		sec = land_parcels[r][c].Businesses[i].industry_type;
		job_scalar = land_parcels[r][c].Businesses[i].employees / (land_parcels[r][c].Businesses[i].employees + land_parcels[r][c].Businesses[i].jobs_vacant);
		incoming = land_parcels[r][c].Businesses[i].production * job_scalar;
		Sectors[sec].tot_production += incoming;
		tot_prod += incoming;
		outgoing += 0.0;
		for(j=0; j<num_Landuse; j++){
			outgoing += LandUses[j].SectorMatch[sec] * Regs[j].Fees;
		}
		outgoing += land_parcels[r][c].Businesses[i].costs + land_parcels[r][c].Businesses[i].employees * Sectors[sec].wage_rate + land_parcels[r][c].Businesses[i].repair_costs;
		land_parcels[r][c].Businesses[i].repair_costs = 0.0;	// Reset for next catastrophe
		Sectors[sec].tot_costs += outgoing;
		land_parcels[r][c].Businesses[i].status = incoming - outgoing;
		for(j=0; j<num_Utilities; j++){
			gen = land_parcels[r][c].Businesses[i].production * Sector_Utility_Use_Rate[sec][j];
			if(j == sewage_id)
				land_parcels[r][c].Businesses[i].waste = gen;
			else if(j == solid_id)
				land_parcels[r][c].Businesses[i].emissions = gen;
			Tot_Utilities[j].tot_use += gen;
			recycle = Sector_Recycle_Rate[sec][j] * gen;
			Tot_Utilities[j].tot_recycle += recycle;
			if(Tot_Utilities[j].burn_cost < Tot_Utilities[j].bury_cost){
				bury_rate = Compulsory_Bury_Rate[j] * Spare_Dump / Tot_Dump;
				if(bury_rate > 1.0)
					bury_rate = 1.0;
			} else {
				bury_rate = Compulsory_Bury_Rate[j];
			}
			Tot_Utilities[j].tot_incinerate = (gen - recycle) * (1.0 - bury_rate);
			Tot_Utilities[j].tot_landfill = (gen - recycle) * bury_rate;
		}
		// Plus employee sewage - base this on average income of employees
		income_base = Sectors[sec].wage_rate;
		if(income_base < IncomeThreshold[med_id])
			income_type = low_id;
		else if(income_base > IncomeThreshold[high_id])
			income_type = high_id;
		gen = land_parcels[r][c].Businesses[i].employees * Personal_Utility_Use_Rate[sewage_id][income_type];
		land_parcels[r][c].Businesses[i].waste += gen;
		Tot_Utilities[sewage_id].tot_use += gen;
		recycle = Sector_Recycle_Rate[sec][sewage_id] * gen;
		Tot_Utilities[sewage_id].tot_recycle += recycle;
	}
    
	// Households - calculate amount generated and then calculate recycling (possible for general waste and grey water)
	income_base = 0.0;
	for(int nh=0; nh<land_parcels[r][c].num_houses; nh++){
		income_type = med_id;
		income_base = land_parcels[r][c].Household[nh].income;
		if(income_base < IncomeThreshold[med_id])
			income_type = low_id;
		else if(income_base > IncomeThreshold[high_id])
			income_type = high_id;
		for(j=0; j<num_Utilities; j++){
			gen = land_parcels[r][c].Household[nh].family_size * Personal_Utility_Use_Rate[j][income_type];
			Tot_Utilities[j].tot_use += gen;
			recycle = Personal_Recycle_Rate[j][income_type] * gen;
			Tot_Utilities[j].tot_recycle += recycle;
			if(Tot_Utilities[j].burn_cost < Tot_Utilities[j].bury_cost){
				bury_rate = Compulsory_Bury_Rate[j] * Spare_Dump / Tot_Dump;
				if(bury_rate > 1.0)
					bury_rate = 1.0;
			} else {
				bury_rate = Compulsory_Bury_Rate[j];
			}
			Tot_Utilities[j].tot_incinerate = (gen - recycle) * (1.0 - bury_rate);
			Tot_Utilities[j].tot_landfill = (gen - recycle) * bury_rate;
		}
		tot_pop += (double)(land_parcels[r][c].Household[nh].family_size);
        
		//if(!strcmp("carnarvon",name))
		//	printf("Time: %f %s r: %d, c: %d, household: %d family_size: %d, tot_pop: %f\n", subjective_time, name, r, c, nh, land_parcels[r][c].Household[nh].family_size, tot_pop);
	}
    
	// Renewable energy
	Tot_Utilities[power_id].tot_recycle += Tot_Renewable_Generation;
    
	return;
}

/*------------------------------------------------- Economics related routines ----------------------------------------------------------------*/

/** Update economic sectors from regional economic model **/
void Urban::Update_Economy()
{
	int i = 0, j = 0;
	int has_employment_figs = 0;
	double job_demand_pressure = 0.0;
	double step1;
    
	//printf("Time: %e, %s updating economy", subjective_time, name);
    
	// Only do for end of first year and there onwards
	if(first_step)
		return;
    
	//Re init as necessary
	vacancies_remain = 0;
    
	// For LandUses only reinit those then set below - other uses set in Update_Demand()
	for(j = 0; j<num_Landuse; j++){
		has_employment_figs = 0;
		for(i=0; i<num_Sectors; i++){
			if(LandUses[j].SectorMatch[i] > 0)
				has_employment_figs = 1;
		}
		if(!has_employment_figs){
			LandUses[j].demand = 0.0;
			LandUses[j].num_demand = 0.0;
		}
	}
    
	global_shortfall = 0;
	for(i=0; i<num_Sectors; i++){
		if((i < tourism_op_id) || (i == homeduties_id)){
			// Not actual sectors as unemployed, retired or preschool (schoolkids represent teaching sector too)
			// So reinitialise and continue
			Sectors[i].tot_jobs_avail = 0.0;  // Reset for next round - as already have redundancy effectively present, if negative then there are redundancies
			Sectors[i].employ_current_level = 0.0;
			Sectors[i].wages = 0.0;
			Sectors[i].tot_production = 0.0;
			Sectors[i].tot_costs = 0.0;
			Sectors[i].tot_skilled = 0.0;
			continue;
		}
        
		if(dyn_econ){
			//Sectors[i].tot_production = Economy::GetValue(KID(econ_id), subjective_time, CBD_loc, Sectors[i].prodlayer); - actually now used by Economy agent rather than set by it
			// These have been replaced with region specific read not overall value
			//Sectors[i].booked_employ_current_level = Economy::GetValue(KID(econ_id), subjective_time, CBD_loc, Sectors[i].employlayer); // vs employ_current which is dyn calc here
			//Sectors[i].wage_rate = Economy::GetValue(KID(econ_id), subjective_time, CBD_loc, Sectors[i].wagelayer); // vs employ_current which is dyn calc here
            
			Sectors[i].booked_employ_current_level = Economy::GetDetailValue(KID(econ_id), subjective_time, CBD_loc, Sectors[i].employlayer, region_id, Sectors[i].sector_id); // vs employ_current which is dyn calc here
			Sectors[i].wage_rate = Economy::GetDetailValue(KID(econ_id), subjective_time, CBD_loc, Sectors[i].wagelayer, region_id, Sectors[i].sector_id); // vs employ_current which is dyn calc here
		} else {
			//Sectors[i].tot_production *= Sectors[i].growth_rate; - now calculated dynamically below
			if(Sectors[i].booked_employ_current_level > 0.0)
				job_demand_pressure = Sectors[i].employ_current_level / Sectors[i].booked_employ_current_level;
			else
				job_demand_pressure = 1.0;
            
			// Only grow if sufficient demand - if not enough employees that will constrain growth anyway
			if(job_demand_pressure > demand_threshold) {
				Sectors[i].booked_employ_current_level *= (1.0 + Sectors[i].growth_rate);
				Sectors[i].wage_rate *= (1.0 + Sectors[i].growth_rate);
			}
		}
		// Check booked vs tracked employment (to ensure consistency across models)
		Sectors[i].employ_need = Sectors[i].booked_employ_current_level - Sectors[i].employ_current_level; // Negative if they are jobs to lose
        
		//	printf("Time: %f %s sector %d has booked: %f, current: %f need: %f, growth: %f, job_demand_pressure: %f demand_threshold: %f\n",
		//		subjective_time, name, i, Sectors[i].booked_employ_current_level, Sectors[i].employ_current_level, Sectors[i].employ_need, Sectors[i].growth_rate, job_demand_pressure, demand_threshold);
        
		// If extra new jobs then add them to the spare (unplaced) jobs
		if(Sectors[i].employ_need > 0){
			Sectors[i].employ_spare += floor(Sectors[i].employ_need);
			Sectors[i].employ_redundancy = 0.0;  // reinit as job downsizingof last year already sorted so needn't be cumulative
		} else {
			Sectors[i].employ_redundancy = floor(fabs(Sectors[i].employ_need));
		}
        
		// Try mapping this sectoral demand to landuses required - this may need some massaging
		// As already have redundancy effectively present, if negative then there are redundancies
		Sectors[i].tot_jobs_avail += Sectors[i].employ_need;
		for(j = 0; j<num_Landuse; j++){
			if((LandUses[j].is_touristaccomodation) || (LandUses[j].is_residential)){
				// Do nothing as handled elsewhere
			} else {
				if(Sectors[i].tot_jobs_avail)
					LandUses[j].demand += LandUses[j].SectorMatch[i] * Sectors[i].booked_employ_current_level / Sectors[i].tot_jobs_avail;  // As extra employment shows need new buildings
				LandUses[j].num_demand += LandUses[j].SectorMatch[i] * Sectors[i].booked_employ_current_level / jobs_per_business[i];
			}
		}
        
		// Find migrant employees needed
		step1 = Sectors[i].tot_jobs_avail - Sectors[i].tot_skilled;
		Sectors[i].immigrants = Max(Sectors[i].employ_spare,step1);
		if(Sectors[i].immigrants > 0)
			global_shortfall += Sectors[i].immigrants;
        
		// Reset counters for new round
		Sectors[i].tot_jobs_avail = Sectors[i].employ_need;  // Reset for next round - as already have redundancy effectively present, if negative then there are redundancies
		Sectors[i].employ_current_level = 0.0;
		Sectors[i].wages = 0.0;
		Sectors[i].tot_production = 0.0;
		Sectors[i].tot_costs = 0.0;
		Sectors[i].tot_skilled = 0.0;
		//vacancies_remain += (int)floor(Sectors[i].employ_spare - Sectors[i].employ_redundancy); // As now done explicitly in the abs_change part of final_change in Job_Turnover()
        
		//if(!strcmp(name,"carnarvon"))
		//	printf("Time: %f %s sec %d vacancies_remain: %d employ_spare: %f employ_redundancy: %f\n", subjective_time, name, i, vacancies_remain, Sectors[i].employ_spare, Sectors[i].employ_redundancy);
	}
    
	// Sanity check
	if(vacancies_remain < 0)
		vacancies_remain = 0;
    
	return;
}

/** Update land prices **/
void Urban::Land_Prices()
{
	int i = 0, j = 0, r = 0, c = 0;
	double developments = 0.0;
	double zoning_allowed = 0.0;
	double usage_scalar = 0.0;
	double suitable = 0.0;
	double accessible = 0.0;
	double high_rise = 0.0;
	double site_scalar = 0.0;
	double vacancy_rate = 0.0;
	double check_value = 0.0;
	double a = 0.0;
	double b = 0.0;
	double step1  = 0.0;
	double density = 0.0;
	double density_calc = 0.0;
	double maxval = 0.0;
	double nIncome = (double)(num_Incomes);
	double prof_val = (double)(num_Incomes);
	double prof_default_value = 1 / prof_val;
	prof_val = 0.0;
    
	//printf("Time: %e, %s updating land prices\n", subjective_time, name);
    
	//Init
	for(j = 0; j<num_Sectors; j++){
		MaxSectorValue[j] = 0.0;
	}
    
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			a = (double)(land_parcels[r][c].units_used);
			b = (double)(num_units_per_parcel);
			density = a/b;
			for(i = 0; i<construction_site_id; i++){
				land_parcels[r][c].value[i] = LandUses[i].value;
                
				//printf("Time: %f, %s r: %d, c: %d, i: %d, value: %f\n", subjective_time, name, r, c, i, land_parcels[r][c].value[i]);
                
                // Development under way
				developments = land_parcels[r][c].dev_possible[i];
                
                // Existing developments
				developments += land_parcels[r][c].land_use[i];
                
                // Zoning
				zoning_allowed = Min(land_parcels[r][c].zoning[i].current_amt, land_parcels[r][c].zoning[i].desired_amt);
				if((!zoning_allowed) || (developments == 0.0) || (developments > zoning_allowed))
					usage_scalar = min_attractiveness;
				else {
					// As when rare or in prime position then worth more
					step1 = developments / zoning_allowed;
					usage_scalar = step1 * step1 * use_coefft_a + step1 * use_coefft_b + use_coefft_c;
				}
                
                // Suitability - this sets both value[i] and base landvalue (which set = to vacant land value)
				suitable = land_parcels[r][c].suitability[i];
                
                // Accessibility
				accessible = land_parcels[r][c].accessibility[i];
                
                // Density - as a weighted average of income based preferences
				density_calc = 0.0;
				for(j=0; j<num_Incomes; j++){
					if((pref_residential_density[j] > density * ( 1.0 - density_thresh)) || (pref_residential_density[j] < density * (1.0 + density_thresh)))
						density_calc += LandUses[i].pref_density / (density + small_num);
					else
						density_calc += min_attractiveness;
				}
				high_rise = (density_calc / nIncome);
                
                // Final site characteristics
				site_scalar = usage_scalar * suitable * accessible * high_rise;
                
                // Vacancy Rates (market conditions)
				if(tot_struct_vacancy[memory_period+1][i])
					vacancy_rate = (tot_struct_vacancy[memory_period+1][i] - tot_current_vacancy[i]) / tot_struct_vacancy[memory_period+1][i];
				else
					vacancy_rate = 1.0;
                
                // Final values - with minimum as land value only
				land_parcels[r][c].value[i] = land_parcels[r][c].landvalue + vacancy_coefft[i] * vacancy_rate + site_coefft[i] * site_scalar;
				if(land_parcels[r][c].value[i] < land_parcels[r][c].landvalue)
					land_parcels[r][c].value[i] = land_parcels[r][c].landvalue;
                
				//printf("Time: %f, %s r: %d, c: %d, i: %d, value: %f, landval: %f, vac_coefft: %f, vac_rate: %f, (tot_struct_vac: %f, tot_current_vac: %f), site_coefft: %f, site_scalar: %f (usage_scalar: %f suitable: %f, accessible: %f, high_rise: %f)\n", subjective_time, name, r, c, i, land_parcels[r][c].value[i], land_parcels[r][c].landvalue, vacancy_coefft[i], vacancy_rate, tot_current_vacancy[i], tot_struct_vacancy[memory_period+1][i], site_coefft[i], site_scalar, usage_scalar, suitable, accessible, high_rise);
                
                // Update commercial relative values
				for(j = 0; j<num_Sectors; j++){
					check_value = LandUses[i].SectorMatch[j] * land_parcels[r][c].value[i];
					if(check_value > MaxSectorValue[j])
						MaxSectorValue[j] = check_value;
				}
                
                // Update residential relative values
				if(LandUses[i].is_residential && (!LandUses[i].is_touristaccomodation)){
					for(j=0; j<num_Incomes; j++){
						// So the more of a specific income type there is the more completely its effect on market values takes hold
						// E.G. for high income snob_scalar > 1 so if prop of households is high then the relative residential for
						// the houses that bracket occupy will be high (i..e upper class neighbhourhood)
						// Ditto for low income except then snob_scalar < 1
						if(land_parcels[r][c].income_profile_real > 0.0)
							prof_val = land_parcels[r][c].income_profile[j];
						else // No existing profile so assume flat distribution
							prof_val = prof_default_value;
                        
						check_value = land_parcels[r][c].value[i] * prof_val * snob_scalar[j];
						land_parcels[r][c].rel_residential_value[j] = check_value;
                        
						//printf("Time: %f, %s r: %d, c: %d, j: %d, rel_res_val: %f, value: %f, i: %d, prof_val: %f, snob: %f\n",
						//	subjective_time, name, r, c, j, land_parcels[r][c].rel_residential_value[j],land_parcels[r][c].value[i], i, prof_val, snob_scalar[j]);
                        
					}
				}
			}
            
			// Update new land prices given the bidding war above
			land_parcels[r][c].landvalue = land_parcels[r][c].value[vacant_id];
			if(land_parcels[r][c].landvalue < LandUses[vacant_id].value)
				land_parcels[r][c].landvalue = LandUses[vacant_id].value;
            
			//printf("Time: %f, %s land_value: %f\n", subjective_time, name, land_parcels[j][i].landvalue);
            
		}
	}
    
	// Get relative sector value
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			for(j = 0; j<num_Sectors; j++){
				maxval = 0.0;
				for(i = 0; i<construction_site_id; i++){
					check_value = LandUses[i].SectorMatch[j] * land_parcels[r][c].value[i];
					if(check_value > maxval)
						maxval = check_value;
				}
				if(!MaxSectorValue[j])
					land_parcels[r][c].rel_value[j] = 0.0;
				else
					land_parcels[r][c].rel_value[j] = maxval / MaxSectorValue[j];
                
				//printf("%s r: %d, c: %d, sector: %d, rel_value: %f, maxval: %f, MaxSecVal: %f\n", name, r, c, j, land_parcels[r][c].rel_value[j], maxval, MaxSectorValue[j]);
			}
		}
	}
    
	return;
}

/*------------------------------------------------- Employment related routines ----------------------------------------------------------------*/
/** Move jobs to reflect employee turnover, layoffs, business relocations and closures **/
void Urban::Job_Turnover(int r, int c)
{
	double moving_jobs = 0.0;
	double liquidity_scalar = 0.0;
	double base_num = 0.0;
	double check_value = 0.0;
	double extra_num = 0.0;
	double num_ops = 0.0;
	double job_change = 0.0;
	double abs_change = 0.0;
	double final_change = 0.0;
	int sec = 0;
    
	//printf("Time: %e, %s job turnover for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	for(sec=0; sec < num_Sectors; sec++){
		land_parcels[r][c].new_vacancies[sec] = 0.0; // Only care about te latest vacancies here - so can identify who's between jobs in the demographics
	}
    
	for(int i=0; i<land_parcels[r][c].num_business; i++){
		sec = land_parcels[r][c].Businesses[i].industry_type;
		if((sec < tourism_op_id) || (sec > rigcrew_id)) // Not actual sectors as unemployed, retired or preschool (schoolkids represent teaching sector too)
			continue;
        
		if(land_parcels[r][c].Businesses[i].employees){
			liquidity_scalar = land_parcels[r][c].Businesses[i].costs / land_parcels[r][c].Businesses[i].production; // So higher if costs close to or exceed production
			moving_jobs = Job_Turnover_Rate[sec] * liquidity_scalar * ceil(land_parcels[r][c].Businesses[i].employees); // Potential number of job turnovers
			if(moving_jobs){
				base_num = floor(moving_jobs);	// Whole number identified
				extra_num = moving_jobs - base_num;
				check_value = kernel->urnd();
				if(check_value < extra_num) // Remainder check
					base_num += 1.0;
				moving_jobs = floor(base_num);
			}
			land_parcels[r][c].Businesses[i].employees -= moving_jobs;
			land_parcels[r][c].new_vacancies[sec] += moving_jobs;
            
			// Check for downsizing
			num_ops = (double)(Sectors[sec].num_businesses);
			if(num_ops > 0.0)
				job_change = Sectors[sec].employ_need / num_ops;
			else
				job_change = 0.0;
			abs_change = fabs(job_change);
            
			if(abs_change){
				base_num = floor(abs_change);
				extra_num = abs_change - base_num;
				check_value = kernel->urnd();
				if(check_value < extra_num) // Remainder check
					base_num += 1.0;
				abs_change = floor(base_num);
				if(job_change < 0.0){ // Now know how many clarify if its upsizing or downsizing
					land_parcels[r][c].new_vacancies[sec] += abs_change; // Only need to update this if made redundant (otherwise no one got the sack as its a space to be filled not lost)
					land_parcels[r][c].Businesses[i].employees -= abs_change; // Forced redundancies
					abs_change *= -1.0; // So can do addition regardless of sign of job_change below
				}
			}
            
			// As update vacancies check for upsizing and downsizing (even if having staff turnover)
			final_change = moving_jobs + abs_change;
			land_parcels[r][c].Businesses[i].jobs_vacant += final_change;
			land_parcels[r][c].tot_vacant_jobs[sec] += final_change;
            
			// Actual number of jobs in the mix that are up for grabs (don't do this before the
			// land_parcels bit above as need to allow for contraction)
			if(final_change < 0.0)
				final_change = 0.0;
            
			Sectors[sec].employ_spare += final_change;
			vacancies_remain += (int)(final_change);
			jobless_count += (int)(final_change);
            
			//if(!strcmp(name,"carnarvon") && (final_change > 0.0))
			//	printf("Time: %f %s sec %d vacancies_remain: %d final_change: %f\n", subjective_time, name, i, vacancies_remain, final_change);
            
			// Sanity checks
			if(land_parcels[r][c].Businesses[i].jobs_vacant < 0.0)
				land_parcels[r][c].Businesses[i].jobs_vacant = 0.0;
			if(land_parcels[r][c].Businesses[i].employees < 0.0)
				land_parcels[r][c].Businesses[i].employees = 0.0;
			if(land_parcels[r][c].tot_vacant_jobs[sec] < 0.0)
				land_parcels[r][c].tot_vacant_jobs[sec] = 0.0;
			if(land_parcels[r][c].new_vacancies[sec] < 0.0)
				land_parcels[r][c].new_vacancies[sec] = 0.0;
            
			//printf("Time: %f %s moving: %f in cell (r: %d, c: %d) with rating: %f (sec: %d sec present: %d from business %d)\n", subjective_time, name, moving_jobs, r, c, land_parcels[r][c].job_rating[sec], sec, land_parcels[r][c].sector_present[sec], i);
		}
        
		// Keep track of total jobs around
		land_parcels[r][c].Businesses[i].employees_base = (land_parcels[r][c].Businesses[i].employees + land_parcels[r][c].Businesses[i].jobs_vacant);
		tot_jobs += (land_parcels[r][c].Businesses[i].employees + land_parcels[r][c].Businesses[i].jobs_vacant);
		Sectors[sec].tot_jobs_avail += land_parcels[r][c].Businesses[i].employees + land_parcels[r][c].Businesses[i].jobs_vacant;
		Sectors[sec].employ_current_level += land_parcels[r][c].Businesses[i].employees;
		Sectors[sec].wages += (land_parcels[r][c].Businesses[i].employees * Sectors[sec].wage_rate);
		Sectors[sec].tot_skilled += land_parcels[r][c].Businesses[i].employees; // Just adding up people with those skills in the system so start with those in jobs
        
		//	printf("Time: %f %s adding %f from (%d,%d) business %d (vs avail: %f, vac: %f, base: %f)\n", subjective_time, name, land_parcels[r][c].Businesses[i].employees, r, c, i, Sectors[sec].tot_jobs_avail, land_parcels[r][c].Businesses[i].jobs_vacant, land_parcels[r][c].Businesses[i].employees_base);
		//	printf("Time: %f name %s (r: %d, c: %d, business: %d) sector: %d has skilled: %f, tot_avail_jobs: %f, employees: %f, jobs_vacant: %f\n",
		//		subjective_time, name, r, c, i, sec, Sectors[sec].tot_skilled, Sectors[sec].tot_jobs_avail, land_parcels[r][c].Businesses[i].employees, land_parcels[r][c].Businesses[i].jobs_vacant);
        
	}
	return;
}

/** Place people looking for a job **/
void Urban::Place_Unemployed()
{
	double check_value = 0.0;
	double nViableSec = 0.0;
	double num_looking = 0.0;
	int r = 0, c = 0, nv = 0;
	int i = 0, k = 0, jj = 0;
	int nj = 0;
	int job_placed = 0;
	int nr = 0, nc = 0, nh = 0, np = 0;
	int num_cells = rows * cols;
	int iterations = 0;
	int newly_placed = 0;
	int desperate_placed = 0;
	int tot_avail = 0;
	int jobs_to_be_found = 0;
	int tot_Unemployment_Market = 0;
	int nSec = 0;
	int endn = 0;
	int *SecList;
	SecList = 0;
    
	for(int nj=0; nj < num_Sectors; nj++) {
		tot_avail += (int)floor(Sectors[nj].employ_spare - Sectors[nj].employ_redundancy);
		if(Sectors[nj].num_Unemployment_Market > 0){
			tot_Unemployment_Market += Sectors[nj].num_Unemployment_Market;
		}
	}
	nSec = tot_Unemployment_Market;
    
	if(nSec > 0){
		if(SecList) Free(SecList);
		SecList = (int *)Calloc(nSec,sizeof(int));
		if(!SecList) abort();
        
		i = 0;
		for(int nj=0; nj < num_Sectors; nj++) {
			if(Sectors[nj].num_Unemployment_Market > 0){
				endn = i+Sectors[nj].num_Unemployment_Market;
				for(jj=i; jj<endn; jj++){
					SecList[jj] = nj;
				}
				i += Sectors[nj].num_Unemployment_Market;
			}
		}
		nViableSec = (double)(nSec);
	} else {
		return; // No body to place
	}
    
	int start_size = 2 * tot_Unemployment_Market;
    
	//	printf("Time: %f %s vancies_remain: %d tot_avail: %d\n", subjective_time, name, vacancies_remain, tot_avail);
    
	max_vacancies_remain = vacancies_remain;
    
	//printf("Time: %e, %s place unemployed (vacancies_remain: %d, num_Unemployment_Market: %d, iterations: %d, start_size: %d)\n", subjective_time, name, vacancies_remain, num_Unemployment_Market, iterations, start_size);
    
	jobs_to_be_found = vacancies_remain + tot_avail;
	while((jobs_to_be_found > 0) && (tot_Unemployment_Market > 0) && (iterations < start_size) && (nSec > 0)){
        
		// Select from vacancy list randomly - pick sector than start from first remaining on that list
		nv = (int)(floor(kernel->urnd() * nViableSec));
		i = SecList[nv];
		num_looking = (double)(Sectors[i].num_Unemployment_Market);
		nj = (int)(floor(kernel->urnd() * num_looking));
        
		nr = Sectors[i].UnEmploymentMarket[nj].home_r;
		nc = Sectors[i].UnEmploymentMarket[nj].home_c;
		nh = Sectors[i].UnEmploymentMarket[nj].nh;
		np = Sectors[i].UnEmploymentMarket[nj].np;
        
		//	printf("Time: %f %s new placing unemployed with cred: %d, nj: %d, nm: %d, nr: %d, nc: %d, nh: %d, np: %d\n", subjective_time, name, i, nj, Sectors[i].num_Unemployment_Market, nr, nc, nh, np);
        
		if(i > 0){ // Don't try and place the unemployed
			//	printf("Time: %f %s place unemployed means sector: %d, tot_skilled: %f\n", subjective_time, name, i, Sectors[i].tot_skilled);
            
			// Place in attractive location
			// In Urbansim use multinomial logit to see probability take the job from a
			// set of randomly selected locations.
			// Alternatively place in most attractive location (judged across all criteria),
			// but have minimum acceptable threshold below which would rather stay unemployed
            
			for(k=0; k<num_cells; k++){
				check_value = RankJob[i].potential[k];
                
				//if(!strcmp("carnarvon", name))
				//	printf("Time: %f, %s trying to place job of type: %d - trying cell k: %d which is rated: %f, min_job_potential: %f\n", subjective_time, name, i, k, check_value, min_job_potential);
                
				if(check_value < min_job_potential){
					break; // Because if this one is not up to snuff none will be as sorted decreasingly
				}
				// Ok so see if job actually available there
				r = RankJob[i].rankid_r[k];
				c = RankJob[i].rankid_c[k];
                
				if((r < 0) || (c < 0))
					break;
                
				// Ok place them in a job
				if((vacancies_remain > 0) && (land_parcels[r][c].tot_vacant_jobs[i] > 0.0) && (land_parcels[r][c].sector_present[i] > 0)){
					job_placed = CheckForSeat(0, r, c, i, nr, nc, nh, np); // looking for an actual vacancies
				} else if ((tot_avail > 0) && (land_parcels[r][c].sector_present[i] > 0.0)) {
					job_placed = CheckForSeat(1, r, c, i, nr, nc, nh, np); // canvassing in the hope of being picked up
				}
				if(job_placed){
					Sort_Placement(0, i, r, c, nj, k);
                    
					// Clean up the local variables and counters
					nSec--;
					newly_placed++;
                    
					tot_Unemployment_Market--;
					if(tot_Unemployment_Market < 0)
						tot_Unemployment_Market = 0;
                    
					if(Sectors[i].employ_spare > 0.0){
						tot_avail--;
						if(tot_avail < 0)
							tot_avail = 0;
					}
                    
					// Contract the sector list so don't bother looking in the wrong spot
					for(jj=nv+1; jj<nSec; jj++){
						SecList[nv-1] = SecList[nv];
					}
                    
					break;
				}
			}
		}
		jobs_to_be_found = vacancies_remain + tot_avail;
		iterations++;
	}
    
	double check = 0.0;
	for(int nj=0; nj < num_Sectors; nj++) {
		check += (Sectors[nj].employ_spare - Sectors[nj].employ_redundancy);
	}
	if(do_desperate && (check > 0.0))
		desperate_placed = Only_One_For_The_Job();
	else
		desperate_placed = 0;
    
	num_placed += newly_placed + desperate_placed;
    
	//printf("Time %f %s num_placed: %d newly_placed: %d desperate_placed: %d\n", subjective_time, name, num_placed, newly_placed, desperate_placed);
    
	//Clean up
	Free(SecList);
    
	return;
}

/* Tidy up the paper work once have the job */
void Urban::Sort_Placement(int check, int i, int r, int c, int nj, int k)
{
	int num_cells = rows * cols;
	int jj = 0;
    
    // Update skilled list
	Sectors[i].tot_skilled += 1.0; // Just adding up people with those skills in the system - now add those who are looking for a new job
    
    // Update vacancies remaining and Business employee count
	land_parcels[r][c].tot_vacant_jobs[i] -= 1.0;
	if(land_parcels[r][c].tot_vacant_jobs[i] < 0.0)
		land_parcels[r][c].tot_vacant_jobs[i] = 0.0;
    
	if(Sectors[i].employ_spare > 0.0){
		Sectors[i].employ_spare -= 1.0;
		if(Sectors[i].employ_spare < 0.0)
			Sectors[i].employ_spare = 0.0;
	}
	Sectors[i].job_adds -= 1.0;
	if(Sectors[i].job_adds < 0.0)
		Sectors[i].job_adds = 0.0;
    
	vacancies_remain--;
	jobless_count--;
    
	//if(!strcmp("carnarvon",name))
	//	printf("Time: %f %s vacancies_remain: %d\n", subjective_time, name, vacancies_remain);
    
	if(vacancies_remain < 0)
		vacancies_remain = 0;
	if(jobless_count < 0)
		jobless_count = 0;
    
	// Contract the list for the job placed
	for(jj=nj+1; jj<Sectors[i].num_Unemployment_Market; jj++){
		Sectors[i].UnEmploymentMarket[jj-1].home_r = Sectors[i].UnEmploymentMarket[jj].home_r;
		Sectors[i].UnEmploymentMarket[jj-1].home_c = Sectors[i].UnEmploymentMarket[jj].home_c;
		Sectors[i].UnEmploymentMarket[jj-1].nh = Sectors[i].UnEmploymentMarket[jj].nh;
		Sectors[i].UnEmploymentMarket[jj-1].np = Sectors[i].UnEmploymentMarket[jj].np;
	}
	Sectors[i].num_Unemployment_Market--;
	if(Sectors[i].num_Unemployment_Market < 0)
		Sectors[i].num_Unemployment_Market = 0;
    
    // Also if jobs exhausted for this location put it to the bottom of the stack
	if(check){
		if((land_parcels[r][c].tot_vacant_jobs[i] <= 0.0) && (land_parcels[r][c].spare_beds <= 0.0)){
			for(jj=k+1; jj<num_cells; jj++){
				RankJob[i].potential[jj-1] = RankJob[i].potential[jj];
				RankJob[i].rankid_r[jj-1] = RankJob[i].rankid_r[jj];
				RankJob[i].rankid_c[jj-1] = RankJob[i].rankid_c[jj];
			}
			RankJob[i].potential[jj-1] = 0.0;
			RankJob[i].rankid_r[jj-1] = r;
			RankJob[i].rankid_c[jj-1] = c;
		}
	}
    
	//if(!strcmp(name,"carnarvon"))
	//	printf("Time: %f name %s sector: %d has shortened list so new vacancies_remain: %d (jobless_count: %d, num_Unemployment_Market: %d)\n",
	//			subjective_time, name, i, vacancies_remain, jobless_count, Sectors[i].num_Unemployment_Market);
    
}

/* Routine to check for a set in the current cell */
int Urban::CheckForSeat(int check, int r, int c, int i, int nr, int nc, int nh, int np)
{
	double num_emp = 0.0;
	double sze = 0.0;
	int ir = 0, bn = 0;
	int jj = 0, nm = 0;
	int job_placed = 0;
	int do_break = 0;
	int check_next = 0;
    
	//if(!strcmp("carnarvon", name))
	//	printf("%s dealing with check: %d, r: %d, c: %d, i: %d, nr: %d, nc: %d, nh: %d, np: %d\n", name, check, r, c, i, nr, nc, nh, np);
    
	if(!check) { // Looking specifically for vacant jobs
		for(jj=0; jj<land_parcels[r][c].num_business; jj++){
			//if(!strcmp("carnarvon", name))
			//	printf("Time: %f, %s looking at business %d of type: %d looking for type %d - fyi num_Movers: %d vac: %f\n", subjective_time, name, jj, land_parcels[r][c].Businesses[jj].industry_type, i, num_Movers, land_parcels[r][c].Businesses[jj].jobs_vacant);
            
			if(land_parcels[r][c].Businesses[jj].industry_type == i){
				if(land_parcels[r][c].Businesses[jj].jobs_vacant > 0.0){
					// If existing jobs vacant then they land a job - update demographic info appropriately
					land_parcels[r][c].Businesses[jj].jobs_vacant -= 1.0;
					land_parcels[r][c].Businesses[jj].employees += 1.0;
                    
					if(land_parcels[r][c].Businesses[jj].jobs_vacant < 0.0)
						land_parcels[r][c].Businesses[jj].jobs_vacant = 0.0;
                    
					if((nr >= 0) && (nc >= 0)){
						// A person with a home lands a job
						land_parcels[nr][nc].Household[nh].People[np].job_type = i;
						land_parcels[nr][nc].Household[nh].People[np].job_c = c;
						land_parcels[nr][nc].Household[nh].People[np].job_r = r;
						land_parcels[nr][nc].Household[nh].People[np].income = Sectors[i].wage_rate;
						job_placed = 1;
                        
						//if(!strcmp(name,"carnarvon"))
						//	printf("%s placed body in business %d type: %d, with remaining vacancies: %f (vacancies_remain: %d)\n",
						//			name, jj, land_parcels[r][c].Businesses[jj].industry_type, land_parcels[r][c].Businesses[jj].jobs_vacant, vacancies_remain);
                        
						break;
					} else {
						// Must be someone on the Move
						for(nm = 0; nm < num_Movers; nm++){
							// Check if the mover has the right credentials and hasn't secured a job as yet
                            
							//if(!strcmp("carnarvon", name))
							//	printf("%s nm: %d cred: %d (vs %d), jr: %d - num_Movers: %d\n", name, nm, Movers[nm].job_creds, i, Movers[nm].job_r, num_Movers);
                            
							if((Movers[nm].job_creds == i) && (Movers[nm].job_r < 0)){
								Movers[nm].job_r = r;
								Movers[nm].job_c = c;
								job_placed = 1;
                                
								//if(!strcmp(name,"carnarvon"))
								//	printf("%s placed body in business %d type: %d, with remaining vacancies: %f (vacancies_remain: %d)\n",
								//			name, jj, land_parcels[r][c].Businesses[jj].industry_type, land_parcels[r][c].Businesses[jj].jobs_vacant, vacancies_remain);
                                
								break;
							}
						}
						if(job_placed > 0)
							break;
					}
				}
			}
		}
		if(!job_placed)
			check = 1;
	}
    
	if(check){  // Just looking for a spare seat
		if(land_parcels[r][c].spare_seats) {
			for(jj=0; jj<land_parcels[r][c].num_business; jj++){
				do_break = 0;
                
				//if(!strcmp("carnarvon", name))
				//	printf("Time: %f, %s looking for spare seat in business %d of type: %d vs sec: %d\n", subjective_time, name, jj, land_parcels[r][c].Businesses[jj].industry_type, i);
                
				// If extra jobs possible
				if(land_parcels[r][c].Businesses[jj].industry_type == i){
					bn = land_parcels[r][c].Businesses[jj].building_num;
                    
                    //					if(bn >= land_parcels[r][c].num_buildings){
                    //						printf("%s - building num is greater than num buildings, bn = %d, num_buildings = %d, r = %d. c = %d, jj = %d\n",
                    //								name, bn, land_parcels[r][c].num_buildings, r, c, jj);
                    //						abort();
                    //					}
					if(bn > -1) {
						sze = land_parcels[r][c].Buildings[bn].size;
						ir = land_parcels[r][c].Buildings[bn].is_residential;
					} else {
						sze = LandUses[i].units_needed;
						ir = 0;
					}
					sze *= ((km2_per_parcel * 1000000) / num_units_per_parcel); // Convert to m2
                    
					if(ir) {
						num_emp = sze / area_per_telecommuter;
					} else {
						num_emp = sze / area_per_job;
					}
                    
					//if(!strcmp("carnarvon", name))
					//	printf("Time: %f %s doing check against %f employees: %f vs %f (base: %f, overload: %f, bn: %d, sze: %f, ir: %d, area_per_telecommuter: %f, area_per_job: %f)\n",
					//			subjective_time, name, num_emp, land_parcels[r][c].Businesses[jj].employees, (land_parcels[r][c].Businesses[jj].employees_base * Sectors[i].overload_scalar), land_parcels[r][c].Businesses[jj].employees_base, Sectors[i].overload_scalar, bn, sze, ir, area_per_telecommuter, area_per_job);
                    
					// So if number of possible employees based on space is greater than what's already employed AND all possible space not already crammed vs base rate then ok to employ them here
					if((num_emp > land_parcels[r][c].Businesses[jj].employees) && (land_parcels[r][c].Businesses[jj].employees < (land_parcels[r][c].Businesses[jj].employees_base * Sectors[i].overload_scalar))){
						land_parcels[r][c].Businesses[jj].employees += 1.0;
						land_parcels[r][c].spare_seats -= 1.0;
                        
						check_next = 1;
						if((nr >= 0) && (nc >= 0) && (land_parcels[nr][nc].num_houses > nh)){
							if(land_parcels[nr][nc].Household[nh].family_size > np){
								land_parcels[nr][nc].Household[nh].People[np].job_type = i;
								land_parcels[nr][nc].Household[nh].People[np].job_c = c;
								land_parcels[nr][nc].Household[nh].People[np].job_r = r;
								land_parcels[nr][nc].Household[nh].People[np].income = Sectors[i].wage_rate;
								job_placed = 1;
								check_next = 0;
								do_break = 1;
                                
								//if(!strcmp(name,"carnarvon"))
								//	printf("%s placed body in business %d type: %d, with remaining vacancies: %f (spare: %f, vacancies_remain: %d)\n",
								//			name, jj, land_parcels[r][c].Businesses[jj].industry_type, land_parcels[r][c].Businesses[jj].jobs_vacant, land_parcels[r][c].spare_seats, vacancies_remain);
                                
							}
						}
						if(check_next){
							// Must be someone on the Move
                            
							for(nm = 0; nm < num_Movers; nm++){
                                
								//if(!strcmp("carnarvon", name))
								//	printf("%s nm: %d cred: %d (vs %d), jr: %d - num_Movers: %d\n", name, nm, Movers[nm].job_creds, i, Movers[nm].job_r, num_Movers);
                                
								// Check if the mover has the right credentials and hasn't secured a job as yet
								if((Movers[nm].job_creds == i) && (Movers[nm].job_r < 0)){
									Movers[nm].job_r = r;
									Movers[nm].job_c = c;
									job_placed = 1;
									do_break = 1;
                                    
									//if(!strcmp(name,"carnarvon"))
									//	printf("%s placed body in business %d type: %d, with remaining vacancies: %f (spare: %f, vacancies_remain: %d)\n",
									//			name, jj, land_parcels[r][c].Businesses[jj].industry_type, land_parcels[r][c].Businesses[jj].jobs_vacant, land_parcels[r][c].spare_seats, vacancies_remain);
                                    
								}
							}
						}
					}
				}
				if(do_break)
					break;
			}
		}
	}
    
	return job_placed;
}

/** When there's a shortage of applicants go straight in **/
int Urban::Only_One_For_The_Job()
{
	double check_value = 0.0;
	double check = 0.0;
	double check1 = 0.0;
	double check2 = 0.0;
	int nj = 0, nm = 0;
	int num_placed = 0;
	int i = 0, nr = 0, nc = 0, nh = 0, np = 0;
	int r = 0, c = 0, k = 0;
	int job_placed = 0;
	int num_cells = rows * cols;
    
	// Iterate over sectors that are actually a job type
	for(nj=tourism_op_id; nj < homeduties_id; nj++) {
		check1 = (Sectors[nj].employ_spare - Sectors[nj].employ_redundancy);
		check2 = Sectors[nj].immigrants;
		check += Max(check1,check2);
		job_placed = 0;
		i = nj;
		if(check > 0.0){
			for(nm=0; nm<Sectors[nj].num_Unemployment_Market; nm++){
				job_placed = 0;
				nr = Sectors[nj].UnEmploymentMarket[nm].home_r;
				nc = Sectors[nj].UnEmploymentMarket[nm].home_c;
				nh = Sectors[nj].UnEmploymentMarket[nm].nh;
				np = Sectors[nj].UnEmploymentMarket[nm].np;
                
				// Find the location of the job
				for(k=0; k<num_cells; k++){
					check_value = RankJob[i].potential[k];
                    
					//if(!strcmp("carnarvon", name))
					//	printf("Time: %f, %s trying to place only job of type: %d - trying cell k: %d which is rated: %f, min_job_potential: %f\n", subjective_time, name, i, k, check_value, min_job_potential);
                    
					if(check_value < min_job_potential){
						break; // Because if this one is not up to snuff none will be as sorted decreasingly
					}
					// Ok so see if job actually available there
					r = RankJob[i].rankid_r[k];
					c = RankJob[i].rankid_c[k];
                    
					if((r < 0) || (c < 0))
						break;
                    
					// See if job actually available
					job_placed = CheckForSeat(0, r, c, i, nr, nc, nh, np);
                    
					if(job_placed)
						break;
				}
				if(!job_placed){
					// Take it where ever it is - out of desperation
					for(r=0; r<rows; r++){
						for(c=0; c<cols; c++){
							if((land_parcels[r][c].sector_present[nj] > 0.0)){
								job_placed = CheckForSeat(0, r, c, i, nr, nc, nh, np);
							}
							if(job_placed)
								break;
						}
						if(job_placed){
							break;
						}
					}
				}
                
				if(job_placed){
					Sort_Placement(0, nj, r, c, nm, -1);
					num_placed++;
				}
			}
		}
	}
	return num_placed;
}


/*------------------------------------------------- Industry and residential suitabiity related routines ----------------------------------------------------------------*/

/** Loop over all grid cells to find suitability
 * surface components for industry and housing
 *
 * Then do ratings for zoning decisions
 **/
void Urban::Potential_Weightings(double t, int r, int c)
{
	double y2 = 0.0, x2 = 0.0;
	int nr = 0, nc = 0, j = 0, i = 0;
	double potential_pool = 0.0;
	double dist = 0.0;
	double step1 = 0.0;
	double prof_val = (double)(num_Incomes);
	double prof_default_value = 1 / prof_val;
    
	double y1 = land_parcels[r][c].location.y;
	double x1 = land_parcels[r][c].location.x;
    
	//Reinit
	for(i = 0; i<num_Sectors; i++){
		Access_minjob_dist[i] = 0.0;
		Access_business_dist[i] = 0.0;
	}
	for(i = 0; i<num_Incomes; i++){
		Access_employdist[i] = 0.0;
	}
    
	int do_zoning_aspects = 0;
	if(t >= next_rezoning){
		// Zoning has potentially changed so initialise in prep for new calcs
		do_zoning_aspects = 1;
		for(i = 0; i<num_Landuse; i++){
			Access_enviro_zoning[i] = 0.0;;
			Access_council_zoning[i] = 0.0;
			for(j=0; j<num_Incomes; j++){
				Access_public_opinion[i][j] = 0.0;
			}
		}
	}
    
	//printf("Time: %e, %s updating weightings for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	for (nr = 0; nr < rows; nr++) {
		for (nc = 0; nc < cols; nc++) {
			y2 = land_parcels[nr][nc].location.y;
			x2 = land_parcels[nr][nc].location.x;
			dist = sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
			if(dist < cellsze)
				dist = 0.5 * cellsze;
            dist /= (1000.0 * Distance::METRES); // Distance in kms
            
			// For businesses in this grid cell find accessibility
			// of employees and complimentary industry types.
			// Unlike the infrastructure related accessibility this will need to
			// be updated each time step as households and businesses may have moved
			//
			// Also for residential in this grid cell find accessibility
			// to employment opportunities
			for(j=0; j<num_Incomes; j++){
				// Potentially should do this as a sum over multiple job types to allow
				// for upward mobility, but for now use broad salary bands and assume
				// once entered the adult workforce then in that income bracket forever
				step1 = land_parcels[nr][nc].income_potential_profile[j];
				if(!step1)
					step1 = prof_default_value;
				potential_employ[j] = step1 / (dist + small_num);
                
				if(potential_employ[j] > Access_employdist[j]){
					Access_employdist[j] = potential_employ[j];
				}
			}
			for(i = 0; i<num_Sectors; i++){
				potential_pool = 0.0;
				for(j=0; j<num_Incomes; j++){
					potential_pool += (land_parcels[nr][nc].income_profile[j] * typical_income_profile[i][j] / (dist + small_num));
				}
				if(potential_pool > Access_minjob_dist[i]){ // As want max value of potential employees at closest distance
					Access_minjob_dist[i] = potential_pool;
				}
				potential_pool = 0.0;
				for(j = 0; j<num_Sectors; j++){
					potential_pool += (land_parcels[nr][nc].business_profile[j] * typical_business_profile[i][j] / (dist + small_num));
				}
				if(potential_pool > Access_business_dist[i]){ // As want max value of potential employees at closest distance
					Access_business_dist[i] = potential_pool;
				}
			}
			// Check for info update for zoning purposes
			Do_Planning_Prep(t,nr,nc,dist);
		}
	}
	// Update accessibility to these features before getting overall potential weighting
	for(int i = 0; i<num_Sectors; i++){
		land_parcels[r][c].potential_employee_pool[i] = Access_minjob_dist[i];
		land_parcels[r][c].localisation[i] = Access_business_dist[i];
	}
	for(i = 0; i<num_Incomes; i++){
		land_parcels[r][c].employment_opportunities[i] = Access_employdist[i];
	}
	// Only update zoning contributions if zoning has changed
	if(do_zoning_aspects){
		for(i = 0; i<construction_site_id; i++){
			land_parcels[r][c].zoning[i].council_rating = Access_council_zoning[i];
			for(j=0; j<num_Incomes; j++){
				land_parcels[r][c].zoning[i].public_rating[j] = Access_public_opinion[i][j];
			}
			land_parcels[r][c].zoning[i].enviro_rating = Access_enviro_zoning[i];
		}
	}
    
	Potential_Job_Weighting(r, c);
	Potential_Home_Weighting(r, c);
    
	return;
}

/** Find suitability surface for jobs, businesses
 * For now assumes businesses roughly remain of same gross class
 * as when site first developed (i.e. job turnover can represent
 * old retail site going over to another business that uses retail
 * setting/floor space, but don't explicitly play out specific
 * business closures and placement (so only time num_business
 * incremented is in the placement new developments)
 * **/
void Urban::Potential_Job_Weighting(int r, int c)
{
	int j = 0;
    
	double max_spare = 0;
	double trans_scalar = 0.0;
	double zoning_allowed = 0.0;
	double vacancies = 0.0;
	double totjobs = 0.0;
	double spare = 0.0;
	double ncount = 0.0;
	double avg_build_age = 0.0;
	double needs_transport = 0.0;
	double prof_val = (double)(num_Sectors);
	double min_rating = 1 / prof_val;
    
	double a = (double)(land_parcels[r][c].units_used);
	double b = (double)(num_units_per_parcel);
	double density = a/b;
	double max_possible_jobs = (land_parcels[r][c].non_residential_area * ((km2_per_parcel * 1000000) / num_units_per_parcel) / area_per_job) + (land_parcels[r][c].residential_area * ((km2_per_parcel * 1000000) / num_units_per_parcel) / area_per_telecommuter);
    
	if(!density)
		density = small_num;
    
	//printf("Time: %e, %s updating job weightings for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	for(int i = 0; i<num_Sectors; i++){
        
		//printf("%s r: %d, c: %d doing sector %d with presence: %d\n", name, r, c, i, land_parcels[r][c].sector_present[i]);
        
        // Find number vacant job slots - existing vacancies and difference between the jobs on site and max possible
        // Includes all commerical building types and proportion of residential (to cover telecommuting etc)
		vacancies = 0.0;
		totjobs = 0.0;
		for(j=0; j<land_parcels[r][c].num_business; j++){
			if(land_parcels[r][c].Businesses[j].industry_type == i){
				vacancies += land_parcels[r][c].Businesses[j].jobs_vacant;
				totjobs += (land_parcels[r][c].Businesses[j].jobs_vacant + land_parcels[r][c].Businesses[j].employees);
				if(land_parcels[r][c].Businesses[j].employees > 0.0){
					land_parcels[r][c].sector_present[i] += 1; // Recognise the sector is here
				}
			}
		}
		spare = max_possible_jobs - totjobs;
		vacancies += spare;
		if(vacancies < 0.0)
			vacancies = min_rating;
		if(spare > max_spare)
			max_spare = spare;
		land_parcels[r][c].job_rating[i] *= vacancies;
        
        // Only continue if the sector is present in this grid cell - don't do this first
        // as occassionally the update above has caught a business missed elswhere
		if(!land_parcels[r][c].sector_present[i]){
			land_parcels[r][c].job_rating[i] = 0.0;
            
			//if(!strcmp("carnarvon",name))
			//	printf("Time: %f, %s r: %d, c: %d, sector: %d, job_rating: %f (max: %f), vacancies: %f (max_possible_jobs: %f, totjobs: %f), rel_value: %f, pref_density: %f, density: %f, avg_build_age: %f, trans_scalar: %f, zoning_allowed: %f, localisation: %f, potential_employees: %f sec_present: %d\n",
			//		subjective_time, name, r, c, i, land_parcels[r][c].job_rating[i], max_job_rating[i], vacancies, max_possible_jobs, totjobs, land_parcels[r][c].rel_value[i], pref_density[i], density, avg_build_age, trans_scalar, zoning_allowed, land_parcels[r][c].localisation[i], land_parcels[r][c].potential_employee_pool[i], land_parcels[r][c].sector_present[i]);
            
			continue;
		}
        
        // Accessibility to population to act as employees - income types should be associated
        // with correct business types.
		land_parcels[r][c].job_rating[i] = land_parcels[r][c].potential_employee_pool[i];
        
        // Localisation - i.e. Weighting inversely proportional to other industries of the same type
        // or ones interlinked with (e.g. manufacturers and their suppliers)
		land_parcels[r][c].job_rating[i] *= land_parcels[r][c].localisation[i];
        
        // Transport access
		trans_scalar = 0.0;
		needs_transport = 0.0;
		zoning_allowed = 0.0;
		for(j = 0; j<construction_site_id; j++){
			if(LandUses[j].SectorMatch[i]){
				needs_transport += LandUses[j].need_trans;
				trans_scalar += LandUses[j].SectorMatch[i] * LandUses[j].need_trans * land_parcels[r][c].accessibility[j]; 	// distance to necessary transport for that landuse
                
                // General zoning layout
				zoning_allowed += LandUses[j].SectorMatch[i] * Min(land_parcels[r][c].zoning[j].current_amt, land_parcels[r][c].zoning[j].desired_amt);
				ncount += 1.0;
			}
		}
		if(!needs_transport)
			trans_scalar = 1.0;
		else
			trans_scalar /= needs_transport; // to get weight average transport accessibility
		land_parcels[r][c].job_rating[i] *= trans_scalar;
        
		if(ncount)
			zoning_allowed /= ncount;
		// Defer use of zoning_allowed until see if a job already there
        
        // Building age - to take into account general "look", "quality" and sensitivity to changing architectural fashions of different industries
		if(building_important[i]){
			avg_build_age = 0.0;
			if(land_parcels[r][c].num_buildings){
				for(j=0; j<land_parcels[r][c].num_buildings; j++){
					avg_build_age += ((double)land_parcels[r][c].Buildings[j].age);
				}
				avg_build_age /= ((double)(land_parcels[r][c].num_buildings));
				land_parcels[r][c].job_rating[i] *= (building_max_age[i] / (avg_build_age + small_num));
			} else {
				land_parcels[r][c].job_rating[i] = 0.0;
				continue;		// No point going any further as no where for them to work
			}
		}
        
        // Density - all but service industry tend to like less dense types
		land_parcels[r][c].job_rating[i] *= pref_density[i] / density;
        
        // Prices/costs of occupying that site (e.g. rents, land taxes etc)
		land_parcels[r][c].job_rating[i] *= land_parcels[r][c].rel_value[i];
        
        // Bring in final zoning contribution
		if(!zoning_allowed && totjobs)
			zoning_allowed = 1.0;
		land_parcels[r][c].job_rating[i] *= zoning_allowed; 		// current and coming zoning (whether possible or not)
        
		if(!land_parcels[r][c].job_rating[i] && land_parcels[r][c].sector_present[i])
			land_parcels[r][c].job_rating[i] = min_rating;
        
        // Compare against maximum and update maximum if approrpiate
		if(land_parcels[r][c].job_rating[i] > max_job_rating[i])
            max_job_rating[i] = land_parcels[r][c].job_rating[i];
        
		//if(!strcmp("carnarvon",name))
		//	printf("Time: %f, %s r: %d, c: %d, sector: %d, job_rating: %f (max: %f), vacancies: %f (max_possible_jobs: %f, totjobs: %f), rel_value: %f, pref_density: %f, density: %f, avg_build_age: %f, trans_scalar: %f, zoning_allowed: %f, localisation: %f, potential_employees: %f sec_present: %d\n",
		//		subjective_time, name, r, c, i, land_parcels[r][c].job_rating[i], max_job_rating[i], vacancies, max_possible_jobs, totjobs, land_parcels[r][c].rel_value[i], pref_density[i], density, avg_build_age, trans_scalar, zoning_allowed, land_parcels[r][c].localisation[i], land_parcels[r][c].potential_employee_pool[i], land_parcels[r][c].sector_present[i]);
        
	}
	land_parcels[r][c].spare_seats = max_spare;
    
	return;
}

/** Find suitability surface for housing **/
void Urban::Potential_Home_Weighting(int r, int c)
{
	double vacancies = 0.0;
	double beds = 0.0;
	double totbeds = 0.0;
	double spare = 0.0;
	double max_spare = 0.0;
	double ans = 0.0;
	double avg_build_age = 0.0;
	double layout_scalar = 0.0;
	double near_shops = 0.0;
	double zoning_allowed = 0.0;
	double ncount = 0.0;
	double trans_scalar = 0.0;
	double vac_step = 0.0;
	double step1 = 0.0;
	double step2 = 0.0;
	int j = 0;
	int ltype = 0;
	int needs_transport = 0;
    
	double a = (double)(land_parcels[r][c].units_used);
	double b = (double)(num_units_per_parcel);
	double density = a/b;
	double density_calc;
	double prof_val = (double)(num_Incomes);
	double prof_default_value = 1 / prof_val;
	prof_val = 0.0;
    
	//printf("Time: %e, %s updating home weightings for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	if(!r && !c){
		for(j = 0; j<num_Landuse; j++){
			tot_current_vacancy[j] = 0;
            
			/* Update values in long term vacancy record */
			ans = 0.0;
			for(int i=0; i<memory_period; i++){ // remembering most recent is stored in spot memory_period in vector of size memory_period+1
				tot_struct_vacancy[i][j] = tot_struct_vacancy[i+1][j];
				ans += tot_struct_vacancy[i][j];
			}
			tot_struct_vacancy[memory_period+1][j] = ans / memory_length;
		}
	}
    
	// Find actual vacancies - not counting tourist accommodation
	//totbeds = land_parcels[r][c].residential_area * ((km2_per_parcel * 1000000) / num_units_per_parcel) / area_per_bed; - now replaced with call to num_poss_inhab
	vacancies = 0.0;
	beds = 0.0;
	totbeds = 0.0;
	for(j=0; j<land_parcels[r][c].num_buildings; j++){
		step1 = ((double)(land_parcels[r][c].Buildings[j].age));
		step2 = ((double)(land_parcels[r][c].num_buildings));
		avg_build_age += step1 / step2;
        
		//printf("Time: %f %s r: %d, c: %d, building %d is_residential: %d, is_touristaccomodation: %d, num_poss_inhab: %d\n", subjective_time, name, r, c, j, land_parcels[r][c].Buildings[j].is_residential, land_parcels[r][c].Buildings[j].is_touristaccomodation, land_parcels[r][c].Buildings[j].num_poss_inhab);
        
		if(land_parcels[r][c].Buildings[j].is_residential && !land_parcels[r][c].Buildings[j].is_touristaccomodation){
			vac_step = (double)(land_parcels[r][c].Buildings[j].is_vacant);
			if(!vac_step)
				vac_step = min_attractiveness;
			vacancies += vac_step * land_parcels[r][c].Buildings[j].num_poss_inhab;
			totbeds += land_parcels[r][c].Buildings[j].num_poss_inhab;
		}
		ltype = land_parcels[r][c].Buildings[j].landtype;
		tot_current_vacancy[ltype] += land_parcels[r][c].Buildings[j].is_vacant;
		tot_struct_vacancy[memory_period][ltype] += land_parcels[r][c].Buildings[j].is_vacant;
	}
	tot_beds += totbeds;
	beds = land_parcels[r][c].num_inhabitants;
	spare = totbeds - beds;
	if(spare < 0.0)
		spare = 0.0;
	if(spare > max_spare)
		max_spare = spare;
	vacancies += spare;
	if(vacancies <= 0.0)	// So have some level attractiveness even in packed or under developed areas
		vac_step = min_attractiveness;
    
	for(int i=0; i<num_Incomes; i++){
        
        // Only continue if a residential area
		if(!land_parcels[r][c].num_houses){
			land_parcels[r][c].home_rating[i] = 0.0;
			continue;
		} else
			land_parcels[r][c].home_rating[i] = 1.0;
        
        // Suitability based on land use mix in this grid cell and its neighbourhood
        // Residential likes residential or natural while being close to retail
        // Residential dislikes industrial
		for(j = 0; j<construction_site_id; j++){
			if(LandUses[j].HomeMatch[i]){
				near_shops += LandUses[j].HomeMatch[i] * land_parcels[r][c].neighbours[i];
				ncount += 1.0;
                
                // General zoning layout
				zoning_allowed += LandUses[j].HomeMatch[i] * Min(land_parcels[r][c].zoning[j].current_amt, land_parcels[r][c].zoning[j].desired_amt);
                
                // Distance to amenities
				layout_scalar = LandUses[j].HomeMatch[i] * land_parcels[r][c].gen_layout[j];
                
                // Transport accessibility - across all suitable transport methods
				needs_transport += LandUses[j].need_trans;
				trans_scalar += LandUses[j].HomeMatch[i] * LandUses[j].need_trans * land_parcels[r][c].accessibility[j]; 	// distance to necessary transport for that landuse
			}
		}
		if(!needs_transport)
			trans_scalar = 1.0;
		else
			trans_scalar /= needs_transport; // to get weight average transport accessibility
		land_parcels[r][c].home_rating[i] *= trans_scalar;
        
		if(ncount){
			zoning_allowed /= ncount;
			near_shops /= ncount;
		}
		land_parcels[r][c].home_rating[i] *= zoning_allowed; 		// current and coming zoning (whether possible or not)
		land_parcels[r][c].home_rating[i] *= near_shops;			// neighbourhood effect
		land_parcels[r][c].home_rating[i] *= layout_scalar;			// effect of distance to amenities (e.g. schools or sporting grounds etc)
        
        // Distance to employment
		land_parcels[r][c].home_rating[i] *= land_parcels[r][c].employment_opportunities[i];
        
        // Suitability based on building types and ages - reflects whether high income aiming or wealthy
        // neighbourhood or low income in old housing or "slums"- to take into account general "look",
        // "quality" and sensitivity to changing architectural fashions of different income levels
        // For now assume homeduties_id is representative of housing desires
        // TODO: Have vector that's the equivalent of building_max_age for incomes not sectors
		if(building_important[i]){
			avg_build_age = 0.0;
			if(land_parcels[r][c].num_buildings){
				land_parcels[r][c].home_rating[i] *= (building_max_age[homeduties_id] / (avg_build_age + small_num));
			} else {
				land_parcels[r][c].home_rating[i] = 0.0;
				continue;		// No point going any further as no where for them to work
			}
		}
        
        // Land prices, or price of occupying the location (rent, land taxes etc)
		land_parcels[r][c].home_rating[i] *= land_parcels[r][c].rel_residential_value[i];
        
        // Density preference
		if((pref_residential_density[i] > density * ( 1.0 - density_thresh)) || (pref_residential_density[i] < density * (1.0 + density_thresh)))
			density_calc = pref_residential_density[i] / (density + small_num);
		else
			density_calc = min_attractiveness;
		land_parcels[r][c].home_rating[i] *= density_calc;
        
        // Account for vacancies
		land_parcels[r][c].home_rating[i] *= vacancies;
        
        // Suitability surface based on criteria like income
        // (other life style or life history characteristics could also be used)
        // Income vs proportion of the neighbourhood of that income type
        // (represents neighbourhood quality or type)
		if(land_parcels[r][c].income_profile[i] > 0.0)
			prof_val = land_parcels[r][c].income_profile[i];
		else // No existing profile so assume flat distribution
			prof_val = prof_default_value;
		land_parcels[r][c].home_rating[i] *= prof_val;
        
        // Stratification into children and non-children (life style choice so if all
        // else fails family could move into non-child neighbourhood etc)
		if(!land_parcels[r][c].num_children)
			land_parcels[r][c].family_rating[i] = land_parcels[r][c].home_rating[i] * min_childless_rating;
		else
			land_parcels[r][c].family_rating[i] = land_parcels[r][c].home_rating[i] * land_parcels[r][c].num_children;
        
		if(land_parcels[r][c].home_rating[i] > max_home_rating[i])
			max_home_rating[i] = land_parcels[r][c].home_rating[i];
		if(land_parcels[r][c].family_rating[i] > max_family_rating[i])
			max_family_rating[i] = land_parcels[r][c].family_rating[i];
        
		/*
         if(subjective_time > 2448250.0) {
         printf("Time: %f %s r: %d, c: %d, i: %d, rating: %f (max: %f), prof_val: %f (income_prof: %f, default: %f), vacancies: %f, (totbeds: %f) density: %f (units_used: %d, num_units_per_parcel: %d), pref_res_density: %f, (density_calc: %f) rel_res_val: %f, avg_build_age: %f, building_max_age: %f ",
         subjective_time, name, r, c, i, land_parcels[r][c].home_rating[i], max_home_rating[i], prof_val, land_parcels[r][c].income_profile[j], prof_default_value, vacancies, totbeds, density, land_parcels[r][c].units_used, num_units_per_parcel, pref_residential_density[i], density_calc, land_parcels[r][c].rel_residential_value[i], avg_build_age, building_max_age[i]);
         printf("employ_opp: %f layout: %f, shops: %f, zoning: %f, trans_scalar: %f, num_houses: %d, income_profile_real: %f\n",
         land_parcels[r][c].employment_opportunities[i], layout_scalar, near_shops, zoning_allowed, trans_scalar, land_parcels[r][c].num_houses, land_parcels[r][c].income_profile_real);
         //abort();
         }
         */
	}
	land_parcels[r][c].spare_beds = max_spare;
    
	check_spare += max_spare;
    
	return;
}

/** Rank Job and housing options so can easily do placements **/
void Urban::Rank_Options()
{
	double check_value = 0.0;
	int r = 0, c = 0, j = 0, k = 0, i = 0;
	int jj = 0, nd = 0;
	int num_cells = rows * cols;
    
	//printf("Time: %e, %s rank options\n", subjective_time, name);
    
	// Reinit Rank arrays
	for(nd = 0; nd<num_cells; nd++){
		for(j = 0; j<num_Sectors; j++){
			RankJob[j].potential[nd] = 0.0;
			RankJob[j].rankid_r[nd] = -1;
			RankJob[j].rankid_c[nd] = -1;
		}
		for(j = 0; j<num_Incomes; j++){
			RankHomes[j].potential[nd] = 0.0;
			RankHomes[j].rankid_r[nd] = -1;
			RankHomes[j].rankid_c[nd] = -1;
			RankFamilyHomes[j].potential[nd] = 0.0;
			RankFamilyHomes[j].rankid_r[nd] = -1;
			RankFamilyHomes[j].rankid_c[nd] = -1;
		}
		for(j = 0; j<num_Landuse; j++){
			RankCouncilPlan[j].potential[nd] = 0.0;
			RankCouncilPlan[j].rankid_r[nd] = -1;
			RankCouncilPlan[j].rankid_c[nd] = -1;
			RankEnviroPlan[j].potential[nd] = 0.0;
			RankEnviroPlan[j].rankid_r[nd] = -1;
			RankEnviroPlan[j].rankid_c[nd] = -1;
			for(i = 0; i<num_Incomes; i++){
				RankIncomePlan[j].potential[i][nd] = 0.0;
				RankIncomePlan[j].rankid_r[i][nd] = -1;
				RankIncomePlan[j].rankid_c[i][nd] = -1;
			}
		}
	}
    
	// For each cell rank job and home suitability
	// Do ranking of jobs - only actual jobs though not the children and unemployed
	for(j = tourism_op_id; j<homeduties_id; j++){
		for (r = 0; r < rows; r++) {
			for (c = 0; c < cols; c++) {
				for(k=0; k<num_cells; k++){
					if(!max_job_rating[j])
						check_value = 0.0;
					check_value = land_parcels[r][c].job_rating[j] / (max_job_rating[j] + small_num);
                    
					//printf("Time: %f %s ranking jobs - r: %d, c: %d, sector: %d, k: %d, rating: %f, max: %f, check_val: %f, potential: %f\n",
					//		subjective_time, name, r, c, j, k, land_parcels[r][c].job_rating[j], max_job_rating[j], check_value, RankJob[j].potential[k]);
                    
					if(check_value <= 0.0) // Don't bother continuing as has no value
						break;
                    
					if((check_value >= RankJob[j].potential[k]) && (check_value > 0)){
						for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							RankJob[j].potential[nd+1] = RankJob[j].potential[nd];
							RankJob[j].rankid_r[nd+1] = RankJob[j].rankid_r[nd];
							RankJob[j].rankid_c[nd+1] = RankJob[j].rankid_c[nd];
						}
						/* Add new record */
						RankJob[j].potential[k] = check_value;
						RankJob[j].rankid_r[k] = r;
						RankJob[j].rankid_c[k] = c;
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
			}
		}
	}
	// Ranking of homes in general
	for(j = 0; j<num_Incomes; j++){
		for (r = 0; r < rows; r++) {
			for (c = 0; c < cols; c++) {
				for(k=0; k<num_cells; k++){
					check_value = land_parcels[r][c].home_rating[j] / (max_home_rating[j] + small_num);
                    
					/*
                     if(subjective_time > 2448620.0)
                     printf("Time: %f %s ranking home - r: %d, c: %d, income: %d, k: %d, rating: %f, max: %f, check_val: %f, potential: %f\n",
                     subjective_time, name, r, c, j, k, land_parcels[r][c].home_rating[j], max_home_rating[j], check_value, RankHomes[j].potential[k]);
                     */
                    
					if(check_value <= 0.0) // Don't bother continuing as has no value
						break;
                    
					if((check_value >= RankHomes[j].potential[k]) && (check_value > 0)){
						for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							RankHomes[j].potential[nd+1] = RankHomes[j].potential[nd];
							RankHomes[j].rankid_r[nd+1] = RankHomes[j].rankid_r[nd];
							RankHomes[j].rankid_c[nd+1] = RankHomes[j].rankid_c[nd];
						}
						/* Add new record */
						RankHomes[j].potential[k] = check_value;
						RankHomes[j].rankid_r[k] = r;
						RankHomes[j].rankid_c[k] = c;
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
			}
		}
	}
	// Ranking of family homes
	for(j = 0; j<num_Incomes; j++){
		for (r = 0; r < rows; r++) {
			for (c = 0; c < cols; c++) {
				for(k=0; k<num_cells; k++){
					check_value = land_parcels[r][c].family_rating[j] / (max_family_rating[j] + small_num);
                    
					/*
                     if(subjective_time > 2448620.0)
                     printf("Ranking family home - r: %d, c: %d, income: %d, k: %d, rating: %f, max: %f, check_val: %f, potential: %f\n", r, c, j, k, land_parcels[r][c].family_rating[j], max_family_rating[j], check_value, RankFamilyHomes[j].potential[k]);
                     */
                    
					if(check_value <= 0.0) // Don't bother continuing as has no value
						break;
                    
					if((check_value >= RankFamilyHomes[j].potential[k]) && (check_value > 0)){
						for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							RankFamilyHomes[j].potential[nd+1] = RankFamilyHomes[j].potential[nd];
							RankFamilyHomes[j].rankid_r[nd+1] = RankFamilyHomes[j].rankid_r[nd];
							RankFamilyHomes[j].rankid_c[nd+1] = RankFamilyHomes[j].rankid_c[nd];
						}
						/* Add new record */
						RankFamilyHomes[j].potential[k] = check_value;
						RankFamilyHomes[j].rankid_r[k] = r;
						RankFamilyHomes[j].rankid_c[k] = c;
                        
						//printf("Time: %f %s income: %d k: %d, storing family_ranking: %f, check_val: %f, base_rating: %f, max: %f\n",
						//		subjective_time, name, j, k, RankFamilyHomes[j].potential[k], check_value, land_parcels[r][c].family_rating[j], max_family_rating[j]);
                        
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
			}
		}
	}
	// Rank zoning
	for(j = 0; j<construction_site_id; j++){
		for (r = 0; r < rows; r++) {
			for (c = 0; c < cols; c++) {
				for(k=0; k<num_cells; k++){
					//printf("Ranking plans - r: %d, c: %d, landtype: %d, k: %d, council_rating: %f, enviro_rating: %f\n", r, c, j, k, land_parcels[r][c].zoning[j].council_rating, land_parcels[r][c].zoning[j].enviro_rating);
                    
					check_value = land_parcels[r][c].zoning[j].council_rating;
					if(check_value <= 0.0) // Don't bother continuing as has no value
						break;
                    
					if((check_value > RankCouncilPlan[j].potential[k]) && (check_value > 0)){
						for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							RankCouncilPlan[j].potential[nd+1] = RankCouncilPlan[j].potential[nd];
							RankCouncilPlan[j].rankid_r[nd+1] = RankCouncilPlan[j].rankid_r[nd];
							RankCouncilPlan[j].rankid_c[nd+1] = RankCouncilPlan[j].rankid_c[nd];
						}
						/* Add new record */
						RankCouncilPlan[j].potential[k] = check_value;
						RankCouncilPlan[j].rankid_r[k] = r;
						RankCouncilPlan[j].rankid_c[k] = c;
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
				for(k=0; k<num_cells; k++){
					check_value = land_parcels[r][c].zoning[j].enviro_rating;
					if(check_value <= 0.0) // Don't bother continuing as has no value
						break;
                    
					if((check_value > RankEnviroPlan[j].potential[k]) && (check_value > 0)){
						for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							RankEnviroPlan[j].potential[nd+1] = RankEnviroPlan[j].potential[nd];
							RankEnviroPlan[j].rankid_r[nd+1] = RankEnviroPlan[j].rankid_r[nd];
							RankEnviroPlan[j].rankid_c[nd+1] = RankEnviroPlan[j].rankid_c[nd];
						}
						/* Add new record */
						RankEnviroPlan[j].potential[k] = check_value;
						RankEnviroPlan[j].rankid_r[k] = r;
						RankEnviroPlan[j].rankid_c[k] = c;
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
				for(jj = 0; jj<num_Incomes; jj++){
					for(k=0; k<num_cells; k++){
						//printf("income: %d public_rating: %f\n", jj, land_parcels[r][c].zoning[j].public_rating[jj]);
						check_value = land_parcels[r][c].zoning[j].public_rating[jj];
						if(check_value <= 0.0) // Don't bother continuing as has no value
							break;
                        
						if((check_value > RankIncomePlan[j].potential[jj][k]) && (check_value > 0)){
							for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
								/* Shuffle existing records out of the way */
								RankIncomePlan[j].potential[jj][nd+1] = RankIncomePlan[j].potential[jj][nd];
								RankIncomePlan[j].rankid_r[jj][nd+1] = RankIncomePlan[j].rankid_r[jj][nd];
								RankIncomePlan[j].rankid_c[jj][nd+1] = RankIncomePlan[j].rankid_c[jj][nd];
							}
							/* Add new record */
							RankIncomePlan[j].potential[jj][k] = check_value;
							RankIncomePlan[j].rankid_r[jj][k] = r;
							RankIncomePlan[j].rankid_c[jj][k] = c;
							break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
						}
					}
				}
			}
		}
	}
    
	return;
}



/*------------------------------------------------- Access, real estate and development related routines -----------------------------------------------------------*/
/** Find spare beds per residence - i.e. places locals can live in */
void Urban::LoadBeds()
{
	int r = 0, c = 0, n = 0, bbn = 0;
    
	for(r=0; r<rows; r++){
		for(c=0; c<cols; c++){
			for(n=0; n<land_parcels[r][c].num_buildings; n++){
				// Update for the numbers who can live/use it - based on type
				land_parcels[r][c].Buildings[n].num_poss_inhab = GetInHab(land_parcels[r][c].Buildings[n].type, land_parcels[r][c].Buildings[n].size);
                
				//if(!strcmp("carnarvon",name))
				//	printf("%s has num_poss_inhab: %d as type: %d, size: %f\n", name, land_parcels[r][c].Buildings[n].num_poss_inhab, land_parcels[r][c].Buildings[n].type, land_parcels[r][c].Buildings[n].size);
                
			}
			for(n=0; n<land_parcels[r][c].num_houses; n++){
				if(land_parcels[r][c].Household[n].is_vacant){
					bbn = land_parcels[r][c].Household[n].building_num;
					num_sparebeds += land_parcels[r][c].Buildings[bbn].num_poss_inhab;
					land_parcels[r][c].spare_beds += land_parcels[r][c].Buildings[bbn].num_poss_inhab;
                    
					//if(!strcmp("coralbay",name))
					//	printf("%s has num spare_beds: %d (num_inhab: %d at :d, %d)\n", name, num_sparebeds, land_parcels[r][c].Buildings[bbn].num_poss_inhab, r, c);
                    
				}
			}
            
		}
	}
    
	return;
}

/** Get an age for a new individual **/
int Urban::GetNewAge(int child, int partner_age, int has_child, int childage, int this_sex)
{
	int this_age = 0;
	int this_decade = -1;
	int decade_mature = ceil(age_mature/10);
	double check_value = kernel->urnd();
	double cum_age = 0.0;
	double max_reprod_length = (double)(age_max_reprod - age_mature);
    
	if(child){
		// Child ages
		while((check_value > cum_age) && (this_decade <= decade_mature)){
			this_decade++;
			cum_age += cum_age_distrib[this_decade][this_sex] / cum_age_mature[this_sex];
		}
		this_age = (10 * this_decade) + ((int)floor(10.0 * kernel->urnd()));
		if(this_age > (age_mature - 1))
			this_age = age_mature -1;
	} else {
		// Adult ages
		if(partner_age > 0){
			// Age constrained by age of partner
			check_value = (kernel->urnd() - 0.5) * 2.0 * age_variance; // Take 0.5 off so that the variance could be +ve or -ve vs age of partner
			this_age = (int)(check_value + partner_age);
		} else {
			// Find from scratch
			cum_age = cum_age_mature[this_sex];
			this_decade = decade_mature;
			while((check_value > cum_age) && (this_decade <= decade_mature)){
				this_decade++;
				if(has_child)
					cum_age += cum_age_distrib[this_decade][this_sex] / cum_age_menopause[this_sex];
				else
					cum_age += cum_age_distrib[this_decade][this_sex];
			}
			this_age = (10 * this_decade) + ((int)floor(10.0 * kernel->urnd()));
		}
		if(this_age < age_mature)
			this_age = age_mature;
		if(has_child){ // Age constrained by the fact they have children
			if(this_age > (age_mature + max_reprod_length + childage))
				this_age = age_mature + max_reprod_length + childage;
			if(this_age < (age_mature + childage))
				this_age = age_mature + childage;
		}
	}
    
	return this_age;
}

/** Calculate changes in the population - aging, births, deaths and migration **/
void Urban::Update_Demographics(int r, int c)
{
	double check_value = 0.0;
	double probab_married = 0.0;
	double probab_leave = 0.0;
	double probab_dead = 0.0;
	double probab_renovate = 0.0;
	double inc_needed = 0.0;
	double zone_factor = 0.0;
	double probab_exit = 0.0;
	double parent_income = 0.0;
	double step1 = 0.0;
	double time_step = 1.0;
	double resident_num = 0.0;
	double this_income = 0.0;
	int parent_incometype = 0;
	int new_income = 0;
	int new_sze = 0;
	int wedding = 0;
	int new_landuse_class = 0;
	int new_build_class = 0;
	int hytpe = 0;
	int this_age = 0;
	int this_sex = 0;
	int new_baby = 0;
	int our_house = 0;
	int will_leave = 0;
	int leave_syst = 0;
	int family_moving = 0;
	int np = 0;
	int fsze = 0;
	int check_size = 0;
	int jr = 0;
	int jc = 0;
	int jtype = 0;
	int htype = 0;
	int i = 0;
	int num_conception = 0;
	int infant_count = 0;
	int children_count = 0;
	int just_changed = 0;
	int ni = 0;
	int type = 0;
	int start_immature = 0;
	int end_immature = 0;
	int newly_of_age = 0;
	int ncount = 0;
	int this_creds = 0;
	int decade = 0;
	int current_ltype = 0;
	int max_decade = ceil(max_life/10);
    
	//Initialise income counters
	double tot_local_pop = 0.0;
	for(ni = 0; ni<num_Incomes; ni++){
		income_counter[ni] = 0.0;
	}
    
	//printf("Time: %e, %s updating demographics for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	land_parcels[r][c].num_children = 0.0;
	land_parcels[r][c].num_infants = 0.0;
	land_parcels[r][c].num_inhabitants = 0;
    
	// Randomise house that start with so don't always sack people in the first house when CheckEmploymentStatus()
	int nh = (int)floor(kernel->urnd() * land_parcels[r][c].num_houses);
	while(ncount < land_parcels[r][c].num_houses){
		if(nh >= land_parcels[r][c].num_houses)
			nh = 0;	// Wrapped past the end of the list so cycle back to the first entry
        
		new_baby = 0;
		new_income = 0;
		infant_count = 0;
		children_count = 0;
		just_changed = 0;
        
		if(land_parcels[r][c].Household[nh].family_size > max_Family_Size)
			land_parcels[r][c].Household[nh].family_size = max_Family_Size;
        
		for(np=0; np<land_parcels[r][c].Household[nh].family_size; np++){
			start_immature = 0;
			end_immature = 0;
			newly_of_age = 0;
            
			/** Get individual's age - as rate parameters are age dependent **/
			if(land_parcels[r][c].Household[nh].People[np].age <= age_mature)
				start_immature = 1;
			land_parcels[r][c].Household[nh].People[np].age += 1;  // Update age as a year has passed
			if(land_parcels[r][c].Household[nh].People[np].age > age_mature)
				end_immature = 1;
			if(start_immature && end_immature)
				newly_of_age = 1;
            
			// Check for number of working_age_adults
			if((land_parcels[r][c].Household[nh].People[np].age > age_mature) && (!land_parcels[r][c].Household[nh].People[np].retired)) {
				working_age_adults += 1.0;
			}
            
			if(land_parcels[r][c].Household[nh].People[np].age > 100)
				land_parcels[r][c].Household[nh].People[np].age = 100; // Cap it at centenarians
			this_age = land_parcels[r][c].Household[nh].People[np].age;
			this_sex = land_parcels[r][c].Household[nh].People[np].sex;
			if(this_age < age_mature){
				land_parcels[r][c].num_children += 1.0;
				Sectors[child_id].tot_skilled += 1.0;
				children_count += 1;
			}
			if(this_age < 5) {
				land_parcels[r][c].num_infants += 1.0;
				infant_count += 1;
			}
			decade = floor(this_age/10);
			if(decade > max_decade-1)
				decade = max_decade-1;
			output_cum_age_distrib[decade][this_sex] += 1.0;
            
			if(land_parcels[r][c].Household[nh].People[np].job_type == rigcrew_id)
				tot_oilbeds += 1.0; // Update number of beds taken by the oil industry
            
			// Job info
			jr = land_parcels[r][c].Household[nh].People[np].job_r;
			jc = land_parcels[r][c].Household[nh].People[np].job_c;
			jtype = land_parcels[r][c].Household[nh].People[np].job_type;
            
			//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, np, land_parcels[r][c].Household[nh].People[np].income, land_parcels[r][c].Household[nh].People[np].job_type);
            
			Sectors[jtype].housed += 1.0;
			land_parcels[r][c].num_inhabitants += 1;
            
			/** Deaths **/
			probab_dead = Mortality_Rate[this_age][this_sex];
			check_value = kernel->urnd();
            
			if(check_value < probab_dead) {
				Sectors[jtype].housed -= 1.0;  // Counteract above
				land_parcels[r][c].num_inhabitants -= 1;
				type = GetPersonType(this_age);
				Output_rel_deaths[type] += 1.0;
				if(age < age_mature)
					land_parcels[r][c].num_children -= 1.0;
				if(jtype > unemployed_id)
					FreeJob(jr, jc, jtype);
                
				/* Update family - shuffle records forward and mark marriages as over */
				for(i=np+1; i<land_parcels[r][c].Household[nh].family_size; i++){
					land_parcels[r][c].Household[nh].People[i-1].age = land_parcels[r][c].Household[nh].People[i].age;
					land_parcels[r][c].Household[nh].People[i-1].sex = land_parcels[r][c].Household[nh].People[i].sex;
					land_parcels[r][c].Household[nh].People[i-1].job_type = land_parcels[r][c].Household[nh].People[i].job_type;
					land_parcels[r][c].Household[nh].People[i-1].job_creds = land_parcels[r][c].Household[nh].People[i].job_creds;
					land_parcels[r][c].Household[nh].People[i-1].job_r = land_parcels[r][c].Household[nh].People[i].job_r;
					land_parcels[r][c].Household[nh].People[i-1].job_c = land_parcels[r][c].Household[nh].People[i].job_c;
					land_parcels[r][c].Household[nh].People[i-1].income = land_parcels[r][c].Household[nh].People[i].income;
					land_parcels[r][c].Household[nh].People[i-1].pregnant = land_parcels[r][c].Household[nh].People[i].pregnant;
					land_parcels[r][c].Household[nh].People[i-1].time_next_birth = land_parcels[r][c].Household[nh].People[i].time_next_birth;
					land_parcels[r][c].Household[nh].People[i-1].retired = land_parcels[r][c].Household[nh].People[i].retired;
					land_parcels[r][c].Household[nh].People[i-1].income = land_parcels[r][c].Household[nh].People[i].income;
					if(land_parcels[r][c].Household[nh].People[i].partner == np){
						/* Mark marriage as over */
						land_parcels[r][c].Household[nh].People[i-1].partner = -1;
						land_parcels[r][c].Household[nh].People[i-1].married = 0;
						land_parcels[r][c].Household[nh].People[i-1].living_with_partner = 0;
					} else {
						land_parcels[r][c].Household[nh].People[i-1].partner = land_parcels[r][c].Household[nh].People[i].partner;
						land_parcels[r][c].Household[nh].People[i-1].living_with_partner = land_parcels[r][c].Household[nh].People[i].living_with_partner;
						land_parcels[r][c].Household[nh].People[i-1].married = land_parcels[r][c].Household[nh].People[i].married;
					}
				}
				land_parcels[r][c].Household[nh].family_size -= 1; // Reduce family size accordingly
				if(land_parcels[r][c].Household[nh].family_size < 0)
					land_parcels[r][c].Household[nh].family_size = 0;
                
				//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, i-1, land_parcels[r][c].Household[nh].People[i-1].income, land_parcels[r][c].Household[nh].People[i-1].job_type);
                
				continue;
			}
            
			/** Check for recent sacking - if has been sacked then this will update the unemployment roles **/
			if(land_parcels[r][c].Household[nh].People[np].job_type > schoolchild_id) { // Don't do it for children or those already unemployed
				jtype = CheckEmploymentStatus(jr, jc, jtype, r, c, nh, np);
				land_parcels[r][c].Household[nh].People[np].job_type = jtype;
				if(jtype == unemployed_id) {
					land_parcels[r][c].Household[nh].People[np].income = Sectors[jtype].wage_rate;
				}
                
				//if(!strcmp("carnarvon",name))
				//	printf("Time: %f %s (%d,%d) house: %d, people: %d job type: %d\n", subjective_time, name, r, c, nh, np, jtype);
			}
			if((jtype == unemployed_id) && (this_age >= age_mature))
				Sectors[unemployed_id].tot_skilled += 1.0;
            
			/** Divorce or household break-up **/
			if(share_id){
				// Share house turn over
				probab_leave = Share_Turnover_Rate[this_age];
			} else {
				// Divorce or family break-up
				probab_leave = Divorce_Rate[this_age];
			}
            
			if(probab_leave){
				check_value = kernel->urnd();
                
				//printf("Time: %f %s probab_div: %f, check_value: %f\n", subjective_time, name, probab_leave, check_value);
                
				if(check_value < probab_leave) {
					/* Put person leaving into movers list */
					Sectors[jtype].housed -= 1.0;  // Counteract above
					land_parcels[r][c].num_inhabitants -= 1;
					Movers[num_Movers].age = land_parcels[r][c].Household[nh].People[np].age;
					Movers[num_Movers].sex = land_parcels[r][c].Household[nh].People[np].sex;
					Movers[num_Movers].job_type = land_parcels[r][c].Household[nh].People[np].job_type;
					Movers[num_Movers].job_creds = land_parcels[r][c].Household[nh].People[np].job_creds;
					Movers[num_Movers].job_r = land_parcels[r][c].Household[nh].People[np].job_r;
					Movers[num_Movers].job_c = land_parcels[r][c].Household[nh].People[np].job_c;
					Movers[num_Movers].income = land_parcels[r][c].Household[nh].People[np].income;
					Movers[num_Movers].pregnant = land_parcels[r][c].Household[nh].People[np].pregnant;
					Movers[num_Movers].future_children = land_parcels[r][c].Household[nh].People[np].future_children;
					Movers[num_Movers].time_next_birth = land_parcels[r][c].Household[nh].People[np].time_next_birth;
					Movers[num_Movers].retired = land_parcels[r][c].Household[nh].People[np].retired;
					Movers[num_Movers].income = land_parcels[r][c].Household[nh].People[np].income;
					Movers[num_Movers].partner = -1;
					Movers[num_Movers].married = 0;
					Movers[num_Movers].living_with_partner = 0;
					Movers[num_Movers].moved_in = 0;
					Movers[num_Movers].family_size = 1;
					Movers[num_Movers].family_group = num_Moving_Family;
					Movers[num_Movers].new_to_this = 1;
					num_Movers++;
					num_Moving_Family++;
                    
					//if(!strcmp("carnarvon",name))
					//	printf("Time: %f divorced person leaving %s from r: %d, c: %d\n", subjective_time, name, r, c);
                    
					//printf("Time: %f %s has divorce so got movement num_Movers: %d, family_group: %d\n", subjective_time, name, num_Movers, Movers[num_Movers].family_group);
                    
					if(num_Movers >= max_Movers){
						//warning("People leaving %s as no emergency accommodation left", name);
						//printf("Family members leaving %s as relationship break up and no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
						num_lost += 1;
						num_Movers = max_Movers-1;
					}
                    
					/* Update family - shuffle records forward and mark marriages as over */
					for(i=np+1; i<land_parcels[r][c].Household[nh].family_size; i++){
						land_parcels[r][c].Household[nh].People[i-1].age = land_parcels[r][c].Household[nh].People[i].age;
						land_parcels[r][c].Household[nh].People[i-1].sex = land_parcels[r][c].Household[nh].People[i].sex;
						land_parcels[r][c].Household[nh].People[i-1].job_type = land_parcels[r][c].Household[nh].People[i].job_type;
						land_parcels[r][c].Household[nh].People[i-1].job_creds = land_parcels[r][c].Household[nh].People[i].job_creds;
						land_parcels[r][c].Household[nh].People[i-1].job_r = land_parcels[r][c].Household[nh].People[i].job_r;
						land_parcels[r][c].Household[nh].People[i-1].job_c = land_parcels[r][c].Household[nh].People[i].job_c;
						land_parcels[r][c].Household[nh].People[i-1].income = land_parcels[r][c].Household[nh].People[i].income;
						land_parcels[r][c].Household[nh].People[i-1].pregnant = land_parcels[r][c].Household[nh].People[i].pregnant;
						land_parcels[r][c].Household[nh].People[i-1].time_next_birth = land_parcels[r][c].Household[nh].People[i].time_next_birth;
						land_parcels[r][c].Household[nh].People[i-1].retired = land_parcels[r][c].Household[nh].People[i].retired;
						land_parcels[r][c].Household[nh].People[i-1].income = land_parcels[r][c].Household[nh].People[np].income;
						if(land_parcels[r][c].Household[nh].People[i].partner == np){
							/* Mark marriage as over */
							land_parcels[r][c].Household[nh].People[i-1].partner = -1;
							land_parcels[r][c].Household[nh].People[i-1].married = 0;
							land_parcels[r][c].Household[nh].People[i-1].living_with_partner = 0;
						} else {
							land_parcels[r][c].Household[nh].People[i-1].partner = land_parcels[r][c].Household[nh].People[i].partner;
							land_parcels[r][c].Household[nh].People[i-1].married = land_parcels[r][c].Household[nh].People[i].married;
							land_parcels[r][c].Household[nh].People[i-1].living_with_partner = land_parcels[r][c].Household[nh].People[i].living_with_partner;
						}
                        
						//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, i-1, land_parcels[r][c].Household[nh].People[i-1].income, land_parcels[r][c].Household[nh].People[i-1].job_type);
                        
					}
					land_parcels[r][c].Household[nh].family_size -= 1; // Reduce family size accordingly
					num_divorce += 1;
                    
					if(land_parcels[r][c].Household[nh].family_size < 0)
						land_parcels[r][c].Household[nh].family_size = 0;
                    
				}
			}
            
			/** New mature need to get a job **/
			if(this_age > age_mature){
				if(newly_of_age){
					Sectors[jtype].housed -= 1.0;  // Counteract above
					land_parcels[r][c].Household[nh].People[np].job_type = unemployed_id;
					land_parcels[r][c].Household[nh].People[np].job_r = -1;	// At some point we should set these meaningfully
					land_parcels[r][c].Household[nh].People[np].job_c = -1;
					jtype = land_parcels[r][c].Household[nh].People[np].job_type; // Add new type
					Sectors[jtype].housed += 1.0;
					land_parcels[r][c].Household[nh].People[np].income = Sectors[jtype].wage_rate;
                    
                    /** Find adult job class - before this children had parents income class **/
					parent_income = land_parcels[r][c].Household[nh].People[np].income;
					new_income = (int)(kernel->urnd() * num_income_sets);  // Fast test so have (say 10) entries and then random number pulls one from the list
					parent_incometype = GetOutIncome(parent_income);
					step1 = (1.0 + avg_growth_rate); // need to do this growth for every year since read-in so get compounding icome increases
					land_parcels[r][c].Household[nh].People[np].skilled_income = NewIncomeType[parent_incometype][new_income] * pow(step1,num_year);
                    
					// Get credentials
					this_income = land_parcels[r][c].Household[nh].People[np].skilled_income;
					GetSkills( &this_income, &this_creds );
					land_parcels[r][c].Household[nh].People[np].job_creds = this_creds;
                    
					//	printf("Time: %f %s demography has given creds: %d to new adult as has income %f\n", subjective_time, name, this_creds, this_income, land_parcels[r][c].Household[nh].People[np].skilled_income);
                    
					// Add new body to the unemployment role
					if(land_parcels[r][c].Household[nh].People[np].job_creds > schoolchild_id)
						UpdateUnemploymentRole(0, r, c, land_parcels[r][c].Household[nh].People[np].job_creds, nh, np);
                    
                    /** Check for when start reproduction **/
					step1 = (kernel->urnd() * time_between_children * Times::YEAR);
					land_parcels[r][c].Household[nh].People[np].time_next_birth = subjective_time + step1;
                    
					//if(!strcmp("carnarvon",name))
					//	printf("%s (%d,%d) house %d person %d has first birth at year %f - future_child: %d\n", name, r, c, nh, np, step1 / Times::YEAR, land_parcels[r][c].Household[nh].People[np].future_children);
                    
				}
                
                /** Check for reskilling of long term unemployed **/
				if(land_parcels[r][c].Household[nh].People[np].job_type == unemployed_id){
					this_income = land_parcels[r][c].Household[nh].People[np].skilled_income;
					GetSkills( &this_income, &this_creds );
					land_parcels[r][c].Household[nh].People[np].job_creds = this_creds;
                    
					//	printf("Time: %f %s demography has given new creds: %d to previously unemployed as has income %f\n", subjective_time, name, this_creds, this_income, land_parcels[r][c].Household[nh].People[np].skilled_income);
                    
					if(land_parcels[r][c].Household[nh].People[np].job_creds > schoolchild_id)
						UpdateUnemploymentRole(1, r, c, land_parcels[r][c].Household[nh].People[np].job_creds, nh, np);
                    
					// Only include if actually got a job
					//Sectors[this_creds].tot_skilled += 1.0; // So don't have people outside racing locals for jobs
					Sectors[unemployed_id].wages += Sectors[unemployed_id].wage_rate;;
				}
                
                /** Check for retirement **/
				if(this_age > age_retirement){
					land_parcels[r][c].Household[nh].People[np].retired = 1;
					if(jtype > unemployed_id)
						FreeJob(jr, jc, jtype);
					else
						ShortenUnemploymentRole(r, c, nh, np, jtype);
					Sectors[jtype].housed -= 1.0;  // Counteract above
					land_parcels[r][c].Household[nh].People[np].job_type = retired_id;
					jtype = land_parcels[r][c].Household[nh].People[np].job_type;
					Sectors[jtype].housed += 1.0;
					land_parcels[r][c].Household[nh].People[np].income = Sectors[jtype].wage_rate;
                    
					Sectors[retired_id].tot_skilled += 1.0;
					Sectors[retired_id].wages += Sectors[retired_id].wage_rate;;
				}
                
				//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, np, land_parcels[r][c].Household[nh].People[np].income, land_parcels[r][c].Household[nh].People[np].job_type);
                
                /** Grown children leaving **/
				will_leave = 0;
				wedding = 0;
				leave_syst = 0;
				if(!land_parcels[r][c].Household[nh].People[np].living_with_partner){
					probab_married = Marriage_Rate[this_age];
					check_value = kernel->urnd();
					if(check_value < probab_married){  // Got married
						will_leave = 1;
						wedding = 1;
						probab_exit = Marrying_Exit_Rate[this_age];
						check_value = kernel->urnd();
						if(check_value < probab_exit){ // Marry out of the system
							leave_syst = 1;
						}
					} else {						 // Adult child leaving home or boarder moving out
						probab_leave = Grown_Leave_Rate[this_age];
						check_value = kernel->urnd();
						if(check_value < probab_leave){
							will_leave = 1;
							probab_exit = Uni_Exit_Rate[this_age];
							if(check_value < probab_exit){ // Leave system altogether - for education
								leave_syst = 1;
							}
						}
					}
				}
                
				if( will_leave ){
					Sectors[jtype].housed -= 1.0;  // Counteract above as moved out
					land_parcels[r][c].num_inhabitants -= 1;
                    
					//if(!strcmp("carnarvon",name))
					//	printf("Time: %f grown person leaving %s from r: %d, c: %d\n", subjective_time, name, r, c);
                    
					if(!leave_syst){
						/* If stay in the system - put person leaving into movers list */
						Movers[num_Movers].age = land_parcels[r][c].Household[nh].People[np].age;
						Movers[num_Movers].sex = land_parcels[r][c].Household[nh].People[np].sex;
						Movers[num_Movers].job_type = land_parcels[r][c].Household[nh].People[np].job_type;
						Movers[num_Movers].job_creds = land_parcels[r][c].Household[nh].People[np].job_creds;
						Movers[num_Movers].job_r = land_parcels[r][c].Household[nh].People[np].job_r;
						Movers[num_Movers].job_c = land_parcels[r][c].Household[nh].People[np].job_c;
						Movers[num_Movers].income = land_parcels[r][c].Household[nh].People[np].income;
						Movers[num_Movers].pregnant = land_parcels[r][c].Household[nh].People[np].pregnant;
						Movers[num_Movers].future_children = land_parcels[r][c].Household[nh].People[np].future_children;
						Movers[num_Movers].time_next_birth = land_parcels[r][c].Household[nh].People[np].time_next_birth;
						Movers[num_Movers].retired = land_parcels[r][c].Household[nh].People[np].retired;
						Movers[num_Movers].partner = -1;
						Movers[num_Movers].married = 0;
						Movers[num_Movers].living_with_partner = 0;
						Movers[num_Movers].moved_in = 0;
						Movers[num_Movers].family_group = num_Moving_Family;
						Movers[num_Movers].family_size = 1;
						Movers[num_Movers].new_to_this = 1;
						num_Movers++;
						num_Moving_Family++;
                        
						//printf("Time: %f %s has remote marriage so got movement num_Movers: %d, family_group: %d\n", subjective_time, name, num_Movers, Movers[num_Movers].family_group);
                        
						if(num_Movers >= max_Movers){
							//warning("People leaving %s as no emergency accomodation left", name);
							//printf("Family members leaving %s as leaving for family reasons and no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
							num_lost += 1;
							num_Movers = max_Movers-1;
						}
						num_fledge += 1;
					} else {
						num_lost += 1;
                        
						// Also reflect leaver in the employment and unemployment roles
						if(jtype > unemployed_id)
							FreeJob(jr, jc, jtype);
						else
							ShortenUnemploymentRole(r, c, nh, np, jtype);
                        
					}
                    
					/* Update family - shuffle records forward and mark marriages as over */
					for(i=np+1; i<land_parcels[r][c].Household[nh].family_size; i++){
						land_parcels[r][c].Household[nh].People[i-1].age = land_parcels[r][c].Household[nh].People[i].age;
						land_parcels[r][c].Household[nh].People[i-1].sex = land_parcels[r][c].Household[nh].People[i].sex;
						land_parcels[r][c].Household[nh].People[i-1].job_type = land_parcels[r][c].Household[nh].People[i].job_type;
						land_parcels[r][c].Household[nh].People[i-1].job_creds = land_parcels[r][c].Household[nh].People[i].job_creds;
						land_parcels[r][c].Household[nh].People[i-1].job_r = land_parcels[r][c].Household[nh].People[i].job_r;
						land_parcels[r][c].Household[nh].People[i-1].job_c = land_parcels[r][c].Household[nh].People[i].job_c;
						land_parcels[r][c].Household[nh].People[i-1].income = land_parcels[r][c].Household[nh].People[i].income;
						land_parcels[r][c].Household[nh].People[i-1].pregnant = land_parcels[r][c].Household[nh].People[i].pregnant;
						land_parcels[r][c].Household[nh].People[i-1].retired = land_parcels[r][c].Household[nh].People[i].retired;
						if(land_parcels[r][c].Household[nh].People[i].partner == np){
							/* Mark marriage as over */
							land_parcels[r][c].Household[nh].People[i-1].partner = -1;
							land_parcels[r][c].Household[nh].People[i-1].married = 0;
							land_parcels[r][c].Household[nh].People[i-1].living_with_partner = 0;
						} else {
							land_parcels[r][c].Household[nh].People[i-1].partner = land_parcels[r][c].Household[nh].People[i].partner;
							land_parcels[r][c].Household[nh].People[i-1].married = land_parcels[r][c].Household[nh].People[i].married;
							land_parcels[r][c].Household[nh].People[i-1].living_with_partner = land_parcels[r][c].Household[nh].People[i].living_with_partner;
						}
                        
						//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, i-1, land_parcels[r][c].Household[nh].People[i-1].income, land_parcels[r][c].Household[nh].People[i-1].job_type);
                        
					}
					land_parcels[r][c].Household[nh].family_size -= 1; // Reduce family size accordingly
					if(land_parcels[r][c].Household[nh].family_size < 0)
						land_parcels[r][c].Household[nh].family_size = 0;
				}
			} else if(this_age > age_school){
				/* Going to school */
				land_parcels[r][c].Household[nh].People[np].job_type = schoolchild_id;
				land_parcels[r][c].Household[nh].People[np].income = Sectors[schoolchild_id].wage_rate;
				Sectors[schoolchild_id].tot_skilled += 1.0;
			}
            
			/** Births **/
			if(max_Family_Size > (land_parcels[r][c].Household[nh].family_size + land_parcels[r][c].Household[nh].People[np].pregnant))
				check_size = 1;
			else {
				check_size = 0; //Cap max family size
				land_parcels[r][c].Household[nh].People[np].pregnant = 0;
                
				if(land_parcels[r][c].Household[nh].People[np].future_children > 0){
					step1 = (double)ceil(age_max_reprod - land_parcels[r][c].Household[nh].People[np].age - land_parcels[r][c].Household[nh].People[np].future_children);
					time_step = Min(time_between_children,step1);
					step1 = kernel->urnd() * time_step;
					land_parcels[r][c].Household[nh].People[np].time_next_birth = subjective_time + step1 * Times::YEAR;
                    
					//if(!strcmp("carnarvon",name))
					//	printf("%s (%d,%d) house %d person %d has first birth at year %f - future_child: %d\n", name, r, c, nh, np, step1 / Times::YEAR, land_parcels[r][c].Household[nh].People[np].future_children);
                    
				} else {
					land_parcels[r][c].Household[nh].People[np].time_next_birth = DBL_MAX;
				}
                
			}
            
			//if(!strcmp("carnarvon", name) && (land_parcels[r][c].Household[nh].People[np].time_next_birth < DBL_MAX))
			//	printf("Time: %f %s (%d,%d) household: %d people: %d time: %f (vs %f), future_child: %d\n", subjective_time, name, r, c, nh, np, land_parcels[r][c].Household[nh].People[np].time_next_birth, subjective_time, land_parcels[r][c].Household[nh].People[np].future_children);
            
			if(land_parcels[r][c].Household[nh].People[np].pregnant && check_size){ // Don't do female check here as could be homosexual adoption not actual birth
				new_baby = land_parcels[r][c].Household[nh].People[np].pregnant;
				if(new_baby < 0)
					new_baby = 0;
				Output_Tot_Births += new_baby;
                
				//if(!strcmp("carnarvon",name))
				//	printf("Time: %f %d born in %s from r: %d, c: %d\n", subjective_time, new_baby, name, r, c);
                
				for(i=0; i<new_baby; i++){
					land_parcels[r][c].num_children += 1.0;
					fsze = land_parcels[r][c].Household[nh].family_size;
					land_parcels[r][c].Household[nh].People[fsze].age = 0;
					land_parcels[r][c].Household[nh].People[fsze].time_next_birth = DBL_MAX;
					check_value = kernel->urnd();
					if(check_value < 0.5){
						land_parcels[r][c].Household[nh].People[fsze].sex = female_id;
						land_parcels[r][c].Household[nh].People[fsze].future_children = (int)(range_children * lognorm_distrib(mu_children, sigma_children));
						if(land_parcels[r][c].Household[nh].People[fsze].future_children > (max_Family_Size - 2))
							land_parcels[r][c].Household[nh].People[fsze].future_children = max_Family_Size - 2;
					} else {
						land_parcels[r][c].Household[nh].People[fsze].sex = male_id;
						land_parcels[r][c].Household[nh].People[fsze].future_children = 0;
					}
					land_parcels[r][c].Household[nh].People[fsze].job_type = child_id;
					land_parcels[r][c].Household[nh].People[fsze].job_creds = unemployed_id;
					land_parcels[r][c].Household[nh].People[np].income = Sectors[child_id].wage_rate;
					land_parcels[r][c].Household[nh].People[fsze].job_r = r;
					land_parcels[r][c].Household[nh].People[fsze].job_c = c;
					land_parcels[r][c].Household[nh].People[fsze].pregnant = 0;
					land_parcels[r][c].Household[nh].People[fsze].retired = 0;
					land_parcels[r][c].Household[nh].People[fsze].partner = -1;
					land_parcels[r][c].Household[nh].People[fsze].married = 0;
					land_parcels[r][c].Household[nh].People[fsze].living_with_partner = 0;
					land_parcels[r][c].Household[nh].family_size += 1; // Increase family size accordingly
					land_parcels[r][c].Household[nh].children += 1;
					land_parcels[r][c].Household[nh].infants += 1;
					infant_count += 1;	// For overall double check of children present in family
					children_count += 1;	// For overall double check of children present in family
					Sectors[child_id].housed += 1.0;  // House new baby
					land_parcels[r][c].num_inhabitants += 1;
                    
					if(land_parcels[r][c].Household[nh].family_size > max_Family_Size)
						land_parcels[r][c].Household[nh].family_size = max_Family_Size;
                    
				}
				land_parcels[r][c].Household[nh].People[np].pregnant = 0;
				if(land_parcels[r][c].Household[nh].People[np].future_children > 0) {
					check_value = kernel->urnd() * time_between_children * Times::YEAR;
					land_parcels[r][c].Household[nh].People[np].time_next_birth = subjective_time + check_value;
                    
					//if(!strcmp("carnarvon",name))
					//	printf("%s (%d,%d) house %d person %d has first birth at year %f - future_child: %d\n", name, r, c, nh, np, check_value / Times::YEAR, land_parcels[r][c].Household[nh].People[np].future_children);
                    
				} else
					land_parcels[r][c].Household[nh].People[np].time_next_birth = DBL_MAX;
				// Check to see if stay home
				if(land_parcels[r][c].Household[nh].People[np].job_type != homeduties_id){
					check_value = kernel->urnd();
					if(check_value < probab_stay_home_mum){
						// Leave old job
						if(land_parcels[r][c].Household[nh].People[np].job_type > unemployed_id)
							FreeJob(land_parcels[r][c].Household[nh].People[np].job_r, land_parcels[r][c].Household[nh].People[np].job_c, land_parcels[r][c].Household[nh].People[np].job_type);
                        
						// Opt out of workforce to care for children
						land_parcels[r][c].Household[nh].People[np].job_type = homeduties_id;
						land_parcels[r][c].Household[nh].People[np].income = Sectors[homeduties_id].wage_rate;
						land_parcels[r][c].Household[nh].People[np].job_r = r;
						land_parcels[r][c].Household[nh].People[np].job_c = c;
						just_changed = 1;
                        
						Sectors[homeduties_id].tot_skilled += 1.0;
						Sectors[homeduties_id].employ_current_level += 1.0;
						Sectors[homeduties_id].wages += Sectors[homeduties_id].wage_rate;;
                        
						//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, np, land_parcels[r][c].Household[nh].People[np].income, land_parcels[r][c].Household[nh].People[np].job_type);
                        
					}
				} else {
					// Already a stay at home parent
					Sectors[homeduties_id].tot_skilled += 1.0;
					Sectors[homeduties_id].employ_current_level += 1.0;
					Sectors[homeduties_id].wages += Sectors[homeduties_id].wage_rate;;
				}
                
				if(land_parcels[r][c].Household[nh].house_type == couple_id) // First baby makes a family
					land_parcels[r][c].Household[nh].house_type = family_id;
			} else {
                /** New pregnancies **/
				if((land_parcels[r][c].Household[nh].People[np].future_children > 0) && (subjective_time >= land_parcels[r][c].Household[nh].People[np].time_next_birth)){
					num_conception = GetPregnant(land_parcels[r][c].Household[nh].People[np].future_children);
					land_parcels[r][c].Household[nh].People[np].pregnant = num_conception;
					land_parcels[r][c].Household[nh].People[np].future_children -= num_conception;
					if(land_parcels[r][c].Household[nh].People[np].future_children < 0)
						land_parcels[r][c].Household[nh].People[np].future_children = 0;
				}
			}
		}
        
		// Double check family size and make-up
		if(land_parcels[r][c].Household[nh].infants != infant_count)
			land_parcels[r][c].Household[nh].infants = infant_count;
		if(land_parcels[r][c].Household[nh].children != children_count)
			land_parcels[r][c].Household[nh].children = children_count;
        
		// Check to see for parents returning to work
		for(np=0; np<land_parcels[r][c].Household[nh].family_size; np++){
			if(!just_changed && (land_parcels[r][c].Household[nh].People[np].job_type == homeduties_id)){
				check_value = kernel->urnd();
				step1 = probab_stay_home_mum;
				if(land_parcels[r][c].Household[nh].infants < 1)
					step1 = probab_stay_home_schoolchildren;
				else if(land_parcels[r][c].Household[nh].children < 1)
					step1 = probab_stay_home_always;
				if(check_value > step1) {
					land_parcels[r][c].Household[nh].People[np].job_type = unemployed_id;
					land_parcels[r][c].Household[nh].People[np].income = Sectors[unemployed_id].wage_rate;
                    
					Sectors[homeduties_id].tot_skilled -= 1.0;
					Sectors[homeduties_id].employ_current_level -= 1.0;
                    
					if(Sectors[homeduties_id].tot_skilled < 0.0)
						Sectors[homeduties_id].tot_skilled = 0.0;
					if(Sectors[homeduties_id].employ_current_level < 0.0)
						Sectors[homeduties_id].employ_current_level = 0.0;
                    
				}
                
				//printf("Time: %f %s r: %d, c: %d household: %d, person: %d, income: %f type: %d\n", subjective_time, name, r, c, nh, np, land_parcels[r][c].Household[nh].People[np].income, land_parcels[r][c].Household[nh].People[np].job_type);
                
			}
		}
        
        
		/** Check for need for the family to move as too large for current house **/
		our_house = land_parcels[r][c].Household[nh].building_num;
		hytpe = land_parcels[r][c].Household[nh].dwelling_type;
		current_ltype = GetLandUse(htype, r, c);
		new_sze = land_parcels[r][c].Household[nh].family_size;
		if(new_sze > max_Family_Size)
			new_sze = max_Family_Size;
        
		family_moving = -1;
		assert(our_house < land_parcels[r][c].num_buildings);
		assert(our_house >= 0);
        
		resident_num = (double)(land_parcels[r][c].Household[nh].family_size);
		if(resident_num > (land_parcels[r][c].Buildings[our_house].size * beds_per_parcel)){
			inc_needed = (double)(land_parcels[r][c].Household[nh].family_size - land_parcels[r][c].Buildings[our_house].size);
			new_landuse_class = house_class[new_sze][current_ltype];
			if(new_landuse_class < 0)
				new_landuse_class = current_ltype;
			new_build_class = build_class[new_sze][htype];
			zone_factor = land_parcels[r][c].zoning[new_landuse_class].current_amt * land_parcels[r][c].zoning[new_landuse_class].desired_amt; // Current and future zoning of the location
			probab_renovate = (land_parcels[r][c].Household[nh].income / (inc_needed * Renovation_Cost[htype][new_build_class])) * zone_factor;  // Base this on income, house type and zoning
			check_value = kernel->urnd();
			if(check_value < probab_renovate){
				// Renovating - to add the extra space
				land_parcels[r][c].Buildings[our_house].size = land_parcels[r][c].Household[nh].family_size;
				land_parcels[r][c].Household[nh].dwelling_type = new_build_class;
				land_parcels[r][c].land_use[new_landuse_class] += 1;
				family_moving = 0;
				// if add debt at some point then reduce the savings and increase debt here
			} else {
				family_moving = 1;
			}
		}
        
		/** Check for moving for other reasons - based on mobility rates (from census data)
		 *  for families of different sizes (and life stages) and house type (which will
		 *  in part cover renters, owners etc)
		 **/
		if((family_moving < 0) && (new_sze > -1)) {
			probab_leave = House_Switch_Rate[new_sze][htype];
			check_value = kernel->urnd();
			if(check_value < probab_leave){
				family_moving = 1;
			} else {
				family_moving = 0;
			}
		}
        
		/** Need a new place to live **/
		if(family_moving){
			for(np=0; np<land_parcels[r][c].Household[nh].family_size; np++){
				Movers[num_Movers].age = land_parcels[r][c].Household[nh].People[np].age;
				Movers[num_Movers].sex = land_parcels[r][c].Household[nh].People[np].sex;
				Movers[num_Movers].job_type = land_parcels[r][c].Household[nh].People[np].job_type;
				Movers[num_Movers].job_creds = land_parcels[r][c].Household[nh].People[np].job_creds;
				Movers[num_Movers].job_r = land_parcels[r][c].Household[nh].People[np].job_r;
				Movers[num_Movers].job_c = land_parcels[r][c].Household[nh].People[np].job_c;
				Movers[num_Movers].income = land_parcels[r][c].Household[nh].People[np].income;
				Movers[num_Movers].pregnant = land_parcels[r][c].Household[nh].People[np].pregnant;
				Movers[num_Movers].future_children = land_parcels[r][c].Household[nh].People[np].future_children;
				Movers[num_Movers].time_next_birth = land_parcels[r][c].Household[nh].People[np].time_next_birth;
				Movers[num_Movers].retired = land_parcels[r][c].Household[nh].People[np].retired;
				Movers[num_Movers].partner = land_parcels[r][c].Household[nh].People[np].partner;
				Movers[num_Movers].married = land_parcels[r][c].Household[nh].People[np].married;
				Movers[num_Movers].living_with_partner = land_parcels[r][c].Household[nh].People[np].living_with_partner;
				Movers[num_Movers].moved_in = 0;
				Movers[num_Movers].family_group = num_Moving_Family;
				Movers[num_Movers].family_size = land_parcels[r][c].Household[nh].family_size;
				Movers[num_Movers].new_to_this = 1;
				num_Movers++;
                
				//printf("Time: %f %s moving family so got movement num_Movers: %d, family_group: %d, htype: %d (probab_leave: %f, check_value: %f)\n", subjective_time, name, num_Movers, Movers[num_Movers].family_group, htype, probab_leave, check_value);
                
				if(num_Movers >= max_Movers){
					//warning("Family members leaving %s as no emergency accommodation left", name);
					//printf("Family members leaving %s as family moving and no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
					num_lost += 1;
					num_Movers = max_Movers-1;
				}
                
				land_parcels[r][c].num_inhabitants -= 1;
			}
			num_Moving_Family++;
            
			// Vacate building
			land_parcels[r][c].Household[nh].is_vacant = 1;
			land_parcels[r][c].Buildings[our_house].is_vacant = 1;
			num_sparebeds += land_parcels[r][c].Buildings[our_house].num_poss_inhab;
            
			//if(!strcmp("coralbay",name))
			//	printf("%s has %d movers so num spare_beds: %d\n", name, land_parcels[r][c].Buildings[our_house].num_poss_inhab, num_sparebeds);
            
		}
        
		// Update household income and the income profiles
		if(land_parcels[r][c].Household[nh].is_vacant < 1){
			land_parcels[r][c].Household[nh].income = 0.0;
			for(np=0; np<land_parcels[r][c].Household[nh].family_size; np++){
				// Only count those of employable age
				if((land_parcels[r][c].Household[nh].People[np].job_type != schoolchild_id) && (land_parcels[r][c].Household[nh].People[np].job_type != child_id)) {
					land_parcels[r][c].Household[nh].income += land_parcels[r][c].Household[nh].People[np].income;
					for(ni = 0; ni<num_Incomes; ni++){
						if(land_parcels[r][c].Household[nh].People[np].income < IncomeThreshold[ni]) {
							income_counter[ni] += 1.0;
							tot_local_pop += 1.0;
							break;
						}
					}
				}
			}
		}
        
		ncount++;
		nh++;
	}
    
	// If any one living in this grid cell finalise the income profile update
	if(tot_local_pop){
		land_parcels[r][c].income_profile_real = 0.0;
		for(ni = 0; ni<num_Incomes; ni++){
			land_parcels[r][c].income_profile[ni] = income_counter[ni] / tot_local_pop;
			land_parcels[r][c].income_profile_real += land_parcels[r][c].income_profile[ni];
		}
		if(land_parcels[r][c].income_profile_real){
			double new_tot = 0.0;
			// There is always a minimum attractiveness - as desperate people live anywhere they can really
			for(ni = 0; ni<num_Incomes; ni++){
				if(!land_parcels[r][c].income_profile[ni])
					land_parcels[r][c].income_profile[ni] = 0.1;
				new_tot += land_parcels[r][c].income_profile[ni];
			}
			// Renormalise
			for(ni = 0; ni<num_Incomes; ni++){
				land_parcels[r][c].income_profile[ni] /= new_tot;
			}
		}
	}
    
	if(land_parcels[r][c].num_inhabitants < 0)
		land_parcels[r][c].num_inhabitants = 0;
    
	//if(!strcmp("carnarvon",name))
	//	printf("%s (%d,%d) at the end of update_demog had sectors-child: %f and Output_rel for child: %d\n", name, r, c, Sectors[child_id].tot_skilled, Output_rel_family_type[Ochild_id]);
    
    
	return;
}

/** Find out whether pregnant or not **/
int Urban::GetPregnant(int fc)
{
	double temp_embryo = range_conception * kernel->urnd();
	int num_conception = (int)(temp_embryo);
    
	if(num_conception > 0) {
		if(temp_embryo < (prop_single_birth * range_conception))
			num_conception = 1; // Reset to single birth - if test fails then just keep num_conception
	}
	if(num_conception < 0)
		num_conception = 0;
    
	if(num_conception > fc)
		num_conception = fc;
    
	return num_conception;
    
}

/** Place families and singletons who are moving to a new home **/
void Urban::Families_MoveIn()
{
	int num_bed = 0;
	int bn = 0;
	int np = 0;
	int nm = 0;
	int irate = 0;
	int itype = 0;
	int keep_looking = 0;
	int sze = 0;
	int fsze = 0;
	int fgrp = 0;
	int npf = 0;
	int i = 0;
	int k = 0;
	int jj = 0;
	int ni = 0;
	int new_j = 0;
	int wedding = 0;
	int new_r = 0, new_c = 0;
	int check_sex = 0;
	int ncount = 0;
	int orig_numinhab = 0;
	int shared_home = 0;
	int r = 0, c = 0;
	double maxage = 0.0;
	double check_value = 0.0;
	double rndnm = 0.0;
    
	int num_cells = rows * cols;
    
	// Check exactly how many looking for homes - including new migrants
	if(global_shortfall){
		Define_Migrants();
	}
	FindPartners_And_GiveBirth();
    
	double num_people = (double)(num_Movers + 1); // Do it here as num_Movers updated when Define_Migrants()
	int iterations = 0;
	int start_size = num_people * 2;
    
	//printf("Time: %e, %s moving people in\n", subjective_time, name);
    
	while((num_Movers > 0) && (iterations < start_size) && (num_people > 0)){
        
		rndnm = kernel->urnd();
		nm = (int)(floor(rndnm * num_people));
        
		// Place Movers in attractive available locations
		// In Urbansim use multinomial logit to see probability take the job from a
		// set of randomly selected locations.
		// Alternatively place in most attractive location (judged across all criteria),
		// but have minimum acceptable threshold below which would rather keep searching
        
		// Check to see if part of a family unit
		keep_looking = 1;
		shared_home = 0;
		fgrp = Movers[nm].family_group;
        
		// Find income band
		itype = med_id;
		if(Movers[nm].income < IncomeThreshold[med_id])
			itype = low_id;
		else if(Movers[nm].income > IncomeThreshold[high_id])
			itype = high_id;
        
		//printf("Time: %f, Mover: %d looking for house who has family grp: %d, (size: %d) income: %d, iterations: %d\n", subjective_time, nm, fgrp, Movers[nm].family_size, itype, iterations);
        
		// If single assume only want areas without kids so skip this step for them
		if(fgrp > 0){
			// First try family homes in neighbourhoods with children
			for(k=0; k<num_cells; k++){
				check_value = RankFamilyHomes[itype].potential[k];
                
				/*
                 if(subjective_time > 2448620.0)
                 printf("Time: %f %s Mover: %d of group: %d, checking vs cell %d (r: %d, c: %d) with family potential: %e and min_potential: %e - iterations: %d, vs start_size: %d\n", subjective_time, name, nm, fgrp, k, RankFamilyHomes[itype].rankid_r[k], RankFamilyHomes[itype].rankid_c[k], check_value, min_house_potential, iterations, start_size);
                 */
                
				if(check_value < min_house_potential){
					break; // Because if this one is not up to snuff none will be as sorted decreasingly
				}
				r = RankFamilyHomes[itype].rankid_r[k];
				c = RankFamilyHomes[itype].rankid_c[k];
				// TODO: Add check so see if job actually available there as well as housing (for now just live with commutes)
				for(jj=0; jj<land_parcels[r][c].num_houses; jj++){
					irate = land_parcels[r][c].Household[jj].income;
					bn = land_parcels[r][c].Household[jj].building_num;
					sze = land_parcels[r][c].Buildings[bn].num_poss_inhab;
					if(land_parcels[r][c].Household[jj].family_size < max_Family_Size) {
						if(land_parcels[r][c].Household[jj].is_vacant){
							// Place is vacant
							if(sze >= Movers[nm].family_size){
								if(irate > (itype - 2)){ // Willing to go one step down and do it up, but don't go too far
									// Move in
									keep_looking = 0;
									new_r = r;
									new_c = c;
									new_j = jj;
								}
							}
						} else if(land_parcels[r][c].spare_beds) {
							// If extra beds possible
							// Old code was:
							// sze = land_parcels[r][c].Buildings[bn].size;
							// num_bed = (sze * ((km2_per_parcel * 1000000) / num_units_per_parcel) / area_per_bed;
							// if(num_bed > land_parcels[r][c].Household[jj].family_size){
							// diff_beds = num_bed - land_parcels[r][c].Household[jj].family_size;
							// if(diff_beds >=  Movers[nm].family_size){
							// then keep_looking... etc
                            
							num_bed = sze - land_parcels[r][c].Household[jj].family_size;
							if(num_bed > Movers[nm].family_size){
								if(irate > (itype - 2)){ // Willing to go one step down and do it up, but don't go too far
									// Move in
									keep_looking = 0;
									new_r = r;
									new_c = c;
									new_j = jj;
									shared_home = 1;
								}
							}
						}
					}
				}
                
				if(!keep_looking)
					break;
			}
		}
		if(keep_looking){
			// Try for neighbourhoods without kids
			for(k=0; k<num_cells; k++){
				check_value = RankHomes[itype].potential[k];
                
				//	printf("Time: %f, %s Mover nm: %d, still checking vs cell %d (r: %d, c: %d) with potential: %e and min_potential: %e, iterations: %d\n", subjective_time, name, nm, k, RankFamilyHomes[itype].rankid_r[k], RankFamilyHomes[itype].rankid_c[k], check_value, min_house_potential, iterations);
                
				if(check_value < min_house_potential){
					break; // Because if this one is not up to snuff none will be as sorted decreasingly
				}
				r = RankHomes[itype].rankid_r[k];
				c = RankHomes[itype].rankid_c[k];
				// TODO: Add check so see if job actually available there as well as housing (for now just live with commutes)
                
				//printf("Time: %f %s mover: %d, looking at r: %d, c: %d, houses: %d\n", subjective_time, name, nm, r, c, land_parcels[r][c].num_houses);
                
				for(jj=0; jj<land_parcels[r][c].num_houses; jj++){
					irate = land_parcels[r][c].Household[jj].income;
					bn = land_parcels[r][c].Household[jj].building_num;
					sze = land_parcels[r][c].Buildings[bn].num_poss_inhab;
                    
					//printf("Time %f %s mover: %d found house at r: %d, c: %d - house %d that isvacant: %d, spare_beds: %f (num_spare: %d, check_spare: %d), irate: %d, itype: %d, sze: %d, family_size: %d, keep_looking: %d\n", subjective_time, name, nm, r, c, jj, land_parcels[r][c].Household[jj].is_vacant, land_parcels[r][c].spare_beds, num_sparebeds, check_spare, irate, itype, sze, Movers[nm].family_size, keep_looking);
                    
					if(land_parcels[r][c].Household[jj].family_size < max_Family_Size) {
						if(land_parcels[r][c].Household[jj].is_vacant){
							// Place is vacant
							if(sze >= Movers[nm].family_size){
								if(irate > (itype - 2)){ // Willing to go one step down and do it up, but don't go too far
									// Move in
									keep_looking = 0;
									new_r = r;
									new_c = c;
									new_j = jj;
									break;
								}
							}
						} else if(land_parcels[r][c].spare_beds) {
							// If extra beds possible
							// Old code was:
							// num_bed = sze / area_per_bed;
							// if(num_bed > land_parcels[r][c].Household[jj].family_size){
							// diff_beds = num_bed - land_parcels[r][c].Household[jj].family_size;
							// if(diff_beds >=  Movers[nm].family_size){
							// then keep_looking... etc
                            
							num_bed = sze - land_parcels[r][c].Household[jj].family_size;
							if(num_bed > Movers[nm].family_size){
								if(irate > (itype - 2)){ // Willing to go one step down and do it up, but don't go too far
									// Move in
									keep_looking = 0;
									new_r = r;
									new_c = c;
									new_j = jj;
									shared_home = 1;
								}
							}
						}
					}
				}
				if(!keep_looking)
					break;
			}
		}
		// If find somewhere update things and move on
		if(!keep_looking){
            
			//if(subjective_time > 2448620.0)
			//	printf("Time: %f, %s Settling Mover: %d at r: %d, c: %d with family_size: %d\n", subjective_time, name, nm, new_r, new_c, Movers[nm].family_size);
            
			if(Movers[nm].family_size > max_Family_Size)
				Movers[nm].family_size = max_Family_Size;
            
			num_settled += Movers[nm].family_size;
			fsze = Movers[nm].family_size;
			orig_numinhab = land_parcels[new_r][new_c].num_inhabitants;
			land_parcels[new_r][new_c].num_inhabitants += fsze; // Update inhabitants count
			land_parcels[new_r][new_c].Household[new_j].family_size += Movers[nm].family_size;
            
			if(Movers[nm].family_size > 1){
				// Move a family in
				tot_families_settled++;
				npf = 0;
				maxage = 0.0;
				ncount = 0;
				if(Movers[nm].family_size > 2)
					land_parcels[new_r][new_c].Household[new_j].house_type = family_id;
				else
					land_parcels[new_r][new_c].Household[new_j].house_type = couple_id;
				for(np=0; np<num_Movers; np++){
					if(Movers[np].family_group == fgrp){
						land_parcels[new_r][new_c].Household[new_j].People[npf].age = Movers[np].age;
						if(Movers[np].age > maxage)
							maxage = Movers[np].age;
						land_parcels[new_r][new_c].Household[new_j].People[npf].time_next_birth = Movers[np].time_next_birth;
						land_parcels[new_r][new_c].Household[new_j].People[npf].sex = Movers[np].sex;
						land_parcels[new_r][new_c].Household[new_j].People[npf].future_children  = Movers[np].future_children;
						land_parcels[new_r][new_c].Household[new_j].People[npf].job_type = Movers[np].job_type;
						land_parcels[new_r][new_c].Household[new_j].People[npf].job_creds = Movers[np].job_creds;
						land_parcels[new_r][new_c].Household[new_j].People[npf].job_r = Movers[np].job_r;
						land_parcels[new_r][new_c].Household[new_j].People[npf].job_c = Movers[np].job_c;
						land_parcels[new_r][new_c].Household[new_j].People[npf].income = Movers[np].income;
						land_parcels[new_r][new_c].Household[new_j].People[npf].pregnant = Movers[np].pregnant;
						land_parcels[new_r][new_c].Household[new_j].People[npf].retired = Movers[np].retired;
						land_parcels[new_r][new_c].Household[new_j].People[npf].partner = Movers[np].partner;
						land_parcels[new_r][new_c].Household[new_j].People[npf].married = Movers[np].married;
						land_parcels[new_r][new_c].Household[new_j].People[npf].living_with_partner = Movers[np].living_with_partner;
						if(Movers[np].age < age_mature){
							land_parcels[new_r][new_c].Household[new_j].children += 1;
							land_parcels[new_r][new_c].num_children += 1.0;
							if(Movers[np].age < 5)
								land_parcels[new_r][new_c].Household[new_j].infants += 1;
						}
						Movers[np].moved_in = 1;
						npf++;
						ncount++;
					}
					if(ncount >= Movers[num_Movers].family_size){
						// Family all moved in
						break;
					}
				}
                
				land_parcels[new_r][new_c].Household[new_j].age_head = maxage;
				land_parcels[new_r][new_c].Household[new_j].family_size = npf;
                
				// Consolidate the list
				for(np=0; np<num_Movers; np++){
					if(!Movers[np].moved_in)
						continue;
					// Else shuffle eveything along
					for(npf=np+1; npf<num_Movers; npf++){
						Movers[npf-1].age = Movers[npf].age;
						Movers[npf-1].time_next_birth = Movers[npf].time_next_birth;
						Movers[npf-1].sex = Movers[npf].sex;
						Movers[npf-1].future_children  = Movers[npf].future_children;
						Movers[npf-1].job_type = Movers[npf].job_type;
						Movers[npf-1].job_creds = Movers[npf].job_creds;
						Movers[npf-1].job_r = Movers[npf].job_r;
						Movers[npf-1].job_c = Movers[npf].job_c;
						Movers[npf-1].income = Movers[npf].income;
						Movers[npf-1].pregnant = Movers[npf].pregnant;
						Movers[npf-1].retired = Movers[npf].retired;
						Movers[npf-1].partner = Movers[npf].partner;
						Movers[npf-1].married = Movers[npf].married;
						Movers[npf-1].moved_in = Movers[npf].moved_in;
						Movers[npf-1].living_with_partner = Movers[npf].living_with_partner;
						Movers[npf-1].family_size = Movers[npf].family_size;
						Movers[npf-1].family_group = Movers[npf].family_group;
						Movers[npf-1].new_to_this = Movers[npf].new_to_this;
					}
					num_Movers--;
				}
			} else {
				// Singleton moving in
				if(land_parcels[new_r][new_c].Household[new_j].family_size < max_Family_Size) {
					npf = land_parcels[new_r][new_c].Household[new_j].family_size;
					land_parcels[new_r][new_c].Household[new_j].family_size += 1;
					land_parcels[new_r][new_c].Household[new_j].People[npf].age = Movers[nm].age;
					if(Movers[nm].age > land_parcels[new_r][new_c].Household[new_j].age_head)
						land_parcels[new_r][new_c].Household[new_j].age_head = Movers[nm].age;
					land_parcels[new_r][new_c].Household[new_j].People[npf].time_next_birth = Movers[nm].time_next_birth;
					land_parcels[new_r][new_c].Household[new_j].People[npf].sex = Movers[nm].sex;
					land_parcels[new_r][new_c].Household[new_j].People[npf].future_children  = Movers[nm].future_children;
					land_parcels[new_r][new_c].Household[new_j].People[npf].job_type = Movers[nm].job_type;
					land_parcels[new_r][new_c].Household[new_j].People[npf].job_creds = Movers[nm].job_creds;
					land_parcels[new_r][new_c].Household[new_j].People[npf].job_r = Movers[nm].job_r;
					land_parcels[new_r][new_c].Household[new_j].People[npf].job_c = Movers[nm].job_c;
					land_parcels[new_r][new_c].Household[new_j].People[npf].income = Movers[nm].income;
					land_parcels[new_r][new_c].Household[new_j].People[npf].pregnant = Movers[nm].pregnant;
					land_parcels[new_r][new_c].Household[new_j].People[npf].retired = Movers[nm].retired;
					land_parcels[new_r][new_c].Household[new_j].People[npf].partner = Movers[nm].partner;
					land_parcels[new_r][new_c].Household[new_j].People[npf].married = Movers[nm].married;
					land_parcels[new_r][new_c].Household[new_j].People[npf].living_with_partner = Movers[nm].living_with_partner;
					if(Movers[nm].age < age_mature){
						land_parcels[new_r][new_c].Household[new_j].children += 1;
						land_parcels[new_r][new_c].num_children += 1.0;
						if(Movers[nm].age < 5)
							land_parcels[new_r][new_c].Household[new_j].infants += 1;
                        
					}
					Movers[nm].moved_in = 1;
                    
					// Check for new relationships - start by finding sex of the partner
					check_value = kernel->urnd();
					if(check_value < prop_homosexual)
						check_sex = Movers[nm].sex;
					else
						check_sex = abs(Movers[nm].sex - 1); // Given binary sex this will produce the opposite sex spouse
					wedding = 0;
                    
					for(i=0; i<npf; i++){
						if(land_parcels[new_r][new_c].Household[new_j].People[i].age > age_mature){
							if((!land_parcels[new_r][new_c].Household[new_j].People[i].married)
                               && (land_parcels[new_r][new_c].Household[new_j].People[i].partner < 0)
                               && (land_parcels[new_r][new_c].Household[new_j].People[i].living_with_partner)) {
								// Check for romance
								if(check_sex == land_parcels[new_r][new_c].Household[new_j].People[i].sex){
									wedding  = 1;
									land_parcels[new_r][new_c].Household[new_j].People[i].partner = i;
									land_parcels[new_r][new_c].Household[new_j].People[i].married = 1;
									land_parcels[new_r][new_c].Household[new_j].People[i].living_with_partner = 1;
									land_parcels[new_r][new_c].Household[new_j].People[i].partner = npf;
									land_parcels[new_r][new_c].Household[new_j].People[i].married = 1;
									land_parcels[new_r][new_c].Household[new_j].People[i].living_with_partner = 1;
									break;
								}
							}
						}
					}
                    
					if(!wedding && (land_parcels[new_r][new_c].Household[new_j].house_type != family_id)){
						land_parcels[new_r][new_c].Household[new_j].house_type = share_id;
					} else
						land_parcels[new_r][new_c].Household[new_j].house_type = family_id;
                    
					// Update income profiles for the new household location
					for(ni = 0; ni<num_Incomes; ni++){
						income_counter[ni] = orig_numinhab * land_parcels[new_r][new_c].income_profile[ni];
					}
					land_parcels[new_r][new_c].Household[new_j].income = 0.0;
					for(npf=0; npf<land_parcels[new_r][new_c].Household[new_j].family_size; npf++){
						land_parcels[new_r][new_c].Household[new_j].income += land_parcels[new_r][new_c].Household[new_j].People[npf].income;
						for(ni = 0; ni<num_Incomes; ni++){
							if(land_parcels[new_r][new_c].Household[new_j].People[npf].income < IncomeThreshold[ni]) {
								income_counter[ni] += 1.0;
								break;
							}
						}
					}
                    
					land_parcels[r][c].income_profile_real = 0.0;
					for(ni = 0; ni<num_Incomes; ni++){
						land_parcels[r][c].income_profile[ni] = income_counter[ni] / land_parcels[new_r][new_c].num_inhabitants;
						land_parcels[r][c].income_profile_real += land_parcels[r][c].income_profile[ni];
					}
                    
					// Consolidate and shuffle eveything along
					for(npf=nm+1; npf<num_Movers; npf++){
						Movers[npf-1].age = Movers[npf].age;
						Movers[npf-1].time_next_birth = Movers[npf].time_next_birth;
						Movers[npf-1].sex = Movers[npf].sex;
						Movers[npf-1].future_children  = Movers[npf].future_children;
						Movers[npf-1].job_type = Movers[npf].job_type;
						Movers[npf-1].job_creds = Movers[npf].job_creds;
						Movers[npf-1].job_r = Movers[npf].job_r;
						Movers[npf-1].job_c = Movers[npf].job_c;
						Movers[npf-1].income = Movers[npf].income;
						Movers[npf-1].retired = Movers[npf].retired;
						Movers[npf-1].pregnant = Movers[npf].pregnant;
						Movers[npf-1].partner = Movers[npf].partner;
						Movers[npf-1].married = Movers[npf].married;
						Movers[npf-1].moved_in = Movers[npf].moved_in;
						Movers[npf-1].living_with_partner = Movers[npf].living_with_partner;
						Movers[npf-1].family_size = Movers[npf].family_size;
						Movers[npf-1].family_group = Movers[npf].family_group;
						Movers[npf-1].new_to_this = Movers[npf].new_to_this;
					}
					num_Movers--;
				}
			}
			// Update vacancy list (i.e. mark property as not vacant) and Movers list
			if(shared_home) land_parcels[new_r][new_c].Household[new_j].house_type = share_id;
            
			land_parcels[new_r][new_c].Household[new_j].is_vacant = 0;
			bn = land_parcels[new_r][new_c].Household[new_j].building_num;
			land_parcels[new_r][new_c].Buildings[bn].is_vacant = 0;
			num_people -= (double)(fsze);
			num_sparebeds -= fsze;
			if(num_sparebeds < 0)
				num_sparebeds = 0;
            
			//if(!strcmp("coralbay",name))
			//	printf("%s has %d people moving in so spare_beds: %d\n", name, fsze, num_sparebeds);
            
		}
		iterations++;
        
	}
    
	if(num_Movers < 0)
		num_Movers = 0;
    
	return;
}

/** If shortfall in local population see if can attract enough migrants **/
void Urban::Define_Migrants()
{
	int tag_alongs = 0;
	int i = 0, j = 0;
	int type = 0;
	int fc = 0;
	double check_value = 0.0;
	double step1 = 0.0;
	double time_step = 1.0;
	double short_fall = tot_jobs - working_age_adults;
	double gshort_fall = (double)(global_shortfall);
	//double short_test = Max(short_fall,gshort_fall); // global shortfall
	double short_test = gshort_fall;
    
	int num_migrants = (int)(floor(kernel->urnd() * short_test)); // take max of total mismatch or sector level mismatch in jobs vs resident pop
	if(num_migrants < 0)
		return;
    
	//printf("Time: %e, %s pulling in %d migrants as short_fall: %f, gshort_fall: %f\n", subjective_time, name, num_migrants, short_fall, gshort_fall);
    
	// Create list of jobs so can fill them randomly
	for(i=0; i<num_Sectors; i++){
		Sectors[i].job_adds = Sectors[i].immigrants;
		if(Sectors[i].job_adds < 0.0)
			Sectors[i].job_adds = 0.0;
	}
    
	job_list = (int)(short_test);
	Check_Job_Adds(job_list, 0);
    
	tot_migrants = (double)(num_migrants);
    
	for(i=0; i<num_migrants; i++){
		tag_alongs = 0;
		Movers[num_Movers].age = kernel->urnd() * age_retirement;
		// Find if any tag alongs coming too
		Movers[num_Movers].future_children = (int)(range_children * lognorm_distrib(mu_children, sigma_children));
		if(Movers[num_Movers].future_children > (max_Family_Size - 2))
			Movers[num_Movers].future_children = max_Family_Size - 2;
		Movers[num_Movers].family_size = (int)(floor(kernel->urnd() * 2 + 0.5) + Movers[num_Movers].future_children); // +1 for self, +1 for spouse, +1 so when do the floor can still reach max possible size
		// Convert some of the future children into current children
		check_value = double(Movers[num_Movers].future_children);
		step1 = kernel->urnd() * check_value;
		Movers[num_Movers].future_children -= ((int)(step1));
        
		if(Movers[num_Movers].family_size < 1)
			Movers[num_Movers].family_size = 1; // At least got themselves
		check_value = kernel->urnd();
		if(check_value < 0.5){
			fc = 0;
			Movers[num_Movers].sex = female_id;
			if(Movers[num_Movers].family_size > 2){
				// Some children already born, so update to only unborn children
				// Movers[num_Movers].future_children -= (Movers[num_Movers].family_size - 2); // Removed so don't assume that have two adults present
				if(Movers[num_Movers].future_children > 0){
					step1 = (double)ceil(age_max_reprod - Movers[num_Movers].age - Movers[num_Movers].future_children);
					time_step = Min(time_between_children,step1);
					step1 = kernel->urnd() * time_step * Times::YEAR;
					Movers[num_Movers].time_next_birth = subjective_time + step1;
                    
					//if(!strcmp("carnarvon",name))
					//	printf("%s person %d has first birth at year %f - future_child: %d\n", name, num_Movers, step1 / Times::YEAR, Movers[num_Movers].future_children);
                    
					if(Movers[num_Movers].time_next_birth <= subjective_time){ // i.e. the random call was zero
						Movers[num_Movers].pregnant = 1;
					}
				} else {
					Movers[num_Movers].time_next_birth = DBL_MAX; // so will never be tripped
					Movers[num_Movers].pregnant = 0;
				}
			}
		} else {
			Movers[num_Movers].sex = male_id;
			fc = Movers[num_Movers].future_children; // In case needed below when defining a spouse
			Movers[num_Movers].future_children = 0.0;
			Movers[num_Movers].time_next_birth = DBL_MAX; // so will never be tripped
			Movers[num_Movers].pregnant = 0;
		}
        
		if(Movers[num_Movers].family_size > 1){
			tag_alongs = Movers[num_Movers].family_size - 1;
			Movers[num_Movers].partner = 1; // second one in family list
			Movers[num_Movers].living_with_partner = 1;
			Movers[num_Movers].married = 1;
			Movers[num_Movers].family_group = num_Moving_Family;
			Movers[num_Movers].new_to_this = 0;
			num_Moving_Family++;
			tot_families_entering++;
		}
		if(!job_alloc)
			type = unemployed_id;
		else
			type = Get_Job();
		Movers[num_Movers].job_type = type;
		Movers[num_Movers].job_creds = type;
		Movers[num_Movers].job_r = -1; // Need to set this eventually
		Movers[num_Movers].job_c = -1;
		Movers[num_Movers].income = Sectors[type].wage_rate;
		if(Movers[num_Movers].job_type == rigcrew_id)
			tot_oilbeds += 1.0; // Update number of beds taken by the oil industry
		num_Movers++;
        
		//if(!strcmp("carnarvon", name))
		//	printf("Time: %f %s has migrants moving in (num_Movers: %d vs max_Movers: %d) with creds: %d job_r: %d\n", subjective_time, name, num_Movers, max_Movers, Movers[num_Movers-1].job_type, Movers[num_Movers-1].job_r);
        
		if(num_Movers >= max_Movers){
			//warning("People leaving %s as no emergency accommodation left", name);
			//printf("Family members leaving %s as migrants and no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
			num_immlost += 1;
			num_Movers = max_Movers-1;
		}
        
		// Deal with tag alongs
		for(j=0; j<tag_alongs; j++){
			if(!j){
				// Spouse first
				Movers[num_Movers].age = kernel->urnd() * age_retirement;
				Movers[num_Movers].family_size = Movers[num_Movers-1].family_size; // Ignoring migrants with blended families for now
				Movers[num_Movers].family_group = Movers[num_Movers-1].family_group;
				Movers[num_Movers].partner = 0; // one defined above
				Movers[num_Movers].living_with_partner = 1;
				Movers[num_Movers].married = 1;
				Movers[num_Movers].new_to_this = 0;
				if(fc){
					// Children will issue from the relationship, but so far only dealt with "dad"
					Movers[num_Movers].future_children -= (Movers[num_Movers].family_size - 2);
					if(Movers[num_Movers].future_children > 0){
						step1 = (double)ceil(age_max_reprod - Movers[num_Movers].age - Movers[num_Movers].future_children);
						time_step = Min(time_between_children,step1);
						step1 = kernel->urnd() * time_step * Times::YEAR;
						Movers[num_Movers].time_next_birth = subjective_time + step1;
                        
						//if(!strcmp("carnarvon",name))
						//	printf("%s person %d has first birth at year %f - future_child: %d\n", name, num_Movers, step1 / Times::YEAR, Movers[num_Movers].future_children);
                        
						if(Movers[num_Movers].time_next_birth <= subjective_time){ // i.e. the random call was zero
							Movers[num_Movers].pregnant = 1;
						}
					} else {
						Movers[num_Movers].time_next_birth = DBL_MAX; // so will never be tripped
						Movers[num_Movers].pregnant = 0;
					}
				}
				// Now got that out of the way handle spouses's sex
				// (this assumes some homsexual couples will have children with one
				// partner acting as "Mum"
				check_value = kernel->urnd();
				if(check_value < prop_homosexual)
					Movers[num_Movers].sex = Movers[num_Movers-1].sex;
				else
					Movers[num_Movers].sex = abs(Movers[num_Movers-1].sex - 1); // Given binary sex this will produce the opposite sex spouse
				if(!job_alloc)
					type = unemployed_id;
				else
					type = Get_Job();
				Movers[num_Movers].job_type  = type;
				Movers[num_Movers].job_creds  = type;
				Movers[num_Movers].job_r = -1;	// Need to set this eventually
				Movers[num_Movers].job_c = -1;
				Movers[num_Movers].retired = 0;
				if(Movers[num_Movers].job_type == rigcrew_id)
					tot_oilbeds += 1.0; // Update number of beds taken by the oil industry
				Movers[num_Movers].income = Sectors[type].wage_rate;
				num_Movers++;
                
				//if(!strcmp("carnarvon", name))
				//	printf("Time: %f %s has migrants spouse moving in (num_Movers: %d vs max_Movers: %d) with creds: %d job_r: %d\n", subjective_time, name, num_Movers, max_Movers, Movers[num_Movers-1].job_type, Movers[num_Movers-1].job_r);
                
			} else {
				// Now the kids
				Movers[num_Movers].age = kernel->urnd() * age_mature;
				Movers[num_Movers].family_size = Movers[num_Movers-1].family_size; // Ignoring migrants with blended families for now
				Movers[num_Movers].family_group = Movers[num_Movers-1].family_group;
				Movers[num_Movers].partner = -1;
				Movers[num_Movers].married = 0;
				Movers[num_Movers].new_to_this = 0;
				Movers[num_Movers].living_with_partner = 0;
				check_value = kernel->urnd();
				if(check_value < 0.5){
					Movers[num_Movers].sex = female_id;
					Movers[num_Movers].future_children = (int)(range_children * lognorm_distrib(mu_children, sigma_children));
					if(Movers[num_Movers].future_children > (max_Family_Size - 2))
						Movers[num_Movers].future_children = max_Family_Size - 2;
				} else
					Movers[num_Movers].sex = male_id;
				Movers[num_Movers].job_type = child_id;
				Movers[num_Movers].job_creds = unemployed_id;
				Movers[num_Movers].job_r = -1; // Need to set this
				Movers[num_Movers].job_c = -1;
				Movers[num_Movers].retired = 0;
				Movers[num_Movers].pregnant = 0;
				Movers[num_Movers].time_next_birth = DBL_MAX;
				Movers[num_Movers].income = Sectors[child_id].wage_rate;
				Movers[num_Movers].moved_in = 0;
			}
			num_Movers++;
            
			//printf("Time: %f %s has immigrant family num_Movers: %d, family_group: %d\n", subjective_time, name, num_Movers, Movers[num_Movers].family_group);
            
			if(num_Movers >= max_Movers){
				//warning("Family members leaving %s as no emergency accommodation left", name);
				//printf("Family members leaving %s as no room for the kids and no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
				num_immlost += 1;
				num_Movers = max_Movers-1;
			}
		}
		num_Moving_Family++;
	}
    
	return;
    
}

/** Check to see if recently made redundant **/
int Urban::CheckEmploymentStatus(int jr, int jc, int jtype, int r, int c, int nh, int np)
{
	int new_status = jtype;
    
	if((jr < 0) || (jc < 0))  // No valid job to deal with
		return jtype;
    
	if((land_parcels[jr][jc].new_vacancies[jtype] > 0.0) && (land_parcels[jr][jc].sector_present[jtype])) {
		new_status = unemployed_id;
		land_parcels[jr][jc].new_vacancies[jtype] -= 1.0; // Update unaccounted for new vacancies
	}
    
	// Unemployed now, so join the role
	if((new_status != jtype) && (jtype > unemployed_id)) {
		// Don't bother listing those who don't want to search for work (i.e. perpetual unemployed) as just wastes simulation time
		UpdateUnemploymentRole(2, r, c, jtype, nh, np);
	}
	return new_status;
}

/** Update the Unemployment roles **/
void Urban::UpdateUnemploymentRole(int skillset, int r, int c, int creds, int nh, int np)
{
    
	//printf("Time: %f %s sector: %d, num: %d, max: %d\n", subjective_time, name, creds, Sectors[creds].num_Unemployment_Market, Sectors[creds].max_Unemployment_Market);
    
	int checki = Sectors[creds].num_Unemployment_Market;
    
	if(checki < 0)
		fatal(1,"%s has messed up employment list of size %d\n", name, Sectors[creds].num_Unemployment_Market );
    
	if((Sectors[creds].num_Unemployment_Market+1) >= Sectors[creds].max_Unemployment_Market){
		Sectors[creds].num_Unemployment_Market = (Sectors[creds].num_Unemployment_Market+1);
		Sectors[creds].max_Unemployment_Market = (Sectors[creds].num_Unemployment_Market+1);
        
		if(Sectors[creds].max_Unemployment_Market <= 0)
			fatal(1,"%s has messed up employment list of size %d\n", name, Sectors[creds].max_Unemployment_Market );
        
		Sectors[creds].UnEmploymentMarket = (UnEmployInfo*)Realloc(Sectors[creds].UnEmploymentMarket, sizeof(UnEmployInfo)*(Sectors[creds].max_Unemployment_Market));
		if(!Sectors[creds].UnEmploymentMarket) abort();
		Sectors[creds].UnEmploymentMarket[checki].home_r = r;
		Sectors[creds].UnEmploymentMarket[checki].home_c = c;
		Sectors[creds].UnEmploymentMarket[checki].nh = nh;
		Sectors[creds].UnEmploymentMarket[checki].np = np;
        
		//	printf("Time: %f %s has just entered person %d with creds: %d on unemployment list (skillset: %d nr: %d, nc: %d, nh: %d, np: %d)\n",
		//			subjective_time, name, Sectors[creds].num_Unemployment_Market, creds, skillset, r, c, nh, np);
	}
	return;
}

/** Fill up dole queue with migrants
 * Add entries to UnEmploymentMarket to take it up to jobless_count in size
 * and then fill in home etc, if no match make it an immigrant
 */
void Urban::FillUp_Dole_Queue()
{
	int n = 0, j = 0;
	int icheck = 0;
	int orign = 0, orignn = 0;
    
	// Find the mismatch (i.e. where more adds than bodies on the currently recognised list)
	for(n=0; n<num_Sectors; n++){
		if(Sectors[n].job_adds < Sectors[n].employ_spare)
			Sectors[n].job_adds = Sectors[n].employ_spare;
		Sectors[n].job_adds = Sectors[n].employ_spare;
		icheck = (int)(Sectors[n].job_adds);
        
        // Create the interest in the jobs for those moving into the unemployment market
        // (beyond those who were put on it be losing their job)
        
		if(icheck >= Sectors[n].num_Unemployment_Market){
			// Just fill in some extra entries
			orign = Sectors[n].num_Unemployment_Market;
			Sectors[n].num_Unemployment_Market = icheck+1;
		}
        
		if(icheck >= Sectors[n].max_Unemployment_Market){
			// Expand the size of the list
			orignn = Sectors[n].max_Unemployment_Market;
			Sectors[n].max_Unemployment_Market = icheck+1;
			Sectors[n].UnEmploymentMarket = (UnEmployInfo*)Realloc( Sectors[n].UnEmploymentMarket, sizeof(UnEmployInfo)*(Sectors[n].max_Unemployment_Market));
			if(!Sectors[n].UnEmploymentMarket) abort();
			Sectors[n].num_Unemployment_Market = Sectors[n].max_Unemployment_Market;
		}
		if(orignn < orign)
			orign = orignn;
		for(j=orign; j<Sectors[n].max_Unemployment_Market; j++){
			Sectors[n].UnEmploymentMarket[j].home_r = -1;
			Sectors[n].UnEmploymentMarket[j].home_c = -1;
			Sectors[n].UnEmploymentMarket[j].nh = -1;
			Sectors[n].UnEmploymentMarket[j].np = -1;
            
			//printf("Time: %f %s has just entered missing person with creds: %d and j: %d, on unemployment list with nr: %d (icheck: %d, max: %d, num: %d, orign: %d)\n",
			//	subjective_time, name, n, j, Sectors[n].UnEmploymentMarket[j].home_r, icheck, Sectors[n].max_Unemployment_Market, Sectors[n].num_Unemployment_Market, orign);
		}
	}
    
	return;
}


/** Create list of jobs **/
void Urban::Create_Joblist()
{
	int entryid = 0, i = 0, j = 0;
	int num_j = 0;
	int do_break = 0;
	double max_num_add = 0.0;
    
	if(!job_alloc)
		return;
    
	for(i=0; i<num_Sectors; i++){
		max_num_add = Max(Sectors[i].job_adds, Sectors[i].immigrants);
		num_j = (int)(max_num_add);
		for(j=0; j<num_j; j++){
			migrant_jobs[entryid] = i;
			job_alloc[entryid] = 0;
			entryid++;
			if(entryid+1 >= job_list){
				do_break = 1;
				break;
			}
		}
		if(do_break)
			break;
	}
    
	// Fill out rest of list with empty spots - someone was fibbing about the spares
	for(i=entryid; i<job_list; i++){
		migrant_jobs[i] = unemployed_id;
		job_alloc[i] = 0;
	}
    
	return;
}

/** Check Job Adds to create list of Jobs for GetSkills **/
void Urban::Check_Job_Adds(int njl, int set_adds)
{
	int njob = 0;
	int i = 0;
	int oldn = 0;
    
	if(!njl){
		job_list = vacancies_remain;
        
		if(set_adds){
			for(i=0; i<num_Sectors; i++){
				Sectors[i].job_adds = floor(Sectors[i].employ_spare - Sectors[i].employ_redundancy);
				if(Sectors[i].job_adds < 0.0)
					Sectors[i].job_adds = 0.0;
				njob += (int)(Sectors[i].job_adds);
			}
		}
		if(njob > job_list)	// Log job adds - from the known spare jobs in the system
			job_list = njob;
	}
	job_list++;
    
	// Realloc if necessary
	if(job_list > max_job_list){
		oldn = max_job_list;
		max_job_list = job_list;
		migrant_jobs = (int *)Realloc( migrant_jobs , sizeof(int)*(max_job_list));
		if(!migrant_jobs) abort();
		job_alloc = (int *)Realloc( job_alloc , sizeof(int)*(max_job_list));
		if(!job_alloc) abort();
	}
    
	if(job_list > 0){
		// Create list of jobs so can fill them randomly
		Create_Joblist();
	}
    
	return;
}

/** Train up people - based on available jobs, overly optimistic on match of skill base and employment, but a place to start **/
void Urban::GetSkills( double *income, int *type )
{
	int not_done = 1;
	int testid = 0;
	int skill = 0;
	int this_type = unemployed_id;
	int second_choice = unemployed_id;
	int third_choice = unemployed_id;
	double second_choice_income = 0.0;
	double third_choice_income = 0.0;
    
	if(job_list < 0)
		job_list = 0;
    
	skill = (int)(kernel->urnd() * job_list);
	testid = skill;
    
	double min_income = *income;
	double max_income = *income;
	double this_income = *income;
    
	//printf("Time: %e, %s get skills\n", subjective_time, name);
    
	if(!job_list || !job_alloc || !migrant_jobs){
		// No jobs so kick out
		*type = unemployed_id;
		return;
	}
    
	while(not_done){
		if(!job_alloc[testid]){
			// Check to see if income matches the skill type
			this_type = migrant_jobs[skill];
			if(this_type > num_Sectors){
				warning("%s tried to give away a job in a non-existent sector", name);
				this_type = unemployed_id;
			}
			min_income = (1.0 - prop_wage_var) * Sectors[this_type].wage_rate;
			max_income = (1.0 + prop_wage_var) * Sectors[this_type].wage_rate;
            
			if(( min_income <= this_income ) && ( max_income >= this_income )){
				// Can't just take the largest income as may not be qualified for it, that's
				// why have to compare income with range of incomes for the sector
				*type = this_type;
				not_done = 0;
			} else if( min_income > this_income ) {
				// To keep options open see if can upskill
				if(second_choice_income < min_income){
					second_choice_income = min_income;
					second_choice = this_type;
				}
			} else if( max_income < this_income ) {
				// If desperate may need to downscale
				if(third_choice_income < max_income){
					third_choice_income = max_income;
					third_choice = this_type;
				}
			}
		}
		testid++; // if couldn't find anything try the next entry
        
		// check inside bounds of array if not wrap to the start of the vector
		if(testid >= job_list)
			testid = 0;
        
		// can't find a job - did one whole lap of the array and back where started so means no job available
		if(testid == skill){
			if(second_choice != unemployed_id) {
				*type = second_choice;
				*income = second_choice_income;
			} else if(third_choice != unemployed_id) {
				*type = third_choice;
				*income = third_choice_income;
			} else
				*type = unemployed_id;	// Sorry no job so keep collecting welfare
			not_done = 0;
		}
	}
    
	//printf("Time: %f %s returning a job of type: %d\n", subjective_time, name, *type);
    
	return;
}


/** Actually find a job for the body **/
int Urban::Get_Job()
{
	int type = -1;
    
	int skill = (int)(kernel->urnd() * job_list);
	int not_done = 1;
	int testid = skill;
    
	//printf("Time: %e, %s get job\n", subjective_time, name);
    
	if(!job_list)
		return unemployed_id;
    
	while(not_done){
		if(!job_alloc[testid]){
			not_done = 0;
			job_alloc[testid] = 1;
			type = migrant_jobs[skill];
		}
		testid++; // if couldn't find anything try the next entry
        
		// check inside bounds of array if not wrap to the start of the vector
		if(testid >= job_list)
			testid = 0;
        
		// can't find a job - did one whole lap of the array and back where started so means no job available
		if(testid == skill){
			type = unemployed_id;
			not_done = 0;
		}
	}
    
	return type;
}

/** Mark down a retirement **/
void Urban::FreeJob(int jr, int jc, int job_type)
{
	int i = 0;
    
	if(jr < 0) jr = (int)floor(kernel->urnd() * rows);
	if(jc < 0) jc = (int)floor(kernel->urnd() * cols);
    
	int still_looking = 1;
	int done_a_lap = 0;
	int init_jr = jr;
	int init_jc = jc;
    
	//printf("Time: %e, %s free job starting at jr: %d, jc: %d of type: %d\n", subjective_time, name, jr, jc, job_type);
    
	while(still_looking){
		if(jc > cols-1){
			jc = 0; // Wrap around once exceed number of cols
			jr++;	// New row now exhausted all these columns
		}
		if(jr > rows-1)
			jr = 0; // Wrap around once exceed number of rows
        
		// Check jobs
		if(land_parcels[jr][jc].sector_present[job_type]){
			for(i=0; i<land_parcels[jr][jc].num_business; i++){
				if(land_parcels[jr][jc].Businesses[i].industry_type == job_type){
					land_parcels[jr][jc].Businesses[i].employees -= 1.0;
					land_parcels[jr][jc].Businesses[i].jobs_vacant += 1.0;
					land_parcels[jr][jc].tot_vacant_jobs[job_type] += 1.0;
					land_parcels[jr][jc].new_vacancies[job_type] += 1.0;
					Sectors[job_type].employ_spare += 1.0;
					Sectors[job_type].employ_current_level -= 1.0;
					vacancies_remain += 1;
					still_looking = 0;
					break;
				}
			}
		}
		// Once gone around once stop
		if((jr == init_jr) && (jc == init_jc))
			done_a_lap = 1;
        
		if(done_a_lap)
			still_looking = 0;
        
		jc++; // Once done break checks, iterate columns in case need to continue looking for someone to retire
        
	}
    
	return;
}

/** Take person leaving off the unemployment role **/
void Urban::ShortenUnemploymentRole(int r, int c, int nh, int np, int jtype)
{
	int this_is_the_one = -1;
	int n = 0;
    
	for(n=0; n<Sectors[jtype].num_Unemployment_Market; n++){
		if((Sectors[jtype].UnEmploymentMarket[n].home_r == r) && (Sectors[jtype].UnEmploymentMarket[n].home_c == c)){ // home location matches
			if((Sectors[jtype].UnEmploymentMarket[n].nh == nh) && (Sectors[jtype].UnEmploymentMarket[n].np == np)){ // person matches
				this_is_the_one = n;
				break;
			}
		}
	}
    
	if(this_is_the_one > -1){
		for(n=this_is_the_one+1; n<Sectors[jtype].num_Unemployment_Market; n++){
			Sectors[jtype].UnEmploymentMarket[n-1].home_r = Sectors[jtype].UnEmploymentMarket[n].home_r;
			Sectors[jtype].UnEmploymentMarket[n-1].home_c = Sectors[jtype].UnEmploymentMarket[n].home_c;
			Sectors[jtype].UnEmploymentMarket[n-1].nh = Sectors[jtype].UnEmploymentMarket[n].nh;
			Sectors[jtype].UnEmploymentMarket[n-1].np = Sectors[jtype].UnEmploymentMarket[n].np;
		}
		Sectors[jtype].num_Unemployment_Market--;
		if(Sectors[jtype].num_Unemployment_Market < 0)
			Sectors[jtype].num_Unemployment_Market = 0;
        
		//	printf("Time: %f %s has just removed person %d with creds: %d from unemployment list\n", subjective_time, name, this_is_the_one, jtype);
	}
	return;
    
}

/** Match up those adults leaving home to start a new home with their new partner **/
void Urban::FindPartners_And_GiveBirth()
{
	int j = 0, k = 0, i = 0;
	int blend_nm = 0;
	int blend_j = 0;
	int new_baby = 0;
	int just_changed = 1;
	int num_conception = 1;
	int check_sex = -1;
	int type = 0;
	double check_value = 0.0;
    
	//printf("Time: %e, %s finding a mate for num_Movers: %d\n", subjective_time, name, num_Movers);
    
	for(int nm=0; nm<num_Movers; nm++){
		// Find partner
		if((Movers[nm].partner < 0) && (Movers[nm].married)){
			// Find sex of the partner
			check_value = kernel->urnd();
			if(check_value < prop_homosexual)
				check_sex = Movers[nm].sex;
			else
				check_sex = abs(Movers[nm-1].sex - 1); // Given binary sex this will produce the opposite sex spouse
            
			// Find who they moved in with
			for(j = nm+1; j<num_Movers; j++){
				// Potential match
				if((Movers[j].partner < 0) && (Movers[j].married) && (check_sex == Movers[j].sex)){
					Movers[nm].partner = 1;  // i.e. j
					Movers[j].partner = 0;   // i.e. nm
					if(Movers[nm].family_size > 1)
						blend_nm = 1;
					if(Movers[j].family_size > 1)
						blend_j = 1;
					Movers[nm].family_size += 1;
					Movers[j].family_size += 1;
					if(Movers[j].family_size > Movers[nm].family_size)
						Movers[nm].family_size = Movers[j].family_size;
					else
						Movers[j].family_size = Movers[nm].family_size;
					Movers[nm].living_with_partner = 1;
					Movers[j].living_with_partner = 1;
                    
					// Check for family members to blend
					if(blend_nm){
						for(k=0; k<num_Movers; k++){
							if((k != nm) && (Movers[k].family_group == Movers[nm].family_group))
								Movers[k].family_group = num_Moving_Family;
						}
					}
					if(blend_j){
						for(k=0; k<num_Movers; k++){
							if((k != nm) && (Movers[k].family_group == Movers[j].family_group))
								Movers[k].family_group = num_Moving_Family;
						}
					}
					Movers[nm].family_group = num_Moving_Family;
					Movers[j].family_group = num_Moving_Family;
					num_Moving_Family++;
					break;  // No bigamy allowed as yet
				}
			}
		}
        
		// Give birth
		just_changed = 0;
		if(Movers[nm].pregnant > 0){
			new_baby = Movers[nm].pregnant;
			Output_Tot_Births += new_baby;
			for(i=0; i<new_baby; i++){
				check_value = kernel->urnd();
				if(check_value < 0.5){
					Movers[num_Movers].sex = female_id;
					Movers[num_Movers].future_children = (int)(range_children * lognorm_distrib(mu_children, sigma_children));
					if(Movers[num_Movers].future_children > (max_Family_Size - 2))
						Movers[num_Movers].future_children = max_Family_Size - 2;
				} else {
					Movers[num_Movers].sex = male_id;
					Movers[num_Movers].future_children = 0;
				}
				Movers[num_Movers].new_to_this = 0;
				Movers[num_Movers].age = 0;
				Movers[num_Movers].job_type = child_id;
				Movers[num_Movers].job_creds = unemployed_id;
				Movers[num_Movers].job_r = -1;
				Movers[num_Movers].job_c = -1;
				Movers[num_Movers].income = 0;
				Movers[num_Movers].pregnant = 0;
				Movers[num_Movers].time_next_birth = DBL_MAX;
				Movers[num_Movers].retired = 0;
				Movers[num_Movers].partner = -1;
				Movers[num_Movers].married = 0;
				Movers[num_Movers].living_with_partner = 0;
				Movers[num_Movers].moved_in = 0;
				Movers[num_Movers].family_group = Movers[nm].family_group;
				Movers[num_Movers].family_size = Movers[nm].family_size + 1;
                
				// Update family size for rest of the family
				for(j = 0; j<num_Movers; j++){
					if(Movers[j].family_group == Movers[num_Movers].family_group){
						Movers[j].family_size += 1;
					}
				}
                
				// Update the size of the list for the new baby
				num_Movers++;
                
				//printf("Time: %f %s has baby mover moving so have (num_Movers: %d vs max_Movers: %d)\n", subjective_time, name, num_Movers, max_Movers);
                
				if(num_Movers >= max_Movers){
					//warning("People leaving %s as no emergency accomodation left", name);
					//printf("Baby leaving %s as no emergency accommodation left (num_Movers: %d vs max_Movers: %d)\n", name, num_Movers, max_Movers);
					num_lost += 1;
					num_Movers = max_Movers-1;
				}
			}
			// Update for the next pregnancy
			Movers[nm].pregnant = 0;
			if(Movers[nm].future_children > 0) {
				check_value = kernel->urnd() * time_between_children * Times::YEAR;
				Movers[nm].time_next_birth = subjective_time + check_value;
			} else
				Movers[nm].time_next_birth = DBL_MAX;
            
			// Check to see if stay home
			if(Movers[nm].job_type != homeduties_id){
				check_value = kernel->urnd();
				if(check_value < probab_stay_home_mum){
					// Leave old job
					if(Movers[nm].job_type > unemployed_id)
						FreeJob(Movers[nm].job_r, Movers[nm].job_c, Movers[nm].job_type);
                    
					// Opt out of workforce to care for children
					Movers[nm].job_type = homeduties_id;
					Movers[nm].income = Sectors[homeduties_id].wage_rate;
					Movers[nm].job_r = -1;
					Movers[nm].job_c = -1;
                    
					Sectors[homeduties_id].tot_skilled += 1.0;
					Sectors[homeduties_id].employ_current_level += 1.0;
					Sectors[homeduties_id].wages += Sectors[homeduties_id].wage_rate;
					just_changed = 1;
				}
			}
		} else if ((subjective_time >= Movers[nm].time_next_birth) && (Movers[nm].future_children > 0)){
			num_conception = GetPregnant(Movers[nm].future_children);
			Movers[nm].pregnant = num_conception;
			Movers[nm].future_children -= num_conception;
			if(Movers[nm].future_children < 0)
				Movers[nm].future_children = 0;
		}
		if(!just_changed && (Movers[nm].job_type == homeduties_id)){
			// Already a stay at home parent
			Sectors[homeduties_id].tot_skilled += 1.0;
			Sectors[homeduties_id].employ_current_level += 1.0;
			Sectors[homeduties_id].wages += Sectors[homeduties_id].wage_rate;;
		}
        
		// Add up number of children in the mix
		if(Movers[nm].age < age_mature){
			Sectors[child_id].tot_skilled += 1.0;
			if(Movers[nm].age > schoolchild_id){
				Sectors[schoolchild_id].tot_skilled += 1.0;
			}
		}
		type = GetPersonType(Movers[nm].age);
		Output_rel_family_type[type] += 1.0;
        
		//printf("%s adding one to Output_rel_family_type: %d (%f)\n", name, type, Output_rel_family_type[type]);
	}
    
	//if(!strcmp("carnarvon",name))
	//	printf("%s at the end of FindPartners had sectors-child: %f and Output_rel for child: %d\n", name, Sectors[child_id].tot_skilled, Output_rel_family_type[Ochild_id]);
    
	return;
}


void Urban::JobsPerHome()
{
	int alloc_case = 0;
	int i = 0;
	int type = -1;
	int cfcounter = 0;
	int mcount = 0;
	int max_mover = 0;
	int ni = 0;
	int np = 0;
	double extra = 0.0;
	double ans = 0.0;
    
	//printf("Time: %e, %s finding jobs per home \n", subjective_time, name);
    
	// Identify if this is the first time step
	if(first_jobstep)
		alloc_case = 1;
	first_jobstep = 0;
    
	// Initialising jobs per home
	if(alloc_case){
		tot_jobs = 0;
		for(i=0; i<num_Sectors; i++){
			ans = Sectors[i].employ_current_level - Sectors[i].employ_redundancy;
            
			// Plus check for swingshift - for oil and gas and mining (all treated as resource workers, i.e. rigcrew)
			if(i == rigcrew_id){
				extra = tot_swingshift - ans;
				if(extra < 0)
					extra = 0;
				ans += extra;
			}
			Sectors[i].job_adds = ans;  // So that can use Create_Joblist
			if(Sectors[i].job_adds < 0.0)
				Sectors[i].job_adds = 0.0;
			tot_jobs += ans;
		}
        
		job_list = (int)(tot_jobs);
		Check_Job_Adds(job_list, 0);
        
		// Allocate jobs -from fresh as model initialising - and its either do this "random" allocation of have to enter it as initial conditions
		for (int r = 0; r < rows; r++) {
			for (int c = 0; c < cols; c++) {
				// Initialise local counters
				double tot_local_pop = 0.0;
				for(ni = 0; ni<num_Incomes; ni++){
					income_counter[ni] = 0.0;
				}
                
				// Find jobs
				for(int nh=0; nh<land_parcels[r][c].num_houses; nh++){
					for(np=0; np<land_parcels[r][c].Household[nh].family_size; np++){
						if(land_parcels[r][c].Household[nh].People[np].age > age_mature){
							if(!job_alloc)
								type = unemployed_id;
							else
								type = Get_Job();
							land_parcels[r][c].Household[nh].People[np].job_type = type;
							land_parcels[r][c].Household[nh].People[np].job_creds = type;		// Assume get job in industry skilled in
							land_parcels[r][c].Household[nh].People[np].income = Sectors[type].wage_rate;
                            
							//printf("%s r: %d, c: %d household %d person %d placed in job type %d with wage rate: %f (income: %f)\n", name, r, c, nh, np, type, Sectors[type].wage_rate, land_parcels[r][c].Household[nh].People[np].income);
                            
							Sectors[type].housed += 1;
						} else if (land_parcels[r][c].Household[nh].People[np].age < 5){
							land_parcels[r][c].Household[nh].People[np].job_type = child_id;
							land_parcels[r][c].Household[nh].People[np].income = 0.0;
							Sectors[child_id].housed += 1;
						} else {
							land_parcels[r][c].Household[nh].People[np].job_type = schoolchild_id;
							land_parcels[r][c].Household[nh].People[np].income = 0.0;
							Sectors[schoolchild_id].housed += 1;
						}
					}
                    
					// Update household income and the income profiles
					land_parcels[r][c].Household[nh].income = 0.0;
					for(np=0; np<land_parcels[r][c].Household[nh].family_size; np++){
						land_parcels[r][c].Household[nh].income += land_parcels[r][c].Household[nh].People[np].income;
						for(ni = 0; ni<num_Incomes; ni++){
							if(land_parcels[r][c].Household[nh].People[np].income < IncomeThreshold[ni]) {
								income_counter[ni] += 1.0;
								tot_local_pop += 1.0;
								break;
							}
						}
					}
				}
                
				// If any one living in this grid cell finalise the income profile update
				if(tot_local_pop){
					land_parcels[r][c].income_profile_real = 0.0;
					for(ni = 0; ni<num_Incomes; ni++){
						land_parcels[r][c].income_profile[ni] = income_counter[ni] / tot_local_pop;
						land_parcels[r][c].income_profile_real += land_parcels[r][c].income_profile[ni];
					}
				}
			}
		}
        
		// Reset counters for new round - needed here as not doing Update_Economy();
		for(i=0; i<num_Sectors; i++){
			Sectors[i].immigrants = 0.0;
			Sectors[i].tot_jobs_avail = 0.0;
			Sectors[i].employ_current_level = 0.0;
			Sectors[i].wages = 0.0;
		}
		vacancies_remain = 0;
        
	} else {
        // Extra swingshift moving in - some by switching jobs if not enough spare beds left
		ans = Sectors[rigcrew_id].housed;
        
		// Plus check for swingshift - for oil and gas and mining (all treated as resource workers, i.e. rigcrew)
		extra = tot_swingshift - ans;
		if(extra < 0)
			extra = 0;
		ans += extra;
        
		Sectors[rigcrew_id].job_adds = ans;  // So that can use Create_Joblist
		if(Sectors[rigcrew_id].job_adds < 0.0)
			Sectors[rigcrew_id].job_adds = 0.0;
		job_list = (int)(tot_jobs);
		Check_Job_Adds(job_list, 0);
        
		if(Sectors[rigcrew_id].job_adds > Sectors[rigcrew_id].housed){
			extra = Sectors[rigcrew_id].job_adds - Sectors[rigcrew_id].housed;
		} else
			extra = 0.0;
        
		max_mover = (int)(prop_IncomeUptake * num_Movers);
		cfcounter = max_mover;
		if(extra < cfcounter)
			cfcounter = extra; // No point recasting more than you need
		mcount = 0;
		for(i=0; i<num_Movers; i++){
			if(Movers[i].age > age_mature){
				// Old enough to work in oil and gas
				if(Movers[i].job_type != rigcrew_id){
					// Not already on the industry
					Movers[i].job_type = rigcrew_id;
					Movers[i].job_creds = rigcrew_id;		// Reskilling
					Movers[i].income = Sectors[rigcrew_id].wage_rate;
					tot_oilbeds += 1.0; // Update number of beds taken by the oil industry
					mcount++;
					if(mcount > cfcounter)
						break;
				}
			}
		}
		Sectors[rigcrew_id].immigrants += (double)(extra - mcount);
	}
    
	// Free vectors
	for(i=0; i<num_Sectors; i++)
		Sectors[i].job_adds = 0.0;
    
	return;
}

/*------------------------------------------------- Access, real estate and development related routines -----------------------------------------------------------*/
/** Determine maximum potential income profile per neighbourhood type **/
void Urban::Find_Potential_Income_Profile(int r, int c)
{
	double luse = 0.0;
	double potential = 0.0;
    
	//printf("Time: %e, %s updating potential income for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	for(int j=0; j<num_Incomes; j++){
		potential = 0.0;
		for(int i=0; i<construction_site_id; i++){
			luse = (double)(land_parcels[r][c].land_use[i]);
			potential += luse * LandUses[i].IncomeMatch[j];
		}
		land_parcels[r][c].income_potential_profile[j] = potential;
	}
    
	return;
}

/** Update Demand - for roads, services and other land use types **/
void Urban::Update_Demand()
{
	double avg_political_pressure = 0.0;
	double step1 = 0.0;
	double denom = 1.0;
	int i = 0, j = 0;
	int not_anything = 1;
    
	// store tot_pop before start again - so can be grabbed by ports
	BBSetN(tot_pop, "Tot_Pop", name, NULL );
    
	for(i = 0; i<num_Landuse; i++){
		not_anything = 1;
        
        // Update regional statistics
		for(j = 0; j<num_Incomes; j++){
			act_amt_per_head[i][j] = LandUses[i].tot_area / tot_pop;
		}
        
        // For each sector look at difference between preferences
        // and reality to provide pressure/demand for that land type
        // For industries and residential then do it based on
        // vacancy rates too
		if(LandUses[i].is_employer){
			// Handed in Update_Economy()
			not_anything = 0;
		}
		if(LandUses[i].is_touristaccomodation) {
			not_anything = 0;
			if(use_vensim){
				// Handled in vensim
				LandUses[i].demand = VensimTourism::GetDetailValue(KID(tourism_id), subjective_time, CBD_loc, demand_layer, 0);
				tot_visitors = VensimTourism::GetDetailValue(KID(tourism_id), subjective_time, CBD_loc, nights_layer, 0);
			} else if (dyn_tourism) {
				// Handled in individual tourism model
				LandUses[i].demand = TouristManager::GetValue(KID(tourism_id), subjective_time, CBD_loc, demand_layer);
				tot_visitors = TouristManager::GetValue(KID(tourism_id), subjective_time, CBD_loc, nights_layer);
                
				printf("Time: %f %s has demand for land use %d of %f with tot_visitors: %f\n", subjective_time, name, i, LandUses[i].demand, tot_visitors);
				if(isnan(tot_visitors))
					abort();
                
			} else {
				// Do nothing as use old values
				LandUses[i].demand = default_demand;
				tot_visitors = default_visitors;
			}
            
			LandUses[i].num_demand = (tot_visitors / area_per_bed) / (LandUses[i].units_needed);  // Basically how many units do you need to give every visitor a bed
		}
		if(LandUses[i].is_residential){
			not_anything = 0;
            
			if(!LandUses[i].is_touristaccomodation)
				LandUses[i].demand = 0.0; // As not set above, in other cases adding to the tourist accomodation entry
            
			// Look at vacancy rates
			if(tot_struct_vacancy[memory_period+1][i])
				step1 = vacancy_coefft[i] * (tot_struct_vacancy[memory_period+1][i] - tot_current_vacancy[i]) / tot_struct_vacancy[memory_period+1][i];
			else
				step1 = vacancy_coefft[i]; // As a default for now
            
			if((LandUses[i].demand < 0.0) && (tot_beds > 0.0))
				LandUses[i].demand += tot_pop / tot_beds;
			else if((tot_pop > tot_beds) && (tot_beds > 0.0)) // So even more pressure if there is a housing shortage
				LandUses[i].demand += (tot_pop / tot_beds) * step1;
			else LandUses[i].demand += step1;
            
			denom = Max(LandUses[i].units_needed, 1);
			LandUses[i].num_demand = (tot_pop / area_per_bed) / denom;  // Basically how many housing units do you need to give everyone a bed
		}
        
		if(not_anything){
			// Look at what need coming from planning, regulation, commercial and residential users and preferences
			// So do amount present vs zoning preference and then modify that by what people prefer vs what's present
			// (later is to represent political lobbying)
			avg_political_pressure = 0.0;
			for(j = 0; j<num_Incomes; j++){
				if(act_amt_per_head[i][j])
					avg_political_pressure =+ pref_amt_per_head[i][j] / act_amt_per_head[i][j];
			}
			avg_political_pressure /= ((double)(num_Incomes) + small_num);
			if(OverallZoning[i].current_amt)
				LandUses[i].demand = (OverallZoning[i].desired_amt / OverallZoning[i].current_amt) * avg_political_pressure;
			else
				LandUses[i].demand = OverallZoning[i].desired_amt * avg_political_pressure; // As proxy for now
			LandUses[i].num_demand = 0.0;
		}
	}
    
	//Re init as necessary for this time step
	tot_pop = 0.0;
	tot_oilbeds = 0.0;
	if(Reset_Econ){
		tot_jobs = 0.0;
		tot_beds = 0.0;
		tot_prod = 0.0;
		tot_wages = 0.0;
	}
    
	return;
}


/** Calculate distance from each cell to transport network **/
void Urban::ReCalc_Accessibility()
{
	int r = 0, c = 0, i = 0, j = 0;
	int nr = 0, nc = 0;
	double dist = 0.0;
	double y1 = 0.0, y2 = 0.0;
	double x1 = 0.0, x2 = 0.0;
	double transport_avail = 0.0;
	double amenity_present = 0.0;
    
	//printf("Time: %e, %s updating accessibility\n", subjective_time, name);
    
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			y1 = land_parcels[r][c].location.y;
			x1 = land_parcels[r][c].location.x;
			// Reinit min_dist arrays
			for(i = 0; i<num_Landuse; i++){
				if((LandUses[i].need_trans > 0.0) && (LandUses[i].cares_about_mid_dist > 0.0)){
					// Only bother with distance to transport network and other amenities if
					Access_min_dist[i] = DBL_MAX;
					Access_min_transdist[i] = DBL_MAX;
					if(land_parcels[r][c].land_use[i]){
						// As immediately accessible on the land_parcel
						// treat local as 2.0 not 1.0 as close by is 1.0/0.5 = 2.0 so up weight local features
						// Can't have 0.0 as then get no contribution rather than max contribution
						land_parcels[r][c].accessibility[i] = 2.0;
						land_parcels[r][c].gen_layout[i] = 2.0;
					} else {
						// Do need to find distance to transport network or amenities
						for (nr = 0; nr < rows; nr++) {
							for (nc = 0; nc < cols; nc++) {
								y2 = land_parcels[nr][nc].location.y;
								x2 = land_parcels[nr][nc].location.x;
								dist = sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
								for(j = 0; j<num_Landuse; j++){
									// Store distance to transport network, if it is the transport network being checked and it matters
									transport_avail = (double)(land_parcels[nr][nc].land_use[j] * LandUses[j].is_transport); // whether (nr, nc) contains transport network or not
									transport_avail *= LandUses[i].need_trans; // Whether land use i even cares about transport
									if(transport_avail > 0.0){ // Store distance to transport network
										if(dist < Access_min_transdist[i]){
											Access_min_transdist[i] = dist;
										}
									}
									amenity_present = (double)(land_parcels[nr][nc].land_use[j] * LandUses[j].is_amenity); // Whether amenity j at (nr, nc) or not
									amenity_present *= LandUses[i].cares_about_mid_dist; // Whether land use i cares about amenity j
									if(amenity_present > 0.0){ // Store distance to amenities
										if(dist < Access_min_dist[i]){
											Access_min_dist[i] = dist;
										}
									}
								}
							}
						}
						// Assign accessibility
						if(Access_min_transdist[i] == 0.0)
							Access_min_transdist[i] = 0.5; // So not dividing by zero
						if(Access_min_dist[i] == 0.0)
							Access_min_dist[i] = 0.5; // So not dividing by zero
						land_parcels[r][c].accessibility[i] = 1.0 / Access_min_transdist[i];  // Higher accessibility at lower distances
						land_parcels[r][c].gen_layout[i] = 1.0 / Access_min_dist[i];
					}
				} else {
					// If transport and middle distance amenities not critical than treat it as close-by
					// treat local as 2.0 not 1.0 as close by is 1.0/0.5 = 2.0 so up weight local features
					// Can't have 0.0 as then get no contribution rather than max contribution
					land_parcels[r][c].accessibility[i] = 2.0;
					land_parcels[r][c].gen_layout[i] = 2.0;
				}
				//printf("r: %d, c: %d, i: %d, gen_layout: %f\n", r, c, i, land_parcels[r][c].gen_layout[i]);
			}
		}
	}
    
	infrastruct_cache_dirty = 0;
	return;
}

/** Get weights for each land use for the current cell, based on attraction/repulsion of other land use types in the neighbourhood **/
void Urban::Get_Neighbour_Weighting(int r, int c)
{
	int rr = 0, cc = 0, i = 0, j = 0;
	double dist = 0.0;
	double rside = 0.0;
	double cside = 0.0;
    
	// Find this block's max potential income profile (for later use in weightings and land price market etc)
	Find_Potential_Income_Profile(r, c);
    
	// Neighbourhood radius
	int rstart = r - neighbour_size;
	int rend = r + neighbour_size;
	int cstart = c - neighbour_size;
	int cend = c + neighbour_size;
    
	//Sanity checks on radius
	if(rstart < 0) rstart = 0;
	if(cstart < 0) cstart = 0;
	if(rend > rows) rend = rows;
	if(cend > cols) cend = cols;
    
	//printf("Time: %e, %s get neighbour weightings\n", subjective_time, name);
    
	// Find neighbourhood factor for each cell
	for(i = 0; i<num_Landuse; i++){
		land_parcels[r][c].neighbours[i] = 0.0; // Reinit
	}
	for(rr=rstart; rr<rend; rr++){
		rside = (double)abs(r-rr);
		rside *= celly;
		for(cc=cstart; cc<cend; cc++){
			cside = (double)abs(c-cc);
			cside *= cellx;
			dist = sqrt(rside*rside + cside*cside);
			if(!dist || (dist < 0.0)) // To cover sanity check and the fact will be comparing vs self at some point
				dist = 1.0;
			for(i = 0; i<num_Landuse; i++){ // land use in (r,c)
				for(j = 0; j<num_Landuse; j++){ // landuse in (rr, cc)
					// Influence of other land uses on the area is inversely proportional to the distance to that land use
					// Include central cell of interest (i.e. (r,c)) in the calculations as that covers what is on the
					// cell currently and inertia in shifting to other types given monetary costs etc
					land_parcels[r][c].neighbours[i] += (land_parcels[rr][cc].land_use[j] * LandUses[i].use_interactions[j] / dist);
				}
			}
		}
	}
	return;
}

/** Find potential development based on characteristics of the current cell - also use for housing suitability **/
void Urban::Potential_Development_Weighting(int r, int c)
{
	double trans_scalar = 0.0;
	double zoning_allowed = 0.0;
	double build_cost = 0.0;
	double build_cost1 = 0.0;
	double build_cost2 = 0.0;
	double build_cost3 = 0.0;
	double minbuild_cost2 = 0.0;
	double base_value = 0.0;
	double variation = 0.0;
	double layout_scalar = 0.0;
	double uneeded = 0.0;
	int vacant_land_avail = 0;
	int this_type = 0;
	int new_type = 0;
	int j = 0;
    
	//printf("Time: %e, %s updating development weightings for cell r: %d, c: %d\n", subjective_time, name, r, c);
    
	for(int i = 0; i<construction_site_id; i++){
		if(!LandUses[i].need_trans) trans_scalar = 1.0; // Whether access to transport
		else trans_scalar = LandUses[i].need_trans;
		land_parcels[r][c].dev_plan[i] = trans_scalar * land_parcels[r][c].accessibility[i]; 	// distance to necessary transport
		land_parcels[r][c].dev_plan[i] *= land_parcels[r][c].suitability[i]; 					// intrinsic suitability to that land use
		zoning_allowed = Min(land_parcels[r][c].zoning[i].current_amt, land_parcels[r][c].zoning[i].desired_amt);
		land_parcels[r][c].dev_plan[i] *= zoning_allowed; 										// current and coming zoning (whether possible or not)
		land_parcels[r][c].dev_plan[i] *= land_parcels[r][c].neighbours[i]; 					// weighting based on what else is in the neighbourhood
        
		// if appropriate weight by general medium distance needs
		if(!LandUses[i].cares_about_mid_dist) layout_scalar = 1.0;
		else layout_scalar = LandUses[i].cares_about_mid_dist;
		land_parcels[r][c].dev_plan[i] *= (layout_scalar * land_parcels[r][c].gen_layout[i]);
        
		// put in some random perturbation
		base_value = land_parcels[r][c].dev_plan[i];
		variation = get_Perturbation(base_rnd_type, base_value, base_bias, base_variance);
		land_parcels[r][c].dev_plan[i] = variation;
        
		// Check if within allowed density under the zoning
		if(land_parcels[r][c].dev_plan[i] > land_parcels[r][c].zoning[i].density_allowed)
			land_parcels[r][c].dev_plan[i] = land_parcels[r][c].zoning[i].density_allowed;
	}
    
	// Now update for costs involved - must do it after the initial loop as got to know what's planned for the site
	for(int i = 0; i<construction_site_id; i++){
		// Check for vacant land
		vacant_land_avail = LandUses[i].units_needed * land_parcels[r][c].land_use[vacant_id];
        
		if(simple_econ_devmodel){
            // Look at the value as it might be suitable for x but outbid by y
            // With the weighting based on the plan, the value of those land types and the demand
            // Inverse of demand used so that rarer types end up on most preferable locations for that type
            // Though has to be valuable to really see that come off, rare but not valuable uses will end up where-ever
			land_parcels[r][c].dev_value[i] = land_parcels[r][c].dev_plan[i] * LandUses[i].value /  (LandUses[i].demand + small_num);
		} else {
            // Economics expectation based (similar to what is used in Urbansim
			land_parcels[r][c].exp_price[i] = land_parcels[r][c].dev_plan[i] * (land_parcels[r][c].value[i] + land_parcels[r][c].landvalue);
            
			// Figure out whether building on vacant land
			if(vacant_land_avail > LandUses[i].units_needed){
				build_cost1 = LandUses[i].construct_cost * LandUses[i].units_needed;
			} else
				build_cost1 = DBL_MAX;  // As not possible
            
			// or renovate
			minbuild_cost2 = DBL_MAX;
			for(j=0; j<land_parcels[r][c].num_buildings; j++){
				this_type = land_parcels[r][c].Buildings[j].type;
				if(LandUses[i].Can_Use[this_type]){
					build_cost2 = Renovation_Cost[this_type][this_type];
				} else {
					new_type = (int)(kernel->urnd() * num_build_type[i]); // New type to built from old
					build_cost2 = Renovation_Cost[this_type][new_type];
				}
				if(build_cost2 < minbuild_cost2)
					minbuild_cost2 = build_cost2;
			}
            
			// or need to demolish and build
			uneeded = (double)(LandUses[i].units_needed);
			build_cost3 = (demolition_costs_per_parcel + LandUses[i].construct_cost) * uneeded;
            
			// Find the cheapest option
			build_cost = (build_cost1 > minbuild_cost2) ? minbuild_cost2:build_cost1;
			build_cost = (build_cost > build_cost3) ? build_cost3:build_cost;
            
			land_parcels[r][c].exp_cost[i] = land_parcels[r][c].dev_plan[i] * build_cost; // Construction costs
			land_parcels[r][c].exp_cost[i] *= (1.0 + Regs[i].Construction_Tax);  // Regulatory costs
			land_parcels[r][c].exp_cost[i] += land_parcels[r][c].value[i];  // Land price
		}
	}
	return;
}

/* Rank cells for potential for new development. In original White et al model did it for all cells
 * and then just said if trying to develop a site that is already of state x into state x then wasn't
 * really changing, we take those into account explicitly here as we are looking for additional development
 */
void Urban::Rank_Dev_Potential()
{
	int nd = 0;
	int r = 0, c = 0, j = 0, k = 0;
	int check_type;
	double check_value;
    
	int num_cells = rows * cols;
    
	//printf("Time: %e, %s updating development potential\n", subjective_time, name);
    
	// Reinit RankDev
	for(j = 0; j<num_Landuse; j++){
		for(nd = 0; nd<num_cells; nd++){
			RankDev[j].potential[nd] = 0.0;
			RankDev[j].rankid_r[nd] = -1;
			RankDev[j].rankid_c[nd] = -1;
		}
		LandUses[j].dev_value = 0.0;
	}
    
	// For each cell rank what it is most suitable for
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			// Reinit for this cell
			land_parcels[r][c].units_used = 0;
			land_parcels[r][c].num_type = 0;
			for(j = 0; j<num_Landuse; j++){
				land_parcels[r][c].dev_possible[j] = 0;
				land_parcels[r][c].RankCell[j].state = 0.0;
				land_parcels[r][c].RankCell[j].type = -1;
			}
            
			// Do ranking
			for(j = 0; j<construction_site_id; j++){
				check_value = land_parcels[r][c].dev_value[j];
                
				for(k=0; k<num_Landuse; k++){
					if(check_value > land_parcels[r][c].RankCell[k].state){
						for(nd=num_Landuse-2; nd>k-1; nd--){  /* Start with num_Landuse-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							land_parcels[r][c].RankCell[nd+1].state = land_parcels[r][c].RankCell[nd].state;
							land_parcels[r][c].RankCell[nd+1].type = land_parcels[r][c].RankCell[nd].type;
						}
                        
						/* Add new record */
						land_parcels[r][c].RankCell[k].state = check_value;
						land_parcels[r][c].RankCell[k].type = j;
                        
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
			}
		}
	}
    
	// Now rank all potential developments over all cells
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			for(j = 0; j<construction_site_id; j++){
				// Rank cells based on highest ranking entry for each cell and then so on down the loop
				check_value = land_parcels[r][c].RankCell[j].state;
				check_type = land_parcels[r][c].RankCell[j].type;
				for(k=0; k<num_cells; k++){
					if(check_value > RankDev[j].potential[k]){
						for(nd=num_cells-2; nd>k-1; nd--){  /* Start with num_cellss-2 so when go +1 end up with something<num_cells otherwise end up off the end of the array */
							/* Shuffle existing records out of the way */
							RankDev[j].potential[nd+1] = RankDev[j].potential[nd];
							RankDev[j].rankid_r[nd+1] = RankDev[j].rankid_r[nd];
							RankDev[j].rankid_c[nd+1] = RankDev[j].rankid_c[nd];
							RankDev[j].rank_type[nd+1] = RankDev[j].rank_type[nd];
						}
						/* Add new record */
						RankDev[j].potential[k] = check_value;
						RankDev[j].rankid_r[k] = r;
						RankDev[j].rankid_c[k] = c;
						RankDev[j].rank_type[k] = check_type;
						break; /* Can break here as sorted from highest to lowest so if exceeded something will exceed everything after it */
					}
				}
			}
		}
	}
    
	return;
}

/* Now find out which potential developments actually go ahead - so develop a cell based on its highest
 * ranked land use type, subject to demand for that land_use type
 *
 * Note can't just assume that if need x of a land type and need y of them that (x-y) will be developed.
 * This is true for some major things, but for others it is more fluid so need to allow for some existing
 * ones to come down even as new ones are being marked for development.
 *
 * To avoid excessive fluidity use the neighbourhood scalars and checks in the demand calculations.
 *
 * Also assume that things like electricity and sewage infrastructure can be built on any cell without
 * it percluding other uses
 */
void Urban::Get_Council_Approval( double t)
{
	int r = 0, c = 0, j = 0, i = 0, k = 0, n = 0;
	int nd = 0, new_nd = 0, ns = 0, nh = 0;
	int num_build = 0;
	int this_type = 0;
	int build_type = 0;
	int land_used = 0;
	int nb = 0;
	int nbg = 0;
	int jtype = 0;
	int btype = 0;
	int landid = -1;
	int diff = 0;
	int step1 = 0;
	int majorconstruct = 0;
	int num_cells = rows * cols;
	double orig_nb = 0.0;
    
	//printf("Time: %e, %s getting council approval\n", subjective_time, name);
    
	// Reinit tot_area
	for(j = 0; j<num_Landuse; j++){
		LandUses[i].tot_area = 0.0;
		LandUses[i].num_alloc = 0.0;
		LandUses[i].ncells = 0.0;
	}
    
	// Apply major construction first
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			for(j = 0; j<construction_site_id; j++){
				majorconstruct = (int)(Major_Construction[r][c][j]); // Cast construction matrix from double to int
				majorconstruct *= LandUses[j].units_needed;	// Multiply by unts_needed per construction type
				land_parcels[r][c].units_used += majorconstruct; // Add to exiting inventory of buildings
                
				//if(majorconstruct)
				//	printf("Time: %e %s r: %d, c: %d adding %d to id: %d (Major_constuct: %e, units_needed: %d)\n", subjective_time, name, r, c, majorconstruct, j, Major_Construction[r][c][j], LandUses[j].units_needed);
                
				LandUses[j].num_alloc += Major_Construction[r][c][j];
				if(land_parcels[r][c].land_use[j])
					LandUses[i].ncells += 1.0;
                
				// Zero out the Major_Construction so doesn't get recounted next time step
				Major_Construction[r][c][j] = 0.0;
			}
            
			/* Check that not used more cells than available */
			if(land_parcels[r][c].units_used > num_units_per_parcel) {
				/* Try purchasing land in reverse order to price priotisation.
				 * So start with vacant land or bare ground then in fill ocean
				 * and then on from there.
				 */
				k = 0;
				landid = -1;
				diff = land_parcels[r][c].units_used - num_units_per_parcel;
				while((diff > 0) && (k < num_Landuse)) {
					landid = LandAquistionPriority[k];
					step1 = land_parcels[r][c].land_use[landid];	// check for num vacant lots
					if(step1){
						if(step1 >= diff) {
							// Enough land of that type to handle the lot
							land_parcels[r][c].units_used = num_units_per_parcel;
							land_parcels[r][c].land_use[landid] -= diff;
							// Sanity check
							if(land_parcels[r][c].land_use[landid] < 0)
								land_parcels[r][c].land_use[landid] = 0;
                            
						} else {
							// Grab that land but still more (rest of diff) to cover
							land_parcels[r][c].units_used -= step1;
							land_parcels[r][c].land_use[vacant_id] = 0;
							diff -= step1;
						}
					}
                    
					k++;
				}
				if(diff > 0)
					fatal(1,"How create a development fpr %s with more cells than there are cells in the block of land? Still have %d to allocate", name, diff);
			}
		}
	}
    
	// Find any other new developments
	for(j = 0; j<construction_site_id; j++){ // Starting with top tier and working down
		for(k=0; k<num_cells; k++){
			r = RankDev[j].rankid_r[k];
			c = RankDev[j].rankid_c[k];
			i = RankDev[j].rank_type[k];
			num_build = (int)(RankDev[j].potential[k]); // Should be >= 1, but just in case...
			if((num_build < 0) || (r < 0) || (c < 0)) // TODO: Should this be break or continus?
				break; // Assume break for now  as should be sorted from best to worst so if hit "no info" already then all rest will be "no info"
			for(n=0; n<num_build; n++){ // In case building more than 1
				if(LandUses[i].num_alloc < LandUses[i].num_demand){ // Only do allocations if there is demand
					if((LandUses[i].units_needed + land_parcels[r][c].units_used) < num_units_per_parcel){
						// Only include them in the potential development if they fit
						land_parcels[r][c].num_type += 1; // So have count of possible land use types on the block
						land_parcels[r][c].dev_possible[i] += 1; // Development possible as space on the block for it
						LandUses[i].num_alloc += 1;
						land_parcels[r][c].units_used += LandUses[i].units_needed;
					}
				}
			}
		}
	}
    
	// Check for new developments and start them (if cell says develop x on site where x already is then its
	// just staying the same and doesn't count as a new development)
    
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			for(j = 0; j<construction_site_id; j++){
				if(land_parcels[r][c].dev_possible[j] > land_parcels[r][c].land_use[j]){
                    // New development needed - so start it
					nd = land_parcels[r][c].num_dev;
					new_nd = land_parcels[r][c].dev_possible[j] - land_parcels[r][c].land_use[j];
					if(new_nd < 0)
						new_nd = 0;
					for(i=0; i<new_nd; i++){
						if(nd+i >= num_units_per_parcel){
							printf("Time: %f %s ceased building as ran out of room\n", subjective_time, name);
							break;
						}
						land_parcels[r][c].new_dev_time_open[nd+i] = t + (LandUses[j].construct_time * Times::YEAR); // time new development will open
						land_parcels[r][c].new_dev_type[nd+i] = j;
						land_parcels[r][c].new_dev_done[nd+i] = 0;
						land_parcels[r][c].num_dev += 1;
						land_parcels[r][c].land_use[construction_site_id] += LandUses[j].units_needed; // as development being constructed
						build_type = (int)(kernel->urnd() * num_build_type[j]);
						land_parcels[r][c].new_dev_build_type[nd+i] = build_types[j][build_type];
						jtype = (int)(kernel->urnd() * num_job_type[j]);
						land_parcels[r][c].new_dev_jobtype[nd+i] = job_types[j][jtype];
						LandUses[j].num_new_construct += 1;
					}
				} else {
                    // Rework existing land use mix (like turning warehouse into housing without needing new development)
                    // In some cases it means bringing down existing buildings
                    // TODO: Allowing for lose of one type as bring in new types
					land_parcels[r][c].land_use[j] += land_parcels[r][c].dev_possible[j];
                    
					//printf("Time %f %s with council approval r: %d, c: %d, j: %d, land use: %d (dev_possible: %d)\n", subjective_time, name, r, c, j, land_parcels[r][c].land_use[j], land_parcels[r][c].dev_possible[j]);
                    
				}
			}
            
			// Bring any existing developments online
			for(i=0; i<land_parcels[r][c].num_dev; i++){
				if(t > land_parcels[r][c].new_dev_time_open[i]){
					// Mark development done
					this_type = land_parcels[r][c].new_dev_type[i];
                    
					if(this_type >= num_Landuse)
						fatal(1,"%s in cell (%d, %d) for dev type %d is trying to create land_type of %d", name, r, c, i, this_type);
                    
					land_parcels[r][c].land_use[this_type] += 1;
					LandUses[this_type].ncells += 1.0;
					land_parcels[r][c].new_dev_done[i] = 1;
					if(dirty_cache[this_type])
						infrastruct_cache_dirty = 1;
					// Tidy up the construction site
					land_parcels[r][c].land_use[construction_site_id] -= LandUses[this_type].units_needed;
					LandUses[this_type].num_new_construct -= 1;
                    
					// Sanity check
					if(land_parcels[r][c].land_use[construction_site_id] < 0)
						land_parcels[r][c].land_use[construction_site_id] = 0;
                    
					//printf("Time: %f, %s r: %d, c: %d, new construct: %d as type %d on line\n", subjective_time, name, r, c, land_parcels[r][c].land_use[construction_site_id], this_type);
                    
					// Update the businesses
					nb = -1;
					if(LandUses[this_type].is_business){
						orig_nb = (double)(land_parcels[r][c].num_business);
						nb = land_parcels[r][c].num_business;
						if(orig_nb < 0.0)
							orig_nb = 0.0;
						if(nb < 0)
							nb = 0;
						// Realloc required for business info
						land_parcels[r][c].Businesses = (BusinessInfo *)Realloc( land_parcels[r][c].Businesses, sizeof(BusinessInfo)*(nb+1));
						if(!land_parcels[r][c].Businesses) abort();
						land_parcels[r][c].num_business++;
						// Update info
						this_type = land_parcels[r][c].new_dev_jobtype[i];
						land_parcels[r][c].Businesses[nb].jobs_vacant += jobs_per_business[this_type];
                        
						if(this_type > num_Sectors)
							fatal(1,"Time: %f %s has new development in r: %d, c: %d, business: %d, dev: %d with job_type: %d\n", subjective_time, name, r, c, nb, i, this_type);
                        
						land_parcels[r][c].Businesses[nb].industry_type = this_type;
						land_parcels[r][c].Businesses[nb].employees = 0.0;
						land_parcels[r][c].Businesses[nb].production = Production_Rates[this_type];
						land_parcels[r][c].Businesses[nb].costs = Cost_Rates[this_type];
						land_parcels[r][c].sector_present[this_type] += 1;
						Sectors[this_type].num_businesses += 1;
						// Update business profile
						for(ns = 0; ns<num_Sectors; ns++){
							step1 = land_parcels[r][c].business_profile[ns] * orig_nb;
							if(ns != this_type)
								land_parcels[r][c].business_profile[ns] = step1 / (orig_nb + 1.0);
							else
								land_parcels[r][c].business_profile[ns] = (step1 + 1.0) / (orig_nb + 1.0);
						}
					}
                    
                    
					// Update the buildings register
					if(LandUses[this_type].needs_building){
						nbg = land_parcels[r][c].num_buildings;
						if(nbg < 0)
							nbg = 0;
						// Realloc required for building info
						land_parcels[r][c].Buildings = (BuildingInfo *)Realloc( land_parcels[r][c].Buildings, sizeof(BuildingInfo)*(nbg+1));
						if(!land_parcels[r][c].Buildings) abort();
						land_parcels[r][c].num_buildings++;
						// Update info
						if(nb > -1)
							land_parcels[r][c].Businesses[nb].building_num = nbg;
                        
						//printf("%s r: %d, c: %d, business: %d has building number: %d\n", name, r, c, nb, nbg);
                        
						land_parcels[r][c].Buildings[nbg].age = 0;
						land_parcels[r][c].Buildings[nbg].landtype = this_type;
						land_parcels[r][c].Buildings[nbg].type = land_parcels[r][c].new_dev_build_type[i];
						btype = land_parcels[r][c].Buildings[nbg].type;
						land_parcels[r][c].Buildings[nbg].is_vacant = 1;
						land_parcels[r][c].Buildings[nbg].size = (double)(LandUses[this_type].units_needed);
						land_parcels[r][c].Buildings[nbg].is_touristaccomodation = LandUses[this_type].is_touristaccomodation;
						land_parcels[r][c].Buildings[nbg].is_residential = LandUses[this_type].is_residential;
						land_parcels[r][c].Buildings[nbg].lifetime = Building_Life[btype];
						land_parcels[r][c].Buildings[nbg].strength = Building_Strength[btype];
						land_parcels[r][c].Buildings[nbg].pound = Building_Pound[btype];
						land_parcels[r][c].Buildings[nbg].num_poss_inhab = GetInHab(land_parcels[r][c].Buildings[nbg].type, land_parcels[r][c].Buildings[nbg].size);
						//land_parcels[r][c].Buildings[nbg].value = building_value;
						num_sparebeds += land_parcels[r][c].Buildings[nbg].num_poss_inhab;
                        
						//if(!strcmp("coralbay",name))
						//	printf("%s has new spare_ned %d as num_poss_inhab: %d as type: %d, size: %f\n", name, num_sparebeds, land_parcels[r][c].Buildings[nbg].num_poss_inhab, land_parcels[r][c].Buildings[nbg].type, land_parcels[r][c].Buildings[nbg].size);
                        
						// If its a house then adjust households accordingly - including a realloc
						if(land_parcels[r][c].Buildings[nbg].is_residential) {
							nh = land_parcels[j][i].num_houses;
							if(nh < 0)
								nh = 0;
							land_parcels[r][c].Household = (HouseInfo *)Realloc( land_parcels[r][c].Household, sizeof(HouseInfo)*(nh+1));
							if(!land_parcels[r][c].Household) abort();
							land_parcels[r][c].num_houses++;
							memset(&land_parcels[r][c].Household[nh], 0, sizeof(HouseInfo));
							land_parcels[r][c].Household[nh].People = (PeopleInfo *)Calloc(max_Family_Size,sizeof(PeopleInfo));
							if(!land_parcels[r][c].Household[nh].People) abort();
                            
							land_parcels[r][c].Household[nh].income = 0.0;
							land_parcels[r][c].Household[nh].age_head = 0.0;
							land_parcels[r][c].Household[nh].repair_costs = 0.0;
							land_parcels[r][c].Household[nh].family_size = 1;  // type
							land_parcels[r][c].Household[nh].children = 0;
							land_parcels[r][c].Household[nh].infants = 0;
							land_parcels[r][c].Household[nh].house_type = -1;
							land_parcels[r][c].Household[nh].dwelling_type = btype;
							land_parcels[r][c].Household[nh].building_num = nbg;
							land_parcels[r][c].Household[nh].is_vacant = 1;
                            
						}
					} else
						land_parcels[r][c].Businesses[nb].building_num = -1;
                    
				}
			}
            
			// Consolidate outstanding developments
			nd = 0;
			while(nd < land_parcels[r][c].num_dev){
				if(land_parcels[r][c].new_dev_done[nd]){
					for(i=nd+1; i<land_parcels[r][c].num_dev; i++){
						// shuffle them all forward
						land_parcels[r][c].new_dev_done[i-1] = land_parcels[r][c].new_dev_done[i];
						land_parcels[r][c].new_dev_type[i-1] = land_parcels[r][c].new_dev_type[i];
						land_parcels[r][c].new_dev_jobtype[i-1] = land_parcels[r][c].new_dev_jobtype[i];
						land_parcels[r][c].new_dev_time_open[i-1] = land_parcels[r][c].new_dev_time_open[i];
					}
					nd--;  // so when get next ++ bring back to nd as just shuffled a new entry into that spot
					land_parcels[r][c].num_dev -= 1;
				}
				nd++;
			}
            
			// Look at whether and vacant land exists
			land_used = land_parcels[r][c].units_used + land_parcels[r][c].land_use[construction_site_id];
			if(land_used < num_units_per_parcel)
				land_parcels[r][c].land_use[vacant_id] = num_units_per_parcel - land_used;
			// Sanity check
			if(land_parcels[r][c].land_use[vacant_id] < 0)
				land_parcels[r][c].land_use[vacant_id] = 0;
            
            
			// Update area stats
			land_parcels[r][c].non_residential_area = 0.0;
			land_parcels[r][c].residential_area = 0.0;
			for(i=0; i<land_parcels[r][c].num_buildings; i++){
				if(land_parcels[r][c].Buildings[i].is_residential){
					if(!land_parcels[r][c].Buildings[i].is_touristaccomodation){
						land_parcels[r][c].residential_area += land_parcels[r][c].Buildings[i].size;
					}
				} else {
					land_parcels[r][c].non_residential_area += land_parcels[r][c].Buildings[i].size;
                    
					//printf("%s r: %d, c: %d, i: %d, non_res: %d size: %f\n", name, r, c, i, land_parcels[r][c].non_residential_area, land_parcels[r][c].Buildings[i].size);
                    
				}
			}
			for(j = 0; j<num_Landuse; j++){
				LandUses[j].tot_area += land_parcels[r][c].land_use[j] * LandUses[j].units_needed;
				OverallZoning[j].current_amt += land_parcels[r][c].land_use[j];
			}
		}
	}
    
	return;
}

/*------------------------------------------------- Regulation and planning related routines ------------------------------------*/
/**
 * Check whether regulatory requirements breached or not
 */
void Urban::Check_Zoning()
{
    
	//printf("Time: %e, %s checkibng zoning\n", subjective_time, name);
    
	for(int j = 0; j<construction_site_id; j++){
		if(OverallZoning[j].current_amt > Regs[j].Thresholds){
			// for enviro thresholds have inverted so if amt of that type low it will trigger action
			take_mgmt_action[j] = 1;  // So know have to put effort into getting that land type sorted
            
			// TODO: Make weighting fully dynamic and based on difference between threshold and current state so don't over react
			// For now use ratio to scale base rates
			if(Regs[j].inverted_threshold)
				Reg_Weights[j] = Reg_BaseWeights[j] * OverallZoning[j].current_amt / Regs[j].Thresholds;  // as want more urgent action if depleted to replace it
			else
				Reg_Weights[j] = Reg_BaseWeights[j] * Regs[j].Thresholds / OverallZoning[j].current_amt;  // as want to reign things in when exceed threshold
            
		} else
			take_mgmt_action[j] = 0;
	}
    
	return;
}

/** Update Government Regulation Surfaces - find planning surfaces.
 * This includes construction taxes, changes to zoning around thresholds and system state
 * and level of recycling, renewable energy generation and compulsory land fill levels
 **/
void Urban::Do_Planning_Prep(double t, int r, int c, double dist)
{
	int i = 0;
	int vs = 0;
	double luse = 0.0;
    
	if(t < next_rezoning) // Not time yet
		return;
    
    
	double potential_zoning = 0.0;
	int zoning_dist = (int)(floor(dist / zoning_dist_bin));
    
	if(zoning_dist > max_zoning_dist)
		zoning_dist = max_zoning_dist;
    
	for(int j = 0; j<construction_site_id; j++){
		vs = GetVoteSubTypeNum(j);
		luse = land_parcels[r][c].land_use[j];
        
        // From council and commerce perspective (which wants to
        // concentrate urbanisation in existing identified locations)
        // and keep related industries together
		potential_zoning = council_pref[zoning_dist][vs] * luse;
		if(potential_zoning > Access_council_zoning[j])
			Access_council_zoning[j] = potential_zoning;
        
        // From view of different income groups
        // High income want pleasant views and nature strips
        // Low income want access to services and transport
		for(i=0; i<num_Incomes; i++){
			potential_zoning = income_pref[i][zoning_dist][vs] * luse;
			if(potential_zoning > Access_public_opinion[j][i])
				Access_public_opinion[j][i] = potential_zoning;
		}
        
        // From perspective of department of environment - keep patches
        // of habitat in place and keep natural features like wetlands intact.
        // Including renewable preferences
		potential_zoning = enviro_pref[zoning_dist][vs] * luse;
		if(potential_zoning > Access_enviro_zoning[j])
			Access_enviro_zoning[j] = potential_zoning;
        
        // Regulatory weighting
		if(take_mgmt_action[j])
			Access_enviro_zoning[j] *= Reg_Weights[j];
        
	}
	return;
}

/** Finalise plan and put new zoning in place **/
void Urban::Do_Planning_Finalisation(double t)
{
	if(t < next_rezoning) // Not time yet
		return;
    
	int i = 0, j = 0, k = 0, r = 0, c = 0;
	int max_count = 0;
	int n_count = 0;
    
	//printf("Time: %e, %s planning finalisation\n", subjective_time, name);
    
	for(i = 0; i<construction_site_id; i++){
		n_count = (int)(Min(default_count,LandUses[i].ncells * buffer_size));
		max_count = (int)(Min(num_units_per_parcel, n_count));
		for(k=0; k<max_count; k++){
            /* Tally up the planning votes */
			// First council's vote
			r = RankCouncilPlan[i].rankid_r[k];
			c = RankCouncilPlan[i].rankid_c[k];
			if((r > 0) && (c > 0)) {
				land_parcels[r][c].zoning[i].interim_amt += council_vote;
				land_parcels[r][c].zoning[i].council_amt += council_vote;
			}
            
			// Public vote
			for(j = 0; j<num_Incomes; j++){
				r = RankIncomePlan[i].rankid_r[j][k];
				c = RankIncomePlan[i].rankid_c[j][k];
				if((r > 0) && (c > 0))
					land_parcels[r][c].zoning[i].interim_amt += income_vote;
			}
			// Enviro vote
			r = RankEnviroPlan[i].rankid_r[k];
			c = RankEnviroPlan[i].rankid_c[k];
			if((r > 0) && (c > 0))
				land_parcels[r][c].zoning[i].interim_amt += enviro_vote;
		}
	}
    
	/* Make decisions */
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			for(i = 0; i<construction_site_id; i++){
				// Based on majority decisions
				if(land_parcels[r][c].zoning[i].interim_amt > decision_pt)
					land_parcels[r][c].zoning[i].desired_amt = pref_num_per_site[i];
				else if(!flag_govt_rules){
                    // Do nothing as leave current desired state in place
                    // TODO: Put in explicit government actions eventually
				} else {
                    // Let council decide
					if(land_parcels[r][c].zoning[i].council_amt > 0)
						land_parcels[r][c].zoning[i].desired_amt = pref_num_per_site[i];
				}
			}
            
			// Reinit voting ballots
			land_parcels[r][c].zoning[i].interim_amt = 0;
			land_parcels[r][c].zoning[i].council_amt = 0;
		}
	}
    
	// Set time for next re-zoning
	next_rezoning = t + rezoning_period;
    
	return;
}

/***************************************************** Output routines ******************************************************/

void Urban::do_behaviour(double t, double dt)
{
    
	/* Update output statistics - for spatial output */
	Update_Maps();
    
	//printf("Time: %e, %s finishing off behaviourd\n", subjective_time, name);
    
	//if (!isnan(output_interval) && (!last_output || last_output + output_interval <= t)) {
	if (!isnan(output_interval) && (output_interval > 0)) {
		if(!suppress_pt_output){
			ptfile = dump2pt(ptfile, name, t);
			if (!single_file) {
				fclose(ptfile);
				ptfile = 0;
			}
		}
		tblfile = dump2tbl(tblfile, name, t);
		sumtblfile = DumpSummary2tbl(sumtblfile, sum_name, t);
		agetblfile = DumpAges2tbl(agetblfile, age_name, t);
		if(!disable_output_image)
			dump_image(name, t, pxm_mode);
		if(netcdf_output){
			dump_to_netcdf(name, t);
		}
        
		/* Want output everytime
         last_output = t;
         //if (output_interval > 0) RunAt(t + output_interval);
         if (output_interval > 0)
         SyncWith(t + output_interval, id);
         */
        
	}
}

/*---------------------------------------------------- Update maps ------------------------------------------------------------*/
/* Calculates maps for output
 *
 * output_rel_employment   // Employment per km2 in retail, industrial and service industries
 * output_rel_income; // Proportion of households in the different income groups
 * output_rel_family_type; // Especially with and without children
 * output_rel_use; //Proportion of area in residential, industrial use
 */
void Urban::Update_Maps()
{
	int type = 0;
	int step1 = 0;
	int decade = 0;
	int max_decade = ceil(max_life/10);
	int j = 0, i = 0;
	int orign = max_Movers;
	int current_potential_movers = 0;
	double nincome = 0.0;
	double nfamilies = 0.0;
	double njobs = 0.0;
	double nuses = 0.0;
	double nh = 0.0;
	double base = 0.0;
	double nupp = (double)(num_units_per_parcel);
    
	//printf("Time: %e, %s updating maps\n", subjective_time, name);
    
	// Expand list of potential movers
	step1 = ceil(prop_max_movers * Output_Tot_Pop);
	current_potential_movers = Min(step1,num_sparebeds);
	if(current_potential_movers > max_Movers){
		max_Movers = current_potential_movers;
		Movers = (PeopleInfo *)Realloc(Movers, sizeof(PeopleInfo) * max_Movers);
		if(!Movers) abort();
        
		for(i=orign; i<max_Movers; i++){
			Movers[i].sex = female_id;
			Movers[i].future_children = 0;
			Movers[i].age = 0;
			Movers[i].job_type = child_id;
			Movers[i].job_creds = unemployed_id;
			Movers[i].job_r = -1;
			Movers[i].job_c = -1;
			Movers[i].income = 0;
			Movers[i].pregnant = 0;
			Movers[i].time_next_birth = DBL_MAX;
			Movers[i].retired = 0;
			Movers[i].partner = -1;
			Movers[i].married = 0;
			Movers[i].living_with_partner = 0;
			Movers[i].moved_in = 0;
			Movers[i].family_group = -1;
			Movers[i].family_size = 0;
			Movers[i].new_to_this = 0;
		}
	}
    
    
	// Initialise overall output statistics
	Output_Avg_Income = 0.0;
	Output_Tot_Pop = 0;
	Output_Moving = num_Movers;
	for(j=0; j<Onum_families; j++){
		Output_rel_family_type[j] = 0.0;
	}
	for(j=0; j<Onum_jobs; j++){
		Output_rel_employment[j] = 0.0;
	}
	for(j=0; j<Onum_uses; j++){
		Output_rel_use[j] = 0.0;
	}
	for(j=0; j<num_BuildingType; j++){
		NumAccommodation[j] = 0.0;
	}
    
	// Initialise and recalculate the maps
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if(!land_parcels[r][c].is_valid) // Skip ahead if not valid
				continue;
            
			// Initialise values
			for(j=0; j<num_Incomes; j++){
				land_parcels[r][c].output_rel_income[j] = 0.0;
			}
			for(j=0; j<Onum_jobs; j++){
				land_parcels[r][c].output_rel_employment[j] = 0.0;
			}
			for(j=0; j<Onum_families; j++){
				land_parcels[r][c].output_rel_family_type[j] = 0.0;
			}
			for(j=0; j<Onum_uses; j++){
				land_parcels[r][c].output_rel_use[j] = 0.0;
			}
            
			// Calculate new values
			// First income and neighbourhood maps
			for(j=0; j<land_parcels[r][c].num_houses; j++){
				if(land_parcels[r][c].Household[j].family_size > 0){
					base = land_parcels[r][c].Household[j].income;
					type = GetOutIncome(base);
					land_parcels[r][c].output_rel_income[type] += 1.0;
					Output_Avg_Income += land_parcels[r][c].Household[j].income;
					nincome += 1.0;
				}
                
				Output_Tot_Pop += land_parcels[r][c].Household[j].family_size;
                
				for(i=0; i<land_parcels[r][c].Household[j].family_size; i++){
					land_parcels[r][c].output_rel_family_type[Odensity_id] += 1.0;
					base = land_parcels[r][c].Household[j].People[i].age;
					type = GetPersonType(base);
					land_parcels[r][c].output_rel_family_type[type] += 1.0;
                    
					Output_rel_family_type[Odensity_id] += 1.0;
					Output_rel_family_type[type] += 1.0;
					if(!i)
						nfamilies += 1.0;
                    
					type = GetOutJobType(land_parcels[r][c].Household[j].People[i].job_type);
                    
					if((type == Ouemplyed_id) || (type == Oed_id) || (type == Oretire_id)) {
						land_parcels[r][c].output_rel_employment[type] += 1.0;
						Output_rel_employment[type] += 1.0;
						njobs += 1.0;
					}
				}
			}
			nh = (double)(land_parcels[r][c].num_houses);
			for(j=0; j<num_Incomes; j++){
				land_parcels[r][c].output_rel_income[j] /= (nh + small_num);
			}
            
			// Then employment map
			for(j=0; j<land_parcels[r][c].num_business; j++){
				type = GetOutJobType(land_parcels[r][c].Businesses[j].industry_type);
				land_parcels[r][c].output_rel_employment[type] += land_parcels[r][c].Businesses[j].employees / (km2_per_parcel);
                
				Output_rel_employment[type] += land_parcels[r][c].Businesses[j].employees;
				njobs += land_parcels[r][c].Businesses[j].employees;
                
				//printf("Time: %f %s counting %f employees from job type %d\n", subjective_time, name, land_parcels[r][c].Businesses[j].employees, type);
			}
            
			// Finally landuse map
			for(j=0; j<num_Landuse; j++){
				type = GetLandType(j);
				land_parcels[r][c].output_rel_use[type] += land_parcels[r][c].land_use[j] * LandUses[j].units_needed / (nupp + small_num);
                
				Output_rel_use[type] += land_parcels[r][c].land_use[j] * LandUses[j].units_needed;
				nuses += land_parcels[r][c].land_use[j] * LandUses[j].units_needed;
                
				//printf("Time: %f %s counting %d units of land type type %d (use: %d, units_needed: %d)\n", subjective_time, name, land_parcels[r][c].land_use[j] * LandUses[j].units_needed, type, land_parcels[r][c].land_use[j], LandUses[j].units_needed);
			}
            
			for(j=0; j<land_parcels[r][c].num_buildings; j++){
				type = land_parcels[r][c].Buildings[j].type;
				NumAccommodation[type] += 1.0;
			}
		}
	}
    
	// Finalise overall output statistics
	Output_Avg_Income /= nincome;
	Output_rel_family_type[Odensity_id] /= nfamilies;
	for(j=0; j<Onum_jobs; j++){
		Output_rel_employment[j] /= njobs;
	}
	for(j=0; j<Onum_uses; j++){
		Output_rel_use[j] /= nuses;
	}
    
	// Also add movers to the total population
	for(i=0; i<num_Movers; i++){
		if(!Movers[i].new_to_this){ // Those already counted in demographics should not be recounted here
			Output_Tot_Pop += 1.0;
			type = Movers[i].job_type;
			if((type > schoolchild_id) && (type < homeduties_id))
				Sectors[type].tot_skilled += 1.0;
            
			// Update age distribution
			decade = floor(Movers[i].age/10);
			if(decade > max_decade-1)
				decade = max_decade-1;
			type = Movers[i].sex;
			output_cum_age_distrib[decade][type] += 1.0;
            
		}
		base = Movers[i].age;
		type = GetPersonType(base);
		Output_rel_family_type[type] += 1.0;
        
		Movers[i].new_to_this = 0; // Reset for the next chance
	}
    
	return;
}

int Urban::GetOutIncome(double base)
{
	int type = med_id;
	if(base < IncomeThreshold[med_id])
		type = low_id;
	else if(base > IncomeThreshold[high_id])
		type = high_id;
    
	return type;
}

int Urban::GetOutJobType(int type)
{
	switch(type){
        case unemployed_id:
        case homeduties_id:
            return Ouemplyed_id;
        case child_id:
        case schoolchild_id:
            return Oed_id;
        case retired_id:
            return Oretire_id;
        case tourism_op_id:
            return Oretail_id;
        case horticulture_id:
        case construction_id:
        case industry_id:
        case warehousing_id:
            return Oindust_id;
        case sales_id:
        case office_id:
            return Oretail_id;
        case pubicservice_id:
        case medical_id:
        case police_id:
            return Oservice_id;
        case rigcrew_id:
            return Oindust_id;
        default:
            return -1;
            //fatal(1,"No such job type (%d) defined for %s", type, name);
            break;
	}
	return -1;
}

int Urban::GetPersonType(int base)
{
    
	//printf("Doing person of age %d vs age_retirment: %d, age_mature: %d\n", base, age_retirement, age_mature);
    
	if(base >= age_retirement) {
		return Ogeriatric_id;
	} else if(base >= age_mature) {
		return Omature_id;
	} else {
		return Ochild_id;
	}
    
	return -1;
}

int Urban::GetLandType(int base)
{
	switch(base){
        case road_id:
        case highway_id:
        case airport_id:
        case public_transit_id:
        case dump_id:
        case sport_id:
        case school_id:
        case hospital_id:
        case waterpipes_id:
        case electriclines_id:
        case sewagepipes_id:
            return Oinfrast_use_id;
        case pond_id:
        case park_id:
        case pasture_id:
        case arable_id:
        case agricult_id:
        case forest_id:
        case wetlands_id:
        case bare_ground_id:
            return Onat_use_id;
        case residential_dense_id:
        case residential_med_id:
        case suburban_id:
        case sparse_id:
            return Ores_use_id;
        case port_id:
        case mine_id:
        case commerical_id:
        case retail_id:
        case service_id:
            return Ocomm_use_id;
        case vacant_id:
            return Ovac_id;
        case construction_site_id:
            return Oconstruct_id;
        default:
            fatal(1,"No such land use type");
            return-1;
	}
    
	return -1;
}

int Urban::GetInHab(int type, int units)
{
	int ia = -1;
	int available = 0;
	double ans = -1.0;
	double size = 0.0;
	double rel_pressure = 0.0;
	double step1 = 0.0;
	double unt = (double)(units);
    
	switch(type){
            // housing and residential types
        case house_id:
            size = (double)(max_Family_Size - 2);
            ans = 2.0 + kernel->urnd() * size;
            break;
        case caravan_id:
        case rental_id:
            // As camp sites and real estate agents often find tourists are
            // better customers so keep the prices too high for families
            // Check to see if can even get in
            
            // Compare tourism demand and local demand to see general availability
            if(tot_visitors > 0.0)
                rel_pressure = 	tot_pop / tot_visitors;
            else
                rel_pressure = 1.0;
            if(rel_pressure < local_use_rate)
                rel_pressure = local_use_rate;
            step1 = kernel->urnd();
            available = 0;
            if(step1 < rel_pressure)
                available = 1;
            if(available){
                size = (double)(max_Family_Size - 2);
                ans = 2.0 + kernel->urnd() * size;
            } else
                ans = 0.0;  // As tourists get there first
            break;
        case villas_id:
        case flats_id:
            ans = 1.0 + kernel->urnd() * 2.0;
            break;
        case camp_id:
            size = (double)(max_Family_Size);
            ans = kernel->urnd() * size;
            if(ans < 1.0)	// As any camp will have at least one bed
                ans = 1.0;
            break;
        case backpackers_id:
            size = (unt * ((km2_per_parcel * 1000000) / num_units_per_parcel)) / area_per_bed;
            // Backpackers more likely to have itinerant workers living in them than a hotel does
            size *= (3.0 * local_use_rate);
            ans = floor(size+0.5);
            break;
        case hotel_id:
        case resort_id:
            size = (unt *((km2_per_parcel * 1000000) / num_units_per_parcel)) / area_per_bed;
            // However hotels aren't going to let locals use up more than a percentage of the rooms
            size *= local_use_rate;
            ans = floor(size+0.5); // If this happens to be zero then them's the breaks
            break;
            // commercial building types
        case industrial_id:
        case warehouse_id:
        case shop_id:
        case officeblock_id:
        case other_id:
            ans = 0.0; // Not allowing people to sleep in their offices (for now)
            break;
        case none_id:
            ans = 0.0;
            break;
        default:
            fatal(1,"No such building type %d", type);
            break;
	}
    
	ia = (int)(ans);
    
	if(ia < 0)
		ia = 0;
    
	return ia;
}

int Urban::GetLandUse(int htype, int r, int c){
	// Converting from housing type to appropriate land use type
	int ans  = -1;
	int i = 0, j = 0;
	double tot_used = 0.0;
	double check_value = 0.0;
	double current_value = 0.0;
	double scalar = 1.0;
	double weighting = 1.0;
    
	switch(htype){
        case villas_id:
        case flats_id:
        case backpackers_id:
        case hotel_id:
            // Cases where more likely to be medium to high density
            weighting = 2.0;
            break;
        default:
            // All other cases
            weighting = 1.0;
            break;
	}
    
	switch(htype){
        case villas_id:
        case flats_id:
        case backpackers_id:
        case hotel_id:
        case house_id:
        case camp_id:
        case caravan_id:
        case resort_id:
        case rental_id:
            ans = sparse_id; // Just in case
            tot_used = 0.0;
            for(i = residential_dense_id; i<commerical_id; i++){
                scalar = (double)(land_parcels[r][c].land_use[i]);
                if((i == residential_dense_id) ||  (i == residential_med_id))
                    scalar *= weighting;
                tot_used += scalar;
            }
            if(!tot_used)
                return sparse_id;  // As nothing else there yet
            
            // In all other cases pro-rata the chance of each land type
            for(i = residential_dense_id; i<commerical_id; i++){
                j = i - residential_dense_id;
                scalar = (double)(land_parcels[r][c].land_use[i]);
                if((i == residential_dense_id) ||  (i == residential_med_id))
                    scalar *= weighting;
                tot_avail_land[j] = scalar / tot_used;
            }
            check_value = kernel->urnd();
            
            current_value  = 0.0;
            for(j=0; j<(commerical_id - residential_dense_id); j++){
                current_value += tot_avail_land[j];
                if(check_value < current_value){
                    ans = j + residential_dense_id;
                    break;
                }
            }
            return ans;
        case industrial_id:
        case warehouse_id:
        case other_id:
            // Commercial bnuildings
            return commerical_id;
        case shop_id:
            // Retail buildings
            return retail_id;
        case officeblock_id:
            // Service and office blocks
            return service_id;
        case none_id:
            // Vacant land
            return vacant_id;
        default:
            return -1;
	}
}

/*---------------------------------------------------- Write output ------------------------------------------------------------*/
int Urban::init_netcdf(char *name){
	int r, c;
	char *buf = (char*) Calloc(1,1024);
	double tempX, tempY;
	char *netcdfFileName;
	double *lats, *lons;
	double z = 1;	/* depth is 1.0 - dummy value. */
	CS *cordSystem = LoadStdProjection( "ll" );
	if (!buf)
		abort();
    
	lats = (double *)Malloc(rows * sizeof(double));
	lons = (double *)Malloc(cols * sizeof(double));
    
	/* Build the output filename */
	netcdfFileName = (char*)Calloc(1,strlen(name)+4);
	if ( !netcdfFileName ){
		fprintf(stderr, "Urban::init_netcdf failed to allocate memory for the netcdf file name\n");
		abort();
	}
    
	/* Build the filename */
	sprintf(netcdfFileName, "%s.nc", name);
	gridNetCDF = new GridNetCDF(netcdfFileName, rows, cols, netcdf_output_ll);
    
	/* Add the grid values  - lons */
	for(r=0;r<rows;r++ ) {
		for(c=0;c<cols;c++ ) {
			ij2xy(c, r, &lons[c], &lats[r]);
		}
	}
    
	/*
	 * If we are producing a netcdf file containing lat lon values then project the model space data
	 * We don't need to find the lat and lon values of each grid cell, just the values in the first row and the first column.
	 */
	if(netcdf_output_ll){
		r = 1;
		for(c=0;c<cols;c++ ) {
			tempX = lons[c];
			tempY = lats[r];
			m2d(cordSystem, &tempX, &tempY, &z, 1);
			lons[c] = tempX;
		}
        
		c = 1;
		for(r=0;r<rows;r++ ) {
			tempX = lons[c];
			tempY = lats[r];
			m2d(cordSystem, &tempX, &tempY, &z, 1);
			lats[r] = tempY;
		}
	}
    
	/* Now we have built the lat and lon arrays pass them to the netcdf class for writing out to the
	 * netcdf output file.
	 */
	gridNetCDF->AddLatitudeRecord(lats);
	gridNetCDF->AddLongitudeRecord(lons);
    
	/* Build the variable names and add them to the netcdf output file */
	sprintf(buf, "Rel_low_income");
	gridNetCDF->AddVariable((char *)buf, (char *)"Dollars", (char *)"Proportion");
	sprintf(buf, "Rel_med_income");
	gridNetCDF->AddVariable((char *)buf, (char *)"Dollars", (char *)"Proportion");
	sprintf(buf, "Rel_high_income");
	gridNetCDF->AddVariable((char *)buf, (char *)"Dollars", (char *)"Proportion");
	sprintf(buf, "Rel_Unemployed");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_InEd");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Retired");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_InRetail");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_InIndust");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_InServices");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Child");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Mature");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Aged");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Density");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_ResidentialUse");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_IndustUse");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_CommercialUse");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Infrastructure");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_GreenSpace");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Construction");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
	sprintf(buf, "Rel_Vacant");
	gridNetCDF->AddVariable((char *)buf, (char *)"Pcnt", (char *)"Proportion");
    
	/* Cleanup */
	Free(lats);
	Free(lons);
	Free(netcdfFileName);
	Free(buf);
	delete cordSystem;
    
	return 0;
}

void Urban::dump_to_netcdf(char *name, double t)
{
	int r, c;
	double **LowIncomeValues;
	double **MedIncomeValues;
	double **HighIncomeValues;
	double **UnEmployValues;
	double **EducatValues;
	double **RetireValues;
	double **RetailValues;
	double **IndustValues;
	double **ServiceValues;
	double **ChildValues;
	double **MatureValues;
	double **AgedValues;
	double **DensityValues;
	double **ResidUseValues;
	double **IndustUseValues;
	double **CommercialUseValues;
	double **InfrastUseValues;
	double **NatUseValues;
	double **ConstructUseValues;
	double **VacantUseValues;
	long time = Times::Time2LL(subjective_time);
	char *buf = (char*) Calloc(1,1024);
	if(!buf)
		abort();
    
	gridNetCDF->TrimDim(rows, cols);
	/* Allocate a temporary grid that we can use the isLand flag to set -999 where there is no data */
	LowIncomeValues = GridBenthic::malloc2d( rows, cols, -1 );
	MedIncomeValues = GridBenthic::malloc2d( rows, cols, -1 );
	HighIncomeValues = GridBenthic::malloc2d( rows, cols, -1 );
	UnEmployValues = GridBenthic::malloc2d( rows, cols, -1 );
	EducatValues = GridBenthic::malloc2d( rows, cols, -1 );
	RetireValues = GridBenthic::malloc2d( rows, cols, -1 );
	RetailValues = GridBenthic::malloc2d( rows, cols, -1 );
	IndustValues = GridBenthic::malloc2d( rows, cols, -1 );
	ServiceValues = GridBenthic::malloc2d( rows, cols, -1 );
	ChildValues = GridBenthic::malloc2d( rows, cols, -1 );
	MatureValues = GridBenthic::malloc2d( rows, cols, -1 );
	AgedValues = GridBenthic::malloc2d( rows, cols, -1 );
	DensityValues = GridBenthic::malloc2d( rows, cols, -1 );
	ResidUseValues = GridBenthic::malloc2d( rows, cols, -1 );
	IndustUseValues = GridBenthic::malloc2d( rows, cols, -1 );
	CommercialUseValues = GridBenthic::malloc2d( rows, cols, -1 );
	InfrastUseValues = GridBenthic::malloc2d( rows, cols, -1 );
	NatUseValues = GridBenthic::malloc2d( rows, cols, -1 );
	ConstructUseValues = GridBenthic::malloc2d( rows, cols, -1 );
	VacantUseValues = GridBenthic::malloc2d( rows, cols, -1 );
    
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			LowIncomeValues[r][c] = land_parcels[r][c].output_rel_income[low_id];
			MedIncomeValues[r][c] = land_parcels[r][c].output_rel_income[med_id];
			HighIncomeValues[r][c] = land_parcels[r][c].output_rel_income[high_id];
			UnEmployValues[r][c] = land_parcels[r][c].output_rel_employment[Ouemplyed_id];
			EducatValues[r][c] = land_parcels[r][c].output_rel_employment[Oed_id];
			RetireValues[r][c] = land_parcels[r][c].output_rel_employment[Oretire_id];
			RetailValues[r][c] = land_parcels[r][c].output_rel_employment[Oretail_id];
			IndustValues[r][c] = land_parcels[r][c].output_rel_employment[Oindust_id];
			ServiceValues[r][c] = land_parcels[r][c].output_rel_employment[Oservice_id];
			ChildValues[r][c] = land_parcels[r][c].output_rel_family_type[Ochild_id];
			MatureValues[r][c] = land_parcels[r][c].output_rel_family_type[Omature_id];
			AgedValues[r][c] = land_parcels[r][c].output_rel_family_type[Ogeriatric_id];
			DensityValues[r][c] = land_parcels[r][c].output_rel_family_type[Odensity_id];
			ResidUseValues[r][c] = land_parcels[r][c].output_rel_use[Ores_use_id];
			IndustUseValues[r][c] = land_parcels[r][c].output_rel_use[Oindust_use_id];
			CommercialUseValues[r][c] = land_parcels[r][c].output_rel_use[Ocomm_use_id];
			InfrastUseValues[r][c] = land_parcels[r][c].output_rel_use[Oinfrast_use_id];
			NatUseValues[r][c] = land_parcels[r][c].output_rel_use[Onat_use_id];
			ConstructUseValues[r][c] = land_parcels[r][c].output_rel_use[Oconstruct_id];
			VacantUseValues[r][c] = land_parcels[r][c].output_rel_use[Ovac_id];
		}
	}
    
	/* Now dump the data to the netcdf file - building the variable names and adding them to the netcdf output file */
	gridNetCDF->AddTimeRecord(time);
	sprintf(buf, "Rel_low_income");
	gridNetCDF->AddRecord(buf, LowIncomeValues);
	sprintf(buf, "Rel_med_income");
	gridNetCDF->AddRecord(buf, MedIncomeValues);
	sprintf(buf, "Rel_high_income");
	gridNetCDF->AddRecord(buf, HighIncomeValues);
	sprintf(buf, "Rel_Unemployed");
	gridNetCDF->AddRecord(buf, UnEmployValues);
	sprintf(buf, "Rel_InEd");
	gridNetCDF->AddRecord(buf, EducatValues);
	sprintf(buf, "Rel_Retired");
	gridNetCDF->AddRecord(buf, RetireValues);
	sprintf(buf, "Rel_InRetail");
	gridNetCDF->AddRecord(buf, RetailValues);
	sprintf(buf, "Rel_InIndust");
	gridNetCDF->AddRecord(buf, IndustValues);
	sprintf(buf, "Rel_InServices");
	gridNetCDF->AddRecord(buf, ServiceValues);
	sprintf(buf, "Rel_Child");
	gridNetCDF->AddRecord(buf, ChildValues);
	sprintf(buf, "Rel_Mature");
	gridNetCDF->AddRecord(buf, MatureValues);
	sprintf(buf, "Rel_Aged");
	gridNetCDF->AddRecord(buf, AgedValues);
	sprintf(buf, "Rel_Density");
	gridNetCDF->AddRecord(buf, DensityValues);
	sprintf(buf, "Rel_ResidentialUse");
	gridNetCDF->AddRecord(buf, ResidUseValues);
	sprintf(buf, "Rel_IndustUse");
	gridNetCDF->AddRecord(buf, IndustUseValues);
	sprintf(buf, "Rel_CommercialUse");
	gridNetCDF->AddRecord(buf, CommercialUseValues);
	sprintf(buf, "Rel_Infrastructure");
	gridNetCDF->AddRecord(buf, InfrastUseValues);
	sprintf(buf, "Rel_GreenSpace");
	gridNetCDF->AddRecord(buf, NatUseValues);
	sprintf(buf, "Rel_Construction");
	gridNetCDF->AddRecord(buf, ConstructUseValues);
	sprintf(buf, "Rel_Vacant");
	gridNetCDF->AddRecord(buf, VacantUseValues);
    
	/* Clean up */
	GridBenthic::free2d(LowIncomeValues, rows);
	GridBenthic::free2d(MedIncomeValues, rows);
	GridBenthic::free2d(HighIncomeValues, rows);
	GridBenthic::free2d(UnEmployValues, rows);
	GridBenthic::free2d(EducatValues, rows);
	GridBenthic::free2d(RetireValues, rows);
	GridBenthic::free2d(RetailValues, rows);
	GridBenthic::free2d(IndustValues, rows);
	GridBenthic::free2d(ServiceValues, rows);
	GridBenthic::free2d(ChildValues, rows);
	GridBenthic::free2d(MatureValues, rows);
	GridBenthic::free2d(AgedValues, rows);
	GridBenthic::free2d(DensityValues, rows);
	GridBenthic::free2d(ResidUseValues, rows);
	GridBenthic::free2d(IndustUseValues, rows);
	GridBenthic::free2d(CommercialUseValues, rows);
	GridBenthic::free2d(InfrastUseValues, rows);
	GridBenthic::free2d(NatUseValues, rows);
	GridBenthic::free2d(ConstructUseValues, rows);
	GridBenthic::free2d(VacantUseValues, rows);
	Free(buf);
}

void Urban::dump2pt(char *filename, double t)
{
	int j = 0;
	FILE *fp = fopen(filename, "w");
	if (!fp) {
		fprintf(stderr, "Dump file failed\n");
		abort();
	}
	fprintf(fp, "PT\n");
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			// attributes
			fprintf(fp, "2 10\n");
			fprintf(fp, "time: %lld\n", Times::Time2LL(t));
			char *tstr = Times::Time2StrF(t);
			fprintf(fp, "date: %s\n", tstr);
			Free(tstr);
			fprintf(fp, "ix: %d\n", r * cols + c);
			fprintf(fp,"RelIncome: ");
			for(j=0; j<num_Incomes; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_income[j]);
			}
			fprintf(fp,"\nRelEmploy: ");
			for(j=0; j<Onum_jobs; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_employment[j]);
			}
			fprintf(fp,"\nRelFamilyType: ");
			for(j=0; j<Onum_families; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_family_type[j]);
			}
			fprintf(fp,"\nRelUseType: ");
			for(j=0; j<Onum_uses; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_use[j]);
			}
			fprintf(fp,"\n");
			fprintf(fp, "position: %14.6f,%14.6f,%14.6f\n", land_parcels[r][c].location.x, land_parcels[r][c].location.y, land_parcels[r][c].location.z);
			fprintf(fp, "area: %f\n", cellx * celly);
			// points
			fprintf(fp, "5\n");
			double x, y;
			ij2xy(c, r, &x, &y);
			fprintf(fp, "0 %14.6f %14.6f\n", x - cellx / 2.0, y - celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x - cellx / 2.0, y + celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x + cellx / 2.0, y + celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x + cellx / 2.0, y - celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x - cellx / 2.0, y - celly / 2.0);
			// blank vectors
			fprintf(fp, "0\n");
		}
	}
	fclose(fp);
}

// To represent disasters, but could potentially also include big developments
void Urban::influence_cell(urban_grid *ds, double iarea, double time, double duration, int cid, double intensity)
{
	/* As using hardwired expression don't need this
     #ifdef USE_NEW_INFLUENCE
     RCCalc *cc = Influence::GetICalc(cid);
     cc->SetVarRef("blast", ds->num_damaged);
     cc->SetVarRef("t", time);
     cc->SetVarRef("dt", duration);
     cc->SetVarRef("intensity", intensity);
     cc->SetVarRef("area", cellx * celly);
     cc->SetVarRef("footprint", iarea);
     cc->SetVarRef("x", ds->location.x);
     cc->SetVarRef("y", ds->location.y);
     cc->SetVarRef("z", ds->location.z);
     #else
     Influence::SetCalcVar("blast", ds->damage_total);
     Influence::SetCalcVar("t", time);
     Influence::SetCalcVar("dt", duration);
     Influence::SetCalcVar("intensity", intensity);
     Influence::SetCalcVar("area", cellx*celly);
     Influence::SetCalcVar("footprint", iarea);
     Influence::SetCalcVar("x", ds->location.x);
     Influence::SetCalcVar("y", ds->location.y);
     Influence::SetCalcVar("z", ds->location.z);
     #endif
     //int aid = Influence::GetAttributeNum(cid, "n");
     //double d = Influence::Evaluate(cid, aid, time, ds->location);
	 *
	 */
	ds->num_damaged += ((damage_per_category_coefft * exp(damage_per_category_exp * intensity)) * ds->num_buildings);
	ds->damage_intensity += intensity;
}

int Urban::setInfluence(double time, double duration, Polygon *area, double intensity, char *category, int culprit)
{
	int cid = Influence::GetCategoryID(category);
	if (cid < 0)
		return 1; // category is legitimately ignored
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			double x, y;
			ij2xy(c, r, &x, &y);
			//printf("test point (%f,%f)\n",x,y);
			R3 r3[4];
			r3[0] = R3(x - (cellx / 2), y - (celly / 2), 0.0);
			r3[1] = R3(x + (cellx / 2), y - (celly / 2), 0.0);
			r3[2] = R3(x + (cellx / 2), y + (celly / 2), 0.0);
			r3[3] = R3(x - (cellx / 2), y + (celly / 2), 0.0);
			Polygon *p = new Polygon(r3, 4);
			if (!p) {
				fprintf(stderr, "Invalid polygon\n");
				abort();
			}
			PolygonList *rc = p->Intersect2D(area);
			if (rc) {
				infrastruct_cache_dirty = 1; // need to update sediments
				double iarea = 0;
				for (int z = 0; z < rc->GetNumPolygons(); z++) {
					Polygon *q = rc->GetPolygon(z);
					double a = q->Area();
					if (!rc->IsHole(z))
						iarea += a;
					else
						iarea -= a;
				}
				assert(iarea <= cellx * celly);
				VERBOSE("SetInfluence", "iarea=%f", iarea);
				influence_cell(&land_parcels[r][c], iarea, time, duration, cid, intensity);
				delete rc;
			}
			delete p;
		}
	}
	return 1;
}

// Other Attribute handling stuff
double Urban::getShortTick(double)
{
	return default_dt;
}

/*- Output routines */

unsigned int UrbanColourMap(double d, double min, double max)
{
	typedef struct {
		double r, g, b, a;
	} RGBA;
	RGBA rgba[] = { { 0.0, 0.0, 0.0, 0.0 }, { 0.3, 0.0, 0.0, 0.5 }, { 0.4, 0.0, 0.0, 1.0 }, { 0.45, 0.0, 0.0, 1.0 }, { 0.504, 0.0, 0.0, 1.0 }, {
        0.53469, 0.0, 0.0, 1.0 }, { 0.56094, 0.0, 0.0, 1.0 }, { 0.5819, 0.0, 0.0, 1.0 }, { 0.61344, 0.0, 0.0, 1.0 }, { 0.64969, 0.0, 0.0, 1.0 },
        { 0.66594, 0.0, 0.0, 1.0 }, { 0.68219, 0.0, 0.0, 1.0 }, { 0.71844, 0.0, 0.0, 1.0 }, { 0.73469, 0.0, 0.0, 1.0 },
        { 0.74094, 0.0, 0.0, 1.0 }, { 0.76719, 0.0, 0.0, 1.0 }, { 0.77344, 0.0, 0.0, 1.0 }, { 0.79969, 0.0, 0.0, 1.0 },
        { 0.80594, 0.0, 0.0, 1.0 }, { 0.82219, 0.0, 0.0, 1.0 }, { 0.83844, 0.0, 0.0, 1.0 }, { 0.85469, 0.0, 0.0, 1.0 },
        { 0.87094, 0.0, 0.0, 1.0 }, { 0.88719, 0.0, 0.0, 1.0 }, { 0.90344, 0.0, 0.0, 1.0 }, { 0.91969, 0.0, 0.0, 1.0 },
        { 0.93594, 0.0, 0.0, 1.0 }, { 0.95125, 0.0, 0.0, 1.0 }, { 0.96750, 0.0, 0.0, 1.0 }, { 0.98375, 0.0, 0.0, 1.0 },
        { 0.99094, 0.0, 0.0, 1.0 }, { 0.99094, 0.011719, 0.0, 1.0 }, { 0.99094, 0.027344, 0.0, 1.0 }, { 0.99094, 0.042969, 0.0, 1.0 }, { 0.99094,
            0.062500, 0.0, 1.0 }, { 0.99094, 0.078125, 0.0, 1.0 }, { 0.99094, 0.093750, 0.0, 1.0 }, { 0.99094, 0.109375, 0.0, 1.0 }, {
                0.99094, 0.125000, 0.0, 1.0 }, { 0.99094, 0.140625, 0.0, 1.0 }, { 0.99094, 0.156250, 0.0, 1.0 }, { 0.99094, 0.171875, 0.0, 1.0 },
        { 0.99094, 0.187500, 0.0, 1.0 }, { 0.99094, 0.203125, 0.0, 1.0 }, { 0.99094, 0.218750, 0.0, 1.0 }, { 0.99094, 0.234375, 0.0, 1.0 }, {
            0.99094, 0.250000, 0.0, 1.0 }, { 0.99094, 0.265625, 0.0, 1.0 }, { 0.99094, 0.281250, 0.0, 1.0 }, { 0.99094, 0.296875, 0.0, 1.0 },
        { 0.99094, 0.312500, 0.0, 1.0 }, { 0.99094, 0.328125, 0.0, 1.0 }, { 0.99094, 0.343750, 0.0, 1.0 }, { 0.99094, 0.359375, 0.0, 1.0 }, {
            0.99094, 0.375000, 0.0, 1.0 }, { 0.99094, 0.390625, 0.0, 1.0 }, { 0.99094, 0.406250, 0.0, 1.0 }, { 0.99094, 0.421875, 0.0, 1.0 },
        { 0.99094, 0.437500, 0.0, 1.0 }, { 0.99094, 0.453125, 0.0, 1.0 }, { 0.99094, 0.464844, 0.0, 1.0 }, { 0.99094, 0.480469, 0.0, 1.0 }, {
            0.99094, 0.496094, 0.0, 1.0 }, { 0.99094, 0.511719, 0.0, 1.0 }, { 0.99094, 0.527344, 0.0, 1.0 }, { 0.99094, 0.542969, 0.0, 1.0 },
        { 0.99094, 0.558594, 0.0, 1.0 }, { 0.99094, 0.574219, 0.0, 1.0 }, { 0.99094, 0.589844, 0.0, 1.0 }, { 0.99094, 0.605469, 0.0, 1.0 }, {
            0.99094, 0.621094, 0.0, 1.0 }, { 0.99094, 0.636719, 0.0, 1.0 }, { 0.99094, 0.652344, 0.0, 1.0 }, { 0.99094, 0.667969, 0.0, 1.0 },
        { 0.99094, 0.683594, 0.0, 1.0 }, { 0.99094, 0.699219, 0.0, 1.0 }, { 0.99094, 0.714844, 0.0, 1.0 }, { 0.99094, 0.730469, 0.0, 1.0 }, {
            0.99094, 0.746094, 0.0, 1.0 }, { 0.99094, 0.761719, 0.0, 1.0 }, { 0.99094, 0.777344, 0.0, 1.0 }, { 0.99094, 0.792969, 0.0, 1.0 },
        { 0.99094, 0.808594, 0.0, 1.0 }, { 0.99094, 0.824219, 0.0, 1.0 }, { 0.99094, 0.839844, 0.0, 1.0 }, { 0.99094, 0.855469, 0.0, 1.0 }, {
            0.99094, 0.871094, 0.0, 1.0 }, { 0.99094, 0.886719, 0.0, 1.0 }, { 0.99094, 0.902344, 0.0, 1.0 }, { 0.99094, 0.917969, 0.0, 1.0 },
        { 0.99094, 0.933594, 0.0, 1.0 }, { 0.99094, 0.953125, 0.0, 1.0 }, { 0.99094, 0.968750, 0.0, 1.0 }, { 0.99094, 0.984375, 0.0, 1.0 }, {
            0.99094, 0.996094, 0.0, 1.0 }, { 0.99094, 0.996094, 0.011719, 1.0 }, { 0.99094, 0.996094, 0.027344, 1.0 }, { 0.99094, 0.996094,
                0.042969, 1.0 }, { 0.99094, 0.996094, 0.062500, 1.0 }, { 0.98375, 0.996094, 0.078125, 1.0 },
        { 0.96750, 0.996094, 0.093750, 1.0 }, { 0.95125, 0.996094, 0.109375, 1.0 }, { 0.93594, 0.996094, 0.125000, 1.0 }, { 0.91969, 0.996094,
            0.140625, 1.0 }, { 0.90344, 0.996094, 0.156250, 1.0 }, { 0.88719, 0.996094, 0.171875, 1.0 },
        { 0.87094, 0.996094, 0.187500, 1.0 }, { 0.85469, 0.996094, 0.203125, 1.0 }, { 0.83844, 0.996094, 0.218750, 1.0 }, { 0.824219, 0.996094,
            0.234375, 1.0 }, { 0.808594, 0.996094, 0.250000, 1.0 }, { 0.792969, 0.996094, 0.265625, 1.0 }, { 0.777344, 0.996094, 0.281250,
                1.0 }, { 0.761719, 0.996094, 0.296875, 1.0 }, { 0.746094, 0.996094, 0.312500, 1.0 }, { 0.730469, 0.996094, 0.328125, 1.0 }, {
	                0.714844, 0.996094, 0.343750, 1.0 }, { 0.699219, 0.996094, 0.359375, 1.0 }, { 0.683594, 0.996094, 0.375000, 1.0 }, { 0.667969,
                        0.996094, 0.390625, 1.0 }, { 0.652344, 0.996094, 0.406250, 1.0 }, { 0.636719, 0.996094, 0.421875, 1.0 }, { 0.621094, 0.996094,
                            0.437500, 1.0 }, { 0.605469, 0.996094, 0.453125, 1.0 }, { 0.589844, 0.996094, 0.464844, 1.0 }, { 0.574219, 0.996094, 0.480469,
                                1.0 }, { 0.558594, 0.996094, 0.496094, 1.0 }, { 0.542969, 0.996094, 0.511719, 1.0 }, { 0.527344, 0.996094, 0.527344, 1.0 }, {
                                    0.511719, 0.996094, 0.542969, 1.0 }, { 0.496094, 0.996094, 0.558594, 1.0 }, { 0.480469, 0.996094, 0.574219, 1.0 }, { 0.464844,
                                        0.996094, 0.589844, 1.0 }, { 0.453125, 0.996094, 0.605469, 1.0 }, { 0.437500, 0.996094, 0.621094, 1.0 }, { 0.421875, 0.996094,
                                            0.636719, 1.0 }, { 0.406250, 0.996094, 0.652344, 1.0 }, { 0.390625, 0.996094, 0.667969, 1.0 }, { 0.375000, 0.996094, 0.683594,
                                                1.0 }, { 0.359375, 0.996094, 0.699219, 1.0 }, { 0.343750, 0.996094, 0.714844, 1.0 }, { 0.328125, 0.996094, 0.730469, 1.0 }, {
                                                    0.312500, 0.996094, 0.746094, 1.0 }, { 0.296875, 0.996094, 0.761719, 1.0 }, { 0.281250, 0.996094, 0.777344, 1.0 }, { 0.265625,
                                                        0.996094, 0.792969, 1.0 }, { 0.250000, 0.996094, 0.808594, 1.0 }, { 0.234375, 0.996094, 0.824219, 1.0 }, { 0.218750, 0.996094,
                                                            0.839844, 1.0 }, { 0.203125, 0.996094, 0.855469, 1.0 }, { 0.187500, 0.996094, 0.871094, 1.0 }, { 0.171875, 0.996094, 0.886719,
                                                                1.0 }, { 0.156250, 0.996094, 0.902344, 1.0 }, { 0.140625, 0.996094, 0.917969, 1.0 }, { 0.125000, 0.996094, 0.933594, 1.0 }, {
                                                                    0.109375, 0.996094, 0.953125, 1.0 }, { 0.093750, 0.996094, 0.968750, 1.0 }, { 0.078125, 0.996094, 0.984375, 1.0 }, { 0.062500,
                                                                        0.996094, 0.996094, 1.0 }, { 0.042969, 0.996094, 0.996094, 1.0 }, { 0.027344, 0.996094, 0.996094, 1.0 }, { 0.011719, 0.996094,
                                                                            0.996094, 1.0 }, { 0.0, 0.996094, 0.996094, 1.0 }, { 0.0, 0.984375, 0.996094, 1.0 }, { 0.0, 0.968750, 0.996094, 1.0 }, { 0.0,
                                                                                0.953125, 0.996094, 1.0 }, { 0.0, 0.933594, 0.996094, 1.0 }, { 0.0, 0.917969, 0.996094, 1.0 }, { 0.0, 0.902344, 0.996094, 1.0 },
        { 0.0, 0.886719, 0.996094, 1.0 }, { 0.0, 0.871094, 0.996094, 1.0 }, { 0.0, 0.855469, 0.996094, 1.0 }, { 0.0, 0.839844, 0.996094, 1.0 }, {
            0.0, 0.824219, 0.996094, 1.0 }, { 0.0, 0.808594, 0.996094, 1.0 }, { 0.0, 0.792969, 0.996094, 1.0 }, { 0.0, 0.777344, 0.996094,
                1.0 }, { 0.0, 0.761719, 0.996094, 1.0 }, { 0.0, 0.746094, 0.996094, 1.0 }, { 0.0, 0.730469, 0.996094, 1.0 }, { 0.0, 0.714844,
	                0.996094, 1.0 }, { 0.0, 0.699219, 0.996094, 1.0 }, { 0.0, 0.683594, 0.996094, 1.0 }, { 0.0, 0.667969, 0.996094, 1.0 }, { 0.0,
                        0.652344, 0.996094, 1.0 }, { 0.0, 0.636719, 0.996094, 1.0 }, { 0.0, 0.621094, 0.996094, 1.0 }, { 0.0, 0.605469, 0.996094, 1.0 },
        { 0.0, 0.589844, 0.996094, 1.0 }, { 0.0, 0.574219, 0.996094, 1.0 }, { 0.0, 0.558594, 0.996094, 1.0 }, { 0.0, 0.542969, 0.996094, 1.0 }, {
            0.0, 0.527344, 0.996094, 1.0 }, { 0.0, 0.511719, 0.996094, 1.0 }, { 0.0, 0.496094, 0.996094, 1.0 }, { 0.0, 0.480469, 0.996094,
                1.0 }, { 0.0, 0.464844, 0.996094, 1.0 }, { 0.0, 0.453125, 0.996094, 1.0 }, { 0.0, 0.437500, 0.996094, 1.0 }, { 0.0, 0.421875,
	                0.996094, 1.0 }, { 0.0, 0.406250, 0.996094, 1.0 }, { 0.0, 0.390625, 0.996094, 1.0 }, { 0.0, 0.375000, 0.996094, 1.0 }, { 0.0,
                        0.359375, 0.996094, 1.0 }, { 0.0, 0.343750, 0.996094, 1.0 }, { 0.0, 0.328125, 0.996094, 1.0 }, { 0.0, 0.312500, 0.996094, 1.0 },
        { 0.0, 0.296875, 0.996094, 1.0 }, { 0.0, 0.281250, 0.996094, 1.0 }, { 0.0, 0.265625, 0.996094, 1.0 }, { 0.0, 0.250000, 0.996094, 1.0 }, {
            0.0, 0.234375, 0.996094, 1.0 }, { 0.0, 0.218750, 0.996094, 1.0 }, { 0.0, 0.203125, 0.996094, 1.0 }, { 0.0, 0.187500, 0.996094,
                1.0 }, { 0.0, 0.171875, 0.996094, 1.0 }, { 0.0, 0.156250, 0.996094, 1.0 }, { 0.0, 0.140625, 0.996094, 1.0 }, { 0.0, 0.125000,
	                0.996094, 1.0 }, { 0.0, 0.109375, 0.996094, 1.0 }, { 0.0, 0.093750, 0.996094, 1.0 }, { 0.0, 0.078125, 0.996094, 1.0 }, { 0.0,
                        0.062500, 0.996094, 1.0 }, { 0.0, 0.042969, 0.996094, 1.0 }, { 0.0, 0.027344, 0.996094, 1.0 }, { 0.0, 0.011719, 0.996094, 1.0 },
        { 0.0, 0.0, 0.996094, 1.0 }, { 0.0, 0.0, 0.984375, 1.0 }, { 0.0, 0.0, 0.968750, 1.0 }, { 0.0, 0.0, 0.953125, 1.0 }, { 0.0, 0.0, 0.933594,
            1.0 }, { 0.0, 0.0, 0.917969, 1.0 }, { 0.0, 0.0, 0.902344, 1.0 }, { 0.0, 0.0, 0.886719, 1.0 }, { 0.0, 0.0, 0.871094, 1.0 }, { 0.0,
                0.0, 0.855469, 1.0 }, { 0.0, 0.0, 0.839844, 1.0 }, { 0.0, 0.0, 0.824219, 1.0 }, { 0.0, 0.0, 0.808594, 1.0 }, { 0.0, 0.0,
	                0.792969, 1.0 }, { 0.0, 0.0, 0.777344, 1.0 }, { 0.0, 0.0, 0.761719, 1.0 }, { 0.0, 0.0, 0.746094, 1.0 },
        { 0.0, 0.0, 0.730469, 1.0 }, { 0.0, 0.0, 0.714844, 1.0 }, { 0.0, 0.0, 0.689219, 1.0 }, { 0.0, 0.0, 0.663594, 1.0 }, { 0.0, 0.0, 0.647969,
            1.0 }, { 0.0, 0.0, 0.612344, 1.0 }, { 0.0, 0.0, 0.606719, 1.0 }, { 0.0, 0.0, 0.581094, 1.0 }, { 0.0, 0.0, 0.565469, 1.0 }, { 0.0,
                0.0, 0.54044, 1.0 }, { 0.0, 0.0, 0.5, 1.0 }, { 0.0, 0.0, 0.45, 1.0 }, { 0.0, 0.0, 0.4, 1.0 }, { 0.0, 0.0, 0.35, 1.0 }, { 0.0,
	                0.0, 0.3, 1.0 } };
    
	unsigned int colour = 0;
	unsigned int r, g, b, a;
	int ix = (d - min) / (max - min) * 256;
	if (ix > 255)
		ix = 255;
	else if (ix < 0)
		ix = 0;
    
	r = rgba[ix].r * 255;
	g = rgba[ix].g * 255;
	b = rgba[ix].b * 255;
	a = rgba[ix].a * 255;
	colour = (r << 24) | (g << 16) | (b << 8) | a;
	return colour;
}

/*--    void Urban::dump2pt(FILE *fp, char *name, double t)  */

FILE *Urban::dump2pt(FILE *fp, char *name, double t)
{
	int j = 0;
	char filename[2048];
	char *str = Times::Time2StrF(t);
	snprintf(filename, 2048, "%s-%s.pt", name, str);
	Free(str);
    
	if (!fp) {
		fp = fopen(filename, "w");
		if (!fp) {
			fprintf(stderr, "No file for pt dump\n");
			abort();
		}
        
		fprintf(fp, "PT\n");
	}
    
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			// attributes
			fprintf(fp, "2 11\n");
			fprintf(fp, "time: %lld\n", Times::Time2LL(t));
			char *tstr = Times::Time2StrF(t);
			fprintf(fp, "date: %s\n", tstr);
			Free(tstr);
			fprintf(fp, "rgba: 0x%08x\n", UrbanColourMap(land_parcels[r][c].num_inhabitants, 0.0, 1.0));
			fprintf(fp, "ix: %d\n", r * cols + c);
			fprintf(fp,"RelIncome: ");
			for(j=0; j<num_Incomes; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_income[j]);
			}
			fprintf(fp,"\nRelEmploy: ");
			for(j=0; j<Onum_jobs; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_employment[j]);
			}
			fprintf(fp,"\nRelFamilyType: ");
			for(j=0; j<Onum_families; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_family_type[j]);
			}
			fprintf(fp,"\nRelUseType: ");
			for(j=0; j<Onum_uses; j++){
				fprintf(fp, "%f ", land_parcels[r][c].output_rel_use[j]);
			}
			fprintf(fp,"\n");
			fprintf(fp, "position: %14.6f,%14.6f,%14.6f\n", land_parcels[r][c].location.x, land_parcels[r][c].location.y, land_parcels[r][c].location.z);
			fprintf(fp, "area: %f\n", cellx * celly);
			// points
			fprintf(fp, "5\n");
			double x, y;
			ij2xy(c, r, &x, &y);
			fprintf(fp, "0 %14.6f %14.6f\n", x - cellx / 2.0, y - celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x - cellx / 2.0, y + celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x + cellx / 2.0, y + celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x + cellx / 2.0, y - celly / 2.0);
			fprintf(fp, "0 %14.6f %14.6f\n", x - cellx / 2.0, y - celly / 2.0);
			// blank vectors
			fprintf(fp, "0\n");
		}
	}
	//fclose(fp);
	return fp;
}

/*--    void Urban::dump2pt(FILE *fp, char *name, double t)  */

void Urban::dump_image(char *name, double t, int mode)
{
	double tot_build = 0.0;
	int lngth = 0;
	//	int na = 0;
	//	const int suppress_losers = 1;
	char filename[2048];
	FILE *fp = 0;
	int r, c, j;
	char writebuffer[81];
	double colour1, colour2 = 0.0;
    
	colour1 = 0.0;
	colour2 = 1.0;
    
	if (mode < 0)
		return;
	assert(mode < 6);
    
	const char ext[6][4] = { "pgm", "pgm", "ppm", "ppm", "pfm", "pfm" };
	const char MAGIC[6][3] = { "P2", // pgm ascii
        "P5", // pgm raw
        "P3", // ppm ascii
        "P6", // ppm raw
        "F2", // pfm ascii
        "F5" // pfm raw
    };
    
	char *str = Times::Time2StrF(t);
	sprintf(filename, "%s-%s.%s", name, str, ext[mode]);
	Free(str);
    
	fp = fopen(filename, "w");
	if (!fp) {
		fprintf(stderr, "No image file\n");
		abort();
	}
    
	double mini = 0, maxi = -DBL_MAX;
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
			tot_build = 0.0;
			for(j=Oindust_use_id; j<Onat_use_id; j++){
				tot_build += land_parcels[r][c].output_rel_use[j];
			}
            
			if (tot_build > maxi)
				maxi = tot_build;
		}
	}
    
	fprintf(fp, "%s\n", MAGIC[mode]);
	fprintf(fp, "%d %d\n", cols, rows);
	if (mode == 4 || mode == 5)
		fprintf(fp, "%g %g\n", mini, maxi);
	else
		fprintf(fp, "%d\n", 255); // Always scaled so that "white" is 100%
    
	int counter = 0;
	unsigned int P, RGB, B, G, R;
	char cB, cG, cR;
	double V;
    
	for (r = 0; r < rows; r++) {
		for (c = 0; c < cols; c++) {
            
			V = 0.0;
			for(j=Oindust_use_id; j<Onat_use_id; j++){
				V += land_parcels[r][c].output_rel_use[j];
			}
            
			if (V < 0) {
				warning("t: %e, %s r: %d, c: %d, V: %e\n", t, name, r, c, V);
				if (V < 0.0)
					V = 0.0;
			}
            
			if (counter > 0 && (mode & 0x01) == 0) {
				fwrite(" ", 1, 1, fp);
				counter++;
			}
			switch (mode) {
				case 0:
					lngth = sprintf(writebuffer, "%3d", (int) (V * 256));
					fwrite(writebuffer, 1, lngth, fp);
					counter += lngth;
					break;
                    
				case 1:
					P = (int) (V * 256);
					fwrite(&P, sizeof(P), 1, fp);
					counter += sizeof(P);
					counter = 0;
					break;
                    
				case 2:
					RGB = UrbanColourMap(V, colour1, colour2);
					B = (RGB >> 3* 8 ) & 0x0ff;
					G = (RGB >> 2* 8 ) & 0x0ff;
					R = (RGB >> 1* 8 ) & 0x0ff;
                    
					lngth = sprintf(writebuffer, "%3d %3d %3d", (int) B, (int) G, (int) R);
					fwrite(writebuffer, 1, lngth, fp);
					counter += lngth;
					break;
                    
				case 3:
					RGB = UrbanColourMap(V, colour1, colour2);
					cB = (RGB >> 3* 8 ) & 0x0ff;
					cG = (RGB >> 2* 8 ) & 0x0ff;
					cR = (RGB >> 1* 8 ) & 0x0ff;
                    
					fwrite(&B, sizeof(cB), 1, fp);
					counter += sizeof(cB);
                    
					fwrite(&G, sizeof(cG), 1, fp);
					counter += sizeof(cG);
                    
					fwrite(&R, sizeof(cR), 1, fp);
					counter += sizeof(cR);
                    
					counter = 0;
					break;
                    
				case 4:
					lngth = sprintf(writebuffer, "%3f", V);
					fwrite(writebuffer, 1, lngth, fp);
					counter += lngth;
					break;
				case 5:
					lngth = sprintf(writebuffer, "%3f", V);
					fwrite(&V, sizeof(V), 1, fp);
                    
					counter = 0;
					break;
			}
            
			if (counter >= 3 * 4 * 6 && (mode & 0x01) == 0) {
				fwrite("\n", 1, 1, fp);
				counter = 0;
			}
		}
	}
	fclose(fp);
}

/*--    void Urban::dump2tbl(FILE *fp, char *name, double t)  */

FILE *Urban::dump2tbl(FILE *fp, char *name, double t)
{
	int j = 0;
	//char filename[2048];
	char *filename = (char*)Malloc(strlen(name)+5);
	sprintf(filename, "%s.tbl", name);
    
	if (!fp) {
		fp = fopen(filename, "w");
		if (!fp) {
			fprintf(stderr, "No file for tbl dump\n");
			abort();
		}
        
		fprintf(fp, "TBL\n");
		fprintf(fp, "time date row col Rel_low_income Rel_med_income Rel_high_income ");
		fprintf(fp, "Rel_Unemployed Rel_InEd Rel_Retired Rel_InRetail Rel_InIndust Rel_InServices ");
		fprintf(fp, "Rel_Child Rel_Mature Rel_Aged Rel_Density ");
		fprintf(fp, "Rel_Residential Rel_IndustUse Rel_CommercialUse Rel_PublicInfrastruct Rel_Green Rel_Construction, Rel_Vacant\n");
		fprintf(fp, "T C F F F F F F F F F F F F F F F F F F F F F F\n");
	}
    
	for(int r=0; r<rows; r++){
		for(int c=0; c<cols; c++){
			fprintf(fp, "\%lld ", Times::Time2LL(t)); // Time
			char *tstr = Times::Time2StrF(t);
			fprintf(fp, "%s ", tstr); // Date
			Free(tstr);
			fprintf(fp,"%d %d ", r, c);
			for(j=0; j<num_Incomes; j++){
				fprintf(fp,"%f ", land_parcels[r][c].output_rel_income[j]);
			}
			for(j=0; j<Onum_jobs; j++){
				fprintf(fp,"%f ", land_parcels[r][c].output_rel_employment[j]);
			}
			for(j=0; j<Onum_families; j++){
				fprintf(fp,"%f ", land_parcels[r][c].output_rel_family_type[j]);
			}
			for(j=0; j<Onum_uses; j++){
				fprintf(fp,"%f ", land_parcels[r][c].output_rel_use[j]);
			}
			fprintf(fp,"\n");
		}
	}
    
	//fclose(fp);
	Free(filename);
	return fp;
}

/*--    void Urban::DumpSummary2tbl(FILE *fp, char *name, double t)  */

FILE *Urban::DumpSummary2tbl(FILE *fp, char *name, double t)
{
	int j = 0;
	int sid = 0;
	//char filename[2048];
	char *filename = (char*)Malloc(strlen(name)+5);
	sprintf(filename, "%s.tbl", name);
    
	if (!fp) {
		fp = fopen(filename, "w");
		if (!fp) {
			fprintf(stderr, "No file for tbl dump\n");
			abort();
		}
        
		fprintf(fp, "TBL\n");
		fprintf(fp, "Time Date ");
		fprintf(fp, "TotPop ");
		fprintf(fp, "TotSettled ");
		fprintf(fp, "TotFamiliesSettled ");
		fprintf(fp, "TotJobsPlaced ");
		fprintf(fp, "TotEmigrant ");
		fprintf(fp, "TotDiverted ");
		fprintf(fp, "TotImmigrant ");
		fprintf(fp, "TotImmigrantFamilies ");
		fprintf(fp, "TotVisitors ");
		fprintf(fp, "TotDivorces ");
		fprintf(fp, "TotFirstMoveOut ");
		fprintf(fp, "TotSpareBeds ");
		fprintf(fp, "TotBirths ");
		fprintf(fp, "TotChild TotMature TotAged AvgDensity ");
		fprintf(fp, "TotChildMort TotMatureMort TotAgedMort AvgIncome RemainVacancies TotVacancies TotMoving ");
		fprintf(fp, "PropUnemployed PropInEd PropRetired PropInRetail PropInIndust PropInServices ");
		fprintf(fp, "PropResidential PropIndustUse PropCommercialUse PropPublicInfrastruct PropGreen PropConstruct PropVacant");
		for(j=0; j<num_Sectors; j++){
			fprintf(fp, " %s-Workers", SectorNames[j]);
		}
		for(j=0; j<num_Sectors; j++){
			fprintf(fp, " %s-TotJobsAvail", SectorNames[j]);
		}
		fprintf(fp, "\n");
		fprintf(fp, "T C F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F F");
		for(j=0; j<num_Sectors; j++){
			fprintf(fp, " F F");
		}
		fprintf(fp, "\n");
	}
    
	fprintf(fp, "\%lld ", Times::Time2LL(t)); // Time
	char *tstr = Times::Time2StrF(t);
	fprintf(fp, "%s ", tstr); // Date
	Free(tstr);
	fprintf(fp,"%d ", Output_Tot_Pop);
	fprintf(fp,"%d ", num_settled);
	fprintf(fp,"%d ", tot_families_settled);
	fprintf(fp,"%d ", num_placed);
	fprintf(fp,"%d ", num_lost);
	fprintf(fp,"%d ", num_immlost);
	fprintf(fp,"%f ", tot_migrants);
	fprintf(fp,"%d ", tot_families_entering);
	fprintf(fp,"%f ", tot_visitors);
	fprintf(fp,"%d ", num_divorce);
	fprintf(fp,"%d ", num_fledge);
	fprintf(fp,"%d ", num_sparebeds);
	fprintf(fp,"%d ", Output_Tot_Births);
	for(j=0; j<Onum_families; j++){
		fprintf(fp,"%f ", Output_rel_family_type[j]);
	}
	for(j=0; j<Odensity_id; j++){
		fprintf(fp,"%f ", Output_rel_deaths[j]);
	}
    
	fprintf(fp,"%f %d %d %f ", Output_Avg_Income, vacancies_remain, max_vacancies_remain, Output_Moving);
	for(j=0; j<Onum_jobs; j++){
		fprintf(fp,"%f ", Output_rel_employment[j]);
	}
	for(j=0; j<Onum_uses; j++){
		fprintf(fp,"%f ", Output_rel_use[j]);
	}
	for(j=0; j<num_Sectors; j++){
		sid = Get_Sector_ID(SectorNames[j]);
		fprintf(fp,"%f ", Sectors[sid].tot_skilled);
	}
	for(j=0; j<num_Sectors; j++){
		sid = Get_Sector_ID(SectorNames[j]);
		fprintf(fp,"%f ", Sectors[sid].tot_jobs_avail);
	}
	fprintf(fp,"\n");
    
	// reinit some counters
	num_lost = 0;
	num_immlost = 0;
	num_divorce = 0;
	num_fledge = 0;
	num_settled = 0;
	num_placed = 0;
	tot_families_entering = 0;
	tot_families_settled = 0;
	Output_Tot_Births = 0;
	for(j=0; j<Onum_families; j++){
		Output_rel_deaths[j] = 0.0;
	}
    
	Free(filename);
	//fclose(fp);
	return fp;
}

/*--    void Urban::DumpAges2tbl(FILE *fp, char *name, double t)  */

FILE *Urban::DumpAges2tbl(FILE *fp, char *name, double t)
{
	int i = 0;
	int sid = 0;
	int max_decade = ceil(max_life/10);
    
	//char filename[2048];
	char *filename = (char*)Malloc(strlen(name)+5);
	sprintf(filename, "%s.tbl", name);
    
	if (!fp) {
		fp = fopen(filename, "w");
		if (!fp) {
			fprintf(stderr, "No file for tbl dump\n");
			abort();
		}
        
		fprintf(fp, "TBL\n");
        
		fprintf(fp, "Time Date");
		for(i=0; i<max_decade; i++){
			fprintf(fp, " Decade-%d-Male", i);
		}
		for(i=0; i<max_decade; i++){
			fprintf(fp, " Decade-%d-Female", i);
		}
		fprintf(fp, "\n");
		fprintf(fp, "F F");
		for(i=0; i<max_decade; i++){
			fprintf(fp, " F F");
		}
		fprintf(fp, "\n");
	}
    
	fprintf(fp, "\%lld ", Times::Time2LL(t)); // Time
	char *tstr = Times::Time2StrF(t);
	fprintf(fp, "%s ", tstr); // Date
	Free(tstr);
	for(i=0; i<max_decade; i++){
		fprintf(fp, "%f ", output_cum_age_distrib[i][male_id]);
	}
	for(i=0; i<max_decade; i++){
		fprintf(fp, "%f ", output_cum_age_distrib[i][female_id]);
	}
	fprintf(fp,"\n");
    
	// reinit some counters
	for(i=0; i<max_decade; i++){
		output_cum_age_distrib[i][female_id] = 0.0;
		output_cum_age_distrib[i][male_id] = 0.0;
	}
    
	Free(filename);
	//fclose(fp);
	return fp;
}

void Urban::CompareRoles(double t)
{
	int nj = 0;
	int i = 0;
    
	printf("Time:%f %s has vacancies_remain: %d, jobless_count: %d\n", t, name, vacancies_remain, jobless_count);
    
	for(nj=0; nj<num_Sectors; nj++){
		printf("Time: %f %s has sector %d with employ_spare: %f redundancy: %f, and job_adds: %f, unemployment_list: %d, num_businesses: %d\n", t, name, nj, Sectors[nj].employ_spare, Sectors[nj].employ_redundancy, Sectors[nj].job_adds, Sectors[nj].num_Unemployment_Market, Sectors[nj].num_businesses);
	}
    
	for(nj=0; nj<num_Sectors; nj++){
		for(i = 0; i<Sectors[nj].max_Unemployment_Market; i++){
			printf("Time: %f %s sector: %d home_r: %d, home_c: %d, nh: %d, np: %d\n", subjective_time, name, nj, Sectors[nj].UnEmploymentMarket[i].home_r, Sectors[nj].UnEmploymentMarket[i].home_c,Sectors[nj].UnEmploymentMarket[i].nh, Sectors[nj].UnEmploymentMarket[i].np);
		}
	}
}

/***************************************************** Helper routines **************************************************************************/
double Urban::get_Perturbation(int rnd_type, double true_val, double a, double v)
{
	double ans = 0.0;
	double rndnum = 0.0;
	double step1 = 0.0;
	double step2 = 0.0;
	double step3 = 0.0;
    
	switch(rnd_type) {
		case uniform_err: /* Uniform */
			step1 = - a * true_val;
			step2 = a * true_val;
			rndnum = step1 + kernel->urnd() * step2;
			ans = true_val + rndnum;
			break;
		case normal_err:              /* Normal */
			step1 = kernel->urnd();
			step2 = kernel->urnd();
			step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
			ans = step3 * sqrt(v) + true_val * a;
			break;
		case lognorm_err:             /* Lognormal - note - v/2 is the bias correction term
                                       needed when generating lognorml by exponentiating a standard normal */
			step1 = kernel->urnd();
			step2 = kernel->urnd();
			step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
			ans = exp(step3 * sqrt(v) - v / 2.0) * (true_val * a);
			break;
		default:
			fatal(1,"No such error case defined - how did it get here for %s?", name);
			break;
	}
    
	return ans;
}


/**************************************************************************//**
                                                                             *	\brief lognormal distribution - used for finding the number of children
                                                                             *
                                                                             *****************************************************************************/
double Urban::lognorm_distrib(double mu, double sigma)
{
	double result = 0, step_a = 0, step_b = 0, step_c = 0;
	double x_b = kernel->urnd();
	if(x_b == 0.0)
		x_b = small_num;
    
	step_a = 1.0/(sigma*sqrt(2.0*3.141592654));
	step_b = (log(x_b) - mu) * (log(x_b) - mu);
	step_c = 2.0 * sigma * sigma;
	result = step_a * exp( - step_b / step_c );
    
	return( result );
    
}
/******************************************** Handling spatial translations *********************************************************************/

/*--  location conversions (xy<-->ij) and related routines */

void Urban::xy2ij(double x, double y, int *i, int *j)
{
	*i = (int)((x-xllcorner) / cellx);
	*j = (int)((y-yllcorner) / celly);
	*j = rows-(*j)-1;
    
	//printf("x: %f, xllcorner: %f, cellx: %f, calc-x: %f, i: %d, y: %f, yllcorner: %f, celly: %f, calc-y: %f, j1: %d, j: %d so finally cell is (%d, %d)\n",
	//		x, xllcorner, cellx, (x-xllcorner) / cellx, *i, y, yllcorner, celly, (y-yllcorner) / celly, (int)((y-yllcorner) / celly), *j, *j, *i);
}

void Urban::ij2xy(int c, int r, double *x, double *y)
{
	// c is the column number and r is the row number
	*x = (c+0.5)*cellx+xllcorner;
	*y = (rows-r-0.5)*celly+yllcorner;
}

/**
 * \brief Get the index of the given name in the list of rowHeadings given.
 *
 * This is used to find a row in a TBL file.
 * Code adopted from the touristmanager class (in touristmanager.cxx in tourism directory)
 *
 */
int Urban::GetURowIndex(int n, char *name, char **rowHeadings) {
	for (int i = 0; i < n; i++) {
        
		//printf("Looking at %s vs %s\n", name, rowHeadings[i]);
        
		if (strcmp(name, rowHeadings[i]) == 0)
			return i;
	}
	fatal(1, "Urban::GetURowIndex. Failed to find %s in the given headings", name);
}

/**
 * \brief Get the index of the given name in the list of doubles defining the rowHeadings.
 *
 * This is used to find a row in a TBL file.
 * Code adopted from the touristmanager class (in touristmanager.cxx in tourism directory)
 *
 */
int Urban::GetUDRowIndex(int n, double test, double *rowHeadings) {
	for (int i = 0; i < n; i++) {
        
		//printf("Looking at %f vs %f\n", test, rowHeadings[i]);
        
		if (test == rowHeadings[i])
			return i;
	}
	fatal(1, "Urban::GetUDRowIndex. Failed to find desired feature %f in the given headings for the file for %s", test, name);
}


/***************** Routines needed for interacting with touristmanager class ************************/
double Urban::GetAccomValue(KID2(xid), double t, int layer){
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid) getAccomValue(t, layer);
#else
	abort();
#endif
    
}

double Urban::getAccomValue(double t, int layer)
{
	switch (layer) {
		case ATTR_URBAN_CAMPING:
			return NumAccommodation[camp_id];
		case ATTR_URBAN_CARAVAN:
			return NumAccommodation[caravan_id];
		case ATTR_URBAN_BACKPACKER:
			return NumAccommodation[backpackers_id];
		case ATTR_URBAN_HOTEL:
			return NumAccommodation[hotel_id];
		case ATTR_URBAN_RENTAL:
			return NumAccommodation[rental_id];
		case ATTR_URBAN_OTHER:
			return NumAccommodation[resort_id];
		default:
			fatal(1,"No such accommodation layer for urban - recode\n");
	}
}

int Urban::setAccomValue(double t, int layer, double d)
{
	switch (layer) {
		case ATTR_URBAN_CAMPING:
			NumAccommodation[camp_id] = d;
			break;
		case ATTR_URBAN_CARAVAN:
			NumAccommodation[caravan_id] = d;
			break;
		case ATTR_URBAN_BACKPACKER:
			NumAccommodation[backpackers_id] = d;
			break;
		case ATTR_URBAN_HOTEL:
			NumAccommodation[hotel_id] = d;
			break;
		case ATTR_URBAN_RENTAL:
			NumAccommodation[rental_id] = d;
			break;
		case ATTR_URBAN_OTHER:
			NumAccommodation[resort_id] = d;
			break;
		default:
			fatal(1,"No such accommodation layer for urban - recode\n");
	}
    
	return 0;
}

int Urban::GetAccomLayerNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Urban,xid)getAccomLayerNum(layername);
#else
	abort();
#endif
}

int Urban::getAccomLayerNum(char *layername)
{
	if (!strcmp(layername, "Camping")) return ATTR_URBAN_CAMPING;
	else if (!strcmp(layername, "Caravan_Park")) return ATTR_URBAN_CARAVAN;
	else if (!strcmp(layername, "Backpackers")) return ATTR_URBAN_BACKPACKER;
	else if (!strcmp(layername, "Hotels")) return ATTR_URBAN_HOTEL;
	else if (!strcmp(layername, "Rent")) return ATTR_URBAN_RENTAL;
	else if (!strcmp(layername, "Other")) return ATTR_URBAN_OTHER;
	else return -1;
	abort();
}

