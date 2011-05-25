/************************************************************************************
\ingroup atmanage
   File:	atmanageio.c
   Author:	Beth Fulton
   Created:	20/7/2006
   Purpose:	C file for fisheries management summary output
   Revisions: 20/7/2006 Created from the write routines once stored in atannualmanage.c file


	28/11/2008 Bec Gorton
	Moved the static files into the manageModule so that they can be freed at the
	end of the model run.

	27-04-2010 Bec Gorton
	Added code to print out information about the brokenStick management strategy.
******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/*******************************************************************************************
Routines to report the aggregate fisheries statistics to date - done on an annual basis,
as only called from Annual_Fisheries_Mgmt()
*/

void Report_Annual_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp)
{
//    static FILE *anncatchfp = NULL;
//	static FILE *annreccatchfp = NULL;
//	static FILE *anncpffp = NULL;
//	static FILE *anndiscardfp = NULL;
//	static FILE *anneffortfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing annual catch and effort output (instead of puting it in a logfile)\n");

	/* Initialise files if necessary */
	if( !bm->atManageModule->anncatchfp )
		bm->atManageModule->anncatchfp = initAnnCatchFile(bm);
	if( !bm->atManageModule->annreccatchfp )
		bm->atManageModule->annreccatchfp = initAnnRecCatchFile(bm);
	if( !bm->atManageModule->anndiscardfp )
		bm->atManageModule->anndiscardfp = initAnnDiscardFile(bm);
	if( !bm->atManageModule->anncpffp )
		bm->atManageModule->anncpffp = initAnnCatchPerFisheryFile(bm);
	if( !bm->atManageModule->anndpffp )
		bm->atManageModule->anndpffp = initAnnDiscardPerFisheryFile(bm);
	if( !bm->atManageModule->anneffortfp )
		bm->atManageModule->anneffortfp = initAnnEffortFile(bm);

	/* Write output */
	writeAnnCatch(bm->atManageModule->anncatchfp,bm->atManageModule->anndiscardfp,
			bm->atManageModule->annreccatchfp,bm,llogfp);
	writeAnnCatchPerFishery(bm->atManageModule->anncpffp,bm,llogfp);
	writeAnnDiscardPerFishery(bm->atManageModule->anndpffp,bm,llogfp);
	writeAnnEffort(bm->atManageModule->anneffortfp,bm,llogfp);

	return;
}

/*******************************************************************************************
A routine to report the annual TACs set
*/
void Report_TACs(MSEBoxModel *bm, FILE *llogfp)
{
	//static FILE *anntacfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing annual TACs as output (instead of puting it in a logfile)\n");

	/* Initialise files if necessary */
	if( !bm->atManageModule->anntacfp )
		bm->atManageModule->anntacfp = initAnnTACFile(bm);

	/* Write output */
	writeAnnTAC(bm->atManageModule->anntacfp,bm,llogfp);

	return;

}

/******************************************************************************************
File initialisation routines
*/

FILE * initAnnCatchFile(MSEBoxModel *bm)
/* Routine to initialise catch information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp = 0, flag_sp = 0, spid = 0;

	/** Create filename **/
	sprintf(fname,"%sCatch.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
    	quit("initAnnCatchFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

	/* Species caught name */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}

	/* Repeat species caught name for record of actual catch in ts files */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," TsAct%s", bm->spNAME[spid]);
	}

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

FILE * initAnnRecCatchFile(MSEBoxModel *bm)
/* Routine to initialise recreational catch information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp = 0, flag_sp = 0, spid = 0;

	/** Create filename **/
	sprintf(fname,"%sRecCatch.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAnnRecCatchFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

	/* Species caught name */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

FILE * initAnnDiscardFile(MSEBoxModel *bm)
/* Routine to initialise discard information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp, flag_sp, spid;

	/** Create filename **/
	sprintf(fname,"%sDiscard.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAnnDiscardFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

	/* Species caught name */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}
	fprintf(fid,"\n");

    /* Return file pointer */
    return(fid);
}

FILE * initAnnCatchPerFisheryFile(MSEBoxModel *bm)
/* Routine to initialise catch information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp, flag_sp, spid;

	/** Create filename **/
	sprintf(fname,"%sCatchPerFishery.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAnnCatchFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery ");

	/* Species caught name */
	for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

