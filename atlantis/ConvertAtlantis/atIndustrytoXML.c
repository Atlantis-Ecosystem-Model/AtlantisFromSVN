/*
 * atIndustrytoXML.c
 *
 *  Created on: 21/11/2015
 *      Author: Beth Fulton
 */

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#include <ctype.h>
#include <assert.h>
#include <netcdf.h>
#include <sjwlib.h>
#include <atIndustry.h>
#include "convertXML.h"

/*
void economicFlagParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    
    xmlNodePtr groupingNode, childGroupingNode;
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Economic_Flags", "", "", "");
    
    // General economic fleet dynamics flags
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "MultiPlanEffort", "Whether use base (Fulton) economic model (1) or Dan Holland model (0)", "", XML_TYPE_BOOLEAN,"1");

    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "yr_horizon", "Time horizon of which long term depreciation etc considered over", "", XML_TYPE_INTEGER, "10");

    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "interest_rate", "Interest rate", "", XML_TYPE_FLOAT, "5.5");
    
    Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "rescale_post_burnin", &bm->rescale_post_burnin);
 
    if(bm->rescale_post_burnin) {
        printf("Attempting to write xml for rescaling\n");
        
        childGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Rescaling", "Rescaling for hsitrocial depletion experiments", "", "");
        
        Util_XML_Create_Node_Next_Line(fp, fileName, childGroupingNode, "ReScale_Eff", "Rescaling of effort for depletion experiement", "", XML_TYPE_FLOAT);
        Util_XML_Create_Node_Next_Line(fp, fileName, childGroupingNode, "ReScale_Cat", "Rescaling of catch for depletion experiement", "", XML_TYPE_FLOAT);
        
        printf("Done write\n");
    }
    
    Create_Species_ParamXML(bm, fileName, fp, groupingNode, size_coefft_id, "mangrove_size_coefft", "", XML_TYPE_FLOAT, "");

}
 */

void IndustryParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode, childGroupNode;
    
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Industry_Properties", "", "", "");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_hitclass", "Total number of hit classes", "", XML_TYPE_INTEGER, "0");

    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, emission_rate_id, "Emission rates by the industry", "m", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, solidwaste_rate_id, "Solid waste creation rate by the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, liquidwaste_rate_id, "Liquid waste creation rate by the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, resource_price_id, "Base resource price for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, cost_id, "Other costs for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, degrade_rate_id, "Infrastrucrure degradation rate for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, solidwaste_rate_id, "Solid waste creation rate by the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, CV_id, "CV of production by the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, avg_annual_salary_id, "Average annual salary in the industry", "$/yr", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, prop_localhousing_id, "Proportion of workers living locally", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, flag_tradeable_id, "Flag indicating whether industry is tradeable", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, domestic_k_id, "Constant of domestic demand for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, wealth_coeffts_id, "Affluence coefficient for demand for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, domestic_coeffts_id, "Coefficient of domestic demand for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, max_econ_growrate_id, "Maximum economic growth rate", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, import_coefft_id, "Import coefficient for demand for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, sector_import_id, "Initial level of imports for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, employ_coefft_id, "Employment coefficient for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, tot_num_jobs_id, "Initial total jobs in the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, tot_employed_id, "Initial total employment in the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, max_tot_suit_id, "Maximum total suitability of a land cell for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, std_crew_id, "Standard crew sizes for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, infrastruct_damage_rate_id, "Infrastructure damage rate for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, op_damage_rate_id, "Operating damage rate for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, trades_weighting_id, "Trade weighting for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, effort_per_operator_id, "Effort per operator for the industry", "", XML_TYPE_FLOAT, "");

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Farm_Related", "Farming parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, op_per_area_id, "Operations per area for farming industries", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, infrastruct_cost_id, "Infrastructure costs for farming industries", "", XML_TYPE_FLOAT, "");

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Aquaculture_Related", "Aquaculture parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, op_per_worker_id, "Operations per worker active in aquaculture", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, site_area_id, "Area per site for aquaculture", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, op_capacity_id, "Operational capacity for aquaculture", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, constA_id, "Constant in aquaculture production relationship", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, constB_id, "Additional constant in aquaculture production relationship", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, stocking_rate_id, "Stocking rate for the aquaculture industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, prop_waste_id, "Proportion of aquaculture product that goes to waste", "", XML_TYPE_FLOAT, "");

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fishing_Related", "Fishing parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, max_op_per_area_id, "Maximum operations per area for fisheries", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, max_op_employees_id, "Maximum employees per operations for fisheries", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Tourism_Related", "Tourism parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, infrastruct_invest_orig_id, "Initial infrastructure investment rate by the tourism industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, temp_coefft_id, "Temperature coefficient for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, env_coefft_id, "Environmental status coefficient for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, env_expectation_id, "Environmental expectation coefficient for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, infrastruct_coefft_id, "Infrastructure status coefficient for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, infrastruct_expectation_id, "Infrastructure expectation coefficient for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, competition_coefft_id, "Competition coefficient for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, state_change_id, "State change for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, depreciation_rate_id, "Depreciation rate for tourism demand", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, visits_per_op_eco_id, "Visits per operator for ecotourists", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, crowding_factor_eco_id, "Crowding factor for ecotourists", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, emissions_eco_id, "Emissions rate by ecotourists", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, landfill_eco_id, "Landfill generation rate by ecotourists", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, sewage_eco_id, "Sewage production rate by ecotourists", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, visits_per_op_van_id, "Visits per operator for comfortable campers", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, crowding_factor_van_id, "Crowding factor for comfortable campers", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, emissions_van_id, "Emissions rate by comfortable campers", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, landfill_van_id, "Landfill generation rate by comfortable campers", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, sewage_van_id, "Sewage production rate by comfortable campers", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, visits_per_op_mass_id, "Visits per operator for mass tourism", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, crowding_factor_mass_id, "Crowding factor for mass tourism", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, emissions_mass_id, "Emissions rate by mass tourism", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, landfill_mass_id, "Landfill generation rate by mass tourism", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, sewage_mass_id, "Sewage production rate by mass tourism", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, activity_damage_rate_id, "Activity damage rate for tourism", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Extractive_Industries_Related", "Extractive Industries parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, extraction_rate_id, "Extraction rates for extractive industry - like mining, oil etc", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Energy_Related", "Energy Production parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, tech_efficiency_rate_id, "Technology efficiency gain rate for the energy industry", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Non_Renewables_Related", "Non-renewable industry parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, reserve_coefft_id, "Coefficent for reserve function for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, reserve_explore_coefft_id, "Coefficent for exploration in the reserve function for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, price_coefft_id, "Price coefficient for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, var_id, "Variance in reserve size for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, explore_cost_id, "Cost of exploration for new reserves for the industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, short_run_coefft_id, "Short run cost coefficient for the industry", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Heavy_Industry_Related", "Heavy industry parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, operational_coefft_id, "Operational coefficent for heavy industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, adjust_speed_id, "Speed of adjustment for heavy industry production", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, base_op_cost_id, "Base operating cost for heavy industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, prod_coefft_id, "Production coefficient for heavy industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, damage_cost_id, "Damage costs for heavy industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, crew_per_prod_id, "Crew per production centre for heavy industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, bias_id, "Bias for production term for heavy industry", "", XML_TYPE_FLOAT, "");

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Oil_Industry_Related", "Oil industry parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, reserve_prod_coefft_id, "Reserve production coefficient for oil industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, init_demand_id, "Initial demand level for the oil industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, market_coefft_id, "Market coefficient for production for the oil industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, consume_coefft_id, "Consumption coefficient for production for the oil industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, prop_national_demand_id, "Proportional national demand for the oil industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, demand_growth_rate_id, "Demand growth rate for the oil industry", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, groupingNode, proved_reserves_id, "Initial proved oil reserves", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Shipping_Related", "Shipping parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, vesselsize_id, "Size of vessels used in shipping", "m", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, noise_rate_id, "Rate of noise generation of shipping vessels", "decibels", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Service_Related", "Service parameters", "", "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, prop_capacity_util_id, "Proportional capacity of services and utilities", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, avg_life_capital_id, "Average capital", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, prop_indust_2_services_id, "Proportional demand for services by industies", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, service_cap_ratio_id, "Service capacity ratio", "", XML_TYPE_FLOAT, "");
    Create_Industry_ParamXML(bm, fp, fileName, childGroupNode, indust_grp_weighting_id, "Industrial group weighting", "", XML_TYPE_FLOAT, "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Hit_Class_Related", "Hit class (collisions) related parameters - there must be as many entries as K_num_hitclass", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "hitclass_thresh", "Hit class thresholds", "", XML_TYPE_FLOAT);

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Vessel_Related", "Vessel class related parameters - there must be as many entries as there are vessel sizes", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "transport_emissions", "Emissions per vessel size class", "", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Ethnic group related", "Ethnic group related parameters - there must be as many entries as there are ethnic groups (K_max_num_ethnic_groups)", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "consump_coefft", "Average consumption rate per ethnic group", "", XML_TYPE_FLOAT);

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Inter-industry demand related", "Inter-industry demand related parameters - there must be as many entries as there are job types (K_max_num_occupations)", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "demand_coefft", "Demand coefficient for inter-industry interactions", "", XML_TYPE_FLOAT);
    
    return;
}

