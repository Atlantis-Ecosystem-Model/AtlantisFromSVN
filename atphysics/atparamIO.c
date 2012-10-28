/*******************************************************************//**
\file
\brief  Routine to read Box Model parameters
    File:           atparamIO.c

    Created:        Mon Nov 21 13:58:12 EST 1994

    Author:         Stephen Walker
                    CSIRO Division of Oceanography

    Purpose:        Routine to read Box Model parameters. These parameters
					may change from run to run, but are usually constant for any given
					run. The parameters are assumed to be in an ascii file,
					where blank lines and lines beginning with # (comment
					lines) are ignored, and each line containing
					parameter data starts with a key which is used to find
					the parameter. For example:

					# End time for model run
					tstop	86400

    Arguments:      name - Name of parameter file.
					bm    - Pointer to box model.

    Returns:        void

    Revisions:      8/8/2004 EA Fulton
						Ported across the code from the southeast (sephys) model

					21/8/2004 EA Fulton
						Added essential biological and fisheries parameters to
						end of read-in in readRunParams()

					17/11/2004 EA Fulton
					Converted original routine definitions from
					void
					routine_name(blah,blahblah)
					int blah;
					double blahblah;

					to

					void routine_name(int blah, double blahblah)


  					29/3/2004 Added bm->DIN_id so can track "stock size" of DIN,
						set this dynamically to K_num_tot_sp rather than defined
						constant as always want tit to be the highest/last entry
						in the totbiom, totfishpop, totinitpop arrays.

					23-07-2009 Bec Gorton
					Added the new flagIsEstuary flag to the run prm file. If this is true
					the initial conditions file must have the new SED tracer - this is then
					used in the light attenuation equation in biophysics to model light attenuation
					due to sediment in the water column.


*********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>


void readRunParams(char *name, MSEBoxModel *bm)
{
	int counter = 0, sp = 0, dt_scale = 0;
    FILE *fp;
	char *init_scalars = "init_scalar";
	double *init_scalari;

	printf("Opening run time parameters file %s\n", name);
	/* Open the file */
    if( (fp=fopen(name,"r")) == NULL )
		quit("readMSEBoxModelParams: Can't open %s\n",name);

    /* Read verbose flag */
    readkeyprm_i(fp,"verbose",&verbose);

	if( verbose )
		fprintf(stderr,"readMSEBoxModelParams: reading from %s\n",name);

    /* Print a heading on stdout if verbose enough */
    if( verbose > 1 ) {
		printf("# Run parameters\n");
		keyprm_verbose = max(0,verbose - 2);
    }

    /* Read whether expect fisheries and economics code to be on */
    readkeyprm_i(fp,"flagecon_on",&bm->flagecon_on);
	readkeyprm_i(fp,"flag_fisheries_on",&bm->flag_fisheries_on);
	readkeyprm_i(fp,"flag_skip_biol",&bm->flag_skip_biol);
	readkeyprm_i(fp,"flag_skip_phys",&bm->flag_skip_phys);

	readkeyprm_i(fp,"flagasta",&bm->flagasta);

	if(!bm->flagecon_on)
		warn("flagecon_on in %s set to zero - assume economics model disabled\n", name);

	if(!bm->flag_fisheries_on)
		warn("flag_fisheries_on in %s set to zero - assume fisheries and management models disabled\n", name);

	if(bm->flagecon_on && !bm->flag_fisheries_on)
		quit("Can't have economic model (flagecon_on) active without fisheries (flag_fisheries_on) active - reset one or the other in %s\n", name);

	if(bm->flag_skip_biol)
		warn("flag_skip_biol in %s set to one - biology is disabled\n", name);

	if(bm->flag_skip_phys)
		warn("flag_skip_phys in %s set to one - physics is disabled\n", name);

	/* Read diagnostic and debug flags */
	readkeyprm_i(fp,"checkbox",&bm->checkbox);
	time_sec_param(fp,"checkstart",&bm->checkstart);
	time_sec_param(fp,"checkstop",&bm->checkstop);

	/* Correct checkstart and checkstop from seconds to days */
	bm->checkstart /= 86400.0;
	bm->checkstop /= 86400.0;

    readkeyprm_i(fp,"fishtest",&fishtest);
	readkeyprm_i(fp,"flaggape",&bm->flaggape);
	readkeyprm_i(fp,"flagchecksize",&bm->flagchecksize);
	readkeyprm_i(fp,"flagagecheck",&bm->flagagecheck);
	readkeyprm_i(fp,"flagdietcheck",&bm->flagdietcheck);

	readkeyprm_i(fp,"checkNH",&bm->checkNH);
	readkeyprm_i(fp,"checkDL",&bm->checkDL);
	readkeyprm_i(fp,"checkDR",&bm->checkDR);
	readkeyprm_i(fp,"checkbiom",&bm->checkbiom);
	readkeyprm_i(fp,"which_fleet",&bm->which_fleet);
	readkeyprm_i(fp,"which_check",&bm->which_check);
	readkeyprm_i(fp,"move_check",&bm->move_check);
	readkeyprm_i(fp,"fishmove",&bm->fishmove);

	if(!bm->fishmove)
		warn("Vertebrate movement has been turned off (fishmove set to 0)\n");

	readkeyprm_i(fp,"debug",&bm->debug);

	if(bm->debug){
		warn("Debugging code - Activated\n");
		warn("Debugging code - Log file may grow VERY large if this is a long run\n");
		warn("Debugging code - Run times could be much slower than usual\n");
	}

	readkeyprm_i(fp,"debug_it",&bm->debug_it);

	/* This is where the parameters are read. */
    /* Model title */
    readkeyprm_s(fp,"title",bm->title);
    /* Time step */
	/*
		time_sec_param will read in a string such as 12 hour or 3 day and convert it to seconds.
	*/
    time_sec_param(fp,"dt",&bm->dt);
	/* Model stop time */
    time_sec_param(fp,"tstop",&bm->tstop);
    /* Output start time */
    time_sec_param(fp,"toutstart",&bm->toutstart);
    /* Output time increment */
    time_sec_param(fp,"toutinc",&bm->toutinc);
	/* Output of fisheries data time increment */
    time_sec_param(fp,"toutfinc",&bm->toutfinc);

	/* Output of stock state summary  increment */
    time_sec_param(fp,"tsumout",&bm->tsumout);

	/* Length of time to use as burn in period for initalising model behaviour */
    time_sec_param(fp,"tburnday",&bm->tburnday);
	//bm->tburnday /= 86400.0;

	/* Flag indicating whether mortality estimates are output annually or not */
	readkeyprm_i(fp,"flagannual_Mest",&bm->flagannual_Mest);
	if(!bm->flagannual_Mest)
		warn("flagannual_Mest set to %d, this means that estimates based on less than an annual cycle of the model will be included in the output file\n", bm->flagannual_Mest);

	bm->tsumoutnext = 0;
	/* Fisheries output switch, on = 1, off = 0*/
	readkeyprm_i(fp,"fishout",&bm->fishout);
	if(!bm->flag_fisheries_on && bm->fishout== TRUE )
		quit("\n\nYou have set the fishout flag to 1 but the fisheries model is not activated.\n");

	/* Flag indicating whether want age structured output or not */
	readkeyprm_i(fp,"flag_age_output",&bm->flag_age_output);

	/* Flag indicating whether want avg Tcorr output or not */
	readkeyprm_i(fp,"flag_avgTcorr_output",&bm->flag_avgTcorr_output);

	/* Check if tidal - if (dt < 43200) */
	bm->tidal = 0;
	if(bm->dt < 43200.0)
		bm->tidal = 1;

	/* Check to see if want to reuse output files, no = 0, yes = 1, replace = 2 */
	readkeyprm_i(fp,"flagreusefile",&bm->flagreusefile);

	/* Essential biological parameters */
	readkeyprm_i(fp,"K_num_tot_sp",&bm->K_num_tot_sp);
	readkeyprm_i(fp,"K_num_vert_sp",&bm->K_num_vert_sp);
	readkeyprm_i(fp,"K_num_stocks_per_sp",&bm->K_num_stocks_per_sp);
	readkeyprm_i(fp,"K_num_cohorts",&bm->K_num_cohorts);
	readkeyprm_i(fp,"K_num_invert",&bm->K_num_invert);
	readkeyprm_i(fp,"K_num_invcohorts",&bm->K_num_invcohorts);
	readkeyprm_i(fp,"K_num_invmig",&bm->K_num_invmig);
	readkeyprm_i(fp, "K_num_detritus", &bm->K_num_detritus);

	if(bm->K_num_invmig > K_num_inv_move)
		quit("Code currently assumes %d as maximum size of K_num_invmig. Reset or recode\n", K_num_inv_move);
	if(bm->K_num_invmig != K_num_inv_move)
		quit("Code optimised assuming %d as size of K_num_invmig. Be attentive for unanticipated consequences of your choice\n", K_num_inv_move);

	readkeyprm_i(fp,"K_num_bed_types",&bm->K_num_bed_types);
	readkeyprm_i(fp,"K_num_cover_types",&bm->K_num_cover_types);

	bm->K_num_macrofauna = bm->K_num_tot_sp - bm->K_num_detritus - bm->K_num_invcohorts; /* As one entry each for juvenile prawns and squid we need to ignore */
	bm->K_num_microfauna = BDinv_id;  /* As all microfauna listed before this group */
	bm->K_num_bacteria = BOinv_id - PBinv_id; /* As all bacteria fall between these groups */

	/* Check essential parameters of correct size, otherwise arrays not correct size */
	if(bm->K_num_tot_sp != jPWNguild_id+1)
		quit("Model code currently assumes %d types of total flora and fauna. Reset K_num_tot_sp.\n", jPWNguild_id+1);
	if(bm->K_num_vert_sp != WDG_id+1)
		quit("Model code currently assumes %d types of vertebrate. Reset K_num_vert_sp.\n", WDG_id+1);
	if(bm->K_num_invert != MBinv_id+1)
		quit("Model code currently assumes %d types of invertebrate. Reset K_num_invert.\n", MBinv_id+1);
	if(bm->K_num_bed_types != 3)
		quit("Model code currently assumes three types of seabed, rough (reef), flat and soft. Reset K_num_bed_types to 3.\n");
	if(bm->K_num_cover_types != 10)
		quit("Model code currently assumes ten types of benthic habitat (cover): BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon. Reset K_num_cover_types to 10.\n");

	bm->DIN_id = bm->K_num_tot_sp;

	/* Essential fisheries parameters */
	readkeyprm_i(fp,"K_num_fisheries",&bm->K_num_fisheries);
	readkeyprm_i(fp,"K_num_subfleet",&bm->K_num_subfleet);
	readkeyprm_i(fp,"K_num_fished_sp",&bm->K_num_fished_sp);
	readkeyprm_i(fp,"K_num_impacted_sp",&bm->K_num_impacted_sp);
	readkeyprm_i(fp,"K_num_ports",&bm->K_num_ports);
	readkeyprm_i(fp,"K_max_num_zoning",&bm->K_max_num_zoning);
	readkeyprm_i(fp,"K_num_reg",&bm->K_num_reg);
	readkeyprm_i(fp,"K_num_markets",&bm->K_num_markets);
	readkeyprm_i(fp,"K_num_catchqueue",&bm->K_num_catchqueue);

	dt_scale = (int)(floor((86400/bm->dt)+0.5));
	bm->K_num_catchqueue *= dt_scale;
	if(bm->K_num_catchqueue < 1)
		bm->K_num_catchqueue = 1;

	if(bm->K_num_fisheries != No_such_fishery_id)
		quit("The code assumes K_num_fisheries = %d. Please reset the parameters to match this assumption\n", No_such_fishery_id);

	bm->K_num_fishedtac_sp = bm->K_num_fished_sp + K_num_extra_tac;
	if(bm->K_num_fishedtac_sp < bm->K_num_impacted_sp){
		bm->K_num_fishedtac_sp = bm->K_num_impacted_sp;
		warn("Increasing K_num_fishedtac_sp to %d\n", bm->K_num_fishedtac_sp);
	}


	/* Identify hemisphere model is in */
	readkeyprm_i(fp,"flaghemisphere",&bm->flaghemisphere);
	readkeyprm_i(fp,"flagIsEstuary",&bm->flagIsEstuary);

	/* In case of emergencies (such as emocc) have vertebrate density scalar
	to bring values in cdf up to actual values intended */

	bm->init_scalar = (double *)d_alloc1d(bm->K_num_vert_sp);
	init_scalari = (double *)d_alloc1d(bm->K_num_vert_sp);

	readkeyprm_i(fp,"flagscaleinit",&bm->flagscaleinit);
	if(bm->flagscaleinit){
		counter = bm->K_num_vert_sp;
		readkeyprm_darray_checked(fp, no_checking, init_scalars, &init_scalari, &counter, bm->K_num_vert_sp);

		/* Allocate values to the scalar array */
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			bm->init_scalar[sp] = init_scalari[sp];
		}
	}

		//alloc_names(bm);
