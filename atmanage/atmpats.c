/**********************************************************************************//**
 * \ingroup atmanage
    File:		atmanagesetup.c
	Created:	8/8/2004
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
				Based on work by Ouyang and Fulton for Port Phillip Bay
	Purpose:	C file for running the setup of ecological models
				in south east.

    Note:
 	1. Some names of variables or subroutines are self-explaining.
 	2. In the names or comments, WC means Water Column, Sm Sediment.

    Revisions: 10/8/2004 Created from the msebiolsetup.c file

	19/03/2008 Bec Gorton

		Changed the atmpats code to use the standard allocInit functions.
		Moved the data read code into loops.


************************************************************************************/


/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atmanageParamIO.h"

/* Basic MPA list setup *************************************************************/
void Setup_MPA_Lists(MSEBoxModel *bm, FILE *infile, FILE *llogfp)
{
	int fisheryIndex;
	char str[50];

	int index, speciesIndex, flagF;
	int nfleets = bm->K_num_fisheries;
	int ncells = bm->nbox;
	int nfished = bm->K_num_fished_sp;
	int fishery_id = 0, flagfcmpa = 0, thisday = 0, b = 0, ij = 0, nyr = 0, nyears = 0, loading_done = 0,
		flagmanage = 0, flagtriptrigger = 0;


	int speciesList[] = {FPScat_id, FPLcat_id,FPOcat_id,FVDcat_id,FVVcat_id,FVScat_id,FVBcat_id,
		FVTcat_id, FVOcat_id, FMMcat_id, FMNcat_id, FBPcat_id, FDDcat_id, FDScat_id, FDBcat_id,
	FDCcat_id, FDOcat_id, FDEcat_id, FDFcat_id, FDMcat_id, FDPcat_id, SHBcat_id, SHDcat_id,
	SHCcat_id, SHPcat_id,SHRcat_id, SSKcat_id, SBcat_id, SPcat_id, REPcat_id, WDGcat_id, PINcat_id,
	WHBcat_id, WHTcat_id, WHScat_id, CEPcat_id, BFScat_id, BFDcat_id, BGcat_id, BMScat_id, BMDcat_id,
	BDcat_id, MAcat_id, BFFcat_id, PWNcat_id, BMLcat_id, ZLcat_id};

	nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));

	/* Allocate and init memory for default MPAs and read-in MPA arrays */
	bm->MPA = AllocInit2DArrayDouble(nfleets, ncells, 1.0);
	MPAendangered = AllocInit2DArrayDouble(nfleets, ncells, 1.0);
	bm->MPAlist = AllocInit4DArrayDouble(nfleets, ncells, 365, nyears, 1.0);
	bm->MPAendangeredlist = AllocInit3DArrayDouble(nfleets, ncells, 365, 1.0);
	bm->MPAoverfishedlist = AllocInit2DArrayDouble(nfished, ncells, 1.0);
	MPAKeyMap = AllocInit1DArrayInt(ncells, -1);

	/* Load simple fisheries specific MPA info */
	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++)
	{
		double *values = 0;
		sprintf(str, "MPA%s", getFisheryName(bm, fisheryIndex));
		flagF = 0;

		printf("Doing %s read-in base MPA ", str);
		for(index=0; index<bm->K_num_impacted_sp; index++){
			flagF += (int)(bm->SP_FISHERYprms[index][fisheryIndex][flagF_id]);
		}
		if(flagF > 0)
			readkeyprm_darray_checked(infile, no_checking, str, &values, &ncells, bm->nbox);
		else
			readkeyprm_darray_checked(infile, proportion_check, str, &values, &ncells, bm->nbox);

		printf("str = %s\n", str);
		for(b=0; b<bm->nbox; b++){
			/* Zoning for each box per fishery */
			bm->MPA[b][fisheryIndex] = values[b];
			if(values[b] > 1.0)
				warn("MPA value for %s in box %d > 1.0 (this is ok if *fishing the line*, but otherwise may want to reset <= 1.0)\n", getFisheryName(bm, fisheryIndex), b);
		}
		free(values);
	}

	/* Zoning for each box per fishery when	trigger to protect
		   endangered groups is set off */
	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++)
	{
		double *values =0;
		sprintf(str, "MPAendangered%s", getFisheryName(bm, fisheryIndex));
		readkeyprm_darray_checked(infile, proportion_check, str, &values, &ncells, bm->nbox);
		for(b=0; b<bm->nbox; b++){
			MPAendangered[b][fisheryIndex] = values[b];
		}
		free(values);
	}
	/* Zoning for each box per fishery when	trip limit trigger to protect
		qoverfished groups is set off */
	for(index = 0; index < 47; index++)
	{
		double *values =0;
		speciesIndex = speciesList[index];
		sprintf(str, "MPAoverfished%s", bm->spNAME[speciesIndex]);
		readkeyprm_darray_checked(infile, proportion_check, str, &values, &ncells, bm->nbox);
		for(b=0; b<bm->nbox; b++){
			bm->MPAoverfishedlist[b][speciesIndex] = values[b];
		}
		free(values);

	}

	/* Find out if there are rolling MPAs */
	bm->flagrollingmpa = 0;
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		flagfcmpa = (int)(bm->FISHERYprms[fishery_id][flagmpa_id]);
		switch(flagfcmpa)
		{
		case no_mpa:	/* No spatial management - do nothing as set = 1.0 daily */
		case fix_mpa:	/* Spatial management fixed at initial distribution - use default MPA setup */
		case stock_mpa:	/* Spatial management responds to the size of the target species for this fishery
				   (using fixed MPA locations set at default set of MPAs) */
		case pet_mpa:	/* Spatial management responds to the size of charismatic species population
				   (using fixed MPA locations set at default set of MPAs) */
		case stock_pet_mpa: /* Spatial management responds to the size of the target species for this
	 			   fishery and the charismatic species populations (using default MPA locations) */
		case depth_stock_mpa: /* US-like depth closures triggered when TAC exceeded */
		case council_stock_mpa: /* US-like closures (but based on biom distrib of groups) triggered when TAC exceeded */
			/* Nothing to do so go on */
			break;
		case cycle_mpa:	/* Rotational or rolling spatial management - read in from MPAts file */
		case cycle_stock_mpa: /* Spatial management responds to the size of the target species for this fishery
				   (using changing MPA locations) */
		case cycle_pet_mpa: /* Spatial management responds to the size of charismatic species population
				   (using changing MPA locations) */
		case cycle_stock_pet_mpa: /* Spatial management responds to the size of the target species for this
	 			   fishery and the charismatic species populations (using changing MPA locations) */
		case mix_fix_rolling_mpa: /* Mix of fixed and rolling spatial management */
		case mix_f_r_spawn_mpa: /* Mix of fixed, rolling and seasonal spawning closures used in management */
			/* Load data from timeseries files */
			bm->flagrollingmpa = 1;
			break;
		default:
			quit("No such mpa case defined (%d) - value must be between %d and %d currently\n",
				flagfcmpa, no_mpa, cycle_stock_pet_mpa);
			break;
		}
	}

	/* Populate full lists of MPAs */
	loading_done = 0;
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		flagfcmpa = (int)(bm->FISHERYprms[fishery_id][flagmpa_id]);
		
		/* Old code - now done explicitly in Visit_Council() 
		flagmanage = (int)(bm->FISHERYprms[fishery_id][flagmanage_id]);
		if(flagmanage == cumTACclosure_mgmt)
			flagtriptrigger = 1;

		if(flagtriptrigger)
			flagfcmpa = stock_mpa;
		*/

		/* Set up MPA list */
		switch(flagfcmpa)
		{
		case no_mpa:	/* No spatial management - do nothing as set = 1.0 daily */
		case fix_mpa:	/* Spatial management fixed at initial distribution - use default MPA setup */
		case stock_mpa:	/* Spatial management responds to the size of the target species for this fishery
				   (using fixed MPA locations set at default set of MPAs) */
		case pet_mpa:	/* Spatial management responds to the size of charismatic species population
				   (using fixed MPA locations set at default set of MPAs) */
		case stock_pet_mpa: /* Spatial management responds to the size of the target species for this
	 			   fishery and the charismatic species populations (using default MPA locations) */
		case depth_stock_mpa: /* US-like depth closures triggered when TAC exceeded (so use general MPAs
			       through bulk of year until management action tripped and use another list) */
		case council_stock_mpa: /* US-like closures (but based on biom distrib of groups) triggered when TAC exceeded
			(so use general MPAs through bulk of year until management action tripped and use another list) */
			for(nyr=0; nyr<nyears; nyr++){
				for(thisday=0; thisday<365; thisday++){
					for(ij=0; ij<bm->nbox; ij++){
						bm->MPAlist[nyr][thisday][ij][fishery_id] = bm->MPA[ij][fishery_id];
					}
				}
			}
			break;
		case cycle_mpa:	/* Rotational or rolling spatial management - read in from MPAts file */
		case cycle_stock_mpa: /* Spatial management responds to the size of the target species for this fishery
				   (using changing MPA locations) */
		case cycle_pet_mpa: /* Spatial management responds to the size of charismatic species population
				   (using changing MPA locations) */
		case cycle_stock_pet_mpa: /* Spatial management responds to the size of the target species for this
	 			   fishery and the charismatic species populations (using changing MPA locations) */
			/* Load data from timeseries files */
			if(!loading_done){
				Load_MPAlist_From_File(bm,llogfp);
				loading_done = 1;
			}
			break;
		case mix_fix_rolling_mpa: /* Rolling and fixed closure mix */
		case mix_f_r_spawn_mpa: /* Mix of fixed, rolling and seasonal spawning closures used in management */
			for(nyr=0; nyr<nyears; nyr++){
				for(thisday=0; thisday<365; thisday++){
					for(ij=0; ij<bm->nbox; ij++){
						bm->MPAlist[nyr][thisday][ij][fishery_id] = bm->MPA[ij][fishery_id];
					}
				}
			}
			/* Load data from timeseries files */
			if(!loading_done){
				Load_MPAlist_From_File(bm,llogfp);
				loading_done = 1;
			}
			break;
		default:
			quit("No such mpa case defined (%d) - value must be between %d and %d currently\n",
				flagfcmpa, no_mpa, cycle_stock_pet_mpa);
			break;
		}

		/* Set up MPAendangered list - one set only assumed regardless of flagmpa option */
		for(thisday = 0; thisday<365; thisday++){
			for(ij=0; ij<bm->nbox; ij++){
				bm->MPAendangeredlist[thisday][ij][fishery_id] = MPAendangered[ij][fishery_id];
			}
		}

	}

	/* Free read-in MPA arrays that are no longer needed */
	d_free2d(MPAendangered);

	return;
}

