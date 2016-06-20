/**
 * \ingroup atIndustryLib
 *	\file atindust_setup.c
 *	\brief The C file containing the land industry setup code.
 *
 *	\author Beth Fulton 3/12/2015
 *
 *	<b>Revisions:</b>
 *
 *
 */

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atIndustryLib.h>
#include <atUtilLib.h>
#include <convertXML.h>

/*************************************************************************/
// Prototypes

void Load_Rainfall_n_Airtemp(MSEBoxModel *bm, int b);
void Initialise_Forests(MSEBoxModel *bm, int b);
void Initialise_Urban_n_Industry(MSEBoxModel *bm, int b);
void Identify_Catchments_n_Rivermouths(MSEBoxModel *bm, int b);

/*************************************************************************//**/

/* Functions that are private to this file */
static void Setup_Industry_Param_Strings(MSEBoxModel *bm);
//static void Build_Industry_Species_Linkage(MSEBoxModel *bm, FILE *llogfp);
//static void Calculate_Age_Vulnerability(MSEBoxModel *bm, FILE *llogfp);
static void Build_Industry_Tracers(MSEBoxModel *bm);
static void Allocate_Industry_Memory(MSEBoxModel *bm);

void Set_Default_Industry_n_Land_Values(MSEBoxModel *bm);

/**
 * \brief Initialise the Industry module.
 */
void Industry_Init(MSEBoxModel *bm, FILE *llogfp) {
    char convertedXMLFileName[STRLEN];
    
    if(verbose)
        printf("Starting industry param read\n");

    if (bm->flagindustry_on < dyn_industry_model)  // Nothing to do here
        return;
    
    /* Read in the Industry parameters - read in the Industry definition file */
    if (Util_Read_Industries_XML(bm, bm->IndustryIfname, logfp) == FALSE)
        quit("Failed to find Industry definition file %s\n", bm->IndustryIfname);
    if (Util_Read_Settlements_XML(bm, bm->CityIfname, logfp) == FALSE)
        quit("Failed to find settlements (cities) definition file %s\n", bm->CityIfname);
    if (Util_Read_EthnicGroup_XML(bm, bm->EthnoIfname, logfp) == FALSE)
        quit("Failed to find ethnic group definition file %s\n", bm->EthnoIfname);

    /* Now start on prm file */
    if(strlen(bm->IndustprmIfname) == 0){
        quit("Industry_Init. industry model is turned on but no input file has been provided\n");
    }
    /* Build the converted filename */
    sprintf(convertedXMLFileName, "%s", bm->IndustprmIfname);
    *(strstr(convertedXMLFileName, ".prm")) = '\0';
    strcat(convertedXMLFileName, ".xml");
    
    Allocate_Industry_Memory(bm);
    Setup_Industry_Param_Strings(bm);
    Open_Industry_Output_Files(bm);
    Set_Industry_Index_Names(bm);
    
    /* Convert the input file to XML */
    Convert_Industry_To_XML(bm, bm->IndustprmIfname, convertedXMLFileName);
    
    printf("Start reading industry parameters from %s.\n", convertedXMLFileName);
    
    /* Read the input file - first initialise land default values 
     and then start populating from input files */
    Set_Default_Industry_n_Land_Values(bm);
    Read_Industry_Parameters(bm, convertedXMLFileName);
    
    /* Setup the mapping to industry tracers */
    Build_Industry_Tracers(bm);
    
    return;
}

/**
 *
 * Routine to set up count of the number of boxes containing each channel type
 *
 */
void Setup_Channel_info(MSEBoxModel *bm) {
    int maxchannel = 0;
    int max_num_channel = 0;
    int sz_id, thissz, sz, b;
    
    for (b=0; b < bm->nbox; b++) {
        if (bm->boxes[b].type == LAND) {
            bm->boxes[b].channel_type = -1;
        }
        if (bm->boxes[b].channel_type > maxchannel)
            maxchannel = bm->boxes[b].channel_type;
    }
 
    bm->num_per_channel_type = Util_Alloc_Init_1D_Int(maxchannel+1, 0);
    
    // Now populate the array
    for (b=0; b < bm->nbox; b++) {
        sz = bm->boxes[b].channel_type;
        sz_id = bm->num_per_channel_type[sz];
        
        // Iterate the count for this sized channel and store the box id in the channel_id array
        bm->num_per_channel_type[sz] += 1;
    }
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        if ( max_num_channel < bm->num_per_channel_type[sz])
            max_num_channel = bm->num_per_channel_type[sz];
    }
    
    bm->ts_channel_id = Util_Alloc_Init_2D_Int(max_num_channel, bm->K_num_vessel_sizes, 0);
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        sz_id = -1;
        for (b=0; b < bm->nbox; b++) {
            thissz = bm->boxes[b].channel_type;
            if (thissz == sz) {
           sz_id++;
           bm->ts_channel_id[sz][sz_id] = b;
            }
        }
    }
    
    return;
}

/**
 *
 * Routines to set names of industry performance measures
 *
 *	\brief This sets up names of industries performance indices
 */
void Set_Industry_Index_Names(MSEBoxModel *bm) {
    //sprintf(harvestindxNAME[avg_sze_id], "%s", "AvgCatchSize");
    
    return;
}


/**
 * \brief Free the Industry library.
 *
 *
 */
