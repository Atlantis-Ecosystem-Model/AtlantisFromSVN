/**
 \file
 \brief C file for process subroutines dealing with mangroves (copied across from Sabah CORSA model)
 \ingroup atEcology

 File:	atbenthos.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with benthos (derived from InVitro ngridbenthos) by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "atecology.h"

/*************************************************************************/
// Prototypes

int PickTarget(int *ix, int nix);

double GetSubstrate(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, int cohort);
double GetAvailFood(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, int cohort, FILE *llogfp);

void Benthos_Space_Competition(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, int cohort, double *inhibition, double *overgrowth, double *space_remaining, FILE *llogfp);

void check_acidification(MSEBoxModel *bm, int guild, double *acid_lim);
void check_acid_sulphates(MSEBoxModel *bm, int guild, double *do_damage, double *acid_lim);
void check_bleaching(MSEBoxModel *bm, int guild, double *bleach_mort);

/*************************************************************************//**/

/*
 * \brief Main Invitro style benthos routine (covers growth, aging, recruitment and mortality)
 *
 */
void Benthos_Behaviour(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, FILE *llogfp, int guild, int cohort, double light_level) {
	int n, nages, tg, b;
    int temp_sensitive_sp = (int) (FunctGroupArray[guild].speciesParams[flagtempsensitive_id]);
	int acid_sensitive_sp = (int)(FunctGroupArray[guild].speciesParams[flagacidsensitive_id]);
	int pHsensitive_sp = (int) (FunctGroupArray[guild].speciesParams[flagpHsensitive_id]);
	double step1, step2, ngrow, propage, fromyounger, nage, damcontrib, enviro_mod, depth,
        sediments, inhibition, overgrowth, feeding_mod, search_rate, AE, GR, orig_cover,
        here_depth, prey_biom, fragin, fraglap, horiz_growth, new_growth, spawn, do_damage, mS;
	double sed = 0;
	double qstart = 0;
	double qfrag = 0;
	double qnew = 0;
	double qgrow = 0;
	double qfragnew = 0;
	double qdie = 0;
	double qbleach = 0;
	double oldvalue = 0;
	double totHab = 0;
	double irr_lim = 1.0;
	double new_cell_biomass = 0;
	double new_cell_height = 0;
	double space_remaining = 1.0;
    double bencover = 0.0;
    double acid_lim = 1.0;
    double acidif_lim = 1.0;
    double bleach_mort = 0.0;
    double clearing_damage = 0.0;
    double this_cover = 0.0;
    double totbio = 0.0;
    double totgrowth = 0.0;
    double npts = (double) (bm->nbox);
    double holling_n = 1.0;
    double sp_kirr_base = FunctGroupArray[guild].speciesParams[kirr_base_id];
    double sp_clearing_damage_rate = FunctGroupArray[guild].speciesParams[clearing_damage_rate_id];
    int func_resp = (int) FunctGroupArray[guild].speciesParams[predcase_id];
    int sp_flag_enable_irrad = (int) FunctGroupArray[guild].speciesParams[flag_enable_irrad_id];
    int sp_flag_explicit_feed = (int) FunctGroupArray[guild].speciesParams[flag_explicit_feed_id];
    
	/* Update global properties - get sediment state */
    if (bm->current_box == bm->first_box) {
        BenthosPrm[guild].reltotbencover = 0.0;
        for (b = 0; b < bm->nbox; b++) {
            BenthosPrm[guild].reltotbencover += bm->boxes[b].epi[FunctGroupArray[guild].CoverTracer];
        }
        BenthosPrm[guild].reltotbencover /= npts;
        if(BenthosPrm[guild].reltotbencover > 1.0) BenthosPrm[guild].reltotbencover = 1.0;
        if(BenthosPrm[guild].reltotbencover < 0.0) BenthosPrm[guild].reltotbencover = small_num;

        for (b = 0; b < bm->nbox; b++) {
            BenthosPrm[guild].reltotbencover_prop[b] = (bm->boxes[b].epi[FunctGroupArray[guild].CoverTracer] / BenthosPrm[guild].reltotbencover);
        }
    }

    /* Get new substrate for the cell */
    sediments = GetSubstrate(bm, boxLayerInfo, guild, cohort);

    /* Update the individual habitat grid cells */
    orig_cover = bm->boxes[bm->current_box].epi[FunctGroupArray[guild].CoverTracer];
	
    if (orig_cover) {
        qfrag = BenthosPrm[guild].frag[bm->current_box];
        new_cell_biomass = 0;
        new_cell_height = 0;
            
		for (n = 0; n < FunctGroupArray[guild].numStages; n++) {
            BenthosPrm[guild].nsgrow[n] = 0;
        }
            
        // Get depth
        depth = bm->boxes[bm->current_box].botz;
        
        // Get irradiance
        if (!sp_flag_enable_irrad)
            irr_lim = 1.0;  // If no irradiance limitation
        else {
            irr_lim = min(light_level / sp_kirr_base, 1.0);
		}
        
        // Check for ocean acidification
		if (pHsensitive_sp)
            check_acidification(bm, guild, &acid_lim);
        
        // Check for bleaching
		if (temp_sensitive_sp)
            check_bleaching(bm, guild, &bleach_mort);
        
        // Check for acid sulphate soils
        do_damage = 0.0;
		if (acid_sensitive_sp)
            check_acid_sulphates(bm, guild, &do_damage, &acidif_lim);
        clearing_damage = do_damage * sp_clearing_damage_rate;
        
        // Clearing can be from clearing or trawling
        clearing_damage += BenthosPrm[guild].trawl_damage[bm->current_box];
        
        // Transitions between age/size groups: loop over layer
        for (n = 0; n < FunctGroupArray[guild].numStages; n++) {
            tg = PickTarget(BenthosPrm[guild].graduation_target, BenthosPrm[guild].n_graduation_targets[n]);
            qstart = BenthosPrm[guild].prop_cover[bm->current_box][n];
            nages = (double)(BenthosPrm[guild].numages[n]);
            
        // Transitions between groups: loop over age class
            for (int i = 0; i < BenthosPrm[guild].numages[n]; i++){
                oldvalue = BenthosPrm[guild].A[n][i][bm->current_box];
                    
        // Value due to growth that skips across "ages"
                ngrow = oldvalue * BenthosPrm[guild].prob_grow_big[n] / (1 + exp(-1.0 * BenthosPrm[guild].spread_big[n] * (i - BenthosPrm[guild].middle_big[n])));
                    
        // Compulsory transition once hit end of one group and then have to transition - "aging" really
                fromyounger = 0;
                if (i == (nages - 1)) {
                    fromyounger = BenthosPrm[guild].prob_grow_big[n] * qstart * oldvalue;	// Bit different if aging out of small into large benthos - note prob_grow_big corrected to seconds at read in
                }
                ngrow += fromyounger;
                    
        // Split this transition between target groups
                for (int target_group = 0; target_group < BenthosPrm[guild].n_graduation_targets[n]; target_group++){
                    // Calculate target group
                    if (target_group == tg){
                    // Apply to target group
                        BenthosPrm[guild].nsgrow[target_group] += ngrow * qstart;
					}
				}
			}
		}
    }
    
    // Loop over all the groupings, collecting the propagation into other internal age classes and other groupings
    for (n = 0; n < FunctGroupArray[guild].numStages; n++) {
        // Set initial values for each pass (possibly using data from previous pass?)
        qstart = BenthosPrm[guild].prop_cover[bm->current_box][n];
        nages = BenthosPrm[guild].numages[n];
        qnew = 0.0;
        fromyounger = 0.0;
        damcontrib = 0;
            
        /* Cover to take into account - mix of regional and local cover */
        bencover = (BenthosPrm[guild].reltotbencover_prop[bm->current_box] * BenthosPrm[guild].prop_cover[n][bm->current_box] * BenthosPrm[guild].reltotbencover + (1.0 - BenthosPrm[guild].reltotbencover_prop[bm->current_box] * BenthosPrm[guild].prop_cover[n][bm->current_box]) * qstart);
            
        /* Competition for space and over growth */
        inhibition = 1.0;
        overgrowth = 0.0;
        space_remaining = 1.0;
        if(bm->flag_competing_epiff){
            Benthos_Space_Competition(bm, boxLayerInfo, guild, n, &inhibition, &overgrowth, &space_remaining, llogfp);
        }

        /* In here as terms so can have extra stuff come in from setBiomass (where damage and cover changes happen),
         * which uses
             
            sum delta_biomass * period_at_that_level / time_since_last_tick
             
         * which is weighted average biomass over the period
         */
            
        // Sum (loop) across all the age classes of small benthos to see what overall change in small benthos is */
        for (int i = 0; i < BenthosPrm[guild].numages[n]; i++) {
            if (!orig_cover && i)  // If cell current empty only do youngest age class
                continue;
            
            // First growth - horizontal growth across remaining bare ground
            oldvalue = BenthosPrm[guild].A[i][n][bm->current_box] * BenthosPrm[guild].cat_scalar[bm->current_box];
            new_growth = oldvalue * (qstart * (1 - qstart) * inhibition - overgrowth);
                
            // Environmental modifier for growth
            switch(BenthosPrm[guild].sed_model[n]){
                case 0: /*----------------------------------------------------------------------------------------------- */
                    enviro_mod = exp(-1.0 * (BenthosPrm[guild].depth_coefft[n] * -1.0 * depth + BenthosPrm[guild].sediment_coefft[n] * sed));
                    break;
                case 1: /*----------------------------------------------------------------------------------------------- */
                    /* Location dependent recruitment (when environment can be simply characterised as correlated with longitude */
                    enviro_mod = 1.0;
                    here_depth = BenthosPrm[guild].crit_recruit_depth[bm->current_box];
                    if (depth < (-1.0 * here_depth)) enviro_mod = BenthosPrm[guild].sediment_coefft[n];
					break;
                case 2: /*----------------------------------------------------------------------------------------------- */
                    /* Sediment index based on sediments */
                    enviro_mod = sediments;
					sed = enviro_mod;
					break;
                default: /*---------------------------------------------------------------------------------------------- */
					fprintf(llogfp,"Benthos in box %d picked an invalid SedimentModel value?\n", bm->current_box);
                    quit("");
                    break;
            }
                
            enviro_mod *= irr_lim; // incorporate irradiance into enviro_mod ***************************************
                
            // Feeding (if included) */
            if(sp_flag_explicit_feed){
                prey_biom = GetAvailFood(bm, boxLayerInfo, guild, cohort, llogfp);
                search_rate = BenthosPrm[guild].area_clearance_rate[n];
                AE = BenthosPrm[guild].assim_efficiency[n];
                GR = BenthosPrm[guild].max_spread_rate[n];  // Horizontal growth rate
                
                if ((func_resp == eat_parslow_holling2) || (func_resp == eat_std_holling2))
                    holling_n = 1;
                if ((func_resp == eat_parslow_holling3) || (func_resp == eat_std_holling3))
                    holling_n = 2;
                
                switch(func_resp){
                    case eat_parslow_holling1:
                    case eat_std_holling1:
                        feeding_mod = ((search_rate * prey_biom) > (GR / AE)) ? (search_rate * prey_biom):(GR/AE);
                        break;
                    case eat_parslow_holling2:
                    case eat_std_holling2:
                    case eat_parslow_holling3:
                    case eat_std_holling3:
                    case eat_holling3size:
                    case eat_std_holling4:
                        feeding_mod = pow(prey_biom, holling_n) * search_rate / (1.0 + (pow(prey_biom, holling_n) * AE) * search_rate / GR);
                        break;
                    case eat_ratio_dependent:
                    case eat_hassel_varley:
                    case eat_crowley_martin:
                        feeding_mod = search_rate * prey_biom / ( FunctGroupArray[guild].speciesParams[RD_b_id] + GR * prey_biom + FunctGroupArray[guild].speciesParams[RD_a_id] );
                        break;
                    default:
                        quit("No such feeding response coded as yet for %s - use any of the settings from %d to %d", FunctGroupArray[guild].groupCode, eat_parslow_holling2, eat_crowley_martin);
                        break;
                }
            } else
                feeding_mod = 1.0;
                
            // Horizontal growth
            horiz_growth = BenthosPrm[guild].max_spread_rate[n] * enviro_mod * feeding_mod;
            if (BenthosPrm[guild].numages[n] > 1) step2 *= 1.0/(1.0 + exp(-1.0 * BenthosPrm[guild].spread_grow[n] * (i - BenthosPrm[guild].middle_grow[n])));
                
            // New Recruits
            /* Seperate recruitment is fine for single species population, but doesn't work
             * for multispecies (as small species that are forever small will turn up too.
             *
             * Assume effectively immediate recruitment, so that number of new recruits coming in is an indication
             * of spawn in the water column - this happens so long as spawning starts before end of this timestep
             * and hasn't ended at any point in this timestep
             */
            
             if (!i){ /* New recruits, the parameters here have been adjusted appropriately during initialisation */
                // BenthosPrm[guild].recruitconstB[n] incorporates the +1 into its value to reduce flop count when appropriate
                // BenthosPrm[guild].recruitscale1[n] incorporates the BenthosPrm[guild].rec[n] into its value to reduce flop count when appropriate
                    
                spawn = BenthosPrm[guild].recruitconstK[n] + enviro_mod * BenthosPrm[guild].recruitscale1[n] * (BenthosPrm[guild].recruitconstB[n] - exp(-1.0 * BenthosPrm[guild].recruitscale2[n] * bencover));
                spawn *= BenthosPrm[guild].cat_scalar[bm->current_box];
            } else
                spawn = 0.0;
            
            // Calculate growth
            /* Growth accounting for horizontal growth and recruitment and available space.
             * Scale the result with any acid sulphate leaching effects - usually only realised for mangroves.
             */
            if (n) {
                qgrow = ((horiz_growth * new_growth) + spawn) * acid_lim + BenthosPrm[guild].nsgrow[n];
            } else {
                qgrow = ((horiz_growth * new_growth) + spawn) * acid_lim;
            }
            
            // Deal with fragmentation recovery (due to catastrophies for example)
            if (qfrag > 1){
                if (i < nages-1) {
                    fragin = drandom(0.0, 1.0);
                    fraglap = BenthosPrm[guild].A[i+1][n][bm->current_box];
                    if (fragin < fraglap * oldvalue) {
                        qfragnew -= qgrow * bm->dt * (i * i) / (nages * nages);
                    }
                 } else if (nages < 2){  // i.e. nages == 1 (nages < 1 wouldn't be executed at all by for loop)
                     if (fragin < qgrow) qfragnew -= qgrow * bm->dt;
                 }
            }
            if (qfrag > 1) qfragnew -= qgrow * bm->dt * (i * i) / (nages * nages);
                
            // Calculate mortality
            // Now mortality - originally saved up and applied altogether, but now done as happens in large part except for natural mortality
                
            if (damcontrib < 1) propage = drandom(0.0, 1.0) * oldvalue;	 // To represent fact age groups not necessarily distributed homogeneously
            if (damcontrib < 1 && orig_cover > 0) propage = (BenthosPrm[guild].A[i][n][bm->current_box] / orig_cover) * oldvalue;	 // To represent fact age groups not necessarily distributed homogeneously
            else propage = 0;
                
            damcontrib += propage;
            if (damcontrib > 1.0) propage -= (damcontrib - 1.0);
            if ((i == nages-1) && (damcontrib != 1)) propage += 1.0 - damcontrib;
            if (nages < 2) {  // i.e. nages == 1 (nages < 1 wouldn't be executed at all by for loop)
                if (BenthosPrm[guild].mortflag[n]) {
                    qdie = FunctGroupArray[guild].cohortSpeciesParams[n][mL_id] * (1 + (1 - exp(-1.0 * clearing_damage)) + bleach_mort) * qstart;
                } else {
                    qdie = (FunctGroupArray[guild].cohortSpeciesParams[n][mL_id] + clearing_damage + bleach_mort) * qstart;
                }
            } else {
                step1 = FunctGroupArray[guild].cohortSpeciesParams[n][mL_id] / (1 + exp(BenthosPrm[guild].spread_die[n] * (i - BenthosPrm[guild].middle_die[n]))) + propage * clearing_damage + clearing_damage * propage;
                step2 = (step1 * oldvalue + bleach_mort) * qstart;
                qdie = step2;
            }
            mS = Acidif_Mort(bm, guild);
            mS *= qstart;
            FunctGroupArray[guild].mortality[n] += (qdie + mS);
            
            if (clearing_damage > 0) {
                if (nages < 2)
                    qfragnew += clearing_damage;
                else
                    qfragnew += propage * clearing_damage * (i * i) / (nages * nages);
            }
                
            // Do aging component of group growth
            // Aging from age group i-1 to i
            if (i > 0)
                nage = fromyounger;
            else
                nage = 0;
            // Pick up those who have skipped other age classes to get here
            nage += BenthosPrm[guild].nsgrow[n];
                
            // Calculate those aging away (from younger) again here so can take it off nage
            // (as not going within age group but skipping away) - actually apllied to target_group when apply nsgrow in this case
            fromyounger = BenthosPrm[guild].prob_grow_big[n] * qstart * oldvalue;	// Bit different if aging out of small into large benthos - note prob_grow_big corrected to seconds at read in
            
            // Final change in coverage
            BenthosPrm[guild].qchange[i] = (qgrow - qdie - qbleach - fromyounger + nage) * bm->dt;
            if ((BenthosPrm[guild].qchange[i] < 0) && (-1.0 * BenthosPrm[guild].qchange[i] > oldvalue)) BenthosPrm[guild].qchange[i] = -1.0 * oldvalue;
            qnew += BenthosPrm[guild].qchange[i];
            FunctGroupArray[guild].growth[n] += qgrow;  // Rapid productivity index
            totgrowth += qgrow;
                
            if (!bm->flag_competing_epiff) {
                BenthosPrm[guild].A[i][n][bm->current_box] += BenthosPrm[guild].qchange[i];
                totHab += BenthosPrm[guild].A[i][n][bm->current_box];
            }
        }
            
        // If include competition then can't grow further than remaining space
        if (bm->flag_competing_epiff){
            if(qnew > space_remaining){
                for (int i = 0; i < BenthosPrm[guild].numages[n]; i++) {
                    BenthosPrm[guild].A[i][n][bm->current_box] += (BenthosPrm[guild].qchange[i] * space_remaining / qnew);
                    totHab += BenthosPrm[guild].A[i][n][bm->current_box];
                }
                qnew = space_remaining;
            } else {
                for (int i = 0; i < BenthosPrm[guild].numages[n]; i++) {
                    BenthosPrm[guild].A[i][n][bm->current_box] += BenthosPrm[guild].qchange[i];
                    totHab += BenthosPrm[guild].A[i][n][bm->current_box];
                }
            }
            
            if (totHab == 0.0)
                totHab = 0.00000001;
            
            // Tidy up - if totHab > 1.0 then renormalise just to make sure proportion of small benthos in each age class still sums to one */
            if ((totHab - 1.0) > buffer_rounding) {
                for (int i = 0; i < BenthosPrm[guild].numages[n]; i++) {
                    BenthosPrm[guild].A[i][n][bm->current_box] /= totHab;
                }
            }
            
            // Check proportions are between 0 and 1 and that their sum is <= 1  */
            BenthosPrm[guild].prop_cover[n][bm->current_box] += qnew;
            if (BenthosPrm[guild].prop_cover[n][bm->current_box] < 0) BenthosPrm[guild].prop_cover[n][bm->current_box] = 0;
            if (BenthosPrm[guild].prop_cover[n][bm->current_box] > 1) BenthosPrm[guild].prop_cover[n][bm->current_box] = 1;
            
            // Cell_biomass is aggregated over the n layers
            
            BenthosPrm[guild].biomass[n] = BenthosPrm[guild].prop_cover[n][bm->current_box] * BenthosPrm[guild].mass_per_area[n] * bm->boxes[bm->current_box].area;
            new_cell_biomass += BenthosPrm[guild].prop_cover[n][bm->current_box] * BenthosPrm[guild].mass_per_area[n] * bm->boxes[bm->current_box].area; // Realised biomass in the cell across all age groups
            new_cell_height += BenthosPrm[guild].prop_cover[n][bm->current_box] * BenthosPrm[guild].height_per_area[n] * bm->boxes[bm->current_box].area;	// Index of diversity, as diversity is correlated with height
            
            // Update total coverage of the shelf
            this_cover += BenthosPrm[guild].prop_cover[n][bm->current_box];
        }
        /* End of loop over groupings ================================================================================= */
        
        //Set the cell's aggregated state variables
        BenthosPrm[guild].damage_total[bm->current_box] += clearing_damage + bleach_mort;	// index of total damage felt in the cell (so have impact map for output)
        
        BenthosPrm[guild].frag[bm->current_box] += qfragnew;
        if (BenthosPrm[guild].frag[bm->current_box] < 1) BenthosPrm[guild].frag[bm->current_box] = 1;
        
        bm->boxes[bm->current_box].epi[FunctGroupArray[guild].totNTracers[n]] = new_cell_biomass;
        BenthosPrm[guild].cell_height[bm->current_box] = new_cell_height;
        
        totbio += new_cell_biomass;
        
        // Reset catastrophe growth scalar
        BenthosPrm[guild].cat_scalar[bm->current_box] = 1.0;
	}
    
    bm->boxes[bm->current_box].epi[FunctGroupArray[guild].CoverTracer] = this_cover;
    
	return;
}


