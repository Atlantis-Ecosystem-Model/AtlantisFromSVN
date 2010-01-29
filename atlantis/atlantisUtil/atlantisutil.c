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

	23-12-2008 Resized the following arrays:

	bm->mS = AllocInit3DArrayDouble(2, 4, bm->K_num_vert_sp, 0.0); to

	bm->mS = AllocInit2DArrayDouble(4, bm->K_num_vert_sp, 0.0); As the implicit
	mortality due to seabirds and fishing is now being combined into a single parameter.

	The age diet availability of invertebrates for consumption by vertebrates
	bm->pSPageeat = AllocInit3DArrayDouble(Not_age_specific_id, bm->K_num_cohorts, bm->K_num_vert_sp, 0.0); to:
	bm->pSPageeat = AllocInit3DArrayDouble(bm->K_num_tot_sp, bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	This means this array can be referenced by the groupCode instead of the AGE_PREY_id values.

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


	22-04-2009 Bec Gorton
	Removed the bm->fisheryParamNAME and SP_FISHERYprmsName arrays.
	Moved all the IO related functions to atIOUtil.c

	10-06-2009 Bec Gorton
	Added support for rolling log files. The log file will be closed when it gets larger
	than MAX_LOG_FILE_SIZE and a new one will be opened. The log file names are simply logD where D
	starts at 1 and is incremented when a new log file is opened.


	22-May-2009 Bec Gorton
	Changed the ncopen calls to use sjw_ncopen. This function checks that the
	netcdf file exits before calling ncopen which will crash if the file is not
	found.


	07-07-2009 Bec Gorton
	Moved the speciesParamStrings into this file - these are now setup in the atlantisUtil
	lib so they can be used in the fishery and management libs.
	Also started adding support for the fishery definition file to be read in. So there is now
	an additional command line argument - the fishery definition file. Useage now includes:
		-p fisheries.csv

	28-10-2009 Bec Gorton
	Changed array sizes and references to get rid of the K_num_fished_sp, K_num_impacted_sp
	and K_num_fishedTac references.

	30-10-2009 Bec Gorton
	Added the closeAtlantisOutputFile function.

	03-11-2009 Bec Gorton
	Removed the SPtoCATid array as these values are no longer required

	04-11-2009 Bec Gorton
	Merged in Beths bycatch incentive code - revision 961.

	05-11-2009 Bec Gorton
	Trunk merge 1064. Added support for the Q10 parameter to be specified for each functional group.

	14-12-2009 Bec Gorton
	Trunk merge 1424. Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.


	15-12-2009 Bec Gorton
	Trunk merge 1439 - Added the code to read in the clamlinkage input file.

	19-01-2010 Bec Gorton
	Removed the bm->PREYid array as its no longer used!
	Updated the headers that are included.
	Removed the code that read in the fstatistic_blank.nc netcdf file. This is replaced
	with a call to the harvest library to build the tracers as the biology tracers are now created.
	Moved the Distance_to_Port call into the Manage_init function so it can be private to the
	management library.
	Deleted the bm->SPnid2guild, bm->SPmove2guild and bm->PREYid arrays.
	The FFCDR array has been moved out of the bm and into the harvest library,
	( as have the bm->tscatchid, bm->tsdiscardid, bm->harvestindx, bm->harvestindxNAME and bm->TotCumCatch variables).

	29-01-2010 Bec Gorton
	Removed the bm->fisheryName array. How using the FisheryArray[nf].fisheryCode.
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
#include <sys/stat.h>
#include <atlantisboxmodel.h>
#include <atlantisutil.h>
#include <atecologylib.h>
#include <atHarvestLib.h>
#include <atManageLib.h>
#include <atImplementationLib.h>
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

int verbose = 0;
int fishtest = 0;
int killed = 0;
int do_biology = 0;
int do_physics = 0;
int do_assess = 0;
int do_manage = 0;
int do_economics = 0;
int do_CLAMLinkage = 0;
int not_tracking_flux;

FILE *logfp;
FILE *haltfp;

char **paramStrings;
char **cohortParamStrings;

/*************************************************************************************
 Basic model initialisation
 */
void setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm) {
	double cellvol = 0;
	int ij = 0, traceid = 0, den = 0, rn = 0, sn = 0, fgIndex = 0;
	int fid = 0, fid2 = 0, fid3 = 0, fid4 = 0, fid5 = 0, b = 0, k = 0, totname = 0, totnz = 0;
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
	if (argc < 18)
		Usage();
	while (--argc > 0) {
		if ((*++argv)[0] == '-') {
			switch ((*argv)[1]) {
			case 'i':
				if (argc < 3)
					Usage();
				strncpy(bm->ncIfname, *++argv, BMSLEN);
				bm->ncIfdump = atoi(*++argv);
				argc -= 2;
				break;
			case 'o':
				if (argc < 2)
					Usage();
				strncpy(bm->ncOfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'r':
				if (argc < 2)
					Usage();
				strncpy(bm->runprmIfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'f':
				if (argc < 2)
					Usage();
				strncpy(bm->forceIfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'p':
				if (argc < 2)
					Usage();
				strncpy(bm->physprmIfname, *++argv, BMSLEN);
				argc--;
				do_physics = 1;
				break;
			case 'b':
				if (argc < 2)
					Usage();
				strncpy(bm->bioprmIfname, *++argv, BMSLEN);
				argc--;
				do_biology = 1;
				break;
			case 'h':
				if (argc < 2)
					Usage();
				strncpy(bm->fishprmIfname, *++argv, BMSLEN);
				argc--;
				do_biology = 1;
				do_manage = 1;
				break;
			case 'a':
				if (argc < 2)
					Usage();
				strncpy(bm->assessprmIfname, *++argv, BMSLEN);
				argc--;
				do_assess = 1;
				break;
			case 'e':
				if (argc < 2)
					Usage();
				strncpy(bm->econprmIfname, *++argv, BMSLEN);
				argc--;
				do_economics = 1;
				break;
			case 'c':
				if (argc < 2)
					Usage();
				strncpy(bm->cabspot, *++argv, BMSLEN);
				argc--;
				break;
			case 's':
				if (argc < 2)
					Usage();
				strncpy(bm->functionGroupIfname, *++argv, BMSLEN);
				argc--;
				break;

			case 'q':
				if (argc < 2)
					Usage();
				strncpy(bm->fisheryIfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'w':
                if( argc < 2 ) Usage();
                do_CLAMLinkage = 1;
                strncpy(bm->CLAMLinkageprmIfname, *++argv,BMSLEN);
                argc--;
                break;
			default:
				Usage();
				break;
			}
		} else {
			Usage();
		}
	}

	//do_economics = 0;
	if (strcmp(bm->functionGroupIfname, "") == 0) {
		Usage();
	}

	if (strlen(bm->forceIfname) == 0) {
		Usage();
	}

	/* Get core part of output netcdf filenames */
	pdest = strstr(bm->ncOfname, endname);
	totname = (int) strlen(bm->ncOfname) - (int) strlen(pdest);

	// Create a string that stores the filename without the .nc part.
	strcpy(tempStr, bm->ncOfname);
	pdest = strstr(tempStr, endname);
	*pdest = '\0';

	strncpy(bm->ncOSumfname, bm->ncOfname, totname);
	sprintf(bm->startfname, "%s", bm->ncOSumfname);
	sprintf(bm->ncOSumfname, "%sTOT.nc", bm->ncOSumfname);
	strncpy(bm->ncOPCfname, bm->ncOfname, totname);
	sprintf(bm->ncOPCfname, "%sPROD.nc", bm->ncOPCfname);
	strncpy(bm->ncOFishfname, bm->ncOfname, totname);
	sprintf(bm->ncOFishfname, "%sTOTCATCH.nc", bm->ncOFishfname);
	strncpy(bm->ncODetFishfname, bm->ncOfname, totname);
	sprintf(bm->ncODetFishfname, "%sCATCH.nc", bm->ncODetFishfname);

	/* Check that all required arguments were present */
	if (!bm->ncIfname[0] || !bm->ncOfname[0] || !bm->runprmIfname[0] || !bm->forceIfname || !bm->fishprmIfname || !bm->assessprmIfname
			|| !bm->econprmIfname || !bm->ncODetFishfname[0] || !bm->ncOFishfname[0] || !bm->ncOSumfname[0] || !bm->ncOPCfname[0] || bm->ncIfdump < 0)
		Usage();

	/* Write arguments to parameter string */
	sprintf(bm->params, "%s -i %s %d -o %s -s %s -g %s -c %s -d %s -r %s -f %s", progname, bm->ncIfname, bm->ncIfdump, bm->ncOfname, bm->ncOSumfname,
			bm->ncOPCfname, bm->ncOFishfname, bm->ncODetFishfname, bm->runprmIfname, bm->forceIfname);
	if (do_biology) {
		char s[BMSLEN];
		sprintf(s, " -b %s", bm->bioprmIfname);
		strcat(bm->params, s);
		sprintf(s, " -h %s", bm->fishprmIfname);
		strcat(bm->params, s);
		if (do_assess) {
			char sa[BMSLEN];
			sprintf(sa, " -a %s", bm->assessprmIfname);
			strcat(bm->params, sa);
		}
		if (do_economics) {
			char sa[BMSLEN];
			sprintf(sa, " -e %s", bm->econprmIfname);
			strcat(bm->params, sa);
		}
	}

	if (do_physics) {
		char s[BMSLEN];
		sprintf(s, " -p %s", bm->physprmIfname);
		strcat(bm->params, s);
	}

	/* Create log file */
	if (!logfp)
		logfp = initLogFile(bm);

	/* Create halt file */
	initHaltFile(bm);

	/* Read the model run parameters */
	readRunParams(bm->runprmIfname, bm);

	/* Read in the functional group parameters */
	if (readFunctionalGroupInput(bm, bm->functionGroupIfname, logfp) == FALSE)
		quit("Failed to find functional group file\n");

	/* Read in theFishery parameters */
	if (readFisheryInput(bm, bm->fisheryIfname, logfp) == FALSE)
		quit("Failed to find Fishery definition file %s\n", bm->fisheryIfname);


	/*TODO: Fix so this isn't needed */
	FunctGroupArray[PWNguild_id].ageGroupGuilds[adult_id] = PWNguild_id;
	FunctGroupArray[PWNguild_id].ageGroupGuilds[juv_id] = jPWNguild_id;

	FunctGroupArray[CEPguild_id].ageGroupGuilds[adult_id] = CEPguild_id;
	FunctGroupArray[CEPguild_id].ageGroupGuilds[juv_id] = jCEPguild_id;

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE)
			FunctGroupArray[guild].groupType = AGE_STRUCTURED;
		else
			FunctGroupArray[guild].groupType = BIOMASS;
	}
	FunctGroupArray[PWNguild_id].groupType = AGE_STRUCTURED_BIOMASS;
	FunctGroupArray[CEPguild_id].groupType = AGE_STRUCTURED_BIOMASS;

	/* Get Physiochemical properties */
	assignPhysioChem(bm, logfp);

	/* Open input netCDF file */
	fid = sjw_ncopen(bm->ncIfname,NC_NOWRITE);

	/* Read the model geometry */
	ncattget(fid, NC_GLOBAL, "geometry", bm->geomIfname);

	readMSEBoxModelGeom(bm->geomIfname, bm);
	/* Echo geometry to stdout if verbose */
	if (verbose > 1)
		writeMSEBoxModelGeom(stdout, bm);

	printf("Read info on variables\n");

	/* Read the model variable info. Physical info must be first,
	 * as it reads the number of water column and sediment layers
	 * from the input netCDF file
	 */
	readBMphysInfo(fid, bm);
	readBMTracerInfo(fid, bm);
	readBMEpiInfo(fid, bm);

	/* Allocate memory for variables. Note that the casts (FPTYPE ***)
	 * are only needed to supress compiler warnings. Note also that the
	 * allocation routines used here have parameter ordering opposite
	 * to the way that the arrays are accessed. Thus if we want a
	 * 3d array X, accessed X[k][j][i] (i varies fastest), then we say
	 * X = ...alloc3d(ni,nj,nk), where ni is the number of elements
	 * in the i dimension etc.
	 */
	bm->nom_dz = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->dz = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->wctr = (FPTYPE ***) alloc3d(bm->ntracer, bm->wcnz, bm->nbox);
	bm->sedtr = (FPTYPE ***) alloc3d(bm->ntracer, bm->sednz, bm->nbox);
	bm->epi = (FPTYPE **) alloc2d(bm->nepi, bm->nbox);
	bm->vol = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->por = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->hddrain = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->hdpool = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->efluxes = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->vfluxes = (FPTYPE **) alloc2d(bm->wcnz + bm->sednz, bm->nbox);
	bm->vvdistrib = (FPTYPE ****) alloc4d(bm->wcnz, bm->K_num_cohorts, bm->K_num_tot_sp, bm->nbox);

	/* Set up pointers to data from each box */
	for (b = 0; b < bm->nbox; b++) {
		int k;
		bm->boxes[b].tr = bm->wctr[b];
		bm->boxes[b].sm.tr = bm->sedtr[b];
		bm->boxes[b].epi = bm->epi[b];
		bm->boxes[b].volume = bm->vol[b];
		bm->boxes[b].sm.volume = bm->vol[b] + bm->wcnz;
		bm->boxes[b].dz = bm->dz[b];
		bm->boxes[b].sm.dz = bm->dz[b] + bm->wcnz;
		bm->boxes[b].hdsource = bm->hddrain[b];
		bm->boxes[b].sm.hdsource = bm->hddrain[b] + bm->wcnz;
		bm->boxes[b].hdsink = bm->hdpool[b];
		bm->boxes[b].sm.hdsink = bm->hdpool[b] + bm->wcnz;
		bm->boxes[b].eflux = bm->efluxes[b];
		bm->boxes[b].vflux = bm->vfluxes[b];
		bm->boxes[b].sm.eflux = bm->efluxes[b] + bm->wcnz;
		bm->boxes[b].sm.vflux = bm->vfluxes[b] + bm->wcnz;
		bm->boxes[b].vert_vdistrib = bm->vvdistrib[b];
		for (k = 0; k < bm->wcnz; k++) {
			/* Set water column porosity values to 1 */
			bm->por[b][k] = 1.0;
		}
		/* Set sediment porosity */
		k = bm->boxes[b].sm.topk;
		bm->boxes[b].sm.porosity = bm->por[b] + bm->wcnz;

	}

	totnz = bm->wcnz + bm->sednz;

	/* Read data */
	printf("Read in starting data\n");

	readBMphysData(fid, bm->ncIfdump, bm, logfp);
	readBMTracerData(fid, bm->ncIfdump, bm);
	readBMEpiData(fid, bm->ncIfdump, bm);

	/* Close input netCDF file */
	ncclose(fid);

	/* Initialise vert_vdistrib */
	set_up_vvdistrib(bm);

	/* Allocate the harvest FStat tracer arrays */
	Harvest_Allocate_FStat_Arrays(bm);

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
	fid = sjw_ncopen(bm->ncOfname,NC_WRITE);
	if (fid == -1) {
		/* File doesn't exist so will have to create it later */
	} else if (!bm->flagreusefile) {
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOfname);
	}

	/* Open the fisheries output file */
	if (bm->fishout) {
		printf("Create fisheries output file\n");

		/* Overall fisheries data */
		ncopts = 0;
		fid2 = sjw_ncopen(bm->ncOFishfname,NC_WRITE);
		if (fid2 == -1) {
			/* File doesn't exist so will have to create it later */
		} else if (!bm->flagreusefile) {
			/* File does exist and don't want to replace or re-use it */
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOFishfname);
		}

		/* Detailed fisheries output file */
		ncopts = 0;
		fid5 = sjw_ncopen(bm->ncODetFishfname,NC_WRITE);
		if (fid5 == -1) {
			/* File doesn't exist so will have to create it later */
		} else if (!bm->flagreusefile) {
			/* File does exist and don't want to replace or re-use it */
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncODetFishfname);
		}
	}

	/* Open the summary output file */
	printf("Create summary output file\n");
	ncopts = 0;
	fid3 = sjw_ncopen(bm->ncOSumfname,NC_WRITE);
	if (fid3 == -1) {
		/* File doesn't exist so will have to create it later */
	} else if (!bm->flagreusefile) {
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOSumfname);
	}

	/* Open the growth/consumption output file */
	printf("Create growth and consumption output file\n");
	ncopts = 0;
	fid4 = sjw_ncopen(bm->ncOPCfname,NC_WRITE);
	if (fid4 == -1) {
		/* File doesn't exist so will have to create it later */
	} else if (!bm->flagreusefile) {
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOPCfname);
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
	bm->checkedalready = (int **) i_alloc2d(totnz, bm->nbox);
	for (b = 0; b < bm->nbox; b++) {
		for (k = 0; k < totnz; k++) {
			bm->checkedalready[b][k] = 0;
		}
	}
	tempsalt_init(bm);
	printf("Initialise physics\n");

	/* Initialise the physics */

	//TODO: Move this all into one function.
	bm->HowFar = 0;
	bm->QofY = 0;

	if (do_physics) {
		initPhysics(bm);

		/* Set transport arrays for tracer and volume changes to zero */
		dvol = AllocInit2DArrayDouble(bm->wcnz, bm->nbox, 0.0);
		dtr = AllocInit3DArrayDouble(bm->ntracer, bm->wcnz, bm->nbox, 0.0);
	}

	/* Read the bottom stress data, hydrodynamic time units, from timeseries unless supplied
	 initial conditons file */
	if (!bm->supplied_stress) {
		if (bm->resuspension)
			read_bm_ts(bm, "BottomStress", &bm->stress, bm->hd.t_units, "nxsbs", "1", &bm->stress_id, quit);
		else
			read_bm_ts(bm, "BottomStress", &bm->stress, bm->hd.t_units, "nxsbs", "1", &bm->stress_id, warn);
	}
	bm->first_box = -1;
	bm->last_box = -1;
	for (b = 0; b < bm->nbox; b++) {
		/* Store initial stress values if not already loaded */

		if (!bm->supplied_stress) {
			/* FIX - if not supplied in initial conditions file then
			 need to have it so that if stress file is there than
			 read in otherwise set to zero  i.e. need to base it on
			 outcome of above call. */

			if (bm->resuspension)
				bm->boxes[b].stress = tsEvalXY(bm->stress, bm->stress_id, bm->hd.t, bm->boxes[b].inside.x, bm->boxes[b].inside.y);
			else
				bm->boxes[b].stress = 0.0;
		}

		/* Get box id number for first non-boundasry box of the model */
		if ((bm->boxes[b].type != BOUNDARY) && (bm->first_box < 0)) {
			bm->first_box = b;
			bm->top_layer = bm->boxes[b].nz - 1;
		}

		if ((bm->boxes[b].type != BOUNDARY) && (b > bm->last_box)) {
			bm->last_box = b;
		}

	}

	printf("allocating memory\n");
	/* Initialise remaining BoxModel arrays */
	AllocateArrayMemory(bm, logfp);

	/* Initialise year (set -1 here so update to 0 by first Annual_Fisheries_Mgmt) */
	bm->thisyear = -1;

	/* Initialise the biology */
	if (do_biology) {

		initBiology(bm, logfp);

		/* Setup the harvest model */
		Harvest_Init(bm, logfp);

		/* Setup the management implementation model */
		initImplementation(bm, logfp);

		/* Initialise management model */
		Manage_Init(bm, logfp);
		//quit("");

		if (bm->need_pops)
			initPopulations(bm, logfp);

	//	if (do_manage) {
			/* Determine distance from fishing sites to ports */
		//	Distance_to_Port(bm);
		//}
		if (do_assess) {
			/* Initialise assessment model */
			initAssess(bm, logfp);
		}

		if (do_economics) {
			/* Initialise economics model */
			initEconomic(bm, logfp);
		}
	}

	/* Open the general tracer output file */
	printf("Create general output file\n");
	ncopts = 0;
	if (fid == -1) {
		/* Create file */
		fid = createBMDataFile(bm->ncOfname, bm, 0);
		bm->ncOfdump = 0;
	} else if (bm->flagreusefile == 2) {
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid);
		fid = createBMDataFile(bm->ncOfname, bm, 0);
		bm->ncOfdump = 0;
	} else if (bm->flagreusefile == 1) {
		/* File does exist - check dimension lengths */
		ncopts = NC_VERBOSE;
		ncdiminq(fid, ncdimid(fid, "b"), NULL, &n);
		if (n != bm->nbox)
			quit("setupMSEBoxModel: general output file has wrong number of boxes\n");
		ncdiminq(fid, ncdimid(fid, "z"), NULL, &n);
		if (n != bm->wcnz + bm->sednz)
			quit("setupMSEBoxModel: general output file has wrong total number of layers\n");
		/* Check all variables are present */
		for (n = 0; n < bm->ntracer; n++) {
			if (!bm->tinfo[n].dtype) {
				if ((ncvarid(fid, bm->tinfo[n].name) < 0))
					quit("setupMSEBoxModel: general output file doesn't have %s\n", bm->tinfo[n].name);
			}
		}
		for (n = 0; n < bm->nepi; n++) {
			if (!bm->einfo[n].dtype) {
				if (ncvarid(fid, bm->einfo[n].name) < 0)
					quit("setupMSEBoxModel: general output file doesn't have %s\n", bm->einfo[n].name);
			}
		}

		/* Find out highest dump so far */
		ncdiminq(fid, ncdimid(fid, "t"), NULL, &n);
		bm->ncOfdump = n;
	} else {
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOfname);
	}
	bm->ncOfid = fid;

	/* Open the fisheries output files */
	if (bm->fishout) {
		printf("Create fisheries output file\n");

		/* Overall fisheries output file */
		ncopts = 0;
		if (fid2 == -1) {
			fid2 = createBMDataFile(bm->ncOFishfname, bm, 1);
			bm->ncOfishdump = 0;
		} else if (bm->flagreusefile == 2) {
			/* Create file anew */
			ncopts = NC_CLOBBER;
			ncclose(fid2);
			fid2 = createBMDataFile(bm->ncOFishfname, bm, 1);
			bm->ncOfishdump = 0;
		} else if (bm->flagreusefile == 1) {
			/* File does exist - check dimension lengths */
			ncopts = NC_VERBOSE;
			ncdiminq(fid2, ncdimid(fid2, "b"), NULL, &n);
			if (n != bm->nbox)
				quit("setupMSEBoxModel: fisheries output file has wrong number of boxes\n");
			/* Check all variables are present */
			for (n = 0; n < bm->nfstat; n++) {
				if (bm->finfo[n].dtype == 1) {
					if (ncvarid(fid2, bm->finfo[n].name) < 0)
						quit("setupMSEBoxModel: fisheries output file doesn't have %s\n", bm->finfo[n].name);
				}
			}

			/* Find out highest dump so far */
			ncdiminq(fid2, ncdimid(fid2, "t"), NULL, &n);
			bm->ncOfishdump = n;
		} else {
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOFishfname);
		}
		bm->ncOfishfid = fid2;
		ncopts = NC_VERBOSE | NC_FATAL;

		/* Detailed fisheries output file */
		ncopts = 0;
		if (fid5 == -1) {
			fid5 = createBMDataFile(bm->ncODetFishfname, bm, 3);
			bm->ncOdetfishdump = 0;
		} else if (bm->flagreusefile == 2) {
			/* Create file anew */
			ncopts = NC_CLOBBER;
			ncclose(fid5);
			fid5 = createBMDataFile(bm->ncODetFishfname, bm, 3);
			bm->ncOdetfishdump = 0;
		} else if (bm->flagreusefile == 1) {
			/* File does exist - check dimension lengths */
			ncopts = NC_VERBOSE;
			ncdiminq(fid5, ncdimid(fid5, "b"), NULL, &n);
			if (n != bm->nbox)
				quit("setupMSEBoxModel: detailed fisheries output file has wrong number of boxes\n");
			/* Check all variables are present */
			for (n = 0; n < bm->nfstat; n++) {
				if (bm->finfo[n].dtype == 3) {
					if (ncvarid(fid5, bm->finfo[n].name) < 0)
						quit("setupMSEBoxModel: detailed fisheries output file doesn't have %s\n", bm->finfo[n].name);
				}
			}
			/* Find out highest dump so far */
			ncdiminq(fid5, ncdimid(fid5, "t"), NULL, &n);
			bm->ncOdetfishdump = n;
		} else {
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncODetFishfname);
		}
		bm->ncOdetfishfid = fid5;
		ncopts = NC_VERBOSE | NC_FATAL;
	}

	/* Open the summary output file */
	printf("Create summary output file\n");
	ncopts = 0;
	if (fid3 == -1) {
		fid3 = createBMSummaryDataFile(bm->ncOSumfname, bm);
		bm->ncOsumdump = 0;
	} else if (bm->flagreusefile == 2) {
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid3);
		fid3 = createBMSummaryDataFile(bm->ncOSumfname, bm);
		bm->ncOsumdump = 0;
	} else if (bm->flagreusefile) {
		/* File does exist - check dimension lengths */
		ncopts = NC_VERBOSE;
		ncdiminq(fid3, ncdimid(fid3, "b"), NULL, &n);
		if (n != bm->nbox)
			quit("setupMSEBoxModel: summary output file has wrong number of boxes\n");

		/* Check all variables are present */
		for (n = 0; n < bm->ntracer; n++) {
			if (bm->tinfo[n].sumtype) {
				if (ncvarid(fid3, bm->tinfo[n].name) < 0)
					quit("setupMSEBoxModel: summary output file doesn't have %s\n", bm->tinfo[n].name);
			}
		}
		for (n = 0; n < bm->nepi; n++) {
			if (bm->einfo[n].sumtype) {
				if (ncvarid(fid3, bm->einfo[n].name) < 0)
					quit("setupMSEBoxModel: summary output file doesn't have %s\n", bm->einfo[n].name);
			}
		}

		/* Find out highest dump so far */
		ncdiminq(fid3, ncdimid(fid3, "t"), NULL, &n);
		bm->ncOsumdump = n;
	} else {
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOSumfname);
	}
	bm->ncOsumfid = fid3;
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Open the growth/consumption tracer output file */
	printf("Create growth and consumption output file\n");
	ncopts = 0;
	if (fid4 == -1) {
		/* Create file */
		fid4 = createBMDataFile(bm->ncOPCfname, bm, 2);
		bm->ncOpcdump = 0;

	} else if (bm->flagreusefile == 2) {
		/* Create file anew */
		ncopts = NC_CLOBBER;
		ncclose(fid4);
		fid4 = createBMDataFile(bm->ncOPCfname, bm, 2);
		bm->ncOpcdump = 0;
	} else if (bm->flagreusefile == 1) {
		/* File does exist - check dimension lengths */
		ncopts = NC_VERBOSE;
		ncdiminq(fid4, ncdimid(fid4, "b"), NULL, &n);
		if (n != bm->nbox)
			quit("setupMSEBoxModel: growth and consumption output file has wrong number of boxes\n");
		ncdiminq(fid4, ncdimid(fid4, "z"), NULL, &n);
		if (n != bm->wcnz + bm->sednz)
			quit("setupMSEBoxModel: growth and consumption output file has wrong total number of layers\n");
		/* Check all variables are present */
		for (n = 0; n < bm->ntracer; n++) {
			if (bm->tinfo[n].dtype == 2) {
				if ((ncvarid(fid4, bm->tinfo[n].name) < 0))
					quit("setupMSEBoxModel: general output file doesn't have %s\n", bm->tinfo[n].name);
			}
		}
		for (n = 0; n < bm->nepi; n++) {
			if (bm->einfo[n].dtype == 2) {
				if (ncvarid(fid4, bm->einfo[n].name) < 0)
					quit("setupMSEBoxModel: general output file doesn't have %s\n", bm->einfo[n].name);
			}
		}

		/* Find out highest dump so far */
		ncdiminq(fid4, ncdimid(fid4, "t"), NULL, &n);
		bm->ncOpcdump = n;
	} else {
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOPCfname);
	}
	bm->ncOpcfid = fid4;
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Check for cryptic biomass */
	boundary_check(bm, logfp);

	/* Now everything initialised if you skip biology set do_biology and do_physics == 0 */
	if (bm->flag_skip_biol) {
		do_biology = 0;
	}
	if (bm->flag_skip_phys) {
		do_physics = 0;
	}

	/* Read in the CLAMLinkage input file */
