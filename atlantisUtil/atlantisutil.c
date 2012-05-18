/*******************************************************************//**
 \ingroup atUtil

    File:           atlantisutil.c

    Created:        21/9/2004

    Author:         Beth Fulton
                    CSIRO Division of Marine Resaech

    Purpose:        Utility routines for atlantis mse box model


    Revisions:      2/1/2008 Moved all code out of atlantismain except the main function.


					15-Feb_2008 Bec Gorton

					Fixed a bug in the initialisation of the bm->regionalData array.
					It was indexing the array as

					bm->RegionalData[i][b][sp] = 1.0;

					and it should be

					bm->RegionalData[sp][b][i] = 1.0;

					26-05-2008 Bec Gorton
					Changed all references from bm->VERTind to the tracer arrays associated with
					each functional group.

                    14-06-2008 Bec Gorton
                    Updated code to dynamically build the bm->dinfo array instead of
                    reading in a blank file on start up.

                    02-02-2009 Bec Gorton
                    Moved the freeing of the economic arrays in the bm structure into the freeEconomic
					function in this file instead of them being freed in the shutdownmodel function. This
					means that we can check to see if the economic module is on - if not these
					arrays should not be freed.
					Also added checks before calling freeassess and freeeconomic so these are
					only called if these modules are on in the model.

					02-04-2009 Bec Gorton
					Moved the function call that frees up the box geometry to after the call
					that frees up the eoclogy structure. The ecology structure now needs to
					free up the home range memory allocated in setupHomeRanges. A new function
					has been added to atbiolsetup.c that will free this up. This needs to be
					called before the code to free up the boxes.

					22-May-2009 Bec Gorton
					Changed the ncopen calls to use sjw_ncopen. This function checks that the
					netcdf file exits before calling ncopen which will crash if the file is not
					found.

					03-06-2009 Bec Gorton
					Added support for log files to be rolled over when they get to a default size.
					By default the max size is MAX_LOG_FILE_SIZE 1.024e9. If the code is compiled
					with -D SMALL_LOG_FILE_SIZE then the max log file size is  MAX_LOG_FILE_SIZE 1.024e3.
					It was done this way to make for quicker testing - its easier to compare lots of small
					files instead of many really big files.

					24-07-2009 Bec Gorton
					Added the readkeyprm_iarray_checked function that was be used to read in a checked integer array.

					17-09-2009 Bec Gorton
					Fixed a bug in the readkeyprm_iarray_checked function that was not checking the array size correctly.

					10-11-2009 Bec Gorton
					Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.

					24-11-2009 Bec Gorton
					Added the code to read in the clamlinkage input file.

					01-03-2010 Bec Gorton
					Added code in AllocateArrayMemory() to allocate memory for the bm->connectivityMatrix and
					bm->larvaldistrib arrays.

					04-05-2010 Bec Gorton
					Added new functions to get calculate the scaling factor from the given change parameter arrays.

					16-08-2011 Beth Fulton
					Added DependDiscardsTot so that discards dependent on catch could be represented without the
					full harvest model being used

					03-10-2011 Beth Fulton
					Added TotOldCumCatch and TotOldCumDiscards so that can handle multi-year TAC

					14-05-2012 Beth Fulton
					Added stuff for Savina seagrass model - including totagepop so can get age structured overall output


*********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
#include <sys/stat.h>
#include <atlantisboxmodel.h>
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atecologyModule.h"
#include "atbiolUtil.h"

#ifdef _LINKCLAM
#include "atCLAMLinkLib.h"
#endif

int verbose = 0;
int fishtest = 0;
int killed = 0;
int do_biology = 0;
int do_physics = 0;
int do_assess = 0;
int do_manage = 0;
int do_economics = 0;
int do_CLAMLinkage = 0;

FILE *logfp;
FILE *haltfp;



/**
 * \brief Basic model initialisation
 *
 */
void setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm)
{
    int fid = 0, fid2 = 0, fid3 = 0, fid4 = 0, fid5 = 0, b = 0, k = 0, totname = 0, totnz = 0;
	double cellvol = 0;
	int ij = 0, traceid = 0, den = 0, rn = 0, sn = 0, fgIndex = 0;

    long n = 0;
    char *progname = argv[0];
	char endname[] = ".nc";
	char *pdest;
	char tempStr[100];
    int guild;

	logfp = NULL;
	haltfp = NULL;

#ifdef _STUDIO
	_CrtSetDbgFlag(_CRTDBG_CHECK_ALWAYS_DF);
#endif

    /* Clear the box model - this assumes that it doesn't
     * already contain valid data. If so, allocated memory should
     * be freed first by whoever is calling this routine.
     */
    memset(bm, 0, sizeof(MSEBoxModel));
    bm->ncIfdump = -1;

	/* Process arguments - where specified output filename used as basis for all output netcdf file names */
	if( argc < 12 ){
		if(argc == 2){
			quit("Atlantis version %s\n", ATLANTIS_REVISION);
		}
		Usage();
	}
	strcpy(bm->destFolder, "");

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
			case 's':
				if( argc < 2 ) Usage();
				strncpy(bm->functionGroupIfname, *++argv,BMSLEN);
				argc--;
				break;
			case 'w':
                if( argc < 2 ) Usage();
                do_CLAMLinkage = 1;
                strncpy(bm->CLAMLinkageprmIfname, *++argv,BMSLEN);
                argc--;
                break;
			case 'd': /* Destination folder */
				if( argc < 2 ) Usage();
				strncpy(bm->destFolder, *++argv,BMSLEN);
				strcat(bm->destFolder, FOLDER_SEP);

				/* Make the output folder */
				sprintf(tempStr, "mkdir %s", bm->destFolder);
				system(tempStr);

				argc--;
				break;
			default:
				Usage(); break;
			}
		} else
		{
			Usage();
		}
    }

	if(strcmp(bm->functionGroupIfname, "") == 0)
	{
		Usage();
	}

	if(strlen(bm->forceIfname) == 0)
	{
		Usage();
	}

	if(strlen(bm->ncOfname) == 0)
	{
		Usage();
	}


	/* Get core part of output netcdf filenames */
	pdest = strstr( bm->ncOfname, endname );
    totname = (int)strlen(bm->ncOfname) - (int)strlen(pdest);

	// Create a string that stores the filename without the .nc part.
	strcpy(tempStr, bm->ncOfname);
	pdest = strstr( tempStr, endname );
	*pdest = '\0';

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

	/* Read in the functional group parameters */
	if(readFunctionalGroupInput(bm, bm->functionGroupIfname, logfp) == FALSE)
		quit("Failed to find functional group file\n");

	/*TODO: Fix so this isn't needed */
	FunctGroupArray[PWNguild_id].ageGroupGuilds[adult_id] = PWNguild_id;
	FunctGroupArray[PWNguild_id].ageGroupGuilds[juv_id] = jPWNguild_id;

	FunctGroupArray[CEPguild_id].ageGroupGuilds[adult_id] = CEPguild_id;
	FunctGroupArray[CEPguild_id].ageGroupGuilds[juv_id] = jCEPguild_id;

    for(guild = 0; guild < bm->K_num_tot_sp; guild++){
        if(FunctGroupArray[guild].isVertebrate == TRUE)
            FunctGroupArray[guild].groupType = AGE_STRUCTURED;
        else
            FunctGroupArray[guild].groupType = BIOMASS;
    }
	FunctGroupArray[PWNguild_id].groupType = AGE_STRUCTURED_BIOMASS;
	FunctGroupArray[CEPguild_id].groupType = AGE_STRUCTURED_BIOMASS;

	/* Get Physiochemical properties */
	assignPhysioChem(bm, logfp);

	/* Open input netCDF file */
    fid = Util_ncopen("", bm->ncIfname,NC_NOWRITE);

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

	/* Set-up fisheries statistics entries */
	sprintf(bm->ncIDfsname, "%s", "fstatistic_blank.nc");
	if(verbose > 1)
	    printf("Open %s\n", bm->ncIDfsname);

    fid = Util_ncopen("", bm->ncIDfsname,NC_NOWRITE);

	if( fid == -1 )  /* Check if blank diagnostics file present */
		quit("Can't find fstatistic_blank.nc in run directory, please put a copy there and try again\n");

    /* Read data */
    printf("Read in fisheries statistic place holders\n");
	readBMFisheriesInfo(fid,bm);

	/* Close input netCDF file */
    ncclose(fid);

    /* Allocate the diagnostic arrays */
    allocateDiagArrays(bm);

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
    fid = Util_ncopen(bm->destFolder, bm->ncOfname,NC_WRITE);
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
		fid2 = Util_ncopen(bm->destFolder, bm->ncOFishfname,NC_WRITE);
		if( fid2 == -1) {
			/* File doesn't exist so will have to create it later */
		} else if(!bm->flagreusefile){
			/* File does exist and don't want to replace or re-use it */
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOFishfname);
		}

		/* Detailed fisheries output file */
		ncopts = 0;
		fid5 = Util_ncopen(bm->destFolder, bm->ncODetFishfname,NC_WRITE);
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
	fid3 = Util_ncopen(bm->destFolder, bm->ncOSumfname,NC_WRITE);
	if( fid3 == -1) {
		/* File doesn't exist so will have to create it later */
	} else if(!bm->flagreusefile){
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n",bm->ncOSumfname);
	}

    /* Open the growth/consumption output file */
	printf("Create growth and consumption output file\n");
	ncopts = 0;
	fid4 = Util_ncopen(bm->destFolder, bm->ncOPCfname,NC_WRITE);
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

		/* Set transport arrays for tracer and volume changes to zero */
		dvol = AllocInit2DArrayDouble(bm->wcnz,bm->nbox, 0.0);
	    dtr = AllocInit3DArrayDouble(bm->ntracer,bm->wcnz,bm->nbox, 0.0);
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
			/* FIX - if not supplied in initial conditions file then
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

	printf("allocating memory\n");
	/* Initialise remaining BoxModel arrays */
	AllocateArrayMemory(bm, logfp);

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
		fid = createBMDataFile(bm->destFolder, bm->ncOfname,bm,0);
		bm->ncOfdump = 0;
    } else if(bm->flagreusefile == 2){
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid);
		fid = createBMDataFile(bm->destFolder,bm->ncOfname,bm,0);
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
			fid2 = createBMDataFile(bm->destFolder,bm->ncOFishfname,bm,1);
			bm->ncOfishdump = 0;
		} else if(bm->flagreusefile == 2){
			/* Create file anew */
			ncopts = NC_CLOBBER;
			ncclose(fid2);
			fid2 = createBMDataFile(bm->destFolder,bm->ncOFishfname,bm,1);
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
			fid5 = createBMDataFile(bm->destFolder,bm->ncODetFishfname,bm,3);
			bm->ncOdetfishdump = 0;
		} else if(bm->flagreusefile == 2){
			/* Create file anew */
			ncopts = NC_CLOBBER;
			ncclose(fid5);
			fid5 = createBMDataFile(bm->destFolder,bm->ncODetFishfname,bm,3);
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
		fid3 = createBMSummaryDataFile(bm->destFolder, bm->ncOSumfname,bm);
		bm->ncOsumdump = 0;
	} else if(bm->flagreusefile == 2){
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid3);
		fid3 = createBMSummaryDataFile(bm->destFolder, bm->ncOSumfname,bm);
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
		fid4 = createBMDataFile(bm->destFolder,bm->ncOPCfname,bm,2);
		bm->ncOpcdump = 0;

    } else if(bm->flagreusefile == 2){
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid4);
		fid4 = createBMDataFile(bm->destFolder,bm->ncOPCfname,bm,2);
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
	}
	if(bm->flag_skip_phys){
		do_physics = 0;
	}
	printf("going CLAM init\n");
	/* Read in the CLAMLinkage input file */
#ifdef _LINKCLAM
	if(do_CLAMLinkage){
	    CLAM_Init(bm);
	}
	printf("going CLAM init\n");
#endif

	/* Before start model run make sure any updates to vertebrate numbers due to run.prm rescaling
	   are reflected in NTracers before printout first value
     */

	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
			for(n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++){
				sn = FunctGroupArray[fgIndex].structNTracers[n];
				rn = FunctGroupArray[fgIndex].resNTracers[n];
				den = FunctGroupArray[fgIndex].NumsTracers[n];
				traceid = FunctGroupArray[fgIndex].totNTracers[0];

		        for (ij=0; ij<bm->nbox; ij++) {
					for (k=0; k<bm->boxes[ij].nz; k++) {
						cellvol = bm->boxes[ij].area * bm->boxes[ij].dz[k];

						if(!n)
							bm->boxes[ij].tr[k][traceid] = 0;

						bm->boxes[ij].tr[k][traceid] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn])* bm->boxes[ij].tr[k][den] * bm->X_CN * mg_2_tonne / cellvol;
					}
				}
			}
		}
	}


	return;
}

/**
 *	\brief Routine to initialise vert_vdistrib box properties
 */