/*
 * \brief Determines substrate properties vs benthos requirements
 *
 */
double GetSubstrate(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, int cohort) {
	double sp_likeREEF, sp_likeFLAT, sp_likeSOFT;
    //double sand, mud, rock, gravel, carbonate;
    double substrate = 0.0;
    int stage = FunctGroupArray[guild].cohort_stage[cohort];
    
	/* Construct sediment index out of scaled preferences for sand, mud, rock, gravel and carbonate */
    sp_likeREEF = bm->HABITATlike[guild][stage][bm->REEFcover_id];
	sp_likeFLAT = bm->HABITATlike[guild][stage][bm->FLATcover_id];
	sp_likeSOFT = bm->HABITATlike[guild][stage][bm->SOFTcover_id];

    /* InVitro method
    sand = boxLayerInfo->localSEDTracers[Sand_i];
	mud = boxLayerInfo->localSEDTracers[Mud_i];
	rock = boxLayerInfo->localSEDTracers[Rock_i];;
	gravel = boxLayerInfo->localSEDTracers[Gravel_i];;
	carbonate = boxLayerInfo->localSEDTracers[Carbonate_i];;
    
	substrate = (pref_soft * (sand + mud) + pref_hard * (gravel + rock) + pref_carb * carbonate)/(200.0 * pref_soft + 200.0 * pref_hard + 100 * pref_carb);
	// Note as values come in as percentages need to divide by 100.0 (multiplied by scalar for that field) in each case so final value belongs [0,1]

    */
    
	substrate = (sp_likeREEF * area_reef * BED_scale[reef_id]) + (sp_likeFLAT * area_flat * BED_scale[flat_id]) + (sp_likeSOFT * area_soft * BED_scale[soft_id]);

	return substrate;
}