//	if(do_CLAMLinkage){
//	    readCLAMLinkParams(bm, bm->CLAMLinkageprmIfname);
//	}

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
	for (b = 0; b < bm->nbox; b++) {
		for (k = 0; k < bm->wcnz; k++) {
			/* Set water column porosity values to 1 */

			for(sp = 0; sp < bm->K_num_tot_sp; sp++){
				/* The mobile groups */
				if(FunctGroupArray[sp].isMobile == TRUE){
					for(ij = 0; ij < FunctGroupArray[sp].numCohorts; ij++){
						if (bm->boxes[b].type != BOUNDARY) {
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0 / bm->boxes[b].nz;
						} else {
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
						}
					}
					/* Now the rest of the cohort slots are set to 0 just in case */
					for(ij = FunctGroupArray[sp].numCohorts; ij < bm->K_num_cohorts; ij++){
						bm->boxes[b].vert_vdistrib[sp][ij][k] = 0;
					}
				}
				else{
					for (ij = 0; ij < FunctGroupArray[sp].numCohorts; ij++) {
						/* Put everything else in bottom of the water column as sediment associated */
						if (!k)
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
						else
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 0.0;
					}
					for (ij = K_num_invageclass; ij < bm->K_num_cohorts; ij++) {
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
void AllocateArrayMemory(MSEBoxModel *bm, FILE *llogfp) {
	int prey = 0, i = 0, b = 0, nyr = 0, nid = 0, totout = 0, totfluxout = 0, nreg = 0;

	/* Initialise MSEBoxModel arrays */

	bm->pSPageeat = AllocInit3DArrayDouble(bm->K_num_tot_sp, bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	bm->pSPFCeat = AllocInit4DArrayDouble(2, 2, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->pSPVERTeat = AllocInit4DArrayDouble(2, 2, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->pFLEET = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->distrib = AllocInit4DArrayDouble(bm->K_num_tot_sp, 2, 4, bm->nbox, 0.0);
	bm->VERT_PREYeaten = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	bm->FSPB = AllocInit2DArrayDouble(bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	bm->mS = AllocInit3DArrayDouble(2, 4, bm->K_num_tot_sp, 0.0);
	bm->recruit_hdistrib = AllocInit2DArrayDouble(bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->refuge_status = AllocInit3DArrayDouble(2, bm->nbox, bm->K_num_tot_sp, 1.0);

	bm->NutsProd = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
	bm->NutsProdGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);
	bm->NutsLost = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
	bm->NutsLostGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);
	bm->DetritusProd = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
	bm->DetritusProdGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);
	bm->DetritusLost = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
	bm->DetritusLostGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);

	bm->HABITATlike = AllocInit3DArrayInt(bm->K_num_cover_types, 2, bm->K_num_tot_sp, 0);
	bm->stock_struct = AllocInit2DArrayInt(bm->K_num_tot_sp, bm->nbox, 0);
	bm->v_stock_struct = AllocInit2DArrayInt(bm->K_num_tot_sp, bm->wcnz, 0);

	prey = bm->K_num_vert_sp + bm->K_num_tot_sp;
	//bm->SPnid2guild = AllocInit1DArrayInt(prey, 0);
	//bm->SPmove2guild = AllocInit1DArrayInt(K_num_inv_move, 0);

	bm->coveramt = AllocInit2DArrayDouble(bm->nbox, bm->K_num_cover_types, 0.0);

	bm->totinitpop = AllocInit1DArrayDouble(bm->K_num_tot_sp + 1, 0.0); // The +1 is for DIN
	bm->totfishpop = AllocInit1DArrayDouble(bm->K_num_tot_sp + 1, 0.0); // The +1 is for DIN

	//bm->PREYid = AllocInit1DArrayInt(K_num_prey, 0);

	/* Set up group and fisheries name arrays - the 15 is the length of the string and would
	need to be increased if the fisheries or group code ids increased in size */
	bm->spNAME =  (char **)c_alloc2d(15, bm->K_num_tot_sp+1);	// The +1 is for DIN
	bm->fisheryParamNAME =  (char **)c_alloc2d(25, tot_fisheries_prms);

	setspNameID(bm);
	/* Overall fishery parameter arrays - values are passed to these directly
	 during parameter readin so can't be set further down with all the other
	 arrays (whose size is dependent on parameters, so can't do those until
	 after the parameter read */
	/* Fishery specific parameters */
	bm->FISHERYprms = AllocInit2DArrayDouble(tot_fisheries_prms, bm->K_num_fisheries, 0.0);
	/* Species specific fishery parameters */
	bm->SP_FISHERYprms = AllocInit3DArrayDouble(tot_sp_specif_fishing_prms, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);



	/* Set up arrays for fisheries processes and parameters. */
	if (bm->K_num_reg > bm->K_num_stocks_per_sp)
		nreg = bm->K_num_reg;
	else
		nreg = bm->K_num_stocks_per_sp;

	nid = DiscardsAtAge_result_id + 1;
	bm->estBo = 0; // Set this way here so read in correctly in readModelFCParameter(), which needs zeroed pointed to allocate correctly

	bm->FishingResults = AllocInit2DArrayDouble(nid,bm->K_num_fisheries, 0.0);
	bm->FCcaught = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_tot_sp);
	bm->FCdiscard = (double **)d_alloc2d(bm->K_num_cohorts,bm->K_num_tot_sp);
	bm->FCcaughttemp = (double ***)d_alloc3d(bm->K_num_cohorts,bm->K_num_fisheries,bm->K_num_tot_sp);
	bm->FCcocatch = AllocInit2DArrayDouble(bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
	bm->FCtsCarryOver = AllocInit3DArrayDouble(bm->K_num_tot_sp, 2, bm->nbox+1+bm->K_num_stocks_per_sp, 0.0);

	bm->calcMnum = AllocInit2DArrayDouble(3, bm->K_num_tot_sp, 0.0);
	bm->calcMnumPerPred = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->calcMLinearMort = AllocInit2DArrayDouble(3, bm->K_num_tot_sp,0.0);
	bm->calcMQuadMort = AllocInit2DArrayDouble(3, bm->K_num_tot_sp,0.0);
	bm->calcMPredMort = AllocInit2DArrayDouble(3, bm->K_num_tot_sp,0.0);

	bm->calcFnum = AllocInit2DArrayDouble(3, bm->K_num_tot_sp, 0.0);
	bm->calcNstart = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);
	bm->calcNstartPerPred = AllocInit2DArrayDouble(2, bm->K_num_tot_sp, 0.0);

	bm->Catch =  AllocInit4DArrayDouble(bm->wcnz, bm->K_num_fisheries, bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->CatchQueue =  AllocInit4DArrayDouble(bm->K_num_catchqueue, bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);


	bm->CumCatch = AllocInit4DArrayDouble(bm->wcnz, bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);
	bm->CumDiscards = AllocInit3DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);
	bm->CumEffort = AllocInit2DArrayDouble(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->CatchTS_agedistrib = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fished_sp, bm->K_num_fisheries, 0.0);
	bm->CatchTS_agedistribOrig = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fished_sp, bm->K_num_fisheries, 0.0);
	bm->DAScalc = AllocInit1DArrayDouble(bm->K_num_tot_sp, 0.0);
	bm->DiscardTS_agedistrib = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fished_sp, bm->K_num_fisheries, 0.0);
	bm->DiscardTS_agedistribOrig = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fished_sp, bm->K_num_fisheries, 0.0);
	bm->Discards = AllocInit3DArrayDouble(bm->K_num_fisheries, bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->Effort = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->Effort_hdistrib = AllocInit3DArrayDouble(K_num_effort_entries, bm->K_num_fisheries, bm->nbox, 0.0); // 12 months + one entry for today_effort and one entry for calc_effort
	bm->EffortPenalty = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->estinitpop = AllocInit1DArrayDouble(bm->K_num_tot_sp, 0.0);

	bm->GhostEffort = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	//bm->FFCDR = AllocInit3DArrayDouble(bm->K_num_cohorts, bm->K_num_fisheries, bm->K_num_impacted_sp, 0.0 );

	bm->LastCatch = AllocInit3DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->FC_HABITATlike = AllocInit2DArrayInt(bm->K_num_cover_types, bm->K_num_fisheries, 0);

	bm->FISHERYtarget = AllocInit2DArrayInt(bm->K_num_fished_sp, bm->K_num_fisheries, 0);
	bm->OldCumEffort = AllocInit2DArrayDouble(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->OldEffort = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);

	bm->Port_Fishery = AllocInit2DArrayInt(bm->K_num_ports, bm->K_num_fisheries, 0);
	bm->Port_info = AllocInit2DArrayDouble(K_num_port_prm, bm->K_num_ports, 0.0);
	bm->Port_distance = AllocInit2DArrayDouble(bm->nbox, bm->K_num_ports, 0.0);
	bm->PortContrib = AllocInit3DArrayDouble(2, bm->nbox, bm->K_num_fisheries, 0.0);
	bm->totPortContrib = AllocInit2DArrayDouble(2, bm->K_num_fisheries, 0.0);

	// Not initialised.
	bm->RecCatch = (FPTYPE **) alloc2d(bm->K_num_tot_sp, bm->nbox);
	bm->RegionalData = AllocInit3DArrayDouble(2, nreg, bm->K_num_tot_sp, 1.0);

	// The following are used but were never set.
	bm->SizeCatch = AllocInit4DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);
	bm->SizeDiscard = AllocInit4DArrayDouble(bm->nbox, bm->K_num_fisheries, bm->K_num_cohorts, bm->K_num_tot_sp, 0.0);

	bm->targetspbiom = AllocInit2DArrayDouble(bm->nbox, bm->K_num_tot_sp, 0.0);
	bm->TAC_trigger = AllocInit2DArrayDouble(3, bm->K_num_fisheries, 0.0);
	bm->TempCPUE = AllocInit2DArrayDouble(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->totcatch = AllocInit1DArrayDouble(bm->K_num_fished_sp, 0.0);
	bm->totCPUE = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);
	bm->totdiscards = AllocInit1DArrayDouble(bm->K_num_tot_sp, 0.0);
	bm->totNewEffort = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);
	bm->TotOldCumEffort = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);
	bm->totOldEffort = AllocInit1DArrayDouble(bm->K_num_fisheries, 0.0);

	// Not initialised.
	bm->tseffortid = (int *) i_alloc1d(bm->K_num_fisheries);
	bm->tseconid = (int *) i_alloc1d(bm->K_num_fished_sp);
	bm->tsMPAid = (int *) i_alloc1d(bm->K_num_fisheries);

	bm->pSPcheck = AllocInit2DArrayInt(bm->K_num_cohorts, bm->K_num_tot_sp, 0);

	/* Initialise fishery parameter arrays */

	for (b = 0; b < bm->K_num_fisheries; b++) {
		for (i = 0; i < 2; i++) {
			bm->TAC_trigger[b][i] = 0;
		}
		bm->TAC_trigger[b][triggered_scalar_id] = 1.0;
	}

	/* Set-up market arrays */
	bm->MARKETprms = AllocInit3DArrayDouble(K_num_market_prm, bm->K_num_fished_sp, bm->K_num_markets, 0.0);
	bm->MARKETmonth = AllocInit3DArrayDouble(12, bm->K_num_fished_sp, bm->K_num_markets, 0.0);

	/* Set-up fuel arrays */
	bm->FUELprms = AllocInit1DArrayDouble(K_num_fuel_prm, 0.0);
	bm->FUELmonth = AllocInit1DArrayDouble(12, 0.0);

	/* Set-up assessment arrays */
	if (bm->tassessstart > bm->tstop)
		nyr = 1;
	else
		nyr = (int) floor(ROUNDGUARD + ((bm->tstop - bm->tassessstart) / (86400.0 * 365.0) + 1));

	/* Initialise assessment arrays */
	bm->EffortRecord = AllocInit3DArrayDouble(2, bm->K_num_fished_sp, nyr, 0.0);
	bm->CatchRecord = AllocInit4DArrayDouble(2, bm->K_num_cohorts, bm->K_num_fished_sp, nyr, 0.0);
	bm->NAssess = AllocInit2DArrayDouble(K_num_assess_prms, bm->K_num_fished_sp, 0.0);

	bm->NAssessNAME = (char **) c_alloc2d(20, K_num_assess_prms);
	setAssessNameID(bm);

	bm->SPid = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);

	/* Set-up debugging arrays */
	totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
	totfluxout = bm->K_num_tot_sp + num_nut_flux_id; // Extra entries for nutrient fluxes
	not_tracking_flux = totfluxout;

	if (totfluxout != not_tracking_flux)
		quit("Need to recode so that the defined value of not_tracking_flux (%d) equals K_num_tot_sp (%d) + num_nut_flux_id (%d)\n",
				not_tracking_flux, bm->K_num_tot_sp, num_nut_flux_id);

	/* Set up performance measure arrays */
	bm->ecolindx = AllocInit1DArrayDouble(K_num_ecol_indx, 0.0);

	bm->manageindx = AllocInit2DArrayDouble(K_num_manage_indx, bm->K_num_fisheries, 0.0);
	bm->econindx = AllocInit2DArrayDouble(K_num_econ_indx, bm->K_num_fisheries, 0.0);
	bm->portindx = AllocInit2DArrayDouble(K_num_port_indx, bm->K_num_ports, 0.0);

	/* Set up performance measure name arrays - the 20 is the length of the string and would
	 need to be increased if the names of the code ids increased in size */
	bm->ecolindxNAME = (char **) c_alloc2d(20, K_num_ecol_indx);

	bm->manageindxNAME = (char **) c_alloc2d(20, K_num_manage_indx);
	bm->econindxNAME = (char **) c_alloc2d(20, K_num_econ_indx);
	//bm->SUBFLEETeconindxNAME = (char **)c_alloc2d(20, K_sub_fleet_reporting);
	bm->SUBFLEETeconindxNAME = (char **)c_alloc2d(20, K_sub_fleet_params);


	bm->portindxNAME = (char **) c_alloc2d(20, K_num_port_indx);

	setEcolIndxNameID(bm);

	setEconIndxNameID(bm);
	setPortIndxNameID(bm);

	return;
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
    if( (fp=fopen(fname,"w")) == NULL )
    	quit("initLogFile: Can't open %s\n",fname);

    bm->logFile = fp;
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
	return (fp);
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

	fprintf(llogfp, "bm->logFileName = %s\n", bm->logFileName);

	/* Might need to close the file and then open it after we have checked its size */
	/* Check the size of the diff file. */
	stat(bm->logFileName, &buffer);
	if (buffer.st_size > MAX_LOG_FILE_SIZE) {

		fflush(llogfp);
		fclose(llogfp);

		bm->logFileIndex++;

		sprintf(bm->logFileName, "log%d.txt", bm->logFileIndex);
		printf("bm->logFileNam = %s\n",bm->logFileName);

		if( (fp=fopen(bm->logFileName,"w")) == NULL )
			quit("initLogFile: Can't open %s\n",bm->logFileName);

		return fp;
	}
	bm->logFile = llogfp;
	return llogfp;
}

