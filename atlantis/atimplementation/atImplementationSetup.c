/*
 * atImplementationSetup.c
 *
 *  Created on: 07/07/2009
 *      Author: Bec Gorton
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include <atImplementation.h>
#include <convertXML.h>

/**
 * Variables that are local to this file.
 */
int TAC_max_num_changes;

/**
 * \brief Calculate the maximum number of events - these values are required to allocate arrays of the
 * correct size.
 */
void calulateImplementationMaxEvents(MSEBoxModel *bm){

	TAC_max_num_changes = getMaxFISHERYParmValue(bm, TAC_num_changes_id ) + 1;
}

/**
 * \brief Allocate the implementation arrays that can only be allocated after the first pass of the
 * input file.
 *
 */
void allocateImplementationPostLoad(MSEBoxModel *bm){

	bm->atImplementationModule->TACchange = AllocInit4DArrayDouble ( 3, TAC_max_num_changes, bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );
}


/**
 * \brief Initialise the management implementation module.
 *
 */
void initImplementation(MSEBoxModel *bm, FILE *llogfp){

	char convertedXMLFileName[50];

	if ( !bm->flag_fisheries_on ){
		return;
	}

	strcpy(convertedXMLFileName, "implementation.xml");

	printf("convertedXMLFileName = %s\n",convertedXMLFileName);

	/* Convert the input file to XML */
	convertImplementationToXML(bm, bm->fishprmIfname, convertedXMLFileName);

	//readModelManagementImplementationParameters(bm, convertedXMLFileName);

	calulateImplementationMaxEvents(bm);
}
