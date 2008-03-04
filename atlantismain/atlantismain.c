/*********************************************************************

    File:           atlantismain.c
    
    Created:        21/9/2004
	
    Author:         Beth Fulton
                    CSIRO Division of Marine Resaech
    
    Purpose:        Main routine for atlantis mse box model
    
    Arguments:      See Usage() routine below for explanation
					of command line arguments

    Returns:        int - 0 if sucessful
    
    Revisions:      8/8/2004 msebm.c created from sebm.c

					11/8/2004 Time related routines move to from mseeco library

					13/8/2004 added assessment flag

					17/8/2004 added management and fisheries initialisation calls

					21/8/2004 moved creation and initialisation of arrays now
						in MSEBoxModel here from other libraries

					23/8/2004 added delete_to_halt_run check 

					19/9/2004 added initHaltFile() so required file created on
					runtime (so people don't forget they need it)

					21/9/2004 created msegenbm.c from msebm.c

					27/10/2004 Renamed FSL, FSO, FSF, FST and FSG to generic names
					so apply to other models/generic case.
					FSL -> FDC  (Ling -> Demersal_DC_Fish)
 				    FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 				    FSF -> FDB  (Flathead -> Demersal_B_Fish)
 				    FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 				    FSG -> SHB  (Gummy_Shark -> Shark_B)
					Also added the additional biological groups (prawns, other filter
					feeders, megazoobenthos, estuarine demersal fish, flat deep demersal
					fish, benthopelagics, other piscivores, penguins, skates and rays,
					reptiles and dugongs).Also added economics model calls and updated
					head of log file to match new group and fisheries names.

                    
					17/11/2004 EA Fulton
					Converted original routine definitions from
					void
					routine_name(blah,blahblah)
					int blah;
					double blahblah;
					
					to

					void routine_name(int blah, double blahblah)

					19/1/2005 EA Fulton
					Added Microphytobenthos (MB)
					
  					29/3/2005 EA Fulton
					Added bm->DIN_id so can track "stock size" of DIN. Increased
					totbiom, totfishpop, totinitpop from bm->K_num_vert_sp + K_num_prey
					entries to bm->K_num_tot_sp to allow for the DIN entry.

  					8/4/2005 EA Fulton
					Added Invert_Activities() to handle mortality, growth,
				    assimilation and waste equations in a general way.

					9/4/2005 EA Fulton
					Added 	bm->INVERT_PREYeatenGlobal, bm->NutsProdGlobal,
				    bm->NutsLostGlobal, bm->DetritusProdGlobal, bm->DetritusLostGlobal,
				    bm->NutsProd, bm->NutsLost, bm->DetritusProd, bm->DetritusLost,
				    created to simplify handling of handlgin of values spanning the
				    it_count == 1 and subsequent iterations of the adaptive timestep.

					23/4/2005 EA Fulton
					Added option for stress to be read in from the initial conditions file

					13/7/2005 Added readkeyprm_darray_checked() and extended readValue() so
					that knows what data is expected so that can check on readin for
					obvious parameter errors


*********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <crtdbg.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include "atlantisboxmodel.h"

/* Global variables */
int verbose = 0;
int fishtest = 0;
int killed = 0;
int do_biology = 0;
int do_physics = 0;
int do_assess = 0;
int do_manage = 0;
int do_economics = 0;

/* Prototypes for routines used in this file */
void    setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm);
void    set_up_vvdistrib(MSEBoxModel *bm);
void    Usage(void);
void    setkill(void);

static FILE *logfp = NULL;
static FILE *haltfp = NULL;

/* Storage for new values at each time step */
FPTYPE ***newwctr;
FPTYPE ***newsedtr;

/****************************************************************************
Main run routine
*/
int main(int argc, char *argv[])
{
    MSEBoxModel bm;
	double dtscale;
    int b, halt;
	//int rit;
    double **yp;
    double **yf;
	//double next_logrenew;  Used for case where wanted to continually refresh the log.txt file so didn't get too big to load
	char keystrname[BMSLEN];

	/** Set up heap check **
	/* Get the current state of the flag and store it in a temporary variable *
	int tmpFlag = _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG );

	/* Turn On - Check heap every time there is an allocation request *
	tmpFlag |= _CRTDBG_CHECK_ALWAYS_DF;

	/* Set the new state for the flag *
	_CrtSetDbgFlag( tmpFlag );

	/* Set up the model */
    setupMSEBoxModel(argc,argv,&bm);
	//next_logrenew = 3.0;
	//rit = 0;

#if 0
    /* Set signal to allow clean up on SIGTERM */
    signal(SIGTERM,setkill);
#endif

	/* Allocate memory for fluxes */
    yp = d_alloc2d(bm.ntracer,bm.wcnz+bm.sednz);
	yf = d_alloc2d(bm.ntracer,bm.wcnz+bm.sednz);

	/* Allocate memory for new values at each time step */
    switch( sizeof(FPTYPE) ) {
	case sizeof(float):
	    newwctr = (FPTYPE ***)f_alloc3d(bm.ntracer,bm.wcnz,bm.nbox);
	    newsedtr = (FPTYPE ***)f_alloc3d(bm.ntracer,bm.sednz,bm.nbox);
	    break;
	case sizeof(double):
	    newwctr = (FPTYPE ***)d_alloc3d(bm.ntracer,bm.wcnz,bm.nbox);
	    newsedtr = (FPTYPE ***)d_alloc3d(bm.ntracer,bm.sednz,bm.nbox);
	    break;
	default:
	    quit("main: Unknown size for FPTYPE\n");
		break;		
    }

	/* Store model start time */
    bm.tstart = bm.t;
    bm.nt = 0;

	/* First check to see if can continue run or need to come to premature stop.
	To do this check to see if can open dummy halt file in current directory */
    if( (haltfp=fopen("delete_to_halt_run","r")) == NULL ){
		printf("warning: Can't open delete_to_halt_run file so ending the run\n");
		halt = 1;
	} else {
		halt = 0;
		fclose(haltfp);
	}

    /* Loop for each time step */
    while( !killed && (bm.t<bm.tstop) && !halt) {

	if(verbose > 1)
		printf("Call checking time\n");

	/* Check the time */
	TimeCheck(&bm, bm.t, bm.dt, logfp);

	/* Print current time */
	printf("t = %.10g, hd.t = %.10g, TofY: %d\n",bm.t / 86400.0, bm.hd.t / 86400.0, bm.TofY);
	
	dtscale = bm.dt/86400.0; /* So that always output in daytime (so light has non-zero entry value) */

	if( bm.t + dtscale*bm.dt/2.0 > bm.tout ) {
		if(verbose > 0)
			printf("writing general output\n");
	    
		/* Write general data */
		writeBMphysData(bm.ncOfid,bm.ncOfdump,&bm,0);
	    writeBMTracerData(bm.ncOfid,bm.ncOfdump,&bm,0);
	    writeBMEpiData(bm.ncOfid,bm.ncOfdump,&bm,0);
	    ncsync(bm.ncOfid);
	    bm.ncOfdump++;

		/* Write summary data */
		writeBMSummaryData(bm.ncOsumfid,bm.ncOsumdump,&bm);
	    writeBMSummaryEpiData(bm.ncOsumfid,bm.ncOsumdump,&bm);
	    ncsync(bm.ncOsumfid);
	    bm.ncOsumdump++;
		
		/* Write production/consumption data */
		writeBMphysData(bm.ncOpcfid,bm.ncOpcdump,&bm,2);
	    writeBMDiagData(bm.ncOpcfid,bm.ncOpcdump,&bm,2);
	    ncsync(bm.ncOpcfid);
	    bm.ncOpcdump++;
		
		/* Increment output time */
	    while( bm.tout < bm.t + bm.dt/2.0 )
		bm.tout += bm.toutinc;
	} 

	/* Write fisheries output if necessary */
	if( bm.fishout && (bm.t + bm.dt/2.0 > bm.tfishout) ) {
		if(verbose > 0)
			printf("writing fisheries output\n");
		
		/* Write totals */
		writeBMphysData(bm.ncOfishfid,bm.ncOfishdump,&bm,1);
	    writeBMFisheriesData(bm.ncOfishfid,bm.ncOfishdump,&bm,1);
	    ncsync(bm.ncOfishfid);
		bm.ncOfishdump++;
	    
		/* Write details */
		writeBMphysData(bm.ncOdetfishfid,bm.ncOdetfishdump,&bm,3);
	    writeBMFisheriesData(bm.ncOdetfishfid,bm.ncOdetfishdump,&bm,3);
	    ncsync(bm.ncOdetfishfid);
	    bm.ncOdetfishdump++;
		refresh_FC(&bm);

		/* Increment output time */
	    while( bm.tfishout < bm.t + bm.dt/2.0 )
		bm.tfishout += bm.toutfinc;
	} 
	
	/* Copy MSEBoxModel values to new values - I can use memcpy
	* here as the arrays are allocated with my routines which
	* guarantee contiguous memory
	*/
	memcpy(newwctr[0][0],bm.wctr[0][0],
			sizeof(FPTYPE)*bm.nbox*bm.wcnz*bm.ntracer);
	memcpy(newsedtr[0][0],bm.sedtr[0][0],
			sizeof(FPTYPE)*bm.nbox*bm.sednz*bm.ntracer);

	if(verbose > 1)
		printf("Call doing assessment \n");

	/* Do assessments if required */
	if( do_assess )
		Assess_resources(&bm, logfp);

	/* Annual fisheries management decisions (TACS and seasonal closure dates) 
	- has to occur after migrations as that's when total biomasses calculated
	when using perfect knowledge managers */
	if(verbose > 1)
		printf("Annual management and economics \n");

	if( bm.TofY == 0 && bm.flagday){

		if(verbose > 1)
			printf("Call annual fisheries, management and economics related things (if appropriate)\n");

		if(bm.flag_fisheries_on){
			Annual_Fisheries_Mgmt(&bm, logfp);
			if(bm.flagecon_on)
				Annual_Economics(&bm, logfp);
			Annual_Fisheries_Reset(&bm, logfp);
		}
	}

	/* Calculate total effort */
	if(verbose > 1)
		printf("Call effort allocation and economics (if appropriate)\n");

	if( do_manage && bm.flag_fisheries_on ){
		/* Reset bimonthly effort if need be */
		if(bm.Council_needed)
			Visit_Council(&bm, logfp);

		if( bm.flagecon_on )
			Economics(&bm, logfp);
		Total_effort(&bm, logfp);

		/* To increase speed in debugging use this to provide fisheries with catches
		   while skipping biology.
		*/
		if(!do_biology){
			Catch_Skip_Biology(&bm, logfp);
		}
	}

	if( do_biology ) {
	/* Annual biological events such as spawning and migration dates set */
		if( bm.TofY == 0 && bm.flagday){

			if(verbose > 1)
				printf("Call annual biological activities");

			Annual_biology(&bm, bm.t, bm.dt, logfp);
		}
			
		if(verbose > 1)
			printf("Call migration of vertebrates\n");

	/* Do any maturity updating */
		Update_Invert_Cohorts(&bm, logfp);
		Update_Aged_Cohorts(&bm, logfp);

	/* Calculate total vertebrates for the area and perform migrations */
		if(bm.fishmove)
			Total_Verts_And_Migration(&bm, bm.dt, logfp);

		if(fishtest){
			TestFishTotal(&bm, newwctr, use_bm, "After vertebrate movement", logfp);
		}

		TotalAbundance(&bm, bm.dt, 0, logfp);

		if(verbose > 1)
			printf("Call migration of invertebrates\n");

	/* Perform invertebrate migrations */
		Invert_Migration(&bm, bm.dt, logfp);

		if(verbose > 1)
			printf("Call ecology\n");

	/* Do biological processes - step through biology for each box */
 		for(b=0; b<bm.nbox; b++) {
			int k;
			int n;
			int wcnz = bm.boxes[b].nz;

			if( bm.boxes[b].type != BOUNDARY ) {
				biology(&bm, &bm.boxes[b], bm.t, bm.dt, yp, logfp);
				for(k=0; k<wcnz; k++){
					for(n=0; n<bm.ntracer; n++){
						newwctr[b][k][n] = yp[k][n];
					}
				}
				for(k=0; k<bm.boxes[b].sm.nz; k++){
					for(n=0; n<bm.ntracer; n++){
						newsedtr[b][k][n] = yp[wcnz+k][n];
					} 
				}

				/* Check fish abundance */
				if(fishtest && bm.checkbox){
					sprintf(keystrname,"After box %d", b);
					TestFishTotal(&bm, newwctr, use_tr, keystrname, logfp);

				}
			}
		}

		Starve_Notice(&bm, logfp);
	}

	/*
	check_vals(&bm,newwctr,bm.wcnz,"water, after biology\n");
	check_vals(&bm,newsedtr,bm.sednz,"sediment, after biology\n");
	*/

	if(verbose > 1)
		printf("Call physics\n");

	/* Step physics */
	if( do_physics )
	    physics(&bm,newwctr,newsedtr, logfp);

	/*
	check_vals(&bm,newwctr,bm.wcnz,"water, after physics\n");
	check_vals(&bm,newsedtr,bm.sednz,"sediment, after physics\n");
	*/
	
	if(verbose > 1)
		printf("Call dealing with boundaries\n");
	
	/* Boundary stuff */
	boundaries(&bm,newwctr,newsedtr,logfp);

	/* Copy new values to MSEBoxModel */
	memcpy(bm.wctr[0][0],newwctr[0][0],
			sizeof(FPTYPE)*bm.nbox*bm.wcnz*bm.ntracer);
	memcpy(bm.sedtr[0][0],newsedtr[0][0],
			sizeof(FPTYPE)*bm.nbox*bm.sednz*bm.ntracer);

	/* Perform any necessary vertical geometry adjustments */
	vertgeom(&bm,logfp);

	/* Calculate updated sediment properties */
	sedprops(&bm);

	/* Update time and step number */
	bm.t += bm.dt;
	bm.nt++;

	/* Check to see if can continue run or need to come to premature stop.
	To do this check to see if can open dummy halt file in current directory */
    if( (haltfp=fopen("delete_to_halt_run","r")) == NULL ){
		printf("warning: Can't open delete_to_halt_run file so ending the run\n");
		halt = 1;
	} else
		fclose(haltfp);

	/* Uncomment this when doing big debug dumps.
	   Check to see if need to restart log file for large debug dumps
	if((bm.debug == debug_biom) && (bm.which_check == not_tracking_flux) && (bm.dayt > next_logrenew)){
		// Close the log file
		fclose(logfp);
		// Reinitialise the log file
		logfp = NULL;
		logfp = initLogFile(&bm);
		fprintf(logfp,"Reinit log file %d\n", rit);
		next_logrenew += 3.0;
		rit++;
	}
	*/

    }

    /* Write final output dump and close the ouput files */
    writeBMphysData(bm.ncOfid,bm.ncOfdump,&bm,0);
    writeBMTracerData(bm.ncOfid,bm.ncOfdump,&bm,0);
    writeBMEpiData(bm.ncOfid,bm.ncOfdump,&bm,0);
	ncclose(bm.ncOfid);
	writeBMSummaryData(bm.ncOsumfid,bm.ncOsumdump,&bm);
    writeBMSummaryEpiData(bm.ncOsumfid,bm.ncOsumdump,&bm);
	ncclose(bm.ncOsumfid);
	writeBMphysData(bm.ncOpcfid,bm.ncOpcdump,&bm,2);
	writeBMDiagData(bm.ncOpcfid,bm.ncOpcdump,&bm,2);
	ncclose(bm.ncOpcfid);
	if(bm.fishout){
		writeBMphysData(bm.ncOfishfid,bm.ncOfishdump,&bm,1);
		writeBMFisheriesData(bm.ncOfishfid,bm.ncOfishdump,&bm,1);
		ncclose(bm.ncOfishfid);
		writeBMphysData(bm.ncOdetfishfid,bm.ncOdetfishdump,&bm,3);
		writeBMFisheriesData(bm.ncOdetfishfid,bm.ncOdetfishdump,&bm,3);
		ncclose(bm.ncOdetfishfid);
	}

	/* Write out final comments to log and text files (so have summary of system state) */
	Textfile_Dump(&bm, logfp);

	/* Close the log file */
    fclose(logfp);

	logfp = 0;

	/* Shutdown model */
	modelshutdown(&bm);

    exit(0);
}

