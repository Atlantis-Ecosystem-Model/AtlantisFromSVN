/*******************************************************************//**
\file
\brief Routine to read sampling model parameters.
\ingroup atassess

    File:           atassessprmIO.c

    Created:        8/8/2004

    Author:         Beth Fulton (based on one for Box Model by Stephen Walker)

    Purpose:        Routine to read sampling model parameters.
					These parameters may change from run to
					run, but are usually constant for any given
					run. The parameters are assumed to be
					in an ascii file, where blank lines
					and lines beginning with # (comment
					lines) are ignored, and each line containing
					parameter data starts with a key which is
					used to find the parameter. For example:

					# End time for model run
					tstop	86400

					Modified from general bay version of sampling model

    Arguments:      name - Name of parameter file.
					bm    - Pointer to box model.

    Returns:        void

    Revisions:      8/8/2004 Created from southeast paramIO.c

					19/9/2004 Added read-in of parameters for schaefer
					production and VPA assessment models

					21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to generic
					names so apply to other models/generic case.
 					FSL -> FDC  (Ling -> Demersal_DC_Fish)
 					FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 					FSF -> FDB  (Flathead -> Demersal_B_Fish)
 					FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 					FSG -> SHB  (Gummy_Shark -> Shark_B)

   					1/10/2004 Removed read-in of KLP_XX, KUP_XX, YY_sc parameters as now
					stored in core boxmodel SP_prms array or as boxmodel variables so
					assessment and ecology libraries can access them.

					7/10/2004 Added readin of parameters for additional bioloigcal groups
					(PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

					22/10/2004 Replaced K_num_tot with K_num_tot_assess

					16/8/2005 Replaced numbers in readkeyprm_darray_checked()
					calls with read-in type id numbers (no_checking, binary_check,
					proportion_check, probability_check, integer_check). Also put
					in default case for all switch statements

					25/03/2008 Bec Gorton

					Changed the loading of the avail, randM, randF and randM values to
					be read in a loop.

					24-07-2009 Bec Gorton
					Set the error function to quit to force users to have parameters in input files. If these were not rea din then
					there are memory problems in atlantis - better to force users to specify these values.

*********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"


void readAssessParams1st(char *name, MSEBoxModel *bm)
{
    FILE *fp;

    /* Open the file */
    if( (fp=fopen(name,"r")) == NULL )
		quit("readAssessModelParams: Can't open %s\n",name);

    if( verbose )
		fprintf(stderr,"readAssessModelParams: reading from %s\n",name);

    /* Print a heading on stdout if verbose enough */
    if( verbose > 1 ) {
		printf("# Assessment parameters\n");
		keyprm_verbose = max(0,verbose - 2);
    }

    set_keyprm_errfn(quit);

    /* This is where the parameters are read. */
	/* Data and sampling model definitions */
    /* Assesment start */
    readkeyprm_d(fp,"tassessstart",&bm->tassessstart);

	if(bm->tassessstart > bm->tstop)
		bm->do_assessing = 0;
	else
		bm->do_assessing = 1;

    /* Basic assessment increment */
    readkeyprm_d(fp,"tassessinc",&bm->tassessinc);
	/* Year of the stomach record increment */
    readkeyprm_d(fp,"teatassessinc",&bm->teatassessinc);
	/* Time that classical assessment model starts */
	readkeyprm_d(fp,"tClassicalAssessStart",&bm->tClassicalAssessStart);

	if(bm->tClassicalAssessStart < (bm->tassessstart + 3650.0))
		warn("Time between start of surveys (day %e) and start of assessments (day %e) is less than 10 years (3650.0 days), this may cause problems\n", bm->tassessstart, bm->tClassicalAssessStart);

	/* Whether generating or loading sampling frequency */
    readkeyprm_i(fp,"flaggen",&bm->flaggen);
	/* Whether using patchy sampling */
    readkeyprm_i(fp,"flagpatchy",&bm->flagpatchy);
	/* Whether using patchy sampling */
    readkeyprm_i(fp,"flagcont",&bm->flagcont);
	/* Minimum patchy sampling record increment */
    readkeyprm_d(fp,"minfreq",&bm->minfreq);

	if(bm->minfreq < bm->tassessinc)
		bm->minfreq = bm->tassessinc;
	if(bm->minfreq > bm->tassessinc)
		bm->minfreq = bm->tassessinc;

	/* Maximum patchy sampling record increment */
    readkeyprm_d(fp,"maxfreq",&bm->maxfreq);
	/* Whether doing ecosystem assessments or not */
    readkeyprm_i(fp,"flagecosysassess",&bm->flagecosysassess);
	/* Whether have observer data or not */
	readkeyprm_i(fp,"flagobsdata",&bm->flagobsdata);
	/* Whether have observer data or not */
	readkeyprm_i(fp,"flagareacorrect",&bm->flagareacorrect);
	/* Number of fishing zones */
	readkeyprm_i(fp,"nfzones",&bm->nfzones);
	/* Number of sampling boxes */
	readkeyprm_i(fp,"nsbox_i",&bm->nsbox_i);
	readkeyprm_i(fp,"nsbox_o",&bm->nsbox_o);
	/* Critical depth split for inshore-offshore division */
	readkeyprm_d(fp,"crit_depth",&bm->cdz);

	bm->nsbox = bm->nsbox_i;
	bm->last_snap = 0;

	/* Number of groups in the model */
	readkeyprm_i(fp,"K_num_tot_assess",&bm->K_num_tot_assess);
	readkeyprm_i(fp,"K_num_live",&bm->K_num_live);
	readkeyprm_i(fp,"K_num_eweinvert",&bm->K_num_eweinvert);
	readkeyprm_i(fp,"K_num_charis",&bm->K_num_charis);

	if(bm->K_num_eweinvert != (bm->K_num_invert-3))
		quit("The code assumes K_num_eweinvert = K_num_invert - 3 (ignores bacteria and meiobenthos groups). Please reset the parameters to match this assumption\n");

	/* Number of vertebrates with explicit length-weight relationships */
	readkeyprm_i(fp,"K_num_sampleage",&bm->K_num_sampleage);

	if(bm->K_num_sampleage != bm->K_num_cohorts)
		quit("Currently code assumes K_num_cohorts = K_num_sampleage. This will be changed in future cases, but for now set K_num_sampleage to K_num_cohorts value\n");

	/* Number of invertebrate groups who's production and consumption is sampled */
	readkeyprm_i(fp,"K_num_prod",&bm->K_num_prod);
	readkeyprm_i(fp,"K_num_eat",&bm->K_num_eat);

	/* Number of fished groups in the model */
	readkeyprm_i(fp,"K_num_invfished",&bm->K_num_invfished);

	/* Maximum recorded age of any vertebrate in the model */
	readkeyprm_i(fp,"maxage",&bm->maxage);

	/* Number of vertebrate size bins */
	readkeyprm_i(fp,"K_num_stomaches",&K_num_stomaches);
	readkeyprm_i(fp,"K_num_size",&bm->K_num_size);
	readkeyprm_i(fp,"K_num_pelbin",&bm->K_num_pelbin);
	readkeyprm_i(fp,"K_num_sedbin",&bm->K_num_sedbin);
	readkeyprm_i(fp,"K_num_abcbin",&bm->K_num_abcbin);
	readkeyprm_i(fp,"K_num_trophbin",&bm->K_num_trophbin);

	if(bm->K_num_abcbin < bm->K_num_macrofauna){
		warn("Number of abc bins < number of groups to be binned - reseting K_num_abcbin = K_num_macrofauna = %d\n", bm->K_num_macrofauna);
		bm->K_num_abcbin = bm->K_num_macrofauna;
	}

	/* Max number of TLs considered for Lindeman network calculations */
	readkeyprm_i(fp,"maxTL",&bm->maxTL);

	/* Read flag indicating whether sampled diets and age info are output */
	readkeyprm_i(fp, "samplediet",&bm->samplediet);
	readkeyprm_i(fp, "ageout",&bm->ageout);

	/* Close the file */
    fclose(fp);

	return;
}