void set_up_vvdistrib(MSEBoxModel *bm)
{
	int b = 0, k = 0, sp = 0, ij = 0;

	/* Initialise vert_vdistrib */
    for(b=0; b<bm->nbox; b++) {
		for(k=0; k<bm->wcnz; k++){
			/* Set water column porosity values to 1 */
			/* Vertebrate distribution */
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				for(ij=0; ij<bm->K_num_cohorts; ij++){
					if(bm->boxes[b].type != BOUNDARY){

						bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0 / bm->boxes[b].nz;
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
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0 / bm->boxes[b].nz;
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

/**
 * \brief Routine to initialise box model arrays
 */
void AllocateArrayMemory(MSEBoxModel *bm, FILE *llogfp)
{
	int  prey = 0, i = 0, b = 0, nyr = 0, nid = 0, totout = 0, totfluxout = 0, nreg = 0;
	int numRunYears = ceil(bm->tstop/86400)/365.0 + 1;

	/* First those for the biological parts of the model structure */
	bm->SP_prms = AllocInit2DArrayDouble(tot_prms,bm->K_num_tot_sp, 0.0);

	/* Initialise MSEBoxModel arrays */

	bm->pSPeat = AllocInit2DArrayDouble(bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
	bm->pSPageeat = AllocInit3DArrayDouble(Not_age_specific_id,bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	bm->pSPFCeat = AllocInit4DArrayDouble(2,2,bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
	bm->pSPVERTeat = AllocInit4DArrayDouble(2,2,bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
	bm->pFLEET = AllocInit2DArrayDouble(bm->K_num_fisheries,bm->K_num_tot_sp, 0.0);
	bm->pSP_SG_eat = AllocInit2DArrayDouble(3,bm->K_num_tot_sp, 0.0);

	//bm->distribVERT = AllocInit4DArrayDouble(bm->K_num_vert_sp, 2, 4, bm->nbox, 0.0);
	bm->distrib = AllocInit4DArrayDouble(bm->K_num_tot_sp, 2, 4, bm->nbox, 0.0);
	//bm->distribINVERT = AllocInit3DArrayDouble(bm->K_num_invmig, 4, bm->nbox, 0.0);
	bm->INVERT_PREYeaten = AllocInit1DArrayDouble(nprey_id, 0.0);
	bm->INVERT_PREYeatenGlobal = AllocInit2DArrayDouble(nprey_id,nlevel_id, 0.0);
	bm->VERT_PREYeaten = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	bm->FSPB = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	bm->scaled_FSPB = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	bm->C_spVERT = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp,0.0);
	bm->mum_spVERT = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	bm->scaled_mum_spVERT = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);

	bm->mS = AllocInit3DArrayDouble(2,4,bm->K_num_vert_sp, 0.0);
	bm->recruit_hdistrib = AllocInit2DArrayDouble(bm->K_num_vert_sp,bm->nbox,0.0);

	bm->scaling_indices = AllocInit3DArrayInt(bm->K_num_cohorts,bm->K_num_tot_sp, num_scaling_indicies, -1);

	bm->larvaldistrib = AllocInit2DArrayDouble(bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->connectivitymatrix = AllocInit4DArrayDouble(bm->nbox, bm->nbox, numRunYears, bm->K_num_tot_sp, 0.0);

	bm->refuge_status = AllocInit3DArrayDouble(2,bm->nbox,bm->K_num_vert_sp, 1.0);

	bm->NutsProd = AllocInit2DArrayDouble(K_num_global_nonliving,epi_id, 0.0);
	bm->NutsProdGlobal = AllocInit3DArrayDouble(K_num_global_nonliving,epi_id,nlevel_id, 0.0);
	bm->NutsLost = AllocInit2DArrayDouble(K_num_global_nonliving,epi_id, 0.0);
	bm->NutsLostGlobal = AllocInit3DArrayDouble(K_num_global_nonliving,epi_id,nlevel_id, 0.0);
	bm->DetritusProd = AllocInit2DArrayDouble(K_num_global_nonliving,epi_id, 0.0);
	bm->DetritusProdGlobal = AllocInit3DArrayDouble(K_num_global_nonliving,epi_id,nlevel_id, 0.0);
	bm->DetritusLost = AllocInit2DArrayDouble(K_num_global_nonliving,epi_id, 0.0);
	bm->DetritusLostGlobal = AllocInit3DArrayDouble(K_num_global_nonliving,epi_id,nlevel_id, 0.0);

	//bm->HABITATlike = AllocInit3DArrayInt(bm->K_num_cover_types,2,bm->K_num_tot_sp, 0.0);
	bm->HABITATlike = AllocInit3DArrayInt(bm->K_num_cover_types,2,bm->K_num_tot_sp, 0);
	bm->stock_struct = AllocInit2DArrayInt(bm->K_num_vert_sp,bm->nbox, 0);
	bm->v_stock_struct = AllocInit2DArrayInt(bm->K_num_vert_sp,bm->wcnz, 0);

	prey = bm->K_num_vert_sp + bm->K_num_tot_sp;
	bm->SPnid2guild =  AllocInit1DArrayInt(prey, 0);
	bm->SPmove2guild = AllocInit1DArrayInt(K_num_inv_move, 0);

	bm->coveramt = AllocInit2DArrayDouble(bm->nbox, bm->K_num_cover_types, 0.0);


	bm->totinitpop = AllocInit1DArrayDouble(bm->K_num_tot_sp+1, 0.0);  // The +1 is for DIN
	bm->totfishpop = AllocInit1DArrayDouble(bm->K_num_tot_sp+1, 0.0);  // The +1 is for DIN

	bm->PREYid = AllocInit1DArrayInt(K_num_prey, 0);

	/* Set up group and fisheries name arrays - the 15 is the length of the string and would
	need to be increased if the fisheries or group code ids increased in size */
	bm->spNAME =  (char **)c_alloc2d(15, bm->K_num_tot_sp+1);	// The +1 is for DIN
	bm->fisheryNAME =  (char **)c_alloc2d(15, bm->K_num_fisheries);
	//bm->fisheryParamNAME =  (char **)c_alloc2d(15, tot_fisheries_prms);

	setspNameID(bm);
	setfisheryNameID(bm);

	/* Overall fishery parameter arrays - values are passed to these directly
	during parameter readin so can't be set further down with all the other
	arrays (whose size is dependent on parameters, so can't do those until
	after the parameter read */
	/* Fishery specific parameters */
	bm->FISHERYprms = AllocInit2DArrayDouble(tot_fisheries_prms, bm->K_num_fisheries, 0.0);
	/* Species specific fishery parameters */
	bm->SP_FISHERYprms = AllocInit3DArrayDouble(tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp, 0.0);

	//SP_FISHERYprmsName = (char **)c_alloc2d(15, tot_sp_specif_fishing_prms);

	/* Set up arrays for fisheries processes and parameters. */
	if(bm->K_num_reg > bm->K_num_stocks_per_sp)
		nreg = bm->K_num_reg;
	else
		nreg = bm->K_num_stocks_per_sp;

	nid = DiscardsAtAge_result_id+1;
	bm->estBo = 0;						// Set this way here so read in correctly in readModelFCParameter(), which needs zeroed pointed to allocate correctly

	bm->FishingResults = AllocInit2DArrayDouble(nid,bm->K_num_fisheries, 0.0);
	bm->FCcaught = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->FCdiscard = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_vert_sp);
	bm->FCcaughttemp = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fisheries,bm->K_num_vert_sp);
	bm->FCcocatch = AllocInit2DArrayDouble(bm->K_num_impacted_sp,bm->K_num_impacted_sp, 0.0);
	bm->FCtsCarryOver = AllocInit3DArrayDouble(bm->K_num_impacted_sp, 2, bm->nbox+1+bm->K_num_stocks_per_sp, 0.0);

	bm->calcMnum = AllocInit2DArrayDouble(3, bm->K_num_tot_sp, 0.0);
	bm->calcMnumPerPred = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->calcMLinearMort = AllocInit2DArrayDouble(3, bm->K_num_tot_sp,0.0);
	bm->calcMQuadMort = AllocInit2DArrayDouble(3, bm->K_num_tot_sp,0.0);
	bm->calcMPredMort = AllocInit2DArrayDouble(3, bm->K_num_tot_sp,0.0);

	bm->calcFnum = AllocInit2DArrayDouble(3, bm->K_num_tot_sp, 0.0);
	bm->calcNstart = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);
	bm->calcNstartPerPred = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);

	bm->Catch =  AllocInit4DArrayDouble(bm->wcnz, bm->K_num_fisheries, bm->K_num_impacted_sp, bm->nbox, 0.0);
	bm->CatchQueue =  AllocInit4DArrayDouble(bm->K_num_catchqueue, bm->nbox, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0);
	bm->CumCatch = AllocInit4DArrayDouble(bm->wcnz, bm->nbox, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0);
	bm->CumDiscards = AllocInit3DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0);
	bm->CumEffort = AllocInit2DArrayDouble(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->CatchTS_agedistrib = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
	bm->CatchTS_agedistribOrig = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
	bm->DAScalc = AllocInit1DArrayDouble(bm->K_num_tot_sp, 0.0);
	bm->DiscardTS_agedistrib = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
	bm->DiscardTS_agedistribOrig = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
	bm->Discards = AllocInit3DArrayDouble(bm->K_num_fisheries, bm->K_num_impacted_sp, bm->nbox, 0.0);
	bm->DependDiscardsTot = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_impacted_sp, bm->K_num_fisheries, 0.0);


	//K_num_tot_sp

	bm->Effort = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->Effort_hdistrib = AllocInit3DArrayDouble(K_num_effort_entries, bm->K_num_fisheries, bm->nbox, 0.0);		// 12 months + one entry for today_effort and one entry for calc_effort
	bm->EffortPenalty = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->estinitpop = AllocInit1DArrayDouble(bm->K_num_tot_sp, 0.0);

	bm->GhostEffort = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->FFCDR = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0 );

	bm->FC_HABITATlike = AllocInit2DArrayInt(bm->K_num_cover_types, bm->K_num_fisheries, 0);
	bm->FISHERYtarget = AllocInit2DArrayInt(bm->K_num_fished_sp, bm->K_num_fisheries, 0);
	bm->LastCatch = AllocInit3DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0);

	bm->OldCumEffort = AllocInit2DArrayDouble(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->OldEffort = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);

	bm->Port_Fishery = AllocInit2DArrayInt(bm->K_num_ports, bm->K_num_fisheries, 0);
	bm->Port_info = AllocInit2DArrayDouble(K_num_port_prm, bm->K_num_ports, 0.0);
	bm->Port_distance = AllocInit2DArrayDouble(bm->nbox, bm->K_num_ports, 0.0);
	bm->PortContrib = AllocInit3DArrayDouble(2, bm->nbox, bm->K_num_fisheries, 0.0);
	bm->totPortContrib = AllocInit2DArrayDouble(2, bm->K_num_fisheries, 0.0);

	// Not initialised.
	bm->RecCatch = (double **)d_alloc2d(bm->K_num_impacted_sp, bm->nbox);
	bm->RegionalData = AllocInit3DArrayDouble(2,nreg,bm->K_num_impacted_sp, 1.0);
	//bm->RegionalData = (double ***)d_alloc3d(2,nreg,bm->K_num_impacted_sp);

	// The following are used but were never set.
	bm->SizeCatch = AllocInit4DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_cohorts, bm->K_num_vert_sp, 0.0);
	bm->SizeDiscard = AllocInit4DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_cohorts, bm->K_num_vert_sp, 0.0);

	bm->targetspbiom = AllocInit2DArrayDouble(bm->nbox, bm->K_num_impacted_sp, 0.0);
	bm->TAC_trigger = AllocInit2DArrayDouble(3, bm->K_num_fisheries, 0.0);
	bm->TempCPUE = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->totcatch = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	bm->totCPUE = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);
	bm->totdiscards = AllocInit1DArrayDouble(bm->K_num_impacted_sp, 0.0);
	bm->totNewEffort = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);
	bm->TotOldCumEffort = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);
	bm->totOldEffort = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);

	bm->tscatchid = AllocInit1DArrayInt(bm->K_num_fished_sp, 0);
	bm->tsdiscardid = AllocInit1DArrayInt(bm->K_num_fished_sp, 0);

	// Not initialised.
	bm->tseffortid = (int *)i_alloc1d(bm->K_num_fisheries);
	bm->tseconid = (int *)i_alloc1d(bm->K_num_fished_sp);
	bm->tsMPAid = (int *)i_alloc1d(bm->K_num_fisheries);

	bm->pSPcheck = AllocInit2DArrayInt(bm->K_num_cohorts,bm->K_num_vert_sp, 0);

	/* Initialise fishery parameter arrays */

	for(b=0; b<bm->K_num_fisheries; b++){
		for(i=0; i<2; i++){
			bm->TAC_trigger[b][i] = 0;
		}
		bm->TAC_trigger[b][triggered_scalar_id] = 1.0;
	}

	/* Set-up market arrays */
	bm->MARKETprms = AllocInit3DArrayDouble(K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets, 0.0);
	bm->MARKETmonth = AllocInit3DArrayDouble(12,bm->K_num_fished_sp,bm->K_num_markets, 0.0);

	/* Set-up fuel arrays */
	bm->FUELprms = AllocInit1DArrayDouble(K_num_fuel_prm, 0.0);
	bm->FUELmonth = AllocInit1DArrayDouble(12, 0.0);


	/* Set-up assessment arrays */
	if(bm->tassessstart > bm->tstop)
		nyr = 1;
	else
		nyr = (int)floor(ROUNDGUARD + (((bm->tstop/86400.0) - bm->tassessstart)/365.0 + 1));

	//fprintf(llogfp,"nyr: %d, ROUNDGUARD: %e, bm->tstop: %e, bm->tassessstart: %e, bracket: %e\n", nyr, ROUNDGUARD , bm->tstop, bm->tassessstart, ((bm->tstop - bm->tassessstart)/365.0 + 1));

	/* Initialise assessment arrays */
	bm->EffortRecord = AllocInit3DArrayDouble(2,bm->K_num_fished_sp,nyr, 0.0);
	bm->CatchRecord = AllocInit4DArrayDouble(2,bm->K_num_cohorts,bm->K_num_fished_sp,nyr, 0.0);
	bm->NAssess = AllocInit2DArrayDouble(K_num_assess_prms,bm->K_num_fished_sp, 0.0);

	bm->NAssessNAME = (char **)c_alloc2d(20, K_num_assess_prms);
	setAssessNameID(bm);


	bm->SPid = AllocInit1DArrayInt(bm->K_num_impacted_sp, 0);
	bm->SPtoCATid = AllocInit1DArrayInt(bm->K_num_tot_sp, Not_fished_id);

	/* Set-up debugging arrays */
	totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
	totfluxout = bm->K_num_tot_sp + num_nut_flux_id; // Extra entries for nutrient fluxes


	if(totfluxout != not_tracking_flux)
		quit("Need to recode so that the defined value of not_tracking_flux (%d) equals K_num_tot_sp (%d) + num_nut_flux_id (%d)\n",
			not_tracking_flux, bm->K_num_tot_sp, num_nut_flux_id);

	/* Initialise debug arrays */
	bm->DebugInfo = AllocInit3DArrayDouble(Diagnostnlevel_id,nlevel_id,totout, 0.0);
	bm->DebugFluxInfo = AllocInit2DArrayDouble(2,totfluxout, 0.0);

	/* Set up performance measure arrays */
	bm->ecolindx = AllocInit1DArrayDouble(K_num_ecol_indx, 0.0);
	bm->harvestindx = AllocInit2DArrayDouble(K_num_harvest_indx, bm->K_num_fisheries, 0.0);
	bm->manageindx = AllocInit2DArrayDouble(K_num_manage_indx, bm->K_num_fisheries, 0.0);
	bm->econindx = AllocInit2DArrayDouble(K_num_econ_indx, bm->K_num_fisheries, 0.0);
	bm->portindx = AllocInit2DArrayDouble(K_num_port_indx, bm->K_num_ports, 0.0);


	/* Set up performance measure name arrays - the 20 is the length of the string and would
	need to be increased if the names of the code ids increased in size */
	bm->ecolindxNAME = (char **)c_alloc2d(20, K_num_ecol_indx);
	bm->harvestindxNAME = (char **)c_alloc2d(20, K_num_harvest_indx);
	bm->manageindxNAME = (char **)c_alloc2d(20, K_num_manage_indx);
	bm->econindxNAME = (char **)c_alloc2d(20, K_num_econ_indx);
	//bm->SUBFLEETeconindxNAME = (char **)c_alloc2d(20, K_sub_fleet_reporting);
	bm->SUBFLEETeconindxNAME = (char **)c_alloc2d(20, K_sub_fleet_params);

	bm->portindxNAME = (char **)c_alloc2d(20, K_num_port_indx);

	setEcolIndxNameID(bm);
	setHarvestIndxNameID(bm);
	setManageIndxNameID(bm);
	setEconIndxNameID(bm);
	setPortIndxNameID(bm);

	return;
}


