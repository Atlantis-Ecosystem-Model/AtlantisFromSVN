/*
 * Util_Industry_XML.c
 *
 *  Created on: 01/02/2010
 *      Author: bec
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <assert.h>
#include <atlantisboxmodel.h>
#include <atIndustryLib.h>
#include <atUtilLib.h>


IndustParamStruct IndustryParamsArray[numIndustryParams] =
{
    
    /** Industry Flags */
    
    // Industry parameters needed for all industries
    { "FLAG_EMISSION_RATE", emission_rate_id, "EmissionRate_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_SOLIDWASTE_RATE", solidwaste_rate_id, "SolidWaste_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_LIQUIDWASTE_RATE", liquidwaste_rate_id, "LiquidWaste_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_DEGRADE_RATE", degrade_rate_id, "DegradeRate_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_RESOURCE_PRICE", resource_price_id, "ResourcePrices_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_INDUST_COST", cost_id, "IndustOtherCost_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_INDUST_INFRA_COST", infrastruct_cost_id, "IndustInfrastCost_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_INDUST_INFRA_INVEST", infrastruct_invest_orig_id, "IndustInfrastInvest_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_INDUST_DEPRECIATION", depreciation_rate_id, "IndustDepreciation_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_INDUST_CV", CV_id, "IndustCV_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_INFRADAMAGE_RATE", infrastruct_damage_rate_id, "InfrastDamageRate_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_OPDAMAGE_RATE", op_damage_rate_id, "OpDamageRate_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_OP_PER_AREA", op_per_area_id, "OperatorPerArea_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_RISK_THRESH", risk_thresh_id, "RiskThresh_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_CARGO", cargo_size_id, "CargoSize_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_PROP_EXPORT", prop_export_id, "PropExport_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_SHIP_SIZE", ship_size_id, "ShipSize_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_CONSTRUCT", construct_period_id, "ConstructPeriod_", no_checking, 1, ALL_INDUSTRY },
    
    { "FLAG_SALARY", avg_annual_salary_id, "IndustSalary_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_PROPHOUSING", prop_localhousing_id, "PropLocalHousing_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_TRADEABLE", flag_tradeable_id, "IndustTrade_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_DOMESTIC_K", domestic_k_id, "DomesticK_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_WEALTH_C", wealth_coeffts_id, "WealthCoefft_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_DOMESTIC_C", domestic_coeffts_id, "DomesticCoefft_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_MAX_ECON_GROW", max_econ_growrate_id, "MaxEconGrowth_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_SECTOR_IMPORT", sector_import_id, "SectorImport_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_IMPORT_COEFFT", import_coefft_id, "ImportCoefft_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_EMPLOY_COEFFT", employ_coefft_id, "EmployCoefft_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_NUM_JOBS", tot_num_jobs_id, "TotNumJobs_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_NUM_EMPLOYED", tot_employed_id, "TotEmployed_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_STD_CREW", std_crew_id, "StdCrew_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_EFF_PER_OP", effort_per_operator_id, "EffortPerOp_", no_checking, 1, ALL_INDUSTRY },
    { "FLAG_TOT_MAX_SUIT", max_tot_suit_id, "TotMaxSuit_", no_checking, 1, ALL_INDUSTRY },

    { "FLAG_TRADE_WGT", trades_weighting_id, "Trade_Wgt_", no_checking, 1, ALL_INDUSTRY },

    // Renewable resource users parameters
    { "FLAG_MAX_OP_PER_AREA", max_op_per_area_id, "MaxOperatorPerArea_", no_checking, 1, RENEWABLE_INDUSTRY },
    
    // Aquaculture parameters
    { "FLAG_OP_PER_WORKER", op_per_worker_id, "OperatorPerWorker_", no_checking, 1, ONLY_AQUACULT },
    { "FLAG_SITE_AREA", site_area_id, "SiteArea_", no_checking, 1, ONLY_AQUACULT },
    { "FLAG_OP_CAPACITY", op_capacity_id, "OperatorCapacity_", no_checking, 1, ONLY_AQUACULT },
    { "FLAG_AQUA_CONSTA", constA_id, "AquacultConstA_", no_checking, 1, ONLY_AQUACULT },
    { "FLAG_AQUA_CONSTB", constB_id, "AquacultConstB_", no_checking, 1, ONLY_AQUACULT },
    { "FLAG_AQUA_STOCK", stocking_rate_id, "AquacultStocking_", no_checking, 1, ONLY_AQUACULT },
    { "FLAG_AQUA_WASTE", prop_waste_id, "AquacultPropWaste_", no_checking, 1, ONLY_AQUACULT },
    
    // Fisheries parameters
    { "FLAG_FISH_MAXJOB", max_op_employees_id, "FishingMaxEmploy_", no_checking, 1, ONLY_FISHING },

    // Tourism parameters
    { "FLAG_VISIT_PER_OP_ECO", visits_per_op_eco_id, "VisitPerOpEco_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_CROWD_ECO", crowding_factor_eco_id, "CrowdingEco_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_EMISSIONS_ECO", emissions_eco_id, "EmissionsEco_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_LANDFILL_ECO", landfill_eco_id, "LandFillEco_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_SEWAGE_ECO", sewage_eco_id, "SewageEco_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_VISIT_PER_OP_VAN", visits_per_op_van_id, "VisitPerOpVan_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_CROWD_VAN", crowding_factor_van_id, "CrowdingVan_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_EMISSIONS_VAN", emissions_van_id, "EmissionsVan_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_LANDFILL_VAN", landfill_van_id, "LandFillVan_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_SEWAGE_VAN", sewage_van_id, "SewageVan_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_VISIT_PER_OP_MASS", visits_per_op_mass_id, "VisitPerOpMass_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_CROWD_MASS", crowding_factor_mass_id, "CrowdingMass_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_EMISSIONS_MASS", emissions_mass_id, "EmissionsMass_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_LANDFILL_MASS", landfill_mass_id, "LandFillMass_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_SEWAGE_MASS", sewage_mass_id, "SewageMass_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_TEMP_COEFFT", temp_coefft_id, "TourTempCoefft_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_ENV_COEFFT", env_coefft_id, "TourEnvCoefft_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_ENV_EXPECT", env_expectation_id, "TourEnvExpect_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_INFRA_COEFFT", infrastruct_coefft_id, "TourInfrastCoefft_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_INFAR_EXPECT", infrastruct_expectation_id, "TourInfrastExpect_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_COMPETE", competition_coefft_id, "TourCompeteCoefft_", no_checking, 1, ONLY_TOURISM },
    { "FLAG_TOUR_THRESH", state_change_id, "TourBedThresh_", no_checking, 1, ONLY_TOURISM },

    { "FLAG_ACTIVITY_DAMAGE", activity_damage_rate_id, "TourActDamage_", no_checking, 1, ONLY_TOURISM },

    // Extractive industries (energy, mining, logging etc)
    { "FLAG_EXTRACT", extraction_rate_id, "IndustExtractRate_", no_checking, 1, EXTRACTIVE_INDUSTRY },
    
    // Non-renewable industries (oil, mining etc)
    { "FLAG_EXPLORE_COST", explore_cost_id, "ReserveExploreCost_", no_checking, 1, NONRENEW_N_HEAVY_INDUSTRY},
    { "FLAG_EXPLORE_COEFFT", reserve_explore_coefft_id, "ReserveExplore_", no_checking, 1, NONRENEW_N_HEAVY_INDUSTRY},
    { "FLAG_RESERVE_COEFFT", reserve_coefft_id, "ReserveCoefft_", no_checking, 1, NONRENEW_N_HEAVY_INDUSTRY},
    { "FLAG_VAR_COEFFT", var_id, "ReserveVar_", no_checking, 1, NONRENEW_N_HEAVY_INDUSTRY},
    { "FLAG_SHORTRUN_COEFFT", short_run_coefft_id, "ShortRunCoefft_", no_checking, 1, NONRENEW_N_HEAVY_INDUSTRY},
    { "FLAG_MARKET", market_coefft_id, "MarketCoefft_", no_checking, 1, NONRENEW_N_HEAVY_INDUSTRY },
    
    // Heavy industries (oil, heavy industry)
    { "FLAG_HVY_OP_COEFFT", operational_coefft_id, "HvyOpCoefft_", no_checking, 1, HEAVY_INDUSTRY },
    { "FLAG_HVY_ADJUST", adjust_speed_id, "HvyAdjustSpeed_", no_checking, 1, HEAVY_INDUSTRY },
    { "FLAG_HVY_OP_COST", base_op_cost_id, "HvyOpCost_", no_checking, 1, HEAVY_INDUSTRY },
    { "FLAG_HVY_PROD_COEFFT", prod_coefft_id, "HvyProdCoefft_", no_checking, 1, HEAVY_INDUSTRY },
    { "FLAG_HVY_DAM_COST", damage_cost_id, "HvyDamageCost_", no_checking, 1, HEAVY_INDUSTRY },
    { "FLAG_HVY_CREW", crew_per_prod_id, "HvyCrewPreProd_", no_checking, 1, HEAVY_INDUSTRY },
    { "FLAG_HVY_BIAS", bias_id, "HvyBias_", no_checking, 1, HEAVY_INDUSTRY },
    
    //Oil
    { "FLAG_OIL_RESPROD", reserve_prod_coefft_id, "OilProdCoefft_", no_checking, 1, ONLY_OIL },
    { "FLAG_OIL_DEMAND", init_demand_id, "OilInitDemand_", no_checking, 1, ONLY_OIL },
    { "FLAG_OIL_CONSUME", consume_coefft_id, "OilConsumeCoefft_", no_checking, 1, ONLY_OIL },
    { "FLAG_OIL_DEMAND_GROW", demand_growth_rate_id, "OilDemandGrow_", no_checking, 1, ONLY_OIL },
    { "FLAG_OIL_PROVED", proved_reserves_id, "OilProvedReserve_", no_checking, 1, ONLY_OIL },
    
    // Energy - but potentially all industries
    { "FLAG_INDUST_TECH_EFF", tech_efficiency_rate_id, "IndustTechEffect_", no_checking, 1, ONLY_ENERGY },
    { "FLAG_OIL_PROP_DEMAND", prop_national_demand_id, "OilPropNationDemand_", no_checking, 1, ONLY_ENERGY },
    { "FLAG_PRICE_COEFFT", price_coefft_id, "ReservePrice_", no_checking, 1, ONLY_ENERGY},
    { "FLAG_PRICE_SUBCOEFFT", price_subcoefft_id, "SubPrice_", no_checking, 1, ONLY_ENERGY},
    { "FLAG_PTIME_COEFFT", ptime_coefft_id, "PTime_", no_checking, 1, ONLY_ENERGY},
    { "FLAG_PRICE_CONST", price_const_id, "PriceConst_", no_checking, 1, ONLY_ENERGY},
    { "FLAG_CROSS_COEFFT", cross_coefft_id, "CrossCoefft_", no_checking, 1, ONLY_ENERGY},
    
    // Services
    { "FLAG_UTIL_CAPACITY", prop_capacity_util_id, "UtilPropCapacity_", no_checking, 1, ONLY_SERVICES },
    { "FLAG_UTIL_CAPITAL", avg_life_capital_id, "UtilCapital_", no_checking, 1, ONLY_SERVICES },

    { "FLAG_INDUST2SERV", prop_indust_2_services_id, "PropIndustService_", no_checking, 1, ONLY_SERVICES },
    { "FLAG_SERV_CAP", service_cap_ratio_id, "ServCapRatio_", no_checking, 1, ONLY_SERVICES },
    { "FLAG_GRP_WGT", indust_grp_weighting_id, "IndustGrpWgt_", no_checking, 1, ONLY_SERVICES },
    
    // Shipping
    { "FLAG_VESSEL", vesselsize_id, "VesselSize_", no_checking, 1, ONLY_SHIPPING },
    { "FLAG_NOISE", noise_rate_id, "VesselNoise_", no_checking, 1, ONLY_SHIPPING }
    
};


