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
#include <atlantisutil.h>
#include "atlantisboxmodel.h"

void LoadCoversionParameters(Boxmodel bm)
{
	/* Do loady stuff here */
	bm->ConvertPRM = AllocInit1DArrayDouble(k_num_linkparams, 0.0);

	/* Hard wired code here */
	bm->ConvertPRM[refresh_id] = TRUE;
	bm->ConvertPRM[numdt_id] = 0.0;
	bm->ConvertPRM[ingroup_id] = 1.0;
	bm->ConvertPRM[io_nrow_id] = 72;	// Get rid of this hardwiring for Cathy's ASAP
	bm->ConvertPRM[io_ncol_id] = 60;   // Get rid of this hardwiring for Cathy's ASAP
	bm->ConvertPRM[cumday_id] = 0.0;
	bm->ConvertPRM[EwEdt_id] = 30.0; // How deal with fact not always 30 days a month??????
	bm->ConvertPRM[timehandling_id] = 0;
	bm->ConvertPRM[spacehandling_id] = 0;

	return;
}

/************************************************************************************
Routine where Atlantis calls EwE and sends state variables to EwE
*/

int SendArrays(Boxmodel bm)
{
	int ans = 0;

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
	bm->ConvertPRM[refresh_id] = TRUE;

	return ans;
}