/*************************************************************************************
Basic model initialisation
*/
void setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm)
{
    int fid, fid2, fid3, fid4, fid5, b, ij, k, totname, totnz;
    long n;
    char *progname = argv[0];
	char endname[] = ".nc";
	char cabname[] = "cab.exe";
	char *pdest;

    /* Clear the box model - this assumes that it doesn't
     * already contain valid data. If so, allocated memory should
     * be freed first by whoever is calling this routine.
     */
    memset(bm, 0, sizeof(MSEBoxModel));
    bm->ncIfdump = -1;

	/* Process arguments - where specified output filename used as basis for all output netcdf file names */
    if( argc < 12 ) Usage();
    while( --argc > 0 ) {
		if( (*++argv)[0] == '-' ) {
			switch( (*argv)[1] ) {
			case 'i': 
				if( argc < 3 ) Usage();
				strncpy(bm->ncIfname,*++argv,BMSLEN);
				bm->ncIfdump = atoi(*++argv);
				argc -= 2;
				break;
			case 'o': 
				if( argc < 2 ) Usage();
				strncpy(bm->ncOfname,*++argv,BMSLEN);
				argc--;
				break;
			case 'r': 
				if( argc < 2 ) Usage();
				strncpy(bm->runprmIfname,*++argv,BMSLEN);
				argc--;
				break;
			case 'f': 
				if( argc < 2 ) Usage();
				strncpy(bm->forceIfname,*++argv,BMSLEN);
				argc--;
				break;
			case 'p':
				if( argc < 2 ) Usage();
				strncpy(bm->physprmIfname,*++argv,BMSLEN);
				argc--;
				do_physics = 1;
				break;
			case 'b':
				if( argc < 2 ) Usage();
				strncpy(bm->bioprmIfname,*++argv,BMSLEN);
				argc--;
				do_biology = 1;
				break;
			case 'h':
				if( argc < 2 ) Usage();
				strncpy(bm->fishprmIfname,*++argv,BMSLEN);
				argc--;
				do_biology = 1;
				do_manage = 1;
				break;
			case 'a':
				if( argc < 2 ) Usage();
				strncpy(bm->assessprmIfname,*++argv,BMSLEN);
				argc--;
				do_assess = 1;
				break;
			case 'e':
				if( argc < 2 ) Usage();
				strncpy(bm->econprmIfname,*++argv,BMSLEN);
				argc--;
				do_economics = 1;
				break;
			case 'c':
				if( argc < 2 ) Usage();
				strncpy(bm->cabspot, *++argv,BMSLEN);
				argc--;
				break;
			default: Usage(); break;
			}
		} else
			Usage();
    }

	/* Get core part of output netcdf filenames */
	pdest = strstr( bm->ncOfname, endname );
    totname = pdest - bm->ncOfname;
	strncpy(bm->ncOSumfname,bm->ncOfname,totname);
	sprintf(bm->startfname,"%s",bm->ncOSumfname);
	sprintf(bm->ncOSumfname,"%sTOT.nc",bm->ncOSumfname);
	strncpy(bm->ncOPCfname,bm->ncOfname,totname);
	sprintf(bm->ncOPCfname,"%sPROD.nc",bm->ncOPCfname);
	strncpy(bm->ncOFishfname,bm->ncOfname,totname);
	sprintf(bm->ncOFishfname,"%sTOTCATCH.nc",bm->ncOFishfname);
	strncpy(bm->ncODetFishfname,bm->ncOfname,totname);
	sprintf(bm->ncODetFishfname,"%sCATCH.nc",bm->ncODetFishfname);

	/* Check that all required arguments were present */
    if( !bm->ncIfname[0] || !bm->ncOfname[0] ||	!bm->runprmIfname[0] || !bm->forceIfname 
		|| !bm->fishprmIfname || !bm->assessprmIfname || !bm->econprmIfname 
		|| !bm->ncODetFishfname[0] || !bm->ncOFishfname[0] || !bm->ncOSumfname[0] 
		|| !bm->ncOPCfname[0] || bm->ncIfdump < 0 )
	Usage();
    
    /* Write arguments to parameter string */
    sprintf(bm->params,"%s -i %s %d -o %s -s %s -g %s -c %s -d %s -r %s -f %s",progname,
	    bm->ncIfname,bm->ncIfdump,bm->ncOfname,bm->ncOSumfname,bm->ncOPCfname,
		bm->ncOFishfname,bm->ncODetFishfname,bm->runprmIfname,bm->forceIfname);
    if( do_biology ) {
		char s[BMSLEN];
		sprintf(s," -b %s",bm->bioprmIfname);
		strcat(bm->params,s);
		sprintf(s," -h %s",bm->fishprmIfname);
		strcat(bm->params,s);
		if( do_assess ) {
			char sa[BMSLEN];
			sprintf(sa," -a %s",bm->assessprmIfname);
			strcat(bm->params,sa);
		}
		if( do_economics ) {
			char sa[BMSLEN];
			sprintf(sa," -e %s",bm->econprmIfname);
			strcat(bm->params,sa);
		}
	}
    if( do_physics ) {
		char s[BMSLEN];
		sprintf(s," -p %s",bm->physprmIfname);
		strcat(bm->params,s);
    }

	/* Create log file */
	if( !logfp ) 
		logfp = initLogFile(bm);

	/* Create halt file */
	initHaltFile(bm);

	/* Read the model run parameters */
    readRunParams(bm->runprmIfname,bm);

	/* Open input netCDF file */
    fid = ncopen(bm->ncIfname,NC_NOWRITE);

    /* Read the model geometry */
    ncattget(fid,NC_GLOBAL,"geometry",bm->geomIfname);
    readMSEBoxModelGeom(bm->geomIfname,bm);
    /* Echo geometry to stdout if verbose */
    if( verbose > 1 )
	writeMSEBoxModelGeom(stdout,bm);

	printf("Read info on variables\n");

    /* Read the model variable info. Physical info must be first,
     * as it reads the number of water column and sediment layers
     * from the input netCDF file
     */
    readBMphysInfo(fid,bm);
	readBMTracerInfo(fid,bm);
	readBMEpiInfo(fid,bm);
	
	/* Allocate memory for variables. Note that the casts (FPTYPE ***)
     * are only needed to supress compiler warnings. Note also that the
     * allocation routines used here have parameter ordering opposite
     * to the way that the arrays are accessed. Thus if we want a
     * 3d array X, accessed X[k][j][i] (i varies fastest), then we say
     * X = ...alloc3d(ni,nj,nk), where ni is the number of elements
     * in the i dimension etc.
     */
    switch( sizeof(FPTYPE) ) {
	case sizeof(float):
	    bm->nom_dz = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->dz = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
		bm->wctr = (FPTYPE ***)f_alloc3d(bm->ntracer,bm->wcnz,bm->nbox);
		bm->sedtr = (FPTYPE ***)f_alloc3d(bm->ntracer,bm->sednz,bm->nbox);
	    bm->epi = (FPTYPE **)f_alloc2d(bm->nepi,bm->nbox);
	    bm->vol = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->por = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->hddrain = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->hdpool = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->efluxes = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->vfluxes = (FPTYPE **)f_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
		bm->vvdistrib = (FPTYPE ****)f_alloc4d(bm->wcnz,bm->K_num_cohorts,bm->K_num_impacted_sp,bm->nbox);
	    break;
	case sizeof(double):
	    bm->nom_dz = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->dz = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
		bm->wctr = (FPTYPE ***)d_alloc3d(bm->ntracer,bm->wcnz,bm->nbox);
		bm->sedtr = (FPTYPE ***)d_alloc3d(bm->ntracer,bm->sednz,bm->nbox);
	    bm->epi = (FPTYPE **)d_alloc2d(bm->nepi,bm->nbox);
	    bm->vol = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->por = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->hddrain = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->hdpool = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->efluxes = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->vfluxes = (FPTYPE **)d_alloc2d(bm->wcnz+bm->sednz,bm->nbox);
	    bm->vvdistrib = (FPTYPE ****)d_alloc4d(bm->wcnz,bm->K_num_cohorts,bm->K_num_impacted_sp,bm->nbox);
	    break;
	default:
	    quit("setupMSEBoxModel: Unknown size for FPTYPE\n");
		break;
    }

    /* Set up pointers to data from each box */
    for(b=0; b<bm->nbox; b++) {
		int k; 
		bm->boxes[b].tr = bm->wctr[b];
		bm->boxes[b].sm.tr = bm->sedtr[b];
		bm->boxes[b].epi = bm->epi[b]; 
		bm->boxes[b].volume = bm->vol[b];
		bm->boxes[b].sm.volume = bm->vol[b]+bm->wcnz;  
		bm->boxes[b].dz = bm->dz[b];
		bm->boxes[b].sm.dz = bm->dz[b]+bm->wcnz;
		bm->boxes[b].hdsource = bm->hddrain[b];
		bm->boxes[b].sm.hdsource = bm->hddrain[b]+bm->wcnz;  
		bm->boxes[b].hdsink = bm->hdpool[b];
		bm->boxes[b].sm.hdsink = bm->hdpool[b]+bm->wcnz;  
		bm->boxes[b].eflux = bm->efluxes[b];
		bm->boxes[b].vflux = bm->vfluxes[b];
		bm->boxes[b].sm.eflux = bm->efluxes[b]+bm->wcnz;
		bm->boxes[b].sm.vflux = bm->vfluxes[b]+bm->wcnz;
		bm->boxes[b].vert_vdistrib = bm->vvdistrib[b];
		for(k=0; k<bm->wcnz; k++){
			/* Set water column porosity values to 1 */
			bm->por[b][k] = 1.0;
		}
		/* Set sediment porosity */
		k = bm->boxes[b].sm.topk;
		bm->boxes[b].sm.porosity = bm->por[b]+bm->wcnz;
	}
	totnz = bm->wcnz + bm->sednz;

    /* Read data */
    printf("Read in starting data\n");
	
	readBMphysData(fid,bm->ncIfdump,bm,logfp);  
    readBMTracerData(fid,bm->ncIfdump,bm);
    readBMEpiData(fid,bm->ncIfdump,bm);

    /* Close input netCDF file */
    ncclose(fid);

	/* Initialise vert_vdistrib */
	set_up_vvdistrib(bm);

	/* Set-up diagnostic and fisheries statistics entries */
	sprintf(bm->ncIDfname, "%s", "diagnostic_blank.nc");
	if(verbose > 1)
	    printf("Open %s\n", bm->ncIDfname);
    fid = ncopen(bm->ncIDfname,NC_NOWRITE);

	if( fid == -1 )  /* Check if blank diagnostics file present */
		quit("Can't find diagnostic_blank.nc in run directory, please put a copy there and try again\n");

    /* Read data */
    printf("Read in diagnostic place holders\n");

    readBMDiagInfo(fid,bm);	
	
	/* Close input netCDF file */
    ncclose(fid);
		
	/* Set-up diagnostic and fisheries statistics entries */
	sprintf(bm->ncIDfsname, "%s", "fstatistic_blank.nc");
	if(verbose > 1)
	    printf("Open %s\n", bm->ncIDfsname);
    fid = ncopen(bm->ncIDfsname,NC_NOWRITE);

	if( fid == -1 )  /* Check if blank diagnostics file present */
		quit("Can't find fstatistic_blank.nc in run directory, please put a copy there and try again\n");

    /* Read data */
    printf("Read in fisheries statistic place holders\n");
	
	readBMFisheriesInfo(fid,bm);
	
	/* Close input netCDF file */
    ncclose(fid);

	/* Initialise diagnostics and statistics *
	printf("About to initialise\n");
    printf("Initialised\n");
	*/

	/* Set output start time */
    bm->tout = bm->toutstart;
	bm->tfishout = bm->toutstart;

	/* Set starting conditions */
	bm->dayt = 0.0;
    bm->predayt = -1.0;
	bm->current_box = 0;
	bm->current_layer = 0;	

	/* Test to see if can open output files */
	    /* Open the general tracer output file */
	printf("Create general output file\n");
    ncopts = 0;
    fid = ncopen(bm->ncOfname,NC_WRITE);
    if( fid == -1 ) {
		/* File doesn't exist so will have to create it later */
    } else if(!bm->flagreusefile){
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOfname);
	}
    
	/* Open the fisheries output file */
	if(bm->fishout){
		printf("Create fisheries output file\n");
		
		/* Overall fisheries data */
		ncopts = 0;
		fid2 = ncopen(bm->ncOFishfname,NC_WRITE);
		if( fid2 == -1) {
			/* File doesn't exist so will have to create it later */
		} else if(!bm->flagreusefile){
			/* File does exist and don't want to replace or re-use it */
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOFishfname);
		}

		/* Detailed fisheries output file */
		ncopts = 0;
		fid5 = ncopen(bm->ncODetFishfname,NC_WRITE);
		if( fid5 == -1) {
			/* File doesn't exist so will have to create it later */
		} else if(!bm->flagreusefile){
			/* File does exist and don't want to replace or re-use it */
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncODetFishfname);
		}
	}

	/* Open the summary output file */
	printf("Create summary output file\n");
	ncopts = 0;
	fid3 = ncopen(bm->ncOSumfname,NC_WRITE);
	if( fid3 == -1) {
		/* File doesn't exist so will have to create it later */
	} else if(!bm->flagreusefile){
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOSumfname);
	}
	
    /* Open the growth/consumption output file */
	printf("Create growth and consumption output file\n");
	ncopts = 0;
	fid4 = ncopen(bm->ncOPCfname,NC_WRITE);
	if( fid4 == -1) {
		/* File doesn't exist so will have to create it later */
	} else if(!bm->flagreusefile){
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOPCfname);
	}
	
    /* Initialise the hydrodynamic inputs - this must be done before
     * the source/sink inputs so that the hydrodynamic time units are known
     */
    printf("Initialise hydrodynamics\n");
    hydro_init(bm);

    /* Read the water and tracer source/sink data */
    sourcesink_init(bm);

    /** Initialise the temperature and salinity inputs **/
    printf("Initialise temperature and salinity forcing\n");

	/* Create checking array */
	bm->checkedalready = (int **)i_alloc2d(totnz, bm->nbox);
	for(b=0; b<bm->nbox; b++){
		for(k=0; k<totnz; k++){
			bm->checkedalready[b][k] = 0;
		}
	}
    tempsalt_init(bm);

	printf("Initialise physics\n");
	/* Initialise the physics */
	bm->HowFar = 0;
	bm->QofY = 0;

    if( do_physics ){
		initPhysics(bm);

		dvol = (double **)d_alloc2d(bm->wcnz,bm->nbox);
	    dtr = (double ***)d_alloc3d(bm->ntracer,bm->wcnz,bm->nbox);

		/* Set transport arrays for tracer and volume changes to zero */
	
		for(b=0; b<bm->nbox; b++){
			for(k=0; k<bm->wcnz; k++){
				dvol[b][k] = 0.0;
				for(ij=0; ij<bm->ntracer; ij++){
					dtr[b][k][ij] = 0.0;
				}
			}
		}
	}

	/* Read the bottom stress data, hydrodynamic time units, from timeseries unless supplied
		initial conditons file */
	if(!bm->supplied_stress){
	    if(bm->resuspension)
			read_bm_ts(bm,"BottomStress",&bm->stress,bm->hd.t_units,"nxsbs","1",&bm->stress_id,quit);
		else
			read_bm_ts(bm,"BottomStress",&bm->stress,bm->hd.t_units,"nxsbs","1",&bm->stress_id,warn);
	}
	bm->first_box = -1;
	bm->last_box = -1;
	for(b=0; b<bm->nbox; b++){
		/* Store initial stress values if not already loaded */

		if(!bm->supplied_stress){
			/* FIX - if not supplied in initial conditons file then 
			need to have it so that if stress file is there than
			read in otherwise set to zero  i.e. need to base it on
			outcome of above call. */
    
			if(bm->resuspension)
				bm->boxes[b].stress = tsEvalXY(bm->stress,bm->stress_id,bm->hd.t,bm->boxes[b].inside.x,bm->boxes[b].inside.y);
			else
				bm->boxes[b].stress = 0.0;
		} 

		/* Get box id number for first non-boundasry box of the model */
		if((bm->boxes[b].type != BOUNDARY) && (bm->first_box < 0)){
			bm->first_box = b;
			bm->top_layer = bm->boxes[b].nz - 1;
		}

		if((bm->boxes[b].type != BOUNDARY) && (b > bm->last_box)){
			bm->last_box = b;
		}

	}
	
	/* Initialise remaining BoxModel arrays */
	AllocateArrayMemory(bm);

	/* Initialise year (set -1 here so update to 0 by first Annual_Fisheries_Mgmt) */
	bm->thisyear = -1;

	/* Initialise the biology */
    if( do_biology ){
		initBiology(bm, logfp);
		
		/* Initialise management model */
		initManage(bm, logfp);
		if(bm->need_pops)
			initPopulations(bm, logfp);		
		if(do_manage){
			/* Determine distance from fishing sites to ports */
			Distance_to_Port(bm);
		}

		if( do_assess ){
		/* Initialise assessment model */
			initAssess(bm, logfp);
		}

		if( do_economics ){
		/* Initialise economics model */
			initEconomic(bm, logfp);
		}
	}

	/* Open the general tracer output file */
	printf("Create general output file\n");
    ncopts = 0;
    if( fid == -1 ) {
		/* Create file */
		fid = createBMDataFile(bm->ncOfname,bm,0);
		bm->ncOfdump = 0;
    } else if(bm->flagreusefile == 2){
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid);
		fid = createBMDataFile(bm->ncOfname,bm,0);
		bm->ncOfdump = 0;
	} else if (bm->flagreusefile == 1){
		/* File does exist - check dimension lengths */
		ncopts = NC_VERBOSE;
			ncdiminq(fid,ncdimid(fid,"b"),NULL,&n);
		if( n != bm->nbox )
			quit("setupMSEBoxModel: general output file has wrong number of boxes\n");
			ncdiminq(fid,ncdimid(fid,"z"),NULL,&n);
		if( n != bm->wcnz + bm->sednz )
			quit("setupMSEBoxModel: general output file has wrong total number of layers\n");
		/* Check all variables are present */
		for(n=0; n<bm->ntracer; n++){
			if(!bm->tinfo[n].dtype){
				if( (ncvarid(fid,bm->tinfo[n].name) < 0) )
				quit("setupMSEBoxModel: general output file doesn't have %s\n",bm->tinfo[n].name);
			}
		}
		for(n=0; n<bm->nepi; n++) {
			if(!bm->einfo[n].dtype){
				if( ncvarid(fid,bm->einfo[n].name) < 0 )
				quit("setupMSEBoxModel: general output file doesn't have %s\n",bm->einfo[n].name);
			}
		}

		/* Find out highest dump so far */
		ncdiminq(fid,ncdimid(fid,"t"),NULL,&n);
		bm->ncOfdump = n;
	} else {
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOfname);
	}
    bm->ncOfid = fid;
    
	/* Open the fisheries output files */
	if(bm->fishout){
		printf("Create fisheries output file\n");
		
		/* Overall fisheries output file */
		ncopts = 0;
		if( fid2 == -1 ) {
			fid2 = createBMDataFile(bm->ncOFishfname,bm,1);
			bm->ncOfishdump = 0;
		} else if(bm->flagreusefile == 2){
			/* Create file anew */
			ncopts = NC_CLOBBER;
			ncclose(fid2);
			fid2 = createBMDataFile(bm->ncOFishfname,bm,1);
			bm->ncOfishdump = 0;
		} else if(bm->flagreusefile == 1){
			/* File does exist - check dimension lengths */
			ncopts = NC_VERBOSE;
			ncdiminq(fid2,ncdimid(fid2,"b"),NULL,&n);
			if( n != bm->nbox )
				quit("setupMSEBoxModel: fisheries output file has wrong number of boxes\n");
			/* Check all variables are present */
			for(n=0; n<bm->nfstat; n++){
				if(bm->finfo[n].dtype == 1){
					if( ncvarid(fid2,bm->finfo[n].name) < 0 )
					quit("setupMSEBoxModel: fisheries output file doesn't have %s\n",bm->finfo[n].name);
				}
			}

			/* Find out highest dump so far */
			ncdiminq(fid2,ncdimid(fid2,"t"),NULL,&n);
			bm->ncOfishdump = n;
		} else {
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOFishfname);
		}
		bm->ncOfishfid = fid2;
		ncopts = NC_VERBOSE | NC_FATAL;

		/* Detailed fisheries output file */
		ncopts = 0;
		if( fid5 == -1 ) {
			fid5 = createBMDataFile(bm->ncODetFishfname,bm,3);
			bm->ncOdetfishdump = 0;
		} else if(bm->flagreusefile == 2){
			/* Create file anew */
			ncopts = NC_CLOBBER;
			ncclose(fid5);
			fid5 = createBMDataFile(bm->ncODetFishfname,bm,3);
			bm->ncOdetfishdump = 0;
		} else if(bm->flagreusefile == 1){
			/* File does exist - check dimension lengths */
			ncopts = NC_VERBOSE;
			ncdiminq(fid5,ncdimid(fid5,"b"),NULL,&n);
			if( n != bm->nbox )
				quit("setupMSEBoxModel: detailed fisheries output file has wrong number of boxes\n");
			/* Check all variables are present */
			for(n=0; n<bm->nfstat; n++){
				if(bm->finfo[n].dtype == 3){
					if( ncvarid(fid5,bm->finfo[n].name) < 0 )
					quit("setupMSEBoxModel: detailed fisheries output file doesn't have %s\n",bm->finfo[n].name);
				}
			}
			/* Find out highest dump so far */
			ncdiminq(fid5,ncdimid(fid5,"t"),NULL,&n);
			bm->ncOdetfishdump = n;
		} else {
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncODetFishfname);
		}
		bm->ncOdetfishfid = fid5;
		ncopts = NC_VERBOSE | NC_FATAL;
	}

	/* Open the summary output file */
	printf("Create summary output file\n");
	ncopts = 0;
	if( fid3 == -1 ) {
		fid3 = createBMSummaryDataFile(bm->ncOSumfname,bm);
		bm->ncOsumdump = 0;
	} else if(bm->flagreusefile == 2){
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid3);
		fid3 = createBMSummaryDataFile(bm->ncOSumfname,bm);
		bm->ncOsumdump = 0;
	} else if(bm->flagreusefile){
		/* File does exist - check dimension lengths */
		ncopts = NC_VERBOSE;
		ncdiminq(fid3,ncdimid(fid3,"b"),NULL,&n);
		if( n != bm->nbox )
			quit("setupMSEBoxModel: summary output file has wrong number of boxes\n");
			
		/* Check all variables are present */
		for(n=0; n<bm->ntracer; n++){
			if(bm->tinfo[n].sumtype){
				if( ncvarid(fid3,bm->tinfo[n].name) < 0 )
				quit("setupMSEBoxModel: summary output file doesn't have %s\n",bm->tinfo[n].name);
			}
		}
		for(n=0; n<bm->nepi; n++){
			if(bm->einfo[n].sumtype){
				if( ncvarid(fid3,bm->einfo[n].name) < 0 )
				quit("setupMSEBoxModel: summary output file doesn't have %s\n",bm->einfo[n].name);
			}
		}

		/* Find out highest dump so far */
		ncdiminq(fid3,ncdimid(fid3,"t"),NULL,&n);
		bm->ncOsumdump = n;
	} else {
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOSumfname);
	}
	bm->ncOsumfid = fid3;
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Open the growth/consumption tracer output file */
	printf("Create growth and consumption output file\n");
    ncopts = 0;
    if( fid4 == -1 ) {
		/* Create file */
		fid4 = createBMDataFile(bm->ncOPCfname,bm,2);
		bm->ncOpcdump = 0;
    } else if(bm->flagreusefile == 2){
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid4);
		fid4 = createBMDataFile(bm->ncOPCfname,bm,2);
		bm->ncOpcdump = 0;
	} else if (bm->flagreusefile == 1){
		/* File does exist - check dimension lengths */
		ncopts = NC_VERBOSE;
			ncdiminq(fid4,ncdimid(fid4,"b"),NULL,&n);
		if( n != bm->nbox )
			quit("setupMSEBoxModel: growth and consumption output file has wrong number of boxes\n");
			ncdiminq(fid4,ncdimid(fid4,"z"),NULL,&n);
		if( n != bm->wcnz + bm->sednz )
			quit("setupMSEBoxModel: growth and consumption output file has wrong total number of layers\n");
		/* Check all variables are present */
		for(n=0; n<bm->ntracer; n++){
			if(bm->tinfo[n].dtype == 2){
				if( (ncvarid(fid4,bm->tinfo[n].name) < 0) )
				quit("setupMSEBoxModel: general output file doesn't have %s\n",bm->tinfo[n].name);
			}
		}
		for(n=0; n<bm->nepi; n++) {
			if(bm->einfo[n].dtype == 2){
				if( ncvarid(fid4,bm->einfo[n].name) < 0 )
				quit("setupMSEBoxModel: general output file doesn't have %s\n",bm->einfo[n].name);
			}
		}

		/* Find out highest dump so far */
		ncdiminq(fid4,ncdimid(fid4,"t"),NULL,&n);
		bm->ncOpcdump = n;
	} else {
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOPCfname);
	}
    bm->ncOpcfid = fid4;
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Check for cryptic biomass */
	boundary_check(bm, logfp);

	/* Now everything initialised if you skip biology set do_biology and do_physics == 0 */
	if(bm->flag_skip_biol){
		do_biology = 0;
		do_physics = 0;
	}

	return;
}