static double Get_Industries_Node_Value(char *fileName, xmlNodePtr parent, int paramID, int industryIndex, IndustParamStruct *paramStruct) {
    
    double value;
    xmlNodePtr attributeNode;
    
    attributeNode = Util_XML_Get_Node(ATLANTIS_INDUSTRY_ATTRIBUTE, parent, IndustryArray[industryIndex].industryCode);
    
    if (attributeNode == NULL)
        quit("Error: Cannot find fishery parameter %s/%s in input file %s.\n", paramStruct[paramID].tag, IndustryArray[industryIndex].industryCode, fileName);
    
    // Sucessfully found parameter - convert to double, check and return.
    if(Util_XML_Get_Node_Value_Double(ATLANTIS_ATTRIBUTE, attributeNode, &value)){
        value = value* paramStruct[paramID].divider;
    }else{
        quit("Error: Cannot find fishery pa lrameter %s/%s in input file %s.\n", paramStruct[paramID].tag, IndustryArray[industryIndex].industryCode, fileName);
        
    }
    
    if (verbose > 1)
        printf("Fishery parameter: %s = %e\n", IndustryArray[industryIndex].industryCode, value);
    
    Check_Value(IndustryArray[industryIndex].industryCode, value, paramStruct[paramID].checkType, paramStruct[paramID].tag);
    
    return value;
}