void Industry_Free(MSEBoxModel *bm) {
    
    if (bm->flagindustry_on < dyn_industry_model) {
        return;
    }
    
    /* Industry Index arrays */
    Close_Industry_Output_Files(bm);
    
    /* Free the arrays */
    // The Terrestrial parameters and landuse array
    i_free1d(TerrestrialPrms.IndustryIds);
    i_free1d(TerrestrialPrms.demand_key);
    free1d(TerrestrialPrms.external_demand);
    
    // The shipping structure
    i_free1d(ShippingArray.changing_prms);
    i_free1d(ShippingArray.numchange);
    i_free2d(ShippingArray.change_done);
    i_free1d(ShippingArray.new_ship_num);
    i_free1d(ShippingArray.ShippingLanes);
    i_free1d(ShippingArray.AccessPoints);

    free3d(ShippingArray.TransitMatrix);
    free3d(ShippingArray.DestMatrix);
    free2d(ShippingArray.changes);
    free2d(ShippingArray.changeStart);
    free2d(ShippingArray.changePeriod);
    free2d(ShippingArray.channel_changes);
    free1d(ShippingArray.vessel_size);
    free1d(ShippingArray.light_pollute);
    free1d(ShippingArray.vessel_noise);
    free1d(ShippingArray.mixing_rate);
    free1d(ShippingArray.avoid_animal_scalar);
    free2d(ShippingArray.damage_rate);
    
    // The suitability array
    free2d(SuitabilityArray->tot_suitability);
    free2d(SuitabilityArray->suitability);
    free2d(SuitabilityArray->suit_factor);
    free2d(SuitabilityArray->suit_atlas);
    free2d(SuitabilityArray->suit_actual);
    free2d(SuitabilityArray->suit_tenure);
    free2d(SuitabilityArray->suit_cap);
    free2d(SuitabilityArray->suit_rain);
    free2d(SuitabilityArray->suit_biozone);
    free1d(SuitabilityArray->suit_slope);
    free1d(SuitabilityArray->suit_elev);
    free1d(SuitabilityArray->suit_combo);
    free1d(SuitabilityArray->slope_thresh);
    free1d(SuitabilityArray->slope_index);
    free1d(SuitabilityArray->rain_thresh);
    free1d(SuitabilityArray->rain_index);
    free1d(SuitabilityArray->suit_weights);
    free1d(SuitabilityArray->current_use);
    free1d(SuitabilityArray->suit_demand);
    free1d(SuitabilityArray->num_suitable_boxes);
    free1d(SuitabilityArray->land_dens_sensitivity);
    free1d(SuitabilityArray->land_qual_sensitivity);
    free1d(SuitabilityArray->sector_use_density);
    free2d(SuitabilityArray->cells_required);
    //free(SuitabilityArray);

    c_free2d(SuitabilityNames);

}

/**
 *
 * \brief Allocate the memory needed by the Industry module.
 *
 * These arrays are freed in Industry_Free().
 *
 */
void Allocate_Industry_Memory(MSEBoxModel *bm) {

    // The Terrestrial parameters and landuse array
    //TerrestrialPrms = (LandUseStruct *) malloc(sizeof(LandUseStruct) * (size_t)(numStruct + 1));
    TerrestrialPrms.IndustryIds = Util_Alloc_Init_1D_Int(tot_num_job_types, 0);
    TerrestrialPrms.demand_key = Util_Alloc_Init_1D_Int(bm->K_max_num_occupations, 0);
    TerrestrialPrms.external_demand = Util_Alloc_Init_1D_Double(bm->K_max_num_occupations, 0.0);
    
    // The shipping structure
    //ShippingArray = (ShippingStruct *) malloc(sizeof(ShippingStruct) * (size_t)(numStruct + 1));
    ShippingArray.changing_prms = Util_Alloc_Init_1D_Int(num_ship_change_id, 0);
    ShippingArray.numchange = Util_Alloc_Init_1D_Int(num_ship_change_id, 0);
    ShippingArray.change_done = Util_Alloc_Init_2D_Int(bm->K_max_num_vessel_changes, num_ship_change_id, 0);
    ShippingArray.new_ship_num = Util_Alloc_Init_1D_Int(bm->K_num_vessel_sizes, 0);
    ShippingArray.ShippingLanes = Util_Alloc_Init_1D_Int(bm->nbox, 0);
    ShippingArray.AccessPoints = Util_Alloc_Init_1D_Int(bm->nbox, 0);
    
    ShippingArray.TransitMatrix = Util_Alloc_Init_3D_Double(bm->nbox, bm->nbox, bm->K_num_vessel_sizes, 0.0);
    ShippingArray.DestMatrix = Util_Alloc_Init_3D_Double(bm->nbox, bm->nbox, bm->K_num_vessel_sizes, 0.0);
    ShippingArray.changes = Util_Alloc_Init_2D_Double(bm->K_max_num_vessel_changes, num_ship_change_id, 0.0);
    ShippingArray.changeStart = Util_Alloc_Init_2D_Double(bm->K_max_num_vessel_changes, num_ship_change_id, 0.0);
    ShippingArray.changePeriod = Util_Alloc_Init_2D_Double(bm->K_max_num_vessel_changes, num_ship_change_id, 0.0);
    ShippingArray.channel_changes = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_max_num_vessel_changes, 0.0);
    ShippingArray.vessel_size = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.light_pollute = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.vessel_noise = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.mixing_rate = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.avoid_animal_scalar = Util_Alloc_Init_1D_Double(bm->K_num_animal_hitsizes, 0.0);
    ShippingArray.damage_rate = Util_Alloc_Init_2D_Double(bm->K_num_tot_sp, bm->K_num_vessel_sizes, 0.0);
    
    // The suitability array
    //SuitabilityArray = (SuitabilityStruct *) malloc(sizeof(SuitabilityStruct) * (size_t)(numStruct + 1));
    SuitabilityArray->tot_suitability = Util_Alloc_Init_2D_Double(2, tot_num_land_uses, 0.0);
    SuitabilityArray->suitability = Util_Alloc_Init_2D_Double(tot_num_land_uses, bm->nbox, 0.0);
    SuitabilityArray->suit_factor = Util_Alloc_Init_2D_Double(wgt_tot_suit_id, tot_num_land_uses, 0.0);
    SuitabilityArray->suit_atlas = Util_Alloc_Init_2D_Double(tot_atlas_id, tot_num_land_uses, 0.0);
    SuitabilityArray->suit_actual = Util_Alloc_Init_2D_Double(tot_num_land_uses, tot_num_land_uses, 0.0);
    SuitabilityArray->suit_tenure = Util_Alloc_Init_2D_Double(bm->K_num_land_zone_types, tot_num_land_uses, 0.0);
    SuitabilityArray->suit_cap = Util_Alloc_Init_2D_Double(bm->K_num_cap_types, tot_num_land_uses, 0.0);
    SuitabilityArray->suit_rain =
    SuitabilityArray->suit_biozone = Util_Alloc_Init_2D_Double(tot_biosuit_id, tot_num_land_uses, 0.0);
    SuitabilityArray->suit_slope = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->suit_elev = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->suit_combo = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->slope_thresh = Util_Alloc_Init_1D_Double(bm->K_num_suit_slopes, 0.0);
    SuitabilityArray->slope_index = Util_Alloc_Init_1D_Double(bm->K_num_suit_slopes, 0.0);
    SuitabilityArray->rain_thresh = Util_Alloc_Init_1D_Double(bm->K_num_suit_rain_class, 0.0);
    SuitabilityArray->rain_index = Util_Alloc_Init_1D_Double(bm->K_num_suit_rain_class, 0.0);
    SuitabilityArray->suit_weights = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->current_use = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->suit_demand = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->num_suitable_boxes = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->land_dens_sensitivity = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->land_qual_sensitivity = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->sector_use_density = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->cells_required = Util_Alloc_Init_2D_Double(2, tot_num_land_uses, 0.0);

    // Oil companies
    OilCo = (OilStruct *) malloc(sizeof(OilStruct) * (size_t)(bm->K_num_oil_companies + 1));
    
    return;
}


