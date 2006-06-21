/************************************************************************************

   File:	ateconomic.c
   Author:	Beth Fulton
   Created:	27/10/2004
   Purpose:	C file for economic models for Atlantis
   Revisions: 27/10/2004 Created the file

			  29/9/2005 Added Simple_Econ_Indicators() routine

			  2/10/2005 Added structure of Economics() routine

******************************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "ateconomic.h"

/******************************************************************************************
Boxmodel annual economic routines
*/
void Annual_Economics(MSEBoxModel *bm, FILE *llogfp)
{
	/** Update Economic Indices and Output them **/
	Update_Econ_Indx(bm, llogfp);
	Update_Port_Indx(bm, llogfp);
	Output_Econ_Indx(bm);
	Output_Econ_Meas(bm);
	Output_Port_Meas(bm);

	/** Quota allocations **/
	Annual_Quota_Allocation(bm, llogfp);

	/** Annual scale economic decisions - also write out econ indicators at this scale **/
	Annual_Effort_Schedule(bm, llogfp);

	return;
}

/******************************************************************************************
Boxmodel economic routines
*/
void Economics(MSEBoxModel *bm, FILE *llogfp)
{
	/* Divide current catch amongst subfleets */
	Allocate_Catch(bm, llogfp);

	/** Coarse scale economic decisions 
	 Roughly monthly level calculations, some part of quota calulations, but
	 also seasonal-level effort allocation decisions
	**/

	/* Call indicator calculations */
	if(!bm->TofY || bm->newmonth){
		Economic_Indicators(bm, llogfp);

	/* Update other economic and social concerns */
		Economic_Response(bm, llogfp);
	}

	/* Allocate effort accordingly */
	if(bm->newmonth)
		Monthly_Effort_Schedule(bm, llogfp);

	/** Fine scale economic decisions 
	 Quota trading happens at this scale, time scale is typically about one week 
	**/
	if(bm->newweek){
		Quota_trade(bm, llogfp);

	/** Calculate final realised effort allocation **/
		Allocate_Final_Effort(bm, llogfp);
	}

	return;
}