int Util_XML_Get_Industry_Param_Index(IndustParamStruct array[], int size, int paramID) {
    int index;
    
    for (index = 0; index < size; index++) {
        if (array[index].paramID == paramID)
            return index;
    }
    
    quit("Util_XML_Get_Fishery_Param_Index - paramID %d is not recognised\n", paramID);
    return -1;
}


/**
 * \brief Read in the species parameters from the given file.
 *
 */
void Util_XML_Read_Industry_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID) {
    int industryIndex;
    xmlNodePtr attributeGroup;
    int index;
    char *nodeName;
    char errorString[STRLEN];
    
    /* Get the index of this paramID in the IndustryParamsArra structure - done this way so the
     * values in IndustryParamsArra don't have to be in any particular order
     */
    index = Util_XML_Get_Industry_Param_Index(IndustryParamsArray, numIndustryParams, paramID);
   
    if (verbose > 2)
        printf("Read industry parameters '%s'\n", IndustryParamsArray[index].tag);
    
    nodeName =  Util_Get_Node_Name(parent);
    sprintf(errorString, "%s/%s", nodeName, IndustryParamsArray[index].tag);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, IndustryParamsArray[index].tag);
    if (attributeGroup == NULL)
        quit("%s/%s attribute group not found in file %s.\n", parent->name, IndustryParamsArray[index].tag, fileName);
    
    switch (IndustryParamsArray[index].paramType) {            
        /* All industries */
        case ALL_INDUSTRY:
            for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
                IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            }
            break;
        case RENEWABLE_INDUSTRY:
            industryIndex = TerrestrialPrms.IndustryIds[job_agricult_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            
            industryIndex = TerrestrialPrms.IndustryIds[job_forestry_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_AQUACULT:
            industryIndex = TerrestrialPrms.IndustryIds[job_aquacult_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_FISHING:
            industryIndex = TerrestrialPrms.IndustryIds[job_fisheries_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_TOURISM:
            industryIndex = TerrestrialPrms.IndustryIds[job_tourism_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case EXTRACTIVE_INDUSTRY:
            industryIndex = TerrestrialPrms.IndustryIds[job_mining_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_ENERGY:
            industryIndex = TerrestrialPrms.IndustryIds[job_energy_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case NONRENEWABLE_INDUSTRY:
            industryIndex = TerrestrialPrms.IndustryIds[job_mining_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            
            industryIndex = TerrestrialPrms.IndustryIds[job_oil_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case NONRENEW_N_HEAVY_INDUSTRY:
            industryIndex = TerrestrialPrms.IndustryIds[job_mining_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);

            industryIndex = TerrestrialPrms.IndustryIds[job_oil_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);

            industryIndex = TerrestrialPrms.IndustryIds[job_heavyindustry_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case HEAVY_INDUSTRY:
            industryIndex = TerrestrialPrms.IndustryIds[job_heavyindustry_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            
            industryIndex = TerrestrialPrms.IndustryIds[job_oil_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_OIL:
            industryIndex = TerrestrialPrms.IndustryIds[job_oil_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_SHIPPING:
            industryIndex = TerrestrialPrms.IndustryIds[job_shipping_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
        case ONLY_SERVICES:
            industryIndex = TerrestrialPrms.IndustryIds[job_services_id];
            IndustryArray[industryIndex].params[paramID] = Get_Industries_Node_Value(fileName, attributeGroup, index, industryIndex, IndustryParamsArray);
            break;
            
    }
    
    free(nodeName);
    
}

/*
 * Read integer data into the given array.
 *
 */

void Util_XML_Read_Industry_Param_Int(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, int *targetArray, int size) {
    int industryIndex;
    xmlNodePtr attributeGroup;
    double *values = 0;
    int b;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readIndustryParamXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read industries integer parameters %s\n", paramName);
    
    for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
        if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, IndustryArray[industryIndex].industryCode, &values, size)
            == FALSE) {
            quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, IndustryArray[industryIndex].industryCode, fileName);
        }
        
        for (b = 0; b < size; b++) {
            targetArray[b] = (int) values[b];
        }
        free(values);
    }
    free(nodeName);
}

/*
 * Read data into the given array (doubles)
 *
 */
void Util_XML_Read_Industry_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, double *targetArray, int size, int industryIndex) {
    int b;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readIndustryParamXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read industries parameters %s\n", paramName);
    
    if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, IndustryArray[industryIndex].industryCode, &values, size)
        == FALSE) {
        quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, IndustryArray[industryIndex].industryCode, fileName);
    }
    
    for (b = 0; b < size; b++) {
        targetArray[b] = values[b];
    }
    
    free(values);
    free(nodeName);
}

/*
 * Read data into the given suitability array (doubles)
 *
 */
void Util_XML_Read_1D_Suitability_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, double *targetArray, int size) {
    int b;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readIndustryParamXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read industries parameters %s\n", paramName);
    
    if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, paramName, &values, size)
        == FALSE) {
        quit("Error: Unable to find parameter '%s' in input file %s\n", errorString, fileName);
    }
    
    for (b = 0; b < size; b++) {
        targetArray[b] = values[b];
    }
    
    free(values);
    free(nodeName);
}

void Util_XML_Read_2D_Suitability_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, double **targetArray, int size) {
    int b, nu;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char StringName[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    int size_nu = tot_num_land_uses;
    
    for (nu = 0; nu < size_nu; nu++) {
        sprintf(errorString, "%s/%s_%s", nodeName, paramName, SuitabilityNames[nu]);
        sprintf(StringName, "%s_%s", paramName, SuitabilityNames[nu]);
        
        attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
        if (attributeGroup == NULL)
            quit("readIndustryParamXML - %s attribute group not found.\n", errorString);
        
        if (verbose)
            printf("Read industries parameters %s_%s\n", paramName, SuitabilityNames[nu]);

        if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, StringName, &values, size) == FALSE) {
            quit("Error: Unable to find parameter '%s' in input file %s\n", errorString, fileName);
        }
        
        for (b = 0; b < size; b++) {
            targetArray[nu][b] = values[b];
        }
        free(values);
    }
    
    free(values);
    free(nodeName);
}

