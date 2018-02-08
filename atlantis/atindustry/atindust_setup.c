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
void Load_Industry_Forcing_TimeSeries(MSEBoxModel *bm);
void Initialise_Forests(MSEBoxModel *bm, int b);
void Initialise_Urban_n_Industry(MSEBoxModel *bm, int b);
void Identify_Catchments_n_Rivermouths(MSEBoxModel *bm, int b);
void Final_Init_Land_Boxes(MSEBoxModel *bm, int b);
void Set_Up_Settlements(MSEBoxModel *bm);
void Free_Industry_Forcing_TimeSeries(MSEBoxModel *bm);
void Setup_Land_Map(MSEBoxModel *bm);
void Setup_suit_values(MSEBoxModel *bm);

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
    Load_Industry_Forcing_TimeSeries(bm);
    
    /* Convert the input file to XML */
    Convert_Industry_To_XML(bm, bm->IndustprmIfname, convertedXMLFileName);
    
    printf("Start reading industry parameters from %s.\n", convertedXMLFileName);
    
    /* Read the input file - first initialise land default values 
     and then start populating from input files */
    Set_Default_Industry_n_Land_Values(bm);
    Read_Industry_Parameters(bm, convertedXMLFileName);
    
    /* Setup the mapping to industry tracers */
    Build_Industry_Tracers(bm);
    Setup_Land_Map(bm);
    
    /* Deal with suitabilities */
    Setup_suit_values(bm);
    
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
    
    if(verbose)
        printf("Doing Setup_Channel_info\n");
    
    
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
        
        if(sz > -1) {
            // Iterate the count for this sized channel and store the box id in the channel_id array
            for (sz_id = sz; sz_id > -1; sz_id--) {
                bm->num_per_channel_type[sz_id] += 1;
        
                //fprintf(bm->logFile, "Setting up channel in box %d it is size %d so num_per_channel-%d: %d\n", b, sz, sz_id, bm->num_per_channel_type[sz_id]);
            }
        }
    }
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        if ( max_num_channel < bm->num_per_channel_type[sz])
            max_num_channel = bm->num_per_channel_type[sz];
    }
    
    bm->ts_channel_ids = Util_Alloc_Init_2D_Int(max_num_channel, bm->K_num_vessel_sizes, 0);
    
    for ( sz = 0; sz < bm->K_num_vessel_sizes; sz++ ) {
        sz_id = -1;
        for (b=0; b < bm->nbox; b++) {
            thissz = bm->boxes[b].channel_type;
            if (thissz >= sz) {
                sz_id++;
                bm->ts_channel_ids[sz][sz_id] = b;
            }
        }
    }
    
    SetTransitionMatrix(bm);
    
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
    i_free1d(bm->tsIndustid);
    
    // The Terrestrial parameters and landuse array
    i_free1d(TerrestrialPrms.IndustryIds);
    i_free1d(TerrestrialPrms.demand_key);
    free1d(TerrestrialPrms.external_demand);
    free1d(TerrestrialPrms.orig_cover);
    
    // The shipping structure
    i_free1d(ShippingArray.changing_prms);
    i_free1d(ShippingArray.numchange);
    i_free2d(ShippingArray.change_done);
    i_free1d(ShippingArray.new_ship_num);
    i_free1d(ShippingArray.ShippingLanes);
    i_free1d(ShippingArray.AccessPoints);

    free3d(ShippingArray.TransitMatrix);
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
    free1d(ShippingArray.ship_at_sea);
    free1d(ShippingArray.ship_at_port);
    free1d(ShippingArray.boat_ownership);
    free1d(ShippingArray.HullDepth);
    free1d(ShippingArray.Contam_ShipHit);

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
    free1d(SuitabilityArray->suit_value);
    free1d(SuitabilityArray->suit_sortvalue);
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
    
    i_free1d(SuitabilityArray->suit_sortid);

    i_free2d(bm->ts_channel_ids);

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

    bm->tsIndustid = Util_Alloc_Init_1D_Int(K_num_id_ts, 0);
    
    // The Terrestrial parameters and landuse array
    //TerrestrialPrms = (LandUseStruct *) malloc(sizeof(LandUseStruct) * (size_t)(numStruct + 1));
    TerrestrialPrms.IndustryIds = Util_Alloc_Init_1D_Int(tot_num_job_types, 0);
    TerrestrialPrms.demand_key = Util_Alloc_Init_1D_Int(bm->K_max_num_occupations, 0);
    TerrestrialPrms.external_demand = Util_Alloc_Init_1D_Double(bm->K_max_num_occupations, 0.0);
    TerrestrialPrms.orig_cover = Util_Alloc_Init_1D_Double(bm->K_num_catchments, 0.0);
    
    // Human population array
    //HumanPopPrms = (HumanPopStruct *) malloc(sizeof(HumanPopStruct) * (size_t)(numHumanPopStruct + 1));
    HumanPopPrms->PopToMove = Util_Alloc_Init_2D_Double(num_ops_id, bm->K_max_num_occupations, 0.0);
    HumanPopPrms->AgeStruct = Util_Alloc_Init_2D_Double(bm->K_max_num_human_ages, bm->K_max_num_ethnic_groups, 0.0);
    
    HumanPopPrms->C_payout = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->tot_population = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->max_unemployed_mig_rate = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->gdp_per_cap = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->gdp_per_cap_orig = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->estab_pop = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->max_death_rate = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->min_death_rate = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->birthrate = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->in_migration = Util_Alloc_Init_2D_Double(bm->K_max_num_human_ages, bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms-> min_mig_age = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->AgeMigScalar = Util_Alloc_Init_1D_Double(bm->K_max_num_human_ages, 0.0);
    HumanPopPrms->leslie_death_rate = Util_Alloc_Init_2D_Double(bm->K_max_num_human_ages, bm->K_max_num_ethnic_groups, 0.0);
    HumanPopPrms->leslie_fecund_rate = Util_Alloc_Init_2D_Double(bm->K_max_num_human_ages, bm->K_max_num_ethnic_groups, 0.0);
    
    //HumanPopPrms->name = (char **) c_alloc2d(50, bm->K_max_num_ethnic_groups);
    //HumanPopPrms->groupCode = (char **) c_alloc2d(50, bm->K_max_num_ethnic_groups);
    
    HumanPopPrms->rel_employed = Util_Alloc_Init_1D_Double(bm->K_max_num_occupations, 0.0);
    HumanPopPrms->employed = Util_Alloc_Init_1D_Double(bm->K_max_num_occupations, 0.0);
    HumanPopPrms->unemployed = Util_Alloc_Init_1D_Double(bm->K_max_num_occupations, 0.0);
    
    // The shipping structure
    //ShippingArray = (ShippingStruct *) malloc(sizeof(ShippingStruct) * (size_t)(numStruct + 1));
    ShippingArray.changing_prms = Util_Alloc_Init_1D_Int(num_ship_change_id, 0);
    ShippingArray.numchange = Util_Alloc_Init_1D_Int(num_ship_change_id, 0);
    ShippingArray.change_done = Util_Alloc_Init_2D_Int(bm->K_max_num_vessel_changes, num_ship_change_id, 0);
    ShippingArray.new_ship_num = Util_Alloc_Init_1D_Int(bm->K_num_vessel_sizes, 0);
    ShippingArray.ShippingLanes = Util_Alloc_Init_1D_Int(bm->nbox, 0);
    ShippingArray.AccessPoints = Util_Alloc_Init_1D_Int(bm->nbox, 0);
    
    ShippingArray.TransitMatrix = Util_Alloc_Init_3D_Double(bm->nbox, bm->nbox, bm->K_num_vessel_sizes, 0.0);
    ShippingArray.changes = Util_Alloc_Init_2D_Double(bm->K_max_num_vessel_changes, num_ship_change_id, 0.0);
    ShippingArray.changeStart = Util_Alloc_Init_2D_Double(bm->K_max_num_vessel_changes, num_ship_change_id, 0.0);
    ShippingArray.changePeriod = Util_Alloc_Init_2D_Double(bm->K_max_num_vessel_changes, num_ship_change_id, 0.0);
    ShippingArray.channel_changes = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_max_num_vessel_changes, 0.0);
    ShippingArray.vessel_size = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.light_pollute = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.vessel_noise = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.HullDepth = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.mixing_rate = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.avoid_animal_scalar = Util_Alloc_Init_1D_Double(bm->K_num_animal_hitsizes, 0.0);
    ShippingArray.damage_rate = Util_Alloc_Init_2D_Double(bm->K_num_tot_sp, bm->K_num_vessel_sizes, 0.0);
    ShippingArray.ship_at_sea = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.ship_at_port = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
    ShippingArray.boat_ownership = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
    ShippingArray.Contam_ShipHit = Util_Alloc_Init_1D_Double(bm->num_contaminants, 0.0);
    
    // The suitability array
    //SuitabilityArray = (SuitabilityStruct *) malloc(sizeof(SuitabilityStruct) * (size_t)(numStruct + 1));
    SuitabilityArray->tot_suitability = Util_Alloc_Init_2D_Double(2, tot_num_land_uses, 0.0);
    SuitabilityArray->suitability = Util_Alloc_Init_2D_Double(bm->nbox, tot_num_land_uses, 0.0);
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
    SuitabilityArray->suit_value = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
    SuitabilityArray->suit_sortvalue = Util_Alloc_Init_1D_Double(tot_num_land_uses, 0.0);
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
    
    SuitabilityArray->suit_sortid = Util_Alloc_Init_1D_Int(tot_num_land_uses, -1);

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
        bm->boxes[b].land.soil_C = 0.0;
        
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
        bm->boxes[b].land.reserve_demand = 0.0;
        bm->boxes[b].land.days_operating = 0.0;
        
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
    
    // Find the number of marine boxes and vessel entry points
    ShippingArray.num_entry_points = 0;
    for (b=0; b < bm->nbox; b++) {
        if ( bm->boxes[b].type != LAND )
            seacount++;
        
        if (bm->boxes[b].land.entry_point == TRUE ) {
            ShippingArray.num_entry_points++;
        }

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
            
        // Finalise the land boxes
            Final_Init_Land_Boxes(bm, b);
        }
    }
    Set_Up_Settlements(bm);
    calc_new_indicators(bm, bm->logFile);
    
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

     if (bm->boxes[b].land.crop_cover) {
         bm->boxes[b].land.forest_state = crop_state_id;
         bm->boxes[b].land.is_crop = TRUE;
         bm->boxes[b].land.is_vacant = FALSE;
         bm->boxes[b].land.cropping_value = IndustryArray[crop_id].params[resource_price_id] * bm->boxes[b].land.ag_suit - bm->boxes[b].land.use_impact;
    }
     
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
     bm->boxes[b].land.forest_value = IndustryArray[logging_id].params[resource_price_id] * (bm->boxes[b].land.forest_state - 1.0);

     // Find succession stage
     if ( bm->boxes[b].land.forest_state == crop_state_id ) {
         step1 = (double) (TerrestrialPrms.forest_state_change2);
         bm->boxes[b].land.succession_counter = (int)(drandom(0.0,step1));
     } else {
         step1 = (double) (TerrestrialPrms.forest_state_change3);
         bm->boxes[b].land.succession_counter = (int)(drandom(0.0,step1));
     }

     if (bm->boxes[b].land.forest_cover) {
         bm->boxes[b].land.is_vacant = FALSE;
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
    int season = 0;
    int fishfarm_id = TerrestrialPrms.IndustryIds[job_aquacult_id];
    //int crop_id = TerrestrialPrms.IndustryIds[job_agricult_id];
    double thisday = bm->t / 86400.0;
    int PointInYear = 0;
    
    // Sort time
    if ((thisday / 365.0) < 1.0)
        PointInYear = (int) (floor(thisday + 0.5));
    else
        PointInYear = (int) (floor((thisday / 365.0 - floor(thisday / 365.0)) * 365.0 + 0.5));
    
    season = floor(PointInYear / 90);
    
    if ( bm->boxes[b].land.zoning_index > 0 )
        bm->boxes[b].land.zoning_index = 1;
    
    if (bm->boxes[b].land.urban_cover) {
        bm->boxes[b].land.urban = TRUE;
        bm->boxes[b].land.is_vacant = FALSE;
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
    
    if (bm->boxes[b].land.aquacult_cover > 0) {
        bm->boxes[b].land.is_vacant = FALSE;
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
void Set_Up_Settlements(MSEBoxModel *bm) {
    int this_city, njobs, ethnic_grp, age_grp;
    //int min_age;
    double avg_unemployment, tot_pop, this_employed, in_migration, tot_prop_mig, live_local;
    int fishing_id = TerrestrialPrms.IndustryIds[job_fisheries_id];
    
    if (verbose)
        printf("Read-in gridded habitat data\n");
    
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        // Initialise settlements
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            Settlements[this_city].job[njobs].unemployed = 0.0;
            Settlements[this_city].job[njobs].employed = 0.0;
            Settlements[this_city].job_adds[njobs] = 0;
            Settlements[this_city].construct[njobs] = 0;
            Settlements[this_city].construct_start[njobs] = 0;
        }
            
        Settlements[this_city].tot_employed = 0.0;
        Settlements[this_city].tot_unemployment_to_fill = 0.0;
        Settlements[this_city].tot_jobs_avail = 0.0;
        Settlements[this_city].tot_out_migration = 0.0;
        
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                Settlements[this_city].pop_segments[ethnic_grp][age_grp] = 0.0;
            }
        }

        // Get population segments
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            in_migration = HumanPopPrms->in_migration[ethnic_grp][0];
            for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                Settlements[this_city].pop_segments[ethnic_grp][age_grp] = Settlements[this_city].ethnic_pop[ethnic_grp] * HumanPopPrms->AgeStruct[ethnic_grp][age_grp];
            }
            Settlements[this_city].pop_prop[ethnic_grp] = Settlements[this_city].ethnic_pop[ethnic_grp] / Settlements[this_city].population;
        }
        
        // Deal with migration
        for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
            in_migration = HumanPopPrms->in_migration[ethnic_grp][0];
            //min_age = HumanPopPrms->min_mig_age[ethnic_grp];
            tot_prop_mig = 0.0;
            for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                tot_prop_mig += HumanPopPrms->AgeStruct[ethnic_grp][age_grp];
            }
            // Do actual allocation
            for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                HumanPopPrms->in_migration[ethnic_grp][age_grp] = in_migration * HumanPopPrms->AgeStruct[ethnic_grp][age_grp] / tot_prop_mig;
            }
        }
        
        // Set up recfishing
        Settlements[this_city].num_recfishing += Settlements[this_city].population * TerrestrialPrms.prop_recfish;

        // Set up area of influence
        area_of_influence(bm, this_city, bm->logFile);
    }
    
    // Get the total population and do population checks
    HumanPopPrms->overall_tot_population = 0.0;
    avg_unemployment = 0.0;
    for ( ethnic_grp = 0; ethnic_grp < bm->K_max_num_ethnic_groups; ethnic_grp++ ) {
        HumanPopPrms->C_payout[ethnic_grp] = 0.0;
        
        tot_pop = 0.0;
        for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
            for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                tot_pop += Settlements[this_city].pop_segments[ethnic_grp][age_grp];
            }
        }
        
        if (tot_pop != HumanPopPrms->tot_population[ethnic_grp]) {
            warn("Mismatch between settlement defined populations and total ethnic population - currently rescaling to which ever is larger. If this is not correct then fix it int the prm file\n");
            
            if (tot_pop > HumanPopPrms->tot_population[ethnic_grp]) {
                // Reset tot_population
                HumanPopPrms->tot_population[ethnic_grp] = tot_pop;
            } else {
                // Rescale settlement populations
                for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
                    for (age_grp = 0; age_grp < bm->K_max_num_human_ages; age_grp++ ) {
                        Settlements[this_city].pop_segments[ethnic_grp][age_grp] *= tot_pop / (Settlements[this_city].pop_segments[ethnic_grp][age_grp] + small_num);
                    }
                }
            }
        }
        
        HumanPopPrms->overall_tot_population += HumanPopPrms->tot_population[ethnic_grp];
        avg_unemployment += HumanPopPrms->max_unemployed_mig_rate[ethnic_grp];
        
        // Other stats
        Settlements[this_city].gdp_per_cap[ethnic_grp] = HumanPopPrms->gdp_per_cap[ethnic_grp];
        HumanPopPrms->gdp_per_cap_orig[ethnic_grp] = HumanPopPrms->gdp_per_cap[ethnic_grp];

    }
    avg_unemployment /= ((double)bm->K_max_num_ethnic_groups);
    
    // Set up employment and other stats
    HumanPopPrms->tot_unemployment = 0.0;
    for (this_city = 0; this_city < bm->K_max_active_cities; this_city++) {
        for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
            if(bm->flag_prorata_jobs) {
                // Set up employment if not done already
                this_employed = IndustryArray[njobs].tot_employed * Settlements[this_city].population / HumanPopPrms->overall_tot_population;
                live_local = this_employed * IndustryArray[njobs].params[prop_localhousing_id];
                Settlements[this_city].job[njobs].employed = live_local;
                Settlements[this_city].job[njobs].fifo = this_employed - live_local;
                IndustryArray[njobs].rent_beds[this_city] = Settlements[this_city].job[njobs].fifo - IndustryArray[njobs].dorm_beds[this_city];
                if (IndustryArray[njobs].rent_beds[this_city] < 0.0)
                    IndustryArray[njobs].rent_beds[this_city] = 0.0;
            }
            // Set up unemployed
            Settlements[this_city].job[njobs].unemployed = Settlements[this_city].job[njobs].employed * HumanPopPrms->max_unemployed_mig_rate[ethnic_grp] / (1.0 - HumanPopPrms->max_unemployed_mig_rate[ethnic_grp]);
            HumanPopPrms->tot_unemployment += Settlements[this_city].job[njobs].unemployed;
        }
        
        // Find if fishing village
        if (Settlements[this_city].job[fishing_id].employed > 0) {
            Settlements[this_city].fishing_village = TRUE;
        }

    }

    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        HumanPopPrms->rel_employed[njobs] = HumanPopPrms->employed[njobs] / (HumanPopPrms->employed[njobs] + HumanPopPrms->unemployed[njobs] + small_num);
    }

    // Don't calculate GDP until first step of human dimensions model happens
    
    return;
}

