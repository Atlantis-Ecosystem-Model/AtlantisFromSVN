/**************************************************************************//**
\file
\brief The code for Atlantis to call to EwE - and do iniitalisation of params for that

    File:		atlinkexport.c
	Created:	4/9/2008
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2008
	Purpose:	C file for sending atlantis variables to EwE
				model via link server message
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

void LoadCoversionParameters(MSEBoxModel *bm)
{
	int b=0, r=0, c=0, nr=0, nc=0;

	/* Do loady stuff here */
	bm->ConvertPRM = AllocInit1DArrayDouble(k_num_linkparams, 0.0);

	/* Hard wired code here */
	bm->ConvertPRM[refresh_id] = TRUE;
	bm->ConvertPRM[numdt_id] = 0.0;
	bm->ConvertPRM[ingroup_id] = 1.0;
	bm->ConvertPRM[outgroup_id] = 1.0;
	bm->ConvertPRM[io_nrow_id] = 72;	// Get rid of this hardwiring for Cathy's ASAP
	bm->ConvertPRM[io_ncol_id] = 60;    // Get rid of this hardwiring for Cathy's ASAP
	bm->ConvertPRM[cumday_id] = 0.0;
	bm->ConvertPRM[EwEdt_id] = 30.0;    // How deal with fact not always 30 days a month??????
	bm->ConvertPRM[timehandling_id] = 0;
	bm->ConvertPRM[spacehandling_id] = 0;
	bm->ConvertPRM[ulx_id] = 1.0;
	bm->ConvertPRM[uly_id] = 1.0;
	bm->ConvertPRM[ullat_id] = 1.0;
	bm->ConvertPRM[ullong_id] = 1.0;
	bm->ConvertPRM[ulref_id] = 0.0;		// Spatial referencing method (0=(x,y) or 1=(lat,long))
	bm->ConvertPRM[io_area_id] = 5000;
	
	/* Get number of cells per box being overlapped */
	for(b=0; b<bm->nbox; b++){
		/* Get polygon minx, maxx, miny, maxy */
		
		
		/* Get number of rows overlapped - TO DO */
		nr = 4;
		
		/* Get number of cols overlapped - TO DO */
        nc = 4;

		/* Create memory for the export structure */
		bm->boxes[b].export = (ExportInfo *)malloc(sizeof(ExportInfo));

		/* Create memory allocation for cell ids */
		bm->boxes[b].export->rows = (int *)i_alloc1d(nr);
		bm->boxes[b].export->cols = (int *)i_alloc1d(nc);

		/* Create memory allocation for areas */
	    switch( sizeof(FPTYPE) ) {
			case sizeof(float):
				bm->boxes[b].export->bcellarea = (FPTYPE **)f_alloc2d(nc,nr);
				break;
			case sizeof(double):
				bm->boxes[b].export->bcellarea = (FPTYPE **)d_alloc2d(nc,nr);
			    break;
			default:
				quit("LoadCoversionParameters: Unknown size for FPTYPE\n");
				break;
		}

		/** Now load in data **/
		
		/* Readin numrows and numcols */
		bm->boxes[b].export->numrows = nr;
		bm->boxes[b].export->numrows = nc;

		/* Readin in cell ids */
		for(r=0; r<nr; r++){
			bm->boxes[b].export->rows[r] = xxx;
		}
		for(c=0; c<nc; c++){
			bm->boxes[b].export->cols[c] = yyy;
		}
		
		/* Readin cell areas */
		area = bm->ConvertPRM[io_area_id];  // For now just assume 100% overlap of cells - TODO NEEDS TO BE FIXED
		for(r=0; r<nr; r++){
			for(c=0; c<nc; c++){
				bm->boxes[b].export->bcellarea[nr][nc] = area;
			}
		}
	}

	/* Set up Export and Import arrays */
	ExportArray = AllocInit4DArrayDouble(bm->ConvertPRM[io_ncol_id],bm->ConvertPRM[io_nrow_id],2,bm->ConvertPRM[ingroup_id], 0.0);
	ImportArray = AllocInit4DArrayDouble(bm->ConvertPRM[io_ncol_id],bm->ConvertPRM[io_nrow_id],2,bm->ConvertPRM[outgroup_id], 0.0);
	//ExportName = define array here and then load in the names


	for(l=0; l<bm->ConvertPRM[ingroup_id]; l++){ 
		for(r=0; r<bm->ConvertPRM[io_nrow_id]; r++){
			for(c=0; c<bm->ConvertPRM[io_ncol_id]; c++){
				ExportArray[l][value_id][r][c] = 0.0;
				ExportArray[l][type_id][r][c] = -1;
				ImportArray[l][value_id][r][c] = 0.0;

				// For now all import array types are biomass, but that needs to be generalised
				ImportArray[layer][type_id][0][0] = TYPE_BIOMASS;
			}
		}

	return;
}

/************************************************************************************
Routine where Atlantis calls EwE and sends state variables to EwE
*/

int SendArrays(MSEBoxModel *bm)
{
	int ans = 0, l=0, r=0, c=0;

	/* Intialise the array - if need be */
	for(l=0; l<bm->ConvertPRM[ingroup_id]; l++){ 
		for(r=0; r<bm->ConvertPRM[io_nrow_id]; r++){
			for(c=0; c<bm->ConvertPRM[io_ncol_id]; c++){
				ExportArray[l][value_id][r][c] = 0.0;
				ExportArray[l][type_id][r][c] = -1;
			}
		}

		/* Call to EwE */
		switch(ExportArray[l][type_id][0][0]){ // Doesn't matter which row,col set called as should have identical type_id
			case TYPE_BIOMASS:
				setBiomass(ExportName[l], ExportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                ans++;
                break;
			case TYPE_PRODUCTION:
				setProduction(ExportName[l], ExportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                ans++;
                break;
			case TYPE_MORTALITY:
				setMortality(ExportName[l], ExportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                ans++;
                break;
			case TYPE_NUTRIENTS:
				setNutrients(ExportName[l], ExportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                ans++;
                break;
			case TYPE_PHYSCHEM:
				setProperties(ExportName[l], ExportArray[l][value_id], bm->ConvertPRM[io_ncol_id], bm->ConvertPRM[io_nrow_id]);
                ans++;
                break;
			case default:
				quit("WeightedAvg: This data type does not exist\n");
				break;
		}
	}

	/* Identify that array reinitialisation is needed */
	if(ans < bm->ConvertPRM[ingroup_id]){
		return 0;
	} else {
		bm->ConvertPRM[refresh_id] = TRUE;
		return 1;
	}
}

