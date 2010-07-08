/**
 *	\file The C file containing the functions that allocation and free the atEconomicStructure.
 *
 *
 * Revisions:
 *
 *	02-11-2009 Bec Gorton
 *	Removed the closeEconomicFile function and replaced it with the generic closeAtlantisOutputFile function.
 *
 *	@author Bec Gorton 01/Dec/2008
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "ateconomic.h"

void allocateEconomicStruct(MSEBoxModel *bm){

	bm->atEconomicModule = (atEconomicStructure *)malloc(sizeof(atEconomicStructure));

	bm->atEconomicModule->anneconindfp = NULL;
	bm->atEconomicModule->pricesfp = NULL;
	bm->atEconomicModule->efftschedfp = NULL;
	bm->atEconomicModule->realefftschedfp = NULL;
	bm->atEconomicModule->tradefp = NULL;

	bm->atEconomicModule->anneconfp = NULL;

	bm->atEconomicModule->annportfp = NULL;
	bm->atEconomicModule->quotaallocfp = NULL;
	bm->atEconomicModule->tradematrixfp = NULL;
	bm->atEconomicModule->tempcatchfp = NULL;

}

void freeEconomicStruct(MSEBoxModel *bm){

	closeAtlantisOutputFile(bm->atEconomicModule->anneconindfp);
	closeAtlantisOutputFile(bm->atEconomicModule->pricesfp);
	closeAtlantisOutputFile(bm->atEconomicModule->efftschedfp);
	closeAtlantisOutputFile(bm->atEconomicModule->realefftschedfp);
	closeAtlantisOutputFile(bm->atEconomicModule->tradefp);
	closeAtlantisOutputFile(bm->atEconomicModule->anneconfp);
	closeAtlantisOutputFile(bm->atEconomicModule->annportfp);
	closeAtlantisOutputFile(bm->atEconomicModule->quotaallocfp);
	closeAtlantisOutputFile(bm->atEconomicModule->tradematrixfp);
	closeAtlantisOutputFile(bm->atEconomicModule->tempcatchfp);

	free(bm->atEconomicModule);
}
