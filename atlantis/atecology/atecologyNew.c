
/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include "attime.h"
#include "atlog.h"
#include "atecology.h"
#include "atecologyModule.h"

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

#include "atbiolUtil.h"


/*************************************************************************//*
 *  This module describes the local rate of change of Tracers due to 
 *  biogeochemical processes in the water column. 
 *  This routine is the ecological model for water column cell only.
 *
 *  Inputs:
 *  *Pool: pointer to a vector of initial variable values,
 *
 *  Outputs:
 *      *TracerFlux: pointer to a vector of derivative values of variables,
 *      *Yf: pointer to a vector of flux values
 *
 *  All model parameters are global variables of this subroutine.
 *
 *****************************************************************************/
void NewWaterColumnBox
(
MSEBoxModel *bm, 
EcologyModule *em,
int maxdeep, 
int totaldeep, 
int nz, 
double dtsz, 
FILE *llogfp)
{
    //int cohort;
/** Define local variables and data **/

  /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, DF = 0, ZG = 0, ZL = 0, ZM = 0, ZS = 0, PB = 0, DC = 0, DL = 0, 
      DR = 0, DON = 0, NH = 0, NO = 0, O2 = 0, IRR = 0, Si = 0, DSi = 0, jCEP = 0, aCEP = 0, CEP = 0,
      jPWN = 0, aPWN = 0, PWN = 0, Fe;

  /* Define nutrient and primary producer names */
  double   DIN = 0, PLgrowth = 0, PSgrowth = 0, PLlysis = 0, PSlysis = 0, PLuptakeNH = 0,
      PLuptakeNO = 0, PSuptakeNH = 0, PSuptakeNO = 0, MBlysis = 0, MBgrowth = 0, PLuptakeSi = 0,
      OPT_IRR_PL = 0, OPT_IRR_PS = 0, chl_PL = 0, chl_PS = 0, chl_MB = 0, OPT_IRR_MB = 0,
      MBuptakeNH = 0, MBuptakeNO = 0, MBuptakeSi = 0, PSuptakeSi = 0, mum_MB_wc = 0,
      OPT_IRR_DF = 0, PLuptakeFe = 0, PSuptakeFe = 0, MBuptakeFe = 0, DFuptakeFe = 0, IRR_DF = 0, DFgrowth = 0,
      DFuptakeNH = 0, DFuptakeNO = 0, DFuptakeSi = 0, DFlysis = 0, DFmaxPhagotrophy = 0, hN_DF = 0, DF_CLEAR = 0,
      DFmaxGraze = 0, DFphagotroph = 0, DFscale = 0, DFgrazeTot = 0, chl_DF = 0;  

  /* Define zooplankton names */
  double   ZSgrowth = 0, ZSgrazeLive = 0, ZSgrazeTot = 0, ZMgrazeTot = 0, ZS_CLEAR = 0, ZM_CLEAR = 0, ZMgrazeLive = 0, 
      ZMgrowth = 0, ZMmortality = 0, ZSmortality = 0, ZMreleaseNH = 0, ZMprodnDL = 0, ZMprodnDR = 0,
      ZSreleaseNH = 0, ZSprodnDL = 0, ZL_CLEAR = 0, ZLgrazeTot = 0, ZGgrazeTot = 0, ZSprodnDR = 0,
      ZLgrazeLive = 0, ZLgrowth = 0, ZLmortality = 0, ZLreleaseNH = 0, ZLprodnDL = 0, ZLtoDL = 0, ZLprodnDR = 0,
      ZLdead = 0, ZGdead = 0, ZG_CLEAR = 0, ZGgrazeLive = 0, ZGgrazeFISH = 0,
      ZGgrowth = 0, ZGmortality = 0, ZGreleaseNH = 0, ZGprodnDL = 0, ZGtoDL = 0, ZGprodnDR = 0;

  /* Define cephalopod names */
  double   jCEPgrazeTot = 0, aCEPgrazeTot = 0, CEPgrazeTot = 0, CEP_CLEAR = 0, jCEPprodnDL = 0,
      jCEPgrazeLive = 0, jCEPgrowth = 0, jCEPmortality = 0, aCEPgrazeLive = 0, aCEPgrowth = 0, aCEPmortality = 0, 
      jCEPgrazeFISH = 0, aCEPdead = 0, aCEPgrazeFISH = 0, jCEPdead = 0, jCEPtoDC = 0, aCEPtoDC = 0,
      jCEPgraze_eaten = 0, aCEPgraze_eaten = 0, jCEPreleaseNH = 0, jCEPprodnDR = 0,aCEPreleaseNH = 0,
      aCEPprodnDL = 0, aCEPprodnDR = 0, CEP_mat_pcnt = 0;

  /* Define prawn names */
  double   jPWNtoDC = 0, jPWNdead = 0, aPWNtoDC = 0, aPWNdead = 0, jPWNgrazeLive = 0, aPWNgrazeLive = 0, 
      aPWNgrazeFISH = 0, jPWNgrowth = 0, jPWNmortality = 0, aPWNgrowth = 0, aPWNmortality = 0, jPWNgraze_eaten = 0,
      jPWNgrazeFISH = 0, aPWNgraze_eaten = 0, jPWNgrazeTot = 0, aPWNgrazeTot = 0, PWNgrazeTot = 0, PWN_CLEAR = 0,
      jPWNreleaseNH = 0, jPWNprodnDL = 0, jPWNprodnDR = 0, aPWNreleaseNH = 0, aPWNprodnDL = 0, aPWNprodnDR = 0, 
      PWN_mat_pcnt = 0;
  
  /* Define fish activity names */
  double   avail_fishfood = 0, Vmortality = 0, ProdDCchrt = 0;
      
  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DRsolDON = 0, DONremin = 0,
      DCbreak = 0, DCprodnDR = 0, DCprodnDL = 0, DLscale = 0, DRscale = 0, DCscale = 0;

  /* Define pelagic bacteria names */
  double   hO_PB = 0, PBgrowth = 0, PBmortality = 0, PBuptakeDL = 0, PBuptakeDR = 0, PBprodnDON = 0,
      PBreleaseNH = 0, PBprodnDR = 0, PBnitrif = 0, PB_DL = 0, PB_DR = 0, potential_PB = 0;

  /* Define ecolofical indicators */
  double   PDratio = 0, FVFPratio = 0, DivHere = 0, PDdenom = 0, PDnum = 0, FVFPnum = 0, FVFPdenom = 0;

  /* Define pool = 0, flux and flag names */
 // double   *DiagPool = 0, *DiagFlux = 0, *FstatPool = 0, *FishFlux = 0;
  double   wcFlux = 0, wcFlux1 = 0, wcFlux2 = 0, wcFlux3 = 0, wcFishing = 0;

  /* Define spawning timing signals */
  int       spawnchrt = 0, sp_feed_while_spawn = 0, sp_spawn_now = 0, seperate_sp = 0, spawnguild = 0;

  int      guild = 0, guildcat = 0, cohort = 0, kij = 0, k = 0, predcase_sp = 0, active_sp = 0, flag_sp = 0,
      flagjuv_sp = 0, nf = 0, sp = 0, present_here = 0, spdem = 0, spplank = 0, spfish = 0, fished_chrt = 0,
      flagimposecatch = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int      inv_feed_while_spawn = 1;
  int      inv_spawn_now = 0;
  int      ncohorts = bm->K_num_cohorts;
  int      nvertsp = bm->K_num_vert_sp;
    int fgIndex;//, i;

  double   mL_sp = 0, dummy = 0;
  //int totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;

  double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools
  
  DCprodnDL = 0;
  DCbreak = 0;
  DCprodnDR = 0;
 
        
    if(verbose > 1)
        fprintf(llogfp,"Water column processes running now (it_count = %d)\n", it_count);

    /* Initialise diagnostic tracer */
    if(it_count == 1){
        
       em->localTracer[DiagNGain_i] = 0;
       em->localTracer[DiagNLoss_i] = 0;
       em->localTracer[DiagNFlux_i] = 0;
    }

    if(bm->which_check < not_tracking_flux){
        bm->DebugFluxInfo[bm->which_check][gain_id] = 0;
        bm->DebugFluxInfo[bm->which_check][loss_id] = 0;
    }

    /* Set amount grown, dead or eaten to zero */
    for(guild=0; guild<nvertsp; guild++){
        for(kij=0; kij<ncohorts; kij++){
            VERTdead[guild][kij] = 0.0;
            VERTgrazeLive[guild][kij] = 0;
            for(k=0; k<2; k++){
                VERTgrow[guild][kij][k] = 0;
            }

        /* Initalise consumption, catch, detritus and nutrient flow arrays */
            for(k=0; k<bm->K_num_fisheries; k++){       
                bm->FCcaughttemp[guild][k][kij] = 0.0;
            }
            bm->VERT_PREYeaten[guild][kij] = 0.0;
        }
    }

    for(guild=0; guild<nprey_id; guild++){
        PREYinfo[guild] = 0;
        bm->INVERT_PREYeaten[guild] = 0.0;
        if(it_count == 1)
            bm->INVERT_PREYeatenGlobal[wc_id][guild] = 0.0;
    }

    if(it_count == 1){
        RecycledNHglobal = 0;
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProdGlobal[wc_id][kij][guild] = 0.0;
                bm->NutsLostGlobal[wc_id][kij][guild] = 0.0;
                bm->DetritusProdGlobal[wc_id][kij][guild] = 0.0;
                bm->DetritusLostGlobal[wc_id][kij][guild] = 0.0;
            }
        }
    }

    for(guild=0; guild<K_num_global_nonliving; guild++){
        for(kij=0; kij<epi_id; kij++){
            bm->NutsProd[kij][guild] = 0.0;
            bm->NutsLost[kij][guild] = 0.0;
            bm->DetritusProd[kij][guild] = 0.0;
            bm->DetritusLost[kij][guild] = 0.0;
        }
    }

/*******************************************************************************
Get initial values for fish vectors
*/
    setInitalVertVectorsNew(bm);
    
    if(bm->debug && ((bm->debug > debug_biom) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->which_check < bm->K_num_vert_sp) && (bm->dayt > bm->checkstart))){
        fprintf(llogfp,"day: %e, box: %d, wclayer %d, ", bm->dayt, bm->current_box, bm->current_layer);
        for(guild=0; guild<bm->K_num_cohorts; guild++){
            fprintf(llogfp, "vinfoSN%d %e vinfoRN%d %e vinfoDEN-%d %e\n", 
                guild, VERTinfo[bm->which_check][guild][SN_id], guild, VERTinfo[bm->which_check][guild][RN_id], guild, VERTinfo[bm->which_check][guild][DEN_id]);
        }
    }
/**
Transfer tracer values from array argument to local variables
(see Table above):
**/
    PL  =em->localTracer[Diatom_N_i];
    PS  =em->localTracer[PicoPhytopl_N_i];
    DF  =em->localTracer[DinoFlag_N_i];
    MB  =em->localTracer[MicroPB_N_i];
    ZG  =em->localTracer[Gelat_Zoo_N_i];
    ZL  =em->localTracer[Carniv_Zoo_N_i];
    ZM  =em->localTracer[Zoo_N_i];
    ZS  =em->localTracer[MicroZoo_N_i];
    PB  =em->localTracer[Pelag_Bact_N_i];
    DC  =em->localTracer[Carrion_N_i];
    DL  =em->localTracer[Lab_Det_N_i];
    DR  =em->localTracer[Ref_Det_N_i];
    DON =em->localTracer[DON_i];
    NH  =em->localTracer[NH3_i];
    NO  =em->localTracer[NO3_i];
    O2  =em->localTracer[Oxygen_i];
    IRR =em->localTracer[Light_i];
    Si  =em->localTracer[Si_i];
    DSi =em->localTracer[Det_Si_i]; 
    Fe  =em->localTracer[MicroNut_i];

    jCEP  =em->localTracer[Cephalopod_N1_i];
    aCEP  =em->localTracer[Cephalopod_N2_i];

    CEP = jCEP + aCEP;
    
    jPWN  =em->localTracer[Prawn_N1_i];
    aPWN  =em->localTracer[Prawn_N2_i];

    PWN = jPWN + aPWN;

    OPT_IRR_PL =em->localTracer[Light_Adaptn_PL_i];
    OPT_IRR_PS =em->localTracer[Light_Adaptn_PS_i];
    OPT_IRR_DF =em->localTracer[Light_Adaptn_DF_i];
    OPT_IRR_MB =em->localTracer[Light_Adaptn_MB_i];

/**
Construct PREYinfo vector (for use in Eat()
**/
    PREYinfo[PLinv_id] = PL;
    PREYinfo[PSinv_id] = PS;
    PREYinfo[MBinv_id] = MB;
    PREYinfo[DFinv_id] = DF;
    PREYinfo[ZGinv_id] = ZG;
    PREYinfo[ZLinv_id] = ZL;
    PREYinfo[ZMinv_id] = ZM;
    PREYinfo[ZSinv_id] = ZS;
    PREYinfo[PBinv_id] = PB;
    PREYinfo[CEPinv_id] = CEP;
    PREYinfo[PWNinv_id] = PWN;
    PREYinfo[DCinv_id] = DC;

    for(guild=0; guild<availfish_id; guild++){
        if(!(_finite(PREYinfo[guild]))){
            fprintf(llogfp,"%e box%d-%d %s is %e in PREYinfo\n", 
                bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[spPREYid[guild]], PREYinfo[guild]);
        }
    }

/***
Determine detritus availability scaling
***/
    DLscale = min(1,k_refDL/(DL+small));
    DRscale = min(1,k_refDR/(DR+small));
    DCscale = 1.0;

    PREYinfo[DRinv_id] = DR * DRscale;
    PREYinfo[DLinv_id] = DL * DLscale;

/********************** FISHERIES PROCESSES ********************************/
/***
Fishing and induced incidental mortality on fish, invertebrates and benthic primary producers.
This is done first so that animals can steal from the catch (if appropriate). 
***/

    if(bm->flag_fisheries_on && (it_count == 1)){
/**
Pelagic invertebrate fisheries and bycatch (other invertebrates are dealt with in
EpibenthicBox().
**/
        /* Cephalopods */
        guild = CEPguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        guildcat = bm->SPtoCATid[guild];
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        if(flagjuv_sp && ((jCEP > bm->min_pool) || flagimposecatch)){
            /* Juvenile cephalopods */
            Fishing_And_Bycatch(bm, llogfp, guild, 0, jCEP, 0.0, 1.0, bm->FishingResults,
                &dummy, &jCEPtoDC, maxdeep, totaldeep, nz);

            jCEPdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                    
                jCEPdead += bm->FishingResults[nf][Catch_result_id];
                jCEPdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += jCEPtoDC;
        } else {
            jCEPdead = 0.0;
        }
        
        if(flag_sp && ((CEP > bm->min_pool) || flagimposecatch)){
            /* Adult cephalopods */
            Fishing_And_Bycatch(bm, llogfp, guild, 1, aCEP, 0.0, 1.0, bm->FishingResults,
                &dummy, &aCEPtoDC, maxdeep, totaldeep, nz);

            aCEPdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                aCEPdead += bm->FishingResults[nf][Catch_result_id];
                aCEPdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += aCEPtoDC;
        } else {
            aCEPdead = 0.0;
        }
        
        /* Prawns - put in WaterColumnBox() not EpibenthicBox() to allow for
        oceanic fishing of royal red prawns and other deep water shrimp */
        guild = PWNguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        guildcat = bm->SPtoCATid[guild];
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        if(flagjuv_sp && ((jPWN > bm->min_pool) || flagimposecatch)){
            /* Juvenile prawns */
            Fishing_And_Bycatch(bm, llogfp, guild, 0, jPWN, 0.0, 1.0, bm->FishingResults,
                &dummy, &jPWNtoDC, maxdeep, totaldeep, nz);

            jPWNdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                jPWNdead += bm->FishingResults[nf][Catch_result_id];
                jPWNdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += jPWNtoDC;
        } else {
            jPWNdead = 0.0;
        }   
        
        if(flag_sp && ((PWN > bm->min_pool) || flagimposecatch)){
            /* Adult prawns */
            Fishing_And_Bycatch(bm, llogfp, guild, 1, aPWN, 0.0, 1.0, bm->FishingResults,
                &dummy, &aPWNtoDC, maxdeep, totaldeep, nz);

            aPWNdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                aPWNdead += bm->FishingResults[nf][Catch_result_id];
                aPWNdead += bm->FishingResults[nf][Discards_result_id];             
            }

            bm->DetritusProd[wc_id][DCdet_id] += aPWNtoDC;
        }
        else {
            aPWNdead = 0.0;
        }
        
        /* Gelatinous zooplankton */
        guild = ZGguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        if(flag_sp && ((ZG > bm->min_pool) || flagimposecatch)){
            Fishing_And_Bycatch(bm, llogfp, guild, 0, ZG, 0.0, 1.0, bm->FishingResults,
                &dummy, &ZGtoDL, maxdeep, totaldeep, nz);
            
            ZGdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                ZGdead += bm->FishingResults[nf][Catch_result_id];
                ZGdead += bm->FishingResults[nf][Discards_result_id];               
            }


            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZGtoDL;

        }
        else {
            ZGdead = 0.0;
        }

        /* Large zooplankton */
        guild = ZLguild_id;
        flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
        guildcat = bm->SPtoCATid[guild];
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        if(flag_sp && ((ZL > bm->min_pool) || flagimposecatch)){
            Fishing_And_Bycatch(bm, llogfp, guild, 0, ZL, 0.0, 1.0, bm->FishingResults,
                &dummy, &ZLtoDL, maxdeep, totaldeep, nz);
            
            ZLdead = 0.0;
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                if(nf != recfish_id){
                    guildcat = bm->SPtoCATid[guild];
                    bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                } else {
                    bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                }
            
                bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                
                ZLdead += bm->FishingResults[nf][Catch_result_id];
                ZLdead += bm->FishingResults[nf][Discards_result_id];               
            }

            
            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZLtoDL;
        }
        else {
            ZLdead = 0.0;
        }

/**
Vertebrate fisheries and bycatch
**/
        /* Fisheries on vertebrates */

        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            flag_sp = (int)(bm->SP_prms[guild][flag_id]);
            flagimposecatch = (int)(bm->SP_prms[guild][flagimpose_id]);
            if(flag_sp){
                for(cohort=ncohorts-1; cohort>=0; cohort--){
                    if(flagimposecatch || ((VERTinfo[guild][cohort][SN_id] > bm->min_pool) && (VERTinfo[guild][cohort][DEN_id] > bm->min_dens))) {

                        Fishing_And_Bycatch(bm, llogfp, guild, cohort, VERTinfo[guild][cohort][SN_id], 
                            VERTinfo[guild][cohort][RN_id], VERTinfo[guild][cohort][DEN_id],  
                            bm->FishingResults, &Vmortality, &ProdDCchrt, maxdeep, totaldeep, nz);

                        for(nf=0; nf<bm->K_num_fisheries; nf++){
                            if(nf != recfish_id){
                                guildcat = bm->SPtoCATid[guild];

                                bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;

                                bm->FCcaughttemp[guild][nf][cohort] += bm->FishingResults[nf][CatchAtAge_result_id];
                                bm->SizeCatch[guild][cohort][nf][bm->current_box] += bm->FishingResults[nf][CatchAtAge_result_id];
                                bm->SizeDiscard[guild][cohort][nf][bm->current_box] += bm->FishingResults[nf][DiscardsAtAge_result_id];
                            } else {
                                bm->RecCatch[bm->current_box][guild] += bm->FishingResults[nf][Catch_result_id] * bm->cell_vol;
                            }
                        
                            bm->Discards[bm->current_box][guild][nf] += bm->FishingResults[nf][Discards_result_id] * bm->cell_vol;
                            bm->FCdiscard[guild][cohort] += bm->FishingResults[nf][DiscardsAtAge_result_id];

                            VERTdead[guild][cohort] = Vmortality;
                            bm->DetritusProd[wc_id][DCdet_id] += ProdDCchrt;
                        
                        }
                    } else {
                        VERTdead[guild][cohort] = 0.0;
                    }
                }
            } else {
                for(cohort=0; cohort<ncohorts; cohort++)
                    VERTdead[guild][cohort] = 0.0;
            }
        }

    } else {

        /* Reset if no fishing on or at finer time scale */
        jCEPdead = 0.0;
        aCEPdead = 0.0;
        jPWNdead = 0.0;
        aPWNdead = 0.0;
        ZGdead = 0.0;
        ZLdead = 0.0;
        
        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            for(cohort=0; cohort<ncohorts; cohort++){
                VERTdead[guild][cohort] = 0.0;
            }
        }
    }

    

