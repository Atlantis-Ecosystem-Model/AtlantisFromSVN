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
#include <time.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>


//#include "atlantisboxmodel.h"
#include <atecology.h>
#include <atbiology.h>
/****************************************************************************
Main run routine
*/
int main(int argc, char *argv[]) {
    MSEBoxModel bm;
	double dtscale = 0;
    int b = 0, halt = 0;
	//int rit;
    double **yp;
    double **yf;
//	int i;
	double execTime;
   // int i;
	//FILE *fp;
	

	//double next_logrenew;  Used for case where wanted to continually refresh the log.txt file so didn't get too big to load
	char keystrname[BMSLEN];
	int nummigsp;// = bm->K_num_vert_sp + K_num_migrating_inverts;


	/** Set up heap check **/
	/* Get the current state of the flag and store it in a temporary variable */
	//int tmpFlag = _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG );

	/* Turn On - Check heap every time there is an allocation request */
	//tmpFlag |= _CRTDBG_CHECK_ALWAYS_DF;

	/* Set the new state for the flag */
	//_CrtSetDbgFlag( tmpFlag );


    /* Set up the model */
    setupMSEBoxModel(argc,argv,&bm);
    
    
//    fp = fopen("ecologyArrays.txt", "w");
//	if(fp == NULL)
//		quit("failed to open ecologyArrays.txt output file\n");
//
//	outputEcologyData(&bm, fp);
//	fclose(fp);
//
//	fp = fopen("ecoonomicArrays.txt", "w");
//	if(fp == NULL)
//		quit("failed to open economicArrays.txt output file\n");
//
//	outputEconomicData(&bm, fp);
//	fclose(fp);
//
//	fp = fopen("assessArrays.txt", "w");
//	if(fp == NULL)
//		quit("failed to open assessArrays.txt output file\n");
//
//	outputAssessData(&bm, fp);
//	fclose(fp);
//
//	fp = fopen("manageArrays.txt", "w");
//	if(fp == NULL)
//		quit("failed to open manageArrays.txt output file\n");
//
//	outputManageData(&bm, fp);
//	fclose(fp);
//
//	quit("");
//    
//    quit("");
    //next_logrenew = 3.0;
    //rit = 0;

	/*fp = fopen("ecologyArrays.txt", "w");
	if(fp == NULL)
		quit("failed to open ecologyArrays.txt output file\n");

	outputEcologyData(&bm, fp);
	fclose(fp);

	fp = fopen("ecoonomicArrays.txt", "w");
	if(fp == NULL)
		quit("failed to open economicArrays.txt output file\n");

	outputEconomicData(&bm, fp);
	fclose(fp);

	fp = fopen("assessArrays.txt", "w");
	if(fp == NULL)
		quit("failed to open assessArrays.txt output file\n");

	outputAssessData(&bm, fp);
	fclose(fp);

	fp = fopen("manageArrays.txt", "w");
	if(fp == NULL)
		quit("failed to open manageArrays.txt output file\n");

	outputManageData(&bm, fp);
	fclose(fp);

	quit("");*/

	nummigsp = bm.K_num_vert_sp + K_num_migrating_inverts;

	if(logfp == NULL)
	{
		quit("logfp is null\n");

	}

#if 0
    /* Set signal to allow clean up on SIGTERM */
    signal(SIGTERM,setkill);
#endif

    /* Allocate memory for fluxes */
    yp = d_alloc2d(bm.ntracer,bm.wcnz+bm.sednz);
    yf = d_alloc2d(bm.ntracer,bm.wcnz+bm.sednz);

    /* Allocate memory for new values at each time step */
    switch ( sizeof(FPTYPE) ) {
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
    if ( (haltfp=fopen("delete_to_halt_run","r")) == NULL ) {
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


	//	newwctr = (FPTYPE ***)f_alloc3d(bm.ntracer,bm.wcnz,bm.nbox);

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


	execTime = clock()/ (double)CLOCKS_PER_SEC;
	printf("execTime = %f\n", execTime );

    exit(0);

}