/**
 *
 * \brief Check the size of the log file. If its too big create a now one.
 *
 *	This is critical code - can't be multithreaded.
 *
 */
FILE *checkLogFileSize(FILE *llogfp, MSEBoxModel *bm){

	struct stat buffer;
	FILE *fp;

	/* Might need to close the file and then open it after we have checked its size */
	/* Check the size of the diff file. */
	stat(bm->logFileName, &buffer);
	if (buffer.st_size > MAX_LOG_FILE_SIZE) {

		fflush(llogfp);
		fclose(llogfp);

		bm->logFileIndex++;

		sprintf(bm->logFileName, "log%d.txt", bm->logFileIndex);

		if( (fp=fopen(bm->logFileName,"w")) == NULL )
			quit("initLogFile: Can't open %s\n",bm->logFileName);

		return fp;

	}
	bm->logFile = llogfp;
	return llogfp;
}

/**
 *
 *	\brief Routine to initialise log file
 */
FILE * initLogFile(MSEBoxModel *bm)
{
    FILE *fp;
    char *fname = "log.txt";

    strcpy(bm->logFileName, "log.txt");
    bm->logFileIndex = 1;


    /* Create file */
    if( (fp=Util_fopen(bm, fname, "w")) == NULL )
    	quit("initLogFile: Can't open %s\n",fname);
    bm->logFile = fp;

	fprintf(fp, "#\n#Atlantis Version %s\n#\n#\n", ATLANTIS_REVISION);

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

/**
 * \brief Routine to initialise halt file
 *
 */void initHaltFile(MSEBoxModel *bm)
{
    FILE *fp;
    char *fname = "delete_to_halt_run";

    /* Create file */
    if( (fp=Util_fopen(bm, fname, "w")) == NULL )
	quit("initHaltFile: Can't open %s\n",fname);

	/* Close file so can be used by main loop */
	fclose(fp);

	return;
}

int checkArray(double **p, int sized, int entry_type, char *key)
{
	int returnValue = 0;
	int i;
	double sum, diff, base;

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

	return returnValue;
}

/**
 * \brief Routine to error check size of array as its read in
 *
 *	entry_type indicates what parameter assertion checks have to be made
 *	0 = none
 *	1 = values are 1 or 0 only (as is a flag)
 *	2 = values are [0,1]
 *	3 = values are [0,1] and sum of values is 1.0
 */
int readkeyprm_darray_checked(FILE *fp, int entry_type, char *key, double **p, int *size, int verifsize)
{
	int i = 0, sized = 0;
	double sum = 0, base = 0, diff = 0;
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



/**
 * \brief Routine to error check size of array as its read in
 *
 *	entry_type indicates what parameter assertion checks have to be made
 *	0 = none
 *	1 = values are 1 or 0 only (as is a flag)
 *	2 = values are [0,1]
 *	3 = values are [0,1] and sum of values is 1.0
 */
int readkeyprm_iarray_checked(FILE *fp, int entry_type, char *key, int **p, int *size, int verifsize)
{
	int i = 0, sized = 0;
	int ans = 1;

	ans = readkeyprm_iarray(fp, key, p, size);
	sized = *size;

	if( sized != verifsize ){
		quit("Array %s is wrong size (expecting %d and got %d as defined size from param file)\n", key, verifsize, sized);
		ans = 0;
	}
	else if ((sized != 1) && (verifsize > -2) && (verifsize < 1)){
		fprintf(stderr,"\n");
		warn("No verification of size possible for %s. Expected size is %d but an array of size %d was found.\n", key, verifsize, sized);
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
			if((*p)[i] != 0 && (*p)[i] != 1)
				quit("Entries in %s are supposed to be flag values (i.e. either 1 or 0), but %d entry is %d\n", key, i, (*p)[i]);
		}
		break;
	case proportion_check:
	case probability_check:
	case integer_check:
		/* Do nothing */
		break;
	default:
		quit("Check id for array check must be 0, 1, 2 or 3. You have set %d, so recode\n", entry_type);
		break;
	}

	return ans;
}


/**
 * \brief This routine makes one last call to textfiles before shutdown
 */
void Textfile_Dump(MSEBoxModel *bm, FILE *llogfp)
{
	if(do_biology)
		TotalAbundance(bm, bm->dt, -2, llogfp);
	if( do_manage && bm->flag_fisheries_on ){
		Report_Fisheries_Stats(bm, llogfp);
		Report_Annual_Fisheries_Stats(bm, llogfp);

		if( bm->flagecon_on ){
			Output_Econ_Indx(bm, llogfp);
			Output_EffortSchedule(bm);
			Output_Econ_Meas(bm);
			Output_Port_Meas(bm);
			Output_Trades(bm);
			Output_Indices(bm);
		}
	}

	return;
}

/**
 * \brief This routine calls the shutdown procedures
 *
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
	    f_free3d((float***)newwctr);
	    f_free3d((float***)newsedtr);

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
	    d_free3d((double***)newwctr);
	   	d_free3d((double***)newsedtr);
	    break;
	default:
	    quit("setupMSEBoxModel: Unknown size for FPTYPE\n");
    }
	i_free2d(bm->checkedalready);
	d_free2d(dvol);
	d_free3d(dtr);
    i_free1d(bm->nsboxes);
    i_free1d(bm->nsboxes_other);
    i_free1d(bm->nsboxes_intense);

    d_free1d(bm->init_scalar);
    d_free1d(bm->estBo);
    d_free2d(bm->portindx);
    c_free2d(bm->portindxNAME);

    d_free1d(bm->estinitpop);
    i_free1d(bm->SPtoCATid);
    d_free2d(bm->diagnost);
    i_free1d(bm->SPid);


    //c_free2d(bm->spSTRNAME);

	/* Free memory allocated for model variable info */
	printf("Freeing model variables\n");

	freeBMTracerInfo(bm);
	freeBMphysInfo(bm);
	freeBMFisheriesInfo(bm);
	freeBMEpiInfo(bm);
	freeBMDiagInfo(bm);



	/* Free library specific arrays */
    if(do_assess)
    	freeAssess(bm);
	freeEcology(bm);
	if(do_economics)
		freeEconomic(bm);
	freeFishery(bm);
	freePhysics(bm);


	/* If defined free up the CLAM module */
#ifdef _LINKCLAM
	if(do_CLAMLinkage){
		CLAM_Free(bm);
	}
#endif
	/* Free memory allocated for the geometry. */
	printf("Freeing box geometry\n");
	freeMSEBoxModelGeom(bm);

	/* Free biological arrays */
	printf("Freeing biological arrays\n");

	d_free2d(bm->SP_prms);
	d_free2d(bm->pSPeat);
	d_free2d(bm->pSP_SG_eat);

	d_free3d(bm->pSPageeat);
	d_free4d(bm->pSPFCeat);
	d_free4d(bm->pSPVERTeat);
	d_free2d(bm->pFLEET);
	d_free1d(bm->INVERT_PREYeaten);
	d_free2d(bm->INVERT_PREYeatenGlobal);
	d_free2d(bm->VERT_PREYeaten);
	d_free2d(bm->FSPB);
	d_free2d(bm->scaled_FSPB);
	d_free2d(bm->C_spVERT);
	d_free2d(bm->mum_spVERT);
	d_free2d(bm->scaled_mum_spVERT);
	i_free3d(bm->scaling_indices);
	d_free3d(bm->mS);

	d_free2d(bm->larvaldistrib);
	d_free4d(bm->connectivitymatrix);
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
	d_free2d(bm->totagepop);
	i_free1d(bm->regID);
	d_free2d(bm->reg_prop);
	d_free2d(bm->initreg_prop);
	d_free2d(bm->lastreg_prop);
	i_free1d(bm->PREYid);
	//d_free4d(bm->distribVERT);
	//d_free3d(bm->distribINVERT);
	d_free4d(bm->distrib);
	i_free1d(bm->tseconid);

	/* Free name arrays */
	printf("Freeing names\n");

	c_free2d(bm->spNAME);
	c_free2d(bm->fisheryNAME);

	/* Free fishery arrays  */
	printf("Freeing fisheries arrays\n");

	d_free2d(bm->calcMnum);
	d_free3d(bm->calcMnumPerPred);

	d_free2d(bm->calcMLinearMort);
	d_free2d(bm->calcMQuadMort);
	d_free2d(bm->calcMPredMort);


	d_free2d(bm->calcFnum);
	d_free2d(bm->calcNstart);
	d_free2d(bm->calcNstartPerPred);
	d_free2d(bm->FISHERYprms);
	i_free2d(bm->FISHERYtarget);
	d_free3d(bm->SP_FISHERYprms);
	d_free2d(bm->FishingResults);
	d_free2d(bm->FCcaught);
	d_free2d(bm->FCdiscard);;

	d_free3d(bm->FCcaughttemp);
	d_free2d(bm->FCcocatch);
	d_free3d(bm->FCtsCarryOver);
	d_free4d(bm->Catch);
	d_free4d(bm->CatchQueue);
	d_free4d(bm->CumCatch);
	d_free3d(bm->CumDiscards);
	d_free2d(bm->CumEffort);
	d_free3d(bm->CatchTS_agedistrib);
	d_free3d(bm->CatchTS_agedistribOrig);
	d_free3d(bm->DiscardTS_agedistrib);
	d_free3d(bm->DiscardTS_agedistribOrig);
	d_free3d(bm->Discards);
	d_free3d(bm->DependDiscardsTot);
	d_free2d(bm->Effort);
	d_free3d(bm->Effort_hdistrib);
	d_free2d(bm->EffortPenalty);
	d_free2d(bm->GhostEffort);
	d_free3d(bm->LastCatch);
	d_free2d(bm->fishstat);
	d_free1d(bm->DAScalc);
	d_free3d(bm->FFCDR);

	i_free2d(bm->FC_HABITATlike);

	/* These arrays are only allocated if the fisheries module is in use */
	if(bm->flag_fisheries_on)
	{
		d_free2d(bm->MPA);
		d_free4d(bm->MPAlist);
		d_free3d(bm->MPAendangeredlist);
		d_free2d(bm->MPAoverfishedlist);
		d_free3d(bm->POPchange);
	}

	d_free2d(bm->OldCumEffort);
	d_free2d(bm->OldEffort);
	i_free2d(bm->Port_Fishery);
	d_free2d(bm->Port_info);
	d_free2d(bm->Port_distance);
	d_free3d(bm->PortContrib);
	d_free2d(bm->totPortContrib);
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
	d_free1d(bm->TotCumRecCatch);
	d_free2d(bm->TotCumCatch);
	d_free2d(bm->TotOldCumCatch);
	d_free2d(bm->TotCumBiCatch);
	d_free2d(bm->TotCumDiscards);
	d_free2d(bm->TotOldCumDiscards);
	i_free2d(bm->inQuota);
	if(bm->LeverQueue)
		d_free3d(bm->LeverQueue);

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

    printf("Freeing functional group memory\n");
	freeFunctionalGroupMemory(bm);

    printf("Freeing physiochem property memory\n");
	freePhysioChemMemory(bm);

	return;

}

