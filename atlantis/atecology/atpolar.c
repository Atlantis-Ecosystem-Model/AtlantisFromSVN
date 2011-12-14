/**
 \file
 \brief C file for process additional subroutines for polar ecological model
 \ingroup atEcology

 File:	atpolar.c
 Author:	Beth Fulton
 Created:	9/9/2011
 Purpose:	C file for process subroutines for polar processes
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "atecology.h"

// Routine Prototypes

/*************************************************************************//*
 *  This module describes the local rate of change of Tracers due to
 *  biogeochemical processes in the water column.
 *  This routine is the ecological model for water column cell only.
 *
 *  Inputs:
 *  *Pool: pointer to a vector of initial variable values,
 *
 *  Outputs:
 *      *TracerFlux: pointer to a vector of derivative values of variables,
 *      *Yf: pointer to a vector of flux values
 *
 *  All model parameters are global variables of this subroutine.
 *
 */
void Ice_Box(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp) {


	return;
}

// Ice algal model
void Ice_Algal_Growth()
{
	return;
}

// Animal use of ice
void Frazzle_Ice_Activities()
{
	return;
}

// Central place foragers - reproduction, movement etc
void Ice_Surface_Activities()
{
	return;
}
