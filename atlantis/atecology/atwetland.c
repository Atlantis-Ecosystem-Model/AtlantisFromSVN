/**
 \file
 \brief C file for process subroutines dealing with mangroves (copied across from Sabah CORSA model)
 \ingroup atEcology

 File:	atwetland.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with mangroves and marshes developed by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "atecology.h"

/*************************************************************************/
// Prototypes

static double Get_Local_Herbivore_Biomass(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp);

/*************************************************************************//**/

/*
 * \brief Call to mangrove routines streamed based on whether complex or simple wetlands in play
 *
 */
void Grow_Mangroves(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double sp_biom, double light_level) {
 
    switch (bm->flag_wetlands_model) { // 0 = off, 1 = simple, 2 = complex
        case 0:
            quit ("How ask for growth if not actually active?\n");
            break;
        case 1:
        	Grow_Simple_Mangroves(bm, boxLayerInfo, llogfp, guild, cohort, sp_biom, light_level);
            break;
        case 2:
            Grow_Complex_Mangroves(bm, boxLayerInfo, llogfp, guild, cohort, sp_biom, light_level);
            break;
    }
    return;
}

    
/*
 * \brief Main mangrove routine (covers growth, aging, recruitment and mortality)
 *
 */
void Grow_Simple_Mangroves(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double sp_biom, double light_level) {
    double harvest, capacity_check, growth;
    int sp_id = (int)(FunctGroupArray[guild].speciesParams[mangroveID_id]);
    double mangrove_prod_mu = FunctGroupArray[guild].speciesParams[mangrove_prod_mu_id];
    double mang_growth_rate = FunctGroupArray[guild].scaled_mum[cohort];
    MangrovePrm[sp_id].forest_cover[cohort] = sp_biom / FunctGroupArray[guild].speciesParams[mass_per_area_wood_id];
    
    if (verbose && (bm->dayt >= bm->checkstart))
        printf("Do mangroves\n");
    
    // Find harvest
    harvest = MangrovePrm[sp_id].harvest_rate[cohort] * sp_biom;
    if ( harvest > sp_biom )
        harvest = sp_biom;
    FunctGroupArray[guild].dead[cohort] = harvest;
    
    /*
    if(guild == 18)
        fprintf(llogfp,"Time %e, box%d-%d %s-%d has dead: %e\n", bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guild].groupCode, cohort, FunctGroupArray[guild].dead[cohort]);
     */
                   
    // Calculate new biomass
    capacity_check = pow(MangrovePrm[sp_id].forest_cover[cohort], mangrove_prod_mu);   // As mangrove_cover of 1.0 is max possible you don't need an explicit carrying_capacity
    growth = mang_growth_rate * ( 1.0 - capacity_check );
    growth *= MangrovePrm[sp_id].forest_cover[cohort];
    FunctGroupArray[guild].growth[cohort] = growth * sp_biom;
    
    if(bm->newmonth)
        fprintf(llogfp, "Time: %e box%d-%d mangrove %s-%d growth: %e sp_biom: %e, forest_cover: %e, capacity_check: %e, mang_growth_rate: %e, dead: %e\n", bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guild].groupCode, cohort, FunctGroupArray[guild].growth[cohort], sp_biom, MangrovePrm[sp_id].forest_cover[cohort], capacity_check, mang_growth_rate, harvest);

    // Sanity check
    if ( MangrovePrm[sp_id].forest_cover[cohort] < 0.0 )
        MangrovePrm[sp_id].forest_cover[cohort] = 0.0;
    
    if(bm->newmonth)
        fprintf(llogfp, "Time: %e box%d-%d mangrove %s-%d growth: growth: %e sp_biom: %e, forest_cover: %e, capacity_check: %e, mang_growth_rate: %e, dead: %e\n", bm->dayt, bm->current_box, bm->current_layer, FunctGroupArray[guild].groupCode, cohort, FunctGroupArray[guild].growth[cohort], sp_biom, MangrovePrm[sp_id].forest_cover[cohort], capacity_check, mang_growth_rate, harvest);
    
     return;
}

/*
 * \brief Main mangrove routine (covers growth, aging, recruitment and mortality) with age structured growth
 *
 */