void HumanPrm_XML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Racial_Group_Properties", "", "", "");

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "estab_pop", "Initial total population per ethnic group", "people", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "gdp_per_cap", "GDP per capita per ethnic group", "$/person", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "max_death_rate", "Maximum mortality rate per ethnic group", "month-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "min_death_rate", "Minimum mortality rate per ethnic group", "month-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "birthrate", "Birth rate per ethnic group", "month-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "in_migration", "Immigration rate per ethnic group", "month-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "max_unemployed_mig_rate", "Maximum emigration rate if unemployed per ethnic group", "month-1", XML_TYPE_FLOAT);

    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "max_pop_density", "Maximum population density", "people m-2", XML_TYPE_FLOAT, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "min_pop_density", "Minimum population density", "people m-2", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "pop_grad_denom", "Denominator (weighting) of population density gradient for seeing if people need to spread out", "", XML_TYPE_FLOAT, "1.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "influence_dist", "Influence distance", "m", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_edge", "Edge density", "people m-2", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "max_unemployment", "Maximum relative unemployment rate", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "min_mig_rate", "Minimum migration rate", "month-1", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "max_mig_rate", "Maximum migration rate", "month-1", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "starve_scalar", "Starvation scalar", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "econ_multiplier", "Economic multiplier", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_urban", "Economic multiplier", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tot_population", "Total population", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "avg_family_size", "Average family size", "people", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_family_travelling", "Proportion of the family travelling with the bread winner", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tot_prop_urban_inc", "Rate of increase or urban population", "month-1", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_maturing", "Proportion of the population maturing", "", XML_TYPE_FLOAT, "0.0");

    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "urban_thresh", "Population density marking urban population", "people m-2", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "urban_use_density", "Urban use density", "people m-2", XML_TYPE_FLOAT, "0.0");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "exp_pop", "Exponential population equations (1) or not (0)", "", XML_TYPE_INTEGER, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flag_stochastic", "Stochastic population model (1) or not (0)", "", XML_TYPE_INTEGER, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flag_ethnic_migration", "Flag indicating whether there is racially based migration (1) or not (0)", "", XML_TYPE_INTEGER, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "max_iterations", "Maximum number of iterations in relocation and getting new jobs", "", XML_TYPE_INTEGER, "");

    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "indigenous_id", "Index of the indigenous group", "", XML_TYPE_INTEGER, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "rural_ethnic_id", "Index of the rural mobile ethnic group", "", XML_TYPE_INTEGER, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "fisher_ethnic_id", "Index of the primary fishing ethnic group", "", XML_TYPE_INTEGER, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "fishfarm_ethnic_id", "Index of the primary aquaculture ethnic group", "", XML_TYPE_INTEGER, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "fishfarm_ethnic_id", "Index of the primary aquaculture ethnic group", "", XML_TYPE_INTEGER, "");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "community_id", "Index of the occupation id that is the general community id", "", XML_TYPE_INTEGER, "");
    
}