/*
 * \brief Routine dealing with simple (NWS vintage) acid sulphate soil model.
 * Assumes immediate flattening which lasts x years before recovery,
 * to reflect the delay in acid sulphate soils being covered by
 * other sediments
 */
void check_acid_sulphates(MSEBoxModel *bm, int guild, double *do_damage, double *acid_lim) {
    int i;
    double port_radius, dist_port, this_local_pop;
    *do_damage = 0.0;
    *acid_lim = 1.0;

    for (i = 0; i < bm->K_num_ports; i++){
        port_radius = bm->Port_info[i][portradius_id];
        dist_port = bm->Port_distance[i][bm->current_box];
        this_local_pop = 0;
        if (dist_port < port_radius) {
            this_local_pop += bm->Port_info[i][popactive_id];
        }
        if (this_local_pop > Acid_sulphates->local_pop) {
            *do_damage = 1.0;
            Acid_sulphates->local_pop = this_local_pop; // local human population
            Acid_sulphates->enabled = 1;			// acid sulphate leaching present
            Acid_sulphates->expiry_time = bm->dayt + 365.0 * Acid_sulphates->time_to_expire; // year acid soils will peter out
        }
        
        // Check for expiration of old acid soil effects
        if (bm->dayt > Acid_sulphates->expiry_time)
            Acid_sulphates->enabled = 0;
            
        if (Acid_sulphates->enabled > 0)
            *acid_lim = FunctGroupArray[guild].speciesParams[acidsoil_growth_lim_id];
    }
}
                                                                                                                   
