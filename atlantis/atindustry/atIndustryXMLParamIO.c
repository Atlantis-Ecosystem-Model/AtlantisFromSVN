/*******************************************************************//**
 \file
 \brief Functions to load parameters from the industry input XML file.
 \ingroup atIndustry

 File:			atindustryXMLParamIO.c

 Purpose:        Functions to load parameters from the industry input XML file.

 Revisions:

 
                                                                      
 *********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atIndustry.h>
#include "convertXML.h"

/**
 * \brief Read in the parameters from the input file.
 *
 */

void Read_IndustryParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr attributeGroupNode, childGroupNode;
    int industryIndex;
    char nameString[STRLEN];
    
    attributeGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Industry_Properties");
    
    if (attributeGroupNode == NULL)
        quit("Industry_Properties attribute group not found in input file %s.\n", fileName);

    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, emission_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, solidwaste_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, liquidwaste_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, rel_spill_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, resource_price_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, cost_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, op_per_area_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, risk_thresh_id);

    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, cargo_size_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, prop_export_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, ship_size_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, construct_period_id);

    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, infrastruct_cost_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, infrastruct_invest_orig_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, depreciation_rate_id);

    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, degrade_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, CV_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, avg_annual_salary_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, prop_localhousing_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, flag_tradeable_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, domestic_k_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, wealth_coeffts_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, domestic_coeffts_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, max_econ_growrate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, import_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, sector_import_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, employ_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, tot_num_jobs_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, tot_employed_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, max_tot_suit_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, std_crew_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, infrastruct_damage_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, op_damage_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, trades_weighting_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, effort_per_operator_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Renewable_Related");
    
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, max_op_per_area_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Aquaculture_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, op_per_worker_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, site_area_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, op_capacity_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, constA_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, constB_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, stocking_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, prop_waste_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Fishing_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, max_op_employees_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Tourism_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, temp_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, env_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, env_expectation_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, infrastruct_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, infrastruct_expectation_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, competition_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, state_change_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, visits_per_op_eco_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, crowding_factor_eco_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, emissions_eco_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, landfill_eco_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, sewage_eco_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, visits_per_op_van_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, crowding_factor_van_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, emissions_van_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, landfill_van_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, sewage_van_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, visits_per_op_mass_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, crowding_factor_mass_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, emissions_mass_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, landfill_mass_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, sewage_mass_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, activity_damage_rate_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Extractive_Industries_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, extraction_rate_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Energy_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, tech_efficiency_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, prop_national_demand_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, price_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, price_subcoefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, ptime_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, price_const_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, cross_coefft_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Non_Renewables_Related");
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, reserve_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, reserve_explore_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, var_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, explore_cost_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, short_run_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, market_coefft_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Heavy_Industry_Related");
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, operational_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, adjust_speed_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, base_op_cost_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, prod_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, damage_cost_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, crew_per_prod_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, bias_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Oil_Industry_Related");
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, reserve_prod_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, init_demand_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, consume_coefft_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, demand_growth_rate_id);
    Util_XML_Read_Industry_Param(bm, fileName, attributeGroupNode, proved_reserves_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Service_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, prop_capacity_util_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, avg_life_capital_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, prop_indust_2_services_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, service_cap_ratio_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, indust_grp_weighting_id);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, attributeGroupNode, "Shipping_Related");
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, vesselsize_id);
    Util_XML_Read_Industry_Param(bm, fileName, childGroupNode, noise_rate_id);
    
    for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
        
        if(IndustryArray[industryIndex].K_num_hitclass > 0) {
            sprintf(nameString, "hitclass_thresh_%s", IndustryArray[industryIndex].industryCode);
            Util_XML_Read_Industry_Param_Double(bm, fileName, attributeGroupNode, "hitclass_thresh", no_checking, IndustryArray[industryIndex].hitclass_thresh, IndustryArray[industryIndex].K_num_hitclass, industryIndex);
        }
        
        sprintf(nameString, "transport_emissions_%s", IndustryArray[industryIndex].industryCode);
        Util_XML_Read_Industry_Param_Double(bm, fileName, attributeGroupNode, nameString, no_checking, IndustryArray[industryIndex].hitclass_thresh, bm->K_num_vessel_sizes, industryIndex);
        
        sprintf(nameString, "consump_coefft_%s", IndustryArray[industryIndex].industryCode);
        Util_XML_Read_Industry_Param_Double(bm, fileName, attributeGroupNode, nameString, no_checking, IndustryArray[industryIndex].consump_coefft, bm->K_max_num_ethnic_groups, industryIndex);
     
        sprintf(nameString, "demand_coefft_%s", IndustryArray[industryIndex].industryCode);
        Util_XML_Read_Industry_Param_Double(bm, fileName, attributeGroupNode, nameString, no_checking, IndustryArray[industryIndex].consump_coefft, bm->K_max_num_occupations, industryIndex);
        
    }

}