void Grow_Complex_Mangroves(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double sp_biom, double light_level) {
    int ns;
    double mangrove_cover, cum_leaf_area, lim_salt, mangrove_prod, rel_nut_surf, lim_nut, lim_temp, lim_scalar, light_pen_new,
        floor_light, light_new, light_lim_new, seeds, rec, new_sp_biom;
    // double prop_area;
    double seed_pred_effect = 0.0;
    double herbinvert_biomass = 0.0;
    int sp_id = (int)(FunctGroupArray[guild].speciesParams[mangroveID_id]);
    double tree_diam = MangrovePrm[sp_id].tree_diameter[cohort];
    //double height = MangrovePrm[sp_id].tree_height[cohort];
    //double mang_prop = MangrovePrm[sp_id].forest_prop_age[cohort];
    double Pavail = bm->boxes[bm->current_box].sm.tr[0][SoilP_i];
    
    // Leaf mass, basal area and woody biomass
    double base_area = ( 3.1415926 * (tree_diam * 0.5) * (tree_diam * 0.5)) * sp_biom;
    //double leaf_mass = ( FunctGroupArray[guild].speciesParams[size_coefft * pow(tree_diam, FunctGroupArray[guild].speciesParams[size_exp]) ) * sp_biom;
    //double tree_mass = base_area * height * FunctGroupArray[guild].speciesParams[mass_per_area_wood] * FunctGroupArray[guild].speciesParams[rel_density];

    // Calculate cover
    mangrove_cover = base_area / (bm->boxes[bm->current_box].area * FunctGroupArray[guild].speciesParams[rel_density_id]);
    if (mangrove_cover > 1.0)
        mangrove_cover = 1.0;
    if (mangrove_cover < 0.0)
        mangrove_cover = 0.0;
    MangrovePrm[sp_id].forest_cover[cohort] = mangrove_cover;
    MangrovePrm[sp_id].leaf_cover[cohort] = sp_biom * FunctGroupArray[guild].speciesParams[area_per_mass_id];
    //prop_area = mangrove_cover * mang_prop * bm->boxes[bm->current_box].area * FunctGroupArray[guild].speciesParams[rel_density_id];

    // Find level of local herbivores
    herbinvert_biomass = Get_Local_Herbivore_Biomass(bm, boxLayerInfo, llogfp);
    
    // Do seed predation rate - TO DO make this more dynamically explicit in the future?
    if ( herbinvert_biomass > 0.0) {
        seed_pred_effect = FunctGroupArray[guild].speciesParams[seed_pred_prop_id];
    }
    
    // Mangrove above ground - using matrix model of Rajkaran & Adams (2012) and components of ABM by Chen & Twilley (1998)
    lim_salt = 1.0 / (1.0 + exp(FunctGroupArray[guild].speciesParams[salt_const_id] * (FunctGroupArray[guild].speciesParams[k_salt_id] - current_SALT)));
    mangrove_prod = FunctGroupArray[guild].speciesParams[mangrove_max_prod_id] * ( Pavail - FunctGroupArray[guild].speciesParams[Pmin_id] ) / ( Pavail - FunctGroupArray[guild].speciesParams[Pmin_id] + FunctGroupArray[guild].speciesParams[k_P_id] );
    rel_nut_surf = mangrove_prod / FunctGroupArray[guild].speciesParams[Pmax_id];
    lim_nut = FunctGroupArray[guild].speciesParams[nut_const_id] + FunctGroupArray[guild].speciesParams[nut_coefftA_id] * rel_nut_surf + FunctGroupArray[guild].speciesParams[nut_coefftB_id] * rel_nut_surf * rel_nut_surf;
    lim_temp = 1.0 - FunctGroupArray[guild].speciesParams[min_mangrove_temp_id] / ( AIRtemp * AIRtemp );
    lim_scalar = lim_salt * lim_nut * lim_temp;               //so can bring in nutrient stress, flooding, salinity, temperature etc effects on growth - from Chen & Twilley (1998)
    
    if ( lim_scalar < 0.0)
        lim_scalar = 0.0;
                       
    // Need to find cumulative shading of larger sized trees - assume size bin 0 = smallest sapling and the larger age classes are larger trees
    // So to get cumulative leaf area by summing up over trees larger than current size bin
    cum_leaf_area = 0.0;
    for ( ns = cohort; ns < FunctGroupArray[guild].numCohortsXnumGenes; ns++ ) {
        cum_leaf_area += boxLayerInfo->localEPITracers[FunctGroupArray[guild].totNTracers[ns]];
    }
    
    // Get light limitation
    floor_light = MangrovePrm[sp_id].FloorLight[bm->current_box];
    light_pen_new = light_level * exp(-1.0 * FunctGroupArray[guild].speciesParams[k_attenuation_canopy_id] * cum_leaf_area );
    if (light_pen_new < FunctGroupArray[guild].speciesParams[min_light_id]) {
        light_pen_new = FunctGroupArray[guild].speciesParams[min_light_id];
    }
    if (!cohort) {
        MangrovePrm[sp_id].FloorLight[bm->current_box] = light_pen_new;
        floor_light = light_pen_new;
    }
    light_new = light_pen_new / light_level;
    light_lim_new = FunctGroupArray[guild].speciesParams[shade_tol_id] * ( 1.0 - exp(-1.0 * FunctGroupArray[guild].speciesParams[k_lightA_id] * (light_new - FunctGroupArray[guild].speciesParams[k_lightB_id])));
    if (light_lim_new < 0.0)
        light_lim_new = 0.0;
    seeds = sp_biom * MangrovePrm[sp_id].fecund_coefft[cohort] * FunctGroupArray[guild].FSPB[cohort];
    MangrovePrm[sp_id].Mangrove_Recruitment[bm->current_box] += (seeds * floor_light * floor_light * ( 1.0 - MangrovePrm[sp_id].flood_effect[bm->current_box]) * ( 1.0 - seed_pred_effect ) + FunctGroupArray[guild].speciesParams[seed_spread_id] + MangrovePrm[sp_id].restore_num[bm->current_box]);
    
    // Deal with mangrove growth
    rec = 0.0;
    if (!cohort) {
        rec = MangrovePrm[sp_id].Mangrove_Recruitment[bm->current_box];
        MangrovePrm[sp_id].Mangrove_Recruitment[bm->current_box] = 0.0; // Reset for next time
    }
    new_sp_biom = rec + sp_biom * (MangrovePrm[sp_id].persist_rate[cohort] + MangrovePrm[sp_id].age_up[cohort] * lim_scalar * light_lim_new);
    
    /*
    if (bm->current_box == 57)
        fprintf(llogfp, "Time: %e %s-%d in box%d-%d has biomass: %e rec: %e, persist: %e age_up: %e lim_scalar: %e light_lim_new: %e mort_rate: %e harvest: %e\n", bm->dayt, FunctGroupArray[guild].groupCode, cohort, bm->current_box, bm->current_layer, sp_biom, rec, MangrovePrm[sp_id].persist_rate[cohort], MangrovePrm[sp_id].age_up[cohort], lim_scalar, light_lim_new, MangrovePrm[sp_id].mort_rate[cohort], MangrovePrm[sp_id].harvest_rate[cohort]);
    */
    
    FunctGroupArray[guild].growth[cohort] = new_sp_biom;
    
    // Mortality
    FunctGroupArray[guild].mortality[cohort] = MangrovePrm[sp_id].mort_rate[cohort] * sp_biom;
    FunctGroupArray[guild].dead[cohort] = MangrovePrm[sp_id].harvest_rate[cohort] * sp_biom;
    
    /*
    if(guild == 18)
        fprintf(llogfp,"WFT?!\n");

    
    if ((bm->current_box == 57) && bm->newmonth)
        fprintf(llogfp, "Time: %e %s-%d in box%d-%d has starting biomass: %e and growth: %e, mort: %e dead: %e\n", bm->dayt,  FunctGroupArray[guild].groupCode, cohort, bm->current_box, bm->current_layer, sp_biom, FunctGroupArray[guild].growth[cohort], FunctGroupArray[guild].mortality[cohort], FunctGroupArray[guild].dead[cohort]);
     */
    
	return;
}