void TerrestrialPrm_XML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode, childGroupNode;
    
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Terrestrial_Landuse_Properties", "", "", "");
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Tourism_Related", "Tourism parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "base_tourism", "Base tourism demand", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "beach_alpha", "Tourism exponent in the demand function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "beach_beta", "Tourism constant in the demand function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_temp_Const", "Tourism demand relationship - constant for temperature term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_temp_Coefft", "Tourism demand relationship - coefficient for temperature term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_temp_Exp", "Tourism demand relationship - exponent for temperature term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_rain_thresh", "Tourism demand relationship - rainfall threshold term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_rain_pow", "Tourism demand relationship - power in rainfall threshold term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_rain_effectA", "Tourism demand relationship - numerator for rainfall ratio term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_rain_effectB", "Tourism demand relationship - denominator for rainfall ratio term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Tour_rain_effectC", "Tourism demand relationship - rainfall offset term", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "tour_distance", "Tourism travel/tour distance", "m", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Agriculture_Related", "Agricultural parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "edge_prod", "Marginal edge production of agricultural land", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "ag_suit_npp", "Agricultural suitability of net primary production (scalar of NPP vs maximum useful NPP) - NPP term in the agricultural production function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "max_ag_suit", "Maximum agricultural net primary production level in NPP term in the agricultural production function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "ag_suit_slope", "Agricultural suitability based on slope of the land (conefficient for the slope term in the agricultural production function)", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "ag_suit_flow", "Agricultural suitability based on river flow (conefficient for flow term in the agricultural production function)", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "ag_suit_soils", "Agricultural suitability based on soil type (conefficient for soil term in the agricultural production function)", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "prop_land_harvested", "Proportion of crop harvested", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "processing_loss", "Proportion of crop harvested that is lost as waste", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "origin_shift", "Origin shift in crop production relationship", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "slope_yield", "Exponent of the slope term in the crop production relationship", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "max_yield", "Maximum yield (crop production)", "", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Forest_Related", "Forest parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "rel_trunk_density", "Relative trunk density in forests", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "prop_selective", "Proportion of forest logged if being selective", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "forest_growth_rate", "Forest growth rate", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "forest_mort_rate", "Forest mortality rate", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "max_prod_per_area", "Maximum production rate per area", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "min_prod_per_area", "Minimum production rate per area", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "age_harvest", "Age when trees old enough to harvest (especially for plantations)", "yr", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "age_fully_mature", "Age when trees mature", "yr",  XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "min_forest_cover", "Minimum forest cover", "",  XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "state3_num_neigh_thresh", "Threshold neighbourhood level for forest increase in state (towards climax community)", "",  XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "prop_harvest", "Proportion of forest harvested (likelihood of harvest)", "",  XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "processing_efficiency", "Logging efficiency of harvest", "",  XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "harvest_per_area_wood", "Harvest per area of wood logged", "tonnes m-2",  XML_TYPE_FLOAT);
    
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "forest_state_change", "Forest state change transition trigger - crop to shrub", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "forest_state_change2", "Forest state change transition trigger - from forest to crop", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "forest_state_change3", "Forest state change transition trigger - from shrub to forest", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "selective_logging", "flag indicating selective forestry (1) or not (0)", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "non_lethal_harvest", "flag indicating non lethal harvest (rubber tapping etc) (1) or not (0)", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "max_density_inc_rate", "Maximum vegetation increase rate - for use in suitabilty calculations", "", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Vege_Related", "Native vegetation parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "npp_temp_const", "Constant in temperature component of the net primary production term for native vegetation", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "npp_tempA", "Exponent in temperature component of the net primary production term for native vegetation", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "npp_tempB", "Scalar for reference value in the temperature component of the net primary production term for native vegetation", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "npp_thresh", "Maximum net primary production rate for the native vegetation", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "npp_rain_const", "Constant in rainfall term of net primary production relationship for the native vegetation", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "npp_rain_coefft", "Coefficient in rainfall term of net primary production relationship for the native vegetation", "", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Ecosystem_Service_Related", "Ecosystem service related parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "disturb_rate_pop", "Disturbance rate based on human population density", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "ecoservice_deg_factor", "Ecosystem service degradation rate based on human population density", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "water_value_param", "Value of water as ecosystem service", "$ / Flow month-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "max_ecoservice_value", "Maximum ecosystem service value", "$", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "min_ecoservice_value", "Minimum ecosystem service value", "$", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "ecoserv_value", "base ecosystem service value", "$", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Aquaculture_Related", "Aquaculture parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "growrate_farmedfish", "Growth rate of farmed fish", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "farmedfish_mort", "Farmed fish background mortality rate", "month-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "age_harvest_pen", "Age of fish when the pen is harvested", "yrs", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "prop_guts", "Proportion of biomass lost as weight (as guts)", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "harvest_buffer", "Buffer on harvest of pen", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "logo_aquaculture", "flag indicating whether using logo version of aquaculture (1) or base atlantis form (0)", "",  XML_TYPE_INTEGER);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Fisheries_Related", "Fisheries parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "cruise_distance", "Cruise distance", "m", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "fish_growth_rate", "Target fish growth rate", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "carrying_capacity", "Fish stock carrying capacity", "tonnes", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "fish_production_mu", "Mu in Bmsy calculation", "", XML_TYPE_FLOAT);

    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "logo_min_cpue", "Minimum CPUE defining target threshold band", "tonnes day-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "logo_max_cpue", "Maximum CPUE defining target threshold band", "tonnes day-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "prop_effort_shift", "Proportional effort shift if exceed CPUE band", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "effort_per_fisher", "Effort per fisher", "days day-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "fuel_effect", "Fuel effect on effort allocation distance scalar", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "logo_fishing", "flag indicating whether using logo version of fishing (1) or base atlantis form (0)", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "stochastic_harvest", "flag indicating whether using stochastic fishing searches (1) or not (0)", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "logo_fishery_id", "index indicating which Atlantis fishery is the logo fishery", "",  XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "logo_use_quota", "Flag indicating whether logo fishery uses quota management (1) or not (0)", "",  XML_TYPE_INTEGER);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Carbon_Related", "Carbon parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "C_value", "Initial C price", "$ tonne-1", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "prop_C", "Proportion of biomass that is carbon", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "used_blue_econ_thresh", "Blue economy carbon threshold", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "used_blue_econ_opt", "Blue economy carbon optimal", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "blue_econ_thresh", "Blue economy threshold point", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "blue_econ_opt", "Blue economy optimal point", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "blue_econ_on", "Flag indicating whether blue economy aspects are on (1) or not (0)", "", XML_TYPE_INTEGER);

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Economics_Related", "Economic parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "gdp_demand", "Whether the economy uses dynamic industy demand (1) or not (0)", "", XML_TYPE_INTEGER);

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Ports_Related", "Ports parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "shipload_thresh_inc", "Level of shipping where port infrastructure expanded", "ship movements", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Mining_Related", "Mining parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "mining_truck_radius", "Mining truck distance", "m", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "dwindling_mineral_level", "Mineral level were resources are dwindling", "m", XML_TYPE_FLOAT);

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Climate_Related", "Climate drivers parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "tot_temp_inc", "Total temperature increases", "deg C", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Rain_coefftA", "Coefficient of squared term in the storm function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Rain_coefftB", "Coefficient of singular term in the storm function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "Rain_coefftC", "Coefficient of constant in the storm function", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "avg_rain_per_storm", "Average rainfall per storm", "mm", XML_TYPE_FLOAT);
    
    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Soil_Related", "Soil parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "soil_deg_rate", "Soil degradation by urban development", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "soil_regen_rate", "Soil regeneration by forests", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "min_use_impact", "Minimum impact due to human activities", "", XML_TYPE_FLOAT);

    childGroupNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Oil_Related", "Oil parameters", "", "");
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "well_head_price", "Well head price", "$/barrel", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, childGroupNode, "thresh_undiscovered", "Thresholdof undiscovered reserves where stop looking", "", XML_TYPE_FLOAT);
    
}

