/*********************************************************************

 File:           atlantismain.c

 Created:        21/9/2004

 Author:         Beth Fulton
 CSIRO Division of Marine Resaech

 Purpose:        Main routine for atlantis mse box model

 Arguments:      See Util_Usage() routine below for explanation
 of command line arguments

 Returns:        int - 0 if successful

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
 FPTYPE blahblah;

 to

 void routine_name(int blah, FPTYPE blahblah)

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

 06-07-2009 Bec Gorton
 First attempt to split the atmanage code into atharvest, atmanage and atImplementation.

 22-07-2009 Bec Gorton
 Got rid of lots of additional loggin that was being written to stdout.

 03-02-2010 Bec Gorton
 Changed the main code to use the updated function names in each of the
 libraraies.

 25-02-2010 Bec Gorton
 Moved the model setup code back into the atlantis main module. We no longer need to use the test interface that
 meant they had to separate.

 01-03-2010 Bec Gorton
 Added code in AllocateArrayMemory() to allocate memory for the bm->connectivityMatrix and
 bm->larvaldistrib arrays.

 *********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <math.h>
#include <process.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <sys/stat.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <atEcologyLib.h>
#include <atHarvestLib.h>
#include <atManageLib.h>
#include <atImplementationLib.h>
#include <atAssessLib.h>
#include <atEconomicLib.h>
#include <atComms.h>

#ifdef _LINKCLAM
#include "atCLAMLinkLib.h"

#endif

//static void setkill(void);
static void set_up_vvdistrib(MSEBoxModel *bm);
static void setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm);

FILE *logfp;
FILE *haltfp;

FPTYPE ***newwctr; /* new water column tracer */
FPTYPE ***newsedtr; /* new sediment tracer */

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

/****************************************************************************
 Main run routine


 At the start of each time step the tracers are copied into a temporary array called newwctr.
 The values


 */