/* Routine to initialise vert_vdistrib box properties ****************************************************/
void set_up_vvdistrib(MSEBoxModel *bm)
{
	int b, k, sp, ij;

	/* Initialise vert_vdistrib */
    for(b=0; b<bm->nbox; b++) {
		for(k=0; k<bm->wcnz; k++){
			/* Set water column porosity values to 1 */
			/* Vertebrate distribution */
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				for(ij=0; ij<bm->K_num_cohorts; ij++){
					if(bm->boxes[b].type != BOUNDARY){
						bm->boxes[b].vert_vdistrib[sp][ij][k] = 1 / bm->boxes[b].nz;
					} else {
						bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
					}
				}
			}
			/* Invertebrate distribution - for those groups that are fished */
			for(sp=bm->K_num_vert_sp; sp<bm->K_num_impacted_sp; sp++){
				if((sp == CEPguild_id) || (sp == PWNguild_id) || (sp == ZLguild_id) || (sp == ZGguild_id)){
					for(ij=0; ij<K_num_invageclass; ij++){
						if(bm->boxes[b].type != BOUNDARY){
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1 / bm->boxes[b].nz;
						} else {
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
						}
					}
					for(ij=K_num_invageclass; ij<bm->K_num_cohorts; ij++){
						bm->boxes[b].vert_vdistrib[sp][ij][k] = 0;
					}
				} else {
					for(ij=0; ij<K_num_invageclass; ij++){
						/* Put everything else in bottom of the water column as sediment associated */
						if(!k)
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
						else
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 0.0;
					}
					for(ij=K_num_invageclass; ij<bm->K_num_cohorts; ij++){
						bm->boxes[b].vert_vdistrib[sp][ij][k] = 0;
					}
				}
			}
		}
	}

	return;
}