/*
 * \brief Setup the names of the Industry parameters.
 *
 *
 *
 */
void Setup_Industry_Param_Strings(MSEBoxModel *bm) {
    int i;
    
    for (i = 0; i < tot_industry_prms; i++) {
        sprintf(bm->IndustryParamNAME[i], "%s", "");
    }
    
    //sprintf(bm->IndustryParamNAME[XX_id], "%s", "_XX");

    return;
}

/**
 *	Routines to output industry indicators to text file
 *
 */

void Open_Industry_Output_Files(MSEBoxModel *bm) {

    
    
}

void Close_Industry_Output_Files(MSEBoxModel *bm) {
    
    
}


/**
 * \brief Build the structure of the industry tracers based on the names provided in the input industry definition file.
 */
void Build_Industry_Tracers(MSEBoxModel *bm) {
    
    /*
    int fgIndex, cohort, nf;
    int diagIndex = 0;
    char name[100];
    char longName[100];
    int FCindex, recCount;
    
    // Allocate space for statistics info
    if ((bm->finfo = (FstatInfo *) malloc((long unsigned int)bm->nfstat * sizeof(FstatInfo))) == NULL)
        quit("atHarvest - Build_Fishery_Tracers: Can't allocate memory for info\n");
    
    // Clear tracer info
    memset(bm->finfo, 0, (long unsigned int)bm->nfstat * (int)sizeof(FstatInfo));
    
    // Catch tracers
    for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
        if (FunctGroupArray[fgIndex].isVertebrate == TRUE) {
            for (cohort = 0; cohort < FunctGroupArray[fgIndex].numCohortsXnumGenes; cohort++) {
           
           sprintf(name, "%s%d_Catch", FunctGroupArray[fgIndex].name, cohort + 1);
           sprintf(longName, "Catch of age class %d %s", cohort + 1, FunctGroupArray[fgIndex].fullName);
           
           if( FunctGroupArray[fgIndex].numGeneTypes > 1 )
               sprintf(longName, "Catch of age class by gene type %d %s", cohort + 1, FunctGroupArray[fgIndex].fullName);
           
           Ecology_Add_FStat_Tracer(bm, diagIndex++, name, longName, "Numbers", 0, 3, &FunctGroupArray[fgIndex].CatchTracers[cohort], 0, 2, 0);
            }
        }
    }
     
    // Species caught by fishery tracers
    for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
        if (FunctGroupArray[fgIndex].isFished == TRUE) {
            
            for (nf = 0; nf < bm->K_num_fisheries; nf++) {
           
           if (FisherySpeciesCatchFlags[fgIndex][nf] == TRUE) {
               
               sprintf(name, "%s_Catch_FC%d", FunctGroupArray[fgIndex].groupCode, nf + 1);
               sprintf(longName, "Total catch of %s by fishery %d (%s)", FunctGroupArray[fgIndex].groupCode, nf + 1, FisheryArray[nf].fisheryCode);
               
               Ecology_Add_FStat_Tracer(bm, diagIndex++, name, longName, "Tonnes", 0, 3, &FunctGroupArray[fgIndex].CaughtByFisheryTracers[nf], 0, 2, 0);
           }
            }
        }
    }

    // Add the gear conflict tracer
    Ecology_Add_FStat_Tracer(bm, diagIndex++, "Gear_Conflict", "Gear Conflict Index", "mg N", 0, 1, &bm->conflict_id, 0, 2, 0);

    */
}

// landuse_id - map on read-in

// load export)ts and set export_ts_id

// calculate tot_rel_employment_orig and initially set tot_rel_employment equal to it

// calculate avg_income and copy this into landuse.c calcs

// set up demand etc time serues and get their key's and population demand_key;




/******************************************************************************************************************************************
 Set the default patch values - so land data structure initialised
 *****************************************************************************************************************************************/

