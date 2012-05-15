/**************************************************************************//**
\file
\brief Routines to set-up namelists and read in netcdf file into data arrays.
\ingroup atassess

    File:           atdatareading.c

    Created:        8/8/2004

    Author:         Beth Fulton

    Purpose:        Routines to set-up namelists and read in netcdf file into data arrays.
					Modified from general bay version of sampDemersal_DC model.

    Arguments:      bm - Pointer to box model.

    Returns:        void

    Revisions:      8/8/2004 Created from southeast datareading.c

					17/9/2004 Removed read-in of catch and effort data
					as they are taken dynamically from arrays created in
					the management and ecology libraries and stored in
					the core boxmodel structure

					21/9/2004 Created atdatareading.c from mseecom.c. And renamed
 					FSL, FSO, FSF, FST and FSG to generic names so apply to
 					other models/generic case.
 					FSL -> FDC  (Ling -> Demersal_DC_Fish)
 					FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 					FSF -> FDB  (Flathead -> Demersal_B_Fish)
 					FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 					FSG -> SHB  (Gummy_Shark -> Shark_B)

					7/10/2004 Added readin of data for additional bioloigcal groups
					(PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

					19/1/2005 Added Microphytobenthos (MB)

					10/6/2005 Added FDM, FDP and WHS

					27/8/2005 Updated PopulateArrays() so pointing at tracer, diagnostic
					and fisheries statistics lists as appropriate (used to all be in
					tracers but split out now and made more explicit)

					19-06-2008 Bec Gorton
					Fixed the code:
					 biolprod[MBinv_id][b] += bm->diagnost[b][FunctGroupArray[MBguild_id].ProdnTracers[0]] * sed_dz;
					 was using non guild values.

					14-05-2012 Beth Fulton
					Added stuff for handling Savina style seagrass model


*********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include <string.h>
#include <netcdf.h>
#include "atsample.h"


void InitDataArray(MSEBoxModel *bm)
/* This initialises the data array */
{
    int b = 0, k = 0, j = 0, chrt = 0;

    if ( (verbose > 1) )
        fprintf(stderr,"Initialise data arrays\n");

    for (b=0; b<bm->nbox; b++) {
        for (k=0; k<3; k++)
            physprocess[k][b] = 0.0;
        for (k=0; k<num_sampled_phy_id; k++)
            phys[k][b] = 0.0;
        for (k=0; k<bm->K_num_invert+bm->K_num_detritus; k++)
            biolbiom[k][b] = 0.0;
        for (k=0; k<bm->K_num_prod; k++)
            biolprod[k][b] = 0.0;
        for (k=0; k<bm->K_num_eat; k++)
            bioleat[k][b] = 0.0;
        for (chrt=0; chrt<bm->K_num_cohorts; chrt++) {
            for (k=0; k<bm->K_num_vert_sp; k++) {
                for (j=0; j<7; j++) {
                    biolVERTinfo[j][k][chrt][b] = 0.0;
                }
            }
        }
    }

    return;
}

