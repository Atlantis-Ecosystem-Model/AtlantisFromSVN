/**
 * 	\ingroup atImplementationLib
 *	\file atImplementationSetup.c
 *
 *  Created on: 07/07/2009
 *      Author: Bec Gorton
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <atImplementation.h>
#include <convertXML.h>

/**
 * \brief Initialise the management implementation module.
 *
 */
void Implementation_Init(MSEBoxModel *bm, FILE *llogfp){

	char convertedXMLFileName[50];

	if ( !bm->flag_fisheries_on ){
		return;
	}

	strcpy(convertedXMLFileName, "implementation.xml");

	printf("convertedXMLFileName = %s\n",convertedXMLFileName);

	/* Convert the input file to XML */
	convertImplementationToXML(bm, bm->fishprmIfname, convertedXMLFileName);

	readModelManageImplParameters(bm, convertedXMLFileName);
}

/**
 * \brief Free the memory allocated by the Implementation library.
 *
 *
 */
void Implemtation_Free(MSEBoxModel *bm, FILE *llohfp){
	free4d(TACchange);
}