/**
 \brief This is the error message given if the input command is incorrect it also shows the correct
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

	printf("\nAtlantis version %s\n\n", ATLANTIS_REVISION);

    // Old code quit("Usage: bm -i input.nc dump -o output.nc -s summary.nc -g grow_eat.nc -c fishing.nc -d detailed_fishing.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -h harvest.prm -a assess.prm -e economics.prm\n\n Also check diagnostic_blank.nc appropriate bgm file present\n");
	
	printf("Usage: atlantis -i input.nc dump -o output.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -h harvest.prm -a assess.prm -e economics.prm -s functionGroupFile.prm [-d destinationFolder]\n\n Other output files will be generated automatically. Also check diagnostic_blank.nc appropriate bgm file present\n");
	printf("\nDestinationFolder - An optional parameter. If provided a new folder with this name will be create and all output files generated by Atlantis will be placed in this folder.");
	quit("\n");
}

void setkill()
{
    killed = 1;
}



int getArrayIndex(char **Array, int arrayLength, char *str)
{
	int index;

	for(index=0; index<arrayLength; index++)
	{
		if(strcmp(Array[index],str) == 0)
			return index;
	}
	return -1;
}

// Will allocate memory for the array as well.
int readArray(double **values, int size, char *valueStr, FILE *fp, int entry_type, char *key)
{
	int i;
	double val, lastval;
	int index = 0;
	int statedSize;

	lastval = 0;

	*values = (double *)malloc(size * sizeof(double));

	statedSize = atoi(valueStr);
	// Check that the file states the correct length array.
	if( statedSize < 0)
	{
		printf("statedSize = %d\n", statedSize);
		printf("readkeyprm_darray: Parameter array size format bad\n");
		quit("");
		return -1;
    }

	// Read in value until size is reached.
	for (i=0; i<size; ++i)
	{
		if(fscanf(fp,"%lf",&val) != 1 )
		{
			if ( i == 0 ) {
				printf("readkeyprm_darray: Can't read any array values for %s\n", key);
				return -1;
			}
			else {
				// not enough values - fill remainder with last value */
                printf("readkeyprm_darray: Filling to end of array %s with last value, %f (thought the array should be %d long)\n", key, lastval, size);
                for(; i<size; ++i)
					(*values)[i] = lastval;
				 break;
			}
		}
		else {
			// A single value was located, so populate the array */
			(*values)[i] = val;
			lastval = val;
		}
	}

	// Check the data is of the correct type.
	if(checkArray(values, size, entry_type, key))
		return index;

	return -1;
}