/********************** ECOLOGICAL INDICATORS *******************************/

    if(it_count == 1){
        PDratio = 0;
        FVFPratio = 0;
        DivHere = 0;
        PDdenom = 0;
        PDnum = 0;
        FVFPnum = 0;
        FVFPdenom = 0;
        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            present_here = 0;
            flag_sp = (int)(bm->SP_prms[guild][flag_id]);
            spdem = (int)(bm->SP_prms[guild][flagdem_id]);
            spplank = (int)(bm->SP_prms[guild][flagplankfish_id]);
            spfish = (int)(bm->SP_prms[guild][isfish_id]);
            for(cohort=0; cohort<ncohorts; cohort++){
                if( flag_sp && (VERTinfo[guild][cohort][SN_id] > bm->min_pool) && (VERTinfo[guild][cohort][DEN_id] > bm->min_dens) ) {
                    /* Pelagic / Demersal Biomass ratio */
                    if(spdem){
                        /* Demersal fish */
                        PDdenom += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);
                    } else {
                        /* Pelagic fish */
                        PDnum += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);

                        /* Piscivore / Planktivore ratio */
                        if(spplank){ 
                            /* Planktivorous fish biomass */
                            FVFPnum += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);
                        } else if(spfish){
                            /* Piscivorous fish biomass */
                            FVFPdenom += (VERTinfo[guild][cohort][SN_id] + VERTinfo[guild][cohort][RN_id]) * (VERTinfo[guild][cohort][DEN_id]);
                        }
                    }

                    present_here = 1;
                }
            }
            DivHere += present_here;
        }
        PDratio = PDnum / (PDdenom + small);
        FVFPratio = FVFPnum / (FVFPdenom + small);
        
        /* Local diversity proxy */
        if(bm->SP_prms[PLguild_id][flag_id] && (PL > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[PSguild_id][flag_id] && (PS > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[DFguild_id][flag_id] && (DF > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZGguild_id][flag_id] && (ZG > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZLguild_id][flag_id] && (ZL > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZMguild_id][flag_id] && (ZM > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[ZSguild_id][flag_id] && (ZS > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[PBguild_id][flag_id] && (PB > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[jCEPguild_id][flag_id] && (jCEP > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[CEPguild_id][flag_id] && (aCEP > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[jPWNguild_id][flag_id] && (jPWN > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[PWNguild_id][flag_id] && (aPWN > bm->min_pool))
            DivHere ++;
    }

/********************** ECOLOGICAL PROCESSES ********************************/
/**
Pelagic Bacteria partitioning
**/
    guild = PBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
        PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);
    } else {
        PB_DL = 0.0;
        PB_DR = 0.0;
    }

/**
Phytoplankton growth:
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN. The
formulation is identical for large and small phytoplankton, and suspended
microphytobenthos, but the parameters vary.
**/

    DIN = NO + NH;

    if(!DIN){
        DIN = bm->min_pool;
        fprintf(llogfp,"Time: %e, box: %d, layer: %d had to reset DIN in watercolumn to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
        warn("Time: %e, box: %d, layer: %d had to reset DIN in watercolumn to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
    }

/**
Nutrient limitation allows for N or Si limitation, also calculate uptake of NO3,
NH4 and Si here. Disn't put day flag in phytoplankton as light limitation will stop growth.

Note that only lysis assumed in the water column, mortality (rather than lysis) occurs in
the sediment
**/
    /** Large phytoplankton **/
    guild = PLguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, PL, DIN, NH, NO, Si,
            Fe, KN_PL, KS_PL, KF_PL, IRR, KI_PL, OPT_IRR_PL, mum_PL, 1.0, KLYS_PL, 0, 0, 0, 
            &PLgrowth, &PLuptakeNH, &PLuptakeNO, &PLuptakeSi, &PLuptakeFe, &PLlysis, &dummy, &dummy, &dummy);
        bm->NutsLost[wc_id][NH_id] += PLuptakeNH;
        bm->NutsLost[wc_id][NO_id] += PLuptakeNO;
        bm->NutsLost[wc_id][Si_id] += PLuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += PLuptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += PLlysis;

        chl_PL = PL;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -PLuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = PLlysis;

    } else {
        PLgrowth = 0.0;
        PLuptakeNH = 0.0;
        PLuptakeNO = 0.0;
        PLuptakeSi = 0.0;
        PLuptakeFe = 0.0;
        PLlysis = 0.0;
        chl_PL = 0.0;
    }

    /** Small phytoplankton **/
    guild = PSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, PS, DIN, NH, NO, Si,
            Fe, KN_PS, KS_PS, KF_PS, IRR, KI_PS, OPT_IRR_PS, mum_PS, 1.0, KLYS_PS, 0, 0, 0, 
            &PSgrowth, &PSuptakeNH, &PSuptakeNO, &PSuptakeSi, &PSuptakeFe, &PSlysis, &dummy, &dummy, &dummy);
        bm->NutsLost[wc_id][NH_id] += PSuptakeNH;
        bm->NutsLost[wc_id][NO_id] += PSuptakeNO;
        bm->NutsLost[wc_id][Si_id] += PSuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += PSuptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += PSlysis;

        chl_PS = PS;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -PSuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = PSlysis;

    } else {
        PSgrowth = 0.0;
        PSuptakeNH = 0.0;
        PSuptakeNO = 0.0;
        PSuptakeFe = 0.0;
        PSlysis = 0.0;
        chl_PS = 0.0;
    }

    /** Microphytobenthos **/
    guild = MBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        mum_MB_wc = mum_MB * MB_wc;
        Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, MB, DIN, NH, NO, Si,
            Fe, KN_MB, KS_MB, KF_MB, IRR, KI_MB, OPT_IRR_MB, mum_MB_wc, 1.0, KLYS_MB, 0, 0, 0, 
            &MBgrowth, &MBuptakeNH, &MBuptakeNO, &MBuptakeSi, &MBuptakeFe, &MBlysis, &dummy, &dummy, &dummy);
        bm->NutsLost[wc_id][NH_id] += MBuptakeNH;
        bm->NutsLost[wc_id][NO_id] += MBuptakeNO;
        bm->NutsLost[wc_id][Si_id] += MBuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += MBuptakeFe;
        bm->DetritusProd[wc_id][DLdet_id] += MBlysis;

        chl_MB = MB;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -MBuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = MBlysis;

    } else {
        MBgrowth = 0.0;
        MBuptakeNH = 0.0;
        MBuptakeNO = 0.0;
        MBuptakeSi = 0.0;
        MBuptakeFe = 0.0;
        MBlysis = 0.0;
        chl_MB = 0.0;
    }

    /** Dinoflagellates **/
    guild = DFguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);

    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp){
        /* Photosynthetic growth - as per the other phototrophs, though there is
        some increase in efficiency at low light levels, represented here by 
        increasing effective light available */

        if( ((IRR / KI_DF) < 0.1) && IRR != 0.0 )
            IRR_DF = KI_DF * (0.01 * IRR + 0.018);
        else
            IRR_DF = IRR;

        Primary_Production(bm, llogfp, guild, bm->flagmicro, one_nut_lim, 0, DF, DIN, NH, NO, Si,
            Fe, KN_DF, KS_DF, KF_DF, IRR_DF, KI_DF, OPT_IRR_DF, mum_DF, E_DF, KLYS_DF, 0, 0, 0, 
            &DFgrowth, &DFuptakeNH, &DFuptakeNO, &DFuptakeSi, &DFuptakeFe, &DFlysis, &dummy,
            &DFmaxPhagotrophy, &hN_DF);

        /* Mixotrophic growth - modified from Stickney, Hood and Stoecker, 2000.
        The impact of mixotrophy on planktonic marine ecosystems. Ecol. Model. 125: 203-230.
        First determine potential grazing - dinoflagellates ae reported to feed on
        flagellates, diatoms, bacteria and cryptophytes */

        if( predcase_sp == 3 )  
            quit("Invalid predcase for DF\n");
        else  /* All other feeding regimes */
            Eat(bm, llogfp, predcase_sp, guild, 0, DF, &DF_CLEAR, C_DF, mum_DF, KL_DF, KU_DF, 
              vl_DF, ht_DF, E_DF, E_DF, 0.0, E_DF, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &DFmaxGraze);

        GRAZEinfo[PBinv_id] = (GRAZEinfo[DLinv_id] * PB_DL / (DL + small) + GRAZEinfo[DRinv_id] * PB_DR / (DR + small)) * p_PBwc;
        DFmaxGraze += GRAZEinfo[PBinv_id] + GRAZEinfo[DLinv_id] + GRAZEinfo[DRinv_id];

        /* Phagotrophic growth tops photosynthetic growth up to the maximum possible
        if nutrients non-limiting unless this is more than could be physically grazed
        (as that's where the extra nutrient is coming from) and then grazing sets the
        addition growth.*/
        DFphagotroph = min(DFmaxGraze, DFmaxPhagotrophy);
        DFgrowth = DFgrowth + E_DF * DFphagotroph;
        
        /* Scale grazing to match what is actually required if could graze more than
        is needed to match potential nutrient non-limited phototrophic growth */
        DFscale = DFphagotroph / (DFmaxGraze + small);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp] * DFscale;
        }

        DFgrazeTot = DFmaxGraze * DFscale;
                
        /* Must modify nutrient stress related lysis of dinoflagellates to take
        into account mitigating effects of phagotrophy) - if grazing more than
        what's needed to garner nutrients for photosynthesis then as if hN = 1.0
        otherwise have contribution of hN = the proportion of photosynthetic nutrient
        need made up by the grazing. */
        DFlysis = KLYS_DF * DF / (hN_DF + DFscale * (1.0 - hN_DF) + 0.1);

        /* Unlike other consumers there is no excretion (production of NH) as 
        assimilation efficiency not growth was used in determining N obtained by
        phagotrophy. */

        bm->NutsLost[wc_id][NH_id] += DFuptakeNH;
        bm->NutsLost[wc_id][NO_id] += DFuptakeNO;
        bm->NutsLost[wc_id][Si_id] += DFuptakeSi;
        bm->NutsLost[wc_id][Fe_id] += DFuptakeFe;

        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProd[wc_id][DLdet_id] += DFlysis;

        chl_DF = DF;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = -DFuptakeNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = DFlysis;

    } else { 
        DFgrowth = 0.0;
        DFuptakeNH = 0.0;
        DFuptakeNO = 0.0;
        DFuptakeFe = 0.0;
        DFlysis = 0.0;
        DFgrazeTot = 0.0;
        chl_DF = 0.0;
        DFphagotroph = 0.0;
    }

/**
Zooplankton grazing:

The underlying grazing function is Holling Type 2, or hyperbolic, in form.
This function is specified by two parameters: the maximum specific clearance
rate, C, and the maximum ingestion rate. However, the maximum ingestion rate
in the model is related to the grazer's maximum growth rate mum by a
constant growth efficiency, E. The simplest case occurs for the small
zooplankton, which feed on only one food type:
**/
    /** Small zooplankton **/
    guild = ZSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    active_sp = (int)(bm->SP_prms[guild][active_id]);
    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp && active_sp){
        if( predcase_sp == 3 )  
            quit("Invalid predcase for ZS\n");
        else  /* All other feeding regimes */
            Eat(bm, llogfp, predcase_sp, guild, 0, ZS, &ZS_CLEAR, C_ZS, mum_ZS, KL_ZS, KU_ZS, 
              vl_ZS, ht_ZS, E_ZS, E_ZS, 0.0, EDR_ZS, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZSgrazeLive);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
        }

        Invert_Activities(bm, llogfp, guild, ZS, E_ZS, EDL_ZS, EDR_ZS, PB_DL, PB_DR, 0, 0,
            p_PBwc, 0, 0, ZSgrazeLive, FDM_ZS, FDG_ZS, FDGDL_ZS, FDGDR_ZS, FDL_wc,
            DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZSgrazeTot, &ZSgrowth, &ZSreleaseNH, 
            &ZSprodnDL, &ZSprodnDR, &ZSmortality, wcLayerThick);

        bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProd[wc_id][DLdet_id] += ZSprodnDL;
        bm->DetritusProd[wc_id][DRdet_id] += ZSprodnDR;
        bm->NutsProd[wc_id][NH_id] += ZSreleaseNH;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZSreleaseNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZSprodnDL - GRAZEinfo[DLinv_id];
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZSprodnDR - GRAZEinfo[DRinv_id];

    } else {
        ZSgrazeTot = 0.0;
        ZSgrowth = 0.0;
        ZSmortality = 0.0;
    }

/**
Mesozooplankton. These feed on large phytoplankton, PL.
**/
    guild = ZMguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    active_sp = (int)(bm->SP_prms[guild][active_id]);
    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp && active_sp){
        if( predcase_sp == 3 )  
            quit("Invalid predcase for ZM\n");
        else  /* All other feeding regimes */
            Eat(bm, llogfp, predcase_sp, guild, 0, ZM, &ZM_CLEAR, C_ZM, mum_ZM, KL_ZM, KU_ZM, 
              vl_ZM, ht_ZM, E_ZM, E_ZM, EDL_ZM, EDR_ZM, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZMgrazeLive);
        
        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
        }

        Invert_Activities(bm, llogfp, guild, ZM, E_ZM, EDL_ZM, EDR_ZM, PB_DL, PB_DR, 0, 0,
            p_PBwc, 0, 0, ZMgrazeLive, FDM_ZM, FDG_ZM, FDGDL_ZM, FDGDR_ZM, FDL_wc,
            DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZMgrazeTot, &ZMgrowth, &ZMreleaseNH, 
            &ZMprodnDL, &ZMprodnDR, &ZMmortality, wcLayerThick);

        bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
        bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
        bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
        bm->DetritusProd[wc_id][DLdet_id] += ZMprodnDL;
        bm->DetritusProd[wc_id][DRdet_id] += ZMprodnDR;
        bm->NutsProd[wc_id][NH_id] += ZMreleaseNH;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZMreleaseNH;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZMprodnDL - GRAZEinfo[DLinv_id];
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZMprodnDR - GRAZEinfo[DRinv_id];

    } else {
        ZMgrazeTot = 0.0;
        ZMgrowth = 0.0;
        ZMmortality = 0.0;
    }

    if(it_count == 1){
/**
Large zooplankton. These are crustacea (e.g. krill) and other large non-gelatinous plankton.
**/
        guild = ZLguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for ZL\n");
            else  /* All other feeding regimes */
                Eat(bm, llogfp, predcase_sp, guild, 0, ZL, &ZL_CLEAR, C_ZL, mum_ZL, KL_ZL, KU_ZL, 
                    vl_ZL, ht_ZL, E_ZL, E_ZL, 0.0, EDR_ZL, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZLgrazeLive);
        
            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
            }

            Invert_Activities(bm, llogfp, guild, ZL, E_ZL, EDL_ZL, EDR_ZL, PB_DL, PB_DR, 0, 0,
                p_PBwc, 0, 0, ZLgrazeLive, FDM_ZL, FDG_ZL, FDGDL_ZL, FDGDR_ZL, FDL_wc,
                DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZLgrazeTot, &ZLgrowth, &ZLreleaseNH, 
                &ZLprodnDL, &ZLprodnDR, &ZLmortality, wcLayerThick);

            bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProd[wc_id][DLdet_id] += ZLprodnDL;
            bm->DetritusProd[wc_id][DRdet_id] += ZLprodnDR;
            bm->NutsProd[wc_id][NH_id] += ZLreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZLprodnDL;
            bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += ZLprodnDR;
            bm->NutsProdGlobal[wc_id][wc_id][NH_id] += ZLreleaseNH;

            RecycledNHglobal += ZLreleaseNH;

            /* Diagnostic information storage */
            bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZLreleaseNH;
            bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZLprodnDL - GRAZEinfo[DLinv_id];
            bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZLprodnDR - GRAZEinfo[DRinv_id];

        } else {
            ZLgrazeTot = 0.0;
            ZLgrowth = 0.0;
            ZLmortality = 0.0;
        }

/**
Gelatinous zooplankton. 
**/
        guild = ZGguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for ZG\n");
            else {  /* All other feeding regimes */
                Avail_Fish(bm, llogfp, guild, 0, bm->ZG_sn, &avail_fishfood, VERTinfo);
                PREYinfo[availfish_id] = avail_fishfood;

                Eat(bm, llogfp, predcase_sp, guild, 0, ZG, &ZG_CLEAR, C_ZG, mum_ZG, KL_ZG, KU_ZG, 
                    vl_ZG, ht_ZG, E_ZG, E_ZG, EDL_ZG, EDR_ZG, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &ZGgrazeLive);

                ZGgrazeFISH = GRAZEinfo[availfish_id];
                Partition_grazed_fish(bm, guild, 0, bm->ZG_sn, avail_fishfood, ZGgrazeFISH, VERTinfo, llogfp);
            }
        
            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
            }

            Invert_Activities(bm, llogfp, guild, ZG, E_ZG, EDL_ZG, EDR_ZG, PB_DL, PB_DR, 0, 0,
                p_PBwc, 0, 0, ZGgrazeLive, FDM_ZG, FDG_ZG, FDGDL_ZG, FDGDR_ZG, FDL_wc,
                DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &ZGgrazeTot, &ZGgrowth, &ZGreleaseNH, 
                &ZGprodnDL, &ZGprodnDR, &ZGmortality, wcLayerThick);

            bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProd[wc_id][DLdet_id] += ZGprodnDL;
            bm->DetritusProd[wc_id][DRdet_id] += ZGprodnDR;
            bm->NutsProd[wc_id][NH_id] += ZGreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
            bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
            bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += ZGprodnDL;
            bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += ZGprodnDR;
            bm->NutsProdGlobal[wc_id][wc_id][NH_id] += ZGreleaseNH;

            RecycledNHglobal += ZGreleaseNH;

            /* Diagnostic information storage */
            bm->DebugInfo[guild][wc_id][DiagnostNH_id] = ZGreleaseNH;
            bm->DebugInfo[guild][wc_id][DiagnostDL_id] = ZGprodnDL - GRAZEinfo[DLinv_id];
            bm->DebugInfo[guild][wc_id][DiagnostDR_id] = ZGprodnDR - GRAZEinfo[DRinv_id];

        } else {
            ZGgrazeTot = 0.0;
            ZGgrowth = 0.0;
            ZGmortality = 0.0;
        }

/**
Cephalopods (squid)
**/
        guild = CEPguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        sp_feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]); 
        seperate_sp = (int)(bm->SP_prms[guild][flagseperate_id]);
        spawnchrt = 0;
        spawnguild = CEPspawn_id;
        sp_spawn_now = (int)(bm->SP_prms[guild][spawn_now_id]);

        if((flag_sp || flagjuv_sp) && active_sp && ((bm->current_layer != 0) || waterboundary)){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for CEP\n");
            else { /* All other feeding regimes */

                /* Juvenile squid */
                if(flagjuv_sp){
                    guild = jCEPguild_id;
                    CEP_mat_pcnt = 0.0;
                    
                    Avail_Fish(bm, llogfp, guild, 0, bm->jCEP_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 0, jCEP, &CEP_CLEAR, C_jCEP, mum_jCEP, KL_CEP, KU_CEP, 
                        vl_CEP, ht_CEP, E_CEP, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        CEP_mat_pcnt, PREYinfo, GRAZEinfo, &jCEPgrazeLive);

                    jCEPgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 0, bm->jCEP_sn, avail_fishfood, jCEPgrazeFISH, VERTinfo, llogfp);

                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                    }

                    Invert_Activities(bm, llogfp, guild, jCEP, E_CEP, EDL_CEP, EDR_CEP, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, jCEPgrazeLive, FDM_CEP, FDG_CEP, FDGDL_CEP, FDGDR_CEP, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &jCEPgrazeTot, 
                        &jCEPgrowth, &jCEPreleaseNH, &jCEPprodnDL, &jCEPprodnDR, &jCEPmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += jCEPprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += jCEPprodnDR;
                    bm->NutsProd[wc_id][NH_id] += jCEPreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += jCEPprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += jCEPprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += jCEPreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = jCEPreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = jCEPprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = jCEPprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    jCEPgrazeTot = 0.0;
                    jCEPgrowth = 0.0;
                    jCEPmortality = 0.0;
                }
    
                /* Adult squid */

                if(flag_sp){
                    guild = CEPguild_id;
                    if(sp_spawn_now)
                        CEP_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
                    else
                        CEP_mat_pcnt = 0.0;
                    Avail_Fish(bm, llogfp, guild, 1, bm->CEP_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 1, aCEP, &CEP_CLEAR, C_CEP, mum_CEP, KL_CEP, KU_CEP, 
                        vl_CEP, ht_CEP, E_CEP, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        CEP_mat_pcnt, PREYinfo, GRAZEinfo, &aCEPgrazeLive);

                    aCEPgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 1, bm->CEP_sn, avail_fishfood, aCEPgrazeFISH, VERTinfo, llogfp);

                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                    }

                    Invert_Activities(bm, llogfp, guild, aCEP, E_CEP, EDL_CEP, EDR_CEP, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, aCEPgrazeLive, FDM_CEP, FDG_CEP, FDGDL_CEP, FDGDR_CEP, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &aCEPgrazeTot, 
                        &aCEPgrowth, &aCEPreleaseNH, &aCEPprodnDL, &aCEPprodnDR, &aCEPmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += aCEPprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += aCEPprodnDR;
                    bm->NutsProd[wc_id][NH_id] += aCEPreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += aCEPprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += aCEPprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += aCEPreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = aCEPreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = aCEPprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = aCEPprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    aCEPgrazeTot = 0.0;
                    aCEPgrowth = 0.0;
                    aCEPmortality = 0.0;
                }

                CEPgrazeTot = aCEPgrazeTot + jCEPgrazeTot;
            }
        } else {
            jCEPgrazeTot = 0.0;
            jCEPgrowth = 0.0;
            jCEPmortality = 0.0;

            aCEPgrazeTot = 0.0;
            aCEPgrowth = 0.0;
            aCEPmortality = 0.0;

            CEPgrazeTot = 0.0;
        }
        