/***********************************************************************
 *
 * brief\ Finalise the spatial set-up for patches
 *
 */
void Final_Init_Land_Boxes(MSEBoxModel *bm, int b) {
    double num_marine_spot;
    int i;

    if(verbose)
        printf("Finisalise patch initialisation\n");
    
    get_slope_index(bm, bm->boxes[b].land.slope);
        
    // Get the other indicators
    bm->boxes[b].land.flow = 1.0; // TODO: in systems where don't get saturating rains then make this meaningful
    bm->boxes[b].land.env_degrade = bm->boxes[b].land.pop_gradient * TerrestrialPrms.ecoservice_deg_factor;
    bm->boxes[b].land.water_value = TerrestrialPrms.water_value_param * bm->boxes[b].land.flow;
    bm->boxes[b].land.rain_value = TerrestrialPrms.water_value_param * bm->boxes[b].rainfall;
    bm->boxes[b].land.ecoservices_value = ( bm->boxes[b].land.cropping_value + bm->boxes[b].land.rain_value + bm->boxes[b].land.water_value + bm->boxes[b].land.forest_value - bm->boxes[b].land.env_degrade );

    // Find he number of marine locations
    num_marine_spot = 0.0;
    for (b = 0; b < bm->nbox; b++){
        if (bm->boxes[b].land.beach_cover > 0.0)
            num_marine_spot += 1.0;
    }
    if (!TerrestrialPrms.num_spot_saved) {
        TerrestrialPrms.num_marine_spot_orig = num_marine_spot;
        TerrestrialPrms.num_spot_saved = 1;
    }

    // Finalise rivers
    for (i=0; i < bm->K_num_catchments; i++) {
        TerrestrialPrms.orig_cover[i] = 0.0;
        if (bm->boxes[b].land.river_mouth && (bm->boxes[b].land.water_shed == i)) {
            TerrestrialPrms.orig_cover[i] += bm->boxes[b].land.forest_cover;
        }
    }

    // Calculate starting indicators
    get_C(bm, b, bm->logFile);

    return;
}