/**
 * \brief Create a node for each land use.
 */
void Create_Industry_XMLNodes(MSEBoxModel *bm,  xmlNodePtr parent) {
    int index, nu;
    
    /* Create a node for each functional group*/
    for (nu = 0; nu < tot_num_land_uses; nu++) {
        index = TerrestrialPrms.IndustryIds[nu];
        Util_XML_Create_Node(ATLANTIS_INDUSTRY_ATTRIBUTE, parent, IndustryArray[index].industryCode, "", "", "");
    }
    
}

/**
 * \brief Get the industryIndex. Then set the node under the given parent where the name is the industry with the given value.
 *
 */
void Industry_NodeXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr, char *paramStr) {
    int index;
    char *industryStr;
    
    /* Get the fishery index based on the str value */
    industryStr = str + strlen(paramStr);
    
    if (industryStr == NULL) {
        quit("Industry_NodeXML - str not of the correct format %s in file %s", str, fileName);
    }
    index = Util_Get_Industry_Index(bm, industryStr);
    
    Util_XML_Set_Node_Value(ATLANTIS_INDUSTRY_ATTRIBUTE, parent, IndustryArray[index].industryCode, valueStr);
}

void Suitability_Slope_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_slope");
}
void Suitability_Elevation_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_elev");
}
void Suitability_Weight_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_weights");
}
void Suitability_Demand_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_demand");
}
void Suitability_NumBox_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_num_box");
}
void LandDensity_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "land_dens_sensitivity");
}
void LandQuality_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "land_qual_sensitivity");
}
void SectorDensity_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "sector_use_density");
}
void SuitabilityTenure_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_tenure");
}
void SuitabilityCap_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_cap");
}
void SuitabilityRain_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_rain");
}

