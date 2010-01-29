/**************************************************************************//**
\file
\brief 	C file for output of economic indicators and information for Atlantis
\ingroup ateconomic

   File:	ateconio.c
   Author:	Beth Fulton
   Created:	19/10/2006
   Purpose:	C file for output of economic indicators and information for Atlantis
   Revisions: 19/10/2006 Created the file from ateconomicindicator.c

			  19/10/2006 Added output of bm->Trades[][]

			  02-02-2009 Bec Gorton
			  Removed all references to static input files. These have been moved into the atEconomicModule.

			  29-04-2009 Bec Gorton
			  Added the economicModule code to the svn repository.

			  28-10-2009 Bec Gorton
			  Removed references to the K_num_fished_sp and K_num_impacted_sp. Arrays that were this
		      size have been resized to K_num_tot_sp.



******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "ateconomic.h"

/**************************************************************************//**
 *
 *	\brief Write out economic indicators per subfleet
 *
 *****************************************************************************/

void Output_Econ_Indx(MSEBoxModel *bm)
{

	if( verbose )
		fprintf(stderr,"Writing annual economic indices\n");

	/* Initialise files if necessary */
	if( !bm->atEconomicModule->anneconindfp )
		bm->atEconomicModule->anneconindfp = initEconIndFile(bm);
	if( !bm->atEconomicModule->pricesfp )
		bm->atEconomicModule->pricesfp = initPriceFile(bm);

	/* Write output */
	writeEconInd(bm->atEconomicModule->anneconindfp, bm);
	writePrices(bm->atEconomicModule->pricesfp,bm);

	return;
}

/**************************************************************************//**
 * \brief Routine to initialise fishery performance measure information file
 *
 *****************************************************************************/
FILE * initEconIndFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
	int sp = 0;

	/** Create filename **/
	sprintf(fname,"%sEconSubIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initEconMeasFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery Subfleet");

	/* Economic performance measures */
	for(sp=0; sp<K_sub_fleet_reporting; sp++){
		fprintf(fid," %s", bm->SUBFLEETeconindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writeEconInd(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, nf = 0, ns = 0;

	if( verbose > 1)
		fprintf(stderr,"Write subfleet economic indices\n");

	/* Write catch values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){
			/* Write time, fishery and subfleet */
			fprintf(fid,"%e %s %d", bm->dayt, FisheryArray[nf].fisheryCode, ns);

			/* Economic indicators */
			for(sp=0; sp<K_sub_fleet_reporting; sp++){
				fprintf(fid," %e", bm->SUBFLEET_ECONprms[nf][ns][sp]);
			}
			fprintf(fid,"\n");
		}
	}


	return;
}

/**************************************************************************//**
 * \brief Effort schedule reporting
 *
 *****************************************************************************/
void Output_EffortSchedule(MSEBoxModel *bm)
{
	if( verbose )
		fprintf(stderr,"Writing annual effort schedule\n");

	/* Initialise files if necessary */
	if( !bm->atEconomicModule->efftschedfp)
		bm->atEconomicModule->efftschedfp = initEffortScheduleFile(bm);

	/* Write output */
	writeEffortScehdule(bm->atEconomicModule->efftschedfp, bm);

	return;
}

void Output_RealisedSchedule(MSEBoxModel *bm)
{

	if( verbose )
		fprintf(stderr,"Writing realised annual effort schedule\n");

	/* Initialise files if necessary */
	if( !bm->atEconomicModule->realefftschedfp)
		bm->atEconomicModule->realefftschedfp = initRealEffortScheduleFile(bm);

	/* Write output */
	writeRealEffortScehdule(bm->atEconomicModule->realefftschedfp, bm);

	return;
}

/**************************************************************************//**
 *	\brief Routine to initialise effort schedule reporting file
 *
 *****************************************************************************/
FILE * initEffortScheduleFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];

	/** Create filename **/
	sprintf(fname,"%sEffortSchedIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initEffortScheduleFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery Subfleet Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
*
*	\brief Routine to initialise effort schedule reporting file
*
******************************************************************************/
FILE * initRealEffortScheduleFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];

	/** Create filename **/
	sprintf(fname,"%sRealEffortSchedIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initRealEffortScheduleFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery Subfleet Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec\n");

    /* Return file pointer */
    return(fid);
}