/*
 * \brief Getting herbivore biomass at this location
 *
 */
static double Get_Local_Herbivore_Biomass(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    double ans_biom = 0.0;
    int predatorID, pred_age, preyID, sn, rn, den, habitat, pid;
    double *tracerArray;
    
    for (habitat = 0; habitat < bm->num_active_habitats; habitat++) {
        tracerArray = getTracerArray(boxLayerInfo, habitat);
        for ( predatorID = 0; predatorID < bm->K_num_tot_sp; predatorID++ ) {
            for (pred_age = 0; pred_age < FunctGroupArray[predatorID].numCohortsXnumGenes; pred_age++) {
                for ( preyID = 0; preyID < bm->K_num_tot_sp; preyID++ ) {
                    if (spPreyAvail[predatorID][pred_age][preyID][habitat] > 0) {
                        if(FunctGroupArray[predatorID].speciesParams[flag_id]){
                            switch (FunctGroupArray[predatorID].groupAgeType) {
                                case AGE_STRUCTURED:
                                    if(FunctGroupArray[predatorID].habitatCoeffs[habitat] > 0) {
                                        sn = FunctGroupArray[predatorID].structNTracers[pred_age];
                                        rn = FunctGroupArray[predatorID].resNTracers[pred_age];
                                        den = FunctGroupArray[predatorID].NumsTracers[pred_age];
                                        ans_biom += (tracerArray[sn] + tracerArray[rn]) * tracerArray[den] * FunctGroupArray[predatorID].habitatCoeffs[habitat];
                                    }
                                    break;
                                case AGE_STRUCTURED_BIOMASS:
                                case BIOMASS:
                                    if(FunctGroupArray[predatorID].habitatCoeffs[habitat] > 0) {
                                        pid = FunctGroupArray[predatorID].totNTracers[pred_age];
                                        ans_biom += tracerArray[pid] * bm->boxes[bm->current_box].dz[bm->current_layer] * bm->boxes[bm->current_box].area * FunctGroupArray[predatorID].habitatCoeffs[habitat];
                                    }
                                    break;
                            }
                        }
                    }
                }
            }
        }
    }

    return ans_biom;
}