void Set_Default_Industry_n_Land_Values(MSEBoxModel *bm) {
    int b, ncity, ethnic_grp, otherb;
    double x1, x2, y1, y2;
    
    // SuitabilityArray->cells_required
    
    
    // Initialise the Settlements
    for (ncity = 0; ncity < bm->K_max_active_cities; ncity++) {
        for(ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++) {
            Settlements[ncity].pop_prop[ethnic_grp] = 0.0;
        }
    }
    
    // Initialise the land datastructure
    for ( b = 0; b < bm->nbox; b++ ) {
        bm->boxes[b].land.urban = FALSE;
        bm->boxes[b].land.is_crop = FALSE;
        bm->boxes[b].land.is_vacant = TRUE;
        bm->boxes[b].land.new_city = FALSE;
        
        bm->boxes[b].land.distance_to_sea = 0.0;
        bm->boxes[b].land.distance_to_land = 0.0;
        bm->boxes[b].land.distance_to_ramp = 0.0;
        bm->boxes[b].land.river_mouth = 0;
        bm->boxes[b].land.sed_flow = 0.0;
        bm->boxes[b].land.water_shed = -1;
        
        bm->boxes[b].rainfall = 0.0;
        bm->boxes[b].land.temp = 0.0;
        bm->boxes[b].land.slope = 0.0;
        
        bm->boxes[b].land.plantation_cover = 0.0;
        bm->boxes[b].land.forest_state = 0;
        bm->boxes[b].land.forest_cover = 0.0;
        bm->boxes[b].land.crop_cover = 0.0;
        bm->boxes[b].land.tot_mangrove_cover = -1.0;
        bm->boxes[b].land.beach_cover = 0.0;
        bm->boxes[b].land.zoning_index = 0;
        
        bm->boxes[b].land.ecosystem_state = 0.0;
        bm->boxes[b].land.bluebiom_C = 0.0;
        bm->boxes[b].land.forest_C = 0.0;
        bm->boxes[b].land.plantation_C = 0.0;
        bm->boxes[b].land.soil_C = 0.0;  // TODO: Load/calc this
        
        bm->boxes[b].land.num_tourism_present = 0;
        bm->boxes[b].land.num_forestry = 0;
        bm->boxes[b].land.num_farms = 0;
        bm->boxes[b].land.num_mine_present = 0;
        bm->boxes[b].land.num_service_present = 0;
        bm->boxes[b].land.forest_use_age = 0.0;
        bm->boxes[b].land.pen_use_age = 0.0;
        
        bm->boxes[b].land.nonrenewable_resources = 0.0;
        bm->boxes[b].land.init_nonrenewable_resources = 0.0;
        
        bm->boxes[b].land.capacity_index = 0;
        bm->boxes[b].land.transition_done = 0;
        bm->boxes[b].land.pop_gradient = 0.0;
        bm->boxes[b].land.env_degrade = 0.0;
        bm->boxes[b].land.use_impact = 0.0;
        bm->boxes[b].land.npp = 0.0;
        bm->boxes[b].land.ag_suit = 0.0;
        bm->boxes[b].land.ag_yield = 0.0;
        bm->boxes[b].land.succession_counter = 0;
        
        bm->boxes[b].land.cropping_value = 0.0;
        bm->boxes[b].land.water_value = 0.0;
        bm->boxes[b].land.rain_value = 0.0;
        bm->boxes[b].land.forest_value = 0.0;
        bm->boxes[b].land.ecoservices_value = 0.0;
        bm->boxes[b].land.city_id = -1;
        bm->boxes[b].land.fishing_effort = 0.0;
        bm->boxes[b].land.tourism_effort = 0.0;
        
        bm->boxes[b].land.biodiversity = 0.0;
        bm->boxes[b].land.coastal_protection = 0.0;
        bm->boxes[b].land.harvestable_resources = 0.0;
        bm->boxes[b].land.harvestable_forest = 0.0;
        
        bm->boxes[b].land.tourism_visits = 0.0;
        bm->boxes[b].land.tourism_infrastructure = 0.0;
        bm->boxes[b].land.reserve_demand = 0.0;
        bm->boxes[b].land.days_operating = 0.0;
        bm->boxes[b].land.service_capital = 0.0;
        
        bm->boxes[b].land.aquacult_cover = 0.0;
        bm->boxes[b].land.wetland_cover = 0.0;
        bm->boxes[b].land.port_cover = 0.0;
        bm->boxes[b].land.urban_cover = 0.0;
        bm->boxes[b].land.foregone_effort = 0.0;
        bm->boxes[b].land.foregone_logging = 0.0;
        bm->boxes[b].land.foregone_indust = 0.0;
        bm->boxes[b].land.avg_annual_rain = 0.0;
        bm->boxes[b].land.npp_multiplier = 0.0;
        bm->boxes[b].land.flow = 0.0;
        bm->boxes[b].land.flow_rate = 0.0;
        bm->boxes[b].land.blue_econ = 0.0;
        bm->boxes[b].land.ag_suit_npp = 0.0;
        bm->boxes[b].land.soil_prod = 0.0;
        bm->boxes[b].land.reserve = 0.0;
        bm->boxes[b].land.prop_undiscovered = 0.0;
        bm->boxes[b].land.blueC_value = 0.0;
        bm->boxes[b].land.forestC_value = 0.0;
        bm->boxes[b].land.total_C = 0.0;
        bm->boxes[b].land.ship_mix = 0.0;
        
        bm->boxes[b].land.coastal = FALSE;
        bm->boxes[b].land.aquacult_present = FALSE;
        bm->boxes[b].land.city_edgepatch = FALSE;
        bm->boxes[b].land.num_pens = 0;
        bm->boxes[b].land.num_city_influence = 0;
        bm->boxes[b].land.rain_index = 0;
        bm->boxes[b].land.max_beds_hit = 0;
        bm->boxes[b].land.tourism_state = 0;
        bm->boxes[b].land.hvyindust_days_op = 0;
        bm->boxes[b].land.hvyindust_period_closed = 0;
        bm->boxes[b].land.near_miss = 0;
        bm->boxes[b].land.num_collision = 0;
        bm->boxes[b].land.oil_op_id = 0;
        bm->boxes[b].land.reforest = 0;

    }
    
    // Set up Inter_Box_distance array
    for (b = 0; b < bm->nbox; b++) {
        for (otherb = 0; otherb < bm->nbox; otherb++) {
            x1 = bm->boxes[b].inside.x;
            y1 = bm->boxes[b].inside.y;
            x2 = bm->boxes[otherb].inside.x;
            y2 = bm->boxes[otherb].inside.y;
            bm->Inter_Box_distance[b][otherb] = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        }
    }

    return;
    
}

/******************************************************************************************************************************************
 Setup the industrial map
 *****************************************************************************************************************************************/

void Setup_Land_Map(MSEBoxModel *bm) {
    int i, b;
    int seacount = 0;
    
    TerrestrialPrms.sealevel_change = 1;  // Set these to zero so will trigger an initialisation of distance_to_sea etc
    TerrestrialPrms.road_change = 1;
 
    // Populate oil reserves
    for (i = 0; i < bm->K_num_oil_companies; i++)
        OilCo[i].reserve = 0.0;
    for (b=0; b < bm->nbox; b++) {
        if (i == bm->boxes[b].land.oil_op_id)
            OilCo[i].reserve += bm->boxes[b].land.reserve;
    }
    
    // Find the number of marine boxes
    for (b=0; b < bm->nbox; b++) {
        if ( bm->boxes[b].type != LAND )
            seacount++;
    }
    
    for (b = 0; b < bm->nbox; b++) {
        if (bm->boxes[b].type != BOUNDARY) {
        
        // Load base rainfall and air temperature maps
            Load_Rainfall_n_Airtemp(bm, b);
    
        // Load forest information
            Initialise_Forests(bm, b);
            
        // Identify locational properties
            Find_Coastal_Boxes(bm, b);
            get_access_land(bm, b, bm->logFile, &bm->boxes[b].land.distance_to_land);
            get_access(bm, b, bm->logFile, &bm->boxes[b].land.road_accessibility, &bm->boxes[b].land.distance_to_sea, &bm->boxes[b].land.ramp_id );

        // Load urban and population information
            Initialise_Urban_n_Industry(bm, b);

        // Load watersheds and rover mouth identificiation
            Identify_Catchments_n_Rivermouths(bm, b);
        }
    }
    
    
    
    // Now turn off sealevel and road change flags so not recalaculted every timestep
    TerrestrialPrms.sealevel_change = 0;
    TerrestrialPrms.road_change = 0;
    
    return;
}

