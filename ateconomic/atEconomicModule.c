/**
 *	\file The C file containing the functions that allocation and free the atEconomicStructure.
 *
 *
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
	bm->atEconomicModule->deemedValuefp = NULL;
	bm->atEconomicModule->efftschedfp = NULL;
	bm->atEconomicModule->realefftschedfp = NULL;
	bm->atEconomicModule->tradefp = NULL;
	bm->atEconomicModule->anneconfp = NULL;
	bm->atEconomicModule->annportfp = NULL;
	bm->atEconomicModule->quotaallocfp = NULL;
	bm->atEconomicModule->tradematrixfp = NULL;
	bm->atEconomicModule->tempcatchfp = NULL;

	bm->atEconomicModule->expectedcatchpermonthfp = NULL;

}

void closeEconomicFile(FILE *fp)
{
	if(fp != NULL)
		fclose(fp);

}
void freeEconomicStruct(MSEBoxModel *bm){

	closeEconomicFile(bm->atEconomicModule->anneconindfp);
	closeEconomicFile(bm->atEconomicModule->pricesfp);
	closeEconomicFile(bm->atEconomicModule->deemedValuefp);
	closeEconomicFile(bm->atEconomicModule->efftschedfp);
	closeEconomicFile(bm->atEconomicModule->realefftschedfp);
	closeEconomicFile(bm->atEconomicModule->tradefp);
	closeEconomicFile(bm->atEconomicModule->anneconfp);
	closeEconomicFile(bm->atEconomicModule->annportfp);
	closeEconomicFile(bm->atEconomicModule->quotaallocfp);
	closeEconomicFile(bm->atEconomicModule->tradematrixfp);
	closeEconomicFile(bm->atEconomicModule->tempcatchfp);
	closeEconomicFile(bm->atEconomicModule->expectedcatchpermonthfp);

	free(bm->atEconomicModule);
}