// Suitabiity weightings readin
void SuitabilityWeightAtlas_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_atlas");
}
void SuitabilityWeightAct_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_actual");
}
void SuitabilityWeightTenure_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_tenure");
}
void SuitabilityWeightCap_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_tenure");
}
void SuitabilityWeightZone_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_zone");
}
void SuitabilityWeightRain_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_rain");
}
void SuitabilityWeightSlope_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_slope");
}
void SuitabilityWeightElev_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_wgt_elev");
}
void SuitabilityAtlasGrass_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_atlas_grass");
}
void SuitabilityAtlasShrub_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_atlas_shrub");
}
void SuitabilityAtlasTree_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_atlas_tree");
}
void SuitabilityAtlasCrop_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_atlas_crop");
}
void SuitabilityAtlasUrban_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_atlas_urban");
}

// Actual suitability of land type for land use - factor read-in
void SuitabilityActBeach_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_beach");
}
void SuitabilityActWetland_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_wetland");
}
void SuitabilityActForest_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_forest");
}
void SuitabilityActPlantn_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_plantn");
}
void SuitabilityActCrop_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_crop");
}
void SuitabilityActAquaC_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_aquacult");
}
void SuitabilityActUrban_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_urban");
}
void SuitabilityActTourism_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_tourism");
}
void SuitabilityActMining_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_mining");
}
void SuitabilityActServices_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_act_services");
}

//Biozone suitability factors - load
void SuitabilityBioZoneForest_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_biozone_forest");
}
void SuitabilityBioZoneWetland_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_biozone_wetland");
}
void SuitabilityBioZoneUrban_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "suit_biozone_urban");
}

/**
 * \brief Load the suitability relayed vectors.
 *
 */
void SuitabilitiesPrm_XML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Suitability_Properties", "", "", "");

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "elev_bands", "Elevation bands", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "num_elev_levels", "Number of elevation bands", "", XML_TYPE_INTEGER);
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "suit_curve_type", "Suitability curve type", "", XML_TYPE_INTEGER, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "suit_curve_a", "Suitability curve constant", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "suit_curve_b", "Suitability curve coefficient", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "suit_curve_c", "Suitability curve exponent", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "suit_curve_d", "Suitability curve other coefficient", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "neighbour_radius", "Suitability neighbourhood radius", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "max_suitability", "Max suitability", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_comply", "Suitability proportion complying", "", XML_TYPE_FLOAT, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "wetland_thresh_depth", "Suitability wetland threshold depth", "", XML_TYPE_FLOAT, "");
    
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "slope_thresh", "Slope definitons - need K_num_suit_slopes entries", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "slope_index", "Slope indices - need K_num_suit_slopes entries", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "rain_thresh", "Rainfall band definitons - need K_num_suit_rain_class entries", "", XML_TYPE_FLOAT);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "rain_index", "Rainfall indices - need K_num_suit_rain_class entries", "", XML_TYPE_INTEGER);

    Parse_File(bm, fp, fileName, groupingNode, "SuitabilitySlope", "^suit_slope", "Suitability per land use of different slope angles", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, Suitability_Slope_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityElev", "^suit_elev", "Suitability per elevation band", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, Suitability_Elevation_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeights", "^suit_weights", "Suitability weightings per land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, Suitability_Weight_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityDemand", "^suit_demand", "Suitability demand per land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, Suitability_Demand_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityNumBox", "^suit_num_box", "Suitability numbers per land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, Suitability_NumBox_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "LandDensitySensitivity", "^land_dens_sensitivity", "Sensitivity of land use to density", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, LandDensity_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "LandQualitySensitivity", "^land_qual_sensitivity", "Sensitivity of land use to quality", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, LandQuality_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SectorUseDensity", "^sector_use_density", "Sector use density", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SectorDensity_XMLFunction);
    
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightAtlas", "^suit_wgt_atlas", "Suitability weighting factors - atlas factor", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightAtlas_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightAct", "^suit_wgt_actual", "Suitability weighting factors - actual use factor", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightAct_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightTenure", "^suit_wgt_tenure", "Suitability weighting factors - land tenure", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightTenure_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightCap", "^suit_wgt_cap", "Suitability weighting factors - capacity", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightCap_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightZone", "^suit_wgt_zone", "Suitability weighting factors - zoning", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightZone_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightRain", "^suit_wgt_rain", "Suitability weighting factors - rain", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightRain_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightSlope", "^suit_wgt_slope", "Suitability weighting factors - slope", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightSlope_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityWeightElev", "^suit_wgt_elev", "Suitability weighting factors - elevations", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityWeightElev_XMLFunction);
    
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityAtlasGrass", "^suit_atlas_grass", "Suitability atlas - grassland", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityAtlasGrass_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityAtlasShrub", "^suit_atlas_shrub", "Suitability atlas - shrubland", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityAtlasShrub_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityAtlasTree", "^suit_atlas_tree", "Suitability atlas - forest", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityAtlasTree_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityAtlasCrop", "^suit_atlas_crop", "Suitability atlas - cropland", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityAtlasCrop_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityAtlasUrban", "^suit_atlas_urban", "Suitability atlas - urban", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityAtlasUrban_XMLFunction);
    
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActBeach", "^suit_act_beach", "Suitability of beach for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActBeach_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActWetland", "^suit_act_wetland", "Suitability of wetlands for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActWetland_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActForest", "^suit_act_forest", "Suitability of forests for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActForest_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActPlantn", "^suit_act_plantn", "Suitability of plantations for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActPlantn_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActCrop", "^suit_act_crop", "Suitability of cropland for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActCrop_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActAquaC", "^suit_act_aquacult", "Suitability of aquaculture for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActAquaC_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActUrban", "^suit_act_urban", "Suitability of urban areas for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActUrban_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActTourism", "^suit_act_tourism", "Suitability of tourism for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActTourism_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActMining", "^suit_act_mining", "Suitability of mining for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActMining_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityActServices", "^suit_act_services", "Suitability of services area for that land use", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityActServices_XMLFunction);
    
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityTenure", "^suit_tenure", "Suitability tenure factors", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityTenure_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityCap", "^suit_cap", "Suitability capacity factors", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityCap_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityRain", "^suit_rain", "Suitability precipitation factors", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityRain_XMLFunction);
    
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityBioZoneForest", "^suit_biozone_forest", "Suitability biozone forest factors", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityBioZoneForest_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityBioZoneWetland", "^suit_biozone_wetland", "Suitability biozone wetland factors", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityBioZoneWetland_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SuitabilityBioZoneUrban", "^suit_biozone_urban", "Suitability biozone urban factors", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SuitabilityBioZoneUrban_XMLFunction);
    
}