void writeEffortScehdule(FILE *fid, MSEBoxModel *bm)
{
    int nf = 0, ns = 0, month = 0;

	if( verbose > 1)
		fprintf(stderr,"Write gross effort schedule\n");

	/* Write effort schedule values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<max(1,bm->FISHERYprms[nf][nsubfleets_id]); ns++){

			/* Write time and port */
			fprintf(fid,"%e %s %d", bm->dayt, FisheryArray[nf].fisheryCode, ns);

			/* Economic effort schedule */
			for(month=0; month<12; month++){
				fprintf(fid," %e", bm->EffortSchedule[nf][ns][month][expect_id]);
			}
			fprintf(fid,"\n");
		}
	}

	return;
}

void writeRealEffortScehdule(FILE *fid, MSEBoxModel *bm)
{
    int nf = 0, ns = 0, month = 0;

	if( verbose > 1)
		fprintf(stderr,"Write realised gross effort schedule\n");

	/* Write predicted effort schedule values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<max(1,bm->FISHERYprms[nf][nsubfleets_id]); ns++){

			/* Write time and port */
			fprintf(fid,"%e %s %d", bm->dayt, FisheryArray[nf].fisheryCode, ns);

			/* Economic effort schedule */
			for(month=0; month<12; month++){
				fprintf(fid," %e", bm->EffortSchedule[nf][ns][month][expect_id]);
			}
			fprintf(fid,"\n");
		}
	}

	/* Write realised effort schedule values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<max(1,bm->FISHERYprms[nf][nsubfleets_id]); ns++){

			/* Write time and port */
			fprintf(fid,"%e %s %d", bm->dayt, FisheryArray[nf].fisheryCode, ns);

			/* Realised effort schedule */
			for(month=0; month<12; month++){
				fprintf(fid," %e", bm->EffortSchedule[nf][ns][month][current_id]);
			}
			fprintf(fid,"\n");
		}
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Quota trade reporting
 *
 *****************************************************************************/
void Output_Trades(MSEBoxModel *bm)
{
	//static FILE *tradefp = NULL;

	if( verbose )
		fprintf(stderr,"Writing quota trading statistics\n");

	/* Initialise files if necessary */
	if(!bm->atEconomicModule->tradefp)
		bm->atEconomicModule->tradefp = initTradesFile(bm);

	/* Write output */
	writeTrades(bm->atEconomicModule->tradefp, bm);


	return;
}

/**************************************************************************//**
 *	\brief Routine to initialise effort schedule reporting file
 *
 *****************************************************************************/
FILE * initTradesFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];

	/** Create filename **/
	sprintf(fname,"%sTradeIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initTradeFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Group Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec\n");

    /* Return file pointer */
    return(fid);
}

void writeTrades(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, month = 0;

	if( verbose > 1)
		fprintf(stderr,"Write gross trades\n");

	/* Write Trades */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){
			/* Write time and group */
			fprintf(fid,"%e %s", bm->dayt, bm->spNAME[sp]);

			/* Trades per month */
			for(month=0; month<12; month++){
				fprintf(fid," %d", bm->Trades[month][sp]);
			}
			fprintf(fid,"\n");
		}
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Economic performance measures output
 *
 *****************************************************************************/
void Output_Econ_Meas(MSEBoxModel *bm)
{
	//static FILE *anneconfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing annual economic indices\n");

	/* Initialise files if necessary */
	if( !bm->atEconomicModule->anneconfp )
		bm->atEconomicModule->anneconfp = initEconMeasFile(bm);

	/* Write output */
	writeEconMeas(bm->atEconomicModule->anneconfp, bm);
	return;
}
/**************************************************************************//**
 *
 *	\brief Routine to initialise fishery performance measure information file
 *
 *****************************************************************************/