/*
 * \brief Doing soil calculations - largely based on Chen and Twilley 1999
 *
 */
void Soil_Dynamics(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    int ns, soillayer, guild, sp_id;
    double tot_tree_mass = 0.0;
    double tot_leaf_mass = 0.0;
    double tot_base_area = 0.0;
    double this_biom, this_tree_diam, this_base_area, this_height, mangrove_above_biom, litter_prod, net_dead_leaves, net_dead_twigs, net_dead_wood, old_lab_det, old_ref_det, old_fine_prod, old_large_prod, old_sed_depth, old_nut_lab, old_nut_ref, old_nut_P, old_nut_remin, prev_nut_remin, Pavail, sed_depth, root_mass_new, root_mass, fine_root_prod, large_root_prod, lab_detrit_new, ref_detrit_new, lab_det_decay, nut_lab_new, nut_ref_new, nut_remin_new, nut_P_new, tot_soil_OM, tot_soil_nut;
    //double inorganic_surf;
    //int pid;
    
    // Initialisation of soil layer local variables
    old_lab_det = 0.0;
    old_ref_det = 0.0;
    old_fine_prod = 0.0;
    old_large_prod = 0.0;
    old_sed_depth = 0.0;
    old_nut_lab = 0.0;
    old_nut_ref = 0.0;
    old_nut_P = 0.0;
    old_nut_remin = 0.0;
    prev_nut_remin = 0.0;
    Pavail = 0.0;
    tot_soil_OM = 0.0;
    tot_soil_nut = 0.0;

    // Get cumulative values
    for ( guild = 0; guild < bm->K_num_tot_sp; guild++ ) {
        if (FunctGroupArray[guild].groupType == MANGROVES){
            sp_id = (int)(FunctGroupArray[guild].speciesParams[mangroveID_id]);
            for ( ns = 0; ns < FunctGroupArray[guild].numCohortsXnumGenes; ns++ ) {
                //pid = FunctGroupArray[guild].totNTracers[ns];
                this_biom = boxLayerInfo->localEPITracers[FunctGroupArray[guild].totNTracers[ns]];
                tot_leaf_mass += this_biom * FunctGroupArray[guild].speciesParams[area_per_mass_id];
                this_tree_diam = MangrovePrm[sp_id].tree_diameter[ns];
                this_base_area = ( 3.1415926 * (this_tree_diam * 0.5) * (this_tree_diam * 0.5)) * this_biom;
                this_height = MangrovePrm[sp_id].tree_height[ns];
                tot_tree_mass += this_base_area * this_height * FunctGroupArray[guild].speciesParams[mass_per_area_wood_id] * FunctGroupArray[guild].speciesParams[rel_density_id];
                tot_base_area += this_base_area;
                FunctGroupArray[guild].prodnDL[ns] = 0.0;
            }
            mangrove_above_biom = tot_leaf_mass + tot_tree_mass;

            // Calculate litter production
            litter_prod = (FunctGroupArray[guild].speciesParams[litter_prod_const_id] + FunctGroupArray[guild].speciesParams[litter_prod_coefft_id] * tot_base_area);
            net_dead_leaves = FunctGroupArray[guild].speciesParams[leaf_2_tot_litter_id] * litter_prod * ( 1.0 - FunctGroupArray[guild].speciesParams[litter_export_rate_id]);
            net_dead_twigs = ( 1.0 - FunctGroupArray[guild].speciesParams[leaf_2_tot_litter_id] ) * litter_prod * ( 1.0 - FunctGroupArray[guild].speciesParams[litter_export_rate_id] );
            net_dead_wood = FunctGroupArray[guild].speciesParams[wood_turnover_rate_id] * mangrove_above_biom * ( 1.0 - FunctGroupArray[guild].speciesParams[litter_export_rate_id] );
            //inorganic_surf = FunctGroupArray[guild].speciesParams[sed_deposit_rate_id] - FunctGroupArray[guild].speciesParams[ash_id] * ( litter_prod + FunctGroupArray[guild].speciesParams[wood_turnover_rate_id] * mangrove_above_biom);


            // Soil calculations
            sed_depth = 0.0;
            for ( soillayer = 0; soillayer < bm->K_num_soil_layers; soillayer++ ){
                sed_depth += bm->boxes[bm->current_box].soil_layer_dz[soillayer];
                root_mass_new = FunctGroupArray[guild].speciesParams[root_surface_id];
                if ( soillayer > 0 ) {
                    root_mass_new = FunctGroupArray[guild].speciesParams[root_surface_id] * (exp( -1.0 * FunctGroupArray[guild].speciesParams[root_atten_rate_id] * old_sed_depth ) - exp( -1.0 * FunctGroupArray[guild].speciesParams[root_atten_rate_id] * sed_depth )) / (FunctGroupArray[guild].speciesParams[root_atten_rate_id]);  // was (-1.0 * root_atten_rate) in Chen and Twilley 1999 but that gives negative root mass
                }
                root_mass = bm->boxes[bm->current_box].soil_rootmass[soillayer];
                bm->boxes[bm->current_box].soil_rootmass[soillayer] = root_mass_new;
                fine_root_prod = FunctGroupArray[guild].speciesParams[fine_root_rate_id] * root_mass;
                large_root_prod = FunctGroupArray[guild].speciesParams[wood_decay_rate_id] * root_mass;
                
                lab_detrit_new = net_dead_leaves * ( 1.0 - FunctGroupArray[guild].speciesParams[lignin_content_id] ) * ( 1.0 - FunctGroupArray[guild].speciesParams[ash_id] );
                ref_detrit_new = ( FunctGroupArray[guild].speciesParams[lignin_content_id] * net_dead_leaves + ( 1.0 - FunctGroupArray[guild].speciesParams[resp_loss_id] ) * (FunctGroupArray[guild].speciesParams[twig_decay_rate_id] * net_dead_twigs + FunctGroupArray[guild].speciesParams[wood_decay_rate_id] * net_dead_wood)) * ( 1.0 - FunctGroupArray[guild].speciesParams[ash_id] );
                lab_det_decay = FunctGroupArray[guild].speciesParams[lab_det_decay_surf_id];
                if (sed_depth > FunctGroupArray[guild].speciesParams[soil_horizon_id]) {
                    lab_det_decay = FunctGroupArray[guild].speciesParams[lab_det_decay_deep_id];
                }
                if ( soillayer > 0 ) {
                    lab_detrit_new = old_lab_det - lab_det_decay * old_lab_det + (((1.0 - FunctGroupArray[guild].speciesParams[fine_ref_id]) * old_fine_prod) + (1.0 - FunctGroupArray[guild].speciesParams[large_ref_id]) * old_large_prod) * (1.0 - FunctGroupArray[guild].speciesParams[ash_id]) + old_ref_det * FunctGroupArray[guild].speciesParams[ref_det_decay_id] * (1.0 - FunctGroupArray[guild].speciesParams[resp_loss_id]);
                    ref_detrit_new = old_ref_det - FunctGroupArray[guild].speciesParams[ref_det_decay_id] * old_ref_det + (FunctGroupArray[guild].speciesParams[fine_ref_id] * old_fine_prod + FunctGroupArray[guild].speciesParams[large_ref_id] * old_large_prod) * (1.0 - FunctGroupArray[guild].speciesParams[ash_id]) + lab_det_decay * old_lab_det * FunctGroupArray[guild].speciesParams[k_DL_2_DR_id];
                }
    
                // Sediment nutrients (N and P)
                nut_lab_new = (1.0 - FunctGroupArray[guild].speciesParams[leaf_ref_id]) * FunctGroupArray[guild].speciesParams[ref_litter_id] * net_dead_leaves + (1.0 - FunctGroupArray[guild].speciesParams[input_ref_id]) * FunctGroupArray[guild].speciesParams[nut_input_id];
                nut_ref_new = FunctGroupArray[guild].speciesParams[leaf_ref_id] * FunctGroupArray[guild].speciesParams[ref_litter_id] * net_dead_leaves + FunctGroupArray[guild].speciesParams[input_ref_id] * FunctGroupArray[guild].speciesParams[nut_input_id] + (1.0 - FunctGroupArray[guild].speciesParams[resp_loss_id]) * FunctGroupArray[guild].speciesParams[ref_resid_litter_id] * (FunctGroupArray[guild].speciesParams[twig_decay_rate_id] * net_dead_twigs + FunctGroupArray[guild].speciesParams[wood_decay_rate_id] * net_dead_wood);
                nut_remin_new = FunctGroupArray[guild].speciesParams[remin_rate_id] * nut_lab_new;
                nut_P_new = FunctGroupArray[guild].speciesParams[P_deposit_id] + FunctGroupArray[guild].speciesParams[litter_P_id] * ( net_dead_leaves + FunctGroupArray[guild].speciesParams[twig_decay_rate_id] * net_dead_twigs + FunctGroupArray[guild].speciesParams[wood_decay_rate_id] * net_dead_wood );
                if ( soillayer > 0 ) {
                    nut_remin_new = FunctGroupArray[guild].speciesParams[remin_rate_id] * old_nut_lab * old_nut_P;
                    nut_lab_new = old_nut_lab + (1.0 - FunctGroupArray[guild].speciesParams[leaf_ref_id]) * FunctGroupArray[guild].speciesParams[root_nut_id] * ( fine_root_prod + large_root_prod ) - FunctGroupArray[guild].speciesParams[loss_rate_id] * FunctGroupArray[guild].speciesParams[resid_time_id] * prev_nut_remin;
                    nut_ref_new = old_nut_ref + FunctGroupArray[guild].speciesParams[leaf_ref_id] * FunctGroupArray[guild].speciesParams[root_nut_id] * ( fine_root_prod + large_root_prod );
                    nut_P_new = old_nut_P + FunctGroupArray[guild].speciesParams[litter_P_id] * ( fine_root_prod + large_root_prod ) - FunctGroupArray[guild].speciesParams[loss_rate_id] * FunctGroupArray[guild].speciesParams[resid_time_id] * nut_remin_new / FunctGroupArray[guild].speciesParams[P_N_remin_id];
                }
                if ( soillayer < 1) { // as fine root uptake is in top layers of soil (i.e. top 5cm)
                    Pavail += nut_P_new;
                }
                
                
                // Get totals to fold over
                tot_soil_OM += lab_detrit_new + ref_detrit_new + root_mass_new * (1.0 - FunctGroupArray[guild].speciesParams[ash_id]);
                tot_soil_nut += nut_lab_new + nut_ref_new + FunctGroupArray[guild].speciesParams[root_nut_id] * root_mass_new;
                FunctGroupArray[guild].prodnDL[0] += lab_detrit_new;
                FunctGroupArray[guild].prodnDR[0] += ref_detrit_new;

                // Fold over values for next iteration
                old_fine_prod = fine_root_prod;
                old_large_prod = large_root_prod;
                old_lab_det = lab_detrit_new;
                old_ref_det = ref_detrit_new;
                old_sed_depth = sed_depth;
                old_nut_lab = nut_lab_new;
                old_nut_ref = nut_ref_new;
                old_nut_P = nut_P_new;
                if (soillayer == 1) {
                    prev_nut_remin = nut_remin_new;
                } else {
                    prev_nut_remin = old_nut_remin; // i.e. 2 layers higher
                }
                old_nut_remin = nut_remin_new;
            }
        }
    }
            
    // Store box values for reporting
    bm->boxes[bm->current_box].soil_tot_nut = tot_soil_nut;
    bm->boxes[bm->current_box].soil_tot_OM = tot_soil_OM;

    return;
    
}