void Read_HumanParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    char nameString[STRLEN];
    int ethnic_grp, age_grp;
    
    groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, rootnode, "Racial_Group_Properties");
    
    bm->flag_prorata_jobs = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "flag_prorata_jobs");
    HumanPopPrms->tot_population_orig = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tot_population");
 
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        sprintf(nameString, "ethnic_pop_%d", ethnic_grp);
        HumanPopPrms->tot_population[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);

        sprintf(nameString, "gdp_per_cap_%d", ethnic_grp);
        HumanPopPrms->gdp_per_cap_orig[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);
        
        sprintf(nameString, "max_death_rate_%d", ethnic_grp);
        HumanPopPrms->max_death_rate[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);
        
        sprintf(nameString, "min_death_rate_%d", ethnic_grp);
        HumanPopPrms->min_death_rate[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);

        sprintf(nameString, "birthrate_%d", ethnic_grp);
        HumanPopPrms->birthrate[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);

        sprintf(nameString, "in_migration_%d", ethnic_grp);
        HumanPopPrms->in_migration[ethnic_grp][0] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);

        sprintf(nameString, "min_mig_age_%d", ethnic_grp);
        HumanPopPrms->min_mig_age[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);        
        
        sprintf(nameString, "max_unemployed_mig_rate_%d", ethnic_grp);
        HumanPopPrms->max_unemployed_mig_rate[ethnic_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);
        
        for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
            sprintf(nameString, "leslie_death_rate_%d_%d", ethnic_grp, age_grp);
            HumanPopPrms->leslie_death_rate[ethnic_grp][age_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);
            sprintf(nameString, "fecund_rate_%d_%d", ethnic_grp, age_grp);
            HumanPopPrms->leslie_fecund_rate[ethnic_grp][age_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);
        }
    }

    for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
        sprintf(nameString, "leslie_mig_scalar_%d", age_grp);
        HumanPopPrms->AgeMigScalar[age_grp] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, nameString);
    }
    
    HumanPopPrms->max_pop_density = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_pop_density");
    HumanPopPrms->min_pop_density = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "min_pop_density");
    HumanPopPrms->pop_grad_denom = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "pop_grad_denom");
    HumanPopPrms->influence_dist = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "influence_dist");
    HumanPopPrms->prop_edge = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_edge");
    HumanPopPrms->max_unemployment = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_unemployment");
    HumanPopPrms->min_mig_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "min_mig_rate");
    HumanPopPrms->max_mig_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_mig_rate");
    HumanPopPrms->starve_scalar = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "starve_scalar");
    HumanPopPrms->econ_multiplier = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "econ_multiplier");
    HumanPopPrms->prop_urban = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_urban");
    HumanPopPrms->leslie_ageclass_size = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "leslie_ageclass_size");
    HumanPopPrms->sprawl_skew = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "sprawl_skew");
    
    HumanPopPrms->avg_family_size = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "avg_family_size");
    HumanPopPrms->prop_family_travelling = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_family_travelling");
    HumanPopPrms->tot_prop_urban_inc = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tot_prop_urban_inc");
    HumanPopPrms->prop_maturing = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_maturing");
    HumanPopPrms->urban_thresh = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "urban_thresh");
    HumanPopPrms->urban_use_density = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "urban_use_density");
    
    // Flags
    HumanPopPrms->exp_pop = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "exp_pop");
    HumanPopPrms->flag_stochastic = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flag_stochastic");
    HumanPopPrms->flag_ethnic_migration = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flag_ethnic_migration");
    HumanPopPrms->max_iterations = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "max_iterations");
    HumanPopPrms->flag_leslie_matrix = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flag_leslie_matrix");
    HumanPopPrms->age_mat = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "human_agegroup_mature");
    
    HumanPopPrms->indigenous_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "indigenous_id");
    HumanPopPrms->rural_ethnic_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "rural_ethnic_id");
    HumanPopPrms->fisher_ethnic_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "fisher_ethnic_id");
    HumanPopPrms->fishfarm_ethnic_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "fishfarm_ethnic_id");
    HumanPopPrms->community_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "community_id");
    
}


