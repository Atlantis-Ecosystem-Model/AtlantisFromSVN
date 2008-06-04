/**************************************************************************//**
\file
\brief Routines to for sampling and assessment model calls

    File:           atsample.c
    
    Created:        8/8/2004
    
    Author:         Beth Fulton
    
    Purpose:        Routines to for sampling and assessment model calls.
		            All raw biomass (stock, catch, discard) are in mg N m-2
                    Calls for sampling, attribute calculation and assessment.

    Arguments:      bm - Pointer to box model.

    Returns:        void
    
    Revisions:      8/8/2004 Created from southeast sample.c

		            26/8/2004 Moved initialisation code to msesamplesetup.c

		            10/9/2004 Added bm->annual_sample so don't need to
		            repeat code, just loop until hit annual_sample and then
		            do assessment and account keeping routines and sections

                    12/9/2004 Added bm->flagecosysassess so only assess
		            fisheries independent data when appropriate (i.e.
		            when calculating ecosystem indicators not when using
		            standard single species assessments. Also added
		            Classical_Assessment() call.

		            20/9/2004 Added WriteAssessOut() call

		
*************************************************************************/

#include <stdarg.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include "atsample.h"

/******************** Assessment models main call routined ***************************/
void Assess_resources(MSEBoxModel *bm, FILE *llogfp)
{

	int datain = 0, nt = 0;

	nt = (int)floor(ROUNDGUARD + (bm->dt/86400.0));

	if( verbose )
		fprintf(stderr,"Assess resources\n");

	if( !bm->do_assessing ) {
		if(verbose)
			fprintf(stderr,"Not assessing resources as nothing to do (do_assessing = 0)\n");
		
		return;
	}

	/**** Ecosystem Indicators ****/
	/* Do sampling */
	if(bm->dayt == bm->tassess){
		InitDataArray(bm);
		InitArray(bm);
		PopulateArrays(bm,llogfp);
		SampleStuff(bm,llogfp);
		datain = 1;
	}

	if(bm->flagecosysassess){

		/* Do diet sampling if appropriate */			
		if((bm->dayt == bm->teatassess) && datain){
			YearOfStomach(bm,llogfp);

			/* Calculate diet based indices */
			DietIndices(bm);

		}
							
		/* Calculate Indices and write output */
		if(bm->dayt == bm->tassess){
			/* Calculate Other Indices */
			Indices(bm,llogfp);

			/* Write output files */
			WriteIndexOut(bm,nt);

		}
		
		/* Do true diet sampling if appropriate */			
		if((bm->dayt == bm->teatassess) && datain){
			RealStomachs(bm,llogfp);

			/* Calculate real OI */
			TrueDietIndices(bm);

			/* Write diet output files */
			WriteTrueDietOut(bm,nt);
			
			bm->teatassess += bm->teatassessinc  * bm->tassPatchy[nexteatij][tasseat_id];
			nexteatij++;

		}
		
		/* Calculate Attributes and Write output */
		if(bm->dayt == bm->tassess){
			/* True Values recorded */
			AtrributeValues(bm,llogfp);
		}
	}

	/**** Other forms of assessment ****/
	if(bm->dayt == bm->tassess && bm->annual_sample == numsteps){
		Classical_Assessment(bm,llogfp);
		WriteAssessOut(bm,nt);	
	}

	/* Update sample counter and next assessment data */
	if(bm->dayt == bm->tassess){
		bm->tassess += bm->tassessinc * bm->tassPatchy[nextij][tass_id];
		nextij++;
		bm->annual_sample++;
	}

	return;
}