FILE * initAnnDiscardPerFisheryFile(MSEBoxModel *bm)
/* Routine to initialise discard information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp, flag_sp, spid;

	/** Create filename **/
	sprintf(fname,"%sDiscardPerFishery.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAnnDiscardFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time Fishery ");

	/* Species caught name */
	for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

FILE * initAnnEffortFile(MSEBoxModel *bm)
/* Routine to initialise catch information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int nf;

	/** Create filename **/
	sprintf(fname,"%sEffort.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAnnEffortFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

	/* Fisheries name */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		fprintf(fid," %s", bm->fisheryNAME[nf]);
	}
	fprintf(fid,"\n");

	/* Return file pointer */
    return(fid);
}

FILE * initAnnTACFile(MSEBoxModel *bm)
/* Routine to initialise catch information file */
{
    FILE *fid;
    char fname[BMSLEN];
	int sp, flag_sp, spid;

	/** Create filename **/
	sprintf(fname,"%sTAC.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAnnTACFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

	/* Species caught name */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %s", bm->spNAME[spid]);
	}

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

/**
 *  \brief Function to initialise the broken stick output file.
 **/
FILE * initAnnBrokenStickFile(MSEBoxModel *bm){
    FILE *fid;
    char fname[BMSLEN];

	/** Create filename **/
	sprintf(fname,"%s_BrokenStick.txt",bm->startfname);
	printf("Creating %s\n",fname);

    /** Create file **/
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
    	quit("initAnnBrokenStickFile: Can't open %s\n",fname);

    /** Column definitions **/
    fprintf(fid,"Time ");

    fprintf(fid,"SpeciesName ");
	fprintf(fid,"FisheryName ");

    fprintf(fid,"FisheryName ");

    fprintf(fid, "FCurr ");

    fprintf(fid, "FTARG ");

    fprintf(fid,"CurrentBiomass ");

    fprintf(fid,"BrokenStickScaler ");

	fprintf(fid,"\n");
    /* Return file pointer */
    return(fid);
}

/******************************************************************************************
File writing routines
*/
void writeAnnCatch(FILE *fid, FILE *fid2, FILE *fid3, MSEBoxModel *bm, FILE *llogfp)
{
    int sp = 0, flag_sp = 0, spid = 0;

	if( verbose > 1)
		fprintf(stderr,"Write total catch information\n");

	/* Write time */
	fprintf(fid,"%e", bm->dayt);
	fprintf(fid2,"%e", bm->dayt);
	fprintf(fid3,"%e", bm->dayt);

	/* Write catch values */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp){
			fprintf(fid," %f", CatchSum[sp][tscocatch_id] * bm->X_CN * mg_2_tonne);
		}
	}

	/* Write actual catch values from ts files */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid," %f", CatchSum[sp][tsactcatch_id] * bm->X_CN * mg_2_tonne);
	}
	fprintf(fid,"\n");

	/* Write discard values */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid2," %f", CatchSum[sp][tscodiscard_id] * bm->X_CN * mg_2_tonne);
	}

	fprintf(fid2,"\n");

	/* Write recreational fisheries catches */
	for(sp=0; sp<bm->K_num_impacted_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp)
			fprintf(fid3," %f", bm->TotCumRecCatch[sp] * bm->X_CN * mg_2_tonne);
	}
	fprintf(fid3,"\n");

	return;
}

void writeAnnCatchPerFishery(FILE *fid, MSEBoxModel *bm, FILE *llogfp)
{
    int sp = 0, flag_sp = 0, spid = 0, fishery_id = 0;
	double catch_2_print = 0;

	if( verbose > 1)
		fprintf(stderr,"Write catch per fishery information\n");
	fprintf(llogfp,"Write catch per fishery information\n");

	/* Write catch values */
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		fprintf(fid,"%e %s", bm->dayt, bm->fisheryNAME[fishery_id]);
		for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
			spid = bm->SPid[sp];
			flag_sp = (int)(bm->SP_prms[spid][flag_id]);
			if(flag_sp){
				if(fishery_id != recfish_id){
					catch_2_print = bm->TotCumCatch[sp][fishery_id] * bm->X_CN * mg_2_tonne;
					fprintf(fid," %f", catch_2_print);
				} else {
					catch_2_print = bm->TotCumRecCatch[sp] * bm->X_CN * mg_2_tonne;
					fprintf(fid," %f", catch_2_print);
				}
			}
		}
		fprintf(fid,"\n");
	}

	return;
}