void Read_TerrestrialParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode, childGroupNode;
    
    groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Terrestrial_Landuse_Properties");
    
    TerrestrialPrms.base_airtemp = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "base_airtemp");
    TerrestrialPrms.base_rainfall = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "base_rainfall");

    TerrestrialPrms.prefer_marine_transport = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prefer_marine_transport");
    TerrestrialPrms.construct_job_scalar = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "construct_job_scalar");
    TerrestrialPrms.dynamic_indust_params = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "dynamic_indust_params");
    TerrestrialPrms.flag_dynamic_energy = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "flag_dynamic_energy");
    TerrestrialPrms.flag_spill_spread = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "flag_spill_spread");
    TerrestrialPrms.flag_spill_model = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "flag_spill_model");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "LandUse_Map");
    
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "plantation_cover", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "forest_cover", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "crop_cover", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "urban_cover", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "beach_cover", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "watershed_id", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "city_id", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "num_tourism_present", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "num_mine_present", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "num_service_present", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "road_map", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "tourism_infrastructure", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "service_capital", no_checking);
    Util_XML_LandUse_Map(bm, fileName, childGroupNode, "tourism_state", no_checking);
    
    if (TerrestrialPrms.logo_aquaculture)
        Util_XML_LandUse_Map(bm, fileName, childGroupNode, "num_pens", no_checking);
    if (TerrestrialPrms.logo_fishing)
        Util_XML_LandUse_Map(bm, fileName, childGroupNode, "fishing_effort", no_checking);
    if(!bm->containsMangroves)
        Util_XML_LandUse_Map(bm, fileName, childGroupNode, "wetland_cover", no_checking);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Tourism_Related");
    
    TerrestrialPrms.base_tourism = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "base_tourism");
    TerrestrialPrms.beach_alpha = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "beach_alpha");
    TerrestrialPrms.beach_beta = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "beach_beta");
    TerrestrialPrms.tour_distance = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tour_distance");
    TerrestrialPrms.Tour_temp_Const = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_temp_Const");
    TerrestrialPrms.Tour_temp_Coefft = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_temp_Coefft");
    TerrestrialPrms.Tour_temp_Exp = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_temp_Exp");
    TerrestrialPrms.Tour_rain_thresh = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_rain_thresh");
    TerrestrialPrms.Tour_rain_pow = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_rain_pow");
    TerrestrialPrms.Tour_rain_effectA = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_rain_effectA");
    TerrestrialPrms.Tour_rain_effectB = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_rain_effectB");
    TerrestrialPrms.Tour_rain_effectC = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Tour_rain_effectC");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Agriculture_Related");
    
    TerrestrialPrms.edge_prod = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "edge_prod");
    TerrestrialPrms.prop_land_harvested = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_land_harvested");
    TerrestrialPrms.processing_loss = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "processing_loss");
    TerrestrialPrms.origin_shift = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "origin_shift");
    TerrestrialPrms.slope_yield = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "slope_yield");
    TerrestrialPrms.max_yield = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_yield");
    TerrestrialPrms.ag_suit_npp = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "ag_suit_npp");
    TerrestrialPrms.ag_suit_slope = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "ag_suit_slope");
    TerrestrialPrms.ag_suit_flow = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "ag_suit_flow");
    TerrestrialPrms.max_ag_suit = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_ag_suit");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Forest_Related");
    
    TerrestrialPrms.rel_trunk_density = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "rel_trunk_density");
    TerrestrialPrms.prop_selective = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_selective");
    TerrestrialPrms.forest_growth_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "forest_growth_rate");
    TerrestrialPrms.forest_mort_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "forest_mort_rate");
    TerrestrialPrms.max_prod_per_area = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_prod_per_area");
    TerrestrialPrms.min_prod_per_area = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "min_prod_per_area");
    TerrestrialPrms.age_harvest = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "age_harvest");
    TerrestrialPrms.age_fully_mature = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "age_fully_mature");
    TerrestrialPrms.min_forest_cover = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "min_forest_cover");
    TerrestrialPrms.prop_harvest = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_harvest");
    TerrestrialPrms.processing_efficiency = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "processing_efficiency");
    TerrestrialPrms.harvest_per_area_wood = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "harvest_per_area_wood");
    TerrestrialPrms.max_density_inc_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_density_inc_rate");
    TerrestrialPrms.selective_logging = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "selective_logging");
    TerrestrialPrms.forest_state_change = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "forest_state_change");
    TerrestrialPrms.forest_state_change2 = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "forest_state_change2");
    TerrestrialPrms.forest_state_change3 = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "forest_state_change3");
    TerrestrialPrms.non_lethal_harvest = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "non_lethal_harvest");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Vege_Related");

    TerrestrialPrms.npp_temp_const = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "npp_temp_const");
    TerrestrialPrms.npp_tempA = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "npp_tempA");
    TerrestrialPrms.npp_tempB = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "npp_tempB");
    TerrestrialPrms.npp_thresh = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "npp_thresh");
    TerrestrialPrms.npp_rain_const = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "npp_rain_const");
    TerrestrialPrms.npp_rain_coefft = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "npp_rain_coefft");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Ecosystem_Service_Related");

    TerrestrialPrms.disturb_rate_pop = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "disturb_rate_pop");
    TerrestrialPrms.ecoservice_deg_factor = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "ecoservice_deg_factor");
    TerrestrialPrms.water_value_param = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "water_value_param");
    TerrestrialPrms.max_ecoservice_value = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_ecoservice_value");
    TerrestrialPrms.min_ecoservice_value = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "min_ecoservice_value");
    TerrestrialPrms.ecoserv_value = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "ecoserv_value");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Aquaculture_Related");
    
    TerrestrialPrms.growrate_farmedfish = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "growrate_farmedfish");
    TerrestrialPrms.farmedfish_mort = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "farmedfish_mort");
    TerrestrialPrms.age_harvest_pen = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "age_harvest_pen");
    TerrestrialPrms.prop_guts = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_guts");
    TerrestrialPrms.harvest_buffer = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "harvest_buffer");
    TerrestrialPrms.logo_aquaculture = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "logo_aquaculture");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fisheries_Related");
    
    TerrestrialPrms.logo_fishery_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "logo_fishery_id");
    TerrestrialPrms.logo_recfishery_id = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "logo_recfishery_id");
    TerrestrialPrms.cruise_distance = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "cruise_distance");
    TerrestrialPrms.fish_growth_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "fish_growth_rate");
    TerrestrialPrms.carrying_capacity = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "carrying_capacity");
    TerrestrialPrms.fish_production_mu = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "fish_production_mu");
    TerrestrialPrms.logo_min_cpue = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "logo_min_cpue");
    TerrestrialPrms.logo_max_cpue = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "logo_max_cpue");
    TerrestrialPrms.prop_effort_shift = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_effort_shift");
    TerrestrialPrms.fuel_effect = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "fuel_effect");
    TerrestrialPrms.effort_per_fisher = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "effort_per_fisher");
    TerrestrialPrms.logo_fishing = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "logo_fishing");
    TerrestrialPrms.stochastic_harvest = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "stochastic_harvest");
    TerrestrialPrms.logo_use_quota = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "logo_use_quota");
    TerrestrialPrms.tithe = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tithe");
    TerrestrialPrms.prop_recfish = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_recfish");
    TerrestrialPrms.rec_q = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "rec_q");
    TerrestrialPrms.spatialCatchFactor = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "spatialCatchFactor");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Carbon_Related");
    TerrestrialPrms.C_value = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "C_value");
    TerrestrialPrms.prop_C = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_C");
    TerrestrialPrms.used_blue_econ_thresh = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "used_blue_econ_thresh");
    TerrestrialPrms.used_blue_econ_opt = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "used_blue_econ_opt");
    TerrestrialPrms.blue_econ_thresh = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "blue_econ_thresh");
    TerrestrialPrms.blue_econ_opt = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "blue_econ_opt");
    TerrestrialPrms.blue_econ_on = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "blue_econ_on");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Economics_Related");
    TerrestrialPrms.gdp_demand = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "gdp_demand");

    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Ports_Related");
    TerrestrialPrms.shipload_thresh_inc = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "shipload_thresh_inc");
    TerrestrialPrms.port_minthresh = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "port_minthresh");
    TerrestrialPrms.hardening_scalar = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "hardening_scalar");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Mining_Related");
    TerrestrialPrms.mining_truck_radius = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "mining_truck_radius");
    TerrestrialPrms.dwindling_mineral_level = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "dwindling_mineral_level");
    TerrestrialPrms.init_nonrenewable_resources = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "init_nonrenewable_resources");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Climate_Related");
    TerrestrialPrms.tot_temp_inc = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tot_temp_inc");
    TerrestrialPrms.Rain_coefftA = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Rain_coefftA");
    TerrestrialPrms.Rain_coefftB = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Rain_coefftB");
    TerrestrialPrms.Rain_coefftC = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Rain_coefftC");
    TerrestrialPrms.avg_rain_per_storm = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "avg_rain_per_storm");
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Soil_Related");
    TerrestrialPrms.soil_deg_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "soil_deg_rate");
    TerrestrialPrms.soil_regen_rate = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "soil_regen_rate");
    TerrestrialPrms.min_use_impact = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "min_use_impact");
    
    Util_XML_Soil_Map(bm, fileName, groupingNode, "Soil_Type", no_checking);
    Util_XML_Soil_Map(bm, fileName, groupingNode, "Ag_Soil_Suit", no_checking);
    
    childGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Oil_Related");
    TerrestrialPrms.well_head_price = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "well_head_price");
    TerrestrialPrms.thresh_undiscovered = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "thresh_undiscovered");
}