FILE * initEconMeasFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
	int sp = 0;

	/** Create filename **/
	sprintf(fname,"%sEconIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initEconMeasFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery");

	/* Economic performance measures */
	for(sp=0; sp<K_num_econ_indx; sp++){
		fprintf(fid," %s", bm->econindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writeEconMeas(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, nf = 0;

	if( verbose > 1)
		fprintf(stderr,"Write economic indices\n");

	/* Write catch values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		/* Write time and fishery */
		fprintf(fid,"%e %s", bm->dayt, FisheryArray[nf].fisheryCode);

		/* Economic performance measures */
		for(sp=0; sp<K_num_econ_indx; sp++){
			fprintf(fid," %e", bm->econindx[nf][sp]);
		}
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Port indices output
 *
 *****************************************************************************/
void Update_Port_Indx(MSEBoxModel *bm, FILE *llogfp)
{
	int porti = 0;

	for(porti=0; porti<bm->K_num_ports; porti++){
		bm->portindx[porti][portwgt_id] = portweight[porti];
		bm->portindx[porti][portpop_id] = bm->Port_info[porti][popactive_id];
	}

	return;
}

void Output_Port_Meas(MSEBoxModel *bm)
{
	if( verbose )
		fprintf(stderr,"Writing annual port indices\n");

	/* Initialise files if necessary */
	if( !bm->atEconomicModule->annportfp )
		bm->atEconomicModule->annportfp = initPortMeasFile(bm);

	/* Write output */
	writePortMeas(bm->atEconomicModule->annportfp, bm);
	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise fishery performance measure information file
 *
 *****************************************************************************/
FILE * initPortMeasFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
	int sp = 0;

	/** Create filename **/
	sprintf(fname,"%sPortIndx.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPortMeasFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Port");

	/* Economic performance measures */
	for(sp=0; sp<K_num_port_indx; sp++){
		fprintf(fid," %s", bm->portindxNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writePortMeas(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, nm = 0;

	if( verbose > 1)
		fprintf(stderr,"Write market performance measures\n");

	/* Write catch values */
	for(nm=0; nm<bm->K_num_ports; nm++){

		/* Write time and port */
		fprintf(fid,"%e %d", bm->dayt, nm);

		/* Economic performance measures */
		for(sp=0; sp<K_num_port_indx; sp++){
			fprintf(fid," %e", bm->portindx[nm][sp]);
		}
		fprintf(fid,"\n");
	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise fishery price measure information file
 *
 *****************************************************************************/
FILE * initPriceFile(MSEBoxModel *bm)
{
    FILE *fid;
    char fname[BMSLEN];
	int sp = 0;

	/** Create filename **/
	sprintf(fname,"%sPrices.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPriceFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fleet Subfleet");

	/* Sale prices */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		fprintf(fid," SalePrice-%s", bm->spNAME[sp]);
	}

	/* Deemed values */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		fprintf(fid," DeemVal-%s", bm->spNAME[sp]);
	}

	/* Quota prices */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		fprintf(fid," QuotaPrice-%s", bm->spNAME[sp]);
	}

	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

void writePrices(FILE *fid, MSEBoxModel *bm)
{
    int sp = 0, nf = 0, ns = 0, spp_id = 0;

	if( verbose > 1)
		fprintf(stderr,"Write market performance measures\n");

	/* Write prices */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		for(ns=0; ns<bm->FISHERYprms[nf][nsubfleets_id]; ns++){

			/* Write time and fleet info */
			fprintf(fid,"%e %s %d", bm->dayt, FisheryArray[nf].fisheryCode, ns);

			/* Sale prices */
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				spp_id = bm->SPid[sp];
				fprintf(fid," %e", bm->SP_FISHERYprms[spp_id][nf][saleprice_id]);
			}

			/* Deemed values */
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				spp_id = bm->SPid[sp];
				fprintf(fid," %e", bm->SP_FISHERYprms[spp_id][nf][deemprice_id]);
			}

			/* Quota prices */
			for(sp=0; sp<bm->K_num_fished_sp; sp++){
				fprintf(fid," %e", bm->QuotaAlloc[nf][ns][sp][quotaprice_id]);
			}
			fprintf(fid,"\n");
		}
	}

	return;
}