/* Routine to initialise box model arrays ****************************************************************/
void AllocateArrayMemory(MSEBoxModel *bm)
{
	int  sp, pred, prey, i, b, k, nyr, nid, ij, totout, totfluxout, nreg;

	/* First those for the biological parts of the model structure */
	bm->SP_prms = (double **)d_alloc2d(tot_prms,bm->K_num_tot_sp);

	bm->pSPeat = (double **)d_alloc2d(bm->K_num_tot_sp,bm->K_num_tot_sp);
	bm->pSPageeat = (double ***)d_alloc3d(Not_age_specific_id,bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->pSPFCeat = (double ****)d_alloc4d(2,2,bm->K_num_tot_sp,bm->K_num_tot_sp);
	bm->pSPVERTeat = (double ****)d_alloc4d(2,2,bm->K_num_tot_sp,bm->K_num_tot_sp);
	bm->pFLEET = (double **)d_alloc2d(bm->K_num_fisheries,bm->K_num_tot_sp);
	
	bm->distribVERT = (double ****)d_alloc4d(bm->K_num_vert_sp, 2, 4, bm->nbox);
	bm->distribINVERT = (double ***)d_alloc3d(bm->K_num_invmig, 4, bm->nbox);
	bm->INVERT_PREYeaten = (double *)d_alloc1d(nprey_id);
	bm->INVERT_PREYeatenGlobal = (double **)d_alloc2d(nprey_id,nlevel_id);
	bm->VERT_PREYeaten = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->FSPB = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->C_spVERT = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->mum_spVERT = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->mS = (double ***)d_alloc3d(2,4,bm->K_num_vert_sp);
	bm->recruit_hdistrib = (double **)d_alloc2d(bm->K_num_vert_sp,bm->nbox);
	bm->refuge_status = (double ***)d_alloc3d(2,bm->nbox,bm->K_num_vert_sp);
	
	bm->NutsProd = (double **)d_alloc2d(K_num_global_nonliving,epi_id);
	bm->NutsProdGlobal = (double ***)d_alloc3d(K_num_global_nonliving,epi_id,nlevel_id);
	bm->NutsLost = (double **)d_alloc2d(K_num_global_nonliving,epi_id);
	bm->NutsLostGlobal = (double ***)d_alloc3d(K_num_global_nonliving,epi_id,nlevel_id);
	bm->DetritusProd = (double **)d_alloc2d(K_num_global_nonliving,epi_id);
	bm->DetritusProdGlobal = (double ***)d_alloc3d(K_num_global_nonliving,epi_id,nlevel_id);
	bm->DetritusLost = (double **)d_alloc2d(K_num_global_nonliving,epi_id);
	bm->DetritusLostGlobal = (double ***)d_alloc3d(K_num_global_nonliving,epi_id,nlevel_id);
			
	bm->HABITATlike = (int ***)i_alloc3d(bm->K_num_cover_types,2,bm->K_num_tot_sp);
	bm->stock_struct = (int **)i_alloc2d(bm->K_num_vert_sp,bm->nbox);
	bm->v_stock_struct = (int **)i_alloc2d(bm->K_num_vert_sp,bm->wcnz);

	prey = bm->K_num_vert_sp + bm->K_num_tot_sp;
	bm->SPnid2guild = (int *)i_alloc1d(prey);
	bm->SPmove2guild = (int *)i_alloc1d(K_num_inv_move);

	bm->coveramt = (double **)d_alloc2d(bm->nbox, bm->K_num_cover_types);
	
	bm->totinitpop = (double *)d_alloc1d(bm->K_num_tot_sp+1);  // The +1 is for DIN
	bm->totfishpop = (double *)d_alloc1d(bm->K_num_tot_sp+1);  // The +1 is for DIN

	bm->PREYid = (int *)i_alloc1d(K_num_prey);
	
	/* Initialise MSEBoxModel arrays */

	for(b=0; b<K_num_inv_move; b++)
		bm->SPmove2guild[b] = 0;

	for(b=0; b<bm->nbox; b++){
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			bm->recruit_hdistrib[b][sp] = 0.0;
		}
	}
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		for(b=0; b<tot_prms; b++){
			bm->SP_prms[sp][b] = 0.0;
		}
		for(b=0; b<bm->K_num_tot_sp; b++){
			bm->pSPeat[sp][b] = 0.0;
			for(pred=0; pred<2; pred++){
				for(prey=0; prey<2; prey++){
					bm->pSPVERTeat[sp][b][pred][prey] = 0.0;
					bm->pSPFCeat[sp][b][pred][prey] = 0.0;
				}
			}
		}
		for(b=0; b<bm->K_num_fisheries; b++){
			bm->pFLEET[sp][b] = 0.0;
		}	
		for(pred=0; pred<2; pred++){
			for(b=0; b<bm->K_num_cover_types; b++){
				bm->HABITATlike[sp][pred][b] = 0;
			}
		}
	}

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(b=0; b<bm->nbox; b++){
			bm->stock_struct[b][sp] = 0;
		}
		for(b=0; b<bm->wcnz; b++){
			bm->v_stock_struct[b][sp] = 0;
		}
		for(i=0; i<2; i++){
			for(b=0; b<4; b++){
				for(k=0; k<bm->nbox; k++){
					bm->distribVERT[k][b][i][sp] = 0;
				}
			}
		}
	}

	for(sp=0; sp<bm->K_num_invmig; sp++){
		for(b=0; b<4; b++){
			for(i=0; i<bm->nbox; i++){
				bm->distribINVERT[i][b][sp] = 0;
			}
		}
	}

	for(sp=0; sp<K_num_global_nonliving; sp++){
		for(b=0;b<epi_id; b++){
			bm->NutsProd[b][sp] = 0.0;
			bm->NutsLost[b][sp] = 0.0;
			bm->DetritusProd[b][sp] = 0.0;
			bm->DetritusLost[b][sp] = 0.0;
			for(i=0; i<nlevel_id; i++){			
				bm->NutsProdGlobal[i][b][sp] = 0.0;
				bm->NutsLostGlobal[i][b][sp] = 0.0;
				bm->DetritusProdGlobal[i][b][sp] = 0.0;
				bm->DetritusLostGlobal[i][b][sp] = 0.0;
			}
		}
	}

	for(sp=0; sp<bm->K_num_tot_sp+1; sp++){		// The +1 is for DIN
		bm->totinitpop[sp] = 0;
		bm->totfishpop[sp] = 0;
	}

	for(sp=0; sp<bm->K_num_vert_sp+bm->K_num_tot_sp; sp++)
		bm->SPnid2guild[sp] = 0;

	for(sp=0; sp<K_num_prey; sp++)
		bm->INVERT_PREYeaten[sp] = 0.0;

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(b=0; b<bm->K_num_cohorts; b++){
			bm->VERT_PREYeaten[sp][b] = 0.0;
			bm->C_spVERT[sp][b] = 0.0;
			bm->mum_spVERT[sp][b] = 0.0;
			bm->FSPB[sp][b] = 0.0;
		}
		for(b=0; b<4; b++){
			for(i=0; i<2; i++){ 
				bm->mS[sp][b][i] = 0.0;
			}
		}
		for(b=0; b<bm->nbox; b++){
			for(i=0; i<2; i++){
				bm->refuge_status[sp][b][i] = 1.0;
			}
		}
		for(i=0; i<4; i++){
			for(k=0; k<2; k++){
				bm->mS[sp][i][k] = 0;
			}
		}
	}

	for(i=0; i<bm->K_num_cover_types; i++){
		for(b=0; b<bm->nbox; b++){	
			bm->coveramt[i][b] = 0;
		}
	}

	for(i=0; i<K_num_prey; i++){
		bm->PREYid[i] = -1;
	}
		
	/* Set up group and fisheries name arrays - the 15 is the length of the string and would
	need to be increased if the fisheries or group code ids increased in size */
	bm->spNAME =  (char **)c_alloc2d(15, bm->K_num_tot_sp+1);	// The +1 is for DIN
	bm->fisheryNAME =  (char **)c_alloc2d(15, bm->K_num_fisheries);

	setspNameID(bm);
	setfisheryNameID(bm);

	/* Overall fishery parameter arrays - values are passed to these directly 
	during parameter readin so can't be set further down with all the other
	arrays (whose size is dependent on parameters, so can't do those until
	after the parameter read */
	/* Fishery specific parameters */
	bm->FISHERYprms = (double **)d_alloc2d(tot_fisheries_prms, bm->K_num_fisheries);
	/* Species specific fishery parameters */
	bm->SP_FISHERYprms = (double ***)d_alloc3d(tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp);

	/* Set up arrays for fisheries processes and parameters. */
	if(bm->K_num_reg > bm->K_num_stocks_per_sp)
		nreg = bm->K_num_reg;
	else
		nreg = bm->K_num_stocks_per_sp;

	nid = DiscardsAtAge_result_id+1;
	bm->estBo = 0;						// Set this way here so read in correctly in readModelFCParameter(), which needs zeroed pointed to allocate correctly
	bm->FishingResults = (double **)d_alloc2d(nid,bm->K_num_fisheries);
	bm->FCcaught = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->FCdiscard = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->FCcaughttemp = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fisheries,bm->K_num_vert_sp);
	bm->FCcocatch = (double **)d_alloc2d(bm->K_num_impacted_sp,bm->K_num_impacted_sp);
	bm->FCtsCarryOver = (double ***)d_alloc3d(bm->K_num_impacted_sp, 2, bm->nbox+1+bm->K_num_stocks_per_sp);

	bm->calcMnum = (double **)d_alloc2d(2, bm->K_num_vert_sp);
	bm->calcFnum = (double **)d_alloc2d(2, bm->K_num_vert_sp);
	bm->calcNstart = (double **)d_alloc2d(2, bm->K_num_vert_sp);
	bm->Catch = (double ****)d_alloc4d(bm->wcnz, bm->K_num_fisheries, bm->K_num_impacted_sp, bm->nbox);
	bm->CumCatch = (double ****)d_alloc4d(bm->wcnz, bm->nbox, bm->K_num_fisheries, bm->K_num_impacted_sp);
	bm->CumDiscards = (double ***)d_alloc3d(bm->nbox, bm->K_num_fisheries, bm->K_num_impacted_sp);
	bm->CumEffort = (double **)d_alloc2d(bm->nbox, bm->K_num_fisheries);
	bm->CatchTS_agedistrib = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries);
	bm->CatchTS_agedistribOrig = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries);
	bm->DiscardTS_agedistrib = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries);
	bm->DiscardTS_agedistribOrig = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries);
	bm->Discards = (double ***)d_alloc3d(bm->K_num_fisheries, bm->K_num_impacted_sp, bm->nbox);
	bm->Effort = (double **)d_alloc2d(bm->K_num_fisheries, bm->nbox);
	bm->Effort_hdistrib = (double ***)d_alloc3d(K_num_effort_entries, bm->K_num_fisheries, bm->nbox);		// 12 months + one entry for today_effort and one entry for calc_effort
	bm->estinitpop = (double *)d_alloc1d(bm->K_num_tot_sp);
	bm->FC_HABITATlike = (int **)i_alloc2d(bm->K_num_cover_types, bm->K_num_fisheries);
	bm->Fisheries_Indices = (int **)i_alloc2d(tot_target_id+2, bm->K_num_impacted_sp);
	bm->FisheriesID = (int **)i_alloc2d(bm->K_num_fisheries, bm->K_num_impacted_sp); 
	bm->FISHERYtarget = (int **)i_alloc2d(bm->K_num_fished_sp, bm->K_num_fisheries);
	bm->OldCumEffort = (double **)d_alloc2d(bm->nbox, bm->K_num_fisheries);
	bm->OldEffort = (double **)d_alloc2d(bm->K_num_fisheries, bm->nbox);
	bm->Port_Fishery = (int **)i_alloc2d(bm->K_num_ports, bm->K_num_fisheries);
	bm->Port_info = (double **)d_alloc2d(K_num_port_prm, bm->K_num_ports);
	bm->Port_distance = (double **)d_alloc2d(bm->nbox, bm->K_num_ports);
	bm->RecCatch = (double **)d_alloc2d(bm->K_num_impacted_sp, bm->nbox);
	bm->RegionalData = (double ***)d_alloc3d(2,nreg,bm->K_num_impacted_sp);
	bm->SizeCatch = (double ****)d_alloc4d(bm->nbox, bm->K_num_fisheries, bm->K_num_cohorts, bm->K_num_vert_sp);
	bm->SizeDiscard = (double ****)d_alloc4d(bm->nbox, bm->K_num_fisheries, bm->K_num_cohorts, bm->K_num_vert_sp);
	bm->targetspbiom = (double **)d_alloc2d(bm->nbox, bm->K_num_impacted_sp);
	bm->TAC_trigger = (double **)d_alloc2d(3, bm->K_num_fisheries);
	bm->TempCPUE = (double **)d_alloc2d(bm->K_num_fisheries, bm->nbox);
	bm->totcatch = (double *)d_alloc1d(bm->K_num_fished_sp);
	bm->totCPUE = (double *)d_alloc1d(bm->K_num_fisheries);
	bm->totdiscards = (double *)d_alloc1d(bm->K_num_impacted_sp);
	bm->totNewEffort = (double *)d_alloc1d(bm->K_num_fisheries);
	bm->TotOldCumEffort = (double *)d_alloc1d(bm->K_num_fisheries);
	bm->totOldEffort = (double *)d_alloc1d(bm->K_num_fisheries);

	bm->tscatchid = (int *)i_alloc1d(bm->K_num_fished_sp);
	bm->tsdiscardid = (int *)i_alloc1d(bm->K_num_fished_sp);
	bm->tseffortid = (int *)i_alloc1d(bm->K_num_fisheries);
	bm->tseconid = (int *)i_alloc1d(bm->K_num_fished_sp);
	bm->tsMPAid = (int *)i_alloc1d(bm->K_num_fisheries);
	bm->pSPcheck = (int **)i_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);

	/* Initialise fishery parameter arrays */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(i=0; i<2; i++){
			bm->calcMnum[sp][i] = 0;
			bm->calcFnum[sp][i] = 0;
			bm->calcNstart[sp][i] = 0;
		}
	}

	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		bm->estinitpop[sp] = 0;
	}
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(i=0; i<bm->K_num_cohorts; i++){
			bm->pSPcheck[sp][i] = 0;
		}
	}

	for(b=0; b<bm->K_num_fisheries; b++){
		bm->TotOldCumEffort[b] = 0;
		for(sp=0; sp<tot_fisheries_prms; sp++){
			bm->FISHERYprms[b][sp] = 0.0;
		}
		for(i=0; i<bm->K_num_cover_types; i++){
			bm->FC_HABITATlike[b][i] = 0;
		}
		bm->totNewEffort[b] = 0;
		bm->totOldEffort[b] = 0;
		bm->totCPUE[b] = 0;
		for(i=0; i<bm->K_num_impacted_sp; i++){
			bm->FisheriesID[i][b] = No_such_fishery_id;
		}
		for(i=0; i<2; i++){
			bm->TAC_trigger[b][i] = 0;
		}
		bm->TAC_trigger[b][triggered_scalar_id] = 1.0;
		for(i=0; i<bm->K_num_fished_sp; i++){
			for(sp=0; sp<bm->K_num_cohorts; sp++){
				bm->CatchTS_agedistrib[b][i][sp] = 0;
				bm->DiscardTS_agedistrib[b][i][sp] = 0;
			}
		}
		for(sp=0; sp<bm->nbox; sp++){
			for(i=0; i<K_num_effort_entries; i++){
				bm->Effort_hdistrib[sp][b][i] = 0;
			}
			bm->TempCPUE[sp][b] = 0;
		}
	}

	for(b=0; b<bm->K_num_fisheries; b++){
		for(i=0; i<DiscardsAtAge_result_id+1; i++){
			bm->FishingResults[b][i] = 0;
		}
	}
	
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		for(i=0; i<bm->K_num_fisheries; i++){
			for(b=0; b<tot_sp_specif_fishing_prms; b++){
				bm->SP_FISHERYprms[sp][i][b] = 0.0;
			}
		}
	}

	for(i=0; i<bm->K_num_impacted_sp; i++){
		for(b=0; b<bm->nbox; b++){
			bm->targetspbiom[i][b] = 0;
		}
	}
	for(i=0; i<bm->K_num_fished_sp; i++){
		bm->totcatch[i] = 0;
		bm->tscatchid[i] = 0;
		bm->tsdiscardid[i] = 0;
		for(b=0; b<bm->K_num_fisheries; b++){
			bm->FISHERYtarget[b][i] = 0;
		}
	}

	for(b=0; b<bm->K_num_impacted_sp; b++){
		for(sp=0; sp<bm->K_num_fisheries; sp++){
			for(i=0; i<bm->nbox; i++){
				for(ij=0; ij<bm->wcnz; ij++){
					bm->Catch[i][b][sp][ij] = 0;
					bm->CumCatch[b][sp][i][ij] = 0;
				}
			}
		}
		for(i=0; i<tot_target_id; i++){
			bm->Fisheries_Indices[b][i] = No_such_fishery_id;
		}
		bm->Fisheries_Indices[b][tot_target_id] = 0;
		bm->Fisheries_Indices[b][max_num_fc_id] = 1;
	}

	for(b=0; b<bm->nbox; b++){
		for(sp=0; sp<bm->K_num_fisheries; sp++){
			bm->Effort[b][sp] = 0;
			bm->OldEffort[b][sp] = 0;
			bm->CumEffort[sp][b] = 0;
			bm->OldCumEffort[sp][b] = 0;
			for(i=0; i<bm->K_num_cohorts; i++){
				for(k=0; k<bm->K_num_vert_sp; k++){
					bm->SizeCatch[k][i][sp][b] = 0;
					bm->SizeDiscard[k][i][sp][b] = 0;
				}
			}
		}
	}
	
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		for(i=0; i<bm->K_num_fisheries; i++){
			for(b=0; b<bm->nbox; b++){
				bm->Discards[b][sp][i] = 0;
				bm->CumDiscards[sp][i][b] = 0;
			}
		}
		bm->totdiscards[sp] = 0;
		for(b=0; b<nreg; b++){
			for(i=0; i<2; i++){
				bm->RegionalData[i][b][sp] = 1.0;
			}
		}
		for(b=0; b<bm->nbox+1+bm->K_num_stocks_per_sp; b++){
			for(i=0; i<2; i++){
				bm->FCtsCarryOver[b][i][sp] = 0.0;
			}
		}
		for(b=0; b<bm->K_num_impacted_sp; b++){
			bm->FCcocatch[sp][b] = 0;
		}
	}

	for(b=0; b<bm->K_num_ports; b++){
		for(i=0; i<bm->nbox; i++){
			bm->Port_distance[b][i] = 0.0;
		}	
		for(i=0; i<K_num_port_prm; i++){
			bm->Port_info[b][i] = 0.0;
		}
		for(i=0; i<bm->K_num_fisheries; i++){
			bm->Port_Fishery[i][b] = 0;
		}
	}

	/* Set-up market arrays */
	bm->MARKETprms = (double ***)d_alloc3d(K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets);
	bm->MARKETmonth = (double ***)d_alloc3d(12,bm->K_num_fished_sp,bm->K_num_markets);

	for(b=0; b<bm->K_num_markets; b++){
		for(sp=0; sp<bm->K_num_fished_sp; sp++){
			for(i=0; i<K_num_market_prm; i++){
				bm->MARKETprms[b][sp][i] = 0;
			}
			for(i=0; i<12; i++){
				bm->MARKETmonth[b][sp][i] = 0;
			}
		}
	}

	/* Set-up fuel arrays */
	bm->FUELprms = (double *)d_alloc1d(K_num_fuel_prm);
	bm->FUELmonth = (double *)d_alloc1d(12);

	for(i=0; i<K_num_fuel_prm; i++){
		bm->FUELprms[i] = 0;
	}
	for(i=0; i<12; i++){
		bm->FUELmonth[i] = 0;
	}

	/* Set-up assessment arrays */
	if(bm->tassessstart > bm->tstop)
		nyr = 1;
	else
		nyr = (int)((bm->tstop - bm->tassessstart)/(86400.0 * 365.0) + 1);

	bm->EffortRecord = (double ***)d_alloc3d(2,bm->K_num_fished_sp,nyr);
	bm->CatchRecord = (double ****)d_alloc4d(2,bm->K_num_cohorts,bm->K_num_fished_sp,nyr);
	bm->NAssess = (double **)d_alloc2d(K_num_assess_prms,bm->K_num_fished_sp);

	bm->NAssessNAME = (char **)c_alloc2d(20, K_num_assess_prms);

	setAssessNameID(bm);

	/* Initialise assessment arrays */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		for(i=0; i<nyr; i++){
			for(b=0; b<2; b++){
				bm->EffortRecord[i][sp][b] = 0;
			}
			for(k=0; k<bm->K_num_cohorts; k++){
				for(b=0; b<2; b++){
					bm->CatchRecord[i][sp][k][b] = 0;
				}
			}
		}
		for(i=0; i<K_num_assess_prms; i++)
			bm->NAssess[sp][i] = 0;
	}	
	
	bm->SPid = (int *)i_alloc1d(bm->K_num_impacted_sp);
	bm->SPtoCATid = (int *)i_alloc1d(bm->K_num_tot_sp);
	
	for(b=0; b<bm->K_num_impacted_sp; b++)
		bm->SPid[b] = 0;

	for(b=0; b<bm->K_num_tot_sp; b++)
		bm->SPtoCATid[b] = Not_fished_id;

	/* Set-up debugging arrays */
	totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
	totfluxout = bm->K_num_tot_sp + num_nut_flux_id; // Extra entries for nutrient fluxes
	
	if(totfluxout != not_tracking_flux)
		quit("Need to recode so that the defined value of not_tracking_flux (%d) equals K_num_tot_sp (%d) + num_nut_flux_id (%d)\n",
			not_tracking_flux, bm->K_num_tot_sp, num_nut_flux_id);

	bm->DebugInfo = (double ***)d_alloc3d(Diagnostnlevel_id,nlevel_id,totout);
	bm->DebugFluxInfo = (double **)d_alloc2d(2,totfluxout);
	
	/* Initialise debug arrays */
	for(sp=0; sp<bm->K_num_tot_sp+1; sp++){
		for(i=0; i<nlevel_id; i++){
			for(b=0; b<Diagnostnlevel_id; b++){
				bm->DebugInfo[sp][i][b] = 0.0;
			}
		}
	}

	for(sp=0; sp<bm->K_num_tot_sp+num_nut_flux_id; sp++){
		for(i=0; i<2; i++){
			bm->DebugFluxInfo[sp][i] = 0;
		}
	}

	/* Set up performance measure arrays */
	bm->ecolindx = (double *)d_alloc1d(K_num_ecol_indx);
	bm->harvestindx = (double **)d_alloc2d(K_num_harvest_indx, bm->K_num_fisheries);
	bm->manageindx = (double **)d_alloc2d(K_num_manage_indx, bm->K_num_fisheries);
	bm->econindx = (double **)d_alloc2d(K_num_econ_indx, bm->K_num_fisheries);
	bm->portindx = (double **)d_alloc2d(K_num_port_indx, bm->K_num_ports);

	for(i=0; i<K_num_ecol_indx; i++)
		bm->ecolindx[i] = 0;

	for(i=0; i<bm->K_num_fisheries; i++){
		for(sp=0; sp<K_num_harvest_indx; sp++)
			bm->harvestindx[i][sp] = 0;
		for(sp=0; sp<K_num_manage_indx; sp++)
			bm->manageindx[i][sp] = 0;
		for(sp=0; sp<K_num_econ_indx; sp++)
			bm->econindx[sp][i] = 0;
	}

	for(i=0; i<bm->K_num_ports; i++){
		for(sp=0; sp<K_num_port_indx; sp++)
			bm->portindx[sp][i] = 0;
	}
	/* Set up performance measure name arrays - the 20 is the length of the string and would
	need to be increased if the names of the code ids increased in size */
	bm->ecolindxNAME = (char **)c_alloc2d(20, K_num_ecol_indx);
	bm->harvestindxNAME = (char **)c_alloc2d(20, K_num_harvest_indx);
	bm->manageindxNAME = (char **)c_alloc2d(20, K_num_manage_indx);
	bm->econindxNAME = (char **)c_alloc2d(20, K_num_econ_indx);
	bm->SUBFLEETeconindxNAME = (char **)c_alloc2d(20, K_sub_fleet_reporting);
	bm->portindxNAME = (char **)c_alloc2d(20, K_num_port_indx);

	setEcolIndxNameID(bm);
	setHarvestIndxNameID(bm);
	setManageIndxNameID(bm);
	setEconIndxNameID(bm);
	setPortIndxNameID(bm);

	return;
}