/*
 * brief\ Load rainfall and air temperature maps 
 *
 */
void Load_Rainfall_n_Airtemp(MSEBoxModel *bm, int b) {
    double ask_t;
    
    if (bm->ts_on_hydro_time)
        ask_t = bm->hd.t;
    else
        ask_t = bm->t;
    
    int x = bm->boxes[b].inside.x;
    int y = bm->boxes[b].inside.y;
        
    // Get local rainfall
    if (!bm->precip)
        bm->boxes[b].rainfall = TerrestrialPrms.base_rainfall;  // As no dyanmic rainfall recorded
    else
        bm->boxes[b].rainfall = tsEvalXY(bm->precip, bm->precip_id, ask_t, x, y);  // Assumed to be mm per day
            
    // Get air temperature
    if (!bm->airtemp)
            bm->boxes[b].land.temp = TerrestrialPrms.base_airtemp;  // As no dynamic airtemp recorded
    else
        bm->boxes[b].land.temp = tsEvalXY(bm->airtemp, bm->airtemp_id, ask_t, x, y);  // Assumed to be in celcius

    return;
}

/*
 * brief\ Initialising forests and vegetation information
 *
 */
 void Initialise_Forests(MSEBoxModel *bm, int b) {
     int sp, nc, sp_id;
     double age_step1 = 0.0;
     double base_forest_state = (double)(shrub_state_id);
     int logging_id = TerrestrialPrms.IndustryIds[job_forestry_id];
     int crop_id = TerrestrialPrms.IndustryIds[job_agricult_id];
     double check_state, step1;
     
    // Assumes mangroves read in the ecological model and generate information from there
     double mangrove_cover = 0.0;
     if(bm->containsMangroves) { // Simple logo model of mangroves captured in Grow_Simple_Mangroves() case
        for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
            if (FunctGroupArray[sp].groupType == MANGROVES){
                sp_id = (int)(FunctGroupArray[sp].speciesParams[mangroveID_id]);
                for (nc = 0; nc < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; nc++) {
                    mangrove_cover += MangrovePrm[sp_id].forest_cover[nc];
                }
            }
        }
     }
     bm->boxes[b].land.tot_mangrove_cover = mangrove_cover;

     if ((bm->boxes[b].land.tot_mangrove_cover > 0.5) || (bm->boxes[b].land.forest_cover > 0.5))
         bm->boxes[b].land.forest_state = (int)(drandom(0.0,1.0) + base_forest_state);  // So have stochasticity in state
     else if ((bm->boxes[b].land.tot_mangrove_cover) || (bm->boxes[b].land.forest_cover))
         bm->boxes[b].land.forest_state = shrub_state_id; // As minimum requirement to be a forest (otherwise grassland)
        
     if (bm->boxes[b].land.plantation_cover) {
         bm->boxes[b].land.forest_state = plantation_state_id;
         bm->boxes[b].land.forest_cover = bm->boxes[b].land.plantation_cover;
            
         age_step1 = TerrestrialPrms.age_harvest + bm->humandt;
         bm->boxes[b].land.forest_use_age = drandom(0.0, age_step1); // So there is a chance some are of age to Industry from first time step
     }

     if (bm->boxes[b].land.crop_cover)
         bm->boxes[b].land.forest_state = crop_state_id;
     
     // Find number of operators
     if (bm->boxes[b].land.forest_state == plantation_state_id) {
         bm->boxes[b].land.num_forestry = IndustryArray[logging_id].params[op_per_area_id] * bm->boxes[b].area;
     } else if ((bm->boxes[b].land.forest_state == shrub_state_id) || (bm->boxes[b].land.forest_state == tree_state_id)) {
         check_state = drandom(0.0, 1.0);
         if (check_state < IndustryArray[logging_id].params[extraction_rate_id]) {
             bm->boxes[b].land.num_forestry = IndustryArray[logging_id].params[op_per_area_id] * bm->boxes[b].area;
         }
     }
     
     // Grasses and crops
     if (bm->boxes[b].land.is_crop == TRUE) {
         bm->boxes[b].land.num_farms = IndustryArray[crop_id].params[op_per_area_id] * bm->boxes[b].land.crop_cover / bm->boxes[b].area;
     }
     if ((!bm->boxes[b].land.crop_cover) && (!bm->boxes[b].land.forest_cover) && (bm->boxes[b].land.forest_state < atlas_urban_id) && (bm->boxes[b].land.urban == FALSE) && (!bm->boxes[b].land.num_mine_present)) {
         bm->boxes[b].land.forest_cover = drandom(0.0,1.0);
         bm->boxes[b].land.forest_state = atlas_grass_id; // natural grassland
     }
     bm->boxes[b].land.nonrenewable_resources = TerrestrialPrms.init_nonrenewable_resources / bm->boxes[b].area;  // so in km2

     // Find succession stage
     if ( bm->boxes[b].land.forest_state == crop_state_id ) {
         step1 = (double) (TerrestrialPrms.forest_state_change2);
         bm->boxes[b].land.succession_counter = (int)(drandom(0.0,step1));
     } else {
         step1 = (double) (TerrestrialPrms.forest_state_change3);
         bm->boxes[b].land.succession_counter = (int)(drandom(0.0,step1));
     }

     return;
 }

/*
 * brief\ Initialising human infrastructure and demography
 *
 */