void Read_SuitabilitiesParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    
    groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Suitability_Properties");
    
    SuitabilityArray->elev_bands = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "elev_bands");
    SuitabilityArray->num_elev_levels = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "num_elev_levels");
    SuitabilityArray->sort_by_price = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "sort_by_price");
    
    SuitabilityArray->suit_curve_type = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "suit_curve_type");
    SuitabilityArray->suit_curve_a = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "suit_curve_a");
    SuitabilityArray->suit_curve_b = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "suit_curve_b");
    SuitabilityArray->suit_curve_c = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "suit_curve_c");
    SuitabilityArray->suit_curve_d = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "suit_curve_d");
    SuitabilityArray->neighbour_radius = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "neighbour_radius");
    SuitabilityArray->max_suitability = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "max_suitability");
    SuitabilityArray->prop_comply = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "prop_comply");
    SuitabilityArray->wetland_thresh_depth = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "wetland_thresh_depth");
    
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "slope_thresh", no_checking, SuitabilityArray->slope_thresh, bm->K_num_suit_slopes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "slope_index", no_checking, SuitabilityArray->slope_index, bm->K_num_suit_slopes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "rain_thresh", no_checking, SuitabilityArray->rain_thresh, bm->K_num_suit_rain_class);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "rain_index", no_checking, SuitabilityArray->rain_index, bm->K_num_suit_rain_class);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_slope", no_checking, SuitabilityArray->suit_slope, tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_elev", no_checking, SuitabilityArray->suit_elev, tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_demand", no_checking, SuitabilityArray->suit_demand, tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "num_suit_box", no_checking, SuitabilityArray->num_suitable_boxes, tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_weights", no_checking, SuitabilityArray->suit_weights, bm->K_num_suit_rain_class);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "land_dens_sensitivity", no_checking, SuitabilityArray->land_dens_sensitivity, tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "land_qual_sensitivity", no_checking, SuitabilityArray->land_qual_sensitivity, tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "sector_use_density", no_checking, SuitabilityArray->sector_use_density, tot_num_land_uses);

    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_factor", no_checking, SuitabilityArray->suit_factor, wgt_tot_suit_id);
    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_atlas", no_checking, SuitabilityArray->suit_atlas,tot_atlas_id);
    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_actual", no_checking, SuitabilityArray->suit_actual,tot_num_land_uses);
    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_tenure", no_checking, SuitabilityArray->suit_tenure,tot_biosuit_id);
    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_cap", no_checking, SuitabilityArray->suit_cap,bm->K_num_cap_types);
    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_zone", no_checking, SuitabilityArray->suit_biozone,tot_biosuit_id);
    Util_XML_Read_2D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_rain", no_checking, SuitabilityArray->suit_rain,bm->K_num_suit_rain_class);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_slope", no_checking, SuitabilityArray->suit_slope,tot_num_land_uses);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "suit_wgt_elev", no_checking, SuitabilityArray->suit_elev,tot_num_land_uses);
    
}