/*
 * Read data into the given settlement arrays (doubles)
 *
 */
void Util_XML_Read_2D_Settlements_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType) {
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char cityString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    int industryIndex, b, this_city;

    sprintf(errorString, "%s/%s", nodeName, paramName);
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);

    if (verbose)
        printf("Read serrlement double parameters %s\n", paramName);

    if(strcmp(paramName,"num_operators") == 0) {
        for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
            if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, IndustryArray[industryIndex].industryCode, &values, bm->K_max_active_cities)
                == FALSE) {
                quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, IndustryArray[industryIndex].industryCode, fileName);
            }
            
            for (b = 0; b < bm->K_max_active_cities; b++) {
                IndustryArray[industryIndex].num_operators[b] = (int) values[b];
            }
            free(values);
        }
 
        
    } else if(strcmp(paramName,"prop_beds") == 0) {

        for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
            if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, IndustryArray[industryIndex].industryCode, &values, bm->K_max_active_cities)
                == FALSE) {
                quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, IndustryArray[industryIndex].industryCode, fileName);
            }
            
            for (b = 0; b < bm->K_max_active_cities; b++) {
                IndustryArray[industryIndex].prop_bed_per_region[b] = (int) values[b];
            }
            free(values);
        }
        
    } else if(strcmp(paramName,"dorm_beds") == 0) {
        
        for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
            if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, IndustryArray[industryIndex].industryCode, &values, bm->K_max_active_cities)
                == FALSE) {
                quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, IndustryArray[industryIndex].industryCode, fileName);
            }
            
            for (b = 0; b < bm->K_max_active_cities; b++) {
                IndustryArray[industryIndex].dorm_beds[b] = (int) values[b];
            }
            free(values);
        }
        
    } else if(strcmp(paramName,"ethnic_prop") == 0) {
        
        for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
            
            sprintf(cityString, "city_%d", this_city);
            
            if (Util_XML_Read_Array_Double(ATLANTIS_CITY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, cityString, &values, bm->K_max_num_ethnic_groups)
                == FALSE) {
                quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, cityString, fileName);
            }
            
            for (b = 0; b < bm->K_max_num_ethnic_groups; b++) {
                Settlements[this_city].pop_prop[b] = (int) values[b];
            }
            free(values);
        }
        
    } else {
        
        for (industryIndex = 0; industryIndex < bm->K_max_num_occupations; industryIndex++) {
            if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, IndustryArray[industryIndex].industryCode, &values, bm->K_max_active_cities)
                == FALSE) {
                quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, IndustryArray[industryIndex].industryCode, fileName);
            }
            
            for (b = 0; b < bm->K_max_active_cities; b++) {
                Settlements[b].job[industryIndex].employed = (int) values[b];
            }
            free(values);
        }
        
        
    }
    
    free(nodeName);
    
}