/**
Prawns
**/
        guild = PWNguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
        sp_feed_while_spawn = (int)(bm->SP_prms[guild][feed_while_spawn_id]); 
        seperate_sp = (int)(bm->SP_prms[guild][flagseperate_id]);
        spawnchrt = 0;
        spawnguild = PWNspawn_id;
        sp_spawn_now = (int)(bm->SP_prms[guild][spawn_now_id]);

        if((flag_sp || flagjuv_sp) && active_sp && ((bm->current_layer != 0) || waterboundary)){
            if( predcase_sp == 3 )  
                quit("Invalid predcase for PWN\n");
            else { /* All other feeding regimes */

                /* Juvenile prawns */
                if(flagjuv_sp){
                    guild = jPWNguild_id;
                    PWN_mat_pcnt = 0.0;

                    Avail_Fish(bm, llogfp, guild, 0, bm->jPWN_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 0, jPWN, &PWN_CLEAR, C_jPWN, mum_jPWN, KL_PWN, KU_PWN, 
                        vl_PWN, ht_PWN, E_PWN, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        PWN_mat_pcnt, PREYinfo, GRAZEinfo, &jPWNgrazeLive);

                    jPWNgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 0, bm->jPWN_sn, avail_fishfood, jPWNgrazeFISH, VERTinfo, llogfp);
                    
                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                    }
                    
                    Invert_Activities(bm, llogfp, guild, jPWN, E_PWN, EDL_PWN, EDR_PWN, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, jPWNgrazeLive, FDM_PWN, FDG_PWN, FDGDL_PWN, FDGDR_PWN, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &jPWNgrazeTot, 
                        &jPWNgrowth, &jPWNreleaseNH, &jPWNprodnDL, &jPWNprodnDR, &jPWNmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += jPWNprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += jPWNprodnDR;
                    bm->NutsProd[wc_id][NH_id] += jPWNreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += jPWNprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += jPWNprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += jPWNreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = jPWNreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = jPWNprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = jPWNprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    jPWNgrazeTot = 0.0;
                    jPWNgrowth = 0.0;
                    jPWNmortality = 0.0;                    
                }

                /* Adult squid */
                if(flag_sp){
                    guild = PWNguild_id;
                    if(sp_spawn_now)
                        PWN_mat_pcnt = INVpopratio[spawnguild][spawnchrt][adult_id];
                    else
                        PWN_mat_pcnt = 0.0;

                    Avail_Fish(bm, llogfp, guild, 1, bm->PWN_sn, &avail_fishfood, VERTinfo);
                    PREYinfo[availfish_id] = avail_fishfood;

                    Eat(bm, llogfp, predcase_sp, guild, 1, aPWN, &PWN_CLEAR, C_PWN, mum_PWN, KL_PWN, KU_PWN, 
                        vl_PWN, ht_PWN, E_PWN, 0.0, 0.0, 0.0, 1.0, sp_feed_while_spawn, sp_spawn_now, 
                        PWN_mat_pcnt, PREYinfo, GRAZEinfo, &aPWNgrazeLive);

                    aPWNgrazeFISH = GRAZEinfo[availfish_id];
                    Partition_grazed_fish(bm, guild, 1, bm->PWN_sn, avail_fishfood, aPWNgrazeFISH, VERTinfo, llogfp);
                    
                    for(sp=0; sp<nprey_id; sp++){
                        bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                        bm->INVERT_PREYeatenGlobal[wc_id][sp] += GRAZEinfo[sp];
                        if(sp < DLinv_id || sp == MBwcinv_id)
                            aPWNgrazeLive += GRAZEinfo[sp];
                    }
            
                    Invert_Activities(bm, llogfp, guild, aPWN, E_PWN, EDL_PWN, EDR_PWN, PB_DL, PB_DR, 0, 0,
                        p_PBwc, 0, 0, aPWNgrazeLive, FDM_PWN, FDG_PWN, FDGDL_PWN, FDGDR_PWN, 
                        FDL_benth, DL, DR, 0.0, 0.0, PREYinfo, GRAZEinfo, &aPWNgrazeTot, 
                        &aPWNgrowth, &aPWNreleaseNH, &aPWNprodnDL, &aPWNprodnDR, &aPWNmortality, wcLayerThick);

                    bm->INVERT_PREYeaten[PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLost[wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLost[wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProd[wc_id][DLdet_id] += aPWNprodnDL;
                    bm->DetritusProd[wc_id][DRdet_id] += aPWNprodnDR;
                    bm->NutsProd[wc_id][NH_id] += aPWNreleaseNH;
                    
                    /* Update global fluxes */
                    bm->INVERT_PREYeatenGlobal[wc_id][PBinv_id] += GRAZEinfo[PBinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DRdet_id] += GRAZEinfo[DRinv_id];
                    bm->DetritusLostGlobal[wc_id][wc_id][DLdet_id] += GRAZEinfo[DLinv_id];
                    bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += aPWNprodnDL;
                    bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += aPWNprodnDR;
                    bm->NutsProdGlobal[wc_id][wc_id][NH_id] += aPWNreleaseNH;

                    /* Diagnostic information storage */
                    bm->DebugInfo[guild][wc_id][DiagnostNH_id] = aPWNreleaseNH;
                    bm->DebugInfo[guild][wc_id][DiagnostDL_id] = aPWNprodnDL - GRAZEinfo[DLinv_id];
                    bm->DebugInfo[guild][wc_id][DiagnostDR_id] = aPWNprodnDR - GRAZEinfo[DRinv_id];

                } else {
                    aPWNgrazeTot = 0.0;
                    aPWNgrowth = 0.0;
                    aPWNmortality = 0.0;    
                }   
                
                PWNgrazeTot = aPWNgrazeTot + jPWNgrazeTot;
            }
                
        
        } else {
            jPWNgrazeTot = 0.0;
            jPWNgrowth = 0.0;
            jPWNmortality = 0.0;

            aPWNgrazeTot = 0.0;
            aPWNgrowth = 0.0;
            aPWNmortality = 0.0;

            PWNgrazeTot = 0.0;
        }
        
/** Vertebrates

Note that for those groups that can be up in the water column or down in the demersal layer
they will get called here if in water column layers, but down in the EpibenthicBox() when in
the demersal layer.

Pelagic fish - planktivores are assumed to avoid anoxic waters, piscivores less so
(as may follow food down there).

All vertbrate activities now handled via Do_Vertebrate_Living() which loops over the
cohorts calling Vertebrate_Activities()
**/
        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            
            Do_Vertebrate_Living(bm, llogfp, guild, wc_id, PB_DL, PB_DR, 0.0, 0.0, 
                    DLscale, DRscale, DCscale, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 
                    TotVERT, PREYinfo, GRAZEinfo, VERTinfo, VERTgrazeLive, 
                    VERTgrow, VERTdead);
        }   
    }

/** 
Pelagic bacteria

Use available nutrients, DON and detritus as growth substrate. Perform some
nitrification and detrital breakdown. There are two kinds of pelagic bacteria here, 
the first is nitrifying which use detritus as their resource base (as in ERSEM) and 
the second is free bacteria (not associated with detritus) as of Fasham. 

Pelagic bacteria - Parslow and Fulton
Assume the bacteria are attached to and colonise detritus (with set maximum biomass of bacteria per
biomass of detritus - this may be logistic, k_PB = 1, or growth rates may on fall off
when PB is close to maximum, then k_PB = 3). Under this scheme the steady state breakdown
of DL works out to be 

  max(0.0, m_PB * ( 1 - m_PB / mum_PB)) * X_PB_DL * DL / EDL_PB

where m_PB is total specific mortality rate (i.e due to natural, oxygen and grazing mortality )
**/
    guild = PBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        hO_PB = Oxygen(2, O2, KO2_PB, 0.0, 0.0);
        potential_PB = mum_PB * PB * pow(max(0.0,(1.0 - PB / (XPB_DL * DL
            + XPB_DR * DR + small))), k_PB);
        PB_DL = PB * XPB_DL * DL / (XPB_DL * DL + XPB_DR * DR + small);
        PB_DR = PB * XPB_DR * DR / (XPB_DL * DL + XPB_DR * DR + small);
        if(flagkdrop)
            potential_PB = mum_PB * (PB_DL * (1.0 - pow(PB_DL/(XPB_DL * DL),3.0)) 
                + PB_DR * (1.0 - pow(PB_DR/(XPB_DR * DR),3.0)));
        PBgrowth = max(0.0, potential_PB);
        PBuptakeDL = PBgrowth * PB_DL / (PB * EDL_PB + small);
        PBuptakeDR = PBgrowth * PB_DR / (PB * EDR_PB + small);
        PBmortality = (mL_sp + (1.0 - hO_PB) * mO_PB) * PB;
        PBprodnDR = (PBuptakeDL * (1.0 - EDL_PB) + PBmortality * FDM_PB) * FPB_DR;
        PBprodnDON = (PBuptakeDL * (1.0 - EDL_PB) + PBuptakeDR * (1.0 - EDR_PB) 
            + PBmortality * FDM_PB) * FPB_DON * (1.0 - FPB_DR); 
        PBreleaseNH = (PBuptakeDL * (1.0 - EDL_PB)) * (1.0 - FPB_DR - FPB_DON * (1.0 - FPB_DR))
            + PBuptakeDR * (1.0 - EDR_PB) * (1.0 - FPB_DON * (1.0 - FPB_DR))
            + PBmortality * (1.0 - FDM_PB * FPB_DR - FDM_PB * FPB_DON * (1.0 - FPB_DR));
        PBnitrif = K_nit * NH * Susp_Sed / (K_conc + small);    

        /* Diagnostic information storage */
        bm->DebugInfo[guild][wc_id][DiagnostNH_id] = PBreleaseNH - PBnitrif;
        bm->DebugInfo[guild][wc_id][DiagnostDL_id] = - PBuptakeDL;
        bm->DebugInfo[guild][wc_id][DiagnostDR_id] = PBprodnDR - PBuptakeDR;

    } else {
        PBgrowth = 0.0;
        PBuptakeDL = 0.0;
        PBuptakeDR = 0.0;
        PBmortality = 0.0;
        PBprodnDR = 0.0;
        PBprodnDON = 0.0;
        PBreleaseNH = 0.0;
        PBnitrif = 0.0;
    }

/**
Remineralization of detritus.- only used when pelagic bacteria disabled (off).

Labile detritus breaks down at a fixed specific rate r_DL. However, a
fraction FDON_D is converted to DON, and a fraction FDR_DL to refractory
detritus, DR, with the remainder released as ammonia, NH. Thus:
**/ 
    if( flag_sp ){
        DLbreak = 0.0;
        DLremin = 0.0;
        DLsolDON = 0.0;
        DLprodnDR = 0.0;
        DRremin = 0.0;
        DRsolDON = 0.0;
                
    } else {
        DLbreak = r_DL * DL;
        DLremin = DLbreak * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));
        DLsolDON = DLbreak * FDON_D * (1.0 - FDR_DL);
        DLprodnDR = DLbreak * FDR_DL;

/**
Refractory detritus breaks down at a rate r_DR, and a proportion FDSON_D is
solubilised to DON, so:
**/
        DRremin = r_DR * DR * (1.0 - FDON_D);
        DRsolDON = r_DR * DR * FDON_D;

        /* Diagnostic information storage */
        bm->DebugInfo[DRguild_id][wc_id][DiagnostNH_id] = DRremin;
        bm->DebugInfo[DLguild_id][wc_id][DiagnostNH_id] = DLremin;
        bm->DebugInfo[DLguild_id][wc_id][DiagnostDL_id] = - DLbreak;
        bm->DebugInfo[DLguild_id][wc_id][DiagnostDR_id] = DLprodnDR;

    }

/**
Carrion is assumed to be the whole carcasses before action of bacteria.
Once the carrion has disintegrated into labile detritus (happens on the order of a day)
then it is available to bacteria (not exactly right, but is easier to handle and
doesn't introduce a great lag). Here carrion break down from big chunks (carcasses)
to labile and refractory detritus.
**/
    if(it_count == 1){
        DCbreak = r_DC * DC;
        DCprodnDR = DCbreak * FDR_DC;
        DCprodnDL = DCbreak * (1.0 - FDR_DC);

        bm->DetritusProd[wc_id][DRdet_id] += DCprodnDR;
        bm->DetritusProd[wc_id][DLdet_id] += DCprodnDL;

        /* Update global fluxes */
        bm->DetritusProdGlobal[wc_id][wc_id][DRdet_id] += DCprodnDR;
        bm->DetritusProdGlobal[wc_id][wc_id][DLdet_id] += DCprodnDL;

        /* Diagnostic information storage */
        bm->DebugInfo[DCguild_id][wc_id][DiagnostDL_id] = DCprodnDL;
        bm->DebugInfo[DCguild_id][wc_id][DiagnostDR_id] = DCprodnDR;

    }

/**
DON breaks down at a fixed rate r_DON, so
**/
    DONremin = r_DON * DON;

/** Benthic returns needed for open lower boundary in offshore (deep water) boxes 
would be needed if model runs were on scale of 1000 years otherwise too negligible
to worry about (on advice of John Parslow) **/

/*******************************************************************************************
Reconcile global consumption, and detritus and nutrient flows for adaptive timestep
*/
    if(it_count != 1){
        for(guild=0; guild<nprey_id; guild++){
            bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[wc_id][guild];
        }
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProd[kij][guild] += bm->NutsProdGlobal[wc_id][kij][guild];
                bm->NutsLost[kij][guild] += bm->NutsLostGlobal[wc_id][kij][guild];
                bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[wc_id][kij][guild];
                bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[wc_id][kij][guild];
            }
        }
    }

/*******************************************************************************************
The equations for rate of change are therefore:

Large Phytoplankton in the water column
**/
    em->TracerFlux[Diatom_N_i] = PLgrowth - PLlysis - bm->INVERT_PREYeaten[PLinv_id];
    em->TracerFlux[Diatom_S_i] = (PLgrowth - PLlysis - bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;

    bm->DebugFluxInfo[PLguild_id][gain_id] = PLgrowth;
    bm->DebugFluxInfo[PLguild_id][loss_id] = PLlysis - bm->INVERT_PREYeaten[PLinv_id];
/**
Small Phytoplankton in the water column
**/
    em->TracerFlux[PicoPhytopl_N_i] = PSgrowth - PSlysis - bm->INVERT_PREYeaten[PSinv_id]; 

    bm->DebugFluxInfo[PSguild_id][gain_id] = PSgrowth;
    bm->DebugFluxInfo[PSguild_id][loss_id] = PSlysis - bm->INVERT_PREYeaten[PSinv_id];
/**
Microphytobenthos in the water column
**/
    em->TracerFlux[MicroPB_N_i] = MBgrowth - MBlysis - bm->INVERT_PREYeaten[MBinv_id];
    em->TracerFlux[MicroPB_S_i] = (MBgrowth - MBlysis - bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;

    bm->DebugFluxInfo[MBguild_id][gain_id] = MBgrowth;
    bm->DebugFluxInfo[MBguild_id][loss_id] = MBlysis - bm->INVERT_PREYeaten[MBinv_id];
/**
Dinoflagellates in the water column
**/
    em->TracerFlux[DinoFlag_N_i] = DFgrowth - DFlysis - bm->INVERT_PREYeaten[DFinv_id];

    bm->DebugFluxInfo[DFguild_id][gain_id] = DFgrowth;
    bm->DebugFluxInfo[DFguild_id][loss_id] = DFlysis - bm->INVERT_PREYeaten[DFinv_id];
/**
Small zooplankton in the water column
**/
    em->TracerFlux[MicroZoo_N_i] = ZSgrowth - ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];

    bm->DebugFluxInfo[ZSguild_id][gain_id] = ZSgrowth;
    bm->DebugFluxInfo[ZSguild_id][loss_id] = ZSmortality - bm->INVERT_PREYeaten[ZSinv_id];
/**
Mesoooplankton in the water column
**/
    em->TracerFlux[Zoo_N_i] = ZMgrowth - ZMmortality - bm->INVERT_PREYeaten[ZMinv_id];

    bm->DebugFluxInfo[ZMguild_id][gain_id] = ZMgrowth;
    bm->DebugFluxInfo[ZMguild_id][loss_id] = ZMmortality - bm->INVERT_PREYeaten[ZMinv_id];
/**
Pelagic attached bacteria in the water column
**/
    em->TracerFlux[Pelag_Bact_N_i] = PBgrowth - PBmortality - bm->INVERT_PREYeaten[PBinv_id];

    bm->DebugFluxInfo[PBguild_id][gain_id] = PBgrowth;
    bm->DebugFluxInfo[PBguild_id][loss_id] = PBmortality - bm->INVERT_PREYeaten[PBinv_id];
/**
Ammonium in water column
**/
    em->TracerFlux[NH3_i] = DONremin + DLremin + DRremin + PBreleaseNH - PBnitrif 
        + bm->NutsProd[wc_id][NH_id] - bm->NutsLost[wc_id][NH_id];

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostNH_id] = DONremin + DLremin + DRremin + PBreleaseNH - PBnitrif;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostNH_id] = em->TracerFlux[NH3_i];
    
    bm->DebugFluxInfo[NHwcguild_id][gain_id] = DONremin + DLremin + DRremin + PBreleaseNH + bm->NutsProd[wc_id][NH_id];
    bm->DebugFluxInfo[NHwcguild_id][loss_id] = PBnitrif + bm->NutsLost[wc_id][NH_id];
/**
Nitrate in water column
**/
    em->TracerFlux[NO3_i] = PBnitrif - bm->NutsLost[wc_id][NO_id]; 

    bm->DebugFluxInfo[NOwcguild_id][gain_id] = PBnitrif;
    bm->DebugFluxInfo[NOwcguild_id][loss_id] = bm->NutsLost[wc_id][NO_id];
/**
Micronutrient in water column - dependent on N flux minus takeup due to primary production
**/
    if(bm->flagmicro){
        em->TracerFlux[MicroNut_i] = (em->TracerFlux[NH3_i] + PBnitrif + bm->NutsLost[wc_id][NH_id]) * X_FeN
            - bm->NutsLost[wc_id][Fe_id];

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = (em->TracerFlux[NH3_i] + PBnitrif + bm->NutsLost[wc_id][NH_id]) * X_FeN;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = bm->NutsLost[wc_id][Fe_id];
    } else {
        em->TracerFlux[MicroNut_i] = 0.0;

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
    }
/**                     
Labile detritus in the water column
**/
    em->TracerFlux[Lab_Det_N_i] = bm->DetritusProd[wc_id][DLdet_id] - bm->DetritusLost[wc_id][DLdet_id]
        - DLbreak - PBuptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDL_id] = - DLbreak - PBuptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDL_id] = em->TracerFlux[Lab_Det_N_i];

    bm->DebugFluxInfo[DLguild_id][gain_id] = bm->DetritusProd[wc_id][DLdet_id];
    bm->DebugFluxInfo[DLguild_id][loss_id] = bm->DetritusLost[wc_id][DLdet_id] + DLbreak + PBuptakeDL;
/**     
Refractory detritus in water column
**/
    em->TracerFlux[Ref_Det_N_i] = DLprodnDR - DRremin - DRsolDON - PBuptakeDR
        + PBprodnDR + bm->DetritusProd[wc_id][DRdet_id] - bm->DetritusLost[wc_id][DRdet_id];

    bm->DebugInfo[bm->K_num_tot_sp][wc_id][DiagnostDR_id] = DLprodnDR - DRremin - DRsolDON - PBuptakeDR + PBprodnDR;
    bm->DebugInfo[bm->K_num_tot_sp+1][wc_id][DiagnostDR_id] = em->TracerFlux[Ref_Det_N_i];

    bm->DebugFluxInfo[DRguild_id][gain_id] = DLprodnDR + PBprodnDR + bm->DetritusProd[wc_id][DRdet_id];
    bm->DebugFluxInfo[DRguild_id][loss_id] = DRremin + DRsolDON + PBuptakeDR + bm->DetritusLost[wc_id][DRdet_id];
/**
DON in water column
**/
    em->TracerFlux[DON_i] = DLsolDON + DRsolDON - DONremin + PBprodnDON;

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + PBprodnDON;
    bm->DebugFluxInfo[DONguild_id][loss_id] = DONremin;
/**
Oxygen in water column
**/
    em->TracerFlux[Oxygen_i] = - X_ON * ( em->TracerFlux[NH3_i] + em->TracerFlux[NO3_i] );

    bm->DebugFluxInfo[O2guild_id][loss_id] = X_ON * (em->TracerFlux[NH3_i] + em->TracerFlux[NO3_i]);
/**
Dissolved Silica in water column
**/
    em->TracerFlux[Si_i] = r_DSi * DSi - bm->NutsLost[wc_id][Si_id];

    bm->DebugFluxInfo[Siwcguild_id][gain_id] = r_DSi * DSi;
    bm->DebugFluxInfo[Siwcguild_id][loss_id] = bm->NutsLost[wc_id][Si_id];
/**
Detrital Silica in water colun
**/
    em->TracerFlux[Det_Si_i] = (PLlysis + bm->INVERT_PREYeaten[PLinv_id]
        + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi * DSi;

    bm->DebugFluxInfo[DSiguild_id][gain_id] = (PLlysis + bm->INVERT_PREYeaten[PLinv_id]
        + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
    bm->DebugFluxInfo[DSiguild_id][loss_id] = r_DSi * DSi;

    
    if(it_count == 1){
/**
Carcasses in the water column
**/
        em->TracerFlux[Carrion_N_i] = bm->DetritusProd[wc_id][DCdet_id] - DCbreak 
            - bm->INVERT_PREYeaten[DCinv_id];

        bm->DebugFluxInfo[DCguild_id][gain_id] = bm->DetritusProd[wc_id][DCdet_id];
        bm->DebugFluxInfo[DCguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCinv_id];
/**     
Gelatinous Zooplankton in the water column
**/
        em->TracerFlux[Gelat_Zoo_N_i] = ZGgrowth - ZGmortality - ZGdead 
            - bm->INVERT_PREYeaten[ZGinv_id];

        bm->DebugFluxInfo[ZGguild_id][gain_id] = ZGgrowth;
        bm->DebugFluxInfo[ZGguild_id][loss_id] = ZGmortality + ZGdead + bm->INVERT_PREYeaten[ZGinv_id];
/**     
Large Carnivorous Zooplankton in the water column
**/
        em->TracerFlux[Carniv_Zoo_N_i] = ZLgrowth - ZLmortality - ZLdead
            - bm->INVERT_PREYeaten[ZLinv_id];

        bm->DebugFluxInfo[ZLguild_id][gain_id] = ZLgrowth;
        bm->DebugFluxInfo[ZLguild_id][loss_id] = ZLmortality + ZLdead + bm->INVERT_PREYeaten[ZLinv_id];
/**
Cephalopods
**/ 
        flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
        
        if(flagjuv_sp && !flag_sp){
            jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id];
            aCEPgraze_eaten = 0;
        } else if(flag_sp && !flagjuv_sp){
            aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id];
            jCEPgraze_eaten = 0;
        } else {
            jCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * jCEP / (jCEP + aCEP + small);
            aCEPgraze_eaten = bm->INVERT_PREYeaten[CEPinv_id] * aCEP / (jCEP + aCEP + small);
        }
        
        em->TracerFlux[Cephalopod_N1_i] = jCEPgrowth - jCEPmortality - jCEPdead - jCEPgraze_eaten;
        em->TracerFlux[Cephalopod_N2_i] = aCEPgrowth - aCEPmortality - aCEPdead - aCEPgraze_eaten;

        bm->DebugFluxInfo[CEPguild_id][gain_id] = aCEPgrowth;
        bm->DebugFluxInfo[CEPguild_id][loss_id] = aCEPmortality + aCEPdead + aCEPgraze_eaten;
        bm->DebugFluxInfo[jCEPguild_id][gain_id] = jCEPgrowth;
        bm->DebugFluxInfo[jCEPguild_id][loss_id] = jCEPmortality + jCEPdead + jCEPgraze_eaten;
/**
Prawns
**/ 

        flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
        flagjuv_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
        
        if(flagjuv_sp && !flag_sp){
            jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id];
            aPWNgraze_eaten = 0;
        } else if(flag_sp && !flagjuv_sp){
            aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id];
            jPWNgraze_eaten = 0;
        } else {
            jPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * jPWN / (jPWN + aPWN + small);
            aPWNgraze_eaten = bm->INVERT_PREYeaten[PWNinv_id] * aPWN / (jPWN + aPWN + small);
        }
        
        em->TracerFlux[Prawn_N1_i] = jPWNgrowth - jPWNmortality - jPWNdead - jPWNgraze_eaten;
        em->TracerFlux[Prawn_N2_i] = aPWNgrowth - aPWNmortality - aPWNdead - aPWNgraze_eaten;

        bm->DebugFluxInfo[PWNguild_id][gain_id] = aPWNgrowth;
        bm->DebugFluxInfo[PWNguild_id][loss_id] = aPWNmortality + aPWNdead + aPWNgraze_eaten;
        bm->DebugFluxInfo[jPWNguild_id][gain_id] = jPWNgrowth;
        bm->DebugFluxInfo[jPWNguild_id][loss_id] = jPWNmortality + jPWNdead + jPWNgraze_eaten;