/*
 *\brief Routine dealing with simple ocean acidification (primarily for corals)
 */
void check_acidification(MSEBoxModel *bm, int guild, double *acid_lim) {
    double this_acid_lim = 1.0;
    
    // Calculate limitation - at present a base rate of growth limitation that kicks in once pH drops below a threshold level
    if(current_PH < FunctGroupArray[guild].speciesParams[pH_threshold_id])
        this_acid_lim = FunctGroupArray[guild].speciesParams[acidif_growth_lim_id];
        
    // Put in limiting expression based on ocean pH once its past a threshold
    *acid_lim *= this_acid_lim;
        
    return;
}
                                                                                                                   
/*
 *\brief Routine dealing with bleaching (primarily for corals)
 */
void check_bleaching(MSEBoxModel *bm, int guild, double *bleach_mort) {
    double this_bleaching = 0.0;
    double base_bleach_mort = FunctGroupArray[guild].speciesParams[mBleach_id];
    double bleach_coefft = FunctGroupArray[guild].speciesParams[bleaching_rate_id];
    double max_bleaching_threshold = FunctGroupArray[guild].speciesParams[bleach_temp_id];
    double min_bleaching_threshold = FunctGroupArray[guild].speciesParams[min_bleach_temp_id];
    
    // Calculate mortality
    if (H2Otemp > max_bleaching_threshold) {
        this_bleaching = base_bleach_mort + bleach_coefft * (H2Otemp - max_bleaching_threshold);
    } else if (H2Otemp < min_bleaching_threshold) {
        this_bleaching = base_bleach_mort + bleach_coefft * (min_bleaching_threshold - H2Otemp);
    }
        
    // Put in limiting expression based on ocean pH once its past a threshold
    *bleach_mort = this_bleaching;
        
    return;
        
}