/* Routine to initialise log file ****************************************************************/
FILE * initLogFile(MSEBoxModel *bm)
{
    FILE *fp;
    char *fname = "log.txt";

    /* Create file */
    if( (fp=fopen(fname,"w")) == NULL )
	quit("initLogFile: Can't open %s\n",fname);
    
    /* File title */
    fprintf(fp,"# Log file for run of Atlantis - only ecological errors and important events are recorded here #\n");
	fprintf(fp,"# Key to indices used in Atlantis, which may appear in logged errors here:\n");
	fprintf(fp,"# For vertebrates:\n");
	fprintf(fp,"# group   name\n");
	fprintf(fp,"# FPL     Large planktivorous fish\n");	
	fprintf(fp,"# FPO     Other planktivorous fish\n");
	fprintf(fp,"# FPS     Small planktivorous fish\n");
	fprintf(fp,"# FVD     Deep piscivorous fish\n");
	fprintf(fp,"# FVV     Vulnerable piscivorous fish\n");
	fprintf(fp,"# FVS     Shallow piscivorous fish\n");
	fprintf(fp,"# FVB     Other piscivorous fish\n");
	fprintf(fp,"# FVT     Large piscivorous fish (tuna)\n");
	fprintf(fp,"# FVO     Other tuna\n");
	fprintf(fp,"# FMM     Migratory mesopelagics fish \n");
	fprintf(fp,"# FMN     Non-migratory mesopelagics fish\n");
	fprintf(fp,"# FBP     Benthopelagics\n");
	fprintf(fp,"# FDD     Deep demersal fish\n");
	fprintf(fp,"# FDS     Shallow demersal fish\n");
	fprintf(fp,"# FDB     Other shallow demersal fish\n");
	fprintf(fp,"# FDC     Other deep demersal fish\n");
	fprintf(fp,"# FDE     Herbivorous demersal fish\n");
	fprintf(fp,"# FDF     Flat deep demersal fish\n");
	fprintf(fp,"# FDM     Miscellaneous demersal fish\n");
	fprintf(fp,"# FDP     Protected demersal fish\n");
	fprintf(fp,"# FDO     Longlived deep demersal fish\n");
	fprintf(fp,"# SHD     Demersal sharks \n");
	fprintf(fp,"# SHB     Other demersal sharks\n");
	fprintf(fp,"# SHC     Dogfish\n");
	fprintf(fp,"# SHP     Pelagic sharks\n");
	fprintf(fp,"# SHR     Reef sharks\n");
	fprintf(fp,"# SSK     Skates and rays\n");
	fprintf(fp,"# SB      Seabirds\n");
	fprintf(fp,"# SP      Penguins\n");
	fprintf(fp,"# PIN     Pinnipeds\n");
	fprintf(fp,"# REP     Reptiles\n");
	fprintf(fp,"# WHB     Baleen whales\n");
	fprintf(fp,"# WHS     Small toothed whales\n");
	fprintf(fp,"# WHT     Toothed whales \n");
	fprintf(fp,"# WDG     Dugongs\n");
	fprintf(fp,"# BFS     Benthic filter feeders shallow\n");
	fprintf(fp,"# BFF     Other benthic filter feeders\n");
	fprintf(fp,"# BFD     Benthic filter feeders deep\n");
	fprintf(fp,"# BG      Benthic grazers\n");
	fprintf(fp,"# BMD     Macrozoobenthos deep\n");
	fprintf(fp,"# BML     Megazoobenthos\n");
	fprintf(fp,"# BMS     Macrozoobenthos shallow\n");
	fprintf(fp,"# PWN     Prawns\n");
	fprintf(fp,"# BO      Meiobenthos\n");
	fprintf(fp,"# BD      Deposit feeders\n");
	fprintf(fp,"# BC      Benthic infaunal carnivores\n");
	fprintf(fp,"# MA      Macroalgae\n");
	fprintf(fp,"# MB      Microphytobenthos\n");
	fprintf(fp,"# SG      Seagrass\n");
	fprintf(fp,"# CEP     Cephalopods\n");
	fprintf(fp,"# ZG      Gelatinous zooplankton\n");
	fprintf(fp,"# ZL      Large carnivorous zooplankton\n");
	fprintf(fp,"# ZM      Mesozooplankton\n");
	fprintf(fp,"# ZS      Small zooplankton\n");
	fprintf(fp,"# PL      Large phytoplankton\n");
	fprintf(fp,"# DF      Dinoflagellates\n");
	fprintf(fp,"# PS      Small phytoplankton (pico)\n");
	fprintf(fp,"# PB      Pelagic associated bacteria\n");
	fprintf(fp,"# BB      Sedimentary bacteria\n");
	fprintf(fp,"# DL      Labile detritus\n");
	fprintf(fp,"# DR      Refractory detritus\n");
	fprintf(fp,"# DC      Carrion\n");
	fprintf(fp,"# DIN     Dissolved inorganic nitrogen\n");
	fprintf(fp,"# DON     Dissolved organic nitrogen\n");
	fprintf(fp,"#\n# For Fisheries: \n");
	fprintf(fp,"# fishery      description\n");	
	fprintf(fp,"# midwcCEP     midwater trawl on cephalopods\n");
	fprintf(fp,"# jigCEP       jig on cephalopods\n");
	fprintf(fp,"# midwcFP      midwater trawl on planktivores\n");
	fprintf(fp,"# dredgeBFS    dredge on filter feeders\n");
	fprintf(fp,"# netFD        gillnet on demersal fish\n");
	fprintf(fp,"# netSH        gillnet on demersal sharks\n");
	fprintf(fp,"# plineFVO     pelagic line on large pelagics\n");
	fprintf(fp,"# pseineFVO    purse seine on large pelagics\n");
	fprintf(fp,"# pseineFP     purse seine on planktivores\n");
	fprintf(fp,"# trapBMS      trap on macro- and megazoobenthos\n");
	fprintf(fp,"# trapFD       trap on demersal fish\n");
	fprintf(fp,"# dtrawlBMS    demersal trawl on macrozoobenthos\n");
	fprintf(fp,"# dtrawlCEP    demersal trawl on cephalopds\n");
	fprintf(fp,"# dtrawlFD     demersal trawl on demersal fish\n");
	fprintf(fp,"# dtrawlFDB    demersal trawl on shallow demersal fish\n");
	fprintf(fp,"# dtrawlFDO    demersal trawl on longlived deep demersal fish\n");
	fprintf(fp,"# midwcFD      midwater trawl on demersal fish\n");
	fprintf(fp,"# dseineFDB    danish seine on shallow demersal fish\n");
	fprintf(fp,"# dlineFD      demersal line on demersal fish\n");
	fprintf(fp,"# dlineFVS     demersal line on piscivorous fish\n");
	fprintf(fp,"# dlineSH      demersal line on demersal sharks\n");
	fprintf(fp,"# diveBG       dive on benthic invertebrates\n");
	fprintf(fp,"# pseineFVS    purse seine on piscivores\n");
	fprintf(fp,"# cullPIN      cull of pinnipeds\n");
	fprintf(fp,"# recfish      recreational fishing\n");
	fprintf(fp,"# ptrawlPWN    prawn trawl on prawns\n");
	fprintf(fp,"# dtrawlFBP    demersal trawl on benthopelagics\n");
	fprintf(fp,"# midwcZL      midwater trawl on large zooplankton (e.g. krill)\n");
	fprintf(fp,"# trapFDE      trap on shallow demersals\n");
	fprintf(fp,"# dlineFDE     line on shallow demersals\n");
	fprintf(fp,"# netFDE       net on shallow demersals\n");
	fprintf(fp,"# midwcPWN     midwater trawl on prawns\n");
	fprintf(fp,"# mowMA        mowing macroalgae\n");
	
    /* Return file pointer */
    return(fp);
}