void Read_ShippingParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    char nameString[STRLEN];
    int max_index = 0, i;
    
    groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Shipping_Properties");
    
    ShippingArray.collision_scalar = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "collision_scalar");
    ShippingArray.avoid_scalar = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "avoid_scalar");
    ShippingArray.ship_speed = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "ship_speed");
    bm->K_max_num_vessel_changes =  (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "K_max_num_vessel_changes");
    
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "vessel_size", no_checking, ShippingArray.vessel_size, bm->K_num_vessel_sizes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "HullDepth", no_checking, ShippingArray.HullDepth, bm->K_num_vessel_sizes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "noise_by_size", no_checking, ShippingArray.vessel_noise, bm->K_num_vessel_sizes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "light_by_size", no_checking, ShippingArray.light_pollute, bm->K_num_vessel_sizes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "boat_ownership", no_checking, ShippingArray.boat_ownership, bm->K_max_num_ethnic_groups);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "Contam_ShipHit", no_checking,  ShippingArray.Contam_ShipHit, bm->num_contaminants);

    max_index = 0;
    ShippingArray.numchange[vesselsize_id] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_change_vessel_size");
    if (max_index < ShippingArray.numchange[vesselsize_id])
        max_index = ShippingArray.numchange[vesselsize_id];
    
    ShippingArray.numchange[solidwaste_rate_id] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_solidwaste_change");
    if (max_index < ShippingArray.numchange[solidwaste_rate_id])
        max_index = ShippingArray.numchange[solidwaste_rate_id];
    
    ShippingArray.numchange[liquidwaste_rate_id] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_liquidwaste_change");
    if (max_index < ShippingArray.numchange[liquidwaste_rate_id])
        max_index = ShippingArray.numchange[liquidwaste_rate_id];
    
    ShippingArray.numchange[noise_rate_id] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_noise_change");
    if (max_index < ShippingArray.numchange[noise_rate_id])
        max_index = ShippingArray.numchange[noise_rate_id];
    
    ShippingArray.numchange[transport_id] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_emission_changes");
    if (max_index < ShippingArray.numchange[transport_id])
        max_index = ShippingArray.numchange[transport_id];

    ShippingArray.numchange[channel_id] = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "num_channels_change");
    if (max_index < ShippingArray.numchange[transport_id])
        max_index = ShippingArray.numchange[transport_id];

    if(bm->K_max_num_vessel_changes < max_index)
        quit("Maximum number of changes defined across vessel_size, solidwaste, liquidwaste, noise, emissions, channels (%d) is > K_max_num_vessel_changes (%d), please correct\n", max_index, bm->K_max_num_vessel_changes);
    
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "start_size_change", no_checking, ShippingArray.changes[vesselsize_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "period_size_change", no_checking, ShippingArray.changes[vesselsize_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "mult_size_change", no_checking, ShippingArray.changes[vesselsize_id], bm->K_max_num_vessel_changes);

    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "start_emissions_change", no_checking, ShippingArray.changes[transport_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "period_emissions_change", no_checking, ShippingArray.changes[transport_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "mult_emissions_change", no_checking, ShippingArray.changes[transport_id], bm->K_max_num_vessel_changes);

    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "start_solidwaste_change", no_checking, ShippingArray.changes[solidwaste_rate_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "period_solidwaste_change", no_checking, ShippingArray.changes[solidwaste_rate_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "mult_solidwaste_change", no_checking, ShippingArray.changes[solidwaste_rate_id], bm->K_max_num_vessel_changes);

    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "start_liquidwaste_change", no_checking, ShippingArray.changes[liquidwaste_rate_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "period_liquidwaste_change", no_checking, ShippingArray.changes[liquidwaste_rate_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "mult_liquidwaste_change", no_checking, ShippingArray.changes[liquidwaste_rate_id], bm->K_max_num_vessel_changes);

    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "start_noise_change", no_checking, ShippingArray.changes[noise_rate_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "period_noise_change", no_checking, ShippingArray.changes[noise_rate_id], bm->K_max_num_vessel_changes);
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "mult_noise_change", no_checking, ShippingArray.changes[noise_rate_id], bm->K_max_num_vessel_changes);

    // Channel related
    Util_XML_Read_Ship_Infrastructure(bm, fileName, groupingNode, "Ship_channels", no_checking);
    Util_XML_Read_Ship_Infrastructure(bm, fileName, groupingNode, "Ship_routes", no_checking);
    Util_XML_Read_Ship_Infrastructure(bm, fileName, groupingNode, "AccessPoints", no_checking);
    
    Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, "start_channel_change", no_checking, ShippingArray.changes[channel_id], bm->K_max_num_vessel_changes);
    
    for (i = 0; i < bm->K_max_num_vessel_changes; i++) {
        sprintf(nameString, "channel_change_%d", i);
        Util_XML_Read_1D_Suitability_Param_Double(bm, fileName, groupingNode, nameString, no_checking, ShippingArray.channel_changes[i], bm->K_max_num_vessel_changes);
    }
    
    // Also handling otehr infrastructure and soils here
}

void Read_SettlementParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    
    groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Settlement_Properties");
    
    //SuitabilityArray->elev_bands = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "elev_bands");

    Util_XML_Read_2D_Settlements_Param_Double(bm, fileName, groupingNode, "num_operators", no_checking);
    Util_XML_Read_2D_Settlements_Param_Double(bm, fileName, groupingNode, "prop_beds", no_checking);
    Util_XML_Read_2D_Settlements_Param_Double(bm, fileName, groupingNode, "dorm_beds", no_checking);
    Util_XML_Read_2D_Settlements_Param_Double(bm, fileName, groupingNode, "age_prop", no_checking);
    Util_XML_Read_2D_Settlements_Param_Double(bm, fileName, groupingNode, "ethnic_prop", no_checking);
    Util_XML_Read_2D_Settlements_Param_Double(bm, fileName, groupingNode, "num_employed", no_checking);
    
    if(!bm->flag_prorata_jobs)
        Util_XML_Load_Jobs(bm, fileName, groupingNode, "jobs_city", no_checking);
    
}

