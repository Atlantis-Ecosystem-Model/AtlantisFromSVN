/*********************************************************************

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
	keyprm_verbose = verbose;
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
	int b, indx, counter;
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
	double *aaprms = d_alloc1d(bm->K_num_fishedpsp);
	double *ddprms = d_alloc1d(bm->nfzones);
	double *assessprms = d_alloc1d(bm->K_num_fished_sp);

	//double *zsi, *nsi, *llprms, *ffprms, *aaprms, *ddprms, *assessprms;
	
    /* Open the file */
    if( (fp=fopen(name,"r")) == NULL )
	quit("readMSEBoxModelParams: Can't open %s\n",name);
    
	if( verbose )
		printf("Read in rest of parameters\n");

    /* This is where the parameters are read. */
	
	/* Ecosystem and fisheries definitions
	/* Number of fishing zones */
    if( verbose )
		printf("Read in system definitions\n");
    
	counter = bm->nbox;
	readkeyprm_darray_checked(fp,0,zs,&zsi,&counter,bm->nbox);
	for(b=0; b<bm->nbox; b++){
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
	//d_free1d(ddprms);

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
	//d_free1d(llprms);

	if( verbose )
		printf("Read in vertebrate length-weight relationship parameteres\n");
    
	readkeyprm_darray_checked(fp,no_checking,li_a,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[0][b] = llprms[b];
	}
	//d_free1d(llprms);

	readkeyprm_darray_checked(fp,no_checking,li_b,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[1][b] = llprms[b];
	}
	//d_free1d(llprms);

	readkeyprm_darray_checked(fp,no_checking,li_bin,&llprms,&counter,bm->K_num_vert_sp);
	for(b=0; b<bm->K_num_vert_sp; b++){
		lwprm[2][b] = llprms[b];
	}
	//d_free1d(llprms);
	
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
	//d_free1d(ffprms);
	readkeyprm_darray_checked(fp,no_checking,q_sigma,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		qprm[indx][b] = ffprms[b];
	}
	indx++;
	//d_free1d(ffprms);
	readkeyprm_darray_checked(fp,integer_check,selcurve,&ffprms,&counter,bm->K_num_fisheries);
	for(b=0; b<bm->K_num_fisheries; b++){
		qprm[indx][b] = ffprms[b];
	}
	
	if( verbose )
		printf("Read in vertebrate fisheries availability parameters\n");
	indx = FPL_id;
	counter = bm->K_num_fishedpsp;
	readkeyprm_darray_checked(fp,proportion_check,avail_FPL,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = FPO_id;
	counter = bm->K_num_fishedpsp;
	readkeyprm_darray_checked(fp,proportion_check,avail_FPO,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = FPS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FPS,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);		
	indx = FVD_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVD,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = FVV_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVV,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FVS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVS,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FVT_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVT,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FVO_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVO,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FVB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FVB,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FBP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FBP,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FMM_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FMM,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);		
	indx = FMN_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FMN,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDD_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDD,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDS,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDB,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDC_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDC,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDO_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDO,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDE_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDE,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDF_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDF,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDM_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDM,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = FDP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_FDP,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = SHB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHB,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = SHD_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHD,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
    indx = SHC_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHC,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = SHP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHP,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = SHR_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SHR,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = SSK_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SSK,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = SB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SB,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = SP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_SP,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = REP_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_REP,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = PIN_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_PIN,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = WDG_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WDG,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = WHB_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WHB,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = WHS_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WHS,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
	}
	//d_free1d(aaprms);
	indx = WHT_id;
	readkeyprm_darray_checked(fp,proportion_check,avail_WHT,&aaprms,&counter,bm->K_num_fishedpsp);
	for(b=0; b<bm->K_num_fishedpsp; b++){
		aprm[indx][b] = aaprms[b];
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
	//d_free1d(ddprms);
	readkeyprm_darray_checked(fp,no_checking,input_DRwc,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		detrit_import[1][b] = ddprms[b];
	}
	//d_free1d(ddprms);
	readkeyprm_darray_checked(fp,no_checking,input_DLsed,&ddprms,&counter,bm->nfzones);
	for(b=0; b<bm->nfzones; b++){
		detrit_import[2][b] = ddprms[b];
	}
	//d_free1d(ddprms);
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
	readkeyprm_i(fp,"Assess_Max_Int", &bm->Assess_Max_Int);

	counter = bm->K_num_fished_sp;
	readkeyprm_darray_checked(fp,integer_check,assessflag,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][assess_flag_id] = assessprms[b];
	}
	//d_free1d(assessprms);
	readkeyprm_darray_checked(fp,no_checking,assessbootstrap,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][assess_bootstrap_id] = assessprms[b];
	}
	//d_free1d(assessprms);
	readkeyprm_darray_checked(fp,no_checking,assessnatmort,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][assess_nat_mort_id] = assessprms[b];
	}
	//d_free1d(assessprms);
	readkeyprm_darray_checked(fp,integer_check,flagprodmodel,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][flag_prod_model_id] = assessprms[b];
	}
	//d_free1d(assessprms);
	readkeyprm_darray_checked(fp,no_checking,toppcnt,&assessprms,&counter,bm->K_num_fished_sp);
	for(b=0; b<bm->K_num_fished_sp; b++){
		indx = bm->SPid[b];
		bm->SP_prms[indx][top_pcnt_id] = assessprms[b];
	}
	//d_free1d(assessprms);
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
	d_free1d(aaprms);
	d_free1d(ddprms);
	d_free1d(assessprms);
	
	if( verbose )
		printf("Parameter readin complete\n");

	/* Close the file */
    fclose(fp);
    
	return;

}

