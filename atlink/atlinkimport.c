/**************************************************************************//**
\file
\brief The code to get variables from EwE to pass to Atlantis

    File:		atlinkimport.c
	Created:	4/9/2008
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2008
	Purpose:	C file for pulling EwE variables to format into 
				Atlantis via link server message
    Note:

    Revisions:

*************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlink.h>
#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#include "atlantisboxmodel.h"

/************************************************************************************
Routine where Atlantis calls EwE and gets state variables from EwE
*/

int GetArrays(MSEBoxModel *bm)
{
	int ans = 0, l=0;

	/* Get data from EwE */
	for(l=0; l<bm->ConvertPRM[ingroup_id]; l++){ 

		/* Call to EwE */
		switch(ImportArray[l][type_id][0][0]){ // Doesn't matter which row,col set called as should have identical type_id
			case TYPE_BIOMASS:
				ans += getBiomass(ImportName[l], ImportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
				break;
			case TYPE_PRODUCTION:
				ans += getProduction(ImportName[l], ImportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                break;
			case TYPE_MORTALITY:
				ans += getMortality(ImportName[l], ImportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                break;
			case TYPE_NUTRIENTS:
				ans += getNutrients(ImportName[l], ImportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                break;
			case TYPE_PHYSCHEM:
				ans += getProperties(ImportName[l], ImportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                break;
			case default:
				quit("GetArrays: This data type does not exist\n");
				break;
		}
	}

	UnpackArray(bm);

	if(ans < bm->ConvertPRM[ingroup_id])
		return 0;
	else
		return 1;
}

/************************************************************************************
Routine to unpack EwE array to Atlantis state variables
*/

void UnpackArrays(MSEBoxModel *bm)
{	
	int layer=0, b=0, nr=0, nc=0, row=0, col=0, k=0;
	double area=0, totval=0;

	/* Update the array */
	switch((int)(bm->ConvertPRM[spacehandling_id])){
		case WEIGHTED_AVERAGE:
			for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
			/* Note only running for biomass pools for now.
			   More consultation needed with Villy for age structured groups as will
			   need to know about stanzas etc in EwE
			*/
				if(FunctGroupArray[fgIndex].isImported == TRUE){
					if(FunctGroupArray[fgIndex].groupType == BIOMASS){
						switch(ImportArray[layer][type_id][0][0]){ // Doesn't matter which row,col set called as should have identical type_id
							case TYPE_BIOMASS:  /* Create biomass array */
								for(cohort=0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
									bid = FunctGroupArray[fgIndex].totNTracers[cohort];
									for(b=0; b<bm->nbox; b++){ 
										for(nr=0; nr<bm->boxes[b].export->numrows; nr++){
											for(nc=0; nc<bm->boxes[b].export->numcols; nc++){
												row = bm->boxes[b].export->rows[nr];
												col	= bm->boxes[b].export->cols[nc];
												area = bm->boxes[b].export->bcellarea[nr][nc];  // area of box that contributes to cell [nr][nc] - calculated on startup
												if(FunctGroupArray[fgIndex].habitat_type == EPIFAUNA){
													bm->boxes[b].epi[bid] = ImportArray[layer][value_id][row][col] * tonnes_2_mg * (area / ExportArray[l][area_id][nr][nc]) * per_m2_from_per_km2;
												} else {
													if(FunctGroupArray[fgIndex].habitat_type == WC){	
														totval = 0;
														for(k=0; k<bm->boxes[b].nz; k++){
															totval += bm->boxes[b].tr[k][bid] * bm->boxes[b].dz[k];
														}
														for(k=0; k<bm->boxes[b].nz; k++){
															origval = bm->boxes[b].tr[k][bid] * bm->boxes[b].dz[k];
															bm->boxes[b].tr[k][bid] = ImportArray[layer][value_id][row][col] * tonnes_2_mg * (area / ExportArray[l][area_id][nr][nc]) * per_m2_from_per_km2 * (origval / totval) / bm->boxes[b].dz[k];
														}
													}
													if(FunctGroupArray[fgIndex].habitat_type == SED){	
														totval = 0;
														for(k=0; k<bm->boxes[b].sm.nz; k++){
															totval += bm->boxes[b].sm.tr[k][bid] * bm->boxes[b].sm.dz[k];
														}
														for(k=0; k<bm->boxes[b].sm.nz; k++){
															origval = bm->boxes[b].sm.tr[k][bid] * bm->boxes[b].sm.dz[k];
															bm->boxes[b].sm.tr[k][bid] = ImportArray[layer][value_id][row][col] * tonnes_2_mg * (area / ExportArray[l][area_id][nr][nc]) * per_m2_from_per_km2 * (origval / totval) / bm->boxes[b].sm.dz[k];
														}
													}
												}
											}
										}
									}
								}
								layer++;
								break;
							case TYPE_PRODUCTION:  /* Create production array - actually P/B */
								quit("UnpackArrays: This kind of data unpacking is not defined yet\n");
								break;
							case TYPE_MORTALITY:  /* Create mortality array */
								quit("UnpackArrays: This kind of data unpacking is not defined yet\n");
								break;
							default:
								quit("UnpackArrays: This kind of data unpacking is not defined yet\n");
								break;
						}
					} else {
						quit("UnpackArrays: This code doesn't exist yet\n");
					}
				}
			}
			
			/* Assuming not importing nutrient or physical properties from EwE as yet - may need to rethink later on */

			break;
		case FIXED_POINT:
			quit("UnpackArrays: No code for centre_point unpack as yet\n");
			break;
		default
			quit("UnpackArrays: No code for this form of unpack as yet\n");

	}

	return;
}