/*
 * brief\ Reading in channels and access points
 *
 */

void Util_XML_Read_Ship_Infrastructure(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType) {
    int b;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readShippingParamXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read shupping industry parameters %s\n", paramName);
    
    if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, paramName, &values, bm->nbox)
        == FALSE) {
        quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, paramName, fileName);
    }

    if(strcmp(paramName,"Ship_channels") == 0) {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].channel_type = values[b];
        }
    } else if (strcmp(paramName,"Ship_routes") == 0) {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].ship_route = values[b];
        }
    } else {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.ramp = values[b];
        }
    }
    
    free(values);
    free(nodeName);
}


/*
 * brief\ Reading in oil relevant infrastructure
 *
 */

void Util_XML_Read_Oil_Reserves(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType) {
    int b;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readOilParamXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read oil industries parameters %s\n", paramName);
    
    if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, paramName, &values, bm->nbox)
        == FALSE) {
        quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, paramName, fileName);
    }
    
    if(strcmp(paramName,"Oil_operators") == 0) {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.oil_op_id = (int) values[b];
        }
    } else {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.reserve = values[b];
        }
    }
    
    free(values);
    free(nodeName);
}

/*
 * brief\ Reading in oil relevant infrastructure
 *
 */

void Util_XML_Soil_Map(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType) {
    int b;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readSoilParamXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read soil map parameters %s\n", paramName);
    
    if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, paramName, &values, bm->nbox)
        == FALSE) {
        quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, paramName, fileName);
    }
    
    if(strcmp(paramName,"Soil_Type") == 0) {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.soil_prod = values[b];
        }
    } else {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.ag_soil_suit = values[b];
        }
    }
    
    free(values);
    free(nodeName);
}