void Initialise_Urban_n_Industry(MSEBoxModel *bm, int b) {
    double step1, step2;
    int fisheryIndex, sp;
    int season = 0;  // TODO: Make this more generic if not locked into January 1 assumed start date
    int fishfarm_id = TerrestrialPrms.IndustryIds[job_aquacult_id];
    //int crop_id = TerrestrialPrms.IndustryIds[job_agricult_id];
    
    if ( bm->boxes[b].land.zoning_index > 0 )
        bm->boxes[b].land.zoning_index = 1;
    
    if (bm->boxes[b].land.urban_cover) {
        bm->boxes[b].land.urban = TRUE;
        bm->boxes[b].land.forest_state = 0;
    }
    
    /* Industries */
    // Aquaculture
    bm->boxes[b].land.aquacult_present = FALSE;
    if (!TerrestrialPrms.logo_aquaculture) {
        for (fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++) {
            if (FisheryArray[fisheryIndex].isAquaculture) {
                if ((bm->FISHERYprms[fisheryIndex][flageffortmodel_id]) && (bm->Effort_hdistrib[b][fisheryIndex][season])) {
                    bm->boxes[b].land.aquacult_present = TRUE;
                    step1 = bm->Effort_hdistrib[b][fisheryIndex][season] * bm->boxes[b].area / IndustryArray[fishfarm_id].params[site_area_id];
                    step2 = drandom(0.0, step1);
                    bm->boxes[b].land.num_pens = (int) (step2);
                    bm->boxes[b].land.aquacult_cover = bm->boxes[b].land.num_pens * IndustryArray[fishfarm_id].params[site_area_id] / bm->boxes[b].area;
                }
                if (!bm->FISHERYprms[fisheryIndex][flageffortmodel_id]) {
                    for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
                        if (FunctGroupArray[sp].isCultured && bm->SP_FISHERYprms[sp][fisheryIndex][flagF_id]) {
                            if (bm->MPA[bm->current_box][fisheryIndex] < 1.0) {
                                bm->boxes[b].land.aquacult_present = TRUE;
                                bm->boxes[b].land.aquacult_cover = 1.0 - bm->MPA[bm->current_box][fisheryIndex];
                                step1 = max(1.0, (bm->boxes[b].land.aquacult_cover * bm->boxes[b].area) / IndustryArray[fishfarm_id].params[site_area_id]);
                                bm->boxes[b].land.num_pens = (int) (step1);
                            }
                        }
                    }
                }
            }
        }
    } else if (bm->boxes[b].land.num_pens > 0){
        bm->boxes[b].land.aquacult_present = TRUE;
        bm->boxes[b].land.aquacult_cover = bm->boxes[b].land.num_pens * IndustryArray[fishfarm_id].params[site_area_id] / bm->boxes[b].area; // site area here = pen_area
    }
    step1 = TerrestrialPrms.age_harvest_pen;
    bm->boxes[b].land.pen_use_age = drandom(0.0, step1);  // So some ready to be harvested potentially
    
    // Other indices
    get_C(bm, b, bm->logFile);
    
    return;
}

/*
 * brief\ Initialise catchment and infrastructure
 *
 */
void Identify_Catchments_n_Rivermouths(MSEBoxModel *bm, int b) {

    /* Set capacity for anthropogenic use indices */

    // First do random allocation of mid level capacity indices (so moderate capacity to take anthropogenic activities)
    bm->boxes[b].land.capacity_index = (int) (floor(drandom(0.0, 2.0) + 2.0));
        
    // Now set based on specific land type (which will make a location more/less anthropogenic friendly)
    if (bm->boxes[b].type != LAND) {
        bm->boxes[b].land.capacity_index = 0;
    }
    if (bm->boxes[b].land.is_crop == TRUE) {
        bm->boxes[b].land.capacity_index = 1;
    }
    if (bm->boxes[b].land.river_mouth) {
        bm->boxes[b].land.capacity_index = 4;
    }
    if (bm->boxes[b].land.urban == TRUE) {
        bm->boxes[b].land.capacity_index = 5;
    }
    
    // River data
    if (bm->boxes[b].land.river_mouth > 0) {
        bm->boxes[b].land.orig_flow = bm->boxes[b].land.sed_flow;
    }

    if (verbose)
        printf("Loaded rivers\n");
    
    return;
}

/***********************************************************************
 *
 * brief\ Finish setting up the map of land habitats
 *
 */
void Set_Up_Settlements(MSEBoxModel *bm, int b) {
    int this_city, njobs, ethnic_grp;
    
    if (verbose)
        printf("Read-in gridded habitat data\n");

    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        // Initialise settlements
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            Settlements[this_city].job[njobs].unemployed = 0.0;
            Settlements[this_city].job[njobs].employed = 0.0;
            Settlements[this_city].job_adds[njobs] = 0;
        }
            
        Settlements[this_city].tot_employed = 0.0;
        Settlements[this_city].tot_unemployment_to_fill = 0.0;
        Settlements[this_city].tot_jobs_avail = 0.0;
        Settlements[this_city].tot_out_migration = 0.0;
        Settlements[this_city].population = 0.0;

        // Get population
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            Settlements[this_city].population += Settlements[this_city].pop_segments[ethnic_grp];
        }

        // TODO: Set up employment stats
        
        // Set up recfishing
        Settlements[this_city].num_recfishing += Settlements[this_city].population * TerrestrialPrms.prop_recfish;

        // Set up area of influence
        area_of_influence(bm, this_city, bm->logFile);
    }
    
    
    return;
}