//	} else {
//		bm->spSTRNAME = 0;
//	}

	/* Free local vectors */
	d_free1d(init_scalari);

    /* Close the file */
    fclose(fp);

	return;
}
/**
 *	This populates the longname string array for vertebrates so can
 *  find appropriate values when scaling initial conditions - only used in emergencies
 */
//void alloc_names(MSEBoxModel *bm)
//{
//	/* Allocate the array */
//	bm->spSTRNAME =  (char **)c_alloc2d(15, bm->K_num_vert_sp);
//
//	/* Fill the array - pair up groups and their long names as strings */
//	sprintf(bm->spSTRNAME[FPL_id], "%s", "Planktiv_L");
//	sprintf(bm->spSTRNAME[FPS_id], "%s", "Planktiv_S");
//	sprintf(bm->spSTRNAME[FPO_id], "%s", "Planktiv_O");
//	sprintf(bm->spSTRNAME[FVD_id], "%s", "Pisciv_D");
//	sprintf(bm->spSTRNAME[FVV_id], "%s", "Pisciv_V");
//	sprintf(bm->spSTRNAME[FVS_id], "%s", "Pisciv_S");
//	sprintf(bm->spSTRNAME[FVT_id], "%s", "Pisciv_T");
//	sprintf(bm->spSTRNAME[FVO_id], "%s", "Pisciv_O");
//	sprintf(bm->spSTRNAME[FVB_id], "%s", "Pisciv_B");
//	sprintf(bm->spSTRNAME[FMM_id], "%s", "Mesopel_M");
//	sprintf(bm->spSTRNAME[FMN_id], "%s", "Mesopel_N");
//	sprintf(bm->spSTRNAME[FBP_id], "%s", "Benthopel");
//	sprintf(bm->spSTRNAME[FDD_id], "%s", "Demersal_D");
//	sprintf(bm->spSTRNAME[FDS_id], "%s", "Demersal_S");
//	sprintf(bm->spSTRNAME[FDB_id], "%s", "Demersal_B");
//	sprintf(bm->spSTRNAME[FDC_id], "%s", "Demersal_DC");
//	sprintf(bm->spSTRNAME[FDO_id], "%s", "Demersal_O");
//	sprintf(bm->spSTRNAME[FDE_id], "%s", "Demersal_E");
//	sprintf(bm->spSTRNAME[FDF_id], "%s", "Demersal_F");
//	sprintf(bm->spSTRNAME[FDM_id], "%s", "Demersal_M");
//	sprintf(bm->spSTRNAME[FDP_id], "%s", "Demersal_P");
//	sprintf(bm->spSTRNAME[SHD_id], "%s", "Shark_D");
//	sprintf(bm->spSTRNAME[SHC_id], "%s", "Shark_C");
//	sprintf(bm->spSTRNAME[SHB_id], "%s", "Shark_B");
//	sprintf(bm->spSTRNAME[SHP_id], "%s", "Shark_P");
//	sprintf(bm->spSTRNAME[SHR_id], "%s", "Shark_R");
//	sprintf(bm->spSTRNAME[SSK_id], "%s", "SkateRay");
//	sprintf(bm->spSTRNAME[SB_id], "%s", "Seabird");
//	sprintf(bm->spSTRNAME[SP_id], "%s", "Penguin");
//	sprintf(bm->spSTRNAME[REP_id], "%s", "Reptile");
//	sprintf(bm->spSTRNAME[PIN_id], "%s", "Pinniped");
//	sprintf(bm->spSTRNAME[WDG_id], "%s", "Dugong");
//	sprintf(bm->spSTRNAME[WHB_id], "%s", "Whale_Baleen");
//	sprintf(bm->spSTRNAME[WHS_id], "%s", "Whale_Small");
//	sprintf(bm->spSTRNAME[WHT_id], "%s", "Whale_Tooth");
//
//	return;
//}