/*
 *\brief Pick target to graduate into
 */
int PickTarget(int *ix, int nix) {
    if (nix <= 0) return -1;
    else  if (nix == 1) return *ix;
        
    int k = (int)(drandom(0,nix));
    if (k == nix) k--; // unlikely, but just in case ...
    return ix[k];
}

/**
 *	\brief Benthos space competition
 *
 */
void Benthos_Space_Competition(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, int cohort, double *inhibition, double *overgrowth, double *space_remaining, FILE *llogfp) {
    double compete_space = 0.0;
    double facilitate_space = 0.0;
    int sp;
    int stage = FunctGroupArray[guild].cohort_stage[cohort];
    double sp_competitor_crowding_K = FunctGroupArray[guild].speciesParams[competitor_crowding_K_id];
    double sp_faciltator_crowding_K = FunctGroupArray[guild].speciesParams[faciltator_crowding_K_id];
    
     /* Find competitors */
    for(sp = 0; sp < bm->K_num_tot_sp; sp++){
        if (FunctGroupArray[sp].isCover == TRUE) {
            // Find competitors
            if(bm->HABITATlike[guild][stage][FunctGroupArray[sp].coverID] <= 0.0) {
                compete_space += (boxLayerInfo->localEPITracers[FunctGroupArray[sp].CoverTracer] * fabs(bm->HABITATlike[guild][stage][FunctGroupArray[sp].coverID]));
            } else {
            // Find species that facilitate or where overgrowth can occir
                facilitate_space += (boxLayerInfo->localEPITracers[FunctGroupArray[sp].CoverTracer] * bm->HABITATlike[guild][stage][FunctGroupArray[sp].coverID]);
            }
        }
    }
    
    /* Sanity check */
    if(compete_space > 1.0)
        compete_space = 1.0;
    if(facilitate_space > 1.0)
        facilitate_space = 1.0;
    
    // Answers to return - inclusing space remaining for growth
    *inhibition = 1.0 - compete_space;
    *overgrowth = facilitate_space;
    *space_remaining = 1.0 - sp_competitor_crowding_K * compete_space - sp_faciltator_crowding_K * facilitate_space;
                                                                                                                       
    return;
                                                                                                                       
}

