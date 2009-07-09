/*
 * atImplementationSetup.c
 *
 *  Created on: 7/07/2009
 *      Author: bec
 */





/*  Open library routines */
/*  Open library routines */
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

}