/*
 * brief\ Reading in vegetation maps
 *
 */

void Util_XML_LandUse_Map(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType) {
    int b;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char *nodeName =  Util_Get_Node_Name(parent);
    int fishery_index = TerrestrialPrms.logo_fishery_id;
    
    sprintf(errorString, "%s/%s", nodeName, paramName);
    
    attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
    if (attributeGroup == NULL)
        quit("readLandMapXML - %s attribute group not found.\n", errorString);
    
    if (verbose)
        printf("Read land use parameters %s\n", paramName);
    
    if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, paramName, &values, bm->nbox)
        == FALSE) {
        quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, paramName, fileName);
    }
    
    if(strcmp(paramName,"plantation_cover") == 0) {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.plantation_cover = values[b];
        }
    } else if(strcmp(paramName,"forest_cover") == 0) {
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.forest_cover = values[b];
        }
    } else if(strcmp(paramName,"crop_cover") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.crop_cover = values[b];
        }
    } else if(strcmp(paramName,"urban_cover") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.urban_cover = values[b];
        }
    } else if(strcmp(paramName,"beach_cover") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.beach_cover = values[b];
        }
    }  else if(strcmp(paramName,"wetland_cover") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.wetland_cover = values[b];
        }
    }  else if(strcmp(paramName,"watershed_id") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.watershed_id = (int) values[b];
        }
    } else if(strcmp(paramName,"city_id") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.city_id = (int) values[b];
        }
    } else if(strcmp(paramName,"num_pens") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.num_pens = (int) values[b];
        }
    } else if(strcmp(paramName,"num_tourism_present") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.num_tourism_present = (int) values[b];
        }
    } else if(strcmp(paramName,"num_mine_present") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.num_mine_present = (int) values[b];
        }
    } else if(strcmp(paramName,"num_service_present") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.num_service_present = (int) values[b];
        }
    } else if(strcmp(paramName,"fishing_effort") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->Effort[b][fishery_index] = values[b];
        }
    } else if(strcmp(paramName,"road_map") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.road = (int) values[b];
        }
    } else if(strcmp(paramName,"tourism_infrastructure") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.tourism_infrastructure = values[b];
        }
    } else if(strcmp(paramName,"service_capital") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.service_capital = values[b];
        }
    } else if(strcmp(paramName,"tourism_state") == 0){
        for (b = 0; b < bm->nbox; b++) {
            bm->boxes[b].land.tourism_state = values[b];
        }
    }
    
    free(values);
    free(nodeName);
}

/*
 * brief\ Reading in jobs per settlement
 *
 */

void Util_XML_Load_Jobs(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType) {
    int this_city, njobs;
    xmlNodePtr attributeGroup;
    double *values = 0;
    char errorString[STRLEN];
    char paramString[STRLEN];
    char *nodeName = Util_Get_Node_Name(parent);
    
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        sprintf(paramString, "%s_%d", paramName, this_city);
        sprintf(errorString, "%s/%s", nodeName, paramName);
    
        attributeGroup = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE, parent, paramName);
        if (attributeGroup == NULL)
            quit("readJobsXML - %s attribute group not found.\n", errorString);
    
        if (verbose)
            printf("Read load jobs per settlement %s\n", paramName);
    
        if (Util_XML_Read_Array_Double(ATLANTIS_INDUSTRY_ATTRIBUTE, fileName, errorString, attributeGroup, checkType, paramName, &values, bm->nbox) == FALSE) {
            quit("Error: Unable to find parameter '%s/%s' in input file %s\n", errorString, paramName, fileName);
        }
    
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            Settlements[this_city].job[njobs].employed = values[njobs];
        }
        
        free(values);
    }
    
    free(nodeName);
}
