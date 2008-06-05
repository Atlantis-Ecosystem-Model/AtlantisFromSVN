/**************************************************************************//**
\file 

    File:		atBuildTracer.c
	Created:	26/5/2008
	Author:		Bec Gorton,   CSIRO Marine Laboratories,  2008
				Based on work by Beth Fulton.

	\brief:	Contains routines that are used to set up the tracer arrays
				before the initial values are read in.

   
    Revisions: 	

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"

extern Namelist *trnamelist;

void addTracerToArray(int index, char *name, int *tracerIndex, int flux, int tol, int bio)
{
	
	trnamelist[index].name = (char *)malloc(sizeof(char) * 50);

	if(name == NULL)
	{
		trnamelist[index].name = NULL;
		trnamelist[index].index = NULL;
	}
	else
	{
		strcpy(trnamelist[index].name, name);
		trnamelist[index].index = tracerIndex;
	}

	trnamelist[index].Bio= bio;
	trnamelist[index].Flux = flux;
	trnamelist[index].Tol = tol;
}
void freeTracerArray(void)
{
	int index;
	int size = sizeof(trnamelist) / sizeof(Namelist);

	for(index = 0; index < size; index++)
	{
		free(trnamelist[index].name);
	}
	free(trnamelist);
}

/*

	{"water", &Water_i, 0, 0, 0},
	{"salt", &Salinity_i, 0, 0, 0},
	{"Light_Adaptn_PL", &Light_Adaptn_PL_i, 0, 0, 0},
	{"Light_Adaptn_PS", &Light_Adaptn_PS_i, 0, 0, 0},
	{"Light_Adaptn_MB", &Light_Adaptn_MB_i, 0, 0, 0},

	{"NH3", &NH3_i, 0, 1, 0},
	{"NO3", &NO3_i, 0, 1, 0},
	{"DON", &DON_i, 0, 1, 0},
	{"MicroNut", &MicroNut_i, 0, 1, 1},
	{"Ref_Det_N", &Ref_Det_N_i, 0, 1, 0},
	{"Lab_Det_N", &Lab_Det_N_i, 0, 1, 0},
	{"Carrion_N", &Carrion_N_i, 0, 3, 0},
	{"Oxygen", &Oxygen_i, 0, 0, 0},
	{"Si",  &Si_i, 0, 1, 0},
	{"Det_Si",   &Det_Si_i, 0, 1, 0},
	{"Light", &Light_i, 0, 0, 0},
	{"Temp", &Temp_i, 0, 0, 0},
	{"Denitrifiction",    &Denitrification_i, 1, 0, 0},
	{"Nitrification",    &Nitrification_i, 1, 0, 0},
	{"Chl_a",    &Chl_a_i, 1, 0, 0},


	{"Stress", &Stress_i, 1, 0, 0},
	{"DiagNGain", &DiagNGain_i, 1, 0, 0},
	{"DiagNLoss", &DiagNLoss_i, 1, 0, 0},
	{"DiagNFlux", &DiagNFlux_i, 1, 0, 0},


*/
void buildTracerArray(MSEBoxModel *bm)
{
	int fgIndex, cohort;
	int size = 44;
	int index = 0;
	char str[100];


	printf("buildTracerArray\n");
	/* work out the number of tracers that should be found */

	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
	{
		printf("FunctGroupArray[fgIndex] = %s\n", FunctGroupArray[fgIndex].name);
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0)
		{
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate )
			{
				size += 1;
				size += (FunctGroupArray[fgIndex].numCohorts * 3);
			}
		}
	}

	trnamelist = (Namelist  *)malloc(size * sizeof(Namelist));


	addTracerToArray(index++, "water", &Water_i, 0, 0, 0);
	addTracerToArray(index++, "salt", &Salinity_i, 0, 0, 0);
	addTracerToArray(index++, "Light_Adaptn_PL", &Light_Adaptn_PL_i, 0, 0, 0);
	addTracerToArray(index++, "Light_Adaptn_PS", &Light_Adaptn_PS_i, 0, 0, 0);
	addTracerToArray(index++, "Light_Adaptn_MB", &Light_Adaptn_MB_i, 0, 0, 0);


	addTracerToArray(index++, "Diatom_N", &Diatom_N_i, 0, 1, 1);
	addTracerToArray(index++, "Diatom_S", &Diatom_S_i, 0, 1, 1);
	addTracerToArray(index++, "MicroPB_N", &MicroPB_N_i, 0, 1, 1);
	addTracerToArray(index++, "MicroPB_S", &MicroPB_S_i, 0, 1, 1);
	addTracerToArray(index++, "PicoPhytopl_N", &PicoPhytopl_N_i, 0, 1, 1);
	addTracerToArray(index++, "DinoFlag_N", &DinoFlag_N_i, 0, 1, 1);
	addTracerToArray(index++, "Gelat_Zoo_N", &Gelat_Zoo_N_i, 0, 2, 1);
	addTracerToArray(index++, "Carniv_Zoo_N", &Carniv_Zoo_N_i, 0, 2, 1);
	addTracerToArray(index++, "Zoo_N", &Zoo_N_i, 0, 1, 1);
	addTracerToArray(index++, "MicroZoo_N", &MicroZoo_N_i, 0, 1, 1);
	addTracerToArray(index++, "Cephalopod_N1", &Cephalopod_N1_i, 0, 2, 1);
	addTracerToArray(index++, "Cephalopod_N2", &Cephalopod_N2_i, 0, 2, 1);
	addTracerToArray(index++, "Prawn_N1", &Prawn_N1_i, 0, 2, 1);
	addTracerToArray(index++, "Prawn_N2", &Prawn_N2_i, 0, 2, 1);
	addTracerToArray(index++, "Pelag_Bact_N", &Pelag_Bact_N_i, 0, 1, 1);
	addTracerToArray(index++, "Sed_Bact_N", &Sed_Bact_N_i, 0, 1, 1);
	addTracerToArray(index++, "Deposit_Feeder_N", &Deposit_Feeder_N_i, 0, 2, 1);
	addTracerToArray(index++, "Meiobenth_N", &Meiobenth_N_i, 0, 1, 1);
	addTracerToArray(index++, "Benthic_Carniv_N", &Benthic_Carniv_N_i, 0, 2, 1);

	
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
	{
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0)
		{
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE)
			{
				sprintf(str, "%s_N", FunctGroupArray[fgIndex].name);

				addTracerToArray(
					index++, 
					str, 
					&FunctGroupArray[fgIndex].totNTracers[0],
					1,
					0,
					0
					);
			}
		}
	}
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){

				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

					sprintf(str, "%s%d_StructN", FunctGroupArray[fgIndex].name, cohort+1);

					addTracerToArray(
						index++, 
						str, 
						&FunctGroupArray[fgIndex].structNTracers[cohort],
						0,
						2,
						1
						);
				}
			}
		}
	}
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){

				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

					sprintf(str, "%s%d_ResN", FunctGroupArray[fgIndex].name, cohort+1);

					addTracerToArray(
						index++, 
						str,
						&FunctGroupArray[fgIndex].resNTracers[cohort],
						0,
						2,
						1
						);
				}
			}
		}
	}
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){

				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

					sprintf(str, "%s%d_Nums", FunctGroupArray[fgIndex].name, cohort+1);

					addTracerToArray(
						index++, 
						str,
						&FunctGroupArray[fgIndex].NumsTracers[cohort],
						0,
						3,
						1
						);
				}
			}
		}
	}

	addTracerToArray(index++, "NH3", &NH3_i, 0, 1, 0);
	addTracerToArray(index++, "NO3", &NO3_i, 0, 1, 0);
	addTracerToArray(index++, "DON", &DON_i, 0, 1, 0);
	addTracerToArray(index++, "MicroNut", &MicroNut_i, 0, 1, 1);
	addTracerToArray(index++, "Ref_Det_N", &Ref_Det_N_i, 0, 1, 0);
	addTracerToArray(index++, "Lab_Det_N", &Lab_Det_N_i, 0, 1, 0);
	addTracerToArray(index++, "Carrion_N", &Carrion_N_i, 0, 3, 0);
	addTracerToArray(index++, "Oxygen", &Oxygen_i, 0, 0, 0);
	addTracerToArray(index++, "Si",  &Si_i, 0, 1, 0);
	addTracerToArray(index++, "Det_Si",   &Det_Si_i, 0, 1, 0);
	addTracerToArray(index++, "Light", &Light_i, 0, 0, 0);
	addTracerToArray(index++, "Temp", &Temp_i, 0, 0, 0);
	addTracerToArray(index++, "Denitrifiction",    &Denitrification_i, 1, 0, 0);
	addTracerToArray(index++, "Nitrification",    &Nitrification_i, 1, 0, 0);
	addTracerToArray(index++, "Chl_a",    &Chl_a_i, 1, 0, 0);

	addTracerToArray(index++, "Stress", &Stress_i, 1, 0, 0);
	addTracerToArray(index++, "DiagNGain", &DiagNGain_i, 1, 0, 0);
	addTracerToArray(index++, "DiagNLoss", &DiagNLoss_i, 1, 0, 0);
	addTracerToArray(index++, "DiagNFlux", &DiagNFlux_i, 1, 0, 0);



	addTracerToArray(index++,NULL, NULL, 0, 0, 0);
	
}
