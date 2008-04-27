/*******************************************************************//**
\file
\brief Routine to read sampling model parameters.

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
	/* Whether using patchy sampling */
    readkeyprm_i(fp,"flaggen",&bm->flaggen);
	/* Whether generating or loading sampling frequency */
    readkeyprm_i(fp,"flagpatchy",&bm->flagpatchy);
	/* Minimum patchy sampling record increment */
    readkeyprm_d(fp,"minfreq",&bm->minfreq);
	/* Maximum patchy sampling record increment */
    readkeyprm_d(fp,"maxfreq",&bm->maxfreq);
	/* Whether doing ecosystem assessments or not */
    readkeyprm_i(fp,"flagecosysassess",&bm->flagecosysassess);
    /* Number of fishing zones */
	readkeyprm_i(fp,"nfzones",&bm->nfzones);
	/* Number of sampling boxes */
	readkeyprm_i(fp,"nsbox",&bm->nsbox);
	/* Critical depth split for inshore-offshore division */
	readkeyprm_d(fp,"crit_depth",&bm->cdz);

	/* Number of groups in the model */
	readkeyprm_i(fp,"K_num_tot_assess",&bm->K_num_tot_assess);
	readkeyprm_i(fp,"K_num_live",&bm->K_num_live);
	readkeyprm_i(fp,"K_num_detritus",&bm->K_num_detritus);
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