void readSpParamsAccess(MSEBoxModel *bm, FILE *fp, char *str, int paramID)
{
	int indx;
	int b;
	double *assessprms = d_alloc1d(bm->K_num_fished_sp);
	int counter = bm->K_num_fished_sp;

	readkeyprm_darray_checked(fp,no_checking,str,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][paramID] = assessprms[b];
	}

	d_free1d(assessprms);
}


void readAssessParams2nd(char *name, MSEBoxModel *bm)
{
    FILE *fp;
	int b, indx, counter, needobs, dataid;
	int check_assess = 0;
	char	str[50];
	char   *InOffshore = "InOffshore";
	char   *zs = "zones";
	char   *nssi = "sites_intense";
	char   *nsso = "sites_other";
	char   *li_a = "li_a";
	char   *li_b = "li_b";
	char   *li_start = "li_start";
	char   *li_bin = "li_bin";
	char   *selcurve = "selcurve";
	char   *q_lsm = "q_lsm";
	char   *q_sigma = "q_sigma";
	char   *nsample = "samplesize";
	char   *input_DLwc = "input_DLwc";
	char   *input_DRwc = "input_DRwc";
	char   *input_DLsed = "input_DLsed";
	char   *input_DRsed = "input_DRsed";
	char   *Discard_Fate = "Discard_Fate";
	char   *CONid = "CONid";
	char   *limax = "li_max";
	char   *R_max = "R_max";
	char   *avg_inv_size = "avg_inv_size";
	char   *assessflag = "flag_assess";
	char   *assessbootstrap ="assess_bootstrap";
	char   *assessnatmort = "assess_nat_mort";
	char   *flagprodmodel = "flag_prod_model";
	char   *toppcnt = "top_pcnt";
	char   *botpcnt = "bot_pcnt";
	char   *assesDataStream = "assess_datastream";

	/* Create local vectors */
	double *zsi = d_alloc1d(bm->nbox);
	double *nsii = d_alloc1d(bm->nsbox_i);
	double *nsoi = d_alloc1d(bm->nsbox_o);
	double *llprms = d_alloc1d(bm->K_num_vert_sp);
	double *ffprms = d_alloc1d(bm->K_num_fisheries);
	double *ddprms = d_alloc1d(bm->nfzones);
	double *assessprms = d_alloc1d(bm->K_num_fished_sp);

	/* Open the file */
    if( (fp=fopen(name,"r")) == NULL )
		quit("readMSEBoxModelParams: Can't open %s\n",name);

	if( verbose )
		printf("Read in rest of parameters\n");

    /* This is where the parameters are read. */

	/* Ecosystem and fisheries definitions */
	/* Number of fishing zones */
    if( verbose )
		printf("Read in system definitions\n");

	counter = bm->nbox;
	readkeyprm_darray_checked(fp,0,zs,&zsi,&counter,bm->nbox);
	for(b=0; b<bm->nbox; b++){
		if(!zsi[b])
			quit("readAssess: The sampling (monitoring) Zones must be numbered beginning with 1 not 0, please re-number the zones array in the assess (sampling) prm file\n");
		bm->boxes[b].zone = (int)(zsi[b]);
	}
	counter = bm->nsbox_i;
	readkeyprm_darray_checked(fp,0,nssi,&nsii,&counter,bm->nsbox_i);
	for(b=0; b<bm->nsbox_i; b++){
		bm->nsboxes_intense[b] = (int)(nsii[b]);
		bm->nsboxes[b] = (int)(nsii[b]);
	}
	counter = bm->nsbox_o;
	readkeyprm_darray_checked(fp,0,nsso,&nsoi,&counter,bm->nsbox_o);
	for(b=0; b<bm->nsbox_o; b++){
		bm->nsboxes_other[b] = (int)(nsoi[b]);
	}
	/* Flag indicating whether box inshore or offshore */
	counter = bm->nfzones;
	readkeyprm_darray_checked(fp,1,InOffshore,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		InOffshorei[b] = (int)(ddprms[b]);
	}

	/* Read in the sample size info */
	readkeyprm_i(fp,"phys_samplingsize",&phys_samplingsize);

	if( verbose )
		printf("Read in flags\n");

	/* Sampling model error distribution parameters */
	readkeyprm_i(fp,"flagphys",&flagphys);
	readkeyprm_i(fp,"flaginvpbiom",&flaginvpbiom);
	readkeyprm_i(fp,"flagepibiom",&flagepibiom);
	readkeyprm_i(fp,"flaginfbiom",&flaginfbiom);
	readkeyprm_i(fp,"flagdetbiom",&flagdetbiom);
	readkeyprm_i(fp,"flagfishbiom",&flagfishbiom);
	readkeyprm_i(fp,"flagverts",&flagverts);
	readkeyprm_i(fp,"flagprod",&flagprod);
	readkeyprm_i(fp,"flageat",&flageat);
	readkeyprm_i(fp,"flagcatch",&flagcatch);
	readkeyprm_i(fp,"flageffort",&flageffort);
	readkeyprm_i(fp,"flagdiscrd",&flagdiscrd);
	readkeyprm_i(fp,"flagcount",&flagcount);
	readkeyprm_i(fp,"flagcurve",&flagcurve);
	readkeyprm_i(fp,"flagprms",&flagprms);
	readkeyprm_i(fp,"flagage",&flagage);

	if( verbose )
		printf("Read in error parameters\n");

	readkeyprm_d(fp,"k_avgsalt",&k_avgsalt);
	readkeyprm_d(fp,"k_avgphys",&k_avgphys);
	readkeyprm_d(fp,"k_avgnuts",&k_avgnuts);
	readkeyprm_d(fp,"k_avgprocs",&k_avgprocs);
	readkeyprm_d(fp,"k_avgphytl",&k_avgphytl);
	readkeyprm_d(fp,"k_avgphyts",&k_avgphyts);
	readkeyprm_d(fp,"k_avgzoops",&k_avgzoops);
	readkeyprm_d(fp,"k_avgzoopl",&k_avgzoopl);
	readkeyprm_d(fp,"k_avgcep",&k_avgcep);
	readkeyprm_d(fp,"k_avgpbact",&k_avgpbact);
	readkeyprm_d(fp,"k_avgsbact",&k_avgsbact);
	readkeyprm_d(fp,"k_avginfs",&k_avginfs);
	readkeyprm_d(fp,"k_avginfl",&k_avginfl);
	readkeyprm_d(fp,"k_avgepif1",&k_avgepif1);
	readkeyprm_d(fp,"k_avgepif2",&k_avgepif2);
	readkeyprm_d(fp,"k_avgppben",&k_avgppben);
	readkeyprm_d(fp,"k_avgrdet",&k_avgrdet);
	readkeyprm_d(fp,"k_avgldet",&k_avgldet);
	readkeyprm_d(fp,"k_avgfish",&k_avgfish);
	readkeyprm_d(fp,"k_avgpelpp",&k_avgpelpp);
	readkeyprm_d(fp,"k_avgzoopp",&k_avgzoopp);
	readkeyprm_d(fp,"k_avgcepp",&k_avgcepp);
	readkeyprm_d(fp,"k_avgpbactp",&k_avgpbactp);
	readkeyprm_d(fp,"k_avgsbactp",&k_avgsbactp);
	readkeyprm_d(fp,"k_avginfsp",&k_avginfsp);
	readkeyprm_d(fp,"k_avginflp",&k_avginflp);
	readkeyprm_d(fp,"k_avgepi1p",&k_avgepi1p);
	readkeyprm_d(fp,"k_avgepi2p",&k_avgepi2p);
	readkeyprm_d(fp,"k_avgbenpp",&k_avgbenpp);
	readkeyprm_d(fp,"k_avgzoopeat",&k_avgzoopeat);
	readkeyprm_d(fp,"k_avgcepeat",&k_avgcepeat);
	readkeyprm_d(fp,"k_avgpbacteat",&k_avgpbacteat);
	readkeyprm_d(fp,"k_avgsbacteat",&k_avgsbacteat);
	readkeyprm_d(fp,"k_avginfseat",&k_avginfseat);
	readkeyprm_d(fp,"k_avginfleat",&k_avginfleat);
	readkeyprm_d(fp,"k_avgepi1eat",&k_avgepi1eat);
	readkeyprm_d(fp,"k_avgepi2eat",&k_avgepi2eat);
	readkeyprm_d(fp,"k_avgweight",&k_avgweight);
	readkeyprm_d(fp,"k_avgprodn",&k_avgprodn);
	readkeyprm_d(fp,"k_avgeat",&k_avgeat);
	readkeyprm_d(fp,"k_avgdiscrd",&k_avgdiscrd);
	readkeyprm_d(fp,"k_avgcatch",&k_avgcatch);
	readkeyprm_d(fp,"k_avgeffort",&k_avgeffort);
	readkeyprm_d(fp,"k_avgtdiscrd",&k_avgtdiscrd);
	readkeyprm_d(fp,"k_avgcount",&k_avgcount);
	readkeyprm_d(fp,"k_avgcobs",&k_avgcobs);
	readkeyprm_d(fp,"k_avgcurve",&k_avgcurve);
	readkeyprm_d(fp,"k_avgprms",&k_avgprms);
	readkeyprm_d(fp,"k_avgage",&k_avgage);

	readkeyprm_d(fp,"k_varsalt",&k_varsalt);
	readkeyprm_d(fp,"k_varphys",&k_varphys);
	readkeyprm_d(fp,"k_varnuts",&k_varnuts);
	readkeyprm_d(fp,"k_varprocs",&k_varprocs);
	readkeyprm_d(fp,"k_varphytl",&k_varphytl);
	readkeyprm_d(fp,"k_varphyts",&k_varphyts);
	readkeyprm_d(fp,"k_varzoops",&k_varzoops);
	readkeyprm_d(fp,"k_varzoopl",&k_varzoopl);
	readkeyprm_d(fp,"k_varcep",&k_varcep);
	readkeyprm_d(fp,"k_varpbact",&k_varpbact);
	readkeyprm_d(fp,"k_varsbact",&k_varsbact);
	readkeyprm_d(fp,"k_varinfs",&k_varinfs);
	readkeyprm_d(fp,"k_varinfl",&k_varinfl);
	readkeyprm_d(fp,"k_varepif1",&k_varepif1);
	readkeyprm_d(fp,"k_varepif2",&k_varepif2);
	readkeyprm_d(fp,"k_varppben",&k_varppben);
	readkeyprm_d(fp,"k_varrdet",&k_varrdet);
	readkeyprm_d(fp,"k_varldet",&k_varldet);
	readkeyprm_d(fp,"k_varfish",&k_varfish);
	readkeyprm_d(fp,"k_varpelpp",&k_varpelpp);
	readkeyprm_d(fp,"k_varzoopp",&k_varzoopp);
	readkeyprm_d(fp,"k_varcepp",&k_varcepp);
	readkeyprm_d(fp,"k_varpbactp",&k_varpbactp);
	readkeyprm_d(fp,"k_varsbactp",&k_varsbactp);
	readkeyprm_d(fp,"k_varinfsp",&k_varinfsp);
	readkeyprm_d(fp,"k_varinflp",&k_varinflp);
	readkeyprm_d(fp,"k_varepi1p",&k_varepi1p);
	readkeyprm_d(fp,"k_varepi2p",&k_varepi2p);
	readkeyprm_d(fp,"k_varbenpp",&k_varbenpp);
	readkeyprm_d(fp,"k_varzoopeat",&k_varzoopeat);
	readkeyprm_d(fp,"k_varcepeat",&k_varcepeat);
	readkeyprm_d(fp,"k_varpbacteat",&k_varpbacteat);
	readkeyprm_d(fp,"k_varsbacteat",&k_varsbacteat);
	readkeyprm_d(fp,"k_varinfseat",&k_varinfseat);
	readkeyprm_d(fp,"k_varinfleat",&k_varinfleat);
	readkeyprm_d(fp,"k_varepi1eat",&k_varepi1eat);
	readkeyprm_d(fp,"k_varepi2eat",&k_varepi2eat);
	readkeyprm_d(fp,"k_varweight",&k_varweight);
	readkeyprm_d(fp,"k_varprodn",&k_varprodn);
	readkeyprm_d(fp,"k_vareat",&k_vareat);
	readkeyprm_d(fp,"k_vardiscrd",&k_vardiscrd);
	readkeyprm_d(fp,"k_varcatch",&k_varcatch);
	readkeyprm_d(fp,"k_vareffort",&k_vareffort);
	readkeyprm_d(fp,"k_vartdiscrd",&k_vartdiscrd);
	readkeyprm_d(fp,"k_varcount",&k_varcount);
	readkeyprm_d(fp,"k_varcobs",&k_varcobs);
	readkeyprm_d(fp,"k_varcurve",&k_varcurve);
	readkeyprm_d(fp,"k_varprms",&k_varprms);
	readkeyprm_d(fp,"k_varage",&k_varage);

	if( verbose )
		printf("Read in vertebrate and fisheries parameters\n");

	/* Sample size, length-weight and selectivity parameters for the vertbrates */
	if( verbose )
		printf("Read in vertebrate sample sizes\n");

	counter = bm->K_num_vert_sp;
	readkeyprm_darray_checked(fp,no_checking,nsample,&llprms,&counter,bm->K_num_vert_sp);
	needobs = 0;
	for(b=0; b<bm->K_num_vert_sp; b++){
		samplesize[b] = (int)(llprms[b]);
		if(samplesize[b] > 0)
			needobs = 1;
	}
	if(needobs && (!bm->flagobsdata))
		warn("Have flagobsdata = 0, but also have non zero vertebrate sample sizes, this means you will have fisheries independent data but no catchnum data\n");

	if( verbose )
		printf("Read in vertebrate length-weight relationship parameteres\n");

	readkeyprm_darray_checked(fp,no_checking,li_a,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[0][b] = llprms[b];
	}

	readkeyprm_darray_checked(fp,no_checking,li_b,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[1][b] = llprms[b];
	}

	readkeyprm_darray_checked(fp,no_checking,li_bin,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[2][b] = llprms[b];
	}

	readkeyprm_darray_checked(fp,no_checking,li_start,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[3][b] = llprms[b];
	}

	counter = bm->K_num_impacted_sp;
	readkeyprm_darray_checked(fp,no_checking,limax,&limaxi,&counter,bm->K_num_impacted_sp);

	if( verbose )
		printf("Read in fisheries selectivity parameters\n");
	indx = 0;
	counter = bm->K_num_fisheries;
	readkeyprm_darray_checked(fp,no_checking,q_lsm,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		qprm[indx][b] = ffprms[b];
	}
	indx++;

	readkeyprm_darray_checked(fp,no_checking,q_sigma,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		qprm[indx][b] = ffprms[b];
	}
	indx++;

	readkeyprm_darray_checked(fp,integer_check,selcurve,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		qprm[indx][b] = ffprms[b];
	}

	if( verbose )
		printf("Read in vertebrate fisheries availability parameters\n");


	counter = bm->K_num_fisheries;
	for(indx = FPL_id; indx <= WDG_id; indx++)
	{
		sprintf(str, "avail_%s", bm->spNAME[indx]);
		readkeyprm_darray_checked(fp,proportion_check, str, &ffprms,&counter,bm->K_num_fisheries);
		for(b=0; b<bm->K_num_fisheries; b++){
			aprm[indx][b] = ffprms[b];
		}
	}

	// Read in information about each group - CON = 0 if a non-consumer, 1 for consumer
	if( verbose )
		printf("Read in consumer id\n");

	readkeyprm_darray_checked(fp,binary_check,CONid,&CONii,&counter,bm->K_num_tot_assess);

	if( verbose )
		printf("Read in detritus import parameters\n");

	counter = bm->nfzones;
	readkeyprm_darray_checked(fp,no_checking,input_DLwc,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		detrit_import[0][b] = ddprms[b];
	}

	readkeyprm_darray_checked(fp,no_checking,input_DRwc,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		detrit_import[1][b] = ddprms[b];
	}

	readkeyprm_darray_checked(fp,no_checking,input_DLsed,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		detrit_import[2][b] = ddprms[b];
	}

	readkeyprm_darray_checked(fp,no_checking,input_DRsed,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		detrit_import[3][b] = ddprms[b];
	}

	counter = bm->K_num_detritus;
	readkeyprm_darray_checked(fp,no_checking,Discard_Fate,&DiscardFate,&counter,bm->K_num_detritus);

	if( verbose )
		printf("Read in index calculation parameters\n");
	counter=bm->K_num_vert_sp+1;
	readkeyprm_darray_checked(fp,no_checking,R_max,&Rmax,&counter,bm->K_num_vert_sp+1);

	counter = bm->K_num_invert;
	readkeyprm_darray_checked(fp,no_checking,avg_inv_size,&avginvsze,&counter,bm->K_num_invert);

	/* Assessment parameters */
	readkeyprm_d(fp,"Assess_Tol", &bm->Assess_Tol);
	readkeyprm_d(fp,"Assess_Btol", &bm->Assess_Btol);
	readkeyprm_i(fp,"Assess_Max_Int", &bm->Assess_Max_Int);

	/* Length of assessment model run out */
	readkeyprm_i(fp,"AssessNyr",&bm->assessnyr);

	counter = bm->K_num_fished_sp;
	readkeyprm_darray_checked(fp,integer_check,assessflag,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][assess_flag_id] = assessprms[b];
		check_assess += (int)(assessprms[b]);

		if(assessprms[b] && (b >= bm->K_num_vert_sp)){
			/* So far only doing estimates for vertebrate species */
			bm->SP_prms[indx][assess_flag_id] = 0;
			warn("%s originally set to being assessed in assess (sampling) prm, but no biomass pool groups may be assessed as yet\n", bm->spNAME[b]);
		}
	}
	if(!check_assess && bm->pseudo_assess){
		bm->pseudo_assess = 0;
		warn("Resetting pseudo_assess as nothing being assessed at all\n");
	}

	readSpParamsAccess(bm, fp, assessbootstrap, assess_bootstrap_id);
	readSpParamsAccess(bm, fp, assessnatmort, assess_nat_mort_id);
	readSpParamsAccess(bm, fp, flagprodmodel, flag_prod_model_id);
	readSpParamsAccess(bm, fp, toppcnt, top_pcnt_id);
	readSpParamsAccess(bm, fp, botpcnt, bot_pcnt_id);
	readSpParamsAccess(bm, fp, assesDataStream, assessDataStream_id);

	/* Check data stream fidelity */
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		if((bm->SP_prms[indx][isbird_id] < 1) && (bm->SP_prms[indx][ismammal_id] < 1)){
			dataid = (int)(bm->SP_prms[indx][assessDataStream_id]);
			if(dataid == survey_id)
				warn("Data stream for assessment of %s set to survey - how get survey CPUE estimate? Better to reset and use commercial for now\n", bm->spNAME[indx]);
		}
	}



	if( verbose )
		printf("Free readin vectors\n");

	/* Free local vectors */
	d_free1d(zsi);
	d_free1d(nsii);
	d_free1d(nsoi);
	d_free1d(llprms);
	d_free1d(ffprms);
	d_free1d(ddprms);
	d_free1d(assessprms);

	if( verbose )
		printf("Parameter readin complete\n");

	/* Close the file */
    fclose(fp);
	return;
}