int compileRegExpression(regex_t *regBuffer, char *str)
{
	int returnValue;
	regBuffer->re_nsub = 1;
	returnValue = regcomp(regBuffer, str, REG_EXTENDED);

	if(returnValue != 0)
	{
		printf("error compiling regular expression");
		return -1;
	}
	return 0;
}

/**
 *	\brief This function will return guild id that matches the given name.
 */
int getGuildSpeciesIndex(MSEBoxModel *bm, char *speciesName)
{
	int index = -1;
	for(index = bm->K_num_vert_sp; index < bm->K_num_tot_sp; index++)
	{
		if(strcmp(bm->spNAME[index], speciesName) == 0)
		{
			return index;
		}
	}
	return -1;
}

/**
 *	\brief This function will return the species id that matches the given speciesStr.
 */

int getSpeciesIndex(MSEBoxModel *bm, char *speciesName)
{
	int index;

	for(index = 0; index < bm->K_num_vert_sp; index++)
	{
		if(strcmp(bm->spNAME[index], speciesName) == 0)
		{
			return index;
		}
	}
	return -1;
}

/**
 *	\brief This function will return the species id that matches the given speciesStr.
 */

int getFunctionalGroupIndex(MSEBoxModel *bm, char *speciesName)
{
	int index;

	for(index = 0; index < bm->K_num_tot_sp; index++)
	{
		//printf("%s vs %s\n", FunctGroupArray[index].groupCode, speciesName);
		if(strcmp(FunctGroupArray[index].groupCode, speciesName) == 0)
		{
			return index;
		}
	}
	return -1;
}