/***********************************************************************
 *
 * brief\ Setup values for suitability
 *
 */
void Setup_suit_values(MSEBoxModel *bm) {
    int nu, inu, pid;
    
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        switch (nu) {
            case land_forest_id:
                pid = TerrestrialPrms.IndustryIds[job_forestry_id];
                break;
            case land_plantation_id:
                pid = TerrestrialPrms.IndustryIds[job_plantation_id];
                break;
            case land_crop_id:
                pid = TerrestrialPrms.IndustryIds[job_agricult_id];
                break;
            case land_aquaculture_id:
                pid = TerrestrialPrms.IndustryIds[job_aquacult_id];
                break;
            case land_urban_id:
                pid = TerrestrialPrms.IndustryIds[job_govt_id];
                break;
            case land_tourism_id:
                pid = TerrestrialPrms.IndustryIds[job_tourism_id];
                break;
            case land_mining_id:
                pid = TerrestrialPrms.IndustryIds[job_mining_id];
                break;
            case land_oil_id:
                pid = TerrestrialPrms.IndustryIds[job_oil_id];
                break;
            case land_energy_id:
                pid = TerrestrialPrms.IndustryIds[job_energy_id];
                break;
            case land_port_id:
                pid = TerrestrialPrms.IndustryIds[job_shipping_id];
                break;
            case land_heavyindustry_id:
                pid = TerrestrialPrms.IndustryIds[job_heavyindustry_id];
                break;
            case land_services_id:
                pid = TerrestrialPrms.IndustryIds[job_services_id];
                break;
            case land_other_id:
                pid = TerrestrialPrms.IndustryIds[job_gen_commmunity_id];
                break;
            case land_fish_id:
                pid = TerrestrialPrms.IndustryIds[job_fisheries_id];
                break;
            default:
                quit("No mapping of land use to industry for %d\n", nu);
        }
        
        SuitabilityArray->suit_value[nu] = IndustryArray[pid].params[resource_price_id];
        SuitabilityArray->suit_sortvalue[nu] = SuitabilityArray->suit_value[nu];
    }
    
    // Get final sorted order
    sort_1darray_descending(SuitabilityArray->suit_sortvalue, tot_num_land_uses);
    // Get sort order
    for ( nu = land_forest_id; nu < tot_num_land_uses; nu++ ) {
        for ( inu = land_forest_id; inu < tot_num_land_uses; inu++ ) {
            if (SuitabilityArray->suit_value[nu] == SuitabilityArray->suit_sortvalue[inu]) {
                SuitabilityArray->suit_sortid[inu] = nu;
            }
        }
    }
    
    return;
}