/* Routine to initialise halt file *******************************************************/
void initHaltFile(MSEBoxModel *bm)
{
    FILE *fp;
    char *fname = "delete_to_halt_run";

    /* Create file */
    if( (fp=fopen(fname,"w")) == NULL )
	quit("initHaltFile: Can't open %s\n",fname);

	/* Close file so can be used by main loop */
	fclose(fp);

	return;
}

/* Routine to error check size of array as its read in ***********************************
entry_type indicates what parameter assertion checks have to be made
0 = none
1 = values are 1 or 0 only (as is a flag)
2 = values are [0,1]
3 = values are [0,1] and sum of values is 1.0
*/
int readkeyprm_darray_checked(FILE *fp, int entry_type, char *key, double **p, int *size, int verifsize)
{
	int i, sized;
	double sum, base, diff;
	int ans = 1;

	ans = readkeyprm_darray(fp, key, p, size);
	sized = *size;

	if( verifsize > 0 && sized != verifsize ){
		quit("Array %s is wrong size (expecting %d and got %d as defined size from param file)\n", key, verifsize, sized);
		ans = 0;
	}
	else if ((sized != 1) && (verifsize > -2) && (verifsize < 1)){
		fprintf(stderr,"\n");
		warn("No verification of size possible for %s\n", key); 
	}

	if(!ans)
		quit("\n");

	switch(entry_type){
	case no_checking:
		/* No checks needed */
		break;
	case binary_check:
		/* Flag values only (i.e. either 1 or 0 only) */
		for(i=0; i<sized; i++){
			if((*p)[i] != 0.0 && (*p)[i] != 1.0)
				quit("Entries in %s are supposed to be flag values (i.e. either 1 or 0), but %d entry is %f\n", key, i, (*p)[i]);
		}
		break;
	case proportion_check:
		/* Values are between 0 and 1 */
		for(i=0; i<sized; i++){
			if((*p)[i] < 0.0 || (*p)[i] > 1.0)
				quit("Entries in %s are supposed to be proportions (i.e. between 0 and 1), but %d entry is %f\n", key, i, (*p)[i]);
		}
		break;
	case probability_check:
		/* Values are between 0 and 1, and sum is 1.0 */
		if(verbose > 2)
			printf("Checking %s\n",key);
		sum = 0.0;
		for(i=0; i<sized; i++){
			if((*p)[i] < 0.0 && (*p)[i] > 1.0)
				quit("Entries in %s are supposed to be proportions (i.e. between 0 and 1), but %d entry is %f\n", key, i, (*p)[i]);
			else{
				sum += (*p)[i];
				if(verbose > 2)
					printf("%f (sum %f)\n", (*p)[i], sum);
			}
		}
		diff = fabs(sum - 1.0);
		if(diff > buffer_rounding)
			quit("Entries in %s are supposed to sum to 1.0, but current sum is %f (diff %e)\n", key, sum, diff);
		break;
	case integer_check:
		/* Check that integer values are integer */
		for(i=0; i<sized; i++){
			base = floor((*p)[i]);
			diff = fabs((*p)[i] - base);
			if(diff > 0)
				quit("Entries in %s are supposed to be integer values, but %d entry is %f\n", key, i, (*p)[i]);
		}
		break;
	default:
		quit("Check id for array check must be 0, 1, 2 or 3. You have set %d, so recode\n", entry_type);
		break;
	}

	return ans;
}