void Read_OilParams_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    
    groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "OilCompany_Properties");
    
    //SuitabilityArray->elev_bands = Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "elev_bands");
    
    Util_XML_Read_Oil_Reserves(bm, fileName, groupingNode, "Oil_operators", no_checking);
    Util_XML_Read_Oil_Reserves(bm, fileName, groupingNode, "Oil_reserves", no_checking);
    
}

/**
 * \brief Read in the parameters from the input file.
 *
 *
 */
int Read_Industry_Parameters(MSEBoxModel *bm, char *fileName) {
    
    xmlDocPtr inputDoc;
    
    inputDoc = xmlReadFileDestFolder(bm->destFolder, fileName, NULL, 0);
    /* Flags and switches determining set-up and recording */
    
    printf("Industry parameter file loading\n");
    printf("0                                 100\n");
    printf("**");
    fflush(stdout);
    
    Read_IndustryParams_Values(bm, fileName, inputDoc->children);
    Read_HumanParams_Values(bm, fileName, inputDoc->children);
    Read_TerrestrialParams_Values(bm, fileName, inputDoc->children);
    Read_SuitabilitiesParams_Values(bm, fileName, inputDoc->children);
    Read_ShippingParams_Values(bm, fileName, inputDoc->children);
    Read_SettlementParams_Values(bm, fileName, inputDoc->children);
    Read_OilParams_Values(bm, fileName, inputDoc->children);
    
    return 1;
}