/** 
Vertebrates - if in lowest watercolumn layer than this will all actually happen
 in EpibenthicBox()
**/

        if((bm->current_layer != 0) || waterboundary){

            for(guild=0; guild<nvertsp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->DebugFluxInfo[guild][gain_id] = VERTgrow[guild][kij][SN_id] + VERTgrow[guild][kij][RN_id];
                    bm->DebugFluxInfo[guild][loss_id] = VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij];

                    if(!(_finite(VERTgrow[guild][kij][RN_id])) || !(_finite(VERTgrow[guild][kij][SN_id])) || !(_finite(VERTdead[guild][kij])) || !(_finite(bm->VERT_PREYeaten[guild][kij]))){
                        quit("day: %e box-%d-%d %s-%d has growSN: %e, growRN: %e dead: %e, eaten: %e\n",
                            bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[guild], kij, VERTgrow[guild][kij][SN_id], VERTgrow[guild][kij][RN_id], VERTdead[guild][kij], bm->VERT_PREYeaten[guild][kij]);
                    }
                }
            }

            if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
                fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
                for(guild=0; guild<bm->K_num_cohorts; guild++){
                    fprintf(llogfp, " %s grow-SN%d %e growRN%d %e dead-%d %e eaten-%d %e\n", 
                        bm->spNAME[bm->which_check], guild, VERTgrow[bm->which_check][guild][SN_id], guild, VERTgrow[bm->which_check][guild][RN_id], guild, VERTdead[bm->which_check][guild], guild, bm->VERT_PREYeaten[bm->which_check][guild]);
                }
            }

            
            /* Set the TracerFlux values */
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        em->TracerFlux[FunctGroupArray[fgIndex].structNTracers[cohort]] = VERTgrow[fgIndex][cohort][SN_id];
                        em->TracerFlux[FunctGroupArray[fgIndex].resNTracers[cohort]] = VERTgrow[fgIndex][cohort][RN_id];
                        em->TracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] =  -(VERTdead[fgIndex][cohort] + bm->VERT_PREYeaten[fgIndex][cohort]);
                    }
                }
            }

            
        } else {

            /* If in bottom of water column update eaten only as rest will occur in EpibenthicBox() */

            for(guild=0; guild<nvertsp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->DebugFluxInfo[guild][loss_id] = VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij];
                }
            }

            if(bm->debug && ((bm->debug > debug_biom) && (bm->which_check < bm->K_num_vert_sp) && (bm->current_box == bm->checkbox || bm->checkbox > bm->nbox) && (bm->dayt > bm->checkstart))){
                fprintf(llogfp,"day: %e, box: %d, layer %d, ", bm->dayt, bm->current_box, bm->current_layer);
                for(guild=0; guild<bm->K_num_cohorts; guild++){
                    fprintf(llogfp, "%s dead-%d %e eaten-%d %e\n", 
                        bm->spNAME[bm->which_check], guild, VERTdead[bm->which_check][guild], guild, bm->VERT_PREYeaten[bm->which_check][guild]);
                }
            }

            /* Set the TracerFlux values */
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        em->TracerFlux[FunctGroupArray[fgIndex].NumsTracers[cohort]] =  -(VERTdead[fgIndex][cohort] + bm->VERT_PREYeaten[fgIndex][cohort]);
                    }
                }
            }           
        }

/**
Vertebrate biomasses
**/

        for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
            if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
               em->localTracer[FunctGroupArray[fgIndex].totNTracers[0]] = TotVERT[fgIndex];
            }
        }

/** Update overall catch at age distributions with those from the current
water column layer
**/
        for(guild=0; guild<nvertsp; guild++){
            for(nf=0; nf<bm->K_num_fisheries; nf++){
                for(kij=0; kij<ncohorts; kij++){
                    bm->FCcaught[guild][kij] += bm->FCcaughttemp[guild][nf][kij];
                }
            }
        }