/*
 * \brief Map soil array to output tracers so can do netcdf reporting
 *
 */
void Map_Soil_Output(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp){
    
    boxLayerInfo->localSEDTracers[tot_soilOM_i] += bm->boxes[bm->current_box].soil_tot_OM;
    boxLayerInfo->localSEDTracers[tot_soilnut_i] += bm->boxes[bm->current_box].soil_tot_nut;
    
    return;
}

/*
 * \brief Get Mangrove cover
 *
 */
double Get_Mangrove_Cover(MSEBoxModel *bm, int sp_id, double sp_biom, double base_area, FILE *llogfp){
    double ans = 0.0;
    
    switch (bm->flag_wetlands_model) { // 0 = off, 1 = simple, 2 = complex
        case 0:
            quit ("How ask for growth if not actually active?\n");
            break;
        case 1: // Simple forest
            ans = sp_biom / FunctGroupArray[sp_id].speciesParams[mass_per_area_wood_id];
            break;
        case 2: // Leaves and trunks - complicated model
            ans = base_area / (bm->boxes[bm->current_box].area * FunctGroupArray[sp_id].speciesParams[rel_density_id]);
            break;
    }
    
    return ans;
}


/**********************************************************************************************************
*
* Marsh routines - using Marani et al 2010 (in River, Coastal and Estuarine Morphodynamics)
*
**********************************************************************************************************/
void Grow_Marshes(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double sp_biom, double light_level) {
    //double sed_por = bm->boxes[bm->current_box].sm.porosity[0];
    double sed_conc, settling_flux, trapping_flux, erosion_flux, vege_buffer, erosion_theshold, depth_based_growth, compete_scalar,
        depth_based_mort, thresh_depth, comparison_depth, sed_flux, sp_grow, sp_mort;
    //double flux_marsh_biom, change_in_depth;
    double mum = FunctGroupArray[guild].mum[0];
    double mumB = FunctGroupArray[guild].speciesParams[marsh_growth_const_id];
    double mL = FunctGroupArray[guild].speciesParams[mL_id];
    double mS = FunctGroupArray[guild].speciesParams[mS_id];
    double local_depth = bm->boxes[bm->current_box].botz;
    double compete_space = 0.0;
    double submerge_tol = -1.0 * FunctGroupArray[guild].speciesParams[marsh_submerge_tol_id];  // To go from +ve value read in for a depth to depth as used in Atlantis
    int sp = 0;
    int sp_id, nc;
    
    // Marshes assumed to happen once per time step
    if (it_count != 1)
        return;

    // Deal with change in sediment evaluation
    if (sp_biom > 0)
        vege_buffer = 1.0;
    else
        vege_buffer = 0.0;
    
    if (local_depth <= (-1.0 * FunctGroupArray[guild].speciesParams[crit_depth_id]))
        erosion_theshold = FunctGroupArray[guild].speciesParams[erosion_rateA_id];
    else
        erosion_theshold = FunctGroupArray[guild].speciesParams[erosion_rateB_id];
    
    sed_conc = bm->boxes[bm->current_box].tr[bm->current_layer][SED_i];  // The background level of suspended sediment coming from open water happens explicitly in advection/transport model rather than including as a background term here
    settling_flux = (1.0 / bm->sed_density) * sed_conc * bm->tinfo[SED_i].svel;
    trapping_flux = (1.0 / bm->sed_density) * sed_conc * FunctGroupArray[guild].speciesParams[flux_alpha_id] * pow(sp_biom, FunctGroupArray[guild].speciesParams[flux_beta_id]);
    erosion_flux = (FunctGroupArray[guild].speciesParams[erosion_rate_base_id] / bm->sed_density) * (1.0 - vege_buffer) * ((bm->boxes[bm->current_box].stress - erosion_theshold) / erosion_theshold);

    //fprintf(llogfp,"Time %e box %d trapping_flux: %e 1/sed_dens: %e sed_conc: %e alpha: %e pow: %e\n", bm->dayt, bm->current_box, trapping_flux, (1.0 / bm->sed_density), sed_conc, FunctGroupArray[guild].speciesParams[flux_alpha_id], pow(sp_biom, FunctGroupArray[guild].speciesParams[flux_beta_id]));
    
    // TODO: Use change_in_depth somehow
    //change_in_depth = (settling_flux / (1.0 - sed_por)) + (trapping_flux / (1.0 - sed_por)) + FunctGroupArray[guild].speciesParams[litter_prod_coefft_id] * sp_biom - (erosion_flux / (1.0 - sed_por)) - (bm->rate_sealevel_rise * bm->dt);
    
    // Find space competition
    for ( sp = 0; sp < bm->K_num_tot_sp; sp++ ) {
        if (FunctGroupArray[sp].groupType == MANGROVES){
            sp_id = (int)(FunctGroupArray[sp].speciesParams[mangroveID_id]);
            for (nc = 0; nc < FunctGroupArray[sp].numCohortsXnumGenes; nc++) {
                compete_space += MangrovePrm[sp_id].forest_cover[nc];
            }
        }
    }
    compete_scalar = 1.0 - compete_space;
    if (compete_scalar < 0.0)
        compete_scalar = 0.0;
    
    // Vegetation dynamics
    thresh_depth = -1.0 * FunctGroupArray[guild].speciesParams[crit_depth_id];
    depth_based_growth = mum * (local_depth / (thresh_depth + small_num)) + mumB;
    comparison_depth = -1.0 * local_depth;
    depth_based_mort = ((comparison_depth * mL) / (thresh_depth + small_num)) + mS;
    
    if (local_depth >= FunctGroupArray[guild].speciesParams[maxdepth_id]) {
        depth_based_growth = 0.0;
        depth_based_mort = 1.0;
    }
    
    sp_grow = (compete_scalar * depth_based_growth * sp_biom / FunctGroupArray[guild].speciesParams[max_id]) * (FunctGroupArray[guild].speciesParams[max_id] - sp_biom);
    sp_mort = depth_based_mort * sp_biom;
    //flux_marsh_biom = sp_grow - depth_based_mort * sp_biom;   //TODO: Needed in a calcualtion?
    
    // Record keeping
    if (bm->settling == 1)
        settling_flux = 0;  // As settling_flux covered explictly in settleBMwc()
    if (bm->resuspension == 1)
        erosion_flux = 0;   // As erision covered in resuspendBM()
    sed_flux = trapping_flux + settling_flux - erosion_flux;
    
    // Sanity check based on depth - to catch when major change in geometry
    if (bm->boxes[bm->current_box].botz < submerge_tol){
        sp_grow = 0.0;
        sp_mort = sp_biom;  // i.e. 100% mortality        
    }
   
    FunctGroupArray[guild].growth[0] = sp_grow;
    FunctGroupArray[guild].mortality[0] = sp_mort;
	bm->calcMLinearMort[guild][current_id] += sp_mort;
	bm->calcTrackedMort[guild][0][0][ongoingM1_id] += (FunctGroupArray[guild].mortality[0] * FunctGroupArray[guild].speciesParams[Mdt_id]);
    bm->calcTrackedMort[guild][0][0][ongoingIndust_id] += (FunctGroupArray[guild].indust_dead[0][bm->current_box] * FunctGroupArray[guild].speciesParams[Mdt_id]);
    
    // Sediments assumed to happen once per time step
    bm->boxes[bm->current_box].sm.dz[0] += (sed_flux * bm->dt) / bm->boxes[bm->current_box].area;

    /*
    if ((bm->current_box == 164) && bm->newmonth)
        fprintf(llogfp, "Time: %e %s box%d-%d has starting biomass: %e and growth: %e, mort: %e\n", bm->dayt,  FunctGroupArray[guild].groupCode, bm->current_box, bm->current_layer, sp_biom, sp_grow, sp_mort);
     */
    
    return;
}