void readAssessParams2nd(char *name, MSEBoxModel *bm)
{
    FILE *fp;
	int b = 0, indx = 0, counter = 0;
	char   *InOffshore = "InOffshore";
	char   *zs = "zones";
	char   *ns = "sites";
	char   *li_a = "li_a";
	char   *li_b = "li_b";
	char   *li_start = "li_start";
	char   *li_bin = "li_bin";
	char   *selcurve = "selcurve";
	char   *q_lsm = "q_lsm";
	char   *q_sigma = "q_sigma";
	char   *nsample = "samplesize";
	char   *avail_FPL = "avail_FPL";
	char   *avail_FPO = "avail_FPO";
	char   *avail_FPS = "avail_FPS";
	char   *avail_FVD = "avail_FVD";
	char   *avail_FVV = "avail_FVV";
	char   *avail_FVS = "avail_FVS";
	char   *avail_FVT = "avail_FVT";
	char   *avail_FVO = "avail_FVO";
	char   *avail_FVB = "avail_FVB";
	char   *avail_FBP = "avail_FBP";
	char   *avail_FMM = "avail_FMM";
	char   *avail_FMN = "avail_FMN";
	char   *avail_FDD = "avail_FDD";
	char   *avail_FDS = "avail_FDS";
	char   *avail_FDB = "avail_FDB";
	char   *avail_FDC = "avail_FDC";
	char   *avail_FDO = "avail_FDO";
	char   *avail_FDE = "avail_FDE";
	char   *avail_FDF = "avail_FDF";
	char   *avail_FDM = "avail_FDM";
	char   *avail_FDP = "avail_FDP";
	char   *avail_SHB = "avail_SHB";
	char   *avail_SHD = "avail_SHD";
	char   *avail_SHC = "avail_SHC";
	char   *avail_SHP = "avail_SHP";
	char   *avail_SHR = "avail_SHR";
	char   *avail_SSK = "avail_SSK";
	char   *avail_SB = "avail_SB";
	char   *avail_SP = "avail_SP";
	char   *avail_REP = "avail_REP";
	char   *avail_PIN = "avail_PIN";
	char   *avail_WDG = "avail_WDG";
	char   *avail_WHB = "avail_WHB";
	char   *avail_WHS = "avail_WHS";
	char   *avail_WHT = "avail_WHT";
	char   *input_DLwc = "input_DLwc";
	char   *input_DRwc = "input_DRwc";
	char   *input_DLsed = "input_DLsed";
	char   *input_DRsed = "input_DRsed";
	char   *flow_DLwc = "flow_DLwc";
	char   *flow_DRwc = "flow_DRwc";
	char   *flow_DLsed = "flow_DLsed";
	char   *flow_DRsed = "flow_DRsed";
	char   *Discard_Fate = "Discard_Fate";
	char   *CONid = "CONid";
	char   *EATPLANKid = "EatsPlanktonid";
	char   *limax = "li_max";
	char   *GSest = "GSest";
	char   *R_max = "R_max";
	char   *avg_inv_size = "avg_inv_size";
	char   *assessflag = "flag_assess";
	char   *assessbootstrap ="assess_bootstrap";
	char   *assessnatmort = "assess_nat_mort";
	char   *flagprodmodel = "flag_prod_model";
	char   *toppcnt = "top_pcnt";
	char   *botpcnt = "bot_pcnt";
	
	/* Create local vectors */
	double *zsi = d_alloc1d(bm->nbox);
	double *nsi = d_alloc1d(bm->nsbox);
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
	counter = bm->nsbox;
	readkeyprm_darray_checked(fp,0,ns,&nsi,&counter,bm->nsbox);
	for(b=0; b<bm->nsbox; b++){
		bm->nsboxes[b] = (int)(nsi[b]);
	}
	/* Flag indicating whether box inshore or offshore */
	counter = bm->nfzones;
	readkeyprm_darray_checked(fp,1,InOffshore,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		InOffshorei[b] = (int)(ddprms[b]);
	}
	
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
	for(b=0; b<bm->K_num_vert_sp; b++){
		samplesize[b] = (int)(llprms[b]);
	}
	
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
	indx = FPL_id;
	counter = bm->K_num_fisheries;
	readkeyprm_darray_checked(fp,proportion_check,avail_FPL,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = FPO_id;
	counter = bm->K_num_fisheries;
	readkeyprm_darray_checked(fp,proportion_check,avail_FPO,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = FPS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FPS,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
			
	indx = FVD_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVD,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = FVV_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVV,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FVS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVS,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FVT_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVT,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FVO_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVO,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FVB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVB,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FBP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FBP,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FMM_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FMM,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
			
	indx = FMN_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FMN,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDD_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDD,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDS,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDB,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDC_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDC,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDO_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDO,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDE_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDE,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDF_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDF,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDM_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDM,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = FDP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDP,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = SHB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHB,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = SHD_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHD,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
    indx = SHC_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHC,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = SHP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHP,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = SHR_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHR,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = SSK_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SSK,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = SB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SB,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = SP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SP,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = REP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_REP,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = PIN_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_PIN,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = WDG_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WDG,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = WHB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WHB,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = WHS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WHS,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
	indx = WHT_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WHT,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		aprm[indx][b] = ffprms[b];
	}
	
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

		if(assessprms[b] && (b >= bm->K_num_vert_sp)){
			/* So far only doing estimates for vertebrate species */
			bm->SP_prms[indx][assess_flag_id] = 0;
			warn("%s originally set to being assessed in assess (sampling) prm, but no biomass pool groups may be assessed as yet\n", bm->spNAME[b]);
		}
	}
	
	readkeyprm_darray_checked(fp,no_checking,assessbootstrap,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][assess_bootstrap_id] = assessprms[b];
	}
	
	readkeyprm_darray_checked(fp,no_checking,assessnatmort,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][assess_nat_mort_id] = assessprms[b];
	}
	
	readkeyprm_darray_checked(fp,integer_check,flagprodmodel,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][flag_prod_model_id] = assessprms[b];
	}
	
	readkeyprm_darray_checked(fp,no_checking,toppcnt,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][top_pcnt_id] = assessprms[b];
	}
	
	readkeyprm_darray_checked(fp,no_checking,botpcnt,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][bot_pcnt_id] = assessprms[b];
	}

	if( verbose )
		printf("Free readin vectors\n");

	/* Free local vectors */
	d_free1d(zsi);
	d_free1d(nsi);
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
	int b = 0, indx = 0, counter = 0;
	char   *randN_FPL = "randN_FPL";
	char   *randN_FPO = "randN_FPO";
	char   *randN_FPS = "randN_FPS";
	char   *randN_FVD = "randN_FVD";
	char   *randN_FVV = "randN_FVV";
	char   *randN_FVS = "randN_FVS";
	char   *randN_FVT = "randN_FVT";
	char   *randN_FVO = "randN_FVO";
	char   *randN_FVB = "randN_FVB";
	char   *randN_FBP = "randN_FBP";
	char   *randN_FMM = "randN_FMM";
	char   *randN_FMN = "randN_FMN";
	char   *randN_FDD = "randN_FDD";
	char   *randN_FDS = "randN_FDS";
	char   *randN_FDB = "randN_FDB";
	char   *randN_FDC = "randN_FDC";
	char   *randN_FDO = "randN_FDO";
	char   *randN_FDE = "randN_FDE";
	char   *randN_FDF = "randN_FDF";
	char   *randN_FDM = "randN_FDM";
	char   *randN_FDP = "randN_FDP";
	char   *randN_SHB = "randN_SHB";
	char   *randN_SHD = "randN_SHD";
	char   *randN_SHC = "randN_SHC";
	char   *randN_SHP = "randN_SHP";
	char   *randN_SHR = "randN_SHR";
	char   *randN_SSK = "randN_SSK";
	char   *randN_SB = "randN_SB";
	char   *randN_SP = "randN_SP";
	char   *randN_REP = "randN_REP";
	char   *randN_PIN = "randN_PIN";
	char   *randN_WDG = "randN_WDG";
	char   *randN_WHB = "randN_WHB";
	char   *randN_WHS = "randN_WHS";
	char   *randN_WHT = "randN_WHT";
	char   *randN_CEP = "randN_CEP";
	char   *randN_BFS = "randN_BFS";
	char   *randN_BFF = "randN_BFF";
	char   *randN_BFD = "randN_BFD";
	char   *randN_BG = "randN_BG";
	char   *randN_BMD = "randN_BMD";
	char   *randN_BML = "randN_BML";
	char   *randN_BMS = "randN_BMS";
	char   *randN_PWN = "randN_PWN";
	char   *randN_ZL = "randN_ZL";
	char   *randN_BD = "randN_BD";
	char   *randN_MA = "randN_MA";
	char   *randF_FPL = "randF_FPL";
	char   *randF_FPO = "randF_FPO";
	char   *randF_FPS = "randF_FPS";
	char   *randF_FVD = "randF_FVD";
	char   *randF_FVV = "randF_FVV";
	char   *randF_FVS = "randF_FVS";
	char   *randF_FVT = "randF_FVT";
	char   *randF_FVO = "randF_FVO";
	char   *randF_FVB = "randF_FVB";
	char   *randF_FBP = "randF_FBP";
	char   *randF_FMM = "randF_FMM";
	char   *randF_FMN = "randF_FMN";
	char   *randF_FDD = "randF_FDD";
	char   *randF_FDS = "randF_FDS";
	char   *randF_FDB = "randF_FDB";
	char   *randF_FDC = "randF_FDC";
	char   *randF_FDO = "randF_FDO";
	char   *randF_FDE = "randF_FDE";
	char   *randF_FDF = "randF_FDF";
	char   *randF_FDM = "randF_FDM";
	char   *randF_FDP = "randF_FDP";
	char   *randF_SHB = "randF_SHB";
	char   *randF_SHD = "randF_SHD";
	char   *randF_SHC = "randF_SHC";
	char   *randF_SHP = "randF_SHP";
	char   *randF_SHR = "randF_SHR";
	char   *randF_SSK = "randF_SSK";
	char   *randF_SB = "randF_SB";
	char   *randF_SP = "randF_SP";
	char   *randF_REP = "randF_REP";
	char   *randF_PIN = "randF_PIN";
	char   *randF_WDG = "randF_WDG";
	char   *randF_WHB = "randF_WHB";
	char   *randF_WHS = "randF_WHS";
	char   *randF_WHT = "randF_WHT";
	char   *randF_CEP = "randF_CEP";
	char   *randF_BFS = "randF_BFS";
	char   *randF_BFF = "randF_BFF";
	char   *randF_BFD = "randF_BFD";
	char   *randF_BG = "randF_BG";
	char   *randF_BMD = "randF_BMD";
	char   *randF_BML = "randF_BML";
	char   *randF_BMS = "randF_BMS";
	char   *randF_PWN = "randF_PWN";
	char   *randF_ZL = "randF_ZL";
	char   *randF_BD = "randF_BD";
	char   *randF_MA = "randF_MA";
	char   *randM_FPL = "randM_FPL";
	char   *randM_FPO = "randM_FPO";
	char   *randM_FPS = "randM_FPS";
	char   *randM_FVD = "randM_FVD";
	char   *randM_FVV = "randM_FVV";
	char   *randM_FVS = "randM_FVS";
	char   *randM_FVT = "randM_FVT";
	char   *randM_FVO = "randM_FVO";
	char   *randM_FVB = "randM_FVB";
	char   *randM_FBP = "randM_FBP";
	char   *randM_FMM = "randM_FMM";
	char   *randM_FMN = "randM_FMN";
	char   *randM_FDD = "randM_FDD";
	char   *randM_FDS = "randM_FDS";
	char   *randM_FDB = "randM_FDB";
	char   *randM_FDC = "randM_FDC";
	char   *randM_FDO = "randM_FDO";
	char   *randM_FDE = "randM_FDE";
	char   *randM_FDF = "randM_FDF";
	char   *randM_FDM = "randM_FDM";
	char   *randM_FDP = "randM_FDP";
	char   *randM_SHB = "randM_SHB";
	char   *randM_SHD = "randM_SHD";
	char   *randM_SHC = "randM_SHC";
	char   *randM_SHP = "randM_SHP";
	char   *randM_SHR = "randM_SHR";
	char   *randM_SSK = "randM_SSK";
	char   *randM_SB = "randM_SB";
	char   *randM_SP = "randM_SP";
	char   *randM_REP = "randM_REP";
	char   *randM_PIN = "randM_PIN";
	char   *randM_WDG = "randM_WDG";
	char   *randM_WHB = "randM_WHB";
	char   *randM_WHS = "randM_WHS";
	char   *randM_WHT = "randM_WHT";
	char   *randM_CEP = "randM_CEP";
	char   *randM_BFS = "randM_BFS";
	char   *randM_BFF = "randM_BFF";
	char   *randM_BFD = "randM_BFD";
	char   *randM_BG = "randM_BG";
	char   *randM_BMD = "randM_BMD";
	char   *randM_BML = "randM_BML";
	char   *randM_BMS = "randM_BMS";
	char   *randM_PWN = "randM_PWN";
	char   *randM_ZL = "randM_ZL";
	char   *randM_BD = "randM_BD";
	char   *randM_MA = "randM_MA";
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
    
	indx = FPL_id;
	counter = numyr;
	readkeyprm_darray_checked(fp,no_checking,randN_FPL,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = FPO_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FPO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = FPS_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FPS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
			
	indx = FVD_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FVD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = FVV_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FVV,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FVS_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FVS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FVT_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FVT,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FVO_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FVO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FVB_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FVB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FBP_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FBP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FMM_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FMM,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
			
	indx = FMN_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FMN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDD_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDS_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDB_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDC_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDC,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDO_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDE_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDE,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDF_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDF,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDM_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDM,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = FDP_id;
	readkeyprm_darray_checked(fp,no_checking,randN_FDP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = SHB_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SHB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = SHD_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SHD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
    indx = SHC_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SHC,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = SHP_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SHP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = SHR_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SHR,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = SSK_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SSK,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = SB_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = SP_id;
	readkeyprm_darray_checked(fp,no_checking,randN_SP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = REP_id;
	readkeyprm_darray_checked(fp,no_checking,randN_REP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = PIN_id;
	readkeyprm_darray_checked(fp,no_checking,randN_PIN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = WDG_id;
	readkeyprm_darray_checked(fp,no_checking,randN_WDG,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = WHB_id;
	readkeyprm_darray_checked(fp,no_checking,randN_WHB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = WHS_id;
	readkeyprm_darray_checked(fp,no_checking,randN_WHS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = WHT_id;
	readkeyprm_darray_checked(fp,no_checking,randN_WHT,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}

	indx = CEPcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_CEP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}

	indx = BFScat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BFS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BFFcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BFF,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BFDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BFD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BGcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BG,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BMDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BMD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BMLcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BML,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BMScat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BMS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = PWNcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_PWN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = ZLcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_ZL,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = BDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_BD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}
	
	indx = MAcat_id;
	readkeyprm_darray_checked(fp,no_checking,randN_MA,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][startN_id][b] = sprandi[b];
	}

	/* Random numbers for F assessment */
	indx = FPL_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FPL,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = FPO_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FPO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = FPS_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FPS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
			
	indx = FVD_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FVD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = FVV_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FVV,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FVS_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FVS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FVT_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FVT,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FVO_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FVO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FVB_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FVB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FBP_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FBP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FMM_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FMM,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
			
	indx = FMN_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FMN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDD_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDS_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDB_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDC_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDC,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDO_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDE_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDE,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDF_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDF,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDM_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDM,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = FDP_id;
	readkeyprm_darray_checked(fp,no_checking,randF_FDP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = SHB_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SHB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = SHD_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SHD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
    indx = SHC_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SHC,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = SHP_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SHP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = SHR_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SHR,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = SSK_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SSK,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = SB_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = SP_id;
	readkeyprm_darray_checked(fp,no_checking,randF_SP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = REP_id;
	readkeyprm_darray_checked(fp,no_checking,randF_REP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = PIN_id;
	readkeyprm_darray_checked(fp,no_checking,randF_PIN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = WDG_id;
	readkeyprm_darray_checked(fp,no_checking,randF_WDG,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = WHB_id;
	readkeyprm_darray_checked(fp,no_checking,randF_WHB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = WHS_id;
	readkeyprm_darray_checked(fp,no_checking,randF_WHS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = WHT_id;
	readkeyprm_darray_checked(fp,no_checking,randF_WHT,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}

	indx = CEPcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_CEP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}

	indx = BFScat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BFS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BFFcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BFF,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BFDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BFD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BGcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BG,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BMDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BMD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BMLcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BML,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BMScat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BMS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = PWNcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_PWN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = ZLcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_ZL,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = BDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_BD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}
	
	indx = MAcat_id;
	readkeyprm_darray_checked(fp,no_checking,randF_MA,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcF_id][b] = sprandi[b];
	}

	/* Random numbers for M assessment */
	indx = FPL_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FPL,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = FPO_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FPO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = FPS_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FPS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
			
	indx = FVD_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FVD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = FVV_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FVV,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FVS_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FVS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FVT_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FVT,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FVO_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FVO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FVB_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FVB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FBP_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FBP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FMM_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FMM,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
			
	indx = FMN_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FMN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDD_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDS_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDB_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDC_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDC,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDO_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDO,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDE_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDE,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDF_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDF,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDM_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDM,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = FDP_id;
	readkeyprm_darray_checked(fp,no_checking,randM_FDP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = SHB_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SHB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = SHD_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SHD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
    indx = SHC_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SHC,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = SHP_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SHP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = SHR_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SHR,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = SSK_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SSK,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = SB_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = SP_id;
	readkeyprm_darray_checked(fp,no_checking,randM_SP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = REP_id;
	readkeyprm_darray_checked(fp,no_checking,randM_REP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = PIN_id;
	readkeyprm_darray_checked(fp,no_checking,randM_PIN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = WDG_id;
	readkeyprm_darray_checked(fp,no_checking,randM_WDG,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = WHB_id;
	readkeyprm_darray_checked(fp,no_checking,randM_WHB,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = WHS_id;
	readkeyprm_darray_checked(fp,no_checking,randM_WHS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = WHT_id;
	readkeyprm_darray_checked(fp,no_checking,randM_WHT,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}

	indx = CEPcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_CEP,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}

	indx = BFScat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BFS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BFFcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BFF,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BFDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BFD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BGcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BG,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BMDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BMD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BMLcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BML,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BMScat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BMS,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = PWNcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_PWN,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = ZLcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_ZL,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = BDcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_BD,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
	}
	
	indx = MAcat_id;
	readkeyprm_darray_checked(fp,no_checking,randM_MA,&sprandi,&counter,numyr);
	for(b=0; b<numyr; b++){
		bm->rand[indx][calcM_id][b] = sprandi[b];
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