/***********************************************************************
 *
 * brief\ Load the forcing files
 *
 */
void Load_Industry_Forcing_TimeSeries(MSEBoxModel *bm) {
    //int tswarned = 0;
    int id, b;
    char **Indust_ts_names;
    Indust_ts_names = (char **) c_alloc2d(25, K_num_id_ts);
    
    // Create strings to look for
    sprintf(Indust_ts_names[raints_id], "%s", "rainfall");
    
    // Reuse Harvest_Read_Time_Series() routine as populates a list of time series
    Harvest_Read_Time_Series(bm->inputFolder, bm->forceIfname, "Indust_ts", bm->t_units, &bm->tsIndust, &bm->ntsIndust, &bm->tsIndusttype);

    if (bm->ntsIndust) {
        FisheryTimeSeries *this_ts = &bm->tsIndust[0];
    
        /* Assign species ids */
        for (id = 0; id < K_num_id_ts; id++) {
            bm->tsIndustid[id] = -1;
            for (b = 0; b < this_ts->ts.nv; b++) {
                if (strcmp(Indust_ts_names[id], this_ts->ts.varname[b]) == 0) {
                    bm->tsIndustid[id] = b;
                    break;
                }
            }
            if (bm->tsIndustid[id] < 0)
                quit("Did not find time series of industry time series %s - check Indust_ts files contain it\n", Indust_ts_names[b]);
        }
    }
    
    /* Assign box map ids - go from box 0 as assume global time series stored in box 0 */
    for (b = 0; b < bm->nbox; b++) {
        bm->BoxKeyMap[b][industts_key_id] = -1;
        for (id = 0; id < K_num_id_ts; id++) {
            if (b == bm->tsIndust[id].b) {
                bm->BoxKeyMap[b][industts_key_id] = id;
            }
        }
    }
    
    c_free2d(paramStrings);

    return;
}

/**
 * Free up the Industry Time Series.
 *
 */
void Free_Industry_Forcing_TimeSeries(MSEBoxModel *bm){
    
    if(bm->ntsIndust){
        Harvest_Free_Time_Series(bm->tsIndust, bm->ntsIndust);
    }
    
}