void ShippingPrm_XML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    int sz;
    char prmString[BMSLEN];
    char noteString[BMSLEN];
    
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Shipping_Properties", "", "", "");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "collision_scalar", "Collision scalar for shipping accidents", "", XML_TYPE_INTEGER, "");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "avoid_scalar", "Avoidance scalar for shipping accidents", "", XML_TYPE_INTEGER, "");

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^vessel_size", "Size of vessel classes", "m", XML_TYPE_INTEGER);

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^noise_by_size", "Noise levels per size of vessel", "dB", XML_TYPE_FLOAT);

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^light_by_size", "Light pollution levels per size of vessel", "lux", XML_TYPE_FLOAT);
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        sprintf(prmString,"^flag_vessel_size%d_change",sz);
        sprintf(noteString,"Flag indicating whether vessel size class %d will change",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);

        sprintf(prmString,"^num_vessel_size%d_change",sz);
        sprintf(noteString,"Flag indicating number of vessel size class %d changes",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);

        sprintf(prmString,"^start_vessel_size%d_change",sz);
        sprintf(noteString,"Start day for vessel class %d size change",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);

        sprintf(prmString,"^period_vessel_size%d_change",sz);
        sprintf(noteString,"Period over which vessel class %d size change occurs",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);

        sprintf(prmString,"^mult_vessel_size%d_change",sz);
        sprintf(noteString,"Multiplier for vessel class %d change",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_FLOAT);

        sprintf(prmString,"^flag_vessel_emission%d_change",sz);
        sprintf(noteString,"Flag indicating whether vessel emissions for size class %d will change",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);

        sprintf(prmString,"^num_vessel_emission%d_change",sz);
        sprintf(noteString,"Flag indicating number of changes in vessel emissions for size class %d",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);
        
        sprintf(prmString,"^start_vessel_emission%d_change",sz);
        sprintf(noteString,"Start day for emissions change for vessel size class %d",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);
        
        sprintf(prmString,"^period_vessel_emission%d_change",sz);
        sprintf(noteString,"Period of emissions change for vessel size class %d",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_INTEGER);
        
        sprintf(prmString,"^mult_vessel_emission%d_change",sz);
        sprintf(noteString,"Multiplier emissions change for vessel size class %d",sz);
        Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, prmString, noteString, "", XML_TYPE_FLOAT);
        
    }
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^flag_ship_solidwaste_change", "Flag indicating whether vessel solid waste production rate will change", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^num_solidwaste_change", "Flag indicating number of changes in vessel solid waste production rate", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^start_solidwaste_change", "Start day for solid waste changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^period_solidwaste_change", "Period of solid waste changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^mult_solidwaste_change", "Multiplier setting solid waste changes for shipping", "", XML_TYPE_FLOAT);
    
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^flag_ship_liquidwaste_change", "Flag indicating whether vessel liquid waste production rate will change", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^num_ship_liquidwaste_change", "Flag indicating number of changes in vessel noise production rate", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^start_liquidwaste_change", "Start day for liquid waste changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^period_liquidwaste_change", "Period of liquid waste changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^mult_liquidwaste_change", "Multiplier setting liquid waste changes for shipping", "", XML_TYPE_FLOAT);
    
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^flag_ship_noise_change", "Flag indicating whether vessel noise levels will change", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^num_ship_noise_change", "Flag indicating number of changes in vessel noise production rate", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^start_noise_change", "Start day for noise changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^period_noise_change", "Period of noise changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^mult_noise_change", "Multiplier setting noise changes for shipping", "", XML_TYPE_FLOAT);

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^Ship_channels", "Flag indicating what kind of shipping channel in the box", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^AccessPoints", "Flag indicating what kind of access points are in the box", "", XML_TYPE_INTEGER);

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^flag_ship_channels_change", "Flag indicating whether vessel shipping channels will change", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^num_ship_channels_change", "Flag indicating number of changes in shipping channels", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^start_channels_change", "Start day for channel changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^period_channels_change", "Period of channel changes for shipping", "", XML_TYPE_INTEGER);
    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^mult_channels_change", "Multiplier setting channel changes for shipping", "", XML_TYPE_FLOAT);
    
}