int valueCheck(char *paramString, double value, int checkType)
{
	double	base, diff;

	switch(checkType){
		case no_checking:
			/* No check necessary */
			break;
		case binary_check:
			/* flag value so either 1 or 0 */
			if(value != 0.0 && value != 1.0)
				quit("Error: flag %s must be either 1 or 0\n", paramString);
			break;
		case proportion_check:
			/* value must be between 0 and 1 */
			if(value < 0.0 && value > 1.0)
				quit("Error: flag %s must be between 0 and 1 (currently %f)\n",
				paramString,
				value);
			break;
		case integer_check:
			/* value must be integer */
			base = floor(value);
			diff = fabs(base - value);
			if(diff > 0)
				quit("Error: value of %s must be an integer (currently %f)\n",
				paramString,
				value);
			break;
		default:
			quit("Error: invalid entry_value must be set to 0, 1, 2, or 4, but current set to %d for %s (3 would indicate a sum which is of no use for single value entries)\n",
				value,
				paramString);
			break;
	}
	return 0;
}

/** Skip forward from the current file position to
  * the next line beginning with key, positioned at the character
  * immediately after the key.
  *
  * @param fp pointer to stdio FILE structure.
  * @param key keyname to locate in file.
  * @return non-zero if successful.
  */
int skipToKeyEndNoRewind(FILE *fp, char *key)
{
    int i;
    int len = (int)strlen(key);
    long fpos;
    char *s;
    char buf[MAXLINELEN];

    do {
		fpos = ftell(fp);
		s = fgets(buf,MAXLINELEN,fp);

		// If we have got to the end of the file return no find.
		if( s==NULL)
			return 0;

		/* Truncate the string at the first space after the key length.
		*/
		for (i=len; s && i<((int)strlen(buf)); ++i)
			if (isspace(buf[i])) {
				buf[i]='\000';
				break;
		}
	}
    while( s && strcmp(key,buf) != 0 );

    if( s == NULL ) {
		quit("skipToKeyEnd: key %s not found\n",key);
	return(0);
    }

    /* seek to character after key */
    if( fseek(fp,fpos+len,0) < 0 )
		return(0);

    return(1);
}