/* Set up explicit MPA lists for rolling MPAs *******************************************/
void Load_MPAlist_From_File(MSEBoxModel *bm, FILE *llogfp)
{
	int nfleets = bm->K_num_fisheries;
	int ncells = bm->nbox;
	int nyr = 0, ij = 0, b = 0, fishery_id = 0, list_needed = 0, nyears = 0, boxkey_id = 0, ts_id = 0;
	double this_t = 0, tsEvaled = 0;

	nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));

	/* Read the MPA time series */
	list_needed = 0;
	if(bm->flagrollingmpa){
		readFisheriesTimeSeries(bm->forceIfname, "MPA", bm->t_units, &bm->tsMPA, &bm->ntsMPA, &bm->tsMPAtype);

		if(bm->ntsMPA){
			FisheryTimeSeries *this_ts = &bm->tsMPA[0];

			/* Assign species ids */
			for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++) {
				bm->tsMPAid[fishery_id] = -1;
				for(b=0; b<this_ts->ts.nv; b++){
					if(bm->debug == debug_mpa){
						fprintf(llogfp,"mpa_loading checking %s vs %s (fishery_id = %d b = %d)\n",
							bm->fisheryNAME[fishery_id], this_ts->ts.varname[b], fishery_id, b);
					}

					if(strcmp(bm->fisheryNAME[fishery_id],this_ts->ts.varname[b]) == 0){
						bm->tsMPAid[fishery_id] = b;
						if(bm->debug == debug_mpa){
							fprintf(llogfp,"tsMPA for %s is %d\n",
								bm->fisheryNAME[fishery_id], bm->tsMPAid[fishery_id]);
						}
						break;
					}
				}
				if(bm->tsMPAid[fishery_id] < 0)
					quit("Did not find time series of MPAs for %s - check catch ts files contain it\n", bm->fisheryNAME[fishery_id]);
			}

			/* Assign box map ids */
			for(b=0; b<bm->nbox; b++){
				for(ij=0; ij<bm->ntsMPA; ij++){
					if(b == bm->tsMPA[ij].b){
						MPAKeyMap[b] = ij;
					}
				}
			}
		} else {
			quit("Expecting MPA time series but didn't find any\n");
		}

		list_needed = 1;
	} else {
		bm->tsMPA = NULL;
		list_needed = 0;
	}

	/* Assign the value */
	if(list_needed){
		for(nyr=0; nyr<nyears; nyr++){
			for(ij=0; ij<365; ij++){
				for(b=0; b<ncells; b++){
					boxkey_id = MPAKeyMap[b];
					if(boxkey_id > -1){
						for(fishery_id=0; fishery_id<nfleets; fishery_id++){
							/* Determine time series */
							FisheryTimeSeries *this_tsMPA = &bm->tsMPA[boxkey_id];
							ts_id = bm->tsMPAid[fishery_id];

							/* Initialise the value */
							bm->MPAlist[nyr][ij][b][fishery_id] = 1.0;

							/* Get the time series value */
							this_t = (nyr * 365.0 + ij) * 86400.0;
							if(bm->tsMPAtype == interpolate_id)
								tsEvaled = tsEval(&this_tsMPA->ts, ts_id, this_t);
							else
								tsEvaled = tsEvalEx(&this_tsMPA->ts, ts_id, this_t);

							bm->MPAlist[nyr][ij][b][fishery_id] = tsEvaled;
						}
					}
				}
			}
		}

		/* Zero the tsMPA */
		tsFisheryTSFree(bm->tsMPA, bm->ntsMPA);
		bm->ntsMPA = 0;
	}

	return;
}

