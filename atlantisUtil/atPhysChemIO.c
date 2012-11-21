/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the phyiochem group information.
 * \ingroup atUtil
 *
 * Revisions:
 *		09/09/2008 Bec Gorton : Added the diagnostic flux and tolerance values to the PhysioChemStruct structure.
 *			Created a function to add each of the tracers to the PhysioChemStruct array.
 *
 *		23-07-2009 Bec Gorton
 *		Added support for the new SED tracer - this is only used if the model is flagged as estuary (flagIsEstuary in the run.prm file)
 *		If this is set to true then an additional tracer SED is added to the tracer list and this new tracer must be found in the initial conditions
 *		input file. This is then used to attenuate light in the water column due to the presence of sediment. The tracer value in a
 *		water column layer is multiplied by the k_SED coefficient read in from the biology input file.
 ***************************************************************************/
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

void addPhyioChemTracer(MSEBoxModel *bm, FILE *llogfp, int index, char *name, int *tracerIndex, int flux, int tol, int biol)
{
	strcpy(PhysioChemArray[index].name, name);
	//(*tracerArray)[index].index = tracerIndex;

	PhysioChemArray[index].totTracers = tracerIndex;
	PhysioChemArray[index].diagTol = tol;
	PhysioChemArray[index].diagFlux = flux;
	PhysioChemArray[index].diagBiol = biol;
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

	bm->K_num_physiochem = 17;
	if(bm->flagIsEstuary)
		bm->K_num_physiochem++;
	if (bm->use_pHfiles) {
		bm->K_num_physiochem++;
	}

	PhysioChemArray = (PhysioChemStruct *)malloc(sizeof(PhysioChemStruct) * bm->K_num_physiochem);

	addPhyioChemTracer(bm, llogfp, i++, "NH3", &NH3_i, 0, 1, 0);
	if(bm->flagIsEstuary)
		addPhyioChemTracer(bm, llogfp, i++, "SED", &SED_i, 0, 1, 0);
	addPhyioChemTracer(bm, llogfp, i++, "NO3", &NO3_i, 0, 1, 0);
	addPhyioChemTracer(bm, llogfp, i++, "DON", &DON_i, 0, 1, 0);
	addPhyioChemTracer(bm, llogfp, i++, "MicroNut", &MicroNut_i, 0, 1, 1);
	addPhyioChemTracer(bm, llogfp, i++, "Oxygen", &Oxygen_i, 0, 0, 0);

	if(bm->use_pHfiles)
		addPhyioChemTracer(bm, llogfp, i++, "pH", &pH_i, 0, 0, 0);

	addPhyioChemTracer(bm, llogfp, i++, "Si", &Si_i, 0, 1, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Det_Si", &Det_Si_i, 0, 1, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Light", &Light_i, 0, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Temp", &Temp_i, 0, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Denitrifiction", &Denitrification_i, 1, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Nitrification", &Nitrification_i, 1, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Chl_a", &Chl_a_i, 1, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "Stress", &Stress_i, 1, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "DiagNGain", &DiagNGain_i, 1, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "DiagNLoss", &DiagNLoss_i, 1, 0, 0);
	addPhyioChemTracer(bm, llogfp, i++, "DiagNFlux", &DiagNFlux_i, 1, 0, 0);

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
