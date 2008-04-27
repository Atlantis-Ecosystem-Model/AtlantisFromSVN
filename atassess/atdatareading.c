/*********************************************************************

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

	if( (verbose > 1) )
		fprintf(stderr,"Initialise data arrays\n");

	for(b=0; b<bm->nbox; b++){
		for(k=0; k<3; k++)
			physprocess[k][b] = 0.0;
		for(k=0; k<9; k++)
			phys[k][b] = 0.0;
		for(k=0; k<bm->K_num_invert+bm->K_num_detritus; k++)
			biolbiom[k][b] = 0.0;
		for(k=0; k<bm->K_num_prod; k++)
			biolprod[k][b] = 0.0;
		for(k=0; k<bm->K_num_eat; k++)
			bioleat[k][b] = 0.0;
		for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
			for(k=0; k<bm->K_num_vert_sp; k++){
				for(j=0; j<7; j++){
 					biolVERTinfo[j][k][chrt][b] = 0.0;
				}
			}
		}
	}
	
	return;
}

void PopulateArrays(MSEBoxModel *bm, FILE *ofp)
/* Transfers read in data from netcdf file to appropriate data arrays
As assumes only want info per area, with no consideration of depth,
values are read in and averaged or totalled ignoring depth structure.
*/
{
    int b = 0, k = 0, z = 0, smtopk = 0, ij = 0, nf = 0;
	double sed_dz = 0;
	
	for(b=0; b<bm->nbox; b++){
		if( bm->boxes[b].type != BOUNDARY ) {
			smtopk = bm->boxes[b].sm.topk;
		
		/* Get areas and depths */
			sed_dz = 0;
			for(k=0; k<bm->boxes[b].sm.nz; k++){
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

		Note that identity of samplephys[i] = phys[i-2] 
		so samplephys[0] = phys[2] = salinity 
		etc
		
		*/
			if(bm->flagecosysassess){
				for(k=0; k<bm->boxes[b].nz; k++){
					phys[wc_depth_id][b] += bm->boxes[b].dz[k];
				}
				
				for(k=0; k<bm->boxes[b].sm.nz; k++){
					phys[sed_depth_id][b] += bm->boxes[b].sm.dz[k];
					phys[light_sed_id][b] += bm->sedtr[b][k][Light_i];
					phys[o2_sed_id][b] += bm->sedtr[b][k][Oxygen_i];
				}

				for(k=0; k<bm->wcnz; k++){
					phys[salinity_id][b] += bm->wctr[b][k][Salinity_i];
					phys[light_wc_id][b] += bm->wctr[b][k][Light_i];
					phys[don_wc_id][b] += bm->wctr[b][k][DON_i];
					phys[din_wc_id][b] += (bm->wctr[b][k][NH3_i] + bm->wctr[b][k][NO3_i]);
					phys[vol_id][b] += bm->boxes[b].volume[k];
				}
			
		
		/* If verbose enough read back the data values */
				if( verbose > 2){
					for(k=0; k<9; k++)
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
				for(k=0; k<bm->sednz; k++){
					physprocess[0][b] += bm->sedtr[b][k][Denitrification_i];
					physprocess[1][b] += bm->sedtr[b][k][Nitrification_i];
				}
				
				for(k=0; k<bm->wcnz; k++)
					physprocess[2][b] += bm->wctr[b][k][Chl_a_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
  
				if( verbose > 2){
					for(k=0; k<3; k++)
						fprintf(ofp,"physprocess[%d][%d]: %e\n", k, b, physprocess[k][b]);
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

		/**
		Water column biomass data - water column microphytobenthos omitted
		*/
				for(k=0; k<bm->wcnz; k++){
					biolbiom[PLinv_id][b] += bm->wctr[b][k][Diatom_N_i] * bm->boxes[b].dz[k];
					biolbiom[PSinv_id][b] += bm->wctr[b][k][PicoPhytopl_N_i] * bm->boxes[b].dz[k];
					biolbiom[DFinv_id][b] += bm->wctr[b][k][DinoFlag_N_i] * bm->boxes[b].dz[k];
					biolbiom[ZSinv_id][b] += bm->wctr[b][k][MicroZoo_N_i] * bm->boxes[b].dz[k];
					biolbiom[ZMinv_id][b] += bm->wctr[b][k][Zoo_N_i] * bm->boxes[b].dz[k];
					biolbiom[ZGinv_id][b] += bm->wctr[b][k][Gelat_Zoo_N_i] * bm->boxes[b].dz[k];
					biolbiom[PBinv_id][b] += bm->wctr[b][k][Pelag_Bact_N_i] * bm->boxes[b].dz[k];
					biolbiom[DLinv_id][b] += bm->wctr[b][k][Lab_Det_N_i] * bm->boxes[b].dz[k];
					biolbiom[DRinv_id][b] += bm->wctr[b][k][Ref_Det_N_i] * bm->boxes[b].dz[k];
					biolbiom[DCinv_id][b] += bm->wctr[b][k][Carrion_N_i] * bm->boxes[b].dz[k];
				}
			}

			for(k=0; k<bm->wcnz; k++){
				/* Potentially harvested invertebrates */
				biolbiom[ZLinv_id][b] += bm->wctr[b][k][Carniv_Zoo_N_i] * bm->boxes[b].dz[k];
				biolbiom[CEPinv_id][b] += (bm->wctr[b][k][Cephalopod_N1_i] + bm->wctr[b][k][Cephalopod_N2_i]) * bm->boxes[b].dz[k];
				biolbiom[PWNinv_id][b] += (bm->wctr[b][k][Prawn_N1_i] + bm->wctr[b][k][Prawn_N2_i]) * bm->boxes[b].dz[k];
				
				/** Stock and data - rest of observer data below in "sed" section **/
				/* Large planktivores */
				biolVERTinfo[bstruct_id][FPL_id][0][b] += bm->wctr[b][k][Planktiv_L_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][1][b] += bm->wctr[b][k][Planktiv_L_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][2][b] += bm->wctr[b][k][Planktiv_L_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][3][b] += bm->wctr[b][k][Planktiv_L_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][4][b] += bm->wctr[b][k][Planktiv_L_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][5][b] += bm->wctr[b][k][Planktiv_L_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][6][b] += bm->wctr[b][k][Planktiv_L_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][7][b] += bm->wctr[b][k][Planktiv_L_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][8][b] += bm->wctr[b][k][Planktiv_L_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPL_id][9][b] += bm->wctr[b][k][Planktiv_L_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][0][b] += bm->wctr[b][k][Planktiv_L_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][1][b] += bm->wctr[b][k][Planktiv_L_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][2][b] += bm->wctr[b][k][Planktiv_L_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][3][b] += bm->wctr[b][k][Planktiv_L_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][4][b] += bm->wctr[b][k][Planktiv_L_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][5][b] += bm->wctr[b][k][Planktiv_L_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][6][b] += bm->wctr[b][k][Planktiv_L_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][7][b] += bm->wctr[b][k][Planktiv_L_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][8][b] += bm->wctr[b][k][Planktiv_L_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPL_id][9][b] += bm->wctr[b][k][Planktiv_L_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FPL_id][0][b] += bm->wctr[b][k][Planktiv_L_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][1][b] += bm->wctr[b][k][Planktiv_L_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][2][b] += bm->wctr[b][k][Planktiv_L_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][3][b] += bm->wctr[b][k][Planktiv_L_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][4][b] += bm->wctr[b][k][Planktiv_L_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][5][b] += bm->wctr[b][k][Planktiv_L_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][6][b] += bm->wctr[b][k][Planktiv_L_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][7][b] += bm->wctr[b][k][Planktiv_L_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][8][b] += bm->wctr[b][k][Planktiv_L_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FPL_id][9][b] += bm->wctr[b][k][Planktiv_L_Fish10_Nums_i];
				
				/* Small planktivores */
				biolVERTinfo[bstruct_id][FPS_id][0][b] += bm->wctr[b][k][Planktiv_S_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][1][b] += bm->wctr[b][k][Planktiv_S_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][2][b] += bm->wctr[b][k][Planktiv_S_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][3][b] += bm->wctr[b][k][Planktiv_S_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][4][b] += bm->wctr[b][k][Planktiv_S_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][5][b] += bm->wctr[b][k][Planktiv_S_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][6][b] += bm->wctr[b][k][Planktiv_S_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][7][b] += bm->wctr[b][k][Planktiv_S_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][8][b] += bm->wctr[b][k][Planktiv_S_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPS_id][9][b] += bm->wctr[b][k][Planktiv_S_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][0][b] += bm->wctr[b][k][Planktiv_S_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][1][b] += bm->wctr[b][k][Planktiv_S_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][2][b] += bm->wctr[b][k][Planktiv_S_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][3][b] += bm->wctr[b][k][Planktiv_S_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][4][b] += bm->wctr[b][k][Planktiv_S_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][5][b] += bm->wctr[b][k][Planktiv_S_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][6][b] += bm->wctr[b][k][Planktiv_S_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][7][b] += bm->wctr[b][k][Planktiv_S_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][8][b] += bm->wctr[b][k][Planktiv_S_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPS_id][9][b] += bm->wctr[b][k][Planktiv_S_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FPS_id][0][b] += bm->wctr[b][k][Planktiv_S_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][1][b] += bm->wctr[b][k][Planktiv_S_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][2][b] += bm->wctr[b][k][Planktiv_S_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][3][b] += bm->wctr[b][k][Planktiv_S_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][4][b] += bm->wctr[b][k][Planktiv_S_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][5][b] += bm->wctr[b][k][Planktiv_S_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][6][b] += bm->wctr[b][k][Planktiv_S_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][7][b] += bm->wctr[b][k][Planktiv_S_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][8][b] += bm->wctr[b][k][Planktiv_S_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FPS_id][9][b] += bm->wctr[b][k][Planktiv_S_Fish10_Nums_i];
				
				/* Other planktivores */
				biolVERTinfo[bstruct_id][FPO_id][0][b] += bm->wctr[b][k][Planktiv_O_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][1][b] += bm->wctr[b][k][Planktiv_O_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][2][b] += bm->wctr[b][k][Planktiv_O_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][3][b] += bm->wctr[b][k][Planktiv_O_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][4][b] += bm->wctr[b][k][Planktiv_O_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][5][b] += bm->wctr[b][k][Planktiv_O_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][6][b] += bm->wctr[b][k][Planktiv_O_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][7][b] += bm->wctr[b][k][Planktiv_O_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][8][b] += bm->wctr[b][k][Planktiv_O_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FPO_id][9][b] += bm->wctr[b][k][Planktiv_O_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][0][b] += bm->wctr[b][k][Planktiv_O_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][1][b] += bm->wctr[b][k][Planktiv_O_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][2][b] += bm->wctr[b][k][Planktiv_O_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][3][b] += bm->wctr[b][k][Planktiv_O_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][4][b] += bm->wctr[b][k][Planktiv_O_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][5][b] += bm->wctr[b][k][Planktiv_O_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][6][b] += bm->wctr[b][k][Planktiv_O_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][7][b] += bm->wctr[b][k][Planktiv_O_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][8][b] += bm->wctr[b][k][Planktiv_O_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FPO_id][9][b] += bm->wctr[b][k][Planktiv_O_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FPO_id][0][b] += bm->wctr[b][k][Planktiv_O_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][1][b] += bm->wctr[b][k][Planktiv_O_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][2][b] += bm->wctr[b][k][Planktiv_O_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][3][b] += bm->wctr[b][k][Planktiv_O_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][4][b] += bm->wctr[b][k][Planktiv_O_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][5][b] += bm->wctr[b][k][Planktiv_O_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][6][b] += bm->wctr[b][k][Planktiv_O_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][7][b] += bm->wctr[b][k][Planktiv_O_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][8][b] += bm->wctr[b][k][Planktiv_O_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FPO_id][9][b] += bm->wctr[b][k][Planktiv_O_Fish10_Nums_i];

				/* Deep piscivores */
				biolVERTinfo[bstruct_id][FVD_id][0][b] += bm->wctr[b][k][Pisciv_D_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][1][b] += bm->wctr[b][k][Pisciv_D_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][2][b] += bm->wctr[b][k][Pisciv_D_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][3][b] += bm->wctr[b][k][Pisciv_D_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][4][b] += bm->wctr[b][k][Pisciv_D_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][5][b] += bm->wctr[b][k][Pisciv_D_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][6][b] += bm->wctr[b][k][Pisciv_D_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][7][b] += bm->wctr[b][k][Pisciv_D_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][8][b] += bm->wctr[b][k][Pisciv_D_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVD_id][9][b] += bm->wctr[b][k][Pisciv_D_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][0][b] += bm->wctr[b][k][Pisciv_D_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][1][b] += bm->wctr[b][k][Pisciv_D_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][2][b] += bm->wctr[b][k][Pisciv_D_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][3][b] += bm->wctr[b][k][Pisciv_D_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][4][b] += bm->wctr[b][k][Pisciv_D_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][5][b] += bm->wctr[b][k][Pisciv_D_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][6][b] += bm->wctr[b][k][Pisciv_D_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][7][b] += bm->wctr[b][k][Pisciv_D_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][8][b] += bm->wctr[b][k][Pisciv_D_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVD_id][9][b] += bm->wctr[b][k][Pisciv_D_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FVD_id][0][b] += bm->wctr[b][k][Pisciv_D_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][1][b] += bm->wctr[b][k][Pisciv_D_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][2][b] += bm->wctr[b][k][Pisciv_D_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][3][b] += bm->wctr[b][k][Pisciv_D_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][4][b] += bm->wctr[b][k][Pisciv_D_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][5][b] += bm->wctr[b][k][Pisciv_D_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][6][b] += bm->wctr[b][k][Pisciv_D_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][7][b] += bm->wctr[b][k][Pisciv_D_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][8][b] += bm->wctr[b][k][Pisciv_D_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FVD_id][9][b] += bm->wctr[b][k][Pisciv_D_Fish10_Nums_i];
				
				/* Vulnerable piscivores */
				biolVERTinfo[bstruct_id][FVV_id][0][b] += bm->wctr[b][k][Pisciv_V_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][1][b] += bm->wctr[b][k][Pisciv_V_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][2][b] += bm->wctr[b][k][Pisciv_V_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][3][b] += bm->wctr[b][k][Pisciv_V_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][4][b] += bm->wctr[b][k][Pisciv_V_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][5][b] += bm->wctr[b][k][Pisciv_V_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][6][b] += bm->wctr[b][k][Pisciv_V_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][7][b] += bm->wctr[b][k][Pisciv_V_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][8][b] += bm->wctr[b][k][Pisciv_V_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVV_id][9][b] += bm->wctr[b][k][Pisciv_V_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][0][b] += bm->wctr[b][k][Pisciv_V_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][1][b] += bm->wctr[b][k][Pisciv_V_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][2][b] += bm->wctr[b][k][Pisciv_V_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][3][b] += bm->wctr[b][k][Pisciv_V_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][4][b] += bm->wctr[b][k][Pisciv_V_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][5][b] += bm->wctr[b][k][Pisciv_V_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][6][b] += bm->wctr[b][k][Pisciv_V_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][7][b] += bm->wctr[b][k][Pisciv_V_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][8][b] += bm->wctr[b][k][Pisciv_V_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVV_id][9][b] += bm->wctr[b][k][Pisciv_V_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FVV_id][0][b] += bm->wctr[b][k][Pisciv_V_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][1][b] += bm->wctr[b][k][Pisciv_V_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][2][b] += bm->wctr[b][k][Pisciv_V_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][3][b] += bm->wctr[b][k][Pisciv_V_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][4][b] += bm->wctr[b][k][Pisciv_V_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][5][b] += bm->wctr[b][k][Pisciv_V_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][6][b] += bm->wctr[b][k][Pisciv_V_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][7][b] += bm->wctr[b][k][Pisciv_V_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][8][b] += bm->wctr[b][k][Pisciv_V_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FVV_id][9][b] += bm->wctr[b][k][Pisciv_V_Fish10_Nums_i];
				
				/* Shallow piscivores */
				biolVERTinfo[bstruct_id][FVS_id][0][b] += bm->wctr[b][k][Pisciv_S_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][1][b] += bm->wctr[b][k][Pisciv_S_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][2][b] += bm->wctr[b][k][Pisciv_S_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][3][b] += bm->wctr[b][k][Pisciv_S_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][4][b] += bm->wctr[b][k][Pisciv_S_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][5][b] += bm->wctr[b][k][Pisciv_S_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][6][b] += bm->wctr[b][k][Pisciv_S_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][7][b] += bm->wctr[b][k][Pisciv_S_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][8][b] += bm->wctr[b][k][Pisciv_S_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVS_id][9][b] += bm->wctr[b][k][Pisciv_S_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][0][b] += bm->wctr[b][k][Pisciv_S_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][1][b] += bm->wctr[b][k][Pisciv_S_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][2][b] += bm->wctr[b][k][Pisciv_S_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][3][b] += bm->wctr[b][k][Pisciv_S_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][4][b] += bm->wctr[b][k][Pisciv_S_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][5][b] += bm->wctr[b][k][Pisciv_S_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][6][b] += bm->wctr[b][k][Pisciv_S_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][7][b] += bm->wctr[b][k][Pisciv_S_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][8][b] += bm->wctr[b][k][Pisciv_S_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVS_id][9][b] += bm->wctr[b][k][Pisciv_S_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FVS_id][0][b] += bm->wctr[b][k][Pisciv_S_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][1][b] += bm->wctr[b][k][Pisciv_S_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][2][b] += bm->wctr[b][k][Pisciv_S_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][3][b] += bm->wctr[b][k][Pisciv_S_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][4][b] += bm->wctr[b][k][Pisciv_S_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][5][b] += bm->wctr[b][k][Pisciv_S_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][6][b] += bm->wctr[b][k][Pisciv_S_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][7][b] += bm->wctr[b][k][Pisciv_S_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][8][b] += bm->wctr[b][k][Pisciv_S_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FVS_id][9][b] += bm->wctr[b][k][Pisciv_S_Fish10_Nums_i];

				/* Large piscivores */
				biolVERTinfo[bstruct_id][FVT_id][0][b] += bm->wctr[b][k][Pisciv_T_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][1][b] += bm->wctr[b][k][Pisciv_T_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][2][b] += bm->wctr[b][k][Pisciv_T_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][3][b] += bm->wctr[b][k][Pisciv_T_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][4][b] += bm->wctr[b][k][Pisciv_T_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][5][b] += bm->wctr[b][k][Pisciv_T_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][6][b] += bm->wctr[b][k][Pisciv_T_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][7][b] += bm->wctr[b][k][Pisciv_T_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][8][b] += bm->wctr[b][k][Pisciv_T_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVT_id][9][b] += bm->wctr[b][k][Pisciv_T_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][0][b] += bm->wctr[b][k][Pisciv_T_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][1][b] += bm->wctr[b][k][Pisciv_T_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][2][b] += bm->wctr[b][k][Pisciv_T_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][3][b] += bm->wctr[b][k][Pisciv_T_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][4][b] += bm->wctr[b][k][Pisciv_T_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][5][b] += bm->wctr[b][k][Pisciv_T_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][6][b] += bm->wctr[b][k][Pisciv_T_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][7][b] += bm->wctr[b][k][Pisciv_T_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][8][b] += bm->wctr[b][k][Pisciv_T_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVT_id][9][b] += bm->wctr[b][k][Pisciv_T_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FVT_id][0][b] += bm->wctr[b][k][Pisciv_T_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][1][b] += bm->wctr[b][k][Pisciv_T_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][2][b] += bm->wctr[b][k][Pisciv_T_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][3][b] += bm->wctr[b][k][Pisciv_T_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][4][b] += bm->wctr[b][k][Pisciv_T_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][5][b] += bm->wctr[b][k][Pisciv_T_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][6][b] += bm->wctr[b][k][Pisciv_T_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][7][b] += bm->wctr[b][k][Pisciv_T_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][8][b] += bm->wctr[b][k][Pisciv_T_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FVT_id][9][b] += bm->wctr[b][k][Pisciv_T_Fish10_Nums_i];

				/* Other tuna */
				biolVERTinfo[bstruct_id][FVO_id][0][b] += bm->wctr[b][k][Pisciv_O_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][1][b] += bm->wctr[b][k][Pisciv_O_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][2][b] += bm->wctr[b][k][Pisciv_O_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][3][b] += bm->wctr[b][k][Pisciv_O_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][4][b] += bm->wctr[b][k][Pisciv_O_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][5][b] += bm->wctr[b][k][Pisciv_O_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][6][b] += bm->wctr[b][k][Pisciv_O_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][7][b] += bm->wctr[b][k][Pisciv_O_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][8][b] += bm->wctr[b][k][Pisciv_O_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVO_id][9][b] += bm->wctr[b][k][Pisciv_O_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][0][b] += bm->wctr[b][k][Pisciv_O_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][1][b] += bm->wctr[b][k][Pisciv_O_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][2][b] += bm->wctr[b][k][Pisciv_O_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][3][b] += bm->wctr[b][k][Pisciv_O_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][4][b] += bm->wctr[b][k][Pisciv_O_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][5][b] += bm->wctr[b][k][Pisciv_O_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][6][b] += bm->wctr[b][k][Pisciv_O_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][7][b] += bm->wctr[b][k][Pisciv_O_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][8][b] += bm->wctr[b][k][Pisciv_O_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVO_id][9][b] += bm->wctr[b][k][Pisciv_O_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FVO_id][0][b] += bm->wctr[b][k][Pisciv_O_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][1][b] += bm->wctr[b][k][Pisciv_O_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][2][b] += bm->wctr[b][k][Pisciv_O_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][3][b] += bm->wctr[b][k][Pisciv_O_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][4][b] += bm->wctr[b][k][Pisciv_O_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][5][b] += bm->wctr[b][k][Pisciv_O_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][6][b] += bm->wctr[b][k][Pisciv_O_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][7][b] += bm->wctr[b][k][Pisciv_O_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][8][b] += bm->wctr[b][k][Pisciv_O_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FVO_id][9][b] += bm->wctr[b][k][Pisciv_O_Fish10_Nums_i];
				
				/* Other piscivores */
				biolVERTinfo[bstruct_id][FVB_id][0][b] += bm->wctr[b][k][Pisciv_B_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][1][b] += bm->wctr[b][k][Pisciv_B_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][2][b] += bm->wctr[b][k][Pisciv_B_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][3][b] += bm->wctr[b][k][Pisciv_B_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][4][b] += bm->wctr[b][k][Pisciv_B_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][5][b] += bm->wctr[b][k][Pisciv_B_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][6][b] += bm->wctr[b][k][Pisciv_B_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][7][b] += bm->wctr[b][k][Pisciv_B_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][8][b] += bm->wctr[b][k][Pisciv_B_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FVB_id][9][b] += bm->wctr[b][k][Pisciv_B_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][0][b] += bm->wctr[b][k][Pisciv_B_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][1][b] += bm->wctr[b][k][Pisciv_B_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][2][b] += bm->wctr[b][k][Pisciv_B_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][3][b] += bm->wctr[b][k][Pisciv_B_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][4][b] += bm->wctr[b][k][Pisciv_B_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][5][b] += bm->wctr[b][k][Pisciv_B_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][6][b] += bm->wctr[b][k][Pisciv_B_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][7][b] += bm->wctr[b][k][Pisciv_B_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][8][b] += bm->wctr[b][k][Pisciv_B_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FVB_id][9][b] += bm->wctr[b][k][Pisciv_B_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FVB_id][0][b] += bm->wctr[b][k][Pisciv_B_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][1][b] += bm->wctr[b][k][Pisciv_B_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][2][b] += bm->wctr[b][k][Pisciv_B_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][3][b] += bm->wctr[b][k][Pisciv_B_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][4][b] += bm->wctr[b][k][Pisciv_B_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][5][b] += bm->wctr[b][k][Pisciv_B_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][6][b] += bm->wctr[b][k][Pisciv_B_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][7][b] += bm->wctr[b][k][Pisciv_B_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][8][b] += bm->wctr[b][k][Pisciv_B_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FVB_id][9][b] += bm->wctr[b][k][Pisciv_B_Fish10_Nums_i];

				/* Benthopelagics */
				biolVERTinfo[bstruct_id][FBP_id][0][b] += bm->wctr[b][k][Benthopel_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][1][b] += bm->wctr[b][k][Benthopel_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][2][b] += bm->wctr[b][k][Benthopel_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][3][b] += bm->wctr[b][k][Benthopel_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][4][b] += bm->wctr[b][k][Benthopel_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][5][b] += bm->wctr[b][k][Benthopel_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][6][b] += bm->wctr[b][k][Benthopel_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][7][b] += bm->wctr[b][k][Benthopel_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][8][b] += bm->wctr[b][k][Benthopel_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FBP_id][9][b] += bm->wctr[b][k][Benthopel_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][0][b] += bm->wctr[b][k][Benthopel_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][1][b] += bm->wctr[b][k][Benthopel_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][2][b] += bm->wctr[b][k][Benthopel_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][3][b] += bm->wctr[b][k][Benthopel_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][4][b] += bm->wctr[b][k][Benthopel_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][5][b] += bm->wctr[b][k][Benthopel_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][6][b] += bm->wctr[b][k][Benthopel_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][7][b] += bm->wctr[b][k][Benthopel_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][8][b] += bm->wctr[b][k][Benthopel_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FBP_id][9][b] += bm->wctr[b][k][Benthopel_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FBP_id][0][b] += bm->wctr[b][k][Benthopel_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][1][b] += bm->wctr[b][k][Benthopel_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][2][b] += bm->wctr[b][k][Benthopel_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][3][b] += bm->wctr[b][k][Benthopel_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][4][b] += bm->wctr[b][k][Benthopel_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][5][b] += bm->wctr[b][k][Benthopel_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][6][b] += bm->wctr[b][k][Benthopel_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][7][b] += bm->wctr[b][k][Benthopel_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][8][b] += bm->wctr[b][k][Benthopel_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FBP_id][9][b] += bm->wctr[b][k][Benthopel_Fish10_Nums_i];

				/* Migratory mesopelagics */
				biolVERTinfo[bstruct_id][FMM_id][0][b] += bm->wctr[b][k][Mesopel_M_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][1][b] += bm->wctr[b][k][Mesopel_M_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][2][b] += bm->wctr[b][k][Mesopel_M_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][3][b] += bm->wctr[b][k][Mesopel_M_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][4][b] += bm->wctr[b][k][Mesopel_M_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][5][b] += bm->wctr[b][k][Mesopel_M_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][6][b] += bm->wctr[b][k][Mesopel_M_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][7][b] += bm->wctr[b][k][Mesopel_M_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][8][b] += bm->wctr[b][k][Mesopel_M_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMM_id][9][b] += bm->wctr[b][k][Mesopel_M_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][0][b] += bm->wctr[b][k][Mesopel_M_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][1][b] += bm->wctr[b][k][Mesopel_M_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][2][b] += bm->wctr[b][k][Mesopel_M_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][3][b] += bm->wctr[b][k][Mesopel_M_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][4][b] += bm->wctr[b][k][Mesopel_M_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][5][b] += bm->wctr[b][k][Mesopel_M_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][6][b] += bm->wctr[b][k][Mesopel_M_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][7][b] += bm->wctr[b][k][Mesopel_M_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][8][b] += bm->wctr[b][k][Mesopel_M_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMM_id][9][b] += bm->wctr[b][k][Mesopel_M_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FMM_id][0][b] += bm->wctr[b][k][Mesopel_M_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][1][b] += bm->wctr[b][k][Mesopel_M_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][2][b] += bm->wctr[b][k][Mesopel_M_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][3][b] += bm->wctr[b][k][Mesopel_M_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][4][b] += bm->wctr[b][k][Mesopel_M_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][5][b] += bm->wctr[b][k][Mesopel_M_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][6][b] += bm->wctr[b][k][Mesopel_M_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][7][b] += bm->wctr[b][k][Mesopel_M_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][8][b] += bm->wctr[b][k][Mesopel_M_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FMM_id][9][b] += bm->wctr[b][k][Mesopel_M_Fish10_Nums_i];
				
				/* Nonmigratory mesopelagics */
				biolVERTinfo[bstruct_id][FMN_id][0][b] += bm->wctr[b][k][Mesopel_N_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][1][b] += bm->wctr[b][k][Mesopel_N_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][2][b] += bm->wctr[b][k][Mesopel_N_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][3][b] += bm->wctr[b][k][Mesopel_N_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][4][b] += bm->wctr[b][k][Mesopel_N_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][5][b] += bm->wctr[b][k][Mesopel_N_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][6][b] += bm->wctr[b][k][Mesopel_N_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][7][b] += bm->wctr[b][k][Mesopel_N_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][8][b] += bm->wctr[b][k][Mesopel_N_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FMN_id][9][b] += bm->wctr[b][k][Mesopel_N_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][0][b] += bm->wctr[b][k][Mesopel_N_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][1][b] += bm->wctr[b][k][Mesopel_N_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][2][b] += bm->wctr[b][k][Mesopel_N_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][3][b] += bm->wctr[b][k][Mesopel_N_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][4][b] += bm->wctr[b][k][Mesopel_N_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][5][b] += bm->wctr[b][k][Mesopel_N_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][6][b] += bm->wctr[b][k][Mesopel_N_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][7][b] += bm->wctr[b][k][Mesopel_N_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][8][b] += bm->wctr[b][k][Mesopel_N_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FMN_id][9][b] += bm->wctr[b][k][Mesopel_N_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FMN_id][0][b] += bm->wctr[b][k][Mesopel_N_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][1][b] += bm->wctr[b][k][Mesopel_N_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][2][b] += bm->wctr[b][k][Mesopel_N_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][3][b] += bm->wctr[b][k][Mesopel_N_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][4][b] += bm->wctr[b][k][Mesopel_N_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][5][b] += bm->wctr[b][k][Mesopel_N_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][6][b] += bm->wctr[b][k][Mesopel_N_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][7][b] += bm->wctr[b][k][Mesopel_N_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][8][b] += bm->wctr[b][k][Mesopel_N_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FMN_id][9][b] += bm->wctr[b][k][Mesopel_N_Fish10_Nums_i];
				
				/* Deep demersal fish */
				biolVERTinfo[bstruct_id][FDD_id][0][b] += bm->wctr[b][k][Demersal_D_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][1][b] += bm->wctr[b][k][Demersal_D_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][2][b] += bm->wctr[b][k][Demersal_D_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][3][b] += bm->wctr[b][k][Demersal_D_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][4][b] += bm->wctr[b][k][Demersal_D_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][5][b] += bm->wctr[b][k][Demersal_D_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][6][b] += bm->wctr[b][k][Demersal_D_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][7][b] += bm->wctr[b][k][Demersal_D_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][8][b] += bm->wctr[b][k][Demersal_D_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDD_id][9][b] += bm->wctr[b][k][Demersal_D_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][0][b] += bm->wctr[b][k][Demersal_D_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][1][b] += bm->wctr[b][k][Demersal_D_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][2][b] += bm->wctr[b][k][Demersal_D_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][3][b] += bm->wctr[b][k][Demersal_D_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][4][b] += bm->wctr[b][k][Demersal_D_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][5][b] += bm->wctr[b][k][Demersal_D_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][6][b] += bm->wctr[b][k][Demersal_D_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][7][b] += bm->wctr[b][k][Demersal_D_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][8][b] += bm->wctr[b][k][Demersal_D_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDD_id][9][b] += bm->wctr[b][k][Demersal_D_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDD_id][0][b] += bm->wctr[b][k][Demersal_D_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][1][b] += bm->wctr[b][k][Demersal_D_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][2][b] += bm->wctr[b][k][Demersal_D_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][3][b] += bm->wctr[b][k][Demersal_D_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][4][b] += bm->wctr[b][k][Demersal_D_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][5][b] += bm->wctr[b][k][Demersal_D_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][6][b] += bm->wctr[b][k][Demersal_D_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][7][b] += bm->wctr[b][k][Demersal_D_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][8][b] += bm->wctr[b][k][Demersal_D_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDD_id][9][b] += bm->wctr[b][k][Demersal_D_Fish10_Nums_i];
				
				/* Shallow demersal fish */
				biolVERTinfo[bstruct_id][FDS_id][0][b] += bm->wctr[b][k][Demersal_S_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][1][b] += bm->wctr[b][k][Demersal_S_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][2][b] += bm->wctr[b][k][Demersal_S_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][3][b] += bm->wctr[b][k][Demersal_S_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][4][b] += bm->wctr[b][k][Demersal_S_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][5][b] += bm->wctr[b][k][Demersal_S_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][6][b] += bm->wctr[b][k][Demersal_S_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][7][b] += bm->wctr[b][k][Demersal_S_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][8][b] += bm->wctr[b][k][Demersal_S_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDS_id][9][b] += bm->wctr[b][k][Demersal_S_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][0][b] += bm->wctr[b][k][Demersal_S_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][1][b] += bm->wctr[b][k][Demersal_S_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][2][b] += bm->wctr[b][k][Demersal_S_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][3][b] += bm->wctr[b][k][Demersal_S_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][4][b] += bm->wctr[b][k][Demersal_S_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][5][b] += bm->wctr[b][k][Demersal_S_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][6][b] += bm->wctr[b][k][Demersal_S_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][7][b] += bm->wctr[b][k][Demersal_S_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][8][b] += bm->wctr[b][k][Demersal_S_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDS_id][9][b] += bm->wctr[b][k][Demersal_S_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDS_id][0][b] += bm->wctr[b][k][Demersal_S_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][1][b] += bm->wctr[b][k][Demersal_S_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][2][b] += bm->wctr[b][k][Demersal_S_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][3][b] += bm->wctr[b][k][Demersal_S_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][4][b] += bm->wctr[b][k][Demersal_S_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][5][b] += bm->wctr[b][k][Demersal_S_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][6][b] += bm->wctr[b][k][Demersal_S_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][7][b] += bm->wctr[b][k][Demersal_S_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][8][b] += bm->wctr[b][k][Demersal_S_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDS_id][9][b] += bm->wctr[b][k][Demersal_S_Fish10_Nums_i];
				
				/* Other shallow demersal fish */
				biolVERTinfo[bstruct_id][FDB_id][0][b] += bm->wctr[b][k][Demersal_B_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][1][b] += bm->wctr[b][k][Demersal_B_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][2][b] += bm->wctr[b][k][Demersal_B_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][3][b] += bm->wctr[b][k][Demersal_B_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][4][b] += bm->wctr[b][k][Demersal_B_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][5][b] += bm->wctr[b][k][Demersal_B_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][6][b] += bm->wctr[b][k][Demersal_B_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][7][b] += bm->wctr[b][k][Demersal_B_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][8][b] += bm->wctr[b][k][Demersal_B_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDB_id][9][b] += bm->wctr[b][k][Demersal_B_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][0][b] += bm->wctr[b][k][Demersal_B_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][1][b] += bm->wctr[b][k][Demersal_B_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][2][b] += bm->wctr[b][k][Demersal_B_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][3][b] += bm->wctr[b][k][Demersal_B_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][4][b] += bm->wctr[b][k][Demersal_B_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][5][b] += bm->wctr[b][k][Demersal_B_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][6][b] += bm->wctr[b][k][Demersal_B_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][7][b] += bm->wctr[b][k][Demersal_B_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][8][b] += bm->wctr[b][k][Demersal_B_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDB_id][9][b] += bm->wctr[b][k][Demersal_B_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDB_id][0][b] += bm->wctr[b][k][Demersal_B_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][1][b] += bm->wctr[b][k][Demersal_B_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][2][b] += bm->wctr[b][k][Demersal_B_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][3][b] += bm->wctr[b][k][Demersal_B_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][4][b] += bm->wctr[b][k][Demersal_B_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][5][b] += bm->wctr[b][k][Demersal_B_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][6][b] += bm->wctr[b][k][Demersal_B_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][7][b] += bm->wctr[b][k][Demersal_B_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][8][b] += bm->wctr[b][k][Demersal_B_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDB_id][9][b] += bm->wctr[b][k][Demersal_B_Fish10_Nums_i];
				
				/* Other deep demersal fish */
				biolVERTinfo[bstruct_id][FDC_id][0][b] += bm->wctr[b][k][Demersal_DC_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][1][b] += bm->wctr[b][k][Demersal_DC_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][2][b] += bm->wctr[b][k][Demersal_DC_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][3][b] += bm->wctr[b][k][Demersal_DC_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][4][b] += bm->wctr[b][k][Demersal_DC_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][5][b] += bm->wctr[b][k][Demersal_DC_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][6][b] += bm->wctr[b][k][Demersal_DC_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][7][b] += bm->wctr[b][k][Demersal_DC_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][8][b] += bm->wctr[b][k][Demersal_DC_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDC_id][9][b] += bm->wctr[b][k][Demersal_DC_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][0][b] += bm->wctr[b][k][Demersal_DC_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][1][b] += bm->wctr[b][k][Demersal_DC_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][2][b] += bm->wctr[b][k][Demersal_DC_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][3][b] += bm->wctr[b][k][Demersal_DC_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][4][b] += bm->wctr[b][k][Demersal_DC_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][5][b] += bm->wctr[b][k][Demersal_DC_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][6][b] += bm->wctr[b][k][Demersal_DC_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][7][b] += bm->wctr[b][k][Demersal_DC_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][8][b] += bm->wctr[b][k][Demersal_DC_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDC_id][9][b] += bm->wctr[b][k][Demersal_DC_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDC_id][0][b] += bm->wctr[b][k][Demersal_DC_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][1][b] += bm->wctr[b][k][Demersal_DC_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][2][b] += bm->wctr[b][k][Demersal_DC_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][3][b] += bm->wctr[b][k][Demersal_DC_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][4][b] += bm->wctr[b][k][Demersal_DC_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][5][b] += bm->wctr[b][k][Demersal_DC_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][6][b] += bm->wctr[b][k][Demersal_DC_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][7][b] += bm->wctr[b][k][Demersal_DC_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][8][b] += bm->wctr[b][k][Demersal_DC_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDC_id][9][b] += bm->wctr[b][k][Demersal_DC_Fish10_Nums_i];
								
				/* Longlived deep demersal fish */
				biolVERTinfo[bstruct_id][FDO_id][0][b] += bm->wctr[b][k][Demersal_O_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][1][b] += bm->wctr[b][k][Demersal_O_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][2][b] += bm->wctr[b][k][Demersal_O_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][3][b] += bm->wctr[b][k][Demersal_O_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][4][b] += bm->wctr[b][k][Demersal_O_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][5][b] += bm->wctr[b][k][Demersal_O_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][6][b] += bm->wctr[b][k][Demersal_O_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][7][b] += bm->wctr[b][k][Demersal_O_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][8][b] += bm->wctr[b][k][Demersal_O_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDO_id][9][b] += bm->wctr[b][k][Demersal_O_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][0][b] += bm->wctr[b][k][Demersal_O_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][1][b] += bm->wctr[b][k][Demersal_O_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][2][b] += bm->wctr[b][k][Demersal_O_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][3][b] += bm->wctr[b][k][Demersal_O_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][4][b] += bm->wctr[b][k][Demersal_O_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][5][b] += bm->wctr[b][k][Demersal_O_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][6][b] += bm->wctr[b][k][Demersal_O_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][7][b] += bm->wctr[b][k][Demersal_O_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][8][b] += bm->wctr[b][k][Demersal_O_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDO_id][9][b] += bm->wctr[b][k][Demersal_O_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDO_id][0][b] += bm->wctr[b][k][Demersal_O_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][1][b] += bm->wctr[b][k][Demersal_O_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][2][b] += bm->wctr[b][k][Demersal_O_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][3][b] += bm->wctr[b][k][Demersal_O_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][4][b] += bm->wctr[b][k][Demersal_O_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][5][b] += bm->wctr[b][k][Demersal_O_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][6][b] += bm->wctr[b][k][Demersal_O_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][7][b] += bm->wctr[b][k][Demersal_O_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][8][b] += bm->wctr[b][k][Demersal_O_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDO_id][9][b] += bm->wctr[b][k][Demersal_O_Fish10_Nums_i];
								
				/* Estuarine demersal fish */
				biolVERTinfo[bstruct_id][FDE_id][0][b] += bm->wctr[b][k][Demersal_E_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][1][b] += bm->wctr[b][k][Demersal_E_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][2][b] += bm->wctr[b][k][Demersal_E_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][3][b] += bm->wctr[b][k][Demersal_E_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][4][b] += bm->wctr[b][k][Demersal_E_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][5][b] += bm->wctr[b][k][Demersal_E_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][6][b] += bm->wctr[b][k][Demersal_E_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][7][b] += bm->wctr[b][k][Demersal_E_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][8][b] += bm->wctr[b][k][Demersal_E_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDE_id][9][b] += bm->wctr[b][k][Demersal_E_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][0][b] += bm->wctr[b][k][Demersal_E_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][1][b] += bm->wctr[b][k][Demersal_E_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][2][b] += bm->wctr[b][k][Demersal_E_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][3][b] += bm->wctr[b][k][Demersal_E_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][4][b] += bm->wctr[b][k][Demersal_E_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][5][b] += bm->wctr[b][k][Demersal_E_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][6][b] += bm->wctr[b][k][Demersal_E_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][7][b] += bm->wctr[b][k][Demersal_E_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][8][b] += bm->wctr[b][k][Demersal_E_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDE_id][9][b] += bm->wctr[b][k][Demersal_E_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDE_id][0][b] += bm->wctr[b][k][Demersal_E_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][1][b] += bm->wctr[b][k][Demersal_E_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][2][b] += bm->wctr[b][k][Demersal_E_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][3][b] += bm->wctr[b][k][Demersal_E_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][4][b] += bm->wctr[b][k][Demersal_E_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][5][b] += bm->wctr[b][k][Demersal_E_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][6][b] += bm->wctr[b][k][Demersal_E_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][7][b] += bm->wctr[b][k][Demersal_E_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][8][b] += bm->wctr[b][k][Demersal_E_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDE_id][9][b] += bm->wctr[b][k][Demersal_E_Fish10_Nums_i];

				/* Flat deep demersal fish */
				biolVERTinfo[bstruct_id][FDF_id][0][b] += bm->wctr[b][k][Demersal_F_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][1][b] += bm->wctr[b][k][Demersal_F_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][2][b] += bm->wctr[b][k][Demersal_F_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][3][b] += bm->wctr[b][k][Demersal_F_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][4][b] += bm->wctr[b][k][Demersal_F_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][5][b] += bm->wctr[b][k][Demersal_F_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][6][b] += bm->wctr[b][k][Demersal_F_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][7][b] += bm->wctr[b][k][Demersal_F_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][8][b] += bm->wctr[b][k][Demersal_F_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDF_id][9][b] += bm->wctr[b][k][Demersal_F_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][0][b] += bm->wctr[b][k][Demersal_F_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][1][b] += bm->wctr[b][k][Demersal_F_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][2][b] += bm->wctr[b][k][Demersal_F_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][3][b] += bm->wctr[b][k][Demersal_F_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][4][b] += bm->wctr[b][k][Demersal_F_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][5][b] += bm->wctr[b][k][Demersal_F_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][6][b] += bm->wctr[b][k][Demersal_F_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][7][b] += bm->wctr[b][k][Demersal_F_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][8][b] += bm->wctr[b][k][Demersal_F_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDF_id][9][b] += bm->wctr[b][k][Demersal_F_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDF_id][0][b] += bm->wctr[b][k][Demersal_F_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][1][b] += bm->wctr[b][k][Demersal_F_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][2][b] += bm->wctr[b][k][Demersal_F_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][3][b] += bm->wctr[b][k][Demersal_F_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][4][b] += bm->wctr[b][k][Demersal_F_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][5][b] += bm->wctr[b][k][Demersal_F_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][6][b] += bm->wctr[b][k][Demersal_F_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][7][b] += bm->wctr[b][k][Demersal_F_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][8][b] += bm->wctr[b][k][Demersal_F_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDF_id][9][b] += bm->wctr[b][k][Demersal_F_Fish10_Nums_i];

				/* Protected demersal fish */
				biolVERTinfo[bstruct_id][FDP_id][0][b] += bm->wctr[b][k][Demersal_P_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][1][b] += bm->wctr[b][k][Demersal_P_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][2][b] += bm->wctr[b][k][Demersal_P_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][3][b] += bm->wctr[b][k][Demersal_P_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][4][b] += bm->wctr[b][k][Demersal_P_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][5][b] += bm->wctr[b][k][Demersal_P_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][6][b] += bm->wctr[b][k][Demersal_P_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][7][b] += bm->wctr[b][k][Demersal_P_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][8][b] += bm->wctr[b][k][Demersal_P_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDP_id][9][b] += bm->wctr[b][k][Demersal_P_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][0][b] += bm->wctr[b][k][Demersal_P_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][1][b] += bm->wctr[b][k][Demersal_P_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][2][b] += bm->wctr[b][k][Demersal_P_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][3][b] += bm->wctr[b][k][Demersal_P_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][4][b] += bm->wctr[b][k][Demersal_P_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][5][b] += bm->wctr[b][k][Demersal_P_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][6][b] += bm->wctr[b][k][Demersal_P_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][7][b] += bm->wctr[b][k][Demersal_P_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][8][b] += bm->wctr[b][k][Demersal_P_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDP_id][9][b] += bm->wctr[b][k][Demersal_P_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDP_id][0][b] += bm->wctr[b][k][Demersal_P_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][1][b] += bm->wctr[b][k][Demersal_P_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][2][b] += bm->wctr[b][k][Demersal_P_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][3][b] += bm->wctr[b][k][Demersal_P_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][4][b] += bm->wctr[b][k][Demersal_P_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][5][b] += bm->wctr[b][k][Demersal_P_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][6][b] += bm->wctr[b][k][Demersal_P_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][7][b] += bm->wctr[b][k][Demersal_P_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][8][b] += bm->wctr[b][k][Demersal_P_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDP_id][9][b] += bm->wctr[b][k][Demersal_P_Fish10_Nums_i];

				/* Miscellaneous demersal fish */
				biolVERTinfo[bstruct_id][FDM_id][0][b] += bm->wctr[b][k][Demersal_M_Fish1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][1][b] += bm->wctr[b][k][Demersal_M_Fish2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][2][b] += bm->wctr[b][k][Demersal_M_Fish3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][3][b] += bm->wctr[b][k][Demersal_M_Fish4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][4][b] += bm->wctr[b][k][Demersal_M_Fish5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][5][b] += bm->wctr[b][k][Demersal_M_Fish6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][6][b] += bm->wctr[b][k][Demersal_M_Fish7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][7][b] += bm->wctr[b][k][Demersal_M_Fish8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][8][b] += bm->wctr[b][k][Demersal_M_Fish9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][FDM_id][9][b] += bm->wctr[b][k][Demersal_M_Fish10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][0][b] += bm->wctr[b][k][Demersal_M_Fish1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][1][b] += bm->wctr[b][k][Demersal_M_Fish2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][2][b] += bm->wctr[b][k][Demersal_M_Fish3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][3][b] += bm->wctr[b][k][Demersal_M_Fish4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][4][b] += bm->wctr[b][k][Demersal_M_Fish5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][5][b] += bm->wctr[b][k][Demersal_M_Fish6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][6][b] += bm->wctr[b][k][Demersal_M_Fish7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][7][b] += bm->wctr[b][k][Demersal_M_Fish8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][8][b] += bm->wctr[b][k][Demersal_M_Fish9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][FDM_id][9][b] += bm->wctr[b][k][Demersal_M_Fish10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][FDM_id][0][b] += bm->wctr[b][k][Demersal_M_Fish1_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][1][b] += bm->wctr[b][k][Demersal_M_Fish2_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][2][b] += bm->wctr[b][k][Demersal_M_Fish3_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][3][b] += bm->wctr[b][k][Demersal_M_Fish4_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][4][b] += bm->wctr[b][k][Demersal_M_Fish5_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][5][b] += bm->wctr[b][k][Demersal_M_Fish6_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][6][b] += bm->wctr[b][k][Demersal_M_Fish7_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][7][b] += bm->wctr[b][k][Demersal_M_Fish8_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][8][b] += bm->wctr[b][k][Demersal_M_Fish9_Nums_i];
				biolVERTinfo[bstocknums_id][FDM_id][9][b] += bm->wctr[b][k][Demersal_M_Fish10_Nums_i];

				/* Other demersal sharks */
				biolVERTinfo[bstruct_id][SHB_id][0][b] += bm->wctr[b][k][Shark_B1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][1][b] += bm->wctr[b][k][Shark_B2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][2][b] += bm->wctr[b][k][Shark_B3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][3][b] += bm->wctr[b][k][Shark_B4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][4][b] += bm->wctr[b][k][Shark_B5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][5][b] += bm->wctr[b][k][Shark_B6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][6][b] += bm->wctr[b][k][Shark_B7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][7][b] += bm->wctr[b][k][Shark_B8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][8][b] += bm->wctr[b][k][Shark_B9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHB_id][9][b] += bm->wctr[b][k][Shark_B10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][0][b] += bm->wctr[b][k][Shark_B1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][1][b] += bm->wctr[b][k][Shark_B2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][2][b] += bm->wctr[b][k][Shark_B3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][3][b] += bm->wctr[b][k][Shark_B4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][4][b] += bm->wctr[b][k][Shark_B5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][5][b] += bm->wctr[b][k][Shark_B6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][6][b] += bm->wctr[b][k][Shark_B7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][7][b] += bm->wctr[b][k][Shark_B8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][8][b] += bm->wctr[b][k][Shark_B9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHB_id][9][b] += bm->wctr[b][k][Shark_B10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SHB_id][0][b] += bm->wctr[b][k][Shark_B1_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][1][b] += bm->wctr[b][k][Shark_B2_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][2][b] += bm->wctr[b][k][Shark_B3_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][3][b] += bm->wctr[b][k][Shark_B4_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][4][b] += bm->wctr[b][k][Shark_B5_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][5][b] += bm->wctr[b][k][Shark_B6_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][6][b] += bm->wctr[b][k][Shark_B7_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][7][b] += bm->wctr[b][k][Shark_B8_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][8][b] += bm->wctr[b][k][Shark_B9_Nums_i];
				biolVERTinfo[bstocknums_id][SHB_id][9][b] += bm->wctr[b][k][Shark_B10_Nums_i];
				
				/* Demersal sharks */
				biolVERTinfo[bstruct_id][SHD_id][0][b] += bm->wctr[b][k][Shark_D1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][1][b] += bm->wctr[b][k][Shark_D2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][2][b] += bm->wctr[b][k][Shark_D3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][3][b] += bm->wctr[b][k][Shark_D4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][4][b] += bm->wctr[b][k][Shark_D5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][5][b] += bm->wctr[b][k][Shark_D6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][6][b] += bm->wctr[b][k][Shark_D7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][7][b] += bm->wctr[b][k][Shark_D8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][8][b] += bm->wctr[b][k][Shark_D9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHD_id][9][b] += bm->wctr[b][k][Shark_D10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][0][b] += bm->wctr[b][k][Shark_D1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][1][b] += bm->wctr[b][k][Shark_D2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][2][b] += bm->wctr[b][k][Shark_D3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][3][b] += bm->wctr[b][k][Shark_D4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][4][b] += bm->wctr[b][k][Shark_D5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][5][b] += bm->wctr[b][k][Shark_D6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][6][b] += bm->wctr[b][k][Shark_D7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][7][b] += bm->wctr[b][k][Shark_D8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][8][b] += bm->wctr[b][k][Shark_D9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHD_id][9][b] += bm->wctr[b][k][Shark_D10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SHD_id][0][b] += bm->wctr[b][k][Shark_D1_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][1][b] += bm->wctr[b][k][Shark_D2_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][2][b] += bm->wctr[b][k][Shark_D3_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][3][b] += bm->wctr[b][k][Shark_D4_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][4][b] += bm->wctr[b][k][Shark_D5_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][5][b] += bm->wctr[b][k][Shark_D6_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][6][b] += bm->wctr[b][k][Shark_D7_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][7][b] += bm->wctr[b][k][Shark_D8_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][8][b] += bm->wctr[b][k][Shark_D9_Nums_i];
				biolVERTinfo[bstocknums_id][SHD_id][9][b] += bm->wctr[b][k][Shark_D10_Nums_i];
				
				/* Dogfish */
				biolVERTinfo[bstruct_id][SHC_id][0][b] += bm->wctr[b][k][Shark_C1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][1][b] += bm->wctr[b][k][Shark_C2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][2][b] += bm->wctr[b][k][Shark_C3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][3][b] += bm->wctr[b][k][Shark_C4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][4][b] += bm->wctr[b][k][Shark_C5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][5][b] += bm->wctr[b][k][Shark_C6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][6][b] += bm->wctr[b][k][Shark_C7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][7][b] += bm->wctr[b][k][Shark_C8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][8][b] += bm->wctr[b][k][Shark_C9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHC_id][9][b] += bm->wctr[b][k][Shark_C10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][0][b] += bm->wctr[b][k][Shark_C1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][1][b] += bm->wctr[b][k][Shark_C2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][2][b] += bm->wctr[b][k][Shark_C3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][3][b] += bm->wctr[b][k][Shark_C4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][4][b] += bm->wctr[b][k][Shark_C5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][5][b] += bm->wctr[b][k][Shark_C6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][6][b] += bm->wctr[b][k][Shark_C7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][7][b] += bm->wctr[b][k][Shark_C8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][8][b] += bm->wctr[b][k][Shark_C9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHC_id][9][b] += bm->wctr[b][k][Shark_C10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SHC_id][0][b] += bm->wctr[b][k][Shark_C1_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][1][b] += bm->wctr[b][k][Shark_C2_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][2][b] += bm->wctr[b][k][Shark_C3_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][3][b] += bm->wctr[b][k][Shark_C4_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][4][b] += bm->wctr[b][k][Shark_C5_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][5][b] += bm->wctr[b][k][Shark_C6_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][6][b] += bm->wctr[b][k][Shark_C7_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][7][b] += bm->wctr[b][k][Shark_C8_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][8][b] += bm->wctr[b][k][Shark_C9_Nums_i];
				biolVERTinfo[bstocknums_id][SHC_id][9][b] += bm->wctr[b][k][Shark_C10_Nums_i];
				
				/* Pelagic sharks */
				biolVERTinfo[bstruct_id][SHP_id][0][b] += bm->wctr[b][k][Shark_P1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][1][b] += bm->wctr[b][k][Shark_P2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][2][b] += bm->wctr[b][k][Shark_P3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][3][b] += bm->wctr[b][k][Shark_P4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][4][b] += bm->wctr[b][k][Shark_P5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][5][b] += bm->wctr[b][k][Shark_P6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][6][b] += bm->wctr[b][k][Shark_P7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][7][b] += bm->wctr[b][k][Shark_P8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][8][b] += bm->wctr[b][k][Shark_P9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHP_id][9][b] += bm->wctr[b][k][Shark_P10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][0][b] += bm->wctr[b][k][Shark_P1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][1][b] += bm->wctr[b][k][Shark_P2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][2][b] += bm->wctr[b][k][Shark_P3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][3][b] += bm->wctr[b][k][Shark_P4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][4][b] += bm->wctr[b][k][Shark_P5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][5][b] += bm->wctr[b][k][Shark_P6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][6][b] += bm->wctr[b][k][Shark_P7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][7][b] += bm->wctr[b][k][Shark_P8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][8][b] += bm->wctr[b][k][Shark_P9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHP_id][9][b] += bm->wctr[b][k][Shark_P10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SHP_id][0][b] += bm->wctr[b][k][Shark_P1_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][1][b] += bm->wctr[b][k][Shark_P2_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][2][b] += bm->wctr[b][k][Shark_P3_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][3][b] += bm->wctr[b][k][Shark_P4_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][4][b] += bm->wctr[b][k][Shark_P5_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][5][b] += bm->wctr[b][k][Shark_P6_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][6][b] += bm->wctr[b][k][Shark_P7_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][7][b] += bm->wctr[b][k][Shark_P8_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][8][b] += bm->wctr[b][k][Shark_P9_Nums_i];
				biolVERTinfo[bstocknums_id][SHP_id][9][b] += bm->wctr[b][k][Shark_P10_Nums_i];
				
				/* Reef Sharks */
				biolVERTinfo[bstruct_id][SHR_id][0][b] += bm->wctr[b][k][Shark_R1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][1][b] += bm->wctr[b][k][Shark_R2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][2][b] += bm->wctr[b][k][Shark_R3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][3][b] += bm->wctr[b][k][Shark_R4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][4][b] += bm->wctr[b][k][Shark_R5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][5][b] += bm->wctr[b][k][Shark_R6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][6][b] += bm->wctr[b][k][Shark_R7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][7][b] += bm->wctr[b][k][Shark_R8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][8][b] += bm->wctr[b][k][Shark_R9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SHR_id][9][b] += bm->wctr[b][k][Shark_R10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][0][b] += bm->wctr[b][k][Shark_R1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][1][b] += bm->wctr[b][k][Shark_R2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][2][b] += bm->wctr[b][k][Shark_R3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][3][b] += bm->wctr[b][k][Shark_R4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][4][b] += bm->wctr[b][k][Shark_R5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][5][b] += bm->wctr[b][k][Shark_R6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][6][b] += bm->wctr[b][k][Shark_R7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][7][b] += bm->wctr[b][k][Shark_R8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][8][b] += bm->wctr[b][k][Shark_R9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SHR_id][9][b] += bm->wctr[b][k][Shark_R10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SHR_id][0][b] += bm->wctr[b][k][Shark_R1_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][1][b] += bm->wctr[b][k][Shark_R2_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][2][b] += bm->wctr[b][k][Shark_R3_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][3][b] += bm->wctr[b][k][Shark_R4_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][4][b] += bm->wctr[b][k][Shark_R5_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][5][b] += bm->wctr[b][k][Shark_R6_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][6][b] += bm->wctr[b][k][Shark_R7_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][7][b] += bm->wctr[b][k][Shark_R8_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][8][b] += bm->wctr[b][k][Shark_R9_Nums_i];
				biolVERTinfo[bstocknums_id][SHR_id][9][b] += bm->wctr[b][k][Shark_R10_Nums_i];

				/* Skates and Rays */
				biolVERTinfo[bstruct_id][SSK_id][0][b] += bm->wctr[b][k][SkateRay1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][1][b] += bm->wctr[b][k][SkateRay2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][2][b] += bm->wctr[b][k][SkateRay3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][3][b] += bm->wctr[b][k][SkateRay4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][4][b] += bm->wctr[b][k][SkateRay5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][5][b] += bm->wctr[b][k][SkateRay6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][6][b] += bm->wctr[b][k][SkateRay7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][7][b] += bm->wctr[b][k][SkateRay8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][8][b] += bm->wctr[b][k][SkateRay9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SSK_id][9][b] += bm->wctr[b][k][SkateRay10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][0][b] += bm->wctr[b][k][SkateRay1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][1][b] += bm->wctr[b][k][SkateRay2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][2][b] += bm->wctr[b][k][SkateRay3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][3][b] += bm->wctr[b][k][SkateRay4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][4][b] += bm->wctr[b][k][SkateRay5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][5][b] += bm->wctr[b][k][SkateRay6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][6][b] += bm->wctr[b][k][SkateRay7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][7][b] += bm->wctr[b][k][SkateRay8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][8][b] += bm->wctr[b][k][SkateRay9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SSK_id][9][b] += bm->wctr[b][k][SkateRay10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SSK_id][0][b] += bm->wctr[b][k][SkateRay1_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][1][b] += bm->wctr[b][k][SkateRay2_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][2][b] += bm->wctr[b][k][SkateRay3_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][3][b] += bm->wctr[b][k][SkateRay4_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][4][b] += bm->wctr[b][k][SkateRay5_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][5][b] += bm->wctr[b][k][SkateRay6_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][6][b] += bm->wctr[b][k][SkateRay7_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][7][b] += bm->wctr[b][k][SkateRay8_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][8][b] += bm->wctr[b][k][SkateRay9_Nums_i];
				biolVERTinfo[bstocknums_id][SSK_id][9][b] += bm->wctr[b][k][SkateRay10_Nums_i];
				
				/* Seabirds */
				biolVERTinfo[bstruct_id][SB_id][0][b] += bm->wctr[b][k][Seabird1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][1][b] += bm->wctr[b][k][Seabird2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][2][b] += bm->wctr[b][k][Seabird3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][3][b] += bm->wctr[b][k][Seabird4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][4][b] += bm->wctr[b][k][Seabird5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][5][b] += bm->wctr[b][k][Seabird6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][6][b] += bm->wctr[b][k][Seabird7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][7][b] += bm->wctr[b][k][Seabird8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][8][b] += bm->wctr[b][k][Seabird9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SB_id][9][b] += bm->wctr[b][k][Seabird10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][0][b] += bm->wctr[b][k][Seabird1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][1][b] += bm->wctr[b][k][Seabird2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][2][b] += bm->wctr[b][k][Seabird3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][3][b] += bm->wctr[b][k][Seabird4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][4][b] += bm->wctr[b][k][Seabird5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][5][b] += bm->wctr[b][k][Seabird6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][6][b] += bm->wctr[b][k][Seabird7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][7][b] += bm->wctr[b][k][Seabird8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][8][b] += bm->wctr[b][k][Seabird9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SB_id][9][b] += bm->wctr[b][k][Seabird10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SB_id][0][b] += bm->wctr[b][k][Seabird1_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][1][b] += bm->wctr[b][k][Seabird2_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][2][b] += bm->wctr[b][k][Seabird3_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][3][b] += bm->wctr[b][k][Seabird4_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][4][b] += bm->wctr[b][k][Seabird5_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][5][b] += bm->wctr[b][k][Seabird6_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][6][b] += bm->wctr[b][k][Seabird7_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][7][b] += bm->wctr[b][k][Seabird8_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][8][b] += bm->wctr[b][k][Seabird9_Nums_i];
				biolVERTinfo[bstocknums_id][SB_id][9][b] += bm->wctr[b][k][Seabird10_Nums_i];
				
				/* Penguins */
				biolVERTinfo[bstruct_id][SP_id][0][b] += bm->wctr[b][k][Penguin1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][1][b] += bm->wctr[b][k][Penguin2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][2][b] += bm->wctr[b][k][Penguin3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][3][b] += bm->wctr[b][k][Penguin4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][4][b] += bm->wctr[b][k][Penguin5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][5][b] += bm->wctr[b][k][Penguin6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][6][b] += bm->wctr[b][k][Penguin7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][7][b] += bm->wctr[b][k][Penguin8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][8][b] += bm->wctr[b][k][Penguin9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][SP_id][9][b] += bm->wctr[b][k][Penguin10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][0][b] += bm->wctr[b][k][Penguin1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][1][b] += bm->wctr[b][k][Penguin2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][2][b] += bm->wctr[b][k][Penguin3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][3][b] += bm->wctr[b][k][Penguin4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][4][b] += bm->wctr[b][k][Penguin5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][5][b] += bm->wctr[b][k][Penguin6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][6][b] += bm->wctr[b][k][Penguin7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][7][b] += bm->wctr[b][k][Penguin8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][8][b] += bm->wctr[b][k][Penguin9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][SP_id][9][b] += bm->wctr[b][k][Penguin10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][SP_id][0][b] += bm->wctr[b][k][Penguin1_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][1][b] += bm->wctr[b][k][Penguin2_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][2][b] += bm->wctr[b][k][Penguin3_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][3][b] += bm->wctr[b][k][Penguin4_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][4][b] += bm->wctr[b][k][Penguin5_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][5][b] += bm->wctr[b][k][Penguin6_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][6][b] += bm->wctr[b][k][Penguin7_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][7][b] += bm->wctr[b][k][Penguin8_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][8][b] += bm->wctr[b][k][Penguin9_Nums_i];
				biolVERTinfo[bstocknums_id][SP_id][9][b] += bm->wctr[b][k][Penguin10_Nums_i];

				/* Reptiles */
				biolVERTinfo[bstruct_id][REP_id][0][b] += bm->wctr[b][k][Reptile1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][1][b] += bm->wctr[b][k][Reptile2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][2][b] += bm->wctr[b][k][Reptile3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][3][b] += bm->wctr[b][k][Reptile4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][4][b] += bm->wctr[b][k][Reptile5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][5][b] += bm->wctr[b][k][Reptile6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][6][b] += bm->wctr[b][k][Reptile7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][7][b] += bm->wctr[b][k][Reptile8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][8][b] += bm->wctr[b][k][Reptile9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][REP_id][9][b] += bm->wctr[b][k][Reptile10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][0][b] += bm->wctr[b][k][Reptile1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][1][b] += bm->wctr[b][k][Reptile2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][2][b] += bm->wctr[b][k][Reptile3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][3][b] += bm->wctr[b][k][Reptile4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][4][b] += bm->wctr[b][k][Reptile5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][5][b] += bm->wctr[b][k][Reptile6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][6][b] += bm->wctr[b][k][Reptile7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][7][b] += bm->wctr[b][k][Reptile8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][8][b] += bm->wctr[b][k][Reptile9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][REP_id][9][b] += bm->wctr[b][k][Reptile10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][REP_id][0][b] += bm->wctr[b][k][Reptile1_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][1][b] += bm->wctr[b][k][Reptile2_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][2][b] += bm->wctr[b][k][Reptile3_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][3][b] += bm->wctr[b][k][Reptile4_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][4][b] += bm->wctr[b][k][Reptile5_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][5][b] += bm->wctr[b][k][Reptile6_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][6][b] += bm->wctr[b][k][Reptile7_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][7][b] += bm->wctr[b][k][Reptile8_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][8][b] += bm->wctr[b][k][Reptile9_Nums_i];
				biolVERTinfo[bstocknums_id][REP_id][9][b] += bm->wctr[b][k][Reptile10_Nums_i];
				
				/* Pinnipeds */
				biolVERTinfo[bstruct_id][PIN_id][0][b] += bm->wctr[b][k][Pinniped1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][1][b] += bm->wctr[b][k][Pinniped2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][2][b] += bm->wctr[b][k][Pinniped3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][3][b] += bm->wctr[b][k][Pinniped4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][4][b] += bm->wctr[b][k][Pinniped5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][5][b] += bm->wctr[b][k][Pinniped6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][6][b] += bm->wctr[b][k][Pinniped7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][7][b] += bm->wctr[b][k][Pinniped8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][8][b] += bm->wctr[b][k][Pinniped9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][PIN_id][9][b] += bm->wctr[b][k][Pinniped10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][0][b] += bm->wctr[b][k][Pinniped1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][1][b] += bm->wctr[b][k][Pinniped2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][2][b] += bm->wctr[b][k][Pinniped3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][3][b] += bm->wctr[b][k][Pinniped4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][4][b] += bm->wctr[b][k][Pinniped5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][5][b] += bm->wctr[b][k][Pinniped6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][6][b] += bm->wctr[b][k][Pinniped7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][7][b] += bm->wctr[b][k][Pinniped8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][8][b] += bm->wctr[b][k][Pinniped9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][PIN_id][9][b] += bm->wctr[b][k][Pinniped10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][PIN_id][0][b] += bm->wctr[b][k][Pinniped1_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][1][b] += bm->wctr[b][k][Pinniped2_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][2][b] += bm->wctr[b][k][Pinniped3_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][3][b] += bm->wctr[b][k][Pinniped4_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][4][b] += bm->wctr[b][k][Pinniped5_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][5][b] += bm->wctr[b][k][Pinniped6_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][6][b] += bm->wctr[b][k][Pinniped7_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][7][b] += bm->wctr[b][k][Pinniped8_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][8][b] += bm->wctr[b][k][Pinniped9_Nums_i];
				biolVERTinfo[bstocknums_id][PIN_id][9][b] += bm->wctr[b][k][Pinniped10_Nums_i];
				
				/* Dugongs */
				biolVERTinfo[bstruct_id][WDG_id][0][b] += bm->wctr[b][k][Dugong1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][1][b] += bm->wctr[b][k][Dugong2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][2][b] += bm->wctr[b][k][Dugong3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][3][b] += bm->wctr[b][k][Dugong4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][4][b] += bm->wctr[b][k][Dugong5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][5][b] += bm->wctr[b][k][Dugong6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][6][b] += bm->wctr[b][k][Dugong7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][7][b] += bm->wctr[b][k][Dugong8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][8][b] += bm->wctr[b][k][Dugong9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WDG_id][9][b] += bm->wctr[b][k][Dugong10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][0][b] += bm->wctr[b][k][Dugong1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][1][b] += bm->wctr[b][k][Dugong2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][2][b] += bm->wctr[b][k][Dugong3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][3][b] += bm->wctr[b][k][Dugong4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][4][b] += bm->wctr[b][k][Dugong5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][5][b] += bm->wctr[b][k][Dugong6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][6][b] += bm->wctr[b][k][Dugong7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][7][b] += bm->wctr[b][k][Dugong8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][8][b] += bm->wctr[b][k][Dugong9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WDG_id][9][b] += bm->wctr[b][k][Dugong10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][WDG_id][0][b] += bm->wctr[b][k][Dugong1_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][1][b] += bm->wctr[b][k][Dugong2_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][2][b] += bm->wctr[b][k][Dugong3_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][3][b] += bm->wctr[b][k][Dugong4_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][4][b] += bm->wctr[b][k][Dugong5_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][5][b] += bm->wctr[b][k][Dugong6_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][6][b] += bm->wctr[b][k][Dugong7_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][7][b] += bm->wctr[b][k][Dugong8_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][8][b] += bm->wctr[b][k][Dugong9_Nums_i];
				biolVERTinfo[bstocknums_id][WDG_id][9][b] += bm->wctr[b][k][Dugong10_Nums_i];
				
				/* Baleen whales */
				biolVERTinfo[bstruct_id][WHB_id][0][b] += bm->wctr[b][k][Whale_Baleen1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][1][b] += bm->wctr[b][k][Whale_Baleen2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][2][b] += bm->wctr[b][k][Whale_Baleen3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][3][b] += bm->wctr[b][k][Whale_Baleen4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][4][b] += bm->wctr[b][k][Whale_Baleen5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][5][b] += bm->wctr[b][k][Whale_Baleen6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][6][b] += bm->wctr[b][k][Whale_Baleen7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][7][b] += bm->wctr[b][k][Whale_Baleen8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][8][b] += bm->wctr[b][k][Whale_Baleen9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHB_id][9][b] += bm->wctr[b][k][Whale_Baleen10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][0][b] += bm->wctr[b][k][Whale_Baleen1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][1][b] += bm->wctr[b][k][Whale_Baleen2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][2][b] += bm->wctr[b][k][Whale_Baleen3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][3][b] += bm->wctr[b][k][Whale_Baleen4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][4][b] += bm->wctr[b][k][Whale_Baleen5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][5][b] += bm->wctr[b][k][Whale_Baleen6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][6][b] += bm->wctr[b][k][Whale_Baleen7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][7][b] += bm->wctr[b][k][Whale_Baleen8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][8][b] += bm->wctr[b][k][Whale_Baleen9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHB_id][9][b] += bm->wctr[b][k][Whale_Baleen10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][WHB_id][0][b] += bm->wctr[b][k][Whale_Baleen1_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][1][b] += bm->wctr[b][k][Whale_Baleen2_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][2][b] += bm->wctr[b][k][Whale_Baleen3_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][3][b] += bm->wctr[b][k][Whale_Baleen4_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][4][b] += bm->wctr[b][k][Whale_Baleen5_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][5][b] += bm->wctr[b][k][Whale_Baleen6_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][6][b] += bm->wctr[b][k][Whale_Baleen7_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][7][b] += bm->wctr[b][k][Whale_Baleen8_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][8][b] += bm->wctr[b][k][Whale_Baleen9_Nums_i];
				biolVERTinfo[bstocknums_id][WHB_id][9][b] += bm->wctr[b][k][Whale_Baleen10_Nums_i];
				
				/* Toothed whales */
				biolVERTinfo[bstruct_id][WHT_id][0][b] += bm->wctr[b][k][Whale_Tooth1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][1][b] += bm->wctr[b][k][Whale_Tooth2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][2][b] += bm->wctr[b][k][Whale_Tooth3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][3][b] += bm->wctr[b][k][Whale_Tooth4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][4][b] += bm->wctr[b][k][Whale_Tooth5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][5][b] += bm->wctr[b][k][Whale_Tooth6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][6][b] += bm->wctr[b][k][Whale_Tooth7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][7][b] += bm->wctr[b][k][Whale_Tooth8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][8][b] += bm->wctr[b][k][Whale_Tooth9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHT_id][9][b] += bm->wctr[b][k][Whale_Tooth10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][0][b] += bm->wctr[b][k][Whale_Tooth1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][1][b] += bm->wctr[b][k][Whale_Tooth2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][2][b] += bm->wctr[b][k][Whale_Tooth3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][3][b] += bm->wctr[b][k][Whale_Tooth4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][4][b] += bm->wctr[b][k][Whale_Tooth5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][5][b] += bm->wctr[b][k][Whale_Tooth6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][6][b] += bm->wctr[b][k][Whale_Tooth7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][7][b] += bm->wctr[b][k][Whale_Tooth8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][8][b] += bm->wctr[b][k][Whale_Tooth9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHT_id][9][b] += bm->wctr[b][k][Whale_Tooth10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][WHT_id][0][b] += bm->wctr[b][k][Whale_Tooth1_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][1][b] += bm->wctr[b][k][Whale_Tooth2_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][2][b] += bm->wctr[b][k][Whale_Tooth3_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][3][b] += bm->wctr[b][k][Whale_Tooth4_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][4][b] += bm->wctr[b][k][Whale_Tooth5_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][5][b] += bm->wctr[b][k][Whale_Tooth6_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][6][b] += bm->wctr[b][k][Whale_Tooth7_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][7][b] += bm->wctr[b][k][Whale_Tooth8_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][8][b] += bm->wctr[b][k][Whale_Tooth9_Nums_i];
				biolVERTinfo[bstocknums_id][WHT_id][9][b] += bm->wctr[b][k][Whale_Tooth10_Nums_i];
			
				/* Small toothed whales */
				biolVERTinfo[bstruct_id][WHS_id][0][b] += bm->wctr[b][k][Whale_Small1_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][1][b] += bm->wctr[b][k][Whale_Small2_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][2][b] += bm->wctr[b][k][Whale_Small3_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][3][b] += bm->wctr[b][k][Whale_Small4_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][4][b] += bm->wctr[b][k][Whale_Small5_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][5][b] += bm->wctr[b][k][Whale_Small6_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][6][b] += bm->wctr[b][k][Whale_Small7_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][7][b] += bm->wctr[b][k][Whale_Small8_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][8][b] += bm->wctr[b][k][Whale_Small9_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstruct_id][WHS_id][9][b] += bm->wctr[b][k][Whale_Small10_StructN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][0][b] += bm->wctr[b][k][Whale_Small1_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][1][b] += bm->wctr[b][k][Whale_Small2_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][2][b] += bm->wctr[b][k][Whale_Small3_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][3][b] += bm->wctr[b][k][Whale_Small4_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][4][b] += bm->wctr[b][k][Whale_Small5_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][5][b] += bm->wctr[b][k][Whale_Small6_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][6][b] += bm->wctr[b][k][Whale_Small7_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][7][b] += bm->wctr[b][k][Whale_Small8_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][8][b] += bm->wctr[b][k][Whale_Small9_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bres_id][WHS_id][9][b] += bm->wctr[b][k][Whale_Small10_ResN_i] * (bm->boxes[b].dz[k] / (phys[wc_depth_id][b] + TINY));
				biolVERTinfo[bstocknums_id][WHS_id][0][b] += bm->wctr[b][k][Whale_Small1_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][1][b] += bm->wctr[b][k][Whale_Small2_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][2][b] += bm->wctr[b][k][Whale_Small3_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][3][b] += bm->wctr[b][k][Whale_Small4_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][4][b] += bm->wctr[b][k][Whale_Small5_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][5][b] += bm->wctr[b][k][Whale_Small6_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][6][b] += bm->wctr[b][k][Whale_Small7_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][7][b] += bm->wctr[b][k][Whale_Small8_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][8][b] += bm->wctr[b][k][Whale_Small9_Nums_i];
				biolVERTinfo[bstocknums_id][WHS_id][9][b] += bm->wctr[b][k][Whale_Small10_Nums_i];
			}


		/* Sediment biomass data */
			for(k=0; k<bm->sednz; k++){
				if(bm->flagecosysassess){
					biolbiom[BBinv_id][b] += bm->sedtr[b][k][Sed_Bact_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[BOinv_id][b] += bm->sedtr[b][k][Meiobenth_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[BDinv_id][b] += bm->sedtr[b][k][Deposit_Feeder_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[BCinv_id][b] += bm->sedtr[b][k][Benthic_Carniv_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[MBinv_id][b] += bm->sedtr[b][k][MicroPB_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[DLsedinv_id][b] += bm->sedtr[b][k][Lab_Det_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[DRsedinv_id][b] += bm->sedtr[b][k][Ref_Det_N_i] * bm->boxes[b].sm.dz[k];
					biolbiom[DCsedinv_id][b] += bm->sedtr[b][k][Carrion_N_i] * bm->boxes[b].sm.dz[k];
				}
			}
    
		/* Epibenthic biomass data */
			if(bm->flagecosysassess){
				biolbiom[MAinv_id][b] += bm->epi[b][Macroalgae_N_i];
				biolbiom[SGinv_id][b] += bm->epi[b][Seagrass_N_i];
			}

			biolbiom[BFSinv_id][b] += bm->epi[b][Filter_Shallow_N_i];
			biolbiom[BFFinv_id][b] += bm->epi[b][Filter_Other_N_i];
			biolbiom[BFDinv_id][b] += bm->epi[b][Filter_Deep_N_i];
			biolbiom[BGinv_id][b] += bm->epi[b][Benthic_grazer_N_i];
			biolbiom[BMSinv_id][b] += bm->epi[b][Macrobenth_Shallow_N_i];
			biolbiom[BMLinv_id][b] += bm->epi[b][Megazoobenthos_N_i];
			biolbiom[BMDinv_id][b] += bm->epi[b][Macrobenth_Deep_N_i];

			if( verbose > 2){
				if(bm->flagecosysassess){
					for(k=0; k<bm->K_num_invert; k++)
						fprintf(ofp,"biolbiom[%d][%d]: %e\n", k, b, biolbiom[k][b]);
				}

				for(k=0; k<bm->K_num_vert_sp; k++)
					for(z=0; z<bm->K_num_cohorts; z++)
						for(ij=0; ij<7; ij++)
							fprintf(ofp,"biolVERT[%d][%d][%d][%d]: %f\n", 
								ij, k, z, b, biolVERTinfo[ij][k][z][b]);
			}

		/** Production and consumption data - i.e. fisheries independent data **/
			if(bm->flagecosysassess){
				/* Invertebrates */
				biolprod[PLinv_id][b] += bm->diagnost[b][DiatomProd_i] * bm->boxes[b].botz;
				biolprod[PSinv_id][b] += bm->diagnost[b][PicoPhyPProd_i] * bm->boxes[b].botz;
				biolprod[DFinv_id][b] += bm->diagnost[b][DinoProd_i] * bm->boxes[b].botz;
				biolprod[ZSinv_id][b] += bm->diagnost[b][MicroZooProdn_i] * bm->boxes[b].botz;
				biolprod[ZMinv_id][b] += bm->diagnost[b][ZooProdn_i] * bm->boxes[b].botz;
				biolprod[ZLinv_id][b] += bm->diagnost[b][CarnivZooProdn_i] * bm->boxes[b].botz;
				biolprod[ZGinv_id][b] += bm->diagnost[b][GelatZooProdn_i] * bm->boxes[b].botz;
				biolprod[CEPinv_id][b] += bm->diagnost[b][CephalProdn_i] * bm->boxes[b].botz;
				biolprod[PWNinv_id][b] += bm->diagnost[b][PrawnProdn_i] * bm->boxes[b].botz;
				biolprod[PBinv_id][b] += bm->diagnost[b][PelagBactProdn_i] * bm->boxes[b].botz;
				
				biolprod[MBinv_id][b] += bm->diagnost[b][MicroPBProd_i] * sed_dz;
				biolprod[BBinv_id][b] += bm->diagnost[b][SedBactProdn_i] * sed_dz;
				biolprod[BOinv_id][b] += bm->diagnost[b][MeiobenProdn_i] * sed_dz;
				biolprod[BDinv_id][b] += bm->diagnost[b][DepositFeedProdn_i] * sed_dz;
				biolprod[BCinv_id][b] += bm->diagnost[b][BenCarnivProdn_i] * sed_dz;
				biolprod[SGinv_id][b] += bm->diagnost[b][SeagrassProd_i];
				biolprod[MAinv_id][b] += bm->diagnost[b][MacroAlgaProd_i];
				biolprod[BGinv_id][b] += bm->diagnost[b][BenGrazerProdn_i];
				biolprod[BMSinv_id][b] += bm->diagnost[b][MacroZooShallowProdn_i];
				biolprod[BMDinv_id][b] += bm->diagnost[b][MacroZooDeepProdn_i];
				biolprod[BMLinv_id][b] += bm->diagnost[b][MegaZooProdn_i];
				biolprod[BFSinv_id][b] += bm->diagnost[b][FilterShallowProdn_i];
				biolprod[BFFinv_id][b] += bm->diagnost[b][FilterOtherProdn_i];
				biolprod[BFDinv_id][b] += bm->diagnost[b][FilterDeepProdn_i];

				bioleat[PBeat_id][b] += bm->diagnost[b][PelagBactGrazing_i] * bm->boxes[b].botz;
				bioleat[ZSeat_id][b] += bm->diagnost[b][MicroZooGrazing_i] * bm->boxes[b].botz;
				bioleat[ZMeat_id][b] += bm->diagnost[b][ZooGrazing_i] * bm->boxes[b].botz;
				bioleat[ZLeat_id][b] += bm->diagnost[b][CarnivZooGrazing_i] * bm->boxes[b].botz;
				bioleat[ZGeat_id][b] += bm->diagnost[b][GelatZooGrazing_i] * bm->boxes[b].botz;
				bioleat[CEPeat_id][b] += bm->diagnost[b][CephalGrazing_i] * bm->boxes[b].botz;
				bioleat[PWNeat_id][b] += bm->diagnost[b][PrawnGrazing_i] * bm->boxes[b].botz;

				bioleat[BBeat_id][b] += bm->diagnost[b][SedBactGrazing_i] * sed_dz;
				bioleat[BOeat_id][b] += bm->diagnost[b][MeiobenGrazing_i] * sed_dz;
				bioleat[BDeat_id][b] += bm->diagnost[b][DepositFeedGrazing_i] * sed_dz;
				bioleat[BCeat_id][b] += bm->diagnost[b][BenCarnivGrazing_i] * sed_dz;
				bioleat[BGeat_id][b] += bm->diagnost[b][BenGrazerGrazing_i];
				bioleat[BMSeat_id][b] += bm->diagnost[b][MacroZooShallowGrazing_i];
				bioleat[BMDeat_id][b] += bm->diagnost[b][MacroZooDeepGrazing_i];
				bioleat[BMLeat_id][b] += bm->diagnost[b][MegaZooGrazing_i];
				bioleat[BFSeat_id][b] += bm->diagnost[b][FilterShallowGrazing_i];
				bioleat[BFFeat_id][b] += bm->diagnost[b][FilterOtherGrazing_i];
				bioleat[BFDeat_id][b] += bm->diagnost[b][FilterDeepGrazing_i];

				/* Vertebrates */
				/* Large planktivores */
				biolVERTinfo[bprod_id][FPL_id][0][b] += bm->diagnost[b][Planktiv_L_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][1][b] += bm->diagnost[b][Planktiv_L_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][2][b] += bm->diagnost[b][Planktiv_L_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][3][b] += bm->diagnost[b][Planktiv_L_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][4][b] += bm->diagnost[b][Planktiv_L_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][5][b] += bm->diagnost[b][Planktiv_L_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][6][b] += bm->diagnost[b][Planktiv_L_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][7][b] += bm->diagnost[b][Planktiv_L_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][8][b] += bm->diagnost[b][Planktiv_L_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPL_id][9][b] += bm->diagnost[b][Planktiv_L_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FPL_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][0][b] += bm->diagnost[b][Planktiv_L_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][1][b] += bm->diagnost[b][Planktiv_L_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][2][b] += bm->diagnost[b][Planktiv_L_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][3][b] += bm->diagnost[b][Planktiv_L_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][4][b] += bm->diagnost[b][Planktiv_L_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][5][b] += bm->diagnost[b][Planktiv_L_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][6][b] += bm->diagnost[b][Planktiv_L_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][7][b] += bm->diagnost[b][Planktiv_L_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][8][b] += bm->diagnost[b][Planktiv_L_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPL_id][9][b] += bm->diagnost[b][Planktiv_L_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Other planktivores */
				biolVERTinfo[bprod_id][FPO_id][0][b] += bm->diagnost[b][Planktiv_O_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][1][b] += bm->diagnost[b][Planktiv_O_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][2][b] += bm->diagnost[b][Planktiv_O_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][3][b] += bm->diagnost[b][Planktiv_O_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][4][b] += bm->diagnost[b][Planktiv_O_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][5][b] += bm->diagnost[b][Planktiv_O_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][6][b] += bm->diagnost[b][Planktiv_O_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][7][b] += bm->diagnost[b][Planktiv_O_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][8][b] += bm->diagnost[b][Planktiv_O_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPO_id][9][b] += bm->diagnost[b][Planktiv_O_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FPO_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][0][b] += bm->diagnost[b][Planktiv_O_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][1][b] += bm->diagnost[b][Planktiv_O_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][2][b] += bm->diagnost[b][Planktiv_O_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][3][b] += bm->diagnost[b][Planktiv_O_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][4][b] += bm->diagnost[b][Planktiv_O_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][5][b] += bm->diagnost[b][Planktiv_O_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][6][b] += bm->diagnost[b][Planktiv_O_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][7][b] += bm->diagnost[b][Planktiv_O_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][8][b] += bm->diagnost[b][Planktiv_O_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPO_id][9][b] += bm->diagnost[b][Planktiv_O_Fish10_Eat_i] * bm->boxes[b].botz;

				/* Small planktivores */
				biolVERTinfo[bprod_id][FPS_id][0][b] += bm->diagnost[b][Planktiv_S_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][1][b] += bm->diagnost[b][Planktiv_S_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][2][b] += bm->diagnost[b][Planktiv_S_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][3][b] += bm->diagnost[b][Planktiv_S_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][4][b] += bm->diagnost[b][Planktiv_S_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][5][b] += bm->diagnost[b][Planktiv_S_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][6][b] += bm->diagnost[b][Planktiv_S_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][7][b] += bm->diagnost[b][Planktiv_S_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][8][b] += bm->diagnost[b][Planktiv_S_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FPS_id][9][b] += bm->diagnost[b][Planktiv_S_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FPS_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][0][b] += bm->diagnost[b][Planktiv_S_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][1][b] += bm->diagnost[b][Planktiv_S_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][2][b] += bm->diagnost[b][Planktiv_S_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][3][b] += bm->diagnost[b][Planktiv_S_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][4][b] += bm->diagnost[b][Planktiv_S_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][5][b] += bm->diagnost[b][Planktiv_S_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][6][b] += bm->diagnost[b][Planktiv_S_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][7][b] += bm->diagnost[b][Planktiv_S_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][8][b] += bm->diagnost[b][Planktiv_S_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FPS_id][9][b] += bm->diagnost[b][Planktiv_S_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Deep piscivores */
				biolVERTinfo[bprod_id][FVD_id][0][b] += bm->diagnost[b][Pisciv_D_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][1][b] += bm->diagnost[b][Pisciv_D_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][2][b] += bm->diagnost[b][Pisciv_D_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][3][b] += bm->diagnost[b][Pisciv_D_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][4][b] += bm->diagnost[b][Pisciv_D_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][5][b] += bm->diagnost[b][Pisciv_D_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][6][b] += bm->diagnost[b][Pisciv_D_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][7][b] += bm->diagnost[b][Pisciv_D_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][8][b] += bm->diagnost[b][Pisciv_D_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVD_id][9][b] += bm->diagnost[b][Pisciv_D_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FVD_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][0][b] += bm->diagnost[b][Pisciv_D_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][1][b] += bm->diagnost[b][Pisciv_D_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][2][b] += bm->diagnost[b][Pisciv_D_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][3][b] += bm->diagnost[b][Pisciv_D_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][4][b] += bm->diagnost[b][Pisciv_D_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][5][b] += bm->diagnost[b][Pisciv_D_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][6][b] += bm->diagnost[b][Pisciv_D_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][7][b] += bm->diagnost[b][Pisciv_D_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][8][b] += bm->diagnost[b][Pisciv_D_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVD_id][9][b] += bm->diagnost[b][Pisciv_D_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Vulnerable piscivores */
				biolVERTinfo[bprod_id][FVV_id][0][b] += bm->diagnost[b][Pisciv_V_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][1][b] += bm->diagnost[b][Pisciv_V_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][2][b] += bm->diagnost[b][Pisciv_V_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][3][b] += bm->diagnost[b][Pisciv_V_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][4][b] += bm->diagnost[b][Pisciv_V_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][5][b] += bm->diagnost[b][Pisciv_V_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][6][b] += bm->diagnost[b][Pisciv_V_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][7][b] += bm->diagnost[b][Pisciv_V_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][8][b] += bm->diagnost[b][Pisciv_V_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVV_id][9][b] += bm->diagnost[b][Pisciv_V_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FVV_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][0][b] += bm->diagnost[b][Pisciv_V_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][1][b] += bm->diagnost[b][Pisciv_V_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][2][b] += bm->diagnost[b][Pisciv_V_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][3][b] += bm->diagnost[b][Pisciv_V_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][4][b] += bm->diagnost[b][Pisciv_V_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][5][b] += bm->diagnost[b][Pisciv_V_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][6][b] += bm->diagnost[b][Pisciv_V_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][7][b] += bm->diagnost[b][Pisciv_V_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][8][b] += bm->diagnost[b][Pisciv_V_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVV_id][9][b] += bm->diagnost[b][Pisciv_V_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Shallow piscivores */
				biolVERTinfo[bprod_id][FVS_id][0][b] += bm->diagnost[b][Pisciv_S_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][1][b] += bm->diagnost[b][Pisciv_S_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][2][b] += bm->diagnost[b][Pisciv_S_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][3][b] += bm->diagnost[b][Pisciv_S_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][4][b] += bm->diagnost[b][Pisciv_S_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][5][b] += bm->diagnost[b][Pisciv_S_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][6][b] += bm->diagnost[b][Pisciv_S_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][7][b] += bm->diagnost[b][Pisciv_S_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][8][b] += bm->diagnost[b][Pisciv_S_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVS_id][9][b] += bm->diagnost[b][Pisciv_S_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FVS_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][0][b] += bm->diagnost[b][Pisciv_S_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][1][b] += bm->diagnost[b][Pisciv_S_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][2][b] += bm->diagnost[b][Pisciv_S_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][3][b] += bm->diagnost[b][Pisciv_S_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][4][b] += bm->diagnost[b][Pisciv_S_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][5][b] += bm->diagnost[b][Pisciv_S_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][6][b] += bm->diagnost[b][Pisciv_S_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][7][b] += bm->diagnost[b][Pisciv_S_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][8][b] += bm->diagnost[b][Pisciv_S_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVS_id][9][b] += bm->diagnost[b][Pisciv_S_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Large piscivores */
				biolVERTinfo[bprod_id][FVT_id][0][b] += bm->diagnost[b][Pisciv_T_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][1][b] += bm->diagnost[b][Pisciv_T_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][2][b] += bm->diagnost[b][Pisciv_T_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][3][b] += bm->diagnost[b][Pisciv_T_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][4][b] += bm->diagnost[b][Pisciv_T_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][5][b] += bm->diagnost[b][Pisciv_T_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][6][b] += bm->diagnost[b][Pisciv_T_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][7][b] += bm->diagnost[b][Pisciv_T_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][8][b] += bm->diagnost[b][Pisciv_T_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVT_id][9][b] += bm->diagnost[b][Pisciv_T_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FVT_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][0][b] += bm->diagnost[b][Pisciv_T_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][1][b] += bm->diagnost[b][Pisciv_T_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][2][b] += bm->diagnost[b][Pisciv_T_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][3][b] += bm->diagnost[b][Pisciv_T_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][4][b] += bm->diagnost[b][Pisciv_T_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][5][b] += bm->diagnost[b][Pisciv_T_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][6][b] += bm->diagnost[b][Pisciv_T_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][7][b] += bm->diagnost[b][Pisciv_T_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][8][b] += bm->diagnost[b][Pisciv_T_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVT_id][9][b] += bm->diagnost[b][Pisciv_T_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Other piscivores */
				biolVERTinfo[bprod_id][FVB_id][0][b] += bm->diagnost[b][Pisciv_B_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][1][b] += bm->diagnost[b][Pisciv_B_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][2][b] += bm->diagnost[b][Pisciv_B_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][3][b] += bm->diagnost[b][Pisciv_B_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][4][b] += bm->diagnost[b][Pisciv_B_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][5][b] += bm->diagnost[b][Pisciv_B_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][6][b] += bm->diagnost[b][Pisciv_B_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][7][b] += bm->diagnost[b][Pisciv_B_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][8][b] += bm->diagnost[b][Pisciv_B_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVB_id][9][b] += bm->diagnost[b][Pisciv_B_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FVB_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][0][b] += bm->diagnost[b][Pisciv_B_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][1][b] += bm->diagnost[b][Pisciv_B_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][2][b] += bm->diagnost[b][Pisciv_B_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][3][b] += bm->diagnost[b][Pisciv_B_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][4][b] += bm->diagnost[b][Pisciv_B_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][5][b] += bm->diagnost[b][Pisciv_B_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][6][b] += bm->diagnost[b][Pisciv_B_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][7][b] += bm->diagnost[b][Pisciv_B_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][8][b] += bm->diagnost[b][Pisciv_B_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVB_id][9][b] += bm->diagnost[b][Pisciv_B_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Other tuna */
				biolVERTinfo[bprod_id][FVO_id][0][b] += bm->diagnost[b][Pisciv_O_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][1][b] += bm->diagnost[b][Pisciv_O_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][2][b] += bm->diagnost[b][Pisciv_O_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][3][b] += bm->diagnost[b][Pisciv_O_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][4][b] += bm->diagnost[b][Pisciv_O_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][5][b] += bm->diagnost[b][Pisciv_O_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][6][b] += bm->diagnost[b][Pisciv_O_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][7][b] += bm->diagnost[b][Pisciv_O_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][8][b] += bm->diagnost[b][Pisciv_O_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FVO_id][9][b] += bm->diagnost[b][Pisciv_O_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FVO_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][0][b] += bm->diagnost[b][Pisciv_O_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][1][b] += bm->diagnost[b][Pisciv_O_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][2][b] += bm->diagnost[b][Pisciv_O_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][3][b] += bm->diagnost[b][Pisciv_O_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][4][b] += bm->diagnost[b][Pisciv_O_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][5][b] += bm->diagnost[b][Pisciv_O_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][6][b] += bm->diagnost[b][Pisciv_O_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][7][b] += bm->diagnost[b][Pisciv_O_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][8][b] += bm->diagnost[b][Pisciv_O_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FVO_id][9][b] += bm->diagnost[b][Pisciv_O_Fish10_Eat_i] * bm->boxes[b].botz;
									
				/* Benthopelagics */
				biolVERTinfo[bprod_id][FBP_id][0][b] += bm->diagnost[b][Benthopel_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][1][b] += bm->diagnost[b][Benthopel_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][2][b] += bm->diagnost[b][Benthopel_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][3][b] += bm->diagnost[b][Benthopel_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][4][b] += bm->diagnost[b][Benthopel_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][5][b] += bm->diagnost[b][Benthopel_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][6][b] += bm->diagnost[b][Benthopel_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][7][b] += bm->diagnost[b][Benthopel_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][8][b] += bm->diagnost[b][Benthopel_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FBP_id][9][b] += bm->diagnost[b][Benthopel_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FBP_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][0][b] += bm->diagnost[b][Benthopel_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][1][b] += bm->diagnost[b][Benthopel_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][2][b] += bm->diagnost[b][Benthopel_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][3][b] += bm->diagnost[b][Benthopel_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][4][b] += bm->diagnost[b][Benthopel_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][5][b] += bm->diagnost[b][Benthopel_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][6][b] += bm->diagnost[b][Benthopel_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][7][b] += bm->diagnost[b][Benthopel_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][8][b] += bm->diagnost[b][Benthopel_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FBP_id][9][b] += bm->diagnost[b][Benthopel_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Migratory mesopelagics */
				biolVERTinfo[bprod_id][FMM_id][0][b] += bm->diagnost[b][Mesopel_M_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][1][b] += bm->diagnost[b][Mesopel_M_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][2][b] += bm->diagnost[b][Mesopel_M_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][3][b] += bm->diagnost[b][Mesopel_M_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][4][b] += bm->diagnost[b][Mesopel_M_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][5][b] += bm->diagnost[b][Mesopel_M_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][6][b] += bm->diagnost[b][Mesopel_M_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][7][b] += bm->diagnost[b][Mesopel_M_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][8][b] += bm->diagnost[b][Mesopel_M_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMM_id][9][b] += bm->diagnost[b][Mesopel_M_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FMM_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][0][b] += bm->diagnost[b][Mesopel_M_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][1][b] += bm->diagnost[b][Mesopel_M_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][2][b] += bm->diagnost[b][Mesopel_M_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][3][b] += bm->diagnost[b][Mesopel_M_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][4][b] += bm->diagnost[b][Mesopel_M_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][5][b] += bm->diagnost[b][Mesopel_M_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][6][b] += bm->diagnost[b][Mesopel_M_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][7][b] += bm->diagnost[b][Mesopel_M_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][8][b] += bm->diagnost[b][Mesopel_M_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMM_id][9][b] += bm->diagnost[b][Mesopel_M_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Non-migratory mesopelagics */
				biolVERTinfo[bprod_id][FMN_id][0][b] += bm->diagnost[b][Mesopel_N_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][1][b] += bm->diagnost[b][Mesopel_N_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][2][b] += bm->diagnost[b][Mesopel_N_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][3][b] += bm->diagnost[b][Mesopel_N_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][4][b] += bm->diagnost[b][Mesopel_N_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][5][b] += bm->diagnost[b][Mesopel_N_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][6][b] += bm->diagnost[b][Mesopel_N_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][7][b] += bm->diagnost[b][Mesopel_N_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][8][b] += bm->diagnost[b][Mesopel_N_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FMN_id][9][b] += bm->diagnost[b][Mesopel_N_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FMN_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][0][b] += bm->diagnost[b][Mesopel_N_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][1][b] += bm->diagnost[b][Mesopel_N_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][2][b] += bm->diagnost[b][Mesopel_N_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][3][b] += bm->diagnost[b][Mesopel_N_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][4][b] += bm->diagnost[b][Mesopel_N_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][5][b] += bm->diagnost[b][Mesopel_N_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][6][b] += bm->diagnost[b][Mesopel_N_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][7][b] += bm->diagnost[b][Mesopel_N_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][8][b] += bm->diagnost[b][Mesopel_N_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FMN_id][9][b] += bm->diagnost[b][Mesopel_N_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Deep demersal fish */
				biolVERTinfo[bprod_id][FDD_id][0][b] += bm->diagnost[b][Demersal_D_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][1][b] += bm->diagnost[b][Demersal_D_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][2][b] += bm->diagnost[b][Demersal_D_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][3][b] += bm->diagnost[b][Demersal_D_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][4][b] += bm->diagnost[b][Demersal_D_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][5][b] += bm->diagnost[b][Demersal_D_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][6][b] += bm->diagnost[b][Demersal_D_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][7][b] += bm->diagnost[b][Demersal_D_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][8][b] += bm->diagnost[b][Demersal_D_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDD_id][9][b] += bm->diagnost[b][Demersal_D_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDD_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][0][b] += bm->diagnost[b][Demersal_D_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][1][b] += bm->diagnost[b][Demersal_D_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][2][b] += bm->diagnost[b][Demersal_D_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][3][b] += bm->diagnost[b][Demersal_D_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][4][b] += bm->diagnost[b][Demersal_D_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][5][b] += bm->diagnost[b][Demersal_D_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][6][b] += bm->diagnost[b][Demersal_D_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][7][b] += bm->diagnost[b][Demersal_D_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][8][b] += bm->diagnost[b][Demersal_D_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDD_id][9][b] += bm->diagnost[b][Demersal_D_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Shallow demersal fish */
				biolVERTinfo[bprod_id][FDS_id][0][b] += bm->diagnost[b][Demersal_S_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][1][b] += bm->diagnost[b][Demersal_S_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][2][b] += bm->diagnost[b][Demersal_S_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][3][b] += bm->diagnost[b][Demersal_S_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][4][b] += bm->diagnost[b][Demersal_S_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][5][b] += bm->diagnost[b][Demersal_S_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][6][b] += bm->diagnost[b][Demersal_S_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][7][b] += bm->diagnost[b][Demersal_S_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][8][b] += bm->diagnost[b][Demersal_S_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDS_id][9][b] += bm->diagnost[b][Demersal_S_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDS_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][0][b] += bm->diagnost[b][Demersal_S_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][1][b] += bm->diagnost[b][Demersal_S_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][2][b] += bm->diagnost[b][Demersal_S_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][3][b] += bm->diagnost[b][Demersal_S_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][4][b] += bm->diagnost[b][Demersal_S_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][5][b] += bm->diagnost[b][Demersal_S_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][6][b] += bm->diagnost[b][Demersal_S_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][7][b] += bm->diagnost[b][Demersal_S_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][8][b] += bm->diagnost[b][Demersal_S_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDS_id][9][b] += bm->diagnost[b][Demersal_S_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Other shallow demersal fish */
				biolVERTinfo[bprod_id][FDB_id][0][b] += bm->diagnost[b][Demersal_B_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][1][b] += bm->diagnost[b][Demersal_B_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][2][b] += bm->diagnost[b][Demersal_B_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][3][b] += bm->diagnost[b][Demersal_B_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][4][b] += bm->diagnost[b][Demersal_B_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][5][b] += bm->diagnost[b][Demersal_B_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][6][b] += bm->diagnost[b][Demersal_B_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][7][b] += bm->diagnost[b][Demersal_B_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][8][b] += bm->diagnost[b][Demersal_B_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDB_id][9][b] += bm->diagnost[b][Demersal_B_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDB_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][0][b] += bm->diagnost[b][Demersal_B_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][1][b] += bm->diagnost[b][Demersal_B_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][2][b] += bm->diagnost[b][Demersal_B_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][3][b] += bm->diagnost[b][Demersal_B_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][4][b] += bm->diagnost[b][Demersal_B_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][5][b] += bm->diagnost[b][Demersal_B_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][6][b] += bm->diagnost[b][Demersal_B_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][7][b] += bm->diagnost[b][Demersal_B_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][8][b] += bm->diagnost[b][Demersal_B_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDB_id][9][b] += bm->diagnost[b][Demersal_B_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Other deep demersal fish */
				biolVERTinfo[bprod_id][FDC_id][0][b] += bm->diagnost[b][Demersal_DC_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][1][b] += bm->diagnost[b][Demersal_DC_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][2][b] += bm->diagnost[b][Demersal_DC_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][3][b] += bm->diagnost[b][Demersal_DC_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][4][b] += bm->diagnost[b][Demersal_DC_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][5][b] += bm->diagnost[b][Demersal_DC_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][6][b] += bm->diagnost[b][Demersal_DC_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][7][b] += bm->diagnost[b][Demersal_DC_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][8][b] += bm->diagnost[b][Demersal_DC_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDC_id][9][b] += bm->diagnost[b][Demersal_DC_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDC_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][0][b] += bm->diagnost[b][Demersal_DC_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][1][b] += bm->diagnost[b][Demersal_DC_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][2][b] += bm->diagnost[b][Demersal_DC_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][3][b] += bm->diagnost[b][Demersal_DC_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][4][b] += bm->diagnost[b][Demersal_DC_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][5][b] += bm->diagnost[b][Demersal_DC_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][6][b] += bm->diagnost[b][Demersal_DC_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][7][b] += bm->diagnost[b][Demersal_DC_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][8][b] += bm->diagnost[b][Demersal_DC_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDC_id][9][b] += bm->diagnost[b][Demersal_DC_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Longlived deep demersal fish */
				biolVERTinfo[bprod_id][FDO_id][0][b] += bm->diagnost[b][Demersal_O_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][1][b] += bm->diagnost[b][Demersal_O_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][2][b] += bm->diagnost[b][Demersal_O_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][3][b] += bm->diagnost[b][Demersal_O_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][4][b] += bm->diagnost[b][Demersal_O_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][5][b] += bm->diagnost[b][Demersal_O_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][6][b] += bm->diagnost[b][Demersal_O_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][7][b] += bm->diagnost[b][Demersal_O_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][8][b] += bm->diagnost[b][Demersal_O_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDO_id][9][b] += bm->diagnost[b][Demersal_O_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDO_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][0][b] += bm->diagnost[b][Demersal_O_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][1][b] += bm->diagnost[b][Demersal_O_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][2][b] += bm->diagnost[b][Demersal_O_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][3][b] += bm->diagnost[b][Demersal_O_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][4][b] += bm->diagnost[b][Demersal_O_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][5][b] += bm->diagnost[b][Demersal_O_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][6][b] += bm->diagnost[b][Demersal_O_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][7][b] += bm->diagnost[b][Demersal_O_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][8][b] += bm->diagnost[b][Demersal_O_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDO_id][9][b] += bm->diagnost[b][Demersal_O_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Flat deep demersal fish */
				biolVERTinfo[bprod_id][FDF_id][0][b] += bm->diagnost[b][Demersal_F_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][1][b] += bm->diagnost[b][Demersal_F_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][2][b] += bm->diagnost[b][Demersal_F_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][3][b] += bm->diagnost[b][Demersal_F_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][4][b] += bm->diagnost[b][Demersal_F_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][5][b] += bm->diagnost[b][Demersal_F_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][6][b] += bm->diagnost[b][Demersal_F_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][7][b] += bm->diagnost[b][Demersal_F_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][8][b] += bm->diagnost[b][Demersal_F_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][9][b] += bm->diagnost[b][Demersal_F_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][0][b] += bm->diagnost[b][Demersal_F_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][1][b] += bm->diagnost[b][Demersal_F_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][2][b] += bm->diagnost[b][Demersal_F_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][3][b] += bm->diagnost[b][Demersal_F_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][4][b] += bm->diagnost[b][Demersal_F_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][5][b] += bm->diagnost[b][Demersal_F_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][6][b] += bm->diagnost[b][Demersal_F_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][7][b] += bm->diagnost[b][Demersal_F_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][8][b] += bm->diagnost[b][Demersal_F_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][9][b] += bm->diagnost[b][Demersal_F_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Estuarine demersal fish */
				biolVERTinfo[bprod_id][FDE_id][0][b] += bm->diagnost[b][Demersal_E_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][1][b] += bm->diagnost[b][Demersal_E_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][2][b] += bm->diagnost[b][Demersal_E_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][3][b] += bm->diagnost[b][Demersal_E_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][4][b] += bm->diagnost[b][Demersal_E_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][5][b] += bm->diagnost[b][Demersal_E_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][6][b] += bm->diagnost[b][Demersal_E_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][7][b] += bm->diagnost[b][Demersal_E_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][8][b] += bm->diagnost[b][Demersal_E_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][9][b] += bm->diagnost[b][Demersal_E_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][0][b] += bm->diagnost[b][Demersal_E_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][1][b] += bm->diagnost[b][Demersal_E_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][2][b] += bm->diagnost[b][Demersal_E_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][3][b] += bm->diagnost[b][Demersal_E_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][4][b] += bm->diagnost[b][Demersal_E_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][5][b] += bm->diagnost[b][Demersal_E_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][6][b] += bm->diagnost[b][Demersal_E_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][7][b] += bm->diagnost[b][Demersal_E_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][8][b] += bm->diagnost[b][Demersal_E_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][9][b] += bm->diagnost[b][Demersal_E_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Protected demersal fish */
				biolVERTinfo[bprod_id][FDF_id][0][b] += bm->diagnost[b][Demersal_P_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][1][b] += bm->diagnost[b][Demersal_P_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][2][b] += bm->diagnost[b][Demersal_P_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][3][b] += bm->diagnost[b][Demersal_P_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][4][b] += bm->diagnost[b][Demersal_P_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][5][b] += bm->diagnost[b][Demersal_P_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][6][b] += bm->diagnost[b][Demersal_P_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][7][b] += bm->diagnost[b][Demersal_P_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][8][b] += bm->diagnost[b][Demersal_P_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDF_id][9][b] += bm->diagnost[b][Demersal_P_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDF_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][0][b] += bm->diagnost[b][Demersal_P_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][1][b] += bm->diagnost[b][Demersal_P_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][2][b] += bm->diagnost[b][Demersal_P_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][3][b] += bm->diagnost[b][Demersal_P_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][4][b] += bm->diagnost[b][Demersal_P_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][5][b] += bm->diagnost[b][Demersal_P_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][6][b] += bm->diagnost[b][Demersal_P_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][7][b] += bm->diagnost[b][Demersal_P_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][8][b] += bm->diagnost[b][Demersal_P_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDF_id][9][b] += bm->diagnost[b][Demersal_P_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Miscellaneous demersal fish */
				biolVERTinfo[bprod_id][FDE_id][0][b] += bm->diagnost[b][Demersal_M_Fish1_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][1][b] += bm->diagnost[b][Demersal_M_Fish2_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][2][b] += bm->diagnost[b][Demersal_M_Fish3_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][3][b] += bm->diagnost[b][Demersal_M_Fish4_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][4][b] += bm->diagnost[b][Demersal_M_Fish5_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][5][b] += bm->diagnost[b][Demersal_M_Fish6_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][6][b] += bm->diagnost[b][Demersal_M_Fish7_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][7][b] += bm->diagnost[b][Demersal_M_Fish8_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][8][b] += bm->diagnost[b][Demersal_M_Fish9_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][FDE_id][9][b] += bm->diagnost[b][Demersal_M_Fish10_Growth_i] * biolVERTinfo[bstocknums_id][FDE_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][0][b] += bm->diagnost[b][Demersal_M_Fish1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][1][b] += bm->diagnost[b][Demersal_M_Fish2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][2][b] += bm->diagnost[b][Demersal_M_Fish3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][3][b] += bm->diagnost[b][Demersal_M_Fish4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][4][b] += bm->diagnost[b][Demersal_M_Fish5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][5][b] += bm->diagnost[b][Demersal_M_Fish6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][6][b] += bm->diagnost[b][Demersal_M_Fish7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][7][b] += bm->diagnost[b][Demersal_M_Fish8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][8][b] += bm->diagnost[b][Demersal_M_Fish9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][FDE_id][9][b] += bm->diagnost[b][Demersal_M_Fish10_Eat_i] * bm->boxes[b].botz;
				
				/* Other demersal sharks */
				biolVERTinfo[bprod_id][SHB_id][0][b] += bm->diagnost[b][Shark_B1_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][1][b] += bm->diagnost[b][Shark_B2_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][2][b] += bm->diagnost[b][Shark_B3_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][3][b] += bm->diagnost[b][Shark_B4_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][4][b] += bm->diagnost[b][Shark_B5_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][5][b] += bm->diagnost[b][Shark_B6_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][6][b] += bm->diagnost[b][Shark_B7_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][7][b] += bm->diagnost[b][Shark_B8_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][8][b] += bm->diagnost[b][Shark_B9_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHB_id][9][b] += bm->diagnost[b][Shark_B10_Growth_i] * biolVERTinfo[bstocknums_id][SHB_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][0][b] += bm->diagnost[b][Shark_B1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][1][b] += bm->diagnost[b][Shark_B2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][2][b] += bm->diagnost[b][Shark_B3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][3][b] += bm->diagnost[b][Shark_B4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][4][b] += bm->diagnost[b][Shark_B5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][5][b] += bm->diagnost[b][Shark_B6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][6][b] += bm->diagnost[b][Shark_B7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][7][b] += bm->diagnost[b][Shark_B8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][8][b] += bm->diagnost[b][Shark_B9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHB_id][9][b] += bm->diagnost[b][Shark_B10_Eat_i] * bm->boxes[b].botz;
				
				/* Reef sharks */
				biolVERTinfo[bprod_id][SHR_id][0][b] += bm->diagnost[b][Shark_R1_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][1][b] += bm->diagnost[b][Shark_R2_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][2][b] += bm->diagnost[b][Shark_R3_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][3][b] += bm->diagnost[b][Shark_R4_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][4][b] += bm->diagnost[b][Shark_R5_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][5][b] += bm->diagnost[b][Shark_R6_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][6][b] += bm->diagnost[b][Shark_R7_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][7][b] += bm->diagnost[b][Shark_R8_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][8][b] += bm->diagnost[b][Shark_R9_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHR_id][9][b] += bm->diagnost[b][Shark_R10_Growth_i] * biolVERTinfo[bstocknums_id][SHR_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][0][b] += bm->diagnost[b][Shark_R1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][1][b] += bm->diagnost[b][Shark_R2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][2][b] += bm->diagnost[b][Shark_R3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][3][b] += bm->diagnost[b][Shark_R4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][4][b] += bm->diagnost[b][Shark_R5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][5][b] += bm->diagnost[b][Shark_R6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][6][b] += bm->diagnost[b][Shark_R7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][7][b] += bm->diagnost[b][Shark_R8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][8][b] += bm->diagnost[b][Shark_R9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHR_id][9][b] += bm->diagnost[b][Shark_R10_Eat_i] * bm->boxes[b].botz;
				
				/* Demersal sharks */
				biolVERTinfo[bprod_id][SHD_id][0][b] += bm->diagnost[b][Shark_D1_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][1][b] += bm->diagnost[b][Shark_D2_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][2][b] += bm->diagnost[b][Shark_D3_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][3][b] += bm->diagnost[b][Shark_D4_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][4][b] += bm->diagnost[b][Shark_D5_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][5][b] += bm->diagnost[b][Shark_D6_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][6][b] += bm->diagnost[b][Shark_D7_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][7][b] += bm->diagnost[b][Shark_D8_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][8][b] += bm->diagnost[b][Shark_D9_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHD_id][9][b] += bm->diagnost[b][Shark_D10_Growth_i] * biolVERTinfo[bstocknums_id][SHD_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][0][b] += bm->diagnost[b][Shark_D1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][1][b] += bm->diagnost[b][Shark_D2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][2][b] += bm->diagnost[b][Shark_D3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][3][b] += bm->diagnost[b][Shark_D4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][4][b] += bm->diagnost[b][Shark_D5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][5][b] += bm->diagnost[b][Shark_D6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][6][b] += bm->diagnost[b][Shark_D7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][7][b] += bm->diagnost[b][Shark_D8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][8][b] += bm->diagnost[b][Shark_D9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHD_id][9][b] += bm->diagnost[b][Shark_D10_Eat_i] * bm->boxes[b].botz;

				/* Dogfish */
				biolVERTinfo[bprod_id][SHC_id][0][b] += bm->diagnost[b][Shark_C1_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][1][b] += bm->diagnost[b][Shark_C2_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][2][b] += bm->diagnost[b][Shark_C3_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][3][b] += bm->diagnost[b][Shark_C4_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][4][b] += bm->diagnost[b][Shark_C5_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][5][b] += bm->diagnost[b][Shark_C6_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][6][b] += bm->diagnost[b][Shark_C7_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][7][b] += bm->diagnost[b][Shark_C8_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][8][b] += bm->diagnost[b][Shark_C9_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHC_id][9][b] += bm->diagnost[b][Shark_C10_Growth_i] * biolVERTinfo[bstocknums_id][SHC_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][0][b] += bm->diagnost[b][Shark_C1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][1][b] += bm->diagnost[b][Shark_C2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][2][b] += bm->diagnost[b][Shark_C3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][3][b] += bm->diagnost[b][Shark_C4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][4][b] += bm->diagnost[b][Shark_C5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][5][b] += bm->diagnost[b][Shark_C6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][6][b] += bm->diagnost[b][Shark_C7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][7][b] += bm->diagnost[b][Shark_C8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][8][b] += bm->diagnost[b][Shark_C9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHC_id][9][b] += bm->diagnost[b][Shark_C10_Eat_i] * bm->boxes[b].botz;

				/* Pelagic sharks */
				biolVERTinfo[bprod_id][SHP_id][0][b] += bm->diagnost[b][Shark_P1_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][1][b] += bm->diagnost[b][Shark_P2_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][2][b] += bm->diagnost[b][Shark_P3_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][3][b] += bm->diagnost[b][Shark_P4_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][4][b] += bm->diagnost[b][Shark_P5_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][5][b] += bm->diagnost[b][Shark_P6_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][6][b] += bm->diagnost[b][Shark_P7_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][7][b] += bm->diagnost[b][Shark_P8_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][8][b] += bm->diagnost[b][Shark_P9_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SHP_id][9][b] += bm->diagnost[b][Shark_P10_Growth_i] * biolVERTinfo[bstocknums_id][SHP_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][0][b] += bm->diagnost[b][Shark_P1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][1][b] += bm->diagnost[b][Shark_P2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][2][b] += bm->diagnost[b][Shark_P3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][3][b] += bm->diagnost[b][Shark_P4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][4][b] += bm->diagnost[b][Shark_P5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][5][b] += bm->diagnost[b][Shark_P6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][6][b] += bm->diagnost[b][Shark_P7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][7][b] += bm->diagnost[b][Shark_P8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][8][b] += bm->diagnost[b][Shark_P9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SHP_id][9][b] += bm->diagnost[b][Shark_P10_Eat_i] * bm->boxes[b].botz;
				
				/* Skates and Rays */
				biolVERTinfo[bprod_id][SSK_id][0][b] += bm->diagnost[b][SkateRay1_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][1][b] += bm->diagnost[b][SkateRay2_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][2][b] += bm->diagnost[b][SkateRay3_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][3][b] += bm->diagnost[b][SkateRay4_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][4][b] += bm->diagnost[b][SkateRay5_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][5][b] += bm->diagnost[b][SkateRay6_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][6][b] += bm->diagnost[b][SkateRay7_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][7][b] += bm->diagnost[b][SkateRay8_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][8][b] += bm->diagnost[b][SkateRay9_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SSK_id][9][b] += bm->diagnost[b][SkateRay10_Growth_i] * biolVERTinfo[bstocknums_id][SSK_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][0][b] += bm->diagnost[b][SkateRay1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][1][b] += bm->diagnost[b][SkateRay2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][2][b] += bm->diagnost[b][SkateRay3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][3][b] += bm->diagnost[b][SkateRay4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][4][b] += bm->diagnost[b][SkateRay5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][5][b] += bm->diagnost[b][SkateRay6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][6][b] += bm->diagnost[b][SkateRay7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][7][b] += bm->diagnost[b][SkateRay8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][8][b] += bm->diagnost[b][SkateRay9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SSK_id][9][b] += bm->diagnost[b][SkateRay10_Eat_i] * bm->boxes[b].botz;
				
				/* Reptiles */
				biolVERTinfo[bprod_id][REP_id][0][b] += bm->diagnost[b][Reptile1_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][1][b] += bm->diagnost[b][Reptile2_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][2][b] += bm->diagnost[b][Reptile3_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][3][b] += bm->diagnost[b][Reptile4_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][4][b] += bm->diagnost[b][Reptile5_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][5][b] += bm->diagnost[b][Reptile6_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][6][b] += bm->diagnost[b][Reptile7_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][7][b] += bm->diagnost[b][Reptile8_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][8][b] += bm->diagnost[b][Reptile9_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][REP_id][9][b] += bm->diagnost[b][Reptile10_Growth_i] * biolVERTinfo[bstocknums_id][REP_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][0][b] += bm->diagnost[b][Reptile1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][1][b] += bm->diagnost[b][Reptile2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][2][b] += bm->diagnost[b][Reptile3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][3][b] += bm->diagnost[b][Reptile4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][4][b] += bm->diagnost[b][Reptile5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][5][b] += bm->diagnost[b][Reptile6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][6][b] += bm->diagnost[b][Reptile7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][7][b] += bm->diagnost[b][Reptile8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][8][b] += bm->diagnost[b][Reptile9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][REP_id][9][b] += bm->diagnost[b][Reptile10_Eat_i] * bm->boxes[b].botz;
				
				/* Dugongs */
				biolVERTinfo[bprod_id][WDG_id][0][b] += bm->diagnost[b][Dugong1_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][1][b] += bm->diagnost[b][Dugong2_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][2][b] += bm->diagnost[b][Dugong3_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][3][b] += bm->diagnost[b][Dugong4_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][4][b] += bm->diagnost[b][Dugong5_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][5][b] += bm->diagnost[b][Dugong6_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][6][b] += bm->diagnost[b][Dugong7_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][7][b] += bm->diagnost[b][Dugong8_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][8][b] += bm->diagnost[b][Dugong9_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WDG_id][9][b] += bm->diagnost[b][Dugong10_Growth_i] * biolVERTinfo[bstocknums_id][WDG_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][0][b] += bm->diagnost[b][Dugong1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][1][b] += bm->diagnost[b][Dugong2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][2][b] += bm->diagnost[b][Dugong3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][3][b] += bm->diagnost[b][Dugong4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][4][b] += bm->diagnost[b][Dugong5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][5][b] += bm->diagnost[b][Dugong6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][6][b] += bm->diagnost[b][Dugong7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][7][b] += bm->diagnost[b][Dugong8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][8][b] += bm->diagnost[b][Dugong9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WDG_id][9][b] += bm->diagnost[b][Dugong10_Eat_i] * bm->boxes[b].botz;

				/* Seabirds */
				biolVERTinfo[bprod_id][SB_id][0][b] += bm->diagnost[b][Seabird1_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][1][b] += bm->diagnost[b][Seabird2_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][2][b] += bm->diagnost[b][Seabird3_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][3][b] += bm->diagnost[b][Seabird4_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][4][b] += bm->diagnost[b][Seabird5_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][5][b] += bm->diagnost[b][Seabird6_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][6][b] += bm->diagnost[b][Seabird7_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][7][b] += bm->diagnost[b][Seabird8_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][8][b] += bm->diagnost[b][Seabird9_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SB_id][9][b] += bm->diagnost[b][Seabird10_Growth_i] * biolVERTinfo[bstocknums_id][SB_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][0][b] += bm->diagnost[b][Seabird1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][1][b] += bm->diagnost[b][Seabird2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][2][b] += bm->diagnost[b][Seabird3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][3][b] += bm->diagnost[b][Seabird4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][4][b] += bm->diagnost[b][Seabird5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][5][b] += bm->diagnost[b][Seabird6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][6][b] += bm->diagnost[b][Seabird7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][7][b] += bm->diagnost[b][Seabird8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][8][b] += bm->diagnost[b][Seabird9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SB_id][9][b] += bm->diagnost[b][Seabird10_Eat_i] * bm->boxes[b].botz;
				
				/* Penguins */
				biolVERTinfo[bprod_id][SP_id][0][b] += bm->diagnost[b][Penguin1_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][1][b] += bm->diagnost[b][Penguin2_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][2][b] += bm->diagnost[b][Penguin3_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][3][b] += bm->diagnost[b][Penguin4_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][4][b] += bm->diagnost[b][Penguin5_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][5][b] += bm->diagnost[b][Penguin6_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][6][b] += bm->diagnost[b][Penguin7_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][7][b] += bm->diagnost[b][Penguin8_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][8][b] += bm->diagnost[b][Penguin9_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][SP_id][9][b] += bm->diagnost[b][Penguin10_Growth_i] * biolVERTinfo[bstocknums_id][SP_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][0][b] += bm->diagnost[b][Penguin1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][1][b] += bm->diagnost[b][Penguin2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][2][b] += bm->diagnost[b][Penguin3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][3][b] += bm->diagnost[b][Penguin4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][4][b] += bm->diagnost[b][Penguin5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][5][b] += bm->diagnost[b][Penguin6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][6][b] += bm->diagnost[b][Penguin7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][7][b] += bm->diagnost[b][Penguin8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][8][b] += bm->diagnost[b][Penguin9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][SP_id][9][b] += bm->diagnost[b][Penguin10_Eat_i] * bm->boxes[b].botz;
				
				/* Pinnipeds */
				biolVERTinfo[bprod_id][PIN_id][0][b] += bm->diagnost[b][Pinniped1_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][1][b] += bm->diagnost[b][Pinniped2_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][2][b] += bm->diagnost[b][Pinniped3_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][3][b] += bm->diagnost[b][Pinniped4_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][4][b] += bm->diagnost[b][Pinniped5_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][5][b] += bm->diagnost[b][Pinniped6_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][6][b] += bm->diagnost[b][Pinniped7_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][7][b] += bm->diagnost[b][Pinniped8_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][8][b] += bm->diagnost[b][Pinniped9_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][PIN_id][9][b] += bm->diagnost[b][Pinniped10_Growth_i] * biolVERTinfo[bstocknums_id][PIN_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][0][b] += bm->diagnost[b][Pinniped1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][1][b] += bm->diagnost[b][Pinniped2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][2][b] += bm->diagnost[b][Pinniped3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][3][b] += bm->diagnost[b][Pinniped4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][4][b] += bm->diagnost[b][Pinniped5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][5][b] += bm->diagnost[b][Pinniped6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][6][b] += bm->diagnost[b][Pinniped7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][7][b] += bm->diagnost[b][Pinniped8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][8][b] += bm->diagnost[b][Pinniped9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][PIN_id][9][b] += bm->diagnost[b][Pinniped10_Eat_i] * bm->boxes[b].botz;
				
				/* Baleen whales */
				biolVERTinfo[bprod_id][WHB_id][0][b] += bm->diagnost[b][Whale_Baleen1_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][1][b] += bm->diagnost[b][Whale_Baleen2_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][2][b] += bm->diagnost[b][Whale_Baleen3_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][3][b] += bm->diagnost[b][Whale_Baleen4_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][4][b] += bm->diagnost[b][Whale_Baleen5_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][5][b] += bm->diagnost[b][Whale_Baleen6_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][6][b] += bm->diagnost[b][Whale_Baleen7_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][7][b] += bm->diagnost[b][Whale_Baleen8_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][8][b] += bm->diagnost[b][Whale_Baleen9_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHB_id][9][b] += bm->diagnost[b][Whale_Baleen10_Growth_i] * biolVERTinfo[bstocknums_id][WHB_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][0][b] += bm->diagnost[b][Whale_Baleen1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][1][b] += bm->diagnost[b][Whale_Baleen2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][2][b] += bm->diagnost[b][Whale_Baleen3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][3][b] += bm->diagnost[b][Whale_Baleen4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][4][b] += bm->diagnost[b][Whale_Baleen5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][5][b] += bm->diagnost[b][Whale_Baleen6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][6][b] += bm->diagnost[b][Whale_Baleen7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][7][b] += bm->diagnost[b][Whale_Baleen8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][8][b] += bm->diagnost[b][Whale_Baleen9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHB_id][9][b] += bm->diagnost[b][Whale_Baleen10_Eat_i] * bm->boxes[b].botz;
				
				/* Toothed whales */
				biolVERTinfo[bprod_id][WHT_id][0][b] += bm->diagnost[b][Whale_Tooth1_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][1][b] += bm->diagnost[b][Whale_Tooth2_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][2][b] += bm->diagnost[b][Whale_Tooth3_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][3][b] += bm->diagnost[b][Whale_Tooth4_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][4][b] += bm->diagnost[b][Whale_Tooth5_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][5][b] += bm->diagnost[b][Whale_Tooth6_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][6][b] += bm->diagnost[b][Whale_Tooth7_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][7][b] += bm->diagnost[b][Whale_Tooth8_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][8][b] += bm->diagnost[b][Whale_Tooth9_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHT_id][9][b] += bm->diagnost[b][Whale_Tooth10_Growth_i] * biolVERTinfo[bstocknums_id][WHT_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][0][b] += bm->diagnost[b][Whale_Tooth1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][1][b] += bm->diagnost[b][Whale_Tooth2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][2][b] += bm->diagnost[b][Whale_Tooth3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][3][b] += bm->diagnost[b][Whale_Tooth4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][4][b] += bm->diagnost[b][Whale_Tooth5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][5][b] += bm->diagnost[b][Whale_Tooth6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][6][b] += bm->diagnost[b][Whale_Tooth7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][7][b] += bm->diagnost[b][Whale_Tooth8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][8][b] += bm->diagnost[b][Whale_Tooth9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHT_id][9][b] += bm->diagnost[b][Whale_Tooth10_Eat_i] * bm->boxes[b].botz;

				/* Small toothed whales */
				biolVERTinfo[bprod_id][WHS_id][0][b] += bm->diagnost[b][Whale_Small1_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][0][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][1][b] += bm->diagnost[b][Whale_Small2_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][1][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][2][b] += bm->diagnost[b][Whale_Small3_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][2][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][3][b] += bm->diagnost[b][Whale_Small4_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][3][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][4][b] += bm->diagnost[b][Whale_Small5_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][4][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][5][b] += bm->diagnost[b][Whale_Small6_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][5][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][6][b] += bm->diagnost[b][Whale_Small7_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][6][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][7][b] += bm->diagnost[b][Whale_Small8_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][7][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][8][b] += bm->diagnost[b][Whale_Small9_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][8][b] * bm->boxes[b].botz;
				biolVERTinfo[bprod_id][WHS_id][9][b] += bm->diagnost[b][Whale_Small10_Growth_i] * biolVERTinfo[bstocknums_id][WHS_id][9][b] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][0][b] += bm->diagnost[b][Whale_Small1_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][1][b] += bm->diagnost[b][Whale_Small2_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][2][b] += bm->diagnost[b][Whale_Small3_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][3][b] += bm->diagnost[b][Whale_Small4_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][4][b] += bm->diagnost[b][Whale_Small5_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][5][b] += bm->diagnost[b][Whale_Small6_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][6][b] += bm->diagnost[b][Whale_Small7_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][7][b] += bm->diagnost[b][Whale_Small8_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][8][b] += bm->diagnost[b][Whale_Small9_Eat_i] * bm->boxes[b].botz;
				biolVERTinfo[beat_id][WHS_id][9][b] += bm->diagnost[b][Whale_Small10_Eat_i] * bm->boxes[b].botz;

				if( verbose > 2){
					for(k=0; k<bm->K_num_prod; k++)
						fprintf(ofp,"biolprod[%d][%d]: %e\n", k, b, biolprod[k][b]);
					for(k=0; k<bm->K_num_eat; k++)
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
			if(bm->flagobsdata){
				for(k=0; k<bm->K_num_vert_sp; k++){
					for(ij=0; ij<bm->K_num_cohorts; ij++){
						for(nf=0; nf<bm->K_num_fisheries; nf++){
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