void readRandParams(char *name, MSEBoxModel *bm, int numsamples, int numyr)
{
    FILE *fp;
	char	str[50];
	int b, indx, counter;
	char   *patchy_sample_freq = "patchy_sample_freq";
	char   *patchy_diet_freq = "patchy_diet_freq";

	/* Create local vectors */
	double *sprandi = d_alloc1d(numyr);
	double *patchrandi = d_alloc1d(numsamples);

    /* Open the file */
    if( (fp=fopen(name,"r")) == NULL )
	quit("readMSEBoxModelParams: Can't open %s\n",name);

	if( verbose )
		printf("Read in rest of parameters\n");

    /* This is where the parameters are read. */

	/* Random numbers for N assessment */
    if( verbose )
		printf("Read in random numbers for assessments and patchy sampling\n");

	counter = numyr;

	for(indx = FPL_id; indx <= MAcat_id; indx++)
	{
		sprintf(str, "randN_%s", bm->spNAME[indx]);
		readkeyprm_darray_checked(fp,no_checking,str,&sprandi,&counter,numyr);
		for(b=0; b<numyr; b++){
			bm->rand[indx][startN_id][b] = sprandi[b];
		}
	}

	/* Random numbers for F assessment */
	for(indx = FPL_id; indx <= MAcat_id; indx++)
	{
		sprintf(str, "randF_%s", bm->spNAME[indx]);
		readkeyprm_darray_checked(fp,no_checking,str,&sprandi,&counter,numyr);
		for(b=0; b<numyr; b++){
			bm->rand[indx][calcF_id][b] = sprandi[b];
		}
	}

	/* Random numbers for M assessment */
	for(indx = FPL_id; indx <= MAcat_id; indx++)
	{
		sprintf(str, "randM_%s", bm->spNAME[indx]);
		readkeyprm_darray_checked(fp,no_checking,str,&sprandi,&counter,numyr);
		for(b=0; b<numyr; b++){
			bm->rand[indx][calcM_id][b] = sprandi[b];
		}
	}

	/* Load patchy sampling frequency */
	counter = numsamples;
	readkeyprm_darray_checked(fp,no_checking,patchy_sample_freq,&patchrandi,&counter,numsamples);
	for(b=0; b<numsamples; b++){
		bm->tassPatchy[b][tass_id] = patchrandi[b];
	}

	readkeyprm_darray_checked(fp,no_checking,patchy_diet_freq,&patchrandi,&counter,numsamples);
	for(b=0; b<numsamples; b++){
		bm->tassPatchy[b][tasseat_id] = patchrandi[b];
	}

	if( verbose )
		printf("Free readin vectors\n");

	/* Free local vectors */
	d_free1d(sprandi);
	d_free1d(patchrandi);

	if( verbose )
		printf("Random parameter readin complete\n");

	/* Close the file */
    fclose(fp);

	return;
}