/* Move water column, sediment and epibenthic data from storage to data arrays
	with assumed data structure of

	biolbiom[PLinv_id][box] = average (mg m-2) diatoms in water column
	biolbiom[PSinv_id][box] = average (mg m-2) picoplankton in water column
	biolbiom[DFinv_id][box] = average (mg m-2) dinoflagellates in water column
	biolbiom[ZSinv_id][box] = average (mg m-2) microzooplankton in water column
	biolbiom[ZMinv_id][box] = average (mg m-2) mesozooplankton in water column
	biolbiom[ZLinv_id][box] = average (mg m-2) carnivorous mesozooplankton in water column
	biolbiom[ZGinv_id][box] = average (mg m-2) gelatinous zooplankton in water column
	biolbiom[CEPinv_id][box] = average (mg m-2) cephalopods in water column
	biolbiom[PWNinv_id][box] = average (mg m-2) prawns in water column
	biolbiom[PBinv_id][box] = average (mg m-2) pelagic bacteria in water column
	biolbiom[BBinv_id][box] = average (mg m-2) sediment bacteria in sediment
	biolbiom[BOinv_id][box] = average (mg m-2) meibenthos in sediment
	biolbiom[BDinv_id][box] = average (mg m-2) benthic deposit feeders in sediment
	biolbiom[BCinv_id][box] = average (mg m-2) benthic infaunal carnivores in sediment
	biolbiom[MBinv_id][box] = average (mg m-2) microphytobenthos in sediment
	biolbiom[BFSinv_id][box] = average (mg m-2) shallow filter feeders on sediment
	biolbiom[BFFinv_id][box] = average (mg m-2) other filter feeders on sediment
	biolbiom[BFDinv_id][box] = average (mg m-2) deep filter feeders on sediment
	biolbiom[BGinv_id][box] = average (mg m-2) benthic grazers on sediment
	biolbiom[BMSinv_id][box] = average (mg m-2) shallow macrozoobenthos on sediment
	biolbiom[BMLinv_id][box] = average (mg m-2) megazoobenthos on sediment
	biolbiom[BMDinv_id][box] = average (mg m-2) deep macrozoobenthos on sediment
	biolbiom[MAinv_id][box] = average (mg m-2) macroalgae on sediment
	biolbiom[SGinv_id][box] = average (mg m-2) seagrass on sediment
	biolbiom[DLinv_id][box] = average (mg m-2) labile detritus in water column
	biolbiom[DCinv_id][box] = average (mg m-2) carrion in water column
	biolbiom[DRinv_id][box] = average (mg m-2) refractory detritus in water column
	biolbiom[DLsedinv_id][box] = average (mg m-2) labile detritus in sediment
	biolbiom[DCsedinv_id][box] = average (mg m-2) carrion in sediment
	biolbiom[DRsedinv_id][box] = average (mg m-2) refractory detritus in sediment

	biolprod[PLinv_id][box] = total production (mg m-2) diatoms in water column
	biolprod[PSinv_id][box] = total production (mg m-2) picoplankton in water column
	biolprod[DFinv_id][box] = total production (mg m-2) dinoflagellates in water column
	biolprod[ZSinv_id][box] = total production (mg m-2) microzooplankton in water column
	biolprod[ZMinv_id][box] = total production (mg m-2) mesozooplankton in water column
	biolprod[ZLinv_id][box] = total production (mg m-2) carnivorous mesozooplankton in water column
	biolprod[ZGinv_id][box] = total production (mg m-2) gelatinous zooplankton in water column
	biolprod[CEPinv_id][box] = total production (mg m-2) cephalopods in water column
	biolprod[PWNinv_id][box] = total production (mg m-2) prawns in water column
	biolprod[PBinv_id][box] = total production (mg m-2) pelagic bacteria in water column
	biolprod[BBinv_id][box] = total production (mg m-2) sediment bacteria in sediment
	biolprod[BOinv_id][box] = total production (mg m-2) meibenthos in sediment
	biolprod[BDinv_id][box] = total production (mg m-2) benthic deposit feeders in sediment
	biolprod[BCinv_id][box] = total production (mg m-2) benthic infaunal carnivores in sediment
	biolprod[MBinv_id][box] = total production (mg m-2) microphytobenthos in sediment
	biolprod[BFSinv_id][box] = total production (mg m-2) shallow filter feeders on sediment
	biolprod[BFFinv_id][box] = total production (mg m-2) other filter feeders on sediment
	biolprod[BFDinv_id][box] = total production (mg m-2) deep filter feeders on sediment
	biolprod[BGinv_id][box] = total production (mg m-2) benthic grazers on sediment
	biolprod[BMSinv_id][box] = total production (mg m-2) shallow macrozoobenthos on sediment
	biolprod[BMLinv_id][box] = total production (mg m-2) megazoobenthos on sediment
	biolprod[BMDinv_id][box] = total production (mg m-2) deep macrozoobenthos on sediment
	biolprod[MAinv_id][box] = total production (mg m-2) macroalgae on sediment
	biolprod[SGinv_id][box] = total production (mg m-2) seagrass on sediment

	bioleat[ZSeat_id][box] = total grazing (mg m-2) microzooplankton in water column
	bioleat[ZMeat_id][box] = total grazing (mg m-2) mesozooplankton in water column
	bioleat[ZLeat_id][box] = total grazing (mg m-2) carnivorous mesozooplankton in water column
	bioleat[ZGeat_id][box] = total grazing (mg m-2) gelatinous zooplankton in water column
	bioleat[CEPeat_id][box] = total grazing (mg m-2) cephalopods in water column
	bioleat[PWNeat_id][box] = total grazing (mg m-2) prawns in water column
	bioleat[PBeat_id][box] = total grazing (mg m-2) pelagic bacteria in water column
	bioleat[BBeat_id][box] = total grazing (mg m-2) sediment bacteria in sediment
	bioleat[BOeat_id][box] = total grazing (mg m-2) meibenthos in sediment
	bioleat[BDeat_id][box] = total grazing (mg m-2) benthic deposit feeders in sediment
	bioleat[BCeat_id][box] = total grazing (mg m-2) benthic infaunal carnivores in sediment
	bioleat[BFSeat_id][box] = total grazing (mg m-2) shallow filter feeders on sediment
	bioleat[BFFeat_id][box] = total grazing (mg m-2) other filter feeders on sediment
	bioleat[BFDeat_id][box] = total grazing (mg m-2) deep filter feeders on sediment
	bioleat[BFDeat_id][box] = total grazing (mg m-2) benthic grazers on sediment
	bioleat[BMSeat_id][box] = total grazing (mg m-2) shallow macrozoobenthos on sediment
	bioleat[BMLeat_id][box] = total grazing (mg m-2) megazoobenthos on sediment
	bioleat[BMDeat_id][box] = total grazing (mg m-2) deep macrozoobenthos on sediment

	biolVERTinfo[0][group][cohort][box] = structural weight (mg) for vertebrate group VERT
	biolVERTinfo[1][group][cohort][box] = reserve weight (mg) for vertebrate group VERT
	biolVERTinfo[2][group][cohort][box] = numbers in the stock for vertebrate group VERT
	biolVERTinfo[3][group][cohort][box] = numbers in the catch for vertebrate group VERT
	biolVERTinfo[4][group][cohort][box] = production (mg m-2) for vertebrate group VERT
	biolVERTinfo[5][group][cohort][box] = consumption (mg m-2) for vertebrate group VERT
	biolVERTinfo[6][group][cohort][box] = discards (mg m-2) for vertebrate group XX

	CumCatch[fishery][group][box][layer] = total catch (mg m-2) of group
	CumDiscards[fishery][group][box] = total discards (mg m-2) of group
	CumEffort[fishery][box] = total effort of fishery

	Note:
	1) Group and fishery indexes as of setConstantSampleID() and atlantisboxmodel.h
	2) Only collect fisheries independent data if appropriate

	*/

