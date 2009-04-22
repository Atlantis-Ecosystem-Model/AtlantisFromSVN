/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the phyiochem group information.
 * \ingroup atUtil
 *
 * Revisions:
 *		09/09/2008 Bec Gorton : Added the diagnostic flux and tolerance values to the PhysioChemStruct structure.
 *			Created a function to add each of the tracers to the PhysioChemStruct array.
 * 
 *      21-04-2009 Bec Gorton:
 *      Added a flux calculation function to the PhysioChemStruct array. This is now used
 *      to calculate the flux for each nutrient. The atEcology code now just loops over the PhysioChemStruct
 *      array and calls each function if not NULL.
 *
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
#include "atecology.h"


void addPhyioChemTracer(MSEBoxModel *bm, FILE *llogfp, int index,
		char *name, int *tracerIndex, int flux, int tol, int biol,
		int *debugIndex,
        void (*fp)(MSEBoxModel *bm, FILE *llogfp, int processType, int index))
{
	strcpy(PhysioChemArray[index].name, name);
	//(*tracerArray)[index].index = tracerIndex;

	PhysioChemArray[index].tracerIndex = tracerIndex;
	PhysioChemArray[index].diagTol = tol;
	PhysioChemArray[index].diagFlux = flux;
	PhysioChemArray[index].diagBiol = biol;
    PhysioChemArray[index].debugIndex = index + bm->K_num_tot_sp;
	if(debugIndex != NULL)
		*debugIndex = index + bm->K_num_tot_sp;
        
    PhysioChemArray[index].ROCFunction = fp;
}

/*
	addTracerToArray(&trnamelist, index++, "NH3", &NH3_i, 0, 1, 0);
	addTracerToArray(&trnamelist, index++, "NO3", &NO3_i, 0, 1, 0);
	addTracerToArray(&trnamelist, index++, "DON", &DON_i, 0, 1, 0);
	addTracerToArray(&trnamelist, index++, "MicroNut", &MicroNut_i, 0, 1, 1);
	//addTracerToArray(&trnamelist, index++, "Ref_Det_N", &FunctGroupArray[DRguild_id].totNTracers[0], 0, 1, 0);
	//addTracerToArray(&trnamelist, index++, "Lab_Det_N", &FunctGroupArray[DLguild_id].totNTracers[0], 0, 1, 0);
//	addTracerToArray(&trnamelist, index++, "Carrion_N", &FunctGroupArray[DCguild_id].totNTracers[0], 0, 3, 0);
	addTracerToArray(&trnamelist, index++, "Oxygen", &Oxygen_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "Si",  &Si_i, 0, 1, 0);
	addTracerToArray(&trnamelist, index++, "Det_Si",   &Det_Si_i, 0, 1, 0);
	addTracerToArray(&trnamelist, index++, "Light", &Light_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "Temp", &Temp_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "Denitrifiction",    &Denitrification_i, 1, 0, 0);
	addTracerToArray(&trnamelist, index++, "Nitrification",    &Nitrification_i, 1, 0, 0);
	addTracerToArray(&trnamelist, index++, "Chl_a",    &Chl_a_i, 1, 0, 0);

	addTracerToArray(&trnamelist, index++, "Stress", &Stress_i, 1, 0, 0);
	addTracerToArray(&trnamelist, index++, "DiagNGain", &DiagNGain_i, 1, 0, 0);
	addTracerToArray(&trnamelist, index++, "DiagNLoss", &DiagNLoss_i, 1, 0, 0);
	addTracerToArray(&trnamelist, index++, "DiagNFlux", &DiagNFlux_i, 1, 0, 0);
*/

/*
 * /brief This function sets up the PhysioChemArray.
 */
void assignPhysioChem(MSEBoxModel *bm, FILE *llogfp)
{
	int  i = 0;

	bm->K_num_physiochem = 16;

	PhysioChemArray = (PhysioChemStruct *)malloc(sizeof(PhysioChemStruct) * bm->K_num_physiochem);

//	addPhyioChemTracer(bm, llogfp, i++, "NH3", &NH3_i, 0, 1, 0, &NHguild_id, AmmoniumROC);
//	addPhyioChemTracer(bm, llogfp, i++, "NO3", &NO3_i, 0, 1, 0, &NOguild_id, NitrateROC);
//	addPhyioChemTracer(bm, llogfp, i++, "DON", &DON_i, 0, 1, 0, &DONguild_id, DONROC);
//	addPhyioChemTracer(bm, llogfp, i++, "MicroNut", &MicroNut_i, 0, 1, 1, &Feguild_id, MicronutrientROC);
//	addPhyioChemTracer(bm, llogfp, i++, "Oxygen", &Oxygen_i, 0, 0, 0, &O2guild_id, OxygenROC);
//	addPhyioChemTracer(bm, llogfp, i++, "Si", &Si_i, 0, 1, 0, &DSiguild_id, DissolvedSilicaROC);
//	addPhyioChemTracer(bm, llogfp, i++, "Det_Si", &Det_Si_i, 0, 1, 0, &DSiguild_id, DetritalSilicaROC);
//    
    
    addPhyioChemTracer(bm, llogfp, i++, "NH3", &NH3_i, 0, 1, 0, NULL, AmmoniumROC);
    addPhyioChemTracer(bm, llogfp, i++, "NO3", &NO3_i, 0, 1, 0, NULL, NitrateROC);
    addPhyioChemTracer(bm, llogfp, i++, "DON", &DON_i, 0, 1, 0, NULL, DONROC);
    addPhyioChemTracer(bm, llogfp, i++, "MicroNut", &MicroNut_i, 0, 1, 1, NULL, MicronutrientROC);
    addPhyioChemTracer(bm, llogfp, i++, "Oxygen", &Oxygen_i, 0, 0, 0, NULL, OxygenROC);
    addPhyioChemTracer(bm, llogfp, i++, "Si", &Si_i, 0, 1, 0, NULL, DissolvedSilicaROC);
    addPhyioChemTracer(bm, llogfp, i++, "Det_Si", &Det_Si_i, 0, 1, 0, NULL, DetritalSilicaROC);
    
	addPhyioChemTracer(bm, llogfp, i++, "Light", &Light_i, 0, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "Temp", &Temp_i, 0, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "Denitrifiction", &Denitrification_i, 1, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "Nitrification", &Nitrification_i, 1, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "Chl_a", &Chl_a_i, 1, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "Stress", &Stress_i, 1, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "DiagNGain", &DiagNGain_i, 1, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "DiagNLoss", &DiagNLoss_i, 1, 0, 0, NULL, NULL);
	addPhyioChemTracer(bm, llogfp, i++, "DiagNFlux", &DiagNFlux_i, 1, 0, 0, NULL, NULL);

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