/* Settlement related industry arrays */

void SettlementOperators_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "num_operators_industry");
}
void SettlementBeds_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "prop_beds_industry");
}
void SettlementEmployed_XMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
    Industry_NodeXML(bm, fileName, parent, str, valueStr, "num_employed_industry");
}



void SettlementPrm_XML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    xmlNodePtr groupingNode;
    
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Settlement_Properties", "", "", "");

    Parse_File(bm, fp, fileName, groupingNode, "SettlementOperators", "^num_operators", "Number of operators for that land use per settlement", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SettlementOperators_XMLFunction);
    Parse_File(bm, fp, fileName, groupingNode, "SettlementBeds", "^prop_beds", "Proportion of employees living locally per industry", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SettlementBeds_XMLFunction);

    Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "^ethnic_prop", "Proportion of population per ethnic group", "", XML_TYPE_FLOAT);

    Parse_File(bm, fp, fileName, groupingNode, "SettlementEmployed", "^num_employed", "Number of employed people for that land use per settlement", "", XML_TYPE_FLOATARRAY, tot_num_land_uses, TRUE, Create_Industry_XMLNodes, SettlementEmployed_XMLFunction);
    
}


void Convert_Industry_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
    xmlDocPtr doc;
    xmlNodePtr rootnode, attributeGroupNode;
    FILE *fp;
    
    /* Init libxml */
    xmlInitParser();
    LIBXML_TEST_VERSION
    
    if ((fp = Open_Input_File(bm->inputFolder,fileName, "rt")) == NULL) {
        quit("Cannot open industry input file %s%s\n", bm->inputFolder, fileName);
    }
    
    doc = xmlNewDoc((unsigned char *) "1.0");
    if (doc == NULL) {
        fprintf(stderr, "Document not created successfully. \n");
        return;
    }
    
    rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisIndustry", NULL);
    xmlDocSetRootElement(doc, rootnode);
    
    IndustryParamsXML(bm, fp, fileName, doc, rootnode);
    HumanPrm_XML(bm, fp, fileName, doc, rootnode);
    TerrestrialPrm_XML(bm, fp, fileName, doc, rootnode);
    SuitabilitiesPrm_XML(bm, fp, fileName, doc, rootnode);
    ShippingPrm_XML(bm, fp, fileName, doc, rootnode);
    SettlementPrm_XML(bm, fp, fileName, doc, rootnode);
    
    attributeGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode->doc->children, "Industry_Flags");
    if (attributeGroupNode == NULL)
        quit("Industry_Flags attribute group not found in input file %s.\n", fileName);
    
    /* Save to the output file */
    xmlSaveFormatFileDestFolder(bm->destFolder, outputFileName, doc, 1);
    xmlFreeDoc(doc);
    fclose(fp);
    
    /* Shutdown libxml */
    xmlCleanupParser();
    return;
}