int main(int argc, char *argv[]) {
	MSEBoxModel bm;
	FPTYPE dtscale = 0;
	int b, halt;
	//int sp;
	//    int  i, j;
	//    FPTYPE value, biomass;
	//    int Soapargc = 2;
	//    char *Soapargv[] = {
	//    		"-NHTTPtimeout", "100"
	//    	};

	FPTYPE execTime;
	//int  rn, den, n, k;

	//FPTYPE next_logrenew;  Used for case where wanted to continually refresh the log.txt file so didn't get too big to load
	char keystrname[BMSLEN];

//	FPTYPE x = 0;
//	FPTYPE y = 0;
//	x+= 1.05000000000000023870e-02;
//	x+= 4.99999995000000117124e-03;
//	x+= 2.16499997835000040913e-02;
//	x+= 5.55000044449999695162e-03;
//	x+= 4.80000000000000044686e-03;
//	x+= 3.32999999999999962697e-02;
//	x+= 6.00030000000000063309e-01;
//	x+= 7.92857142857142545289e-03;
//	x+= 2.49750000000000006717e-02;
//	x+= 4.16250000000000022760e-02;
//
//
//	y += 7.92857142857142545289e-03;
//	y += 3.32999999999999962697e-02;
//	y += 2.49750000000000006717e-02;
//	y += 4.16250000000000022760e-02;
//	y += 1.05000000000000023870e-02;
//	y += 4.80000000000000044686e-03;
//	y += 6.00030000000000063309e-01;
//	y += 4.99999995000000117124e-03;
//	y += 5.55000044449999695162e-03;
//	y += 2.16499997835000040913e-02;
//
//	printf("x = %.20e\n", x);
//	printf("y = %.20e\n", y);
//	abort();


//	double test = 0.0;
//
//	test = 1.0 /(test + small_num);
//
//	printf("test = %e\n", test);
//
//	test = 0.0;
//	test = 1.0 /(0.0);
//	printf("test = %e\n", test);
//	abort();
//	FPTYPE value = 0;
//
//	value += 4.57204048660723915200e-20;
//	value += 4.68198757953834704063e-10;
//	value += 6.12378652958013177465e-21;
//
//	value += 1.01314981644476547032e-07;
//
//	printf("value = %.20e\n", value);
//
//	value = 0;
//
//	value += 4.57204048660723915200e-20;
//	value += 4.68198757953834704063e-10;
//	value += 1.01314981644476547032e-07;
//	value += 6.12378652958013177465e-21;
//	printf("value = %.20e\n", value);
//	abort();
//
//	FPTYPE x = 6.12487056015286981392e+01;
//	FPTYPE y = 1.62309069844194993948e+02;
//			FPTYPE z = 2.49999999999999994774e-17;
//			FPTYPE value = (x + y) * z;
//
//printf("sizeof(FPTYPE) = %d\n", sizeof(FPTYPE));
//			printf("value = %.20e\n",value);
//
//			abort();

	set_keyprm_errfn(quit);
	/* Set up the model */
	setupMSEBoxModel(argc, argv, &bm);

	if (logfp == NULL) {
		quit("logfp is null\n");
	}


#if 0
	/* Set signal to allow clean up on SIGTERM */
	signal(SIGTERM,setkill);
#endif

	/* Allocate memory for new values at each time step */
	/* Need to keep these */
	newwctr = (FPTYPE ***) alloc3d(bm.ntracer, bm.wcnz, bm.nbox);
	newsedtr = (FPTYPE ***) alloc3d(bm.ntracer, bm.sednz, bm.nbox);

	/* Store model start time */
	bm.tstart = bm.t;
	bm.nt = 0;

	/* First check to see if can continue run or need to come to premature stop.
	 To do this check to see if can open dummy halt file in current directory */
	if ((haltfp = fopen("delete_to_halt_run", "r")) == NULL) {
		printf("warning: Can't open delete_to_halt_run file so ending the run\n");
		halt = 1;
	} else {
		halt = 0;
		fclose(haltfp);
	}

	/* Loop for each time step */
	while (!killed && (bm.t < bm.tstop) && !halt) {

		if (verbose > 1)
			printf("Call checking time\n");

		/* Check the time */
		Ecology_Time_Check(&bm, bm.t, bm.dt, logfp);

		/* Print current time */
		printf("t = %.10g, hd.t = %.10g, TofY: %d\n", bm.t / 86400.0, bm.hd.t / 86400.0, bm.TofY);
		if (verbose > 1)
			fprintf(logfp, "t = %.10g, hd.t = %.10g, TofY: %d\n", bm.t / 86400.0, bm.hd.t / 86400.0, bm.TofY);

		dtscale = bm.dt / 86400.0; /* So that always output in daytime (so light has non-zero entry value) */

		if (bm.t + dtscale * bm.dt / 2.0 > bm.tout) {
			if (verbose > 0)
				printf("writing general output\n");

			/* Write general data */
			writeBMphysData(bm.ncOfid, bm.ncOfdump, &bm, 0);
			writeBMTracerData(bm.ncOfid, bm.ncOfdump, &bm, 0);
			writeBMEpiData(bm.ncOfid, bm.ncOfdump, &bm, 0);
			ncsync(bm.ncOfid);
			bm.ncOfdump++;

			/* Write summary data */
			writeBMSummaryData(bm.ncOsumfid, bm.ncOsumdump, &bm);
			writeBMSummaryEpiData(bm.ncOsumfid, bm.ncOsumdump, &bm);
			ncsync(bm.ncOsumfid);
			bm.ncOsumdump++;

			/* Write production/consumption data */
			writeBMphysData(bm.ncOpcfid, bm.ncOpcdump, &bm, 2);
			writeBMDiagData(bm.ncOpcfid, bm.ncOpcdump, &bm, 2);
			ncsync(bm.ncOpcfid);
			bm.ncOpcdump++;

			/* Increment output time */
			while (bm.tout < bm.t + bm.dt / 2.0)
				bm.tout += bm.toutinc;
		}

		/* Write fisheries output if necessary */
		if (bm.fishout && (bm.t + bm.dt / 2.0 > bm.tfishout)) {
			if (verbose > 0)
				printf("writing fisheries output\n");

			/* Write totals */
			writeBMphysData(bm.ncOfishfid, bm.ncOfishdump, &bm, 1);
			writeBMFisheriesData(bm.ncOfishfid, bm.ncOfishdump, &bm, 1);
			ncsync(bm.ncOfishfid);
			bm.ncOfishdump++;

			/* Write details */
			writeBMphysData(bm.ncOdetfishfid, bm.ncOdetfishdump, &bm, 3);
			writeBMFisheriesData(bm.ncOdetfishfid, bm.ncOdetfishdump, &bm, 3);
			ncsync(bm.ncOdetfishfid);
			bm.ncOdetfishdump++;
			Harvest_Refresh_Fishing_Stats(&bm);

			/* Increment output time */
			while (bm.tfishout < bm.t + bm.dt / 2.0)
				bm.tfishout += bm.toutfinc;
		}

		/* Copy MSEBoxModel values to new values - I can use memcpy
		 * here as the arrays are allocated with my routines which
		 * guarantee contiguous memory
		 */
		memcpy(newwctr[0][0], bm.wctr[0][0], sizeof(FPTYPE) * bm.nbox * bm.wcnz * bm.ntracer);
		memcpy(newsedtr[0][0], bm.sedtr[0][0], sizeof(FPTYPE) * bm.nbox * bm.sednz * bm.ntracer);

		if (verbose > 1)
			printf("Call doing assessment \n");

		/* Do assessments if required */
		if (do_assess) {
			if ((bm.TofY == 0) && bm.flagday)
				Assess_Annual_Schedule(&bm, logfp);
			Assess_Resources(&bm, logfp);
		}

		/* Annual fisheries management decisions (TACS and seasonal closure dates)
		 - has to occur after migrations as that's when total biomasses calculated
		 when using perfect knowledge managers */
		if (verbose > 1)
			printf("Annual management and economics \n");

		if ((bm.TofY == 0) && bm.flagday) {

			if (verbose > 1)
				printf("Call annual fisheries, management and economics related things (if appropriate)\n");

			/* Output any natural mortality estimates before used and
			 reset in assessment cycle of Annual_Fisheries_Mgmt()
			 */
			Ecology_Output_Mort_Estimates(&bm, logfp);
			Ecology_Output_Mort_Per_Pred_Estimates(&bm, logfp);

			if (bm.flag_fisheries_on) {
				fprintf(bm.logFile, "in here\n");
				printf("Call annual fisheries, management and economics related things (if appropriate)\n");

				Harvest_Annual_Calculations(&bm, logfp);
				Manage_Annual_Calculations(&bm, logfp);
				Annual_Mgmt_Implementation(&bm, logfp);

				Update_Harvest_Index_Values(&bm, logfp);
				Manage_Update_Indices(&bm, logfp);

				//Annual_Fisheries_Mgmt(&bm, logfp);
				if (bm.flagecon_on)
					Economic_Annual(&bm, logfp);
				Harvest_Annual_Reset(&bm, logfp);
			}
		}

		/* Calculate total effort */
		if (verbose > 1)
			printf("Call effort allocation and economics (if appropriate)\n");

		if (do_manage && bm.flag_fisheries_on) {
			/* Reset bimonthly effort if need be */
			if (bm.Council_needed)
				Manage_Visit_Council(&bm, logfp);

			if (bm.flagecon_on) {
				printf("Call economics\n");
				Economics(&bm, logfp);
			}

			Manage_Calculate_Total_Effort(&bm, logfp);

			/* To increase speed in debugging use this to provide fisheries with catches
			 while skipping biology.
			 */
			if (!do_biology) {
				Harvest_Skip_biology(&bm, logfp);
			}
		}

		if (do_biology) {

			/* Annual biological events such as spawning and migration dates set */
			if ((bm.TofY == 0) && bm.flagday) {

				if (verbose > 1)
					printf("Call annual biological activities");

				Ecology_Annual(&bm, logfp);
			}


			if (verbose > 1)
				printf("Call migration of vertebrates\n");

			/* Do any maturity updating */
			Ecology_Update_Invert_Cohorts(&bm, logfp);
			Ecology_Update_Vertebrate_Cohorts(&bm, logfp);

			/* Update any scaled values such as growth rates */
			Ecology_Update_Scaled_Values(&bm);

			/* Calculate total vertebrates for the area and perform migrations */
			if (bm.fishmove)
				Ecology_Total_Verts_And_Migration(&bm, bm.dt, logfp);

			Ecology_Invading_Species(&bm, bm.dt, logfp);

			if (fishtest) {
				Ecology_Test_Fish_Total(&bm, newwctr, use_bm, "After vertebrate movement", logfp);
			}

			Ecology_Calculate_Total_Abundance(&bm, bm.dt, 0, logfp);

			if (verbose > 1)
				printf("Call migration of invertebrates\n");

			/* Perform invertebrate migrations */
			Ecology_Invert_Migration(&bm, bm.dt, logfp);
			if (verbose > 1)
				printf("Call ecology\n");

			/* Do biological processes - step through biology for each box */
			for (b = 0; b < bm.nbox; b++) {
				if (bm.boxes[b].type != BOUNDARY) {

					/* Update overlap between group and fisheries distributions */
					if (bm.flag_fisheries_on) {
						Harvest_Update_Habitat_Overlap(&bm, bm.boxes[b].n);
					}

					Ecology_Box_Biology(&bm, &bm.boxes[b], bm.dt, logfp);

					/* Check fish abundance */
					if (fishtest && bm.checkbox) {
						sprintf(keystrname, "After box %d", b);
						Ecology_Test_Fish_Total(&bm, newwctr, use_tr, keystrname, logfp);
					}
				}
			}
			Ecology_Starve_Notice(&bm, logfp);
			Harvest_Update_Temp_Catch_Array(&bm, logfp);
		}
		/*
		 check_vals(&bm,newwctr,bm.wcnz,"water, after biology\n");
		 check_vals(&bm,newsedtr,bm.sednz,"sediment, after biology\n");
		 */

		if (verbose > 1)
			printf("Call physics\n");

		/* Step physics */
		if (do_physics)
			physics(&bm, newwctr, newsedtr, logfp);

#ifdef _LINKCLAM
		//if(do_CLAMLinkage){
		//    CLAM_Check_Indicators(&bm);
		//}
#endif
		/*
		 check_vals(&bm,newwctr,bm.wcnz,"water, after physics\n");
		 check_vals(&bm,newsedtr,bm.sednz,"sediment, after physics\n");
		 */

		if (verbose > 1)
			printf("Call dealing with boundaries\n");

		/* Boundary stuff */
		boundaries(&bm, newwctr, newsedtr, logfp);

		/* Copy new values to MSEBoxModel */
		memcpy(bm.wctr[0][0], newwctr[0][0], sizeof(FPTYPE) * bm.nbox * bm.wcnz * bm.ntracer);
		memcpy(bm.sedtr[0][0], newsedtr[0][0], sizeof(FPTYPE) * bm.nbox * bm.sednz * bm.ntracer);

		/* Perform any necessary vertical geometry adjustments */
		vertgeom(&bm, logfp);

		/* Calculate updated sediment properties */
		sedprops(&bm);

		/* Update time and step number */
		bm.t += bm.dt;
		bm.nt++;

		/* Check to see if can continue run or need to come to premature stop.
		 To do this check to see if can open dummy halt file in current directory */
		if ((haltfp = fopen("delete_to_halt_run", "r")) == NULL) {
			printf("warning: Can't open delete_to_halt_run file so ending the run\n");
			halt = 1;
		} else
			fclose(haltfp);

		logfp = checkLogFileSize(logfp, &bm);
	}

	/* Write final output dump and close the ouput files */
	writeBMphysData(bm.ncOfid, bm.ncOfdump, &bm, 0);
	writeBMTracerData(bm.ncOfid, bm.ncOfdump, &bm, 0);
	writeBMEpiData(bm.ncOfid, bm.ncOfdump, &bm, 0);
	ncclose(bm.ncOfid);
	writeBMSummaryData(bm.ncOsumfid, bm.ncOsumdump, &bm);
	writeBMSummaryEpiData(bm.ncOsumfid, bm.ncOsumdump, &bm);
	ncclose(bm.ncOsumfid);
	writeBMphysData(bm.ncOpcfid, bm.ncOpcdump, &bm, 2);
	writeBMDiagData(bm.ncOpcfid, bm.ncOpcdump, &bm, 2);
	ncclose(bm.ncOpcfid);
	if (bm.fishout) {

		writeBMphysData(bm.ncOfishfid, bm.ncOfishdump, &bm, 1);
		writeBMFisheriesData(bm.ncOfishfid, bm.ncOfishdump, &bm, 1);
		ncclose(bm.ncOfishfid);
		writeBMphysData(bm.ncOdetfishfid, bm.ncOdetfishdump, &bm, 3);
		writeBMFisheriesData(bm.ncOdetfishfid, bm.ncOdetfishdump, &bm, 3);
		ncclose(bm.ncOdetfishfid);
	}

	/* Write out final comments to log and text files (so have summary of system state) */
	Textfile_Dump(&bm, logfp);

	/* Close the log file */
	fclose(logfp);

	logfp = 0;

	/* Shutdown model */
	modelshutdown(&bm);

	execTime = clock() / (FPTYPE) CLOCKS_PER_SEC;
	printf("execTime = %e\n", execTime);

	exit(0);
}

