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
					Got rid of lots of crap that was being written to stdout.

					03-02-2010 Bec Gorton
					Changed the main code to use the updated function names in each of the
					libraraies.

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


#include <atlantisboxmodel.h>
#include <atlantisutil.h>
#include <atecologylib.h>
#include <atHarvestLib.h>
#include <atManageLib.h>
#include <atecologyModule.h>
#include <atComms.h>

#ifdef _WIN32
#include "atCLAMLink.h"

#endif

/****************************************************************************
Main run routine


	At the start of each time step the tracers are copied into a temporary array called newwctr.
	The values


*/
int main(int argc, char *argv[]) {
    MSEBoxModel bm;
	FPTYPE dtscale = 0;
    int b = 0, halt = 0;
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


	/** Set up heap check **/
	/* Get the current state of the flag and store it in a temporary variable */
	//int tmpFlag = _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG );

	/* Turn On - Check heap every time there is an allocation request */
	//tmpFlag |= _CRTDBG_CHECK_ALWAYS_DF;

	/* Set the new state for the flag */
	//_CrtSetDbgFlag( tmpFlag );

//	biomass = AllocInit2DArrayDouble(10, 10, 0);
//
//	for(i = 0; i < 10; i++)
//		for(j = 0; j < 10; j++)
//			biomass[i][j] = i * j;
//

	/* Please ignore this code. Its used ot test the EwE linkage code. Should always be commented out. */
	//TestLocal();
	//setupEwECommunication();
//	setBiomass("PL", biomass, 10, 10);
//	runModel();
//	getBiomass("PL", biomass, 100, 100);
	//quit("");

	//sayHello(0, NULL);
	//sayEwEHello(Soapargc, Soapargv);
	//quit("");


	/* Again this is code used to link to the CLAM model - it should also always be commented out */
	/*startCLAM(&bm, "clam.prm");
	quit("");*/

    /* Set up the model */
    setupMSEBoxModel(argc,argv,&bm);
//    createTableOutput(&bm);
//    quit("");


	if(logfp == NULL)
	{
		quit("logfp is null\n");

	}

#if 0
    /* Set signal to allow clean up on SIGTERM */
    signal(SIGTERM,setkill);
#endif

    /* Allocate memory for new values at each time step */
    /* Need to keep these */
    newwctr = (FPTYPE ***)alloc3d(bm.ntracer,bm.wcnz,bm.nbox);
    newsedtr = (FPTYPE ***)alloc3d(bm.ntracer,bm.sednz,bm.nbox);

    /* Store model start time */
    bm.tstart = bm.t;
    bm.nt = 0;

    /* First check to see if can continue run or need to come to premature stop.
    To do this check to see if can open dummy halt file in current directory */
    if ( (haltfp=fopen("delete_to_halt_run","r")) == NULL ) {
        printf("warning: Can't open delete_to_halt_run file so ending the run\n");
        halt = 1;
    } else {
        halt = 0;
        fclose(haltfp);
    }

//    value = 0.0;
//
//    value += 1.78879788740319023432e+00;
//    value += 1.93714718270245311871e+00;
//    value += 1.35479627883276210198e+00;
//    value += 5.64585791525700625426e-03;
//    value += 2.12735813760239716254e-10;
//    value += 6.38903863657806048160e-01;
//    value += 4.77984978854600894849e-02;
//    value += 1.18205955214368998822e-03;
//    value += 9.50109901367058029553e-02;
//    value += 1.44892220757531886566e-01;
//    value += 5.70814361217099053292e-01;
//    value += 1.00000000000000003643e-10;
//
//	printf("value = %.20e\n", value);
//
//    value = 0.0;
//    value += 1.78879788740319023432e+00;
//    value += 1.93714718270245311871e+00;
//    value += 1.35479627883276210198e+00;
//    value += 5.64585791525700625426e-03;
//    value += 2.12735813760239716254e-10;
//    value += 6.38903863657806048160e-01;
//    value += 4.77984978854600894849e-02;
//
//    value += 1.18205955214368998822e-03;
//    value += 9.50109901367058029553e-02;
//    value += 1.44892220757531886566e-01;
//    value += 5.70814361217099053292e-01;
//    value += 1.00000000000000003643e-10;
//
//    printf("value = %.20e\n", value);
//
//    value = 0.0;
//	value += 5.64585791525700625426e-03;
//	value += 1.18205955214368998822e-03;
//	value += 9.50109901367058029553e-02;
//	value += 4.77984978854600894849e-02;
//	value += 1.00000000000000003643e-10;
//	value += 5.70814361217099053292e-01;
//	value += 1.44892220757531886566e-01;
//	value += 1.93714718270245311871e+00;
//	value += 2.12735813760239716254e-10;
//	value += 6.38903863657806048160e-01;
//	value += 1.78879788740319023432e+00;
//	value += 1.35479627883276210198e+00;
//
//	printf("value = %.20e\n", value);
//
//    quit("");

//    for(b=0; b<bm.nbox; b++) {
//    	if( bm.boxes[b].type != BOUNDARY ) {
//    		k = bm.boxes[b].nz -1;
//    		n = 9;
//			sn = FunctGroupArray[SB_id].structNTracers[n];
//			rn = FunctGroupArray[SB_id].resNTracers[n];
//			den = FunctGroupArray[SB_id].NumsTracers[n];
//			SBbiomass += (bm.boxes[b].tr[k][sn]+bm.boxes[b].tr[k][rn]) * bm.boxes[b].tr[k][den];
//
//    	}
//    }
//
//    printf("biomass = %e\n", SBbiomass);
//    quit("");

    //killed = TRUE;
    /* Loop for each time step */
    while( !killed && (bm.t<bm.tstop) && !halt) {

        if(verbose > 1)
			printf("Call checking time\n");

		/* Check the time */
		TimeCheck(&bm, bm.t, bm.dt, logfp);

		/* Print current time */
		printf("t = %.10g, hd.t = %.10g, TofY: %d\n",bm.t / 86400.0, bm.hd.t / 86400.0, bm.TofY);
		if(verbose > 1)
			fprintf(logfp, "t = %.10g, hd.t = %.10g, TofY: %d\n",bm.t / 86400.0, bm.hd.t / 86400.0, bm.TofY);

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
			Harvest_Refresh_Fishing_Stats(&bm);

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
		if( do_assess ){
            printf("Call doing assessment \n");
			if( (bm.TofY == 0) && bm.flagday)
				Annual_Assess_Schedule(&bm, logfp);
			Assess_resources(&bm, logfp);
		}

		/* Annual fisheries management decisions (TACS and seasonal closure dates)
		- has to occur after migrations as that's when total biomasses calculated
		when using perfect knowledge managers */
		if(verbose > 1)
			printf("Annual management and economics \n");

		if( (bm.TofY == 0) && bm.flagday){

			if(verbose > 1)
				printf("Call annual fisheries, management and economics related things (if appropriate)\n");

			/* Output any natural mortality estimates before used and
			   reset in assessment cycle of Annual_Fisheries_Mgmt()
			 */
			Ecology_Output_Mort_Estimates(&bm, logfp);
			Ecology_Output_Mort_Per_Pred_Estimates(&bm, logfp);

			if(bm.flag_fisheries_on){
                printf("Call annual fisheries, management and economics related things (if appropriate)\n");

                Harvest_Annual_Calculations(&bm, logfp);
                Manage_Annual_Calculations(&bm, logfp);

				//Annual_Fisheries_Mgmt(&bm, logfp);
				if(bm.flagecon_on)
					Annual_Economics(&bm, logfp);
				Harvest_Annual_Reset(&bm, logfp);
			}
		}

		/* Calculate total effort */
		if(verbose > 1)
			printf("Call effort allocation and economics (if appropriate)\n");

		if( do_manage && bm.flag_fisheries_on ){
            printf("Call effort allocation and economics (if appropriate)\n");
			/* Reset bimonthly effort if need be */
			if(bm.Council_needed)
				Manage_Visit_Council(&bm, logfp);

			if( bm.flagecon_on ){
                printf("Call economics\n");
				Economics(&bm, logfp);
            }

			Manage_Calculate_Total_Effort(&bm, logfp);

			/* To increase speed in debugging use this to provide fisheries with catches
			while skipping biology.
			*/
			if(!do_biology){
				Harvest_Skip_biology(&bm, logfp);
			}
		}

		if( do_biology ) {

			/* Annual biological events such as spawning and migration dates set */
			if( (bm.TofY == 0) && bm.flagday){

				if(verbose > 1)
					printf("Call annual biological activities");

				Ecology_Annual(&bm, logfp);
			}

			if(verbose > 1)
				printf("Call migration of vertebrates\n");

			/* Do any maturity updating */
			Update_Invert_Cohorts(&bm, logfp);
			Update_Aged_Cohorts(&bm, logfp);

			/* Calculate total vertebrates for the area and perform migrations */
			if(bm.fishmove)
				Total_Verts_And_Migration(&bm, bm.dt, logfp);

			InvadingSpecies(&bm, bm.dt, logfp);

			if(fishtest){
				TestFishTotal(&bm, newwctr, use_bm, "After vertebrate movement", logfp);
			}

			Ecology_Calculate_Total_Abundance(&bm, bm.dt, 0, logfp);

			if(verbose > 1)
				printf("Call migration of invertebrates\n");

			/* Perform invertebrate migrations */
			Invert_Migration(&bm, bm.dt, logfp);
			if(verbose > 1)
				printf("Call ecology\n");

			/* Do biological processes - step through biology for each box */
 			for(b=0; b<bm.nbox; b++) {
				if( bm.boxes[b].type != BOUNDARY ) {

					/* Update overlap between group and fisheries distributions */
					if (bm.flag_fisheries_on) {
						Harvest_Update_Habitat_Overlap(&bm, bm.boxes[b].n);
					}

					Ecology_Box_Biology(&bm, &bm.boxes[b], bm.dt, logfp);

					/* Check fish abundance */
					if(fishtest && bm.checkbox){
						sprintf(keystrname,"After box %d", b);
						TestFishTotal(&bm, newwctr, use_tr, keystrname, logfp);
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

		logfp = checkLogFileSize(logfp, &bm);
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
    if (bm.fishout) {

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


	execTime = clock()/ (FPTYPE)CLOCKS_PER_SEC;
	printf("execTime = %e\n", execTime );

    exit(0);

}