void PopulateArrays(MSEBoxModel *bm, FILE *ofp)
/* Transfers read in data from netcdf file to appropriate data arrays
As assumes only want info per area, with no consideration of depth,
values are read in and averaged or totalled ignoring depth structure.
*/
{
    int b = 0, k = 0, z = 0, smtopk = 0, ij = 0, nf = 0;
    double sed_dz = 0;
    int sp, cohort;

    for (b=0; b<bm->nbox; b++) {
        if ( bm->boxes[b].type != BOUNDARY ) {
            smtopk = bm->boxes[b].sm.topk;

            /* Get areas and depths */
            sed_dz = 0;
            for (k=0; k<bm->boxes[b].sm.nz; k++) {
                sed_dz += bm->boxes[b].sm.dz[k];
            }
            z = bm->boxes[b].zone - 1;
            zonearea[z] += bm->boxes[b].area;


            /* Move physical data from storage to data arrays
            with assumed data structure of

            phys[0][box][record_in_time] = water column depth
            phys[1][box][record_in_time] = sediment depth
            phys[2][box][record_in_time] = saltinity
            phys[3][box][record_in_time] = light in water column
            phys[4][box][record_in_time] = light at sediment surface
            phys[5][box][record_in_time] = oxygen in sediment
            phys[6][box][record_in_time] = don in water column
            phys[7][box][record_in_time] = din in water column
            phys[8][box][record_in_time] = volume
            phys[9][box][record_in_time] = temperature
            phys[10][box][record_in_time] = TSS
            phys[11][box][record_in_time] = Nitrogen in water column

            Note that identity of samplephys[i] = phys[i-2]
            so samplephys[0] = phys[2] = salinity
            etc

            */
			for (k=0; k<bm->boxes[b].nz; k++) {
                phys[wc_depth_id][b] += bm->boxes[b].dz[k];
            }

            if (bm->flagecosysassess) {
                for (k=0; k<bm->boxes[b].sm.nz; k++) {
                    phys[sed_depth_id][b] += bm->boxes[b].sm.dz[k];
                    phys[light_sed_id][b] += bm->sedtr[b][k][Light_i];
                    phys[o2_sed_id][b] += bm->sedtr[b][k][Oxygen_i];
                }

                for (k=0; k<bm->wcnz; k++) {
                    phys[salinity_id][b] += bm->wctr[b][k][Salinity_i];
                    phys[light_wc_id][b] += bm->wctr[b][k][Light_i];
                    phys[don_wc_id][b] += bm->wctr[b][k][DON_i];
                    phys[din_wc_id][b] += (bm->wctr[b][k][NH3_i] + bm->wctr[b][k][NO3_i]);
                    phys[vol_id][b] += bm->boxes[b].volume[k];
                    phys[temperature_id][b] += bm->wctr[b][k][Temp_i];
                    phys[TSS_id][b] += bm->wctr[b][k][SED_i];
                    phys[o2_wc_id][b] += bm->wctr[b][k][Oxygen_i];
                }


                /* If verbose enough read back the data values */
                if ( verbose > 2) {
                    for (k=0; k<9; k++)
                        fprintf(ofp,"phys[%d][%d]: %e\n", k, b, phys[k][b]);
                }

                /* Move physical process data from storage to data arrays
                with assumed data structure of

                physprocess[0][box][record_in_time] = total denitrification (mg m-2) in sediment
                physprocess[1][box][record_in_time] = total nitrification (mg m-2) in sediment
                physprocess[2][box][record_in_time] = average chlorophyll a (mg m-3) in water column

                Note that identity of sampleprocess[i] = physprocess[i]
                so sampleprocess[0] = physprocess[0] = total deintirifcation
                etc

                */
                for (k=0; k<bm->sednz; k++) {
                    physprocess[0][b] += bm->sedtr[b][k][Denitrification_i];
                    physprocess[1][b] += bm->sedtr[b][k][Nitrification_i];
                }

                for (k=0; k<bm->wcnz; k++)
                    physprocess[2][b] += bm->wctr[b][k][Chl_a_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));

                if ( verbose > 2) {
                    for (k=0; k<3; k++)
                        fprintf(ofp,"physprocess[%d][%d]: %e\n", k, b, physprocess[k][b]);
                }



                /**
                Water column biomass data - water column microphytobenthos omitted
                */
                for(k=0; k<bm->wcnz; k++){
                	biolbiom[PLinv_id][b] += bm->wctr[b][k][FunctGroupArray[PLguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[PSinv_id][b] += bm->wctr[b][k][FunctGroupArray[PSguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[DFinv_id][b] += bm->wctr[b][k][FunctGroupArray[DFguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[ZSinv_id][b] += bm->wctr[b][k][FunctGroupArray[ZSguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[ZMinv_id][b] += bm->wctr[b][k][FunctGroupArray[ZMguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[ZGinv_id][b] += bm->wctr[b][k][FunctGroupArray[ZGguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[PBinv_id][b] += bm->wctr[b][k][FunctGroupArray[PBguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[DLinv_id][b] += bm->wctr[b][k][FunctGroupArray[DLguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[DRinv_id][b] += bm->wctr[b][k][FunctGroupArray[DRguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                	biolbiom[DCinv_id][b] += bm->wctr[b][k][FunctGroupArray[DCguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                }


            }

            /*for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
                if (FunctGroupArray[sp].isVertebrate == FALSE) {
                    for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

                        switch (FunctGroupArray[sp].invert_type) {
                        case SED_BACT:
                        case SM_INF:
                        case LG_INF:
                            if (bm->flagecosysassess)
                                for (k=0; k<bm->sednz; k++)
                                    biolbiom[sp][b] += bm->sedtr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].sm.dz[k];

                            break;
                        case PHYTOBEN:
                            if (bm->flagecosysassess) {
                                if (FunctGroupArray[sp].habitat_type == SED)
                                    for (k=0; k<bm->sednz; k++)
                                        biolbiom[sp][b] += bm->sedtr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].sm.dz[k];

                                else
                                    biolbiom[sp][b] += bm->epi[b][FunctGroupArray[sp].totNTracers[cohort]];
                            }
                            break;
                        case RET_DET:
                        case LAB_DET:
                            if (bm->flagecosysassess) {
                                if (FunctGroupArray[sp].habitat_type == SED)
                                    for (k=0; k<bm->sednz; k++)
                                        biolbiom[sp][b] += bm->sedtr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].sm.dz[k];
                                else
                                    for (k=0; k<bm->wcnz; k++)
                                        biolbiom[sp][b] += bm->wctr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].dz[k];
                            }
                            break;
                        case SED_EP_FF:
                        case MOB_EP_OTHER:
                            biolbiom[sp][b] += bm->epi[b][FunctGroupArray[sp].totNTracers[cohort]];
                            break;

                        case LG_ZOO:
                            for (k=0; k<bm->wcnz; k++) {
                                if (FunctGroupArray[sp].isHarvested == TRUE)
                                    biolbiom[sp][b] += bm->wctr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].dz[k];
                                else
                                    if (bm->flagecosysassess)
                                        biolbiom[sp][b] += bm->wctr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].dz[k];
                            }
                            break;
                        case SM_ZOO:
                        case LG_PHY:
                        case SM_PHY:
                        case PL_BACT:
                            for (k=0; k<bm->wcnz; k++) {
                                if (bm->flagecosysassess)
                                    biolbiom[sp][b] += bm->wctr[b][k][FunctGroupArray[sp].totNTracers[cohort]] * bm->boxes[b].dz[k];
                            }

                            break;
                        case CEP:
                        case PWN:
                            for (k=0; k<bm->wcnz; k++) {
                                biolbiom[sp][b] += bm->wctr[b][k][FunctGroupArray[sp].totNTracers[cohort]]  * bm->boxes[b].dz[k];
                            }
                            break;
                        case SED_EP_OTHER:
                            // Do nothing.
                            break;

                        }
                    }
                }
            }
*/

            /* Sediment biomass data */
            for (k=0; k<bm->sednz; k++) {
                if (bm->flagecosysassess) {
                    biolbiom[BBinv_id][b] += bm->sedtr[b][k][FunctGroupArray[BBguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[BOinv_id][b] += bm->sedtr[b][k][FunctGroupArray[BOguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[BDinv_id][b] += bm->sedtr[b][k][FunctGroupArray[BDguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[BCinv_id][b] += bm->sedtr[b][k][FunctGroupArray[BCguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[MBinv_id][b] += bm->sedtr[b][k][FunctGroupArray[MBguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[DLsedinv_id][b] += bm->sedtr[b][k][FunctGroupArray[DLguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[DRsedinv_id][b] += bm->sedtr[b][k][FunctGroupArray[DRguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                    biolbiom[DCsedinv_id][b] += bm->sedtr[b][k][FunctGroupArray[DCguild_id].totNTracers[0]] * bm->boxes[b].sm.dz[k];
                }
            }

            /* Epibenthic biomass data */

//             if(bm->flagecosysassess){
//                biolbiom[MAinv_id][b] += bm->epi[b][Macroalgae_N_i];
//                biolbiom[SGinv_id][b] += bm->epi[b][Seagrass_N_i];
//            }
//
//            biolbiom[BFSinv_id][b] += bm->epi[b][Filter_Shallow_N_i];
//            biolbiom[BFFinv_id][b] += bm->epi[b][Filter_Other_N_i];
//            biolbiom[BFDinv_id][b] += bm->epi[b][Filter_Deep_N_i];
//            biolbiom[BGinv_id][b] += bm->epi[b][Benthic_grazer_N_i];
//
//            biolbiom[BMSinv_id][b] += bm->epi[b][Macrobenth_Shallow_N_i];
//            biolbiom[BMLinv_id][b] += bm->epi[b][Megazoobenthos_N_i];
//            biolbiom[BMDinv_id][b] += bm->epi[b][Macrobenth_Deep_N_i];

            if(bm->flagecosysassess){
            	biolbiom[MAinv_id][b] += bm->epi[b][FunctGroupArray[MAguild_id].totNTracers[0]];
            	for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
            		biolbiom[SGinv_id][b] += bm->epi[b][FunctGroupArray[SGguild_id].totNTracers[cohort]];
            	}
            }

            biolbiom[BFSinv_id][b] += bm->epi[b][FunctGroupArray[BFSguild_id].totNTracers[0]];
            biolbiom[BFFinv_id][b] += bm->epi[b][FunctGroupArray[BFFguild_id].totNTracers[0]];
            biolbiom[BFDinv_id][b] += bm->epi[b][FunctGroupArray[BFDguild_id].totNTracers[0]];
            biolbiom[BGinv_id][b] += bm->epi[b][FunctGroupArray[BGguild_id].totNTracers[0]];

            biolbiom[BMSinv_id][b] += bm->epi[b][FunctGroupArray[BMSguild_id].totNTracers[0]];
            biolbiom[BMLinv_id][b] += bm->epi[b][FunctGroupArray[BMLguild_id].totNTracers[0]];
            biolbiom[BMDinv_id][b] += bm->epi[b][FunctGroupArray[BMDguild_id].totNTracers[0]];

            for (k=0; k<bm->wcnz; k++) {
                /* Potentially harvested invertebrates */
                biolbiom[ZLinv_id][b] += bm->wctr[b][k][FunctGroupArray[ZLguild_id].totNTracers[0]] * bm->boxes[b].dz[k];
                biolbiom[CEPinv_id][b] += (bm->wctr[b][k][FunctGroupArray[CEPguild_id].totNTracers[0]] + bm->wctr[b][k][FunctGroupArray[CEPguild_id].totNTracers[1]]) * bm->boxes[b].dz[k];
                biolbiom[PWNinv_id][b] += (bm->wctr[b][k][FunctGroupArray[PWNguild_id].totNTracers[0]] + bm->wctr[b][k][FunctGroupArray[PWNguild_id].totNTracers[1]]) * bm->boxes[b].dz[k];


                /** Stock and data - rest of observer data below in "sed" section **/
                /* Vertebrates */
                for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
                    if (FunctGroupArray[sp].isVertebrate == TRUE) {
                        for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {

                            biolVERTinfo[bstruct_id][sp][cohort][b] += bm->wctr[b][k][FunctGroupArray[sp].structNTracers[cohort]] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
                            biolVERTinfo[bres_id][sp][cohort][b] += bm->wctr[b][k][FunctGroupArray[sp].resNTracers[cohort]] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
                            biolVERTinfo[bstocknums_id][sp][cohort][b] += bm->wctr[b][k][FunctGroupArray[sp].NumsTracers[cohort]];

							//fprintf(ofp,"Time: %e, %s-%d in box %d-%d SN: %e (realSN: %e, dz: %e, depth: %e), RN: %e (realRN: %e), nums: %e (realNums: %e)\n",
							//	bm->dayt, bm->spNAME[sp], cohort, b, k, biolVERTinfo[bstruct_id][sp][cohort][b], bm->wctr[b][k][FunctGroupArray[sp].structNTracers[cohort]], bm->boxes[b].dz[k], phys[wc_depth_id][b], biolVERTinfo[bres_id][sp][cohort][b], bm->wctr[b][k][FunctGroupArray[sp].resNTracers[cohort]], biolVERTinfo[bstocknums_id][sp][cohort][b], bm->wctr[b][k][FunctGroupArray[sp].NumsTracers[cohort]]);


							/* Store representative boxes */
							if((biolVERTinfo[bstruct_id][sp][cohort][b]) && (biolVERTinfo[bres_id][sp][cohort][b]) && (biolVERTinfo[bstocknums_id][sp][cohort][b])){
								if(cohort < bm->SP_prms[sp][age_mat_id]){
									bm->rep_box_of_zone[sp][z][juv_id] = b;
								} else {
									bm->rep_box_of_zone[sp][z][adult_id] = b;
								}
							}
                        }
                    }
                }
            }



            if ( verbose > 2) {
                if (bm->flagecosysassess) {
                    for (k=0; k<bm->K_num_invert; k++)
                        fprintf(ofp,"biolbiom[%d][%d]: %e\n", k, b, biolbiom[k][b]);
                }

                for (k=0; k<bm->K_num_vert_sp; k++)
                    for (z=0; z<bm->K_num_cohorts; z++)
                        for (ij=0; ij<7; ij++)
                            fprintf(ofp,"biolVERT[%d][%d][%d][%d]: %f\n",
                                    ij, k, z, b, biolVERTinfo[ij][k][z][b]);
            }

            /** Production and consumption data - i.e. fisheries independent data **/
            if (bm->flagecosysassess) {

                /* Invertebrates */
               /* for (sp = 0; sp < bm->K_num_tot_sp; sp++) {

                    if (FunctGroupArray[sp].isVertebrate == FALSE) {
                        if(FunctGroupArray[sp].invert_type != RET_DET && FunctGroupArray[sp].invert_type != LAB_DET) {
                            switch (FunctGroupArray[sp].habitat_type) {
                            case WC:
                                biolprod[sp][b] += bm->diagnost[b][FunctGroupArray[sp].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                                break;
                            case SED:
                                biolprod[sp][b] += bm->diagnost[b][FunctGroupArray[sp].prodnTracers[0]] *  sed_dz;
                                break;

                            case EPIFAUNA:
                                biolprod[sp][b] += bm->diagnost[b][FunctGroupArray[sp].prodnTracers[0]];
                                break;
                            }
                        }

                        if (
                            FunctGroupArray[sp].invert_type != RET_DET &&
                                FunctGroupArray[sp].invert_type != LAB_DET &&
                                FunctGroupArray[sp].invert_type != PHYTOBEN
                            ) {
                            switch (FunctGroupArray[sp].habitat_type) {
                            case WC:

                                bioleat[sp][b] += bm->diagnost[b][FunctGroupArray[sp].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                                break;
                            case SED:
                                bioleat[sp][b] += bm->diagnost[b][FunctGroupArray[sp].GrazingTracers[0]] *  sed_dz;
                                break;

                            case EPIFAUNA:
                                bioleat[sp][b] += bm->diagnost[b][FunctGroupArray[sp].GrazingTracers[0]];
                                break;
                            }
                        }
                    }
                }
*/

                biolprod[PLinv_id][b] += bm->diagnost[b][FunctGroupArray[PLguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[PSinv_id][b] += bm->diagnost[b][FunctGroupArray[PSguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[DFinv_id][b] += bm->diagnost[b][FunctGroupArray[DFguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[ZSinv_id][b] += bm->diagnost[b][FunctGroupArray[ZSguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[ZMinv_id][b] += bm->diagnost[b][FunctGroupArray[ZMguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[ZLinv_id][b] += bm->diagnost[b][FunctGroupArray[ZLguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[ZGinv_id][b] += bm->diagnost[b][FunctGroupArray[ZGguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[CEPinv_id][b] += bm->diagnost[b][FunctGroupArray[CEPguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[PWNinv_id][b] += bm->diagnost[b][FunctGroupArray[PWNguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);
                biolprod[PBinv_id][b] += bm->diagnost[b][FunctGroupArray[PBguild_id].prodnTracers[0]] * (-1.0 * bm->boxes[b].botz);

                biolprod[MBinv_id][b] += bm->diagnost[b][FunctGroupArray[MBguild_id].prodnTracers[0]] * sed_dz;
                biolprod[BBinv_id][b] += bm->diagnost[b][FunctGroupArray[BBguild_id].prodnTracers[0]] * sed_dz;
                biolprod[BOinv_id][b] += bm->diagnost[b][FunctGroupArray[BOguild_id].prodnTracers[0]] * sed_dz;
                biolprod[BDinv_id][b] += bm->diagnost[b][FunctGroupArray[BDguild_id].prodnTracers[0]] * sed_dz;
                biolprod[BCinv_id][b] += bm->diagnost[b][FunctGroupArray[BCguild_id].prodnTracers[0]] * sed_dz;
                biolprod[SGinv_id][b] += bm->diagnost[b][FunctGroupArray[SGguild_id].prodnTracers[0]];
                biolprod[MAinv_id][b] += bm->diagnost[b][FunctGroupArray[MAguild_id].prodnTracers[0]];
                biolprod[BGinv_id][b] += bm->diagnost[b][FunctGroupArray[BGguild_id].prodnTracers[0]];
                biolprod[BMSinv_id][b] += bm->diagnost[b][FunctGroupArray[BMSguild_id].prodnTracers[0]];
                biolprod[BMDinv_id][b] += bm->diagnost[b][FunctGroupArray[BMDguild_id].prodnTracers[0]];
                biolprod[BMLinv_id][b] += bm->diagnost[b][FunctGroupArray[BMLguild_id].prodnTracers[0]];
                biolprod[BFSinv_id][b] += bm->diagnost[b][FunctGroupArray[BFSguild_id].prodnTracers[0]];
                biolprod[BFFinv_id][b] += bm->diagnost[b][FunctGroupArray[BFFguild_id].prodnTracers[0]];
                biolprod[BFDinv_id][b] += bm->diagnost[b][FunctGroupArray[BFDguild_id].prodnTracers[0]];

                bioleat[PBeat_id][b] += bm->diagnost[b][FunctGroupArray[PBguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                bioleat[ZSeat_id][b] += bm->diagnost[b][FunctGroupArray[ZSguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                bioleat[ZMeat_id][b] += bm->diagnost[b][FunctGroupArray[ZMguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                bioleat[ZLeat_id][b] += bm->diagnost[b][FunctGroupArray[ZLguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                bioleat[ZGeat_id][b] += bm->diagnost[b][FunctGroupArray[ZGguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                bioleat[CEPeat_id][b] += bm->diagnost[b][FunctGroupArray[CEPguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);
                bioleat[PWNeat_id][b] += bm->diagnost[b][FunctGroupArray[PWNguild_id].GrazingTracers[0]] * (-1.0 * bm->boxes[b].botz);

                bioleat[BBeat_id][b] += bm->diagnost[b][FunctGroupArray[BBguild_id].GrazingTracers[0]] * sed_dz;
                bioleat[BOeat_id][b] += bm->diagnost[b][FunctGroupArray[BOguild_id].GrazingTracers[0]] * sed_dz;
                bioleat[BDeat_id][b] += bm->diagnost[b][FunctGroupArray[BDguild_id].GrazingTracers[0]] * sed_dz;
                bioleat[BCeat_id][b] += bm->diagnost[b][FunctGroupArray[BCguild_id].GrazingTracers[0]] * sed_dz;
                bioleat[BGeat_id][b] += bm->diagnost[b][FunctGroupArray[BGguild_id].GrazingTracers[0]];
                bioleat[BMSeat_id][b] += bm->diagnost[b][FunctGroupArray[BMSguild_id].GrazingTracers[0]];
                bioleat[BMDeat_id][b] += bm->diagnost[b][FunctGroupArray[BMDguild_id].GrazingTracers[0]];
                bioleat[BMLeat_id][b] += bm->diagnost[b][FunctGroupArray[BMLguild_id].GrazingTracers[0]];
                bioleat[BFSeat_id][b] += bm->diagnost[b][FunctGroupArray[BFSguild_id].GrazingTracers[0]];
                bioleat[BFFeat_id][b] += bm->diagnost[b][FunctGroupArray[BFFguild_id].GrazingTracers[0]];
                bioleat[BFDeat_id][b] += bm->diagnost[b][FunctGroupArray[BFDguild_id].GrazingTracers[0]];

                for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
                    if (FunctGroupArray[sp].isVertebrate == TRUE) {
                        for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++) {
                            biolVERTinfo[bprod_id][sp][cohort][b] += bm->diagnost[b][FunctGroupArray[sp].GrowthTracers[cohort]] * biolVERTinfo[bstocknums_id][sp][cohort][b] * (-1.0 * bm->boxes[b].botz);
                            biolVERTinfo[beat_id][sp][cohort][b] += bm->diagnost[b][FunctGroupArray[sp].EatTracers[cohort]] * (-1.0 * bm->boxes[b].botz);
                        }
                    }
                }

                if ( verbose > 2) {
                    for (k=0; k<bm->K_num_prod; k++)
                        fprintf(ofp,"biolprod[%d][%d]: %e\n", k, b, biolprod[k][b]);
                    for (k=0; k<bm->K_num_eat; k++)
                        fprintf(ofp,"bioleat[%d][%d]: %e\n", k, b, bioleat[k][b]);
                }
            }

            /** Harvest data - this is not actually entered/read-in here. Instead for
            	commerical and recreational catch data, effort data and discard data
            	use bm->CumCatch, bm->CumEffort, bm->CumDiscards
            **/

            /** Observer data - use this to feed cumulative catch, discards etc size data,
            	for "by fishery" results use bm->SizeCatch and bm->SizeDiscard instead
            	(i.e. do data generation straight off them without going via biolVERTinfo)
            **/
            if (bm->flagobsdata) {
                for (k=0; k<bm->K_num_vert_sp; k++) {
                    for (ij=0; ij<bm->K_num_cohorts; ij++) {
                        for (nf=0; nf<bm->K_num_fisheries; nf++) {
                            /* Cumulative catch size data  */
                            biolVERTinfo[bcatchnums_id][k][ij][b] += bm->SizeCatch[k][ij][nf][b];
                            /* Cumulative discards size data */
                            biolVERTinfo[bdiscards_id][k][ij][b] += bm->SizeDiscard[k][ij][nf][b];
                        }
                    }
				}
            }
        }
    }

    return;
}