/*
;;------------------------------------------------------------------------------------
;; Finialise the spatial set-up for patches
to init-finalise-patches

print "Finisalise patch initialisation"

ask patches [
        set soil-prod-orig 3.0
        bm->boxes[b].land.pop_gradient = 0.0;
        bm->boxes[b].land.use_impact = 0.0;
        set env-degrade 0
        
        if (urban-cover > 0 )
        [ bm->boxes[b].land.urban = TRUE;
         bm->boxes[b].land.is_vacant = FALSE;
         set num_cities (num_cities + 1) ]
        if (bm->boxes[b].land.crop_cover > 0 ) [ bm->boxes[b].land.is_crop = TRUE
            bm->boxes[b].land.is_vacant = FALSE ]
        if (bm->boxes[b].land.forest_cover > 0) [ set is-forest? true
            bm->boxes[b].land.is_vacant = FALSE ]
        if (aquacult-cover > 0) [ set is-aquacult? true bm->boxes[b].land.is_vacant = FALSE ]
        
        if ((is-forest? = true) and (is-forest-loaded? = false))
        [ bm->boxes[b].land.succession_counter = random bm->boxes[b].land.npp / 3
         if (bm->boxes[b].land.forest_state < 4 ) [
            bm->boxes[b].land.forest_state = 2;
            if (bm->boxes[b].land.succession_counter > forest-state-change3)
             [ bm->boxes[b].land.forest_state = 3;
             set bm->boxes[b].land.forest_cover = ((random-float 0.5) + 0.5) ]  // As advanced forest areas can't have low coverage
            ]
         ]
        if (bm->boxes[b].land.is_crop == TRUE)
             [ bm->boxes[b].land.forest_state = 1;
            bm->boxes[b].land.succession_counter = 1;
         ]
        
        get-slope-index
        
        ]
bm->boxes[b].land.flow = 1.0 // TODO in systems where don't get saturating rains then make this meaningful
ask land-patches [
             bm->boxes[b].land.distance_to_sea = (1 + sqrt cell_area * ([distance myself] of one-of coast-patches with-min [distance myself]))
             
             bm->boxes[b].land.cropping_value = (ag-value * bm->boxes[b].land.ag_suit - bm->boxes[b].land.use_impact)
             bm->boxes[b].land.forest_value = (wood-value * (bm->boxes[b].land.forest_state - 1))
             bm->boxes[b].land.env_degrade = (bm->boxes[b].land.pop_gradient * ecoservice-deg-factor)
            bm->boxes[b].land.water_value = water-value-param * bm->boxes[b].land.flow;
             bm->boxes[b].land.rain_value = 1.0  //TODO set so meaningful in systems where don't get saturating rains then make this meaningful
             bm->boxes[b].land.ecoservices_value = ( bm->boxes[b].land.cropping_value + bm->boxes[b].land.rain_value + bm->boxes[b].land.water_value + bm->boxes[b].land.forest_value - bm->boxes[b].land.env_degrade )
             ]

set num_marine_spot_orig (count patches with [bm->boxes[b].land.beach_cover > 0])

ask land-patches with [count settlements-here > 0]
[ bm->boxes[b].land.city_id = ( one-of settlements-here)
 set mapped? true ]

;; finalise rivers
if (bm->boxes[b].land.river_mouth) [
            let current_place self
            set orig_cover (sum [bm->boxes[b].land.forest_cover ] of patches with [bm->boxes[b].land.water_shed = ([shed_id] of current_place)]) ]

;; set colors of patches
let deepest-depth min [ bm->boxes[b].botz ] of patches
let highest-elev max [ bm->boxes[b].botz ] of patches

;; Calculate starting indicators
get-C
calc-new-indicators

end

;;------------------------------------------------------------------------------------
;; Finialise the settlements and industries
to init-finalise-settlements
print "Finisalise settlement initialisation"

ask settlements [
            set indig-C-payout 0.0
            set worker-C-payout 0.0
            set current-place self
            set population (indigenous_population + worker_population)
            set prop_indig (indigenous_population / population)
            ask patch-here [ set native_population ([indigenous_population] of current-place)]
            
            set out-migration (min-mig-rate * population)
            set in-migration 0
            
            area-of-influence
            
            set indig-death-rate indig-min-death-rate
            set death-rate min-worker-death-rate
            
            set indigenous-gdp-per-cap tot-indigenous-gdp-per-cap-orig
            set indigenous-gdp-per-cap-orig indigenous-gdp-per-cap
            set worker-gdp-per-cap tot-worker-gdp-per-cap-orig
            set worker-gdp-per-cap-orig worker-gdp-per-cap
            set gdp-per-cap ((indigenous-gdp-per-cap + worker-gdp-per-cap) / 2.0)
            
            set local-enviro (mean [bm->boxes[b].land.ecosystem_state] of my-influence-patches )
            set ecoserv-benefit (mean [bm->boxes[b].land.ecoservices_value] of my-influence-patches )
            set ecoserv-GDP ecoserv-benefit * ecoserv-value
            set catch-prod 0.0
            set cpue 0.0
            
            let visits-per-operator 0.0
            bm->boxes[b].land.max_beds_hit = 0;
            bm->boxes[b].land.tourism_state = init_tourism_state
            if (tourism-state = 1) [ set visits-per-operator visits-per-op-eco ]
            if (tourism-state = 2) [ set visits-per-operator visits-per-op-van ]
            if (tourism-state = 3) [ set visits-per-operator visits-per-op-mass ]
            set tourism-visits (visits-per-operator * (sum [bm->boxes[b].land.num_tourism_present] of patches with [bm->boxes[b].land.city_id == current-place]))
            set tourism-infrastructure (tourism-visits * tourism_infrastructure_invest)
            set tourism-GDP tourism-visits * visit-value
            ;let tourism-cost 0.0
            ;set tourism-profit (tourism-GDP - tourism-cost)
            let indig-tourism-GDP (prop_indig * tourism-GDP)
            let worker-tourism-GDP ((1.0 - prop_indig) * tourism-GDP)
                 
            // assign starting production valuses using something like (see landuse.c file) bm->boxes[b].land.indust_prod[crop_id]
            
            set settlement-ag-yield (( sum [bm->boxes[b].land.ag_yield] of my-edge-patches ) * cell_area )
            set indust-prod ( sum [logging-prod] of patches with [bm->boxes[b].land.city_id == current-place])
            set indust-prod ( indust-prod + (sum [plantation-prod] of patches with [bm->boxes[b].land.city_id == current-place]))
            set indust-prod ( indust-prod + (sum [mining-prod] of patches with [mining-town = current-place])) ; indust is in charge of logging, plantations and mining
            
            set trade-GDP (wood-value * ( sum [logging-prod] of patches with [bm->boxes[b].land.city_id == current-place]))
            set trade-GDP ( trade-GDP + (plantation-value * (sum [plantation-prod] of patches with [bm->boxes[b].land.city_id == current-place])))
            set trade-GDP ( trade-GDP + (resource_price * (sum [mining-prod] of patches with [mining-town = current-place])))
            let indig-trade-GDP (prop_indig * trade-GDP)
            let worker-trade-GDP ((1.0 - prop_indig) * trade-GDP)
            
            bm->boxes[b].land.service_capital = init_service_capital * population
            set service_output ( bm->boxes[b].land.service_capital * prop_capacity_util / service_capital_output_ratio )
            let service-GDP service_output * service-value
            let indig-service-GDP (prop_indig * service-GDP)
            let worker-service-GDP ((1.0 - prop_indig) * service-GDP)
            
            let indig-ecoserv-GDP indig-C-payout
            let worker-ecoserv-GDP worker-C-payout
            let realised-ecoserv-GDP (indig-ecoserv-GDP + worker-ecoserv-GDP)
            
            set ag-yield-GDP settlement-ag-yield * ag-value
            
            let aquacult-GDP (aquacult-value * (sum [farmedfish-biomass] of patches with [bm->boxes[b].land.city_id == current-place]))
            let val-prod (sum [fishcatch] of water-patches with [distance current-place <= cruise_distance ])
            let fishing-GDP (val-prod * fish_price )
            set blue-GDP (aquacult-GDP + fishing-GDP)
            
            ifelse ( population = 0 ) [ set gdp-per-cap 0.0 ]
            [ set gdp-per-cap (( ag-yield-GDP + trade-GDP + tourism-GDP + blue-GDP + realised-ecoserv-GDP )  / population ) ]
            ifelse ( indigenous_population = 0 ) [ set indigenous-gdp-per-cap 0.0 ]
            [ set indigenous-gdp-per-cap  (( ag-yield-GDP + fishing-GDP + indig-tourism-GDP + indig-service-GDP + indig-trade-GDP + indig-ecoserv-GDP ) / indigenous_population ) ]
            ifelse ( worker_population = 0 ) [ set worker-gdp-per-cap 0.0 ]
            [ set worker-gdp-per-cap (( aquacult-GDP + worker-tourism-GDP + worker-service-GDP + worker-trade-GDP + worker-ecoserv-GDP) / worker_population) ]
            
            set tot_unemployment (sum ([members] of turtles with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)]))
            
            ]
set tot-indigenous-population (sum [indigenous_population] of settlements)
set tot-worker-population (sum [worker_population] of settlements)
set tot-population_orig ( tot-indigenous-population + tot-worker-population )

;; Now sorted allocate jobs so don't multiple count rare positions
ask settlements [
            ;; Initialise populations - find numbers to be employed and assign according
            set current-place self
            create-populations
            
            let this_num_fishers (sum [members] of fishers with [ home-settlement = current-place ])
            ifelse (this_num_fishers > 0)
            [
             set fishing_village? true
             ask water-patches with [distance current-place <= cruise_distance ][
                let home_dist distance current-place
                if (home_dist = 0) [ set home_dist 1 ]
                set fishing_effort ( fishing_effort + TerrestrialPrms.effort_per_fisher * this_num_fishers / (home_dist * fuel_effect))  ;; so effort decays with distance from home settlement
                ]
             ]
            [ set fishing_village? false ]
            ]

;; Set up relative employment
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

end

;;------------------------------------------------------------------------------------
;; Create popualtions for brand new settlements
to create-populations
let num_in_work 0.0
hatch-community 1 [
              set ishuman? true
              set income 1.0  ;; As not treating them as unemployed
              set members 0
              set home-settlement current-place
              ]

hatch-tourops 2 [
            set ishuman? true
            set income 0.0
            set members 0
            set home-settlement current-place
            set hidden? true
            ]
ask one-of tourops with [ home-settlement = current-place]
[ set income avg_tour_income * Time_Step
 let step1 (sum [bm->boxes[b].land.num_tourism_present] of patches with [ (bm->boxes[b].land.city_id == current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
let prop_jobless random-float (1.0 - tot-rel-employment-orig)
let number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask tourops with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-fishers 2 [
            set ishuman? true
            set income 0.0
            set members 0
            set home-settlement current-place
            set hidden? true
            ]
ask one-of fishers with [ home-settlement = current-place]
[ set income avg_fisher_income * Time_Step
 let step1 (sum [bm->boxes[b].land.num_fishing] of patches with [ (bm->boxes[b].land.city_id == current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask fishers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-farmers 2 [
            set ishuman? true
            set income 0.0
            set members 0
            set home-settlement current-place
            set hidden? true
            ]
ask one-of farmers with [ home-settlement = current-place]
[ set income avg_farm_income * Time_Step
 let step1 (sum [bm->boxes[b].land.num_farms] of patches with [ (bm->boxes[b].land.city_id == current-place) ])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask farmers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-fishfarmers 2 [
                set ishuman? true
                set income 0.0
                set members 0
                set home-settlement current-place
                set hidden? true
                ]
ask one-of fishfarmers with [ home-settlement = current-place]
[ set income avg_aquacult_income * Time_Step
 let step1 ((sum [num-pens] of patches with [ (bm->boxes[b].land.city_id == current-place) ]) / pen_per_worker)
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask fishfarmers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-loggers 2 [
            set ishuman? true
            set income 0.0
            set members 0
            set home-settlement current-place
            set hidden? true
            ]
ask one-of loggers with [ home-settlement = current-place]
[ set income avg_logger_income * Time_Step
 let step1 (sum [num-forestry] of patches with [ (bm->boxes[b].land.city_id == current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask loggers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-miners 2 [
           set ishuman? true
           set income 0.0
           set members 0
           set home-settlement current-place
           set hidden? true
           ]
ask one-of miners with [ home-settlement = current-place]
[ set income avg_miner_income * Time_Step
 let step1 (sum [bm->boxes[b].land.num_mine_present] of patches with [ (mining-town = current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask miners with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-plantworkers 2 [
                 set ishuman? true
                 set income 0.0
                 set members 0
                 set home-settlement current-place
                 set hidden? true
                 ]
ask one-of plantworkers with [ home-settlement = current-place]
[ set income avg_plantation_income * Time_Step
 let step1 (count patches with [ (bm->boxes[b].land.forest_state == 4) and (bm->boxes[b].land.city_id == current-place) ])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask plantworkers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-keepers 2 [
            set ishuman? true
            set income 0.0
            set members 0
            set home-settlement current-place
            set hidden? true
            ]
ask one-of keepers with [ home-settlement = current-place]
[ set income avg_keeper_income * Time_Step
 let step1 (sum [bm->boxes[b].land.num_service_present] of patches with [ (bm->boxes[b].land.city_id == current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask keepers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

let total_workers sum [ members ] of turtles with [ (home-settlement = current-place) and (ishuman? = true) ]
let family_members (((random avg_family_size) - 1) * total_workers)
ask community with [ home-settlement = current-place ] [ set members family_members ]

;file-open "log.txt"
;file-type "Settlement " file-type current-place file-type " tour-operators " file-type (sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0)]) file-type " (" file-type sum [bm->boxes[b].land.num_tourism_present] of patches file-type ")"
;file-type " fishers " file-type (sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0)]) file-type " (" file-type sum [bm->boxes[b].land.num_fishing] of patches file-type ")"
;file-type " farmers " file-type (sum [members] of farmers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " fishfamers " file-type (sum [members] of fishfarmers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " loggers " file-type (sum [members] of loggers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " miners " file-type (sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0)]) file-type " (" file-type sum [bm->boxes[b].land.num_mine_present] of patches file-type ")"
;file-type " plantworkers " file-type (sum [members] of plantworkers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " keepers " file-type (sum [members] of keepers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " community " file-type (sum [members] of community with [ home-settlement = current-place ])
;file-type " unemployed " file-type (sum [members] of turtles with [ (home-settlement = current-place) and (income = 0.0)])
;file-type " total patches linked to this settlement " file-type (count patches with [ bm->boxes[b].land.city_id == current-place ])
;file-type " tot num-tourism at this point " file-print (sum [bm->boxes[b].land.num_tourism_present] of patches)
;file-close

end


*/
