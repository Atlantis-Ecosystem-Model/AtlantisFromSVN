/**************************************************************************//**
\file
\brief C file for process subroutines for south east ecological model
\ingroup atecology

   File:	attime.c
   Author:	Beth Fulton
   Created:	21/9/2004
   Purpose:	C file for process subroutines for south east ecological model
   Revisions: 11/8/2004 Created msetime.c from time routines in mseecomproc.c

			  21/9/2004 Created attime.c from msetime.c

			  16/8/2005 Put in default case for all switch statements

			  29/11/2008 Beth Fulton
			     Allowed for a wider range of timesteps (when defining night and day)

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atlog.h"
#include "atbiology.h"


/*************************************************************************//**
 *	This routine is the main procedure in the ecological module.
 *	It is called by main() in the transport module.
 *
 *	Inputs :
 *	double	t     :  current time  (seconds)
 *	double  dt    :  time range
 *
 *  Outputs :
 *  time information for the MSEBoxModel (Time of year etc)
 *****************************************************************************/
void  TimeCheck(MSEBoxModel *bm, double t, double dt, FILE *llogfp)
{
	double  ht=bm->t;	/* Was ht=bm->hd.t; but one now used gives peak	in summer when wanted */
	double  thisday = bm->dayt;
	double  lastday = bm->predayt;
	int newflagday = 0;
	int totnz = bm->wcnz + bm->sednz;
	int i = 0, j = 0;

	if(verbose > 1)
		printf("checking the time\n");


	/* Calculate time of day, time of year and temperature sensitive parameters of models */
	thisday = ht/86400.0;

	if (thisday >= (lastday + 1.0)) {
       lastday = thisday;
	   TimeOYr(bm, thisday);

		/* Reset the checked array */
		for(i=0; i<bm->nbox; i++){
			for(j=0; j<totnz; j++){
				bm->checkedalready[i][j] = 0;
			}
		}

	}

	newflagday = TimeODay(dt, lastday, thisday);

	/* Reset MSEBoxModel values */
	bm->dayt = thisday;
	bm->predayt = lastday;
	bm->flagday = newflagday;

	/* Determine activitiy states of dynamic components */
	BioActive(bm, llogfp);
	FisheryActive(bm, llogfp);

	return;
}


/**************************************************************************//**
 * \brief Computing time of year
 *
 *	Converts current elapsed time into day of the year equivalent for the
 *	purposes of seasonal activties (like spawning and migration)
 *
 *****************************************************************************/
void TimeOYr(MSEBoxModel *bm, double thisday)
{
	int DaysInQ = 0;
	int PointInYear = 0;
	int DayInQuarter = 0;
	int QuarterOfYear = 0;
	int NextQuarterOfYear = 0;
	int DayInMonth = 0;
	int ThisMonth = 0;
	int NewMonth = 0;
	int DayofWeek = bm->DofW;
	int NewWeek = 0;

	if( (thisday/365.0) < 1.0 )
		PointInYear = (int)(floor(thisday + 0.5));
	else
		PointInYear = (int)(floor((thisday/365.0 - floor(thisday/365.0))*365.0 + 0.5));

	/* Work out day of the week */
	DayofWeek++;
	if(DayofWeek > 6){
		DayofWeek = 0;
		NewWeek = 1;
	} else
		NewWeek = 0;

	/* Work out the month of the year 0 - 11 (NOT 1 - 12) */
	ThisMonth = (int)(floor(PointInYear/30.0));
	if(ThisMonth > 11)
		ThisMonth = 11;

	DayInMonth = PointInYear - 30 * ThisMonth;

	if(DayInMonth > 30)
		DayInMonth = 30;

	if((!DayInMonth) || (bm->MofY < ThisMonth))
		NewMonth = 1;

	if(NewMonth){
		if(bm->dayt < 1)
			bm->lastMofY = 11;
		else
			bm->lastMofY = bm->MofY;

	/* Work out BiMonth (i.e. which bimonthly period of the year currently in) */
		if(bm->dayt < 1)
			bm->LastBiM = 5;
		else
			bm->LastBiM = bm->BiM;
	}

	switch(ThisMonth){
	case 0:
	case 1:
		bm->BiM = 0;
		break;
	case 2:
	case 3:
		bm->BiM = 1;
		break;
	case 4:
	case 5:
		bm->BiM = 2;
		break;
	case 6:
	case 7:
		bm->BiM = 3;
		break;
	case 8:
	case 9:
		bm->BiM = 4;
		break;
	case 10:
	case 11:
		bm->BiM = 5;
		break;
	}

	/* Work out the quarter of the year etc */
	if(PointInYear <= 90) {
		QuarterOfYear = 0;
		DayInQuarter = PointInYear;
	} else if( (PointInYear > 90) && (PointInYear <= 181) ) {
		QuarterOfYear = 1;
		DayInQuarter = PointInYear - 90;
	} else if( (PointInYear > 181) && (PointInYear <= 272) ) {
		QuarterOfYear = 2;
		DayInQuarter = PointInYear - 181;
	} else {
		QuarterOfYear = 3;
		DayInQuarter = PointInYear - 272;
	}
	if( QuarterOfYear < 3 )
		DaysInQ = 91;
	else
		DaysInQ = 92;
	bm->HowFar = DayInQuarter / DaysInQ;
	if( QuarterOfYear < 3)
		NextQuarterOfYear = QuarterOfYear + 1;
	else
		NextQuarterOfYear = 0;

	/* Update values to return to the MSEBoxModel */
	bm->TofY = PointInYear;
	bm->MofY = ThisMonth;
	bm->DofM = DayInMonth;
	bm->DofQ = DayInQuarter;
	bm->QofY = QuarterOfYear;
	bm->NextQofY = NextQuarterOfYear;
	bm->newmonth = NewMonth;
	bm->DofW = DayofWeek;
	bm->newweek = NewWeek;

	return;
}


/**************************************************************************//**
 *\brief Time of Day
 *	Sets the diel flag by determining from elapsed time in the day
 *	whether it is day or night (based on the season), this allows for diel
 *	activities (such as feeding). Takes model timestep into account at
 *	present to ensure some daylight hours.
 *
 *  FIX - In future could include more sophisticated or subtle daylength model
 *
 ******************************************************************************/
int TimeODay(double modeldt, double startday, double nowday)
{
	int daytime = 0, dayswitch = 0;
	double timeleft = 0;

	daytime = 1;
	timeleft = nowday - startday;

	if( modeldt == 86400.0)
		dayswitch = 0;
	else if(modeldt == (86400.0 / 2.0))
		dayswitch = 1;
	else
		dayswitch = 2;

	switch(dayswitch){
	case one_dt: /* One timestep per day, assume always day */
		daytime = 1;
		break;
	case two_dt: /* Two timesteps per day, assume 12 hours each
			of day and night, starting with day */
		if(timeleft >= 0.5)
			daytime = 0;
		else
			daytime = 1;
		break;
	case other_dt:
		/* For any other timestep size assume first 6 hours is night,
		   then 12 hours day and then 6 hours of night 
		 */
		if((timeleft > 0.75) || (timeleft < 0.25))
			daytime = 0;
		else
			daytime = 1;

		break;
	default:
		quit("No such dayswitch defined (%d) - value must be between 0 and 2 currently\n", dayswitch);
		break;
	}

	return daytime;
}