/**
 * \brief Routine to initialise halt file
 *
 */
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


/**
 * \brief This routine calls the shutdown procedures
 *
 */
void modelshutdown(MSEBoxModel *bm)
{
	printf("Freeing general box arrays\n");

	/* Free Memory for top level boxmodel arrays */
	free2d((FPTYPE**) bm->nom_dz);
	free2d((FPTYPE**) bm->dz);
	free3d((FPTYPE***) bm->wctr);
	free3d((FPTYPE***) bm->sedtr);
	free2d((FPTYPE**) bm->epi);
	free2d((FPTYPE**) bm->vol);
	free2d((FPTYPE**) bm->por);
	free2d((FPTYPE**) bm->hddrain);
	free2d((FPTYPE**) bm->hdpool);
	free2d((FPTYPE**) bm->efluxes);
	free2d((FPTYPE**) bm->vfluxes);
	free4d((FPTYPE****) bm->vvdistrib);
	free4d((FPTYPE****)newwctr);
	free4d((FPTYPE****)newsedtr);

	i_free2d(bm->checkedalready);
	free2d(dvol);
	free3d(dtr);
    i_free1d(bm->nsboxes);
    i_free1d(bm->nsboxes_other);
    i_free1d(bm->nsboxes_intense);

    free1d(bm->init_scalar);
    free1d(bm->estBo);
    free2d(bm->portindx);
    c_free2d(bm->portindxNAME);

    free1d(bm->estinitpop);
    free2d(bm->diagnost);
    i_free1d(bm->SPid);

	/* Free memory allocated for model variable info */
	printf("Freeing model variables\n");

	c_free2d(paramStrings);
    c_free2d(cohortParamStrings);
    c_free2d(bm->SP_FISHERYprmsName);

	freeBMTracerInfo(bm);
	freeBMphysInfo(bm);
	freeBMFisheriesInfo(bm);
	freeBMEpiInfo(bm);
	freeBMDiagInfo(bm);

	/* Free library specific arrays */
	if (do_assess)
		freeAssess(bm);

	freeEcology(bm);
	if(do_economics)
		freeEconomic(bm);
	freeFishery(bm);
	Harvest_Free(bm);
	freePhysics(bm);

	/* Free memory allocated for the geometry. */
	printf("Freeing box geometry\n");
	freeMSEBoxModelGeom(bm);


	/* Free biological arrays */
	printf("Freeing biological arrays\n");

	free3d(bm->pSPageeat);
	free4d(bm->pSPFCeat);
	free4d(bm->pSPVERTeat);
	free2d(bm->pFLEET);
	free2d(bm->VERT_PREYeaten);
	free2d(bm->FSPB);

	free3d(bm->mS);
	free2d(bm->recruit_hdistrib);
	free3d(bm->refuge_status);
	free2d(bm->NutsProd);
	free3d(bm->NutsProdGlobal);
	free2d(bm->NutsLost);
	free3d(bm->NutsLostGlobal);
	free2d(bm->DetritusProd);
	free3d(bm->DetritusProdGlobal);
	free2d(bm->DetritusLost);
	free3d(bm->DetritusLostGlobal);

	i_free3d(bm->HABITATlike);
	i_free2d(bm->stock_struct);
	free3d(bm->stock_struct_prop);
	i_free2d(bm->v_stock_struct);
	//i_free1d(bm->SPnid2guild);
	//i_free1d(bm->SPmove2guild);
	free2d(bm->coveramt);
	free4d(bm->tempVERTpopratio);
	free1d(bm->totinitpop);
	free1d(bm->totfishpop);
	free4d(bm->agingVERT);
	free2d(bm->agingMIG);
	free1d(bm->totbiom);
	i_free1d(bm->regID);
	free2d(bm->reg_prop);
	free2d(bm->initreg_prop);
	free2d(bm->lastreg_prop);
	//i_free1d(bm->PREYid);

	//d_free4d(bm->distribVERT);
	//d_free3d(bm->distribINVERT);
	free4d(bm->distrib);
	i_free1d(bm->tseconid);

	/* Free name arrays */
	printf("Freeing names\n");

	c_free2d(bm->spNAME);
	c_free2d(bm->fisheryParamNAME);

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

	free3d(bm->SP_FISHERYprms);
	free2d(bm->FishingResults);
	free2d(bm->FCcaught);
	free2d(bm->FCdiscard);;

	free3d(bm->FCcaughttemp);
	free2d(bm->FCcocatch);
	free3d(bm->FCtsCarryOver);
	free4d(bm->Catch);
	free4d(bm->CatchQueue);
	free4d(bm->CumCatch);
	free3d(bm->CumDiscards);
	free2d(bm->CumEffort);
	free3d(bm->CatchTS_agedistrib);
	free3d(bm->CatchTS_agedistribOrig);
	free3d(bm->DiscardTS_agedistrib);
	free3d(bm->DiscardTS_agedistribOrig);
	free3d(bm->Discards);
	free2d(bm->Effort);
	free3d(bm->Effort_hdistrib);
	d_free2d(bm->EffortPenalty);
	d_free2d(bm->GhostEffort);
	free3d(bm->LastCatch);
	free2d(bm->fishstat);
	d_free1d(bm->DAScalc);
	//d_free3d(bm->FFCDR);

	i_free2d(bm->FC_HABITATlike);

	/* These arrays are only allocated if the fisheries module is in use */
	if (bm->flag_fisheries_on) {
		free2d(bm->MPA);
		free4d(bm->MPAlist);
		//free3d(bm->MPAendangeredlist);
		//free2d(bm->MPAoverfishedlist);
		free3d(bm->POPchange);
	}

	free2d(bm->OldCumEffort);
	free2d(bm->OldEffort);
	i_free2d(bm->Port_Fishery);

	free2d(bm->Port_info);
	free2d(bm->Port_distance);
	free3d(bm->PortContrib);
	free2d(bm->totPortContrib);
    i_free1d(bm->reg_season);
   // free2d(bm->TripCatch);
	free2d(bm->phased_out);
	free2d(bm->RecCatch);
	free3d(bm->RegionalData);
	free4d(bm->SizeCatch);
	free4d(bm->SizeDiscard);
	free2d(bm->targetspbiom);
	free2d(bm->TAC_trigger);
	free2d(bm->TempCPUE);
	free1d(bm->totcatch);
	free1d(bm->totCPUE);
	free1d(bm->TotOldCumEffort);
	free1d(bm->totdiscards);
	free1d(bm->totNewEffort);
	free1d(bm->totOldEffort);

	i_free1d(bm->tseffortid);
	i_free1d(bm->tsMPAid);
	i_free2d(bm->pSPcheck);
	i_free2d(bm->sp_basket);
	free3d(bm->TACamt);
	free4d(bm->BiTACamt);
	free4d(bm->BiTAC_sp);
	i_free3d(bm->TAC_over);
	free1d(bm->TotCumRecCatch);

	free2d(bm->TotCumBiCatch);
	free2d(bm->TotCumDiscards);
	i_free2d(bm->inQuota);

	/* Free market arrays */
	printf("Freeing market arrays\n");

	free3d(bm->MARKETprms);
	free3d(bm->MARKETmonth);

	/* Free market arrays */
	printf("Freeing fuel arrays\n");

	free1d(bm->FUELprms);
	free1d(bm->FUELmonth);



	/* Free assessment arrays */
	printf("Freeing assessment arrays\n");

	free3d(bm->EffortRecord);
	free4d(bm->CatchRecord);
	free2d(bm->NAssess);
	c_free2d(bm->NAssessNAME);

	/* Free performance measure arrays */
	printf("Freeing performance measures\n");

	free1d(bm->ecolindx);

	free2d(bm->econindx);
	free2d(bm->manageindx);
	c_free2d(bm->ecolindxNAME);

	c_free2d(bm->manageindxNAME);
	c_free2d(bm->econindxNAME);
	c_free2d(bm->SUBFLEETeconindxNAME);

	printf("Freeing functional group memory\n");
	freeFunctionalGroupMemory(bm);

	printf("Freeing physiochem property memory\n");
	freePhysioChemMemory(bm);

	printf("Freeing fishery group memory\n");
	freeFisheryMemory(bm);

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
    // Old code quit("Usage: bm -i input.nc dump -o output.nc -s summary.nc -g grow_eat.nc -c fishing.nc -d detailed_fishing.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -h harvest.prm -a assess.prm -e economics.prm\n\n Also check diagnostic_blank.nc appropriate bgm file present\n");
	quit("Usage: atlantis -i input.nc dump -o output.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -a assess.prm -e economics.prm -s functionGroupFile.prm -p fisheries.csv\n\n Other output files will be generated automatically. Also check diagnostic_blank.nc appropriate bgm file present\n");
}