/*** Update total catch and discards ***/
        if(bm->flag_fisheries_on && (it_count == 1)){
            for(guild=0; guild<bm->K_num_impacted_sp; guild++){
                bm->totdiscards[guild] = 0;
                for(nf=0; nf<bm->K_num_fisheries; nf++){
                    bm->totdiscards[guild] += bm->Discards[bm->current_box][guild][nf];
                }
            }
            for(guild=0; guild<bm->K_num_fished_sp; guild++){
                bm->totcatch[guild] = 0;
                for(nf=0; nf<bm->K_num_fisheries; nf++){
                    bm->totcatch[guild] += bm->Catch[bm->current_box][guild][nf][bm->current_layer];
                }
            }
/**
Fishery landings - record catch, discards and bycatch and age profiles here for CEP, PWN, ZG, ZL and vertebrates.
All the rest are done in epibenthic layer (as sediment associated).

Accumulate total catch and effort for the record period.

Some of these use to be stored in the sediments or overloaded, but now promoted many to individual
entries so get output data of correct resolution

All weights converted from mg N to t.           
*/
                
            /* Store catch - FIX Need to do this generically and dump the hardwired version of reporting done here 
            (so can dump all the CEPmidwc_id etc as only used here now) */
            em->localFish[CEP_Catch_FC1_i] += bm->Catch[bm->current_box][CEPcat_id][CEPmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[CEP_Catch_FC2_i] += bm->Catch[bm->current_box][CEPcat_id][CEPjig_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[CEP_Catch_FC13_i] += bm->Catch[bm->current_box][CEPcat_id][CEPtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[PWN_Catch_FC10_i] += bm->Catch[bm->current_box][PWNcat_id][PWNtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[PWN_Catch_FC25_i] += bm->Catch[bm->current_box][PWNcat_id][PWNmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[PWN_Catch_FC26_i] += bm->Catch[bm->current_box][PWNcat_id][PWNptrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[ZL_Catch_FC28_i] += bm->Catch[bm->current_box][ZLcat_id][ZLmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC3_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC9_i] += bm->Catch[bm->current_box][FPLcat_id][FPLpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC17_i] += bm->Catch[bm->current_box][FPLcat_id][FPLmidwc4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPL_Catch_FC27_i] += bm->Catch[bm->current_box][FPLcat_id][FPLtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC3_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC9_i] += bm->Catch[bm->current_box][FPScat_id][FPSpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC17_i] += bm->Catch[bm->current_box][FPScat_id][FPSmidwc4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPS_Catch_FC27_i] += bm->Catch[bm->current_box][FPScat_id][FPStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC3_i] += bm->Catch[bm->current_box][FPOcat_id][FPOmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC9_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC14_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC15_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC18_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC23_i] += bm->Catch[bm->current_box][FPOcat_id][FPOpseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC27_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC29_i] += bm->Catch[bm->current_box][FPOcat_id][FPOtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC30_i] += bm->Catch[bm->current_box][FPOcat_id][FPOdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FPO_Catch_FC31_i] += bm->Catch[bm->current_box][FPOcat_id][FPOnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC5_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC11_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC14_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC17_i] += bm->Catch[bm->current_box][FDDcat_id][FDDmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC19_i] += bm->Catch[bm->current_box][FDDcat_id][FDDdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC29_i] += bm->Catch[bm->current_box][FDDcat_id][FDDtrap2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDD_Catch_FC31_i] += bm->Catch[bm->current_box][FDDcat_id][FDDnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC1_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC5_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC14_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC15_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC16_i] += bm->Catch[bm->current_box][FDScat_id][FDStrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC17_i] += bm->Catch[bm->current_box][FDScat_id][FDSmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC18_i] += bm->Catch[bm->current_box][FDScat_id][FDSdseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC19_i] += bm->Catch[bm->current_box][FDScat_id][FDSline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC23_i] += bm->Catch[bm->current_box][FDScat_id][FDSpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC29_i] += bm->Catch[bm->current_box][FDScat_id][FDStrap3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC30_i] += bm->Catch[bm->current_box][FDScat_id][FDSline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDS_Catch_FC31_i] += bm->Catch[bm->current_box][FDScat_id][FDSnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[FDB_Catch_FC14_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC15_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC18_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC23_i] += bm->Catch[bm->current_box][FDBcat_id][FDBpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC29_i] += bm->Catch[bm->current_box][FDBcat_id][FDBtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC30_i] += bm->Catch[bm->current_box][FDBcat_id][FDBdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Catch_FC31_i] += bm->Catch[bm->current_box][FDBcat_id][FDBnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC5_i] += bm->Catch[bm->current_box][FDCcat_id][FDCnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC11_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC14_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Catch_FC19_i] += bm->Catch[bm->current_box][FDCcat_id][FDCtrawl4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Catch_FC14_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Catch_FC16_i] += bm->Catch[bm->current_box][FDOcat_id][FDOtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC3_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC9_i] += bm->Catch[bm->current_box][FDEcat_id][FDEseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC14_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC15_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC17_i] += bm->Catch[bm->current_box][FDEcat_id][FDEmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC27_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC29_i] += bm->Catch[bm->current_box][FDEcat_id][FDEtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC30_i] += bm->Catch[bm->current_box][FDEcat_id][FDEline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Catch_FC31_i] += bm->Catch[bm->current_box][FDEcat_id][FDEnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC5_i] += bm->Catch[bm->current_box][FDFcat_id][FDFnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC14_i] += bm->Catch[bm->current_box][FDFcat_id][FDFtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC19_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Catch_FC30_i] += bm->Catch[bm->current_box][FDFcat_id][FDFline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC1_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC6_i] += bm->Catch[bm->current_box][FDPcat_id][FDPnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC10_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC11_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC14_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC15_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC16_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC17_i] += bm->Catch[bm->current_box][FDPcat_id][FDPmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC20_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC23_i] += bm->Catch[bm->current_box][FDPcat_id][FDPpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC26_i] += bm->Catch[bm->current_box][FDPcat_id][FDPptrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC29_i] += bm->Catch[bm->current_box][FDPcat_id][FDPtrap3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Catch_FC30_i] += bm->Catch[bm->current_box][FDPcat_id][FDPline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC1_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC14_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC16_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC17_i] += bm->Catch[bm->current_box][FMMcat_id][FMMmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Catch_FC29_i] += bm->Catch[bm->current_box][FMMcat_id][FMMtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC11_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC14_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC16_i] += bm->Catch[bm->current_box][FMNcat_id][FMNtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Catch_FC30_i] += bm->Catch[bm->current_box][FMNcat_id][FMNline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC3_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC9_i] += bm->Catch[bm->current_box][FBPcat_id][FBPpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC17_i] += bm->Catch[bm->current_box][FBPcat_id][FBPmidwc4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Catch_FC27_i] += bm->Catch[bm->current_box][FBPcat_id][FBPtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC6_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC7_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC8_i] += bm->Catch[bm->current_box][FVOcat_id][FVOpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC12_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC15_i] += bm->Catch[bm->current_box][FVOcat_id][FVOtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Catch_FC31_i] += bm->Catch[bm->current_box][FVOcat_id][FVOnet3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC14_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC15_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC16_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrawl4_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC17_i] += bm->Catch[bm->current_box][FVDcat_id][FVDmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC19_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC20_i] += bm->Catch[bm->current_box][FVDcat_id][FVDdline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Catch_FC29_i] += bm->Catch[bm->current_box][FVDcat_id][FVDtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC14_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC15_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC16_i] += bm->Catch[bm->current_box][FVVcat_id][FVVtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC19_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Catch_FC20_i] += bm->Catch[bm->current_box][FVVcat_id][FVVdline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC14_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC16_i] += bm->Catch[bm->current_box][FVScat_id][FVStrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC20_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC23_i] += bm->Catch[bm->current_box][FVScat_id][FVSpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Catch_FC30_i] += bm->Catch[bm->current_box][FVScat_id][FVSdline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC3_i] += bm->Catch[bm->current_box][FVBcat_id][FVBmidwc_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC8_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC9_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC14_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC20_i] += bm->Catch[bm->current_box][FVBcat_id][FVBline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC23_i] += bm->Catch[bm->current_box][FVBcat_id][FVBseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC27_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrawl6_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC29_i] += bm->Catch[bm->current_box][FVBcat_id][FVBtrap_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Catch_FC31_i] += bm->Catch[bm->current_box][FVBcat_id][FVBnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC7_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC8_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC12_i] += bm->Catch[bm->current_box][FVTcat_id][FVTtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Catch_FC23_i] += bm->Catch[bm->current_box][FVTcat_id][FVTpseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Catch_FC24_i] += bm->Catch[bm->current_box][PINcat_id][PINcull_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Catch_FC3_i] += bm->Catch[bm->current_box][SPcat_id][SPmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Catch_FC9_i] += bm->Catch[bm->current_box][SPcat_id][SPseine2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Catch_FC27_i] += bm->Catch[bm->current_box][SPcat_id][SPtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC6_i] += bm->Catch[bm->current_box][SHBcat_id][SHBnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC15_i] += bm->Catch[bm->current_box][SHBcat_id][SHBtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC17_i] += bm->Catch[bm->current_box][SHBcat_id][SHBmidwc2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Catch_FC21_i] += bm->Catch[bm->current_box][SHBcat_id][SHBdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC6_i] += bm->Catch[bm->current_box][SHDcat_id][SHDnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC7_i] += bm->Catch[bm->current_box][SHDcat_id][SHDpline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC8_i] += bm->Catch[bm->current_box][SHDcat_id][SHDseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Catch_FC21_i] += bm->Catch[bm->current_box][SHDcat_id][SHDdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Catch_FC6_i] += bm->Catch[bm->current_box][SHCcat_id][SHCnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Catch_FC21_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Catch_FC30_i] += bm->Catch[bm->current_box][SHCcat_id][SHCdline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC5_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC7_i] += bm->Catch[bm->current_box][SHPcat_id][SHPnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC19_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC21_i] += bm->Catch[bm->current_box][SHPcat_id][SHPline3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Catch_FC23_i] += bm->Catch[bm->current_box][SHPcat_id][SHPseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC6_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC14_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC16_i] += bm->Catch[bm->current_box][SHRcat_id][SHRtrawl3_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC21_i] += bm->Catch[bm->current_box][SHRcat_id][SHRline_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC23_i] += bm->Catch[bm->current_box][SHRcat_id][SHRseine_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Catch_FC31_i] += bm->Catch[bm->current_box][SHRcat_id][SHRnet2_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Catch_FC14_i] += bm->Catch[bm->current_box][SSKcat_id][SSKtrawl_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Catch_FC24_i] += bm->Catch[bm->current_box][WHBcat_id][WHBcull_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Catch_FC24_i] += bm->Catch[bm->current_box][WHTcat_id][WHTcull_id][bm->current_layer] * sec_in_tsz * bm->X_CN * mg_2_tonne; 

            /* Store discards */
            em->localFish[CEP_Discards_FC1_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[CEP_Discards_FC2_i] += bm->Discards[bm->current_box][CEPguild_id][CEPjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC3_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC4_i] += bm->Discards[bm->current_box][CEPguild_id][CEPdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC9_i] += bm->Discards[bm->current_box][CEPguild_id][CEPseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[CEP_Discards_FC10_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[CEP_Discards_FC12_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC13_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC14_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC15_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC16_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC17_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC25_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC26_i] += bm->Discards[bm->current_box][CEPguild_id][CEPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[CEP_Discards_FC29_i] += bm->Discards[bm->current_box][CEPguild_id][CEPtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[CEP_Discards_FC32_i] += bm->Discards[bm->current_box][CEPguild_id][CEPmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PWN_Discards_FC1_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC3_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC4_i] += bm->Discards[bm->current_box][PWNguild_id][PWNdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC10_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[PWN_Discards_FC13_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC14_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC15_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC16_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC17_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC25_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC26_i] += bm->Discards[bm->current_box][PWNguild_id][PWNptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[PWN_Discards_FC29_i] += bm->Discards[bm->current_box][PWNguild_id][PWNtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PWN_Discards_FC32_i] += bm->Discards[bm->current_box][PWNguild_id][PWNmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC1_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZG_Discards_FC2_i] += bm->Discards[bm->current_box][ZGguild_id][ZGjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC9_i] += bm->Discards[bm->current_box][ZGguild_id][ZGseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZG_Discards_FC12_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC14_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC15_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZG_Discards_FC16_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC17_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC26_i] += bm->Discards[bm->current_box][ZGguild_id][ZGptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZG_Discards_FC29_i] += bm->Discards[bm->current_box][ZGguild_id][ZGtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZG_Discards_FC32_i] += bm->Discards[bm->current_box][ZGguild_id][ZGmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[ZL_Discards_FC1_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC2_i] += bm->Discards[bm->current_box][ZLguild_id][ZLjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC3_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC4_i] += bm->Discards[bm->current_box][ZLguild_id][ZLdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC9_i] += bm->Discards[bm->current_box][ZLguild_id][ZLseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZL_Discards_FC14_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC15_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC16_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC17_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC25_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC26_i] += bm->Discards[bm->current_box][ZLguild_id][ZLptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[ZL_Discards_FC28_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[ZL_Discards_FC29_i] += bm->Discards[bm->current_box][ZLguild_id][ZLtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[ZL_Discards_FC32_i] += bm->Discards[bm->current_box][ZLguild_id][ZLmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPL_Discards_FC1_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPL_Discards_FC2_i] += bm->Discards[bm->current_box][FPL_id][FPLjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC3_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPL_Discards_FC8_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC9_i] += bm->Discards[bm->current_box][FPL_id][FPLpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPL_Discards_FC12_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC14_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC15_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC17_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC18_i] += bm->Discards[bm->current_box][FPL_id][FPLdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC25_i] += bm->Discards[bm->current_box][FPL_id][FPLmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPL_Discards_FC27_i] += bm->Discards[bm->current_box][FPL_id][FPLtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC1_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC2_i] += bm->Discards[bm->current_box][FPS_id][FPSjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC3_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPS_Discards_FC9_i] += bm->Discards[bm->current_box][FPS_id][FPSpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC12_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPS_Discards_FC14_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC15_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC17_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC25_i] += bm->Discards[bm->current_box][FPS_id][FPSmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC26_i] += bm->Discards[bm->current_box][FPS_id][FPSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPS_Discards_FC27_i] += bm->Discards[bm->current_box][FPS_id][FPStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC1_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC2_i] += bm->Discards[bm->current_box][FPO_id][FPOjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC3_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPO_Discards_FC9_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC12_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC14_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC15_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC17_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC18_i] += bm->Discards[bm->current_box][FPO_id][FPOdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC23_i] += bm->Discards[bm->current_box][FPO_id][FPOpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FPO_Discards_FC25_i] += bm->Discards[bm->current_box][FPO_id][FPOmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC26_i] += bm->Discards[bm->current_box][FPO_id][FPOptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FPO_Discards_FC27_i] += bm->Discards[bm->current_box][FPO_id][FPOtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC29_i] += bm->Discards[bm->current_box][FPO_id][FPOtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FPO_Discards_FC30_i] += bm->Discards[bm->current_box][FPO_id][FPOdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FPO_Discards_FC31_i] += bm->Discards[bm->current_box][FPO_id][FPOnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDD_Discards_FC5_i] += bm->Discards[bm->current_box][FDD_id][FDDnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC10_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC11_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDD_Discards_FC13_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC14_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC16_i] += bm->Discards[bm->current_box][FDD_id][FDDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC17_i] += bm->Discards[bm->current_box][FDD_id][FDDmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC19_i] += bm->Discards[bm->current_box][FDD_id][FDDdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC26_i] += bm->Discards[bm->current_box][FDD_id][FDDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC29_i] += bm->Discards[bm->current_box][FDD_id][FDDtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDD_Discards_FC30_i] += bm->Discards[bm->current_box][FDD_id][FDDdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDD_Discards_FC31_i] += bm->Discards[bm->current_box][FDD_id][FDDnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC1_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC5_i] += bm->Discards[bm->current_box][FDS_id][FDSnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC6_i] += bm->Discards[bm->current_box][FDS_id][FDSnet3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDS_Discards_FC10_i] += bm->Discards[bm->current_box][FDS_id][FDStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC11_i] += bm->Discards[bm->current_box][FDS_id][FDStrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC12_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC13_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC14_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC15_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC16_i] += bm->Discards[bm->current_box][FDS_id][FDStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC17_i] += bm->Discards[bm->current_box][FDS_id][FDSmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC18_i] += bm->Discards[bm->current_box][FDS_id][FDSdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC19_i] += bm->Discards[bm->current_box][FDS_id][FDSline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC20_i] += bm->Discards[bm->current_box][FDS_id][FDSline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC23_i] += bm->Discards[bm->current_box][FDS_id][FDSpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC26_i] += bm->Discards[bm->current_box][FDS_id][FDSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDS_Discards_FC29_i] += bm->Discards[bm->current_box][FDS_id][FDStrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC30_i] += bm->Discards[bm->current_box][FDS_id][FDSline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDS_Discards_FC31_i] += bm->Discards[bm->current_box][FDS_id][FDSnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDS_Discards_FC32_i] += bm->Discards[bm->current_box][FDS_id][FDSmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDB_Discards_FC1_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC3_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDB_Discards_FC13_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC14_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC15_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC16_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC17_i] += bm->Discards[bm->current_box][FDB_id][FDBmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC18_i] += bm->Discards[bm->current_box][FDB_id][FDBdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC20_i] += bm->Discards[bm->current_box][FDB_id][FDBdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC23_i] += bm->Discards[bm->current_box][FDB_id][FDBpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC25_i] +=bm->Discards[bm->current_box][FDB_id][FDBmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC26_i] += bm->Discards[bm->current_box][FDB_id][FDBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC27_i] += bm->Discards[bm->current_box][FDB_id][FDBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDB_Discards_FC29_i] += bm->Discards[bm->current_box][FDB_id][FDBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDB_Discards_FC30_i] += bm->Discards[bm->current_box][FDB_id][FDBdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDB_Discards_FC31_i] += bm->Discards[bm->current_box][FDB_id][FDBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDB_Discards_FC32_i] += bm->Discards[bm->current_box][FDB_id][FDBmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDC_Discards_FC4_i] += bm->Discards[bm->current_box][FDC_id][FDCdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC5_i] += bm->Discards[bm->current_box][FDC_id][FDCnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC10_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC11_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDC_Discards_FC13_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC14_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC15_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC16_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC19_i] += bm->Discards[bm->current_box][FDC_id][FDCdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC26_i] += bm->Discards[bm->current_box][FDC_id][FDCptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC27_i] += bm->Discards[bm->current_box][FDC_id][FDCtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDC_Discards_FC29_i] += bm->Discards[bm->current_box][FDC_id][FDCtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDC_Discards_FC32_i] += bm->Discards[bm->current_box][FDC_id][FDCmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDO_Discards_FC5_i] += bm->Discards[bm->current_box][FDO_id][FDOnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Discards_FC14_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Discards_FC16_i] += bm->Discards[bm->current_box][FDO_id][FDOtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDO_Discards_FC26_i] += bm->Discards[bm->current_box][FDO_id][FDOptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDO_Discards_FC29_i] += bm->Discards[bm->current_box][FDO_id][FDOtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC1_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDE_Discards_FC3_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC9_i] += bm->Discards[bm->current_box][FDE_id][FDEseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC14_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC15_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDE_Discards_FC17_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC18_i] += bm->Discards[bm->current_box][FDE_id][FDEdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC25_i] += bm->Discards[bm->current_box][FDE_id][FDEmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC26_i] += bm->Discards[bm->current_box][FDE_id][FDEptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC27_i] += bm->Discards[bm->current_box][FDE_id][FDEtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDE_Discards_FC29_i] += bm->Discards[bm->current_box][FDE_id][FDEtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC30_i] += bm->Discards[bm->current_box][FDE_id][FDEline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDE_Discards_FC31_i] += bm->Discards[bm->current_box][FDE_id][FDEnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDE_Discards_FC32_i] += bm->Discards[bm->current_box][FDE_id][FDEmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDF_Discards_FC4_i] += bm->Discards[bm->current_box][FDF_id][FDFdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC5_i] += bm->Discards[bm->current_box][FDF_id][FDFnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC6_i] += bm->Discards[bm->current_box][FDF_id][FDFnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDF_Discards_FC10_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDF_Discards_FC11_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC13_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC14_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC15_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC16_i] += bm->Discards[bm->current_box][FDF_id][FDFtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC19_i] += bm->Discards[bm->current_box][FDF_id][FDFline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDF_Discards_FC20_i] += bm->Discards[bm->current_box][FDF_id][FDFline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC26_i] += bm->Discards[bm->current_box][FDF_id][FDFptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDF_Discards_FC29_i] += bm->Discards[bm->current_box][FDF_id][FDFtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC30_i] += bm->Discards[bm->current_box][FDF_id][FDFline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDF_Discards_FC32_i] += bm->Discards[bm->current_box][FDF_id][FDFmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDM_Discards_FC10_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDM_Discards_FC14_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDM_Discards_FC15_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC16_i] += bm->Discards[bm->current_box][FDM_id][FDMtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC18_i] += bm->Discards[bm->current_box][FDM_id][FDMdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC23_i] += bm->Discards[bm->current_box][FDM_id][FDMpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDM_Discards_FC29_i] += bm->Discards[bm->current_box][FDM_id][FDMtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDM_Discards_FC30_i] += bm->Discards[bm->current_box][FDM_id][FDMdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDM_Discards_FC31_i] += bm->Discards[bm->current_box][FDM_id][FDMnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FDP_Discards_FC1_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDP_Discards_FC6_i] += bm->Discards[bm->current_box][FDP_id][FDPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC10_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDP_Discards_FC11_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDP_Discards_FC14_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDP_Discards_FC15_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC16_i] += bm->Discards[bm->current_box][FDP_id][FDPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC17_i] += bm->Discards[bm->current_box][FDP_id][FDPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC20_i] += bm->Discards[bm->current_box][FDP_id][FDPline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FDP_Discards_FC23_i] += bm->Discards[bm->current_box][FDP_id][FDPpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC26_i] += bm->Discards[bm->current_box][FDP_id][FDPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FDP_Discards_FC29_i] += bm->Discards[bm->current_box][FDP_id][FDPtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FDP_Discards_FC30_i] += bm->Discards[bm->current_box][FDP_id][FDPline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC1_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC3_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC9_i] += bm->Discards[bm->current_box][FMM_id][FMMseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FMM_Discards_FC10_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC11_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC13_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Discards_FC14_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC16_i] += bm->Discards[bm->current_box][FMM_id][FMMtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Discards_FC17_i] += bm->Discards[bm->current_box][FMM_id][FMMmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMM_Discards_FC26_i] += bm->Discards[bm->current_box][FMM_id][FMMptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMM_Discards_FC29_i] += bm->Discards[bm->current_box][FMM_id][FMMtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FMN_Discards_FC1_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC10_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC11_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FMN_Discards_FC14_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC15_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Discards_FC16_i] += bm->Discards[bm->current_box][FMN_id][FMNtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Discards_FC17_i] += bm->Discards[bm->current_box][FMN_id][FMNmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC20_i] += bm->Discards[bm->current_box][FMN_id][FMNline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC26_i] += bm->Discards[bm->current_box][FMN_id][FMNptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FMN_Discards_FC29_i] += bm->Discards[bm->current_box][FMN_id][FMNtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FMN_Discards_FC30_i] += bm->Discards[bm->current_box][FMN_id][FMNline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FBP_Discards_FC1_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FBP_Discards_FC3_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FBP_Discards_FC5_i] += bm->Discards[bm->current_box][FBP_id][FBPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC9_i] += bm->Discards[bm->current_box][FBP_id][FBPpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FBP_Discards_FC13_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC14_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC16_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC17_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC25_i] += bm->Discards[bm->current_box][FBP_id][FBPmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC26_i] += bm->Discards[bm->current_box][FBP_id][FBPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FBP_Discards_FC27_i] += bm->Discards[bm->current_box][FBP_id][FBPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVO_Discards_FC3_i] += bm->Discards[bm->current_box][FVO_id][FVOmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVO_Discards_FC5_i] += bm->Discards[bm->current_box][FVO_id][FVOnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVO_Discards_FC6_i] += bm->Discards[bm->current_box][FVO_id][FVOnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Discards_FC7_i] += bm->Discards[bm->current_box][FVO_id][FVOpline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVO_Discards_FC8_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVO_Discards_FC12_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVO_Discards_FC14_i] += bm->Discards[bm->current_box][FVO_id][FVOtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVO_Discards_FC23_i] += bm->Discards[bm->current_box][FVO_id][FVOpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVO_Discards_FC29_i] += bm->Discards[bm->current_box][FVO_id][FVOtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVO_Discards_FC31_i] += bm->Discards[bm->current_box][FVO_id][FVOnet3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVD_Discards_FC5_i] += bm->Discards[bm->current_box][FVD_id][FVDnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC13_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC14_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVD_Discards_FC15_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC16_i] += bm->Discards[bm->current_box][FVD_id][FVDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC17_i] += bm->Discards[bm->current_box][FVD_id][FVDmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVD_Discards_FC19_i] += bm->Discards[bm->current_box][FVD_id][FVDdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVD_Discards_FC20_i] += bm->Discards[bm->current_box][FVD_id][FVDdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC26_i] += bm->Discards[bm->current_box][FVD_id][FVDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC29_i] += bm->Discards[bm->current_box][FVD_id][FVDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVD_Discards_FC30_i] += bm->Discards[bm->current_box][FVD_id][FVDdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVD_Discards_FC32_i] += bm->Discards[bm->current_box][FVD_id][FVDmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVV_Discards_FC13_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC14_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVV_Discards_FC15_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC16_i] += bm->Discards[bm->current_box][FVV_id][FVVtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC19_i] += bm->Discards[bm->current_box][FVV_id][FVVdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVV_Discards_FC20_i] += bm->Discards[bm->current_box][FVV_id][FVVdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVV_Discards_FC26_i] += bm->Discards[bm->current_box][FVV_id][FVVptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC3_i] += bm->Discards[bm->current_box][FVS_id][FVSmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVS_Discards_FC6_i] += bm->Discards[bm->current_box][FVS_id][FVSnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVS_Discards_FC9_i] += bm->Discards[bm->current_box][FVS_id][FVSseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVS_Discards_FC11_i] += bm->Discards[bm->current_box][FVS_id][FVStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVS_Discards_FC14_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVS_Discards_FC15_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC16_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC18_i] += bm->Discards[bm->current_box][FVS_id][FVSdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC20_i] += bm->Discards[bm->current_box][FVS_id][FVSdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVS_Discards_FC23_i] += bm->Discards[bm->current_box][FVS_id][FVSpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC26_i] += bm->Discards[bm->current_box][FVS_id][FVSptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC27_i] += bm->Discards[bm->current_box][FVS_id][FVStrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC29_i] += bm->Discards[bm->current_box][FVS_id][FVStrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVS_Discards_FC30_i] += bm->Discards[bm->current_box][FVS_id][FVSdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVS_Discards_FC31_i] += bm->Discards[bm->current_box][FVS_id][FVSnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVB_Discards_FC1_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC2_i] += bm->Discards[bm->current_box][FVB_id][FVBjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC3_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVB_Discards_FC4_i] += bm->Discards[bm->current_box][FVB_id][FVBdredge_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC5_i] += bm->Discards[bm->current_box][FVB_id][FVBnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVB_Discards_FC8_i] += bm->Discards[bm->current_box][FVB_id][FVBseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC9_i] += bm->Discards[bm->current_box][FVB_id][FVBseine3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC12_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC13_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC14_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC15_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC16_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC17_i] += bm->Discards[bm->current_box][FVB_id][FVBmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC19_i] += bm->Discards[bm->current_box][FVB_id][FVBline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC20_i] += bm->Discards[bm->current_box][FVB_id][FVBline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVB_Discards_FC23_i] += bm->Discards[bm->current_box][FVB_id][FVBseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVB_Discards_FC26_i] += bm->Discards[bm->current_box][FVB_id][FVBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC27_i] += bm->Discards[bm->current_box][FVB_id][FVBtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVB_Discards_FC29_i] += bm->Discards[bm->current_box][FVB_id][FVBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVB_Discards_FC31_i] += bm->Discards[bm->current_box][FVB_id][FVBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVT_Discards_FC3_i] += bm->Discards[bm->current_box][FVT_id][FVTmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVT_Discards_FC5_i] += bm->Discards[bm->current_box][FVT_id][FVTnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Discards_FC7_i] += bm->Discards[bm->current_box][FVT_id][FVTpline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[FVT_Discards_FC8_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVT_Discards_FC12_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVT_Discards_FC19_i] += bm->Discards[bm->current_box][FVT_id][FVTdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[FVT_Discards_FC23_i] += bm->Discards[bm->current_box][FVT_id][FVTpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[FVT_Discards_FC27_i] += bm->Discards[bm->current_box][FVT_id][FVTtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[FVT_Discards_FC29_i] += bm->Discards[bm->current_box][FVT_id][FVTtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PIN_Discards_FC3_i] += bm->Discards[bm->current_box][PIN_id][PINmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PIN_Discards_FC5_i] += bm->Discards[bm->current_box][PIN_id][PINnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC13_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC14_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC15_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[PIN_Discards_FC24_i] += bm->Discards[bm->current_box][PIN_id][PINcull_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[PIN_Discards_FC26_i] += bm->Discards[bm->current_box][PIN_id][PINptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[PIN_Discards_FC27_i] += bm->Discards[bm->current_box][PIN_id][PINtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC3_i] += bm->Discards[bm->current_box][SB_id][SBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SB_Discards_FC5_i] += bm->Discards[bm->current_box][SB_id][SBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SB_Discards_FC7_i] += bm->Discards[bm->current_box][SB_id][SBline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SB_Discards_FC8_i] += bm->Discards[bm->current_box][SB_id][SBseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SB_Discards_FC12_i] += bm->Discards[bm->current_box][SB_id][SBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SB_Discards_FC19_i] += bm->Discards[bm->current_box][SB_id][SBline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC20_i] += bm->Discards[bm->current_box][SB_id][SBline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC21_i] += bm->Discards[bm->current_box][SB_id][SBline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC23_i] += bm->Discards[bm->current_box][SB_id][SBseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SB_Discards_FC27_i] += bm->Discards[bm->current_box][SB_id][SBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SB_Discards_FC29_i] += bm->Discards[bm->current_box][SB_id][SBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SB_Discards_FC30_i] += bm->Discards[bm->current_box][SB_id][SBline5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC1_i] += bm->Discards[bm->current_box][SP_id][SPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SP_Discards_FC2_i] += bm->Discards[bm->current_box][SP_id][SPjig_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC3_i] += bm->Discards[bm->current_box][SP_id][SPmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC5_i] += bm->Discards[bm->current_box][SP_id][SPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC6_i] += bm->Discards[bm->current_box][SP_id][SPnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SP_Discards_FC8_i] += bm->Discards[bm->current_box][SP_id][SPseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SP_Discards_FC9_i] += bm->Discards[bm->current_box][SP_id][SPseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC12_i] += bm->Discards[bm->current_box][SP_id][SPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SP_Discards_FC16_i] += bm->Discards[bm->current_box][SP_id][SPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC17_i] += bm->Discards[bm->current_box][SP_id][SPmidwc3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC23_i] += bm->Discards[bm->current_box][SP_id][SPseine3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC27_i] += bm->Discards[bm->current_box][SP_id][SPtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SP_Discards_FC29_i] += bm->Discards[bm->current_box][SP_id][SPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SP_Discards_FC31_i] += bm->Discards[bm->current_box][SP_id][SPnet3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC3_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHB_Discards_FC5_i] += bm->Discards[bm->current_box][SHB_id][SHBnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHB_Discards_FC6_i] += bm->Discards[bm->current_box][SHB_id][SHBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC10_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHB_Discards_FC11_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC13_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC14_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC15_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC16_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC17_i] += bm->Discards[bm->current_box][SHB_id][SHBmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC18_i] += bm->Discards[bm->current_box][SHB_id][SHBdseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC19_i] += bm->Discards[bm->current_box][SHB_id][SHBdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC20_i] += bm->Discards[bm->current_box][SHB_id][SHBdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC21_i] += bm->Discards[bm->current_box][SHB_id][SHBdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC26_i] += bm->Discards[bm->current_box][SHB_id][SHBptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC27_i] += bm->Discards[bm->current_box][SHB_id][SHBtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHB_Discards_FC29_i] += bm->Discards[bm->current_box][SHB_id][SHBtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHB_Discards_FC30_i] += bm->Discards[bm->current_box][SHB_id][SHBdline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC5_i] += bm->Discards[bm->current_box][SHD_id][SHDnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHD_Discards_FC6_i] += bm->Discards[bm->current_box][SHD_id][SHDnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC7_i] += bm->Discards[bm->current_box][SHD_id][SHDpline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHD_Discards_FC8_i] += bm->Discards[bm->current_box][SHD_id][SHDseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHD_Discards_FC12_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC14_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHD_Discards_FC15_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC16_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC19_i] += bm->Discards[bm->current_box][SHD_id][SHDdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC20_i] += bm->Discards[bm->current_box][SHD_id][SHDdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC21_i] += bm->Discards[bm->current_box][SHD_id][SHDdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHD_Discards_FC26_i] += bm->Discards[bm->current_box][SHD_id][SHDptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC27_i] += bm->Discards[bm->current_box][SHD_id][SHDtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHD_Discards_FC29_i] += bm->Discards[bm->current_box][SHD_id][SHDtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHD_Discards_FC30_i] += bm->Discards[bm->current_box][SHD_id][SHDdline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC5_i] += bm->Discards[bm->current_box][SHC_id][SHCnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHC_Discards_FC6_i] += bm->Discards[bm->current_box][SHC_id][SHCnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC12_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC14_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHC_Discards_FC15_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC16_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC19_i] += bm->Discards[bm->current_box][SHC_id][SHCdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC21_i] += bm->Discards[bm->current_box][SHC_id][SHCdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHC_Discards_FC27_i] += bm->Discards[bm->current_box][SHC_id][SHCtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHC_Discards_FC30_i] += bm->Discards[bm->current_box][SHC_id][SHCdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC3_i] += bm->Discards[bm->current_box][SHP_id][SHPmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHP_Discards_FC5_i] += bm->Discards[bm->current_box][SHP_id][SHPnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHP_Discards_FC6_i] += bm->Discards[bm->current_box][SHP_id][SHPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC7_i] += bm->Discards[bm->current_box][SHP_id][SHPline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SHP_Discards_FC12_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC19_i] += bm->Discards[bm->current_box][SHP_id][SHPline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHP_Discards_FC21_i] += bm->Discards[bm->current_box][SHP_id][SHPline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHP_Discards_FC23_i] += bm->Discards[bm->current_box][SHP_id][SHPseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHP_Discards_FC26_i] += bm->Discards[bm->current_box][SHP_id][SHPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHP_Discards_FC27_i] += bm->Discards[bm->current_box][SHP_id][SHPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC1_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC6_i] += bm->Discards[bm->current_box][SHR_id][SHRnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC14_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC15_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC16_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC17_i] += bm->Discards[bm->current_box][SHR_id][SHRmidwc2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC20_i] += bm->Discards[bm->current_box][SHR_id][SHRline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC21_i] += bm->Discards[bm->current_box][SHR_id][SHRline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC23_i] += bm->Discards[bm->current_box][SHR_id][SHRseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SHR_Discards_FC27_i] += bm->Discards[bm->current_box][SHR_id][SHRtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SHR_Discards_FC29_i] += bm->Discards[bm->current_box][SHR_id][SHRtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC31_i] += bm->Discards[bm->current_box][SHR_id][SHRnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SHR_Discards_FC32_i] += bm->Discards[bm->current_box][SHR_id][SHRmow_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SSK_Discards_FC5_i] +=  bm->Discards[bm->current_box][SSK_id][SSKnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SSK_Discards_FC6_i] += bm->Discards[bm->current_box][SSK_id][SSKnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[SSK_Discards_FC10_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[SSK_Discards_FC11_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC12_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC13_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl5_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC14_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC15_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC16_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl6_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC18_i] += bm->Discards[bm->current_box][SSK_id][SSKseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC19_i] += bm->Discards[bm->current_box][SSK_id][SSKdline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC20_i] += bm->Discards[bm->current_box][SSK_id][SSKdline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC23_i] += bm->Discards[bm->current_box][SSK_id][SSKseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC26_i] += bm->Discards[bm->current_box][SSK_id][SSKptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC27_i] += bm->Discards[bm->current_box][SSK_id][SSKtrawl3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[SSK_Discards_FC29_i] += bm->Discards[bm->current_box][SSK_id][SSKtrap3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[SSK_Discards_FC30_i] += bm->Discards[bm->current_box][SSK_id][SSKdline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Discards_FC5_i] += bm->Discards[bm->current_box][WHB_id][WHBnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHB_Discards_FC6_i] += bm->Discards[bm->current_box][WHB_id][WHBnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Discards_FC7_i] += bm->Discards[bm->current_box][WHB_id][WHBline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHB_Discards_FC10_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHB_Discards_FC14_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHB_Discards_FC19_i] += bm->Discards[bm->current_box][WHB_id][WHBline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHB_Discards_FC24_i] += bm->Discards[bm->current_box][WHB_id][WHBcull_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHB_Discards_FC27_i] += bm->Discards[bm->current_box][WHB_id][WHBtrawl2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHB_Discards_FC29_i] += bm->Discards[bm->current_box][WHB_id][WHBtrap2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHT_Discards_FC5_i] += bm->Discards[bm->current_box][WHT_id][WHTnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHT_Discards_FC6_i] += bm->Discards[bm->current_box][WHT_id][WHTnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Discards_FC8_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Discards_FC9_i] += bm->Discards[bm->current_box][WHT_id][WHTpseine_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[WHT_Discards_FC24_i] += bm->Discards[bm->current_box][WHT_id][WHTcull_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHT_Discards_FC26_i] += bm->Discards[bm->current_box][WHT_id][WHTptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHT_Discards_FC29_i] += bm->Discards[bm->current_box][WHT_id][WHTtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WHS_Discards_FC5_i] += bm->Discards[bm->current_box][WHS_id][WHSnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WHS_Discards_FC6_i] += bm->Discards[bm->current_box][WHS_id][WHSnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WHS_Discards_FC29_i] += bm->Discards[bm->current_box][WHS_id][WHStrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WDG_Discards_FC5_i] += bm->Discards[bm->current_box][WDG_id][WDGnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[WDG_Discards_FC6_i] += bm->Discards[bm->current_box][WDG_id][WDGnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[WDG_Discards_FC10_i] += bm->Discards[bm->current_box][WDG_id][WDGtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[WDG_Discards_FC26_i] += bm->Discards[bm->current_box][WDG_id][WDGptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[REP_Discards_FC5_i] += bm->Discards[bm->current_box][REP_id][REPnet_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[REP_Discards_FC6_i] += bm->Discards[bm->current_box][REP_id][REPnet2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;    
            em->localFish[REP_Discards_FC15_i] += bm->Discards[bm->current_box][REP_id][REPtrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC19_i] += bm->Discards[bm->current_box][REP_id][REPline4_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC20_i] += bm->Discards[bm->current_box][REP_id][REPline3_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC21_i] += bm->Discards[bm->current_box][REP_id][REPline2_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;  
            em->localFish[REP_Discards_FC26_i] += bm->Discards[bm->current_box][REP_id][REPptrawl_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[REP_Discards_FC29_i] += bm->Discards[bm->current_box][REP_id][REPtrap_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   
            em->localFish[REP_Discards_FC30_i] += bm->Discards[bm->current_box][REP_id][REPline_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;   

            /* Recreational Catches */
            em->localFish[Tot_CEP_RecCatch_i] += bm->RecCatch[bm->current_box][CEPguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PWN_RecCatch_i] += bm->RecCatch[bm->current_box][PWNguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZG_RecCatch_i] += bm->RecCatch[bm->current_box][ZGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZL_RecCatch_i] += bm->RecCatch[bm->current_box][ZLguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPL_RecCatch_i] += bm->RecCatch[bm->current_box][FPL_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPS_RecCatch_i] += bm->RecCatch[bm->current_box][FPS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPO_RecCatch_i] += bm->RecCatch[bm->current_box][FPO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVD_RecCatch_i] += bm->RecCatch[bm->current_box][FVD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVV_RecCatch_i] += bm->RecCatch[bm->current_box][FVV_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVS_RecCatch_i] += bm->RecCatch[bm->current_box][FVS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVB_RecCatch_i] += bm->RecCatch[bm->current_box][FVB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVT_RecCatch_i] += bm->RecCatch[bm->current_box][FVT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVO_RecCatch_i] += bm->RecCatch[bm->current_box][FVO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMM_RecCatch_i] += bm->RecCatch[bm->current_box][FMM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMN_RecCatch_i] += bm->RecCatch[bm->current_box][FMN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FBP_RecCatch_i] += bm->RecCatch[bm->current_box][FBP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDD_RecCatch_i] += bm->RecCatch[bm->current_box][FDD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDS_RecCatch_i] += bm->RecCatch[bm->current_box][FDS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDB_RecCatch_i] += bm->RecCatch[bm->current_box][FDB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDC_RecCatch_i] += bm->RecCatch[bm->current_box][FDC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDE_RecCatch_i] += bm->RecCatch[bm->current_box][FDE_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDF_RecCatch_i] += bm->RecCatch[bm->current_box][FDF_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDM_RecCatch_i] += bm->RecCatch[bm->current_box][FDM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDO_RecCatch_i] += bm->RecCatch[bm->current_box][FDO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDP_RecCatch_i] += bm->RecCatch[bm->current_box][FDP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHB_RecCatch_i] += bm->RecCatch[bm->current_box][SHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHD_RecCatch_i] += bm->RecCatch[bm->current_box][SHD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHC_RecCatch_i] += bm->RecCatch[bm->current_box][SHC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHP_RecCatch_i] += bm->RecCatch[bm->current_box][SHP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHR_RecCatch_i] += bm->RecCatch[bm->current_box][SHR_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SSK_RecCatch_i] += bm->RecCatch[bm->current_box][SSK_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SB_RecCatch_i] += bm->RecCatch[bm->current_box][SB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SP_RecCatch_i] += bm->RecCatch[bm->current_box][SP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_REP_RecCatch_i] += bm->RecCatch[bm->current_box][REP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PIN_RecCatch_i] += bm->RecCatch[bm->current_box][PIN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WDG_RecCatch_i] += bm->RecCatch[bm->current_box][WDG_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHB_RecCatch_i] += bm->RecCatch[bm->current_box][WHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHT_RecCatch_i] += bm->RecCatch[bm->current_box][WHT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHS_RecCatch_i] += bm->RecCatch[bm->current_box][WHS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            
            /* Total Catches */
            em->localFish[Tot_CEP_Catch_i] += bm->totcatch[CEPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PWN_Catch_i] += bm->totcatch[PWNcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZL_Catch_i] += bm->totcatch[ZLcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPL_Catch_i] += bm->totcatch[FPLcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPS_Catch_i] += bm->totcatch[FPScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPO_Catch_i] += bm->totcatch[FPOcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVD_Catch_i] += bm->totcatch[FVDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVV_Catch_i] += bm->totcatch[FVVcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVS_Catch_i] += bm->totcatch[FVScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVB_Catch_i] += bm->totcatch[FVBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVT_Catch_i] += bm->totcatch[FVTcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVO_Catch_i] += bm->totcatch[FVOcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMM_Catch_i] += bm->totcatch[FMMcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FMN_Catch_i] += bm->totcatch[FMNcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FBP_Catch_i] += bm->totcatch[FBPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDD_Catch_i] += bm->totcatch[FDDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDS_Catch_i] += bm->totcatch[FDScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDB_Catch_i] += bm->totcatch[FDBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDC_Catch_i] += bm->totcatch[FDCcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDE_Catch_i] += bm->totcatch[FDEcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDF_Catch_i] += bm->totcatch[FDFcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDM_Catch_i] += bm->totcatch[FDMcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDO_Catch_i] += bm->totcatch[FDOcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FDP_Catch_i] += bm->totcatch[FDPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHB_Catch_i] += bm->totcatch[SHBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHD_Catch_i] += bm->totcatch[SHDcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHC_Catch_i] += bm->totcatch[SHCcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHP_Catch_i] += bm->totcatch[SHPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SHR_Catch_i] += bm->totcatch[SHRcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SSK_Catch_i] += bm->totcatch[SSKcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SB_Catch_i] += bm->totcatch[SBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_SP_Catch_i] += bm->totcatch[SPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_REP_Catch_i] += bm->totcatch[REPcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PIN_Catch_i] += bm->totcatch[PINcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WDG_Catch_i] += bm->totcatch[WDGcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHB_Catch_i] += bm->totcatch[WHBcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHT_Catch_i] += bm->totcatch[WHTcat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_WHS_Catch_i] += bm->totcatch[WHScat_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            
            /* Total Discards */
            em->localFish[Tot_CEP_Discards_i] += bm->totdiscards[CEPguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_PWN_Discards_i] += bm->totdiscards[PWNguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZG_Discards_i] += bm->totdiscards[ZGguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_ZL_Discards_i] += bm->totdiscards[ZLguild_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPL_Discards_i] += bm->totdiscards[FPL_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FPS_Discards_i] += bm->totdiscards[FPS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FPO_Discards_i] += bm->totdiscards[FPO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne;
            em->localFish[Tot_FVD_Discards_i] += bm->totdiscards[FVD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVV_Discards_i] += bm->totdiscards[FVV_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVS_Discards_i] += bm->totdiscards[FVS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVB_Discards_i] += bm->totdiscards[FVB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVT_Discards_i] += bm->totdiscards[FVT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FVO_Discards_i] += bm->totdiscards[FVO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FMM_Discards_i] += bm->totdiscards[FMM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FMN_Discards_i] += bm->totdiscards[FMN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FBP_Discards_i] += bm->totdiscards[FBP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDD_Discards_i] += bm->totdiscards[FDD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDS_Discards_i] += bm->totdiscards[FDS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDB_Discards_i] += bm->totdiscards[FDB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDC_Discards_i] += bm->totdiscards[FDC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDE_Discards_i] += bm->totdiscards[FDE_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDF_Discards_i] += bm->totdiscards[FDF_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDM_Discards_i] += bm->totdiscards[FDM_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDO_Discards_i] += bm->totdiscards[FDO_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_FDP_Discards_i] += bm->totdiscards[FDP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHB_Discards_i] += bm->totdiscards[SHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHD_Discards_i] += bm->totdiscards[SHD_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHC_Discards_i] += bm->totdiscards[SHC_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHP_Discards_i] += bm->totdiscards[SHP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SHR_Discards_i] += bm->totdiscards[SHR_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SSK_Discards_i] += bm->totdiscards[SSK_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SB_Discards_i] += bm->totdiscards[SB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_SP_Discards_i] += bm->totdiscards[SP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_REP_Discards_i] += bm->totdiscards[REP_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_PIN_Discards_i] += bm->totdiscards[PIN_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WDG_Discards_i] += bm->totdiscards[WDG_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WHB_Discards_i] += bm->totdiscards[WHB_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WHT_Discards_i] += bm->totdiscards[WHT_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            em->localFish[Tot_WHS_Discards_i] += bm->totdiscards[WHS_id] * sec_in_tsz * bm->X_CN * mg_2_tonne; 
            
            /* Total Effort - already per day so no need to scale by timestep size */
            em->localFish[Tot_Effort_FC1_i] += bm->Effort[bm->current_box][midwcCEP_id];
            em->localFish[Tot_Effort_FC2_i] += bm->Effort[bm->current_box][jigCEP_id];
            em->localFish[Tot_Effort_FC3_i] += bm->Effort[bm->current_box][midwcFP_id];
            em->localFish[Tot_Effort_FC4_i] += bm->Effort[bm->current_box][dredgeBFS_id];
            em->localFish[Tot_Effort_FC5_i] += bm->Effort[bm->current_box][netFD_id];
            em->localFish[Tot_Effort_FC6_i] += bm->Effort[bm->current_box][netSH_id];
            em->localFish[Tot_Effort_FC7_i] += bm->Effort[bm->current_box][plineFVO_id];
            em->localFish[Tot_Effort_FC8_i] += bm->Effort[bm->current_box][pseineFVO_id];
            em->localFish[Tot_Effort_FC9_i] += bm->Effort[bm->current_box][pseineFP_id];
            em->localFish[Tot_Effort_FC10_i] += bm->Effort[bm->current_box][trapBMS_id];
            em->localFish[Tot_Effort_FC11_i] += bm->Effort[bm->current_box][trapFD_id];
            em->localFish[Tot_Effort_FC12_i] += bm->Effort[bm->current_box][dtrawlBMS_id];
            em->localFish[Tot_Effort_FC13_i] += bm->Effort[bm->current_box][dtrawlCEP_id];
            em->localFish[Tot_Effort_FC14_i] += bm->Effort[bm->current_box][dtrawlFD_id];
            em->localFish[Tot_Effort_FC15_i] += bm->Effort[bm->current_box][dtrawlFDB_id];
            em->localFish[Tot_Effort_FC16_i] += bm->Effort[bm->current_box][dtrawlFDO_id];
            em->localFish[Tot_Effort_FC17_i] += bm->Effort[bm->current_box][midwcFD_id];
            em->localFish[Tot_Effort_FC18_i] += bm->Effort[bm->current_box][dseineFDB_id];
            em->localFish[Tot_Effort_FC19_i] += bm->Effort[bm->current_box][dlineFD_id];
            em->localFish[Tot_Effort_FC20_i] += bm->Effort[bm->current_box][dlineFVS_id];
            em->localFish[Tot_Effort_FC21_i] += bm->Effort[bm->current_box][dlineSH_id];
            em->localFish[Tot_Effort_FC22_i] += bm->Effort[bm->current_box][diveBG_id];
            em->localFish[Tot_Effort_FC23_i] += bm->Effort[bm->current_box][pseineFVS_id];
            em->localFish[Tot_Effort_FC24_i] += bm->Effort[bm->current_box][cullPIN_id];
            em->localFish[Tot_Effort_FC25_i] += bm->Effort[bm->current_box][midwcPWN_id];
            em->localFish[Tot_Effort_FC26_i] += bm->Effort[bm->current_box][ptrawlPWN_id];
            em->localFish[Tot_Effort_FC27_i] += bm->Effort[bm->current_box][dtrawlFBP_id];
            em->localFish[Tot_Effort_FC28_i] += bm->Effort[bm->current_box][midwcZL_id];
            em->localFish[Tot_Effort_FC29_i] += bm->Effort[bm->current_box][trapFDE_id];
            em->localFish[Tot_Effort_FC30_i] += bm->Effort[bm->current_box][dlineFDE_id];
            em->localFish[Tot_Effort_FC31_i] += bm->Effort[bm->current_box][netFDE_id];
            em->localFish[Tot_Effort_FC32_i] += bm->Effort[bm->current_box][mowMA_id];
            em->localFish[Tot_Effort_Recfish_i] += bm->Effort[bm->current_box][recfish_id];

/**
Size/age distributions for catch, discards (and bycatch)
**/
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                        em->localFish[FunctGroupArray[fgIndex].CatchTracers[cohort]] += bm->FCcaught[fgIndex][cohort] * sec_in_tsz;
                        em->localFish[FunctGroupArray[fgIndex].DiscardTracers[cohort]] += bm->FCdiscard[fgIndex][cohort] * sec_in_tsz;
                    }
                }
            }       
        }

/** 
Diagnostic variables and ecological indicators
**/
    
    
        if(bm->current_layer == (bm->boxes[bm->current_box].nz - 1)){
            /* If top layer just set global average for this box to the value for this layer */
            em->localDiag[PelDem_ratio_i] = PDratio;
            em->localDiag[PiscPlank_ratio_i] = FVFPratio;
            em->localDiag[DivCount_i] = DivHere;
        } else {
            /* Else increment the global average values */
            em->localDiag[PelDem_ratio_i] = PDratio / bm->boxes[bm->current_box].nz;
            em->localDiag[PiscPlank_ratio_i] = FVFPratio / bm->boxes[bm->current_box].nz;
            em->localDiag[PelDem_ratio_i] = PDratio / bm->boxes[bm->current_box].nz;
            if(DivHere > em->localDiag[DivCount_i])
                em->localDiag[DivCount_i] = DivHere;
        }

        /* Save growth and grazing values */
     
        em->DiagFlux[FunctGroupArray[ZGguild_id].prodnTracers[0]] = ZGgrowth;
        em->DiagFlux[FunctGroupArray[ZLguild_id].prodnTracers[0]] = ZLgrowth;
        em->DiagFlux[FunctGroupArray[ZSguild_id].prodnTracers[0]] = ZSgrowth;
        em->DiagFlux[FunctGroupArray[CEPguild_id].prodnTracers[0]]= jCEPgrowth + aCEPgrowth;
        em->DiagFlux[FunctGroupArray[PWNguild_id].prodnTracers[0]] = jPWNgrowth + aPWNgrowth;
        
        em->DiagFlux[FunctGroupArray[ZSguild_id].GrazingTracers[0]] = ZSgrazeTot;
        em->DiagFlux[FunctGroupArray[ZLguild_id].GrazingTracers[0]] = ZLgrazeTot;
        em->DiagFlux[FunctGroupArray[ZGguild_id].GrazingTracers[0]] = ZGgrazeTot;
        em->DiagFlux[FunctGroupArray[CEPguild_id].GrazingTracers[0]]= jCEPgrazeTot + aCEPgrazeTot;
        em->DiagFlux[FunctGroupArray[PWNguild_id].GrazingTracers[0]] = jPWNgrazeTot + aPWNgrazeTot;
        
        /* For bottom water column layer save this info in EpibenthicBox() */
        if(bm->current_layer){
        
            for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
                if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
                    for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                       
                        em->DiagFlux[FunctGroupArray[fgIndex].EatTracers[cohort]] = VERTgrazeLive[fgIndex][cohort];
                        em->DiagFlux[FunctGroupArray[fgIndex].GrowthTracers[cohort]] = VERTgrow[fgIndex][cohort][SN_id] + VERTgrow[fgIndex][cohort][RN_id];

                    }
                }
            }
        }

        for(guild=0; guild<bm->K_num_vert_sp; guild++){
            /* For use in pseudo F estimate */
            fished_chrt = (int)(bm->SP_prms[guild][Age95pcntV_id]);
            if(fished_chrt < (bm->K_num_cohorts/2))
                fished_chrt = (bm->K_num_cohorts/2);        
            bm->calcFnum[guild][expect_id] += VERTdead[guild][fished_chrt] - bm->VERT_PREYeaten[guild][fished_chrt] * sec_in_tsz;

            /* For use in pseudo M estimate */
            bm->calcMnum[guild][expect_id] += bm->VERT_PREYeaten[guild][fished_chrt] * sec_in_tsz;
        }
    }
    
    em->DiagFlux[FunctGroupArray[PLguild_id].prodnTracers[0]] = PLgrowth;
  
    em->DiagFlux[FunctGroupArray[PSguild_id].prodnTracers[0]]  = PSgrowth;
    em->DiagFlux[FunctGroupArray[MBguild_id].prodnTracers[0]] = MBgrowth;

    em->DiagFlux[FunctGroupArray[DFguild_id].prodnTracers[0]]= DFgrowth;
    em->DiagFlux[FunctGroupArray[DFguild_id].GrazingTracers[0]] = DFphagotroph;
    
    em->DiagFlux[FunctGroupArray[PBguild_id].prodnTracers[0]] = PBgrowth;
    em->DiagFlux[FunctGroupArray[PBguild_id].GrazingTracers[0]] = PBuptakeDL + PBuptakeDR;

    em->DiagFlux[FunctGroupArray[ZMguild_id].prodnTracers[0]] = ZMgrowth;
    em->DiagFlux[FunctGroupArray[ZMguild_id].GrazingTracers[0]] = ZMgrazeTot; 


/* Temperature */
   em->localTracer[Temp_i] = H2Otemp;

/* Chl_a  */
   em->localTracer[Chl_a_i] = (chl_PL + chl_PS + chl_MB + chl_DF)/X_CHLN;

/* Recyc_N */
    em->DiagFlux[Recyc_N_i] = ZMreleaseNH + ZSreleaseNH + RecycledNHglobal + 
        DLremin + DRremin + DONremin + PBreleaseNH;
    
/* MPB_PProd */
    em->DiagFlux[Don_Prod_i] = DLsolDON + DRsolDON - DONremin + PBprodnDON;
    em->TracerFlux[Nitrification_i] = PBnitrif;


/* check diagnostics */
    if(bm->which_check < not_tracking_flux){
        if(it_count == 1){
           em->localTracer[DiagNGain_i] = bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
           em->localTracer[DiagNLoss_i] = bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
           em->localTracer[DiagNFlux_i] = (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;

        } else {
           em->localTracer[DiagNGain_i] += bm->DebugFluxInfo[bm->which_check][gain_id] * dtsz;
           em->localTracer[DiagNLoss_i] += bm->DebugFluxInfo[bm->which_check][loss_id] * dtsz;
           em->localTracer[DiagNFlux_i] += (bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) * dtsz;
        }
    }

    if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt >= bm->checkstart) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))))
        Call_Diagnostics(bm,wc_id,llogfp,0);

    if(bm->checkbiom && bm->current_box == bm->checkbox)
        TotalAbundance(bm, bm->dt, 1, llogfp);

/* test flux balance */

    wcFlux = 0;
    wcFlux1 = 0;
    wcFlux2 = 0;
    wcFlux3 = 0;
    wcFishing = 0;
    if (bm->ecotest > 1) {
       wcFlux1 = em->TracerFlux[Diatom_N_i] + em->TracerFlux[PicoPhytopl_N_i] + em->TracerFlux[MicroPB_N_i]
        + em->TracerFlux[DinoFlag_N_i] + em->TracerFlux[MicroZoo_N_i] + em->TracerFlux[Pelag_Bact_N_i] 
        + em->TracerFlux[NH3_i] + em->TracerFlux[NO3_i] + em->TracerFlux[Lab_Det_N_i] 
        + em->TracerFlux[Ref_Det_N_i] + em->TracerFlux[DON_i] + em->TracerFlux[Carrion_N_i];

       if( it_count == 1 ){
           wcFlux2global = 0.0;
           wcFlux2 = 0.0;

           for(guild=0; guild<bm->K_num_vert_sp; guild++){
                for(kij=0; kij<ncohorts; kij++){
                    wcFlux2 += (VERTgrow[guild][kij][SN_id] + VERTgrow[guild][kij][RN_id])*VERTinfo[guild][kij][DEN_id] / bm->cell_vol
                   + (VERTdead[guild][kij] + bm->VERT_PREYeaten[guild][kij])*(VERTinfo[guild][kij][SN_id] + VERTinfo[guild][kij][RN_id]) / bm->cell_vol;
                }
           }

            wcFlux3 = em->TracerFlux[Gelat_Zoo_N_i] + em->TracerFlux[Carniv_Zoo_N_i]
                + em->TracerFlux[Zoo_N_i] + em->TracerFlux[Cephalopod_N1_i] + em->TracerFlux[Cephalopod_N2_i]
                + em->TracerFlux[Prawn_N1_i] + em->TracerFlux[Prawn_N2_i]; 
            wcFlux2global = wcFlux2;
            wcFlux3global = wcFlux3;

            /* Amount removed from the system by fishing */
            wcFishing = 0;
            for(guild=0; guild<bm->K_num_impacted_sp; guild++){
                /* Skip over those done in EpibenthicBox() */
                if(((guild >= BFSguild_id) && (guild < PWNguild_id)) || ((guild >= BDguild_id) && (guild < ZGguild_id)))
                    continue;

                guildcat = bm->SPtoCATid[guild];
                for(nf=0; nf<bm->K_num_fisheries; nf++){
                    if(nf != recfish_id){
                        wcFishing += bm->Catch[bm->current_box][guildcat][nf][bm->current_layer] / (bm->cell_vol + small);
                    } else {
                        wcFishing += bm->RecCatch[bm->current_box][guild] / (bm->cell_vol + small);
                    }
                }
            }
            wcFishingGlobal = wcFishing;

       } else {
           wcFlux2 = wcFlux2global;
           wcFlux3 = wcFlux3global;
           wcFishing = wcFishingGlobal;
       }
        
       wcFlux = wcFlux1 + wcFlux2 + wcFlux3 - wcFishing;
       
       if (fabs(wcFlux) > Flux_tol){
            /* Figure out the culprit */
            MaxFluxCheck(bm, em->TracerFlux, 0, 0, 1, &max_flux_id, &flux_model_id, bm->K_num_cohorts);
            if(flux_model_id > 0){
                switch(flux_model_id){
                case 1:
                    fprintf(llogfp,"biggest watercolumn flux was em->TracerFlux[%d] = %e\n", max_flux_id, em->TracerFlux[max_flux_id]);
                    break;
                case 2:
                    fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");
                    break;
                case 3:
                    fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");
                    break;
                case 4: 
                    fprintf(llogfp,"biggest flux is due to the growth of id num %d\n", -max_flux_id);
                    break;
                case 5:
                    fprintf(llogfp,"biggest flux is due to the death of id num %d\n", -max_flux_id);
                    break;
                case 6:
                    fprintf(llogfp,"biggest flux is due to the preying on id num %d\n", -max_flux_id);
                    break;
                default:
                    quit("No such flux_model defined - how did it get here in the WaterColumnBox calculations?\n");
                    break;
                }
            } else
                fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");
    
            /* Check diagnostic terms */
            if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->current_box == bm->checkbox) || (bm->dayt >= bm->checkstart)))
                Call_Diagnostics(bm,epi_id,llogfp,0);

            /* List all figures */
            PrintFlux(bm, wc_id, em->TracerFlux, 0, 0, noqnan_n_fail, wcFlux, wcFlux1, wcFlux2, wcFlux3, 
                0, 0, 0, wcFlux, wcFishing, llogfp);

            printf("\nbox: %d, layer: %d, on day: %e, wcFlux: %e (wcFlux1: %e, wcFlux2: %e, wcFlux3: %e)\n", 
                bm->current_box, bm->current_layer, bm->dayt, wcFlux, wcFlux1, wcFlux2, wcFlux3);

            Textfile_Dump(bm, llogfp);
            quit("Error on flux balance in water column cell on day: %e, in box: %d, layer: %d, wcFlux: %e\n", 
                bm->dayt, bm->current_box, bm->current_layer, wcFlux);
            
       }

       if ( verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)){
            /* List all figures */
           PrintFlux(bm, wc_id, em->TracerFlux, 0, 0, noqnanverbose, wcFlux, wcFlux1, wcFlux2, 
               wcFlux3, 0, 0, 0, wcFlux, wcFishing, llogfp);
       }
    }

   if(!(_finite( em->TracerFlux[NH3_i] ))){
        /* Check diagnostic terms */
        Call_Diagnostics(bm,wc_id,llogfp,1);

        /* List all figures */
        PrintFlux(bm, wc_id, em->TracerFlux, 0, 0, qnancheck, wcFlux, wcFlux1, wcFlux2, wcFlux3, 
                0, 0, 0, wcFlux, wcFishing, llogfp);

        Textfile_Dump(bm, llogfp);
        quit("Got an QNAN result box: %d, layer: %d on day: %e wcFlux: %e\n", 
            bm->current_box, bm->current_layer, bm->dayt, wcFlux);

    }
    return;
}




/*****SEDIMENT MODULE.******************************************************************//**

\brief This module calculates rate of change of tracers due to biogeochemical
processes in sediments.

This routine is the ecological model for sediment cells only.

Inputs:
    *Pool: pointer to a vector of initial variable values,

Outputs:
    *NETFLUX: pointer to a vector of derivative values of variables,
    *Yf: pointer to a vector of flux values

    All model parameters are global data to this subroutine.

****************************************************************************************/
void  NewSedimentBox(MSEBoxModel *bm,  int maxdeep, int totaldeep, int nz, double dtsz, FILE *llogfp)
{

    /** Define local variables and data **/

    /* Define biomass names */
  double   MB = 0, PL = 0, PS = 0, DF = 0, DL = 0, DR = 0, DC = 0, DON = 0, NH = 0, NO = 0, O2 = 0,
      IRR = 0, Si = 0, DSi = 0, BB = 0, BO = 0, BD = 0, BC = 0, Fe = 0;
  
  /* Define nutrient and primary producer names */
  double   DIN = 0, PLmortality = 0, PSmortality = 0, chl_PL = 0, chl_PS = 0, MBgrowth = 0, OPT_IRR_MB = 0, chl_MB = 0, 
      MBmortality = 0, MBuptakeNH = 0, MBuptakeNO = 0, MBuptakeSi = 0, MBlysis = 0, DFmortality = 0, chl_DF = 0, 
      MBuptakeFe = 0;
  
  /* Define infauna names */
  double   hO_BO = 0,  BO_CLEAR = 0, BOgrazeTot = 0, BOgrazeLive = 0, BOgrowth = 0, BOmortality = 0, 
      BOreleaseNH = 0, BOprodnDL = 0, BOprodnDR = 0, hO_BD = 0, BD_CLEAR = 0, BDgrazeLive = 0, BDgrowth = 0, 
      BDmortality = 0, BDreleaseNH = 0, BDprodnDL = 0, BDprodnDR = 0, hO_BC = 0, BDgrazeTot = 0,
      BCgrazeLive = 0, BCgrowth = 0, BC_CLEAR = 0, BCmortality = 0, BCprodnDL = 0, BCprodnDR = 0, 
      BCreleaseNH = 0, BDpopn = 0, BOpopn = 0, BDgrazeDC = 0, BCgrazeTot = 0, BCgrazeDC = 0;
  
  /* Define benthic bacteria names */
  double   avail_BB = 0, hO_BB = 0, BBgrowth = 0, BBuptakeDL = 0, BBuptakeDR = 0, BBmortality = 0, BBreleaseNH = 0,
      BBprodnDR = 0, BB_DL = 0, BB_DR = 0, Adsorp_NH = 0, potential_BB = 0, BBprodnDON = 0;
  
  /* Define detritus names */
  double   DLbreak = 0, DLremin = 0, DLsolDON = 0, DLprodnDR = 0, DRremin = 0, DONremin = 0, DCbreak = 0, 
      DCprodnDR = 0, DCprodnDL = 0;
  
  /* Define nitrification-denitrification names */
  double   Remin = 0, ReminNet = 0, Nitrification = 0, Nitrific_eff = 0,  Denitrific_eff = 0,  
      Denitrification = 0, DRsolDON = 0; 
  
  /* Define pool = 0, flux and flag names */
  double   smFlux = 0;

  double   dummy = 0, flux_correct = 0, mL_sp = 0, DivHere = 0;

  int guild = 0, flag_sp = 0, active_sp = 0, predcase_sp = 0, sp = 0, kij = 0;

  int      max_flux_id = -1;
  int      flux_model_id = -1;
  int      inv_feed_while_spawn = 1;
  int      inv_spawn_now = 0;

  double   inv_mat_pcnt = 0.0;  // As want all to spawn as included in growth for invertebrate pools

  // Added by bec to stop run time errors.
  DCprodnDL = 0;
  DCbreak = 0;
  DCprodnDR = 0;


  /* Initialise diagnostic tracer */
  if(it_count == 1){
        em->localTracer[DiagNGain_i] = 0;
        em->localTracer[DiagNLoss_i] = 0;
        em->localTracer[DiagNFlux_i] = 0;
  }

  /* Initalise consumption, catch, detritus and nutrient flow arrays */
  for(guild=0; guild<nprey_id; guild++){
        PREYinfo[guild] = 0;
        bm->INVERT_PREYeaten[guild] = 0.0;
        if(it_count == 1)
            bm->INVERT_PREYeatenGlobal[sed_id][guild] = 0.0;
  }

  if(it_count == 1){
    for(guild=0; guild<K_num_global_nonliving; guild++){
        for(kij=0; kij<epi_id; kij++){
            bm->NutsProdGlobal[sed_id][kij][guild] = 0.0;
            bm->NutsLostGlobal[sed_id][kij][guild] = 0.0;
            bm->DetritusProdGlobal[sed_id][kij][guild] = 0.0;
            bm->DetritusLostGlobal[sed_id][kij][guild] = 0.0;
        }
    }
  }

  for(guild=0; guild<K_num_global_nonliving; guild++){
    for(kij=0; kij<epi_id; kij++){
        bm->NutsProd[kij][guild] = 0.0;
        bm->NutsLost[kij][guild] = 0.0;
        bm->DetritusProd[kij][guild] = 0.0;
        bm->DetritusLost[kij][guild] = 0.0;
    }
  }

  if(verbose > 1)
        fprintf(llogfp,"Sediment processes running now (it_count = %d)\n", it_count);

/**
Begin by transferring tracer values from array argument to local variables
(see Table above):
**/
    PL  = em->localTracer[Diatom_N_i];
    PS  = em->localTracer[PicoPhytopl_N_i];
    DF  = em->localTracer[DinoFlag_N_i];
    BB  = em->localTracer[Sed_Bact_N_i];
    MB  = em->localTracer[MicroPB_N_i];
    BO  = em->localTracer[Meiobenth_N_i];
    BD  = em->localTracer[Deposit_Feeder_N_i];
    BC  = em->localTracer[Benthic_Carniv_N_i];
    DL  = em->localTracer[Lab_Det_N_i];
    DC  = em->localTracer[Carrion_N_i];
    DR  = em->localTracer[Ref_Det_N_i];
    DON = em->localTracer[DON_i];
    NH  = em->localTracer[NH3_i];
    NO  = em->localTracer[NO3_i];
    O2  = em->localTracer[Oxygen_i];
    IRR = em->localTracer[Light_i];
    Si  = em->localTracer[Si_i];
    DSi = em->localTracer[Det_Si_i];
    Fe  = em->localTracer[MicroNut_i];

    OPT_IRR_MB = em->localTracer[Light_Adaptn_MB_i];
/**
Construct PREYinfo vector (for use in Eat()
**/
    PREYinfo[PLinv_id] = PL;
    PREYinfo[PSinv_id] = PS;
    PREYinfo[DFinv_id] = DF;
    PREYinfo[MBinv_id] = MB;
    PREYinfo[BBinv_id] = BB;
    PREYinfo[BOinv_id] = BO;
    PREYinfo[BDinv_id] = BD;
    PREYinfo[BCinv_id] = BC;
    PREYinfo[DLsedinv_id] = DL;
    PREYinfo[DCsedinv_id] = DC;
    PREYinfo[DRsedinv_id] = DR;

    for(guild=0; guild<availfish_id; guild++){
        if(!(_finite(PREYinfo[guild]))){
            fprintf(llogfp,"%e box%d-%d %s is %e in PREYinfo\n", 
                bm->dayt, bm->current_box, bm->current_layer, bm->spNAME[spPREYid[guild]], PREYinfo[guild]);
        }
    }


/***
Note: no detritus availability scaling as all detritvores here are specialised for it,
not supplementing omnivorous diet
***/

/****************************** ECOLOGICAL INDICATORS *******************************/
    if(it_count == 1){
        DivHere = 0;

        /* Local diversity proxy */
        if(bm->SP_prms[MBguild_id][flag_id] && (MB > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BBguild_id][flag_id] && (BB > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BCguild_id][flag_id] && (BC > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BDguild_id][flag_id] && (BD > bm->min_pool))
            DivHere ++;
        if(bm->SP_prms[BOguild_id][flag_id] && (BO > bm->min_pool))
            DivHere ++;
    }

/****************************** ECOLOGICAL PROCESSES *********************************/
/**
Microphytobenthos growth.
The specific growth rate mu is the product of a maximum growth rate, mum, a
light-limitation factor hI, and a nutrient limitation factor, hN.
**/
    DIN = NO + NH;

    if(!DIN){
        DIN = bm->min_pool;
        fprintf(llogfp,"Time: %e, box: %d, layer: %d had to reset DIN in sediment to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
        warn("Time: %e, box: %d, layer: %d had to reset DIN in sediment to minpool as was = 0\n",
            bm->dayt, bm->current_box, bm->current_layer);
    }

/**
Nutrient limitation allows for N or Si limitation and calculate uptake of NO3, NH4
**/
    guild = MBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        Primary_Production(bm, llogfp, guild, bm->flagmicro, bm->flagnut, 0, MB, DIN, NH, NO, Si,
            Fe, KN_MB, KS_MB, KF_MB, IRR, KI_MB, OPT_IRR_MB, mum_MB, 1.0, KLYS_MB, 0, 0, 0,
            &MBgrowth, &MBuptakeNH, &MBuptakeNO, &MBuptakeSi, &MBuptakeFe, &MBlysis, &MBmortality, &dummy, &dummy);
        bm->NutsLost[sed_id][NH_id] += MBuptakeNH;
        bm->NutsLost[sed_id][NO_id] += MBuptakeNO;
        bm->NutsLost[sed_id][Si_id] += MBuptakeSi;
        bm->NutsLost[sed_id][Fe_id] += MBuptakeFe;
        bm->DetritusProd[sed_id][DLdet_id] += MBmortality + MBlysis;

        chl_MB = MB;

        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = -MBuptakeNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = MBlysis + MBmortality;

    } else {
        MBgrowth = 0.0;
        MBuptakeNH = 0.0;
        MBuptakeNO = 0.0;
        MBuptakeSi = 0.0;
        MBuptakeFe = 0.0;
        MBmortality = 0.0;
        MBlysis = 0.0;
        chl_MB = 0.0;
    }

/**
Natural Mortality
Phytoplankton suffer natural mortality in the sediment:
**/
    guild = PLguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        PLmortality = mL_sp * PL;
        bm->DetritusProd[sed_id][DLdet_id] += PLmortality;
        chl_PL = PL;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = PLmortality;

    } else {
        PLmortality = 0.0;
        chl_PL = 0.0;
    }

    guild = PSguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        PSmortality = mL_sp * PS;
        bm->DetritusProd[sed_id][DLdet_id] += PSmortality;
        chl_PS = PS;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = PSmortality;

    } else {
        PSmortality = 0.0;
        chl_PS = 0.0;
    }

    guild = DFguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        DFmortality = mL_sp * DF;
        bm->DetritusProd[sed_id][DLdet_id] += DFmortality;
        chl_DF = DF;
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = DFmortality;

    } else { 
        DFmortality = 0.0;
        chl_DF = 0.0;
    }

/**
(All this mortality goes to labile detritus).

Infaunal benthic groups.
Formulations are as for other consumers (say zooplankton), but can only 
exploit resources within the sediment and die off if below the oxygen
depth or oxygen is too low. 
**/
    guild = BBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    if(flag_sp){
        hO_BB = Oxygen(1, O2, 0.0, 0.0, mD_BB);
        BB_DL = BB * Bact_stim * XBB_DL * hO_BB 
            / (Bact_stim * XBB_DL * hO_BB + Bact_stim * XBB_DR * hO_BB + small);
        BB_DR = BB * Bact_stim * XBB_DR * hO_BB 
            / (Bact_stim * XBB_DL * hO_BB + Bact_stim * XBB_DR * hO_BB + small);
    } else {
        BB_DL = 0.0;
        BB_DR = 0.0;
    }
    
    /** Meiofauna **/
    guild = BOguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    active_sp = (int)(bm->SP_prms[guild][active_id]);
    predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
    if(flag_sp && active_sp){
        if( flagBOlim )
            BOpopn = max(small, BO * (1.0 - BO / (BOmax * (area_flat + area_soft) + small)));
        else
            BOpopn = BO;

        hO_BO = Oxygen(bm->O2case, O2, KO2_BO, KO2LIM_BO, mD_BO);
        
        Prey_Avail(guild, BO, BD, BC, MB, DL, DR, DC, KDEP_BO, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
                
        if( predcase_sp == 3 )  
            quit("Invalid predcase for BO\n");
        else  /* All other feeding regimes. The term (1. - BO / BOmax) is a crowding term to limit
            the total population size that benthic deposit feeders can grow to, as they are
            restricted to the oxygenated zone and so have a limited habitat */
            Eat(bm, llogfp, predcase_sp, guild, 0, BOpopn, &BO_CLEAR, C_BO*hO_BO, mum_BO, KL_BO, KU_BO, 
              vl_BO, ht_BO, E_BO, 0.0, EDL_BO, EDR_BO, 1.0, inv_feed_while_spawn, inv_spawn_now, 
              inv_mat_pcnt, PREYinfo, GRAZEinfo, &BOgrazeLive);

        for(sp=0; sp<nprey_id; sp++){
            bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
        }

        Invert_Activities(bm, llogfp, guild, BO, E_BO, EDL_BO, EDR_BO, 0, 0, BB_DL, BB_DR,
            0, avail_BB * p_BBben, (1.0 - hO_BO) * mO_BO, BOgrazeLive, 
            FDM_BO, FDG_BO, FDGDL_BO, FDGDR_BO, FDL_benth, 0.0, 0.0, DL, DR, PREYinfo, GRAZEinfo,
            &BOgrazeTot, &BOgrowth, &BOreleaseNH, &BOprodnDL, &BOprodnDR, &BOmortality, smLayerThick);

        bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
        bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
        bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
        bm->DetritusProd[sed_id][DLdet_id] += BOprodnDL;
        bm->DetritusProd[sed_id][DRdet_id] += BOprodnDR;
        bm->NutsProd[sed_id][NH_id] += BOreleaseNH;
                        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BOreleaseNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = BOprodnDL - GRAZEinfo[DLsedinv_id];
        bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BOprodnDR - GRAZEinfo[DRsedinv_id];

    } else {
        BOgrazeTot = 0.0;
        BOgrowth = 0.0;
        BOmortality = 0.0;
        BOreleaseNH = 0.0;
    }

    /** Benthic deposit feeders **/
    if(it_count == 1){
        guild = BDguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);
        if(flag_sp && active_sp){
            if( flagBDlim )
                BDpopn = max(small, BD * (1.0 - BD / (BDmax * (area_flat + area_soft) + small)));
            else
                BDpopn = BD;

            hO_BD = Oxygen(bm->O2case, O2, KO2_BD, KO2LIM_BD, mD_BD);
            Prey_Avail(guild, BO, BD, BC, MB, DL, DR, DC, KDEP_BD, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
        
            if( predcase_sp == 3 )  
                quit("Invalid predcase for BD\n");
            else  /* All other feeding regimes. The term (1. - BD / BDmax) is a crowding term to limit
                the total population size that benthic deposit feeders can grow to, as they are
                restricted to the oxygenated zone and so have a limited habitat */
                Eat(bm, llogfp, predcase_sp, guild, 0, BDpopn, &BD_CLEAR, C_BD*hO_BD, mum_BD, KL_BD, KU_BD, 
                    vl_BD, ht_BD, E_BD, 0.0, EDL_BD, EDR_BD, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &BDgrazeLive);

            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[sed_id][sp] += GRAZEinfo[sp];
            }

            BDgrazeDC = GRAZEinfo[DCsedinv_id];
            BDgrazeLive += BDgrazeDC;

            Invert_Activities(bm, llogfp, guild, BD, E_BD, EDL_BD, EDR_BD, 0, 0, BB_DL, BB_DR,
                0, avail_BB * p_BBben, (1.0 - hO_BD) * mO_BD, BDgrazeLive, 
                FDM_BD, FDG_BD, FDGDL_BD, FDGDR_BD, FDL_benth, 0.0, 0.0, DL, DR, PREYinfo, 
                GRAZEinfo, &BDgrazeTot, &BDgrowth, &BDreleaseNH, &BDprodnDL, &BDprodnDR, &BDmortality, smLayerThick);

            bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProd[sed_id][DLdet_id] += BDprodnDL;
            bm->DetritusProd[sed_id][DRdet_id] += BDprodnDR;
            bm->NutsProd[sed_id][NH_id] += BDreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[sed_id][BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += BDprodnDL;
            bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += BDprodnDR;
            bm->NutsProdGlobal[sed_id][sed_id][NH_id] += BDreleaseNH;
                        
            /* Diagnostic information storage */
            bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BDreleaseNH;
            bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = BDprodnDL - GRAZEinfo[DLsedinv_id];
            bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BDprodnDR - GRAZEinfo[DRsedinv_id];

        } else {
            BDgrazeTot = 0.0;
            BDgrowth = 0.0;
            BDmortality = 0.0;
            BDreleaseNH = 0.0;
        }

        /** Carnivorous infauna **/
        guild = BCguild_id;
        flag_sp = (int)(bm->SP_prms[guild][flag_id]);
        active_sp = (int)(bm->SP_prms[guild][active_id]);
        predcase_sp = (int)(bm->SP_prms[guild][predcase_id]);

        if(flag_sp && active_sp){

            hO_BC = Oxygen(bm->O2case, O2, KO2_BC, KO2LIM_BC, mD_BC);
            Prey_Avail(guild, BO, BD, BC, MB, DL, DR, DC, KDEP_BC, 1.0, 1.0, 1.0, PREYinfo, &avail_BB);
        
            if( predcase_sp == 3 )  
                quit("Invalid predcase for BC\n");
            else  /* All other feeding regimes */
                Eat(bm, llogfp, predcase_sp, guild, 0, BC, &BC_CLEAR, C_BC*hO_BC, mum_BC, KL_BC, KU_BC, 
                    vl_BC, ht_BC, E_BC, 0.0, 0.0, 0.0, 1.0, inv_feed_while_spawn, inv_spawn_now, 
                    inv_mat_pcnt, PREYinfo, GRAZEinfo, &BCgrazeLive);

            for(sp=0; sp<nprey_id; sp++){
                bm->INVERT_PREYeaten[sp] += GRAZEinfo[sp];
                bm->INVERT_PREYeatenGlobal[sed_id][sp] += GRAZEinfo[sp];
            }

            BCgrazeDC = GRAZEinfo[DCsedinv_id];
            BCgrazeLive += BCgrazeDC;

            Invert_Activities(bm, llogfp, guild, BC, E_BC, EDL_BC, EDR_BC, 0, 0, BB_DL, BB_DR,
                0, avail_BB * p_BBben, (1.0 - hO_BC) * mO_BC, BCgrazeLive, 
                FDM_BC, FDG_BC, FDGDL_BC, FDGDR_BC, FDL_benth, 0.0, 0.0, DL, DR, PREYinfo, 
                GRAZEinfo, &BCgrazeTot, &BCgrowth, &BCreleaseNH, &BCprodnDL, &BCprodnDR, &BCmortality, smLayerThick);

            bm->INVERT_PREYeaten[BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLost[sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLost[sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProd[sed_id][DLdet_id] += BCprodnDL;
            bm->DetritusProd[sed_id][DRdet_id] += BCprodnDR;
            bm->NutsProd[sed_id][NH_id] += BCreleaseNH;
            
            /* Update global fluxes */
            bm->INVERT_PREYeatenGlobal[sed_id][BBinv_id] += GRAZEinfo[BBinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DRdet_id] += GRAZEinfo[DRsedinv_id];
            bm->DetritusLostGlobal[sed_id][sed_id][DLdet_id] += GRAZEinfo[DLsedinv_id];
            bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += BCprodnDL;
            bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += BCprodnDR;
            bm->NutsProdGlobal[sed_id][sed_id][NH_id] += BCreleaseNH;
                            
            /* Diagnostic information storage */
            bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BCreleaseNH;
            bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = BCprodnDL - GRAZEinfo[DLsedinv_id];
            bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BCprodnDR - GRAZEinfo[DRsedinv_id];

        } else {
            BCgrazeTot = 0.0;
            BCgrowth = 0.0;
            BCmortality = 0.0;
        }
        
/**
Bioturbation and Bioiirigation effects of feeding 
**/
        Turbatn_contribs = KTUR_BC * BCgrazeTot + KTUR_BD * BDgrazeTot;
        Irrig_contribs = KIRR_BD * BDgrazeTot + KIRR_BC * BCgrazeTot + KIRR_BO * BOgrazeTot;
    } else {
        BDgrazeTot = 0.0;
        BDgrowth = 0.0;
        BDmortality = 0.0;
        BDreleaseNH = 0.0;
        BCgrazeTot = 0.0;
        BCgrowth = 0.0;
        BCmortality = 0.0;
    }
/** 
Sedimentary bacteria

Use available nutrients and detritus as growth substrate. Perform some
detrital breakdown - but other chemical breakdown and nitrification still retained
explicitly below. There are two kinds of bacteria here, the first is aerobic and the
second is anaerobic (or very top part of that community as most will be
below that part of the sediment represented by the model). 
Assumes all unassimilated material is excreted (unlike other consumers where
split across ammonia and detritus), though products of
mortality are split across DL and NH in the usual way.
**/
    Adsorp_NH = p_NH_anad + 1.0;

    guild = BBguild_id;
    flag_sp = (int)(bm->SP_prms[guild][flag_id]);
    mL_sp = bm->SP_prms[guild][mL_id];
    if(flag_sp){
        hO_BB = Oxygen(1, O2, 0.0, 0.0, mD_BB);
        potential_BB = BB * mum_BB 
            * pow(max(0.0,(1.0 - BB / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small))), k_BB);
        BB_DL = BB * Bact_stim * XBB_DL * DL * hO_BB 
            / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
        BB_DR = BB * Bact_stim * XBB_DR * DR * hO_BB 
            / (Bact_stim * XBB_DL * DL * hO_BB + Bact_stim * XBB_DR * DR * hO_BB + small);
        if(flagkdrop)
            potential_BB = mum_BB * (BB_DL * (1.0 - pow(BB_DL/(XBB_DL * DL),3.0)) 
                + BB_DR * (1.0 - pow(BB_DR/(XBB_DR * DR),3.0)));
        BBgrowth = max(0.0, potential_BB);
        BBuptakeDL = BBgrowth * BB_DL / (BB * EDL_BB);
        BBuptakeDR = BBgrowth * BB_DR / (BB * EDR_BB);
        BBmortality = (mL_sp + (1.0 - hO_BB) * mO_BB) * BB;
        BBprodnDR = (BBuptakeDL * (1.0 - EDL_BB) + BBmortality * FDM_BB) * FBB_DR;  
        BBprodnDON = (BBuptakeDL * (1.0 - EDL_BB) + BBuptakeDR * (1.0 - EDR_BB) 
            + BBmortality * FDM_BB) * FBB_DON * (1.0 - FBB_DR);
        BBreleaseNH = (BBuptakeDL * (1.0 - EDL_BB)) * (1.0 - FBB_DR - FBB_DON * (1.0 - FBB_DR))
            + BBuptakeDR * (1.0 - EDR_BB) * (1.0 - FBB_DON * (1.0 - FBB_DR))
            + BBmortality * (1.0 - FDM_BB * FBB_DR - FDM_BB * FBB_DON * (1.0 - FBB_DR));
        
        /* Diagnostic information storage */
        bm->DebugInfo[guild][sed_id][DiagnostNHsed_id] = BBreleaseNH;
        bm->DebugInfo[guild][sed_id][DiagnostDLsed_id] = - BBuptakeDL;
        bm->DebugInfo[guild][sed_id][DiagnostDRsed_id] = BBprodnDR - BBuptakeDR;

    } else {
        BBgrowth = 0.0;
        BBmortality = 0.0;
        BBuptakeDL = 0.0;
        BBuptakeDR = 0.0;
        BBreleaseNH = 0.0;
        BBprodnDON = 0.0;
        BBprodnDR = 0.0;
    }
    
/**
Remineralization of detritus.- only used when bacteria off.
(This is identical to the water column formulation)
Labile detritus breaks down at a fixed specific rate r_DL. A fraction FDSON_D
is converted to DON, and a fraction FDR_DL to refractory detritus, DR, with
the remainder released as ammonia, NH. Thus:
**/
    if(flag_sp){
        DLbreak = 0.0;
        DLremin = 0.0;          
        DLsolDON = 0.0;
        DLprodnDR = 0.0;
        DRremin = 0.0;
        DRsolDON = 0.0;

    } else {
        DLbreak = r_DL * DL;
        DLremin = DLbreak * (1.0 - FDR_DL - FDON_D * (1.0 - FDR_DL));           
        DLsolDON = DLbreak * FDON_D*(1.0 - FDR_DL);
        DLprodnDR = DLbreak * FDR_DL;
/**
Refractory detritus breaks down at a rate r_DR, and a proportion FDON_D is
solubilised to DON, so:
**/
        DRremin = r_DR * DR * (1.0 - FDON_D);                   
        DRsolDON = r_DR * DR * FDON_D;

        /* Diagnostic information storage */
        bm->DebugInfo[DRsedguild_id][sed_id][DiagnostNHsed_id] = DRremin;
        bm->DebugInfo[DLsedguild_id][sed_id][DiagnostNHsed_id] = DLremin;
        bm->DebugInfo[DLsedguild_id][sed_id][DiagnostDLsed_id] = - DLbreak;
        bm->DebugInfo[DLsedguild_id][sed_id][DiagnostDRsed_id] = DLprodnDR;

    }
/**
Carrion is assumed to be the whole carcasses before action of bacteria.
Once the carrion has disintegrated into labile detritus (happens on the order of a day)
then it is available to bacteria (not exactly right, but is easier to habdle and
doesn't introduce a great lag). Here carrion break down from big chunks (carcasses)
to labile and refractory detritus.
**/
    if(it_count == 1){
        DCbreak = r_DC * DC;
        DCprodnDR = DCbreak * FDR_DC;
        DCprodnDL = DCbreak * (1.0 - FDR_DC);

        bm->DetritusProd[sed_id][DRdet_id] += DCprodnDR;
        bm->DetritusProd[sed_id][DLdet_id] += DCprodnDL;
        bm->DetritusProdGlobal[sed_id][sed_id][DRdet_id] += DCprodnDR;
        bm->DetritusProdGlobal[sed_id][sed_id][DLdet_id] += DCprodnDL;

        /* Diagnostic information storage */
        bm->DebugInfo[DCsedguild_id][sed_id][DiagnostDRsed_id] = DCprodnDR;
        bm->DebugInfo[DCsedguild_id][sed_id][DiagnostDLsed_id] = DCprodnDL;

    }
/**
DON breaks down at a fixed rate r_DON. All other fluxes are calculated per
unit volume of sediment, but DON breakdown is calculated per unit pore water
volume. This is corrected by multiplying by sediment porosity:
**/
    DONremin = r_DON * DON * sporosity;
/**
Nitrification and denitrification.

In the sediment, ammonia produced through remineralization of detritus or
DON is subject to nitrification and denitrification. The proportions of the
ammonia produced which are nitrified and denitrified are assumed to depend
on the net ammonia production (respiration) rate, given by total respiration
- MPB production. The nitrification efficiency is assumed to fall off from a
maximum of Dmax at zero respiration to zero beyond a cut-off respiration
rate, R_0. The denitrification efficiency is assumed to increase from zero
at zero respiration rate, to 100% at a threshold respiration rate R_D. Both
R_0 and R_D are rates per m2, and respiration has to be corrected for layer
depth. Thus, in the sediment:
**/
    Remin = DLremin + DONremin + DRremin;

    ReminNet = max((Remin + BBreleaseNH + Fben_den * (BOreleaseNH + BDreleaseNH) - MBuptakeNH), 0.0);

    Nitrific_eff = Dmax * max ( (1.0 - ReminNet * smLayerThick / R_0), 0);

    /** Nitrification = Remin * Nitrific_eff;     **/
    Nitrification = ReminNet* Nitrific_eff;

    Denitrific_eff = min (ReminNet * smLayerThick/ R_D, 1.0);

    Denitrification = Nitrification * Denitrific_eff;

    ReminNet = Remin - MBgrowth;


    /* Diagnostic information storage */
    bm->DebugInfo[DRsedguild_id][sed_id][DiagnostNHsed_id] = Remin - Nitrification;
    
/*******************************************************************************************
Reconcile global consumption for adaptive timestep
*/
    if(it_count != 1){
        for(guild=0; guild<nprey_id; guild++){
            bm->INVERT_PREYeaten[guild] += bm->INVERT_PREYeatenGlobal[sed_id][guild];
        }
        for(guild=0; guild<K_num_global_nonliving; guild++){
            for(kij=0; kij<epi_id; kij++){
                bm->NutsProd[kij][guild] += bm->NutsProdGlobal[sed_id][kij][guild];
                bm->NutsLost[kij][guild] += bm->NutsLostGlobal[sed_id][kij][guild];
                bm->DetritusProd[kij][guild] += bm->DetritusProdGlobal[sed_id][kij][guild];
                bm->DetritusLost[kij][guild] += bm->DetritusLostGlobal[sed_id][kij][guild];
            }
        }
    }

/**********************************************************************************
The equations for rate of change of tracers are:

Large Phytoplankton in sediment
**/
    em->TracerFlux[Diatom_N_i] = - PLmortality - bm->INVERT_PREYeaten[PLinv_id];
    em->TracerFlux[Diatom_S_i] = - (PLmortality + bm->INVERT_PREYeaten[PLinv_id]) * X_SiN;

    bm->DebugFluxInfo[PLguild_id][loss_id] = PLmortality + bm->INVERT_PREYeaten[PLinv_id];

/**
Small phytoplankton in sediment
**/
    em->TracerFlux[PicoPhytopl_N_i] = - PSmortality - bm->INVERT_PREYeaten[PSinv_id];

    bm->DebugFluxInfo[PSguild_id][loss_id] = PSmortality + bm->INVERT_PREYeaten[PSinv_id];

/**
Dinoflagellates in sediment
**/ 
    em->TracerFlux[DinoFlag_N_i] = - DFmortality - bm->INVERT_PREYeaten[DFinv_id];

    bm->DebugFluxInfo[DFguild_id][loss_id] = DFmortality + bm->INVERT_PREYeaten[DFinv_id];

/**
Microphytobenthos in sediment
**/
    em->TracerFlux[MicroPB_N_i] = MBgrowth - MBlysis - MBmortality - bm->INVERT_PREYeaten[MBinv_id];
    em->TracerFlux[MicroPB_S_i] = (MBgrowth - MBlysis - MBmortality - bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;

    bm->DebugFluxInfo[MBguild_id][gain_id] = MBgrowth;
    bm->DebugFluxInfo[MBguild_id][loss_id] = MBlysis + MBmortality + bm->INVERT_PREYeaten[MBinv_id];
/**
Bacteria in the sediment
**/
    em->TracerFlux[Sed_Bact_N_i] = BBgrowth - BBmortality - bm->INVERT_PREYeaten[BBinv_id];

    if( em->TracerFlux[Sed_Bact_N_i] > BBthresh)
        em->TracerFlux[Sed_Bact_N_i] = em->TracerFlux[Sed_Bact_N_i] * BBdamp;

    bm->DebugFluxInfo[BBguild_id][gain_id] = BBgrowth;
    bm->DebugFluxInfo[BBguild_id][loss_id] = BBmortality + bm->INVERT_PREYeaten[BBinv_id];

/**
Meiobenthos in the sediment
**/
    em->TracerFlux[Meiobenth_N_i] = BOgrowth - BOmortality - bm->INVERT_PREYeaten[BOinv_id];

    bm->DebugFluxInfo[BOguild_id][gain_id] = BOgrowth;
    bm->DebugFluxInfo[BOguild_id][loss_id] = BOmortality + bm->INVERT_PREYeaten[BOinv_id];

/**
Deposit feeders in the sediment
**/
    if(it_count == 1){
        em->TracerFlux[Deposit_Feeder_N_i] = BDgrowth - BDmortality - bm->INVERT_PREYeaten[BDinv_id];

        bm->DebugFluxInfo[BDguild_id][gain_id] = BDgrowth;
        bm->DebugFluxInfo[BDguild_id][loss_id] = BDmortality + bm->INVERT_PREYeaten[BDinv_id];

/**
Infaunal carnivores in the sediment
**/
        em->TracerFlux[Benthic_Carniv_N_i] = BCgrowth - BCmortality - bm->INVERT_PREYeaten[BCinv_id];

        bm->DebugFluxInfo[BCguild_id][gain_id] = BCgrowth;
        bm->DebugFluxInfo[BCguild_id][loss_id] = BCmortality + bm->INVERT_PREYeaten[BCinv_id];
    }
/**
Ammonium in sediment
**/
    em->TracerFlux[NH3_i] =  Remin - Nitrification + BBreleaseNH 
        + bm->NutsProd[sed_id][NH_id] - bm->NutsLost[sed_id][NH_id];

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostNHsed_id] = Remin - Nitrification + BBreleaseNH;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostNHsed_id] = em->TracerFlux[NH3_i];

    bm->DebugFluxInfo[NHsedguild_id][gain_id] = Remin + BBreleaseNH + bm->NutsProd[sed_id][NH_id];
    bm->DebugFluxInfo[NHsedguild_id][loss_id] = Nitrification + bm->NutsLost[sed_id][NH_id];

/**
Nitrate in sediment
**/
    em->TracerFlux[NO3_i] = Nitrification - Denitrification - bm->NutsLost[sed_id][NO_id];

    bm->DebugFluxInfo[NOsedguild_id][gain_id] = Nitrification;
    bm->DebugFluxInfo[NOsedguild_id][loss_id] = Denitrification + bm->NutsLost[sed_id][NO_id];

/**
Micronutrient in sediment - dependent on N flux minus takeup due to primary production
**/
    if(bm->flagmicro){
        em->TracerFlux[MicroNut_i] = (em->TracerFlux[NH3_i] + Nitrification + bm->NutsLost[sed_id][NH_id]) * X_FeN
            - bm->NutsLost[sed_id][Fe_id];

        bm->DebugFluxInfo[Fesedguild_id][gain_id] = (em->TracerFlux[NH3_i] + Nitrification + bm->NutsLost[sed_id][NH_id]) * X_FeN;
        bm->DebugFluxInfo[Fesedguild_id][loss_id] = bm->NutsLost[sed_id][Fe_id];
    } else {
        em->TracerFlux[MicroNut_i] = 0.0;

        bm->DebugFluxInfo[Fewcguild_id][gain_id] = 0.0;
        bm->DebugFluxInfo[Fewcguild_id][loss_id] = 0.0;
    }

/**
Labile detritus in sediment
**/
    em->TracerFlux[Lab_Det_N_i] =  bm->DetritusProd[sed_id][DLdet_id] 
        - bm->DetritusLost[sed_id][DLdet_id] - DLbreak - BBuptakeDL;

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDLsed_id] = - DLbreak - BBuptakeDL;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDLsed_id] = em->TracerFlux[Lab_Det_N_i];

    bm->DebugFluxInfo[DLsedguild_id][gain_id] = bm->DetritusProd[sed_id][DLdet_id];
    bm->DebugFluxInfo[DLsedguild_id][loss_id] = bm->DetritusLost[sed_id][DLdet_id] + DLbreak + BBuptakeDL;

/**
Carrion in sediment
**/
    if(it_count == 1)
        em->TracerFlux[Carrion_N_i] = - DCbreak - bm->INVERT_PREYeaten[DCsedinv_id];

    bm->DebugFluxInfo[DCsedguild_id][loss_id] = DCbreak + bm->INVERT_PREYeaten[DCsedinv_id];
/**
Refractory detritus in sediment
**/
    em->TracerFlux[Ref_Det_N_i] = DLprodnDR - DRremin - DRsolDON - BBuptakeDR
        + BBprodnDR + bm->DetritusProd[sed_id][DRdet_id] - bm->DetritusLost[sed_id][DRdet_id];

    bm->DebugInfo[bm->K_num_tot_sp][sed_id][DiagnostDRsed_id] = DLprodnDR - DRremin - DRsolDON - BBuptakeDR + BBprodnDR;
    bm->DebugInfo[bm->K_num_tot_sp+1][sed_id][DiagnostDRsed_id] = em->TracerFlux[Ref_Det_N_i];

    bm->DebugFluxInfo[DRsedguild_id][gain_id] = DLprodnDR + BBprodnDR + bm->DetritusProd[sed_id][DRdet_id];
    bm->DebugFluxInfo[DRsedguild_id][loss_id] = DRremin + DRsolDON + BBuptakeDR + bm->DetritusLost[sed_id][DRdet_id];

/**
DON in water or sediment
**/
    em->TracerFlux[DON_i] = DLsolDON + DRsolDON - DONremin + BBprodnDON;   

    bm->DebugFluxInfo[DONguild_id][gain_id] = DLsolDON + DRsolDON + BBprodnDON;
    bm->DebugFluxInfo[DONguild_id][loss_id] = DONremin;

/**
Oxygen in sediment
**/
    em->TracerFlux[Oxygen_i] = - X_ON * ( em->TracerFlux[NH3_i] + em->TracerFlux[NO3_i] );

    bm->DebugFluxInfo[O2sedguild_id][loss_id] = X_ON * (em->TracerFlux[NH3_i] + em->TracerFlux[NO3_i]);

/**
Dissolved silica in sediment
**/
    em->TracerFlux[Si_i] = r_DSi*DSi - bm->NutsLost[sed_id][Si_id];

    bm->DebugFluxInfo[Sisedguild_id][gain_id] = r_DSi * DSi;
    bm->DebugFluxInfo[Sisedguild_id][loss_id] = bm->NutsLost[sed_id][Si_id];

/**
Detrital Silica in sediment
**/
    em->TracerFlux[Det_Si_i] = (PLmortality + bm->INVERT_PREYeaten[PLinv_id]
        + MBmortality + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN - r_DSi*DSi;

    bm->DebugFluxInfo[DSisedguild_id][gain_id] = (PLmortality + bm->INVERT_PREYeaten[PLinv_id]
        + MBmortality + MBlysis + bm->INVERT_PREYeaten[MBinv_id]) * X_SiN;
    bm->DebugFluxInfo[DSisedguild_id][loss_id] = r_DSi * DSi;

/**
Correct dissolved tracer fluxes for pore water volume:
**/
    em->TracerFlux[NH3_i] = em->TracerFlux[NH3_i] / sporosity;
    em->TracerFlux[NO3_i] = em->TracerFlux[NO3_i] / sporosity;
    em->TracerFlux[DON_i] = em->TracerFlux[DON_i] / sporosity;
    em->TracerFlux[Oxygen_i] = em->TracerFlux[Oxygen_i] / sporosity;
    em->TracerFlux[Si_i] = em->TracerFlux[Si_i]/ sporosity;

/**
Temperature 
**/
    em->localTracer[Temp_i] = H2Otemp;

/** 
Diagnostic variables and ecological indicators
**/
    em->localTracer[Chl_a_i] = (chl_PL + chl_PS + chl_MB + chl_DF) / X_CHLN;

    if(it_count == 1){
        em->localDiag[DivCount_i] += DivHere;
    }

    em->localDiag[PercentDenitri_i] =  Nitrific_eff * Denitrific_eff * 100.0;
    em->localDiag[Nitrif_eff_i] = Nitrific_eff;
    em->localDiag[Denitrif_eff_i] = Denitrific_eff;

    em->DiagFlux[Don_Prod_i] = DLsolDON + DRsolDON - DONremin;  


    
    em->DiagFlux[FunctGroupArray[MBguild_id].prodnTracers[0]] = MBgrowth;
    em->DiagFlux[FunctGroupArray[BBguild_id].prodnTracers[0]] = BBgrowth;
    em->DiagFlux[FunctGroupArray[BBguild_id].GrazingTracers[0]] = BBuptakeDL + BBuptakeDR;
    em->DiagFlux[FunctGroupArray[BOguild_id].prodnTracers[0]] = BOgrowth;
    em->DiagFlux[FunctGroupArray[BOguild_id].GrazingTracers[0]] = BOgrazeTot;
    
    if( it_count == 1 ){        
        em->DiagFlux[FunctGroupArray[BDguild_id].prodnTracers[0]] = BDgrowth;
        em->DiagFlux[FunctGroupArray[BDguild_id].GrazingTracers[0]] = BDgrazeTot;        
        em->DiagFlux[FunctGroupArray[BCguild_id].prodnTracers[0]] = BCgrowth;
        em->DiagFlux[FunctGroupArray[BCguild_id].GrazingTracers[0]] = BCgrazeTot;        
    }

    em->DiagFlux[Recyc_N_i] = ReminNet;
    em->TracerFlux[Denitrification_i] = Denitrification;
    em->TracerFlux[Nitrification_i] = Nitrification;

/* check diagnostics */
    if((bm->which_check > DSiguild_id) && (bm->which_check < not_tracking_flux)){
        flux_correct = sporosity;  // Correct nutrient fluxes in the sediment for sediment porosity
    } else
        flux_correct = 1.0;

    if(bm->which_check < not_tracking_flux){
        if(it_count == 1){
            em->localTracer[DiagNGain_i] = ((bm->DebugFluxInfo[bm->which_check][gain_id]) / flux_correct) * dtsz;
            em->localTracer[DiagNLoss_i] = ((bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
            em->localTracer[DiagNFlux_i] = ((bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
        } else {
            em->localTracer[DiagNGain_i] += ((bm->DebugFluxInfo[bm->which_check][gain_id]) / flux_correct) * dtsz;
            em->localTracer[DiagNLoss_i] += ((bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
            em->localTracer[DiagNFlux_i] += ((bm->DebugFluxInfo[bm->which_check][gain_id] - bm->DebugFluxInfo[bm->which_check][loss_id]) / flux_correct) * dtsz;
        }
    }
    
    printf("em->localTracer[DiagNFlux_i] = %e\n",em->localTracer[DiagNFlux_i]);
    quit("");
    
    

    if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->dayt >= bm->checkstart) && ((bm->checkbox > bm->nbox) || (bm->current_box == bm->checkbox))))
        Call_Diagnostics(bm,sed_id,llogfp,0);

    if(bm->checkbiom && bm->current_box == bm->checkbox)
        TotalAbundance(bm, bm->dt, 1, llogfp);


/* test flux balance */
    if (bm->ecotest > 1) {

       smFlux = em->TracerFlux[Diatom_N_i] + em->TracerFlux[PicoPhytopl_N_i] + em->TracerFlux[DinoFlag_N_i] 
        + em->TracerFlux[Gelat_Zoo_N_i] + em->TracerFlux[Carniv_Zoo_N_i] + em->TracerFlux[Zoo_N_i] 
        + em->TracerFlux[MicroZoo_N_i] + em->TracerFlux[Pelag_Bact_N_i] 
        + em->TracerFlux[Deposit_Feeder_N_i] + em->TracerFlux[Benthic_Carniv_N_i]
        + em->TracerFlux[Meiobenth_N_i] + em->TracerFlux[Sed_Bact_N_i] + em->TracerFlux[MicroPB_N_i]
        + em->TracerFlux[NH3_i]*sporosity + em->TracerFlux[NO3_i]*sporosity 
        + em->TracerFlux[Lab_Det_N_i] + em->TracerFlux[Ref_Det_N_i] + em->TracerFlux[Carrion_N_i]
        + em->TracerFlux[DON_i]*sporosity + em->TracerFlux[Denitrification_i];

       if (fabs(smFlux) > Flux_tol){

            /* Figure out the culprit */
            MaxFluxCheck(bm, 0, em->TracerFlux, 0, 2, &max_flux_id, &flux_model_id, bm->K_num_cohorts);
            if(flux_model_id == 2){
                fprintf(llogfp,"biggest sediment flux was NETFLUX[%d] = %e\n", max_flux_id, em->TracerFlux[max_flux_id]);
            } else
                fprintf(llogfp,"Can't give details of imbalance as flux location mis-set\n");

            /* Check diagnostic terms */
            if((bm->checkNH || bm->checkDL || bm->checkDR) && ((bm->current_box == bm->checkbox) || (bm->dayt >= bm->checkstart)))
                Call_Diagnostics(bm,epi_id,llogfp,0);

            /* List all figures */
            PrintFlux(bm, sed_id, em->TracerFlux, 0, 0, noqnan_n_fail, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);           
            Textfile_Dump(bm, llogfp);
            quit("Error of flux balance in sediment box: %d on day: %e, smflux: %e\n", 
                bm->current_box, bm->dayt, smFlux);
       }

       if ( verbose && (bm->current_box == bm->checkbox) && (bm->dayt >= bm->checkstart)){
            /* List all figures */
            PrintFlux(bm, sed_id, em->TracerFlux, 0, 0, noqnanverbose, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);
       }
    }


   if(!(_finite( em->TracerFlux[NH3_i] ))){
        /* Check diagnostic terms */
        Call_Diagnostics(bm,sed_id,llogfp,1);

        /* List all figures */
        PrintFlux(bm, sed_id, em->TracerFlux, 0, 0, qnancheck, 0, 0, 0, 0, 0, smFlux, 0, smFlux, 0, llogfp);

        Textfile_Dump(bm, llogfp);
        quit("Got an QNAN result box: %d, layer: %d on day: %e, smflux: %e\n", 
            bm->current_box, bm->current_layer, bm->dayt, smFlux);
   }

    return;
}