/**
 *	\brief These functions are to get around the issue that the economic input files
 *	use 'recfish' for the recfish_id parameter but the manage input files use 'REC'.
 *
 */

char *getFisheryName ( MSEBoxModel *bm, int fisheryIndex )
{
    if ( fisheryIndex == recfish_id )
        return "REC";
    return bm->fisheryNAME[fisheryIndex];
}

int getFisheryIndex ( MSEBoxModel *bm, char *strPtr )
{
    if ( strcmp ( strPtr, "REC" ) == 0 )
        return recfish_id;
    else
        return getArrayIndex ( bm->fisheryNAME, bm->K_num_fisheries, strPtr );
}


void outputTracerData(MSEBoxModel *bm, FILE *logfp)
{
	int b, k, i;

	for(i=0; i<bm->ntracer; i++) {
		/* Move water column data to model storage */
		for(b=0; b<bm->nbox; b++){
			for(k=0; k<bm->wcnz; k++){
				printf("bm->wctr[%d][%d][%d] = %.14f\n", b, k, i, bm->wctr[b][k][i]);
			}
		}
	}
}


/*
 * \brief Get the index of the given tracer
 *
 * return -1 if not found.
 */
int getTracerID(MSEBoxModel *bm, char *tracerName){
    int returnValue = -1;
    int i;

    for(i = 0; i < bm->ntracer; i++){
        if(strcmp(bm->tinfo[i].name, tracerName) == 0)
            return i;
    }

    return returnValue;
}

/**
 * \brief Return the scaling factor that should be used at this timestep.
 *
 *
 */
FPTYPE Get_Change_Scale(MSEBoxModel *bm, int num_changes, FPTYPE **changeArray) {

	int now_change, past_change, i;
	FPTYPE scale = 0.0, end_date, multB, multA, start, period;

	if ((bm->dayt >= changeArray[0][start_id]) && (changeArray[0][start_id] != 0)) {
		for (i = 0; i < num_changes; i++) {
			if (bm->dayt >= changeArray[i][start_id])
				now_change = i;
		}
		end_date = (changeArray[now_change][start_id] + changeArray[now_change][period_id]);
		past_change = now_change - 1;
		multA = changeArray[now_change][mult_id];
		if (now_change > 0)
			multB = changeArray[past_change][mult_id];
		else
			multB = 1.0;
		start = changeArray[now_change][start_id];
		period = changeArray[now_change][period_id] + small_num;

		if (end_date < bm->dayt)
			scale = multA;
		else {
			if (multA > multB)
				scale = multB + (multA - multB) * (bm->dayt - start) / period;
			else
				scale = multB - (multB - multA) * (bm->dayt - start) / period;
		}
	} else {
		scale = 1.0;
	}
	return scale;
}


/**
 * \brief Return the scaling factor that should be used at this timestep.
 *
 *
 */
FPTYPE Get_Accumulative_Change_Scale(MSEBoxModel *bm, int num_changes, FPTYPE **changeArray) {

	int changeIndex;
	FPTYPE scale = 1.0, end_date;

	for (changeIndex = 0; changeIndex < num_changes; changeIndex++) {

		if ((bm->dayt >= changeArray[changeIndex][start_id]) && (changeArray[0][start_id] != 0)) {

			end_date =  changeArray[changeIndex][start_id] +  changeArray[changeIndex][period_id];

			/* if the increase has finished then simply apply */
			if(bm->dayt >= end_date){
				scale = scale * changeArray[changeIndex][mult_id];
			}else{
				scale = scale * (changeArray[changeIndex][mult_id] * ((bm->dayt - changeArray[changeIndex][start_id]) / changeArray[changeIndex][period_id]));
			}
		}
	}
	return scale;
}



void Copy_Change_Values(MSEBoxModel *bm, double **originalArray, double **newArray, int size, double start, double period, double mult){

	int arrayIndex, i;
	int beenInserted = FALSE;

	/* Now copy the values across inserting the new value in the correct place.*/
	arrayIndex = 0;
	if (size > 1) {
		for (i = 0; i < size - 1; i++) {
			if (beenInserted == FALSE) {
				if (originalArray[i][start_id] > start) {
					/* insert the new values into the array here */
					newArray[arrayIndex][start_id] = start + bm->dayt;
					newArray[arrayIndex][period_id] = period;
					newArray[arrayIndex][mult_id] = mult;
					arrayIndex++;
					beenInserted = TRUE;
				}
			}
			newArray[arrayIndex][start_id] = originalArray[i][start_id];
			newArray[arrayIndex][period_id] = originalArray[i][period_id];
			newArray[arrayIndex][mult_id] = originalArray[i][mult_id];

			arrayIndex++;
		}
	}
	/* Make sure the value has been inserted else insert it at the end */
	if(beenInserted == FALSE) {
		newArray[arrayIndex][start_id] = start + bm->dayt;
		newArray[arrayIndex][period_id] = period;
		newArray[arrayIndex][mult_id] = mult;
	}
}

/**
 *	Open an Atlantis output file in the given destination folder.
 *
 */
FILE	*Util_fopen(MSEBoxModel *bm, const char *name, const char *mode){
	char fileName[BMSLEN];


	sprintf(fileName, "%s%s", bm->destFolder, name);
	return fopen(fileName,mode);
}

/**
 *	\brief - Wrapper around the ncopen function to check that a file with the given filename
 *	exists before ncopen is call.
 *
 *	@returns The FILE * pointer to the opened file.
 *
 *	@param name The name of the file to open
 *	@param mode The netcdf mode to use when opening the file. See the ncopen documentation
 *	for more information.
 *
 *
 */
int Util_ncopen(const char *destFolder, const char* name ,int mode){
	int fp;
	FILE *fileFp;
	char fileName[BMSLEN];

	sprintf(fileName, "%s%s", destFolder, name);
	//sprintf(fileName, "%s",  name);


	/**
	 *	Open the file to check that it exists if the mode is NC_NOWRITE.
	 *	The netcdf library should return an error if the file
	 *	does not exits but its spitting the dummy.
	 *
	 */
	if(mode == NC_NOWRITE){
		if((fileFp = fopen(fileName, "r")) == NULL)
			quit("fopen: Can't open netcdf model input data file %s\n",fileName);
		fclose(fileFp);
		/* Open the file */
		if( (fp=ncopen(fileName,mode)) < 0 )
		   quit("Util_ncopen: Can't open netcdf model input data file %s\n",fileName);
	}
	else{
		if( (fp=ncopen(fileName,mode)) < 0 ){
			return -1;
		}
			//quit("Util_ncopen: Can't create netcdf model input data file %s\n",fileName);

	}



	return fp;
}