/**
 * \brief Get prey food available for benthos - don't really deplete it, more an index of quality of growing conditions
 *
 */
double GetAvailFood(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, int cohort, FILE *llogfp) {
    double ans = 0.0;
    int k = 0;
    int sp, n;

    for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
        if (!(int) (FunctGroupArray[sp].speciesParams[flag_id]))
            continue;

        for (n = 0; n < FunctGroupArray[sp].numCohorts * FunctGroupArray[sp].numGeneTypes; n++) {
            if (FunctGroupArray[sp].habitatType == WC) {
                for (k = 0; k < bm->boxes[bm->current_box].nz; k++) {
                    ans += bm->boxes[bm->current_box].tr[k][FunctGroupArray[sp].totNTracers[n]] * spPreyAvail[guild][cohort][sp][WC];
                }
            }
            if (FunctGroupArray[sp].habitatType == SED) {
                for (k = 0; k < bm->boxes[bm->current_box].sm.nz; k++) {
                    ans += bm->boxes[bm->current_box].sm.tr[k][FunctGroupArray[sp].totNTracers[n]] * spPreyAvail[guild][cohort][sp][SED];
                }
            }
            if (FunctGroupArray[sp].habitatType == EPIFAUNA) {
                ans += bm->boxes[bm->current_box].epi[FunctGroupArray[sp].totNTracers[n]] * spPreyAvail[guild][cohort][sp][EPIFAUNA];
            }

        }
    }
    
    return ans;
}