void setkill()
{
    killed = 1;
}

int getArrayIndex(char **Array, int arrayLength, char *str) {
	int index;

	for (index = 0; index < arrayLength; index++) {
		if (strcmp(Array[index], str) == 0)
			return index;
	}
	return -1;
}


/**
 *	\brief These functions are to get around the issue that the economic input files
 *	use 'recfish' for the recfish_id parameter but the manage input files use 'REC'.
 *
 */

char *getFisheryName(MSEBoxModel *bm, int fisheryIndex) {
	if (fisheryIndex == recfish_id)
		return "REC";
	return FisheryArray[fisheryIndex].fisheryCode;
}


void closeAtlantisOutputFile(FILE *fp) {
	if (fp != NULL)
		fclose(fp);

}

/**
 * \brief Return the index of the given fishery code.
 *
 * This function will quit if the given string is not recognised.
 *
 *
 */
int getFisheryIndex(MSEBoxModel *bm, char *strPtr) {
	int returnValue = -1;
	int nf;

	if (strcmp(strPtr, "REC") == 0)
		return recfish_id;
	else{
		for(nf = 0; nf < bm->K_num_fisheries; nf++){
			if(strcmp(strPtr, FisheryArray[nf].fisheryCode) == 0)
				return nf;
		}
	}

	if(returnValue == -1)
		quit("getFisheryName - fishery code %s not recognised", strPtr);

	return returnValue;
}



