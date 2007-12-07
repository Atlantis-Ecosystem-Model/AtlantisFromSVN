/************************************************************************************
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
#include "atmpasetup.h"
  
/* Basic MPA list setup *************************************************************/
void Setup_MPA_Lists(MSEBoxModel *bm, FILE *infile, FILE *llogfp)  
{
	int nfleets = bm->K_num_fisheries;
	int ncells = bm->nbox;
	int fishery_id, flagfcmpa, thisday, b, ij, nyr, nyears, loading_done;

	nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));

	/* Allocate memory for default MPAs and read-in MPA arrays */
	bm->MPA = (double **)d_alloc2d(nfleets, ncells);
	MPAendangered = (double **)d_alloc2d(nfleets, ncells);
	bm->MPAlist = (double ****)d_alloc4d(nfleets, ncells, 365, nyears); 
	bm->MPAendangeredlist = (double ***)d_alloc3d(nfleets, ncells, 365);
	MPAKeyMap = (int *)i_alloc1d(ncells);

	/* Initialise arrays */
	for(b=0; b<ncells; b++){
		MPAKeyMap[b] = -1;
		for(fishery_id=0; fishery_id<nfleets; fishery_id++){
			bm->MPA[b][fishery_id] = 1.0;
			MPAendangered[b][fishery_id] = 1.0;
			for(ij=0; ij<365; ij++){
				bm->MPAendangeredlist[ij][b][fishery_id] = 1.0;
				for(nyr=0; nyr<nyears; nyr++){
					bm->MPAlist[nyr][ij][b][fishery_id] = 1.0;
				}
			}
		}
	}

	/* Load simple species specific MPA info */
	readkeyprm_darray_checked(infile, proportion_check, MPAmidwcCEP, &MPAmidwcCEPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAmidwcFP, &MPAmidwcFPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAjigCEP, &MPAjigCEPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdredgeBFS, &MPAdredgeBFSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAnetFD, &MPAnetFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAnetSH, &MPAnetSHi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAplineFVO, &MPAplineFVOi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPApseineFVO, &MPApseineFVOi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPApseineFP, &MPApseineFPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAtrapBMS, &MPAtrapBMSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAtrapFD, &MPAtrapFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdtrawlBMS, &MPAdtrawlBMSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdtrawlCEP, &MPAdtrawlCEPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdtrawlFD, &MPAdtrawlFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdtrawlFDB, &MPAdtrawlFDBi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAmidwcFD, &MPAmidwcFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdseineFDB, &MPAdseineFDBi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdlineFD, &MPAdlineFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdtrawlFDO, &MPAdtrawlFDOi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdlineFVS, &MPAdlineFVSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdlineSH, &MPAdlineSHi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdiveBG, &MPAdiveBGi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPApseineFVS, &MPApseineFVSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAcullPIN, &MPAcullPINi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAREC, &MPARECi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAptrawlPWN, &MPAptrawlPWNi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdtrawlFBP, &MPAdtrawlFBPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAmidwcZL, &MPAmidwcZLi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAtrapFDE, &MPAtrapFDEi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAdlineFDE, &MPAdlineFDEi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAnetFDE, &MPAnetFDEi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAmidwcPWN, &MPAmidwcPWNi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAmowMA, &MPAmowMAi, &ncells, bm->nbox);
	
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredmidwcCEP, &MPAendangeredmidwcCEPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredmidwcFP, &MPAendangeredmidwcFPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredjigCEP, &MPAendangeredjigCEPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddredgeBFS, &MPAendangereddredgeBFSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangerednetFD, &MPAendangerednetFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangerednetSH, &MPAendangerednetSHi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredplineFVO, &MPAendangeredplineFVOi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredpseineFVO, &MPAendangeredpseineFVOi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredpseineFP, &MPAendangeredpseineFPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredtrapBMS, &MPAendangeredtrapBMSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredtrapFD, &MPAendangeredtrapFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddtrawlBMS, &MPAendangereddtrawlBMSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddtrawlCEP, &MPAendangereddtrawlCEPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddtrawlFD, &MPAendangereddtrawlFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddtrawlFDB, &MPAendangereddtrawlFDBi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredmidwcFD, &MPAendangeredmidwcFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddseineFDB, &MPAendangereddseineFDBi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddlineFD, &MPAendangereddlineFDi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddtrawlFDO, &MPAendangereddtrawlFDOi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddlineFVS, &MPAendangereddlineFVSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddlineSH, &MPAendangereddlineSHi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddiveBG, &MPAendangereddiveBGi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredpseineFVS, &MPAendangeredpseineFVSi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredcullPIN, &MPAendangeredcullPINi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredREC, &MPAendangeredRECi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredptrawlPWN, &MPAendangeredptrawlPWNi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddtrawlFBP, &MPAendangereddtrawlFBPi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredmidwcZL, &MPAendangeredmidwcZLi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredtrapFDE, &MPAendangeredtrapFDEi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangereddlineFDE, &MPAendangereddlineFDEi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangerednetFDE, &MPAendangerednetFDEi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredmidwcPWN, &MPAendangeredmidwcPWNi, &ncells, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MPAendangeredmowMA, &MPAendangeredmowMAi, &ncells, bm->nbox);

	/* Populate default MPA matrices */
	for(b=0; b<bm->nbox; b++){
		/* Zoning for each box per fishery */
		bm->MPA[b][midwcCEP_id] = MPAmidwcCEPi[b];
		bm->MPA[b][jigCEP_id] = MPAjigCEPi[b];
		bm->MPA[b][midwcFP_id] = MPAmidwcFPi[b];
		bm->MPA[b][dredgeBFS_id] = MPAdredgeBFSi[b];
		bm->MPA[b][netFD_id] = MPAnetFDi[b];
		bm->MPA[b][netSH_id] = MPAnetSHi[b];
		bm->MPA[b][plineFVO_id] = MPAplineFVOi[b];
		bm->MPA[b][pseineFVO_id] = MPApseineFVOi[b];
		bm->MPA[b][pseineFP_id] = MPApseineFPi[b];
		bm->MPA[b][trapBMS_id] = MPAtrapBMSi[b];
		bm->MPA[b][trapFD_id] = MPAtrapFDi[b];
		bm->MPA[b][dtrawlBMS_id] = MPAdtrawlBMSi[b];
		bm->MPA[b][dtrawlCEP_id] = MPAdtrawlCEPi[b];
		bm->MPA[b][dtrawlFD_id] = MPAdtrawlFDi[b];
		bm->MPA[b][dtrawlFDB_id] = MPAdtrawlFDBi[b];
		bm->MPA[b][dtrawlFDO_id] = MPAdtrawlFDOi[b];
		bm->MPA[b][midwcFD_id] = MPAmidwcFDi[b];
		bm->MPA[b][dseineFDB_id] = MPAdseineFDBi[b];
		bm->MPA[b][dlineFD_id] = MPAdlineFDi[b];
		bm->MPA[b][dlineFVS_id] = MPAdlineFVSi[b];
		bm->MPA[b][dlineSH_id] = MPAdlineSHi[b];
		bm->MPA[b][diveBG_id] = MPAdiveBGi[b];
		bm->MPA[b][pseineFVS_id] = MPApseineFVSi[b];
		bm->MPA[b][cullPIN_id] = MPAcullPINi[b];
		bm->MPA[b][recfish_id] = MPARECi[b];
		bm->MPA[b][ptrawlPWN_id] = MPAptrawlPWNi[b];
		bm->MPA[b][dtrawlFBP_id] = MPAdtrawlFBPi[b];
		bm->MPA[b][midwcZL_id] = MPAmidwcZLi[b];
		bm->MPA[b][trapFDE_id] = MPAtrapFDEi[b];
		bm->MPA[b][dlineFDE_id] = MPAdlineFDEi[b];
		bm->MPA[b][netFDE_id] = MPAnetFDEi[b];
		bm->MPA[b][midwcPWN_id] = MPAmidwcPWNi[b];
		bm->MPA[b][mowMA_id] = MPAmowMAi[b];
			
		/* Zoning for each box per fishery when	trigger to protect
		   endangered groups is set off */
		MPAendangered[b][midwcCEP_id] = MPAendangeredmidwcCEPi[b];
		MPAendangered[b][jigCEP_id] = MPAendangeredjigCEPi[b];
		MPAendangered[b][midwcFP_id] = MPAendangeredmidwcFPi[b];
		MPAendangered[b][dredgeBFS_id] = MPAendangereddredgeBFSi[b];
		MPAendangered[b][netFD_id] = MPAendangerednetFDi[b];
		MPAendangered[b][netSH_id] = MPAendangerednetSHi[b];
		MPAendangered[b][plineFVO_id] = MPAendangeredplineFVOi[b];
		MPAendangered[b][pseineFVO_id] = MPAendangeredpseineFVOi[b];
		MPAendangered[b][pseineFP_id] = MPAendangeredpseineFPi[b];
		MPAendangered[b][trapBMS_id] = MPAendangeredtrapBMSi[b];
		MPAendangered[b][trapFD_id] = MPAendangeredtrapFDi[b];
		MPAendangered[b][dtrawlBMS_id] = MPAendangereddtrawlBMSi[b];
		MPAendangered[b][dtrawlCEP_id] = MPAendangereddtrawlCEPi[b];
		MPAendangered[b][dtrawlFD_id] = MPAendangereddtrawlFDi[b];
		MPAendangered[b][dtrawlFDB_id] = MPAendangereddtrawlFDBi[b];
		MPAendangered[b][dtrawlFDO_id] = MPAendangereddtrawlFDOi[b];
		MPAendangered[b][midwcFD_id] = MPAendangeredmidwcFDi[b];
		MPAendangered[b][dseineFDB_id] = MPAendangereddseineFDBi[b];
		MPAendangered[b][dlineFD_id] = MPAendangereddlineFDi[b];
		MPAendangered[b][dlineFVS_id] = MPAendangereddlineFVSi[b];
		MPAendangered[b][dlineSH_id] = MPAendangereddlineSHi[b];
		MPAendangered[b][diveBG_id] = MPAendangereddiveBGi[b];
		MPAendangered[b][pseineFVS_id] = MPAendangeredpseineFVSi[b];
		MPAendangered[b][cullPIN_id] = MPAendangeredcullPINi[b];
		MPAendangered[b][recfish_id] = MPAendangeredRECi[b];
		MPAendangered[b][ptrawlPWN_id] = MPAendangeredptrawlPWNi[b];
		MPAendangered[b][dtrawlFBP_id] = MPAendangereddtrawlFBPi[b];
		MPAendangered[b][midwcZL_id] = MPAendangeredmidwcZLi[b];
		MPAendangered[b][trapFDE_id] = MPAendangeredtrapFDEi[b];
		MPAendangered[b][dlineFDE_id] = MPAendangereddlineFDEi[b];
		MPAendangered[b][netFDE_id] = MPAendangerednetFDEi[b];
		MPAendangered[b][midwcPWN_id] = MPAendangeredmidwcPWNi[b];
		MPAendangered[b][mowMA_id] = MPAendangeredmowMAi[b];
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
	d_free1d(MPAmidwcCEPi);
	d_free1d(MPAjigCEPi);
	d_free1d(MPAmidwcFPi);
	d_free1d(MPAdredgeBFSi);
	d_free1d(MPAnetFDi);
	d_free1d(MPAnetSHi);
	d_free1d(MPAplineFVOi);
	d_free1d(MPApseineFVOi);
	d_free1d(MPApseineFPi);
	d_free1d(MPAtrapBMSi);
	d_free1d(MPAtrapFDi);
	d_free1d(MPAdtrawlBMSi);
	d_free1d(MPAdtrawlCEPi);
	d_free1d(MPAdtrawlFDi);
	d_free1d(MPAdtrawlFDBi);
	d_free1d(MPAdtrawlFDOi);
	d_free1d(MPAmidwcFDi);
	d_free1d(MPAdseineFDBi);
	d_free1d(MPAdlineFDi);
	d_free1d(MPAdlineFVSi);
	d_free1d(MPAdlineSHi);
	d_free1d(MPAdiveBGi);
	d_free1d(MPApseineFVSi);
	d_free1d(MPAcullPINi);
	d_free1d(MPARECi);
	d_free1d(MPAptrawlPWNi);
	d_free1d(MPAdtrawlFBPi);
	d_free1d(MPAmidwcZLi);
	d_free1d(MPAtrapFDEi);
	d_free1d(MPAdlineFDEi);
	d_free1d(MPAnetFDEi);
	d_free1d(MPAmidwcPWNi);
	d_free1d(MPAmowMAi);
		
	d_free1d(MPAendangeredmidwcCEPi);
	d_free1d(MPAendangeredjigCEPi);
	d_free1d(MPAendangeredmidwcFPi);
	d_free1d(MPAendangereddredgeBFSi);
	d_free1d(MPAendangerednetFDi);
	d_free1d(MPAendangerednetSHi);
	d_free1d(MPAendangeredplineFVOi);
	d_free1d(MPAendangeredpseineFVOi);
	d_free1d(MPAendangeredpseineFPi);
	d_free1d(MPAendangeredtrapBMSi);
	d_free1d(MPAendangeredtrapFDi);
	d_free1d(MPAendangereddtrawlBMSi);
	d_free1d(MPAendangereddtrawlCEPi);
	d_free1d(MPAendangereddtrawlFDi);
	d_free1d(MPAendangereddtrawlFDBi);
	d_free1d(MPAendangereddtrawlFDOi);
	d_free1d(MPAendangeredmidwcFDi);
	d_free1d(MPAendangereddseineFDBi);
	d_free1d(MPAendangereddlineFDi);
	d_free1d(MPAendangereddlineFVSi);
	d_free1d(MPAendangereddlineSHi);
	d_free1d(MPAendangereddiveBGi);
	d_free1d(MPAendangeredpseineFVSi);
	d_free1d(MPAendangeredcullPINi);
	d_free1d(MPAendangeredRECi);
	d_free1d(MPAendangeredptrawlPWNi);
	d_free1d(MPAendangereddtrawlFBPi);
	d_free1d(MPAendangeredmidwcZLi);
	d_free1d(MPAendangeredtrapFDEi);
	d_free1d(MPAendangereddlineFDEi);
	d_free1d(MPAendangerednetFDEi);
	d_free1d(MPAendangeredmidwcPWNi);
	d_free1d(MPAendangeredmowMAi);

	d_free2d(MPAendangered);
	
	return;
}

/* Set up explicit MPA lists for rolling MPAs *******************************************/
void Load_MPAlist_From_File(MSEBoxModel *bm, FILE *llogfp)
{
	int nfleets = bm->K_num_fisheries;
	int ncells = bm->nbox;
	int nyr, ij, b, fishery_id, list_needed, nyears, boxkey_id, ts_id;
	double this_t, tsEvaled;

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
		} else
			quit("Expecting MPA time series but didn't find any\n");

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