/*****************************************************************************************
This routine makes one last call to textfiles before shutdown
*/
void Textfile_Dump(MSEBoxModel *bm, FILE *llogfp)
{
	if(do_biology)
		TotalAbundance(bm, bm->dt, -2, llogfp);
	if( do_manage && bm->flag_fisheries_on ){
		Report_Fisheries_Stats(bm, llogfp);
		Report_Annual_Fisheries_Stats(bm, llogfp);

		if( bm->flagecon_on ){
			Output_Econ_Indx(bm);
			Output_EffortSchedule(bm);
			Output_Econ_Meas(bm);
			Output_Port_Meas(bm);
			Output_Trades(bm);
		}
	}

	return;
}

/*****************************************************************************************
This routine calls the shutdown procedures
*/
void modelshutdown(MSEBoxModel *bm)
{
	printf("Freeing general box arrays\n");

	/* Free Memory for top level boxmodel arrays */
    switch( sizeof(FPTYPE) ) {
	case sizeof(float):
	    f_free2d((float**)bm->nom_dz);
	    f_free2d((float**)bm->dz);
	    f_free3d((float***)bm->wctr);
	    f_free3d((float***)bm->sedtr);
	    f_free2d((float**)bm->epi);
	    f_free2d((float**)bm->vol);
	    f_free2d((float**)bm->por);
	    f_free2d((float**)bm->hddrain);
	    f_free2d((float**)bm->hdpool);
	    f_free2d((float**)bm->efluxes);
	    f_free2d((float**)bm->vfluxes);
	    f_free4d((float****)bm->vvdistrib);
	    break;
	case sizeof(double):
	    d_free2d((double**)bm->nom_dz);
	    d_free2d((double**)bm->dz);
	    d_free3d((double***)bm->wctr);
	    d_free3d((double***)bm->sedtr);
	    d_free2d((double**)bm->epi);
	    d_free2d((double**)bm->vol);
	    d_free2d((double**)bm->por);
	    d_free2d((double**)bm->hddrain);
	    d_free2d((double**)bm->hdpool);
	    d_free2d((double**)bm->efluxes);
	    d_free2d((double**)bm->vfluxes);
	    d_free4d((double****)bm->vvdistrib);
	    break;
	default:
	    quit("setupMSEBoxModel: Unknown size for FPTYPE\n");
    }
	i_free2d(bm->checkedalready);
	d_free2d(dvol);
	d_free3d(dtr);
    i_free1d(bm->nsboxes);

	/* Free memory allocated for model variable info */
	printf("Freeing model variables\n");

	freeBMTracerInfo(bm);
	freeBMphysInfo(bm);
	freeBMFisheriesInfo(bm);
	freeBMEpiInfo(bm);
	freeBMDiagInfo(bm);
	
    /* Free memory allocated for the geometry. */
	printf("Freeing box geometry\n");

    freeMSEBoxModelGeom(bm);

	/* Free library specific arrays */
	freeAssess(bm);
	freeEcology(bm);
	freeEconomic(bm);
	freeFishery(bm);

	/* Free biological arrays */
	printf("Freeing biological arrays\n");

	i_free3d(bm->VERTind);
	d_free2d(bm->SP_prms);
	d_free2d(bm->pSPeat);
	d_free3d(bm->pSPageeat);
	d_free4d(bm->pSPFCeat);
	d_free4d(bm->pSPVERTeat);
	d_free2d(bm->pFLEET);
	d_free1d(bm->INVERT_PREYeaten);
	d_free2d(bm->INVERT_PREYeatenGlobal);
	d_free2d(bm->VERT_PREYeaten);
	d_free2d(bm->FSPB);
	d_free2d(bm->C_spVERT);
	d_free2d(bm->mum_spVERT);
	d_free3d(bm->mS);
	d_free2d(bm->recruit_hdistrib);
	d_free3d(bm->refuge_status);
	d_free2d(bm->NutsProd);
	d_free3d(bm->NutsProdGlobal);
	d_free2d(bm->NutsLost);
	d_free3d(bm->NutsLostGlobal);
	d_free2d(bm->DetritusProd);
	d_free3d(bm->DetritusProdGlobal);
	d_free2d(bm->DetritusLost);
	d_free3d(bm->DetritusLostGlobal);
	i_free3d(bm->HABITATlike);
	i_free2d(bm->stock_struct);
	d_free3d(bm->stock_struct_prop);
	i_free2d(bm->v_stock_struct);
	i_free1d(bm->SPnid2guild);
	i_free1d(bm->SPmove2guild);
	d_free2d(bm->coveramt);
	d_free4d(bm->tempVERTpopratio);
	d_free1d(bm->totinitpop);
	d_free1d(bm->totfishpop);
	d_free4d(bm->agingVERT);
	d_free2d(bm->agingMIG);		
	d_free1d(bm->totbiom);
	i_free1d(bm->regID);
	d_free2d(bm->reg_prop);
	d_free2d(bm->initreg_prop);
	d_free2d(bm->lastreg_prop);
	i_free1d(bm->PREYid);
	d_free4d(bm->distribVERT);
	d_free3d(bm->distribINVERT);
	
	/* Free name arrays */
	printf("Freeing names\n");

	c_free2d(bm->spNAME);
	c_free2d(bm->fisheryNAME);

	/* Free fishery arrays  */
	printf("Freeing fisheries arrays\n");

	d_free2d(bm->calcMnum);
	d_free2d(bm->calcFnum);
	d_free2d(bm->calcNstart);
	d_free2d(bm->FISHERYprms);
	i_free2d(bm->FISHERYtarget);
	d_free3d(bm->SP_FISHERYprms);
	d_free2d(bm->FishingResults);
	d_free2d(bm->FCcaught);
	d_free2d(bm->FCdiscard);
	d_free3d(bm->FCcaughttemp);
	d_free2d(bm->FCcocatch);
	d_free3d(bm->FCtsCarryOver);
	d_free4d(bm->Catch);
	d_free4d(bm->CumCatch);
	d_free3d(bm->CumDiscards);
	d_free2d(bm->CumEffort);
	d_free3d(bm->CatchTS_agedistrib);
	d_free3d(bm->CatchTS_agedistribOrig);
	d_free3d(bm->DiscardTS_agedistrib);
	d_free3d(bm->DiscardTS_agedistribOrig);
	d_free3d(bm->Discards);
	d_free2d(bm->Effort);
	d_free3d(bm->Effort_hdistrib);
	i_free2d(bm->FC_HABITATlike);
	i_free2d(bm->Fisheries_Indices);
	i_free2d(bm->FisheriesID);
	d_free2d(bm->MPA);
	d_free4d(bm->MPAlist);
	d_free3d(bm->MPAendangeredlist);
	d_free2d(bm->MPAoverfishedlist);
	d_free2d(bm->OldCumEffort);
	d_free2d(bm->OldEffort);
	i_free2d(bm->Port_Fishery);
	d_free2d(bm->Port_info);
	d_free2d(bm->Port_distance);
	d_free2d(bm->phased_out);
	d_free2d(bm->RecCatch);
	d_free3d(bm->RegionalData);
	d_free4d(bm->SizeCatch);
	d_free4d(bm->SizeDiscard);
	d_free2d(bm->targetspbiom);
	d_free2d(bm->TAC_trigger);
	d_free2d(bm->TempCPUE);
	d_free1d(bm->totcatch);
	d_free1d(bm->totCPUE);
	d_free1d(bm->TotOldCumEffort);
	d_free1d(bm->totdiscards);
	d_free1d(bm->totNewEffort);
	d_free1d(bm->totOldEffort);
	i_free1d(bm->tscatchid);
	i_free1d(bm->tsdiscardid);
	i_free1d(bm->tseffortid);
	i_free1d(bm->tsMPAid);
	i_free2d(bm->pSPcheck);
	i_free2d(bm->sp_basket);
	d_free3d(bm->TACamt);
	d_free4d(bm->BiTACamt);
	d_free4d(bm->BiTAC_sp);
	i_free3d(bm->TAC_over);
	d_free2d(bm->TotCumCatch);
	d_free2d(bm->TotCumBiCatch);
	d_free3d(bm->POPchange);
	i_free2d(bm->inQuota);

	/* Free market arrays */
	printf("Freeing market arrays\n");

	d_free3d(bm->MARKETprms);
	d_free3d(bm->MARKETmonth);

	/* Free market arrays */
	printf("Freeing fuel arrays\n");

	d_free1d(bm->FUELprms);
	d_free1d(bm->FUELmonth);

	/* Free economic arrays */
	printf("Freeing economics arrays\n");

	d_free5d(bm->BlackBook);
	d_free4d(bm->BoxAlloc);
	d_free3d(bm->ECON_INDprms);
	d_free5d(bm->ECONexprice);
	d_free4d(bm->EffortSchedule);
	d_free4d(bm->MargProfit);
	d_free4d(bm->MargRent);
	d_free4d(bm->MonthAlloc);
	d_free4d(bm->QuotaAlloc);
	d_free5d(bm->SpatialBlackBook);
	d_free4d(bm->SpatialCPUE);
	i_free3d(bm->SUBFISHERYtarget);
	d_free3d(bm->SUBFLEET_ECONprms);
	i_free2d(bm->Trades);

	/* Free assessment arrays */
	printf("Freeing assessment arrays\n");

	d_free3d(bm->EffortRecord);
	d_free4d(bm->CatchRecord);
	d_free2d(bm->NAssess);
	c_free2d(bm->NAssessNAME);

	/* Free debugging arrays */
	printf("Freeing calibration arrays\n");

	d_free3d(bm->DebugInfo);
	d_free2d(bm->DebugFluxInfo);
	
	/* Free performance measure arrays */
	printf("Freeing performance measures\n");

	d_free1d(bm->ecolindx);
	d_free2d(bm->harvestindx);
	d_free2d(bm->econindx);
	d_free2d(bm->manageindx);
	c_free2d(bm->ecolindxNAME);
	c_free2d(bm->harvestindxNAME);
	c_free2d(bm->manageindxNAME);
	c_free2d(bm->econindxNAME);
	c_free2d(bm->SUBFLEETeconindxNAME);

	return;

}