/**************************************************************************//**
 *	Routines to free pre-existing age distribution arrays
 *
 *****************************************************************************/
void setupParamStrings(MSEBoxModel *bm)
{
	// Need to move this into a seperate function.
	paramStrings = (char **)c_alloc2d(25, tot_prms);
    cohortParamStrings = (char **)c_alloc2d(25, cohortDepParams);

	sprintf(paramStrings[flag_id], "%s", "flag");
	sprintf(paramStrings[flagdem_id], "%s", "flagdem");
	sprintf(paramStrings[flagplankfish_id], "%s", "flagplankfish");
	sprintf(paramStrings[isbird_id], "%s", "isbird");
	sprintf(paramStrings[isshark_id], "%s", "isshark");
	sprintf(paramStrings[ismammal_id], "%s", "ismammal");
	sprintf(paramStrings[flagrecruit_id], "%s", "flagrecruit");
	sprintf(paramStrings[flagrecpeak_id], "%s", "flagrecpeak");
	sprintf(paramStrings[flaglocalrecruit_id], "%s", "flaglocalrecruit");
	sprintf(paramStrings[flagbearlive_id], "%s", "flagbearlive");
	sprintf(paramStrings[flagmother_id], "%s", "flagmother");
	sprintf(paramStrings[feed_while_spawn_id], "%s", "feed_while_spawn");
	sprintf(paramStrings[flagq10eff_id], "%s", "flagq10eff");
	sprintf(paramStrings[q10_id], "%s", "q10_");
	sprintf(paramStrings[flagtempsensitive_id], "%s", "flagtempsensitive");
	sprintf(paramStrings[flagseperate_id], "%s", "flagseperate");
	sprintf(paramStrings[flagchannel_id], "%s", "flagchannel");

	sprintf(paramStrings[catcheater_id], "%s", "catcheater");

	sprintf(paramStrings[Kcov_juv_id], "%s", "Kcov_juv_");
	sprintf(paramStrings[Bcov_juv_id], "%s", "Bcov_juv_");
	sprintf(paramStrings[Kcov_ad_id], "%s", "Kcov_ad_");
	sprintf(paramStrings[Bcov_ad_id], "%s", "Bcov_ad_");
	sprintf(paramStrings[KL_id], "%s", "KL_");
	sprintf(paramStrings[KU_id], "%s", "KU_");
	sprintf(paramStrings[KUP_id], "%s", "KUP_");
	sprintf(paramStrings[KLP_id], "%s", "KLP_");
	sprintf(paramStrings[KDEP_id], "%s", "KDEP_");
	sprintf(paramStrings[KWSR_id], "%s", "KWSR_");
	sprintf(paramStrings[KWRR_id], "%s", "KWRR_");
	sprintf(paramStrings[recover_start_id], "%s", "recover_start_");
	sprintf(paramStrings[recover_mult_id], "%s", "recover_mult_");
	sprintf(paramStrings[BHbeta_id], "%s", "BHbeta_");
	sprintf(paramStrings[BHalpha_id], "%s", "BHalpha_");
	sprintf(paramStrings[Rbeta_id], "%s", "Rbeta_");
	sprintf(paramStrings[Ralpha_id], "%s", "Ralpha_");
	sprintf(paramStrings[PP_id], "%s", "PP_");
	sprintf(paramStrings[hta_id], "%s", "hta_");
	sprintf(paramStrings[htb_id], "%s", "htb_");
	sprintf(paramStrings[pR_id], "%s", "pR_");

	sprintf(paramStrings[li_a_id], "%s", "li_a_");
	sprintf(paramStrings[li_b_id], "%s", "li_b_");
	sprintf(paramStrings[min_li_mat_id], "%s", "min_li_mat_");
	sprintf(paramStrings[KA_id], "%s", "KA_");
	sprintf(paramStrings[KB_id], "%s", "KB_");

	sprintf(paramStrings[E1_id], "%s", "E_");
	sprintf(paramStrings[E2_id], "%s", "EPlant_");
	sprintf(paramStrings[E3_id], "%s", "EDL_");
	sprintf(paramStrings[E4_id], "%s", "EDR_");

	sprintf(paramStrings[KSPA_id], "%s", "KSPA_");
	sprintf(paramStrings[FSP_id], "%s", "FSP_");
	sprintf(paramStrings[AgeClassSize_id], "%s", "_AgeClassSize");
	sprintf(paramStrings[Recruit_Time_id], "%s", "_Recruit_Time");

	sprintf(paramStrings[Recruit_Period_id], "%s", "Recruit_Period_");

	sprintf(paramStrings[spawn_period_id], "%s", "_spawn_period");
	sprintf(paramStrings[age_mat_id], "%s", "_age_mat");
	sprintf(paramStrings[FDMort_id], "%s", "FDM_");
	sprintf(paramStrings[FDG_id], "%s", "FDG_");

	sprintf(paramStrings[log_mult_id], "%s", "_log_mult");
	sprintf(paramStrings[min_spawn_temp_id], "%s", "_min_spawn_temp");
	sprintf(paramStrings[max_spawn_temp_id], "%s", "_max_spawn_temp");
	sprintf(paramStrings[min_move_temp_id], "%s", "_min_move_temp");
	sprintf(paramStrings[max_move_temp_id], "%s", "_max_move_temp");
	sprintf(paramStrings[predcase_id], "%s", "predcase_");

	sprintf(paramStrings[habitat_dependent_id], "%s", "_habdepend");
	sprintf(paramStrings[ddepend_move_id], "%s", "_ddepend_move");

	sprintf(paramStrings[vlb_id], "%s", "vlb_");

	sprintf(paramStrings[FDGDL_id], "%s", "FDGDL_");
	sprintf(paramStrings[FDGDR_id], "%s", "FDGDR_");
	sprintf(paramStrings[age_structured_prey_id], "%s", "age_structured_prey_");
	sprintf(paramStrings[KTUR_id], "%s", "KTUR_");
	sprintf(paramStrings[KIRR_id], "%s", "KIRR_");
	sprintf(paramStrings[vl_id], "%s", "vl_");
	sprintf(paramStrings[ht_id], "%s", "ht_");
	sprintf(paramStrings[KN_id], "%s", "KN_");
	sprintf(paramStrings[KS_id], "%s", "KS_");
	sprintf(paramStrings[KF_id], "%s", "KF_");
	sprintf(paramStrings[KLYS_id], "%s", "KLYS_");
	sprintf(paramStrings[mD_id], "%s", "mD_");
	sprintf(paramStrings[mO_id], "%s", "mO_");
	sprintf(paramStrings[mS_id], "%s", "mS_");
	sprintf(paramStrings[KO2_id], "%s", "KO2_");
	sprintf(paramStrings[KO2LIM_id], "%s", "KO2LIM_");

	sprintf(paramStrings[max_id], "%s", "max");
	sprintf(paramStrings[low_id], "%s", "_low");
	sprintf(paramStrings[thresh_id], "%s", "thresh");
	sprintf(paramStrings[sat_id], "%s", "_sat");
	sprintf(paramStrings[FSBDR_id], "%s", "FSBDR_");

    sprintf(paramStrings[flux_thresh_id], "%s", "thresh");
    sprintf(paramStrings[flux_damp_id], "%s", "damp");

    sprintf(cohortParamStrings[mL_T15_id], "%s", "mL_");
    sprintf(cohortParamStrings[mQ_T15_id], "%s", "mQ_");
    sprintf(cohortParamStrings[Time_Spawn_id], "%s", "_Time_Spawn");

	sprintf(paramStrings[mindepth_id], "%s", "_mindepth");
	sprintf(paramStrings[maxdepth_id], "%s", "_maxdepth");
	sprintf(paramStrings[homerangerad_id], "%s", "_homerangerad");
	sprintf(paramStrings[rangeoverlap_id], "%s", "_rangeoverlap");

	/* The fisheries params */
	sprintf(paramStrings[flagfish_id], "%s", "flagfish");
	sprintf(paramStrings[access_thru_wc_id], "%s", "flag_access_thru_wc_" );
	sprintf(paramStrings[tier_id], "%s", "tier");
	sprintf(paramStrings[regionalSP_id], "%s", "regionalSP");
	sprintf(paramStrings[basketSP_id], "%s", "basketSP");
	sprintf(paramStrings[basket_size_id], "%s", "basket_size");
	sprintf(paramStrings[coType_id], "%s", "coType_");




	bm->SP_FISHERYprmsName = (char **)c_alloc2d(100, tot_sp_specif_fishing_prms);
	sprintf(bm->SP_FISHERYprmsName[sel_id],"%s", "sel_");
	sprintf(bm->SP_FISHERYprmsName[flagQchange_id],"%s","flagQchange_");
	sprintf(bm->SP_FISHERYprmsName[Q_num_changes_id],"%s","_q_changes");
	sprintf(bm->SP_FISHERYprmsName[q_id],"%s", "q_");
	sprintf(bm->SP_FISHERYprmsName[mFC_start_age_id],"%s","_mFC_startage");
	sprintf(bm->SP_FISHERYprmsName[mFC_num_changes_id],"%s","_mFC_changes");
	sprintf(bm->SP_FISHERYprmsName[mFC_id],"%s", "mFC_");
	sprintf(bm->SP_FISHERYprmsName[flagFchange_id],"%s","flagFchange_");
	sprintf(bm->SP_FISHERYprmsName[flaghabitat_id],"%s","flaghabitat_");
	sprintf(bm->SP_FISHERYprmsName[flagescapement_id],"%s","flagescapement_");
	sprintf(bm->SP_FISHERYprmsName[flagF_id],"%s","flagF_");
	sprintf(bm->SP_FISHERYprmsName[Ka_escape_id],"%s","Ka_escape_");
	sprintf(bm->SP_FISHERYprmsName[Kb_escape_id],"%s","Kb_escape_");
	sprintf(bm->SP_FISHERYprmsName[flagdiscard_id],"%s","flagdiscard_");
	sprintf(bm->SP_FISHERYprmsName[flagchangeDISCRD_id],"%s","flagchangeDISCRD_");
	sprintf(bm->SP_FISHERYprmsName[DISCRD_num_changes_id],"%s","_discard_changes");
	sprintf(bm->SP_FISHERYprmsName[FFCDR_id],"%s","FFCDR_");
	sprintf(bm->SP_FISHERYprmsName[FC_thresh_id],"%s","FC_thresh_");
	sprintf(bm->SP_FISHERYprmsName[FC_high_thresh_id],"%s","FC_high_thresh_");
	sprintf(bm->SP_FISHERYprmsName[FCthreshli_id],"%s","FCthreshli_");
	sprintf(bm->SP_FISHERYprmsName[k_retain_id],"%s","k_retain_");
	sprintf(bm->SP_FISHERYprmsName[incidmort_id],"%s","incidmort_");
	sprintf(bm->SP_FISHERYprmsName[k_waste_id],"%s","k_waste_");
	sprintf(bm->SP_FISHERYprmsName[p_escape_id],"%s","p_escape_");
	sprintf(bm->SP_FISHERYprmsName[TAC_num_changes_id],"%s","_TAC_changes");
	sprintf(bm->SP_FISHERYprmsName[flagimposecatch_id],"%s","flagimposecatch_");
	sprintf(bm->SP_FISHERYprmsName[imposecatchstart_id],"%s","imposecatchstart_");
	sprintf(bm->SP_FISHERYprmsName[imposecatchend_id],"%s","imposecatchend_");
	sprintf(bm->SP_FISHERYprmsName[FC_reportscale_id],"%s","reportscale_");
	sprintf(bm->SP_FISHERYprmsName[trip_lim_id],"%s","TripLimit_");
	sprintf(bm->SP_FISHERYprmsName[co_sp_catch_id],"%s","co_sp_catch_");
	sprintf(bm->SP_FISHERYprmsName[co_sp_catch2_id],"%s","co_sp_catch2_");
	sprintf(bm->SP_FISHERYprmsName[prop_spawn_close_id],"%s","prop_spawn_close_");
	sprintf(bm->SP_FISHERYprmsName[TAC_id],"%s", "TAC_");
	sprintf(bm->SP_FISHERYprmsName[FC_case_id],"%s", "FC_case");
	sprintf(bm->SP_FISHERYprmsName[avail_id],"%s", "avail_");




//#define sel_id 0
//#define flagQchange_id 1
//#define Q_num_changes_id 2
//#define q_id 3
//#define flaghabitat_id 4
//#define flagescapement_id 5
//#define p_escape_id 6
//#define Ka_escape_id 7
//#define Kb_escape_id 8
//#define flagdiscard_id 9
//#define flagchangeDISCRD_id 10
//#define DISCRD_num_changes_id 11
//#define FFCDR_id 12
//#define FCthreshli_id 13
//#define k_retain_id 14
//#define k_waste_id 15
//#define FC_thresh_id 16
//#define TAC_id 17
//#define FC_high_thresh_id 18
//#define flagimposecatch_id 19
//#define imposecatchstart_id 20
//#define imposecatchend_id 21
//#define saleprice_id 22
//#define catch_allowed 23				/* Catch currently allowed to take (quota - cumulative catch) */
//#define flagquota_id 24
//#define marketwgt_id 25					/* Market weighting for amount of fish feed to each market */
//#define co_sp_catch_id 26			    /* ID of companion in companion TAC */
//#define flagF_id 27					    /* flag indicating whether fishing mortalities being used instead of effort model */
//#define mFC_id 28
//#define mFC_num_changes_id 29
//#define flagFchange_id 30
//#define desired_chrt_id 31
//#define origprice_id 32
//#define co_sp_catch2_id 33			    /* ID of companion in companion TAC */
//#define incidmort_id 34
//#define TAC_num_changes_id 35
//#define mFC_start_age_id 36
//#define FC_reportscale_id 37
//#define TACvsMPA_id 38					/* Whether to reduce q to reflect effects of seasonal spawning season closures */
//#define prop_spawn_close_id 39
//#define trip_lim_id 40
//#define phase_out_id 41					/* Day of run when TAC should be phased out completely */
//#define phase_start_id 42				/* Day of run when TAC phase out begins */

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
		start = changeArray[past_change][start_id];
		period = changeArray[past_change][period_id] + small_num;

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