/*************************************************************************************
 Basic model initialisation
 */
void setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm) {
	FPTYPE cellvol;
	int ij, traceid, den, rn, sn, fgIndex;
	int fid, fid2, fid3, fid4, fid5, b, k, totname, totnz;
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
	if (argc < 16)
		Util_Usage();
	while (--argc > 0) {
		if ((*++argv)[0] == '-') {
			switch ((*argv)[1]) {
			case 'i':
				if (argc < 3)
					Util_Usage();
				strncpy(bm->ncIfname, *++argv, BMSLEN);
				bm->ncIfdump = atoi(*++argv);
				argc -= 2;
				break;
			case 'o':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->ncOfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'r':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->runprmIfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'f':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->forceIfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'p':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->physprmIfname, *++argv, BMSLEN);
				argc--;
				do_physics = 1;
				break;
			case 'b':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->bioprmIfname, *++argv, BMSLEN);
				argc--;
				do_biology = 1;
				break;
			case 'h':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->fishprmIfname, *++argv, BMSLEN);
				argc--;
				do_biology = 1;
				do_manage = 1;
				break;
			case 'a':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->assessprmIfname, *++argv, BMSLEN);
				argc--;
				do_assess = 1;
				break;
			case 'e':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->econprmIfname, *++argv, BMSLEN);
				argc--;
				do_economics = 1;
				break;
			case 'c':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->cabspot, *++argv, BMSLEN);
				argc--;
				break;
			case 's':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->functionGroupIfname, *++argv, BMSLEN);
				argc--;
				break;

			case 'q':
				if (argc < 2)
					Util_Usage();
				strncpy(bm->fisheryIfname, *++argv, BMSLEN);
				argc--;
				break;
			case 'w':
				if (argc < 2)
					Util_Usage();
				do_CLAMLinkage = 1;
				strncpy(bm->CLAMLinkageprmIfname, *++argv, BMSLEN);
				argc--;
				break;
			default:
				Util_Usage();
				break;
			}
		} else {
			Util_Usage();
		}
	}

	if (strcmp(bm->functionGroupIfname, "") == 0) {
		Util_Usage();
	}

	if (strlen(bm->forceIfname) == 0) {
		Util_Usage();
	}
	if (strlen(bm->ncOfname) == 0) {
		Util_Usage();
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
	if (!bm->ncIfname[0] || !bm->ncOfname[0] || !bm->runprmIfname[0] || !bm->forceIfname || !bm->fishprmIfname || !bm->assessprmIfname || !bm->econprmIfname
			|| !bm->ncODetFishfname[0] || !bm->ncOFishfname[0] || !bm->ncOSumfname[0] || !bm->ncOPCfname[0] || bm->ncIfdump < 0)
		Util_Usage();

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

	/* Set up the species parameter strings */
	Util_Setup_Species_Param_Strings(bm);

	if(Util_Read_Run_XML(bm, bm->runprmIfname) == FALSE){
		quit("setupMSEBoxModel: Failed to load the model run parameter file %s\n", bm->runprmIfname);
	}

	/* Read the model run parameters */
	//readRunParams(bm->runprmIfname, bm);

//	/* Read in the functional group parameters */
//	if (Util_Read_Functional_Group_XML(bm, bm->functionGroupIfname, logfp) == FALSE)
//		quit("Failed to find functional group file\n");
//
//	/* Read in theFishery parameters */
//	if (Util_Read_Fishery_Defs(bm, bm->fisheryIfname, logfp) == FALSE)
//		quit("Failed to find Fishery definition file %s\n", bm->fisheryIfname);
//
//	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//		if (FunctGroupArray[guild].isVertebrate == TRUE)
//			FunctGroupArray[guild].groupType = AGE_STRUCTURED;
//		else {
//			if (FunctGroupArray[guild].numCohorts > 1) {
//				FunctGroupArray[guild].groupType = AGE_STRUCTURED_BIOMASS;
//			} else {
//				FunctGroupArray[guild].groupType = BIOMASS;
//			}
//		}
//	}
//
	/* Get Physiochemical properties */
	Ecology_Assign_Physio_Chem(bm, logfp);

	/* Open input netCDF file */
	fid = sjw_ncopen(bm->ncIfname, NC_NOWRITE);

	/* Read the model geometry */
	ncattget(fid, NC_GLOBAL, "geometry", bm->geomIfname);

	readMSEBoxModelGeom(bm->geomIfname, bm);
	/* Echo geometry to stdout if verbose */
	if (verbose > 1)
		writeMSEBoxModelGeom(stdout, bm);

	/* Read the model variable info. Physical info must be first,
	 * as it reads the number of water column and sediment layers
	 * from the input netCDF file
	 */
	readBMphysInfo(fid, bm);
	readBMTracerInfo(fid, bm);
	readBMEpiInfo(fid, bm);

	/* Read in the functional group parameters */
	if (Util_Read_Functional_Group_XML(bm, bm->functionGroupIfname, logfp) == FALSE)
		quit("Failed to find functional group file\n");

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE)
			FunctGroupArray[guild].groupType = AGE_STRUCTURED;
		else {
			if (FunctGroupArray[guild].numCohorts > 1) {
				FunctGroupArray[guild].groupType = AGE_STRUCTURED_BIOMASS;
			} else {
				FunctGroupArray[guild].groupType = BIOMASS;
			}
		}
	}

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
	bm->vvdistrib = (FPTYPE ****) alloc4d(bm->wcnz, bm->K_num_max_cohort, bm->K_num_tot_sp, bm->nbox);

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
	Ecology_Allocate_Diag_Arrays(bm);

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
	fid = sjw_ncopen(bm->ncOfname, NC_WRITE);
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
		fid2 = sjw_ncopen(bm->ncOFishfname, NC_WRITE);
		if (fid2 == -1) {
			/* File doesn't exist so will have to create it later */
		} else if (!bm->flagreusefile) {
			/* File does exist and don't want to replace or re-use it */
			quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOFishfname);
		}

		/* Detailed fisheries output file */
		ncopts = 0;
		fid5 = sjw_ncopen(bm->ncODetFishfname, NC_WRITE);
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
	fid3 = sjw_ncopen(bm->ncOSumfname, NC_WRITE);
	if (fid3 == -1) {
		/* File doesn't exist so will have to create it later */
	} else if (!bm->flagreusefile) {
		/* File does exist and don't want to replace or re-use it */
		quit("file with name %s already exists, either delete, rename or set reuse param in run.prm to 1\n", bm->ncOSumfname);
	}

	/* Open the growth/consumption output file */
	printf("Create growth and consumption output file\n");
	ncopts = 0;
	fid4 = sjw_ncopen(bm->ncOPCfname, NC_WRITE);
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
		dvol = Util_Alloc_Init_2D_Double(bm->wcnz, bm->nbox, 0.0);
		dtr = Util_Alloc_Init_3D_Double(bm->ntracer, bm->wcnz, bm->nbox, 0.0);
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

	/* Initialise remaining BoxModel arrays */
	AllocateArrayMemory(bm, logfp);


	/* Initialise year (set -1 here so update to 0 by first Annual_Fisheries_Mgmt) */
	bm->thisyear = -1;

	/* Initialise the biology */
	if (do_biology) {

		Ecology_Init(bm, logfp);

		/* Setup the harvest model */
		Harvest_Init(bm, logfp);

		/* Setup the management implementation model */
		Implementation_Init(bm, logfp);

		/* Initialise management model */
		Manage_Init(bm, logfp);

		if (bm->need_pops)
			Ecology_Init_Populations(bm, logfp);

		if (do_assess) {
			/* Initialise assessment model */
			Assess_Init(bm, logfp);
		}

		if (bm->flagecon_on) {
			/* Initialise economics model */
			Economic_Init(bm, logfp);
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
	Ecology_Boundary_Check(bm, logfp);

	/* Now everything initialised if you skip biology set do_biology and do_physics == 0 */
	if (bm->flag_skip_biol) {
		do_biology = 0;
	}
	if (bm->flag_skip_phys) {
		do_physics = 0;
	}

	/* Read in the CLAMLinkage input file */
#ifdef _LINKCLAM
	if(do_CLAMLinkage) {
		CLAM_Init(bm);
	}
	printf("going CLAM init\n");
#endif

	/* Before start model run make sure any updates to vertebrate numbers due to run.prm rescaling
	 are reflected in NTracers before printout first value
	 */

	for (fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++) {
		if(FunctGroupArray[fgIndex].speciesParams[flag_id]){
			if (FunctGroupArray[fgIndex].isVertebrate == TRUE) {
				for (n = 0; n < FunctGroupArray[fgIndex].numCohorts; n++) {
					sn = FunctGroupArray[fgIndex].structNTracers[n];
					rn = FunctGroupArray[fgIndex].resNTracers[n];
					den = FunctGroupArray[fgIndex].NumsTracers[n];
					traceid = FunctGroupArray[fgIndex].totNTracers[0];

					for (ij = 0; ij < bm->nbox; ij++) {
						for (k = 0; k < bm->boxes[ij].nz; k++) {
							cellvol = bm->boxes[ij].area * bm->boxes[ij].dz[k];

							if (!n)
								bm->boxes[ij].tr[k][traceid] = 0;

							bm->boxes[ij].tr[k][traceid] += (bm->boxes[ij].tr[k][sn] + bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den] * bm->X_CN * mg_2_tonne
									/ cellvol;
						}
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
static void set_up_vvdistrib(MSEBoxModel *bm) {
	int b, k, sp, ij;

	/* Initialise vert_vdistrib */
	for (b = 0; b < bm->nbox; b++) {
		for (k = 0; k < bm->wcnz; k++) {
			/* Set water column porosity values to 1 */

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				/* The mobile groups */
				if (FunctGroupArray[sp].isMobile == TRUE) {
					for (ij = 0; ij < FunctGroupArray[sp].numCohorts; ij++) {
						if (bm->boxes[b].type != BOUNDARY) {
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0 / bm->boxes[b].nz;
						} else {
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
						}
					}
					/* Now the rest of the cohort slots are set to 0 just in case */
					for (ij = FunctGroupArray[sp].numCohorts; ij < bm->K_num_max_cohort; ij++) {
						bm->boxes[b].vert_vdistrib[sp][ij][k] = 0;
					}
				} else {
					for (ij = 0; ij < FunctGroupArray[sp].numCohorts; ij++) {
						/* Put everything else in bottom of the water column as sediment associated */
						if (!k)
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 1.0;
						else
							bm->boxes[b].vert_vdistrib[sp][ij][k] = 0.0;
					}
					for (ij = FunctGroupArray[sp].numCohorts; ij < bm->K_num_max_cohort; ij++) {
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
	int i, b, nyr, nid, totout, totfluxout, nreg;
	//int numRunYears = ceil(bm->tstop / 86400) / 365.0 + 1;

	/* Initialise MSEBoxModel arrays */
	bm->pSPageeat = Util_Alloc_Init_3D_Double(bm->K_num_tot_sp, bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	bm->pSPFCeat = Util_Alloc_Init_4D_Double(2, 2, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->pSPVERTeat = Util_Alloc_Init_4D_Double(2, 2, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->pFLEET = Util_Alloc_Init_2D_Double(bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->distrib = Util_Alloc_Init_4D_Double(bm->K_num_tot_sp, 2, 4, bm->nbox, 0.0);
	//bm->VERT_PREYeaten = Util_Alloc_Init_2D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	//bm->FSPB = Util_Alloc_Init_2D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	bm->mS = Util_Alloc_Init_3D_Double(2, 4, bm->K_num_tot_sp, 0.0);
	bm->recruit_hdistrib = Util_Alloc_Init_2D_Double(bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->refuge_status = Util_Alloc_Init_3D_Double(2, bm->nbox, bm->K_num_tot_sp, 1.0);
	bm->scaling_indices = Util_Alloc_Init_3D_Int(bm->K_num_max_cohort,bm->K_num_tot_sp, num_scaling_indicies, -1);


	/* Larval dispersion information */
		bm->HABITATlike = Util_Alloc_Init_3D_Int(bm->K_num_cover_types, 2, bm->K_num_tot_sp, 0);

	/* Stock structure information */
	bm->stock_struct = Util_Alloc_Init_2D_Int(bm->K_num_tot_sp, bm->nbox, 0);
	bm->v_stock_struct = Util_Alloc_Init_2D_Int(bm->K_num_tot_sp, bm->wcnz, 0);

	bm->coveramt = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_num_cover_types, 0.0);

	bm->totinitpop = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp + 1, 0.0); // The +1 is for DIN
	bm->totfishpop = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp + 1, 0.0); // The +1 is for DIN

	/* Set up group and fisheries name arrays - the 15 is the length of the string and would
	 need to be increased if the fisheries or group code ids increased in size */
	bm->fisheryParamNAME = (char **) c_alloc2d(25, tot_fisheries_prms);

	/* Overall fishery parameter arrays - values are passed to these directly
	 during parameter readin so can't be set further down with all the other
	 arrays (whose size is dependent on parameters, so can't do those until
	 after the parameter read */
	/* Fishery specific parameters */
	bm->FISHERYprms = Util_Alloc_Init_2D_Double(tot_fisheries_prms, bm->K_num_fisheries, 0.0);
	/* Species specific fishery parameters */
	bm->SP_FISHERYprms = Util_Alloc_Init_3D_Double(tot_sp_specif_fishing_prms, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	/* Set up arrays for fisheries processes and parameters. */
	if (bm->K_num_reg > bm->K_num_stocks_per_sp)
		nreg = bm->K_num_reg;
	else
		nreg = bm->K_num_stocks_per_sp;

	nid = DiscardsAtAge_result_id + 1;
	bm->estBo = 0; // Set this way here so read in correctly in readModelFCParameter(), which needs zeroed pointed to allocate correctly

	/* Fishing results */
	bm->FishingResults = Util_Alloc_Init_2D_Double(nid, bm->K_num_fisheries, 0.0);
	bm->FCcaught = (FPTYPE **) alloc2d(bm->K_num_max_cohort, bm->K_num_tot_sp);
	bm->FCdiscard = (FPTYPE **) alloc2d(bm->K_num_max_cohort, bm->K_num_tot_sp);
	bm->FCcaughttemp = (FPTYPE ***) alloc3d(bm->K_num_max_cohort, bm->K_num_fisheries, bm->K_num_tot_sp);
	bm->FCcocatch = Util_Alloc_Init_2D_Double(bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->FCtsCarryOver = Util_Alloc_Init_3D_Double(bm->K_num_tot_sp, 2, bm->nbox + 1 + bm->K_num_stocks_per_sp, 0.0);

	/* Mortality tracking - used to generate the mort output files */
	bm->calcMnum = Util_Alloc_Init_2D_Double(3, bm->K_num_tot_sp, 0.0);
	bm->calcMnumPerPred = Util_Alloc_Init_3D_Double(3, bm->K_num_tot_sp, bm->K_num_tot_sp, 0.0);
	bm->calcMLinearMort = Util_Alloc_Init_2D_Double(3, bm->K_num_tot_sp, 0.0);
	bm->calcMQuadMort = Util_Alloc_Init_2D_Double(3, bm->K_num_tot_sp, 0.0);
	bm->calcMPredMort = Util_Alloc_Init_2D_Double(3, bm->K_num_tot_sp, 0.0);

	bm->calcFnum = Util_Alloc_Init_2D_Double(3, bm->K_num_tot_sp, 0.0);
	bm->calcNstart = Util_Alloc_Init_2D_Double(2, bm->K_num_tot_sp, 0.0);
	bm->calcNstartPerPred = Util_Alloc_Init_2D_Double(2, bm->K_num_tot_sp, 0.0);

	bm->Catch = Util_Alloc_Init_4D_Double(bm->wcnz, bm->K_num_fisheries, bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->CatchQueue = Util_Alloc_Init_4D_Double(bm->K_num_catchqueue, bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->CumCatch = Util_Alloc_Init_4D_Double(bm->wcnz, bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);
	bm->CumDiscards = Util_Alloc_Init_3D_Double(bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);
	bm->CumEffort = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->CatchTS_agedistrib = Util_Alloc_Init_3D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, bm->K_num_fisheries, 0.0);
	bm->CatchTS_agedistribOrig = Util_Alloc_Init_3D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, bm->K_num_fisheries, 0.0);
	bm->DAScalc = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
	bm->DiscardTS_agedistrib = Util_Alloc_Init_3D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, bm->K_num_fisheries, 0.0);
	bm->DiscardTS_agedistribOrig = Util_Alloc_Init_3D_Double(bm->K_num_max_cohort, bm->K_num_tot_sp, bm->K_num_fisheries, 0.0);
	bm->Discards = Util_Alloc_Init_3D_Double(bm->K_num_fisheries, bm->K_num_tot_sp, bm->nbox, 0.0);
	bm->Effort = Util_Alloc_Init_2D_Double(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->Effort_hdistrib = Util_Alloc_Init_3D_Double(K_num_effort_entries, bm->K_num_fisheries, bm->nbox, 0.0); // 12 months + one entry for today_effort and one entry for calc_effort
	bm->EffortPenalty = Util_Alloc_Init_2D_Double(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->estinitpop = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);

	bm->GhostEffort = Util_Alloc_Init_2D_Double(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->LastCatch = Util_Alloc_Init_3D_Double(bm->nbox, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0);

	bm->FC_HABITATlike = Util_Alloc_Init_2D_Int(bm->K_num_cover_types, bm->K_num_fisheries, 0);

	bm->FISHERYtarget = Util_Alloc_Init_2D_Int(bm->K_num_tot_sp, bm->K_num_fisheries, 0);
	bm->OldCumEffort = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_num_fisheries, 0.0);
	bm->OldEffort = Util_Alloc_Init_2D_Double(bm->K_num_fisheries, bm->nbox, 0.0);

	bm->Port_Fishery = Util_Alloc_Init_2D_Int(bm->K_num_ports, bm->K_num_fisheries, 0);
	bm->Port_info = Util_Alloc_Init_2D_Double(K_num_port_prm, bm->K_num_ports, 0.0);
	bm->Port_distance = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_num_ports, 0.0);
	bm->PortContrib = Util_Alloc_Init_3D_Double(2, bm->nbox, bm->K_num_fisheries, 0.0);
	bm->totPortContrib = Util_Alloc_Init_2D_Double(2, bm->K_num_fisheries, 0.0);

	// Not initialised.
	bm->RecCatch = (FPTYPE **) alloc2d(bm->K_num_tot_sp, bm->nbox);
	bm->RegionalData = Util_Alloc_Init_3D_Double(2, nreg, bm->K_num_tot_sp, 1.0);

	// The following are used but were never set.
	//bm->SizeCatch = Util_Alloc_Init_4D_Double(bm->nbox, bm->K_num_fisheries, bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);
	//bm->SizeDiscard = Util_Alloc_Init_4D_Double(bm->nbox, bm->K_num_fisheries, bm->K_num_max_cohort, bm->K_num_tot_sp, 0.0);

	bm->targetspbiom = Util_Alloc_Init_2D_Double(bm->nbox, bm->K_num_tot_sp, 0.0);
	bm->TAC_trigger = Util_Alloc_Init_2D_Double(3, bm->K_num_fisheries, 0.0);
	bm->TempCPUE = Util_Alloc_Init_2D_Double(bm->K_num_fisheries, bm->nbox, 0.0);
	bm->totcatch = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
	bm->totCPUE = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
	bm->totdiscards = Util_Alloc_Init_1D_Double(bm->K_num_tot_sp, 0.0);
	bm->totNewEffort = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
	bm->TotOldCumEffort = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);
	bm->totOldEffort = Util_Alloc_Init_1D_Double(bm->K_num_fisheries, 0.0);

	// Not initialised.
	bm->tseffortid = (int *) i_alloc1d(bm->K_num_fisheries);
	bm->tseconid = (int *) i_alloc1d(bm->K_num_tot_sp);
	bm->tsMPAid = (int *) i_alloc1d(bm->K_num_fisheries);

	bm->pSPcheck = Util_Alloc_Init_2D_Int(bm->K_num_max_cohort, bm->K_num_tot_sp, 0);

	/* Initialise fishery parameter arrays */

	for (b = 0; b < bm->K_num_fisheries; b++) {
		for (i = 0; i < 2; i++) {
			bm->TAC_trigger[b][i] = 0;
		}
		bm->TAC_trigger[b][triggered_scalar_id] = 1.0;
	}

	/* Set-up market arrays */
	bm->MARKETprms = Util_Alloc_Init_3D_Double(K_num_market_prm, bm->K_num_tot_sp, bm->K_num_markets, 0.0);
	bm->MARKETmonth = Util_Alloc_Init_3D_Double(12, bm->K_num_tot_sp, bm->K_num_markets, 0.0);

	/* Set-up fuel arrays */
	bm->FUELprms = Util_Alloc_Init_1D_Double(K_num_fuel_prm, 0.0);
	bm->FUELmonth = Util_Alloc_Init_1D_Double(12, 0.0);

	/* Set-up assessment arrays */
	if (bm->tassessstart > bm->tstop)
		nyr = 1;
	else
		nyr = (int) floor(ROUNDGUARD + (((bm->tstop / 86400.0) - bm->tassessstart) / 365.0 + 1));

	//fprintf(llogfp,"nyr: %d, ROUNDGUARD: %e, bm->tstop: %e, bm->tassessstart: %e, bracket: %e\n", nyr, ROUNDGUARD , bm->tstop, bm->tassessstart, ((bm->tstop - bm->tassessstart)/365.0 + 1));

	/* Initialise assessment arrays */
	bm->EffortRecord = Util_Alloc_Init_3D_Double(2, bm->K_num_tot_sp, nyr, 0.0);
	bm->CatchRecord = Util_Alloc_Init_4D_Double(2, bm->K_num_max_cohort, bm->K_num_tot_sp, nyr, 0.0);
	bm->NAssess = Util_Alloc_Init_2D_Double(K_num_assess_prms, bm->K_num_tot_sp, 0.0);

	bm->NAssessNAME = (char **) c_alloc2d(20, K_num_assess_prms);
	Assess_Set_Name_ID(bm);

	/* Set-up debugging arrays */
	totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
	totfluxout = bm->K_num_tot_sp + num_nut_flux_id; // Extra entries for nutrient fluxes
	not_tracking_flux = totfluxout;

	if (totfluxout != not_tracking_flux)
		quit("Need to recode so that the defined value of not_tracking_flux (%d) equals K_num_tot_sp (%d) + num_nut_flux_id (%d)\n", not_tracking_flux,
				bm->K_num_tot_sp, num_nut_flux_id);

	/* Set up performance measure arrays */
	bm->ecolindx = Util_Alloc_Init_1D_Double(K_num_ecol_indx, 0.0);
	bm->econindx = Util_Alloc_Init_2D_Double(K_num_econ_indx, bm->K_num_fisheries, 0.0);
	bm->portindx = Util_Alloc_Init_2D_Double(K_num_port_indx, bm->K_num_ports, 0.0);

	/* Set up performance measure name arrays - the 20 is the length of the string and would
	 need to be increased if the names of the code ids increased in size */
	bm->ecolindxNAME = (char **) c_alloc2d(20, K_num_ecol_indx);
	bm->econindxNAME = (char **) c_alloc2d(20, K_num_econ_indx);
	bm->SUBFLEETeconindxNAME = (char **) c_alloc2d(20, K_sub_fleet_params);
	bm->portindxNAME = (char **) c_alloc2d(20, K_num_port_indx);

	Ecology_Set_Index_Name_ID(bm);

	return;
}
/**
 *
 *	\brief Routine to initialise log file
 */
FILE * initLogFile(MSEBoxModel *bm) {
	FILE *fp;
	char *fname = "log.txt";

	strcpy(bm->logFileName, "log.txt");
	bm->logFileIndex = 1;

	/* Create file */
	if ((fp = fopen(fname, "w")) == NULL)
		quit("initLogFile: Can't open %s\n", fname);

	bm->logFile = fp;

	fprintf(fp, "#\n#Atlantis Version %s\n#\n#\n", ATLANTIS_REVISION);

	/* File title */
	fprintf(fp, "# Log file for run of Atlantis - only ecological errors and important events are recorded here #\n");
	fprintf(fp, "# Key to indices used in Atlantis, which may appear in logged errors here:\n");
	fprintf(fp, "# For vertebrates:\n");
	fprintf(fp, "# group   name\n");
	fprintf(fp, "# FPL     Large planktivorous fish\n");
	fprintf(fp, "# FPO     Other planktivorous fish\n");
	fprintf(fp, "# FPS     Small planktivorous fish\n");
	fprintf(fp, "# FVD     Deep piscivorous fish\n");
	fprintf(fp, "# FVV     Vulnerable piscivorous fish\n");
	fprintf(fp, "# FVS     Shallow piscivorous fish\n");
	fprintf(fp, "# FVB     Other piscivorous fish\n");
	fprintf(fp, "# FVT     Large piscivorous fish (tuna)\n");
	fprintf(fp, "# FVO     Other tuna\n");
	fprintf(fp, "# FMM     Migratory mesopelagics fish \n");
	fprintf(fp, "# FMN     Non-migratory mesopelagics fish\n");
	fprintf(fp, "# FBP     Benthopelagics\n");
	fprintf(fp, "# FDD     Deep demersal fish\n");
	fprintf(fp, "# FDS     Shallow demersal fish\n");
	fprintf(fp, "# FDB     Other shallow demersal fish\n");
	fprintf(fp, "# FDC     Other deep demersal fish\n");
	fprintf(fp, "# FDE     Herbivorous demersal fish\n");
	fprintf(fp, "# FDF     Flat deep demersal fish\n");
	fprintf(fp, "# FDM     Miscellaneous demersal fish\n");
	fprintf(fp, "# FDP     Protected demersal fish\n");
	fprintf(fp, "# FDO     Longlived deep demersal fish\n");
	fprintf(fp, "# SHD     Demersal sharks \n");
	fprintf(fp, "# SHB     Other demersal sharks\n");
	fprintf(fp, "# SHC     Dogfish\n");
	fprintf(fp, "# SHP     Pelagic sharks\n");
	fprintf(fp, "# SHR     Reef sharks\n");
	fprintf(fp, "# SSK     Skates and rays\n");
	fprintf(fp, "# SB      Seabirds\n");
	fprintf(fp, "# SP      Penguins\n");
	fprintf(fp, "# PIN     Pinnipeds\n");
	fprintf(fp, "# REP     Reptiles\n");
	fprintf(fp, "# WHB     Baleen whales\n");
	fprintf(fp, "# WHS     Small toothed whales\n");
	fprintf(fp, "# WHT     Toothed whales \n");
	fprintf(fp, "# WDG     Dugongs\n");
	fprintf(fp, "# BFS     Benthic filter feeders shallow\n");
	fprintf(fp, "# BFF     Other benthic filter feeders\n");
	fprintf(fp, "# BFD     Benthic filter feeders deep\n");
	fprintf(fp, "# BG      Benthic grazers\n");
	fprintf(fp, "# BMD     Macrozoobenthos deep\n");
	fprintf(fp, "# BML     Megazoobenthos\n");
	fprintf(fp, "# BMS     Macrozoobenthos shallow\n");
	fprintf(fp, "# PWN     Prawns\n");
	fprintf(fp, "# BO      Meiobenthos\n");
	fprintf(fp, "# BD      Deposit feeders\n");
	fprintf(fp, "# BC      Benthic infaunal carnivores\n");
	fprintf(fp, "# MA      Macroalgae\n");
	fprintf(fp, "# MB      Microphytobenthos\n");
	fprintf(fp, "# SG      Seagrass\n");
	fprintf(fp, "# CEP     Cephalopods\n");
	fprintf(fp, "# ZG      Gelatinous zooplankton\n");
	fprintf(fp, "# ZL      Large carnivorous zooplankton\n");
	fprintf(fp, "# ZM      Mesozooplankton\n");
	fprintf(fp, "# ZS      Small zooplankton\n");
	fprintf(fp, "# PL      Large phytoplankton\n");
	fprintf(fp, "# DF      Dinoflagellates\n");
	fprintf(fp, "# PS      Small phytoplankton (pico)\n");
	fprintf(fp, "# PB      Pelagic associated bacteria\n");
	fprintf(fp, "# BB      Sedimentary bacteria\n");
	fprintf(fp, "# DL      Labile detritus\n");
	fprintf(fp, "# DR      Refractory detritus\n");
	fprintf(fp, "# DC      Carrion\n");
	fprintf(fp, "# DIN     Dissolved inorganic nitrogen\n");
	fprintf(fp, "# DON     Dissolved organic nitrogen\n");
	fprintf(fp, "#\n# For Fisheries: \n");
	fprintf(fp, "# fishery      description\n");
	fprintf(fp, "# midwcCEP     midwater trawl on cephalopods\n");
	fprintf(fp, "# jigCEP       jig on cephalopods\n");
	fprintf(fp, "# midwcFP      midwater trawl on planktivores\n");
	fprintf(fp, "# dredgeBFS    dredge on filter feeders\n");
	fprintf(fp, "# netFD        gillnet on demersal fish\n");
	fprintf(fp, "# netSH        gillnet on demersal sharks\n");
	fprintf(fp, "# plineFVO     pelagic line on large pelagics\n");
	fprintf(fp, "# pseineFVO    purse seine on large pelagics\n");
	fprintf(fp, "# pseineFP     purse seine on planktivores\n");
	fprintf(fp, "# trapBMS      trap on macro- and megazoobenthos\n");
	fprintf(fp, "# trapFD       trap on demersal fish\n");
	fprintf(fp, "# dtrawlBMS    demersal trawl on macrozoobenthos\n");
	fprintf(fp, "# dtrawlCEP    demersal trawl on cephalopds\n");
	fprintf(fp, "# dtrawlFD     demersal trawl on demersal fish\n");
	fprintf(fp, "# dtrawlFDB    demersal trawl on shallow demersal fish\n");
	fprintf(fp, "# dtrawlFDO    demersal trawl on longlived deep demersal fish\n");
	fprintf(fp, "# midwcFD      midwater trawl on demersal fish\n");
	fprintf(fp, "# dseineFDB    danish seine on shallow demersal fish\n");
	fprintf(fp, "# dlineFD      demersal line on demersal fish\n");
	fprintf(fp, "# dlineFVS     demersal line on piscivorous fish\n");
	fprintf(fp, "# dlineSH      demersal line on demersal sharks\n");
	fprintf(fp, "# diveBG       dive on benthic invertebrates\n");
	fprintf(fp, "# pseineFVS    purse seine on piscivores\n");
	fprintf(fp, "# cullPIN      cull of pinnipeds\n");
	fprintf(fp, "# recfish      recreational fishing\n");
	fprintf(fp, "# ptrawlPWN    prawn trawl on prawns\n");
	fprintf(fp, "# dtrawlFBP    demersal trawl on benthopelagics\n");
	fprintf(fp, "# midwcZL      midwater trawl on large zooplankton (e.g. krill)\n");
	fprintf(fp, "# trapFDE      trap on shallow demersals\n");
	fprintf(fp, "# dlineFDE     line on shallow demersals\n");
	fprintf(fp, "# netFDE       net on shallow demersals\n");
	fprintf(fp, "# midwcPWN     midwater trawl on prawns\n");
	fprintf(fp, "# mowMA        mowing macroalgae\n");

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
FILE *checkLogFileSize(FILE *llogfp, MSEBoxModel *bm) {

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

		if ((fp = fopen(bm->logFileName, "w")) == NULL)
			quit("initLogFile: Can't open %s\n", bm->logFileName);

		bm->logFile = fp;
		return fp;
	}
	bm->logFile = llogfp;
	return llogfp;
}

/**
 * \brief Routine to initialise halt file
 *
 */
void initHaltFile(MSEBoxModel *bm) {
	FILE *fp;
	char *fname = "delete_to_halt_run";

	/* Create file */
	if ((fp = fopen(fname, "w")) == NULL)
		quit("initHaltFile: Can't open %s\n", fname);

	/* Close file so can be used by main loop */
	fclose(fp);

	return;
}

/**
 * \brief This routine calls the shutdown procedures
 *
 */
void modelshutdown(MSEBoxModel *bm) {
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
	free3d((FPTYPE***) newwctr);
	free3d((FPTYPE***) newsedtr);

	i_free2d(bm->checkedalready);
	free2d(dvol);
	free3d(dtr);
	i_free1d(bm->nsboxes);
	i_free1d(bm->nsboxes_other);
	i_free1d(bm->nsboxes_intense);

	free1d(bm->init_scalar);
	if(bm->estBo)
		free1d(bm->estBo);
	free2d(bm->portindx);
	c_free2d(bm->portindxNAME);

	free1d(bm->estinitpop);
	free2d(bm->diagnost);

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
		Assess_Free(bm);

	Ecology_Free(bm);
	Manage_Free(bm);
	Harvest_Free(bm);
	freePhysics(bm);
	Economic_Free(bm);
	/* If defined free up the CLAM module */
#ifdef _LINKCLAM
	if(do_CLAMLinkage) {
		CLAM_Free(bm);
	}
#endif
	/* Free memory allocated for the geometry. */
	printf("Freeing box geometry\n");
	freeMSEBoxModelGeom(bm);

	/* Free biological arrays */
	printf("Freeing biological arrays\n");

	free3d(bm->pSPageeat);
	free4d(bm->pSPFCeat);
	free4d(bm->pSPVERTeat);
	free2d(bm->pFLEET);
	//free2d(bm->VERT_PREYeaten);
	//free2d(bm->FSPB);

	free3d(bm->mS);

	if(bm->larvaldistrib)
		free2d(bm->larvaldistrib);
	if(bm->connectivitymatrix)
		free4d(bm->connectivitymatrix);

	free2d(bm->recruit_hdistrib);
	free3d(bm->refuge_status);
	i_free3d(bm->scaling_indices);

	i_free3d(bm->HABITATlike);
	i_free2d(bm->stock_struct);
	free3d(bm->stock_struct_prop);
	i_free2d(bm->v_stock_struct);
	free2d(bm->coveramt);
	free4d(bm->tempVERTpopratio);
	free1d(bm->totinitpop);
	free1d(bm->totfishpop);
	//free4d(bm->agingVERT);
	free2d(bm->agingMIG);
	free1d(bm->totbiom);
	i_free1d(bm->regID);
	free2d(bm->reg_prop);
	free2d(bm->initreg_prop);
	free2d(bm->lastreg_prop);

	free4d(bm->distrib);
	i_free1d(bm->tseconid);

	/* Free name arrays */
	printf("Freeing names\n");
	c_free2d(bm->fisheryParamNAME);

	/* Free fishery arrays  */
	printf("Freeing fisheries arrays\n");

	free2d(bm->calcMnum);
	free3d(bm->calcMnumPerPred);

	free2d(bm->calcMLinearMort);
	free2d(bm->calcMQuadMort);
	free2d(bm->calcMPredMort);

	free2d(bm->calcFnum);
	free2d(bm->calcNstart);
	free2d(bm->calcNstartPerPred);
	free2d(bm->FISHERYprms);
	i_free2d(bm->FISHERYtarget);

	free3d(bm->SP_FISHERYprms);
	free2d(bm->FishingResults);
	free2d(bm->FCcaught);
	free2d(bm->FCdiscard);
	;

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
	free2d(bm->EffortPenalty);
	free2d(bm->GhostEffort);
	free3d(bm->LastCatch);
	free2d(bm->fishstat);
	free1d(bm->DAScalc);

	i_free2d(bm->FC_HABITATlike);

	/* These arrays are only allocated if the fisheries module is in use */
	if (bm->flag_fisheries_on) {
		free2d(bm->MPA);
		free4d(bm->MPAlist);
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

	free2d(bm->RecCatch);
	free3d(bm->RegionalData);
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

	i_free3d(bm->TAC_over);
	free1d(bm->TotCumRecCatch);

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

	c_free2d(bm->ecolindxNAME);

	c_free2d(bm->econindxNAME);
	c_free2d(bm->SUBFLEETeconindxNAME);

	printf("Freeing physiochem property memory\n");
	Ecology_PhysioChem_Free(bm);

	/* Free up the structures allocated by the util lib */
	Util_Free(bm);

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

void Util_Usage() {
	// Old code quit("Util_Usage: bm -i input.nc dump -o output.nc -s summary.nc -g grow_eat.nc -c fishing.nc -d detailed_fishing.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -h harvest.prm -a assess.prm -e economics.prm\n\n Also check diagnostic_blank.nc appropriate bgm file present\n");
	quit(
			"Util_Usage: atlantis -i input.nc dump -o output.nc -r run.prm -f force.prm -p physics.prm -b biology.prm -a assess.prm -e economics.prm -s functionGroupFile.prm -p fisheries.csv\n\n Other output files will be generated automatically. Also check diagnostic_blank.nc appropriate bgm file present\n");
}