/*****************************************************************************************
 This is the error message given if the input command is incorrect it also shows the correct
command line form
-i for input file (input.nc)
dump indicates where in input file to start (spot zero)
-o for biological output file (output.nc)
-d for fisheries output file (fishing.nc)
-s for summary output file (fishing.nc)
-r for run definition parameter file (run.prm)
-f for forcing file with paths to forcing files listed (force.prm)
-p for physical parameter file (physics.prm) 
-b for biological parameter file (biology.prm) 
-h for harvest parameter file (harvest.prm)
-a for assessment model parameter file (assess.prm)
-e for economics model parameter file (assess.prm)

Square brackets indicate optional model components, without these files the model will run,
but without that part of the model (biology or physics)
*/

void Usage()
{
    // Old code quit("Usage: bm -i input.nc dump -o output.nc -s summary.nc -g grow_eat.nc -c fishing.nc -d detailed_fishing.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -h harvest.prm -a assess.prm -e economics.prm\n\n Also check diagnostic_blank.nc appropriate bgm file present\n");
	quit("Usage: atlantis -i input.nc dump -o output.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -h harvest.prm -a assess.prm -e economics.prm\n\n Other output files will be generated automatically. Also check diagnostic_blank.nc appropriate bgm file present\n");
}

void setkill()
{
    killed = 1;
}
