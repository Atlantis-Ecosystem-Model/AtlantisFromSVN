/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the phyiochem group information.
 *
 * Revisions:
 *
 
***************************************************************************/
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>

#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"

/*
 * /brief This function sets up the PhysioChemArray.
 */
void assignPhysioChem(MSEBoxModel *bm, FILE *llogfp)
{
	int  i = 0;
    
	bm->K_num_physiochem = 16;
	
	PhysioChemArray = (PhysioChemStruct *)malloc(sizeof(PhysioChemArray) * bm->K_num_physiochem);

	strcpy(PhysioChemArray[i].name, "NH3");		
	PhysioChemArray[i].totTracers = NH3_i;
	i++;

	strcpy(PhysioChemArray[i].name, "NO3");		
	PhysioChemArray[i].totTracers = NO3_i;
	i++;
		
	strcpy(PhysioChemArray[i].name, "DON");		
	PhysioChemArray[i].totTracers = DON_i;
	i++;

	strcpy(PhysioChemArray[i].name, "MicroNut");		
	PhysioChemArray[i].totTracers = MicroNut_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Oxygen");		
	PhysioChemArray[i].totTracers = Oxygen_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Si");		
	PhysioChemArray[i].totTracers = Si_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Det_Si");		
	PhysioChemArray[i].totTracers = Det_Si_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Light");		
	PhysioChemArray[i].totTracers = Light_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Temp");		
	PhysioChemArray[i].totTracers = Temp_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Denitrification");		
	PhysioChemArray[i].totTracers = Denitrification_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Nitrification");		
	PhysioChemArray[i].totTracers = Nitrification_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Chl_a");		
	PhysioChemArray[i].totTracers = Chl_a_i;
	i++;

	strcpy(PhysioChemArray[i].name, "Stress");		
	PhysioChemArray[i].totTracers = Stress_i;
	i++;

	strcpy(PhysioChemArray[i].name, "DiagNGain");		
	PhysioChemArray[i].totTracers = DiagNGain_i;
	i++;

	strcpy(PhysioChemArray[i].name, "DiagNLoss");		
	PhysioChemArray[i].totTracers = DiagNLoss_i;
	i++;

	strcpy(PhysioChemArray[i].name, "DiagNFlux");		
	PhysioChemArray[i].totTracers = DiagNFlux_i;
	i++;

	return;
}

/**
 *\brief Free up the PhysioChemArray memory.
 *
 *	Frees up each of the tracer arrays and then the PhysioChemArray array.
 */
void freePhysioChemMemory(MSEBoxModel *bm)
{
	free(PhysioChemArray);
}