void writeAnnDiscardPerFishery(FILE *fid, MSEBoxModel *bm, FILE *llogfp)
{
    int sp = 0, flag_sp = 0, spid = 0, fishery_id = 0;
	double discard_2_print = 0;

	if( verbose > 1)
		fprintf(stderr,"Write discards per fishery information\n");
	//fprintf(llogfp,"Write discards per fishery information\n");

	/* Write discard values */
	for(fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++){
		fprintf(fid,"%e %s", bm->dayt, bm->fisheryNAME[fishery_id]);
		for(sp=0; sp<bm->K_num_fishedtac_sp; sp++){
			spid = bm->SPid[sp];
			flag_sp = (int)(bm->SP_prms[spid][flag_id]);
			if(flag_sp){
				discard_2_print = bm->TotCumDiscards[sp][fishery_id] * bm->X_CN * mg_2_tonne;
				fprintf(fid," %f", discard_2_print);
			}
		}
		fprintf(fid,"\n");
	}

	return;
}

void writeAnnEffort(FILE *fid, MSEBoxModel *bm, FILE *llogfp)
{
    int nf = 0, b = 0;
	double toteffort = 0;

	if( verbose > 1)
		fprintf(stderr,"Write total effort information\n");

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write effort values */
	for(nf=0; nf<bm->K_num_fisheries; nf++){
		toteffort = 0;
		for(b=0; b<bm->nbox; b++){
			toteffort += bm->CumEffort[nf][b];
		}
		fprintf(fid," %f", toteffort);
	}
	fprintf(fid,"\n");

	return;
}

void writeAnnTAC(FILE *fid, MSEBoxModel *bm, FILE *llogfp)
{
    int sp = 0, flag_sp = 0, spid = 0, nf = 0, flagrecfish = 0, in_quota = 0;
	double totTAC = 0;

	if( verbose > 1)
		fprintf(stderr,"Write tac information\n");

	/* Write time */
	fprintf(fid,"%e", bm->dayt);

	/* Write TAC values */
	for(sp=0; sp<bm->K_num_fished_sp; sp++){
		spid = bm->SPid[sp];
		flag_sp = (int)(bm->SP_prms[spid][flag_id]);
		if(flag_sp){
			totTAC = 0;
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				flagrecfish = (int)(bm->FISHERYprms[nf][flagrecfish_id]);
				in_quota = bm->inQuota[nf][sp];
				if(!flagrecfish && in_quota){
					/* Don't include recfishing in quota allocation for now (as often not quota-ed)
					FIX - may have to change this if recfishing becomes quota allocated group
					*/
					/* Convert kg to tonnes */
					totTAC += bm->TACamt[sp][nf][now_id] / 1000.0;

					fprintf(llogfp,"%s TAC on %s is %e\n", bm->fisheryNAME[nf], bm->spNAME[sp], bm->TACamt[sp][nf][now_id] / 1000.0);
				}
			}
			if(totTAC < 0)
				totTAC = 0;
			fprintf(fid," %f", totTAC);		/* No conversion necessary as already in tonnes */
		}
	}
	fprintf(fid,"\n");

	return;
}

/**
 * \brief Write out
 */
void WriteAnnBrokenStickFile(MSEBoxModel *bm,  int species, int nf, double FCurr, double FTARG, double Bcurr, double scaler)
{
	if(bm->atManageModule->annBrokenStickfp == NULL){
		bm->atManageModule->annBrokenStickfp = initAnnBrokenStickFile(bm);
	}
	fprintf(bm->atManageModule->annBrokenStickfp, "%e %s %s %e %e %e %e\n", bm->dayt, bm->spNAME[species], bm->fisheryNAME[nf], FCurr, FTARG, Bcurr, scaler);
}


